
//-----------------------------------------------------------------------------
//
//  Module : dctm_ck.cxx
//  Purpose: Main Source file for dctm_ck class
//
//-----------------------------------------------------------------------------

// IMPORT LIBRARIES ************************************************************

#include "system/diag/SYSTEMDiag.h"
#include "DctmDutIOTest.h"  // Contains implementation of Dut IO test
#include "dctm_ck.h"  
#include "DvmChannelCard.cpp"    
#include "DCTM_ds1621.cpp"
#include "DcvPmu.h"
#include "DcvMeter.h"
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/manager/TesterBusIf.h"
#include "libdiags/phx_DcvUtil/phx_digitalUtils.h"              // for Phx_digitalUtils

// bool Dctmck_DutIO_Present_HP3458A(UINT SLOT);
// bool Dctmck_DutIO_Present_DUT_MeterCable(UINT SLOT, LB_TYPE currentLB, bool isLBPresent);
// bool Dctmck_DutIO_Present_DCTM_MeterCable(UINT SLOT, LB_TYPE currentLB, bool isLBPresent);
// bool Dctmck_DutIO_Paths_Test(UINT SLOT, UINT CHAN, LB_TYPE currentLB);
// bool DCTMXck_DutIO_Paths_Test(UINT SLOT, UINT CHAN, LB_TYPE currentLB);
//extern bool DelayValidation(int SLOT);
//extern bool BusyValidation(int SLOT);
//extern bool ErrorValidation(int SLOT); 
//extern bool IsDvmChannelCardInstalled();

using namespace LTXC;
using namespace DCV;
extern bool g_sysPhx;
using UTL::SYSTEMDIAG;

// Large Arrays
double gs_testArray[65536];


// EXTERNAL VARIABLES ************************************************************

extern iDctm idctm;
//extern DCTM_RANGE_INFO DctmACMsrRange[];
//extern DCTM_RANGE_INFO DctmACSrcRange[];
extern double DctmACMsrFrequencyDirect[];
extern double DctmACSrcFrequency[];
//extern DCTM_FILTER_INFO DctmACSrcFilter[];

// Constructor and Destructor
dctm_ck::dctm_ck( void )
{
    METER_BOX_GPIB_ADDR = 24;

    ACMsrRngMaxV[0] = 0.16;  //dummy
    ACMsrRngMaxV[DCTM_AMSR_RANGE_0_16V+1]  = idctm.GetACMsrRangeVoltage(DCTM_AMSR_RANGE_0_16V);
    ACMsrRngMaxV[DCTM_AMSR_RANGE_1_6V+1]   = idctm.GetACMsrRangeVoltage(DCTM_AMSR_RANGE_1_6V); 
    ACMsrRngMaxV[DCTM_AMSR_RANGE_16V+1]    = idctm.GetACMsrRangeVoltage(DCTM_AMSR_RANGE_16V);  

    ACSrcRngMaxV[0] = 1.375; // dummy
    ACSrcRngMaxV[DCTM_ASRC_RANGE_1_375V+1] = idctm.GetACSrcRangeVoltage(DCTM_ASRC_RANGE_1_375V);
    ACSrcRngMaxV[DCTM_ASRC_RANGE_2_75V+1]  = idctm.GetACSrcRangeVoltage(DCTM_ASRC_RANGE_2_75V); 
    ACSrcRngMaxV[DCTM_ASRC_RANGE_5_5V+1]   = idctm.GetACSrcRangeVoltage(DCTM_ASRC_RANGE_5_5V);  
    ACSrcRngMaxV[DCTM_ASRC_RANGE_11V+1]    = idctm.GetACSrcRangeVoltage(DCTM_ASRC_RANGE_11V);   

    // TODO: remove
    ACMsrFreqs[0]  = 1.0e6;
    ACMsrFreqs[1]  = 1.0e6;
    ACMsrFreqs[2]  = 1.0e6;
    ACMsrFreqs[3]  = 1.0e6;
    ACMsrFreqs[4]  = 1.0e6;
    ACMsrFreqs[5]  = 1.0e6;
    ACMsrFreqs[5]  = 1.0e6;

    ACSrcFreqs[DCTM_ASRC_FREQ_DC]     = DctmACSrcFrequency[DCTM_ASRC_FREQ_DC];
    ACSrcFreqs[DCTM_ASRC_FREQ_1KHZ]   = DctmACSrcFrequency[DCTM_ASRC_FREQ_1KHZ];
    ACSrcFreqs[DCTM_ASRC_FREQ_3KHZ]   = DctmACSrcFrequency[DCTM_ASRC_FREQ_3KHZ];
    ACSrcFreqs[DCTM_ASRC_FREQ_7_5KHZ] = DctmACSrcFrequency[DCTM_ASRC_FREQ_7_5KHZ];
    ACSrcFreqs[DCTM_ASRC_FREQ_10KHZ]  = DctmACSrcFrequency[DCTM_ASRC_FREQ_10KHZ];
    ACSrcFreqs[DCTM_ASRC_FREQ_30KHZ]  = DctmACSrcFrequency[DCTM_ASRC_FREQ_30KHZ];
    ACSrcFreqs[DCTM_ASRC_FREQ_75KHZ]  = DctmACSrcFrequency[DCTM_ASRC_FREQ_75KHZ];

    //ACNotchFreqs[DCTM_ASRC_NOTCH_NONE] = 0.0e3;
    //ACNotchFreqs[DCTM_ASRC_NOTCH_BYPASS] = 0.0e3;
    ACNotchFreqs[DCTM_ASRC_NOTCH_1KHZ] =  idctm.GetACSrcFilterFrequency(DCTM_ASRC_NOTCH_1KHZ); 
    ACNotchFreqs[DCTM_ASRC_NOTCH_10KHZ] = idctm.GetACSrcFilterFrequency(DCTM_ASRC_NOTCH_10KHZ);


    // Initialization of Public Properties
    UserSelected_SlotNums                                     = 0;
    UserSelected_ChannelNums                                  = 0;
    UserSelected_RangeNums                                    = 0;         
    UserSelected_SingleStepMode                               = false;
    UserSelected_BreakInTestNum                               = 0;
    BoardBaseLineNum                                          = 0;
    UserSelected_Enable_AllTests                              = false;          
    UserSelected_Enable_All_DCTests                           = false;
    UserSelected_Enable_All_ACTests                           = false;
    UserSelected_Enable_Alive_Temperature                     = false;
    UserSelected_Enable_Alive_Registers                       = false;
    UserSelected_Enable_Alive_Memory                          = false;
    UserSelected_Enable_Alive_InternalVoltages                = false;
    UserSelected_Enable_Alive_CratePowerVoltages              = false;
    UserSelected_Enable_Ranges_DCSourceCoarseDac              = false;
    UserSelected_Enable_Ranges_DCSourceFineDac                = false;
    UserSelected_Enable_Ranges_DCSourceCommonModeDac          = false;
    UserSelected_Enable_Ranges_DCSourcePsuedoDiffOutput       = false;
    UserSelected_Enable_Ranges_DCSourceFullDiffOutput         = false;
    UserSelected_Enable_Differential_DCSourceCMRRDac          = false;
    UserSelected_Enable_Differential_DCSourceDigitalRamp      = false;
    UserSelected_Enable_Differential_DCSourceTrigger          = false;
    UserSelected_Enable_Differential_DCSourceNoise            = false;
    UserSelected_Enable_Differential_DCSourceSlewRateSettling = false;
    UserSelected_Enable_Differential_DCSourceBuckRefDac       = false;
    UserSelected_Enable_Differential_DCSourceCurrentClamps    = false;
    UserSelected_Enable_Differential_DCMeasureCMRR            = false;
    UserSelected_Enable_Differential_DCMeasureFilters         = false;
    UserSelected_Enable_Differential_DCMeasureTrigger         = false;
    UserSelected_Enable_Differential_DCMeasureClampedInputs   = false;
    UserSelected_Enable_Differential_DCMeasureLinearity       = false;
    UserSelected_Enable_Differential_DCMeasureNoise           = false;
    UserSelected_Enable_Differential_DCMeasureRanges          = false;
    UserSelected_Enable_DCPaths_BackplaneRelayConnections     = false;
    UserSelected_Enable_DCPaths_CalBusRelayConnections        = false;
    UserSelected_Enable_DCPaths_AnalogBusRelayConnections     = false;
    UserSelected_Enable_DCPaths_OnboardRelayConnections       = false;
    UserSelected_Enable_DCPaths_CrossChannelRelayConnections  = false;
    UserSelected_Enable_Paths_DUTIO                           = false;
    UserSelected_Enable_DCPresent_HP3458A                     = false;
    UserSelected_Enable_DCPresent_MeterCable                  = false;
    UserSelected_FactoryTestMode                              = false;
    UseTestTool                                               = false;
    EnableLowFrequencyNoiseTest                               = false;
    EnableNoisePlots                                          = false;
    Parameter_SimDataAvailable                                = false;
    DumpTestNameListToDataView                                = false;
    UserSelected_Enable_ACPaths_ShuntRelayConnections         = false;
    UserSelected_Enable_ACPaths_AnalogBusRelayConnections     = false;
    UserSelected_Enable_ACPaths_NullRelayConnections          = false;
    UserSelected_Enable_ACMeter_Ranges                        = false;
    UserSelected_Enable_ACMeter_InputImpedance                = false;
    UserSelected_Enable_ACMeter_AlternateClocking             = false;
    UserSelected_Enable_ACMeter_SyncBus                       = false;
    UserSelected_Enable_ACMeter_LowPassFilter                 = false;
    UserSelected_Enable_ACMeter_Spectrum                      = false;
    UserSelected_Enable_ACMeter_Null_Spectrum                 = false;
    UserSelected_Enable_ACMeter_CMRR                          = false;
    UserSelected_Enable_ACMeter_InputMode                     = false;
    UserSelected_Enable_ACSource_Ranges_SineDAC               = false;
    UserSelected_Enable_ACSource_Ranges_CorrectionDAC         = false;
    UserSelected_Enable_ACSource_Ranges_ComModeDAC            = false;
    UserSelected_Enable_ACSource_Ranges_ComModeTrimDAC        = false;
    UserSelected_Enable_ACSource_HarmonicCorrection           = false;
    UserSelected_Enable_ACSource_NotchFilter                  = false;
    UserSelected_Enable_ACSource_LowPassFilter                = false;
    UserSelected_Enable_ACSource_SyncBus                      = false;
    UserSelected_Enable_ACSource_OutputImpedance              = false;
    UserSelected_Enable_ACSource_ShortCircuitCurrent          = false;
    UserSelected_Enable_ACLoopBack_Ranges                     = false;
    UserSelected_Enable_ACLoopBack_SamplingRates              = false;
    UserSelected_Enable_ACLoopBack_NullMode                   = false;
    UserSelected_Enable_ACLoopBack_ComModeSource              = false;
    UserSelected_Enable_ACLoopBack_WithLoad                   = false;
    UserSelected_Enable_ACLoopBack_Spectrum                   = false;
    Extend_ACSource_NotchFilter                               = false;
    Extend_ACLoopBack_Spectrum                                = false;
    Enable_ACInstrument                                       = false;
    Plot_AC_Meter_Ranges                                      = false;
    Plot_AC_Meter_AlternateClocking                           = false;
    Plot_AC_Meter_SyncBus                                     = false;
    Plot_AC_Meter_LowPassFilter                               = false;
    Plot_AC_Meter_Spectrum                                    = false;
    Plot_AC_Meter_InputMode                                   = false;
    Plot_AC_SourceRangesSineDAC                               = false;
    Plot_AC_SourceRangesCorrectionDAC                         = false;
    Plot_AC_SourceHarmonicCorrection                          = false;
    Plot_AC_SourceNotchFilterFFT                              = false;
    Plot_AC_SourceNotchFilterFreqResponse                     = false;
    Plot_AC_LoopBack_NullMode                                 = false;
    Plot_AC_LoopBack_Spectrum                                 = false;
    Plot_AC_Source_LowPassFilterFreqResponse                  = false;
    pPlot                                                     = NULL;

    ConnectionMode                                            = ONBOARD_MODE;

    DebugACSrcBitMask                                         = 0;
    DebugACMsrBitMask                                         = 0;
    DebugACLoopBackMask                                       = 0;
    DebugDCBitMask                                            = 0;

}

dctm_ck::~dctm_ck( void )
{
}



