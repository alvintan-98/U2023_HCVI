////////////////////////////////////////////////////////////////////////////////
// File:        x_DcvMeter.cpp
//
// Detailed comments on DcvMeter functions appear in the base class
// (DcvMeter.cpp).  The comments in this file are mainly limited to pointing
// out implementation details, and differences from the generic behavior.
//
////////////////////////////////////////////////////////////////////////////////

#include <iostream>
#include <string.h>
#include <fstream>

#include "InitTester.h"             // For GetIDriverPointer()
#include "TesterApi.h"              // for StiTesterApi

#include "UTLDmmSupport.h"
#include "config/rack_hp34401/DMMGlobals.h"

using namespace LTXC;
using namespace std;
using namespace UTL;
#include "x_DcvMeter.h"

#ifdef    WIN32
#define snprintf sprintf_s
#endif /* WIN32 */


// ************************************************************************
x_DcvMeter::x_DcvMeter()
{
	// On Xseries there could be a second 3458 meter that needs to be initialized. 
	// This meter is used for Dctm. If it is there then initialize it.
	// The system meter has been initialized in the base class constructor DcvMeter().
	// Check if there is a second meter that is 3458 and initialize it.
	Core::Resource systemDmm(SYSTEM_METER_NAME), allDmm3458("DMM3458A");
	if ( allDmm3458.any() && (!allDmm3458.fullyContains(systemDmm))){ //if the 3458 is not the main meter
		UTL_DRIVER_MANAGER *drvMgr = UTL_DRIVER_MANAGER::GetDriverManager();
		utl_PinSRec const &pinsrec(utl_PinSRec::Lookup(allDmm3458.getFirstResourceItem()));
		PinML dmm3458pins(UTL_GetPinMFromPgid(pinsrec.GetPgid()));
		drvMgr->GetDriver("dmm")->GetPropertyManager()->WriteProperty(DMM_PR_INITIALIZE, dmm3458pins, 0);
	}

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
}   
// ************************************************************************

x_DcvMeter::~x_DcvMeter()
{
	// There's nothing to do here.
}

// ************************************************************************
// ************************************************************************
// ************************************************************************

// ************************************************************************
// ************************************************************************
// ************************************************************************
// ************************************************************************
// ************************************************************************
// ************************************************************************
bool x_DcvMeter::ConnectDVMCurrent(int slot)
{
   //cout << "x_DcvMeter::ConnectDVMCurrent: not yet implemented." << endl;
   //return(false);
   if (sba_ptr == NULL) return(false);
   ((StiSba*)sba_ptr)->ConnectDVMCurrent(slot);
   return(true); 
    
   
}

//connect LO and HI FORCE_CAL 
// if SSBA CONNECT LO and HI FORCE DVM
// else connect VMEADURE DVM
bool x_DcvMeter::ConnectDVMVoltage(int slot)
{
   if (sba_ptr == NULL) return(false);
   ((StiSba*)sba_ptr)->ConnectDVMVoltage(slot);
   return(true);
}

//connect LO and HI FORCE_CAL 
// if SSBA CONNECT LO and HI FORCE DVM
// else connect VMEADURE DVM
bool x_DcvMeter::ConnectDVMVoltage(int slot, bool viaRelay)
{
   return( ConnectDVMVoltage(slot) );
}

bool x_DcvMeter::ConnectDVMResistance(int slot, bool fourWire)
{
   cout << "x_DcvMeter::ConnectDVMResistance: not yet implemented." << endl;
   return(false);
}

// for all 4 cages.
//Disconnect LO and HI FORCE_CAL 
// if SSBA Disconnect LO and HI FORCE DVM and Imeas DVM
// else disconnect VMEADURE DVM and IMEADURE DVM
bool x_DcvMeter::DisconnectDVM(int slot)
{
   if (sba_ptr == NULL) return(false);
   ((StiSba*)sba_ptr)->DisconnectDVM();
   return(true);
}
