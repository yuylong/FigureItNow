/*-
 * GNU GENERAL PUBLIC LICENSE, version 3
 * See LICENSE file for detail.
 *
 * Author: Yulong Yu
 * Copyright(c) 2015-2026 Yulong Yu. All rights reserved.
 */

/*! \file finFigureArrow.cpp
 *  \brief Implementations of line-end arrowhead geometry and rendering paths.
 *
 *  Implements arrow type conversion, UI selector population, style derivation from figure
 *  configuration, line shortening, and pixel-space generation of arrowhead paths.
 */

#include "finFigureArrow.h"

#include <qmath.h>
#include <QVariant>

#include "finFigureConfig.h"
#include "finGraphConfig.h"
#include "finFigureAlg.h"

QString finFigureArrow::getTypeName(finFigureArrowType type)
{
    switch ( type ) {
      case finFigureArrow::TP_NONE:
        return QString("none");
        break;

      case finFigureArrow::TP_TRIANGLE:
        return QString("triangle");
        break;

      case finFigureArrow::TP_CIRCLE:
        return QString("circle");
        break;

      case finFigureArrow::TP_SQUARE:
        return QString("square");
        break;

      case finFigureArrow::TP_OPEN:
        return QString("open");
        break;

      case finFigureArrow::TP_HOLLOW_TRIANGLE:
        return QString("hollow_triangle");
        break;
    }
    return QString();
}

finFigureArrowType finFigureArrow::parseTypeString(const QString &str)
{
    if ( QString::compare(str, QString("none")) == 0 )
        return finFigureArrow::TP_NONE;
    else if ( QString::compare(str, QString("triangle")) == 0 )
        return finFigureArrow::TP_TRIANGLE;
    else if ( QString::compare(str, QString("circle")) == 0 )
        return finFigureArrow::TP_CIRCLE;
    else if ( QString::compare(str, QString("square")) == 0 )
        return finFigureArrow::TP_SQUARE;
    else if ( QString::compare(str, QString("open")) == 0 )
        return finFigureArrow::TP_OPEN;
    else if ( QString::compare(str, QString("hollow_triangle")) == 0 )
        return finFigureArrow::TP_HOLLOW_TRIANGLE;
    else
        return finFigureArrow::TP_NONE;
}

finErrorCode finFigureArrow::fillTypesInComboBox(QComboBox *cmbox)
{
    if ( cmbox == nullptr )
        return finErrorKits::EC_NULL_POINTER;

    cmbox->setEditable(false);
    cmbox->addItem("none", QVariant("none"));
    cmbox->addItem("triangle", QVariant("triangle"));
    cmbox->addItem("circle", QVariant("circle"));
    cmbox->addItem("square", QVariant("square"));
    cmbox->addItem("open", QVariant("open"));
    cmbox->addItem("hollow_triangle", QVariant("hollow_triangle"));

    return finErrorKits::EC_SUCCESS;
}

finFigureArrow::finFigureArrow()
{
    this->_type = finFigureArrow::TP_NONE;
    this->_rad = M_PI / 4.0;
    this->_length = 12.0;
}

finFigureArrow::finFigureArrow(const finFigureArrow &arrow)
{
    this->_type = arrow._type;
    this->_rad = arrow._rad;
    this->_length = arrow._length;
}

finFigureArrowType finFigureArrow::getType() const
{
    return this->_type;
}

double finFigureArrow::getRadian() const
{
    if ( this->_type == finFigureArrow::TP_NONE )
        return 0.0;

    return this->_rad;
}

double finFigureArrow::getLength() const
{
    if ( this->_type == finFigureArrow::TP_NONE )
        return 0.0;

    return this->_length;
}

void finFigureArrow::setType(finFigureArrowType type)
{
    this->_type = type;
}

void finFigureArrow::setRadian(double rad)
{
    rad = rad - floor(rad / M_PI) * M_PI;
    this->_rad = rad;
}

