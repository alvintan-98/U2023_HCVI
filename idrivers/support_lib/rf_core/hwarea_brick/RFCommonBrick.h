#pragma once
/*************************************************************************\
* (c) Copyright 2019-2019, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
// derived from /vobs/idrivers/support_lib/rf/rf_hardware.h
//
//  This is in the rf_config area.
//  **** THIS CAN NOT TOUCH any UNISON Variable or Header files. **********************
//   This includes anything related to / touching StructuredVariables / UTL_ErrorMessages
//   Can only depend on Cosmos/Core, Config/Infrastructure, and basic std/C types.
//   *** This is why all generic API's use int as id's for Brick/Generators/Modules.
//       The RF_BRICK, RF_GENERATOR, RF_MODULE enums are defined in UTLRFCommon.h 
//        that pulls in Unison via StructuredVariable EnumS.
//
//  Virtualized RF area structures for building RF-Areas (per Driver type: UDC, Raven, RedDragon, RF32)
//    Based on the MSB common structure used by all RF setups.
//     MSB == ModuleSupportBoard which is a StepBus1 type of register interface.
//     Each MSB represents 1 slot in the system data-bus environment.
//     The MSB provides the data-control for a RF-Brick assembly.
//     The MSB 8 data control paths for 8 plugin modules.
//     Each Plugin-Module has 32-16bit registers. 2 registers are reserved, one for ID eeprom access.
//
//    AreaHardware - singleton per type. Contains all owned / controlled for the RF-driver type.
//      MsbBrick   - Common MSB Brick
//        MsbModule- Common MSB Module, either a Port or Mux
//      Generators          
//      SystemSingletonLO. // A type of generator.
//
//    All elements link to the ConfigObject that represent the instrument / module
//    
#include "config/infrastructures/XseriesInfrastruc/rf_brick/RF_ModuleSupportBoard.h"
#include "cosmlib/token/TokenCodeSet.h"

#define PRINT_TIMEOUT 0

namespace LTXC
{
	namespace RFSystem {

		// Forward class declaration for container definitions.
		class RfModule; 
		class RfBrick;
		class MsbBrick;
		class Generator;
		class AreaHardware;

		// Generic container definitions.
		typedef std::map<int,    RfBrick*> BrickMap;  // PerArea Bricks.
		typedef std::map<int,   RfModule*> ModuleMap; // Within a Brick, Port/Mux/xx  modules.
		typedef std::map<int,  Generator*> GenMap;    // PerArea Generators.
		typedef std::vector<AreaHardware*> AreaHwTable; // All known RfSystem::Areas.

		// Basic Generator data setup/control.
		struct BasicGenData {
			double ifFreq;
			double offs;
			double freq;
			double level;
		};

		//--------------------------------------------------------------------
        // Thread-safe runtime time object to hold the RfBrick DataBus Clock active while the object is in context.
        //  When all objects (across threads) are destroyed, the RfBrick DataBus clock is turned off.
        //  Object activation always turns on the clock, even if it should already be on.
        //  Clock is only turned off when all context objects area destroyed.
        // The context object manages the clock across brick types when there is common control.
        //  IE. XSeries:SSBA:Slot228-231, DMDx:RfAdapter:2slots per each adapter, mmWave:separateControl.
        //  This control is base on the RF_ModuleSupportBoard::SBC_Control implementation.
        class BrickClockContext {
            Core::HWContext &_hwc;
            MsbBrick &_brick;
            Xseries::RF_ModuleSupportBoard::SBC_Control &_sbcControl;
            bool _keepEnabled;
            unsigned _holdOff;      // uSec delay holdoff when turning off.
        public:
            BrickClockContext(Core::HWContext&, AreaHardware&, unsigned holdoff=0); // Turns clock on.
            BrickClockContext(Core::HWContext&, MsbBrick&, unsigned holdoff=0); // Turns clock on.
            ~BrickClockContext(); // If last context, clock is scheduled for turned off after holdoff expires.
            Xseries::RF_ModuleSupportBoard::SBC_Control &getSbcControl() { return _sbcControl; }
            MsbBrick &getBrick() { return _brick; }
            bool keepEnabledUponExit() const { return _keepEnabled; } // For Diag usage mainly.
            void setKeepEnabledUponExit(bool flg) { _keepEnabled = flg; } // For Diag usage mainly.
            bool toggleClkOff(Core::HWContext&); // Returns false if we are not soul owner. IE. usage count > 1.
            void toggleClkOn(Core::HWContext&);
            void setHoldOff(unsigned);
            unsigned getHoldOff() const { return _holdOff; }
            unsigned pendingHoldOff() const; // returns active background holdoff.
            BrickClockContext(const BrickClockContext&) = delete; // No copies.
            BrickClockContext &operator=(const BrickClockContext&) = delete; // No assignment.
        };

		//--------------------------------------------------------------------
		class RfModule {
			const std::string _name; // Optional name info
			const int _modId;        // Our index in parent.
            Core::InstrumentModule &_modConfig; // Config driver created Module object.
		protected:
			virtual ~RfModule();  // Should never be deleted, lives till process dies.
		public:
			RfModule(Core::InstrumentModule&, int, const std::string &optionalName="");

			int                              getModuleId() const { return _modId; }
			const std::string                   &getName() const { return _name; }
			const Core::InstrumentId              &getId() const { return getConfigMod().getId(); }
			const Core::InstrumentInfo     &getInstrInfo() const { return getConfigMod().getInstrInfo(); }
			virtual Core::InstrumentModule &getConfigMod() const { return _modConfig; }
			
			virtual void reset(Core::HWContext&, bool full=true) = 0;
			virtual void dump(Core::HWContext&, std::ostream&, const std::string &offs="") = 0;

			virtual int   readRevision(Core::HWContext&);
            virtual const Cosmos::TokenCodeSet &getMonitorIds() const; // empty set is default
			virtual double readMonitor(Core::HWContext&, int);
			virtual double readMonitor(Core::HWContext&, const Cosmos::Token&); // Generic data access for CapDebugHelper

			RfModule(const RfModule&) = delete; // No copies
			RfModule &operator=(const RfModule&) = delete; // No assignment
		};
		//--------------------------------------------------------------------
		class MsbModule : public RfModule {
		protected:
			virtual ~MsbModule();  // Should never be deleted, lives till process dies.
		public:
			MsbModule(Xseries::RF_BrickModule&, int, const std::string &optionalName="");

			Xseries::RF_BrickModule    &getConfigMod() const;
            virtual const Cosmos::TokenCodeSet &getMonitorIds() const;
			virtual double readMonitor(Core::HWContext&, int);
			virtual void dump(Core::HWContext&, std::ostream&, const std::string &offs="");

			MsbModule(const MsbModule&) = delete; // No copies
			MsbModule &operator=(const MsbModule&) = delete; // No assignment
		};

		//--------------------------------------------------------------------
		class RfBrick {
			const std::string _name; // Optional name info
			const int _brickId;      // Brick Id in our area parent.
            Core::InstrumentModule &_parent; // Config driver created Module object.
			ModuleMap _modMap;
		protected:
			virtual ~RfBrick();  // Should never be deleted, lives till process dies.
		public:
			RfBrick(Core::InstrumentModule&, int, const std::string &optionalName="");

			int                               getBrickId() const { return _brickId; }
			const std::string                   &getName() const { return _name; }
			const Core::InstrumentId              &getId() const { return getConfigMod().getId(); }
			const Core::InstrumentInfo     &getInstrInfo() const { return getConfigMod().getInstrInfo(); }
			virtual Core::InstrumentModule &getConfigMod() const { return _parent; }

			virtual void      setModule(RfModule*, int offs=0);
			virtual RfModule *getModule(int modId) const;
            const ModuleMap &getModuleMap() const { return _modMap; }

			virtual int   readRevision(Core::HWContext&);
            virtual const Cosmos::TokenCodeSet &getMonitorIds() const; // empty set is default
			virtual double readMonitor(Core::HWContext&, int);
			virtual double readMonitor(Core::HWContext&, const Cosmos::Token&); // Generic data access for CapDebugHelper

            virtual void enableDataBusClock(Core::HWContext&, bool on1off0) {}
			virtual void initialize(Core::HWContext&) {} // Program startup initialization
			virtual void shutdown(Core::HWContext&) {} // Program shutdown.
			virtual void reset(Core::HWContext&, bool full=false) {} // Runtime / processEvent actions.
			virtual void dump(Core::HWContext&, std::ostream&, const std::string &offs="");

			RfBrick(const RfBrick&) = delete; // No copies.
			RfBrick &operator=(const RfBrick&) = delete; // No assignment.
		};

		//--------------------------------------------------------------------
		class MsbBrick : public RfBrick {
		protected:
            typedef std::map<int, MsbModule*> MsbModMap; // Within a Brick, Port/Mux/xx  modules.
			MsbModMap _msbModMap;

			virtual ~MsbBrick();  // Should never be deleted, lives till process dies.
		public:
			MsbBrick(Xseries::RF_ModuleSupportBoard&, int, const std::string &optionalName="");

			Xseries::RF_ModuleSupportBoard &getConfigMod() const;

			virtual void       setMsbModule(MsbModule*);
			virtual MsbModule *getMsbModule(int modId) const;
			virtual int       numMsbModules() const { return _msbModMap.size(); }

            virtual void enableDataBusClock(Core::HWContext&, bool on1off0);
            virtual const Cosmos::TokenCodeSet &getMonitorIds() const;
			virtual double readMonitor(Core::HWContext&, int);

			MsbBrick(const MsbBrick&) = delete; // No copies.
			MsbBrick &operator=(const MsbBrick&) = delete; // No assignment.
		};

		//--------------------------------------------------------------------
		class Generator {
			const std::string _name; // Optional name info
			const int _genId;  // Our generator Id in our parent area.
		protected:
			const Core::InstrumentInfo &_instrInfo; // Config driver info for the Generator.
			virtual ~Generator(); // Should never be deleted, lives till process dies.
		public:
			Generator(const Core::InstrumentInfo&, int, const std::string &optionalName="");

			int                             getGenId() const { return _genId; }
			const std::string               &getName() const { return _name; }
			const Core::InstrumentId          &getId() const { return _instrInfo.getId(); }
			const Core::InstrumentInfo &getInstrInfo() const { return _instrInfo; }

			virtual void sendCommand(Core::HWContext&, int, double d1=-1e20, double d2=-1e20) {}
			virtual void sendCommand(Core::HWContext&, const std::string&) =0;
			virtual std::string readResponse(Core::HWContext&) =0;

			virtual void initialize(Core::HWContext&) {} // Program startup initialization
			virtual void shutdown(Core::HWContext&) {} // Program shutdown.

			virtual void reset(Core::HWContext&, bool full=false) {} // Runtime / processEvent actions.

			//--------------------------------------------------------------
			struct BasicLimits {
				enum GenOptions { NoOptions =0, HasAttn=1, HasMod=2 }; // Option BitFlags
				int genOptions;
				double minFreq;
				double maxFreq;
				double minLevel;
				double maxLevel;
			};
			virtual const BasicLimits &getLimits() const =0;
			virtual double getMinFrequency() const { return getLimits().minFreq; }
			virtual double getMaxFrequency() const { return getLimits().maxFreq; }
			virtual double getMinLevel()     const { return getLimits().minLevel; }
			virtual double getMaxLevel()     const { return getLimits().maxLevel; }
            virtual const bool canAttenuate()const { return getLimits().genOptions & BasicLimits::HasAttn; }
            virtual const bool canModulate() const { return getLimits().genOptions & BasicLimits::HasMod; }

			virtual void dump(Core::HWContext&, std::ostream&, const std::string &offs="");

            virtual const Cosmos::TokenCodeSet &getMonitorIds() const; // empty set is default
			virtual double readMonitor(Core::HWContext&, int);
			virtual double readMonitor(Core::HWContext&, const Cosmos::Token&); // Generic data access for CapDebugHelper

			virtual bool readData(Core::HWContext&, int, std::vector<double>&) { return false; }

			//--------------------------------------------------------------
			Generator(const Generator&) = delete; // No copies
			Generator &operator=(const Generator&) = delete; // No assignment
		};

		//--------------------------------------------------------------------
		class AreaHardware { // Per RfType Area hardware. IE. UDC, Raven, RedDragon, RF32
			const std::string _areaName;
            int _maxBrickId;
            int _maxGenId;
		protected:
			BrickMap _brickTable;
			GenMap   _genTable;
			virtual ~AreaHardware();  // Should never be deleted, lives till process dies.
		public:
			AreaHardware(const char*);

			const std::string &getName() const { return _areaName; }
	
			static const AreaHwTable &getRfAreas();

			static void       setSystemLO(Generator*);
			static Generator *getSystemLO();

			const BrickMap &getBrickMap() const { return _brickTable; }
			const GenMap     &getGenMap() const { return _genTable; }

			virtual void setGenerator(Generator*);
			virtual void setBrick    (RfBrick*);

			// Default turns Clock on/off (1/0) for all bricks in our area.
			virtual void setSbcClock(Core::HWContext&, bool On1_Off0); 
	
			virtual int           getNumBricks() const { return _brickTable.size(); }
            virtual int           getMaxBrickd() const { return _maxBrickId; }
			virtual int       getNumGenerators() const { return _genTable.size(); }
            virtual int      getMaxGeneratorId() const { return _maxGenId; }
			virtual Generator* getGenerator(int) const;
			virtual RfBrick*   getBrick    (int) const;

			// Simple defaults for baseclass. Not all areas have Awg/Dig assignments.
			virtual int  getNumAWGs()              const { return 0; }
			virtual int  getNumDIGs()              const { return 0; }
			virtual int  getAWGSlot    (int genId) const { return -1; }
			virtual int  getDIGResource(int digId) const { return -1; }
			virtual bool getDIGUserCoax(int digId) const { return false; }
			virtual int  getDIGSlot    (int digId) const { return -1; }

			virtual void dump(Core::HWContext&, std::ostream&, const std::string &offs="");

			AreaHardware(const AreaHardware&) = delete;            // No copies
			AreaHardware &operator=(const AreaHardware&) = delete; // No assignment
		};
	}
}
