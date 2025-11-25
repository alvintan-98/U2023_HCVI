//------------------------------------------------------------------------------
//
// Copyright (C) LTX-Credence 2010.  All rights reserved.
//
// File: Serdes_ev_timing_oint.cxx
//
// Created:  Ted Johns,  March, 2010
//
// Purpose: RTTS routines for the HSIO timing portion of Object Interpreter.
//
// History:
//
//
//------------------------------------------------------------------------------

#include <tr_hsio_reg_bit_values.h>
#include <tr_hsio_error_codes.h>
#include <evHsioIterators.hxx>
#include <ev_HsioTiming.hxx>
#include "standard_cal.h"
#include <string.h>
#include <sched.h>
#include <testerbus/manager/TesterBusIf.h>        // for Core::TesterBusIf

// Temp. Hack, Niraj : DCV / Calibration group needs to identify what they needs to do
extern int UTL_GetFirstHsioResource ();
#define HSIOTX1P (UTL_GetFirstHsioResource ())

// Initialization of static members of evHsioTiming class
int32 evHsioTiming::ErrorFlag;					       // error status var
double evHsioTiming::HsioRefClkPeriods[MAX_HSIO_SYS_BOARD_QTY];        // current RefClkPeriod setting per HSIO instrument
double evHsioTiming::HsioHsUiPeriods[EV_HSIO_MAX_SD_NUM];              // current RefClkPeriod setting per HSIO instrument
std::bitset<MAX_HSIO_SYS_BOARD_QTY> evHsioTiming::HsioRefClkChanged;   // change status for RefClkPeriod setting per HSIO instrument
int32  evHsioTiming::Hsio_M_N_SubRates[EV_HSIO_MAX_SD_NUM];            // current M/N/SubRate setting per Lapis
std::bitset<EV_HSIO_MAX_SD_NUM>     evHsioTiming::Hsio_RatioChanged;   // change status forM/N/SubRate setting per Lapis
std::bitset<EV_HSIO_MAX_SD_NUM>     evHsioTiming::HsioLapisUsageArray; // indicates the whether given Lapis is used (true) or not (false)
std::bitset<EV_HSIO_MAX_CHANNEL>    evHsioTiming::HsioPinList;         // bitset indicating the HSIO tester channel usage

//------------------------------------------------------------------------------
// car_list drivers for timing
//------------------------------------------------------------------------------

int32
evR_hsio_ref_clk_driver (int32 param, int32 instance, tr_float_t value, float64 period, int32 range)
{
    TR_DEBUG5 (OINT, BIT_3, 0, "evR_hsio_ref_clk_driver (%d, %d, %f, %g, %d)", param, instance, value, period, range);
    int32 status = 0;
    if ((period != TR_NO_FLOAT) && (period != 0)) {
	// Instead of writing the RefClk to hardware directly, it simply caches it
	// It gets written to hardware along with M/N/SubRate settting by evR_hsio_rec_clk_start_driver ()
	int chnl = TR_NULL_PIN;
	evHsioIterator Loop (instance, evHsioIterator::ev_hsio_chan_grp_32);  // fmt032, one write per HSIO
	while ((chnl = Loop.Next ()) != TR_NULL_PIN) {
	    int hsio_board_index = evHsioTiming::ConvertHsioTchToHsioBoardIndex (chnl);
	    evHsioTiming::SetHsioRefClkPeriod (hsio_board_index, period);
	} // while ((chnl = Loop.Next ()) != TR_NULL_PIN)
    } // if (period != TR_NO_FLOAT)
    else {
	status = -1;
	TR_DEBUG0 (OINT, BIT_3, 0, "evR_hsio_ref_clk_driver complete - no value set");
    } // else part of if (value != TR_NO_FLOAT)
    TR_DEBUG1 (OINT, BIT_3, 0, "evR_hsio_ref_clk_driver complete: status=0x%x", status);
    return (status);
} // evR_hsio_ref_clk_driver ()

// ---------------------------------------------------------------------------

int32
evR_hsio_m_n_subrate_driver (int32 param, int32 instance, tr_float_t value, float64 value64, int32 range)
{
    TR_DEBUG5 (OINT, BIT_3, 0, "evR_hsio_m_n_subrate_driver (%d, %d, %f, %g, %d)", param, instance, value, value64, range);
    int32 status = 0;
    if ((value != TR_NO_FLOAT) && (value != 0)) {
	// Instead of writing the M/N/SubRate to hardware directly, it simply caches it
	// It gets written to hardware along with RefClk settting by evR_hsio_rec_clk_start_driver ()
	int32 hsio_m_n_subrate = (int32)value;
	int chnl = TR_NULL_PIN;
	evHsioIterator Loop (instance, evHsioIterator::ev_hsio_chan_grp_16);  // fmt016, one write per HSIO Lapis
	while ((chnl = Loop.Next ()) != TR_NULL_PIN) {
	    int hsio_lapis_index = evHsioTiming::ConvertHsioTchToHsioLapisIndex (chnl);
	    evHsioTiming::SetHsioMNSubRateValue (hsio_lapis_index, hsio_m_n_subrate);
	} // while ((chnl = Loop.Next ()) != TR_NULL_PIN)
	// Update the HsioPinListUsage information
	evHsioTiming::UpdateHsioPinListUsage (instance);
    } // if (value != TR_NO_FLOAT)
    else {
	status = -1;
	TR_DEBUG0 (OINT, BIT_3, 0, "evR_hsio_m_n_subrate_driver - no value set");
    } // else part of if (value != TR_NO_FLOAT)
    return (status);
} // evR_hsio_m_n_subrate_driver ()

// ---------------------------------------------------------------------------

int32
evR_hsio_rec_clk_start_driver (int32 param, int32 instance, tr_float_t value, float64 value64, int32 range)
{
    TR_DEBUG5 (OINT, BIT_3, 0, "evR_hsio_rec_clk_start_driver (%d, %d, %f, %g, %d)", param, instance, value, value64, range);
    int32 status = 0;
    // This driver gets called after all the RefClk and M/N/SubRate have been downloaded.
    // We already have RefClk and M/N/SubRate information in cache for programming.

    evHsioTiming::clearFirstError();
    bool any_refclk_changed = false;
    // Step 1: Program all the HSIO insturment's RefClk
    for (int hsio_board_index = 0; hsio_board_index < MAX_HSIO_SYS_BOARD_QTY; hsio_board_index++) {
	if (evHsioTiming::HasHsioRefClkChanged (hsio_board_index)) {
	    any_refclk_changed = true;
	    double boardRefClkPeriod = evHsioTiming::GetHsioRefClkPeriod (hsio_board_index);
	    int first_hsio_board_tch = CONVERT_HSIO_BOARD_INDEX_TO_FIRST_TCH (hsio_board_index);
	    TR_DEBUG2 (OINT, BIT_17, 0, "evHsioTiming::setBasePeriod (first_hsio_board_tch = %d, boardRefClkPeriod = %g, wait_to_lock = false)", first_hsio_board_tch, boardRefClkPeriod);
	    evHsioTiming::setBasePeriod (first_hsio_board_tch, boardRefClkPeriod, false);
	} // if (evHsioTiming::HasHsioRefClkChanged (hsio_board_index))
    } // for (int hsio_board_index = 0; ...)
    // Step 2: Common wait for all the HSIO instrument to relock
    if (any_refclk_changed) {
	double endtime = ev_GetTime() + 0.01; // Wait the PLL relock time (10ms)
	while (ev_GetTime() < endtime) { ; }
    } // if (any_refclk_changed)

    bool any_lapis_changed = false;
    // Step 3: Now that RefClk have been programmed and stable, program the Lapis period
    for (int hsio_board_index = 0; hsio_board_index < MAX_HSIO_SYS_BOARD_QTY; hsio_board_index++) {
	double boardRefClkPeriod = evHsioTiming::GetHsioRefClkPeriod (hsio_board_index);
	bool hsio_board_refclk_changed = evHsioTiming::HasHsioRefClkChanged (hsio_board_index);
	for (int lapis_index = 0; lapis_index < EV_HSIO_NUM_LAPIS_PER_HSIO_BOARD; lapis_index++) {
	    int board_lapis_index = (hsio_board_index * EV_HSIO_NUM_LAPIS_PER_HSIO_BOARD) + lapis_index;
	    if (evHsioTiming::HasHsioLapisUsed (board_lapis_index)) {
		if ((hsio_board_refclk_changed) || (evHsioTiming::HasHsioRatioChanged (board_lapis_index))) {
		    any_lapis_changed = true;
		    int32 board_lapis_m_n_subrate = evHsioTiming::GetHsioMNSubRateValue (board_lapis_index);
		    int lapis_tch = CONVERT_HSIO_LAPIS_INDEX_TO_FIRST_TCH (board_lapis_index);
		    int fbDiv  = (board_lapis_m_n_subrate >> 16) & 0xFF;
		    int inDiv  = (board_lapis_m_n_subrate >>  8) & 0xFF;
		    int subDiv = (board_lapis_m_n_subrate >>  0) & 0xFF;
		    int subDivVal  = (1 << subDiv);
		    double userPeriod = (boardRefClkPeriod * inDiv * subDivVal) / (2 * fbDiv);
		    TR_DEBUG5 (OINT, BIT_17, 0, "evHsioTiming::programLapisClock (lapis_tch = %d, userPeriod = %g, inDiv = %d, fbDiv = %d, subDiv = %d)", lapis_tch, userPeriod, inDiv, fbDiv, subDiv);
		    evHsioTiming::programLapisClock (lapis_tch, userPeriod, inDiv, fbDiv, subDiv);
		} // if ((hsio_board_refclk_changed) || ...)
	    } // if (evHsioTiming::HasHsioLapisUsed (board_lapis_index))
	} // for (int lapis_index = 0; ...)
    } // for (int hsio_board_index = 0; ...)
    // Step 4: Now that all the instruments Lapis have been written, wait for PLL to lock
    if (any_lapis_changed) {
	// HELP, Niraj : Need to identify whether there is any common delay or not?
// 	double endtime = ev_GetTime() + 0.01; // Wait the PLL relock time (10ms)
// 	while (ev_GetTime() < endtime) { ;  }
    } // if (any_lapis_changed)

    bool any_lapis_started = false;
    // Step 5: Loop through the Lapis and restart the clocks.
    for (int hsio_board_index = 0; hsio_board_index < MAX_HSIO_SYS_BOARD_QTY; hsio_board_index++) {
	bool hsio_board_refclk_changed = evHsioTiming::HasHsioRefClkChanged (hsio_board_index);
	for (int lapis_index = 0; lapis_index < EV_HSIO_NUM_LAPIS_PER_HSIO_BOARD; lapis_index++) {
	    int board_lapis_index = (hsio_board_index * EV_HSIO_NUM_LAPIS_PER_HSIO_BOARD) + lapis_index;
	    if (evHsioTiming::HasHsioLapisUsed (board_lapis_index)) {
		if ((hsio_board_refclk_changed) || (evHsioTiming::HasHsioRatioChanged (board_lapis_index))) {
		    any_lapis_started = true;
		    int lapis_tch = CONVERT_HSIO_LAPIS_INDEX_TO_FIRST_TCH (board_lapis_index);
		    TR_DEBUG1 (OINT, BIT_17, 0, "evHsioTiming::startLapisClock (lapis_tch = %d)", lapis_tch);
		    evHsioTiming::startLapisClock (lapis_tch);
		} // if ((hsio_board_refclk_changed) || ...)
	    } // if (evHsioTiming::HasHsioLapisUsed (board_lapis_index))
	} // for (int lapis_index = 0; ...)
    } //  for (int hsio_board_index = 0; ...)
    // Step 6: Now that all the instruments Lapis have been written, wait for PLL to lock
    if (any_lapis_started) {
	// HELP, Niraj : Need to identify whether there is any common delay or not?
// 	double endtime = ev_GetTime() + 0.01; // Wait the PLL relock time (10ms)
// 	while (ev_GetTime() < endtime) { ;  }
    } // if (any_lapis_started)

    // Step 7: Start the Home Keep Alive (HKA) for changed HSIO tester channels
    for (int hsio_board_index = 0; hsio_board_index < MAX_HSIO_SYS_BOARD_QTY; hsio_board_index++) {
	bool hsio_board_refclk_changed = evHsioTiming::HasHsioRefClkChanged (hsio_board_index);
	for (int lapis_index = 0; lapis_index < EV_HSIO_NUM_LAPIS_PER_HSIO_BOARD; lapis_index++) {
	    int board_lapis_index = (hsio_board_index * EV_HSIO_NUM_LAPIS_PER_HSIO_BOARD) + lapis_index;
	    if (evHsioTiming::HasHsioLapisUsed (board_lapis_index)) {
		if ((hsio_board_refclk_changed) || (evHsioTiming::HasHsioRatioChanged (board_lapis_index))) {
		    TR_DEBUG1 (OINT, BIT_17, 0, "evHsioTiming::launchLapisHKA (board_lapis_index = %d)", board_lapis_index);
		    evHsioTiming::launchLapisHKA (board_lapis_index);
		    if (TR_DEBUG(OINT, BIT_16, 0)) {
			int lapis_tch = CONVERT_HSIO_LAPIS_INDEX_TO_FIRST_TCH (board_lapis_index);
			double boardRefClkPeriod = evHsioTiming::GetHsioRefClkPeriod (hsio_board_index);
			evHsioTiming::lapisDumpRegisters(lapis_tch, boardRefClkPeriod);
			TR_DEBUG2(OINT, BIT_16, 0, "\nError status = %d  lapis %d", evHsioTiming::getFirstError(), board_lapis_index);
		    }
		} // if ((hsio_board_refclk_changed) || ...)
	    } // if (evHsioTiming::HasHsioLapisUsed (board_lapis_index))
	} // for (int lapis_index = 0; ...)
    } //  for (int hsio_board_index = 0; ...)

    // Step 8: Clear the Lapis usage information, so as next load works correctly
    evHsioTiming::ResetLapisUsageArray (false);
    if ((any_refclk_changed) || (any_lapis_changed) || (any_lapis_started)) {
	status = evHsioTiming::getFirstError ();
    } // if ((any_refclk_changed) || ...)
    return (status);
} // evR_hsio_rec_clk_start_driver ()

// ---------------------------------------------------------------------------

