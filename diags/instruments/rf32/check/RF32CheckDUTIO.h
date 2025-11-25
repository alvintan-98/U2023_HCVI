// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Date: May 10, 2010
// File: RF32CheckDUTIO.h
// Description: RF32 DCV source file
// 


#ifndef RF32CHECKDUTIO_H
#define RF32CHECKDUTIO_H
#include "RF32Base.h"
#include "common/support/DiagCommonSupport.h"
          
    static  const unsigned int DutioMaxParameters =64;
    static  const unsigned int DutioMaxPoints =4000;
    static  const unsigned int  dutioPortNum[32] =     { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32 }; 
    static  const unsigned int  dutioPairportNum[32] = { 3, 4, 1, 2, 7, 8, 5, 6, 11, 12, 9, 10, 15, 16, 13, 14, 19, 20, 17, 18, 23, 24, 21, 22, 27, 28, 25, 26, 31, 32, 29, 30 }; 




    struct Struct_SaveDUTIOData
    {   StringS name;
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
    

class RF32CheckDUTIO : public RF32Base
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

#endif
 
