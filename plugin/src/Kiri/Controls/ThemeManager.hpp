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

    LOOKUP_SINGLETON_DERIV(ThemeManager, ControlTheme, theme, themes, Theme);

    BINDABLE_PROP_RW(ThemeManager, QString, TRIV, current, TRIV, setCurrent);
    BINDABLE_PROP_RO(ThemeManager, ControlTheme *, TRIV, currentTheme);

signals:
    void themesChanged();

private:
    explicit ThemeManager(QObject *parent = nullptr);

    QProperty<int> m_themeUpdateTrigger;
    ControlTheme *m_themeFallback = new ControlTheme(this);
};
