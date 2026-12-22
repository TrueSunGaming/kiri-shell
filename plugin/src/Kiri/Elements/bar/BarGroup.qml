import KiriPlugin.Controls
import QtQuick
import QtQuick.Layouts
import Quickshell

RowLayout {
    id: root

    signal select(item: BarItem)
    signal deselect(item: var)

    required property PanelWindow menuBar
    required property list<var> items

    property ControlTheme theme: ThemeManager.currentTheme

    spacing: theme.sizeMicro

    Repeater {
        model: root.items

        delegate: BarItem {
            id: barItem

            required property var modelData

            theme: root.theme

            itemName: typeof modelData == "string" ? modelData : ""
            contentOverride: modelData instanceof Item ? modelData : null
            menuBar: root.menuBar

            Layout.fillHeight: true
            Layout.topMargin: theme.sizeMicro
            Layout.bottomMargin: Layout.topMargin

            onSelectedChanged: {
                if (selected)
                    root.select(this);
                else
                    root.deselect(this);
            }

            Component.onDestruction: root.deselect(this)
        }
    }
}
