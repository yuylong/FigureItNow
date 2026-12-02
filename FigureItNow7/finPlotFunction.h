/*-
 * GNU GENERAL PUBLIC LICENSE, version 3
 * See LICENSE file for detail.
 *
 * Author: Yulong Yu
 * Copyright(c) 2015-2026 Yulong Yu. All rights reserved.
 */

/*! \file finPlotFunction.h
 *  \brief Declaration of the plotter for functions of one independent variable.
 *
 *  The plotter evaluates a named script function over an x range, adapts the sampling step to the
 *  local slope, and emits the resulting samples as a finPlotDotsStream.
 */

#ifndef FINPLOTFUNCTION_H
#define FINPLOTFUNCTION_H

#include <QString>
#include <QList>

#include "finErrorCode.h"
#include "finExecVariable.h"
#include "finExecFlowControl.h"
#include "finExecEnvironment.h"
#include "finExecMachine.h"
#include "finFigureContainer.h"
#include "finPlotDots.h"


/*! \class finPlotFunction
 *  \brief Samples a script function over an x range and plots it as a continuous curve.
 *
 *  The function name, x range, independent-variable argument index, call arguments, execution context,
 *  and target figure container must all be configured before plot() is called. The independent variable
 *  is injected into the call argument list at the configured index for each sample.
 */
class finPlotFunction
{
protected:
    QString _funcname; //!< Name of the script function to evaluate.
    double _fromX, _toX; //!< Inclusive x range to sample, normalized so that \a _fromX <= \a _toX.
    int _xidx; //!< Argument-list index at which the independent variable is injected.

    QList<finExecVariable *> *_callArgList; //!< Borrowed call arguments for the script function.
    finExecEnvironment *_environment; //!< Borrowed execution environment, not owned.
    finExecMachine *_machine; //!< Borrowed execution machine, not owned.

    finExecFlowControl *_flowctl; //!< Borrowed flow-control object used to inspect function results.
    finPlotDotsStream _stmPlot; //!< Stream plotter that buffers samples and emits polylines.

public:
    /*! \brief Constructs an empty plotter with no execution context or figure container. */
    finPlotFunction();

    /*! \brief Returns the name of the script function to evaluate. */
    const QString &getFunctionName() const;
    /*! \brief Returns the lower bound of the x range. */
    double getFigureFromPosition() const;
    /*! \brief Returns the upper bound of the x range. */
    double getFigureToPosition() const;
    /*! \brief Returns the argument-list index of the independent variable. */
    int getIndependentVarIndex() const;

    /*! \brief Sets the name of the script function to evaluate. */
    void setFunctionName(const QString &funcname);
    /*! \brief Sets the x range to sample; the endpoints are ordered automatically. */
    void setFigureRange(double x1, double x2);
    /*! \brief Sets the argument-list index of the independent variable.
     *  \throws finException if \a idx is negative.
     */
    void setIndependentVarIndex(int idx);

    /*! \brief Returns the borrowed call argument list, or \c nullptr if none has been set. */
    QList<finExecVariable *> *getCallArgList() const;
    /*! \brief Returns the borrowed execution environment, or \c nullptr if none has been set. */
    finExecEnvironment *getEnvironment() const;
    /*! \brief Returns the borrowed execution machine, or \c nullptr if none has been set. */
    finExecMachine *getMachine() const;
    /*! \brief Returns the borrowed flow-control object, or \c nullptr if none has been set. */
    finExecFlowControl *getFlowControl() const;
    /*! \brief Returns the target figure container, or \c nullptr if none has been set. */
    finFigureContainer *getFigureContainer() const;

    /*! \brief Sets the borrowed call argument list used for every function evaluation. */
    void setCallArgList(QList<finExecVariable *> *arglist);
    /*! \brief Sets the borrowed execution environment used for function evaluation. */
    void setEnvironment(finExecEnvironment *env);
    /*! \brief Sets the borrowed execution machine used for function evaluation. */
    void setMachine(finExecMachine *machine);
    /*! \brief Sets the borrowed flow-control object used to inspect function results. */
    void setFlowControl(finExecFlowControl *flowctl);
    /*! \brief Sets the target figure container that receives the generated polylines. */
    void setFigureContainer(finFigureContainer *figcontainer);

    /*! \brief Returns \c true when all state required by plot() has been configured. */
    bool checkValid() const;
    /*! \brief Samples the configured function and emits its curve into the figure container.
     *  \return finErrorKits::EC_SUCCESS on success, finErrorKits::EC_STATE_ERROR if the plotter is
     *          not fully configured, finErrorKits::EC_NOT_FOUND if the function does not exist, or the
     *          error reported by function evaluation or plotting.
     */
    finErrorCode plot();

private:
    /*! \brief Returns the base sampling step derived from the graph axis unit pixel size. */
    double getBaseStep() const;
    /*! \brief Builds the per-sample argument list and registers the independent variable.
     *  \param[out] varlist  Receives a copy of the call arguments with the independent variable inserted.
     *  \param[out] xvar     Receives the newly allocated independent variable.
     *  \throws finException if either output pointer is \c nullptr or allocation fails.
     */
    void buildFuncArgList(QList<finExecVariable *> *varlist, finExecVariable **xvar);

    /*! \brief Returns the minimum sampling step used when the slope cannot be measured. */
    double getCurrentStepWoRad(double basestep) const;
    /*! \brief Returns the sampling step for a segment with direction \a rad. */
    double getCurrentStep(double rad, double basestep) const;
    /*! \brief Evaluates the function at \a x and writes the resulting point to \a pt.
     *  \param goon  Output that receives whether execution should continue.
     *  \return finErrorKits::EC_SUCCESS on success, or the error reported by argument validation,
     *          function execution, flow control, or return-value validation.
     */
    finErrorCode calcAPoint(double x, finExecFunction *func, QList<finExecVariable *> *varlist,
                            finExecVariable *xvar, QPointF *pt, bool *goon);
};

#endif // FINPLOTFUNCTION_H
