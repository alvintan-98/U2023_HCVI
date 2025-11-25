////////////////////////////////////////////////////////////////////////////////
// File:        thctl_DcvSync.cpp
//
// Detailed comments on DcvSync functions appear in the base class
// (DcvSync.cpp).  The comments in this file are mainly limited to pointing out
// implementation details, and differences from the generic behavior.
//
////////////////////////////////////////////////////////////////////////////////

#include <iostream>
#include <string.h>
#include <fstream>

#include "thctl_DcvSync.h"
#include "dev/UnisonErrors.h"
#include "Unison.h"
#include "system/diag/SYSTEMDiag.h"
#include "PhxXAdapterUtils.h"

#include "testerbus/manager/ThreadInfo.h"

#include "core/testerbus/manager/TesterBusIf.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "XDB/Phoenix/derived/registers/THCTL.h"

using namespace std;
using namespace LTXC;

// ************************************************************************

thctl_dcvsync::thctl_dcvsync()
{
	dcvSync_object_init();
}

// ************************************************************************

thctl_dcvsync::~thctl_dcvsync()
{
	// Nothing to do here.
}

// ************************************************************************
	
bool thctl_dcvsync::dcvSync_object_init()
{
	// The intent of this methond is it initialize member variables that
	// will be left constant for the life of the object.

  first_syncLine=0; // syncline 1
  last_syncLine=7;  // syncline 8

	return(true);
}

// ************************************************************************

bool thctl_dcvsync::syncBusInit(int slot)
{
  // The init is done in the syncBusCPUTrigger.

	return(true);
}

// ************************************************************************

bool thctl_dcvsync::syncBusMasterEnable(int tbusSlot, int evNum)
{
// verify that the sync line number is within range of the instrument
	if (!valid_SyncLine(evNum, "dcvsync::syncBusMasterEnable"))
		return(false);

	std::stringstream slotStr;
	slotStr<<"Slot"<<tbusSlot;
	Core::Resource slotRsrc(slotStr.str().c_str());

	std::stringstream hwEvName;
	hwEvName<<"=HwEv"<<evNum;
	Cosmos::PooledString _psTMsg1("Msg1");
	Cosmos::PooledString _psTHwDirect("HwDirect");
  tmpFolder.reset(new Core::EventFolder("DiagTempFolder"));

  //	Core::EventMessage &evMsg(tmpFolder->createMessage(_psTMsg1));
  Core::EventMessage &evMsgTmp(tmpFolder->createMessage(_psTMsg1));
  evMsg=&evMsgTmp;

  evMsg->addIntent(new Core::EventMessage::Intent(_psTHwDirect, slotRsrc, hwEvName.str().c_str()), true); //true=actor, false= generator.

	// All defined, have the folder allocate/validate the setup.
	tmpFolder->allocateEvents();
	Core::HWContext &hwc=tmpFolder->getThreadInfo().getHWContext();
	Core::HWContext::ResourcePusher pusher(hwc, slotRsrc);

	tmpFolder->registerFolder(hwc);	// Register/allocate event setup.

	return(true);
}

// ************************************************************************
bool thctl_dcvsync::syncBusMasterDisable(int tbusSlot, int evNum)
{
	// verify that the sync line number is within range of the instrument
	if (!valid_SyncLine(evNum, "dcvsync::syncBusMasterDisable"))
		return(false);

	Core::HWContext &hwc=tmpFolder->getThreadInfo().getHWContext();
	tmpFolder->releaseFolder(hwc); // Release if currently registered. New site list may trim setup.

	evMsg->clearIntent();

  bool mode = false; // SYN1 trigger from x-instrument is disabled
  bool enable = false; // disable XSYNCEN
  PhxXAdapterUtils::controlSync(tbusSlot, evNum, mode, enable); 

	return(true);
}

