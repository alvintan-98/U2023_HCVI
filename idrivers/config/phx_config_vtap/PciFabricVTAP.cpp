/*************************************************************************\    
* (c) Copyright 2010-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "PciFabricVTAP.h" // Assure can compile standalone.
#include "config/infrastructures/PhxInfrastruc/databus/CPInModule.h"
#include "instrument_generic/generic/Instrument.h"
#include <fstream>

using namespace LTXC;
using Phoenix::PciFabric;
using Phoenix::PciFabricVTAP;

namespace {
	// Null reference for all to use when needed.
	const Core::InstrumentInfo &_nullIInfo(Core::InstrumentInfo::getNullInfo());
	//-------------------------------------------------------------
	// THCTL physical layout structure for the Plx8734 ports.
	enum {
		IMA_ToCPU_Port= 0,
		IMA_ToLinkIma_Port= 1,
		IMA_ToThctlCPI_Port= 2, // Plx8734 Port# where THCtl-CPIn is wired
		NumImaSimDevices=9,
		NumSwitchPorts = 8,
        NumImaSlots = 6,  // Allow slots 20-29 for virtual slots.
        ThctlImaSlot = 30
	};
        enum {
	  GPIO_CCLK = 0x1,
	  GPIO_DOUT = 0x2,
	  GPIO_DIN = 0x4,
	  GPIO_ACC = 0x8,
	  GPIO_CS = 0x10,
	  GPIO_NCONFIG = 0x20
	};
	// Table of switch[port#] == instrument slot#
	// Plx8734 Stations:|-Station0--|-Station1--|
	int _imaSlots[NumSwitchPorts] = { 
	  -2, -1, -3, 1, 2, 3, 4, 5}; // Switch
	// -1=NA, -2=CPU, -3=THCTL-CPI, -4=THCTL-Spi
	unsigned int _findIndex(int *tbl, int slot) {
		for(int port(0); port < 8; ++port)
			if (tbl[port] == slot) return port;
		return IMA_ToThctlCPI_Port;
	}

	enum { 
		PlxCfgEepSize  = 16384,
		PlxCfgStart = 0,
		PlxCfgSize  = (PlxCfgEepSize-2048),
		PlxIdStart  = PlxCfgSize,
		PlxIdSize   = 256,
		PlxSpareStrt= (PlxIdStart+PlxIdSize),
		PlxSpareSize= (PlxCfgEepSize-PlxSpareStrt)
	};
}

//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
PciFabricVTAP::PciFabricVTAP():Phoenix::PciFabric(Cosmos::BitMask("1-5")),
	_imaCfgEep(_nullIInfo, PlxCfgEepSize, _imaSwitch),
	_bitBangSpi(_imaSwitch, _mutex),
	_cpiLoadPort(_imaSwitch, _bitBangSpi)
{
	getThctlFabric().finalizeConstruction(*this, ThctlImaSlot);
	getThctlFabric().setLoadPort(_cpiLoadPort);
}

unsigned PciFabricVTAP::getThctlInstrSlot()
{
    return ThctlImaSlot;
}

const std::string &PciFabricVTAP::getThctlInstrName() 
{
    static const std::string iName("VBP");
    return iName;
}

//----------------------------------------------------------------------------------- 
namespace {
    int simFillFabric(struct _PHX_ENUM_PARMS *arr, int size, int index, int imaId) {
        using namespace Phoenix;
        if (!arr || (index+NumImaSimDevices >= size)) return index;
        struct _PHX_ENUM_PARMS *parms(&arr[index]);

        int bus = (imaId*NumImaSimDevices)+13/*-imaId*/;
        //** IMA Switch = 4 entries. **************************************
        ClaimablePciDevice::fillParms(parms, ClaimablePciDevice::VtapSwitch, bus*32, true);
        parms->sbus = bus+1;
        parms++;

        ClaimablePciDevice::fillParms(parms, ClaimablePciDevice::ImaSwitch, IMA_ToLinkIma_Port);
        parms->bus  = bus+1;
        parms->sbus = bus+30;
        parms++;

        //** Slot entries. ******************************
        for(int port=2; port < 8; ++port) {
            ClaimablePciDevice::fillParms(parms, ClaimablePciDevice::SlotSwitch, port);
            parms->bus  = bus+1;
            parms->sbus = bus+9-port;
            parms++;
        }

        return index+NumImaSimDevices-imaId;
    }

    int simFillCPI(struct _PHX_ENUM_PARMS *arr, int size, int index, int imaSlot, int imaId, const Core::InstrumentId *id) {
        using namespace Phoenix;
        if (!arr || (index >= size)) return index;
        struct _PHX_ENUM_PARMS *parms(&arr[index]);

        int devId(0);
        if (id) 
            if (!id->serialNum().empty()) // Pull CPI Id code out of SerialNumber in sim mode. 
                devId = strtol(id->serialNum().c_str(), 0, 0);

        ClaimablePciDevice::fillParms(parms, ClaimablePciDevice::CPInDevice, 0, true, devId);
        int bus = (imaId*NumImaSimDevices)+13/*-imaId*/;	// Compute bus#.
        parms->bus = bus+9-_findIndex(_imaSlots, imaSlot);

        return index+1;
    }
}

