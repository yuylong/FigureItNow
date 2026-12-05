/*-
 * GNU GENERAL PUBLIC LICENSE, version 3
 * See LICENSE file for detail.
 *
 * Author: Yulong Yu
 * Copyright(c) 2015-2026 Yulong Yu. All rights reserved.
 */

/*! \file finSyntaxOptimzer.h
 *  \brief Declaration of the optional syntax-tree optimizer.
 *
 *  This header defines finSyntaxOptimzer, a lightweight pass runner over a finSyntaxTree. It
 *  holds a borrowed tree pointer and a list of named optimization options; optimize() resolves
 *  those names to registered pass functions and applies them to the tree root in order.
 */

#ifndef FINSYNTAXOPTIMZER_H
#define FINSYNTAXOPTIMZER_H

#include "finErrorCode.h"
#include "finLexNode.h"
#include "finSyntaxTree.h"

#include <QString>
#include <QStringList>


/*! \class finSyntaxOptimzer
 *  \brief Applies named optimization passes to a syntax tree.
 *
 *  The optimizer is a configurable pass runner rather than an owner of the tree: setSyntaxTree()
 *  stores a borrowed pointer, and setOption() selects which registered passes to run. Unknown
 *  option names are ignored, so callers can enable a superset of passes without failing.
 *
 *  \see finSyntaxTree
 */
class finSyntaxOptimzer
{
protected:
    finSyntaxTree *_synTree;    //!< Borrowed syntax tree to optimize; may be \c nullptr.
    QStringList _optOptions;    //!< Names of the optimization passes to apply, in order.

public:
    /*! \brief Constructs an optimizer with no tree and no enabled options. */
    finSyntaxOptimzer();

    /*! \brief Returns the borrowed syntax tree, or \c nullptr if none is set. */
    finSyntaxTree *getSyntaxTree() const;

    /*! \brief Attaches \a syntree as the borrowed tree to optimize.
     *
     *  \param syntree  Syntax tree to optimize; may be \c nullptr.
     */
    void setSyntaxTree(finSyntaxTree *syntree);

    /*! \brief Returns the names of the enabled optimization passes. */
    QStringList getOption() const;

    /*! \brief Replaces the enabled optimization passes with \a options.
     *
     *  \param options  Names of the passes to apply; unknown names are ignored by optimize().
     */
    void setOption(const QStringList &options);

    /*! \brief Applies all recognized enabled passes to the attached tree root.
     *
     *  Throws finErrorKits::EC_NULL_POINTER when no syntax tree is attached. Does nothing when
     *  no options are enabled or none of them name a registered pass.
     */
    void optimize();
};

#endif // FINSYNTAXOPTIMZER_H
