# \file GetProjectVersion.cmake
# \brief CMake script that retrieves version information from PROJECt_version.h

set(                    PROJECT_VERS_FILE "${CMAKE_SOURCE_DIR}/include/enc_version.h" ) # Set the version.h path
# message(              STATUS 							                       ${PROJECT_VERS_FILE} )

file(                   STRINGS "${PROJECT_VERS_FILE}" PROJECT_VERS_PARTS REGEX "#define PROJECT_VERS_[A-Z]+[ ]+" ) # Store lines with token
#message(               STATUS 							                       ${PROJECT_VERS_PARTS} )

string(                 REGEX REPLACE ".+PROJECT_VERS_MAJ[ ]+([0-9]+).*" "\\1"  PROJECT_VERS_MAJ "${PROJECT_VERS_PARTS}" ) # Major version
string(                 REGEX REPLACE ".+PROJECT_VERS_MIN[ ]+([0-9]+).*" "\\1"  PROJECT_VERS_MIN "${PROJECT_VERS_PARTS}" ) # Minor version
string(                 REGEX REPLACE ".+PROJECT_VERS_FIX[ ]+([0-9]+).*" "\\1"  PROJECT_VERS_FIX "${PROJECT_VERS_PARTS}" ) # Fix version

set(                    PROJECT_VERSION                                         "${PROJECT_VERS_MAJ}.${PROJECT_VERS_MIN}.${PROJECT_VERS_FIX}"
                                                                               CACHE STRING "Library version" FORCE )
DEBUG(                  ${CMAKE_CURRENT_LIST_LINE}                             "project version: ${PROJECT_VERS_MAJ}.${PROJECT_VERS_MIN}.${PROJECT_VERS_FIX}" )

