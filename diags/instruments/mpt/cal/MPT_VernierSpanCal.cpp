//////////////////////////////////////////////////////////////////////////////////////
//                                                                                  //
//    Confidential and Proprietary.                                                 //
//    Copyright 2014 by LTX-Credence, Milpitas, California.                         //
//                                                                                  //
//    Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                                                                                  //
//    LTX-Credence reserves all rights, title and interest with respect to copying, //
//    modification or the distribution of such software programs and associated     //
//    documentation.                                                                //
//                                                                                  //
//////////////////////////////////////////////////////////////////////////////////////
//
// Description:
//             Implementation of MPT vernier span calibration.
//
//////////////////////////////////////////////////////////////////////////////////////

#include <iostream>
#include <cmath>
#include "instruments/mpt/cal/MPT_VernierSpanCal.h"  //class definition.
#include "instruments/mpt/cal/MPT_CalSupport.h"

#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "testerbus/resource/SegmentRsrcIter.h"

#include "genericDlog.h"              // for GenericDlog::
#include "DcvDlogControl.h"  //
#include "instruments/mpt/cal/MPT_Cal_TestID_Registry.h"  // for MPT_cal_Registry

#include "instruments/mpt/common/MPT_CalfileTask.h"
#include "support_lib/mp_digital/diag/patternLoader/MP1DiagPatternLoader.h"
#include "support_lib/mp_digital/diag/patternLoader/MP1SetPeriod.h"
#include "support_lib/port_support/PortRsrcIter.h"

#undef EXTERN_FREQ_CTR
#if EXTERN_FREQ_CTR
#include "DcvFreqCntr.h"
#endif

#include "instruments/mpt/common/MPT_PinVernFuncs.h"

using namespace LTXC;
using namespace DCV;  //for DLOG

using namespace LTXC::PHX_MP1::SEG1::PAT;

namespace {
	int const testIdminDelay    =  100;
	int const testIdmaxDelay    =  200;
	int const testIdSpanData    =  300;
	int const testIdMinDelayDac =  500;
	int const testIdDacLsb      =  800;
	int const testIdminDelayMeter    =  1100;
	int const testIdmaxDelayMeter    =  1200;
	int const testIdSpanDataMeter    =  1300;

	bool useExternalMeter(false);    // use Agilent 53132A frequency counter?

	typedef struct {
		//unsigned int chan;
		//MPT_TCalBase::mptPinVerns vern;
		double span;
		//Core::Resource rsrc;
		//unsigned DACval;
	} spanStruct;

	const unsigned tMinDacVal  = 0x1F;
	unsigned DacBeginVal = 0x0A;
	// Note:  the hardware setting for T_MAX_DAC can range up to 31, but
	// experience to date suggests that we never need to go that high, so we
	// end the loop at 26 to reduce execution time.
	const unsigned DacEndVal   = 0x1A;

	// While we calibrate just one port at a time, it is simpler to size the
	// span data array for an entire board (84 chan), and use just a part of the
	// array on each call to calibratePort.
	unsigned const MAX_DAC_VALUES((DacEndVal-0)+1);
	// TODO:  this is a rather large array.  Optimize.
	spanStruct spanData[MAX_DAC_VALUES][MAX_CHANNELS_PER_BOARD_MP1][MPT_TCalBase::NUM_MPT_PIN_VERNS];

	const int engageFEA = 0;

};

// ================================================================

// ================================================================
MPT_VernierSpanCal::MPT_VernierSpanCal()
{
};