//----------------------------------------------------------------------------------- 
void PciFabricVTAP::stuffSimSystemInfo(const Phoenix::CpiDevTree::SimIDTable &simTbl, const Cosmos::BitMask& imaMap)
{
    CpiDevTree &dTree(CpiDevTree::Reference());
    if (dTree.hasDriver()) return; // Cannot reload table if on HW.

    PHX_ENUM_LIST simPci {}; // Build sim list of Phx handled Pci devices.
    simPci.numInst = simTbl.size() + (NumImaSimDevices * imaMap.numBits()); // Num Entries includes fabric devices.
    simPci.instList = new PHX_ENUM_PARMS[simPci.numInst] {};

	unsigned int used(0), imaCnt(0); // Fill in the Kernel data.
    for(auto imaItr(imaMap.begin()); !imaItr.atEnd(); ++imaItr, ++imaCnt) {
        used = simFillFabric(simPci.instList, simPci.numInst, used, imaCnt);
        for(int islot(0); islot < IMA_BucketSlotSize; ++islot) {
            auto itr(simTbl.find(islot+(*imaItr * IMA_BucketSlotSize)));
            if (itr != simTbl.end())
                used = simFillCPI(simPci.instList, simPci.numInst, used, islot, imaCnt, itr->second);
        }
    }
	if (used > simPci.numInst) { // This is a SW build error if it occurs.
		delete [] simPci.instList;
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "Phoenix::VtapConfigurator simTable pointer over-run encountered.", "");
	}
	simPci.numInst = used; // Shrink to used size.
    dTree.stuffSimPciInfo(simPci, CpiDevTree::SysMap); // Stuff the map for simulation.
    delete [] simPci.instList; // Done with pci info.
}

//----------------------------------------------------------------------
//----------------------------------------------------------------------
// Claims the Hard-IP Switch and Bridge devices on the THCTL.
PciFabric::ClaimType PciFabricVTAP::claimFabric(ClaimablePciDevice &dev)
{
	if (dev.isClaimed()) return Claimed; // Already claimed, move to next.

	if (!_imaSwitch.hasDevice() && (dev.getType() == ClaimablePciDevice::VtapSwitch)) {
		// Claim this IMA switch as ours.
		_imaSwitch.updateDevice(*dev.claim());
		return Claimed;
	}

	if ((_linkedIma == 0) && (dev.getType() == ClaimablePciDevice::VtapSwitch)) {
		_linkedIma = new PciFabricVTAP(); // Found a Linked Ima, create a new fabric module.
		return _linkedIma->claimFabric(dev);
	}
	// WE must be picking up another bridge device for slot expansion, pass it on.
	if (dev.getType() == ClaimablePciDevice::ImaSwitch) return FreeImaSwitch;
	return NotClaimed; // Not a usable fabric device.
}

//----------------------------------------------------------------------
// Verify the fabric 
namespace {
	const char *getcond(bool eflg) {
		if (eflg) return "==";
		return "!=";
	}
	bool _checkGpio(Core::HWContext &hwc, Core::Plx8734 &plxSw, std::ostream *ostr, const std::string &name) {
		if (!plxSw.hasDevice()) return true; // Must have a device to check for error.
		if (hwc.isSimMode()) return true; // Sim mode is always correct.
		const Cosmos::ulong64 igrp(0xE00LL);
		const Cosmos::ulong64 ogrp(0x1C0LL);

		plxSw.setGPIOCtl(hwc, igrp, 0); // Input
		plxSw.setGPIOCtl(hwc, ogrp, 1); // Output
		for (Cosmos::ulong64 pat(0l);pat < 8l;pat++) {
		  plxSw.writeGPIO(hwc,  ogrp, pat << 6);
		  Cosmos::ulong64 val(plxSw.readGPIO(hwc, igrp) >> 9);
		  bool good(val == pat);
		  if (ostr && !good)
		    *ostr<<", "<<name<<"Plx("<<std::hex<<val<<getcond(val==pat)<<pat<<")"<<std::dec;
		  return good;
		}
		return true;
	}
}

