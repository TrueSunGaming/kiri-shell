qt_add_qml_module(KiriElements
    URI KiriPlugin.Elements
    QML_FILES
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
)
link_qt(KiriElements)
target_include_directories(KiriElements PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/widget)
target_link_libraries(KiriElements PRIVATE KiriQsPlugin)