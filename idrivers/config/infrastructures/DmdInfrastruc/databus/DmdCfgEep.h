#ifndef _DIAMOND_DMD_CFGEEP_H_
#define _DIAMOND_DMD_CFGEEP_H_
/*************************************************************************\    
* (c) Copyright 2002-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 *  Diamond DMD Cfg eeprom allocation definition.
 *   The DMD cfg eeprom exists on all boards and is wired to the PLX9656.
 *   -------------------------------------------------
 *   DmdCfgEep: a 512 byte eeprom.
 *     Space allocation:
 *        9656 + DMD configInfo:  0 to 191.
 *        Diag Scratch pad:     192 to 255.
 *        Spare:                256 to 511.  (?? Future usage as TesterBus InstrId ??)
*/
#include "instrument_generic/eeprom/Eeprom.h"

namespace LTXC
{
	namespace Diamond {

		class DmdCfgEep : public Core::EepromSection {
		public:
			enum SecType { Config, Scratch, Spare };
			DmdCfgEep(SecType, Core::HwEeprom&);
			~DmdCfgEep();

			static unsigned int rawSize(); // Raw size of hwEeprom

		private: // Disallow copies of any kind.
			DmdCfgEep(const DmdCfgEep&);
			DmdCfgEep &operator=(const DmdCfgEep&);
		};
	}
}
#endif //_DIAMOND_DMD_CFGEEP_H_
