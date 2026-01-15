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
  SIMDExperiments.BenchMark
  VERSION 1.0
  LANGUAGES CXX)


# Assuming OpenCV is installed and its path is known

#https://stackoverflow.com/questions/76813089/opencv-include-dirs-not-set-after-building-opencv-from-source


# --- Windows Example (Uncomment and adjust if building on Windows) ---
set(OPENCV_INSTALL_DIR "C:/Work/OpenCV/opencvgit/build/install/") # Adjust this path

set(SIMD_EXPERIMENTS_BENCHMARK_PROJECT "SIMDExperiments.BenchMark") 
set(SIMD_EXPERIMENTS_LIBRARY_PROJECT "SIMDExperiments.Library") 
SET (UTILS_INCLUDE_DIR "C:/Work/Projects/Utils/")


message(STATUS "BENCHMARK ${SIMD_EXPERIMENTS_BENCHMARK_PROJECT}")
message(STATUS "UTILS_INCLUDE_DIR ${UTILS_INCLUDE_DIR}")

 set(OPENCV_INSTALL_INCLUDE_DIRS     
     "${OPENCV_INSTALL_DIR}include/" # Depending on your OpenCV version structure
 )

 # For Windows, you'll often have a 'x64' or 'x86' folder under 'lib' and 'vcXX' (Visual Studio version)
 # And typically separate debug and release libraries
 set(OPENCV_INSTALL_LIB_DIR "${OPENCV_INSTALL_DIR}x64/vc17/lib") # Adjust vc16 for your VS version
 
 set(TBB_LIB_DIR "C:/Work/TBBbuild/msvc_19.44_cxx_64_md_release/")
 set(TBB_INCLUDE_DIR "C:/Work/TBB/include/")

 
 # Use a list for the base library names
set(OPENCV_BASE_LIBS
    opencv_core4120
	opencv_highgui4120
	opencv_imgcodecs4120
	opencv_imgproc4120
    # Add other modules as needed, WITHOUT 'd' suffix or version number
)



# Construct the list of libraries using generator expressions
# This is the key change for multi-config generators
set(OPENCV_LIBS_GENERATOR_EXPRESSIONS "")
foreach(lib_name IN LISTS OPENCV_BASE_LIBS)
    # This generator expression means:
    # If the configuration is "Debug", use "${lib_name}d"
    # Otherwise (e.g., Release, RelWithDebInfo), use "${lib_name}"
    list(APPEND OPENCV_LIBS_GENERATOR_EXPRESSIONS
        "$<$<CONFIG:Debug>:${lib_name}d>"  # Debug configuration gets 'd' suffix
        "$<$<NOT:$<CONFIG:Debug>>:${lib_name}>" # Other configurations don't
    )
endforeach() 



# If you set any CMAKE_ variables, that can go here.
# (But usually don't do this, except maybe for C++ standard)

# Find packages go here.

# You should usually split this into folders, but this is a simple example

# This is a "default" library, and will match the *** variable setting.
# Other common choices are STATIC, SHARED, and MODULE
# Including header files here helps IDEs but is not required.
# Output libname matches target name, with the usual extensions on your system

option(BUILD_STATIC_LIB "Build ${SIMD_EXPERIMENTS_LIBRARY_PROJECT} as a static library" OFF)
option(BUILD_TESTS "Build Tests" ON)
option(BUILD_PERF "Build Benchmark" ON)
SET (PROJECT_ROOT "C:/Work/Projects/C++/SIMDExperiments")
SET (PERF_SOURCE_DIR "${PROJECT_ROOT}/benchmark")
SET (PROJECT_INCLUDE_DIR "${PROJECT_ROOT}/library/include")
SET (UTILS_INCLUDE_DIR "C:/Work/Projects/Utils/")
SET (VCL_INCLUDE_DIR "C:/Work/Projects/version2-master/")
SET (MIPP_INCLUDE_DIR "C:/Work/Projects/LineMod/LineMod/MIPP/")


SET (MAGICENUM_INCLUDE_DIRS "C:/Users/Eduardo.Ballesteros/Downloads/magic_enum-master/include")



set(EXECUTABLE_BASE_OUTPUT_DIR "C:/Work/Projects/bin")






set(SIMD_EXPERIMENTS_BENCHMARK_SOURCES
 ${PERF_SOURCE_DIR}/Perf.cpp
  
)







	find_package(benchmark CONFIG REQUIRED)
	
	add_executable(${SIMD_EXPERIMENTS_BENCHMARK_PROJECT}
	${SIMD_EXPERIMENTS_BENCHMARK_SOURCES})
target_include_directories(${SIMD_EXPERIMENTS_BENCHMARK_PROJECT} PRIVATE ${MIPP_INCLUDE_DIR} ${VCL_INCLUDE_DIR} ${OPENCV_INSTALL_INCLUDE_DIRS} ${PROJECT_INCLUDE_DIR} ${UTILS_INCLUDE_DIR}  ${TBB_INCLUDE_DIR})
target_link_directories(${SIMD_EXPERIMENTS_BENCHMARK_PROJECT} PRIVATE ${BENCHMARK_LIBRARY_DIRS} ${OPENCV_INSTALL_LIB_DIR} ${TBB_LIB_DIR})
target_compile_definitions(${SIMD_EXPERIMENTS_BENCHMARK_PROJECT} PUBLIC
  WIN32
  _WINDOWS
  _CRT_SECURE_NO_WARNINGS
  HAVE_STD_REGEX
  HAVE_STEADY_CLOCK
  TEST_BENCHMARK_LIBRARY_HAS_NO_ASSERTIONS
  BENCHMARK_STATIC_DEFINE
)
MESSAGE(STATUS "BENCHMARK ON")
	target_link_libraries(${SIMD_EXPERIMENTS_BENCHMARK_PROJECT}  PRIVATE ${SIMD_EXPERIMENTS_LIBRARY_PROJECT} benchmark::benchmark benchmark::benchmark_main tbb12.lib  shlwapi ${OPENCV_LIBS_GENERATOR_EXPRESSIONS})
   
	set_target_properties(${SIMD_EXPERIMENTS_BENCHMARK_PROJECT} PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${EXECUTABLE_BASE_OUTPUT_DIR}/$<CONFIG>"
)

