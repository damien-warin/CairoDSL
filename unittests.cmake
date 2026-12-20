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

if(NOT PROJECT_IS_TOP_LEVEL)
    set(EXTERNAL_PROJECT ON)
else()
    set(EXTERNAL_PROJECT OFF)
endif()
if(NOT EXTERNAL_PROJECT)
    # Thanks to http://neyasystems.com/an-engineers-guide-to-unit-testing-cmake-and-boost-unit-tests/ for this part
    #Setup CMake to run tests
    option(BUILD_UNITTESTS "Create unittests target in makefile with allow to run unittests put into tests directory")
    if(BUILD_TESTS)
        enable_testing()

        #I like to keep test files in a separate source directory called test
        file(GLOB TEST_SRCS RELATIVE ${CMAKE_CURRENT_SOURCE_DIR} unittests/*.c)

        #Run through each source
        foreach(testSrc ${TEST_SRCS})
                #Extract the filename without an extension (NAME_WE)
                get_filename_component(testName ${testSrc} NAME_WE)

                #Add compile target
                add_executable(${testName} ${testSrc})

                #link to Boost libraries AND your targets and dependencies
                target_link_libraries(${testName} PRIVATE ${testLink})
                target_link_libraries(${testName} PRIVATE LibXml2::LibXml2)
				target_link_libraries(${testName} PRIVATE LinkedLists)
				target_link_libraries(${testName} PRIVATE Strings)
				
				target_include_directories(${testName} PRIVATE ${linkedlists_SOURCE_DIR})
				target_include_directories(${testName} PRIVATE ${strings_SOURCE_DIR})
				
				find_package(Cairo)
				target_link_libraries(${testName} PRIVATE Cairo::Cairo)

                #I like to move testing binaries into a testBin directory
                set_target_properties(${testName} PROPERTIES 
                    RUNTIME_OUTPUT_DIRECTORY  ${CMAKE_CURRENT_SOURCE_DIR}/testBin)

                #Finally add it to test execution - 
                #Notice the WORKING_DIRECTORY and COMMAND
                add_test(NAME ${testName} 
                         WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/testBin 
                         COMMAND ${CMAKE_CURRENT_SOURCE_DIR}/testBin/${testName} )
        endforeach(testSrc)
    endif()
endif()