//------------------------------------------------------------------------------
// Method: 			IsUserSelectedTest
// Description:		Determines if the test is a user selected test and Reset has 
// 					has not been pressed
// Preconditions:	UserSeleted_TestName
// 					UserSelected_EnableALlTests
// 					UserSelected_<TestName>_Enabled
// Inputs:
// Return:			true= test is selected and reset not pressed
// 					false= test not selected or Reset has been pressed
// Notes: This method also handles providing the developer with a list of tests in the dataview,
//        handles recognizing that the max dlog parameters and failures has been reached.
//------------------------------------------------------------------------------
bool dctm_ck::IsUserSelectedTest()
{
    DiagCriteriaFlt dlogF;
    bool rtnBool = false;
    EV_String testname = "TemplateTest";  



    if ( UserSelected_Enable_AllTests==true )
    {
        rtnBool=true;
    }
    else if (
            (UserSelected_Enable_AllTests==false) && 
            (
            ( (pDlog->Test_Name.compare( "TesterConfigurationChecks")==0) )|| 
            ( (pDlog->Test_Name.compare( "BoardSafetyChecks")==0) )|| 

            ( (pDlog->Test_Name.compare( "Alive_BoardID")==0) )|| 
            ( (pDlog->Test_Name.compare( "Alive_FPGA")==0) )|| 
            ( (pDlog->Test_Name.compare( "Alive_EEProm")==0) )|| 
            ( ( (UserSelected_Enable_All_DCTests==true) || (UserSelected_Enable_Alive_Temperature==true) )                       && (pDlog->Test_Name.compare( "Alive_Temperature")==0) )|| 
            ( ( (UserSelected_Enable_All_DCTests==true) || (UserSelected_Enable_Alive_Registers==true) )                         && (pDlog->Test_Name.compare( "Alive_Registers")==0) )|| 
            ( ( (UserSelected_Enable_All_DCTests==true) || (UserSelected_Enable_Alive_Memory==true) )                            && (pDlog->Test_Name.compare( "Alive_Memory")==0) )|| 
            ( ( (UserSelected_Enable_All_DCTests==true) || (UserSelected_Enable_Alive_InternalVoltages==true) )                  && (pDlog->Test_Name.compare( "Alive_InternalVoltages")==0) )|| 
            ( ( (UserSelected_Enable_All_DCTests==true) || (UserSelected_Enable_Alive_CratePowerVoltages==true) )                && (pDlog->Test_Name.compare( "Alive_CratePowerVoltages")==0) )|| 
            ( ( (UserSelected_Enable_All_DCTests==true) || (UserSelected_Enable_Ranges_DCSourceCoarseDac==true) )                && (pDlog->Test_Name.compare( "Ranges_DCSourceCoarseDac")==0) )|| 
            ( ( (UserSelected_Enable_All_DCTests==true) || (UserSelected_Enable_Ranges_DCSourceFineDac==true) )                  && (pDlog->Test_Name.compare( "Ranges_DCSourceFineDac")==0) )|| 
            ( ( (UserSelected_Enable_All_DCTests==true) || (UserSelected_Enable_Ranges_DCSourceCommonModeDac==true) )            && (pDlog->Test_Name.compare( "Ranges_DCSourceCommonModeDac")==0) )|| 
            ( ( (UserSelected_Enable_All_DCTests==true) || (UserSelected_Enable_Ranges_DCSourcePsuedoDiffOutput==true) )         && (pDlog->Test_Name.compare( "Ranges_DCSourcePsuedoDiffOutput")==0) )|| 
            ( ( (UserSelected_Enable_All_DCTests==true) || (UserSelected_Enable_Ranges_DCSourceFullDiffOutput==true) )           && (pDlog->Test_Name.compare( "Ranges_DCSourceFullDiffOutput")==0) )|| 
            ( ( (UserSelected_Enable_All_DCTests==true) || (UserSelected_Enable_Differential_DCSourceCMRRDac==true) )            && (pDlog->Test_Name.compare( "Differential_DCSourceCMRRDac")==0) )|| 
            ( ( (UserSelected_Enable_All_DCTests==true) || (UserSelected_Enable_Differential_DCSourceDigitalRamp==true) )        && (pDlog->Test_Name.compare( "Differential_DCSourceDigitalRamp")==0) )|| 
            ( ( (UserSelected_Enable_All_DCTests==true) || (UserSelected_Enable_Differential_DCSourceTrigger==true) )            && (pDlog->Test_Name.compare( "Differential_DCSourceTrigger")==0) )|| 
            ( ( (UserSelected_Enable_All_DCTests==true) || (UserSelected_Enable_Differential_DCSourceNoise==true) )              && (pDlog->Test_Name.compare( "Differential_DCSourceNoise")==0) )|| 
            ( ( (UserSelected_Enable_All_DCTests==true) || (UserSelected_Enable_Differential_DCSourceSlewRateSettling==true) )   && (pDlog->Test_Name.compare( "Differential_DCSourceSlewRateSettling")==0) )|| 
            ( ( (UserSelected_Enable_All_DCTests==true) || (UserSelected_Enable_Differential_DCSourceBuckRefDac==true) )           && (pDlog->Test_Name.compare( "Differential_DCSourceBuckRefDac")==0) )|| 
            ( ( (UserSelected_Enable_All_DCTests==true) || (UserSelected_Enable_Differential_DCSourceCurrentClamps==true) )      && (pDlog->Test_Name.compare( "Differential_DCSourceCurrentClamps")==0) )|| 
            ( ( (UserSelected_Enable_All_DCTests==true) || (UserSelected_Enable_Differential_DCMeasureCMRR==true) )              && (pDlog->Test_Name.compare( "Differential_DCMeasureCMRR")==0) )|| 
            ( ( (UserSelected_Enable_All_DCTests==true) || (UserSelected_Enable_Differential_DCMeasureFilters==true) )           && (pDlog->Test_Name.compare( "Differential_DCMeasureFilters")==0) )|| 
            ( ( (UserSelected_Enable_All_DCTests==true) || (UserSelected_Enable_Differential_DCMeasureTrigger==true) )           && (pDlog->Test_Name.compare( "Differential_DCMeasureTrigger")==0) )|| 
            ( ( (UserSelected_Enable_All_DCTests==true) || (UserSelected_Enable_Differential_DCMeasureClampedInputs==true) )     && (pDlog->Test_Name.compare( "Differential_DCMeasureClampedInputs")==0) )|| 
            ( ( (UserSelected_Enable_All_DCTests==true) || (UserSelected_Enable_Differential_DCMeasureLinearity==true) )         && (pDlog->Test_Name.compare( "Differential_DCMeasureLinearity")==0) )|| 
            ( ( (UserSelected_Enable_All_DCTests==true) || (UserSelected_Enable_Differential_DCMeasureNoise==true) )             && (pDlog->Test_Name.compare( "Differential_DCMeasureNoise")==0) )|| 
            ( ( (UserSelected_Enable_All_DCTests==true) || (UserSelected_Enable_Differential_DCMeasureRanges==true) )            && (pDlog->Test_Name.compare( "Differential_DCMeasureRanges")==0) )|| 
            ( ( (UserSelected_Enable_All_DCTests==true) || (UserSelected_Enable_DCPaths_BackplaneRelayConnections==true) )       && (pDlog->Test_Name.compare( "DCPaths_BackplaneRelayConnections")==0) )|| 
            ( ( (UserSelected_Enable_All_DCTests==true) || (UserSelected_Enable_DCPaths_CalBusRelayConnections==true) )          && (pDlog->Test_Name.compare( "DCPaths_CalBusRelayConnections")==0) )|| 
            ( ( (UserSelected_Enable_All_DCTests==true) || (UserSelected_Enable_DCPaths_AnalogBusRelayConnections==true) )       && (pDlog->Test_Name.compare( "DCPaths_AnalogBusRelayConnections")==0) )|| 
            ( ( (UserSelected_Enable_All_DCTests==true) || (UserSelected_Enable_DCPaths_OnboardRelayConnections==true) )         && (pDlog->Test_Name.compare( "DCPaths_OnboardRelayConnections")==0) )|| 
            ( ( (UserSelected_Enable_All_DCTests==true) || (UserSelected_Enable_DCPaths_CrossChannelRelayConnections==true) )    && (pDlog->Test_Name.compare( "DCPaths_CrossChannelRelayConnections")==0) )|| 
            ( (                                            (UserSelected_Enable_Paths_DUTIO==true) )                             && (pDlog->Test_Name.compare( "Paths_DUTIO")==0) )|| 
            ( ( (UserSelected_Enable_All_DCTests==true) || (UserSelected_Enable_DCPresent_HP3458A==true) )                       && (pDlog->Test_Name.compare( "DCPresent_HP3458A")==0) )|| 
            ( ( (UserSelected_Enable_All_DCTests==true) || (UserSelected_Enable_DCPresent_MeterCable==true) )                    && (pDlog->Test_Name.compare( "DCPresent_MeterCable")==0) )|| 

            ( ( (UserSelected_Enable_All_ACTests==true) || (UserSelected_Enable_ACPaths_ShuntRelayConnections==true) )           && (pDlog->Test_Name.compare( "ACPaths_ShuntRelayConnections")==0) )||
            ( ( (UserSelected_Enable_All_ACTests==true) || (UserSelected_Enable_ACPaths_AnalogBusRelayConnections==true) )       && (pDlog->Test_Name.compare( "ACPaths_AnalogBusRelayConnections")==0) )||
            ( ( (UserSelected_Enable_All_ACTests==true) || (UserSelected_Enable_ACPaths_NullRelayConnections==true) )            && (pDlog->Test_Name.compare( "ACPaths_NullRelayConnections")==0) )||
            ( ( (UserSelected_Enable_All_ACTests==true) || (UserSelected_Enable_ACMeter_Ranges==true) )                          && (pDlog->Test_Name.compare( "ACMeter_Ranges")==0) )||
            ( ( (UserSelected_Enable_All_ACTests==true) || (UserSelected_Enable_ACMeter_InputImpedance==true) )                  && (pDlog->Test_Name.compare( "ACMeter_InputImpedance")==0) )||
            ( ( (UserSelected_Enable_All_ACTests==true) || (UserSelected_Enable_ACMeter_AlternateClocking==true) )                && (pDlog->Test_Name.compare( "ACMeter_AlternateClocking")==0) )||
            ( ( (UserSelected_Enable_All_ACTests==true) || (UserSelected_Enable_ACMeter_SyncBus==true) )                         && (pDlog->Test_Name.compare( "ACMeter_SyncBus")==0) )||
            ( ( (UserSelected_Enable_All_ACTests==true) || (UserSelected_Enable_ACMeter_LowPassFilter==true) )                   && (pDlog->Test_Name.compare( "ACMeter_LowPassFilter")==0) )||
            ( ( (UserSelected_Enable_All_ACTests==true) || (UserSelected_Enable_ACMeter_Spectrum==true) )                        && (pDlog->Test_Name.compare( "ACMeter_Spectrum")==0) )||
            ( ( (UserSelected_Enable_All_ACTests==true) || (UserSelected_Enable_ACMeter_Null_Spectrum==true) )                   && (pDlog->Test_Name.compare( "ACMeter_Null_Spectrum")==0) )||

            ( ( (UserSelected_Enable_All_ACTests==true) || (UserSelected_Enable_ACMeter_CMRR==true) )                            && (pDlog->Test_Name.compare( "ACMeter_CMRR")==0) )||
            ( ( (UserSelected_Enable_All_ACTests==true) || (UserSelected_Enable_ACMeter_InputMode==true) )                       && (pDlog->Test_Name.compare( "ACMeter_InputMode")==0) )||
            ( ( (UserSelected_Enable_All_ACTests==true) || (UserSelected_Enable_ACSource_Ranges_SineDAC==true) )                 && (pDlog->Test_Name.compare( "ACSource_Ranges_SineDAC")==0) )||
            ( ( (UserSelected_Enable_All_ACTests==true) || (UserSelected_Enable_ACSource_Ranges_CorrectionDAC==true) )            && (pDlog->Test_Name.compare( "ACSource_Ranges_CorrectionDAC")==0) )||
            ( ( (UserSelected_Enable_All_ACTests==true) || (UserSelected_Enable_ACSource_Ranges_ComModeDAC==true) )               && (pDlog->Test_Name.compare( "ACSource_Ranges_ComModeDAC")==0) )||
            ( ( (UserSelected_Enable_All_ACTests==true) || (UserSelected_Enable_ACSource_Ranges_ComModeTrimDAC==true) )          && (pDlog->Test_Name.compare( "ACSource_Ranges_ComModeTrimDAC")==0) )||
            ( ( (UserSelected_Enable_All_ACTests==true) || (UserSelected_Enable_ACSource_HarmonicCorrection==true) )             && (pDlog->Test_Name.compare( "ACSource_HarmonicCorrection")==0) )||
            ( ( (UserSelected_Enable_All_ACTests==true) || (UserSelected_Enable_ACSource_NotchFilter==true) )                    && (pDlog->Test_Name.compare( "ACSource_NotchFilter")==0) )||
            ( ( (UserSelected_Enable_All_ACTests==true) || (UserSelected_Enable_ACSource_LowPassFilter==true) )                  && (pDlog->Test_Name.compare( "ACSource_LowPassFilter")==0) )||
            ( ( (UserSelected_Enable_All_ACTests==true) || (UserSelected_Enable_ACSource_SyncBus==true) )                        && (pDlog->Test_Name.compare( "ACSource_SyncBus")==0) )||
            ( ( (UserSelected_Enable_All_ACTests==true) || (UserSelected_Enable_ACSource_OutputImpedance==true) )                && (pDlog->Test_Name.compare( "ACSource_OutputImpedance")==0) )||
            ( ( (UserSelected_Enable_All_ACTests==true) || (UserSelected_Enable_ACSource_ShortCircuitCurrent==true) )            && (pDlog->Test_Name.compare( "ACSource_ShortCircuitCurrent")==0) )||
            ( ( (UserSelected_Enable_All_ACTests==true) || (UserSelected_Enable_ACLoopBack_Ranges==true) )                       && (pDlog->Test_Name.compare( "ACLoopBack_Ranges")==0) )||
            ( ( (UserSelected_Enable_All_ACTests==true) || (UserSelected_Enable_ACLoopBack_SamplingRates==true) )                && (pDlog->Test_Name.compare( "ACLoopBack_SamplingRates")==0) )||
            ( ( (UserSelected_Enable_All_ACTests==true) || (UserSelected_Enable_ACLoopBack_NullMode==true) )                     && (pDlog->Test_Name.compare( "ACLoopBack_NullMode")==0) )||
            ( ( (UserSelected_Enable_All_ACTests==true) || (UserSelected_Enable_ACLoopBack_ComModeSource==true) )                && (pDlog->Test_Name.compare( "ACLoopBack_ComModeSource")==0) )||
            ( ( (UserSelected_Enable_All_ACTests==true) || (UserSelected_Enable_ACLoopBack_WithLoad==true) )                     && (pDlog->Test_Name.compare( "ACLoopBack_WithLoad")==0) )||
            ( ( (UserSelected_Enable_All_ACTests==true) || (UserSelected_Enable_ACLoopBack_Spectrum==true) )                     && (pDlog->Test_Name.compare( "ACLoopBack_Spectrum")==0) )||
            ( (Enable_ACInstrument==true)                                                                                        && (pDlog->Test_Name.compare( "ACInstrument")==0) )

            //TODO: add to this to recognize additional test enables
            )
            )
    {
        rtnBool=true;
    }

    // Disable the test if the operator pressed reset
//    if ( tr_sp->reset_flag != EVs_RUN_MODE )
//    {
//        rtnBool=false;
//    }

    // Short circuit the test and Datalog the pDlog->Test_Name so a list of all the tests is created for the developer,
    // when run with one slot and one channel selected.
    if ( DumpTestNameListToDataView == true )
    {
        dlogF.printf("%s\n",pDlog->Test_Name.getSafeString());
        rtnBool=false; 
    }

    return( rtnBool );
} // dctm_ck::IsUserSelectedTest() */

