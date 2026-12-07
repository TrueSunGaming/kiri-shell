import QtQuick

Item {
    id: root

    property alias menu: contextMenu

    anchors.fill: parent

    HoverHandler {
        id: hover
    }

    ContextMenu {
        id: contextMenu
        anchorItem: root
        hoverHandler: hover
    }
}
