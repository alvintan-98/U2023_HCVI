
/*************************************************************************\
* (c) Copyright 2002-2012, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

/////////////////////////////////////////////////////////////////////////////////////
/// \file     RFNH_Check.cpp
/// \brief    
//            
/// 
/////////////////////////////////////////////////////////////////////////////////////


#include "RFNH_Check.h"

using namespace LTXC;
using namespace LTXC::DCVAPI;

extern   bool bEnableAllTests;

extern   bool bEnableFPGATests;
extern   bool bEnableDIGHBFpgaRevCheck;
extern   bool bEnableDIGHBTemperatureCheck;
extern   bool bEnableDIGHBPowerMonitorsCheck;
extern   bool bEnableDIGHBRegistersCheck;
extern   bool bEnableDIGHBMemoryCheck;
extern   bool bEnableDIGHBAdcCheck;
extern   bool bEnableDIGHBConnectionCheck;  
extern   bool bEnableDIGHBSamplesCheck;
extern   bool bEnableDIGHBFiltersCheck;
extern   bool bEnableDIGHBSyncBusCheck;
extern   bool bEnableBaseBandMemoryCheck;
extern   bool bEnablePowerStatsCheck;
extern   bool bEnableSynthAdcCheck;
extern   bool bEnableAwgAdcCheck;
extern   bool bEnableSourceAdcCheck;
extern   bool bEnableFemRmsDetectorCheck;
extern   bool bEnableDigADCBitsCheck;
extern   bool bEnableDigBBOffsetGainCheck;
extern   bool bEnableDigIFCheck;
extern   bool bEnableLBInternalParallelCheck;
extern   bool bEnableLBInternalParallelPhaseNoiseCheck;
extern   bool bEnableLBInternalSingleCheck;
extern   bool bEnableAwgIQCableCheck;
extern   bool bEnableSourceAndAWGFiltersCheck;
extern   bool bEnableHighPassFiltersCheck;
extern   bool bEnableIOCheck;
extern   bool bDisableIOCheck;

extern   bool bExtendedMemoryCheck;
extern   bool bDigPhaseLevelCheck;
extern   bool bEnablePlots;
extern   bool bNhTrace;

// Show additional information in the dataviewer window,
// if the environment variable is set to non-zero
static bool debugPrint()
{
	// static causes local variable to be "set on first call".
	// After first call, change this variable in the debugger
	static bool debug_enable = (getenv("LTXC_DEBUG_RFHF_CHECK") != 0);
	return debug_enable;
      

}

/******************************************************************************
 *    Implementation of class member functions
 *****************************************************************************/

