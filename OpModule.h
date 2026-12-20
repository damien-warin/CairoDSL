/*
 * CairoDSL
 * Copyright (C) 2026 Damien Warin
 *
 * SPDX-License-Identifier: GPL-3.0-only
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License
 * version 3 only, as published by the Free Software Foundation.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program. If not, see <https://www.gnu.org/licenses/>.
 */

#ifndef OPMODULE_H_
#define OPMODULE_H_

#ifdef __cplusplus
extern "C" {
#endif

#include <OpCanva.h>
#include <String.h>

typedef struct op_launch_module OpLaunchModule;


typedef struct op_module
{
	String name;
	OpCanvaContext *ctx;
	OpCanvaBloc *root;
	size_t number_of_arguments;
	OpLaunchModule *current_launcher;
}OpModule;

typedef struct op_launch_module
{
	Op super;//Must be First
	OpModule *module;
	OpCanvaContext *parent;
	Op **call_args;
	Op *childs;
	size_t number_of_call_args;
} OpLaunchModule;

typedef struct op_launch_module_childs
{
	Op super;//Must be First
	OpModule *module;
} OpLaunchModuleChilds;

typedef struct op_return
{
	Op super;//Must be First
	Op *ret;
	OpContext *parent;
} OpReturn;


#include <OpModule.proto.h>

#ifdef __cplusplus
}
#endif

#endif /* OPMODULE_H_ */
