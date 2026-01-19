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
  DesignPatterns.GoF
  VERSION 1.0
  LANGUAGES CXX)


# Assuming OpenCV is installed and its path is known

#https://stackoverflow.com/questions/76813089/opencv-include-dirs-not-set-after-building-opencv-from-source

set(DESIGN_PATTERNS_LIBRARY_PROJECT "DesignPatterns.GoF")  
# --- Windows Example (Uncomment and adjust if building on Windows) ---
set(OPENCV_INSTALL_DIR "C:/Work/OpenCV/opencvgit/build/install/") # Adjust this path


SET (UTILS_INCLUDE_DIR "C:/Work/Projects/Utils/")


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

if(MSVC)
    # Set runtime library to Multi-threaded DLL (/MD or /MDd)
    #set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>DLL")

    # Alternatively, enforce explicitly:
    #set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreadedDLL")  # Release (/MD)
    #set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreadedDebugDLL")  # Debug (/MDd)
endif()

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

option(BUILD_STATIC_LIB "Build ${DESIGN_PATTERNS_LIBRARY_PROJECT} as a static library" OFF)


SET (PROJECT_ROOT ${CMAKE_CURRENT_LIST_DIR})
SET (PROJECT_FILES_DIR "${PROJECT_ROOT}/GoF")
SET (PROJECT_INCLUDE_DIR "${PROJECT_ROOT}/include")
SET (UTILS_INCLUDE_DIR "C:/Work/Projects/Utils/")
#SET (BOOST_INCLUDE_DIR "C:/Work/Software/boost_1_80_0")
SET (BOOST_INCLUDE_DIR "C:/Work/Software/boost_1_90_0")
SET (BOOST_LIB_DIR "C:/Work/Software/boost_1_90_0/lib64-msvc-14.3")

SET (BOOST_DI_INCLUDE_DIR "C:/Work/Projects/C++/di-cpp14/include/boost")




set(EXECUTABLE_BASE_OUTPUT_DIR "C:/Work/Projects/bin")


file(GLOB_RECURSE DESIGN_PATTERNS_LIBRARY_SOURCES "*.cpp" "${CMAKE_CURRENT_SOURCE_DIR}/")
file(GLOB_RECURSE DESIGN_PATTERNS_LIBRARY_HPP_SOURCES "*.hpp" "${CMAKE_CURRENT_SOURCE_DIR}/")






# Applies to all targets
if(MSVC)
    add_compile_options(/W4)
endif()

if(BUILD_STATIC_LIB)
  add_library(${DESIGN_PATTERNS_LIBRARY_PROJECT} STATIC ${DESIGN_PATTERNS_LIBRARY_SOURCES} ${DESIGN_PATTERNS_LIBRARY_HPP_SOURCES})
else()



  add_library(${DESIGN_PATTERNS_LIBRARY_PROJECT} SHARED  ${DESIGN_PATTERNS_LIBRARY_SOURCES} ${DESIGN_PATTERNS_LIBRARY_HPP_SOURCES})
endif()

# Link each target with other targets or add options, etc.

# Group files into folders
# Group files into folders for Visual Studio
if(MSVC)
    foreach(src ${DESIGN_PATTERNS_LIBRARY_SOURCES})
	MESSAGE(STATUS "foreach ${src}")
        get_filename_component(dir ${src} DIRECTORY)
        string(REPLACE "${CMAKE_CURRENT_SOURCE_DIR}/" "" dir ${dir})
        string(REPLACE "/" "\\" dir ${dir})
		
		MESSAGE(STATUS "foreach ${src} ${dir}")
        set_source_files_properties(${src} PROPERTIES VS_FILTER ${dir})
    endforeach()
endif()

MESSAGE(STATUS "ROOT ${DESIGN_PATTERNS_LIBRARY_PROJECT}  '${PROJECT_SOURCE_DIR}'")

MESSAGE(STATUS "INCLUDE ${DESIGN_PATTERNS_LIBRARY_PROJECT}  '${PROJECT_INCLUDE_DIR}'")


MESSAGE(STATUS "DEBUG: OPENCV_INSTALL_DIR is '${OPENCV_INSTALL_DIR}'")
 MESSAGE(STATUS "DEBUG: OPENCV_INSTALL_INCLUDE_DIRS is '${OPENCV_INSTALL_INCLUDE_DIRS}'")
 MESSAGE(STATUS "DEBUG: OPENCV_INSTALL_LIB_DIR is '${OPENCV_INSTALL_LIB_DIR}'")
target_include_directories(${DESIGN_PATTERNS_LIBRARY_PROJECT} PUBLIC ${BOOST_DI_INCLUDE_DIR} ${BOOST_INCLUDE_DIR} ${PROJECT_INCLUDE_DIR}  ${UTILS_INCLUDE_DIR} ${OPENCV_INSTALL_INCLUDE_DIRS} ${TBB_INCLUDE_DIR}  )
target_compile_definitions(${DESIGN_PATTERNS_LIBRARY_PROJECT} PRIVATE -DDesignPatternsLibrary_DLL_EXPORTS)
# Add library directories so the linker can find the .lib/.so/.dylib files
target_link_directories(${DESIGN_PATTERNS_LIBRARY_PROJECT} PUBLIC ${OPENCV_INSTALL_LIB_DIR} ${TBB_LIB_DIR} ${BOOST_LIB_DIR})
target_link_libraries(${DESIGN_PATTERNS_LIBRARY_PROJECT} PUBLIC ${OPENCV_LIBS_GENERATOR_EXPRESSIONS} tbb12.lib libboost_serialization-vc143-mt-x64-1_90.lib)
set_target_properties(${DESIGN_PATTERNS_LIBRARY_PROJECT} PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${EXECUTABLE_BASE_OUTPUT_DIR}/$<CONFIG>"
)

if(NOT BUILD_STATIC_LIB)
MESSAGE ("${DESIGN_PATTERNS_LIBRARY_PROJECT} PRIVATE -DDesignPatternsLibrary_DLL_EXPORTS")
 target_compile_definitions(${DESIGN_PATTERNS_LIBRARY_PROJECT} PRIVATE -DDesignPatternsLibrary_DLL_EXPORTS) 

endif()



