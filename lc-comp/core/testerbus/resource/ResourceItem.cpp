/*************************************************************************\    
* (c) Copyright 2002-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "cosmlib/exception/Exceptions.h"
#include "testerbus/instrument/InstrumentBase.h"
#include "ResourceManager.h"

using namespace LTXC;
using Core::ResourceItem;

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
// Function local static variables must be global to module so they are 
//  instanciated at library load time to be thread safe.
namespace {
	std::map<std::string, std::set<std::string> > const rsrcItemEmptyMap;
}

//-----------------------------------------------------------------------------
namespace LTXC { namespace Core { // Helper function to print a ResourceId
	std::ostream &operator<<(std::ostream &str, const ResourceId &rhs) { 
		rhs.print(str); return str;
	}
}}

//-----------------------------------------------------------------------------
ResourceItem::ResourceItem(int rnum, const Core::InstrumentInfo &info, Core::RegisterBus &bus): 
	_rsrcNum(rnum), _iInfo(info), _regBus(bus), _name(unNamedRsrc), _site(-1), _atMap(rsrcItemEmptyMap)
{
	if (rnum >= 0) _mask += rnum; 
}

//-----------------------------------------------------------------------------
ResourceItem::ResourceItem(int rnum, const Core::InstrumentInfo &info, Core::RegisterBus &bus, AttributeMap& atMap): 
	_rsrcNum(rnum), _iInfo(info), _regBus(bus), _name(unNamedRsrc), _site(-1), _atMap(atMap)
{
	if (rnum >= 0) _mask += rnum; 
}

//-----------------------------------------------------------------------------
ResourceItem::~ResourceItem() 
{
}

//-----------------------------------------------------------------------------
Core::InstrumentBase *ResourceItem::currInstrumentBase() const
{
	if (_rsrcNum >= 0) return &_iInfo.getInstrBase(); 
	return 0;
}

//-----------------------------------------------------------------------------
Core::Instrument &ResourceItem::getInstrument() const
{
	if (_rsrcNum >= 0) return _iInfo.getInstr(); 

	COSMOS_THROW(Cosmos::RuntimeError,
				 "TesterBus::ResourceItem::getInstrument not valid",
				 ("rsrc name: "+getName()));
}

//-----------------------------------------------------------------------------
int ResourceItem::getInstrRelativeId() const
{
	if (_rsrcNum >= 0) {			// Assure slot# resource returns -1 for relative id.
		int base = _iInfo.getBaseRsrc();
		int max  = _iInfo.getInstrBase().getResourceSpaceSize() + base;
		if ((_rsrcNum >= base) && (_rsrcNum <= max))
			return _rsrcNum - base;
	}
	return -1;
}

//-----------------------------------------------------------------------------
const std::set<std::string> &ResourceItem::getAttribute(const std::string &token) const
{
	AttributeMap::const_iterator itr = _atMap.find(token);
	if (itr != _atMap.end()) return itr->second;
	return _iInfo.getAttribute(token);
}

//-----------------------------------------------------------------------------
int ResourceItem::getSiteId() const
{
	if (_site >= 0) return _site;
	const ResourceManager::SiteGroups siteGrps = ResourceManager::Reference().getSiteGroups();
	if (siteGrps.size() == 1) return siteGrps.begin()->first;
	if (siteGrps.size() <= 0) return 0;
	return -1;
}

//-----------------------------------------------------------------------------
void ResourceItem::print(std::ostream &ostr) const
{
	ostr <<"Rsrc["<<_rsrcNum<<"]:"<<_iInfo.getName()<<"[" 
		 <<getInstrRelativeId()<<"]:Site"<<_site<<"== "<<_name;
}

//-----------------------------------------------------------------------------
