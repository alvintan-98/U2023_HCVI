/*************************************************************************\    
* (c) Copyright 2002-2009 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 * Sim InstrumentIdEeprom.  Used to for Simulation TesterIf_Instruments.
 * 
 *
*/
/*
Acknowledgments: Copied from XTOS system SW.
*/

#pragma once

#include "Eeprom.h"

namespace LTXC
{
	namespace Core {

		class SimEeprom : public HwEeprom {
		public:
			SimEeprom(const InstrumentInfo &iInfo, const std::string &name, int size);
			~SimEeprom();

		protected:
			int eRead (HWContext&, int, unsigned char data[], int);
			int eWrite(HWContext&, int, const unsigned char data[], int, bool, bool);
		private:
			SimEeprom(const SimEeprom&); //! Disallow
			SimEeprom &operator=(const SimEeprom&); //! Disallow
		};
	}
}

