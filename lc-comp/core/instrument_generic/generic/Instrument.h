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
 * Generic Instrument interface
 *
*/
/*
Acknowledgments: Copied from XTOS system SW.
*/

#pragma once

#include "testerbus/instrument/InstrumentBase.h"
#include "instrument_generic/fpga/Fpga.h"
#include "instrument_generic/testsupport/TestHydrant.h"

namespace LTXC
{
	namespace Core {
		class Eeprom;
		class IdEeprom;
		class InstrumentBusSM;
		class InstrumentHistory;
		class InstrumentModule;

		class Instrument : public InstrumentBase {
		public:

			Instrument(const InstrumentId &brdId);
			virtual ~Instrument();

			// From InstrConfig object for all usages.
			virtual const InstrumentInfo &getInstrInfo() const { return _instrInfo; }
			// In general, the marketing name == the EEPROM name, which is handled
			// in the base class.  For the few cases where it's not the same, the
			// derived Instrument class will implement its own getMarketingName().
			// SPR 161779
			virtual const std::string &getMarketingName() const;
			// From InstrBase for configuration process.
			virtual InstrumentInfo    &accessInstrInfo() { return _instrInfo; }

			// InstrumentBase implementations for TesterBus usage of an instrument.
			Instrument &getInstrument() { return *this; }

			virtual Eeprom                 &getCalStorage() const;
			virtual IdEeprom                 &getIdEeprom() const;
			virtual InstrumentHistory    &getInstrHistory() const;
			virtual InstrumentBusSM               &getBus() const;

			// Fast access method to instrument RegisterBus
			RegisterBus &getRegisterBusByName (const std::string&) const;
			RegisterBus &getRegisterBusByIndex(int busTableIndex) const;

			typedef std::vector <InstrumentModule *> InstrModList;
			virtual const InstrModList &getModules() const { return _modList; }
			InstrModList listModules(bool includeBus = true) const;
			InstrumentModule *findModule(const std::string &modName) const;
			InstrumentModule &getModule(const std::string &modName) const;

			typedef std::vector<Eeprom *> EepromList;
			virtual const EepromList &getEeproms() const { return _eepList; }
			Eeprom *findEeprom(const std::string &eepName) const;
			Eeprom &getEeprom(const std::string &eepName) const;

			// The following resource Items must be consistent for the Instrument.
			virtual const ResourceItemList &getResourceItemList() { return _instrRsrcs; }

			const TestSupport::RegisterSet  &getRegTestSet() const { return _testRegs; }
			const TestSupport::HydrantSet &getTestHydrants() const { return _testHydrants; }

			virtual const ResourceItem &getResourceItem(const std::string &pogoId) const;
			virtual std::string getPogoId(const ResourceItem &rItem);

			virtual void gatherFpgas(HWContext&, FpgaList &fpgaList, std::string const &name);
			virtual void gatherModuleFpgas(HWContext&, FpgaList &fpgaList, std::string const &name);
			virtual void loadFpga(HWContext&, std::string const &fpgaName, bool force = false, std::string const &fpgaFile = "");

			typedef std::set<std::string> FeatureList;
			void setFeatures(HWContext&, FeatureList const &features);
			FeatureList getFeatures() const	{ return _features; }
			void addAttributes(const AttributeMap&);

			//-------------------------------------------------------------------
			// Sync setup methods:
			//  Return the min number (0 userOffset) of system clocks required for the particular sync type.
			//virtual unsigned int getSyncOffset(SyncType::OffsetCodes) { return 0; }
			//  Validate the requested syncOffset can be accomidated by the instrument.
			//virtual bool checkSyncOffset(SyncType::OffsetCodes, unsigned int requestedOffset) { return true; }

			//------------------------------------------------------------------
			// **** Probing is a PER-INSTANCE interface.
			// Rem:: During bus config, resource table is not setup yet 
			//         so access must be per Instance/Item.
			// Probe for instrument sub-units, 
			//  Instanciating them as found, and also
			//   initialize Instrument SystemMonitoring.
			virtual void probeConfig(HWContext&);

			// Per instance, simple pass thru to BusSM, allowing instrument level specialization.
			virtual void powerOnReset(HWContext&); // hwConfig & initialize needed after this.

			//------------------------------------------------------------------
			// ****  These operate on the Resource Group given in the HWContext.
			// Configure instrument, loading all Fpga's.
			//  Includes initialization after configuation.
			typedef enum { NoChange = 0, HwLoaded = 0x1, HwNoLoad = 0x40, HwErrors = 0x80, VerifyErrors = 0x100 } IConfigState;
			virtual IConfigState hwConfig(HWContext&, ConfigMode cmode = Update);

			// These occur after Instrument is fully programmed.
			//   AfterConfig initialize, destroy/re-init all associated structures.
			//   Board full reset. SW structures maintain persistence if applicable.
			//   Board fast reset. No SW structures updates, essential HW resetting only.
			virtual void initialize(HWContext&) = 0;
			virtual void fullReset (HWContext&) = 0;
			virtual void fastReset (HWContext&) {}
			virtual bool dutSafe (HWContext&) { return false; }

			virtual void validateState(HWContext&, SystemState state) ;

