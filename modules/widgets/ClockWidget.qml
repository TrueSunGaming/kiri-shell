import KiriPlugin.Color
import KiriPlugin.Controls
import KiriPlugin.Elements
import QtQuick
import qs.components
import qs.data
import qs.services

Item {
    id: root

    property WidgetGrid grid: null
    readonly property ControlTheme theme: grid?.theme ?? ThemeManager.currentTheme
    property var options

    readonly property real spacing: options?.spacing ?? theme.sizeM
    readonly property bool showDate: options?.showDate ?? true
    readonly property bool showSeconds: options?.showSeconds ?? false
    readonly property string style: {
        const valid = ["text", "accent", "glass", "accent-glass"];
        if (!valid.includes(options?.style))
            return "accent-glass";
        return options.style;
    }

    readonly property bool glass: style.endsWith("glass")
    readonly property color color: {
        if (style == "text")
            return OklchUtil.onColor(grid?.behindColor ?? "transparent");
        if (style == "accent")
            return theme.accentBg;
        if (style == "glass")
            return theme.palette.glassBackground;
        if (style == "accent-glass")
            return theme.palette.accentGlassBackground;
        return "";
    }

    readonly property real fontSize: Math.floor((width / clockTest.trueWidth) * clockTest.font.pixelSize)
    readonly property real totalHeight: clock.trueHeight + spacing + day.trueHeight
    readonly property bool actuallyShowDate: showDate && totalHeight <= height

    StyleText {
        id: clockTest
        visible: false

        text: root.showSeconds ? "00:00:00 AM" : "00:00 AM"
        weightOverride: clock.weightOverride
    }

    Item {
        anchors.centerIn: parent
        implicitWidth: clock.trueWidth
        implicitHeight: root.actuallyShowDate ? root.totalHeight : clock.trueHeight

        DebugBorder {
            border.color: "orange"
        }

        ConfigText {
            id: clock

            anchors.horizontalCenter: parent.horizontalCenter
            anchors.top: parent.top
            anchors.topMargin: verticalCorrection

            metrics.text: root.showSeconds ? "00:00:00 AM" : "00:00 AM"
            text: root.showSeconds ? Clock.long12hr : Clock.short12hr
            // text: metrics.text
            weightOverride: Font.Black
            font.pixelSize: root.fontSize
        }

        ConfigText {
            id: day

            anchors.top: clock.bottom
            anchors.topMargin: verticalCorrection + clock.verticalCorrection + root.spacing
            anchors.horizontalCenter: clock.horizontalCenter

            visible: root.actuallyShowDate

            metrics.text: "Wednesday, September 30"
            text: Clock.longDate
            weightOverride: Font.ExtraBold
            font.pixelSize: root.theme.relativeSize(root.fontSize, -2.5) // never longer than time
        }
    }

    component ConfigText: GlassText {
        color: root.color
        border: root.glass
        noise: root.glass
    }
}
