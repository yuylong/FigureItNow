#-------------------------------------------------
#
# Project created by QtCreator 2016-01-17T12:55:25
#
#-------------------------------------------------

QT += core gui
greaterThan(QT_MAJOR_VERSION, 4): QT += widgets svg printsupport

system ("git status") {
    GIT_BRANCH = $$system(git rev-parse --abbrev-ref HEAD)
    GIT_TIME = $$system(git show --oneline --format=\"%ci\" -s HEAD)
    # --always keeps the version non-empty in a work tree without tags, where a plain describe fails.
    APP_VERSION = $$system(git describe --tags --dirty --always)
    isEmpty(GIT_BRANCH): GIT_BRANCH = unknown
    isEmpty(GIT_TIME): GIT_TIME = unknown
    isEmpty(APP_VERSION): APP_VERSION = unknown
} else {
    GIT_BRANCH = unknown
    GIT_TIME = unknown
    APP_VERSION = unknown
}

# The values are compiled in as string literals. shell_quote() is required because GIT_TIME contains
# spaces ("2026-11-14 19:19:25 +0800"): without it qmake splits the value into several words and prefixes
# each of them with -D, which corrupts the compiled-in timestamp.
DEFINES += "GIT_BRANCH=$$shell_quote(\"$$GIT_BRANCH\")"
DEFINES += "GIT_TIME=$$shell_quote(\"$$GIT_TIME\")"
DEFINES += "APP_VERSION=$$shell_quote(\"$$APP_VERSION\")"

TARGET = FigureItNow7
TEMPLATE = app

CONFIG += c++17

# Only MinGW-w64 GCC is supported on Windows (see README_CMAKE.md); MSVC is not. The CMake build
# rejects it at configure time, so the qmake path does the same instead of failing at link time.
win32-msvc*: error("Windows builds require MinGW-w64 GCC; MSVC is not supported. See README_CMAKE.md.")

QMAKE_CXXFLAGS += -Wno-comment

SOURCES += main.cpp\
        MainWindow.cpp \
    finErrorCode.cpp \
    finFigureObject.cpp \
    finLexNode.cpp \
    finLexReader.cpp \
    finSyntaxErrorDump.cpp \
    finSyntaxErrorList.cpp \
    finSyntaxNode.cpp \
    finSyntaxReader.cpp \
    finSyntaxOptimzer.cpp \
    finSyntaxTree.cpp \
    finSyntaxError.cpp \
    finExecVariable.cpp \
    finExecFunction.cpp \
    finExecEnvironment.cpp \
    finGraphPanelBase.cpp \
    finGraphConfig.cpp \
    finFigureContainer.cpp \
    finExecOperartorCalc.cpp \
    finExecMachine.cpp \
    finFigureConfig.cpp \
    finExecFlowControl.cpp \
    finExecCompiler.cpp \
    finExecFuncMatrix.cpp \
    finExecFuncFiguring.cpp \
    finExecFuncMath.cpp \
    finExecFuncString.cpp \
    finExecFuncSystem.cpp \
    finExecFuncFile.cpp \
    finGraphTrans.cpp \
    finGraphPanelPainter.cpp \
    finGraphPanelWidget.cpp \
    finFigurePoint3D.cpp \
    finUiEdtrConfig.cpp \
    finUiEdtrFontConfigDlg.cpp \
    finUiFigureWidget.cpp \
    finGraphPanelScene.cpp \
    finFigureAlg.cpp \
    finFigurePath.cpp \
    finFigureArrow.cpp \
    finUiFigConfigDlg.cpp \
    finUiColorLabel.cpp \
    finUiGraphConfigDlg.cpp \
    finPlotFunction.cpp \
    finPlotDots.cpp \
    finExecFuncPlot.cpp \
    finPlotPolar.cpp \
    finPlotEquation2D.cpp \
    finPlotParametric.cpp \
    finUiSyntaxHighlighter.cpp \
    finUiScriptEditor.cpp \
    finUiAboutDlg.cpp \
    finUiCommandLine.cpp \
    finExecAlg.cpp \
    finExecVariableSysvar.cpp \
    finUiSysFuncList.cpp \
    finUiLanguageManager.cpp \
    finVersion.cpp

HEADERS  += MainWindow.h \
    finErrorCode.h \
    finFigureObject.h \
    finLexNode.h \
    finLexReader.h \
    finSyntaxErrorDump.h \
    finSyntaxErrorList.h \
    finSyntaxNode.h \
    finSyntaxReader.h \
    finSyntaxOptimzer.h \
    finSyntaxTree.h \
    finSyntaxError.h \
    finExecVariable.h \
    finExecFunction.h \
    finExecEnvironment.h \
    finGraphPanelBase.h \
    finGraphConfig.h \
    finFigureContainer.h \
    finExecOperartorCalc.h \
    finExecMachine.h \
    finFigureConfig.h \
    finExecFlowControl.h \
    finExecCompiler.h \
    finGraphTrans.h \
    finGraphPanelPainter.h \
    finGraphPanelWidget.h \
    finFigurePoint3D.h \
    finUiEdtrConfig.h \
    finUiEdtrFontConfigDlg.h \
    finUiFigureWidget.h \
    finGraphPanelScene.h \
    finFigureAlg.h \
    finFigurePath.h \
    finFigureArrow.h \
    finUiFigConfigDlg.h \
    finUiColorLabel.h \
    finUiGraphConfigDlg.h \
    finPlotFunction.h \
    finPlotDots.h \
    finPlotPolar.h \
    finPlotEquation2D.h \
    finPlotParametric.h \
    finUiSyntaxHighlighter.h \
    finUiScriptEditor.h \
    finUiAboutDlg.h \
    finUiCommandLine.h \
    finExecAlg.h \
    finUiSysFuncList.h \
    finUiLanguageManager.h \
    finVersion.h

FORMS    += MainWindow.ui \
    finUiEdtrFontConfigDlg.ui \
    finUiFigConfigDlg.ui \
    finUiGraphConfigDlg.ui \
    finUiScriptEditor.ui \
    finUiAboutDlg.ui \
    finUiSysFuncList.ui

DISTFILES +=

RESOURCES += \
    Icons.qrc

# Windows Explorer only shows an icon that is embedded as a Win32 resource. The .ico is not kept in
# the repository: it is derived from icons/main.png (drawn by examples/icons/main.fsc) by the same
# script the CMake build uses, so the executable icon always matches the application artwork. It is
# regenerated on every qmake run, which keeps it in sync at negligible cost.
win32 {
    FIN_APP_ICON = $$OUT_PWD/FigureItNow7.ico
    system("powershell -NoProfile -ExecutionPolicy Bypass -File \"$$PWD/cmake/PngToIco.ps1\" -SourcePNG \"$$PWD/icons/main.png\" -OutputIco \"$$FIN_APP_ICON\""): RC_ICONS = $$FIN_APP_ICON
    !exists($$RC_ICONS): warning("FigureItNow7.ico could not be generated; building without an executable icon.")
}

# Multi-language support: translation source files.
# "lrelease" compiles the .ts files into .qm; "embed_translations" puts them into
# the executable's resources under ":/i18n/". Both are only requested when lrelease exists, matching the
# CMake build, where the Linguist tools are an optional component (lrelease ships in its own package on
# several Linux distributions). Without them the build still succeeds and the UI uses the source strings.
TRANSLATIONS += \
    translations/figureitnow7_zh_CN.ts \
    translations/figureitnow7_zh_TW.ts \
    translations/figureitnow7_ja_JP.ts \
    translations/figureitnow7_en_US.ts

win32: LRELEASE_EXE = $$[QT_HOST_BINS]/lrelease.exe
else: LRELEASE_EXE = $$[QT_HOST_BINS]/lrelease

# lrelease.prf marks its compiler "no_link" for the embedded case, so the generated .qm files are not
# prerequisites of anything and rcc fails on a fresh build tree. The feature is loaded explicitly before
# target_predeps is added, because it is otherwise loaded only after this file has been parsed and its
# "no_link" assignment would overwrite that value. Every assignment stays on the top level, so it is not
# confined to a scope that has already been left when qmake generates the makefiles.
#
# Loading the feature this early also sets LRELEASE_DIR before qmake renames it per configuration, so the
# release and debug sub-makes would write the same .qm files and race when make runs both in parallel.
# Pinning the directory per configuration restores that separation; it has to happen before the feature is
# loaded, because its output pattern and QM_FILES are expanded from LRELEASE_DIR at that point. The
# single-configuration mode has no "build_pass", and one directory is enough there.
exists($$LRELEASE_EXE):build_pass:CONFIG(debug, debug|release): LRELEASE_DIR = .qm/debug
exists($$LRELEASE_EXE):build_pass:CONFIG(release, debug|release): LRELEASE_DIR = .qm/release
exists($$LRELEASE_EXE): CONFIG += lrelease embed_translations
exists($$LRELEASE_EXE): load(lrelease)
exists($$LRELEASE_EXE): lrelease.CONFIG += target_predeps
!exists($$LRELEASE_EXE): warning("lrelease not found at $$LRELEASE_EXE; building without translations.")
