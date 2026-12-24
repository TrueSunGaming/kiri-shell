qt_add_qml_module(KiriControls
    URI KiriPlugin.Controls
    QML_FILES
        button/ThemeButton.qml
        field/ThemeTextField.qml
    SOURCES
        ControlTheme.hpp
        ControlTheme.cpp
        ThemeManager.hpp
        ThemeManager.cpp
)
link_qt(KiriControls)
target_include_directories(KiriControls PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/button)
target_include_directories(KiriControls PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/field)
target_link_libraries(KiriControls PRIVATE KiriQsPlugin KiriColor)