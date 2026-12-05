/*-
 * GNU GENERAL PUBLIC LICENSE, version 3
 * See LICENSE file for detail.
 *
 * Author: Yulong Yu
 * Copyright(c) 2015-2026 Yulong Yu. All rights reserved.
 */

/*! \file finUiCommandLine.h
 *  \brief Declaration of the headless command-line script runner.
 *
 *  This file declares finUiCommandLine, which parses command-line arguments for input FIN scripts and an
 *  output format, then compiles and executes each script and renders the resulting figure to a file.
 */

#ifndef FINUICOMMANDLINE_H
#define FINUICOMMANDLINE_H

#include <QObject>
#include <QString>
#include <QStringList>

#include "finErrorCode.h"
#include "finFigureContainer.h"


/*! \class finUiCommandLine
 *  \brief Headless runner that converts FIN scripts into figure files.
 *
 *  Holds the list of input script files and the requested output type (PDF, SVG, or a raster image
 *  format). Arguments are parsed with parseArgument(), and work() compiles and executes each script and
 *  renders its figure to a file named after the input script plus the appropriate extension.
 */
class finUiCommandLine : public QObject
{
    Q_OBJECT

protected:
    QStringList _inFileList;  //!< Paths of the input FIN script files.
    QString _outType;         //!< Requested output format, for example "PDF", "SVG", or "PNG".

public:
    /*! \brief Constructs an empty runner with the default output type of PDF. */
    finUiCommandLine();

    /*!
     *  \brief Constructs a runner and parses the given command-line arguments.
     *  \param argc  Number of argument strings.
     *  \param argv  Argument strings; argv[0] is the program name and is skipped during parsing.
     */
    finUiCommandLine(int argc, char *argv[]);

    /*!
     *  \brief Constructs a runner and parses the given argument list.
     *  \param arglist  Argument list; the first element is the program name and is skipped during parsing.
     */
    finUiCommandLine(const QStringList &arglist);

    /*!
     *  \brief Clears the input file list and restores the default output type of PDF.
     *  \return EC_SUCCESS after the state has been reset.
     */
    finErrorCode reset();

    /*!
     *  \brief Parses a C-style command-line argument array.
     *  \param argc  Number of argument strings.
     *  \param argv  Argument strings; argv[0] is the program name and is skipped.
     *  \return EC_SUCCESS after the arguments have been processed.
     */
    finErrorCode parseArgument(int argc, char *argv[]);

    /*!
     *  \brief Parses a command-line argument list.
     *
     *  Recognizes -i/--input for an explicit input file, -t/--output-type for the output format, and
     *  -c/--console as a flag to ignore. Unrecognized arguments are treated as input file paths.
     *
     *  \param arglist  Argument list; the first element is the program name and is skipped.
     *  \return EC_SUCCESS after the arguments have been processed.
     */
    finErrorCode parseArgument(const QStringList &arglist);

    /*!
     *  \brief Compiles, executes, and exports every input script.
     *
     *  Dispatches to figureToPDF(), figureToSVG(), or figureToImage() according to _outType. Returns a
     *  warning when there are no input files or no file succeeds, and EC_NON_IMPLEMENT for an unsupported
     *  output type.
     *
     *  \return EC_SUCCESS when at least one figure was exported, otherwise a warning or error code.
     */
    finErrorCode work();

private:
    /*!
     *  \brief Converts a C-style argument array into a QStringList.
     *  \param argc  Number of argument strings.
     *  \param argv  Argument strings to convert.
     *  \return A list containing one QString per argument, in the original order.
     */
    QStringList parseStringList(int argc, char *argv[]);

    /*!
     *  \brief Maps a command-line option string to its internal command name.
     *
     *  Recognizes -i/--input as "input", -t/--output-type as "outtype", and -c/--console as "ignore".
     *
     *  \param argstr  Argument string to classify.
     *  \return "input", "outtype", "ignore", or an empty string when \a argstr is not a known option.
     */
    QString parseArgumentCommand(const QString &argstr);

    /*!
     *  \brief Reads, compiles, and executes one FIN script into a figure container.
     *
     *  Opens \a filename, compiles the script with a fresh finExecMachine initialized from the root
     *  environment, logs all compile and execution diagnostics, and stores the produced figure objects in
     *  \a outfig.
     *
     *  \param filename  Path of the FIN script to run.
     *  \param outfig    Container that receives the generated figure objects.
     *  \return EC_SUCCESS on success, or an error code describing the open, compile, or execute failure.
     */
    finErrorCode compileAndRunScript(const QString &filename, finFigureContainer *outfig);

    /*! \brief Exports every input script to a PDF file; returns the number of successful exports. */
    int figureToPDF();
    /*! \brief Exports every input script to an SVG file; returns the number of successful exports. */
    int figureToSVG();
    /*! \brief Exports every input script to a raster image file; returns the number of successful exports. */
    int figureToImage();
};

#endif // FINUICOMMANDLINE_H
