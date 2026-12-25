import KiriPlugin.Color
import KiriPlugin.Controls
import KiriPlugin.Elements
import QtQuick
import QtQuick.Layouts
import Quickshell
import Quickshell.Services.Pam
import Quickshell.Wayland
import qs.components
import qs.data
import qs.services

WlSessionLock {
    id: root

    WlSessionLockSurface {
        id: surface

        readonly property ControlTheme theme: ThemeManager.currentTheme

        color: theme.palette.accent

        Rectangle {
            anchors.fill: parent
            color: "transparent"

            AnimGradShader {
                seedColor: surface.color
                speed: 1.5
                noiseScale: 2.5
            }
        }

        ColumnLayout {
            anchors.centerIn: parent

            spacing: 0

            PlaceholderImage {
                Layout.alignment: Qt.AlignHCenter
                Layout.preferredWidth: theme.relativeSize(theme.fontSize, 5.5)
                Layout.preferredHeight: width
                Layout.bottomMargin: theme.sizeMicro
                theme: surface.theme
                iconName: "person"
            }

            StyleText {
                Layout.fillWidth: true
                Layout.bottomMargin: theme.sizeM
                text: User.bothNames
                color: OklchUtil.onColor(surface.color)
                horizontalAlignment: Text.AlignHCenter
                bold: true
                font.pixelSize: theme.sizeXL
            }

            StyleText {
                Layout.fillWidth: true
                Layout.bottomMargin: theme.sizeMicro
                text: passwordInput.pamContext.message
                color: OklchUtil.onColor(surface.color)
                horizontalAlignment: Text.AlignHCenter
            }

            RowLayout {
                Layout.alignment: Qt.AlignHCenter

                PasswordField {
                    id: passwordInput

                    theme: surface.theme

                    field.horizontalAlignment: Text.AlignHCenter
                    field.focus: true

                    placeholder: "Enter password..."

                    onCompleted: result => {
                        if (result == PamResult.Success)
                            root.locked = false;
                    }
                }
            }
        }

        RowLayout {
            anchors.right: parent.right
            anchors.bottom: parent.bottom
            anchors.margins: surface.theme.sizeM

            IconButton {
                theme: surface.theme
                iconName: "logout"
                onTapped: Quickshell.execDetached("hyprshutdown")
                behindColor: surface.color
            }
        }

        WidgetGrid {
            anchors.fill: parent
            anchors.margins: surface.theme.sizeM

            behindColor: surface.color
            theme: surface.theme

            layout: WidgetLayout {
                id: widgetLayout

                readonly property var widgetConfig: Config.data.lockscreen.widgets

                onWidgetConfigChanged: loadFromConfig(widgetConfig)
            }
        }
    }
}
