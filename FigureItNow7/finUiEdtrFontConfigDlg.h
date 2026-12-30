/*-
 * GNU GENERAL PUBLIC LICENSE, version 3
 * See LICENSE file for detail.
 *
 * Author: Yulong Yu
 * Copyright(c) 2015-2026 Yulong Yu. All rights reserved.
 */

/*! \file finUiEdtrFontConfigDlg.h
 *  \brief Declaration of the script editor properties dialog.
 *
 *  This file declares finUiEdtrFontConfigDlg, the QDialog used to configure the script editor font,
 *  colors, and syntax highlighting.
 */

#ifndef FINUIEDTRFONTCONFIGDLG_H
#define FINUIEDTRFONTCONFIGDLG_H

#include <QDialog>

#include "finUiEdtrConfig.h"

namespace Ui {
class finUiEdtrFontConfigDlg;
}

/*! \class finUiEdtrFontConfigDlg
 *  \brief Dialog for configuring the script editor appearance.
 *
 *  The dialog owns the widgets generated from finUiEdtrFontConfigDlg.ui. It loads its controls from
 *  a finUiEdtrConfig with fillFromConfig(), lets the user edit them, and writes them back with
 *  applyToConfig().
 */
class finUiEdtrFontConfigDlg : public QDialog
{
    Q_OBJECT

public:
    /*!
     *  \brief Constructs the script editor properties dialog.
     *
     *  Initializes the generated UI.
     *
     *  \param parent  Parent widget, or \c nullptr when the dialog has no parent.
     */
    explicit finUiEdtrFontConfigDlg(QWidget *parent = nullptr);

    /*! \brief Destroys the script editor properties dialog and its generated UI. */
    ~finUiEdtrFontConfigDlg();

    /*!
     *  \brief Loads the dialog controls from an editor configuration.
     *
     *  \param config  Editor configuration to read.
     */
    void fillFromConfig(const finUiEdtrConfig &config);

    /*!
     *  \brief Writes the dialog controls back to an editor configuration.
     *
     *  \param config  Editor configuration to update.
     */
    void applyToConfig(finUiEdtrConfig &config) const;

private:
    Ui::finUiEdtrFontConfigDlg *ui;  //!< Generated UI widgets from the .ui form.
};

#endif // FINUIEDTRFONTCONFIGDLG_H