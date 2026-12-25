import QtQuick
import QtQuick.Shapes
import qs.data

StyleText {
    id: root

    property bool border: true
    property bool noise: true

    color: Colors.shield
    style: Text.Normal
    layer.enabled: true

    Text {
        text: root.text ?? ""
        font: root.font
        color: "transparent"
        style: Text.Outline
        styleColor: Colors.createGlassBorder(root.color)
        visible: root.border
    }

    Text {
        id: maskText
        anchors.fill: parent
        text: root.text ?? ""
        font: root.font
        color: root.color
        style: root.style
        styleColor: root.styleColor
    }

    NoiseShader {
        maskItem: maskText
        visible: root.noise
    }
}
