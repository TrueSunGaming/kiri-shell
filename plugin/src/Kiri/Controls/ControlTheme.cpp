#include "ControlTheme.hpp"

#include "../Color/OklchUtil.hpp"
#include "ThemeManager.hpp"

#define COLOR_VARIANTS_DEF(name, Name)                                                        \
    m_on##Name.setBinding([this] { return OklchUtil::onColor(m_##name); });                   \
    m_secondaryOn##Name.setBinding([this] { return OklchUtil::secondaryOnColor(m_##name); }); \
    m_disabledOn##Name.setBinding([this] { return OklchUtil::disabledOnColor(m_##name); });   \
    m_##name##Hover.setBinding([this] { return OklchUtil::hoverColor(m_##name); });           \
    m_##name##Active.setBinding([this] { return OklchUtil::activeColor(m_##name); });         \
    m_##name##Focus.setBinding([this] { return OklchUtil::focusColor(m_##name); });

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
