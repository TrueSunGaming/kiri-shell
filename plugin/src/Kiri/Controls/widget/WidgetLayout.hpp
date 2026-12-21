#pragma once

#include <QtQml/qqmlregistration.h>

#include <QJSEngine>
#include <QList>
#include <QObject>
#include <QPointer>
#include <QQmlComponent>
#include <QString>
#include <QVariantList>
#include <QVariantMap>

#include "WidgetGridItem.hpp"

class WidgetLayout : public QObject {
    Q_OBJECT
    QML_ELEMENT

    Q_PROPERTY(QList<WidgetGridItem *> items READ items NOTIFY itemsChanged)

public:
    explicit WidgetLayout(QObject *parent = nullptr);

    QList<WidgetGridItem *> items() const;

    Q_INVOKABLE WidgetGridItem *addItem(const QVariantMap &jsObject);
    Q_INVOKABLE void loadFromConfig(const QVariantList &widgets);

signals:
    void itemsChanged();

private:
    struct GridItemAnchors {
        AxisAnchor hAnchor = AxisAnchor::AlignStart;
        AxisAnchor vAnchor = AxisAnchor::AlignStart;
    };
    static GridItemAnchors getAnchors(const QString &str);

    static WidgetGridItem *createItem(const QVariantMap &jsObject, QObject *parent = nullptr);

    QList<WidgetGridItem *> m_items;
};
