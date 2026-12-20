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
	#Setup CMake to run tests
   	option(BUILD_UNITTESTS "Create unittests target in makefile with allow to run unittests put into tests directory")
   	if(BUILD_TESTS)
		enable_testing()
		
		find_package(Python3 REQUIRED COMPONENTS Interpreter)
		
		set(VISUAL_TEST_RUNNER "${CMAKE_SOURCE_DIR}/run_functionnal_test.py")
		
		function(add_visual_test TEST_NAME INPUT_SCRIPT)
		    add_test(
              NAME ${TEST_NAME}
              COMMAND Python3::Interpreter "${VISUAL_TEST_RUNNER}" "$<TARGET_FILE:CairoInterpreter>" ${INPUT_SCRIPT}
            )
		endfunction()
		file(GLOB FUNCTEST_SRCS ${CMAKE_SOURCE_DIR}/functests/test_*.cairo)
		foreach(functest ${FUNCTEST_SRCS})
			get_filename_component(testName ${functest} NAME_WE)


			add_visual_test(
				${testName}
				"${functest}"
			)
		endforeach()
	endif()
endif()
