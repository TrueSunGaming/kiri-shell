pragma Singleton

import KiriPlugin.Elements
import QtQuick
import Quickshell
import Quickshell.Services.SystemTray
import qs.modules.bar
import qs.modules.popups

Singleton {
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
        delegate: SystemTrayBarItem {}
    }

    component RegisterBarItem: BarItemData {
        Component.onCompleted: registerSelf()
    }
}
