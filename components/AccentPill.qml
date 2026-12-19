import KiriPlugin.Color
import KiriPlugin.Controls
import QtQuick
import Quickshell.Widgets
import qs.data

ThemeButton {
    id: root

    property bool tappable: false
    enabled: tappable

    default property Item _content
    content: _content

    radius: Sizing.sizeM
    leftMargin: Sizing.relative(radius, -1.5)
    rightMargin: leftMargin
    topMargin: Sizing.relative(leftMargin, -1.5)
    bottomMargin: topMargin
}
