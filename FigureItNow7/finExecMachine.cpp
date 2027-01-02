/*-
 * GNU GENERAL PUBLIC LICENSE, version 3
 * See LICENSE file for detail.
 *
 * Author: Yulong Yu, Dec 30th, 2016
 * Copyright(c) 2016-2026 Yulong Yu. All rights reserved.
 */

/*! \file finExecMachine.cpp
 *  \brief Implementations of the FIN-7 tree-walking execution machine.
 *
 *  Provides the end-to-end runtime pipeline after parsing: environment initialization, compilation
 *  handoff, recursive syntax-node dispatch, expression and statement execution, and execution-
 *  diagnostic collection.
 */

#include "finExecMachine.h"

#include <QDir>
#include <QFileInfo>

#include "finExecVariable.h"
#include "finExecFunction.h"
#include "finExecEnvironment.h"
#include "finExecOperartorCalc.h"

finExecMachine::finExecMachine()
{
    this->_name = QString();
    this->_baseEnv = nullptr;
    this->_baseFigContainer = nullptr;
    this->_synTree = nullptr;
    this->_scriptFilePath = QString();
}

finExecMachine::finExecMachine(const QString &name)
{
    this->_name = name;
    this->_baseEnv = nullptr;
    this->_baseFigContainer = nullptr;
    this->_synTree = nullptr;
    this->_scriptFilePath = QString();
}

finExecMachine::~finExecMachine()
{
    if ( this->_baseEnv != nullptr )
        delete this->_baseEnv;

    this->disposeExecutionError();
}

QString finExecMachine::getName() const
{
    return this->_name;
}

finExecEnvironment *finExecMachine::getBaseEnvironment()
{
    return this->_baseEnv;
}

finFigureContainer *finExecMachine::getFigureContainer()
{
    return this->_baseFigContainer;
}

QString finExecMachine::getScriptCode() const
{
    return this->_compiler.getScriptCode();
}

QString finExecMachine::getCompiledScriptCode() const
{
    if ( this->_synTree == nullptr )
        return QString();

    return this->_synTree->getScriptCode();
}

finSyntaxTree *finExecMachine::getSyntaxTree()
{
    return this->_synTree;
}

finSyntaxErrorDump *finExecMachine::getExecuteErrorDumper() const
{
    return this->_errList.getDumper();
}

finSyntaxErrorList *finExecMachine::getErrorList()
{
    return &this->_errList;
}

int finExecMachine::getErrorCount() const
{
    return this->_errList.getEntryCount();
}

finSyntaxError finExecMachine::getErrorAt(int idx) const
{
    return this->_errList.getEntryAt(idx);
}

bool finExecMachine::hasErrorLevel(finSyntaxError::Level level) const
{
    return this->_errList.getEntryCountFromLevel(level) > 0;
}

void finExecMachine::setName(const QString &name)
{
    this->_name = name;
}

finErrorCode finExecMachine::initEnvironment(finExecEnvironment *prevenv)
{
    finErrorCode errcode;

    if ( prevenv == nullptr )
        return this->initEnvironmentFromRoot();

    if ( this->_baseEnv != nullptr )
        return finErrorKits::EC_DUPLICATE_OP;

    errcode = prevenv->buildChildEnvironment(&this->_baseEnv);
    if ( finErrorKits::isErrorResult(errcode) ) {
        this->_baseEnv = nullptr;
        return errcode;
    }

    this->_baseEnv->setFigureContainer(this->_baseFigContainer);
    return finErrorKits::EC_SUCCESS;
}

finErrorCode finExecMachine::initEnvironmentFromRoot()
{
    finErrorCode errcode;

    if ( finExecEnvironment::getRootEnvironment() == nullptr )
        return finErrorKits::EC_STATE_ERROR;

    if ( this->_baseEnv != nullptr )
        return finErrorKits::EC_DUPLICATE_OP;

    errcode = finExecEnvironment::buildRootChildEnvironment(&this->_baseEnv);
    if ( finErrorKits::isErrorResult(errcode) ) {
        this->_baseEnv = nullptr;
        return errcode;
    }

    this->_baseEnv->setFigureContainer(this->_baseFigContainer);
    return finErrorKits::EC_SUCCESS;
}

finErrorCode finExecMachine::setFigureContainer(finFigureContainer *figcontainer)
{
    this->_baseFigContainer = figcontainer;
    if ( this->_baseEnv != nullptr )
        this->_baseEnv->setFigureContainer(figcontainer);
    return finErrorKits::EC_SUCCESS;
}

void finExecMachine::setScriptCode(const QString &script)
{
    this->_compiler.setScriptCode(script);
}

void finExecMachine::setScriptFilePath(const QString &filepath)
{
    if ( filepath.isEmpty() ) {
        this->_scriptFilePath = QString();
        return;
    }
    this->_scriptFilePath = QFileInfo(filepath).absoluteFilePath();
}

QString finExecMachine::getScriptFilePath() const
{
    return this->_scriptFilePath;
}

QString finExecMachine::getScriptDirPath() const
{
    if ( this->_scriptFilePath.isEmpty() )
        return QString();
    return QFileInfo(this->_scriptFilePath).absolutePath();
}

QString finExecMachine::resolveScriptRelativePath(const QString &filename) const
{
    if ( filename.isEmpty() || QDir::isAbsolutePath(filename) )
        return filename;

    QString scriptdir = this->getScriptDirPath();
    if ( scriptdir.isEmpty() )
        return filename;
    return QDir(scriptdir).filePath(filename);
}

finErrorCode finExecMachine::setExecuteErrorDumper(finSyntaxErrorDump *dumper)
{
    this->_errList.setDumper(dumper);
    this->_errList.setIsRealtimeDump(dumper != nullptr);
    return finErrorKits::EC_SUCCESS;
}

bool finExecMachine::isCompiled() const
{
    return (this->_synTree != nullptr);
}

finErrorCode finExecMachine::compile()
{
    if ( this->_synTree != nullptr )
        delete this->_synTree;

    this->disposeExecutionError();

    // Inject the machine's list as the single shared diagnostic pipe: the compiler and the parser
    // write compile-stage errors straight into it, so compile and execute errors share one
    // consumer-facing list without any intermediate copies.
    this->_compiler.setErrorList(&this->_errList);
    this->_synTree = this->_compiler.compile();

    if ( this->_synTree == nullptr )
        return finErrorKits::EC_OUT_OF_MEMORY;

    if ( this->_errList.getEntryCount() > 0 )
        return finErrorKits::EC_NORMAL_WARN;

    return finErrorKits::EC_SUCCESS;
}

finErrorCode finExecMachine::execute()
{
    if ( this->_baseEnv == nullptr || this->_baseFigContainer == nullptr )
        return finErrorKits::EC_STATE_ERROR;
    if ( this->_synTree == nullptr )
        return finErrorKits::EC_STATE_ERROR;

    // Do not clear the error list here: compile() already reset it, and clearing again would
    // discard the compile-stage diagnostics recorded by compile(). Execution errors append to
    // the same list so consumers see one combined, ordered report per run.
    finExecFlowControl flowctl;
    finErrorCode errcode;
    // Last-resort guard: everything below should report failures through error codes, but an internal
    // finException that escapes any of them must still end this run as an execution error.
    try {
        errcode = this->instantExecute(this->_synTree->getRootNode(), this->_baseEnv, &flowctl);
    } catch ( const finException &e ) {
        QString errdesc = e.getErrorDescription();
        if ( errdesc.isEmpty() ) {
            const QString *codesc = finErrorKits::errcodeToString(e.getErrorCode());
            if ( codesc != nullptr )
                errdesc = *codesc;
        }
        this->appendExecutionOutput(finSyntaxError::LV_ERROR, nullptr,
                                    QObject::tr("Function cannot be executed: %1").arg(errdesc));
        flowctl.releaseReturnVariable();
        return e.getErrorCode();
    }
    if ( finErrorKits::isErrorResult(errcode) )
        return errcode;

    flowctl.releaseReturnVariable();
    return finErrorKits::EC_SUCCESS;
}

