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
#include "SampleViInstr.h" // 1st include to assure can compile standalone.
#include "config/infrastructures/PhxInfrastruc/independent/ICpiInstFactory.h"
#include "SampleViGlobals.h"
#include "SampleCalData.h"

#include <boost/lexical_cast.hpp>

using DeveloperXyz::SampleViInstr;

namespace {
    // Our instrument factory.  This ID must match the Instrument EEprom name: vendor_instrument
    //  LTXC_  is the required vendor name to allow simulation usage.
    //  PHX_xyz is the required instrument name for a DMDx instrument.
	LTXC::Phoenix::ICpi::InstrumentFactory<SampleViInstr> OurFactory((std::string("LTXC_")+DeveloperXyz::SampleVI_Board_Name).c_str()); 
}

//----------------------------------------------------------------------------
SampleViInstr::SampleViInstr(LTXC::Core::InstrumentId const& instrId, LTXC::Phoenix::ClaimablePciDevice &pci, 
                             const std::map<int,LTXC::Phoenix::ClaimablePciDevice*> &pciMap):
	Instrument(instrId),
	_icpiFE(_instrInfo, pci, pciMap),
	_myBus (_instrInfo, _icpiFE.getFabric()),
    _myBoard(_instrInfo, _myBus.getRegisterBus("Seg1"), _myBus.getJTagPort("JTag1_0"))
{
	registerCore(_myBus, _myBus.idEeprom(), _myBus.instrHistory(), _myBus.calDataStore());
	registerModule(_icpiFE);
	registerModule(_myBoard);

	// *** Disabling seg2bus when not used eliminates Status error due to no connection status.
	static_cast<LTXC::Phoenix::CpiRegBus&>(_myBus.getRegisterBus("Seg2").wrappedBus()).setSegBusActive(false);

	// After all completion of all sections/segments finalize the Construction.
	_myBus.finalizeConstruction // Includes definition of the CPIn JTag device.
		(new LTXC::Core::JTagDevice(_myBus.getJTagPort("JTag1_1"), "CPIn", 1, _myBus.getJTagDevControl()));
}

SampleViInstr::~SampleViInstr()
{
}

const std::string &SampleViInstr::getInstallDir() const
{
	return OurFactory.findInstallDir();
}

const std::string &SampleViInstr::getFactoryName() const
{
	return OurFactory.name();
}

void SampleViInstr::getThreadableRsrcTable(LTXC::Core::InstrumentBase::ThreadableRsrcTable &tTbl)
{
	_myBus.getThreadableRsrcTable(tTbl);
}

bool SampleViInstr::dutSafe(LTXC::Core::HWContext&)
{ // Return false if FPGA's cannot be reloaded if loadboard is on system. 
    return true;
}

// Called at program load time, shutdown time, and after every device tested.
// Checks for any instrument errors to record them in the error status mechanism.
bool SampleViInstr::checkAndClearStatus(LTXC::Core::TesterBus::ErrorStatus &estat)
{
	bool err(false);
    err |= _icpiFE.checkAndClearStatus(estat);
	err |= _myBus  .checkAndClearStatus(estat);
	err |= _myBoard.checkAndClearStatus(estat);
	return err;
}

void SampleViInstr::initialize(LTXC::Core::HWContext &hwc)
{
	if (!isConfigured()) return;

	// SampleViInstr must do serial initialization for each module / segBus section.
	Instrument::initSerial(hwc);
	// Calls selfInit in order of:
	//  For all selected instruments  (SlotRsrcIter sitr(hwc.getResource())
	//   instr.bus.selfInit(), instr.mod[x].selfInit(), instr.selfInit();
}

// Called at program load time and unload time or if user hits reset button.
// e.g. Could reload cal values
// Should run in order 5 ms.
void SampleViInstr::fullReset(LTXC::Core::HWContext &hwc)
{
	if (!isConfigured()) return;

	// SampleViInstr must do serial reset for each module / segBus section.
	Instrument::resetSerial(hwc);
	// Calls selfReset in order of:
	//  For all selected instruments  (SlotRsrcIter sitr(hwc.getResource())
	//   instr.bus.selfReset(), instr.mod[x].selfReset(), instr.selfReset();
}

//------------------------------------------------------------------
// Currently the property manger instantiates drivers.
// This method is reserved for future use when we re-factor drivers.
// Leave as a no-op for now.
void SampleViInstr::instantiateDrivers()
{
	_myBus.instantiateDrivers(_instrInfo.accessTypeInfo());
}

void SampleViInstr::identifyUnisonIDrivers()
{
}

//------------------------------------------------------------------
int SampleViInstr::getResourceSpaceSize() const
{
	// System determines alignment rules within and across types.
	//  Include max count possible for instrument including internal resources if any.
	return SampleVI_NumChannelsPerInstrument;
}

void SampleViInstr::hwProbe(LTXC::Core::HWContext &hwc)
{
	_myBus.validateJTag(hwc); // First validate JTag, this may determine Hw module existence.
	LTXC::Cosmos::BitMask seg1Msk;  // It only contains 1 base resource the others are SW handled.

	// Allocate all channel resources's as they all exist when the SampleViInstr instrument exists.
	int jdx(getBaseRsrc());
	for (int idx(SampleVI_NumChannelsPerInstrument); --idx >= 0; ++jdx) 
		seg1Msk += jdx; 

	// Let the bus and base-class know the what resources we need.
	_myBus.initBus(0, LTXC::Cosmos::BitMask::emptyMask());
	_myBus.initBus(1, seg1Msk);
	_myBus.initBus(2, LTXC::Cosmos::BitMask::emptyMask());

	//  We have no specialized ResourceItems, so let the baseClass create them.
	registerRsrcList(seg1Msk);

	_state = Instanciated;
}

// Create the special Resource Groups for the instrument.
void SampleViInstr::createSpecialGroups()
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
	for (int idx(0); idx < SampleVI_NumChannelsPerInstrument; ++idx) {
		tMsk = 0; tMsk += idx + getBaseRsrc(); bMsk += tMsk;

		std::string chnName = "Slot";
		chnName += boost::lexical_cast<std::string>(getSlotId());
		chnName += ".VI_";
		chnName += boost::lexical_cast<std::string>(idx+1);
		rMgr.createResourceGroup(chnName, tMsk); // First name is the User AdapterBoard channel ID.
	}
    rMgr.growResourceGroup(SampleVI_HWTYPE_Name, bMsk); // Grow our HWType name to all boards.

	// Establish our named module resource information and assign the segBus's
	_myBus.assignBusToModule(1, _myBoard); // assign seg1 to our board.
}

void SampleViInstr::configFinalize(LTXC::Core::HWContext &hwc, LTXC::Core::InstrumentConfig::ConfigMode cmode)
{
	if (!_myBus.isAlive(hwc)) _state = ConfigError;
	else Instrument::configFinalize(hwc, cmode);
	if (!isConfigured()) return;	

	// All our FPGA's are setup, start the statusMirror/Poller.
	LTXC::Cosmos::BitMask pollerSegments;
	if (_myBoard.isConfigured()) pollerSegments += 1;
	_myBus.initializeMirror(hwc, pollerSegments);
}

void SampleViInstr::selfInit(LTXC::Core::HWContext &hwc)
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

void SampleViInstr::selfReset(LTXC::Core::HWContext &hwc)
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
