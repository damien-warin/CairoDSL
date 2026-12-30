#
# CairoDSL
# Copyright (C) 2026 Damien Warin
#
# SPDX-License-Identifier: GPL-3.0-only
#
# This program is free software: you can redistribute it and/or modify
# it under the terms of the GNU General Public License
# version 3 only, as published by the Free Software Foundation.
#
# This program is distributed in the hope that it will be useful,
# but WITHOUT ANY WARRANTY; without even the implied warranty of
# MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
# See the GNU General Public License for more details.
#
# You should have received a copy of the GNU General Public License
# along with this program. If not, see <https://www.gnu.org/licenses/>.
#

cmake_minimum_required(VERSION 3.6)
set (CMAKE_CXX_STANDARD 11)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
add_definitions(-D_POSIX_VER_64)
add_definitions(-ggdb3)

set(MAJOR 0)
set(MINOR 9)
set(RELEASE 0)
add_definitions(-DVERSION=${MAJOR}.${MINOR}.${RELEASE})

set(CMAKE_MODULE_PATH ${CMAKE_MODULE_PATH} "${CMAKE_CURRENT_SOURCE_DIR}/cmake")


project(CairoInterpreter LANGUAGES C CXX)


file(GLOB CPP_SOURCE
        ./*.h
        ./*.c
)

foreach(source ${CPP_SOURCE})
	if(NOT ${source} MATCHES "\\main.c$")
		set(LIB_SRC "${LIB_SRC}" ${source})
	endif()
endforeach()

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

source_group(TREE "${CMAKE_CURRENT_SOURCE_DIR}/" FILES ${CPP_SOURCE})

find_package(BISON REQUIRED)
find_package(FLEX REQUIRED)

BISON_TARGET(
    Parser
    parser.y
    ${CMAKE_CURRENT_SOURCE_DIR}/parser.tab.c
    COMPILE_FLAGS "--xml"
    #COMPILE_FLAGS "-Wcounterexamples" "--xml"
)

FLEX_TARGET(
    Lexer
    lexer.l
    ${CMAKE_CURRENT_SOURCE_DIR}/lex.yy.c
)

ADD_FLEX_BISON_DEPENDENCY(
    Lexer
    Parser
)

add_library(CairoInterpreterLib
	${LIB_SRC}
        ${BISON_Parser_OUTPUTS}
        ${FLEX_Lexer_OUTPUTS})
set_target_properties(CairoInterpreterLib PROPERTIES
    OUTPUT_NAME "cairodsl")

add_executable(CairoInterpreter
	${CPP_SOURCE}
    ${BISON_Parser_OUTPUTS}
    ${FLEX_Lexer_OUTPUTS}
)
set_target_properties(CairoInterpreter PROPERTIES
    OUTPUT_NAME "cairodsl")

set(testLink CairoInterpreterLib)

#target_link_libraries(CairoInterpreter PRIVATE fl)

find_package(LibXml2 REQUIRED)

target_link_libraries(CairoInterpreterLib PRIVATE LibXml2::LibXml2)
target_link_libraries(CairoInterpreterLib PRIVATE m)
target_link_libraries(CairoInterpreter PRIVATE LibXml2::LibXml2)
target_link_libraries(CairoInterpreter PRIVATE m)
find_library(B64_LIBRARY
    NAMES libb64.a
)

target_link_libraries(CairoInterpreterLib PRIVATE ${B64_LIBRARY})
target_link_libraries(CairoInterpreter PRIVATE ${B64_LIBRARY})

include(FetchContent)

FetchContent_Declare(
    LinkedLists
    GIT_REPOSITORY https://github.com/damien-warin/LinkedList.git
)

if( UPDISTANT )
	FetchContent_MakeAvailable(LinkedLists)
endif()

target_link_libraries(CairoInterpreterLib PRIVATE LinkedLists)
target_include_directories(CairoInterpreterLib PRIVATE ${linkedlists_SOURCE_DIR})
target_link_libraries(CairoInterpreter PRIVATE LinkedLists)
target_include_directories(CairoInterpreter PRIVATE ${linkedlists_SOURCE_DIR})

FetchContent_Declare(
	Strings
	GIT_REPOSITORY https://github.com/damien-warin/String.git
)

if( UPDISTANT )
	FetchContent_MakeAvailable(Strings)
endif()

target_link_libraries(CairoInterpreterLib PRIVATE Strings)
target_include_directories(CairoInterpreterLib PRIVATE ${strings_SOURCE_DIR})
target_link_libraries(CairoInterpreter PRIVATE Strings)
target_include_directories(CairoInterpreter PRIVATE ${strings_SOURCE_DIR})

FetchContent_Declare(
	Logs
	GIT_REPOSITORY https://github.com/rxi/log.c.git
)

if( UPDISTANT )
	FetchContent_MakeAvailable(Logs)
endif()

target_sources(CairoInterpreterLib PRIVATE ${logs_SOURCE_DIR}/src/log.c)
target_include_directories(CairoInterpreterLib PRIVATE ${logs_SOURCE_DIR}/src)
target_sources(CairoInterpreter PRIVATE ${logs_SOURCE_DIR}/src/log.c)
target_include_directories(CairoInterpreter PRIVATE ${logs_SOURCE_DIR}/src)

FetchContent_Declare(
    cargs
    GIT_REPOSITORY https://github.com/likle/cargs.git
    GIT_TAG master
)
if( UPDISTANT )
	FetchContent_MakeAvailable(cargs)
endif()

target_link_libraries(CairoInterpreter PRIVATE cargs)
target_include_directories(CairoInterpreter PRIVATE ${cargs_SOURCE_DIR}/src)

find_package(Python3 REQUIRED)

foreach(source ${CPP_SOURCE})
	if(${source} MATCHES "\\.c$")
		message(STATUS ${source}" must gen proto")
		string(REGEX REPLACE "\\.c$" ".h" header "${source}")
		if(NOT EXISTS "${header}")
		message(STATUS ${header}" do not exist")
	        continue()
    	endif()
    	file(READ "${header}" HEADER_CONTENT)

    	if(HEADER_CONTENT MATCHES "#[ \t]*include[ \t]*<[^<]*\\.proto\\.h>")
    		string(REGEX REPLACE "\\.c$" ".proto.h" pheader "${source}")
    		message(STATUS ${pheader}" must be gen produced")
         	add_custom_command(
			    	OUTPUT
    				${pheader}
					COMMAND ${Python3_EXECUTABLE}
            			${CMAKE_SOURCE_DIR}/proto.py ${CPROTO_INCLUDES} --source ${source} --compile ${CMAKE_SOURCE_DIR}
    				DEPENDS ${source}
					)
			set_source_files_properties(
    				${source}
    				PROPERTIES
        			OBJECT_DEPENDS ${pheader}
			)
		else()
			message(STATUS ${header}" do not contain proto")
    	endif()
	endif()
endforeach()


message(STATUS "top cproto includes : ${CPROTO_INCLUDES}")

find_package(PkgConfig REQUIRED)

#Cairo
find_package(Cairo)
target_link_libraries(CairoInterpreterLib PRIVATE Cairo::Cairo)
target_link_libraries(CairoInterpreter PRIVATE Cairo::Cairo)
message(STATUS "Cairo include: ${Cairo_INCLUDE_DIR}")
message(STATUS "Cairo lib: ${Cairo_LIBRARY}")

set(WITHSDL 1)
if( NOSDL )
	set(WITHSDL 0)
	add_definitions(-DNOSDL)
endif()

if( CGIMODE )
	add_definitions(-DCGIMODE)
endif()

if( WITHSDL)
find_package(SDL2 REQUIRED CONFIG)
target_link_libraries(CairoInterpreterLib PRIVATE SDL2::SDL2)
target_link_libraries(CairoInterpreter PRIVATE SDL2::SDL2)
endif()

include(functionnaltests.cmake)
include(unittests.cmake)

if( QTGUI)

	add_definitions(-DQTGUI)
	set(CMAKE_CXX_STANDARD 17)
	set(CMAKE_AUTOMOC ON)
	set(CMAKE_AUTORCC ON)
	set(CMAKE_AUTOUIC ON)
	
	
	set(GENERATED_KEYWORDS_FILE "${CMAKE_CURRENT_SOURCE_DIR}/Gui/QtGui/CairoDslKeywords.h")
	set(LEXER_FILE "${CMAKE_CURRENT_SOURCE_DIR}/lexer.l")
	set(BISON_XML_FILE "${CMAKE_CURRENT_SOURCE_DIR}/parser.xml")
	set(BISON_FILE "${CMAKE_CURRENT_SOURCE_DIR}/parser.tab.c")
	set(SCRIPT_FILE "${CMAKE_CURRENT_SOURCE_DIR}/extract_keywords.py")
	set(EXTRA_FILE "${CMAKE_CURRENT_SOURCE_DIR}/Gui/QtGui/extra.json")
	
	add_custom_command(
	    OUTPUT ${GENERATED_KEYWORDS_FILE}
	    DEPENDS ${LEXER_FILE} ${SCRIPT_FILE} ${BISON_FILE} ${EXTRA_FILE}
	    COMMAND Python3::Interpreter ${SCRIPT_FILE} --extra ${EXTRA_FILE} ${LEXER_FILE} ${BISON_XML_FILE} ${GENERATED_KEYWORDS_FILE}
	    COMMENT "Génération automatique des mots-clés Cairo DSL depuis lexer.l"
	)
	
	
	find_package(Qt6 REQUIRED COMPONENTS Widgets Xml SvgWidgets LinguistTools)
	find_package(PkgConfig REQUIRED)
	pkg_check_modules(RSVG REQUIRED IMPORTED_TARGET librsvg-2.0)
	
	add_executable(CairoDSLEditor
	    "${CMAKE_CURRENT_SOURCE_DIR}/Gui/QtGui/main.cpp"
	    "${CMAKE_CURRENT_SOURCE_DIR}/Gui/QtGui/mainwindow.cpp"
	    "${CMAKE_CURRENT_SOURCE_DIR}/Gui/QtGui/mainwindow.h"
	    "${CMAKE_CURRENT_SOURCE_DIR}/Gui/QtGui/CairoCompilerLib.cpp"
	    "${CMAKE_CURRENT_SOURCE_DIR}/Gui/QtGui/CairoCompilerLib.h"
	    "${CMAKE_CURRENT_SOURCE_DIR}/Gui/QtGui/CairoDslHighlighter.cpp"
	    "${CMAKE_CURRENT_SOURCE_DIR}/Gui/QtGui/CairoDslHighlighter.h"
	    ${LIB_SRC}
	    ${BISON_Parser_OUTPUTS}
	    ${FLEX_Lexer_OUTPUTS}
	    ${GENERATED_KEYWORDS_FILE}
	)
	set_target_properties(CairoDSLEditor PROPERTIES
    OUTPUT_NAME "cairodsl-gui")
	
	set(TS_FILES ${CMAKE_CURRENT_SOURCE_DIR}/Gui/QtGui/translations/cairodsl.ts)
	qt_add_translations(CairoDSLEditor TS_FILES ${TS_FILES})
	
	include_directories(CairoDSLEditor "${CMAKE_CURRENT_SOURCE_DIR}/Gui/QtGui/" ${Cairo_INCLUDE_DIR} ${strings_SOURCE_DIR} ${linkedlists_SOURCE_DIR} ${logs_SOURCE_DIR}/src)
	
	target_link_libraries(CairoDSLEditor PRIVATE 
	    Qt6::Widgets 
	    Qt6::Xml 
	    Qt6::SvgWidgets
	)
	
	target_link_libraries(CairoDSLEditor PRIVATE LibXml2::LibXml2)
	target_link_libraries(CairoDSLEditor PRIVATE m)
	target_link_libraries(CairoDSLEditor PRIVATE ${B64_LIBRARY})
	target_link_libraries(CairoDSLEditor PRIVATE Cairo::Cairo)
	target_link_libraries(CairoDSLEditor PRIVATE PkgConfig::RSVG)
	target_link_libraries(CairoDSLEditor PRIVATE LinkedLists)
	target_link_libraries(CairoDSLEditor PRIVATE Strings)
	target_sources(CairoDSLEditor PRIVATE ${logs_SOURCE_DIR}/src/log.c)
	qt_add_resources(CairoDSLEditor
	    "resources"
	    PREFIX "/"
	    BASE "${CMAKE_CURRENT_SOURCE_DIR}/Gui/QtGui"
	    FILES
	        Gui/QtGui/icons/cairodsl.png
	)
	install(TARGETS CairoDSLEditor
  	RUNTIME DESTINATION bin
  	COMPONENT CairoDSLEditor
	)
	
	install(FILES man/cairodsl-gui.1
	    DESTINATION share/man/man1
	    COMPONENT CairoDSLEditor
	)

	install(FILES copyright
	    DESTINATION share/doc/cairodsl-gui
	    COMPONENT CairoDSLEditor
	)
	
	install(FILES
	    Gui/QtGui/README-GUI.md
	    DESTINATION share/doc/cairodsl-gui
	    COMPONENT CairoDSLEditor
	)
	install(FILES
		Gui/QtGui/icons/48x48/cairodsl.png
	    DESTINATION share/icons/hicolor/48x48/apps
	    COMPONENT CairoDSLEditor
	)
	install(FILES
		Gui/QtGui/icons/128x128/cairodsl.png
	    DESTINATION share/icons/hicolor/128x128/apps
	    COMPONENT CairoDSLEditor
	)
	install(FILES
		Gui/QtGui/icons/256x256/cairodsl.png
	    DESTINATION share/icons/hicolor/256x256/apps
	    COMPONENT CairoDSLEditor
	)
	install(FILES
		Gui/QtGui/icons/512x512/cairodsl.png
	    DESTINATION share/icons/hicolor/512x512/apps
	    COMPONENT CairoDSLEditor
	)
	
	install(FILES
		Gui/QtGui/cairodsl-gui.desktop
	    DESTINATION share/applications/
	    COMPONENT CairoDSLEditor
	)
	
	install(FILES
	    examples/README.md
	    DESTINATION share/doc/cairodsl-gui/examples/
	    COMPONENT CairoDSLEditor
	)
	
	install(FILES
	    examples/Biometres/biometre_simple_module.cairo
	    examples/Biometres/rotate.cairo
	    examples/Watch/Watch.cairo
	    DESTINATION share/doc/cairodsl-gui/examples/applications/
	    COMPONENT CairoDSLEditor
	)
	
	install(FILES
	    examples/imports/spirale.cairo
	    examples/imports/drop.svg
	    examples/imports/leaf.svg
	    examples/imports/star.svg
	    DESTINATION share/doc/cairodsl-gui/examples/import/
	    COMPONENT CairoDSLEditor
	)
	
	install(FILES
	    examples/mask.cairo
	    examples/group.cairo
	    examples/linear.cairo
	    examples/radial.cairo
	    examples/pattern.cairo
	    examples/polygon.cairo
	    examples/clip.cairo
	    examples/curve.cairo
	    DESTINATION share/doc/cairodsl-gui/examples/features/
	    COMPONENT CairoDSLEditor
	)
	
	install(FILES
	    examples/example.cairo
	    DESTINATION share/doc/cairodsl-gui/examples/showcase/
	    COMPONENT CairoDSLEditor
	)
	
	install(FILES
	    examples/outputs/clip.svg 
	    examples/outputs/curve.svg 
	    examples/outputs/example.svg
	    examples/outputs/group.svg
	    examples/outputs/linear.svg
	    examples/outputs/mask.svg
	    examples/outputs/pattern.svg
	    examples/outputs/polygon.svg
	    examples/outputs/radial.svg
	    examples/outputs/biometre_simple_module.svg
	    examples/outputs/Watch.svg
	    DESTINATION share/doc/cairodsl-gui/examples/outputs/
	    COMPONENT CairoDSLEditor
	)
endif()

include_directories(./)

install(TARGETS CairoInterpreter
  	RUNTIME DESTINATION bin
  	COMPONENT CairoInterpreter
)

install(FILES man/cairodsl.1
    DESTINATION share/man/man1
    COMPONENT CairoInterpreter
)

install(FILES copyright
    DESTINATION share/doc/cairodsl
    COMPONENT CairoInterpreter
)

install(FILES
    README.md
    README.fr.md
    docs/manual-en.md
    docs/manual-fr.md
    docs/Manual-fr.odt
    DESTINATION share/doc/cairodsl
    COMPONENT CairoInterpreter
)

install(FILES
    examples/README.md
    DESTINATION share/doc/cairodsl/examples/
    COMPONENT CairoInterpreter
)

install(FILES
    examples/Biometres/biometre_simple_module.cairo
    examples/Biometres/rotate.cairo
    examples/Watch/Watch.cairo
    DESTINATION share/doc/cairodsl/examples/applications/
    COMPONENT CairoInterpreter
)

install(FILES
    examples/imports/spirale.cairo
    examples/imports/drop.svg
    examples/imports/leaf.svg
    examples/imports/star.svg
    DESTINATION share/doc/cairodsl/examples/import/
    COMPONENT CairoInterpreter
)

install(FILES
    examples/mask.cairo
    examples/group.cairo
    examples/linear.cairo
    examples/radial.cairo
    examples/pattern.cairo
    examples/polygon.cairo
    examples/clip.cairo
    examples/curve.cairo
    DESTINATION share/doc/cairodsl/examples/features/
    COMPONENT CairoInterpreter
)

install(FILES
    examples/example.cairo
    DESTINATION share/doc/cairodsl/examples/showcase/
    COMPONENT CairoInterpreter
)

install(FILES
    examples/outputs/clip.svg 
    examples/outputs/curve.svg 
    examples/outputs/example.svg
    examples/outputs/group.svg
    examples/outputs/linear.svg
    examples/outputs/mask.svg
    examples/outputs/pattern.svg
    examples/outputs/polygon.svg
    examples/outputs/radial.svg
    examples/outputs/biometre_simple_module.svg
    examples/outputs/Watch.svg
    DESTINATION share/doc/cairodsl/examples/outputs/
    COMPONENT CairoInterpreter
)


set(CPACK_GENERATOR "DEB")

# Indispensable pour obtenir 1 fichier .deb par composant (sinon 1 seul .deb contient tout)
set(CPACK_DEB_COMPONENT_INSTALL ON)

if( QTGUI)
# Liste des composants à empaqueter
set(CPACK_COMPONENTS_ALL CairoInterpreter CairoDSLEditor)
else()
set(CPACK_COMPONENTS_ALL CairoInterpreter)
endif()

# Détection automatique des dépendances APT pour chaque .deb
set(CPACK_DEBIAN_PACKAGE_SHLIBDEPS ON)
set(CPACK_DEBIAN_PACKAGE_MAINTAINER "Damien Warin <damien.warin@gmail.com>")

# Paquet interpréteur
set(CPACK_DEBIAN_CAIROINTERPRETER_PACKAGE_NAME "cairodsl")
set(CPACK_DEBIAN_CAIROINTERPRETER_DESCRIPTION "Interpreter version of CairoDSL")
set(CPACK_DEBIAN_CAIROINTERPRETER_FILE_NAME "DEB-DEFAULT")

if(QTGUI)
    # Paquet interface graphique
    set(CPACK_DEBIAN_CAIRODSLEDITOR_PACKAGE_NAME "cairodsl-gui")
    set(CPACK_DEBIAN_CAIRODSLEDITOR_DESCRIPTION "Qt GUI Version of CairoDSL")
    set(CPACK_DEBIAN_CAIRODSLEDITOR_FILE_NAME "DEB-DEFAULT")
endif()

set(CPACK_PACKAGE_VERSION_MAJOR ${MAJOR})
set(CPACK_PACKAGE_VERSION_MINOR ${MINOR})
set(CPACK_PACKAGE_VERSION_PATCH ${RELEASE})

# Optionnel : révision du paquet Debian (ex. 1 pour le premier empaquetage de cette version)
set(CPACK_DEBIAN_PACKAGE_RELEASE "1")

include(CPack)

#to add ggdb3 : -DCMAKE_RELEASE_MODE=Debug
