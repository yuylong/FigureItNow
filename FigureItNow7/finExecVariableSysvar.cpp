/*-
 * GNU GENERAL PUBLIC LICENSE, version 3
 * See LICENSE file for detail.
 *
 * Author: Yulong Yu
 * Copyright(c) 2015-2026 Yulong Yu. All rights reserved.
 */

/*! \file finExecVariableSysvar.cpp
 *  \brief Implementation of FIN built-in system variables.
 *
 *  Defines generators for numeric constants, unit prefixes, mathematical constants, and application metadata
 *  variables installed into the root execution environment.
 */

#include <qmath.h>
#include <QString>
#include <memory>

#include "finExecVariable.h"
#include "finExecEnvironment.h"
#include "finVersion.h"


static finExecVariable *_sysvar_nil();
static finExecVariable *_sysvar_pi();
static finExecVariable *_sysvar_e();

static finExecVariable *_sysvar_kilo();
static finExecVariable *_sysvar_million();
static finExecVariable *_sysvar_billion();
static finExecVariable *_sysvar_trillion();
static finExecVariable *_sysvar_quarter();
static finExecVariable *_sysvar_percent();
static finExecVariable *_sysvar_permille();
static finExecVariable *_sysvar_ppm();
static finExecVariable *_sysvar_ppb();

static finExecVariable *_sysvar_pythagoras_const();
static finExecVariable *_sysvar_theodorus_const();
static finExecVariable *_sysvar_euler_mascheroni_const();
static finExecVariable *_sysvar_golden_ratio();
static finExecVariable *_sysvar_golden_ratio_conjugate();
static finExecVariable *_sysvar_meissel_mertens_const();
static finExecVariable *_sysvar_bernsteins_const();
static finExecVariable *_sysvar_gauss_kuzmin_wirsing_const();
static finExecVariable *_sysvar_hafner_sarnak_mccurley_const();
static finExecVariable *_sysvar_landaus_const();
static finExecVariable *_sysvar_omega_const();
static finExecVariable *_sysvar_golomb_dickman_const();
static finExecVariable *_sysvar_cahens_const();
static finExecVariable *_sysvar_twin_prime_const();
static finExecVariable *_sysvar_laplace_limit();
static finExecVariable *_sysvar_embree_trefethen_const();
static finExecVariable *_sysvar_landau_ramanujan_const();
static finExecVariable *_sysvar_alladi_grinstead_const();
static finExecVariable *_sysvar_prime_quad_bruns_const();
static finExecVariable *_sysvar_catalans_const();
static finExecVariable *_sysvar_legendres_const();
static finExecVariable *_sysvar_lengyels_const();
static finExecVariable *_sysvar_viswanaths_const();
static finExecVariable *_sysvar_aperys_const();
static finExecVariable *_sysvar_conways_const();
static finExecVariable *_sysvar_mills_const();
static finExecVariable *_sysvar_plastic_const();
static finExecVariable *_sysvar_ramanujan_soldner_const();
static finExecVariable *_sysvar_backhouses_const();
static finExecVariable *_sysvar_porters_const();
static finExecVariable *_sysvar_liebs_sqr_ice_const();
static finExecVariable *_sysvar_erdos_borwein_const();
static finExecVariable *_sysvar_nivens_const();
static finExecVariable *_sysvar_twin_primes_bruns_const();
static finExecVariable *_sysvar_universal_parabolic_const();
static finExecVariable *_sysvar_feigenbaum_const_2nd();
static finExecVariable *_sysvar_sierpinskis_const();
static finExecVariable *_sysvar_khinchins_const();
static finExecVariable *_sysvar_fransen_robinson_const();
static finExecVariable *_sysvar_levys_const();
static finExecVariable *_sysvar_reciprocal_fibonacci_const();
static finExecVariable *_sysvar_feigenbaum_const();

static finExecVariable *_sysvar_app_name();
static finExecVariable *_sysvar_app_prime_version();
static finExecVariable *_sysvar_app_version();
static finExecVariable *_sysvar_app_author();

typedef finExecVariable *(*_finSysvarGencall)();

