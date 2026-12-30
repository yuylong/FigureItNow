/*-
 * GNU GENERAL PUBLIC LICENSE, version 3
 * See LICENSE file for detail.
 *
 * Author: Yulong Yu
 * Copyright(c) 2026 Yulong Yu. All rights reserved.
 */

/*! \file finUiEdtrConfig.h
 *  \brief Declaration of the script editor appearance configuration.
 *
 *  This file declares finUiEdtrConfig, which holds the font, colors, and syntax highlighting
 *  settings applied to the script editor and persists them in the application settings file.
 */

#ifndef FINUIEDTRCONFIG_H
#define FINUIEDTRCONFIG_H

#include <QColor>
#include <QString>


/*! \class finUiEdtrConfig
 *  \brief Appearance configuration of the script editor.
 *
 *  The configuration holds the editor font family and point size, the foreground and background
 *  colors, and whether syntax highlighting is enabled. The values are loaded from and saved to the
 *  application INI file through QSettings.
 */
class finUiEdtrConfig
{
protected:
    QString _fontFamily;      //!< Script text font family.
    qreal _fontSize;          //!< Script text font point size.
    QColor _foregroundColor;  //!< Default script text color.
    QColor _backgroundColor;  //!< Editor background color.
    bool _syntaxHighlight;    //!< Whether syntax highlighting is enabled.

public:
    /*! \brief Constructs a configuration with the default editor appearance. */
    finUiEdtrConfig();

    /*! \brief Restores the default editor appearance. */
    void reset();

    /*!
     *  \brief Loads the configuration from the application settings file.
     *
     *  Missing or invalid entries keep their default values.
     */
    void loadFromSettings();

    /*! \brief Saves the configuration to the application settings file. */
    void saveToSettings() const;

    /*! \brief Returns the script text font family. */
    const QString &getFontFamily() const;
    /*! \brief Sets the script text font family. */
    void setFontFamily(const QString &family);
    /*! \brief Returns the script text font point size. */
    qreal getFontSize() const;
    /*! \brief Sets the script text font point size. */
    void setFontSize(qreal size);
    /*! \brief Returns the default script text color. */
    const QColor &getForegroundColor() const;
    /*! \brief Sets the default script text color. */
    void setForegroundColor(const QColor &color);
    /*! \brief Returns the editor background color. */
    const QColor &getBackgroundColor() const;
    /*! \brief Sets the editor background color. */
    void setBackgroundColor(const QColor &color);
    /*! \brief Reports whether syntax highlighting is enabled. */
    bool isSyntaxHighlightEnabled() const;
    /*! \brief Enables or disables syntax highlighting. */
    void setSyntaxHighlightEnabled(bool enabled);
};

#endif // FINUIEDTRCONFIG_H
