#pragma once

#include <qqmlintegration.h>
#include <QtQml/qqmlregistration.h>

#include <QJSEngine>
#include <QObject>
#include <QQmlEngine>
#include <QQuickItem>

class ItemHelperAttached : public QObject {
    Q_OBJECT
    QML_ANONYMOUS

    Q_PROPERTY(bool explicitVisible READ explicitVisible NOTIFY explicitVisibleChanged);

public:
    explicit ItemHelperAttached(QObject *parent = nullptr);

    bool explicitVisible() const;

signals:
    void explicitVisibleChanged();

private:
    QPointer<QQuickItem> m_target;

    bool m_explicitVisible = false;
    bool determineExplicitVisible() const;
    void updateExplicitVisible();
};

class ItemHelper : public QObject {
    Q_OBJECT
    QML_ELEMENT
    QML_ATTACHED(ItemHelperAttached)
    QML_UNCREATABLE("ItemHelper only provides attached properties")

public:
    static ItemHelperAttached *qmlAttachedProperties(QObject *object);
    static bool explicitlyVisible(QQuickItem *item);
};