// ************************************************************************
bool thctl_dcvsync::syncBusSlaveEnable(int tbusSlot, int evNumRcv)
{
// verify that the sync line number is within range of the instrument
	if (!valid_SyncLine(evNumRcv, "dcvsync::syncBusSlaveEnable"))
		return(false);

	std::stringstream slotStr;
	slotStr<<"Slot"<<tbusSlot;
	Core::Resource slotRsrc(slotStr.str().c_str());

	std::stringstream hwEvNameRcv;
	hwEvNameRcv<<"=HwEv"<<evNumRcv;
	Cosmos::PooledString _psTMsg1("Msg1");
	Cosmos::PooledString _psTHwDirect("HwDirect");
  tmpFolderRcv.reset(new Core::EventFolder("DiagTempFolderRcv"));

  //	Core::EventMessage &evMsg(tmpFolder->createMessage(_psTMsg1));
  Core::EventMessage &evMsgTmpRcv(tmpFolderRcv->createMessage(_psTMsg1));
  evMsgRcv=&evMsgTmpRcv;

  evMsgRcv->addIntent(new Core::EventMessage::Intent(_psTHwDirect, slotRsrc, hwEvNameRcv.str().c_str()), false); //true=actor, false= generator.

	// All defined, have the folder allocate/validate the setup.
	tmpFolderRcv->allocateEvents();
	Core::HWContext &hwc=tmpFolderRcv->getThreadInfo().getHWContext();
	Core::HWContext::ResourcePusher pusher(hwc, slotRsrc);

	tmpFolderRcv->registerFolder(hwc);	// Register/allocate event setup.er(thctl_slot, RX_NO_CHECKER, false, event_switch);

  // Setup receiving line
  bool mode = false; // SYN1 trigger from x-instrument is enabled (TX) normal mode
  bool enable = true; // enable XSYNCEN
  PhxXAdapterUtils::controlSync(tbusSlot, evNumRcv, mode, enable); 

  // Setup driving line
  int evNum = (evNumRcv%2 == 0 ? evNumRcv+1 : evNumRcv-1); // Drive on adjacent line
  mode = true; // SYN1 trigger from x-instrument is enabled (TX) normal mode
  enable = true; // enable XSYNCEN
  PhxXAdapterUtils::controlSync(tbusSlot, evNum, mode, enable); 

	return(true);
}

// ************************************************************************
bool thctl_dcvsync::syncBusTriggerReset(int tbusSlot, int evNum)
{
	// verify that the sync line number is within range of the instrument
	if (!valid_SyncLine(evNum, "dcvsync::syncBusTriggerReset"))
		return(false);

	std::stringstream slotStr;
	slotStr<<"Slot"<<tbusSlot;
	Core::Resource slotRsrc(slotStr.str().c_str());

	Core::HWContext &hwc=tmpFolder->getThreadInfo().getHWContext();
	Core::HWContext::ResourcePusher pusher(hwc, slotRsrc);

	evMsg->clearHistory(hwc); // reset
	evMsgRcv->clearHistory(hwc); // reset

	return(true);
}

// ************************************************************************
bool thctl_dcvsync::syncBusCPUTrigger(int tbusSlot, int evNum)
{
	// verify that the sync line number is within range of the instrument
	if (!valid_SyncLine(evNum, "dcvsync::syncBusCPUTrigger"))
		return(false);

	std::stringstream slotStr;
	slotStr<<"Slot"<<tbusSlot;
	Core::Resource slotRsrc(slotStr.str().c_str());

	Core::HWContext &hwc=tmpFolder->getThreadInfo().getHWContext();
	Core::HWContext::ResourcePusher pusher(hwc, slotRsrc);

	evMsg->generateEvent(hwc); // Generate trigger.

	return(true);
}

// ************************************************************************
bool thctl_dcvsync::syncBusTriggerRead(int tbusSlot, int evNumRcv)
{
	// TODO: Integrate for DMDx version of syncBusTriggerRead 
	// verify that the sync line number is within range of the instrument
	if (!valid_SyncLine(evNumRcv, "dcvsync::syncBusCPUTrigger"))
		return(false);

	std::stringstream slotStr;
	slotStr<<"Slot"<<tbusSlot;
	Core::Resource slotRsrc(slotStr.str().c_str());

	Core::HWContext &hwc=tmpFolderRcv->getThreadInfo().getHWContext();
	Core::HWContext::ResourcePusher pusher(hwc, slotRsrc);

	return evMsgRcv->hasOccured(hwc); // Check trigger event
}

// ************************************************************************

bool thctl_dcvsync::valid_SyncLine(unsigned short sync_line, const char *calling_func)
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