// T_MAX_DAC loop.
// During the first phase, we identified the DAC value that results in a
// span of >= 1.0 nsec for each channel & vernier.  Now, find the one
// vernier per port that has the shortest span; i.e. the numerically lowest
// DAC value.  This can be found be examining the data collected in phase 1;
// no additional measurements are required.  A RsrcItemIter is used, because
// it's the simplest way to iterate through the data.
void MPT_VernierSpanCal::findShortestSpan(Core::Resource rsrc,
	double & minSpan,
	unsigned & minDacVal)
{
	int slot(-1), firstChan(-1);
	int foundAtChan(-1);
	bool done(false);
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register &reg(hwc.getRegister());

	for (unsigned DacVal=DacBeginVal; (DacVal<=DacEndVal) && (!done); ++DacVal) {
		Core::RsrcItemIter rsrcItr(rsrc);
		for (; (!rsrcItr.atEnd()) && (!done); ++rsrcItr) {
			Core::HWContext::ResourcePusher pushit(hwc, *rsrcItr);
			reg.setResource(*rsrcItr);
			slot = ((*rsrcItr).getSlotId());
			int chan = ((*rsrcItr).getInstrRelativeId());
			if (firstChan == -1)
			    firstChan = chan;

			// For each FD vernier
			for (mptPinVerns vern = mptVernDriveFD; (vern < NUM_MPT_PIN_VERNS) && (!done);
				vern = static_cast<mptPinVerns>(vern+1)) {
				// Calibrate FD verniers only, skip FEA
				if ((vern != mptVernDriveFD) && (vern != mptVernEnableFD) && (vern != mptVernCompA_FD)) {
					continue;
				}
				if (useExternalMeter && (vern != mptVernDriveFD) ) {
					// Another technique to reduce execution time when using the external
					// freq meter:  measure drive verniers only.
					continue;
				}

				double spn = spanData[DacVal][chan][vern].span;
				if (debugPrint()) {
					cout << "Checking span for DacVal " << DacVal 
							 << " chan " << chan << " vern " << vern
							 << " = " << spn << endl;
				}
				if (spn < 1.0e-9) {
					// If span is less than 1 nano second, the current DAC value is not
					// suitable.  Force break out of all the for loops.  If we have
					// already set minDacVal to the current DAC value (while examining
					// an earlier pin), we must back off to the previous DAC value.
					done = true;
					if (minDacVal == DacVal) {
						--minDacVal;
					}
					break;
				}
				if ((spn < minSpan)) {
					minSpan = spn;
					minDacVal = DacVal;
					foundAtChan = chan;
					if (debugPrint()) {
						cout << "Setting minDacVal to " << minDacVal << " for channel "
							<< chan << " and vern " << pvernRegs[vern].vernName 
							<< " and span " << minSpan << endl;
					}
				}
			}   // for vern
		}   // for rsrcItr
	}   // for DacVal

	ostringstream buff;
	buff << "calibrated T_MAX_DAC value for current port" ;
	// Convert to first channel of port for datalog purposes.  The datalogged
	// channel must be consistent, regardless of the channel where the min DAC
	// value was found.
	// Datalog DAC value as int. Cpk will not be an issue.
	int portNum = (firstChan / MAX_CHANNELS_PER_PORT_MP1);

	DCV::GenericDlog::DLog(testIdMinDelayDac,
				slot, portNum * MAX_CHANNELS_PER_PORT_MP1,
				minDacVal,
				21,
				DacBeginVal,
				DacEndVal,
				DCV::DLOG_SCALE_NONE,   // const DCV::DLOG_SCALE_ENUM  displayScaling
				DCV::DLOG_UNIT_HEX16,   // const DCV::DLOG_UNIT_ENUM   baseUnit
				buff.str().c_str());

	MP1::MP1BoardCalData &calData(MP1::MP1BoardCalData::reference(*(rsrc.currInstrInfo())));

	if (foundAtChan != -1)
	{
	    // Save DAC value to cal data object.  One DAC val per PE.
	    Core::CalData::Element *wrCalAccess;
	    wrCalAccess = &calData.timing.vernierSpanDac.tMaxDac.accessElement()[portNum];
	    wrCalAccess->setI(minDacVal, Core::InstrCal::COEFF_C0);
	}
	else
	{
	    if (debugPrint())
		std::cout << "foundAtChan = " << foundAtChan << std::endl;
	}
}  // MPT_VernierSpanCal::findShortestSpan


