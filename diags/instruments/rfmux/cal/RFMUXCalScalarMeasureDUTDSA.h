// Copyright (C) Cohu, Inc. 2024
//               All Rights Reserved
// Author: MK
// Date: Jan 8, 2024
// File: RFMUXCalScalarMeasureDUTDSA.h
// Description: RFMUX DCV source file to bring in DUT DSA cal from RD into PME
// 

#pragma once

#include "RFMUXBase.h"

#include "UnisonDlog.h"

#include "RFMUXCalTestIDRegistry.h"      // for localRegistry[]


class RFMUXCalScalarMeasureDUTDSA : public RFMUXBase
{
	BoolS calConfigStatus;			

    BoolS EnablePlotDig;            // assigned to EnablePlotDig Characterization Parameter
    IntS SelectedFilterCombo;    	// assigned to SelectedFilterCombo Characterization Parameter
    IntS SelectedPath;				// assigned to SelectedPath Characterization Parameter
    IntS SelectedFreq;				// assigned to SelectedFreq Characterization Parameter
    IntS SelectedFreqRange;          // assigned to SelectedFreq Characterization Parameter
    IntS SelectedDSACode;  		    // assigned to SelectedDSACode Characterization Parameter
    IntS SelectedDiscriminator;     // assigned to SelectedDiscriminator Characterization Parameter
    IntS NumDebugFreqs;				// assigned to NumDebugFreqs Characterization Parameter
    BoolS UseDebugFreq;				// assigned to UseDebugFreq Characterization Parameter
    FloatS DebugFreq;				// assigned to DebugFreq Characterization Parameter
    FloatS MsrLevelBelowMax;		// assigned to MsrLevelBelowMax Characterization Parameter
    IntS OverrideCalMode;           // characterization parameter

    BoolS TaskIsInCalMode;            // true=calibration, false=verification
    BoolS DoSerialScaMsrPath;         // true= parallel
    BoolS DoDDC;                      // true= DDC
    BoolS UseExtSourceAbove6GHz;                // Cal like the tester had 6GHz Generator   

    RFCalPortFreqList* pCalList;      // assigned from cal object GetPortList method

    FloatS MaxMsrLevel;               // 
    FloatS MsrFreq;                   // 
    FloatS MsrLOOffset;
    FloatS MsrOccupiedBW;

	PinML TrigOutPins;				// for triggering
	PinML DigitizerPins;			// for triggering

	FloatS Point1BelowMaxMeasLevel_dB;   	// Task Parameter  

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
                                    const UTL::IntS &filterCombo,       // Filter combo, 1 based
                                    RF_RCV_PATH path,                   // path enum
                                    const UTL::FloatS &freq,            // frequency Hz
                                    const UTL::FloatS &msrlevel,         // msrlevel in dBm
                                    const UTL::IntS &dsaNum            // DSA number
                                    );

    void InitParams();               // Used to initialize Task data

    void TaskSetup();                // Hardware setup

//    void MeasureScaSrcRefLevels();   // Source Cal

    void DCVTaskExecute();           // Used to execute a Task
    
    void TaskCleanup(bool is_reset); // Cleanup hardware setup
     
    void UpdateCharParams();         // Used to update Char parameters

    int  GetNumAverages(RF_PORT_DISCRIMINATOR disc, RF_RCV_PATH path, int dsa, double freq);

};