bool PciFabricVTAP::validFabric()
{
  if (_fabricState == PciFabric::Init) {
		bool err(!_imaSwitch.hasDevice());
		// || !_loSwitch.hasDevice()   || !_spiBridge.hasDevice());
		/* No Need to do detail check. This will only cause more non-critical issues.
		if (!err) {
			Core::HWContext hwc;
			if (!hwc.isSimMode()) {
				bool codeChk(true);
				if (!_checkGpio(hwc,_loSwitch,0,""))  codeChk = false;
				if (!_checkGpio(hwc,_upSwitch,0,""))  codeChk = false;
				if (!_checkGpio(hwc,_imaSwitch,0,"")) codeChk = false;
			}
		}
		*/
		if (err) _fabricState = ErrorInFabric;
		else     _fabricState = ValidFabric;
	}
	return _fabricState >= ValidFabric;
}

bool PciFabricVTAP::displayFabricError(std::ostream &ostr, bool finalState)
{
	if (finalState) {
		if (isValid()) return false; // No error if valid.
		ostr<<"** Phoenix::PciConfigurator Fabric error, "
			<<"IMA"<<imaId()
			<<" "<<_fStateName()
			<<std::endl;
		return true;
	}

	// No error if toplevel switch not present
	if (!_imaSwitch.hasDevice()) return false;
	std::stringstream detail;
	detail<<"IMA"<<imaId()<<" ";
	detail<<std::hex;
	bool gerr(false);
	Core::HWContext hwc;
	gerr |= !_checkGpio(hwc,_imaSwitch,&detail,"Ima");
	if (gerr) detail<<" GPIO Wr/Rd errors detected";
	//COSMOS_THROW(Cosmos::RuntimeError, "Phoenix::PciConfigurator Fabric error", detail.str());
	ostr<<"** Phoenix::PciConfigurator Fabric error, "<<detail.str()<<std::endl;

	if (_imaSwitch.hasDevice()) ostr<<"Ima= "<<_imaSwitch.getPci()<<std::endl;
	return true;
}

//----------------------------------------------------------------------
// Claims the seperate Instrument devices based on SlotSwitch port referenced.
bool PciFabricVTAP::claimDevice(ClaimablePciDevice &dev)
{
	if (dev.isClaimed()) return true; // Device is claimed, nothing to do.

	// First let our switches see if they can claim the device.
	int slot(-1);
	int detected(false);
	int port(_imaSwitch.findConnectedPort(dev));
	if (port >= 0) {
		detected = true;
		slot = _imaSlots[port];
	}
	if ((port == IMA_ToThctlCPI_Port) && 
				(dev.getType() == ClaimablePciDevice::CPInDevice)) { // Vthctl VTMC device.
	          if (getThctlFabric().claimDevice(dev, false, true)) return true;
	}

	if ((slot > 0) && (slot < NumImaSlots) &&
		getSlotFabric(slot).claimDevice(dev, true)) return true;

	if (detected) { // We have a claim error if we got here.
		std::stringstream detail;
		detail<<"IMA"<<imaId()<<" device not claimed on"
			  <<" Switch Port["<<port<<"]";
		if (slot >= 0) detail<<"/Slot["<<slot<<"]";
		detail<<" device: "<<dev;
		//COSMOS_THROW(Cosmos::RuntimeError,"Phoenix::PciConfigurator Fabric error",detail.str());
		std::cout<<"** Phoenix::PciConfigurator Fabric error, "<<detail.str()<<std::endl;
	}

	// Not a direct connection, let our linkedIma try if it can.
	if ((_linkedIma) && _linkedIma->claimDevice(dev))
		return true;

	// Finally let each of the detected slots try.
	for(int i(1); i<NumImaSlots; ++i)
		if (getSlotFabric(i).hasClaims() && 
			getSlotFabric(i).claimDevice(dev, false))
			return true;

	return false; // Device not claimed.
}