//------------------------------------------------------------------------------
// Method: 			IsUserSelectedSlot
// Description:		Parses the UserSelected_SlotNums property and determines if
// 					the specified slotNum is found.
// Preconditions:
// Inputs:			slotNum to determine if it is selected
// Return:			true if slotNum is in UserSelected_SlotNums or UserSelected_SlotNums=0
// 					false if not
// Notes:			UserSelected_SlotNums must =0 for any slot to be selected.
// 					Current parsing only recognizes a single slot.
//------------------------------------------------------------------------------
bool dctm_ck::IsUserSelectedSlot( int slotNum)
{
#define ARRAYMAX 10
    bool rtnBool = false;
    const int ALLSLOTS = 0;
    const int NOSLOTS = 999;
    int userSelectedSlots[ARRAYMAX];
    for ( int arrayIndex=0; arrayIndex<ARRAYMAX; arrayIndex++)
    {
        userSelectedSlots[arrayIndex]=NOSLOTS;
    }

    // Parse UserSelected_SlotNums into usersSlots array
    userSelectedSlots[0] = UserSelected_SlotNums; // TODO: get working to parse a string atoi( UserSelected_SlotNums.getSafeString() );
    //TODO: improve parse to handle multiple slots and ignore errors in input string
    // Return true if slotNum is in UserSelected_Slots or if the a selected slot is 0.
    for ( int arrayIndex=0; arrayIndex<ARRAYMAX; arrayIndex++)
    {
        //printf( "IsUserSelectedSlot: userSelectedSlots[%d]=%d, slotNum=%d\n", arrayIndex, userSelectedSlots[arrayIndex], slotNum); //debug
        if ( (userSelectedSlots[arrayIndex]==ALLSLOTS) || 
             (userSelectedSlots[arrayIndex]==slotNum)   )
        {
            rtnBool=true;
            break;
        }
    }

    return(rtnBool);
} // dctm_ck::IsUserSelectedSlot( int slotNum) */

//------------------------------------------------------------------------------
// Method: 			IsUserSelectedChannel
// Description:		Parses the UserSelected_ChanNums property and determines if
// 					the specified chanNum is found
// Preconditions:
// Inputs:			chanNum to check for
// Return:			true if chanNum is in UserSelected_ChannelNums or UserSelected_ChannelNums=0
// 					false if not
// Notes:			UserSelected_ChannelNums must =0 for any channel to be selected.
// 					Current parsing only recognixes a single channel.
//------------------------------------------------------------------------------
bool dctm_ck::IsUserSelectedChannel( int chanNum)
{
cout<<"Selected Channel"<<endl;
#define ARRAYMAX 10
    bool rtnBool = false;
    const int ALLCHANS = 0;
    const int NOCHANS = 999;
    int userSelectedChans[ARRAYMAX];
    for ( int arrayIndex=0; arrayIndex<ARRAYMAX; arrayIndex++)
    {
        userSelectedChans[arrayIndex]=NOCHANS;
    }

    // Parse UserSelected_SlotNums into usersSlots array
    userSelectedChans[0] = UserSelected_ChannelNums; // TODO: get working parsing a string into the array atoi( UserSelected_ChannelNums.getSafeString() );
    //TODO: improve parse to handle multiple slots

    // Determine if slotNum is in UserSelected_Slots
    for ( int arrayIndex=0; arrayIndex<ARRAYMAX; arrayIndex++)
    {
        //printf( "IsUserSelectedChannel: userSelectedChans[%d]=%d, chanNum=%d\n", arrayIndex, userSelectedChans[arrayIndex], chanNum); //debug
        if ( (userSelectedChans[arrayIndex]==ALLCHANS) || 
             (userSelectedChans[arrayIndex]==chanNum)   )
        {
            rtnBool=true;
            break;
        }
    }   return(rtnBool);

} // dctm_ck::IsUserSelectedChannel( int chanNum) */


//------------------------------------------------------------------------------
// Method: 			HasUserRequestedReset
// Description:		Determines if the user has pressed reset button
// Preconditions:
// Inputs:
// Return:			true= reset has been pressed
// 					false= reset has not been pressed
// Notes:
//------------------------------------------------------------------------------
bool dctm_ck::HasUserRequestedReset()
{
    bool rtnBool = false;

//    if ( tr_sp->reset_flag != EVs_RUN_MODE )
//    {
//        rtnBool=true;
//    }
//    else
//    {
//        rtnBool=false;
//    }

    return( rtnBool);
} // dctm_ck::HasUserRequestedReset() */



//------------------------------------------------------------------------------
// Method: 			TesterConfigurationChecks
// Description:		
// Preconditions:	
// Inputs:
// Return:
// Notes:
//------------------------------------------------------------------------------

bool dctm_ck::TesterConfigurationChecks()
{
    DiagCriteriaFlt dlogF;
    bool rtnBool;
    char loggerString[128];
    bool status;
    EV_String descriptString="";
    //STISTATUS stiStatus = STISTATUS_OK;
   // DvmChcd      dvmChcd;

    pDlog->DefineTest("TesterConfigurationChecks", "912-1123-00F00", Test_SlotNum, Test_ChanNum, "_CHX", "_CH");
    rtnBool = true;

    if (IsUserSelectedTest())
    {
        pDlog->DataLogTestTitle();

        isSIOBlockPresent = false; // Set detection of Agilent 3458A SIO to false
	if(!g_sysPhx) {
        // Initialize DcvLoadboardInterface class
        DcvLoadboardInterface::Initialize();
        CurrentLoadBoardType = DcvLoadboardInterface::GetLoadboardType();

        if(CurrentLoadBoardType!=LB_NONE)   // Checker will run if no loadboard is present
        {
            // Only check compatibility if a loadboard is present
            bool loadboardOK = DcvLoadboardInterface::IsInstrumentCompatible(Test_SlotNum);
            if ( !(loadboardOK) && !(IsTesterSimulated))
            {
                // Unknown Loadboard -- ABORT
                dlogF.fail(DCV::SlotChannel{Test_SlotNum,TR_NO_INT}, "Non DCTM Compatable Loadboard -- ABORT diagnostic");
                return false;
            }
            else
            {
                dlogF.pass(DCV::SlotChannel{Test_SlotNum,TR_NO_INT}, "DCTM Compatable Loadboard");
            }
        }
	} else {
		IsLoadBoardPresent = false;
		int iModule = Test_SlotNum / 32;
		LTXC::Core::Instrument *mstreet = Phx_digitalUtils::getMainStreet(iModule);
		if (mstreet)
		{
			IsLoadBoardPresent = true;
		}
	}
        // Initialize DVM Channel Card if it is installed and disconnect all relays to perform HP meter to DCTM board connection test.
        // dvmChcd.SetDebug(DVMCHCD_DEBUG_OFF);
       // stiStatus = dvmChcd.BoardInit(); 
        //if ( stiStatus == STISTATUS_OK)
        //{
            // Disconnect all DVM channel card relays from DUT
          //  stiStatus = dvmChcd.DisconnectAll();

            // Get the ovi slot and intialize for the board being tested
            //UINT oviSlot = OviSlotForCageSlot(dvmChcd.GetBoardSlotNum());
            //pOviDriver->BoardInit(oviSlot);
			//	pDctmDriver->WaitWithSlotWrite(1000 * 25, Test_SlotNum);
g_pmu->init(Test_SlotNum); // why?  initializes pmu associated with pins in Test_SlotNum?
			pDctmDriver->WaitWithSlotWrite(1000 * 25, Test_SlotNum);

            // Connect 3458 Force and Sense to DUT IO and ABus 1, 2, 3, & 4
           // stiStatus = dvmChcd.Connect( DVMCHCD_CONN_RELAY_FH_AB1_SH_AB2 | DVMCHCD_CONN_RELAY_FL_AB3_SL_AB4); // | DVMCHCD_CONN_3458_FS_DB25_TO_DUT
            //dvmChcd.SetDebug(DVMCHCD_DEBUG_OFF);

            // Connect OVI ch 1 & 2 to Abus 1 & ABus 3 respectively
            //pOviDriver->ConnectAnalog(oviSlot, OVI_CHAN1, OVI_LOCAL); //////<----PROBLEM: how to do LOCAL vs REMOTE ????
            //pOviDriver->ConnectAnalog(oviSlot, OVI_CHAN2, OVI_LOCAL);
int pmu_chan = g_pmu->get_pmu_info()->first_channel_num;

            if(g_sysPhx){
              g_pmu->close_relay_cal_bus(Test_SlotNum, pmu_chan);
              SYSTEMDIAG.SetRelay(thctl_slot, "O_MLF_BLF_N", false); //open K27
              SYSTEMDIAG.SetRelay(thctl_slot, "O_MLF_GND_N", true); //close K8
            }
            else{
              g_pmu->connect_force(Test_SlotNum, pmu_chan);
            }

            // Set OVI ch1 to 2V, measure with OVI ch2
            //pOviDriver->SetVoltage(oviSlot, OVI_CHAN1, 2.0, 0.02, -0.02);
            //pOviDriver->GateOn(oviSlot, OVI_CHAN1);
            //pOviDriver->GateOn(oviSlot, OVI_CHAN2);
			//	pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);
g_pmu->force( Test_SlotNum, pmu_chan, 2.0, 16.0, 0.0001, 0.0005, DcvPmu::ForceVoltage);
g_pmu->gate_on( Test_SlotNum, pmu_chan);
			pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);

            // Measure OVI ch2
            //double pmu_meas = pOviDriver->MeasureAverageVoltage(oviSlot, OVI_CHAN2, 100 ); 
double pmu_meas = 0.0; 
g_pmu->set_measure_mode_voltage(Test_SlotNum, pmu_chan, 16.0);
g_pmu->measure_average(Test_SlotNum, pmu_chan, 100, 10e-6, &pmu_meas);

            // Test for Agilent 3458A SIO presence
            if( pmu_meas < 0.5 && pmu_meas > -0.5 )
            {
                // Agilent 3458A SIO in the up position.
                isSIOBlockPresent = false;
                dlogF.pass(DCV::SlotChannel{Test_SlotNum,TR_NO_INT}, "\tAgilent 3458A SIO not detected." );
                //dlogF.printf( " %s\n Agilent 3458A SIO not detected.\n", descriptString.getSafeString() );
            }
            else
            {
                // Detected Agilent 3458A SIO in the up position.
                isSIOBlockPresent = true;
                dlogF.pass(DCV::SlotChannel{Test_SlotNum,TR_NO_INT}, "\tDetected Agilent 3458A SIO in the up position." );
                dlogF.printf( "\tDetected Agilent 3458A SIO in the up position.\n" );
            }


            // Disconnect OVI channels 1 & 2
            //pOviDriver->GateOff(oviSlot, OVI_CHAN1);
            //pOviDriver->GateOff(oviSlot, OVI_CHAN2);
g_pmu->gate_off( Test_SlotNum, pmu_chan);

            //pOviDriver->Disconnect(oviSlot, OVI_CHAN1);
            //pOviDriver->Disconnect(oviSlot, OVI_CHAN2);
            if(g_sysPhx){
              g_pmu->open_relay_cal_bus(Test_SlotNum, pmu_chan);
              SYSTEMDIAG.SetRelay(thctl_slot, "O_MLF_GND_N", false); //open K8
            }
            else{
              g_pmu->disconnect_force( Test_SlotNum, pmu_chan);
            }

            // SetDefault DVM channel card relays
        //    stiStatus = dvmChcd.SetDefault();

      //  }

        // find out if an ACTM is present

        pDctmDriver ->GetStatus(Test_SlotNum, DCTM_BRD_FLAG_DC_AC_PRESENT, &status);

        if (status == 1)
        {
            actm_present = 1;
            sprintf(loggerString, "ACTM Present!");
        }

        else
        {
            actm_present = 0;
            sprintf(loggerString, "ACTM Not Present!");
        }

        pDlog -> DefineParameter("TCC_ACPR", 0, 1, "", between, 1, 1, &loggerString[0], "");
        rtnBool &= pDlog -> DataLogParameterAndBreakOnFail( 1/*(int)actm_present*/, DecimalFormat);
        pDlog->BreakWhenSelected("TCC_ACPR");

        pDlog->DataLogTestEnd(rtnBool);
    }

    return(rtnBool);
} // dctm_ck::TesterConfigurationChecks() */

