/*************************************************************************\    
* (c) Copyright 2010-2011 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 *  CAP drivers for:
 *    InstrGeneric.SPI, providing access to the instrument Spi interfaces.
 *
*/

#pragma once

#include "instrument_generic/spi/SpiBus.h"
#include "cap/worker/driver/CapFactory.h"

namespace LTXC
{
	namespace Core {
		namespace InstrGeneric { namespace Cap {

			class SpiBusCap : public Cosmos::CapDriver {

				SPI_Bus &_spi;

				int _devType;  // Selected device eeprom / flash.
				int _mhzSpeed; // Speed of bus upto 50MHz.
				SPI_Bus::SpiMode _spiMode;  // Raw-SpiMode

				// Selection Locked flag, once locked port / type / device cannot change.
				bool _locked; // Lock initiated by first data transaction.
				bool _maintainCs; // Raw-mode, Maintain Cs across activities.

				~SpiBusCap(); // Only deletable by baseClass destroy method.

				SpiBusCap(SPI_Bus&);

				//----------------------------------------------------------
				// Registered callbacks:
				void getName   (const Cosmos::Token&, std::string&, Cosmos::CapContext&);
				void getPath   (const Cosmos::Token&, std::string&, Cosmos::CapContext&);
				void setType   (const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);
				void getType   (const Cosmos::Token&,       std::string&, Cosmos::CapContext&);
				void setSpeed  (const Cosmos::Token&,                int, Cosmos::CapContext&, bool);
				void getSpeed  (const Cosmos::Token&,               int&, Cosmos::CapContext&);
				void setMode   (const Cosmos::Token&,                int, Cosmos::CapContext&, bool);
				void getMode   (const Cosmos::Token&,               int&, Cosmos::CapContext&);
				void doesExist (const Cosmos::Token&,              bool&, Cosmos::CapContext&);
				void hasErr    (const Cosmos::Token&,              bool&, Cosmos::CapContext&);
				void rawFlgs   (const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);

				void doWrite   (const Cosmos::Token&, const Cosmos::ConstArrayOfOctet&, int,int, Cosmos::CapContext&, bool);
				void doRead    (const Cosmos::Token&,            Cosmos::ArrayOfOctet&, int,int, Cosmos::CapContext&);

			public:
				//----------------------------------------------------
				// All access is thru registered cap interface which is
				//  managed by our Factory which is only object with access.
				class Factory : public Cosmos::CapFactory {
				public:
					Factory(); // Only supported as singleton, exception otherwise.
					~Factory();

					const Cosmos::CapImpl::DriverDesc &getDescription() const;
					SpiBusCap *driverTokenHandler (Cosmos::CapContext&, Cosmos::CapImpl::CallBack*);
					static const Cosmos::CapRoute::Node *stuff(Cosmos::CapContext&, SPI_Bus&);

					void doInit(Cosmos::CapContext&);
					void doReset(Cosmos::CapContext&);

				private: // Disallow any copies.
					Factory(const Factory&);
					Factory &operator=(const Factory&);
				};

			private: // Disallow copies of any kind.
				SpiBusCap(const SpiBusCap&);
				SpiBusCap &operator=(const SpiBusCap&);
			};
		}}
	}
}