//-----------------------------------------------------------------------------
// Register the PciFabric to the THCTL instrument it is part of.
//  This properly establishes the parent Instrument for the PciFabric.
//  It sets up the SlotLoadPorts for the other IMA module instruments.
//  It also provides the system access for the Fabric contents:
//    . The PlxRegister Buss's
//    . The various eeproms.
//    . The Plx device JTag interface.
bool PciFabricVTAP::registerToParent(Core::Instrument *thctl)
{
	if (!thctl) {
		_fabricState = ErrorNoThctl;
		return true;
	}

	CPInativeModule *cpinMod(dynamic_cast<CPInativeModule*>(&thctl->getBus()));
	if (!cpinMod) {
		std::stringstream detail;
		detail<<"IMA"<<imaId()<<" VTHCtl-VTMC not found for registration";
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "Phoenix::PciConfigurator Fabric error", detail.str());
	}
	const Core::InstrumentInfo &iInfo(thctl->getInstrInfo());
	updateInstrInfo(iInfo);       // First update our parent.
	thctl->registerModule(*this); // Then register to our parent instrument.
	if (!_imaEvents) 			// The THCTL must establish the IMA fabric on registration.
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "Phoenix::PciFabricVTAP Thctl registration error", "ImaEventFabric not found");

	_imaSwitch.getPci().updateInstrInfo(iInfo, "PlxIma");
	_imaCfgEep.updateInstrInfo(iInfo);

	// Then setup Slot SPI and LoadPort tables.
	_slotSpiPort = &cpinMod->allocateSpiPort(1); // Spi port1 is used for the SlotSpi interface.
	Core::RegisterBus &thcReg(thctl->getRegisterBusByName("Seg2")); // THC Fpga is on segBus2.
	for(int i(1); i<NumImaSlots; ++i) {
		ThcSlotLoadPort *ldPort(new ThcSlotLoadPort(iInfo, i-1, thcReg));
		ldPort -> setSpiShadow(*_slotSpiPort);
		setLoadPort(i, ldPort);
	}

	// Create and register the registerBus's for the PLX devices.
	cpinMod->registerRegBus(_imaSwitch.getRegisterBus());

	// Create/register the eeprom sections the Instrument.
	thctl->registerEeprom(*new Core::EepromSection(_imaCfgEep, "PlxImaConfig", PlxCfgStart, PlxCfgSize));
	thctl->registerEeprom(*new Core::EepromSection(_imaCfgEep, "PlxImaId",     PlxIdStart,  PlxIdSize));   
	thctl->registerEeprom(*new Core::EepromSection(_imaCfgEep, "PlxIma-Spare", PlxSpareStrt,PlxSpareSize));

	_fabricState = ValidThctl;		// registration complete, the Thctl is valid.
	return false;
}

//-----------------------------------------------------------------------------
namespace {
	unsigned int _extractSwitchErr(Core::Plx8734::PortDataTable &portErrs, int port, 
				       std::string &estr, Core::Plx8734 &sdev, unsigned int rcvrEcnt) {
		Core::Plx8734::PortDataTable::iterator itr(portErrs.find(port));
		if (itr == portErrs.end()) return 0;
		unsigned int err = itr->second;
		if (!err) return 0;
		// SPR 166299. We get occassional PCIe soft errors reported by 8734 port where a DPIN exists
		// Ignore them if they are correctable and not excessive in count
		if (((err & Core::TesterBus::ErrorStatus::SeverityMsk) == Core::TesterBus::ErrorStatus::InfoMsg)
		    && rcvrEcnt < 100)
		  return 0;
		itr->second = 0;		// Clear out err since we are handling it.
		sdev.getPci().getConfigSpace().createMsg(estr, (Core::PciDevice::ErrorMask)err, true);
		return err;
	}

