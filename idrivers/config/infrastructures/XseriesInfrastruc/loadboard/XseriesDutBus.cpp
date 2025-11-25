/*************************************************************************\    
* (c) Copyright 2011-2012 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    

#include "XseriesDutBus.h" // Assure can compile standalone.
#include "testerbus/hwaccess/Register.h"
#include "testerbus/resource/ResourceManager.h"

namespace /*unnamed*/ {
	const unsigned int FIRST_REGISTER = 0x80;
	const unsigned int LAST_REGISTER  = 0x8f;
}

using namespace LTXC;
using Xseries::XseriesDutBus;

//------------------------------------------------------------------------------------------------
XseriesDutBus::XseriesDutBus(Core::RegisterBus &bus):
	_backplaneBigBus(bus),
	_rsrcId(&Core::ResourceManager::Reference().getNullResourceGroup())
{
}

XseriesDutBus::~XseriesDutBus()
{
}

std::string XseriesDutBus::getName(bool fullPath) const
{
	if (!fullPath) return "DutBus";
	if (_rsrcId != &Core::ResourceManager::Reference().getNullResourceGroup())
		return _rsrcId->getName()+".DutBus";
	return _backplaneBigBus.getName(true)+"_DutBus";
}

//------------------------------------------------------------------------------------------------
int XseriesDutBus::getBaseRsrc() const
{
	return _rsrcId->getMask().first();
}

const Core::ResourceId &XseriesDutBus::getRsrcId() const
{
	return *_rsrcId;
}

void XseriesDutBus::assignRsrcId(const Core::ResourceId &id)
{
	_rsrcId = &id;
}

//------------------------------------------------------------------------------------------------
void XseriesDutBus::setResource(const Core::Resource &rsrc, Core::Register &reg)
{
	reg.setRsrcCode(0);
}

void XseriesDutBus::write(unsigned int hwaddr, unsigned int hwdata)
{
    hwaddr += FIRST_REGISTER;
	if (hwaddr > LAST_REGISTER) {
		return;
	}
    _backplaneBigBus.write(hwaddr, hwdata);
}

unsigned int XseriesDutBus::read(unsigned int hwaddr)
{
    hwaddr += FIRST_REGISTER;
	if (hwaddr > LAST_REGISTER) {
		return 0x0;
	}
    return _backplaneBigBus.read(hwaddr);
}

//------------------------------------------------------------------------------------------------
Core::HwStatus::TagPtr XseriesDutBus::getTag(unsigned int usDly)
{
	return _backplaneBigBus.getTag(usDly);
}

void XseriesDutBus::tracerMark(const std::string &str)
{
	_backplaneBigBus.tracerMark(str+".DutBus");
}

Core::DataSequencer* XseriesDutBus::createDataSequencer()
{
    return _backplaneBigBus.createDataSequencer();
}

int XseriesDutBus::getDataSeqUid()
{
    return _backplaneBigBus.getDataSeqUid();
}

//------------------------------------------------------------------------------------------------
