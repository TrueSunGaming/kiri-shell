qt_add_qml_module(KiriControls
    URI KiriPlugin.Controls
    QML_FILES
        button/ThemeButton.qml
    SOURCES
        ControlTheme.hpp
        ControlTheme.cpp
        ThemeManager.hpp
        ThemeManager.cpp
)
link_qt(KiriControls)
target_link_libraries(KiriControls PRIVATE KiriQsPlugin KiriColor)