#include "OklchUtil.hpp"

#include <algorithm>
#include <cmath>
#include <numbers>
#include <QtQml/QQmlEngine>

#include "OklchColor.hpp"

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
    const qreal backdropAlpha = backdrop.alphaF();
    const qreal resultAlpha = alpha + backdropAlpha * (1.0 - alpha);
    if (resultAlpha <= 0.0) return QColor(Qt::transparent);

    return QColor::fromRgbF((color.redF() * alpha + backdrop.redF() * backdropAlpha * (1.0 - alpha)) / resultAlpha,
                            (color.greenF() * alpha + backdrop.greenF() * backdropAlpha * (1.0 - alpha)) / resultAlpha,
                            (color.blueF() * alpha + backdrop.blueF() * backdropAlpha * (1.0 - alpha)) / resultAlpha,
                            resultAlpha);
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

OklchUtil::OklchUtil(QObject *parent) : QObject(parent) {}

OklchUtil *OklchUtil::instance() {
    if (!s_instance) s_instance = new OklchUtil();
    return s_instance;
}

OklchUtil *OklchUtil::create(QQmlEngine *qmlEngine, QJSEngine *jsEngine) {
    Q_UNUSED(qmlEngine);
    Q_UNUSED(jsEngine);
    OklchUtil *inst = instance();
    QJSEngine::setObjectOwnership(inst, QJSEngine::CppOwnership);
    return inst;
}

QColor OklchUtil::toColor(qreal lightness, qreal chroma, qreal hue, qreal alpha) {
    return oklchToColor(lightness, chroma, hue, alpha);
}

QVariantMap OklchUtil::fromColor(const QColor &color) {
    const Oklch oklch = oklchFromColor(color);
    return {
        {"lightness", oklch.lightness},
        {"chroma", oklch.chroma},
        {"hue", oklch.hue},
        {"alpha", oklch.alpha},
    };
}

QColor OklchUtil::onColor(const QColor &background) {
    return onColorFor(background);
}

QColor OklchUtil::onColor(const QColor &background, const QColor &behind) {
    return onColorFor(compositedOver(background, behind));
}

QColor OklchUtil::secondaryOnColor(const QColor &background) {
    return emphasisColorFor(background, SecondaryOnEmphasis);
}

QColor OklchUtil::secondaryOnColor(const QColor &background, const QColor &behind) {
    return emphasisColorFor(compositedOver(background, behind), SecondaryOnEmphasis);
}

QColor OklchUtil::disabledOnColor(const QColor &background) {
    return emphasisColorFor(background, DisabledOnEmphasis);
}

QColor OklchUtil::disabledOnColor(const QColor &background, const QColor &behind) {
    return emphasisColorFor(compositedOver(background, behind), DisabledOnEmphasis);
}

qreal OklchUtil::contrastRatio(const QColor &first, const QColor &second) {
    return worstCaseContrast(first, second);
}

QColor OklchUtil::lerpLightness(const QColor &color, qreal goal, qreal amount) {
    const Oklch oklch = oklchFromColor(color);
    return oklchToColor(std::lerp(oklch.lightness, goal, amount), oklch.chroma, oklch.hue, oklch.alpha);
}

QColor OklchUtil::lighten(const QColor &color, qreal amount) {
    return lerpLightness(color, 1.0, amount);
}

QColor OklchUtil::darken(const QColor &color, qreal amount) {
    return lerpLightness(color, 0.0, amount);
}

QColor OklchUtil::lerpChroma(const QColor &color, qreal goal, qreal amount) {
    const Oklch oklch = oklchFromColor(color);
    return oklchToColor(oklch.lightness, std::lerp(oklch.chroma, goal, amount), oklch.hue, oklch.alpha);
}

QColor OklchUtil::saturate(const QColor &color, qreal amount) {
    return lerpChroma(color, 0.4, amount);  // 0.4 is effectively max OKLCH chroma (100% in CSS)
}

QColor OklchUtil::desaturate(const QColor &color, qreal amount) {
    return lerpChroma(color, 0.0, amount);
}

QColor OklchUtil::hoverColor(const QColor &color) {
    return lighten(color, 0.08);
}

QColor OklchUtil::activeColor(const QColor &color) {
    return darken(color, 0.08);
}

QColor OklchUtil::focusColor(const QColor &color) {
    return lighten(color, 0.16);
}

QColor OklchUtil::secondaryColor(const QColor &color) {
    const Oklch oklch = oklchFromColor(color);
    return oklchToColor(std::lerp(oklch.lightness, 0.0, 0.35),
                        std::lerp(oklch.chroma, 0.0, 0.55),
                        oklch.hue,
                        oklch.alpha);
}
