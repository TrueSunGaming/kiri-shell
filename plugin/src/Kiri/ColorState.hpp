#pragma once

#include <QtQml/qqmlregistration.h>

#include <QColor>
#include <QObject>

#include "ColorPalette.hpp"
#include "qt_macros.hpp"

class ColorState : public QObject {
    Q_OBJECT
    QML_ELEMENT

public:
    enum Preset {
        None,
        Button,
        TransparentButton
    };
    Q_ENUM(Preset)

    BINDABLE_PROP_INIT_VAL_RW(ColorState, Preset, TRIV, preset, TRIV, setPreset, Preset::None);
    BINDABLE_PROP_INIT_VAL_RW(ColorState, ColorPalette *, TRIV, palette, TRIV, setPalette, nullptr);

    BINDABLE_PROP_RW(ColorState, QColor, TRIV, baseColor, TRIV, setBaseColor);
    BINDABLE_PROP_RW(ColorState, QColor, TRIV, hoverColor, TRIV, setHoverColor);
    BINDABLE_PROP_RW(ColorState, QColor, TRIV, activeColor, TRIV, setActiveColor);
    BINDABLE_PROP_RW(ColorState, QColor, TRIV, focusColor, TRIV, setFocusColor);

    BINDABLE_PROP_RO(ColorState, QColor, TRIV, usedBaseColor);
    BINDABLE_PROP_RO(ColorState, QColor, TRIV, usedHoverColor);
    BINDABLE_PROP_RO(ColorState, QColor, TRIV, usedActiveColor);
    BINDABLE_PROP_RO(ColorState, QColor, TRIV, usedFocusColor);

    BINDABLE_PROP_RW(ColorState, bool, TRIV, hover, TRIV, setHover);
    BINDABLE_PROP_RW(ColorState, bool, TRIV, active, TRIV, setActive);
    BINDABLE_PROP_RW(ColorState, bool, TRIV, focus, TRIV, setFocus);

    BINDABLE_PROP_RO(ColorState, QColor, TRIV, currentColor);

public:
    explicit ColorState(QObject *parent = nullptr);

private:
    QColor determineCurrentColor() const;
    QColor presetBase() const;
    QColor presetHover() const;
    QColor presetActive() const;
    QColor presetFocus() const;
};