void finExecMachine::disposeExecutionError()
{
    this->_errList.clearAllErrorList();
}

finErrorCode
finExecMachine::instantExecute(finSyntaxNode *synnode, finExecEnvironment *env, finExecFlowControl *flowctl)
{
    if ( synnode == nullptr || env == nullptr || flowctl == nullptr )
        return finErrorKits::EC_NULL_POINTER;

    finSyntaxNodeType syntype = synnode->getType();
    switch ( syntype ) {
      case finSyntaxNode::TP_SINGLE:
        return this->instExecSingle(synnode, env, flowctl);
        //break;

      case finSyntaxNode::TP_DECLARE:
        return this->instExecDeclare(synnode, env, flowctl);
        //break;

      case finSyntaxNode::TP_STATEMENT:
        return this->instExecStatement(synnode, env, flowctl);
        //break;

      case finSyntaxNode::TP_EXPRESS:
        return this->instExecExpress(synnode, env, flowctl);
        //break;

      case finSyntaxNode::TP_FUNCTION:
        return this->instExecFunction(synnode, env, flowctl);
        //break;

      case finSyntaxNode::TP_BRANCH:
        return this->instExecBranch(synnode, env, flowctl);
        //break;

      case finSyntaxNode::TP_LOOP:
        return this->instExecLoop(synnode, env, flowctl);
        //break;

      case finSyntaxNode::TP_LABEL:
        return this->instExecLabel(synnode, env, flowctl);
        //break;

      case finSyntaxNode::TP_JUMP:
        return this->instExecJump(synnode, env, flowctl);
        //break;

      case finSyntaxNode::TP_PROGRAM:
        return this->instExecProgram(synnode, env, flowctl);
        //break;

      default:
        this->appendExecutionError(synnode->getCommandLexNode(), QObject::tr("Unimplemented syntax type."));
        return finErrorKits::EC_NON_IMPLEMENT;
    }

    //this->appendExecutionError(synnode->getCommandLexNode(), QObject::tr("Reach unreachable path."));
    //return finErrorKits::EC_UNKNOWN_ERROR;
}

void
finExecMachine::appendExecutionOutput(finSyntaxError::Level level, finLexNode *lexnode, const QString &errinfo)
{
    this->_errList.appendEntry(level, finSyntaxError::ST_EXECUTE, lexnode, errinfo);
}

void
finExecMachine::appendExecutionError(finLexNode *lexnode, const QString &errinfo)
{
    this->appendExecutionOutput(finSyntaxError::LV_ERROR, lexnode, errinfo);
}

void
finExecMachine::appendExecutionWarning(finLexNode *lexnode, const QString &errinfo)
{
    this->appendExecutionOutput(finSyntaxError::LV_WARNING, lexnode, errinfo);
}

finErrorCode
finExecMachine::instExecSingle(finSyntaxNode *synnode, finExecEnvironment *env, finExecFlowControl *flowctl)
{
    if ( synnode == nullptr || env == nullptr || flowctl == nullptr )
        return finErrorKits::EC_NULL_POINTER;

    finLexNode *lexnode = synnode->getCommandLexNode();
    this->appendExecutionError(lexnode, QObject::tr("Unrecognized symbol."));

    return finErrorKits::EC_READ_ERROR;
}

finErrorCode
finExecMachine::instExecDeclareDirect(finSyntaxNode *synnode, finExecEnvironment *env, finExecFlowControl *flowctl)
{
    finLexNode *lexnode = synnode->getCommandLexNode();

    if ( lexnode->getType() != finLexNode::TP_VARIABLE ) {
        this->appendExecutionError(lexnode, QObject::tr("Variable name is not recognized."));
        return finErrorKits::EC_READ_ERROR;
    }

    finExecVariable *newvar = new finExecVariable();
    if ( newvar == nullptr )
        return finErrorKits::EC_OUT_OF_MEMORY;

    newvar->setName(lexnode->getString());
    newvar->setType(finExecVariable::TP_NULL);
    newvar->setLeftValue();
    newvar->clearWriteProtected();

    finErrorCode errcode;
    errcode = env->addVariable(newvar);
    if ( finErrorKits::isErrorResult(errcode) ) {
        if ( errcode == finErrorKits::EC_CONTENTION )
            this->appendExecutionError(lexnode, QObject::tr("Variable has already existed."));
        else
            this->appendExecutionError(lexnode, QObject::tr("Environment reject the variable."));
        delete newvar;
        return errcode;
    }

    flowctl->setFlowNext();
    flowctl->setReturnVariable(newvar);
    return finErrorKits::EC_SUCCESS;
}

finErrorCode
finExecMachine::instExecDeclareAssigned(finSyntaxNode *synnode, finExecEnvironment *env, finExecFlowControl *flowctl)
{
    finErrorCode errcode;
    finLexNode *lexnode = synnode->getCommandLexNode();

    if ( synnode->getSubListCount() < 2 ) {
        this->appendExecutionError(lexnode, QString("Definition incompleted."));
        return finErrorKits::EC_READ_ERROR;
    }

    finSyntaxNode *varname_synnode = synnode->getSubSyntaxNode(0);
    finLexNode *varname_lexnode = varname_synnode->getCommandLexNode();

    if ( varname_synnode->getType() != finSyntaxNode::TP_EXPRESS ||
         varname_lexnode->getType() != finLexNode::TP_VARIABLE ) {
        this->appendExecutionError(varname_lexnode, QString("Variable name is not recognized."));
        return finErrorKits::EC_READ_ERROR;
    }

    if ( env->getVariableHere(varname_lexnode->getString()) != nullptr ) {
        this->appendExecutionError(lexnode, QString("Variable has already existed."));
        return finErrorKits::EC_CONTENTION;
    }

    errcode = this->instantExecute(synnode->getSubSyntaxNode(1), env, flowctl);
    if ( finErrorKits::isErrorResult(errcode) )
        return errcode;

    bool goon = true;
    errcode = flowctl->checkFlowForExpress(&goon, lexnode, this);
    if ( finErrorKits::isErrorResult(errcode) || !goon)
        return errcode;

    finExecVariable *initvar = finExecVariable::buildCopyLeftVariable(flowctl->pickReturnVariable());
    if ( initvar == nullptr ) {
        flowctl->resetFlowControl();
        return this->instExecDeclareDirect(varname_synnode, env, flowctl);
    }

    initvar->setName(varname_lexnode->getString());
    errcode = env->addVariable(initvar);
    if ( finErrorKits::isErrorResult(errcode) ) {
        this->appendExecutionError(lexnode, QString("Environment reject the variable."));
        delete initvar;
        return errcode;
    }
    flowctl->setFlowNext();
    flowctl->setReturnVariable(initvar);
    return finErrorKits::EC_SUCCESS;
}

