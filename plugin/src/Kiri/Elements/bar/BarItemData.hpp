#pragma once

#include <qqmlintegration.h>
#include <QtQml/qqmlregistration.h>

#include <Kiri/Core/qt_macros.hpp>
#include <QObject>
#include <QPointer>
#include <QQmlComponent>
#include <QString>

class BarItemData : public QObject {
    Q_OBJECT
    QML_ELEMENT

    BINDABLE_PROP_RW(BarItemData, QString, TRIV, name, TRIV, setName);
    Q_PROPERTY(QQmlComponent *component READ component WRITE setComponent NOTIFY componentChanged FINAL);
    Q_PROPERTY(QQmlComponent *popupComponent READ popupComponent WRITE setPopupComponent NOTIFY popupComponentChanged FINAL);

public:
    explicit BarItemData(QObject *parent = nullptr);

    QQmlComponent *component() const;
    void setComponent(QQmlComponent *value);
    QQmlComponent *popupComponent() const;
    void setPopupComponent(QQmlComponent *value);
    Q_INVOKABLE void registerSelf();

Q_SIGNALS:
    void componentChanged();
    void popupComponentChanged();

private:
    QPointer<QQmlComponent> m_component;
    QPointer<QQmlComponent> m_popupComponent;
};
