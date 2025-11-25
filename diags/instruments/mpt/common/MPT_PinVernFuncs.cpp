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
//             Implementation of MPT pin vernier helper class.
//
//////////////////////////////////////////////////////////////////////////////////////

#include <iostream>
#include <cmath>
#include "XDB/Phoenix/derived/registers/PHX_MP1.h"  //MP1 register defs

#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/manager/TesterBusIf.h"

#include "instruments/mpt/common/MPT_PinVernFuncs.h"

using namespace LTXC;
using namespace LTXC::PHX_MP1::SEG1::PAT;

namespace {
	const int engageFEA = 0;
};

double MPT_PinVernFuncs::_sampleInterval = 0.01;  //10mS  was: 0.005242;

MPT_PinVernFuncs::MPT_PinVernFuncs()
{
}

// Args:
//   delay:       RO_PW_5NS, RO_PW_10NS, RO_PW_20NS, RO_PW_30NS
//   pulseWidth:  RO_DELAY_5NS, RO_DELAY_12NS, RO_DELAY_24NS, RO_DELAY_36NS,
//   polarity:    RO_POLARITY_RISING, RO_POLARITY_FALLING
void MPT_PinVernFuncs::setupRingOsc(LTXC::Core::HWContext &hwc, int delay, int pulseWidth, int polarity)
{
	Core::Register &reg(hwc.getRegister());
	reg.setResource(hwc.getResource());

	// Reset
	reg.write(PE_CH_RNG_OSC, (PE_CH_RNG_OSC_RO_EN_WE | 0));  //Disable ring oscillator
	reg.write(PE_CH_RNG_OSC, (PE_CH_RNG_OSC_RO_RST_WE | PE_CH_RNG_OSC_RO_RST));  //Reset ring oscillator
	reg.write(PE_CH_RNG_OSC, (PE_CH_RNG_OSC_RO_RST_WE | 0));  //Set 'reset' bit low (i.e. unset the reset)
	reg.read(PE_CH_RNG_OSC);  // synchronizing read -- allow reset to complete
	reg.write(PE_CH_RNG_OSC, (PE_CH_RNG_OSC_RO_ST_WE | 0));      //Reset start bit

	// Program pulse width, delay, and polarity
	 unsigned int
	data  = PE_CH_RNG_OSC_RO_DLY_WE | (delay      << PE_CH_RNG_OSC_RO_DLY_OFFSET);
	data |= PE_CH_RNG_OSC_RO_WD_WE  | (pulseWidth << PE_CH_RNG_OSC_RO_WD_OFFSET);
	data |= PE_CH_RNG_OSC_RO_PL_WE  | (polarity   << PE_CH_RNG_OSC_RO_PL_OFFSET);    
	reg.write(PE_CH_RNG_OSC, data);
}

