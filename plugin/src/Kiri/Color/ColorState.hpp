#pragma once

#include <QtQml/qqmlregistration.h>

#include <Kiri/Core/qt_macros.hpp>
#include <QColor>
#include <QObject>

class ColorState : public QObject {
    Q_OBJECT
    QML_ELEMENT

public:
    BINDABLE_PROP_RW(ColorState, QColor, TRIV, baseColor, TRIV, setBaseColor);
    BINDABLE_PROP_RW(ColorState, QColor, TRIV, hoverColor, TRIV, setHoverColor);
    BINDABLE_PROP_RW(ColorState, QColor, TRIV, activeColor, TRIV, setActiveColor);
    BINDABLE_PROP_RW(ColorState, QColor, TRIV, focusColor, TRIV, setFocusColor);

    BINDABLE_PROP_RW(ColorState, bool, TRIV, hover, TRIV, setHover);
    BINDABLE_PROP_RW(ColorState, bool, TRIV, active, TRIV, setActive);
    BINDABLE_PROP_RW(ColorState, bool, TRIV, focus, TRIV, setFocus);

    BINDABLE_PROP_RO(ColorState, QColor, TRIV, currentColor);

public:
    explicit ColorState(QObject *parent = nullptr);

private:
    QColor determineCurrentColor() const;
};
