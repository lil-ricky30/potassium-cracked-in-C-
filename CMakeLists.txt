cmake_minimum_required(VERSION 3.20)
project(Potassium VERSION 2.0.0 LANGUAGES CXX)

if(NOT WIN32)
    message(FATAL_ERROR "Potassium currently builds for Windows only.")
endif()

add_executable(Potassium WIN32
    src/main.cpp
    src/resources.rc
)

target_compile_features(Potassium PRIVATE cxx_std_17)
target_compile_definitions(Potassium PRIVATE UNICODE _UNICODE WIN32_LEAN_AND_MEAN NOMINMAX)
target_link_libraries(Potassium PRIVATE comctl32 comdlg32 gdi32 user32)

if(MSVC)
    target_compile_options(Potassium PRIVATE /W4 /permissive-)
endif()

set_target_properties(Potassium PROPERTIES
    OUTPUT_NAME "Potassium"
    WIN32_EXECUTABLE TRUE
)
