#pragma once
/*************************************************************************\    
* (c) Copyright 2014-2015 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 *  Tailor::PsmInstrument derived from a TailorInstrModule:
 *    This is a Tailor::TopHat instrument.
 *
 *    This modules is responsible to define the PSM resource
 *     and register the IDriver driver.
*/

#include "tailor/config/infrastructure/TailorInstrModule.h"

namespace LTXC {
    namespace Tailor {

        //-------------------------------------------------------------------
        class PsmInstrument : public Tailor::TailorInstrModule {
        protected:
            PsmInstrument(const Core::InstrumentId&, Tailor::TailorHwInterface&);
            virtual ~PsmInstrument();

        public:
            // Our required methods to implement.

            bool isAlive(Core::HWContext&, std::ostream *str=0) const;

            int getResourceSpaceSize() const { return 0; } // PSM has no resource requirements.

            // createSpecialGroups, create special ResourceGroups for the instrument
            virtual void createSpecialGroups();

            virtual void configFinalize(Core::HWContext&, ConfigMode cmode);

			virtual void displayExtra(Core::HWContext&, std::ostream&, 
									  Core::ConfigDisplay::Flags, const std::string&) const;

            // Fully initialize / reset module.
            virtual void selfReset(Core::HWContext&);
//        protected:
//            Core::SPI_Bus  &_connSpi;
//            Core::SPI_Bus  &_attnSpi;

            struct SpiChainInfo { // data read from Xml file.
                Core::SPI_Bus *_spi;
                const int _numBytes;
                const Core::SPI_Bus::SpiMode _mode;
                int _speed;
                int _attnDefault;
                bool _activeHigh;
                Cosmos::BitMask _attMsk;
                SpiChainInfo(Core::SPI_Bus&, int, Core::SPI_Bus::SpiMode, bool, int);
            };
            typedef std::vector<SpiChainInfo*> ChainTable;

            PsmInstrument(const PsmInstrument&) = delete; // No copies 
            PsmInstrument &operator=(const PsmInstrument&) = delete; // No assignment

        private:
            ChainTable _spiChains; // Used in selfReset.
            std::string _xmlConfigErr;  // Msg / file with xmlConfig error for status checks.
//            //< Disallowed copies of any type.
//            PsmInstrument(const PsmInstrument&) = delete;
//            PsmInstrument &operator=(const PsmInstrument&) = delete;
        };

        //-------------------------------------------------------------------
        class Psm1Instrument : public PsmInstrument{
        public:
            Psm1Instrument(const Core::InstrumentId&, Tailor::TailorHwInterface&);
            virtual ~Psm1Instrument();
            const std::string &getInstallDir() const;
            const std::string &getFactoryName() const;
            static void identifyUnisonIDrivers();
            void instantiateDrivers();
 
            Psm1Instrument(const Psm1Instrument&) = delete; // No copies
            Psm1Instrument &operator=(const Psm1Instrument&) = delete; // No assignment
        };//class Psm1Instrument
//        private:
//            //< Disallowed copies of any type.
//            Psm1Instrument(const Psm1Instrument&) = delete;
//            Psm1Instrument &operator=(const Psm1Instrument&) = delete;
//
//	};//class Psm1Instrument
        //-------------------------------------------------------------------
        //-------------------------------------------------------------------
        class Psm5Instrument : public PsmInstrument{
        public:
            Psm5Instrument(const Core::InstrumentId&, Tailor::TailorHwInterface&);
            virtual ~Psm5Instrument();
            const std::string &getInstallDir() const;
            const std::string &getFactoryName() const;
            static void identifyUnisonIDrivers();
            void instantiateDrivers();

            Psm5Instrument(const Psm1Instrument&) = delete; // No copies
            Psm5Instrument &operator=(const Psm1Instrument&) = delete; // No assignment
        };//class Psm5Instrument
//        private:
//            //< Disallowed copies of any type.
//            Psm5Instrument(const Psm1Instrument&) = delete;
//            Psm5Instrument &operator=(const Psm1Instrument&) = delete;
//
//	};//class Psm5Instrument
        //-------------------------------------------------------------------
       //-------------------------------------------------------------------
        class Psm7Instrument : public PsmInstrument{
        public:
            Psm7Instrument(const Core::InstrumentId&, Tailor::TailorHwInterface&);
            virtual ~Psm7Instrument();
            const std::string &getInstallDir() const;
            const std::string &getFactoryName() const;
            static void identifyUnisonIDrivers();
            void instantiateDrivers();
 
        private:
            //< Disallowed copies of any type.
            Psm7Instrument(const Psm7Instrument&) = delete;
            Psm7Instrument &operator=(const Psm7Instrument&) = delete;

        };//class Psm7Instrument
        //-------------------------------------------------------------------
       //-------------------------------------------------------------------
        class Psm8Instrument : public PsmInstrument{
        public:
            Psm8Instrument(const Core::InstrumentId&, Tailor::TailorHwInterface&);
            virtual ~Psm8Instrument();
            const std::string &getInstallDir() const;
            const std::string &getFactoryName() const;
            static void identifyUnisonIDrivers();
            void instantiateDrivers();
 
        private:
            //< Disallowed copies of any type.
            Psm8Instrument(const Psm8Instrument&) = delete;
            Psm8Instrument &operator=(const Psm8Instrument&) = delete;

        };//class Psm8Instrument
        //-------------------------------------------------------------------
 



    }//    namespace Tailor {
}//namespace LTXC {
