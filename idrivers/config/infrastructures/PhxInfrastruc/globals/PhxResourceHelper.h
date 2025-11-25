#ifndef _PHOENIX_PHXRESOURCE_HELPER_H_
#define _PHOENIX_PHXRESOURCE_HELPER_H_
/*************************************************************************\
* (c) Copyright 2010-2011 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
/*! @file
 *
 *  Helper methods for Phoenix system TesterBus resource construction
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
	//channel designation prefixes for Slot Channel Syntax
	char const *const UTL_PHX_CHDESIG_DP 		= "DP";
	char const *const UTL_PHX_CHDESIG_VI 		= "VI";
	char const *const UTL_PHX_CHDESIG_CBIT 		= "CBIT";
	char const *const UTL_PHX_CHDESIG_SYS_CBIT 	= "SYS_CBIT";
	char const *const UTL_PHX_CHDESIG_GND 		= "GND";
	char const *const UTL_PHX_CHDESIG_TMU 		= "TMU";
	char const *const UTL_PHX_CHDESIG_SYNC 		= "SYNC";
	char const *const UTL_PHX_CHDESIG_P5 		= "P5V";
	char const *const UTL_PHX_CHDESIG_P12 		= "P12V";
	char const *const UTL_PHX_CHDESIG_P15 		= "P15V";
	char const *const UTL_PHX_CHDESIG_P48 		= "P48V";
	char const *const UTL_PHX_CHDESIG_R5 		= "R5V";
	char const *const UTL_PHX_CHDESIG_F24 		= "F24V";
	char const *const UTL_PHX_CHDESIG_N5 		= "N5V";
	char const *const UTL_PHX_CHDESIG_N15 		= "N15V";
	char const *const UTL_PHX_CHDESIG_CAL 		= "CAL";
	char const *const UTL_PHX_CHDESIG_SPI 		= "SPI";
	char const *const UTL_PHX_CHDESIG_I2C 		= "I2C";
	char const *const UTL_PHX_CHDESIG_I2CID 	= "I2CID";
	char const *const UTL_PHX_CHDESIG_IN 		= "SYSTRIGIN"; 
	char const *const UTL_PHX_CHDESIG_OUT 		= "SYSTRIGOUT";
	char const *const UTL_PHX_CHDESIG_IO 		= "IO";
	char const *const UTL_PHX_CHDESIG_AWG 		= "AWG";
	char const *const UTL_PHX_CHDESIG_DIG 		= "DIG";
	char const *const UTL_PHX_CHDESIG_RX 		= "RX";
	char const *const UTL_PHX_CHDESIG_TX 		= "TX";
	char const *const UTL_PHX_CHDESIG_MP 		= "MP";
	char const *const UTL_PHX_CHDESIG_ABUS 		= "ABUS";
	char const *const UTL_PHX_CHDESIG_STP 		= "STP";
	
	
	namespace Core {
		class ResourceId;
	}
	namespace Phoenix {
		class PHXResourceHelper {
		public:
			static Core::ResourceId const &growResourceGroup(int slot, std::string chDesig, Cosmos::BitMask &newBits);
			
			static Core::ResourceId const &growResourceGroup(std::string const &name, Cosmos::BitMask &newBits);
			static void createNumberedResourceGroup(int relIdx, int tbusSlot, int
			maxChns, char const *channelDesignation,
			                                        std::string &chnName, Cosmos::BitMask const &mask, int offset = 1);
			static int system2userChannel(int relIIdx, int tbusSlot, int maxChns, int offset);
			static int getSystemIma(int tbusSlot);
			
			static std::string getSlotChannelSyntax (int channel, int slot, std::string chDesignation, std::string suffix);
			static std::string getSlotChannelSyntax (int channel, int slot, std::string chDesignation);

		private: // Disallow any construction
			PHXResourceHelper();
			PHXResourceHelper(const PHXResourceHelper&);
			PHXResourceHelper &operator=(const PHXResourceHelper&);
		};
	}
}
#endif // _PHOENIX_PHXRESOURCE_HELPER_H_