_finSysvarGencall _finSysvarGencallList[] = {
    _sysvar_nil,
    _sysvar_pi,
    _sysvar_e,

    _sysvar_kilo,
    _sysvar_million,
    _sysvar_billion,
    _sysvar_trillion,
    _sysvar_quarter,
    _sysvar_percent,
    _sysvar_permille,
    _sysvar_ppm,
    _sysvar_ppb,

    _sysvar_pythagoras_const,
    _sysvar_theodorus_const,
    _sysvar_euler_mascheroni_const,
    _sysvar_golden_ratio,
    _sysvar_golden_ratio_conjugate,
    _sysvar_meissel_mertens_const,
    _sysvar_bernsteins_const,
    _sysvar_gauss_kuzmin_wirsing_const,
    _sysvar_hafner_sarnak_mccurley_const,
    _sysvar_landaus_const,
    _sysvar_omega_const,
    _sysvar_golomb_dickman_const,
    _sysvar_cahens_const,
    _sysvar_twin_prime_const,
    _sysvar_laplace_limit,
    _sysvar_embree_trefethen_const,
    _sysvar_landau_ramanujan_const,
    _sysvar_alladi_grinstead_const,
    _sysvar_prime_quad_bruns_const,
    _sysvar_catalans_const,
    _sysvar_legendres_const,
    _sysvar_lengyels_const,
    _sysvar_viswanaths_const,
    _sysvar_aperys_const,
    _sysvar_conways_const,
    _sysvar_mills_const,
    _sysvar_plastic_const,
    _sysvar_ramanujan_soldner_const,
    _sysvar_backhouses_const,
    _sysvar_porters_const,
    _sysvar_liebs_sqr_ice_const,
    _sysvar_erdos_borwein_const,
    _sysvar_nivens_const,
    _sysvar_twin_primes_bruns_const,
    _sysvar_universal_parabolic_const,
    _sysvar_feigenbaum_const_2nd,
    _sysvar_sierpinskis_const,
    _sysvar_khinchins_const,
    _sysvar_fransen_robinson_const,
    _sysvar_levys_const,
    _sysvar_reciprocal_fibonacci_const,
    _sysvar_feigenbaum_const,

    _sysvar_app_name,
    _sysvar_app_prime_version,
    _sysvar_app_version,
    _sysvar_app_author,
    nullptr
};

void
finExecVariable::installSystemVariables(finExecEnvironment *rootenv)
{
    if ( rootenv == nullptr )
        finThrow(finErrorKits::EC_NULL_POINTER, "Cannot install system variables into a null environment.");

    for ( int i = 0; _finSysvarGencallList[i] != nullptr; i++ ) {
        finExecVariable *curvar = _finSysvarGencallList[i]();
        if ( curvar == nullptr )
            finThrow(finErrorKits::EC_OUT_OF_MEMORY, "Cannot create a system variable.");

        finErrorCode errcode = rootenv->addVariable(curvar);
        if ( finErrorKits::isErrorResult(errcode) ) {
            delete curvar;
            finThrow(errcode, "Cannot install a system variable.");
        }
    }
}

/*!
 *  \brief Returns the system variable \c NIL, which holds the null value.
 *  \return Newly created read-only variable, or \c nullptr on allocation failure.
 */
static finExecVariable *_sysvar_nil()
{
    auto retvar = std::make_unique<finExecVariable>();
    if ( retvar == nullptr )
        return nullptr;

    retvar->setName(QString("NIL"));
    retvar->setType(finExecVariable::TP_NULL);

    retvar->setLeftValue();
    retvar->setWriteProtected();
    return retvar.release();
}

/*!
 *  \brief Creates a read-only numeric system variable.
 *  \param name  Name of the created system variable.
 *  \param val  Value assigned to the created system variable.
 *  \return Newly created read-only variable, or \c nullptr on allocation failure.
 */
static inline finExecVariable *
_sysvar_gen_num_var(const QString &name, double val)
{
    auto retvar = std::make_unique<finExecVariable>();
    if ( retvar == nullptr )
        return nullptr;

    retvar->setName(name);
    retvar->setType(finExecVariable::TP_NUMERIC);
    retvar->setNumericValue(val);

    retvar->setLeftValue();
    retvar->setWriteProtected();
    return retvar.release();
}

