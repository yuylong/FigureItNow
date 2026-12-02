/*-
 * GNU GENERAL PUBLIC LICENSE, version 3
 * See LICENSE file for detail.
 *
 * Author: Yulong Yu
 * Copyright(c) 2015-2026 Yulong Yu. All rights reserved.
 */

/*! \file finPlotParametric.h
 *  \brief Declaration of the plotter for parametric curves.
 *
 *  The plotter evaluates a named script function over a parameter range, adapts the sampling step to
 *  the distance between consecutive samples, and emits the resulting points as a finPlotDotsStream.
 */

#ifndef FINPLOTPARAMETRIC_H
#define FINPLOTPARAMETRIC_H

#include <QString>
#include <QList>

#include "finErrorCode.h"
#include "finExecVariable.h"
#include "finExecFlowControl.h"
#include "finExecEnvironment.h"
#include "finExecMachine.h"
#include "finFigureContainer.h"
#include "finPlotDots.h"


/*! \class finPlotParametric
 *  \brief Samples a script function over a parameter range and plots the resulting parametric curve.
 *
 *  The function must return a numeric array whose first two elements are the x and y coordinates. The
 *  function name, parameter range, parameter argument index, call arguments, execution context, and
 *  target figure container must all be configured before plot() is called. The parameter variable is
 *  injected into the call argument list at the configured index for each sample.
 */
class finPlotParametric
{
protected:
    QString _funcname; //!< Name of the script function to evaluate.
    double _fromT, _toT; //!< Inclusive parameter range, normalized so that \a _fromT <= \a _toT.
    int _tIdx; //!< Argument-list index at which the parameter variable is injected.

    QList<finExecVariable *> *_callArgList; //!< Borrowed call arguments for the script function.
    finExecEnvironment *_environment; //!< Borrowed execution environment, not owned.
    finExecMachine *_machine; //!< Borrowed execution machine, not owned.

    finExecFlowControl *_flowctl; //!< Borrowed flow-control object used to inspect function results.
    finPlotDotsStream _stmPlot; //!< Stream plotter that buffers samples and emits polylines.

public:
    /*! \brief Constructs an empty plotter with no execution context or figure container. */
    finPlotParametric();

    /*! \brief Returns the name of the script function to evaluate. */
    const QString &getFunctionName() const;
    /*! \brief Returns the lower bound of the parameter range. */
    double getParameterFromValue() const;
    /*! \brief Returns the upper bound of the parameter range. */
    double getParameterToValue() const;
    /*! \brief Returns the argument-list index of the parameter variable. */
    int getParameterVarIndex() const;

    /*! \brief Sets the name of the script function to evaluate. */
    void setFunctionName(const QString &funcname);
    /*! \brief Sets the parameter range to sample; the endpoints are ordered automatically. */
    void setParameterValueRange(double t1, double t2);
    /*! \brief Sets the argument-list index of the parameter variable. */
    void setParameterVarIndex(int idx);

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
    /*! \brief Samples the configured function and emits its parametric curve into the figure container.
     *  \return finErrorKits::EC_SUCCESS on success, finErrorKits::EC_STATE_ERROR if the plotter is
     *          not fully configured, finErrorKits::EC_NOT_FOUND if the function does not exist, or the
     *          error reported by argument setup, function evaluation, or plotting.
     */
    finErrorCode plot();

private:
    /*! \brief Returns the base sampling step derived from the graph axis unit pixel size. */
    double getBaseStep() const;
    /*! \brief Builds the per-sample argument list and registers the parameter variable.
     *  \param[out] varlist  Receives a copy of the call arguments with the parameter variable inserted.
     *  \param[out] tvar     Receives the newly allocated parameter variable.
     *  \return finErrorKits::EC_SUCCESS on success, or an error if an output pointer is \c nullptr or
     *          memory allocation fails.
     */
    finErrorCode buildFuncArgList(QList<finExecVariable *> *varlist, finExecVariable **tvar);

    /*! \brief Returns the next sampling step from the base step, segment length, and previous step. */
    double getCurrentStep(double basestep, double detlen, double prevstep);
    /*! \brief Evaluates the function at \a t and writes its (x, y) result to \a pt.
     *  \param goon  Output that receives whether execution should continue.
     *  \return finErrorKits::EC_SUCCESS on success, or the error reported by argument validation,
     *          function execution, flow control, or return-value validation.
     */
    finErrorCode calcAPoint(double t, finExecFunction *func, QList<finExecVariable *> *varlist,
                            finExecVariable *tvar, QPointF *pt, bool *goon);

    /*! \brief Returns \c true when \a curpt is NaN and should not be appended after \a prevpt. */
    bool isDuplicatedNaN(double t, const QPointF &prevpt, const QPointF &curpt);
    /*! \brief Returns the distance between \a prevpt and \a curpt, or a large fallback for invalid points. */
    double calcDetLength(double t, const QPointF &prevpt, const QPointF &curpt);
};

#endif // FINPLOTPARAMETRIC_H
