#pragma once
/*************************************************************************\
* (c) Copyright 2011-2021, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
/*! @file
 *
 *  Common XSeries RF Brick module. 
 *   Supporting the moduleID and CPLD
 *   The parent Brick board passes in the associated MSB I2C bus
 *    and assigns the associated CPLD Jtag device if availablle.
 *
 */
#include "instrument_generic/generic/InstrumentModule.h"
#include "instrument_generic/i2c/I2cEepromT0.h"
#include "instrument_generic/fpga/CpldFpga.h"
#include "config/infrastructures/XseriesInfrastruc/databus/XseriesIdTranslator.h"
#include "cosmlib/token/TokenCodeSet.h"
#include "RF_MSB_I2c.h"

namespace LTXC
{
    namespace Xseries {

        class RF_BrickModule : public Core::InstrumentModule {

            Core::RegisterBus &_msbBus;  // MSB Step1 type bus, use modRegOffs for registers.
            RF_MsbI2c          _i2c;
            Core::CpldFpga     _cpld;
            Core::I2C_EepromT0 _eep;
            Core::InstrumentId _modId; // Initialzes to simId.
            XseriesIdTranslator _idTranslator;

            unsigned int _modRegOffs; // RegOffs = 0x100 + modNum*0x20

            bool         _isPortMod; // set in config Finalize.
            bool         _isDistMod;
            bool         _isRequired;

        public:
            struct NameSimId { // If NotExpected the module will not be registered unless IdEprom is available.
                enum CfgFlags { NotExpected =0, Required=1, Optional=2, 
					   PortMod=4, DistMod=8, Reconfigurable=0x10,
					   RequiredPort=Required+PortMod, 
					   RequiredDist=Required+DistMod, 
					   OptionalPort=Optional+PortMod, 
					   OptionalDist=Optional+DistMod
				} modState;
                std::string        modName; // If Empty module is set to non-existent.
                std::string        i2cName; // i2cName should always be valid.
                Core::InstrumentId simId;
                NameSimId() {}
                NameSimId(enum CfgFlags f, const std::string &m, const std::string &i, const Core::InstrumentId &s)
                : modState(f), modName(m), i2cName(i), simId(s) { } 
            };
            RF_BrickModule(const Core::InstrumentInfo&, const NameSimId&, int, Cosmos::Mutex&, Core::RegisterBus&);
            virtual ~RF_BrickModule();

            void finalizeConstruction();
            void setState(NameSimId::CfgFlags);
            void hwProbe(Core::HWContext&);

            void assignJtagDevice(Core::JTagDevice&);
            void constructJtagChain(Core::JTagPort&, int id=-1);

            int  getModNum() const;
            bool isPortMod() const { return _isPortMod; }
            bool isDistMod() const { return _isDistMod; }
			unsigned int getRegOffset() const { return _modRegOffs; }

            const Core::InstrumentId &getId() const { return _modId; }
            Core::IdEeprom *findIdEeprom() { return &_idTranslator; }
            bool validId(Core::HWContext&) { return true; }
            Core::RegisterBus &getRegisterBus() const { return _msbBus; }

            Core::Eeprom *findEeprom(const std::string&, std::string*);
            virtual bool isAlive(Core::HWContext&, std::ostream *str = 0) const;
            virtual void configFinalize(Core::HWContext&, Core::InstrumentConfig::ConfigMode);
            virtual const Cosmos::TokenCodeSet &getMonitorIds() const; // empty set is default
			virtual double readMonitor(Core::HWContext&, const Cosmos::Token&); // Generic data access for CapDebugHelper
            virtual double readMonitor(Core::HWContext&, int monId) const { return -1; }
            virtual Core::Eeprom &getFlashMem() { return Core::Eeprom::getNullEeprom(); }
            virtual void calibratePA(Core::HWContext&, int, bool saveToFlash=true) { }
            virtual Cosmos::Mutex &getMutex() { return _i2c.getMutex(); }

            RF_BrickModule(const RF_BrickModule&) = delete;// Disallow copies of any kind.
            RF_BrickModule &operator=(const RF_BrickModule&) = delete;
        };

        //--------------------------------------------------------------------------------
        // Common RF UFM Eeprom object for 1024 byte flash object internal to CPLD.
        //  2 pages of 512bytes, each cleared independently.
        //  Has limited clear capability (few thousand times).
        class RF_Cpld_UFM : public Core::HwEeprom {
            RF_BrickModule &_parent;
        protected:
            enum waitState { WaitBusy, WaitWrite, WaitClear, DataAvail };
            bool _isReady(Core::Register&, enum waitState wstat=WaitBusy);
            RF_Cpld_UFM(int size, RF_BrickModule&);
        public:
            RF_Cpld_UFM(RF_BrickModule&);
            virtual ~RF_Cpld_UFM();

            virtual RF_BrickModule &getParent() const { return _parent; }

            virtual int eRead(Core::HWContext&, int addr, unsigned char data[], int size);
            virtual int eWrite(Core::HWContext&, int addr, const unsigned char data[], int size, bool preClear=false, bool byPage=true);
            virtual int clear(Core::HWContext&, int addr, int size);
            
            RF_Cpld_UFM(const RF_Cpld_UFM&) = delete;
            RF_Cpld_UFM &operator=(const RF_Cpld_UFM&) = delete;
        };

        // Newer FPGA/Cpld's have 64K byte flash storage, 2 pages of 32k.  Each cleared independently.
        //  Not register compatible with 1Kbyte version.
        //  A 1 databit can be programmed (with program cycle) to 0 without needing clear.
        //  Once a bit is 0, it needs a segment clear to make it a 1.
        //  Segment clear puts all bits in segment to 1.  Supports 10,000 erase cycles.
        class RF_64K_UFM : public RF_Cpld_UFM {
        public:
            RF_64K_UFM(RF_BrickModule&);
            virtual ~RF_64K_UFM();

            virtual int eRead(Core::HWContext&, int addr, unsigned char data[], int size);
            virtual int eWrite(Core::HWContext&, int addr, const unsigned char data[], int size, bool preClear=false, bool byPage=true);
            virtual int clear(Core::HWContext&, int addr, int size);
            
            RF_64K_UFM(const RF_64K_UFM&) = delete;
            RF_64K_UFM &operator=(const RF_64K_UFM&) = delete;
        };

        class RF_ModuleSupportBoardV2;
        class RF_BrickModuleV2 : public RF_BrickModule { // Separate V2 with cpldUFM memory (1k)
            RF_ModuleSupportBoardV2 &_parent;
            RF_Cpld_UFM              _cpldUFM;
        public:
            RF_BrickModuleV2(RF_ModuleSupportBoardV2&, const NameSimId&, int);
            virtual ~RF_BrickModuleV2();

            RF_ModuleSupportBoardV2 &getMsbBoard() const { return _parent; }
            virtual Core::Eeprom          &getFlashMem() { return _cpldUFM; }
            Core::Eeprom *findEeprom(const std::string&, std::string*);
            virtual double readMonitor(Core::HWContext&, int monId) const;
            RF_BrickModuleV2(const RF_BrickModuleV2&) = delete;// Disallow copies of any kind.
            RF_BrickModuleV2 &operator=(const RF_BrickModuleV2&) = delete;
        };
    }
}
