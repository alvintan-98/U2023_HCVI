// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Date: Aug 16, 2016
// File: REDDRAGONCheckDUTIO.h
// Description: REDDRAGON DCV source file
// 


#pragma once

#include "REDDRAGONBase.h"
#include "/vobs/diags/common/support/DiagCommonSupport.h"

         
static  const unsigned int DutioMaxParameters = 64;
static  const unsigned int DutioMaxPoints = 4000;

struct Struct_SaveDUTIOData
{StringS name;
    StringS path;
    StringS fileName;
    double  X_Data[DutioMaxPoints];
    StringS X_DataLabel;
    double  Y_Data[DutioMaxPoints][DutioMaxParameters];
    StringS Y_DataLabels[DutioMaxParameters];
    int X_Data_Size;
    int Y_Data_Size;
    int BaseTestId;
};

static Struct_SaveDUTIOData DUTIO_Data; 
    

class REDDRAGONCheckDUTIO : public REDDRAGONBase
{
    BoolS       DlogBool;
    BoolS UseLBPowerMeter;
    BoolS bExtendedFrequency;
    void InitParams();               // Used to initialize Task data
    void TaskSetup();                // Hardware setup
    void DCVTaskExecute();   // Used to execute a Task
    void TaskCleanup(bool is_reset); // Cleanup hardware setup
    void UpdateCharParams();         // Used to update Char parameter
    void DUTIO();     // Check CPLD Test register
    void PlotDUTData(Struct_SaveDUTIOData *SaveData_ptr);

};

 
