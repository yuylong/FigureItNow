/*-
 * GNU GENERAL PUBLIC LICENSE, version 3
 * See LICENSE file for detail.
 *
 * Author: Yulong Yu
 * Copyright(c) 2015-2026 Yulong Yu. All rights reserved.
 */

/*! \file MainWindow.h
 *  \brief Declaration of the application's main window.
 *
 *  This file declares MainWindow, the QMainWindow that hosts script editor tabs, default figure
 *  and graph configuration, the system function list, and the application menus and actions.
 */

#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QGraphicsScene>

#include "finErrorCode.h"
#include "finUiEdtrConfig.h"
#include "finUiScriptEditor.h"


class QAction;
class QActionGroup;

namespace Ui {
class MainWindow;
}

/*! \class MainWindow
 *  \brief Main application window for editing and drawing FIN scripts.
 *
 *  The window manages script editor tabs, file actions, default figure and graph configuration,
 *  figure export and printing, the system function dock, and runtime UI language switching.
 */
class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    /*!
     *  \brief Constructs the main window.
     *
     *  Initializes the generated UI, default file directory, language actions, and translated text.
     *
     *  \param parent  Parent widget, or \c nullptr when the window has no parent.
     */
    explicit MainWindow(QWidget *parent = 0);

    /*! \brief Destroys the main window and its generated UI. */
    ~MainWindow();

    /*!
     *  \brief Opens a script file in a new editor tab.
     *  \param filepath  Path of the script file to open.
     *  \return \ref finErrorKits::EC_SUCCESS on success, or an error code if the editor cannot be created or the file cannot be opened.
     */
    finErrorCode openScriptFile(const QString &filepath);

    /*!
     *  \brief Creates an empty script editor tab.
     *  \return \ref finErrorKits::EC_SUCCESS on success, or an error code if the editor cannot be created.
     */
    finErrorCode createNewScriptFile();

    /*!
     *  \brief Reloads the registered system functions into the dock widget.
     *  \return \ref finErrorKits::EC_SUCCESS on success, or an error code if the root environment is unavailable.
     */
    finErrorCode refreshSysFuncList();

private slots:
    /*! \brief Creates a new empty script document. */
    void on_actNew_triggered();

    /*! \brief Prompts for a script file and opens it in a new tab. */
    void on_actOpen_triggered();

    /*! \brief Saves the current script to its existing file path. */
    void on_actSave_triggered();

    /*! \brief Prompts for a path and saves the current script under a new name. */
    void on_actSaveAs_triggered();

    /*! \brief Opens a print preview dialog for the current script text. */
    void on_actPrint_triggered();

    /*! \brief Closes the current script editor tab. */
    void on_actClose_triggered();

    /*! \brief Closes the main window. */
    void on_actQuit_triggered();

    /*! \brief Undoes the latest edit in the current script editor. */
    void on_actUndo_triggered();

    /*! \brief Redoes the latest undone edit in the current script editor. */
    void on_actRedo_triggered();

    /*! \brief Cuts the current script selection. */
    void on_actCut_triggered();

    /*! \brief Copies the current script selection. */
    void on_actCopy_triggered();

    /*! \brief Pastes clipboard text into the current script editor. */
    void on_actPaste_triggered();

    /*! \brief Edits the default figure configuration and applies it to all editors. */
    void on_actDefFigConfig_triggered();

    /*! \brief Edits the default graph configuration and applies it to all editors. */
    void on_actDefGraphConfig_triggered();

    /*! \brief Edits the script editor properties and applies them to all editors. */
    void on_actEditorProperty_triggered();

    /*! \brief Compiles and executes the current script and draws its figure. */
    void on_actDraw_triggered();

    /*! \brief Exports the current figure to a PDF file. */
    void on_actExportPDF_triggered();

    /*! \brief Exports the current figure to a raster image file. */
    void on_actExportImage_triggered();

    /*! \brief Exports the current figure to an SVG file. */
    void on_actExportSVG_triggered();

    /*! \brief Copies the current figure to the clipboard. */
    void on_actCopyFig_triggered();

    /*! \brief Opens a print preview dialog for the current figure. */
    void on_actPrintFig_triggered();

    /*! \brief Opens the script language manual in the default browser. */
    void on_actManual_triggered();

    /*! \brief Opens the project wiki home page for the current UI language in the default browser. */
    void on_actWiki_triggered();

    /*! \brief Shows the About dialog. */
    void on_actAbout_triggered();

    /*!
     *  \brief Updates the tab title and window title when a script's modified state changes.
     *  \param modified  New modified state reported by the script editor.
     */
    void scriptEditor_scriptModificationChanged(bool modified);

    /*!
     *  \brief Updates the window title when another document tab becomes current.
     *  \param index  Index of the newly current tab.
     */
    void on_tbwDocumentList_currentChanged(int index);

    /*!
     *  \brief Closes the document tab requested by the user.
     *  \param index  Index of the tab to close.
     */
    void on_tbwDocumentList_tabCloseRequested(int index);

    /*!
     *  \brief Inserts the prototype of an activated system function into the current editor.
     *  \param name  Name of the activated function list item.
     *  \param propmap  Metadata of the activated function list item.
     */
    void on_dwcSysFuncList_itemTriggerred(const QString &name, const QMap<QString, QVariant> &propmap);

    /*!
     *  \brief Applies the language selected in the language action group.
     *  \param action  Triggered language action.
     */
    void languageAction_triggered(QAction *action);

