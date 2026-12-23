import QtQuick.Layouts
import qs.components
import qs.services

BaseBarItem {
    id: root

    readonly property bool hidden: !Power.showBattery

    tooltip: `${Power.percentage}% (${Power.charging ? "plugged in" : "on battery"})`

    RowLayout {
        spacing: root.theme.sizeMicro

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
