# AGENTS.md

Guidance for working in this Quickshell config for Hyprland.

## Intent

This is a desktop shell, not a standalone app: it must stay quiet, legible over
arbitrary wallpapers and windows, and responsive without drawing attention to itself.
The aesthetic is **calm translucency, restrained motion, and geometric rhythm**. The
engineering style is **one source of truth for every design decision, small composable
pieces, declarative state, and per-monitor isolation**.

This document describes *how to work*, not *what the code currently contains*. The
source is always authoritative. If a file name, value, or API here disagrees with the
code, trust the code and update this document only if the underlying rule still holds.

## Orient yourself before editing

- Start at the QML entry point (`shell.qml` today) to see what is instantiated, how
  per-screen scopes are assembled, and what IPC surface is exposed. Do not assume a
  particular module is still wired in — check.
- Shared design tokens and system state are `pragma Singleton` types; per-object state
  adapters are lightweight `Scope` types; visual pieces are ordinary QML components
  and windows. Put new code in the matching layer.
- The Kiri QML plugin (`plugin/src/Kiri`, `KiriPlugin.*` imports) owns reusable color,
  animation, control-theme, and widget primitives/managers. Prefer extending those
  shared primitives over reimplementing the same logic in QML.
- Quickshell maps the config root (the directory containing the entry point) to the
  `qs` import prefix and each subdirectory to a dotted module (`qs.<dir>.<subdir>`).
  No `qmldir` files are needed. Verify against current imports if unsure.
- Before adding a helper, look for an existing owner of the concern. There is usually
  already a token, base component, service, adapter, or plugin primitive to extend.
- Ask early: is this state **global**, **per-monitor**, or **per-window/player**? The
  answer determines where it belongs and prevents cross-screen coupling.

## Design rules worth preserving

### Derive geometry, don't hardcode it

- A single relative scale should drive type sizes, spacing, radii, panel widths, and
  icon sizes. Use its `relative(base, steps)`-style helper with fractional and negative
  steps instead of literal pixel values.
- The `base` need not be the font size: derive panel width from screen width, a nested
  margin from its parent radius, a detail size from an icon size. Chaining relatives
  keeps nested elements proportional when the scale changes.
- Prefer coupled dimensions: height from width, margins from padding, radius from
  margin, panel width from viewport. A change to one token should reflow the shell
  coherently.
- Reserve raw pixels for genuine hairlines and rounding guards, and keep them local
  to the code that needs them. If a one-off constant becomes meaningful, promote it
  into the scale or token singleton rather than copying it around.

### Color and hierarchy

- Treat `data/Colors.qml` as the QML-facing color owner and `services/Config.qml` as
  the source of user-tunable style values. Derive palette/tokens from configured
  accent/glass values; do not hardcode ad-hoc colors in views.
- Prefer the OKLCH-based primitives for color work: `ColorPalette` for seed/glass
  palette roles, `OklchUtil` for static conversions and derived roles (`on*`,
  `secondary*`, `disabled*`, hover/active/focus, secondary tint), and `ColorState`
  for interaction-state selection. Use raw `Qt.*` color construction only at the
  config/interop edge.
- Keep color motion in OKLCH too. Use `ColorSpring` for `Behavior on color`/animated
  color transitions so hue/lightness/chroma movement stays coherent with the rest of
  the motion language.
- The accent is sparse: interactive state, selection, progress, and search highlights.
  Most of the UI should be neutral lightness and translucency.
- The frosted body is a translucent tinted surface plus a derived border. Keep the
  brightness/opacity/tint/border-opacity recipe centralized; derive borders from the
  actual surface color rather than painting separate opaque fills.
- Express hierarchy through lightness/alpha and weight, not additional hues. Derive
  secondary/disabled variants through the shared color utilities instead of inventing
  new literal shades.
- Before introducing a new color token, check whether an existing token or a derived
  variant of it already expresses the intent.

### The glass stack

The frosted look is a stack, not a single fill: a translucent shield, a fine light
border, a masked noise grain, and compositor-level blur.

- New surfaces should compose the existing glass primitives. Keep the mask that ties
  grain to surface shape; unmasked noise looks like dirt.
- Never paint an opaque background over a glass surface — it defeats the blur. Use
  transparent windows and non-opaque surfaces so the compositor can show through.
- Blur/xray behavior belongs to the Hyprland integration (layer rules injected at
  startup and after compositor config reload). Namespace conventions are part of the
  visual design: changing a window namespace can silently remove blur or xray.
- Noise is rendered from a compiled shader asset, not the GLSL source. Keep source and
  compiled artifact in sync; generated binaries are commonly ignored by version
  control, so a fresh checkout needs a shader-compilation step before the shell runs.

### One motion language

- Motion is spring-driven, not fixed-duration easing. Reuse the shared spring
  presets so the whole shell settles with the same feel.
- Model show/hide as a boolean state plus an `animProgress` value driven by a
  spring, then derive opacity, transform, and layout from the single progress value.
- Animate color changes with the shared OKLCH color-spring primitive rather than
  ad-hoc color animations, so color transitions share the same spring feel.
- Perspective/morph helpers should be reusable presets with explicit origin and
  per-edge scales. When a component inverts top/bottom scales, treat that as an
  intentional drop-in vs. expand-up distinction, not a cosmetic detail.
- Hover and press states may use slightly different damping or opacity, but should
  never switch to a different easing family.

### Typography and icons

- Route text through the shared text primitive so font, numeral features, variable
  weight, legibility shadow, and text metrics stay consistent. Use measured metrics
  for fixed-width labels (clocks especially) so content changes don't resize the UI.
- Icons are semantic names resolved through a central mapping with a raw-name
  fallback. Add new aliases to that mapping rather than embedding glyphs in views.
