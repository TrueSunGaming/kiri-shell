import KiriPlugin.Controls
import QtQuick.Layouts
import Quickshell.Widgets
import qs.components
import qs.services

WrapperItem {
    readonly property bool hidden: !Power.showBattery

    RowLayout {
        spacing: ThemeManager.currentTheme.sizeMicro

        MaterialIcon {
            iconName: Power.batteryIcon
        }

        StyleText {
            id: batteryPercentage

            visible: Power.percentage < 100 || !Power.charging
            text: `${Power.percentage}%`
        }
    }
}
