cmake_minimum_required(VERSION 3.16)

project(Codex_GUI VERSION 0.1 LANGUAGES CXX)

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets)

set(PROJECT_SOURCES
        main.cpp
        mainwindow.cpp
        mainwindow.h
        mainwindow.ui
)

if(${QT_VERSION_MAJOR} GREATER_EQUAL 6)
    qt_add_executable(Codex_GUI
        MANUAL_FINALIZATION
        ${PROJECT_SOURCES}
        vuecarte.h vuecarte.cpp
        vuepartie.h vuepartie.cpp
        vueparametres.h vueparametres.cpp
        vuescores.h vuescores.cpp
        vueobjectifs.h vueobjectifs.cpp
        vuefinpartie.h vuefinpartie.cpp
    )
endif()

target_link_libraries(Codex_GUI PRIVATE CoreLib Qt${QT_VERSION_MAJOR}::Widgets)

include(GNUInstallDirs)
install(TARGETS Codex_GUI
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

if(QT_VERSION_MAJOR EQUAL 6)
    qt_finalize_executable(Codex_GUI)
endif()

add_custom_command(TARGET Codex_GUI POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_SOURCE_DIR}/assets"
        "$<TARGET_FILE_DIR:Codex_GUI>/assets"
)

