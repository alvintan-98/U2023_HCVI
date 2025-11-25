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
 *    InstrGeneric.I2C, providing access to the instrument I2c interfaces.
 *      Contains generic device support with 1&2byte address eeproms (t0/t1). 
 *
*/

#pragma once

#include "cosmlib/bitmask/BitMask.h"
#include "instrument_generic/i2c/I2cBus.h"
#include "cap/worker/driver/CapFactory.h"

namespace LTXC
{
	namespace Core {
		namespace InstrGeneric { namespace Cap {

			class I2cBusCap : public Cosmos::CapDriver {

				I2C_Bus &_i2c;

				int _devType;  // Selected device type.
				int _devId;    // Selected device Id, -1 = not selected.
				int _eepSize;  // Size of selected eeproms.
				I2C_Bus::Speed _speed;    // Speed of bus (100,400,1000) KHz.

				// Selection Locked flag, once locked port / type / device cannot change.
				bool     _locked; // Lock initiated by first data transaction.

				Cosmos::BitMask _availIds; // Available Id's of selected type.
				Cosmos::BitMask _collIds;  // Ids that have detected a collision.
				void _findDevs(HWContext&);

				//----------------------------------------------------------
				// Interactive flags.
				bool _issueStartBefore; // Raw mode flags. Reset to false after data transaction.
				bool _issueStopAfter;

				bool _acqOK;   // Last transaction ok flag.

				~I2cBusCap(); // Only deletable by baseClass destroy method.

				I2cBusCap(I2C_Bus&);

				//----------------------------------------------------------
				// Registered callbacks:
				void getName   (const Cosmos::Token&, std::string&, Cosmos::CapContext&);
				void getPath   (const Cosmos::Token&, std::string&, Cosmos::CapContext&);
				void setType   (const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);
				void getType   (const Cosmos::Token&,       std::string&, Cosmos::CapContext&);
				void setSpeed  (const Cosmos::Token&,                int, Cosmos::CapContext&, bool);
				void getSpeed  (const Cosmos::Token&,               int&, Cosmos::CapContext&);
				void setDev    (const Cosmos::Token&,                int, Cosmos::CapContext&, bool);
				void getDev    (const Cosmos::Token&,               int&, Cosmos::CapContext&);
				void availDevs (const Cosmos::Token&, Cosmos::ArrayOfInt&, int,int, Cosmos::CapContext&);
				void collDevs  (const Cosmos::Token&, Cosmos::ArrayOfInt&, int,int, Cosmos::CapContext&);
				void hasColl   (const Cosmos::Token&,               int&, Cosmos::CapContext&);
				void doesExist (const Cosmos::Token&,              bool&, Cosmos::CapContext&);
				void acqOK     (const Cosmos::Token&,              bool&, Cosmos::CapContext&);
				void rawFlgs   (const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);

				void wrByte    (const Cosmos::Token&,      unsigned char, Cosmos::CapContext&, bool);
				void rdByte    (const Cosmos::Token&,     unsigned char&, Cosmos::CapContext&);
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
					I2cBusCap *driverTokenHandler (Cosmos::CapContext&, Cosmos::CapImpl::CallBack*);
					static const Cosmos::CapRoute::Node *stuff(Cosmos::CapContext&, I2C_Bus&);

					void doInit(Cosmos::CapContext&);
					void doReset(Cosmos::CapContext&);

				private: // Disallow any copies.
					Factory(const Factory&);
					Factory &operator=(const Factory&);
				};

			private: // Disallow copies of any kind.
				I2cBusCap(const I2cBusCap&);
				I2cBusCap &operator=(const I2cBusCap&);
			};
		}}
	}
}