			//Call this method from orion (persistent object) to store state values
			//(stored values are validated later in validateState())
			virtual void storeStateValues(HWContext&, SystemState state){}

			//------------------------------------------------------------------
			// **** The following function is implemented in instrument specific 
			// **** class for validating mode of given resource list
			virtual bool validateResources(const Cosmos::BitMask &rsrcList, 
										   const std::string &mode) { return true;}

			//------------------------------------------------------------------
			// **** The following display routines are, per Instance.  If given
			// ****  a group, only the first instrument in the group will display.
			virtual void displayConfig(HWContext&, std::ostream &str, 
									   ConfigDisplay::Flags flags = ConfigDisplay::Normal,
									   const std::string &offs = "") const;

			//------------------------------------------------------------------
			// Insert / create the pogo map.
			virtual void insertPogoMap(InstrumentPogoMap *cMap=0);
			virtual void createMemoryManagers(HWContext&) {};

			//------------------------------------------------------------------
			// Registration of our indexName, relative to our system position.
			//  This is used in display outputs.
			void registerIndexName(const std::string&);

			//------------------------------------------------------------------
			// Instantiation access for modules, virtual to allow subclass visbility when needed.
			virtual void registerEeprom(Eeprom&); // Eeproms registered general access, non-id/cal/history.
			virtual void registerModule(InstrumentModule&);

		protected:

			virtual void print(std::ostream &str) const;
			virtual const std::string &xmlTagName() const;

			//------------------------------------------------------------------
			// **** registerDrivers is called by the TesterBus instrumentTable 
			// ****  initialization process and is handled in this generic Instrument 
			// ****  object.  The Instrument MUST NOT extend this method as it includes
			// ****  the system required Driver updateDependency process.
			// ****  The Instruments are required to implement the instantiate method.
			bool registerDrivers();
			virtual void instantiateDrivers() = 0;

			virtual void probeWrapup (HWContext&);

			//------------------------------------------------------------------
			// **** The following routines are for config, called per Type.
			// ****  These operate on ALL instruments of given type.
			// ***   These use InstrumentTable item# access, since resource mapping not setup yet.
			virtual void gatherAllFpgas      (HWContext&, FpgaList &fpgaList, const std::string &name);
			virtual void gatherAllModuleFpgas(HWContext&, FpgaList &fpgaList, const std::string &name);
			virtual void initializeConfig    (HWContext&, ConfigMode);
			virtual void finalizeConfig      (HWContext&, ConfigMode);

			// Verify FPGA versions match expected versions.  Module status update as needed.
			virtual bool verifyConfig (HWContext&); // True indicates all is good, false = error;

			//------------------------------------------------------------------
			// The following routines are for general usage, called per Type.
			//  These operate on the Resource Group given in the HWContext.
			virtual void initSerial          (HWContext&);
			virtual void resetSerial         (HWContext&);

			// Per instance, defined in InstrumentConfig,
			//  Instrument::selfXxxx runs prior to module selfXxxx routines.
			//virtual void selfInit (HWContext &hwc) { selfReset(hwc); }
			//virtual void selfReset(HWContext &hwc) {}
			//  Instrument::selfFinalXxxx, runs at the end of the init after all modules.
			virtual void selfFinalInit (HWContext &hwc) { selfFinalReset(hwc); }
			virtual void selfFinalReset(HWContext &hwc) { }

			//------------------------------------------------------------------
			// The following routines are called Per Instrument Instance.
			//  and only operate on the given Instance.
			void registerCore(InstrumentBusSM&, IdEeprom&, InstrumentHistory&, Eeprom &calStore);
			//void registerPogoClass(InstrPogoClass *pClass);
			void registerUniqueId (const std::string &uId);
			void registerRsrcList (const Cosmos::BitMask &rlist);
			void updateManagedRsrcs(const ResourceId&);

			virtual void addFpgasToList(FpgaList &fpgaList, const std::string &name);

			// Force implementation to assure resourceItems are created at HW probe time.
			virtual void hwProbe (HWContext&) = 0;

			virtual void setSwFeatures(HWContext&, FeatureList &features) {}
			virtual void setHwFeatures(HWContext&, FeatureList const &features);

			// Provide default setting of _state for the instrument.
			virtual void configInitialize(HWContext&, ConfigMode) { _state = Configured; } 

			InstrumentInfo    _instrInfo;
			ResourceItemList  _instrRsrcs;

		private:
			InstrumentBusSM   *_busSM; // Required registered objects.
			IdEeprom          *_idEep;
			InstrumentHistory *_iHist;
			Eeprom            *_calStore;

			InstrModList     _modList;
			EepromList       _eepList;
			FeatureList      _features; //!< Features

			// Registers / MemoryPorts available for diag testing.
			TestSupport::RegisterSet _testRegs;
			TestSupport::HydrantSet  _testHydrants;

			void _modWrapup(InstrumentModule &mod, HWContext&);
			void _dispConfig(HWContext&, std::ostream &str, 
							 ConfigDisplay::Flags fFlgs, const std::string &offs) const;

			// Disallow copies of any kind.
			Instrument(const Instrument&);
			Instrument &operator=(const Instrument&);
		};
	}
}
