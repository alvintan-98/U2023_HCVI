// Copyright (C) COHU 2023
//               All Rights Reserved
// Author: MK
// Date: Jul 25, 2023
// File: RFMUXCalVector2Port.h
// Description: RFMUX DCV source file
// 

#pragma once

#include "RFMUXBase.h"
#include "RFMUXCal2Port.h"
#include "UnisonDlog.h"

#include <sys/time.h>
#include <set>
#include <utility>

class RFMUXCalVector2Port : public Two_Port_Common //(contain all the multiS Stuff) RFMUXBase
{
    bool isSwept = false;
    
    void InitParams();                  // Used to initialize Task data
    
    void TaskSetup();                   // Hardware setup
    
    void DCVTaskExecute();              // Used to execute a Task
    
    void TaskCleanup(bool is_reset);    // Cleanup hardware setup
     
    void UpdateCharParams();            // Used to update Char parameters

    void GetCharParameters();		    // Encapsulates getting all of the Characterization Parameters used in this task

    void ReadAutoCalLoadBoardCalFactors(PinML mpins);                // Read AutoCalLoadBoard CalFactors for thru standard and each frequency

    void CalculateErrorTerms(PinML msrPins, RFRcvPathS msrPath1, RFRcvPathS msrPath2);    // Calculate the error term matrix

    void PlotFrequencyResponse(PinM msrPin, PinM msrPairedPin, UnsignedS numFreqs);          // Plot mag and phase frequency response
    
};
