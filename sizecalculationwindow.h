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

#ifndef SIZECALCULATIONWINDOW_H
#define SIZECALCULATIONWINDOW_H

#include <QMainWindow>
#include <QThread>

#include "util/sizecalculation.h"

namespace Ui {
class SizeCalculationWindow;
}

class SizeCalculationWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit SizeCalculationWindow(const QString& path, QWidget *parent = nullptr);
    ~SizeCalculationWindow();

signals:
    void calculate(const QString& path);

protected:
    void closeEvent(QCloseEvent* event) override;
    void showEvent(QShowEvent* event) override;

private slots:
    void calculationInProgress(const SizeCalculation::Info& info);
    void calculationFinished(const SizeCalculation::Info& info);
    void calculationCancelled(const SizeCalculation::Info& info);

    void btnOkClicked();
    void btnCancelClicked();

private:
    Ui::SizeCalculationWindow *ui;

    QString path;
    QThread thread;
    bool initialShowDone;
    SizeCalculation* calculation;
    QLocale loc;
};

#endif // SIZECALCULATIONWINDOW_H