//------------------------------------------------------------------------------
// Method: 			BoardSafetyChecks
// Description:		
// Preconditions:	
// Inputs:
// Return:
// Notes:
//------------------------------------------------------------------------------
bool dctm_ck::BoardSafetyChecks()
{

    DiagCriteriaFlt dlogF;
    bool rtnBool = true;
    bool dlgBool = false;                            // true=pass from dlogF or dlogI between function
    double measurePmuV = 0.0;                                 // measured g_pmu voltage
    EV_String descriptionString = "";                   // Parameter description used in pDlog->DefineParameter()
    EV_String breakString = "";                         // Break information used in pDlog->BreakWhenSelected()

    pDlog->DefineTest( "BoardSafetyChecks", "912-1123-00F00", Test_SlotNum, Test_ChanNum, "_CHX", "_CH");

    if ( IsUserSelectedTest() )
    {
        pDlog->DataLogTestTitle();

        // Get the ovi slot and intitialize for the board being tested
        pDctmDriver->BoardInit( Test_SlotNum );
		//	pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);
        //pOviDriver->BoardInit(OviSlot);
g_pmu->init(Test_SlotNum);
        int pmu_chan = g_pmu->get_pmu_info()->first_channel_num;
		pDctmDriver->WaitWithSlotWrite(1000 * 25, Test_SlotNum);

        ////////// Connect the Ovi to the board ABus1/ABus2 with All Dctm Board Relays Open and Test for Open Circuit //////////

        descriptionString = "";
        descriptionString.concatSprintf( "Pmu to ABus1,ABus2, All Relays OPEN" );

        // Define Flt Parameter -------------------ABUS1/ABUS2----------------------
       	if (!g_sysPhx) {
        pDlog->DefineParameter( "ABus12", 0, 1.0, "V", between, 0.5, 1.5, descriptionString.getSafeString(), "ABus1,ABus2");
	} else
	{
	        pDlog->DefineParameter( "ABus12", 0, 5.3, "V", between, 4.8, 5.8, descriptionString.getSafeString(), "ABus1,ABus2");
	}
        // Set Ovi Ch1 test current
        //pOviDriver->SetCurrent(OviSlot, OVI_CHAN1, 0.1 mA, 1, -1, OVI_RANGE_5MA);
///int pmu_chan = g_pmu->get_pmu_info()->first_channel_num;
g_pmu->force( Test_SlotNum, pmu_chan, 1.0, 16.0, 0.1e-3, 5.0e-3, DcvPmu::ForceCurrent);

        if(g_sysPhx){
          pDctmDriver->ConnectDC(Test_SlotNum, 1, DCTM_DC_CONN_RELAY_BRD_AB1_HPMH  );
          g_pmu->close_relay_cal_bus(Test_SlotNum, pmu_chan);
          SYSTEMDIAG.SetRelay(thctl_slot, "O_MLF_BLF_N", false); //open K27
          SYSTEMDIAG.SetRelay(thctl_slot, "O_MLF_GND_N", true); //close K8
        }
        else{
          //Connect OVI to Analog1/Analog2 Bus
          //pOviDriver->ConnectAnalog(OviSlot, OVI_CHAN1, OVI_REMOTE);
          g_pmu->connect_channel( Test_SlotNum, pmu_chan);
        }

        // Apply the test current
        //pOviDriver->GateOn(OviSlot, OVI_CHAN1);
		//	pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);
g_pmu->gate_on( Test_SlotNum, pmu_chan);
		pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);

        // Measure Voltage
        //measurePmuV = pOviDriver->MeasureVoltage(OviSlot, OVI_CHAN1);
g_pmu->set_measure_mode_voltage( Test_SlotNum, pmu_chan,16.0);
g_pmu->measure(Test_SlotNum, pmu_chan, &measurePmuV);

        // Break on bus measurement
        breakString = "";
        breakString.concatSprintf( "Test bus for shorts with Pmu set to 0.1mA with 1V clamp,\n" );
        breakString.concatSprintf( " Connected to ABus1,ABus2 with All relays OPEN.\n");
	if (!g_sysPhx) {
		breakString.concatSprintf( " Measured %fV, Test limit 1 +/-0.5V", measurePmuV );
	} else {
		breakString.concatSprintf( " Measured %fV, Test limit 5.3 +/-0.5V", measurePmuV );
	}
        pDlog->BreakWhenSelected( breakString.getSafeString() );

        // Set Ovi test current to 0.0 mA
        //pOviDriver->SetCurrent(OviSlot, OVI_CHAN1, 0.0 mA, 1, -1, OVI_RANGE_5MA);
g_pmu->force( Test_SlotNum, pmu_chan, 1.0, 16.0, 0.0, 5.0e-3, DcvPmu::ForceCurrent);

        // Remove the test current
        //pOviDriver->GateOff(OviSlot, OVI_CHAN1);
g_pmu->gate_off( Test_SlotNum, pmu_chan);

        if(g_sysPhx){
          g_pmu->open_relay_cal_bus(Test_SlotNum, pmu_chan);
          SYSTEMDIAG.SetRelay(thctl_slot, "O_MLF_GND_N", false); //open K8
          pDctmDriver->DisconnectDC(Test_SlotNum, 1, DCTM_DC_CONN_RELAY_BRD_AB1_HPMH  );
        }
        else{
          // Disconnect force and sense relays for Ovi Ch1 
          //pOviDriver->Disconnect(OviSlot, OVI_CHAN1);
          //  pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);
          g_pmu->disconnect_channel( Test_SlotNum, pmu_chan); 
        }
		pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);

        // Dlog Parameter
        dlgBool = pDlog->DataLogParameterAndBreakOnFail( measurePmuV, FloatFormat, 3); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
        rtnBool &= dlgBool;

        ////////// End Pmu to ABus1 with All Relays Open test //////////

        ////////// Connect the Pmu to the board Abus3/ABus4 with All Dctm Board Relays Open and Test for Open Circuit //////////

        descriptionString = "";
        descriptionString.concatSprintf( "Pmu to ABus3,ABus4, All Relays OPEN" );

        // Define Flt Parameter -------------------ABUS3/ABUS4----------------------
	if (!g_sysPhx) {        
        pDlog->DefineParameter( "ABus34", 0, 1.0, "V", between, 0.5, 1.5, descriptionString.getSafeString(), "ABus3,ABus4");
	} else {
		pDlog->DefineParameter( "ABus34", 0, 5.3, "V", between, 4.8, 5.8, descriptionString.getSafeString(), "ABus3,ABus4");
	}

        // Set Ovi test current to 0.1 mA
        //pOviDriver->SetCurrent(OviSlot, OVI_CHAN2, 0.1 mA, 1, -1, OVI_RANGE_5MA);
g_pmu->force( Test_SlotNum, pmu_chan, 1.0, 16.0, 0.1e-3, 5.0e-3, DcvPmu::ForceCurrent);

        if(g_sysPhx){
          pDctmDriver->ConnectDC(Test_SlotNum, 1, DCTM_DC_CONN_RELAY_BRD_AB1_HPMH  );
          g_pmu->close_relay_cal_bus(Test_SlotNum, pmu_chan);
          SYSTEMDIAG.SetRelay(thctl_slot, "O_MLF_BLF_N", false); //open K27
          SYSTEMDIAG.SetRelay(thctl_slot, "O_MLF_GND_N", true); //close K8
        }
        else{
          //Connect OVI to Analog1 Bus
          //pOviDriver->ConnectAnalog(OviSlot, OVI_CHAN2, OVI_REMOTE);
          g_pmu->connect_channel( Test_SlotNum, pmu_chan);
        }

        // Apply the test current
        //pOviDriver->GateOn(OviSlot, OVI_CHAN2);
		//	pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);
g_pmu->gate_on( Test_SlotNum, pmu_chan);
		pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);

        // Measure Voltage
        //measurePmuV = pOviDriver->MeasureVoltage(OviSlot, OVI_CHAN2);
g_pmu->set_measure_mode_voltage( Test_SlotNum, pmu_chan,16.0);
g_pmu->measure(Test_SlotNum, pmu_chan, &measurePmuV);

        // Break on bus measurement
        breakString = "";
        breakString.concatSprintf( "Test bus for shorts with Pmu set to 0.1mA with 1V clamp,\n");
        breakString.concatSprintf( " Connected to ABus3,ABus4 with All relays OPEN.\n");
	if (!g_sysPhx) {        
		breakString.concatSprintf( " Measured %fV, Test limit 1 +/-0.5V", measurePmuV );
	} else {
		breakString.concatSprintf( " Measured %fV, Test limit 5.3 +/-0.5V", measurePmuV );
	}
        pDlog->BreakWhenSelected( breakString.getSafeString() );

        // Set Ovi test current to 0.0 mA
        //pOviDriver->SetCurrent(OviSlot, OVI_CHAN2, 0.0 mA, 1, -1, OVI_RANGE_5MA);
g_pmu->force( Test_SlotNum, pmu_chan, 1.0, 16.0, 0.0, 5.0e-3, DcvPmu::ForceCurrent);

        // Remove the test current
        //pOviDriver->GateOff(OviSlot, OVI_CHAN2);
g_pmu->gate_off( Test_SlotNum, pmu_chan);

        if(g_sysPhx){
          g_pmu->open_relay_cal_bus(Test_SlotNum, pmu_chan);
          SYSTEMDIAG.SetRelay(thctl_slot, "O_MLF_GND_N", false); //open K8
          pDctmDriver->DisconnectDC(Test_SlotNum, 1, DCTM_DC_CONN_RELAY_BRD_AB1_HPMH  );
        }
        else{
          // Disconnect force and sense relays for Ovi Ch2 
          //pOviDriver->Disconnect(OviSlot, OVI_CHAN2);
          //  pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);
          g_pmu->disconnect_channel( Test_SlotNum, pmu_chan);
        }
		pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);

        // Dlog Parameter
        dlgBool = pDlog->DataLogParameterAndBreakOnFail( measurePmuV, FloatFormat, 3); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
        rtnBool &= dlgBool;

        ////////// End Ovi to ABus3 with All Relays Open test //////////

        ////////// Connect the Ovi to the board CalBus with All Dctm Board Relays Open and Test for Open Circuit //////////

        descriptionString = "";
        descriptionString.concatSprintf( "Connect Pmu to Cal Bus with All Dctm Relays OPEN" );

        // Define Flt Parameter -------------------CALBUS----------------------
	if (!g_sysPhx) {        
        pDlog->DefineParameter( "CalBus", 0, 1.0, "V", between, 0.5, 1.5, descriptionString.getSafeString(), "CAL_34401_FH,CAL_34401_FL");
	}else {
		pDlog->DefineParameter( "CalBus", 0, 5.3, "V", between, 4.8, 5.8, descriptionString.getSafeString(), "CAL_34401_FH,CAL_34401_FL");
	}

        // Set Ovi Ch1 test current
        //pOviDriver->SetCurrent(OviSlot, OVI_CHAN1, 0.1 mA, 1, -1, OVI_RANGE_5MA);
