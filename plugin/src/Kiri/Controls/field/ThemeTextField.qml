import KiriPlugin.Controls
import QtQuick
import QtQuick.Controls

ThemeButton {
    id: root

    signal submit

    property bool password: false
    property string placeholder

    readonly property string text: content.text
    property alias field: _field

    onTapped: content.forceActiveFocus()

    content: TextField {
        id: _field

        font {
            family: root.theme.fontFamily
            pixelSize: root.theme.fontSize
            features: {
                "tnum": 1,
                "lnum": 1
            }
            variableAxes: {
                "wght": root.theme.fontWeight
            }
        }

        padding: 0
        color: root.theme.onAccentBg
        placeholderTextColor: root.theme.secondaryOnAccentBg
        verticalAlignment: Text.AlignVCenter
        echoMode: root.password ? TextField.Password : TextField.Normal
        inputMethodHints: root.password ? Qt.ImhHiddenText : Qt.ImhNone

        placeholderText: root.placeholder

        background: null

        Keys.onReturnPressed: root.submit()
    }
}
