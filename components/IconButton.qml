import KiriPlugin
import QtQuick
import Quickshell
import Quickshell.Widgets
import qs.data

WrapperRectangle {
    id: root

    signal tapped

    property bool enabled: true
    property string iconName
    property real iconSize: Sizing.sizeXXL

    margin: Sizing.relative(iconSize, -4)
    radius: Sizing.relative(margin, 2)

    ColorState {
        id: colorState
        preset: ColorState.TransparentButton
        palette: Colors.palette
        hover: hoverHandler.hovered
        active: tapHandler.pressed
    }

    color: colorState.currentColor

    Behavior on color {
        ColorSpring {
            Spring {}
        }
    }

    MaterialIcon {
        id: icon
        iconName: root.iconName
        implicitSize: root.iconSize
        text.color: root.enabled ? Colors.palette.onColor(root.color) : Colors.palette.disabledOnColor(root.color)
    }

    HoverHandler {
        id: hoverHandler
        enabled: root.enabled
    }

    TapHandler {
        id: tapHandler
        enabled: root.enabled
        onTapped: root.tapped()
    }
}
