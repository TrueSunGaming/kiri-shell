set(QT_NO_PRIVATE_MODULE_WARNING ON)

find_package(Qt6 REQUIRED COMPONENTS Core Gui Qml Quick QuickPrivate)

function(link_qt arg_TARGET)
    target_link_libraries(
        ${arg_TARGET}
        PRIVATE
        Qt6::Core
        Qt6::Gui
        Qt6::Qml
        Qt6::Quick
        Qt6::QuickPrivate
    )
endfunction()