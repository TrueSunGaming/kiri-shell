import KiriPlugin
import QtQuick
import Quickshell.Widgets
import qs.data

WrapperRectangle {
    id: root

    property bool tappable: false

    readonly property bool hovered: hover.hovered
    readonly property bool pressed: tap.pressed
    signal tapped

    radius: Sizing.sizeM
    leftMargin: Sizing.relative(radius, -1.5)
    rightMargin: leftMargin
    topMargin: Sizing.relative(leftMargin, -1.5)
    bottomMargin: topMargin

    ColorState {
        id: colorState
        preset: ColorState.Button
        palette: Colors.palette
        active: root.pressed
        hover: root.hovered
    }

    color: colorState.currentColor

    Behavior on color {
        ColorSpring {
            Spring {}
        }
    }

    HoverHandler {
        id: hover
        enabled: root.tappable
    }

    TapHandler {
        id: tap
        enabled: root.tappable
        onTapped: root.tapped()
    }
}
