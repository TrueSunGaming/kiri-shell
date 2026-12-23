import KiriPlugin.Controls
import KiriPlugin.Elements
import Quickshell
import Quickshell.Widgets
import qs.components

WrapperItem {
    id: root

    property PanelWindow menuBar
    property BarItem menuBarItem
    property bool showTooltip

    readonly property ControlTheme theme: menuBarItem?.theme ?? ThemeManager.currentTheme

    property string tooltip: ""

    ToolTipWindow {
        anchorItem: root.menuBarItem
        text: root.tooltip
        open: root.showTooltip && root.tooltip
    }
}
