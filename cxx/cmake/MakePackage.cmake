# \file MakePackage.cmake
# \brief CMake script that creates a package installer with the Oceano libraries and apps
#
# Copyright (c) 2016, University of New Hampshire, Center for Coastal and Ocean Mapping.  All rights reserved.

# generic settings
set(                    CPACK_PACKAGE_NAME									    "Oceano" )
set(                    CPACK_PACKAGE_DESCRIPTION_SUMMARY 					    "Oceano project" )
set(                    CPACK_PACKAGE_VENDOR 								    "CCOM/JHC, UNH" )
set(                    CPACK_PACKAGE_CONTACT 								    "oceano@ccom.unh.edu" )
set(                    CPACK_PACKAGE_DESCRIPTION_FILE 					        "${CMAKE_CURRENT_SOURCE_DIR}/package/readme.txt" )
set(                    CPACK_RESOURCE_FILE_WELCOME						        "${CMAKE_CURRENT_SOURCE_DIR}/package/readme.txt" )
set(                    CPACK_RESOURCE_FILE_README							    "${CMAKE_CURRENT_SOURCE_DIR}/package/readme.txt" )
set(                    CPACK_RESOURCE_FILE_LICENSE 						    "${CMAKE_CURRENT_SOURCE_DIR}/package/license.txt" )

set(                    CPACK_PACKAGE_VERSION_MAJOR 						    "${OCEANO_VERS_MAJ}" )
set(                    CPACK_PACKAGE_VERSION_MINOR 						    "${OCEANO_VERS_MIN}" )
set(                    CPACK_PACKAGE_VERSION_PATCH 						    "${OCEANO_VERS_FIX}" )
set(                    CPACK_PACKAGE_INSTALL_DIRECTORY 					    "Oceano ${OCEANO_VERSION}") 
set(                    CPACK_PACKAGE_ICON 								        "${CMAKE_CURRENT_SOURCE_DIR}/art\\\\win2.bmp")
set(                    CPACK_PACKAGE_VERSION 								    "${OCEANO_VERSION}" )


# readme / license files
file(                   GLOB project_readme  								    ${CMAKE_CURRENT_SOURCE_DIR}/package/readme.txt )
file(                   GLOB project_license							        ${CMAKE_CURRENT_SOURCE_DIR}/package/license.txt )
install(                FILES  ${project_readme}						        DESTINATION "docs" 	COMPONENT package_info )
install(                FILES  ${project_license}						        DESTINATION "docs" 	COMPONENT package_info )


# -----------------------------------------              components               -------------------------------------- #
set(                    CPACK_COMPONENTS_ALL ${CPACK_COMPONENTS_ALL} 	        package_info
                                                                                )
if( OCEANO_DOXY ) #60
	set(                CPACK_COMPONENTS_ALL ${CPACK_COMPONENTS_ALL}	        api_docs )
endif()
														
# installation types (profiles)
set(                    CPACK_ALL_INSTALL_TYPES 							    User Full )
set(                    CPACK_INSTALL_TYPE_FULL_DISPLAY_NAME 				    "Full installation" )
set(                    CPACK_INSTALL_TYPE_OCEANODEVELOPER_DISPLAY_NAME 	    "Oceano developer" )
set(                    CPACK_INSTALL_TYPE_USER_DISPLAY_NAME 				    "User installation" )

# Package info
set(                    CPACK_COMPONENT_PACKAGE_INFO_DISPLAY_NAME 			    "Package info")
set(                    CPACK_COMPONENT_PACKAGE_INFO_INSTALL_TYPES 		        Full User )
set(                    CPACK_COMPONENT_PACKAGE_INFO_DESCRIPTION 			    "License and documentation files" )
set(                    CPACK_COMPONENT_PACKAGE_INFO_REQUIRED 				    TRUE )

# API docs
if( OCEANO_DOXY )
	set(                CPACK_COMPONENT_API_DOCS_DISPLAY_NAME 			        "API Documentation")
	set(                CPACK_COMPONENT_API_DOCS_INSTALL_TYPES 		            Full )
	set(                CPACK_COMPONENT_API_DOCS_DESCRIPTION 			        "API documentation generated using doxygen" )
endif()

# -----------------------------------------            tests / examples            -------------------------------------- #
# Tests
set(                    CPACK_COMPONENT_OCEANO_TESTS_DISPLAY_NAME				"Tests" )
set(                    CPACK_COMPONENT_OCEANO_TESTS_INSTALL_TYPES 				Full )
set(                    CPACK_COMPONENT_OCEANO_TESTS_DESCRIPTION 				"Tests for libraries" )

# Examples
set(                    CPACK_COMPONENT_OCEANO_EXAMPLES_DISPLAY_NAME			"Examples" )
set(                    CPACK_COMPONENT_OCEANO_EXAMPLES_INSTALL_TYPES 			Full )
set(                    CPACK_COMPONENT_OCENAO_EXAMPLES_DESCRIPTION 			"Oceano examples" )