- Highlighted search matches should use the accent converted to a rich-text color by
  the existing helper, so highlighting follows accent changes automatically.

## Structural invariants

- **Per-screen by default.** The entry point maintains a scope per monitor. New
  panels belong in that scope, take the current screen as a required property, and
  resolve monitor-scoped state through the monitor adapter — never through a global
  "active monitor" lookup that can be wrong on multi-monitor setups.
- **Layers and input are intentional.** Each window picks a layer and namespace, uses
  a transparent/non-opaque surface, and constrains its input region. Fullscreen
  overlays should mask input and grab focus only while open, and release both on
  focus loss. Popups should anchor to their triggering item and clear selection when
  dismissed.
- **State ownership.** System integrations (compositor, audio, media, notifications,
  power, network, desktop entries, clocks, fonts, process helpers) live in singleton
  services. Shell-outs, file reads, and event subscriptions belong there or in
  scripts — not in views. Views consume bindings and emit user intent.
- **Controls are themed, not styled ad hoc.** Interactive controls should consume
  `ControlTheme` (via `ThemeManager`) and expose their state through `ColorState`/
  shared color utilities. Put control tokens/derived roles in the theme/palette
  layer; keep components focused on layout and behavior.
- **Plugin primitives are authoritative.** Color math, palette roles, themed control
  tokens, color springs, and widget lookup/layout/render data belong in the Kiri
  plugin when they are reusable. QML should compose them, not duplicate their rules.
- **Bindings over imperative updates.** Prefer declarative bindings; never overwrite
  one without restoring a binding afterward (user-driven slider edits are the classic
  case). Where an update must be forced, the codebase uses an explicit void/dependency
  read — keep that idiom and document why it exists.
- **Don't propagate known warts.** If you encounter suspicious conditions or FIXMEs,
  don't copy them into new code. Fix them deliberately when touching that area, or
  leave a clear note explaining why they remain.

## Code style

- Use loose equality (`==` / `!=`) for ordinary comparisons. Reserve strict equality
  (`===` / `!==`) for cases where operands can have different types and that
  distinction is the point of the check.
- Don't write comments. Prefer clear names, small scopes, and structure that explains
  itself; add a comment only when the user explicitly asks for one.

## Where to make common changes

Find the owner by responsibility; treat the names below as current landmarks to
verify, not as a fixed map.

| Concern | Look for |
| --- | --- |
| Palette, accent, translucency recipe | `data/Colors.qml`, `services/Config.qml` style values, Kiri color primitives (`ColorPalette`, `OklchUtil`, `ColorState`) |
| Control theming / interactive roles | `ControlTheme`, `ThemeManager`, themed control components (`ThemeButton`/`IconButton` pattern) |
| Spacing, type scale, panel dimensions | sizing token singleton |
| Frosted surfaces, grain, morphing, springs | glass components, shader directory, animation helpers, `ColorSpring`, compositor layer rules |
| Top bar, tray, status controls | main panel module and its popup components |
| Launcher and fuzzy search | active launcher module, fuzzy-search utility, IPC handler in the entry point |
| Notifications | notification service, display component, OSD panel, notification-center popup |
| Audio/media/power/wifi/compositor state | matching singleton service; per-object adapters for windows and players |
| Desktop widgets / grid layout | widget data/layout/render primitives in Kiri plugin, `modules/DesktopWidgets.qml`, `data/Widgets.qml`/`widgets.json` |
| Glyph aliases | icon mapping data |

## Adding something new

1. Decide global vs. per-monitor vs. per-object, and put state in the corresponding
   singleton, screen scope, or adapter.
2. Compose existing primitives and tokens. If you need a new size, derive it from the
   scale; if you need a new color, derive it from the palette/theme utilities; if you
   need motion, use the shared spring or `ColorSpring`.
3. For interactive controls, start from the themed control pattern: read tokens from
   `ControlTheme`, drive states with `ColorState`, and compute on/secondary/disabled
   colors through shared utilities.
4. For reusable non-visual logic (color math, theme/widget registries, layout/render
   data), add or extend a Kiri plugin primitive and keep QML as composition.
5. For any new window, set layer, namespace, transparency, mask/input region, and
   focus behavior deliberately.
6. Wire new per-screen UI into the entry-point scope so it appears on every monitor.
7. If you introduce a new semantic concept (icon, theme token, palette role, widget
   type), add it to the central mapping/token/registry rather than local constants.
8. Update this document only when the *rule* changes — not to mirror implementation
   details that the source already expresses better.

## Workflow and verification

- Run from the config root; relative paths are used for scripts, shaders, and assets.
- After editing shader source, regenerate the compiled artifact and reload. A plain
  reload typically restarts the shell and clears its QML cache; check the current
  scripts before relying on that.
- Use the entry point's IPC surface to drive the launcher/key overlay when testing.
- There is no automated test suite. Verify behavior, not pixels: correct rendering on
  every monitor, input only where intended, open/close and focus-grab behavior,
  mutually exclusive notification surfaces, empty and multi-item media states,
  status OSD on the focused monitor, and glass/blur surviving a compositor reload.
- Watch the console for binding loops, missing properties, and shader errors.

## Final review checklist

- No magic numbers where a scale/token exists.
- No opaque fills over frosted surfaces; masks intact.
- Springs/`ColorSpring` reused; progress-driven animation.
- Colors derived via palette/theme/Oklch utilities, not ad-hoc literals.
- Multi-monitor safe; correct layer/namespace/input/focus.
- Side effects in services/scripts/plugin managers, views declarative.
- Bindings preserved after user edits.
- New semantic values added to their central map/token/registry.
- Loose equality used unless the type distinction matters.
- No new comments.
- Source verified; this document changed only if guidance, not details, changed.