// Revisit each vernier, and determine the span at the new DAC
// value (span has already been measured at all DAC settings).
// Save this in the cal file as the per-verinier span value.
void MPT_VernierSpanCal::computeVernierLSB(Core::Resource rsrc,
	unsigned const minDacVal)
{
	Cosmos::ArrayOfDouble driveCoeffs(MAX_CHANNELS_PER_BOARD_MP1 /*size*/);
	Cosmos::ArrayOfDouble enableCoeffs(MAX_CHANNELS_PER_BOARD_MP1);
	Cosmos::ArrayOfDouble compareCoeffs(MAX_CHANNELS_PER_BOARD_MP1);
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register &reg(hwc.getRegister());
	// Set up pointers to cal data object
	MP1::MP1BoardCalData &calData(MP1::MP1BoardCalData::reference(*(rsrc.currInstrInfo())));
	//const Core::CalData::Element *rdCalAccess;
	Core::CalData::Element *wrCalAccess;


	Core::RsrcItemIter rsrcItr(rsrc);
	for (; !rsrcItr.atEnd(); ++rsrcItr) {
		Core::HWContext::ResourcePusher pushit(hwc, *rsrcItr);
		reg.setResource(*rsrcItr);
		int slot = ((*rsrcItr).getSlotId());
		int chan = ((*rsrcItr).getInstrRelativeId());

		// For each FD vernier
		for (mptPinVerns vern = mptVernDriveFD; vern < NUM_MPT_PIN_VERNS;
			vern = static_cast<mptPinVerns>(vern+1)) {
			// Calibrate FD verniers only, skip FEA
			if ((vern != mptVernDriveFD) && (vern != mptVernEnableFD) && (vern != mptVernCompA_FD)) {
				continue;
			}

			double span = spanData[minDacVal][chan][vern].span;
			// LSB weight = span divided by max vernier value.  Using the EN_DLY
			// vernier as the const here; DA_DLY and CMP_DLY are the same.
			double vernLSB = span / PE_CH_EN_DLY_EN_FD;

			if ((vernLSB > 5e-12) || (vernLSB < 0))
			    vernLSB = 0;

			switch (vern) {
			case mptVernDriveFD:
				driveCoeffs[chan] = vernLSB;
				break;
			case mptVernEnableFD:
				enableCoeffs[chan] = vernLSB;
				break;
			case mptVernCompA_FD:
				compareCoeffs[chan] = vernLSB;
				break;
#if defined(DEBUG)
			default:
				cout << "Unexpected vernier num " << vern << " in " << __FILE__
					<< " line " << __LINE__ << endl;
					break;
#endif
			}

			ostringstream buff;
			buff << "span for " << pvernRegs[vern].vernName
						<< " in DAC LSB fsec" ;
			DCV::GenericDlog::DLog(testIdDacLsb,
						slot, chan,
						rint(vernLSB * 1.0e+15),
						2500,       // typical (per func spec)
						1956,       // lower limit, femto-seconds
						20000,      // upper limit
						DCV::DLOG_SCALE_NONE,
						DCV::DLOG_UNIT_INT,
						buff.str().c_str());

			if (vernLSB != 0) {
				switch (vern) {
				case mptVernDriveFD:
					if (debugPrint()) {
						cout << "driveCoeffs[" << chan << "] = " ;
						cout << driveCoeffs[chan] << "  " << endl;
					}
					//rdCalAccess = &calData.timing.vernierSpan.drive.getElement()[chan];
					wrCalAccess = &calData.timing.vernierSpan.drive.accessElement()[chan];
					wrCalAccess->setD(driveCoeffs[chan]);
					break;
				case mptVernEnableFD:
					//rdCalAccess = &calData.timing.vernierSpan.enable.getElement()[chan];
					wrCalAccess = &calData.timing.vernierSpan.enable.accessElement()[chan];
					wrCalAccess->setD(enableCoeffs[chan]);
					break;
				case mptVernCompA_FD:
					//rdCalAccess = &calData.timing.vernierSpan.compare.getElement()[chan];
					wrCalAccess = &calData.timing.vernierSpan.compare.accessElement()[chan];
					wrCalAccess->setD(compareCoeffs[chan]);
					break;
#if defined(DEBUG)
				default:
					cout << "Unexpected vernier num " << vern << " in " << __FILE__
					     << " line " << __LINE__ << endl;
					break;
#endif
				}  // switch
			}
		}   // for vern
	}   // for rsrcItr
}