# -----------------------------------------              OS specific               -------------------------------------- #
if( WIN32 )

	set(                CPACK_GENERATOR								            "NSIS" )
	set(                CPACK_NSIS_MUI_ICON 							        "${CMAKE_CURRENT_SOURCE_DIR}/art/oceano64.ico" )
	set(                CPACK_NSIS_MUI_UNIICON 						            "${CMAKE_CURRENT_SOURCE_DIR}/art/oceano64_uninst.ico" )
	set(                CPACK_NSIS_ENABLE_UNINSTALL_BEFORE_INSTALL 	            ON )
	set(                CPACK_NSIS_MODIFY_PATH 						            ON )
	#set(               CPACK_CREATE_DESKTOP_LINKS 					            "Hush")
	set(                CPACK_NSIS_HELP_LINK 							        "http://ccom.unh.edu" )
	set(                CPACK_NSIS_URL_INFO_ABOUT 						        "http://ccom.unh.edu" )
	set(                CPACK_NSIS_CONTACT								        "oceano@ccom.unh.edu" )
	set(                CPACK_NSIS_INSTALLED_ICON_NAME 				            "huddl\\\\hush.exe" ) # to be modified with oceano
	#set(               CPACK_NSIS_MUI_FINISHPAGE_RUN					        "huddl\\\\hush.exe" ) # to be modified with oceano
	
	if( CMAKE_CL_64 )
		set(            CPACK_NSIS_INSTALL_ROOT 					            "$PROGRAMFILES64" )
		set(            CPACK_NSIS_PACKAGE_NAME 					            "${CPACK_PACKAGE_NAME}" )
		set(            CPACK_PACKAGE_INSTALL_REGISTRY_KEY 		                "${CPACK_PACKAGE_NAME}" )
    else()
		set(            CPACK_NSIS_INSTALL_ROOT 					            "$PROGRAMFILES" )
		set(            CPACK_NSIS_PACKAGE_NAME 					            "${CPACK_PACKAGE_NAME}" )
		set(            CPACK_PACKAGE_INSTALL_REGISTRY_KEY 		                "${CPACK_PACKAGE_NAME}" )
    endif()
	
	set(                CPACK_NSIS_EXTRA_INSTALL_COMMANDS				
		"
		SetOutPath \\\"$INSTDIR\\\\huddl\\\"
		
		CreateShortCut \\\"$DESKTOP\\\\hush.lnk\\\"                                             \\\"$INSTDIR\\\\huddl\\\\hush.exe\\\"
		
		CreateDirectory \\\"$SMPROGRAMS\\\\Oceano\\\\Documents\\\"
		CreateShortCut \\\"$SMPROGRAMS\\\\Oceano\\\\Documents\\\\license.lnk\\\"                \\\"$INSTDIR\\\\docs\\\\license.txt\\\"
		CreateShortCut \\\"$SMPROGRAMS\\\\Oceano\\\\Documents\\\\readme.lnk\\\"                 \\\"$INSTDIR\\\\docs\\\\readme.txt\\\"
		CreateShortCut \\\"$SMPROGRAMS\\\\Oceano\\\\Documents\\\\index.lnk\\\"                  \\\"$INSTDIR\\\\docs\\\\help\\\\index.html\\\"
		
		CreateDirectory \\\"$SMPROGRAMS\\\\Oceano\\\\Hush\\\"
		CreateShortCut \\\"$SMPROGRAMS\\\\Oceano\\\\Hush\\\\hush.lnk\\\"                        \\\"$INSTDIR\\\\huddl\\\\hush.exe\\\"
		" )

	set(                CPACK_NSIS_EXTRA_UNINSTALL_COMMANDS			
		"
		Delete \\\"$DESKTOP\\\\hush.lnk\\\" 
		
		Delete \\\"$SMPROGRAMS\\\\Oceano\\\\Hush\\\\hush.lnk\\\" 
		RMDir \\\"$SMPROGRAMS\\\\Oceano\\\\Hush\\\"
		
		Delete \\\"$SMPROGRAMS\\\\Oceano\\\\Documents\\\\license.lnk\\\" 
		Delete \\\"$SMPROGRAMS\\\\Oceano\\\\Documents\\\\readme.lnk\\\" 
		Delete \\\"$SMPROGRAMS\\\\Oceano\\\\Documents\\\\index.lnk\\\" 
		RMDir \\\"$SMPROGRAMS\\\\Oceano\\\\Documents\\\"
		" )
        
elseif( APPLE )
		set(            CPACK_BINARY_BUNDLE 						            ON )
		set(            CPACK_BINARY_PACKAGEMAKER 					            OFF )
		configure_file( "${CMAKE_SOURCE_DIR}/package/oceano.plist.in" 	        "${CMAKE_BINARY_DIR}/oceano.plist" )
		set(            CPACK_BUNDLE_NAME 							            "Oceano ${OCEANO_VERSION}" )
		set(            CPACK_BUNDLE_PLIST 						                "${CMAKE_BINARY_DIR}/oceano.plist" )
		set(            CPACK_BUNDLE_ICON 							            "${CMAKE_SOURCE_DIR}/art/oceano32.icns" )
		set(            CPACK_PACKAGE_ICON 						                "${CMAKE_SOURCE_DIR}/art/oceano32.icns" )
        
elseif( UNIX )
		set(            CPACK_GENERATOR							                "STGZ;TGZ;RPM" )
        
endif()
	
include( CPack )
