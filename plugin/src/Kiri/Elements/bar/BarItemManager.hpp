#pragma once

#include <QtQml/qqmlregistration.h>

#include <Kiri/Core/LookupSingleton.hpp>
#include <QObject>

#include "BarItemData.hpp"

class BarItemManager : public QObject, public LookupSingleton<BarItemManager, BarItemData> {
    Q_OBJECT
    QML_ELEMENT
    QML_SINGLETON

    LOOKUP_SINGLETON_DERIV(BarItemManager, BarItemData, barItem, barItems, BarItem);

signals:
    void barItemsChanged();

private:
    explicit BarItemManager(QObject *parent = nullptr);
};
