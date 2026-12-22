#pragma once

#include <QtQml/qqmlregistration.h>

#include <Kiri/Core/qt_macros.hpp>
#include <QObject>
#include <QPointer>
#include <QQmlComponent>
#include <QString>

class WidgetData : public QObject {
    Q_OBJECT
    QML_ELEMENT

    BINDABLE_PROP_RW(WidgetData, QString, TRIV, name, TRIV, setName);
    Q_PROPERTY(QQmlComponent *component READ component WRITE setComponent NOTIFY componentChanged FINAL);
    BINDABLE_PROP_RW(WidgetData, qint16, TRIV, defaultWidth, TRIV, setDefaultWidth);
    BINDABLE_PROP_RW(WidgetData, qint16, TRIV, defaultHeight, TRIV, setDefaultHeight);

public:
    explicit WidgetData(QObject *parent = nullptr);

    QQmlComponent *component() const;
    void setComponent(QQmlComponent *value);
    Q_INVOKABLE void registerSelf();

Q_SIGNALS:
    void componentChanged();

private:
    QPointer<QQmlComponent> m_component;
};
