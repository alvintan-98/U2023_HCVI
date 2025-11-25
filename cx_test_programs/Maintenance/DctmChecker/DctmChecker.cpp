
// =========================================================================
// Dctm Checker Tests Program file
// ========================================================================= 

////////////////////////////////////////////////////////////

#include "SetDcvDlog.h"         // For setDcvDlogPntrs
#include "TestIDRegistry.h"
#include "dctm_ck.h"
#include "DcvPmu.h"

#ifdef OLD_DEBUG
#define new DEBUG_NEW
#endif

bool g_sysPhx = false;  

// prototypes
CCV_STATE CheckerExecute( );
CCV_STATE DutIoExecute( );

static bool      g_passFlag = false;
static bool g_disableFurtherTests = false;
static int  g_slot = -1;

static int GetSlotNumber()
{
	return g_slot;
}

extern "C" TESTAPP_API void InitializeSystem(StiDeviceTestObject* testExecutive)
{
		const DcvPmu::PmuInfo *pmu_info;

	for (int i = 0 ; i < OEM_TOTAL_SLOTS ; i++)
	{
		if (dctm->IsDctm(i))
		{
		      g_slot=i; // initialize g_slot to the first available slot.
		      break;
		}
	}

	if (g_pmu != NULL)
	{
		if (g_pmu->init(g_slot) == true)
		{
			pmu_info = g_pmu->get_pmu_info();
			g_sysPhx = (pmu_info->pmu_type == DcvPmu::PHX_THCTL) ? true : false;
		}
	}
	testExec = testExecutive;
	tester = new StiTesterApi(*testExec, *sba);
}

extern "C" TESTAPP_API void InitializeTest() 
{
	setDcvDlogPntrs(localRegistry);
	DcvLoadboardInterface::Initialize();
	//loadQfviCalTestsParameters();
}

extern "C" TESTAPP_API void SetupCheckCalVerify(int slot, VERIFY_TYPE /*type*/) 
{
	g_slot = slot;
}

extern "C" TESTAPP_API CCV_STATE EndTest() 
{
	//int slot = GetSlotNumber();
	//return CCV_PASSED; //  QfviCalVrfFinalize(slot);
	return (g_passFlag) ? CCV_PASSED : CCV_FAILED;
}

extern "C" TESTAPP_API void UnLoadTest() 
{   // Executed when this Program is unloaded.
	delete tester;
}

//------------------------------------
// DCTM Checker and DutIO
//------------------------------------
extern "C" TESTAPP_API CCV_STATE DctmCheckerFunction() 
{

	CCV_STATE testState = CheckerExecute( );
	if(testState == CCV_FAILED)
	{
		g_disableFurtherTests = true;
		//return CCV_ABORTED;
		g_passFlag = false;
	}else
	{
		g_passFlag = true;
	}
	return testState;
}

extern "C" TESTAPP_API CCV_STATE DctmDutIoFunction()
{
	if(g_disableFurtherTests){
		return CCV_NOT_RUN;
	}

	CCV_STATE testState = DutIoExecute( );  // charparams dictate executing just the DutIoTests
	if(testState == CCV_FAILED)
	{
		//g_disableFurtherTests = true;
		g_passFlag = false;
		//return CCV_ABORTED;
	} else {
		g_passFlag = false;
	}
	return testState;
}