/*!
 *  \brief Creates a read-only string system variable.
 *  \param name  Name of the created system variable.
 *  \param val  Value assigned to the created system variable.
 *  \return Newly created read-only variable, or \c nullptr on allocation failure.
 */
static inline finExecVariable *
_sysvar_gen_str_var(const QString &name, const QString &val)
{
    auto retvar = std::make_unique<finExecVariable>();
    if ( retvar == nullptr )
        return nullptr;

    retvar->setName(name);
    retvar->setType(finExecVariable::TP_STRING);
    retvar->setStringValue(val);

    retvar->setLeftValue();
    retvar->setWriteProtected();
    return retvar.release();
}

/*!
 *  \brief Returns the system variable \c PI.
 *  \return Newly created read-only variable, or \c nullptr on allocation failure.
 */
static finExecVariable *_sysvar_pi()
{
    return _sysvar_gen_num_var(QString("PI"), M_PI);
}

/*!
 *  \brief Returns the system variable \c E.
 *  \return Newly created read-only variable, or \c nullptr on allocation failure.
 */
static finExecVariable *_sysvar_e()
{
    return _sysvar_gen_num_var(QString("E"), M_E);
}

/*!
 *  \brief Returns the system variable \c KILO.
 *  \return Newly created read-only variable, or \c nullptr on allocation failure.
 */
static finExecVariable *_sysvar_kilo()
{
    return _sysvar_gen_num_var(QString("KILO"), 1000.0);
}

/*!
 *  \brief Returns the system variable \c MILLION.
 *  \return Newly created read-only variable, or \c nullptr on allocation failure.
 */
static finExecVariable *_sysvar_million()
{
    return _sysvar_gen_num_var(QString("MILLION"), 1.0e+6);
}

/*!
 *  \brief Returns the system variable \c BILLION.
 *  \return Newly created read-only variable, or \c nullptr on allocation failure.
 */
static finExecVariable *_sysvar_billion()
{
    return _sysvar_gen_num_var(QString("BILLION"), 1.0e+9);
}

/*!
 *  \brief Returns the system variable \c TRILLION.
 *  \return Newly created read-only variable, or \c nullptr on allocation failure.
 */
static finExecVariable *_sysvar_trillion()
{
    return _sysvar_gen_num_var(QString("TRILLION"), 1.0e+12);
}

/*!
 *  \brief Returns the system variable \c QUARTER.
 *  \return Newly created read-only variable, or \c nullptr on allocation failure.
 */
static finExecVariable *_sysvar_quarter()
{
    return _sysvar_gen_num_var(QString("QUARTER"), 0.25);
}

/*!
 *  \brief Returns the system variable \c PERCENT.
 *  \return Newly created read-only variable, or \c nullptr on allocation failure.
 */
static finExecVariable *_sysvar_percent()
{
    return _sysvar_gen_num_var(QString("PERCENT"), 0.01);
}

/*!
 *  \brief Returns the system variable \c PERMILLE.
 *  \return Newly created read-only variable, or \c nullptr on allocation failure.
 */
static finExecVariable *_sysvar_permille()
{
    return _sysvar_gen_num_var(QString("PERMILLE"), 0.001);
}

/*!
 *  \brief Returns the system variable \c PPM.
 *  \return Newly created read-only variable, or \c nullptr on allocation failure.
 */
static finExecVariable *_sysvar_ppm()
{
    return _sysvar_gen_num_var(QString("PPM"), 1.0e-6);
}

/*!
 *  \brief Returns the system variable \c PPB.
 *  \return Newly created read-only variable, or \c nullptr on allocation failure.
 */
static finExecVariable *_sysvar_ppb()
{
    return _sysvar_gen_num_var(QString("PPB"), 1.0e-9);
}

/*!
 *  \brief Returns the system variable \c PYTHAGORAS_CONST.
 *  \return Newly created read-only variable, or \c nullptr on allocation failure.
 */
