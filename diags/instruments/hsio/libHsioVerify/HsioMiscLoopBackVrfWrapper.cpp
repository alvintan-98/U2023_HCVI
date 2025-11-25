//                                                                                //
//          Confidential and Proprietary.  Copyright 2011 by LTX-Credence,        //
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
// Module: HsioMiscLoopBackVrfWrapper.cpp
//
// Purpose: Contains HSIO MiscLoopBack Test definition.
//
// History:
//          2011/07/21 armkhach.  Rev. 1.0  Created
//
////////////////////////////////////////////////////////////////////////////////////

#include <map>
#include <string>

#include "hsioRegistry_vrf.hxx"
#include "UDSDiagSupport.h"  //For UDS Diag Support Lib
#include "patLoadTestCases.hxx"

using namespace std;

// ==========================================
// Begin code moved over from TM
// ==========================================
namespace 
{
	template<typename T>
	void LoadParam(T &paramValue, const char * ParamName, T default_value)
	{
		if (!DiagSupportLib::GetCharParameter(ParamName, paramValue))
		{
			paramValue = default_value;
		}
#ifdef _DEBUG_
		cout<< ParamName << "=" << paramValue << endl;
#endif
	}
	
	void LoadAllParams(basicPatParams& basicParams)
	{
		LoadParam(basicParams.bramStart, "HsioBramStartAddr", 0);
		LoadParam(basicParams.bramSize, "HsioBramInitSize", 0);
		LoadParam(basicParams.bramVal, "HsioBramInitValue", 0);
		LoadParam(basicParams.sdramStart, "HsioSdramStartAddr", 0);
		LoadParam(basicParams.sdramSize, "HsioSdramInitSize", 0);
		LoadParam(basicParams.sdramVal, "HsioSdramInitValue", 0);
		LoadParam(basicParams.debugOutput, "HsioOutputDebugData", true) ;
		LoadParam(basicParams.memDepth, "HsioScanMemDepth", 100000u);
		LoadParam(basicParams.overrideMemDepth, "HsioScanMemDepOverride", false);
		LoadParam(basicParams.overrideBuitInPatsFreq, "HsioBuiltInFreqOverride", false);
		LoadParam(basicParams.overrideNoClockFreq, "HsioOverrideNoClkFreq", false);
		LoadParam(basicParams.overridePrbsPLFreq, "HsioOverridePrbsSeedFreq", false);
		LoadParam(basicParams.lane2laneSeedIncr, "HsioLaneToLaneSeedIncrement", 7);
		LoadParam(basicParams.StartScanFreq, "HsioStartScanFreq", 200.0e6);
		LoadParam(basicParams.ScanStepFreq, "HsioFreqStep", 100.0e6);
		LoadParam(basicParams.EndScanFreq, "HsioEndScanFreq", 4.0e9); ;
		
		LoadParam(basicParams.HsioExperimentalFreqOvrd, "HsioExperimentalFreqOvrd", false); //flag
		LoadParam(basicParams.HsioExperimentalFreq, "HsioExperimentalFreq", 4.0e9 ); //freq
		
		LoadParam(basicParams.overrideSdramBusFreq, "HsioSdramBusOverrideFreq", false);
		LoadParam(basicParams.SdramBusSeedFreq, "HsioSdramBusSeedFreqOvrd", 4.0e9);
		LoadParam(basicParams.SdramBusCompFreq, "HsioSdramBusCompFreqOvrd", 4.0e9);
		LoadParam(basicParams.SdramBramComDepth, "HsioSdramBramCpuCompareDepth", 1600);
		LoadParam(basicParams.SdramBusIntoSdram, "HsioSdramBusIntoSdram", true) ;
		
		LoadParam(basicParams.perLaneOverride, "HsioPerLaneFreqOvrd", false);
		LoadParam(basicParams.perLaneFrequency, "HsioPerLaneFreq", 4.0e9);
		LoadParam(basicParams.isSpecialFingerBoard, "HsioSpecialFingerBoard", false);
	}

}

CCV_STATE HSIO_MiscLoopBack_Test(int intPgid)
{
	from_dcv_controller dcvData ;
	dcvData.type = DcvVerifyType; 
	dcvData.registry= localHsioRegistry_vrf ;

	EV_Pgid testPins = EV_Pgid(intPgid);
	dcvData.PinG = &testPins;

	const char *taskName;
	if (!DiagSupportLib::GetTaskParameter("DCV_TASK_NAME", taskName, "_NO_TASK_")){
		cout << "DiagSupportLib::GetTaskParameter() for DCV_TASK_NAME could not be found" << endl ;
		return CCV_NOT_RUN;  
	}
	dcvData.title = taskName;  //"hsiox_ck:BoardId, etc"; 
	typedef map <std::string, EnabledTests> nameTrans_type;
	nameTrans_type nameTrans;
	//Build translation table of task names to enums
	nameTrans["hsiox_vrf: Basic Pattern Loading"]		= _BasicPatTestCase_;
	nameTrans["hsiox_vrf: PRBS31 Frequency Scan loop"]	= _SdramScanFreq_;
	nameTrans["hsiox_vrf: Built In Patterns"]			= _BuiltInPatterns_;
	nameTrans["hsiox_vrf: No Clock Restart"]			= _NoClockStart_ ;
	nameTrans["hsiox_vrf: Prbs Seed Per Lane"]			= _PrbsSeedPerLane_;
	nameTrans["hsiox_vrf: Sdram Bus Char"]				= _SdramBus_;
	nameTrans["hsiox_vrf: Per Lane Match Word"]			= _perLaneMatch_;
	nameTrans["hsiox_vrf: Jitter Measure"]				= _JitterMeasure_ ;

	EnabledTests taskSelect;
	nameTrans_type::const_iterator it = nameTrans.find(taskName);
	if (it != nameTrans.end())
	{
		taskSelect = it->second;
	}
	else
	{
		cout << taskName << " is not found in nameTrans table" << endl ;
		return CCV_NOT_RUN;
	}

	basicPatParams basicParams ;
	LoadAllParams(basicParams);
	
	basicParams.enabledTest = taskSelect;
	dcvData.userStructTestToolParams = &basicParams ; 
	//Create instance of task
	patLoadTestCases pat(&dcvData, testPins, basicParams);
	//Run task
	return DcvTask::convertStatus(pat.runDcvTask());
}
