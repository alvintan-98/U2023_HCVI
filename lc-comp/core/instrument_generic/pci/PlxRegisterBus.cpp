/*************************************************************************\    
* (c) Copyright 2010-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "PlxRegisterBus.h" // Assure can compile standalone
#include "testerbus/hwaccess/Register.h"

using namespace LTXC;
using Core::PlxRegisterBus;

PlxRegisterBus::PlxRegisterBus(Core::PciDevice &p, const std::string &n, int id):
	_pciDev(p), _name(n), _memMap(p.getBar(id)), _addrMask(p.getBarSize(id)-1)
{
	if (!_memMap) _addrMask = 0;
	else _addrMask &= ~3; // Mask lower bits for a 32bit aligned address.
}

PlxRegisterBus::~PlxRegisterBus()
{
}

std::string PlxRegisterBus::getName(bool fullPath) const 
{
	if (!fullPath) 
		return _name.empty() ? _pciDev.getName() : _name;

	std::stringstream busName;
	try {
		busName<<_pciDev.getInstrInfo().getPathName();
	}
	catch (...) {
		busName<<_pciDev.getName()<<":PciID"<<std::hex<<_pciDev.getPciId()<<std::dec;
		if (_name.empty()) return busName.str();
	}
	Cosmos::BaseException::clearException();
	busName<<".";
	if (_name.empty()) busName<<_pciDev.getName();
	else busName<<_name;
	return busName.str();
}

unsigned int PlxRegisterBus::mapToHw(unsigned int funcC, Core::RegisterBus::RegException&, Core::Register&, bool)
{
	return funcC & _addrMask;
}

void PlxRegisterBus::setResource(const Core::Resource&, Core::Register& reg)
{
	reg.setRsrcCode(0);
}

void PlxRegisterBus::write(unsigned int hwaddr, unsigned int value)
{
	if (_memMap) 
		*((volatile unsigned int *)(hwaddr + (unsigned char *)_memMap)) = value;
}

unsigned int PlxRegisterBus::read(unsigned int hwaddr)
{
	if (!_memMap) return 0;
	return *((volatile unsigned int *)(hwaddr + (unsigned char *)_memMap));
}

Core::HwStatus::TagPtr PlxRegisterBus::getTag(unsigned int udly) 
{
	// Do a dummy read of location 0(slot0/vendorId) on the .
	read(0);
	// This assures the data path is flushed up to the current data.
	return new BasicDelayTag(udly);
}

//---------------------------------------------------------------------------
