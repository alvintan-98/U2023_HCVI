/*************************************************************************\    
* (c) Copyright 2010-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "PciFabric.h" // Assure can compile standalone.
#include "testerbus/manager/TesterBusIf.h"
#include <linux/ioctl.h>
#include "config/infrastructures/PhxInfrastruc/databus/CPInModule.h"
#include "config/infrastructures/PhxInfrastruc/eventbus/ImaEventFabric.h"
#include <fstream>

using namespace LTXC;
using Phoenix::PciFabric;

namespace {
	// Null reference for all to use when needed.
	const Core::InstrumentInfo &_nullIInfo(Core::InstrumentInfo::getNullInfo());
	unsigned int creationCount(0);
	unsigned int kernelRNum(0);
	std::string kernelRev; // Used for displayConfig
}

//---------------------------------------------------------------------------
// Static methods for usage in filling the kernel data in simulation mode.
unsigned int PciFabric::getKernelRev()
{
	return kernelRNum;
}

//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
PciFabric::PciFabric(const Cosmos::BitMask &imaSlots):
	Core::InstrumentModule(_nullIInfo, "PciFabric"),
	_createId(creationCount++), _isMasterIma(false), _bucketId(-1), 
    _thctlFabric(new InstrumentPciFabric),
	_fabricState(Init), _linkedIma(0),
	_slotSpiPort(0), _imaEvents(0)
{
	for(auto bItr(imaSlots.begin()); !bItr.atEnd(); ++bItr) {
        InstrumentPciFabric *ifab(new InstrumentPciFabric);
        _slotFabric.emplace(*bItr,std::pair<InstrumentPciFabric*,ThcSlotLoadPort*>(ifab,0));
        ifab->finalizeConstruction(*this, *bItr);
    }

	if (kernelRev.empty()) {
		std::ifstream kernReader("/proc/phoenixItf");
		char buf[256];
		buf[0] = 0;
		if (kernReader && kernReader.getline(buf, sizeof(buf))) {
			std::string tmp(buf);
			kernelRev = tmp.substr(tmp.find("rev ")+4);
		}
		kernelRNum= 0;
		for(std::string tmp(kernelRev); !tmp.empty(); ) {
			kernelRNum <<= 8;
			size_t num(tmp.find('.'));
			if (num == std::string::npos) num = tmp.size();
			kernelRNum |= atoi(tmp.substr(0,num).c_str());
			if (num >= tmp.size()) tmp.clear();
			else tmp = tmp.substr(num+1);
		}
	}
	if (kernelRev.empty()) {
		if (Core::TesterBusIf().isSimMode()) kernelRev = "SimMode";
		else kernelRev = "**UnKnown**";
	}
}

PciFabric::~PciFabric()
{
    for(auto &sFab : _slotFabric) {
        delete sFab.second.second; // Delete allocated SlotLoadPort
        delete sFab.second.first;  // Delete allocated InstrPciFabric
    }
    delete _thctlFabric;
}

const std::string &PciFabric::getVRev() const
{
	return kernelRev;
}

Cosmos::BitMask PciFabric::getDetectedSlots(bool incThc) const
{
	Cosmos::BitMask slots;
	if (incThc && _thctlFabric->hasClaims()) slots += _thctlFabric->getImaSlot();
    for(auto const &sFab : _slotFabric)
		if (sFab.second.first->hasClaims()) slots += sFab.first;
	return slots;
}

Cosmos::BitMask PciFabric::getSystemSlots(bool incThc) const
{
	Cosmos::BitMask slots;
	if (incThc && _thctlFabric->findInstrInfo()) 
        slots += _thctlFabric->findInstrInfo()->getSlotId();
    for(auto const &sFab : _slotFabric) 
		if (sFab.second.first->findInstrInfo()) 
            slots += sFab.second.first->findInstrInfo()->getSlotId();
	return slots;
}

Cosmos::BitMask PciFabric::getUnusedSlots(bool incThc) const
{
	Cosmos::BitMask slots;
	if (incThc && !_thctlFabric->hasClaims()) slots += _thctlFabric->getImaSlot();
    for(auto const &sFab : _slotFabric) 
		if (!sFab.second.first->hasClaims()) slots += sFab.first;
	return slots;
}

Phoenix::InstrumentPciFabric &PciFabric::getSlotFabric(unsigned int slotId) const
{
    auto fItr(_slotFabric.find(slotId));
    return (fItr != _slotFabric.end()) ? *fItr->second.first : *_thctlFabric;
}

Phoenix::InstrumentPciFabric &PciFabric::getThctlFabric() const
{
	return *_thctlFabric;
}

void PciFabric::setLoadPort(unsigned slotId, Phoenix::ThcSlotLoadPort *ldPort)
{
    auto fItr(_slotFabric.find(slotId));
    if (fItr != _slotFabric.end()) {
		fItr->second.second = ldPort;
        fItr->second.first->setLoadPort(*ldPort);
    }
}

Phoenix::ImaEventFabric &PciFabric::getEventFabric() const
{
	if (_imaEvents) return *_imaEvents;
	COSMOS_THROW(Cosmos::RuntimeError, 
				 "Phoenix::PciFabric Config Error", "ImaEventFabric not available");
}

void PciFabric::setEventFabric(Phoenix::ImaEventFabric &fab)
{
	if (_imaEvents) 
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "Phoenix::PciFabric Config Error", "ImaEventFabric already set");

	_imaEvents = &fab; 			// Cross reference ourselves.
	fab.setPciFabric(*this);
}

void PciFabric::setBucketId(int id, bool isMasterIma)
{ 
    _bucketId = id;
    _isMasterIma = isMasterIma;
}

void PciFabric::clearLinkedIMA()
{
    _linkedIma = 0;
}

bool PciFabric::isValid() const
{
	return _fabricState >= ValidThctl;
}

//----------------------------------------------------------------------
const char *PciFabric::_fStateName() const
{
	switch(_fabricState) {
	case Init:          return "Undefined";
	case ErrorInFabric: return "**ErrorInFabric**";
	case ValidFabric:   return "ValidFabric";
	case ErrorNoThctl:  return "**ErrorNoTHCTL**";
	case ValidThctl:    return "ValidTHCTL";
	case SetupComplete: return "SetupComplete";
	case CompleteWithErrs: return "*SlotConfigErrs*";
	default:         return "*Unexpected*";
	}
}

//-----------------------------------------------------------------------------
// Finalize the fabric setup, all instruments have been installed.
//  We can check for fabric errors here if there are any.
bool PciFabric::finalizeFabric()
{
	bool err(!_thctlFabric->validateConfig(0));
    for(auto &sFab : _slotFabric) 
		err |= !sFab.second.first->validateConfig(0);
	// Once we are here the fabric is setup is complete (maybe with errors).
	_fabricState = (err) ? CompleteWithErrs : SetupComplete;
	return err;
}

void PciFabric::configFinalize(Core::HWContext&, Core::InstrumentConfig::ConfigMode)
{
	// Nothing to do as part of the typical Instrument Config process
	//  other than set the appropriate state flag.
	_state = (_fabricState == SetupComplete) ? IsAlive : ConfigError;
}

// Currently the PCI fabric can only be reset with a PCI-Reset (CPU Reboot) 
//  so we have nothing to do here.
void PciFabric::selfInit(Core::HWContext&) { }
void PciFabric::selfReset(Core::HWContext&) { }

//---------------------------------------------------------------------------
void PciFabric::proValidateState(Core::HWContext&, Core::InstrumentConfig::SystemState)
{
}

void PciFabric::proStoreStateValues(Core::HWContext&, Core::InstrumentConfig::SystemState)
{
}

//---------------------------------------------------------------------------
