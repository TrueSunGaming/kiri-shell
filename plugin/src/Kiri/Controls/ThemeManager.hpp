#pragma once

#include <QtQml/qqmlregistration.h>

#include <QHash>
#include <QJSEngine>
#include <QObject>
#include <QPointer>
#include <QQmlEngine>
#include <QString>

#include "../qt_macros.hpp"
#include "ControlTheme.hpp"

class ThemeManager : public QObject {
    Q_OBJECT
    QML_ELEMENT
    QML_SINGLETON

    BINDABLE_PROP_RW(ThemeManager, QString, TRIV, current, TRIV, setCurrent);
    BINDABLE_PROP_RO(ThemeManager, ControlTheme *, TRIV, currentTheme);

public:
    static ThemeManager *create(QQmlEngine *qmlEngine, QJSEngine *jsEngine);
    static ThemeManager *instance();

    Q_INVOKABLE ControlTheme *getTheme(const QString &name) const;
    Q_INVOKABLE void registerTheme(const QString &name, ControlTheme *theme);
    Q_INVOKABLE ControlTheme *removeTheme(const QString &name);

signals:
    void themesChanged();

private:
    explicit ThemeManager(QObject *parent = nullptr);

    static inline ThemeManager *s_instance = nullptr;

    struct Entry {
        QPointer<ControlTheme> theme;
        QPointer<QObject> parent;
        QJSEngine::ObjectOwnership ownership = QJSEngine::CppOwnership;
    };

    QHash<QString, Entry> m_themes;
    QProperty<int> m_themeUpdateTrigger;
    ControlTheme *m_themeFallback = new ControlTheme(this);
};