// Span cal for a single PE (port).
// Args:
//   rsrc - must represent a single port (12 MP1 pins).
LTXC::DCVAPI::DiagStatus MPT_VernierSpanCal::calibratePort(Core::Resource rsrc)
{
	if (debugPrint()) {
		cout << "calibratePort  " << rsrc << endl;
	}
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::HWContext::ResourcePusher pushit(hwc, rsrc);
	Core::Register &reg(hwc.getRegister());
	Core::Resource prevResource("nullResourceItem");
	Core::ResourceManager& RM(Core::ResourceManager::Reference());
	Core::Resource evenPin(RM.getNullResource());
	Core::Resource const diffNegRsrcs("MP1_IODIFF_NEG"); // pins 9,11,21,23,33,35,45,47,57,59,71,83
#if EXTERN_FREQ_CTR
	DcvFreqCntr freqCounter;  // Agilent 53132A driver
#endif

	// Program SEL_T_MIN and SEL_T_MAX in register PE_CEN_FN_DLY_DAC_CTL to the
	// value 1.  This tells the PE chip that the DAC controls the vernier span.
	// T_MIN_DAC (one of two DAC reference voltages) will be held constant, and
	// T_MAX_DAC will be varied by the cal algorithm.
	unsigned int data = 
		PE_CEN_FN_DLY_DAC_CTL_SEL_T_MIN_WE | (1 << PE_CEN_FN_DLY_DAC_CTL_SEL_T_MIN_WE_OFFSET) |
		PE_CEN_FN_DLY_DAC_CTL_SEL_T_MAX_WE | (1 << PE_CEN_FN_DLY_DAC_CTL_SEL_T_MAX_WE_OFFSET) ;

	reg.write(PE_CEN_FN_DLY_DAC_CTL, data);

	// Program register PE_CH_RNG_OSC.RO_DLY to 10 (binary) for a 20 nsec loop
	// delay, and RO_WD to 00 (binary) for 5 nsec pulse width.  These are
	// approximate values.  Program RO_PL to 0 for rising edge trigger.  Enable,
	// then start the ring oscillator on one channel at a time (the channel
	// being measured).  Disable it before moving to the next channel.
	// 2014-03-25:  5 nsec pulse width is too narrow for the differential
	// channel configuration.  The DLY_CNT_CSR cannot measure it correctly.
	// 2014/05/23:  Several ports have issues with the current 24/10 RO settingg
	// so bumping it up to 36nS delay, 20nS PW
	MPT_PinVernFuncs::setupRingOsc(hwc, RingOsc::RO_DELAY_36NS, RingOsc::RO_PW_10NS, RingOsc::RO_POLARITY_RISING);

 	 //set resource after setupRingOsc
	 reg.setResource(rsrc);

	// Program sample interval in DLY_CNT_CTL.WINDOW for an approx window
	// of 5.242 msec.  If the oscillator period is 24 nsec, this will allow
	// sampling of 218,417 periods.
	 reg.write(DLY_CNT_CTL, DLY_CNT_CTL_WINDOW & (static_cast<unsigned int>(static_cast<int>(MPT_PinVernFuncs::getSampleRate() * MPT_PinVernFuncs::getSampleInterval()) << DLY_CNT_CTL_WINDOW_OFFSET)));

#if EXTERN_FREQ_CTR
	if (useExternalMeter) {
		freqCounter.Init();
	}
#endif


	// Initialize the span DAC reference voltages for this port / PE.  The T-Min
	// DAC is const for entire cal execution; the T-Max DAC will be adjusted in
	// the second phase of the cal.
	reg.setResource(rsrc);
	reg.write(PE_CEN_FN_DLY_DAC_CTL, 
			PE_CEN_FN_DLY_DAC_CTL_T_MIN_DAC_WE | (PE_CEN_FN_DLY_DAC_CTL_T_MIN_DAC &
			(tMinDacVal << PE_CEN_FN_DLY_DAC_CTL_T_MIN_DAC_OFFSET)));
	reg.write(PE_CEN_FN_DLY_DAC_CTL, 
			PE_CEN_FN_DLY_DAC_CTL_T_MAX_DAC_WE | (PE_CEN_FN_DLY_DAC_CTL_T_MAX_DAC &
			(DacBeginVal << PE_CEN_FN_DLY_DAC_CTL_T_MAX_DAC_OFFSET)));

	// For each channel
	Core::RsrcItemIter rsrcItr(rsrc);
	for (; !rsrcItr.atEnd(); ++rsrcItr) {
		Core::HWContext::ResourcePusher pushit(hwc, *rsrcItr);
		reg.setResource(*rsrcItr);
		MPT_PinVernFuncs::setLevels(*rsrcItr);

		if (useExternalMeter) {
			int chan = ((*rsrcItr).getInstrRelativeId()) % 12;
			cout << "\n10 second pause -- move probe to pin " << chan
				<< endl;
			Cosmos::MicroSecDelay::wait(10*1000000);  // convert to usec
		}

		// For each FD vernier
		for (mptPinVerns vern = mptVernDriveFD; vern < NUM_MPT_PIN_VERNS;
			vern = static_cast<mptPinVerns>(vern+1)) {
			// Calibrate FD verniers only, skip FEA
			if ((vern != mptVernDriveFD) && (vern != mptVernEnableFD) && (vern != mptVernCompA_FD)) {
				continue;
			}
			if (useExternalMeter && (vern != mptVernDriveFD) ) {
				// Another technique to reduce execution time when using the external
				// freq meter:  measure drive verniers only.
				continue;
			}
			if (vern != mptVernEnableFD) {
				// Don't enable driver when calibrating the enable vernier path.  It
				// will be enabled dynamically.
				MPT_PinVernFuncs::enableDriver(reg);
			}

			for (unsigned tMaxDacVal=DacBeginVal; tMaxDacVal<=DacEndVal; ++tMaxDacVal) {
				reg.write(PE_CEN_FN_DLY_DAC_CTL, 
						PE_CEN_FN_DLY_DAC_CTL_T_MAX_DAC_WE | (PE_CEN_FN_DLY_DAC_CTL_T_MAX_DAC &
						(tMaxDacVal << PE_CEN_FN_DLY_DAC_CTL_T_MAX_DAC_OFFSET)));

				// Channels 9 & 11 of ports 0 - 4, as well as channel 11 of ports 5 - 6,
				// don't have connections between data IN and the MPAT.  Must handle them
				// specially.
				// Find the Resource for special pins that do not have comparator
				// connections to the FPGA.  This will be used in function calls to
				// connect and disconnect the "auxilliary" signal path (through pin N-1)
				// for these pins.
				Core::ResourceManager& RM(Core::ResourceManager::Reference());
				Core::Resource evenPin(RM.getNullResource());
				Core::Resource rsrcs;
				// That's weird:  operator &= is defined for Resource, but operator &
				// is not.
				rsrcs = diffNegRsrcs;
				rsrcs &= (*rsrcItr);
				if (rsrcs.any()) {
					// Note on getRsrcNum():  while TesterBus resource numbers are
					// assigned arbitrarily, adjacent instrument pins are always assigned
					// adjacent resource numbers.
					int rsrcNum = (*rsrcItr).getFirstResourceItem().getRsrcNum()-1;
					Core::ResourceManager& RM(Core::ResourceManager::Reference());
					Core::Resource tmpRsrc(RM.getResourceItem(rsrcNum));
					evenPin = tmpRsrc;
					// reg.setResource(RM.getResourceItem(rsrcNum));
					MPT_PinVernFuncs::connectPinPair(vern, evenPin, *rsrcItr);
					reg.setResource(*rsrcItr);
				}

				// Program vernier to minimum delay (e.g. value 0 in PE_CH_EN_DLY.EN_FD)
				reg.write(pvernRegs[vern].vernReg, 
					(pvernRegs[vern].vernWE | ((pvernRegs[vern].vernMask & 0) << pvernRegs[vern].vernShft)));
				// Enable the vernier (e.g. PE_CH_EN_PATH_CTL bitfield SEL_FD_EN)
				switch (vern) {
				case mptVernDriveFD:
					reg.write(PE_CH_DA_PATH_CTL,
						(PE_CH_DA_PATH_CTL_SEL_FD_DA_WE | (1 << PE_CH_DA_PATH_CTL_SEL_FD_DA_OFFSET)));
					break;
				case mptVernEnableFD:
					reg.write(PE_CH_EN_PATH_CTL,
						(PE_CH_EN_PATH_CTL_SEL_FD_EN_WE | (1 << PE_CH_EN_PATH_CTL_SEL_FD_EN_OFFSET)));
					break;
				case mptVernCompA_FD:
					reg.write(PE_CH_CMP_PATH_CTL,
						(PE_CH_CMP_PATH_CTL_SEL_CA_WE | (1 << PE_CH_CMP_PATH_CTL_SEL_CA_OFFSET)));
					break;
				}

				// Set RO (ring oscillator) to positive edge trigger mode.  (Done
				// once, by the caller).

				// Set up MUXs for the given vernier to use the ring oscillator.  Then,
				// start the oscillator.
				MPT_PinVernFuncs::setupRingOscPath(hwc, vern);
				MPT_PinVernFuncs::startRingOsc(hwc);

				reg.setResource(*rsrcItr);

				// If calibrating pin 9,11, etc., count the edges coming out of pin 8,
				// 10, etc.
				double minPeriod = 0.0;
				if (rsrcs.any()) {
					minPeriod = MPT_PinVernFuncs::measureROperiod(evenPin, 1.0e-9, debugPrint());
					reg.setResource(*rsrcItr);
				}
				else {
					minPeriod = MPT_PinVernFuncs::measureROperiod(*rsrcItr, 1.0e-9, debugPrint());
				}
				int slot = ((*rsrcItr).getSlotId());
				int chan = ((*rsrcItr).getInstrRelativeId()); // chan modulo 12

				DcvDlogControl::SetStdfEnable(false);

				DCV::GenericDlog::DLog(testIdminDelay,
							slot, chan,
							minPeriod,
							40.0e-9,
							0.0e-9,    // use loose limits for diag bringup
							70.0e-9,
							DCV::DLOG_SCALE_AUTO,   // const DCV::DLOG_SCALE_ENUM  displayScaling
							DCV::DLOG_UNIT_SEC,     // const DCV::DLOG_UNIT_ENUM   baseUnit
							"min RO period");

				DcvDlogControl::SetStdfEnable(true);

				double minPeriodMeter(0.0);
#if EXTERN_FREQ_CTR
				if (useExternalMeter) {
					minPeriodMeter = 1.0/(freqCounter.Freq_Meas());
					DCV::GenericDlog::DLog(testIdminDelayMeter,
								slot, chan,
								minPeriodMeter,
								31.0e-9,
								0.0e-9,
								50.0e-9,
								DCV::DLOG_SCALE_AUTO,
								DCV::DLOG_UNIT_SEC,
								"min RO period with meter");
				}
#endif

				// Program vernier to max delay (e.g. value 0x1FF in PE_CH_EN_DLY.EN_FD)
				reg.write(pvernRegs[vern].vernReg, 
					(pvernRegs[vern].vernWE | ((pvernRegs[vern].vernMask & 0x1FF) << pvernRegs[vern].vernShft)));
				// Sample again, and expect fewer edges, because OSC period is longer.
				// If calibrating pin 9,11, etc., count the edges coming out of pin 8,
				// 10, etc.
				double maxPeriod = 0.0;
				if (rsrcs.any()) {
					maxPeriod = MPT_PinVernFuncs::measureROperiod(evenPin, 1.0e-9, debugPrint());
					reg.setResource(*rsrcItr);
				}
				else {
					maxPeriod = MPT_PinVernFuncs::measureROperiod(*rsrcItr, 1.0e-9, debugPrint());
				}
				DcvDlogControl::SetStdfEnable(false);
				DCV::GenericDlog::DLog(testIdmaxDelay,
							slot, chan,
							maxPeriod,
							40.0e-9,
							0.0e-9,    // use loose limits for diag bringup
							70.0e-9,
							DCV::DLOG_SCALE_AUTO,   // const DCV::DLOG_SCALE_ENUM  displayScaling
							DCV::DLOG_UNIT_SEC,     // const DCV::DLOG_UNIT_ENUM   baseUnit
							"max RO period");
				DcvDlogControl::SetStdfEnable(true);

				double maxPeriodMeter(0.0);
#if EXTERN_FREQ_CTR
				if (useExternalMeter) {
					maxPeriodMeter = 1.0/(freqCounter.Freq_Meas());
					DCV::GenericDlog::DLog(testIdmaxDelayMeter,
								slot, chan,
								maxPeriodMeter,
								31.0e-9,
								0.0e-9,
								50.0e-9,
								DCV::DLOG_SCALE_AUTO,
								DCV::DLOG_UNIT_SEC,
								"max RO period with meter");
				}
#endif

				// The span data array is sized per port, not per board.
				spanData[tMaxDacVal][chan][vern].span = maxPeriod - minPeriod;
				ostringstream buff;
				buff << "span for vernier " << pvernRegs[vern].vernName
					<< " and tMaxDac=" << tMaxDacVal ;
   
				DCV::GenericDlog::DLog(testIdSpanData,
							slot, chan,
							spanData[tMaxDacVal][chan][vern].span,
							1.0e-9,
							TR_NO_FLOAT,  //Create one-sided limits for diag bringup
							10.0e-9,
							DCV::DLOG_SCALE_AUTO,   // const DCV::DLOG_SCALE_ENUM  displayScaling
							DCV::DLOG_UNIT_SEC,     // const DCV::DLOG_UNIT_ENUM   baseUnit
							buff.str().c_str());    // comment

				double meterSpan(0.0);
				if (useExternalMeter) {
					// compute span, in seconds.
					meterSpan = (((maxPeriodMeter)) - ((minPeriodMeter)));
					buff << " with meter" ;
					DCV::GenericDlog::DLog(testIdSpanDataMeter,
								slot, chan,
								meterSpan,
								1.0e-9,
								TR_NO_FLOAT,  //Create one-sided limits for diag bringup
								10.0e-9,
								DCV::DLOG_SCALE_AUTO,
								DCV::DLOG_UNIT_SEC,
								buff.str().c_str());    // comment
					spanData[tMaxDacVal][chan][vern].span = meterSpan;
				}

				MPT_PinVernFuncs::stopRingOsc(hwc);
				// Undo the setup created by connectPinPair().
				if (rsrcs.any()) {
					MPT_PinVernFuncs::disconnectPinPair(evenPin, *rsrcItr);
					reg.setResource(*rsrcItr);
				}
				if (useExternalMeter && (meterSpan < 1.0e-9)) {
					// If span is less than 1 nsec, we need not search further.  End the
					// loop early to reduce measurement time.
					break;
				}
			}  // for DACval
			if (vern != mptVernEnableFD) {
				MPT_PinVernFuncs::disableDriver(reg);
			}
		}   // for vern

		prevResource = *rsrcItr;
	}   // for rsrcItr


	unsigned minDacVal(DacEndVal+1);
	double minSpan(999.9);
	findShortestSpan(rsrc, minSpan, minDacVal);

	computeVernierLSB(rsrc, minDacVal);

	return DCVAPI::DIAGSTATUS_FAIL;
}