finErrorCode
finExecMachine::instExecDeclareComma(finSyntaxNode *synnode, finExecEnvironment *env, finExecFlowControl *flowctl)
{
    finErrorCode errcode;
    finLexNode *lexnode = synnode->getCommandLexNode();

    if ( synnode->getSubListCount() < 1 ) {
        this->appendExecutionError(lexnode, QString("Declaration incompleted."));
        return finErrorKits::EC_READ_ERROR;
    }

    for ( int i = 0; i < synnode->getSubListCount(); i++ ) {
        flowctl->resetFlowControl();

        errcode = this->instExecDeclareExpr(synnode->getSubSyntaxNode(i), env, flowctl);
        if ( finErrorKits::isErrorResult(errcode) )
            return errcode;

        bool goon = true;
        errcode = flowctl->checkFlowForExpress(&goon, lexnode, this);
        if ( finErrorKits::isErrorResult(errcode) || !goon )
            return errcode;
    }
    return finErrorKits::EC_SUCCESS;
}

finErrorCode
finExecMachine::instExecDeclareExpr(finSyntaxNode *synnode, finExecEnvironment *env, finExecFlowControl *flowctl)
{
    finLexNode *lexnode = synnode->getCommandLexNode();

    if ( synnode->getType() != finSyntaxNode::TP_EXPRESS ) {
        this->appendExecutionError(lexnode, QString("Declaration on invalid syntax symbol."));
        return finErrorKits::EC_READ_ERROR;
    }

    if ( lexnode->getType() == finLexNode::TP_VARIABLE ) {
        return this->instExecDeclareDirect(synnode, env, flowctl);
    } else if ( lexnode->getType() == finLexNode::TP_OPERATOR &&
                lexnode->getOperator() == finLexNode::OP_LET ) {
        return this->instExecDeclareAssigned(synnode, env, flowctl);
    } else if ( lexnode->getType() == finLexNode::TP_OPERATOR &&
                lexnode->getOperator() == finLexNode::OP_COMMA ) {
        return this->instExecDeclareComma(synnode, env, flowctl);
    }

    this->appendExecutionError(lexnode, QString("Declaration with invalid expression."));
    return finErrorKits::EC_READ_ERROR;
}

finErrorCode
finExecMachine::instExecDeclare(finSyntaxNode *synnode, finExecEnvironment *env, finExecFlowControl *flowctl)
{
    finErrorCode errcode;
    finLexNode *lexnode = synnode->getCommandLexNode();

    if ( synnode->getSubListCount() != 1 ) {
        this->appendExecutionError(lexnode, QString("Declaration with invalid code."));
        return finErrorKits::EC_READ_ERROR;
    }

    errcode = this->instExecDeclareExpr(synnode->getSubSyntaxNode(0), env, flowctl);
    if ( finErrorKits::isErrorResult(errcode) )
        return errcode;

    return finErrorKits::EC_SUCCESS;
}

finErrorCode
finExecMachine::instExecStatIn(finSyntaxNode *synnode, finExecEnvironment *env, finExecFlowControl *flowctl)
{
    finErrorCode errcode;
    finLexNode *lexnode = synnode->getCommandLexNode();

    // For a statement without anything inside, just return to execute the next.
    flowctl->setFlowNext();

    for ( int i = 0; i < synnode->getSubListCount(); i++ ) {
        flowctl->resetFlowControl();

        errcode = this->instantExecute(synnode->getSubSyntaxNode(i), env, flowctl);
        if ( finErrorKits::isErrorResult(errcode) )
            return errcode;

        // Handle 'goto' sub-statement, and other flow control cases.
        if ( flowctl->isFlowGoto() ) {
            int labelidx = synnode->findLabelIdx(flowctl->getGotoLabel());
            if ( labelidx >= 0 ) {
                flowctl->setFlowNext();
                i = labelidx - 1;
                continue;
            }
        }

        bool sttgoon;
        errcode = flowctl->checkFlowForStatement(&sttgoon, lexnode, this);
        if ( finErrorKits::isErrorResult(errcode) || !sttgoon )
            return errcode;
    }
    return finErrorKits::EC_SUCCESS;
}

finErrorCode
finExecMachine::instExecStatement(finSyntaxNode *synnode, finExecEnvironment *env, finExecFlowControl *flowctl)
{
    finErrorCode errcode;
    finLexNode *lexnode = synnode->getCommandLexNode();
    finExecEnvironment *curenv = env;

    if ( lexnode->getType() == finLexNode::TP_OPERATOR &&
         lexnode->getOperator() == finLexNode::OP_L_FLW_BRCKT ) {
        env->buildChildEnvironment(&curenv);
    }

    errcode = instExecStatIn(synnode, curenv, flowctl);
    if ( finErrorKits::isErrorResult(errcode) )
        goto err;

    if ( curenv != env ) {
        flowctl->retVarSwitchEnv(curenv);
        delete curenv;
    }
    flowctl->directPass();
    return errcode;

err:
    if ( curenv != env )
        delete curenv;
    return errcode;
}

finErrorCode finExecMachine::instExecExprNull(finExecFlowControl *flowctl)
{
    finExecVariable *retvar = nullptr;

    flowctl->setFlowNext();
    flowctl->setReturnVariable(retvar);
    return finErrorKits::EC_SUCCESS;
}

finErrorCode
finExecMachine::instExecExprVar(finSyntaxNode *synnode, finExecEnvironment *env, finExecFlowControl *flowctl)
{
    finExecVariable *retvar;
    finLexNode *lexnode = synnode->getCommandLexNode();

    retvar = env->findVariable(lexnode->getString());
    if ( retvar == nullptr ) {
        this->appendExecutionError(lexnode, QString("Cannot find variable."));
        return finErrorKits::EC_NOT_FOUND;
    }

    flowctl->setFlowNext();
    flowctl->setReturnVariable(retvar);
    return finErrorKits::EC_SUCCESS;
}

finErrorCode
finExecMachine::instExecExprNum(finSyntaxNode *synnode, finExecFlowControl *flowctl)
{
    finExecVariable *retvar = new finExecVariable();
    if ( retvar == nullptr )
        return finErrorKits::EC_OUT_OF_MEMORY;

    finLexNode *lexnode = synnode->getCommandLexNode();
    retvar->setType(finExecVariable::TP_NUMERIC);
    retvar->setNumericValue(lexnode->getFloatValue());
    retvar->clearLeftValue();
    retvar->setWriteProtected();

    flowctl->setFlowNext();
    flowctl->setReturnVariable(retvar);
    return finErrorKits::EC_SUCCESS;
}

finErrorCode
finExecMachine::instExecExprStr(finSyntaxNode *synnode, finExecFlowControl *flowctl)
{
    finExecVariable *retvar = new finExecVariable();;
    if ( retvar == nullptr )
        return finErrorKits::EC_OUT_OF_MEMORY;

    finLexNode *lexnode = synnode->getCommandLexNode();
    retvar->setType(finExecVariable::TP_STRING);
    retvar->setStringValue(lexnode->getStringValue());
    retvar->clearLeftValue();
    retvar->setWriteProtected();

    flowctl->setFlowNext();
    flowctl->setReturnVariable(retvar);
    return finErrorKits::EC_SUCCESS;
}

