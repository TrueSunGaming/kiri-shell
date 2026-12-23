import QtQuick
import Quickshell
import Quickshell.Services.SystemTray
import Quickshell.Widgets
import qs.components

BaseBarItem {
    id: root

    property SystemTrayItem modelData

    property bool hidden: modelData == null

    Connections {
        target: root.menuBarItem

        function onTapped(): void {
            root.modelData?.activate();
            menuAnchor.open();
        }
    }

    IconImage {
        id: trayIcon
        source: root.modelData?.icon ?? ""
        implicitSize: root.theme.sizeL

        QsMenuAnchor {
            id: menuAnchor
            menu: root.modelData?.menu ?? null
            anchor.item: trayIcon
            anchor.edges: Edges.Bottom | Edges.Left
        }
    }
}
