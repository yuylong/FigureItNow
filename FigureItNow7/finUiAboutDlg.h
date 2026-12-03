/*-
 * GNU GENERAL PUBLIC LICENSE, version 3
 * See LICENSE file for detail.
 *
 * Author: Yulong Yu
 * Copyright(c) 2015-2017 Yulong Yu. All rights reserved.
 */

/*! \file finUiAboutDlg.h
 *  \brief Declaration of the "About FigureItNow" dialog.
 *
 *  This file declares finUiAboutDlg, the modal dialog that presents the program icon, title, version and
 *  build metadata, license and author information, and the Qt runtime versions used by the application.
 */

#ifndef FINUIABOUTDLG_H
#define FINUIABOUTDLG_H

#include <QDialog>


namespace Ui {
class finUiAboutDlg;
}

/*! \class finUiAboutDlg
 *  \brief The "About FigureItNow" dialog.
 *
 *  Shows the static application information defined in finUiAboutDlg.ui: the icon, title, license,
 *  author and Qt versions. The version-related placeholders embedded in the copyright label are filled in
 *  when the dialog is constructed.
 */
class finUiAboutDlg : public QDialog
{
    Q_OBJECT

public:
    /*!
     *  \brief Constructs the About dialog.
     *
     *  Builds the widgets from finUiAboutDlg.ui and immediately expands the version placeholders in the
     *  copyright label.
     *
     *  \param parent  Parent widget, or \c nullptr when the dialog has no parent.
     */
    explicit finUiAboutDlg(QWidget *parent = 0);
    /*! \brief Destroys the dialog and releases the generated UI. */
    ~finUiAboutDlg();

private:
    Ui::finUiAboutDlg *ui;  //!< Generated UI object that owns the dialog's widgets.

    /*!
     *  \brief Expands the version placeholders in the copyright label.
     *
     *  The placeholders \c [:version:], \c [:branch:], \c [:gitver:], \c [:gittime:], \c [:qtver:] and
     *  \c [:qtbuildver:] are replaced with the values from finVersionTools and with the Qt version the
     *  program was compiled against.
     */
    void renderVersionInfo();
};

#endif // FINUIABOUTDLG_H