void finFigureArrow::setLength(double length)
{
    if ( length < 0.0 )
        finThrow(finErrorKits::EC_INVALID_PARAM, "Arrow length cannot be negative.");

    this->_length = length;
}

finFigureArrow &finFigureArrow::operator = (const finFigureArrow &arrow)
{
    this->_type = arrow._type;
    this->_rad = arrow._rad;
    this->_length = arrow._length;
    return *this;
}

QPen finFigureArrow::getArrowPen(const finFigureConfig *cfg) const
{
    QPen pen = cfg->getBorderPen();
    switch ( pen.capStyle() ) {
      case Qt::FlatCap:
        pen.setColor(QColor(Qt::transparent));
        break;

      case Qt::SquareCap:
        pen.setJoinStyle(Qt::MiterJoin);
        break;

      case Qt::RoundCap:
        pen.setJoinStyle(Qt::RoundJoin);
        break;

      default:
        break;
    }
    return pen;
}

QBrush finFigureArrow::getArrowBrush(const finFigureConfig *cfg) const
{
    return cfg->getBorderPen().brush();
}

QPointF
finFigureArrow::lineShrinkPoint(const QPointF &arwpt, const QPointF &prevpt, const finFigureConfig *cfg) const
{
    if ( cfg == nullptr )
        return arwpt;

    switch ( this->_type ) {
      case finFigureArrow::TP_NONE:
        return arwpt;
        break;

      case finFigureArrow::TP_TRIANGLE:
        return this->lineShrinkPtTriangle(prevpt, arwpt, cfg);
        break;

      case finFigureArrow::TP_CIRCLE:
        return this->lineShrinkPtCircle(prevpt, arwpt, cfg);
        break;

      case finFigureArrow::TP_SQUARE:
        return this->lineShrinkPtSquare(prevpt, arwpt, cfg);
        break;

      case finFigureArrow::TP_OPEN:
        return this->lineShrinkPtOpen(prevpt, arwpt, cfg);
        break;

      case finFigureArrow::TP_HOLLOW_TRIANGLE:
        return this->lineShrinkPtHollowTriangle(prevpt, arwpt, cfg);
        break;

      default:
        return arwpt;
        break;
    }
}

void finFigureArrow::getPixelPath(QList<finFigurePath> *pathlist,
                                          const QPointF &arwpt, const QPointF &prevpt,
                                          const finFigureConfig *cfg) const
{
    if ( pathlist == nullptr || cfg == nullptr )
        finThrow(finErrorKits::EC_NULL_POINTER, "Path list or figure config is null.") ;

    switch ( this->_type ) {
      case finFigureArrow::TP_NONE:
        return;
        break;

      case finFigureArrow::TP_TRIANGLE:
        this->getPixelPathTriangle(pathlist, arwpt, prevpt, cfg);
        break;

      case finFigureArrow::TP_CIRCLE:
        this->getPixelPathCircle(pathlist, arwpt, prevpt, cfg);
        break;

      case finFigureArrow::TP_SQUARE:
        this->getPixelPathSquare(pathlist, arwpt, prevpt, cfg);
        break;

      case finFigureArrow::TP_OPEN:
        this->getPixelPathOpen(pathlist, arwpt, prevpt, cfg);
        break;

      case finFigureArrow::TP_HOLLOW_TRIANGLE:
        this->getPixelPathHollowTriangle(pathlist, arwpt, prevpt, cfg);
        break;

      default:
        finThrow(finErrorKits::EC_NON_IMPLEMENT, "Arrow type not implemented.");
        break;
    }
}

double finFigureArrow::lineShrinkLenTriangle(const finFigureConfig *cfg) const
{
    double w2 = cfg->getBorderPen().widthF() / 2.0;
    double al2 = this->_rad / 2.0;
    double l = w2 / tan(al2);
    if ( l > this->_length )
        l = this->_length;
    return l;
}

