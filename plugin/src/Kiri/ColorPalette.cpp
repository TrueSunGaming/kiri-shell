#include "ColorPalette.hpp"

#include <cmath>

#include "OklchColor.hpp"

ColorPalette::ColorPalette(QObject *parent) : QObject(parent) {
    m_seed.setBinding([this] { return m_oklchSeed.color(); });
    m_hue.setBinding([this] { return m_oklchSeed.hue(); });
    setAccentBindings();
    setGlassBindings();
    setOnBindings();
    setButtonBindings();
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

void ColorPalette::setAccentBindings() {
    m_accent.setBinding([this] {
        return QColor(QColor(m_seed).rgb());
    });

    m_accentDark.setBinding([this] {
        return QColor(m_oklchSeed.darken(0.4).rgb());
    });

    m_accentLight.setBinding([this] {
        return QColor(m_oklchSeed.lighten(0.4).rgb());
    });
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

void ColorPalette::setButtonBindings() {
    m_buttonHover.setBinding([this] {
        return OklchColor(m_accentDark).hoverColor();
    });
    m_buttonActive.setBinding([this] {
        return OklchColor(m_accentDark).activeColor();
    });
    m_buttonFocus.setBinding([this] {
        return OklchColor(m_accentDark).focusColor();
    });

    m_transparentButtonHover.setBinding([this] {
        OklchColor color(m_accentDark);
        color.setAlpha(0.7);
        return color.hoverColor();
    });
    m_transparentButtonActive.setBinding([this] {
        OklchColor color(m_accentDark);
        color.setAlpha(0.7);
        return color.activeColor();
    });
    m_transparentButtonFocus.setBinding([this] {
        OklchColor color(m_accentDark);
        color.setAlpha(0.7);
        return color.focusColor();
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
