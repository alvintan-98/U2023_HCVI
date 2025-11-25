/*************************************************************************\    
* (c) Copyright 2010-2012 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "DmdCfgEep.h"
#include "DmdIdTranslator.h" // Assure can build standalone
#include "instrument_generic/generic/Instrument.h"
#include "instrument_generic/generic/InstrumentBusSM.h"
#include <iomanip>

using namespace LTXC;
using Diamond::DmdIdTranslator;
using Diamond::DmdCfgEep; // Diamond ID info lives in CfgEep space.

namespace {
	const std::string _nullStr;
	const std::string _idP9656("LTXC_BLANK_9656");
	const std::string _idDpn64("LTXC_DMD_DD1096_64");
	const std::string _idDpn32("LTXC_DMD_DD1096_32"); // 32Meg is default in UOP ...
	const std::string _idDpn16("LTXC_DMD_DD1096_16"); // ... except partNum xxx-5450
	const std::string _idDibu ("LTXC_DMD_DIBU");
	const std::string _idDps16("LTXC_DMD_DPS16");
	const std::string _idHdvi ("LTXC_DMD_HDVI");
	const std::string _idMwave("LTXC_DMD_MULTIWAVE");
	const std::string _idVis16("LTXC_DMD_VIS16");

	enum { 
		/* from $DMD/include/devices/CCardListImp.h
		   1830:5450  DD1096  (16 & 32Meg version)

		   1830:5454  DPS16
		   1830:7045  DIBU
		   1830:7109  VIS16
		   1830:7119  MULTIWAVE
		   1830:7642  HDVI

		   0000  BPM not an actual PCI device
		   10EE:0300  KALOS_BIF
		   1830:3007  SDC ?
		   1830:4946  ASL_IF
		   1830:5451  THMB ?
		   1830:5452  DMX ?
		   1830:5611  DD1128 ?
		   1830:7133  DMSDIG
		   1830:7135  DMSAWG
		   1830:7482  LDIS
		   1830:7552  VIS2
		*/
		LTXC_VenID = 0x1830,

		DD1096_DevID = 0x5450,
		DPS16_DevID  = 0x5454,
		DIBU_DevID   = 0x7045,
		VIS16_DevID  = 0x7109,
		MWAVE_DevID  = 0x7119,
		HDVI_DevID   = 0x7642,
		VI1_DevID    = 0x1708,

		PLX_VenID  = 0x10b5, // Support unprogrammed PLX configEep, so we can program it.
		P9656_DevID = 0x9656
	};
	enum { 
		CfgPartNumberAddr   = 0x80,
		CfgSerialNumberAddr = 0x90,
		CfgInstVerAddr      = 0xA4,
		CfgInstRevAddr      = 0xA8
	};

	//--------------------------------------------------------------------------------
	//--------------------------------------------------------------------------------
	// DmdCfgEep sectioning instantiation setup methods.
	//--------------------------------------------------
	const std::string sConfig ("DmdConfig");
	const std::string sScratch("DmdCfg-Scratch");
	const std::string sSpare  ("DmdCfg-Spare");
	const std::string &getIdName(DmdCfgEep::SecType t) {
		switch(t) {
		case DmdCfgEep::Config:  return sConfig;
		case DmdCfgEep::Scratch: return sScratch;
		case DmdCfgEep::Spare:   return sSpare;
		}
		COSMOS_THROW(Cosmos::RuntimeError, "DmdCfgEep:: Illegal type","");
	}
	unsigned int getIdSize(DmdCfgEep::SecType t, Core::Eeprom &hw) {
		switch(t) {
		case DmdCfgEep::Config:  return 192;
		case DmdCfgEep::Scratch: return  64;
		case DmdCfgEep::Spare:   return hw.getSize()-256;
		default: return 0;
		}
	}
	unsigned int getIdAddr(DmdCfgEep::SecType t, Core::Eeprom &hw) {
		switch(t) {
		case DmdCfgEep::Config:  return   0;
		case DmdCfgEep::Scratch: return 192;
		case DmdCfgEep::Spare:   return 256;
		default: return 0;
		}
	}
	//--------------------------------------------------------------------------------
	bool validFullName(const std::string &name) {
		if (name == _idDpn64) return true;
		if (name == _idDpn32) return true;
		if (name == _idHdvi ) return true;
		if (name == _idDps16) return true;
		if (name == _idMwave) return true;
		if (name == _idVis16) return true;
		if (name == _idDibu)  return true;
		if (name == _idDpn16) return true;
		return false;
	}
	int idMatch(const std::string &name) {
		if (name.find("DD1096") != std::string::npos) return DD1096_DevID;
		if (name.find("HDVI")   != std::string::npos) return HDVI_DevID;
		if (name.find("DPS16")  != std::string::npos) return DPS16_DevID;
		if (name.find("MULTIW") != std::string::npos) return MWAVE_DevID;
		if (name.find("VIS16")  != std::string::npos) return VIS16_DevID;
		if (name.find("DIBU")   != std::string::npos) return DIBU_DevID;
		if (name.find("VI1x")   != std::string::npos) return VI1_DevID;
		return 0;
	}
}

