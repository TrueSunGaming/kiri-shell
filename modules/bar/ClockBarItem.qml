import KiriPlugin.Controls
import QtQuick
import QtQuick.Layouts
import Quickshell.Widgets
import qs.components
import qs.services

WrapperItem {
    RowLayout {
        spacing: ThemeManager.currentTheme.sizeMicro

        StyleText {
            text: Clock.long12hr
            verticalAlignment: Text.AlignVCenter
            bold: true
        }

        MaterialIcon {
            iconName: Notifs.notifIcon
        }
    }
}
