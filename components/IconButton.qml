import KiriPlugin
import KiriPlugin.Controls
import QtQuick
import Quickshell
import Quickshell.Widgets
import qs.data

ThemeButton {
    id: root

    property bool enabled: true
    property string iconName
    property real iconSize: Sizing.sizeXXL

    transparent: true
    margin: Sizing.relative(iconSize, -4)
    radius: Sizing.relative(margin, 2)

    content: MaterialIcon {
        id: icon
        iconName: root.iconName
        implicitSize: root.iconSize
        text.color: root.onColor
    }
}
