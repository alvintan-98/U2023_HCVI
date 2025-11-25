#pragma once
/*************************************************************************\    
* (c) Copyright 2016-2016 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 *  Phoenic ViperTopHat derived from a TailorInstrModule:
 *    This is a Tailor::TopHat instrument type implemented on the RF32_AdapterBoard
 *
 *    The modules is responsible to get the VTOP FPGA loaded.
 *     and register the IDriver driver.
*/

#include "tailor/config/infrastructure/TailorInstrModule.h"
#include "instrument_generic/fpga/JTagFpga.h"
#include "tailor/config/infrastructure/TailorSpi.h"
#include "config/infrastructures/PhxInfrastruc/databus/SpiCpiRegBus.h"

namespace LTXC {
    namespace Tailor {

        //-------------------------------------------------------------------
        class ViperTopHat : public Tailor::TailorInstrModule { 

            Core::JTagFpga        _myFpga;
            Phoenix::SpiCpiRegBus _rawBus;
			Core::RegisterBus    &_myBus; // The registered version of the rawBus.

        public:
            ViperTopHat(const Core::InstrumentId&, Tailor::TailorHwInterface&);
            virtual ~ViperTopHat();
            
            // Our required methods to implement.
            static void identifyUnisonIDrivers();

            const std::string &getInstallDir() const;
            const std::string &getFactoryName() const;
            bool isAlive(Core::HWContext&, std::ostream *str=0) const;

        private: // Private assures access is via base class public / protected interface.

            void finalizeConstruction();
            void instantiateDrivers();

            int getResourceSpaceSize() const; // Viper provides 4 user resources: Tx/Rx Horn1&2

            void initBus(const Cosmos::BitMask&); 
            void createSpecialGroups();

			void addTestRegisters(Core::TestSupport::RegisterSet&) const;
			void addTestHydrants(Core::TestSupport::HydrantSet&) const;

			bool checkAndClearStatus(Core::TesterBus::ErrorStatus&);

            void hwProbe(Core::HWContext&);
            void configFinalize(Core::HWContext&, ConfigMode cmode);

            // Fully initialize / reset module.
            void selfReset(Core::HWContext&);

        private: //< Disallowed copies of any type.
            ViperTopHat(const ViperTopHat&) = delete;
            ViperTopHat &operator=(const ViperTopHat) = delete;
        };
    }
}
