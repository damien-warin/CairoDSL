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

#pragma once


#include <QString>
#include <QList>

extern "C"
{
#include <String.h>
#include <Op.h>

int cairo_parse(String *buffer, String *prefix, String *out, QList<struct MessageItem> &msgs, int *is_xml, int *width, int *height);
}

struct MessageItem {
	OpRunningState state;
    QString text;
    QString filename;
    int firstLine = -1;
    int firstColumn = -1;
    int lastLine = -1;
    int lastColumn = -1;
};
// Méthode simulée qui prend le code DSL et retourne le XML
int processlib(const QString& code, const QString &filepath, QList<struct MessageItem> &msgs, QByteArray &output, bool &is_xml, int *width, int *height);
