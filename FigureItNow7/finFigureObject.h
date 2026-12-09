/*-
 * GNU GENERAL PUBLIC LICENSE, version 3
 * See LICENSE file for detail.
 *
 * Author: Yulong Yu, Dec 31st, 2016
 * Copyright(c) 2015-2026 Yulong Yu. All rights reserved.
 */

/*! \file finFigureObject.h
 *  \brief Declarations of drawable FIN figure objects.
 *
 *  Defines the base figure contract and two- and three-dimensional primitives that turn mathematical
 *  geometry into finFigurePath instances using a finGraphConfig coordinate transformation.
 */

#ifndef FINFIGUREOBJECT_H
#define FINFIGUREOBJECT_H

#include <QString>
#include <QList>
#include <QPointF>
#include <QSizeF>
#include <QPainterPath>

#include "finErrorCode.h"
#include "finFigureConfig.h"
#include "finFigurePoint3D.h"
#include "finFigurePath.h"
#include "finGraphConfig.h"


/*! \class finFigureObject
 *  \brief Abstract base class for a drawable FIN figure primitive.
 *
 *  Derived classes retain their geometry in mathematical coordinates and generate styled pixel-space
 *  paths for the graph panel. Every figure object owns an independent finFigureConfig.
 */
class finFigureObject
{
public:
    /*! \enum finFigureObject::Type
     *  \brief Kinds of figure primitives supported by the rendering layer.
     */
    enum Type {
        TP_DUMMY,     //!< Placeholder base-object type.
        TP_DOT,       //!< A two-dimensional point marker.
        TP_LINE,      //!< A two-dimensional line segment.
        TP_POLYLINE,  //!< An open sequence of connected line segments.
        TP_RECT,      //!< A rotated rectangle.
        TP_POLYGON,   //!< A closed polygon.
        TP_ELLIPSE,   //!< A rotated ellipse.
        TP_TEXT,      //!< A text glyph path.
        TP_IMAGE,     //!< A transformed raster image.
        TP_AXIS,      //!< A pair of coordinate axes with ticks and titles.
        TP_LINE3D,    //!< A three-dimensional line segment.
        TP_MAX        //!< Sentinel marking the end of the enum.
    };

protected:
    Type _type;               //!< Concrete figure primitive type.
    finFigureConfig _figCfg;  //!< Drawing and text styles owned by this figure.

public:
    /*! \brief Constructs a dummy base figure object. */
    finFigureObject();
    /*! \brief Destroys the figure object through its polymorphic interface. */
    virtual ~finFigureObject();

    /*! \brief Returns whether this figure uses three-dimensional coordinates. */
    virtual bool is3DFigure() const;

    /*! \brief Returns the concrete primitive type. */
    Type getFigureType() const;
    /*! \brief Returns this figure's immutable drawing configuration. */
    const finFigureConfig *getFigureConfig() const;
    /*! \brief Returns this figure's mutable drawing configuration. */
    finFigureConfig *getFigureConfig();

    /*! \brief Appends styled pixel-space paths representing this figure to \a pathlist. */
    virtual finErrorCode getPixelFigurePath(QList<finFigurePath> *pathlist, finGraphConfig *cfg) const;
    /*! \brief Writes a diagnostic representation of the figure to standard output. */
    virtual void dump() const;
};

typedef finFigureObject::Type finFigureObjectType;

/*! \class finFigureObjectDot
 *  \brief A styled two-dimensional point marker.
 */
class finFigureObjectDot : public finFigureObject
{
protected:
    QPointF _point;  //!< Point location in mathematical coordinates.

public:
    /*! \brief Constructs a point marker at the origin. */
    finFigureObjectDot();
    /*! \brief Destroys the point marker. */
    virtual ~finFigureObjectDot();

    /*! \brief Returns \c false because the marker uses two-dimensional coordinates. */
    virtual bool is3DFigure() const;

    /*! \brief Returns the marker location. */
    QPointF getPoint() const;

    /*! \brief Sets the marker location. */
    void setPoint(const QPointF &qpt);
    /*! \brief Sets the marker location from coordinates. */
    void setPoint(double ptx, double pty);

    /*! \brief Appends the styled pixel-space path of the marker to \a pathlist. */
    virtual finErrorCode getPixelFigurePath(QList<finFigurePath> *pathlist, finGraphConfig *cfg) const;
    /*! \brief Writes a diagnostic representation of the marker to standard output. */
    virtual void dump() const;
};

/*! \class finFigureObjectLine
 *  \brief A two-dimensional line segment with optional end arrowheads.
 */
