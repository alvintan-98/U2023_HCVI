/*************************************************************************\
* (c) Copyright 2010-2011 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
#include "PhxResourceHelper.h" // Assure can compile standalone.
#include "testerbus/resource/Resource.h"
#include "testerbus/resource/ResourceManager.h"

#include <locale>
#include <boost/lexical_cast.hpp>

using namespace LTXC;
using Phoenix::PHXResourceHelper;

namespace {
	// please refer to http://ca-wiki.ltx.com/twiki/bin/view/Drivers/PhoenixSlotNumbering
	int const MAX_BUCKETS(2); //!< maximum supported number of buckets
	int const MAX_PHYSICAL_SLOTS_PER_BUCKET(20); //!< maximum number of user physical slots per bucket
	int const MAX_LOGICAL_SLOTS_PER_BUCKET(32); //!< maximum number of software logical slots per bucket
	int const MAX_PHYSICAL_SLOTS(MAX_PHYSICAL_SLOTS_PER_BUCKET * MAX_BUCKETS); //!< total available user physical slots per Phoenix tester

	//! Returns the slot index within a bucket
	int GetBucketSlot(int slotPHX /* phx slot absolute index starting from 0 */) {
		return slotPHX % MAX_LOGICAL_SLOTS_PER_BUCKET;
	}
}

//---------------------------------------------------------------------------
Core::ResourceId const &PHXResourceHelper::growResourceGroup(std::string const &name, Cosmos::BitMask &newBits)
{
	return Core::ResourceManager::Reference().growResourceGroup(name, newBits);
}

//used in the unumbered resource groups with slotchannel syntax
Core::ResourceId const &PHXResourceHelper::growResourceGroup(int slot, std::string chDesig, Cosmos::BitMask &newBits)
{
	std::stringstream fullName;
	
	fullName << "Slot" << slot << "." << chDesig;
	return Core::ResourceManager::Reference().growResourceGroup(fullName.str(), newBits);
}

void PHXResourceHelper::createNumberedResourceGroup(int relIdx, int tbusSlot, int maxChns, char const *channelDesignation,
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
	else if ( std::string( channelDesignation ) == "SDUIO") 		//	need an old style resource - pre Slot/Channel
	{
		chnName = "SDUIO";
		chnName += boost::lexical_cast<std::string>(tbusSlot + 1);
	}
	else if ( std::string( channelDesignation ) == "SDUI2C") 		//	need an old style resource - pre Slot/Channel
	{
		chnName = "SDUI2C";
		chnName += boost::lexical_cast<std::string>(tbusSlot + 1);
	}
	else if ( std::string( channelDesignation ) == "GND")
	{
		chnName = "GND";
	}
	else
	{
		chnName = getSlotChannelSyntax (relIdx, tbusSlot, channelDesignation);
	}
	
#if 0
	printf( "\t  ###########   getSlotChannelSyntax ( chan %4d, slot %4d, maxChans %3d, chDesg %-20s ) :: %s\n",
			relIdx, tbusSlot, maxChns, channelDesignation, chnName.c_str() );
#endif

	Core::ResourceManager::Reference().createResourceGroup(chnName, mask);
}

int PHXResourceHelper::system2userChannel(int idx, int slot, int maxChans, int offset)
{
	// offset is the user (UTL) resource instance offset
	return (getSystemIma(slot) * MAX_PHYSICAL_SLOTS_PER_BUCKET + GetBucketSlot(slot)) * maxChans +idx + offset;
}

//! Returns the bucket/IMA index
int PHXResourceHelper::getSystemIma(int tbusSlot /* phx slot absolute index starting from 0 */)
{
	return tbusSlot / MAX_LOGICAL_SLOTS_PER_BUCKET;
}


std::string PHXResourceHelper::getSlotChannelSyntax (int channel,int slot, std::string chDesignation, std::string suffix)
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

std::string PHXResourceHelper::getSlotChannelSyntax (int channel,int slot, std::string chDesignation)
{
	std::string empty = "";
	return getSlotChannelSyntax (channel, slot, chDesignation, empty);
}

//---------------------------------------------------------------------------
