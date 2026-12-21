#pragma once

#include <QtQml/qqmlregistration.h>

#include <Kiri/Core/LookupSingleton.hpp>
#include <QObject>
#include <QString>

#include "WidgetData.hpp"

class WidgetManager : public QObject, public LookupSingleton<WidgetManager, WidgetData> {
    Q_OBJECT
    QML_ELEMENT
    QML_SINGLETON

    LOOKUP_SINGLETON_DERIV(WidgetManager, WidgetData, widget, widgets, Widget);

signals:
    void widgetsChanged();

private:
    explicit WidgetManager(QObject *parent = nullptr);
};