	void readPlx8734RcvrErrs(Core::Register &reg, unsigned int *eCnt) {
		eCnt[0] = reg.read(0x00BF0); // Station 0, port0-3
		eCnt[1] = reg.read(0x04BF0); // Station 1, port4-7
		if (eCnt[0] != 0) reg.write(0x00BF0,0x01010101); // Clear the error counters.
		if (eCnt[1] != 0) reg.write(0x04BF0,0x01010101);
	}
	void addRcvrErrMsg(std::ostream &msg, unsigned int *eCnt, int port, int by16) {
		int idx = port / 4;
		if (idx > 1) return;
		unsigned int eval(eCnt[idx]);
		if (eval == 0) return;
		if (by16) {
			unsigned int fval = eval;
			eval &= 0x000000ff; // Lane 0-3 errors
			eval += (fval >>  8) && 0xff; // Lane 4-7 errors
			eval += (fval >> 16) && 0xff; // Lane 8-11 errors
			eval += (fval >> 24) && 0xff; // Lane 12-15 errors
		}
		else {
			eval >>= (port%4)*8;
			eval &= 0xff;
		}
		if (eval != 0) 
			msg<<",RcvrECnt="<<eval;
	}
}

bool PciFabricVTAP::checkAndClearStatus(Core::TesterBus::ErrorStatus &eStat)
{
	// Check all the PCI devices in the fabric for errors, including the slots.
	Core::Plx8734::PortDataTable switchErrs;
	std::string estr;
	bool err(false);
	int stat(0);
	unsigned int rcvrECnt[4];
	Core::HWContext hwc;
	Core::Register &reg(hwc.getRegister());
	{ // Check the IMA switch.
		_imaSwitch.hasError(0,&switchErrs,true);
		if (switchErrs.empty()) memset(rcvrECnt,0,sizeof(rcvrECnt));
		else {
			reg.setRegisterBus(_imaSwitch.getRegisterBus());
			readPlx8734RcvrErrs(reg, rcvrECnt);
		}
		// Check the CPU upstream port.
		if ((stat = _extractSwitchErr(switchErrs, IMA_ToCPU_Port, estr, _imaSwitch, rcvrECnt[0])) != 0) {
			std::stringstream msg; msg<<"THCTL:IMA["<<IMA_ToCPU_Port<<"]:CPU-PciErrs="<<estr; 
			addRcvrErrMsg(msg,rcvrECnt,IMA_ToCPU_Port,true);
			eStat.insertError(getSlotId(), stat, msg.str()); estr =""; err = true; }

		// Check the ImaLink port.
		if ((stat = _extractSwitchErr(switchErrs, IMA_ToLinkIma_Port, estr, _imaSwitch, rcvrECnt[0])) != 0) {
			std::stringstream msg; msg<<"THCTL:IMA["<<IMA_ToLinkIma_Port<<"]:Link-PciErrs="<<estr; 
			addRcvrErrMsg(msg,rcvrECnt,IMA_ToLinkIma_Port,true);
			eStat.insertError(getSlotId(), stat, msg.str()); estr =""; err = true; }

		// Check the THCTL CPI port.
		if ((stat = _extractSwitchErr(switchErrs, IMA_ToThctlCPI_Port, estr, _imaSwitch, rcvrECnt[0])) != 0) {
			std::stringstream msg; msg<<"THCTL:IMA["<<IMA_ToThctlCPI_Port<<"]:CPI-PciErrs="<<estr; 
			addRcvrErrMsg(msg,rcvrECnt,IMA_ToThctlCPI_Port,false);
			eStat.insertError(getSlotId(), stat, msg.str()); estr =""; err = true; }
		// Check the THCTL CPI.
		if ((stat = getThctlFabric().hasError(&estr,true)) != 0) {
			std::stringstream msg; msg<<"THCTL:CPI-PciErrs="<<estr; 
			eStat.insertError(getSlotId(), stat, msg.str()); estr =""; err = true; }

		// Check each switch slot.
		for(int slot(1), port(0); port < NumSwitchPorts; ++port)
			if ((slot = _imaSlots[port]) >= 0) { // Check for each slots errors.
				int sysSlot(slot + (getSlotId()&~31)); // Our slots are in the same 32 slot window as us.
				if ((stat = _extractSwitchErr(switchErrs, port, estr, _imaSwitch, rcvrECnt[port/4])) != 0) {
					std::stringstream msg; msg<<"THCTL:IMA["<<port<<"]:Slot-PciErrs="<<estr; 
					addRcvrErrMsg(msg,rcvrECnt,port,false);
					eStat.insertError(sysSlot, stat, msg.str()); estr =""; err = true; }
				if ((stat = getSlotFabric(slot).hasError(&estr,true)) != 0) { 
					std::stringstream msg; msg<<"Slot:Dev-PciErrs="<<estr; 
					eStat.insertError(sysSlot, stat, msg.str()); estr =""; err = true; }
			}
		
		// Grab any remaining unknown port errors.
		for(Core::Plx8734::PortDataTable::iterator itr(switchErrs.begin()), 
				eitr(switchErrs.end()); itr != eitr; ++itr) 
			if (itr->second != 0) {
				_imaSwitch.getPci().getConfigSpace().createMsg(estr, (Core::PciDevice::ErrorMask)itr->second, true);
				std::stringstream msg; msg<<"THCTL:IMA["<<itr->first<<"]:UNKNOWN-PciErrs="<<estr; 
				addRcvrErrMsg(msg,rcvrECnt,itr->first,false);
				eStat.insertError(getSlotId(), itr->second, msg.str()); estr =""; err = true; 
			}
	}
	return err;
}

