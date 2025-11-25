// Copyright (C) Xcerra Corporation 2016
//               All Rights Reserved
// 
// Description: Padps1ChkCalRelay DCV header file
//

#pragma once

#include "Padps1Base.h"


class Padps1ChkCalRelay : public Padps1Base
{
    void InitParams(const utl_IPinML& pins);                  // Used to initialize Task data
   
    void TaskSetup(const utl_IPinML&);                   // Hardware setup
   
    DiagStatus Execute(const utl_IPinML& ipins);              // Used to execute a Task
   
    bool TestCalRelays(const utl_IPinML& ipins);

    void TaskCleanup(const utl_IPinML& iPins);    // Cleanup hardware setup
    
    void UpdateCharParams(const utl_IPinML& iPins);            // Used to update Char parameters

     
};
