///////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 2007 by LTX,                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX reserves all rights, title and interest with respect to copying,        //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
//
// Module:  tmuChecker.h
//
// Purpose: Contains #definitions and global declarations
//          which are common to all tmu checker test methods
//
// History:
//
////////////////////////////////////////////////////////////////////////////////////
#ifndef   INCLUDED_TMUCHECKER_H
#define   INCLUDED_TMUCHECKER_H

#if !defined(TESTER_STRUCT_H)
#endif

#include <FX1_reg_diagnostic.h>  //For DiagInfoSize
#include <RunTimeData.hxx>

#include "msd/etic/EVm_TMU.h"
#include <evIterator.hxx>
#include <IDrivers.h>

#include <diagCriteria.hxx>

#include <breakOnFail.hxx>
#include <breakInTest.hxx>

//---------------------------------------------------------------------
// Global constants for the TMU/TMP checker
//---------------------------------------------------------------------

#define TMUCK_CHICKLET_PART_NUMBER_STRING    "956-1122-01"
#define TMUCK_OVI_CHAN                       VI_CHAN2

// Datalog channels: (n=1..4)
//   Channel 1 = FXTMU<n>_A
//   Channel 2 = FXTMU<n>_B
//   Channel 3 = FXTMU<n>_TRIG
//   Channel 0 = circuits which are not channel-specific
#define TMUCK_CHANS_PER_SLOT                 3     /* 1..3 */
#define TMUCK_DLOG_CHANS_PER_SLOT            4     /* 0..3 */

//PATHS DEFINED
#define TMP_MIN_DIRECT_PATH_VOLTAGE          (-2.5)
#define TMP_MAX_DIRECT_PATH_VOLTAGE          (2.5)
#define TMP_MIN_INDIRECT_PATH_VOLTAGE        (-2.5)
#define TMP_MAX_INDIRECT_PATH_VOLTAGE        (2.5)
#define TMP_MIN_BUFFERED_PATH_25V_VOLTAGE    (-5.0)
#define TMP_MAX_BUFFERED_PATH_25V_VOLTAGE    (25.0)
#define TMP_MIN_BUFFERED_PATH_100V_VOLTAGE   (-15.0)
#define TMP_MAX_BUFFERED_PATH_100V_VOLTAGE   (100.0)

//---------------------------------------------------------------------
// Relay delays, Measurement settling times, and timeouts:
// (All started at 50ms; reduce them after the code is debugged)
//---------------------------------------------------------------------

#define TMUCK_OVI_GATE_DELAY                 (0.008)
#define TMUCK_OVI_RELAY_DELAY                (0.005)
#define TMUCK_OVI_SETTLING_DELAY             (0.008)
#define TMUCK_TMU_RELAY_DELAY                (0.005)
#define TMUCK_TMU_CALPOT_DELAY               (0.010)
#define TMUCK_TMU_START_SELFTEST_DELAY       (0.005)
#define TMUCK_TMU_DELAY                      (0.020)

//---------------------------------------------------------------------
// Levels values that are identical for all tests:
//---------------------------------------------------------------------

#define TMBD_DIRECT_VOL                         (500.0E-3)
#define TMBD_DIRECT_VOH                         (1500.0E-3)
#define TMBD_INDIRECT_VOL                       (500.0E-3)
#define TMBD_INDIRECT_VOH                       (1500.0E-3)
#define TMBD_25VBUFFERED_VOL                    (0.2 * 15 + 0.5 * TMBD_25VBUFFERED_VOL_HYST)
#define TMBD_25VBUFFERED_VOH                    (0.8 * 15 - 0.5 * TMBD_25VBUFFERED_VOH_HYST)
#define TMBD_25VBUFFERED_LOW_VOL                (0.3 *  5 + 0.5 * TMBD_25VBUFFERED_VOL_HYST)
#define TMBD_25VBUFFERED_LOW_VOH                (0.7 *  5 - 0.5 * TMBD_25VBUFFERED_VOH_HYST)
#define TMBD_100VBUFFERED_VOL                   (5000.0E-3)
#define TMBD_100VBUFFERED_VOH                   (10000.0E-3)
#define TMBD_TRIG_DIRECT_VOLT                   (750.0E-3)
#define TMBD_TRIG_INDIRECT_VOLT                 (750.0E-3)
#define TMBD_TRIG_25VBUFFERED_VOLT              (0.5 * 15)
#define TMBD_TRIG_100VBUFFERED_VOLT             (0.5 * 15)
#define TMBD_DIRECT_VOL_HYST                    ( 99.9E-3)
#define TMBD_DIRECT_VOH_HYST                    ( 99.9E-3)
#define TMBD_INDIRECT_VOL_HYST                  ( 99.9E-3)
#define TMBD_INDIRECT_VOH_HYST                  ( 99.9E-3)
#define TMBD_25VBUFFERED_VOL_HYST               (200.0E-3)
#define TMBD_25VBUFFERED_VOH_HYST               (200.0E-3)
#define TMBD_100VBUFFERED_VOL_HYST              (500.0E-3)
#define TMBD_100VBUFFERED_VOH_HYST              (500.0E-3)
#define TMBD_TRIG_DIRECT_HYST                   ( 99.9E-3)
#define TMBD_TRIG_INDIRECT_HYST                 ( 99.9E-3)
#define TMBD_TRIG_25VBUFFERED_HYST              (200.0E-3)
#define TMBD_TRIG_100VBUFFERED_HYST             (500.0E-3)


