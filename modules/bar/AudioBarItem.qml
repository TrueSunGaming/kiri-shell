import KiriPlugin.Elements
import qs.components
import qs.services

BaseBarItem {
    tooltip: `${Audio.sinkName} (${Audio.volume}%)`

    MaterialIcon {
        iconName: Audio.icon
    }
}
