#include "BarItemData.hpp"

#include "BarItemManager.hpp"

BarItemData::BarItemData(QObject *parent) : QObject(parent) {}

QQmlComponent *BarItemData::component() const {
    return m_component.data();
}

void BarItemData::setComponent(QQmlComponent *value) {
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

QQmlComponent *BarItemData::popupComponent() const {
    return m_popupComponent.data();
}

void BarItemData::setPopupComponent(QQmlComponent *value) {
    if (m_popupComponent == value)
        return;

    if (m_popupComponent && m_popupComponent->parent() == this)
        m_popupComponent->deleteLater();

    if (value && value->parent() == nullptr) {
        value->setParent(this);
        connect(value, &QObject::destroyed, this, [this, value] {
            if (m_popupComponent.isNull() || m_popupComponent == value)
                emit popupComponentChanged();
        });
    }

    m_popupComponent = value;
    emit popupComponentChanged();
}

void BarItemData::registerSelf() {
    BarItemManager::instance()->registerBarItem(m_name, this);
}