class finFigureObjectLine : public finFigureObject
{
protected:
    QPointF _pt1, _pt2;  //!< Start and end locations in mathematical coordinates.
    bool _ignoreArrow;   //!< Whether configured endpoint arrows are suppressed.

public:
    /*! \brief Constructs a line segment degenerate at the origin. */
    finFigureObjectLine();
    /*! \brief Destroys the line segment. */
    virtual ~finFigureObjectLine();

    /*! \brief Returns \c false because the segment uses two-dimensional coordinates. */
    virtual bool is3DFigure() const;

    /*! \brief Returns the start point. */
    QPointF getPoint1() const;
    /*! \brief Returns the end point. */
    QPointF getPoint2() const;

    /*! \brief Sets the start point. */
    void setPoint1(const QPointF &qpt);
    /*! \brief Sets the start point from coordinates. */
    void setPoint1(double ptx, double pty);
    /*! \brief Sets the end point. */
    void setPoint2(const QPointF &qpt);
    /*! \brief Sets the end point from coordinates. */
    void setPoint2(double ptx, double pty);

    /*! \brief Returns whether configured endpoint arrows are suppressed. */
    bool isArrowIgnored() const;
    /*! \brief Enables or disables endpoint arrow rendering. */
    void setIgnoreArrow(bool blval);

    /*! \brief Appends the styled pixel-space path of the segment to \a pathlist. */
    virtual finErrorCode getPixelFigurePath(QList<finFigurePath> *pathlist, finGraphConfig *cfg) const;
    /*! \brief Writes a diagnostic representation of the segment to standard output. */
    virtual void dump() const;
};

/*! \class finFigureObjectPolyline
 *  \brief An open sequence of two-dimensional segments with optional endpoint arrows.
 */
class finFigureObjectPolyline : public finFigureObject
{
protected:
    QList<QPointF> _ptList;  //!< Vertices in mathematical coordinate order.
    bool _ignoreArrow;       //!< Whether configured endpoint arrows are suppressed.

public:
    /*! \brief Constructs an empty polyline. */
    finFigureObjectPolyline();
    /*! \brief Destroys the polyline. */
    virtual ~finFigureObjectPolyline();

    /*! \brief Returns \c false because the polyline uses two-dimensional coordinates. */
    virtual bool is3DFigure() const;

    /*! \brief Returns the number of vertices. */
    int getPointCount() const;
    /*! \brief Returns the vertex at \a idx. */
    QPointF getPointAt(int idx) const;

    /*! \brief Appends one vertex. */
    void appendPoint(const QPointF &pt);
    /*! \brief Appends one vertex from coordinates. */
    void appendPoint(double ptx, double pty);
    /*! \brief Appends all vertices in \a ptlist. */
    void appendPoints(const QList<QPointF> &ptlist);
    /*! \brief Removes the vertex at \a idx. */
    void removePointAt(int idx);

    /*! \brief Returns whether configured endpoint arrows are suppressed. */
    bool isArrowIgnored() const;
    /*! \brief Enables or disables endpoint arrow rendering. */
    void setIgnoreArrow(bool blval);

    /*! \brief Appends the styled pixel-space paths of the segments to \a pathlist. */
    virtual finErrorCode getPixelFigurePath(QList<finFigurePath> *pathlist, finGraphConfig *cfg) const;
    /*! \brief Writes a diagnostic representation of the polyline to standard output. */
    virtual void dump() const;

private:
    /*! \brief Transforms all mathematical vertices into pixel coordinates. */
    QList<QPointF> getTransformedPointList(finGraphConfig *cfg) const;
};

/*! \class finFigureObjectRect
 *  \brief A rectangle defined by its center, dimensions, and rotation.
 */
class finFigureObjectRect : public finFigureObject
{
protected:
    QPointF _center;         //!< Rectangle center in mathematical coordinates.
    QSizeF _size;            //!< Unrotated width and height.
    double _radian;          //!< Rotation angle in radians.
    double _sinrad, _cosrad; //!< Cached trigonometric values for corner calculations.

public:
    /*! \brief Constructs a rectangle with no size at the origin. */
    finFigureObjectRect();
    /*! \brief Destroys the rectangle. */
    virtual ~finFigureObjectRect();

    /*! \brief Returns \c false because the rectangle uses two-dimensional coordinates. */
    virtual bool is3DFigure() const;

    /*! \brief Returns the rectangle center. */
    QPointF getCenterPoint() const;
    /*! \brief Returns the unrotated size. */
    QSizeF getSize() const;
    /*! \brief Returns the rotation angle in radians. */
    double getRadian() const;
    /*! \brief Returns the upper-left corner after rotation. */
    QPointF getUpperLeftPoint() const;
    /*! \brief Returns the upper-right corner after rotation. */
    QPointF getUpperRightPoint() const;
    /*! \brief Returns the lower-left corner after rotation. */
    QPointF getLowerLeftPoint() const;
    /*! \brief Returns the lower-right corner after rotation. */
    QPointF getLowerRightPoint() const;

