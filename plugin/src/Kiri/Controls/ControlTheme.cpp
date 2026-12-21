#include "ControlTheme.hpp"

#include <Kiri/Color/OklchUtil.hpp>

#include "ThemeManager.hpp"

#define COLOR_VARIANTS_DEF(name, Name)                                                        \
    m_on##Name.setBinding([this] { return OklchUtil::onColor(m_##name); });                   \
    m_secondaryOn##Name.setBinding([this] { return OklchUtil::secondaryOnColor(m_##name); }); \
    m_disabledOn##Name.setBinding([this] { return OklchUtil::disabledOnColor(m_##name); });   \
    m_##name##Hover.setBinding([this] { return OklchUtil::hoverColor(m_##name); });           \
    m_##name##Active.setBinding([this] { return OklchUtil::activeColor(m_##name); });         \
    m_##name##Focus.setBinding([this] { return OklchUtil::focusColor(m_##name); });           \
    m_secondary##Name.setBinding([this] { return OklchUtil::secondaryColor(m_##name); });

ControlTheme::ControlTheme(QObject *parent) : QObject(parent) {
    setRelativeSizeBindings();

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

qreal ControlTheme::relativeSize(qreal base, qreal steps) const {
    return base * pow(m_sizeRatio, steps);
}

void ControlTheme::setRelativeSizeBinding(QBindable<qreal> prop, qreal steps) {
    prop.setBinding([this, steps] { return relativeSize(m_fontSize, steps); });
}

#define REL_SIZE(name, steps) setRelativeSizeBinding(QBindable<qreal>(&m_size##name), steps)
void ControlTheme::setRelativeSizeBindings() {
    REL_SIZE(Micro, -2.5);
    REL_SIZE(XXS, -1.5);
    REL_SIZE(XS, -1.0);
    REL_SIZE(S, -0.5);
    REL_SIZE(M, 0);
    REL_SIZE(L, 0.5);
    REL_SIZE(XL, 1.0);
    REL_SIZE(XXL, 1.5);
}
#undef REL_SIZE

