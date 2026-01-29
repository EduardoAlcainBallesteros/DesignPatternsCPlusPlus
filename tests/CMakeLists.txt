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
  DesignPatterns.GoF.Tests
  VERSION 1.0
  LANGUAGES CXX)

set(DESIGN_PATTERNS_GoF_TEST_PROJECT "DesignPatterns.GoF.Tests") 
set(DESIGN_PATTERNS_LIBRARY_PROJECT "DesignPatterns.GoF")  


SET (PROJECT_SOURCE_DIR ${CMAKE_CURRENT_LIST_DIR})
SET (PROJECT_INCLUDE_DIR "${PROJECT_SOURCE_DIR}/include")




set(EXECUTABLE_BASE_OUTPUT_DIR "C:/Work/Projects/bin")

set(DESIGN_PATTERNS_GoF_TEST_SOURCES
${PROJECT_SOURCE_DIR}/TestSingleton.cpp
${PROJECT_SOURCE_DIR}/TestBuilder.cpp
${PROJECT_SOURCE_DIR}/TestFactoryMethod.cpp
${PROJECT_SOURCE_DIR}/TestAbstractFactory.cpp
${PROJECT_SOURCE_DIR}/TestPrototype.cpp
${PROJECT_SOURCE_DIR}/TestAdapter.cpp
${PROJECT_SOURCE_DIR}/TestBridge.cpp
${PROJECT_SOURCE_DIR}/TestComposite.cpp
${PROJECT_SOURCE_DIR}/TestDecorator.cpp
${PROJECT_SOURCE_DIR}/TestFacade.cpp
${PROJECT_SOURCE_DIR}/TestFlyweight.cpp
${PROJECT_SOURCE_DIR}/TestNullObject.cpp
${PROJECT_SOURCE_DIR}/TestProxy.cpp
${PROJECT_SOURCE_DIR}/TestChainOfResponsibility.cpp
${PROJECT_SOURCE_DIR}/TestCommand.cpp
${PROJECT_SOURCE_DIR}/TestInterpreter.cpp
${PROJECT_SOURCE_DIR}/TestIterator.cpp
${PROJECT_SOURCE_DIR}/TestObserver.cpp
${PROJECT_SOURCE_DIR}/TestState.cpp
${PROJECT_SOURCE_DIR}/TestStrategy.cpp
${PROJECT_SOURCE_DIR}/TestTemplate.cpp
${PROJECT_SOURCE_DIR}/TestVisitor.cpp
)

find_package(GTest CONFIG REQUIRED)
MESSAGE(STATUS "TESTS ON")
	# Include Google Test library
	add_executable(${DESIGN_PATTERNS_GoF_TEST_PROJECT}  ${DESIGN_PATTERNS_GoF_TEST_SOURCES}
	)


	target_link_libraries(${DESIGN_PATTERNS_GoF_TEST_PROJECT}  PRIVATE  ${DESIGN_PATTERNS_LIBRARY_PROJECT} GTest::gtest GTest::gtest_main GTest::gmock GTest::gmock_main tbb12.lib )

	set_target_properties(${DESIGN_PATTERNS_GoF_TEST_PROJECT}  PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${EXECUTABLE_BASE_OUTPUT_DIR}/$<CONFIG>"
)


