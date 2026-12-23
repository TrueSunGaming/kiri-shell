# Kiri Shell

*霧 (pronounced きり, kee-ree) — mist/fog*

A frosted-glass, utilitarian desktop shell for Hyprland, built with Quickshell and a small C++/QML plugin.

## Showcase

<!--
    SHOWCASE SLOTS
    Drop your screenshots into assets/showcase/ and replace each italic placeholder
    line below with an image tag, for example:
      <img src="assets/showcase/desktop.png" width="640" alt="Desktop widgets and menu bar">
-->

<p align="center">
    <!-- Slot 1: desktop widgets + menu/status bar -->
    <em>Desktop widgets + menu/status bar — add screenshot</em>
</p>

<p align="center">
    <!-- Slot 2: app launcher / fuzzy finder -->
    <em>App launcher with fuzzy finder — add screenshot</em>
</p>

<p align="center">
    <!-- Slot 3: popups (volume, media, control center) -->
    <em>Status popups — add screenshot</em>
</p>

<p align="center">
    <!-- Slot 4: notifications / desktop widgets -->
    <em>Notifications and desktop widgets — add screenshot</em>
</p>

## Features

- Per-monitor menu/status bar with frosted glass, system tray, audio, media, network, battery, date, and clock
- App launcher with fuzzy search
- Desktop widgets
- Volume, media, and control-center popups
- Notification OSD
- Configurable accent and glass styling

## Dependencies

Build:

* Qt 6.12 (`qt6-base`, `qt6-declarative`, `qt6-svg`, `qt6-wayland`, `qt6-shadertools` for `qsb`)
* Quickshell 0.3.2
* CMake 3.16 and Ninja
* Just

Runtime:

* Hyprland with Lua config
* PipeWire and WirePlumber (audio)
* UPower (battery status)
* NetworkManager (network status)
* D-Bus (notifications, MPRIS media, system tray)
* An MPRIS-compatible media player (optional, for media widgets)

Install on Arch:

```sh
sudo pacman -S hyprland qt6-base qt6-declarative qt6-svg qt6-wayland qt6-shadertools \
  quickshell cmake ninja just \
  pipewire wireplumber upower networkmanager dbus
```

Enable the runtime services:

```sh
systemctl --user enable --now pipewire wireplumber
sudo systemctl enable --now upower NetworkManager
```

## Installation

### Manual

Clone the repo and add [reload.sh](/reload.sh) to Hyprland's autostart (it builds shaders and the plugin, then launches the shell):

```lua
-- ~/.config/hypr/hyprland.lua
hl.on("hyprland.start", function()
    hl.exec_cmd("/path/to/kiri/reload.sh")
end)
```

Bind the launcher to the IPC call:

```lua
hl.bind("SUPER + R", hl.dsp.exec_cmd("/path/to/kiri/ipc.sh launcher open"))
```

### Nix

The flake provides the `kiri-shell` package (which also wraps `kiri-ipc` and `kiri-launcher`) and an app for running directly:

```sh
nix run .                              # from a checkout
nix run github:TrueSunGaming/kiri-shell
nix profile install github:TrueSunGaming/kiri-shell
```

Or add it to a NixOS / home-manager configuration:

```nix
# flake.nix
inputs.kiri-shell.url = "github:TrueSunGaming/kiri-shell";
```

```nix
# NixOS
environment.systemPackages = [ inputs.kiri-shell.packages.${pkgs.system}.default ];

# home-manager
home.packages = [ inputs.kiri-shell.packages.${pkgs.system}.default ];
```

With the installed package, start the shell from Hyprland's autostart and bind the launcher:

```lua
hl.on("hyprland.start", function()
    hl.exec_cmd("kiri-shell")
end)

hl.bind("SUPER + R", hl.dsp.exec_cmd("kiri-launcher"))
```

On NixOS, also enable the runtime services (`services.pipewire.enable`, `services.upower.enable`, `services.NetworkManager.enable`).

## Configuration

Kiri Shell is configured in `~/.config/kiri-shell/config.json`, generated with default values on first run if missing. Set `CONFIG_DIR` to override the config folder, or run `>Settings Folder` in the app launcher to open it.

## Development

```sh
just build      # compile shaders and the Kiri QML plugin
just run        # build and launch
just restart    # rebuild, kill, and relaunch
just kill       # stop the shell
```

[AGENTS.md](/AGENTS.md) documents the architecture and conventions. `./tests/monitor_update.sh` checks for crashes when monitors are added or removed.
