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

public:
    using LookupSingleton<WidgetManager, WidgetData>::create;
    using LookupSingleton<WidgetManager, WidgetData>::instance;

    Q_INVOKABLE WidgetData *getWidget(const QString &name) const;
    Q_INVOKABLE void registerWidget(const QString &name, WidgetData *widget);
    Q_INVOKABLE WidgetData *removeWidget(const QString &name);

signals:
    void widgetsChanged();

private:
    friend class LookupSingleton<WidgetManager, WidgetData>;
    explicit WidgetManager(QObject *parent = nullptr);
};
