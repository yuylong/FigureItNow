/*-
 * GNU GENERAL PUBLIC LICENSE, version 3
 * See LICENSE file for detail.
 *
 * Author: Yulong Yu
 * Copyright(c) 2015-2026 Yulong Yu. All rights reserved.
 */

/*! \file finUiEdtrFontConfigDlg.cpp
 *  \brief Implementation of the editor font configuration dialog.
 *
 *  Creates and destroys the generated UI for finUiEdtrFontConfigDlg.
 */

#include "finUiEdtrFontConfigDlg.h"
#include "ui_finUiEdtrFontConfigDlg.h"

finUiEdtrFontConfigDlg::finUiEdtrFontConfigDlg(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::finUiEdtrFontConfigDlg)
{
    ui->setupUi(this);
}

finUiEdtrFontConfigDlg::~finUiEdtrFontConfigDlg()
{
    delete ui;
}
