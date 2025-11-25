#ifndef _PHOENIX_CPI_EEP_H_
#define _PHOENIX_CPI_EEP_H_
/*************************************************************************\    
* (c) Copyright 2002-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    

#include "instrument_generic/eeprom/Eeprom.h"

namespace LTXC
{
	namespace Phoenix {

		class CpiIdEep : public Core::EepromSection {
		public:
			enum SecType { Scratch, InstrId, AdapterId, InterposerId, FlyoverId, BaseId, Spare };
			CpiIdEep(const Core::InstrumentInfo &iInfo, SecType, Core::HwEeprom&);
			~CpiIdEep();

		private: // Disallow copies of any kind.
			CpiIdEep(const CpiIdEep&);
			CpiIdEep &operator=(const CpiIdEep&);
		};

		class CpiFlash : public Core::EepromSection {
		public:
			enum SecType { Code, Scratch, CalData, History };
			CpiFlash(const Core::InstrumentInfo &iInfo, SecType, Core::HwEeprom&);
			~CpiFlash();

			virtual int getBaseAddr() const;
			virtual int     getSize() const;

		protected:
			enum SecType _secType;

		private: // Disallow copies of any kind.
			CpiFlash(const CpiFlash&);
			CpiFlash &operator=(const CpiFlash&);
		};
	}
}

#endif //_PHOENIX_CPI_EEP_H_










