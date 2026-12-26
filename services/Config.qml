pragma Singleton

import QtCore
import QtQuick
import Quickshell
import Quickshell.Io
import qs.util

Singleton {
    id: root

    readonly property string configFolderName: "kiri-shell"
    readonly property string configParentFolder: Quickshell.env("XDG_CONFIG_HOME") || StandardPaths.writableLocation(StandardPaths.ConfigLocation)
    readonly property string configDir: Quickshell.env("CONFIG_DIR") || `${configParentFolder}/${configFolderName}`

    readonly property Component jsonGridItemComponent: Qt.createComponent("../util/JsonGridItem.qml")

    property alias file: configFile
    property alias data: configData

    function openFolder(): void {
        Qt.openUrlExternally(configDir);
    }

    FileView {
        id: configFile
        path: root.configDir + "/config.json"
        watchChanges: true
        onLoaded: writeAdapter()
        onFileChanged: reload()
        onAdapterUpdated: writeAdapter()

        onLoadFailed: err => {
            if (err == FileViewError.FileNotFound) {
                writeAdapter();
                return;
            }
            console.error("Failed to load config: " + err.toString());
        }

        JsonAdapter {
            id: configData

            property JsonObject style: JsonObject {
                property JsonObject colors: JsonObject {
                    property real accentHue: 178
                    property real accentSaturation: 0.54
                    property real accentLightness: 0.48
                }

                property JsonObject font: JsonObject {
                    property string family: "SUSE"
                    property int normalWeight: 500
                    property int boldWeight: 700
                }

                property JsonObject glass: JsonObject {
                    property bool noiseEnabled: true
                    property real noiseIntensity: 0.35
                    property real tintBase: 0.07
                    property real tintStrong: 0.5
                    property real borderOpacity: 0.5
                    property real brightness: 0.2
                    property real opacity: 0.7
                }
            }

            property JsonObject desktop: JsonObject {
                property string wallpaper: ""
                property string wallpaperFolder: "~/Pictures"
                property var widgets: []
            }

            property JsonObject debug: JsonObject {
                property bool showBorders: false
            }

            property JsonObject launcher: JsonObject {
                property var customScripts: ({})
            }

            property JsonObject lockscreen: JsonObject {
                property var widgets: []
            }
        }
    }
}