finErrorCode
finExecMachine::instExecExprFunc(finSyntaxNode *synnode, finExecEnvironment *env, finExecFlowControl *flowctl)
{
    finErrorCode errcode;
    finLexNode *lexnode = synnode->getCommandLexNode();

    if ( synnode->getSubListCount() != 2 ) {
        this->appendExecutionError(lexnode, QString("Invalid function call."));
        return finErrorKits::EC_READ_ERROR;
    }

    finSyntaxNode *fnsynn = synnode->getSubSyntaxNode(0);
    finLexNode *fnlexn = fnsynn->getCommandLexNode();

    if ( fnsynn->getType() != finSyntaxNode::TP_EXPRESS ||
         fnlexn->getType() != finLexNode::TP_VARIABLE ) {
        this->appendExecutionError(fnlexn, QString("Invalid function name."));
        return finErrorKits::EC_READ_ERROR;
    }
    QString funcname = fnlexn->getString();
    finExecFunction *func = env->findFunction(funcname);
    if ( func == nullptr ) {
        this->appendExecutionError(fnlexn, QString("Function name not found."));
        return finErrorKits::EC_NOT_FOUND;
    }

    errcode = func->execFunction(synnode->getSubSyntaxNode(1), env, this, flowctl);
    if ( finErrorKits::isErrorResult(errcode) ) {
        this->appendExecutionError(lexnode, QString("Execute function failed."));
        return errcode;
    }

    bool flowgoon = true;
    errcode = flowctl->checkFlowForExpress(&flowgoon, lexnode, this);
    if ( finErrorKits::isErrorResult(errcode) || !flowgoon )
        return errcode;

    return finErrorKits::EC_SUCCESS;
}

/*! \brief Returns whether \a synnode is an array-access expression. */
static bool _isAccessExpression(finSyntaxNode *synnode)
{
    if ( synnode == nullptr || synnode->getType() != finSyntaxNode::TP_EXPRESS )
        return false;

    finLexNode *lexnode = synnode->getCommandLexNode();
    return (lexnode != nullptr && lexnode->getType() == finLexNode::TP_OPERATOR &&
            lexnode->getOperator() == finLexNode::OP_ACCESS);
}

/*! \brief Builds the execution error text reported for an operator calculation exception. */
static QString _opCalcErrorDesc(const finException &e)
{
    QString errdesc = e.getErrorDescription();
    if ( !errdesc.isEmpty() )
        return errdesc;

    const QString *codesc = finErrorKits::errcodeToString(e.getErrorCode());
    if ( codesc != nullptr && !codesc->isEmpty() )
        return *codesc;

    return QString("Invalid expression.");
}

finErrorCode
finExecMachine::instExecExprOper(finSyntaxNode *synnode, finExecEnvironment *env, finExecFlowControl *flowctl)
{
    finErrorCode errcode = finErrorKits::EC_SUCCESS;
    finLexNode *lexnode = synnode->getCommandLexNode();
    QList<finExecVariable *> oprands;
    finExecVariable *retvar;
    bool assignlhs = (lexnode->getOperator() == finLexNode::OP_LET);

    for ( int i = 0; i < synnode->getSubListCount(); i++ ) {
        finExecVariable *oprand;
        finSyntaxNode *opnode = synnode->getSubSyntaxNode(i);
        flowctl->resetFlowControl();

        if ( assignlhs && i == 0 && _isAccessExpression(opnode) )
            errcode = this->instExecExprAssignTarget(opnode, env, flowctl);
        else
            errcode = instantExecute(opnode, env, flowctl);
        if ( finErrorKits::isErrorResult(errcode) )
            goto out;

        bool oprandgoon = true;
        errcode = flowctl->checkFlowForExpress(&oprandgoon, lexnode, this);
        if ( finErrorKits::isErrorResult(errcode) || !oprandgoon )
            goto out;

        oprand = flowctl->pickReturnVariable();
        oprands.append(oprand);
    }

    try {
        errcode = finExecOperartorCalc::execOpCalc(lexnode->getOperator(), &oprands, &retvar);
    } catch ( const finException &e ) {
        this->appendExecutionError(lexnode, _opCalcErrorDesc(e));
        errcode = e.getErrorCode();
        goto out;
    }
    if ( finErrorKits::isErrorResult(errcode) ) {
        this->appendExecutionError(lexnode, QString("Invalid expression."));
        goto out;
    }

    flowctl->resetFlowControl();
    flowctl->setFlowNext();
    flowctl->setReturnVariable(retvar);
    errcode = finErrorKits::EC_SUCCESS;
out:
    while ( !oprands.empty() ) {
        finExecVariable *var = oprands.first();
        oprands.removeFirst();
        finExecVariable::releaseNonLeftVariable(var);
    }
    return errcode;
}

finErrorCode
finExecMachine::instExecExprAssignTarget(finSyntaxNode *synnode, finExecEnvironment *env,
                                         finExecFlowControl *flowctl)
{
    finErrorCode errcode = finErrorKits::EC_SUCCESS;
    finLexNode *lexnode = synnode->getCommandLexNode();
    finExecVariable *basevar = nullptr;
    finExecVariable *idxvar = nullptr;
    finExecVariable *retvar = nullptr;
    bool goon = true;

    if ( synnode->getSubListCount() != 2 ) {
        this->appendExecutionError(lexnode, QString("Invalid expression."));
        return finErrorKits::EC_READ_ERROR;
    }

    flowctl->resetFlowControl();
    finSyntaxNode *basenode = synnode->getSubSyntaxNode(0);
    if ( _isAccessExpression(basenode) )
        errcode = this->instExecExprAssignTarget(basenode, env, flowctl);
    else
        errcode = this->instantExecute(basenode, env, flowctl);
    if ( finErrorKits::isErrorResult(errcode) )
        goto out;

    goon = true;
    errcode = flowctl->checkFlowForExpress(&goon, lexnode, this);
    if ( finErrorKits::isErrorResult(errcode) || !goon )
        goto out;
    basevar = flowctl->pickReturnVariable();

    flowctl->resetFlowControl();
    errcode = this->instantExecute(synnode->getSubSyntaxNode(1), env, flowctl);
    if ( finErrorKits::isErrorResult(errcode) )
        goto out;

    goon = true;
    errcode = flowctl->checkFlowForExpress(&goon, lexnode, this);
    if ( finErrorKits::isErrorResult(errcode) || !goon )
        goto out;
    idxvar = flowctl->pickReturnVariable();

    try {
        errcode = finExecOperartorCalc::execAccessCalc(basevar, idxvar, true, &retvar);
    } catch ( const finException &e ) {
        this->appendExecutionError(lexnode, _opCalcErrorDesc(e));
        errcode = e.getErrorCode();
        goto out;
    }
    if ( finErrorKits::isErrorResult(errcode) ) {
        this->appendExecutionError(lexnode, QString("Invalid expression."));
        goto out;
    }

    flowctl->resetFlowControl();
    flowctl->setFlowNext();
    flowctl->setReturnVariable(retvar);
    retvar = nullptr;
    errcode = finErrorKits::EC_SUCCESS;
out:
    finExecVariable::releaseNonLeftVariable(basevar);
    finExecVariable::releaseNonLeftVariable(idxvar);
    finExecVariable::releaseNonLeftVariable(retvar);
    return errcode;
}


