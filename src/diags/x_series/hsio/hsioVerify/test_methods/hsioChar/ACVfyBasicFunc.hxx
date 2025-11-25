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
// Module: ACVfyBasicFunc.hxx
//
// Purpose: Include file for HsioX AC Basic Func Verify.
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
#include <HsioLapisFreq.hxx>
#include <HsioDcvPattern.hxx>

class ACVfyBasicFunc : public DcvTask {
	public:
        	enum EnableTests {
		    hsioEmbeddedTrackEnable,
		    hsioBasicFuncEnable,
		    hsioThermalFullTxRxPpmuEnable,
		    hsioEmbeddedPatternEnable,
		    hsioSubRateK285Enable,
		    hsioNegativeBasicFuncEnable,
		    hsioMultiTimeDomainEnable,
		    hsioEyeMaskEnable,
		    hsioOutOfBandEnable,
		    hsioDynamicVihEnable,
		    hsioDynamicVilEnable,
		};
		ACVfyBasicFunc(from_dcv_controller* dcvData, EV_Pgid pinId, CharOptions_struct COpt, EnableTests et);
		virtual ~ACVfyBasicFunc();
	protected:
		DcvStatus Test() ;
		void setup();
		void cleanup();
                EV_Pgid _pinId;
                int convertDCLeveltoIntger(float dclLvl);
		void readSDBR(EV_Pgid myPin, int realChannel, int slot, int readSA, int readLength, bool readSDRAMdata);
		boolean datalogCommon(PatternType pt, int readRxError, EV_Pgid myPin, int realChannel, const char* tmp, const char* tmpF, int slot,
                                      int pinOnCard, bool readSDRAMdata, bool negativeCase);
		boolean datalogCommonDC(EV_Pgid myPin, double finalV, double expectV, double testLimit, int realChannel, const char* tmp,
                                        const char* tmpF, int slot, int pinOnCard, bool negativeCase);
                void hwError(int readRxError);
                boolean doTest(const char* tempPattern, EV_Pgid myPin, bool uiSecond, double uii, double freqi, double vihValue,
                               double compareLevels, int vilh);
                double binaryLevelSearch(const char* tempPattern, EV_Pgid myPin, bool uiSecond, double uii, double freqi, double vihValue,
                                         double lowV, double highV, bool lowFail, bool highFail, int vilh);
	        DcvStatus embeddedTrackTest(PatternType pt, IODirection iodirection, evPinIterator pinInfoAll, EV_Pgid TxPins,
                            EV_Pgid RxPins, const char* tmpN, double deNom[], int subRate[], int synthCtrl[], bool readSDRAMdata,
                            bool enableUISecondG, bool negativeCase);
	        DcvStatus basicFunctionTest(PatternType pt, IODirection iodirection, evPinIterator pinInfoAll, EV_Pgid TxPins,
                            EV_Pgid RxPins, const char* tmpN, double deNom[], int subRate[], int synthCtrl[], bool readSDRAMdata,
                            bool enableUISecondG, bool negativeCase);
	        DcvStatus thermalFullTxRxPpmuTest(PatternType pt, IODirection iodirection, evPinIterator pinInfoAll, EV_Pgid TxPins,
                            EV_Pgid RxPins, const char* tmpN, double deNom[], int subRate[], int synthCtrl[], bool readSDRAMdata,
                            bool enableUISecondG, bool negativeCase);
	        DcvStatus subRateK285Test(PatternType pt, IODirection iodirection, evPinIterator pinInfoAll, EV_Pgid TxPins,
                            EV_Pgid RxPins, const char* tmpN, double deNom[], int subRate[], int synthCtrl[], bool readSDRAMdata,
                            bool enableUISecondG, bool negativeCase);
	        DcvStatus negativeBasicFunctionTest(PatternType pt, IODirection iodirection, evPinIterator pinInfoAll,
                            EV_Pgid TxPins,EV_Pgid RxPins, const char* tmpN, double deNom[], int subRate[],
                            int synthCtrl[], bool readSDRAMdata, bool enableUISecondG, bool negativeCase);
	        DcvStatus multiTimeDomainTest(PatternType pt, IODirection iodirection, evPinIterator pinInfoAll, EV_Pgid TxPins,
                            EV_Pgid RxPins, const char* tmpN, double td1[], double td2[], double deNomMt[], int subRateMt[], int synthCtrlMt[],
                            bool readSDRAMdata, bool enableUISecondG, bool negativeCase);
	        DcvStatus eyeMaskFunctionTest(PatternType pt, IODirection iodirection, evPinIterator pinInfoAll,
                            EV_Pgid TxPins, EV_Pgid RxPIns, const char* tmpN, double deNom[], int subRate[],
                            int synthCtrl[], bool readSDRAMdata, bool enableUISecondG, bool negativeCase);
	        DcvStatus outOfBandFunctionTest(PatternType pt, IODirection iodirection, evPinIterator pinInfoAll,
                            EV_Pgid TxPins, EV_Pgid RxPIns, const char* tmpN, double deNom[],
                            int subRate[], int synthCtrl[], bool readSDRAMdata, bool enableUISecondG, bool negativeCase);
	        DcvStatus dynamicVilLoopbackTest(PatternType pt, IODirection iodirection, evPinIterator pinInfoAll,
                            EV_Pgid TxPins, EV_Pgid RxPIns, const char* tmpN, double deNom[],
                            int subRate[], int synthCtrl[], bool readSDRAMdata, bool enableUISecondG, bool negativeCase);
	        DcvStatus dynamicVihLoopbackTest(PatternType pt, IODirection iodirection, evPinIterator pinInfoAll,
                            EV_Pgid TxPins, EV_Pgid RxPIns, const char* tmpN, double deNom[],
                            int subRate[], int synthCtrl[], bool readSDRAMdata, bool enableUISecondG, bool negativeCase);
		EnableTests enableTest;
		UTL_RESOURCE_MANAGER* utl;
                CharOptions_struct myOpt;
                HsioLapisFreq Freq;
};

