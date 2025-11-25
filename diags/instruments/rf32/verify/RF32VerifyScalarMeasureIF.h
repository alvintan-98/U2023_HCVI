// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Date: May 10, 2010
// File: RF32VerifyScalarMeasureIF.h
// Description: RF32 DCV source file
//


#ifndef RF32VERIFYSCALARMEASUREIF_H
#define RF32VERIFYSCALARMEASUREIF_H

#include "RF32Base.h"



class RF32VerifyScalarMeasureIF : public RF32Base
{
    BoolS EnablePathError;       // characterization parameter
    BoolS EnableDigError;        // characterization parameter
    BoolS EnableDetError;        // characterization parameter
    BoolS EnablePlotPathError;   // characterization parameter
    BoolS EnablePlotDigError;    // characterization parameter
    BoolS EnablePlotDetError;    // characterization parameter
    IntS SelectedModule;         // characterization parameter
    IntS SelectedDiplexer;       // characterization parameter
    IntS SelectedFilter;         // characterization parameter
    IntS SelectedLevelNum;            // characterization parameter
    FloatS MsrLevel1BelowMax;    // characterization parameter
    FloatS MsrLevel2BelowMax;    // characterization parameter
    void GetCharParameters();    // Encapsulates getting all of the Characterization Parameters used in this task

    void GetTaskParameters();    // Encapsulates getting all of the Task Parameters used in this task

    RFCalPortFreqList* pCalList;      // assigned from cal object GetPortList method

    FloatS MaxMsrLevel;               //
    FloatS MsrFreq;                   //
    FloatS MsrLOOffset;
    FloatS MsrOccupiedBW;

    PinML TrigOutPins;				  // for triggering
    PinML DigitizerPins;			  // for triggering

    void InitParams();               // Used to initialize Task data

    void TaskSetup();                // Hardware setup

    void DCVTaskExecute();        // Used to execute a Task

    void TaskCleanup(bool is_reset); // Cleanup hardware setup

    void UpdateCharParams();         // Used to update Char parameters

    void GetDlogComment( 	UTL::StringS &dlogComment,          // returned Description
                                                    const UTL::StringS &description,    // Describe the test
                                                    const RFPortDiplexerS& diplexer,
                                                    const RFPortFilterS& filter,
                                                    const UnsignedS& converterOption,		
                                                    const UnsignedS& ampOption,
                                                    const UnsignedS& digOption,
                                                    const UTL::FloatS &msrlevel         // msrlevel in dBm
                                                  );
};

#endif

