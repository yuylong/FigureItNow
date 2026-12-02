/*-
 * GNU GENERAL PUBLIC LICENSE, version 3
 * See LICENSE file for detail.
 *
 * Author: Yulong Yu
 * Copyright(c) 2015-2026 Yulong Yu. All rights reserved.
 */

/*! \file finPlotPolar.h
 *  \brief Declaration of the plotter for polar curves.
 *
 *  The plotter evaluates a named script function over a radian range, adapts the angular sampling step
 *  to the returned radius, and emits the resulting points as a finPlotDotsStream.
 */

#ifndef FINPLOTPOLAR_H
#define FINPLOTPOLAR_H

#include <QString>
#include <QList>

#include "finErrorCode.h"
#include "finExecVariable.h"
#include "finExecFlowControl.h"
#include "finExecEnvironment.h"
#include "finExecMachine.h"
#include "finFigureContainer.h"
#include "finPlotDots.h"


/*! \class finPlotPolar
 *  \brief Samples a radius function over a radian range and plots the resulting polar curve.
 *
 *  The function must return a numeric radius. The function name, radian range, radian argument index,
 *  call arguments, execution context, and target figure container must all be configured before plot()
 *  is called. The radian variable is injected into the call argument list at the configured index for
 *  each sample.
 */
class finPlotPolar
{
protected:
    QString _funcname; //!< Name of the script function that returns the radius.
    double _fromRad, _toRad; //!< Inclusive radian range, normalized so that \a _fromRad <= \a _toRad.
    int _radIdx; //!< Argument-list index at which the radian variable is injected.

    QList<finExecVariable *> *_callArgList; //!< Borrowed call arguments for the script function.
    finExecEnvironment *_environment; //!< Borrowed execution environment, not owned.
    finExecMachine *_machine; //!< Borrowed execution machine, not owned.

    finExecFlowControl *_flowctl; //!< Borrowed flow-control object used to inspect function results.
    finPlotDotsStream _stmPlot; //!< Stream plotter that buffers samples and emits polylines.

public:
    /*! \brief Constructs an empty plotter with no execution context or figure container. */
    finPlotPolar();

    /*! \brief Returns the name of the script function that returns the radius. */
    const QString &getFunctionName() const;
    /*! \brief Returns the lower bound of the radian range. */
    double getFigureFromRadian() const;
    /*! \brief Returns the upper bound of the radian range. */
    double getFigureToRadian() const;
    /*! \brief Returns the argument-list index of the radian variable. */
    int getRadianVarIndex() const;

    /*! \brief Sets the name of the script function that returns the radius. */
    void setFunctionName(const QString &funcname);
    /*! \brief Sets the radian range to sample; the endpoints are ordered automatically. */
    void setFigureRange(double rad1, double rad2);
    /*! \brief Sets the argument-list index of the radian variable.
     *  \throws finException if \a idx is negative.
     */
    void setRadianVarIndex(int idx);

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
    /*! \brief Samples the configured radius function and emits its polar curve into the figure container.
     *  \return finErrorKits::EC_SUCCESS on success, finErrorKits::EC_STATE_ERROR if the plotter is
     *          not fully configured, finErrorKits::EC_NOT_FOUND if the function does not exist, or the
     *          error reported by argument setup, function evaluation, or plotting.
     */
    finErrorCode plot();

private:
    /*! \brief Clamps \a rad to the supported angular step range. */
    double refineRadianStep(double rad) const;
    /*! \brief Returns the base angular step derived from the graph axis unit pixel size. */
    double getBaseStep() const;
    /*! \brief Builds the per-sample argument list and registers the radian variable.
     *  \param[out] varlist  Receives a copy of the call arguments with the radian variable inserted.
     *  \param[out] radvar   Receives the newly allocated radian variable.
     *  \return finErrorKits::EC_SUCCESS on success, or an error if an output pointer is \c nullptr or
     *          memory allocation fails.
     */
    finErrorCode buildFuncArgList(QList<finExecVariable *> *varlist, finExecVariable **radvar);

    /*! \brief Returns the angular step for radius \a rlen, clamped to the supported range. */
    double getRadianStep(double basestep, double rlen) const;
    /*! \brief Evaluates the radius function at \a rad and writes the Cartesian point to \a pt.
     *  \param[out] retrlen  Receives the evaluated radius when not \c nullptr.
     *  \param goon          Output that receives whether execution should continue.
     *  \return finErrorKits::EC_SUCCESS on success, or the error reported by argument validation,
     *          function execution, flow control, or return-value validation.
     */
    finErrorCode calcAPoint(double rad, finExecFunction *func, QList<finExecVariable *> *varlist,
                            finExecVariable *radvar, double *retrlen, QPointF *pt, bool *goon);
};

#endif // FINPLOTPOLAR_H
