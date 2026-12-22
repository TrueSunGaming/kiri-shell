#include "WidgetData.hpp"

#include "WidgetManager.hpp"

WidgetData::WidgetData(QObject *parent) : QObject(parent) {}

QQmlComponent *WidgetData::component() const {
    return m_component.data();
}

void WidgetData::setComponent(QQmlComponent *value) {
    if (m_component == value)
        return;

    if (m_component && m_component->parent() == this)
        m_component->deleteLater();

    if (value && value->parent() == nullptr) {
        value->setParent(this);
        connect(value, &QObject::destroyed, this, [this, value] {
            if (m_component.isNull() || m_component == value)
                emit componentChanged();
        });
    }

    m_component = value;
    emit componentChanged();
}

void WidgetData::registerSelf() {
    WidgetManager::instance()->registerWidget(m_name, this);
}
