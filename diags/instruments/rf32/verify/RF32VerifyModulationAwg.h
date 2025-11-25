// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Date: May 10, 2010
// File: RF32VerifyModulationAwg.h
// Description: RF32 DCV source file
// 


#ifndef RF32VERIFYMODULATIONAWG_H
#define RF32VERIFYMODULATIONAWG_H

#include "RF32Base.h"



#include "RF32VerifyTestIDRegistry.h"      // for localRegistry[]

static const IntS ports[32] =       { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32};
static const IntS pairports[32] =   { 3, 4, 1, 2, 7, 8, 5, 6, 11, 12, 9, 10, 15, 16, 13, 14, 19, 20, 17, 18, 23, 24, 21, 22, 27, 28, 25, 26, 31, 32, 29, 30};

static BoolS bPlotResult = false;




class RF32VerifyModulationAwg : public RF32Base
{

    void InitParams();               // Used to initialize Task data
    
    void TaskSetup();                // Hardware setup
    
    void DCVTaskExecute();        // Used to execute a Task
    
    void TaskCleanup(bool is_reset); // Cleanup hardware setup
     
    void UpdateCharParams();         // Used to update Char parameters


    void PlotFreqDomainData (const double PlotDataArray[],unsigned int arraySize,StringS filename="AWGFilename",StringS commentString = "");
    int CalculateBin(int    NumSamples,	double  Fs,double *Ftone);	// numofsamples ,Sampling frequency (in kHz),inout) desired tone frequency);
    void RF32_AwgVerify();
     
};

#endif

