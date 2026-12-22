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

#include "sizecalculation.h"

#include <QDirIterator>
#if defined(_WIN32)
#include <windows.h>
#else
#include <sys/stat.h>
#endif

quint64 GetSymLinkSize(const QFileInfo& info)
{
    const std::string path = info.absoluteFilePath().toStdString();
#if defined(_WIN32)
    WIN32_FILE_ATTRIBUTE_DATA buffer;
    const auto ret = GetFileAttributesExA(path.c_str(), GetFileExInfoStandard, &buffer);
    if (ret == 0)
    {
        // GetFileAttributesExA() failed.
        return 0;
    }

    return buffer.nFileSizeLow + (static_cast<quint64>(buffer.nFileSizeHigh) << 32);
#else
    // On Linux, we can use lstat() to get the size of the symbolic link.
    struct stat buffer;
    const int ret = lstat(path.c_str(), &buffer);
    if ((ret != 0) || (buffer.st_size < 0))
    {
        // lstat() failed or size is implausible, return zero as size.
        return 0;
    }

    return buffer.st_size;
#endif
}

SizeCalculation::SizeCalculation()
    : cancellationRequested(false)
    , progressLimit(10)
{
}

void SizeCalculation::calculate(const QString &path)
{
    Info result;
    unsigned int progress = 0;
    QDirIterator iterator(path, QDir::Filter::AllEntries | QDir::Filter::NoDotAndDotDot
                                    | QDir::Filter::Hidden | QDir::Filter::System,
                          QDirIterator::Subdirectories);
    while (iterator.hasNext())
    {
        if (cancellationRequested)
        {
            emit calculationCancelled(result);
            return;
        }
#if (QT_VERSION >= QT_VERSION_CHECK(6, 3, 0))
        const QFileInfo info = iterator.nextFileInfo();
#else
        const QString file_path = iterator.next();
        const QFileInfo info = QFileInfo(file_path);
#endif
        if (info.isDir())
        {
            ++result.count.numDirs;
        }
        else
        {
            ++result.count.numFiles;
            if (info.isSymbolicLink())
            {
                result.totalSize += GetSymLinkSize(info);
            }
            else
            {
                result.totalSize += info.size();
            }
        }

        // Maybe this should only be emitted every tenth or 100th iteration.
        ++progress;
        if (progress >= progressLimit)
        {
            progress = 0;
            emit calculationInProgress(result);
        }
    }

    emit calculationFinished(result);
}

void SizeCalculation::requestCancellation()
{
    cancellationRequested = true;
}

SizeCalculation::Info::Info()
    : totalSize(0)
    , count(ObjectCount())
{
}
