/*-
 * GNU GENERAL PUBLIC LICENSE, version 3
 * See LICENSE file for detail.
 *
 * Author: Yulong Yu
 * Copyright(c) 2015-2026 Yulong Yu. All rights reserved.
 */

/*! \file finExecFlowControl.cpp
 *  \brief Implementations of the execution-time flow-control state object.
 *
 *  Provides the small runtime helper that stores propagated control-transfer state, validates it for
 *  different execution contexts, and manages the optional return variable attached to that state.
 */

#include "finExecFlowControl.h"

#include "finExecMachine.h"

static QString finUnhandlableFlowDescription(finExecFlowControl::Type type, const QString &label)
{
    QString errstr = QString("Encounter unhandlable flow control.");
    if ( type == finExecFlowControl::TP_GOTO )
        errstr += QString(" Cannot resolve the target label '%1' in the reachable scope.").arg(label);
    else if ( type == finExecFlowControl::TP_BREAK )
        errstr += QString(" 'break' must be used inside a loop.");
    else if ( type == finExecFlowControl::TP_CONTINUE )
        errstr += QString(" 'continue' must be used inside a loop.");
    return errstr;
}

finExecFlowControl::finExecFlowControl()
{
    this->_type = finExecFlowControl::TP_NEXT;
    this->_label = QString();
    this->_flowLexNode = nullptr;
    this->_retVar = nullptr;
}

void finExecFlowControl::resetFlowControl()
{
    this->_type = finExecFlowControl::TP_NEXT;
    this->_label = QString();
    this->_flowLexNode = nullptr;
    this->releaseReturnVariable();
}

void finExecFlowControl::copyFlowControl(finExecFlowControl *srcfc)
{
    if ( this->_retVar != nullptr )
        finThrow(finErrorKits::EC_STATE_ERROR, "Cannot copy flow control with existing return variable");

    this->_type = srcfc->getType();
    this->_label = srcfc->getGotoLabel();
    this->_flowLexNode = srcfc->getFlowLexNode();
    this->_retVar = srcfc->getReturnVariable();
}

finExecFlowControlType finExecFlowControl::getType() const
{
    return this->_type;
}

bool finExecFlowControl::isFlowNext() const
{
    return (this->_type == finExecFlowControl::TP_NEXT);
}

bool finExecFlowControl::isFlowGoto() const
{
    return (this->_type == finExecFlowControl::TP_GOTO);
}

QString finExecFlowControl::getGotoLabel() const
{
    if ( this->_type == finExecFlowControl::TP_GOTO )
        return this->_label;
    else
        return QString();
}

finLexNode *finExecFlowControl::getFlowLexNode() const
{
    return this->_flowLexNode;
}

finExecVariable *finExecFlowControl::getReturnVariable()
{
    return this->_retVar;
}

finExecVariable *finExecFlowControl::pickReturnVariable()
{
    finExecVariable *retvar = this->_retVar;
    this->_retVar = nullptr;
    return retvar;
}

bool finExecFlowControl::isFlowExit() const
{
    return this->_type == finExecFlowControl::TP_EXIT;
}

bool finExecFlowControl::isFlowExpressOk() const
{
    return (this->_type == finExecFlowControl::TP_NEXT ||
            this->_type == finExecFlowControl::TP_EXIT);
}
bool finExecFlowControl::isFlowProgramOk() const
{
    return (this->_type == finExecFlowControl::TP_NEXT ||
            this->_type == finExecFlowControl::TP_RETURN ||
            this->_type == finExecFlowControl::TP_EXIT);
}

finErrorCode
finExecFlowControl::checkFlowForExpress(bool *goon, finLexNode *lexnode, finExecMachine *machine)
{
    if ( this->_type == finExecFlowControl::TP_NEXT ) {
        if ( goon != nullptr )
            *goon = true;
        this->directPass();
        return finErrorKits::EC_SUCCESS;
    } else if ( this->_type == finExecFlowControl::TP_EXIT ) {
        if ( goon != nullptr )
            *goon = false;
        this->directPass();
        return finErrorKits::EC_NORMAL_WARN;
    } else {
        if ( goon != nullptr )
            *goon = false;
        finLexNode *errlex = (lexnode != nullptr ? lexnode : this->_flowLexNode);
        if ( errlex != nullptr && machine != nullptr )
            machine->appendExecutionError(errlex, finUnhandlableFlowDescription(this->_type, this->_label));

        this->releaseReturnVariable();
        return finErrorKits::EC_READ_ERROR;
    }
}

