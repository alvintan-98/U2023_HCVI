#pragma once
/*************************************************************************\    
 * (c) Copyright 2011-2018 Ltx-Credence Inc, unpublished work.             *
 *   This computer program includes Confidential, Proprietary Information  *
 *   and is a trade secret of Credence.  All use, disclosure, and/or       *
 *   reproduction is prohibited unless authorized in writing by an officer *
 *   of Ltx-Credence.  All Rights Reserved.                                *
 \*************************************************************************/

///////////////////////////////////////////////////////////////////////////////
// M9336A - I/Q Arbitrary Waveform Generator 500 MHz BW 16 bit 3 channels
#include "instrument_generic/generic/Instrument.h"
#include "config/infrastructures/PxiInfrastruc/BusSM.h"

namespace LTXC
{
    namespace PxiRack
    {
        class M9336A: public Core::Instrument
        {
        public:
            M9336A(Core::InstrumentId const &);

            int getResourceSpaceSize() const;
            void getThreadableRsrcTable(ThreadableRsrcTable &threadRsrcs);

            bool checkAndClearStatus(Core::TesterBus::ErrorStatus &);

            static void identifyUnisonIDrivers();
            const std::string &getInstallDir() const;
            std::string const &getFactoryName() const;

            void hwProbe(Core::HWContext &);
            void createSpecialGroups();
            void instantiateDrivers();

            void initialize(Core::HWContext &);
            void fullReset(Core::HWContext &);
            void fastReset(Core::HWContext &);

        private:
            BusSM bus;

            ~M9336A();  // Only deletable from baseclass methods

            // Disallow copies of any kind
            M9336A(M9336A const &);
            M9336A &operator=(M9336A const &);
        };
    }
}
