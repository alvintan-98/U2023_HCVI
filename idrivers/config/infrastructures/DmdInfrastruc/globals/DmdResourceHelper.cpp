/*************************************************************************\
* (c) Copyright 2010-2011 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
#include "DmdResourceHelper.h" // Assure can compile standalone.
#include "testerbus/resource/Resource.h"
#include "testerbus/resource/ResourceManager.h"

#include <locale>
#include <boost/lexical_cast.hpp>

using namespace LTXC;
using Diamond::DMDResourceHelper;

//---------------------------------------------------------------------------
void DMDResourceHelper::growResourceGroup(std::string const &name, Cosmos::BitMask &newBits)
{
	Core::ResourceManager::Reference().growResourceGroup(name, newBits);
}

//used in the unumbered resource groups with slotchannel syntax
void DMDResourceHelper::growResourceGroup(int slot, std::string chDesig, Cosmos::BitMask &newBits)
{
	std::stringstream fullName;
	
	fullName << "Slot" << slot << "." << chDesig;
	Core::ResourceManager::Reference().growResourceGroup(fullName.str(), newBits);
}


void DMDResourceHelper::createNumberedResourceGroup(int idx, int slot, int maxChns, char const *channelDesignation, 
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
		chnName = "GND";
	}
	else if ( std::string( channelDesignation ) == "SYSTRIGIN") 
	{
		chnName = "SYSTRIGIN_";
		chnName += boost::lexical_cast<std::string>(idx + maxChns * (slot/10));
	}
	else if ( std::string( channelDesignation ) == "SYSTRIGOUT") 
	{
		chnName = "SYSTRIGOUT_";
		chnName += boost::lexical_cast<std::string>(idx + maxChns * (slot/10));
	}
	else
	{
		chnName = getSlotChannelSyntax (idx, slot, channelDesignation);
	}
	
#if 0
	printf( "\t  ###########   getSlotChannelSyntax ( chan %4d, slot %4d, maxChans %3d, chDesg %-20s ) :: %s\n",
			idx, slot, maxChns, channelDesignation, chnName.c_str() );
#endif

	Core::ResourceManager::Reference().createResourceGroup(chnName, mask);
}

int DMDResourceHelper::system2userChannel(int idx, int slot, int numChanPerSlot, int offset)
{
	// offset is the user (UTL) resource instance offset
	return (slot - slot/10) * numChanPerSlot + idx + offset;
}

std::string DMDResourceHelper::getSlotChannelSyntax (int channel,int slot, std::string chDesignation, std::string suffix)
{
	std::stringstream result;
	result << "Slot" << slot << "." << chDesignation << "_" << channel;
	
	if (suffix.length() > 0)
	result << "_" << suffix;
	
#if 0
	printf( "\t  ###########   getSlotChannelSyntax ( chan %4d, slot %4d, des %-20s, suff %-20s ) :: %s\n",
			channel, slot, chDesignation.c_str(), suffix.c_str(), result.str().c_str() );
#endif

	return result.str();
}

std::string DMDResourceHelper::getSlotChannelSyntax (int channel,int slot, std::string chDesignation)
{
	//use this declared string to avoid undefined reference when passing "" directly
	std::string emptyString = "";
	return getSlotChannelSyntax (channel, slot, chDesignation, emptyString);
}

//---------------------------------------------------------------------------
