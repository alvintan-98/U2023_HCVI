/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

//------------------------------------------------------------------------------
// StiUnitConvert provides a scheme for storing values in one set of "base" units,
// and then converting them to a "user" units for display.
//
// This scheme prevents cumulative conversion errors due to cyclic unit conversions.
// This class can also be used in conjunction with StiStringTranslate and the 
// string table, to get a set of strings that indicate the unit.
//
// This class is completly static.
//------------------------------------------------------------------------------


#include "UnitConvert.h"

StiUnitConvert::StiUnitConvert()
{
}

StiUnitConvert::~StiUnitConvert()
{
}

STI_UNITS StiUnitConvert::FindBestMetricDisplay (double value, STI_UNITS userUnits)
{
//------------------------------------------------------------------------------
// From the value, figure out which is the best metric display units to use for
// the user.
//------------------------------------------------------------------------------
    if (value != INVALID_FLOAT)
    {
        int i;
        int numUnits = 0;
        double target;
        bool pos = value > 0.0;
        if (userUnits >= U_V && userUnits <= U_fH)
            numUnits = 10;
        STI_UNITS baseUnits = FindBaseFromUserUnits(userUnits);
        if (baseUnits == U_s)
            numUnits = 6;
        for (i = 1 ; i < numUnits ; i++)
        {
            target = ConvertToUser(value, (STI_UNITS) (baseUnits + i));
            if (pos)
            {
                if (target < 1000.0 && target >= 1.0)
                    userUnits = (STI_UNITS) (baseUnits + i);
            }
            else
                if (target > -1000.0 && target <= -1.0)
                    userUnits = (STI_UNITS) (baseUnits + i);
        }
    }
    return userUnits;
}

