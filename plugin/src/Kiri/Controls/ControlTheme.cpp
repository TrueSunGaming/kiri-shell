#include "ControlTheme.hpp"

#include "ThemeManager.hpp"

ControlTheme::ControlTheme(QObject *parent) : QObject(parent) {}

void ControlTheme::registerSelf() {
    ThemeManager::instance()->registerTheme(m_name, this);
}

void ControlTheme::makeCurrent() {
    ThemeManager *manager = ThemeManager::instance();
    if (manager->getTheme(m_name) != this) registerSelf();
    manager->setCurrent(m_name);
}
