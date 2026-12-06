/*-
 * GNU GENERAL PUBLIC LICENSE, version 3
 * See LICENSE file for detail.
 *
 * Author: Yulong Yu
 * Copyright(c) 2015-2026 Yulong Yu. All rights reserved.
 */

/*! \file finUiGraphConfigDlg.h
 *  \brief Declaration of the graph configuration dialog.
 *
 *  This file declares finUiGraphConfigDlg, a QDialog that edits panel, axis, background, and
 *  coordinate transformation settings stored in a finGraphConfig object.
 */

#ifndef FINUIGRAPHCONFIGDLG_H
#define FINUIGRAPHCONFIGDLG_H

#include <QDialog>

#include "finGraphConfig.h"


namespace Ui {
class finUiGraphConfigDlg;
}

/*! \class finUiGraphConfigDlg
 *  \brief Dialog for editing graph panel, axis, and transformation configuration.
 *
 *  The dialog loads values from a finGraphConfig with fillFromGraphConfig(), lets the user edit
 *  them through the generated UI, and writes them back with applyToGraphConfig(). It also keeps
 *  panel size and origin position ratios synchronized when their corresponding check boxes are
 *  enabled.
 */
class finUiGraphConfigDlg : public QDialog
{
    Q_OBJECT

protected:
    bool _inFilling;                       //!< True while dialog widgets are being filled programmatically.
    double _whRatio;                       //!< Cached panel width-to-height ratio.
    double _origXPosRatio, _origYPosRatio; //!< Cached origin position ratios within the panel.

public:
    /*!
     *  \brief Constructs the graph configuration dialog.
     *
     *  Initializes the generated UI, populates the transform type and affine action combo boxes,
     *  and sets default panel and origin ratios.
     *
     *  \param parent  Parent widget, or \c nullptr when the dialog has no parent.
     */
    explicit finUiGraphConfigDlg(QWidget *parent = 0);

    /*! \brief Destroys the graph configuration dialog and its generated UI. */
    ~finUiGraphConfigDlg();

    /*!
     *  \brief Loads dialog controls from a graph configuration.
     *
     *  Copies background color, panel size, origin point, axis settings, transform type, and
     *  transform arguments from \p graphcfg into the corresponding widgets. Radians are converted
     *  to degrees where required by the UI.
     *
     *  \param graphcfg  Graph configuration to read. Must not be \c nullptr.
     */
    void fillFromGraphConfig(const finGraphConfig *graphcfg);

    /*!
     *  \brief Writes dialog controls back to a graph configuration.
     *
     *  Updates \p graphcfg with the current background color, panel size, origin point, axis
     *  settings, transform type, and transform arguments. Degrees from the UI are converted back
     *  to radians where required.
     *
     *  \param graphcfg  Graph configuration to update. Must not be \c nullptr.
     */
    void applyToGraphConfig(finGraphConfig *graphcfg) const;

protected:
    /*! \brief Resets all transform argument widgets to their default values. */
    void resetAllTransArgs();

    /*!
     *  \brief Loads rectangular transform arguments into the dialog.
     *  \param recttrans  Rectangular transform to read. Must not be \c nullptr.
     */
    void fillRectTransArgs(const finGraphTransRect *recttrans);

    /*!
     *  \brief Loads affine transform actions into the dialog table.
     *  \param affinetrans  Affine transform to read. Must not be \c nullptr.
     */
    void fillAffineTransArgs(const finGraphTransAffine *affinetrans);

    /*!
     *  \brief Writes rectangular transform arguments from the dialog.
     *  \param recttrans  Rectangular transform to update. Must not be \c nullptr.
     */
    void applyRectTransArgs(finGraphTransRect *recttrans) const;

    /*!
     *  \brief Writes affine transform actions from the dialog table.
     *  \param affinetrans  Affine transform to update. Must not be \c nullptr.
     */
    void applyAffineTransArgs(finGraphTransAffine *affinetrans) const;

    /*!
     *  \brief Shows the argument page matching the selected transform type.
     *  \param idx  Index in the transform type combo box, or negative to use the current index.
     */
    void syncTransStackView(int idx);

    /*!
     *  \brief Enables and initializes argument widgets for the selected affine action.
     *  \param idx  Index in the affine action combo box.
     */
    void syncTransAffineActionArg(int idx);

    /*! \brief Updates enabled states of affine action list buttons from the current selection. */
    void syncTransAffineListMoveButton();

private slots:
    /*! \brief Keeps panel height and origin position synchronized after panel width changes. */
    void on_spbPanelWidth_valueChanged(int value);

    /*! \brief Keeps panel width and origin position synchronized after panel height changes. */
    void on_spbPanelHeight_valueChanged(int value);

    /*! \brief Captures the current panel width-to-height ratio when ratio locking is enabled. */
    void on_ckbPanelSizeRatio_stateChanged(int state);

    /*! \brief Captures the current origin position ratios when ratio locking is enabled. */
    void on_ckbOriginPtRatio_stateChanged(int state);

    /*! \brief Updates the cached horizontal origin ratio after the origin X value changes. */
    void on_spbOriginPtX_valueChanged(int value);

    /*! \brief Updates the cached vertical origin ratio after the origin Y value changes. */
    void on_spbOriginPtY_valueChanged(int value);

    /*! \brief Shows the argument page for the selected transform type. */
    void on_cmbTransformType_currentIndexChanged(int index);

    /*! \brief Updates argument widgets for the selected affine action. */
    void on_cmbTransAffineNewAct_currentIndexChanged(int index);

    /*! \brief Clears all affine transform actions from the list. */
    void on_pbTransAffineReset_clicked();

    /*! \brief Appends a new affine transform action built from the current argument widgets. */
    void on_pbTransAffineAppendAct_clicked();

    /*! \brief Removes the selected affine transform actions from the list. */
    void on_pbTransAffineRemove_clicked();

    /*! \brief Moves the selected affine transform action one row up. */
    void on_pbTransAffineMoveUp_clicked();

    /*! \brief Moves the selected affine transform action one row down. */
    void on_pbTransAffineMoveDown_clicked();

    /*! \brief Refreshes affine action list buttons after the selection changes. */
    void on_tbwTransAffineActList_itemSelectionChanged();

private:
    Ui::finUiGraphConfigDlg *ui; //!< Generated UI widgets from the .ui form.
};

#endif // FINUIGRAPHCONFIGDLG_H
