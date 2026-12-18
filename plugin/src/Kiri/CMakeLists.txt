qt_add_qml_module(KiriQsPlugin
    URI KiriPlugin
    SOURCES
        ColorPalette.hpp
        ColorPalette.cpp
        ColorSpring.hpp
        ColorSpring.cpp
        ColorState.hpp
        ColorState.cpp
        OklchColor.hpp
        OklchColor.cpp
        OklchUtil.hpp
        OklchUtil.cpp
        qt_macros.hpp
)
link_qt(KiriQsPlugin)

add_subdirectory(Controls)