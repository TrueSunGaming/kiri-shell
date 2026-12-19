qt_add_qml_module(KiriQsPlugin
    URI KiriPlugin
    SOURCES
        qt_macros.hpp
)
link_qt(KiriQsPlugin)

add_subdirectory(Color)
add_subdirectory(Controls)