/*************************************************************************\
* (c) Copyright 2010-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
/*! @file
 *
 *  Phoenix VBP CPI Instrument
 *   This represents the CPIn section of the overall VBP instrument.
 *    This is separated from the PCIe fabric portion of the VBP to allow
 *    it to Rev separately.  Matching all other slot based instruments.
 *
*/
#pragma once
#include "ThcModule.h"
#include "core/testerbus/hwaccess/RegisterBus.h"
#include "core/instrument_generic/jtag/JTagPort.h"
#include "cosmos/cosmlib/thread_support/AsyncFifo.h"
#include "cosmos/cosmlib/array/ArrayDefinitions.h"
#include "core/instrument_generic/jtag/JTagAccess.h"
#include "cosmos/cosmlib/exception/Exceptions.h"
#include "cosmos/cosmlib/bitmask/BitMask.h"
#include "core/testerbus/instrument/InstrumentInfo.h"
#include "cosmos/cosmlib/numeric/AutoValues.h"
#include "cosmos/cosmlib/thread_support/Mutex.h"
#include "cosmos/cosmlib/string_util/PooledString.h"
#include "cosmos/cosmlib/token/Token.h"
#include "core/instrument_generic/testsupport/TestHydrant.h"
#include "ThctlImaFabric.h"
#include "core/testerbus/hwaccess/HWContext.h"
#include "cosmos/cosmlib/exception/Exceptions.h"
#include "core/testerbus/eventbus/EventFolder.h"
#include "cosmos/cosmlib/string_util/PooledString.h"
//#include "SDUModule.h"
#include "RefModule.h"

namespace LTXC
{
	namespace Phoenix {
		class PciFabric;

		class VBP_Instrument : public Core::Instrument {

		        class VBP_BusSm : public CPInativeModule {
				ThctlImaFabric *_imaFabric;
				RefModule *_refMod;
				// When THCTL CPIn is touched, ima eventLink to system must be disabled.
				void configInitialize(Core::HWContext&, Core::InstrumentConfig::ConfigMode);
		        public:
				VBP_BusSm(Core::InstrumentInfo const &, InstrumentPciFabric &);
				~VBP_BusSm();

				//---------------------------------------------------------------
				//  All public methods operate on an individual/per-slot/instance.
				//---------------------------------------------------------------
				void establishImaFabric(ThctlImaFabric &ima, RefModule *ref) { _imaFabric = &ima; _refMod = ref; }
				CpiEventLink &getEventLink() { return _eventLink; }

				// Instanciation support. Issue exceptions once set/allocated.
				void finalizeConstruction(Core::JTagDevice*);

				// Begin of HwProbe, validate JTag chains, will determine Hw existence.
				void validateJTag(Core::HWContext&);

				void displayExtra(Core::HWContext&, std::ostream &str, 
						  Core::ConfigDisplay::Flags, const std::string&) const;

		        private:
			        CPInEvents _eventLink; // Event Link control for slot.

				Core::JTagMaster _jtagMaster1;
				CpiJTagPort      _jtagPort1A;
				CpiJTagPort      _jtagPort1B;

				Cosmos::Mutex _serialMutexS2;
				Core::JTagMaster _jtagMaster2;
				CpiJTagPort      _jtagPort2A;
				CpiJTagPort      _jtagPort2B;

		        private: // Disallow copies of any kind.
				ModI2cBus _Vbpi2c0;
				VBP_BusSm(const VBP_BusSm&);
				VBP_BusSm &operator=(const VBP_BusSm&);
		        };

			VBP_BusSm      _myBus;
			EvsModule        _evsMod;
			ThcModule        _thcMod;
			ThctlImaFabric   _imaFabric;
			RefModule        *_refMod;

		public:
			VBP_Instrument(const Core::InstrumentId&, InstrumentPciFabric&);
			~VBP_Instrument();

			static void identifyUnisonIDrivers();
			const std::string &getInstallDir() const;
			const std::string &getFactoryName() const;

			int  getResourceSpaceSize() const;
			void getThreadableRsrcTable(Core::InstrumentBase::ThreadableRsrcTable&);

			bool checkAndClearStatus(Core::TesterBus::ErrorStatus&);

			// Instrument runtime init/reset.
			void initialize(Core::HWContext&); // Init (clear all persistents).
			void fullReset (Core::HWContext&); // Recover from all HW conditions.
			void fastReset (Core::HWContext&); // Set base-state from good condition.

			void registerModule(Core::InstrumentModule&);	// Used by PciFabric.

		protected:
			// Instrument one-time configuration per-type:
			void instantiateDrivers();
			void instantiateDependencies(Core::InstrumentConfig::ConfigMode, Core::InstrumentIDMap const &simInstrIDs);

			// Handle powerOn reset special to perform DDS / clock reset.
			void powerOnReset(Core::HWContext&);

			// Instrument one-time configuration per-slot:
			//  hwProbe,     find modules and create resources.
			//   createSpecialGroups, create special Resource Groups for the instrument.
			//  configFinal, post FPGA loading cleanup.
			void hwProbe(Core::HWContext&);
			void createSpecialGroups();
			void configFinalize(Core::HWContext&, Core::InstrumentConfig::ConfigMode);

			// These deal with instrument level only.
			//  init/reset, occur after FPGA configuration.
			//   Modules have there own methods called by the system.
			//   On Phoenix: each segBus section is handled serially
			//   - Serial operates individually on each instance.
			void selfInit (Core::HWContext&);
			void selfReset(Core::HWContext&);

		private:
			// Disallow copies of any kind.
			VBP_Instrument(const VBP_Instrument&);
			VBP_Instrument &operator=(const VBP_Instrument&);
		};
	}
}
