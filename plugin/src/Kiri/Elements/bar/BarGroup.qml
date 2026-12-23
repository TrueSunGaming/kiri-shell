import KiriPlugin.Controls
import KiriPlugin.Elements
import QtQuick
import QtQuick.Layouts
import Quickshell

RowLayout {
    id: root

    signal select(item: BarItem)
    signal deselect(item: var)

    required property PanelWindow menuBar
    required property list<string> items

    property list<BarItem> renderedItems
    readonly property bool someFocused: renderedItems.some(i => i?.focused ?? false)

    property ControlTheme theme: ThemeManager.currentTheme

    property bool barItemDataUpdate: false

    Connections {
        target: BarItemManager

        function onBarItemsChanged(): void {
            root.barItemDataUpdate = !root.barItemDataUpdate;
        }
    }

    spacing: theme.sizeMicro

    Repeater {
        model: root.items

        delegate: Repeater {
            id: innerRepeater

            required property string modelData

            property BarItemData barItemData: {
                void root.barItemDataUpdate;
                return BarItemManager.getBarItem(modelData);
            }

            model: barItemData ? (barItemData.model ?? 1) : 0

            delegate: BarItem {
                id: barItem

                required property var modelData

                itemData: modelData
                theme: root.theme
                menuBar: root.menuBar
                contentComponent: innerRepeater.barItemData?.delegate ?? null
                popupComponent: innerRepeater.barItemData?.popupDelegate ?? null

                Layout.fillHeight: true
                Layout.topMargin: theme.sizeMicro
                Layout.bottomMargin: Layout.topMargin

                onSelectedChanged: {
                    if (selected)
                        root.select(barItem);
                    else
                        root.deselect(barItem);
                }

                Component.onCompleted: {
                    if (!root.renderedItems.includes(barItem))
                        root.renderedItems.push(barItem);
                }

                Component.onDestruction: {
                    root.deselect(barItem);

                    const idx = root.renderedItems.indexOf(barItem);
                    if (idx >= 0)
                        root.renderedItems.splice(idx, 1);
                }
            }
        }
    }
}
