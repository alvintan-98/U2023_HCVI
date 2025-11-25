// Copyright (C) Excerra Corporation 2016
//               All Rights Reserved
//
// File: Padps1ChkParallelBus.h
// Description: Padps1ChkParallelBus DCV header file
//

#pragma once

#include "Padps1Base.h"


class Padps1ChkParallelBus : public Padps1Base
{
    void InitParams(const utl_IPinML& pins);                  // Used to initialize Task data
   
    void TaskSetup(const utl_IPinML&);                   // Hardware setup
   
    DiagStatus Execute(const utl_IPinML& ipins);              // Used to execute a Task
   
    void runTest(const utl_IPinML& ipins, int gangByNum);

    void makePinGroup(const utl_IPinML& ipins,
		      std::vector<utl_IPinML>& iPiMlVecBy,
		      int gangByNum);

    void setupSba(int sbaSlot, int sbaSlotPrev, bool closeRel);

    void setupCompensation(const utl_IPinML& ipins);

    void regDump(int slotNum, int chanNum, const PinM &masterPin);

    void TaskCleanup(const utl_IPinML& iPins);    // Cleanup hardware setup
    
    void UpdateCharParams(const utl_IPinML& iPins);            // Used to update Char parameters

     
};
