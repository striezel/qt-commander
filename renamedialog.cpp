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

#include "renamedialog.h"
#include "ui_renamedialog.h"

#include <QFileInfo>

RenameDialog::RenameDialog(const QString& fileName, QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::RenameDialog)
{
    ui->setupUi(this);
    const QFileInfo info(fileName);
    ui->lnEdNewName->setText(info.fileName());
    ui->lblRename->setText(tr("Rename '%1' to:").arg(info.fileName()));
}

RenameDialog::~RenameDialog()
{
    delete ui;
}

QString RenameDialog::newName() const
{
    return ui->lnEdNewName->text().trimmed();
}
