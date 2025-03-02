# \file SetConfigurationTypes.txt
# \brief CMake script that set the configuration types (Debug and Release)

set(                    LIBRARY_OUTPUT_PATH "${CMAKE_BINARY_DIR}/out" )        # Where will be put all the libraries
set(                    EXECUTABLE_OUTPUT_PATH "${CMAKE_BINARY_DIR}/out" )     # Where will be put all the executables
DEBUG(                  ${CMAKE_CURRENT_LIST_LINE}                             "output: ${LIBRARY_OUTPUT_PATH} (libs), ${EXECUTABLE_OUTPUT_PATH} (exec)")
    	
set_property(           GLOBAL PROPERTY USE_FOLDERS ON )                       # Turn on using solution folders

if( NOT CMAKE_SIZEOF_VOID_P GREATER 0 ) # Break in case of popular CMake configuration mistakes
    message(            FATAL_ERROR "Error in bitness of target platform. If you are crosscompiling, check your CMake toolchain file")
endif()

if("${CMAKE_CURRENT_SOURCE_DIR}" STREQUAL "${CMAKE_CURRENT_BINARY_DIR}") # Warning in case of in-source build
    message(            WARNING "The source directory is the same as binary directory. \"make clean\" may damage the source tree")
endif()

if(MSVC)
    set(                CMAKE_USE_RELATIVE_PATHS ON CACHE INTERNAL "" FORCE )
endif()

# Function for generation of export macros for libraries
include(                GenerateExportHeader )

set(                    CMAKE_CONFIGURATION_TYPES "Debug;Release" 		       CACHE STRING "Build Configurations" FORCE )
if( DEFINED CMAKE_BUILD_TYPE )
    set_property(       CACHE CMAKE_BUILD_TYPE 		                           PROPERTY STRINGS ${CMAKE_CONFIGURATION_TYPES} )
endif()
if(CMAKE_GENERATOR MATCHES "Xcode|Visual Studio")
    DEBUG(              ${CMAKE_CURRENT_LIST_LINE}                             "configuration types: ${CMAKE_CONFIGURATION_TYPES}")
else()
    DEBUG(              ${CMAKE_CURRENT_LIST_LINE}                             "configuration: ${CMAKE_BUILD_TYPE})")			
endif()

# Search for Boost
find_package(Boost REQUIRED NO_MODULE)
if(Boost_FOUND)
    include_directories(${Boost_INCLUDE_DIR})
	add_definitions(${Boost_DEFINITIONS})
endif()