g_pmu->force( Test_SlotNum, pmu_chan, 1.0, 16.0, 0.1e-3, 5.0e-3, DcvPmu::ForceCurrent);

        //Connect OVI to CAL Bus
        //pOviDriver->SetRelays(OviSlot, OVI_CHAN1, OVI_RELAY_CLOSE, OVI_RELAY_CALIBRATION);
g_pmu->close_relay_cal_bus( Test_SlotNum, pmu_chan);
        //pOviDriver->ConnectLocalGroundSense(OviSlot, OVI_RELAY_CLOSE);
g_pmu->close_local_ground_sense( Test_SlotNum);

        // Apply the test current
        //pOviDriver->GateOn(OviSlot, OVI_CHAN1);
		//	pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);
g_pmu->gate_on( Test_SlotNum, pmu_chan);
		pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);

        // Measure Voltage
        //measurePmuV = pOviDriver->MeasureVoltage(OviSlot, OVI_CHAN1);
g_pmu->set_measure_mode_voltage( Test_SlotNum, pmu_chan,16.0);
g_pmu->measure(Test_SlotNum, pmu_chan, &measurePmuV);


        // Break on bus measurement
        breakString = "";
        breakString.concatSprintf( "Test bus for shorts with Pmu, set to 0.1mA with 1V clamp,\n" );
        breakString.concatSprintf( " Connected to Cal Bus with All DCTM relays OPEN.\n" );
	if (!g_sysPhx) {        
		breakString.concatSprintf( " Measured %fV, Test limit 1 +/-0.5V", measurePmuV );
	}else {
		breakString.concatSprintf( " Measured %fV, Test limit 5.3 +/-0.5V", measurePmuV );
	}
        pDlog->BreakWhenSelected( breakString.getSafeString() );

        // Set Ovi test current to 0.0 mA
        //pOviDriver->SetCurrent(OviSlot, OVI_CHAN1, 0.0 mA, 1, -1, OVI_RANGE_5MA);
g_pmu->force( Test_SlotNum, pmu_chan, 1.0, 16.0, 0.0, 5.0e-3, DcvPmu::ForceCurrent);

        // Remove the test current
        //pOviDriver->GateOff(OviSlot, OVI_CHAN1);
g_pmu->gate_off( Test_SlotNum, pmu_chan);

        // Disconnect force and sense relays for Ovi Ch1 
        //pOviDriver->Disconnect(OviSlot, OVI_CHAN1);
g_pmu->disconnect_channel( Test_SlotNum, pmu_chan);

        //pOviDriver->ConnectLocalGroundSense(OviSlot, OVI_RELAY_OPEN);
		//	pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);
g_pmu->open_local_ground_sense( Test_SlotNum);
		pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);

        // Dlog Parameter
        dlgBool = pDlog->DataLogParameterAndBreakOnFail( measurePmuV, FloatFormat, 3); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
        rtnBool &= dlgBool;

        ////////// End Ovi to ABus1 with All Relays Open test //////////

        // Return the Boards to the Init Condition
        //pOviDriver->BoardInit(OviSlot);
g_pmu->init(Test_SlotNum); 

        pDctmDriver->BoardInit( Test_SlotNum );
		//	pDctmDriver->WaitWithSlotWrite(1000 * 20, Test_SlotNum);
		pDctmDriver->WaitWithSlotWrite(1000 * 20, Test_SlotNum);

const Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(Test_SlotNum));
const Core::InstrumentId &instrId(instr->getId());

        //Check board serial number
        StiFlashHeader eeprom;
        const char *eepromString;
		if (!g_sysPhx){
			STISTATUS result = pDctmDriver -> ReadEEPromHeader(Test_SlotNum, eeprom);
			if (result != STISTATUS_OK)
				eepromString = "0000000";
			else
        eepromString = eeprom.GetSerialNumber();

		}else {
			eepromString = instrId.serialNum().c_str();
		}
        DctmBoardSerialNumber = atoi(eepromString);
        //dlogF.printf("\tBoard Serial Number %d\n",DctmBoardSerialNumber);

        descriptionString = "";
        descriptionString.concatSprintf( "Board Serial number" );
        // Define Flt Parameter -------------------Board Serial Number ----------------------
        pDlog->DefineParameter( "BRD#", 0, DctmBoardSerialNumber, (char*)"", between, 0, 99999999,descriptionString.getSafeString(), (char*)"Board Serial number");
        //dlog it
        dlgBool = pDlog->DataLogParameterAndBreakOnFail( DctmBoardSerialNumber, DecimalFormat);

        rtnBool = true;
        pDlog->DataLogTestEnd(rtnBool);
    }// if( IsUserSelectedTest() )

    return( rtnBool );
} // dctm_ck::BoardSafetyChecks() */



// Move Alive Tests to dctm_ck_Alive.cxx


// Moved DC Source Tests to dctm_ck_DCSrc.cxx


// Move DC Measure tests to dctm_ck_DCMsr.cxx


// Move DC Path tests to dctm_ck_Paths.cxx
//------------------------------------------------------------------------------
// Method: 			DCPresent_HP3458A
// Description:		Checks for the presence of the HP3458A and that it is operational
// Preconditions:	
// Inputs:
// Return:
// Notes:
//------------------------------------------------------------------------------
bool dctm_ck::DCPresent_HP3458A()
{
    bool rtnBool = true;

    pDlog->DefineTest( "DCPresent_HP3458A", "912-1123-00F00", Test_SlotNum, 0, "_CHX", "_CH");

    if ( IsUserSelectedTest() )
    {
        // Dlog Header
        //pDlog->DataLogTestTitle();
        tester->DLogTestTitle("dctm_ck: DCPresent_HP3458A");

        rtnBool = Dctmck_DutIO_Present_HP3458A(Test_SlotNum);

        pDlog->DataLogTestEnd(rtnBool);

    } // end if( IsUserSelectedTest() )

    return( rtnBool );
} // dctm_ck::DCPresent_HP3458A() */

//------------------------------------------------------------------------------
// Method: 			DCPresent_MeterCable
// Description:		Checks that the HP meter cable is present and that there is
//                  minimal drift when shorted to ground on the DCTM
// Preconditions:	
// Inputs:
// Return:
// Notes:
//------------------------------------------------------------------------------
bool dctm_ck::DCPresent_MeterCable()
{
    bool rtnBool = true;

    pDlog->DefineTest( "DCPresent_MeterCable", "912-1123-00F00", Test_SlotNum, 0, "_CHX", "_CH");

    if ( IsUserSelectedTest() ) 
    {
        // Dlog Header
        //pDlog->DataLogTestTitle();
        tester->DLogTestTitle("dctm_ck: DCPresent_MeterCable");

        rtnBool &= Dctmck_DutIO_Present_DCTM_MeterCable(Test_SlotNum, CurrentLoadBoardType, IsLoadBoardPresent); // Need to use a channel 1 to send a 1V signal through the cable

        // Run the DUT Meter Cable test on Xseries only if the DVM Channel
        // card is present.
        Core::Resource dvmchcdRsrc("DVM");
        bool DvmChannelCardPresent = true;
        if (dvmchcdRsrc.isEquivalent(Core::Resource("Core::NullResourceGroup")))
            DvmChannelCardPresent = false;
        if ((!g_sysPhx) && (DvmChannelCardPresent))
            rtnBool &= Dctmck_DutIO_Present_DUT_MeterCable(Test_SlotNum, CurrentLoadBoardType, IsLoadBoardPresent); 

        pDlog->DataLogTestEnd(rtnBool);

    } // end if( IsUserSelectedTest() )

    return( rtnBool );
} // dctm_ck::DCPresent_MeterCable() */

//------------------------------------------------------------------------------
// Method: 			IsUserSelectedRange
// Description:		Parses the UserSelected_RangeNums property and determines if
// 					the specified rngNum is found
// Preconditions:   UserSelected_RangeNums
// Inputs:			rngNum to check for
// Return:			true if rngNum is in UserSelected_RangeNums or UserSelected_RangeNums=0
// 					false if not
// Notes:			UserSelected_RangeNums must =0 for all Ranges to be selected.
// 					Current parsing only recognizes a single Range.
//------------------------------------------------------------------------------
bool dctm_ck::IsUserSelectedRange( int rngNum)
{
#define RNGARRAYMAX 10
    bool rtnBool = false;
    const int ALLRNGS = 0;
    const int NORNGS = 999;
    int userSelectedRngs[RNGARRAYMAX];
    for ( int arrayIndex=0; arrayIndex<RNGARRAYMAX; arrayIndex++)
    {
        userSelectedRngs[arrayIndex]=NORNGS;
    }

    // Parse UserSelected_SlotNums into usersSlots array
    userSelectedRngs[0] = UserSelected_RangeNums; // TODO: get working parsing a string into the array atoi( UserSelected_RangeNums.getSafeString() );
    //TODO: improve parse to handle multiple slots

    // Determine if rngNum is in UserSelected_Rngs
    for ( int arrayIndex=0; arrayIndex<RNGARRAYMAX; arrayIndex++)
    {
        //printf( "IsUserSelectedRang: userSelectedRngs[%d]=%d, rngNum=%d\n", arrayIndex, userSelectedRngs[arrayIndex], rngNum); //debug
        if ( (userSelectedRngs[arrayIndex]==ALLRNGS) || 
             (userSelectedRngs[arrayIndex]==rngNum)   )
        {
            rtnBool=true;
            break;
        }
    }   
    return(rtnBool);
} // dctm_ck::IsUserSelectedRange( int rngNum ) */


//------------------------------------------------------------------------------
// Method: 			SumSquare
// Description:		Calculates the sum of squares
// Preconditions:	
// Inputs:          Double array and unsinged int size of array
// Return:          Sum  of squaress
// Notes:
//------------------------------------------------------------------------------
double dctm_ck::ArraySumSquare(const double *data,unsigned int size) 
{
    double res = 0.0;
    for ( unsigned int i = 0;  i < size;  i++ )
        res += data[i]*data[i];
    return( res );
} // dctm_ck::ArraySumSquare(const double *data,unsigned int size)  */

//------------------------------------------------------------------------------
// Method: 			Average
// Description:		Calculates the Average of an array
// Preconditions:	
// Inputs:          Double array and unsinged int size of array
// Return:          Average
// Notes:
//------------------------------------------------------------------------------
double dctm_ck::ArrayAverage(const double *data,unsigned int size)
{
    if ( size < 1 )
        return 0;
    double ave = 0; 
    for ( unsigned int i = 0;  i < size;  i++ )
        ave += data[i];
    ave /= size;    
    return( ave );
} // dctm_ck::ArrayAverage(const double *data,unsigned int size) */

//------------------------------------------------------------------------------
// Method: 			Peak_to_Peak
// Description:		Calculates the Peak_to_Peak of an array
// Preconditions:	
// Inputs:          Double array and unsinged int size of array
// Return:          Peak_to_Peak (Max - Min)
// Notes:
//------------------------------------------------------------------------------
double dctm_ck::ArrayPeak_to_Peak(const double *data,unsigned int size)
{
    double minval=data[0];
    double maxval=data[0];
    double PeakPeak;
    for ( unsigned int i = 0;  i < size;  i++ )
    {
        if (data[i]< minval)
            minval=data[i];
        if (data[i]> maxval)
            maxval=data[i];
    }
    PeakPeak= maxval-minval;
    return( PeakPeak );
} // dctm_ck::ArrayPeak_to_Peak(const double *data,unsigned int size) */


//------------------------------------------------------------------------------
// Method: 			Remove DC
// Description:		Reoves the dc(average) from an array
// Preconditions:	
// Inputs:          Double array and unsinged int size of array
// Return:          Array with no DC component
// Notes:           Overwrites the passed in array
//------------------------------------------------------------------------------
double dctm_ck::ArrayRemoveDC(double *data,unsigned int size)
{
    double ave = ArrayAverage( data, size );
    for ( unsigned int i = 0;  i < size;  i++ )
        data[i] = data[i] - ave;
    return( ave );
} // dctm_ck::ArrayRemoveDC(double *data,unsigned int size) */

//------------------------------------------------------------------------------
// Method: 			RMS (Root Mean Squared)
// Description:		Calculates the RMS of an array
// Preconditions:	
// Inputs:          Double array and unsinged int size of array
// Return:          RMS Value
// Notes:           Usually the DC is removed from the array before calling this
//------------------------------------------------------------------------------
double dctm_ck::ArrayRMS(const double *data, unsigned int size)
{
    double res = ArraySumSquare( data, size );
    return( sqrt( res/size ) );
} // dctm_ck::ArrayRMS(const double *data, unsigned int size) */

