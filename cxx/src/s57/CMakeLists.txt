# __________________________________________________________________________________________________________________________
#       					                       Data Structures    

set(                    HDR_FILES						                        ${CMAKE_SOURCE_DIR}/include/enc_version.h
                                                                                ${CMAKE_SOURCE_DIR}/include/s57/data/s57file.h  
                                                                                ${CMAKE_SOURCE_DIR}/include/s57/data/record.h 
                                                                                ${CMAKE_SOURCE_DIR}/include/s57/data/record01.h 
                                                                                ${CMAKE_SOURCE_DIR}/include/s57/data/record02.h 
                                                                                ${CMAKE_SOURCE_DIR}/include/s57/data/record03.h 
                                                                                ${CMAKE_SOURCE_DIR}/include/s57/data/record04.h 
                                                                                ${CMAKE_SOURCE_DIR}/include/s57/data/record05.h 
                                                                                ${CMAKE_SOURCE_DIR}/include/s57/data/record06.h 
                                                                                ${CMAKE_SOURCE_DIR}/include/s57/data/record07.h 
                                                                                ${CMAKE_SOURCE_DIR}/include/s57/data/record08.h 
                                                                                ${CMAKE_SOURCE_DIR}/include/s57/data/record09.h 
                                                                                ${CMAKE_SOURCE_DIR}/include/s57/data/record10.h 
                                                                                ${CMAKE_SOURCE_DIR}/include/s57/data/record11.h
                                                                                ${CMAKE_SOURCE_DIR}/include/s57/data/record12.h 
                                                                                ${CMAKE_SOURCE_DIR}/include/s57/data/record13.h 
                                                                                ${CMAKE_SOURCE_DIR}/include/s57/data/record14.h   
                                                                                ${CMAKE_SOURCE_DIR}/include/s57/data/fields.h 
                                                                                ${CMAKE_SOURCE_DIR}/include/s57/data/geometries.h 
                                                                                ${CMAKE_SOURCE_DIR}/include/s57/data/fspt.h 
                                                                                ${CMAKE_SOURCE_DIR}/include/s57/data/s57dicts.h 
                                                                                ${CMAKE_SOURCE_DIR}/include/s57/data/helper.h
                                                                                ${CMAKE_SOURCE_DIR}/include/s57/data/s57blob.h
                                                                                )

set(                    SRC_FILES		                                        ${CMAKE_CURRENT_SOURCE_DIR}/data/s57file.cpp  
                                                                                ${CMAKE_CURRENT_SOURCE_DIR}/data/record.cpp  
                                                                                ${CMAKE_CURRENT_SOURCE_DIR}/data/record01.cpp  
                                                                                ${CMAKE_CURRENT_SOURCE_DIR}/data/record02.cpp  
                                                                                ${CMAKE_CURRENT_SOURCE_DIR}/data/record03.cpp  
                                                                                ${CMAKE_CURRENT_SOURCE_DIR}/data/record04.cpp  
                                                                                ${CMAKE_CURRENT_SOURCE_DIR}/data/record05.cpp  
                                                                                ${CMAKE_CURRENT_SOURCE_DIR}/data/record06.cpp  
                                                                                ${CMAKE_CURRENT_SOURCE_DIR}/data/record07.cpp  
                                                                                ${CMAKE_CURRENT_SOURCE_DIR}/data/record08.cpp  
                                                                                ${CMAKE_CURRENT_SOURCE_DIR}/data/record09.cpp  
                                                                                ${CMAKE_CURRENT_SOURCE_DIR}/data/record10.cpp  
                                                                                ${CMAKE_CURRENT_SOURCE_DIR}/data/record11.cpp  
                                                                                ${CMAKE_CURRENT_SOURCE_DIR}/data/record12.cpp  
                                                                                ${CMAKE_CURRENT_SOURCE_DIR}/data/record13.cpp  
                                                                                ${CMAKE_CURRENT_SOURCE_DIR}/data/record14.cpp
                                                                                ${CMAKE_CURRENT_SOURCE_DIR}/data/fields.cpp
                                                                                ${CMAKE_CURRENT_SOURCE_DIR}/data/geometries.cpp
                                                                                ${CMAKE_CURRENT_SOURCE_DIR}/data/fspt.cpp
                                                                                ${CMAKE_CURRENT_SOURCE_DIR}/data/s57dicts.cpp
                                                                                ${CMAKE_CURRENT_SOURCE_DIR}/data/helper.cpp
                                                                                )

add_library(            s57file 			                                    ${PROJECT_LIB_TYPE} ${SRC_FILES} ${HDR_FILES} )
set_target_properties( 	s57file PROPERTIES				                        OUTPUT_NAME "s57file"
                                                                                DEBUG_POSTFIX "_d" )
# target_link_libraries(  ddf                                                 ${LIBS} )
	
# __________________________________________________________________________________________________________________________
#       					                          Interface       						  

set(                    HDR_FILES						                        ${CMAKE_SOURCE_DIR}/include/enc_version.h
                                                                                ${CMAKE_SOURCE_DIR}/include/s57/s57.h
                                                                                ${CMAKE_SOURCE_DIR}/include/s57/interface/s57file_parser.h
                                                                                ${CMAKE_SOURCE_DIR}/include/s57/interface/s57file_dumper.h
                                                                                ${CMAKE_SOURCE_DIR}/include/s57/interface/s57file_creator.h
                                                                                
                                                                                # ${CMAKE_SOURCE_DIR}/include/iso8211/interface/structs.h                                                                           
                                                                                )

set(                    SRC_FILES						                        ${CMAKE_CURRENT_SOURCE_DIR}/s57.cpp
                                                                                ${CMAKE_CURRENT_SOURCE_DIR}/interface/s57file_parser.cpp
                                                                                ${CMAKE_CURRENT_SOURCE_DIR}/interface/s57file_dumper.cpp
                                                                                ${CMAKE_CURRENT_SOURCE_DIR}/interface/s57file_creator.cpp
                                                                                
                                                                                # ${CMAKE_CURRENT_SOURCE_DIR}/interface/structs.cpp                                                                             
                                                                                )

add_library(            s57    				                                    ${PROJECT_LIB_TYPE} ${SRC_FILES} ${HDR_FILES} )
set_target_properties( 	s57 PROPERTIES				                            OUTPUT_NAME "s57"
                                                                                DEBUG_POSTFIX "_d" )
target_link_libraries(  s57                                                     iso8211 s57file )


