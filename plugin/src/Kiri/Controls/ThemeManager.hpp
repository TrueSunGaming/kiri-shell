#pragma once

#include <QtQml/qqmlregistration.h>

#include <Kiri/Core/LookupSingleton.hpp>
#include <Kiri/Core/qt_macros.hpp>
#include <QObject>
#include <QString>

#include "ControlTheme.hpp"

class ThemeManager : public QObject, public LookupSingleton<ThemeManager, ControlTheme> {
    Q_OBJECT
    QML_ELEMENT
    QML_SINGLETON

    BINDABLE_PROP_RW(ThemeManager, QString, TRIV, current, TRIV, setCurrent);
    BINDABLE_PROP_RO(ThemeManager, ControlTheme *, TRIV, currentTheme);

public:
    using LookupSingleton<ThemeManager, ControlTheme>::create;
    using LookupSingleton<ThemeManager, ControlTheme>::instance;

    Q_INVOKABLE ControlTheme *getTheme(const QString &name) const;
    Q_INVOKABLE void registerTheme(const QString &name, ControlTheme *theme);
    Q_INVOKABLE ControlTheme *removeTheme(const QString &name);

signals:
    void themesChanged();

private:
    friend class LookupSingleton<ThemeManager, ControlTheme>;
    explicit ThemeManager(QObject *parent = nullptr);

    QProperty<int> m_themeUpdateTrigger;
    ControlTheme *m_themeFallback = new ControlTheme(this);
};
