cmake_minimum_required(VERSION 3.21)
project(CADSketcher VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 REQUIRED COMPONENTS Core Widgets)
qt_standard_project_setup()

set(CAD_SOURCES
    src/main.cpp
    src/domain/Document.cpp
    src/commands/UndoRedoManager.cpp
    src/snap/SnapEngine.cpp
    src/tools/Tool.cpp
    src/tools/LineTool.cpp
    src/tools/CircleTool.cpp
    src/tools/ArcTool.cpp
    src/tools/SelectTool.cpp
    src/ui/MainWindow.cpp
    src/ui/ViewportWidget.cpp
    src/ui/LayerPanel.cpp
    src/io/DxfExporter.cpp
)

qt_add_executable(CADSketcher ${CAD_SOURCES})

target_include_directories(CADSketcher PRIVATE src)

target_link_libraries(CADSketcher PRIVATE Qt6::Core Qt6::Widgets)

target_compile_options(CADSketcher PRIVATE
    $<$<CXX_COMPILER_ID:MSVC>:/W4 /WX->
    $<$<NOT:$<CXX_COMPILER_ID:MSVC>>:-Wall -Wextra -Wpedantic>
)

option(BUILD_TESTING "Build unit tests" ON)
if(BUILD_TESTING)
    enable_testing()
    add_subdirectory(tests)
endif()
