#pragma once

#include <qtmetamacros.h>
#include <qtypes.h>

#include <Kiri/Core/qt_macros.hpp>
#include <QObject>

#include "WidgetGridItem.hpp"

class WidgetRenderData : public QObject {
    Q_OBJECT
    QML_ELEMENT

    BINDABLE_PROP_RW(WidgetRenderData, WidgetGridItem *, TRIV, item, TRIV, setItem);
    BINDABLE_PROP_RW(WidgetRenderData, int, TRIV, gridWidth, TRIV, setGridWidth);
    BINDABLE_PROP_RW(WidgetRenderData, int, TRIV, gridHeight, TRIV, setGridHeight);

    BINDABLE_PROP_RO(WidgetRenderData, int, TRIV, x);
    BINDABLE_PROP_RO(WidgetRenderData, int, TRIV, y);
    BINDABLE_PROP_RO(WidgetRenderData, int, TRIV, innerWidth);
    BINDABLE_PROP_RO(WidgetRenderData, int, TRIV, innerHeight);
    BINDABLE_PROP_RO(WidgetRenderData, int, TRIV, outerWidth);
    BINDABLE_PROP_RO(WidgetRenderData, int, TRIV, outerHeight);

public:
    explicit WidgetRenderData(QObject *parent = nullptr);

private:
    static int pos(AxisAnchor anchor, int offset, int size, int space);
    static int outerSize(AxisAnchor anchor, int size, int space);
};