void PciFabricVTAP::displayConfig(std::ostream &str, Core::ConfigDisplay::Flags flgs, 
							  const std::string &offs) const
{
	int mFlgs = flgs;
	int claimedSlots(0), validSlots(0);
	for(int i(1); i < NumImaSlots; ++i) {
		if (getSlotFabric(i).hasClaims()) ++claimedSlots;
		if (getSlotFabric(i).isValid()) ++validSlots;
	}

	if ((mFlgs & Core::ConfigDisplay::Config) ||
		(mFlgs & Core::ConfigDisplay::Extra)) {
		str<<offs<<getName()<<":IMA"<<imaId()<<" "<<_fStateName()
		   <<", ValidSlots="<<validSlots;
		if (claimedSlots != validSlots) str<<", ClaimedSlots="<<claimedSlots;

		str <<", Kernel="<<getVRev()<<std::endl;
	}
	std::string noffs(offs); noffs+="  ";
	if (mFlgs & Core::ConfigDisplay::Extra) {
		bool doRaw (mFlgs & Core::ConfigDisplay::Raw);
		_imaSwitch.displayConfig(str, doRaw, noffs);
		getThctlFabric().displayConfig(str, doRaw, noffs);
		for(int i(1); i < NumImaSlots; ++i)
			if (getSlotFabric(i).hasClaims()) 
				getSlotFabric(i).displayConfig(str, doRaw, noffs);
	}
	else if (mFlgs & Core::ConfigDisplay::Errors) {
		std::string estr;
		if (_imaSwitch.hasError(&estr)) { str<<noffs<<_imaSwitch<<", Errs:"<<estr<<std::endl; estr=""; }
		if (getThctlFabric().hasError(&estr)) { str<<noffs<<getThctlFabric()<<", Errs:"<<estr<<std::endl; estr=""; }
		if (claimedSlots>0)
			for(int i(1); i < NumImaSlots; ++i)
				if (getSlotFabric(i).hasError(&estr)) { 
					str<<noffs<<getSlotFabric(i)<<", Errs:"<<estr<<std::endl; 
					estr=""; 
				}
	}
}

//---------------------------------------------------------------------------
Phoenix::PciFabric::ConfigSpaceAccess PciFabricVTAP::locateConfigSpace(ClaimablePciDevice &dev)
{
    if (dev.isCPI()) 
        return ConfigSpaceAccess(dev.getInstrInfo().getInstr().getBus().findRegisterBus("CpiCfgBus"));
    else {
        if (dev.getBarSize(0) != 0) { // Switch Upstream port, handle offset here.
            if (dev.getPciId() == _imaSwitch.getPci().getPciId()) 
                return ConfigSpaceAccess(&_imaSwitch.getRegisterBus(), 0, 0xe00); // Port 0 is upstream port.
            else if (_linkedIma)
                return _linkedIma->locateConfigSpace(dev);
        }
        else {
            int cfgOffs(-1);
            if ((cfgOffs = _imaSwitch.getCfgSpaceOffset(dev)) >= 0)
                return ConfigSpaceAccess(&_imaSwitch.getRegisterBus(), cfgOffs, cfgOffs+0xe00);
            else if (_linkedIma)
                return _linkedIma->locateConfigSpace(dev);
        }
    }
    return ConfigSpaceAccess();
}

//---------------------------------------------------------------------------
//-----------------------------------------------------------------------------
PciFabricVTAP::GpioLoadPort::GpioLoadPort(Core::Plx8734 &plx, Core::SPI_Bus &spiBus):
  _p8734(plx), _spiBus(spiBus)
{
}

PciFabricVTAP::GpioLoadPort::~GpioLoadPort()
{
}