finErrorCode
finExecMachine::instExecExpress(finSyntaxNode *synnode, finExecEnvironment *env, finExecFlowControl *flowctl)
{
    finLexNode *lexnode = synnode->getCommandLexNode();
    finLexNodeType lextype = finLexNode::TP_DUMMY;
    if ( lexnode != nullptr )
        lextype = lexnode->getType();

    if ( lextype == finLexNode::TP_DUMMY ) {
        return this->instExecExprNull(flowctl);
    } else if ( lextype == finLexNode::TP_VARIABLE ) {
        return this->instExecExprVar(synnode, env, flowctl);
    } else if ( lextype == finLexNode::TP_DECIMAL ) {
        return this->instExecExprNum(synnode, flowctl);
    } else if ( lextype == finLexNode::TP_STRING ) {
        return this->instExecExprStr(synnode, flowctl);
    } else if ( lextype == finLexNode::TP_OPERATOR &&
                lexnode->getOperator() == finLexNode::OP_FUNCTION ) {
        return this->instExecExprFunc(synnode, env, flowctl);
    } else if ( lextype == finLexNode::TP_OPERATOR ) {
        return this->instExecExprOper(synnode, env, flowctl);
    }

    this->appendExecutionError(lexnode, QString("Invalid expression found."));
    return finErrorKits::EC_READ_ERROR;
}

finErrorCode
finExecMachine::instExecFuncName(finSyntaxNode *synnode, finExecEnvironment *env, finExecFunction *func)
{
    finLexNode *lexnode = synnode->getCommandLexNode();

    if ( synnode->getType() != finSyntaxNode::TP_EXPRESS ||
         lexnode->getType() != finLexNode::TP_VARIABLE ) {
        this->appendExecutionError(lexnode, QString("Function name cannot be recognized."));
        return finErrorKits::EC_READ_ERROR;
    }

    QString funcname = lexnode->getString();
    if ( env->getFunctionHere(funcname) != nullptr ) {
        this->appendExecutionError(lexnode, QString("Function is redefined."));
        return finErrorKits::EC_CONTENTION;
    }

    func->setFunctionName(funcname);
    return finErrorKits::EC_SUCCESS;
}

finErrorCode
finExecMachine::instExecFuncArg(finSyntaxNode *synnode, finExecFunction *func)
{
    finLexNode *lexnode = synnode->getCommandLexNode();

    if ( synnode->getType() != finSyntaxNode::TP_EXPRESS ||
         lexnode->getType() != finLexNode::TP_VARIABLE ) {
        this->appendExecutionError(lexnode, QString("Function name cannot be recognized."));
        return finErrorKits::EC_READ_ERROR;
    }

    QString argname = lexnode->getString();
    if ( func->isParameterExist(argname) ) {
        this->appendExecutionError(lexnode, QString("Function is redefined."));
        return finErrorKits::EC_CONTENTION;
    }

    func->appendParameterName(argname);
    return finErrorKits::EC_SUCCESS;
}

finErrorCode
finExecMachine::instExecFuncArgs(finSyntaxNode *synnode, finExecFunction *func)
{
    finLexNode *lexnode = synnode->getCommandLexNode();

    if ( synnode->getType() != finSyntaxNode::TP_EXPRESS ||
         lexnode->getType() != finLexNode::TP_OPERATOR ||
         lexnode->getOperator() != finLexNode::OP_L_RND_BRCKT ) {
        this->appendExecutionError(lexnode, QString("Function arguments cannot be recognized."));
        return finErrorKits::EC_READ_ERROR;
    }

    if ( synnode->getSubListCount() <= 0 )
        return finErrorKits::EC_SUCCESS;

    finSyntaxNode *insynnode = synnode->getSubSyntaxNode(0);
    finLexNode *inlexnode = insynnode->getCommandLexNode();

    if ( insynnode->getType() != finSyntaxNode::TP_EXPRESS ) {
        this->appendExecutionError(inlexnode, QString("Function arguments cannot be recognized."));
        return finErrorKits::EC_READ_ERROR;
    }

    finErrorCode errcode;
    if ( inlexnode->getType() == finLexNode::TP_VARIABLE ) {
        errcode = this->instExecFuncArg(insynnode, func);
        if ( finErrorKits::isErrorResult(errcode) )
            return errcode;
    } else if ( inlexnode->getType() == finLexNode::TP_OPERATOR &&
                inlexnode->getOperator() == finLexNode::OP_COMMA ) {
        for ( int i = 0; i < insynnode->getSubListCount(); i++ ) {
            errcode = this->instExecFuncArg(insynnode->getSubSyntaxNode(i), func);
            if ( finErrorKits::isErrorResult(errcode) )
                return errcode;
        }
    } else {
        this->appendExecutionError(inlexnode, QString("Function arguments cannot be recognized."));
        return finErrorKits::EC_READ_ERROR;
    }
    return finErrorKits::EC_SUCCESS;
}

finErrorCode
finExecMachine::instExecFuncBody(finSyntaxNode *synnode, finExecFunction *func)
{
    finLexNode *lexnode = synnode->getCommandLexNode();

    if ( synnode->getType() != finSyntaxNode::TP_STATEMENT ) {
        this->appendExecutionError(lexnode, QString("Function body cannot be recognized."));
        return finErrorKits::EC_READ_ERROR;
    }

    func->setFunctionSyntaxNode(synnode);
    return finErrorKits::EC_SUCCESS;
}

finErrorCode
finExecMachine::instExecFunction(finSyntaxNode *synnode, finExecEnvironment *env, finExecFlowControl *flowctl)
{
    finLexNode *lexnode = synnode->getCommandLexNode();

    if ( synnode->getSubListCount() < 3 ) {
        this->appendExecutionError(lexnode, QString("Incomplete function definition."));
        return finErrorKits::EC_READ_ERROR;
    }

    finSyntaxNode *fnname_syn = synnode->getSubSyntaxNode(0);
    finSyntaxNode *fnarg_syn = synnode->getSubSyntaxNode(1);
    finSyntaxNode *fnbody_syn = synnode->getSubSyntaxNode(2);

    finExecFunction *newfunc = new finExecFunction();
    if ( newfunc == nullptr )
        return finErrorKits::EC_OUT_OF_MEMORY;

    finErrorCode errcode;
    newfunc->setFunctionType(finExecFunction::TP_USER);

    errcode = this->instExecFuncName(fnname_syn, env, newfunc);
    if ( finErrorKits::isErrorResult(errcode) )
        goto err;

    errcode = this->instExecFuncArgs(fnarg_syn, newfunc);
    if ( finErrorKits::isErrorResult(errcode) )
        goto err;

    errcode = this->instExecFuncBody(fnbody_syn, newfunc);
    if ( finErrorKits::isErrorResult(errcode) )
        goto err;

    errcode = env->addFunction(newfunc);
    if ( finErrorKits::isErrorResult(errcode) )
        goto err;

    flowctl->setFlowNext();
    return finErrorKits::EC_SUCCESS;

err:
    delete newfunc;
    return errcode;
}

finErrorCode finExecMachine::instExecBrCondVoid(bool *retblval, finExecFlowControl *flowctl)
{
    *retblval = false;
    flowctl->setFlowNext();
    return finErrorKits::EC_NORMAL_WARN;
}

