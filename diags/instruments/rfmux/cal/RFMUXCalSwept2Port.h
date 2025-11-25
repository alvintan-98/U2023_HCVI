// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: M. Collins.
// Date: July 20 2023
// File: RFMUXCalSwept1Port.cpp
// Description: RFMux DCV source file
// 

#pragma once

#include "RFMUXBase.h"
#include "RFMUXCal2Port.h"

#include "UnisonDlog.h"
#include "support_lib/reddragon_support/idriver/RedDragonSupport.h"

#include <sys/time.h>
#include <set>
#include <utility>


class RFMUXCalSwept2Port : public Two_Port_Common//RFMUXBase
{
    bool isSwept = true;  
    
    void InitParams();                  // Used to initialize Task data
    
    void TaskSetup();                   // Hardware setup
    
    void DCVTaskExecute();              // Used to execute a Task
    
    void TaskCleanup(bool is_reset);    // Cleanup hardware setup
     
    void UpdateCharParams();            // Used to update Char parameters

    void GetCharParameters();		    // Encapsulates getting all of the Characterization Parameters used in this task

    void ReadAutoCalLoadBoardCalFactors(PinML mpins);                // Read AutoCalLoadBoard CalFactors for thru standard and each frequency
    
    void SaveS2p(PinML msrPin, PinML msrPairedPin, int msrRange, int standard);

    void CalculateErrorTerms(PinML msrPins, RFRcvPathS msrPath1, RFRcvPathS msrPath2);    // Calculate the error term matrix

    void PlotFrequencyResponse(PinM msrPin, PinM msrPairedPin, UnsignedS numFreqs);          // Plot mag and phase frequency response

};


