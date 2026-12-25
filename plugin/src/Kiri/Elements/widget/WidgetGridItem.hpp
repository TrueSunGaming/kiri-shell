#pragma once

#include <QtQml/qqmlregistration.h>

#include <Kiri/Core/qt_macros.hpp>
#include <QObject>

#include "WidgetData.hpp"

enum class AxisAnchor {
    AlignStart,
    AlignCenter,
    AlignEnd
};

class WidgetGridItem : public QObject {
    Q_OBJECT
    QML_ELEMENT

    Q_ENUM(AxisAnchor);

    BINDABLE_PROP_INIT_VAL_RW(WidgetGridItem, WidgetData *, TRIV, widget, TRIV, setWidget, nullptr);
    BINDABLE_PROP_INIT_VAL_RW(WidgetGridItem, AxisAnchor, TRIV, hAnchor, TRIV, setHAnchor, AxisAnchor::AlignStart);
    BINDABLE_PROP_INIT_VAL_RW(WidgetGridItem, AxisAnchor, TRIV, vAnchor, TRIV, setVAnchor, AxisAnchor::AlignStart);
    BINDABLE_PROP_RW(WidgetGridItem, int, TRIV, offsetX, TRIV, setOffsetX);
    BINDABLE_PROP_RW(WidgetGridItem, int, TRIV, offsetY, TRIV, setOffsetY);
    BINDABLE_PROP_INIT_VAL_RW(WidgetGridItem, int, TRIV, width, TRIV, setWidth, 1);
    BINDABLE_PROP_INIT_VAL_RW(WidgetGridItem, int, TRIV, height, TRIV, setHeight, 1);
    BINDABLE_PROP_RW(WidgetGridItem, QVariant, TRIV, options, TRIV, setOptions);

public:
    explicit WidgetGridItem(QObject *parent = nullptr);
};
