import qs.components
import qs.services

BaseBarItem {
    readonly property int playerCount: Media.playerModel.values.length
    tooltip: `${playerCount} player${playerCount != 1 ? "s" : ""}`

    MaterialIcon {
        iconName: "media"
    }
}
