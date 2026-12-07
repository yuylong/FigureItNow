/*-
 * GNU GENERAL PUBLIC LICENSE, version 3
 * See LICENSE file for detail.
 *
 * Author: Yulong Yu
 * Copyright(c) 2015-2026 Yulong Yu. All rights reserved.
 */

/*! \file finUiSysFuncList.h
 *  \brief Declaration of the system function list widget.
 *
 *  This file declares finUiSysFuncList, a QWidget that lists registered FIN system functions by
 *  category and shows metadata for the selected item.
 */

#ifndef FINUISYSFUNCLIST_H
#define FINUISYSFUNCLIST_H

#include <QWidget>
#include <QTreeWidgetItem>
#include <QStringList>
#include <QTextStream>

#include "finErrorCode.h"
#include "finExecFunction.h"

namespace Ui {
class finUiSysFuncList;
}

/*! \class finUiSysFuncList
 *  \brief Widget that displays registered system functions and their metadata.
 *
 *  The widget groups functions by category in a tree, stores function metadata in each item's
 *  user role, displays a formatted description for the selected item, and emits itemTriggerred()
 *  when an item is activated.
 */
class finUiSysFuncList : public QWidget
{
    Q_OBJECT

public:
    /*!
     *  \brief Constructs the system function list widget.
     *
     *  Initializes the generated UI and prepares the function tree and description pane.
     *
     *  \param parent  Parent widget, or \c nullptr when the widget has no parent.
     */
    explicit finUiSysFuncList(QWidget *parent = 0);

    /*! \brief Destroys the system function list widget and its generated UI. */
    ~finUiSysFuncList();

    /*!
     *  \brief Removes all items from the function list.
     *  \return \ref finErrorKits::EC_SUCCESS.
     */
    finErrorCode clearList();

    /*!
     *  \brief Adds one system function to the list.
     *
     *  Finds or creates the function's category item, then adds a child item containing the
     *  function name and its registration metadata.
     *
     *  \param func  System function registration item to install. Must not be \c nullptr.
     *  \return \ref finErrorKits::EC_SUCCESS on success, or an error code if the category item cannot be created.
     */
    finErrorCode installFunction(const finExecSysFuncRegItem *func);

    /*!
     *  \brief Adds a list of system functions to the widget.
     *  \param funclist  Registration items to install.
     *  \return \ref finErrorKits::EC_SUCCESS on success, or the first installation error.
     */
    finErrorCode installFunctionList(const QList<finExecSysFuncRegItem> &funclist);

    /*!
     *  \brief Installs all globally registered system functions.
     *  \return \ref finErrorKits::EC_SUCCESS on success, or the first installation error.
     */
    finErrorCode installFunctionList();

signals:
    /*!
     *  \brief Emitted when a function list item is activated.
     *  \param name  Name of the activated item.
     *  \param propmap  Metadata stored with the activated item.
     */
    void itemTriggerred(const QString &name, const QMap<QString, QVariant> &propmap);

protected:
    /*!
     *  \brief Handles widget events and retranslates the generated UI on language changes.
     *  \param event  Event to process.
     */
    virtual void changeEvent(QEvent *event);

private slots:
    /*! \brief Shows a formatted description for the currently selected function list item. */
    void on_trwFuncList_itemSelectionChanged();

    /*! \brief Emits itemTriggerred() for the activated function list item. */
    void on_trwFuncList_itemActivated(QTreeWidgetItem *item, int column);

private:
    Ui::finUiSysFuncList *ui; //!< Generated UI widgets from the .ui form.

    /*!
     *  \brief Translates a metadata key for display.
     *  \param key  Raw metadata key.
     *  \return Translated key when known; otherwise \p key unchanged.
     */
    static QString translatePropKey(const QString &key);

    /*!
     *  \brief Writes selected metadata entries to a text stream.
     *  \param propmap  Metadata map to read.
     *  \param strm  Text stream that receives the formatted entries.
     *  \param keylist  Keys to write, in order.
     */
    static void propMapToTextStream(const QMap<QString, QVariant> &propmap, QTextStream &strm, const QStringList &keylist);

    /*!
     *  \brief Writes all metadata entries to a text stream.
     *  \param propmap  Metadata map to read.
     *  \param strm  Text stream that receives the formatted entries.
     */
    static void propMapToTextStream(const QMap<QString, QVariant> &propmap, QTextStream &strm);

    /*!
     *  \brief Creates a top-level category item.
     *  \param ctgstr  Category name, or empty for common functions.
     *  \return Newly created category item.
     */
    QTreeWidgetItem *createCategoryItem(const QString &ctgstr);

    /*!
     *  \brief Finds an existing top-level category item.
     *  \param ctgstr  Category name, or empty for common functions.
     *  \return Matching category item, or \c nullptr when none exists.
     */
    QTreeWidgetItem *findCategoryItem(const QString &ctgstr);

    /*!
     *  \brief Finds an existing category item or creates it when missing.
     *  \param ctgstr  Category name, or empty for common functions.
     *  \return Existing or newly created category item.
     */
    QTreeWidgetItem *findAndCreateCategoryItem(const QString &ctgstr);

    /*!
     *  \brief Builds the formatted description text for a function list item.
     *  \param item  Tree item whose metadata should be displayed. Must not be \c nullptr.
     *  \return Formatted description text.
     */
    QString getItemDescString(QTreeWidgetItem *item);
};

#endif // FINUISYSFUNCLIST_H
