import QtQuick
import Quickshell
import Quickshell.Hyprland
import Quickshell.Widgets
import qs.data
import qs.modules

PopupWindow {
    id: root

    property PanelWindow menuBar
    property Item menuBarItem
    required property Item contentContainer

    property bool openAnyway: false
    property bool open: openAnyway
    property bool grabFocus: open

    visible: open
    anchor.item: menuBarItem
    anchor.rect.x: menuBarItem ? menuBarItem.width / 2 - width / 2 : 0
    anchor.rect.y: menuBarItem ? Sizing.barSize - menuBarItem.y : 0
    implicitWidth: Math.max(contentContainer.implicitWidth + 2, 1)
    implicitHeight: contentContainer.implicitHeight + contentContainer.anchors.topMargin + 2

    color: "transparent"
    surfaceFormat.opaque: false

    HyprlandFocusGrab {
        windows: root.menuBar ? [root.menuBar, root] : [root]
        active: root.grabFocus && root.menuBar != null && root.menuBarItem != null
        onCleared: {
            if (root.menuBarItem && root.menuBarItem.deselect)
                root.menuBarItem.deselect();
            else if (root.menuBarItem)
                root.menuBarItem.selected = false;
        }
    }
}
