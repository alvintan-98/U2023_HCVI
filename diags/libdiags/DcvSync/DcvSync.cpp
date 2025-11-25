////////////////////////////////////////////////////////////////////////////////
// File:        /vobs/diags/common/DcvSync/DcvSync.cpp
//
// Generic DcvSync base class.
//
////////////////////////////////////////////////////////////////////////////////
//
// Notes for class DcvSync:
//
// * Comments for DcvSync member functions belong in this file, only.
//   All other comments or documentation should refer to this file
//   to avoid copy/paste inconsistencies.
//
// * Most of the base class functions are empty;
//   the code is implemented in the tester-specific derived classes,
//   sba_dvcsync, thctl_dcvsync
//
// * Slot numbers
//   All DcvSync methods are designed to accept the instrument slot.
//   They will convert the instrument_slot internally to the SBA or Thctl slot
//   which serves that instrument, as appropriate for the system's type
//
////////////////////////////////////////////////////////////////////////////////

#include <iostream>

#include "DcvSync.h"

using namespace std;

// **********************************************************************
DcvSync			*g_sync;		// pointer to sync object

// ************************************************************************
DcvSync::DcvSync()
{

}
// ************************************************************************

DcvSync::~DcvSync()
{
	// There's nothing to do here either.
}

bool DcvSync::syncBusInit(int slot)
{
	cout << "Error: DcvSync::syncBusInit() must be implemented in derived class!" << endl;
	return(false);
}
	
// ************************************************************************
bool DcvSync::syncBusMasterEnable(int slot, int sync_line)
{
	cout << "Error: DcvSync::syncBusMasterEnable() must be implemented in derived class!" << endl;
	return(false);
}
	
// ************************************************************************
bool DcvSync::syncBusMasterDisable(int slot, int sync_line)
{
	cout << "Error: DcvSync::syncBusMasterEnable() must be implemented in derived class!" << endl;
	return(false);
}
	
// ************************************************************************
bool DcvSync::syncBusSlaveEnable(int slot, int sync_line)
{
	cout << "Error: DcvSync::syncBusSlaveEnable() must be implemented in derived class!" << endl;
	return(false);
}

// ************************************************************************
bool DcvSync::syncBusTriggerReset(int slot, int sync_line)
{
	cout << "Error: DcvSync::SyncBusTriggerReset() must be implemented in derived class!" << endl;
	return(false);
}

// ************************************************************************
bool DcvSync::syncBusCPUTrigger(int slot, int sync_line)
{
	cout << "Error: DcvSync::SyncBusCPUTrigger() must be implemented in derived class!" << endl;
	return(false);
}

// ************************************************************************
bool DcvSync::syncBusTriggerRead(int slot, int sync_line)
{
	cout << "Error: DcvSync::SyncBusTriggerRead() must be implemented in derived class!" << endl;
	return(false);
}

// ************************************************************************
		
