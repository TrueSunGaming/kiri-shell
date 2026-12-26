import Quickshell
import Quickshell.Wayland
import QtQuick
import qs.components
import qs.services

PanelWindow {
    id: root

    required property ShellScreen currentScreen
    screen: currentScreen

    anchors {
        top: true
        bottom: true
        left: true
        right: true
    }
    exclusionMode: ExclusionMode.Ignore
    mask: Region {}
    WlrLayershell.layer: WlrLayer.Background

    color: "black"

    FadeEffect {
        anchors.fill: parent

        component: Image {
            property string wallpaper

            source: wallpaper
            fillMode: Image.PreserveAspectCrop
        }

        stateProperty: "wallpaper"
        state: Qt.resolvedUrl(Config.data.desktop.wallpaper)
    }
}
