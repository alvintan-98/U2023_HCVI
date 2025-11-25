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
// Module: patLoadTestCases.hxx
//
// Purpose: Contains HSIO BasicBus Test definition.
//
// History:
//          modeled after 2009/09/16 by Adel Sawaya. 
//
////////////////////////////////////////////////////////////////////////////////////

#ifndef patLoadTestCases_HXX
#define patLoadTestCases_HXX

#include "dcvTask.hxx"
#include "tm_globals.hxx"

enum EnabledTests {	_BasicPatTestCase_,
					_SdramScanFreq_,
					_BuiltInPatterns_,
					_NoClockStart_,
					_PrbsSeedPerLane_,
					_SdramBus_,
					_perLaneMatch_,
					_JitterMeasure_,
					_Experimental_
}; // enum enabledTests


class basicPatParams {
	public :
	EnabledTests	enabledTest ;
	bool			debugOutput ;
	int				bramStart ;
	int				bramSize ;
	int				bramVal ;
	int				sdramStart ;
	int				sdramSize ;
	int				sdramVal ;
	double			StartScanFreq ;
	double			ScanStepFreq ;
	double			EndScanFreq ;
	unsigned int	memDepth ;
	bool			overrideMemDepth ;
	bool			overrideBuitInPatsFreq ;
	
	bool			overrideNoClockFreq ;
	
	bool			overridePrbsPLFreq ;
	int				lane2laneSeedIncr ;
	
	bool			HsioExperimentalFreqOvrd ;
	double			HsioExperimentalFreq ;

	bool			overrideSdramBusFreq ;
	double 			SdramBusSeedFreq ;
	double 			SdramBusCompFreq ;
	int				SdramBramComDepth ;
	bool			SdramBusIntoSdram ;

	bool			perLaneOverride ;
	double			perLaneFrequency ;


	int             jitterStep;
	int             jitterFreqStep;
	int             jitterLaneIndex;
	bool			jitterBreakOnStep;
	bool			jitterEnableVerbose ;
	double			jitterOverrideFreq1 ;
	double			jitterOverrideFreq2 ;
	double			jitterOverrideFreq3 ;
	double			jitterOverrideFreq4 ;
	bool			jitterFrequncyDefault ;
	bool			jitterBreakOnAbort ;
	int				jitterEMmode ;
	double			jitterCmpHUP ;
	double			jitterCmpHDN ;
	bool			isSpecialFingerBoard ;
} ;


class patLoadTestCases : public DcvTask {
	basicPatParams basicParams ;
public:

	
	patLoadTestCases(from_dcv_controller* dcvData, EV_Pgid  pinId, basicPatParams& params ) : DcvTask(dcvData) {
		basicParams = params ;
		_pinId = pinId;	
		_testEnabled = params.enabledTest ;
		_dataLogRaw = params.debugOutput ;
	} ;
	virtual ~patLoadTestCases(){};

protected:
	DcvStatus Test() ;
	void setup();
	void cleanup();
	DcvStatus sdramBusChar();
	DcvStatus basicPatLoad();
	DcvStatus builtInPatterns();
	DcvStatus noClockRestart();
	DcvStatus perLaneMatch();
	DcvStatus sdramLBScan();
	DcvStatus experimental();
	DcvStatus prbsPerLane();
	DcvStatus jitterMeasure();

	EV_Pgid _pinId;
	EnabledTests _testEnabled;
	boolean _dataLogRaw;
};

#endif