finErrorCode finExecMachine::instExecBrCond(finSyntaxNode *synnode, finExecEnvironment *env,
                                            bool *retblval, finExecFlowControl *flowctl)
{
    if ( synnode == nullptr )
        return this->instExecBrCondVoid(retblval, flowctl);

    finLexNode *lexnode = synnode->getCommandLexNode();
    if ( synnode->getType() != finSyntaxNode::TP_EXPRESS ) {
        this->appendExecutionError(lexnode, QString("Cannot recognize the branch condition."));
        return finErrorKits::EC_READ_ERROR;
    }

    if ( lexnode->getType() == finLexNode::TP_OPERATOR &&
         lexnode->getOperator() == finLexNode::OP_L_RND_BRCKT ) {
        if ( synnode->getSubListCount() < 1 )
            return this->instExecBrCondVoid(retblval, flowctl);

        synnode = synnode->getSubSyntaxNode(0);
        lexnode = synnode->getCommandLexNode();
    }

    finErrorCode errcode = this->instantExecute(synnode, env, flowctl);
    if ( finErrorKits::isErrorResult(errcode) )
        return errcode;

    bool goon = true;
    errcode = flowctl->checkFlowForExpress(&goon, lexnode, this);
    if ( finErrorKits::isErrorResult(errcode) || !goon )
        return errcode;

    *retblval = finExecOperartorCalc::varLogicValue(flowctl->getReturnVariable());
    return finErrorKits::EC_SUCCESS;
}

finErrorCode
finExecMachine::instExecBranch(finSyntaxNode *synnode, finExecEnvironment *env, finExecFlowControl *flowctl)
{
    finErrorCode errcode;
    finLexNode *lexnode = synnode->getCommandLexNode();
    int bridx = 0;
    bool condok = false, goon = true;

    for ( bridx = 0; bridx + 1 < synnode->getSubListCount(); bridx += 2 ) {
        errcode = this->instExecBrCond(synnode->getSubSyntaxNode(bridx), env, &condok, flowctl);
        if ( finErrorKits::isErrorResult(errcode) )
            return errcode;

        errcode = flowctl->checkFlowForExpress(&goon, lexnode, this);
        if ( finErrorKits::isErrorResult(errcode) || !goon )
            return errcode;

        if ( condok ) {
            bridx += 1;
            break;
        }
    }

    flowctl->resetFlowControl();
    if ( bridx < synnode->getSubListCount() ) {
        errcode = this->instantExecute(synnode->getSubSyntaxNode(bridx), env, flowctl);
        if ( finErrorKits::isErrorResult(errcode) )
            return errcode;

        errcode = flowctl->checkFlowForStatement(&goon, lexnode, this);
        if ( finErrorKits::isErrorResult(errcode) )
            return errcode;
    } else {
        flowctl->setFlowNext();
    }
    return finErrorKits::EC_SUCCESS;
}

finErrorCode finExecMachine::instExecLoopCondVoid(bool *retblval, finExecFlowControl *flowctl)
{
    *retblval = true;
    flowctl->setFlowNext();
    return finErrorKits::EC_NORMAL_WARN;
}

finErrorCode finExecMachine::instExecLoopCond(finSyntaxNode *synnode, finExecEnvironment *env,
                                              bool *retblval, finExecFlowControl *flowctl)
{
    if ( synnode == nullptr )
        return this->instExecLoopCondVoid(retblval, flowctl);

    finLexNode *lexnode = synnode->getCommandLexNode();
    if ( synnode->getType() != finSyntaxNode::TP_EXPRESS ) {
        this->appendExecutionError(lexnode, QString("Cannot recognize the branch condition."));
        return finErrorKits::EC_READ_ERROR;
    }

    if ( lexnode->getType() == finLexNode::TP_OPERATOR &&
         lexnode->getOperator() == finLexNode::OP_L_RND_BRCKT ) {
        if ( synnode->getSubListCount() < 1 )
            return this->instExecLoopCondVoid(retblval, flowctl);

        synnode = synnode->getSubSyntaxNode(0);
        lexnode = synnode->getCommandLexNode();
    }

    finErrorCode errcode = this->instantExecute(synnode, env, flowctl);
    if ( finErrorKits::isErrorResult(errcode) )
        return errcode;

    bool goon = true;
    errcode = flowctl->checkFlowForExpress(&goon, lexnode, this);
    if ( finErrorKits::isErrorResult(errcode) || !goon )
        return errcode;

    *retblval = finExecOperartorCalc::varLogicValue(flowctl->getReturnVariable());
    return finErrorKits::EC_SUCCESS;
}

finErrorCode
finExecMachine::instExecLoopWhile(finSyntaxNode *synnode, finExecEnvironment *env, finExecFlowControl *flowctl)
{
    finLexNode *lexnode = synnode->getCommandLexNode();
    if ( synnode->getSubListCount() < 2 ) {
        this->appendExecutionError(lexnode, QString("Unrecognized while loop."));
        return finErrorKits::EC_READ_ERROR;
    }

    finErrorCode errcode;
    finSyntaxNode *whilecond = synnode->getSubSyntaxNode(0);
    finSyntaxNode *whilebody = synnode->getSubSyntaxNode(1);
    bool loopcondok = true, goon = true;

    while ( true ) {
        flowctl->resetFlowControl();
        errcode = this->instExecLoopCond(whilecond, env, &loopcondok, flowctl);
        if ( finErrorKits::isErrorResult(errcode) )
            return errcode;

        errcode = flowctl->checkFlowForExpress(&goon, lexnode, this);
        if ( finErrorKits::isErrorResult(errcode) || !goon )
            return errcode;

        if ( !loopcondok )
            break;

        flowctl->resetFlowControl();
        errcode = this->instantExecute(whilebody, env, flowctl);
        if ( finErrorKits::isErrorResult(errcode) )
            return errcode;

        if ( flowctl->getType() == finExecFlowControl::TP_CONTINUE ) {
            flowctl->setFlowNext();
            continue;
        } else if ( flowctl->getType() == finExecFlowControl::TP_BREAK ) {
            flowctl->setFlowNext();
            break;
        }

        errcode = flowctl->checkFlowForStatement(&goon, lexnode, this);
        if ( finErrorKits::isErrorResult(errcode) || !goon )
            return errcode;
    }
    return finErrorKits::EC_SUCCESS;
}

