#pragma once
/*************************************************************************\    
* (c) Copyright 2010-2012 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
/*! @file
 *
 *   Sample instrument plug on module with an IdEeprom.
 *    This module presence is determined by the validId method,
 *    which used the I2c device detect method.
 *
*/
#include "config/infrastructures/PhxInfrastruc/databus/CPInModule.h"
#include "core/testerbus/hwaccess/RegisterBus.h"
#include "core/instrument_generic/jtag/JTagPort.h"
#include "cosmos/cosmlib/thread_support/AsyncFifo.h"
#include "cosmos/cosmlib/array/ArrayDefinitions.h"
#include "core/instrument_generic/jtag/JTagAccess.h"
#include "cosmos/cosmlib/bitmask/BitMask.h"
#include "cosmos/cosmlib/exception/Exceptions.h"
#include "core/testerbus/instrument/InstrumentInfo.h"
#include "cosmos/cosmlib/numeric/AutoValues.h"
#include "cosmos/cosmlib/thread_support/Mutex.h"
#include "cosmos/cosmlib/token/Token.h"
#include "cosmos/cosmlib/string_util/PooledString.h"
#include "core/instrument_generic/testsupport/TestHydrant.h"

namespace LTXC
{
	namespace ICpiSupport
	{
		class NightHawkNonCPLDModule : public Core::InstrumentModule
		{
			public:
                NightHawkNonCPLDModule(Core::InstrumentInfo& iInfo, const std::string &name, const Phoenix::CpiIdEep::SecType section, Phoenix::CPInModule* cpiN);
				~NightHawkNonCPLDModule();

				bool validId(Core::HWContext&);
				void hwProbe(Core::HWContext&);
				void configFinalize(Core::HWContext&, Core::InstrumentConfig::ConfigMode);
				const Core::InstrumentId& getId() const { return _modId; }
				Core::Eeprom* findEeprom(const std::string&, std::string *);
				Core::IdEeprom* findIdEeprom() { return &_idEeprom; }

			private:
				Core::InstrumentId	       _modId;
                Phoenix::CPInModule*       _cpiN;
                Phoenix::CpiIdEep::SecType _section;
		        Core::Eeprom*              _eep;
			    Core::IdEeprom             _idEeprom;


				NightHawkNonCPLDModule(const NightHawkNonCPLDModule&);
				NightHawkNonCPLDModule&operator = (const NightHawkNonCPLDModule&);
		};
	}
}

