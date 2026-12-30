/*-
 * GNU GENERAL PUBLIC LICENSE, version 3
 * See LICENSE file for detail.
 *
 * Author: Yulong Yu
 * Copyright(c) 2015-2026 Yulong Yu. All rights reserved.
 */

/*! \file finUiSyntaxHighlighter.h
 *  \brief Declaration of the FIN script syntax highlighter.
 *
 *  This file declares finUiSyntaxHighlighter, a QSyntaxHighlighter that colors FIN script tokens
 *  such as keywords, built-in functions, operators, brackets, numbers, strings, and comments.
 */

#ifndef FINUISYNTAXHIGHLIGHTER_H
#define FINUISYNTAXHIGHLIGHTER_H

#include <QtGlobal>
#include <QColor>
#include <QString>
#include <QMap>
#include <QSyntaxHighlighter>
#include <QTextCharFormat>
#include <QRegularExpression>

#include "finErrorCode.h"
#include "finUiEdtrConfig.h"


/*! \class finUiSyntaxHighlighter
 *  \brief Syntax highlighter for FIN script documents.
 *
 *  The highlighter applies a base character format to each block, then formats recognized tokens.
 *  Strings and comments are handled first and recorded as ignore ranges so that keywords or numbers
 *  inside them are not highlighted again. Block comment state is carried across text blocks.
 */
class finUiSyntaxHighlighter : public QSyntaxHighlighter
{
public:
    /*! \brief Categories of script text recognized by the highlighter. */
    enum Type {
        TP_DUMMY,              //!< Invalid or placeholder type.
        TP_BASIC,              //!< Default text format.

        TP_KEYWORD,            //!< Language keyword.
        TP_KEYFUNC,            //!< Built-in function or constant name.
        TP_OPERATOR,           //!< Operator symbol.
        TP_BRACKET,            //!< Parenthesis, bracket, or brace.
        TP_DECIMAL,            //!< Numeric literal.

        TP_STRING,             //!< String literal.
        TP_LINE_COMMENT,       //!< Line comment.
        TP_BLOCK_COMMENT_ON,   //!< Start or body of a block comment.
        TP_BLOCK_COMMENT_OFF,  //!< End of a block comment.
    };

    /*! \brief Declarative character format settings for one token type. */
    struct TextFormatConfig {
        Type type;                    //!< Token type configured by this entry.
        QString fontFamily;           //!< Font family to apply.
        bool fontFamilyValid;         //!< Whether \ref fontFamily should be applied.
        qreal fontSize;               //!< Font point size to apply.
        bool fontSizeValid;           //!< Whether \ref fontSize should be applied.
        int fontWeight;               //!< Font weight to apply.
        bool fontWeightValid;         //!< Whether \ref fontWeight should be applied.
        bool fontItalic;              //!< Whether the font is italic.
        bool fontItalicValid;         //!< Whether \ref fontItalic should be applied.
        QColor foregroundColor;       //!< Foreground color to apply.
        bool fgColorValid;            //!< Whether \ref foregroundColor should be applied.
        QColor backgroundColor;       //!< Background color to apply.
        bool bgColorValid;            //!< Whether \ref backgroundColor should be applied.
    };

protected:
    /*! \brief Lexical state carried between highlighted text blocks. */
    enum State {
        ST_DUMMY = -1, //!< Invalid or uninitialized state.
        ST_NORMAL = 0, //!< The block starts outside a block comment.
        ST_INCOMMENT,  //!< The block starts inside a block comment.
    };

    /*! \brief Returns the shared default character format used as the formatting base. */
    static const QTextCharFormat &globalBaseFormat();

    QList<TextFormatConfig> _formatConfig;          //!< Configured formats loaded at construction.
    QMap<Type, QTextCharFormat> _formatList;        //!< Resolved character formats by token type.
    QMap<Type, QRegularExpression> _regExpList;     //!< Token matching expressions by token type.
    bool _syntaxHighlight;                          //!< Whether token coloring is applied.

public:
    /*!
     *  \brief Constructs a FIN syntax highlighter for a text document.
     *
     *  Loads the default format configuration, sets the document's default font, and installs the
     *  format and regular expression tables.
     *
     *  \param parent  Text document to highlight, or \c nullptr when no document is attached.
     */
    finUiSyntaxHighlighter(QTextDocument *parent = 0);

    /*!
     *  \brief Returns the base character format.
     *  \return Format used for ordinary script text.
     */
    QTextCharFormat getBaseFormat() const;

    /*!
     *  \brief Returns the character format for a token type.
     *  \param type  Token type whose format should be returned.
     *  \return Configured format for \p type, or the base format when no format is installed.
     */
    QTextCharFormat getTypedFormat(Type type) const;

