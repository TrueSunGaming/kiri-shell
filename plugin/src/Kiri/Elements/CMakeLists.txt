qt_add_qml_module(KiriElements
    URI KiriPlugin.Elements
    QML_FILES
        bar/BarGroup.qml
        bar/BarItem.qml
        widget/WidgetGrid.qml
    SOURCES
        bar/BarItemData.hpp
        bar/BarItemData.cpp
        bar/BarItemManager.hpp
        bar/BarItemManager.cpp
        bar/BarLayout.hpp
        bar/BarLayout.cpp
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
target_include_directories(KiriElements PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/bar)
target_include_directories(KiriElements PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/widget)
target_link_libraries(KiriElements PRIVATE KiriQsPlugin)