LTXC::DCVAPI::DiagStatus MPT_VernierSpanCal::Execute(const utl_IPinML& iPins)
{
	 using namespace UTL;

	 GenericDlog::useRegistry(MPT_cal_Registry);
	 GenericDlog::DLogTestTitle("Vernier Span Cal");

	 bool n;
	 if (DiagSupportLib::GetCharParameter("PinVernCalDebug", n ))
			debugEnable = (n == true);
	 else
			debugEnable = false;

	 unsigned int debugBits;
	 if (DiagSupportLib::GetCharParameter("CalDebugBits", debugBits))
			DEBUG_BITS = debugBits;
	 else
			DEBUG_BITS = 0;

	 DiagSupportLib::GetCharParameter("UseExternalFreqMeter", useExternalMeter);

	 if (debugPrint())
			std::cout << "MPT_VernierSpanCal::Execute()" << std::endl;

	 //Populate groupRsrc from iPins
	 const Core::Resource groupRsrc(iPins.GetFilteredTesterBusResource());
	 Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	 Core::HWContext::ResourcePusher pushit(hwc, groupRsrc);
	 Core::Register &reg(hwc.getRegister());
	 reg.setResource(groupRsrc);

	 //We need to set the rate clock to max frequency to ensure the maximum
	 //sampling rate of the ring oscillator output.
	 // This has a secondary effect on measurement accuracy.  Sampling is done
	 // at 100 MHz, regardless of DDS freq, and the ring osc is likewise
	 // independent of DDS.  However, data transport between PE and FPGA is
	 // affected by the DDS freq.
	 //
	 // call the MP1DiagPatternLoader::setPeriod() instead of UTL DIGITAL_DIAG
	 // to avoid utl_IPinML->PinML->utl_IPinML->Resource conversion.
	 // OK to use MP1DiagPatternLoader since this code is for MP1 only.
	 // MP1DiagPatternLoader::setPeriod() handles all the digital events registration.
	 MP1SetPeriod::instance()->setCalibrationProgram(true);
	 MP1DiagPatternLoader::instance()->setPeriod(hwc, 0.937500000e-9);  //Set rate clock to 1066MHz
	 MP1SetPeriod::instance()->setCalibrationProgram(false);

	 MptInitCalfactors(iPins, MPT_VernierSpan_Cal);

	 Core::Resource tmpRsrc(groupRsrc);

	 if (debugPrint())
	 {
	     for (Core::RsrcItemIter rsrcItr(tmpRsrc); !rsrcItr.atEnd(); ++rsrcItr)
	     {
		 int tmpSlot = (*rsrcItr).getSlotId();
		 int tmpChan = (*rsrcItr).getInstrRelativeId();
		 printf("Found slot %d, channel %d in hwc\n", tmpSlot, tmpChan);
	     }
	 }

	 int tmpPgid = iPins.GetPgid();
	 UTL::PinML const & allPinML = UTL_GetPinMLFromPgid(tmpPgid);

	 DIGITAL.SetDriveMode(allPinML, DIGITAL_DRV_MODE_PATTERN);
	 DIGITAL.SetDriveState(allPinML, DIGITAL_DRV_STATE_HIGH);
	 DIGITAL.Connect(allPinML, DIGITAL_DCL_TO_DUT);

 	 //set resource after setPeriod
	 reg.setResource(groupRsrc);

	// Because  there is a de facto reference vernier per PE (the vernier with
	// the 1.0 nsec span, as described below), this calibration must be
	// performed in its entirety on one PE chip (one port), before moving on to
	// the next.
	PortRsrcIter portItr(groupRsrc);
	Core::HWContext::ResourcePusher portPush(hwc, *portItr);
	reg.setResource(*portItr);
	int dieRev = (reg.read(PE_CEN_CHIP_ID) & PE_CEN_CHIP_ID_DIE_REV) >> PE_CEN_CHIP_ID_DIE_REV_OFFSET;
	DacBeginVal = (dieRev > 5) ? 5 : 10;

	for (; !portItr.atEnd(); ++portItr) {
		calibratePort(*portItr);
	}

  // The real determination of status is done in class DCVBase.  The value
  // returned here can be either pass or fail (but, not abort or incomplete).
  return (DCVAPI::DIAGSTATUS_PASS);

}  //MPT_VernierSpanCal::Execute


