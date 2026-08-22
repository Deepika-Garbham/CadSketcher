find_package(Qt6 REQUIRED COMPONENTS Core Test)

set(CMAKE_AUTOMOC ON)

add_executable(cad_tests
    test_snap.cpp
    test_commands.cpp
    test_geometry.cpp
)

target_include_directories(cad_tests PRIVATE ${CMAKE_SOURCE_DIR}/src)

target_link_libraries(cad_tests PRIVATE Qt6::Core Qt6::Test)

# Build the domain and command sources into the test target
target_sources(cad_tests PRIVATE
    ${CMAKE_SOURCE_DIR}/src/domain/Document.cpp
    ${CMAKE_SOURCE_DIR}/src/commands/UndoRedoManager.cpp
    ${CMAKE_SOURCE_DIR}/src/snap/SnapEngine.cpp
)

add_test(NAME CADTests COMMAND cad_tests)
