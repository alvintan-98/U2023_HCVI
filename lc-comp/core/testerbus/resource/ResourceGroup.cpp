/*************************************************************************\    
* (c) Copyright 2002-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "ResourceGroup.h" // Assure can build standalone.
#include "ResourceItem.h"
#include "ResourceManager.h"

using namespace LTXC;
using Core::ResourceGroup;

//-----------------------------------------------------------------------------
ResourceGroup::ResourceGroup(const std::string &name): 
	_name(name), _updCount(0)
{
}

//-----------------------------------------------------------------------------
void ResourceGroup::print(std::ostream &ostr) const
{
	if (_mask.isSingle()) {
		if (_mask.first() < 256) 
			ostr << "Group("<<getName()<< ") == Slot["<<_mask.first()<<"]";
		else 
			ostr << "Group("<<getName()<< ") == Rsrc["<<_mask.first()<<"] "
				 << ResourceManager::Reference().getResourceItem(_mask.first()).getName();
	}
	else 
		ostr << "Group("<<getName()<< "): "<<getMask();
}

//-----------------------------------------------------------------------------
