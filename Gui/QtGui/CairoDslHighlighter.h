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

#include <QSyntaxHighlighter>
#include <QRegularExpression>
#include <QTextCharFormat>

class CairoDslHighlighter : public QSyntaxHighlighter {
    Q_OBJECT
public:
    CairoDslHighlighter(QTextDocument *parent = nullptr);
    // Méthode pour mettre à jour les symboles dynamiques trouvés dans les includes
    void setDynamicSymbols(const QSet<QString> &modules, const QSet<QString> &variables);
    void setIncludesRules(const QSet<QString> &modules, const QSet<QString> &variables);

protected:
    void highlightBlock(const QString &text) override;

private:
    struct HighlightingRule {
        QRegularExpression pattern;
        QTextCharFormat format;
    };

    // Formats de style
    QTextCharFormat keywordFormat;
    QTextCharFormat sysvarFormat;
    QTextCharFormat functionFormat;
    QTextCharFormat commentFormat;
    QTextCharFormat numberFormat;

    QVector<HighlightingRule> staticRules;   // Règles fixes (lexer, nombres, etc.)
    QVector<HighlightingRule> staticPriorityRules;   // Rules fixed by comments
    QVector<HighlightingRule> dynamicRules;  // Règles dynamiques (variables, modules)
    QSet<QString> lastKnownModules;
    QSet<QString> lastKnownVariables;
};
