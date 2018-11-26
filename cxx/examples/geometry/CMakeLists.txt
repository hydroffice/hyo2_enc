include_directories(    ${CMAKE_CURRENT_SOURCE_DIR})

# _____________________________________________________________________________________________________________________________________________________________
#                                                                          geometry

set(                    EXAMPLE_H )
set(                    EXAMPLE_SRC	                                            ${CMAKE_CURRENT_SOURCE_DIR}/geometry_distance.cpp )
add_executable(         geometry_distance                                       ${EXAMPLE_H} ${EXAMPLE_SRC} )
set_target_properties(  geometry_distance PROPERTIES                            OUTPUT_NAME "geometry_distance"
                                                                                FOLDER "Examples/geometry"
                                                                                DEBUG_POSTFIX "_d"	)
# target_link_libraries(  geometry_00_distance                                    iso8211 )
install(                TARGETS geometry_distance                               DESTINATION "bin" )


set(                    EXAMPLE_H )
set(                    EXAMPLE_SRC	                                            ${CMAKE_CURRENT_SOURCE_DIR}/geometry_make.cpp )
add_executable(         geometry_make                                           ${EXAMPLE_H} ${EXAMPLE_SRC} )
set_target_properties(  geometry_make PROPERTIES                                OUTPUT_NAME "geometry_make"
                                                                                FOLDER "Examples/geometry"
                                                                                DEBUG_POSTFIX "_d"	)
target_link_libraries(  geometry_make                                           s57 )
install(                TARGETS geometry_make                                   DESTINATION "bin" )

