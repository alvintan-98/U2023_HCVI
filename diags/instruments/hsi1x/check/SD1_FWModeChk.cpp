//////////////////////////////////////////////////////////////////////////////////////
//                                                                                  //
//    Confidential and Proprietary.                                                 //
//    Copyright 2022 by Cohu, Milpitas, California.                                 //
//                                                                                  //
//    Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                                                                                  //
//    Cohu reserves all rights, title and interest with respect to copying,         //
//    modification or the distribution of such software programs and associated     //
//    documentation.                                                                //
//                                                                                  //
//////////////////////////////////////////////////////////////////////////////////////
//
// Module: SD1_FWModeChk.cpp
// Description:
//   Implementation of check that displays the board ID and module ID.
//   NOTE: Does not test against any limits.
//
//////////////////////////////////////////////////////////////////////////////////////

#include "SD1_FWModeChk.h"
#include "cstdio"
#include "UTLProperty.h"
#include "SD1_Check_TestID_Registry.h"
#include "UDSDiagSupport.h"

#include "genericDlog.h"                             // for GenericDlog

#include "testerbus/manager/TesterBusIf.h"           // for getThreadInfo()
#include "testerbus/manager/ThreadInfo.h"            // for getHWContext()
#include "core/testerbus/manager/InstrumentTable.h"  // for InstrumentTable
#include "instrument_generic/generic/Instrument.h"   // for LTXC::Core::Resource
#include "support_lib/helios_sv3/manageHwRuntime.h"  // set firmware version
#include "dev/PinGroupFilter.h"


using namespace LTXC;
using namespace LTXC::Core;
using namespace DCVAPI; // for PinGroupFilter
using namespace DCV;

LTXC::DCVAPI::DiagStatus SD1_FWModeChk::Execute(const utl_IPinML &iPins)
{
	DCV::GenericDlog::useRegistry(SD1_ck_Registry);
	DCV::GenericDlog::DLogTestTitle("Set Firmware Mode");
	Helios::RuntimeManager &rMngr(Helios::RuntimeManager::Reference());

	//Check and set the firmware
	bool isTxOnly = false;
	Helios::SV3DType firmwareMode = Helios::TX32RX24Type; //TXRX is thedefault mode
	DiagSupportLib::GetTaskParameter("FirmwareTxOnly", isTxOnly, false);

	if (isTxOnly)
		firmwareMode = Helios::TX32Type;

	std::cout << "Setting the Firmware mode to: " << (isTxOnly ? "TX Only" : "TXRX") << std::endl;

	PinGroupFilter filtGrpBy1(iPins, 1);

	SlotIPinMLMap slotPinsGrpBySlotMap(filtGrpBy1.SlotPinMLGroupMap());

	// Iterate over slots
	for (SlotIPinMLMap::iterator slotItr = slotPinsGrpBySlotMap.begin(); slotItr!= slotPinsGrpBySlotMap.end(); ++slotItr) {
		utl_IPinML iPinsPerSlot = ((*slotItr).second); // this contains all the pins for this slot
		int const slot((*iPinsPerSlot.Begin()).GetBoardSlot());

		bool status(true);
		status = rMngr.setSV3dType(iPinsPerSlot, firmwareMode);
		status &= rMngr.dumpSV3dType(iPinsPerSlot);

		if(status){
			DCV::GenericDlog::DLogPassMessage(slot, TR_NO_INT, 0, "FW mode pass","");
		}else{
			DCV::GenericDlog::DLogFailMessage(slot, TR_NO_INT, 0, "FW mode fail","");//failing slot not returned
		}
	}

	std::cout << std::endl;
	return DCVAPI::DIAGSTATUS_DONE;
};
