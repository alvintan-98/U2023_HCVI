// Copyright (C) Cohu Corporation 2023
//               All Rights Reserved
// Author: MK
// Date: May 1, 2023
// File: RFMUXCalScalarMeasurePath.h
// Description: RFMUX DCV source file
// 


#pragma once

#include "RFMUXBase.h"

#include "UnisonDlog.h"

#include "RFMUXCalTestIDRegistry.h"      // for localRegistry[]


class RFMUXCalScalarMeasurePath : public RFMUXBase
{
	BoolS calConfigStatus;			

    BoolS EnablePlotDig;            // assigned to EnablePlotDig Characterization Parameter
    IntS SelectedFilterCombo;       // assigned to SelectedFilterCombo Characterization Parameter
    IntS SelectedPath;				// assigned to SelectedPath Characterization Parameter
    FloatS SelectedFreq;				// assigned to SelectedFreq Characterization Parameter
    IntS SelectedFreqRange;				// assigned to SelectedFreqRange Characterization Parameter
    IntS SelectedDiscriminator;     // assigned to SelectedDiscriminator Characterization Parameter
    IntS NumDebugFreqs;				// assigned to NumDebugFreqs Characterization Parameter
    BoolS UseDebugFreq;				// assigned to UseDebugFreq Characterization Parameter
    FloatS DebugFreq;				// assigned to DebugFreq Characterization Parameter
    FloatS MsrLevelBelowNom;		// assigned to MsrLevelBelowNom Characterization Parameter
    IntS OverrideCalMode;           // characterization parameter
    IntS DigAverages1;              // characterization parameter    
    IntS DigAverages2;              // characterization parameter
    IntS PwrAveragesExt;            // characterization parameter

    BoolS TaskIsInCalMode;            // true=calibration, false=verification
    BoolS DoSerialScaMsrPath;         // true= parallel
    BoolS DoDDC;                      // true= DDC
    BoolS CableCal;                   // true= delta gain cal enabled
    BoolS DoRefMeasurements;          // true= do input reference measurements
    BoolS UseDigCorrection;           // false =  PS correction
    BoolS UseExtSourceAbove6GHz;      // Cal like the tester had 6GHz Generator + Vaunix   
    
    RFCalPortFreqList* pCalList;      // assigned from cal object GetPortList method

    FloatS MaxMsrLevel;               // 
    FloatS MsrFreq;                   // 
    FloatS MsrLOOffset;
    FloatS MsrOccupiedBW;

	PinML TrigOutPins;				// for triggering
	PinML DigitizerPins;			// for triggering

	FloatS Point1BelowMaxMeasLevel_dB;   	// Task Parameter  
	BoolS RunOffsetCalOnly;

	bool GetTaskLimitsDigitizer(                                         // will return true if found
									UTL::FloatS &Expected,              // Expected value
									UTL::FloatS &LoLimit,               // Low limit returned value
									UTL::FloatS &HiLimit,               // High limit returned value
									const UTL::FloatS &ExDef,           // Expect default value
									const UTL::FloatS &LoDef,           // Low default value
									const UTL::FloatS &HiDef,           // High default value
									RF_RCV_PATH path,                   // path enum
									const UTL::FloatS &freq             // frequency Hz
									); 

    void GetDlogComment( 			UTL::StringS &dlogComment,          // returned with Description, path, discriminator, and frequency in the string
                                    const UTL::StringS &description,    // Describe the test
                                    RF_RCV_PATH path,                   // path enum
                                    const UTL::UnsignedS &fIndex,       // frequency index
                                    const UTL::FloatS &freq,            // frequency Hz
                                    const UTL::FloatS &msrlevel         // msrlevel in dBm
                                    );



	void GetCharParameters();		// Encapsulates getting all of the Characterization Parameters used in this task

    void InitParams();               // Used to initialize Task data

    void TaskSetup();                // Hardware setup

//    void MeasureScaSrcRefLevels();   // Source Cal

    void DCVTaskExecute();           // Used to execute a Task
    
    void TaskCleanup(bool is_reset); // Cleanup hardware setup
     
    void UpdateCharParams();         // Used to update Char parameters
    
    void RunMeasureOffsetCal();
    
    int GetMeasureIndex(int measure_path);

};

class RFMUXCalScalarMeasurePath_VrfMode : public RFMUXCalScalarMeasurePath
{
    public:
    RFMUXCalScalarMeasurePath_VrfMode(){};
    ~RFMUXCalScalarMeasurePath_VrfMode(){};

    void InitParams();               // Used to initialize Task data
};
