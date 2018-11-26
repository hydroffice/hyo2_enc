include_directories(    ${CMAKE_CURRENT_SOURCE_DIR})

# _____________________________________________________________________________________________________________________________________________________________
#                                                                            S57

set(                    EXAMPLE_H )
set(                    EXAMPLE_SRC	                                            ${CMAKE_CURRENT_SOURCE_DIR}/s57_read_10_20.cpp )
add_executable(         s57_read_10_20                                          ${EXAMPLE_H} ${EXAMPLE_SRC} )
set_target_properties(  s57_read_10_20 PROPERTIES                               OUTPUT_NAME "s57_read_10_20"
                                                                                FOLDER "Examples/s57"
                                                                                DEBUG_POSTFIX "_d"	)
target_link_libraries(  s57_read_10_20                                          s57 )
install(                TARGETS s57_read_10_20	                                DESTINATION "bin" )

set(                    EXAMPLE_H )
set(                    EXAMPLE_SRC	                                            ${CMAKE_CURRENT_SOURCE_DIR}/s57_read_100.cpp )
add_executable(         s57_read_100                                            ${EXAMPLE_H} ${EXAMPLE_SRC} )
set_target_properties(  s57_read_100 PROPERTIES                                 OUTPUT_NAME "s57_read_100"
                                                                                FOLDER "Examples/s57"
                                                                                DEBUG_POSTFIX "_d"	)
target_link_libraries(  s57_read_100                                            s57 )
install(                TARGETS s57_read_100	                                DESTINATION "bin" )

set(                    EXAMPLE_H )
set(                    EXAMPLE_SRC	                                            ${CMAKE_CURRENT_SOURCE_DIR}/s57_read_110.cpp )
add_executable(         s57_read_110                                            ${EXAMPLE_H} ${EXAMPLE_SRC} )
set_target_properties(  s57_read_110 PROPERTIES                                 OUTPUT_NAME "s57_read_110"
                                                                                FOLDER "Examples/s57"
                                                                                DEBUG_POSTFIX "_d"	)
target_link_libraries(  s57_read_110                                            s57 )
install(                TARGETS s57_read_110	                                DESTINATION "bin" )

set(                    EXAMPLE_H )
set(                    EXAMPLE_SRC	                                            ${CMAKE_CURRENT_SOURCE_DIR}/s57_read_120.cpp )
add_executable(         s57_read_120                                            ${EXAMPLE_H} ${EXAMPLE_SRC} )
set_target_properties(  s57_read_120 PROPERTIES                                 OUTPUT_NAME "s57_read_120"
                                                                                FOLDER "Examples/s57"
                                                                                DEBUG_POSTFIX "_d"	)
target_link_libraries(  s57_read_120                                            s57 )
install(                TARGETS s57_read_120	                                DESTINATION "bin" )

set(                    EXAMPLE_H )
set(                    EXAMPLE_SRC	                                            ${CMAKE_CURRENT_SOURCE_DIR}/s57_read_130.cpp )
add_executable(         s57_read_130                                            ${EXAMPLE_H} ${EXAMPLE_SRC} )
set_target_properties(  s57_read_130 PROPERTIES                                 OUTPUT_NAME "s57_read_130"
                                                                                FOLDER "Examples/s57"
                                                                                DEBUG_POSTFIX "_d"	)
target_link_libraries(  s57_read_130                                            s57 )
install(                TARGETS s57_read_130	                                DESTINATION "bin" )

set(                    EXAMPLE_H )
set(                    EXAMPLE_SRC	                                            ${CMAKE_CURRENT_SOURCE_DIR}/s57_read_features.cpp )
add_executable(         s57_read_features                                       ${EXAMPLE_H} ${EXAMPLE_SRC} )
set_target_properties(  s57_read_features PROPERTIES                            OUTPUT_NAME "s57_read_features"
                                                                                FOLDER "Examples/s57"
                                                                                DEBUG_POSTFIX "_d"	)
target_link_libraries(  s57_read_features                                       s57 )
install(                TARGETS s57_read_features                               DESTINATION "bin" )

# ### EXPORT ###

set(                    EXAMPLE_H )
set(                    EXAMPLE_SRC	                                            ${CMAKE_CURRENT_SOURCE_DIR}/s57_export_xyz.cpp )
add_executable(         s57_export_xyz                                          ${EXAMPLE_H} ${EXAMPLE_SRC} )
set_target_properties(  s57_export_xyz PROPERTIES                               OUTPUT_NAME "s57_export_xyz"
                                                                                FOLDER "Examples/s57"
                                                                                DEBUG_POSTFIX "_d"	)
target_link_libraries(  s57_export_xyz                                          s57 )
install(                TARGETS s57_export_xyz                                  DESTINATION "bin" )

# ### WRITE ###

set(                    EXAMPLE_H )
set(                    EXAMPLE_SRC	                                            ${CMAKE_CURRENT_SOURCE_DIR}/s57_write_ddr.cpp )
add_executable(         s57_write_ddr                                           ${EXAMPLE_H} ${EXAMPLE_SRC} )
set_target_properties(  s57_write_ddr PROPERTIES                                OUTPUT_NAME "s57_write_ddr"
                                                                                FOLDER "Examples/s57"
                                                                                DEBUG_POSTFIX "_d"	)
target_link_libraries(  s57_write_ddr                                           s57 )
install(                TARGETS s57_write_ddr                                   DESTINATION "bin" )


set(                    EXAMPLE_H )
set(                    EXAMPLE_SRC	                                            ${CMAKE_CURRENT_SOURCE_DIR}/s57_write_10_20.cpp )
add_executable(         s57_write_10_20                                         ${EXAMPLE_H} ${EXAMPLE_SRC} )
set_target_properties(  s57_write_10_20 PROPERTIES                              OUTPUT_NAME "s57_write_10_20"
                                                                                FOLDER "Examples/s57"
                                                                                DEBUG_POSTFIX "_d"	)
