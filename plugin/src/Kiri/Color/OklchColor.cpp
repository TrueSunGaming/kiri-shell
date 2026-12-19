#include "OklchColor.hpp"

#include <cmath>

#include "OklchUtil.hpp"

OklchColor::OklchColor(QObject *parent) : QObject(parent) {
    m_color.setBinding([this] {
        return oklchToColor(m_lightness.value(), m_chroma.value(), m_hue.value(), m_alpha.value());
    });

    m_onColor.setBinding([this] { return OklchUtil::onColor(m_color); });
    m_secondaryOnColor.setBinding([this] { return OklchUtil::secondaryOnColor(m_color); });
    m_disabledOnColor.setBinding([this] { return OklchUtil::disabledOnColor(m_color); });

    m_hoverColor.setBinding([this] { return OklchUtil::hoverColor(m_color); });
    m_activeColor.setBinding([this] { return OklchUtil::activeColor(m_color); });
    m_focusColor.setBinding([this] { return OklchUtil::focusColor(m_color); });
    m_secondaryColor.setBinding([this] { return OklchUtil::secondaryColor(m_color); });
}

OklchColor::OklchColor(const QColor &color, QObject *parent) : OklchColor(parent) {
    setColor(color);
}

qreal OklchColor::contrastRatio(OklchColor *other) const {
    if (!other) return 0.0;

    return OklchUtil::contrastRatio(color(), other->color());
}

void OklchColor::setHue(qreal hue) {
    if (!std::isfinite(hue)) {
        m_hue = 0.0;
        return;
    }

    qreal wrapped = std::fmod(hue, 360.0);
    if (wrapped < 0.0) wrapped += 360.0;
    m_hue = wrapped;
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
    return oklchToColor(std::lerp(m_lightness.value(), goal, amount), m_chroma, m_hue, m_alpha);
}

QColor OklchColor::lighten(qreal amount) const {
    return lerpLightness(1.0, amount);
}

QColor OklchColor::darken(qreal amount) const {
    return lerpLightness(0.0, amount);
}
