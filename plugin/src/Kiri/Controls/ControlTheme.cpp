#include "ControlTheme.hpp"

#include "ThemeManager.hpp"

#define COLOR_VARIANTS_DEF(name, Name)                                                          \
    m_on##Name.setBinding([this] { return OklchColor(m_##name).onColor(); });                   \
    m_secondaryOn##Name.setBinding([this] { return OklchColor(m_##name).secondaryOnColor(); }); \
    m_disabledOn##Name.setBinding([this] { return OklchColor(m_##name).disabledOnColor(); });   \
    m_##name##Hover.setBinding([this] { return OklchColor(m_##name).hoverColor(); });           \
    m_##name##Active.setBinding([this] { return OklchColor(m_##name).activeColor(); });         \
    m_##name##Focus.setBinding([this] { return OklchColor(m_##name).focusColor(); });

ControlTheme::ControlTheme(QObject *parent) : QObject(parent) {
    m_accentBg.setBinding([this] {
        ColorPalette *palette = m_palette.value();
        if (!palette) return QColor();
        return palette->accentDark();
    });
    COLOR_VARIANTS_DEF(accentBg, AccentBg);
}

void ControlTheme::registerSelf() {
    ThemeManager::instance()->registerTheme(m_name, this);
}

void ControlTheme::makeCurrent() {
    ThemeManager *manager = ThemeManager::instance();
    if (manager->getTheme(m_name) != this) registerSelf();
    manager->setCurrent(m_name);
}
