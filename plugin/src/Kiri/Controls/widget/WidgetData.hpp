#pragma once

#include <QtQml/qqmlregistration.h>

#include <QObject>
#include <QQmlComponent>
#include <QString>

#include "../../qt_macros.hpp"

class WidgetData : public QObject {
    Q_OBJECT
    QML_ELEMENT

    BINDABLE_PROP_RW(WidgetData, QString, TRIV, name, TRIV, setName);
    BINDABLE_PROP_INIT_VAL_RW(WidgetData, QQmlComponent *, TRIV, component, TRIV, setComponent, nullptr);
    BINDABLE_PROP_RW(WidgetData, qint16, TRIV, defaultWidth, TRIV, setDefaultWidth);
    BINDABLE_PROP_RW(WidgetData, qint16, TRIV, defaultHeight, TRIV, setDefaultHeight);

public:
    explicit WidgetData(QObject *parent = nullptr);

    Q_INVOKABLE void registerSelf();
};
