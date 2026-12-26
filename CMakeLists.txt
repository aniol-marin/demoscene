#[[ CMake requirements	
Expected policies:
- [CMP0154] introduced in 3.28
- [CMP0076] introduced in 3.13
Expected features:
- [FetchContent SOURCE_SUBDIR] introduced in 3.18
- [FILE SETS] introduced in 3.23
- [CXX MODULES] introduced in 3.30
- set(CACHE{name} ...) syntax, introduced in 4.2
- [IMPORT STD] experimental gate dropped in 4.5.0
Expected experimental features:
- [EXPORT PACKAGE DEPENDENCIES] introduced in 3.29, last breaking change: 3.29
Excluded releases:
- 
]]#
cmake_minimum_required(VERSION 4.5.0..4.5.1)

# Pre-project experimental requirements
set(CMAKE_EXPERIMENTAL_EXPORT_PACKAGE_DEPENDENCIES "1942b4fa-b2c5-4546-9385-83f254070067")
# Pre-project definition compilation requirements
set(CMAKE_CXX_STANDARD 26)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_SCAN_FOR_MODULES ON)
set(CMAKE_CXX_MODULE_STD ON)
add_compile_options(
	$<$<COMPILE_LANGUAGE:CXX>:-freflection>
)

# Project definition
project(MoleDemoScene
	VERSION 0.0.0
	DESCRIPTION "A CPU based rendering creation"
	LANGUAGES CXX
)
enable_testing()
include(CTest)

# Early check for project requirements
#[[ Compiler feature requirements and compiler adoption
- [CPP Modules Scanning]
	- g++: 14.1
	- clang++: 17.0
	- MSVC: 19.34
- [c++26 reflection support]
	- g++: 16.1
	- clang++: experimental, not yet in trunk (as for release: 23.1)
	- MSVC: unsupported, no announcements yet
- [c++26 std::filesystem::path::display_string support]
	- g++: 17.0
	- clang++: unknown, not supported at least as of 22.1
	- MSVC: unsupported, no announcements yet
- [c++26 n5070 contracts support]
	- g++: 17.0.0 20261217
	- clang++: unknown
	- MSVC: unsupported, no announcements yet
]]#
set(GCC_EXPECTED_VERSION 17.0.0)
set(CLANG_EXPECTED_VERSION 24.0)
set(MSVC_EXPECTED_VERSION 19.34)
if(${CMAKE_CXX_COMPILER_ID} STREQUAL "GNU" AND ${CMAKE_CXX_COMPILER_VERSION} VERSION_LESS ${GCC_EXPECTED_VERSION})
	message(FATAL_ERROR "
	incompatible compiler version.
	found:    ${CMAKE_CXX_COMPILER_ID} ${CMAKE_CXX_COMPILER_VERSION}
	required: ${CMAKE_CXX_COMPILER_ID} ${GCC_EXPECTED_VERSION}")
elseif (${CMAKE_CXX_COMPILER_ID} MATCHES "Clang" AND ${CMAKE_CXX_COMPILER_VERSION} VERSION_LESS ${CLANG_EXPECTED_VERSION})
	message(FATAL_ERROR "
	incompatible compiler version.
	found:    ${CMAKE_CXX_COMPILER_ID} ${CMAKE_CXX_COMPILER_VERSION}
	required: ${CMAKE_CXX_COMPILER_ID} ${CLANG_EXPECTED_VERSION}")
elseif (${CMAKE_CXX_COMPILER_ID} STREQUAL MSVC AND ${CMAKE_CXX_COMPILER_VERSION} VERSION_LESS ${MSVC_EXPECTED_VERSION})
	message(FATAL_ERROR "
	incompatible compiler version.
	found:    ${CMAKE_CXX_COMPILER_ID} ${CMAKE_CXX_COMPILER_VERSION}
	required: ${CMAKE_CXX_COMPILER_ID} ${MSVC_EXPECTED_VERSION}")
elseif(${CMAKE_CXX_COMPILER_ID} STREQUAL "GNU" OR ${CMAKE_CXX_COMPILER_ID} STREQUAL "Clang" OR ${CMAKE_CXX_COMPILER_ID} STREQUAL MSVC)
	message(STATUS "c++ compiler validated")
else()
	message(FATAL_ERROR "
	this version of the project requires one of the following validated c++ compilers:
	- GCC   version ${GCC_EXPECTED_VERSION}
	- Clang version ${CLANG_EXPECTED_VERSION}
	- MSVC  version ${MSVC_EXPECTED_VERSION}
	used compiler instead:
	- ${CMAKE_CXX_COMPILER_ID} version ${CMAKE_CXX_COMPILER_VERSION}")
endif()

# Load project build scripts
add_subdirectory(etc/cmake)
list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/etc/cmake/modules/")

# Project generation info
add_subdirectory(src)
add_subdirectory(test)