//------------------------------------------------------------------------------
// Method: 			Execute
// Description:		Performs the complete test
//                  ( iterates through all Slots and Channels and call all tests )
// Preconditions:	OpVars and TestToolVars
// 						MaxNumberDlogParameters
// 						MaxNumberDlogFailures
// 						BreakOnFail
// 						BreakInTest
// 						SlotNums
// 						ChannelNums
// 						EnableAllTests
// 						<Test1Name>_Enabled
// 						<Test2Name>_Enabled etc...
// 						SingleStepMode
// 						BreakInTestNum
// 						FactoryTestMode
// 						output_all_results
// 						output_fail_results
// 						ignore_power_faults
// 						scm_chans_only
// Inputs:			na
// Return:			true= all tests passed
// 					false= a test failed
// Notes:
//------------------------------------------------------------------------------
bool dctm_ck::Execute( int slot )
{

    DiagCriteriaFlt dlogF;           // datalogger class
    bool rtnBool = false;          // bool for Execute return value
    bool isOK = false;            // bool for intermediate operation use
    int numChans = 4;                // number of channels on the board
    DlogParameterCount = 0;
    DlogFailCount = 0;
    Parameter_GuardBandPercent = 0;
    CCV_STATE   slotCalState;           // used to read and restore cal state
    EV_String programAndConnectionsString ="";
    int slotsPerCage = 32;

	// Get pointers to instrument drivers
    //pSbaDriver = (StiSba *) GetIDriverPointer(TH_SLOT_SBA);
    //if ( pSbaDriver == NULL )
    //{
    //    dlogF.printf( "Internal Software Error: Could not get pointer to SBA Instrument Driver\n");
    //    return( rtnBool );
    //}    
	//pOviDriver =  (StiVi*) GetIDriverPointer(TH_SLOT_OVI);
	//if ( pOviDriver == NULL ) // TODO: PROBLEM remove pOviDriver when fully converted to g_pmu
	//{
	//	dlogF.printf( "Internal Software Error: Could not get pointer to OVI Instrument Driver\n");
	//	return( rtnBool );
	//}    
#if 0 //Remove all direct references to the HP3458 meter 
	pMeterManDriver = (StiMeterMan *) GetIDriverPointer(BOX_METERMAN);
	if ( pMeterManDriver == NULL )
    {
        dlogF.printf( "Internal Software Error: Could not get pointer to METERMAN Instrument Driver\n");
        return( rtnBool );
    }
#endif
	pDctmDriver = (Dctm*) GetIDriverPointer(TH_SLOT_DCTM);
	if ( pDctmDriver == NULL )
	{
		dlogF.printf( "Internal Software Error: Could not get pointer to DCTM Instrument Driver\n");
		return( rtnBool );
	}

    // Instance the Datalog Helper, Test Utilities, DctmDcvConnctions, DCTM Spec classes
    pDlog = new diagDlogHelper( (char*)"dctm_ck: ", numChans, 20, 6 );
    pUtil = new diagTestUtils;


	// setup Connection mode
	//dlogF.printf("\nConnectionMode=%d\n", (int)ConnectionMode );
    pConnections = new DctmDcvConnections( pDctmDriver, (DctmDcvConnectionModeEnum)ConnectionMode );
    pDCSpecs = new DctmSpecs( DCTM_SPEC_TYPE_DC_CHECKER, DCTM_SPEC_CK_INSTANCE_ALPHA );
    pACSpecs = new DctmSpecs( DCTM_SPEC_TYPE_AC_CHECKER, DCTM_SPEC_CK_INSTANCE_ALPHA );

    // Initialize the Method Class from the OpTool Operator Variables
 /*  UserSelections all ready  set prior to Execture()
    isOK = GetUserSelections();
    if ( isOK==false )
    {
        dlogF.fail(0,0,"Error: with User Selections");
        return(rtnBool);
    }
		*/
    pDlog->SetSimulationAsPass();
    pDlog->SimulatedDataIsNotAvailable();
    pDlog->Program_SingleStepMode = UserSelected_SingleStepMode;
    pDlog->Program_BreakInTestNum = UserSelected_BreakInTestNum;

    // Enable DiagCriteria break point support
    DiagCriteria::bp_enableBreakPts(); 

    // DiagCriteria - BreakPointTestID and BreakOnPercentLimit entered in OpVars are not yet implemented
    DiagCriteria::bp_setBreakPtTestID(UserSelected_BreakInTestNum); // Set to break on testID entered in OpVar BreakInTestNum
    DiagCriteria::bp_setBreakPtPercentLimit(0.0); // This needs to be set to 0.0 in order to keep from unintentional breaking

    // Set conditions for Factory Mode
    pDlog->Program_FactoryTestMode = UserSelected_FactoryTestMode;
    if ( UserSelected_FactoryTestMode==true )
    {
        // Set the Guardband if in the Factory Mode
        pDlog->Parameter_GuardBandPercent = 0; // Max - Min is increased by 0%
    }
    else
    {
        pDlog->Parameter_GuardBandPercent = 0;
    }


    // Report the program mode to the data viewer
    programAndConnectionsString = "Checker Program";
    switch ( ConnectionMode)
    {
        case ONBOARD_MODE:
            programAndConnectionsString += "(Onboard) ";
            break;
        case BACKPLANE_MODE:
            programAndConnectionsString += "(HVLB) ";
            break;
        case BACKPLANEHCLB_MODE:
            programAndConnectionsString += "(HCLB) ";
            break;
        default:
            ConnectionMode = ONBOARD_MODE;
            programAndConnectionsString += "with Onboard Connections ";
            break;
    }
    dlogF.printf("\n%s\n", programAndConnectionsString.getSafeString() );

    // Determine tester mode (using tester or using simulator)
    IsTesterSimulated = tester->IsEmulating();
	if ( IsTesterSimulated )
	{
		pDlog->SetIsTesterSimulated( IsTesterSimulated);
		dlogF.printf("\nTester Is Being Simulated\n" );
	}
    pACInstrument = new SpectralSrcMsr( pDlog, /*pMeterManDriver,*/ pDctmDriver, /*pSbaDriver,*/ /*pOviDriver,*/ pConnections, IsTesterSimulated, 
                                        UserSelected_FactoryTestMode, DebugACSrcBitMask, DebugACMsrBitMask ); 
	//pUDlog = new UnisonDlog(); 



/*  Test_SlotNum is set before Execute is called ( ie...slot iteration is done outside this method)
    // Iterate through all the tester slots

    for ( Test_SlotNum = 1; Test_SlotNum < OEM_TOTAL_SLOTS; Test_SlotNum++)
    {
				*/

	Test_SlotNum  = slot; //GetSlotNumber();  // slot number from iteration loop in  XS dispatcher
        Test_ChanNum = 0;
	Core::TesterBus::UserSystemTranslator const &xlator = Core::TesterBusIf().getUserSystemTranslator();
	slotsPerCage = xlator.getMaxLogicalSlotsPerCage();

        // Skip Slots not selected
	if (IsUserSelectedSlot(Test_SlotNum))
	{

        // Skip Slots without the correct Board Type
		if (StiIDriver::GetBoardType(Test_SlotNum) == TH_SLOT_DCTM)
		{


			// Get the ovi slot and intialize for the board being tested
			//OviSlot = OviSlotForCageSlot(Test_SlotNum);  // TODO: later remove when pOviDriver is nolonger needed
			//pOviDriver->BoardInit(OviSlot);
			//	pDctmDriver->WaitWithSlotWrite(1000 * 20, Test_SlotNum);
g_pmu->init(Test_SlotNum); 
			pDctmDriver->WaitWithSlotWrite(1000 * 25, Test_SlotNum);
			thctl_slot = (Test_SlotNum < slotsPerCage) ? CAGE0_THCTL_SLOT : CAGE1_THCTL_SLOT;
        // Get the sba slot and intialize for the board being tested
        //SbaSlot = SbaSlotForCageSlot(Test_SlotNum);
        //pSbaDriver->BoardInit(SbaSlot);
		//	pDctmDriver->WaitWithSlotWrite(1000 * 20, Test_SlotNum);

        // Indicate Slot Status in DataViewer
			dlogF.printf("\n");
			dlogF.printf("-------------------------------------------\n");
			dlogF.printf("     Slot %d \n", Test_SlotNum);
			dlogF.printf("-------------------------------------------\n");
			dlogF.printf("\n");

        // Initilize the Test Board ( skip slots that can not be initialized)
        pDctmBoard = pDctmDriver->GetBoard(Test_SlotNum);
        slotCalState = pDctmBoard->GetCalibrated(); // Read to preserve Cal Factors
        pDctmBoard->SetCalibrated(CCV_NOT_RUN);     // Do not load the FPGA with the Cal Factors
			isOK = !pDctmDriver->BoardInit(Test_SlotNum);
			if (UserSelected_Enable_AllTests == true)
			{
					pDctmDriver->WaitWithSlotWrite(1000 * 20, Test_SlotNum);
			}
			else 
			{
				pDctmDriver->Wait(1);   // need to wait a minimum of 1 sec to allow AC DAC to warm up before making AC measurements
			}

			if (isOK == false)
			{
				dlogF.printf("Instrument Error: Could not initialize board slot: %d\n", Test_SlotNum);
				return( rtnBool );
			}

        // Initilize the DUT Board ( skip Test slots where the DUT Board can not be initialized)
			DUT_SlotNum = 0;  // TODO: make this a testtool variable
			if (DUT_SlotNum != 0  && DUT_SlotNum == Test_SlotNum)
        {
            pDctmBoard = pDctmDriver->GetBoard(DUT_SlotNum);
            // pDctmBoard -> SetCalibrated(CCV_NOT_RUN); // Do not load the FPGA with the Cal Factors
				isOK = !pDctmDriver->BoardInit(DUT_SlotNum);
				pDctmDriver->WaitWithSlotWrite(1000 * 20, Test_SlotNum);
				if (isOK == false)
            {
					dlogF.printf("Instrument Error: Could not initialize board slot: %d\n", DUT_SlotNum);
					return( rtnBool );
            }
        }

        // Tester configuration checks
        isOK = TesterConfigurationChecks();
			if (isOK == false)
			{
				dlogF.fail(DCV::SlotChannel{slot,0}, "Error: with Tester Configuration Checks");
				return( rtnBool );
        }

        // Perform BoardSafetyChecks Test.
        isOK = BoardSafetyChecks();
			if (isOK == false)
        {
				dlogF.printf("Instrument Error: BoardSafetyChecks board slot: %d\n", Test_SlotNum);
				return( rtnBool );
        }


        // Board/Slot Level Tests
        rtnBool &= Alive_BoardID();
        rtnBool &= Alive_EEProm();
        rtnBool &= Alive_FPGA();
        rtnBool &= Alive_Temperature();
        rtnBool &= Alive_Registers();
        rtnBool &= Alive_Memory();

        rtnBool &= Alive_InternalVoltages();
        rtnBool &= Alive_CratePowerVoltages();
        rtnBool &= ACPaths_ShuntRelayConnections();

        if (!g_sysPhx){
          rtnBool &= DCPresent_HP3458A();
          rtnBool &= DCPresent_MeterCable();
        }
        else{
        	 rtnBool &= DelayValidation(Test_SlotNum);
        	 rtnBool &= BusyValidation(Test_SlotNum);
        	 rtnBool &= ErrorValidation(Test_SlotNum);
        }

        // Iterate through all the board channels to Perform Tests
			for (Test_ChanNum = 1; Test_ChanNum <= numChans; Test_ChanNum++)
        {
            // Skip Channels not selected
				if (!IsUserSelectedChannel(Test_ChanNum)) continue;


            // Indicate Channel Number in DataViewer
				dlogF.printf("\n");
				dlogF.printf("-------------------------------------------\n");
				dlogF.printf("     Channel %d \n", Test_ChanNum);
				dlogF.printf("-------------------------------------------\n");
				dlogF.printf("\n");

            // Perform Tests if selected 
            // Each Test is responsible to determine if it is selected to execute.
            // Each Test is responsible for returning the board to the BoardInit condition.

            // DC Tests
            rtnBool &= DCPaths_IORelayConnections();
            rtnBool &= Ranges_DCSourceCoarseDac();
            rtnBool &= Ranges_DCSourceFineDac();
            rtnBool &= Ranges_DCSourceCommonModeDac();
            rtnBool &= Ranges_DCSourcePsuedoDiffOutput();
            rtnBool &= Ranges_DCSourceFullDiffOutput();
            rtnBool &= Differential_DCSourceCMRRDac();
            rtnBool &= Differential_DCSourceDigitalRamp();
            rtnBool &= Differential_DCSourceTrigger();
            rtnBool &= Differential_DCSourceNoise();
            rtnBool &= Differential_DCSourceSlewRateSettling();
            rtnBool &= Differential_DCSourceBuckRefDac();
            rtnBool &= Differential_DCSourceCurrentClamps();
            rtnBool &= Differential_DCMeasureCMRR();
            rtnBool &= Differential_DCMeasureFilters();
            rtnBool &= Differential_DCMeasureTrigger();
			if(!g_sysPhx)
            rtnBool &= Differential_DCMeasureClampedInputs();
            rtnBool &= Differential_DCMeasureLinearity();
            rtnBool &= Differential_DCMeasureNoise();
            rtnBool &= Differential_DCMeasureRanges();
            // AC Tests
            
            rtnBool &= ACPaths_AnalogBusRelayConnections();
            rtnBool &= ACPaths_NullRelayConnections();
            rtnBool &= ACMeter_Ranges();
			if(!g_sysPhx)
            rtnBool &= ACMeter_InputImpedance();
            rtnBool &= ACMeter_AlternateClocking();
            rtnBool &= ACMeter_SyncBus();
            rtnBool &= ACMeter_LowPassFilter();
            rtnBool &= ACMeter_Spectrum();
            rtnBool &= ACMeter_Null_Spectrum();
            rtnBool &= ACMeter_CMRR();
            rtnBool &= ACMeter_InputMode();
            rtnBool &= ACSource_Ranges_SineDAC();
            rtnBool &= ACSource_Ranges_CorrectionDAC();
            rtnBool &= ACSource_Ranges_ComModeDAC();
            rtnBool &= ACSource_Ranges_ComModeTrimDAC();
            rtnBool &= ACSource_HarmonicCorrection();

/*
//debug--------------
				isOK = BoardSafetyChecks();
				if (isOK == false)
				{
					dlogF.printf("Instrument Error: BoardSafetyChecks board slot: %d\n", Test_SlotNum);
					return( rtnBool );
				}
				else
				{
					dlogF.printf("Debug: BoardSafetyChecks board slot: %d\n", Test_SlotNum);
				}
//debug--------------
*/

            rtnBool &= ACSource_NotchFilter();
            rtnBool &= ACSource_LowPassFilter();
            rtnBool &= ACSource_SyncBus();
            rtnBool &= ACSource_OutputImpedance();
            rtnBool &= ACSource_ShortCircuitCurrent();
            rtnBool &= ACLoopBack_SamplingRates();
            rtnBool &= ACLoopBack_NullMode();
            rtnBool &= ACLoopBack_ComModeSource();
            rtnBool &= ACLoopBack_Spectrum();
			if (UserSelected_Enable_Paths_DUTIO)
	            rtnBool &= Paths_DUTIO();



            // Perform Factory Mode test only if selected
				if (UserSelected_FactoryTestMode == true)
            {
                // Indicate Start of Factory Mode Tests in DataViewer
					dlogF.printf("\n");
					dlogF.printf("-------------------------------------------\n");
					dlogF.printf("     Factory Mode  Tests\n");
					dlogF.printf("-------------------------------------------\n");
					dlogF.printf("\n");

                // TODO: If there are any special factory mode tests put them here.

                // Logging specs to a file
					pDCSpecs->ReportSpecs("/tmp/DCSpecsFile.txt");
					pACSpecs->ReportSpecs("/tmp/ACSpecsFile.txt");

            } // if( factoryMode

            // Get out of loop if operator presses Reset
				if (HasUserRequestedReset() == true)
            {
                break;
            }

        } // for( Test_ChanNum=

        // Restore Cal Factors
        pDctmBoard->SetCalibrated(slotCalState);

        // Set the DCTM default condition which includes turning ON the TRMD Servo if it was previously calibrated.
        pDctmDriver->SetDefault( Test_SlotNum);

        if(  slotCalState==CCV_PASSED )
        {
            // Wait for TRMD servo to approach the cal temperature
            int tau=100;  //seconds
            dlogF.printf( "\nTRMD Waiting %i seconds for thermal stability...\n", tau );
            for( int i=0; (i < tau) && !(IsTesterSimulated); i++ )
            {
                pDctmDriver->Wait(1.0);
                dlogF.printf( "." );
                // Get out of loop if operator presses Reset
                if ( HasUserRequestedReset()==true )
                {
                    break;
                }
            }
            dlogF.printf( "\n" );
        }

		} // if (StiIDriver::GetBoardType(Test_SlotNum) == TH_SLOT_DCTM)
	} // if (IsUserSelectedSlot(Test_SlotNum))

    // Determine the Test Pass/Fall Result
    rtnBool = dlogF.getTestResult();

    // Disable DiagCriteria break point support
    DiagCriteria::bp_disableBreakPts();

	//Delete created objects 
    if( pDlog != NULL) delete pDlog;
    if( pUtil != NULL) delete pUtil;
    if( pConnections != NULL) delete pConnections;
    if( pDCSpecs != NULL) delete pDCSpecs;
    if( pACSpecs != NULL) delete pACSpecs;
	if( pACInstrument != NULL) delete pACInstrument;
	//if( pUDlog != NULL) delete pUDlog;


    return( rtnBool ); 
} // dctm_ck::Execute */

