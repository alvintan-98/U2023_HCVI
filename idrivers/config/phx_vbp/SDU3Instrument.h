#pragma once
/*************************************************************************\    
* (c) Copyright 2010-2016 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 *  VTAP SDU instrument. 
 *   A simple instrument to provide standard "Instrument" access
 *   to the SDU resources on the VTMC
*/
#include "config/infrastructures/PhxInfrastruc/databus/CPInativeModule.h"
#include "config/infrastructures/PhxInfrastruc/eventbus/CPInEvents.h"
#include "SDU3Module.h"
#include "core/instrument_generic/testsupport/TestHydrant.h"

namespace LTXC
{
	namespace Phoenix {

		class LoadBoardHandler;
		class SDU3Instrument : public Core::Instrument {

			// Dummy Bus module
			class BusModule : public Core::InstrumentBusSM {
		                Phoenix::CPInativeModule &_parSm;
	                        Core::RegisterBus &_myBus;
				CPInEvents _eventLink; // Event Link control for slot.

			public:
				BusModule(Core::InstrumentInfo&, Phoenix::CPInativeModule&);
				~BusModule();

				Core::RegisterBus &getRegisterBus(const std::string&) const { return _myBus; }
				Core::RegisterBus &getAssignedRegBus(int);
				Phoenix::CpiEventLink &getEventLink() { return _eventLink; }

				// A IMA backplane is always alive and has no errors.
				bool isAlive(Core::HWContext&, std::ostream *str) const { return true; }
				bool checkAndClearStatus(Core::TesterBus::ErrorStatus&) { return false; }
				void busInit () {}
				void getThreadableRsrcTable(Core::InstrumentBase::ThreadableRsrcTable &tTbl) { _parSm.getThreadableRsrcTable(tTbl); }
				void initBus(int segId, Cosmos::BitMask const &seg, Cosmos::BitMask const &base) { _parSm.initBus(segId, seg, base); }
				Phoenix::InstrumentPciFabric &getPciFabric() { return _parSm.getPciFabric(); }
				const Cosmos::BitMask &getSegBusMask(int segId) const { return _parSm.getSegBusMask(segId); }
				void assignBusToModule(int segId, Core::InstrumentModule &module) { _parSm.assignBusToModule(segId, module); } // Seg1,2 only

			private: // Disallow copies of any kind.
				BusModule(const BusModule&);
				BusModule &operator=(const BusModule&);
			};

			BusModule        _sduBus;
			Core::IdEeprom          _sduId;
			SDU3Module        _sduMod;
			LoadBoardHandler *_lbrdHandler;

			~SDU3Instrument(); // Only deletable from baseclass methods.
		public:
			SDU3Instrument(const Core::InstrumentId&, Phoenix::CPInativeModule&);

			// Backplane has no direct resources.
			int    getResourceSpaceSize() const;
			void getThreadableRsrcTable(ThreadableRsrcTable &threadRsrcs);

			bool checkAndClearStatus(Core::TesterBus::ErrorStatus&);

			static const Core::InstrumentId &getDefaultId();

			const std::string &getInstallDir() const;
			const std::string &getFactoryName() const;

			void hwProbe (Core::HWContext&);
			void createSpecialGroups();
			void instantiateDrivers();
			void instantiateDependencies(Core::InstrumentConfig::ConfigMode mode, Core::InstrumentIDMap const &simInstrIDs);

			void initialize(Core::HWContext&);
			void fullReset (Core::HWContext&);

		private: // Disallow copies of any kind.
			SDU3Instrument(const SDU3Instrument&);
			SDU3Instrument &operator=(const SDU3Instrument&);
		};
	}
}
