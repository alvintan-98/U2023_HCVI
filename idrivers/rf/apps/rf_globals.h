//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// rf_globals.h
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2021-05-18 dnguyen
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#ifndef RF_GLOBALS_H
#define RF_GLOBALS_H

#include "rf_driver.h"
using namespace std;

// last measure type
extern RF_MEASURE_TYPE RFMeasureType;

// vector result type array sizes
unsigned short RFVectorResultSize[] = { 2, 2, 2, 1, 1 };

/////////////////////////////////////////////////////////////////////
//
//	here for GDT use
//
//	these sort out what type of measurement 
//
extern bool	MeasureUserUsed;
extern bool	OccupiedBwUsed;
//
//	these sort out what type of digitizer setup 
//
extern RFFrequencyTypeS	FreqTypeUsedLast;
extern bool	ConverterRateUsed;
extern bool LowSamplingUsed;

extern bool	updatingGDT;

//---------------------------------------------------------------------
class HWSetting
{
public:
  HWSetting(const PinML& pins, const RFSamplingModeS& sampling_mode)
    : Pins(pins), SamplingMode(sampling_mode) {}
  HWSetting()
    : Pins(UTL_VOID), SamplingMode(UTL_VOID) {}
  
  PinML           Pins;
  RFSamplingModeS SamplingMode;
};
typedef map<StringS, HWSetting> HWSettingMap;
static HWSettingMap WaveformHWSetting;

//#####################################################################################################################################################################################################
// Triggers
//#####################################################################################################################################################################################################

struct TriggerInfo
{
    TriggerInfo(const PinML& rfPins, const PinML& substitutePins, const StringS& syncRef, const BoolS isSource, const DSPTriggerTypeS& triggerType, const DSPTriggerEventS& triggerEvent, const BoolS IsAWG) 
	: RFPins(rfPins), SubstitutePins(substitutePins), SyncRef(syncRef), IsSource(isSource), TriggerType(triggerType), TriggerEvent(triggerEvent), IsAWG(IsAWG) {}
    
    PinML            RFPins;
    PinML            SubstitutePins;
    StringS          SyncRef;
    BoolS            IsSource;
    DSPTriggerTypeS  TriggerType;
    DSPTriggerEventS TriggerEvent;
    BoolS            IsAWG;
};

// '==' operator needs to be defined for List operation  move() 
// just checking for RFPins and IsSource
// RFPins and isSource are suffice to uniquely id triggers
bool operator == (TriggerInfo a, TriggerInfo b) {
    return ((a.IsSource == b.IsSource) && (a.RFPins == b.RFPins) && (a.IsAWG == b.IsAWG));
}

static list<TriggerInfo> TriggerInfoList;

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// EXTERNAL REFERENCES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// property manager pointer
extern UTL_PROPERTY_MANAGER* RFPropertyManager;

// dsp property manager pointer
extern UTL_PROPERTY_MANAGER* DSPPropertyManager;

// system property manager pointer
extern UTL_PROPERTY_MANAGER* SYSTEMPropertyManager;

// waveform manager pointer
extern UTL_WAVEFORM_MANAGER* WaveformManager; // DSP
extern UTL_RF_WAVEFORM_MANAGER *RFWaveformManager; // RF

// delay manager pointer
extern UTL_DELAY_MANAGER* DelayManager;

// setup manager pointer
extern UTL_RF_SETUP_MANAGER* RFSetupManager;

//	rf connection map to HSBs
extern	UTL_RF_CONNECTION_MAP	*rfConnMap;


//#####################################################################################################################################################################################################
// SUPPORT
//#####################################################################################################################################################################################################
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RFGet() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
template <typename T> static T RFGet (const PinML& pins, int property)
{
  // profiler
  IDRIVER_TRACE();

  // define return value
  T value (pins.GetNumPins());

  // gets property value
    RFPropertyManager->GetProperty (property, pins, value);

  // return value
  return value;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RFGetAWG() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
template <typename T> static T RFGetAWG(const PinML& pins, int property, const RFModulationModeS& mode, const RFToneS& tone)
{
	// profiler
	IDRIVER_TRACE();

	// if not valid pin return void
	if (!RFSetupManager->SelectPin (pins, RF_SETUP_SOURCE, updatingGDT ? false : true))
		return UTL_VOID;

	// get awg pins
	PinML awg_pins = RFSetupManager->GetAWGPins(mode, tone);

	if (!awg_pins.GetNumPins()) {
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER,  "Valid AWG source pin not found", pins, NO_SITES, UTL_VOID, __FILE__, __LINE__); 

		// just for simulator; it will continue after reporting error
		return T(pins.GetNumPins());
	}

	// read data into local storage
	T value(awg_pins.GetNumPins());
	DSPPropertyManager->GetProperty(property, awg_pins, value);

	// return value
	return value;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RFGetDIG() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
template <typename T> static T RFGetDIG(const PinML& pins, int property)
{
	// profiler
	IDRIVER_TRACE();

	// if not valid pin return void
	if (!RFSetupManager->SelectPin (pins, RF_SETUP_MEASURE, updatingGDT ? false : true))
		return UTL_VOID;

	// get awg pins
	PinML dig_pins = RFSetupManager->GetDIGPins();

	if (dig_pins.GetNumPins() == 0)
	{
	  UTL_ReportError(UTL_ERR_INVALID_PARAMETER,  "Valid measure pin not found", 
			  NO_SITES, UTL_VOID, __FILE__, __LINE__); 

	  // just for simulator; it will continue after reporting error
	  T value(pins.GetNumPins(), true);
	  return value;
	}
	
	// read data into local storage
	T value(dig_pins.GetNumPins());
	DSPPropertyManager->GetProperty(property, dig_pins, value);

	// return value
	return value;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RFGetWaveformName() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
StringS RFGetWaveformName (const StringS& wave, const RFModulationModeS& mode, const RFToneS& tone)
{
	// look for waveform
	return StringS(wave + (mode == RF_MODULATION_I ? "__I" : "__Q") + (tone == RF_TONE_1 ? "" : "2"));
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RFGetWaveform() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
template <typename T> T* RFGetWaveform (const StringS& wave, const RFModulationModeS& mode, const RFToneS& tone, const bool report_error = true)
{
	// look for waveform
	T* waveform = dynamic_cast<T*>(WaveformManager->FindWaveform(RFGetWaveformName(wave, mode, tone)));

	// if not found report error
	if (report_error && !waveform)
		UTL_ReportError(UTL_ERR_OBJECT_NOT_FOUND, "Waveform not found", UTL_VOID, NO_SITES, wave, __FILE__, __LINE__);

	// return pointer to waveform object (or null if not found)
	return waveform;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RFGetSequence() 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
UTL_DSP_SEQUENCE* RFGetSequence (const StringS& wave, const RFModulationModeS& mode, const RFToneS& tone, const bool report_error = true)
{
	// look for sequence
	UTL_DSP_SEQUENCE* sequence = dynamic_cast<UTL_DSP_SEQUENCE*>(WaveformManager->FindSequence(RFGetWaveformName(wave, mode, tone)));

	// if not found report error
	if (report_error && !sequence)
		UTL_ReportError(UTL_ERR_OBJECT_NOT_FOUND, "Sequence not found", UTL_VOID, NO_SITES, wave, __FILE__, __LINE__);

	// return pointer to sequence object (or null if not found)
	return sequence;
}


#endif