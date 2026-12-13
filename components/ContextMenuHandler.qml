import QtQuick

Item {
    id: root

    property alias menu: contextMenu

    anchors.fill: parent

    ContextMenu {
        id: contextMenu
        anchorItem: root
    }
}