//--------------------------------------------------------------------
// Limits for connectivity test
//--------------------------------------------------------------------

#define TMBD_FREQUENCY_12US_UP                  (83.34E+3)
#define TMBD_FREQUENCY_12US_LOW                 (83.32E+3)
#define TMBD_FREQUENCY_0uS_LOW                  (0.0)
#define TMBD_FREQUENCY_0uS_UP                   (0.0)

//--------------------------------------------------------------------
#define TMUCK_CALPOT_USE_DEFAULT -1

//--------------------------------------------------------------------
// Pulse and Period generate waveform
// -------------------------------------------------------------------

#define TMBD_SELF_TEST_PERIOD_12US              (0x18F)   //12us
#define TMBD_SELF_TEST_PULSE_12US               (0xC7)   


//---------------------------------------------------------------------
// MACROS
//---------------------------------------------------------------------

// These macros assume tmpPin is a Pgid representing a "Direct path Tmu" (aka TMP)

namespace XS_DIAGS {
// These functions replace obsolete Envision macros.
	// Return crate for a given pin.  0 <= crate <= 3
	int GETTMUCRATE(EV_Pgid const pgid);

	// Return tester slot for a given pin.  0 <= slot <= 128
	int GETTMUSLOT(EV_Pgid const pgid);

	// Return the OVI slot associated with the current TMU pin (i.e. the
	// master OVI for the crate with the TMU.
	inline int GETOVISLOT(EV_Pgid const pgid)  { return(2 + 32*GETTMUCRATE(pgid)); }

	// Returns 1-based channel number (1 = A = Start, 2 = B = Stop, 3 = TRIG = Trigger)
	int getTmuChannel(EV_Pgid const pgid);

	// Looks up the equivalent TMU "A" pin to match the passed-in TMU trigger pin.
	// E.g. pass in Pgid of FXTMU1_TRIG, get back FXTMU1_A
	EV_Pgid tmuckGetTmuSignalPin(const EV_Pgid& inputpin);

	// Looks up the equivalent TMU "TRIG" pin to match the passed-in TMU start/stop pin.
	// E.g. pass in Pgid of FXTMU1_A, get back FXTMU1_TRIG, or pass FXTMU2_B, get back FXTMU2_TRIG
	EV_Pgid getTmuArmPin(const EV_Pgid& inputpin);

	// Returns true if the given pin is a start pin (e.g. FXTMU1_A, FXTMU2_A, etc.)
	bool isSart(EV_Pgid const pgid);

	// Returns true if the given pin is a stop pin (e.g. FXTMU1_B, FXTMU2_B, etc.)
	bool isStop(EV_Pgid const pgid);

	// Returns first instance of FTMU board, FXTMU1_A
	int firstFxtmuInstanse();

	// Returns true if the given input is a trigger (e.g. FXTMU1_TRIG, FXTMU2_TRIG, etc.)
	bool isFxtmuTriggerInput(const int input);

	// Returns true if the given pin is a trigger pin (e.g. FXTMU1_TRIG, FXTMU2_TRIG, etc.)
	bool IS_TRIGGER(EV_Pgid const pgid);

	// Used to add a warning message in datalog of Factory tests if there is a selected TMU in slot other than 17
	void validateTmuSlot(evc_Pgid evc_pins);

}

#if 0
// Unison cannot depend on any definitions from tester_resource.h
#define GETTMUCRATE(tmpPin) ((tmpPin.GetTCNum() - FXTMU1_A)/TMUCK_CHANS_PER_SLOT)
#define GETTMUSLOT(tmpPin)  (17 + 32*GETTMUCRATE(tmpPin))
#define GETOVISLOT(tmpPin)  ( 2 + 32*GETTMUCRATE(tmpPin))
#define IS_TRIGGER(tmpPin)  (((tmpPin.GetTCNum() - FXTMU1_A) % TMUCK_CHANS_PER_SLOT) == FXTMU1_TRIG)
#endif

#endif /* INCLUDED_TMUCHECKER_H */
