// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Date: Aug 16, 2016
// File: RAVENCalScalarMeasureIF.h
// Description: RAVEN DCV source file
// 

#pragma once


#include "RAVENBase.h"


class RAVENCalScalarMeasureIF : public RAVENBase
{
    BoolS EnableDeltaPath;       // characterization parameter
    BoolS EnableDeltaDig;        // characterization parameter
    BoolS EnableDeltaDet;        // characterization parameter
    BoolS EnablePlotDeltaPath;   // characterization parameter
    BoolS EnablePlotDeltaDig;    // characterization parameter
    BoolS EnablePlotDeltaDet;    // characterization parameter
    IntS SelectedModule;         // characterization parameter
    IntS SelectedDiplexer;       // characterization parameter
	IntS SelectedFilter;         // characterization parameter
	IntS SelectedDSA;            // characterization parameter
    FloatS MsrLevel1BelowMax;    // characterization parameter
    FloatS MsrLevel2BelowMax;    // characterization parameter
    IntS OverrideCalMode;        // characterization parameter
    IntS NumAvgs;                // characterization parameter
	void GetCharParameters();    // Encapsulates getting all of the Characterization Parameters used in this task

    BoolS TaskIsInCalMode;            // true=calibration, false=verification
	void GetTaskParameters();    // Encapsulates getting all of the Task Parameters used in this task

    RFCalPortFreqList* pCalList;      // assigned from cal object GetPortList method
//	RFEngineeringCalibrationModeS PreviousCalMode;  // LoadEngineeringCalMode(PreviousCalMode) in TaskCleanup

	FloatS MaxMsrLevel;               // 
	FloatS MsrFreq;                   // 
	FloatS MsrLOOffset;
	FloatS MsrOccupiedBW;

	PinML TrigOutPins;				  // for triggering
	PinML DigitizerPins;			  // for triggering
	
    void InitParams();                // Used to initialize Task data
    
    void TaskSetup();                 // Hardware setup
    
    void DCVTaskExecute();            // Used to execute a Task
    
    void TaskCleanup(bool is_reset);  // Cleanup hardware setup
    
    void UpdateCharParams();          // Used to update Char parameters

    void ScalarMeasureIFDeltaPathGain();
    void ScalarMeasureIFDeltaDigitizerGain();

	void GetDlogComment( 	UTL::StringS &dlogComment,          // returned Description
													const UTL::StringS &description,    // Describe the test  
                                                    const IntS dlogPortNum,
                                                    const RFPortFilterS& filter,		
													const RFDSAS& dsa,
                                                    const UnsignedS& converterOption,
													const UnsignedS& ampOption,
													const UnsignedS& digOption,
                                                    const UTL::FloatS &msrlevel         // msrlevel in dBm 
													);
    void PlotDetecterVsDigitizer(RF_RCV_PATH& path, PinML& srcPorts, PinML& msrPorts);

};