void MPT_VernierSpanCal::TaskCleanup(const utl_IPinML& iPins)
{
	if (debugPrint())
	    printf("executing MPT_VernierSpanCal::TaskCleanup\n");
	//Populate groupRsrc from iPins
	const Core::Resource groupRsrc(iPins.GetFilteredTesterBusResource());
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register &reg(hwc.getRegister());

	// Restore PE_CH_DA_PATH_CTL to "normal" settings
	// Restore PE_CH_EN_PATH_CTL to "normal" settings
	// Restore PE_CH_CMP_PATH_CTL to "normal" settings
	for (Core::SlotRsrcIter slotItr(iPins.GetFilteredTesterBusResource()); !slotItr.atEnd(); ++slotItr )
	{
	    Core::HWContext::ResourcePusher pushit(hwc, *slotItr);
	    reg.setResource(*slotItr);

	    // Disable Ring Osc
	    MPT_PinVernFuncs::stopRingOsc(hwc);

	    unsigned data(0);

	    // Return driver to normal state (hold data and enable)
	    data  = PE_CH_DA_PATH_CTL_HOLD_DATA_WE | (0 << PE_CH_DA_PATH_CTL_HOLD_DATA_OFFSET );
	    data |= PE_CH_DA_PATH_CTL_HOLD_EN_WE   | (0 << PE_CH_DA_PATH_CTL_HOLD_EN_OFFSET );
	    data |= PE_CH_DA_PATH_CTL_HIZ_MD_WE    | (0 << PE_CH_DA_PATH_CTL_HIZ_MD_OFFSET  );
	    data |= PE_CH_DA_PATH_CTL_SEL_FEA_DA_WE    | PE_CH_DA_PATH_CTL_SEL_FEA_DA;
	    data |= PE_CH_DA_PATH_CTL_SEL_FD_DA_WE     | PE_CH_DA_PATH_CTL_SEL_FD_DA;
	    data |= PE_CH_DA_PATH_CTL_SEL_DIAG_D_WE;
	    reg.write(PE_CH_DA_PATH_CTL, data);

	    // Turn off diag-mode driver enable.
	    data  = PE_CH_EN_PATH_CTL_SP_EN_WE        | (0 << PE_CH_EN_PATH_CTL_SP_EN_OFFSET );
	    data |= PE_CH_EN_PATH_CTL_SEL_FD_EN_WE    | PE_CH_EN_PATH_CTL_SEL_FD_EN;
	    data |= PE_CH_EN_PATH_CTL_SEL_FEA_EN_WE   | PE_CH_EN_PATH_CTL_SEL_FEA_EN;
	    data |= PE_CH_EN_PATH_CTL_SEL_PAT_EN_WE   | PE_CH_EN_PATH_CTL_SEL_PAT_EN;
	    reg.write(PE_CH_EN_PATH_CTL, data);

	    // comparator in single-ended mode
	    data  = PE_CH_CMP_PATH_CTL_SEL_RT_CA_SRC_WE  | (0 << PE_CH_CMP_PATH_CTL_SEL_RT_CA_SRC_OFFSET );
	    data |= PE_CH_CMP_PATH_CTL_SEL_FEA_CA_WE;
	    data |= PE_CH_CMP_PATH_CTL_SEL_CA_DIG_DIAG_WE;
	    data |= PE_CH_CMP_PATH_CTL_SEL_CA_DIAG_WE;
	    data |= PE_CH_CMP_PATH_CTL_SEL_PE_DIAG_WE    | PE_CH_CMP_PATH_CTL_SEL_PE_DIAG;
	    data |= PE_CH_CMP_PATH_CTL_SEL_COMP_A_OUT_WE | PE_CH_CMP_PATH_CTL_SEL_COMP_A_OUT;
	    data |= PE_CH_CMP_PATH_CTL_SEL_CA_SRC_WE     | PE_CH_CMP_PATH_CTL_SEL_CA_SRC;
	    reg.write(PE_CH_CMP_PATH_CTL, data);


	}  //slot loop

	// Leave T_MAX_DAC register values unchanged.  In the case of normal
	// termination, the cal values will be left in the registers.  In case of a
	// reset or abort, unknown values will be left in the registers.

	// Restore driver / comparator levels to "normal" levels.
	int tmpPgid = iPins.GetPgid();
	UTL::PinML const & allPinML = UTL_GetPinMLFromPgid(tmpPgid);
	DIGITAL.SetVil(allPinML, 0.0);
	DIGITAL.SetVih(allPinML, 3.0);
	DIGITAL.SetVoh(allPinML, 1.5);

	//Reconfigure the Drive Data Differential N channels to receive the data from the P channels.
	//For example in PE0, pin channel 9 and 11 will get the inverted data from pin channel 8 and 10.

	unsigned int wrDat = PE_CH_DA_PATH_CTL_1_2_POL_WE | PE_CH_DA_PATH_CTL_1_2_POL |
	    PE_CH_DA_PATH_CTL_SEL_SYNC_D_SRC_WE   | (1 << PE_CH_DA_PATH_CTL_SEL_SYNC_D_SRC_OFFSET) |
	    PE_CH_DA_PATH_CTL_SEL_PAT_DA_WE       | PE_CH_DA_PATH_CTL_SEL_PAT_DA;

	Core::Resource diffNegRsrcs("MP1_IODIFF_NEG");  // 9,11, etc.
	diffNegRsrcs &= groupRsrc;  // only select this segment.

	for (Core::SegmentRsrcIter segItr(diffNegRsrcs); !segItr.atEnd(); ++segItr) {

	    reg.setResource(*segItr);  //hwc.getResource());

	    if (debugPrint()) {
		for (Core::RsrcItemIter rsrcItr(*segItr); !rsrcItr.atEnd(); ++rsrcItr) {
		    printf("Restoring PE_CH_DA_PATH_CTL for slot %d, channel %d with 0x%X\n",
			   (*rsrcItr).getSlotId(), (*rsrcItr).getInstrRelativeId(), wrDat);
		}
	    }

	    reg.write(PE_CH_DA_PATH_CTL, wrDat);
	    // Disable PE_DRV_CTL bit 0 (inhibit pin stage changes)
	    //reg.write(PE_DRV_CTL, (PE_DRV_CTL_DIG_CON_WE | 0));
	}  // for Core::SegmentRsrcIter

}
