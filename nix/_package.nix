{
  lib,
  stdenv,
  cmake,
  ninja,
  pkg-config,
  qt6,
  quickshell,
  makeWrapper,
  src,
}:
stdenv.mkDerivation {
  pname = "kiri-shell";
  version = "0.1.0";
  inherit src;

  nativeBuildInputs = [
    cmake
    ninja
    pkg-config
    qt6.qtshadertools
    makeWrapper
  ];

  buildInputs = [
    qt6.qtbase
    qt6.qtdeclarative
    qt6.qtwayland
  ];

  dontWrapQtApps = true;

  configurePhase = ''
    runHook preConfigure
    cmake -S plugin -B plugin/build -G Ninja \
      -DCMAKE_BUILD_TYPE=Release \
      -DCMAKE_INSTALL_PREFIX="$out" \
      -DCMAKE_SKIP_BUILD_RPATH=ON
    runHook postConfigure
  '';

  buildPhase = ''
    runHook preBuild
    cmake --build plugin/build
    for src in shaders/*.frag; do
      [ -f "$src" ] || continue
      qsb --glsl "100 es,120,150" --hlsl 50 --msl 12 -o "$src.qsb" "$src"
    done
    runHook postBuild
  '';

  installPhase = ''
    runHook preInstall

    mkdir -p "$out/share/kiri-shell" "$out/lib/qt-6/qml" "$out/bin"

    cp -r shell.qml assets components data external modules scripts services util shaders "$out/share/kiri-shell/"
    chmod +x "$out/share/kiri-shell/scripts/"*.sh

    mkdir -p "$out/lib/qt-6/qml/KiriPlugin"

    cp plugin/build/KiriPlugin/KiriPlugin/qmldir \
      plugin/build/KiriPlugin/KiriPlugin/*.qmltypes \
      plugin/build/KiriPlugin/KiriPlugin/libKiriQsPluginplugin.so \
      "$out/lib/qt-6/qml/KiriPlugin/"

    install -Dm755 \
      "$(find plugin/build -type f -name 'libKiriQsPlugin.so' | head -1)" \
      "$out/lib/libKiriQsPlugin.so"

    makeWrapper ${quickshell}/bin/qs "$out/bin/kiri-shell" \
      --add-flags "-p $out/share/kiri-shell" \
      --prefix QML2_IMPORT_PATH : "$out/lib/qt-6/qml"

    makeWrapper ${quickshell}/bin/qs "$out/bin/kiri-ipc" \
      --add-flags "-p $out/share/kiri-shell ipc"

    makeWrapper ${quickshell}/bin/qs "$out/bin/kiri-launcher" \
      --add-flags "-p $out/share/kiri-shell ipc call launcher open"

    runHook postInstall
  '';

  preFixup = ''
    patchelf --add-rpath "$out/lib" "$out/lib/qt-6/qml/KiriPlugin/libKiriQsPluginplugin.so"
  '';

  meta = {
    description = "Desktop shell for Hyprland";
    homepage = "https://github.com/TrueSunGaming/kiri-shell";
    license = lib.licenses.gpl3Only;
    platforms = lib.platforms.linux;
    mainProgram = "kiri-shell";
  };
}
