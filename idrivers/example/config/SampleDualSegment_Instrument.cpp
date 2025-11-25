/*******************************************************************\
* (c) Copyright 2011-2012, LTX-Credence Corporation                *
*   This Example Driver Reference Code includes Confidential,      *
*   Proprietary Information and is a trade secret of LTX-Credence. *
*   LTX-Credence grants you a license to modify, copy, and use the *
*   code for your internal purposes only.  All other use,          *
*   exploitation, disclosure, and/or reproduction is prohibited    *
*   unless authorized in writing by an officer of LTX-Credence.    *
*   All Rights Reserved.                                           *
*   LTX-Credence Corporation provides no warranty and assumes no   *
*   liability for any defects that may be included in this code,   *
*   your use of the code, or the results of your use of this code, *
*   either direct or indirect.  In no event will LTX-Credence be   *
*   liable to you for any loss, claim, or damages arising out of   *
*   or relating in any way to your use of the code.                *
\*******************************************************************/
#include "SampleDualSegment_Instrument.h" // 1st include to assure can compile standalone.
#include "config/infrastructures/PhxInfrastruc/databus/CpiDcSyncControl.h"
#include "config/infrastructures/PhxInfrastruc/databus/InstrumentFactory.h"
#include "config/infrastructures/PhxInfrastruc/eventbus/CpiBasicUserEvAction.h"
#include "config/infrastructures/PhxInfrastruc/globals/PhxResourceHelper.h"
#include "SampleBoardCalData.h"

#include <sstream>

// Top-level instrument for our type is only place 
//  which should include with INSTALL_REGTABLE set.
#define INSTALL_REGTABLE 1
#include "SampleFpgaRegDefinition.h"
#undef INSTALL_REGTABLE

using namespace VENDORX; // For our code development.
using DMDX_INSTR_ABC::SampleDualSeg;

//----------------------
// **** Please strip code to needed setup to eliminate ifdef SegXUsed
#define Seg1Used 1
#define Seg2Used 1
//----------------------

namespace {
	const std::string UTL_Example48_HWTYPE_Name = "EXP48";
	LTXC::Phoenix::InstrumentFactory<SampleDualSeg> SampleDualSeg_FacA("LTXC_PHX_EXAMPLE48XX");  // Needed for simulation.
	LTXC::Phoenix::InstrumentFactory<SampleDualSeg> SampleDualSeg_Fac("VENDORX_PHX_EXAMPLE48XX");

#if 0
	const LTXC::XDB::RegisterTable &rTbl(DMDX_INSTR_ABC::MY_FPGA::installRegTable(*new LTXC::XDB::RegisterTable("MyFPGA_REGS")));
#else
	const LTXC::XDB::RegisterTable rTbl("MyFPGA_REGS", DMDX_INSTR_ABC::MY_FPGA::installRegTable);
#endif
	LTXC::Phoenix::CpiBasicUserEvent::BasicAcc events(LTXC::Phoenix::CpiBasicUserEvent::ActMask, 2);
}

//----------------------------------------------------------------------------
SampleDualSeg::SampleDualSeg(const LTXC::Core::InstrumentId &id, LTXC::Phoenix::InstrumentPciFabric &pci):
	Instrument(id),
	_myBus(_instrInfo, pci),
	_loChannels(_instrInfo, _myBus.getRegisterBus("Seg1"), _myBus.getJTagPort("JTag1_0")),
	_hiChannels(_instrInfo, _myBus.getRegisterBus("Seg2"), _myBus.getJTagPort("JTag2_0")),
	_loRelays(_instrInfo, _myBus.getI2cBus("CpiB1")), // Each relayModule gets separate I2cBus.
	_hiRelays(_instrInfo, _myBus.getI2cBus("CpiB2"))
{
	registerCore(_myBus, _myBus.idEeprom(), _myBus.instrHistory(), _myBus.calDataStore());
	registerModule(_loChannels);
	registerModule(_hiChannels);
	registerModule(_loRelays);
	registerModule(_hiRelays);

	// Setup our SegBus segments.
	//  The register table provide simulation support and named register debug / display support.
	_myBus.mergeSegRegTbl(1, rTbl);
	_myBus.mergeSegRegTbl(2, rTbl);
	// *** Disabling bus when not used eliminates Status error due to no connection status.
	static_cast<LTXC::Phoenix::CpiRegBus&>(_myBus.getRegisterBus("Seg1").wrappedBus()).setSegBusActive(false);
	static_cast<LTXC::Phoenix::CpiRegBus&>(_myBus.getRegisterBus("Seg2").wrappedBus()).setSegBusActive(false);

	// Register our special EventBus capabilities.
	//MyBoardEventBus::registerToLink(_myBus.getEventLink());

	// After all completion of all sections/segments finalize the Construction.
	_myBus.finalizeConstruction // Includes definition of the CPIn JTag device.
		(new LTXC::Core::JTagDevice(_myBus.getJTagPort("JTag1_1"), "CPIn", 1, _myBus.getJTagDevControl()));
}

