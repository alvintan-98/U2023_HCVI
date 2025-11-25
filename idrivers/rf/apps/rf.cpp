/*************************************************************************\
* (c) Copyright 2009-2021, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// rf.cpp
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2009-10-16 jfulco
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// unison
#include <UnisonDriver.h>
#include <dev/UTLSyncReferenceSupport.h>
#include <dev/UTLWaitTimeCollector.h>
#include <dev/UTLRFConnectionMap.h>
#include <dev/VarSites.h>
#include <dev/UTL_ModelSupport.h>

// RF32
#include "rf/apps/rf_globals.h"
#include "cosmlib/numeric/EngValue.h"

using namespace std;
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// GLOBAL VARIABLES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
namespace UTL {
  // driver object
  UTL_RF RF; // useless since all methods are static be still define for completeness

    namespace RFAPPS {
        void SetMeasureRxDSA (const PinML& Pin, const FloatM& DSA);
        void SetMeasureRxDSA (const PinML& Pins, const FloatM1D& DSA);
        void SetMeasureRxDSA (const PinML& Pin, const FloatM& DSA, const IntS& Key);
        void SetMeasureRxDSA (const PinML& Pins, const FloatM1D& DSA, const IntS& Key);
    }

}

// last measure type
RF_MEASURE_TYPE RFMeasureType = RF_MEASURE_TYPE_SCALAR;

// # number of frequencies for vector measurement
static unsigned int RFNumFrequencies = 1;


/////////////////////////////////////////////////////////////////////
//
//	here for GDT use
//
//	these sort out what type of measurement 
//
bool	MeasureUserUsed	= false;
bool	OccupiedBwUsed	= false;
//
//	these sort out what type of digitizer setup 
//
RFFrequencyTypeS	FreqTypeUsedLast	= RF_LO_FREQUENCY;
bool				ConverterRateUsed	= false;
bool				LowSamplingUsed		= false;

bool				updatingGDT = false;
//
/////////////////////////////////////////////////////////////////////



//------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// ValidateModeAndToneForGet()  
//------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
static bool ValidateModeAndToneForGet (const RFModulationModeS& ModulationMode, const RFToneS& Tone)
{
  // profiler
  IDRIVER_TRACE();

  bool isValid = false;

  if ( RF_TONE_BOTH == Tone )
  {
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, 
		      "RF_TONE_BOTH is invalid - only RF_TONE_1 or RF_TONE_2 is supported", 
		      UTL_VOID, NO_SITES, 
		      "Invalid Tone", Tone,
		      __FILE__, __LINE__);
  }
  else if ( RF_MODULATION_I_Q == ModulationMode )
  {
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, 
		      "RF_MODULATION_I_Q is invalid - only RF_MODULATION_I or RF_MODULATION_Q is supported", 
		      UTL_VOID, NO_SITES, 
		      "Invalid ModulationMode", ModulationMode,
		      __FILE__, __LINE__);
  }
  else
  {
      isValid = true;
  }

  return isValid;
}


//#####################################################################################################################################################################################################
// UTL_RF
//#####################################################################################################################################################################################################
//#####################################################################################################################################################################################################
// SETUP
//#####################################################################################################################################################################################################
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::DefineSetup
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// creates a new setup if needed and add the pin specification to it
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------- 2 pins version without resource mode (special case for 2 port vector)
void UTL_RF::DefineSetup (const StringS& Setup, const PinML& Pins1, const PinML& Pins2, const RFSetupModeS& SetupMode)
{
  // resource mode has special definitions for 2 port vector
  DefineSetup (Setup, Pins1, SetupMode, RFResourceModeS(RF_GEN_SHARED | RF_DIG_SAME_BOARD));
  DefineSetup (Setup, Pins2, SetupMode, RFResourceModeS(RF_GEN_SHARED | RF_DIG_SAME_BOARD));
}

//---------- 2 pins version
void UTL_RF::DefineSetup (const StringS& Setup, const PinML& Pins1, const PinML& Pins2, const RFSetupModeS& SetupMode, const RFResourceModeS& ResourceMode)
{
  DefineSetup (Setup, Pins1, SetupMode, ResourceMode);
  DefineSetup (Setup, Pins2, SetupMode, ResourceMode);
}

//---------- 1 pin version without generator mode, syncref start and syncref step
void UTL_RF::DefineSetup (const StringS& Setup, const PinML& Pins, const RFSetupModeS& SetupMode)
{
  DefineSetup (Setup, Pins, SetupMode, RF_DEFAULT_MODE);
}

//---------- 1 pin version
void UTL_RF::DefineSetup (const StringS& Setup, const PinML& Pins, const RFSetupModeS& SetupMode, const RFResourceModeS& ResourceMode)
{
  // profiler
  IDRIVER_TRACE();
  UTL_RF_SETUP::RFSetupContext rfc; // Estabish RF context for this stack context.

    // defines setup through setup manager
    RFSetupManager->DefineSetup (Setup, Pins, SetupMode, ResourceMode);
  }

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::GetSetupMode
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// returns the setup mode of the given pins in the current setup
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
RFSetupModeS UTL_RF::GetSetupMode(const PinML& Pins)
{
  // profiler
  IDRIVER_TRACE();
  UTL_RF_SETUP::RFGetContext rfc; // Estabish RFGetContext for get operation regardless of RF/RFV2 setup.

  // return source and/or measure modes
	bool src = RFSetupManager->SelectPin(Pins, RF_SETUP_SOURCE, false);
	bool msr = RFSetupManager->SelectPin(Pins, RF_SETUP_MEASURE, false);
	if (!src && !msr)
	{
		RFSetupManager->SelectPin(Pins, RF_SETUP_SOURCE, true);
		return UTL_VOID;
	}
	return (RFSetupModeS)((src ? RFSetupManager->GetSetupMode(RF_SETUP_SOURCE) : 0) | (msr ? RFSetupManager->GetSetupMode(RF_SETUP_MEASURE) : 0));
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::GetResourceMode
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// returns the resource mode of the given pins in the current setup
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
RFResourceModeS UTL_RF::GetResourceMode(const PinML& Pins)
{
  // profiler
  IDRIVER_TRACE();
  UTL_RF_SETUP::RFGetContext rfc; // Estabish RFGetContext for get operation regardless of RF/RFV2 setup.

	// return combined mode (if applicable)
	// return source and/or measure modes
	bool src = RFSetupManager->SelectPin(Pins, RF_SETUP_SOURCE, false);
	bool msr = RFSetupManager->SelectPin(Pins, RF_SETUP_MEASURE, false);
	if (!src && !msr)
	{
		RFSetupManager->SelectPin(Pins, RF_SETUP_SOURCE, true);
		return UTL_VOID;
	}
	return (RFResourceModeS)((src ? RFSetupManager->GetResourceMode(RF_SETUP_SOURCE) : 0) | (msr ? RFSetupManager->GetResourceMode(RF_SETUP_MEASURE) : 0));
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::ResolveSetup
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// resolves generators, awgs and digs allocation based on configuration
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------- version without map
void UTL_RF::ResolveSetup (const StringS& Setup)
{
  ResolveSetup(Setup, UTL_VOID);
}

//---------- version with map
void UTL_RF::ResolveSetup (const StringS& Setup, const StringS& Map)
{
  // profiler
  IDRIVER_TRACE();
  UTL_RF_SETUP::RFSetupContext rfc; // Estabish RF context for this stack context.

  // if setup was defined, resolves it in the physical driver
  if (RFSetupManager->ResolveSetup (Setup, Map))
    RFPropertyManager->WriteProperty (UTL_RF_PR_SETUP, Map);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::SelectSetup
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// saves the setup as the current one
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RF::SelectSetup (const StringS& Setup)
{
  // profiler
  IDRIVER_TRACE();
  UTL_RF_SETUP::RFSetupContext rfc; // Estabish RF context for this stack context.

  // selects setup through setup manager
  RFSetupManager->SelectSetup (Setup);
  
  // any required driver init for a new setup being selected
  RFPropertyManager->WriteProperty (UTL_RF_PR_SETUP_INIT, Setup);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::GetCurrentSetup
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// returns the current setup
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
StringS UTL_RF::GetCurrentSetup(const RFSetupTypeS& SetupType)
{

  // profiler
  IDRIVER_TRACE();
  UTL_RF_SETUP::RFGetContext rfc; // Estabish RFGetContext for get operation regardless of RF/RFV2 setup.

  // returns current setup name
	return RFSetupManager->GetSetupName(SetupType);
}

StringS UTL_RF::GetCurrentSetup()
{

  // profiler
  IDRIVER_TRACE();
  UTL_RF_SETUP::RFGetContext rfc; // Estabish RFGetContext for get operation regardless of RF/RFV2 setup.

  // returns current setup(s)
	StringS src = RFSetupManager->GetSetupName(RF_SETUP_SRC);
	StringS msr = RFSetupManager->GetSetupName(RF_SETUP_MSR);
	if (src != UTL_VOID && msr != UTL_VOID)
		if (src == msr)
			return src;
		else
			return src + "," + msr;
	else
		return (src != UTL_VOID ? src : msr);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::GetCurrentSetupID
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// returns the current setup ID
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
IntS UTL_RF::GetCurrentSetupID(const RFSetupTypeS& SetupType)
{
  // profiler
  IDRIVER_TRACE();
  UTL_RF_SETUP::RFGetContext rfc; // Estabish RFGetContext for get operation regardless of RF/RFV2 setup.

  // returns current setup
  return (RFSetupManager->GetSetupID() >> (SetupType == RF_SETUP_SRC ? 16 : 0)) & 0x0000FFFF;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::GetSetups
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// returns a list of all setups
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
StringS1D UTL_RF::GetSetups()
{
  // profiler
  IDRIVER_TRACE();
  UTL_RF_SETUP::RFGetContext rfc; // Estabish RFGetContext for get operation regardless of RF/RFV2 setup.

  // returns list of setups
  return RFSetupManager->GetSetups();
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::DeleteSetup
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// removes the setup definition entirely
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RF::DeleteSetup (const StringS& Setup)
{
  // profiler
  IDRIVER_TRACE();
  UTL_RF_SETUP::RFSetupContext rfc; // Estabish RF context for this stack context.

  // deletes setup through setup manager
  RFSetupManager->DeleteSetup (Setup);
}

//#####################################################################################################################################################################################################
// SOURCE
//#####################################################################################################################################################################################################
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::SetSource() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// sets level and frequency on source generators
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

//---------- 1 tone M version

void UTL_RF::SetSource (const PinML& Pins, const FloatM& Level, const FloatM& Frequency, const RFPerformanceS& Performance)
{
  int num_pins = Pins.GetNumPins();
  SetSource (Pins, FloatM1D(num_pins, Level), FloatM1D(num_pins, Frequency), UTL_VOID, UTL_VOID, Performance, UTL_VOID, RF_SOURCE_NORMAL);
}

void UTL_RF::SetSource (const PinML& Pins, const FloatM& Level, const FloatM& Frequency, const RFPerformanceS& Performance, const FloatS& MaxLevel)
{
  int num_pins = Pins.GetNumPins();
  SetSource (Pins, FloatM1D(num_pins, Level), FloatM1D(num_pins, Frequency), UTL_VOID, UTL_VOID, Performance, MaxLevel, RF_SOURCE_NORMAL);
}

void UTL_RF::SetSource (const PinML& Pins, const FloatM& Level, const FloatM& Frequency, const RFPerformanceS& Performance, const FloatS& MaxLevel, const RFSourceModeS& SourceLevelMode)
{
  int num_pins = Pins.GetNumPins();
  SetSource (Pins, FloatM1D(num_pins, Level), FloatM1D(num_pins, Frequency), UTL_VOID, UTL_VOID, Performance, MaxLevel, SourceLevelMode);
}

//---------- 1 tone M1D version
void UTL_RF::SetSource (const PinML& Pins, const FloatM1D& Level, const FloatM1D& Frequency, const RFPerformanceS& Performance)
{
  SetSource (Pins, Level, Frequency, UTL_VOID, UTL_VOID, Performance, UTL_VOID, RF_SOURCE_NORMAL);
}

void UTL_RF::SetSource (const PinML& Pins, const FloatM1D& Level, const FloatM& Frequency, const RFPerformanceS& Performance, const FloatS& MaxLevel)
{
    int num_pins = Pins.GetNumPins();
    SetSource (Pins, Level, FloatM1D(num_pins, Frequency), UTL_VOID, UTL_VOID, Performance, MaxLevel, RF_SOURCE_NORMAL);
}

void UTL_RF::SetSource (const PinML& Pins, const FloatM1D& Level, const FloatM& Frequency, const RFPerformanceS& Performance, const FloatS& MaxLevel, const RFSourceModeS& SourceLevelMode)
{
    int num_pins = Pins.GetNumPins();
    SetSource (Pins, Level, FloatM1D(num_pins, Frequency), UTL_VOID, UTL_VOID, Performance, MaxLevel, SourceLevelMode);
}

void UTL_RF::SetSource (const PinML& Pins, const FloatM1D& Level, const FloatM1D& Frequency, const RFPerformanceS& Performance, const FloatS& MaxLevel)
{
    SetSource (Pins, Level, Frequency, UTL_VOID, UTL_VOID, Performance, MaxLevel, RF_SOURCE_NORMAL);
}

void UTL_RF::SetSource (const PinML& Pins, const FloatM1D& Level, const FloatM1D& Frequency, const RFPerformanceS& Performance, const FloatS& MaxLevel, const RFSourceModeS& SourceLevelMode)
{
    SetSource (Pins, Level, Frequency, UTL_VOID, UTL_VOID, Performance, MaxLevel, SourceLevelMode);
}

//---------- 2 tone M version
void UTL_RF::SetSource (const PinML& Pins, const FloatM& Level1, const FloatM& Frequency1, const FloatM& Level2, const FloatM& Frequency2, const RFPerformanceS& Performance)
{
  int num_pins = Pins.GetNumPins();
  SetSource (Pins, FloatM1D(num_pins, Level1), FloatM1D(num_pins, Frequency1), FloatM1D(num_pins, Level2), FloatM1D(num_pins, Frequency2), Performance, UTL_VOID, RF_SOURCE_NORMAL);
}

void UTL_RF::SetSource (const PinML& Pins, const FloatM& Level1, const FloatM& Frequency1, const FloatM& Level2, const FloatM& Frequency2, const RFPerformanceS& Performance, const FloatS& MaxLevel)
{
    int num_pins = Pins.GetNumPins();
    SetSource (Pins, FloatM1D(num_pins, Level1), FloatM1D(num_pins, Frequency1), FloatM1D(num_pins, Level2), FloatM1D(num_pins, Frequency2), Performance, MaxLevel, RF_SOURCE_NORMAL);
}

void UTL_RF::SetSource (const PinML& Pins, const FloatM& Level1, const FloatM& Frequency1, const FloatM& Level2, const FloatM& Frequency2, const RFPerformanceS& Performance, const FloatS& MaxLevel, const RFSourceModeS& SourceLevelMode)
{
    int num_pins = Pins.GetNumPins();
    SetSource (Pins, FloatM1D(num_pins, Level1), FloatM1D(num_pins, Frequency1), FloatM1D(num_pins, Level2), FloatM1D(num_pins, Frequency2), Performance, MaxLevel, SourceLevelMode);
}

//---------- 2 tone M1D version
void UTL_RF::SetSource (const PinML& Pins, const FloatM1D& Level1, const FloatM1D& Frequency1, const FloatM1D& Level2, const FloatM1D& Frequency2, const RFPerformanceS& Performance)
{
  SetSource (Pins, Level1, Frequency1, Level2, Frequency2, Performance, UTL_VOID, RF_SOURCE_NORMAL);
}

void UTL_RF::SetSource (const PinML& Pins, const FloatM1D& Level1, const FloatM1D& Frequency1, const FloatM1D& Level2, const FloatM1D& Frequency2, const RFPerformanceS& Performance, const FloatS& MaxLevel)
{
  // profiler
  IDRIVER_TRACE();
  UTL_RF_SETUP::RFSetupContext rfc; // Estabish RF context for this stack context.

  // if valid pin, setups source generators and RF hardware
  if (RFSetupManager->SelectPin (Pins, RF_SETUP_SOURCE, true))
    RFPropertyManager->WriteProperty (UTL_RF_PR_SOURCE_SETUP, Pins, UTL_RF_SOURCE_STRUCT(UTL_RF_SOURCE_TASK, Level1, Frequency1, Level2, Frequency2, Performance, UTL_VOID, MaxLevel, RF_SOURCE_NORMAL));
}

void UTL_RF::SetSource (const PinML& Pins, const FloatM1D& Level1, const FloatM1D& Frequency1, const FloatM1D& Level2, const FloatM1D& Frequency2, const RFPerformanceS& Performance, const FloatS& MaxLevel, const RFSourceModeS& SourceLevelMode)
{
  // profiler
  IDRIVER_TRACE();
  UTL_RF_SETUP::RFSetupContext rfc; // Estabish RF context for this stack context.

  // if valid pin, setups source generators and RF hardware
  if (RFSetupManager->SelectPin (Pins, RF_SETUP_SOURCE, true))
    RFPropertyManager->WriteProperty (UTL_RF_PR_SOURCE_SETUP, Pins, UTL_RF_SOURCE_STRUCT(UTL_RF_SOURCE_TASK, Level1, Frequency1, Level2, Frequency2, Performance, UTL_VOID, MaxLevel, SourceLevelMode));
}


//---------- Nighthawk 
void UTL_RF::SetSource (const PinML& Pins, const FloatM& Frequency, const RFPathS& Path, const FloatM& DSA1, const FloatM& DSA2, const FloatM& DSA3)
{

  int num_pins = Pins.GetNumPins();
  SetSource (Pins,  FloatM1D(num_pins, Frequency), Path, FloatM1D(num_pins, DSA1), FloatM1D(num_pins, DSA2), FloatM1D(num_pins, DSA3));
}

void UTL_RF::SetSource (const PinML& Pins, const FloatM1D& Frequency, const RFPathS& Path, const FloatM1D& DSA1, const FloatM1D& DSA2, const FloatM1D& DSA3)
{
  // profiler
  IDRIVER_TRACE();
  UTL_RF_SETUP::RFSetupContext rfc; // Estabish RF context for this stack context.

  //int num_pins = Pins.GetNumPins();

  // if valid pin, setups source generators and RF hardware
  if (RFSetupManager->SelectPin (Pins, RF_SETUP_SOURCE, true))
    RFPropertyManager->WriteProperty (UTL_RF_PR_SOURCE_SETUP, Pins, UTL_RF_SOURCE_STRUCT(UTL_RF_SOURCE_DSA_TASK, Frequency, Path, DSA1, DSA2, DSA3));
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::GetSourceLevel() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------- M version without tone
FloatM UTL_RF::GetSourceLevel (const PinM& Pin)
{
  return GetSourceLevel ((const PinML&)Pin, RF_TONE_1)[0];
}

//---------- ML version without tone
FloatM1D UTL_RF::GetSourceLevel (const PinML& Pins)
{
  return GetSourceLevel (Pins, RF_TONE_1);
}

//---------- M version
FloatM UTL_RF::GetSourceLevel (const PinM& Pin, const RFToneS& Tone)
{
  return GetSourceLevel ((const PinML&)Pin, Tone)[0];
}

//---------- ML version
FloatM1D UTL_RF::GetSourceLevel (const PinML& Pins, const RFToneS& Tone)
{
  return RFGet<FloatM1D>(Pins, Tone == RF_TONE_1 ? UTL_RF_PR_LEVEL_TONE_1 : UTL_RF_PR_LEVEL_TONE_2);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::GetSourceFrequency() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------- M version without tone
FloatM UTL_RF::GetSourceFrequency (const PinM& Pin)
{
  return GetSourceFrequency ((const PinML&)Pin, RF_TONE_1)[0];
}

//---------- ML version without tone
FloatM1D UTL_RF::GetSourceFrequency (const PinML& Pins)
{
  return GetSourceFrequency (Pins, RF_TONE_1);
}

//---------- M version
FloatM UTL_RF::GetSourceFrequency (const PinM& Pin, const RFToneS& Tone)
{
  return GetSourceFrequency ((const PinML&)Pin, Tone)[0];
}

//---------- ML version
FloatM1D UTL_RF::GetSourceFrequency (const PinML& Pins, const RFToneS& Tone)
{
  return RFGet<FloatM1D>(Pins, Tone == RF_TONE_1 ? UTL_RF_PR_FREQUENCY_TONE_1 : UTL_RF_PR_FREQUENCY_TONE_2);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::GetSourceDSA1() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------- M version without tone
FloatM UTL_RF::GetSourceDSA1 (const PinM& Pin)
{
  return GetSourceDSA1 ((const PinML&)Pin, RF_TONE_1)[0];
}

//---------- ML version without tone
FloatM1D UTL_RF::GetSourceDSA1 (const PinML& Pins)
{
  return GetSourceDSA1 (Pins, RF_TONE_1);
}

//---------- M version
FloatM UTL_RF::GetSourceDSA1 (const PinM& Pin, const RFToneS& Tone)
{
  return GetSourceDSA1 ((const PinML&)Pin, Tone)[0];
}

//---------- ML version
FloatM1D UTL_RF::GetSourceDSA1(const PinML& Pins, const RFToneS& Tone)
{
  return RFGet<FloatM1D>(Pins, Tone == RF_TONE_1 ? UTL_RF_PR_DSA1_TONE_1 : UTL_RF_PR_DSA1_TONE_2);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::GetSourceDSA2() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------- M version without tone
FloatM UTL_RF::GetSourceDSA2 (const PinM& Pin)
{
  return GetSourceDSA2 ((const PinML&)Pin, RF_TONE_1)[0];
}

//---------- ML version without tone
FloatM1D UTL_RF::GetSourceDSA2 (const PinML& Pins)
{
  return GetSourceDSA2 (Pins, RF_TONE_1);
}

//---------- M version
FloatM UTL_RF::GetSourceDSA2 (const PinM& Pin, const RFToneS& Tone)
{
  return GetSourceDSA2 ((const PinML&)Pin, Tone)[0];
}

//---------- ML version
FloatM1D UTL_RF::GetSourceDSA2(const PinML& Pins, const RFToneS& Tone)
{
  return RFGet<FloatM1D>(Pins, Tone == RF_TONE_1 ? UTL_RF_PR_DSA2_TONE_1 : UTL_RF_PR_DSA2_TONE_2);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::GetSourceDSA3() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------- M version without tone
FloatM UTL_RF::GetSourceDSA3 (const PinM& Pin)
{
  return GetSourceDSA3 ((const PinML&)Pin, RF_TONE_1)[0];
}

//---------- ML version without tone
FloatM1D UTL_RF::GetSourceDSA3 (const PinML& Pins)
{
  return GetSourceDSA3 (Pins, RF_TONE_1);
}

//---------- M version
FloatM UTL_RF::GetSourceDSA3 (const PinM& Pin, const RFToneS& Tone)
{
  return GetSourceDSA3 ((const PinML&)Pin, Tone)[0];
}

//---------- ML version
FloatM1D UTL_RF::GetSourceDSA3(const PinML& Pins, const RFToneS& Tone)
{
  return RFGet<FloatM1D>(Pins, Tone == RF_TONE_1 ? UTL_RF_PR_DSA3_TONE_1 : UTL_RF_PR_DSA3_TONE_2);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL::RFAPPS::SetMeasureRxDSA() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------- M version, no key
void UTL::RFAPPS::SetMeasureRxDSA (const PinML& Pins, const FloatM& DSA)
{
    SetMeasureRxDSA (Pins, DSA, 0);
}

//---------- M version, with key
void UTL::RFAPPS::SetMeasureRxDSA (const PinML& Pins, const FloatM& DSA, const IntS& Key)
{
    int pins = Pins.GetNumPins();    
    SetMeasureRxDSA (Pins, FloatM1D(pins, DSA), Key);
}

//---------- M1D version, no key
void UTL::RFAPPS::SetMeasureRxDSA (const PinML& Pins, const FloatM1D& DSA)
{
    SetMeasureRxDSA (Pins, DSA, 0);
}

//---------- M1D version, with key
void UTL::RFAPPS::SetMeasureRxDSA (const PinML& Pins, const FloatM1D& DSA, const IntS& Key)
{
  // profile
  IDRIVER_TRACE();
  UTL_RF_SETUP::RFSetupContext rfc; // Estabish RF context for this stack context.

  RFPropertyManager->WriteProperty (UTL_RF_PR_RECV_RX_DSA_WRITE, Pins, 
		  UTL_RF_RECV_RX_DSA_STRUCT (UTL_RF_RECV_RX_DSA_TASK, DSA, Key));
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::GetMeasureRxDSA() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------- M version
FloatM UTL_RF::GetMeasureRxDSA (const PinM& Pin)
{
  return GetMeasureRxDSA ((const PinML&)Pin)[0];
}

//---------- ML version
FloatM1D UTL_RF::GetMeasureRxDSA(const PinML& Pins)
{
  return RFGet<FloatM1D>(Pins, UTL_RF_PR_RECV_RX_DSA);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::GetMeasureIfDSA() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------- M version
FloatM UTL_RF::GetMeasureIfDSA (const PinM& Pin)
{
  return GetMeasureIfDSA ((const PinML&)Pin)[0];
}

//---------- ML version
FloatM1D UTL_RF::GetMeasureIfDSA(const PinML& Pins)
{
  return RFGet<FloatM1D>(Pins, UTL_RF_PR_RECV_IF_DSA);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::GetSourceConnectState() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------- M version
ConnectStateM UTL_RF::GetSourceConnectState (const PinM& Pin)
{
  return GetSourceConnectState((const PinML&)Pin)[0];
}

//---------- ML version
ConnectStateM1D UTL_RF::GetSourceConnectState (const PinML& Pins)
{
  return RFGet<ConnectStateM1D>(Pins, UTL_RF_PR_CONNECTION);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::EnableModulation() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// enables source generator modulation
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RF::EnableModulation (const PinML& Pins)
{
  // profiler
  IDRIVER_TRACE();
  UTL_RF_SETUP::RFSetupContext rfc; // Estabish RF context for this stack context.

  // if valid pins
  if (RFSetupManager->SelectPin (Pins, RF_SETUP_SOURCE, true))
  {
    // checks setup mode for modulation
    if (!RFSetupManager->IsModulated())
    {
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Pin not set for modulation", Pins, NO_SITES, "Setup", GetCurrentSetup(RF_SETUP_SRC), __FILE__, __LINE__);
      return;
    }

    // enables generator modulation
    RFPropertyManager->WriteProperty (UTL_RF_PR_MODULATION, Pins, BoolM1D(Pins.GetNumPins(), true));
  }
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::DisableModulation() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// disables source generator modulation
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RF::DisableModulation (const PinML& Pins)
{
  // profiler
  IDRIVER_TRACE();
  UTL_RF_SETUP::RFSetupContext rfc; // Estabish RF context for this stack context.

  // if valid pin
  if (RFSetupManager->SelectPin (Pins, RF_SETUP_SOURCE, true))
  {
    // checks setup mode for modulation
    if (!RFSetupManager->IsModulated())
    {
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Pin not set for modulation", Pins, NO_SITES, "Setup", GetCurrentSetup(RF_SETUP_SRC), __FILE__, __LINE__);
      return;
    }

    // disables generator modulation
    RFPropertyManager->WriteProperty (UTL_RF_PR_MODULATION, Pins, BoolM1D(Pins.GetNumPins(), false));
  }
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::GetModulationState() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------- M version
BoolM UTL_RF::GetModulationState (const PinM& Pin)
{
  return GetModulationState((const PinML&)Pin)[0];
}

//---------- ML version
BoolM1D UTL_RF::GetModulationState (const PinML& Pins)
{
  return RFGet<BoolM1D>(Pins, UTL_RF_PR_MODULATION);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::SetSourceLevelOffset() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------- M version
void UTL_RF::SetSourceLevelOffset (const PinML& Pins, const FloatM& Offset)
{
  SetSourceLevelOffset (Pins, FloatM1D(Pins.GetNumPins(), Offset));
}

//---------- M1D version
void UTL_RF::SetSourceLevelOffset (const PinML& Pins, const FloatM1D& Offset)
{
  // profiler
  IDRIVER_TRACE();
  UTL_RF_SETUP::RFSetupContext rfc; // Estabish RF context for this stack context.

  // stores source level offset
  RFPropertyManager->WriteProperty (UTL_RF_PR_SOURCE_LEVEL_OFFSET, Pins, Offset);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::GetSourceLevelOffset() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------- M version
FloatM UTL_RF::GetSourceLevelOffset (const PinM& Pin)
{
  return GetSourceLevelOffset((const PinML&)Pin)[0];
}

//---------- M1D version
FloatM1D UTL_RF::GetSourceLevelOffset (const PinML& Pins)
{
  return RFGet<FloatM1D>(Pins, UTL_RF_PR_SOURCE_LEVEL_OFFSET);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::GetSourceLevelRange() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------- M version
FloatM UTL_RF::GetSourceLevelRange (const PinM& Pin, const RFSourceLevelRangeType levelRangeType)
{
  return GetSourceLevelRange((const PinML&)Pin, levelRangeType)[0];
}

//---------- M1D version
FloatM1D UTL_RF::GetSourceLevelRange (const PinML& Pins, const RFSourceLevelRangeType levelRangeType)
{
    if (levelRangeType == RF_LEVEL_RANGE_LOWER)
        return RFGet<FloatM1D>(Pins, UTL_RF_PR_SOURCE_LEVEL_RANGE_MIN);
    else if (levelRangeType == RF_LEVEL_RANGE_UPPER)
        return RFGet<FloatM1D>(Pins, UTL_RF_PR_SOURCE_LEVEL_RANGE_MAX);
    else
    {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Level Range- Must be RF_LEVEL_RANGE_UPPER OR RF_LEVEL_RANGE_LOWER", UTL_VOID, NO_SITES, "Level Range", levelRangeType,
		      __FILE__, __LINE__);

        return UTL_VOID;          
    }
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::SetSourceNoise() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------- M version
void UTL_RF::SetSourceNoise (const PinML& Pins, const FloatM& Frequency)
{
	SetSourceNoise(Pins, FloatM1D(Pins.GetNumPins(), Frequency));
}

//---------- M1D version
void UTL_RF::SetSourceNoise (const PinML& Pins, const FloatM1D& Frequency)
{
  // profiler
  IDRIVER_TRACE();
  UTL_RF_SETUP::RFSetupContext rfc; // Estabish RF context for this stack context.

  // sets to source noise
  RFPropertyManager->WriteProperty (UTL_RF_PR_SOURCE_NOISE_SETUP, Pins, Frequency);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::DisconnectDutClk() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
/*
void UTL_RF::DisconnectDutClk (const PinM &Pins)
{
  DisconnectDutClk (Pins);
}
*/
void UTL_RF::DisconnectDutClk (const PinML &Pins)
{
  // disconnects low Jitter clk
  RFPropertyManager->WriteProperty (UTL_RF_PR_DUT_CLK_SETUP, Pins, UTL_RF_DUT_CLK_STRUCT(UTL_RF_DUT_CLK_OFF_TASK));

}

void UTL_RF::ConnectDutClk (const PinML &Pins)
{
  // disconnects low Jitter clk
  RFPropertyManager->WriteProperty (UTL_RF_PR_DUT_CLK_SETUP, Pins, UTL_RF_DUT_CLK_STRUCT(UTL_RF_DUT_CLK_ON_TASK));

}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::SetSourceDutClk() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

void UTL_RF::SetSourceDutClk (const PinML &Pins, const FloatM &Level, const FloatM &Frequency)
{
 	SetSourceDutClk(Pins, FloatM1D(Pins.GetNumPins(), Level), FloatM1D(Pins.GetNumPins(), Frequency)); 
}

void UTL_RF::SetSourceDutClk (const PinML &Pins, const FloatM1D &Level, const FloatM1D &Frequency)
{
  // sets to low Jitter clk
  RFPropertyManager->WriteProperty (UTL_RF_PR_DUT_CLK_SETUP, Pins, UTL_RF_DUT_CLK_STRUCT(UTL_RF_DUT_CLK_TASK, Level, Frequency));

}


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::GetSourceNoiseFrequency() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------- M version
FloatM UTL_RF::GetSourceNoiseFrequency (const PinM& Pin)
{
  return GetSourceNoiseFrequency((const PinML&)Pin)[0];
}

//---------- M1D version
FloatM1D UTL_RF::GetSourceNoiseFrequency (const PinML& Pins)
{
  return RFGet<FloatM1D>(Pins, UTL_RF_PR_SOURCE_NOISE_SETUP);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::ReadTemperature() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RF::ReadTemperature (const PinM& Pin, const IntM& Location, FloatM& Temperature, const FloatM& TemperatureSim)
{
  // profiler
  IDRIVER_TRACE();
  UTL_RF_SETUP::RFSetupContext rfc; // Estabish RF context for this stack context.
         
  UTL_RF_TEMPERATURE_READ_STRUCT tempStruct = UTL_RF_TEMPERATURE_READ_STRUCT(Location, Temperature, TemperatureSim);
  // reads HW temperature 
  RFPropertyManager->ReadProperty(UTL_RF_PR_READ_TEMPERATURE, Pin, tempStruct); 
  
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::SetNoiseSource() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RF::SetNoiseSource (const PinML& Pins, const RFNoiseSourceS& Mode)
{
  // profiler
  IDRIVER_TRACE();
  UTL_RF_SETUP::RFSetupContext rfc; // Estabish RF context for this stack context.

  // sets noise source on or off
  RFPropertyManager->WriteProperty (UTL_RF_PR_NOISE_SOURCE, Pins, RFNoiseSourceM1D(Pins.GetNumPins(), RFNoiseSourceM(Mode)));
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::GetNoiseSource() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------- M version
RFNoiseSourceM UTL_RF::GetNoiseSource (const PinM& Pin)
{
  return GetNoiseSource((const PinML&)Pin)[0];
}

//---------- M1D version
RFNoiseSourceM1D UTL_RF::GetNoiseSource (const PinML& Pins)
{
  return RFGet<RFNoiseSourceM1D>(Pins, UTL_RF_PR_NOISE_SOURCE);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::GetSourceNoiseConnectState() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------- M version
ConnectStateM UTL_RF::GetSourceNoiseConnectState (const PinM& Pin)
{
  return GetSourceNoiseConnectState((const PinML&)Pin)[0];
}

//---------- ML version
ConnectStateM1D UTL_RF::GetSourceNoiseConnectState (const PinML& Pins)
{
  return RFGet<ConnectStateM1D>(Pins, UTL_RF_PR_NOISE_SOURCE_CONNECTION);
}


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::SendGeneratorCommand() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------- S version without tone
void UTL_RF::SendGeneratorCommand (const PinML& Pins, const StringS& Command, const RFSourceTypeS& External)
{
  SendGeneratorCommand (Pins, Command, RF_TONE_1, External);
}

//---------- S version
void UTL_RF::SendGeneratorCommand (const PinML& Pins, const StringS& Command, const RFToneS& Tone, const RFSourceTypeS& External)
{
  // profiler
  IDRIVER_TRACE();
  UTL_RF_SETUP::RFGetContext rfc; // Estabish RFGetContext for get operation regardless of RF/RFV2 setup.

  // if valid pin, send command to generators
  if (RFSetupManager->SelectPin (Pins, RFSetupManager->IsSource() ? RF_SETUP_SOURCE : RF_SETUP_MEASURE, true))
    RFPropertyManager->WriteProperty (UTL_RF_PR_GENERATOR_COMMAND, Pins, UTL_RF_GENERATOR_COMMAND_STRUCT(UTL_RF_GENERATOR_COMMAND_TASK, Tone, Command, External));
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::ReadGeneratorResponse() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------- M version without tone
StringM UTL_RF::ReadGeneratorResponse (const PinM& Pin, const RFSourceTypeS& External)
{
  return ReadGeneratorResponse ((const PinML&)Pin, RF_TONE_1, External)[0];
}

//---------- ML version without tone
StringM1D UTL_RF::ReadGeneratorResponse (const PinML& Pins, const RFSourceTypeS& External)
{
  return ReadGeneratorResponse(Pins, RF_TONE_1, External);
}

//---------- M version
StringM UTL_RF::ReadGeneratorResponse (const PinM& Pin, const RFToneS& Tone, const RFSourceTypeS& External)
{
  return ReadGeneratorResponse ((const PinML&)Pin, Tone, External)[0];
}

//---------- ML version
StringM1D UTL_RF::ReadGeneratorResponse (const PinML& Pins, const RFToneS& Tone, const RFSourceTypeS& External)
{
  // profiler
  IDRIVER_TRACE();
  UTL_RF_SETUP::RFGetContext rfc; // Estabish RFGetContext for get operation regardless of RF/RFV2 setup.

  // define default response
  StringM1D response (Pins.GetNumPins(), "");

  // if valid pin, send tone and get response from generators
  if (RFSetupManager->SelectPin (Pins, RF_SETUP_SOURCE, true))
    RFPropertyManager->WriteProperty (UTL_RF_PR_GENERATOR_COMMAND, Pins, UTL_RF_GENERATOR_COMMAND_STRUCT(UTL_RF_GENERATOR_RESPONSE_TASK, Tone, UTL_VOID, response, External));

  // return response from generator
  return response;
}

//#####################################################################################################################################################################################################
// AWG SUPPORT
//#####################################################################################################################################################################################################

//---------------------------------------------------------------------
//class HWSetting
//{
//public:
//  HWSetting(const PinML& pins, const RFSamplingModeS& sampling_mode)
//    : Pins(pins), SamplingMode(sampling_mode) {}
//  HWSetting()
//    : Pins(UTL_VOID), SamplingMode(UTL_VOID) {}
//  
//  PinML           Pins;
//  RFSamplingModeS SamplingMode;
//};
//typedef map<StringS, HWSetting> HWSettingMap;
//static HWSettingMap WaveformHWSetting;


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::DefineWaveform() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------- version without sampling mode
void UTL_RF::DefineWaveform (const StringS& Wave, const PinML& Pins, const FloatM& SampleRate, const FloatM& FilterFrequency, const RFModulationModeS& ModulationMode, const RFToneS& Tone)
{
  DefineWaveform(Wave, Pins, SampleRate, FilterFrequency, RF_SAMPLING_AUTO, ModulationMode, Tone);
}

//---------- full version
void UTL_RF::DefineWaveform (const StringS& Wave, const PinML& Pins, const FloatM& SampleRate, const FloatM& FilterFrequency, const RFSamplingModeS& SamplingMode, 
														 const RFModulationModeS& ModulationMode, const RFToneS& Tone)
{
	// profiler
	IDRIVER_TRACE();
    UTL_RF_SETUP::RFSetupContext rfc; // Estabish RF context for this stack context.

	// if valid pin, create real waveforms for each mode/tone
	if (!RFSetupManager->SelectPin (Pins, RF_SETUP_SOURCE, true))
		return;

	for (RF_TONE tone = RF_TONE_1 ; tone <= RFSetupManager->GetLastTone() ; ++tone)
		if (Tone == tone || Tone == RF_TONE_BOTH)
			for (RF_MODULATION_MODE mode = RF_MODULATION_I ; mode <= RF_MODULATION_Q ; ++mode)
				if (ModulationMode == mode || ModulationMode == RF_MODULATION_I_Q)
				{
					PinML awg_pins = RFSetupManager->GetAWGPins(mode, tone);
					StringS wave = RFGetWaveformName(Wave, mode, tone);
					WaveformManager->Add(new UTL_DSP_ARBITRARY_WAVEFORM(wave, awg_pins, UTL_REAL));
					UTL_DSP_WAVEFORM* waveform = RFGetWaveform<UTL_DSP_WAVEFORM>(Wave, mode, tone);
					if (waveform)
					{
						waveform->SetSampleRate(SampleRate);
						waveform->SetFilter(DSP_FILTER_LOW_PASS);
						waveform->SetFilterFrequency(FilterFrequency);
						waveform->SetRange(1.0);
						waveform->SetIsRFModulation(true);
						WaveformHWSetting[wave] = HWSetting(awg_pins, SamplingMode);
						//also, set sample rate on hardware
						DSPPropertyManager->WriteProperty(UTL_DSP_PR_UPCONVERSION, awg_pins, UTL_DSP_UPCONVERSION_STRUCT(UTL_DSP_UPCONVERSION_DISABLE_TASK, UTL_VOID, UTL_VOID));
						DSPPropertyManager->WriteProperty(UTL_DSP_PR_SAMPLE_RATE, awg_pins, FloatM1D(awg_pins.GetNumPins(), SampleRate));
						RFPropertyManager->WriteProperty(UTL_RF_PR_SOURCE_FILTER_FREQUENCY, Pins, FloatM1D(Pins.GetNumPins(), FilterFrequency));
					}
				}

	if (RFWaveformManager->IsActive()) // avoid object creation
		RFWaveformManager->Add(new UTL_RF_WAVEFORM(Wave, Pins));
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::GetWaveformSampleRate() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
FloatM UTL_RF::GetWaveformSampleRate (const StringS& Wave, const RFModulationModeS& ModulationMode, const RFToneS& Tone)
{
  // profiler
  IDRIVER_TRACE();
  UTL_RF_SETUP::RFGetContext rfc; // Estabish RFGetContext for get operation regardless of RF/RFV2 setup.

	// check for single mode/tone
	if (ValidateModeAndToneForGet(ModulationMode, Tone))
	{
		// get waveform
		UTL_DSP_WAVEFORM *waveform = RFGetWaveform<UTL_DSP_WAVEFORM>(Wave, ModulationMode, Tone);

		// return sample rate
		if (waveform)
			return waveform->GetSampleRate();
	}

	// just return void
	return UTL_VOID;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::GetWaveformFilterFrequency() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
FloatM UTL_RF::GetWaveformFilterFrequency (const StringS& Wave, const RFModulationModeS& ModulationMode, const RFToneS& Tone)
{
    //profiler
    IDRIVER_TRACE();
    UTL_RF_SETUP::RFGetContext rfc; // Estabish RFGetContext for get operation regardless of RF/RFV2 setup.

	// check for single mode/tone
	if (ValidateModeAndToneForGet(ModulationMode, Tone))
	{
		// get waveform
		UTL_DSP_WAVEFORM* waveform = RFGetWaveform<UTL_DSP_WAVEFORM>(Wave, ModulationMode, Tone);

		if (waveform)
			return waveform->GetFilterFrequency();
	}
	return UTL_VOID;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::GetWaveformMaxVoltage() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
FloatM UTL_RF::GetWaveformMaxVoltage (const StringS& Wave, const RFModulationModeS& ModulationMode, const RFToneS& Tone)
{
    // profiler
    IDRIVER_TRACE();
    UTL_RF_SETUP::RFGetContext rfc; // Estabish RFGetContext for get operation regardless of RF/RFV2 setup.

	// check for single mode/tone
	if (ValidateModeAndToneForGet(ModulationMode, Tone))
	{
		// get waveform
		UTL_DSP_WAVEFORM* waveform = RFGetWaveform<UTL_DSP_WAVEFORM>(Wave, ModulationMode, Tone);

		// return max voltage
		if (waveform)
			return waveform->GetRange();
	}

	return UTL_VOID;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::GetAWGSamplingMode() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------- M version
RFSamplingModeM UTL_RF::GetAWGSamplingMode (const PinM& Pin, const RFModulationModeS& ModulationMode, const RFToneS& Tone)
{
  return GetAWGSamplingMode((const PinML&)Pin, ModulationMode, Tone)[0];
}

//---------- M1D version
RFSamplingModeM1D UTL_RF::GetAWGSamplingMode (const PinML& Pins, const RFModulationModeS& ModulationMode, const RFToneS& Tone)
{
  // profiler
  IDRIVER_TRACE();
  UTL_RF_SETUP::RFGetContext rfc; // Estabish RFGetContext for get operation regardless of RF/RFV2 setup.

  // if not valid pin
  if (!RFSetupManager->SelectPin (Pins, RF_SETUP_SOURCE, true))
    return UTL_VOID;

  // return connection state
  PinML awg_pins = RFSetupManager->GetAWGPins(ModulationMode, Tone);
  int   num_pins = awg_pins.GetNumPins();

  RFSamplingModeM1D samplingMode( (num_pins > 0) ? num_pins : 1, RF_SAMPLING_AUTO);

  if ( num_pins > 0 )
  {
  BoolM1D           lowSamplingMode  (num_pins);
  BoolM1D           interpolationMode(num_pins);

  DSPPropertyManager->GetProperty(UTL_DSP_PR_LOW_SAMPLING_MODE,  awg_pins, lowSamplingMode);
  DSPPropertyManager->GetProperty(UTL_DSP_PR_INTERPOLATION_MODE, awg_pins, interpolationMode);

  if ( BoolM1D(num_pins, true) == lowSamplingMode )
    {
		  samplingMode = RFSamplingModeM1D( num_pins, RF_ZERO_ORDER_HOLD );
    }
  else if (BoolM1D(num_pins, true) == interpolationMode)
    {
		  samplingMode = RFSamplingModeM1D( num_pins, RF_MINIMUM_INTERPOLATION );
		}
    }
  
  return samplingMode;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::GetWaveformModulationMode() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
RFModulationModeM UTL_RF::GetWaveformModulationMode (const StringS& Wave, const RFToneS& Tone)
{
  // profiler
  IDRIVER_TRACE();
  UTL_RF_SETUP::RFGetContext rfc; // Estabish RFGetContext for get operation regardless of RF/RFV2 setup.

    if ( ValidateModeAndToneForGet(UTL_VOID, Tone) )
    {
	// check to see if wave exists for I
		UTL_DSP_WAVEFORM* waveformI = RFGetWaveform<UTL_DSP_WAVEFORM>(Wave, RF_MODULATION_I, Tone, false);
		UTL_DSP_WAVEFORM* waveformQ = RFGetWaveform<UTL_DSP_WAVEFORM>(Wave, RF_MODULATION_Q, Tone, false);

		// check waveforms
		if (waveformI || waveformQ)
			return(waveformI && waveformQ ? RF_MODULATION_I_Q : (waveformI ? RF_MODULATION_I : RF_MODULATION_Q));
	}

		// just return void
		return UTL_VOID;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::DefineComplexWaveform() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RF::DefineComplexWaveform (const StringS& Wave, const PinML& Pins, const FloatM& SampleRate, const FloatM& FilterFrequency, const RFModulationModeS& ModulationMode, const RFToneS& Tone)
{
	// profiler
	IDRIVER_TRACE();
    UTL_RF_SETUP::RFSetupContext rfc; // Estabish RF context for this stack context.

	// if valid pin, create complex waveforms for each mode/tone
	if (!RFSetupManager->SelectPin (Pins, RF_SETUP_SOURCE, true))
		return;

	for (RF_TONE tone = RF_TONE_1 ; tone <= RFSetupManager->GetLastTone() ; ++tone)
		if (Tone == tone || Tone == RF_TONE_BOTH)
			for (RF_MODULATION_MODE mode = RF_MODULATION_I ; mode <= RF_MODULATION_Q ; ++mode)
				if (ModulationMode == mode || ModulationMode == RF_MODULATION_I_Q)
				{
					PinML awg_pins = RFSetupManager->GetAWGPins(mode, tone);
					StringS wave = RFGetWaveformName(Wave, mode, tone);
					WaveformManager->Add(new UTL_DSP_ARBITRARY_WAVEFORM(wave, awg_pins, UTL_COMPLEX));
					UTL_DSP_WAVEFORM* waveform = RFGetWaveform<UTL_DSP_WAVEFORM>(Wave, mode, tone);
					if (waveform)
					{
						waveform->SetSampleRate(SampleRate);
						waveform->SetFilter(DSP_FILTER_LOW_PASS);
						waveform->SetFilterFrequency(FilterFrequency);
						waveform->SetRange(1.0);
						WaveformHWSetting[wave] = HWSetting(awg_pins, RF_SAMPLING_AUTO);
						//also, set sample rate on hardware
						DSPPropertyManager->WriteProperty(UTL_DSP_PR_SAMPLE_RATE, awg_pins, FloatM1D(awg_pins.GetNumPins(), SampleRate));
						RFPropertyManager->WriteProperty(UTL_RF_PR_SOURCE_FILTER_FREQUENCY, Pins, FloatM1D(Pins.GetNumPins(), FilterFrequency));
					}
				}

	if (RFWaveformManager->IsActive()) // avoid object creation
		RFWaveformManager->Add(new UTL_RF_WAVEFORM(Wave, Pins));
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::SetAWGUpconversion() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RF::SetAWGUpconversion (const PinML& Pins, const FloatM& Carrier, const DSPQInversionS& QInversion, const RFModulationModeS& ModulationMode, const RFToneS& Tone)
{
	// profiler
	IDRIVER_TRACE();
    UTL_RF_SETUP::RFSetupContext rfc; // Estabish RF context for this stack context.

	// set waveform sample rate
	for (RF_TONE tone = RF_TONE_1 ; tone <= RFSetupManager->GetLastTone() ; ++tone)
		if (Tone == tone || Tone == RF_TONE_BOTH)
			for (RF_MODULATION_MODE mode = RF_MODULATION_I ; mode <= RF_MODULATION_Q ; ++mode)
				if (ModulationMode == mode || ModulationMode == RF_MODULATION_I_Q)
				{
					PinML awg_pins = RFSetupManager->GetAWGPins(mode, tone);
					DSPPropertyManager->WriteProperty(UTL_DSP_PR_UPCONVERSION, awg_pins, UTL_DSP_UPCONVERSION_STRUCT(UTL_DSP_UPCONVERSION_ENABLE_TASK, FloatM1D(awg_pins.GetNumPins(), Carrier), 
																																																					 DSPQInversionM1D(awg_pins.GetNumPins(), DSPQInversionM(QInversion))));
				}
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::GetAWGCarrier() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------- M version
FloatM UTL_RF::GetAWGCarrier (const PinM& Pin, const RFModulationModeS& ModulationMode, const RFToneS& Tone)
{
  return GetAWGCarrier((const PinML&)Pin, ModulationMode, Tone)[0];
}

//---------- M1D version
FloatM1D UTL_RF::GetAWGCarrier (const PinML& Pins, const RFModulationModeS& ModulationMode, const RFToneS& Tone)
{
  return RFGetAWG<FloatM1D>(Pins, UTL_DSP_PR_CARRIER, ModulationMode, Tone);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::GetAWGQInversion() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------- M version
DSPQInversionM UTL_RF::GetAWGQInversion (const PinM& Pin, const RFModulationModeS& ModulationMode, const RFToneS& Tone)
{
  return GetAWGQInversion((const PinML&)Pin, ModulationMode, Tone)[0];
}

//---------- M1D version
DSPQInversionM1D UTL_RF::GetAWGQInversion (const PinML& Pins, const RFModulationModeS& ModulationMode, const RFToneS& Tone)
{
  return RFGetAWG<DSPQInversionM1D>(Pins, UTL_DSP_PR_Q_INVERSION, ModulationMode, Tone);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::DefineSineWaveform() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------- version without sampling mode
void UTL_RF::DefineSineWaveform (const StringS& Wave, const PinML& Pins, const FloatM& FilterFrequency, const FloatM& Frequency, const FloatM& Phase, const RFModulationModeS& ModulationMode, 
																 const RFToneS& Tone)
{
  DefineSineWaveform (Wave, Pins, FilterFrequency, Frequency, Phase, RF_SAMPLING_AUTO, ModulationMode, Tone);
}

//---------- full version
void UTL_RF::DefineSineWaveform (const StringS& Wave, const PinML& Pins, const FloatM& FilterFrequency, const FloatM& Frequency, const FloatM& Phase, const RFSamplingModeS SamplingMode, 
																 const RFModulationModeS& ModulationMode, const RFToneS& Tone)
{
	// profiler
	IDRIVER_TRACE();
    UTL_RF_SETUP::RFSetupContext rfc; // Estabish RF context for this stack context.

	// if valid pin, create sine waveforms for each mode/tone
	if (!RFSetupManager->SelectPin (Pins, RF_SETUP_SOURCE, true))
		return;

	for (RF_TONE tone = RF_TONE_1 ; tone <= RFSetupManager->GetLastTone() ; ++tone)
		if (Tone == tone || Tone == RF_TONE_BOTH)
			for (RF_MODULATION_MODE mode = RF_MODULATION_I ; mode <= RF_MODULATION_Q ; ++mode)
				if (ModulationMode == mode || ModulationMode == RF_MODULATION_I_Q)
				{
					PinML awg_pins = RFSetupManager->GetAWGPins(mode, tone);
					StringS wave = RFGetWaveformName(Wave, mode, tone);
					WaveformManager->Add(new UTL_DSP_SINE_WAVEFORM(wave, awg_pins, 1.0, 0.0, Frequency, Phase, 4096));
					UTL_DSP_WAVEFORM* waveform = RFGetWaveform<UTL_DSP_WAVEFORM>(Wave, mode, tone);
					if (waveform)
					{
						waveform->SetSampleRate(1.0e6);   // unused - exclusively, using sine wave generated on hw (available on swghsb)for swghsb
						waveform->SetFilter(DSP_FILTER_LOW_PASS);
						waveform->SetFilterFrequency(FilterFrequency);
						waveform->SetRange(1.0);
						waveform->SetLoopCount(0);
						WaveformHWSetting[wave] = HWSetting(awg_pins, SamplingMode);
						//also, set sample rate on hardware
						DSPPropertyManager->WriteProperty(UTL_DSP_PR_SAMPLE_RATE, awg_pins, FloatM1D(awg_pins.GetNumPins(), waveform->GetSampleRate()));
					}
				}

	if (RFWaveformManager->IsActive()) // avoid object creation
		RFWaveformManager->Add(new UTL_RF_WAVEFORM(Wave, Pins));
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::GetWaveformFrequency() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
FloatM UTL_RF::GetWaveformFrequency (const StringS& Wave, const RFModulationModeS& ModulationMode, const RFToneS& Tone)
{
    // profiler
    IDRIVER_TRACE();
    UTL_RF_SETUP::RFGetContext rfc; // Estabish RFGetContext for get operation regardless of RF/RFV2 setup.

	// check for single mode/tone
	if (ValidateModeAndToneForGet(ModulationMode, Tone))
	{
		// get waveform
		UTL_DSP_WAVEFORM* waveform = RFGetWaveform<UTL_DSP_WAVEFORM>(Wave, ModulationMode, Tone);

		// return max voltage
		if (waveform)
		{
			UTL_DSP_SINE_WAVEFORM *sineWaveform = dynamic_cast<UTL_DSP_SINE_WAVEFORM *>(waveform);

			// return sinewave frequency
			//
			if (sineWaveform)
			{
				return sineWaveform->GetFrequency();
			}
			else
			{
				UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Getting Frequency of Non-Sinewave", NO_SITES, Wave, __FILE__, __LINE__);
			}
		}
	}
	return UTL_VOID;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::GetWaveformPhase() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
FloatM UTL_RF::GetWaveformPhase (const StringS& Wave, const RFModulationModeS& ModulationMode, const RFToneS& Tone)
{
    // profiler
    IDRIVER_TRACE();
    UTL_RF_SETUP::RFGetContext rfc; // Estabish RFGetContext for get operation regardless of RF/RFV2 setup.

	// check for single mode/tone
	if (ValidateModeAndToneForGet(ModulationMode, Tone))
	{
		// get waveform
		UTL_DSP_WAVEFORM* waveform = RFGetWaveform<UTL_DSP_WAVEFORM>(Wave, ModulationMode, Tone);

		// return max voltage
		if (waveform)
		{
			UTL_DSP_SINE_WAVEFORM *sineWaveform = dynamic_cast<UTL_DSP_SINE_WAVEFORM *>(waveform);

			// return sinewave phase
			//
			if (sineWaveform)
			{
				return sineWaveform->GetPhase();
			}
			else
			{
				UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Getting Phase of Non-Sinewave", NO_SITES, Wave, __FILE__, __LINE__);
			}
		}
	}
	return UTL_VOID;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::GetWaveforms() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
StringS1D UTL_RF::GetWaveforms (const PinML& Pins)
{
  // profiler
  IDRIVER_TRACE();

  std::list< std::string >    					waveformList;
  typedef std::list < std::string >::iterator	ListIter;

  // return waveforms
  //
  StringS1D waveforms = UTL_VOID;
  UTL_CONST_WAVEFORM_MAP_ITERATOR    iter;
  UTL_WAVEFORM *waveform = WaveformManager->GetFirstWaveform(iter);
  while (waveform)
  {
    StringS  myWave = waveform->GetName();
    if (1 || waveform->GetPins() >= Pins)  // FIX
    {
        int spot = myWave.RFind( "__" );
        if ( spot > 0 )
        {
            if ( spot > myWave.Length() )
            {
                spot = myWave.Length();
            }
              waveformList.push_back( (const char *)(myWave.Substring( 0, spot )) );
        }
    }
    waveform = WaveformManager->GetNextWaveform(iter);
  }
  waveformList.sort();
  waveformList.unique();

  for ( ListIter iList = waveformList.begin(); iList != waveformList.end(); iList++ )
  {
      waveforms.Resize( waveforms.GetSize() + 1 );
      waveforms[ waveforms.GetSize() - 1 ] = iList->c_str();
  }

  return waveforms;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::LoadWaveform() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------- version without data and scaling
void UTL_RF::LoadWaveform (const StringS& Wave, const RFToneS& Tone)
{
  LoadWaveform(Wave, UTL_VOID, UTL_VOID, true, Tone);
}

//---------- version without data
void UTL_RF::LoadWaveform (const StringS& Wave, const BoolS& Scaling, const RFToneS& Tone)
{
  LoadWaveform(Wave, UTL_VOID, UTL_VOID, Scaling, Tone);
}

//---------- versions without scaling
void UTL_RF::LoadWaveform (const StringS& Wave, const FloatM1D& IData, const FloatM1D& QData, const RFToneS& Tone)
{
  LoadWaveform(Wave, IData, QData, true, Tone);
}

void UTL_RF::LoadWaveform (const StringS& Wave, const FloatM1D& IData, const FloatM1D& QData, const RFToneS& Tone, const BoolS ApplyIQSkew)
{
  LoadWaveform(Wave, IData, QData, true, Tone, ApplyIQSkew);
}

//---------- M1D version (1 tone or 2 identical tones)
void UTL_RF::LoadWaveform (const StringS& Wave, const FloatM1D& IData, const FloatM1D& QData, const BoolS& Scaling, const RFToneS& Tone)
{
  LoadWaveform(Wave, IData, QData, Scaling, Tone, true);
}

//---------- M1D version (1 tone or 2 identical tones)
void UTL_RF::LoadWaveform(const StringS& Wave, const FloatM1D& IData, const FloatM1D& QData, const BoolS& Scaling, const RFToneS& Tone, const BoolS ApplyIQSkew)
{
  // profiler
  IDRIVER_TRACE();
  UTL_RF_SETUP::RFSetupContext rfc; // Estabish RF context for this stack context.

  // load waveform
  for (RF_TONE tone = RF_TONE_1; tone <= RF_TONE_2; ++tone)
  {
    if (Tone == tone || Tone == RF_TONE_BOTH)
    {
      if (tone == RF_TONE_1 || (tone == RF_TONE_2 && RFSetupManager->IsMultiTone()))
      {
        bool	arbWaveform	 = false;
        bool	arbDataFound = false;
#ifdef	AWG_CHECK
        PinML 		AllPins;
        PinML 		IPins;
        utl_IPinML 	intIpins;
        PinML		QPins;
        utl_IPinML 	intQpins;
#endif

#ifdef	AWG_CHECK
        cout << "\t #############  LoadWavform  " << Wave << endl;
#endif

        UTL_DSP_WAVEFORM *waveformI = RFGetWaveform<UTL_DSP_WAVEFORM>(Wave, RF_MODULATION_I, tone, false);
        if (waveformI)
        {
          UTL_DSP_ARBITRARY_WAVEFORM * arbWaveformI(dynamic_cast<UTL_DSP_ARBITRARY_WAVEFORM *>(waveformI));
          if (arbWaveformI != NULL)
          {
            arbWaveform = true;
            if (IData != UTL_VOID)
            {
              arbWaveformI->SetPoints(IData.GetSize() / (arbWaveformI->IsComplex() ? 2 : 1));

              //	if Range is not set and Data is valid, use Data to autorange
              //	do this because DSP's LoadWaveformHelper will not be used
              //
              if (arbWaveformI->GetRange() == UTL_VOID)
              {
                arbWaveformI->SetRange(MATH.Max(MATH.Abs(MATH.Max(IData)), MATH.Abs(MATH.Min(IData))));
              }
              arbDataFound = true;
            }
          }
#ifdef	AWG_CHECK
          IPins	 = waveformI->GetPins();
          intIpins = UTL_GetInternalPinML(IPins);
          AllPins += IPins;
#endif
        } else if (IData != UTL_VOID)
        {
          UTL_ReportError(UTL_ERR_OBJECT_NOT_FOUND, "Waveform for I modulation not found", UTL_VOID, NO_SITES, RFGetWaveformName(Wave, RF_MODULATION_I, tone), __FILE__, __LINE__);
        }

        UTL_DSP_WAVEFORM *waveformQ = RFGetWaveform<UTL_DSP_WAVEFORM>(Wave, RF_MODULATION_Q, tone, false);
        if (waveformQ)
        {
          UTL_DSP_ARBITRARY_WAVEFORM * arbWaveformQ(dynamic_cast<UTL_DSP_ARBITRARY_WAVEFORM *>(waveformQ));
          if (arbWaveformQ != NULL)
          {
            arbWaveform = true;
            if (QData != UTL_VOID)
            {
              arbWaveformQ->SetPoints(QData.GetSize() / (arbWaveformQ->IsComplex() ? 2 : 1));

              //	if Range is not set and Data is valid, use Data to autorange
              //	do this because DSP's LoadWaveformHelper will not be used
              //
              if (arbWaveformQ->GetRange() == UTL_VOID)
              {
                arbWaveformQ->SetRange(MATH.Max(MATH.Abs(MATH.Max(QData)), MATH.Abs(MATH.Min(QData))));
              }
              arbDataFound = true;
            }
          }
#ifdef	AWG_CHECK
          QPins	 = waveformQ->GetPins();
          intQpins = UTL_GetInternalPinML(QPins);
          AllPins += QPins;
#endif
        } else if (QData != UTL_VOID)
        {
          UTL_ReportError(UTL_ERR_OBJECT_NOT_FOUND, "Waveform for Q modulation not found", UTL_VOID, NO_SITES, RFGetWaveformName(Wave, RF_MODULATION_Q, tone), __FILE__, __LINE__);
        }

        if (arbWaveform && !arbDataFound)
        {
          UTL_ReportError(UTL_ERR_OBJECT_NOT_FOUND, "No data passed for an arbitrary waveform", UTL_VOID, NO_SITES, Wave, __FILE__, __LINE__);
        }
        if (!arbWaveform && arbDataFound)
        {
          UTL_ReportError(UTL_ERR_OBJECT_NOT_FOUND, "Passing data for an arbitrary waveform", UTL_VOID, NO_SITES, Wave, __FILE__, __LINE__);
        }

#ifdef	AWG_CHECK
        if (waveformI != NULL) cout << "   WaveformI = " << waveformI->GetName() << " :: " << waveformI->GetType() << endl;
        if (waveformQ != NULL) cout << "   WaveformQ = " << waveformQ->GetName() << " :: " << waveformQ->GetType() << endl;
        cout << "   AllPins   = " << AllPins << endl;
        cout << "     IPins   = " << IPins << endl;
        cout << "     QPins   = " << QPins << endl;
#endif

        if ((Scaling || ApplyIQSkew) && (waveformI != NULL) && (waveformQ != NULL))
          {
             bool min_interpolation = (((WaveformHWSetting.find(waveformI->GetName()))->second.SamplingMode) == RF_MINIMUM_INTERPOLATION);
             bool zero_order_hold = (((WaveformHWSetting.find(waveformI->GetName()))->second.SamplingMode) == RF_ZERO_ORDER_HOLD);
             if (((waveformI->GetType() == UTL_WAVEFORM_TYPE_ARBITRARY) && (IData != UTL_VOID))
                 && ((waveformQ->GetType() == UTL_WAVEFORM_TYPE_ARBITRARY) && (QData != UTL_VOID)))
             {
	       // PinML pins(waveformI->GetPins()+waveformQ->GetPins());
	       PinML pins = RFSetupManager->GetCurrentPin(RF_SETUP_SOURCE);

                UTL_RF_WAVEFORM_LOAD_STRUCT newst = UTL_RF_WAVEFORM_LOAD_STRUCT(waveformI, IData, waveformQ, QData,UTL_VOID,UTL_VOID);
                RFPropertyManager->ReadProperty(UTL_RF_PR_WAVEFORM_LOAD, pins, newst);



                if (newst.DataICal.Valid()) 
                   DSPPropertyManager->WriteProperty(UTL_DSP_PR_WAVEFORM_LOAD, waveformI->GetPins() + waveformQ->GetPins(),UTL_DSP_WAVEFORM_LOAD_STRUCT(UTL_DSP_WAVEFORM_LOAD_NORMALIZED_TASK, waveformI, newst.DataICal, Scaling, waveformQ, newst.DataQCal, ApplyIQSkew, min_interpolation,zero_order_hold));
                else
                   DSPPropertyManager->WriteProperty(UTL_DSP_PR_WAVEFORM_LOAD, waveformI->GetPins() + waveformQ->GetPins(),UTL_DSP_WAVEFORM_LOAD_STRUCT(UTL_DSP_WAVEFORM_LOAD_NORMALIZED_TASK, waveformI, IData, Scaling, waveformQ, QData, ApplyIQSkew, min_interpolation,zero_order_hold));



             }
             else if ((waveformI->GetType() != UTL_WAVEFORM_TYPE_ARBITRARY) || (waveformQ->GetType() != UTL_WAVEFORM_TYPE_ARBITRARY))
             {

                DSPPropertyManager->WriteProperty(UTL_DSP_PR_WAVEFORM_LOAD, waveformI->GetPins() + waveformQ->GetPins(),UTL_DSP_WAVEFORM_LOAD_STRUCT(UTL_DSP_WAVEFORM_LOAD_TASK, waveformI, UTL_VOID, Scaling, waveformQ, UTL_VOID, ApplyIQSkew, min_interpolation,zero_order_hold));
             }
          }
          else
          {
          if (waveformI != NULL)
          {
            bool min_interpolation = (((WaveformHWSetting.find(waveformI->GetName()))->second.SamplingMode) == RF_MINIMUM_INTERPOLATION);
            bool zero_order_hold = (((WaveformHWSetting.find(waveformI->GetName()))->second.SamplingMode) == RF_ZERO_ORDER_HOLD);
            if ((waveformI->GetType() == UTL_WAVEFORM_TYPE_ARBITRARY) && (IData != UTL_VOID))
            {
              DSPPropertyManager->WriteProperty(UTL_DSP_PR_WAVEFORM_LOAD, waveformI->GetPins(), UTL_DSP_WAVEFORM_LOAD_STRUCT(UTL_DSP_WAVEFORM_LOAD_NORMALIZED_TASK, waveformI, IData, Scaling, ApplyIQSkew, min_interpolation, zero_order_hold));
            } 
            else if (waveformI->GetType() != UTL_WAVEFORM_TYPE_ARBITRARY)
            {
              DSPPropertyManager->WriteProperty(UTL_DSP_PR_WAVEFORM_LOAD, waveformI->GetPins(), UTL_DSP_WAVEFORM_LOAD_STRUCT(UTL_DSP_WAVEFORM_LOAD_TASK, waveformI, UTL_VOID, Scaling, ApplyIQSkew, min_interpolation, zero_order_hold));
            }
          }
          if (waveformQ != NULL)
          {
            bool min_interpolation = (((WaveformHWSetting.find(waveformQ->GetName()))->second.SamplingMode) == RF_MINIMUM_INTERPOLATION);
            bool zero_order_hold = (((WaveformHWSetting.find(waveformQ->GetName()))->second.SamplingMode) == RF_ZERO_ORDER_HOLD);
            if ((waveformQ->GetType() == UTL_WAVEFORM_TYPE_ARBITRARY) && (QData != UTL_VOID))
            {
              DSPPropertyManager->WriteProperty(UTL_DSP_PR_WAVEFORM_LOAD, waveformQ->GetPins(), UTL_DSP_WAVEFORM_LOAD_STRUCT(UTL_DSP_WAVEFORM_LOAD_NORMALIZED_TASK, waveformQ, QData, Scaling, ApplyIQSkew, min_interpolation, zero_order_hold));
            } 
            else if (waveformQ->GetType() != UTL_WAVEFORM_TYPE_ARBITRARY)
            {
              DSPPropertyManager->WriteProperty(UTL_DSP_PR_WAVEFORM_LOAD, waveformQ->GetPins(), UTL_DSP_WAVEFORM_LOAD_STRUCT(UTL_DSP_WAVEFORM_LOAD_TASK, waveformQ, UTL_VOID, Scaling, ApplyIQSkew, min_interpolation, zero_order_hold));
            }
          }
        }
      }
    }
  }
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::DeleteWaveform() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RF::DeleteWaveform (const StringS& Wave)
{
    // profiler
    IDRIVER_TRACE();
    UTL_RF_SETUP::RFSetupContext rfc; // Estabish RF context for this stack context.

    // delete both I and Q waveforms for all aplicable tones
	for (RF_TONE tone = RF_TONE_1 ; tone <= RFSetupManager->GetLastTone() ; ++tone)
		for (RF_MODULATION_MODE mode = RF_MODULATION_I ; mode <= RF_MODULATION_Q ; ++mode)
		{
			UTL_DSP_WAVEFORM* waveform = RFGetWaveform<UTL_DSP_WAVEFORM>(Wave, mode, tone, false);
			if (waveform)
			{
				// delete waveform from dsp driver
				DSPPropertyManager->WriteProperty(UTL_DSP_PR_WAVEFORM, UTL_DSP_WAVEFORM_STRUCT (UTL_DSP_WAVEFORM_DELETE_TASK, waveform));

				// delete hw settings associated with the waveform
				WaveformHWSetting.erase ( waveform->GetName() );

				// delete waveform from waveform manager
				WaveformManager->Delete(waveform);
			}
		}

	UTL_WAVEFORM *waveform(RFWaveformManager->FindWaveform(Wave));
	if (waveform)
		RFWaveformManager->Delete(waveform);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::DefineSequence() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------- version without sampling mode
void UTL_RF::DefineSequence (const StringS& Sequence, const PinML& Pins, const FloatM& SampleRate, const FloatM& FilterFrequency, const RFModulationModeS& ModulationMode, const RFToneS& Tone)
{
  DefineSequence(Sequence, Pins, SampleRate, FilterFrequency, RF_SAMPLING_AUTO, ModulationMode, Tone);
}

//---------- full version
void UTL_RF::DefineSequence (const StringS& Sequence, const PinML& Pins, const FloatM& SampleRate, const FloatM& FilterFrequency, const RFSamplingModeS& SamplingMode, 
														 const RFModulationModeS& ModulationMode, const RFToneS& Tone)
{
	// profiler
	IDRIVER_TRACE();
    UTL_RF_SETUP::RFSetupContext rfc; // Estabish RF context for this stack context.

	// if valid pin
	if (!RFSetupManager->SelectPin (Pins, RF_SETUP_SOURCE, true))
		return;

	// create actual sequence
	for (RF_TONE tone = RF_TONE_1 ; tone <= RFSetupManager->GetLastTone() ; ++tone)
		if (Tone == tone || Tone == RF_TONE_BOTH)
			for (RF_MODULATION_MODE mode = RF_MODULATION_I ; mode <= RF_MODULATION_Q ; ++mode)
				if (ModulationMode == mode || ModulationMode == RF_MODULATION_I_Q)
				{
					StringS name = RFGetWaveformName(Sequence, mode, tone);
					UTL_DSP_SEQUENCE* sequence = new UTL_DSP_SEQUENCE(name, RFSetupManager->GetAWGPins(mode, tone));
					WaveformManager->Add(sequence);
					//printf("Defining Sequence : ");name.Print();
					DSPPropertyManager->WriteProperty(UTL_DSP_PR_SEQUENCE, UTL_DSP_SEQUENCE_STRUCT (UTL_DSP_SEQUENCE_DEFINE_TASK, sequence));

					sequence->SetSampleRate(SampleRate);
					sequence->SetFilter(DSP_FILTER_LOW_PASS);
					sequence->SetFilterFrequency(FilterFrequency);
					sequence->SetRange(1.0);

					WaveformHWSetting[name] = HWSetting(RFSetupManager->GetAWGPins(mode, tone), SamplingMode);
				}

	if (RFWaveformManager->IsActive()) // avoid object creation
		RFWaveformManager->Add(new UTL_RF_WAVEFORM(Sequence, Pins)); // rfwfmgr handles sequence as waveform
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::AddSequenceWavelet() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RF::AddSequenceWavelet (const StringS& Sequence, const DSPSequenceSetupStruct& Settings, const RFModulationModeS& ModulationMode, const RFToneS& Tone)
{
    // profiler
    IDRIVER_TRACE();
    UTL_RF_SETUP::RFSetupContext rfc; // Estabish RF context for this stack context.

    // create actual sequence
    for (RF_TONE tone = RF_TONE_1 ; tone <= RF_TONE_2 ; ++tone)
    {
        for (RF_MODULATION_MODE mode = RF_MODULATION_I ; mode <= RF_MODULATION_Q ; ++mode)
        {
            if ( (ModulationMode == mode || ModulationMode == RF_MODULATION_I_Q) 
                 && (Tone == tone || Tone == RF_TONE_BOTH) )
            {
                if (tone == RF_TONE_1 || (tone == RF_TONE_2 && RFSetupManager->IsMultiTone()))
                {
					StringS waveName = RFGetWaveformName(Settings.WaveformName, mode, tone);

		    //printf("AddSequenceWavelet()\n");
		    //printf("\tSequence Name : ");seqName.Print();
		    //printf("\tWavelet  Name : ");waveName.Print();
    		
					UTL_DSP_SEQUENCE* sequence = RFGetSequence(Sequence, mode, tone);

					if (sequence)
					{

						UTL_DSP_WAVEFORM* waveform = RFGetWaveform<UTL_DSP_WAVEFORM>(Settings.WaveformName, mode, tone, false);

			if (!waveform)
			{
			    //UTL_ReportError(UTL_ERR_OBJECT_NOT_FOUND, "Cannot add to sequence - Wavelet not found", UTL_VOID, NO_SITES, Settings.WaveformName, __FILE__, __LINE__);
			    UTL_ReportError(UTL_ERR_OBJECT_NOT_FOUND, "Cannot add to sequence - Wavelet not found", UTL_VOID, NO_SITES, waveName, __FILE__, __LINE__);
			}
			else
			{
			    DSPSequenceSetupStruct waveletSettings = Settings;
			    waveletSettings.WaveformName = waveName;  // use the wavename in with ModulationMode and Tone
			    sequence->Add(new UTL_DSP_WAVELET(waveform, waveletSettings));
			}

		    }

                }

            }

        }

    }

}




//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::GetSequenceWaveletSettings() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
DSPSequenceSetupStruct UTL_RF::GetSequenceWaveletSettings (const StringS& Sequence, const UnsignedS& Index, const RFModulationModeS& ModulationMode, const RFToneS& Tone)
{
  // profiler
  IDRIVER_TRACE();
  UTL_RF_SETUP::RFGetContext rfc; // Estabish RFGetContext for get operation regardless of RF/RFV2 setup.

  // get wavelet settings
  DSPSequenceSetupStruct settings;
  settings.WaveformName = "";

  // create actual sequence
  for (RF_TONE tone = RF_TONE_1 ; tone <= RF_TONE_2 ; ++tone)
  {
      for (RF_MODULATION_MODE mode = RF_MODULATION_I ; mode <= RF_MODULATION_Q ; ++mode)
      {
	  if ( (ModulationMode == mode || ModulationMode == RF_MODULATION_I_Q) 
	       && (Tone == tone || Tone == RF_TONE_BOTH) )
	  {
	      if (tone == RF_TONE_1 || (tone == RF_TONE_2 && RFSetupManager->IsMultiTone()))
	      {
		  StringS name = Sequence + (mode == RF_MODULATION_I ? "__I" : "__Q") + (tone == RF_TONE_1 ? "" : "2");

		  UTL_DSP_SEQUENCE* sequence = (UTL_DSP_SEQUENCE*)WaveformManager->FindSequence(name);

		  if (!sequence)
		  {
		      UTL_ReportError(UTL_ERR_OBJECT_NOT_FOUND, "Sequence not found", UTL_VOID, NO_SITES, StringS(Sequence), __FILE__, __LINE__);
		  }
		  else
		  {
		      UTL_DSP_WAVELET* wavelet = (UTL_DSP_WAVELET*)sequence->GetWavelet((int) Index);
		      if (wavelet)
		      {
			  settings = wavelet->GetSettings();
			  //printf("Retrieving Wavelet settings for %s\n", (const char*)settings.WaveformName);
		      }
		      else
		      {
			  UTL_ReportError(UTL_ERR_OBJECT_NOT_FOUND, "Wavelet not found", UTL_VOID, NO_SITES, StringS(name), __FILE__, __LINE__);
		      }

		  }

	      }

	  }

      }
  }

#if 0
  UTL_DSP_SEQUENCE*    sequence = (UTL_DSP_SEQUENCE*)WaveformManager->FindSequence(Sequence);
  if (!sequence)
    UTL_ReportError(UTL_ERR_OBJECT_NOT_FOUND, "Sequence not found", UTL_VOID, NO_SITES, StringS(Sequence), __FILE__, __LINE__);
  else
  {
    UTL_DSP_WAVELET* wavelet = (UTL_DSP_WAVELET*)sequence->GetWavelet((int)Index);
    if (!wavelet)
      UTL_ReportError(UTL_ERR_OBJECT_NOT_FOUND, "Wavelet not found within sequence", UTL_VOID, NO_SITES, StringS(Sequence), __FILE__, __LINE__);
    else
      settings = wavelet->GetSettings();
  }
#endif
  // return wavelet settings
  return settings;
}




//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::GetSequenceWaveletCount() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
UnsignedS UTL_RF::GetSequenceWaveletCount (const StringS& Sequence, const RFModulationModeS& ModulationMode, const RFToneS& Tone)
{
  // profiler
  IDRIVER_TRACE();
  UTL_RF_SETUP::RFGetContext rfc; // Estabish RFGetContext for get operation regardless of RF/RFV2 setup.

  // get wavelet count
  UnsignedS waveletCount(0);

  // create actual sequence
  for (RF_TONE tone = RF_TONE_1 ; tone <= RF_TONE_2 ; ++tone)
  {
      for (RF_MODULATION_MODE mode = RF_MODULATION_I ; mode <= RF_MODULATION_Q ; ++mode)
      {
	  if ( (ModulationMode == mode || ModulationMode == RF_MODULATION_I_Q) 
	       && (Tone == tone || Tone == RF_TONE_BOTH) )
	  {
	      if (tone == RF_TONE_1 || (tone == RF_TONE_2 && RFSetupManager->IsMultiTone()))
	      {
		  StringS name = Sequence + (mode == RF_MODULATION_I ? "__I" : "__Q") + (tone == RF_TONE_1 ? "" : "2");

		  UTL_DSP_SEQUENCE* sequence = (UTL_DSP_SEQUENCE*)WaveformManager->FindSequence(name);

		  if (!sequence)
		  {
		      UTL_ReportError(UTL_ERR_OBJECT_NOT_FOUND, "Sequence not found", UTL_VOID, NO_SITES, StringS(name), __FILE__, __LINE__);
		  }
		  else
		  {
		      waveletCount = sequence->GetWaveletCount();
		      //printf("Wavelet Count for %s : ", (const char*)name); waveletCount.Print();
		  }
	      }

	  }

      }

  }



#if 0
  UTL_DSP_SEQUENCE*    sequence = (UTL_DSP_SEQUENCE*)WaveformManager->FindSequence(Sequence);
  if (!sequence)
    UTL_ReportError(UTL_ERR_OBJECT_NOT_FOUND, "Sequence not found", UTL_VOID, NO_SITES, StringS(Sequence), __FILE__, __LINE__);
  else
    wavelet_count = sequence->GetWaveletCount();
#endif

  // return wavelet count
  return waveletCount;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::GetSequences() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
StringS1D UTL_RF::GetSequences ( const PinML &Pins )
{
  // profiler
  IDRIVER_TRACE();
  UTL_RF_SETUP::RFGetContext rfc; // Estabish RFGetContext for get operation regardless of RF/RFV2 setup.

#if 0
  // get sequences
  StringS1D sequences = UTL_VOID;
  UTL_CONST_SEQUENCE_ITERATOR    iter;
  UTL_DSP_SEQUENCE* sequence = (UTL_DSP_SEQUENCE*)WaveformManager->GetFirstSequence(iter);
  while (sequence)
  {
    sequences.Resize(sequences.GetSize() + 1);
    sequences[sequences.GetSize()-1] = sequence->GetName();
    sequence = (UTL_DSP_SEQUENCE*)WaveformManager->GetNextSequence(iter);
  }
#else

	std::list< std::string >     				sequenceList;
	typedef std::list < std::string >::iterator	ListIter;

	// return sequences
	//
	StringS1D					sequences = UTL_VOID;
	UTL_CONST_SEQUENCE_MAP_ITERATOR	iter;
	UTL_DSP_SEQUENCE* sequence = (UTL_DSP_SEQUENCE*)WaveformManager->GetFirstSequence( iter );
	while ( sequence )
	{
		StringS	mySeq = sequence->GetName();
        int spot = mySeq.RFind( "__" );
        if ( spot > 0 )
        {
            if ( spot > mySeq.Length() )
            {
                spot = mySeq.Length();
            }
            sequenceList.push_back( (const char *)(mySeq.Substring( 0, spot )) );
        }
		sequence = (UTL_DSP_SEQUENCE *)WaveformManager->GetNextSequence( iter );
    }
	sequenceList.sort();
	sequenceList.unique();

	for ( ListIter iList = sequenceList.begin(); iList != sequenceList.end(); iList++ )
	{
		sequences.Resize( sequences.GetSize() + 1 );
		sequences[ sequences.GetSize() - 1 ] = iList->c_str();
	}
#endif

  // return sequences
  return sequences;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::DeleteSequence() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RF::DeleteSequence (const StringS& Sequence)
{
    // profiler 
    IDRIVER_TRACE();
    UTL_RF_SETUP::RFSetupContext rfc; // Estabish RF context for this stack context.

    // delete both I and Q sequences for all applicable tones
    for (RF_TONE tone = RF_TONE_1 ; tone <= RF_TONE_2 ; ++tone)
    {
        for (RF_MODULATION_MODE mode = RF_MODULATION_I ; mode <= RF_MODULATION_Q ; ++mode)
        {
            {
                UTL_DSP_SEQUENCE* sequence = RFGetSequence(Sequence, mode, tone, false);
                if (sequence)
                {
            //	printf("Deleting Sequence : %s\n", sequence->GetName());

                    DSPPropertyManager->WriteProperty(UTL_DSP_PR_SEQUENCE, UTL_DSP_SEQUENCE_STRUCT (UTL_DSP_SEQUENCE_DELETE_TASK, sequence));
                    
                    // delete hw settings associated with the waveform
                    WaveformHWSetting.erase( sequence->GetName() );

                    // delete sequence from the waveform manager
                    WaveformManager->Delete(sequence);
                }

            }
        }

    }

    UTL_WAVEFORM *waveform(RFWaveformManager->FindWaveform(Sequence)); // rfwfmgr handles sequence as waveform
    if (waveform)
        RFWaveformManager->Delete(waveform);
}




//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::ConnectAWG() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RF::ConnectAWG (const PinML& Pins, const RFModulationModeS& ModulationMode, const RFToneS& Tone)
{
  // profiler
  IDRIVER_TRACE();
  UTL_RF_SETUP::RFSetupContext rfc; // Estabish RF context for this stack context.

  // establish AWG COAX connectios for corrresponding RF pins
  if (RFSetupManager->SelectPin (Pins, RF_SETUP_SOURCE, true))
  {
    PinML awgPins = RFSetupManager->GetAWGPins(ModulationMode, Tone);

#ifdef	AWG_CHECK
	cout << "\t ######### ConnectAWG " << awgPins << "  Modulation " << ModulationMode << " Tone " << Tone << endl;
#endif

    DSPPropertyManager->WriteProperty(UTL_DSP_PR_CONNECT, awgPins,
				      UTL_DSP_CONNECT_STRUCT (UTL_DSP_CONNECT_TASK, DSPConnectPathM1D(awgPins.GetNumPins(), DSP_TO_COAX2), DSP_MODE_SE, CONNECT_REPLACE));

    UTL::RF_RESOURCE_MODE resourceMode = RFSetupManager->GetResourceMode(RF_SETUP_SOURCE);
    const BoolS value((resourceMode & RF_AWG_EXTERNAL) !=0);

    RFPropertyManager->WriteProperty(UTL_RF_PR_RF_AWG_EXTERNAL, value);
  }
}




//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::DisconnectAWG() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RF::DisconnectAWG (const PinML& Pins, const RFModulationModeS& ModulationMode, const RFToneS& Tone)
{
  // profiler
  IDRIVER_TRACE();
  UTL_RF_SETUP::RFSetupContext rfc; // Estabish RF context for this stack context.

  // undo AWB COAX connectios for corrresponding RF pins
  if (RFSetupManager->SelectPin (Pins, RF_SETUP_SOURCE, true))
  {
    PinML awgPins = RFSetupManager->GetAWGPins(ModulationMode, Tone);
    DSPPropertyManager->WriteProperty(UTL_DSP_PR_CONNECT, awgPins, 
				      UTL_DSP_CONNECT_STRUCT(UTL_DSP_DISCONNECT_TASK, DSPConnectPathM1D(awgPins.GetNumPins(), DSP_TO_COAX2), UTL_VOID, UTL_VOID));
  }
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::GetAWGConnectState() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------- M version
ConnectStateM UTL_RF::GetAWGConnectState (const PinM& Pin, const RFModulationModeS& ModulationMode, const RFToneS& Tone)
{
  return GetAWGConnectState((const PinML&)Pin, ModulationMode, Tone)[0];
}

//---------- M1D version
ConnectStateM1D UTL_RF::GetAWGConnectState (const PinML& Pins, const RFModulationModeS& ModulationMode, const RFToneS& Tone)
{
  return RFGetAWG<ConnectStateM1D>(Pins, UTL_DSP_PR_CONNECT_STATE_COAX2, ModulationMode, Tone);
}


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::SelectWaveform() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------- full version
void UTL_RF::SelectWaveform (const StringS& Wave, const PinML& Pins, const RFModulationModeS& ModulationMode, const RFToneS& Tone)
{
  SelectWaveform(Wave, Pins, 0, 0, ModulationMode, Tone);
}

//---------- sliced version
void UTL_RF::SelectWaveform(const StringS& Wave, const PinML& Pins, const UnsignedS& Offset, const UnsignedS& Samples, const RFModulationModeS& ModulationMode, const RFToneS& Tone)
{
	// profiler
	IDRIVER_TRACE();
    UTL_RF_SETUP::RFSetupContext rfc; // Estabish RF context for this stack context.

	// select waveform
	if (!RFSetupManager->SelectPin(Pins, RF_SETUP_SOURCE, true))
		return;

	bool isRFWaveformManagerActive(RFWaveformManager->IsActive());
	RFModulationModeS selectedModulationMode(UTL_VOID);
	RFToneS selectedTone(UTL_VOID);
	for (RF_TONE tone = RF_TONE_1; tone <= RF_TONE_2; ++tone)
	{
		if (tone == RF_TONE_1 || (tone == RF_TONE_2 && RFSetupManager->IsMultiTone()))
		{
			for (RF_MODULATION_MODE mode = RF_MODULATION_I; mode <= RF_MODULATION_Q; ++mode)
			{
				if ((ModulationMode == mode || ModulationMode == RF_MODULATION_I_Q) && (Tone == tone || Tone == RF_TONE_BOTH))
				{
					StringS wave = RFGetWaveformName(Wave, mode, tone);
					PinML awg_pins = RFSetupManager->GetAWGPins(mode, tone);
					UTL_DSP_WAVEFORM *waveform = RFGetWaveform<UTL_DSP_WAVEFORM>(Wave, mode, tone, false);
					if (waveform)
					{
						WaveformManager->Select(waveform, awg_pins);
						waveform->SetSelection(Offset, Samples);
						if (isRFWaveformManagerActive) {
							if (selectedModulationMode == UTL_VOID)
								selectedModulationMode = mode;
							else if ((selectedModulationMode == RF_MODULATION_I && mode == RF_MODULATION_Q) ||
							         (selectedModulationMode == RF_MODULATION_Q && mode == RF_MODULATION_I))
								selectedModulationMode = RF_MODULATION_I_Q;
							if (selectedTone == UTL_VOID)
								selectedTone = tone;
							else if ((selectedTone == RF_TONE_1 && tone == RF_TONE_2) ||
							         (selectedTone == RF_TONE_2 && tone == RF_TONE_1))
								selectedTone = RF_TONE_BOTH;
						}
					}
					else
					{
						UTL_DSP_SEQUENCE *sequence = RFGetSequence(Wave, mode, tone, false);
						if (sequence) {
							WaveformManager->Select(sequence, awg_pins);
							if (isRFWaveformManagerActive) {
								if (selectedModulationMode == UTL_VOID)
									selectedModulationMode = mode;
								else if ((selectedModulationMode == RF_MODULATION_I && mode == RF_MODULATION_Q) ||
								         (selectedModulationMode == RF_MODULATION_Q && mode == RF_MODULATION_I))
									selectedModulationMode = RF_MODULATION_I_Q;
								if (selectedTone == UTL_VOID)
									selectedTone = tone;
								else if ((selectedTone == RF_TONE_1 && tone == RF_TONE_2) ||
								         (selectedTone == RF_TONE_2 && tone == RF_TONE_1))
									selectedTone = RF_TONE_BOTH;
							}
						}
						else
							continue;
					}
					DSPPropertyManager->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, awg_pins, StringM1D(awg_pins.GetNumPins(), wave));
				}
			}
		}
	}

	UTL_RF_WAVEFORM *waveform(dynamic_cast<UTL_RF_WAVEFORM *>(RFWaveformManager->FindWaveform(Wave))); // rfwfmgr handles sequence as waveform
	if (waveform && selectedModulationMode != UTL_VOID && selectedTone != UTL_VOID) {
		RFWaveformManager->Select(waveform, Pins);
		waveform->SetSelection(selectedModulationMode, selectedTone);
		
        PinML wavePins = waveform->GetPins();
        RFToneS waveTone = waveform->GetSelectedTone();
        FloatM PaprDecibels = waveform->GetPapr();

        //update RF driver cache with PaPR value so that it can be used by SetSource() before Prepare()
        if (RFSetupManager->SelectPin (wavePins, RF_SETUP_SOURCE, true))
        {
            if (waveTone == RF_TONE_1 || waveTone == RF_TONE_BOTH)
                RFPropertyManager->WriteProperty (UTL_RF_PR_SOURCE_PAPR_TONE_1, wavePins, FloatM1D(wavePins.GetNumPins(), PaprDecibels));
            
            if (waveTone == RF_TONE_2 || waveTone == RF_TONE_BOTH)
                RFPropertyManager->WriteProperty (UTL_RF_PR_SOURCE_PAPR_TONE_2, wavePins, FloatM1D(wavePins.GetNumPins(), PaprDecibels));
        }
	}
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::Prepare() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RF::Prepare()
{
	// profiler
	IDRIVER_TRACE();
    UTL_RF_SETUP::RFSetupContext rfc; // Estabish RF context for this stack context.
    LTXC::Core::HWContext &hwc(LTXC::Core::HWContext::getCurrentThreadHWContext());
    LTXC::Cosmos::MicroSecDelay deferDly(hwc.usDelay());
    hwc.usDelay().clear();
    
	// check if triggers need to be resolved
	if (!RFSetupManager->GetTriggerResolved()) {
        //LTXC::Cosmos::CpuTickTime stag;
        static unsigned triggerBuildUID(0); // UTLSyncReference::RfEventManager needs a UID for each RF trigger setup.
        ++triggerBuildUID;
		// report trigger connections (data saved on ConnectTrigger() calls)
		bool resolve = false;
		for (list<TriggerInfo> ::iterator i = TriggerInfoList.begin() ; i != TriggerInfoList.end() ; ++i) {
            BoolS source = (*i).IsSource;
            PinML pins = (source ? (*i).RFPins[0] : (*i).RFPins);
            PinML dsp_pins = (source ? (*i).SubstitutePins[0] : (*i).SubstitutePins);
            if (resolve = UTL_ReportRFTriggerPins((*i).SyncRef, pins, dsp_pins, source, RFSetupManager->GetSetupID(), triggerBuildUID))
                RFSetupManager->SetReportedID(source ? RF_SETUP_SOURCE : RF_SETUP_MEASURE);
            else {
                UTL_ReportError(UTL_ERR_INVALID_SETUP, "Error reporting triggered pins", pins, NO_SITES, UTL_VOID, __FILE__, __LINE__);
                i = TriggerInfoList.erase(i);
                return;
            }
		}
		if (resolve)
			if (!UTL_ResolveRFTriggers()) {
                UTL_ReportError(UTL_ERR_INVALID_SETUP, "Error resolving triggered pins", UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
				return;
			}
        //LTXC::Cosmos::CpuTickTime etag;
        //std::cout<<"RF.Prepare trigger setup:"<<LTXC::Cosmos::SecondsValue(etag.time(stag))<<std::endl;
	}

	// just return if already prepared
	if (WaveformManager->GetPrepared()) {
	    hwc.usDelay() |= deferDly;
		return;
    }

	UTL_CONST_WAVEFORM_ITERATOR i_waveform;
	UTL_WAVEFORM *waveform = WaveformManager->GetFirstSelectedWaveform(i_waveform);
	bool done_waveform = !waveform;
	UTL_CONST_SEQUENCE_ITERATOR i_sequence;
	UTL_SEQUENCE *sequence = NULL;
	if (done_waveform)
		sequence = WaveformManager->GetFirstSelectedSequence(i_sequence);
	bool done_sequence = (done_waveform && !sequence);
	while (!done_waveform || !done_sequence)
	{
		// get hw settings for selected waveform
		HWSettingMap::iterator iHWSetting = WaveformHWSetting.find(waveform ? waveform->GetName() : sequence->GetName());
		if (iHWSetting != WaveformHWSetting.end())
		{
			PinML            hwPins              = iHWSetting->second.Pins;
			RFSamplingModeS  SamplingMode        = iHWSetting->second.SamplingMode;
			if (RF_MINIMUM_INTERPOLATION == SamplingMode)
			{
				DSPPropertyManager->WriteProperty(UTL_DSP_PR_INTERPOLATION_MODE, hwPins, BoolM1D(hwPins.GetNumPins(), true));
				DSPPropertyManager->WriteProperty(UTL_DSP_PR_LOW_SAMPLING_MODE,  hwPins, BoolM1D(hwPins.GetNumPins(), false));
			}
			else if (RF_ZERO_ORDER_HOLD == SamplingMode)
			{
				DSPPropertyManager->WriteProperty(UTL_DSP_PR_INTERPOLATION_MODE, hwPins, BoolM1D(hwPins.GetNumPins(), false));
				DSPPropertyManager->WriteProperty(UTL_DSP_PR_LOW_SAMPLING_MODE,  hwPins, BoolM1D(hwPins.GetNumPins(), true));
			}
			else
			{
				DSPPropertyManager->WriteProperty(UTL_DSP_PR_INTERPOLATION_MODE, hwPins, BoolM1D(hwPins.GetNumPins(), false));
				DSPPropertyManager->WriteProperty(UTL_DSP_PR_LOW_SAMPLING_MODE,  hwPins, BoolM1D(hwPins.GetNumPins(), false));
			}
			const UTL_DSP_ARBITRARY_WAVEFORM *arbitraryWaveForm(dynamic_cast<const UTL_DSP_ARBITRARY_WAVEFORM *>(waveform));
			if (!(arbitraryWaveForm && arbitraryWaveForm->IsComplex()))
				DSPPropertyManager->WriteProperty(UTL_DSP_PR_UPCONVERSION, hwPins, UTL_DSP_UPCONVERSION_STRUCT(UTL_DSP_UPCONVERSION_DISABLE_TASK, UTL_VOID, UTL_VOID));
		}
		if (waveform)
			done_waveform = !(waveform = WaveformManager->GetNextSelectedWaveform(i_waveform));
		if (done_waveform && !sequence)
			done_sequence = !(sequence = WaveformManager->GetFirstSelectedSequence(i_sequence));
		else if (sequence)
			done_sequence = !(sequence = WaveformManager->GetNextSelectedSequence(i_sequence));
	}

	if (WaveformManager->GetPinsToPrepare().GetNumPins() > 0)
	{
		RFWaveformManager->Prepare();

		// prepare both AWG and DIG waveforms
		// The 2 in this property write is not used by any physical drivers so the awgnh driver
		// uses it to tell that the prepare came from the RF driver (not the DSP driver).
		// The DSP driver sends value of 1
		// AWGNH hanldes Prepare from RF driver differently than from DSP driver
		DSPPropertyManager->WriteProperty(UTL_DSP_PR_PREPARE, WaveformManager->GetPinsToPrepare(), 2);

		// prepare the rf if applicable
		RFPropertyManager->WriteProperty(UTL_RF_PR_PREPARE, 0);

		// clear waveform selection
		WaveformManager->SetPrepared();
		RFWaveformManager->SetPrepared();
	}
	hwc.usDelay() |= deferDly;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::StartAWG() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RF::StartAWG (const PinML& Pins, const RFModulationModeS& ModulationMode, const RFToneS& Tone)
{
  // profiler
  IDRIVER_TRACE();
  UTL_RF_SETUP::RFSetupContext rfc; // Estabish RF context for this stack context.

  // if valid pins
  if (RFSetupManager->SelectPin (Pins, RF_SETUP_SOURCE, true))
  {
		// if waveforms prepared
		if (WaveformManager->GetPrepared())
		{
			// resolve trigger connections (if applicable)
			if (!RFSetupManager->GetTriggerResolved())
			{
				while (!TriggerInfoList.empty())
				{
					PinML subsPins = TriggerInfoList.front().SubstitutePins;
					StringS syncRef = TriggerInfoList.front().SyncRef;
					BoolS isSource = TriggerInfoList.front().IsSource;
					DSPTriggerTypeS triggerType = TriggerInfoList.front().TriggerType;
					DSPTriggerEventS triggerEvent = TriggerInfoList.front().TriggerEvent;
					IntM1D syncLines(subsPins.GetNumPins());
					if (isSource ? UTL_GetSyncRefSourceLine(syncRef, subsPins, syncLines) : UTL_GetSyncRefDestinationLine(syncRef, subsPins, syncLines))
						DSPPropertyManager->WriteProperty(UTL_DSP_PR_TRIGGER_CONNECT, subsPins, UTL_DSP_TRIGGER_CONNECT_STRUCT(UTL_DSP_TRIGGER_CONNECT_SYNCBUS_TASK, triggerType, triggerEvent, syncRef, syncLines, 
																																																									 UTL_VOID, UTL_VOID));
					else
					{
						UTL_ErrorValueList errors;
						errors.push_back(UTL_ErrorValueInfo("SyncRef", syncRef));
						errors.push_back(UTL_ErrorValueInfo("RF Pins", TriggerInfoList.front().RFPins));
						errors.push_back(UTL_ErrorValueInfo("Substitute Pins", subsPins));
						errors.push_back(UTL_ErrorValueInfo("Source/Destination Pin", StringS(isSource ? "Source" : "Destination")));
						errors.push_back(UTL_ErrorValueInfo("Trigger Type", triggerType));
						errors.push_back(UTL_ErrorValueInfo("Trigger Event", triggerEvent));
						std::stringstream msg;
						msg << "Failed to find valid sync reference line for the supplied SyncRef and Pins for the RF.StartAWG() API." << std::endl
						    << "Possible common cause include, missing or invalid SyncReferenceTable context, invalid SyncRef name definition, missing one or more Pins in the SyncRef definition, invalid PinType association for the pins, running out of sync line allocation.";
						UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg.str().c_str(), NO_SITES, errors, __FILE__, __LINE__);
						return;
					}
					TriggerInfoList.pop_front();
				}
				RFSetupManager->SetTriggerResolved();
			}

			// calls rf hwtype specific Start
			RFPropertyManager->WriteProperty(UTL_RF_PR_START, Pins, UTL_GetPgidFromPinML(Pins));

			// awg pins
			PinML awgPins = RFSetupManager->GetAWGPins(ModulationMode, Tone);

			// calls immediate version
			DSPPropertyManager->WriteProperty(UTL_DSP_PR_START, awgPins, 1);

			// clear substitue pins info from current setup
			TriggerInfoList.clear();
		}
		else
			UTL_ReportError(UTL_ERR_INVALID_SETUP, "Waveform(s) not Prepared", Pins, NO_SITES, UTL_VOID, __FILE__, __LINE__);
  }
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::StopAWG() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RF::StopAWG (const PinML& Pins, const RFModulationModeS& ModulationMode, const RFToneS& Tone)
{
    StopAWG(Pins, BoolM(false), ModulationMode, Tone);
}

void UTL_RF::StopAWG (const PinML& Pins, const BoolM& HoldLastValue, const RFModulationModeS& ModulationMode, const RFToneS& Tone)
{
  // profiler
  IDRIVER_TRACE();
  UTL_RF_SETUP::RFSetupContext rfc; // Estabish RF context for this stack context.

  // stop waveform
  if (RFSetupManager->SelectPin (Pins, RF_SETUP_SOURCE, true))
  {
      PinML    awgPins = RFSetupManager->GetAWGPins(ModulationMode, Tone);
      BoolM1D HoldLastValueM1D(awgPins.GetNumPins(), HoldLastValue);
      DSPPropertyManager->WriteProperty(UTL_DSP_PR_STOP, awgPins, UTL_DSP_STOP_STRUCT(UTL_DSP_STOP_TASK, HoldLastValueM1D));
  }
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::SetWaveformSampleRate() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RF::SetWaveformSampleRate (const StringS& Wave, const FloatM& SampleRate, const RFModulationModeS& ModulationMode, const RFToneS& Tone)
{
    // profiler
    IDRIVER_TRACE();
    UTL_RF_SETUP::RFSetupContext rfc; // Estabish RF context for this stack context.

    // set waveform sample rate
    for (RF_TONE tone = RF_TONE_1 ; tone <= RFSetupManager->GetLastTone() ; ++tone)
        if (Tone == tone || Tone == RF_TONE_BOTH)
            for (RF_MODULATION_MODE mode = RF_MODULATION_I ; mode <= RF_MODULATION_Q ; ++mode)
                if (ModulationMode == mode || ModulationMode == RF_MODULATION_I_Q)
                {
                    UTL_DSP_WAVEFORM* waveform = RFGetWaveform<UTL_DSP_WAVEFORM>(Wave, mode, tone, false);
#ifdef	AWG_CHECK
                    printf( "\tUpdate SR for waveform %s\n", waveform->GetName() );
#endif
                    if (waveform)
                    {
                        waveform->SetSampleRate(SampleRate);
                        
                        //also, set sample rate on hardware
                        PinML wavePinML = waveform->GetPins();
                        
                        DSPPropertyManager->WriteProperty(UTL_DSP_PR_SAMPLE_RATE, wavePinML, FloatM1D(wavePinML.GetNumPins(), SampleRate));
                    }
                    else
                    {
                        UTL_DSP_SEQUENCE* sequence = RFGetSequence(Wave, mode, tone, false);
                        
                        if (sequence)
                        {
                            sequence->SetSampleRate(SampleRate);
                            
                            //also, set sample rate on hardware
                            PinML seqPinML = sequence->GetPins();
                            
                            DSPPropertyManager->WriteProperty(UTL_DSP_PR_SAMPLE_RATE, seqPinML, FloatM1D(seqPinML.GetNumPins(), SampleRate));
                        }
                        else
                        {
                            // waveform/sequence by this name does not exists
			    UTL_ReportError(UTL_ERR_OBJECT_NOT_FOUND, "SampleRate cannot be set - Waveform/Sequence not found", 
					    UTL_VOID, NO_SITES, StringS(RFGetWaveformName(Wave,mode,tone)), __FILE__, __LINE__);
                        }
                    }
          
                }
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::SetWaveformFilterFrequency() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RF::SetWaveformFilterFrequency (const StringS& Wave, const FloatM& FilterFrequency, const RFModulationModeS& ModulationMode, const RFToneS& Tone)
{
    // profiler
    IDRIVER_TRACE();
    UTL_RF_SETUP::RFSetupContext rfc; // Estabish RF context for this stack context.
    
    // set waveform filter frequency
    for (RF_TONE tone = RF_TONE_1 ; tone <= RFSetupManager->GetLastTone() ; ++tone)
        if (Tone == tone || Tone == RF_TONE_BOTH)
            for (RF_MODULATION_MODE mode = RF_MODULATION_I ; mode <= RF_MODULATION_Q ; ++mode)
                if (ModulationMode == mode || ModulationMode == RF_MODULATION_I_Q)
                {
                    UTL_DSP_WAVEFORM* waveform = RFGetWaveform<UTL_DSP_WAVEFORM>(Wave, mode, tone, false);
#ifdef	AWG_CHECK
                    printf( "\tUpdate FF for waveform %s\n", waveform->GetName() );
#endif
                    if (waveform)
                    {
                        waveform->SetFilter(DSP_FILTER_LOW_PASS);
                        waveform->SetFilterFrequency(FilterFrequency);
//                        RFPropertyManager->WriteProperty(UTL_RF_PR_SOURCE_FILTER_FREQUENCY, Pins, FloatM1D(Pins.GetNumPins(), FilterFrequency)); //used in Nighthawk which doesnt support sequences
                    }
                    else
                    {
                        UTL_DSP_SEQUENCE* sequence = RFGetSequence(Wave, mode, tone, false);
                        
                        if (sequence)
                        {
                            sequence->SetFilter(DSP_FILTER_LOW_PASS);
                            sequence->SetFilterFrequency(FilterFrequency);
                        }
                        else
                        {
                            // waveform/sequence by this name does not exists
			    UTL_ReportError(UTL_ERR_OBJECT_NOT_FOUND, "FilterFrequency cannot be set - Waveform/Sequence not found", 
					    UTL_VOID, NO_SITES, StringS(RFGetWaveformName(Wave,mode,tone)), __FILE__, __LINE__);
                        }
                    }
                    
                }
}



//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::SetAWGStaticDCOnStop() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------- M version
void UTL_RF::SetAWGStaticDCOnStop (const PinML& Pins, const FloatM& value, const RFModulationModeS& ModulationMode, const RFToneS& Tone)
{
  // profiler
  IDRIVER_TRACE();
  UTL_RF_SETUP::RFSetupContext rfc; // Estabish RF context for this stack context.

  // set common mode offset
  if (RFSetupManager->SelectPin (Pins, RF_SETUP_SOURCE, true))
  {
    PinML awg_pins = RFSetupManager->GetAWGPins(ModulationMode, Tone);
    FloatM1D  lastValueM1D (awg_pins.GetNumPins(), value);

    DSPPropertyManager->WriteProperty(UTL_DSP_PR_STOP_LEVEL, awg_pins, lastValueM1D);
  }
}



//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::SetAWGCommonModeOffset() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------- M version
void UTL_RF::SetAWGCommonModeOffset (const PinML& Pins, const FloatM& Offset, const RFModulationModeS& ModulationMode, const RFToneS& Tone)
{
  SetAWGCommonModeOffset(Pins, FloatM1D(Pins.GetNumPins(), Offset), ModulationMode, Tone);
}

//---------- M1D version
void UTL_RF::SetAWGCommonModeOffset (const PinML& Pins, const FloatM1D& Offset, const RFModulationModeS& ModulationMode, const RFToneS& Tone)
{
  // profiler
  IDRIVER_TRACE();
  UTL_RF_SETUP::RFSetupContext rfc; // Estabish RF context for this stack context.

  if (RFSetupManager->SelectPin (Pins, RF_SETUP_SOURCE, true))
    RFPropertyManager->WriteProperty(UTL_RF_PR_TO_DSP_GAIN_OFFSET, Pins, UTL_RF_TO_DSP_GAIN_OFFSET_STRUCT(UTL_VOID, Offset, ModulationMode, Tone));
      
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::GetAWGCommonModeOffset() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------- M version
FloatM UTL_RF::GetAWGCommonModeOffset (const PinM& Pin, const RFModulationModeS& ModulationMode, const RFToneS& Tone)
{
  return GetAWGCommonModeOffset((const PinML&)Pin, ModulationMode, Tone)[0];
}

//---------- M1D version
FloatM1D UTL_RF::GetAWGCommonModeOffset (const PinML& Pins, const RFModulationModeS& ModulationMode, const RFToneS& Tone)
{
	return RFGetAWG<FloatM1D>(Pins, UTL_DSP_PR_OFFSET, ModulationMode, Tone);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::SetAWGGain() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------- M version
void UTL_RF::SetAWGGain (const PinML& Pins, const FloatM& Gain, const DSPGainTypeS& Type, const RFModulationModeS& ModulationMode, const RFToneS& Tone)
{
  SetAWGGain(Pins, FloatM1D(Pins.GetNumPins(), Gain), Type, ModulationMode, Tone);
}

//---------- M1D version
void UTL_RF::SetAWGGain (const PinML& Pins, const FloatM1D& Gain, const DSPGainTypeS& Type, const RFModulationModeS& ModulationMode, const RFToneS& Tone)
{
  // profiler
  IDRIVER_TRACE();
  UTL_RF_SETUP::RFSetupContext rfc; // Estabish RF context for this stack context.

  if (RFSetupManager->SelectPin (Pins, RF_SETUP_SOURCE, true))
    RFPropertyManager->WriteProperty(UTL_RF_PR_TO_DSP_GAIN_OFFSET, Pins, UTL_RF_TO_DSP_GAIN_OFFSET_STRUCT(Type, Gain, ModulationMode, Tone));
  
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::GetAWGGain() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------- M version
FloatM UTL_RF::GetAWGGain (const PinM& Pin, const DSPGainTypeS& Type, const RFModulationModeS& ModulationMode, const RFToneS& Tone)
{
  return GetAWGGain((const PinML&)Pin, Type, ModulationMode, Tone)[0];
}

//---------- M1D version
FloatM1D UTL_RF::GetAWGGain (const PinML& Pins, const DSPGainTypeS& Type, const RFModulationModeS& ModulationMode, const RFToneS& Tone)
{
  switch(Type)
  {
    case DSP_ANALOG_GAIN:
    {
      return RFGetAWG<FloatM1D>(Pins,UTL_DSP_PR_ANALOG_GAIN, ModulationMode, Tone);
      break;
    }
    
    case DSP_AUTO_GAIN:
    {
      return RFGetAWG<FloatM1D>(Pins,UTL_DSP_PR_AUTO_GAIN, ModulationMode, Tone);
      break;
    }  
         
    default: // case DSP_DIGITAL_GAIN:
    {
      return RFGetAWG<FloatM1D>(Pins,UTL_DSP_PR_DIGITAL_GAIN, ModulationMode, Tone);
      break;
    } 
  }// switch
  
}


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::SetWaveformLoopCount() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RF::SetWaveformLoopCount (const StringS& Wave, const UnsignedM& LoopCount, const RFModulationModeS& ModulationMode, const RFToneS& Tone)
{
  // profiler
  IDRIVER_TRACE();
  UTL_RF_SETUP::RFSetupContext rfc; // Estabish RF context for this stack context.

  // set waveform loop count
	for (RF_TONE tone = RF_TONE_1 ; tone <= RFSetupManager->GetLastTone() ; ++tone)
		if (Tone == tone || Tone == RF_TONE_BOTH)
			for (RF_MODULATION_MODE mode = RF_MODULATION_I ; mode <= RF_MODULATION_Q ; ++mode)
				if (ModulationMode == mode || ModulationMode == RF_MODULATION_I_Q)
        {
          UTL_DSP_WAVEFORM* waveform = FindDSPWaveform(WaveformManager, Wave + (mode == RF_MODULATION_I ? "__I" : "__Q") + (tone == RF_TONE_1 ? "" : "2"));

          if (waveform)
          {
						waveform->SetLoopCount(LoopCount);
					}
				}
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::GetWaveformLoopCount() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
UnsignedM UTL_RF::GetWaveformLoopCount (const StringS& Wave, const RFModulationModeS& ModulationMode, const RFToneS& Tone)
{
    // profiler
    IDRIVER_TRACE();
    UTL_RF_SETUP::RFGetContext rfc; // Estabish RFGetContext for get operation regardless of RF/RFV2 setup.

	// check for single mode/tone
	if (ValidateModeAndToneForGet(ModulationMode, Tone))
	{
		// get waveform
		UTL_DSP_WAVEFORM* waveform = RFGetWaveform<UTL_DSP_WAVEFORM>(Wave, ModulationMode, Tone);

		// return loop count
		if (waveform)
			return waveform->GetLoopCount();
	}

	return UTL_VOID;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::SetWaveformPAPR() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RF::SetWaveformPAPR(StringS const &Wave, FloatM const &PaprDecibels)
{
  // profiler
  IDRIVER_TRACE();
  UTL_RF_SETUP::RFSetupContext rfc; // Estabish RF context for this stack context.

  UTL_RF_WAVEFORM *waveform(dynamic_cast<UTL_RF_WAVEFORM *>(RFWaveformManager->FindWaveform(Wave))); // rfwfmgr handles sequence as waveform
  // check existence
  if (!waveform) {
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Waveform or Sequence not defined", UTL_VOID, NO_SITES, "Wave", Wave, __FILE__, __LINE__);
    return;
  }

  // check constraints
  if (UTL_VOID == PaprDecibels || 0.0 > PaprDecibels || 30.0 < PaprDecibels) {
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "PaprDecibels is out of range", UTL_VOID, NO_SITES,
                    "Wave", Wave,
                    "PaprDecibels", PaprDecibels,
                    "Min", FloatS(0.0),
                    "Max", FloatS(30.0),
                    __FILE__, __LINE__);
    return;
  }

  waveform->SetPapr(PaprDecibels);
  PinML wavePins = waveform->GetPins();
  RFToneS waveTone = waveform->GetSelectedTone();

  //update RF driver cache with PaPR value if waveform is selected so that it can be used by SetSource() before Prepare()
  if (RFWaveformManager->IsSelected(waveform) && RFSetupManager->SelectPin (wavePins, RF_SETUP_SOURCE, true))
  {
    if (waveTone == RF_TONE_1 || waveTone == RF_TONE_BOTH)
        RFPropertyManager->WriteProperty (UTL_RF_PR_SOURCE_PAPR_TONE_1, wavePins, FloatM1D(wavePins.GetNumPins(), PaprDecibels));
    
    if (waveTone == RF_TONE_2 || waveTone == RF_TONE_BOTH)
        RFPropertyManager->WriteProperty (UTL_RF_PR_SOURCE_PAPR_TONE_2, wavePins, FloatM1D(wavePins.GetNumPins(), PaprDecibels));
  }
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::GetWaveformPAPR() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
FloatM UTL_RF::GetWaveformPAPR(StringS const &Wave)
{
  // profiler
  IDRIVER_TRACE();
  UTL_RF_SETUP::RFGetContext rfc; // Estabish RFGetContext for get operation regardless of RF/RFV2 setup.

  UTL_RF_WAVEFORM *waveform(dynamic_cast<UTL_RF_WAVEFORM *>(RFWaveformManager->FindWaveform(Wave))); // rfwfmgr handles sequence as waveform
  // check existence
  if (!waveform) {
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Waveform or Sequence not defined", UTL_VOID, NO_SITES, "Wave", Wave, __FILE__, __LINE__);
    return UTL_VOID;
  }

  return waveform->GetPapr();
}


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::SetSourceAlcMode() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RF::SetSourceAlcMode(PinML const &Pins, RFAlcModeM const &AlcMode, RFToneS const &Tone)
{
  // profiler
  IDRIVER_TRACE();
  UTL_RF_SETUP::RFSetupContext rfc; // Estabish RF context for this stack context.

  if (!RFSetupManager->SelectPin(Pins, RF_SETUP_SOURCE, true)) // SelectPin reports error "No setup currently selected" if failing
    return;

  // set ALC
  RFAlcModeM1D AlcModeM1D(Pins.GetNumPins(), AlcMode);
  for (RF_TONE tone = RF_TONE_1 ; tone <= RFSetupManager->GetLastTone() ; ++tone)
    if (Tone == tone || Tone == RF_TONE_BOTH) {
      RFPropertyManager->WriteProperty((RF_TONE_2 == tone) ? UTL_RF_PR_SOURCE_ALC_MODE_TONE_2 : UTL_RF_PR_SOURCE_ALC_MODE_TONE_1, Pins, AlcModeM1D);
    }
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::GetSourceAlcMode() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
RFAlcModeM UTL_RF::GetSourceAlcMode(PinM const &Pin, RFToneS const &Tone)
{
  return GetSourceAlcMode((PinML const &) Pin, Tone)[0];
}

RFAlcModeM1D UTL_RF::GetSourceAlcMode(PinML const &Pins, RFToneS const &Tone)
{
  if (!RFSetupManager->SelectPin(Pins, RF_SETUP_SOURCE, true)) // SelectPin reports error "No setup currently selected" if failing
    return UTL_VOID;

  if (RF_TONE_1 != Tone && RF_TONE_2 != Tone) {
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Tone is invalid - only RF_TONE_1 or RF_TONE_2 is supported", Pins, NO_SITES, "Invalid Tone", Tone, __FILE__, __LINE__);
    return UTL_VOID;
  }

  return RFGet<RFAlcModeM1D>(Pins, (RF_TONE_2 == Tone) ? UTL_RF_PR_SOURCE_ALC_MODE_TONE_2 : UTL_RF_PR_SOURCE_ALC_MODE_TONE_1);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::EnableAWGMarker() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RF::EnableAWGMarker (const PinML& Pins, const DSPMarkerS& Marker, const RFModulationModeS& ModulationMode, const RFToneS& Tone)
{
  // profiler
  IDRIVER_TRACE();
  UTL_RF_SETUP::RFSetupContext rfc; // Estabish RF context for this stack context.

  // enables marker
  if (RFSetupManager->SelectPin (Pins, RF_SETUP_SOURCE, true))
		for (RF_TONE tone = RF_TONE_1 ; tone <= RFSetupManager->GetLastTone() ; ++tone)
			if (Tone == tone || Tone == RF_TONE_BOTH)
				for (RF_MODULATION_MODE mode = RF_MODULATION_I ; mode <= RF_MODULATION_Q ; ++mode)
					if (ModulationMode == mode || ModulationMode == RF_MODULATION_I_Q)
						DSPPropertyManager->WriteProperty(UTL_DSP_PR_MARKER, RFSetupManager->GetAWGPins(mode, tone), UTL_DSP_MARKER_STRUCT (UTL_DSP_MARKER_ENABLE_TASK, NULL, Marker, UTL_VOID, false));
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::DisableAWGMarker() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RF::DisableAWGMarker (const PinML& Pins, const DSPMarkerS& Marker, const RFModulationModeS& ModulationMode, const RFToneS& Tone)
{
  // profiler
  IDRIVER_TRACE();
  UTL_RF_SETUP::RFSetupContext rfc; // Estabish RF context for this stack context.

  // disables marker
  if (RFSetupManager->SelectPin (Pins, RF_SETUP_SOURCE, true))
		for (RF_TONE tone = RF_TONE_1 ; tone <= RFSetupManager->GetLastTone() ; ++tone)
			if (Tone == tone || Tone == RF_TONE_BOTH)
				for (RF_MODULATION_MODE mode = RF_MODULATION_I ; mode <= RF_MODULATION_Q ; ++mode)
					if (ModulationMode == mode || ModulationMode == RF_MODULATION_I_Q)
						DSPPropertyManager->WriteProperty(UTL_DSP_PR_MARKER, RFSetupManager->GetAWGPins(mode, tone), UTL_DSP_MARKER_STRUCT (UTL_DSP_MARKER_DISABLE_TASK, NULL, Marker, UTL_VOID, false));
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::GetAWGMarkerState() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
BoolM1D UTL_RF::GetAWGMarkerState (const PinML& Pins, const DSPMarkerS& Marker, const RFModulationModeS& ModulationMode, const RFToneS& Tone)
{
  // profiler
  IDRIVER_TRACE();
  UTL_RF_SETUP::RFGetContext rfc; // Estabish RFGetContext for get operation regardless of RF/RFV2 setup.

  // if not valid pin
  //
  if (!RFSetupManager->SelectPin (Pins, RF_SETUP_SOURCE, true))
    return UTL_VOID;

  // return marker states
  //
  PinML awg_pins = RFSetupManager->GetAWGPins(ModulationMode, Tone);

  BoolM1D result( awg_pins.GetNumPins() );

  DSPPropertyManager->WriteProperty( UTL_DSP_PR_MARKER, awg_pins, 
							  UTL_DSP_MARKER_STRUCT( UTL_DSP_MARKER_GET_STATE_TASK, NULL, Marker, UTL_VOID, false ) );

  DSPPropertyManager->GetProperty( UTL_DSP_PR_MARKER_STATE, awg_pins, result );

  return result;

}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::LoadAWGMarkers() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------- version without marker and single shot
void UTL_RF::LoadAWGMarkers (const StringS& Wave, const PinML& Pins, const UnsignedM2D& Data, const RFModulationModeS& ModulationMode, const RFToneS& Tone)
{
  LoadAWGMarkers (Wave, Pins, DSP_MARKER_ALL, Data, false, ModulationMode, Tone);
}

//---------- version without single shot
void UTL_RF::LoadAWGMarkers (const StringS& Wave, const PinML& Pins, const DSPMarkerS& Marker, const UnsignedM2D& Data, const RFModulationModeS& ModulationMode, const RFToneS& Tone)
{
  LoadAWGMarkers (Wave, Pins, Marker, Data, false, ModulationMode, Tone);
}

//---------- version without marker
void UTL_RF::LoadAWGMarkers (const StringS& Wave, const PinML& Pins, const UnsignedM2D& Data, const BoolS SingleShot, const RFModulationModeS& ModulationMode, const RFToneS& Tone)
{
  LoadAWGMarkers (Wave, Pins, DSP_MARKER_ALL, Data, SingleShot, ModulationMode, Tone);
}

//---------- full version
void UTL_RF::LoadAWGMarkers (const StringS& Wave, const PinML& Pins, const DSPMarkerS& Marker, const UnsignedM2D& Data, const BoolS SingleShot, const RFModulationModeS& ModulationMode, 
														 const RFToneS& Tone)
{
	// profiler
	IDRIVER_TRACE();
    UTL_RF_SETUP::RFSetupContext rfc; // Estabish RF context for this stack context.

	// if valid pins
	if (RFSetupManager->SelectPin (Pins, RF_SETUP_SOURCE, true))
		for (RF_TONE tone = RF_TONE_1 ; tone <= RFSetupManager->GetLastTone() ; ++tone)
			if (Tone == tone || Tone == RF_TONE_BOTH)
				for (RF_MODULATION_MODE mode = RF_MODULATION_I ; mode <= RF_MODULATION_Q ; ++mode)
					if (ModulationMode == mode || ModulationMode == RF_MODULATION_I_Q)
					{
						UTL_DSP_WAVEFORM* waveform = RFGetWaveform<UTL_DSP_WAVEFORM>(Wave, mode, tone);
						if (waveform)
							DSPPropertyManager->WriteProperty(UTL_DSP_PR_MARKER, RFSetupManager->GetAWGPins(mode, tone), UTL_DSP_MARKER_STRUCT (UTL_DSP_MARKER_LOAD_TASK, waveform, Marker, Data, 
																																																																						SingleShot));
					}
}

//-------------------------------------------------------------------------------------------------
// UTL_RF::ClearAWGMarker()
//-------------------------------------------------------------------------------------------------
//---------- version without marker type
void UTL_RF::ClearAWGMarker(const StringS& Wave, const PinML& Pins, const RFModulationModeS& ModulationMode, const RFToneS& Tone)
{
  ClearAWGMarker( Wave, Pins, DSP_MARKER_ALL, ModulationMode, Tone );
}

//---------- full version
void UTL_RF::ClearAWGMarker(const StringS& Wave, const PinML& Pins, const DSPMarkerS& Marker, const RFModulationModeS& ModulationMode, const RFToneS& Tone)
{
	// profiler
	IDRIVER_TRACE();
    UTL_RF_SETUP::RFSetupContext rfc; // Estabish RF context for this stack context.

	// if valid pins
	if (RFSetupManager->SelectPin(Pins, RF_SETUP_SOURCE, true))
		for (RF_TONE tone = RF_TONE_1; tone <= RFSetupManager->GetLastTone(); ++tone)
			if (Tone == tone || Tone == RF_TONE_BOTH)
				for (RF_MODULATION_MODE mode = RF_MODULATION_I; mode <= RF_MODULATION_Q; ++mode)
					if (ModulationMode == mode || ModulationMode == RF_MODULATION_I_Q)
					{
						UTL_DSP_WAVEFORM* waveform = RFGetWaveform<UTL_DSP_WAVEFORM>(Wave, mode, tone);
						if (waveform)
							DSPPropertyManager->WriteProperty(UTL_DSP_PR_MARKER, RFSetupManager->GetAWGPins(mode, tone), UTL_DSP_MARKER_STRUCT(UTL_DSP_MARKER_CLEAR_TASK, waveform, Marker, UTL_VOID, UTL_VOID));
					}
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::GetAWGInterpolationRatio() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------- M version
UnsignedM UTL_RF::GetAWGInterpolationRatio (const PinM& Pin, const RFModulationModeS& ModulationMode, const RFToneS& Tone)
{
  return GetAWGInterpolationRatio((const PinML&)Pin, ModulationMode, Tone)[0];
}

//---------- M1D version
UnsignedM1D UTL_RF::GetAWGInterpolationRatio (const PinML& Pins, const RFModulationModeS& ModulationMode, const RFToneS& Tone)
{
	int				numPins = Pins.GetNumPins();
	UnsignedM1D		hwInterpRatio( numPins, 1 );
	UnsignedM1D		swInterpRatio( numPins, 1 );

	swInterpRatio = RFGetAWG<UnsignedM1D>(Pins, UTL_DSP_PR_INTERPOLATION_RATIO_SW, ModulationMode, Tone);
	hwInterpRatio = RFGetAWG<UnsignedM1D>(Pins, UTL_DSP_PR_INTERPOLATION_RATIO,    ModulationMode, Tone);

	for (SiteIter i_site = ActiveSites.Begin() ; !i_site.End() ; ++i_site)
	{
		for (int pin_index = 0 ; pin_index < numPins ; pin_index++)
		{
			if ( swInterpRatio[ *i_site ][ pin_index ] == 0 )
			{
				swInterpRatio[ *i_site ][ pin_index ] = 1;
			}
			if ( hwInterpRatio[ *i_site ][ pin_index ] == 0 )
			{
				hwInterpRatio[ *i_site ][ pin_index ] = 1;
			}
		}
	}
#ifdef	AWG_CHECK
	cout << "\t #########  swInterpRatio : " << swInterpRatio << endl;
	cout << "\t #########  hwInterpRatio : " << hwInterpRatio << endl;
#endif

	return ( swInterpRatio * hwInterpRatio );
}

//---------- M version
UnsignedM UTL_RF::GetAWGInterpolationRatio (const PinM& Pin, const RFModulationModeS& ModulationMode, const RFToneS& Tone, const RFInterpolationTypeS& Type)
{
  return GetAWGInterpolationRatio((const PinML&)Pin, ModulationMode, Tone, Type)[0];
}

//---------- M1D version
UnsignedM1D UTL_RF::GetAWGInterpolationRatio (const PinML& Pins, const RFModulationModeS& ModulationMode, const RFToneS& Tone, const RFInterpolationTypeS& Type)
{
	if (Type == RF_SW_INTERPOLATION)
		return RFGetAWG<UnsignedM1D>(Pins, UTL_DSP_PR_INTERPOLATION_RATIO_SW, ModulationMode, Tone);
	else
		return RFGetAWG<UnsignedM1D>(Pins, UTL_DSP_PR_INTERPOLATION_RATIO, ModulationMode, Tone);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::GetAWGUpconversionMode() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------- M version
BoolM	UTL_RF::GetAWGUpconversionMode (const PinM& Pin, const RFModulationModeS& ModulationMode, const RFToneS& Tone)
{
  return GetAWGUpconversionMode((const PinML&)Pin, ModulationMode, Tone)[0];
}

//---------- M1D version
BoolM1D	 UTL_RF::GetAWGUpconversionMode (const PinML& Pins, const RFModulationModeS& ModulationMode, const RFToneS& Tone)
{
	return RFGetAWG<BoolM1D>(Pins, UTL_DSP_PR_UPCONVERSION_STATUS, ModulationMode, Tone);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::SetAWGSequencerJump() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------- M version
void UTL_RF::SetAWGSequencerJump(const PinML& Pins, const StringM& Label, const RFModulationModeS& ModulationMode, const RFToneS& Tone)
{
	// profiler
	IDRIVER_TRACE();
    UTL_RF_SETUP::RFSetupContext rfc; // Estabish RF context for this stack context.

	// setup sequencer jump label
	if (RFSetupManager->SelectPin(Pins, RF_SETUP_SOURCE, true))
	{
		PinML awgPinML = RFSetupManager->GetAWGPins(ModulationMode, Tone);
		StringM1D LabelM1D(awgPinML.GetNumPins(), Label);
		SetAWGSequencerJump(Pins, LabelM1D, ModulationMode, Tone);
	}
}

//---------- M1D version
void UTL_RF::SetAWGSequencerJump(const PinML& Pins, const StringM1D& Label, const RFModulationModeS& ModulationMode, const RFToneS& Tone)
{
    // profiler
    IDRIVER_TRACE();
    UTL_RF_SETUP::RFSetupContext rfc; // Estabish RF context for this stack context.

	// setup sequencer jump label
	if (RFSetupManager->SelectPin(Pins, RF_SETUP_SOURCE, true))
	{
		PinML awgPinML = RFSetupManager->GetAWGPins(ModulationMode, Tone);

		StringM1D LabelM1D = Label;
		if (Label.GetSize() == awgPinML.GetNumPins())
		{
			DSPPropertyManager->WriteProperty(UTL_DSP_PR_SEQUENCER_JUMP, awgPinML, LabelM1D);
		}
		else
		{
			UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "SetAWGSequencerJump: StringM1D containing Sequence label is incorrectly sized",
											awgPinML, NO_SITES,
											"Incorrect Size", IntS(Label.GetSize()),
											"Expected Size", IntS(awgPinML.GetNumPins()),
											__FILE__, __LINE__);
		}
	}
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::GetAWGConverterRate() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------- M version
FloatM UTL_RF::GetAWGConverterRate (const PinM& Pin, const RFModulationModeS& ModulationMode, const RFToneS& Tone)
{
  return GetAWGConverterRate((const PinML&)Pin, ModulationMode, Tone)[0];
}

//---------- M1D version
FloatM1D UTL_RF::GetAWGConverterRate (const PinML& Pins, const RFModulationModeS& ModulationMode, const RFToneS& Tone)
{
  return RFGetAWG<FloatM1D>(Pins, UTL_DSP_PR_OUTPUT_CLOCK_FREQUENCY, ModulationMode, Tone);
	//return RFGetAWG<FloatM1D>(Pins, UTL_DSP_PR_CONVERTER_RATE, ModulationMode, Tone);
}




//#####################################################################################################################################################################################################
// MEASURE
//#####################################################################################################################################################################################################
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::SetMeasure() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------- M version
void UTL_RF::SetMeasure (const PinML& Pins, const RFMeasureModeS& Mode, const FloatM& Level, const FloatM& Frequency, const FloatM& ResBand, const UnsignedS& Averages, 
			 const RFAverageModeS& AverageMode, const RFSyncModeS& SyncMode, const BoolS& SyncDDC, const BoolS& UTPSync)
{
  int pins = Pins.GetNumPins();
  SetMeasure (Pins, Mode, FloatM1D(pins, Level), FloatM1D(pins, Frequency), FloatM1D(pins, ResBand), Averages, AverageMode, SyncMode, SyncDDC, UTPSync);
}

//---------- M1D version
void UTL_RF::SetMeasure (const PinML& Pins, const RFMeasureModeS& Mode, const FloatM1D& Level, const FloatM1D& Frequency, const FloatM1D& ResBand, const UnsignedS& Averages, 
                         const RFAverageModeS& AverageMode, const RFSyncModeS& SyncMode, const BoolS& SyncDDC, const BoolS& UTPSync)
{
  // profiler
  IDRIVER_TRACE();
  UTL_RF_SETUP::RFSetupContext rfc; // Estabish RF context for this stack context.

  MeasureUserUsed	= false;

  // if valid pins
  if (RFSetupManager->SelectPin (Pins, RF_SETUP_MEASURE, true))
  {
    // save measure type
    RFMeasureType = RF_MEASURE_TYPE_SCALAR;

    // write to property
    RFPropertyManager->WriteProperty (UTL_RF_PR_MEASURE_SETUP, Pins, UTL_RF_MEASURE_STRUCT(UTL_RF_MEASURE_SETUP_TASK, Mode, Level, Frequency, 1, ResBand, Averages, AverageMode, SyncMode, SyncDDC, UTPSync));
  }
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::SetMeasureEnvelopePower() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RF::SetMeasureEnvelopePower (const PinML& Pins, const UnsignedS& Window, const UnsignedS& Hold, const UnsignedS& Ratio)
{
  // profiler
  IDRIVER_TRACE();
  UTL_RF_SETUP::RFSetupContext rfc; // Estabish RF context for this stack context.

  int numPins = Pins.GetNumPins();  
  SetMeasureEnvelopePowerM(Pins, UnsignedM1D(numPins, (unsigned int)Window), UnsignedM1D(numPins, (unsigned int)Hold), Ratio);
}

void UTL_RF::SetMeasureEnvelopePowerM (const PinML& Pins, const UnsignedM& Window, const UnsignedM& Hold, const UnsignedS& Ratio)
{
  // profiler
  IDRIVER_TRACE();
  UTL_RF_SETUP::RFSetupContext rfc; // Estabish RF context for this stack context.
  
  int numPins = Pins.GetNumPins();       
  SetMeasureEnvelopePowerM(Pins, UnsignedM1D(numPins, Window), UnsignedM1D(numPins, Hold), Ratio);
}

void UTL_RF::SetMeasureEnvelopePowerM (const PinML& Pins, const UnsignedM1D& Window, const UnsignedM1D& Hold, const UnsignedS& Ratio)
{
  // profiler
  IDRIVER_TRACE();
  UTL_RF_SETUP::RFSetupContext rfc; // Estabish RF context for this stack context.

  // if valid pins
  if (RFSetupManager->SelectPin (Pins, RF_SETUP_MEASURE, true))
    RFPropertyManager->WriteProperty (UTL_RF_PR_ENVELOPE_POWER, Pins, UTL_RF_ENVELOPE_POWER_STRUCT(UTL_RF_ENVELOPE_POWER_SETUP_TASK, Window, Hold, UnsignedM1D(Pins.GetNumPins(), (unsigned int)Ratio)));
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::GetMeasureMode() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------- M version
RFMeasureModeM UTL_RF::GetMeasureMode (const PinM& Pin)
{
  return GetMeasureMode ((const PinML&) Pin)[0];
}

//---------- ML version
RFMeasureModeM1D UTL_RF::GetMeasureMode (const PinML& Pins)
{
  return RFGet<RFMeasureModeM1D>(Pins, UTL_RF_PR_MEASURE_MODE);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::GetMeasureLevel() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------- M version
FloatM UTL_RF::GetMeasureLevel (const PinM& Pin)
{
  return GetMeasureLevel ((const PinML&) Pin)[0];
}

//---------- ML version
FloatM1D UTL_RF::GetMeasureLevel (const PinML& Pins)
{
  return RFGet<FloatM1D>(Pins, UTL_RF_PR_MEASURE_LEVEL);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::GetMeasureFrequency() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------- M version
FloatM UTL_RF::GetMeasureFrequency (const PinM& Pin)
{
  return GetMeasureFrequency ((const PinML&) Pin)[0];
}

//---------- ML version
FloatM1D UTL_RF::GetMeasureFrequency (const PinML& Pins)
{
  return RFGet<FloatM1D>(Pins, UTL_RF_PR_MEASURE_FREQUENCY);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::GetSweptMeasureFrequencies() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
FloatS1D UTL_RF::GetSweptMeasureFrequencies ()
{
  FloatS1D value;
  RFPropertyManager->GetProperty (UTL_RF_PR_SWEPT_MEASURE_FREQUENCIES, value);
  return value;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::GetMeasureResolutionBandwidth() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------- M version
FloatM UTL_RF::GetMeasureResolutionBandwidth (const PinM& Pin)
{
  return GetMeasureResolutionBandwidth ((const PinML&) Pin)[0];
}

//---------- ML version
FloatM1D UTL_RF::GetMeasureResolutionBandwidth (const PinML& Pins)
{
  return RFGet<FloatM1D>(Pins, UTL_RF_PR_RESOLUTION_BANDWIDTH);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::GetRatioAverages() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------- M version
UnsignedM UTL_RF::GetRatioAverages (const PinM& Pin)
{
  return GetRatioAverages ((const PinML&) Pin)[0];
}

//---------- ML version
UnsignedM1D UTL_RF::GetRatioAverages (const PinML& Pins)
{
  return RFGet<UnsignedM1D>(Pins, UTL_RF_PR_VECTOR_RATIO_AVERAGES);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::GetMeasureAverages() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------- M version
UnsignedM UTL_RF::GetMeasureAverages (const PinM& Pin)
{
  return GetMeasureAverages ((const PinML&) Pin)[0];
}

//---------- ML version
UnsignedM1D UTL_RF::GetMeasureAverages (const PinML& Pins)
{
  return RFGet<UnsignedM1D>(Pins, UTL_RF_PR_AVERAGES);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::GetMeasureAverageMode() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------- M version
RFAverageModeM UTL_RF::GetMeasureAverageMode (const PinM& Pin)
{
  return GetMeasureAverageMode ((const PinML&) Pin)[0];
}

//---------- ML version
RFAverageModeM1D UTL_RF::GetMeasureAverageMode (const PinML& Pins)
{
  return RFGet<RFAverageModeM1D>(Pins, UTL_RF_PR_AVERAGE_MODE);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::ReadPower() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------- M version
void UTL_RF::ReadPower (const PinM& Pin, FloatM& Data, const FloatM& SimData)
{
  // read into temporary array
  FloatM1D data(1);
  ReadPower (Pin, data, FloatM1D(1, SimData));
  
  // copy temporary data to return variable
  if(Data.GetUnits() != UTL_VOID) data.SetUnits(Data.GetUnits());
  Data = data[0];
  
}

//---------- M1D version
void UTL_RF::ReadPower (const PinML& Pins, FloatM1D& Data, const FloatM1D& SimData)
{
  // profiler
  IDRIVER_TRACE();
  UTL_RF_SETUP::RFSetupContext rfc; // Estabish RF context for this stack context.

  // if valid pins
  if (RFSetupManager->SelectPin (Pins, RF_SETUP_MEASURE, true))
  {
    // resize data if needed
    if (Data.GetSize() == 0)
      Data.Resize(Pins.GetNumPins());

    // reads back the power level in dBm
    RFPropertyManager->ReadProperty(UTL_RF_PR_MEASURE_READ, Pins, Data, SimData);
  }
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::ReadEnvelopePower() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------- M version
void UTL_RF::ReadEnvelopePower (const PinM& Pin, FloatM& Data, const FloatM& SimData)
{
  // read into temporary array
  FloatM1D data(1);
  ReadEnvelopePower (Pin, data, FloatM1D(1, SimData));
  
  // copy temporary data to return variable
  if(Data.GetUnits() != UTL_VOID) data.SetUnits(Data.GetUnits());
  Data = data[0];
  
}

//---------- M1D version
void UTL_RF::ReadEnvelopePower (const PinML& Pins, FloatM1D& Data, const FloatM1D& SimData)
{
  // profiler
  IDRIVER_TRACE();
  UTL_RF_SETUP::RFSetupContext rfc; // Estabish RF context for this stack context.

  // if valid pins
  if (RFSetupManager->SelectPin (Pins, RF_SETUP_MEASURE, true))
  {
    // resize data if needed
    if (Data.GetSize() == 0)
      Data.Resize(Pins.GetNumPins());

    // reads back the envelope power in dBm
    RFPropertyManager->ReadProperty(UTL_RF_PR_ENVELOPE_POWER_READ, Pins, Data, SimData);
  }
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::SetMeasureUser() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------- M version with filter type/frequency and diplexer frequency
void UTL_RF::SetMeasureUser (const PinML& Pins, const RFMeasureModeS& Mode, const FloatM& Level, const FloatM& Frequency, const FloatM& LOOffset, const RFFilterTypeS& FilterType, 
                             const FloatM& FilterFrequency, const FloatM& DiplexerFrequency, const RFPerformanceS& Performance, const RFSyncModeS& SyncMode, const UnsignedM& Harmonic)
{
  int pins = Pins.GetNumPins();
  SetMeasureUser (Pins, Mode, FloatM1D(pins, Level), FloatM1D(pins, Frequency), FloatM1D(pins, LOOffset), FilterType, FloatM1D(pins, FilterFrequency), FloatM1D(pins, DiplexerFrequency), Performance, 
									SyncMode, Harmonic);
}

//---------- M1D version with filter type/frequency and diplexer frequency
void UTL_RF::SetMeasureUser (const PinML& Pins, const RFMeasureModeS& Mode, const FloatM1D& Level, const FloatM1D& Frequency, const FloatM1D& LOOffset, const RFFilterTypeS& FilterType, 
                             const FloatM1D& FilterFrequency, const FloatM1D& DiplexerFrequency, const RFPerformanceS& Performance, const RFSyncModeS& SyncMode, const UnsignedM& Harmonic)
{
	// profiler
	IDRIVER_TRACE();
    UTL_RF_SETUP::RFSetupContext rfc; // Estabish RF context for this stack context.

	// if valid pins
	if (RFSetupManager->SelectPin (Pins, RF_SETUP_MEASURE, true))
	{
		// for gdt
		MeasureUserUsed	= true;
		OccupiedBwUsed	= false;

		// save measure type
		RFMeasureType = RF_MEASURE_TYPE_SCALAR;

		// write to property
		int pins = Pins.GetNumPins();
		RFPropertyManager->WriteProperty (UTL_RF_PR_USER_MEASURE_SETUP, Pins, UTL_RF_USER_MEASURE_STRUCT (UTL_RF_USER_MEASURE_SETUP_TASK, Mode, Level, Frequency, FloatM1D(pins, Harmonic), LOOffset,
																																																			FilterType, FilterFrequency, DiplexerFrequency, UTL_VOID, Performance, SyncMode, RF_IF_PATH_AUTO,
																																																			UTL_VOID, true));
	}
}


//---------- M version with occupied bandwidth
void UTL_RF::SetMeasureUser (const PinML& Pins, const RFMeasureModeS& Mode, const FloatM& Level, const FloatM& Frequency, const FloatM& LOOffset, const FloatM& OccupiedBandwidth, 
														 const RFPerformanceS& Performance, const RFSyncModeS& SyncMode, const UnsignedM& Harmonic)
{
  int pins = Pins.GetNumPins();
  SetMeasureUser (Pins, Mode, FloatM1D(pins, Level), FloatM1D(pins, Frequency), FloatM1D(pins, LOOffset), FloatM1D(pins, OccupiedBandwidth), Performance, SyncMode, Harmonic);
}

//---------- M1D version with occupied bandwidth and performance
void UTL_RF::SetMeasureUser (const PinML& Pins, const RFMeasureModeS& Mode, const FloatM1D& Level, const FloatM1D& Frequency, const FloatM1D& LOOffset, const FloatM1D& OccupiedBandwidth, 
														 const RFPerformanceS& Performance, const RFSyncModeS& SyncMode, const UnsignedM& Harmonic)
{
	// profiler
	IDRIVER_TRACE();
    UTL_RF_SETUP::RFSetupContext rfc; // Estabish RF context for this stack context.

	// if valid pins
	if (RFSetupManager->SelectPin (Pins, RF_SETUP_MEASURE, true))
	{
		// for gdt
		MeasureUserUsed	= true;
		OccupiedBwUsed	= true;

		// save measure type
		RFMeasureType = RF_MEASURE_TYPE_SCALAR;

		// write to property
		int pins = Pins.GetNumPins();
		RFPropertyManager->WriteProperty (UTL_RF_PR_USER_MEASURE_SETUP, Pins, UTL_RF_USER_MEASURE_STRUCT (UTL_RF_USER_MEASURE_SETUP_TASK, Mode, Level, Frequency, FloatM1D(pins, Harmonic), LOOffset,
																																																			UTL_VOID, UTL_VOID, UTL_VOID, OccupiedBandwidth, Performance, SyncMode, RF_IF_PATH_AUTO,
																																																			UTL_VOID, true));
	}
}





//---------- Nighthawk DSA values can be passed in directly
//---------- M version with filter type/frequency and diplexer frequency
void UTL_RF::SetMeasureUser (const PinML& Pins, const RFMeasureModeS& Mode, const FloatM& Frequency, const FloatM& LOOffset, const RFFilterTypeS& FilterType, 
                             const FloatM& FilterFrequency, const RFPathS& Path, const FloatM& RXDSA, const FloatM& IFDSA, const FloatM& DiplexerFrequency, 
                             const RFSyncModeS& SyncMode )
{
  int pins = Pins.GetNumPins();
  SetMeasureUser (Pins, Mode, FloatM1D(pins, Frequency), FloatM1D(pins, LOOffset), FilterType, FloatM1D(pins, FilterFrequency), Path, FloatM1D(pins, RXDSA), FloatM1D(pins, IFDSA), 
                  FloatM1D(pins, DiplexerFrequency), SyncMode);
}

//---------- M1D version with filter type/frequency and diplexer frequency
void UTL_RF::SetMeasureUser (const PinML& Pins, const RFMeasureModeS& Mode, const FloatM1D& Frequency, const FloatM1D& LOOffset, const RFFilterTypeS& FilterType, 
                             const FloatM1D& FilterFrequency, const RFPathS& Path, const FloatM1D& RXDSA, const FloatM1D& IFDSA, const FloatM1D& DiplexerFrequency, const RFSyncModeS& SyncMode)
{
  // profiler
  IDRIVER_TRACE();
  UTL_RF_SETUP::RFSetupContext rfc; // Estabish RF context for this stack context.

  MeasureUserUsed	= true;
  OccupiedBwUsed	= false;
  int pins = Pins.GetNumPins();

  // if valid pins
  if (RFSetupManager->SelectPin (Pins, RF_SETUP_MEASURE, true))
  {
    // save measure type
    RFMeasureType = RF_MEASURE_TYPE_SCALAR;

    // write to property
    RFPropertyManager->WriteProperty (UTL_RF_PR_USER_MEASURE_SETUP, Pins, UTL_RF_USER_MEASURE_STRUCT (UTL_RF_MEASURE_DSA_TASK, Mode, Frequency, UnsignedM1D(pins, 1), LOOffset, FilterType, FilterFrequency, 
																																																			DiplexerFrequency, UTL_VOID, SyncMode, RF_IF_PATH_AUTO, UTL_VOID, true, Path, RXDSA, IFDSA));
  }
}

//---------- M version with occupied bandwidth
void UTL_RF::SetMeasureUser (const PinML& Pins, const RFMeasureModeS& Mode, const FloatM& Frequency, const FloatM& LOOffset, const FloatM& OccupiedBandwidth, 
														 const RFPathS& Path, const FloatM& RXDSA, const FloatM& IFDSA, const RFSyncModeS& SyncMode)
{
  int pins = Pins.GetNumPins();
  SetMeasureUser (Pins, Mode, FloatM1D(pins, Frequency), FloatM1D(pins, LOOffset), FloatM1D(pins, OccupiedBandwidth), Path, FloatM1D(pins, RXDSA), FloatM1D(pins, IFDSA), SyncMode);
}

//---------- M1D version with occupied bandwidth and performance
void UTL_RF::SetMeasureUser (const PinML& Pins, const RFMeasureModeS& Mode, const FloatM1D& Frequency, const FloatM1D& LOOffset, const FloatM1D& OccupiedBandwidth, 
														 const RFPathS& Path, const FloatM1D& RXDSA, const FloatM1D& IFDSA, const RFSyncModeS& SyncMode )
{
  MeasureUserUsed	= true;
  OccupiedBwUsed	= true;
  int pins = Pins.GetNumPins();

  // profiler
  IDRIVER_TRACE();
  UTL_RF_SETUP::RFSetupContext rfc; // Estabish RF context for this stack context.

  // if valid pins
  if (RFSetupManager->SelectPin (Pins, RF_SETUP_MEASURE, true))
  {
    // save measure type
    RFMeasureType = RF_MEASURE_TYPE_SCALAR;

    // write to property
    RFPropertyManager->WriteProperty (UTL_RF_PR_USER_MEASURE_SETUP, Pins, UTL_RF_USER_MEASURE_STRUCT (UTL_RF_MEASURE_DSA_TASK, Mode, Frequency, UnsignedM1D(pins, 1), LOOffset, UTL_VOID, UTL_VOID, 
														UTL_VOID, OccupiedBandwidth, SyncMode, RF_IF_PATH_AUTO, UTL_VOID, true, Path, RXDSA, IFDSA));
  }
}




//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::GetMeasureLOOffset() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------- M version
FloatM UTL_RF::GetMeasureLOOffset (const PinM& Pin)
{
  return GetMeasureLOOffset ((const PinML&) Pin)[0];
}

//---------- ML version
FloatM1D UTL_RF::GetMeasureLOOffset (const PinML& Pins)
{
  return RFGet<FloatM1D>(Pins, UTL_RF_PR_LO_OFFSET);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::GetMeasureFilterType() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------- M version
RFFilterTypeM UTL_RF::GetMeasureFilterType (const PinM& Pin)
{
  return GetMeasureFilterType ((const PinML&) Pin)[0];
}

//---------- ML version
RFFilterTypeM1D UTL_RF::GetMeasureFilterType (const PinML& Pins)
{
  return RFGet<RFFilterTypeM1D>(Pins, UTL_RF_PR_FILTER_TYPE);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::GetMeasureFilterFrequency() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------- M version
FloatM UTL_RF::GetMeasureFilterFrequency (const PinM& Pin)
{
  return GetMeasureFilterFrequency ((const PinML&) Pin)[0];
}

//---------- ML version
FloatM1D UTL_RF::GetMeasureFilterFrequency (const PinML& Pins)
{
  return RFGet<FloatM1D>(Pins, UTL_RF_PR_FILTER_FREQUENCY);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::GetMeasureDiplexerFrequency() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------- M version
FloatM UTL_RF::GetMeasureDiplexerFrequency (const PinM& Pin)
{
  return GetMeasureDiplexerFrequency ((const PinML&) Pin)[0];
}

//---------- ML version
FloatM1D UTL_RF::GetMeasureDiplexerFrequency (const PinML& Pins)
{
  return RFGet<FloatM1D>(Pins, UTL_RF_PR_DIPLEXER_FREQUENCY);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::GetMeasureOccupiedBandwidth() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------- M version
FloatM UTL_RF::GetMeasureOccupiedBandwidth (const PinM& Pin)
{
  return GetMeasureOccupiedBandwidth ((const PinML&) Pin)[0];
}

//---------- ML version
FloatM1D UTL_RF::GetMeasureOccupiedBandwidth (const PinML& Pins)
{
  return RFGet<FloatM1D>(Pins, UTL_RF_PR_OCCUPIED_BANDWIDTH);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::SetDigitizer() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------- simplified version
void UTL_RF::SetDigitizer (const PinML& Pins, const FloatS& SampleRate, const UnsignedS& Samples, const UnsignedS& Averages, const RFAverageModeS& AverageMode)
{
	SetDigitizer (Pins, SampleRate, UTL_VOID, Samples, DSP_FILTER_LOW_PASS, 999e6, UTL_VOID, Averages, AverageMode, 1, false, false, false);
}

//---------- version without decimation or down conversion
void UTL_RF::SetDigitizer (const PinML& Pins, const FloatS& SampleRate, const UnsignedS& Samples, const FloatS& FilterFrequency, const RFPrecisionS& Precision, const UnsignedS& Averages, 
                           const RFAverageModeS& AverageMode, const UnsignedS& Loops, const BoolS& LowSampling, const BoolS& SyncDDC, const BoolS& UTPSync)
{
	SetDigitizer (Pins, SampleRate, UTL_VOID, Samples, DSP_FILTER_LOW_PASS, FilterFrequency, Precision, Averages, AverageMode, Loops, LowSampling, SyncDDC, UTPSync);
}

void UTL_RF::SetDigitizer (const PinML& Pins, const FloatS& SampleRate, const UnsignedS& Samples, const DSPFilterTypeS& FilterType, const FloatS& FilterFrequency, const RFPrecisionS& Precision, 
													 const UnsignedS& Averages, const RFAverageModeS& AverageMode, const UnsignedS& Loops, const BoolS& LowSampling, const BoolS& SyncDDC, const BoolS& UTPSync)
{
	SetDigitizer (Pins, SampleRate, UTL_VOID, Samples, FilterType, FilterFrequency, Precision, Averages, AverageMode, Loops, LowSampling, SyncDDC, UTPSync);
}

//---------- version without loops
void UTL_RF::SetDigitizer (const PinML& Pins, const FloatS& ConverterRate, const UnsignedS& DecimationRatio, const UnsignedS& Samples, const FloatS& FilterFrequency, const RFPrecisionS& Precision, 
                           const UnsignedS& Averages, const RFAverageModeS& AverageMode, const UnsignedS& Loops, const BoolS& LowSampling, const BoolS& SyncDDC, const BoolS& UTPSync)
{
	SetDigitizer (Pins, ConverterRate, DecimationRatio, Samples, DSP_FILTER_LOW_PASS, FilterFrequency, Precision, Averages, AverageMode, Loops, LowSampling, SyncDDC, UTPSync);
}

void UTL_RF::SetDigitizer (const PinML& Pins, const FloatS& ConverterRate, const UnsignedS& DecimationRatio, const UnsignedS& Samples, const DSPFilterTypeS& FilterType, const FloatS& FilterFrequency, 
													 const RFPrecisionS& Precision, const UnsignedS& Averages, const RFAverageModeS& AverageMode, const UnsignedS& Loops, const BoolS& LowSampling, const BoolS& SyncDDC, 
													 const BoolS& UTPSync)
{
	SetDigitizer (Pins, ConverterRate, DecimationRatio, Samples, FilterType, FilterFrequency, Precision, Averages, AverageMode, Loops, LowSampling, DSP_SYNC_CHANNEL_ON, SyncDDC, UTPSync);
}

void UTL_RF::SetDigitizer (const PinML& Pins, const FloatS& ConverterRate, const UnsignedS& DecimationRatio, const UnsignedS& Samples, const DSPFilterTypeS& FilterType, const FloatS& FilterFrequency, 
                           const RFPrecisionS& Precision, const UnsignedS& Averages, const RFAverageModeS& AverageMode, const UnsignedS& Loops, const BoolS& LowSampling,
                           const DSPSyncModeS& SyncMode, const BoolS& SyncDDC, const BoolS& UTPSync)
{
  // profiler
  IDRIVER_TRACE();
  UTL_RF_SETUP::RFSetupContext rfc; // Estabish RF context for this stack context.

	// for GDT
  ConverterRateUsed	= DecimationRatio == UTL_VOID ? false : true;
  LowSamplingUsed	= true;

	// setup digittizer
	if (RFSetupManager->SelectPin(Pins, RF_SETUP_MEASURE, true))
      RFPropertyManager->WriteProperty (UTL_RF_PR_DIG_MEASURE_SETUP, Pins, UTL_RF_DIG_MEASURE_STRUCT (UTL_RF_DIG_MEASURE_TASK, Samples, ConverterRate, DecimationRatio, FilterType, FilterFrequency, 
                                                                                                      Averages, AverageMode, Precision, Loops, LowSampling, UTL_VOID, UTL_VOID, UTL_VOID, SyncDDC, 
                                                                                                      UTPSync, false, DSP_CONVERTER_AUTO, SyncMode));
}

//---------- version without averages and average mode
void UTL_RF::SetDigitizer (const PinML& Pins, const FloatS& SampleRate, const UnsignedS& Samples, const FloatS& FilterFrequency, const RFPrecisionS& Precision, const UnsignedS& Averages, 
                           const RFAverageModeS& AverageMode, const UnsignedS& Loops, const FloatM& Carrier, const RFFrequencyTypeS& FrequencyType, const FloatM& Frequency, const BoolS& SyncDDC, 
													 const BoolS& UTPSync)
{
	SetDigitizer (Pins, SampleRate, UTL_VOID, Samples, DSP_FILTER_LOW_PASS, FilterFrequency, Precision, Averages, AverageMode, Loops, Carrier, FrequencyType, Frequency, SyncDDC, UTPSync);
}

void UTL_RF::SetDigitizer (const PinML& Pins, const FloatS& SampleRate, const UnsignedS& Samples, const DSPFilterTypeS& FilterType, const FloatS& FilterFrequency, const RFPrecisionS& Precision, 
													 const UnsignedS& Averages, const RFAverageModeS& AverageMode, const UnsignedS& Loops, const FloatM& Carrier, const RFFrequencyTypeS& FrequencyType, const FloatM& Frequency, 
													 const BoolS& SyncDDC, const BoolS& UTPSync)
{
	SetDigitizer (Pins, SampleRate, UTL_VOID, Samples, FilterType, FilterFrequency, Precision, Averages, AverageMode, Loops, Carrier, FrequencyType, Frequency, DSP_SYNC_CHANNEL_ON, SyncDDC, UTPSync);
}

//---------- full version
void UTL_RF::SetDigitizer (const PinML& Pins, const FloatS& ConverterRate, const UnsignedS& DecimationRatio, const UnsignedS& Samples, const FloatS& FilterFrequency, const RFPrecisionS& Precision, 
                           const UnsignedS& Averages, const RFAverageModeS& AverageMode, const UnsignedS& Loops, const FloatM& Carrier, const RFFrequencyTypeS& FrequencyType, const FloatM& Frequency, 
			   const BoolS& SyncDDC, const BoolS& UTPSync)
{
	SetDigitizer (Pins, ConverterRate, DecimationRatio, Samples, DSP_FILTER_LOW_PASS, FilterFrequency, Precision, Averages, AverageMode, Loops, Carrier, FrequencyType, Frequency, SyncDDC, 
								UTPSync);
}

void UTL_RF::SetDigitizer (const PinML& Pins, const FloatS& ConverterRate, const UnsignedS& DecimationRatio, const UnsignedS& Samples, const DSPFilterTypeS& FilterType, const FloatS& FilterFrequency, 
													 const RFPrecisionS& Precision, const UnsignedS& Averages, const RFAverageModeS& AverageMode, const UnsignedS& Loops, const FloatM& Carrier, 
													 const RFFrequencyTypeS& FrequencyType, const FloatM& Frequency, const BoolS& SyncDDC, const BoolS& UTPSync)
{
	SetDigitizer (Pins, ConverterRate, DecimationRatio, Samples, FilterType, FilterFrequency, Precision, Averages, AverageMode, Loops, Carrier, FrequencyType, Frequency, DSP_SYNC_CHANNEL_ON, SyncDDC, UTPSync);
}

void UTL_RF::SetDigitizer (const PinML& Pins, const FloatS& ConverterRate, const UnsignedS& DecimationRatio, const UnsignedS& Samples, const DSPFilterTypeS& FilterType, const FloatS& FilterFrequency, 
													 const RFPrecisionS& Precision, const UnsignedS& Averages, const RFAverageModeS& AverageMode, const UnsignedS& Loops, const FloatM& Carrier, 
													 const RFFrequencyTypeS& FrequencyType, const FloatM& Frequency, const DSPSyncModeS& SyncMode, const BoolS& SyncDDC, const BoolS& UTPSync)
{
  // profiler
  IDRIVER_TRACE();
  UTL_RF_SETUP::RFSetupContext rfc; // Estabish RF context for this stack context.

	// for GDT
  ConverterRateUsed	= DecimationRatio == UTL_VOID ? false : true;
  LowSamplingUsed	= false;
  FreqTypeUsedLast	= FrequencyType;

  // setup digitizer
  if (RFSetupManager->SelectPin (Pins, RF_SETUP_MEASURE, true))
      RFPropertyManager->WriteProperty (UTL_RF_PR_DIG_MEASURE_SETUP, Pins, UTL_RF_DIG_MEASURE_STRUCT (UTL_RF_DIG_MEASURE_DOWN_CONVERTED_TASK, Samples, ConverterRate, DecimationRatio, FilterType, 
                                                                                                      FilterFrequency, Averages, AverageMode, Precision, Loops, false, Carrier, FrequencyType, 
                                                                                                      Frequency, SyncDDC, UTPSync, false, DSP_CONVERTER_AUTO, SyncMode));
}


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::GetMeasureSampleRate() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------- M version
FloatM UTL_RF::GetMeasureSampleRate (const PinM& Pin)
{
  return GetMeasureSampleRate ((const PinML&) Pin)[0];
}

//---------- ML version
FloatM1D UTL_RF::GetMeasureSampleRate (const PinML& Pins)
{
  return RFGet<FloatM1D>(Pins, UTL_RF_PR_SAMPLE_RATE);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::GetMeasureSamples() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------- M version
UnsignedM UTL_RF::GetMeasureSamples (const PinM& Pin)
{
  return GetMeasureSamples ((const PinML&) Pin)[0];
}

//---------- ML version
UnsignedM1D UTL_RF::GetMeasureSamples (const PinML& Pins)
{
  return RFGet<UnsignedM1D>(Pins, UTL_RF_PR_SAMPLES);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::GetDigitizerFilterFrequency() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------- M version
FloatM UTL_RF::GetDigitizerFilterFrequency (const PinM& Pin)
{
	return GetDigitizerFilterFrequency((const PinML&) Pin)[0];
}

//---------- ML version
FloatM1D UTL_RF::GetDigitizerFilterFrequency (const PinML& Pins)
{
	return RFGetDIG<FloatM1D>(Pins, UTL_DSP_PR_FILTER_FREQUENCY);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::GetDigitizerPrecision() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------- M version
RFPrecisionM UTL_RF::GetDigitizerPrecision (const PinM& Pin)
{
  return GetDigitizerPrecision ((const PinML&) Pin)[0];
}

//---------- ML version
RFPrecisionM1D UTL_RF::GetDigitizerPrecision (const PinML& Pins)
{
  return RFGet<RFPrecisionM1D>(Pins, UTL_RF_PR_PRECISION);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::GetDigitizerCarrier() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------- M version
FloatM UTL_RF::GetDigitizerCarrier (const PinM& Pin)
{
  return GetDigitizerCarrier ((const PinML&) Pin)[0];
}

//---------- ML version
FloatM1D UTL_RF::GetDigitizerCarrier (const PinML& Pins)
{
  return RFGet<FloatM1D>(Pins, UTL_RF_PR_CARRIER);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::GetDigitizerLOFrequency() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------- M version
FloatM UTL_RF::GetDigitizerLOFrequency (const PinM& Pin)
{
  return GetDigitizerLOFrequency ((const PinML&) Pin)[0];
}

//---------- ML version
FloatM1D UTL_RF::GetDigitizerLOFrequency (const PinML& Pins)
{
  return RFGet<FloatM1D>(Pins, UTL_RF_PR_DIG_LO_FREQUENCY);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::GetDigitizerIFFrequency() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------- M version
FloatM UTL_RF::GetDigitizerIFFrequency (const PinM& Pin)
{
  return GetDigitizerIFFrequency ((const PinML&) Pin)[0];
}

//---------- ML version
FloatM1D UTL_RF::GetDigitizerIFFrequency (const PinML& Pins)
{
  return RFGet<FloatM1D>(Pins, UTL_RF_PR_DIG_IF_FREQUENCY);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::GetDigitizerConverterRate() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------- M version
FloatM UTL_RF::GetDigitizerConverterRate (const PinM& Pin)
{
	return GetDigitizerConverterRate ((const PinML&) Pin)[0];
}

//---------- ML version
FloatM1D UTL_RF::GetDigitizerConverterRate (const PinML& Pins)
{
	return RFGetDIG<FloatM1D>(Pins, UTL_DSP_PR_CONVERTER_RATE);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::GetDigitizerDecimationRatio() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------- M version
UnsignedM UTL_RF::GetDigitizerDecimationRatio (const PinM& Pin)
{
	return GetDigitizerDecimationRatio((const PinML&)Pin)[0];
}

//---------- ML version
UnsignedM1D UTL_RF::GetDigitizerDecimationRatio (const PinML& Pins)
{
	return RFGetDIG<UnsignedM1D>(Pins, UTL_DSP_PR_DECIMATION_RATIO);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::GetDigitizerLoops() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------- M version
UnsignedM UTL_RF::GetDigitizerLoops (const PinM& Pin)
{
  return GetDigitizerLoops ((const PinML&) Pin)[0];
}

//---------- ML version
UnsignedM1D UTL_RF::GetDigitizerLoops (const PinML& Pins)
{
  return RFGet<UnsignedM1D>(Pins, UTL_RF_PR_LOOPS);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::ReadPowerUser() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------- M/S version without frequency bands
void UTL_RF::ReadPowerUser (const PinM& Pin, const FloatS& Frequency, FloatM& Data, const FloatM& SimData)
{
  // read into temporary array
  FloatM2D data(1, 1);
  ReadPowerUser ((const PinML&)Pin, FloatS1D(1, Frequency), UTL_VOID, data, FloatM2D(1, 1, SimData));

  // copy temporary data to return variable
  if(Data.GetUnits() != UTL_VOID) data.SetUnits(Data.GetUnits());
  Data = data[0][0];
}

//---------- M1D/S version without frequency bands
void UTL_RF::ReadPowerUser (const PinML& Pins, const FloatS& Frequency, FloatM1D& Data, const FloatM1D& SimData)
{
  // read into temporary array
  int pins = Pins.GetNumPins();
  FloatM2D data(Pins.GetNumPins(), 1);
  ReadPowerUser (Pins, FloatS1D(1, Frequency), UTL_VOID, data, SimData);

  // copy temporary data to return variable
  if(Data.GetUnits() != UTL_VOID) data.SetUnits(Data.GetUnits());
  if (Data.GetSize() == 0)
    Data.Resize(pins, data.GetSize());
  for (int i = 0 ; i < pins ; i++)
    Data.SetValue(i, data[i][0]);
}

//---------- M1D/S1D version without frequency bands
void UTL_RF::ReadPowerUser (const PinM& Pin, const FloatS1D& Frequencies, FloatM1D& Data, const FloatM1D& SimData)
{
  // read into temporary array
  FloatM2D data(1, Frequencies.GetSize());
  ReadPowerUser ((const PinML&)Pin, Frequencies, UTL_VOID, data, SimData);

  // copy temporary data to return variable
  if(Data.GetUnits() != UTL_VOID) data.SetUnits(Data.GetUnits());
  Data = data[0];
}

//---------- M2D/S1D version without frequency bands
void UTL_RF::ReadPowerUser (const PinML& Pins, const FloatS1D& Frequencies, FloatM2D& Data, const FloatM2D& SimData)
{
  ReadPowerUser (Pins, Frequencies, UTL_VOID, Data, SimData);
}

//---------- M/S version
void UTL_RF::ReadPowerUser (const PinM& Pin, const FloatS& Frequency, const FloatS& Bandwidth, FloatM& Data, const FloatM& SimData)
{
  // read into temporary array
  FloatM2D data(1, 1);
  ReadPowerUser ((const PinML&)Pin, FloatS1D(1, Frequency), FloatS1D(1, Bandwidth), data, FloatM2D(1, 1, SimData));

  // copy temporary data to return variable
  if(Data.GetUnits() != UTL_VOID) data.SetUnits(Data.GetUnits());
  Data = data[0][0];
}

//---------- M1D/S version
void UTL_RF::ReadPowerUser (const PinML& Pins, const FloatS& Frequency, const FloatS& Bandwidth, FloatM1D& Data, const FloatM1D& SimData)
{
  // read into temporary array
  int pins = Pins.GetNumPins();
  FloatM2D data(Pins.GetNumPins(), 1);
  ReadPowerUser (Pins, FloatS1D(1, Frequency), FloatS1D(1, Bandwidth), data, SimData);

  // copy temporary data to return variable
  if(Data.GetUnits() != UTL_VOID) data.SetUnits(Data.GetUnits());
	if (Data.GetSize() == 0)
		Data.Resize(pins, data.GetSize());
  for (int i = 0 ; i < pins ; i++)
    Data.SetValue(i, data[i][0]);
}

//---------- M1D/S1D version
void UTL_RF::ReadPowerUser (const PinM& Pin, const FloatS1D& Frequencies, const FloatS1D& Bandwidths, FloatM1D& Data, const FloatM1D& SimData)
{
  // read into temporary array
  FloatM2D data(1, Frequencies.GetSize());
  ReadPowerUser ((const PinML&)Pin, Frequencies, Bandwidths, data, SimData);

  // copy temporary data to return variable
  if(Data.GetUnits() != UTL_VOID) data.SetUnits(Data.GetUnits());
  Data = data[0];
}

//---------- M2D/S1D version
void UTL_RF::ReadPowerUser (const PinML& Pins, const FloatS1D& Frequencies, const FloatS1D& Bandwidths, FloatM2D& Data, const FloatM2D& SimData)
{
  // profiler
  IDRIVER_TRACE();
  UTL_RF_SETUP::RFSetupContext rfc; // Estabish RF context for this stack context.

  // if valid pins
  if (RFSetupManager->SelectPin (Pins, RF_SETUP_MEASURE, true))
  {
    // sends frequencies and bands
    RFPropertyManager->WriteProperty(UTL_RF_PR_USER_MEASURE_READ_DATA, Pins, UTL_RF_USER_MEASURE_READ_STRUCT(UTL_RF_USER_MEASURE_READ_TASK, Frequencies, Bandwidths));

    // resize return variable if needed
    if (Data.GetSize() == 0)
      Data.Resize(Pins.GetNumPins(), Frequencies.GetSize());

    // reads back power
    RFPropertyManager->ReadProperty(UTL_RF_PR_USER_MEASURE_READ, Pins, Data, SimData);
  }
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::SetMeasureNoiseYFactor() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------- M version without source frequency and DUT gain
void UTL_RF::SetMeasureNoiseYFactor (const PinML& Pins, const FloatM& Frequency, const PinML& SrcPins, const UnsignedS& Averages)
{
  SetMeasureNoiseYFactor (Pins, FloatM1D(Pins.GetNumPins(), Frequency), FloatM1D(Pins.GetNumPins(), Frequency), SrcPins, UTL_VOID, Averages);
}

//---------- M1D version without source frequency and DUT gain
void UTL_RF::SetMeasureNoiseYFactor (const PinML& Pins, const FloatM1D& Frequency, const PinML& SrcPins, const UnsignedS& Averages)
{
  SetMeasureNoiseYFactor (Pins, Frequency, Frequency, SrcPins, UTL_VOID, Averages);
}

//---------- M version without DUT gain
void UTL_RF::SetMeasureNoiseYFactor (const PinML& Pins, const FloatM& Frequency, const FloatM& SrcFrequency, const PinML& SrcPins, const UnsignedS& Averages)
{
  int pins = Pins.GetNumPins();
  SetMeasureNoiseYFactor (Pins, FloatM1D(pins, Frequency), FloatM1D(pins, SrcFrequency), SrcPins, UTL_VOID, Averages);
}

//---------- M1D version without DUT gain
void UTL_RF::SetMeasureNoiseYFactor (const PinML& Pins, const FloatM1D& Frequency, const FloatM1D& SrcFrequency, const PinML& SrcPins, const UnsignedS& Averages)
{
  SetMeasureNoiseYFactor (Pins, Frequency, SrcFrequency, SrcPins, UTL_VOID, Averages);
}

//---------- M version without source frequency
void UTL_RF::SetMeasureNoiseYFactor (const PinML& Pins, const FloatM& Frequency, const PinML& SrcPins, const FloatM& DUTGain, const UnsignedS& Averages)
{
  int pins = Pins.GetNumPins();
  SetMeasureNoiseYFactor (Pins, FloatM1D(pins, Frequency), FloatM1D(pins, Frequency), SrcPins, FloatM1D(pins, DUTGain), Averages);
}

//---------- M1D version without source frequency
void UTL_RF::SetMeasureNoiseYFactor (const PinML& Pins, const FloatM1D& Frequency, const PinML& SrcPins, const FloatM1D& DUTGain, const UnsignedS& Averages)
{
  SetMeasureNoiseYFactor (Pins, Frequency, Frequency, SrcPins, DUTGain, Averages);
}

//---------- M version
void UTL_RF::SetMeasureNoiseYFactor (const PinML& Pins, const FloatM& Frequency, const FloatM& SrcFrequency, const PinML& SrcPins, const FloatM& DUTGain, const UnsignedS& Averages)
{
  int pins = Pins.GetNumPins();
  SetMeasureNoiseYFactor (Pins, FloatM1D(pins, Frequency), FloatM1D(pins, SrcFrequency), SrcPins, FloatM1D(pins, DUTGain), Averages);
}

//---------- M1D version
void UTL_RF::SetMeasureNoiseYFactor (const PinML& Pins, const FloatM1D& Frequency, const FloatM1D& SrcFrequency, const PinML& SrcPins, const FloatM1D& DUTGain, const UnsignedS& Averages)
{
  // profiler
  IDRIVER_TRACE();
  UTL_RF_SETUP::RFSetupContext rfc; // Estabish RF context for this stack context.

  // if valid pins
  if (RFSetupManager->SelectPin (Pins, RF_SETUP_MEASURE, true))
  {
    // save measure type
    RFMeasureType = RF_MEASURE_TYPE_NOISE;

    // setup noise measure
    RFPropertyManager->WriteProperty (UTL_RF_PR_NOISE_MEASURE_SETUP, Pins, UTL_RF_NOISE_MEASURE_STRUCT (UTL_RF_NOISE_YFACTOR_MEASURE_SETUP_TASK, Frequency, SrcFrequency, SrcPins, DUTGain, Averages));
  }
}




//---------- M version without source frequency and DUT gain and LO mode
void UTL_RF::SetMeasureNoiseYFactor (const PinML& Pins, const FloatM& Frequency, const PinML& SrcPins, const UnsignedS& Averages, const RFLOModeS& LOMode)
{
  SetMeasureNoiseYFactor (Pins, FloatM1D(Pins.GetNumPins(), Frequency), FloatM1D(Pins.GetNumPins(), Frequency), SrcPins, UTL_VOID, Averages, LOMode);
}

//---------- M1D version without source frequency and DUT gain
void UTL_RF::SetMeasureNoiseYFactor (const PinML& Pins, const FloatM1D& Frequency, const PinML& SrcPins, const UnsignedS& Averages, const RFLOModeS& LOMode)
{
  SetMeasureNoiseYFactor (Pins, Frequency, Frequency, SrcPins, UTL_VOID, Averages, LOMode);
}

//---------- M version without DUT gain
void UTL_RF::SetMeasureNoiseYFactor (const PinML& Pins, const FloatM& Frequency, const FloatM& SrcFrequency, const PinML& SrcPins, const UnsignedS& Averages, const RFLOModeS& LOMode)
{
  int pins = Pins.GetNumPins();
  SetMeasureNoiseYFactor (Pins, FloatM1D(pins, Frequency), FloatM1D(pins, SrcFrequency), SrcPins, UTL_VOID, Averages, LOMode);
}

//---------- M1D version without DUT gain
void UTL_RF::SetMeasureNoiseYFactor (const PinML& Pins, const FloatM1D& Frequency, const FloatM1D& SrcFrequency, const PinML& SrcPins, const UnsignedS& Averages, const RFLOModeS& LOMode)
{
  SetMeasureNoiseYFactor (Pins, Frequency, SrcFrequency, SrcPins, UTL_VOID, Averages, LOMode);
}

//---------- M version without source frequency
void UTL_RF::SetMeasureNoiseYFactor (const PinML& Pins, const FloatM& Frequency, const PinML& SrcPins, const FloatM& DUTGain, const UnsignedS& Averages, const RFLOModeS& LOMode)
{
  int pins = Pins.GetNumPins();
  SetMeasureNoiseYFactor (Pins, FloatM1D(pins, Frequency), FloatM1D(pins, Frequency), SrcPins, FloatM1D(pins, DUTGain), Averages, LOMode);
}

//---------- M1D version without source frequency
void UTL_RF::SetMeasureNoiseYFactor (const PinML& Pins, const FloatM1D& Frequency, const PinML& SrcPins, const FloatM1D& DUTGain, const UnsignedS& Averages, const RFLOModeS& LOMode)
{
  SetMeasureNoiseYFactor (Pins, Frequency, Frequency, SrcPins, DUTGain, Averages, LOMode);
}

//---------- M version
void UTL_RF::SetMeasureNoiseYFactor (const PinML& Pins, const FloatM& Frequency, const FloatM& SrcFrequency, const PinML& SrcPins, const FloatM& DUTGain, const UnsignedS& Averages, const RFLOModeS& LOMode)
{
  int pins = Pins.GetNumPins();
  SetMeasureNoiseYFactor (Pins, FloatM1D(pins, Frequency), FloatM1D(pins, SrcFrequency), SrcPins, FloatM1D(pins, DUTGain), Averages, LOMode);
}

//---------- M1D version
void UTL_RF::SetMeasureNoiseYFactor (const PinML& Pins, const FloatM1D& Frequency, const FloatM1D& SrcFrequency, const PinML& SrcPins, const FloatM1D& DUTGain, const UnsignedS& Averages, const RFLOModeS& LOMode)
{
  // profiler
  IDRIVER_TRACE();
  UTL_RF_SETUP::RFSetupContext rfc; // Estabish RF context for this stack context.

  // if valid pins
  if (RFSetupManager->SelectPin (Pins, RF_SETUP_MEASURE, true))
  {
    // save measure type
    RFMeasureType = RF_MEASURE_TYPE_NOISE;

    // setup noise measure
    RFPropertyManager->WriteProperty (UTL_RF_PR_NOISE_MEASURE_SETUP, Pins, UTL_RF_NOISE_MEASURE_STRUCT (UTL_RF_NOISE_YFACTOR_MEASURE_SETUP_TASK, Frequency, SrcFrequency, SrcPins, DUTGain, Averages, LOMode));
  }
}

//---------- M version without source frequency and DUT gain, LO mode and Noise Mode
void UTL_RF::SetMeasureNoiseYFactor (const PinML& Pins, const FloatM& Frequency, const PinML& SrcPins, const UnsignedS& Averages, const RFLOModeS& LOMode, const RFNOISEModeS& NoiseMode)
{
  SetMeasureNoiseYFactor (Pins, FloatM1D(Pins.GetNumPins(), Frequency), FloatM1D(Pins.GetNumPins(), Frequency), SrcPins, UTL_VOID, Averages, LOMode, NoiseMode);
}

//---------- M1D version without source frequency and DUT gain
void UTL_RF::SetMeasureNoiseYFactor (const PinML& Pins, const FloatM1D& Frequency, const PinML& SrcPins, const UnsignedS& Averages, const RFLOModeS& LOMode, const RFNOISEModeS& NoiseMode)
{
  SetMeasureNoiseYFactor (Pins, Frequency, Frequency, SrcPins, UTL_VOID, Averages, LOMode, NoiseMode);
}

//---------- M version without DUT gain
void UTL_RF::SetMeasureNoiseYFactor (const PinML& Pins, const FloatM& Frequency, const FloatM& SrcFrequency, const PinML& SrcPins, const UnsignedS& Averages, const RFLOModeS& LOMode, const RFNOISEModeS& NoiseMode)
{
  int pins = Pins.GetNumPins();
  SetMeasureNoiseYFactor (Pins, FloatM1D(pins, Frequency), FloatM1D(pins, SrcFrequency), SrcPins, UTL_VOID, Averages, LOMode, NoiseMode);
}

//---------- M1D version without DUT gain
void UTL_RF::SetMeasureNoiseYFactor (const PinML& Pins, const FloatM1D& Frequency, const FloatM1D& SrcFrequency, const PinML& SrcPins, const UnsignedS& Averages, const RFLOModeS& LOMode, const RFNOISEModeS& NoiseMode)
{
  SetMeasureNoiseYFactor (Pins, Frequency, SrcFrequency, SrcPins, UTL_VOID, Averages, LOMode, NoiseMode);
}

//---------- M version without source frequency
void UTL_RF::SetMeasureNoiseYFactor (const PinML& Pins, const FloatM& Frequency, const PinML& SrcPins, const FloatM& DUTGain, const UnsignedS& Averages, const RFLOModeS& LOMode, const RFNOISEModeS& NoiseMode)
{
  int pins = Pins.GetNumPins();
  SetMeasureNoiseYFactor (Pins, FloatM1D(pins, Frequency), FloatM1D(pins, Frequency), SrcPins, FloatM1D(pins, DUTGain), Averages, LOMode, NoiseMode);
}

//---------- M1D version without source frequency
void UTL_RF::SetMeasureNoiseYFactor (const PinML& Pins, const FloatM1D& Frequency, const PinML& SrcPins, const FloatM1D& DUTGain, const UnsignedS& Averages, const RFLOModeS& LOMode, const RFNOISEModeS& NoiseMode)
{
  SetMeasureNoiseYFactor (Pins, Frequency, Frequency, SrcPins, DUTGain, Averages, LOMode, NoiseMode);
}

//---------- M version
void UTL_RF::SetMeasureNoiseYFactor (const PinML& Pins, const FloatM& Frequency, const FloatM& SrcFrequency, const PinML& SrcPins, const FloatM& DUTGain, const UnsignedS& Averages, const RFLOModeS& LOMode, const RFNOISEModeS& NoiseMode)
{
  int pins = Pins.GetNumPins();
  SetMeasureNoiseYFactor (Pins, FloatM1D(pins, Frequency), FloatM1D(pins, SrcFrequency), SrcPins, FloatM1D(pins, DUTGain), Averages, LOMode, NoiseMode);
}

//---------- M1D version
void UTL_RF::SetMeasureNoiseYFactor (const PinML& Pins, const FloatM1D& Frequency, const FloatM1D& SrcFrequency, const PinML& SrcPins, const FloatM1D& DUTGain, const UnsignedS& Averages, const RFLOModeS& LOMode, const RFNOISEModeS& NoiseMode)
{
  // profiler
  IDRIVER_TRACE();
  UTL_RF_SETUP::RFSetupContext rfc; // Estabish RF context for this stack context.

  // if valid pins
  if (RFSetupManager->SelectPin (Pins, RF_SETUP_MEASURE, true))
  {
    // save measure type
    RFMeasureType = RF_MEASURE_TYPE_NOISE;

    // setup noise measure
    RFPropertyManager->WriteProperty (UTL_RF_PR_NOISE_MEASURE_SETUP, Pins, UTL_RF_NOISE_MEASURE_STRUCT (UTL_RF_NOISE_YFACTOR_MEASURE_SETUP_TASK, Frequency, SrcFrequency, SrcPins, DUTGain, Averages, LOMode, NoiseMode));
  }
}




//---------- M version without source frequency
void UTL_RF::SetMeasureNoiseYFactor (const PinML& Pins, const FloatM& Frequency, const PinML& SrcPins, const FloatM& DUTGain, const FloatM1D& DUTSparameters, const UnsignedS& Averages)
{
  int pins = Pins.GetNumPins();
  FloatM2D spar(pins, 8);
  spar = DUTSparameters;
  SetMeasureNoiseYFactor (Pins, FloatM1D(pins, Frequency), FloatM1D(pins, Frequency), SrcPins, FloatM1D(pins, DUTGain), spar, Averages);
}

//---------- M1D version without source frequency
void UTL_RF::SetMeasureNoiseYFactor (const PinML& Pins, const FloatM1D& Frequency, const PinML& SrcPins, const FloatM1D& DUTGain, const FloatM2D& DUTSparameters, const UnsignedS& Averages)
{
  SetMeasureNoiseYFactor (Pins, Frequency, Frequency, SrcPins, DUTGain, DUTSparameters, Averages);
}

//---------- M version
void UTL_RF::SetMeasureNoiseYFactor (const PinML& Pins, const FloatM& Frequency, const FloatM& SrcFrequency, const PinML& SrcPins, const FloatM& DUTGain, const FloatM1D& DUTSparameters, const UnsignedS& Averages)
{
  int pins = Pins.GetNumPins();
  FloatM2D spar(pins, 8);
  spar = DUTSparameters;
  SetMeasureNoiseYFactor (Pins, FloatM1D(pins, Frequency), FloatM1D(pins, SrcFrequency), SrcPins, FloatM1D(pins, DUTGain), spar, Averages);
}

//---------- M1D version
void UTL_RF::SetMeasureNoiseYFactor (const PinML& Pins, const FloatM1D& Frequency, const FloatM1D& SrcFrequency, const PinML& SrcPins, const FloatM1D& DUTGain, const FloatM2D& DUTSparameters, const UnsignedS& Averages)
{
  // profiler
  IDRIVER_TRACE();
  UTL_RF_SETUP::RFSetupContext rfc; // Estabish RF context for this stack context.

  // if valid pins
  if (RFSetupManager->SelectPin (Pins, RF_SETUP_MEASURE, true))
  {
    // save measure type
    RFMeasureType = RF_MEASURE_TYPE_NOISE;

    // setup noise measure
    RFPropertyManager->WriteProperty (UTL_RF_PR_NOISE_MEASURE_SETUP, Pins, UTL_RF_NOISE_MEASURE_STRUCT (UTL_RF_NOISE_YFACTOR_MEASURE_SETUP_TASK, Frequency, SrcFrequency, SrcPins, DUTGain, DUTSparameters, Averages));
  }
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::GetMeasureNoiseSourceFrequency() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------- M version
FloatM UTL_RF::GetMeasureNoiseSourceFrequency (const PinM& Pin)
{
  return GetMeasureNoiseSourceFrequency ((const PinML&) Pin)[0];
}

//---------- ML version
FloatM1D UTL_RF::GetMeasureNoiseSourceFrequency (const PinML& Pins)
{
  return RFGet<FloatM1D>(Pins, UTL_RF_PR_NOISE_SOURCE_FREQUENCY);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::GetMeasureNoiseDUTGain() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------- M version
FloatM UTL_RF::GetMeasureNoiseDUTGain (const PinM& Pin)
{
  return GetMeasureNoiseDUTGain ((const PinML&) Pin)[0];
}

//---------- ML version
FloatM1D UTL_RF::GetMeasureNoiseDUTGain (const PinML& Pins)
{
  return RFGet<FloatM1D>(Pins, UTL_RF_PR_DUT_GAIN);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::SetMeasureNoiseTermination() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------- M version
void UTL_RF::SetMeasureNoiseTermination (const PinML& Pins, const FloatM& Frequency, const PinML& SrcPins, const FloatM& DUTGain, const UnsignedS& Averages)
{
  int pins = Pins.GetNumPins();
  SetMeasureNoiseTermination (Pins, FloatM1D(pins, Frequency), SrcPins, FloatM1D(pins, DUTGain), Averages);
}

//---------- M version
void UTL_RF::SetMeasureNoiseTermination (const PinML& Pins, const FloatM1D& Frequency, const PinML& SrcPins, const FloatM1D& DUTGain, const UnsignedS& Averages)
{
  // profiler
  IDRIVER_TRACE();
  UTL_RF_SETUP::RFSetupContext rfc; // Estabish RF context for this stack context.

  // if valid pins
  if (RFSetupManager->SelectPin (Pins, RF_SETUP_MEASURE, true))
  {
    // save measure type
    RFMeasureType = RF_MEASURE_TYPE_NOISE;

    // setup noise measure
    RFPropertyManager->WriteProperty (UTL_RF_PR_NOISE_MEASURE_SETUP, Pins, UTL_RF_NOISE_MEASURE_STRUCT (UTL_RF_NOISE_TERMINATION_MEASURE_SETUP_TASK, Frequency, Frequency, SrcPins, DUTGain, Averages));
  }
}

//---------- M version
void UTL_RF::SetMeasureNoiseTermination (const PinML& Pins, const FloatM& Frequency, const PinML& SrcPins, const FloatM& DUTGain, const UnsignedS& Averages, const RFLOModeS& LOMode)
{
  int pins = Pins.GetNumPins();
  SetMeasureNoiseTermination (Pins, FloatM1D(pins, Frequency), SrcPins, FloatM1D(pins, DUTGain), Averages, LOMode);
}

void UTL_RF::SetMeasureNoiseTermination (const PinML& Pins, const FloatM1D& Frequency, const PinML& SrcPins, const FloatM1D& DUTGain, const UnsignedS& Averages, const RFLOModeS& LOMode)
{
  // profiler
  IDRIVER_TRACE();
  UTL_RF_SETUP::RFSetupContext rfc; // Estabish RF context for this stack context.

  // if valid pins
  if (RFSetupManager->SelectPin (Pins, RF_SETUP_MEASURE, true))
  {
    // save measure type
    RFMeasureType = RF_MEASURE_TYPE_NOISE;

    // setup noise measure
    RFPropertyManager->WriteProperty (UTL_RF_PR_NOISE_MEASURE_SETUP, Pins, UTL_RF_NOISE_MEASURE_STRUCT (UTL_RF_NOISE_TERMINATION_MEASURE_SETUP_TASK, Frequency, Frequency, SrcPins, DUTGain, Averages, LOMode));
  }
}

//---------- M version
void UTL_RF::SetMeasureNoiseTermination (const PinML& Pins, const FloatM& Frequency, const PinML& SrcPins, const FloatM& DUTGain, const UnsignedS& Averages, const RFLOModeS& LOMode, const RFNOISEModeS& NoiseMode)
{
  int pins = Pins.GetNumPins();
  SetMeasureNoiseTermination (Pins, FloatM1D(pins, Frequency), SrcPins, FloatM1D(pins, DUTGain), Averages, LOMode, NoiseMode);
}

void UTL_RF::SetMeasureNoiseTermination (const PinML& Pins, const FloatM1D& Frequency, const PinML& SrcPins, const FloatM1D& DUTGain, const UnsignedS& Averages, const RFLOModeS& LOMode, const RFNOISEModeS& NoiseMode)
{
  // profiler
  IDRIVER_TRACE();
  UTL_RF_SETUP::RFSetupContext rfc; // Estabish RF context for this stack context.

  // if valid pins
  if (RFSetupManager->SelectPin (Pins, RF_SETUP_MEASURE, true))
  {
    // save measure type
    RFMeasureType = RF_MEASURE_TYPE_NOISE;
    // setup noise measure
    RFPropertyManager->WriteProperty (UTL_RF_PR_NOISE_MEASURE_SETUP, Pins, UTL_RF_NOISE_MEASURE_STRUCT (UTL_RF_NOISE_TERMINATION_MEASURE_SETUP_TASK, Frequency, Frequency, SrcPins, DUTGain, Averages, LOMode, NoiseMode));
  }
}


void UTL_RF::SetMeasureNoiseTermination (const PinML& Pins, const FloatM& Frequency, const PinML& SrcPins, const FloatM& DUTGain, const FloatM1D& DUTSparameters,const UnsignedS& Averages)
{
  int pins = Pins.GetNumPins();
  FloatM2D spar(pins, 8);
  spar = DUTSparameters;
  SetMeasureNoiseTermination (Pins, FloatM1D(pins, Frequency), SrcPins, FloatM1D(pins, DUTGain), spar,  Averages);
}

//---------- M version
void UTL_RF::SetMeasureNoiseTermination (const PinML& Pins, const FloatM1D& Frequency, const PinML& SrcPins, const FloatM1D& DUTGain,const FloatM2D& DUTSparameters, const UnsignedS& Averages)
{
  // profiler
  IDRIVER_TRACE();
  UTL_RF_SETUP::RFSetupContext rfc; // Estabish RF context for this stack context.

  // if valid pins
  if (RFSetupManager->SelectPin (Pins, RF_SETUP_MEASURE, true))
  {
    // save measure type
    RFMeasureType = RF_MEASURE_TYPE_NOISE;

    // setup noise measure
    RFPropertyManager->WriteProperty (UTL_RF_PR_NOISE_MEASURE_SETUP, Pins, UTL_RF_NOISE_MEASURE_STRUCT (UTL_RF_NOISE_TERMINATION_MEASURE_SETUP_TASK, Frequency, Frequency, SrcPins, DUTGain, DUTSparameters, Averages));
  }
}


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::ReadNoise() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------- M version
void UTL_RF::ReadNoise (const PinM& Pin, FloatM1D& Data, const FloatM1D& SimData)
{
  // read into temporary array
  FloatM2D data;
  data.Resize(1,Data.GetSize());


  if (using_sim)
  {
     if (SimData.Valid() && (SimData.GetSize() > 0)) {
        ReadNoise (Pin, data, FloatM2D(SimData));
     }
     else
        ReadNoise(Pin, data, UTL_VOID);
  }
  else
  {
     ReadNoise (Pin, data, UTL_VOID);
  }

  // copy temporary data to return variable
  Data = data[0];  
}

//---------- M1D version
void UTL_RF::ReadNoise (const PinML& Pins, FloatM2D& Data, const FloatM2D& SimData)
{
    // profiler
    IDRIVER_TRACE();
    UTL_RF_SETUP::RFSetupContext rfc; // Estabish RF context for this stack context.

    // check measure type 
    if(RFMeasureType != RF_MEASURE_TYPE_NOISE) 
    {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Read API inconsistent with last measure", Pins, NO_SITES, "Last Measure", IntS(RFMeasureType), __FILE__, __LINE__);
	return;
    }

    // if valid pins
    if(RFSetupManager->SelectPin(Pins, RF_SETUP_MEASURE, true))
    {
        if (Data.GetSize(0) == 0)             
            Data.Resize(Pins.GetNumPins(),3);
        else if ((Data.GetSize(0) < 3) || (Data.GetSize(0) == 4)) 
        {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Error detected in ReadNoise() API for input Data size. Valid data size expected: 0, 3 or 5.", Pins, NO_SITES, "Data size", IntS(Data.GetSize(1)), __FILE__, __LINE__);
            return;
        }

      RFPropertyManager->ReadProperty(UTL_RF_PR_NOISE_MEASURE_READ, Pins, Data, SimData); 
    }
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::SetMeasure1PortVector() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------- S version
void UTL_RF::SetMeasure1PortVector (const PinML& Pins, const FloatM& Level, const FloatS& Frequency, const FloatS& ResBand, const UnsignedS& Averages, const UnsignedS& RatioAverages)
{
  SetMeasure1PortVector (Pins, Level, FloatS1D(1, Frequency), ResBand, Averages, RatioAverages);
}

//---------- M1D version
void UTL_RF::SetMeasure1PortVector (const PinML& Pins, const FloatM& Level, const FloatS1D& Frequency, const FloatS& ResBand, const UnsignedS& Averages, const UnsignedS& RatioAverages)
{
  // profiler
  IDRIVER_TRACE();
  UTL_RF_SETUP::RFSetupContext rfc; // Estabish RF context for this stack context.

  // if valid pins
  if (RFSetupManager->SelectPin (Pins, RF_SETUP_MEASURE, true))
  {
    // save measure type
    RFMeasureType = RF_MEASURE_TYPE_VECTOR_1PORT;

    // save # of frequencies (for read)
    RFNumFrequencies = Frequency.GetSize();

    // write to property
    RFPropertyManager->WriteProperty (UTL_RF_PR_VECTOR_1PORT_MEASURE_SETUP, Pins, UTL_RF_VECTOR_MEASURE_STRUCT (UTL_RF_VECTOR_1PORT_MEASURE_SETUP_TASK, UTL_VOID, Level, Frequency, 0.0, ResBand, 
                                      Averages, 0.0, RatioAverages, UTL_VOID, UTL_VOID));
  }
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::GetMeasureSequenceMode() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------- M version
RFSequenceModeM UTL_RF::GetMeasureSequenceMode (const PinM& Pin)
{
  return GetMeasureSequenceMode ((const PinML&) Pin)[0];
}

//---------- ML version
RFSequenceModeM1D UTL_RF::GetMeasureSequenceMode (const PinML& Pins)
{
  return RFGet<RFSequenceModeM1D>(Pins, UTL_RF_PR_SEQUENCE_MODE);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::Read1PortVector() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------- M version without data mode
void UTL_RF::Read1PortVector (const PinM& Pin, const RFVectorResultTypeS& Type, FloatM1D& Data, const FloatM1D& SimData)
{
  // read into temporary array
  FloatM2D data(1, RFVectorResultSize[Type] * RFNumFrequencies);
  Read1PortVector (Pin, Type, RF_DATA_CALIBRATED, data, FloatM2D(SimData));

  // copy temporary data to return variable
  if(Data.GetUnits() != UTL_VOID) data.SetUnits(Data.GetUnits());
  Data = data[0];
}

//---------- M1D version without data mode
void UTL_RF::Read1PortVector (const PinML& Pins, const RFVectorResultTypeS& Type, FloatM2D& Data, const FloatM2D& SimData)
{
  Read1PortVector (Pins, Type, RF_DATA_CALIBRATED, Data, SimData);
}

//---------- M version
void UTL_RF::Read1PortVector (const PinM& Pin, const RFVectorResultTypeS& Type, const RFDataModeS& DataMode, FloatM1D& Data, const FloatM1D& SimData)
{
  // read into temporary array
  FloatM2D data(1, RFVectorResultSize[Type] * RFNumFrequencies);
  Read1PortVector (Pin, Type, DataMode, data, FloatM2D(SimData));

  // copy temporary data to return variable
  if(Data.GetUnits() != UTL_VOID) data.SetUnits(Data.GetUnits());
  Data = data[0];
}

//---------- M1D version
void UTL_RF::Read1PortVector (const PinML& Pins, const RFVectorResultTypeS& Type, const RFDataModeS& DataMode, FloatM2D& Data, const FloatM2D& SimData)
{
  // profiler
  IDRIVER_TRACE();
  UTL_RF_SETUP::RFSetupContext rfc; // Estabish RF context for this stack context.

  // check measure type
  if (RFMeasureType != RF_MEASURE_TYPE_VECTOR_1PORT)
  {
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Read API inconsistent with last measure", Pins, NO_SITES, "Last Measure", IntS(RFMeasureType), __FILE__, __LINE__);
    return;
  }

  // if valid pins
  if (RFSetupManager->SelectPin (Pins, RF_SETUP_MEASURE, true))
  {
    // sends vector result type and data mode
    RFPropertyManager->WriteProperty(UTL_RF_PR_VECTOR_MEASURE_READ_DATA, Pins, UTL_RF_VECTOR_MEASURE_READ_STRUCT(UTL_RF_VECTOR_1PORT_MEASURE_READ_TASK, Type, DataMode));

    // resize return variable if needed
    if (Data.GetSize() == 0)
      Data.Resize(Pins.GetNumPins(), RFVectorResultSize[Type] * RFNumFrequencies);

    // reads back results
    RFPropertyManager->ReadProperty(UTL_RF_PR_VECTOR_1PORT_MEASURE_READ, Pins, Data, SimData);
  }
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::SetMeasure2PortVector() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------- S version without wait and DUTGain
void UTL_RF::SetMeasure2PortVector (const PinML& Pins1, const PinML& Pins2, const FloatM& Level, const FloatS& Frequency, const FloatS& ResBand, const UnsignedS& Averages)
{
    SetMeasure2PortVector (Pins1, Pins2, Level, FloatS(0.0), FloatS1D(1, Frequency), ResBand, Averages, FloatS(0.0), UnsignedS(1));
}

//---------- S1D version without wait and DUTGain
void UTL_RF::SetMeasure2PortVector (const PinML& Pins1, const PinML& Pins2, const FloatM& Level, const FloatS1D& Frequency, const FloatS& ResBand, const UnsignedS& Averages)
{
    SetMeasure2PortVector (Pins1, Pins2, Level, FloatS(0.0), Frequency, ResBand, Averages, FloatS(0.0), UnsignedS(1));
}

//---------- S version without DUTGain
void UTL_RF::SetMeasure2PortVector (const PinML& Pins1, const PinML& Pins2, const FloatM& Level, const FloatS& Frequency, const FloatS& ResBand, const UnsignedS& Averages, const FloatS& Wait)
{
    SetMeasure2PortVector (Pins1, Pins2, Level, FloatS(0.0), FloatS1D(1, Frequency), ResBand, Averages, Wait, UnsignedS(1));
}

//---------- S1D version without DUTGain
void UTL_RF::SetMeasure2PortVector (const PinML& Pins1, const PinML& Pins2, const FloatM& Level, const FloatS1D& Frequency, const FloatS& ResBand, const UnsignedS& Averages, const FloatS& Wait)
{
    SetMeasure2PortVector (Pins1, Pins2, Level, FloatS(0.0), Frequency, ResBand, Averages, Wait, UnsignedS(1));
}


//---------- S version without wait
void UTL_RF::SetMeasure2PortVector (const PinML& Pins1, const PinML& Pins2, const FloatM& Level, const FloatS& DUTGain, const FloatS& Frequency, const FloatS& ResBand, const UnsignedS& Averages)
{
    SetMeasure2PortVector (Pins1, Pins2, Level, DUTGain, FloatS1D(1, Frequency), ResBand, Averages, FloatS(0.0), UnsignedS(1));
}

//---------- S1D version without wait
void UTL_RF::SetMeasure2PortVector (const PinML& Pins1, const PinML& Pins2, const FloatM& Level, const FloatS& DUTGain, const FloatS1D& Frequency, const FloatS& ResBand, const UnsignedS& Averages)
{
    SetMeasure2PortVector (Pins1, Pins2, Level, DUTGain, Frequency, ResBand, Averages, FloatS(0.0), UnsignedS(1));
}

//---------- S version
void UTL_RF::SetMeasure2PortVector (const PinML& Pins1, const PinML& Pins2, const FloatM& Level, const FloatS& DUTGain, const FloatS& Frequency, const FloatS& ResBand, const UnsignedS& Averages, 
																		const FloatS& Wait, const UnsignedS& RatioAverages)
{
    SetMeasure2PortVector (Pins1, Pins2, Level, DUTGain, FloatS1D(1, Frequency), ResBand, Averages, Wait, RatioAverages);
}

//---------- S1D version
void UTL_RF::SetMeasure2PortVector (const PinML& Pins1, const PinML& Pins2, const FloatM& Level, const FloatS& DUTGain, const FloatS1D& Frequency, const FloatS& ResBand, const UnsignedS& Averages, 
																		const FloatS& Wait, const UnsignedS& RatioAverages)
{
  // profiler
  IDRIVER_TRACE();
  UTL_RF_SETUP::RFSetupContext rfc; // Estabish RF context for this stack context.

  // if valid pins
  if (RFSetupManager->SelectPin (Pins1, RF_SETUP_MEASURE, true))
  {
    // save measure type
    RFMeasureType = RF_MEASURE_TYPE_VECTOR_2PORT;

    // save # of frequencies (for read)
    RFNumFrequencies = Frequency.GetSize();

    // setup 2 port vector measure
    RFPropertyManager->WriteProperty (UTL_RF_PR_VECTOR_2PORT_MEASURE_SETUP, Pins1, UTL_RF_VECTOR_MEASURE_STRUCT (UTL_RF_VECTOR_2PORT_MEASURE_SETUP_TASK, Pins2, Level, Frequency, DUTGain, ResBand, Averages, Wait, RatioAverages, UTL_VOID, UTL_VOID));
  }
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::GetMeasureVectorWait() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------- M version
FloatM UTL_RF::GetMeasureVectorWait (const PinM& Pin)
{
  return GetMeasureVectorWait ((const PinML&) Pin)[0];
}

//---------- ML version
FloatM1D UTL_RF::GetMeasureVectorWait (const PinML& Pins)
{
  return RFGet<FloatM1D>(Pins, UTL_RF_PR_VECTOR_WAIT);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::Read2PortVector() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------- M version without data mode
void UTL_RF::Read2PortVector (const PinM& Pin1, const PinM& Pin2, const RFVectorResultTypeS& Type, FloatM1D& Data, const FloatM1D& SimData)
{
  // read into temporary array
  FloatM2D data(1, RFVectorResultSize[Type] * 4 * RFNumFrequencies);
  Read2PortVector (Pin1, Pin2, Type, RF_DATA_CALIBRATED, data, FloatM2D(SimData));

  // copy temporary data to return variable
  if(Data.GetUnits() != UTL_VOID) data.SetUnits(Data.GetUnits());
  Data = data[0];
}

//---------- M1D version without data mode
void UTL_RF::Read2PortVector (const PinML& Pins1, const PinML& Pins2, const RFVectorResultTypeS& Type, FloatM2D& Data, const FloatM2D& SimData)
{
  Read2PortVector (Pins1, Pins2, Type, RF_DATA_CALIBRATED, Data, SimData);
}

//---------- M version
void UTL_RF::Read2PortVector (const PinM& Pin1, const PinM& Pin2, const RFVectorResultTypeS& Type, const RFDataModeS& DataMode, FloatM1D& Data, const FloatM1D& SimData)
{
  // read into temporary array
  FloatM2D data(1, RFVectorResultSize[Type] * 4 * RFNumFrequencies);
  Read2PortVector (Pin1, Pin2, Type, DataMode, data, FloatM2D(SimData));

  // copy temporary data to return variable
  if(Data.GetUnits() != UTL_VOID) data.SetUnits(Data.GetUnits());
  Data = data[0];
}

//---------- M1D version
void UTL_RF::Read2PortVector (const PinML& Pins1, const PinML& Pins2, const RFVectorResultTypeS& Type, const RFDataModeS& DataMode, FloatM2D& Data, const FloatM2D& SimData)
{
  // profiler
  IDRIVER_TRACE();
  UTL_RF_SETUP::RFSetupContext rfc; // Estabish RF context for this stack context.

  // check measure type
  if (RFMeasureType != RF_MEASURE_TYPE_VECTOR_2PORT)
  {
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Read API inconsistent with last measure", Pins1, NO_SITES, "Last Measure", IntS(RFMeasureType), __FILE__, __LINE__);
    return;
  }

  // if valid pins
  if (RFSetupManager->SelectPin (Pins1, RF_SETUP_MEASURE, true))
  {
    // sends vector result type and data mode
    RFPropertyManager->WriteProperty(UTL_RF_PR_VECTOR_MEASURE_READ_DATA, Pins1, UTL_RF_VECTOR_MEASURE_READ_STRUCT(UTL_RF_VECTOR_2PORT_MEASURE_READ_TASK, Type, DataMode));

    // resize return variable if needed
    if (Data.GetSize() == 0)
      Data.Resize(Pins1.GetNumPins(), RFVectorResultSize[Type] * 4 * RFNumFrequencies);

    // reads back results
    RFPropertyManager->ReadProperty(UTL_RF_PR_VECTOR_2PORT_MEASURE_READ, Pins1, Data, SimData);
  }
}


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::SetMeasure1PortSwept() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RF::SetMeasure1PortSwept (const PinML& Pins, const FloatM& Level, const FloatS& StartFrequency, const FloatS& StopFrequency, const FloatS& FrequencyStep, const UnsignedS& Averages)
{
  // profiler
  IDRIVER_TRACE();
  UTL_RF_SETUP::RFSetupContext rfc; // Estabish RF context for this stack context.

  // if valid pins
  if (RFSetupManager->SelectPin (Pins, RF_SETUP_MEASURE, true))
  {
    // save measure type
    RFMeasureType = RF_MEASURE_TYPE_SWEPT_1PORT;

    // write to property
    RFPropertyManager->WriteProperty (UTL_RF_PR_SWEPT_1PORT_MEASURE_SETUP, Pins, 
									  UTL_RF_SWEPT_MEASURE_STRUCT (UTL_RF_SWEPT_1PORT_MEASURE_SETUP_TASK, UTL_VOID, Level, StartFrequency, StopFrequency, FrequencyStep,
																   (FloatS)0.0, Averages, (FloatS)0.0, UTL_VOID, UTL_VOID, RFSweptFreqGridModeS(RF_SWEPT_DEFAULT_FREQ_GRID)));

  }
}


void UTL_RF::SetMeasure1PortSweptUser (const PinML& Pins, const FloatM& Level, const FloatS& StartFrequency, const FloatS& StopFrequency, const FloatS& FrequencyStep, const UnsignedS& Averages)
{
  // profiler
  IDRIVER_TRACE();
  UTL_RF_SETUP::RFSetupContext rfc; // Estabish RF context for this stack context.

  // if valid pins
  if (RFSetupManager->SelectPin (Pins, RF_SETUP_MEASURE, true))
  {
    // save measure type
    RFMeasureType = RF_MEASURE_TYPE_SWEPT_1PORT;

    // write to property
    //"User" version passes in USER_FREQ_GRID down to driver instead of DEFAULT_FREQ_GRID
    RFPropertyManager->WriteProperty (UTL_RF_PR_SWEPT_1PORT_MEASURE_SETUP, Pins, 
									  UTL_RF_SWEPT_MEASURE_STRUCT (UTL_RF_SWEPT_1PORT_MEASURE_SETUP_TASK, UTL_VOID, Level, StartFrequency, StopFrequency, FrequencyStep,
																   (FloatS)0.0, Averages, (FloatS)0.0, UTL_VOID, UTL_VOID, RFSweptFreqGridModeS(RF_SWEPT_USER_FREQ_GRID)));

  }
}



//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::Read1PortSwept() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------- M version without data mode
void UTL_RF::Read1PortSwept (const PinM& Pin, const RFVectorResultTypeS& Type, FloatM1D& Data, const FloatM1D& SimData)
{
	// Get # of frequencies
	UnsignedS frequencies;
	RFPropertyManager->GetProperty (UTL_RF_PR_SWEPT_NUM_REQUESTED_FREQS, frequencies);
	RFNumFrequencies =  frequencies;

	// read into temporary array
	FloatM2D data(1, RFVectorResultSize[Type] * RFNumFrequencies);
	Read1PortSwept (Pin, Type, RF_DATA_CALIBRATED, data, FloatM2D(SimData));

	// copy temporary data to return variable
	if(Data.GetUnits() != UTL_VOID) data.SetUnits(Data.GetUnits());
	Data = data[0];
}

//---------- ML version without data mode
void UTL_RF::Read1PortSwept (const PinML& Pins, const RFVectorResultTypeS& Type, FloatM2D& Data, const FloatM2D& SimData)
{
	Read1PortSwept (Pins, Type, RF_DATA_CALIBRATED, Data, SimData);
}

//---------- M version
void UTL_RF::Read1PortSwept (const PinM& Pin, const RFVectorResultTypeS& Type, const RFDataModeS& DataMode, FloatM1D& Data, const FloatM1D& SimData)
{

	// Get # of frequencies
	UnsignedS frequencies;
	RFPropertyManager->GetProperty (UTL_RF_PR_SWEPT_NUM_REQUESTED_FREQS, frequencies);
	RFNumFrequencies =  frequencies;

	// read into temporary array
	FloatM2D data(1, RFVectorResultSize[Type] * RFNumFrequencies);
	Read1PortSwept (Pin, Type, DataMode, data, FloatM2D(SimData));

	// copy temporary data to return variable
	if(Data.GetUnits() != UTL_VOID) data.SetUnits(Data.GetUnits());
	Data = data[0];
}

//---------- ML version
void UTL_RF::Read1PortSwept (const PinML& Pins, const RFVectorResultTypeS& Type, const RFDataModeS& DataMode, FloatM2D& Data, const FloatM2D& SimData)
{
  // profiler
  IDRIVER_TRACE();
  UTL_RF_SETUP::RFSetupContext rfc; // Estabish RF context for this stack context.

  // Get # of frequencies
  UnsignedS frequencies;
  RFPropertyManager->GetProperty (UTL_RF_PR_SWEPT_NUM_REQUESTED_FREQS, frequencies);
  RFNumFrequencies =  frequencies;

  // check measure type
  if (RFMeasureType != RF_MEASURE_TYPE_SWEPT_1PORT)
  {
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Read API inconsistent with last measure", Pins, NO_SITES, "Last Measure", IntS(RFMeasureType), __FILE__, __LINE__);
    return;
  }

  // if valid pins
  if (RFSetupManager->SelectPin (Pins, RF_SETUP_MEASURE, true))
  {
    // sends vector result type and data mode
    RFPropertyManager->WriteProperty(UTL_RF_PR_SWEPT_MEASURE_READ_DATA, Pins, UTL_RF_SWEPT_MEASURE_READ_STRUCT(UTL_RF_SWEPT_1PORT_MEASURE_READ_TASK, Type, DataMode));

    // resize return variable if needed
    if (Data.GetSize() == 0)  
      Data.Resize(Pins.GetNumPins(), RFVectorResultSize[Type] * RFNumFrequencies);
    
    // reads back results
    RFPropertyManager->ReadProperty(UTL_RF_PR_SWEPT_1PORT_MEASURE_READ, Pins, Data, SimData);
  }
}


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::SetMeasure2PortSwept() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RF::SetMeasure2PortSwept (const PinML& Pins1, const PinML& Pins2, const FloatM& Level, const FloatS& StartFrequency, const FloatS& StopFrequency, const FloatS& FrequencyStep, const UnsignedS& Averages)
{
    SetMeasure2PortSwept (Pins1, Pins2, Level, FloatS(0.0), StartFrequency, StopFrequency, FrequencyStep, Averages, FloatS(0.0));
}

//---------- S version without wait
void UTL_RF::SetMeasure2PortSwept (const PinML& Pins1, const PinML& Pins2, const FloatM& Level, const FloatS& DUTGain, const FloatS& StartFrequency, const FloatS& StopFrequency, const FloatS& FrequencyStep, const UnsignedS& Averages)
{
    SetMeasure2PortSwept (Pins1, Pins2, Level, DUTGain, StartFrequency, StopFrequency, FrequencyStep, Averages, FloatS(0.0));
}

//---------- S version
void UTL_RF::SetMeasure2PortSwept (const PinML& Pins1, const PinML& Pins2, const FloatM& Level, const FloatS& DUTGain, 
								   const FloatS& StartFrequency, const FloatS& StopFrequency, const FloatS& FrequencyStep, 
								   const UnsignedS& Averages, const FloatS& Wait)
{
  // profiler
  IDRIVER_TRACE();
  UTL_RF_SETUP::RFSetupContext rfc; // Estabish RF context for this stack context.
  // if valid pins
  if (RFSetupManager->SelectPin (Pins1, RF_SETUP_MEASURE, true))
  {
    // save measure type
    RFMeasureType = RF_MEASURE_TYPE_SWEPT_2PORT;

    // setup 2 port swept measure
    RFPropertyManager->WriteProperty (UTL_RF_PR_SWEPT_2PORT_MEASURE_SETUP, Pins1, 
									  UTL_RF_SWEPT_MEASURE_STRUCT (UTL_RF_SWEPT_2PORT_MEASURE_SETUP_TASK, Pins2, Level, StartFrequency, StopFrequency, FrequencyStep, 
																   DUTGain, Averages, Wait, UTL_VOID, UTL_VOID, RFSweptFreqGridModeS(RF_SWEPT_DEFAULT_FREQ_GRID)));
  }
}

// User version: passes in USER_FREQ_GRID instead of DEFAULT_FREQ_GRID to the driver (using Grid as a enum parameter instead would cause ambiguity when compiling)
void UTL_RF::SetMeasure2PortSweptUser (const PinML& Pins1, const PinML& Pins2, const FloatM& Level, const FloatS& StartFrequency, const FloatS& StopFrequency, const FloatS& FrequencyStep, const UnsignedS& Averages)
{
    SetMeasure2PortSweptUser (Pins1, Pins2, Level, FloatS(0.0), StartFrequency, StopFrequency, FrequencyStep, Averages, FloatS(0.0));
}

//---------- S version without wait
void UTL_RF::SetMeasure2PortSweptUser (const PinML& Pins1, const PinML& Pins2, const FloatM& Level, const FloatS& DUTGain, const FloatS& StartFrequency, const FloatS& StopFrequency, const FloatS& FrequencyStep, const UnsignedS& Averages)
{
    SetMeasure2PortSweptUser (Pins1, Pins2, Level, DUTGain, StartFrequency, StopFrequency, FrequencyStep, Averages, FloatS(0.0));
}

//---------- S version
void UTL_RF::SetMeasure2PortSweptUser (const PinML& Pins1, const PinML& Pins2, const FloatM& Level, const FloatS& DUTGain, 
								   const FloatS& StartFrequency, const FloatS& StopFrequency, const FloatS& FrequencyStep, 
								   const UnsignedS& Averages, const FloatS& Wait)
{
  // profiler
  IDRIVER_TRACE();
  UTL_RF_SETUP::RFSetupContext rfc; // Estabish RF context for this stack context.
  // if valid pins
  if (RFSetupManager->SelectPin (Pins1, RF_SETUP_MEASURE, true))
  {
    // save measure type
    RFMeasureType = RF_MEASURE_TYPE_SWEPT_2PORT;

    // setup 2 port swept measure
    RFPropertyManager->WriteProperty (UTL_RF_PR_SWEPT_2PORT_MEASURE_SETUP, Pins1, 
									  UTL_RF_SWEPT_MEASURE_STRUCT (UTL_RF_SWEPT_2PORT_MEASURE_SETUP_TASK, Pins2, Level, StartFrequency, StopFrequency, FrequencyStep, 
																   DUTGain, Averages, Wait, UTL_VOID, UTL_VOID, RFSweptFreqGridModeS(RF_SWEPT_USER_FREQ_GRID)));
  }
}


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::Read2PortSwept() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------- M version without data mode
void UTL_RF::Read2PortSwept (const PinM& Pin1, const PinM& Pin2, const RFVectorResultTypeS& Type, FloatM1D& Data, const FloatM1D& SimData)
{
	// Get # of frequencies
	UnsignedS frequencies;
	RFPropertyManager->GetProperty (UTL_RF_PR_SWEPT_NUM_REQUESTED_FREQS, frequencies);
	RFNumFrequencies =  frequencies;

	// read into temporary array
	FloatM2D data(1, RFVectorResultSize[Type] * 4 * RFNumFrequencies);
	Read2PortSwept (Pin1, Pin2, Type, RF_DATA_CALIBRATED, data, FloatM2D(SimData));

	// copy temporary data to return variable
	if(Data.GetUnits() != UTL_VOID) data.SetUnits(Data.GetUnits());
	Data = data[0];
}

//---------- ML version without data mode
void UTL_RF::Read2PortSwept (const PinML& Pins1, const PinML& Pins2, const RFVectorResultTypeS& Type, FloatM2D& Data, const FloatM2D& SimData)
{
  Read2PortSwept (Pins1, Pins2, Type, RF_DATA_CALIBRATED, Data, SimData);
}

//---------- M version
void UTL_RF::Read2PortSwept (const PinM& Pin1, const PinM& Pin2, const RFVectorResultTypeS& Type, const RFDataModeS& DataMode, FloatM1D& Data, const FloatM1D& SimData)
{
	// Get # of frequencies
	UnsignedS frequencies;
	RFPropertyManager->GetProperty (UTL_RF_PR_SWEPT_NUM_REQUESTED_FREQS, frequencies);
	RFNumFrequencies =  frequencies;

	// read into temporary array
	FloatM2D data(1, RFVectorResultSize[Type] * 4 * RFNumFrequencies);
	Read2PortSwept (Pin1, Pin2, Type, DataMode, data, FloatM2D(SimData));

	// copy temporary data to return variable
	if(Data.GetUnits() != UTL_VOID) data.SetUnits(Data.GetUnits());
	Data = data[0];
}

//---------- ML version
void UTL_RF::Read2PortSwept (const PinML& Pins1, const PinML& Pins2, const RFVectorResultTypeS& Type, const RFDataModeS& DataMode, FloatM2D& Data, const FloatM2D& SimData)
{
  // profiler
  IDRIVER_TRACE();
  UTL_RF_SETUP::RFSetupContext rfc; // Estabish RF context for this stack context.

  // Get # of frequencies
  UnsignedS frequencies;
  RFPropertyManager->GetProperty (UTL_RF_PR_SWEPT_NUM_REQUESTED_FREQS, frequencies);
  RFNumFrequencies =  frequencies;

  // check measure type
  if (RFMeasureType != RF_MEASURE_TYPE_SWEPT_2PORT)
  {
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Read API inconsistent with last measure", Pins1, NO_SITES, "Last Measure", IntS(RFMeasureType), __FILE__, __LINE__);
    return;
  }

  // if valid pins
  if (RFSetupManager->SelectPin (Pins1, RF_SETUP_MEASURE, true))
  {
    // sends vector result type and data mode
    RFPropertyManager->WriteProperty(UTL_RF_PR_SWEPT_MEASURE_READ_DATA, Pins1, UTL_RF_SWEPT_MEASURE_READ_STRUCT(UTL_RF_SWEPT_2PORT_MEASURE_READ_TASK, Type, DataMode));

    // resize return variable if needed
    if (Data.GetSize() < RFVectorResultSize[Type] * 4 * RFNumFrequencies)
		Data.Resize(Pins1.GetNumPins(), RFVectorResultSize[Type] * 4 * RFNumFrequencies);

    // reads back results
    RFPropertyManager->ReadProperty(UTL_RF_PR_SWEPT_2PORT_MEASURE_READ, Pins1, Data, SimData);
  }
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::SetMeasureHarmonic() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------- M version
void UTL_RF::SetMeasureHarmonic (const PinML& Pins, const FloatM& Level, const FloatM& Frequency, const UnsignedS& Harmonic, const FloatM& ResBand, const UnsignedS& Averages, 
																 const RFMeasureModeS& Mode)
{
  int pins = Pins.GetNumPins();
  SetMeasureHarmonic (Pins, FloatM1D(pins, Level), FloatM1D(pins, Frequency), Harmonic, FloatM1D(pins, ResBand), Averages,Mode);
}

//---------- M1D version
void UTL_RF::SetMeasureHarmonic (const PinML& Pins, const FloatM1D& Level, const FloatM1D& Frequency, const UnsignedS& Harmonic, const FloatM1D& ResBand, const UnsignedS& Averages, 
																 const RFMeasureModeS& Mode)
{
  // profiler
  IDRIVER_TRACE();
  UTL_RF_SETUP::RFSetupContext rfc; // Estabish RF context for this stack context.

  // if valid pins
  if (RFSetupManager->SelectPin (Pins, RF_SETUP_MEASURE, true))
  {
    // save measure type
    RFMeasureType = RF_MEASURE_TYPE_HARMONICS;

    // setup harmonics measure
    RFPropertyManager->WriteProperty (UTL_RF_PR_MEASURE_SETUP, Pins, UTL_RF_MEASURE_STRUCT (UTL_RF_HARMONICS_MEASURE_SETUP_TASK, Mode, Level, Frequency, Harmonic, ResBand, Averages, 
											    RF_AVERAGE_UTP, RF_SYNC_MODE_SYNCHRONOUS, false, false));
  }
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::GetMeasureHarmonic() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------- M version
UnsignedM UTL_RF::GetMeasureHarmonic (const PinM& Pin)
{
  return GetMeasureHarmonic ((const PinML&) Pin)[0];
}

//---------- ML version
UnsignedM1D UTL_RF::GetMeasureHarmonic (const PinML& Pins)
{
  return RFGet<UnsignedM1D>(Pins, UTL_RF_PR_HARMONIC);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::EnableTimeDomainCalibration() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// enables real-time IF response calibration
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RF::EnableTimeDomainCalibration (const PinML& Pins)
{
  // profiler
  IDRIVER_TRACE();
  UTL_RF_SETUP::RFSetupContext rfc; // Estabish RF context for this stack context.

  // if valid pins
  if (RFSetupManager->SelectPin (Pins, RF_SETUP_MEASURE, true))
  {
    // enables generator modulation
    RFPropertyManager->WriteProperty (UTL_RF_PR_FIR_FILTER, Pins, BoolM1D(Pins.GetNumPins(), true));
  }
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::DisableTimeDomainCalibration() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// disables real-time IF response calibration
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RF::DisableTimeDomainCalibration (const PinML& Pins)
{
  // profiler
  IDRIVER_TRACE();
  UTL_RF_SETUP::RFSetupContext rfc; // Estabish RF context for this stack context.

  // if valid pins
  if (RFSetupManager->SelectPin (Pins, RF_SETUP_MEASURE, true))
  {
    // enables generator modulation
    RFPropertyManager->WriteProperty (UTL_RF_PR_FIR_FILTER, Pins, BoolM1D(Pins.GetNumPins(), false));
  }
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::ReadTimeDomain() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Common size calculation routine
static unsigned int calculate_time_domain_samples(const PinML &Pins, const UnsignedM& Offset, const UnsignedS& Samples)
{
	// get number of pins
	unsigned int num_pins = Pins.GetNumPins();

	// get down conversion
	BoolM1D capt_ddc(num_pins), read_ddc(num_pins);
	RFPropertyManager->GetProperty(UTL_RF_PR_DOWN_CONVERSION, Pins, capt_ddc);
	RFPropertyManager->GetProperty(UTL_RF_PR_DOWN_CONVERSION_READ, Pins, read_ddc);

	// if full read
	unsigned int read_samples = 0;
	if (Samples == 0)
	{
		// get # samples
		UnsignedM1D samples(num_pins);
		RFPropertyManager->GetProperty(UTL_RF_PR_SAMPLES, Pins, samples);

		// get # loops
		UnsignedM1D loops(num_pins);
		RFPropertyManager->GetProperty(UTL_RF_PR_LOOPS, Pins, loops);

				// get size of largest capture
		for (SiteIter i_site = ActiveSites.Begin() ; !i_site.End() ; ++i_site)
			for (int pin_index = 0 ; pin_index < num_pins ; pin_index++)
			{
				unsigned int total_samples = samples[*i_site][pin_index] * (capt_ddc[*i_site][pin_index] || read_ddc[*i_site][pin_index] ? 2 : 1) * loops[*i_site][pin_index];
				if (total_samples > read_samples)
					read_samples = total_samples;
			}
	}

	// if sliced read
	else
	{
		// get size of largest capture
		for (SiteIter i_site = ActiveSites.Begin() ; !i_site.End() ; ++i_site)
			for (int pin_index = 0 ; pin_index < num_pins ; pin_index++)
			{
				unsigned int total_samples = Samples * (capt_ddc[*i_site][pin_index] || read_ddc[*i_site][pin_index] ? 2 : 1);
				if (total_samples > read_samples)
					read_samples = total_samples;
			}
	}
	return read_samples;
}

//---------- Compatibility 2 level IntM1D version with offset/samples
static void read_time_domain_c2 (const PinM& Pin, const UnsignedM& Offset, const UnsignedS& Samples,  IntM1D& Data, const IntM1D& SimData, const IntS& ScaleFactor)
{
	if (RFSetupManager->SelectPin(Pin, RF_SETUP_MEASURE, true))
	{
	        unsigned int read_samples = Data.GetSize();
		if (read_samples == 0)
		{
			read_samples = calculate_time_domain_samples(Pin, Offset, Samples);
			Data.Resize(read_samples, SV_CONTENT_LOSE_NO_INIT);
		}

		IntM2D data;
		UTL_UseArrayFrom(data, Data);		// This will emplace customer 1D array into temporary 2D array used to call physical driver

		// sends data offset and # of samples 
		RFPropertyManager->WriteProperty(UTL_RF_PR_TIME_DOMAIN_READ_DATA, Pin, UTL_RF_TIME_DOMAIN_STRUCT(UTL_RF_TIME_DOMAIN_READ_TASK, Offset, Samples, ScaleFactor));
		// reads back the time domain data
		if (UTL_DRIVER_MANAGER::isSimulator())
		{
			RFPropertyManager->ReadProperty(UTL_RF_PR_INTEGER_TIME_DOMAIN_READ, Pin, data, SimData);
			if (SimData != UTL_VOID) {
				Data = SimData;	
                                return;
                        }
		}
		else
			RFPropertyManager->ReadProperty(UTL_RF_PR_INTEGER_TIME_DOMAIN_READ, Pin, data, UTL_VOID);

		if (UTL_ArrayIsSameMemory(data, Data) == false)
		{		// Driver changed the variable for some reason
				// copy M2D data into M1D return array (size it if needed)
			if (!Data.GetSize())
				Data.Resize(data.GetSize(), SV_CONTENT_LOSE_NO_INIT);
        		if (data.GetSize() > 0)
        		{
				int nsites = 0;
				const UTL::SITE *sites = UTL_SiteInfo::GetActiveSites(nsites);
				for (int i1 = 0; i1 < nsites; ++i1)
					Data[sites[i1]] = data[sites[i1]][0];
        		}
        		else
				Data = data[0];
		}
	}
}

//---------- Compatibility 2 level IntM2D version with offset/samples
static void read_time_domain_c2(const PinML& Pins, const UnsignedM& Offset, const UnsignedS& Samples, IntM2D& Data, const IntM2D& SimData, const IntS& ScaleFactor)
{	
	if (RFSetupManager->SelectPin(Pins, RF_SETUP_MEASURE, true))
	{
		// resize data if needed
		if (!Data.GetSize())
		{
			// get number of pins
			unsigned short num_pins = Pins.GetNumPins();
			unsigned int read_samples = calculate_time_domain_samples(Pins, Offset, Samples);
			// resize data
			Data.Resize(num_pins, read_samples, UTL_DRIVER_MANAGER::isSimulator() ? SV_CONTENT_LOSE : SV_CONTENT_LOSE_NO_INIT);
		}

		// sends data offset and # of samples 
		RFPropertyManager->WriteProperty(UTL_RF_PR_TIME_DOMAIN_READ_DATA, Pins, UTL_RF_TIME_DOMAIN_STRUCT(UTL_RF_TIME_DOMAIN_READ_TASK, Offset, Samples, ScaleFactor));

		// reads back the time domain data
		RFPropertyManager->ReadProperty(UTL_RF_PR_INTEGER_TIME_DOMAIN_READ, Pins, Data, SimData);
	}
}

//---------- Compatibility 2 level M1D version with offset/samples
void read_time_domain_c2 (const PinM& Pin, const UnsignedM& Offset, const UnsignedS& Samples, const RFDataModeS& DataMode, FloatM1D& Data, const FloatM1D& SimData)
{
	// if valid pins
	if (RFSetupManager->SelectPin (Pin, RF_SETUP_MEASURE, true))
	{
	        unsigned int read_samples = Data.GetSize();
		if (read_samples == 0)
		{
			read_samples = calculate_time_domain_samples(Pin, Offset, Samples);
			Data.Resize(read_samples, SV_CONTENT_LOSE_NO_INIT);
		}

		FloatM2D data;
		UTL_UseArrayFrom(data, Data);		// This will emplace customer 1D array into temporary 2D array used to call physical driver

		// sends data offset and # of samples 
		RFPropertyManager->WriteProperty(UTL_RF_PR_TIME_DOMAIN_READ_DATA, Pin, UTL_RF_TIME_DOMAIN_STRUCT(UTL_RF_TIME_DOMAIN_READ_TASK, Offset, Samples, DataMode));

		// reads back the time domain data
		if (UTL_DRIVER_MANAGER::isSimulator())
		{
			RFPropertyManager->ReadProperty(UTL_RF_PR_TIME_DOMAIN_READ, Pin, data, UTL_VOID);
                        if (SimData != UTL_VOID) {
                            Data = SimData;
                            return;
                        }
		}
		else
			RFPropertyManager->ReadProperty(UTL_RF_PR_TIME_DOMAIN_READ, Pin, data, UTL_VOID);

		if (UTL_ArrayIsSameMemory(data, Data) == false)
		{		// Driver changed the variable for some reason
				// copy M2D data into M1D return array (size it if needed)
			if(Data.GetUnits() != UTL_VOID) 
				data.SetUnits(Data.GetUnits());
			if (!Data.GetSize())
				Data.Resize(data.GetSize(), SV_CONTENT_LOSE_NO_INIT);
        		if (data.GetSize() > 0)
        		{
				int nsites = 0;
				const UTL::SITE *sites = UTL_SiteInfo::GetActiveSites(nsites);
				for (int i1 = 0; i1 < nsites; ++i1)
					Data[sites[i1]] = data[sites[i1]][0];
        		}
        		else
				Data = data[0];
		}
	}
}

//---------- Compatibility 2 leve M2D version with offset/samples
static void read_time_domain_c2 (const PinML& Pins, const UnsignedM& Offset, const UnsignedS& Samples, const RFDataModeS& DataMode, FloatM2D& Data, const FloatM2D& SimData)
{
	// if valid pins
	if (RFSetupManager->SelectPin (Pins, RF_SETUP_MEASURE, true))
	{
		// resize data if needed
		if (!Data.GetSize())
		{
			unsigned int num_pins = Pins.GetNumPins();
			unsigned int read_samples = calculate_time_domain_samples(Pins, Offset, Samples);
			// resize data
			Data.Resize(num_pins, read_samples, UTL_DRIVER_MANAGER::isSimulator() ? SV_CONTENT_LOSE : SV_CONTENT_LOSE_NO_INIT);
		}

		// sends data offset and # of samples 
		RFPropertyManager->WriteProperty(UTL_RF_PR_TIME_DOMAIN_READ_DATA, Pins, UTL_RF_TIME_DOMAIN_STRUCT(UTL_RF_TIME_DOMAIN_READ_TASK, Offset, Samples, DataMode));

		// reads back the time domain data
		RFPropertyManager->ReadProperty(UTL_RF_PR_TIME_DOMAIN_READ, Pins, Data, SimData);
	}
}

//---------- IntM version without offset/samples
void UTL_RF::ReadTimeDomain (const PinM& Pin,  IntM1D& Data, const IntM1D& SimData, const IntS& ScaleFactor)
{
	ReadTimeDomain(Pin, 0, 0, Data, SimData,ScaleFactor);
}
//---------- IntML version without offset/samples
void UTL_RF::ReadTimeDomain (const PinML& Pins,  IntM2D& Data, const IntM2D& SimData, const IntS& ScaleFactor)
{
	ReadTimeDomain(Pins, 0, 0, Data, SimData, ScaleFactor);
}
//---------- IntM version with offset/samples
void UTL_RF::ReadTimeDomain (const PinM& Pin, const UnsignedM& Offset, const UnsignedS& Samples,  IntM1D& Data, const IntM1D& SimData, const IntS& ScaleFactor)
{
	if (UTLRuntimeSupport::GetCompatibilityLevel() > 1) {		// no need to worry about compatibility
		IDRIVER_TRACE();
        UTL_RF_SETUP::RFSetupContext rfc; // Estabish RF context for this stack context.
		read_time_domain_c2(Pin, Offset, Samples, Data, SimData, ScaleFactor);
		return;
	}

	// read data into M2D temporary arrays
	IntM2D data;
	if (Data.GetSize())
		data.Resize(1, Data.GetSize());
	ReadTimeDomain(Pin, Offset, Samples,  data, IntM2D(SimData),ScaleFactor);

	// copy M2D data into M1D return array (size it if needed)
	if (!Data.GetSize())
		Data.Resize(data.GetSize());
	Data = data[0];
}

//---------- IntML version with offset/samples
void UTL_RF::ReadTimeDomain(const PinML& Pins, const UnsignedM& Offset, const UnsignedS& Samples, IntM2D& Data, const IntM2D& SimData, const IntS& ScaleFactor)
{	
	IDRIVER_TRACE();
    UTL_RF_SETUP::RFSetupContext rfc; // Estabish RF context for this stack context.

	if (UTLRuntimeSupport::GetCompatibilityLevel() > 1) {		// no need to worry about compatibility
		read_time_domain_c2(Pins, Offset, Samples, Data, SimData, ScaleFactor);
		return;
	}

	// if valid pins
	if (RFSetupManager->SelectPin(Pins, RF_SETUP_MEASURE, true))
	{
		// resize data if needed
		if (!Data.GetSize())
		{
			// get number of pins
			unsigned short num_pins = Pins.GetNumPins();

			// get down conversion
			BoolM1D capt_ddc(num_pins), read_ddc(num_pins);
			RFPropertyManager->GetProperty(UTL_RF_PR_DOWN_CONVERSION, Pins, capt_ddc);
			RFPropertyManager->GetProperty(UTL_RF_PR_DOWN_CONVERSION_READ, Pins, read_ddc);

			// if full read
			unsigned long read_samples = 0;
			if (Samples == 0)
			{
				// get # samples
				UnsignedM1D samples(num_pins);
				RFPropertyManager->GetProperty(UTL_RF_PR_SAMPLES, Pins, samples);

				// get # loops
				UnsignedM1D loops(num_pins);
				RFPropertyManager->GetProperty(UTL_RF_PR_LOOPS, Pins, loops);

				// get size of largest capture
				for (SiteIter i_site = ActiveSites.Begin(); !i_site.End(); ++i_site)
					for (int pin_index = 0; pin_index < num_pins; pin_index++)
					{
						unsigned long total_samples = samples[*i_site][pin_index] * (capt_ddc[*i_site][pin_index] || read_ddc[*i_site][pin_index] ? 2 : 1) * loops[*i_site][pin_index];
						if (total_samples > read_samples)
							read_samples = total_samples;
					}
			}

			// if sliced read
			else
			{
				// get size of largest capture
				for (SiteIter i_site = ActiveSites.Begin(); !i_site.End(); ++i_site)
					for (int pin_index = 0; pin_index < num_pins; pin_index++)
					{
						unsigned int total_samples = Samples * (capt_ddc[*i_site][pin_index] || read_ddc[*i_site][pin_index]? 2 : 1);
						if (total_samples > read_samples)
							read_samples = total_samples;
					}
			}

			// resize data
			Data.Resize(num_pins, read_samples);
		}

		// sends data offset and # of samples 
		RFPropertyManager->WriteProperty(UTL_RF_PR_TIME_DOMAIN_READ_DATA, Pins, UTL_RF_TIME_DOMAIN_STRUCT(UTL_RF_TIME_DOMAIN_READ_TASK, Offset, Samples, ScaleFactor));

		// reads back the time domain data
		RFPropertyManager->ReadProperty(UTL_RF_PR_INTEGER_TIME_DOMAIN_READ, Pins, Data, SimData);
	}
}

//---------- M version without offset/samples
void UTL_RF::ReadTimeDomain (const PinM& Pin, const RFDataModeS& DataMode, FloatM1D& Data, const FloatM1D& SimData)
{
	ReadTimeDomain(Pin, 0, 0, DataMode, Data, SimData);
}

//---------- ML version without offset/samples
void UTL_RF::ReadTimeDomain (const PinML& Pins, const RFDataModeS& DataMode, FloatM2D& Data, const FloatM2D& SimData)
{
	ReadTimeDomain(Pins, 0, 0, DataMode, Data, SimData);
}

//---------- M version with offset/samples
void UTL_RF::ReadTimeDomain (const PinM& Pin, const UnsignedM& Offset, const UnsignedS& Samples, const RFDataModeS& DataMode, FloatM1D& Data, const FloatM1D& SimData)
{
	if (UTLRuntimeSupport::GetCompatibilityLevel() > 1) {		// no need to worry about compatibility
		IDRIVER_TRACE();
        UTL_RF_SETUP::RFSetupContext rfc; // Estabish RF context for this stack context.
		read_time_domain_c2(Pin, Offset, Samples, DataMode, Data, SimData);
		return;
	}

	// read data into M2D temporary arrays
	FloatM2D data;
	if (Data.GetSize())
		data.Resize(1, Data.GetSize());
	ReadTimeDomain(Pin, Offset, Samples, DataMode, data, FloatM2D(SimData));

	// copy M2D data into M1D return array (size it if needed)
  if(Data.GetUnits() != UTL_VOID) 
		data.SetUnits(Data.GetUnits());
	if (!Data.GetSize())
		Data.Resize(data.GetSize());
	Data = data[0];
}

//---------- ML version with offset/samples
void UTL_RF::ReadTimeDomain (const PinML& Pins, const UnsignedM& Offset, const UnsignedS& Samples, const RFDataModeS& DataMode, FloatM2D& Data, const FloatM2D& SimData)
{
	// profiler
	IDRIVER_TRACE();
    UTL_RF_SETUP::RFSetupContext rfc; // Estabish RF context for this stack context.

	if (UTLRuntimeSupport::GetCompatibilityLevel() > 1) {		// no need to worry about compatibility
		read_time_domain_c2(Pins, Offset, Samples, DataMode, Data, SimData);
		return;
	}

	// if valid pins
	if (RFSetupManager->SelectPin (Pins, RF_SETUP_MEASURE, true))
	{
		// resize data if needed
		if (!Data.GetSize())
		{
			// get number of pins
			unsigned short num_pins = Pins.GetNumPins();

			// get down conversion
			BoolM1D capt_ddc(num_pins), read_ddc(num_pins);
			RFPropertyManager->GetProperty(UTL_RF_PR_DOWN_CONVERSION, Pins, capt_ddc);
			RFPropertyManager->GetProperty(UTL_RF_PR_DOWN_CONVERSION_READ, Pins, read_ddc);

			// if full read
			unsigned int read_samples = 0;
			if (Samples == 0)
			{
				// get # samples
				UnsignedM1D samples(num_pins);
				RFPropertyManager->GetProperty(UTL_RF_PR_SAMPLES, Pins, samples);

				// get # loops
				UnsignedM1D loops(num_pins);
				RFPropertyManager->GetProperty(UTL_RF_PR_LOOPS, Pins, loops);

				// get size of largest capture
				for (SiteIter i_site = ActiveSites.Begin() ; !i_site.End() ; ++i_site)
					for (int pin_index = 0 ; pin_index < num_pins ; pin_index++)
					{
						unsigned int total_samples = samples[*i_site][pin_index] * (capt_ddc[*i_site][pin_index] || read_ddc[*i_site][pin_index] ? 2 : 1) * loops[*i_site][pin_index];
						if (total_samples > read_samples)
							read_samples = total_samples;
					}
			}

			// if sliced read
			else
			{
				// get size of largest capture
				for (SiteIter i_site = ActiveSites.Begin() ; !i_site.End() ; ++i_site)
					for (int pin_index = 0 ; pin_index < num_pins ; pin_index++)
					{
						unsigned int total_samples = Samples * (capt_ddc[*i_site][pin_index] || read_ddc[*i_site][pin_index] ? 2 : 1);
						if (total_samples > read_samples)
							read_samples = total_samples;
					}
			}

			// resize data
			Data.Resize(num_pins, read_samples);
		}

		// sends data offset and # of samples 
		RFPropertyManager->WriteProperty(UTL_RF_PR_TIME_DOMAIN_READ_DATA, Pins, UTL_RF_TIME_DOMAIN_STRUCT(UTL_RF_TIME_DOMAIN_READ_TASK, Offset, Samples, DataMode));

		// reads back the time domain data
		RFPropertyManager->ReadProperty(UTL_RF_PR_TIME_DOMAIN_READ, Pins, Data, SimData);
	}
}
 
//---------- M version without offset/samples/multFactor
void UTL_RF::ReadDataBuffTimeDomain (const PinM& Pin, const RFDataModeS& DataMode, const StringS& BuffName, const FloatM1D& SimData)
{
	ReadDataBuffTimeDomain(Pin, 0, 0, DataMode, UTL_VOID, BuffName, FloatM2D(SimData));
}

//---------- ML version without offset/samples/multFactor
void UTL_RF::ReadDataBuffTimeDomain (const PinML& Pins, const RFDataModeS& DataMode, const StringS& BuffName, const FloatM2D& SimData)
{
	ReadDataBuffTimeDomain(Pins, 0, 0, DataMode, UTL_VOID, BuffName, SimData);
}

//---------- M version without offset/samples with multFactor
void UTL_RF::ReadDataBuffTimeDomain (const PinM& Pin, const RFDataModeS& DataMode, const FloatM &multFactor, const StringS& BuffName, const FloatM1D& SimData)
{
	ReadDataBuffTimeDomain(Pin, 0, 0, DataMode, FloatM1D(1,multFactor), BuffName, FloatM2D(SimData));
}

//---------- ML version without offset/samples with multFactor
void UTL_RF::ReadDataBuffTimeDomain (const PinML& Pins, const RFDataModeS& DataMode, const FloatM1D &multFactor, const StringS& BuffName, const FloatM2D& SimData)
{
	ReadDataBuffTimeDomain(Pins, 0, 0, DataMode, multFactor, BuffName, SimData);
}

//---------- M version with offset/samples no MultFactor
void UTL_RF::ReadDataBuffTimeDomain (const PinM& Pin, const UnsignedM& Offset, const UnsignedS& Samples, const RFDataModeS& DataMode, const StringS& BuffName, const FloatM1D& SimData)
{
	ReadDataBuffTimeDomain(Pin, Offset, Samples, DataMode, UTL_VOID, BuffName, FloatM2D(SimData));
}

//---------- ML version with offset/samples no MultFactor
void UTL_RF::ReadDataBuffTimeDomain (const PinML& Pins, const UnsignedM& Offset, const UnsignedS& Samples, const RFDataModeS& DataMode, const StringS& BuffName, const FloatM2D& SimData)
{
	ReadDataBuffTimeDomain(Pins, Offset, Samples, DataMode, UTL_VOID, BuffName, SimData);
}

//---------- M version with offset/samples/multFactor
void UTL_RF::ReadDataBuffTimeDomain (const PinM& Pin, const UnsignedM& Offset, const UnsignedS& Samples, const RFDataModeS& DataMode, const FloatM &multFactor, const StringS& BuffName, const FloatM1D& SimData)
{
	ReadDataBuffTimeDomain(Pin, Offset, Samples, DataMode, FloatM1D(1,multFactor), BuffName, FloatM2D(SimData));
}

//---------- ML version with offset/samples
void UTL_RF::ReadDataBuffTimeDomain (const PinML& Pins, const UnsignedM& Offset, const UnsignedS& Samples, const RFDataModeS& DataMode, const FloatM1D &multFactor, const StringS& BuffName, const FloatM2D& SimData)
{
	// profiler
	IDRIVER_TRACE();
    UTL_RF_SETUP::RFSetupContext rfc; // Estabish RF context for this stack context.

	// if valid pins
	if (RFSetupManager->SelectPin (Pins, RF_SETUP_MEASURE, true)) {

		// Performs TimeDomain readback to DataBuffer <BuffName>
		RFPropertyManager->WriteProperty(UTL_RF_PR_TIMEDOMAIN_TO_DATABUFF, Pins, UTL_RF_TIMEDOMAIN_DATABUFF_STRUCT(UTL_RF_TIME_DOMAIN_READ_TASK, Offset, Samples, 
                                                                                                                   DataMode, multFactor, BuffName, SimData));
	}
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::ReadFrequencyDomain() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------- M version
void UTL_RF::ReadFrequencyDomain (const PinM& Pin, const RFFrequencyDomainModeS& Mode, const RFDataModeS& DataMode, FloatM1D& Data, const FloatM1D& SimData)
{
	// read data into M2D temporary arrays
	FloatM2D data;
	if (Data.GetSize())
		data.Resize(1, Data.GetSize());
	ReadFrequencyDomain(Pin, Mode, DataMode, data, FloatM2D(SimData));

	// copy M2D data into M1D return array (size it if needed)
  if(Data.GetUnits() != UTL_VOID) data.SetUnits(Data.GetUnits());    
  if (!Data.GetSize())
		Data.Resize(data.GetSize());
	Data = data[0]; 
}

//---------- ML version
void UTL_RF::ReadFrequencyDomain (const PinML& Pins, const RFFrequencyDomainModeS& Mode, const RFDataModeS& DataMode, FloatM2D& Data, const FloatM2D& SimData)
{
	// profiler
	IDRIVER_TRACE();
    UTL_RF_SETUP::RFSetupContext rfc; // Estabish RF context for this stack context.

	// if valid pins
	if (RFSetupManager->SelectPin (Pins, RF_SETUP_MEASURE, true))
	{
		// resize data if needed
		if (!Data.GetSize())
		{
			// get number of pins
			unsigned short num_pins = Pins.GetNumPins();

			// get # samples
			UnsignedM1D samples(num_pins);
			RFPropertyManager->GetProperty(UTL_RF_PR_SAMPLES, Pins, samples);

			// get # loops
			UnsignedM1D loops(num_pins);
			RFPropertyManager->GetProperty(UTL_RF_PR_LOOPS, Pins, loops);

			// get down conversion
			BoolM1D capt_ddc(num_pins), read_ddc(num_pins);
			RFPropertyManager->GetProperty(UTL_RF_PR_DOWN_CONVERSION, Pins, capt_ddc);
			RFPropertyManager->GetProperty(UTL_RF_PR_DOWN_CONVERSION_READ, Pins, read_ddc);

			// get size of largest capture
			unsigned int max_size = 0;
			for (SiteIter i_site = ActiveSites.Begin() ; !i_site.End() ; ++i_site)
				for (int pin_index = 0 ; pin_index < num_pins ; pin_index++)
				{
					bool cplx = capt_ddc[*i_site][pin_index] || read_ddc[*i_site][pin_index];
					bool pwr = (Mode != RF_FFT);
					unsigned int size = (samples[*i_site][pin_index] * (cplx ? 2 : 1) / (pwr ? 2 : 1) + (pwr && !cplx ? 1 : 0)) * loops[*i_site][pin_index];
					if (size > max_size)
						max_size = size;
				}

			// resize data
			Data.Resize(num_pins, max_size);
		}

		// send data request (fft mode, offset and samples and data mode)
		RFPropertyManager->WriteProperty(UTL_RF_PR_FREQUENCY_DOMAIN_READ_DATA, Pins, UTL_RF_FREQUENCY_DOMAIN_STRUCT(UTL_RF_FREQUENCY_DOMAIN_READ_TASK, Mode, DataMode));

		// read back data
		RFPropertyManager->ReadProperty(UTL_RF_PR_FREQUENCY_DOMAIN_READ, Pins, Data, SimData);
	}
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::StartMeasure() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RF::StartMeasure(const PinML& Pins)
{
	// profiler
	IDRIVER_TRACE();
    UTL_RF_SETUP::RFSetupContext rfc; // Estabish RF context for this stack context.

	// if valid pins
	if (RFSetupManager->SelectPin(Pins, RF_SETUP_MEASURE, true))
	{
		// if waveforms prepared
		if (WaveformManager->GetPrepared())
		{
			// resolve trigger connections (if applicable)
			if (!RFSetupManager->GetTriggerResolved())
			{
				while (!TriggerInfoList.empty())
				{
					PinML subsPins = TriggerInfoList.front().SubstitutePins;
					StringS syncRef = TriggerInfoList.front().SyncRef;
					BoolS isSource = TriggerInfoList.front().IsSource;
					DSPTriggerTypeS triggerType = TriggerInfoList.front().TriggerType;
					DSPTriggerEventS triggerEvent = TriggerInfoList.front().TriggerEvent;
					IntM1D syncLines(subsPins.GetNumPins());
					if (isSource ? UTL_GetSyncRefSourceLine(syncRef, subsPins, syncLines) : UTL_GetSyncRefDestinationLine(syncRef, subsPins, syncLines))
						DSPPropertyManager->WriteProperty(UTL_DSP_PR_TRIGGER_CONNECT, subsPins, UTL_DSP_TRIGGER_CONNECT_STRUCT(UTL_DSP_TRIGGER_CONNECT_SYNCBUS_TASK, triggerType, triggerEvent, syncRef, syncLines, 
																																																									 UTL_VOID, UTL_VOID));
					else
					{
						UTL_ErrorValueList errors;
						errors.push_back(UTL_ErrorValueInfo("SyncRef", syncRef));
						errors.push_back(UTL_ErrorValueInfo("RF Pins", TriggerInfoList.front().RFPins));
						errors.push_back(UTL_ErrorValueInfo("Substitute Pins", subsPins));
						errors.push_back(UTL_ErrorValueInfo("Source/Destination Pin", StringS(isSource ? "Source" : "Destination")));
						errors.push_back(UTL_ErrorValueInfo("Trigger Type", triggerType));
						errors.push_back(UTL_ErrorValueInfo("Trigger Event", triggerEvent));
						std::stringstream msg;
						msg << "Failed to find valid sync reference line for the supplied SyncRef and Pins to the RF.StartMeasure() API." << std::endl
						    << "Possible common cause include, missing or invalid SyncReferenceTable context, invalid SyncRef name definition, missing one or more Pins in the SyncRef definition, invalid PinType association for the pins, running out of sync line allocation.";
						UTL_ReportError(UTL_ERR_OBJECT_NOT_FOUND, msg.str().c_str(), NO_SITES, errors, __FILE__, __LINE__);
						return;
					}
					TriggerInfoList.pop_front();
				}
				RFSetupManager->SetTriggerResolved();
			}

			// wait for all posted delays
			UTL_DELAY_MANAGER::GetDelayManager()->WaitForSystem();

			// start measure
			RFPropertyManager->WriteProperty(UTL_RF_PR_MEASURE_START, Pins, 1);

			// clear substitute info from current setup
			TriggerInfoList.clear();
		}
		else
			UTL_ReportError(UTL_ERR_INVALID_SETUP, "Waveform(s) not Prepared", Pins, NO_SITES, UTL_VOID, __FILE__, __LINE__);
	}
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::Wait() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------- M version
BoolM UTL_RF::Wait (const PinM& Pin)
{
  return Wait ((const PinML&) Pin)[0];
}

//---------- M1D version
BoolM1D UTL_RF::Wait (const PinML& Pins)
{
  UTL_MEASURE_WAIT_TIME();
	return RFGetDIG<BoolM1D>(Pins, UTL_DSP_PR_WAIT);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::GetMeasureIFFrequency() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------- M version
FloatM UTL_RF::GetMeasureIFFrequency (const PinM& Pin)
{
  return GetMeasureIFFrequency ((const PinML&) Pin)[0];
}

//---------- ML version
FloatM1D UTL_RF::GetMeasureIFFrequency (const PinML& Pins)
{
  return RFGet<FloatM1D>(Pins, UTL_RF_PR_IF_FREQUENCY);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::GetMeasureBin() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------- M version
UnsignedM UTL_RF::GetMeasureBin (const PinM& Pin)
{
  return GetMeasureBin ((const PinML&) Pin)[0];
}

//---------- ML version
UnsignedM1D UTL_RF::GetMeasureBin (const PinML& Pins)
{
  return RFGet<UnsignedM1D>(Pins, UTL_RF_PR_BIN);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::SetMeasureLOFrequency() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------- M version
void UTL_RF::SetMeasureLOFrequency (const PinML& Pins, const FloatM& Frequency, const FloatM& Offset)
{
  int pins = Pins.GetNumPins();
  SetMeasureLOFrequency (Pins, FloatM1D(pins, Frequency), FloatM1D(pins, Offset));
}

//---------- M1D version
void UTL_RF::SetMeasureLOFrequency (const PinML& Pins, const FloatM1D& Frequency, const FloatM1D& Offset)
{
  // profile
  IDRIVER_TRACE();
  UTL_RF_SETUP::RFSetupContext rfc; // Estabish RF context for this stack context.

  // set LO frequency
  RFPropertyManager->WriteProperty (UTL_RF_PR_MEASURE_LO_FREQUENCY, Pins, 
		  UTL_RF_MEASURE_LO_FREQUENCY_STRUCT (UTL_RF_MEASURE_LO_FREQUENCY_TASK, Frequency, Offset));
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::GetMeasureLOFrequency() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------- M version
FloatM UTL_RF::GetMeasureLOFrequency (const PinM& Pin)
{
  return GetMeasureLOFrequency ((const PinML&) Pin)[0];
}

//---------- ML version
FloatM1D UTL_RF::GetMeasureLOFrequency (const PinML& Pins)
{
  return RFGet<FloatM1D>(Pins, UTL_RF_PR_LO_FREQUENCY);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::SetMeasureLevelOffset() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------- M version
void UTL_RF::SetMeasureLevelOffset (const PinML& Pins, const FloatM& Offset)
{
  SetMeasureLevelOffset (Pins, FloatM1D(Pins.GetNumPins(), Offset));
}

//---------- M1D version
void UTL_RF::SetMeasureLevelOffset (const PinML& Pins, const FloatM1D& Offset)
{
  // profiler
  IDRIVER_TRACE();
  UTL_RF_SETUP::RFSetupContext rfc; // Estabish RF context for this stack context.

  // sets the measure level offset
  RFPropertyManager->WriteProperty (UTL_RF_PR_MEASURE_LEVEL_OFFSET, Pins, Offset);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::GetMeasureLevelOffset() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------- M version
FloatM UTL_RF::GetMeasureLevelOffset (const PinM& Pin)
{
  return GetMeasureLevelOffset ((const PinML&) Pin)[0];
}

//---------- ML version
FloatM1D UTL_RF::GetMeasureLevelOffset (const PinML& Pins)
{
  return RFGet<FloatM1D>(Pins, UTL_RF_PR_MEASURE_LEVEL_OFFSET);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::SetMeasureGain() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------- M version
void UTL_RF::SetMeasureGain (const PinML& Pins, const FloatM& RFGain, const FloatM& IFGain)
{
  int pins = Pins.GetNumPins();
  SetMeasureGain (Pins, FloatM1D(pins, RFGain), FloatM1D(pins, IFGain));
}

//---------- M1D version
void UTL_RF::SetMeasureGain (const PinML& Pins, const FloatM1D& RFGain, const FloatM1D& IFGain)
{
  // profiler
  IDRIVER_TRACE();
  UTL_RF_SETUP::RFSetupContext rfc; // Estabish RF context for this stack context.

  // sets measure RF and IF gains
  RFPropertyManager->WriteProperty (UTL_RF_PR_MEASURE_GAIN, Pins, UTL_RF_MEASURE_GAIN_STRUCT (UTL_RF_MEASURE_GAIN_TASK, RFGain, IFGain));
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::GetMeasureRFGain() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------- M version
FloatM UTL_RF::GetMeasureRFGain (const PinM& Pin)
{
  return GetMeasureRFGain ((const PinML&) Pin)[0];
}

//---------- ML version
FloatM1D UTL_RF::GetMeasureRFGain (const PinML& Pins)
{
  return RFGet<FloatM1D>(Pins, UTL_RF_PR_RF_GAIN);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::GetMeasureIFGain() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------- M version
FloatM UTL_RF::GetMeasureIFGain (const PinM& Pin)
{
  return GetMeasureIFGain ((const PinML&) Pin)[0];
}

//---------- ML version
FloatM1D UTL_RF::GetMeasureIFGain (const PinML& Pins)
{
  return RFGet<FloatM1D>(Pins, UTL_RF_PR_IF_GAIN);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::SetInvalidMeasureValue() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------- M version
void UTL_RF::SetInvalidMeasureValue (const PinML& Pins, const FloatM& Value)
{
  SetInvalidMeasureValue (Pins, FloatM1D(Pins.GetNumPins(), Value));
}

//---------- M1D version
void UTL_RF::SetInvalidMeasureValue (const PinML& Pins, const FloatM1D& Value)
{
  // profiler
  IDRIVER_TRACE();
  UTL_RF_SETUP::RFGetContext rfc; // Estabish RFGetContext for get operation regardless of RF/RFV2 setup.

  // if valid pins, sets the invalid measure value
  RFPropertyManager->WriteProperty (UTL_RF_PR_INVALID_MEASURE_VALUE, Pins, Value);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::GetInvalidMeasureValue() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------- M version
FloatM UTL_RF::GetInvalidMeasureValue (const PinM& Pin)
{
  return GetInvalidMeasureValue ((const PinML&) Pin)[0];
}

//---------- M1D version
FloatM1D UTL_RF::GetInvalidMeasureValue (const PinML& Pins)
{
  return RFGet<FloatM1D>(Pins, UTL_RF_PR_INVALID_MEASURE_VALUE);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::SetTimeout() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RF::SetTimeout (const FloatS& Timeout)
{
  // profiler
  IDRIVER_TRACE();
  UTL_RF_SETUP::RFSetupContext rfc; // Estabish RF context for this stack context.

  // set timeout
  DSPPropertyManager->WriteProperty(UTL_DSP_PR_TIMEOUT, Timeout);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::GetTimeout() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
FloatS UTL_RF::GetTimeout ()
{
  // profiler
  IDRIVER_TRACE();
  UTL_RF_SETUP::RFGetContext rfc; // Estabish RFGetContext for get operation regardless of RF/RFV2 setup.

  // gets back the capture timeout in s
  FloatS timeout;
  DSPPropertyManager->GetProperty (UTL_DSP_PR_TIMEOUT, timeout);
  return timeout;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::ReadDigitizerOverrangeFlag()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------- M version
void UTL_RF::ReadDigitizerOverrangeFlag(const PinM& Pin, BoolM& Data, const BoolM& SimData)
{
  // read into temporary array
	BoolM1D data(1);
	ReadDigitizerOverrangeFlag(Pin, data, BoolM1D(1, SimData));

	// copy temporary data to return variable
	Data = data[0];
}

//---------- M1D version
void UTL_RF::ReadDigitizerOverrangeFlag(const PinML& Pins, BoolM1D& Data, const BoolM1D& SimData)
{
	// profiler
	IDRIVER_TRACE();
    UTL_RF_SETUP::RFGetContext rfc; // Estabish RFGetContext for get operation regardless of RF/RFV2 setup.

    // select pin
    if (RFSetupManager->SelectPin (Pins, RF_SETUP_MEASURE, true))
    {
		// FIXME later change to use built feature for properties to handle SimData. It will have to change for both RF and DSP s
		if ((using_sim) && (SimData != UTL_VOID))
			Data = SimData;

		// no sim
		else
		{
			// resize data if needed
			if (Data.GetSize() == 0)
				Data.Resize(Pins.GetNumPins());

			// calls dsp driver to read back the over range flag
			DSPPropertyManager->GetProperty(UTL_DSP_PR_OVERRANGE_FLAG, RFSetupManager->GetDIGPins(), Data);
		}
	}
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::ReadDigitizerTriggerSkew()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------- M version
void UTL_RF::ReadDigitizerTriggerSkew(const PinM& Pin, UnsignedM& Data, const UnsignedM& SimData)
{
  // read into temporary array
	UnsignedM1D data(1);
	ReadDigitizerTriggerSkew(Pin, data, UnsignedM1D(1, SimData));

	// copy temporary data to return variable
	Data = data[0];
}

//---------- M1D version
void UTL_RF::ReadDigitizerTriggerSkew(const PinML& Pins, UnsignedM1D& Data, const UnsignedM1D& SimData)
{
  // profiler
  IDRIVER_TRACE();
  UTL_RF_SETUP::RFGetContext rfc; // Estabish RFGetContext for get operation regardless of RF/RFV2 setup.

    // select pin
    if (RFSetupManager->SelectPin (Pins, RF_SETUP_MEASURE, true))
    {
		// FIXME later change to use built feature for properties to handle SimData. It will have to change for both RF and DSP s
		if ((using_sim) && (SimData != UTL_VOID))
			Data = SimData;

		// no sim
		else
		{
			// resize data if needed
			if (Data.GetSize() == 0)
				Data.Resize(Pins.GetNumPins());

			// calls dsp driver to read back the over range flag
			DSPPropertyManager->GetProperty(UTL_DSP_PR_TRIGGER_SKEW, RFSetupManager->GetDIGPins(), Data);
		}
	}
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::SetReadbackParameters()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RF::SetReadbackParameters (const PinML& Pins, const UnsignedS& DecimationRatio, const FloatS& Carrier, const RFFrequencyTypeS& FrequencyType, const FloatS& Frequency, 
																		const UnsignedS& UndersamplingFactor, const UnsignedS& ResequenceModulo)
{
	IDRIVER_TRACE();
    UTL_RF_SETUP::RFSetupContext rfc; // Estabish RF context for this stack context.
	if (RFSetupManager->SelectPin (Pins, RF_SETUP_MEASURE, true))
		RFPropertyManager->WriteProperty (UTL_RF_PR_READ_SETUP, Pins, UTL_RF_READ_SETUP_STRUCT (DecimationRatio, Carrier, FrequencyType, Frequency, UndersamplingFactor, ResequenceModulo));
}


//#####################################################################################################################################################################################################
// MISCELLANEOUS
//#####################################################################################################################################################################################################
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::Initialize() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RF::Initialize (const RFInitializeS initialize)
{
  // profiler
  IDRIVER_TRACE();
  UTL_RF_SETUP::RFSetupContext rfc; // Estabish RF context for this stack context.

  // initialize 
  RFPropertyManager->WriteProperty (UTL_RF_PR_INITIALIZE, (int)initialize); 

  // clear all TriggerInfo if any
  TriggerInfoList.clear();

  if (RFWaveformManager->IsActive()) {
    // Initialize does not delete defined Waveforms/Sequences, thus WaveformHWSetting (filled in at Define*) is also not cleared
    // Initialize unselect all Waveforms/Sequences and clear all prepared information
    RFWaveformManager->UnselectAll();
    RFWaveformManager->ClearPinsToPrepare();
    RFWaveformManager->SetPrepared(false);
  }
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::Terminate() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RF::Terminate (const PinML& Pins)
{
  // profiler
  IDRIVER_TRACE();
  UTL_RF_SETUP::RFSetupContext rfc; // Estabish RF context for this stack context.

  // if valid pins, terminate ports
  RFPropertyManager->WriteProperty (UTL_RF_PR_TERMINATION, Pins, 1);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::SetQuietMode() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RF::SetQuietMode (const BoolS& Mode)
{
  // profiler
  IDRIVER_TRACE();
  UTL_RF_SETUP::RFGetContext rfc; // Estabish RFGetContext for get operation regardless of RF/RFV2 setup.

  // sets rf system in quiet mode
  RFPropertyManager->WriteProperty (UTL_RF_PR_QUIET_MODE, Mode);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::GetQuietMode() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
BoolS UTL_RF::GetQuietMode ()
{
  // profiler
  IDRIVER_TRACE();
  UTL_RF_SETUP::RFGetContext rfc; // Estabish RFGetContext for get operation regardless of RF/RFV2 setup.

  // return quiet mode state
  BoolS mode;
  RFPropertyManager->GetProperty (UTL_RF_PR_QUIET_MODE, mode);
  return mode;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::SetPathMode() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RF::SetPathMode (const PinML& Pins, const RFPathModeS& PathMode)
{
  // profiler
  IDRIVER_TRACE();
  UTL_RF_SETUP::RFSetupContext rfc; // Estabish RF context for this stack context.

  // sets path mode
  RFPropertyManager->WriteProperty (UTL_RF_PR_PATH_MODE, Pins, RFPathModeM1D(Pins.GetNumPins(), RFPathModeM(PathMode)));
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::GetPathMode() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------- M version
RFPathModeM UTL_RF::GetPathMode (const PinM& Pin)
{
  return GetPathMode((const PinML&)Pin)[0];
}

//---------- M1D version
RFPathModeM1D UTL_RF::GetPathMode (const PinML& Pins)
{
  UTL_RF_SETUP::RFGetContext rfc; // Estabish RFGetContext for get operation regardless of RF/RFV2 setup.
  return RFGet<RFPathModeM1D>(Pins, UTL_RF_PR_PATH_MODE);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::ConnectTrigger() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

//---------- Helper to check for valid SyncRef pins
bool ValidSyncRefPins(const StringS& SyncRef, const PinML& Pins, bool isSource)
{
    UTLSyncReferenceSupport syncRefSupport(UTLSyncReferenceSupport::GetCurrentSyncReferenceId());
    PinML syncRefPins = (isSource ? syncRefSupport.GetSourcePins(SyncRef) : syncRefSupport.GetDestinationPins(SyncRef));
    if (Pins <= syncRefPins)
        return true;

    UTL_ErrorValueList errors;
    errors.push_back(UTL_ErrorValueInfo("SyncRef", SyncRef));
    errors.push_back(UTL_ErrorValueInfo(StringS(isSource ? "SyncRef Source Pin" : "SyncRef Destination Pins"), syncRefPins));
    errors.push_back(UTL_ErrorValueInfo("ConnectTrigger Pins", Pins));
    std::stringstream msg;
    msg << "Failed to find valid sync reference line for the supplied SyncRef and Pins to the RF.ConnectTrigger() API." << std::endl
	<< "Possible common cause include, missing or invalid SyncReferenceTable context, invalid SyncRef name definition, missing one or more Pins in the SyncRef definition, invalid PinType association for the pins, running out of sync line allocation.";
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg.str().c_str(), NO_SITES, errors, __FILE__, __LINE__);
    
    return false;
}

//---------- version without modulation
void UTL_RF::ConnectTrigger (const PinML& Pins, const DSPTriggerTypeS& TriggerType, const StringS& SyncRef, const DSPTriggerEventS& TriggerEvent, const RFToneS& Tone)
{
    ConnectTrigger(Pins, TriggerType, SyncRef, TriggerEvent, RF_MODULATION_I_Q, Tone);
}

//---------- version without Trigger Event (For SWGHSB)
void UTL_RF::ConnectTrigger (const PinML& Pins, const DSPTriggerTypeS& TriggerType, const StringS& SyncRef, const RFModulationModeS& ModulationMode, const RFToneS& Tone)
{
    ConnectTrigger(Pins, TriggerType, SyncRef, DSP_TRIGGER_RISING, ModulationMode, Tone);
}

//---------- version without Trigger Event (For SWGHSB)
void UTL_RF::ConnectTrigger (const PinML& Pins, const DSPTriggerTypeS& TriggerType, const StringS& SyncRef, const DSPTriggerEventS& TriggerEvent, const RFModulationModeS& ModulationMode, 
														 const RFToneS& Tone)
{
    // profiler
    IDRIVER_TRACE();
    UTL_RF_SETUP::RFSetupContext rfc; // Estabish RF context for this stack context.

    if (RFSetupManager->SelectPin(Pins, RF_SETUP_SOURCE, true))
    {
        BoolS source = ((TriggerType == DSP_TRIGGER_MARKER_1) || (TriggerType == DSP_TRIGGER_MARKER_2));
        if(!ValidSyncRefPins(SyncRef, Pins, source))
            return;
        PinML dsp_pins = (source ? RFSetupManager->GetAWGPins(ModulationMode, Tone)[0] : RFSetupManager->GetAWGPins(ModulationMode, Tone));
       
        
        TriggerInfoList.push_back(TriggerInfo(Pins, dsp_pins, SyncRef, source, TriggerType, TriggerEvent, true));
				RFSetupManager->SetTriggerResolved(false);
		 
    }
}

//---------- version without , Modulation, and Tone (For DIGHSB)
void UTL_RF::ConnectTrigger (const PinML& Pins, const DSPTriggerTypeS& TriggerType, const StringS& SyncRef, const DSPTriggerEventS& TriggerEvent)
{
    // profiler
    IDRIVER_TRACE();
    UTL_RF_SETUP::RFSetupContext rfc; // Estabish RF context for this stack context.

    if (RFSetupManager->SelectPin(Pins, RF_SETUP_MEASURE, true))
    {
        if(!ValidSyncRefPins(SyncRef, Pins, false))
            return;
        for (int pin_index = 0 ; pin_index < Pins.GetNumPins() ; pin_index++) {  
            TriggerInfoList.push_back(TriggerInfo(Pins[pin_index], RFSetupManager->GetDIGPins()[pin_index], SyncRef, false, TriggerType, TriggerEvent, false)); 
			  	  RFSetupManager->SetTriggerResolved(false);
        
        }
    }
}

//---------- version for Nighthawk
void UTL_RF::ConnectTrigger (const PinML& Pins, const DSPTriggerTypeS& TriggerType,  const DSPTriggerEventS& TriggerEvent)
{
  // profiler
  IDRIVER_TRACE();
  UTL_RF_SETUP::RFSetupContext rfc; // Estabish RF context for this stack context.

  if (RFSetupManager->SelectPin(Pins, RF_SETUP_MEASURE, true))
    {        
      PinML digPins = RFSetupManager->GetDIGPins();
      DSPPropertyManager->WriteProperty(UTL_DSP_PR_TRIGGER_CONNECT, 
					digPins, 
					UTL_DSP_TRIGGER_CONNECT_STRUCT(UTL_DSP_TRIGGER_CONNECT_INTERNAL_TASK, 
								       TriggerType, 
								       TriggerEvent,
								       true));
    }
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::ConnectDUTTrigger() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RF::ConnectDUTTrigger (const PinML& Pins, const DSPTriggerTypeS& TriggerType,  const DSPTriggerEventS& TriggerEvent)
{
  // profiler
  IDRIVER_TRACE();
  UTL_RF_SETUP::RFSetupContext rfc; // Estabish RF context for this stack context.
  if (RFSetupManager->SelectPin(Pins, RF_SETUP_MEASURE, true))
    {
      PinML digPins = RFSetupManager->GetDIGPins();
      DSPPropertyManager->WriteProperty(UTL_DSP_PR_TRIGGER_CONNECT, 
					digPins, 
					UTL_DSP_TRIGGER_CONNECT_STRUCT(UTL_DSP_TRIGGER_CONNECT_DUT_TASK,
								       TriggerType, 
								       TriggerEvent,
								       true));
    }
}



//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::ConnectDUTTrigger() for AWG pins
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

void UTL_RF::ConnectDUTTrigger (const PinML& Pins, const DSPTriggerTypeS& TriggerType,  const DSPTriggerEventS& TriggerEvent, const RFModulationModeS& mode, const RFToneS& tone)
{
  // profiler
  IDRIVER_TRACE();
  UTL_RF_SETUP::RFSetupContext rfc; // Estabish RF context for this stack context.
  if (RFSetupManager->SelectPin(Pins, RF_SETUP_SOURCE, true))
    {
      PinML awg_pins = RFSetupManager->GetAWGPins(mode, tone);
      DSPPropertyManager->WriteProperty(UTL_DSP_PR_TRIGGER_CONNECT, 
					awg_pins, 
					UTL_DSP_TRIGGER_CONNECT_STRUCT(UTL_DSP_TRIGGER_CONNECT_DUT_TASK,
								       TriggerType, 
								       TriggerEvent,
								       true));
    }
}



//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::SetEnvelopeTriggerLevel() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RF::SetEnvelopeTriggerLevel(const PinML& Pins, const FloatM& ThresholdLevelInDbm, const FloatS& EnvelopeFilterParam, const DSPTriggerEventS& Event, const BoolS& FilterTypeFrequency)
{
    // profiler
    IDRIVER_TRACE();
    UTL_RF_SETUP::RFSetupContext rfc; // Estabish RF context for this stack context.
    if (RFSetupManager->SelectPin(Pins, RF_SETUP_MEASURE, true))
    {
        FloatM1D rfCalFactors = RFGet<FloatM1D>(Pins, UTL_RF_PR_RF_CALFACTOR); 
         
        PinML digPins = RFSetupManager->GetDIGPins();
	    DSPPropertyManager->WriteProperty(UTL_DSP_PR_TRIGGER_CONNECT, digPins, 
					  UTL_DSP_TRIGGER_CONNECT_STRUCT(UTL_DSP_TRIGGER_ENVELOPE_THRESHOLD_TASK, Event, 
									 ThresholdLevelInDbm, EnvelopeFilterParam, rfCalFactors[0], 
									 FilterTypeFrequency, true));
    }
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::DisconnectTrigger() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RF::DisconnectTrigger (const PinML& RFPins, const DSPTriggerTypeS& TriggerType, const RFModulationModeS& ModulationMode, const RFToneS& Tone)
{
    // profiler
    IDRIVER_TRACE();
    UTL_RF_SETUP::RFSetupContext rfc; // Estabish RF context for this stack context.

    // if valid pins
    if (RFSetupManager->SelectPin (RFPins, RF_SETUP_SOURCE, true))
    {
        // get associated hsb pins
        PinML awgPins = RFSetupManager->GetAWGPins(ModulationMode, Tone);

	DSPPropertyManager->WriteProperty(UTL_DSP_PR_TRIGGER_CONNECT, 
					  awgPins, 
					  UTL_DSP_TRIGGER_CONNECT_STRUCT(UTL_DSP_TRIGGER_DISCONNECT_TASK, 
									 TriggerType, 
									 UTL_VOID,
									 UTL_VOID, 
									 UTL_VOID, 
									 UTL_VOID, 
									 UTL_VOID));

	// RFPins and isSource are suffice to uniquely id triggers
        BoolS isSource = ((TriggerType == DSP_TRIGGER_MARKER_1) || (TriggerType == DSP_TRIGGER_MARKER_2)) ? true : false;
        TriggerInfoList.remove(TriggerInfo(RFPins, awgPins, StringS(UTL_VOID), isSource, TriggerType, DSPTriggerEventS(UTL_VOID), true));   
        
    }
}

void UTL_RF::DisconnectTrigger (const PinML& RFPins, const DSPTriggerTypeS& TriggerType)
{
    // profiler
    IDRIVER_TRACE();
    UTL_RF_SETUP::RFSetupContext rfc; // Estabish RF context for this stack context.

    // if valid pins
    if (RFSetupManager->SelectPin (RFPins, RF_SETUP_MEASURE, true))
    {
        // get associated hsb pins
        PinML digPins = RFSetupManager->GetDIGPins();

	DSPPropertyManager->WriteProperty(UTL_DSP_PR_TRIGGER_CONNECT, 
					  digPins, 
					  UTL_DSP_TRIGGER_CONNECT_STRUCT(UTL_DSP_TRIGGER_DISCONNECT_TASK, 
									 TriggerType, 
									 UTL_VOID,
									 UTL_VOID, 
									 UTL_VOID, 
									 UTL_VOID, 
									 UTL_VOID));

	// RFPins and isSource are suffice to uniquely id triggers   
	TriggerInfoList.remove(TriggerInfo(RFPins, digPins, StringS(UTL_VOID), false, TriggerType, DSPTriggerEventS(UTL_VOID), false));   
    
    }
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::SetTriggerDelay() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RF::SetTriggerDelay(const PinML& RFPins, const FloatS& Delay)
{
    IDRIVER_TRACE();
    UTL_RF_SETUP::RFSetupContext rfc; // Estabish RF context for this stack context.

    // if valid pins
    if (RFSetupManager->SelectPin (RFPins, RF_SETUP_MEASURE, true))
    {
        // get associated hsb pins
        PinML digPins = RFSetupManager->GetDIGPins();

        FloatM1D delay(digPins.GetNumPins(), FloatM(Delay));
        
        DSPPropertyManager->WriteProperty(UTL_DSP_PR_TRIGGER_DELAY, digPins, delay);
    }
}

void UTL_RF::SetTriggerDelay(const PinML& RFPins, const DSPTriggerTypeS& TriggerType, const FloatM& Delay)
{
    IDRIVER_TRACE();
    UTL_RF_SETUP::RFSetupContext rfc; // Estabish RF context for this stack context.
    // if valid pins
    if (RFSetupManager->SelectPin (RFPins, RF_SETUP_MEASURE, true))
    {
        // get associated hsb pins
        PinML digPins = RFSetupManager->GetDIGPins();

        FloatM1D delay(digPins.GetNumPins(), Delay);
        DSPPropertyManager->WriteProperty(UTL_DSP_PR_TRIGGER_TIME_OFFSET, digPins, 
                  UTL_DSP_TRIGGER_TIME_OFFSET_STRUCT(UTL_DSP_SET_TRIGGER_TIME_OFFSET_TASK, TriggerType, delay));
    }
}

void UTL_RF::SetTriggerDelay(const PinML& RFPins, const DSPTriggerTypeS& TriggerType, const FloatM1D& Delay)
{
    IDRIVER_TRACE();
    UTL_RF_SETUP::RFSetupContext rfc; // Estabish RF context for this stack context.

    // if valid pins
    if (RFSetupManager->SelectPin (RFPins, RF_SETUP_MEASURE, true))
    {
        // get associated hsb pins
        PinML digPins = RFSetupManager->GetDIGPins();
        DSPPropertyManager->WriteProperty(UTL_DSP_PR_TRIGGER_TIME_OFFSET, digPins, 
                  UTL_DSP_TRIGGER_TIME_OFFSET_STRUCT(UTL_DSP_SET_TRIGGER_TIME_OFFSET_TASK, TriggerType, Delay));
    }
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::GetTriggerDelay() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
FloatM UTL_RF::GetTriggerDelay(const PinM& RFPin)
{
    return GetTriggerDelay((const PinML) RFPin)[0];
}

FloatM1D UTL_RF::GetTriggerDelay(const PinML& RFPins)
{
    IDRIVER_TRACE();
    UTL_RF_SETUP::RFGetContext rfc; // Estabish RFGetContext for get operation regardless of RF/RFV2 setup.

    // if valid pins
    if (RFSetupManager->SelectPin (RFPins, RF_SETUP_MEASURE, true))
    {
        // get associated dig pins
        PinML digPins = RFSetupManager->GetDIGPins();

        FloatM1D delay(digPins.GetNumPins());
        
        DSPPropertyManager->GetProperty(UTL_DSP_PR_TRIGGER_DELAY, digPins, delay);
        return delay;
    }
    
    return UTL_VOID;
}

FloatM UTL_RF::GetTriggerDelay(const PinM& RFPin, const DSPTriggerTypeS& TriggerType)
{
    return GetTriggerDelay((const PinML) RFPin, TriggerType)[0];
}

FloatM1D UTL_RF::GetTriggerDelay(const PinML& RFPins, const DSPTriggerTypeS& TriggerType)
{
    IDRIVER_TRACE();
    UTL_RF_SETUP::RFGetContext rfc; // Estabish RFGetContext for get operation regardless of RF/RFV2 setup.

    // if valid pins
    if (RFSetupManager->SelectPin (RFPins, RF_SETUP_MEASURE, true))
    {
        // get associated hsb pins
        PinML digPins = RFSetupManager->GetDIGPins();

        FloatM1D delay(digPins.GetNumPins());
        
	    DSPPropertyManager->WriteProperty(UTL_DSP_PR_TRIGGER_TIME_OFFSET, digPins, 
		    UTL_DSP_TRIGGER_TIME_OFFSET_STRUCT(UTL_DSP_GET_TRIGGER_TIME_OFFSET_TASK, TriggerType, delay));
        return delay;
    }
    
    return UTL_VOID;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::ConnectIFOutput() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RF::ConnectIFOutput (const PinML& Pins, const RFIFOutputS& Output)
{
  // profiler
  IDRIVER_TRACE();
  UTL_RF_SETUP::RFSetupContext rfc; // Estabish RF context for this stack context.

  // connect if output
    RFPropertyManager->WriteProperty (UTL_RF_PR_IF_OUTPUT_SETUP, Pins, UTL_RF_CONNECT_IF_OUTPUT_STRUCT(UTL_RF_CONNECT_TASK, Output));
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::DisconnectIFOutput() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RF::DisconnectIFOutput (const PinML& Pins)
{
  // profiler
  IDRIVER_TRACE();
  UTL_RF_SETUP::RFSetupContext rfc; // Estabish RF context for this stack context.

  // disconnect if output
    RFPropertyManager->WriteProperty (UTL_RF_PR_IF_OUTPUT_SETUP, Pins, UTL_RF_CONNECT_IF_OUTPUT_STRUCT(UTL_RF_DISCONNECT_TASK, RF_IF_TO_ANALOG_MONITOR));
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::GetIFOutputConnectState() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
ConnectStateM UTL_RF::GetIFOutputConnectState (const PinM& Pin)
{
  return GetIFOutputConnectState((const PinML&)Pin)[0];
}

ConnectStateM1D UTL_RF::GetIFOutputConnectState (const PinML& Pins)
{
  // profiler
  IDRIVER_TRACE();
  UTL_RF_SETUP::RFGetContext rfc; // Estabish RFGetContext for get operation regardless of RF/RFV2 setup.

  return RFGet<ConnectStateM1D>(Pins, UTL_RF_PR_IF_OUTPUT);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::ConnectLogAmp() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RF::ConnectLogAmp (const PinML& Pins )
{
  // profiler
  IDRIVER_TRACE();
  UTL_RF_SETUP::RFSetupContext rfc; // Estabish RF context for this stack context.

  // connect if output
    RFPropertyManager->WriteProperty (UTL_RF_PR_LOG_AMP_SETUP, Pins, UTL_RF_CONNECT_LOG_AMP_STRUCT(UTL_RF_CONNECT_TASK));
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::DisconnectLogAmp() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RF::DisconnectLogAmp (const PinML& Pins)
{
  // profiler
  IDRIVER_TRACE();
  UTL_RF_SETUP::RFSetupContext rfc; // Estabish RF context for this stack context.

  // disconnect if output
    RFPropertyManager->WriteProperty (UTL_RF_PR_LOG_AMP_SETUP, Pins, UTL_RF_CONNECT_LOG_AMP_STRUCT(UTL_RF_DISCONNECT_TASK));
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::GetLogAmpConnectState() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
ConnectStateM UTL_RF::GetLogAmpConnectState (const PinM& Pin)
{
  return GetLogAmpConnectState((const PinML&)Pin)[0];
}

ConnectStateM1D UTL_RF::GetLogAmpConnectState (const PinML& Pins)
{
  // profiler
  IDRIVER_TRACE();
  UTL_RF_SETUP::RFSetupContext rfc; // Estabish RF context for this stack context.

  return RFGet<ConnectStateM1D>(Pins, UTL_RF_PR_LOG_AMP);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::GetDSPLoopbackPins() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
StringS1D GetHardwareType(const IntS& Slot, BoolS& SlotValid)
{
	SlotValid = false;
	StringS1D hardwareInfo;
	UTL_RESOURCE_MANAGER* pRM = UTL_RESOURCE_MANAGER::instance();
	int numResourceTypes = pRM->GetDescriptorNum();
	int numHwTypesFound = 0;
	for (int idx = 0; idx < numResourceTypes; idx++)
	{
		UTL_RESOURCE_DESCRIPTOR* pRD = pRM->GetDescriptorByIndex(idx);
		int numInstances = pRD->GetResourceNum();
		if ((strcmp(pRD->GetResourceTypeName(), "DIGHB") == 0) || (strcmp(pRD->GetResourceTypeName(), "DIGHSB") == 0))
			for (int instance = 0, resource = pRD->GetFirstResource(); instance < numInstances; instance++, resource++)
			{
				int slot, channel;
				pRD->GetSlotAndChannel(resource, slot, channel);
				if (Slot == slot)
				{
					const char* hwTypeName = pRM->GetHardwareTypeName(pRM->GetHardwareType(resource));
					bool dup = false;
					for (int search = 0; search < hardwareInfo.GetSize(); search++)
						if (hardwareInfo[search] == hwTypeName)
							dup = true;
					if (!dup)
					{
						hardwareInfo.Resize(++numHwTypesFound);
						hardwareInfo[numHwTypesFound - 1] = hwTypeName;
						SlotValid = true;
					}
					break;
				}
			}
	}
	return hardwareInfo;
}

void UTL_RF::GetDSPLoopbackPins (const PinM& Pin, const RFModulationModeS& ModulationMode, const RFToneS& Tone, PinM& AWGPin, PinM& DIGPin)
{
  PinML	locAWGPin;
  PinML	locDIGPin;

  GetDSPLoopbackPins((const PinML&)Pin, ModulationMode, Tone, locAWGPin, locDIGPin );

  AWGPin = locAWGPin[ 0 ];
  DIGPin = locDIGPin[ 0 ];
}

PinML 	locAWGPins[ 2 ][ 2 ];
PinML 	locDIGPins[ 2 ][ 2 ];

void UTL_RF::GetDSPLoopbackPins (const PinML& RFPins, const RFModulationModeS& ModulationMode, const RFToneS& Tone, PinML& AWGPins, PinML& DIGPins)
{
#if 0
	//	resource manager pointer
	UTL_RESOURCE_MANAGER	*pRM = UTL_RESOURCE_MANAGER::instance();
#endif

	AWGPins = UTL_VOID;
	DIGPins = UTL_VOID;

	if ( rfConnMap == NULL )
	{
		UTL_ReportError(UTL_ERR_OBJECT_NOT_FOUND, "in unison_config, map not found", UTL_VOID, NO_SITES, StringS( "RF connection map" ), __FILE__, __LINE__);
		return;
	}

	if ( RF_TONE_BOTH == Tone )
	{
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "RF_TONE_BOTH is invalid - only RF_TONE_1 or RF_TONE_2 is supported", 
				UTL_VOID, NO_SITES, "Invalid Tone", Tone, __FILE__, __LINE__);
		return;
	}
	else if ( (RF_TONE_1 != Tone) && (RF_TONE_2 != Tone) )
	{
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Only RF_TONE_1 or RF_TONE_2 is supported", 
				UTL_VOID, NO_SITES, "Invalid Tone", Tone, __FILE__, __LINE__);
		return;
	}

	if ( RF_MODULATION_I_Q == ModulationMode )
	{
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "RF_MODULATION_I_Q is invalid - only RF_MODULATION_I or RF_MODULATION_Q is supported", 
				UTL_VOID, NO_SITES, "Invalid ModulationMode", ModulationMode, __FILE__, __LINE__);
		return;
	}
	else if ( (RF_MODULATION_I != ModulationMode) && (RF_MODULATION_Q != ModulationMode) )
	{
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Only RF_MODULATION_I or RF_MODULATION_Q is supported", 
				UTL_VOID, NO_SITES, "Invalid ModulationMode", ModulationMode, __FILE__, __LINE__);
		return;
	}

	//	Free up pins if used before since there is a limited number of dynamic pins available.
	//	This likely just creates the same pins over again anyway but will limit the number of 
	//	dynamic pins that are used.
	//	
	//
	unsigned short	n_pins 	= locAWGPins[ Tone ][ ModulationMode ].GetNumPins();
	for ( unsigned short index = 0 ; index < n_pins ; index++ )
	{
		if ( UTL_IsDynamicPin( locAWGPins[ Tone ][ ModulationMode ][ index ] ) )
		{
			UTL_DeallocDynamicPin( locAWGPins[ Tone ][ ModulationMode ][ index ] );
		}
	}
	locAWGPins[ Tone ][ ModulationMode ].Erase();

	n_pins 	= locDIGPins[ Tone ][ ModulationMode ].GetNumPins();
	for ( unsigned short index = 0 ; index < n_pins ; index++ )
	{
		if ( UTL_IsDynamicPin( locDIGPins[ Tone ][ ModulationMode ][ index ] ) )
		{
			UTL_DeallocDynamicPin( locDIGPins[ Tone ][ ModulationMode ][ index ] );
		}
	}
	locDIGPins[ Tone ][ ModulationMode ].Erase();

	int	resNum			= 0;
	int numActiveSites	= 0;
	UTL_SiteInfo::GetActiveSites( numActiveSites );
	for (unsigned short pin_index = 0; pin_index < RFPins.GetNumPins() ; pin_index++)
	{
		utl_IPinML  	utl_pin = UTL_GetInternalPinML( RFPins[ pin_index ] );
		utl_IPinMLIter 	ipin;

		vector <int> awgResources;
		vector <int> digResources;

		awgResources.push_back( -1 );
		digResources.push_back( -1 );
		for ( ipin = utl_pin.Begin(); !ipin.End(); ipin++, resNum++ )
		{
			int	instance =  (*ipin).GetInstance();

			int		AWGResource = -1;
			int		DIGResource = -1;
			bool	user_coax 	= false;
			if ( RF_TONE_1 == Tone ) {
				RF_GENERATOR	rfGen = ( (instance % 2) == 0) ? RF_GENERATOR_1 : RF_GENERATOR_2;
				if ( RF_MODULATION_I == ModulationMode ) {
					user_coax 	= false;
					AWGResource = rfConnMap->GetAWGConnectionResource		 ( rfGen, false, user_coax );
					DIGResource = rfConnMap->GetAWGLoopbackConnectionResource( rfGen, false );
				}
				else if ( RF_MODULATION_Q == ModulationMode ) {
					user_coax 	= true;
					AWGResource = rfConnMap->GetAWGConnectionResource		 ( rfGen, true, user_coax );
					DIGResource = rfConnMap->GetAWGLoopbackConnectionResource( rfGen, true );
				}
			}
			else if ( RF_TONE_2 == Tone ) {
				RF_GENERATOR	rfGen = ( (instance % 2) == 0) ? RF_GENERATOR_3 : RF_GENERATOR_4;
				if ( RF_MODULATION_I == ModulationMode ) {
					user_coax 	= false;
					AWGResource = rfConnMap->GetAWGConnectionResource		 ( rfGen, false, user_coax );
					DIGResource = rfConnMap->GetAWGLoopbackConnectionResource( rfGen, false );
				}
				else if ( RF_MODULATION_Q == ModulationMode ) {
					user_coax 	= true;
					AWGResource = rfConnMap->GetAWGConnectionResource		 ( rfGen, true, user_coax );
					DIGResource = rfConnMap->GetAWGLoopbackConnectionResource( rfGen, true );
				}
			}
			if ( AWGResource > -1 ) awgResources.push_back( AWGResource ); 
			if ( DIGResource > -1 ) digResources.push_back( DIGResource ); 
			
#if 0
			cout << "\t resNum : " 		<< resNum + 1 << endl;
			cout << "\t awgResources length : " << awgResources.size() << endl;
			const char *rNamAWG = pRM->GetResourceName( AWGResource - 1 );
			cout << "\t [ " 			<< (*ipin).GetInstance() << " ]";
			cout << "\t slot : " 		<< (*ipin).GetBoardSlot();
			cout << "\t site : " 		<< (*ipin).GetSite();
			cout << "\t channel : " 	<< (*ipin).GetBoardChannel();
			cout << "\t resource : " 	<< AWGResource;
			cout << "\t name : " 		<< rNamAWG << endl;

			cout << "\t digResources length : " << digResources.size() << endl;
			const char *rNamDIG = pRM->GetResourceName( DIGResource - 1 );
			cout << "\t [ " 			<< (*ipin).GetInstance() << " ]";
			cout << "\t slot : " 		<< (*ipin).GetBoardSlot();
			cout << "\t site : " 		<< (*ipin).GetSite();
			cout << "\t channel : " 	<< (*ipin).GetBoardChannel();
			cout << "\t resource : " 	<< DIGResource;
			cout << "\t name : " 		<< rNamDIG << endl;
			cout << endl;
#endif
		}
		if (awgResources.size() > 1)
			locAWGPins[ Tone ][ ModulationMode ] += UTL_AllocateDynamicPin
				( string("RF_AWG_") + string(ModulationMode == RF_MODULATION_I ? "I" : "Q") + string(Tone == RF_TONE_1 ? "_1" : "_2"), 
					awgResources );
		if (digResources.size() > 1)
			locDIGPins[ Tone ][ ModulationMode ] += UTL_AllocateDynamicPin
			( string("RF_DIG_") + string(ModulationMode == RF_MODULATION_I ? "I" : "Q") + string(Tone == RF_TONE_1 ? "_1" : "_2"),
			  digResources );
	}

	if (locAWGPins[ Tone ][ ModulationMode ].GetNumPins() > 0)
		AWGPins = locAWGPins[ Tone ][ ModulationMode ];
	if (locDIGPins[ Tone ][ ModulationMode ].GetNumPins() > 0)
		DIGPins = locDIGPins[ Tone ][ ModulationMode ];

#if 0
	cout << "\t ####      AWG Pin : " << AWGPins << endl;
	cout << "\t ####      DIG Pin : " << DIGPins << endl;
	cout << "\t ####  loc AWG Pin 1 I  : " << locAWGPins[ 0 ][ 0 ] << endl;
	cout << "\t ####  loc AWG Pin 1 Q  : " << locAWGPins[ 0 ][ 1 ] << endl;
	cout << "\t ####  loc AWG Pin 2 I  : " << locAWGPins[ 1 ][ 0 ] << endl;
	cout << "\t ####  loc AWG Pin 2 Q  : " << locAWGPins[ 1 ][ 1 ] << endl;
	cout << "\t ####  loc DIG Pin 1 I  : " << locDIGPins[ 0 ][ 0 ] << endl;
	cout << "\t ####  loc DIG Pin 1 Q  : " << locDIGPins[ 0 ][ 1 ] << endl;
	cout << "\t ####  loc DIG Pin 2 I  : " << locDIGPins[ 1 ][ 0 ] << endl;
	cout << "\t ####  loc DIG Pin 2 Q  : " << locDIGPins[ 1 ][ 1 ] << endl;
	cout << endl;
#endif

	return; 

}

//#####################################################################################################################################################################################################
// CALIBRATION SUPPORT
//#####################################################################################################################################################################################################
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::OpenAutoCalLoadBoard() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
RFAutoCalStatusS UTL_RF::OpenAutoCalLoadBoard (const BoolS printFileInfo)
{
    // profiler
    IDRIVER_TRACE();

    // opens loadboard
    RFAutoCalStatusS status;
    RFPropertyManager->WriteProperty (UTL_RF_PR_AUTOCAL_FILEINFO, printFileInfo);
    RFPropertyManager->ReadProperty (UTL_RF_PR_AUTOCAL_OPEN, status, RFAutoCalStatusS(RF_AUTOCAL_OK));
    return status;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::GetAutoCalLoadBoardType() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
RFAutoCalTypeS UTL_RF::GetAutoCalLoadBoardType ()
{
    // profiler
    IDRIVER_TRACE();

    // return loadboard type
    RFAutoCalTypeS type;
    RFPropertyManager->ReadProperty
    (
        UTL_RF_PR_AUTOCAL_TYPE,
        type,
        RFAutoCalTypeS(RF_AUTOCAL_32) // default to rf32
    );
    return type;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::GetAutoCalLoadBoardSerial() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
StringS UTL_RF::GetAutoCalLoadBoardSerial ()
{
    // profiler
    IDRIVER_TRACE();

    // return serial number
    StringS serial;
    RFPropertyManager->ReadProperty (UTL_RF_PR_AUTOCAL_SERIAL, serial, "");
    return serial;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::GetAutoCalLoadBoardRelayTransitionCount() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
UnsignedS1D UTL_RF::GetAutoCalLoadBoardRelayTransitionCount()
{
    // profiler
    IDRIVER_TRACE();

    // return array
    UnsignedS1D relay_count;
    RFPropertyManager->ReadProperty
    (
        UTL_RF_PR_AUTOCAL_RELAY_COUNT,
        relay_count,
        UnsignedS1D(1,0)
    );
    return relay_count;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::ConnectAutoCalLoadBoard() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------- single pin version
void UTL_RF::ConnectAutoCalLoadBoard (const PinML& Pins, const RFAutoCalConnectModeS& Mode)
{
    ConnectAutoCalLoadBoard(Pins, UTL_VOID, Mode);
}

//---------- dual pin version
void UTL_RF::ConnectAutoCalLoadBoard (const PinML& Pins1, const PinML& Pins2, const RFAutoCalConnectModeS& Mode)
{
    // profiler
    IDRIVER_TRACE();

		RFPropertyManager->WriteProperty(UTL_RF_PR_AUTOCAL_CONNECT, Pins1, UTL_RF_AUTOCAL_STRUCT(UTL_RF_AUTOCAL_CONNECT_TASK, Pins2, Mode, UTL_VOID, UTL_VOID, UTL_VOID));
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::GetAutoCalLoadBoardConnectionMode() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------- 1 pin version
RFAutoCalConnectModeM1D UTL_RF::GetAutoCalLoadBoardConnectionMode (const PinML& Pins)
{
    return RFGet<RFAutoCalConnectModeM1D>
    (
        Pins,
        UTL_RF_PR_AUTOCAL_CONNECT_MODE
    );
}

//---------- 2 pins version
RFAutoCalConnectModeM1D UTL_RF::GetAutoCalLoadBoardConnectionMode (const PinML& Pins1, const PinML& Pins2)
{
    return RFGet<RFAutoCalConnectModeM1D>
    (
        Pins1,
        UTL_RF_PR_AUTOCAL_CONNECT_MODE
    );
    // FIX
    // FIX
    // FIX
    // FIX
    // FIX
    // FIX
    // FIX
    // FIX
    // FIX
    // FIX
    // FIX
    // FIX
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::SetAutoCalLoadBoardNoiseSource()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RF::SetAutoCalLoadBoardNoiseSource (const RFNoiseSourceS& Noise)
{
  // profiler
  IDRIVER_TRACE();

  // turns noise source on/off
  RFPropertyManager->WriteProperty (UTL_RF_PR_AUTOCAL_NOISE, Noise);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::SetAutoCalLoadBoardExternalSourceOn()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RF::SetAutoCalLoadBoardExternalSourceOn()
{
  // profiler
  IDRIVER_TRACE();

  const RFExternalSourceS Mode = RF_EXTERNAL_SOURCE_ON;  // This needs to be a const - SPR 159496
  // turns external source on
  RFPropertyManager->WriteProperty (UTL_RF_PR_AUTOCAL_EXTERNAL_SOURCE_ON_OFF, Mode);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::SetAutoCalLoadBoardExternalSourceOff()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RF::SetAutoCalLoadBoardExternalSourceOff()
{
  // profiler
  IDRIVER_TRACE();

  const RFExternalSourceS Mode = RF_EXTERNAL_SOURCE_OFF; // This needs to be a const - SPR 159496
  // turns external source off
  RFPropertyManager->WriteProperty (UTL_RF_PR_AUTOCAL_EXTERNAL_SOURCE_ON_OFF, Mode);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::GetAutoCalLoadBoardExternalSource()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
RFExternalSourceS UTL_RF::GetAutoCalLoadBoardExternalSource ()
{
  // profiler
  IDRIVER_TRACE();
  RFExternalSourceS mode;
  RFPropertyManager->ReadProperty (UTL_RF_PR_AUTOCAL_EXTERNAL_SOURCE_ON_OFF, mode);
  return mode;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::SetAutoCalLoadBoardExternalSource()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RF::SetAutoCalLoadBoardExternalSource (const FloatM& Level, const FloatM& Frequency)
{
    SetAutoCalLoadBoardExternalSource
    (
        FloatM1D(1, Level),
        FloatM1D(1, Frequency)
    );
}

void UTL_RF::SetAutoCalLoadBoardExternalSource (const FloatM1D& Level, const FloatM1D& Frequency)
{
    // profiler
    IDRIVER_TRACE();

    // sends frequency and level
    RFPropertyManager->WriteProperty(UTL_RF_PR_AUTOCAL_EXTERNAL_SOURCE_FREQ_POWER,
									  UTL_RF_AUTOCAL_STRUCT(UTL_RF_AUTOCAL_EXTERNAL_TASK, UTL_VOID, UTL_VOID, Frequency, UTL_VOID, Level)// freq before level in this constructor
    );
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::MeasureAutoCalLoadBoardPower()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RF::MeasureAutoCalLoadBoardPower (const PinM& Pin, const FloatM& Level, const FloatM& Frequency, FloatM& Data, const FloatM& SimData)
{
    FloatM1D data(1);
    MeasureAutoCalLoadBoardPower
    (
        Pin,
        FloatM1D(1, Level),
        FloatM1D(1, Frequency),
        UTL_VOID,
        UTL_VOID,
        UTL_VOID,
        data,
        FloatM1D(1, SimData)
    );
    if(Data.GetUnits() != UTL_VOID) data.SetUnits(Data.GetUnits());
    Data = data[0];
}

void UTL_RF::MeasureAutoCalLoadBoardPower (const PinM& Pin, const FloatM& Level, const FloatM& Frequency, const IntS& Averages, const FloatS& Aperture, const FloatS& DutyCycle, FloatM& Data, const FloatM& SimData)
{
    FloatM1D data(1);
    MeasureAutoCalLoadBoardPower
    (
        Pin,
        FloatM1D(1, Level),
        FloatM1D(1, Frequency),
        Averages,
        Aperture,
        DutyCycle,
        data,
        FloatM1D(1, SimData)
    );
    if(Data.GetUnits() != UTL_VOID) data.SetUnits(Data.GetUnits());
    Data = data[0];
}

void UTL_RF::MeasureAutoCalLoadBoardPower (const PinML& Pins, const FloatM1D& Level, const FloatM1D& Frequency, FloatM1D& Data, const FloatM1D& SimData)
{
    MeasureAutoCalLoadBoardPower(Pins, Level, Frequency, UTL_VOID, UTL_VOID, UTL_VOID, Data, SimData);
}

void UTL_RF::MeasureAutoCalLoadBoardPower (const PinML& Pins, const FloatM1D& Level, const FloatM1D& Frequency, const IntS& Averages, const FloatS& Aperture, const FloatS& DutyCycle, FloatM1D& Data, const FloatM1D& SimData)
{
    // profiler
    IDRIVER_TRACE();

		// resize data if needed
		if (Data.GetSize() == 0)
		{
				Data.Resize(Pins.GetNumPins());
		}

		if (using_sim)
		{
				Data = SimData;
				return;
		}

		// wait for all posted delays
		UTL_DELAY_MANAGER::GetDelayManager()->WaitForSystem();

		// sends frequency and level
		RFPropertyManager->WriteProperty
		(
				UTL_RF_PR_AUTOCAL_POWER_READ_DATA,
				Pins,
				UTL_RF_AUTOCAL_STRUCT
				(
						UTL_RF_AUTOCAL_POWER_TASK,
						UTL_VOID,
						UTL_VOID,
						Frequency, // frequency is before level in this constructor
						UTL_VOID,  // second frequency
						Level,      // frequency is before level in this constructor
						Averages,
						Aperture, 
						DutyCycle
				)
		);

		// reads back the power level from cache
		RFPropertyManager->GetProperty(UTL_RF_PR_AUTOCAL_POWER_READ, Pins, Data);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::ReadAutoCalLoadBoardFactors()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 1 PinM, 1 Freq
void UTL_RF::ReadAutoCalLoadBoardFactors (const PinM& Pin, const RFAutoCalConnectModeS& Mode, const FloatM& Frequency, FloatM1D& Result, const FloatM1D& SimData)
{
    FloatM2D result(1, 17); // biggest result is 8 s-parameters and ENR
    ReadAutoCalLoadBoardFactors
    (
        Pin,
        UTL_VOID, // second pin
        Mode,
        FloatM1D(1, Frequency),
        UTL_VOID,   // second frequency
        result,
        FloatM2D(SimData)
    );
    if(Result.GetUnits() != UTL_VOID) result.SetUnits(Result.GetUnits());
    Result = result[0];
}

// 1 PinML, 1 Freq
void UTL_RF::ReadAutoCalLoadBoardFactors (const PinML& Pins, const RFAutoCalConnectModeS& Mode, const FloatM1D& Frequency, FloatM2D& Result, const FloatM2D& SimData)
{
    ReadAutoCalLoadBoardFactors
    (
        Pins,
        UTL_VOID,   // second pin
        Mode,
        Frequency,
        UTL_VOID,   // second frequency
        Result,
        SimData
    );
}

// 2 PinMs, 1 Freq
void UTL_RF::ReadAutoCalLoadBoardFactors (const PinM& Pin1, const PinM& Pin2, const RFAutoCalConnectModeS& Mode, const FloatM& Frequency, FloatM1D& Result, const FloatM1D& SimData)
{
    FloatM2D result(1, 17); // biggest result is 8 s-parameters and ENR

    ReadAutoCalLoadBoardFactors
    (
        Pin1,
        Pin2,
        Mode,
        FloatM1D(1, Frequency),
        UTL_VOID,   // second frequency
        result,
        FloatM2D(SimData)
    );
    if(Result.GetUnits() != UTL_VOID) result.SetUnits(Result.GetUnits());
    Result = result[0];
}

// 2 PinMLs, 1 Freq
void UTL_RF::ReadAutoCalLoadBoardFactors (const PinML& Pins1, const PinML& Pins2, const RFAutoCalConnectModeS& Mode, const FloatM1D& Frequency, FloatM2D& Result, const FloatM2D& SimData)
{
    ReadAutoCalLoadBoardFactors
    (
        Pins1,
        Pins2,
        Mode,
        Frequency,
        UTL_VOID,   // second frequency
        Result,
        SimData
    );
}

// 1 PinM, 2 Freqs
void UTL_RF::ReadAutoCalLoadBoardFactors (const PinM& Pin1, const RFAutoCalConnectModeS& Mode, const FloatM& FrequencyStart, const FloatM& FrequencyStop, FloatM1D& Result, const FloatM1D& SimData)
{
    FloatM2D result(1, Result.GetSize(1));

    ReadAutoCalLoadBoardFactors
    (
        Pin1,
        UTL_VOID,   // second pin
        Mode,
        FloatM1D(1, FrequencyStart),
        FloatM1D(1, FrequencyStop),
        result,
        FloatM2D(SimData)
    );
    if(Result.GetUnits() != UTL_VOID) result.SetUnits(Result.GetUnits());
    Result = result[0];
}

// 1 PinML, 2 Freqs
void UTL_RF::ReadAutoCalLoadBoardFactors (const PinML& Pins1,
                                          const RFAutoCalConnectModeS& Mode,
                                          const FloatM1D& FrequencyStart,
                                          const FloatM1D& FrequencyStop,
                                          FloatM2D& Result,
                                          const FloatM2D& SimData)
{
    ReadAutoCalLoadBoardFactors
    (
        Pins1,
        UTL_VOID,   // second pin
        Mode,
        FrequencyStart,
        FrequencyStop,
        Result,
        SimData
    );
}

// 2 PinM, 2 Freqs
void UTL_RF::ReadAutoCalLoadBoardFactors (const PinM& Pin1, const PinM& Pin2, const RFAutoCalConnectModeS& Mode, const FloatM& FrequencyStart, const FloatM& FrequencyStop, FloatM1D& Result, const FloatM1D& SimData)
{
    FloatM2D result(1, Result.GetSize(1));

    ReadAutoCalLoadBoardFactors
    (
        Pin1,
        Pin2,
        Mode,
        FloatM1D(1, FrequencyStart),
        FloatM1D(1, FrequencyStop),
        result,
        FloatM2D(SimData)
    );
    if(Result.GetUnits() != UTL_VOID) result.SetUnits(Result.GetUnits());
    Result = result[0];
}

// 2 PinML, 2 Freqs
void UTL_RF::ReadAutoCalLoadBoardFactors (const PinML& Pins1, const PinML& Pins2,
                                          const RFAutoCalConnectModeS& Mode,
                                          const FloatM1D& FrequencyStart,
                                          const FloatM1D& FrequencyStop,
                                          FloatM2D& Result,
                                          const FloatM2D& SimData)
{
    // no need to qualify pins to get characterization data

    UTL_RF_AUTOCAL_STRUCT st(
        UTL_RF_AUTOCAL_STRUCT (
            UTL_RF_AUTOCAL_FACTORS_TASK,
            Pins2,
            Mode,
            FrequencyStart,
            FrequencyStop,
            UTL_VOID        // Level
            ));

    // sends frequency, connection mode, and pins
    RFPropertyManager->WriteProperty (UTL_RF_PR_AUTOCAL_FACTORS_READ_DATA, Pins1, st);

    // resize data if needed
    if (Result.GetSize() == 0)
    {
        if (UTL_VOID == FrequencyStop)
            // Largest return type is noise: 8 s-parameters and 1 ENR
            Result.Resize(Pins1.GetNumPins(), 17);
        else
        {
            // Query phys driver for size
            RFPropertyManager->ReadProperty (
                UTL_RF_PR_AUTOCAL_FACTORS_READ_DATA, Pins1, st);
            Result.Resize(Pins1.GetNumPins(), st.ResultSize1);
        }
    }

    // needs to be a read so the sim data will be passed back when needed
    RFPropertyManager->ReadProperty
    (
        UTL_RF_PR_AUTOCAL_FACTORS_READ,
        Pins1,
        Result,
        SimData
    );

} // ReadAutoCalLoadBoardFactors

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::CloseAutoCalLoadBoard()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
RFAutoCalStatusS UTL_RF::CloseAutoCalLoadBoard (const BoolS printFileInfo)
{
    // profiler
    IDRIVER_TRACE();

    // closes loadboard
    RFAutoCalStatusS status;
    RFPropertyManager->WriteProperty (UTL_RF_PR_AUTOCAL_FILEINFO, printFileInfo);
    RFPropertyManager->ReadProperty
    (
        UTL_RF_PR_AUTOCAL_CLOSE,
        status,
        RFAutoCalStatusS(RF_AUTOCAL_OK)
    );
    return status;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::ZeroAutoCalLoadBoardPowerMeters()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RF::ZeroAutoCalLoadBoardPowerMeters ()
{
    // profiler
    IDRIVER_TRACE();

    RFPropertyManager->WriteProperty (UTL_RF_PR_AUTOCAL_ZERO_POWER_METERS, 0);

}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::AddCalFrequency()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RF::AddCalFrequency(const StringS& filename, const RFCalSetupModeS& mode, const UnsignedS& port1,  const FloatS&  frequency)
{
    AddCalFrequency(filename, mode, port1, UTL_VOID, frequency, UTL_VOID);
}

void UTL_RF::AddCalFrequency(const StringS& filename, const RFCalSetupModeS& mode, const UnsignedS& port1, const UnsignedS& port2, const FloatS&  frequency)
{
    AddCalFrequency(filename, mode, port1, port2, frequency, UTL_VOID);
}

void UTL_RF::AddCalFrequency(const StringS& filename, const RFCalSetupModeS& mode, const UnsignedS& port1,  const UnsignedS& port2, const FloatS&  frequency, const FloatS& level)
{
    // profiler
    IDRIVER_TRACE();

    RFPropertyManager->WriteProperty(UTL_RF_PR_MODIFY_CAL_FILE, UTL_RF_MODIFY_CAL_FILE_STRUCT(UTL_RF_MODIFY_CAL_FILE_ADDFREQ_TASK, filename, mode, port1, port2, level, frequency));
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::ReadCalFactorsRF() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF_GAIN + IF_GAIN
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RF::ReadCalFactorsRF (const PinM& pin, FloatM& Result)  
{
  // profiler
  IDRIVER_TRACE();
  UTL_RF_SETUP::RFSetupContext rfc; // Estabish RF context for this stack context.

  // if valid pins
  if (RFSetupManager->SelectPin (pin, RF_SETUP_MEASURE, true))
  {
    FloatM1D tempData = RFGet<FloatM1D>(pin, UTL_RF_PR_RF_CALFACTOR);  
    Result = tempData[0];
  }

}

void UTL_RF::ReadCalFactorsRF (const PinM& Pin, const FloatM& Frequency, FloatM& Result)
{
    // profiler
	IDRIVER_TRACE();
    UTL_RF_SETUP::RFSetupContext rfc; // Estabish RF context for this stack context.

    FloatM1D frequencies(1, Frequency);
	UTL_RF_READ_CALFACTOR_STRUCT st(UTL_RF_PR_READ_RF_CALFACTOR_TASK, UTL_VOID, frequencies, UTL_VOID, UTL_VOID, UTL_VOID);
	RFPropertyManager->WriteProperty(UTL_RF_PR_READ_CALFACTORS, Pin, st);
   	
   	FloatM1D Results(1);
   	//if valid pins
   	if (RFSetupManager->SelectPin (Pin, RF_SETUP_MEASURE, true))
    {
        // read back calfactors
        RFPropertyManager->ReadProperty(UTL_RF_PR_READ_RF_CALFACTORS, Pin, Results, UTL_VOID);
	}
	Result = Results[0];
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::ReadCalFactorsNoise()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RF::ReadCalFactorsNoise (const PinM& pin, const RFNoiseCalFactorTypeS& noiseCalfactorType, const FloatS& frequency, FloatM& Result)
{  
  // profiler
  IDRIVER_TRACE();
  UTL_RF_SETUP::RFSetupContext rfc; // Estabish RF context for this stack context.
  
  FloatM1D tmpResult(1, 1);
  RFPropertyManager->WriteProperty (UTL_RF_PR_READ_CALFACTORS, pin,  UTL_RF_READ_CALFACTOR_STRUCT(UTL_RF_PR_READ_NOISE_CALFACTOR_TASK, frequency, UTL_VOID, UTL_VOID, noiseCalfactorType, UTL_VOID));
  RFPropertyManager->ReadProperty(UTL_RF_PR_READ_NOISE_CALFACTORS, pin, tmpResult, UTL_VOID);
  Result = tmpResult[0];
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::ReadCalFactors1PortVector()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RF::ReadCalFactors1PortVector (const PinM& pin, const FloatS& frequency, FloatM1D& Result) 
{
  // profiler
  IDRIVER_TRACE();
  UTL_RF_SETUP::RFSetupContext rfc; // Estabish RF context for this stack context.
  
    RFPropertyManager->WriteProperty (UTL_RF_PR_READ_CALFACTORS, pin,  UTL_RF_READ_CALFACTOR_STRUCT(UTL_RF_PR_READ_1PORTVECTOR_CALFACTOR_TASK, frequency, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID));

  // resize return variable if needed
  if (Result.GetSize() == 0)
    Result.Resize(6);
  
  RFPropertyManager->ReadProperty(UTL_RF_PR_READ_VECTOR_1PORT_CALFACTORS, pin, Result, UTL_VOID);
}


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 1PORT_SWEPT
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RF::ReadCalFactors1PortSwept (const PinM& pin, const FloatS& frequency, FloatM1D& Result) 
{
  // profiler
  IDRIVER_TRACE();
  UTL_RF_SETUP::RFSetupContext rfc; // Estabish RF context for this stack context.
  
    RFPropertyManager->WriteProperty (UTL_RF_PR_READ_CALFACTORS, pin,  UTL_RF_READ_CALFACTOR_STRUCT(UTL_RF_PR_READ_1PORTSWEPT_CALFACTOR_TASK, frequency, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID));

  // resize return variable if needed
  if (Result.GetSize() == 0)
    Result.Resize(6);
  
  RFPropertyManager->ReadProperty(UTL_RF_PR_READ_SWEPT_1PORT_CALFACTORS, pin, Result, UTL_VOID);
}

// Version to return calfactors for all frequencies measured
void UTL_RF::ReadCalFactors1PortSwept (const PinM& pin, FloatM1D& Result) 
{
  // profiler
  IDRIVER_TRACE();
  UTL_RF_SETUP::RFSetupContext rfc; // Estabish RF context for this stack context.
  
  RFPropertyManager->WriteProperty (UTL_RF_PR_READ_CALFACTORS, pin,  UTL_RF_READ_CALFACTOR_STRUCT(UTL_RF_PR_READ_1PORTSWEPT_CALFACTOR_TASK, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID));
  
  // resize return variable if needed
  if (Result.GetSize() == 0)
    Result.Resize(6);
  
  RFPropertyManager->ReadProperty(UTL_RF_PR_READ_SWEPT_1PORT_CALFACTORS, pin, Result, UTL_VOID);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::ReadCalFactorsIF()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RF::ReadCalFactorsIF (const PinM& Pin, FloatM1D& Result) 
{
	// profiler
	IDRIVER_TRACE();
    UTL_RF_SETUP::RFSetupContext rfc; // Estabish RF context for this stack context.

	// send request
	int size = 128*3;
	UTL_RF_READ_CALFACTOR_STRUCT st(UTL_RF_PR_READ_IF_CALFACTOR_TASK, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, &size);
	RFPropertyManager->WriteProperty(UTL_RF_PR_READ_CALFACTORS, Pin, st);

	// size result
	if (Result.GetSize() == 0)
   	    Result.Resize(size);
   	
   	//if valid pins
   	if (RFSetupManager->SelectPin (Pin, RF_SETUP_MEASURE, true))
    {
        // read back calfactors
        RFPropertyManager->ReadProperty(UTL_RF_PR_READ_IF_CALFACTORS, Pin, Result, UTL_VOID);
	}
}

void UTL_RF::ReadCalFactorsIF (const PinM& Pin, const FloatM& Frequency, FloatM& Result) 
{
	FloatM1D result(1);
	ReadCalFactorsIF(Pin, FloatM1D(1, Frequency), FloatM1D(1, 0.0), result);
	Result = result[0];
}

void UTL_RF::ReadCalFactorsIF (const PinM& Pin, const FloatM& Frequency, const FloatM& Bandwidth, FloatM& Result) 
{
	FloatM1D result(1);
	ReadCalFactorsIF(Pin, FloatM1D(1, Frequency), FloatM1D(1, Bandwidth), result);
	Result = result[0];
}

void UTL_RF::ReadCalFactorsIF (const PinM& Pin, const FloatM1D& Frequencies, FloatM1D& Result) 
{
	ReadCalFactorsIF(Pin, Frequencies, FloatM1D(Frequencies.GetSize(), 0.0), Result);
}

void UTL_RF::ReadCalFactorsIF (const PinM& Pin, const FloatM1D& Frequencies, const FloatM1D& Bandwidths, FloatM1D& Result) 
{
	// profiler
	IDRIVER_TRACE();
    UTL_RF_SETUP::RFSetupContext rfc; // Estabish RF context for this stack context.

	// size result
	if (Result.GetSize() == 0)
		Result.Resize(Frequencies.GetSize());

	// send frequency and bandwidth
	RFPropertyManager->WriteProperty (UTL_RF_PR_READ_CALFACTORS, Pin,  UTL_RF_READ_CALFACTOR_STRUCT(UTL_RF_PR_READ_IF_CALFACTOR_TASK, UTL_VOID, Frequencies, Bandwidths, UTL_VOID, UTL_VOID));

	//if valid pins
   	if (RFSetupManager->SelectPin (Pin, RF_SETUP_MEASURE, true))
    {
        // read back calfactors
        RFPropertyManager->ReadProperty(UTL_RF_PR_READ_IF_CALFACTORS, Pin, Result, UTL_VOID);
	}
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::ReadCalFactors2PortVector()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RF::ReadCalFactors2PortVector (const PinM& pin, const PinM& pin2, const FloatS& frequency, FloatM1D& Result)
{
  // profiler
  IDRIVER_TRACE();
  UTL_RF_SETUP::RFSetupContext rfc; // Estabish RF context for this stack context.

  RFPropertyManager->WriteProperty (UTL_RF_PR_READ_CALFACTORS, pin,  UTL_RF_READ_CALFACTOR_STRUCT(UTL_RF_PR_READ_2PORTVECTOR_CALFACTOR_TASK, frequency, UTL_VOID, UTL_VOID, UTL_VOID, pin2));
  // resize return variable if needed
  if (Result.GetSize() == 0)
    Result.Resize(24);

  RFPropertyManager->ReadProperty(UTL_RF_PR_READ_VECTOR_2PORT_CALFACTORS, pin, Result, UTL_VOID);
}


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2PORT_SWEPT
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RF::ReadCalFactors2PortSwept (const PinM& pin, const PinM& pin2, const FloatS& frequency, FloatM1D& Result)
{
  // profiler
  IDRIVER_TRACE();
  UTL_RF_SETUP::RFSetupContext rfc; // Estabish RF context for this stack context.

  RFPropertyManager->WriteProperty (UTL_RF_PR_READ_CALFACTORS, pin,  UTL_RF_READ_CALFACTOR_STRUCT(UTL_RF_PR_READ_2PORTSWEPT_CALFACTOR_TASK, frequency, UTL_VOID, UTL_VOID, UTL_VOID, pin2));
  // resize return variable if needed
  if (Result.GetSize() == 0)
    Result.Resize(24);

  RFPropertyManager->ReadProperty(UTL_RF_PR_READ_SWEPT_2PORT_CALFACTORS, pin, Result, UTL_VOID);
}

// Version to return calfactors for all frequencies measured
void UTL_RF::ReadCalFactors2PortSwept (const PinM& pin, const PinM& pin2, FloatM1D& Result)
{
  // profiler
  IDRIVER_TRACE();
  UTL_RF_SETUP::RFSetupContext rfc; // Estabish RF context for this stack context.

  RFPropertyManager->WriteProperty (UTL_RF_PR_READ_CALFACTORS, pin,  UTL_RF_READ_CALFACTOR_STRUCT(UTL_RF_PR_READ_2PORTSWEPT_CALFACTOR_TASK, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, pin2));
 
  // resize return variable if needed
  if (Result.GetSize() == 0)
    Result.Resize(24);

  RFPropertyManager->ReadProperty(UTL_RF_PR_READ_SWEPT_2PORT_CALFACTORS, pin, Result, UTL_VOID);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::SetPhaseNoiseOptimization()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

void UTL_RF::SetPhaseNoiseOptimization(const PinML& Pins, const RFPhaseNoiseOptimizationModeS& Mode)
{
	SetPhaseNoiseOptimization(Pins, RFPhaseNoiseOptimizationModeM1D(Pins.GetNumPins(), RFPhaseNoiseOptimizationModeM(Mode)));
}

void UTL_RF::SetPhaseNoiseOptimization(const PinML& Pins, const RFPhaseNoiseOptimizationModeM1D& Mode)
{
	// profiler
	IDRIVER_TRACE();
    UTL_RF_SETUP::RFSetupContext rfc; // Estabish RF context for this stack context.

	//Set Phase Noise Optimization Mode
	RFPropertyManager->WriteProperty (UTL_RF_PR_PHASE_NOISE_OPTIMIZATION, Pins,  Mode);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::GetPhaseNoiseOptimization()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

RFPhaseNoiseOptimizationModeM UTL_RF::GetPhaseNoiseOptimization(const PinM& Pin)
{
	return GetPhaseNoiseOptimization((const PinML&)Pin)[0];
}

RFPhaseNoiseOptimizationModeM1D UTL_RF::GetPhaseNoiseOptimization(const PinML& Pins)
{
	// profiler
	IDRIVER_TRACE();
    UTL_RF_SETUP::RFSetupContext rfc; // Estabish RF context for this stack context.

	return RFGet<RFPhaseNoiseOptimizationModeM1D>(Pins, UTL_RF_PR_PHASE_NOISE_OPTIMIZATION);
}



//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::SetUserCal()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RF::SetUserCal (RFUserCal& data)
{

	// profiler
	IDRIVER_TRACE();

	/*if (Result.GetSize() == 0)
		Result.Resize(12);*/

	RFPropertyManager->WriteProperty(UTL_RF_PR_SET_USERCAL, UTL_RF_SET_USERCAL_STRUCT((RFUserCal *)&data));
	//RFPropertyManager->ReadProperty(UTL_RF_PR_READ_CALFACTORS, pin, Result, UTL_VOID);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::ClearUserCal()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RF::ClearUserCal ()
{

	// profiler
	IDRIVER_TRACE();

	/*if (Result.GetSize() == 0)
		Result.Resize(12);*/

	RFPropertyManager->WriteProperty(UTL_RF_PR_SET_USERCAL, UTL_RF_SET_USERCAL_STRUCT());
	//RFPropertyManager->ReadProperty(UTL_RF_PR_READ_CALFACTORS, pin, Result, UTL_VOID);
}

void UTL_RF::SetModulationCalMode(const RFModulationCalModeS& Mode)
{
    // profiler
    IDRIVER_TRACE();

    RFPropertyManager->WriteProperty(UTL_RF_PR_MODULATION_CAL_MODE, Mode);
}

void UTL_RF::SetDigitizerLOFrequency(const PinML& Pin, const FloatM &Frequency)
{
    IDRIVER_TRACE();

    // if valid pins
    if (RFSetupManager->SelectPin (Pin, RF_SETUP_MEASURE, true))
    {
        // get associated hsb pins
        PinML digPins = RFSetupManager->GetDIGPins();
        auto num_pins = digPins.GetNumPins();
        
        FloatM1D carrier(num_pins, Frequency);
        
        RFPropertyManager->WriteProperty(UTL_RF_PR_DIGITIZER_LO_FREQUENCY, Pin, carrier);   
    }
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::SetWidebandIQMode()
//------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RF::SetWidebandIQMode(const BoolS& mode)
{
    // profiler
    IDRIVER_TRACE();
    
    RFPropertyManager->WriteProperty(UTL_RF_PR_WIDEBAND_IQ_MODE_WRITE, mode);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::GetWidebandIQMode()
//------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RF::GetWidebandIQMode(BoolS& mode)
{
    // profiler
    IDRIVER_TRACE();
    
    RFPropertyManager->ReadProperty(UTL_RF_PR_WIDEBAND_IQ_MODE_READ, mode, UTL_VOID);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::SetAttenUser()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------- M version
void UTL_RF::SetAttenUser (const PinML& Pins, const FloatM& Attenuation)
{
    SetAttenUser(Pins, FloatM1D(Pins.GetNumPins(), Attenuation));
}

//---------- M1D version
void UTL_RF::SetAttenUser(const PinML& Pins, const FloatM1D& Attenuation)
{
    // profiler
    IDRIVER_TRACE();

    // stores user atten level to program DSA to during next source or measure setup
    RFPropertyManager->WriteProperty (UTL_RF_PR_ATTEN_USER_DSA, Pins, Attenuation);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::GetAttenUser() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------- M version
FloatM UTL_RF::GetAttenUser(const PinM& Pin)
{
  return GetAttenUser((const PinML&)Pin)[0];
}

//---------- M1D version
FloatM1D UTL_RF::GetAttenUser(const PinML& Pins)
{
  return RFGet<FloatM1D>(Pins, UTL_RF_PR_ATTEN_USER_DSA);
}

//---------------------------------------------------------------
// Temp to control Nighthawk driver from apps program while debugging
//----------------------------------------------------------------------
void UTL_RF::DriverCommand(const StringS& command)
{

  RFPropertyManager->WriteProperty(UTL_RF_PR_DRIVER, UTL_RF_DRIVER_STRUCT(UTL_RF_DRIVER_EX_COMMAND, command));

}


//#####################################################################################################################################################################################################
// PROCESS EVENT
//#####################################################################################################################################################################################################
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF_DRIVER::ProcessEvent()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF_DRIVER::ProcessEvent(UTL_DRIVER_EVENT driver_event)
{
    // process events
    switch (driver_event)
    {
        case UTL_DRIVER_EVENT_END_OF_TEST:            
            TriggerInfoList.clear();   // clear all Trigger management here
            break;
            
        case UTL_DRIVER_EVENT_PROGRAM_PINMAP:       
        case UTL_DRIVER_EVENT_PROGRAM_PRE_LOAD:       
        case UTL_DRIVER_EVENT_PROGRAM_POST_LOAD:                                        
        case UTL_DRIVER_EVENT_PROGRAM_START:                                            
        case UTL_DRIVER_EVENT_PROGRAM_PRE_UNLOAD:                                       
        case UTL_DRIVER_EVENT_PROGRAM_POST_UNLOAD:    
        case UTL_DRIVER_GLOBAL_STORED_STATE_OPENED:                                     
        case UTL_DRIVER_GLOBAL_STORED_STATE_EXECUTED:                                   
        case UTL_DRIVER_GLOBAL_STORED_STATE_CLOSED:                                     
        default:                                                                        
            break;
    }
}
