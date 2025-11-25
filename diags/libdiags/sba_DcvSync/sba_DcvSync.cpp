////////////////////////////////////////////////////////////////////////////////
// File:        sba_DcvSync.cpp
//
// Detailed comments on DcvSync functions appear in the base class
// (DcvSync.cpp).  The comments in this file are mainly limited to pointing out
// implementation details, and differences from the generic behavior.
//
////////////////////////////////////////////////////////////////////////////////

#include <iostream>
#include <string.h>
#include <fstream>

#include "sba_DcvSync.h"
#include "InitTester.h"             // For GetIDriverPointer()
#include "TesterApi.h"              // for StiTesterApi
#include "dev/UnisonErrors.h"
#include "Unison.h"

using namespace std;

#define NUMBER_SYNCBUS_LINES 10
SYNCBUS_LINE sync_line[NUMBER_SYNCBUS_LINES] =
  {
    SYNCBUS_LINE_1,  //=0
    SYNCBUS_LINE_2,
    SYNCBUS_LINE_3,
    SYNCBUS_LINE_4,
    SYNCBUS_LINE_5,
    SYNCBUS_LINE_6,
    SYNCBUS_LINE_7,
    SYNCBUS_LINE_8,
    SYNCBUS_LINE_DISABLED,
    NUM_SYNCBUS_LINES
  };


// ************************************************************************

sba_dcvsync::sba_dcvsync()
{
	dcvSync_object_init();
}

// ************************************************************************

sba_dcvsync::~sba_dcvsync()
{
	// Nothing to do here.
}

// ************************************************************************
	
bool sba_dcvsync::dcvSync_object_init()
{
	// The intent of this methond is it initialize member variables that
	// will be left constant for the life of the object.

  first_syncLine=0;
  last_syncLine=NUMBER_SYNCBUS_LINES-1;

	// Let's instantiate the sba object here.
	StiSba *sba = (StiSba*) GetIDriverPointer(TH_SLOT_SBA);
	if ((sba != NULL) && (sba->IsSba(1)))	// Ssba should be in slot 1
	{
		sba_ptr = sba;
	}
	else
	{
		sba_ptr = NULL;
	}


	return(true);
}

// ************************************************************************

bool sba_dcvsync::syncBusInit(int slot)
{
	// initialize the Sba SyncBus
	int sbaSlot = SbaSlotForCageSlot(slot);
 
   if (sba_ptr == NULL) return(false);
   STISTATUS status = ((StiSba*)sba_ptr)->SyncBusInit(sbaSlot);

	return(status == STISTATUS_OK ? true : false);
}

// ************************************************************************

bool sba_dcvsync::syncBusMasterEnable(int slot, int line)
{
	// verify that the sync line number is within range of the instrument
	if (!valid_SyncLine(line, "dcvsync::syncBusMasterEnable"))
		return(false);

	// initialize the Sba SyncBus
	int sbaSlot = SbaSlotForCageSlot(slot);
 
   if (sba_ptr == NULL) return(false);
   STISTATUS status = ((StiSba*)sba_ptr)->SyncBusMasterEnable(sbaSlot,sync_line[line]);

	return(status == STISTATUS_OK ? true : false);
}

// ************************************************************************
bool sba_dcvsync::syncBusMasterDisable(int slot, int line)
{

	// verify that the sync line number is within range of the instrument
	if (!valid_SyncLine(line, "dcvsync::syncBusMasterDisable"))
		return(false);

	// initialize the Sba SyncBus
	int sbaSlot = SbaSlotForCageSlot(slot);
 
   if (sba_ptr == NULL) return(false);
   STISTATUS status = ((StiSba*)sba_ptr)->SyncBusMasterDisable(sbaSlot,sync_line[line]);


	return(status == STISTATUS_OK ? true : false);
}

// ************************************************************************
bool sba_dcvsync::syncBusSlaveEnable(int slot, int line)
{
	// verify that the sync line number is within range of the instrument
	if (!valid_SyncLine(line, "dcvsync::syncBusSlaveEnable"))
		return(false);

	// initialize the Sba SyncBus
	int sbaSlot = SbaSlotForCageSlot(slot);
 
	if (sba_ptr == NULL) return(false);
	STISTATUS status = ((StiSba*)sba_ptr)->SyncBusSlaveEnable(sbaSlot,sync_line[line]);
	STISTATUS status2 = ((StiSba*)sba_ptr)->SsbiSysSyncBusSlaveEnable(sbaSlot,sync_line[line]);
	STISTATUS status3 = ((StiSba*)sba_ptr)->SysSyncBusMasterEnable(sbaSlot,sync_line[line],sync_line[line]);

	return((status == status2) == (status3 == STISTATUS_OK) ? true : false);
}

// ************************************************************************
bool sba_dcvsync::syncBusTriggerReset(int slot, int line)
{
	// verify that the sync line number is within range of the instrument
	if (!valid_SyncLine(line, "dcvsync::syncBusCPUTrigger"))
		return(false);

	// initialize the Sba SyncBus
	int sbaSlot = SbaSlotForCageSlot(slot);
 
	if (sba_ptr == NULL) return(false);
	bool status = ((StiSba*)sba_ptr)->ResetSyncBusTriggerDetect(sbaSlot,sync_line[line]);

	return(status);
}

// ************************************************************************
bool sba_dcvsync::syncBusCPUTrigger(int slot, int line)
{
	// verify that the sync line number is within range of the instrument
	if (!valid_SyncLine(line, "dcvsync::syncBusCPUTrigger"))
		return(false);

	// initialize the Sba SyncBus
	int sbaSlot = SbaSlotForCageSlot(slot);
 
	if (sba_ptr == NULL) return(false);
	STISTATUS status = ((StiSba*)sba_ptr)->SyncBusCPUTrigger(sbaSlot,sync_line[line]);

	return(status == STISTATUS_OK ? true : false);
}

// ************************************************************************
bool sba_dcvsync::syncBusTriggerRead(int slot, int line)
{
	// verify that the sync line number is within range of the instrument
	if (!valid_SyncLine(line, "dcvsync::syncBusCPUTrigger"))
		return(false);

	// initialize the Sba SyncBus
	int sbaSlot = SbaSlotForCageSlot(slot);
 
	if (sba_ptr == NULL) return(false);
	bool status = ((StiSba*)sba_ptr)->IsSyncBusTriggered(sbaSlot,sync_line[line]);

	return(status);
}

// ************************************************************************

bool sba_dcvsync::valid_SyncLine(unsigned short sync_line, const char *calling_func)
{
	// The intent of this method is to verify that the syncLine number
	// is valid.  There is only 8 sync lines.

	if ((sync_line < first_syncLine) || (sync_line > last_syncLine))
	{
		if (calling_func != NULL)
		{
         UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "sba_dcvsync:  invalid syncLine number", NO_SITES, StringS(calling_func), __FILE__, __LINE__);
		}
		return(false);
	}
	else
		return(true);
}

// ************************************************************************
