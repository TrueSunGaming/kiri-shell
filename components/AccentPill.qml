import KiriPlugin.Color
import KiriPlugin.Controls
import QtQuick
import Quickshell.Widgets
import qs.data

ThemeButton {
    id: root

    default property Item _content
    content: _content

    pill: true
    margin: theme.sizeXS
}
