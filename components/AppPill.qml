import QtQuick.Layouts
import Quickshell.Widgets
import qs.data

AccentPill {
    id: root

    property string appName
    property url appIcon
    property alias text: textItem

    enabled: false
    useEnabledOnColor: true

    RowLayout {
        spacing: Sizing.sizeMicro

        IconImage {
            source: root.appIcon
            visible: source != ""
            Layout.fillHeight: true
            Layout.preferredWidth: height
        }

        StyleText {
            id: textItem
            Layout.fillWidth: true
            text: root.appName
            color: root.onColor
        }
    }
}
