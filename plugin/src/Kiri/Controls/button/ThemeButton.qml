import KiriPlugin.Color
import KiriPlugin.Controls
import QtQuick

Rectangle {
    id: root

    signal tapped

    property ControlTheme theme: ThemeManager.currentTheme

    property Item content
    property bool focused: false
    property bool enabled: true
    property bool useEnabledOnColor: false
    property real margin: theme.sizeM
    property real leftMargin: -1
    property real rightMargin: -1
    property real topMargin: -1
    property real bottomMargin: -1
    property bool transparent: false
    property bool pill: false
    property color behindColor: "transparent"

    readonly property bool hovered: hoverHandler.hovered

    radius: pill ? height / 2 : margin

    readonly property real _leftMargin: leftMargin >= 0 ? leftMargin : margin
    readonly property real _rightMargin: rightMargin >= 0 ? rightMargin : (pill ? _leftMargin : margin)
    readonly property real _topMargin: {
        void theme.sizeRatio;
        return topMargin >= 0 ? topMargin : (pill ? theme.relativeSize(_leftMargin, -1.5) : margin);
    }
    readonly property real _bottomMargin: bottomMargin >= 0 ? bottomMargin : (pill ? _topMargin : margin)

    ColorState {
        id: colorState

        baseColor: root.transparent ? "transparent" : root.theme.accentBg
        hoverColor: root.theme.accentBgHover
        activeColor: root.theme.accentBgActive
        focusColor: root.theme.accentBgFocus

        hover: hoverHandler.hovered
        active: tapHandler.pressed
        focus: root.focused
    }

    color: colorState.currentColor
    readonly property color onColor: (enabled || useEnabledOnColor) ? OklchUtil.onColor(color, behindColor) : OklchUtil.disabledOnColor(color, behindColor)

    Behavior on color {
        ColorSpring {}
    }

    TapHandler {
        id: tapHandler
        enabled: root.enabled
        onTapped: root.tapped()
    }

    HoverHandler {
        id: hoverHandler
        enabled: root.enabled
    }

    implicitWidth: contentWrapper.implicitWidth + _leftMargin + _rightMargin
    implicitHeight: contentWrapper.implicitHeight + _topMargin + _bottomMargin

    Item {
        id: contentWrapper

        anchors.fill: parent
        anchors.topMargin: root._topMargin
        anchors.bottomMargin: root._bottomMargin
        anchors.leftMargin: root._leftMargin
        anchors.rightMargin: root._rightMargin

        implicitWidth: root.content.implicitWidth
        implicitHeight: root.content.implicitHeight

        children: [root.content]
    }
}
