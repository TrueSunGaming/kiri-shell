import KiriPlugin.Color
import KiriPlugin.Controls
import QtQuick
import QtQuick.Effects

Item {
    id: root

    property ControlTheme theme: ThemeManager.currentTheme
    property string iconName
    property alias image: img
    property real radius: theme.sizeM

    Item {
        id: content

        anchors.fill: parent
        visible: false

        Image {
            id: img
            anchors.fill: parent
            fillMode: Image.PreserveAspectCrop
            mipmap: true
            smooth: false
        }

        Rectangle {
            id: bgRect

            anchors.fill: parent
            color: root.theme.accentBg
            z: -1

            MaterialIcon {
                anchors.centerIn: parent
                iconName: root.iconName
                implicitSize: root.theme.relativeSize(bgRect.height, -1)
                text.color: OklchUtil.disabledOnColor(bgRect.color)
            }
        }
    }

    Rectangle {
        id: imageMask

        anchors.fill: parent
        layer.enabled: true
        layer.smooth: true

        radius: root.radius
        color: "white"
        visible: false
    }

    MultiEffect {
        anchors.fill: parent
        source: content
        maskEnabled: true
        maskSource: imageMask
        maskThresholdMin: 0.5
        maskSpreadAtMin: 1.0
    }
}
