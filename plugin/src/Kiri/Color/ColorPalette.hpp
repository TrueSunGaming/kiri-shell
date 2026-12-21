#pragma once

#include <QtQml/qqmlregistration.h>

#include <Kiri/Core/qt_macros.hpp>
#include <QColor>
#include <QObject>
#include <QPointer>

#include "OklchColor.hpp"

class ColorPalette : public QObject {
    Q_OBJECT
    QML_ELEMENT

    BINDABLE_PROP_RW(ColorPalette, QColor, TRIV, seed, NONTRIV, setSeed);
    BINDABLE_PROP_RW(ColorPalette, qreal, TRIV, tintStrength, ZERO_ONE, setTintStrength);
    BINDABLE_PROP_RW(ColorPalette, qreal, TRIV, strongTintStrength, ZERO_ONE, setStrongTintStrength);
    BINDABLE_PROP_RW(ColorPalette, qreal, TRIV, baseLightness, ZERO_ONE, setBaseLightness);
    BINDABLE_PROP_RW(ColorPalette, qreal, TRIV, glassBorderOpacity, ZERO_ONE, setGlassBorderOpacity);

    BINDABLE_PROP_RO(ColorPalette, qreal, TRIV, hue);

    BINDABLE_PROP_RO(ColorPalette, QColor, TRIV, accent);
    BINDABLE_PROP_RO(ColorPalette, QColor, TRIV, accentDark);
    BINDABLE_PROP_RO(ColorPalette, QColor, TRIV, accentLight);
    BINDABLE_PROP_RO(ColorPalette, QColor, TRIV, secondaryAccent);

    BINDABLE_PROP_RO(ColorPalette, QColor, TRIV, glassBackground);
    BINDABLE_PROP_RO(ColorPalette, QColor, TRIV, accentGlassBackground);

public:
    explicit ColorPalette(QObject *parent = nullptr);
    explicit ColorPalette(const QColor &seed, QObject *parent = nullptr);

    Q_INVOKABLE QColor tintedGlass(qreal tintStrength) const;
    Q_INVOKABLE QColor glassBorder(QColor glass) const;

private:
    void setAccentBindings();
    void setGlassBindings();

    OklchColor m_oklchSeed;
};
