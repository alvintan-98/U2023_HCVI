#ifndef _XSERIES_XSRESOURCE_HELPER_H_
#define _XSERIES_XSRESOURCE_HELPER_H_
/*************************************************************************\
* (c) Copyright 2010-2013 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
/*! @file
 *
 */
#include "cosmlib/bitmask/BitMask.h"

namespace LTXC
{
	//channel designation prefixes for Slot Channel Syntax
	char const *const UTL_XS_CHDESIG_DP 		= "DP";
	char const *const UTL_XS_CHDESIG_VI 		= "VI";
	char const *const UTL_XS_CHDESIG_CBIT 		= "CBIT";
	char const *const UTL_XS_CHDESIG_SYS_CBIT 	= "SYS_CBIT";
	char const *const UTL_XS_CHDESIG_GND 		= "GND";
	char const *const UTL_XS_CHDESIG_TMU 		= "TMU";
	char const *const UTL_XS_CHDESIG_SYNC 		= "SYNC";
	char const *const UTL_XS_CHDESIG_P5 		= "P5V";
	char const *const UTL_XS_CHDESIG_P12 		= "P12V";
	char const *const UTL_XS_CHDESIG_P15 		= "P15V";
	char const *const UTL_XS_CHDESIG_P48 		= "P48V";
	char const *const UTL_XS_CHDESIG_R5 		= "R5V";
	char const *const UTL_XS_CHDESIG_F24 		= "F24V";
	char const *const UTL_XS_CHDESIG_N5 		= "N5V";
	char const *const UTL_XS_CHDESIG_N15 		= "N15V";
	char const *const UTL_XS_CHDESIG_CAL 		= "CAL";
	char const *const UTL_XS_CHDESIG_SPI 		= "SPI";
	char const *const UTL_XS_CHDESIG_I2C 		= "I2C";
	char const *const UTL_XS_CHDESIG_IN 		= "SYSTRIGIN"; 
	char const *const UTL_XS_CHDESIG_OUT 		= "SYSTRIGOUT";
	char const *const UTL_XS_CHDESIG_IO 		= "IO";
	char const *const UTL_XS_CHDESIG_AWG 		= "AWG";
	char const *const UTL_XS_CHDESIG_DIG 		= "DIG";
	char const *const UTL_XS_CHDESIG_RX 		= "RX";
	char const *const UTL_XS_CHDESIG_TX 		= "TX";
	char const *const UTL_XS_CHDESIG_MP 		= "MP";
	char const *const UTL_XS_CHDESIG_ABUS 		= "ABUS";
	char const *const UTL_XS_CHDESIG_STP 		= "STP";
	char const *const UTL_XS_CHDESIG_RF 		= "RF";
	char const *const UTL_XS_CHDESIG_DCTM 		= "DCTM";
	char const *const UTL_XS_CHDESIG_TMP 		= "TMP";
	char const *const UTL_XS_CHDESIG_DVM 		= "DVM";
	char const *const UTL_XS_CHDESIG_CLK 		= "CLK";
	char const *const UTL_XS_CHDESIG_DIR 		= "DIR";
	char const *const UTL_XS_CHDESIG_HS 		= "HS";
	
	namespace Xseries {
		class XSResourceHelper {
		public:
			static void growResourceGroup(std::string const &name, Cosmos::BitMask &newBits);
			static void growResourceGroup(int slot, std::string chDesig, Cosmos::BitMask &newBits);
			void createNumberedResourceGroup(int idx, int slot, int maxChns, char const *baseName, 
													std::string &chnName, Cosmos::BitMask
const &mask);
			
			static void createNumberedResourceGroup(int relIdx, int tbusSlot, int maxChns, char const *channelDesignation,
                                                    std::string &chnName, Cosmos::BitMask const &mask, int offset);
			static std::string getSlotChannelSyntax (int channel,int slot, std::string
			chDesignation, std::string suffix);
			static std::string getSlotChannelSyntax (int channel,int slot, std::string
			chDesignation);
												

		private: // Disallow any construction
			XSResourceHelper();
			XSResourceHelper(const XSResourceHelper&);
			XSResourceHelper &operator=(const XSResourceHelper&);
		};
	}
}
#endif // _XSERIES_XSRESOURCE_HELPER_H_