//Set up ring oscillator path inside the PEIC for the specified verner type.
void MPT_PinVernFuncs::setupRingOscPath(Core::HWContext &hwc, MPT_TCalBase::mptPinVerns vernType)
{
   Core::Register &reg(hwc.getRegister());
   reg.setResource(hwc.getResource());

   unsigned int wrDat;

   const unsigned int DA_weDat = 
      PE_CH_DA_PATH_CTL_1_2_POL_WE |
      // PE_CH_DA_PATH_CTL_HIZ_MD_WE |
      PE_CH_DA_PATH_CTL_HOLD_DATA_WE |
      PE_CH_DA_PATH_CTL_HOLD_EN_WE |
      PE_CH_DA_PATH_CTL_SEL_FEA_DA_WE |
      PE_CH_DA_PATH_CTL_SEL_FD_DA_WE |
      PE_CH_DA_PATH_CTL_SEL_SYNC_D_SRC_WE | //Not in RO path
      PE_CH_DA_PATH_CTL_SEL_PAT_FB_WE |    //Not in RO path - set to bypass drive/enable paths
      PE_CH_DA_PATH_CTL_SEL_PE_BP_FB_WE |
      PE_CH_DA_PATH_CTL_SEL_ASYNC_DA_WE |
      PE_CH_DA_PATH_CTL_SEL_PAT_DA_WE |
      PE_CH_DA_PATH_CTL_SEL_DIAG_D_WE |
      PE_CH_DA_PATH_CTL_SP_D_WE;       //Not in RO path

   const unsigned int EN_weDat = 
      PE_CH_EN_PATH_CTL_SEL_FEA_EN_WE |
      PE_CH_EN_PATH_CTL_SEL_FD_EN_WE |
      // 2014-03-13:  Added at Adel's request
      PE_CH_EN_PATH_CTL_SEL_SYNC_EN_WE | PE_CH_EN_PATH_CTL_SEL_SYNC_EN |
      PE_CH_EN_PATH_CTL_SEL_ASYNC_EN_WE |      //Not in RO path
      PE_CH_EN_PATH_CTL_SEL_PAT_EN_WE |
      PE_CH_EN_PATH_CTL_SEL_DIAG_EN_WE ; 
      // | PE_CH_EN_PATH_CTL_SP_EN_WE;          // this is used for IODIFF_NEG pins


   const unsigned int CPA_weDat = 
      PE_CH_CMP_PATH_CTL_SEL_DIAG_CK_WE |
      PE_CH_CMP_PATH_CTL_COMP_CK_POLARITY_WE |
      PE_CH_CMP_PATH_CTL_TOGGLE_MODE_WE |
      PE_CH_CMP_PATH_CTL_SEL_COMP_A_OUT_WE |
      PE_CH_CMP_PATH_CTL_SEL_ALT_CA_WE |
      PE_CH_CMP_PATH_CTL_SEL_FEA_CA_WE |
      PE_CH_CMP_PATH_CTL_SEL_CA_DIG_DIAG_WE |  //Not in RO path
      PE_CH_CMP_PATH_CTL_SEL_PE_DIAG_WE |
      PE_CH_CMP_PATH_CTL_SEL_CA_DIAG_WE |
      PE_CH_CMP_PATH_CTL_SEL_CA_SRC_WE |
      PE_CH_CMP_PATH_CTL_SEL_RT_CA_SRC_WE |    //Not in RO path
      PE_CH_CMP_PATH_CTL_SEL_CA_WE |
      PE_CH_CMP_PATH_CTL_SP_CA_WE;

   switch (vernType)
   {
      case MPT_TCalBase::mptVernDriveFD:
      case MPT_TCalBase::mptVernDriveFEA:
         // Enable DCL to DUT, and changing of pin modes & states.  This is
         // needed for writes to PE_CH_DA_PATH_CTL and PE_CH_EN_PATH_CTL to
         // take effect immediately.
         reg.write(PE_DRV_CTL, (PE_DRV_CTL_DIG_CON_WE | PE_DRV_CTL_DIG_CON));

         reg.write(PE_CH_EN_PATH_CTL, EN_weDat);  //Reset EN MUXs

         wrDat = DA_weDat |
            PE_CH_DA_PATH_CTL_SEL_DIAG_D |  //Select RO input
            PE_CH_DA_PATH_CTL_SEL_FD_DA;    //Enable FD

	// TODO:  Enable FEA only for FEA cal, not for span cal.
	if (engageFEA)
	    wrDat |= PE_CH_DA_PATH_CTL_SEL_FEA_DA;  //Enable FEA

         reg.write(PE_CH_DA_PATH_CTL, wrDat);  //Set up DA path

         wrDat = CPA_weDat |
            PE_CH_CMP_PATH_CTL_SEL_CA_DIAG;  //Select RO input

         reg.write(PE_CH_CMP_PATH_CTL, wrDat);  //Set up COMP path
         break;

      case MPT_TCalBase::mptVernEnableFD:
      case MPT_TCalBase::mptVernEnableFEA:
         // Enable DCL to DUT, and changing of pin modes & states.  This is
         // needed for writes to PE_CH_DA_PATH_CTL and PE_CH_EN_PATH_CTL to
         // take effect immediately.
         reg.write(PE_DRV_CTL, (PE_DRV_CTL_DIG_CON_WE | PE_DRV_CTL_DIG_CON));

         reg.write(PE_CH_DA_PATH_CTL, DA_weDat);  //Reset DA MUXs

         wrDat = EN_weDat |
            PE_CH_EN_PATH_CTL_SEL_DIAG_EN |  //Select RO input
            PE_CH_EN_PATH_CTL_SEL_FD_EN;    //Enable FD

	// TODO:  Enable FEA only for FEA cal, not for span cal.
	if (engageFEA)
	    wrDat |= PE_CH_EN_PATH_CTL_SEL_FEA_EN;  //Enable FEA

         reg.write(PE_CH_EN_PATH_CTL, wrDat);

         //Select EN feedback path - This MUX is controlled by
         //the PE_CH_DA_PATH_CTL register
         wrDat = PE_CH_DA_PATH_CTL_SEL_PE_BP_FB_WE | PE_CH_DA_PATH_CTL_SEL_PE_BP_FB;
         reg.write(PE_CH_DA_PATH_CTL, wrDat);

         wrDat = CPA_weDat |
            PE_CH_CMP_PATH_CTL_SEL_CA_DIAG;  //Select RO input

         reg.write(PE_CH_CMP_PATH_CTL, wrDat);  //Set up COMP path
         break;

      case MPT_TCalBase::mptVernCompA_FD:
      case MPT_TCalBase::mptVernCompA_FEA:
         wrDat = DA_weDat | PE_CH_DA_PATH_CTL_SEL_DIAG_D;

         reg.write(PE_CH_DA_PATH_CTL, wrDat);  //Set path through DA MUXs

         reg.write(PE_CH_EN_PATH_CTL, EN_weDat);  //Clear EN

         wrDat = CPA_weDat |
            PE_CH_CMP_PATH_CTL_SEL_CA_DIAG |  //Select RO input
            PE_CH_CMP_PATH_CTL_SEL_CA;        //Enable FD

	// TODO:  Enable FEA only for FEA cal, not for span cal.
	if (engageFEA)
	    wrDat |= PE_CH_CMP_PATH_CTL_SEL_FEA_CA;  //Enable FEA

         reg.write(PE_CH_CMP_PATH_CTL, wrDat);
         break;
   }
}

