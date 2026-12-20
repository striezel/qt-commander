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

#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "util/filetypedetection.h"
#include "util/objectcount.h"
#include "util/settings.h"

#include <QMainWindow>
#include <QActionGroup>
#include <QDir>
#include <QString>
#include <QTreeWidget>
#include <QTranslator>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr, const QStringList& positionalArgs = {});
    ~MainWindow();

public slots:
    void textViewerFontChanged(const QFont& new_font);
    void textViewerAutoSelectChanged(const bool autoSelect);
    void textViewerHightlightingThemeChanged(const ThemeId theme);
    void videoPlayerAutoPlayChanged(const bool autoPlay);
    void videoPlayerLoopForeverChanged(const bool loopForever);
    void videoPlayerVolumeChanged(const int volume);
    void audioPlayerAutoPlayChanged(const bool autoPlay);
    void audioPlayerLoopForeverChanged(const bool loopForever);
    void audioPlayerVolumeChanged(const int volume);
    void selectedHashAlgorithmChanged(const QCryptographicHash::Algorithm algorithm);
    void changeLeftTree(const QString& newPath);
    void changeRightTree(const QString& newPath);

private slots:
    void treeItemDoubleClicked(QTreeWidgetItem* item, int column);
    void leftTreeWidgetActivated(const QModelIndex& idx);
    void rightTreeWidgetActivated(const QModelIndex& idx);

    void btnGoUpClicked();
    void btnGoHomeClicked();

    void btnRemoveClicked();
    void btnCreateDirectoryClicked();
    void btnMoveClicked();
    void btnCopyClicked();
    void btnViewClicked();

    void actionShowFileInfoTriggered();

    void actionShowHiddenFilesTriggered(bool checked = false);
    void actionShowSystemFilesTriggered(bool checked = false);
    void actionHideFilesTriggered(bool checked = false);

    void actionSortBySomethingTriggered(bool checked = false);
    void actionReverseSortTriggered(bool checked = false);

    void actionSortIgnoreCaseTriggered(bool checked = false);

    void actionSortSomethingFirstTriggered(bool checked = false);

    void actionUseProvidedIconsTriggered(bool checked = false);

    void actionShowFormattedSizeTriggered(bool checked = false);

    void actionRefreshTriggered();

    void actionCalculateChecksumTriggered();
    void actionCompareDirectoriesTriggered();
    void actionRenameTriggered();
    void actionCalculateDirectorySizeTriggered();

    void actionEditSettingsTriggered();
    void actionSaveSettingsTriggered();
    void actionLoadSettingsTriggered();
    void actionRestoreDefaultSettingsTriggered();

    void actionLanguageEnglishTriggered(bool checked = false);
    void actionLanguageGermanTriggered(bool checked = false);
    void actionLanguageDutchTriggered(bool checked = false);

    void actionShowMountpointsTriggered();
    void actionAboutQtCmdrTriggered();
    void actionAboutQtTriggered();

private:
    Ui::MainWindow *ui;

    QDir currentDirectoryLeft;
    QDir currentDirectoryRight;

    ObjectCount objectCountLeft;
    ObjectCount objectCountRight;

    Settings settings;

    QActionGroup sortActionGroup;
    QActionGroup whatFirstGroup;
    QActionGroup languageGroup;

    static const QString translatorPrefix;
    static const QString translatorDirectory;
    QTranslator translator;

    FileTypeDetection detection;

    /// Returns the path of the initial directory by looking at the positional
    /// command-line arguments given in positionalArgs. More specifically, the
    /// entry at the given index is considered, if that is a valid index.
    /// Returns the home directory, if the given directory does not exist.
    ///
    /// @param positionalArgs  positional command-line arguments from QCommandLineParser
    /// @param index the index to look at; use 0 for left and 1 for right side
    QString initialDirectory(const QStringList& positionalArgs, const qsizetype index) const;

    void fillTreeWidget(QTreeWidget* treeWidget, const QString& path, const bool selectFirst = false, const QString& selectedItemName = "");

    /// Checks whether the left tree widget is the latest tree widget to get
    /// the focus.
    bool leftTreeIsLatest() const;

    /// Returns the latest tree widget, i.e. the left or the right one.
    QTreeWidget* latestTreeWidget() const;

    /// Returns the "other" tree widget, i. e. the one which is not the latest.
    QTreeWidget* otherTreeWidget() const;

    /// Returns a reference to the current directory of the "latest" tree widget.
    const QDir& currentDirectory() const;

    /// Returns a reference to the current directory of the "other" tree widget.
    const QDir& otherDirectory() const;

    /// Refreshes the current (latest) view.
    void refreshCurrentView();

    /// Refreshes both views.
    void refreshBothViews();

    /// Refreshes the given tree widget.
    ///
    /// @param treeWidget  the widget to refresh - must not be nullptr
    /// @param dir         the directory which shall be listed in the tree widget
    /// @param showStatusMessage  whether to show a message about the refresh in the status bar
    void refreshView(QTreeWidget* treeWidget, const QDir& dir, const bool showStatusMessage = true);

    /// Creates connections between signals and slots for buttons in lower half of the window.
    void connectButtons();

    /// Creates connections between signals and slots for menu actions.
    void connectMenuActions();

    void setUpActionGroups();

    void putSettingsIntoGui(const Settings& settings, const bool avoidRefresh = false);

    void changeLanguage(const QLocale& new_locale, QAction* action);

    void attemptToLoadMatchingTranslation();
};
#endif // MAINWINDOW_H
