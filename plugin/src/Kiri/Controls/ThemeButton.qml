import KiriPlugin
import KiriPlugin.Controls
import QtQuick

Rectangle {
    id: root

    signal tapped

    property Item content
    property bool enabled: true
    property real margin: 0
    property bool transparent: false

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
    readonly property color onColor: !enabled ? theme.palette?.onColor(color) : theme.palette?.disabledOnColor(color)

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

    implicitWidth: contentWrapper.implicitWidth + margin * 2
    implicitHeight: contentWrapper.implicitHeight + margin * 2

    Item {
        id: contentWrapper

        anchors.centerIn: parent

        implicitWidth: root.content.implicitWidth
        implicitHeight: root.content.implicitHeight

        children: [root.content]
    }
}
