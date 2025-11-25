/*************************************************************************\
* (c) Copyright 2002-2012 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
#include "BusSM.h" // Assure can compile standalone
#include "instrument_generic/generic/Instrument.h"
#include "instrument_generic/generic/InstrumentHistory.h"
#include "testerbus/manager/InstrumentTable.h"
#include "DmdCfgEep.h"
#include "DmdRegisterBus.h"

#include "windrvr.h" // PLX9656 registers definitions.

using namespace LTXC;
using namespace LTXC::Diamond;

//----------------------------------------------------------------------
BusSM::BusSM(const Core::InstrumentInfo &iInfo, Core::PciDevice &pci, Core::RegisterBus &dbus):
	InstrumentBusSM(iInfo, "DMDbus"),
	_plxFrontEnd(&pci),
	_cfgEep(iInfo, DmdCfgEep::rawSize(), _plxFrontEnd),
	_dmdCfgBus(_plxFrontEnd.getPci(), "DmdCfgBus"),
	_instrBus(dbus),
	_instrId(pci, new DmdCfgEep(DmdCfgEep::Config, _cfgEep)),
	_eventLink(iInfo)
{
	pci.updateInstrInfo(iInfo, "DmdPCI");	// Do here once for everyone.
	_regBuses.push_back(&_instrBus); // Register instrument Bus as index 0.
	_regBuses.push_back(&_plxFrontEnd.getRegisterBus(false)); // Plx is index 1.
	_regBuses.push_back(&_dmdCfgBus.registerToBusManager());

	iInfo.getInstr().registerEeprom(*new DmdCfgEep(DmdCfgEep::Spare,   _cfgEep));
	iInfo.getInstr().registerEeprom(*new DmdCfgEep(DmdCfgEep::Scratch, _cfgEep));
}

BusSM::~BusSM()
{
}

//----------------------------------------------------------------------
Core::IdEeprom &BusSM::idEeprom() 
{
	return _instrId; 
}

Core::InstrumentHistory &BusSM::instrHistory() 
{
	return Core::InstrumentHistory::getNullHistory();
}

Core::Eeprom &BusSM::calDataStore()
{
	return Core::Eeprom::getNullEeprom();
}

Core::IdEeprom *BusSM::findIdEeprom()
{
	return &_instrId;
}

Core::EventLink &BusSM::getEventLink()
{
	return _eventLink;
}

//----------------------------------------------------------------------
bool BusSM::isAlive(Core::HWContext &hwc, std::ostream *str) const
{
	bool alive(false);
	if (_state >= Instanciated) {
		Core::Register &reg(hwc.getRegister());
		reg.setRegisterBus(*_regBuses[1]);	// Read/Write 9656
		reg.write(P9656_MBOX6, 0x5ab4cd92);
		unsigned int vId1 = reg.read(P9656_PCIHIDR);
		unsigned int dbg1 = reg.read(P9656_MBOX6);
		reg.write(P9656_MBOX6, 0x12394581);
		unsigned int vId2 = reg.read(P9656_PCIHIDR);
		unsigned int dbg2 = reg.read(P9656_MBOX6);
		//std::cout<<" RegRead:"<<std::hex<<" "<<vId1<<"=="<<vId2
		//         <<" "<<dbg1<<" / "<<dbg2<<std::dec<<std::endl;
		alive = ((vId1 == vId2) && 
				 (dbg1 == 0x5ab4cd92) &&
				 (dbg2 == 0x12394581));
		alive |= hwc.isSimMode();
	}
	if (str) *str << getStateString(alive);
	return alive;
}

Core::Eeprom *BusSM::findEeprom(const std::string &name, std::string *nameList)
{
	Cosmos::Token tok(name.c_str());
	if (tok == "Id")   return &_cfgEep;
	if (nameList && name.empty()) *nameList = "Id";
	return 0; 
}

//----------------------------------------------------------------------
void BusSM::displayExtra(Core::HWContext &hwc, std::ostream &str, 
							  Core::ConfigDisplay::Flags flgs, const std::string &offs) const
{
	if (flgs & Core::ConfigDisplay::Extra)
		_plxFrontEnd.displayConfig(str, (flgs & Core::ConfigDisplay::Raw), offs);
}

//----------------------------------------------------------------------
Core::RegisterBus &BusSM::getAssignedRegBus(int rsrcNum)
{	// Return the system provided version which could be shadowed.
	if (_rsrcMsk[rsrcNum])
		return _instrBus;
	return Core::RegisterBus::getNullBus();
}

Core::RegisterBus &BusSM::getInstrBus()
{	// Return the system provided version which could be shadowed. 
	return _instrBus;
}

Core::PciDevice &BusSM::getPciDevice() const
{
  return _plxFrontEnd.getPci();
}

void BusSM::getThreadableRsrcTable(Core::InstrumentBase::ThreadableRsrcTable &tTbl)
{
    tTbl.push_back(_rsrcMsk);
}

//----------------------------------------------------------------------
bool BusSM::validId(Core::HWContext &hwc)
{ 
	if (hwc.isSimMode()) return true;
	if (_state == NonExistent) return false; // Nonexistent cannot be brought back to life.
	if (!isAlive(hwc)) { // 9656 not responsive, 
		bool regOk(false);
		if (_state != Instanciated) {
			// If we are not a fresh instanciation, reset and reload PciDevice powerOn state.
			powerOnReset(hwc);
			regOk = isAlive(hwc);
		}
		if (!regOk) {
			_state = ConfigError;	// Cannot talk to 9656, we have a config error.
			return false;
		}
	}
	_state = IsAlive; // 9656 is alive.
	return true; // Reg access ok, Eeprom should be accessable.
}

void BusSM::initBus(const Cosmos::BitMask &msk)
{
	_rsrcMsk = msk;
	_rsrcMsk += getSlotId();
}

void BusSM::updateRegTbl(const XDB::RegisterTable &regs) 
{
	_instrBus.wrappedBus().updateRegTable(regs);
}

void BusSM::finalizeConstruction()
{
	DmdRegisterBus *dbus(dynamic_cast<DmdRegisterBus*>(&_instrBus.wrappedBus()));
	if (dbus)
		dbus->establishPlxBus(*_regBuses[1]);
}

void BusSM::busInit()
{
	Cosmos::BitMask msk;
	msk += getBaseRsrc();
	initBus(msk);				// Default setup for boot process;

	// fill in label
	Cosmos::BitMask slot;
	slot += getInstrInfo().getSlotId();
	Core::TesterBus::InstrumentTable::getInstrumentTable().setLabel("DMD", slot);
}

//-----------------------------------------------------------------------
void BusSM::powerOnReset(Core::HWContext &hwc)
{
	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(_plxFrontEnd.getRegisterBus(false));	// Read/Write 9656
	enum { LOCALBUS_RESET = 0x40000000 }; 
	unsigned int rval(reg.read(P9656_CNTRL));
	reg.write(P9656_CNTRL, rval |  LOCALBUS_RESET); // Issue localBus reset to unlock BI.
	reg.read(P9656_CNTRL);
	Cosmos::MicroSecDelay::wait(10); // 10us delay to hold reset hi.
	reg.write(P9656_CNTRL, rval & ~LOCALBUS_RESET);
	reg.read(P9656_CNTRL);
	Cosmos::MicroSecDelay::wait(10); // 10us delay before triggering restore.
	_plxFrontEnd.getPci().reloadPwrOnState(hwc);

	hwc.usDelay() |= 6500000;	// Initiate a 6.5s wait for reset to settle out.
	// This delay is needed for most boards to fully reset, including the DPIN board.
	//  The DPIN does not reload fpgas but performs a sequenced reset that takes time.
	//  For the VIS16 this performs a back-end power-cycle and fpga reload.
}

//-----------------------------------------------------------------------------
void BusSM::hwProbe(Core::HWContext &hwc)
{
	if (_state != NeedsFpga) // BI needsFpga state is sticky.
		InstrumentBusSM::hwProbe(hwc);
}

void BusSM::configInitialize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
	bool nFpga(_state == NeedsFpga); // BI needsFpga state is sticky.
	InstrumentBusSM::hwProbe(hwc);
	InstrumentBusSM::configInitialize(hwc, cmode); // Assure rev info is properly loaded.
	if (nFpga) 
		_state = NeedsFpga; // BI needsFpga state is sticky, so only cleared by an actual load.
}

//-----------------------------------------------------------------------
// Initalize the CPIn (may occur multiple times after power-on).
void BusSM::selfInit(Core::HWContext &hwc)
{
	selfReset(hwc);
}

// Reset from any condition.
void BusSM::selfReset(Core::HWContext &hwc)
{
	Core::Register &reg(hwc.getRegister()); // Disable all MasterMode access capability.
	reg.setRegisterBus(_plxFrontEnd.getRegisterBus(false));
	reg.write(P9656_DMACSR, 4); // Abort remaining DMA mode.
	reg.write(P9656_DMAMODE,0); // Disable DMA mode.
	reg.write(P9656_DMRR,   0xffff0000); // MasterMode window size = 64kbytes (smallest setting).
	reg.write(P9656_DMLBAM, 0); // MasterMode window base address = 0.
	reg.write(P9656_DMLBAI, 0); // MasterMode IO space address = 0.
	reg.write(P9656_DMPBAM, 0); // Disable MASTERMode access And ZERO out CPU address.
}

bool BusSM::checkAndClearStatus(Core::TesterBus::ErrorStatus &eStat)
{
	Core::PciDevice::ErrorMask emask;
	std::string estr;
	if ((emask = _plxFrontEnd.hasError(&estr,true)) != 0) {
		std::stringstream msg; msg<<"Dmd9656-PciErrs="<<estr; 
		eStat.insertError(getSlotId(), emask, msg.str()); 
		return true;
	}
	return false;
}

//--------------------------------------------------------------------------------------
void BusSM::addTestRegisters(Core::TestSupport::RegisterSet &rset) const
{
	//XXXX
}

void BusSM::addTestHydrants(Core::TestSupport::HydrantSet &hset) const
{
	//XXXX
}

void BusSM::proValidateState(Core::HWContext &hwc, Core::InstrumentConfig::SystemState sstate)
{
}

void BusSM::proStoreStateValues(Core::HWContext &hwc, Core::InstrumentConfig::SystemState sstate)
{
}

//-----------------------------------------------------------------------