QPointF
finFigureArrow::lineShrinkPtTriangle(const QPointF &prevpt, const QPointF &arwpt, const finFigureConfig *cfg) const
{
    double linelen = finFigureAlg::pointsDistance(prevpt, arwpt);
    double shrinklen = this->lineShrinkLenTriangle(cfg);
    if ( shrinklen >= linelen )
        return prevpt;

    return finFigureAlg::movePointInside(arwpt, prevpt, shrinklen);
}

void finFigureArrow::getPixelPathTriangle(QList<finFigurePath> *pathlist,
                                                  const QPointF &arwpt, const QPointF &prevpt,
                                                  const finFigureConfig *cfg) const
{
    QPointF trft = finFigureAlg::movePointInside(arwpt, prevpt, this->_length);
    double trftlen = this->_length * tan(this->_rad / 2.0);
    QPointF trhvec = arwpt - trft;
    QPointF trftvec = finFigureAlg::getVerticalVector(trhvec, trftlen);

    QPointF trpt1 = trft + trftvec;
    QPointF trpt2 = trft - trftvec;
    QPainterPath path;
    path.moveTo(arwpt);
    path.lineTo(trpt1);
    path.lineTo(trpt2);
    path.lineTo(arwpt);

    finFigurePath figpath;
    figpath.setPen(this->getArrowPen(cfg));
    figpath.setBrush(this->getArrowBrush(cfg));
    figpath.setPath(path);
    pathlist->append(figpath);
}

double finFigureArrow::lineShrinkLenCircle(const finFigureConfig *cfg) const
{
    Q_UNUSED(cfg);

    return this->_length / 2.0;
}

QPointF
finFigureArrow::lineShrinkPtCircle(const QPointF &prevpt, const QPointF &arwpt, const finFigureConfig *cfg) const
{
    double linelen = finFigureAlg::pointsDistance(prevpt, arwpt);
    double shrinklen = this->lineShrinkLenCircle(cfg);
    if ( shrinklen >= linelen )
        return prevpt;

    return finFigureAlg::movePointInside(arwpt, prevpt, shrinklen);
}

void finFigureArrow::getPixelPathCircle(QList<finFigurePath> *pathlist,
                                        const QPointF &arwpt, const QPointF &prevpt,
                                        const finFigureConfig *cfg) const
{
    Q_UNUSED(prevpt);

    double radius = this->_length / 2.0;
    QPainterPath path;
    path.addEllipse(arwpt, radius, radius);

    finFigurePath figpath;
    figpath.setPen(this->getArrowPen(cfg));
    figpath.setBrush(this->getArrowBrush(cfg));
    figpath.setPath(path);
    pathlist->append(figpath);
}

double finFigureArrow::lineShrinkLenSquare(const finFigureConfig *cfg) const
{
    Q_UNUSED(cfg);

    return this->_length / 2.0;
}

QPointF
finFigureArrow::lineShrinkPtSquare(const QPointF &prevpt, const QPointF &arwpt, const finFigureConfig *cfg) const
{
    double linelen = finFigureAlg::pointsDistance(prevpt, arwpt);
    double shrinklen = this->lineShrinkLenSquare(cfg);
    if ( shrinklen >= linelen )
        return prevpt;

    return finFigureAlg::movePointInside(arwpt, prevpt, shrinklen);
}

void finFigureArrow::getPixelPathSquare(QList<finFigurePath> *pathlist,
                                        const QPointF &arwpt, const QPointF &prevpt,
                                        const finFigureConfig *cfg) const
{
    double half = this->_length / 2.0;
    QPointF dir(1.0, 0.0);
    double linelen = finFigureAlg::pointsDistance(prevpt, arwpt);
    if ( linelen > 0.0 )
        dir = (arwpt - prevpt) / linelen;

    QPointF halfdir = dir * half;
    QPointF halfvrt = finFigureAlg::getVerticalVector(dir, half);

    QPainterPath path;
    path.moveTo(arwpt + halfdir + halfvrt);
    path.lineTo(arwpt + halfdir - halfvrt);
    path.lineTo(arwpt - halfdir - halfvrt);
    path.lineTo(arwpt - halfdir + halfvrt);
    path.lineTo(arwpt + halfdir + halfvrt);

    finFigurePath figpath;
    figpath.setPen(this->getArrowPen(cfg));
    figpath.setBrush(this->getArrowBrush(cfg));
    figpath.setPath(path);
    pathlist->append(figpath);
}

