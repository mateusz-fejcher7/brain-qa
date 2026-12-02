cmake_minimum_required(VERSION 3.21)
project(BrainQA VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 6.8 REQUIRED COMPONENTS Quick QuickControls2 Network)
qt_standard_project_setup(REQUIRES 6.8)

qt_add_executable(appBrainQA src/main.cpp)

qt_add_qml_module(appBrainQA
    URI BrainQA
    VERSION 1.0
    QML_FILES qml/Main.qml
    SOURCES src/OllamaClient.h src/OllamaClient.cpp
)

# Prototype: the app reads the ai-data folder straight from the source tree.
# Override at runtime with the BRAIN_AI_DATA environment variable.
target_compile_definitions(appBrainQA PRIVATE
    AI_DATA_DIR="${CMAKE_CURRENT_SOURCE_DIR}/ai-data"
)

target_include_directories(appBrainQA PRIVATE src)

target_link_libraries(appBrainQA PRIVATE Qt6::Quick Qt6::QuickControls2 Qt6::Network)

set_target_properties(appBrainQA PROPERTIES
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)
