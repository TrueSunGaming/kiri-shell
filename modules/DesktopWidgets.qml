import KiriPlugin.Elements
import QtQuick
import QtQuick.Effects
import QtQuick.Layouts
import Quickshell
import Quickshell.Hyprland
import Quickshell.Services.Mpris
import Quickshell.Wayland
import Quickshell.Widgets
import qs.components
import qs.data
import qs.modules.widgets
import qs.services
import qs.util

PanelWindow {
    id: root

    required property ShellScreen currentScreen
    screen: currentScreen

    readonly property Component loaderGridItemComponent: Qt.createComponent("../util/LoaderGridItem.qml")

    property bool desktopShown: Hypr.getMonitor(screen)?.floatingOnly ?? true
    property real animProgress: desktopShown ? 1 : 0

    Behavior on animProgress {
        Spring {}
    }

    anchors {
        top: true
        bottom: true
        left: true
        right: true
    }
    WlrLayershell.layer: WlrLayer.Bottom

    color: "transparent"
    surfaceFormat.opaque: false

    Item {
        anchors.fill: parent
        anchors.margins: Sizing.sizeM
        visible: root.animProgress > 0
        opacity: root.animProgress

        WidgetGrid {
            anchors.fill: parent

            layout: WidgetLayout {
                id: widgetLayout

                readonly property var widgetConfig: Config.data.desktop.widgets

                onWidgetConfigChanged: loadFromConfig(widgetConfig)
            }
        }

        TapHandler {
            acceptedButtons: Qt.RightButton
            onTapped: contextMenu.menu.openMenu(point.position)
        }

        ContextMenuHandler {
            id: contextMenu
        }
    }
}
