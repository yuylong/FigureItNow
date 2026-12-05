/*-
 * GNU GENERAL PUBLIC LICENSE, version 3
 * See LICENSE file for detail.
 *
 * Author: Yulong Yu
 * Copyright(c) 2015-2026 Yulong Yu. All rights reserved.
 */

/*! \file finSyntaxErrorDump.h
 *  \brief Declaration of the output sinks used to render FIN-7 diagnostics.
 *
 *  This header defines the finSyntaxErrorDump interface and two concrete sinks: one writes text to
 *  standard output for headless runs, and one appends it to a QPlainTextEdit for the GUI. The
 *  diagnostic list holds a borrowed pointer to a sink and calls dumpText() for each entry that
 *  passes its severity filter.
 */

#ifndef FINSYNTAXERRORDUMP_H
#define FINSYNTAXERRORDUMP_H

#include <QString>
#include <QPlainTextEdit>

#include "finErrorCode.h"


/*! \class finSyntaxErrorDump
 *  \brief Abstract sink that receives rendered diagnostic text.
 *
 *  A dump sink turns already-formatted diagnostic lines into output. finSyntaxErrorList owns a
 *  borrowed pointer to a sink and invokes dumpText() when it renders an entry; the sink does not
 *  inspect or filter the diagnostics itself.
 *
 *  \see finSyntaxErrorList
 *  \see finSyntaxErrorDumpCout
 *  \see finSyntaxErrorDumpGUIPlainText
 */
class finSyntaxErrorDump
{
public:
    /*! \brief Constructs the abstract dump sink. */
    finSyntaxErrorDump();

    /*! \brief Destroys the abstract dump sink. */
    virtual ~finSyntaxErrorDump();

    /*! \brief Writes one rendered diagnostic line to the sink.
     *
     *  \param text  UTF-8-safe diagnostic text to output.
     */
    virtual void dumpText(const QString &text) = 0;
};


/*! \class finSyntaxErrorDumpCout
 *  \brief Dump sink that writes diagnostics to standard output.
 *
 *  This sink is used by the command-line front end. Each call to dumpText() writes the supplied
 *  text as a UTF-8 line followed by a newline.
 */
class finSyntaxErrorDumpCout : public finSyntaxErrorDump
{
    /*! \brief Constructs a standard-output dump sink. */
    finSyntaxErrorDumpCout();

    /*! \brief Destroys the standard-output dump sink. */
    virtual ~finSyntaxErrorDumpCout();

    /*! \brief Writes \a text to standard output as one UTF-8 line.
     *
     *  \param text  Diagnostic text to output.
     */
    virtual void dumpText(const QString &text);
};

/*! \class finSyntaxErrorDumpGUIPlainText
 *  \brief Dump sink that appends diagnostics to a QPlainTextEdit widget.
 *
 *  The widget is borrowed, not owned: this sink never deletes it and silently ignores dumpText()
 *  calls while no widget is set.
 */
class finSyntaxErrorDumpGUIPlainText : public finSyntaxErrorDump
{
private:
    QPlainTextEdit *_widget; //!< Borrowed text widget receiving appended diagnostics; may be null.

public:
    /*! \brief Constructs a GUI dump sink with no widget attached. */
    finSyntaxErrorDumpGUIPlainText();

    /*! \brief Constructs a GUI dump sink for \a widget.
     *
     *  \param widget  Borrowed text widget to append diagnostics to.
     */
    finSyntaxErrorDumpGUIPlainText(QPlainTextEdit *widget);

    /*! \brief Destroys the GUI dump sink without deleting the borrowed widget. */
    virtual ~finSyntaxErrorDumpGUIPlainText();

    /*! \brief Returns the borrowed text widget, or \c nullptr if none is attached. */
    QPlainTextEdit *getWidget() const;

    /*! \brief Attaches \a widget as the borrowed output widget.
     *
     *  \param widget  Text widget to append diagnostics to; may be \c nullptr.
     */
    void setWidget(QPlainTextEdit *widget);

    /*! \brief Appends \a text to the attached widget as a new plain-text line.
     *
     *  Does nothing when no widget is attached.
     *
     *  \param text  Diagnostic text to append.
     */
    virtual void dumpText(const QString &text);
};

#endif // FINSYNTAXERRORDUMP_H
