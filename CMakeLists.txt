cmake_minimum_required(VERSION 3.16)

project(qt-commander VERSION 0.2.4 LANGUAGES CXX)

# create git-related constants
# -- get the current commit hash
execute_process(
  COMMAND git rev-parse HEAD
  WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
  OUTPUT_VARIABLE GIT_HASH
  OUTPUT_STRIP_TRAILING_WHITESPACE
)

# -- get the commit date
execute_process(
  COMMAND git show -s --format=%ci
  WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
  OUTPUT_VARIABLE GIT_TIME
  OUTPUT_STRIP_TRAILING_WHITESPACE
)

message("GIT_HASH is ${GIT_HASH}.")
message("GIT_TIME is ${GIT_TIME}.")

# replace git-related constants in GitInfos.cpp
configure_file(${CMAKE_CURRENT_SOURCE_DIR}/util/GitInfos.template.cpp
               ${CMAKE_CURRENT_SOURCE_DIR}/util/GitInfos.cpp
               ESCAPE_QUOTES)
# end of git-related stuff

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if (CMAKE_CXX_COMPILER_ID STREQUAL "GNU" OR CMAKE_CXX_COMPILER_ID STREQUAL "Clang")
    add_definitions (-Wall -Wextra -Wpedantic -pedantic-errors)
endif ()

if ("${CMAKE_BUILD_TYPE}" STREQUAL "Debug")
    message(STATUS "Running debug build, so translation files in application directory are used instead of files in /usr/share.")
    add_definitions (-DUSE_EMPTY_TRANSLATION_DIRECTORY=1)
endif()

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Core)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Gui)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS PrintSupport)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Multimedia)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS MultimediaWidgets)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS PdfWidgets)

find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS LinguistTools)

include_directories(${PROJECT_SOURCE_DIR})

set(PROJECT_SOURCES
        main.cpp
        mainwindow.cpp
        mainwindow.h
        mainwindow.ui
        util/GitInfos.cpp
        util/GitInfos.hpp
)

if (WIN32)
    execute_process(COMMAND windres.exe "${CMAKE_CURRENT_SOURCE_DIR}/qt-commander-icon.rc" -o "qt-commander-icon.o"
                    COMMAND_ERROR_IS_FATAL ANY)
    set(app_icon_resource "qt-commander-icon.o")
else ()
    set(app_icon_resource "")
endif()

if(${QT_VERSION_MAJOR} GREATER_EQUAL 6)
    qt_add_executable(qt-commander
        MANUAL_FINALIZATION
        ${PROJECT_SOURCES}
        checksumdialog.h checksumdialog.cpp checksumdialog.ui
        createdirectorydialog.h createdirectorydialog.cpp createdirectorydialog.ui
        directorycomparewindow.h directorycomparewindow.cpp directorycomparewindow.ui
        fileinfowindow.h fileinfowindow.cpp fileinfowindow.ui
        focustrackingtreewidget.h focustrackingtreewidget.cpp
        mountedvolumesdialog.h mountedvolumesdialog.cpp mountedvolumesdialog.ui
        renamedialog.h renamedialog.cpp renamedialog.ui
        settingsdialog.h settingsdialog.cpp settingsdialog.ui
        sizecalculationwindow.h sizecalculationwindow.cpp sizecalculationwindow.ui
        util/compare.h util/compare.cpp
        util/comparecasesensitivity.h
        util/dirutils.h util/dirutils.cpp
        util/durationutils.h util/durationutils.cpp
        util/filetypedetection.h util/filetypedetection.cpp
        util/objectcount.h util/objectcount.cpp
        util/settings.h util/settings.cpp
        util/sizecalculation.h util/sizecalculation.cpp
        viewers/hl/highlighterrule.h viewers/hl/highlighterrule.cpp
        viewers/hl/cpphighlighter.h viewers/hl/cpphighlighter.cpp
        viewers/hl/csharphighlighter.h viewers/hl/csharphighlighter.cpp
        viewers/hl/javahighlighter.h viewers/hl/javahighlighter.cpp
        viewers/hl/jsonhighlighter.h viewers/hl/jsonhighlighter.cpp
        viewers/hl/luahighlighter.h viewers/hl/luahighlighter.cpp
        viewers/hl/pascalhighlighter.h viewers/hl/pascalhighlighter.cpp
        viewers/hl/pythonhighlighter.h viewers/hl/pythonhighlighter.cpp
        viewers/hl/rusthighlighter.h viewers/hl/rusthighlighter.cpp
        viewers/hl/shellhighlighter.h viewers/hl/shellhighlighter.cpp
        viewers/hl/sqlhighlighter.h viewers/hl/sqlhighlighter.cpp
        viewers/hl/themes/theme.h
        viewers/hl/themes/defaultthemelight.h viewers/hl/themes/defaultthemelight.cpp
        viewers/hl/themes/defaultthemedark.h viewers/hl/themes/defaultthemedark.cpp
        viewers/hl/themes/themeid.h
        viewers/animationviewwindow.h viewers/animationviewwindow.cpp viewers/animationviewwindow.ui
        viewers/audioplayerwindow.h viewers/audioplayerwindow.cpp viewers/audioplayerwindow.ui
        viewers/imageviewwindow.h viewers/imageviewwindow.cpp viewers/imageviewwindow.ui
        viewers/pdfviewwindow.h viewers/pdfviewwindow.cpp viewers/pdfviewwindow.ui
        viewers/textviewwindow.h viewers/textviewwindow.cpp viewers/textviewwindow.ui
        viewers/videoplayerwindow.h viewers/videoplayerwindow.cpp viewers/videoplayerwindow.ui
        ${app_icon_resource}
    )