finErrorCode
finExecFlowControl::checkFlowForStatement(bool *goon, finLexNode *lexnode, finExecMachine *machine)
{
    if ( this->_type == finExecFlowControl::TP_NEXT ) {
        if ( goon != nullptr )
            *goon = true;
        this->directPass();
        return finErrorKits::EC_SUCCESS;
    } else if ( this->_type == finExecFlowControl::TP_EXIT ||
                this->_type == finExecFlowControl::TP_RETURN ||
                this->_type == finExecFlowControl::TP_GOTO ||
                this->_type == finExecFlowControl::TP_BREAK ||
                this->_type == finExecFlowControl::TP_CONTINUE ) {
        if ( goon != nullptr )
            *goon = false;
        this->directPass();
        return finErrorKits::EC_NORMAL_WARN;
    } else {
        if ( goon != nullptr )
            *goon = false;
        finLexNode *errlex = (lexnode != nullptr ? lexnode : this->_flowLexNode);
        if ( errlex != nullptr && machine != nullptr )
            machine->appendExecutionError(errlex, finUnhandlableFlowDescription(this->_type, this->_label));

        this->releaseReturnVariable();
        return finErrorKits::EC_READ_ERROR;
    }
}

finErrorCode
finExecFlowControl::checkFlowForProgram(bool *goon, finLexNode *lexnode, finExecMachine *machine)
{
    if ( this->_type == finExecFlowControl::TP_NEXT ) {
        if ( goon != nullptr )
            *goon = true;
        this->directPass();
        return finErrorKits::EC_SUCCESS;
    } else if ( this->_type == finExecFlowControl::TP_RETURN ) {
        if ( goon != nullptr )
            *goon = false;
        this->setFlowNext();
        return finErrorKits::EC_SUCCESS;
    } else if ( this->_type == finExecFlowControl::TP_EXIT ) {
        if ( goon != nullptr )
            *goon = false;
        this->directPass();
        return finErrorKits::EC_NORMAL_WARN;
    } else {
        if ( goon != nullptr )
            *goon = false;
        finLexNode *errlex = (lexnode != nullptr ? lexnode : this->_flowLexNode);
        if ( errlex != nullptr && machine != nullptr )
            machine->appendExecutionError(errlex, finUnhandlableFlowDescription(this->_type, this->_label));

        this->releaseReturnVariable();
        return finErrorKits::EC_READ_ERROR;
    }
}

void finExecFlowControl::setType(finExecFlowControlType type)
{
    this->_type = type;
}

void finExecFlowControl::setLabel(const QString &label)
{
    this->_label = label;
}

void finExecFlowControl::setFlowLexNode(finLexNode *lexnode)
{
    this->_flowLexNode = lexnode;
}

void finExecFlowControl::setFlowNext()
{
    this->_type = finExecFlowControl::TP_NEXT;
    this->_label = QString();
    this->_flowLexNode = nullptr;
}

void finExecFlowControl::setGotoAndLabel(const QString &label)
{
    this->_type = finExecFlowControl::TP_GOTO;
    this->_label = label;
}

void finExecFlowControl::setReturnVariable(finExecVariable *retvar)
{
    if ( this->_retVar != nullptr )
        finThrow(finErrorKits::EC_STATE_ERROR, "Return variable already set");

    this->_retVar = retvar;
}

finErrorCode finExecFlowControl::retVarSwitchEnv(finExecEnvironment *subenv)
{
    this->_retVar = finExecVariable::buildFuncReturnVariable(this->_retVar, subenv);
    return finErrorKits::EC_SUCCESS;
}

finErrorCode finExecFlowControl::buildLinkedLeftVar()
{
    this->_retVar = finExecVariable::buildLinkLeftVariable(this->_retVar);
    return finErrorKits::EC_SUCCESS;
}

void finExecFlowControl::releaseReturnVariable()
{
    finExecVariable::releaseNonLeftVariable(this->_retVar);
    this->_retVar = nullptr;
}


finErrorCode finExecFlowControl::directPass()
{
    return finErrorKits::EC_SUCCESS;
}
