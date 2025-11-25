// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Date: Aug 16, 2016
// File: REDDRAGONCalScalarMeasureIF.h
// Description: REDDRAGON DCV source file
// 

#pragma once


#include "REDDRAGONBase.h"


class REDDRAGONCalScalarMeasureIF : public REDDRAGONBase
{
    const double VALID_IF_LEVEL = -30.0; //Validation that we are measuring actual signal if above threshhold

    IntS SelectedFilterCombo;    // characterization parameter
    BoolS EnablePlot;            // characterization parameter
    IntS SelectedDSA;            // characterization parameter
    IntS SelectedDSACode;        // characterization parameter
    FloatS MsrLevelBelowMax;    // characterization parameter
    BoolS DoDDC;                      // true= DDC
    IntS NumAvgs;                // characterization parameter

    RFCalPortFreqList* pCalList;      // assigned from cal object GetPortList method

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

    void ScalarMeasureIFDSAGain();
    void ScalarMeasureIFDeltaDigitizerGain();

	void GetDlogComment( 	UTL::StringS &dlogComment,          // returned Description
													const UTL::StringS &description,    // Describe the test  
                                                    const IntS dlogPortNum,
                                                    const IntS ifDSANum,
                                                    const RFPortFilterS& filter,		
													const RFDSAS& dsa,
                                                    const UnsignedS& converterOption,
													const UnsignedS& ampOption,
													const UnsignedS& digOption,
                                                    const UTL::FloatS &msrlevel         // msrlevel in dBm 
													);

};