//------------------------------------------------------------------------------
// Method: 			SsbaAbus1Abus2CalForceLo
// Description:		SSBA connections for connecting ABus1, ABus2, and Cal Force Lo.
// Preconditions:	
// Inputs:
// Return:
// Notes:
//------------------------------------------------------------------------------
//void dctm_ck::SsbaAbus1Abus2CalForceLo(unsigned int slot, bool connect)
//{
//    // Connections for connecting the OVI Ch1 force and sense to CAL_FORCE_LO
//    pSbaDriver->SetCalBusRelay(slot, SBA_RELAY_LO_FORCE_CAL, connect ? SBA_RELAY_CLOSE:SBA_RELAY_OPEN);   // K3
//    pSbaDriver->SetCalBusRelay(slot, SBA_RELAY_LO_FORCE_ANA1, connect ? SBA_RELAY_CLOSE:SBA_RELAY_OPEN);  // K8
//    pSbaDriver->SetCalBusRelay(slot, SBA_RELAY_LO_SENSE_ANA2, connect ? SBA_RELAY_CLOSE:SBA_RELAY_OPEN);  // K9
//
//    // OVI Ch1 force and sense lines are Kelvin on the SSBA 
//    pSbaDriver->SetKelvinRelay(slot, SBA_KELVIN_LO, connect ? SBA_RELAY_CLOSE:SBA_RELAY_OPEN);    // K0
//
//} // dctm_ck::SsbaAbus1Abus2CalForceLo(unsigned int slot, bool connect) */

//------------------------------------------------------------------------------
// Method: 			SsbaAbus3Abus4CalForceHi
// Description:		SSBA connections for connecting ABus3, ABus4, and Cal Force Hi.
// Preconditions:	
// Inputs:
// Return:
// Notes: 
//------------------------------------------------------------------------------
//void dctm_ck::SsbaAbus3Abus4CalForceHi(unsigned int slot, bool connect)
//{
//    // Connections for connecting the Pmu force and sense to CAL_FORCE_HI
//    pSbaDriver->SetCalBusRelay(slot, SBA_RELAY_HI_FORCE_CAL, connect ? SBA_RELAY_CLOSE:SBA_RELAY_OPEN);   // K4
//    pSbaDriver->SetCalBusRelay(slot, SBA_RELAY_HI_FORCE_ANA3, connect ? SBA_RELAY_CLOSE:SBA_RELAY_OPEN);  // K12
//    pSbaDriver->SetCalBusRelay(slot, SBA_RELAY_HI_SENSE_ANA4, connect ? SBA_RELAY_CLOSE:SBA_RELAY_OPEN);  // K13
//
//    // OVI  Ch2 force and sense lines are Kelvin on the SSBA 
//    pSbaDriver->SetKelvinRelay(slot, SBA_KELVIN_HI, connect ? SBA_RELAY_CLOSE:SBA_RELAY_OPEN);    // K1
//
//} // dctm_ck::SsbaAbus3Abus4CalForceHi(unsigned int slot, bool connect) */

//------------------------------------------------------------------------------
// Method: 			SsbaAbus1CalForceHiLo
// Description:		SSBA connections for connecting ABus1, Cal Force Hi, and Cal Force Lo.
// Preconditions:	
// Inputs:
// Return:
// Notes:
//------------------------------------------------------------------------------
//void dctm_ck::SsbaAbus1CalForceHiLo(unsigned int slot, bool connect)
//{
//    pSbaDriver->SetCalBusRelay(SbaSlot, SBA_RELAY_LO_FORCE_CAL, connect ? SBA_RELAY_CLOSE:SBA_RELAY_OPEN);   // K3
//    pSbaDriver->SetCalBusRelay(SbaSlot, SBA_RELAY_HI_FORCE_CAL, connect ? SBA_RELAY_CLOSE:SBA_RELAY_OPEN);   // K4
//    pSbaDriver->SetCalBusRelay(SbaSlot, SBA_RELAY_LO_FORCE_ANA1, connect ? SBA_RELAY_CLOSE:SBA_RELAY_OPEN);  // K8
//    pSbaDriver->SetCalBusRelay(SbaSlot, SBA_RELAY_HI_FORCE_ANA1, connect ? SBA_RELAY_CLOSE:SBA_RELAY_OPEN);  // K10
//
//} // dctm_ck::SsbaAbus1CalForceHiLo(unsigned int slot, bool connect) */

//------------------------------------------------------------------------------
// Method: 			SsbaAbus1Gnd
// Description:		SSBA connections for connecting ABus1 and Gnd.
// Preconditions:	
// Inputs:
// Return:
// Notes: 
//------------------------------------------------------------------------------
//void dctm_ck::SsbaAbus1Gnd(unsigned int slot, bool connect)
//{
//    pSbaDriver->SetCalBusRelay(SbaSlot, SBA_RELAY_LO_FORCE_ANA1, connect ? SBA_RELAY_CLOSE:SBA_RELAY_OPEN);  // K8
//    pSbaDriver->SetCalBusRelay(SbaSlot, SBA_RELAY_LO_FORCE_GND, connect ? SBA_RELAY_CLOSE:SBA_RELAY_OPEN);   // K14
//
//} // dctm_ck::SsbaAbus1Gnd(unsigned int slot, bool connect) */

//------------------------------------------------------------------------------
// Method: 			SsbaAbus2Abus4Gnd
// Description:		SSBA connections for connecting ABus2, Abus4, and Gnd.
// Preconditions:	
// Inputs:
// Return:
// Notes:
//------------------------------------------------------------------------------
//void dctm_ck::SsbaAbus2Abus4Gnd(unsigned int slot, bool connect)
//{
//    pSbaDriver->SetCalBusRelay(SbaSlot, SBA_RELAY_LO_SENSE_ANA2, connect ? SBA_RELAY_CLOSE:SBA_RELAY_OPEN);  // K9
//    pSbaDriver->SetCalBusRelay(SbaSlot, SBA_RELAY_HI_SENSE_ANA2, connect ? SBA_RELAY_CLOSE:SBA_RELAY_OPEN);  // K11
//    pSbaDriver->SetCalBusRelay(SbaSlot, SBA_RELAY_HI_SENSE_ANA4, connect ? SBA_RELAY_CLOSE:SBA_RELAY_OPEN);  // K13
//    pSbaDriver->SetCalBusRelay(SbaSlot, SBA_RELAY_LO_SENSE_GND, connect ? SBA_RELAY_CLOSE:SBA_RELAY_OPEN);   // K15
//
//} // dctm_ck::SsbaAbus2Abus4Gnd(unsigned int slot, bool connect) */

//------------------------------------------------------------------------------
// Method: 			SsbaAbus1Abus3Gnd
// Description:		SSBA connections for connecting ABus1, Abus3, and Gnd.
// Preconditions:	
// Inputs:
// Return:
// Notes:
//------------------------------------------------------------------------------
//void dctm_ck::SsbaAbus1Abus3Gnd(unsigned int slot, bool connect)
//{
//    pSbaDriver->SetCalBusRelay(SbaSlot, SBA_RELAY_LO_FORCE_ANA1, connect ? SBA_RELAY_CLOSE:SBA_RELAY_OPEN);  // K8
//    pSbaDriver->SetCalBusRelay(SbaSlot, SBA_RELAY_HI_FORCE_ANA1, connect ? SBA_RELAY_CLOSE:SBA_RELAY_OPEN);  // K10
//    pSbaDriver->SetCalBusRelay(SbaSlot, SBA_RELAY_HI_FORCE_ANA3, connect ? SBA_RELAY_CLOSE:SBA_RELAY_OPEN);  // K12
//    pSbaDriver->SetCalBusRelay(SbaSlot, SBA_RELAY_LO_FORCE_GND, connect ? SBA_RELAY_CLOSE:SBA_RELAY_OPEN);   // K14
//
//} // dctm_ck::SsbaAbus1Abus3Gnd(unsigned int slot, bool connect) */


//------------------------------------------------------------------------------
// Method: 			SetDCTMWaveformAndGetACMeasureArray
// Description:		Checks the AC Meter Range and offsets in Diff and Pseudo
//                  Parameters:
//                              int WaveFormType,            0 =sineWave,1=Squarewave ,2 = triangle,3 =impulse,4 noise
//                              UINT OviSlot,  
//                              UINT Ovi_Chan,
//                              double Period,               period of the waveform in uS
//                              double NumofPeriods          Number of periods
//                              double Amplitude,            pk pk amplitude of waveform
//                              int DCTM_Samples,            Number of samples to take
//                              double *dataArray,           Returned data array
//                              SYNCBUS_LINE syncbusline    
//                              int delay                    Delay before starting waveform
// 
// 
// Preconditions:
//                  UserSelected_AC_Meter_Ranges
//                  Calibrated OVI
// Inputs:          None
// Return:          true = all parameters pass
//                  false = a parameters failed
// Notes:
//------------------------------------------------------------------------------

