/*-
 * GNU GENERAL PUBLIC LICENSE, version 3
 * See LICENSE file for detail.
 *
 * Author: Yulong Yu
 * Copyright(c) 2015-2026 Yulong Yu. All rights reserved.
 */

/*! \file finUiFigConfigDlg.h
 *  \brief Declaration of the figure configuration dialog.
 *
 *  This file declares finUiFigConfigDlg, a QDialog that edits border, filling, and font settings
 *  stored in a finFigureConfig object.
 */

#ifndef FINUIFIGCONFIGDLG_H
#define FINUIFIGCONFIGDLG_H

#include <QColor>
#include <QDialog>
#include <QLabel>

#include "finFigureConfig.h"
#include "finUiColorLabel.h"


namespace Ui {
class finUiFigConfigDlg;
}

/*! \class finUiFigConfigDlg
 *  \brief Dialog for editing figure border, filling, and font configuration.
 *
 *  The dialog loads values from a finFigureConfig with fillFromFigureConfig(), lets the user edit
 *  them through the generated UI, and writes them back with applyToFigureConfig().
 */
class finUiFigConfigDlg : public QDialog
{
    Q_OBJECT

protected:
    QColor _borderColor;  //!< Cached border color used by the dialog.
    QColor _fillingColor; //!< Cached filling color used by the dialog.
    QColor _textColor;    //!< Cached text color used by the dialog.

public:
    /*!
     *  \brief Constructs the figure configuration dialog.
     *
     *  Initializes the generated UI and populates the start and end arrow combo boxes with the
     *  available finFigureArrow type names.
     *
     *  \param parent  Parent widget, or \c nullptr when the dialog has no parent.
     */
    explicit finUiFigConfigDlg(QWidget *parent = 0);

    /*! \brief Destroys the figure configuration dialog and its generated UI. */
    ~finUiFigConfigDlg();

    /*!
     *  \brief Loads dialog controls from a figure configuration.
     *
     *  Copies border color, dot size, arrow settings, filling color, and font settings from
     *  \p figcfg into the corresponding widgets. Arrow radians are converted from radians to
     *  integer degrees for the spin boxes.
     *
     *  \param figcfg  Figure configuration to read. Must not be \c nullptr.
     */
    void fillFromFigureConfig(finFigureConfig *figcfg);

    /*!
     *  \brief Writes dialog controls back to a figure configuration.
     *
     *  Updates \p figcfg with the current border color, dot size, arrow settings, filling color,
     *  and font settings. Arrow degrees from the spin boxes are converted back to radians.
     *
     *  \param figcfg  Figure configuration to update. Must not be \c nullptr.
     */
    void applyToFigureConfig(finFigureConfig *figcfg) const;

private:
    Ui::finUiFigConfigDlg *ui; //!< Generated UI widgets from the .ui form.
};

#endif // FINUIFIGCONFIGDLG_H
