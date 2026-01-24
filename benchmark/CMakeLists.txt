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
  DesignPatterns.BenchMark
  VERSION 1.0
  LANGUAGES CXX)




set(DESIGN_PATTERNS_BENCHMARK_PROJECT "DesignPatterns.BenchMark") 
set(DESIGN_PATTERNS_LIBRARY_PROJECT "DesignPatterns.GoF")    



set(EXECUTABLE_BASE_OUTPUT_DIR "C:/Work/Projects/bin")
SET (PROJECT_SOURCE_DIR ${CMAKE_CURRENT_LIST_DIR})



set(DESIGN_PATTERNS_BENCHMARK_SOURCES
 ${PROJECT_SOURCE_DIR}/Perf.cpp
 ${PROJECT_SOURCE_DIR}/ProductData.cpp
 ${PROJECT_SOURCE_DIR}/include/ProductData.hpp
  
)







	find_package(benchmark CONFIG REQUIRED)
	
	add_executable(${DESIGN_PATTERNS_BENCHMARK_PROJECT}
	${DESIGN_PATTERNS_BENCHMARK_SOURCES})
#target_include_directories(${DESIGN_PATTERNS_BENCHMARK_PROJECT} PRIVATE ${DESIGN_PATTERNS_LIBRARY_PROJECT} ${VCL_INCLUDE_DIR} ${OPENCV_INSTALL_INCLUDE_DIRS} ${PROJECT_INCLUDE_DIR} ${UTILS_INCLUDE_DIR}  ${TBB_INCLUDE_DIR})
#target_link_directories(${DESIGN_PATTERNS_BENCHMARK_PROJECT} PRIVATE ${BENCHMARK_LIBRARY_DIRS} ${OPENCV_INSTALL_LIB_DIR} ${TBB_LIB_DIR})
target_compile_definitions(${DESIGN_PATTERNS_BENCHMARK_PROJECT} PUBLIC
  WIN32
  _WINDOWS
  _CRT_SECURE_NO_WARNINGS
  HAVE_STD_REGEX
  HAVE_STEADY_CLOCK
  TEST_BENCHMARK_LIBRARY_HAS_NO_ASSERTIONS
  BENCHMARK_STATIC_DEFINE
)

	target_link_libraries(${DESIGN_PATTERNS_BENCHMARK_PROJECT}  PRIVATE ${DESIGN_PATTERNS_LIBRARY_PROJECT} benchmark::benchmark benchmark::benchmark_main tbb12.lib  shlwapi )
   
	set_target_properties(${DESIGN_PATTERNS_BENCHMARK_PROJECT} PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${EXECUTABLE_BASE_OUTPUT_DIR}/$<CONFIG>"
)