static finExecVariable *_sysvar_pythagoras_const()
{
    return _sysvar_gen_num_var(QString("PYTHAGORAS_CONST"), sqrt(2.0));
}

/*!
 *  \brief Returns the system variable \c THEODORUS_CONST.
 *  \return Newly created read-only variable, or \c nullptr on allocation failure.
 */
static finExecVariable *_sysvar_theodorus_const()
{
    return _sysvar_gen_num_var(QString("THEODORUS_CONST"), sqrt(3.0));
}

/*!
 *  \brief Returns the system variable \c EULER_MASCHERONI_CONST.
 *  \return Newly created read-only variable, or \c nullptr on allocation failure.
 */
static finExecVariable *_sysvar_euler_mascheroni_const()
{
    return _sysvar_gen_num_var(QString("EULER_MASCHERONI_CONST"), 0.57721566490153286060651209008240243);
}

/*!
 *  \brief Returns the system variable \c GOLDEN_RATIO.
 *  \return Newly created read-only variable, or \c nullptr on allocation failure.
 */
static finExecVariable *_sysvar_golden_ratio()
{
    return _sysvar_gen_num_var(QString("GOLDEN_RATIO"), 1.61803398874989484820458683436563811);
}

/*!
 *  \brief Returns the system variable \c GOLDEN_RATIO_CONJUGATE.
 *  \return Newly created read-only variable, or \c nullptr on allocation failure.
 */
static finExecVariable *_sysvar_golden_ratio_conjugate()
{
    return _sysvar_gen_num_var(QString("GOLDEN_RATIO_CONJUGATE"), 0.61803398874989484820458683436563811);
}

/*!
 *  \brief Returns the system variable \c MEISSEL_MERTENS_CONST.
 *  \return Newly created read-only variable, or \c nullptr on allocation failure.
 */
static finExecVariable *_sysvar_meissel_mertens_const()
{
    return _sysvar_gen_num_var(QString("MEISSEL_MERTENS_CONST"), 0.26149721284764278375542683860869585);
}

/*!
 *  \brief Returns the system variable \c BERNSTEINS_CONST.
 *  \return Newly created read-only variable, or \c nullptr on allocation failure.
 */
static finExecVariable *_sysvar_bernsteins_const()
{
    return _sysvar_gen_num_var(QString("BERNSTEINS_CONST"), 0.28016949902386913303);
}

/*!
 *  \brief Returns the system variable \c GAUSS_KUZMIN_WIRSING_CONST.
 *  \return Newly created read-only variable, or \c nullptr on allocation failure.
 */
static finExecVariable *_sysvar_gauss_kuzmin_wirsing_const()
{
    return _sysvar_gen_num_var(QString("GAUSS_KUZMIN_WIRSING_CONST"), 0.30366300289873265859744812190155623);
}

/*!
 *  \brief Returns the system variable \c HAFNER_SARNAK_MCCURLEY_CONST.
 *  \return Newly created read-only variable, or \c nullptr on allocation failure.
 */
static finExecVariable *_sysvar_hafner_sarnak_mccurley_const()
{
    return _sysvar_gen_num_var(QString("HAFNER_SARNAK_MCCURLEY_CONST"), 0.35323637185499598454351655043268201);
}

/*!
 *  \brief Returns the system variable \c LANDAUS_CONST.
 *  \return Newly created read-only variable, or \c nullptr on allocation failure.
 */
static finExecVariable *_sysvar_landaus_const()
{
    return _sysvar_gen_num_var(QString("LANDAUS_CONST"), 0.5);
}

/*!
 *  \brief Returns the system variable \c OMEGA_CONST.
 *  \return Newly created read-only variable, or \c nullptr on allocation failure.
 */
static finExecVariable *_sysvar_omega_const()
{
    return _sysvar_gen_num_var(QString("OMEGA_CONST"), 0.56714329040978387299996866221035554);
}

/*!
 *  \brief Returns the system variable \c GOLOMB_DICKMAN_CONST.
 *  \return Newly created read-only variable, or \c nullptr on allocation failure.
 */