int32
evR_hsio_syncword_driver (int32 param, int32 instance, tr_float_t value, float64 value64, int32 range)
{
    TR_DEBUG5 (OINT, BIT_3, 0, "evR_hsio_rec_clk_start_driver (%d, %d, %f, %g, %d)", param, instance, value, value64, range);
    int32 status = 0;
    // Special handling for COMMA control symbols, for which program both +ve and
    // -ve disparity to SyncWord. For Non-COMMA symbols, only program the +ve
    // disparity to SyncWord.
    int32 sync_word = (int32)value;
    int32 SyncKeyDataP = 0, SyncKeyDataN = 0, SyncKeyMaskP = 0, SyncKeyMaskN = 0;
    bool valid_synckey_p = false, valid_synckey_n = false;
    switch (sync_word) {
	case EV_HSIO_K28_5_VALUE_P:
	case EV_HSIO_K28_5_VALUE_N:
	    SyncKeyDataP = EV_HSIO_K28_5_VALUE_P;
	    SyncKeyDataN = EV_HSIO_K28_5_VALUE_N;
	    SyncKeyMaskP = 0;
	    SyncKeyMaskN = 0;
	    valid_synckey_p = true;
	    valid_synckey_n = true;
	    break;
	case EV_HSIO_K28_1_VALUE_P:
	case EV_HSIO_K28_1_VALUE_N:
	    SyncKeyDataP = EV_HSIO_K28_1_VALUE_P;
	    SyncKeyDataN = EV_HSIO_K28_1_VALUE_P;
	    SyncKeyMaskP = 0;
	    SyncKeyMaskN = 0;
	    valid_synckey_p = true;
	    valid_synckey_n = true;
	    break;
	case EV_HSIO_K28_7_VALUE_P:
	case EV_HSIO_K28_7_VALUE_N:
	    SyncKeyDataP = EV_HSIO_K28_7_VALUE_P;
	    SyncKeyDataN = EV_HSIO_K28_7_VALUE_N;
	    SyncKeyMaskP = 0;
	    SyncKeyMaskN = 0;
	    valid_synckey_p = true;
	    valid_synckey_n = true;
	    break;
	default:
	    // Use the only key given by the user
	    SyncKeyDataP = sync_word & 0x3FF;
	    SyncKeyDataN = 0;
	    SyncKeyMaskP = (sync_word >> 16) & 0x3FF;
	    SyncKeyMaskN = 0;
	    valid_synckey_p = true;
	    valid_synckey_n = false;
	    break;
    } // switch (sync_word)
    int32 reg_SSYNCKEY_value = 0;
    int32 reg_SSYNCMSK_value = 0;
    if (valid_synckey_p == true) {
	reg_SSYNCKEY_value |= (0x00C00400 | SyncKeyDataP);
	reg_SSYNCMSK_value |= (0x00000400 | SyncKeyMaskP);
    } // if (valid_synckey_p == true)
    if (valid_synckey_n == true) {
	reg_SSYNCKEY_value |= (0x03200000 | (SyncKeyDataN << 11));
	reg_SSYNCMSK_value |= (0x00200000 | (SyncKeyMaskN << 11));
    } // if (valid_synckey_n == true)
    evHsioIterator Loop (instance, evHsioIterator::ev_hsio_chan_grp_4);  // fmt004, one write per rx chnl
    int chnl = TR_NULL_PIN;
    while ((chnl = Loop.Next ()) != TR_NULL_PIN) {
	evReg.Write (SSYNCKEY, chnl, reg_SSYNCKEY_value);
	TR_DEBUG2 (OINT, BIT_20, 0, "evR_hsio_syncword_driver - Write (SSYNCKEY, %d, 0x%08x)", chnl, reg_SSYNCKEY_value);
	evReg.Write (SSYNCMSK, chnl, reg_SSYNCMSK_value);
	TR_DEBUG2 (OINT, BIT_20, 0, "evR_hsio_syncword_driver - Write (SSYNCMSK, %d, 0x%08x)", chnl, reg_SSYNCMSK_value);
	// Note: At present SMCHSCHTO is programmed here. It could be moved to another place (if requried).
	//       Also programming of 64k is arbit. It needs to be set based on some user input, but do not know what?
	evReg.Write (SMCHSCHTO, chnl, 0x00010000);  // defaults to 64k of match search timeout
	TR_DEBUG2 (OINT, BIT_20, 0, "evR_hsio_syncword_driver - Write (SMCHSCHTO, %d, 0x%08x)", chnl, 0x00010000);
    } // while ((chnl = Loop.Next ()) != TR_NULL_PIN)
    return (status);
} // evR_hsio_syncword_driver ()

//-----------------------------------------------------------------------
//  setLapisClocks
//
// *DCV Interface*
//
//  Program and start both Lapis
//  Requires that the base DDS period is already set.
//
//  Returns an int that represents the error, if any.
//  A return val of 0 means all lapis are locked.
//-----------------------------------------------------------------------
int32
evR_setLapisClocks (const HsioPeriodSettings& settings) {
    TR_DEBUG1 (OINT, BIT_3, 0, "evR_setLapisClocks(%d)", static_cast<int32>(settings.pins));

    int chnl;
    bool dumpDebug = (getenv("EV_DUMP_LAPIS_SETTINGS")!= NULL);

    evHsioTiming::clearFirstError();
    // Loop through the HSIO instruments and program the settings.
    evHsioIterator LoopA(settings.pins, evHsioIterator::ev_hsio_chan_grp_32);
    while ((chnl = LoopA.Next()) != TR_NULL_PIN ) {
	evHsioTiming::setBasePeriod (chnl, settings.ddsPeriod);
    }

    if(dumpDebug && evHsioTiming::getFirstError())
	std::cerr << "DDS period setting error = " << evHsioTiming::getFirstError() << std::endl;
    if(evHsioTiming::getFirstError()) return evHsioTiming::getFirstError();

    // Loop through the lapii and program the settings.
    evHsioIterator LoopB(settings.pins, evHsioIterator::ev_hsio_chan_grp_16);
    while ((chnl = LoopB.Next()) != TR_NULL_PIN ) {
	if(evHsioIterator::isFirstLapis(chnl)) {
	    evHsioTiming::programLapisClock(chnl, settings.lapA.userPeriod, settings.lapA.N_Count,
			                    settings.lapA.M_Count, settings.lapA.subDiv);
	} else {
	    evHsioTiming::programLapisClock (chnl, settings.lapB.userPeriod, settings.lapB.N_Count,
			                     settings.lapB.M_Count, settings.lapB.subDiv);
	}
    }
    if(dumpDebug && evHsioTiming::getFirstError())
	std::cerr << "Program Lapis clock error = " << evHsioTiming::getFirstError() << std::endl;
    if(evHsioTiming::getFirstError()) return evHsioTiming::getFirstError();

    // Loop through the lapii and start the clocks.
    evHsioIterator LoopC(settings.pins, evHsioIterator::ev_hsio_chan_grp_16);
    while ((chnl = LoopC.Next()) != TR_NULL_PIN ) {
	evHsioTiming::startLapisClock(chnl);

    }
    if(dumpDebug) {
	evHsioTiming::lapisDumpRegisters(settings.pins, settings.ddsPeriod);
	if(evHsioTiming::getFirstError()) std::cerr << "Start Lapis clock error = "
						    << evHsioTiming::getFirstError() << std::endl;
    }

    // Launch into HKA, unless you're DCV and bent on doing other stuff...
    if ( settings.bistStart == false ) evHsioTiming::launchHKA(settings.pins);
    if(dumpDebug && evHsioTiming::getFirstError()) std::cerr << "Launch HKA error = "
							     << evHsioTiming::getFirstError() << std::endl;

    TR_DEBUG0(OINT, BIT_3, 0, "evR_setLapisClocks complete");

    return evHsioTiming::getFirstError();
}


//-----------------------------------------------------------------------
//  programLapisClock
//
//  Program the clock and moon period, prepares Lapis for clock start.
//-----------------------------------------------------------------------

void evHsioTiming::programLapisClock (int chnl, double userPeriod, int N_Count, int M_Count, int subDiv)
{

    // Before any of the period change take place, reset the SD so it stops sending the valid signal to Lapis
    // At present we need to only reset the TX side. There is no requirement to reset the RX side.
    // Note: There is no wait or polling needed when these SRESET bits are set.
    evReg.Write (SRESET, chnl, 0x1);
    TR_DEBUG2 (OINT, BIT_20, 0, "evHsioTiming::programLapisClock - Write (SRESET, %d, 0x%08x)", chnl, 0x1);

    double hsUi = userPeriod / (double)(1 << subDiv);		// Get the prime rate (HsUi)

    int hsio_lapis_index = evHsioTiming::ConvertHsioTchToHsioLapisIndex (chnl);
    evHsioTiming::SetHsioHsUiPeriod (hsio_lapis_index, hsUi); // Cache the HsUi setting.

    // Stop the DDS refclk from reaching Lapis
    evReg.Write (BDDSCSR, chnl, EVr_BIBB_RC_REFCLK_DIS);
    TR_DEBUG2 (OINT, BIT_20, 0, "evHsioTiming::programLapisClock - Write (BDDSCSR, %d, 0x%08x)", chnl, EVr_BIBB_RC_REFCLK_DIS);

    // Place Lapis into reset, set sysclk divider to 2.
    evReg.Write(CMNCTL0, chnl, EVr_LAPIS_REFCLK_RST_ON |
		               EVr_LAPIS_QCLK_RST_ON |
		               EVr_LAPIS_SOFTRST_ON |
		               EVr_LAPIS_SYSCLK_DIV2);
    TR_DEBUG2 (OINT, BIT_20, 0, "evHsioTiming::programLapisClock - Write (CMNCTL0, %d, 0x%08x)", chnl, (EVr_LAPIS_REFCLK_RST_ON | EVr_LAPIS_QCLK_RST_ON | EVr_LAPIS_SOFTRST_ON | EVr_LAPIS_SYSCLK_DIV2));

    // turn off hs clock enable in case it was left on
    evReg.Write(SYNTHCTRL, chnl, EVr_LAPIS_HS_CLK_DIS);
    TR_DEBUG2 (OINT, BIT_20, 0, "evHsioTiming::programLapisClock - Write (SYNTHCTRL, %d, 0x%08x)", chnl, EVr_LAPIS_HS_CLK_DIS);

    // Toggle the refclk and qclk resets to make sure both parts
    // of the potomac core see a falling edge.
    evReg.Write(CMNCTL0, chnl, EVr_LAPIS_REFCLK_RST_OFF |
		               EVr_LAPIS_QCLK_RST_OFF);
    TR_DEBUG2 (OINT, BIT_20, 0, "evHsioTiming::programLapisClock - Write (CMNCTL0, %d, 0x%08x)", chnl, (EVr_LAPIS_REFCLK_RST_OFF | EVr_LAPIS_QCLK_RST_OFF));

    // Disarm the receive fifos before resetting the potomac core
    resetFifos(chnl);

    // Put the potomac core to bed.
    evReg.Write(CMNCTL0, chnl, EVr_LAPIS_REFCLK_RST_ON |
		               EVr_LAPIS_QCLK_RST_ON);
    TR_DEBUG2 (OINT, BIT_20, 0, "evHsioTiming::programLapisClock - Write (CMNCTL0, %d, 0x%08x)", chnl, (EVr_LAPIS_REFCLK_RST_ON | EVr_LAPIS_QCLK_RST_ON));

    // Put all the Lapis calibration state machines in reset mode.
    evReg.Write(SDRCAL,    chnl, EVr_SERDES_RCAL_RST_ON | EVr_SERDES_RCAL_TEST_EN);
    TR_DEBUG2 (OINT, BIT_20, 0, "evHsioTiming::programLapisClock - Write (SDRCAL, %d, 0x%08x)", chnl, (EVr_SERDES_RCAL_RST_ON | EVr_SERDES_RCAL_TEST_EN));
    evReg.Write(LVDS1RCAL, chnl, EVr_LAPIS_LVDS_RCAL_RST_ON | EVr_LAPIS_LVDS_RCAL_TEST_EN);
    TR_DEBUG2 (OINT, BIT_20, 0, "evHsioTiming::programLapisClock - Write (LVDS1RCAL, %d, 0x%08x)", chnl, (EVr_LAPIS_LVDS_RCAL_RST_ON | EVr_LAPIS_LVDS_RCAL_TEST_EN));
    evReg.Write(LVDS2RCAL, chnl, EVr_LAPIS_LVDS_RCAL_RST_ON | EVr_LAPIS_LVDS_RCAL_TEST_EN);
    TR_DEBUG2 (OINT, BIT_20, 0, "evHsioTiming::programLapisClock - Write (LVDS2RCAL, %d, 0x%08x)", chnl, (EVr_LAPIS_LVDS_RCAL_RST_ON | EVr_LAPIS_LVDS_RCAL_TEST_EN));
    evReg.Write(SDVCAL,    chnl, EVr_SERDES_VCAL_RST_ON | EVr_SERDES_VCAL_TEST_EN);
    TR_DEBUG2 (OINT, BIT_20, 0, "evHsioTiming::programLapisClock - Write (SDVCAL, %d, 0x%08x)", chnl, (EVr_SERDES_VCAL_RST_ON | EVr_SERDES_VCAL_TEST_EN));

    lapisCdrSetup(chnl, subDiv);

    //Write the lapis subrate (aka octave)
    evReg.Write(SYNTHCTRL, chnl, lapisSubDivRegVal(subDiv));
    TR_DEBUG2 (OINT, BIT_20, 0, "evHsioTiming::programLapisClock - Write (SYNTHCTRL, %d, 0x%08x)", chnl, lapisSubDivRegVal(subDiv));
    //Write the SD subrate (aka octave)
    evReg.Write(SSUBRT, chnl, subDiv);
    TR_DEBUG2 (OINT, BIT_20, 0, "evHsioTiming::programLapisClock - Write (SSUBRT, %d, 0x%08x)", chnl, subDiv);

    // Write pihi & vco, indiv & fbdiv values once per Lapis.
    // Write this data once per lapis.
    int range_val = EVr_LAPIS_PI_RANGE_LO | EVr_LAPIS_VCO_RANGE_LO;
    if (isVcoHiRange(hsUi)) range_val = EVr_LAPIS_PI_RANGE_HI | EVr_LAPIS_VCO_RANGE_HI;

    const int inDiv_val = ((N_Count << EVr_LAPIS_PLL_INDIV_SHIFT) &
			               EVr_LAPIS_PLL_INDIV_MASK) | EVr_LAPIS_PLL_INDIV_WE;

    const int fbDiv_val = (M_Count & EVr_LAPIS_PLL_FBDIV_MASK) | EVr_LAPIS_PLL_FBDIV_WE;
    evReg.Write(SYNTHFREQ, chnl, range_val | inDiv_val | fbDiv_val);
    TR_DEBUG2 (OINT, BIT_20, 0, "evHsioTiming::programLapisClock - Write (SYNTHFREQ, %d, 0x%08x)", chnl, (range_val | inDiv_val | fbDiv_val));

    // Write the synth moon offset.
    evReg.Write(SYNTHOS, chnl, EVr_LAPIS_SYNTH_OFF_SETTING);
    TR_DEBUG2 (OINT, BIT_20, 0, "evHsioTiming::programLapisClock - Write (SYNTHOS, %d, 0x%08x)", chnl, EVr_LAPIS_SYNTH_OFF_SETTING);

    // Write all the moon settings
    LapisMoonSettings moons;
    calcMoonParams (userPeriod, N_Count, M_Count, subDiv, moons);
    setMoonRegisters (chnl, moons);

    // Now release the Lapis digital soft reset.
    evReg.Write(CMNCTL0, chnl, EVr_LAPIS_SOFTRST_OFF);
    TR_DEBUG2 (OINT, BIT_20, 0, "evHsioTiming::programLapisClock - Write (CMNCTL0, %d, 0x%08x)", chnl, EVr_LAPIS_SOFTRST_OFF);

    // The simulation calls for a 100ns delay between releasing the
    // Lapis soft reset and releasing the refclk reset. A reg read
    // will suffice.
    if (pollForState (BPEST, chnl, EVr_BIBB_SD_BUSY, 0)) {
	TR_DEBUG0(OINT, BIT_3, 0, "evR_period_driver - programLapisClock - bibb is busy");
	setFirstError(EVe_HSIO_BIBB_IS_BUSY);
    }

    // It's now safe to release the refclk reset.  We leave Qclk reset
    // until refclk is turned on.
    evReg.Write(CMNCTL0, chnl, EVr_LAPIS_REFCLK_RST_OFF);
    TR_DEBUG2 (OINT, BIT_20, 0, "evHsioTiming::programLapisClock - Write (CMNCTL0, %d, 0x%08x)", chnl, EVr_LAPIS_REFCLK_RST_OFF);

    // Now we strobe the syclk status detector resets, so they are
    // ready to detect sysclk running. We will check for sysclk
    // running when we start lapis.
    evReg.Write(SCLOCKCSR, chnl, EVr_SERDES_SYSCLK_DET_RST_OFF |
		                 EVr_SERDES_SYSCLK_DCM_RST_OFF |
		                 EVr_SERDES_RXCLK_DCM_RST_OFF);
    TR_DEBUG2 (OINT, BIT_20, 0, "evHsioTiming::programLapisClock - Write (SCLOCKCSR, %d, 0x%08x)", chnl, (EVr_SERDES_SYSCLK_DET_RST_OFF | EVr_SERDES_SYSCLK_DCM_RST_OFF | EVr_SERDES_RXCLK_DCM_RST_OFF));

    evReg.Write(SCLOCKCSR, chnl, EVr_SERDES_SYSCLK_DET_RST_ON |
		                 EVr_SERDES_SYSCLK_DCM_RST_ON |
		                 EVr_SERDES_RXCLK_DCM_RST_ON);
    TR_DEBUG2 (OINT, BIT_20, 0, "evHsioTiming::programLapisClock - Write (SCLOCKCSR, %d, 0x%08x)", chnl, (EVr_SERDES_SYSCLK_DET_RST_ON | EVr_SERDES_SYSCLK_DCM_RST_ON | EVr_SERDES_RXCLK_DCM_RST_ON));

    // poll BIBB to see if the cpu fifo is clear before
    // passing control to others
    if (pollForState (BPEST, chnl, EVr_BIBB_SD_BUSY, 0)) {
	TR_DEBUG0(OINT, BIT_3, 0, "evR_period_driver - programLapisClock - bibb is busy");
	setFirstError(EVe_HSIO_BIBB_IS_BUSY);
    }

}

