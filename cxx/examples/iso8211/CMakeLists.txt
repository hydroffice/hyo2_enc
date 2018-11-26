include_directories(    ${CMAKE_CURRENT_SOURCE_DIR})

# _____________________________________________________________________________________________________________________________________________________________
#                                                                         ISO8211

# DDR Parser

set(                    EXAMPLE_H                                               ${CMAKE_CURRENT_SOURCE_DIR}/data.h)
set(                    EXAMPLE_SRC	                                            ${CMAKE_CURRENT_SOURCE_DIR}/ddr_parser_leader.cpp )
add_executable(         ddr_parser_leader                                       ${EXAMPLE_H} ${EXAMPLE_SRC} )
set_target_properties(  ddr_parser_leader PROPERTIES                            OUTPUT_NAME "ddr_parser_leader"
                                                                                FOLDER "Examples/iso8211"
                                                                                DEBUG_POSTFIX "_d"	)
target_link_libraries(  ddr_parser_leader                                       iso8211 )
install(                TARGETS ddr_parser_leader                               DESTINATION "bin" )

set(                    EXAMPLE_H                                               ${CMAKE_CURRENT_SOURCE_DIR}/data.h)
set(                    EXAMPLE_SRC	                                            ${CMAKE_CURRENT_SOURCE_DIR}/ddr_parser_directory.cpp )
add_executable(         ddr_parser_directory                                    ${EXAMPLE_H} ${EXAMPLE_SRC} )
set_target_properties(  ddr_parser_directory PROPERTIES                         OUTPUT_NAME "ddr_parser_directory"
                                                                                FOLDER "Examples/iso8211"
                                                                                DEBUG_POSTFIX "_d"	)
target_link_libraries(  ddr_parser_directory                                    iso8211 )
install(                TARGETS ddr_parser_directory                            DESTINATION "bin" )

set(                    EXAMPLE_H                                               ${CMAKE_CURRENT_SOURCE_DIR}/data.h)
set(                    EXAMPLE_SRC	                                            ${CMAKE_CURRENT_SOURCE_DIR}/ddr_parser_area.cpp )
add_executable(         ddr_parser_area                                         ${EXAMPLE_H} ${EXAMPLE_SRC} )
set_target_properties(  ddr_parser_area PROPERTIES                              OUTPUT_NAME "ddr_parser_area"
                                                                                FOLDER "Examples/iso8211"
                                                                                DEBUG_POSTFIX "_d"	)
target_link_libraries(  ddr_parser_area                                         iso8211 )
install(                TARGETS ddr_parser_area                                 DESTINATION "bin" )


# DR

set(                    EXAMPLE_H                                               ${CMAKE_CURRENT_SOURCE_DIR}/data.h)
set(                    EXAMPLE_SRC	                                            ${CMAKE_CURRENT_SOURCE_DIR}/dr_parser_all.cpp )
add_executable(         dr_parser_all                                           ${EXAMPLE_H} ${EXAMPLE_SRC} )
set_target_properties(  dr_parser_all PROPERTIES                                OUTPUT_NAME "dr_parser_all"
                                                                                FOLDER "Examples/iso8211"
                                                                                DEBUG_POSTFIX "_d"	)
target_link_libraries(  dr_parser_all                                           iso8211 )
install(                TARGETS dr_parser_all                                   DESTINATION "bin" )

set(                    EXAMPLE_H                                               ${CMAKE_CURRENT_SOURCE_DIR}/data.h)
set(                    EXAMPLE_SRC	                                            ${CMAKE_CURRENT_SOURCE_DIR}/dr_parser_idx.cpp )
add_executable(         dr_parser_idx                                           ${EXAMPLE_H} ${EXAMPLE_SRC} )
set_target_properties(  dr_parser_idx PROPERTIES                                OUTPUT_NAME "dr_parser_idx"
                                                                                FOLDER "Examples/iso8211"
                                                                                DEBUG_POSTFIX "_d"	)
target_link_libraries(  dr_parser_idx                                           iso8211 )
install(                TARGETS dr_parser_idx                                   DESTINATION "bin" )


# Iso8211

