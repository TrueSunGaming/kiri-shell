#include "ThemeManager.hpp"

#include <qlogging.h>

#include <QtLogging>

ThemeManager::ThemeManager(QObject *parent) : QObject(parent) {
    QObject::connect(this, &ThemeManager::themesChanged, [this] {
        qInfo("Themes changed, triggering update");
        m_themeUpdateTrigger = m_themeUpdateTrigger + 1;
    });

    m_currentTheme.setBinding([this] {
        (void)m_themeUpdateTrigger.value();

        ControlTheme *theme = getTheme(m_current);
        if (!theme) qWarning() << "Current theme" << m_current << "not found. Using fallback" << m_themeFallback;
        else qInfo() << "Setting current theme" << m_current << theme;

        return theme ? theme : m_themeFallback;
    });
}

ControlTheme *ThemeManager::getTheme(const QString &name) const {
    return lookupItem(name);
}

void ThemeManager::registerTheme(const QString &name, ControlTheme *theme) {
    if (registerItem(name, theme, "theme")) emit themesChanged();
}

ControlTheme *ThemeManager::removeTheme(const QString &name) {
    ControlTheme *theme = removeItem(name);
    if (theme) emit themesChanged();
    return theme;
}
