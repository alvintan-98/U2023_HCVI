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
// Module: ACCharReceiver.hxx
//
// Purpose: Include file for HsioX AC Char for Transmitter.
////////////////////////////////////////////////////////////////////////////////////

#include <diagLoaders.hxx>
#include <diagRunPattern.hxx>
#include <charUtils.hxx>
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
#include <HsioDcvPattern.hxx>

#include <etic/EVe_SerdesVoltagePpmu.hxx>



class ACCharReceiver : public DcvTask {
	public:
                enum  EnableReceiverTests {
		    hsioReceiverNoiseEnable,
		    hsioReceiverNoiseEyeMaskEnable,
		    hsioRxToTxLoopbackEnable,
		};
		ACCharReceiver(from_dcv_controller* dcvData, EV_Pgid pinId, CharOptions_struct Copt, EnableReceiverTests ert);
		virtual ~ACCharReceiver();
	protected:
		DcvStatus Test() ;
		void setup();
		void cleanup();
                EV_Pgid _pinId;
		int convertDCLeveltoIntger(float dclLvl);
		void hwError(int readRxError);

		boolean datalogCommon(int readRxError, EV_Pgid mypin, int realChannel, const char* tmp, const char* tmpF, int slot,
                                      int pinOnCard, bool readSDRAMdata);
		DcvStatus loopbackNoisesRxToTx(HsioDcvPattern HsioPat, evPinIterator pinInfoAll,EV_Pgid AllPins, EV_Pgid TxPins, EV_Pgid RxPins);
		DcvStatus receiverNoisesEyeMask(HsioDcvPattern HsioPat, evPinIterator pinInfoAll, EV_Pgid TxPins, EV_Pgid RxPins);
		DcvStatus receiverNoises(HsioDcvPattern HsioPat, evPinIterator pinInfoAll, bool readSDRAMdata);
		DcvStatus receiverNoisesBase(HsioDcvPattern HsioPat, evPinIterator pinInfoAll);
                UTL_RESOURCE_MANAGER* utl;
                EnableReceiverTests   enableReceiverTest;
                CharOptions_struct myOpt;

	private:
		StiGpib*  	gpib;
};
