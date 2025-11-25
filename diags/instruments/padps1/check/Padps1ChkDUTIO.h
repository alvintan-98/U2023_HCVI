// Copyright (C) LTX-Credence Corporation 2016
//               All Rights Reserved
// Author: Dennis Lia
// Date: July 21, 2014
// File: Padps1ChkDUTIO.h
// Description: Padps1ChkDUTIO DCV header file
//

#pragma once

#include "Padps1Base.h"


class Padps1ChkDUTIO : public Padps1Base
{
	protected:
    void InitParams(const utl_IPinML& pins);                  // Used to initialize Task data
   
    void TaskSetup(const utl_IPinML&);                   // Hardware setup
   
    DiagStatus RunTest(const utl_IPinML& ipins, int slotToRun);              // Used to run the test one slot at a time

    // DiagStatus Execute(const utl_IPinML& ipins);              // Used to execute a Task
   
    void TaskCleanup(const utl_IPinML& iPins);    // Cleanup hardware setup
    
    void UpdateCharParams(const utl_IPinML& iPins);            // Used to update Char parameters

     
};


class Padps1SmcDUTIO : public Padps1ChkDUTIO
{
    DiagStatus Execute(const utl_IPinML& ipins);              // Used to execute a Task under SMC+
};


class Padps1XDUTIO : public Padps1ChkDUTIO
{
    DiagStatus Execute(const utl_IPinML& ipins);              // Used to execute a Task under Envision
};
