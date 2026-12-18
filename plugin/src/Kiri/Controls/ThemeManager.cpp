#include "ThemeManager.hpp"

#include <qlogging.h>

#include <QtLogging>

ThemeManager::ThemeManager(QObject *parent) : QObject(parent) {
    QObject::connect(this, &ThemeManager::themesChanged, [&]() {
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

ThemeManager *ThemeManager::instance() {
    if (!s_instance) s_instance = new ThemeManager();
    return s_instance;
}

ThemeManager *ThemeManager::create(QQmlEngine *qmlEngine, QJSEngine *jsEngine) {
    Q_UNUSED(qmlEngine);
    Q_UNUSED(jsEngine);
    ThemeManager *inst = instance();
    QJSEngine::setObjectOwnership(inst, QJSEngine::CppOwnership);
    return inst;
}

ControlTheme *ThemeManager::getTheme(const QString &name) const {
    return m_themes.value(name, Entry{}).theme;
}

void ThemeManager::registerTheme(const QString &name, ControlTheme *theme) {
    if (!theme) return;
    if (name.isEmpty()) return qWarning("Cannot register theme with empty name");

    Entry prev = m_themes.value(name);

    QObject *originalParent = theme->parent();
    QJSEngine::ObjectOwnership ownership = QJSEngine::objectOwnership(theme);
    theme->setParent(this);
    QJSEngine::setObjectOwnership(theme, QJSEngine::CppOwnership);
    m_themes.insert(name, Entry{theme, originalParent, ownership});
    if (!prev.parent.isNull()) theme->setParent(originalParent);
    qInfo() << "Registered theme:" << name;

    if (prev.theme != theme) emit themesChanged();
}

ControlTheme *ThemeManager::removeTheme(const QString &name) {
    Entry entry = m_themes.value(name);
    if (entry.theme.isNull()) return nullptr;

    m_themes.remove(name);

    if (!entry.parent.isNull()) entry.theme->setParent(entry.parent);
    else entry.theme->deleteLater();

    QJSEngine::setObjectOwnership(entry.theme, entry.ownership);

    emit themesChanged();

    return entry.theme;
}
