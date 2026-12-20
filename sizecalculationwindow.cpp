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

#include "sizecalculationwindow.h"
#include "ui_sizecalculationwindow.h"

SizeCalculationWindow::SizeCalculationWindow(const QString& path, QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::SizeCalculationWindow)
    , path(path)
    , initialShowDone(false)
    , calculation(nullptr)
{
    ui->setupUi(this);
    loc = locale();

    ui->lblLocationData->setText(path);

    connect(ui->btnOK, &QPushButton::clicked, this, &SizeCalculationWindow::btnOkClicked);
    connect(ui->btnCancel, &QPushButton::clicked, this, &SizeCalculationWindow::btnCancelClicked);
}

SizeCalculationWindow::~SizeCalculationWindow()
{
    delete ui;
}

void SizeCalculationWindow::closeEvent(QCloseEvent *event)
{
    thread.quit();
    thread.wait(250);

    // do the usual event handling inherited from base class
    this->QMainWindow::closeEvent(event);

    // ensure deletion
    this->deleteLater();
}

void SizeCalculationWindow::showEvent(QShowEvent *event)
{
    Q_UNUSED(event);

    if (initialShowDone)
    {
        return;
    }

    initialShowDone = true;

    calculation = new SizeCalculation();
    calculation->moveToThread(&thread);

    connect(&thread, &QThread::finished, calculation, &QObject::deleteLater);
    connect(this, &SizeCalculationWindow::calculate, calculation, &SizeCalculation::calculate);
    connect(calculation, &SizeCalculation::calculationInProgress, this, &SizeCalculationWindow::calculationInProgress);
    connect(calculation, &SizeCalculation::calculationFinished, this, &SizeCalculationWindow::calculationFinished);
    connect(calculation, &SizeCalculation::calculationCancelled, this, &SizeCalculationWindow::calculationCancelled);

    thread.start();
    calculate(path);
}

void SizeCalculationWindow::calculationInProgress(const SizeCalculation::Info &info)
{
    ui->lblContentsData->setText(info.count.text());
    ui->lblSizeData->setText(loc.formattedDataSize(info.totalSize)
                             + " (" + loc.toString(info.totalSize)
                             + (info.totalSize != 1 ? tr(" bytes)") : tr(" byte)")));
}

void SizeCalculationWindow::calculationFinished(const SizeCalculation::Info &info)
{
    calculationInProgress(info);
    ui->btnCancel->setEnabled(false);
}

void SizeCalculationWindow::calculationCancelled(const SizeCalculation::Info &info)
{
    calculationInProgress(info);
    ui->btnCancel->setEnabled(false);
    ui->statusbar->showMessage(tr("Calculation was cancelled. Values are incomplete and only reflect partial contents and size."));
}

void SizeCalculationWindow::btnOkClicked()
{
    thread.quit();
    if (!thread.wait(250))
    {
        thread.terminate();
        thread.wait();
    }
    (void) this->close();
}

void SizeCalculationWindow::btnCancelClicked()
{
    calculation->requestCancellation();
}
