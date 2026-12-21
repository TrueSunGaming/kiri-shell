#include "WidgetRenderData.hpp"

#include <QtLogging>

#define BINDING(prop, fallback, body) m_##prop.setBinding([this] { \
    WidgetGridItem *item = m_item.value();                         \
    if (!item) return fallback;                                    \
    body;                                                          \
});

WidgetRenderData::WidgetRenderData(QObject *parent) : QObject(parent) {
    BINDING(x, 0, {
        return pos(item->hAnchor(), item->offsetX(), item->width(), m_gridWidth);
    });
    BINDING(y, 0, {
        return pos(item->vAnchor(), item->offsetY(), item->height(), m_gridHeight);
    });
    BINDING(innerWidth, 1, {
        return item->width();
    });
    BINDING(innerHeight, 1, {
        return item->height();
    });
    BINDING(outerWidth, 1, {
        return outerSize(item->hAnchor(), item->width(), m_gridWidth);
    });
    BINDING(outerHeight, 1, {
        return outerSize(item->vAnchor(), item->height(), m_gridHeight);
    });
}

int WidgetRenderData::pos(AxisAnchor anchor, int offset, int size, int space) {
    if (anchor == AxisAnchor::AlignStart) return offset;
    if (anchor == AxisAnchor::AlignEnd) return space - size + offset;

    int remainingSpace = space - size;
    if (space % 2 == 0) return remainingSpace / 2 + offset;

    return (remainingSpace - 1) / 2 + offset;  // grow size by 1
}

int WidgetRenderData::outerSize(AxisAnchor anchor, int size, int space) {
    if (anchor != AxisAnchor::AlignCenter) return size;

    return (space - size) % 2 == 0 ? size : size + 1;
}