//-----------------------------------------------------------------------
//  startLapisClock Starts the Lapis refclk.
//-----------------------------------------------------------------------

void evHsioTiming::startLapisClock (int chnl)
{

    // Start the DDS refclk
    evReg.Write (BDDSCSR, chnl, EVr_BIBB_RC_REFCLK_EN);

    // We will get called with one chan per lapis, setup all the lapis pins with
    // the bibb group write enable.
    // if(evHsioIterator::isFirstLapis(chnl)) evReg.Write(BCHSEL, chnl, EVr_BIBB_LAPIS1_ALL_P_CHNL_SEL);
    // else                                   evReg.Write(BCHSEL, chnl, EVr_BIBB_LAPIS2_ALL_P_CHNL_SEL);
    // Enable instrument pinlist
    // evReg.Write(BCHCTL, chnl, EVr_BIBB_ENABLE_REG_PINLIST);

    // Set pimode to Freeze mode to fix the Lapis fifo training error.
    // NOTE: Although LNPICTRL1 is FMT002, only single channel is written due to BCHSEL, BCHCTL
    // evReg.Write(LNPICTRL1, chnl, (EVr_LAPIS_MODE_FREEZE | EVr_LAPIS_PI_BYPASS_OFF));

    // Disable instrument pinlist
    // evReg.Write(BCHCTL, chnl, EVr_BIBB_DISABLE_REG_PINLIST);

    // Run on-chip resistor cal.
    evReg.Write(SDRCAL,    chnl, EVr_SERDES_RCAL_RST_OFF);
    evReg.Write(LVDS1RCAL, chnl, EVr_LAPIS_LVDS_RCAL_RST_OFF);
    evReg.Write(LVDS2RCAL, chnl, EVr_LAPIS_LVDS_RCAL_RST_OFF);

    // Start the VCO calibration machine.
    evReg.Write(SDVCAL, chnl, EVr_SERDES_VCAL_RST_OFF);

    // Wait for the Lapis PLL lock. If the lock completes within the
    // timeout then all of the Lapii are happy and we can continue
    // on our way. If not, try the vcoCalWorkaround to see if Lapis is
    // stuck on band 0.
    if (waitForLapisPllLock(chnl)) {
        // We didn't get lock.  See if we can fix the problem.
	vcoCalWorkaround(chnl);
    }

    // Clear the loss of lock bit so we can check for loss of lock at
    // a later time.
    evReg.Write(SCLOCKCSR, chnl, 0x0100);

    // The Lapis PLL is good and happy.  Take clk400 and clk320 out of reset.
    evReg.Write(CMNCTL0, chnl, EVr_LAPIS_QCLK_RST_OFF);

    // Turn on hsclken.(question of proper sync to moon here)
    evReg.Write(SYNTHCTRL, chnl, EVr_LAPIS_HS_CLK_EN);

    // Take sysclk detector in SD out of reset
    evReg.Write(SCLOCKCSR, chnl, EVr_SERDES_SYSCLK_DET_RST_OFF);

    // Wait for hsclken status
    waitForLapisSysClkLock(chnl);

    // Check to see if sys clk is present
    if (pollForState (SCLOCKCSR, chnl, EVr_SERDES_SYSCLK_DET_RB, EVr_SERDES_SYSCLK_DET_RB)) {
	TR_DEBUG0(OINT, BIT_3, 0, "evR_period_driver - startLapisClock - sys clock not present");
	setFirstError(EVe_HSIO_SYSCLKS_FAIL);
    }

    // Sysclk is running in SD, take DCMs out of reset
    evReg.Write(SCLOCKCSR, chnl, EVr_SERDES_RXCLK_DCM_RST_OFF |
		                 EVr_SERDES_SYSCLK_DCM_RST_OFF);

    // Check to see if SD DCMs are happy
    evReg.Write(SDCMST, chnl, EVr_SERDES_DCM_STATUS_RESET);	// Clear the status bits.
    if (pollForState (SDCMST, chnl, EVr_SERDES_DCM_STATUS_GOOD, EVr_SERDES_DCM_STATUS_GOOD)) {
	TR_DEBUG0(OINT, BIT_3, 0, "evR_period_driver - startLapisClock - SD DCM lock error");
	setFirstError(EVe_HSIO_SD_DCM_ERROR);
    }

    // Check to see if Lapis is still happy
    if (pollForState (SCLOCKCSR, chnl, EVr_SERDES_LAPIS_LOST_LOCK, 0)) {
	TR_DEBUG0(OINT, BIT_3, 0, "evR_period_driver - startLapisClock - Lapis lost lock.");
	setFirstError(EVe_HSIO_LAPIS_LOST_LOCK);
    }

    // Clocks should be spilling out of Lapis at this point.

    // We can now compute and set the LVDS phase cal value.
    static const double calPeriod = 0.15625;	// 6.4GHz cal period in ns.
    int hsio_lapis_index = evHsioTiming::ConvertHsioTchToHsioLapisIndex (chnl);
    double hsUi          = evHsioTiming::GetHsioHsUiPeriod (hsio_lapis_index);

    // Get the cal values.
    int iCalVal = EV_StandardHsio::getLvds_i (chnl);
    int oCalVal = EV_StandardHsio::getLvds_o (chnl);

    // Adjust for the current HsUi
    int calVal = static_cast<int> (EV_StandardHsio::CENTER_DCM +
				   ((iCalVal - EV_StandardHsio::CENTER_DCM) * calPeriod / (hsUi * 1.0e9)) +0.5);
    iCalVal = (512 + calVal) % 256;

    calVal = static_cast<int> (EV_StandardHsio::CENTER_DCM +
			       ((oCalVal - EV_StandardHsio::CENTER_DCM) * calPeriod / (hsUi * 1.0e9)) +0.5);
    oCalVal = (512 + calVal) % 256;


    // Before programming LVDS, poll BIBB to see if the cpu fifo is clear
    if (pollForState (BPEST, chnl, EVr_BIBB_SD_BUSY, 0)) {
	TR_DEBUG0(OINT, BIT_3, 0, "evR_period_driver - startLapisClock - bibb is busy");
	setFirstError(EVe_HSIO_BIBB_IS_BUSY);
    }

    unsigned32 regVal = (iCalVal & 0x1FF) | 0x200;
    regVal |= ((oCalVal & 0x1FF) << 12)   | 0x200000;
    evReg.Write(SDCMCSR, chnl, regVal);

    TR_DEBUG3(OINT, BIT_16, 0, "\nSet LVDS_i to %d : LVDS_o to %d : lapis %d", iCalVal, oCalVal, hsio_lapis_index);

    int LapisChannelUsage = evHsioTiming::GetLapisChannelUsage (hsio_lapis_index);
    // If lapis contains any RX channels, poll for RX DCM phase valid (SD_RX_DCM_PHASE_VALID)
    if (LapisChannelUsage & 0xAA) {
	if (pollForState (SDCMCSR, chnl, 0x400000, 0x400000)) {
	    TR_DEBUG0(OINT, BIT_3, 0, "evR_period_driver - startLapisClock - RX lvds phase setting error");
	    setFirstError(EVe_HSIO_LVDS_PHASE_ERROR);
	}
    }
    // If lapis contains any TX channels, poll for TX DCM phase valid (SD_TX_DCM_PHASE_VALID)
    if (LapisChannelUsage & 0x55) {
	if (pollForState (SDCMCSR, chnl, 0x400, 0x400)) {
	    TR_DEBUG0(OINT, BIT_3, 0, "evR_period_driver - startLapisClock - TX lvds phase setting error");
	    setFirstError(EVe_HSIO_LVDS_PHASE_ERROR);
	}
    }

}

//-----------------------------------------------------------------------
//  LaunchHKA Launches the SD fpga into home keep alive.
//-----------------------------------------------------------------------

void evHsioTiming::launchHKA (int pgid)
{

    int chnl;
    std::bitset<EV_HSIO_MAX_CHANNEL> pinList;	// Bitsets are auto initialized to zero.

    // Get the Rx fifos ready. But first, make a list of all the pins that need to launch.
    evHsioIterator Loop(pgid, evHsioIterator::ev_hsio_chan_grp_2);
    while ((chnl = Loop.Next()) != TR_NULL_PIN ) pinList[(chnl - HSIOTX1P)] = 1;

    // Now loop through all the Lapii...
    evHsioIterator LoopA(pgid, evHsioIterator::ev_hsio_chan_grp_16);
    while ((chnl = LoopA.Next()) != TR_NULL_PIN) {

	// Before reading Lapis, poll BIBB to see if the cpu fifo is clear
	if (pollForState (BPEST, chnl, EVr_BIBB_SD_BUSY, 0)) {
	    TR_DEBUG0(OINT, BIT_3, 0, "evR_period_driver - launchHKA - bibb is busy");
	    setFirstError(EVe_HSIO_BIBB_IS_BUSY);
	}

	// We will get called with one chan per lapis, setup all the lapis pins with
	// the bibb group write enable. For RXMOON0_ARM_ON, we will also need to set
	// up the moon clocked write, to assure that all the fifo channels are started
	// within one moon cycle.
	if(evHsioIterator::isFirstLapis(chnl)) evReg.Write(BCHSEL, chnl, EVr_BIBB_LAPIS1_ALL_RX_CHNL_SEL);
	else                                   evReg.Write(BCHSEL, chnl, EVr_BIBB_LAPIS2_ALL_RX_CHNL_SEL);
	// Enable instrument pinlist
	evReg.Write(BCHCTL, chnl, EVr_BIBB_ENABLE_REG_PINLIST);

	// bypass auto-unrolling, arm the fifos, remove the bypass.
	evReg.Write(SCPUCSR, chnl, EVr_SERDES_LAPIS_RSRC_BYPASS_EN);

	// set LAPIS to write to all RX lanes
	evReg.Write(LNSEL, chnl, EVr_LAPIS_CH_ALL_RX);

	// Setup the moon clocked write.
	evReg.Write(SCPUCSR, chnl, EVr_SERDES_LAPIS_MOON_CLOCKED_WR_EN);

	// sets up receive direction fifos
	// NOTE: Although LNCTRL1 is FMT002, only single channel is written due to BCHSEL, BCHCTL
	evReg.Write(LNCTRL1, chnl, EVr_LAPIS_RXMOON0_ARM_ON);

	// Before reading Lapis, poll BIBB to see if the cpu fifo is clear
	if (pollForState (BPEST, chnl, EVr_BIBB_SD_BUSY, 0)) {
	    TR_DEBUG0(OINT, BIT_3, 0, "evR_period_driver - launchHKA - SD is busy");
	    setFirstError(EVe_HSIO_BIBB_IS_BUSY);
	}

	// Disable the moon clocked write.
	evReg.Write(SCPUCSR, chnl, EVr_SERDES_LAPIS_MOON_CLOCKED_WR_DIS);
	// back to  auto-unrolling
	evReg.Write(SCPUCSR, chnl, EVr_SERDES_LAPIS_RSRC_BYPASS_DIS);

	// Disable instrument pinlist
	evReg.Write(BCHCTL, chnl, EVr_BIBB_DISABLE_REG_PINLIST);

	// Select the channels to launch.
	int lapisChnls = 0;
	for (int i=0; i < 8; ++i) lapisChnls |= (pinList[(chnl - HSIOTX1P) + (i*2)] << i);
	int lapisChnls_SLNCHCTL = evHsioTiming::CovertLapisChannelsForSLNCHCTL (lapisChnls);
	// Select the channels to prime.
	evReg.Write(SLNCHCTL, chnl, lapisChnls_SLNCHCTL | EVr_SERDES_SLNCHCTL_ALL_CHNL_SELECT_WE);
	// Prime the channels, aka launch into HKA state
	evReg.Write(SLNCHCTL, chnl, EVr_SERDES_SLNCHCTL_TX_HKA | EVr_SERDES_SLNCHCTL_RX_HKA);

	// Poll for TX launch ready...
	if (lapisChnls & 0x55) {
	    if (pollForState (STXLNCHST, chnl, EVr_SERDES_TX_READY_FOR_LAUNCH, EVr_SERDES_TX_READY_FOR_LAUNCH)) {
		TR_DEBUG0(OINT, BIT_3, 0, "evR_period_driver - launchHKA - Tx failed to launch");
		setFirstError(EVe_HSIO_TX_LAUNCH_ERROR);
	    }
	}

	// Poll for RX launch ready (fmt04, must poll each channel)...
	if (lapisChnls & 0xAA) {
	    int hsio_lapis_index = evHsioTiming::ConvertHsioTchToHsioLapisIndex (chnl);
	    int lapis_first_tch = CONVERT_HSIO_LAPIS_INDEX_TO_FIRST_TCH (hsio_lapis_index);
	    for (int ii=1; ii < 8; ii+=2) {				// Odd pins are RX pins...
		if(!(lapisChnls & (1 << ii))) continue;		// Skip channels not in the list.
		if (pollForState (SRXLNCHST, lapis_first_tch + (ii * 2), EVr_SERDES_RX_READY_FOR_LAUNCH, EVr_SERDES_RX_READY_FOR_LAUNCH)) {
		    TR_DEBUG1(OINT, BIT_3, 0, "evR_period_driver - launchHKA - Rx channel %d failed to launch", ii);
		    setFirstError(EVe_HSIO_RX_LAUNCH_ERROR);
		}
	    }
	}
    }
}



