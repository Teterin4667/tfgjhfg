cmake_minimum_required(VERSION 3.20)
project(VORTEXTrainer LANGUAGES CXX)

if(NOT EXISTS "${CMAKE_SOURCE_DIR}/sdk/inc/script.h" OR
   NOT EXISTS "${CMAKE_SOURCE_DIR}/sdk/inc/natives.h" OR
   NOT EXISTS "${CMAKE_SOURCE_DIR}/sdk/lib/ScriptHookV.lib")
    message(FATAL_ERROR
      "Missing compatible Script Hook V SDK. Expected sdk/inc/script.h, sdk/inc/natives.h and sdk/lib/ScriptHookV.lib.")
endif()

add_library(VORTEXTrainer SHARED src/main.cpp)
target_include_directories(VORTEXTrainer PRIVATE sdk/inc)
target_link_libraries(VORTEXTrainer PRIVATE "${CMAKE_SOURCE_DIR}/sdk/lib/ScriptHookV.lib")
target_compile_features(VORTEXTrainer PRIVATE cxx_std_17)
target_compile_definitions(VORTEXTrainer PRIVATE WIN32_LEAN_AND_MEAN NOMINMAX)
set_target_properties(VORTEXTrainer PROPERTIES
    OUTPUT_NAME "VORTEXTrainer"
    PREFIX ""
    SUFFIX ".asi"
)
