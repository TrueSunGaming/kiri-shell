#include "OklchColor.hpp"

#include <algorithm>
#include <cmath>
#include <numbers>

namespace {

constexpr qreal GamutTolerance = 1e-7;
constexpr int GamutIterations = 24;

struct Oklch {
    qreal lightness;
    qreal chroma;
    qreal hue;
    qreal alpha;
};

struct LinearRgb {
    qreal r;
    qreal g;
    qreal b;
};

qreal srgbToLinear(qreal channel) {
    return channel <= 0.04045 ? channel / 12.92 : std::pow((channel + 0.055) / 1.055, 2.4);
}

qreal linearToSrgb(qreal channel) {
    return channel <= 0.0031308 ? 12.92 * channel : 1.055 * std::pow(channel, 1.0 / 2.4) - 0.055;
}

qreal normalizedHue(qreal hue) {
    if (!std::isfinite(hue)) return 0.0;

    qreal wrapped = std::fmod(hue, 360.0);
    if (wrapped < 0.0) wrapped += 360.0;
    return wrapped;
}

LinearRgb oklchToLinearRgb(qreal lightness, qreal chroma, qreal hue) {
    const qreal radians = hue * std::numbers::pi / 180.0;
    const qreal a = chroma * std::cos(radians);
    const qreal b = chroma * std::sin(radians);

    const qreal l_ = lightness + 0.3963377774 * a + 0.2158037573 * b;
    const qreal m_ = lightness - 0.1055613458 * a - 0.0638541728 * b;
    const qreal s_ = lightness - 0.0894841775 * a - 1.2914855480 * b;

    const qreal l = l_ * l_ * l_;
    const qreal m = m_ * m_ * m_;
    const qreal s = s_ * s_ * s_;

    return {
        4.0767416621 * l - 3.3077115913 * m + 0.2309699292 * s,
        -1.2684380046 * l + 2.6097574011 * m - 0.3413193965 * s,
        -0.0041960863 * l - 0.7034186147 * m + 1.7076147010 * s,
    };
}

Oklch oklchFromLinearRgb(qreal r, qreal g, qreal b, qreal alpha) {
    const qreal l = 0.4122214708 * r + 0.5363325363 * g + 0.0514459929 * b;
    const qreal m = 0.2119034982 * r + 0.6806995451 * g + 0.1073969566 * b;
    const qreal s = 0.0883024619 * r + 0.2817188376 * g + 0.6299787005 * b;

    const qreal l_ = std::cbrt(l);
    const qreal m_ = std::cbrt(m);
    const qreal s_ = std::cbrt(s);

    const qreal labLightness = 0.2104542553 * l_ + 0.7936177850 * m_ - 0.0040720468 * s_;
    const qreal labA = 1.9779984951 * l_ - 2.4285922050 * m_ + 0.4505937099 * s_;
    const qreal labB = 0.0259040371 * l_ + 0.7827717662 * m_ - 0.8086757660 * s_;

    return {
        labLightness,
        std::hypot(labA, labB),
        normalizedHue(std::atan2(labB, labA) * 180.0 / std::numbers::pi),
        alpha,
    };
}

bool isInGamut(const LinearRgb &rgb) {
    return rgb.r >= -GamutTolerance && rgb.r <= 1.0 + GamutTolerance &&
           rgb.g >= -GamutTolerance && rgb.g <= 1.0 + GamutTolerance &&
           rgb.b >= -GamutTolerance && rgb.b <= 1.0 + GamutTolerance;
}

QColor toQColor(qreal lightness, qreal chroma, qreal hue, qreal alpha) {
    lightness = std::clamp(lightness, 0.0, 1.0);
    chroma = std::max(chroma, 0.0);
    alpha = std::clamp(alpha, 0.0, 1.0);

    LinearRgb rgb = oklchToLinearRgb(lightness, chroma, hue);
    if (!isInGamut(rgb)) {
        qreal inGamut = 0.0;
        qreal outOfGamut = chroma;
        for (int i = 0; i < GamutIterations; ++i) {
            const qreal candidate = 0.5 * (inGamut + outOfGamut);
            if (isInGamut(oklchToLinearRgb(lightness, candidate, hue))) inGamut = candidate;
            else outOfGamut = candidate;
        }
        rgb = oklchToLinearRgb(lightness, inGamut, hue);
    }

    return QColor::fromRgbF(std::clamp(linearToSrgb(rgb.r), 0.0, 1.0),
                            std::clamp(linearToSrgb(rgb.g), 0.0, 1.0),
                            std::clamp(linearToSrgb(rgb.b), 0.0, 1.0), alpha);
}

}  // namespace

OklchColor::OklchColor(QObject *parent) : QObject(parent) {}

OklchColor::OklchColor(const QColor &color, QObject *parent) : QObject(parent) {
    setColor(color);
}

QColor OklchColor::color() const {
    return toQColor(m_lightness, m_chroma, m_hue, m_alpha);
}

void OklchColor::setColor(const QColor &color) {
    if (!color.isValid()) return;

    const QColor extended = color.toExtendedRgb();
    const Oklch oklch = oklchFromLinearRgb(
        srgbToLinear(extended.redF()), srgbToLinear(extended.greenF()),
        srgbToLinear(extended.blueF()), extended.alphaF());
    assign(oklch.lightness, oklch.chroma, oklch.hue, oklch.alpha);
}

qreal OklchColor::lightness() const { return m_lightness; }

void OklchColor::setLightness(qreal lightness) {
    assign(lightness, m_chroma, m_hue, m_alpha);
}

qreal OklchColor::chroma() const { return m_chroma; }

void OklchColor::setChroma(qreal chroma) {
    assign(m_lightness, chroma, m_hue, m_alpha);
}

qreal OklchColor::hue() const { return m_hue; }

void OklchColor::setHue(qreal hue) {
    assign(m_lightness, m_chroma, hue, m_alpha);
}

qreal OklchColor::alpha() const { return m_alpha; }

void OklchColor::setAlpha(qreal alpha) {
    assign(m_lightness, m_chroma, m_hue, alpha);
}

void OklchColor::assign(qreal lightness, qreal chroma, qreal hue, qreal alpha) {
    lightness = std::clamp(lightness, 0.0, 1.0);
    chroma = std::max(chroma, 0.0);
    hue = normalizedHue(hue);
    alpha = std::clamp(alpha, 0.0, 1.0);

    bool changed = false;

    if (m_lightness != lightness) {
        m_lightness = lightness;
        emit lightnessChanged();
        changed = true;
    }

    if (m_chroma != chroma) {
        m_chroma = chroma;
        emit chromaChanged();
        changed = true;
    }

    if (m_hue != hue) {
        m_hue = hue;
        emit hueChanged();
        changed = true;
    }

    if (m_alpha != alpha) {
        m_alpha = alpha;
        emit alphaChanged();
        changed = true;
    }

    if (changed) emit colorChanged();
}
