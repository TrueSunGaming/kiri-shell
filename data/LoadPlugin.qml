pragma Singleton

import KiriPlugin.Controls
import KiriPlugin.Elements
import QtQuick
import Quickshell
import Quickshell.Services.SystemTray
import Quickshell.Widgets

Singleton {
    Component.onCompleted: {
        void BarItems;
    }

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
}
