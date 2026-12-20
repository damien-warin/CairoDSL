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

#ifndef OPMATHS_H_
#define OPMATHS_H_

#ifdef __cplusplus
extern "C" {
#endif

#include <Op.h>

typedef struct op_init_random
{
	Op super;
	Op *value;

}OpInitRandom;

typedef struct op_random
{
	Op super;
	Op *value;

}OpRandom;

#include <OpMaths.proto.h>

#ifdef __cplusplus
}
#endif

#endif /* OPMATHS_H_ */
