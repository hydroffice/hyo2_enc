macro(DEBUG ln msg)
    if( OCEANO_DEBUG_CMAKE )
        message(        STATUS "[${CMAKE_CURRENT_LIST_FILE}:${ln}] > ${msg}" )
    endif()
endmacro()

macro(DEBUG_VALUE variableName)
    DEBUG(              "${variableName}=\${${variableName}}")
endmacro()

macro(DEBUG_INCLUDE_DIRS ln msg)
    if( OCEANO_DEBUG_CMAKE )
        message(        STATUS "[${CMAKE_CURRENT_LIST_FILE}:${ln}] > include dirs for ${msg}:" )
        get_property(   inc_dirs DIRECTORY                                     PROPERTY INCLUDE_DIRECTORIES )
        foreach( dir ${inc_dirs} )
            message(    STATUS "   - ${dir} " )
        endforeach()
    endif()
endmacro()


# wrapper to call windeployqt in Windows
function( WinDeployQt )

	cmake_parse_arguments(  _deploy                                             "COMPILER_RUNTIME;FORCE"
                                                                                "TARGET"
                                                                                "INCLUDE_MODULES;EXCLUDE_MODULES"
                                                                                ${ARGN}
                                                                                )

	if( NOT _deploy_TARGET )
		message(FATAL_ERROR "A TARGET must be specified")
	endif()
    
	if(CMAKE_BUILD_TYPE STREQUAL "Debug")
		list(APPEND _ARGS --debug)
	elseif(CMAKE_BUILD_TYPE STREQUAL "RelWithDebInfo")
		list(APPEND _ARGS --release-with-debug-info)
	elseif(CMAKE_BUILD_TYPE STREQUAL "Release")
		list(APPEND _ARGS --release)
	endif()
	if(_deploy_COMPILER_RUNTIME)
		list(APPEND _ARGS --compiler-runtime)
	endif()
	if(_deploy_FORCE)
		list(APPEND _ARGS --force)
	endif()

	foreach(mod ${_deploy_INCLUDE_MODULES})
		string(TOLOWER ${mod} mod)
		string(REPLACE "qt5::" "" mod ${mod})
		list(APPEND _ARGS "--${mod}")
	endforeach()
	foreach(mod ${_deploy_EXCLUDE_MODULES})
		string(TOLOWER ${mod} mod)
		string(REPLACE "qt5::" "" mod ${mod})
		list(APPEND _ARGS "--no-${mod}")
	endforeach()

	find_program( Qt5_windeployqt windeployqt PATHS $ENV{QTDIR}/bin/ )
	if(Qt5_windeployqt)
		DEBUG(                  ${CMAKE_CURRENT_LIST_LINE}              "windeploytqt: ${_deploy_PROGRAM}")
	else()
		message(                WARNING                                 "Unable to find windeployqt")
	endif()

	if(COMPILER_RUNTIME AND NOT $ENV{VVVV})
		message(STATUS "not set, the VC++ redistributable installer will NOT be bundled")
	endif()

	add_custom_target(          ${_deploy_TARGET}_deploy                ${PROGRAM_deploy} ${_ARGS} $<TARGET_FILE:${_deploy_TARGET}> DEPENDS ${_deploy_TARGET})
endfunction()
