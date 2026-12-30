/*-
 * GNU GENERAL PUBLIC LICENSE, version 3
 * See LICENSE file for detail.
 *
 * Author: Yulong Yu
 * Copyright(c) 2015-2026 Yulong Yu. All rights reserved.
 */

/*! \file finUiScriptEditor.h
 *  \brief Declaration of the script editor tab widget.
 *
 *  This file declares finUiScriptEditor, the QWidget that hosts a FIN script editor, its compiler
 *  output, and the figure produced by compiling and executing the script.
 */

#ifndef FINUISCRIPTEDITOR_H
#define FINUISCRIPTEDITOR_H

#include <QWidget>
#include <QTabWidget>
#include <QGraphicsScene>
#include <QImage>
#include <QSvgGenerator>
#include <QPrinter>

#include "finErrorCode.h"
#include "finExecMachine.h"
#include "finFigureContainer.h"
#include "finFigureConfig.h"
#include "finGraphPanelScene.h"
#include "finGraphConfig.h"
#include "finSyntaxErrorDump.h"
#include "finUiEdtrConfig.h"
#include "finUiSyntaxHighlighter.h"


namespace Ui {
class finUiScriptEditor;
}

/*! \class finUiScriptEditor
 *  \brief Widget that edits a FIN script and displays the resulting figure.
 *
 *  Each editor owns a syntax highlighter, an execution machine, a figure container, and a graphics
 *  scene. It supports opening and saving script files, compiling and executing scripts, rendering
 *  figures, exporting images, and forwarding editor state changes to the main window.
 */
class finUiScriptEditor : public QWidget
{
    Q_OBJECT

protected:
    finUiSyntaxHighlighter *_syntaxHighlighter; //!< Syntax highlighter attached to the script document.
    finExecMachine _machine;                    //!< Execution machine used to compile and run the script.
    finFigureContainer _figContainer;           //!< Figure objects produced by script execution.
    finGraphPanelScene _scenePainter;           //!< Painter that renders figures into the graphics scene.
    QGraphicsScene _figScene;                   //!< Scene displayed by the figure view.
    finSyntaxErrorDumpGUIPlainText _compilerOutput; //!< Dumps compiler and execution messages to a text widget.

    QString _filepath; //!< Full path of the opened script file, empty for an unnamed document.
    QString _filename; //!< Base name of the opened script file.

public:
    /*!
     *  \brief Constructs a script editor widget.
     *
     *  Initializes the execution machine, figure container, scene painter, generated UI, and syntax
     *  highlighter.
     *
     *  \param parent  Parent widget, or \c nullptr when the editor has no parent.
     */
    explicit finUiScriptEditor(QWidget *parent = nullptr);

    /*! \brief Destroys the script editor and its syntax highlighter. */
    ~finUiScriptEditor();

    /*!
     *  \brief Returns the widget currently used for compiler output.
     *  \return Text edit receiving compiler and execution messages, or \c nullptr if none is set.
     */
    QPlainTextEdit *getCompilerOutput() const;

    /*!
     *  \brief Sets the widget used for compiler output.
     *  \param pte  Text edit that should receive compiler and execution messages.
     */
    void setCompilerOutput(QPlainTextEdit *pte);

    /*!
     *  \brief Returns the full path of the opened script file.
     *  \return Script file path, or an empty string for an unnamed document.
     */
    const QString &getFilePath() const;

    /*!
     *  \brief Returns the base name of the opened script file.
     *  \return Script file name, or the translated unnamed-document label.
     */
    const QString &getFilename() const;

    /*!
     *  \brief Returns the translated display name for this document.
     *  \return \c Unnamed for an unnamed document; otherwise the script file name.
     */
    QString getDisplayName() const;

    /*!
     *  \brief Returns the path shown for this document.
     *  \return Full file path when opened; otherwise the translated display name.
     */
    QString getFileDisplayPath() const;

    /*!
     *  \brief Reports whether a script file is opened.
     *  \return \c true when the editor has a non-empty file path.
     */
    bool isFileOpened() const;

    /*!
     *  \brief Reports whether the script document has unsaved changes.
     *  \return \c true when the script document is modified.
     */
    bool isScriptModified() const;

    /*!
     *  \brief Returns the title to show on this editor's tab.
     *  \return Display name with a trailing asterisk when the script is modified.
     */
    QString getTabTitle() const;

    /*!
     *  \brief Returns the title to show in the window.
     *  \return File path or display name with a trailing asterisk when the script is modified.
     */
    QString getWindowTitle() const;

    /*!
     *  \brief Opens a script file and replaces the current editor content.
     *  \param filepath  Path of the script file to read.
     *  \return \ref finErrorKits::EC_SUCCESS on success, or an error code if the file cannot be opened.
     */
    finErrorCode openFile(const QString &filepath);

    /*!
     *  \brief Saves the current script to a new file path and makes it the current file.
     *  \param filepath  Destination script file path.
     *  \return \ref finErrorKits::EC_SUCCESS on success, or an error code if the file cannot be written.
     */
    finErrorCode saveAsFile(const QString &filepath);

