#include "BarItemData.hpp"

#include "BarItemManager.hpp"

BarItemData::BarItemData(QObject *parent) : QObject(parent) {}

QQmlComponent *BarItemData::delegate() const {
    return m_delegate.data();
}

void BarItemData::setDelegate(QQmlComponent *value) {
    if (m_delegate == value)
        return;

    if (m_delegate && m_delegate->parent() == this)
        m_delegate->deleteLater();

    if (value && value->parent() == nullptr) {
        value->setParent(this);
        connect(value, &QObject::destroyed, this, [this, value] {
            if (m_delegate.isNull() || m_delegate == value)
                emit delegateChanged();
        });
    }

    m_delegate = value;
    emit delegateChanged();
}

QQmlComponent *BarItemData::popupDelegate() const {
    return m_popupDelegate.data();
}

void BarItemData::setPopupDelegate(QQmlComponent *value) {
    if (m_popupDelegate == value)
        return;

    if (m_popupDelegate && m_popupDelegate->parent() == this)
        m_popupDelegate->deleteLater();

    if (value && value->parent() == nullptr) {
        value->setParent(this);
        connect(value, &QObject::destroyed, this, [this, value] {
            if (m_popupDelegate.isNull() || m_popupDelegate == value)
                emit popupDelegateChanged();
        });
    }

    m_popupDelegate = value;
    emit popupDelegateChanged();
}

void BarItemData::registerSelf() {
    BarItemManager::instance()->registerBarItem(m_name, this);
}
