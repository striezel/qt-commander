/*
 -------------------------------------------------------------------------------
    This file is part of the Qt Commander file manager.
    Copyright (C) 2026  Dirk Stolle

    This program is free software: you can redistribute it and/or modify
    it under the terms of the GNU General Public License as published by
    the Free Software Foundation, either version 3 of the License, or
    (at your option) any later version.

    This program is distributed in the hope that it will be useful,
    but WITHOUT ANY WARRANTY; without even the implied warranty of
    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
    GNU General Public License for more details.

    You should have received a copy of the GNU General Public License
    along with this program.  If not, see <http://www.gnu.org/licenses/>.
 -------------------------------------------------------------------------------
*/

#include "jsonhighlighter.h"

JsonHighlighter::JsonHighlighter(const Theme& theme, QTextDocument* parent)
    : QSyntaxHighlighter(parent)
    , rules(QList<HighlighterRule>())
{
    HighlighterRule rule;

    // special literals
    rule.pattern = QRegularExpression(QStringLiteral("\\b(true|false|null)\\b"));
    rule.format = theme.constants();
    rules.append(rule);

    // numeric literals
    rule.pattern = QRegularExpression(QStringLiteral("\\b(\\-?[0-9]+(\\.[0-9]+)?([eE]([+\\-])?[0-9]+)?)\\b"));
    rule.format = theme.constants();
    rules.append(rule);

    // string literal
    rule.pattern = QRegularExpression(QStringLiteral("\".*[^\\\\]\""), QRegularExpression::InvertedGreedinessOption);
    rule.format = theme.stringLiteral();
    rules.append(rule);

    // special escape sequences
    rule.pattern = QRegularExpression(QStringLiteral("\\\\(\"|\\|\\/|b|f|n|r|t|u[0-9a-fA-F]{4})"));
    rule.format = theme.special();
    rules.append(rule);
}

void JsonHighlighter::highlightBlock(const QString &text)
{
    for (const HighlighterRule& rule : std::as_const(rules))
    {
        QRegularExpressionMatchIterator matchIterator = rule.pattern.globalMatch(text);
        while (matchIterator.hasNext())
        {
            const QRegularExpressionMatch match = matchIterator.next();
            setFormat(match.capturedStart(), match.capturedLength(), rule.format);
        }
    }
}
