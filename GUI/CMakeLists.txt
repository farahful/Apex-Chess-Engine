find_package(Qt6 REQUIRED COMPONENTS Widgets Svg)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

add_library(GUI STATIC
        resources.qrc
        include/board_square.hpp
        include/board_widget.hpp
        include/main_window.hpp
        src/board_square.cpp
        src/board_widget.cpp
        src/main_window.cpp
        include/promotion_dialog.hpp
        src/promotion_dialog.cpp
)

target_include_directories(GUI PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(GUI PUBLIC
        Board
        Moves
        Game
        Qt6::Widgets
        Qt6::Svg
)

# Workaround for CLion 2025.2 + Homebrew Qt 6.12 (JetBrains CPP-52382):
# Qt 6.12's include/Qt* forwarding stubs use #include_next, which CLion's
# code insight fails to resolve into macOS .framework bundles. Exposing the
# real framework Headers directly inside the build dir bypasses those stubs.
if(APPLE)
    set(_qt_inc_fix "${CMAKE_BINARY_DIR}/qt_headers")
    file(MAKE_DIRECTORY "${_qt_inc_fix}")
    get_filename_component(_qt_lib_dir "${Qt6_DIR}/../.." ABSOLUTE)
    foreach(_mod IN ITEMS QtCore QtGui QtWidgets QtSvg)
        set(_fw_headers "${_qt_lib_dir}/${_mod}.framework/Headers")
        if(EXISTS "${_fw_headers}")
            file(CREATE_LINK "${_fw_headers}" "${_qt_inc_fix}/${_mod}" SYMBOLIC)
            target_include_directories(GUI SYSTEM BEFORE PUBLIC "${_qt_inc_fix}/${_mod}")
        endif()
    endforeach()
    target_include_directories(GUI SYSTEM BEFORE PUBLIC "${_qt_inc_fix}")
endif()