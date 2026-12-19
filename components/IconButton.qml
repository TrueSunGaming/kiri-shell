import KiriPlugin.Color
import KiriPlugin.Controls
import QtQuick
import Quickshell
import Quickshell.Widgets
import qs.data

ThemeButton {
    id: root

    property string iconName
    property real iconSize: Sizing.sizeXXL

    transparent: true
    margin: Sizing.relative(iconSize, -4)
    radius: theme.sizeM

    content: MaterialIcon {
        id: icon
        iconName: root.iconName
        implicitSize: root.iconSize
        text.color: root.onColor
    }
}
