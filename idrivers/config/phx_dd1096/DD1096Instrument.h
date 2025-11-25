#ifndef _PHOENIX_DD1096_INSTRUMENT_H_
#define _PHOENIX_DD1096_INSTRUMENT_H_
/*************************************************************************\
* (c) Copyright 2010-2012 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
/*! @file
 *
 *  Phoenix implementation of Diamond DD1096 FRU
 *
 */
#include "dmd_dd1096/DD1096Board.h"
#include "dmd_dd1096/DD1096BIModule.h"
#include "core/instrument_generic/generic/Instrument.h"
#include "config/infrastructures/PhxAdaptDInfra/AdapterCPId.h"
#include "config/infrastructures/PhxAdaptDInfra/BIFpga.h"
#include "DPinBlockRegBus.h"

namespace LTXC
{
	namespace Phoenix {

		class DD1096Instrument : public Core::Instrument {
		public:
			DD1096Instrument(const Core::InstrumentId&, InstrumentPciFabric&, const Core::InstrumentId&);
			~DD1096Instrument();

			static void identifyUnisonIDrivers();
			const std::string &getInstallDir() const;
			virtual const std::string &getFactoryName() const = 0;

			int getResourceSpaceSize() const;
			void getThreadableRsrcTable(Core::InstrumentBase::ThreadableRsrcTable&);

			bool checkAndClearStatus(Core::TesterBus::ErrorStatus&);

			// Instrument runtime init/reset.
			void initialize(Core::HWContext&);
			void fullReset (Core::HWContext&);
			void fastReset (Core::HWContext&);
			void selfInit (Core::HWContext&);

		protected:
			// Instrument one-time configuration per-type:
			void instantiateDrivers();

			// Instrument one-time configuration per-slot:
			//  hwProbe,     find modules and create resources
			//  createSpecialGroups, create special ResourceGroups for the instrument
			//  configFinal, post FPGA loading cleanup
			void hwProbe(Core::HWContext&);
			void createSpecialGroups();
			void configFinalize(Core::HWContext&, Core::InstrumentConfig::ConfigMode);
			void selfFinalReset(Core::HWContext&);

		private:
			class IdFixer : public Core::IdEeprom {
				Core::IdEeprom &_parent; // IdEep from CPInModule we are to shadow and fix.
				void _fixId();
			public: // Need to fix the DD1096_32 eeprom name. IE. Remap DD1096_32 to PHX_DD1096_32.
				IdFixer(Core::IdEeprom&);
				~IdFixer();
				// The methods we need to shadow.
				void registerId(Core::InstrumentId&);
				bool updateInstrId(Core::HWContext&); // Eeprom -> parent InstrumentId.
				void updateEepromInfo(Core::HWContext&, const Core::InstrumentId&); // InstrumentId -> Eeprom (and parent Id).
			private: // Disallow copies of any kind.
				IdFixer(const IdFixer&);
				IdFixer &operator=(const IdFixer&);
			};

			DPinBlockRegBus::RegStarter _regAccess;
			AdapterCPId          _myBus;
			Phoenix::BIFpga     _BIFpga;
			Diamond::DD1096BIModule _BI;
			Core::InstrumentId   _brdId;
			Diamond::DD1096Board _board;

			IdFixer   _idFixer;

			// Disallow copies of any kind.
			DD1096Instrument(const DD1096Instrument&);
			DD1096Instrument &operator=(const DD1096Instrument&);
		};

		//--------------------------------------------------------------------------
		// Separate class type to assure proper TesterBus Instrument Type handling.
		class DD1096Instrument64 : public DD1096Instrument {
		public:
			DD1096Instrument64(const Core::InstrumentId&, InstrumentPciFabric&);
			~DD1096Instrument64();
			const std::string &getFactoryName() const;
		private: // Disallow copies of any kind.
			DD1096Instrument64(const DD1096Instrument64&);
			DD1096Instrument64 &operator=(const DD1096Instrument64&);
		};

		class DD1096Instrument32 : public DD1096Instrument {
		public:
			DD1096Instrument32(const Core::InstrumentId&, InstrumentPciFabric&);
			~DD1096Instrument32();
			const std::string &getFactoryName() const;
		private: // Disallow copies of any kind.
			DD1096Instrument32(const DD1096Instrument32&);
			DD1096Instrument32 &operator=(const DD1096Instrument32&);
		};
	}
}
#endif // _PHOENIX_DD1096_INSTRUMENT_H_