//-----------------------------------------------------------------------------
DmdCfgEep::DmdCfgEep(DmdCfgEep::SecType t, Core::HwEeprom &hw):
	EepromSection(hw, getIdName(t), getIdAddr(t,hw), getIdSize(t,hw))
{
}

DmdCfgEep::~DmdCfgEep()
{
}

unsigned int DmdCfgEep::rawSize()
{
	return 512;
}

//--------------------------------------------------------------------------------
//--------------------------------------------------------------------------------
// Our static simId converter.
Diamond::DmdPciDevice::PciInfo DmdIdTranslator::convertToDmdPci(const Core::InstrumentId &id, int slot)
{
	DmdPciDevice::PciInfo pciInfo;
	memset(&pciInfo,0,sizeof(pciInfo));
	pciInfo.id.ven  = LTXC_VenID;
	pciInfo.imaSlot = slot;
	pciInfo.bar[0].size = 0x200;

	slot %= 10; // support MIMA, local code instead of calling Core::TesterBusIf().getUserSystemTranslator().systemSlot2physicalCageSlot(slot)
	if (slot < 5) { // Slot is 0 based at this level (0-9).
		pciInfo.pci.bus = 5 + pciInfo.imaSlot - slot;
		pciInfo.pci.slot= 15-slot; // 0 = 15, 4 = 11
	}
	else {
		pciInfo.pci.bus = 6 + pciInfo.imaSlot - slot;
		pciInfo.pci.slot= 20-slot; // 5 = 15, 9 = 11
	}

	if      (id.partName().find("DD1096") != std::string::npos) pciInfo.id.dev = DD1096_DevID, pciInfo.bar[2].size=0x1000000;
	else if (id.partName().find("HDVI")   != std::string::npos) pciInfo.id.dev = HDVI_DevID,   pciInfo.bar[2].size=0x1000000;
	else if (id.partName().find("MULTIW") != std::string::npos) pciInfo.id.dev = MWAVE_DevID,  pciInfo.bar[2].size=0x400000;
	else if (id.partName().find("VIS16")  != std::string::npos) pciInfo.id.dev = VIS16_DevID,  pciInfo.bar[2].size=0x400000;
	else if (id.partName().find("DPS16")  != std::string::npos) pciInfo.id.dev = DPS16_DevID,  pciInfo.bar[2].size=0x200000;
	else if (id.partName().find("DIBU")   != std::string::npos) pciInfo.id.dev = DIBU_DevID,   pciInfo.bar[2].size=0x200000;
	else if (id.partName().find("VI1x")   != std::string::npos) pciInfo.id.dev = VI1_DevID,    pciInfo.bar[2].size=0x400000;

	return pciInfo;
}

//--------------------------------------------------------------------------------
bool DmdIdTranslator::validPciId(unsigned int pciVenId, unsigned int pciDevId)
{
	if ((pciVenId == PLX_VenID) && (pciDevId == P9656_DevID)) 
        return !Core::HWContext().isSimMode();

	if (pciVenId != LTXC_VenID) return false;
	switch (pciDevId) {
	case DD1096_DevID:
	case MWAVE_DevID:
	case VIS16_DevID:
	case DPS16_DevID:
	case HDVI_DevID:
	case DIBU_DevID:
	case VI1_DevID:	   return true;			// Valid Id.
	default:           return false; 
	}
}

const std::string &DmdIdTranslator::dmdTypeName(unsigned int pciVenId, unsigned int pciDevId, const std::string pNum, int rev) 
{
	if ((pciVenId == PLX_VenID) && (pciDevId == P9656_DevID)) 
        return Core::HWContext().isSimMode() ? _nullStr : _idP9656;

	if (pciVenId != LTXC_VenID) return _nullStr;
	switch (pciDevId) {
	case DD1096_DevID:
		if (pNum.find("5450") != std::string::npos) {
			return _idDpn16; // 16 Meg DPIN96 (671-5450)
		} else if (rev >= 50) {
			return _idDpn64;
		}
		return _idDpn32; // 32 Meg is the default (all other part numbers)
	case DIBU_DevID:   return _idDibu;
	case DPS16_DevID:  return _idDps16;
	case HDVI_DevID:   return _idHdvi;
	case MWAVE_DevID:  return _idMwave;
	case VIS16_DevID:
	case VI1_DevID:    return _idVis16;
	default:           return _nullStr;
	}
}