finErrorCode finExecMachine::instExecLoopForHead(finSyntaxNode *synnode,
                                                 finSyntaxNode **inithead, finSyntaxNode **condhead,
                                                 finSyntaxNode **stephead, finSyntaxNode **loopbody)
{
    if ( synnode == nullptr || inithead == nullptr || condhead == nullptr ||
         stephead == nullptr || loopbody == nullptr )
        return finErrorKits::EC_NULL_POINTER;

    finLexNode *lexnode = synnode->getCommandLexNode();
    if ( synnode->getSubListCount() < 2 ) {
        this->appendExecutionError(lexnode, QString("Unrecognized for loop."));
        return finErrorKits::EC_READ_ERROR;
    }

    finSyntaxNode *headsn = synnode->getSubSyntaxNode(0);
    finLexNode *headlex = headsn->getCommandLexNode();
    if ( headsn->getType() != finSyntaxNode::TP_EXPRESS || headsn->getSubListCount() < 3 ) {
        this->appendExecutionError(headlex, QString("Unrecognized loop head."));
        return finErrorKits::EC_READ_ERROR;
    }
    if ( headlex->getType() != finLexNode::TP_OPERATOR ||
         headlex->getOperator() != finLexNode::OP_L_RND_BRCKT ) {
        this->appendExecutionError(headlex, QString("Unrecognized loop head."));
        return finErrorKits::EC_READ_ERROR;
    }

    if ( headsn->getSubListCount() < 3 ) {
        this->appendExecutionError(headlex, QString("Unrecognized loop head."));
        return finErrorKits::EC_READ_ERROR;
    }

    *inithead = headsn->getSubSyntaxNode(0);
    if ( !finSyntaxNode::isStatementLevelType((*inithead)->getType()) ) {
        this->appendExecutionError((*inithead)->getCommandLexNode(), QString("Unrecognized loop init head."));
        return finErrorKits::EC_READ_ERROR;
    }

    *condhead = headsn->getSubSyntaxNode(1);
    finLexNode *condheadlex = (*condhead)->getCommandLexNode();
    if ( (*condhead)->getType() != finSyntaxNode::TP_STATEMENT ||
         condheadlex->getType() != finLexNode::TP_OPERATOR ||
         condheadlex->getOperator() != finLexNode::OP_SPLIT ) {
        this->appendExecutionError(condheadlex, QString("Unrecognized loop condition head."));
        return finErrorKits::EC_READ_ERROR;
    }
    if ( (*condhead)->getSubListCount() < 1 ) {
        *condhead = nullptr;
    } else {
        *condhead = (*condhead)->getSubSyntaxNode(0);
        condheadlex = (*condhead)->getCommandLexNode();
        if ( !finSyntaxNode::isExpressLevelType((*condhead)->getType()) ) {
            this->appendExecutionError(condheadlex, QString("Unrecognized loop condition head."));
            return finErrorKits::EC_READ_ERROR;
        }
    }

    if ( headsn->getSubListCount() >= 3 )
        *stephead = headsn->getSubSyntaxNode(2);
    else
        *stephead = nullptr;

    *loopbody = synnode->getSubSyntaxNode(1);
    if ( !finSyntaxNode::isStatementLevelType((*loopbody)->getType()) ) {
        this->appendExecutionError((*loopbody)->getCommandLexNode(), QString("Unrecognized loop body."));
        return finErrorKits::EC_READ_ERROR;
    }

    return finErrorKits::EC_SUCCESS;
}

finErrorCode
finExecMachine::instExecLoopFor(finSyntaxNode *synnode, finExecEnvironment *env, finExecFlowControl *flowctl)
{
    finErrorCode errcode;
    finSyntaxNode *inithead = nullptr, *condhead = nullptr, *stephead = nullptr, *loopbody = nullptr;
    finLexNode *lexnode = synnode->getCommandLexNode();
    bool goon = true, loopcondok = true;

    errcode = this->instExecLoopForHead(synnode, &inithead, &condhead, &stephead, &loopbody);
    if ( finErrorKits::isErrorResult(errcode) )
        return errcode;
    finLexNode *condheadlex = (condhead == nullptr ? lexnode : condhead->getCommandLexNode());

    if ( inithead == nullptr || loopbody == nullptr )
        return finErrorKits::EC_NULL_POINTER;

    errcode = this->instantExecute(inithead, env, flowctl);
    if ( finErrorKits::isErrorResult(errcode) )
        return errcode;

    errcode = flowctl->checkFlowForStatement(&goon, inithead->getCommandLexNode(), this);
    if ( finErrorKits::isErrorResult(errcode) || !goon )
        return errcode;

    while ( true ) {
        flowctl->resetFlowControl();
        errcode = this->instExecLoopCond(condhead, env, &loopcondok, flowctl);
        if ( finErrorKits::isErrorResult(errcode) )
            return errcode;

        errcode = flowctl->checkFlowForExpress(&goon, condheadlex, this);
        if ( finErrorKits::isErrorResult(errcode) || !goon )
            return errcode;

        if ( !loopcondok )
            break;

        flowctl->resetFlowControl();
        errcode = this->instantExecute(loopbody, env, flowctl);
        if ( finErrorKits::isErrorResult(errcode) )
            return errcode;

        if ( flowctl->getType() == finExecFlowControl::TP_CONTINUE ) {
            flowctl->setFlowNext();
            goto loopstep;
        } else if ( flowctl->getType() == finExecFlowControl::TP_BREAK ) {
            flowctl->setFlowNext();
            break;
        }

        errcode = flowctl->checkFlowForStatement(&goon, loopbody->getCommandLexNode(), this);
        if ( finErrorKits::isErrorResult(errcode) || !goon )
            return errcode;

      loopstep:
        if ( stephead != nullptr ) {
            flowctl->resetFlowControl();
            errcode = this->instantExecute(stephead, env, flowctl);
            if ( finErrorKits::isErrorResult(errcode) )
                return errcode;

            errcode = flowctl->checkFlowForStatement(&goon, stephead->getCommandLexNode(), this);
            if ( finErrorKits::isErrorResult(errcode) || !goon )
                return errcode;
        }
    }
    return finErrorKits::EC_SUCCESS;
}

finErrorCode
finExecMachine::instExecLoop(finSyntaxNode *synnode, finExecEnvironment *env, finExecFlowControl *flowctl)
{
    finLexNode *lexnode = synnode->getCommandLexNode();
    QString loophdstr = lexnode->getString();

    if ( QString::compare(loophdstr, QString("while")) == 0 ) {
        return this->instExecLoopWhile(synnode, env, flowctl);
    } else if ( QString::compare(loophdstr, QString("for")) == 0 ) {
        return this->instExecLoopFor(synnode, env, flowctl);
    } else {
        this->appendExecutionError(lexnode, QString("Encouter unsupported loop type."));
        return finErrorKits::EC_NOT_FOUND;
    }
}

finErrorCode
finExecMachine::instExecLabel(finSyntaxNode *synnode, finExecEnvironment *env, finExecFlowControl *flowctl)
{
    if ( synnode == nullptr || env == nullptr || flowctl == nullptr )
        return finErrorKits::EC_NULL_POINTER;

    finLexNode *lexnode = synnode->getCommandLexNode();

    if ( lexnode->getType() != finLexNode::TP_VARIABLE ) {
        this->appendExecutionError(lexnode, QString("Cannot recognize the label name."));
        return finErrorKits::EC_READ_ERROR;
    }

    flowctl->setFlowNext();
    return finErrorKits::EC_SUCCESS;
}

finErrorCode finExecMachine::instExecJumpGoto(finSyntaxNode *synnode, finExecFlowControl *flowctl)
{
    finLexNode *lexnode = synnode->getCommandLexNode();
    if ( synnode->getSubListCount() < 1 ) {
        this->appendExecutionError(lexnode, QString("No jumping target is found."));
        return finErrorKits::EC_READ_ERROR;
    }

    finSyntaxNode *lblsynnode = synnode->getSubSyntaxNode(0);
    finLexNode *lbllexnode = lblsynnode->getCommandLexNode();
    if ( lblsynnode->getType() != finSyntaxNode::TP_EXPRESS ||
         lbllexnode->getType() != finLexNode::TP_VARIABLE) {
        this->appendExecutionError(lbllexnode, QString("Jumping target cannot be recognized."));
        return finErrorKits::EC_READ_ERROR;
    }

    flowctl->setGotoAndLabel(lbllexnode->getString());
    flowctl->setFlowLexNode(lbllexnode);
    return finErrorKits::EC_SUCCESS;
}

finErrorCode finExecMachine::instExecJumpRetVoid(finExecFlowControl *flowctl)
{
    flowctl->setType(finExecFlowControl::TP_RETURN);
    return finErrorKits::EC_SUCCESS;
}

