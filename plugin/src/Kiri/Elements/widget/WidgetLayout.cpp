#include "WidgetLayout.hpp"

#include <qcontainerfwd.h>

#include <QStringList>
#include <QtLogging>

#include "WidgetData.hpp"
#include "WidgetManager.hpp"

WidgetLayout::WidgetLayout(QObject *parent) : QObject(parent) {}

QList<WidgetGridItem *> WidgetLayout::items() const {
    return m_items;
}

WidgetLayout::GridItemAnchors WidgetLayout::getAnchors(const QString &str) {
    QStringList split = str.split('-');
    if (split.length() < 2) {
        qWarning() << str << "does not split into 2 anchors";
        return GridItemAnchors{};
    }

    GridItemAnchors res;

    if (split[1] == "left") res.hAnchor = AxisAnchor::AlignStart;
    else if (split[1] == "center") res.hAnchor = AxisAnchor::AlignCenter;
    else if (split[1] == "right") res.hAnchor = AxisAnchor::AlignEnd;
    else qWarning() << "Invalid horizontal anchor:" << split[1];

    if (split[0] == "top") res.vAnchor = AxisAnchor::AlignStart;
    else if (split[0] == "center") res.vAnchor = AxisAnchor::AlignCenter;
    else if (split[0] == "bottom") res.vAnchor = AxisAnchor::AlignEnd;
    else qWarning() << "Invalid vertical anchor:" << split[0];

    return res;
}

WidgetGridItem *WidgetLayout::createItem(const QVariantMap &jsObject, QObject *parent) {
    WidgetGridItem *res = new WidgetGridItem(parent);

    QString widgetName = jsObject.value("widgetID").toString();
    WidgetData *widgetData = WidgetManager::instance()->getWidget(widgetName);
    if (!widgetData) qWarning() << "Widget" << widgetName << "not found";
    else res->setWidget(widgetData);

    GridItemAnchors anchors = jsObject.contains("anchor")
                                  ? getAnchors(jsObject.value("anchor").toString())
                                  : GridItemAnchors{};
    res->setHAnchor(anchors.hAnchor);
    res->setVAnchor(anchors.vAnchor);

    res->setOffsetX(jsObject.value("column", 0).toInt());
    res->setOffsetY(jsObject.value("row", 0).toInt());

    int defaultWidth = widgetData ? widgetData->defaultWidth() : 1;
    int defaultHeight = widgetData ? widgetData->defaultHeight() : 1;
    res->setWidth(jsObject.value("columnSpan", defaultWidth).toInt());
    res->setHeight(jsObject.value("rowSpan", defaultHeight).toInt());

    res->setOptions(jsObject.value("options"));

    return res;
}

WidgetGridItem *WidgetLayout::addItem(const QVariantMap &jsObject) {
    WidgetGridItem *item = createItem(jsObject, this);

    m_items.push_back(item);
    emit itemsChanged();

    return item;
}

void WidgetLayout::loadFromConfig(const QVariantList &widgets) {
    m_items.clear();

    {
        const QSignalBlocker blocker(this);
        for (const QVariant &item : widgets) {
            if (item.canConvert<QVariantMap>()) addItem(item.toMap());
        }
    }

    emit itemsChanged();
}
