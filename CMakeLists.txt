# Almost all CMake files should start with this
# You should always specify a range with the newest
# and oldest tested versions of CMake. This will ensure
# you pick up the best policies.
cmake_minimum_required(VERSION 3.1...3.29)

# specify the C++ standard
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED True)


# This is your project statement. You should always list languages;
# Listing the version is nice here since it sets lots of useful variables
project(
  DesignPatterns
  VERSION 1.0
  LANGUAGES CXX)




# Applies to all targets
if(MSVC)
    add_compile_options(/W4)
endif()


# Include each subproject
add_subdirectory(library)
#add_subdirectory(console)
#add_subdirectory(benchmark)
add_subdirectory(tests)


if(CMAKE_BUILD_TYPE STREQUAL "Release")
    file(COPY ${CMAKE_CURRENT_SOURCE_DIR}/data DESTINATION ${CMAKE_CURRENT_BINARY_DIR}/Release)
endif()


