#ifndef EV_HSIOTIMING_HXX
#define EV_HSIOTIMING_HXX

//------------------------------------------------------------------------------
//
// Copyright (C) LTX-Credence 2010.  All rights reserved.
//
// File: ev_HsioTiming.hxx
//
// Created:  Ted Johns,  March, 2010
//
// Purpose: support for HSIO timing tasks.
//
// History:
//
//
//------------------------------------------------------------------------------

#ifndef TR_HSIO_TYPEDEFS
#include <tr_hsio_typedefs.h>
#include "stdio.h"
#include "tr_typedefs.h"
#include "primitives.h"
#include "Pgid.hxx"
#endif

#include <bitset>

// DCV access
int32
evR_setLapisClocks (const HsioPeriodSettings& settings);

// HSIO timing support
class evHsioTiming
{
public:
    static void programLapisClock (int32 chnl, double userPeriod,
			    int32 N_Count, int32 M_Count, int32 subDiv);
    static void startLapisClock (int32 chnl);
    static void launchHKA (int pgid);
    static void launchLapisHKA (int board_lapis_index);
    static void setBasePeriod (int32 chnl, double period, bool wait_to_lock = true);
    static int32 getFirstError () {return ErrorFlag;};
    static int32 setFirstError (int32 err) {return (ErrorFlag = (ErrorFlag == 0) ? err : ErrorFlag);};
    static void clearFirstError () {ErrorFlag = 0;};
    static void lapisDumpRegisters(int pgid, double ddsPer);

    // ---------------------------------------------------------------------------
    // Static method to convert hsio_tester_ch to hsio_board_index
    // Returns 0..MAX_HSIO_SYS_BOARD_QTY for valid hsio_tester_ch, -1 otherwise.
    // ---------------------------------------------------------------------------
    static int ConvertHsioTchToHsioBoardIndex (const int hsio_tester_ch);

    // ---------------------------------------------------------------------------
    // Static method to convert hsio_tester_ch to hsio_lapis_index
    // Returns 0..EV_HSIO_MAX_SD_NUM for valid hsio_tester_ch, -1 otherwise.
    // ---------------------------------------------------------------------------
    static int ConvertHsioTchToHsioLapisIndex (const int hsio_tester_ch);

    // ---------------------------------------------------------------------------
    // Static method to get the last programmed RefClkPeriod value
    // ---------------------------------------------------------------------------
    static double GetHsioRefClkPeriod (const int hsio_index);

    // ---------------------------------------------------------------------------
    // Static method to cache the newly programmed RefClkPeriod value
    // ---------------------------------------------------------------------------
    static void SetHsioRefClkPeriod (const int hsio_index, const double hsio_refclk_period);

    // ---------------------------------------------------------------------------
    // Static method to get the last programmed HsUiPeriod value
    // ---------------------------------------------------------------------------
    static double GetHsioHsUiPeriod (const int hsio_lapis_index);

    // ---------------------------------------------------------------------------
    // Static method to cache the newly programmed RefClkPeriod value
    // ---------------------------------------------------------------------------
    static void SetHsioHsUiPeriod (const int hsio_lapis_index, const double hsio_hsui_period);

    // ---------------------------------------------------------------------------
    // Static method to get the last M/N/SubRate value for hsio_lapis_index
    // ---------------------------------------------------------------------------
    static int32 GetHsioMNSubRateValue (const int hsio_lapis_index);

    // ---------------------------------------------------------------------------
    // Static method to set the last M/N/SubRate value for hsio_lapis_index
    // ---------------------------------------------------------------------------
    static void SetHsioMNSubRateValue (const int hsio_lapis_index, const int32 hsio_lapis_mnsubrate_value);

    // ---------------------------------------------------------------------------
    // Static method to get the Hsio RefClk change flag for hsio_board_index
    // ---------------------------------------------------------------------------
    static bool HasHsioRefClkChanged (const int hsio_board_index);

