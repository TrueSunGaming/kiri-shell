#include "ThemeManager.hpp"

ThemeManager::ThemeManager(QObject *parent) : QObject(parent) {}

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
    if (name.isEmpty()) return;

    Entry prev = m_themes.value(name);

    QObject *originalParent = theme->parent();
    QJSEngine::ObjectOwnership ownership = QJSEngine::objectOwnership(theme);
    theme->setParent(this);
    QJSEngine::setObjectOwnership(theme, QJSEngine::CppOwnership);
    m_themes.insert(name, Entry{theme, originalParent, ownership});
    if (!prev.parent.isNull()) theme->setParent(originalParent);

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