    /*! \brief Sets the center. */
    void setCenterPoint(const QPointF &ctrpt);
    /*! \brief Sets the center from coordinates. */
    void setCenterPoint(double cx, double cy);
    /*! \brief Sets the unrotated size. */
    void setSize(const QSizeF &size);
    /*! \brief Sets the unrotated size from width and height. */
    void setSize(double width, double height);
    /*!
     *  \brief Sets the rotation angle.
     *
     *  The angle is normalized into the range (-90, 90] degrees before being stored, and the cached
     *  trigonometric values are refreshed.
     *
     *  \param rad  Rotation angle in radians.
     */
    void setRadian(double rad);

    /*! \brief Returns the closed, rotated rectangle polygon. */
    QPolygonF getPolygonInstance() const;

    /*! \brief Appends the styled pixel-space path of the rectangle to \a pathlist. */
    virtual finErrorCode getPixelFigurePath(QList<finFigurePath> *pathlist, finGraphConfig *cfg) const;
    /*! \brief Writes a diagnostic representation of the rectangle to standard output. */
    virtual void dump() const;
};

/*! \class finFigureObjectPolygon
 *  \brief A closed two-dimensional polygon with a configurable border and fill.
 */
class finFigureObjectPolygon : public finFigureObject
{
protected:
    QList<QPointF> _ptList;  //!< Polygon vertices in mathematical coordinate order.

public:
    /*! \brief Constructs an empty polygon. */
    finFigureObjectPolygon();
    /*! \brief Destroys the polygon. */
    virtual ~finFigureObjectPolygon();

    /*! \brief Returns \c false because the polygon uses two-dimensional coordinates. */
    virtual bool is3DFigure() const;

    /*! \brief Returns the number of vertices. */
    int getPointCount() const;
    /*! \brief Returns the vertex at \a idx. */
    QPointF getPointAt(int idx) const;

    /*! \brief Appends one vertex. */
    void appendPoint(const QPointF &pt);
    /*! \brief Appends one vertex from coordinates. */
    void appendPoint(double ptx, double pty);
    /*! \brief Appends all vertices in \a ptlist. */
    void appendPoints(const QList<QPointF> &ptlist);
    /*! \brief Removes the vertex at \a idx. */
    void removePointAt(int idx);

    /*! \brief Returns the vertex list as a closed QPolygonF. */
    QPolygonF getPolygonInstance() const;

    /*! \brief Appends the styled pixel-space path of the polygon to \a pathlist. */
    virtual finErrorCode getPixelFigurePath(QList<finFigurePath> *pathlist, finGraphConfig *cfg) const;
    /*! \brief Writes a diagnostic representation of the polygon to standard output. */
    virtual void dump() const;
};

/*! \class finFigureObjectEllipse
 *  \brief An ellipse defined by its center, radii, and rotation.
 */
class finFigureObjectEllipse : public finFigureObject
{
protected:
    QPointF _center;         //!< Ellipse center in mathematical coordinates.
    double _longR, _shortR;  //!< Horizontal and vertical radii before rotation.
    double _radian;          //!< Rotation angle in radians.
    double _sinrad, _cosrad; //!< Cached trigonometric values for point calculations.

public:
    /*! \brief Constructs an ellipse with no size at the origin. */
    finFigureObjectEllipse();
    /*! \brief Destroys the ellipse. */
    virtual ~finFigureObjectEllipse();

    /*! \brief Returns \c false because the ellipse uses two-dimensional coordinates. */
    virtual bool is3DFigure() const;

    /*! \brief Returns the ellipse center. */
    QPointF getCenterPoint() const;
    /*! \brief Returns the radius along the unrotated horizontal axis. */
    double getLongRadius() const;
    /*! \brief Returns the radius along the unrotated vertical axis. */
    double getShortRadius() const;
    /*! \brief Returns the rotation angle in radians. */
    double getRadian() const;

    /*! \brief Sets the center. */
    void setCenterPoint(const QPointF &ctrpt);
    /*! \brief Sets the center from coordinates. */
    void setCenterPoint(double cx, double cy);
    /*! \brief Sets the radius along the unrotated horizontal axis. */
    void setLongRadius(double lr);
    /*! \brief Sets the radius along the unrotated vertical axis. */
    void setShortRadius(double sr);
    /*!
     *  \brief Sets the rotation angle.
     *
     *  The angle is normalized into the range (-90, 90] degrees before being stored, and the cached
     *  trigonometric values are refreshed.
     *
     *  \param rad  Rotation angle in radians.
     */
    void setRadian(double rad);