//--------------------------------------------------------------------------------
//--------------------------------------------------------------------------------
DmdIdTranslator::DmdIdTranslator(Core::PciDevice &par, Core::Eeprom *eep):
	IdEeprom(eep), _par(par)
{
}

DmdIdTranslator::~DmdIdTranslator()
{
}

//--------------------------------------------------------------------------------
std::string DmdIdTranslator::_extractString(Core::HWContext &hwc, int add, int len)
{
	Cosmos::ArrayOfOctet buf(len);
	eeprom().readArr(hwc, add, buf);
	std::string str;
	char c(0);
	for(int i(0); i < buf.size(); ++i)
		if (!(c = buf[i]) || !isprint(c)) break;
		else str += c;
	return str;
}

void DmdIdTranslator::_progString(Core::HWContext &hwc, const std::string &str, int add, int len)
{
	Cosmos::ArrayOfOctet buf(len);
	for(int i(0); i < len && i < (int)str.size(); ++i) buf[i] = str[i];

	enum { P9656_EELOCK = 0x0c, ELCK_MSK = 0x00ff0000 };
	Core::Register &reg(hwc.getRegister());
	Core::RegisterBus &pBus(_par.getInstrInfo().getInstr().getBus().getRegisterBus("Plx9656"));
	reg.setRegisterBus(pBus);
	unsigned int origLck(reg.read(P9656_EELOCK));
	reg.write(P9656_EELOCK, origLck & ~ELCK_MSK); // Unlock to update field.
	eeprom().writeArr(hwc, add, buf);
	reg.setRegisterBus(pBus);
	reg.write(P9656_EELOCK, origLck); // Restore lock.
}

unsigned int DmdIdTranslator::_extractUInt(Core::HWContext &hwc, int add, int len)
{
	Cosmos::ArrayOfOctet buf(len);
	eeprom().readArr(hwc, add, buf);
	union {
		unsigned int whole;
		char  byte[4];
	} splitter;
	splitter.whole=0;
	for(int i(0); i < buf.size(); ++i)
		splitter.byte[i] = buf[i];
	return splitter.whole;
}