static finExecVariable *_sysvar_golomb_dickman_const()
{
    return _sysvar_gen_num_var(QString("GOLOMB_DICKMAN_CONST"), 0.62432998854355087099293638310083724);
}

/*!
 *  \brief Returns the system variable \c CAHENS_CONST.
 *  \return Newly created read-only variable, or \c nullptr on allocation failure.
 */
static finExecVariable *_sysvar_cahens_const()
{
    return _sysvar_gen_num_var(QString("CAHENS_CONST"), 0.6434105462);
}

/*!
 *  \brief Returns the system variable \c TWIN_PRIME_CONST.
 *  \return Newly created read-only variable, or \c nullptr on allocation failure.
 */
static finExecVariable *_sysvar_twin_prime_const()
{
    return _sysvar_gen_num_var(QString("TWIN_PRIME_CONST"), 0.66016181584686957392781211001455577);
}

/*!
 *  \brief Returns the system variable \c LAPLACE_LIMIT.
 *  \return Newly created read-only variable, or \c nullptr on allocation failure.
 */
static finExecVariable *_sysvar_laplace_limit()
{
    return _sysvar_gen_num_var(QString("LAPLACE_LIMIT"), 0.66274341934918158097474209710925290);
}

/*!
 *  \brief Returns the system variable \c EMBREE_TREFETHEN_CONST.
 *  \return Newly created read-only variable, or \c nullptr on allocation failure.
 */
static finExecVariable *_sysvar_embree_trefethen_const()
{
    return _sysvar_gen_num_var(QString("EMBREE_TREFETHEN_CONST"), 0.70258);
}

/*!
 *  \brief Returns the system variable \c LANDAU_RAMANUJAN_CONST.
 *  \return Newly created read-only variable, or \c nullptr on allocation failure.
 */
static finExecVariable *_sysvar_landau_ramanujan_const()
{
    return _sysvar_gen_num_var(QString("LANDAU_RAMANUJAN_CONST"), 0.76422365358922066299069873125009232);
}

/*!
 *  \brief Returns the system variable \c ALLADI_GRINSTEAD_CONST.
 *  \return Newly created read-only variable, or \c nullptr on allocation failure.
 */
static finExecVariable *_sysvar_alladi_grinstead_const()
{
    return _sysvar_gen_num_var(QString("ALLADI_GRINSTEAD_CONST"), 0.8093940205);
}

/*!
 *  \brief Returns the system variable \c PRIME_QUAD_BRUNS_CONST.
 *  \return Newly created read-only variable, or \c nullptr on allocation failure.
 */
static finExecVariable *_sysvar_prime_quad_bruns_const()
{
    return _sysvar_gen_num_var(QString("PRIME_QUAD_BRUNS_CONST"), 0.87058838);
}

/*!
 *  \brief Returns the system variable \c CATALANS_CONST.
 *  \return Newly created read-only variable, or \c nullptr on allocation failure.
 */
static finExecVariable *_sysvar_catalans_const()
{
    return _sysvar_gen_num_var(QString("CATALANS_CONST"), 0.91596559417721901505460351493238411);
}

/*!
 *  \brief Returns the system variable \c LEGENDRES_CONST.
 *  \return Newly created read-only variable, or \c nullptr on allocation failure.
 */
static finExecVariable *_sysvar_legendres_const()
{
    return _sysvar_gen_num_var(QString("LEGENDRES_CONST"), 1.0);
}

/*!
 *  \brief Returns the system variable \c LENGYELS_CONST.
 *  \return Newly created read-only variable, or \c nullptr on allocation failure.
 */
static finExecVariable *_sysvar_lengyels_const()
{
    return _sysvar_gen_num_var(QString("LENGYELS_CONST"), 1.0986858055);
}

/*!
 *  \brief Returns the system variable \c VISWANATHS_CONST.
 *  \return Newly created read-only variable, or \c nullptr on allocation failure.
 */
static finExecVariable *_sysvar_viswanaths_const()
{
    return _sysvar_gen_num_var(QString("VISWANATHS_CONST"), 1.13198824);
}

