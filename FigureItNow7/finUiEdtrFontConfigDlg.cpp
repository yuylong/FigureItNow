/*-
 * GNU GENERAL PUBLIC LICENSE, version 3
 * See LICENSE file for detail.
 *
 * Author: Yulong Yu
 * Copyright(c) 2015-2026 Yulong Yu. All rights reserved.
 */

/*! \file finUiEdtrFontConfigDlg.cpp
 *  \brief Implementation of the script editor properties dialog.
 *
 *  Initializes the generated UI and transfers editor appearance settings between the dialog
 *  widgets and finUiEdtrConfig objects.
 */

#include <QFont>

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

void finUiEdtrFontConfigDlg::fillFromConfig(const finUiEdtrConfig &config)
{
    ui->fcbFont->setCurrentFont(QFont(config.getFontFamily()));
    ui->dsbSize->setValue(config.getFontSize());
    ui->lblFgColor->setColor(config.getForegroundColor());
    ui->lblBgColor->setColor(config.getBackgroundColor());
    ui->ckbSyntaxHighlight->setChecked(config.isSyntaxHighlightEnabled());
}

void finUiEdtrFontConfigDlg::applyToConfig(finUiEdtrConfig &config) const
{
    config.setFontFamily(ui->fcbFont->currentFont().family());
    config.setFontSize(ui->dsbSize->value());
    config.setForegroundColor(ui->lblFgColor->color());
    config.setBackgroundColor(ui->lblBgColor->color());
    config.setSyntaxHighlightEnabled(ui->ckbSyntaxHighlight->isChecked());
}