    /*! \brief Returns the point on the rotated ellipse at parameter angle \a rad. */
    QPointF getEllipsePointAtRad(double rad) const;

    /*! \brief Appends the styled pixel-space path of the ellipse to \a pathlist. */
    virtual finErrorCode getPixelFigurePath(QList<finFigurePath> *pathlist, finGraphConfig *cfg) const;
    /*! \brief Writes a diagnostic representation of the ellipse to standard output. */
    virtual void dump() const;
};

/*! \class finFigureObjectText
 *  \brief A rotated and aligned text figure anchored at a mathematical point.
 *
 *  Pinned text scales with the mathematical coordinate system; unpinned text keeps its pixel size.
 */
class finFigureObjectText : public finFigureObject
{
protected:
    QPointF _basePtr;        //!< Alignment anchor in mathematical coordinates.
    int _flag;               //!< Qt alignment flags for the text bounding rectangle.
    double _scale;           //!< Text scale factor.
    double _rad;             //!< Text rotation angle in radians.
    double _sinrad, _cosrad; //!< Cached trigonometric rotation values.

    QString _text;           //!< Text content to render.
    bool _isPinned;          //!< Whether text scales with the mathematical coordinate system.

public:
    /*! \brief Constructs empty, unpinned text with default scale and alignment. */
    finFigureObjectText();
    /*! \brief Destroys the text figure. */
    virtual ~finFigureObjectText();

    /*! \brief Returns \c false because the text anchor uses two-dimensional coordinates. */
    virtual bool is3DFigure() const;

    /*! \brief Returns the alignment anchor. */
    QPointF getBasePoint() const;
    /*! \brief Returns the Qt alignment flags of the text bounds. */
    int getFontMetricFlags() const;
    /*! \brief Returns the text scale factor. */
    double getScale() const;
    /*! \brief Returns the rotation angle in radians. */
    double getRadian() const;
    /*! \brief Returns the text content. */
    QString getText() const;
    /*! \brief Returns whether the text scales with mathematical coordinates. */
    bool isPinned() const;

    /*!
     *  \brief Sets the alignment anchor.
     *  \param pt  New anchor in mathematical coordinates.
     *  \return \ref finErrorKits::EC_SUCCESS on success.
     */
    finErrorCode setBasePoint(const QPointF &pt);
    /*!
     *  \brief Sets the alignment anchor from coordinates.
     *  \param ptx  Horizontal anchor coordinate.
     *  \param pty  Vertical anchor coordinate.
     *  \return \ref finErrorKits::EC_SUCCESS on success.
     */
    finErrorCode setBasePoint(double ptx, double pty);
    /*!
     *  \brief Sets the Qt alignment flags of the text bounds.
     *  \param flag  Alignment flags to apply.
     *  \return \ref finErrorKits::EC_SUCCESS.
     */
    finErrorCode setFontMetricFlags(int flag);
    /*!
     *  \brief Sets the text scale factor.
     *  \param scale  Scale factor to apply.
     *  \return \ref finErrorKits::EC_SUCCESS.
     */
    finErrorCode setScale(double scale);
    /*!
     *  \brief Sets the rotation angle.
     *
     *  The angle is normalized into the range (-180, 180] degrees before being stored, and the cached
     *  trigonometric values are refreshed.
     *
     *  \param rad  Rotation angle in radians.
     *  \return \ref finErrorKits::EC_SUCCESS.
     */
    finErrorCode setRadian(double rad);
    /*!
     *  \brief Sets the text content.
     *  \param text  Text to render.
     *  \return \ref finErrorKits::EC_SUCCESS on success.
     */
    finErrorCode setText(const QString &text);
    /*!
     *  \brief Sets whether the text scales with mathematical coordinates.
     *  \param pinned  \c true to pin the text to the coordinate system.
     *  \return \ref finErrorKits::EC_SUCCESS on success.
     */
    finErrorCode setIsPinned(bool pinned);

    /*! \brief Returns the styled text bounds including configured margins. */
    QRectF getBoundingRect() const;
    /*! \brief Returns the text converted to a pixel-space painter path. */
    QPainterPath getPixelTextPath(finGraphConfig *cfg) const;