void MPT_PinVernFuncs::startRingOsc(LTXC::Core::HWContext &hwc)
{
	Core::Register &reg(hwc.getRegister());
	reg.setResource(hwc.getResource());

	reg.write(PE_CH_RNG_OSC, PE_CH_RNG_OSC_RO_ST | PE_CH_RNG_OSC_RO_ST_WE |
		 PE_CH_RNG_OSC_RO_EN | PE_CH_RNG_OSC_RO_EN_WE);
}

void MPT_PinVernFuncs::stopRingOsc(LTXC::Core::HWContext &hwc)
{
	Core::Register &reg(hwc.getRegister());
	reg.setResource(hwc.getResource());

	reg.write(PE_CH_RNG_OSC, PE_CH_RNG_OSC_RO_EN_WE | PE_CH_RNG_OSC_RO_ST_WE);
}


// Measure ring oscillator period for a single vernier.  The caller must set
// the hardware context to specify a single resource (channel).
double MPT_PinVernFuncs::measureROperiod(Core::Resource rsrc, double simValue, bool debugPrint)
{
	static bool isSim = Core::TesterBusIf::isSimMode();
	if (isSim) {
		return simValue;
	}
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::HWContext::ResourcePusher pushit(hwc, rsrc);
	Core::Register &reg(hwc.getRegister());
	reg.setResource(rsrc);

	// Start sampling:  write 1 to DLY_CNT_CSR.CNT_EN (sample interval is
	// programmed by the caller).
	// Wait ~~ 5.242 msec for sampling to complete
	reg.write(DLY_CNT_CSR, (DLY_CNT_CSR_CNT_EN << DLY_CNT_CSR_CNT_EN_OFFSET));
	unsigned busy=1;
	unsigned attempts=0;
	while (busy && (attempts<5)) {
	    Cosmos::MicroSecDelay::wait(MPT_PinVernFuncs::getSampleInterval() * 1000000);  // convert to usec
		// Check for sampling complete.
		busy = reg.read(DLY_CNT_CSR) & DLY_CNT_CSR_CNT_EN;
		// Must not loop forever.  Exit while loop after a few tries.
		++attempts;
	}
	if (attempts>=5) {
		cout << "Warning:  timeout waiting for sampling to finish in " << __FILE__ << " line " << __LINE__ << endl;
	}

	// Correct for apparent bug in DLY_CNT_CSR.  It should count rising edges
	// only, but it seems to count both rising and falling.
	unsigned edgeCount = (readMpatTransCnt(hwc, 200000 /*sim value*/));
//	printf("Raw edge count = %d\n", edgeCount);
//	printf("Sample interval = %f\n", MPT_PinVernFuncs::getSampleInterval());
	double period = MPT_PinVernFuncs::getSampleInterval() / edgeCount;
//	if (debugPrint) {
//		cout << "Corrected edge count = " << edgeCount << endl;
// 		cout << "sampleInterval = " << MPT_PinVernFuncs::getSampleInterval() << endl;
//		cout << "period = " << period << endl;
//	}
	return period;
}