//------------------------------------------------------------------------------
// port of dctm_ck_method.cxx
//------------------------------------------------------------------------------
CCV_STATE CheckerExecute( )
{
    bool rtnBool   =   false;                   
   
    dctm_ck* pdctmChecker   =   new dctm_ck(); 

    if( tester->GParmExists("SlotNum_0_ALL_or_N") ) pdctmChecker->UserSelected_SlotNums                                                              =  tester->GetGParmInt("SlotNum_0_ALL_or_N");
    if( tester->GParmExists("ChannelNum_0_All_or_1_to_4") ) pdctmChecker->UserSelected_ChannelNums                                                   =  tester->GetGParmInt("ChannelNum_0_All_or_1_to_4");
    if( tester->GParmExists("RangeNum_0_All_or_1_to_N") ) pdctmChecker->UserSelected_RangeNums                                                       =  tester->GetGParmInt("RangeNum_0_All_or_1_to_N");
    if( tester->GParmExists("SingleStepMode") ) pdctmChecker->UserSelected_SingleStepMode                                                             =  tester->GetGParmBool("SingleStepMode");
    if( tester->GParmExists("BreakInTestNum") ) pdctmChecker->UserSelected_BreakInTestNum                                                             =  tester->GetGParmInt("BreakInTestNum");
    pdctmChecker->BoardBaseLineNum                                                                                                                    =  0;

    if( tester->GParmExists("Enable_AllTests") ) pdctmChecker->UserSelected_Enable_AllTests                                                           =  tester->GetGParmBool("Enable_AllTests");
    if( tester->GParmExists("Enable_All_DCTests") ) pdctmChecker->UserSelected_Enable_All_DCTests                                                     =  tester->GetGParmBool("Enable_All_DCTests");
    if( tester->GParmExists("Enable_All_ACTests") ) pdctmChecker->UserSelected_Enable_All_ACTests                                                     =  tester->GetGParmBool("Enable_All_ACTests");
    if( tester->GParmExists("Enable_Alive_Temperature") ) pdctmChecker->UserSelected_Enable_Alive_Temperature                                         =  tester->GetGParmBool("Enable_Alive_Temperature");
    if( tester->GParmExists("Enable_Alive_Registers") ) pdctmChecker->UserSelected_Enable_Alive_Registers                                             =  tester->GetGParmBool("Enable_Alive_Registers");
    if( tester->GParmExists("Enable_Alive_Memory") ) pdctmChecker->UserSelected_Enable_Alive_Memory                                                   =  tester->GetGParmBool("Enable_Alive_Memory");
    if( tester->GParmExists("Enable_Alive_InternalVoltages") ) pdctmChecker->UserSelected_Enable_Alive_InternalVoltages                               =  tester->GetGParmBool("Enable_Alive_InternalVoltages");
    if( tester->GParmExists("Enable_Alive_CratePowerVoltages") ) pdctmChecker->UserSelected_Enable_Alive_CratePowerVoltages                           =  tester->GetGParmBool("Enable_Alive_CratePowerVoltages");
    if( tester->GParmExists("Enable_Ranges_DCSourceCoarseDac") ) pdctmChecker->UserSelected_Enable_Ranges_DCSourceCoarseDac                           =  tester->GetGParmBool("Enable_Ranges_DCSourceCoarseDac");
    if( tester->GParmExists("Enable_Ranges_DCSourceFineDac") ) pdctmChecker->UserSelected_Enable_Ranges_DCSourceFineDac                               =  tester->GetGParmBool("Enable_Ranges_DCSourceFineDac");
    if( tester->GParmExists("Enable_Ranges_DCSourceCommonModeDac") ) pdctmChecker->UserSelected_Enable_Ranges_DCSourceCommonModeDac                   =  tester->GetGParmBool("Enable_Ranges_DCSourceCommonModeDac");
    if( tester->GParmExists("Enable_Ranges_DCSourcePsuedoDiffOutput") ) pdctmChecker->UserSelected_Enable_Ranges_DCSourcePsuedoDiffOutput             =  tester->GetGParmBool("Enable_Ranges_DCSourcePsuedoDiffOutput");
    if( tester->GParmExists("Enable_Ranges_DCSourceFullDiffOutput") ) pdctmChecker->UserSelected_Enable_Ranges_DCSourceFullDiffOutput                 =  tester->GetGParmBool("Enable_Ranges_DCSourceFullDiffOutput");
    if( tester->GParmExists("Enable_Differential_DCSourceCMRRDac") ) pdctmChecker->UserSelected_Enable_Differential_DCSourceCMRRDac                   =  tester->GetGParmBool("Enable_Differential_DCSourceCMRRDac");
    if( tester->GParmExists("Enable_Differential_DCSourceDigitalRamp") ) pdctmChecker->UserSelected_Enable_Differential_DCSourceDigitalRamp           =  tester->GetGParmBool("Enable_Differential_DCSourceDigitalRamp");
    if( tester->GParmExists("Enable_Differential_DCSourceTrigger") ) pdctmChecker->UserSelected_Enable_Differential_DCSourceTrigger                   =  tester->GetGParmBool("Enable_Differential_DCSourceTrigger");
    if( tester->GParmExists("Enable_Differential_DCSourceNoise") ) pdctmChecker->UserSelected_Enable_Differential_DCSourceNoise                       =  tester->GetGParmBool("Enable_Differential_DCSourceNoise");
    if( tester->GParmExists("Enable_Differential_DCSourceSlewRateSettling") ) pdctmChecker->UserSelected_Enable_Differential_DCSourceSlewRateSettling =  tester->GetGParmBool("Enable_Differential_DCSourceSlewRateSettling");
    if( tester->GParmExists("Enable_Differential_DCSourceBuckRefDac") ) pdctmChecker->UserSelected_Enable_Differential_DCSourceBuckRefDac             =  tester->GetGParmBool("Enable_Differential_DCSourceBuckRefDac");
    if( tester->GParmExists("Enable_Differential_DCSourceCurrentClamps") ) pdctmChecker->UserSelected_Enable_Differential_DCSourceCurrentClamps       =  tester->GetGParmBool("Enable_Differential_DCSourceCurrentClamps");
    if( tester->GParmExists("Enable_Differential_DCMeasureCMRR") ) pdctmChecker->UserSelected_Enable_Differential_DCMeasureCMRR                       =  tester->GetGParmBool("Enable_Differential_DCMeasureCMRR");
    if( tester->GParmExists("Enable_Differential_DCMeasureFilters") ) pdctmChecker->UserSelected_Enable_Differential_DCMeasureFilters                 =  tester->GetGParmBool("Enable_Differential_DCMeasureFilters");
    if( tester->GParmExists("Enable_Differential_DCMeasureTrigger") ) pdctmChecker->UserSelected_Enable_Differential_DCMeasureTrigger                 =  tester->GetGParmBool("Enable_Differential_DCMeasureTrigger");
    if( tester->GParmExists("Enable_Differential_DCMeasureClampedInputs") ) pdctmChecker->UserSelected_Enable_Differential_DCMeasureClampedInputs     =  tester->GetGParmBool("Enable_Differential_DCMeasureClampedInputs");
    if( tester->GParmExists("Enable_Differential_DCMeasureLinearity") ) pdctmChecker->UserSelected_Enable_Differential_DCMeasureLinearity             =  tester->GetGParmBool("Enable_Differential_DCMeasureLinearity");
    if( tester->GParmExists("Enable_Differential_DCMeasureNoise") ) pdctmChecker->UserSelected_Enable_Differential_DCMeasureNoise                     =  tester->GetGParmBool("Enable_Differential_DCMeasureNoise");
    if( tester->GParmExists("Enable_Differential_DCMeasureRanges") ) pdctmChecker->UserSelected_Enable_Differential_DCMeasureRanges                   =  tester->GetGParmBool("Enable_Differential_DCMeasureRanges");
    if( tester->GParmExists("Enable_DCPaths_BackplaneRelayConnections") ) pdctmChecker->UserSelected_Enable_DCPaths_BackplaneRelayConnections         =  tester->GetGParmBool("Enable_DCPaths_BackplaneRelayConnections");
    if( tester->GParmExists("Enable_DCPaths_CalBusRelayConnections") ) pdctmChecker->UserSelected_Enable_DCPaths_CalBusRelayConnections               =  tester->GetGParmBool("Enable_DCPaths_CalBusRelayConnections");
    if( tester->GParmExists("Enable_DCPaths_AnalogBusRelayConnections") ) pdctmChecker->UserSelected_Enable_DCPaths_AnalogBusRelayConnections         =  tester->GetGParmBool("Enable_DCPaths_AnalogBusRelayConnections");
    if( tester->GParmExists("Enable_DCPaths_OnboardRelayConnections") ) pdctmChecker->UserSelected_Enable_DCPaths_OnboardRelayConnections             =  tester->GetGParmBool("Enable_DCPaths_OnboardRelayConnections");
    if( tester->GParmExists("Enable_DCPaths_CrossChannelRelayConnections") ) pdctmChecker->UserSelected_Enable_DCPaths_CrossChannelRelayConnections   =  tester->GetGParmBool("Enable_DCPaths_CrossChannelRelayConnections");

    if( tester->GParmExists("Enable_Paths_DUTIO") ) pdctmChecker->UserSelected_Enable_Paths_DUTIO                                                     =  false;

    if( tester->GParmExists("Enable_DCPresent_HP3458A") ) pdctmChecker->UserSelected_Enable_DCPresent_HP3458A                                         =  tester->GetGParmBool("Enable_DCPresent_HP3458A");
    if( tester->GParmExists("Enable_DCPresent_MeterCable") ) pdctmChecker->UserSelected_Enable_DCPresent_MeterCable                                   =  tester->GetGParmBool("Enable_DCPresent_MeterCable");
    if( tester->GParmExists("FactoryTestMode") ) pdctmChecker->UserSelected_FactoryTestMode                                                           =  tester->GetGParmBool("FactoryTestMode");

    pdctmChecker->UseTestTool = false;

    if( tester->GParmExists("EnableLowFrequencyNoiseTest") ) pdctmChecker->EnableLowFrequencyNoiseTest                                                =  tester->GetGParmBool("EnableLowFrequencyNoiseTest");
    if( tester->GParmExists("EnableNoisePlots") ) pdctmChecker->EnableNoisePlots                                                                      =  tester->GetGParmBool("EnableNoisePlots");
    if( tester->GParmExists("Plot_AC_Meter_Ranges") ) pdctmChecker->Plot_AC_Meter_Ranges                                                              =  tester->GetGParmBool("Plot_AC_Meter_Ranges");
    if( tester->GParmExists("Plot_AC_Meter_AlternateClocking") ) pdctmChecker->Plot_AC_Meter_AlternateClocking                                        =  tester->GetGParmBool("Plot_AC_Meter_AlternateClocking");
    if( tester->GParmExists("Plot_AC_Meter_SyncBus") ) pdctmChecker->Plot_AC_Meter_SyncBus                                                            =  tester->GetGParmBool("Plot_AC_Meter_SyncBus");
    if( tester->GParmExists("Plot_AC_Meter_LowPassFilter") ) pdctmChecker->Plot_AC_Meter_LowPassFilter                                                =  tester->GetGParmBool("Plot_AC_Meter_LowPassFilter");
    if( tester->GParmExists("Plot_AC_Meter_Spectrum") ) pdctmChecker->Plot_AC_Meter_Spectrum                                                          =  tester->GetGParmBool("Plot_AC_Meter_Spectrum");
    if( tester->GParmExists("Plot_AC_Meter_InputMode") ) pdctmChecker->Plot_AC_Meter_InputMode                                                        =  tester->GetGParmBool("Plot_AC_Meter_InputMode");
    if( tester->GParmExists("Plot_AC_SourceRangesSineDAC") ) pdctmChecker->Plot_AC_SourceRangesSineDAC                                                =  tester->GetGParmBool("Plot_AC_SourceRangesSineDAC");
    if( tester->GParmExists("Plot_AC_SourceRangesCorrectionDAC") ) pdctmChecker->Plot_AC_SourceRangesCorrectionDAC                                    =  tester->GetGParmBool("Plot_AC_SourceRangesCorrectionDAC");
    if( tester->GParmExists("Plot_AC_SourceHarmonicCorrection") ) pdctmChecker->Plot_AC_SourceHarmonicCorrection                                      =  tester->GetGParmBool("Plot_AC_SourceHarmonicCorrection");
    if( tester->GParmExists("Plot_AC_SourceNotchFilterFFT") ) pdctmChecker->Plot_AC_SourceNotchFilterFFT                                              =  tester->GetGParmBool("Plot_AC_SourceNotchFilterFFT");
    if( tester->GParmExists("Plot_AC_SourceNotchFilterFreqResponse") ) pdctmChecker->Plot_AC_SourceNotchFilterFreqResponse                            =  tester->GetGParmBool("Plot_AC_SourceNotchFilterFreqResponse");
    if( tester->GParmExists("Plot_AC_LoopBack_NullMode") ) pdctmChecker->Plot_AC_LoopBack_NullMode                                                    =  tester->GetGParmBool("Plot_AC_LoopBack_NullMode");
    if( tester->GParmExists("Plot_AC_LoopBack_Spectrum") ) pdctmChecker->Plot_AC_LoopBack_Spectrum                                                    =  tester->GetGParmBool("Plot_AC_LoopBack_Spectrum");
    if( tester->GParmExists("Plot_AC_Source_LowPassFilterFreqResponse") ) pdctmChecker->Plot_AC_Source_LowPassFilterFreqResponse                      =  tester->GetGParmBool("Plot_AC_Source_LowPassFilterFreqResponse");
    if( tester->GParmExists("Parameter_SimDataAvailable") ) pdctmChecker->Parameter_SimDataAvailable                                                  =  tester->GetGParmBool("Parameter_SimDataAvailable");
    if( tester->GParmExists("DumpTestNameListToDataView") ) pdctmChecker->DumpTestNameListToDataView                                                  =  tester->GetGParmBool("DumpTestNameListToDataView");

    if( tester->GParmExists("Enable_ACMeter_Ranges") ) pdctmChecker->UserSelected_Enable_ACMeter_Ranges                                               =  tester->GetGParmBool("Enable_ACMeter_Ranges");
    if( tester->GParmExists("Enable_ACMeter_InputImpedance") ) pdctmChecker->UserSelected_Enable_ACMeter_InputImpedance                               =  tester->GetGParmBool("Enable_ACMeter_InputImpedance");
    if( tester->GParmExists("Enable_ACMeter_AlternateClocking") ) pdctmChecker->UserSelected_Enable_ACMeter_AlternateClocking                         =  tester->GetGParmBool("Enable_ACMeter_AlternateClocking");
    if( tester->GParmExists("Enable_ACMeter_SyncBus") ) pdctmChecker->UserSelected_Enable_ACMeter_SyncBus                                             =  tester->GetGParmBool("Enable_ACMeter_SyncBus");
    if( tester->GParmExists("Enable_ACMeter_LowPassFilter") ) pdctmChecker->UserSelected_Enable_ACMeter_LowPassFilter                                 =  tester->GetGParmBool("Enable_ACMeter_LowPassFilter");
    if( tester->GParmExists("Enable_ACMeter_Spectrum") ) pdctmChecker->UserSelected_Enable_ACMeter_Spectrum                                           =  tester->GetGParmBool("Enable_ACMeter_Spectrum");
    if( tester->GParmExists("Enable_ACMeter_Null_Spectrum") ) pdctmChecker->UserSelected_Enable_ACMeter_Null_Spectrum                                 =  tester->GetGParmBool("Enable_ACMeter_Null_Spectrum");
    if( tester->GParmExists("Enable_ACMeter_CMRR") ) pdctmChecker->UserSelected_Enable_ACMeter_CMRR                                                   =  tester->GetGParmBool("Enable_ACMeter_CMRR");
    if( tester->GParmExists("Enable_ACMeter_InputMode") ) pdctmChecker->UserSelected_Enable_ACMeter_InputMode                                         =  tester->GetGParmBool("Enable_ACMeter_InputMode");
    if( tester->GParmExists("Enable_ACSource_Ranges_SineDAC") ) pdctmChecker->UserSelected_Enable_ACSource_Ranges_SineDAC                             =  tester->GetGParmBool("Enable_ACSource_Ranges_SineDAC");
    if( tester->GParmExists("Enable_ACSource_Ranges_CorrectionDAC") ) pdctmChecker->UserSelected_Enable_ACSource_Ranges_CorrectionDAC                 =  tester->GetGParmBool("Enable_ACSource_Ranges_CorrectionDAC");
    if( tester->GParmExists("Enable_ACSource_Ranges_ComModeDAC") ) pdctmChecker->UserSelected_Enable_ACSource_Ranges_ComModeDAC                       =  tester->GetGParmBool("Enable_ACSource_Ranges_ComModeDAC");
    if( tester->GParmExists("Enable_ACSource_Ranges_ComModeTrimDAC") ) pdctmChecker->UserSelected_Enable_ACSource_Ranges_ComModeTrimDAC               =  tester->GetGParmBool("Enable_ACSource_Ranges_ComModeTrimDAC");
    if( tester->GParmExists("Enable_ACSource_HarmonicCorrection") ) pdctmChecker->UserSelected_Enable_ACSource_HarmonicCorrection                     =  tester->GetGParmBool("Enable_ACSource_HarmonicCorrection");
    if( tester->GParmExists("Enable_ACSource_NotchFilter") ) pdctmChecker->UserSelected_Enable_ACSource_NotchFilter                                   =  tester->GetGParmBool("Enable_ACSource_NotchFilter");
    if( tester->GParmExists("Enable_ACSource_LowPassFilter") ) pdctmChecker->UserSelected_Enable_ACSource_LowPassFilter                               =  tester->GetGParmBool("Enable_ACSource_LowPassFilter");
    if( tester->GParmExists("Enable_ACSource_SyncBus") ) pdctmChecker->UserSelected_Enable_ACSource_SyncBus                                           =  tester->GetGParmBool("Enable_ACSource_SyncBus");
    if( tester->GParmExists("Enable_ACSource_OutputImpedance") ) pdctmChecker->UserSelected_Enable_ACSource_OutputImpedance                           =  tester->GetGParmBool("Enable_ACSource_OutputImpedance");
    if( tester->GParmExists("Enable_ACSource_ShortCircuitCurrent") ) pdctmChecker->UserSelected_Enable_ACSource_ShortCircuitCurrent                   =  tester->GetGParmBool("Enable_ACSource_ShortCircuitCurrent");
    if( tester->GParmExists("Enable_ACPaths_ShuntRelayConnections") ) pdctmChecker->UserSelected_Enable_ACPaths_ShuntRelayConnections                 =  tester->GetGParmBool("Enable_ACPaths_ShuntRelayConnections");
    if( tester->GParmExists("Enable_ACPaths_AnalogBusRelayConnections") ) pdctmChecker->UserSelected_Enable_ACPaths_AnalogBusRelayConnections         =  tester->GetGParmBool("Enable_ACPaths_AnalogBusRelayConnections");
    if( tester->GParmExists("Enable_ACPaths_NullRelayConnections") ) pdctmChecker->UserSelected_Enable_ACPaths_NullRelayConnections                   =  tester->GetGParmBool("Enable_ACPaths_NullRelayConnections");
    if( tester->GParmExists("Enable_ACLoopBack_SamplingRates") ) pdctmChecker->UserSelected_Enable_ACLoopBack_SamplingRates                           =  tester->GetGParmBool("Enable_ACLoopBack_SamplingRates");
    if( tester->GParmExists("Enable_ACLoopBack_NullMode") ) pdctmChecker->UserSelected_Enable_ACLoopBack_NullMode                                     =  tester->GetGParmBool("Enable_ACLoopBack_NullMode");
    if( tester->GParmExists("Enable_ACLoopBack_ComModeSource") ) pdctmChecker->UserSelected_Enable_ACLoopBack_ComModeSource                           =  tester->GetGParmBool("Enable_ACLoopBack_ComModeSource");
    if( tester->GParmExists("Enable_ACLoopBack_Spectrum") ) pdctmChecker->UserSelected_Enable_ACLoopBack_Spectrum                                     =  tester->GetGParmBool("Enable_ACLoopBack_Spectrum");
    if( tester->GParmExists("Extend_ACSource_NotchFilter") ) pdctmChecker->Extend_ACSource_NotchFilter                                                =  tester->GetGParmBool("Extend_ACSource_NotchFilter");
    if( tester->GParmExists("Extend_ACLoopBack_Spectrum") ) pdctmChecker->Extend_ACLoopBack_Spectrum                                                  =  tester->GetGParmBool("Extend_ACLoopBack_Spectrum");
    if( tester->GParmExists("Enable_ACInstrument") ) pdctmChecker->Enable_ACInstrument                                                                =  tester->GetGParmBool("Enable_ACInstrument");
    if( tester->GParmExists("DebugACSrcBitMask") ) pdctmChecker->DebugACSrcBitMask                                                                    =  tester->GetGParmInt("DebugACSrcBitMask");
    if( tester->GParmExists("DebugACMsrBitMask") ) pdctmChecker->DebugACMsrBitMask                                                                    =  tester->GetGParmInt("DebugACMsrBitMask");
    if( tester->GParmExists("DebugACLoopBackMask") ) pdctmChecker->DebugACLoopBackMask                                                                =  tester->GetGParmInt("DebugACLoopBackMask");
    if( tester->GParmExists("DebugDCBitMask") ) pdctmChecker->DebugDCBitMask                                                                          =  tester->GetGParmInt("DebugDCBitMask");
    
    if( !g_sysPhx && tester->GParmExists("ConnectionMode_0_ONBOARD_1_SPECIALTY_2_BKPLANE_3_BKPLANEHCLB_4_ABUS") ) pdctmChecker->ConnectionMode        =  tester->GetGParmInt("ConnectionMode_0_ONBOARD_1_SPECIALTY_2_BKPLANE_3_BKPLANEHCLB_4_ABUS");
    else pdctmChecker->ConnectionMode                                                                                                                 = 0; //ONBOARD only on Phoenix
    
	int slot = GetSlotNumber();
    rtnBool = pdctmChecker->Execute( slot );

    delete pdctmChecker;

	 CCV_STATE rtnCCVState = CCV_FAILED;
	 if ( rtnBool)
	 {
		 rtnCCVState = CCV_PASSED;
	 }
	 else
	 {
		 rtnCCVState = CCV_FAILED;
	 }

    return(  rtnCCVState ); 
}


