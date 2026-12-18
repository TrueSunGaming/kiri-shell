#include "ColorState.hpp"

ColorState::ColorState(QObject *parent) : QObject(parent) {
    m_currentColor.setBinding([this] { return determineCurrentColor(); });
}

QColor ColorState::determineCurrentColor() const {
    if (m_active && m_activeColor.value().isValid()) return m_activeColor;
    if (m_focus && m_focusColor.value().isValid()) return m_focusColor;
    if (m_hover && m_hoverColor.value().isValid()) return m_hoverColor;
    return m_baseColor;
}
