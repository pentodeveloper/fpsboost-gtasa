cmake_minimum_required(VERSION 3.20)
project(GTASA_Performance_Overdrive LANGUAGES CXX)

if(NOT WIN32)
  message(FATAL_ERROR "PerformanceOverdrive is a Windows ASI plugin.")
endif()

add_library(PerformanceOverdrive SHARED
  src/dllmain.cpp
  src/config.cpp
  src/logger.cpp
  src/worker_pool.cpp
)

target_compile_features(PerformanceOverdrive PRIVATE cxx_std_17)
target_compile_definitions(PerformanceOverdrive PRIVATE WIN32_LEAN_AND_MEAN NOMINMAX UNICODE _UNICODE)
target_link_libraries(PerformanceOverdrive PRIVATE Psapi)
set_target_properties(PerformanceOverdrive PROPERTIES PREFIX "" SUFFIX ".asi" OUTPUT_NAME "PerformanceOverdrive")

if(MSVC)
  target_compile_options(PerformanceOverdrive PRIVATE /W4 /permissive- /EHsc /utf-8)
endif()