STI_UNITS StiUnitConvert::FindBaseFromUserUnits (STI_UNITS userUnits)
{
    STI_UNITS baseUnits = U_NULL;

    switch (userUnits)
    {
        case U_V:                   // Volts DC----------------Metric Engineering units
        case U_TV:
        case U_GV:
        case U_MV:
        case U_kV:
        case U_mV:
        case U_uV:
        case U_nV:
        case U_pV:
        case U_fV:
            baseUnits = U_V;
            break;
        case U_Vrms:                // Volts rms----------------Metric Engineering units
        case U_TVrms:
        case U_GVrms:
        case U_MVrms:
        case U_kVrms:
        case U_mVrms:
        case U_uVrms:
        case U_nVrms:
        case U_pVrms:
        case U_fVrms:
            baseUnits = U_Vrms;
            break;
        case U_Vpp:                 // Volts Peak to Peak ------Metric Engineering units
        case U_TVpp:
        case U_GVpp:
        case U_MVpp:
        case U_kVpp:
        case U_mVpp:
        case U_uVpp:
        case U_nVpp:
        case U_pVpp:
        case U_fVpp:
            baseUnits = U_Vpp;
            break;
        case U_Vpk:                 // Volts Peak (Max)---------Metric Engineering units
        case U_TVpk:
        case U_GVpk:
        case U_MVpk:
        case U_kVpk:
        case U_mVpk:
        case U_uVpk:
        case U_nVpk:
        case U_pVpk:
        case U_fVpk:
            baseUnits = U_Vpk;
            break;
        case U_A:                   // Amps DC----------------Metric Engineering units
        case U_TA:
        case U_GA:
        case U_MA:
        case U_kA:
        case U_mA:
        case U_uA:
        case U_nA:
        case U_pA:
        case U_fA:
            baseUnits = U_A;
            break;
        case U_Arms:                // Amps rms----------------Metric Engineering units
        case U_TArms:
        case U_GArms:
        case U_MArms:
        case U_kArms:
        case U_mArms:
        case U_uArms:
        case U_nArms:
        case U_pArms:
        case U_fArms:
            baseUnits = U_Arms;
            break;
        case U_App:                 // Amps Peak to Peak ------Metric Engineering units
        case U_TApp:
        case U_GApp:
        case U_MApp:
        case U_kApp:
        case U_mApp:
        case U_uApp:
        case U_nApp:
        case U_pApp:
        case U_fApp:
            baseUnits = U_App;
            break;
        case U_Apk:                 // Amps Peak (Max)---------Metric Engineering units
        case U_TApk:
        case U_GApk:
        case U_MApk:
        case U_kApk:
        case U_mApk:
        case U_uApk:
        case U_nApk:
        case U_pApk:
        case U_fApk:
            baseUnits = U_Apk;
            break;
        case U_W:                   // Watts-------------------Metric Engineering units
        case U_TW:
        case U_GW:
        case U_MW:
        case U_kW:
        case U_mW:
        case U_uW:
        case U_nW:
        case U_pW:
        case U_fW:
            baseUnits = U_W;
            break;
        case U_Hz:                  // Hertz------------------Metric Engineering units
        case U_THz:
        case U_GHz:
        case U_MHz:
        case U_kHz:
        case U_mHz:
        case U_uHz:
        case U_nHz:
        case U_pHz:
        case U_fHz:
            baseUnits = U_Hz;
            break;
        case U_Ohms:                // Ohms-------------------Metric Engineering units
        case U_TOhms:
        case U_GOhms:
        case U_MOhms:
        case U_kOhms:
        case U_mOhms:
        case U_uOhms:
        case U_nOhms:
        case U_pOhms:
        case U_fOhms:
            baseUnits = U_Ohms;
            break;
        case U_Siemens:             // Siemens ------------- Conductance, SI
            baseUnits = U_Siemens;
            break;
        case U_F:                   // Faradays---------------Metric Engineering units
        case U_TF:
        case U_GF:
        case U_MF:
        case U_kF:
        case U_mF:
        case U_uF:
        case U_nF:
        case U_pF:
        case U_fF:
            baseUnits = U_F;
            break;
        case U_H:                   // Henrys-----------------Metric Engineering units
        case U_TH:
        case U_GH:
        case U_MH:
        case U_kH:
        case U_mH:
        case U_uH:
        case U_nH:
        case U_pH:
        case U_fH:
            baseUnits = U_H;
            break;
        case U_psi:
        case U_bar:
            baseUnits = U_psi;
            break;
        case U_deg_C:
        case U_deg_F:
            baseUnits = U_deg_C;
            break;
        case U_rad:
        case U_deg:
        case U_mdeg:
        case U_udeg:
        case U_mrad:
        case U_urad:
            baseUnits = U_rad;
            break;
        case U_m:
        case U_mm:
        case U_cm:
        case U_in:
        case U_ft:
            baseUnits = U_m;
            break;
        case U_m_PER_s:
        case U_ft_PER_s:
            baseUnits = U_m_PER_s;
            break;
        case U_rad_PER_s:
        case U_deg_PER_s:
            baseUnits = U_rad_PER_s;
            break;
        case U_s:
        case U_ms:
        case U_us:
        case U_ns:
        case U_ps:
        case U_fs:
        case U_min:
        case U_cy_60:
        case U_cy_50:
            baseUnits = U_s;
            break;
    	case U_PERCENT:
    	    baseUnits = U_PERCENT;
            break;
	    case U_ppm:
            baseUnits = U_ppm;
            break;
        case U_dB:
            baseUnits = U_dB;
            break;
        case U_dBm:
            baseUnits = U_dBm;
            break;
        case U_dBm_PER_Hz:
            baseUnits = U_dBm_PER_Hz;
            break;
        case U_dBw:
            baseUnits = U_dBw;
            break;
        case U_dBc:
            baseUnits = U_dBc;
            break;
        case U_dBc_PER_Hz:
            baseUnits = U_dBc_PER_Hz;
            break;
        default:
            baseUnits = U_NULL;
    }
    return baseUnits;
}

