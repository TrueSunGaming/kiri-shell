import KiriPlugin.Color
import KiriPlugin.Controls
import KiriPlugin.Elements
import QtQuick
import Quickshell
import Quickshell.Wayland
import qs.components
import qs.data
import qs.services

PanelWindow {
    id: root

    required property ShellScreen currentScreen
    screen: currentScreen

    readonly property BarLayout layout: BarLayout {
        leftItems: []
        centerItems: []
        rightItems: ["audio", "media", "network", "battery", "date", "clock"]
    }

    property BarItem selectedItem: null

    anchors {
        top: true
        left: true
        right: true
    }
    color: "transparent"
    surfaceFormat.opaque: false
    implicitHeight: Sizing.barSize
    WlrLayershell.layer: selectedItem ? WlrLayer.Overlay : WlrLayer.Top
    WlrLayershell.namespace: "quickshell-xray"

    GlassRectangle {
        anchors.fill: parent
        border.color: "transparent"

        Rectangle {
            anchors.left: parent.left
            anchors.right: parent.right
            anchors.bottom: parent.bottom
            implicitHeight: 1
            color: Colors.createGlassBorder(parent.color)
        }

        MenuBarGroup {
            anchors.left: parent.left
            anchors.leftMargin: theme.sizeMicro
            items: root.layout.leftItems
        }

        MenuBarGroup {
            anchors.horizontalCenter: parent.horizontalCenter
            items: root.layout.centerItems
        }

        MenuBarGroup {
            anchors.right: parent.right
            anchors.rightMargin: theme.sizeMicro
            items: root.layout.rightItems
        }
    }

    component MenuBarGroup: BarGroup {
        anchors.top: parent.top
        anchors.bottom: parent.bottom

        menuBar: root

        onSelect: item => {
            if (root.selectedItem == item)
                return;
            if (root.selectedItem)
                root.selectedItem.selected = false;
            root.selectedItem = item;
        }

        onDeselect: item => {
            if (root.selectedItem == item)
                root.selectedItem = null;
        }
    }
}