    /*! \brief Appends the styled pixel-space path of the text to \a pathlist. */
    virtual finErrorCode getPixelFigurePath(QList<finFigurePath> *pathlist, finGraphConfig *cfg) const;
    /*! \brief Writes a diagnostic representation of the text to standard output. */
    virtual void dump() const;

private:
    /*! \brief Calculates the offset that applies the selected text alignment. */
    QPointF getBasePointOffset(const QRectF &boundrect) const;
    /*! \brief Builds the path for text pinned to mathematical coordinates. */
    QPainterPath getPinnedPixelTextPath(finGraphConfig *cfg) const;
    /*! \brief Builds the path for text with a fixed pixel size. */
    QPainterPath getUnpinnedPixelTextPath(finGraphConfig *cfg) const;
};

/*! \class finFigureObjectImage
 *  \brief A raster image positioned, scaled, rotated, and aligned on the graph.
 */
class finFigureObjectImage : public finFigureObject
{
protected:
    QPointF _basePtr;          //!< Alignment anchor in mathematical coordinates.
    int _flag;                 //!< Qt alignment flags for the image.
    double _scaleX, _scaleY;   //!< Horizontal and vertical scale factors.
    double _rad;               //!< Rotation angle in radians.
    double _sinrad, _cosrad;   //!< Cached trigonometric rotation values.

    QImage _img;               //!< Source raster image.
    bool _isPinned;            //!< Whether image scales with mathematical coordinates.

public:
    /*! \brief Constructs an empty, unpinned image with default scale and alignment. */
    finFigureObjectImage();
    /*! \brief Destroys the image figure. */
    virtual ~finFigureObjectImage();

    /*! \brief Returns \c false because the image anchor uses two-dimensional coordinates. */
    virtual bool is3DFigure() const;

    /*! \brief Returns the alignment anchor. */
    QPointF getBasePoint() const;
    /*! \brief Returns the Qt alignment flags of the image. */
    int getAlignFlags() const;
    /*! \brief Returns the horizontal scale factor. */
    double getScaleX() const;
    /*! \brief Returns the vertical scale factor. */
    double getScaleY() const;
    /*! \brief Returns the rotation angle in radians. */
    double getRadian() const;
    /*! \brief Returns the source raster image. */
    QImage getImage() const;
    /*! \brief Returns whether the image scales with mathematical coordinates. */
    bool isPinned() const;

    /*!
     *  \brief Sets the alignment anchor.
     *  \param pt  New anchor in mathematical coordinates.
     *  \return \ref finErrorKits::EC_SUCCESS.
     */
    finErrorCode setBasePoint(const QPointF &pt);
    /*!
     *  \brief Sets the alignment anchor from coordinates.
     *  \param ptx  Horizontal anchor coordinate.
     *  \param pty  Vertical anchor coordinate.
     *  \return \ref finErrorKits::EC_SUCCESS.
     */
    finErrorCode setBasePoint(double ptx, double pty);
    /*!
     *  \brief Sets the Qt alignment flags of the image.
     *  \param flag  Alignment flags to apply.
     *  \return \ref finErrorKits::EC_SUCCESS.
     */
    finErrorCode setAlignFlags(int flag);
    /*!
     *  \brief Sets the horizontal scale factor.
     *  \param scale  Horizontal scale factor to apply.
     *  \return \ref finErrorKits::EC_SUCCESS.
     */
    finErrorCode setScaleX(double scale);
    /*!
     *  \brief Sets the vertical scale factor.
     *  \param scale  Vertical scale factor to apply.
     *  \return \ref finErrorKits::EC_SUCCESS.
     */
    finErrorCode setScaleY(double scale);
    /*!
     *  \brief Sets the rotation angle.
     *
     *  The angle is normalized into the range (-180, 180] degrees before being stored, and the cached
     *  trigonometric values are refreshed.
     *
     *  \param rad  Rotation angle in radians.
     *  \return \ref finErrorKits::EC_SUCCESS.
     */
    finErrorCode setRadian(double rad);
    /*!
     *  \brief Sets the source raster image.
     *  \param image  Image to render.
     *  \return \ref finErrorKits::EC_SUCCESS.
     */
    finErrorCode setImage(const QImage &image);
    /*!
     *  \brief Sets whether the image scales with mathematical coordinates.
     *  \param pinned  \c true to pin the image to the coordinate system.
     *  \return \ref finErrorKits::EC_SUCCESS.
     */
    finErrorCode setIsPinned(bool pinned);

    /*! \brief Returns the untransformed source image rectangle. */
    QRectF getBoundingRect() const;

