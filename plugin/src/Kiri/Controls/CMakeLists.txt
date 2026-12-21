qt_add_qml_module(KiriControls
    URI KiriPlugin.Controls
    QML_FILES
        button/ThemeButton.qml
        widget/WidgetGrid.qml
    SOURCES
        widget/WidgetData.hpp
        widget/WidgetData.cpp
        widget/WidgetGridItem.hpp
        widget/WidgetGridItem.cpp
        widget/WidgetLayout.hpp
        widget/WidgetLayout.cpp
        widget/WidgetManager.hpp
        widget/WidgetManager.cpp
        widget/WidgetRenderData.hpp
        widget/WidgetRenderData.cpp
        ControlTheme.hpp
        ControlTheme.cpp
        ThemeManager.hpp
        ThemeManager.cpp
)
link_qt(KiriControls)
target_include_directories(KiriControls PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/button)
target_include_directories(KiriControls PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/widget)
target_link_libraries(KiriControls PRIVATE KiriQsPlugin KiriColor)