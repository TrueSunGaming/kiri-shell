#include "ColorSpring.hpp"

#include <private/qqmlproperty_p.h>

#include <cmath>

#include "OklchColor.hpp"

namespace {

constexpr int FrameInterval = 16;
constexpr qreal FrameSeconds = FrameInterval / 1000.0;
constexpr qreal HueEpsilon = 0.001;

bool colorsMatch(const QColor &first, const QColor &second) {
    if (!first.isValid() || !second.isValid()) return false;

    const QColor firstExtended = first.toExtendedRgb();
    const QColor secondExtended = second.toExtendedRgb();
    return std::abs(firstExtended.redF() - secondExtended.redF()) < 1e-9 &&
           std::abs(firstExtended.greenF() - secondExtended.greenF()) < 1e-9 &&
           std::abs(firstExtended.blueF() - secondExtended.blueF()) < 1e-9 &&
           std::abs(firstExtended.alphaF() - secondExtended.alphaF()) < 1e-9;
}

qreal shortestHueDelta(qreal from, qreal to) {
    return std::remainder(to - from, 1.0);
}

qreal nextVelocity(qreal velocity, qreal difference, qreal spring, qreal damping, qreal mass) {
    if (mass != 1.0) return velocity + (spring * difference - damping * velocity) / mass;

    return velocity + spring * difference - damping * velocity;
}

void advanceState(ColorSpring::State &state, int steps, qreal spring, qreal damping, qreal mass) {
    for (int i = 0; i < steps; ++i) {
        state.lightnessVelocity = nextVelocity(state.lightnessVelocity,
                                               state.targetLightness - state.lightness,
                                               spring,
                                               damping,
                                               mass);
        state.chromaVelocity = nextVelocity(state.chromaVelocity,
                                            state.targetChroma - state.chroma,
                                            spring,
                                            damping,
                                            mass);
        state.hueVelocity = nextVelocity(state.hueVelocity, state.targetHue - state.hue, spring, damping, mass);
        state.alphaVelocity = nextVelocity(state.alphaVelocity,
                                           state.targetAlpha - state.alpha,
                                           spring,
                                           damping,
                                           mass);

        state.lightness += state.lightnessVelocity * FrameSeconds;
        state.chroma += state.chromaVelocity * FrameSeconds;
        state.hue += state.hueVelocity * FrameSeconds;
        state.alpha += state.alphaVelocity * FrameSeconds;
    }
}

bool stateSettled(const ColorSpring::State &state, qreal epsilon) {
    return std::abs(state.targetLightness - state.lightness) < epsilon &&
           std::abs(state.targetChroma - state.chroma) < epsilon &&
           std::abs(state.targetHue - state.hue) < epsilon &&
           std::abs(state.targetAlpha - state.alpha) < epsilon &&
           std::abs(state.lightnessVelocity) < epsilon &&
           std::abs(state.chromaVelocity) < epsilon && std::abs(state.hueVelocity) < epsilon &&
           std::abs(state.alphaVelocity) < epsilon;
}

void settleState(ColorSpring::State &state) {
    state.lightness = state.targetLightness;
    state.chroma = state.targetChroma;
    state.hue = state.targetHue;
    state.alpha = state.targetAlpha;
    state.lightnessVelocity = 0.0;
    state.chromaVelocity = 0.0;
    state.hueVelocity = 0.0;
    state.alphaVelocity = 0.0;
}

QColor stateColor(const ColorSpring::State &state) {
    return oklchToColor(state.lightness, state.chroma, state.hue * 360.0, state.alpha);
}

}  // namespace

class ColorSpringJob : public QAbstractAnimationJob {
public:
    struct Target {
        QQmlProperty property;
        ColorSpring::State *state;
    };

    ColorSpringJob(const QList<Target> &targets, qreal spring, qreal damping, qreal mass, qreal epsilon)
        : m_targets(targets), m_spring(spring), m_damping(damping), m_mass(mass), m_epsilon(epsilon) {}

    int duration() const override { return -1; }

protected:
    void updateCurrentTime(int time) override {
        const int elapsed = time - m_lastTime;
        if (elapsed < FrameInterval) return;

        const int steps = elapsed / FrameInterval;
        m_lastTime = time - (elapsed - steps * FrameInterval);

        bool settled = true;
        for (const Target &target : m_targets) {
            ColorSpring::State &state = *target.state;
            advanceState(state, steps, m_spring, m_damping, m_mass);
            if (!stateSettled(state, m_epsilon)) settled = false;
        }

        for (const Target &target : m_targets) {
            ColorSpring::State &state = *target.state;
            if (settled) settleState(state);

            const QColor color = stateColor(state);
            state.lastColor = color;
            QQmlPropertyPrivate::write(target.property,
                                       color,
                                       QQmlPropertyData::BypassInterceptor |
                                           QQmlPropertyData::DontRemoveBinding);
        }

        if (settled) stop();
    }

private:
    QList<Target> m_targets;
    qreal m_spring;
    qreal m_damping;
    qreal m_mass;
    qreal m_epsilon;
    int m_lastTime = 0;
};

ColorSpring::ColorSpring(QObject *parent) : QQuickAbstractAnimation(parent) {}

QAbstractAnimationJob *ColorSpring::transition(QQuickStateActions &actions,
                                               QQmlProperties &modified,
                                               TransitionDirection direction,
                                               QObject *) {
    QQuickSpringAnimation *animation = m_animation.value();
    if (!animation || animation->spring() <= 0.0) return nullptr;

    QList<QQuickStateAction *> matched;
    for (QQuickStateAction &action : actions) {
        if (action.property.propertyMetaType() != QMetaType::fromType<QColor>()) continue;
        if (!action.property.isWritable()) continue;

        const QVariant &fromValue = direction == Backward ? action.toValue : action.fromValue;
        const QVariant &toValue = direction == Backward ? action.fromValue : action.toValue;
        const QColor fromColor = fromValue.value<QColor>();
        const QColor toColor = toValue.value<QColor>();
        if (!fromColor.isValid() || !toColor.isValid()) continue;

        State &state = m_states[action.property];
        if (!state.initialized || !colorsMatch(state.lastColor, fromColor)) {
            state = State();
            const Oklch start = oklchFromColor(fromColor);
            state.lightness = start.lightness;
            state.chroma = start.chroma;
            state.hue = start.hue / 360.0;
            state.alpha = start.alpha;
            state.lastColor = fromColor;
            state.initialized = true;
        }

        const Oklch end = oklchFromColor(toColor);
        state.targetLightness = end.lightness;
        state.targetChroma = end.chroma;
        state.targetAlpha = end.alpha;
        if (end.chroma < HueEpsilon) {
            state.targetHue = state.hue;
        } else {
            state.targetHue = state.hue + shortestHueDelta(state.hue, end.hue / 360.0);
            if (state.chroma < HueEpsilon) {
                state.hue = state.targetHue;
                state.hueVelocity = 0.0;
            }
        }

        modified << action.property;
        action.fromValue = action.toValue;
        matched << &action;
    }

    if (matched.isEmpty()) return nullptr;

    QList<ColorSpringJob::Target> targets;
    targets.reserve(matched.size());
    for (QQuickStateAction *action : matched)
        targets.append({action->property, &m_states[action->property]});

    return initInstance(new ColorSpringJob(targets,
                                           animation->spring(),
                                           animation->damping(),
                                           animation->mass(),
                                           animation->epsilon()));
}