protected:
    /*!
     *  \brief Closes all script editors after prompting to save modified documents.
     *  \param event  Close event to accept or ignore.
     */
    virtual void closeEvent(QCloseEvent *event);

    /*!
     *  \brief Retranslates generated and code-composed UI text on language changes.
     *  \param event  Event to process.
     */
    virtual void changeEvent(QEvent *event);

private:
    Ui::MainWindow *ui;                 //!< Generated UI widgets from the .ui form.
    finFigureConfig _defFigConfig;      //!< Default figure configuration applied to new editors.
    finGraphConfig _defGraphConfig;     //!< Default graph configuration applied to new editors.
    finUiEdtrConfig _edtrConfig;        //!< Script editor appearance applied to all editors.
    QActionGroup *_langActionGroup;     //!< Mutually exclusive UI language actions.

    QString _fileDirPath; //!< Last directory or file path used by file dialogs.

    /*! \brief Creates and connects the mutually exclusive language actions. */
    void setupLanguageActions();

    /*! \brief Re-applies text composed in code after a language change. */
    void retranslateOwnText();

    /*! \brief Checks the language action matching the currently effective language. */
    void updateLanguageActions();

    /*!
     *  \brief Returns the script editor for the current document tab.
     *  \return Current editor, or \c nullptr when no editor is current.
     */
    finUiScriptEditor *getCurrentEditor() const;

    /*!
     *  \brief Returns the script editor at a document tab index.
     *  \param idx  Tab index.
     *  \return Editor at \p idx, or \c nullptr when the index is invalid.
     */
    finUiScriptEditor *getEditorAt(int idx) const;

    /*!
     *  \brief Finds the tab index of a script editor.
     *  \param editor  Editor to find.
     *  \return Tab index, or \c -1 when the editor is not open.
     */
    int findEditorIndex(finUiScriptEditor *editor) const;

    /*!
     *  \brief Builds the save-confirmation message for a script editor.
     *  \param editor  Editor whose document path should be shown.
     *  \return Translated confirmation message.
     */
    QString getSaveFileQuestionString(finUiScriptEditor *editor) const;

    /*!
     *  \brief Saves a script editor's document, prompting for a path when needed.
     *  \param editor  Editor to save.
     *  \return \c true when the caller may continue; \c false when the save was cancelled.
     */
    bool saveScriptFile(finUiScriptEditor *editor);

    /*!
     *  \brief Prompts for a path and saves a script editor's document under a new name.
     *  \param editor  Editor to save.
     *  \return \c true when the caller may continue; \c false when the save was cancelled.
     */
    bool saveAsScriptFile(finUiScriptEditor *editor);

    /*!
     *  \brief Closes a document tab after handling unsaved changes.
     *  \param idx  Index of the tab to remove.
     *  \return \ref finErrorKits::EC_SUCCESS on success, or an error code if the tab cannot be closed.
     */
    finErrorCode removeEditorAt(int idx);

    /*!
     *  \brief Warns the user when exporting a script with no figure objects.
     *  \param editor  Editor whose figure should be checked.
     *  \return \c true when export may continue; \c false when the user cancels.
     */
    bool checkExportWarning(finUiScriptEditor *editor);
};

#endif // MAINWINDOW_H
