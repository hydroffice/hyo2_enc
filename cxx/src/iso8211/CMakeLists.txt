# __________________________________________________________________________________________________________________________
#       					                       Data Structures    

set(                    HDR_FILES						                        ${CMAKE_SOURCE_DIR}/include/enc_version.h
                                                                                ${CMAKE_SOURCE_DIR}/include/iso8211/data/ddf.h  
                                                                                ${CMAKE_SOURCE_DIR}/include/iso8211/data/ddr.h 
                                                                                ${CMAKE_SOURCE_DIR}/include/iso8211/data/dda.h
                                                                                ${CMAKE_SOURCE_DIR}/include/iso8211/data/dr.h   
                                                                                ${CMAKE_SOURCE_DIR}/include/iso8211/data/rr.h 
                                                                                ${CMAKE_SOURCE_DIR}/include/iso8211/data/uda.h
                                                                                ${CMAKE_SOURCE_DIR}/include/iso8211/data/structs.h
                                                                                ${CMAKE_SOURCE_DIR}/include/iso8211/data/isodicts.h 
                                                                                ${CMAKE_SOURCE_DIR}/include/iso8211/data/leader.h
                                                                                ${CMAKE_SOURCE_DIR}/include/iso8211/data/directory.h 
                                                                                )

set(                    SRC_FILES		                                        ${CMAKE_CURRENT_SOURCE_DIR}/data/ddf.cpp  
                                                                                ${CMAKE_CURRENT_SOURCE_DIR}/data/ddr.cpp  
                                                                                ${CMAKE_CURRENT_SOURCE_DIR}/data/dda.cpp
                                                                                ${CMAKE_CURRENT_SOURCE_DIR}/data/dr.cpp
                                                                                ${CMAKE_CURRENT_SOURCE_DIR}/data/uda.cpp
                                                                                ${CMAKE_CURRENT_SOURCE_DIR}/data/structs.cpp
                                                                                ${CMAKE_CURRENT_SOURCE_DIR}/data/isodicts.cpp 
                                                                                ${CMAKE_CURRENT_SOURCE_DIR}/data/leader.cpp 
                                                                                ${CMAKE_CURRENT_SOURCE_DIR}/data/directory.cpp                                                                                 
                                                                                )

add_library(            ddf 				                                    ${PROJECT_LIB_TYPE} ${SRC_FILES} ${HDR_FILES} )
set_target_properties( 	ddf PROPERTIES				                            OUTPUT_NAME "ddf"
                                                                                DEBUG_POSTFIX "_d" )
# target_link_libraries(  ddf                                                 ${LIBS} )
	
# __________________________________________________________________________________________________________________________
#       					                          Interface       						  

set(                    HDR_FILES						                        ${CMAKE_SOURCE_DIR}/include/enc_version.h
                                                                                ${CMAKE_SOURCE_DIR}/include/iso8211/iso8211.h
                                                                                ${CMAKE_SOURCE_DIR}/include/iso8211/interface/helper.h
                                                                                ${CMAKE_SOURCE_DIR}/include/iso8211/interface/structs.h
                                                                                ${CMAKE_SOURCE_DIR}/include/iso8211/interface/ddf_parser.h
                                                                                ${CMAKE_SOURCE_DIR}/include/iso8211/interface/ddf_dumper.h                                                                                
                                                                                ${CMAKE_SOURCE_DIR}/include/iso8211/interface/leader_parser.h
                                                                                ${CMAKE_SOURCE_DIR}/include/iso8211/interface/leader_dumper.h
                                                                                ${CMAKE_SOURCE_DIR}/include/iso8211/interface/directory_parser.h
                                                                                ${CMAKE_SOURCE_DIR}/include/iso8211/interface/directory_dumper.h
                                                                                ${CMAKE_SOURCE_DIR}/include/iso8211/interface/ddr_parser.h
                                                                                ${CMAKE_SOURCE_DIR}/include/iso8211/interface/dda_parser.h
                                                                                ${CMAKE_SOURCE_DIR}/include/iso8211/interface/dda_dumper.h
                                                                                ${CMAKE_SOURCE_DIR}/include/iso8211/interface/dr_parser.h
                                                                                ${CMAKE_SOURCE_DIR}/include/iso8211/interface/uda_parser.h  
                                                                                ${CMAKE_SOURCE_DIR}/include/iso8211/interface/uda_dumper.h                                                                                  
                                                                                )

set(                    SRC_FILES						                        ${CMAKE_CURRENT_SOURCE_DIR}/iso8211.cpp
                                                                                ${CMAKE_CURRENT_SOURCE_DIR}/interface/helper.cpp
                                                                                ${CMAKE_CURRENT_SOURCE_DIR}/interface/structs.cpp
                                                                                ${CMAKE_CURRENT_SOURCE_DIR}/interface/ddf_parser.cpp
                                                                                ${CMAKE_CURRENT_SOURCE_DIR}/interface/ddf_dumper.cpp                                                                                
                                                                                ${CMAKE_CURRENT_SOURCE_DIR}/interface/leader_parser.cpp
                                                                                ${CMAKE_CURRENT_SOURCE_DIR}/interface/leader_dumper.cpp
                                                                                ${CMAKE_CURRENT_SOURCE_DIR}/interface/directory_parser.cpp
                                                                                ${CMAKE_CURRENT_SOURCE_DIR}/interface/directory_dumper.cpp
                                                                                ${CMAKE_CURRENT_SOURCE_DIR}/interface/ddr_parser.cpp
                                                                                ${CMAKE_CURRENT_SOURCE_DIR}/interface/dda_parser.cpp
                                                                                ${CMAKE_CURRENT_SOURCE_DIR}/interface/dda_dumper.cpp
                                                                                ${CMAKE_CURRENT_SOURCE_DIR}/interface/dr_parser.cpp
                                                                                ${CMAKE_CURRENT_SOURCE_DIR}/interface/uda_parser.cpp 
                                                                                ${CMAKE_CURRENT_SOURCE_DIR}/interface/uda_dumper.cpp 
                                                                                )

add_library(            iso8211 				                                ${PROJECT_LIB_TYPE} ${SRC_FILES} ${HDR_FILES} )
set_target_properties( 	iso8211 PROPERTIES				                        OUTPUT_NAME "iso8211"
                                                                                DEBUG_POSTFIX "_d" )
target_link_libraries(  iso8211                                                 ddf )