CCV_STATE DutIoExecute( )
{
    bool rtnBool   =   false;                   
  
    dctm_ck* pdctmChecker   =   new dctm_ck(); 

    // Get CharParams and set the public properties ( other properties are initialized to false or 0 )
    if( tester->GParmExists("SlotNum_0_ALL_or_N") ) pdctmChecker->UserSelected_SlotNums                                    =  tester->GetGParmInt("SlotNum_0_ALL_or_N");
    if( tester->GParmExists("ChannelNum_0_All_or_1_to_4") ) pdctmChecker->UserSelected_ChannelNums                         =  tester->GetGParmInt("ChannelNum_0_All_or_1_to_4");
    if( tester->GParmExists("RangeNum_0_All_or_1_to_N") ) pdctmChecker->UserSelected_RangeNums                             =  tester->GetGParmInt("RangeNum_0_All_or_1_to_N");
    if( tester->GParmExists("SingleStepMode") ) pdctmChecker->UserSelected_SingleStepMode                                   =  tester->GetGParmBool("SingleStepMode");
    if( tester->GParmExists("BreakInTestNum") ) pdctmChecker->UserSelected_BreakInTestNum                                   =  tester->GetGParmInt("BreakInTestNum");
    pdctmChecker->BoardBaseLineNum                                                                                          =  0;
    if( tester->GParmExists("Enable_Paths_DUTIO") ) pdctmChecker->UserSelected_Enable_Paths_DUTIO                           =  tester->GetGParmBool("Enable_Paths_DUTIO");
    if( tester->GParmExists("FactoryTestMode") ) pdctmChecker->UserSelected_FactoryTestMode                                 =  tester->GetGParmBool("FactoryTestMode");   
    if( !g_sysPhx && tester->GParmExists("ConnectionMode_0_ONBOARD_1_SPECIALTY_2_BKPLANE_3_BKPLANEHCLB_4_ABUS") ) pdctmChecker->ConnectionMode =  tester->GetGParmInt("ConnectionMode_0_ONBOARD_1_SPECIALTY_2_BKPLANE_3_BKPLANEHCLB_4_ABUS");
    else pdctmChecker->ConnectionMode                                                                                       = 0; //ONBOARD only on Phoenix
	
	int slot = GetSlotNumber();
    rtnBool = pdctmChecker->Execute( slot );

    delete pdctmChecker;

 	return (rtnBool) ? CCV_PASSED : CCV_FAILED;
}