target_link_libraries(  s57_write_10_20                                         s57 )
install(                TARGETS s57_write_10_20                                 DESTINATION "bin" )

set(                    EXAMPLE_H )
set(                    EXAMPLE_SRC	                                            ${CMAKE_CURRENT_SOURCE_DIR}/s57_read_write_features.cpp )
add_executable(         s57_read_write_features                                 ${EXAMPLE_H} ${EXAMPLE_SRC} )
set_target_properties(  s57_read_write_features PROPERTIES                      OUTPUT_NAME "s57_read_write_features"
                                                                                FOLDER "Examples/s57"
                                                                                DEBUG_POSTFIX "_d"	)
target_link_libraries(  s57_read_write_features                                 s57 )
install(                TARGETS s57_read_write_features                         DESTINATION "bin" )

set(                    EXAMPLE_H )
set(                    EXAMPLE_SRC	                                            ${CMAKE_CURRENT_SOURCE_DIR}/s57_depth_truncate.cpp )
add_executable(         s57_depth_truncate                                 		${EXAMPLE_H} ${EXAMPLE_SRC} )
set_target_properties(  s57_depth_truncate PROPERTIES                      		OUTPUT_NAME "s57_depth_truncate"
                                                                                FOLDER "Examples/s57"
                                                                                DEBUG_POSTFIX "_d"	)
target_link_libraries(  s57_depth_truncate                                 		s57 )
install(                TARGETS s57_depth_truncate                         		DESTINATION "bin" )

set(                    EXAMPLE_H )
set(                    EXAMPLE_SRC	                                            ${CMAKE_CURRENT_SOURCE_DIR}/s57_write_soundings.cpp )
add_executable(         s57_write_soundings                                     ${EXAMPLE_H} ${EXAMPLE_SRC} )
set_target_properties(  s57_write_soundings PROPERTIES                          OUTPUT_NAME "s57_write_soundings"
                                                                                FOLDER "Examples/s57"
                                                                                DEBUG_POSTFIX "_d"	)
target_link_libraries(  s57_write_soundings                                     s57 )
install(                TARGETS s57_write_soundings                             DESTINATION "bin" )


set(                    EXAMPLE_H )
set(                    EXAMPLE_SRC	                                            ${CMAKE_CURRENT_SOURCE_DIR}/s57_write_bluenotes.cpp )
add_executable(         s57_write_bluenotes                                     ${EXAMPLE_H} ${EXAMPLE_SRC} )
set_target_properties(  s57_write_bluenotes PROPERTIES                          OUTPUT_NAME "s57_write_bluenotes"
                                                                                FOLDER "Examples/s57"
                                                                                DEBUG_POSTFIX "_d"	)
target_link_libraries(  s57_write_bluenotes                                     s57 )
install(                TARGETS s57_write_bluenotes                             DESTINATION "bin" )

set(                    EXAMPLE_H )
set(                    EXAMPLE_SRC	                                            ${CMAKE_CURRENT_SOURCE_DIR}/s57_write_tin_edge.cpp )
add_executable(         s57_write_tin_edge                                      ${EXAMPLE_H} ${EXAMPLE_SRC} )
set_target_properties(  s57_write_tin_edge PROPERTIES                           OUTPUT_NAME "s57_write_tin_edge"
                                                                                FOLDER "Examples/s57"
                                                                                DEBUG_POSTFIX "_d"	)
target_link_libraries(  s57_write_tin_edge                                      s57 )
install(                TARGETS s57_write_tin_edge                              DESTINATION "bin" )


# ### CREATE ###

set(                    EXAMPLE_H )
set(                    EXAMPLE_SRC	                                            ${CMAKE_CURRENT_SOURCE_DIR}/s57_create_soundings_file.cpp )
add_executable(         s57_create_soundings_file                               ${EXAMPLE_H} ${EXAMPLE_SRC} )
set_target_properties(  s57_create_soundings_file PROPERTIES                    OUTPUT_NAME "s57_create_soundings_file"
                                                                                FOLDER "Examples/s57"
                                                                                DEBUG_POSTFIX "_d"	)
target_link_libraries(  s57_create_soundings_file                               s57 )
install(                TARGETS s57_create_soundings_file                       DESTINATION "bin" )

set(                    EXAMPLE_H )
set(                    EXAMPLE_SRC	                                            ${CMAKE_CURRENT_SOURCE_DIR}/s57_create_blue_notes_file.cpp )
add_executable(         s57_create_blue_notes_file                              ${EXAMPLE_H} ${EXAMPLE_SRC} )
set_target_properties(  s57_create_blue_notes_file PROPERTIES                   OUTPUT_NAME "s57_create_blue_notes_file"
                                                                                FOLDER "Examples/s57"
                                                                                DEBUG_POSTFIX "_d"	)
target_link_libraries(  s57_create_blue_notes_file                              s57 )
install(                TARGETS s57_create_blue_notes_file                      DESTINATION "bin" )

set(                    EXAMPLE_H )
set(                    EXAMPLE_SRC	                                            ${CMAKE_CURRENT_SOURCE_DIR}/s57_create_tin_file.cpp )
add_executable(         s57_create_tin_file                              		${EXAMPLE_H} ${EXAMPLE_SRC} )
set_target_properties(  s57_create_tin_file PROPERTIES                   		OUTPUT_NAME "s57_create_tin_file"
                                                                                FOLDER "Examples/s57"
                                                                                DEBUG_POSTFIX "_d"	)
target_link_libraries(  s57_create_tin_file                                     s57 )
install(                TARGETS s57_create_tin_file                            DESTINATION "bin" )
