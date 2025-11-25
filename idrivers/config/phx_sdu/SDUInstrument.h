#ifndef _PHOENIX_SDU_INSTRUMENT_H_
#define _PHOENIX_SDU_INSTRUMENT_H_
/*************************************************************************\
* (c) Copyright 2010-2011 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
/*! @file
 *
 *  Phoenix SDU implementation of the System DUT Utility Instrument.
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
#include "SDUModule.h"
#include "core/instrument_generic/testsupport/TestHydrant.h"

namespace LTXC
{
	namespace Phoenix {
		class LoadBoardHandler;

		class SDUInstrument : public Core::Instrument {
		public:
			SDUInstrument(const Core::InstrumentId&, InstrumentPciFabric&);
			~SDUInstrument();

			static void identifyUnisonIDrivers();
			const std::string &getInstallDir() const;
			const std::string &getFactoryName() const;
			const std::string &getTypeName() const; // SDU2 / SDU report as same type with different factories.

			int getResourceSpaceSize() const;
			void getThreadableRsrcTable(Core::InstrumentBase::ThreadableRsrcTable&);

			bool checkAndClearStatus(Core::TesterBus::ErrorStatus&);

			// Instrument runtime init/reset.
			void initialize(Core::HWContext&);
			void fullReset (Core::HWContext&);
			void fastReset (Core::HWContext&);

		protected:
			// Instrument one-time configuration per-type:
			void instantiateDrivers();
			void instantiateDependencies(Core::InstrumentConfig::ConfigMode mode, Core::InstrumentIDMap const &simInstrIDs);

			// Instrument one-time configuration per-slot:
			//  hwProbe,     find modules and create resources
			//  createSpecialGroups, create special ResourceGroups for the instrument
			//  configFinal, post FPGA loading cleanup
			void hwProbe(Core::HWContext&);
			void createSpecialGroups();
			void configFinalize(Core::HWContext&, Core::InstrumentConfig::ConfigMode);

		private:
			class IdFixer : public Core::IdEeprom {
				Core::IdEeprom &_parent; // IdEep from CPInModule we are to shadow and fix.
				void _fixId(Core::HWContext &hwc);
			public: // Need to fix the SDU eeprom name. IE. Remap SDU to PHX_SDU.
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

			CPInModule _myBus;
			SDUModule _board;
			LoadBoardHandler *_lbrdHandler;
			IdFixer   _idFixer;

			// Disallow copies of any kind.
			SDUInstrument(const SDUInstrument&);
			SDUInstrument &operator=(const SDUInstrument&);
		};
	}
}
#endif // _PHOENIX_SDU_INSTRUMENT_H_
