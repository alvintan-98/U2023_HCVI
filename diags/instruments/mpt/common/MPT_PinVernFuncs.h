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
//             Class defintion for MPT instrument ring oscillator programing.
//
//////////////////////////////////////////////////////////////////////////////////////

#pragma once

#include "instruments/mpt/cal/MPT_TCalBase.h"

namespace LTXC {
namespace RingOsc {
	enum {
		RO_PW_5NS  = 0,
		RO_PW_10NS = 1,
		RO_PW_20NS = 2,
		RO_PW_30NS = 3,
	};
	enum {
		RO_DELAY_5NS  = 0,
		RO_DELAY_12NS = 1,
		RO_DELAY_24NS = 2,
		RO_DELAY_36NS = 3,
	};
	enum {
		RO_POLARITY_RISING  = 0,
		RO_POLARITY_FALLING = 1,
	};
};
};

class MPT_PinVernFuncs
{
  public:
   MPT_PinVernFuncs();
   virtual ~MPT_PinVernFuncs() {};

  public:
   //Configure ring oscillator
   static void setupRingOsc(LTXC::Core::HWContext &hwc, int delay, int pulseWidth, int polarity);

   //Set up pin MUXs for given vernier to use the ring oscillator
   static void setupRingOscPath(LTXC::Core::HWContext &hwc, MPT_TCalBase::mptPinVerns vernType);

   //Start and stop the ring oscillator for the requested channel(s)
   static void startRingOsc(LTXC::Core::HWContext &hwc);
   static void stopRingOsc(LTXC::Core::HWContext &hwc);

   static double measureROperiod(LTXC::Core::Resource rsrc, double simValue, bool debugPrint);
   static double measAveRO_Period(LTXC::Core::Resource rsrc, double simValue, int numSamp, bool debugPrint);

   static void connectPinPair(MPT_TCalBase::mptPinVerns vern, LTXC::Core::Resource evenPin, LTXC::Core::Resource oddPin);
   static void disconnectPinPair(LTXC::Core::Resource evenPin, LTXC::Core::Resource oddPin);
   static void setLevels(LTXC::Core::Resource rsrc);
   static void enableDriver(LTXC::Core::Register& reg);
   static void disableDriver(LTXC::Core::Register& reg);

   static void setMpatTransCntWind(LTXC::Core::HWContext &hwc, int windVal);
   static void startMpatTransCnt(LTXC::Core::HWContext &hwc);
   static bool mpatTransCntDone(LTXC::Core::HWContext &hwc);
   static signed int readMpatTransCnt(LTXC::Core::HWContext &hwc, signed int simCnt = 0);

   // sample rate (Hz) for DLY_CNT_CSR & DLY_CNT_CTL
   static double const getSampleRate() { return(100E+6); }

    // desired sample interval for vernier span cal (in seconds)
   static double const getSampleInterval() { return(_sampleInterval); }  //{ return(0.005242); }
   static void setSampleInterval(double sampIntr) { _sampleInterval = sampIntr * 1e-3; }  //convert input to mS

   static double _sampleInterval;
};
