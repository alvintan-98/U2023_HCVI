// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Date: May 10, 2010
// File: RF32VerifyScalarMeasureIFFreq.h
// Description: RF32 DCV source file
// 


#ifndef RF32VERIFFREQYSCALARMEASUREIFFREQ_H
#define RF32VERIFFREQYSCALARMEASUREIFFREQ_H

#include "RF32Base.h"



class RF32VerifyScalarMeasureIFFreq : public RF32Base
{
    IntS SelectedModule;             // characterization parameter
    IntS SelectedFilterCombo;        // characterization parameter
    IntS SelectedDSACode;            // characterization parameter
    IntS SelectedAmpOption;          // characterization parameter
    IntS SelectedDigOption;          // characterization parameter
    IntS SelectedConvOption;         // characterization parameter
    IntS SelectedIFFreqNum;          // characterization parameter
    IntS SelectedFreqIncrement;      // characterization parameter
    BoolS EnableDigFreq;             // characterization parameter
    BoolS EnableDetFreq;             // characterization parameter
    BoolS EnablePlotDigFreq;         // characterization parameter
    BoolS EnablePlotDetFreq;         // characterization parameter
    FloatS DebugIFFreq;              // characterization parameter
    FloatS MsrLevel1BelowMax;        // characterization parameter
    FloatS MsrLevel2BelowMax;        // characterization parameter

    void GetCharParameters();        // Encapsulates getting all of the Characterization Parameters used in this task

    void GetTaskParameters();        // Encapsulates getting all of the Task Parameters used in this task

    RFCalPortFreqList *pCalList;      // assigned from cal object GetPortList method

    void InitParams();               // Used to initialize Task data

    void TaskSetup();                // Hardware setup

    void DCVTaskExecute();        // Used to execute a Task

    void TaskCleanup(bool is_reset); // Cleanup hardware setup

    void UpdateCharParams();         // Used to update Char parameters

    void GetDlogComment(UTL::StringS& dlogComment,          // returned Description
                        const UTL::StringS& description,    // Describe the test
                        const IntS& diplexerFilter,
                        const StringS& comboNameS,
                        const UnsignedS& digOption,
                        const UnsignedS& converterOption,
                        const int fIndex,
                        const FloatS ifFreq
                        );
}; 

#endif

