qt_add_qml_module(KiriQsPlugin
    URI KiriPlugin
    SOURCES
        ColorPalette.hpp
        ColorPalette.cpp
        hello.hpp
        hello.cpp
        OklchColor.hpp
        OklchColor.cpp
)

target_link_libraries(KiriQsPlugin PRIVATE Qt6::Core Qt6::Gui Qt6::Qml)