#pragma once
/****************************************************************************\
* (c) Copyright 2002-2012, LTX-Credence Corporation                          *
*   This computer program includes Confidential, Proprietary Information and *
*   is a trade secret of LTX-Credence. Unless otherwise agreed to in writing *
*   by LTX-Credence, you have no license to use or exploit this program, and *
*   all use, disclosure, and/or reproduction is prohibited unless authorized *
*   in writing by an officer of LTX-Credence. All Rights Reserved.           *
\****************************************************************************/
/*! @file
 *
 *  Generic Instrument Module interface
 *
*/
/*
Acknowledgments: Copied from XTOS system SW.
*/

#pragma once

#include "testerbus/instrument/InstrumentConfig.h"
#include "instrument_generic/fpga/Fpga.h"

namespace LTXC
{
	namespace Core {
        namespace TestSupport {
            class RegisterObj;
			typedef std::set<RegisterObj> RegisterSet;
            class TestHydrant;
			typedef std::set<TestHydrant> HydrantSet;
        }
		class RegisterBus;
		class Eeprom;
		class IdEeprom;

		class InstrumentModule : public InstrumentConfig {
		public:
			InstrumentModule(const InstrumentInfo &iInfo, const std::string &name);
			virtual ~InstrumentModule();

			// From InstrConfig object for all usages.
			const InstrumentInfo &getInstrInfo() const { return *_parInstr; }

			virtual const std::string &getName() const { return _name; }
			virtual bool isAlive(HWContext&, std::ostream *str = 0) const;

			virtual void displayConfig(HWContext&, std::ostream&, 
									   ConfigDisplay::Flags flags = ConfigDisplay::Normal, 
									   const std::string &offs = "") const;

			// Check and report (then clear) any communication error the object has encountered.
			virtual bool checkAndClearStatus(TesterBus::ErrorStatus&) { return false; }

			// Return local module assignment when available.
			int                    getBaseRsrc() const;
			const ResourceId        &getRsrcId() const;
			const Cosmos::BitMask &getRsrcList() const;

			// Methods called from parent instrument during configuration process.
			void setRsrcList(Cosmos::BitMask);
			virtual void addTestRegisters(TestSupport::RegisterSet&) const { }
			virtual void addTestHydrants (TestSupport::HydrantSet&) const { }

			Fpga *findFpga(const std::string&) const;
			Fpga &getFpga(const std::string&) const;
			const FpgaList &getFpgaList() const { return _myFpgas; }; 

			// Module specific access, to possibly hidden eeproms.
			virtual Eeprom *findEeprom(const std::string&, std::string *fillList=0) { return 0; }

			// For configUpdate usage, IdEeprom is read-only to all others
			//  Default is no eeprom for a module, module is sub-servant to instrument ID.
			virtual IdEeprom *findIdEeprom() { return 0; }
			virtual bool validId(Core::HWContext&) { return false; }

			// Incase module has a temp sensor return temp.
			virtual double getTemp(HWContext&, bool hot=true) const { return -1.0; }
			virtual bool hasTemp(bool hot=true) const { return false; }

			// Verify FPGA versions match expected versions.  Module status update as needed.
			virtual bool verifyConfig (HWContext&); // True indicates all is good. False = error.

			//------------------------------------------------------------------
			// **** The following routines are called Per Instrument Instance.
			// ****  and only operate on the given Instance.
			virtual void addFpgasToList(FpgaList&, const std::string &name);

		protected:
			//------------------------------------------------------------------
			// Base class routines used by sub-class entities.
			void registerFpga(Fpga&, bool forceNext = false);
			void setFpgaDesignRev(Fpga&, unsigned int rev, unsigned int pureRev = 0xFFFFFFFF);
			friend class FpgaLoader; // Fpga loader can update state based on FpgaLoad results.

			virtual void print(std::ostream&) const;

			//------------------------------------------------------------------
			// Instrument probe for Hw configuration sub-units::
			//  Allows higher level instruments/areas to probe
			//  in subAreas for relavent objects to instanciate.
			virtual void hwProbe (HWContext&);

			// **** The following routines are called Per Instrument Instance.
			// ****  and only operate on the given Instance.
			// Module configuration::
			//   configInit,  prior to any Fpga loading. 
			virtual void configInitialize(HWContext&, ConfigMode cmode);

			void updateInstrInfo(const InstrumentInfo&, const std::string &nname="");

		private:
			const InstrumentInfo *_parInstr;
			const ResourceId *_rsrcId; // RsrcId perSlot/ModuleName.
			std::string _name;
			FpgaList  _myFpgas; // List of FPGAs for the module.

			InstrumentModule(const InstrumentModule&); // Disallow.
			InstrumentModule &operator=(const InstrumentModule&); // Disallow.
		};
	}
}