    /*! \brief Appends the styled pixel-space path of the image to \a pathlist. */
    virtual finErrorCode getPixelFigurePath(QList<finFigurePath> *pathlist, finGraphConfig *cfg) const;
    /*! \brief Writes a diagnostic representation of the image to standard output. */
    virtual void dump() const;

private:
    /*! \brief Builds the coordinate-space scale and rotation transform around the base point. */
    QTransform getParameterTransformMatrix() const;
    /*! \brief Appends a fixed-pixel-size transformed image path. */
    finErrorCode getUnpinnedPixelFigurePath(QList<finFigurePath> *pathlist, finGraphConfig *cfg) const;
    /*! \brief Appends an image path transformed with the mathematical coordinate system. */
    finErrorCode getPinnedPixelFigurePath(QList<finFigurePath> *pathlist, finGraphConfig *cfg) const;
};

/*! \class finFigureObjectAxis
 *  \brief A coordinate-axis figure with optional explicit ranges, ticks, and titles.
 */
class finFigureObjectAxis : public finFigureObject
{
protected:
    double _minX, _maxX, _minY, _maxY;  //!< Optional explicit visible ranges for both axes.
    double _stepX, _stepY;               //!< Optional tick steps; non-positive requests automatic values.
    QString _titleX, _titleY;            //!< Labels rendered near the axis endpoints.

    static double _defMinX, _defMaxX, _defMinY, _defMaxY; //!< Fallback ranges used when no panel is available.

public:
    /*! \brief Constructs an axis pair with automatic ranges, steps, and empty titles. */
    finFigureObjectAxis();
    /*! \brief Destroys the axis figure. */
    virtual ~finFigureObjectAxis();

    /*! \brief Returns \c false because the axes are drawn on the two-dimensional panel. */
    virtual bool is3DFigure() const;

    /*! \brief Returns the minimum x value of the visible range. */
    double getRangeMinX() const;
    /*! \brief Returns the maximum x value of the visible range. */
    double getRangeMaxX() const;
    /*! \brief Returns the minimum y value of the visible range. */
    double getRangeMinY() const;
    /*! \brief Returns the maximum y value of the visible range. */
    double getRangeMaxY() const;
    /*! \brief Returns whether the x range is chosen automatically. */
    bool isAutoRangeX() const;
    /*! \brief Returns whether the y range is chosen automatically. */
    bool isAutoRangeY() const;

    /*! \brief Returns the configured x tick step; a non-positive value means automatic. */
    double getStepX() const;
    /*! \brief Returns the configured y tick step; a non-positive value means automatic. */
    double getStepY() const;
    /*! \brief Returns whether the x tick step is chosen automatically. */
    bool isAutoStepX() const;
    /*! \brief Returns whether the y tick step is chosen automatically. */
    bool isAutoStepY() const;

    /*! \brief Returns the title rendered near the x axis. */
    QString getTitleX() const;
    /*! \brief Returns the title rendered near the y axis. */
    QString getTitleY() const;

    /*! \brief Restores automatic range selection for the x axis. */
    finErrorCode setAutoRangeX();
    /*!
     *  \brief Sets an explicit visible range for the x axis.
     *  \param minx  Minimum x value.
     *  \param maxx  Maximum x value.
     *  \return \ref finErrorKits::EC_SUCCESS.
     */
    finErrorCode setRangeX(double minx, double maxx);
    /*! \brief Restores automatic range selection for the y axis. */
    finErrorCode setAutoRangeY();
    /*!
     *  \brief Sets an explicit visible range for the y axis.
     *  \param miny  Minimum y value.
     *  \param maxy  Maximum y value.
     *  \return \ref finErrorKits::EC_SUCCESS.
     */
    finErrorCode setRangeY(double miny, double maxy);

    /*! \brief Restores automatic tick step selection for the x axis. */
    finErrorCode setAutoStepX();
    /*!
     *  \brief Sets an explicit x tick step.
     *  \param step  Tick step in script units; non-positive values select automatic steps.
     *  \return \ref finErrorKits::EC_SUCCESS.
     */
    finErrorCode setStepX(double step);
    /*! \brief Restores automatic tick step selection for the y axis. */
    finErrorCode setAutoStepY();
    /*!
     *  \brief Sets an explicit y tick step.
     *  \param step  Tick step in script units; non-positive values select automatic steps.
     *  \return \ref finErrorKits::EC_SUCCESS.
     */
    finErrorCode setStepY(double step);

    /*!
     *  \brief Sets the title rendered near the x axis.
     *  \param title  Title text; an empty string hides the title.
     *  \return \ref finErrorKits::EC_SUCCESS.
     */
    finErrorCode setTitleX(const QString &title);
    /*!
     *  \brief Sets the title rendered near the y axis.
     *  \param title  Title text; an empty string hides the title.
     *  \return \ref finErrorKits::EC_SUCCESS.
     */
    finErrorCode setTitleY(const QString &title);

