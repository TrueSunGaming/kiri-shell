pragma Singleton

import KiriPlugin.Controls
import KiriPlugin.Elements
import QtQuick
import Quickshell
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
        component: AudioBarItem {}
        popupComponent: VolumeControls {}
    }

    RegisterBarItem {
        name: "battery"
        component: BatteryBarItem {}
    }

    RegisterBarItem {
        name: "clock"
        component: ClockBarItem {}
        popupComponent: ControlCenter {}
    }

    RegisterBarItem {
        name: "date"
        component: DateBarItem {}
    }

    RegisterBarItem {
        name: "media"
        component: MediaBarItem {}
        popupComponent: MediaControls {}
    }

    RegisterBarItem {
        name: "network"
        component: NetworkBarItem {}
    }

    component RegisterBarItem: BarItemData {
        Component.onCompleted: registerSelf()
    }
}