void PciFabricVTAP::GpioLoadPort::triggerLoad(Core::HWContext &hwc)
{
	if (!_p8734.hasDevice()) 
		return;				 // No PLX switch device, no bus / loadport to configure.

	_p8734.writeGPIO(hwc, GPIO_NCONFIG, GPIO_NCONFIG);  // Set Cfg (inactive)
	//	reg.write(PLX_GPIO_OUT, 0x00A0);      // Set Cfg (inactive)
	_p8734.setGPIOCtl(hwc, GPIO_NCONFIG, true); // Enable output drive on GPIO 5 (CPI config)
	//	reg.write(PLX_GPIO_DIR, 0x0800); // Enable output drive on GPIO 5 (CPI config)
	_p8734.writeGPIO(hwc, GPIO_NCONFIG, 0x00ll);  // Set Cfg low (Active)
	//	reg.write(PLX_GPIO_OUT, 0x0000);      // Set Cfg low (Active)
	Cosmos::MicroSecDelay::wait(20);      // 20us config pulse.
	_p8734.writeGPIO(hwc, GPIO_NCONFIG, GPIO_NCONFIG);  // Set Cfg (inactive)
	//	reg.write(PLX_GPIO_OUT, 0x00A0);      // Set Cfg (inactive)
	_p8734.setGPIOCtl(hwc, GPIO_NCONFIG, false); // Disable output
	//	reg.write(PLX_GPIO_DIR, 0);	           // Disable output.
	//	_p8734.writeGPIO(hwc, 0x37ll, 0x00ll);  // Zero out all bits.
	//	reg.write(PLX_GPIO_OUT, 0);            // Zero out all bits.
}

//-----------------------------------------------------------------------------
PciFabricVTAP::P8734_Spi::P8734_Spi(Core::Plx8734 &par, Cosmos::Mutex &mutex):
	SPI_Bus("PlxCodeSpi"), _p8734(par), _mutex(mutex), _speed(0), _mode(0)
{
}

PciFabricVTAP::P8734_Spi::~P8734_Spi()
{
}

bool PciFabricVTAP::P8734_Spi::hasError(Core::HWContext&, std::string*)
{
	return false;
}

void PciFabricVTAP::P8734_Spi::init (Core::HWContext &hwc, int mhz, Core::SPI_Bus::SpiMode mode)
{
	_speed = mhz;
	_mode  = mode;
	_p8734.writeGPIO(hwc, GPIO_CCLK | GPIO_CS, GPIO_CS);  // SPI control off, CS off.
	_p8734.setGPIOCtl(hwc, GPIO_ACC | GPIO_DOUT | GPIO_CCLK | GPIO_CS, true); // Drive Mux select[4], DOut[2], DCLk[1], CS_N[0].
	_p8734.writeGPIO(hwc, GPIO_ACC | GPIO_CCLK | GPIO_CS, GPIO_ACC | GPIO_CS); // Switch to GPIO Spi control, Clk 0, CS off.
	//	_p8734.writeGPIO(hwc, 0x13ll, 0x011ll);  // SPI control off, CS off.
	//	_p8734.setGPIOCtl(hwc, 0x17, true); // Drive Mux select[4], DOut[2], DCLk[1], CS_N[0].
	//	_p8734.writeGPIO(hwc, 0x13ll, 0x001ll); // Switch to GPIO Spi control, Clk 0, CS off.
}

void PciFabricVTAP::P8734_Spi::disable(Core::HWContext &hwc)
{
	_p8734.writeGPIO(hwc, GPIO_ACC | GPIO_CCLK | GPIO_CS, GPIO_ACC | GPIO_CS);  // Clock 0, CS Off.
	_p8734.writeGPIO(hwc, GPIO_ACC | GPIO_CCLK | GPIO_CS, GPIO_CS);  // SPI control off, CS off.
	_p8734.readGPIO(hwc, 0ll);
	_p8734.setGPIOCtl(hwc, GPIO_ACC | GPIO_DOUT | GPIO_CCLK | GPIO_CS, false); // Disable all output drive.
	_p8734.readGPIO(hwc, 0ll);

	//	_p8734.writeGPIO(hwc, 0x003ll, 0x001ll);  // Clock 0, CS Off.
	//	_p8734.writeGPIO(hwc, 0x013ll, 0x001ll);  // SPI control off, CS off.
	//	_p8734.readGPIO(hwc, 0ll);
	//	_p8734.setGPIOCtl(hwc, 0x17, false); // Disable all output drive.
	//	_p8734.readGPIO(hwc, 0ll);
}

