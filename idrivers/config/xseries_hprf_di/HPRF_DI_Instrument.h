#pragma once
/*************************************************************************\
 * (c) Copyright 2019-2020, Cohu Inc.                                      *
 *   This computer program includes Confidential, Proprietary Information  *
 *   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
 *   by Cohu, you have no license to use or exploit this program, and all  *
 *   use, disclosure, and/or reproduction is prohibited unless authorized  *
 *   in writing by an officer of Cohu.                                     *
 *   All Rights Reserved.                                                  *
\*************************************************************************/
//
//  This represents functional HPRF (ThorDock) mechanism as a TesterBus instrument.
//   This is created by the ThorDockLoadboard-Handler when it is instantiated.
//   This object lives in the TesterBus instrument table as an individual instrument.
//   This object is static-const once created. IE. The object is never deleted.
//   This object only goes away when the process is terminated, as required for all TesterBus instruments.
//  
//   This object implements all the HPRF instrumentation / Hw pieces.
//
//   Class hierarchy:
//     HPRF_Instrument : Core::Instrument , this is a TesterBus instrument.
//     Content:
//       HPRF_DI_BusSM = This is the motherboard.  
//          It owns all data communication elements of the instrument (as required by all testerBus instruments).
//          Owns the Id eeprom from a instrument level.  This is not used when running under the loadboardhandler.
//       ThorMotherBoard  = The motherboard PCB. Allows HPRF instrument Id to always be visible.
//         ** Only exists to support IdEeprom because instrument level is hidden when running under the handler.
//       HPRF_DI_PogoBoard    = The pogoboard PCB. Owns the HwInterface to the user loadboard.
//       HPRF_DI_Enc [1..8] = The ThorEnclosures connected to the mother board.
//       HPRF_DI_Pogo[1..8] = The ThorInterposers connecting the 24 Thor cables (per enclosure) to the DUT loadboard.

#include "config/infrastructures/XseriesInfrastruc/pamola_dock/RFDI_LoadBoardHandler.h"
#include "HPRF_DI_RfEnc.h"
#include "HPRF_DI_BusSM.h"

namespace LTXC {
    namespace HPRF_DI {

        //----------------------------------------------------------------------------
        class HPRF_DI_Instrument : public Core::Instrument {
        public:
            HPRF_DI_Instrument(const Core::InstrumentId&, Core::RegisterBus&, Core::RegisterBus*);
            HPRF_DI_Instrument(const Core::InstrumentId&, CommonSys::LoadBoardFactoryItf&);
            ~HPRF_DI_Instrument();

            virtual HPRF_DI_BusSM &getBus() { return _myBusSM; } // Polymorphic with base-class getBus(); // This is the motherboard.

            static void identifyUnisonIDrivers();
            const std::string &getInstallDir() const;
            const std::string &getFactoryName() const;

            int getResourceSpaceSize() const;
            void getThreadableRsrcTable(Core::InstrumentBase::ThreadableRsrcTable&);

            bool checkAndClearStatus(Core::TesterBus::ErrorStatus&);

            // Instrument runtime init/reset.
            void initialize(Core::HWContext&);
            void fullReset (Core::HWContext&);
            void fastReset (Core::HWContext&);

            RFDirectDock::LoadBoard::HwInterface &getHwInterface(); // This is the HwInterface offered to the RFDI-Loadboard.
            RFDirectDock::PogoBoard::ConfigHelper &getConfigHelper();

            // Our handler can change if DutPower is switch on/off and the Loadboard is redetected in the process.
            void setHandler(RFDirectDock::LoadBoardHandler&);

            HPRF_DI_Instrument(const HPRF_DI_Instrument&)=delete; // No copies
            HPRF_DI_Instrument &operator=(const HPRF_DI_Instrument&)=delete; // No assignment

            // Instrument one-time configuration per-slot:
            //  hwProbe,     find modules and create resources
            //  createSpecialGroups, create special ResourceGroups for the instrument
            //  configFinal, post FPGA loading cleanup
            void instantiateDrivers();
            void instantiateDependencies(Core::InstrumentConfig::ConfigMode, Core::InstrumentIDMap const&);
            void hwProbe(Core::HWContext&);
            void createSpecialGroups();

        private:
            const std::string _installDir;
            const std::string _facName;
            HPRF_DI_BusSM       _myBusSM; // This is the motherboard.
            RFDirectDock::PogoBoard _pogoBoard;

            HPRF_DI_Enc       _enc1;
            HPRF_DI_Enc       _enc2;
            HPRF_DI_Enc       _enc3;
            HPRF_DI_Enc       _enc4;
            HPRF_DI_Enc       _enc5;
            HPRF_DI_Enc       _enc6;
            HPRF_DI_Enc       _enc7;
            HPRF_DI_Enc       _enc8;

        }; // end class HPRF_DI_Instrument
    } // end namespace HPRF_DI
} // end namespace LTXC 
