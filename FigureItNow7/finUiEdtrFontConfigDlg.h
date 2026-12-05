/*-
 * GNU GENERAL PUBLIC LICENSE, version 3
 * See LICENSE file for detail.
 *
 * Author: Yulong Yu
 * Copyright(c) 2015-2026 Yulong Yu. All rights reserved.
 */

/*! \file finUiEdtrFontConfigDlg.h
 *  \brief Declaration of the editor font configuration dialog.
 *
 *  This file declares finUiEdtrFontConfigDlg, the QDialog used to configure editor font categories.
 *  The dialog shows a font list and controls for font name, size, weight, foreground color, and
 *  background color.
 */

#ifndef FINUIEDTRFONTCONFIGDLG_H
#define FINUIEDTRFONTCONFIGDLG_H

#include <QDialog>

namespace Ui {
class finUiEdtrFontConfigDlg;
}

/*! \class finUiEdtrFontConfigDlg
 *  \brief Dialog for configuring editor font categories.
 *
 *  The dialog owns the widgets generated from finUiEdtrFontConfigDlg.ui. It provides the standard
 *  accepted/rejected dialog flow through its button box.
 */
class finUiEdtrFontConfigDlg : public QDialog
{
    Q_OBJECT

public:
    /*!
     *  \brief Constructs the editor font configuration dialog.
     *
     *  Initializes the generated UI and prepares the font list and font property controls.
     *
     *  \param parent  Parent widget, or \c nullptr when the dialog has no parent.
     */
    explicit finUiEdtrFontConfigDlg(QWidget *parent = nullptr);

    /*! \brief Destroys the editor font configuration dialog and its generated UI. */
    ~finUiEdtrFontConfigDlg();

private:
    Ui::finUiEdtrFontConfigDlg *ui;  //!< Generated UI widgets from the .ui form.
};

#endif // FINUIEDTRFONTCONFIGDLG_H