double MPT_PinVernFuncs::measAveRO_Period(Core::Resource rsrc, double simValue, int numSamp, bool debugPrint)
{
    if (numSamp == 1)
    {
	return (measureROperiod(rsrc, simValue, debugPrint));
    }
    else
    {
	double totalPer = 0;
	for (int cnt(0); cnt < numSamp; cnt++)
	{
	    totalPer += measureROperiod(rsrc, simValue, debugPrint);
	}

	return (totalPer / numSamp);
    }
}

// Configure pins 8/9 or 10/11 to operate as a pair for span cal purposes.
// This is NOT the same as the customer configuration for a differential pair.
// The general idea is:
//    - even channel drive static
//    - even channel Ring Osc off (done by caller)
//    - even channel comparator in diff cmp mode
//    - enable ring osc in odd channel (done by caller)
//    - route diff cmp output back to FPGA via even channel
// The even pin (8,10, etc.) is the "auxilliary" pin for purposes of this
// test.
void MPT_PinVernFuncs::connectPinPair(MPT_TCalBase::mptPinVerns vern, Core::Resource evenPin, Core::Resource oddPin)
{
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::HWContext::ResourcePusher pushit(hwc, evenPin);
	Core::Register &reg(hwc.getRegister());
	reg.setResource(evenPin);

	// Disable the driver for the even pin, because it won't be operating as a
	// normal drive pin.
	disableDriver(reg);

	// Enable DCL to DUT, and changing of pin modes & states.  This is
	// needed for writes to PE_CH_DA_PATH_CTL and PE_CH_EN_PATH_CTL to
	// take effect immediately.
	reg.write(PE_DRV_CTL, (PE_DRV_CTL_DIG_CON_WE | PE_DRV_CTL_DIG_CON));

	unsigned int data(0);
	// Even channel driver static state (hold data and enable)
	//   Hold-En = 0  (drive path)
	//   HiZ-Mode = 1  (drive to VTT, when EN = 0)
	//   Sel-Async-En = 0   (enable path)
	//   Sel-Pattern-En = 0   (enable path)
	//   Sel-Diag-En = 0   (enable path)
	//   SP-EN = 0  (enable path)
	data  = PE_CH_DA_PATH_CTL_HOLD_EN_WE   | (0 << PE_CH_DA_PATH_CTL_HOLD_EN_OFFSET );
	data |= PE_CH_DA_PATH_CTL_HIZ_MD_WE    | (1 << PE_CH_DA_PATH_CTL_HIZ_MD_OFFSET  );
	reg.write(PE_CH_DA_PATH_CTL, data);
	data  = PE_CH_EN_PATH_CTL_SP_EN_WE         | (0 << PE_CH_EN_PATH_CTL_SP_EN_OFFSET );
	data  = PE_CH_EN_PATH_CTL_SEL_DIAG_EN_WE   | (0 << PE_CH_EN_PATH_CTL_SEL_DIAG_EN_OFFSET );
	data |= PE_CH_EN_PATH_CTL_SEL_ASYNC_EN_WE  | (0 << PE_CH_EN_PATH_CTL_SEL_ASYNC_EN_OFFSET  );
	data |= PE_CH_EN_PATH_CTL_SEL_PAT_EN_WE    | (0 << PE_CH_EN_PATH_CTL_SEL_PAT_EN_OFFSET  );
	reg.write(PE_CH_EN_PATH_CTL, data);

	// Even channel comparator in diff mode
	data  = PE_CH_CMP_PATH_CTL_SEL_RT_CA_SRC_WE | (1 << PE_CH_CMP_PATH_CTL_SEL_RT_CA_SRC_OFFSET );
	// Route diff cmp output back to FPGA via the even channel.  This is
	// probably done already by the vernier path setup utils.  I don't think
	// these settings need to be un-done after testing channels 9 & 11; they are
	// applicable to even channel vernier span cal, too.
	data |= PE_CH_CMP_PATH_CTL_SEL_CA_SRC_WE | (1 << PE_CH_CMP_PATH_CTL_SEL_CA_SRC_OFFSET );
	data |= PE_CH_CMP_PATH_CTL_SEL_FEA_CA_WE | (0 << PE_CH_CMP_PATH_CTL_SEL_FEA_CA_OFFSET );  // bypass FEA vern
	data |= PE_CH_CMP_PATH_CTL_SEL_CA_WE  | (0 << PE_CH_CMP_PATH_CTL_SEL_CA_OFFSET );  // bypass FD vern
	data |= PE_CH_CMP_PATH_CTL_SEL_ALT_CA_WE | (0 << PE_CH_CMP_PATH_CTL_SEL_ALT_CA_OFFSET );  // real-time dat path
	data |= PE_CH_CMP_PATH_CTL_SEL_COMP_A_OUT_WE | (0 <<  PE_CH_CMP_PATH_CTL_SEL_COMP_A_OUT_OFFSET);  // Alt-CA path
	// data  = SEL_RT_CA_WE  | (1 << SEL_RT_CA );  TODO:  Can't find this in bit charts
	reg.write(PE_CH_CMP_PATH_CTL, data);

	// The even channel driver output controls the even channel comparator
	// reference level.  Set it to the midpoint of the expected waveform coming
	// from the odd channel.
	// Even channel drive 0 to 3V, gives Vtt = 1.5V.  This is the
	// reference level for the diff comparator.
	utl_PinSRec const & evenPinRec = utl_PinSRec::Lookup(evenPin.getFirstResourceItem());
	int pgid = evenPinRec.GetPgid();
	UTL::PinML const & evenPinML = UTL_GetPinMLFromPgid(pgid);
	// Set Vih to 0.75V, to find the incident edge of the waveform coming from
	// the other channel.  For the enable vernier, look for the reflected wave
	// (why?).
	DIGITAL.SetVil(evenPinML, 0.0);
	switch (vern) {
	case MPT_TCalBase::mptVernDriveFD:
	case MPT_TCalBase::mptVernCompA_FD:
		DIGITAL.SetVih(evenPinML, 1.50);  // to get Vtt=0.75
		break;
	case MPT_TCalBase::mptVernEnableFD:
		// The enable waveform is attenuated (50%) because the odd pin driver
		// swings from 0V to Vtt. Set the compare threshold lower.
		DIGITAL.SetVih(evenPinML, 0.75);  // to get Vtt=0.375
		break;
	case MPT_TCalBase::mptVernDriveFEA:
	case MPT_TCalBase::mptVernEnableFEA:
	case MPT_TCalBase::mptVernCompA_FEA:
	  // should not get here, we don't yet calibrate FEA.
		break;
	}

	// Enable odd pin driver.
	// Also, note that we leave 'reg' set to the odd pin before returning, since
	// that is the setting that the caller expects.
	reg.setResource(oddPin);

	// Enable DCL to DUT for the odd pin.
	reg.write(PE_DRV_CTL, (PE_DRV_CTL_DIG_CON_WE | PE_DRV_CTL_DIG_CON));

	data  = PE_CH_EN_PATH_CTL_SP_EN_WE        | (1 << PE_CH_EN_PATH_CTL_SP_EN_OFFSET );
	data |= PE_CH_EN_PATH_CTL_SEL_DIAG_EN_WE  | (0 << PE_CH_EN_PATH_CTL_SEL_DIAG_EN_OFFSET );
	data |= PE_CH_EN_PATH_CTL_SEL_ASYNC_EN_WE | (0 << PE_CH_EN_PATH_CTL_SEL_ASYNC_EN_OFFSET );
	data |= PE_CH_EN_PATH_CTL_SEL_PAT_EN_WE   | (0 << PE_CH_EN_PATH_CTL_SEL_PAT_EN_OFFSET );
	reg.write(PE_CH_EN_PATH_CTL, data);
	data  = PE_CH_DA_PATH_CTL_HIZ_MD_WE       | (1 << PE_CH_DA_PATH_CTL_HIZ_MD_OFFSET );  // Vtt
	reg.write(PE_CH_DA_PATH_CTL, data);

  // Set odd channel driver levls to 0 - 3V for all cases.
	utl_PinSRec const & oddPinRec = utl_PinSRec::Lookup(oddPin.getFirstResourceItem());
	pgid = oddPinRec.GetPgid();
	UTL::PinML const & oddPinML = UTL_GetPinMLFromPgid(pgid);
	DIGITAL.SetVil(oddPinML, 0.0);
	switch (vern) {
	case MPT_TCalBase::mptVernDriveFD:
	case MPT_TCalBase::mptVernCompA_FD:
	case MPT_TCalBase::mptVernEnableFD:
		DIGITAL.SetVih(oddPinML, 3.0);
		break;
		//DIGITAL.SetVih(oddPinML, 2.25);
		break;
	case MPT_TCalBase::mptVernDriveFEA:
	case MPT_TCalBase::mptVernEnableFEA:
	case MPT_TCalBase::mptVernCompA_FEA:
	  // should not get here, we don't yet calibrate FEA.
		break;
	}
}

