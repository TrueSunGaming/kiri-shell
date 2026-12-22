qt_add_qml_module(KiriQsPlugin
    URI KiriPlugin
    SOURCES
        Core/ItemHelper.hpp
        Core/ItemHelper.cpp
        Core/LookupSingleton.hpp
        Core/qt_macros.hpp
)
link_qt(KiriQsPlugin)
target_include_directories(KiriQsPlugin PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/..)
target_include_directories(KiriQsPlugin PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/Core)

add_subdirectory(Color)
add_subdirectory(Controls)
add_subdirectory(Elements)