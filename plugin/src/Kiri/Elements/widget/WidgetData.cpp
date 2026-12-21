#include "WidgetData.hpp"

#include "WidgetManager.hpp"

WidgetData::WidgetData(QObject *parent) : QObject(parent) {}

void WidgetData::registerSelf() {
    WidgetManager::instance()->registerWidget(m_name, this);
}
