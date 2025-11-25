//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// rf_diag.cpp
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2009-11-03 jfulco
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// unison
#include <UnisonDriverDiag.h>
#include "RFDiag.h"
#include "include/dev/UTLRFDiagSupport.h"

#include "rf_driver.h"
#include "../apps/RF.h"

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// GLOBAL OBJECTS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// driver object
UTL_RFDIAG RFDIAG;

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// EXTERNAL REFERENCES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// property manager pointer
extern UTL_PROPERTY_MANAGER* RFPropertyManager;

// setup manager pointer
extern UTL_RF_SETUP_MANAGER* RFSetupManager;

// last measure type
extern RF_MEASURE_TYPE RFMeasureType;

//extern unsigned int RFNumFrequencies;


//#####################################################################################################################################################################################################
// UTL_RFDIAG
//#####################################################################################################################################################################################################
//#####################################################################################################################################################################################################
// CONFIGURATION
//#####################################################################################################################################################################################################
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::SetRF()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// sets the current RF system (DragonRF or Raven)
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RFDIAG::SetRFSystem(RF_SYSTEM system)
{
  UnsignedS systemS(system);
  RFPropertyManager->WriteProperty(UTL_RF_PR_CONFIGURATION, UTL_RF_CONFIGURATION_STRUCT (UTL_RF_CONFIGURATION_SYSTEM_TASK, systemS));
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::GetNumBricks()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// returns the # of bricks in the system
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
UnsignedS UTL_RFDIAG::GetNumBricks()
{
  UnsignedS bricks;
  RFPropertyManager->WriteProperty(UTL_RF_PR_CONFIGURATION, UTL_RF_CONFIGURATION_STRUCT (UTL_RF_CONFIGURATION_BRICKS_TASK, bricks));
  return bricks;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::GetBrickSlot()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// returns the slot number for the brick
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
UnsignedS UTL_RFDIAG::GetBrickSlot( const RF_BRICK brickNumber )
{
  UnsignedS brickSlot = brickNumber;		//	pass this down to get slot back
  RFPropertyManager->WriteProperty(UTL_RF_PR_CONFIGURATION, UTL_RF_CONFIGURATION_STRUCT (UTL_RF_CONFIGURATION_BRICK_SLOT, brickSlot));
  return brickSlot;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::GetNumModules()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// returns the # of modules detected in an RF brick
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
UnsignedS UTL_RFDIAG::GetNumModules(const RF_BRICK brickNumber)
{
  UnsignedS modules = brickNumber; //pass down brick number, get back num modules in same UnsignedS
  RFPropertyManager->WriteProperty(UTL_RF_PR_CONFIGURATION, UTL_RF_CONFIGURATION_STRUCT (UTL_RF_CONFIGURATION_MODULES_TASK, modules));
  return modules;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::GetNumGenerators()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// returns the # of source generators in the system
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
UnsignedS UTL_RFDIAG::GetNumGenerators()
{
  UnsignedS generators;
  RFPropertyManager->WriteProperty(UTL_RF_PR_CONFIGURATION, UTL_RF_CONFIGURATION_STRUCT (UTL_RF_CONFIGURATION_GENERATORS_TASK, generators));
  return generators;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::GetNumGeneratorOptions()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// returns the # of generator options in the system
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
UnsignedS UTL_RFDIAG::GetNumGeneratorOptions()
{
  UnsignedS options;
  RFPropertyManager->WriteProperty(UTL_RF_PR_CONFIGURATION, UTL_RF_CONFIGURATION_STRUCT (UTL_RF_CONFIGURATION_GENERATOR_OPTIONS_TASK, options));
  return options;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::IsLoGeneratorPresent()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// returns BoolS(true) if LO Generator is present in the system
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
BoolS UTL_RFDIAG::IsLoGeneratorPresent()
{
  UnsignedS rfGen;
  RFPropertyManager->WriteProperty(UTL_RF_PR_CONFIGURATION, UTL_RF_CONFIGURATION_STRUCT (UTL_RF_CONFIGURATION_LO_GENERATORS_TASK, rfGen));

  return (rfGen) ? BoolS(true) : BoolS(false);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::GetNumAWGs()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// returns the # of waveform generators in the system
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
UnsignedS UTL_RFDIAG::GetNumAWGs()
{
  UnsignedS awgs;
  RFPropertyManager->WriteProperty(UTL_RF_PR_CONFIGURATION, UTL_RF_CONFIGURATION_STRUCT (UTL_RF_CONFIGURATION_AWGS_TASK, awgs));
  return awgs;
}


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::GetAWGSlot()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// returns the slot number for the awg
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
IntS UTL_RFDIAG::GetAWGSlot( const UnsignedS awgNumber )
{
  UnsignedS awgSlot = awgNumber;		//	pass this down to get slot back
  int slot;
  RFPropertyManager->WriteProperty(UTL_RF_PR_CONFIGURATION, UTL_RF_CONFIGURATION_STRUCT (UTL_RF_CONFIGURATION_AWG_SLOT_TASK, awgSlot, &slot));
  return IntS(slot);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::GetNumDIGs()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// returns the # of digitizers in the system
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
UnsignedS UTL_RFDIAG::GetNumDIGs()
{
  UnsignedS digs;
  RFPropertyManager->WriteProperty(UTL_RF_PR_CONFIGURATION, UTL_RF_CONFIGURATION_STRUCT (UTL_RF_CONFIGURATION_DIGS_TASK, digs));
  return digs;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::GetDIGSlot()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// returns the slot number for the dig
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
UnsignedS UTL_RFDIAG::GetDIGSlot( const UnsignedS digNumber )
{
  UnsignedS digSlot = digNumber;		//	pass this down to get slot back
  RFPropertyManager->WriteProperty(UTL_RF_PR_CONFIGURATION, UTL_RF_CONFIGURATION_STRUCT (UTL_RF_CONFIGURATION_DIG_SLOT_TASK, digSlot));
  return digSlot;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::IsHummingbird()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// returns true if digitizer is Hummingbird
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
BoolS UTL_RFDIAG::IsHummingbird()
{
  UnsignedS hb;		//	pass this down to get slot back
  RFPropertyManager->WriteProperty(UTL_RF_PR_CONFIGURATION, UTL_RF_CONFIGURATION_STRUCT (UTL_RF_CONFIGURATION_DIG_TYPE_TASK, hb));
  return BoolS(hb == 1);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::GetBrick()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
RF_BRICK UTL_RFDIAG::GetBrick (PinM pin)
{
    UnsignedS brickNum;

    int chan = 0;

    // determine channel
    const utl_IPinML &ipins =UTL_GetInternalPinML( pin );
    utl_IPinMLIter ipinsIter = ipins.Begin();
    if( !ipinsIter.End() )
    {
        chan = (*ipinsIter).GetBoardChannel();
    }

    RFPropertyManager->WriteProperty(UTL_RF_PR_CONFIGURATION, UTL_RF_CONFIGURATION_STRUCT (UTL_RF_CONFIGURATION_BRICK_NUM_TASK, brickNum, &chan));
 
    int brickInt =  (int)brickNum;
    
    return (RF_BRICK)brickInt;
}
	
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::GetPortModule()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
RF_MODULE UTL_RFDIAG::GetPortModule(PinM pin)
{
  UnsignedS modNum;

    int chan = 0;

    // determine channel
    const utl_IPinML &ipins =UTL_GetInternalPinML( pin );
    utl_IPinMLIter ipinsIter = ipins.Begin();
    if( !ipinsIter.End() )
    {
        chan = (*ipinsIter).GetBoardChannel();
    }
  
  RFPropertyManager->WriteProperty(UTL_RF_PR_CONFIGURATION, UTL_RF_CONFIGURATION_STRUCT (UTL_RF_CONFIGURATION_MODULE_NUM_TASK, modNum, &chan));

  int modInt = (int)modNum;
  
  return (RF_MODULE)modInt;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::GetMuxModule()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
RF_MODULE UTL_RFDIAG::GetMuxModule (PinM pin)
{
  // pin can only refer to a source mux module, never the LO mux module thus this function cannot return RF_MODULE_3
  // RF_MODULE_2 only if single tone and resource_option>1 else RF_MODULE_1
  // resource_option>1 represents the selection of generator option 2
  // resource_option as specified in RFDiag.DefineSetup
  if (!RFSetupManager->IsMultiTone() && // is single tone mode
      RFSetupManager->SelectPin(pin, RF_SETUP_SOURCE, false) && // is source mux module
      RFSetupManager->GetResourceOption(RF_SETUP_SOURCE, RFSetupManager->GetSetupMode(RF_SETUP_SOURCE)) > 1) // is generator option 2
    return RF_MODULE_2;
  return RF_MODULE_1;
}
	
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::GetPortModuleOutPort()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
RF_PORT UTL_RFDIAG::GetPortModuleOutPort (PinM pin)
{
  UnsignedS portNum;

    int chan = 0;

    // determine channel
    const utl_IPinML &ipins =UTL_GetInternalPinML( pin );
    utl_IPinMLIter ipinsIter = ipins.Begin();
    if( !ipinsIter.End() )
    {
        chan = (*ipinsIter).GetBoardChannel();
    }
  
  RFPropertyManager->WriteProperty(UTL_RF_PR_CONFIGURATION, UTL_RF_CONFIGURATION_STRUCT (UTL_RF_CONFIGURATION_PORT_OF_PORT_MODULE_NUM_TASK, portNum, &chan));

  int portInt = (int)portNum;
  
  return (RF_PORT)portInt;

}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::GetMaxSourceFrequency()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
FloatS UTL_RFDIAG::GetMaxSourceFrequency ()
{
  UnsignedS freqMHz;  // return value from property
  RFPropertyManager->WriteProperty(UTL_RF_PR_CONFIGURATION, UTL_RF_CONFIGURATION_STRUCT (UTL_RF_CONFIGURATION_MAX_GENERATOR_FREQ_SUPPORTED, freqMHz));
  return FloatS(freqMHz * 1.0e6);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::GetRFSystemVersion()
// For REDDRAGON, will return 6, 8, 12, 18
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
UnsignedS UTL_RFDIAG::GetRFSystemVersion ()
{
  UnsignedS version;  // return value from property
  RFPropertyManager->WriteProperty(UTL_RF_PR_CONFIGURATION, UTL_RF_CONFIGURATION_STRUCT (UTL_RF_CONFIGURATION_RF_SYSTEM_VERSION_TASK, version));
  return version;
}

//#####################################################################################################################################################################################################
// SETUPS
//#####################################################################################################################################################################################################
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::DefineSetup
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// special version with additional generator option
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RFDIAG::DefineSetup (const StringS& Setup, const PinML& Pins, const RFSetupModeS& SetupMode, const RFResourceModeS& ResourceMode, const UnsignedS& ResourceOption)
{
  // profiler
  IDRIVER_TRACE();

  // calls setup manager to define setup
  RFSetupManager->DefineSetup (Setup, Pins, SetupMode, ResourceMode, UTL_VOID, UTL_VOID, ResourceOption);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::GetGeneratorID()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// returns the generator ID for the given pin
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
RFGeneratorM1D UTL_RFDIAG::GetGeneratorID(const PinML& Pins, const RFToneS& Tone)
{
  RFGeneratorM1D generator(Pins.GetNumPins(), RF_GENERATOR_NONE);
  RFPropertyManager->GetProperty(Tone == RF_TONE_1 ? UTL_RF_PR_GENERATOR_ID_TONE_1 : UTL_RF_PR_GENERATOR_ID_TONE_2, Pins, generator);
  return generator;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::GetAWGPins()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// returns the corresponding digitizer pins for the given rf pins
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
PinML UTL_RFDIAG::GetAWGPins(const PinML& Pins, const RF_MODULATION_MODE mode, const RF_TONE tone)
{
  if (RFSetupManager->SelectPin (Pins, RF_SETUP_SOURCE, true))
    return RFSetupManager->GetAWGPins(mode, tone);
  return UTL_VOID;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::GetDIGPins()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// returns the corresponding digitizer pins for the given rf pins
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
PinML UTL_RFDIAG::GetDIGPins(const PinML& Pins)
{
  if (RFSetupManager->SelectPin (Pins, RF_SETUP_MEASURE, true))
    return RFSetupManager->GetDIGPins();
  return UTL_VOID;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::GetDIGSystemCoax()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// returns true where digitizer system coax is used (false for user coax)
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
BoolM1D UTL_RFDIAG::GetDIGSystemCoax(const PinML& Pins)
{
  if (RFSetupManager->SelectPin (Pins, RF_SETUP_MEASURE, true))
    return RFSetupManager->GetDIGSystemCoax();
  return UTL_VOID;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::GetSetupResolved()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// returns the corresponding digitizer pins for the given rf pins
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
BoolS UTL_RFDIAG::GetSetupResolved()
{
  return RFSetupManager->GetResolved();
}


//#####################################################################################################################################################################################################
// SOURCE
//#####################################################################################################################################################################################################
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::SetSource()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------- M version no MaxLevel
// used to force path and set generator when in nominal mode during DCV
void UTL_RFDIAG::SetSource (const PinML& Pins, const RFSrcPathS& Path, const FloatM& Level1, const FloatM& Frequency1, const FloatM& Level2, const FloatM& Frequency2)
{
  int num_pins = Pins.GetNumPins();
  SetSource (Pins, Path, FloatM1D(num_pins, Level1), FloatM1D(num_pins, Frequency1), FloatM1D(num_pins, Level2), FloatM1D(num_pins, Frequency2), UTL_VOID, RF_PERFORMANCE_HIGH_LINEARITY, UTL_VOID);
}

//--------- M version w/ MaxLevel
void UTL_RFDIAG::SetSource (const PinML& Pins, const RFSrcPathS& Path, const FloatM& Level1, const FloatM& Frequency1, const FloatM& Level2, const FloatM& Frequency2, const FloatS& MaxLevel)
{
  int num_pins = Pins.GetNumPins();
  SetSource (Pins, Path, FloatM1D(num_pins, Level1), FloatM1D(num_pins, Frequency1), FloatM1D(num_pins, Level2), FloatM1D(num_pins, Frequency2), MaxLevel, RF_PERFORMANCE_HIGH_LINEARITY, UTL_VOID);
}

//---------- M1D version no MaxLevel
void UTL_RFDIAG::SetSource (const PinML& Pins, const RFSrcPathS& Path, const FloatM1D& Level1, const FloatM1D& Frequency1, const FloatM1D& Level2, const FloatM1D& Frequency2)
{

  SetSource (Pins, Path, Level1, Frequency1, Level2, Frequency2, UTL_VOID, RF_PERFORMANCE_HIGH_LINEARITY, UTL_VOID);

}
//---------- M1D version w/ MaxLevel
void UTL_RFDIAG::SetSource (const PinML& Pins, const RFSrcPathS& Path, const FloatM1D& Level1, const FloatM1D& Frequency1, const FloatM1D& Level2, const FloatM1D& Frequency2, const FloatS& MaxLevel)
{
    SetSource (Pins, Path, Level1, Frequency1, Level2, Frequency2, MaxLevel, RF_PERFORMANCE_HIGH_LINEARITY, UTL_VOID);
}

// used when using calfactors, to determine whether interpolation was used or not
//--------- M version w/ MaxLevel, Performance Mode and CheckInterpolation
void UTL_RFDIAG::SetSource (const PinML& Pins, const RFSrcPathS& Path, const FloatM& Level1, const FloatM& Frequency1, const FloatM& Level2, const FloatM& Frequency2, const FloatS& MaxLevel, const RFPerformanceS& Performance, BoolS& CheckForInterpolation)
{
    int num_pins = Pins.GetNumPins();
    SetSource (Pins, Path, FloatM1D(num_pins, Level1), FloatM1D(num_pins, Frequency1), FloatM1D(num_pins, Level2), FloatM1D(num_pins, Frequency2), MaxLevel, Performance, CheckForInterpolation);
}

//--------- M1D version w/ MaxLevel, PerformanceMode and CheckInterpolation, all SetSource end here
void UTL_RFDIAG::SetSource (const PinML& Pins, const RFSrcPathS& Path, const FloatM1D& Level1, const FloatM1D& Frequency1, const FloatM1D& Level2, const FloatM1D& Frequency2, const FloatS& MaxLevel, const RFPerformanceS& Performance, BoolS& CheckForInterpolation)
{
  // profiler
  IDRIVER_TRACE();

  // saves current pin
  RFSetupManager->SelectPin (Pins, RF_SETUP_SOURCE, true);

  UTL_RF_SOURCE_TASK_ENUM sourceTask = UTL_RF_SOURCE_TASK;
  if (Path != UTL_VOID)
    sourceTask = UTL_RF_SOURCE_PATH_TASK;

  // setups source generators and RF hardware
  RFPropertyManager->WriteProperty (UTL_RF_PR_SOURCE_SETUP, Pins, UTL_RF_SOURCE_STRUCT(sourceTask, Level1, Frequency1, Level2, Frequency2, Performance, Path, MaxLevel, CheckForInterpolation));
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::SetSourceMux()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------- single tone version
BoolS UTL_RFDIAG::SetSourceMux(const UnsignedS& Brick, const UnsignedS& Module, const FloatS& Frequency, const FloatS& Level, const RFMuxModeS& Mode)
{
  BoolS valid;
  RFPropertyManager->WriteProperty(UTL_RF_PR_SOURCE_MUX, UTL_RF_SOURCE_MUX_STRUCT (UTL_RF_SOURCE_MUX_TASK, (RF_BRICK)(int)Brick, (RF_MODULE)(int)Module, Mode, FloatS1D(1, Frequency), FloatS1D(1, Level), valid, UTL_VOID));
  return valid;
}

//---------- 2 tone version
BoolS UTL_RFDIAG::SetSourceMux(const UnsignedS& Brick, const UnsignedS& Module, const FloatS1D& Frequency, const FloatS1D& Level, const RFMuxModeS& Mode)
{
  BoolS valid;
  RFPropertyManager->WriteProperty(UTL_RF_PR_SOURCE_MUX, UTL_RF_SOURCE_MUX_STRUCT (UTL_RF_SOURCE_MUX_2TONE_TASK, (RF_BRICK)(int)Brick, (RF_MODULE)(int)Module, Mode, Frequency, Level, valid, UTL_VOID));
  return valid;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::SetSourcePort()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
BoolS UTL_RFDIAG::SetSourcePort(const UnsignedS& Brick, const UnsignedS& Module, const FloatS& Frequency, const FloatS& Level, const RFPortSrcModeS& Mode)
{
  BoolS valid;
  RFPropertyManager->WriteProperty(UTL_RF_PR_SOURCE_PORT, UTL_RF_SOURCE_PORT_STRUCT (UTL_RF_SOURCE_PORT_TASK, (RF_BRICK)(int)Brick, (RF_MODULE)(int)Module, Mode, Frequency, Level, valid));
  return valid;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::SendGeneratorCommand()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RFDIAG::SendGeneratorCommand(const RF_GENERATOR Generator, const RF_GENERATOR_COMMAND Command, FloatS1D& Parameters)
{
  RFPropertyManager->WriteProperty(UTL_RF_PR_GENERATOR, UTL_RF_GENERATOR_STRUCT (UTL_RF_GENERATOR_SEND_COMMAND_TASK, Generator, Command, Parameters, UTL_VOID, UTL_VOID));
}

void UTL_RFDIAG::SendGeneratorCommand(const RF_GENERATOR Generator, StringS& Command)
{
  RFPropertyManager->WriteProperty(UTL_RF_PR_GENERATOR, UTL_RF_GENERATOR_STRUCT (UTL_RF_GENERATOR_SEND_COMMAND_TASK, Generator, UTL_VOID, UTL_VOID, Command, UTL_VOID));
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::ReadGeneratorResponse()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
StringS UTL_RFDIAG::ReadGeneratorResponse(const RF_GENERATOR Generator)
{
  StringS response;
  RFPropertyManager->WriteProperty(UTL_RF_PR_GENERATOR, UTL_RF_GENERATOR_STRUCT (UTL_RF_GENERATOR_READ_RESPONSE_TASK, Generator, UTL_VOID, UTL_VOID, response, UTL_VOID));
  return response;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::GetGeneratorMinFrequency()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
FloatS UTL_RFDIAG::GetGeneratorMinFrequency(const RF_GENERATOR Generator)
{
  FloatS limit;
  RFPropertyManager->WriteProperty(UTL_RF_PR_GENERATOR, UTL_RF_GENERATOR_STRUCT (UTL_RF_GENERATOR_MIN_FREQUENCY_TASK, Generator, UTL_VOID, UTL_VOID, UTL_VOID, limit));
  return limit;
}
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::GetGeneratorMaxFrequency()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
FloatS UTL_RFDIAG::GetGeneratorMaxFrequency(const RF_GENERATOR Generator)
{
  FloatS limit;
  RFPropertyManager->WriteProperty(UTL_RF_PR_GENERATOR, UTL_RF_GENERATOR_STRUCT (UTL_RF_GENERATOR_MAX_FREQUENCY_TASK, Generator, UTL_VOID, UTL_VOID, UTL_VOID, limit));
  return limit;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::GetGeneratorMinLevel()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
FloatS UTL_RFDIAG::GetGeneratorMinLevel(const RF_GENERATOR Generator)
{
  FloatS limit;
  RFPropertyManager->WriteProperty(UTL_RF_PR_GENERATOR, UTL_RF_GENERATOR_STRUCT (UTL_RF_GENERATOR_MIN_LEVEL_TASK, Generator, UTL_VOID, UTL_VOID, UTL_VOID, limit));
  return limit;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::GetGeneratorMaxLevel()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
FloatS UTL_RFDIAG::GetGeneratorMaxLevel(const RF_GENERATOR generator)
{
  FloatS limit;
  RFPropertyManager->WriteProperty(UTL_RF_PR_GENERATOR, UTL_RF_GENERATOR_STRUCT (UTL_RF_GENERATOR_MAX_LEVEL_TASK, generator, UTL_VOID, UTL_VOID, UTL_VOID, limit));
  return limit;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::GetSourcePath() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
RFSrcPathM1D UTL_RFDIAG::GetSourcePath (const PinML& Pins)
{
	RFSrcPathM1D path (Pins.GetNumPins());
	RFPropertyManager->GetProperty (UTL_RF_PR_SOURCE_PATH, Pins, path);
	return path;
}


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::GetSourceMaxLevel()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// returns the absolute max level for the source path
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
FloatS UTL_RFDIAG::GetSourceMaxLevel(const RF_SRC_PATH& Path, const FloatS& Frequency)
{
  // write to property
  FloatS level;
  RFPropertyManager->WriteProperty (UTL_RF_PR_SOURCE_INFO, UTL_RF_SOURCE_INFO_STRUCT (UTL_RF_SOURCE_INFO_MAX_LEVEL_TASK, Path, Frequency, level));
  return level;
}

//#####################################################################################################################################################################################################
// MEASURE
//#####################################################################################################################################################################################################
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::SetLO()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
BoolS UTL_RFDIAG::SetLO(const UnsignedS& Brick, const UnsignedS& Module, const FloatS& Frequency, const FloatS& Level, const RFPortSrcModeS& Mode)
{
  BoolS valid;
  RFPropertyManager->WriteProperty(UTL_RF_PR_LO, UTL_RF_SOURCE_PORT_STRUCT (UTL_RF_SOURCE_PORT_LO_TASK, (RF_BRICK)(int)Brick, (RF_MODULE)(int)Module, Mode, Frequency, Level, valid));
  return valid;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::SetDigitizerLOFrequency()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------- Unsigned version
void UTL_RFDIAG::SetDigitizerLOFrequency (const PinML& Pins, const FloatM1D& loFrequency)
{
  if (RFSetupManager->SelectPin (Pins, RF_SETUP_MEASURE, true))
    RFPropertyManager->WriteProperty (UTL_RF_PR_DIGITIZER_LO_FREQUENCY, Pins, loFrequency);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::SetMeasureUser()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// sets up the receiver for the given path
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RFDIAG::SetMeasureUser (const PinML& Pins, const RFRcvPathS& Path, const RFMeasureModeS& Mode, const FloatM& Level, const FloatM& Frequency, const FloatM& LOOffset,
                                 const RFFilterTypeS& FilterType, const FloatM& FilterFrequency, const FloatM& DiplexerFrequency, const RFIFPathS& IFPath, const UnsignedS& Harmonic)
{
  int num_pins = Pins.GetNumPins();
  SetMeasureUser(Pins, Path, Mode, FloatM1D(num_pins, Level), FloatM1D(num_pins, Frequency), FloatM1D(num_pins, LOOffset), FilterType, FloatM1D(num_pins, FilterFrequency), 
								 FloatM1D(num_pins, DiplexerFrequency), IFPath, Harmonic); 
}




void UTL_RFDIAG::SetMeasureUser (const PinML& Pins, const RFRcvPathS& Path, const RFMeasureModeS& Mode, const FloatM1D& Level, const FloatM1D& Frequency, const FloatM1D& LOOffset,
                                 const RFFilterTypeS& FilterType, const FloatM1D& FilterFrequency, const FloatM1D& DiplexerFrequency, const RFIFPathS& IFPath, const UnsignedS& Harmonic)
{
  // profiler
  IDRIVER_TRACE();

  // if valid pins
  if (RFSetupManager->SelectPin (Pins, RF_SETUP_MEASURE, true))
  {
    // save measure type
    RFMeasureType = RF_MEASURE_TYPE_SCALAR;

    // write to property
    RFPropertyManager->WriteProperty (UTL_RF_PR_USER_MEASURE_SETUP, Pins, UTL_RF_USER_MEASURE_STRUCT (UTL_RF_USER_MEASURE_SETUP_TASK, Mode, Level, Frequency, 
																			UnsignedM1D(Pins.GetNumPins(), UnsignedM(Harmonic)), LOOffset, FilterType, FilterFrequency, DiplexerFrequency, UTL_VOID, RF_PERFORMANCE_HIGH_LINEARITY, 
																			RF_SYNC_MODE_SYNCHRONOUS, IFPath, Path, true, false));
  }
}


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::SetMeasureUser() with RF_PERFORMANCE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// sets up the receiver for the given path, takes in also Performance Mode and Checks if interpolation was used
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RFDIAG::SetMeasureUser (const PinML& Pins, const RFRcvPathS& Path, const RFMeasureModeS& Mode, const FloatM& Level, const FloatM& Frequency, const FloatM& LOOffset,
                                 const RFFilterTypeS& FilterType, const FloatM& FilterFrequency, const FloatM& DiplexerFrequency, const RFIFPathS& IFPath, const UnsignedS& Harmonic, const RFPerformanceS& Performance)
{
  int num_pins = Pins.GetNumPins();
  SetMeasureUser(Pins, Path, Mode, FloatM1D(num_pins, Level), FloatM1D(num_pins, Frequency), FloatM1D(num_pins, LOOffset), FilterType, FloatM1D(num_pins, FilterFrequency), 
								 FloatM1D(num_pins, DiplexerFrequency), IFPath, Harmonic, Performance); 
}




void UTL_RFDIAG::SetMeasureUser (const PinML& Pins, const RFRcvPathS& Path, const RFMeasureModeS& Mode, const FloatM1D& Level, const FloatM1D& Frequency, const FloatM1D& LOOffset,
                                 const RFFilterTypeS& FilterType, const FloatM1D& FilterFrequency, const FloatM1D& DiplexerFrequency, const RFIFPathS& IFPath, const UnsignedS& Harmonic, const RFPerformanceS& Performance)
{
  // profiler
  IDRIVER_TRACE();

  // if valid pins
  if (RFSetupManager->SelectPin (Pins, RF_SETUP_MEASURE, true))
  {
    // save measure type
    RFMeasureType = RF_MEASURE_TYPE_SCALAR;

    // write to property
    RFPropertyManager->WriteProperty (UTL_RF_PR_USER_MEASURE_SETUP, Pins, UTL_RF_USER_MEASURE_STRUCT (UTL_RF_USER_MEASURE_SETUP_TASK, Mode, Level, Frequency, 
																			UnsignedM1D(Pins.GetNumPins(), UnsignedM(Harmonic)), LOOffset, FilterType, FilterFrequency, DiplexerFrequency, UTL_VOID, Performance, 
																			RF_SYNC_MODE_SYNCHRONOUS, IFPath, Path, true, false));
  }
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::SetMeasureUser() with RF_PERFORMANCE + CheckForInterpolation
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// sets up the receiver for thge given path
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RFDIAG::SetMeasureUser (const PinML& Pins, const RFRcvPathS& Path, const RFMeasureModeS& Mode, const FloatM& Level, const FloatM& Frequency, const FloatM& LOOffset,
                                 const RFFilterTypeS& FilterType, const FloatM& FilterFrequency, const FloatM& DiplexerFrequency, const RFIFPathS& IFPath, const UnsignedS& Harmonic, const RFPerformanceS& Performance, BoolS& CheckForInterpolation)
{
  int num_pins = Pins.GetNumPins();
  SetMeasureUser(Pins, Path, Mode, FloatM1D(num_pins, Level), FloatM1D(num_pins, Frequency), FloatM1D(num_pins, LOOffset), FilterType, FloatM1D(num_pins, FilterFrequency), 
								 FloatM1D(num_pins, DiplexerFrequency), IFPath, Harmonic, Performance, CheckForInterpolation); 
}




void UTL_RFDIAG::SetMeasureUser (const PinML& Pins, const RFRcvPathS& Path, const RFMeasureModeS& Mode, const FloatM1D& Level, const FloatM1D& Frequency, const FloatM1D& LOOffset,
                                 const RFFilterTypeS& FilterType, const FloatM1D& FilterFrequency, const FloatM1D& DiplexerFrequency, const RFIFPathS& IFPath, const UnsignedS& Harmonic, const RFPerformanceS& Performance, BoolS& CheckForInterpolation)
{
  // profiler
  IDRIVER_TRACE();

  // if valid pins
  if (RFSetupManager->SelectPin (Pins, RF_SETUP_MEASURE, true))
  {
    // save measure type
    RFMeasureType = RF_MEASURE_TYPE_SCALAR;

    // write to property
    RFPropertyManager->WriteProperty (UTL_RF_PR_USER_MEASURE_SETUP, Pins, UTL_RF_USER_MEASURE_STRUCT (UTL_RF_USER_MEASURE_SETUP_TASK, Mode, Level, Frequency, 
																			UnsignedM1D(Pins.GetNumPins(), UnsignedM(Harmonic)), LOOffset, FilterType, FilterFrequency, DiplexerFrequency, UTL_VOID, Performance, 
																			RF_SYNC_MODE_SYNCHRONOUS, IFPath, Path, true, false, CheckForInterpolation));
  }
}


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::SetMeasure1PortVector()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// sets up the receiver for a 1 port vector measurement. NOTE: If trying to force path, you must use RF.SetPathMode(pins, RF_PATH_LOCKED) before, and RF.SetPathMode(pins, RF_PATH_NORMAL) after start measure 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RFDIAG::SetMeasure1PortVector (const PinML& Pins, const RFRcvPathS& Path, const FloatM& Level, const FloatS1D& Frequency, const FloatS& ResBand, const UnsignedS& Averages, const UnsignedS& RatioAverages)

{
    // profiler
  IDRIVER_TRACE();

  // if valid pins
  if (RFSetupManager->SelectPin (Pins, RF_SETUP_MEASURE, true))
  {
    // save measure type
    RFMeasureType = RF_MEASURE_TYPE_VECTOR_1PORT;

    // write to property
    RFPropertyManager->WriteProperty (UTL_RF_PR_VECTOR_1PORT_MEASURE_SETUP, Pins, UTL_RF_VECTOR_MEASURE_STRUCT (UTL_RF_VECTOR_1PORT_MEASURE_SETUP_TASK, UTL_VOID, Level, Frequency, 0.0, ResBand, 
                                      Averages, 0.0, RatioAverages, Path, UTL_VOID));
   }
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::SetMeasure2PortVector()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// sets up the receiver for a 2 port vector measurement. Path1 will lock the measure path on Pins1, and Path2 will lock the measure path on Pins2. 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RFDIAG::SetMeasure2PortVector (const PinML& Pins1, const PinML& Pins2, const RFRcvPathS& Path1, const RFRcvPathS& Path2, const FloatM& Level, const FloatS1D& Frequency, const FloatS& ResBand, const UnsignedS& Averages, const UnsignedS& RatioAverages)
{
    SetMeasure2PortVector (Pins1, Pins2, Path1, Path2, Level, 0.0, Frequency, ResBand, Averages, RatioAverages);
}

void UTL_RFDIAG::SetMeasure2PortVector (const PinML& Pins1, const PinML& Pins2, const RFRcvPathS& Path1, const RFRcvPathS& Path2, const FloatM& Level, const FloatS& DUTGain, const FloatS1D& Frequency, const FloatS& ResBand, const UnsignedS& Averages, const UnsignedS& RatioAverages)
{
  // profiler
  IDRIVER_TRACE();
  // if valid pins
  if (RFSetupManager->SelectPin (Pins1, RF_SETUP_MEASURE, true))
  {
    // save measure type
    RFMeasureType = RF_MEASURE_TYPE_VECTOR_2PORT;
   
    // setup 2 port vector measure
    RFPropertyManager->WriteProperty (UTL_RF_PR_VECTOR_2PORT_MEASURE_SETUP, Pins1, UTL_RF_VECTOR_MEASURE_STRUCT (UTL_RF_VECTOR_2PORT_MEASURE_SETUP_TASK, Pins2, Level, Frequency, DUTGain, ResBand, Averages, 0.0, RatioAverages, Path1, Path2));
  }
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF::SetMeasure1PortSwept() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------- S version
void UTL_RFDIAG::SetMeasure1PortSwept (const PinML& Pins, const RFRcvPathS& Path, const FloatM& Level, const FloatS& StartFrequency, const FloatS& StopFrequency, const FloatS& FrequencyStep, const UnsignedS& Averages)
{
  // profiler
  IDRIVER_TRACE();

  // if valid pins
  if (RFSetupManager->SelectPin (Pins, RF_SETUP_MEASURE, true))
  {
    // save measure type
    RFMeasureType = RF_MEASURE_TYPE_SWEPT_1PORT;

    // write to property
    RFPropertyManager->WriteProperty (UTL_RF_PR_SWEPT_1PORT_MEASURE_SETUP, Pins, 
									  UTL_RF_SWEPT_MEASURE_STRUCT (UTL_RF_SWEPT_1PORT_MEASURE_SETUP_TASK, UTL_VOID, Level, StartFrequency, StopFrequency, FrequencyStep,
																   (FloatS)0.0, Averages, (FloatS)0.0, Path, UTL_VOID, RF_SWEPT_USER_FREQ_GRID));

  }
}

//---------- S version
void UTL_RFDIAG::SetMeasure2PortSwept (const PinML& Pins1, const PinML& Pins2, const RFRcvPathS& Path1, const RFRcvPathS& Path2, const FloatM& Level, const FloatS& DUTGain, 
								   const FloatS& StartFrequency, const FloatS& StopFrequency, const FloatS& FrequencyStep, 
								   const UnsignedS& Averages, const FloatS& Wait)
{
  // profiler
  IDRIVER_TRACE();
  // if valid pins
  if (RFSetupManager->SelectPin (Pins1, RF_SETUP_MEASURE, true))
  {
    // save measure type
    RFMeasureType = RF_MEASURE_TYPE_SWEPT_2PORT;

    // setup 2 port swept measure
    RFPropertyManager->WriteProperty (UTL_RF_PR_SWEPT_2PORT_MEASURE_SETUP, Pins1, 
									  UTL_RF_SWEPT_MEASURE_STRUCT (UTL_RF_SWEPT_2PORT_MEASURE_SETUP_TASK, Pins2, Level, StartFrequency, StopFrequency, FrequencyStep, 
																   DUTGain, Averages, Wait, Path1, Path2, RF_SWEPT_USER_FREQ_GRID));
  }
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::SetDigitizer()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// setups the digitizer
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RFDIAG::SetDigitizer (const PinML& Pins, const FloatS& ConverterRate, const UnsignedS& DecimationRatio, const UnsignedS& Samples, const FloatS& FilterFrequency, const RFPrecisionS& Precision,
                               const UnsignedS& Loops, const UnsignedS& Averages, const RFAverageModeS& AverageMode, const BoolS& LowSampling, const FloatS& Carrier, 
                               const RFFrequencyTypeS& FrequencyType, const FloatS& Frequency, const BoolS& SyncDDC, const BoolS& UTPSync, const DSPConverterSelectionS& ConverterSelection)
{
  // if valid pins, setup the digitizer
  if (RFSetupManager->SelectPin (Pins, RF_SETUP_MEASURE, true))
    RFPropertyManager->WriteProperty (UTL_RF_PR_DIG_MEASURE_SETUP, Pins, UTL_RF_DIG_MEASURE_STRUCT (Carrier == UTL_VOID ? UTL_RF_DIG_MEASURE_TASK : UTL_RF_DIG_MEASURE_DOWN_CONVERTED_TASK, Samples,
                                                                                                    ConverterRate, DecimationRatio, DSP_FILTER_LOW_PASS, FilterFrequency, Averages, AverageMode, 
                                                                                                    Precision, Loops, LowSampling, Carrier, FrequencyType, Frequency, SyncDDC, UTPSync, true,
                                                                                                    ConverterSelection));
}

void UTL_RFDIAG::SetDigitizer (const PinML& Pins, const FloatS& ConverterRate, const UnsignedS& DecimationRatio, const UnsignedS& Samples, const FloatS& FilterFrequency, const RFPrecisionS& Precision,
                               const UnsignedS& Loops, const UnsignedS& Averages, const RFAverageModeS& AverageMode, const BoolS& LowSampling, const FloatS& Carrier, 
                               const RFFrequencyTypeS& FrequencyType, const FloatS& Frequency, const BoolS& SyncDDC, const BoolS& UTPSync, const DSPConverterSelectionS& ConverterSelection,
                               const DSPSyncModeS& SyncMode)
{
  // if valid pins, setup the digitizer
  if (RFSetupManager->SelectPin (Pins, RF_SETUP_MEASURE, true))
    RFPropertyManager->WriteProperty (UTL_RF_PR_DIG_MEASURE_SETUP, Pins, UTL_RF_DIG_MEASURE_STRUCT (Carrier == UTL_VOID ? UTL_RF_DIG_MEASURE_TASK : UTL_RF_DIG_MEASURE_DOWN_CONVERTED_TASK, Samples,
                                                                                                    ConverterRate, DecimationRatio, DSP_FILTER_LOW_PASS, FilterFrequency, Averages, AverageMode, 
                                                                                                    Precision, Loops, LowSampling, Carrier, FrequencyType, Frequency, SyncDDC, UTPSync, true,
                                                                                                    ConverterSelection, SyncMode));
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::GetMeasureMaxLevel()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// returns the max measure level for given path and frequency
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
FloatS UTL_RFDIAG::GetMeasureMaxLevel(const RF_RCV_PATH& Path, const FloatS& Frequency, const BoolS& UseDetector)
{
  // write to property
  FloatS level;
  RFPropertyManager->WriteProperty (UTL_RF_PR_MEASURE_INFO, UTL_RF_MEASURE_INFO_STRUCT (UTL_RF_MEASURE_INFO_MAX_LEVEL_TASK, Path, Frequency, UseDetector, level));
  return level;
}


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::GetMeasureMaxFrequency()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// returns the max measure frequency for given source frequency
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
FloatS UTL_RFDIAG::GetMaxMeasureFrequency()
{
    
    UnsignedS freqMHz;  // return value from property
    RFPropertyManager->WriteProperty(UTL_RF_PR_CONFIGURATION, UTL_RF_CONFIGURATION_STRUCT (UTL_RF_CONFIGURATION_MAX_MEASURE_FREQ_SUPPORTED, freqMHz));
    
    FloatS max_frequency = freqMHz * 1e6;
    if (freqMHz > 8000)
    {
        max_frequency = 8.5e9;
    }
    return max_frequency;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::ConnectTrigger()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// connect internal trigger
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RFDIAG::ConnectTrigger(const PinML& Pins)
{
  // if valid pins
  if (RFSetupManager->SelectPin (Pins, RF_SETUP_MEASURE, true))
  {
    // get pins
    PinML pins = UTL_RF_SETUP_MANAGER::GetRFSetupManager()->GetDIGPins();

    // setup trigger
    UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager("dsp")->WriteProperty(UTL_DSP_PR_TRIGGER_CONNECT, pins, UTL_DSP_TRIGGER_CONNECT_STRUCT(UTL_DSP_TRIGGER_CONNECT_INTERNAL_TASK,
                                                                                     DSP_TRIGGER_START, DSP_TRIGGER_RISING, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID));
  }
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::ConnectTrigger()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// connect external trigger
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RFDIAG::ConnectTrigger(const PinML& Pins, const IntM& SyncLine)
{
  // if valid pins
  if (RFSetupManager->SelectPin (Pins, RF_SETUP_MEASURE, true))
  {
    // get pins
    PinML pins = UTL_RF_SETUP_MANAGER::GetRFSetupManager()->GetDIGPins();
    IntM1D syncLine(pins.GetNumPins(), SyncLine);
    StringS syncRef = "SyncLine";

    // setup trigger
    UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager("dsp")->WriteProperty(UTL_DSP_PR_TRIGGER_CONNECT, pins, UTL_DSP_TRIGGER_CONNECT_STRUCT(UTL_DSP_TRIGGER_CONNECT_SYNCBUS_TASK,
                                                                                     DSP_TRIGGER_START, DSP_TRIGGER_RISING, syncRef, syncLine, UTL_VOID, UTL_VOID));
  }
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::GenerateTrigger()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// generate internal trigger
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RFDIAG::GenerateTrigger(const PinML& Pins)
{
  // call dsp driver to generate trigger (pin has to be selected as the current one previously)
	if (RFSetupManager->SelectPin (Pins, RF_SETUP_MEASURE, true))
		UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager("dsp")->WriteProperty(UTL_DSP_PR_GENERATE_TRIGGERS, RFSetupManager->GetDIGPins(), 1);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::GetMaxCaptureTimePerTrigger()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Returns the time required for trigger capture to finish for the set Digitizer settings
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
FloatS UTL_RFDIAG::GetMaxCaptureTimePerTrigger(const PinML &Pins, const BoolS isDdc, const BoolS isUtpSync, const UnsignedS samples, const IntS averages, const FloatS effectiveSampleRate)
{
    PinML digPins = UTL_RF_SETUP_MANAGER::GetRFSetupManager()->GetDIGPins();
    unsigned const numDigPins(digPins.GetNumPins());
    UTL_DSP_CALC_CAPTURE_TIME_STRUCT calcCaptureTimeStruct(isDdc, isUtpSync, samples, averages, effectiveSampleRate);
    calcCaptureTimeStruct.DigitizerCaptureTimeSec.Resize(numDigPins, 0.0);
    UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager("dsp")->WriteProperty(UTL_DSP_PR_CALC_CAPTURE_TIME, digPins, calcCaptureTimeStruct);
    
    // Get the max capture time
    double maxCaptureTime(0.0);
    const utl_IPinML& i_digPins(UTL_GetInternalPinML(digPins));
    utl_IPinMLIter i_digPins_itr;
    utl_IRFloatM1DIter i_time(calcCaptureTimeStruct.DigitizerCaptureTimeSec, i_digPins_itr);
    for (i_digPins_itr = i_digPins.Begin(); !i_digPins_itr.End(); ++i_digPins_itr)
        maxCaptureTime = std::max(maxCaptureTime, *i_time);
    return maxCaptureTime;

}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::CaptureStatus()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Wait and return true once capture is complete
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
BoolM1D UTL_RFDIAG::CaptureStatus(const PinML& Pins, const UnsignedS numTriggersSent, const UnsignedS numTriggersExp, const FloatS captureTimePerTrigger )
{
    UTL_DSP_CAPTURE_STATUS_STRUCT captureStatus(UTL_DSP_CAPTURE_STATUS_LOOP_COMPLETE_TASK, numTriggersSent, numTriggersExp, captureTimePerTrigger);
    captureStatus.Status.Resize(RFSetupManager->GetDIGPins().GetNumPins(), true);
    // call dsp driver to generate trigger (pin has to be selected as the current one previously)
	if (RFSetupManager->SelectPin (Pins, RF_SETUP_MEASURE, true))
	    UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager("dsp")->WriteProperty(UTL_DSP_PR_CAPTURE_STATUS, RFSetupManager->GetDIGPins(), captureStatus);
    return captureStatus.Status;

}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::PowerAverage()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// returns the power average for noise measurements
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
FloatM UTL_RFDIAG::PowerAverage(const FloatM1D& TimeDomain, const UnsignedS& Averages)
{
  // write to property
  FloatM power_average;
  RFPropertyManager->WriteProperty (UTL_RF_PR_MEASURE_INFO, UTL_RF_MEASURE_INFO_STRUCT (UTL_RF_MEASURE_INFO_POWER_AVERAGE_TASK, TimeDomain, Averages, power_average));
  return power_average;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::BuildSweptMeasureFrequencyPlan()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Calls the BuildSweptMeasureFrequencyPlan in the driver which sets up how swept allocates sweeps. This is needed in multiport to determine how to index calfactors since multiport doesnt use driver. 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RFDIAG::BuildSweptMeasureFrequencyPlan(const FloatS& startFreq, const FloatS& stopFreq, const FloatS& freqStep)
{
	RFPropertyManager->WriteProperty (UTL_RF_PR_MEASURE_INFO, UTL_RF_MEASURE_INFO_STRUCT (UTL_RF_MEASURE_INFO_SWEPT_FREQ_PLAN_TASK, startFreq, stopFreq, freqStep));
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::GetSweptMeasureTuningWords()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// returns the SWG and DDC tuning words for one frequency in the Swept S-Parameter freq plan
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RFDIAG::GetSweptMeasureTuningWords(const UnsignedS FreqIndex, unsigned long long& SWGTuningWord, unsigned long long& DDCTuningWord)
{
	RFPropertyManager->WriteProperty (UTL_RF_PR_MEASURE_INFO, UTL_RF_MEASURE_INFO_STRUCT (UTL_RF_MEASURE_INFO_SWEPT_TUNING_WORDS_TASK, FreqIndex, SWGTuningWord, DDCTuningWord));
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::GetMeasurePath() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
RFRcvPathM1D UTL_RFDIAG::GetMeasurePath(const PinML& Pins)
{
    RFRcvPathM1D path (Pins.GetNumPins());
    RFPropertyManager->GetProperty (UTL_RF_PR_RECEIVE_PATH, Pins, path);
    return path;
}

//#####################################################################################################################################################################################################
// BRICK
//#####################################################################################################################################################################################################
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::IsBrickValid()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// returns true if brick is present
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
BoolS UTL_RFDIAG::IsBrickValid(const UnsignedS& Brick)
{
  return GetFPGARevision(Brick) > 0;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::GetFPGARevision()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// returns the brick FPGA revision from register MSB_EEPROM_FPGAREV_REG (0x0001) [8..15] (0 if brick not present)
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
UnsignedS UTL_RFDIAG::GetFPGARevision(const UnsignedS& Brick)
{
  UnsignedS revision;
  RFBrickS brick = (RF_BRICK)(int)Brick;
  RFPropertyManager->WriteProperty(UTL_RF_PR_REVISION, UTL_RF_REVISION_STRUCT (UTL_RF_REVISION_BRICK_TASK, brick, UTL_VOID, revision));
  return revision;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::WriteTestRegister()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RFDIAG::WriteTestRegister (const UnsignedS& Brick, const UnsignedS& Address, const UnsignedS& Value)
{
  RFPropertyManager->WriteProperty(UTL_RF_PR_REGISTER, UTL_RF_REGISTER_STRUCT (UTL_RF_REGISTER_BRICK_WRITE_TASK, (RF_BRICK)(int)Brick, UTL_VOID, Address, (UnsignedS&)Value));
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::ReadTestRegister()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
UnsignedS UTL_RFDIAG::ReadTestRegister (const UnsignedS& Brick, const UnsignedS& Address, UnsignedS SimValue)
{
  UnsignedS value = SimValue;
  RFPropertyManager->WriteProperty(UTL_RF_PR_REGISTER, UTL_RF_REGISTER_STRUCT (UTL_RF_REGISTER_BRICK_READ_TASK, (RF_BRICK)(int)Brick, UTL_VOID, Address, value));
  return value;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::WriteRegister()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RFDIAG::WriteRegister (const UnsignedS& Brick, const UnsignedS& Address, const UnsignedS& Value)
{
  RFPropertyManager->WriteProperty(UTL_RF_PR_REGISTER, UTL_RF_REGISTER_STRUCT (UTL_RF_REGISTER_BRICK_WRITE_TASK, (RF_BRICK)(int)Brick, UTL_VOID, Address, (UnsignedS&)Value));
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::ReadRegister()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
UnsignedS UTL_RFDIAG::ReadRegister (const UnsignedS& Brick, const UnsignedS& Address, UnsignedS SimValue)
{
  UnsignedS value = SimValue;
  RFPropertyManager->WriteProperty(UTL_RF_PR_REGISTER, UTL_RF_REGISTER_STRUCT (UTL_RF_REGISTER_BRICK_READ_TASK, (RF_BRICK)(int)Brick, UTL_VOID, Address, value));
  return value;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::ReadBrickMonitor()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// returns various monitor values from MSB ADC
// . RF_BRICK_P3_3V
// . RF_BRICK_P2_5V_FPGA
// . RF_BRICK_P1_2V_FPGA
// . RF_BRICK_P10V_GALI
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
FloatS UTL_RFDIAG::ReadBrickMonitor(const UnsignedS& Brick, const RFBrickMonitorS& Monitor)
{
  FloatS result;
  RFPropertyManager->WriteProperty(UTL_RF_PR_MONITOR, UTL_RF_MONITOR_STRUCT (UTL_RF_MONITOR_BRICK_TASK, (RF_BRICK)(int)Brick, UTL_VOID, Monitor, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, result));
  return result;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::ProbeTestModule()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// probe for mux/port modules on both test bricks (3 and 4) to allow hot swapping on bench
// returns the brick # (3..4) where the test module was found (or 0 if no modules found)
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
UnsignedS UTL_RFDIAG::ProbeTestModule()
{
  RFBrickS brick;
  RFPropertyManager->WriteProperty(UTL_RF_PR_REVISION, UTL_RF_REVISION_STRUCT (UTL_RF_REVISION_PROBE_TASK, brick, UTL_VOID, UTL_VOID));
  return (UnsignedS)brick;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::SetIFMatrix()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// configures the MSB IF matrix
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RFDIAG::SetIFMatrix (const UnsignedS& Brick, const UnsignedS& Input, const UnsignedS& Output, const BoolS& Wideband, const UnsignedS& Port)
{
  RFPropertyManager->WriteProperty(UTL_RF_PR_IF_MATRIX, UTL_RF_IF_MATRIX_STRUCT (UTL_RF_IF_MATRIX_TASK, (RF_BRICK)(int)Brick, Input, (UnsignedS&)Output, (BoolS&)Wideband, Port));
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::SetIFMatrixInput()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// configures the MSB IF matrix input based on input # (1..4) and output # (1..4)
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RFDIAG::SetIFMatrixInput (const UnsignedS& Brick, const UnsignedS& Input, const UnsignedS& Output)
{
  RFPropertyManager->WriteProperty(UTL_RF_PR_IF_MATRIX, UTL_RF_IF_MATRIX_STRUCT (UTL_RF_IF_MATRIX_INPUT_TASK, (RF_BRICK)(int)Brick, Input, (UnsignedS&)Output, UTL_VOID, UTL_VOID));
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::SetIFMatrixOutput()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// configures the MSB IF matrix output based on input # (1..4) and output # (1..4)
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RFDIAG::SetIFMatrixOutput (const UnsignedS& Brick, const UnsignedS& Input, const UnsignedS& Output)
{
  RFPropertyManager->WriteProperty(UTL_RF_PR_IF_MATRIX, UTL_RF_IF_MATRIX_STRUCT (UTL_RF_IF_MATRIX_OUTPUT_TASK, (RF_BRICK)(int)Brick, Input, (UnsignedS&)Output, UTL_VOID, UTL_VOID));
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::SetIFMatrixOutputGain()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// configures the MSB IF matrix output gain based on output # (1..4)
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RFDIAG::SetIFMatrixOutputGain (const UnsignedS& Brick, const UnsignedS& Output, const BoolS& Gain)
{
  RFPropertyManager->WriteProperty(UTL_RF_PR_IF_MATRIX, UTL_RF_IF_MATRIX_STRUCT (UTL_RF_IF_MATRIX_GAIN_TASK, (RF_BRICK)(int)Brick, UTL_VOID, (UnsignedS&)Output, (BoolS&)Gain, UTL_VOID));
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::ConnectIFMatrixOutput()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// connects the MSB IF matrix output base on output # (1..4) and port # (1..2)
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RFDIAG::ConnectIFMatrixOutput (const UnsignedS& Brick, const UnsignedS& Output, const UnsignedS& Port)
{
  RFPropertyManager->WriteProperty(UTL_RF_PR_IF_MATRIX, UTL_RF_IF_MATRIX_STRUCT (UTL_RF_IF_MATRIX_CONNECT_TASK, (RF_BRICK)(int)Brick, UTL_VOID, (UnsignedS&)Output, UTL_VOID, Port));
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::DisconnectIFMatrixOutput()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// disconnects the MSB IF matrix output base on output # (1..4)
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RFDIAG::DisconnectIFMatrixOutput (const UnsignedS& Brick, const UnsignedS& Output)
{
  RFPropertyManager->WriteProperty(UTL_RF_PR_IF_MATRIX, UTL_RF_IF_MATRIX_STRUCT (UTL_RF_IF_MATRIX_DISCONNECT_TASK, (RF_BRICK)(int)Brick, UTL_VOID, (UnsignedS&)Output, UTL_VOID, UTL_VOID));
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::GetIFMatrixOutput()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// returns the MSB IF matrix output
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
UnsignedS UTL_RFDIAG::GetIFMatrixOutput (const UnsignedS& Brick, const UnsignedS& Input)
{
  UnsignedS output;
  RFPropertyManager->WriteProperty(UTL_RF_PR_IF_MATRIX, UTL_RF_IF_MATRIX_STRUCT (UTL_RF_IF_MATRIX_GET_OUTPUT_TASK, (RF_BRICK)(int)Brick, Input, output, UTL_VOID, UTL_VOID));
  return output;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::GetIFMatrixOutputGain()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// returns the MSB IF matrix gain
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
BoolS UTL_RFDIAG::GetIFMatrixOutputGain (const UnsignedS& Brick, const UnsignedS& Input)
{
  BoolS gain;
  RFPropertyManager->WriteProperty(UTL_RF_PR_IF_MATRIX, UTL_RF_IF_MATRIX_STRUCT (UTL_RF_IF_MATRIX_GET_GAIN_TASK, (RF_BRICK)(int)Brick, Input, UTL_VOID, gain, UTL_VOID));
  return gain;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::Dump()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RFDIAG::Dump(const UnsignedS& Brick)
{
  RFBrickS brick = (RF_BRICK)(int)Brick;
  RFPropertyManager->WriteProperty(UTL_RF_PR_REVISION, UTL_RF_REVISION_STRUCT (UTL_RF_REVISION_DUMP_TASK, brick, UTL_VOID, UTL_VOID));
}


//#####################################################################################################################################################################################################
// MUX MODULE
//#####################################################################################################################################################################################################

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::SetMuxType()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// sets the current mux type (src mux or lo mux)
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RFDIAG::SetMuxType(RF_MUX_TYPE type)
{
  UnsignedS typeS(type);
  RFPropertyManager->WriteProperty(UTL_RF_PR_CONFIGURATION, UTL_RF_CONFIGURATION_STRUCT (UTL_RF_CONFIGURATION_MUX_TYPE_TASK, typeS));
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::IsMuxValid()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// returns true if mux module is present
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
BoolS UTL_RFDIAG::IsMuxValid(const UnsignedS& Brick, const UnsignedS& Module)
{
  return GetMuxCPLDRevision(Brick, (RF_MODULE)(int)Module) > 0;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::GetMuxCPLDRevision()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// returns the mux module CPLD revision from register RF32PD_CLDREV_RESET_REG (0x01) [0..7]
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
UnsignedS UTL_RFDIAG::GetMuxCPLDRevision(const UnsignedS& Brick, const UnsignedS& Module)
{
  UnsignedS revision;
  RFBrickS brick = (RF_BRICK)(int)Brick;
  RFPropertyManager->WriteProperty(UTL_RF_PR_REVISION, UTL_RF_REVISION_STRUCT (UTL_RF_REVISION_MUX_TASK, brick, (RF_MODULE)(int)Module, revision));
  return revision;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::WriteMuxTestRegister()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RFDIAG::WriteMuxTestRegister (const UnsignedS& Brick, const UnsignedS& Module, const UnsignedS& Value)
{
  RFPropertyManager->WriteProperty(UTL_RF_PR_REGISTER, UTL_RF_REGISTER_STRUCT (UTL_RF_REGISTER_MUX_WRITE_TASK, (RF_BRICK)(int)Brick, (RF_MODULE)(int)Module, 0x00, (UnsignedS&)Value));
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::ReadMuxTestRegister()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
UnsignedS UTL_RFDIAG::ReadMuxTestRegister (const UnsignedS& Brick, const UnsignedS& Module)
{
  UnsignedS value;
  RFPropertyManager->WriteProperty(UTL_RF_PR_REGISTER, UTL_RF_REGISTER_STRUCT (UTL_RF_REGISTER_MUX_READ_TASK, (RF_BRICK)(int)Brick, (RF_MODULE)(int)Module, 0x00, value));
  return value;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::WriteMuxRegister()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RFDIAG::WriteMuxRegister (const UnsignedS& Brick, const UnsignedS& Module, const UnsignedS& Address, const UnsignedS& Value)
{
  RFPropertyManager->WriteProperty(UTL_RF_PR_REGISTER, UTL_RF_REGISTER_STRUCT (UTL_RF_REGISTER_MUX_WRITE_TASK, (RF_BRICK)(int)Brick, (RF_MODULE)(int)Module, Address, (UnsignedS&)Value));
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::ReadMuxRegister()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
UnsignedS UTL_RFDIAG::ReadMuxRegister (const UnsignedS& Brick, const UnsignedS& Module, const UnsignedS& Address)
{
  UnsignedS value;
  RFPropertyManager->WriteProperty(UTL_RF_PR_REGISTER, UTL_RF_REGISTER_STRUCT (UTL_RF_REGISTER_MUX_READ_TASK, (RF_BRICK)(int)Brick, (RF_MODULE)(int)Module, Address, value));
  return value;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::ReadMuxMonitor()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
FloatS UTL_RFDIAG::ReadMuxMonitor(const UnsignedS& Brick, const UnsignedS& Module, const RFMuxMonitorS& Monitor)
{
  UTL_DELAY_MANAGER::GetDelayManager()->WaitForSystem();
  FloatS result;
  RFPropertyManager->WriteProperty(UTL_RF_PR_MONITOR, UTL_RF_MONITOR_STRUCT (UTL_RF_MONITOR_MUX_TASK, (RF_BRICK)(int)Brick, (RF_MODULE)(int)Module, UTL_VOID, Monitor, UTL_VOID, UTL_VOID, UTL_VOID,
                                                                             result));
  return result;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::ReadMuxDetector()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
FloatS UTL_RFDIAG::ReadMuxDetector(const UnsignedS& Brick, const UnsignedS& Module, const RFMuxModeS& Mode)
{
  UTL_DELAY_MANAGER::GetDelayManager()->WaitForSystem();
  FloatS result;
  RFPropertyManager->WriteProperty(UTL_RF_PR_MONITOR, UTL_RF_MONITOR_STRUCT (UTL_RF_MONITOR_MUX_DETECTOR_TASK, (RF_BRICK)(int)Brick, (RF_MODULE)(int)Module, UTL_VOID, UTL_VOID, UTL_VOID, Mode,
                                                                             UTL_VOID, result));
  return result;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::GetGeneratorID()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// returns the generator ID for the brick # (1-2), mux # (1-3) and mux input
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
UnsignedS UTL_RFDIAG::GetGeneratorID(const UnsignedS& Brick, const UnsignedS& Module, const RFMuxModeS& Mode)
{
  RFGeneratorS generator;
  RFPropertyManager->WriteProperty(UTL_RF_PR_SOURCE_MUX, UTL_RF_SOURCE_MUX_STRUCT (UTL_RF_SOURCE_MUX_GENERATOR_ID_TASK, (RF_BRICK)(int)Brick, (RF_MODULE)(int)Module, Mode, UTL_VOID, UTL_VOID,
                                                                                   UTL_VOID, generator));
  return (UnsignedS)generator;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::ResetMux()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RFDIAG::ResetMux(const UnsignedS& Brick, const UnsignedS& Module)
{
  RFPropertyManager->WriteProperty(UTL_RF_PR_MUX_SETUP, UTL_RF_MUX_SETUP_STRUCT (UTL_RF_MUX_SETUP_RESET_TASK, (RF_BRICK)(int)Brick, (RF_MODULE)(int)Module, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID,
                                                                                 UTL_VOID, UTL_VOID, UTL_VOID));
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::SetMux()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------- single port version
void UTL_RFDIAG::SetMux(const UnsignedS& Brick, const UnsignedS& Module, const RFMuxModeS& Mode, const FloatS& DSAInput, const UnsignedS& Port, const FloatS& DSAOutput, const BoolS& Gain)
{
  RFPropertyManager->WriteProperty(UTL_RF_PR_MUX_SETUP, UTL_RF_MUX_SETUP_STRUCT (UTL_RF_MUX_SETUP_TASK, (RF_BRICK)(int)Brick, (RF_MODULE)(int)Module, Mode, DSAInput, (RF_PORT)(int)Port, UTL_VOID,
                                                                                 DSAOutput, UTL_VOID, Gain));
}

//---------- multi port version
void UTL_RFDIAG::SetMux(const UnsignedS& Brick, const UnsignedS& Module, const RFMuxModeS& Mode, const FloatS& DSAInput, const BoolS1D& Ports, const FloatS& DSAOutput, const BoolS& Gain)
{
  RFPropertyManager->WriteProperty(UTL_RF_PR_MUX_SETUP, UTL_RF_MUX_SETUP_STRUCT (UTL_RF_MUX_SETUP_TASK, (RF_BRICK)(int)Brick, (RF_MODULE)(int)Module, Mode, DSAInput, UTL_VOID, Ports, DSAOutput,
                                                                                 UTL_VOID, Gain));
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::SetMuxInput()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RFDIAG::SetMuxInput(const UnsignedS& Brick, const UnsignedS& Module, const RFMuxModeS& Mode, const FloatS& DSA)
{
  RFPropertyManager->WriteProperty(UTL_RF_PR_MUX_SETUP, UTL_RF_MUX_SETUP_STRUCT (UTL_RF_MUX_SETUP_INPUT_TASK, (RF_BRICK)(int)Brick, (RF_MODULE)(int)Module, Mode, DSA, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID));
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::SetMuxInputDSA()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RFDIAG::SetMuxInputDSA(const UnsignedS& Brick, const UnsignedS& Module, const RFMuxModeS& Mode, const FloatS& DSA)
{
  RFPropertyManager->WriteProperty(UTL_RF_PR_MUX_SETUP, UTL_RF_MUX_SETUP_STRUCT (UTL_RF_MUX_SETUP_INPUT_DSA_TASK, (RF_BRICK)(int)Brick, (RF_MODULE)(int)Module, Mode, DSA, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID));
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::SetMuxOutput()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------- single port version
void UTL_RFDIAG::SetMuxOutput(const UnsignedS& Brick, const UnsignedS& Module, const UnsignedS& Port, const FloatS& DSA, const BoolS& Gain)
{
  RFPropertyManager->WriteProperty(UTL_RF_PR_MUX_SETUP, UTL_RF_MUX_SETUP_STRUCT (UTL_RF_MUX_SETUP_OUTPUT_TASK, (RF_BRICK)(int)Brick, (RF_MODULE)(int)Module, UTL_VOID, UTL_VOID, (RF_PORT)(int)Port, UTL_VOID, DSA, UTL_VOID, Gain));
}

//---------- multi port version
void UTL_RFDIAG::SetMuxOutput(const UnsignedS& Brick, const UnsignedS& Module, const BoolS1D& Ports, const FloatS& DSA, const BoolS& Gain)
{
  RFPropertyManager->WriteProperty(UTL_RF_PR_MUX_SETUP, UTL_RF_MUX_SETUP_STRUCT (UTL_RF_MUX_SETUP_OUTPUT_TASK, (RF_BRICK)(int)Brick, (RF_MODULE)(int)Module, UTL_VOID, UTL_VOID, UTL_VOID, Ports, DSA, UTL_VOID, Gain));
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::SetMuxOutputDSA()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------- single port version
void UTL_RFDIAG::SetMuxOutputDSA(const UnsignedS& Brick, const UnsignedS& Module, const UnsignedS& Port, const FloatS& DSA)
{
  RFPropertyManager->WriteProperty(UTL_RF_PR_MUX_SETUP, UTL_RF_MUX_SETUP_STRUCT (UTL_RF_MUX_SETUP_OUTPUT_DSA_TASK, (RF_BRICK)(int)Brick, (RF_MODULE)(int)Module, UTL_VOID, UTL_VOID, (RF_PORT)(int)Port, 
                                   UTL_VOID, DSA, UTL_VOID, UTL_VOID));
}

//---------- multi port version
void UTL_RFDIAG::SetMuxOutputDSA(const UnsignedS& Brick, const UnsignedS& Module, const FloatS1D& DSAs)
{
  RFPropertyManager->WriteProperty(UTL_RF_PR_MUX_SETUP, UTL_RF_MUX_SETUP_STRUCT (UTL_RF_MUX_SETUP_OUTPUT_DSA_TASK, (RF_BRICK)(int)Brick, (RF_MODULE)(int)Module, UTL_VOID, UTL_VOID, UTL_VOID, 
                                   UTL_VOID, UTL_VOID, DSAs, UTL_VOID));
}

//---------- multi port version (same dsa)
void UTL_RFDIAG::SetMuxOutputDSA (const UnsignedS& Brick, const UnsignedS& Module, const BoolS1D& Ports, const FloatS& DSA)
{
  RFPropertyManager->WriteProperty(UTL_RF_PR_MUX_SETUP, UTL_RF_MUX_SETUP_STRUCT (UTL_RF_MUX_SETUP_OUTPUT_DSA_TASK, (RF_BRICK)(int)Brick, (RF_MODULE)(int)Module, UTL_VOID, UTL_VOID, UTL_VOID, Ports, 
                                   DSA, UTL_VOID, UTL_VOID));
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::GetMuxOutputDSA()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
FloatS UTL_RFDIAG::GetMuxOutputDSA(const UnsignedS& Brick, const UnsignedS& Module, const UnsignedS& Port)
{
  FloatS DsaVal(UTL_VOID);
  RFPropertyManager->WriteProperty(UTL_RF_PR_MUX_SETUP, UTL_RF_MUX_SETUP_STRUCT (UTL_RF_MUX_SETUP_GET_OUTPUT_DSA_TASK, (RF_BRICK)(int)Brick, (RF_MODULE)(int)Module, UTL_VOID, (RF_PORT)(int)Port, DsaVal));
  return DsaVal;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::GetMuxInputDSA()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
FloatS UTL_RFDIAG::GetMuxInputDSA(const UnsignedS& Brick, const UnsignedS& Module, const RFMuxModeS& Mode)
{
  FloatS DsaVal(UTL_VOID);
  RFPropertyManager->WriteProperty(UTL_RF_PR_MUX_SETUP, UTL_RF_MUX_SETUP_STRUCT (UTL_RF_MUX_SETUP_GET_INPUT_DSA_TASK, (RF_BRICK)(int)Brick, (RF_MODULE)(int)Module, Mode, UTL_VOID, DsaVal));
  return DsaVal;
}


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::SetMuxOutputTerminated()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------- single port version
void UTL_RFDIAG::SetMuxOutputTerminated(const UnsignedS& Brick, const UnsignedS& Module, const UnsignedS& Port)
{
  RFPropertyManager->WriteProperty(UTL_RF_PR_MUX_SETUP, UTL_RF_MUX_SETUP_STRUCT (UTL_RF_MUX_SETUP_OUTPUT_TERMINATED_TASK, (RF_BRICK)(int)Brick, (RF_MODULE)(int)Module, UTL_VOID, UTL_VOID, 
                                   (RF_PORT)(int)Port, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID));
}

//---------- multi port version
void UTL_RFDIAG::SetMuxOutputTerminated(const UnsignedS& Brick, const UnsignedS& Module, const BoolS1D& Ports)
{
  RFPropertyManager->WriteProperty(UTL_RF_PR_MUX_SETUP, UTL_RF_MUX_SETUP_STRUCT (UTL_RF_MUX_SETUP_OUTPUT_TERMINATED_TASK, (RF_BRICK)(int)Brick, (RF_MODULE)(int)Module, UTL_VOID, UTL_VOID, UTL_VOID, 
                                   Ports, UTL_VOID, UTL_VOID, UTL_VOID));
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::SetMuxSrcNoise()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RFDIAG::SetMuxSrcNoise(const UnsignedS& Brick, const UnsignedS& Module, const BoolS& NoiseOn)
{
  RFPropertyManager->WriteProperty(UTL_RF_PR_MUX_SETUP, UTL_RF_MUX_SETUP_STRUCT (UTL_RF_MUX_SETUP_INPUT_TASK, (RF_BRICK)(int)Brick, (RF_MODULE)(int)Module, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, 
                                   UTL_VOID, UTL_VOID, UTL_VOID, NoiseOn));
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::SetMuxDigPot()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RFDIAG::SetMuxDigPot (const UnsignedS& Brick, const UnsignedS& Module, const RFPortDigPotS& DigPot, const UnsignedS& Value)
{
  RFPropertyManager->WriteProperty(UTL_RF_PR_MUX_SETUP, UTL_RF_MUX_SETUP_STRUCT (UTL_RF_MUX_SETUP_INPUT_TASK, (RF_BRICK)(int)Brick, (RF_MODULE)(int)Module, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, 
                                   UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, Value));
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::CalibrateMuxPA()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RFDIAG::CalibrateMuxPA (const UnsignedS& Brick, const UnsignedS& Module, const RFPortDigPotS& DigPot)
{
  RFPropertyManager->WriteProperty(UTL_RF_PR_MUX_SETUP, UTL_RF_MUX_SETUP_STRUCT (UTL_RF_MUX_SETUP_CAL_PA_TASK, (RF_BRICK)(int)Brick, (RF_MODULE)(int)Module, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, 
                                   UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, (int)DigPot));
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::FlipMuxSwitches()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RFDIAG::FlipMuxSwitches(const UnsignedS& Brick, const UnsignedS& Module, const RF_MUX_SWITCH Switch)
{
  RFPropertyManager->WriteProperty(UTL_RF_PR_MODULE_SWITCHES, UTL_RF_MODULE_SWITCHES_STRUCT (UTL_RF_MODULE_SWITCHES_MUX_TASK, (RF_BRICK)(int)Brick, (RF_MODULE)(int)Module, Switch, UTL_VOID));
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::DumpMux()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RFDIAG::DumpMux(const UnsignedS& Brick, const UnsignedS& Module)
{
  RFPropertyManager->WriteProperty(UTL_RF_PR_MUX_SETUP, UTL_RF_MUX_SETUP_STRUCT (UTL_RF_MUX_SETUP_DUMP_TASK, (RF_BRICK)(int)Brick, (RF_MODULE)(int)Module, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, 
                                   UTL_VOID, UTL_VOID, UTL_VOID));
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::GetRelayCount()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RFDIAG::GetRelayCount(const UnsignedS& Brick, UnsignedS1D& outputSwitchCount)
{
  RFPropertyManager->WriteProperty(UTL_RF_PR_MODULE_SWITCHES, UTL_RF_MODULE_SWITCHES_STRUCT (UTL_RF_MODULE_SWITCHES_GET_COUNT_TASK, (RF_BRICK)(int)Brick, (RF_MODULE)(int)1, 0, outputSwitchCount));
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::SetRelayCount()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RFDIAG::SetRelayCount(const UnsignedS& Brick, UnsignedS1D& inputSwitchCount)
{
  RFPropertyManager->WriteProperty(UTL_RF_PR_MODULE_SWITCHES, UTL_RF_MODULE_SWITCHES_STRUCT (UTL_RF_MODULE_SWITCHES_SET_COUNT_TASK, (RF_BRICK)(int)Brick, (RF_MODULE)(int)1, 0, inputSwitchCount));
}


//#####################################################################################################################################################################################################
// PORT MODULE
//#####################################################################################################################################################################################################

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::IsPortValid()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// returns true if port module is present
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
BoolS UTL_RFDIAG::IsPortValid(const UnsignedS& Brick, const UnsignedS& Module)
{
  return GetPortCPLDRevision(Brick, Module) > 0;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::GetPortCPLDRevision()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// returns the port module CPLD revision from register RF32PD_CLDREV_RESET_REG (0x01) [0..7]
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
UnsignedS UTL_RFDIAG::GetPortCPLDRevision(const UnsignedS& Brick, const UnsignedS& Module)
{
  UnsignedS revision;
  RFBrickS brick = (RF_BRICK)(int)Brick;
  RFPropertyManager->WriteProperty(UTL_RF_PR_REVISION, UTL_RF_REVISION_STRUCT (UTL_RF_REVISION_PORT_TASK, brick, (RF_MODULE)(int)Module, revision));
  return revision;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::WritePortTestRegister()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RFDIAG::WritePortTestRegister (const UnsignedS& Brick, const UnsignedS& Module, const UnsignedS& Value)
{
  RFPropertyManager->WriteProperty(UTL_RF_PR_REGISTER, UTL_RF_REGISTER_STRUCT (UTL_RF_REGISTER_PORT_WRITE_TASK, (RF_BRICK)(int)Brick, (RF_MODULE)(int)Module, 0x00, (UnsignedS&)Value));
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::ReadPortTestRegister()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
UnsignedS UTL_RFDIAG::ReadPortTestRegister (const UnsignedS& Brick, const UnsignedS& Module)
{
  UnsignedS value;
  RFPropertyManager->WriteProperty(UTL_RF_PR_REGISTER, UTL_RF_REGISTER_STRUCT (UTL_RF_REGISTER_PORT_READ_TASK, (RF_BRICK)(int)Brick, (RF_MODULE)(int)Module, 0x00, value));
  return value;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::WritePortRegister()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RFDIAG::WritePortRegister (const UnsignedS& Brick, const UnsignedS& Module, const UnsignedS& Address, const UnsignedS& Value)
{
  RFPropertyManager->WriteProperty(UTL_RF_PR_REGISTER, UTL_RF_REGISTER_STRUCT (UTL_RF_REGISTER_PORT_WRITE_TASK, (RF_BRICK)(int)Brick, (RF_MODULE)(int)Module, Address, (UnsignedS&)Value));
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::ReadPortRegister()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
UnsignedS UTL_RFDIAG::ReadPortRegister (const UnsignedS& Brick, const UnsignedS& Module, const UnsignedS& Address)
{
  UnsignedS value;
  RFPropertyManager->WriteProperty(UTL_RF_PR_REGISTER, UTL_RF_REGISTER_STRUCT (UTL_RF_REGISTER_PORT_READ_TASK, (RF_BRICK)(int)Brick, (RF_MODULE)(int)Module, Address, value));
  return value;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::ReadPortMonitor()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
FloatS UTL_RFDIAG::ReadPortMonitor(const UnsignedS& Brick, const UnsignedS& Module, const RFPortMonitorS& Monitor, const FloatS& DetectorWait)
{
  FloatS result;
  UTL_DELAY_MANAGER::GetDelayManager()->WaitForSystem();
  RFPropertyManager->WriteProperty(UTL_RF_PR_MONITOR, UTL_RF_MONITOR_STRUCT (UTL_RF_MONITOR_PORT_TASK, (RF_BRICK)(int)Brick, (RF_MODULE)(int)Module, UTL_VOID, UTL_VOID, Monitor, UTL_VOID, DetectorWait, result));
  return result;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::ResetPort()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RFDIAG::ResetPort(const UnsignedS& Brick, const UnsignedS& Module)
{
  RFPropertyManager->WriteProperty(UTL_RF_PR_PORT_SETUP_SRC, UTL_RF_PORT_SETUP_SRC_STRUCT (UTL_RF_PORT_SETUP_SRC_RESET_TASK, (RF_BRICK)(int)Brick, (RF_MODULE)(int)Module, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID,
                                                                                             UTL_VOID));
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::SetPortSrc()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RFDIAG::SetPortSrc(const UnsignedS& Brick, const UnsignedS& Module, const RFPortSrcModeS& Mode, const FloatS& DSAInput, const BoolS& Gain, const UnsignedS& Port, const FloatS& DSAOutput)
{
  RFPropertyManager->WriteProperty(UTL_RF_PR_PORT_SETUP_SRC, UTL_RF_PORT_SETUP_SRC_STRUCT (UTL_RF_PORT_SETUP_SRC_TASK, (RF_BRICK)(int)Brick, (RF_MODULE)(int)Module, Mode, DSAInput, UTL_VOID, Gain, (RF_PORT)(int)Port, DSAOutput));
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::SetPortSrcInput()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RFDIAG::SetPortSrcInput(const UnsignedS& Brick, const UnsignedS& Module, const RFPortSrcModeS& Mode, const FloatS& DSA, const BoolS& Gain)
{
  RFPropertyManager->WriteProperty(UTL_RF_PR_PORT_SETUP_SRC, UTL_RF_PORT_SETUP_SRC_STRUCT (UTL_RF_PORT_SETUP_SRC_INPUT_TASK, (RF_BRICK)(int)Brick, (RF_MODULE)(int)Module, Mode, DSA, UTL_VOID, Gain, UTL_VOID, UTL_VOID));
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::SetPortSrcInputDSA()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RFDIAG::SetPortSrcInputDSA(const UnsignedS& Brick, const UnsignedS& Module, const RFPortSrcModeS& Mode, const FloatS& DSA)
{
  RFPropertyManager->WriteProperty(UTL_RF_PR_PORT_SETUP_SRC, UTL_RF_PORT_SETUP_SRC_STRUCT (UTL_RF_PORT_SETUP_SRC_INPUT_DSA_TASK, (RF_BRICK)(int)Brick, (RF_MODULE)(int)Module, Mode, DSA, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID));
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::GetPortSrcInputDSA()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
FloatS UTL_RFDIAG::GetPortSrcInputDSA(const UnsignedS& Brick, const UnsignedS& Module, const RFPortSrcModeS& Mode)
{
  FloatS dsaIn(UTL_VOID);
  RFPropertyManager->WriteProperty(UTL_RF_PR_PORT_SETUP_SRC, UTL_RF_PORT_SETUP_SRC_STRUCT (UTL_RF_PORT_SETUP_SRC_GET_INPUT_DSA_TASK, (RF_BRICK)(int)Brick, (RF_MODULE)(int)Module, Mode, UTL_VOID, dsaIn, UTL_VOID));
  return dsaIn;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::SetPortSrcOutput()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RFDIAG::SetPortSrcOutput(const UnsignedS& Brick, const UnsignedS& Module, const UnsignedS& Port, const FloatS& DSA)
{
  RFPropertyManager->WriteProperty(UTL_RF_PR_PORT_SETUP_SRC, UTL_RF_PORT_SETUP_SRC_STRUCT (UTL_RF_PORT_SETUP_SRC_OUTPUT_TASK, (RF_BRICK)(int)Brick, (RF_MODULE)(int)Module, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID,
                                                                                                                                                                                     (RF_PORT)(int)Port, DSA));
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::SetPortSrcOutputDSA()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------- brick/module version
void UTL_RFDIAG::SetPortSrcOutputDSA(const UnsignedS& Brick, const UnsignedS& Module, const UnsignedS& Port, const FloatS& DSA)
{
  RFPropertyManager->WriteProperty(UTL_RF_PR_PORT_SETUP_SRC, UTL_RF_PORT_SETUP_SRC_STRUCT (UTL_RF_PORT_SETUP_SRC_OUTPUT_DSA_TASK, (RF_BRICK)(int)Brick, (RF_MODULE)(int)Module, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID,
 (RF_PORT)(int)Port, DSA));
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::GetPortSrcOutputDSA()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
FloatS UTL_RFDIAG::GetPortSrcOutputDSA(const UnsignedS& Brick, const UnsignedS& Module, const UnsignedS& Port)
{
  FloatS dsaOut(UTL_VOID);
  RFPropertyManager->WriteProperty(UTL_RF_PR_PORT_SETUP_SRC, UTL_RF_PORT_SETUP_SRC_STRUCT (UTL_RF_PORT_SETUP_SRC_GET_OUTPUT_DSA_TASK, (RF_BRICK)(int)Brick, (RF_MODULE)(int)Module, UTL_VOID, (RF_PORT)(int)Port, dsaOut, UTL_VOID));
  return dsaOut;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::SetPortSrcNoise()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RFDIAG::SetPortSrcNoise(const UnsignedS& Brick, const UnsignedS& Module, const BoolS& Noise, const UnsignedS& Port)
{
  RFPropertyManager->WriteProperty(UTL_RF_PR_PORT_SETUP_SRC, UTL_RF_PORT_SETUP_SRC_STRUCT (UTL_RF_PORT_SETUP_SRC_NOISE_TASK, (RF_BRICK)(int)Brick, (RF_MODULE)(int)Module, UTL_VOID, UTL_VOID, Noise, UTL_VOID, (RF_PORT)(int)Port,
                                                                                                                                                                                     UTL_VOID));
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::SetPortRcv()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RFDIAG::SetPortRcv(const UnsignedS& Brick, const UnsignedS& Module, const UnsignedS& Port, const RFPortRcvModeS& Mode, const FloatS& DSAIn, const BoolS& Gain1, const BoolS& Gain2,
                            const RFPortDiscriminatorS& Discriminator, const BoolS& Gain3, const BoolS& LOTerminated, const BoolS& LOLowFrequency, const RFPortDiplexerS& Diplexer,
                            const FloatS& DSA, const RFPortFilterS& Filter, const FloatS& DSAVector)
{
  RFPropertyManager->WriteProperty(UTL_RF_PR_PORT_SETUP_RCV, UTL_RF_PORT_SETUP_RCV_STRUCT (UTL_RF_PORT_SETUP_RCV_TASK, (RF_BRICK)(int)Brick, (RF_MODULE)(int)Module, (RF_PORT)(int)Port, Mode, DSAIn, Gain1, Gain2, Discriminator,
                                                                                                                                                                                     Gain3, LOTerminated, LOLowFrequency, Diplexer, DSA, Filter, DSAVector));
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::GetPortRcvIFDSA()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
FloatS UTL_RFDIAG::GetPortRcvIFDSA(const UnsignedS& Brick, const UnsignedS& Module)
{
  FloatS ifDSA(UTL_VOID);
  RFPropertyManager->WriteProperty(UTL_RF_PR_PORT_SETUP_RCV, UTL_RF_PORT_SETUP_RCV_STRUCT (UTL_RF_PORT_SETUP_RCV_GET_IF_DSA_TASK, (RF_BRICK)(int)Brick, (RF_MODULE)(int)Module, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID,
                                                                                           UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, ifDSA));
  return ifDSA;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::SetPortRcvInput()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RFDIAG::SetPortRcvInput(const UnsignedS& Brick, const UnsignedS& Module, const UnsignedS& Port, const RFPortRcvModeS& Mode, const FloatS& DSA, const BoolS& Gain, const FloatS& DSAVector)
{
  RFPropertyManager->WriteProperty(UTL_RF_PR_PORT_SETUP_RCV, UTL_RF_PORT_SETUP_RCV_STRUCT (UTL_RF_PORT_SETUP_RCV_INPUT_TASK, (RF_BRICK)(int)Brick, (RF_MODULE)(int)Module, (RF_PORT)(int)Port, Mode, DSA, Gain, UTL_VOID, UTL_VOID,
                                                                                                                                                                                     UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, DSAVector));
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::SetPortRcvRF()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RFDIAG::SetPortRcvRF(const UnsignedS& Brick, const UnsignedS& Module, const BoolS& Gain1, const RFPortDiscriminatorS& Discriminator, const BoolS& Gain2, const BoolS& LOTerminated,
                              const BoolS& LOLowFrequency)
{
  RFPropertyManager->WriteProperty(UTL_RF_PR_PORT_SETUP_RCV, UTL_RF_PORT_SETUP_RCV_STRUCT (UTL_RF_PORT_SETUP_RCV_RF_TASK, (RF_BRICK)(int)Brick, (RF_MODULE)(int)Module, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, Gain1, Discriminator,
                                                                                           Gain2, LOTerminated, LOLowFrequency, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID));
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::SetPortRcvRFDiscriminator()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RFDIAG::SetPortRcvRFDiscriminator(const UnsignedS& Brick, const UnsignedS& Module, const RFPortDiscriminatorS& Discriminator)
{
  RFPropertyManager->WriteProperty(UTL_RF_PR_PORT_SETUP_RCV, UTL_RF_PORT_SETUP_RCV_STRUCT (UTL_RF_PORT_SETUP_RCV_DISCRIMINATOR_TASK, (RF_BRICK)(int)Brick, (RF_MODULE)(int)Module, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID,
                                                                                           Discriminator, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID));
}

void UTL_RFDIAG::SetPortRcvRFDiscriminator(const PinML& Pins, const RFPortDiscriminatorS& Discriminator)
{
  RFPropertyManager->WriteProperty(UTL_RF_PR_PORT_DISCRIMINATOR, Pins, RFPortDiscriminatorM1D(Pins.GetNumPins(), RFPortDiscriminatorM(Discriminator)));
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::SetPortRcvIF()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RFDIAG::SetPortRcvIF(const UnsignedS& Brick, const UnsignedS& Module, const RFPortDiplexerS& Diplexer, const FloatS& DSA, const RFPortFilterS& Filter)
{
  RFPropertyManager->WriteProperty(UTL_RF_PR_PORT_SETUP_RCV, UTL_RF_PORT_SETUP_RCV_STRUCT (UTL_RF_PORT_SETUP_RCV_IF_TASK, (RF_BRICK)(int)Brick, (RF_MODULE)(int)Module, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID,
                                                                                           UTL_VOID, UTL_VOID, UTL_VOID, Diplexer, DSA, Filter, UTL_VOID));
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::SetPortOutputDSA()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------- Unsigned version
void UTL_RFDIAG::SetPortOutputDSA (const PinML& Pins, const UnsignedM1D& DSAs)
{
  SetPortOutputDSA(Pins, FloatM1D(DSAs) / 4.0);
}

//---------- Float version
void UTL_RFDIAG::SetPortOutputDSA (const PinML& Pins, const FloatM1D& DSAs)
{
  RFPropertyManager->WriteProperty (UTL_RF_PR_PORT_OUTPUT_DSA, Pins, DSAs);
}

//---------- Brick, Module and Port Version
void UTL_RFDIAG::SetPortOutputDSA(const UnsignedS& Brick, const UnsignedS& Module, const UnsignedS& Port, const FloatS& DSA)
{
RFPropertyManager->WriteProperty(UTL_RF_PR_PORT_SETUP_RCV, UTL_RF_PORT_SETUP_RCV_STRUCT (UTL_RF_PORT_SETUP_RCV_OUTPUT_DSA_TASK, (RF_BRICK)(int)Brick, (RF_MODULE)(int)Module, (RF_PORT)(int)Port, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID,
                                                                                                                                                                                     UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, DSA, UTL_VOID, UTL_VOID));
}


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::SetPortVectorDSA()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------- Unsigned version
void UTL_RFDIAG::SetPortVectorDSA (const PinML& Pins, const UnsignedM1D& DSAs)
{
  SetPortVectorDSA(Pins, FloatM1D(DSAs) / 4.0);
}

//---------- Float version
void UTL_RFDIAG::SetPortVectorDSA (const PinML& Pins, const FloatM1D& DSAs)
{
  RFPropertyManager->WriteProperty (UTL_RF_PR_PORT_VECTOR_DSA, Pins, DSAs);
}

//---------- Brick, Module and Port Version
void UTL_RFDIAG::SetPortVectorDSA(const UnsignedS& Brick, const UnsignedS& Module, const UnsignedS& Port, const FloatS& DSA)
{
RFPropertyManager->WriteProperty(UTL_RF_PR_PORT_SETUP_RCV, UTL_RF_PORT_SETUP_RCV_STRUCT (UTL_RF_PORT_SETUP_RCV_VECTOR_DSA_TASK, (RF_BRICK)(int)Brick, (RF_MODULE)(int)Module, (RF_PORT)(int)Port, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID,
                                                                                                                                                                                     UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, DSA));
}
//---------- Readback version
FloatS UTL_RFDIAG::GetPortVectorDSA(const UnsignedS& Brick, const UnsignedS& Module, const UnsignedS& Port)
{
  FloatS getDsa(UTL_VOID);
RFPropertyManager->WriteProperty(UTL_RF_PR_PORT_SETUP_RCV, UTL_RF_PORT_SETUP_RCV_STRUCT (UTL_RF_PORT_SETUP_RCV_GET_VECTOR_DSA_TASK, (RF_BRICK)(int)Brick, (RF_MODULE)(int)Module, (RF_PORT)(int)Port, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID,
                                                                                         UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, getDsa));
  return getDsa;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::FlipPortSwitches()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RFDIAG::FlipPortSwitches(const UnsignedS& Brick, const UnsignedS& Module, const RF_PORT_SWITCH Switch)
{
  RFPropertyManager->WriteProperty(UTL_RF_PR_MODULE_SWITCHES, UTL_RF_MODULE_SWITCHES_STRUCT (UTL_RF_MODULE_SWITCHES_PORT_TASK, (RF_BRICK)(int)Brick, (RF_MODULE)(int)Module, Switch, UTL_VOID));
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::EraseFlash()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RFDIAG::EraseFlash(const UnsignedS& Brick, const UnsignedS& Module)
{
  RFPropertyManager->WriteProperty(UTL_RF_PR_MODULE_FLASH, UTL_RF_MODULE_FLASH_STRUCT (UTL_RF_MODULE_FLASH_ERASE_TASK, (RF_BRICK)(int)Brick, (RF_MODULE)(int)Module, UTL_VOID, UTL_VOID));
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::WriteFlash()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RFDIAG::WriteFlash(const UnsignedS& Brick, const UnsignedS& Module, const UnsignedS& Address, const UnsignedS& Value)
{
  RFPropertyManager->WriteProperty(UTL_RF_PR_MODULE_FLASH, UTL_RF_MODULE_FLASH_STRUCT (UTL_RF_MODULE_FLASH_WRITE_TASK, (RF_BRICK)(int)Brick, (RF_MODULE)(int)Module, Address, (UnsignedS&)Value));
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::ReadFlash()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
UnsignedS UTL_RFDIAG::ReadFlash(const UnsignedS& Brick, const UnsignedS& Module, const UnsignedS& Address)
{
  UnsignedS value;
  RFPropertyManager->WriteProperty(UTL_RF_PR_MODULE_FLASH, UTL_RF_MODULE_FLASH_STRUCT (UTL_RF_MODULE_FLASH_READ_TASK, (RF_BRICK)(int)Brick, (RF_MODULE)(int)Module, Address, value));
  return value;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::DumpPort()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RFDIAG::DumpPort(const UnsignedS& Brick, const UnsignedS& Module)
{
  RFPropertyManager->WriteProperty(UTL_RF_PR_PORT_SETUP_SRC, UTL_RF_PORT_SETUP_SRC_STRUCT (UTL_RF_PORT_SETUP_SRC_DUMP_TASK, (RF_BRICK)(int)Brick, (RF_MODULE)(int)Module, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, 
  UTL_VOID));
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::SetPortDigPot()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RFDIAG::SetPortDigPot (const UnsignedS& Brick, const UnsignedS& Module, const RFPortDigPotS& DigPot, const UnsignedS& Value)
{
  RFPropertyManager->WriteProperty(UTL_RF_PR_PORT_DIG_POT, UTL_RF_PORT_DIG_POT_STRUCT (UTL_RF_PORT_DIG_POT_TASK, (RF_BRICK)(int)Brick, (RF_MODULE)(int)Module, DigPot, Value));
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::GetPortDigPot()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
UnsignedS UTL_RFDIAG::GetPortDigPot (const UnsignedS& Brick, const UnsignedS& Module, const RFPortDigPotS& DigPot)
{
  UnsignedS dPotVal;
  RFPropertyManager->WriteProperty(UTL_RF_PR_PORT_DIG_POT, UTL_RF_PORT_DIG_POT_STRUCT (UTL_RF_PORT_DIG_POT_GET_TASK, (RF_BRICK)(int)Brick, (RF_MODULE)(int)Module, DigPot, UTL_VOID, dPotVal));
  return dPotVal;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::CalibratePA()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RFDIAG::CalibratePA (const UnsignedS& Brick, const UnsignedS& Module, const RFPortDigPotS& DigPot)
{
  RFPropertyManager->WriteProperty(UTL_RF_PR_PORT_DIG_POT, UTL_RF_PORT_DIG_POT_STRUCT (UTL_RF_PORT_DIG_POT_CAL_PA_TASK, (RF_BRICK)(int)Brick, (RF_MODULE)(int)Module, DigPot, UTL_VOID));
}

//#####################################################################################################################################################################################################
// Generic Module APIs
//#####################################################################################################################################################################################################
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::IsModuleValid()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// returns true if Module is present
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
BoolS UTL_RFDIAG::IsModuleValid(const UnsignedS& Brick, const UnsignedS& Module)
{
  return GetModuleCPLDRevision(Brick, Module) > 0;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::GetModuleCPLDRevision()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// returns the CPLD revision from the Module register RF32PD_CLDREV_RESET_REG (0x01) [0..7]
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
UnsignedS UTL_RFDIAG::GetModuleCPLDRevision(const UnsignedS& Brick, const UnsignedS& Module)
{
  UnsignedS revision;
  RFBrickS brick = (RF_BRICK)(int)Brick;
  RFPropertyManager->WriteProperty(UTL_RF_PR_REVISION, UTL_RF_REVISION_STRUCT (UTL_RF_REVISION_MODULE_TASK, brick, (RF_MODULE)(int)Module, revision));
  return revision;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::WriteModuleTestRegister()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RFDIAG::WriteModuleTestRegister (const UnsignedS& Brick, const UnsignedS& Module, const UnsignedS& Value)
{
  RFPropertyManager->WriteProperty(UTL_RF_PR_REGISTER, UTL_RF_REGISTER_STRUCT (UTL_RF_REGISTER_MODULE_WRITE_TASK, (RF_BRICK)(int)Brick, (RF_MODULE)(int)Module, 0x00, (UnsignedS&)Value));
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::ReadModuleTestRegister()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
UnsignedS UTL_RFDIAG::ReadModuleTestRegister (const UnsignedS& Brick, const UnsignedS& Module, UnsignedS SimValue)
{
  UnsignedS value = SimValue;
  RFPropertyManager->WriteProperty(UTL_RF_PR_REGISTER, UTL_RF_REGISTER_STRUCT (UTL_RF_REGISTER_MODULE_READ_TASK, (RF_BRICK)(int)Brick, (RF_MODULE)(int)Module, 0x00, value));
  return value;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::WriteModuleRegister()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RFDIAG::WriteModuleRegister (const UnsignedS& Brick, const UnsignedS& Module, const UnsignedS& Address, const UnsignedS& Value)
{
  RFPropertyManager->WriteProperty(UTL_RF_PR_REGISTER, UTL_RF_REGISTER_STRUCT (UTL_RF_REGISTER_MODULE_WRITE_TASK, (RF_BRICK)(int)Brick, (RF_MODULE)(int)Module, Address, (UnsignedS&)Value));
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::ReadModuleRegister()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
UnsignedS UTL_RFDIAG::ReadModuleRegister (const UnsignedS& Brick, const UnsignedS& Module, const UnsignedS& Address, UnsignedS SimValue)
{
  UnsignedS value = SimValue;
  RFPropertyManager->WriteProperty(UTL_RF_PR_REGISTER, UTL_RF_REGISTER_STRUCT (UTL_RF_REGISTER_MODULE_READ_TASK, (RF_BRICK)(int)Brick, (RF_MODULE)(int)Module, Address, value));
  return value;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::ResetModule()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RFDIAG::ResetModule(const UnsignedS& Brick, const UnsignedS& Module)
{
  RFPropertyManager->WriteProperty(UTL_RF_PR_MODULE_SETUP, UTL_RF_MODULE_SETUP_STRUCT (UTL_RF_MODULE_SETUP_RESET_TASK, (RF_BRICK)(int)Brick, (RF_MODULE)(int)Module));
}


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::DumpModule()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RFDIAG::DumpModule(const UnsignedS& Brick, const UnsignedS& Module)
{
  RFPropertyManager->WriteProperty(UTL_RF_PR_MODULE_SETUP, UTL_RF_MODULE_SETUP_STRUCT (UTL_RF_MODULE_SETUP_DUMP_TASK, (RF_BRICK)(int)Brick, (RF_MODULE)(int)Module));
}

//#####################################################################################################################################################################################################
// HARMONIC MEASUREMENT MODULE Specific APIs
//#####################################################################################################################################################################################################

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::IsHmmValid()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// returns true if HMM is present
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
BoolS UTL_RFDIAG::IsHmmValid(const UnsignedS& Brick, const UnsignedS& Module)
{
  return GetHmmCPLDRevision(Brick, Module) > 0;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::GetHmmCPLDRevision()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// returns the HMM CPLD revision from register RF32PD_CLDREV_RESET_REG (0x01) [0..7]
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
UnsignedS UTL_RFDIAG::GetHmmCPLDRevision(const UnsignedS& Brick, const UnsignedS& Module)
{
  UnsignedS revision;
  RFBrickS brick = (RF_BRICK)(int)Brick;
  RFPropertyManager->WriteProperty(UTL_RF_PR_REVISION, UTL_RF_REVISION_STRUCT (UTL_RF_REVISION_HMM_TASK, brick, (RF_MODULE)(int)Module, revision));
  return revision;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::WriteHmmTestRegister()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RFDIAG::WriteHmmTestRegister (const UnsignedS& Brick, const UnsignedS& Module, const UnsignedS& Value)
{
  RFPropertyManager->WriteProperty(UTL_RF_PR_REGISTER, UTL_RF_REGISTER_STRUCT (UTL_RF_REGISTER_HMM_WRITE_TASK, (RF_BRICK)(int)Brick, (RF_MODULE)(int)Module, 0x00, (UnsignedS&)Value));
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::ReadHmmTestRegister()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
UnsignedS UTL_RFDIAG::ReadHmmTestRegister (const UnsignedS& Brick, const UnsignedS& Module, UnsignedS SimValue)
{
  UnsignedS value = SimValue;
  RFPropertyManager->WriteProperty(UTL_RF_PR_REGISTER, UTL_RF_REGISTER_STRUCT (UTL_RF_REGISTER_HMM_READ_TASK, (RF_BRICK)(int)Brick, (RF_MODULE)(int)Module, 0x00, value));
  return value;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::WriteHmmRegister()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RFDIAG::WriteHmmRegister (const UnsignedS& Brick, const UnsignedS& Module, const UnsignedS& Address, const UnsignedS& Value)
{
  RFPropertyManager->WriteProperty(UTL_RF_PR_REGISTER, UTL_RF_REGISTER_STRUCT (UTL_RF_REGISTER_HMM_WRITE_TASK, (RF_BRICK)(int)Brick, (RF_MODULE)(int)Module, Address, (UnsignedS&)Value));
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::ReadHmmRegister()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
UnsignedS UTL_RFDIAG::ReadHmmRegister (const UnsignedS& Brick, const UnsignedS& Module, const UnsignedS& Address, UnsignedS SimValue)
{
  UnsignedS value = SimValue;
  RFPropertyManager->WriteProperty(UTL_RF_PR_REGISTER, UTL_RF_REGISTER_STRUCT (UTL_RF_REGISTER_HMM_READ_TASK, (RF_BRICK)(int)Brick, (RF_MODULE)(int)Module, Address, value));
  return value;
}
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::ReadHmmMonitor()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
FloatS UTL_RFDIAG::ReadHmmMonitor(const UnsignedS& Brick, const UnsignedS& Module, const RFHmmMonitorS& Monitor, const FloatS& DetectorWait)
{
  FloatS result;
  UTL_DELAY_MANAGER::GetDelayManager()->WaitForSystem();
  RFPropertyManager->WriteProperty(UTL_RF_PR_HMM_MONITOR, UTL_RF_HMM_MONITOR_STRUCT (UTL_RF_MONITOR_HMM_TASK, (RF_BRICK)(int)Brick, (RF_MODULE)(int)Module, Monitor, DetectorWait, result));
  return result;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::SetHmmRcvIF()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RFDIAG::SetHmmRcvIF(const UnsignedS& Brick, const UnsignedS& Module, const FloatS& DSA, const RFHmmIFFilterS& Filter, const UnsignedS& Chan)
{
  RFPropertyManager->WriteProperty(UTL_RF_PR_HMM_SETUP, UTL_RF_HMM_SETUP_STRUCT (UTL_RF_HMM_SETUP_IF_RCV_TASK, (RF_BRICK)(int)Brick, (RF_MODULE)(int)Module, 
                                                                                 DSA, Filter, (RF_PORT)(int)Chan));
}
// UTL_RFDIAG::SetHmmIFDSA()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RFDIAG::SetHmmIFDSA(const UnsignedS& Brick, const UnsignedS& Module, const FloatS& DSA, const UnsignedS& Chan)
{
  RFPropertyManager->WriteProperty(UTL_RF_PR_HMM_SETUP, UTL_RF_HMM_SETUP_STRUCT (UTL_RF_HMM_SETUP_IF_DSA_TASK, (RF_BRICK)(int)Brick, (RF_MODULE)(int)Module, 
                                                                                 DSA, UTL_VOID, (RF_PORT)(int)Chan));
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::SetHmmIFFilter()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RFDIAG::SetHmmIFFilter (const UnsignedS& Brick, const UnsignedS& Module, const RFHmmIFFilterS& Filter, const UnsignedS& Chan)
{
  RFPropertyManager->WriteProperty(UTL_RF_PR_HMM_SETUP, UTL_RF_HMM_SETUP_STRUCT (UTL_RF_HMM_SETUP_IF_FILTER_TASK, (RF_BRICK)(int)Brick, (RF_MODULE)(int)Module, 
                                                                                 UTL_VOID, Filter, (RF_PORT)(int)Chan));
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::SetHmmDigPot()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RFDIAG::SetHmmDigPot (const UnsignedS& Brick, const UnsignedS& Module, const RFHmmDigPotS& DigPot, const UnsignedS& Value)
{
  RFPropertyManager->WriteProperty(UTL_RF_PR_HMM_DIG_POT, UTL_RF_HMM_DIG_POT_STRUCT (UTL_RF_HMM_DIG_POT_TASK, (RF_BRICK)(int)Brick, (RF_MODULE)(int)Module, DigPot, Value, UTL_VOID));
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::CalibrateHmmLO()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RFDIAG::CalibrateHmmLO (const UnsignedS& Brick, const UnsignedS& Module, const UnsignedS& Chan)
{
  RFPropertyManager->WriteProperty(UTL_RF_PR_HMM_DIG_POT, UTL_RF_HMM_DIG_POT_STRUCT (UTL_RF_HMM_DIG_POT_CAL_LO_TASK, (RF_BRICK)(int)Brick, (RF_MODULE)(int)Module, UTL_VOID, UTL_VOID, (RF_PORT)(int)Chan));
}


//#####################################################################################################################################################################################################
// RedDragon MSB Specific APIs
//#####################################################################################################################################################################################################

void UTL_RFDIAG::SetIFFilter(const UnsignedS& Brick, const UnsignedS& Input, const RFMSBFilterS& Filter)
{
    RFPropertyManager->WriteProperty(UTL_RF_PR_MSB_CONTROL, UTL_RF_PR_MSB_CONTROL_STRUCT (UTL_RF_PR_MSB_SET_IF_FILTER_TASK, (RF_BRICK)(int)Brick, (RF_MODULE)(int)Input, Filter));
}

void UTL_RFDIAG::SetIFDSA(const UnsignedS& Brick, const UnsignedS& Input, const FloatS& DSAValue)
{
    RFPropertyManager->WriteProperty(UTL_RF_PR_MSB_CONTROL, UTL_RF_PR_MSB_CONTROL_STRUCT (UTL_RF_PR_MSB_SET_IF_DSA_TASK, (RF_BRICK)(int)Brick, (RF_MODULE)(int)Input, DSAValue));
}
FloatS UTL_RFDIAG::GetIFDSA(const UnsignedS& Brick, const UnsignedS& Input)
{
    FloatS ifDSA(UTL_VOID);
    RFPropertyManager->WriteProperty(UTL_RF_PR_MSB_CONTROL, UTL_RF_PR_MSB_CONTROL_STRUCT (UTL_RF_PR_MSB_GET_IF_DSA_TASK, (RF_BRICK)(int)Brick, (RF_MODULE)(int)Input, UTL_VOID, ifDSA));
    return ifDSA;
}

void UTL_RFDIAG::ConnectIFOutput(const UnsignedS& Brick, const UnsignedS& Input, const RFIFOutputS& Output)
{
    RFPropertyManager->WriteProperty(UTL_RF_PR_MSB_CONTROL, UTL_RF_PR_MSB_CONTROL_STRUCT (UTL_RF_PR_MSB_CONNECT_IF_OUTPUT, (RF_BRICK)(int)Brick, (RF_MODULE)(int)Input, Output));
}

//#####################################################################################################################################################################################################
// CALIBRATION SUPPORT
//#####################################################################################################################################################################################################
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::GetCalObject()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// returns a pointer to the calibration object
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
UTL_RF_CAL_OBJECT* UTL_RFDIAG::GetCalObject()
{
  return UTL_RF_CAL_OBJECT::GetRFCalObject(RFDIAG.GetNumGenerators(), RFDIAG.GetNumBricks(), RFDIAG.GetNumAWGs(), RFDIAG.GetNumDIGs());
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::GetCalObject()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
UTL_CAL_OBJECT* UTL_RFDIAG::GetCalObject(const StringS& CalObjName)
{
    std::string calNameString((const char*) CalObjName);
    return UTL_CAL_OBJECTS_LIST::GetCalObject(calNameString);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::GetCalObject()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
UTL_CAL_OBJECT* UTL_RFDIAG::GetCalObject(RF_SYSTEM sysName)
{
    std::string calNameString;
    switch (sysName)
    {
    case RF_SYSTEM_DRAGON:
        calNameString = "RF32";
    break;
    case RF_SYSTEM_RAVEN:
        calNameString = "RAVEN";
    break;
    case RF_SYSTEM_CARDINAL:
        calNameString = "CARDINAL";
    break;
    case RF_SYSTEM_REDDRAGON:
        calNameString = "RED_DRAGON";
    break;
    case RF_SYSTEM_RFMUX:
        calNameString = "PORTEXP";
    break;
    default:
        calNameString = "";
    break;
    }
      
    return UTL_CAL_OBJECTS_LIST::GetCalObject(calNameString);
}
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::WriteMuxDSACalFactors()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RFDIAG::WriteMuxDSACalFactors (const UnsignedS& Brick, const UnsignedS& Module, const UnsignedS2D& AmpOff, const UnsignedS2D& AmpOn)
{
  RFPropertyManager->WriteProperty(UTL_RF_PR_MUX_DSA_CAL, UTL_RF_MUX_DSA_CAL_STRUCT (UTL_RF_MUX_DSA_CAL_WRITE_TASK, (RF_BRICK)(int)Brick, (RF_MODULE)(int)Module, (UnsignedS2D&)AmpOff, (UnsignedS2D&)AmpOn));
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::ReadMuxDSACalFactors()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RFDIAG::ReadMuxDSACalFactors (const UnsignedS& Brick, const UnsignedS& Module, UnsignedS2D& AmpOff, UnsignedS2D& AmpOn)
{
  RFPropertyManager->WriteProperty(UTL_RF_PR_MUX_DSA_CAL, UTL_RF_MUX_DSA_CAL_STRUCT (UTL_RF_MUX_DSA_CAL_READ_TASK, (RF_BRICK)(int)Brick, (RF_MODULE)(int)Module, AmpOff, AmpOn));
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::UseNominalCalFactor()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RFDIAG::UseNominalCalFactor (const RFNominalCalFactorS& CalFactor)
{
  RFPropertyManager->WriteProperty(UTL_RF_PR_NOMINAL_CAL_FACTOR, CalFactor);
}

//----------------------------------------------------------------------------------------
//
// UTL_RFDIAG::SetExternalSourceSerialNumber()
//
//----------------------------------------------------------------------------------------
// For systems with multiple Vaunix external sources, use this
// to set the serial number of the source you want to use.
// Otherwise, the system will use the first one it finds.
//----------------------------------------------------------------------------------------
void UTL_RFDIAG::SetExternalSourceSerialNumber(const IntS& serialNum)
{
    RFPropertyManager->WriteProperty
    (
        UTL_RF_PR_AUTOCAL_EXTERNAL_SOURCE_SERIAL_NUMBER,
        serialNum
    );
}


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::ReadAutoCalLoadBoardFactors()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------- 1 pin M version
void UTL_RFDIAG::ReadAutoCalLoadBoardFactors (const PinM& Pin, const RFAutoCalConnectModeS& Mode, const FloatM& Frequency, FloatM1D& Result, const FloatM1D& SimData)
{
    FloatM2D result(1, 17); // biggest result is 8 s-parameters and ENR
    ReadAutoCalLoadBoardFactors
    (
        Pin,
        UTL_VOID, // second pin
        Mode,
        FloatM1D(1, Frequency),
        UTL_VOID, // second freq
        result,
        FloatM2D(SimData)
    );
    if(Result.GetUnits() != UTL_VOID) result.SetUnits(Result.GetUnits());
    Result = result[0];
}

//---------- 1 pin M1D version
void UTL_RFDIAG::ReadAutoCalLoadBoardFactors (const PinML& Pins, const RFAutoCalConnectModeS& Mode, const FloatM1D& Frequency, FloatM2D& Result, const FloatM2D& SimData)
{
    ReadAutoCalLoadBoardFactors
    (
        Pins,
        UTL_VOID, // second pin
        Mode,
        Frequency,
        UTL_VOID, // Frequency2
        Result,
        SimData
    );
}

//---------- 2 pin M version
void UTL_RFDIAG::ReadAutoCalLoadBoardFactors (const PinM& Pin1, const PinM& Pin2, const RFAutoCalConnectModeS& Mode, const FloatM& Frequency, FloatM1D& Result, const FloatM1D& SimData)
{
    FloatM2D result(1, 17); // biggest result is 8 s-parameters and ENR

    ReadAutoCalLoadBoardFactors
    (
        Pin1,
        Pin2,
        Mode,
        FloatM1D(1, Frequency),
        UTL_VOID, // Frequency2
        result,
        FloatM2D(SimData)
    );
    if(Result.GetUnits() != UTL_VOID) result.SetUnits(Result.GetUnits());
    Result = result[0];
}

//---------- 2 pin M1D version, interpolate to specified frequencies
void UTL_RFDIAG::ReadAutoCalLoadBoardFactors (const PinML& Pins1, const PinML& Pins2, const RFAutoCalConnectModeS& Mode, const FloatM1D& Frequency, FloatM2D& Result, const FloatM2D& SimData)
{
    ReadAutoCalLoadBoardFactors
    (
        Pins1,
        Pins2,
        Mode,
        Frequency,
        UTL_VOID, // Frequency2
        Result,
        FloatM2D(SimData)
    );
} // ReadAutoCalLoadBoardFactors

//---------- 1 pin M2D, return uninterpolated cal data to cover at least f1 to f2
void UTL_RFDIAG::ReadAutoCalLoadBoardFactors (const PinML& Pins1, const RFAutoCalConnectModeS& Mode, const FloatM1D& FrequencyStart, const FloatM1D& FrequencyStop, FloatM2D& Result, const FloatM2D& SimData)
{
    ReadAutoCalLoadBoardFactors
    (
        Pins1,
        UTL_VOID, // pin2
        Mode,
        FrequencyStart,
        FrequencyStop,
        Result,
        FloatM2D(SimData)
    );
} // ReadAutoCalLoadBoardFactors

//---------- 2 pin M2D, return uninterpolated cal data to cover at least f1 to f2
void UTL_RFDIAG::ReadAutoCalLoadBoardFactors (const PinML& Pins1, const PinML& Pins2, const RFAutoCalConnectModeS& Mode, const FloatM1D& FrequencyStart, const FloatM1D& FrequencyStop, FloatM2D& Result, const FloatM2D& SimData)
{
    UTL_RF_AUTOCAL_STRUCT st(
        UTL_RF_AUTOCAL_STRUCT
        (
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
// UTL_RFDIAG::SetAutoCalLoadBoardExternalSource()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------- M version
void UTL_RFDIAG::SetAutoCalLoadBoardExternalSource (const FloatM& Level, const FloatM& Frequency)
{
    SetAutoCalLoadBoardExternalSource
    (
        FloatM1D(1, Level),
        FloatM1D(1, Frequency)
    );
}

//---------- M1D version
void UTL_RFDIAG::SetAutoCalLoadBoardExternalSource (const FloatM1D& Level, const FloatM1D& Frequency)
{

    // sends frequency and level
    RFPropertyManager->WriteProperty(UTL_RF_PR_AUTOCAL_EXTERNAL_SOURCE_FREQ_POWER,
                                     UTL_RF_AUTOCAL_STRUCT(UTL_RF_AUTOCAL_EXTERNAL_TASK, UTL_VOID, UTL_VOID, Frequency,  UTL_VOID, Level)// freq before level in this constructor
    );
}


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::OpenAutoCalLoadBoard()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
RFAutoCalStatusS UTL_RFDIAG::OpenAutoCalLoadBoard(const BoolS& printFileInfo)
{
    // opens loadboard
    RFAutoCalStatusS status;
    RFPropertyManager->WriteProperty (UTL_RF_PR_AUTOCAL_FILEINFO, printFileInfo);
    RFPropertyManager->ReadProperty (UTL_RF_PR_AUTOCAL_OPEN, status, RFAutoCalStatusS(RF_AUTOCAL_OK));
    return status;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::CloseAutoCalLoadBoard()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
RFAutoCalStatusS UTL_RFDIAG::CloseAutoCalLoadBoard(const BoolS& printFileInfo)
{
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

UnsignedS UTL_RFDIAG::DigOptionToDigIndex(const UTL::RFPortS& Port, const UnsignedS& Option){
    UnsignedS Digindex = 0;
    RFPropertyManager->WriteProperty (UTL_RF_PR_MEASURE_DIGITIZER, UTL_RF_MEASURE_DIGITIZER_STRUCT(Port, Option, Digindex));
    return Digindex;
}

BoolM1D UTL_RFDIAG::IsOverlayCalValid(const PinML& pins, const BoolS& checkSelf) {
    BoolM1D myVal(pins.GetNumPins(), 1);
    UTL_RF_OVERLAY_CONTROL_STRUCT myStruct(UTL_RF_OVERLAY_CAL_CHECK_TASK, checkSelf);
    myStruct.CalIsValid = myVal;
    RFPropertyManager->WriteProperty (UTL_RF_PR_OVERLAY_CONTROL, pins, myStruct);

    return myStruct.CalIsValid;
}

//#####################################################################################################################################################################################################
// RFNH DIAG SUPPORTM
//#####################################################################################################################################################################################################


void UTL_RFDIAG::SetNighthawkTestHeadTypeDMDx(void) {
	RFPropertyManager->WriteProperty(UTL_RF_PR_NIGHTHAWK_IO ,UTL_RF_NH_IO_STRUCT(UTL_RF_NH_SET_DMDX_HEAD_TYPE_TASK));
}

void UTL_RFDIAG::ConnectNighthawkLJCToPort(const unsigned PortNum) {
	RFPropertyManager->WriteProperty(UTL_RF_PR_NIGHTHAWK_IO ,UTL_RF_NH_IO_STRUCT(UTL_RF_NH_AUTOCAL_LB_CONNECT_CLOCK_TO_PORT, PortNum));

}
void UTL_RFDIAG::ConnectNighthawkAutoCalLoadBoardPortToPort (const unsigned PortNum1, const unsigned PortNum2) {
	RFPropertyManager->WriteProperty(UTL_RF_PR_NIGHTHAWK_IO ,UTL_RF_NH_IO_STRUCT(UTL_RF_NH_AUTOCAL_LB_CONNECT_PORT_TO_PORT, PortNum1, PortNum2));

}
void UTL_RFDIAG::ConnectNighthawkAutoCalLoadBoardPortToResource (const unsigned PortNum, const unsigned ResourceNum) {
	RFPropertyManager->WriteProperty(UTL_RF_PR_NIGHTHAWK_IO ,UTL_RF_NH_IO_STRUCT(UTL_RF_NH_AUTOCAL_LB_CONNECT_PORT_TO_RESOURCE, PortNum, ResourceNum));

}

/***********************************************************************************
 *  IO Control
 ************************************************************************************/

void UTL_RFDIAG::WriteNighthawkSrcReg(const RFBrickS& Brick, const unsigned reg, const unsigned value){
  RFPropertyManager->WriteProperty(UTL_RF_PR_NIGHTHAWK_IO ,UTL_RF_NH_IO_STRUCT(UTL_RF_NH_WR_SRC_TASK,Brick,reg,value));
}

void UTL_RFDIAG::WriteNighthawkSynthReg(const RFBrickS& Brick, const unsigned reg, const unsigned value){
  RFPropertyManager->WriteProperty(UTL_RF_PR_NIGHTHAWK_IO ,UTL_RF_NH_IO_STRUCT(UTL_RF_NH_WR_SYNTH_TASK,Brick,reg,value));
}

void UTL_RFDIAG::WriteNighthawkMeasReg(const RFBrickS& Brick, const unsigned reg, const unsigned value){
  RFPropertyManager->WriteProperty(UTL_RF_PR_NIGHTHAWK_IO ,UTL_RF_NH_IO_STRUCT(UTL_RF_NH_WR_MEAS_TASK,Brick,reg,value));
}
void UTL_RFDIAG::WriteNighthawkAwgDac(const RFBrickS& Brick, const RFNHAwgDacS& dac,const unsigned page, const unsigned reg, const unsigned value){
  RFPropertyManager->WriteProperty(UTL_RF_PR_NIGHTHAWK_IO ,UTL_RF_NH_IO_STRUCT(UTL_RF_NH_WR_AWG_TASK,Brick,dac, page, reg,value));
}

void UTL_RFDIAG::WriteNighthawkDigReg(const RFBrickS& Brick, const unsigned reg, const unsigned value){
  RFPropertyManager->WriteProperty(UTL_RF_PR_NIGHTHAWK_IO ,UTL_RF_NH_IO_STRUCT(UTL_RF_NH_WR_DIG_TASK,Brick,reg,value));
}

void UTL_RFDIAG::WriteNighthawkCpeReg(const RFBrickS& Brick, const unsigned reg, const unsigned value){
  RFPropertyManager->WriteProperty(UTL_RF_PR_NIGHTHAWK_IO ,UTL_RF_NH_IO_STRUCT(UTL_RF_NH_WR_CPE_TASK,Brick,reg,value));
}

unsigned UTL_RFDIAG::ReadNighthawkSrcReg(const RFBrickS& Brick,  unsigned reg){
  UnsignedS value;
  RFPropertyManager->WriteProperty(UTL_RF_PR_NIGHTHAWK_IO ,UTL_RF_NH_IO_STRUCT(UTL_RF_NH_RD_SRC_TASK,Brick,reg,(UnsignedS&) value));
  unsigned retVal=value.GetScalarValue();
  return retVal;
}
unsigned UTL_RFDIAG::ReadNighthawkSynthReg(const RFBrickS& Brick,  unsigned reg){
  UnsignedS value;
  RFPropertyManager->WriteProperty(UTL_RF_PR_NIGHTHAWK_IO ,UTL_RF_NH_IO_STRUCT(UTL_RF_NH_RD_SYNTH_TASK,Brick,reg,(UnsignedS&)value));
  unsigned retVal=value.GetScalarValue();
  return retVal;
}
unsigned UTL_RFDIAG::ReadNighthawkMeasReg(const RFBrickS& Brick,  unsigned reg){
  UnsignedS  value;
  RFPropertyManager->WriteProperty(UTL_RF_PR_NIGHTHAWK_IO ,UTL_RF_NH_IO_STRUCT(UTL_RF_NH_RD_MEAS_TASK,Brick,reg,(UnsignedS&)value));
  unsigned retVal=value.GetScalarValue();
  return retVal;
}
unsigned UTL_RFDIAG::ReadNighthawkAwgDac(const RFBrickS& Brick,  const RFNHAwgDacS& dac,unsigned page, unsigned reg){
  UnsignedS  value;
  RFPropertyManager->WriteProperty(UTL_RF_PR_NIGHTHAWK_IO ,UTL_RF_NH_IO_STRUCT(UTL_RF_NH_RD_AWG_TASK,Brick,dac,page, reg,(UnsignedS&)value));
  unsigned retVal=value.GetScalarValue();
  return retVal;
}

unsigned UTL_RFDIAG::ReadNighthawkDigReg(const RFBrickS& Brick,  unsigned reg){
  UnsignedS value;
  RFPropertyManager->WriteProperty(UTL_RF_PR_NIGHTHAWK_IO ,UTL_RF_NH_IO_STRUCT(UTL_RF_NH_RD_DIG_TASK,Brick,reg,(UnsignedS&)value));
  unsigned retVal=value.GetScalarValue();
  return retVal;
}
unsigned UTL_RFDIAG::ReadNighthawkCpeReg(const RFBrickS& Brick,  unsigned reg){
  UnsignedS value;
  RFPropertyManager->WriteProperty(UTL_RF_PR_NIGHTHAWK_IO ,UTL_RF_NH_IO_STRUCT(UTL_RF_NH_RD_CPE_TASK,Brick,reg,(UnsignedS&)value));
  unsigned retVal=value.GetScalarValue();
  return retVal;
}

void UTL_RFDIAG::WriteNighthawkAwgMemory(const RFBrickS& Brick, const unsigned startAddr,unsigned* data, const unsigned nelem){
  RFPropertyManager->WriteProperty(UTL_RF_PR_NIGHTHAWK_IO ,UTL_RF_NH_IO_STRUCT(UTL_RF_NH_WR_AWG_MEM_TASK,Brick,startAddr, data,nelem));
}
void UTL_RFDIAG::ReadNighthawkAwgMemory(const RFBrickS& Brick, const unsigned startAddr,unsigned* data, const unsigned nelem){
  RFPropertyManager->WriteProperty(UTL_RF_PR_NIGHTHAWK_IO ,UTL_RF_NH_IO_STRUCT(UTL_RF_NH_RD_AWG_MEM_TASK,Brick,startAddr, data,nelem));
}

void UTL_RFDIAG::StartNighthawkAwg(const RFBrickS& Brick,const unsigned startAddr, const unsigned length, const unsigned loops){
  RFPropertyManager->WriteProperty(UTL_RF_PR_NIGHTHAWK_IO ,UTL_RF_NH_IO_STRUCT(UTL_RF_NH_START_AWG_TASK,Brick,startAddr, length,loops));
}
void UTL_RFDIAG::StopNighthawkAwg(const RFBrickS& Brick){
  RFPropertyManager->WriteProperty(UTL_RF_PR_NIGHTHAWK_IO ,UTL_RF_NH_IO_STRUCT(UTL_RF_NH_STOP_AWG_TASK,Brick));
}

void UTL_RFDIAG::WriteNighthawkDigMemory(const RFBrickS& Brick, const unsigned startAddr,unsigned* data, const unsigned nelem){
  RFPropertyManager->WriteProperty(UTL_RF_PR_NIGHTHAWK_IO ,UTL_RF_NH_IO_STRUCT(UTL_RF_NH_WR_DIG_MEM_TASK,Brick,startAddr, data,nelem));
}
void UTL_RFDIAG::ReadNighthawkDigMemory(const RFBrickS& Brick,const unsigned startAddr, unsigned* data, const unsigned nelem){
  RFPropertyManager->WriteProperty(UTL_RF_PR_NIGHTHAWK_IO ,UTL_RF_NH_IO_STRUCT(UTL_RF_NH_RD_DIG_MEM_TASK,Brick,startAddr, data,nelem));
}

void UTL_RFDIAG::ClearNighthawkWaveformMemory(const RFBrickS& Brick){
  RFPropertyManager->WriteProperty(UTL_RF_PR_NIGHTHAWK_IO ,UTL_RF_NH_IO_STRUCT(UTL_RF_NH_CLEAR_WAVEFORM_BUFFER,Brick));
}

void UTL_RFDIAG::ReadNighthawkWaveform(const unsigned chan,const unsigned startAddr, double * data, const unsigned nelem, const unsigned averages, const BoolS& raw){
  const RFBrickS&   Brick=RF_BRICK_NONE;
  RFPropertyManager->WriteProperty(UTL_RF_PR_NIGHTHAWK_IO ,UTL_RF_NH_IO_STRUCT(UTL_RF_NH_RD_DIG_WAVEFORM_TASK,Brick,chan,startAddr, data,nelem,averages, raw));
}

void UTL_RFDIAG::ReadNighthawkWaveformLP(const unsigned chan,const unsigned startAddr, double * data, const unsigned nelem, const BoolS& raw){
  const RFBrickS&   Brick=RF_BRICK_NONE;
  RFPropertyManager->WriteProperty(UTL_RF_PR_NIGHTHAWK_IO ,UTL_RF_NH_IO_STRUCT(UTL_RF_NH_RD_DIG_WAVEFORM_LOW_PREC_TASK,Brick,chan,startAddr, data,nelem, raw));
}

void UTL_RFDIAG::StartNighthawkDig(const RFBrickS& Brick,const unsigned startAddr, const unsigned length, const unsigned loops){
  RFPropertyManager->WriteProperty(UTL_RF_PR_NIGHTHAWK_IO ,UTL_RF_NH_IO_STRUCT(UTL_RF_NH_START_DIG_TASK,Brick,startAddr, length,loops));
}

void UTL_RFDIAG::StartNighthawkDig(const RFBrickS& Brick,const unsigned startAddr, const unsigned length, const unsigned loops,
				   const unsigned decimationRatio, const double sampleRate, const double ncoFreq){
  RFPropertyManager->WriteProperty(UTL_RF_PR_NIGHTHAWK_IO ,UTL_RF_NH_IO_STRUCT(UTL_RF_NH_START_DIG_DECIMATION_DOWNCONV_TASK,Brick,startAddr, length,loops,
									       decimationRatio, sampleRate, ncoFreq));
}

void UTL_RFDIAG::StopNighthawkDig(const RFBrickS& Brick){
  RFPropertyManager->WriteProperty(UTL_RF_PR_NIGHTHAWK_IO ,UTL_RF_NH_IO_STRUCT(UTL_RF_NH_STOP_DIG_TASK,Brick));
}

void UTL_RFDIAG::StartNighthawkSynchronized(const RFBrickS& Brick,const unsigned AwgStartAddr, const unsigned AwgLength, const unsigned AwgLoops,
					     const unsigned DigStartAddr, const unsigned DigLength, unsigned DigLoops){
  RFPropertyManager->WriteProperty(UTL_RF_PR_NIGHTHAWK_IO ,UTL_RF_NH_IO_STRUCT(UTL_RF_NH_START_SYNCHRONIZED_TASK,Brick,AwgStartAddr,AwgLength ,AwgLoops,
									       DigStartAddr,DigLength,DigLoops));
}

void UTL_RFDIAG::EnableNighthawkLog(void){
  RFPropertyManager->WriteProperty(UTL_RF_PR_NIGHTHAWK_IO ,UTL_RF_NH_IO_STRUCT(UTL_RF_NH_ENABLE_LOG_TASK));
}

void UTL_RFDIAG::DisableNighthawkLog(void){
  RFPropertyManager->WriteProperty(UTL_RF_PR_NIGHTHAWK_IO ,UTL_RF_NH_IO_STRUCT(UTL_RF_NH_DISABLE_LOG_TASK));
}

void UTL_RFDIAG::DumpNighthawkMeasSetup(const RFBrickS& Brick){
  RFPropertyManager->WriteProperty(UTL_RF_PR_NIGHTHAWK_IO ,UTL_RF_NH_IO_STRUCT(UTL_RF_NH_DUMP_MEAS_TASK,Brick));
}

void UTL_RFDIAG::DumpNighthawkDigConnections(const RFBrickS& Brick){
  RFPropertyManager->WriteProperty(UTL_RF_PR_NIGHTHAWK_IO ,UTL_RF_NH_IO_STRUCT(UTL_RF_NH_DUMP_DIG_CONN_TASK,Brick));
}
/***************************************************
 * Src control
 *****************************************************/
void UTL_RFDIAG::SetNighthawkSrcFilter(const RFBrickS& Brick, const RFNHSourceFilterS &   SrcFilter ){
  RFPropertyManager->WriteProperty(UTL_RF_PR_NIGHTHAWK_MODULE,UTL_RF_NH_MODULE_STRUCT(UTL_RF_NH_SOURCE_BB_FILTER_TASK,Brick,SrcFilter));
}

void UTL_RFDIAG::SetNighthawkSrcLOFilter(const RFBrickS& Brick, double LOFreq ){
  RFPropertyManager->WriteProperty(UTL_RF_PR_NIGHTHAWK_MODULE,UTL_RF_NH_MODULE_STRUCT(UTL_RF_NH_SOURCE_LO_FILTER_TASK,Brick,LOFreq));
}

void UTL_RFDIAG::SetNighthawkSrcPath(const RFBrickS& Brick, const RFNHSourcePathS &   Path ){
  RFPropertyManager->WriteProperty(UTL_RF_PR_NIGHTHAWK_MODULE,UTL_RF_NH_MODULE_STRUCT(UTL_RF_NH_SOURCE_PATH_TASK,Brick,Path));
}

void UTL_RFDIAG::SetNighthawkSrcDsa(const RFBrickS& Brick, const RFNHSrcDsaSelS & sel, const UnsignedS value ){
  RFPropertyManager->WriteProperty(UTL_RF_PR_NIGHTHAWK_MODULE,UTL_RF_NH_MODULE_STRUCT(UTL_RF_NH_SOURCE_DSA_TASK,Brick,sel,value));
}



/******************************************************
 * Synthesizer control
 *******************************************************/
void UTL_RFDIAG::SetNighthawkSynthPath(const RFBrickS& Brick, const RFNHSynthPathS&   path)
{
  RFPropertyManager->WriteProperty(UTL_RF_PR_NIGHTHAWK_MODULE,UTL_RF_NH_MODULE_STRUCT(UTL_RF_NH_SYNTH_PATH_TASK,Brick,path));
}

void UTL_RFDIAG::SetNighthawkSynthSrc(const RFBrickS& Brick, UnsignedS pwr,double freq, UnsignedS cp_curr)
{
  RFPropertyManager->WriteProperty(UTL_RF_PR_NIGHTHAWK_MODULE,UTL_RF_NH_MODULE_STRUCT(UTL_RF_NH_SYNTH_SRC_TASK,Brick,pwr, freq, cp_curr));
}

void UTL_RFDIAG::SetNighthawkSynthSrc(const RFBrickS& Brick, UnsignedS pwr,double freq)
{
  RFPropertyManager->WriteProperty(UTL_RF_PR_NIGHTHAWK_MODULE,UTL_RF_NH_MODULE_STRUCT(UTL_RF_NH_SYNTH_SRC_TASK,Brick,pwr, freq, 7));
}

void UTL_RFDIAG::SetNighthawkSynthMsr(const RFBrickS& Brick, UnsignedS pwr, double freq, UnsignedS cp_curr)
{
  RFPropertyManager->WriteProperty(UTL_RF_PR_NIGHTHAWK_MODULE,UTL_RF_NH_MODULE_STRUCT(UTL_RF_NH_SYNTH_MSR_TASK,Brick,pwr,freq, cp_curr));
}

void UTL_RFDIAG::SetNighthawkSynthMsr(const RFBrickS& Brick, UnsignedS pwr, double freq)
{
  RFPropertyManager->WriteProperty(UTL_RF_PR_NIGHTHAWK_MODULE,UTL_RF_NH_MODULE_STRUCT(UTL_RF_NH_SYNTH_MSR_TASK,Brick,pwr,freq, 7));
}
void UTL_RFDIAG::SetNighthawkSynthDutClk(const RFBrickS& Brick, double freq)
{
  RFPropertyManager->WriteProperty(UTL_RF_PR_NIGHTHAWK_MODULE,UTL_RF_NH_MODULE_STRUCT(UTL_RF_NH_SYNTH_DUT_TASK,Brick,freq));
}
void UTL_RFDIAG::SetNighthawkSynthDutDsa(const RFBrickS& Brick, UnsignedS value)
{
  RFPropertyManager->WriteProperty(UTL_RF_PR_NIGHTHAWK_MODULE,UTL_RF_NH_MODULE_STRUCT(UTL_RF_NH_SYNTH_DSA_TASK,Brick,value));
}



/******************************************************
 * DIG Control
 *******************************************************/
void UTL_RFDIAG::SetNighthawkDigPath(const RFNHDigPathS&   path, const UnsignedS& channel)
{
  const RFBrickS&   Brick=RF_BRICK_NONE;
  RFPropertyManager->WriteProperty(UTL_RF_PR_NIGHTHAWK_MODULE,UTL_RF_NH_MODULE_STRUCT(UTL_RF_NH_DIG_PATH_TASK,Brick, path,channel));
}

void UTL_RFDIAG::ConnectNighthawkDigBB(const RFNHDigBBGainS gain, const RFNHDigBBImpedanceS z, const RFNHDigBBOffsetS off, const UnsignedS channel){
  const RFBrickS&   Brick=RF_BRICK_NONE;
  RFPropertyManager->WriteProperty(UTL_RF_PR_NIGHTHAWK_MODULE,UTL_RF_NH_MODULE_STRUCT(UTL_RF_NH_DIG_BB_TASK  ,Brick,gain, z, off,channel));
}

void UTL_RFDIAG::ConnectNighthawkDigBBForCalibration(const RFNHDigBBGainS gain, const RFNHDigBBImpedanceS z, const RFNHDigBBOffsetS off, const UnsignedS channel){
  const RFBrickS&   Brick=RF_BRICK_NONE;
  RFPropertyManager->WriteProperty(UTL_RF_PR_NIGHTHAWK_MODULE,UTL_RF_NH_MODULE_STRUCT(UTL_RF_NH_DIG_BB_CALIBRATION_TASK  ,Brick,gain, z, off,channel));
}

void UTL_RFDIAG::ConnectNighthawkDigIF(const UnsignedS channel){
  const RFBrickS&   Brick=RF_BRICK_NONE;
  RFPropertyManager->WriteProperty(UTL_RF_PR_NIGHTHAWK_MODULE,UTL_RF_NH_MODULE_STRUCT(UTL_RF_NH_DIG_IF_TASK  , Brick,channel));
}


void UTL_RFDIAG::ConnectNighthawkDigCalIF(const UnsignedS channel){
  const RFBrickS&   Brick=RF_BRICK_NONE;
    RFPropertyManager->WriteProperty(UTL_RF_PR_NIGHTHAWK_MODULE,UTL_RF_NH_MODULE_STRUCT(UTL_RF_NH_DIG_CAL_IF_TASK  , Brick,channel));
}

void UTL_RFDIAG::ConnectNighthawkDigCalBBOffset(const RFNHDigBBGainS gain, const  RFNHDigBBImpedanceS z,const UnsignedS channel){
  const RFBrickS&   Brick=RF_BRICK_NONE;
    RFPropertyManager->WriteProperty(UTL_RF_PR_NIGHTHAWK_MODULE,UTL_RF_NH_MODULE_STRUCT(UTL_RF_NH_DIG_CAL_BB_OFF_TASK  , Brick,gain, z,channel));
}

void UTL_RFDIAG::ConnectNighthawkDigCalBBOffset(const RFNHDigBBGainS gain, const  RFNHDigBBImpedanceS z, const UnsignedS channel, const RFNHDigBBOffsetS off){
  const RFBrickS&   Brick=RF_BRICK_NONE;
    RFPropertyManager->WriteProperty(UTL_RF_PR_NIGHTHAWK_MODULE,UTL_RF_NH_MODULE_STRUCT(UTL_RF_NH_DIG_CAL_BB_OFF_TASK  , Brick,gain, z,channel,off));
}

void UTL_RFDIAG::ConnectNighthawkDigCalBBGainImpedance(const RFNHDigBBGainS gain , const  RFNHDigBBImpedanceS z,const UnsignedS channel){
  const RFBrickS&   Brick=RF_BRICK_NONE;
    RFPropertyManager->WriteProperty(UTL_RF_PR_NIGHTHAWK_MODULE,UTL_RF_NH_MODULE_STRUCT(UTL_RF_NH_DIG_CAL_BB_GAIN_Z_TASK  , Brick,gain, z,channel));
}

void UTL_RFDIAG::ConnectNighthawkDigCalBBGainImpedance(const RFNHDigBBGainS gain , const  RFNHDigBBImpedanceS z, const UnsignedS channel, const RFNHDigBBOffsetS off){
  const RFBrickS&   Brick=RF_BRICK_NONE;
    RFPropertyManager->WriteProperty(UTL_RF_PR_NIGHTHAWK_MODULE,UTL_RF_NH_MODULE_STRUCT(UTL_RF_NH_DIG_CAL_BB_GAIN_Z_TASK  , Brick,gain, z,channel,off));
}

void UTL_RFDIAG::ConnectNighthawkDigCalBBGain(const RFNHDigBBGainS gain, const UnsignedS channel){
  const RFBrickS&   Brick=RF_BRICK_NONE;
    RFPropertyManager->WriteProperty(UTL_RF_PR_NIGHTHAWK_MODULE,UTL_RF_NH_MODULE_STRUCT(UTL_RF_NH_DIG_CAL_BB_GAIN_TASK  , Brick,gain, channel));
}

void  UTL_RFDIAG::SetNighthawkDigCalDac(const RFBrickS& Brick, const RFNHDigDeviceS& device, const UnsignedS& chan, const UnsignedS& value)
{
  RFPropertyManager->WriteProperty(UTL_RF_PR_NIGHTHAWK_MODULE,UTL_RF_NH_MODULE_STRUCT(UTL_RF_NH_DIG_DEVICE_TASK,Brick,device,chan, value));
}
void  UTL_RFDIAG::SetNighthawkDigAdcReg(const RFBrickS& Brick, const UnsignedS& chan, const UnsignedS& addr, const UnsignedS& data)
{
  RFPropertyManager->WriteProperty(UTL_RF_PR_NIGHTHAWK_MODULE,UTL_RF_NH_MODULE_STRUCT(UTL_RF_NH_DIG_SET_ADC_TASK,Brick, chan,addr,data));
}

#ifdef BOB_DMA
void UTL_RFDIAG::Write32NighthawkDigMemory(const RFBrickS& Brick,  unsigned  * dmData,   unsigned  nelem){
  const RFNHDebugS& test=WRITE32_DIG_MEMORY;
  RFPropertyManager->WriteProperty(UTL_RF_PR_NIGHTHAWK_MODULE, UTL_RF_NH_MODULE_STRUCT (UTL_RF_NH_DEBUG_TASK, Brick, test, dmData, nelem));
}
void UTL_RFDIAG::Read32NighthawkDigMemory(const RFBrickS& Brick,  unsigned  * dmData,   unsigned  nelem){
  const RFNHDebugS& test=READ32_DIG_MEMORY;
  RFPropertyManager->WriteProperty(UTL_RF_PR_NIGHTHAWK_MODULE, UTL_RF_NH_MODULE_STRUCT (UTL_RF_NH_DEBUG_TASK, Brick, test, dmData, nelem));
}
#endif
void UTL_RFDIAG::SetNighthawkDigSampleRate(const RFBrickS& Brick, double freq){
  RFPropertyManager->WriteProperty(UTL_RF_PR_NIGHTHAWK_MODULE,UTL_RF_NH_MODULE_STRUCT(UTL_RF_NH_DIG_SAMPLE_RATE_TASK,Brick,freq));
}
BoolS UTL_RFDIAG::WaitNighthawkDig(const RFBrickS& Brick, double timeout){
  BoolS TO;
  RFPropertyManager->WriteProperty(UTL_RF_PR_NIGHTHAWK_MODULE,UTL_RF_NH_MODULE_STRUCT(UTL_RF_NH_DIG_WAIT_TASK,Brick,timeout, (BoolS&)TO));
  BoolS retValue=TO.GetScalarValue();
  return retValue;
}
BoolS UTL_RFDIAG::WaitNighthawkDig(const RFBrickS& Brick, double timeout, const UnsignedS chan){
  BoolS TO;
  RFPropertyManager->WriteProperty(UTL_RF_PR_NIGHTHAWK_MODULE,UTL_RF_NH_MODULE_STRUCT(UTL_RF_NH_DIG_WAIT_CHAN_TASK,Brick,timeout, (BoolS&)TO,chan));
  BoolS retValue=TO.GetScalarValue();
  return retValue;
}
FloatS UTL_RFDIAG::GetNighthawkBBGainCalFactor(const UnsignedS Brick, const UnsignedS Channel, unsigned Impedance, unsigned Range)
{

  FloatS bb_gain_cf;
  bool Valid;
  double  * BBCalStruct = new double[6]();
  RFPropertyManager->WriteProperty(UTL_RF_PR_DSP_CALFACTOR_DATA, UTL_RF_DSP_CALFACTOR_DATA_STRUCT (UTL_RF_DSP_CALFACTOR_DATA_GET_DIG_BB_CAL_TASK,Brick, Impedance, Range, Channel,  Valid, 6,BBCalStruct));
  bb_gain_cf = BBCalStruct[4];
  return bb_gain_cf;
}

/******************************************************
 * AWG Control
 *******************************************************/
void UTL_RFDIAG::LoadNighthawkAwgMarker(const RFBrickS& Brick,const DSPMarkerS& marker, const UnsignedS1D& data, const BoolS& singleShot){
  RFPropertyManager->WriteProperty(UTL_RF_PR_NH_AWG_DIAG_CONTROL,UTL_RF_NH_AWG_DIAG_STRUCT(UTL_RF_NH_LOAD_MARKER,Brick, marker,data,singleShot));
}
void UTL_RFDIAG::EnableNighthawkAwgMarker(const RFBrickS& Brick,const DSPMarkerS& marker){
  RFPropertyManager->WriteProperty(UTL_RF_PR_NH_AWG_DIAG_CONTROL,UTL_RF_NH_AWG_DIAG_STRUCT(UTL_RF_NH_ENABLE_MARKER,Brick, marker,true));
}
void UTL_RFDIAG::DisableNighthawkAwgMarker(const RFBrickS& Brick,const DSPMarkerS& marker){
  RFPropertyManager->WriteProperty(UTL_RF_PR_NH_AWG_DIAG_CONTROL,UTL_RF_NH_AWG_DIAG_STRUCT(UTL_RF_NH_DISABLE_MARKER,Brick, marker,false));
}
void UTL_RFDIAG::ClearNighthawkAwgMarker(const RFBrickS& Brick,const DSPMarkerS& marker){
  RFPropertyManager->WriteProperty(UTL_RF_PR_NH_AWG_DIAG_CONTROL,UTL_RF_NH_AWG_DIAG_STRUCT(UTL_RF_NH_CLEAR_MARKER,Brick, marker));
}

//--------------------------- old struct
void UTL_RFDIAG::SetNighthawkAwgPath(const RFBrickS& Brick, const RFNHAwgPathS&   Enb ){
  RFPropertyManager->WriteProperty(UTL_RF_PR_NIGHTHAWK_MODULE,UTL_RF_NH_MODULE_STRUCT(UTL_RF_NH_AWG_PATH_TASK,Brick,Enb));
}
#ifdef BOB_DMA
void UTL_RFDIAG::WriteNighthawkAwgMemory(const RFBrickS& Brick,  unsigned  * dmData,   unsigned  nelem){
  const RFNHDebugS& test=LOAD_AWG_WAVEFORM;
  RFPropertyManager->WriteProperty(UTL_RF_PR_NIGHTHAWK_MODULE, UTL_RF_NH_MODULE_STRUCT (UTL_RF_NH_DEBUG_TASK, Brick, test, dmData, nelem));
}
#endif
void UTL_RFDIAG::SetNighthawkAwgDCOutput(const RFBrickS& Brick,const RFNHAwgDacS& dac, double voltage){
  RFPropertyManager->WriteProperty(UTL_RF_PR_NIGHTHAWK_MODULE,UTL_RF_NH_MODULE_STRUCT(UTL_RF_NH_AWG_DC_OUTPUT_TASK,Brick,dac,voltage));
}
void UTL_RFDIAG::SetNighthawkAwgOffset(const RFBrickS& Brick,const RFNHAwgDacS& dac, double voltage){
  RFPropertyManager->WriteProperty(UTL_RF_PR_NIGHTHAWK_MODULE,UTL_RF_NH_MODULE_STRUCT(UTL_RF_NH_AWG_OFFSET_TASK,Brick,dac,voltage));
}
void UTL_RFDIAG::SetNighthawkAwgGain(const RFBrickS& Brick,const RFNHAwgDacS& dac, double voltage){
  RFPropertyManager->WriteProperty(UTL_RF_PR_NIGHTHAWK_MODULE,UTL_RF_NH_MODULE_STRUCT(UTL_RF_NH_AWG_GAIN_TASK,Brick,dac,voltage));
}

void UTL_RFDIAG::SetNighthawkAwgDCOutput(const RFBrickS& Brick,const RFNHAwgDacS& dac, UnsignedS  code){
  RFPropertyManager->WriteProperty(UTL_RF_PR_NIGHTHAWK_MODULE,UTL_RF_NH_MODULE_STRUCT(UTL_RF_NH_AWG_DC_OUTPUT_CODE_TASK,Brick,dac,code));
}
void UTL_RFDIAG::SetNighthawkAwgOffset(const RFBrickS& Brick,const RFNHAwgDacS& dac, UnsignedS  code){
  RFPropertyManager->WriteProperty(UTL_RF_PR_NIGHTHAWK_MODULE,UTL_RF_NH_MODULE_STRUCT(UTL_RF_NH_AWG_OFFSET_CODE_TASK,Brick,dac,code));
}
void UTL_RFDIAG::SetNighthawkAwgGain(const RFBrickS& Brick,const RFNHAwgDacS& dac, UnsignedS code){
  RFPropertyManager->WriteProperty(UTL_RF_PR_NIGHTHAWK_MODULE,UTL_RF_NH_MODULE_STRUCT(UTL_RF_NH_AWG_GAIN_CODE_TASK,Brick,dac,code));
}

void UTL_RFDIAG::DumpNighthawkAwgDacRegisters(const RFBrickS& Brick){
  RFPropertyManager->WriteProperty(UTL_RF_PR_NIGHTHAWK_MODULE,UTL_RF_NH_MODULE_STRUCT(UTL_RF_NH_AWG_DUMP_DAC_TASK,Brick));
}

void UTL_RFDIAG::SetNighthawkAwgSampleRate(const RFBrickS& Brick, double freq, UnsignedS interpolationRatio, BoolS zeroHold){
  RFPropertyManager->WriteProperty(UTL_RF_PR_NIGHTHAWK_MODULE,UTL_RF_NH_MODULE_STRUCT(UTL_RF_NH_AWG_SAMPLE_RATE_TASK,Brick,freq, interpolationRatio,zeroHold));
}
void UTL_RFDIAG::SetNighthawkAwgMode(const RFBrickS& Brick,const RFNHAwgModeS& mode){
  RFPropertyManager->WriteProperty(UTL_RF_PR_NIGHTHAWK_MODULE,UTL_RF_NH_MODULE_STRUCT(UTL_RF_NH_AWG_MODE_TASK,Brick,mode));
}

void UTL_RFDIAG::SetNighthawkAwgUpconverter(const RFBrickS& Brick,const RFNHAwgDacS& dac, double NCOFreq, double SampleRate){
  RFPropertyManager->WriteProperty(UTL_RF_PR_NIGHTHAWK_MODULE,UTL_RF_NH_MODULE_STRUCT(UTL_RF_NH_AWG_UPCONVERTER_TASK,Brick, dac, NCOFreq, SampleRate));
}

/***************************************************************************
 * Recv control
 ****************************************************************************/
void UTL_RFDIAG::SetNighthawkRecvPath(const RFNHRecvGainS& gain, const RFNHRecvDiscS& disc, const RFNHRecvFEPathS& fePath, const RFNHRecvIFFilterS& filter, UnsignedS port){
  const RFBrickS&   Brick=RF_BRICK_NONE;
  RFPropertyManager->WriteProperty(UTL_RF_PR_NIGHTHAWK_MODULE,UTL_RF_NH_MODULE_STRUCT(UTL_RF_NH_RECV_PATH_TASK,Brick,gain,disc,fePath,filter,port));
}

void UTL_RFDIAG::SetNighthawkRecvDsa(const RFNHRecvDsaS & sel, const UnsignedS port, UnsignedS value){
  const RFBrickS&   Brick=RF_BRICK_NONE;
  RFPropertyManager->WriteProperty(UTL_RF_PR_NIGHTHAWK_MODULE,UTL_RF_NH_MODULE_STRUCT(UTL_RF_NH_RECV_DSA_TASK,Brick,sel, port,value));
}

/*************************NH CPE control*************************/
void     UTL_RFDIAG::SetNighthawkCpeMux(const RFBrickS& Brick, unsigned cpeModule, unsigned value)
{
  RFPropertyManager->WriteProperty(UTL_RF_PR_NIGHTHAWK_MODULE, UTL_RF_NH_MODULE_STRUCT (UTL_RF_NH_CPE_SET_MUX_TASK, Brick, cpeModule, value));
}

unsigned UTL_RFDIAG::GetNighthawkCpeMux(const RFBrickS& Brick, unsigned cpeModule)
{
  UnsignedS value;
  RFPropertyManager->WriteProperty(UTL_RF_PR_NIGHTHAWK_MODULE, UTL_RF_NH_MODULE_STRUCT (UTL_RF_NH_CPE_GET_MUX_TASK, Brick, cpeModule, (UnsignedS&)value));
  unsigned retVal=value.GetScalarValue();
  return retVal;
}

BoolS UTL_RFDIAG::IsNighthawkCpePresent(const RFBrickS& Brick, const UnsignedS cpeModule)
{
  BoolS cpePresent;
  RFPropertyManager->WriteProperty(UTL_RF_PR_NIGHTHAWK_MODULE, UTL_RF_NH_MODULE_STRUCT (UTL_RF_NH_CPE_QUERY_TASK, Brick, cpeModule,  (BoolS&) cpePresent));
  BoolS retVal=cpePresent.GetScalarValue();
  return retVal;

}

void UTL_RFDIAG::NighthawkCpeSetPowerState(const RFBrickS& Brick, const BoolS powerOn)
{
  RFPropertyManager->WriteProperty(UTL_RF_PR_NIGHTHAWK_IO, UTL_RF_NH_IO_STRUCT (UTL_RF_NH_CPE_SET_POWER_STATE, Brick, powerOn));
}

void UTL_RFDIAG::NighthawkCpeFlashReadCmd(const RFBrickS& Brick, const unsigned cpeModule, const unsigned flashCmd, const unsigned addr, unsigned char *data, const unsigned numDataBytes)
{
  RFPropertyManager->WriteProperty(UTL_RF_PR_NIGHTHAWK_IO, UTL_RF_NH_IO_STRUCT (UTL_RF_NH_CPE_FLASH_RD_CMD_TASK, Brick, cpeModule, flashCmd, addr, data, numDataBytes));
}

void UTL_RFDIAG::NighthawkCpeFlashWriteCmd(const RFBrickS& Brick, const unsigned cpeModule, const unsigned flashCmd, const unsigned addr, unsigned char *data, const unsigned numDataBytes)
{
  RFPropertyManager->WriteProperty(UTL_RF_PR_NIGHTHAWK_IO, UTL_RF_NH_IO_STRUCT (UTL_RF_NH_CPE_FLASH_WR_CMD_TASK, Brick, cpeModule, flashCmd, addr, data, numDataBytes));
}

#ifdef BOB_DMA
void  UTL_RFDIAG::SetNighthawkModule(const RFBrickS& Brick, const RFNHDebugS& test)
{
  //  RFPropertyManager->WriteProperty(UTL_RF_PR_NIGHTHAWK_MODULE, UTL_RF_NH_MODULE_STRUCT (UTL_RF_NH_DEBUG_TASK, Brick, test));
  SetNighthawkModule(Brick,test,NULL,0);
}

void  UTL_RFDIAG::SetNighthawkModule(const RFBrickS& Brick, const RFNHDebugS& test, unsigned  * dmData,  unsigned nelem)
{
  RFPropertyManager->WriteProperty(UTL_RF_PR_NIGHTHAWK_MODULE, UTL_RF_NH_MODULE_STRUCT (UTL_RF_NH_DEBUG_TASK, Brick, test, dmData, nelem));
}
#endif
    /*******************************Read/Write Register control*************************/
void UTL_RFDIAG::WriteNighthawkRegister(const RFBrickS& Brick, unsigned regNum, unsigned value){
  RFPropertyManager->WriteProperty(UTL_RF_PR_NIGHTHAWK_MODULE, UTL_RF_NH_MODULE_STRUCT (UTL_RF_NH_WRITE_REG_TASK, Brick,  regNum, value));
}

unsigned UTL_RFDIAG::ReadNighthawkRegister(const RFBrickS& Brick, unsigned regNum){
  UnsignedS value;
  RFPropertyManager->WriteProperty(UTL_RF_PR_NIGHTHAWK_MODULE, UTL_RF_NH_MODULE_STRUCT (UTL_RF_NH_READ_REG_TASK, Brick,  regNum, (UnsignedS&) value));
  unsigned retVal=value.GetScalarValue();
  return retVal;
}

BoolS UTL_RFDIAG::IsNighthawkCPIn(void){
  BoolS CPIn;
  RFPropertyManager->WriteProperty(UTL_RF_PR_NIGHTHAWK_MODULE, UTL_RF_NH_MODULE_STRUCT (UTL_RF_NH_QUERY_CPIN_TASK,  (BoolS&) CPIn));
  BoolS retVal=CPIn.GetScalarValue();
  return retVal;
}

//  ----------------------------------------------------------------------------
//  - Read/Write cal to flash
//  ----------------------------------------------------------------------------
void UTL_RFDIAG::WriteNighthawkCalToFlash(const RFBrickS& Brick, const StringS& fileName)
{
   RFPropertyManager->WriteProperty(UTL_RF_PR_NIGHTHAWK_UTIL, UTL_RF_NH_UTIL_STRUCT (UTL_RF_NH_WRITE_CAL_TO_FLASH_TASK, Brick, fileName));
}

void UTL_RFDIAG::ReadNighthawkCalFromFlash(const RFBrickS& Brick, const StringS& fileName)
{
   RFPropertyManager->WriteProperty(UTL_RF_PR_NIGHTHAWK_UTIL, UTL_RF_NH_UTIL_STRUCT (UTL_RF_NH_READ_CAL_FROM_FLASH_TASK, Brick, fileName));  
}

void UTL_RFDIAG::ClearNighthawkCalFromFlash(const RFBrickS& Brick)
{
   RFPropertyManager->WriteProperty(UTL_RF_PR_NIGHTHAWK_UTIL, UTL_RF_NH_UTIL_STRUCT (UTL_RF_NH_CLEAR_CAL_FROM_FLASH_TASK, Brick));  
}

void UTL_RFDIAG::WriteNighthawkCpeCalToFlash(const RFBrickS& Brick, const UnsignedS cpeModule, const StringS& fileName)
{
   RFPropertyManager->WriteProperty(UTL_RF_PR_NIGHTHAWK_UTIL, UTL_RF_NH_UTIL_STRUCT (UTL_RF_NH_WRITE_CAL_TO_CPE_FLASH_TASK, Brick, cpeModule, fileName));
}

void UTL_RFDIAG::ReadNighthawkCpeCalFromFlash(const RFBrickS& Brick, const UnsignedS cpeModule, const StringS& fileName)
{
   RFPropertyManager->WriteProperty(UTL_RF_PR_NIGHTHAWK_UTIL, UTL_RF_NH_UTIL_STRUCT (UTL_RF_NH_READ_CAL_FROM_CPE_FLASH_TASK, Brick, cpeModule, fileName));  
}

void UTL_RFDIAG::ClearNighthawkCpeCalFromFlash(const RFBrickS& Brick, const UnsignedS cpeModule)
{
   RFPropertyManager->WriteProperty(UTL_RF_PR_NIGHTHAWK_UTIL, UTL_RF_NH_UTIL_STRUCT (UTL_RF_NH_CLEAR_CAL_FROM_CPE_FLASH_TASK, Brick, cpeModule));  
}

/**************************************************************************
 * ADC Control-all modules
 ***************************************************************************/
FloatS UTL_RFDIAG::GetNighthawkRecvAdc(const RFNHRecvAdcS& sel, const UnsignedS port, UnsignedS average){
  const RFBrickS&                 Brick=RF_BRICK_NONE;
  UnsignedS value;
  RFPropertyManager->WriteProperty(UTL_RF_PR_NIGHTHAWK_MODULE,UTL_RF_NH_MODULE_STRUCT(UTL_RF_NH_READ_RECV_ADC_TASK,Brick,sel, port,average,(UnsignedS&) value));
  double dValue=value.GetScalarValue();
  dValue*=(4.096/16384);
  return ((FloatS)dValue);
}
FloatS UTL_RFDIAG::GetNighthawkSrcAdc(const RFBrickS& Brick,const RFNHSrcAdcS& sel, UnsignedS average){
  UnsignedS value;
  UnsignedS readings=1;
  double   dValue = 0;
  
  for(int i=0; i< average; i++)
  {
      RFPropertyManager->WriteProperty(UTL_RF_PR_NIGHTHAWK_MODULE,UTL_RF_NH_MODULE_STRUCT(UTL_RF_NH_READ_SRC_ADC_TASK,Brick,sel, readings, (UnsignedS&)value));
      dValue += value.GetScalarValue();
  }
  dValue /= average;
  dValue *=(4.096/16384);    //convert to voltage
  return ((FloatS)dValue);
}
FloatS UTL_RFDIAG::GetNighthawkSynthAdc(const RFBrickS& Brick,const RFNHSynthAdcS& sel, UnsignedS average){
  UnsignedS value;
  UnsignedS readings=1;
  double   dValue = 0;
  for(int i=0; i< average; i++)
  {
      RFPropertyManager->WriteProperty(UTL_RF_PR_NIGHTHAWK_MODULE,UTL_RF_NH_MODULE_STRUCT(UTL_RF_NH_READ_SYNTH_ADC_TASK,Brick,sel, readings, (UnsignedS&)value));
      dValue += value.GetScalarValue();
  }

  dValue /= average;
  dValue *=(4.096/16384);   //convert to voltage
  return ((FloatS)dValue);
}
FloatS UTL_RFDIAG::GetNighthawkAwgAdc(const RFBrickS& Brick,const RFNHAwgAdcS& sel, UnsignedS average){
  UnsignedS value;
  UnsignedS readings=1;
  double   dValue = 0;

  for(int i=0; i< average; i++)
  {
      RFPropertyManager->WriteProperty(UTL_RF_PR_NIGHTHAWK_MODULE,UTL_RF_NH_MODULE_STRUCT(UTL_RF_NH_READ_AWG_ADC_TASK,Brick,sel, readings, (UnsignedS&)value));
      dValue += value.GetScalarValue();
  }

  dValue /= average;
  dValue *=(2.048/16384);   //convert to voltage
  return ((FloatS)dValue);
}

void  UTL_RFDIAG::GetNighthawkBoardTemp(const RFBrickS& Brick, FloatS& Temp1, FloatS& Temp2, FloatS& Temp3, FloatS& Temp4, const UnsignedS& Module){

  RFPropertyManager->WriteProperty(UTL_RF_PR_NIGHTHAWK_UTIL,UTL_RF_NH_UTIL_STRUCT(UTL_RF_NH_READ_BOARD_TEMP_TASK,Brick, 
																				  Temp1, Temp2, Temp3, Temp4, Module));

  return;
}

StringS UTL_RFDIAG::GetNighthawkCpinRev(const RFBrickS& Brick){
  StringS value;
  RFPropertyManager->WriteProperty(UTL_RF_PR_NIGHTHAWK_UTIL,UTL_RF_NH_UTIL_STRUCT(UTL_RF_NH_READ_CPIN_REV_TASK,Brick,value));
  return (value);
}

UnsignedS UTL_RFDIAG::GetNighthawkCalStorageSize(const RFBrickS& Brick){
  UnsignedS value;
  RFPropertyManager->WriteProperty(UTL_RF_PR_NIGHTHAWK_UTIL,UTL_RF_NH_UTIL_STRUCT(UTL_RF_NH_READ_CALSTORAGE_SIZE_TASK,Brick,value));
  return (value);
}

void UTL_RFDIAG::SetNighthawkBoardInfo(const RFBrickS& Brick, StringS& PartNumber, StringS& SerialNumber, StringS& Revision, const UnsignedS& Module){

  RFPropertyManager->WriteProperty(UTL_RF_PR_NIGHTHAWK_UTIL,UTL_RF_NH_UTIL_STRUCT(UTL_RF_NH_WRITE_BOARD_INFO_TASK,Brick,
																				  PartNumber, SerialNumber, Revision, Module));
}
void UTL_RFDIAG::SetNighthawkUnitInfo(const RFBrickS& Brick, StringS& PartNumber, StringS& SerialNumber, StringS& Revision){

  RFPropertyManager->WriteProperty(UTL_RF_PR_NIGHTHAWK_UTIL,UTL_RF_NH_UTIL_STRUCT(UTL_RF_NH_WRITE_BOARD_INFO_TASK,Brick,
																				  PartNumber, SerialNumber, Revision, 0));
}
void UTL_RFDIAG::SetNighthawkBaseBoardInfo(const RFBrickS& Brick, StringS& PartNumber, StringS& SerialNumber, StringS& Revision){

  RFPropertyManager->WriteProperty(UTL_RF_PR_NIGHTHAWK_UTIL,UTL_RF_NH_UTIL_STRUCT(UTL_RF_NH_WRITE_BOARD_INFO_TASK,Brick,
																				  PartNumber, SerialNumber, Revision, 1));  
}
void UTL_RFDIAG::SetNighthawkAWGBoardInfo(const RFBrickS& Brick, StringS& PartNumber, StringS& SerialNumber, StringS& Revision){

  RFPropertyManager->WriteProperty(UTL_RF_PR_NIGHTHAWK_UTIL,UTL_RF_NH_UTIL_STRUCT(UTL_RF_NH_WRITE_BOARD_INFO_TASK,Brick,
																				  PartNumber, SerialNumber, Revision, 2));
}
void UTL_RFDIAG::SetNighthawkLEDBoardInfo(const RFBrickS& Brick, StringS& PartNumber, StringS& SerialNumber, StringS& Revision){

  RFPropertyManager->WriteProperty(UTL_RF_PR_NIGHTHAWK_UTIL,UTL_RF_NH_UTIL_STRUCT(UTL_RF_NH_WRITE_BOARD_INFO_TASK,Brick,
																				  PartNumber, SerialNumber, Revision, 3));
}
void UTL_RFDIAG::SetNighthawkClockBoardInfo(const RFBrickS& Brick, StringS& PartNumber, StringS& SerialNumber, StringS& Revision){

  RFPropertyManager->WriteProperty(UTL_RF_PR_NIGHTHAWK_UTIL,UTL_RF_NH_UTIL_STRUCT(UTL_RF_NH_WRITE_BOARD_INFO_TASK,Brick,
																				  PartNumber, SerialNumber, Revision, 4));
}
void UTL_RFDIAG::SetNighthawkSrcBoardInfo(const RFBrickS& Brick, StringS& PartNumber, StringS& SerialNumber, StringS& Revision){
  RFPropertyManager->WriteProperty(UTL_RF_PR_NIGHTHAWK_UTIL,UTL_RF_NH_UTIL_STRUCT(UTL_RF_NH_WRITE_BOARD_INFO_TASK,Brick,
																				  PartNumber, SerialNumber, Revision, 5));
}
void UTL_RFDIAG::SetNighthawkDigBoardInfo(const RFBrickS& Brick, StringS& PartNumber, StringS& SerialNumber, StringS& Revision){
  RFPropertyManager->WriteProperty(UTL_RF_PR_NIGHTHAWK_UTIL,UTL_RF_NH_UTIL_STRUCT(UTL_RF_NH_WRITE_BOARD_INFO_TASK,Brick,
																				  PartNumber, SerialNumber, Revision, 6));
}
void UTL_RFDIAG::SetNighthawkRecvBoardInfo(const RFBrickS& Brick, StringS& PartNumber, StringS& SerialNumber, StringS& Revision){
  RFPropertyManager->WriteProperty(UTL_RF_PR_NIGHTHAWK_UTIL,UTL_RF_NH_UTIL_STRUCT(UTL_RF_NH_WRITE_BOARD_INFO_TASK,Brick,
																				  PartNumber, SerialNumber, Revision, 7));
}
void UTL_RFDIAG::SetNighthawkSynBoardInfo(const RFBrickS& Brick, StringS& PartNumber, StringS& SerialNumber, StringS& Revision){
  RFPropertyManager->WriteProperty(UTL_RF_PR_NIGHTHAWK_UTIL,UTL_RF_NH_UTIL_STRUCT(UTL_RF_NH_WRITE_BOARD_INFO_TASK,Brick,
																				  PartNumber, SerialNumber, Revision, 8));
}




void UTL_RFDIAG::GetNighthawkBoardInfo(const RFBrickS& Brick, StringS& PartNumber, StringS& SerialNumber, StringS& Revision, const UnsignedS& Module){

  RFPropertyManager->WriteProperty(UTL_RF_PR_NIGHTHAWK_UTIL,UTL_RF_NH_UTIL_STRUCT(UTL_RF_NH_READ_BOARD_INFO_TASK,Brick,
																				  PartNumber, SerialNumber, Revision, Module));
}
void UTL_RFDIAG::GetNighthawkUnitInfo(const RFBrickS& Brick, StringS& PartNumber, StringS& SerialNumber, StringS& Revision){

  RFPropertyManager->WriteProperty(UTL_RF_PR_NIGHTHAWK_UTIL,UTL_RF_NH_UTIL_STRUCT(UTL_RF_NH_READ_BOARD_INFO_TASK,Brick,
																				  PartNumber, SerialNumber, Revision, 0));
}
void UTL_RFDIAG::GetNighthawkBaseBoardInfo(const RFBrickS& Brick, StringS& PartNumber, StringS& SerialNumber, StringS& Revision){

  RFPropertyManager->WriteProperty(UTL_RF_PR_NIGHTHAWK_UTIL,UTL_RF_NH_UTIL_STRUCT(UTL_RF_NH_READ_BOARD_INFO_TASK,Brick,
																				  PartNumber, SerialNumber, Revision, 1));  
}
void UTL_RFDIAG::GetNighthawkAWGBoardInfo(const RFBrickS& Brick, StringS& PartNumber, StringS& SerialNumber, StringS& Revision){

  RFPropertyManager->WriteProperty(UTL_RF_PR_NIGHTHAWK_UTIL,UTL_RF_NH_UTIL_STRUCT(UTL_RF_NH_READ_BOARD_INFO_TASK,Brick,
																				  PartNumber, SerialNumber, Revision, 2));
}
void UTL_RFDIAG::GetNighthawkLEDBoardInfo(const RFBrickS& Brick, StringS& PartNumber, StringS& SerialNumber, StringS& Revision){

  RFPropertyManager->WriteProperty(UTL_RF_PR_NIGHTHAWK_UTIL,UTL_RF_NH_UTIL_STRUCT(UTL_RF_NH_READ_BOARD_INFO_TASK,Brick,
																				  PartNumber, SerialNumber, Revision, 3));
}
void UTL_RFDIAG::GetNighthawkClockBoardInfo(const RFBrickS& Brick, StringS& PartNumber, StringS& SerialNumber, StringS& Revision){

  RFPropertyManager->WriteProperty(UTL_RF_PR_NIGHTHAWK_UTIL,UTL_RF_NH_UTIL_STRUCT(UTL_RF_NH_READ_BOARD_INFO_TASK,Brick,
																				  PartNumber, SerialNumber, Revision, 4));
}
void UTL_RFDIAG:: GetNighthawkSrcBoardInfo(const RFBrickS& Brick, StringS& PartNumber, StringS& SerialNumber, StringS& Revision){
  RFPropertyManager->WriteProperty(UTL_RF_PR_NIGHTHAWK_UTIL,UTL_RF_NH_UTIL_STRUCT(UTL_RF_NH_READ_BOARD_INFO_TASK,Brick,
																				  PartNumber, SerialNumber, Revision, 5));
}
void UTL_RFDIAG:: GetNighthawkDigBoardInfo(const RFBrickS& Brick, StringS& PartNumber, StringS& SerialNumber, StringS& Revision){
  RFPropertyManager->WriteProperty(UTL_RF_PR_NIGHTHAWK_UTIL,UTL_RF_NH_UTIL_STRUCT(UTL_RF_NH_READ_BOARD_INFO_TASK,Brick,
																				  PartNumber, SerialNumber, Revision, 6));
}
void UTL_RFDIAG:: GetNighthawkRecvBoardInfo(const RFBrickS& Brick, StringS& PartNumber, StringS& SerialNumber, StringS& Revision){
  RFPropertyManager->WriteProperty(UTL_RF_PR_NIGHTHAWK_UTIL,UTL_RF_NH_UTIL_STRUCT(UTL_RF_NH_READ_BOARD_INFO_TASK,Brick,
																				  PartNumber, SerialNumber, Revision, 7));
}
void UTL_RFDIAG:: GetNighthawkSynBoardInfo(const RFBrickS& Brick, StringS& PartNumber, StringS& SerialNumber, StringS& Revision){
  RFPropertyManager->WriteProperty(UTL_RF_PR_NIGHTHAWK_UTIL,UTL_RF_NH_UTIL_STRUCT(UTL_RF_NH_READ_BOARD_INFO_TASK,Brick,
																				  PartNumber, SerialNumber, Revision, 8));
}

// Legacy accessors without revision
void UTL_RFDIAG:: GetNighthawkSrcBoardInfo(const RFBrickS& Brick, StringS& PartNumber, StringS& SerialNumber){
  StringS Revision;
  UTL_RFDIAG:: GetNighthawkSrcBoardInfo(Brick, PartNumber, SerialNumber, Revision);
}
void  UTL_RFDIAG::GetNighthawkDigBoardInfo(const RFBrickS& Brick, StringS& PartNumber, StringS& SerialNumber){
  StringS Revision;
  UTL_RFDIAG:: GetNighthawkDigBoardInfo(Brick, PartNumber, SerialNumber, Revision);
}
void  UTL_RFDIAG::GetNighthawkRecvBoardInfo(const RFBrickS& Brick, StringS& PartNumber, StringS& SerialNumber){
  StringS Revision;
  UTL_RFDIAG:: GetNighthawkRecvBoardInfo(Brick, PartNumber, SerialNumber, Revision);
}
void UTL_RFDIAG::GetNighthawkSynBoardInfo(const RFBrickS& Brick, StringS& PartNumber, StringS& SerialNumber){
  StringS Revision;
  UTL_RFDIAG:: GetNighthawkSynBoardInfo(Brick, PartNumber, SerialNumber, Revision);
}

void UTL_RFDIAG::GetNighthawkPowerStats(const RFBrickS& Brick, FloatS1D& Results){
  RFPropertyManager->WriteProperty(UTL_RF_PR_NIGHTHAWK_UTIL,UTL_RF_NH_UTIL_STRUCT(UTL_RF_NH_READ_PWR_STATS_TASK,Brick, Results));
}

//#####################################################################################################################################################################################################
// SUPPORT
//#####################################################################################################################################################################################################
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFDIAG::SetDebug()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RFDIAG::SetDebug(const RFDebugS& Debug)
{
  RFPropertyManager->WriteProperty(UTL_RF_PR_DEBUG, RFDebugS((RF_DEBUG)Debug | ((RF_DEBUG)Debug == RF_DEBUG_REGISTERS ? RF_DEBUG_INFO : RF_DEBUG_OFF)));
}