//..............................................................................
double StiUnitConvert::ConvertUnits(double origUnit, STI_UNITS userUnitId,
                             bool baseToUserFlag /*= TRUE*/)
{
    if (origUnit != INVALID_FLOAT) {
        switch (userUnitId)
        {
//          case U_V:                   // Volts DC----------------Metric Engineering units
            case U_TV:
            case U_GV:
            case U_MV:
            case U_kV:
            case U_mV:
            case U_uV:
            case U_nV:
            case U_pV:
            case U_fV:
//          case U_Vrms:                // Volts rms----------------Metric Engineering units
            case U_TVrms:
            case U_GVrms:
            case U_MVrms:
            case U_kVrms:
            case U_mVrms:
            case U_uVrms:
            case U_nVrms:
            case U_pVrms:
            case U_fVrms:
//          case U_Vpp:                 // Volts Peak to Peak ------Metric Engineering units
            case U_TVpp:
            case U_GVpp:
            case U_MVpp:
            case U_kVpp:
            case U_mVpp:
            case U_uVpp:
            case U_nVpp:
            case U_pVpp:
            case U_fVpp:
//          case U_Vpk:                 // Volts Peak (Max)---------Metric Engineering units
            case U_TVpk:
            case U_GVpk:
            case U_MVpk:
            case U_kVpk:
            case U_mVpk:
            case U_uVpk:
            case U_nVpk:
            case U_pVpk:
            case U_fVpk:
//          case U_A:                   // Amps DC----------------Metric Engineering units
            case U_TA:
            case U_GA:
            case U_MA:
            case U_kA:
            case U_mA:
            case U_uA:
            case U_nA:
            case U_pA:
            case U_fA:
//          case U_Arms:                // Amps rms----------------Metric Engineering units
            case U_TArms:
            case U_GArms:
            case U_MArms:
            case U_kArms:
            case U_mArms:
            case U_uArms:
            case U_nArms:
            case U_pArms:
            case U_fArms:
//          case U_App:                 // Amps Peak to Peak ------Metric Engineering units
            case U_TApp:
            case U_GApp:
            case U_MApp:
            case U_kApp:
            case U_mApp:
            case U_uApp:
            case U_nApp:
            case U_pApp:
            case U_fApp:
//          case U_Apk:                 // Amps Peak (Max)---------Metric Engineering units
            case U_TApk:
            case U_GApk:
            case U_MApk:
            case U_kApk:
            case U_mApk:
            case U_uApk:
            case U_nApk:
            case U_pApk:
            case U_fApk:
//          case U_W:                   // Watts-------------------Metric Engineering units
            case U_TW:
            case U_GW:
            case U_MW:
            case U_kW:
            case U_mW:
            case U_uW:
            case U_nW:
            case U_pW:
            case U_fW:
//          case U_Hz:                  // Hertz------------------Metric Engineering units
            case U_THz:
            case U_GHz:
            case U_MHz:
            case U_kHz:
            case U_mHz:
            case U_uHz:
            case U_nHz:
            case U_pHz:
            case U_fHz:
//          case U_Ohms:                // Ohms-------------------Metric Engineering units
            case U_TOhms:
            case U_GOhms:
            case U_MOhms:
            case U_kOhms:
            case U_mOhms:
            case U_uOhms:
            case U_nOhms:
            case U_pOhms:
            case U_fOhms:
//          case U_F:                   // Faradays---------------Metric Engineering units
            case U_TF:
            case U_GF:
            case U_MF:
            case U_kF:
            case U_mF:
            case U_uF:
            case U_nF:
            case U_pF:
            case U_fF:
//          case U_H:                   // Henrys-----------------Metric Engineering units
            case U_TH:
            case U_GH:
            case U_MH:
            case U_kH:
            case U_mH:
            case U_uH:
            case U_nH:
            case U_pH:
            case U_fH:
///          case U_s:                   // Time (Partial)
            case U_ms:
            case U_us:
            case U_ns:
            case U_ps:
            case U_fs:
//            case U_m:                   // Distance (Partial)
            case U_cm:
            case U_mm:
//            case U_deg:                 // Rotation (phase) (Partial)
            case U_mdeg:
            case U_udeg:
//            case U_rad:                 // Rotation (phase) (Partial)
            case U_mrad:
            case U_urad:
                return ConvertMetric(userUnitId, origUnit, baseToUserFlag);
//            case U_psi:
//            case U_bar:
//                return ConvertPressure(userUnitId, origUnit, baseToUserFlag);
//            case U_deg_C:
//            case U_deg_F:
//                return ConvertTemperature(userUnitId, origUnit, baseToUserFlag);
//            case U_rad:
//            case U_deg:
//                return ConvertRotation(userUnitId, origUnit, baseToUserFlag);
//            case U_m:
//            case U_mm:
//            case U_cm:
//            case U_in:
//            case U_ft:
//                return ConvertDistance(userUnitId, origUnit, baseToUserFlag);
//            case U_m_PER_s:
//            case U_ft_PER_s:
//                return ConvertLinearVelocity (userUnitId, origUnit, baseToUserFlag);
//            case U_rad_PER_s:
//            case U_deg_PER_s:
//                return ConvertRotaryVelocity (userUnitId, origUnit, baseToUserFlag);
//          case U_s:
//          case U_ms:
//          case U_us:
//          case U_ns:
//          case U_ps:
//          case U_fs:
            case U_min:
            case U_cy_60:
            case U_cy_50:
                return ConvertTime (userUnitId, origUnit, baseToUserFlag);
            default:
                return origUnit;
        }
    }

    return INVALID_FLOAT;
}

//..............................................................................
double StiUnitConvert::ConvertToUser(double baseUnit, STI_UNITS userUnitId)
{
//If BASE_UNITS are unknown convert the base unit from the User Unit. NOTE:
//This will be slightly slower than ConvertBaseToUser due to a larger switch
//statement
    return ConvertUnits(baseUnit, userUnitId, 1);
}

