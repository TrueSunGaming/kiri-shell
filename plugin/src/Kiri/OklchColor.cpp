#include "OklchColor.hpp"

#include <algorithm>
#include <cmath>
#include <numbers>

namespace {

constexpr qreal GamutTolerance = 1e-7;
constexpr int GamutIterations = 24;
constexpr qreal SecondaryOnEmphasis = 0.3;
constexpr qreal DisabledOnEmphasis = 0.6;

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

qreal relativeLuminance(const QColor &color) {
    const QColor extended = color.toExtendedRgb();
    return 0.2126 * srgbToLinear(extended.redF()) +
           0.7152 * srgbToLinear(extended.greenF()) +
           0.0722 * srgbToLinear(extended.blueF());
}

qreal contrastBetween(const QColor &first, const QColor &second) {
    const qreal firstLuminance = relativeLuminance(first);
    const qreal secondLuminance = relativeLuminance(second);
    const qreal lighter = std::max(firstLuminance, secondLuminance);
    const qreal darker = std::min(firstLuminance, secondLuminance);
    return (lighter + 0.05) / (darker + 0.05);
}

QColor compositedOver(const QColor &color, const QColor &backdrop) {
    const qreal alpha = color.alphaF();
    return QColor::fromRgbF(color.redF() * alpha + backdrop.redF() * (1.0 - alpha),
                            color.greenF() * alpha + backdrop.greenF() * (1.0 - alpha),
                            color.blueF() * alpha + backdrop.blueF() * (1.0 - alpha));
}

qreal worstCaseContrast(const QColor &first, const QColor &second) {
    const QColor black = QColor(Qt::black);
    const QColor white = QColor(Qt::white);
    const qreal onBlack = contrastBetween(compositedOver(first, black), compositedOver(second, black));
    const qreal onWhite = contrastBetween(compositedOver(first, white), compositedOver(second, white));
    return std::min(onBlack, onWhite);
}

QColor onColorFor(const QColor &background) {
    if (background.alphaF() <= 0.0) return QColor(Qt::white);

    const qreal againstBlack = worstCaseContrast(QColor(Qt::black), background);
    const qreal againstWhite = worstCaseContrast(QColor(Qt::white), background);
    return againstBlack >= againstWhite ? QColor(Qt::black) : QColor(Qt::white);
}

QColor mixed(const QColor &from, const QColor &to, qreal amount) {
    return QColor::fromRgbF(from.redF() + (to.redF() - from.redF()) * amount,
                            from.greenF() + (to.greenF() - from.greenF()) * amount,
                            from.blueF() + (to.blueF() - from.blueF()) * amount);
}

QColor emphasisColorFor(const QColor &background, qreal emphasis) {
    const QColor onColor = onColorFor(background);
    const QColor overBlack = mixed(onColor, compositedOver(background, QColor(Qt::black)), emphasis);
    const QColor overWhite = mixed(onColor, compositedOver(background, QColor(Qt::white)), emphasis);
    return worstCaseContrast(overBlack, background) >= worstCaseContrast(overWhite, background)
               ? overBlack
               : overWhite;
}

}  // namespace

Oklch oklchFromColor(const QColor &color) {
    const QColor extended = color.toExtendedRgb();
    return oklchFromLinearRgb(srgbToLinear(extended.redF()),
                              srgbToLinear(extended.greenF()),
                              srgbToLinear(extended.blueF()),
                              extended.alphaF());
}

QColor oklchToColor(qreal lightness, qreal chroma, qreal hue, qreal alpha) {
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

OklchColor::OklchColor(QObject *parent) : QObject(parent) {
    m_color.setBinding([this] {
        return oklchToColor(m_lightness.value(),
                            m_chroma.value(),
                            m_hue.value(),
                            m_alpha.value());
    });

    m_onColor.setBinding([this] { return onColorFor(m_color); });
    m_secondaryOnColor.setBinding([this] { return emphasisColorFor(m_color, SecondaryOnEmphasis); });
    m_disabledOnColor.setBinding([this] { return emphasisColorFor(m_color, DisabledOnEmphasis); });

    m_hoverColor.setBinding([this] { return lighten(0.08); });
    m_activeColor.setBinding([this] { return darken(0.08); });
    m_focusColor.setBinding([this] { return lighten(0.16); });
}

OklchColor::OklchColor(const QColor &color, QObject *parent) : OklchColor(parent) {
    setColor(color);
}

qreal OklchColor::contrastRatio(OklchColor *other) const {
    if (!other) return 0.0;

    return worstCaseContrast(color(), other->color());
}

void OklchColor::setHue(qreal hue) {
    m_hue = normalizedHue(hue);
}

void OklchColor::setColor(const QColor &color) {
    if (!color.isValid()) return;

    Oklch oklch = oklchFromColor(color);

    QScopedPropertyUpdateGroup group;
    m_lightness = oklch.lightness;
    m_chroma = oklch.chroma;
    m_hue = oklch.hue;
    m_alpha = oklch.alpha;
}

QColor OklchColor::lerpLightness(qreal goal, qreal amount) const {
    return oklchToColor(std::lerp(m_lightness, goal, amount),
                        m_chroma,
                        m_hue,
                        m_alpha);
}

QColor OklchColor::lighten(qreal amount) const {
    return lerpLightness(1.0, amount);
}

QColor OklchColor::darken(qreal amount) const {
    return lerpLightness(0.0, amount);
}
