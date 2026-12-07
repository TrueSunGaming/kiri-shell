import QtQuick
import QtQuick.Layouts
import Quickshell
import Quickshell.Hyprland

PopupWindow {
    id: root

    required property Item anchorItem
    required property HoverHandler hoverHandler

    property bool open: false

    visible: content.animProgress > 0
    anchor.item: anchorItem
    implicitWidth: content.implicitWidth
    implicitHeight: content.implicitHeight

    color: "transparent"
    surfaceFormat.opaque: false

    function openMenu(): void {
        open = true;
        anchor.rect.x = hoverHandler.point.position.x;
        anchor.rect.y = hoverHandler.point.position.y;
    }

    function closeMenu(): void {
        open = false;
    }

    GlassContainer {
        id: content
        open: root.open
        morph.origin.x: 0
    }

    HyprlandFocusGrab {
        active: root.open
        windows: [root]
        onCleared: root.closeMenu()
    }
}
