/*-
 * GNU GENERAL PUBLIC LICENSE, version 3
 * See LICENSE file for detail.
 *
 * Author: Yulong Yu
 * Copyright(c) 2015-2026 Yulong Yu. All rights reserved.
 */

/*! \file main.cpp
 *  \brief Application entry point for FigureItNow7.
 *
 *  Selects GUI or console startup, configures application identity and UI language, and on Windows
 *  installs a UTF-8 Qt message handler so translated diagnostics remain readable in consoles,
 *  pipes, and redirected files.
 */

#include <QApplication>
#include <QFile>

#include <cstdlib>

#include "MainWindow.h"
#include "finUiCommandLine.h"
#include "finUiLanguageManager.h"

#ifdef Q_OS_WIN
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif


#ifdef Q_OS_WIN
/*!
 *  \brief Writes every Qt log record as UTF-8 instead of the local 8-bit code page.
 *
 *  Qt's default Windows handler falls back to the active ANSI code page (for example GBK) when
 *  stderr is a pipe or a file, which garbles translated messages once they are no longer pure
 *  ASCII. Writing UTF-8 bytes directly, together with the UTF-8 console code page installed by
 *  _setupUtf8Console(), keeps the text readable in consoles, pipes and redirected files alike.
 *
 *  \param type  Severity of the log record.
 *  \param context  Source and category context of the record, unused here.
 *  \param msg  Message text to write.
 */
static void _utf8MessageHandler(QtMsgType type, const QMessageLogContext &context, const QString &msg)
{
    Q_UNUSED(context);

    QByteArray line = msg.toUtf8();
    line.append('\n');

    DWORD written = 0;
    HANDLE handle = GetStdHandle(STD_ERROR_HANDLE);
    bool writtenToConsole = false;
    if ( handle != nullptr && handle != INVALID_HANDLE_VALUE ) {
        writtenToConsole = WriteFile(handle, line.constData(),
                                    static_cast<DWORD>(line.size()), &written, nullptr) != FALSE;
    }

    // No console attached (typical for the GUI entry): keep the record visible to a debugger.
    if ( !writtenToConsole ) {
        OutputDebugStringW(msg.toStdWString().c_str());
        OutputDebugStringW(L"\n");
    }

    // Preserve the abort-on-fatal contract of the default handler.
    if ( type == QtFatalMsg )
        abort();
}

/*!
 *  \brief Switches the console to UTF-8 and installs the UTF-8 message handler.
 */
static void _setupUtf8Console()
{
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    qInstallMessageHandler(_utf8MessageHandler);
}
#endif


/*!
 *  \brief Sets the organization and application names used to locate the settings file.
 *
 *  QSettings derives the INI path from these names, so they must be set before the language manager
 *  reads or writes the settings file.
 */
static void _setupApplicationIdentity()
{
    QCoreApplication::setOrganizationName(QStringLiteral("FigureItNow"));
    QCoreApplication::setApplicationName(QStringLiteral("FigureItNow7"));
}

/*!
 *  \brief Reports whether the application should start in GUI mode.
 *
 *  Console mode is selected when \c -c or \c --console appears in the command-line arguments.
 *
 *  \param argc  Number of command-line arguments.
 *  \param argv  Command-line argument array.
 *  \return \c true for GUI startup; \c false for console startup.
 */
static bool _isGUIStartUp(int argc, char *argv[]) {
    for ( int i = 1; i < argc; i++ ) {
        if ( qstrcmp(argv[i], "-c") == 0 ||
             qstrcmp(argv[i], "--console") == 0 )
            return false;
    }
    return true;
}

/*!
 *  \brief Opens existing script files passed on the command line, or creates an empty document.
 *
 *  Arguments that name existing files are opened in the main window. When none of them is an
 *  existing file, a new empty script document is created instead.
 *
 *  \param mw  Main window that receives the script documents. Must not be \c nullptr.
 *  \param argc  Number of command-line arguments.
 *  \param argv  Command-line argument array.
 */
static void _loadScriptFiles(MainWindow *mw, int argc, char *argv[])
{
    int filecnt = 0;
    for ( int i = 1; i < argc; i++ ) {
        if ( QFile(QString(argv[i])).exists() ) {
            mw->openScriptFile(QString(argv[i]));
            filecnt++;
        }
    }
    if ( filecnt <= 0 )
        mw->createNewScriptFile();
}

/*!
 *  \brief Runs the graphical application.
 *
 *  Creates QApplication, configures application identity and saved language, opens command-line
 *  scripts in the main window, and enters the Qt event loop.
 *
 *  \param argc  Number of command-line arguments.
 *  \param argv  Command-line argument array.
 *  \return Event loop exit code.
 */
static int _guiMain(int argc, char *argv[])
{
    QApplication a(argc, argv);
    _setupApplicationIdentity();
    finUiLanguageManager::getInstance()->applySavedLanguage();

    MainWindow w;
    _loadScriptFiles(&w, argc, argv);
    w.show();

    return a.exec();
}

/*!
 *  \brief Runs the non-interactive command-line application.
 *
 *  Creates QApplication for Qt infrastructure, configures application identity and saved language,
 *  executes finUiCommandLine, and exits without entering the GUI event loop.
 *
 *  \param argc  Number of command-line arguments.
 *  \param argv  Command-line argument array.
 *  \return \c 0 after command-line work completes.
 */
static int _consoleMain(int argc, char *argv[])
{
    QApplication a(argc, argv);
    _setupApplicationIdentity();
    finUiLanguageManager::getInstance()->applySavedLanguage();

    finUiCommandLine cmdline(argc, argv);
    cmdline.work();

    a.quit();
    return 0;
}

/*!
 *  \brief Application entry point.
 *
 *  Installs Windows UTF-8 console handling when applicable, chooses GUI or console startup from
 *  the command-line arguments, and returns the selected entry point's result.
 *
 *  \param argc  Number of command-line arguments.
 *  \param argv  Command-line argument array.
 *  \return Exit code from _guiMain() or _consoleMain().
 */
int main(int argc, char *argv[])
{
#ifdef Q_OS_WIN
    _setupUtf8Console();
#endif

    bool isgui = _isGUIStartUp(argc, argv);

    if ( isgui )
        return _guiMain(argc, argv);
    else
        return _consoleMain(argc, argv);
}
