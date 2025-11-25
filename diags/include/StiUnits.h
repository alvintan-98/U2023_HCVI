/*
 * Copyright (c) 2010 LTX-Credence
 * All Rights Reserved
 */

#ifndef   STIUNITS_H
#define   STIUNITS_H

//------------------------------------------------------------------------------
// StiUnits are leftover from Legacy Testscape, and are still used internally.
// A subset is used in Legacy Testscape diagnostics.
//
// SPR 131372 - STI_UNITS are deprecated, do not add new StiUnits enum's.
//
//------------------------------------------------------------------------------

// These are some of the old files which handle StiUnits:
//  /vobs/src/include/StiUnits.h
//  /vobs/src/diags/reporting/diagDlogFuncs.cxx
//  /vobs/testscape/Source/IDrivers/UnitStrings.cpp
//  /vobs/testscape/Source/Core/DataCore/DataCore.rc

// This #define TR_NO_FLOAT is sometimes redundant, however, it is OK
// to have duplicates #defines if the contents are identical.
#define TR_NO_FLOAT         8.589934592e9
#define  TR_NO_INT          (INT_MAX - 17)	/* Used to specify an integer or enum NOP */

typedef enum
{	U_NULL	= 0,            // No Units
	U_V,                    // Volts DC-----------------Metric Engineering units
	U_TV,
	U_GV,
	U_MV,
	U_kV,
	U_mV,
	U_uV,
	U_nV,
	U_pV,
	U_fV,
	U_Vrms,                 // Volts rms----------------Metric Engineering units
	U_TVrms,
	U_GVrms,
	U_MVrms,
	U_kVrms,
	U_mVrms,
	U_uVrms,
	U_nVrms,
	U_pVrms,
	U_fVrms,
	U_Vpp,                  // Volts Peak to Peak ------Metric Engineering units
	U_TVpp,
	U_GVpp,
	U_MVpp,
	U_kVpp,
	U_mVpp,
	U_uVpp,
	U_nVpp,
	U_pVpp,
	U_fVpp,
	U_Vpk,                  // Volts Peak (Max)---------Metric Engineering units
	U_TVpk,
	U_GVpk,
	U_MVpk,
	U_kVpk,
	U_mVpk,
	U_uVpk,
	U_nVpk,
	U_pVpk,
	U_fVpk,
	U_A,                    // Amps DC------------------Metric Engineering units
	U_TA,
	U_GA,
	U_MA,
	U_kA,
	U_mA,
	U_uA,
	U_nA,
	U_pA,
	U_fA,
	U_Arms,                 // Amps rms-----------------Metric Engineering units
	U_TArms,
	U_GArms,
	U_MArms,
	U_kArms,
	U_mArms,
	U_uArms,
	U_nArms,
	U_pArms,
	U_fArms,
	U_App,                  // Amps Peak to Peak -------Metric Engineering units
	U_TApp,
	U_GApp,
	U_MApp,
	U_kApp,
	U_mApp,
	U_uApp,
	U_nApp,
	U_pApp,
	U_fApp,
	U_Apk,                  // Amps Peak (Max)----------Metric Engineering units
	U_TApk,
	U_GApk,
	U_MApk,
	U_kApk,
	U_mApk,
	U_uApk,
	U_nApk,
	U_pApk,
	U_fApk,
	U_W,                    // Power (Watts)------------Metric Engineering units
	U_TW,
	U_GW,
	U_MW,
	U_kW,
	U_mW,
	U_uW,
	U_nW,
	U_pW,
	U_fW,
	U_Hz,                   // Frequnecy (Hertz)--------Metric Engineering units
	U_THz,
	U_GHz,
	U_MHz,
	U_kHz,
	U_mHz,
	U_uHz,
	U_nHz,
	U_pHz,
	U_fHz,
	U_Ohms,                 // Resistance (Ohms)--------Metric Engineering units
	U_TOhms,
	U_GOhms,
	U_MOhms,
	U_kOhms,
	U_mOhms,
	U_uOhms,
	U_nOhms,
	U_pOhms,
	U_fOhms,
	U_Siemens,              // Conductance (Siemens)----International System of Units (SI)
	U_F,                    // Capacitance (Faradays)---Metric Engineering units
	U_TF,
	U_GF,
	U_MF,
	U_kF,
	U_mF,
	U_uF,
	U_nF,
	U_pF,
	U_fF,
	U_H,                    // Inductance (Henrys)------Metric Engineering units
	U_TH,
	U_GH,
	U_MH,
	U_kH,
	U_mH,
	U_uH,
	U_nH,
	U_pH,
	U_fH,
	U_deg_C,                // Temperature
	U_deg_F,
	U_rad,                  // Rotation
	U_deg,
    U_rad_PER_s,            // Angular Velocity
    U_deg_PER_s,
	U_m,                    // Linear Distance
	U_mm,
	U_cm,
	U_in,
	U_ft,
    U_m_PER_s,              // Linear Velocity
    U_ft_PER_s,
    U_s,                    // Time
    U_ms,
    U_us,
    U_ns,
    U_ps,
    U_fs,
    U_min,
    U_cy_60,
    U_cy_50,
	U_psi,                  // Presure
	U_bar,
	U_PERCENT,              // Ratio
	U_ppm,
    U_dB,                   //
    U_dBm,                  // Power (log)
    U_dBm_PER_Hz,           //
    U_dBw,                  //
    U_dBc,                  //
    U_dBc_PER_Hz,           //
    U_mdeg,                 // Rotation additions.
    U_udeg,
    U_mrad,
    U_urad,
    U_INT,                  // Format units.
    U_HEX16,
    U_HEX32,
    U_BOOL,
    U_OC,
    U_CO,
    U_SEPARATOR,
    U_REV16
    // SPR 131372 - STI_UNITS are deprecated, do not add new StiUnits enum's.
} STI_UNITS;

#define U_KV    U_kV        // Compatibility symbols.
#define U_KVrms U_kVrms
#define U_KVpp  U_kVpp
#define U_KVpk  U_kVpk
#define U_KA    U_kA
#define U_KArms U_kArms
#define U_KApp  U_kApp
#define U_KApk  U_kApk
#define U_KW    U_kW
#define U_KHz   U_kHz
#define U_KOhms U_kOhms
#define U_KF    U_kF
#define U_KH    U_kH

#endif /* STIUNITS_H */