SampleDualSeg::~SampleDualSeg()
{
}

const std::string &SampleDualSeg::getInstallDir() const
{
	return SampleDualSeg_Fac.findInstallDir();
}

const std::string &SampleDualSeg::getFactoryName() const
{
	return SampleDualSeg_Fac.name();
}

void SampleDualSeg::getThreadableRsrcTable(LTXC::Core::InstrumentBase::ThreadableRsrcTable &tTbl)
{
	_myBus.getThreadableRsrcTable(tTbl);
}

// Called at program load time, shutdown time, and after every device tested.
// Checks for any instrument errors to record them in the error status mechanism.
bool SampleDualSeg::checkAndClearStatus(LTXC::Core::TesterBus::ErrorStatus &estat)
{
	bool err(_myBus.checkAndClearStatus(estat));
	err |= _loChannels.checkAndClearStatus(estat);
	err |= _hiChannels.checkAndClearStatus(estat);
	return err;
}

void SampleDualSeg::initialize(LTXC::Core::HWContext &hwc)
{
	if (!isConfigured()) return;

	// SampleDualSeg must do serial initialization for each module / segBus section.
	Instrument::initSerial(hwc);
	// Calls selfInit in order of:
	//  For all selected instruments  (SlotRsrcIter sitr(hwc.getResource())
	//   instr.bus.selfInit(), instr.mod[x].selfInit(), instr.selfInit();
}

// Called at program load time and unload time or if user hits reset button.
// e.g. Could reload cal values
// Should run in order 5 ms.
void SampleDualSeg::fullReset(LTXC::Core::HWContext &hwc)
{
	if (!isConfigured()) return;

	// SampleDualSeg must do serial reset for each module / segBus section.
	Instrument::resetSerial(hwc);
	// Calls selfReset in order of:
	//  For all selected instruments  (SlotRsrcIter sitr(hwc.getResource())
	//   instr.bus.selfReset(), instr.mod[x].selfReset(), instr.selfReset();
}

//------------------------------------------------------------------
// Currently the property manger instantiates drivers.
// This method is reserved for future use when we re-factor drivers.
// Leave as a no-op for now.
void SampleDualSeg::instantiateDrivers()
{
	_myBus.instantiateDrivers(_instrInfo.accessTypeInfo());

	// If CPI DCSync output pin is used, activate ITA control.
	new LTXC::Phoenix::CpiDcSync_Control(_instrInfo.accessTypeInfo());


	//*** TODO directly load associated PhysicalDrivers.

}

void SampleDualSeg::identifyUnisonIDrivers()
{

	//*** TODO register Physical Driver type names to Unison.

}

//------------------------------------------------------------------
int SampleDualSeg::getResourceSpaceSize() const
{
	// System determines alignment rules within and across types.
	//  Include max count possible for instrument including internal resources if any.
	return NumResourcesPerInstrument;
}

void SampleDualSeg::hwProbe(LTXC::Core::HWContext &hwc)
{
	_myBus.validateJTag(hwc); // First validate JTag, this may determine Hw module existence.
	_loRelays.hwProbe(hwc); //  Relay modules check for existence.
	_hiRelays.hwProbe(hwc);

	LTXC::Cosmos::BitMask seg1Msk;  // It only contains 1 base resource the others are SW handled.
	LTXC::Cosmos::BitMask seg2Msk;

	// Allocate all channel resources's as they all exist when the SampleDualSeg instrument exists.
	int jdx(getBaseRsrc());
	for (int idx(Num_Lo_Channels); --idx >= 0; ++jdx) 
		seg1Msk += jdx; 
	for (int idx(Num_Hi_Channels); --idx >= 0; ++jdx) 
		seg2Msk += jdx; 

	// Let the bus and base-class know the what resources we need.
	_myBus.initBus(0, LTXC::Cosmos::BitMask::emptyMask());
	_myBus.initBus(1, seg1Msk);
	_myBus.initBus(2, seg2Msk);
	//  We have no specialized ResourceItems, so let the baseClass create them.
	registerRsrcList(seg1Msk + seg2Msk);

	_state = Instanciated;
}

