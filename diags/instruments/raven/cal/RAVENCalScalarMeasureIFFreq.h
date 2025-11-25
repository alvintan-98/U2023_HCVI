// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Date: Aug 16, 2016
// File: RAVENCalScalarMeasureIFFreq.h
// Description: RAVEN DCV source file
// 

#pragma once

#include "RAVENBase.h"



class RAVENCalScalarMeasureIFFreq : public RAVENBase
{
    IntS SelectedModule;             // characterization parameter
    IntS SelectedFilter;             // characterization parameter
    IntS SelectedDSACode;            // characterization parameter
    IntS SelectedAmpOption;          // characterization parameter
    IntS SelectedDigOption;          // characterization parameter
    IntS SelectedConvOption;         // characterization parameter
    IntS SelectedIFFreqNum;          // characterization parameter
    BoolS EnableDigDeltaFreq;        // characterization parameter
    BoolS EnableDetDeltaFreq;        // characterization parameter
    BoolS EnablePlotDigDeltaFreq;    // characterization parameter
    BoolS EnablePlotDetDeltaFreq;    // characterization parameter
    FloatS DebugIFFreq;              // characterization parameter
    FloatS MsrLevel1BelowMax;        // characterization parameter
    FloatS MsrLevel2BelowMax;        // characterization parameter
    IntS OverrideCalMode;            // characterization parameter
    IntS NumDigAvgs;                 // characterization parameter
    void GetCharParameters();        // Encapsulates getting all of the Characterization Parameters used in this task

    void GetTaskParameters();        // Encapsulates getting all of the Task Parameters used in this task

    RFCalPortFreqList *pCalList;      // assigned from cal object GetPortList method
// RFEngineeringCalibrationModeS PreviousCalMode;  // LoadEngineeringCalMode(PreviousCalMode) in TaskCleanup

    FloatS MaxMsrLevel;               //
    FloatS MsrFreq;                   //
    FloatS MsrLOOffset;
    FloatS MsrOccupiedBW;

    PinML TrigOutPins;                // for triggering
    PinML DigitizerPins;              // for triggering

    BoolS TaskIsInCalMode;            // true=calibration, false=verification

    void InitParams();               // Used to initialize Task data

    void TaskSetup();                // Hardware setup

    void DCVTaskExecute();        // Used to execute a Task

    void TaskCleanup(bool is_reset); // Cleanup hardware setup

    void UpdateCharParams();         // Used to update Char parameters
    void SetDetDeltaFreqGainOffsetCalFactors(const PinML& msrPort, const RFPortFilterS& filter, const FloatS& ifFreq, const FloatS& deltaGainCalValue, const FloatS& deltaOffsetCalValue);

    void GetDlogComment(UTL::StringS& dlogComment,          // returned Description
                        const UTL::StringS& description,    // Describe the test
                        const IntS& filterCombo,
                        const StringS& comboNameS,
                        const RFDSAS& dsa,
                        const UnsignedS& digOption,
                        const UnsignedS& converterOption,
                        const IntS&  fIndex,
                        const FloatS ifFreq
                        );
}; 



