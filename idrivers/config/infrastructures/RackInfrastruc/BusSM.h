#pragma once
/*************************************************************************\
* (c) Copyright 2011-2013 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
/*! @file
 *
 *  Implementation of LTXC::ExtRack::BusSM stub
 *
*/
#include "instrument_generic/generic/IdEeprom.h"
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "instrument_generic/generic/InstrumentHistory.h"
#include "externalbus/ExternalInstrument.h"
#include "externalbus/BusAccess.h"
#include "externalbus/BusInfo.h"

namespace LTXC {
	namespace ExtRack {
		// Dummy Bus module for RackSupport, returns a NullBus.
		class BusSM : public Core::InstrumentBusSM {
		public:
			explicit BusSM(const Core::InstrumentInfo &iInfo, ExtItf::BusInfo const &busInfo, const ExtItf::ExternalInstrument &extInst);

                        explicit BusSM(const Core::InstrumentInfo &iInfo, ExtItf::BusInfo const &busInfo, ExtItf::ExternalInstrument &extInst = ExtItf::ExternalInstrument::getNullExtInstr());
			~BusSM();

			Core::RegisterBus       &getAssignedRegBus(int);
			Core::IdEeprom          &idEeprom();
			Core::InstrumentHistory &instrHistory();
			Core::Eeprom            &calDataStore();
			Core::EventLink         &getEventLink();
			ExtItf::BusInfo const   &getBusInfo() const;

			bool isAlive(Core::HWContext&, std::ostream *str) const;
			bool checkAndClearStatus(Core::TesterBus::ErrorStatus&);
			void busInit();
			void initBus(Cosmos::BitMask const &rMsk);
			ExtItf::BusAccess &getBusAccess() { return _extInstr.getBusAccess(); };
			ExtItf::DataAccess &getDataAccess() { return _extInstr.getDataAccess(); };
			const ExtItf::ExternalInstrument &getExtInstr() const { return _extInstr; }

		protected:
			void print(std::ostream &str) const;

		private:
			Core::IdEeprom  nullId;
			Core::EventLink eLink;
			Cosmos::BitMask rsrcMsk;
			const ExtItf::ExternalInstrument &_extInstr;
			ExtItf::BusInfo const busInfo;

			// Disallow copies of any kind.
			BusSM(const BusSM&) = delete;
			BusSM &operator=(const BusSM&) = delete;
		};
	}
}
