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

#ifndef SIZECALCULATION_H
#define SIZECALCULATION_H

#include <QObject>
#include "objectcount.h"

class SizeCalculation: public QObject
{
    Q_OBJECT
public:
    SizeCalculation();

    struct Info
    {
        Info();

        /// total size in bytes
        quint64 totalSize;

        /// number of files and directories
        ObjectCount count;
    };

    /// Starts recursive size calculation for the directory pointed to by path.
    /// This may take some time (several seconds or even minutes), depending on
    /// the directory contents.
    void calculate(const QString& path);

    /// Asks to cancel the size calculation started by calling calculate().
    /// Note that this may not take effect immediately, but only after the
    /// current file calculation is finished.
    void requestCancellation();

signals:
    void calculationInProgress(const Info& info);
    void calculationFinished(const Info& info);
    void calculationCancelled(const Info& info);

private:
    bool cancellationRequested = false;
    unsigned int progressLimit;
};

#endif // SIZECALCULATION_H
