#include "ColorPalette.hpp"

#include <cmath>

ColorPalette::ColorPalette(QObject *parent) : QObject(parent) {
    m_seed.setBinding([this] { return m_oklchSeed.color(); });
    m_hue.setBinding([this] { return m_oklchSeed.hue(); });
    setGlassBindings();
    setOnBindings();
}

ColorPalette::ColorPalette(const QColor &seed, QObject *parent) : ColorPalette(parent) {
    setSeed(seed);
}

QColor ColorPalette::tintedGlass(qreal tintStrength) const {
    return oklchToColor(std::lerp(m_baseLightness, m_oklchSeed.lightness(), tintStrength),
                        tintStrength * m_oklchSeed.chroma(),
                        m_oklchSeed.hue(),
                        0.7);
}

void ColorPalette::setGlassBindings() {
    m_glassBackground.setBinding([this] {
        return tintedGlass(m_tintStrength);
    });

    m_accentGlassBackground.setBinding([this] {
        return tintedGlass(m_strongTintStrength);
    });
}

void ColorPalette::setOnBindings() {
    m_onGlass.setBinding([this] {
        return onColor(m_glassBackground);
    });

    m_secondaryOnGlass.setBinding([this] {
        return secondaryOnColor(m_glassBackground);
    });

    m_disabledOnGlass.setBinding([this] {
        return disabledOnColor(m_glassBackground);
    });

    m_onAccentGlass.setBinding([this] {
        return onColor(m_accentGlassBackground);
    });
}

void ColorPalette::setSeed(const QColor &seed) {
    m_oklchSeed.setColor(QColor(seed.rgb()));
}

QColor ColorPalette::glassBorder(QColor glass) const {
    OklchColor oklch(glass);
    oklch.setLightness(std::lerp(oklch.lightness(), 1.0, 0.5));
    oklch.setAlpha(oklch.alpha() * m_glassBorderOpacity);
    return oklch.color();
}

QColor ColorPalette::onColor(QColor color) const {
    return OklchColor(color).onColor();
}

QColor ColorPalette::secondaryOnColor(QColor color) const {
    return OklchColor(color).secondaryOnColor();
}

QColor ColorPalette::disabledOnColor(QColor color) const {
    return OklchColor(color).disabledOnColor();
}
