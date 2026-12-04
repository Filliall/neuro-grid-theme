cmake_minimum_required(VERSION 3.20)
project(neurogrid-style VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets)

# Shared QStylePlugin library loaded by Qt6 and KDE Plasma 6 (kcm_style)
add_library(neurogrid6 MODULE
    neurogridplugin.h
    neurogridplugin.cpp
    neurogridstyle.h
    neurogridstyle.cpp
)

set_target_properties(neurogrid6 PROPERTIES
    PREFIX ""
    OUTPUT_NAME "neurogrid6"
)

target_link_libraries(neurogrid6 PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Widgets
)

# Optional standalone widget gallery preview tool (for visual testing)
option(BUILD_PREVIEW "Build neurogrid-preview widget showcase" ON)
if(BUILD_PREVIEW)
    add_executable(neurogrid-preview
        preview.cpp
        neurogridstyle.h
        neurogridstyle.cpp
    )
    target_link_libraries(neurogrid-preview PRIVATE
        Qt6::Core
        Qt6::Gui
        Qt6::Widgets
    )
endif()

# Install targets (defaults match KDE Plasma 6 on Orion OS / standard Linux)
include(GNUInstallDirs)
set(QT6_STYLE_PLUGIN_DIR "/usr/lib/plugins/styles" CACHE PATH "Qt6 style plugin directory")
set(KSTYLE_THEMES_DIR "/usr/share/kstyle/themes" CACHE PATH "KDE kstyle .themerc directory")

install(TARGETS neurogrid6
    LIBRARY DESTINATION "${QT6_STYLE_PLUGIN_DIR}"
)
install(FILES neuro-grid.themerc
    DESTINATION "${KSTYLE_THEMES_DIR}"
)