bool dctm_ck::SetDCTMWaveformAndGetACMeasureArray(int WaveFormType, UINT Ovi_Chan,double Period,double NumofPeriods,double Amplitude, int DCTM_Samples,double *dataArray,SYNCBUS_LINE syncbusline,int delay)
{
    bool overrange[4]; 
    bool retVal=false;
    DiagCriteriaFlt dlogF;
    //set up and enable the OVI
    //pOviDriver->BoardInit(OviSlot);
	//	pDctmDriver->WaitWithSlotWrite(1000 * 5, Test_SlotNum);

//    double gs_testArray[65536];
    int MaxPoints =256;
    int waittime;
    double stepsize=0;
//remove below for AC
//    double lowMeterArray[65536];
//    double sourceValRet[65536];


    STISTATUS stiStat = STISTATUS_OK;



// /*
//
//    pOviDriver->SetVoltage(OviSlot, Ovi_Chan, 0, 0.005, -0.005);
//    switch ( ConnectionMode )
//    {
//        case BACKPLANE_MODE:
//        case BACKPLANEHCLB_MODE:
//            pOviDriver->Connect(OviSlot, Ovi_Chan, VI_LOCAL);
//            break;
//        case ONBOARD_MODE:
//        default:
//            pOviDriver->ConnectAnalog(OviSlot, Ovi_Chan, VI_LOCAL);
//            break;
//    }
//    pOviDriver->ConnectLocalGroundSense (OviSlot, VI_RELAY_CLOSE); 
// */
    // pDctmDriver->SetDCSrcDiffMode (Test_SlotNum, Test_ChanNum, DCTM_DSRC_DIFF_MODE_PSEUDO);
    pDctmDriver->SetDCSrcRange(Test_SlotNum, Test_ChanNum,Amplitude);
    pDctmDriver->SetDCSrcOutput (Test_SlotNum, Test_ChanNum, 0.0);
    pDctmDriver->SetDCSrcOffset (Test_SlotNum, Test_ChanNum, 0.0);

//select wave form and fill array
//    int x = 0;
    switch (WaveFormType)
    {
        case 0://sine wave
            MaxPoints=256;//number of points in each sine period
            for ( int n =0; n<MaxPoints; n++)
                gs_testArray[n]=Amplitude*(sin(2*M_PI*n/MaxPoints));
            waittime=(int)(Period/MaxPoints);
            break;
        case 1://square wave
            gs_testArray[0]= Amplitude;
            gs_testArray[1]= -Amplitude;
            waittime=int(Period/2);
            MaxPoints= 2;  
            break;
        case 2://Triangle 
            MaxPoints=256;//number of points in each sine period
            gs_testArray[0]=0;
            stepsize = 4*Amplitude/MaxPoints;
            for ( int n =1; n<MaxPoints/4; n++)
                gs_testArray[n]= gs_testArray[n-1]+stepsize;
            for ( int n =(int)(MaxPoints/4); n<3*MaxPoints/4; n++)
                gs_testArray[n]= gs_testArray[n-1]-stepsize;
            for ( int n =(int)(3*MaxPoints/4); n< MaxPoints; n++)
                gs_testArray[n]= gs_testArray[n-1]+stepsize;                   
            waittime=(int)(Period/MaxPoints);
            break;
        case 3://Impulse
            MaxPoints=256;//number of points in each period
            for ( int n =0; n<MaxPoints; n++)
                gs_testArray[n]= 0;
            gs_testArray[int(MaxPoints/2)]= Amplitude;
            waittime =0;
            break;
        case 4://noise 
            srand ( time(NULL) );
            MaxPoints =1048;
			{
            unsigned int s = time(NULL);
            for (int n =0; n<MaxPoints; n++)
                gs_testArray[n]=((double(rand_r(&s) % 32768)/32768.0)*Amplitude -Amplitude/2);
			}
            waittime =32;
            Period =1;
            break;
        default://DC
            MaxPoints =1;
            gs_testArray[0]=Amplitude;
            waittime =DCTM_Samples;
            Period =1;
            break;
    }//end case

    //for DC Meter
    //meter over range test
    // Use selftest triggers to get data;
    //           pDctmDriver->SetDCMsrCapture(Test_SlotNum, Test_ChanNum, 1, DCTM_DMSR_CAPTURE_MODE_ACQUIRE,DCTM_Samples,0.000010);
    //           pDctmDriver->StartDCMsr(Test_SlotNum, Test_ChanNum,SYNCBUS_LINE_DISABLED,1,(double)DCTM_Samples * 0.000001);
    //           pOviDriver->WaitWithSlotWrite(100, Test_SlotNum);


    //setup acmeasure
    pDctmDriver->SetACMsrCapture (Test_SlotNum, Test_ChanNum, DCTM_Samples );
    pDctmDriver->SetACMsrSampleRate (Test_SlotNum,DCTM_AMSR_SAMPLE_RATE_MAX);

    //**************           Start of sequencer record       *************
    //pSbaDriver->ClearSequencer();
    tester->ClearSequencer();
    //pSbaDriver->StartSequenceRecording("OVI_Wave");
    tester->StartSequenceRecording("OVI_Wave");
    //Start DCTM
    pDctmDriver->GenerateDCSelfTestTriggers(Test_SlotNum,Test_ChanNum);
	tester->SequenceWait( delay * 1.0e-6 );


    for ( unsigned int m =0; m<NumofPeriods; m++)
        for (  int n =0; n<MaxPoints; n++)
        {
            pDctmDriver->SetDCSrcOutput(Test_SlotNum, Test_ChanNum,gs_testArray[n]);
			tester->SequenceWait( waittime * 1.0e-6 );
        }
    //pSbaDriver->EndSequenceRecording(); 
    tester->EndSequenceRecording();
    pDctmDriver->StartACMsr (Test_SlotNum, Test_ChanNum, SYNCBUS_LINE_DISABLED);
    //pSbaDriver->StartSequence("OVI_Wave");
    tester->StartSequence("OVI_Wave");
    //pSbaDriver->WaitForSequencer();
    tester->WaitForSequencer();

//pDctmDriver->ReadDCMsrCapture(Test_SlotNum, Test_ChanNum,&dataArray[0],&lowMeterArray[0],&sourceValRet[0],0.1,&overrange[0]);

//pDctmDriver->SetDebug(DCTM_DEBUG_DATA);
    stiStat=pDctmDriver->ReadACMsrCapture (Test_SlotNum, Test_ChanNum, dataArray,1.0,&overrange[0]);
//pDctmDriver->SetDebug(DCTM_DEBUG_OFF);

    if ( stiStat==STISTATUS_WARNING)
    {
        dlogF.printf("Fail: STISTATUS_WARNING");
        retVal=false;
    }
    else if ( stiStat==STISTATUS_ERROR)
    {
        dlogF.printf("Fail: STISTATUS_ERROR");
        retVal=false;
    }
/*
    if (overrange[0] || overrange[1])
    {
        dlogF.printf("**** ERROR:AC Meter Over Range ****\n");
        retVal = true;
    }
*/
    return( retVal );

}


//---------------------------------------------------------------------------------------------------------------------
// Set_Meter_Config
//---------------------------------------------------------------------------------------------------------------------
void dctm_ck::Set_Meter_Config_Voltage_DC(double voltage)
{
  double scale;

  voltage *= (voltage < 0.0 ? -1.0 : 1.0);
  DcvMeter::Measure_Range scale_volt;
  
  if (voltage < 0.110)
  {
      scale = 0.1;
      scale_volt = DcvMeter::DCVM_100_MILLI_V;
  }
  else if(voltage < 1.10)
  {
      scale = 1.0;
      scale_volt = DcvMeter::DCVM_1_V;
  }
  else if(voltage < 11.0)
  {
      scale = 10.0;
      scale_volt = DcvMeter::DCVM_10_V;
  }
  else
  {
      scale = 100.0;
      scale_volt = DcvMeter::DCVM_100_V;
  }

  g_dcv_meter->set_meter_config(DcvMeter::DCVM_VOLTS_DC, scale_volt, DcvMeter::DCVM_FAST_RATE, 0.00001*scale);

}; // end Set_Meter_Config()

//------------------------------------------------------------------------------
// Method: 			ReadDctmDCMeter
// Description:		Reads the DCTM meters(high and low) and returns 1 reading for each
// Preconditions:	Test_SlotNum, Test_ChanNum

// Inputs:			Number of samples, Meter Range default = 11.0V
//                  
// Return:			High meter array, Low meter Array, 
// Notes:           
//------------------------------------------------------------------------------
bool dctm_ck::ReadDctmDCMeter(double* hiMeter, double* loMeter, int numAverages, double range )
{

    DiagCriteriaFlt dlogF;           // datalogger class
    bool         retVal = false;
    double          beforeDelay = 1e-6;                         
//    double          betweenDelay = double(numAverages+2)*1e-3;               
    unsigned int    numPoints = 1;                             
    unsigned int    numTriggers = 1;        // number of averages to take
    double          measureWait = 1.0;      // timeout (betweenDelay * numPoints)*1.05;
    bool            overrange[4]; 
    double          sourceValRet;
    double          hiMeterVal;
    double          loMeterVal;
    STISTATUS       stiStatus = STISTATUS_ERROR;

    // Setup the DCTM Meter
    pDctmDriver->SetDCMsrRange( Test_SlotNum, Test_ChanNum, range);
    pDctmDriver->SetDCMsrCapture (Test_SlotNum, Test_ChanNum, numPoints, DCTM_DMSR_CAPTURE_MODE_AVERAGE, numAverages, beforeDelay); 
    pDctmDriver->StartDCMsr(Test_SlotNum, Test_ChanNum, SYNCBUS_LINE_DISABLED, numTriggers, 2.0e-6);
    pDctmDriver->WaitWithSlotWrite(1000, Test_SlotNum);
    pDctmDriver->GenerateDCSelfTestTriggers(Test_SlotNum, Test_ChanNum);
    pDctmDriver->WaitWithSlotWrite(1000, Test_SlotNum);

    // Read Back the data form the meter Mh-Ml + SS
    stiStatus = pDctmDriver->ReadDCMsrCapture(Test_SlotNum, Test_ChanNum, &hiMeterVal, &loMeterVal, &sourceValRet, measureWait, &overrange[0]);
    *hiMeter = hiMeterVal;
    *loMeter = loMeterVal;

    pDctmDriver->StopDCMsr( Test_SlotNum, Test_ChanNum);        
    if ( stiStatus==STISTATUS_WARNING)
    {
        dlogF.printf("Fail: Meter Timeout during ReadDCMsrCapture, Slot %i, Chan %i \n",  Test_SlotNum, Test_ChanNum);
    }
    for (short flag = 0 ; flag < 4 ; flag++)
        if (overrange[flag])
        {
            dlogF.printf("**** ERROR: Meter Over Range , Slot %i, Chan %i ****\n", Test_SlotNum, Test_ChanNum);
            retVal = true;
        }

    return( retVal );
} // dctm_ck::ReadDctmDCMeter

//------------------------------------------------------------------------------
// Method: 			CorrectHarmForNotch
// Description:		Correct for Notch gain curve -- harmonics 2-5 are compensated here.
// Preconditions:	

// Inputs:			notchEnum, fundBin, freqMagDataArray, freqDataLen
//                  
// Return:			true on success 
// Notes:           freqMagDataArray is passed in and harmonic bins are corrected for the notch
//------------------------------------------------------------------------------
bool dctm_ck::CorrectHarmForNotch( DCTM_ASRC_NOTCH notchEnum, int fundBin, double* freqMagDataArray, unsigned int freqDataLen )
{
    bool rtnBool = true;
    int    harmIdx = 0;
    double harmonicRatio1k[4] = { 0.354105936,0.554577304,0.680532304,0.761936852};
    double harmonicRatio10k[4] = { 0.332323485,0.510193675,0.611574883,0.645198375};

    if( freqDataLen == 0)
        rtnBool = false;

    for( unsigned int bin=fundBin*2; bin<freqDataLen && harmIdx<4; bin++ )
    {
        // skip all but harmonics 2 thru 5
        if( (bin%fundBin==1)  )
        {
            if(notchEnum==DCTM_ASRC_NOTCH_1KHZ)
            {
                freqMagDataArray[bin] /= harmonicRatio1k[harmIdx];
            }
            else
            {
                freqMagDataArray[bin] /= harmonicRatio10k[harmIdx];
            }
            harmIdx++;
        } // if
    } // for( bin
    return( rtnBool);
}
