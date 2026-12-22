import KiriPlugin
import KiriPlugin.Controls
import KiriPlugin.Elements
import QtQuick
import Quickshell

ThemeButton {
    id: root

    required property PanelWindow menuBar
    property string itemName
    property Item contentOverride: null
    property BarItemData barItem: BarItemManager.getBarItem(itemName)

    property bool selected: false

    function deselect(): void {
        selected = false;
    }

    Connections {
        target: BarItemManager

        function onBarItemsChanged() {
            root.barItem = BarItemManager.getBarItem(root.itemName);
        }
    }

    readonly property Loader baseContent: Loader {
        anchors.fill: parent

        sourceComponent: root.barItem?.component
    }

    content: contentOverride ?? baseContent

    visible: {
        if (contentOverride)
            return true;
        if (!baseContent.item)
            return false;
        return !baseContent.item.hidden;
    }

    Loader {
        id: popupLoader
        sourceComponent: root.barItem?.popupComponent

        Binding {
            target: popupLoader.item
            property: "menuBar"
            value: root.menuBar
            when: popupLoader.item?.hasOwnProperty("menuBar") ?? false
        }

        Binding {
            target: popupLoader.item
            property: "menuBarItem"
            value: root
            when: popupLoader.item?.hasOwnProperty("menuBarItem") ?? false
        }

        Binding {
            target: popupLoader.item
            property: "open"
            value: root.focused
            when: popupLoader.item?.hasOwnProperty("open") ?? false
        }
    }

    topMargin: 0
    bottomMargin: 0
    leftMargin: theme.sizeXXS
    pill: true
    transparent: true
    focused: selected || (popupLoader.item?.openAnyway ?? false)
}
