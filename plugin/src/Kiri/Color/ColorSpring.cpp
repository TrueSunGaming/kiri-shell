#include "ColorSpring.hpp"

#include <private/qqmlproperty_p.h>

#include <cmath>

#include "OklchColor.hpp"

namespace {

constexpr int FrameInterval = 16;
constexpr qreal FrameSeconds = FrameInterval / 1000.0;
constexpr qreal ChromaEpsilon = 0.001;

struct SpringParameters {
    qreal spring;
    qreal damping;
    qreal mass;
    qreal epsilon;
};

constexpr SpringParameters DefaultSpringParameters{
    15.129923 * (1.0 / (0.2 * 0.2)) / 30.0,
    0.95,
    1.0,
    0.01,
};

SpringParameters parametersOf(const QQuickSpringAnimation &animation) {
    return {animation.spring(), animation.damping(), animation.mass(), animation.epsilon()};
}

qreal nextVelocity(qreal velocity, qreal difference, const SpringParameters &parameters) {
    if (parameters.mass != 1.0)
        return velocity + (parameters.spring * difference - parameters.damping * velocity) / parameters.mass;

    return velocity + parameters.spring * difference - parameters.damping * velocity;
}

void advanceStep(ColorSpring::State &state, const SpringParameters &parameters) {
    state.lightnessVelocity = nextVelocity(state.lightnessVelocity,
                                           state.targetLightness - state.lightness,
                                           parameters);
    state.chromaVelocity = nextVelocity(state.chromaVelocity,
                                        state.targetChroma - state.chroma,
                                        parameters);
    state.hueVelocity = nextVelocity(state.hueVelocity, state.targetHue - state.hue, parameters);
    state.alphaVelocity = nextVelocity(state.alphaVelocity, state.targetAlpha - state.alpha, parameters);

    state.lightness += state.lightnessVelocity * FrameSeconds;
    state.chroma += state.chromaVelocity * FrameSeconds;
    state.hue += state.hueVelocity * FrameSeconds;
    state.alpha += state.alphaVelocity * FrameSeconds;
}

void advanceState(ColorSpring::State &state, int steps, const SpringParameters &parameters) {
    for (int i = 0; i < steps; ++i)
        advanceStep(state, parameters);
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

bool colorsMatch(const QColor &first, const QColor &second) {
    if (!first.isValid() || !second.isValid()) return false;

    const QColor firstExtended = first.toExtendedRgb();
    const QColor secondExtended = second.toExtendedRgb();
    return std::abs(firstExtended.redF() - secondExtended.redF()) < 1e-9 &&
           std::abs(firstExtended.greenF() - secondExtended.greenF()) < 1e-9 &&
           std::abs(firstExtended.blueF() - secondExtended.blueF()) < 1e-9 &&
           std::abs(firstExtended.alphaF() - secondExtended.alphaF()) < 1e-9;
}

void placeState(ColorSpring::State &state, const QColor &color) {
    const Oklch position = oklchFromColor(color);

    state = ColorSpring::State();
    state.lightness = position.lightness;
    state.chroma = position.chroma;
    state.hue = position.hue / 360.0;
    state.alpha = position.alpha;
    state.lastColor = color;
    state.initialized = true;
}

qreal shortestHueDelta(qreal from, qreal to) {
    return std::remainder(to - from, 1.0);
}

void aimState(ColorSpring::State &state, const Oklch &target) {
    if (target.alpha <= 0.0) {
        state.targetLightness = state.lightness;
        state.targetChroma = state.chroma;
        state.targetHue = state.hue;
        state.targetAlpha = target.alpha;
        state.lightnessVelocity = 0.0;
        state.chromaVelocity = 0.0;
        state.hueVelocity = 0.0;
        return;
    }

    state.targetLightness = target.lightness;
    state.targetChroma = target.chroma;
    state.targetAlpha = target.alpha;

    if (target.chroma < ChromaEpsilon) {
        state.targetHue = state.hue;
        return;
    }

    state.targetHue = state.hue + shortestHueDelta(state.hue, target.hue / 360.0);
    if (state.chroma < ChromaEpsilon) {
        state.hue = state.targetHue;
        state.hueVelocity = 0.0;
    }
}

void retargetState(ColorSpring::State &state, const QColor &from, const QColor &to) {
    const Oklch end = oklchFromColor(to);

    if (!state.initialized || !colorsMatch(state.lastColor, from))
        placeState(state, from);

    if (state.alpha <= 0.0) {
        state.lightness = end.lightness;
        state.chroma = end.chroma;
        state.hue = end.hue / 360.0;
        state.lightnessVelocity = 0.0;
        state.chromaVelocity = 0.0;
        state.hueVelocity = 0.0;
    }

    aimState(state, end);
}

bool isColorAction(const QQuickStateAction &action) {
    return action.property.propertyMetaType() == QMetaType::fromType<QColor>() &&
           action.property.isWritable();
}

bool actionColors(const QQuickStateAction &action, bool backward, QColor &from, QColor &to) {
    from = (backward ? action.toValue : action.fromValue).value<QColor>();
    to = (backward ? action.fromValue : action.toValue).value<QColor>();
    return from.isValid() && to.isValid();
}

class ColorSpringJob : public QAbstractAnimationJob {
public:
    struct Target {
        QQmlProperty property;
        ColorSpring::State *state;
    };

    ColorSpringJob(const QList<Target> &targets, const SpringParameters &parameters)
        : m_targets(targets), m_parameters(parameters) {}

    int duration() const override { return -1; }

protected:
    void updateCurrentTime(int time) override {
        const int elapsed = time - m_lastTime;
        if (elapsed < FrameInterval) return;

        const int steps = elapsed / FrameInterval;
        m_lastTime = time - (elapsed - steps * FrameInterval);

        const bool settled = advance(steps);
        write(settled);

        if (settled) stop();
    }

private:
    bool advance(int steps) {
        bool settled = true;
        for (const Target &target : m_targets) {
            advanceState(*target.state, steps, m_parameters);
            settled = stateSettled(*target.state, m_parameters.epsilon) && settled;
        }
        return settled;
    }

    void write(bool settled) {
        for (const Target &target : m_targets) {
            ColorSpring::State &state = *target.state;
            if (settled) settleState(state);

            writeTarget(target, stateColor(state));
        }
    }

    static void writeTarget(const Target &target, const QColor &color) {
        target.state->lastColor = color;
        QQmlPropertyPrivate::write(target.property,
                                   color,
                                   QQmlPropertyData::BypassInterceptor |
                                       QQmlPropertyData::DontRemoveBinding);
    }

    QList<Target> m_targets;
    SpringParameters m_parameters;
    int m_lastTime = 0;
};

}  // namespace

ColorSpring::ColorSpring(QObject *parent) : QQuickAbstractAnimation(parent) {}

QAbstractAnimationJob *ColorSpring::transition(QQuickStateActions &actions,
                                               QQmlProperties &modified,
                                               TransitionDirection direction,
                                               QObject *) {
    const QQuickSpringAnimation *animation = m_animation.value();
    const SpringParameters parameters = animation ? parametersOf(*animation) : DefaultSpringParameters;
    if (parameters.spring <= 0.0) return nullptr;

    const bool backward = direction == Backward;

    QList<QQuickStateAction *> matched;
    for (QQuickStateAction &action : actions) {
        if (!isColorAction(action)) continue;

        QColor from;
        QColor to;
        if (!actionColors(action, backward, from, to)) continue;

        retargetState(m_states[action.property], from, to);
        modified << action.property;
        action.fromValue = action.toValue;
        matched << &action;
    }

    if (matched.isEmpty()) return nullptr;

    QList<ColorSpringJob::Target> targets;
    targets.reserve(matched.size());
    for (const QQuickStateAction *action : matched)
        targets.append({action->property, &m_states[action->property]});

    return initInstance(new ColorSpringJob(targets, parameters));
}
