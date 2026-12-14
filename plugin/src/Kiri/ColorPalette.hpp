#pragma once

#include <QtQml/qqmlregistration.h>

#include <QColor>
#include <QObject>
#include <QPointer>

#include "OklchColor.hpp"
#include "qt_macros.hpp"

class ColorPalette : public QObject {
    Q_OBJECT
    QML_ELEMENT

    BINDABLE_PROP_RW(ColorPalette, QColor, TRIV, seed, NONTRIV, setSeed);
    BINDABLE_PROP_RW(ColorPalette, qreal, TRIV, tintStrength, ZERO_ONE, setTintStrength);
    BINDABLE_PROP_RW(ColorPalette, qreal, TRIV, strongTintStrength, ZERO_ONE, setStrongTintStrength);
    BINDABLE_PROP_RW(ColorPalette, qreal, TRIV, baseLightness, ZERO_ONE, setBaseLightness);
    BINDABLE_PROP_RW(ColorPalette, qreal, TRIV, glassBorderOpacity, ZERO_ONE, setGlassBorderOpacity);

    BINDABLE_PROP_RO(ColorPalette, qreal, TRIV, hue);
    BINDABLE_PROP_RO(ColorPalette, QColor, TRIV, glassBackground);
    BINDABLE_PROP_RO(ColorPalette, QColor, TRIV, onGlass);
    BINDABLE_PROP_RO(ColorPalette, QColor, TRIV, secondaryOnGlass);
    BINDABLE_PROP_RO(ColorPalette, QColor, TRIV, disabledOnGlass);
    BINDABLE_PROP_RO(ColorPalette, QColor, TRIV, accentGlassBackground);
    BINDABLE_PROP_RO(ColorPalette, QColor, TRIV, onAccentGlass);

public:
    explicit ColorPalette(QObject *parent = nullptr);
    explicit ColorPalette(const QColor &seed, QObject *parent = nullptr);

    Q_INVOKABLE QColor tintedGlass(qreal tintStrength) const;
    Q_INVOKABLE QColor glassBorder(QColor glass) const;
    Q_INVOKABLE QColor onColor(QColor color) const;
    Q_INVOKABLE QColor secondaryOnColor(QColor color) const;
    Q_INVOKABLE QColor disabledOnColor(QColor color) const;

private:
    void setGlassBindings();
    void setOnBindings();

    OklchColor m_oklchSeed;
};
