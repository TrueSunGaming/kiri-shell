import KiriPlugin.Color
import KiriPlugin.Controls
import QtQuick

Rectangle {
    id: root

    signal tapped

    property Item content
    property bool enabled: true
    property real margin: 0
    property real topMargin: -1
    property real bottomMargin: -1
    property real leftMargin: -1
    property real rightMargin: -1
    property bool transparent: false

    readonly property real _topMargin: topMargin >= 0 ? topMargin : margin
    readonly property real _bottomMargin: bottomMargin >= 0 ? bottomMargin : margin
    readonly property real _leftMargin: leftMargin >= 0 ? leftMargin : margin
    readonly property real _rightMargin: rightMargin >= 0 ? rightMargin : margin

    readonly property ControlTheme theme: ThemeManager.currentTheme

    ColorState {
        id: colorState

        baseColor: root.transparent ? "transparent" : root.theme.accentBg
        hoverColor: root.theme.accentBgHover
        activeColor: root.theme.accentBgActive

        hover: hoverHandler.hovered
        active: tapHandler.pressed
    }

    color: colorState.currentColor
    readonly property color onColor: enabled ? OklchUtil.onColor(color) : OklchUtil.disabledOnColor(color)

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
