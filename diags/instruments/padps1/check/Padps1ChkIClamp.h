// Copyright (C) LTX-Credence Corporation 2016
//               All Rights Reserved
// Author: Dennis Lia
// Date: July 21, 2014
// File: Padps1ChkIClamp.h
// Description: Padps1ChkIClamp DCV header file
//

#pragma once

#include "Padps1Base.h"


class Padps1ChkIClamp : public Padps1Base
{
    void InitParams(const utl_IPinML& pins);                  // Used to initialize Task data
   
    void TaskSetup(const utl_IPinML&);                   // Hardware setup
   
    DiagStatus Execute(const utl_IPinML& ipins);              // Used to execute a Task

    void runTest(const utl_IPinML& ipins);              // Used to execute a Task
   
    void TaskCleanup(const utl_IPinML& iPins);    // Cleanup hardware setup
    
    void UpdateCharParams(const utl_IPinML& iPins);            // Used to update Char parameters

     
};
