#ifndef _PHOENIX_IMA_BACKPLANE_H_
#define _PHOENIX_IMA_BACKPLANE_H_
/*************************************************************************\    
* (c) Copyright 2010-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 *  Phoenix Ima Backplane instrument. 
 *   A simple instrument to provide standard "Instrument" access
 *   to the backplane eeprom which contains the FRU information:
 *      InstrumentId 
 *      InstrumentHistory
 *   Both are used as part of the FRU manufacturing / repair process.
 *    FRU=Field Replaceable Unit
 *   ----------------------------------------------------------
 *   The Backplane EEprom is sectioned in the following manner.
 *     Eeprom = 8kByte I2C eeprom.
 *
 *     Section allocation:
 *       Scratch :   0 -  255
 *       ID      : 256 -  511
 *       History : 512 - 8192
 *
*/
#include "instrument_generic/generic/Instrument.h"
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "instrument_generic/generic/IdEeprom.h"
#include "instrument_generic/generic/InstrumentHistory.h"
#include "instrument_generic/i2c/I2cEepromT1.h"

namespace LTXC
{
	namespace Phoenix {

		class ImaBackplane : public Core::Instrument {

			// Dummy Bus module, returns a NullBus.
			class BusModule : public Core::InstrumentBusSM {
				Core::EventLink _eLink;
			public:
				BusModule(Core::InstrumentInfo&);
				~BusModule();

				Core::RegisterBus &getAssignedRegBus(int);
				Core::EventLink &getEventLink() { return _eLink; }

				// A IMA backplane is always alive and has no errors.
				bool isAlive(Core::HWContext&, std::ostream *str) const { return true; }
				bool checkAndClearStatus(Core::TesterBus::ErrorStatus&) { return false; }
				void busInit () {}

			private: // Disallow copies of any kind.
				BusModule(const BusModule&);
				BusModule &operator=(const BusModule&);
			};

			BusModule               _bpBus;
			Core::I2C_EepromT1      _bpEep;

			enum eeDefines { IdSize=256, ScratchStart=0, ScratchSize=IdSize,
							 IdStart=ScratchSize, HistoryStart=IdStart+IdSize };

			Core::EepromSection     _bpDiag;
			Core::IdEeprom          _bpId;
			Core::InstrumentHistory _bpHist;

			~ImaBackplane(); // Only deletable from baseclass methods.
		public:
			ImaBackplane(const Core::InstrumentId&, Core::I2C_Bus&);

			// Backplane has no direct resources.
			int    getResourceSpaceSize() const { return 0; }
			void getThreadableRsrcTable(ThreadableRsrcTable &threadRsrcs) {}

			bool checkAndClearStatus(Core::TesterBus::ErrorStatus&);

			static const Core::InstrumentId &getDefaultId();

			const std::string &getInstallDir() const;
			const std::string &getFactoryName() const;

			void hwProbe (Core::HWContext&);
			void instantiateDrivers();

			void initialize(Core::HWContext&);
			void fullReset (Core::HWContext&);
			void fastReset (Core::HWContext&);

		private: // Disallow copies of any kind.
			ImaBackplane(const ImaBackplane&);
			ImaBackplane &operator=(const ImaBackplane&);
		};
	}
}

#endif //_PHOENIX_IMA_BACKPLANE_H_
