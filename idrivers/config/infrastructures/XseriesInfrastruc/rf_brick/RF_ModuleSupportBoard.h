#pragma once
/*************************************************************************\
* (c) Copyright 2010-2013 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or   *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
/*! @file
 *
 *  Generic XSeries RF_ModuleSupportBoard definition.
 *   This represent the physical structure of the XSeries brick.
 *    which is then use in the XSeries and Phoenix system, 
 *    via the associate "Instrument" object.
 *
*/
#include "instrument_generic/fpga/JTagFpga.h"
#include "RF_BrickModule.h"

namespace LTXC
{
    namespace Xseries {

		class RF_ModuleSupportBoard : public Core::InstrumentModule {

			// The FPGAs that can be programed for software release updates.
			Core::JTagFpga     _BI_Fpga;
			Core::RegisterBus &_myBus;

			// The Module I2C serial busses are controlled from a common mechanism so
			// the SW will deal with them using a common data-flow interlock mechanism
			// so the interfaces are only used 1 at a time.
			mutable Cosmos::Mutex _i2cMutex;

			RF_BrickModule _mod0;
			RF_BrickModule _mod1;
			RF_BrickModule _mod2;
			RF_BrickModule _mod3;
			RF_BrickModule _mod4;
			RF_BrickModule _mod5;
			RF_BrickModule _mod6;
			RF_BrickModule _mod7; // Not typically used.

		public:
            //---------------------------------------------------------------------------------
			// SBClock control allows the StepBus clock to be turned on / off.  
			//  The Clock is turned off during RF bruntime usage to reduce noise.
			//  Bus control instruments register a SBC controller for a set of Brick slots.
            class SBC_Control {
				const Core::InstrumentInfo& _iInfo;
            public:
				SBC_Control(const Core::InstrumentInfo&);
				virtual ~SBC_Control() {}

				static SBC_Control *findController(int msbSlot); // Returns controller for msbSlot.

				const Core::InstrumentInfo &getInstrInfo() const { return _iInfo; }
				virtual bool isSupportedSlot(int slot) const = 0;
				virtual void enableDataBusClock(Core::HWContext&, bool on1_Off0) =0;
				virtual unsigned doDummyRead(Core::HWContext&) =0; // Used for quick inter lock where needed.

				SBC_Control(const SBC_Control&) = delete; // No copies
				SBC_Control &operator=(const SBC_Control&) = delete; // No assignment
            };
            //---------------------------------------------------------------------------------
			// MSB configHelper handles all register access required by the generic RF_MSB configDriver.
			//  This allows the various implementations to change the testRegister, revRegisters and resetRegisters.
            class ConfigHelper {
                RF_ModuleSupportBoard *_parent;
                SBC_Control *_sbcControl;
            protected:
				Core::RegisterBus &getRegBus();
            public:
                ConfigHelper(RF_ModuleSupportBoard*); // Registers to parent upon instantiation
                virtual ~ConfigHelper() {}

                virtual SBC_Control &getSbcControl();

				virtual void checkPower(Core::HWContext&) {}
				virtual void enableDataBusClock(Core::HWContext&, bool on1_Off0);
				virtual unsigned int readFpgaRev(Core::HWContext&) =0;
				virtual bool checkAndClearStatus(Core::TesterBus::ErrorStatus&) { return false; }
				virtual void addTestRegisters(Core::TestSupport::RegisterSet&) {}
				virtual void selfReset(Core::HWContext&) {}
                virtual RF_ModuleSupportBoard &parent() const;
                virtual unsigned int readAdc(Core::HWContext&, int moduleId=-1, int adcChan=-1);
                virtual double readAdcV(Core::HWContext&, int moduleId=-1, int adcChan=-1);
                virtual double readMonitor(Core::HWContext &hwc, int moduleId=-1, int monitorId=-1) { 
                    return readAdc(hwc, moduleId, monitorId); }

