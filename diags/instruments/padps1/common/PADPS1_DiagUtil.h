#pragma once

/*************************************************************************\
* (c) Copyright 2016-2016, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: PADPS1_DiagUtil.h
//
// Purpose: Utility functions for use by PADPS1 diags.
//
// History:
//   06/20/2016              Created
//
//////////////////////////////////////////////////////////////////////////

#include <tuple>
// This hdr file provides register definitions for the SetCompensation enums.
#include "registers/PADPS1.h"
#include "DcvTypedefs.h"
#include "stdarg.h"
#include "string"

namespace DCV {
	enum checkerMode {
		// Values correspond to integers used in the XML files, for task parameter
		// CCV_MODE.
		checker = 1,
		calibrate = 2,
		verify = 3,
		verify4chan = 4,  // 4-channel (user mode) verify
	};

	// The key for the gain and offset maps is comprised of voltage / current
	// range, slot, and channel.  The second is the measured value (offset or
	// gain).  The maps are used for temporary storage of cal values.
	typedef std::tuple<int,int,int> slotChanKey;
	typedef std::map<slotChanKey, double> slotChanMap;

	// Constant arrays and structs used by the PADPS1	diags are declared here.
	// They are defined (storage allocated) once, in the.cpp file.

	// This is the order that the current ranges are tested in HCOVI cal.
	// Current ranges are listed here in highest to lowest.  
	// iRangeMax contains the user maximum values.  dacRangeMax has the max DAC
	// values:  this allows headroom for calibration.
	extern double const iRangeMax[];
	extern double const dacRangeMax[];
	// double const dacOffset[]    = DAC offsets[rng] = dacRangeMax/2.0
	// Increment to use for test points
	extern double const inc[];
	// User-friendly strings used for datalogging current ranges.
	extern std::string const iRangeNames[];
	extern std::string const iRangeNames4Chan[];
	// User-friendly strings used for datalogging compensation settings.
	extern std::string const compGain1Strings[];
	extern std::string const compGain2Strings[];
	extern std::string const compTimeStrings[];
	// What scaling to use for each current range when datalogging.  Do not use
	// "auto," because the scaling should not change within a single range.
	extern int const dlogScaling[];
	// IForce settling delay, per range (in microsec)
	// TODO:  characterize the proper settling time.
	extern unsigned const iDelay[]; 
	extern unsigned const numRanges;

	// Convert / map cal/diag current ranges (index) to PADps1CalData current
	// ranges (value).  Cal/diag ranges are highest current first, as shown
	// above, and PADps1CalData ranges are lowest current first.
	extern int const iRangeLookup[];

}

class utl_IPinML;

namespace UTL {
	class PinM;
}

namespace LTXC {
namespace Core {
	class Resource;
}
}

class PADPS1_DiagUtil {
	public:

		PADPS1_DiagUtil();
		~PADPS1_DiagUtil() {};

		// Wait for a hardware-relative delay to elapse.
		// Args
		//   rsrc  - Testerbus resource identifying the slot where the wait will
		//           occur
		//   delay - delay in microseconds
		static void hdwWait(LTXC::Core::Resource rsrc, int delay);

		// Return a flag indicating if diags are running from SMC+.
		// True = SMC+, false = optool.
		static bool IsSequencerSMCPlus();

		// Return a flag indicating if diags are running in factory mode.  For
		// SMC+, this is controlled by a checkbox in the user preferences.
		// For Optool, this is controlled by an opvar named FACTORY_FLOW.
		// True = factory mode, false = not factory mode.
		static bool IsFactoryMode();

		// fpequal:  test for floating point equality.
		// Determine if a == b within a certain tolerance.  Used to test for equality
		// when rounding error may be an issue.  The precision is an absolute number,
		// not relative to a or b.
		// Args
		//   a, b      - two floating point numbers to test for equality
		//   precision - how close a and b must be in order to be considered equal.
		// Return
		//   true means equal, false means not equal
		static bool fpequal(double a, double b, double precision);

		// Return a PinM object referring to the system DMM (independent of meter
		// model).
		static UTL::PinM getDmmPin();

		// Given a PADPS1 pin, this computes the slot-relative channel number, and
		// then computes the address of the register for the desired channel.  For
		// example, given a PinM for channel 3, and CH1_COMP as the base address,
		// this function will return the address of CH3_COMP.  Currently, the addr
		// offset is one (1) for all PADPS1 channel registers.  This function is
		// intended to protect the diag code from future changes to the bit
		// charts.
		// Args
		//   dpsPin   - identifies the slot-relative channel to be programmed.
		//   baseAddr - Address of the first channel register (e.g. CH1_COMP)
		// Return
		//   Register Address for the desired channel.
		static unsigned getChannelRegAddr(UTL::PinM dpsPin, unsigned baseAddr);

		// Given a PADPS1 pin, return a PinM object referring to the proper OVI
		// (CPMU) pin in the same crate that can make a measurement of the PADPS1
		// pin.
		// Args
		//   dpsPin    - PADPS1 pin to be measured.
		//   chanNum   - which OVI channel to use.
		static UTL::PinM getOviPin(UTL::PinM dpsPin, int chanNum = 1);

		// Given a PADPS1 pin, return an integer slot num referring to the proper
		// OVI (CPMU) in the same crate that can make a measurement of the PADPS1
		// pin.  Since the crate can change depending on dpsPin, do not cache:
		// look up the OVI pin every time.
		// TODO:  it could be cached per crate.
		// Args
		//   dpsPin    - PADPS1 pin to be measured.
		static int getOviSlot(UTL::PinM dpsPin);

		// Compose a limit name string for retrieval from the XML file, based on the
		// current range.  Example:  "IforceVrfPctOfValue" + iRange==5 returns
		// "IforceVrfPctOfValue_5uA".
		// Args
		//   baseName - Limit name prefix
		//   iRange   - current range index (see also iRangeNames[]).
		// Warning:  not thread-safe.
		static const char *getLimitName(const char *baseName, unsigned iRange);

		// Find and and a slave channel PinM for a given master slot and channel number.
		// The caller must check if the slave channel PinM is not UTL_VOID before using it.
		// Args
		//   iPins      - all pins
		//   masterSlot - master slot number
		//   masterChan - master channel number
		// Warning:  not thread-safe.
		static UTL::PinM getSlavePin(utl_IPinML iPins, int masterSlot, int masterChan);

		// This function builds a std::map listing
		// the number of user selected pins per PADPS1 slot.  It is used primarily
		// by checkMinPins and other utility functions.
		// Args
		//   allPins - the full user-selected pin list
		// Return - true = OK, false = not enough pins selected.
		typedef std::map<int, int> mapIntInt;
		static mapIntInt countPinsPerSlot(const utl_IPinML& allPins);

		// Check to see if the user has selected the minimum required number of
		// pins.  Small Force Current and Small Measure Current tests require at
		// least 2 selected pins per PADPS1 slot (one force, one measure).
		// Args
		//   allPins     - the full user-selected pin list
		//   checkerMode - (check, cal, or verify)
		// Return - true = OK, false = not enough pins selected.
		static bool checkMinPins(const utl_IPinML& allPins, int checkerMode);

		typedef enum {
				PADPS1_COMP_GAIN1_X0    = ((0 << LTXC::XSeries_PADPS1::BIG::PADPS1::CH1_COMP_COMP_GAIN_OFFSET)
						& LTXC::XSeries_PADPS1::BIG::PADPS1::CH1_COMP_COMP_GAIN),
				// X1_16 means gain = 1/16 = 0.0625
				PADPS1_COMP_GAIN1_X1_16 = ((1 << LTXC::XSeries_PADPS1::BIG::PADPS1::CH1_COMP_COMP_GAIN_OFFSET)
						& LTXC::XSeries_PADPS1::BIG::PADPS1::CH1_COMP_COMP_GAIN),
				// X1_4 means gain = 1/4 = 0.25
				PADPS1_COMP_GAIN1_X1_4  = ((2 << LTXC::XSeries_PADPS1::BIG::PADPS1::CH1_COMP_COMP_GAIN_OFFSET)
						& LTXC::XSeries_PADPS1::BIG::PADPS1::CH1_COMP_COMP_GAIN),
				PADPS1_COMP_GAIN1_X1    = ((4 << LTXC::XSeries_PADPS1::BIG::PADPS1::CH1_COMP_COMP_GAIN_OFFSET)
						& LTXC::XSeries_PADPS1::BIG::PADPS1::CH1_COMP_COMP_GAIN),
				PADPS1_COMP_GAIN1_X4    = ((8 << LTXC::XSeries_PADPS1::BIG::PADPS1::CH1_COMP_COMP_GAIN_OFFSET)
						& LTXC::XSeries_PADPS1::BIG::PADPS1::CH1_COMP_COMP_GAIN),
		}   PADPS1_COMP_GAIN1;
		typedef enum {
				// gain = 1.5
				PADPS1_COMP_GAIN2_X1P5  = (0),
				PADPS1_COMP_GAIN2_X5    = (LTXC::XSeries_PADPS1::BIG::PADPS1::CH1_COMP_COMP9_),
		}   PADPS1_COMP_GAIN2;
		typedef enum {  // unused ?
			// These bit field values don't currently appear in the XDB bit charts.
				PADPS1_COMP_TIME_INFINITE  = ((0x0 & 0xF) << 0), 
				PADPS1_COMP_TIME_4500US    = ((0x1 & 0xF) << 0), 
				PADPS1_COMP_TIME_450US     = ((0x2 & 0xF) << 0), 
				PADPS1_COMP_TIME_50US      = ((0x4 & 0xF) << 0), 
				PADPS1_COMP_TIME_9US       = ((0x8 & 0xF) << 0), 
		}   PADPS1_COMP_TIME;

		static void setCompensation(UTL::PinM dpsPin, PADPS1_COMP_GAIN1 gain1,
				PADPS1_COMP_GAIN2 gain2,
				PADPS1_COMP_TIME timeConstant /*unused?*/, bool dcTest);

		// The gain calculation was copied from HCOVI calibration.  However, HCOVI
		// returned a gain of 1.0 if the denominator was zero; here we return gain =
		// 0.0 to force a dlog failure.  Note that forcing functions usually need to
		// invert the measured gain to obtain a cal value.
		// Imagine the algebraic equation m = (y2 - y1) / (x2 - x1)
		// when examining the arguments below.
		// Args:
		//   measuredMax, measuredMin:  the numerator (y2 and y1)
		//   rangemax, rangemin:  the denominator (x2 and x1)
		// Returns:
		//   the gain value (m in above equation)
		static double CalculateGain( double rangeMax, double rangeMin,
			double measuredMax, double measuredMin);

		// Open or close the PADPS1 cal bus relay only.  Do not connect to any
		// other instrument.
		// Args
		//   pin         - a single PADPS1 pin to be connected to the calbus.
		//   state       - true = close relay, false = open relay
		static void CalbusRelayCtrl(UTL::PinM pin, bool state);

		// Open or close the K7 Guard to ground relay on the SSBA (used to guard
		// the cal bus HF from noise during current measurements where the
		// voltage is near zero).
		// Args
		//   pin         - a single PADPS1 pin to be connected -- Connect will
		//                 find the appropriate DMM or CPMU pin.
		//   state       - true = close relay, false = open relay
		static void GuardRelayCtrl(UTL::PinM pin, bool state);

		/*
		 * Measurement abstraction functions
		 */
		// These are measurement abstraction functions.  They will make
		// measurements with the DMM or the CPMU (OVI), depending on 'checkerMode.'

		// Initialize DMM / CPMU.
		// Args
		//   pin        - PADPS1 to be measured -- Initialize will find the
		//                appropriate DMM or CPMU pin.
		//   mode       - checker, cal or verify (selects DMM or CPMU usage)
		static void InitializeMeasure(UTL::PinM pin, int mode);

		// Connect or Disconnect the PADPS1 pin to DMM or CPMU (OVI)
		// Args
		//   pin         - a single PADPS1 pin to be connected -- Connect will
		//                 find the appropriate DMM or CPMU pin.
		//   checkerMode - checker, cal or verify (1,2,3, selects DMM or CPMU usage)
		//   voltageMode - true = Voltage Mode, false = current mode
		static void CalbusConnect(UTL::PinM pin, int checkerMode, bool voltageMode);
		static void CalbusDisconnect(UTL::PinM pin, int checkerMode, bool voltageMode);

		// Connect or Disconnect local Ground sense on PADPS1 (for all channels).
		// Args
		//   pin        - one PADPS1 pin selects the slot to be connected
		//   state      - true = open, false = closed
		static void GSConnect(UTL::PinM pin, bool state);

		// Set up DMM / CPMU for a voltage measurement.
		// Args
		//   pin        - PADPS1 to be measured -- SetVoltageConfig will find the
		//                appropriate DMM or CPMU pin.
		//   mode       - checker, cal or verify (selects DMM or CPMU usage)
		//   range      - voltage range or expected measurement value
		//   resolution - (applies to DMM only)
		// Negative values for range and res are "special" values.  See
		// explanation in /vobs/idrivers/dmm/diag/DMMDiag.h
		static void SetVoltageConfig(UTL::PinM pin, int mode, double rng, double resolution);

		// Set up DMM / CPMU for a current measurement.
		// Args
		//   pin        - PADPS1 to be measured -- SetCurrentConfig will find the
		//                appropriate DMM or CPMU pin.
		//   mode       - checker, cal or verify (selects DMM or CPMU usage)
		//   range      - current range or expected measurement value
		//   resolution - (applies to DMM only)
		// Negative values for range and res are "special" values.  See
		// explanation in /vobs/idrivers/dmm/diag/DMMDiag.h
		static void SetCurrentConfig(UTL::PinM pin, int mode, double rng, double resolution);

		// This function exists to make sure the OVI is disconnected properly at
		// the end of the test.  It's a no-op for the DMM.
		// TODO:  Does it make sense to incorporate this functionality into
		// CalbusDisconnect?
		// Args
		//   pin        - PADPS1 to be measured -- DisconnectMeasurement will find the
		//                appropriate DMM or CPMU pin.
		//   mode       - checker, cal or verify (selects DMM or CPMU usage)
		static void DisconnectMeasurement(UTL::PinM pin, int mode);

		// Return the current (active) voltage measurement range for the DMM or
		// CPMU, as cached in the Unison driver.
		// Args
		//   pin        - PADPS1 to be measured -- GetMeasureVRange will find the
		//                appropriate DMM or CPMU pin.
		//   mode       - checker, cal or verify (selects DMM or CPMU usage)
		//   range      - simValue - value to be returned in simulation.
		static double GetMeasureVRange(const UTL::PinM &Pin, int mode, double simValue = 0.0);

		// Return the current (active) measurement range for the DMM or CPMU, as
		// cached in the Unison driver.
		// Args
		//   pin        - PADPS1 to be measured -- GetMeasureIRange will find the
		//                appropriate DMM or CPMU pin.
		//   mode       - checker, cal or verify (selects DMM or CPMU usage)
		//   range      - simValue - value to be returned in simulation.
		static double GetMeasureIRange(const UTL::PinM &Pin, int mode, double simValue = 0.0);

		// Makes an "immediate" voltage measurement, using the previously
		// established measure modes, and returns the measured value.
		// Args
		//   pin        - PADPS1 pin to be measured -- SetVoltageConfig will find
		//                the appropriate DMM or CPMU pin.
		//   mode       - checker, cal or verify (selects DMM or CPMU usage)
		//   range      - simValue - value to be returned in simulation.
		static double MeasureVoltage(UTL::PinM pin, int mode, double simValue);

		// Makes an "immediate" current measurement, using the previously
		// established measure modes, and returns the measured value.
		// Args
		//   pin        - PADPS1 pin to be measured -- SetVoltageConfig will find
		//                the appropriate DMM or CPMU pin.
		//   mode       - checker, cal or verify (selects DMM or CPMU usage)
		//   range      - simValue - value to be returned in simulation.
		static double MeasureCurrent(UTL::PinM pin, int mode, double simValue);


		/*
		 * End of Measurement abstraction functions
		 */

		// StuffSlotVect : Build a vector containing slots worth of utl_IPinML
		// Args
		//   ipins       - all pins to be tested
		//   stuffVect   - vector to be stuffed
		static void StuffSlotVect(const utl_IPinML& ipins, std::vector<utl_IPinML>& stuffVect);


		// This DLog() method provides PinM support for PADPS1.
		// It is otherwise identical to GenericDlog::DLog()
		static bool DLog(
				int                   testINumber,
				const UTL::PinM       &pinm,
				double                value,
				double                expected,
				double                loLimit,
				double                hiLimit,
				DCV::DLOG_SCALE_ENUM  displayScaling,
				DCV::DLOG_UNIT_ENUM   baseUnit,
				const char*           comment,
				int                   numDigits = DCV::DlogDefaultPrecision,
				DCV::STDF_RATIO_ENUM  stdfRatio = DCV::STDF_RATIO_LINEAR
		);

};