//-----------------------------------------------------------------------
// launchLapisHKA launches the SD fpga into home keep alive
//-----------------------------------------------------------------------
void evHsioTiming::
launchLapisHKA (int board_lapis_index)
{
    bool IsLapis1 = (board_lapis_index & 0x1) ? false : true;
    int lapis_first_tch = CONVERT_HSIO_LAPIS_INDEX_TO_FIRST_TCH (board_lapis_index);
    int LapisChannelUsage = evHsioTiming::GetLapisChannelUsage (board_lapis_index);

    // Step 1: Before reading Lapis, poll BIBB to see if the cpu fifo is clear
    if (pollForState (BPEST, lapis_first_tch, EVr_BIBB_SD_BUSY, 0)) {
	TR_DEBUG0 (OINT, BIT_3, 0, "launchLapisHKA - SD is busy 1");
	setFirstError (EVe_HSIO_BIBB_IS_BUSY);
    } // if (pollForState (BPEST, lapis_first_tch, EVr_BIBB_SD_BUSY, 0))

    // Step 2: If lapis contains any RX channels, setup the moon clocked write
    if (LapisChannelUsage & 0xAA) {
	// Setup all the lapis RX pins with the bibb group write enable.
	// For RXMOON0_ARM_ON, we will also need to set up the moon clocked write,
	// to assure that all the fifo channels are started within one moon cycle.
	evReg.Write(BCHSEL, lapis_first_tch, (IsLapis1 == true) ? EVr_BIBB_LAPIS1_ALL_RX_CHNL_SEL : EVr_BIBB_LAPIS2_ALL_RX_CHNL_SEL);
	// Enable instrument pinlist
	evReg.Write(BCHCTL, lapis_first_tch, EVr_BIBB_ENABLE_REG_PINLIST);
	// bypass auto-unrolling, arm the fifos, remove the bypass.
	evReg.Write(SCPUCSR, lapis_first_tch, EVr_SERDES_LAPIS_RSRC_BYPASS_EN);
	// set LAPIS to write to all RX lanes
	evReg.Write(LNSEL, lapis_first_tch, EVr_LAPIS_CH_ALL_RX);
	// Setup the moon clocked write.
	evReg.Write(SCPUCSR, lapis_first_tch, EVr_SERDES_LAPIS_MOON_CLOCKED_WR_EN);
	// sets up receive direction fifos
	// NOTE: Although LNCTRL1 is FMT002, only single channel is written due to BCHSEL, BCHCTL
	evReg.Write(LNCTRL1, lapis_first_tch, EVr_LAPIS_RXMOON0_ARM_ON);
	// Before reading Lapis, poll BIBB to see if the cpu fifo is clear
	if (pollForState (BPEST, lapis_first_tch, EVr_BIBB_SD_BUSY, 0)) {
	    TR_DEBUG0 (OINT, BIT_3, 0, "launchLapisHKA - SD is busy 2");
	    setFirstError (EVe_HSIO_BIBB_IS_BUSY);
	} // if (pollForState (BPEST, lapis_first_tch, EVr_BIBB_SD_BUSY, 0))
	// Disable the moon clocked write.
	evReg.Write(SCPUCSR, lapis_first_tch, EVr_SERDES_LAPIS_MOON_CLOCKED_WR_DIS);
	// back to  auto-unrolling
	evReg.Write(SCPUCSR, lapis_first_tch, EVr_SERDES_LAPIS_RSRC_BYPASS_DIS);
	// Disable instrument pinlist
	evReg.Write(BCHCTL, lapis_first_tch, EVr_BIBB_DISABLE_REG_PINLIST);
    } // if (LapisChannelUsage & 0xAA)

    // Step 3: Select the channels to launch.
    int SLNCHCTL_CH_LE = evHsioTiming::CovertLapisChannelsForSLNCHCTL (LapisChannelUsage);
    // Select the channels to prime.
    evReg.Write(SLNCHCTL, lapis_first_tch, SLNCHCTL_CH_LE | EVr_SERDES_SLNCHCTL_ALL_CHNL_SELECT_WE);
    // Prime the channels, aka launch into HKA state
    evReg.Write(SLNCHCTL, lapis_first_tch, EVr_SERDES_SLNCHCTL_TX_HKA | EVr_SERDES_SLNCHCTL_RX_HKA); 

    // Step 4: Poll for TX launch ready...
    if (LapisChannelUsage & 0x55) {
	if (pollForState (STXLNCHST, lapis_first_tch, EVr_SERDES_TX_READY_FOR_LAUNCH, EVr_SERDES_TX_READY_FOR_LAUNCH)) {
	    TR_DEBUG0 (OINT, BIT_3, 0, "launchLapisHKA - Tx failed to launch HKA");
	    setFirstError (EVe_HSIO_TX_LAUNCH_ERROR);
	} // if (pollForState (STXLNCHST, lapis_first_tch, EVr_SERDES_TX_READY_FOR_LAUNCH, EVr_TX_SERDES_READY_FOR_LAUNCH))
    } // if (LapisChannelUsage & 0x55)

    // Step 5: Poll for RX launch ready (fmt04, must poll each channel)...
    if (LapisChannelUsage & 0xAA) {
	for (int ii = 1; ii < 8; ii += 2) {	// Odd pins are RX pins...
	    if (!(LapisChannelUsage & (0x1 << ii))) {
		continue;	// Skip channels not in the list.
	    } // if (!(LapisChannelUsage & (1 << ii)))
	    if (pollForState (SRXLNCHST, lapis_first_tch + (ii * 2), EVr_SERDES_RX_READY_FOR_LAUNCH, EVr_SERDES_RX_READY_FOR_LAUNCH)) {
		TR_DEBUG1 (OINT, BIT_3, 0, "launchLapisHKA - Rx channel %d failed to launch HKA", ii);
		setFirstError (EVe_HSIO_RX_LAUNCH_ERROR);
	    } // if (pollForState (SRXLNCHST, lapis_first_tch + (ii * 2), EVr_SERDES_RX_READY_FOR_LAUNCH, EVr_SERDES_RX_READY_FOR_LAUNCH))
	} // for (int ii = 1; ...)
    } // if (LapisChannelUsage & 0xAA)

    // Start the freq. counter for debug
    if (TR_DEBUG(OINT, BIT_16, 0)) {
	evReg.Write(SSCCNTCSR, lapis_first_tch, 0x4000 | (1000 << 1));	// 1000 counts of 33.33MHz clk
	evReg.Write(SSCCNTCSR, lapis_first_tch, (0x01));		// Tell the counter to go
	double timeout = .10;	// .1 second time out value.
	double endtime = ev_GetTime() + timeout;
	while (ev_GetTime() < endtime) { sched_yield(); }
	int sysclkCount = evReg.Read(SSCCNTCSR, lapis_first_tch);	// Read back

	sysclkCount >>= 15;
	double sysPer = (double)(1000 * 30) / (double)sysclkCount;
	TR_DEBUG2(OINT, BIT_16, 0, "\nSYS CLK Freq (MHz) = %sS  period (ns) = %sS", feng (1000 / sysPer), feng (sysPer));
    }

} // evHsioTiming::launchLapisHKA ()


//-----------------------------------------------------------------------
// resetFifos() disarms the receive fifos
//-----------------------------------------------------------------------
void evHsioTiming::resetFifos(int chnl)
{

    // Before reading Lapis, poll BIBB to see if the cpu fifo is clear
    if (pollForState (BPEST, chnl, EVr_BIBB_SD_BUSY, 0)) {
	TR_DEBUG0(OINT, BIT_3, 0, "evR_period_driver - resetFifos1 - bibb is busy");
	setFirstError(EVe_HSIO_BIBB_IS_BUSY);
    }

    // We will get called with one chan per lapis, setup all
    // the lapis pins with the bibb group write enable. This
    // should work fine for RXMOON0_ARM_OFF.
    if(evHsioIterator::isFirstLapis(chnl)) evReg.Write(BCHSEL, chnl, EVr_BIBB_LAPIS1_ALL_RX_CHNL_SEL);
    else                                   evReg.Write(BCHSEL, chnl, EVr_BIBB_LAPIS2_ALL_RX_CHNL_SEL);
    // Enable instrument pinlist
    evReg.Write(BCHCTL, chnl, EVr_BIBB_ENABLE_REG_PINLIST);

    // bypass auto-unrolling, do the disarm write, remove the bypass.
    evReg.Write(SCPUCSR, chnl, EVr_SERDES_LAPIS_RSRC_BYPASS_EN);

    // set LAPIS to write to all 9 lanes
    evReg.Write(LNSEL, chnl, EVr_LAPIS_CH_ALL);

    // sets up receive direction fifos
    // NOTE: Although LNCTRL1 is FMT002, only single channel is written due to BCHSEL, BCHCTL
    evReg.Write(LNCTRL1, chnl, EVr_LAPIS_RXMOON0_ARM_OFF);

    // Before reading Lapis, poll BIBB to see if the cpu fifo is clear
    if (pollForState (BPEST, chnl, EVr_BIBB_SD_BUSY, 0)) {
	TR_DEBUG0(OINT, BIT_3, 0, "evR_period_driver - resetFifos2 - bibb is busy");
	setFirstError(EVe_HSIO_BIBB_IS_BUSY);
    }

    // back to  auto-unrolling
    evReg.Write(SCPUCSR, chnl, EVr_SERDES_LAPIS_RSRC_BYPASS_DIS);

    // Disable instrument pinlist
    evReg.Write(BCHCTL, chnl, EVr_BIBB_DISABLE_REG_PINLIST);
}


//-----------------------------------------------------------------------
// waitForLapisPllLock waits until timeout for the Pll to lock.
//-----------------------------------------------------------------------

bool evHsioTiming::waitForLapisPllLock(int chnl)
{

    // Before reading Lapis, must poll that it is ready
    if (pollForState (BPEST, chnl, EVr_BIBB_SD_BUSY, 0)) {
	TR_DEBUG0(OINT, BIT_3, 0, "evR_period_driver - PllLock - bibb is busy");
	setFirstError(EVe_HSIO_BIBB_IS_BUSY);
    }

    if (pollForState (SYNTHCTRL, chnl, EVr_LAPIS_PLL_LOCK_RB, EVr_LAPIS_PLL_LOCK_RB)) {
	// No error msg, let vcoCalWorkaround try to get pll lock.
	return true;
    }

    // The following polls should just fall through if the pll is locked. We didn't
    // perform these polls in sapphire DPI, we just relied on the pll_lock poll.
    if (pollForState (SDRCAL, chnl, EVr_SERDES_RCAL_DONE_RB, EVr_SERDES_RCAL_DONE_RB)) {
	TR_DEBUG1(OINT, BIT_3, 0, "HSIO Lapis serdes rcal failure - channel %d", chnl);
	setFirstError(EVe_HSIO_SERDES_RCAL_FAIL);
    }
    if (pollForState (SDVCAL, chnl, EVr_SERDES_VCAL_DONE_RB, EVr_SERDES_VCAL_DONE_RB)) {
	TR_DEBUG1(OINT, BIT_3, 0, "HSIO Lapis serdes vcal failure - channel %d", chnl);
	// No error msg, let vcoCalWorkaround try to get pll lock.
	return true;
    }

    if (pollForState (LVDS1RCAL, chnl, EVr_LAPIS_LVDS_RCAL_DONE_RB, EVr_LAPIS_LVDS_RCAL_DONE_RB)) {
	TR_DEBUG1(OINT, BIT_3, 0, "HSIO Lapis serdes lvds1 rcal failure - channel %d", chnl);
	setFirstError(EVe_HSIO_LVDS1_RCAL_FAIL);
    }
    if (pollForState (LVDS2RCAL, chnl, EVr_LAPIS_LVDS_RCAL_DONE_RB, EVr_LAPIS_LVDS_RCAL_DONE_RB)) {
	TR_DEBUG1(OINT, BIT_3, 0, "HSIO Lapis serdes lvds2 rcal failure - channel %d", chnl);
	setFirstError(EVe_HSIO_LVDS2_RCAL_FAIL);
    }
    return false;

}

//-----------------------------------------------------------------------
//    waitForLapisSysClkLock waits until timeout for the HS clk to lock.
//-----------------------------------------------------------------------

void evHsioTiming::waitForLapisSysClkLock(int chnl)
{

    // Before reading Lapis, poll BIBB to see if the cpu fifo is clear
    if (pollForState (BPEST, chnl, EVr_BIBB_SD_BUSY, 0)) {
	TR_DEBUG0(OINT, BIT_3, 0, "evR_period_driver - SysClkLock - bibb is busy");
	setFirstError(EVe_HSIO_BIBB_IS_BUSY);
    }
    // Poll for the HS clock.
    if (pollForState (SYNTHCTRL, chnl, EVr_LAPIS_HS_CLK_RB, EVr_LAPIS_HS_CLK_RB)) {
	TR_DEBUG1(OINT, BIT_3, 0, "HSIO Lapis HS clk is not running - channel %d", chnl);
	setFirstError(EVe_HSIO_HSCLK_NOT_RUNNING);
    }
    // Poll for the HS clock.
    if (pollForState (SYNTHCTRL, chnl, EVr_LAPIS_PLL_LOCK_RB, EVr_LAPIS_PLL_LOCK_RB)) {
	TR_DEBUG1(OINT, BIT_3, 0, "HSIO Lapis PLL is not running - channel %d", chnl);
	setFirstError(EVe_HSIO_HSCLK_NOT_RUNNING);
    }
}

//----------------------------------------------------------------
// Poll the register until the state is achieved or timeout occurs.
//----------------------------------------------------------------
bool evHsioTiming::pollForState (reg_names reg, int chnl, int mask, int state) {

    // Poll the register until the state is achieved or timeout occurs.
    // The actual times vary for DCMs (about 1-2 us) and PLLs (1-30 ms).
    // Let's give it plenty of slack to avoid spurious errors.

    static const double timeout = 0.4;	// 400ms time out value.
    double endtime = ev_GetTime() + timeout;
    bool timed_out = true;

    if (LTXC::Core::TesterBusIf().isSimMode())
    {
        return false; // Saves the simulator from waiting for every poll to timeout!
    }

    while (timed_out && (ev_GetTime() < endtime)) {
	if ((evReg.Read(reg, chnl) & mask) == state) timed_out = false;
    }

    // If a thread swap occured during the system time call, the
    // timeout may be set incorrectly. Try once more for thread safety.
    if ((evReg.Read(reg, chnl) & mask) == state) timed_out = false;

    return timed_out;
}


// return the lapis subdivider reg setting
int evHsioTiming::lapisSubDivRegVal(int subDivVal) {
    int regVal[]= { EVr_LAPIS_REP_MODE_1, EVr_LAPIS_REP_MODE_2, EVr_LAPIS_REP_MODE_4,
		    EVr_LAPIS_REP_MODE_8, EVr_LAPIS_REP_MODE_16, EVr_LAPIS_REP_MODE_32 };
    return regVal[subDivVal];
}


