cmake_minimum_required(VERSION 4.0.0)
project(rabbitlog VERSION 0.0.1 LANGUAGES CXX C)
include(${CMAKE_CURRENT_SOURCE_DIR}/local.mkstd.cmake)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_STANDARD 26)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_STANDARD 23)
set(CMAKE_C_EXTENSIONS OFF)

# Unit test mode: enabled by default (--Mtest); --Mcmp disables it via
# -DUNIT_TEST_MODE=OFF. When enabled the UNIT_TEST_MODE macro is defined
# for C++ conditional compilation and test/rbb/ joins the build.
option(UNIT_TEST_MODE "Compile test/rbb unit tests and define UNIT_TEST_MODE macro" ON)

# Recursively collect C++ sources and headers under rbb/
file(GLOB_RECURSE RBB_SOURCES CONFIGURE_DEPENDS
	"${CMAKE_CURRENT_SOURCE_DIR}/rbb/*.cpp"
	"${CMAKE_CURRENT_SOURCE_DIR}/rbb/*.cc"
	"${CMAKE_CURRENT_SOURCE_DIR}/rbb/*.cxx")
file(GLOB_RECURSE RBB_HEADERS CONFIGURE_DEPENDS
	"${CMAKE_CURRENT_SOURCE_DIR}/rbb/*.hpp"
	"${CMAKE_CURRENT_SOURCE_DIR}/rbb/*.hh"
	"${CMAKE_CURRENT_SOURCE_DIR}/rbb/*.hxx"
	"${CMAKE_CURRENT_SOURCE_DIR}/rbb/*.h")

if(UNIT_TEST_MODE)
	# Unit test mode: compile project C++ files under test/rbb, excluding the
	# vendored GoogleTest tree (its own tests/samples are not part of rabbitlog).
	file(GLOB_RECURSE TEST_SOURCES CONFIGURE_DEPENDS
		"${CMAKE_CURRENT_SOURCE_DIR}/test/rbb/*.cpp"
		"${CMAKE_CURRENT_SOURCE_DIR}/test/rbb/*.cc"
		"${CMAKE_CURRENT_SOURCE_DIR}/test/rbb/*.cxx")
	file(GLOB_RECURSE TEST_HEADERS CONFIGURE_DEPENDS
		"${CMAKE_CURRENT_SOURCE_DIR}/test/rbb/*.hpp"
		"${CMAKE_CURRENT_SOURCE_DIR}/test/rbb/*.hh"
		"${CMAKE_CURRENT_SOURCE_DIR}/test/rbb/*.hxx"
		"${CMAKE_CURRENT_SOURCE_DIR}/test/rbb/*.h")
	list(FILTER TEST_SOURCES EXCLUDE REGEX "/test/rbb/api/googletest/")
	list(FILTER TEST_HEADERS EXCLUDE REGEX "/test/rbb/api/googletest/")

	# Vendored GoogleTest library sources (framework only, not its tests).
	set(GTEST_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/test/rbb/api/googletest")
	list(APPEND TEST_SOURCES
		"${GTEST_ROOT}/googletest/src/gtest-all.cc"
		"${GTEST_ROOT}/googlemock/src/gmock-all.cc")
	set(GTEST_INCLUDE_DIRS
		"${GTEST_ROOT}/googletest/include"
		"${GTEST_ROOT}/googletest"
		"${GTEST_ROOT}/googlemock/include"
		"${GTEST_ROOT}/googlemock")
endif()

# Program entry point lives under test/ so the unit-test and normal
# executables share the same main().
set(RBB_ENTRY_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/test/main.cpp")

if(RBB_SOURCES)
	add_executable(rabbitlog ${RBB_SOURCES} ${RBB_HEADERS} ${RBB_ENTRY_SOURCE} ${TEST_SOURCES} ${TEST_HEADERS})
	target_include_directories(rabbitlog PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/rbb/inc")
	set_target_properties(rabbitlog PROPERTIES
		RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/bin")

	if(UNIT_TEST_MODE)
		target_include_directories(rabbitlog PRIVATE
			"${CMAKE_CURRENT_SOURCE_DIR}/test/rbb/ife/inc"
			"${CMAKE_CURRENT_SOURCE_DIR}/test/rbb/c/inc"
			"${CMAKE_CURRENT_SOURCE_DIR}/test/rbb/inc"
			"${CMAKE_CURRENT_SOURCE_DIR}/test/rbb/api"
			${GTEST_INCLUDE_DIRS})
		target_compile_definitions(rabbitlog PRIVATE UNIT_TEST_MODE)
	endif()
endif()
