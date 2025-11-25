#pragma once
/*************************************************************************\
* (c) Copyright 2019-2019, Cohu Corporation                               *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                All Rights Reserved. *
\*************************************************************************/
/*! @file
 *
 *  Implementation of Xseries - mmWave MMW_SlotBoard Instrument
 *  This support databus access to the Pamola TopHat assembly
 *
 */
#include "config/infrastructures/XseriesInfrastruc/databus/BusSM.h"
#include "instrument_generic/generic/Instrument.h"
#include "MMW_SlotBoard.h"

namespace LTXC
{
        namespace Xseries {
        
                class MMW_SlotInstrument : public Core::Instrument {
                public:
                        MMW_SlotInstrument(const Core::InstrumentId&, Core::RegisterBus&, Core::RegisterBus*);
                        virtual ~MMW_SlotInstrument();

                        void powerOnReset(Core::HWContext&);

                        static void identifyUnisonIDrivers();
                        const std::string &getInstallDir() const;
                        const std::string &getFactoryName() const;

                        int getResourceSpaceSize() const;
                        void getThreadableRsrcTable(Core::InstrumentBase::ThreadableRsrcTable&);

                        // Instantiate the MMW_SlotBoard if the HW is detected.
                        void instantiateDependencies(Core::InstrumentConfig::ConfigMode, const Core::InstrumentIDMap&);

                        bool checkAndClearStatus(Core::TesterBus::ErrorStatus&);

                        // Instrument runtime init/reset.
                        void initialize(Core::HWContext&);
                        void fullReset (Core::HWContext&);

                        MMW_SlotInstrument(const MMW_SlotInstrument&) = delete; // No copies
                        MMW_SlotInstrument &operator=(const MMW_SlotInstrument&) = delete; // No assignment
 
                protected:
                        // Instrument one-time configuration per-type:
                        void instantiateDrivers();

                        // Instrument one-time configuration per-slot:
                        // hwProbe,     find modules and create resources
                        // createSpecialGroups, create special ResourceGroups for the instrument
                        // configFinal, post FPGA loading cleanup
                        void hwProbe(Core::HWContext&);
                        void createSpecialGroups();
                        void configFinalize(Core::HWContext&, Core::InstrumentConfig::ConfigMode);

                private:
                        BusSM         _myBus;
                        MMW_SlotBoard _board;
               };
        }
}
