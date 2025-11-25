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
 *  Phoenix::TailorFactory template:
 *    Phoenix::TailorFactoryItf for Tailor based DMDx (Phoenix) Instruments.
 *
 *    A Tailor instrument utilizes a LTXC base Instrument
 *      With an add-on Tailor module that provides customized user implementation.
 *
 *   The TailorFactory instantiates customized Tailor modules.
 *
 *   The TailorModule prodives a simple user development base for the user to extend.
 *    Primary responsibility of a Tailor module:
 *    1.  Define module Name, used for inventory / construction purposes.
 *        ** This will become the primary instrument name in system inventory.
 *    2.  Define FPGAs that need SW load assistance.
 *    3.  Define the Physical driver startup.
 *
 *
 *   class XYZ : public TailorInstrModule {
 *       ...
 *   };
 *
 *   namespace {
 *       LTXC::Tailor::TailorFactory<XYZ> classXyzFactory("FactoryXyzName");
 *   }
 *
*/

#include "instrument_generic/generic/InstrumentModule.h"
#include "instrument_generic/generic/IdEeprom.h"
#include "instrument_generic/i2c/I2cEepromT1.h"
#include "TailorHwInterface.h"
#include "TailorFactoryItf.h"

namespace LTXC
{
	namespace Tailor {

		//-------------------------------------------------------------------
		class TailorInstrModule : public Core::InstrumentModule {
		public:
			TailorInstrModule(const Core::InstrumentId&, TailorHwInterface&);
			virtual ~TailorInstrModule();

            // Called at end of Instrument construction sequence allowing registration 
            //  and setup to be performed where the parent instrument object is usable.
			virtual void finalizeConstruction() {}

            TailorHwInterface  &getTailorHwInterface() const { return _hwItf; }

            enum IdEepConstants {
                IdEepromSize = 8192,  // AT24c64 (or larger) required.
                IdSize      = 1024,
                ScratchSize = 256, // Scratchpad for DCV to verify access 
                IdStart     = 0,
                SpareStart  = IdSize
                //Size determined at runtime based on actual eeprom size.
                //SpareSize   = IdEepromSize - IdSize - ScratchSize, // For user.
                //ScratchStart= IdEepromSize -ScratchSize,
            };
            // For user usage as needed. ** CalStorage also exists (6MByte) from parent instrument.
			Core::Eeprom &getSpareEepromSpace(); // Eeprom access for allocated spare space.

            // Id interfacees used by system.
			const Core::InstrumentId          &getId() const { return _modId; }
			Core::IdEeprom             *findIdEeprom()       { return &_idEp; }
			bool             validId(Core::HWContext&)       { return true; }

			Core::Eeprom *findEeprom(const std::string&, std::string*);
 
            // TailorModules must identify & trigger instanciation of there provided drivers.
			//virtual void identifyUnisonIDrivers() =0; // Static definition needed.
			virtual void instantiateDrivers() = 0;
            virtual const std::string &getInstallDir() const =0;
            virtual const std::string &getFactoryName() const =0;
			virtual bool isAlive(Core::HWContext&, std::ostream *str=0) const =0;

            // Configuration items
			//virtual void hwProbe(Core::HWContext&);

            virtual int getResourceSpaceSize() const { return 1; } // Global space rsrc still needs 1 rsrc.

			// createSpecialGroups, create special ResourceGroups for the instrument
			virtual void createSpecialGroups() {}

            // Pre/Post FPGA loading methods.
			//virtual void configInitialize(Core::HWContext&, ConfigMode cmode);
			//virtual void configFinalize(Core::HWContext&, ConfigMode cmode);

            // Deterimine if FPGA can be loaded in a DUT safe fashion when AdapterBoard is present.
			virtual bool dutSafe (Core::HWContext&) { return false; }

            // Fully initialize / reset module.
			//virtual void selfInit(Core::HWContext &hwc) { selfReset(hwc); }
			//virtual void selfReset(Core::HWContext&) {}

            //--------------------------------------------
			// Instantiation access for modules, provides shortcut to Core::Instrument methods.
			void registerEeprom(Core::Eeprom&); // Eeproms registered general access, non-id/cal/history.
			void registerModule(Core::InstrumentModule&);

            // Pre hwProbe configuration: Initialize resource # assignments (if any)
			virtual void initBus(const Cosmos::BitMask &rsrcAssignment) {}

            class EventExtender {
            public:
                EventExtender();
                virtual ~EventExtender();
                // Called during the event alignment process, for synchronization of SegBus event logic
                // 
                virtual bool evEventAlign(Core::HWContext&, std::ostream*) = 0;
            };

            void registerEventExtender(EventExtender&);

		private:
            TailorHwInterface &_hwItf;

			Core::I2C_EepromT1 _eep;
			Core::IdEeprom     _idEp;
			Core::InstrumentId _modId;
			Core::Eeprom      *_spareSpace;

            //< Disallowed copies of any type.
			TailorInstrModule(const TailorInstrModule&);
			TailorInstrModule &operator=(const TailorInstrModule&);
		};

		//-------------------------------------------------------------------
		//-------------------------------------------------------------------
		template <class T> class TailorFactory : public TailorFactoryItf {
		public:
            TailorFactory(const char *name, TailorFactoryItf::ModuleType mtype=TailorFactoryItf::BowTie_V1)
                : TailorFactoryItf(name, mtype) {}
            TailorFactory(const char *name, const std::string &parName)
                : TailorFactoryItf(name, parName) {}
			~TailorFactory() {}

			TailorInstrModule *create(const Core::InstrumentId &tailorId, TailorHwInterface &hwIf) {
				return new T(tailorId, hwIf); }

			void identifyUnisonIDrivers() {
				T::identifyUnisonIDrivers(); // Tailor<T> must provide a static identifyUnisonIDrivers method.
			}

		private: //< Disallowed copies of any type.
			TailorFactory(const TailorFactory&);
			TailorFactory &operator=(const TailorFactory&);
		};
		//-----------------------------------------------------------------------------
	}
}
