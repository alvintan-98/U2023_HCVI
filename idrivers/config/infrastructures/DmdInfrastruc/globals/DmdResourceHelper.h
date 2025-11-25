#ifndef _DIAMOND_DMDRESOURCE_HELPER_H_
#define _DIAMOND_DMDRESOURCE_HELPER_H_
/*************************************************************************\
* (c) Copyright 2010-2011 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
/*! @file
 *
 *  Helper methods for Diamond system TesterBus resource construction
 *   using the UTLChannel construction method.
 *   This builds on the installed TesterBus::UserSystemTranslator 
 *   which provides the TesterBus (HW) specific slot to UTL calculation method.
 *
 *  UTL channels and resource names are constructed using a linear numbering
 *  sequence based on instrument type and the max number of system slots.
 *  This requires the system (UTL) slot numbering to be a contiguous sequence.
 *
 */
#include "cosmlib/bitmask/BitMask.h"

namespace LTXC
{
	namespace Diamond {
		class DMDResourceHelper {
		public:
			static void growResourceGroup(std::string const &name, Cosmos::BitMask &newBits);
			static void growResourceGroup(int slot, std::string chDesig, Cosmos::BitMask &newBits);
			
			static void createNumberedResourceGroup(int relIIdx, int tbusSlot, int maxChns, const char *baseName,
													std::string &chnName, const Cosmos::BitMask &mask);
			static int system2userChannel(int relIIdx, int tbusSlot, int maxChns, int offset);

			static std::string getSlotChannelSyntax (int channel, int slot, std::string chDesignation, std::string suffix);
			static std::string getSlotChannelSyntax (int channel, int slot, std::string chDesignation);

		private: // Disallow any construction
			DMDResourceHelper();
			DMDResourceHelper(const DMDResourceHelper&);
			DMDResourceHelper &operator=(const DMDResourceHelper&);
		};
	}
}
#endif // _DIAMOND_DMDRESOURCE_HELPER_H_
