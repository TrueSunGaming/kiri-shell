#include "ColorState.hpp"

ColorState::ColorState(QObject *parent) : QObject(parent) {
    m_usedBaseColor.setBinding([this] {
        QColor color = m_baseColor.value();
        return color.isValid() ? color : presetBase();
    });
    m_usedHoverColor.setBinding([this] {
        QColor color = m_hoverColor.value();
        return color.isValid() ? color : presetHover();
    });
    m_usedActiveColor.setBinding([this] {
        QColor color = m_activeColor.value();
        return color.isValid() ? color : presetActive();
    });
    m_usedFocusColor.setBinding([this] {
        QColor color = m_focusColor.value();
        return color.isValid() ? color : presetFocus();
    });
    m_currentColor.setBinding([this] { return determineCurrentColor(); });
}

QColor ColorState::determineCurrentColor() const {
    if (m_active && m_usedActiveColor.value().isValid()) return m_usedActiveColor;
    if (m_focus && m_usedFocusColor.value().isValid()) return m_usedFocusColor;
    if (m_hover && m_usedHoverColor.value().isValid()) return m_usedHoverColor;
    return m_usedBaseColor;
}

QColor ColorState::presetBase() const {
    Preset preset = m_preset.value();
    if (preset == Preset::None) return QColor("transparent");

    ColorPalette *palette = m_palette.value();
    if (palette == nullptr) return QColor();

    switch (preset) {
        case Preset::Button:
            return palette->accentDark();
        case Preset::TransparentButton:
            return QColor("transparent");
        default:
            return QColor();
    }
}

QColor ColorState::presetHover() const {
    ColorPalette *palette = m_palette.value();
    if (palette == nullptr) return QColor();

    switch (m_preset.value()) {
        case Preset::Button:
            return palette->buttonHover();
        case Preset::TransparentButton:
            return palette->transparentButtonHover();
        default:
            return QColor();
    }
}

QColor ColorState::presetActive() const {
    ColorPalette *palette = m_palette.value();
    if (palette == nullptr) return QColor();

    switch (m_preset.value()) {
        case Preset::Button:
            return palette->buttonActive();
        case Preset::TransparentButton:
            return palette->transparentButtonActive();
        default:
            return QColor();
    }
}

QColor ColorState::presetFocus() const {
    ColorPalette *palette = m_palette.value();
    if (palette == nullptr) return QColor();

    switch (m_preset.value()) {
        case Preset::Button:
            return palette->buttonFocus();
        case Preset::TransparentButton:
            return palette->transparentButtonFocus();
        default:
            return QColor();
    }
}
