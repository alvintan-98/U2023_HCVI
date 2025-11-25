/*************************************************************************\
* (c) Copyright 2010-2011 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
#include "XSeriesResourceHelper.h" // Assure can compile standalone.
#include "testerbus/resource/Resource.h"
#include "testerbus/resource/ResourceManager.h"

#include <locale>
#include <boost/lexical_cast.hpp>

using namespace LTXC;
using Xseries::XSResourceHelper;

//---------------------------------------------------------------------------
void XSResourceHelper::growResourceGroup(std::string const &name, Cosmos::BitMask &newBits)
{
	Core::ResourceManager::Reference().growResourceGroup(name, newBits);
}

//used in the unumbered resource groups with slotchannel syntax
void XSResourceHelper::growResourceGroup(int slot, std::string chDesig, Cosmos::BitMask &newBits)
{
	std::stringstream fullName;
	
	fullName << "Slot" << slot << "." << chDesig;
	Core::ResourceManager::Reference().growResourceGroup(fullName.str(), newBits);
}

void XSResourceHelper::createNumberedResourceGroup(int relIdx, int tbusSlot, int maxChns, char const *channelDesignation,
                                                    std::string &chnName, Cosmos::BitMask const &mask, int offset)
{
	//special resources
	if ( std::string( channelDesignation ) == "SYS_CBIT") 
	{
		/*system CBITs should be 'CBIT_<CHANNEL>', while specific CBIT resources will go through
		getSlotChannelSyntax*/
		chnName = "CBIT_";
		chnName += boost::lexical_cast<std::string>(relIdx);
	}
	else if ( std::string( channelDesignation ) == "GND") 
	{
#if 0
		chnName = "GND_";
		chnName += boost::lexical_cast<std::string>(relIdx);
#slse
		chnName = "GND";
#endif
	}
	else
	{
		chnName = getSlotChannelSyntax (relIdx, tbusSlot, channelDesignation);
	}
	
	Core::ResourceManager::Reference().createResourceGroup(chnName, mask);
}

void XSResourceHelper::createNumberedResourceGroup(int idx, int slot, int maxChns, char const
*channelDesignation, 
													std::string &chnName, Cosmos::BitMask const &mask)
{
	//special resources
	if ( std::string( channelDesignation ) == "SYS_CBIT") 
	{
		/*system CBITs should be 'CBIT_<CHANNEL>', while specific CBIT resources will go through
		getSlotChannelSyntax*/
		chnName = "CBIT_";
		chnName += boost::lexical_cast<std::string>(idx);
	}
	else if ( std::string( channelDesignation ) == "GND") 
	{
#if 0
		chnName = "GND_";
		chnName += boost::lexical_cast<std::string>(idx);
#else
		chnName = "GND";
#endif
	}
	else
	{
		chnName = getSlotChannelSyntax (idx, slot, channelDesignation);
	}
	
	Core::ResourceManager::Reference().createResourceGroup(chnName, mask);
}

std::string XSResourceHelper::getSlotChannelSyntax (int channel,int slot, std::string chDesignation, std::string suffix)
{
	std::stringstream result;
	result << "Slot" << slot << "." << chDesignation << "_" << channel;
	
	if (suffix.length() > 0)
	result << "_" << suffix;
	
	return result.str();
}

std::string XSResourceHelper::getSlotChannelSyntax (int channel,int slot, std::string chDesignation)
{
	return getSlotChannelSyntax (channel, slot, chDesignation, "");
}

//---------------------------------------------------------------------------