    /*!
     *  \brief Applies the editor appearance configuration to the highlighter.
     *
     *  Updates the basic text format with the configured font family, font size, and foreground
     *  color, stores the syntax highlighting switch, rebuilds the format table, updates the
     *  document default font, and rehighlights the document.
     *
     *  \param config  Editor appearance configuration to apply.
     */
    void applyConfig(const finUiEdtrConfig &config);

protected:
    /*! \brief Loads the built-in default token format configuration. */
    void loadDefaultConfig();

    /*!
     *  \brief Converts a format configuration into a character format.
     *  \param config  Format settings to apply.
     *  \param basefmt  Base format inherited by the result.
     *  \return Character format with all valid settings from \p config applied.
     */
    static QTextCharFormat convertConfigToFormat(TextFormatConfig config, const QTextCharFormat &basefmt);

    /*!
     *  \brief Finds the basic format configuration entry.
     *  \return Index of the \ref TP_BASIC entry, or \c -1 when it is absent.
     */
    int findBasicConfigIndex() const;

    /*! \brief Builds the character format table from the loaded configuration. */
    void installFormatList();

    /*! \brief Builds the regular expression table used to recognize tokens. */
    void installRegExpList();

    /*! \brief Describes a text range that should not be tokenized again. */
    struct IgnoreItem {
        int _startIdx; //!< Start index of the ignored range.
        int _length;   //!< Length of the ignored range.
    };

    /*!
     *  \brief Reports whether a text range overlaps an ignored range.
     *  \param startidx  Start index of the range to test.
     *  \param len       Length of the range to test.
     *  \param ignorerange  Ignored ranges to test against.
     *  \return \c true when the ranges overlap.
     */
    bool inIgnoreRange(int startidx, int len, const QList<IgnoreItem> &ignorerange) const;

    /*!
     *  \brief Finds the next occurrence of a token type.
     *  \param type  Token type to search for.
     *  \param text  Text block to search.
     *  \param startpos  Index at which to start searching.
     *  \return Index of the match, or \c -1 when no match exists or the type has no expression.
     */
    int searchTypedIndex(Type type, const QString &text, int startpos = 0);

    /*!
     *  \brief Finds the earliest string or comment marker at or after a position.
     *  \param type  Receives the token type found. Must not be \c nullptr.
     *  \param text  Text block to search.
     *  \param startpos  Index at which to start searching.
     *  \return Index of the earliest match, or \c -1 when none is found.
     */
    int findCommentAndString(Type *type, const QString &text, int startpos = 0);

    /*!
     *  \brief Formats a string literal and records it as an ignored range.
     *  \param text  Text block containing the string.
     *  \param startpos  Index of the opening quote.
     *  \param ignorerange  List to receive the ignored range. Must not be \c nullptr.
     *  \return Index after the closing quote, or \c -1 when the string reaches the block end.
     */
    int handleString(const QString &text, int startpos, QList<IgnoreItem> *ignorerange);

    /*!
     *  \brief Formats a line comment and records it as an ignored range.
     *  \param text  Text block containing the comment.
     *  \param startpos  Index of the comment marker.
     *  \param ignorerange  List to receive the ignored range. Must not be \c nullptr.
     *  \return \c -1 because a line comment consumes the rest of the block.
     */
    int handleLineComment(const QString &text, int startpos, QList<IgnoreItem> *ignorerange);

    /*!
     *  \brief Formats a block comment and records it as an ignored range.
     *  \param text  Text block containing the comment.
     *  \param startpos  Index of the opening marker or continuation point.
     *  \param ignorerange  List to receive the ignored range. Must not be \c nullptr.
     *  \return Index after the closing marker, or \c -1 when the comment continues to the next block.
     */
    int handleBlockComment(const QString &text, int startpos, QList<IgnoreItem> *ignorerange);

    /*!
     *  \brief Formats all strings and comments in a text block.
     *  \param text  Text block to process.
     *  \param ignorerange  List to receive ignored ranges. Must not be \c nullptr.
     *  \return \ref finErrorKits::EC_SUCCESS.
     */
    finErrorCode handleCommentAndString(const QString &text, QList<IgnoreItem> *ignorerange);

    /*!
     *  \brief Formats all matches of one token type outside ignored ranges.
     *  \param type  Token type to highlight.
     *  \param text  Text block to process.
     *  \param ignorerange  Ranges already formatted as strings or comments.
     */
    void handleNormalType(Type type, const QString &text, const QList<IgnoreItem> &ignorerange);

    /*!
     *  \brief Applies syntax highlighting to one text block.
     *  \param text  Text block to highlight.
     */
    virtual void highlightBlock(const QString &text);
};

#endif // FINUISYNTAXHIGHLIGHTER_H
