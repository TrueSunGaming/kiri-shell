//@ pragma UseQApplication

import Quickshell
import Quickshell.Hyprland
import Quickshell.Io
import QtQuick
import qs.data
import qs.modules
import qs.modules.apps
import qs.components
import qs.services

ShellRoot {
    id: root

    property list<Scope> screens
    readonly property Scope focusedScreen: screens.find(screen => Hyprland.focusedMonitor == Hyprland.monitorFor(screen.modelData)) ?? null

    Component.onCompleted: {
        void LoadPlugin;
    }

    Variants {
        model: Quickshell.screens

        delegate: Scope {
            id: screenScope

            required property ShellScreen modelData

            property Launcher launcher: i_launcher

            MenuBar {
                currentScreen: screenScope.modelData
            }

            Launcher {
                id: i_launcher
                currentScreen: screenScope.modelData
            }

            DesktopWidgets {
                currentScreen: screenScope.modelData
            }

            Wallpaper {
                currentScreen: screenScope.modelData
            }

            NotificationOSD {
                currentScreen: screenScope.modelData
            }

            Component.onCompleted: root.screens.push(this)
            Component.onDestruction: {
                const idx = root.screens.indexOf(this);
                if (idx >= 0)
                    root.screens.splice(idx, 1);
            }
        }
    }

    IpcHandler {
        target: "launcher"

        function open(): void {
            root.focusedScreen.launcher.open = true;
        }

        function close(): void {
            root.focusedScreen.launcher.open = false;
        }

        function toggle(): void {
            root.focusedScreen.launcher.open = !root.focusedScreen.launcher.open;
        }
    }

    Lockscreen {
        id: lock
    }

    IpcHandler {
        target: "lock"

        function lock(): void {
            lock.locked = true;
        }

        function getLocked(): bool {
            return lock.locked;
        }
    }

    readonly property Component settingsMenuComponent: SettingsMenu {}

    Scope {
        id: appContainer
    }

    IpcHandler {
        target: "settings"

        function open(): void {
            root.settingsMenuComponent.createObject(appContainer, {
                screen: root.focusedScreen.modelData
            });
        }

        function open_folder(): void {
            Config.openFolder();
        }

        function reload(): void {
            Config.file.reload();
        }
    }

    IpcHandler {
        target: "wallpaper"

        function open(): void {
        }
    }
}
