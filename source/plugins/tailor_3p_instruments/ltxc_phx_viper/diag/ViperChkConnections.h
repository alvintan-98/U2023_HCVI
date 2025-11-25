// Copyright (C) LTX-Credence Corporation 2016
//               All Rights Reserved
// Author: Dennis Lia
// Date: Mar 2 2016
// File: ViperChkConnections.h
// Description: ViperChkConnections DCV header file
//

#pragma once

#include "ViperBase.h"

#define VIPER_CONNECT_NUM_TESTS 135
#define VIPER_CONNECT_ARRAY_SIZE 200

class ViperChkConnections : public ViperBase
{
    void InitParams(const utl_IPinML& ipins);           // Used to initialize Task data
   
    void TaskSetup(const utl_IPinML& ipins);            // Hardware setup
   
    LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& ipins);        // Used to execute a Task
   
    void TaskCleanup(const utl_IPinML& ipins);          // Cleanup hardware setup
        
    void UpdateCharParams(const utl_IPinML& ipins);     // Used to update Char parameters

    bool Check( int index, utl_PinSRec& ipinIter );

    struct CheckArgs
    {
           double txInVp;     // Vpeak
           double txCarHz;     // Hz
           double txIGn;       // 0 to 1.0
           double txQGn;       // 0 to 1.0
           int txIfAIdx;       // 0 to 16 (1.25 dB steps)
           int txIfQIdx;       // 0 to 5 (800 to 1200 MhHz in 200MHz steps)
           int txSIdx;         // 0 to 3 (switches controlled by binary bits)
           double rxCarHz;     // Hz
           int rxIfAIdx;       // 0 to 16 (1.25 dB steps) 
           int rxIfQIdx;       // 0 to 5 (800 to 1200 MhHz in 200MHz steps)
           int rxBbHIdx;       // 0 to 3 (200, 300,500,1400 MHz)
           int rxBbLIdx;       // 0 to 2 (30, 300, 1500 KHz)
           int rxBbShort;      // 0= open, 1=grounded
           int rxCsAIdx;        // 0 to 5 ( 1 dB per step )
           int rxFnAIdx;        // 0 to 5 ( 1 dB per step ) 
           int rxSIdx;         // 0 to 3 (switches controlled by binary bits)
           double rxWaitSec;   // seconds
           int testMode;       // 0=default
           double rxOutVp;
           double rxExpVal;
           double rxExpLo;
           double rxExpHi;
           char txRxIDTitle[100]; 
    }; 
    CheckArgs CheckArgsArrayInternal[VIPER_CONNECT_ARRAY_SIZE];
    CheckArgs CheckArgsArrayExternal[VIPER_CONNECT_ARRAY_SIZE];

    int CP_SpecIndexFrom;
    int CP_SpecIndexTo;
    bool CP_PowerSensorTests_Only;
    bool CP_DevelopUsingInternalTable;


    int Spec_N;
       
    //CheckArgsType checkArray[1000];


};
