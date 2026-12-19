qt_add_qml_module(KiriColor
    URI KiriPlugin.Color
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
)
link_qt(KiriColor)
target_link_libraries(KiriColor PRIVATE KiriQsPlugin)