    /*! \brief Appends the styled pixel-space paths of the axes, ticks, and titles to \a pathlist. */
    virtual finErrorCode getPixelFigurePath(QList<finFigurePath> *pathlist, finGraphConfig *cfg) const;
    /*! \brief Writes a diagnostic representation of the axes to standard output. */
    virtual void dump() const;

private:
    /*! \brief Returns the fallback mathematical range used when panel geometry is unavailable. */
    static QRectF getDefaultRangeRect();

    /*!
     *  \brief Returns the second smallest value in \a ary.
     *  \param ary  Value array to scan. Must not be \c nullptr.
     *  \param cnt  Number of values in \a ary.
     *  \return Second smallest value, used as a stable lower boundary.
     */
    double getSecondMinNum(double *ary, int cnt) const;
    /*!
     *  \brief Returns the second largest value in \a ary.
     *  \param ary  Value array to scan. Must not be \c nullptr.
     *  \param cnt  Number of values in \a ary.
     *  \return Second largest value, used as a stable upper boundary.
     */
    double getSecondMaxNum(double *ary, int cnt) const;
    /*!
     *  \brief Returns the mathematical rectangle spanned by the visible panel corners.
     *  \param panelrect  Pixel-space panel corners.
     *  \return Mathematical bounding rectangle of the visible panel.
     */
    QRectF getCrossPointRange(const QList<QPointF> &panelrect) const;
    /*!
     *  \brief Returns the preferred crossing position of one axis inside its visible range.
     *  \param minnum  Minimum value of the axis range.
     *  \param maxnum  Maximum value of the axis range.
     *  \return Crossing position of the perpendicular axis.
     */
    double getGivenAxisCrossPosition(double minnum, double maxnum) const;
    /*!
     *  \brief Returns the mathematical point where the two axes cross.
     *  \param panelrect  Pixel-space panel corners.
     *  \return Crossing point in mathematical coordinates.
     */
    QPointF getAxisCrossPoint(const QList<QPointF> &panelrect) const;
    /*!
     *  \brief Returns the mathematical rectangle the axes are drawn inside.
     *  \param panelrect  Pixel-space panel corners.
     *  \param crosspt  Mathematical axis crossing point.
     *  \return Drawing range for the axes and their ticks.
     */
    QRectF getAxisDrawRange(const QList<QPointF> &panelrect, const QPointF &crosspt) const;

    /*!
     *  \brief Chooses the tick step for one axis.
     *  \param isx  \c true to compute the x axis step, \c false for the y axis.
     *  \param crosspt  Mathematical axis crossing point.
     *  \param cfg  Graph configuration providing the pixel scale.
     *  \return Tick step in script units.
     */
    double getTickStep(bool isx, const QPointF &crosspt, finGraphConfig *cfg) const;
    /*!
     *  \brief Converts one tick step into a pixel-space vector.
     *  \param steppt  Tick step in mathematical coordinates.
     *  \param crosspt  Mathematical axis crossing point.
     *  \param cfg  Graph configuration providing the pixel scale.
     *  \return Tick step expressed in pixel coordinates.
     */
    QPointF getStepPixelVector(const QPointF &steppt, const QPointF &crosspt, finGraphConfig *cfg) const;
    /*!
     *  \brief Builds one tick mark from a step vector and a tick length.
     *  \param steppixvec  Step vector in pixel coordinates.
     *  \param ticksize  Tick length in pixels.
     *  \return Tick mark vector in pixel coordinates.
     */
    QPointF getTickPixelVector(const QPointF &steppixvec, double ticksize) const;
    /*!
     *  \brief Builds one tick mark using the default tick length.
     *  \param steppixvec  Step vector in pixel coordinates.
     *  \return Tick mark vector in pixel coordinates.
     */
    QPointF getTickPixelVector(const QPointF &steppixvec) const;
    /*!
     *  \brief Returns the angle of a pixel-space step vector.
     *  \param steppixvec  Step vector in pixel coordinates.
     *  \return Vector angle in radians, used to orient tick labels.
     */
    double getAxisPixelRadian(const QPointF &steppixvec) const;
    /*!
     *  \brief Configures a text figure as a tick label.
     *
     *  Copies the axis style, then adjusts font size, margins, alignment, and rotation so that the label
     *  reads correctly for the given axis direction.
     *
     *  \param steppixvec  Step vector in pixel coordinates.
     *  \param fotext  Text figure to configure. Must not be \c nullptr.
     *  \return \ref finErrorKits::EC_SUCCESS on success, otherwise an error code.
     */
    finErrorCode setupTickLabel(const QPointF &steppixvec, finFigureObjectText *fotext) const;

