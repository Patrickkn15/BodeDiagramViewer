cmake_minimum_required(VERSION 3.19)
project(BodeDiagramViewer LANGUAGES CXX)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets Charts)

qt_standard_project_setup()

qt_add_executable(BodeDiagramViewer
    WIN32 MACOSX_BUNDLE
    main.cpp
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui
    bodecalculator.h
    bodecalculator.cpp
    transferfunction.h
    transferfunction.cpp
    plotmanager.h
    plotmanager.cpp
    stabilityanalyzer.h
    stabilityanalyzer.cpp
    exportmanager.h
    exportmanager.cpp
)

target_link_libraries(BodeDiagramViewer
    PRIVATE
        Qt::Core
        Qt::Widgets
        Qt::Charts
)

install(TARGETS BodeDiagramViewer
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET BodeDiagramViewer
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})
