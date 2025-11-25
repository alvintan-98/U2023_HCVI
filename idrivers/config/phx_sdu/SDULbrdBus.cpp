/*************************************************************************\    
* (c) Copyright 2011-2011 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "SDULbrdBus.h" // Assure can compile standalone.
#include "testerbus/hwaccess/Register.h"
#include "testerbus/resource/ResourceManager.h"

#include "registers/SDU.h"

using namespace LTXC;
using Phoenix::SDULbrdBus;

//------------------------------------------------------------------------------------------------
SDULbrdBus::SDULbrdBus(Core::RegisterBus &bus):
	_sduBus(bus),
	_rsrcId(&Core::ResourceManager::Reference().getNullResourceGroup())
{
}

SDULbrdBus::~SDULbrdBus()
{
}

std::string SDULbrdBus::getName(bool fullPath) const
{
	if (!fullPath) return "LbrdBus";
	if (_rsrcId != &Core::ResourceManager::Reference().getNullResourceGroup())
		return _rsrcId->getName()+".LbrdBus";
	return _sduBus.getName(true)+"_LbrdBus";
}

//------------------------------------------------------------------------------------------------
int SDULbrdBus::getBaseRsrc() const
{
	return _rsrcId->getMask().first();
}

const Core::ResourceId &SDULbrdBus::getRsrcId() const
{
	return *_rsrcId;
}

void SDULbrdBus::assignRsrcId(const Core::ResourceId &id)
{
	_rsrcId = &id;
}

//------------------------------------------------------------------------------------------------
void SDULbrdBus::setResource(const Core::Resource &rsrc, Core::Register &reg)
{
	reg.setRsrcCode(0);
}

void SDULbrdBus::write(unsigned int hwaddr, unsigned int hwdata)
{
    using namespace SDU::SEG1::SDU;
    _sduBus.write(LB_RBUS, (((hwaddr << LB_RBUS_ADDR_OFFSET) & LB_RBUS_ADDR) |
							((hwdata << LB_RBUS_DATA_OFFSET) & LB_RBUS_DATA)));
}

unsigned int SDULbrdBus::read(unsigned int hwaddr)
{
    using namespace SDU::SEG1::SDU;
    _sduBus.write(LB_RBUS, (LB_RBUS_CMD | // Issue read.
							((hwaddr << LB_RBUS_ADDR_OFFSET) & LB_RBUS_ADDR)));
    return (_sduBus.read(LB_RBUS) & LB_RBUS_DATA) >> LB_RBUS_DATA_OFFSET;
}

//------------------------------------------------------------------------------------------------
Core::HwStatus::TagPtr SDULbrdBus::getTag(unsigned int usDly)
{
	return _sduBus.getTag(usDly);
}

void SDULbrdBus::tracerMark(const std::string &str)
{
	_sduBus.tracerMark(str+".LbrdBus");
}

Core::DataSequencer* SDULbrdBus::createDataSequencer()
{
    return _sduBus.createDataSequencer();
}

int SDULbrdBus::getDataSeqUid()
{
    return _sduBus.getDataSeqUid();
}

//------------------------------------------------------------------------------------------------