// Pick the proper lapis vco range for the current hsUi.
// We switch to Vco0 at the vco band point just slower than
// the nominal trip point (4.6Ghz).
// There can only be one value per Lapis.
bool evHsioTiming::isVcoHiRange (double hsUi) {

    static const double HsVcoLowerLimit	= 217.4e-12;

    if (hsUi < HsVcoLowerLimit) return true;

    return false;

}


bool evHsioTiming::vcoCalWorkaround(int chnl) {

    bool status = true;
    // This routine is called if the Lapis PLL failed to lock.
    // There's a known bug in the VCO calibration machine where it
    // fails to find band one (it uses band zero instead).
    //
    // The work around is to jam set the vco band to one, start the
    // vco cal machine again, and then check for lock.

    // See if our Lapis stuck on band zero.
    int vcalDone = EVr_SERDES_VCAL_DONE_RB & (evReg.Read (SDVCAL, chnl));
    if (!vcalDone) {
	// This Lapis couldn't find lock.  Force the 1 band.
	evReg.Write (SDVCAL, chnl, EVr_SERDES_VCAL_RST_ON | EVr_SERDES_VCAL_TEST_DIS |
		     (EVr_SERDES_VCAL_TEST_WE | 0x01));

	// Tell this Lapis to start its VCO cal.
	evReg.Write (SDVCAL, chnl, EVr_SERDES_VCAL_RST_OFF);
    }

    if (pollForState (SYNTHCTRL, chnl, EVr_LAPIS_PLL_LOCK_RB, EVr_LAPIS_PLL_LOCK_RB)) {
	status = false;
	TR_DEBUG1(OINT, BIT_3, 0, "HSIO Lapis failed to lock - channel %d", chnl);
	setFirstError(EVe_HSIO_LAPIS_LOCK_FAILED);
    }
    return (status);
}

// Setup the Lapis CDR hardware
void evHsioTiming::lapisCdrSetup(int chnl, int subDiv) {


    // Setup a group write to the correct lapis
    if(evHsioIterator::isFirstLapis(chnl)) evReg.Write(BCHSEL, chnl, EVr_BIBB_LAPIS1_ALL_RX_CHNL_SEL);
    else                                   evReg.Write(BCHSEL, chnl, EVr_BIBB_LAPIS2_ALL_RX_CHNL_SEL);
    // Enable instrument pinlist
    evReg.Write(BCHCTL, chnl, EVr_BIBB_ENABLE_REG_PINLIST);


    // BDS - Set up CDR based on subDiv
    // Since Lapis spec was created, a BUMP_EN bit was added to this register
    // So these settings don't make sense with respect to the spec, but are validated
    // in simulation work done by Bill Check and Brian Small
    // bits [2:0] differ in recommendation between sim, potomac spec, and Lapis spec
    // 9 bit value shown in comment is from sim. Also shown is value from latest
    // potomac spec, which is the value used.
    if (subDiv == 0) {
	// NOTE: Although LNRXCTL1 is FMT002, only single channel is written due to BCHSEL, BCHCTL
	evReg.Write(LNRXCTL1, chnl, EVr_LAPIS_CDR_RISE | EVr_LAPIS_CDR_BW_SUBDIV0);
	// binary 1_1110_1010 lsbs from pot spec 1.0: 001
    } else if (subDiv == 1) {
	// NOTE: Although LNRXCTL1 is FMT002, only single channel is written due to BCHSEL, BCHCTL
	evReg.Write(LNRXCTL1, chnl, EVr_LAPIS_CDR_RISE | EVr_LAPIS_CDR_BW_SUBDIV1);
	// binary 1_1110_1010 lsbs from pot spec 1.0: 001
    } else if (subDiv == 2) {
	// NOTE: Although LNRXCTL1 is FMT002, only single channel is written due to BCHSEL, BCHCTL
	evReg.Write(LNRXCTL1, chnl, EVr_LAPIS_CDR_RISE | EVr_LAPIS_CDR_BW_SUBDIV2);
	// binary 1_1110_1010 lsbs from pot spec 1.0: 011
    } else if (subDiv == 3) {
	// NOTE: Although LNRXCTL1 is FMT002, only single channel is written due to BCHSEL, BCHCTL
	evReg.Write(LNRXCTL1, chnl, EVr_LAPIS_CDR_RISE | EVr_LAPIS_CDR_BW_SUBDIV3);
	// binary 1_1110_1111 lsbs from pot spec 1.0: 111
    } else if (subDiv == 4) {
	// NOTE: Although LNRXCTL1 is FMT002, only single channel is written due to BCHSEL, BCHCTL
	evReg.Write(LNRXCTL1, chnl, EVr_LAPIS_CDR_RISE | EVr_LAPIS_CDR_BW_SUBDIV4);
	// binary 1_1111_0111 lsbs from pot spec 1.0: 111
    } else if (subDiv == 5) {
	// NOTE: Although LNRXCTL1 is FMT002, only single channel is written due to BCHSEL, BCHCTL
	evReg.Write(LNRXCTL1, chnl, EVr_LAPIS_CDR_RISE | EVr_LAPIS_CDR_BW_SUBDIV5);
	// binary 1_1111_1111 lsbs from pot spec 1.0: 111
    }

    // Enable instrument pinlist
    evReg.Write(BCHCTL, chnl, EVr_BIBB_DISABLE_REG_PINLIST);

}

// Set the HSIO base (DDS) period. The expectation is that the init code
// has the reference DDS already running, with it's period set to 2^30 hz.
// This function just sets the main DDS.
void evHsioTiming::setBasePeriod (int chnl, double period, bool wait_to_lock) {

    static const double hiFreqLimit = 550e6;		// 550Mhz
    static const double loFreqLimit = 250e6;		// 250Mhz
    static const double ftw_550     = 3.60448e13;	// Freq tuning word for 550mhz

    double freq = (1.0 / period);

    // Limit check
    if((hiFreqLimit < freq) || (loFreqLimit > freq)) {
	TR_DEBUG0(OINT, BIT_3, 0, "evR_hsio_base_period_driver - illegal DDS setting!");
	setFirstError(EVe_HSIO_ILLEGAL_DDS_SETTING);
    }

    unsigned64 ftw = static_cast <unsigned64> (ftw_550 * (freq / hiFreqLimit));

    // Before talking to the bibb, poll for ready
    if (pollForState (BPEST, chnl, EVr_BIBB_SD_BUSY, 0)) {
	TR_DEBUG0(OINT, BIT_3, 0, "evR_base_period_driver - bibb is busy");
	setFirstError(EVe_HSIO_BIBB_IS_BUSY);
    }

    // load the lower 32 bits
    evReg.Write(BDDSDAT0, chnl, static_cast<unsigned32> (ftw));
    TR_DEBUG2 (OINT, BIT_20, 0, "evHsioTiming::programLapisClock - Write (BDDSDAT0, %d, 0x%08x)", chnl, static_cast<unsigned32> (ftw));
    // load the upper 32 bits
    evReg.Write(BDDSDAT1, chnl, static_cast<unsigned32> (ftw >> 32));
    TR_DEBUG2 (OINT, BIT_20, 0, "evHsioTiming::programLapisClock - Write (BDDSDAT1, %d, 0x%08x)", chnl, static_cast<unsigned32> (ftw >> 32));
    // Tell bibb to write the 64 bit ftw
    evReg.Write(BDDSINST, chnl, EVr_BIBB_DDS_SEL_MAIN | EVr_BIBB_DDS_INSTR_WE | EVr_BIBB_DDS_FTW_INSTR);
    TR_DEBUG2 (OINT, BIT_20, 0, "evHsioTiming::programLapisClock - Write (BDDSINST, %d, 0x%08x)", chnl, (EVr_BIBB_DDS_SEL_MAIN | EVr_BIBB_DDS_INSTR_WE | EVr_BIBB_DDS_FTW_INSTR));

    if (LTXC::Core::TesterBusIf().isSimMode())
    {
        return;
    }

    if (wait_to_lock) {
	double endtime = ev_GetTime() + 0.01; // Wait the PLL relock time (10ms)
	while (ev_GetTime() < endtime) { ;  }
    } // if (wait_to_lock)
}


//-----------------------------------------------------------------------
//
// HsioMoonSetting utilities
//
//-----------------------------------------------------------------------

// Calculate the moon40 txp phase.
unsigned int evHsioTiming::moon40TxpPhase(int subrate) {

    double moon40_txp_phase = (MOON16_TX_PHASE * 16 * subrate + // Starting point in Lapis' TXFIFO
			       16 * 20 * subrate +              // keep the TXFIFO half full
			       1 * 40 * subrate +				// tx40 moon cntr latency
			       1 * 40 * subrate +               // tx_pat_seq latency
			       6 * 40 * subrate +               // tx_pattern_data
			       3 * 40 * subrate +               // tx disparity engine
			       5 * 40 * subrate +               // tx replicator
			       4 * 40 * subrate +               // tx_bit_shift
			       1.0 * 40 +                       // 1 sysclk pipe in tx_lapis_if
			       1.0 * 20 +                       // 1 sysclk/2 clock in tx_lapis_if
			       1.0 * 10 +                       // 90 degress phase shift sysclk/2 clock in tx_lapis_if
			       1.0 * 10 +                       // 90 degress phase shift in Lapis
			       4.0 * 20                         // 4 sysclk/2 clocks in Lapis
			       -1.0 * 16 * subrate +            // 1 "major" clk400 clock in moon_ant.v in Lapis
			       -2.0 * 16                        // 2 clk400 clocks in tx_ctl.v in Lapis
	) / (40.0 * subrate);             // excluding "rounding" term by choice,
    // Lapis TXFIFO is 0-relative

    return static_cast<unsigned int>(moon40_txp_phase);
}

// Calculate the moon16 RX phase.
unsigned int evHsioTiming::moon16RxPhase(int subrate, double moon16_period) {


    double moon16_rx_phase  = (moon16_period * 16 * subrate -        // Reference from moon @ DUT
			       (8 * 3 +                              // 8-bit clocks in Potomac
				11.5  +                              // high speed clocks in Potomac
				5 * 16 +                             // write side latency from moon16 cntr
				1 * 16 * subrate +                   // write side latency from moon16 cntr
				8 * subrate                          // rounding
				   )) / (16.0 * subrate);

    return static_cast<unsigned int>(moon16_rx_phase);
}


// Calculate the moon20 RX phase.
unsigned int evHsioTiming::moon20RxPhase(int subrate, double moon20_period, double moon16_period) {

    double moon16_rx_phase = moon16RxPhase(subrate, moon16_period);

    double moon20_rx_phase = (moon20_period * 20 * subrate -	   // Reference from moon @ DUT
			      ((moon16_period * 16 * subrate -
				moon16_rx_phase * 16 * subrate) +  // distance from moon to moon16_rx_phase
			       5 * 16 +                            // need to make rx20 later by delay from moon16 MA to wr_en
			       1 * 16 * subrate +                  // need to make rx20 later by delay from moon16 MA to wr_en
			       -1.0 * 20 * subrate +               // read side latency from moon20 cntr
			       16.0 * 20 * subrate +               // keep the RXFIFO 1/2 full
			       10 * subrate                        // rounding
				  )) / (20.0 * subrate);

    return static_cast<unsigned int>(moon20_rx_phase);
}


// Calculate the tx latency in effective ui.
double  evHsioTiming::txLatencyEui(int subrate) {

    double tx_latency_eui;
    double moon40_txp_phase = moon40TxpPhase(subrate);

    tx_latency_eui = ((moon40_txp_phase*40*subrate -
		       MOON16_TX_PHASE *16*subrate) +	   // latency between Moon cntr in SD
		      -1.0 * 40 * subrate +                // Launch doesn't go through Moon cntr as Prime does, so take off 40 eui
		      4 * 40 * subrate +                   // 4 extra pipes for launch vs. prime
		      16*(10 - HSIO_TXFIFO_WRCNT) +        // 16-bit clocks
		      8*(HSIO_TXFIFO_RDCNT+6) +            // 8-bit clocks
		      4.0)                                 // hs clocks
	/ (1.0*subrate);

    return tx_latency_eui;
}


// Calculate the rx latency in effective ui.
double  evHsioTiming::rxLatencyEui(int subrate, double moon20_period, double moon16_period) {

    double rx_latency_eui;
    double moon16_rx_phase = moon16RxPhase(subrate, moon16_period);
    double moon20_rx_phase = moon20RxPhase(subrate, moon20_period, moon16_period);

    int rx_lapis_if_ui;
    if(subrate == 1)  rx_lapis_if_ui = 2 * 20 + 3 * 40;
    else if(subrate == 2)  rx_lapis_if_ui = 2 * 20 + 3 * 40;
    else if(subrate == 4)  rx_lapis_if_ui = 2 * 20 + 4 * 40;
    else if(subrate == 8)  rx_lapis_if_ui = 2 + 20 + 5 * 40;
    else if(subrate == 16) rx_lapis_if_ui = 2 * 20 + 10 * 40;
    else if(subrate == 32) rx_lapis_if_ui = 2 * 20 + 18 * 40;


    rx_latency_eui = ( 8 * 3 +                                // 8-bit clocks in Potomac
		       11.5  +                                // high speed clocks in Potomac
		       5 * 16 +                               // write side latency from moon16 cntr
		       1 * 16 * subrate +                     // write side latency from moon16 cntr
		       (moon16_rx_phase*16*subrate -
			moon20_rx_phase*20*subrate) +         // latency through RXFIFO in Lapis
		       4 * 20 + 10 +                          // latency after RXFIFO in Lapis
		       rx_lapis_if_ui +
		       4 * 40 * subrate +                     // 4 pre-pipes in static shifter
		       4 * 40 * subrate +                     // 4 pre-pipes in decimator
		       4 * 40 * subrate +                     // 4 pre-pipes to translate disparity, etc. in match detector
		       -5.0 * 40 * subrate)                   // latency in SD from launch to first segment boundary
	/ (1.0*subrate);

    return rx_latency_eui;
}

// Calculate the oob latency in high speed ui.
double  evHsioTiming::oobLatencyHsui(int subrate) {

    // OOB circuit delay
    double oob_adly_hsui = 0;

    double oob_latency_hsui = (oob_adly_hsui +          // analog delay
			       7.0 * 40 +               // inherent delay in OOB circuit
			       5.0 * 40 * subrate +     // 5 effective pipes in launch path
			       -40 * subrate);          // oob/track edges to occur after seg boundary

    return oob_latency_hsui;
}

// Calculate the track latency in 40 effective ui
double  evHsioTiming::trackLatency40Eui(double period_in_ps, int subrate) {

    // Track circuit delay
    double track_adly_hsui = 0;

    double track_latency_hsui;
    track_latency_hsui = (track_adly_hsui               +                   	// analog delay
                          9 * 16                        +                       // sync + mode pipes in mlb_channel in Lapis
                          1.0 * 40                      +                       // inherent delay in track mode circuit sysclk domain
			  17 * 10 * 1000 / period_in_ps);                       // 17 10ns pipes expressed in ui in lapis_ifc and track_ctrl

    double track_latency_40eui = (track_latency_hsui / (40 * subrate)) + 0.5;
    return track_latency_40eui;
}


//-----------------------------------------------------------------------
//
// HsioMoonSettings
//
//-----------------------------------------------------------------------

