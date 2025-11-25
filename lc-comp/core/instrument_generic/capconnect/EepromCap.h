/*************************************************************************\    
* (c) Copyright 2010-2011 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 *  CAP drivers for:
 *    InstrGeneric.Eeprom
 *
*/

#pragma once

#include "instrument_generic/eeprom/Eeprom.h"
#include "cap/worker/driver/CapFactory.h"

namespace LTXC
{
	namespace Core {
		namespace InstrGeneric { namespace Cap {

			class EepromCap : public Cosmos::CapDriver {
				Eeprom &_eep;
				bool _atEof; // Set based on getS end-of-valid data detection.
				int _len; // Used for string access and to return clear length for flash devices.
				int _addr;
				~EepromCap(); // Only deletable by baseClass destroy method.

				EepromCap(Eeprom&);
				//----------------------------------------------------

				void getName(const Cosmos::Token&, std::string&, Cosmos::CapContext&);
				void getPath(const Cosmos::Token&, std::string&, Cosmos::CapContext&);
				void getSize(const Cosmos::Token&, int&, Cosmos::CapContext&);
				void setAddr(const Cosmos::Token&, int, Cosmos::CapContext&, bool);
				void setLen(const Cosmos::Token&, int, Cosmos::CapContext&, bool);
				void clear (const Cosmos::Token&, int, Cosmos::CapContext&, bool);
				void clrLen(const Cosmos::Token&, int&, Cosmos::CapContext&);
				void writeS(const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);
				void readS (const Cosmos::Token&, std::string&, Cosmos::CapContext&);
				void readSAtEof(const Cosmos::Token&, bool&, Cosmos::CapContext&);
				void writeO(const Cosmos::Token&, const Cosmos::ConstArrayOfOctet&, int,int, Cosmos::CapContext&, bool);
				void readO (const Cosmos::Token&, Cosmos::ArrayOfOctet&, int,int, Cosmos::CapContext&);
				void writeI(const Cosmos::Token&, const Cosmos::ConstArrayOfInt&, int,int, Cosmos::CapContext&, bool);
				void readI (const Cosmos::Token&, Cosmos::ArrayOfInt&, int,int, Cosmos::CapContext&);

			public:
				//----------------------------------------------------
				// All access is thru registered cap interface which is
				//  managed by our Factory which is only object with access.
				class Factory : public Cosmos::CapFactory {
				public:
					Factory(); // Only supported as singleton, exception otherwise.
					~Factory();

					const Cosmos::CapImpl::DriverDesc &getDescription() const;
					EepromCap *driverTokenHandler (Cosmos::CapContext&, Cosmos::CapImpl::CallBack*);
					static const Cosmos::CapRoute::Node *stuff(Cosmos::CapContext&, Eeprom&);

					void doInit(Cosmos::CapContext&);
					void doReset(Cosmos::CapContext&);

				private: // Disallow any copies.
					Factory(const Factory&);
					Factory &operator=(const Factory&);
				};

			private: // Disallow copies of any kind.
				EepromCap(const EepromCap&);
				EepromCap &operator=(const EepromCap&);
			};
		}}
	}
}
