//*************************************************************************************
//*                                                           
//*          Confidential and Proprietary.  Copyright 2010 by LTXC,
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
//* Module:  ThctlCleanUp.cpp
//*
//* Purpose: CleanUp routine.
//*
//* History:
//*          06/26/2012 - Created.
//*
//*************************************************************************************

#include "ThctlCleanUp.h"
#include "system/diag/SYSTEMDiag.h"
#include "TestIDRegistry.h"			// for localRegistry[]

#include "cosmos/cap/area/CapArea.h"

using namespace DCV;
using namespace UTL; // For Unison data type
using namespace LTXC;

//***************************************************************************************
//* The test will reset DC subsystems and inter-IMA event bus
//***************************************************************************************
void 
ThCleanUpTask::DCVTaskExecute()
{
	int			count			= 0;
	bool		th0				= false;
	bool		th1				= false;

	//Get all pins that match the Hardware Type Attribute in Task Description
	const utl_IPinML taskConfiguredIPinML = GetTaskConfiguredPins();

	SetSlotsToTest(taskConfiguredIPinML);  //Get slots to test from input pins.

	for (int thctl_slot = 0; thctl_slot < MAX_PHX_SLOTS; thctl_slot++)
	{
		if (!TestSlot(thctl_slot)) continue;

		if (thctl_slot == FIRST_THCTL_SLOT)
		{
			th0 = true;
			count++;
		}
		else if (thctl_slot == SECOND_THCTL_SLOT)
		{
			th1 = true;
			count++;
		}
	}

	m_dlog->useRegistry(localRegistry);
	m_dlog->DLogTestTitle("THCTL Clean Up Test");

	// Reset the links betweeen IMA cages
	Cosmos::CapArea::Pointer cmiArea(Cosmos::CapArea::rootArea(""));
	cmiArea->setS("CAP.Config.Reset", "SystemInitialize");
	m_dlog->DLogPassMessage((th0) ? FIRST_THCTL_SLOT : SECOND_THCTL_SLOT, 0, 0, "InterIma event bus link is reset.", "");

	if (th0)
	{
   		UTL_SYSTEMDIAG::InitDCSubSystem(FIRST_THCTL_SLOT);
   		UTL_SYSTEMDIAG::UseActualCalValues(FIRST_THCTL_SLOT);
	    m_dlog->DLogPassMessage(FIRST_THCTL_SLOT, 0, 0, "DC subsystem is reset.", "");
	}
	if (th1)
	{
   		UTL_SYSTEMDIAG::InitDCSubSystem(SECOND_THCTL_SLOT);
   		UTL_SYSTEMDIAG::UseActualCalValues(SECOND_THCTL_SLOT);
	    m_dlog->DLogPassMessage(SECOND_THCTL_SLOT, 0, 0, "DC subsystem is reset.", "");
	}

} // end ThCleanUpTask::DCVTaskExecute()
