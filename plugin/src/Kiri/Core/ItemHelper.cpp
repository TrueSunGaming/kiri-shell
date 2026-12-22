#include "ItemHelper.hpp"

#include <private/qquickitem_p.h>

#include <QtLogging>

ItemHelperAttached::ItemHelperAttached(QObject *parent) : QObject(parent) {
    qInfo() << "Created ItemHelperAttached on" << parent;

    m_target = qobject_cast<QQuickItem *>(parent);
    if (m_target.isNull()) {
        qWarning() << "Cannot use ItemHelper attached properties on non-QQuickItem" << parent;
        return;
    }

    m_explicitVisible = determineExplicitVisible();
    connect(m_target, &QQuickItem::visibleChanged, [this] { updateExplicitVisible(); });
}

bool ItemHelperAttached::explicitVisible() const {
    qInfo() << m_explicitVisible << m_target;
    return m_explicitVisible;
}

bool ItemHelperAttached::determineExplicitVisible() const {
    return ItemHelper::explicitlyVisible(m_target.data());
}

void ItemHelperAttached::updateExplicitVisible() {
    bool newExplicitVisible = determineExplicitVisible();
    if (newExplicitVisible == m_explicitVisible) return;

    m_explicitVisible = newExplicitVisible;
    emit explicitVisibleChanged();
}

ItemHelperAttached *ItemHelper::qmlAttachedProperties(QObject *object) {
    return new ItemHelperAttached(object);
}

bool ItemHelper::explicitlyVisible(QQuickItem *item) {
    if (!item) return false;
    return QQuickItemPrivate::get(item)->explicitVisible;
}