    // ---------------------------------------------------------------------------
    // Static method to get the Lapis M/N/SubRate ratio change flag for hsio_lapis_index
    // ---------------------------------------------------------------------------
    static bool HasHsioRatioChanged (const int hsio_lapis_index);

    // ---------------------------------------------------------------------------
    // Static method to get the Lapis usage flag for hsio_lapis_index
    // ---------------------------------------------------------------------------
    static bool HasHsioLapisUsed (const int hsio_lapis_index);

    // ---------------------------------------------------------------------------
    // Static method to reset the Lapis usage flag
    // ---------------------------------------------------------------------------
    static void ResetLapisUsageArray (const bool end_of_test_reset);

    // ---------------------------------------------------------------------------
    // Static method to update the HSIO tester channel usage (HsioPinList) for the given Pgid
    // ---------------------------------------------------------------------------
    static void UpdateHsioPinListUsage (const int pgid);

    // ---------------------------------------------------------------------------
    // Static method to return the tester channel usage for haio_lapis_index
    // ---------------------------------------------------------------------------
    static int GetLapisChannelUsage (const int hsio_lapis_index);

    // ---------------------------------------------------------------------------
    // Static method to convert the LapisChannelUsage for SLNCHCTL programming
    // ---------------------------------------------------------------------------
    static int CovertLapisChannelsForSLNCHCTL (const int hsio_lapis_channels, const bool add_wp = false);

private:
    static void calcMoonParams (double user_per, int32 N_Count, int32 M_Count, int32 subrate, LapisMoonSettings &lms);
    static void setMoonRegisters (int32 chnl, LapisMoonSettings &moons);
    static int32  lapisSubDivRegVal (int32 subDivVal);
    static void waitForLapisSysClkLock (int32 chnl);
    static bool waitForLapisPllLock   (int32 chnl);
    static bool pollForState (reg_names reg, int32 chnl, int32 mask, int32 state);
    static void resetFifos (int32 chnl);
    static bool vcoCalWorkaround (int32 chnl);
    static void lapisCdrSetup (int32 chnl, int32 subDiv);
    static void setErrorFlag (int32 err) {ErrorFlag = (ErrorFlag) ? ErrorFlag : err;};

    static unsigned32 moon40TxpPhase (int32 subrate);
    static unsigned32 moon16RxPhase (int32 subrate, double moon16_period);
    static unsigned32 moon20RxPhase (int32 subrate, double moon20_period, double moon16_period);
    static double txLatencyEui (int32 subrate);
    static double rxLatencyEui (int32 subrate, double moon20_period, double moon16_period);
    static double oobLatencyHsui (int32 subrate);
    static double trackLatency40Eui (double period_in_ps, int32 subrate);
    static bool isVcoHiRange (double hsUi);

private:
    // Start of static data members
    static int32 ErrorFlag;	                                   // error status var
    static double HsioRefClkPeriods[MAX_HSIO_SYS_BOARD_QTY];       // current RefClkPeriod setting per HSIO instrument
    static double HsioHsUiPeriods[EV_HSIO_MAX_SD_NUM];       	   // current HsUi setting per Lapis
    static std::bitset<MAX_HSIO_SYS_BOARD_QTY> HsioRefClkChanged;  // change status for RefClkPeriod setting per HSIO instrument
    static int32  Hsio_M_N_SubRates[EV_HSIO_MAX_SD_NUM];           // current M/N/SubRate setting per Lapis
    static std::bitset<EV_HSIO_MAX_SD_NUM>  Hsio_RatioChanged;     // change status forM/N/SubRate setting per Lapis
    static std::bitset<EV_HSIO_MAX_SD_NUM>  HsioLapisUsageArray;   // indicates the whether given Lapis is used (true) or not (false)
    static std::bitset<EV_HSIO_MAX_CHANNEL> HsioPinList;           // bitset indicating the HSIO tester channel usage
};

#endif // #ifndef EV_HSIOTIMING_HXX
