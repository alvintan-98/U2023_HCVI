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
// Module: HSIO_ClockModuleTest.hxx
//
// Purpose: Contains HSIO ClockModule Test definition.
//
// History:
//          2009/10/16 Adel Sawaya.  Rev. 1.0  Created 
//
////////////////////////////////////////////////////////////////////////////////////

#ifndef HSIOClockModuleTest_HXX
#define HSIOClockModuleTest_HXX

#include "dcvTask.hxx"
//#include "hsioRegistry_ck.hxx"


class HSIO_ClockModuleTest : public DcvTask {
public:

	
	HSIO_ClockModuleTest(from_dcv_controller* dcvData, EV_Pgid  pinId, double  FreqStart, double  FreqStop, double FreqStep, boolean DbgEnable, boolean DataLogRaw) : DcvTask(dcvData) {
		_pinId = pinId;	
		_dbgFreqStart = FreqStart;
		_dbgFreqStop = FreqStop;
		_dbgFreqStep = FreqStep;
		_dbgEnabled = DbgEnable;
		_dataLogRaw = DataLogRaw;
	} ;
	virtual ~HSIO_ClockModuleTest(){};

protected:
	DcvStatus Test() ;
	void setup();
	void cleanup();
	DcvStatus testClockModule( EV_Pgid pinId , boolean dbg, double  FreqStart, double  FreqStop, double FreqStep );
	EV_Pgid _pinId;
	double  _dbgFreqStart;
	double  _dbgFreqStop;
	double _dbgFreqStep;
	boolean _dbgEnabled;
	boolean _isExtendedMode;
	boolean _dataLogRaw;
};

#endif

