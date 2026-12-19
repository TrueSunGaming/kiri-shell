pragma Singleton

import KiriPlugin.Color
import KiriPlugin.Controls
import QtQuick
import Quickshell
import qs.services

Singleton {
    id: root

    property alias palette: _palette

    readonly property real accentHue: Config.data.style.colors.accentHue / 360
    readonly property real accentSaturation: Config.data.style.colors.accentSaturation
    readonly property real accentLightness: Config.data.style.colors.accentLightness
    readonly property color accent: Qt.hsla(accentHue, accentSaturation, accentLightness, 1)

    ColorPalette {
        id: _palette
        seed: root.accent
        tintStrength: Config.data.style.glass.tintBase
        strongTintStrength: Config.data.style.glass.tintStrong
        baseLightness: Config.data.style.glass.brightness
        glassBorderOpacity: Config.data.style.glass.borderOpacity
    }

    ControlTheme {
        name: "default"

        palette: _palette
        fontSize: 12
        sizeRatio: 1.618

        Component.onCompleted: makeCurrent()
    }

    readonly property color text: OklchUtil.onColor(palette.glassBackground)
    readonly property color secondaryText: OklchUtil.secondaryOnColor(palette.glassBackground)
    readonly property color disabledText: OklchUtil.disabledOnColor(palette.glassBackground)

    readonly property color error: Qt.hsla(0, 0.8, 0.5, 1)

    readonly property real glassBrightness: Config.data.style.glass.brightness
    readonly property real glassOpacity: Config.data.style.glass.opacity
    readonly property color baseShield: Qt.rgba(glassBrightness, glassBrightness, glassBrightness, glassOpacity)
    readonly property real shieldTint: Config.data.style.glass.tintBase
    // readonly property color shield: createAccentShield(shieldTint)
    readonly property color shield: palette.glassBackground
    readonly property color subShield: createSubShield(shield)
    readonly property real accentShieldTint: Config.data.style.glass.tintStrong
    // readonly property color accentShield: createAccentShield(accentShieldTint)
    readonly property color accentShield: palette.accentGlassBackground
    readonly property color accentSubShield: createSubShield(accentShield)

    readonly property real glassBorderOpacity: 0.5

    readonly property color popupGradStart: Qt.alpha("#202020", 0.4)
    readonly property color popupGradEnd: Qt.alpha("#282828", 0.45)

    function tintConstAlpha(base: color, tint: color): color {
        return Qt.alpha(Qt.tint(base, tint), base.a);
    }

    function createShield(dark: real, light: real): color {
        const alpha = dark + light;
        const brightness = light / alpha;
        return Qt.rgba(brightness, brightness, brightness, alpha / 3 + 0.33);
    }

    function createSubShield(shield: color): color {
        return Qt.alpha(shield, shield.a / 2);
    }

    function createAccentShield(tint: real): color {
        return tintConstAlpha(baseShield, Qt.alpha(accent, tint));
    }

    function createGlassBorder(shield: color): color {
        void palette.glassBorderOpacity;
        return palette.glassBorder(shield);
    }

    function blendColor(c1: color, c2: color, ratio: real): color {
        const r = c1.r * c1.a + c2.r * c2.a;
        const g = c1.g * c1.a + c2.g * c2.a;
        const b = c1.b * c1.a + c2.b * c2.a;
        const a = c1.a + c2.a;
        return Qt.rgba(r / a, g / a, b / a, a);
    }

    function toHex(color: color): string {
        const a = Math.round(color.a * 255).toString(16).padStart(2, "0");
        const r = Math.round(color.r * 255).toString(16).padStart(2, "0");
        const g = Math.round(color.g * 255).toString(16).padStart(2, "0");
        const b = Math.round(color.b * 255).toString(16).padStart(2, "0");
        return `#${a}${r}${g}${b}`;
    }
}
