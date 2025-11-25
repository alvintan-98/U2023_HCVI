/*************************************************************************\    
* (c) Copyright 2002-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 * Common Id information eeprom interface
 *  Owns the data management of InstrumentId information in an eeprom
 *   Provides writer (used by ConfigUpdater) 
 *        and reader (used by Instr config process).
 *
*/
/*
Acknowledgments: Copied from XTOS system SW.
*/

#pragma once

#include "instrument_generic/eeprom/Eeprom.h"

namespace LTXC
{
	namespace Core {
		class InstrumentId;

		class IdEeprom {
			Eeprom    *_myEeprom; // Own's eeprom (free's it on destruction).
			InstrumentId *_parId; // The id to maintain constent with eeprom.

		protected:
			Eeprom   &eeprom() { return *_myEeprom; }

			InstrumentId &getParentId();

			int _extractString(const Cosmos::ArrayOfOctet&, int i, std::string&);
			int _addString(Cosmos::ArrayOfOctet&, int i, char leader, const std::string&);

		public:
			IdEeprom(Eeprom*);  // Own's eeprom (free's it on destruction), exception if not given.
			virtual ~IdEeprom();

			virtual void registerId(InstrumentId &id);
			const InstrumentId &getId() const;

			virtual bool updateInstrId(HWContext&); // Eeprom -> parent InstrumentId.
			virtual void updateEepromInfo(HWContext&, const InstrumentId&); // InstrumentId -> Eeprom (and parent Id).

		private: //! Disallow copies of any kind.
			IdEeprom(const IdEeprom&);
			IdEeprom &operator=(const IdEeprom&);
		};
	}
}