double finFigureArrow::lineShrinkLenOpen(const finFigureConfig *cfg) const
{
    Q_UNUSED(cfg);

    return 0.0;
}

QPointF
finFigureArrow::lineShrinkPtOpen(const QPointF &prevpt, const QPointF &arwpt, const finFigureConfig *cfg) const
{
    double linelen = finFigureAlg::pointsDistance(prevpt, arwpt);
    double shrinklen = this->lineShrinkLenOpen(cfg);
    if ( shrinklen >= linelen )
        return prevpt;

    return finFigureAlg::movePointInside(arwpt, prevpt, shrinklen);
}

void finFigureArrow::getPixelPathOpen(QList<finFigurePath> *pathlist,
                                      const QPointF &arwpt, const QPointF &prevpt,
                                      const finFigureConfig *cfg) const
{
    QPointF back(1.0, 0.0);
    double linelen = finFigureAlg::pointsDistance(prevpt, arwpt);
    if ( linelen > 0.0 )
        back = (prevpt - arwpt) / linelen;

    double halfrad = this->_rad / 2.0;
    double cs = cos(halfrad);
    double sn = sin(halfrad);

    QPointF vec1(back.x() * cs - back.y() * sn, back.x() * sn + back.y() * cs);
    QPointF vec2(back.x() * cs + back.y() * sn, -back.x() * sn + back.y() * cs);
    QPointF pt1 = arwpt + vec1 * this->_length;
    QPointF pt2 = arwpt + vec2 * this->_length;

    QPainterPath path;
    path.moveTo(pt1);
    path.lineTo(arwpt);
    path.lineTo(pt2);

    finFigurePath figpath;
    figpath.setPen(this->getArrowPen(cfg));
    figpath.setBrush(Qt::NoBrush);
    figpath.setPath(path);
    pathlist->append(figpath);
}

double finFigureArrow::lineShrinkLenHollowTriangle(const finFigureConfig *cfg) const
{
    Q_UNUSED(cfg);

    // Stop the line at the triangle base so that no line is shown inside the hollow shape.
    return this->_length;
}

QPointF
finFigureArrow::lineShrinkPtHollowTriangle(const QPointF &prevpt, const QPointF &arwpt,
                                           const finFigureConfig *cfg) const
{
    double linelen = finFigureAlg::pointsDistance(prevpt, arwpt);
    double shrinklen = this->lineShrinkLenHollowTriangle(cfg);
    if ( shrinklen >= linelen )
        return prevpt;

    return finFigureAlg::movePointInside(arwpt, prevpt, shrinklen);
}

void finFigureArrow::getPixelPathHollowTriangle(QList<finFigurePath> *pathlist,
                                                const QPointF &arwpt, const QPointF &prevpt,
                                                const finFigureConfig *cfg) const
{
    QPointF trft = finFigureAlg::movePointInside(arwpt, prevpt, this->_length);
    double trftlen = this->_length * tan(this->_rad / 2.0);
    QPointF trhvec = arwpt - trft;
    QPointF trftvec = finFigureAlg::getVerticalVector(trhvec, trftlen);

    QPointF trpt1 = trft + trftvec;
    QPointF trpt2 = trft - trftvec;
    QPainterPath path;
    path.moveTo(arwpt);
    path.lineTo(trpt1);
    path.lineTo(trpt2);
    path.closeSubpath();

    finFigurePath figpath;
    figpath.setPen(this->getArrowPen(cfg));
    figpath.setBrush(Qt::NoBrush);
    figpath.setPath(path);
    pathlist->append(figpath);
}