// Undo the special pin pair setup created by connectPinPair().
void MPT_PinVernFuncs::disconnectPinPair(Core::Resource evenPin, Core::Resource oddPin)
{
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::HWContext::ResourcePusher pushit(hwc, evenPin);
	Core::Register &reg(hwc.getRegister());
	reg.setResource(evenPin);

	unsigned data(0);
	// Return even channel driver to normal state (hold data and enable)
	data  = PE_CH_DA_PATH_CTL_HOLD_DATA_WE | (0 << PE_CH_DA_PATH_CTL_HOLD_DATA_OFFSET );
	data |= PE_CH_DA_PATH_CTL_HOLD_EN_WE   | (0 << PE_CH_DA_PATH_CTL_HOLD_EN_OFFSET );
	data |= PE_CH_DA_PATH_CTL_HIZ_MD_WE    | (0 << PE_CH_DA_PATH_CTL_HIZ_MD_OFFSET  );
	reg.write(PE_CH_DA_PATH_CTL, data);

	// Even channel comparator in single-ended mode
	data  = PE_CH_CMP_PATH_CTL_SEL_RT_CA_SRC_WE | (0 << PE_CH_CMP_PATH_CTL_SEL_RT_CA_SRC_OFFSET );
	reg.write(PE_CH_CMP_PATH_CTL, data);

	// The even channel driver output controls the even channel comparator
	// reference level when operating as a differential comparator.  Reset it to
	// a normal level.
	utl_PinSRec const & evenPinRec = utl_PinSRec::Lookup(evenPin.getFirstResourceItem());
	int pgid = evenPinRec.GetPgid();
	UTL::PinML const & evenPinML = UTL_GetPinMLFromPgid(pgid);
	DIGITAL.SetVih(evenPinML, 3.0);
	disableDriver(reg);

	// Disable odd pin driver.
	// Also, note that we leave reg set to the odd pin before returning, since
	// that is the setting that the caller expects.
	reg.setResource(oddPin);
	data  = PE_CH_EN_PATH_CTL_SP_EN_WE        | (0 << PE_CH_EN_PATH_CTL_SP_EN_OFFSET );
	reg.write(PE_CH_EN_PATH_CTL, data);
	data  = PE_CH_DA_PATH_CTL_HIZ_MD_WE       | (0 << PE_CH_DA_PATH_CTL_HIZ_MD_OFFSET );
	reg.write(PE_CH_DA_PATH_CTL, data);

	// Reset driver levels for the odd pin.
	utl_PinSRec const & oddPinRec = utl_PinSRec::Lookup(oddPin.getFirstResourceItem());
	pgid = oddPinRec.GetPgid();
	UTL::PinML const & oddPinML = UTL_GetPinMLFromPgid(pgid);
	DIGITAL.SetVih(oddPinML, 3.0);
}

