// Copyright (C) LTX-Credence Corporation 2010
// All Rights Reserved
// Author: Michael Collins
// Date: Oct 29, 2019
// File: REDDRAGONVerifyScalarMeasureIFFreq.h
// Description: REDDRAGON DCV source file


#pragma once

#include "REDDRAGONBase.h"



class REDDRAGONVerifyScalarMeasureIFFreq : public REDDRAGONBase
{
    void GetCharParameters();        // Encapsulates getting all of the Characterization Parameters used in this task

    void GetTaskParameters();        // Encapsulates getting all of the Task Parameters used in this task

    void InitParams();               // Used to initialize Task data

    void TaskSetup();                // Hardware setup

    void DCVTaskExecute();          // Used to execute a Task

    void TaskCleanup(bool is_reset); // Cleanup hardware setup

    void UpdateCharParams();         // Used to update Char parameters

    RFCalPortFreqList *pCalList;      // assigned from cal object GetPortList method


    FloatS1D  GetFreqListIFFPath(int iffPath);
    void DumpIFFVerifyParm(structCalParameters IFFCalParm);
    void AddIFFCharParameters();
    void GetIFFCharParameters();
    void CheckTimeDomain();

    // Characterization Parameters
    IntS SelectedFreqRange;         // 0 = All Freq Ranges, 1 = <=MaxSourceFreq, 2 = 6GHz to 8GHz    
    BoolS UseExtSourceAbove6GHz;    // Cal like the tester had 6GHz Generator + Vaunix 
}; 