/*!
 *  \brief Returns the system variable \c APERYS_CONST.
 *  \return Newly created read-only variable, or \c nullptr on allocation failure.
 */
static finExecVariable *_sysvar_aperys_const()
{
    return _sysvar_gen_num_var(QString("APERYS_CONST"), 1.20205690315959428539973816151144999);
}

/*!
 *  \brief Returns the system variable \c CONWAYS_CONST.
 *  \return Newly created read-only variable, or \c nullptr on allocation failure.
 */
static finExecVariable *_sysvar_conways_const()
{
    return _sysvar_gen_num_var(QString("CONWAYS_CONST"), 1.30357726903429639125709911215255189);
}

/*!
 *  \brief Returns the system variable \c MILLS_CONST.
 *  \return Newly created read-only variable, or \c nullptr on allocation failure.
 */
static finExecVariable *_sysvar_mills_const()
{
    return _sysvar_gen_num_var(QString("MILLS_CONST"), 1.30637788386308069046861449260260571);
}

/*!
 *  \brief Returns the system variable \c PLASTIC_CONST.
 *  \return Newly created read-only variable, or \c nullptr on allocation failure.
 */
static finExecVariable *_sysvar_plastic_const()
{
    return _sysvar_gen_num_var(QString("PLASTIC_CONST"), 1.32471795724474602596090885447809734);
}

/*!
 *  \brief Returns the system variable \c RAMANUJAN_SOLDNER_CONST.
 *  \return Newly created read-only variable, or \c nullptr on allocation failure.
 */
static finExecVariable *_sysvar_ramanujan_soldner_const()
{
    return _sysvar_gen_num_var(QString("RAMANUJAN_SOLDNER_CONST"), 1.45136923488338105028396848589202744);
}

/*!
 *  \brief Returns the system variable \c BACKHOUSES_CONST.
 *  \return Newly created read-only variable, or \c nullptr on allocation failure.
 */
static finExecVariable *_sysvar_backhouses_const()
{
    return _sysvar_gen_num_var(QString("BACKHOUSES_CONST"), 1.45607494858268967139959535111654356);
}

/*!
 *  \brief Returns the system variable \c PORTERS_CONST.
 *  \return Newly created read-only variable, or \c nullptr on allocation failure.
 */
static finExecVariable *_sysvar_porters_const()
{
    return _sysvar_gen_num_var(QString("PORTERS_CONST"), 1.4670780794);
}

/*!
 *  \brief Returns the system variable \c LIEBS_SQR_ICE_CONST.
 *  \return Newly created read-only variable, or \c nullptr on allocation failure.
 */
static finExecVariable *_sysvar_liebs_sqr_ice_const()
{
    return _sysvar_gen_num_var(QString("LIEBS_SQR_ICE_CONST"), 1.5396007178);
}

/*!
 *  \brief Returns the system variable \c ERDOS_BORWEIN_CONST.
 *  \return Newly created read-only variable, or \c nullptr on allocation failure.
 */
static finExecVariable *_sysvar_erdos_borwein_const()
{
    return _sysvar_gen_num_var(QString("ERDOS_BORWEIN_CONST"), 1.60669515241529176378330152319092458);
}

/*!
 *  \brief Returns the system variable \c NIVENS_CONST.
 *  \return Newly created read-only variable, or \c nullptr on allocation failure.
 */
static finExecVariable *_sysvar_nivens_const()
{
    return _sysvar_gen_num_var(QString("NIVENS_CONST"), 1.70521114010536776428855145343450816);
}

/*!
 *  \brief Returns the system variable \c TWIN_PRIMES_BRUNS_CONST.
 *  \return Newly created read-only variable, or \c nullptr on allocation failure.
 */
static finExecVariable *_sysvar_twin_primes_bruns_const()
{
    return _sysvar_gen_num_var(QString("TWIN_PRIMES_BRUNS_CONST"), 1.902160583104);
}

/*!
 *  \brief Returns the system variable \c UNIVERSAL_PARABOLIC_CONST.
 *  \return Newly created read-only variable, or \c nullptr on allocation failure.
 */
