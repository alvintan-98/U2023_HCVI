
// =========================================================================
// Dctm Calibration and Verification Tests Program file
// ========================================================================= 

////////////////////////////////////////////////////////////

#include "SetDcvDlog.h"         // For setDcvDlogPntrs
#include "TestIDRegistry.h"
#include "dctm_cal.h"
#include "DcvPmu.h"

#ifdef OLD_DEBUG
#define new DEBUG_NEW
#endif

bool g_sysPhx = false;

// prototypes
CCV_STATE CalVrfExecute( );

static bool      g_passFlag = false;
//static bool g_disableFurtherTests = false;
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
}

extern "C" TESTAPP_API void SetupCheckCalVerify(int slot, VERIFY_TYPE /*type*/) 
{
	g_slot = slot;
}

extern "C" TESTAPP_API CCV_STATE EndTest() 
{
	//int slot = GetSlotNumber();
//	return CCV_PASSED; //  QfviCalVrfFinalize(slot);
	return (g_passFlag) ? CCV_PASSED : CCV_FAILED;
}

extern "C" TESTAPP_API void UnLoadTest() 
{   // Executed when this Program is unloaded.
	delete tester;
}

//------------------------------------
// DCTM Cal and Verify
//------------------------------------
extern "C" TESTAPP_API CCV_STATE DctmCalVrfFunction() 
{
	CCV_STATE testState = CalVrfExecute( );
	g_passFlag = (testState != CCV_FAILED);
	return testState;
}