    /*!
     *  \brief Saves the current script to its opened file path.
     *  \return \ref finErrorKits::EC_SUCCESS on success, or an error code if no file is opened or writing fails.
     */
    finErrorCode saveFile();

    /*!
     *  \brief Prints the script text to a printer.
     *  \param printer  Printer or print device to receive the script text.
     *  \return \ref finErrorKits::EC_SUCCESS after printing.
     */
    finErrorCode printFile(QPrinter *printer);

    /*!
     *  \brief Reports whether script undo is available.
     *  \return \c true when the script document has an undo step.
     */
    bool scriptUndoAvailable() const;

    /*!
     *  \brief Reports whether script redo is available.
     *  \return \c true when the script document has a redo step.
     */
    bool scriptRedoAvailable() const;

    /*! \brief Undoes the latest script edit when undo is available. */
    void scriptUndo();

    /*! \brief Redoes the latest undone script edit when redo is available. */
    void scriptRedo();

    /*! \brief Copies the current script selection to the clipboard. */
    void copyScript();

    /*! \brief Cuts the current script selection to the clipboard. */
    void cutScript();

    /*! \brief Pastes clipboard text into the script editor when paste is available. */
    void pasteScript();

    /*! \brief Copies the current figure to the clipboard as raster and SVG data. */
    void copyFigure();

    /*!
     *  \brief Inserts text at the current cursor position in the script editor.
     *  \param text  Plain text to insert.
     */
    void insertTextAtCurrentPos(const QString &text);

    /*!
     *  \brief Applies a figure configuration to this editor's figure container.
     *  \param figconfig  Configuration to copy from. Must not be \c nullptr.
     */
    void applyFigureConfig(finFigureConfig *figconfig);

    /*!
     *  \brief Applies a graph configuration to this editor's figure container.
     *  \param graphconfig  Configuration to copy from. Must not be \c nullptr.
     */
    void applyGraphConfig(finGraphConfig *graphconfig);

    /*!
     *  \brief Applies an appearance configuration to the script editor.
     *
     *  Updates the script text editor colors and forwards the font and syntax highlighting settings
     *  to the syntax highlighter.
     *
     *  \param config  Editor appearance configuration to apply.
     */
    void applyEditorConfig(const finUiEdtrConfig &config);

    /*!
     *  \brief Reports whether the current figure contains any figure objects.
     *  \return \c true when at least one figure object is present.
     */
    bool containsFigureObjects() const;

    /*!
     *  \brief Compiles and executes the script, then renders the figure on the panel.
     *  \return \ref finErrorKits::EC_SUCCESS on success, or the first compile, execute, or draw error.
     */
    finErrorCode drawOnPanel();

    /*!
     *  \brief Exports the current figure to a PDF file.
     *  \param filepath  Destination PDF file path.
     *  \return \ref finErrorKits::EC_SUCCESS on success, or a drawing error code.
     */
    finErrorCode exportToPDF(const QString &filepath);

    /*!
     *  \brief Exports the current figure to an image file.
     *  \param filepath  Destination image file path.
     *  \return \ref finErrorKits::EC_SUCCESS on success, or an image creation or file error code.
     */
    finErrorCode exportToImage(const QString &filepath);

    /*!
     *  \brief Exports the current figure to an SVG file.
     *  \param filepath  Destination SVG file path.
     *  \return \ref finErrorKits::EC_SUCCESS on success, or a drawing error code.
     */
    finErrorCode exportToSVG(const QString &filepath);

    /*!
     *  \brief Prints the current figure to a printer.
     *  \param printer  Printer or print device to receive the figure.
     *  \return \ref finErrorKits::EC_SUCCESS on success, or a drawing error code.
     */
    finErrorCode printFigure(QPrinter *printer);

private:
    Ui::finUiScriptEditor *ui; //!< Generated UI widgets from the .ui form.

    /*!
     *  \brief Sets the current script file path and base name.
     *  \param filepath  New script file path.
     *  \return \ref finErrorKits::EC_SUCCESS.
     */
    finErrorCode setFilename(const QString &filepath);

    /*!
     *  \brief Renders the current figure into a raster image.
     *  \param outimg  Image object to receive the rendered figure. Must not be \c nullptr.
     *  \return \ref finErrorKits::EC_SUCCESS on success, or a drawing error code.
     */
    finErrorCode getFigureImage(QImage *outimg);

    /*!
     *  \brief Renders the current figure into an SVG generator.
     *  \param svggen  SVG generator to receive the rendered figure. Must not be \c nullptr.
     *  \return \ref finErrorKits::EC_SUCCESS on success, or a drawing error code.
     */
    finErrorCode getFigureSVGImage(QSvgGenerator *svggen);

private slots:
    /*! \brief Forwards script modification changes to listeners. */
    void on_pteScriptCode_modificationChanged(bool modified);

    /*! \brief Forwards script copy availability changes to listeners. */
    void on_pteScriptCode_copyAvailable(bool yes);

signals:
    /*! \brief Emitted when the script document's modified state changes. */
    void scriptModificationChanged(bool modified);

    /*! \brief Emitted when copy availability in the script editor changes. */
    void scriptCopyAvailable(bool yes);
};

#endif // FINUISCRIPTEDITOR_H
