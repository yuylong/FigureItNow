/*-
 * GNU GENERAL PUBLIC LICENSE, version 3
 * See LICENSE file for detail.
 *
 * Author: Yulong Yu
 * Copyright(c) 2015-2026 Yulong Yu. All rights reserved.
 */

/*! \file finUiColorLabel.h
 *  \brief Declaration of a clickable label that displays and edits a color.
 *
 *  This file declares finUiColorLabel, a QLabel that shows a color as its background together with the
 *  color's hexadecimal ARGB text. Double-clicking the label opens a QColorDialog to change the color.
 */

#ifndef FINUICOLORLABEL_H
#define FINUICOLORLABEL_H

#include <QLabel>
#include <QColor>


/*! \class finUiColorLabel
 *  \brief A label that displays a color and lets the user edit it by double-clicking.
 *
 *  The label paints its current color as the background, shows the color's hexadecimal ARGB value as text,
 *  and chooses a contrasting text color for readability. A left-button double-click opens a color dialog
 *  with alpha-channel support; accepting the dialog updates the displayed color and emits colorChanged().
 */
class finUiColorLabel : public QLabel
{
    Q_OBJECT

protected:
    QColor _color;  //!< Currently displayed color.

public:
    /*!
     *  \brief Constructs a color label.
     *
     *  Sets a box frame, centers the text, and initializes the display with the default (invalid) color.
     *
     *  \param parent  Parent widget, or \c nullptr when the label has no parent.
     */
    explicit finUiColorLabel(QWidget *parent = 0);
    /*! \brief Destroys the color label. */
    ~finUiColorLabel();

    /*!
     *  \brief Returns the currently displayed color.
     *  \return A const reference to the color held by this label.
     */
    const QColor &color() const;

    /*!
     *  \brief Sets the displayed color and refreshes the label.
     *
     *  Updates the background for all palette states, picks white or light-gray text for dark colors and
     *  black or dark-gray text otherwise, displays the color's hexadecimal ARGB name, and emits
     *  colorChanged().
     *
     *  \param color  New color to display.
     */
    void setColor(const QColor &color);

protected:
    /*!
     *  \brief Handles mouse double-clicks to edit the color.
     *
     *  On a left-button double-click, opens a QColorDialog with the current color selected and alpha
     *  channel enabled. If the dialog is accepted, the chosen color is applied via setColor() and the event
     *  is accepted. Other buttons and dialog cancellation leave the color unchanged.
     *
     *  \param ev  Mouse event describing the double-click.
     */
    virtual void mouseDoubleClickEvent(QMouseEvent *ev);

signals:
    /*!
     *  \brief Emitted whenever the displayed color changes.
     *  \param color  The new color.
     */
    void colorChanged(const QColor &color);
};

#endif // FINUICOLORLABEL_H
