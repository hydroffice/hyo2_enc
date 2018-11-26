# \file SetOptions.cmake
# \brief CMake script that sets the options
# \author: gmasetti@ccom.unh.edu
#
# Copyright( c ) 2016, University of New Hampshire, Center for Coastal and Ocean Mapping. All rights reserved.

# __________________________________________________________________________________________________________________________
#                                                   General options                                                          

option(                 PROJECT_SHARED "Build as shared libraries"               OFF )
if( PROJECT_SHARED )
    set(                PROJECT_LIB_TYPE 					                    "SHARED" )
else()
    set(                PROJECT_LIB_TYPE 					                    "STATIC" )
    add_definitions( 	-DSTATIC_MODE )                                         # required by gtest tests  
endif()
DEBUG(                  ${CMAKE_CURRENT_LIST_LINE}                              "library type: ${PROJECT_LIB_TYPE}")

option(                 PROJECT_MODE_VERBOSE "Build in verbose mode" 		    ON )
option(                 PROJECT_MODE_TRACE "Build in trace mode" 			    ON )
DEBUG(                  ${CMAKE_CURRENT_LIST_LINE}                              "verbose mode: ${PROJECT_MODE_VERBOSE}, trace mode: ${PROJECT_MODE_TRACE}")
if( PROJECT_MODE_VERBOSE )
    add_definitions(    -DVERBOSE_MODE )
    if( PROJECT_MODE_TRACE )
       add_definitions( -DTRACE_MODE )
    endif()
endif()

option(                 PROJECT_LEAKHUNTER "Build with leak hunter"		       ON )
DEBUG(                  ${CMAKE_CURRENT_LIST_LINE}                             "leakhunter: ${PROJECT_LEAKHUNTER}")
if( PROJECT_LEAKHUNTER )
    if(MSVC)
        add_definitions( -DLEAKHUNTER )
        include_directories(  "C:/Program Files (x86)/Visual Leak Detector/include" )
        if( MSVC64 )
            LINK_DIRECTORIES( "C:/Program Files (x86)/Visual Leak Detector/lib/Win64" )
        elseif()
            LINK_DIRECTORIES( "C:/Program Files (x86)/Visual Leak Detector/lib/Win32" )
        endif()
    endif()
endif()

option(                 PROJECT_DOXY "Build doxygen documentation" 	           ON )
DEBUG(                  ${CMAKE_CURRENT_LIST_LINE}                             "doxygen: ${PROJECT_DOXY}")

option(                 PROJECT_WITH_TESTS "Build tests" 					   ON )
option(                 PROJECT_WITH_EXAMPLES "Build examples" 			       ON )
DEBUG(                  ${CMAKE_CURRENT_LIST_LINE}                             "build examples: ${PROJECT_WITH_EXAMPLES}, tests: ${PROJECT_WITH_TESTS}")

option(                 PROJECT_PACKAGE "Build the package installer"  	       ON )


# __________________________________________________________________________________________________________________________
#                                                 Component options    