//-----------------------------------------------------------------------
// calcMoonParams ()
// Calculate the MOON periods, offsets, and phases for a Lapis (one time domain)
//
// The clock domains are:
//      REFCLK:         1 ui
//      SYSCLK:         40 ui
//      RXCLK:          40 ui
//      RX20 (Lapis)    20 ui
//      TX16 (Lapis)    16 ui
//      RX16 (Lapis)    16 ui
//
// Fundamentally, moon values are UI count equivalent values. The various values
// keep the fifos centered and provide for starting various tasks at the proper
// phase of moon.
//
//-----------------------------------------------------------------------

void evHsioTiming::calcMoonParams (double user_per, int N_Count, int M_Count, int subrate, LapisMoonSettings &lms) {


    // Note: lapis_indiv (the pll input divider) = the "N" count.
    //       lapis_fbdiv (the pll feedback divider) = the "M" count.

    int moonScaleFactor = 10;	// A convenient way to increase the moon period.

    double period_in_ps = user_per * 1e12;		// in ps

    // Moon calcs need the value of the subrate (1, 2, 4, 8, 16, 32), not the exponent or range.
    int subDivValue = (0x01 << subrate);

    //    std::vector<unsigned int> ratioNumerators;

    // Generate the lcm of all the moon factors...
    //     ratioNumerators.push_back(16);
    //     ratioNumerators.push_back(20);
    //     ratioNumerators.push_back(40);

    // The calculated lcm of 40, 20, and 16
    //    lms.moonRefPeriod = NumericUtil::leastCommonMultiple(ratioNumerators);
    lms.moonRefPeriod = 80;

    // scale by subDivValue and denominator
    // moonRefPeriod must be bigger than (tx_latency_hsui + rx_latency_hsui)
    lms.moonRefPeriod *= (N_Count * subDivValue * moonScaleFactor);

    lms.moon40_period      = (((lms.moonRefPeriod * 2 * M_Count) / 40) / subDivValue) / N_Count;
    lms.moon16_period      = (((lms.moonRefPeriod * 2 * M_Count) / 16) / subDivValue) / N_Count;
    lms.moon20_period      = (((lms.moonRefPeriod * 2 * M_Count) / 20) / subDivValue) / N_Count;
    lms.moon40_sync_period =  ((lms.moonRefPeriod * 2 * M_Count) / 40) / N_Count;

    lms.moon16_rx_offset = lms.moon16_period*subDivValue-1;	// align to true moon
    lms.moon16_tx_offset = lms.moon16_period*subDivValue-1;    // align to true moon
    lms.moon20_rx_offset = lms.moon20_period*subDivValue-1;    // align to true moon
    lms.moon40_sync_offset = (lms.moon40_sync_period*HSIO_SYSCLK_DIV2) - 1;   // align rising edge sysclk to true moon


    //--------------------------------------------------------------------------
    // Calculate the TX moon phases:
    //     1.  moon16_tx_phase is set to a simple starting point.
    //
    //     2.  moon40_txp_phase (The PRIME phase) is programmed such that the
    //         tx_fifo in Lapis is kept at half full.
    //--------------------------------------------------------------------------

    // This is the PRIME phase, responsible for keeping the TXFIFO in Lapis 1/2 full.
    // The launch phase is calculated later.
    lms.moon40_txp_phase =  moon40TxpPhase(subDivValue);
    if (lms.moon40_txp_phase > (lms.moon40_period - 1)) {
	TR_DEBUG2(OINT, BIT_3, 0, "moon40_txp_phase is too large (%d, %d)", lms.moon40_txp_phase, lms.moon40_period);
	setFirstError(EVe_HSIO_MOON40_TXP_PHASE_ERROR);
    }

    //--------------------------------------------------------------------------
    // Calculate the RX moon phases:
    //     1.  moon16_rx_phase (in Lapis) is programmed to represent the pipeline latency from
    //         the DUT @ moon to input of the RXFIFO in Lapis.
    //     2.  moon20_rx_phase (in Lapis) is programmed such that the rx_fifo in Lapis
    //         is kept at half full.
    //--------------------------------------------------------------------------
    lms.moon16_rx_phase = moon16RxPhase(subDivValue,  lms.moon16_period);
    if (lms.moon16_rx_phase >= lms.moon16_period) {
	TR_DEBUG2(OINT, BIT_3, 0, "moon16_rx_phase is too large (%d, %d)", lms.moon16_rx_phase, lms.moon16_period);
	setFirstError(EVe_HSIO_MOON16_RX_PHASE_ERROR);
    }

    lms.moon20_rx_phase = moon20RxPhase(subDivValue, lms.moon20_period, lms.moon16_period);
    if (lms.moon20_rx_phase >= lms.moon20_period) {
	TR_DEBUG2(OINT, BIT_3, 0, "moon20_rx_phase is too large (%d, %d)", lms.moon20_rx_phase, lms.moon20_period);
	setFirstError(EVe_HSIO_MOON20_RX_PHASE_ERROR);
    }

    //----------------------------------------------------------------------
    // Now program the Moon launch phases based on the TX and RX Latencies
    // We don't have an AC cal engine.  The best we can do is to calculate
    // the latencies and "get close" because we don't have the proper shifters
    // in the SD and no AC cal engine to manipulate the PIs in Lapis.
    //----------------------------------------------------------------------

    // TX Latency:
    double tx_latency_eui  = txLatencyEui(subDivValue);
    double tx_latency_hsui = tx_latency_eui * subDivValue;
    double tx_latency_ps   = tx_latency_hsui * period_in_ps;

    lms.moon40_tx_latency = static_cast<unsigned32> (tx_latency_eui / 40.0 + 0.5);		// round up

    // RX Latency:
    double rx_latency_eui  = rxLatencyEui(subDivValue, lms.moon20_period, lms.moon16_period);
    double rx_latency_hsui = rx_latency_eui * subDivValue;
    double rx_latency_ps   = rx_latency_hsui * period_in_ps;

    // Round down so as not to miss match key
    lms.moon40_rx_latency = static_cast<unsigned32> (rx_latency_eui / 40.0);

    //-----------------------
    // TRACKING and Out of Band (OOB) latency
    //-----------------------
    // OOB needs to line up with the data at the DCL, so we need to program
    // the OOB analog delay, expressed in high speed ui.

    // OOB circuit delay
    double oob_latency_hsui = oobLatencyHsui(subDivValue);
    // For the OOB delay, program the difference between the TX latency and the oob latency
    double oob_corr_hsui = tx_latency_hsui - oob_latency_hsui;

    lms.oob_sysclks = static_cast<unsigned32> ((oob_corr_hsui / 40.0) + 0.5);
    if (lms.oob_sysclks >= 4096) {
	TR_DEBUG2(OINT, BIT_3, 0, "oob_sysclks count is too large (%d, %d)", lms.oob_sysclks, 4096);
	setFirstError(EVe_HSIO_OOB_SYSCLKS_ERROR);
    }

    // Track circuit delay
    double track_latency_40eui = trackLatency40Eui(period_in_ps, subDivValue);

    lms.track_40eui = static_cast<unsigned32> (track_latency_40eui);

//     if (track_latency_hsui > tx_latency_hsui) {
// 	TR_DEBUG2(OINT, BIT_3, 0, "track latency is too large (%d, %d)", track_latency_hsui, tx_latency_hsui);
// 	setFirstError(EVe_HSIO_TRACK_LAT_ERROR);
//     }

    if(getenv("EV_DUMP_LAPIS_SETTINGS")!= NULL) {
	std::cerr << " Moon Cal Results" << std::endl;
	std::cerr << " ---------------------------------" << std::endl;
	std::cerr << " tx_latency_eui     = " << tx_latency_eui << " eff_ui" << std::endl;
	std::cerr << " rx_latency_eui     = " << rx_latency_eui << " eff_ui" << std::endl;
	std::cerr << " moon40_tx_latency  = " << lms.moon40_tx_latency << std::endl;
	std::cerr << " moon40_rx_latency  = " << lms.moon40_rx_latency << std::endl;
	std::cerr << " oob_latency_hsui   = " << oob_latency_hsui  << std::endl;
	std::cerr << " track_latency_40eui= " << track_latency_40eui << std::endl;
	std::cerr << " oob_hsui           = " << oob_corr_hsui << std::endl;
	std::cerr << " oob_sysclks        = " << lms.oob_sysclks << std::endl;

	std::cerr << " ---------------------------------" << std::endl;
	std::cerr << " User Period in Ps  = " << period_in_ps << std::endl;
	std::cerr << " M pll multiplier   = " << M_Count << std::endl;
	std::cerr << " N pll divider      = " << N_Count << std::endl;
	std::cerr << " Subrate factor     = " << subDivValue << std::endl;
	std::cerr << " moonREF_period     = " << lms.moonRefPeriod << std::endl;
        std::cerr << " moon40_period      = " << lms.moon40_period << std::endl;
        std::cerr << " moon40_sync_period = " << lms.moon40_sync_period << std::endl;
        std::cerr << " moon40_sync_offset = " << lms.moon40_sync_offset << std::endl;
        std::cerr << " moon40_tx_latency  = " << lms.moon40_tx_latency << std::endl;
        std::cerr << " moon40_rx_latency  = " << lms.moon40_rx_latency << std::endl;
        std::cerr << " moon40_txp_phase   = " << lms.moon40_txp_phase << std::endl;
        std::cerr << " moon16_period      = " << lms.moon16_period << std::endl;
        std::cerr << " moon16_tx_phase    = " << lms.moon16_tx_phase << std::endl;
        std::cerr << " moon16_rx_phase    = " << lms.moon16_rx_phase << std::endl;
        std::cerr << " moon20_period      = " << lms.moon20_period << std::endl;
        std::cerr << " moon20_rx_phase    = " << lms.moon20_rx_phase << std::endl;
    }
}

//-------------------------------------------------------------------
// SET_MOON_REGISTERS()  Write periods, offsets, and phases to moon counters
//-------------------------------------------------------------------

void evHsioTiming::setMoonRegisters (int32 chnl, LapisMoonSettings &moons) {


    // SETUP_COMMON_MOONS --  program these along with TX MOONs

    // Lapis Moon Phase Synchronizer (40 bit domain)
    // Phases all programmed as AFTER moon

    const unsigned int moonsync_period_hi =
        (moons.moon40_sync_period >> 16) & EVr_LAPIS_MOON_SYNC_PER_HI_MASK;
    const unsigned int moonsync_period_lo =
        moons.moon40_sync_period & EVr_LAPIS_MOON_SYNC_PER_LO_MASK;
    const unsigned int moonsync_offset_hi =
        (moons.moon40_sync_offset >> 16) & EVr_LAPIS_MOON_SYNC_OFF_HI_MASK;
    const unsigned int moonsync_offset_lo =
        moons.moon40_sync_offset & EVr_LAPIS_MOON_SYNC_OFF_LO_MASK;

    evReg.Write(MNSNCPERHI, chnl, moonsync_period_hi);
    evReg.Write(MNSNCPERLO, chnl, moonsync_period_lo);
    evReg.Write(MNSNCOSHI,  chnl, moonsync_offset_hi);
    evReg.Write(MNSNCOSLO,  chnl, moonsync_offset_lo);
    evReg.Write(MNSNCONPHI, chnl, EVr_LAPIS_MOON_SYNC_ON_PH_HI_SETTING);
    evReg.Write(MNSNCONPLO, chnl, EVr_LAPIS_MOON_SYNC_ON_PH_LO_SETTING);
    evReg.Write(MNSNCPHOHI, chnl, EVr_LAPIS_MOON_SYNC_PH_OFF_HI_SETTING);
    evReg.Write(MNSNCPHOLO, chnl, EVr_LAPIS_MOON_SYNC_PH_OFF_LO_SETTING);

    // SERDES Ref Moon Setup
    // Phases programmed as BEFORE MOON
    //write synth moon count
    const unsigned int moon_hi =
	static_cast<unsigned int>((moons.moonRefPeriod >> 16) & EVr_LAPIS_SYNTH_MOON_HI_COUNT_MASK);
    const unsigned int moon_lo =
	static_cast<unsigned int>(moons.moonRefPeriod & EVr_LAPIS_SYNTH_MOON_LO_COUNT_MASK);
    evReg.Write(SYNTHMNHI, chnl, moon_hi);
    evReg.Write(SYNTHMNLO, chnl, moon_lo);
    // Write the synth moon offset.
    evReg.Write(SYNTHOS, chnl, EVr_LAPIS_SYNTH_OFF_SETTING);

    // SD PFGA TX MOON (this is global)
    evReg.Write(STX40MPER, chnl, moons.moon40_period);
    evReg.Write(STX40PPH,  chnl, moons.moon40_txp_phase);
    evReg.Write(STX40LAT,  chnl, moons.moon40_tx_latency);


    // SETUP_TX_MOONS
    // Transmit Channel Moon Anticipator (16 bit domain)
    // Phases programmed as BEFORE MOON
    //TXMOON (txmoon16)
    const unsigned int txmoon16_period_lo = moons.moon16_period & EVr_LAPIS_TXMOON_PER_LO_MASK;
    const unsigned int txmoon16_period_hi = (moons.moon16_period >> 16) & EVr_LAPIS_TXMOON_PER_HI_MASK;
    const unsigned int txmoon16_offset_lo = moons.moon16_tx_offset & EVr_LAPIS_TXMOON_OFF_LO_MASK;
    const unsigned int txmoon16_offset_hi = (moons.moon16_tx_offset >> 16) & EVr_LAPIS_TXMOON_OFF_HI_MASK;
    const unsigned int txmoon16_phase_lo = MOON16_TX_PHASE & EVr_LAPIS_TXMOON_PH_LO_MASK;
    const unsigned int txmoon16_phase_hi = (MOON16_TX_PHASE >> 16) & EVr_LAPIS_TXMOON_PH_HI_MASK;

    evReg.Write(TXMNPERHI, chnl, txmoon16_period_hi);
    evReg.Write(TXMNPERLO, chnl, txmoon16_period_lo);
    evReg.Write(TXMNOSHI,  chnl, txmoon16_offset_hi);
    evReg.Write(TXMNOSLO,  chnl, txmoon16_offset_lo);
    evReg.Write(TXMNPHHI,  chnl, txmoon16_phase_hi);
    evReg.Write(TXMNPHLO,  chnl, txmoon16_phase_lo);

    // set fifo read counter (transmit direction) to start at mid-value,
    // fifo write counter to 0 write enables included with decimal
    // values at correct bit positions
    // set default potomac tx fifo counter offsets
    // wrcnt is on 16 bit clk, rdcnt is on 8 bit clk
    // fifo is 4 deep on wr side, 8 deep on rd side
    // Lapis Potomac TXFIFO setup
    // This can be static initialization.
    evReg.Write(CMNCTL1, chnl, (EVr_LAPIS_FIFO_RCNT_WE |
				EVr_LAPIS_FIFO_RCNT_INIT |
				EVr_LAPIS_FIFO_WCNT_WE |
				EVr_LAPIS_FIFO_WCNT_INIT));


    // SETUP_RX_MOONS

    // Receive Channel Moon Anticipator (16 bit domain)
    // Phases programmed as BEFORE MOON
    // RXMOON (rxmoon16)
    const unsigned int rxmoon16_period_lo = moons.moon16_period & EVr_LAPIS_RXMOON0_PER_LO_MASK;
    const unsigned int rxmoon16_period_hi = (moons.moon16_period >> 16) & EVr_LAPIS_RXMOON0_PER_HI_MASK;
    const unsigned int rxmoon16_offset_lo = moons.moon16_rx_offset & EVr_LAPIS_RXMOON0_OFF_LO_MASK;
    const unsigned int rxmoon16_offset_hi = (moons.moon16_rx_offset >> 16) & EVr_LAPIS_RXMOON0_OFF_HI_MASK;
    const unsigned int rxmoon16_phase_lo  = moons.moon16_rx_phase & EVr_LAPIS_RXMOON0_PH_LO_MASK;
    const unsigned int rxmoon16_phase_hi  = (moons.moon16_rx_phase >> 16) & EVr_LAPIS_RXMOON0_PH_HI_MASK;

    evReg.Write(RXMN0PERHI, chnl, rxmoon16_period_hi);
    evReg.Write(RXMN0PERLO, chnl, rxmoon16_period_lo);
    evReg.Write(RXMN0OSHI,  chnl, rxmoon16_offset_hi);
    evReg.Write(RXMN0OSLO,  chnl, rxmoon16_offset_lo);
    evReg.Write(RXMN0PHHI,  chnl, rxmoon16_phase_hi);
    evReg.Write(RXMN0PHLO,  chnl, rxmoon16_phase_lo);

    // Receive Channel Moon Anticipator (20 bit domain)
    // Phases programmed as BEFORE MOON
    // RXMOON1  (rxmoon20)
    const unsigned int rxmoon20_period_lo = moons.moon20_period & EVr_LAPIS_RXMOON1_PER_LO_MASK;
    const unsigned int rxmoon20_period_hi = (moons.moon20_period >> 16) & EVr_LAPIS_RXMOON1_PER_HI_MASK;
    const unsigned int rxmoon20_offset_lo = moons.moon20_rx_offset & EVr_LAPIS_RXMOON1_OFF_LO_MASK;
    const unsigned int rxmoon20_offset_hi = (moons.moon20_rx_offset >> 16) & EVr_LAPIS_RXMOON1_OFF_HI_MASK;
    const unsigned int rxmoon20_phase_lo  = moons.moon20_rx_phase & EVr_LAPIS_RXMOON1_PH_LO_MASK;
    const unsigned int rxmoon20_phase_hi  = (moons.moon20_rx_phase >> 16) & EVr_LAPIS_RXMOON1_PH_HI_MASK;

    evReg.Write(RXMN1PERHI, chnl, rxmoon20_period_hi);
    evReg.Write(RXMN1PERLO, chnl, rxmoon20_period_lo);
    evReg.Write(RXMN1OSHI,  chnl, rxmoon20_offset_hi);
    evReg.Write(RXMN1OSLO,  chnl, rxmoon20_offset_lo);
    evReg.Write(RXMN1PHHI,  chnl, rxmoon20_phase_hi);
    evReg.Write(RXMN1PHLO,  chnl, rxmoon20_phase_lo);


    evReg.Write(SRX40LAT, chnl, moons.moon40_rx_latency);

    // oob latency correction
    evReg.Write(SOOBDLY, chnl, moons.oob_sysclks);

    // track latency correction
    evReg.Write(STRACKCTL, chnl, EVr_SERDES_TRACKING_SEL_SELF |
		EVr_SERDES_TRACKING_LAT_WE |
		(EVr_SERDES_TRACKING_LAT_MASK & moons.track_40eui));

    // Program the train timer in the Lapis (this could be set at init)
    evReg.Write(CMNCTL2, chnl, EVr_LAPIS_TRAIN_TIMER_WINDOW);

    // SD MOON PHASE FOR LAPIS MOON-GATED WRITES
    // The SP_TD_LAPIS_PHASE needs to be programmed by time domain
    // to match up with the phase used by LAPIS's RXMOON0 moon anticipator
    // This is so that (given hold time guaranteed by processing the write
    // in SD) there is ample setup time to the RXMOON0 phase when this
    // this feature is used to write the RXMOON0_VALID bit to start
    // the Lapis RX fifos.
    const unsigned32 sd_lapis_phase = ((moons.moon16_rx_phase*16)/40);
    evReg.Write(SLAPPHASE, chnl, sd_lapis_phase);

}	// end of setMoonRegisters()

