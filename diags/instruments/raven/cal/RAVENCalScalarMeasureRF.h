// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Date: May 10, 2010
// File: RAVENCalScalarMeasureRF.h
// Description: RAVEN DCV source file
// 


#ifndef RAVENCALSCALARMEASURERF_USINGDOWNCONVERTER_H
#define RAVENCALSCALARMEASURERF_USINGDOWNCONVERTER_H

#include "RAVENBase.h"


#include "RAVENCalTestIDRegistry.h"      // for localRegistry[]


class RAVENCalScalarMeasureRF : public RAVENBase
{
    public:
    RAVENCalScalarMeasureRF(){};
    ~RAVENCalScalarMeasureRF(){};

	BoolS calConfigStatus;			

    BoolS EnablePlots;                  // assigned to EnablePlots for Digitizer and Detector Characterization Parameter
    BoolS EnableSelectedPortFreqDSPPlot;// assigned to EnableSelectedPortFreqDSPPlot Characterization Parameter
    IntS SelectedPort;				    // assigned to SelectedPort Characterization Parameter
    IntS SelectedFreqNum;               // assigned to SelectedFreq Characterization Parameter
    IntS SelectedDig;                   // assigned to SelectedDig Characterization Parameter
    BoolS EnableScalarHighestLevelCal;  // assigned to EnableScalarHighestLevelCal Characterization Parameter
    BoolS EnableScalarHighLevelCal;     // assigned to EnableScalarMidLevelCal Characterization Parameter
    BoolS EnableScalarMidLevelCal;      // assigned to EnableScalarMidLevelCal Characterization Parameter
    BoolS EnableScalarLowLevelCal;      // assigned to EnableScalarMidLevelCal Characterization Parameter
    BoolS EnableScalarLowestLevelCal;   // assigned to EnableScalarLowestLevelCal Characterization Parameter
    BoolS EnableIncidentHighLevelCal;   // assigned to EnableIncidentHighLevelCal Characterization Parameter
    BoolS EnableIncidentMidLevelCal;    // assigned to EnableIncidentHighLevelCal Characterization Parameter
    BoolS EnableIncidentLowLevelCal;    // assigned to EnableIncidentLowLevelCal Characterization Parameter
    BoolS EnableScalarCal;          // assigned to EnableScalarCal Verify Characterization Parameter
    BoolS EnableIncidentCal;        // assigned to EnableIncidentHighLevelCal Verify Characterization Parameter
    BoolS EnableReflectedCal;       // assigned to EnableReflectedCal Cal and Verify Characterization Parameter
    IntS NumDebugFreqs;				// assigned to NumDebugFreqs Characterization Parameter
    BoolS UseDebugFreq;				// assigned to UseDebugFreq Characterization Parameter
    BoolS HighPrecision;            // assigned to UseHighPrecision Characterization Parameter
    IntS NumAvgs;                   // assigned to NumAvgs Characterization Parameter
    FloatS DebugFreq;				// assigned to DebugFreq Characterization Parameter
    FloatS MsrLevelBelowMax;		// assigned to MsrLevelBelowMax Characterization Parameter
    IntS OverrideCalMode;           // characterization parameter
    IntS Vrf_Selected_FilterComboNum;    // characterization parameter
    FloatS Vrf_LOfreq;          // characterization parameter
    BoolS Vrf_SweepLO;          // characterization parameter
    IntS Vrf_SweepLO_Incr;      // characterization parameter
    FloatS VrfMode_MinLOfreq;       // characterization parameter
    FloatS VrfMode_MaxLOfreq;       // characterization parameter
    IntS VrfMode_IF_FilterNum;      // characterization parameter
    IntS VrfMode_DIG_FilterNum;     // characterization parameter
    IntS Vrf_Selected_ConverterNum;  // characterization parameter

    BoolS TaskIsInCalMode;            // true=calibration, false=verification

    RFCalPortFreqList* pCalList;      // assigned from cal object GetPortList method

    FloatS MaxMsrLevel;               // 
    FloatS MsrFreq;                   // 
    FloatS MsrLOOffset;
    FloatS MsrOccupiedBW;

	PinML TrigOutPins;				// for triggering
	PinML DigitizerPins;			// for triggering

	FloatS RFBelowMaxMeasLevel_dB;   	// Task Parameter  

	virtual bool GetTaskLimitsDigitizer(                                        // will return true if found
                                    RF_MEAS_MODE rfmode,                // Scalar, Incident or Reflected
									UTL::FloatS &Expected,              // Expected value
									UTL::FloatS &LoLimit,               // Low limit returned value
									UTL::FloatS &HiLimit,               // High limit returned value
									const UTL::FloatS &ExDef,           // Expect default value
									const UTL::FloatS &LoDef,           // Low default value
									const UTL::FloatS &HiDef,           // High default value
									RF_RCV_PATH path,                   // path enum
									const UTL::FloatS &freq             // frequency Hz
									); 

    virtual void GetDlogComment( 			RF_MEAS_MODE rfmode,
                                    UTL::StringS &dlogComment,          // returned with Description, path, and frequency in the string
                                    const UTL::StringS &description,    // Describe the test
                                    RF_RCV_PATH path,                   // path enum
                                    const UnsignedS freqNum,            // frequency number (1 based)
                                    const UTL::FloatS &freq,            // frequency Hz
                                    const UTL::FloatS &loOffsetFreq, 
                                    const UTL::UnsignedS &ifFilterType, 
                                    const UTL::FloatS &ifFilterFreq, 
                                    const UTL::FloatS &sampleRate, 
                                    const UTL::UnsignedS &numSamples, 
                                    const UTL::UnsignedS &digFilterType, 
                                    const UTL::FloatS &digFilterFreq, 
                                    const UTL::FloatS &msrlevel,        // msrlevel in dBm
                                    const UTL::IntS& selectedDigS
                                    );



	virtual void GetCharParameters();		// Encapsulates getting all of the Characterization Parameters used in this task

    virtual void GetTaskParameters();		// Encapsulates getting all of the Task Parameters used in this task

    virtual void InitParams();               // Used to initialize Task data

    virtual void TaskSetup();                // Hardware setup

    virtual void DCVTaskExecute();           // Used to execute a Task

    virtual void Calibrate( RF_MEAS_MODE rfmode);
    
    virtual void TaskCleanup(bool is_reset); // Cleanup hardware setup
     
    virtual void UpdateCharParams();         // Used to update Char parameters

};


// Used for Verify when all RF Paths need to be tested
class RAVENCalScalarMeasureRF_VrfMode : public RAVENCalScalarMeasureRF
{
    public:
    RAVENCalScalarMeasureRF_VrfMode(){};
    ~RAVENCalScalarMeasureRF_VrfMode(){};

    void InitParams();               // Used to initialize Task data
};

// Used for Verifying when Scalar Mid RF Path is needed to test IF Frequency response Accuracy for Combos 2 to 7
class RAVENCalScalarMeasureRF_OneScaOnly_VrfMode : public RAVENCalScalarMeasureRF
{
    public:
    RAVENCalScalarMeasureRF_OneScaOnly_VrfMode(){};
    ~RAVENCalScalarMeasureRF_OneScaOnly_VrfMode(){};

    void InitParams();               // Used to initialize Task data
};


#endif


