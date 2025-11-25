// Copyright (C) LTX-Credence Corporation 2016
//               All Rights Reserved
// Author: Dennis Lia
// Date: Mar 2 2016
// File: ViperChkSetup.h
// Description: ViperChkSetup DCV header file
//

#pragma once

#include "ViperBase.h"


class ViperChkSetup : public ViperBase
{
    void InitParams(const utl_IPinML& ipins);           // Used to initialize Task data
   
    void TaskSetup(const utl_IPinML& ipins);            // Hardware setup
   
    LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& ipins);        // Used to execute a Task
   
    void TaskCleanup(const utl_IPinML& ipins);          // Cleanup hardware setup
        
    void UpdateCharParams(const utl_IPinML& ipins);     // Used to update Char parameters

    // Char Params
    bool CP_ViperTrace;
    bool CP_ExpandedDatalog;
    int CP_Slot;
    int CP_Channel;
};