bool DmdIdTranslator::updateInstrId(Core::HWContext &hwc)
{
	Core::InstrumentId &id(getParentId());

	if (hwc.isSimMode()) {
		if (!_par.hasInstrInfo()) return false; // Let parent determine correct ID.

		// Fill in Id objects best we can. 
		const Core::InstrumentId &parId(_par.getInstrInfo().getId());
		if (!validPciId(_par.getVendorID(), _par.getDeviceID())) {
			DmdPciDevice::PciInfo dInfo(convertToDmdPci(parId, 0));
			if (!validPciId(dInfo.id.ven, dInfo.id.dev)) 
				return false; // Parent is not valid, we have done as much as possible.
			_par.updateId(dInfo.id.ven, dInfo.id.dev);
		}

		if (parId.partName().find("VI1x") == std::string::npos) { // id is already correct for VI1x
			Core::InstrumentId::Updater updater(id);
			id = parId; // Copy our parent id.
			std::string pNum(id.partNum());
			pNum.resize(16,'?'); // SPR 144785. Prevent crash in substr
			int rev(atoi(id.variationId().c_str()));
			if (parId.partName().find("DD1096") != std::string::npos) // Instr rev is NOT board rev, use name instead.
				rev = ((parId.partName().find("_64") != std::string::npos) ? 50 :
					   (parId.partName().find("_16") != std::string::npos) ? 10 : 40);
			const std::string &pNam(dmdTypeName(_par.getVendorID(), _par.getDeviceID(), pNum, rev));
			if (!pNam.empty()) {
				pNum.replace(0,3,(_idDps16 == pNam || _idVis16 == pNam ) ? "672" : "671"); // Set to Dmd parent partnumber.
				updater.setPartNum(pNum);
				updater.setPartName(pNam.substr(5));
				std::stringstream srev;
				srev<<std::setfill('0')<<std::setw(2)<<rev<<std::setfill(' ');
				updater.setVarId(srev.str());
			}
		}
	}
	else {
		unsigned int vdId(_par.getConfigSpace().rd32(0));
		unsigned int venId((vdId >>  0) & 0xffff);
		unsigned int devId((vdId >> 16) & 0xffff);
        if ((venId == PLX_VenID) && (devId == P9656_DevID)) 
            return false; // let parent determine type.

		// DMD Eeprom PartNum format: 012-4567-90bc
		std::string pNum(_extractString(hwc, CfgPartNumberAddr,   16));
		std::string sNum(_extractString(hwc, CfgSerialNumberAddr, 16));
		pNum.resize(16,'?'); // SPR 144785. Prevent crash in substr
		std::string varId(pNum.substr(9,2));  // Variation 
		std::string revId(pNum.substr(11,2)); // Revision

		const std::string &pNam(dmdTypeName(venId, devId, pNum, atoi(varId.c_str())));

		unsigned int iVar(_extractUInt(hwc, CfgInstVerAddr, 4) & 0xffff);
		unsigned int iRev(_extractUInt(hwc, CfgInstRevAddr, 4) & 0xffff);

		if ((pNum.size() >= 9) && (pNum[3] == '-') && (pNum[8] == '-'))
			pNum.resize(8);   // Truncate to LTXC partNum part xxx-yyyy

		if (devId == HDVI_DevID) { // Sub-version depends on hardware rev
			revId = (iRev == 5) ? "AA" : "BB";
		}
		else {
			if (revId.size() == 1)
				revId += revId[0];
			else if (revId.empty())
				revId = "AA";
            else if (iVar == 0) {} // Dummy test to stop un-used variable warn. Allows ivar to be set for debug.
		}
		{   // Use local space, to allow update destruction to allow possible debug printing of ID.
			Core::InstrumentId::Updater updater(id);
			updater.setDefault();

			updater.setPartNum(pNum); // Always stuff part/ser/var/rev
			updater.setSerialNum(sNum);
			updater.setVarId(varId);
			updater.setRevId(revId);

			if (!pNam.empty()) {
				updater.setParent("LTXC");
				updater.setPartName(pNam.substr(5));
			}
		}
	}
	//std::cout<<"Converted ID:"<<id<<std::endl;
	return true; // Id was filled in with default or proper info.
}

void DmdIdTranslator::updateEepromInfo(Core::HWContext &hwc, const Core::InstrumentId &newId)
{
	if (!validFullName(newId.getFullName()))
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "DmdIdTranslator::updateEpromInfo Invalid InstrumentType provided",
					 ("new= "+newId.getFullName()+", curr="+getParentId().getFullName()));

	int venId(LTXC_VenID);
	int devId(idMatch(getParentId().getFullName()));
	if (!hwc.isSimMode()) {
		unsigned int vdId(_par.getConfigSpace().rd32(0));
		venId = (vdId >>  0) & 0xffff;
		devId = (vdId >> 16) & 0xffff;
	}
	int rev(atoi(getParentId().variationId().c_str()));
	const std::string &currName(dmdTypeName(venId, devId, getParentId().partNum(), rev));

	if (!currName.empty() && (newId.getFullName() != currName))
	{
		std::cout
			<< "Warning: Restarting the tester, cmiService, or rebooting\n"
			<< "with an incorrect instrument type can cause hardware damage.\n"
			<< "To prevent damage, confirm the correct part number and reprogram before restarting or rebooting\n"
			<< "  Old instrument type: " << currName << "\n"
			<< "  New instrument type: " << newId.getFullName() << std::endl;
	}

	// Dmd Eeprom PartNum format: 012-4567-90bc
	//            LTXC Partum =   ^^^^^^^^
	//              Variation =            ^^
	//               Revision =              ^^
	std::string cpNum(getParentId().partNum()+"-"+getParentId().variationId()+getParentId().revisionId());
	std::string csNum(getParentId().serialNum());
	if (!hwc.isSimMode()) {
		cpNum = _extractString(hwc, CfgPartNumberAddr,   16);
		csNum = _extractString(hwc, CfgSerialNumberAddr, 16);
	}

	std::string npNum(newId.partNum()+"-"+newId.variationId()+newId.revisionId());
	std::string nsNum(newId.serialNum());
	if (!hwc.isSimMode()) {
		if (!npNum.empty() && (npNum != cpNum)) _progString(hwc, npNum, CfgPartNumberAddr,   16);
		if (!nsNum.empty() && (nsNum != csNum)) _progString(hwc, nsNum, CfgSerialNumberAddr, 16);
	}
	getParentId() = newId;
}

//--------------------------------------------------------------------------------