// Set driver levels for measuring the RO waveform at the DUT pin.
// Args:
//   rsrc - should refer to a single MP1 pin
void MPT_PinVernFuncs::setLevels(LTXC::Core::Resource rsrc)
{
	utl_PinSRec const & psrc = utl_PinSRec::Lookup(rsrc.getFirstResourceItem());
	int pgid = psrc.GetPgid();
	UTL::PinML const & pins = UTL_GetPinMLFromPgid(pgid);
	DIGITAL.SetVil(pins, 0.0);
	DIGITAL.SetVih(pins, 3.0);
	DIGITAL.SetVoh(pins, 1.5);
}

// Enable the driver output for the given DUT pin.
// Args:
//   reg - register object for the currently selected pin.
void MPT_PinVernFuncs::enableDriver(LTXC::Core::Register& reg)
{
	unsigned data(0);
	data  = (PE_CH_EN_PATH_CTL_SP_EN_WE | (1 << PE_CH_EN_PATH_CTL_SP_EN_OFFSET ));
	data |= (PE_CH_EN_PATH_CTL_SEL_DIAG_EN_WE | (0 << PE_CH_EN_PATH_CTL_SEL_DIAG_EN_OFFSET ));
	data |= (PE_CH_EN_PATH_CTL_SEL_PAT_EN_WE | (0 << PE_CH_EN_PATH_CTL_SEL_PAT_EN_OFFSET ));
	data |= (PE_CH_EN_PATH_CTL_SEL_ASYNC_EN_WE | (0 << PE_CH_EN_PATH_CTL_SEL_ASYNC_EN_OFFSET ));
	reg.write(PE_CH_EN_PATH_CTL, data);
}

