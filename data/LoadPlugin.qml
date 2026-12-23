pragma Singleton

import KiriPlugin.Controls
import KiriPlugin.Elements
import QtQuick
import Quickshell
import Quickshell.Services.SystemTray
import Quickshell.Widgets
import qs.modules.bar
import qs.modules.popups

Singleton {
    ControlTheme {
        name: "default"

        palette: Colors.palette
        fontSize: 12
        sizeRatio: 1.618

        Component.onCompleted: makeCurrent()
    }

    Instantiator {
        model: ScriptModel {
            values: Object.keys(Widgets.jsonData)
        }

        delegate: WidgetData {
            required property string modelData

            readonly property var data: Widgets.getData(modelData)

            name: modelData
            component: Qt.createComponent(Widgets.getComponentPath(modelData))
            defaultWidth: data.defaultWidth ?? 1
            defaultHeight: data.defaultHeight ?? 1

            Component.onCompleted: registerSelf()
        }
    }

    RegisterBarItem {
        name: "audio"
        delegate: AudioBarItem {}
        popupDelegate: VolumeControls {}
    }

    RegisterBarItem {
        name: "battery"
        delegate: BatteryBarItem {}
    }

    RegisterBarItem {
        name: "clock"
        delegate: ClockBarItem {}
        popupDelegate: ControlCenter {}
    }

    RegisterBarItem {
        name: "date"
        delegate: DateBarItem {}
    }

    RegisterBarItem {
        name: "media"
        delegate: MediaBarItem {}
        popupDelegate: MediaControls {}
    }

    RegisterBarItem {
        name: "network"
        delegate: NetworkBarItem {}
    }

    RegisterBarItem {
        name: "system-tray"

        model: SystemTray.items

        delegate: WrapperItem {
            id: trayItem

            required property SystemTrayItem modelData
            required property BarItem menuBarItem

            Connections {
                target: trayItem.menuBarItem

                function onTapped(): void {
                    trayItem.modelData.activate();
                    menuAnchor.open();
                }
            }

            IconImage {
                id: trayIcon
                source: trayItem.modelData.icon
                implicitSize: Sizing.sizeL

                QsMenuAnchor {
                    id: menuAnchor
                    menu: trayItem.modelData.menu
                    anchor.item: trayIcon
                    anchor.edges: Edges.Bottom | Edges.Left
                }
            }
        }
    }

    component RegisterBarItem: BarItemData {
        Component.onCompleted: registerSelf()
    }
}
