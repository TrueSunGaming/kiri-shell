import QtQuick
import qs.data

ShaderEffect {
    id: root

    anchors.fill: parent

    property color seedColor: Colors.accentShield
    property real hueSpreadDegrees: 120
    property real noiseScale: 1.0
    property real speed: 1.0
    property real time: 0
    readonly property vector2d resolution: Qt.vector2d(Math.max(width, 1), Math.max(height, 1))

    visible: width > 0 && height > 0

    fragmentShader: "qs:@/qs/shaders/anim_grad.frag.qsb"

    NumberAnimation on time {
        from: 0
        to: 10000
        duration: 10000 * 1000 / root.speed
        loops: Animation.Infinite
        running: root.speed > 0
    }
}
