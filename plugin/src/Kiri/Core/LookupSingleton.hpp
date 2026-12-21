#pragma once

#include <QHash>
#include <QJSEngine>
#include <QObject>
#include <QPointer>
#include <QQmlEngine>
#include <QString>
#include <QtLogging>

template <typename Derived, typename T>
class LookupSingleton {
public:
    static Derived *instance() {
        if (!s_instance) s_instance = new Derived();
        return s_instance;
    }

    static Derived *create(QQmlEngine *qmlEngine, QJSEngine *jsEngine) {
        Q_UNUSED(qmlEngine);
        Q_UNUSED(jsEngine);
        Derived *inst = instance();
        QJSEngine::setObjectOwnership(inst, QJSEngine::CppOwnership);
        return inst;
    }

protected:
    struct Entry {
        QPointer<T> item;
        QPointer<QObject> parent;
        QJSEngine::ObjectOwnership ownership = QJSEngine::CppOwnership;
    };

    T *lookupItem(const QString &name) const {
        return m_items.value(name).item;
    }

    bool registerItem(const QString &name, T *item, const char *kind) {
        if (!item) return false;
        if (name.isEmpty()) {
            qWarning("Cannot register %s with empty name", kind);
            return false;
        }

        Entry prev = m_items.value(name);
        if (prev.item == item) return false;

        QObject *originalParent = item->parent();
        QJSEngine::ObjectOwnership ownership = QJSEngine::objectOwnership(item);
        Entry entry{item, originalParent, ownership};

        item->setParent(static_cast<Derived *>(this));
        QJSEngine::setObjectOwnership(item, QJSEngine::CppOwnership);
        m_items.insert(name, entry);

        restoreEntryOwnership(prev);

        qInfo().nospace() << "Registered " << kind << ": " << name << " " << item;
        return true;
    }

    T *removeItem(const QString &name) {
        Entry entry = m_items.value(name);
        if (entry.item.isNull()) return nullptr;

        m_items.remove(name);
        restoreEntryOwnership(entry);
        return entry.item;
    }

    void restoreEntryOwnership(Entry entry) {
        if (entry.item.isNull()) return;

        if (!entry.parent.isNull()) entry.item->setParent(entry.parent);
        else entry.item->deleteLater();

        QJSEngine::setObjectOwnership(entry.item, entry.ownership);
    }

    QHash<QString, Entry> m_items;
    static inline Derived *s_instance = nullptr;
};

#define LOOKUP_SINGLETON_DERIV(Derived, Item, itemName, itemNames, ItemName)    \
public:                                                                         \
    using LookupSingleton<Derived, Item>::create;                               \
    using LookupSingleton<Derived, Item>::instance;                             \
                                                                                \
    Q_INVOKABLE Item *get##ItemName(const QString &name) const {                \
        return lookupItem(name);                                                \
    }                                                                           \
                                                                                \
    Q_INVOKABLE void register##ItemName(const QString &name, Item *itemName) {  \
        if (registerItem(name, itemName, #itemName)) emit itemNames##Changed(); \
    }                                                                           \
                                                                                \
    Q_INVOKABLE Item *remove##ItemName(const QString &name) {                   \
        Item *itemName = removeItem(name);                                      \
        if (itemName) emit itemNames##Changed();                                \
        return itemName;                                                        \
    }                                                                           \
                                                                                \
private:                                                                        \
    friend class LookupSingleton<Derived, Item>;
