// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Jeff Muri, Dennis Lia, David Goddard
// Date: Aug 16, 2016
// File: REDDRAGONCalSwept2Port.h
// Description: REDDRAGON DCV source file
// 

#pragma once

#include "REDDRAGONBase.h"
#include "REDDRAGONCal2Port.h"

#include "UnisonDlog.h"
#include "support_lib/reddragon_support/idriver/RedDragonSupport.h"

#include <sys/time.h>
#include <set>
#include <utility>


class REDDRAGONCalSwept2Port : public Two_Port_Common//REDDRAGONBase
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


