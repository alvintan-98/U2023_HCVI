// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Date: May 10, 2010
// File: RF32CalScalarMeasureRFUsingDownConverter.h
// Description: RF32 DCV source file
// 


#ifndef RF32CALSCALARMEASURERF_USINGDOWNCONVERTER_H
#define RF32CALSCALARMEASURERF_USINGDOWNCONVERTER_H

#include "RF32Base.h"


#include "RF32CalTestIDRegistry.h"      // for localRegistry[]


class RF32CalScalarMeasureRFUsingDownConverter : public RF32Base
{
	BoolS calConfigStatus;			

    BoolS EnablePlotDig;            // assigned to EnablePlotDig Characterization Parameter
    IntS SelectedPort;				// assigned to SelectedPort Characterization Parameter
    IntS SelectedPath;				// assigned to SelectedPath Characterization Parameter
    IntS SelectedDiscriminator;     // assigned to SelectedDiscriminator Characterization Parameter
    IntS NumDebugFreqs;				// assigned to NumDebugFreqs Characterization Parameter
    BoolS UseDebugFreq;				// assigned to UseDebugFreq Characterization Parameter
    FloatS DebugFreq;				// assigned to DebugFreq Characterization Parameter
    FloatS MsrLevelBelowMax;		// assigned to MsrLevelBelowMax Characterization Parameter
    IntS OverrideCalMode;           // characterization parameter

    BoolS TaskIsInCalMode;            // true=calibration, false=verification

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
									RF_PORT_DISCRIMINATOR discriminator,// discriminator enum
									const UTL::FloatS &freq             // frequency Hz
									); 

    void GetDlogComment( 			UTL::StringS &dlogComment,          // returned with Description, path, discriminator, and frequency in the string
                                    const UTL::StringS &description,    // Describe the test
                                    RF_RCV_PATH path,                   // path enum
                                    RF_PORT_DISCRIMINATOR discriminator,// discriminator enum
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

};

#endif


