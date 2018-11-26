# \file			CMakeLists.txt
# \brief		Top-level CMake configuration for HydrOffice ENC
# \author		gmasetti@ccom.unh.edu 
# \copyright	Copyright &copy; 2019, University of New Hampshire, Center for Coastal and Ocean Mapping. All rights reserved.


option(                 PROJECT_DEBUG_CMAKE "Debug the CMake files" ON )       # CMake file debugging
include(                cmake/GenericFunctions.cmake )	                       # Add some generic useful functions
cmake_minimum_required( VERSION 3.0.0 )
DEBUG(                  ${CMAKE_CURRENT_LIST_LINE}                             "CMake version: ${CMAKE_VERSION}" )
DEBUG(                  ${CMAKE_CURRENT_LIST_LINE}                             "CMake generator: ${CMAKE_GENERATOR}" )

include( 				cmake/SetInstallationFolder.cmake )                    # Set the installation folder (default or user-defined)
project( 				enc CXX C )                                            # Set the project name and the languages
DEBUG(                  ${CMAKE_CURRENT_LIST_LINE}                             "name: ${CMAKE_PROJECT_NAME}" )
DEBUG(                  ${CMAKE_CURRENT_LIST_LINE}                             "source dir: ${CMAKE_SOURCE_DIR}" )
DEBUG(                  ${CMAKE_CURRENT_LIST_LINE}                             "binary dir: ${CMAKE_BINARY_DIR}" )
include( 				cmake/GetProjectVersion.cmake )                        # Detect the library version
include( 				cmake/SetConfiguration.cmake )	                       # Set the configuration: e.g Debug/Release, output folders
include( 				cmake/SetOptions.cmake )	                           # Declare/set the available options	
include( 				cmake/DetectEnvironment.cmake )                        # Detect the building environment (e.g. setup the compiler)

include_directories(    ${CMAKE_SOURCE_DIR}/include )
add_subdirectory( 	    src )                                                  # Build library components
add_subdirectory( 	    examples )                                             # Build library components