// Disable the driver output for the given DUT pin.
// Args:
//   reg - register object for the currently selected pin.
void MPT_PinVernFuncs::disableDriver(LTXC::Core::Register& reg)
{
	unsigned data(0);
	data  = (PE_CH_EN_PATH_CTL_SP_EN_WE | (0 << PE_CH_EN_PATH_CTL_SP_EN_OFFSET ));
	data |= (PE_CH_EN_PATH_CTL_SEL_DIAG_EN_WE | (0 << PE_CH_EN_PATH_CTL_SEL_DIAG_EN_OFFSET ));
	data |= (PE_CH_EN_PATH_CTL_SEL_PAT_EN_WE | (0 << PE_CH_EN_PATH_CTL_SEL_PAT_EN_OFFSET ));
	data |= (PE_CH_EN_PATH_CTL_SEL_ASYNC_EN_WE | (0 << PE_CH_EN_PATH_CTL_SEL_ASYNC_EN_OFFSET ));
	reg.write(PE_CH_EN_PATH_CTL, data);
}

//
//MPT_PinVernFuncs::setMpatTransCntWind
//Set up the transition counter window in the MPAT 
//
void MPT_PinVernFuncs::setMpatTransCntWind(LTXC::Core::HWContext &hwc, int windVal)
{
    Core::Register &reg(hwc.getRegister());
    reg.setResource(hwc.getResource());

    int wrVal = (windVal << DLY_CNT_CTL_WINDOW_OFFSET) & DLY_CNT_CTL_WINDOW;
    reg.write(DLY_CNT_CTL, wrVal);
}

//
//MPT_PinVernFuncs::startMpatTransCnt
//Start transition counter for the MPAT FPGA.
//
void MPT_PinVernFuncs::startMpatTransCnt(LTXC::Core::HWContext &hwc)
{
    Core::Register &reg(hwc.getRegister());
    reg.setResource(hwc.getResource());

    reg.write(DLY_CNT_CSR, DLY_CNT_CSR_CNT_EN);
}

bool MPT_PinVernFuncs::mpatTransCntDone(LTXC::Core::HWContext &hwc)
{
    static bool isSim = Core::TesterBusIf::isSimMode();

    if (isSim)
    { return(true); }
    else
    {
	Core::Register &reg(hwc.getRegister());
	reg.setResource(hwc.getResource());

	int tempVal = reg.read(DLY_CNT_CSR) &  DLY_CNT_CSR_CNT_EN;
	return(tempVal == 0);
    }
}

//
//MPT_PinVernFuncs::readMpatTransCnt
//Read the transition counter in the MPAT FPGA
//
signed int MPT_PinVernFuncs::readMpatTransCnt(LTXC::Core::HWContext &hwc, signed int simCnt)
{
    static bool isSim = Core::TesterBusIf::isSimMode();

    if (isSim)
    { return (simCnt); }
    else
    {
	Core::Register &reg(hwc.getRegister());
	reg.setResource(hwc.getResource());

	signed int tempVal = (reg.read(DLY_CNT_CSR) & DLY_CNT_CSR_CNT_RB) >> DLY_CNT_CSR_CNT_RB_OFFSET;
	return(tempVal);
    }
}
