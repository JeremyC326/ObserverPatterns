cmake_minimum_required(VERSION 3.16)
project(observer_cpp LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Sources
add_library(observer_lib
    src/IntSubject.cpp
    src/LoggingObserver.cpp
    src/StatsObserver.cpp
)
target_include_directories(observer_lib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)

# Demo executable (optional)
add_executable(observer_demo src/main.cpp)
target_link_libraries(observer_demo PRIVATE observer_lib)

# ---- Tests with Catch2 via FetchContent ----
include(CTest)
if (BUILD_TESTING)
  include(FetchContent)
  FetchContent_Declare(
    catch2
    GIT_REPOSITORY https://github.com/catchorg/Catch2.git
    GIT_TAG v3.6.0 # pin a stable version
  )
  FetchContent_MakeAvailable(catch2)

  # test_subjects (defines main)
  add_executable(test_subjects tests/test_subjects.cpp)
  target_link_libraries(test_subjects PRIVATE observer_lib Catch2::Catch2WithMain)
  add_test(NAME test_subjects COMMAND test_subjects)

  # test_observers (links without main: includes <catch_all.hpp> but no CATCH_CONFIG_MAIN here)
  add_executable(test_observers tests/test_observers.cpp)
  target_link_libraries(test_observers PRIVATE observer_lib Catch2::Catch2WithMain)
  add_test(NAME test_observers COMMAND test_observers)
endif()