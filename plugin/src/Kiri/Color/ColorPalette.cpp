#include "ColorPalette.hpp"

#include <cmath>

#include "OklchColor.hpp"
#include "OklchUtil.hpp"

ColorPalette::ColorPalette(QObject *parent) : QObject(parent) {
    m_seed.setBinding([this] { return m_oklchSeed.color(); });
    m_hue.setBinding([this] { return m_oklchSeed.hue(); });
    setAccentBindings();
    setGlassBindings();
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
        return OklchUtil::darken(m_accent, 0.4);
    });

    m_accentLight.setBinding([this] {
        return OklchUtil::lighten(m_accent, 0.4);
    });

    m_secondaryAccent.setBinding([this] {
        return OklchUtil::secondaryColor(m_accent);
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

void ColorPalette::setSeed(const QColor &seed) {
    m_oklchSeed.setColor(QColor(seed.rgb()));
}

QColor ColorPalette::glassBorder(QColor glass) const {
    const Oklch oklch = oklchFromColor(glass);
    return oklchToColor(std::lerp(oklch.lightness, 1.0, 0.5),
                        oklch.chroma,
                        oklch.hue,
                        oklch.alpha * m_glassBorderOpacity);
}
