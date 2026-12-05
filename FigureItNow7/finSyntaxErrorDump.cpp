/*-
 * GNU GENERAL PUBLIC LICENSE, version 3
 * See LICENSE file for detail.
 *
 * Author: Yulong Yu
 * Copyright(c) 2015-2026 Yulong Yu. All rights reserved.
 */

/*! \file finSyntaxErrorDump.cpp
 *  \brief Implementations of the FIN-7 diagnostic output sinks.
 *
 *  Provides the constructors and destructors declared in finSyntaxErrorDump.h, the standard-output
 *  sink used by headless runs, and the GUI sink that appends diagnostics to a QPlainTextEdit.
 */

#include "finSyntaxErrorDump.h"

#include <iostream>
#include <QByteArray>


finSyntaxErrorDump::finSyntaxErrorDump()
{
    return;
}

finSyntaxErrorDump::~finSyntaxErrorDump()
{
    return;
}

finSyntaxErrorDumpCout::finSyntaxErrorDumpCout()
{
    return;
}

finSyntaxErrorDumpCout::~finSyntaxErrorDumpCout()
{
    return;
}

void finSyntaxErrorDumpCout::dumpText(const QString &text)
{
    QByteArray ba = text.toUtf8();
    std::cout << ba.data() << std::endl;
}


finSyntaxErrorDumpGUIPlainText::finSyntaxErrorDumpGUIPlainText()
{
    this->_widget = nullptr;
}

finSyntaxErrorDumpGUIPlainText::finSyntaxErrorDumpGUIPlainText(QPlainTextEdit *widget)
{
    this->_widget = widget;
}

finSyntaxErrorDumpGUIPlainText::~finSyntaxErrorDumpGUIPlainText()
{
    return;
}

QPlainTextEdit *finSyntaxErrorDumpGUIPlainText::getWidget() const
{
    return this->_widget;
}

void finSyntaxErrorDumpGUIPlainText::setWidget(QPlainTextEdit *widget)
{
    this->_widget = widget;
}

void finSyntaxErrorDumpGUIPlainText::dumpText(const QString &text)
{
    if ( this->_widget == nullptr )
        return;

    this->_widget->appendPlainText(text);
}
