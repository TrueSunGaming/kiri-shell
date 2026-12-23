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
    BINDABLE_PROP_RW(BarItemData, QVariant, TRIV, model, TRIV, setModel);
    Q_PROPERTY(QQmlComponent *delegate READ delegate WRITE setDelegate NOTIFY delegateChanged FINAL);
    Q_PROPERTY(QQmlComponent *popupDelegate READ popupDelegate WRITE setPopupDelegate NOTIFY popupDelegateChanged FINAL);

public:
    explicit BarItemData(QObject *parent = nullptr);

    QQmlComponent *delegate() const;
    void setDelegate(QQmlComponent *value);
    QQmlComponent *popupDelegate() const;
    void setPopupDelegate(QQmlComponent *value);
    Q_INVOKABLE void registerSelf();

Q_SIGNALS:
    void delegateChanged();
    void popupDelegateChanged();

private:
    QPointer<QQmlComponent> m_delegate;
    QPointer<QQmlComponent> m_popupDelegate;
};