// InitParams is intended for initializing task data, such as characterization
// parameters.  It is called once per session.
void RFNH_Check::InitParams(const utl_IPinML& iPins)
{
    if( debugPrint()) std::cout << "RFNH_Check::InitParams(const utl_IPinML& iPins)" << std::endl; 

StringS OpvarString;
   OpvarString = "RFNH_Enable_all_Tests";
   DiagSupportAPI::AddCharParameter(OpvarString,"True Enables All RFNH Checker tests",true);

    OpvarString = "RFNH_Enable_FPGA_Test";
    DiagSupportAPI::AddCharParameter(OpvarString,"True Enables RFNH FPGA Check",false);
    OpvarString = "RFNH_Enable_DIGHBFpgaRevCheck";
    DiagSupportAPI::AddCharParameter(OpvarString,"True Enables DIGHB FPGA Revision Check",false);
    OpvarString = "RFNH_Enable_DIGHBTemperatureCheck";
    DiagSupportAPI::AddCharParameter(OpvarString,"True Enables DIGHB Temperature Check",false);
    OpvarString = "RFNH_Enable_DIGHBPowerMonitorsCheck";
    DiagSupportAPI::AddCharParameter(OpvarString,"True Enables DIGHB PowerMonitors Check",false);
    OpvarString = "RFNH_Enable_DIGHBRegistersCheck";
    DiagSupportAPI::AddCharParameter(OpvarString,"True Enables DIGHB Registers Check",false);
    OpvarString = "RFNH_Enable_DIGHBMemoryCheck";
    DiagSupportAPI::AddCharParameter(OpvarString,"True Enables DIGHB Memory Check",false);
    OpvarString = "RFNH_Enable_DIGHBAdcCheck";
    DiagSupportAPI::AddCharParameter(OpvarString,"True Enables DIGHB ADC Check",false);
    OpvarString = "RFNH_Enable_DIGHBConnectionCheck";
    DiagSupportAPI::AddCharParameter(OpvarString,"True Enables DIGHB Connection Check",false);
    OpvarString = "RFNH_Enable_DIGHBSamplesCheck";
    DiagSupportAPI::AddCharParameter(OpvarString,"True Enables DIGHB Samples Check",false);
    OpvarString = "RFNH_Enable_DIGHBFiltersCheck";
    DiagSupportAPI::AddCharParameter(OpvarString,"True Enables DIGHB Filters Check",false);
    OpvarString = "RFNH_Enable_DIGHBSyncBusCheck";
    DiagSupportAPI::AddCharParameter(OpvarString,"True Enables DIGHB SyncBus Check",false);
    OpvarString = "RFNH_Enable_BaseBandMemoryCheck";
    DiagSupportAPI::AddCharParameter(OpvarString,"True Enables Base Band Memory Check",false);
    OpvarString = "-----Extend_BaseBandMemoryCheck";
    DiagSupportAPI::AddCharParameter(OpvarString,"True Enables Base Band Extended Memory Check",false);
    OpvarString = "RFNH_Enable_PowerStatsCheck";
    DiagSupportAPI::AddCharParameter(OpvarString,"True Enables Power Stats Check",false);
    OpvarString = "RFNH_Enable_SynthAdcCheck";
    DiagSupportAPI::AddCharParameter(OpvarString,"True Enables Synth Adc Check",false);
    OpvarString = "RFNH_Enable_AwgAdcCheck";
    DiagSupportAPI::AddCharParameter(OpvarString,"True Enables Awg Adc Check",false);
    OpvarString = "RFNH_Enable_SourceAdcCheck";
    DiagSupportAPI::AddCharParameter(OpvarString,"True Enables Source Adc Check",false);
    OpvarString = "RFNH_Enable_FemRmsDetectorCheck";
    DiagSupportAPI::AddCharParameter(OpvarString,"True Enables Fem Rms Detector Check",false);
    OpvarString = "RFNH_Enable_DigADCBitsCheck";
    DiagSupportAPI::AddCharParameter(OpvarString,"True Enables Dig ADC Bits Check",false);
    OpvarString = "RFNH_Enable_DigBBOffsetGainCheck";
    DiagSupportAPI::AddCharParameter(OpvarString,"True Enables Dig Base band Offset Gain Check",false);
    OpvarString = "RFNH_Enable_DigIFCheck";
    DiagSupportAPI::AddCharParameter(OpvarString,"True Enables Dig IF Check",false);
    OpvarString = "RFNH_Enable_LBInternalParallelCheck";
    DiagSupportAPI::AddCharParameter(OpvarString,"True Enables Loop Back Internal Parallel Check",false);
    OpvarString = "RFNH_LBInternalParallelPhaseNoiseCheck";
    DiagSupportAPI::AddCharParameter(OpvarString,"True Enables Loop Back Internal Parallel Phase Noise Check",false);
    OpvarString = "RFNH_LBInternalSingleCheck";
    DiagSupportAPI::AddCharParameter(OpvarString,"True Enables Loop Back Internal Single Check",false);
    OpvarString = "RFNH_Enable_AwgIQCableCheck";
    DiagSupportAPI::AddCharParameter(OpvarString,"True Enables Awg IQ Cable Check",false);
    OpvarString = "RFNH_Enable_SourceAndAWGFiltersCheck";
    DiagSupportAPI::AddCharParameter(OpvarString,"True Enables Source And AWG Filters Check",false);
    OpvarString = "RFNH_Enable_HighPassFiltersCheck";
    DiagSupportAPI::AddCharParameter(OpvarString,"True Enables High Pass Filters Check",false);
    OpvarString = "RFNH_Enable_IOCheck";
    DiagSupportAPI::AddCharParameter(OpvarString,"True Enables IO Check",false);
    OpvarString = "RFNH_Disable_IOCheck";
    DiagSupportAPI::AddCharParameter(OpvarString,"True Disables IO Check. Usefull for looping checker without Loadboard. -- Overrides Enable",false);

    OpvarString = "Dig Phase and Level";
    DiagSupportAPI::AddCharParameter(OpvarString,"True Enables Dig Phase and Level Check",false);
    OpvarString = "Enable_Plots";
    DiagSupportAPI::AddCharParameter(OpvarString,"True Enables Plots",false);
    OpvarString = "NH_Trace";
    DiagSupportAPI::AddCharParameter(OpvarString,"Send debug trace information to the dataviewer",false);
}


