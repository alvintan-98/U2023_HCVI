// Copyright (C) LTX-Credence Corporation 2016
//               All Rights Reserved
// Author: Dennis Lia
// Date: July 21, 2014
// File: Padps1VrfVClamps.h
// Description: Padps1VrfVClamps DCV header file
//

#pragma once

#include "Padps1Base.h"
#include "GNUplotSV.h" 


class Padps1VrfVClamps : public Padps1Base
{
    void InitParams(const utl_IPinML& pins);                  // Used to initialize Task data
   
    void TaskSetup(const utl_IPinML&);                   // Hardware VClamps
   
    DiagStatus Execute(const utl_IPinML& ipins);              // Used to execute a Task
   
    void TaskCleanup(const utl_IPinML& iPins);    // Cleanup hardware VClamps
    
    void UpdateCharParams(const utl_IPinML& iPins);            // Used to update Char parameters

     
};