void PciFabricVTAP::P8734_Spi::write(Core::HWContext &hwc, const unsigned char data[], int size, bool maintainCs)
{
	_p8734.writeGPIO(hwc, GPIO_ACC | GPIO_DOUT | GPIO_CCLK | GPIO_CS, GPIO_ACC | 0x00ll);  // Clock 0, CS on.
	for(int i(0); i < size; ++i) {
		for(int j(8), val(data[i]); --j >= 0; val <<= 1) {
			int dval((val&0x80) >> 6); // MSB first, DOUT is bit2 0x4.
			_p8734.writeGPIO(hwc, GPIO_ACC | GPIO_DOUT | GPIO_CCLK | GPIO_CS, GPIO_ACC | dval | 0x00ll);  // Clock 0,  Write bit, CS on.
			_p8734.writeGPIO(hwc, GPIO_ACC | GPIO_DOUT | GPIO_CCLK | GPIO_CS, GPIO_ACC | dval | GPIO_CCLK);  // Clock 1,  Write bit, CS on.

			//			int dval((val&0x80) >> 4); // MSB first, DOUT is bit3 0x8.
			//			_p8734.writeGPIO(hwc, 0x017ll, dval | 0x00ll);  // Clock 0,  Write bit, CS on.
			//			_p8734.writeGPIO(hwc, 0x017ll, dval | 0x02ll);  // Clock 1,  Write bit, CS on.
		}
	}
	if (!maintainCs) 
	        _p8734.writeGPIO(hwc, GPIO_ACC | GPIO_DOUT | GPIO_CCLK | GPIO_CS, GPIO_ACC | GPIO_CS);  // Clock 0, disable Cs.

	//	        _p8734.writeGPIO(hwc, GPIO_ACC | GPIO_DOUT | GPIO_CCLK | GPIO_CS, 0x01ll);  // Clock 0, disable Cs.
}

void PciFabricVTAP::P8734_Spi::read (Core::HWContext &hwc, unsigned char data[], int size, bool maintainCs) 
{
	_p8734.writeGPIO(hwc, GPIO_ACC | GPIO_DOUT | GPIO_CCLK | GPIO_CS, GPIO_ACC | GPIO_CCLK);  // Clock 1, CS on.
	for(int i(0); i < size; ++i) {
		unsigned char val(0);
		for(int j(8); --j >= 0; ) {
		        _p8734.writeGPIO(hwc, GPIO_ACC | GPIO_DOUT | GPIO_CCLK | GPIO_CS, GPIO_ACC | GPIO_CCLK);  // Clock 1, CS on.
			_p8734.writeGPIO(hwc, GPIO_ACC | GPIO_DOUT | GPIO_CCLK | GPIO_CS, GPIO_ACC | 0x00ll);  // Clock 0,  CS on, Data outputs on falling edge.
			_p8734.writeGPIO(hwc, GPIO_ACC | GPIO_DOUT | GPIO_CCLK | GPIO_CS, GPIO_ACC | 0x00ll);  // Dummy delay for read.

			//		        _p8734.writeGPIO(hwc, 0x017ll, 0x02ll);  // Clock 1, CS on.
			//			_p8734.writeGPIO(hwc, 0x017ll, 0x00ll);  // Clock 0,  CS on, Data outputs on falling edge.
			//			_p8734.writeGPIO(hwc, 0x017ll, 0x00ll);  // Dummy delay for read.
			val <<= 1; // MSB first, DIN is bit1, 0x1
			int rv(_p8734.readGPIO(hwc, GPIO_DIN));  // read data
			val |= (rv >> 2) & 1;

			//			int rv(_p8734.readGPIO(hwc, 0x08));  // read data
			//			val |= (rv >> 3) & 1;

			//			int rv(_p8734.readGPIO(hwc, 0x08ll));  // read data
			//			val |= (rv >> 3) & 1;
		}
		data[i] = val;
	}
	if (!maintainCs) 
	        _p8734.writeGPIO(hwc, GPIO_ACC | GPIO_DOUT | GPIO_CCLK | GPIO_CS, GPIO_ACC | GPIO_CS);  // Clock 0, disable Cs.
}

//-----------------------------------------------------------------------------
