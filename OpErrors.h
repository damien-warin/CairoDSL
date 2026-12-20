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

#ifndef OPERRORS_H_
#define OPERRORS_H_

#define MESSAGE_LIST \
    X(INDEX_OUT_OF_RANGE, "Index %zu out of range (size: %zu)") \
    X(NEGATIVE_INDEX, "Index %zu is < 0") \
    X(BAD_OPERANDE_TYPE, "Type %s waited, not %s")\
    X(BAD_OPERANDE_TYPE_NAMED, "%s : Type %s waited, not %s")\
    X(BAD_OPERANDES_TYPE, "Types %s waited, not %s and %s")\
    X(BAD_LEFT_OPERANDE_TYPE, "Left operande type %s waited, not %s")\
    X(BAD_INDEX_TYPE, "Index type %s waited, not %s")\
    X(EMPTY_RIGHT_OPERANDE, "Right operande is empty")\
    X(EMPTY_RIGHT_OPERANDE_NAMED, "Right operande %s is empty")\
    X(NOT_ENOUGH_RIGHT_OPERANDE_NAMED, "Not enough elements in operande for %s : %zu elements, %zu waited")\
	X(INCOMPATIBLES_TYPES, "Trying to record a value from incompatible type %s (%s waited)")\
	X(INCOMPATIBLES_TYPES_NAMED, "%s is trying to record a value from incompatible type %s (%s waited)")\
	X(0_NOT_ALLOWED, "0 not allowed as %s in %s")\
	X(OPERANDES_DIFFERENT_SIZES, "Must have same type and equal sizes, here %zu <> %zu")\
	X(OPERANDES_DIFFERENT_TYPES, "Must have same type and equal sizes, here %s <> %s")

#define X(id, format) MSG_##id,

typedef enum
{
    MESSAGE_LIST
    MSG_COUNT
} OpErrorID;

#undef X

#define X(id, format) [MSG_##id] = format,

static const char *Op_error_messages[] =
{
    MESSAGE_LIST
};

#undef X

#endif