    /*!
     *  \brief Builds the path of an axis title placed next to the axis.
     *  \param axisstartpt  Pixel-space start point of the axis.
     *  \param axisendpt  Pixel-space end point of the axis.
     *  \param title  Title text to render.
     *  \param cfg  Graph configuration providing the font and margins.
     *  \return Painter path of the title text.
     */
    QPainterPath getAxisTitlePath(const QPointF &axisstartpt, const QPointF &axisendpt,
                                  const QString &title, finGraphConfig *cfg) const;

    /*!
     *  \brief Appends the paths of both axis lines to \a pathlist.
     *  \param pathlist  Output path list. Must not be \c nullptr.
     *  \param cfg  Graph configuration providing the pixel scale.
     *  \param crosspt  Mathematical axis crossing point.
     *  \param drawrange  Mathematical drawing range of the axes.
     *  \return \ref finErrorKits::EC_SUCCESS on success, otherwise an error code.
     */
    finErrorCode getLinesPath(QList<finFigurePath> *pathlist, finGraphConfig *cfg,
                              const QPointF &crosspt, const QRectF &drawrange) const;
    /*!
     *  \brief Appends the paths of both axis tick sequences to \a pathlist.
     *  \param pathlist  Output path list. Must not be \c nullptr.
     *  \param cfg  Graph configuration providing the pixel scale.
     *  \param crosspt  Mathematical axis crossing point.
     *  \param drawrange  Mathematical drawing range of the axes.
     *  \return \ref finErrorKits::EC_SUCCESS on success, otherwise an error code.
     */
    finErrorCode getTickPath(QList<finFigurePath> *pathlist, finGraphConfig *cfg,
                             const QPointF &crosspt, const QRectF &drawrange) const;
    /*!
     *  \brief Appends the paths of both axis titles to \a pathlist.
     *  \param pathlist  Output path list. Must not be \c nullptr.
     *  \param cfg  Graph configuration providing the font and margins.
     *  \param crosspt  Mathematical axis crossing point.
     *  \param drawrange  Mathematical drawing range of the axes.
     *  \return \ref finErrorKits::EC_SUCCESS on success, otherwise an error code.
     */
    finErrorCode getTitlePath(QList<finFigurePath> *pathlist, finGraphConfig *cfg,
                              const QPointF &crosspt, const QRectF &drawrange) const;
};

/*! \class finFigureObjectLine3D
 *  \brief A line segment between two three-dimensional mathematical points.
 */
class finFigureObjectLine3D : public finFigureObject
{
protected:
    finFigurePoint3D _pt1, _pt2;  //!< Start and end points in three-dimensional coordinates.

public:
    /*! \brief Constructs a line segment degenerate at the origin. */
    finFigureObjectLine3D();
    /*! \brief Destroys the three-dimensional line segment. */
    virtual ~finFigureObjectLine3D();

    /*! \brief Returns \c true because the segment uses three-dimensional coordinates. */
    virtual bool is3DFigure() const;

    /*! \brief Returns the start point. */
    finFigurePoint3D getPoint1() const;
    /*! \brief Returns the end point. */
    finFigurePoint3D getPoint2() const;

    /*!
     *  \brief Sets the start point.
     *  \param qpt  New start point in three-dimensional coordinates.
     *  \return \ref finErrorKits::EC_SUCCESS on success.
     */
    finErrorCode setPoint1(const finFigurePoint3D &qpt);
    /*!
     *  \brief Sets the start point from coordinates.
     *  \param ptx  Start x coordinate.
     *  \param pty  Start y coordinate.
     *  \param ptz  Start z coordinate.
     *  \return \ref finErrorKits::EC_SUCCESS on success.
     */
    finErrorCode setPoint1(double ptx, double pty, double ptz);
    /*!
     *  \brief Sets the end point.
     *  \param qpt  New end point in three-dimensional coordinates.
     *  \return \ref finErrorKits::EC_SUCCESS on success.
     */
    finErrorCode setPoint2(const finFigurePoint3D &qpt);
    /*!
     *  \brief Sets the end point from coordinates.
     *  \param ptx  End x coordinate.
     *  \param pty  End y coordinate.
     *  \param ptz  End z coordinate.
     *  \return \ref finErrorKits::EC_SUCCESS on success.
     */
    finErrorCode setPoint2(double ptx, double pty, double ptz);

    /*! \brief Appends the styled pixel-space path of the projected segment to \a pathlist. */
    virtual finErrorCode getPixelFigurePath(QList<finFigurePath> *pathlist, finGraphConfig *cfg) const;
    /*! \brief Writes a diagnostic representation of the segment to standard output. */
    virtual void dump() const;
};

#endif // FINFIGUREOBJECT_H
