/*************************************************************************\    
* (c) Copyright 2010-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "PciFabricDmdx.h" // Assure can compile standalone.
#include "config/infrastructures/PhxInfrastruc/databus/CPInModule.h"
#include "core/instrument_generic/generic/Instrument.h"
#include "cosmos/cosmlib/string_util/OStreamFlags.h"
#include <fstream>

using namespace LTXC;
using Phoenix::PciFabric;
using Phoenix::PciFabricDmdx;

namespace {
	// Null reference for all to use when needed.
	const Core::InstrumentInfo &_nullIInfo(Core::InstrumentInfo::getNullInfo());
	//-------------------------------------------------------------
	// THCTL physical layout structure for the Plx8664 ports.
	enum {
		IMA_ToCPU_Port= 0,
		IMA_ToLinkIma_Port= 4,
		IMA_ToLoSlots_Port= 16,
		IMA_ToUpSlots_Port= 20,
		UP_ToThctlSpi_Port= 19, // Upper Plx8664 Port# where Plx8112 (SpiBridge) is wired
		UP_ToThctlCPI_Port= 18, // Upper Plx8664 Port# where THCtl-CPIn is wired
		UP_ToIMA_Port= 20,      // Upper Plx8664 Port# where upstream IMA switch is wired
		LO_ToIMA_Port= 20,      // Lower Plx8664 Port# where upstream IMA switch is wired
		NumImaSimDevices= 31,
		NumSwitchPorts = 24,
        NumImaSlots = 20,  // Allow slots 20-29 for virtual slots.
        ThctlImaSlot = 30
	};
	// Table of switch[port#] == instrument slot#
	// Plx8664 Stations:|-Station0--|-Station1--|-Station2--|-Station3--|-Station4--|-Station5--|
	int _loSlots[NumSwitchPorts] = { 
		-1,-1, 0, 1, 5, 4, 3, 2,-1,-1,-1,-1,-1,-1,-1,-1, 6, 7, 8, 9,-2,-2,-2,-2}; // Lower Switch
	int _upSlots[NumSwitchPorts] = { 
		10,11,12,13,17,16,15,14,-1,-1,-1,-1,-1,-1,-1,-1,18,19,-3,-4,-2,-2,-2,-2}; // Upper Switch
	// -1=NA, -2=CPU, -3=THCTL-CPI, -4=THCTL-Spi
	unsigned int _adjustIndex(int port) {
		if (port < 8) return port;
		return port - 8;
	}
	unsigned int _findIndex(int *tbl, int slot) {
		for(int port(0); port < 24; ++port)
			if (tbl[port] == slot) return _adjustIndex(port);
		return 24;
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
PciFabricDmdx::PciFabricDmdx():Phoenix::PciFabric(Cosmos::BitMask("0-19")),
	_spiCfgBus(_spiBridge,false),
	_imaCfgEep(_nullIInfo, PlxCfgEepSize, _imaSwitch),
	_upCfgEep (_nullIInfo, PlxCfgEepSize, _upSwitch),
	_loCfgEep (_nullIInfo, PlxCfgEepSize, _loSwitch),
	_spiCfgEep(_nullIInfo, "SpiBdg:Eep", _spiCfgBus, PlxCfgEepSize),
	_thctlLoadPort(_spiBridge)
			       //	_slotSpiPort(0)
{
	getThctlFabric().finalizeConstruction(*this, ThctlImaSlot);
  	getThctlFabric().setLoadPort(_thctlLoadPort);
}

unsigned PciFabricDmdx::getThctlInstrSlot()
{
    return ThctlImaSlot;
}

const std::string &PciFabricDmdx::getThctlInstrName() 
{
    static const std::string iName("THCTL");
    return iName;
}

//-----------------------------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------------------
namespace {
    int simFillFabric(struct _PHX_ENUM_PARMS *arr, int size, int index, int imaId) {
        using namespace Phoenix;
        if (!arr || (index+NumImaSimDevices >= size)) return index;
        struct _PHX_ENUM_PARMS *parms(&arr[index]);

        int bus = (imaId*NumImaSimDevices)+6-imaId;
        //** IMA Switch = 4 entries. **************************************
        ClaimablePciDevice::fillParms(parms, ClaimablePciDevice::ImaSwitch, bus*32, true);
        parms->sbus = bus+1;
        parms++;

        ClaimablePciDevice::fillParms(parms, ClaimablePciDevice::ImaSwitch, IMA_ToLinkIma_Port);
        parms->bus  = bus+1;
        parms->sbus = bus+30;
        parms++;

        ClaimablePciDevice::fillParms(parms, ClaimablePciDevice::ImaSwitch, IMA_ToLoSlots_Port);
        parms->bus  = bus+1;
        parms->sbus = bus+16;
        parms++;

        ClaimablePciDevice::fillParms(parms, ClaimablePciDevice::ImaSwitch, IMA_ToUpSlots_Port);
        parms->bus  = bus+1;
        parms->sbus = bus+2;
        parms++;

        //** Low Switch = 13 (1+12) entries. ******************************
        ClaimablePciDevice::fillParms(parms, ClaimablePciDevice::SlotSwitch, (bus+16)*32, true);
        parms->sbus = bus+17;
        parms++;
        for(int port=0; port < 12; ++port) {
            ClaimablePciDevice::fillParms(parms, ClaimablePciDevice::SlotSwitch, port+(port>7?8:0));
            parms->bus  = bus+17;
            parms->sbus = bus+29-port;
            parms++;
        }

        //** Hi  Switch = 13 (1+12) entries. ******************************
        ClaimablePciDevice::fillParms(parms, ClaimablePciDevice::SlotSwitch, (bus+2)*32, true);
        parms->sbus = bus+3;
        parms++;
        for(int port=0; port < 12; ++port) {
            ClaimablePciDevice::fillParms(parms, ClaimablePciDevice::SlotSwitch, port+(port>7?8:0));
            parms->bus  = bus+3;
            parms->sbus = bus+15-port;
            parms++;
        }
        //** Spi Bridge 1 entry. *****************************************
        ClaimablePciDevice::fillParms(parms, ClaimablePciDevice::BridgeDev, (bus+4)*32, true);
        return index+= NumImaSimDevices;
    }

    int simFillCPI(struct _PHX_ENUM_PARMS *arr, int size, int index, int imaSlot, int imaId, const Core::InstrumentId *id) {
        using namespace Phoenix;
        bool isImaSlot((imaSlot >= 0) && (imaSlot < NumImaSlots));
        if (imaSlot == ThctlImaSlot) isImaSlot = true;
        if (!arr || !isImaSlot || (index >= size)) return index;

        struct _PHX_ENUM_PARMS *parms(&arr[index]);
        int devId(0);
        if (id) 
            if (!id->serialNum().empty()) // Pull CPI Id code out of SerialNumber in sim mode. 
                devId = strtol(id->serialNum().c_str(), 0, 0);

        ClaimablePciDevice::fillParms(parms, ClaimablePciDevice::CPInDevice, 0, true, devId);
        int bus = (imaId*NumImaSimDevices)+6-imaId;	// Compute bus#.
        if      (imaSlot < 10)          parms->bus = bus+29-_findIndex(_loSlots, imaSlot);
        else if (imaSlot < NumImaSlots) parms->bus = bus+15-_findIndex(_upSlots, imaSlot);
        else                            parms->bus = bus+15-_adjustIndex(UP_ToThctlCPI_Port);
        return index+1;
    }
}

void PciFabricDmdx::stuffSimSystemInfo(const CpiDevTree::SimIDTable &simTbl, const Cosmos::BitMask& imaMap)
{
    CpiDevTree &dTree(CpiDevTree::Reference());
    if (dTree.hasDriver()) return; // Cannot reload table if on HW.

	PHX_ENUM_LIST simPci {}; // Build sim list of Phx handled Pci devices.
	simPci.numInst = simTbl.size() + (NumImaSimDevices * imaMap.numBits()); // Num Entries includes fabric devices.
	simPci.instList = new PHX_ENUM_PARMS[simPci.numInst]{};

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
					 "Phoenix::CpiDevTree simTable pointer over-run encountered.", "");
	}
	simPci.numInst = used; // Shrink to used size.
    dTree.stuffSimPciInfo(simPci, CpiDevTree::SysMap); // Stuff the map for simulation.
    delete [] simPci.instList; // Done with pci info.
}

//----------------------------------------------------------------------
// Claims the Hard-IP Switch and Bridge devices on the THCTL.
PciFabric::ClaimType PciFabricDmdx::claimFabric(ClaimablePciDevice &dev)
{
	if (dev.isClaimed()) return Claimed; // Already claimed, move to next.

	if (!_imaSwitch.hasDevice() && (dev.getType() == ClaimablePciDevice::ImaSwitch)) {
		// Claim this IMA switch as ours.
		_imaSwitch.updateDevice(*dev.claim());
		return Claimed;
	}

	int port(_imaSwitch.findConnectedPort(dev));
	if (port < 0) { // Not an Ima switch connection.
		// Check for our spiBridge.
		port = _upSwitch.findConnectedPort(dev);
		if ((dev.getType() == ClaimablePciDevice::BridgeDev) && 
			!_spiBridge.hasDevice() && (port == UP_ToThctlSpi_Port)) {
			_spiBridge.updateDevice(*dev.claim()); // Found our 8112 SpiBridge.
			return Claimed;
		}
		// Not ours, let our linked Ima try if it exists.
		if (_linkedIma) return _linkedIma->claimFabric(dev);
		// Not part of our fabric.
		if (dev.getType() == ClaimablePciDevice::ImaSwitch) return FreeImaSwitch;
		return NotClaimed;
	}
	if ((port == IMA_ToLoSlots_Port) && !_loSwitch.hasDevice() &&
		(dev.getType() == ClaimablePciDevice::SlotSwitch)) { // Lower switch.
		_loSwitch.updateDevice(*dev.claim());
		return Claimed;
	}
	if ((port == IMA_ToUpSlots_Port) && !_upSwitch.hasDevice() &&
		(dev.getType() == ClaimablePciDevice::SlotSwitch)) { // Upper switch.
		_upSwitch.updateDevice(*dev.claim());
		return Claimed;
	}
	if ((_linkedIma == 0) && (dev.getType() == ClaimablePciDevice::ImaSwitch)) {
		_linkedIma = new PciFabricDmdx(); // Found a Linked Ima, create a new fabric module.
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
	bool _checkGpio(Core::HWContext &hwc, Core::Plx8664 &plxSw, std::ostream *ostr, const std::string &name) {
		if (!plxSw.hasDevice()) return true; // Must have a device to check for error.
		if (hwc.isSimMode()) return true; // Sim mode is always correct.
		const Cosmos::ulong64 pat1(0x0000055550000000LL);
		const Cosmos::ulong64 pat2(0x000002aaa8000000LL);
		const Cosmos::ulong64 igrp(0x000007f800000000LL);
		const Cosmos::ulong64 ogrp(0x00000007f8000000LL);

		plxSw.setGPIOCtl(hwc, igrp, 0); // Input
		plxSw.setGPIOCtl(hwc, ogrp, 1); // Output
		plxSw.writeGPIO(hwc,  ogrp, pat1);
		Cosmos::ulong64 val1 = plxSw.readGPIO(hwc, igrp);
		Cosmos::ulong64 exp1 = pat1 & igrp;
		plxSw.writeGPIO(hwc,  ogrp, pat2);
		Cosmos::ulong64 val2 = plxSw.readGPIO(hwc, igrp);
		Cosmos::ulong64 exp2 = pat2 & igrp;
		bool good((val1 == exp1) && (val2 == exp2));
		if (ostr && !good)
			*ostr<<", "<<name<<"Plx("<<std::hex<<val1<<getcond(val1==exp1)<<exp1
				 <<" && "<<val2<<getcond(val2==exp2)<<exp2<<")";
		return good;
	}
}

bool PciFabricDmdx::validFabric()
{
  if (_fabricState == PciFabric::Init) {
		bool err(!_imaSwitch.hasDevice() ||
				 !_upSwitch.hasDevice());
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

bool PciFabricDmdx::displayFabricError(std::ostream &ostr, bool finalState)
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
	int err(false);
	if (!_upSwitch.hasDevice())  { detail<<"Upper"; err = true; }
	if (!_loSwitch.hasDevice())  { detail<<(err?"/":"")<<" Lower"; err = true; }
	if (err) detail<<"-Switch";
	if (!_spiBridge.hasDevice()) { detail<<(err?" &":"")<<" Spi-Bridge"; err = true; }
	if (err) detail<<" not detected";

	detail<<std::hex;
	bool gerr(false);
	Core::HWContext hwc;
	gerr |= !_checkGpio(hwc,_imaSwitch,&detail,"Ima");
	gerr |= !_checkGpio(hwc,_upSwitch, &detail,"Up");
	gerr |= !_checkGpio(hwc,_loSwitch, &detail,"Lo");
	if (gerr) detail<<" GPIO Wr/Rd errors detected";
	//COSMOS_THROW(Cosmos::RuntimeError, "Phoenix::PciConfigurator Fabric error", detail.str());
	ostr<<"** Phoenix::PciConfigurator Fabric error, "<<detail.str()<<std::endl;

	if (_imaSwitch.hasDevice()) ostr<<"Ima= "<<_imaSwitch.getPci()<<std::endl;
	if (_upSwitch.hasDevice())  ostr<<"Upp= "<<_upSwitch.getPci()<<std::endl;
	if (_loSwitch.hasDevice())  ostr<<"Low= "<<_loSwitch.getPci()<<std::endl;
	if (_spiBridge.hasDevice()) ostr<<"Spi= "<<_spiBridge.getPci()<<std::endl;
	return true;
}

//----------------------------------------------------------------------
// Claims the seperate Instrument devices based on SlotSwitch port referenced.
bool PciFabricDmdx::claimDevice(ClaimablePciDevice &dev)
{
	if (dev.isClaimed()) return true; // Device is claimed, nothing to do.

	// First let our switches see if they can claim the device.
	int slot(-1);
	int detected(false);
	int port(_loSwitch.findConnectedPort(dev));
	if (port >= 0) {
		detected = true;
		if (port < 24) slot = _loSlots[port];
	}
	else {
		port = _upSwitch.findConnectedPort(dev);
		if (port >= 0) {
			detected = true;
			if ((port == UP_ToThctlCPI_Port) && 
				(dev.getType() == ClaimablePciDevice::CPInDevice)) { // Thctl CPIn device.
				if (getThctlFabric().claimDevice(dev, true)) return true;
			}
			if (port < 24) slot = _upSlots[port];
		}
	}
	if ((slot >= 0) && (slot < NumImaSlots) &&
		getSlotFabric(slot).claimDevice(dev, true)) return true;

	if (detected) { // We have a claim error if we got here.
		std::stringstream detail;
		detail<<"IMA"<<imaId()<<" device not claimed on "
			  <<((_loSwitch.findConnectedPort(dev)>=0)?"Lower":"Upper")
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
	for(int i(0); i<NumImaSlots; ++i)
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
bool PciFabricDmdx::registerToParent(Core::Instrument *thctl)
{
	if (!thctl) {
		_fabricState = ErrorNoThctl;
		return true;
	}

	CPInModule *cpinMod(dynamic_cast<CPInModule*>(&thctl->getBus()));
	if (!cpinMod) {
		std::stringstream detail;
		detail<<"IMA"<<imaId()<<" THCtl-CPIn not found for registration";
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "Phoenix::PciConfigurator Fabric error", detail.str());
	}
	const Core::InstrumentInfo &iInfo(thctl->getInstrInfo());
	updateInstrInfo(iInfo);       // First update our parent.
	thctl->registerModule(*this); // Then register to our parent instrument.
	if (!_imaEvents) 			// The THCTL must establish the IMA fabric on registration.
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "Phoenix::PciFabricDmdx Thctl registration error", "ImaEventFabric not found");

	_imaSwitch.getPci().updateInstrInfo(iInfo, "PlxIma");
	_upSwitch .getPci().updateInstrInfo(iInfo, "PlxUp");
	if (_loSwitch.hasDevice())  _loSwitch .getPci().updateInstrInfo(iInfo, "PlxLo");
	if (_spiBridge.hasDevice()) _spiBridge.getPci().updateInstrInfo(iInfo, "PlxSpi");
	_imaCfgEep.updateInstrInfo(iInfo);
	_upCfgEep .updateInstrInfo(iInfo);
	_loCfgEep .updateInstrInfo(iInfo);
	_spiCfgEep.updateInstrInfo(iInfo);

	// Then setup Slot SPI and LoadPort tables.
	_slotSpiPort = &cpinMod->allocateSpiPort(1); // Spi port1 is used for the SlotSpi interface.
	Core::RegisterBus &thcReg(thctl->getRegisterBusByName("Seg2")); // THC Fpga is on segBus2.
	for(int i(0); i<NumImaSlots; ++i) {
		ThcSlotLoadPort *ldPort(new ThcSlotLoadPort(iInfo, i, thcReg));
		ldPort -> setSpiShadow(*_slotSpiPort);
		setLoadPort(i, ldPort);
	}

	// Create and register the registerBus's for the PLX devices.
	cpinMod->registerRegBus(_imaSwitch.getRegisterBus());
	cpinMod->registerRegBus(_upSwitch.getRegisterBus());
	if (_loSwitch.hasDevice())  cpinMod->registerRegBus(_loSwitch.getRegisterBus());
	if (_spiBridge.hasDevice()) cpinMod->registerRegBus(_spiBridge.getRegisterBus());

	//Fill in the JTag device chain objects of the PlxFabric.
	Core::JTagPort &jtag(cpinMod->getJTagPort("JTag1_0"));
	new Core::JTagDevice(jtag, "IMA",   2, Core::Plx8664::getJTagDevControl());
	new Core::JTagDevice(jtag, "Upper", 3, Core::Plx8664::getJTagDevControl());
	new Core::JTagDevice(jtag, "Lower", 4, Core::Plx8664::getJTagDevControl());
	new Core::JTagDevice(jtag, "SPIbr", 5, Core::Plx8112::getJTagDevControl());

	// Create/register the eeprom sections the Instrument.
	thctl->registerEeprom(*new Core::EepromSection(_imaCfgEep, "PlxImaConfig", PlxCfgStart, PlxCfgSize));
	thctl->registerEeprom(*new Core::EepromSection(_imaCfgEep, "PlxImaId",     PlxIdStart,  PlxIdSize));   
	thctl->registerEeprom(*new Core::EepromSection(_imaCfgEep, "PlxIma-Spare", PlxSpareStrt,PlxSpareSize));
	thctl->registerEeprom(*new Core::EepromSection(_upCfgEep,  "PlxUpConfig",  PlxCfgStart, PlxCfgSize));  
	thctl->registerEeprom(*new Core::EepromSection(_upCfgEep,  "PlxUpId",      PlxIdStart,  PlxIdSize));   
	thctl->registerEeprom(*new Core::EepromSection(_upCfgEep,  "PlxUp-Spare",  PlxSpareStrt,PlxSpareSize));
	thctl->registerEeprom(*new Core::EepromSection(_loCfgEep,  "PlxLoConfig",  PlxCfgStart, PlxCfgSize));  
	thctl->registerEeprom(*new Core::EepromSection(_loCfgEep,  "PlxLoId",      PlxIdStart,  PlxIdSize));   
	thctl->registerEeprom(*new Core::EepromSection(_loCfgEep,  "PlxLo-Spare",  PlxSpareStrt,PlxSpareSize));
	thctl->registerEeprom(*new Core::EepromSection(_spiCfgEep, "PlxSpiConfig", PlxCfgStart, PlxCfgSize));  
	thctl->registerEeprom(*new Core::EepromSection(_spiCfgEep, "PlxSpiId",     PlxIdStart,  PlxIdSize));   
	thctl->registerEeprom(*new Core::EepromSection(_spiCfgEep, "PlxSpi-Spare", PlxSpareStrt,PlxSpareSize));

	_fabricState = ValidThctl;		// registration complete, the Thctl is valid.
	return false;
}

//-----------------------------------------------------------------------------
namespace {
	unsigned int _extractSwitchErr(Core::Plx8664::PortDataTable &portErrs, int port, 
								   std::string &estr, Core::Plx8664 &sdev) {
		Core::Plx8664::PortDataTable::iterator itr(portErrs.find(port));
		if (itr == portErrs.end()) return 0;
		unsigned int err = itr->second;
		if (!err) return 0;
		itr->second = 0;		// Clear out err since we are handling it.
		sdev.getPci().getConfigSpace().createMsg(estr, (Core::PciDevice::ErrorMask)err, true);
		return err;
	}

	void readPlx8664RcvrErrs(Core::Register &reg, unsigned int *eCnt) {
		eCnt[0] = reg.read(0x00248); // Station 0, port0-3
		eCnt[1] = reg.read(0x04248); // Station 1, port4-7
		eCnt[2] = reg.read(0x10248); // Station 4, port16-19
		eCnt[3] = reg.read(0x14248); // Station 5, port20-23
		if (eCnt[0] != 0) reg.write(0x00248,0x01010101); // Clear the error counters.
		if (eCnt[1] != 0) reg.write(0x04248,0x01010101);
		if (eCnt[2] != 0) reg.write(0x10248,0x01010101);
		if (eCnt[3] != 0) reg.write(0x14248,0x01010101);
	}
	void addRcvrErrMsg(std::ostream &msg, unsigned int *eCnt, int port, int by16) {
		int idx = port / 4;
		if (idx >= 2) idx -= 2;	// Skip station 2,3 Lanes8-15.
		if (idx > 3) return;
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

bool PciFabricDmdx::checkAndClearStatus(Core::TesterBus::ErrorStatus &eStat)
{
	// Check all the PCI devices in the fabric for errors, including the slots.
	Core::Plx8664::PortDataTable switchErrs;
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
			readPlx8664RcvrErrs(reg, rcvrECnt);
		}
		// Check the CPU upstream port.
		if ((stat = _extractSwitchErr(switchErrs, IMA_ToCPU_Port, estr, _imaSwitch)) != 0) {
			std::stringstream msg; msg<<"THCTL:IMA["<<IMA_ToCPU_Port<<"]:CPU-PciErrs="<<estr; 
			addRcvrErrMsg(msg,rcvrECnt,IMA_ToCPU_Port,true);
			eStat.insertError(getSlotId(), stat, msg.str()); estr =""; err = true; }

		// Check the ImaLink port.
		if ((stat = _extractSwitchErr(switchErrs, IMA_ToLinkIma_Port, estr, _imaSwitch)) != 0) {
			std::stringstream msg; msg<<"THCTL:IMA["<<IMA_ToLinkIma_Port<<"]:Link-PciErrs="<<estr; 
			addRcvrErrMsg(msg,rcvrECnt,IMA_ToLinkIma_Port,true);
			eStat.insertError(getSlotId(), stat, msg.str()); estr =""; err = true; }

		// Check the UP switch port.
		if ((stat = _extractSwitchErr(switchErrs, IMA_ToUpSlots_Port, estr, _imaSwitch)) != 0) {
			std::stringstream msg; msg<<"THCTL:IMA["<<IMA_ToUpSlots_Port<<"]:UP-PciErrs="<<estr; 
			addRcvrErrMsg(msg,rcvrECnt,IMA_ToUpSlots_Port,true);
			eStat.insertError(getSlotId(), stat, msg.str()); estr =""; err = true; }

		// Check the LO switch port.
		if ((stat = _extractSwitchErr(switchErrs, IMA_ToLoSlots_Port, estr, _imaSwitch)) != 0) {
			std::stringstream msg; msg<<"THCTL:IMA["<<IMA_ToLoSlots_Port<<"]:LO-PciErrs="<<estr; 
			addRcvrErrMsg(msg,rcvrECnt,IMA_ToLoSlots_Port,true);
			eStat.insertError(getSlotId(), stat, msg.str()); estr =""; err = true; }

		// Grab any remaining unknown port errors.
		for(Core::Plx8664::PortDataTable::iterator itr(switchErrs.begin()), 
				eitr(switchErrs.end()); itr != eitr; ++itr) 
			if (itr->second != 0) {
				_imaSwitch.getPci().getConfigSpace().createMsg(estr, (Core::PciDevice::ErrorMask)itr->second, true);
				std::stringstream msg; msg<<"THCTL:IMA["<<itr->first<<"]:UNKNOWN-PciErrs="<<estr; 
				addRcvrErrMsg(msg,rcvrECnt,itr->first,false);
				eStat.insertError(getSlotId(), itr->second, msg.str()); estr =""; err = true; 
			}
	}
	{ // Check the UP switch.
		_upSwitch.hasError(0,&switchErrs,true);
		if (switchErrs.empty()) memset(rcvrECnt,0,sizeof(rcvrECnt));
		else {
			reg.setRegisterBus(_upSwitch.getRegisterBus());
			readPlx8664RcvrErrs(reg, rcvrECnt);
		}
		// Check the CPU upstream port.
		if ((stat = _extractSwitchErr(switchErrs, UP_ToIMA_Port, estr, _upSwitch)) != 0) {
			std::stringstream msg; msg<<"THCTL:UP["<<UP_ToIMA_Port<<"]:IMA-PciErrs="<<estr; 
			addRcvrErrMsg(msg,rcvrECnt,UP_ToIMA_Port,true);
			eStat.insertError(getSlotId(), stat, msg.str()); estr =""; err = true; }
		if ((stat = _extractSwitchErr(switchErrs, UP_ToThctlSpi_Port, estr, _upSwitch)) != 0) {
			std::stringstream msg; msg<<"THCTL:UP["<<UP_ToThctlSpi_Port<<"]:Spi-PciErrs="<<estr; 
			addRcvrErrMsg(msg,rcvrECnt,UP_ToThctlSpi_Port,false);
			eStat.insertError(getSlotId(), stat, msg.str()); estr =""; err = true; }
		if ((stat = _extractSwitchErr(switchErrs, UP_ToThctlCPI_Port, estr, _upSwitch)) != 0) {
			std::stringstream msg; msg<<"THCTL:UP["<<UP_ToThctlCPI_Port<<"]:CPI-PciErrs="<<estr; 
			addRcvrErrMsg(msg,rcvrECnt,UP_ToThctlCPI_Port,false);
			eStat.insertError(getSlotId(), stat, msg.str()); estr =""; err = true; }
		// Check the THCTL SPI bridge.
		if ((stat = _spiBridge.hasError(&estr,true)) != 0) {
			std::stringstream msg; msg<<"THCTL:Spi-PciErrs="<<estr; 
			eStat.insertError(getSlotId(), stat, msg.str()); estr =""; err = true; }
		// Check the THCTL CPI.
		if ((stat = getThctlFabric().hasError(&estr,true)) != 0) {
			std::stringstream msg; msg<<"THCTL:CPI-PciErrs="<<estr; 
			eStat.insertError(getSlotId(), stat, msg.str()); estr =""; err = true; }

		// Check each UPswitch slot.
		for(int slot(0), port(0); port < NumSwitchPorts; ++port)
			if ((slot = _upSlots[port]) >= 0) { // Check for each slots errors.
				int sysSlot(slot + (getSlotId()&~31)); // Our slots are in the same 32 slot window as us.
				if ((stat = _extractSwitchErr(switchErrs, port, estr, _upSwitch)) != 0) {
					std::stringstream msg; msg<<"THCTL:UP["<<port<<"]:Slot-PciErrs="<<estr; 
					addRcvrErrMsg(msg,rcvrECnt,port,false);
					eStat.insertError(sysSlot, stat, msg.str()); estr =""; err = true; }
				if ((stat = getSlotFabric(slot).hasError(&estr,true)) != 0) { 
					std::stringstream msg; msg<<"Slot:Dev-PciErrs="<<estr; 
					eStat.insertError(sysSlot, stat, msg.str()); estr =""; err = true; }
			}
		
		// Grab any remaining unknown port errors.
		for(Core::Plx8664::PortDataTable::iterator itr(switchErrs.begin()), 
				eitr(switchErrs.end()); itr != eitr; ++itr) 
			if (itr->second != 0) {
				_upSwitch.getPci().getConfigSpace().createMsg(estr, (Core::PciDevice::ErrorMask)itr->second, true);
				std::stringstream msg; msg<<"THCTL:UP["<<itr->first<<"]:UNKNOWN-PciErrs="<<estr; 
				addRcvrErrMsg(msg,rcvrECnt,itr->first,false);
				eStat.insertError(getSlotId(), itr->second, msg.str()); estr =""; err = true; 
			}
	}
	if (_loSwitch.hasDevice()) { // Check the LO switch.
		_loSwitch.hasError(0,&switchErrs,true);
		if (switchErrs.empty()) memset(rcvrECnt,0,sizeof(rcvrECnt));
		else {
			reg.setRegisterBus(_loSwitch.getRegisterBus());
			readPlx8664RcvrErrs(reg, rcvrECnt);
		}
		// Check the CPU upstream port.
		if ((stat = _extractSwitchErr(switchErrs, LO_ToIMA_Port, estr, _loSwitch)) != 0) {
			std::stringstream msg; msg<<"THCTL:LO["<<LO_ToIMA_Port<<"]:IMA-PciErrs="<<estr; 
			addRcvrErrMsg(msg,rcvrECnt,LO_ToIMA_Port,true);
			eStat.insertError(getSlotId(), stat, msg.str()); estr =""; err = true; }

		// Check each LOswitch slot.
		for(int slot(0), port(0); port < NumSwitchPorts; ++port)
			if ((slot = _loSlots[port]) >= 0) { // Check for each slots errors.
				int sysSlot(slot + (getSlotId()&~31)); // Our slots are in the same 32 slot window as us.
				if ((stat = _extractSwitchErr(switchErrs, port, estr, _loSwitch)) != 0) {
					std::stringstream msg; msg<<"THCTL:LO["<<port<<"]:Slot-PciErrs="<<estr; 
					addRcvrErrMsg(msg,rcvrECnt,port,false);
					eStat.insertError(sysSlot, stat, msg.str()); estr =""; err = true; }
				if ((stat = getSlotFabric(slot).hasError(&estr,true)) != 0) { 
					std::stringstream msg; msg<<"Slot:Dev-PciErrs="<<estr; 
					eStat.insertError(sysSlot, stat, msg.str()); estr =""; err = true; }
			}
		
		// Grab any remaining unknown port errors.
		for(Core::Plx8664::PortDataTable::iterator itr(switchErrs.begin()),
				eitr(switchErrs.end()); itr != eitr; ++itr) 
			if (itr->second != 0) {
				_loSwitch.getPci().getConfigSpace().createMsg(estr, (Core::PciDevice::ErrorMask)itr->second, true);
				std::stringstream msg; msg<<"THCTL:LO["<<itr->first<<"]:UNKNOWN-PciErrs="<<estr; 
				addRcvrErrMsg(msg,rcvrECnt,itr->first,false);
				eStat.insertError(getSlotId(), itr->second, msg.str()); estr =""; err = true; 
			}
	}
	return err;
}

void PciFabricDmdx::displayConfig(std::ostream &str, Core::ConfigDisplay::Flags flgs, 
							  const std::string &offs) const
{
	int mFlgs = flgs;
	int claimedSlots(0), validSlots(0);
	for(int i(0); i < NumImaSlots; ++i) {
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
		_upSwitch .displayConfig(str, doRaw, noffs);
		_loSwitch .displayConfig(str, doRaw, noffs);
		_spiBridge.displayConfig(str, doRaw, noffs);
		getThctlFabric().displayConfig(str, doRaw, noffs);
		for(int i(0); i < NumImaSlots; ++i)
			if (getSlotFabric(i).hasClaims()) 
				getSlotFabric(i).displayConfig(str, doRaw, noffs);
	}
	else if (mFlgs & Core::ConfigDisplay::Errors) {
		std::string estr;
		if (_imaSwitch.hasError(&estr)) { str<<noffs<<_imaSwitch<<", Errs:"<<estr<<std::endl; estr=""; }
		if (_upSwitch .hasError(&estr)) { str<<noffs<<_upSwitch <<", Errs:"<<estr<<std::endl; estr=""; }
		if (_loSwitch .hasError(&estr)) { str<<noffs<<_loSwitch <<", Errs:"<<estr<<std::endl; estr=""; }
		if (_spiBridge.hasError(&estr)) { str<<noffs<<_spiBridge<<", Errs:"<<estr<<std::endl; estr=""; }
		if (getThctlFabric().hasError(&estr)) { str<<noffs<<getThctlFabric()<<", Errs:"<<estr<<std::endl; estr=""; }
		if (claimedSlots>0)
			for(int i(0); i < NumImaSlots; ++i)
				if (getSlotFabric(i).hasError(&estr)) { 
					str<<noffs<<getSlotFabric(i)<<", Errs:"<<estr<<std::endl; 
					estr=""; 
				}
	}
}

//---------------------------------------------------------------------------
Phoenix::PciFabric::ConfigSpaceAccess PciFabricDmdx::locateConfigSpace(ClaimablePciDevice &dev)
{
    if (dev.isCPI()) 
        return ConfigSpaceAccess(dev.getInstrInfo().getInstr().getBus().findRegisterBus("CpiCfgBus"));
    else {
        if (dev.getBarSize(0) != 0) { // Switch Upstream port, handle offset here.
            if      (dev.getPciId() == _imaSwitch.getPci().getPciId()) 
                return ConfigSpaceAccess(&_imaSwitch.getRegisterBus(), IMA_ToCPU_Port*0x1000, (IMA_ToCPU_Port*0x1000)+0xe00);
            else if (dev.getPciId() == _upSwitch.getPci().getPciId()) 
                return ConfigSpaceAccess(&_upSwitch.getRegisterBus(),  UP_ToIMA_Port*0x1000,  (UP_ToIMA_Port*0x1000)+0xe00);
            else if (dev.getPciId() == _loSwitch.getPci().getPciId()) 
                return ConfigSpaceAccess(&_loSwitch.getRegisterBus(),  LO_ToIMA_Port*0x1000,  (LO_ToIMA_Port*0x1000)+0xe00);
            else if (_linkedIma)
                return _linkedIma->locateConfigSpace(dev);
        }
        else {
            int cfgOffs(-1);
            if      ((cfgOffs = _imaSwitch.getCfgSpaceOffset(dev)) >= 0)
                return ConfigSpaceAccess(&_imaSwitch.getRegisterBus(), cfgOffs, cfgOffs+0xe00);
            else if ((cfgOffs = _upSwitch.getCfgSpaceOffset(dev)) >= 0)
                return ConfigSpaceAccess(&_upSwitch.getRegisterBus(), cfgOffs, cfgOffs+0xe00);
            else if ((cfgOffs = _loSwitch.getCfgSpaceOffset(dev)) >= 0)
                return ConfigSpaceAccess(&_loSwitch.getRegisterBus(), cfgOffs, cfgOffs+0xe00);
            else if (_linkedIma)
                return _linkedIma->locateConfigSpace(dev);
        }
    }
    return ConfigSpaceAccess();
}

//---------------------------------------------------------------------------
