#include "WidgetManager.hpp"

WidgetManager::WidgetManager(QObject *parent) : QObject(parent) {}

WidgetData *WidgetManager::getWidget(const QString &name) const {
    return lookupItem(name);
}

void WidgetManager::registerWidget(const QString &name, WidgetData *widget) {
    if (registerItem(name, widget, "widget")) emit widgetsChanged();
}

WidgetData *WidgetManager::removeWidget(const QString &name) {
    WidgetData *widget = removeItem(name);
    if (widget) emit widgetsChanged();
    return widget;
}
