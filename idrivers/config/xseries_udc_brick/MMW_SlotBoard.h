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
 *  Implementation of PAX - mmWave MMW_SlotBoard Instrument
 *    This support databus access to the Pamola TopHat assembly
 *
 *                          MMW_DI_Instrument
 *                    |----< Pamola assembly >---|
 *     MMW_SlotBrd  ->  MotherBoard .....
 *
 *    This board is always visible in inventory even when RF_MMWAVE is removed.
 *
 */
#include "config/infrastructures/XseriesInfrastruc/databus/BusSM.h"
#include "instrument_generic/generic/Instrument.h"
#include "instrument_generic/fpga/JTagFpga.h"
#include "instrument_generic/fpga/CpldFpga.h"
//#include "instrument_generic/generic/IdEeprom.h"

namespace LTXC
{
        namespace Xseries {

                class MMW_SlotBoard : public Core::InstrumentModule {
                        // Specialized I2c so not to affect other PWR_CTLR bits when talking I2c.
                        class PwrSoftI2c : public Core::I2C_Bus {
                                Core::RegisterBus &_regBus;
                        public:
                                PwrSoftI2c(Core::RegisterBus&);
                                ~PwrSoftI2c();
                                
                                Cosmos::Mutex &getMutex();
                                void init (Core::HWContext&, Core::I2C_Bus::Speed);
                                bool hasError(Core::HWContext&, std::string *str=0);
                                bool write(Core::HWContext&, const unsigned char data[], int size, bool isb, bool isa);
                                bool read (Core::HWContext&,       unsigned char data[], int size, bool isb, bool isa);
                                
                                PwrSoftI2c(const PwrSoftI2c&) = delete;
                                PwrSoftI2c &operator=(const PwrSoftI2c&) = delete;
                        };

                        // The FPGAs that can be programed for software release updates.
                        Core::JTagFpga _BI_Fpga;

                        Core::RegisterBus &_myBus;
                        const Core::InstrumentId &_brdId;
                        Core::IdEeprom           *_idEp;

                        PwrSoftI2c               _pwrI2c; // PwrBrd I2c.

                public:
                        MMW_SlotBoard(const Core::InstrumentInfo&, Core::RegisterBus&, Core::IdEeprom *id=0);
                        ~MMW_SlotBoard();

                        void finalizeConstruction();

                        const Core::InstrumentId &getId() const { return _brdId; }
                        Core::IdEeprom *findIdEeprom()          { return _idEp; }
                        bool validId(Core::HWContext &hwc)      { return _idEp != 0; }

                        Core::RegisterBus &getRegBus() { return _myBus; }
                        Core::I2C_Bus     &getPwrI2c() { return _pwrI2c; }

                        bool isAlive(Core::HWContext&, std::ostream *str=0) const;
                        bool checkAndClearStatus(Core::TesterBus::ErrorStatus&);

                        void powerOnReset(Core::HWContext&); // hwConfig & initialize needed after this.

                        // One time calls during process startup. These are here for commonality between PAx and DMDx Instruments.
                        // Instantiate the MMW_DI_Instrument if the HW is detected.
                        void instantiateDependencies(Core::InstrumentConfig::ConfigMode, const Core::InstrumentIDMap&);
                        int getResourceSpaceSize() const;
                        void createSpecialGroups();
                        void instantiateDrivers(Core::InstrumentTypeInfo&);

                        void addTestRegisters(Core::TestSupport::RegisterSet&) const;
                        //void addTestHydrants(Core::TestSupport::HydrantSet&) const;

                        void constructJtagChain(Core::JTagPort&);

                        MMW_SlotBoard(const MMW_SlotBoard&) = delete; // No copies
                        MMW_SlotBoard &operator=(const MMW_SlotBoard&) = delete; // No assignment
 
                private:
                        // One time call after FPGA loading to finalize the config.
                        void configFinalize(Core::HWContext&, Core::InstrumentConfig::ConfigMode);

                        // Initialize / reset our hw.
                        void selfReset(Core::HWContext&);
               };
        }
}
