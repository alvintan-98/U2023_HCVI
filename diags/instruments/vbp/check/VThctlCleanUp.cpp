//*************************************************************************************
//*                                                           
//*          Confidential and Proprietary.  Copyright 2016 by LTXC,
//*                         Milpitas, California.                 
//*  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States.
//*                         All Rights Reserved.                                 
//*                                                                              
//*    LTXC reserves all rights, title and interest with respect to copying,      
//*    modification or the distribution of such software programs and associated 
//*    documentation.                                                            
//*                                                                              
//*************************************************************************************
//*
//* Module:  VThctlCleanUp.cpp
//*
//* Purpose: CleanUp routine.
//*
//* History:
//*          03/08/2016 - Created.
//*
//*************************************************************************************

#include "VThctlCleanUp.h"
#include "system/diag/SYSTEMDiag.h"
#include "TestIDRegistry.h"			// for localRegistry[]
#include "DCVDatalog/diagSummary.hxx"                           // for DiagSummaryReport

#include "cosmos/cap/area/CapArea.h"
#define FIRST_VTREF_SLOT     31
#define SECOND_VTREF_SLOT     63

using namespace DCV;
using namespace UTL; // For Unison data type
using namespace LTXC;

//***************************************************************************************
//* The test will reset DC subsystems and inter-IMA event bus
//***************************************************************************************
void 
ThCleanUpTask::DCVTaskExecute()
{
	bool		th0				= false;
	bool		th1				= false;
	int slotIma0=0, slotIma1=0, slotIma=-1;

	//Get all pins that match the Hardware Type Attribute in Task Description
	const utl_IPinML taskConfiguredIPinML = GetTaskConfiguredPins();

	SetSlotsToTest(taskConfiguredIPinML);  //Get slots to test from input pins.

	for (int thctl_slot = 0; thctl_slot < MAX_PHX_SLOTS; thctl_slot++)
	{
		if (!TestSlot(thctl_slot)) continue;

 		if (thctl_slot == FIRST_VTREF_SLOT )//slot 31 is the VTREF
		{
			th0 = true;
			slotIma0=thctl_slot;
		}
		else if (  thctl_slot == SECOND_VTREF_SLOT)//slot 63 is the VTREF
		{
			th1 = true;
			slotIma1=thctl_slot;
		}
		else if ((thctl_slot == FIRST_THCTL_SLOT) || (thctl_slot == 0) || (thctl_slot == SECOND_THCTL_SLOT) || (thctl_slot == 32)) //slot 0,32 is the SDU3
		  {
		    slotIma = thctl_slot;
		  }

	}

	m_dlog->useRegistry(localRegistry);
	m_dlog->DLogTestTitle("Clean Up Test");

     if (th0)
      {
        UTL_SYSTEMDIAG::InitDCSubSystem(FIRST_VTREF_SLOT);
        UTL_SYSTEMDIAG::UseActualCalValues(FIRST_VTREF_SLOT);
        m_dlog->DLogPassMessage(slotIma0, 0, 0, "DC subsystem is reset.", "");
      }

     else if (th1)
      {
        UTL_SYSTEMDIAG::InitDCSubSystem(SECOND_VTREF_SLOT);
        UTL_SYSTEMDIAG::UseActualCalValues(SECOND_VTREF_SLOT);
        m_dlog->DLogPassMessage(slotIma1, 0, 0, "DC subsystem is reset.", "");
      }
     else if(slotIma >= 0)
       {
        m_dlog->DLogPassMessage(slotIma, 0, 0, "Clean", "");
       }
       

} // end ThCleanUpTask::DCVTaskExecute()
