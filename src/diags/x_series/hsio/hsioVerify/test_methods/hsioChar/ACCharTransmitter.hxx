////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 2009 by LTX-Credence,        //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX-Credence reserves all rights, title and interest with respect to        //
//    copying, modification or the distribution of such software programs and     //
//    associated documentation.                                                   //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
//
// Module: ACCharTransmitter.hxx
//
// Purpose: Include file for HsioX AC Char for Transmitter.
////////////////////////////////////////////////////////////////////////////////////

#include <diagLoaders.hxx>
#include <diagRunPattern.hxx>
#include "charUtils.hxx"
#include "include/etic/EVe_TestPins.hxx"
#include "include/etic/EVe_VoltagePs.hxx"
#include "include/etic/EVe_WriteFloat.hxx"
#include "include/gpib.hxx"
#include "include/etic/EVe_VXControl.hxx"
#include "include/hp34401a.hxx"
#include "include/etic/EVe_WriteInt.hxx"
#include "include/etic/EVe_VoltageAdc.hxx"
#include "include/etic/EVe_VoltageCalibrator.hxx"
#include "include/etic/EVe_VoltagePmu.hxx"
#include "include/hp3458a.hxx"
#include "include/etic/BaseEtic.hxx"
#include "include/etic/EVe_TestPinType.hxx"
#include "HsioLapisFreq.hxx"
#include "HsioDcvPattern.hxx"

#include <etic/EVe_SerdesVoltagePpmu.hxx>


class ACCharTransmitter : public DcvTask {
	public:
                enum EnableTransmitterTests {
                    hsioTransmitterNoisesEnable,
                    hsioTransmitterNoisesRefClkEnable,
                    hsioTransmitterEmbeddedEnable,
                    hsioTxRxLoopbackEmbeddedEnable,
                    hsioTransmitterHKALnBistEnable,
                    hsioTransmitterJitterInjectionEnable,
		};

		ACCharTransmitter(from_dcv_controller* dcvData, EV_Pgid pinId, CharOptions_struct COpt, EnableTransmitterTests ett);
		virtual ~ACCharTransmitter();
	protected:
                double realUISetup(int uiIndex, bool enableUISecondG, double vfyUIs[], double vfyFreq[]);
		DcvStatus Test() ;
		bool LeCroySetup(const char* leCroyOpVar, const char* commentStr, double vihvalue, double vswingvalue, double uiOrfrequency, int slotNumForDly);
                DcvStatus transmitterNormalPattern(PatternType pt, evPinIterator pinInfoAll, evPinIterator pinInfoTx,
                                         evPinIterator pinInfoRx, EV_Pgid TxPins, EV_Pgid RxPins, bool enableDCCouple, bool enablePreEmpChar,
                                         bool enableUISecondG);
                DcvStatus transmitterNormalPatternHP8561E(PatternType pt, evPinIterator pinInfoAll, evPinIterator pinInfoTx,
                                         evPinIterator pinInfoRx, EV_Pgid TxPins, EV_Pgid RxPins, bool enableDCCouple, bool enablePreEmpChar,
                                         bool enableUISecondG);
                DcvStatus transmitterEmbeddedPattern(PatternType pt, evPinIterator pinInfoAll, evPinIterator pinInfoTx,
                                         evPinIterator pinInfoRx, EV_Pgid TxPins, EV_Pgid RxPins, bool enableDCCouple, bool enablePreEmpChar,
                                         bool enableUISecondG);
                DcvStatus LoopbackEmbeddedPattern(PatternType pt, evPinIterator pinInfoAll, evPinIterator pinInfoTx,
                                         evPinIterator pinInfoRx, EV_Pgid TxPins, EV_Pgid RxPins, bool enableDCCouple, bool enablePreEmpChar,
                                         bool enableUISecondG);
                DcvStatus transmitterHKALnBistPattern(PatternType pt, evPinIterator pinInfoAll, evPinIterator pinInfoTx,
                                         evPinIterator pinInfoRx, EV_Pgid TxPins, EV_Pgid RxPins, bool enableDCCouple, bool enablePreEmpChar,
                                         bool enableUISecondG);
                DcvStatus transmitterJitterInjection(PatternType pt, evPinIterator pinInfoAll, evPinIterator pinInfoTx,
                                         evPinIterator pinInfoRx, EV_Pgid TxPins, EV_Pgid RxPins, bool enableDCCouple, bool enablePreEmpChar,
                                         bool enableUISecondG);
		void setup();
		void cleanup();
                EV_Pgid _pinId;
		UTL_RESOURCE_MANAGER* utl;
                EnableTransmitterTests enableTransmitterTest;
                CharOptions_struct myOpt;
                HsioLapisFreq	Freq;

	private:
                StiGpib*        gpib;

};
