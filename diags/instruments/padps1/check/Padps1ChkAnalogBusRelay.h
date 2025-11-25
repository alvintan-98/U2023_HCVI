// Copyright (C) Xcerra Corporation 2016
//               All Rights Reserved
// 
// Description: Padps1ChkAnalogBusRelay DCV header file
//

#pragma once

#include "Padps1Base.h"


class Padps1ChkAnalogBusRelay : public Padps1Base
{
    void InitParams(const utl_IPinML& pins);                  // Used to initialize Task data
   
    void TaskSetup(const utl_IPinML&);                   // Hardware setup
   
    DiagStatus Execute(const utl_IPinML& ipins);              // Used to execute a Task
   
    bool TestAnalogBus_1_3_Relays(const utl_IPinML& ipins);

    bool TestAnalogBus_2_4_Relays(const utl_IPinML& ipins);

    void TaskCleanup(const utl_IPinML& iPins);    // Cleanup hardware setup
    
    void UpdateCharParams(const utl_IPinML& iPins);            // Used to update Char parameters

     
};
