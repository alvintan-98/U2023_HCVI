// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Jeff Muri, Dennis Lia, David Goddard
// Date: Aug 16, 2016
// File: REDDRAGONCalVector2Port.h
// Description: REDDRAGON DCV source file
// 

#pragma once

#include "REDDRAGONBase.h"
#include "REDDRAGONCal2Port.h"
#include "UnisonDlog.h"

#include <sys/time.h>
#include <set>
#include <utility>

class REDDRAGONCalVector2Port : public Two_Port_Common //(contain all the multiS Stuff) REDDRAGONBase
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


