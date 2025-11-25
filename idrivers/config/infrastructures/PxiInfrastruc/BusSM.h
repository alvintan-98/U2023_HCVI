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
 *  Implementation of LTXC::ExtPxi::BusSM stub
 *
 */

#include "instrument_generic/generic/IdEeprom.h"
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "instrument_generic/generic/InstrumentHistory.h"

namespace LTXC
{
    namespace PxiRack
    {
// Dummy Bus module for PxiSupport, returns a NullBus.
        class BusSM: public Core::InstrumentBusSM
        {
        public:
            BusSM(const Core::InstrumentInfo &iInfo);
            ~BusSM();

            virtual Core::RegisterBus &getAssignedRegBus(int);
            Core::IdEeprom &idEeprom();
            Core::InstrumentHistory &instrHistory();
            Core::Eeprom &calDataStore();
            virtual Core::EventLink &getEventLink();

            virtual bool isAlive(Core::HWContext&, std::ostream *str) const;
            virtual bool checkAndClearStatus(Core::TesterBus::ErrorStatus&);
            virtual void busInit();
            void initBus(Cosmos::BitMask const &rMsk);

        protected:
            virtual void print(std::ostream &str) const;

        private:
            Core::IdEeprom nullId;
            Core::EventLink eLink;
            Cosmos::BitMask rsrcMsk;

            // Disallow copies of any kind.
            BusSM(const BusSM&);
            BusSM &operator=(const BusSM&);
        };
    }
}
