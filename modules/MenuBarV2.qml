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
        rightItems: ["system-tray", "audio", "media", "network", "battery", "date", "clock"]
    }

    property BarItem selectedItem: null
    readonly property bool someFocused: {
        const groups = [leftGroup, centerGroup, rightGroup];
        return groups.some(g => g.someFocused);
    }
    readonly property bool fullscreenActive: Hypr.getMonitor(currentScreen)?.activeWorkspace?.hasFullscreen ?? false
    readonly property bool contentVisible: !fullscreenActive || someFocused

    anchors {
        top: true
        left: true
        right: true
    }
    color: "transparent"
    surfaceFormat.opaque: false
    implicitHeight: Sizing.barSize
    WlrLayershell.layer: WlrLayer.Overlay
    WlrLayershell.namespace: "quickshell-xray"

    mask: Region {
        item: root.contentVisible ? content : null
    }

    GlassRectangle {
        id: content

        anchors.fill: parent
        visible: root.contentVisible
        border.color: "transparent"

        Rectangle {
            anchors.left: parent.left
            anchors.right: parent.right
            anchors.bottom: parent.bottom
            implicitHeight: 1
            color: Colors.createGlassBorder(parent.color)
        }

        MenuBarGroup {
            id: leftGroup
            anchors.left: parent.left
            anchors.leftMargin: theme.sizeMicro
            items: root.layout.leftItems
        }

        MenuBarGroup {
            id: centerGroup
            anchors.horizontalCenter: parent.horizontalCenter
            items: root.layout.centerItems
        }

        MenuBarGroup {
            id: rightGroup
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