finErrorCode
finExecMachine::instExecJumpRetVal(finSyntaxNode *synnode, finExecEnvironment *env, finExecFlowControl *flowctl)
{
    finErrorCode errcode;
    finLexNode *lexnode = synnode->getCommandLexNode();

    errcode = this->instantExecute(synnode, env, flowctl);
    if ( finErrorKits::isErrorResult(errcode) )
        return errcode;

    bool goon = true;
    errcode = flowctl->checkFlowForExpress(&goon, lexnode, this);
    if ( finErrorKits::isErrorResult(errcode) || !goon )
         return errcode;

    flowctl->setType(finExecFlowControl::TP_RETURN);
    return finErrorKits::EC_SUCCESS;
}

finErrorCode
finExecMachine::instExecJumpRet(finSyntaxNode *synnode, finExecEnvironment *env, finExecFlowControl *flowctl)
{
    finLexNode *lexnode = synnode->getCommandLexNode();
    finErrorCode errcode;

    if ( synnode->getSubListCount() < 1 )
        return this->instExecJumpRetVoid(flowctl);

    finSyntaxNode *basesn = synnode->getSubSyntaxNode(0);
    finLexNode *baseln = basesn->getCommandLexNode();
    if ( basesn->getType() != finSyntaxNode::TP_EXPRESS ) {
        this->appendExecutionError(baseln, QString("Return value cannot be calculated."));
        return finErrorKits::EC_READ_ERROR;
    }

    if ( baseln->getType() == finLexNode::TP_OPERATOR &&
         baseln->getOperator() == finLexNode::OP_L_RND_BRCKT ) {
        if ( basesn->getSubListCount() < 1 )
            return this->instExecJumpRetVoid(flowctl);

        basesn = basesn->getSubSyntaxNode(0);
    }
    errcode = this->instExecJumpRetVal(basesn, env, flowctl);
    if ( errcode != finErrorCode::EC_SUCCESS ) {
        this->appendExecutionError(lexnode, QString("ERROR: Script execution reaches a wrong path."));
        return errcode;
    }

    return finErrorCode::EC_SUCCESS;
}

finErrorCode finExecMachine::instExecJumpExitVoid(finSyntaxNode *synnode, finExecFlowControl *flowctl)
{
    finLexNode *lexnode = synnode->getCommandLexNode();

    this->appendExecutionError(lexnode, QString("INFO: Exit requested with void value."));
    flowctl->setType(finExecFlowControl::TP_EXIT);
    return finErrorKits::EC_SUCCESS;
}

finErrorCode
finExecMachine::instExecJumpExitVal(finSyntaxNode *synnode, finExecEnvironment *env, finExecFlowControl *flowctl)
{
    finErrorCode errcode;
    finLexNode *lexnode = synnode->getCommandLexNode();

    errcode = this->instantExecute(synnode, env, flowctl);
    if ( finErrorKits::isErrorResult(errcode) )
        return errcode;

    bool goon = true;
    errcode = flowctl->checkFlowForExpress(&goon, lexnode, this);
    if ( finErrorKits::isErrorResult(errcode) || !goon )
         return errcode;

    this->appendExecutionError(lexnode, QString("INFO: Exit requested with a value."));
    flowctl->setType(finExecFlowControl::TP_EXIT);
    return finErrorKits::EC_SUCCESS;
}

finErrorCode
finExecMachine::instExecJumpExit(finSyntaxNode *synnode, finExecEnvironment *env, finExecFlowControl *flowctl)
{
    finLexNode *lexnode = synnode->getCommandLexNode();

    if ( synnode->getSubListCount() < 1 ) {
        return this->instExecJumpExitVoid(synnode, flowctl);
    } else {
        finSyntaxNode *basesn = synnode->getSubSyntaxNode(0);
        finLexNode *baseln = basesn->getCommandLexNode();
        if ( basesn->getType() != finSyntaxNode::TP_EXPRESS ) {
            this->appendExecutionError(baseln, QString("Exit value cannot be calculated."));
            return finErrorKits::EC_READ_ERROR;
        }

        if ( baseln->getType() == finLexNode::TP_OPERATOR &&
             baseln->getOperator() == finLexNode::OP_L_RND_BRCKT ) {
            if ( basesn->getSubListCount() < 1 )
                return this->instExecJumpExitVoid(basesn, flowctl);

            basesn = basesn->getSubSyntaxNode(0);
        }
        return this->instExecJumpExitVal(basesn, env, flowctl);
    }

    this->appendExecutionError(lexnode, QString("ERROR: Script execution reaches a wrong path."));
    return finErrorKits::EC_READ_ERROR;
}

finErrorCode finExecMachine::instExecJumpConti(finSyntaxNode *synnode, finExecFlowControl *flowctl)
{
    if ( synnode == nullptr || flowctl == nullptr )
        return finErrorKits::EC_NULL_POINTER;

    flowctl->setType(finExecFlowControl::TP_CONTINUE);
    flowctl->setFlowLexNode(synnode->getCommandLexNode());
    return finErrorKits::EC_SUCCESS;
}

finErrorCode finExecMachine::instExecJumpBreak(finSyntaxNode *synnode, finExecFlowControl *flowctl)
{
    if ( synnode == nullptr || flowctl == nullptr )
        return finErrorKits::EC_NULL_POINTER;

    flowctl->setType(finExecFlowControl::TP_BREAK);
    flowctl->setFlowLexNode(synnode->getCommandLexNode());
    return finErrorKits::EC_SUCCESS;
}

finErrorCode
finExecMachine::instExecJump(finSyntaxNode *synnode, finExecEnvironment *env, finExecFlowControl *flowctl)
{
    finLexNode *lexnode = synnode->getCommandLexNode();
    QString jumpkw = lexnode->getString();

    if ( QString::compare(jumpkw, "goto") == 0 ) {
        return this->instExecJumpGoto(synnode, flowctl);
    } else if ( QString::compare(jumpkw, "return") == 0 ) {
        return this->instExecJumpRet(synnode, env, flowctl);
    } else if ( QString::compare(jumpkw, "exit") == 0 ) {
        return this->instExecJumpExit(synnode, env, flowctl);
    } else if ( QString::compare(jumpkw, "continue") == 0 ) {
        return this->instExecJumpConti(synnode, flowctl);
    } else if ( QString::compare(jumpkw, "break") == 0 ) {
        return this->instExecJumpBreak(synnode, flowctl);
    } else {
        this->appendExecutionError(lexnode, QString("The jump statement cannot be recognized."));
        return finErrorKits::EC_NOT_FOUND;
    }
}

finErrorCode
finExecMachine::instExecProgram(finSyntaxNode *synnode, finExecEnvironment *env, finExecFlowControl *flowctl)
{
    finExecEnvironment *curenv;
    env->buildChildEnvironment(&curenv);

    finErrorCode errcode = instExecStatIn(synnode, curenv, flowctl);
    if ( finErrorKits::isErrorResult(errcode) ) {
        delete curenv;
        return errcode;
    }

    errcode = flowctl->checkFlowForProgram(NULL, synnode->getCommandLexNode(), this);
    if ( finErrorKits::isErrorResult(errcode) ) {
        delete curenv;
        return errcode;
    }

    flowctl->retVarSwitchEnv(curenv);
    delete curenv;
    return errcode;
}
