/*-
 * GNU GENERAL PUBLIC LICENSE, version 3
 * See LICENSE file for detail.
 *
 * Author: Yulong Yu
 * Copyright(c) 2026 Yulong Yu. All rights reserved.
 */

/*! \file finUiEdtrConfig.cpp
 *  \brief Implementation of the script editor appearance configuration.
 *
 *  Initializes the defaults, loads and saves them through QSettings, and provides accessors for
 *  the editor font, colors, and syntax highlighting switch.
 */

#include <QCoreApplication>
#include <QSettings>

#include "finUiEdtrConfig.h"


static const char *_SETTINGS_FONT_FAMILY_KEY = "editor/fontFamily";
static const char *_SETTINGS_FONT_SIZE_KEY = "editor/fontSize";
static const char *_SETTINGS_FG_COLOR_KEY = "editor/foregroundColor";
static const char *_SETTINGS_BG_COLOR_KEY = "editor/backgroundColor";
static const char *_SETTINGS_SYNTAX_HL_KEY = "editor/syntaxHighlight";

static const QString _DEFAULT_FONT_FAMILY = QStringLiteral("Consolas");
static const qreal _DEFAULT_FONT_SIZE = 10.0;

/*!
 *  \brief Builds a QSettings object pointing to the application INI file.
 *
 *  Uses the same file as finUiLanguageManager: QStandardPaths::AppConfigLocation collapsed with the
 *  organization and application name, for example "%APPDATA%\\FigureItNow\\FigureItNow7.ini" on
 *  Windows. QSettings is neither copyable nor movable, so the caller owns the returned object.
 *
 *  \return Newly allocated settings object for the application INI file.
 */
static QSettings *_createSettings()
{
    return new QSettings(QSettings::IniFormat, QSettings::UserScope,
                         QCoreApplication::organizationName(), QCoreApplication::applicationName());
}

finUiEdtrConfig::finUiEdtrConfig()
{
    this->reset();
}

void finUiEdtrConfig::reset()
{
    this->_fontFamily = _DEFAULT_FONT_FAMILY;
    this->_fontSize = _DEFAULT_FONT_SIZE;
    this->_foregroundColor = QColor(Qt::black);
    this->_backgroundColor = QColor(Qt::white);
    this->_syntaxHighlight = true;
}

void finUiEdtrConfig::loadFromSettings()
{
    this->reset();

    QSettings *settings = _createSettings();
    QString familystr = settings->value(_SETTINGS_FONT_FAMILY_KEY, this->_fontFamily).toString();
    if ( !familystr.isEmpty() )
        this->_fontFamily = familystr;

    bool ok = false;
    double sizeval = settings->value(_SETTINGS_FONT_SIZE_KEY, this->_fontSize).toDouble(&ok);
    if ( ok && sizeval > 0.0 )
        this->_fontSize = sizeval;

    QString fgstr = this->_foregroundColor.name(QColor::HexArgb);
    QColor fgcolor(settings->value(_SETTINGS_FG_COLOR_KEY, fgstr).toString());
    if ( fgcolor.isValid() )
        this->_foregroundColor = fgcolor;

    QString bgstr = this->_backgroundColor.name(QColor::HexArgb);
    QColor bgcolor(settings->value(_SETTINGS_BG_COLOR_KEY, bgstr).toString());
    if ( bgcolor.isValid() )
        this->_backgroundColor = bgcolor;

    this->_syntaxHighlight = settings->value(_SETTINGS_SYNTAX_HL_KEY, this->_syntaxHighlight).toBool();

    delete settings;
}

void finUiEdtrConfig::saveToSettings() const
{
    QSettings *settings = _createSettings();
    settings->setValue(_SETTINGS_FONT_FAMILY_KEY, this->_fontFamily);
    settings->setValue(_SETTINGS_FONT_SIZE_KEY, this->_fontSize);
    settings->setValue(_SETTINGS_FG_COLOR_KEY, this->_foregroundColor.name(QColor::HexArgb));
    settings->setValue(_SETTINGS_BG_COLOR_KEY, this->_backgroundColor.name(QColor::HexArgb));
    settings->setValue(_SETTINGS_SYNTAX_HL_KEY, this->_syntaxHighlight);
    settings->sync();
    delete settings;
}

const QString &finUiEdtrConfig::getFontFamily() const
{
    return this->_fontFamily;
}

void finUiEdtrConfig::setFontFamily(const QString &family)
{
    this->_fontFamily = family;
}

qreal finUiEdtrConfig::getFontSize() const
{
    return this->_fontSize;
}

void finUiEdtrConfig::setFontSize(qreal size)
{
    this->_fontSize = size;
}

const QColor &finUiEdtrConfig::getForegroundColor() const
{
    return this->_foregroundColor;
}

void finUiEdtrConfig::setForegroundColor(const QColor &color)
{
    this->_foregroundColor = color;
}

const QColor &finUiEdtrConfig::getBackgroundColor() const
{
    return this->_backgroundColor;
}

void finUiEdtrConfig::setBackgroundColor(const QColor &color)
{
    this->_backgroundColor = color;
}

bool finUiEdtrConfig::isSyntaxHighlightEnabled() const
{
    return this->_syntaxHighlight;
}

void finUiEdtrConfig::setSyntaxHighlightEnabled(bool enabled)
{
    this->_syntaxHighlight = enabled;
}