set(                    EXAMPLE_H )
set(                    EXAMPLE_SRC	                                            ${CMAKE_CURRENT_SOURCE_DIR}/iso8211_read.cpp )
add_executable(         iso8211_read                                            ${EXAMPLE_H} ${EXAMPLE_SRC} )
set_target_properties(  iso8211_read PROPERTIES                                 OUTPUT_NAME "iso8211_read"
                                                                                FOLDER "Examples/iso8211"
                                                                                DEBUG_POSTFIX "_d"	)
target_link_libraries(  iso8211_read                                            iso8211 )
install(                TARGETS iso8211_read 		                            DESTINATION "bin" )

set(                    EXAMPLE_H )
set(                    EXAMPLE_SRC	                                            ${CMAKE_CURRENT_SOURCE_DIR}/iso8211_parse_ddr.cpp )
add_executable(         iso8211_parse_ddr                                       ${EXAMPLE_H} ${EXAMPLE_SRC} )
set_target_properties(  iso8211_parse_ddr PROPERTIES                            OUTPUT_NAME "iso8211_parse_ddr"
                                                                                FOLDER "Examples/iso8211"
                                                                                DEBUG_POSTFIX "_d"	)
target_link_libraries(  iso8211_parse_ddr                                       iso8211 )
install(                TARGETS iso8211_parse_ddr	                            DESTINATION "bin" )

set(                    EXAMPLE_H )
set(                    EXAMPLE_SRC	                                            ${CMAKE_CURRENT_SOURCE_DIR}/iso8211_parse_and_dump_ddr.cpp )
add_executable(         iso8211_parse_and_dump_ddr                              ${EXAMPLE_H} ${EXAMPLE_SRC} )
set_target_properties(  iso8211_parse_and_dump_ddr PROPERTIES                   OUTPUT_NAME "iso8211_parse_and_dump_ddr"
                                                                                FOLDER "Examples/iso8211"
                                                                                DEBUG_POSTFIX "_d"	)
target_link_libraries(  iso8211_parse_and_dump_ddr                              iso8211 )
install(                TARGETS iso8211_parse_and_dump_ddr	                    DESTINATION "bin" )

set(                    EXAMPLE_H )
set(                    EXAMPLE_SRC	                                            ${CMAKE_CURRENT_SOURCE_DIR}/iso8211_indices.cpp )
add_executable(         iso8211_indices                                         ${EXAMPLE_H} ${EXAMPLE_SRC} )
set_target_properties(  iso8211_indices PROPERTIES                              OUTPUT_NAME "iso8211_indices"
                                                                                FOLDER "Examples/iso8211"
                                                                                DEBUG_POSTFIX "_d"	)
target_link_libraries(  iso8211_indices                                         iso8211 )
install(                TARGETS iso8211_indices   	                            DESTINATION "bin" )

set(                    EXAMPLE_H )
set(                    EXAMPLE_SRC	                                            ${CMAKE_CURRENT_SOURCE_DIR}/iso8211_write.cpp )
add_executable(         iso8211_write                                           ${EXAMPLE_H} ${EXAMPLE_SRC} )
set_target_properties(  iso8211_write PROPERTIES                                OUTPUT_NAME "iso8211_write"
                                                                                FOLDER "Examples/iso8211"
                                                                                DEBUG_POSTFIX "_d"	)
target_link_libraries(  iso8211_write                                           iso8211 )
install(                TARGETS iso8211_write 		                            DESTINATION "bin" )

set(                    EXAMPLE_H )
set(                    EXAMPLE_SRC	                                            ${CMAKE_CURRENT_SOURCE_DIR}/iso8211_dump.cpp )
add_executable(         iso8211_dump                                            ${EXAMPLE_H} ${EXAMPLE_SRC} )
set_target_properties(  iso8211_dump PROPERTIES                                 OUTPUT_NAME "iso8211_dump"
                                                                                FOLDER "Examples/iso8211"
                                                                                DEBUG_POSTFIX "_d"	)
target_link_libraries(  iso8211_dump                                            iso8211 )
install(                TARGETS iso8211_dump 		                            DESTINATION "bin" )
