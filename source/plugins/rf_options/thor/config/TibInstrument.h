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
//  This represents functional ThorRF Test Interface Board (TIB) as an Xseries Loadboard
//   This is created by the LoadboardHandler when it is instantiated.
//   This object lives in the TesterBus instrument table as an individual instrument.
//   This object is static-const once created. IE. The object is never deleted.
//   This object only goes away when the process is terminated, as required for all TesterBus instruments.
//  
//   This object implements all the TIB instrumentation / Hw pieces.
//
//   Class hierarchy:
//     TibInstrumentBase : Core::Instrument , this is a TesterBus instrument.
//     Content:
//       TibBusSM = This is the TIB bus owner. 
//          It owns all data communication elements of the instrument (as required by all testerBus instruments).
//          Owns the Id eeprom from a instrument level.  
//          This is not used when running under the loadboardhandler.
//     ThorRfEnc [1..n] = The RfEnclosures
//
//     Tib1Instrument : TibInstrumentBase
//       Constructor calls the base class to create 4 RfEnclosures
//
//     Tib2Instrument : TibInstrumentBase
//       Constructor calls the base class to create 8 RfEnclosures
//

#include "config/infrastructures/InfrastrucSupport/loadboard/LoadBoard.h"
#include "TibBusSM.h"
#include "TibRfEnc.h"

namespace LTXC {
    namespace TIB {

        class TibBaseInstrument : public CommonSys::LoadBoard 
        {
        public:
            // Constructor/destructor
            TibBaseInstrument(const Core::InstrumentId&, CommonSys::LoadBoard::HwInterface&, const TibBusSM::TibType);
            ~TibBaseInstrument();

            virtual TibBusSM &getBus() { return _myBusSM; } // Polymorphic with base-class getBus()

            static void identifyUnisonIDrivers();

            virtual const std::string &getInstallDir() const =0;
            virtual const std::string &getFactoryName() const =0;

            CommonSys::LoadBoard::HwInterface &getHwInterface() { return _myBusSM.getTestheadIf(); }
            Core::Eeprom &getUserData() { return _myBusSM.getUserData(); }

            int getResourceSpaceSize() const;
            void getThreadableRsrcTable(Core::InstrumentBase::ThreadableRsrcTable&);

            bool checkAndClearStatus(Core::TesterBus::ErrorStatus&);

            // Instrument runtime init/reset.
            void initialize(Core::HWContext&);
            void fullReset (Core::HWContext&);
            void fastReset (Core::HWContext&);

            // Interfaces when we operate as a LoadboardHandler.
            void selfInit(Core::HWContext&);

            // Instrument one-time configuration per-slot:
            //  hwProbe,     find modules and create resources
            //  createSpecialGroups, create special ResourceGroups for the instrument
            //  configFinal, post FPGA loading cleanup
            void instantiateDrivers();
            void hwProbe(Core::HWContext&);
            void createSpecialGroups();

            TibBaseInstrument(const TibBaseInstrument&)=delete; // No copies
            TibBaseInstrument &operator=(const TibBaseInstrument&)=delete; // No assignment

        private:
            TibBusSM _myBusSM; // This is the TIB bus owner
            std::vector<TibRfEnc *> _tibRfEnces;

        }; // end TibBaseInstrument

        class Tib1Instrument : public TibBaseInstrument 
        {
        public:
            // Constructor/destructor
            Tib1Instrument(const Core::InstrumentId&, CommonSys::LoadBoard::HwInterface&);
            ~Tib1Instrument();

            const std::string &getInstallDir() const;
            const std::string &getFactoryName() const;

            Tib1Instrument(const Tib1Instrument&)=delete; // No copies
            Tib1Instrument &operator=(const Tib1Instrument&)=delete; // No assignment

        }; // end Tib1Instrument

        class Tib2Instrument : public TibBaseInstrument 
        {
        public:
            // Constructor/destructor
            Tib2Instrument(const Core::InstrumentId&, CommonSys::LoadBoard::HwInterface&);
            ~Tib2Instrument();

            const std::string &getInstallDir() const;
            const std::string &getFactoryName() const;
            void createSpecialGroups();

            Tib2Instrument(const Tib2Instrument&)=delete; // No copies
            Tib2Instrument &operator=(const Tib2Instrument&)=delete; // No assignment

        }; // end Tib2Instrument

    } // end namespace TIB
} // end namespace LTXC