static finExecVariable *_sysvar_universal_parabolic_const()
{
    return _sysvar_gen_num_var(QString("UNIVERSAL_PARABOLIC_CONST"), 2.29558714939263807403429804918949039);
}

/*!
 *  \brief Returns the system variable \c FEIGENBAUM_CONST_2ND.
 *  \return Newly created read-only variable, or \c nullptr on allocation failure.
 */
static finExecVariable *_sysvar_feigenbaum_const_2nd()
{
    return _sysvar_gen_num_var(QString("FEIGENBAUM_CONST_2ND"), 2.50290787509589282228390287321821578);
}

/*!
 *  \brief Returns the system variable \c SIERPINSKIS_CONST.
 *  \return Newly created read-only variable, or \c nullptr on allocation failure.
 */
static finExecVariable *_sysvar_sierpinskis_const()
{
    return _sysvar_gen_num_var(QString("SIERPINSKIS_CONST"), 2.58498175957925321706589358738317116);
}

/*!
 *  \brief Returns the system variable \c KHINCHINS_CONST.
 *  \return Newly created read-only variable, or \c nullptr on allocation failure.
 */
static finExecVariable *_sysvar_khinchins_const()
{
    return _sysvar_gen_num_var(QString("KHINCHINS_CONST"), 2.68545200106530644530971483548179569);
}

/*!
 *  \brief Returns the system variable \c FRANSEN_ROBINSON_CONST.
 *  \return Newly created read-only variable, or \c nullptr on allocation failure.
 */
static finExecVariable *_sysvar_fransen_robinson_const()
{
    return _sysvar_gen_num_var(QString("FRANSEN_ROBINSON_CONST"), 2.80777024202851936522150118655777293);
}

/*!
 *  \brief Returns the system variable \c LEVYS_CONST.
 *  \return Newly created read-only variable, or \c nullptr on allocation failure.
 */
static finExecVariable *_sysvar_levys_const()
{
    return _sysvar_gen_num_var(QString("LEVYS_CONST"), 3.27582291872181115978768188245384386);
}

/*!
 *  \brief Returns the system variable \c RECIPROCAL_FIBONACCI_CONST.
 *  \return Newly created read-only variable, or \c nullptr on allocation failure.
 */
static finExecVariable *_sysvar_reciprocal_fibonacci_const()
{
    return _sysvar_gen_num_var(QString("RECIPROCAL_FIBONACCI_CONST"), 3.35988566624317755317201130291892717);
}

/*!
 *  \brief Returns the system variable \c FEIGENBAUM_CONST.
 *  \return Newly created read-only variable, or \c nullptr on allocation failure.
 */
static finExecVariable *_sysvar_feigenbaum_const()
{
    return _sysvar_gen_num_var(QString("FEIGENBAUM_CONST"), 4.66920160910299067185320382046620161);
}

/*!
 *  \brief Returns the system variable \c APP_NAME.
 *  \return Newly created read-only variable, or \c nullptr on allocation failure.
 */
static finExecVariable *_sysvar_app_name()
{
    return _sysvar_gen_str_var(QString("APP_NAME"), QString("FigureItNow"));
}

/*!
 *  \brief Returns the system variable \c APP_PRIME_VER.
 *  \return Newly created read-only variable, or \c nullptr on allocation failure.
 */
static finExecVariable *_sysvar_app_prime_version()
{
    return _sysvar_gen_str_var(QString("APP_PRIME_VER"), QString("7"));
}

/*!
 *  \brief Returns the system variable \c APP_VERSION.
 *  \return Newly created read-only variable, or \c nullptr on allocation failure.
 */
static finExecVariable *_sysvar_app_version()
{
    return _sysvar_gen_str_var(QString("APP_VERSION"), finVersionTools::currentVersionString());
}

/*!
 *  \brief Returns the system variable \c APP_AUTHOR.
 *  \return Newly created read-only variable, or \c nullptr on allocation failure.
 */
static finExecVariable *_sysvar_app_author()
{
    return _sysvar_gen_str_var(QString("APP_AUTHOR"), QString("Yulong Yu"));
}
