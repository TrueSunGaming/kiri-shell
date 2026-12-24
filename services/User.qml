pragma Singleton

import Quickshell
import Quickshell.Io

Singleton {
    id: root

    readonly property string name: Quickshell.env("USER")
    property string displayName: name
    readonly property string bothNames: name == displayName ? name : `${displayName} (${name})`

    Process {
        id: userProcess

        command: ["sh", "-c", "getent passwd \"$USER\" | cut -d ':' -f 5 | cut -d ',' -f 1"]
        running: true

        stdout: StdioCollector {
            onStreamFinished: {
                const name = text.trim();
                if (name)
                    root.displayName = name;
            }
        }
    }
}
