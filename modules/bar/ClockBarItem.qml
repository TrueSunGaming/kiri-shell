import KiriPlugin.Controls
import QtQuick
import QtQuick.Layouts
import qs.components
import qs.services

BaseBarItem {
    id: root

    RowLayout {
        spacing: root.theme.sizeMicro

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