// ---------------------------------------------------------------------------
// Static method to convert hsio_tester_ch to hsio_board_index
// Returns 0..MAX_HSIO_SYS_BOARD_QTY for valid hsio_tester_ch, -1 otherwise.
// ---------------------------------------------------------------------------
int evHsioTiming::
ConvertHsioTchToHsioBoardIndex (const int hsio_tester_ch)
{
    int hsio_board_index = -1;
    if (IS_HSIO_CH (hsio_tester_ch)) {
	hsio_board_index = HSIO_MAP_TO_NORMAL_CH (hsio_tester_ch) / PINS_PER_HSIO;
    } // if (IS_HSIO_CH (hsio_tester_ch))
    return (hsio_board_index);
} // evHsioTiming::ConvertHsioTchToHsioBoardIndex ()

// ---------------------------------------------------------------------------
// Static method to convert hsio_tester_ch to hsio_lapis_index
// Returns 0..EV_HSIO_MAX_SD_NUM for valid hsio_tester_ch, -1 otherwise.
// ---------------------------------------------------------------------------
int evHsioTiming::
ConvertHsioTchToHsioLapisIndex (const int hsio_tester_ch)
{
    int hsio_lapis_index = -1;
    if (IS_HSIO_CH (hsio_tester_ch)) {
	hsio_lapis_index = HSIO_MAP_TO_NORMAL_CH (hsio_tester_ch) / PINS_PER_LAPIS;
    } // if (IS_HSIO_CH (hsio_tester_ch))
    return (hsio_lapis_index);
} // evHsioTiming::ConvertHsioTchToHsioLapisIndex ()

// ---------------------------------------------------------------------------
// Static method to get the last programmed RefClkPeriod value
// ---------------------------------------------------------------------------
double evHsioTiming::
GetHsioRefClkPeriod (const int hsio_board_index)
{
    double return_value = TR_NO_FLOAT;
    if ((hsio_board_index >= 0) && (hsio_board_index < MAX_HSIO_SYS_BOARD_QTY)) {
	return_value = evHsioTiming::HsioRefClkPeriods[hsio_board_index];
    } // if ((hsio_board_index >= 0) && ...)
    return (return_value);
} // evHsioTiming::GetHsioRefClkPeriod ()

// ---------------------------------------------------------------------------
// Static method to cache the newly programmed RefClkPeriod value
// ---------------------------------------------------------------------------
void evHsioTiming::
SetHsioRefClkPeriod (const int hsio_board_index, const double hsio_refclk_period)
{
    if ((hsio_board_index >= 0) && (hsio_board_index < MAX_HSIO_SYS_BOARD_QTY)) {
	if (evHsioTiming::HsioRefClkPeriods[hsio_board_index] != hsio_refclk_period) {
	    evHsioTiming::HsioRefClkChanged[hsio_board_index] = true;
	    evHsioTiming::HsioRefClkPeriods[hsio_board_index] = hsio_refclk_period;
	    TR_DEBUG2 (OINT, BIT_4, 0, "evHsioTiming::SetHsioRefClkPeriod (%d, %g)", hsio_board_index, hsio_refclk_period);
	} // if (evHsioTiming::HsioRefClkPeriods[hsio_board_index] != hsio_refclk_period)
    } // if ((hsio_board_index >= 0) && ...)
} // evHsioTiming::SetHsioRefClkPeriod ()

// ---------------------------------------------------------------------------
// Static method to get the last programmed HsUiPeriod value
// ---------------------------------------------------------------------------
double evHsioTiming::
GetHsioHsUiPeriod (const int hsio_lapis_index)
{
    double return_value = TR_NO_FLOAT;
    if ((hsio_lapis_index >= 0) && (hsio_lapis_index < EV_HSIO_MAX_SD_NUM)) {
	return_value = evHsioTiming::HsioHsUiPeriods[hsio_lapis_index];
    } // if ((hsio_lapis_index >= 0) && ...)
    return (return_value);
} // evHsioTiming::GetHsioHsUiPeriod ()

// ---------------------------------------------------------------------------
// Static method to cache the newly programmed HsUiPeriod value
// ---------------------------------------------------------------------------
void evHsioTiming::
SetHsioHsUiPeriod (const int hsio_lapis_index, const double hsio_hsui_period)
{
    if ((hsio_lapis_index >= 0) && (hsio_lapis_index < EV_HSIO_MAX_SD_NUM)) {
	evHsioTiming::HsioHsUiPeriods[hsio_lapis_index] = hsio_hsui_period;
	TR_DEBUG2 (OINT, BIT_4, 0, "evHsioTiming::SetHsioHsUiPeriod (%d, %g)", hsio_lapis_index, hsio_hsui_period);
    } // if ((hsio_lapis_index >= 0) && ...)
} // evHsioTiming::SetHsioHsUiPeriod ()

// ---------------------------------------------------------------------------
// Static method to get the last M/N/SubRate value for hsio_lapis_index
// ---------------------------------------------------------------------------
int32 evHsioTiming::
GetHsioMNSubRateValue (const int hsio_lapis_index)
{
    int32 return_value = 0;
    if ((hsio_lapis_index >= 0) && (hsio_lapis_index < EV_HSIO_MAX_SD_NUM)) {
	return_value = evHsioTiming::Hsio_M_N_SubRates[hsio_lapis_index];
    } // if ((hsio_lapis_index >= 0) && ...)
    return (return_value);
} // evHsioTiming::GetHsioMNSubRateValue ()

// ---------------------------------------------------------------------------
// Static method to set the last M/N/SubRate value for hsio_lapis_index
// ---------------------------------------------------------------------------
void evHsioTiming::
SetHsioMNSubRateValue (const int hsio_lapis_index, const int32 hsio_lapis_mnsubrate_value)
{
    if ((hsio_lapis_index >= 0) && (hsio_lapis_index < EV_HSIO_MAX_SD_NUM)) {
	evHsioTiming::HsioLapisUsageArray[hsio_lapis_index] = 1; // Update the LapisUsageArray to indicate Lapis programmed
	if (evHsioTiming::Hsio_M_N_SubRates[hsio_lapis_index] != hsio_lapis_mnsubrate_value) {
	    evHsioTiming::Hsio_RatioChanged[hsio_lapis_index] = 1;
	    evHsioTiming::Hsio_M_N_SubRates[hsio_lapis_index] = hsio_lapis_mnsubrate_value;
	    TR_DEBUG2 (OINT, BIT_4, 0, "evHsioTiming::SetHsioMNSubRateValue (%d, 0x%08x)", hsio_lapis_index, hsio_lapis_mnsubrate_value);
	} // if (evHsioTiming::Hsio_M_N_SubRates[hsio_lapis_index] != hsio_lapis_mnsubrate_value)
    } // if ((hsio_board_index >= 0) && ...)
} // evHsioTiming::SetHsioMNSubRateValue ()

// ---------------------------------------------------------------------------
// Static method to get the Hsio RefClk change flag for hsio_board_index
// ---------------------------------------------------------------------------
bool evHsioTiming::
HasHsioRefClkChanged (const int hsio_board_index)
{
    bool return_value = false;
    if ((hsio_board_index >= 0) && (hsio_board_index < MAX_HSIO_SYS_BOARD_QTY)) {
	return_value = evHsioTiming::HsioRefClkChanged[hsio_board_index];
    } // if ((hsio_board_index >= 0) && ...)
    return (return_value);
} // evHsioTiming::HasHsioRefClkChanged ()

// ---------------------------------------------------------------------------
// Static method to get the Lapis M/N/SubRate ratio change flag for hsio_lapis_index
// ---------------------------------------------------------------------------
bool evHsioTiming::
HasHsioRatioChanged (const int hsio_lapis_index)
{
    bool return_value = false;
    if ((hsio_lapis_index >= 0) && (hsio_lapis_index < EV_HSIO_MAX_SD_NUM)) {
	return_value = evHsioTiming::Hsio_RatioChanged[hsio_lapis_index];
    } // if ((hsio_board_index >= 0) && ...)
    return (return_value);
} // evHsioTiming::HasHsioRatioChanged ()

// ---------------------------------------------------------------------------
// Static method to get the Lapis usage flag for hsio_lapis_index
// ---------------------------------------------------------------------------
bool evHsioTiming::
HasHsioLapisUsed (const int hsio_lapis_index)
{
    bool return_value = false;
    if ((hsio_lapis_index >= 0) && (hsio_lapis_index < EV_HSIO_MAX_SD_NUM)) {
	return_value = evHsioTiming::HsioLapisUsageArray[hsio_lapis_index];
    } // if ((hsio_board_index >= 0) && ...)
    return (return_value);
} // evHsioTiming::HasHsioLapisUsed ()

// ---------------------------------------------------------------------------
// Static method to reset the Lapis usage flag
// ---------------------------------------------------------------------------
void evHsioTiming::
ResetLapisUsageArray (const bool end_of_test_reset)
{
    if (end_of_test_reset == true) {
	for (int ii = 0; ii < MAX_HSIO_SYS_BOARD_QTY; ii++) {
	    evHsioTiming::HsioRefClkPeriods[ii] = TR_NO_FLOAT;
	} // for (int ii = 0; ...)
	for (int ii = 0; ii < EV_HSIO_MAX_SD_NUM; ii++) {
	    evHsioTiming::HsioHsUiPeriods[ii] = TR_NO_FLOAT;
	    evHsioTiming::Hsio_M_N_SubRates[ii] = 0;
	} // for (int ii = 0; ...)
    } // if (end_of_test_reset == true)
    evHsioTiming::HsioRefClkChanged.reset ();
    evHsioTiming::Hsio_RatioChanged.reset ();
    evHsioTiming::HsioLapisUsageArray.reset ();
    evHsioTiming::HsioPinList.reset ();
} // evHsioTiming::ResetLapisUsageArray ()

// ---------------------------------------------------------------------------
// Static method to update the HSIO tester channel usage (HsioPinList) for the given Pgid
// ---------------------------------------------------------------------------
void evHsioTiming::
UpdateHsioPinListUsage (const int pgid)
{
    int chnl = TR_NULL_PIN;
    evHsioIterator Loop (pgid, evHsioIterator::ev_hsio_chan_grp_2);  // fmt002, one bit per P/N usage
    while ((chnl = Loop.Next ()) != TR_NULL_PIN) {
	evHsioTiming::HsioPinList[HSIO_MAP_TO_NORMAL_CH (chnl)] = 1;
    } // while ((chnl = Loop.Next ()) != TR_NULL_PIN)
} // evHsioTiming::UpdateHsioPinListUsage ()

// ---------------------------------------------------------------------------
// Static method to return the tester channel (FMT002) usage for haio_lapis_index
//
// '1' indicates valid usage
// '0' indicates no    usage
//
// +-----------------------+
// | R  T  R  T  R  T  R  T|
// | X  X  X  X  X  X  X  X|
// | 3  3  2  2  1  1  0  0|
// +-----------+-----------+
//   7  6  5  4  3  2  1  0
//
// ---------------------------------------------------------------------------
int evHsioTiming::
GetLapisChannelUsage (const int hsio_lapis_index)
{
    int lapisChannelUsage = 0;
    int normalized_starting_lapis_tch = hsio_lapis_index * PINS_PER_LAPIS;
    for (int ii = 0; ii < PINS_PER_LAPIS; ii++) {
	int normalized_lapis_tch = normalized_starting_lapis_tch + ii;
	if (evHsioTiming::HsioPinList[normalized_lapis_tch]) {
	    // Merge (P+N) together as single bit
	    lapisChannelUsage |= (0x1 << (ii >> 1));
	} // if (evHsioTiming::HsioPinList[normalized_lapis_tch])
    } // for (int ii = 0; ...)
    return (lapisChannelUsage);
} // evHsioTiming::GetLapisChannelUsage ()