//..............................................................................
double StiUnitConvert::ConvertToBase(double userUnit, STI_UNITS userUnitId)
{
//If BASE_UNITS are unknown convert the user unit to the base Unit. NOTE:
//This will be slightly slower than ConvertUserToBase due to a larger switch
//statement
    return ConvertUnits(userUnit, userUnitId, 0);
}

//------------------------------------------------------------------------------
double StiUnitConvert::ConvertMetric(STI_UNITS userUnitId, double origUnit, bool baseToUser)
{
//Converts the all metric engineering based units
    double fillUnit = INVALID_FLOAT;
    switch (userUnitId)
    {
        case U_fV:
        case U_fVrms:
        case U_fVpp:
        case U_fVpk:
        case U_fA:
        case U_fArms:
        case U_fApp:
        case U_fApk:
        case U_fW:
        case U_fHz:
        case U_fOhms:
        case U_fF:
        case U_fH:
        case U_fs:
            if (baseToUser)
                fillUnit = origUnit * 1e+15;
            else
                fillUnit = origUnit * 1e-15;
            break;
        case U_pV:
        case U_pVrms:
        case U_pVpp:
        case U_pVpk:
        case U_pA:
        case U_pArms:
        case U_pApp:
        case U_pApk:
        case U_pW:
        case U_pHz:
        case U_pOhms:
        case U_pF:
        case U_pH:
        case U_ps:
            if (baseToUser)
                fillUnit = origUnit * 1e+12;
            else
                fillUnit = origUnit * 1e-12;
            break;
        case U_nV:
        case U_nVrms:
        case U_nVpp:
        case U_nVpk:
        case U_nA:
        case U_nArms:
        case U_nApp:
        case U_nApk:
        case U_nW:
        case U_nHz:
        case U_nOhms:
        case U_nF:
        case U_nH:
        case U_ns:
            if (baseToUser)
                fillUnit = origUnit * 1e+9;
            else
                fillUnit = origUnit * 1e-9;
            break;
        case U_uV:
        case U_uVrms:
        case U_uVpp:
        case U_uVpk:
        case U_uA:
        case U_uArms:
        case U_uApp:
        case U_uApk:
        case U_uW:
        case U_uHz:
        case U_uOhms:
        case U_uF:
        case U_uH:
        case U_us:
        case U_udeg:
        case U_urad:
            if (baseToUser)
                fillUnit = origUnit * 1e+6;
            else
                fillUnit = origUnit * 1e-6;
            break;
        case U_mV:
        case U_mVrms:
        case U_mVpp:
        case U_mVpk:
        case U_mA:
        case U_mArms:
        case U_mApp:
        case U_mApk:
        case U_mW:
        case U_mHz:
        case U_mOhms:
        case U_mF:
        case U_mH:
        case U_ms:
        case U_mm:
        case U_mdeg:
        case U_mrad:
            if (baseToUser)
                fillUnit = origUnit * 1e+3;
            else
                fillUnit = origUnit * 1e-3;
            break;
        case U_cm:
            if (baseToUser)
                fillUnit = origUnit * 1e+2;
            else
                fillUnit = origUnit * 1e-2;
            break;
        case U_kV:
        case U_kVrms:
        case U_kVpp:
        case U_kVpk:
        case U_kA:
        case U_kArms:
        case U_kApp:
        case U_kApk:
        case U_kW:
        case U_kHz:
        case U_kOhms:
        case U_kF:
        case U_kH:
            if (baseToUser)
                fillUnit = origUnit * 1e-3;
            else
                fillUnit = origUnit * 1e+3;
            break;
        case U_MV:
        case U_MVrms:
        case U_MVpp:
        case U_MVpk:
        case U_MA:
        case U_MArms:
        case U_MApp:
        case U_MApk:
        case U_MW:
        case U_MHz:
        case U_MOhms:
        case U_MF:
        case U_MH:
            if (baseToUser)
                fillUnit = origUnit * 1e-6;
            else
                fillUnit = origUnit * 1e+6;
            break;
        case U_GV:
        case U_GVrms:
        case U_GVpp:
        case U_GVpk:
        case U_GA:
        case U_GArms:
        case U_GApp:
        case U_GApk:
        case U_GW:
        case U_GHz:
        case U_GOhms:
        case U_GF:
        case U_GH:
            if (baseToUser)
                fillUnit = origUnit * 1e-9;
            else
                fillUnit = origUnit * 1e+9;
            break;
        case U_TV:
        case U_TVrms:
        case U_TVpp:
        case U_TVpk:
        case U_TA:
        case U_TArms:
        case U_TApp:
        case U_TApk:
        case U_TW:
        case U_THz:
        case U_TOhms:
        case U_TF:
        case U_TH:
            if (baseToUser)
                fillUnit = origUnit * 1e-12;
            else
                fillUnit = origUnit * 1e+12;
            break;
        default:
            fillUnit = origUnit;
            break;
    }
    return fillUnit;
}