                ConfigHelper           (const ConfigHelper&) =delete; // No copies
                ConfigHelper &operator=(const ConfigHelper&) =delete; // No assignment
            };
        private:
		    ConfigHelper *_configHelper; // Always a valid pointer.
            //---------------------------------------------------------------------------------
		public:
            // Module ID table with names and simId's for each of the 8 possible items.
            //  Modules with empty name default to non-existent.
            typedef RF_BrickModule::NameSimId ModuleIdTable[8];
            static const ModuleIdTable &getNullModIds();

			RF_ModuleSupportBoard(const Core::InstrumentInfo&, const std::string&, Core::RegisterBus&, 
                                  const ModuleIdTable& mTbl=getNullModIds());
			virtual ~RF_ModuleSupportBoard();

			RF_BrickModule &getBrickModule(int); 
			Core::RegisterBus  &getRegBus() const { return _myBus;    }
			Cosmos::Mutex        &hwMutex() const { return _i2cMutex; } // Hw Mutex to assure serialized access.

			// Turns databus clock to MSB board on/off, could affect the system.
			virtual void enableDataBusClock(Core::HWContext&, bool on1_Off0);

			virtual void finalizeConstruction();
            virtual void assignJtagDevice(Core::JTagDevice&);
			virtual void constructJtagChain(Core::JTagPort&, int devId=-1);

			virtual void hwProbe(Core::HWContext&); // Bring unexpected (noName) modules into config.
			virtual bool isAlive(Core::HWContext&, std::ostream *str=0) const;

			// One time call after FPGA loading to finalize the config.
			virtual void configFinalize(Core::HWContext&, Core::InstrumentConfig::ConfigMode);

			// These all call the registered ConfigHelper for register specific control.
			virtual bool checkAndClearStatus(Core::TesterBus::ErrorStatus&);
			virtual void addTestRegisters(Core::TestSupport::RegisterSet&) const;
			virtual void selfReset(Core::HWContext&);

            // For TPRA new methods added to end with defaults.
			virtual const Cosmos::TokenCodeSet &getMonitorIds() const; // empty set is default
			virtual double readMonitor(Core::HWContext&, const Cosmos::Token&); // Generic data access for CapDebugHelper
			virtual double readMonitor(Core::HWContext&, int monId) const;
			virtual RF_BrickModule  &getMsbModule(int idx)   { return getBrickModule(idx); }
            virtual ConfigHelper    &getConfigHelper() const { return *_configHelper; } // Always valid, could be null device.

			RF_ModuleSupportBoard(const RF_ModuleSupportBoard&) = delete; // Disallow copies of any kind.
			RF_ModuleSupportBoard &operator=(const RF_ModuleSupportBoard&) = delete;
		};

        //---------------------------------------------------------------------------------
        //  V2 version to be rolled into main version for 2109.
		class RF_ModuleSupportBoardV2 : public RF_ModuleSupportBoard {
		public:
            class ModTable { // Sub-classable module table to allow subclass specialization of RF_BrickModule.
            public: 
                static ModTable *getDefault(RF_ModuleSupportBoardV2&, const RF_ModuleSupportBoard::ModuleIdTable&);
                ModTable();
                virtual ~ModTable();
                virtual RF_BrickModuleV2 &getModule(int) =0;
                ModTable(const ModTable&) = delete; // Disallow copies of any kind.
                ModTable &operator=(const ModTable&) = delete;
            };
        private:
            ModTable *_modTable; 
		public:
			RF_ModuleSupportBoardV2(const Core::InstrumentInfo&, const std::string&, Core::RegisterBus&);
			virtual ~RF_ModuleSupportBoardV2();
			virtual void finalizeConstruction(ModTable*); // ModTable is owned by RF_ModuleSupportBoardV2.
			virtual RF_BrickModule &getMsbModule(int id);

			RF_ModuleSupportBoardV2(const RF_ModuleSupportBoardV2&) = delete; // Disallow copies of any kind.
			RF_ModuleSupportBoardV2 &operator=(const RF_ModuleSupportBoardV2&) = delete;
		};
	}
}
