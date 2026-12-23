import KiriPlugin
import KiriPlugin.Controls
import KiriPlugin.Elements
import QtQuick
import Quickshell

ThemeButton {
    id: root

    required property PanelWindow menuBar
    property Component contentComponent
    property Component popupComponent
    property var itemData

    property bool selected: false
    property bool selectable: {
        if (!baseContent.item)
            return false;
        if (!popupLoader.item)
            return baseContent.item.selectable ?? false;
        return !baseContent.item.hasOwnProperty("selectable") || baseContent.item.selectable;
    }

    function deselect(): void {
        selected = false;
    }

    content: Loader {
        id: baseContent

        anchors.fill: parent

        sourceComponent: root.contentComponent

        Binding {
            target: baseContent.item
            property: "menuBar"
            value: root.menuBar
            when: baseContent.item?.hasOwnProperty("menuBar") ?? false
        }

        Binding {
            target: baseContent.item
            property: "menuBarItem"
            value: root
            when: baseContent.item?.hasOwnProperty("menuBarItem") ?? false
        }

        Binding {
            target: baseContent.item
            property: "modelData"
            value: root.itemData
            when: baseContent.item?.hasOwnProperty("modelData") ?? false
        }

        Binding {
            target: baseContent.item
            property: "showTooltip"
            value: root.hovered && !popupLoader.item?.open
            when: baseContent.item?.hasOwnProperty("showTooltip") ?? false
        }
    }

    visible: {
        if (!baseContent.item)
            return false;
        return !baseContent.item.hidden;
    }

    Loader {
        id: popupLoader
        sourceComponent: root.popupComponent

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

        Binding {
            target: popupLoader.item
            property: "modelData"
            value: root.itemData
            when: popupLoader.item?.hasOwnProperty("modelData") ?? false
        }
    }

    topMargin: 0
    bottomMargin: 0
    leftMargin: theme.sizeXXS
    pill: true
    transparent: true
    focused: enabled && (selected || (popupLoader.item?.openAnyway ?? false))

    onTapped: selected = selectable && !selected
}
