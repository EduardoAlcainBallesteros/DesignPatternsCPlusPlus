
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
  DesignPatterns.Console
  VERSION 1.0
  LANGUAGES CXX)

set(DESIGN_PATTERNS_CONSOLE_PROJECT "DesignPatterns.Console") 
set(DESIGN_PATTERNS_LIBRARY_PROJECT "DesignPatterns.GoF")    


SET (PROJECT_SOURCE_DIR ${CMAKE_CURRENT_LIST_DIR})
SET (PROJECT_INCLUDE_DIR "${PROJECT_SOURCE_DIR}/include")




set(EXECUTABLE_BASE_OUTPUT_DIR "C:/Work/Projects/bin")

set(DESIGN_PATTERNS_CONSOLE_SOURCES
${PROJECT_SOURCE_DIR}/ConsoleExe.cpp

)


	# Include Google Test library
	add_executable(${DESIGN_PATTERNS_CONSOLE_PROJECT}  ${DESIGN_PATTERNS_CONSOLE_SOURCES}
	)


	target_link_libraries(${DESIGN_PATTERNS_CONSOLE_PROJECT}  PRIVATE  ${DESIGN_PATTERNS_LIBRARY_PROJECT} )

	set_target_properties(${DESIGN_PATTERNS_CONSOLE_PROJECT}  PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${EXECUTABLE_BASE_OUTPUT_DIR}/$<CONFIG>"
)


