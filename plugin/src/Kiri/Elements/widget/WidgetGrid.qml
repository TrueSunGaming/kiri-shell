import KiriPlugin.Controls
import QtQuick

Item {
    id: root

    required property WidgetLayout layout
    property real cellWidth: 32
    property real cellHeight: 32

    property color behindColor: "transparent"
    property ControlTheme theme: ThemeManager.currentTheme

    readonly property int gridWidth: Math.floor(width / cellWidth)
    readonly property int gridHeight: Math.floor(height / cellHeight)

    readonly property real containerWidth: gridWidth * cellWidth
    readonly property real containerHeight: gridHeight * cellHeight

    Item {
        anchors.centerIn: parent
        width: root.containerWidth
        height: root.containerHeight

        Repeater {
            id: widgetRepeater

            model: layout.items

            delegate: Item {
                id: widgetWrapper

                required property WidgetGridItem modelData

                WidgetRenderData {
                    id: renderData

                    item: widgetWrapper.modelData
                    gridWidth: root.gridWidth
                    gridHeight: root.gridHeight
                }

                x: renderData.x * root.cellWidth
                y: renderData.y * root.cellHeight
                width: renderData.outerWidth * root.cellWidth
                height: renderData.outerHeight * root.cellHeight

                Loader {
                    id: widgetLoader

                    anchors.centerIn: parent
                    width: renderData.innerWidth * root.cellWidth
                    height: renderData.innerHeight * root.cellHeight

                    sourceComponent: widgetWrapper.modelData.widget.component

                    Binding {
                        target: widgetLoader.item
                        property: "options"
                        value: widgetWrapper.modelData.options
                        when: widgetLoader.item?.hasOwnProperty("options") ?? false
                    }

                    Binding {
                        target: widgetLoader.item
                        property: "grid"
                        value: root
                        when: widgetLoader.item?.hasOwnProperty("grid") ?? false
                    }
                }
            }
        }
    }
}
