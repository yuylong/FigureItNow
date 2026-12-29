/*-
 * GNU GENERAL PUBLIC LICENSE, version 3
 * See LICENSE file for detail.
 *
 * Author: Yulong Yu
 * Copyright(c) 2026 Yulong Yu. All rights reserved.
 */

/*! \file finUiLanguageManager.h
 *  \brief Declaration of the UI language manager singleton.
 *
 *  This file declares finUiLanguageManager, which owns the application and Qt translators, lists
 *  available UI languages, and persists the selected language through QSettings.
 */

#ifndef FINUILANGUAGEMANAGER_H
#define FINUILANGUAGEMANAGER_H

#include <QList>
#include <QString>


class QTranslator;

/*!
 * \brief The finUiLanguageManager class owns the application and Qt translators and remembers the user's UI language.
 *
 * The translation sources live in translations/figureitnow7_<locale>.ts. Both build systems compile them into
 * figureitnow7_<locale>.qm and embed the result under ":/i18n", so switching the language does not need any file on
 * disk beside the executable itself. The selected language is stored through QSettings in an INI file below
 * QStandardPaths::AppConfigLocation, under the key "ui/language". A missing (or unparsable) value means
 * finUiLanguageManager::LANG_SYSTEM, i.e. follow the system locale, which is also the default.
 *
 * The manager is a process wide singleton created on first use. It must be created after QApplication has been
 * constructed, because it installs the translators into the application object.
 */
class finUiLanguageManager
{
public:
    /*!
     * \brief The Language enum lists the UI languages offered to the user.
     */
    enum Language {
        LANG_SYSTEM = 0,            //!< Follow the system locale.
        LANG_ENGLISH,               //!< English (United States).
        LANG_SIMPLIFIED_CHINESE,    //!< Chinese (Simplified, China).
        LANG_TRADITIONAL_CHINESE,   //!< Chinese (Traditional, Taiwan).
        LANG_JAPANESE               //!< Japanese (Japan).
    };

    /*!
     * \brief The LanguageInfo struct describes one entry of the language menu.
     */
    struct LanguageInfo {
        Language lang;           //!< The language this entry selects.
        QString code;            //!< The locale code, such as "zh_CN"; empty for LANG_SYSTEM.
        QString nativeName;      //!< The name written in its own language; empty for LANG_SYSTEM.
    };

    /*!
     *  \brief Returns the process-wide language manager instance, creating it on first use.
     *
     *  The instance must be requested after QApplication has been constructed, because it installs the
     *  translators into the application object.
     *
     *  \return The shared language manager singleton.
     */
    static finUiLanguageManager *getInstance();

    /*!
     *  \brief Returns the UI languages offered to the user, in menu order.
     *  \return List of language descriptors beginning with \ref LANG_SYSTEM.
     */
    static const QList<LanguageInfo> &getAvailableLanguages();

    /*!
     *  \brief Returns the locale code of a language.
     *  \param lang  Language whose locale code should be returned.
     *  \return Locale code such as \c "zh_CN", or an empty string for \ref LANG_SYSTEM and unknown values.
     */
    static QString getLanguageCode(Language lang);

    /*!
     *  \brief Resolves a locale code back to a language value.
     *  \param code  Locale code to resolve.
     *  \return Matching language, or \ref LANG_SYSTEM when \a code is empty or unknown.
     */
    static Language getLanguageFromCode(const QString &code);

    /*! \brief Returns the language currently applied to the application. */
    Language getLanguage() const;
    /*!
     *  \brief Returns the concrete language actually applied to the application.
     *
     *  Unlike \ref getLanguage, this never returns \ref LANG_SYSTEM: the system default is resolved to the
     *  matching supported language, or to \ref LANG_ENGLISH when the system locale has no translation.
     *
     *  \return The effective UI language.
     */
    Language getEffectiveLanguage() const;
    /*! \brief Returns the language persisted in the settings file. */
    Language getSavedLanguage() const;

    /*!
     *  \brief Applies a language immediately and stores it in the settings file.
     *
     *  Emits QEvent::LanguageChange so that widgets can retranslate themselves.
     *
     *  \param lang  Language to apply.
     */
    void applyLanguage(Language lang);
    /*! \brief Applies the language read from the settings file, falling back to the system locale. */
    void applySavedLanguage();

    /*! \brief Returns the path of the INI file that stores the selected language. */
    QString getSettingsFilePath() const;

private:
    /*! \brief Constructs the manager with no language applied. */
    explicit finUiLanguageManager();
    /*! \brief Removes the installed translators and releases them. */
    ~finUiLanguageManager();

    /*! \brief Copy construction is disabled because the manager is a singleton. */
    finUiLanguageManager(const finUiLanguageManager &other) = delete;
    /*! \brief Copy assignment is disabled because the manager is a singleton. */
    finUiLanguageManager &operator=(const finUiLanguageManager &other) = delete;

    /*!
     *  \brief Installs the Qt and application translators for a language.
     *
     *  Both QCoreApplication::removeTranslator() and QCoreApplication::installTranslator() post a
     *  QEvent::LanguageChange to every existing widget, which is where the widgets retranslate themselves.
     *  During startup no widget exists yet, so the first call only makes the translations available.
     *
     *  \param lang  Language whose translations should be loaded.
     */
    void _installTranslators(Language lang);
    /*!
     *  \brief Persists a language selection in the settings file.
     *
     *  \ref LANG_SYSTEM is stored as "no value" rather than as an explicit "system" marker, so that the
     *  application keeps following the system locale, including later changes of it.
     *
     *  \param lang  Language to store.
     */
    void _saveLanguage(Language lang) const;

    QTranslator *_qtTranslator; //!< Translator for the Qt base translations, or \c nullptr when not installed.
    QTranslator *_appTranslator; //!< Translator for the application translations, or \c nullptr when not installed.
    Language _language;         //!< Language selected by the user, which may be \ref LANG_SYSTEM.
    Language _effectiveLanguage; //!< Concrete language installed, never \ref LANG_SYSTEM.
};

#endif // FINUILANGUAGEMANAGER_H