// Create the special Resource Groups for the instrument.
void SampleDualSeg::createSpecialGroups()
{
	// Create Unison resource names which match the AdapterBoard naming convention.
	//  ** Do the individual Names first so the Resources pick up these names.
	//     Then do the groups.
	// The SMC+ (the Unison diagnostic controller tool) requires that resource
	// group names match the hardware type names in the physical driver.  If
	// necessary, you can create additional resource groups here to achieve that
	// match:  you are not limited to a single resource group.  For further
	// details, see "Unison Driver Development: Instrument ConfigDriver" (a MS
	// Word document).
	LTXC::Core::ResourceManager &rMgr(LTXC::Core::ResourceManager::Reference());
	LTXC::Cosmos::BitMask tMsk, bMsk;
	for (int idx(0); idx < MaxChannelsPerInstrument; ++idx) {
		tMsk = 0; tMsk += idx + getBaseRsrc(); bMsk += tMsk;

                std::ostringstream strm;
                strm << "Slot" << getSlotId() << ".VI_" << (idx+1);
		rMgr.createResourceGroup(strm.str(), tMsk); // First name is the User AdapterBoard channel ID.
	}
	rMgr.growResourceGroup(UTL_Example48_HWTYPE_Name, bMsk);

	// Lastly establish our named module resource information.
	LTXC::Cosmos::BitMask loMsk, p1Msk;
	LTXC::Cosmos::BitMask hiMsk, p2Msk;
	int jdx(getBaseRsrc());
	for (int idx(Num_Lo_Channels); --idx >= 0; ++jdx) loMsk += jdx; 
	for (int idx(Num_Hi_Channels); --idx >= 0; ++jdx) hiMsk += jdx; 

	// Establish our named module resource information and assign the segBus's
	_myBus.assignBusToModule(1, _loChannels); // Lo/Hi channels have dedicated segBus.
	_myBus.assignBusToModule(2, _hiChannels);
}

void SampleDualSeg::configFinalize(LTXC::Core::HWContext &hwc, LTXC::Core::InstrumentConfig::ConfigMode cmode)
{
	if (!_myBus.isAlive(hwc)) _state = ConfigError;
	else Instrument::configFinalize(hwc, cmode);
	if (!isConfigured()) return;	

	// All our FPGA's are setup, start the statusMirror/Poller.
	LTXC::Cosmos::BitMask pollerSegments;
	if (_loChannels.isConfigured()) pollerSegments += 1;
	if (_hiChannels.isConfigured()) pollerSegments += 2;
	_myBus.initializeMirror(hwc, pollerSegments);
}

void SampleDualSeg::selfInit(LTXC::Core::HWContext &hwc)
{
	// At instrument level runs last to perform any initalization needed.
	//  Initialization clears peristent information, requiring TestProgram reload.
	//  IE. Pattern memory initialized to default with valid parity condition.
	selfReset(hwc);
}

extern void VendorX_ABC_updateFactoryCal(const LTXC::Core::InstrumentInfo&, LTXC::Core::HWContext&);
extern void VendorX_ABC_updateFieldCal  (const LTXC::Core::InstrumentInfo&, LTXC::Core::HWContext&);
extern void VendorX_ABC_accessFactoryCal(const LTXC::Core::InstrumentInfo&, LTXC::Core::HWContext&);
extern void VendorX_ABC_accessFieldCal  (const LTXC::Core::InstrumentInfo&, LTXC::Core::HWContext&);

void SampleDualSeg::selfReset(LTXC::Core::HWContext &hwc)
{
	// At instrument level runs last to perform any reset needed.
	//  Reset recovers any / all HW stuck at conditions without destroying 
	//  persistent TestProgram data.  IE. Pattern data remains intact.

	SampleBoardCalData &calData(SampleBoardCalData::reference(getInstrInfo()));
	calData.writeDataToHw(hwc); // Always reload HW cal info on reset.

	// Following is only for example to show access and update interfaces.
	//  Remove in actual instrument implementation.
	if (!calData.factoryCal.isValid()) VendorX_ABC_updateFactoryCal(getInstrInfo(), hwc);
	if (!calData.isValid())            VendorX_ABC_updateFieldCal(getInstrInfo(), hwc);
	VendorX_ABC_accessFactoryCal(getInstrInfo(), hwc);
	VendorX_ABC_accessFieldCal(getInstrInfo(), hwc);
	calData.displayInfo(std::cout);
	// End of example code to be deleted in real instrument driver.
}