//------------------------------------------------------------------------------
// port of dctm_cal_method.cxx 
//------------------------------------------------------------------------------
CCV_STATE CalVrfExecute( )
{
    bool rtnBool   =   false;                   
  
    dctm_cal* pdctmCalVrf   =   new dctm_cal(); 

    if( tester->GParmExists("SlotNum_0_All_or_1_to_N") ) pdctmCalVrf->UserSelected_SlotNums                                                             =  tester->GetGParmInt("SlotNum_0_All_or_1_to_N");
    if( tester->GParmExists("ChannelNum_0_All_or_1_to_4") ) pdctmCalVrf->UserSelected_ChannelNums                                                       =  tester->GetGParmInt("ChannelNum_0_All_or_1_to_4");
    if( tester->GParmExists("RangeNum_0_All_or_1_to_N") ) pdctmCalVrf->UserSelected_RangeNums                                                           =  tester->GetGParmInt("RangeNum_0_All_or_1_to_N");
    if( tester->GParmExists("SingleStepMode") ) pdctmCalVrf->UserSelected_SingleStepMode                                                                 =  tester->GetGParmBool("SingleStepMode");
    if( tester->GParmExists("BreakInTestNum") ) pdctmCalVrf->UserSelected_BreakInTestNum                                                                 =  tester->GetGParmInt("BreakInTestNum");
    pdctmCalVrf->BoardBaseLineNum                                                                                                                        =  0;
	if( tester->GParmExists("Enable_AllTests") ) pdctmCalVrf->UserSelected_Enable_AllTests                                                               =  tester->GetGParmBool("Enable_AllTests");
    if( tester->GParmExists("Enable_All_DCTests") ) pdctmCalVrf->UserSelected_Enable_All_DCTests                                                         =  tester->GetGParmBool("Enable_All_DCTests");
    if( tester->GParmExists("Enable_All_ACTests") ) pdctmCalVrf->UserSelected_Enable_All_ACTests                                                         =  tester->GetGParmBool("Enable_All_ACTests");
    if( tester->GParmExists("Enable_DC_CMRR_DAC") ) pdctmCalVrf->UserSelected_Enable_DC_CMRR_DAC                                                         =  tester->GetGParmBool("Enable_DC_CMRR_DAC");
    if( tester->GParmExists("Enable_DC_CommonMode") ) pdctmCalVrf->UserSelected_Enable_DC_CommonMode                                                     =  tester->GetGParmBool("Enable_DC_CommonMode");
    if( tester->GParmExists("Enable_DC_Source") ) pdctmCalVrf->UserSelected_Enable_DC_Source                                                             =  tester->GetGParmBool("Enable_DC_Source");
    if( tester->GParmExists("Enable_DC_SourceLinearityDNL2INL") ) pdctmCalVrf->UserSelected_Enable_DC_SourceLinearityDNL2INL                             =  tester->GetGParmBool("Enable_DC_SourceLinearityDNL2INL");
    if( tester->GParmExists("Enable_PWLAdjust") ) pdctmCalVrf->Enable_PWLAdjust                                                                          =  tester->GetGParmBool("Enable_PWLAdjust");
    if( tester->GParmExists("EnableDNL2INLDebugMode") ) pdctmCalVrf->EnableDNL2INLDebugMode                                                              =  tester->GetGParmBool("EnableDNL2INLDebugMode");
    if( tester->GParmExists("Enable_DC_SourceLinearityMC2INL") ) pdctmCalVrf->UserSelected_Enable_DC_SourceLinearityMC2INL                               =  tester->GetGParmBool("Enable_DC_SourceLinearityMC2INL");
    if( tester->GParmExists("Enable_DC_SourceLinearityDVM") ) pdctmCalVrf->UserSelected_Enable_DC_SourceLinearityDVM                                     =  tester->GetGParmBool("Enable_DC_SourceLinearityDVM");
    if( tester->GParmExists("Enable_DC_CommonModeOffsetCalAfterLinearityCal") ) pdctmCalVrf->UserSelected_Enable_DC_CommonModeOffsetCalAfterLinearityCal =  tester->GetGParmBool("Enable_DC_CommonModeOffsetCalAfterLinearityCal");
    if( tester->GParmExists("Enable_DC_SourceOffsetCalAfterLinearityCal") ) pdctmCalVrf->UserSelected_Enable_DC_SourceOffsetCalAfterLinearityCal         =  tester->GetGParmBool("Enable_DC_SourceOffsetCalAfterLinearityCal");
    if( tester->GParmExists("Enable_DC_SourceLinearityCompare") ) pdctmCalVrf->UserSelected_Enable_DC_SourceLinearityCompare                             =  tester->GetGParmBool("Enable_DC_SourceLinearityCompare");
    if( tester->GParmExists("Enable_DC_Meter") ) pdctmCalVrf->UserSelected_Enable_DC_Meter                                                               =  tester->GetGParmBool("Enable_DC_Meter");
    if( tester->GParmExists("Enable_DC_MeterLinearity") ) pdctmCalVrf->UserSelected_Enable_DC_MeterLinearity                                             =  tester->GetGParmBool("Enable_DC_MeterLinearity");
    if( tester->GParmExists("Enable_DC_Meter_DNL") ) pdctmCalVrf->UserSelected_Enable_DC_Meter_DNL                                                       =  tester->GetGParmBool("Enable_DC_Meter_DNL");
    if( tester->GParmExists("Enable_DC_MeterAndSource") ) pdctmCalVrf->UserSelected_Enable_DC_MeterAndSource                                             =  tester->GetGParmBool("Enable_DC_MeterAndSource");
    if( tester->GParmExists("Enable_DC_MeterAndSourceLinearity") ) pdctmCalVrf->UserSelected_Enable_DC_MeterAndSourceLinearity                           =  tester->GetGParmBool("Enable_DC_MeterAndSourceLinearity");

	if( tester->GParmExists("DCSrcDiffMode_0_PSEUDO_1_DIFF") ) pdctmCalVrf->Selected_DCSrcDiffMode                                                      =  tester->GetGParmInt("DCSrcDiffMode_0_PSEUDO_1_DIFF");
    if( tester->GParmExists("FactoryTestMode") ) pdctmCalVrf->UserSelected_FactoryTestMode                                                               =  tester->GetGParmBool("FactoryTestMode");
    pdctmCalVrf->UseTestTool                                                                                                                             =  false;
    if( tester->GParmExists("DumpTestNameListToDataView") ) pdctmCalVrf->DumpTestNameListToDataView                                                      =  tester->GetGParmBool("DumpTestNameListToDataView");
    if( tester->GParmExists("Plot_DC_CommonModeCMRR") ) pdctmCalVrf->Plot_DC_CommonModeCMRR                                                              =  tester->GetGParmBool("Plot_DC_CommonModeCMRR");
    if( tester->GParmExists("Plot_DC_CommonModeMultiPointLinearity") ) pdctmCalVrf->Plot_DC_CommonModeMultiPointLinearity                                =  tester->GetGParmBool("Plot_DC_CommonModeMultiPointLinearity");
    if( tester->GParmExists("Plot_DC_SourceLinearityNoise") ) pdctmCalVrf->Plot_DC_SourceLinearityNoise                                                  =  tester->GetGParmBool("Plot_DC_SourceLinearityNoise");
    if( tester->GParmExists("Plot_DC_SourceMultiPointLinearity") ) pdctmCalVrf->Plot_DC_SourceMultiPointLinearity                                        =  tester->GetGParmBool("Plot_DC_SourceMultiPointLinearity");
    if( tester->GParmExists("Plot_DC_SourceLinearityDN2INL") ) pdctmCalVrf->Plot_DC_SourceLinearityDN2INL                                                =  tester->GetGParmBool("Plot_DC_SourceLinearityDN2INL");
    if( tester->GParmExists("Plot_DC_SourceLinearityMC2INL") ) pdctmCalVrf->Plot_DC_SourceLinearityMC2INL                                                =  tester->GetGParmBool("Plot_DC_SourceLinearityMC2INL");
    if( tester->GParmExists("Plot_DC_SourceLinearityDVM") ) pdctmCalVrf->Plot_DC_SourceLinearityDVM                                                      =  tester->GetGParmBool("Plot_DC_SourceLinearityDVM");
    if( tester->GParmExists("Plot_DC_SourceLinearityCompare") ) pdctmCalVrf->Plot_DC_SourceLinearityCompare                                              =  tester->GetGParmBool("Plot_DC_SourceLinearityCompare");
    if( tester->GParmExists("Plot_DC_SourceLinearityCompareMultiZoom") ) pdctmCalVrf->Plot_DC_SourceLinearityCompareMultiZoom                            =  tester->GetGParmBool("Plot_DC_SourceLinearityCompareMultiZoom");
    if( tester->GParmExists("Plot_DC_SourceLinearityCompareWorstCaseZoom") ) pdctmCalVrf->Plot_DC_SourceLinearityCompareWorstCaseZoom                    =  tester->GetGParmBool("Plot_DC_SourceLinearityCompareWorstCaseZoom");

    if( tester->GParmExists("ProgramMode_0_CAL_1_VERIFY") ) pdctmCalVrf->ProgramMode                                                                    =  tester->GetGParmInt("ProgramMode_0_CAL_1_VERIFY");
    if( !g_sysPhx && tester->GParmExists("ConnectionMode_0_ONBOARD_1_SPECIALTY_2_BKPLANE_3_BKPLANEHCLB_4_ABUS") ) pdctmCalVrf->ConnectionMode            =  tester->GetGParmInt("ConnectionMode_0_ONBOARD_1_SPECIALTY_2_BKPLANE_3_BKPLANEHCLB_4_ABUS");
    else pdctmCalVrf->ConnectionMode                                                                                                                     = 0; //ONBOARD only on Phoenix
    if( tester->GParmExists("DC_SourceLinearityCompareFSNumPoints") ) pdctmCalVrf->DC_SourceLinearityCompareFSNumPoints                                  =  tester->GetGParmInt("DC_SourceLinearityCompareFSNumPoints");
    if( tester->GParmExists("DC_SourceLinearityCompareNumSamples") ) pdctmCalVrf->DC_SourceLinearityCompareNumSamples                                    =  tester->GetGParmInt("DC_SourceLinearityCompareNumSamples");
    if( tester->GParmExists("DC_SourceLinearityCompareNumRamps") ) pdctmCalVrf->DC_SourceLinearityCompareNumRamps                                        =  tester->GetGParmInt("DC_SourceLinearityCompareNumRamps");
    if( tester->GParmExists("DC_SourceLinearityCompareZoomNumPoints") ) pdctmCalVrf->DC_SourceLinearityCompareZoomNumPoints                              =  tester->GetGParmInt("DC_SourceLinearityCompareZoomNumPoints");
    if( tester->GParmExists("CommonModeNumRamps") ) pdctmCalVrf->CommonModeNumRamps                                                                      =  tester->GetGParmInt("CommonModeNumRamps");
    if( tester->GParmExists("NPLCMultiplier") ) pdctmCalVrf->NPLCMultiplier                                                                              =  tester->GetGParmFloat("NPLCMultiplier");
    if( tester->GParmExists("Enable_DCMeterAndSourceLinearityExtendedTests") ) pdctmCalVrf->EnableDCMeterAndSourceLinearityExtendedTests                 =  tester->GetGParmBool("Enable_DCMeterAndSourceLinearityExtendedTests");
    if( tester->GParmExists("Enable_ExtraDCSourceMultipointLinearity") ) pdctmCalVrf->Enable_ExtraDCSourceMultipointLinearity                            =  tester->GetGParmBool("Enable_ExtraDCSourceMultipointLinearity");
    if( tester->GParmExists("ExtraDCSourceMultipointLinearitySegment") ) pdctmCalVrf->ExtraDCSourceMultipointLinearitySegment                            =  tester->GetGParmInt("ExtraDCSourceMultipointLinearitySegment");
    if( tester->GParmExists("DCSourceMultipointLinearityFSNumPoints") ) pdctmCalVrf->DCSourceMultipointLinearityFSNumPoints                              =  tester->GetGParmInt("DCSourceMultipointLinearityFSNumPoints");
    pdctmCalVrf->DctmBoardSerialNumber                                                                                                                   =  0;
    if( tester->GParmExists("DCSourceNoiseSettlingSec") ) pdctmCalVrf->DCSourceNoiseSettlingSec                                                          =  tester->GetGParmFloat("DCSourceNoiseSettlingSec");
    if( tester->GParmExists("DCSourceNoiseRangeV") ) pdctmCalVrf->DCSourceNoiseRangeV                                                                    =  tester->GetGParmInt("DCSourceNoiseRangeV");
    if( tester->GParmExists("DCSourceNoiseNumReadingsPerStep") ) pdctmCalVrf->DCSourceNoiseNumReadingsPerStep                                            =  tester->GetGParmInt("DCSourceNoiseNumReadingsPerStep");
    if( tester->GParmExists("DCSourceNoiseNumStepsAveraged") ) pdctmCalVrf->DCSourceNoiseNumStepsAveraged                                                =  tester->GetGParmInt("DCSourceNoiseNumStepsAveraged");
    if( tester->GParmExists("TRMDCalServoSetPoint") ) pdctmCalVrf->TRMDCalServoSetPoint                                                                  =  tester->GetGParmFloat("TRMDCalServoSetPoint");
    if( tester->GParmExists("EnableTRMDServoCal") ) pdctmCalVrf->EnableTRMDServoCal                                                                      =  tester->GetGParmBool("EnableTRMDServoCal");
    if( tester->GParmExists("Use30DayLimits") ) pdctmCalVrf->Use30DayLimits                                                                              =  tester->GetGParmBool("Use30DayLimits");

	if( tester->GParmExists("Enable_ACMeter_Amplitude") ) pdctmCalVrf->UserSelected_Enable_ACMeter_Amplitude                                             =  tester->GetGParmBool("Enable_ACMeter_Amplitude");
    if( tester->GParmExists("Enable_ACNullMeter_Amplitude") ) pdctmCalVrf->UserSelected_Enable_ACNullMeter_Amplitude                                     =  tester->GetGParmBool("Enable_ACNullMeter_Amplitude");
    if( tester->GParmExists("Enable_ACSource_CMRR") ) pdctmCalVrf->UserSelected_Enable_ACSource_CMRR                                                     =  tester->GetGParmBool("Enable_ACSource_CMRR");
    if( tester->GParmExists("Enable_ACSource_ComModeDAC") ) pdctmCalVrf->UserSelected_Enable_ACSource_ComModeDAC                                         =  tester->GetGParmBool("Enable_ACSource_ComModeDAC");
    if( tester->GParmExists("Enable_ACSource_DiffOffset") ) pdctmCalVrf->UserSelected_Enable_ACSource_DiffOffset                                         =  tester->GetGParmBool("Enable_ACSource_DiffOffset");
    if( tester->GParmExists("Enable_ACSource_MainDACAmplitude") ) pdctmCalVrf->UserSelected_Enable_ACSource_MainDACAmplitude                             =  tester->GetGParmBool("Enable_ACSource_MainDACAmplitude");
    if( tester->GParmExists("Enable_ACSource_HarmonicDACAmplitude") ) pdctmCalVrf->UserSelected_Enable_ACSource_HarmonicDACAmplitude                     =  tester->GetGParmBool("Enable_ACSource_HarmonicDACAmplitude");
    if( tester->GParmExists("Enable_ACSource_NotchFilter") ) pdctmCalVrf->UserSelected_Enable_ACSource_NotchFilter                                       =  tester->GetGParmBool("Enable_ACSource_NotchFilter");
    if( tester->GParmExists("Enable_ACSource_Harmonics") ) pdctmCalVrf->UserSelected_Enable_ACSource_Harmonics                                           =  tester->GetGParmBool("Enable_ACSource_Harmonics");
    if( tester->GParmExists("Enable_ACMeter_Spectrum") ) pdctmCalVrf->UserSelected_Enable_ACMeter_Spectrum                                               =  tester->GetGParmBool("Enable_ACMeter_Spectrum");
    if( tester->GParmExists("Enable_ACNullMeter_Spectrum") ) pdctmCalVrf->UserSelected_Enable_ACNullMeter_Spectrum                                       =  tester->GetGParmBool("Enable_ACNullMeter_Spectrum");
    if( tester->GParmExists("Enable_ACSource_Spectrum") ) pdctmCalVrf->UserSelected_Enable_ACSource_Spectrum                                             =  tester->GetGParmBool("Enable_ACSource_Spectrum");
    if( tester->GParmExists("Enable_ACSource_DiffAmplitudeImbalance") ) pdctmCalVrf->UserSelected_Enable_ACSource_DiffAmplitudeImbalance                 =  tester->GetGParmBool("Enable_ACSource_DiffAmplitudeImbalance");
    if( tester->GParmExists("Enable_AWeight_THD_ACSource_Spectrum") ) pdctmCalVrf->Enable_AWeight_THD_ACSource_Spectrum                                  =  tester->GetGParmBool("Enable_AWeight_THD_ACSource_Spectrum");
    if( tester->GParmExists("Enable_AWeight_SNR_ACSource_Spectrum") ) pdctmCalVrf->Enable_AWeight_SNR_ACSource_Spectrum                                  =  tester->GetGParmBool("Enable_AWeight_SNR_ACSource_Spectrum");
    if( tester->GParmExists("Enable_AWeight_SINAD_ACSource_Spectrum") ) pdctmCalVrf->Enable_AWeight_SINAD_ACSource_Spectrum                              =  tester->GParmExists("Enable_AWeight_SINAD_ACSource_Spectrum");
    if( tester->GParmExists("Enable_Nyquist_SNR_ACSource_Spectrum") ) pdctmCalVrf->Enable_Nyquist_SNR_ACSource_Spectrum                                  =  tester->GetGParmBool("Enable_Nyquist_SNR_ACSource_Spectrum");
    if( tester->GParmExists("Enable_Nyquist_SINAD_ACSource_Spectrum") ) pdctmCalVrf->Enable_Nyquist_SINAD_ACSource_Spectrum                              =  tester->GetGParmBool("Enable_Nyquist_SINAD_ACSource_Spectrum");
    if( tester->GParmExists("Enable_Include_Skirt_ACSource_Spectrum") ) pdctmCalVrf->Enable_Include_Skirt_ACSource_Spectrum                              =  tester->GetGParmBool("Enable_Include_Skirt_ACSource_Spectrum");
    if( tester->GParmExists("Enable_1MHz_MsrClock_ACSource_Spectrum") ) pdctmCalVrf->Enable_1MHz_MsrClock_ACSource_Spectrum                              =  tester->GetGParmBool("Enable_1MHz_MsrClock_ACSource_Spectrum");
    if( tester->GParmExists("Enable_FFT_Average_ACSource_Spectrum") ) pdctmCalVrf->Enable_FFT_Average_ACSource_Spectrum                                  =  tester->GetGParmBool("Enable_FFT_Average_ACSource_Spectrum");

    if( tester->GParmExists("Enable_ACInstrument") ) pdctmCalVrf->Enable_ACInstrument                                                                    =  tester->GetGParmBool("Enable_ACInstrument");
    if( tester->GParmExists("FreqNum") ) pdctmCalVrf->Selected_FreqNum                                                                                   =  tester->GetGParmInt("FreqNum");
    if( tester->GParmExists("ConnNum") ) pdctmCalVrf->Selected_ConnNum                                                                                   =  tester->GetGParmInt("ConnNum");
    if( tester->GParmExists("ConfigNum") ) pdctmCalVrf->Selected_ConfigNum                                                                               =  tester->GetGParmInt("ConfigNum");
    if( tester->GParmExists("NotchNum") ) pdctmCalVrf->Selected_NotchNum                                                                                 =  tester->GetGParmInt("NotchNum");
    if( tester->GParmExists("DirectionNum") ) pdctmCalVrf->Selected_DirectionNum                                                                         =  tester->GetGParmInt("DirectionNum");
    if( tester->GParmExists("AmplNum") ) pdctmCalVrf->Selected_AmplNum                                                                                   =  tester->GetGParmInt("AmplNum");
    if( tester->GParmExists("FilterNum") ) pdctmCalVrf->Selected_FilterNum                                                                               =  tester->GetGParmInt("FilterNum");
    if( tester->GParmExists("DebugACSrcBitMask") ) pdctmCalVrf->DebugACSrcBitMask                                                                        =  tester->GetGParmInt("DebugACSrcBitMask");
    if( tester->GParmExists("DebugACMsrBitMask") ) pdctmCalVrf->DebugACMsrBitMask                                                                        =  tester->GetGParmInt("DebugACMsrBitMask");
    if( tester->GParmExists("DebugACInstrumentBitMask") ) pdctmCalVrf->DebugACInstrumentBitMask                                                          =  tester->GetGParmInt("DebugACInstrumentBitMask");
    if( tester->GParmExists("DebugDCBitMask") ) pdctmCalVrf->DebugDCBitMask                                                                              =  tester->GetGParmInt("DebugDCBitMask");
    if( tester->GParmExists("DUT_SlotNum") ) pdctmCalVrf->UserSelected_DUT_SlotNum                                                                       =  tester->GetGParmInt("DUT_SlotNum");
    if( tester->GParmExists("DUT_ChanNum") ) pdctmCalVrf->UserSelected_DUT_ChanNum                                                                       =  tester->GetGParmInt("DUT_ChanNum");
    if( tester->GParmExists("PlotAndReport_ACMeter_Amplitude") ) pdctmCalVrf->PlotAndReport_ACMeter_Amplitude                                            =  tester->GetGParmBool("PlotAndReport_ACMeter_Amplitude");
    if( tester->GParmExists("PlotAndReport_ACNullMeter_Amplitude") ) pdctmCalVrf->PlotAndReport_ACNullMeter_Amplitude                                    =  tester->GetGParmBool("PlotAndReport_ACNullMeter_Amplitude");
    if( tester->GParmExists("PlotAndReport_ACSource_DiffAmplitudeImbalance") ) pdctmCalVrf->PlotAndReport_ACSource_DiffAmplitudeImbalance                =  tester->GetGParmBool("PlotAndReport_ACSource_DiffAmplitudeImbalance");
    if( tester->GParmExists("PlotAndReport_ACSource_ComModeDAC") ) pdctmCalVrf->PlotAndReport_ACSource_ComModeDAC                                        =  tester->GetGParmBool("PlotAndReport_ACSource_ComModeDAC");
    if( tester->GParmExists("PlotAndReport_ACSource_MainDACAmplitude") ) pdctmCalVrf->PlotAndReport_ACSource_MainDACAmplitude                            =  tester->GetGParmBool("PlotAndReport_ACSource_MainDACAmplitude");
    if( tester->GParmExists("PlotAndReport_ACSource_HarmonicDACAmplitude") ) pdctmCalVrf->PlotAndReport_ACSource_HarmonicDACAmplitude                    =  tester->GetGParmBool("PlotAndReport_ACSource_HarmonicDACAmplitude");
    if( tester->GParmExists("PlotAndReport_ACSource_DiffOffset") ) pdctmCalVrf->PlotAndReport_ACSource_DiffOffset                                        =  tester->GetGParmBool("PlotAndReport_ACSource_DiffOffset");
    if( tester->GParmExists("PlotAndReport_ACSource_NotchFilter") ) pdctmCalVrf->PlotAndReport_ACSource_NotchFilter                                      =  tester->GetGParmBool("PlotAndReport_ACSource_NotchFilter");
    if( tester->GParmExists("PlotAndReport_ACSource_Harmonics") ) pdctmCalVrf->PlotAndReport_ACSource_Harmonics                                          =  tester->GetGParmBool("PlotAndReport_ACSource_Harmonics");
    if( tester->GParmExists("PlotAndReport_ACMeter_Spectrum") ) pdctmCalVrf->PlotAndReport_ACMeter_Spectrum                                              =  tester->GetGParmBool("PlotAndReport_ACMeter_Spectrum");
    if( tester->GParmExists("PlotAndReport_ACNullMeter_Spectrum") ) pdctmCalVrf->PlotAndReport_ACNullMeter_Spectrum                                      =  tester->GetGParmBool("PlotAndReport_ACNullMeter_Spectrum");
    if( tester->GParmExists("PlotAndReport_ACSource_Spectrum") ) pdctmCalVrf->PlotAndReport_ACSource_Spectrum                                            =  tester->GetGParmBool("PlotAndReport_ACSource_Spectrum");
    if( tester->GParmExists("PlotAndReport_ACSource_CMRR") ) pdctmCalVrf->PlotAndReport_ACSource_CMRR                                                    =  tester->GetGParmBool("PlotAndReport_ACSource_CMRR");
    if( tester->GParmExists("PlotAndReport_Plot") ) pdctmCalVrf->PlotAndReport_Plot                                                                      =  tester->GetGParmBool("PlotAndReport_Plot");
    if( tester->GParmExists("PlotAndReport_Report") ) pdctmCalVrf->PlotAndReport_Report                                                                  =  tester->GetGParmBool("PlotAndReport_Report");
    if( tester->GParmExists("PlotAndReport_Verbose") ) pdctmCalVrf->PlotAndReport_Verbose                                                                =  tester->GetGParmBool("PlotAndReport_Verbose");



	int slot = GetSlotNumber();
    rtnBool = pdctmCalVrf->Execute( slot );

	// delete newed objects
    delete pdctmCalVrf;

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