//..............................................................................
double StiUnitConvert::ConvertPressure (STI_UNITS userUnitId, double origUnit, bool baseToUser)
{
//Converts the PSI based units
    double fillUnit = INVALID_FLOAT;
    switch (userUnitId)
    {
        case U_bar:
            if (baseToUser)
                fillUnit = origUnit / (double) 14.696;
            else
                fillUnit = origUnit * (double) 14.696;
            break;
        default:
            fillUnit = origUnit;
            break;
    }
    return fillUnit;
}

//..............................................................................
double StiUnitConvert::ConvertTemperature (STI_UNITS userUnitId, double origUnit, bool baseToUser)
{
    double fillUnit = INVALID_FLOAT;
    switch (userUnitId)
    {
        case U_deg_F:
            if (baseToUser)
                fillUnit = (origUnit * (double) 1.8) + (double) 32.0;
            else
                fillUnit = (origUnit - (double) 32.0) / (double) 1.8;
            break;
        default:
            fillUnit = origUnit;
            break;
    }
    return fillUnit;
}
     
//..............................................................................
double StiUnitConvert::ConvertDistance(STI_UNITS userUnitId, double origUnit, bool baseToUser)
{
//Converts the inch based units

    double fillUnit = INVALID_FLOAT;
    switch (userUnitId)
    {
        case U_in:
            if (baseToUser)
                fillUnit = origUnit / 0.0254;
            else
                fillUnit = origUnit * 0.0254;
            break;
        case U_ft:
            if (baseToUser)
                fillUnit = origUnit / 0.3048;
            else
                fillUnit = origUnit * 0.3048;
            break;
        case U_mm:
            if (baseToUser)
                fillUnit = origUnit * 1e+3;
            else
                fillUnit = origUnit * 1e-3;
        break;
        case U_cm:
            if (baseToUser)
                fillUnit = origUnit * 1e+2;
            else
                fillUnit = origUnit * 1e-2;
            break;
        default:
            fillUnit = origUnit;
            break;
    }
    return fillUnit;
}

//..............................................................................
double StiUnitConvert::ConvertRotation (STI_UNITS userUnitId, double origUnit, bool baseToUser)
{
//Converts the Degrees Angle based units

    double fillUnit = INVALID_FLOAT;
    switch (userUnitId)
    {
        case U_deg:
            if (baseToUser)
                fillUnit = origUnit / 0.01745329;
            else
                fillUnit = origUnit * 0.01745329;
            break;
        default:
            fillUnit = origUnit;
            break;
    }
    return fillUnit;
}

double StiUnitConvert::ConvertLinearVelocity( STI_UNITS userUnitId, double origUnit, bool baseToUser)
{
    double fillUnit = INVALID_FLOAT;
    switch (userUnitId)
    {
        case U_ft_PER_s:
            if (baseToUser)
                fillUnit = origUnit / 0.3048;
            else
                fillUnit = origUnit * 0.3048;
            break;
        default:
            fillUnit = origUnit;
            break;
    }
    return fillUnit;
}

double StiUnitConvert::ConvertRotaryVelocity( STI_UNITS userUnitId, double origUnit, bool baseToUser)
{
    double fillUnit = INVALID_FLOAT;
    switch (userUnitId)
    {
        case U_deg_PER_s:
            if (baseToUser)
                fillUnit = origUnit / 0.01745329;
            else
                fillUnit = origUnit * 0.01745329;
            break;
        default:
            fillUnit = origUnit;
            break;
    }
    return fillUnit;
}

double StiUnitConvert::ConvertTime( STI_UNITS userUnitId, double origUnit, bool baseToUser)
{
    double fillUnit = INVALID_FLOAT;
    switch (userUnitId)
    {
        case U_min:
            if (baseToUser)
                fillUnit = origUnit / 60.0;
            else
                fillUnit = origUnit * 60.0;
            break;
        case U_cy_60:
            if (baseToUser)
                fillUnit = origUnit * 60.0;
            else
                fillUnit = origUnit / 60.0;
            break;
        case U_cy_50:
            if (baseToUser)
                fillUnit = origUnit * 50.0;
            else
                fillUnit = origUnit / 50.0;
            break;
        default:
            fillUnit = origUnit;
            break;
    }
    return fillUnit;
}

