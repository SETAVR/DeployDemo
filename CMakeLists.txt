cmake_minimum_required(VERSION 3.21)
project(DeployDemo VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Gui Widgets Sql Network Svg)
qt_standard_project_setup()

qt_add_executable(DeployDemo WIN32
    main.cpp
    mainwindow.cpp mainwindow.h
    aboutdialog.ui
)
target_link_libraries(DeployDemo PRIVATE
    Qt6::Core Qt6::Gui Qt6::Widgets Qt6::Sql Qt6::Network Qt6::Svg
)
if(MSVC)
    target_compile_options(DeployDemo PRIVATE /utf-8)
endif()

qt_add_resources(DeployDemo "app_files"
    PREFIX "/"
    FILES icons/app.svg text/about.txt
)

install(TARGETS DeployDemo RUNTIME DESTINATION bin)
qt_generate_deploy_app_script(
    TARGET DeployDemo
    OUTPUT_SCRIPT deploy_script
    NO_TRANSLATIONS
)
install(SCRIPT ${deploy_script})