// Setup is intended for initializing hardware. 
// It is called once per task execution.
void RFNH_Check::TaskSetup(const utl_IPinML& iPins)
{

   if (debugPrint()) std::cout << "RFNH_Check::TaskSetup(const utl_IPinML& iPins)" << std::endl;
    RF.Initialize(); 
}

// Execute is the "meat" of the task.  This is where measurements are made,
// and results are datalogged.
LTXC::DCVAPI::DiagStatus RFNH_Check::Execute(const utl_IPinML& iPins)
{
        bool dlogPassed;
	using namespace UTL;
	if (debugPrint()) std::cout << "RFNH_Check::Execute()" << std::endl;
	
	// Display test title once, before starting the pin loop, to init the summary.
	// Following the title is the testID offset, and maximum test ID number.
	// The datalogger will add the offset to all testID's datalogged by this task.
	// All testID's must fall within the range.
	//DLOG::DLogTestTitle("Example VI Diag: Voltage Measure", 100000, 200000);
	// Checking accessability of 3rd party physical driver objects from 
	// 3rd party diags library.

bEnableAllTests = true;
bEnableFPGATests = false;
    bEnableDIGHBFpgaRevCheck = false;
    bEnableDIGHBTemperatureCheck = false;
    bEnableDIGHBPowerMonitorsCheck = false;
    bEnableDIGHBRegistersCheck = false;
    bEnableDIGHBMemoryCheck = false;
    bEnableDIGHBAdcCheck = false;
    bEnableDIGHBConnectionCheck = false;
    bEnableDIGHBSamplesCheck = false;
    bEnableDIGHBFiltersCheck = false;
    bEnableDIGHBSyncBusCheck = false;
    bEnableBaseBandMemoryCheck = false;
    bEnablePowerStatsCheck = false;
    bEnableSynthAdcCheck = false;
    bEnableAwgAdcCheck = false;
    bEnableSourceAdcCheck = false;
    bEnableFemRmsDetectorCheck = false;
    bEnableDigADCBitsCheck = false;
    bEnableDigBBOffsetGainCheck = false;
    bEnableDigIFCheck = false;
    bEnableLBInternalParallelCheck = false;
    bEnableLBInternalParallelPhaseNoiseCheck = false;
    bEnableLBInternalSingleCheck = false;
    bEnableAwgIQCableCheck = false;
    bEnableSourceAndAWGFiltersCheck = false;
    bEnableHighPassFiltersCheck = false;
    bEnableIOCheck = false;
    bDisableIOCheck = false;

        StringS OpvarString;
	  BoolS  UseOpToolOpVars = !(tr_sp->GetSmcPid() > 0); 
        if (!UseOpToolOpVars)
        {
           OpvarString = "RFNH_Enable_all_Tests";
           if( !DiagSupportLib::GetCharParameter(OpvarString, bEnableAllTests)) std::cout << "Error Could not read " << OpvarString << std::endl; 

           OpvarString = "RFNH_Enable_FPGA_Test";
           if( !DiagSupportLib::GetCharParameter(OpvarString, bEnableFPGATests)) std::cout << "Error Could not read " << OpvarString << std::endl; 
           OpvarString = "RFNH_Enable_DIGHBFpgaRevCheck";
           if( !DiagSupportLib::GetCharParameter(OpvarString, bEnableDIGHBFpgaRevCheck)) std::cout << "Error Could not read " << OpvarString << std::endl; 
           OpvarString = "RFNH_Enable_DIGHBTemperatureCheck";
           if( !DiagSupportLib::GetCharParameter(OpvarString, bEnableDIGHBTemperatureCheck)) std::cout << "Error Could not read " << OpvarString << std::endl; 
           OpvarString = "RFNH_Enable_DIGHBPowerMonitorsCheck";
           if( !DiagSupportLib::GetCharParameter(OpvarString, bEnableDIGHBPowerMonitorsCheck)) std::cout << "Error Could not read " << OpvarString << std::endl; 
           OpvarString = "RFNH_Enable_DIGHBRegistersCheck";
           if( !DiagSupportLib::GetCharParameter(OpvarString, bEnableDIGHBRegistersCheck)) std::cout << "Error Could not read " << OpvarString << std::endl; 
           OpvarString = "RFNH_Enable_DIGHBMemoryCheck";
           if( !DiagSupportLib::GetCharParameter(OpvarString, bEnableDIGHBMemoryCheck)) std::cout << "Error Could not read " << OpvarString << std::endl; 
           OpvarString = "RFNH_Enable_DIGHBAdcCheck";
           if( !DiagSupportLib::GetCharParameter(OpvarString, bEnableDIGHBAdcCheck)) std::cout << "Error Could not read " << OpvarString << std::endl; 
           OpvarString = "RFNH_Enable_DIGHBConnectionCheck";
           if( !DiagSupportLib::GetCharParameter(OpvarString, bEnableDIGHBConnectionCheck)) std::cout << "Error Could not read " << OpvarString << std::endl; 
           OpvarString = "RFNH_Enable_DIGHBSamplesCheck";
           if( !DiagSupportLib::GetCharParameter(OpvarString, bEnableDIGHBSamplesCheck)) std::cout << "Error Could not read " << OpvarString << std::endl; 
           OpvarString = "RFNH_Enable_DIGHBFiltersCheck";
           if( !DiagSupportLib::GetCharParameter(OpvarString, bEnableDIGHBFiltersCheck)) std::cout << "Error Could not read " << OpvarString << std::endl; 
           OpvarString = "RFNH_Enable_DIGHBSyncBusCheck";
           if( !DiagSupportLib::GetCharParameter(OpvarString, bEnableDIGHBSyncBusCheck)) std::cout << "Error Could not read " << OpvarString << std::endl; 
           OpvarString = "RFNH_Enable_BaseBandMemoryCheck";
           if( !DiagSupportLib::GetCharParameter(OpvarString, bEnableBaseBandMemoryCheck)) std::cout << "Error Could not read " << OpvarString << std::endl; 
           OpvarString = "RFNH_Enable_PowerStatsCheck";
           if( !DiagSupportLib::GetCharParameter(OpvarString, bEnablePowerStatsCheck)) std::cout << "Error Could not read " << OpvarString << std::endl; 
           OpvarString = "RFNH_Enable_SynthAdcCheck";
           if( !DiagSupportLib::GetCharParameter(OpvarString, bEnableSynthAdcCheck)) std::cout << "Error Could not read " << OpvarString << std::endl; 
           OpvarString = "RFNH_Enable_AwgAdcCheck";
           if( !DiagSupportLib::GetCharParameter(OpvarString, bEnableAwgAdcCheck)) std::cout << "Error Could not read " << OpvarString << std::endl; 
           OpvarString = "RFNH_Enable_SourceAdcCheck";
           if( !DiagSupportLib::GetCharParameter(OpvarString, bEnableSourceAdcCheck)) std::cout << "Error Could not read " << OpvarString << std::endl; 
           OpvarString = "RFNH_Enable_FemRmsDetectorCheck";
           if( !DiagSupportLib::GetCharParameter(OpvarString, bEnableFemRmsDetectorCheck)) std::cout << "Error Could not read " << OpvarString << std::endl; 
           OpvarString = "RFNH_Enable_DigADCBitsCheck";
           if( !DiagSupportLib::GetCharParameter(OpvarString, bEnableDigADCBitsCheck)) std::cout << "Error Could not read " << OpvarString << std::endl; 
           OpvarString = "RFNH_Enable_DigBBOffsetGainCheck";
           if( !DiagSupportLib::GetCharParameter(OpvarString, bEnableDigBBOffsetGainCheck)) std::cout << "Error Could not read " << OpvarString << std::endl; 
           OpvarString = "RFNH_Enable_DigIFCheck";
           if( !DiagSupportLib::GetCharParameter(OpvarString, bEnableDigIFCheck)) std::cout << "Error Could not read " << OpvarString << std::endl; 
           OpvarString = "RFNH_Enable_LBInternalParallelCheck";
           if( !DiagSupportLib::GetCharParameter(OpvarString, bEnableLBInternalParallelCheck)) std::cout << "Error Could not read " << OpvarString << std::endl; 
           OpvarString = "RFNH_LBInternalParallelPhaseNoiseCheck";
           if( !DiagSupportLib::GetCharParameter(OpvarString, bEnableLBInternalParallelPhaseNoiseCheck)) std::cout << "Error Could not read " << OpvarString << std::endl; 
           OpvarString = "RFNH_LBInternalSingleCheck";
           if( !DiagSupportLib::GetCharParameter(OpvarString, bEnableLBInternalSingleCheck)) std::cout << "Error Could not read " << OpvarString << std::endl; 
           OpvarString = "RFNH_Enable_AwgIQCableCheck";
           if( !DiagSupportLib::GetCharParameter(OpvarString, bEnableAwgIQCableCheck)) std::cout << "Error Could not read " << OpvarString << std::endl; 
           OpvarString = "RFNH_Enable_SourceAndAWGFiltersCheck";
           if( !DiagSupportLib::GetCharParameter(OpvarString, bEnableSourceAndAWGFiltersCheck)) std::cout << "Error Could not read " << OpvarString << std::endl; 
           OpvarString = "RFNH_Enable_HighPassFiltersCheck";
           if( !DiagSupportLib::GetCharParameter(OpvarString, bEnableHighPassFiltersCheck)) std::cout << "Error Could not read " << OpvarString << std::endl; 
           OpvarString = "RFNH_Enable_IOCheck";
           if( !DiagSupportLib::GetCharParameter(OpvarString, bEnableIOCheck)) std::cout << "Error Could not read " << OpvarString << std::endl; 
           OpvarString = "RFNH_Disable_IOCheck";
           if( !DiagSupportLib::GetCharParameter(OpvarString, bDisableIOCheck)) std::cout << "Error Could not read " << OpvarString << std::endl; 
        }
        else
        {
            bEnableAllTests = true;
        }


        OpvarString = "-----Extend_BaseBandMemoryCheck";
        if (!UseOpToolOpVars)
        {
           if( !DiagSupportLib::GetCharParameter(OpvarString, bExtendedMemoryCheck))
           {
              std::cout << "Error Could not read Extended Memory Check Parameter" << std::endl; 
           }
        }
        else
        {  
           OpvarString = "Extended_Memory_Check";
           bExtendedMemoryCheck = DiagSupportLib::GetBoolOpVar( OpvarString );
        }


        OpvarString = "Dig Phase and Level";
        if (!UseOpToolOpVars)
        {
           if( !DiagSupportLib::GetCharParameter(OpvarString, bDigPhaseLevelCheck))
           {
              std::cout << "Error Could not read Dig Phase and Level OpVar" << std::endl; 
           }
        }
        else
        {  
           OpvarString = "Phase_and_Level_Check";
           bDigPhaseLevelCheck = DiagSupportLib::GetBoolOpVar( OpvarString );
        }





      OpvarString = "Enable_Plots";
      if (!UseOpToolOpVars)
      {
         if( !DiagSupportLib::GetCharParameter(OpvarString, bEnablePlots))
         {
            std::cout << "Error Could not read Enable_Plots Parameter" << std::endl; 
         }
      }
      else
      {  

         bEnablePlots = false;
      }

      OpvarString = "NH_Trace";
      if (!UseOpToolOpVars)
      {
         if( !DiagSupportLib::GetCharParameter(OpvarString, bNhTrace))
         {
            std::cout << "Error Could not read Enable_Plots Parameter" << std::endl; 
         }
      }
      else
      {  
         bNhTrace = false;
      }


        // Perform all the Checks
        // Generic Driver API's require a PinML object, so convert:
        UTL::PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid()); 

    TestResult     = TM_PASS;
        NighthawkChecker( pins);

TestResult = TestStatus;
        if(TestResult == TM_PASS)
              dlogPassed = true;
           else 
              dlogPassed = false;


	//UTDiagApi_PrintTotalMeasurementsDone();

	// This shows why and how to use the return value from DLOG::Dlog()
	return (dlogPassed) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

// Cleanup is intended for restoring hardware state after task execution.
// It is called after Execute(), even if Execute() returns early due to an
// exception condition.
void RFNH_Check::TaskCleanup(const utl_IPinML& iPins)
{
    RF.Initialize(); 
   if (debugPrint()) std::cout << "RFNH_Check::TaskCleanup(const utl_IPinML& iPins)" << std::endl;
}

// UpdateCharParams is called when the user edits characterization parameter
// values in the SMC+ GUI.  No implementation is required, even if your
// diagnostic uses char params.  It can be used for cases which require
// parameter validation.
void RFNH_Check::UpdateCharParams(const utl_IPinML& iPins)
{
	if (debugPrint()) std::cout << "RFNH_Check::UpdateCharParams(const utl_IPinML& iPins)" << std::endl;
}








 
