// Copyright (C) LTX-Credence Corporation 2010
// All Rights Reserved
// Author: Michael Collins
// Date: Oct 29, 2019
// File: REDDRAGONVerifyScalarMeasureIFFreq.h
// Description: REDDRAGON DCV source file


#pragma once

#include "REDDRAGONBase.h"



class REDDRAGONVerifyScalarMeasureHarmonic : public REDDRAGONBase
{
    void GetCharParameters();        // Encapsulates getting all of the Characterization Parameters used in this task

    void GetTaskParameters();        // Encapsulates getting all of the Task Parameters used in this task

    void InitParams();               // Used to initialize Task data

    void TaskSetup();                // Hardware setup

    void DCVTaskExecute();          // Used to execute a Task

    void TaskCleanup(bool is_reset); // Cleanup hardware setup

    void UpdateCharParams();         // Used to update Char parameters

    void AddCharParameters();

    RFCalPortFreqList *pCalList;      // assigned from cal object GetPortList method
}; 