// ---------------------------------------------------------------------------
// Static method to convert the LapisChannelUsage for SLNCHCTL programming
// Note: Input lapis_channel_usage expected in the following format
//
// '1' indicates valid usage
// '0' indicates no    usage
//
// +-----------------------+
// | R  T  R  T  R  T  R  T|
// | X  X  X  X  X  X  X  X|
// | 3  3  2  2  1  1  0  0|
// +-----------+-----------+
//   7  6  5  4  3  2  1  0
//
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
int evHsioTiming::
CovertLapisChannelsForSLNCHCTL (const int lapis_channel_usage, const bool add_wp)
{
    int return_SLNCHCTL_channel_value = 0;
    // Convert the TX channels to corresponding SLNCHCTL enable
    if (lapis_channel_usage & 0x1) {
	return_SLNCHCTL_channel_value |= EVr_SERDES_SLNCHCTL_TX0_LAUNCH_ENABLE;
    }
    if (lapis_channel_usage & 0x4) {
	return_SLNCHCTL_channel_value |= EVr_SERDES_SLNCHCTL_TX1_LAUNCH_ENABLE;
    }
    if (lapis_channel_usage & 0x10) {
	return_SLNCHCTL_channel_value |= EVr_SERDES_SLNCHCTL_TX2_LAUNCH_ENABLE;
    }
    if (lapis_channel_usage & 0x40) {
	return_SLNCHCTL_channel_value |= EVr_SERDES_SLNCHCTL_TX3_LAUNCH_ENABLE;
    }
    // Convert the RX channels to corresponding SLNCHCTL enable
    if (lapis_channel_usage & 0x2) {
	return_SLNCHCTL_channel_value |= EVr_SERDES_SLNCHCTL_RX0_LAUNCH_ENABLE;
    }
    if (lapis_channel_usage & 0x8) {
	return_SLNCHCTL_channel_value |= EVr_SERDES_SLNCHCTL_RX1_LAUNCH_ENABLE;
    }
    if (lapis_channel_usage & 0x20) {
	return_SLNCHCTL_channel_value |= EVr_SERDES_SLNCHCTL_RX2_LAUNCH_ENABLE;
    }
    if (lapis_channel_usage & 0x80) {
	return_SLNCHCTL_channel_value |= EVr_SERDES_SLNCHCTL_RX3_LAUNCH_ENABLE;
    }
    return (return_SLNCHCTL_channel_value);
} // evHsioTiming::CovertLapisChannelsForSLNCHCTL ()

// ---------------------------------------------------------------------------

void evHsioTiming::lapisDumpRegisters(int pgid, double ddsPer) {

    int32 chnl;

    // check for regular tester channel passed down.
    bool pgidIsTch = ((pgid >= HSIOTX1P) && (pgid <= HSIORX64N));


    // Loop through the lapii and dump registers.
    evHsioIterator LoopA(pgid, evHsioIterator::ev_hsio_chan_grp_16);
    while (((chnl = LoopA.Next()) != TR_NULL_PIN) || pgidIsTch) {
	if (pgidIsTch) {
	    chnl = pgid;
	    pgidIsTch = false;
	}

	std::cerr << std::dec;
	std::cerr << "\nLapis FMT016 Register settings - channel " << chnl << std::endl;
	std::cerr << "-------------------------------------------------------------" << std::endl;
	std::cerr << std::hex;
	std::cerr << "ID_LO			(IDLO)		= " << evReg.Read(IDLO, chnl) << std::endl;
	std::cerr << "ID_HI			(IDHI)		= " << evReg.Read(IDHI, chnl) << std::endl;
	std::cerr << "PROTOCOL_LO		(PROTOCLLO)	= " << evReg.Read(PROTOCLLO, chnl) << std::endl;
	std::cerr << "PROTOCOL_HI		(PROTOCLHI)	= " << evReg.Read(PROTOCLHI, chnl) << std::endl;
	std::cerr << "MODE_LO			(MDLO)		= " << evReg.Read(MDLO, chnl) << std::endl;
	std::cerr << "MODE_HI			(MDHI)		= " << evReg.Read(MDHI, chnl) << std::endl;
	std::cerr << "DIAGNOSTIC_LO		(DIAGLO)	= " << evReg.Read(DIAGLO, chnl) << std::endl;
	std::cerr << "DIAGNOSTIC_HI		(DIAGHI)	= " << evReg.Read(DIAGHI, chnl) << std::endl;
	std::cerr << "COMMON_CTRL0		(CMNCTL0)	= " << evReg.Read(CMNCTL0, chnl) << std::endl;
	std::cerr << "COMMON_CTRL1		(CMNCTL1)	= " << evReg.Read(CMNCTL1, chnl) << std::endl;
	std::cerr << "COMMON_CTRL2		(CMNCTL2)	= " << evReg.Read(CMNCTL2, chnl) << std::endl;
	std::cerr << "SIGDET_MASK		(SIGDETMSK)	= " << evReg.Read(SIGDETMSK, chnl) << std::endl;
	std::cerr << "CDRLOCK_MASK		(CDRLOCKMSK)	= " << evReg.Read(CDRLOCKMSK, chnl) << std::endl;
	std::cerr << "COMMON_PICTRL		(CMNPICTL)	= " << evReg.Read(CMNPICTL, chnl) << std::endl;
	std::cerr << "POWER_MGMT		(POWERMGMT)	= " << evReg.Read(POWERMGMT, chnl) << std::endl;
	std::cerr << "SERDES_VCAL		(SDVCAL)	= " << evReg.Read(SDVCAL, chnl) << std::endl;
	std::cerr << "SERDES_RCAL		(SDRCAL)	= " << evReg.Read(SDRCAL, chnl) << std::endl;
	std::cerr << "LVDS1_RCAL		(LVDS1RCAL)	= " << evReg.Read(LVDS1RCAL, chnl) << std::endl;
	std::cerr << "LVDS2_RCAL		(LVDS2RCAL)	= " << evReg.Read(LVDS2RCAL, chnl) << std::endl;
	std::cerr << "LANE_SELECT		(LNSEL)		= " << evReg.Read(LNSEL, chnl) << std::endl;
	std::cerr << "MASTER_SELECT		(MASTERSEL)	= " << evReg.Read(MASTERSEL, chnl) << std::endl;
	std::cerr << "SYNTH_CONTROL		(SYNTHCTRL)	= " << evReg.Read(SYNTHCTRL, chnl) << std::endl;
	std::cerr << "SYNTH_FREQ		(SYNTHFREQ)	= " << evReg.Read(SYNTHFREQ, chnl) << std::endl;
	std::cerr << "SYNTH_OFFSET		(SYNTHOS)	= " << evReg.Read(SYNTHOS, chnl) << std::endl;
	std::cerr << "SYNTH_MOON_LO		(SYNTHMNLO)	= " << evReg.Read(SYNTHMNLO, chnl) << std::endl;
	std::cerr << "SYNTH_MOON_HI		(SYNTHMNHI)	= " << evReg.Read(SYNTHMNHI, chnl) << std::endl;
	std::cerr << "MOONSYNC_PER_LO		(MNSNCPERLO)	= " << evReg.Read(MNSNCPERLO, chnl) << std::endl;
	std::cerr << "MOONSYNC_PER_HI		(MNSNCPERHI)	= " << evReg.Read(MNSNCPERHI, chnl) << std::endl;
	std::cerr << "MOONSYNC_OFFSET_LO	(MNSNCOSLO)	= " << evReg.Read(MNSNCOSLO, chnl) << std::endl;
	std::cerr << "MOONSYNC_OFFSET_HI	(MNSNCOSHI)	= " << evReg.Read(MNSNCOSHI, chnl) << std::endl;
	std::cerr << "MOONSYNC_ONPHASE_LO	(MNSNCONPLO)	= " << evReg.Read(MNSNCONPLO, chnl) << std::endl;
	std::cerr << "MOONSYNC_ONPHASE_HI	(MNSNCONPHI)	= " << evReg.Read(MNSNCONPHI, chnl) << std::endl;
	std::cerr << "MOONSYNC_PHASEOFF_LO	(MNSNCPHOLO)	= " << evReg.Read(MNSNCPHOLO, chnl) << std::endl;
	std::cerr << "MOONSYNC_PHASEOFF_HI	(MNSNCPHOHI)	= " << evReg.Read(MNSNCPHOHI, chnl) << std::endl;
	std::cerr << "TXMOON_PER_LO		(TXMNPERLO)	= " << evReg.Read(TXMNPERLO, chnl) << std::endl;
	std::cerr << "TXMOON_PER_HI		(TXMNPERHI)	= " << evReg.Read(TXMNPERHI, chnl) << std::endl;
	std::cerr << "TXMOON_OFFSET_LO		(TXMNOSLO)	= " << evReg.Read(TXMNOSLO, chnl) << std::endl;
	std::cerr << "TXMOON_OFFSET_HI		(TXMNOSHI)	= " << evReg.Read(TXMNOSHI, chnl) << std::endl;
	std::cerr << "TXMOON_PHASE_LO		(TXMNPHLO)	= " << evReg.Read(TXMNPHLO, chnl) << std::endl;
	std::cerr << "TXMOON_PHASE_HI		(TXMNPHHI)	= " << evReg.Read(TXMNPHHI, chnl) << std::endl;
	std::cerr << "RXMOON0_PER_LO		(RXMN0PERLO)	= " << evReg.Read(RXMN0PERLO, chnl) << std::endl;
	std::cerr << "RXMOON0_PER_HI		(RXMN0PERHI)	= " << evReg.Read(RXMN0PERHI, chnl) << std::endl;
	std::cerr << "RXMOON0_OFFSET_LO		(RXMN0OSLO)	= " << evReg.Read(RXMN0OSLO, chnl) << std::endl;
	std::cerr << "RXMOON0_OFFSET_HI		(RXMN0OSHI)	= " << evReg.Read(RXMN0OSHI, chnl) << std::endl;
	std::cerr << "RXMOON0_PHASE_LO		(RXMN0PHLO)	= " << evReg.Read(RXMN0PHLO, chnl) << std::endl;
	std::cerr << "RXMOON0_PHASE_HI		(RXMN0PHHI)	= " << evReg.Read(RXMN0PHHI, chnl) << std::endl;
	std::cerr << "RXMOON1_PER_LO		(RXMN1PERLO)	= " << evReg.Read(RXMN1PERLO, chnl) << std::endl;
	std::cerr << "RXMOON1_PER_HI		(RXMN1PERHI)	= " << evReg.Read(RXMN1PERHI, chnl) << std::endl;
	std::cerr << "RXMOON1_OFFSET_LO		(RXMN1OSLO)	= " << evReg.Read(RXMN1OSLO, chnl) << std::endl;
	std::cerr << "RXMOON1_OFFSET_HI		(RXMN1OSHI)	= " << evReg.Read(RXMN1OSHI, chnl) << std::endl;
	std::cerr << "RXMOON1_PHASE_LO		(RXMN1PHLO)	= " << evReg.Read(RXMN1PHLO, chnl) << std::endl;
	std::cerr << "RXMOON1_PHASE_HI		(RXMN1PHHI)	= " << evReg.Read(RXMN1PHHI, chnl) << std::endl;
	std::cerr << "\nDDS Freq (MHz) = "                          << (1.0 / (ddsPer * 1e6))
		  << "  period in ps = "                            << (ddsPer * 1e12) << std::endl;

	// Start the freq. counter for debug
	evReg.Write(SSCCNTCSR, chnl, 0x4000 | (1000 << 1));	// 1000 counts of 33.33MHz clk
	evReg.Write(SSCCNTCSR, chnl, (0x01));			// Tell the counter to go
	double timeout = .10;	// .1 second time out value.
	double endtime = ev_GetTime() + timeout;
	while (ev_GetTime() < endtime) { sched_yield(); }
	int sysclkCount = evReg.Read(SSCCNTCSR, chnl);	// Read back

	sysclkCount >>= 15;
	double sysPer = (double)(1000 * 30) / (double)sysclkCount;
	std::cerr << "\nSYS CLK Freq (MHz) = " << (1000 / sysPer) << "  period (ns) =  " << sysPer << std::endl;

    }

    // check for regular tester channel passed down.
    pgidIsTch = ((pgid >= HSIOTX1P) && (pgid <= HSIORX64N));

    // Loop through the pins and dump registers
    evHsioIterator LoopB(pgid, evHsioIterator::ev_hsio_chan_grp_1);
    while (((chnl = LoopB.Next()) != TR_NULL_PIN) || pgidIsTch) {
	if (pgidIsTch) {
	    chnl = pgid;
	    pgidIsTch = false;
	}

	std::cerr << std::dec;
	std::cerr << "\nLapis FMT002 Register settings - channel " << chnl << std::endl;
	std::cerr << "-------------------------------------------------------------" << std::endl;
	std::cerr << std::hex;
	std::cerr << "LANE_CTRL0		(LNCTRL0)	= " << evReg.Read(LNCTRL0, chnl) << std::endl;
	std::cerr << "LANE_CTRL1		(LNCTRL1)	= " << evReg.Read(LNCTRL1, chnl) << std::endl;
	std::cerr << "LANE_PWR_MGMT		(LNPWRMGMT)	= " << evReg.Read(LNPWRMGMT, chnl) << std::endl;
	std::cerr << "LANE_LOOP			(LANELOOP)	= " << evReg.Read(LANELOOP, chnl) << std::endl;
	std::cerr << "LANE_SERDES_BIST		(LNSDBIST)	= " << evReg.Read(LNSDBIST, chnl) << std::endl;
	std::cerr << "LANE_CDM_BIST		(LNCDMBIST)	= " << evReg.Read(LNCDMBIST, chnl) << std::endl;
	std::cerr << "LANE_PICTRL0		(LNPICTRL0)	= " << evReg.Read(LNPICTRL0, chnl) << std::endl;
	std::cerr << "LANE_PICTRL1		(LNPICTRL1)	= " << evReg.Read(LNPICTRL1, chnl) << std::endl;
	std::cerr << "LANE_PICTRL2		(LNPICTRL2)	= " << evReg.Read(LNPICTRL2, chnl) << std::endl;
	std::cerr << "LANE_PICTRL3		(LNPICTRL3)	= " << evReg.Read(LNPICTRL3, chnl) << std::endl;
	std::cerr << "LANE_TXCTRL0		(LNTXCTL0)	= " << evReg.Read(LNTXCTL0, chnl) << std::endl;
	std::cerr << "LANE_RXCTRL0		(LNRXCTL0)	= " << evReg.Read(LNRXCTL0, chnl) << std::endl;
	std::cerr << "LANE_RXCTRL1		(LNRXCTL1)	= " << evReg.Read(LNRXCTL1, chnl) << std::endl;

    }
    std::cerr << std::dec << std::endl;

}