# Define target properties for Android with Qt 6 as:
#    set_property(TARGET qt-commander APPEND PROPERTY QT_ANDROID_PACKAGE_SOURCE_DIR
#                 ${CMAKE_CURRENT_SOURCE_DIR}/android)
# For more information, see https://doc.qt.io/qt-6/qt-add-executable.html#target-creation
else()
    if(ANDROID)
        add_library(qt-commander SHARED
            ${PROJECT_SOURCES}
        )
# Define properties for Android with Qt 5 after find_package() calls as:
#    set(ANDROID_PACKAGE_SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/android")
    else()
        add_executable(qt-commander
            ${PROJECT_SOURCES}
        )
    endif()
endif()

qt_add_translations(qt-commander TS_FILES
    lang/qt-commander_de.ts
    lang/qt-commander_en.ts
    lang/qt-commander_nl.ts
    QM_FILES_OUTPUT_VARIABLE ALL_QM_FILES
)

target_link_libraries(qt-commander PRIVATE Qt${QT_VERSION_MAJOR}::Widgets)
target_link_libraries(qt-commander PRIVATE Qt${QT_VERSION_MAJOR}::Core)
target_link_libraries(qt-commander PRIVATE Qt${QT_VERSION_MAJOR}::Gui)
target_link_libraries(qt-commander PRIVATE Qt${QT_VERSION_MAJOR}::PrintSupport)
target_link_libraries(qt-commander PRIVATE Qt${QT_VERSION_MAJOR}::Multimedia)
target_link_libraries(qt-commander PRIVATE Qt${QT_VERSION_MAJOR}::MultimediaWidgets)
target_link_libraries(qt-commander PRIVATE Qt${QT_VERSION_MAJOR}::PdfWidgets)

# Qt for iOS sets MACOSX_BUNDLE_GUI_IDENTIFIER automatically since Qt 6.1.
# If you are developing for iOS or macOS you should consider setting an
# explicit, fixed bundle identifier manually though.
if(${QT_VERSION} VERSION_LESS 6.1.0)
  set(BUNDLE_ID_OPTION MACOSX_BUNDLE_GUI_IDENTIFIER com.example.qt-commander)
endif()
set_target_properties(qt-commander PROPERTIES
    ${BUNDLE_ID_OPTION}
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

include(GNUInstallDirs)
install(TARGETS qt-commander
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
if (LINUX)
    install(FILES ${ALL_QM_FILES} DESTINATION ${CMAKE_INSTALL_DATADIR}/qt-commander/translations)
endif()

if(QT_VERSION_MAJOR EQUAL 6)
    qt_finalize_executable(qt-commander)
endif()
