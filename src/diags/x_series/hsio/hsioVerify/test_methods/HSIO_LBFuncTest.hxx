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
// Module: HSIO_LBFuncTest.hxx
//
// Purpose: Contains HSIO LBFunc Test definition.
//
// History:
//          2010/01/21 Adel Sawaya.  Rev. 1.0  Created 
//
////////////////////////////////////////////////////////////////////////////////////

#ifndef HSIOLBFuncTest_HXX
#define HSIOLBFuncTest_HXX

#include "dcvTask.hxx"
#include "tm_globals.hxx"

class HSIO_LBFuncTest : public DcvTask {

public:

	enum EnabledTests {  _HsioForceAcquireChkEnable_,
						 _HsioPatternAttributeChkEnable_,
	}; // enum enabledTests
	
	HSIO_LBFuncTest(from_dcv_controller* dcvData, EV_Pgid  pinId, boolean dataLogRaw, EnabledTests testEn, boolean tglK28_5En, boolean PRBS7En);
	virtual ~HSIO_LBFuncTest();

protected:

	enum subtests { TGL, K28_5, PRBS7,
					USR_Pat,
					TGL_SD0,     TGL_SD1,
					PRBS7_SD0,  PRBS7_SD1,
					PRBS15_SD0, PRBS15_SD1,
					PRBS23_SD0, PRBS23_SD1,
					PRBS31_SD0, PRBS31_SD1,
					A0_SD0,      A0_SD1,
					A1_SD0,      A1_SD1
	}; // enum subtests

	EV_Pgid sd0Pins, sd1Pins;
	DcvStatus Test() ;
	void setup();
	void cleanup();
	EV_Pgid _pinId;
	boolean _dataLogRaw;
	boolean _Tgl_K28_5En;
	boolean _PRBS7En;
	EnabledTests _testEnabled;
	boolean installedPins[2560];
	int pinMap[32];
	boolean isThisPinPaired(int thisPin);
	DcvStatus testForceAcquire(evPinIterator pinInfo);
	boolean isPinInSD0(int thisHsioChan);
	boolean testSDRam(int testId, evPinIterator pinInfo, int32 expect,
					  int expectRptLen, int burstLength, char buff1[], boolean isSD1Rcv, subtests testNum);
	boolean testBRam(int testId, evPinIterator pinInfo, int32 expect,
					  int expectRptLen, int burstLength, char buff1[], boolean isSD1Rcv, subtests testNum);
	DcvStatus testAttributes(evPinIterator pinInfo, evPinIterator pinInfoBySD);
	boolean testCompare( evPinIterator pinInfo, char buff[]);
	boolean	 loadPatAndStart( const char patFileTx[]);
	boolean	 compareRslts (int testId, char buff1[], int StartVec, int RptCntLen, int burstLength, short  unsigned int readData[], int  slot, int pinOnCard, subtests testNum);

};

#endif

