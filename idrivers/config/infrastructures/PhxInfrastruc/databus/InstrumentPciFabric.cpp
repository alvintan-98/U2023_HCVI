/*************************************************************************\
* (c) Copyright 2010-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
#include "config/infrastructures/PhxInfrastruc/configurator/ClaimableDevice.h"
#include "config/infrastructures/PhxInfrastruc/configurator/PciFabric.h"
#include "testerbus/manager/InstanceTable.h"
#include "testerbus/manager/TesterBusIf.h"
#include "instrument_generic/generic/IdEeprom.h"
#include "instrument_generic/generic/Instrument.h"
#include "phoenixItf_ioctl.h"
#include <linux/ioctl.h>
#include <iomanip>

using namespace LTXC;
using Phoenix::InstrumentPciFabric;

namespace {
	//-----------------------------------------------------------------
	// Create a NullLoadPort for an empty InstrumentPciFabric object.
	Cosmos::Mutex _nullSpiMutex;
	class NullSpi : public Core::SPI_Bus {
	public:
		NullSpi(): SPI_Bus("NullSPI") {}
		~NullSpi() {}
		Cosmos::Mutex &getMutex() { return _nullSpiMutex; }
		void init(Core::HWContext&, int, SpiMode) {}
		bool hasError(Core::HWContext&, std::string*) { return false; }
		void write(Core::HWContext&, const unsigned char data[], int, bool) {}
		void read (Core::HWContext&,       unsigned char data[], int, bool) {}
	private: // Disallow copies of any kind.
		NullSpi(const NullSpi&);
		NullSpi &operator=(const NullSpi&);
	};
	NullSpi _nullSpi;
	class NullLoadPort : public Phoenix::CpiFpga::LoadPort {
	public:
		NullLoadPort() { }
		~NullLoadPort() { }
		Core::SPI_Bus &getSpiBus() { return _nullSpi; }
		void triggerLoad(Core::HWContext&) { }
	private: // Disallow copies of any kind.
		NullLoadPort(const NullLoadPort&);
		NullLoadPort &operator=(const NullLoadPort&);
	};
	NullLoadPort _nullLoadPort;
	//-----------------------------------------------------------------
	Cosmos::ulong64 _emptyStatus;

	const char *_fabTypeName(InstrumentPciFabric::InterfaceType ctype) {
		switch(ctype) {
		case InstrumentPciFabric::Empty:     return "Empty";
		case InstrumentPciFabric::Generic:   return "Generic";
		case InstrumentPciFabric::NativeCPI: return "Native";
		case InstrumentPciFabric::DAdapter:  return "DAdapter";
		case InstrumentPciFabric::XAdapter:  return "XAdapter";
		case InstrumentPciFabric::TuxedoIfc: return "Tuxedo";
		case InstrumentPciFabric::SharedPCI: return "Shared";
		case InstrumentPciFabric::DxVvtmc:   return "DxV";
		default: return "*Unexpected*";
		}
	}
	const char *_cpiFpgaName(Phoenix::InstrumentPciFabric::InterfaceType ctype) {
		switch(ctype) {
		case Phoenix::InstrumentPciFabric::NativeCPI: return "CPIn";
		case Phoenix::InstrumentPciFabric::XAdapter:  return "CPIx";
		case Phoenix::InstrumentPciFabric::DAdapter:  return "CPId";
		case Phoenix::InstrumentPciFabric::DxVvtmc:   return "VTMC";
		default: return "CPI";	// Can not distinguish specific type.
		}
	}
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
InstrumentPciFabric::InstrumentPciFabric(Phoenix::ClaimablePciDevice *pci,
                                         Phoenix::CpiFpga::LoadPort *ldPort):
	_interfaceType(Empty),
	_instrInfo(0),
	_cpiDev(0),
	_slotDev(0),
	_dmdDev(0),
	_loadPort(ldPort),
	_parent(0),
	_imaSlot(0),
	_slotEvent(0)
{
	if (pci)
		claimDevice(*pci, true);
}

InstrumentPciFabric::~InstrumentPciFabric()
{
	clearClaims();
}

int InstrumentPciFabric::getImaId() const
{
	if (!_parent) return 0;
	return _parent->imaId();
}

int InstrumentPciFabric::getImaSlot() const
{
	return _imaSlot;
}

bool InstrumentPciFabric::isMasterIma() const 
{
     if (!_parent) return true;
     return _parent->isMasterIma();  // for ima, ima0 is always master
}

std::string InstrumentPciFabric::getIndexName() const
{
	std::stringstream indexName;
	indexName <<"IMA"<<getImaId()<<"_Slot"<<_imaSlot;
	return indexName.str();
}

bool InstrumentPciFabric::hasClaims() const
{
	if (_cpiDev  && _cpiDev->isClaimed())  return true;
	if (_slotDev && _slotDev->isClaimed()) return true;
	if (_dmdDev  && _dmdDev->isClaimed())  return true;
	for(unsigned int i(0); i<_otherDevs.size(); ++i)
		if (_otherDevs[i]->isClaimed())    return true;
	return false; // We have no claim to get here.
}

bool InstrumentPciFabric::isValid() const
{
	if (_interfaceType == Empty) return false;
	if (_cpiDev && !_cpiDev->isClaimed()) return false;
	if (!_cpiDev || ((_interfaceType == Generic) && !_slotDev)) return false;
	if (_slotDev && !_slotDev->isClaimed()) return false;
	if (_dmdDev  && !_dmdDev->isClaimed())  return false;
	for(unsigned int i(0); i<_otherDevs.size(); ++i)
		if (!_otherDevs[i]->isClaimed())  return false;
	if ((!_slotDev || !_slotDev->isClaimed()) && (_interfaceType == DAdapter ||
                                                  _interfaceType == TuxedoIfc ||
                                                  _interfaceType == SharedPCI))
		return false;

	return true; // We must be valid to get here.
}

bool InstrumentPciFabric::validateConfig(std::string *msg) const
{
	//xxxx Need to use TesterBus ErrStatus return type. Class / Area-Detail
	//xxxx  Class: MUTEX: Info/Warn/Fatal
	//xxxx   Area: MUTEX: Comm/Config/Power/OS
	//xxxx   Detail: Per-Area & context.
	if (!_instrInfo) {
		if ((_interfaceType == Empty) && !hasClaims())
			return true;	// Empty with no claims / no instr = No error, an Empty slot.

		// No instrument with a undentified interface.
        if (Core::TesterBus::InstanceTable::Reference().isActive())
            return true; // This is a skipped instrument for the instance.

		if (msg) { if (!msg->empty()) *msg+=","; *msg+="** Unidentified Instrument"; }
		return false;
	}
	if (isValid()) return true; // Instrument with valid structure.

	// Instrument with an invalid structure.
	if (msg) { if (!msg->empty()) *msg+=","; *msg+="** Slot Fabric Err"; }
	return false;
}

//---------------------------------------------------------------------
const char *InstrumentPciFabric::cpiFpgaName() const
{
	return _cpiFpgaName(_interfaceType);
}

const char *InstrumentPciFabric::typeName() const
{
	return _fabTypeName(_interfaceType);
}

//---------------------------------------------------------------------------
Core::PciDevice &InstrumentPciFabric::getCpiDevice() const
{
	if (_cpiDev) return *_cpiDev;
	return Core::PciDevice::getNullDevice();
}

Core::PciDevice &InstrumentPciFabric::getSlotDevice() const
{
	if (_slotDev) return *_slotDev;
	return getCpiDevice();
}

Core::PciDevice &InstrumentPciFabric::getDmdDevice() const
{
	if (_dmdDev) return *_dmdDev;
	std::stringstream devName;
	if (_parent) devName<<"IMA"<<_parent->imaId()<<"["<<_imaSlot<<"]";
	else devName<<"NullFabric:";
	if (_instrInfo) devName<<":"<<_instrInfo->getName();
	COSMOS_THROW(Cosmos::RuntimeError,
				 (devName.str()+":InstrumentPciFabric:getDmdDevice() device not valid"), "");
}

bool InstrumentPciFabric::hasDmdInstr() const
{
	return _dmdDev && _dmdDev->isClaimed();
}

Core::PciDevice &InstrumentPciFabric::getOtherDevice(int idx) const
{
    if ((idx >= 0) && (idx < (int)_otherDevs.size())) return *_otherDevs[idx];
	std::stringstream detail;
    detail<<"Requested device["<<idx<<"] when "<<_otherDevs.size()<<" exist.";
	std::stringstream devName;
	if (_parent) devName<<"IMA"<<_parent->imaId()<<"["<<_imaSlot<<"]";
	else devName<<"NullFabric:";
	if (_instrInfo) devName<<":"<<_instrInfo->getName();
	COSMOS_THROW(Cosmos::RuntimeError,
				 (devName.str()+":InstrumentPciFabric:getOtherDevice() device not valid"),
                 detail.str());
}

int InstrumentPciFabric::numOtherDevs() const
{
    return _otherDevs.size();
}

Phoenix::CpiFpga::LoadPort &InstrumentPciFabric::getCpiLoadPort() const
{
	if (_loadPort) return *_loadPort;
	return _nullLoadPort;
}

Cosmos::ulong64 *InstrumentPciFabric::getMirroredAddr(unsigned int segId) const
{
	if (!_cpiDev) return &_emptyStatus;
	return _cpiDev->getMirroredAddr(segId);
}

//-----------------------------------------------------------------------
// Claiming devices must be called in an hierarchical depth order.
//  So bridges/switches are detected before their children.
bool InstrumentPciFabric::claimDevice(ClaimablePciDevice &dev, bool slottop, bool isVtap)
{
	if (dev.isClaimed() || !dev.isValid()) return false;

    bool onslot(slottop | isVtap);
	if (_slotDev && _slotDev->isClaimed() && !onslot) // See if device is on this slot.
		onslot = (_slotDev->getSBus() == dev.getBus() || // Bridge style mapping.
                  _slotDev->getSBus() == dev.getPBus()); // Switch style mapping.

	if (onslot) {
        if (!_cpiDev && dev.isCPI()) {
            _cpiDev = dev.claim();
			if (dev.getType() == ClaimablePciDevice::CPIxDevice)
				_interfaceType = XAdapter;
			else if (dev.getType() == ClaimablePciDevice::CPIdDevice)
				_interfaceType = DAdapter;
            else if (slottop)
				_interfaceType = NativeCPI;
	    else if (isVtap)
	                        _interfaceType = DxVvtmc;
            return true; // Found the CPI device (any type).
        }
        if (!_dmdDev && (dev.getType() == ClaimablePciDevice::DiamInstr)) {
            _dmdDev = dev.claim();
            _interfaceType = DAdapter;
            return true; // Found the Diamond instrument.
        }
        if (!slottop) {
            _otherDevs.push_back(dev.claim()); // Claim all other devices on this slot.
            return true;
        }
	}
    if (slottop) {
		if (dev.getType() == ClaimablePciDevice::BridgeDev) {
			// Found a bridge, we could be a DAdapter.
			_slotDev = dev.claim();
			_interfaceType = SharedPCI;
			return true;	// Found the top-level bridge device.
		}
		if (dev.getType() == ClaimablePciDevice::GenSwitch) {
			// Found a switch, we are a shared CPI interface.
			_slotDev = dev.claim();
			_interfaceType = SharedPCI;
			return true;	// Found the top-level switch device.
		}
		if (!_slotDev || !_slotDev->isClaimed()) {
			_slotDev = dev.claim();
			_interfaceType = Generic;
			return true;	// Given some unknown(new) instrument type.
		}
		_interfaceType = Empty; // Without a CPI/8112 we become Empty.
	}
	return false;				// Device is not ours.
}

void InstrumentPciFabric::clearClaims()
{
	if (_cpiDev)  _cpiDev->clearClaim();
	if (_slotDev) _slotDev->clearClaim();
	if (_dmdDev)  _dmdDev->clearClaim();
	for(unsigned int i(0); i<_otherDevs.size(); ++i)
		_otherDevs[i]->clearClaim();
	_instrInfo = 0;				// Clear all pointers.
	_slotEvent = 0;
	_cpiDev  = 0;
	_slotDev = 0;
	_dmdDev  = 0;
	_otherDevs.clear();
}

void InstrumentPciFabric::finalizeConstruction(Phoenix::PciFabric &par, int slot)
{
	_parent   = &par;
	_imaSlot  = slot;
}

bool InstrumentPciFabric::reloadPwrOnState(Core::HWContext &hwc)
{
	if (_slotDev) _slotDev->reloadPwrOnState(hwc);
	if (_cpiDev)  _cpiDev-> reloadPwrOnState(hwc);
	if (_dmdDev)  _dmdDev-> reloadPwrOnState(hwc);
	for(unsigned int i(0); i<_otherDevs.size(); ++i)
		_otherDevs[i]->reloadPwrOnState(hwc);
	return true;
}

namespace {
	class SimFabricDevice : public Phoenix::ClaimablePciDevice {
		struct _PHX_ENUM_PARMS *_parms;
	public:
		SimFabricDevice(struct _PHX_ENUM_PARMS *p): ClaimablePciDevice(*p,0), _parms(p) {
			claim();			// Claim upon creation.
		}
		~SimFabricDevice() { delete _parms; }
	private: // Disallow copies of any kind.
		SimFabricDevice(const SimFabricDevice&);
		SimFabricDevice &operator=(const SimFabricDevice&);
	};
}

void InstrumentPciFabric::establishInterfaceType(InstrumentPciFabric::InterfaceType ctype)
{
	if (ctype != _interfaceType) {
		if (Core::TesterBusIf().isSimMode() && (_interfaceType == NativeCPI)) {
			// Sim Mode, fill in missing pieces.
			if (ctype == Generic) {
				if ((_cpiDev != 0) && (!_slotDev) && (!_dmdDev)) {
					_interfaceType = ctype;
					_slotDev = _cpiDev;
					_cpiDev = 0;
					return;
				}
				// Fall thru to error message.
			}
			else if (ctype == XAdapter) {
				if ((_cpiDev != 0) && (!_slotDev) && (!_dmdDev)) {
					_interfaceType = ctype;
					return;
				}
				// Fall thru to error message.
			}
			else if (ctype == DAdapter) {
				if ((_cpiDev != 0) && (!_slotDev) && (!_dmdDev)) {
					struct _PHX_ENUM_PARMS *sParms(new struct _PHX_ENUM_PARMS);
					struct _PHX_ENUM_PARMS *dParms(new struct _PHX_ENUM_PARMS);
					memset(reinterpret_cast<void*>(sParms), 0, sizeof(PHX_ENUM_PARMS));
					memset(reinterpret_cast<void*>(dParms), 0, sizeof(PHX_ENUM_PARMS));
					ClaimablePciDevice::fillParms(sParms, ClaimablePciDevice::BridgeDev);
					ClaimablePciDevice::fillParms(dParms, ClaimablePciDevice::DiamInstr);
					sParms->numBars = 1; sParms->barSize[0] = 0x20000;
					dParms->numBars = 2; dParms->barSize[0] = 0x200; dParms->barSize[2] = 0x100000;
					_slotDev = new SimFabricDevice(sParms);
					_dmdDev  = new SimFabricDevice(dParms);
					_simDevs.push_back(_slotDev);
					_simDevs.push_back(_dmdDev);
					_interfaceType = ctype;
					return;
				}
			}
			else if ((ctype == TuxedoIfc) || (ctype == SharedPCI)) {
                if ((_cpiDev != 0) && (!_slotDev) && (!_dmdDev) && _otherDevs.empty()) {
					struct _PHX_ENUM_PARMS *sParms(new struct _PHX_ENUM_PARMS);
					memset(reinterpret_cast<void*>(sParms), 0, sizeof(PHX_ENUM_PARMS));
					ClaimablePciDevice::fillParms(sParms, ClaimablePciDevice::GenSwitch);
					sParms->numBars = 1; sParms->barSize[0] = 0x20000; sParms-> deviceID = 0x8604;
					_slotDev = new SimFabricDevice(sParms);
					_simDevs.push_back(_slotDev);
                    if (ctype == TuxedoIfc) {
                        struct _PHX_ENUM_PARMS *dParms(new struct _PHX_ENUM_PARMS);
                        memset(reinterpret_cast<void*>(dParms), 0, sizeof(PHX_ENUM_PARMS));
                        ClaimablePciDevice::fillParms(dParms, ClaimablePciDevice::UsbDev);
                        dParms->numBars = 2; dParms->barSize[0] = 0x10000; dParms->barSize[1] = 0x2000;
                        _otherDevs.push_back(new SimFabricDevice(dParms));
                        _simDevs.push_back(_otherDevs.back());
                    }
					_interfaceType = ctype;
					return;
				}
			}
        }
        if ((_interfaceType == SharedPCI) && (ctype == TuxedoIfc))
            _interfaceType = ctype; // Tuxedo is a specialed share type.
	}
	if (ctype == _interfaceType) {
		if      (ctype == Empty) return;
		else if (ctype == Generic)   { if ((_slotDev != 0) && (!_cpiDev)  && (!_dmdDev)) return; }
		else if (ctype == NativeCPI) { if ((_cpiDev  != 0) && (!_slotDev) && (!_dmdDev)) return; }
		else if (ctype == DxVvtmc)   { if ((_cpiDev  != 0) && (!_slotDev) && (!_dmdDev)) return; }
		else if (ctype == XAdapter)  { if ((_cpiDev  != 0) && (!_slotDev) && (!_dmdDev)) return; }
		else if (ctype == DAdapter)  { if ((_cpiDev  != 0) && (_slotDev != 0)) return; }
		else if ((ctype == TuxedoIfc) || (ctype == SharedPCI)) {
            if ((_cpiDev  != 0) && (_slotDev != 0) && (!_dmdDev)) return; }
	}
	std::stringstream devName;
	if (_parent) devName<<"IMA"<<_parent->imaId()<<"["<<_imaSlot<<"]";
	else if (_cpiDev)  devName<<"PCID"<<std::hex<<_cpiDev->getPciId()<<std::dec;
	else if (_slotDev) devName<<"PCID"<<std::hex<<_slotDev->getPciId()<<std::dec;
	else devName<<"NullFabric";
	std::stringstream detail;
	detail<<"Fabric type:"<<_interfaceType;
	if (ctype != _interfaceType)
		detail<<", Expected type:"<<_fabTypeName(ctype);
	if (ctype == Generic) {
		if (!_slotDev)    detail<<", slotDev not available";
		if (_cpiDev != 0) detail<<", cpiDev exists";
		if (_dmdDev != 0) detail<<", dmdDev exists";
		if (_otherDevs.size() > 1) detail<<", "<<_otherDevs.size()<<" otherDevs exists";
        else if (!_otherDevs.empty()) detail<<", otherDev exists";
	}
	else {
		if (!_cpiDev) detail<<", cpiDev not available";
		if (ctype != DAdapter) {
			if (_slotDev != 0) detail<<", slotDev exists";
			if (_dmdDev  != 0) detail<<", dmdDev exists";
            if (_otherDevs.size() > 1) detail<<", "<<_otherDevs.size()<<" otherDevs exists";
            else if (!_otherDevs.empty()) detail<<", otherDev exists";
		}
		else if (!_slotDev)
			detail<<", slotDev not available";
	}
	COSMOS_THROW(Cosmos::RuntimeError,
				 (devName.str()+":InstrumentPciFabric:establishInterfaceType() Fabric error"), detail.str());
}

void InstrumentPciFabric::finalizeConfig(const Core::InstrumentInfo &iInfo)
{
	if (!isValid())
		COSMOS_THROW(Cosmos::RuntimeError,
					 (iInfo.getName()+":InstrumentPciFabric:finalizeConfig() object not valid"), "");

	_instrInfo = &iInfo;
	_instrInfo->getInstr().registerIndexName(getIndexName());
	if (_cpiDev)  _cpiDev->updateInstrInfo (iInfo, _cpiDev->typeName());
	if (_slotDev) _slotDev->updateInstrInfo(iInfo, _slotDev->typeName());
	if (_dmdDev)  _dmdDev->updateInstrInfo (iInfo, _dmdDev->typeName());
    for(unsigned int i(0); i<_otherDevs.size(); ++i)
        _otherDevs[i]->updateInstrInfo (iInfo, _otherDevs[i]->typeName());
}

void InstrumentPciFabric::releaseConfig()
{
	_instrInfo = 0; // Bad instrument setup, clear pointers.
	_slotEvent = 0;
	const Core::InstrumentInfo &nInfo(Core::InstrumentInfo::getNullInfo());
	if (_cpiDev)  _cpiDev->updateInstrInfo (nInfo, _cpiDev->typeName());
	if (_slotDev) _slotDev->updateInstrInfo(nInfo, _slotDev->typeName());
	if (_dmdDev)  _dmdDev->updateInstrInfo (nInfo, _dmdDev->typeName());
    for(unsigned int i(0); i<_otherDevs.size(); ++i)
        _otherDevs[i]->updateInstrInfo (nInfo, _otherDevs[i]->typeName());
}

//-----------------------------------------------------------------------------
Core::PciDevice::ErrorMask InstrumentPciFabric::hasError(std::string *msg, bool clr) const
{
	//xxxx Need to use TesterBus ErrStatus return type. Class / Area-Detail
	//xxxx  Class: MUTEX: Info/Warn/Fatal
	//xxxx   Area: MUTEX: Comm/Config/Power/OS
	//xxxx   Detail: Per-Area & context.
	int errs(0);
	errs |= (validateConfig(msg) ? 0 : 0x100);
	if (!msg) {
		if (_cpiDev)  errs |= _cpiDev->hasError(0, clr);
		if (_slotDev) errs |= _slotDev->hasError(0, clr);
		if (_dmdDev)  errs |= _dmdDev->hasError(0, clr);
        for(unsigned int i(0); i<_otherDevs.size(); ++i)
            errs |= _otherDevs[i]->hasError(0, clr);
	}
	else {
		std::string estr;
		if (_slotDev) {
			int err(_slotDev-> hasError(&estr,clr));
			if (err) {
				errs |= err;
				if (!msg->empty()) *msg+=",";
				*msg+="SDev:"+estr;
				estr="";
			}
		}
		if (_dmdDev) {
			int err(_dmdDev-> hasError(&estr,clr));
			if (err) {
				errs |= err;
				if (!msg->empty()) *msg+=",";
				*msg+="DDev:"+estr;
				estr="";
			}
		}
        for(unsigned int i(0); i<_otherDevs.size(); ++i) {
			int err(_otherDevs[i]-> hasError(&estr,clr));
			if (err) {
				errs |= err;
				if (!msg->empty()) *msg+=",";
				*msg+="ODev:"+estr;
				estr="";
			}
		}
		if (_cpiDev) {
			int err(_cpiDev-> hasError(&estr,clr));
			if (err) {
				errs |= err;
				if (!msg->empty()) *msg+=",";
				if (_slotDev || _dmdDev) *msg+="CDev:";
				*msg+=estr;
			}
		}
	}
	return (Core::PciDevice::ErrorMask) errs;
}

void InstrumentPciFabric::displayConfig(std::ostream &ostr, bool detail, const std::string &offs) const
{
	std::string cmsg;
	bool cerr(!validateConfig(&cmsg));
	ostr<<offs<<*this;
	if (!detail) {
		std::string emsg;
		bool err(hasError(&emsg));
		if (err)  ostr <<", Err="<<emsg;
		if (cerr) ostr <<", ConfgErr="<<cmsg;
		ostr<<std::endl;
	}
	else {
		if (cerr) ostr <<", ConfgErr="<<cmsg;
		ostr<<std::endl;
		if (_slotDev) _slotDev->displayConfig(ostr, true, offs+"  ");
		if (_cpiDev)  _cpiDev-> displayConfig(ostr, true, offs+"  ");
		if (_dmdDev)  _dmdDev-> displayConfig(ostr, true, offs+"  ");
        for(unsigned int i(0); i<_otherDevs.size(); ++i)
            _otherDevs[i]->displayConfig(ostr, true, offs+"  ");
	}
}

//-----------------------------------------------------------------------------
Core::IdEeprom *InstrumentPciFabric::initAdapterIdEeprom(Core::InstrumentModule &cfgr, Core::InstrumentId &brdId,
														 const Core::InstrumentId &reqId) const
{
	Core::HWContext hwc;

	// Id eeprom access issues for an adapter come in 2 flavors:
	//  Valid non-matched ID, this means a mis-matched board.
	//    This is an exception. Cannot be allowed to exists, as could be damaged.
	//  Non-existent / corrupt ID:
	//    This issues a warning message and default ID is taken.
	bool okToDefault(false);
	std::stringstream detail;
	Core::IdEeprom *idEep(cfgr.findIdEeprom());
	if (!idEep) // Not expected but handle anyway.
		detail<<"Null IdEeprom";
	else {
		try {
			idEep->registerId(brdId); // Assure boardId is registered to the IdEeprom.

			if (!cfgr.validId(hwc)) { // Adapter board Id not accessable.
				detail<<"Adapted board not communicating: ";
				cfgr.isAlive(hwc, &detail); // Print stateName to detail.
				okToDefault = true; // Allow debug access.
			}
			else if (!idEep->updateInstrId(hwc)) {
				detail<<"Empty IdEeprom";
				okToDefault = true; // Allow debug access.
			}
			else {
				const Core::InstrumentId &adpId(idEep->getId());
				// Remove PHX_ prefix, if present, from both names.
				std::string     requestedName(reqId.getName());
				// SPR 162848
				//size_t reqPos = requestedName.find_first_of("PHX_");
				size_t reqPos = requestedName.find("PHX_");
				if (reqPos == 0) {
					requestedName = requestedName.substr(4); // Cut off "PHX_" prefix
				}
				std::string     childName(adpId.getName());
				// SPR 162848
				//size_t chdPos = childName.find_first_of("PHX_");
				size_t chdPos = childName.find("PHX_");
				if (chdPos == 0)
					childName = childName.substr(4);
				if (childName == requestedName)
					return idEep;

				if (adpId.parentName().empty() && adpId.partNum().empty())
					okToDefault = true;

				detail<<"Non-matched Id. Detected: "<<adpId.getFullName();
				if (!adpId.partNum().empty()) detail<<", PN: "<<adpId.partNum();
			}
		}
		catch (Cosmos::BaseException &err) {
			detail<<err.getErrorData().what();
			okToDefault = true; // Allow debug access.
		}
		Cosmos::BaseException::clearException();
	}
	std::stringstream devName;
	if (_parent) devName<<"IMA"<<_parent->imaId()<<"["<<_imaSlot<<"]";
	else if (_cpiDev)  devName<<"PCID"<<std::hex<<_cpiDev->getPciId()<<std::dec;
	else if (_slotDev) devName<<"PCID"<<std::hex<<_slotDev->getPciId()<<std::dec;
	else devName<<"NullFabric";
	if (_instrInfo) devName<<":"<<_instrInfo->getName();
	detail<<", Expected Id: "<<reqId.getFullName()<<", "<<cfgr.getName();
	if (!okToDefault)
		COSMOS_THROW(Cosmos::RuntimeError,
					 (devName.str()+":InstrumentPciFabric::getAdaptedId IdEeprom error."),
					 detail.str());

	std::cout<<"Warning: "<<devName.str()<<":InstrumentPciFabric::getAdaptedId IdEeprom error. "
			 <<detail.str()<<", Using default Id."
			 <<std::endl;

	brdId = reqId;				// Default the brdId.
	return idEep;
}

//-----------------------------------------------------------------------------
void InstrumentPciFabric::registerEventLink(Phoenix::CpiEventLink &slink)
{
	_slotEvent = &slink;
}

Phoenix::CpiEventLink *InstrumentPciFabric::findEventLink() const
{
	return _slotEvent;
}

void InstrumentPciFabric::setLoadPort(Phoenix::CpiFpga::LoadPort &lport)
{
	_loadPort = &lport;
}

//-----------------------------------------------------------------------------
namespace LTXC { namespace Phoenix {
	std::ostream &operator<<(std::ostream &str, const InstrumentPciFabric &dev)
	{
		if (dev._parent) str<<"IMA"<<dev._parent->imaId()<<"["<<dev._imaSlot<<"]:";
		else if (dev._cpiDev)  str<<"PCID"<<std::hex<<dev._cpiDev->getPciId()<<std::dec<<":";
		else if (dev._slotDev) str<<"PCID"<<std::hex<<dev._slotDev->getPciId()<<std::dec<<":";
		else str<<"NullFabric:";
		switch(dev._interfaceType) {
		case InstrumentPciFabric::NativeCPI:
		case InstrumentPciFabric::DAdapter:
		case InstrumentPciFabric::TuxedoIfc:
		case InstrumentPciFabric::XAdapter:  str<<"CPI-";
		case InstrumentPciFabric::Empty:
		case InstrumentPciFabric::Generic:
		default:        break;
		}
		str<<dev.typeName();
		return str;
	}
  }}

//-----------------------------------------------------------------------------
