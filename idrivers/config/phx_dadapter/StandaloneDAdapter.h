#ifndef _PHOENIX_DADAPTER_INSTRUMENT_H_
#define _PHOENIX_DADAPTER_INSTRUMENT_H_
/*************************************************************************\    
* (c) Copyright 2010-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 *  Phoenix Diamond-standalone Adapter Instrument driver.
 *   Used in the checkout / development of the adapter module.
 *
*/
#include "config/infrastructures/DmdInfrastruc/databus/BusSM.h"
#include "instrument_generic/generic/Instrument.h"
#include "config/infrastructures/PhxAdaptDInfra/AdapterCPId.h"
#include "config/infrastructures/PhxAdaptDInfra/DmdRegisterDirector.h"

namespace LTXC 
{
    namespace Phoenix {

		class DAdapterInstrument : public Core::Instrument {
		public:
			DAdapterInstrument(const Core::InstrumentId&, InstrumentPciFabric&);
			~DAdapterInstrument();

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

		protected:
			// Instrument one-time configuration per-type:
			void instantiateDrivers();

			// Instrument one-time configuration per-slot:
			//  hwProbe,     find modules and create resources.
			//   createSpecialGroups, create special Resource Groups for the instrument.
			//  configFinal, post FPGA loading cleanup.
			void hwProbe(Core::HWContext&);
			void configFinalize(Core::HWContext&, Core::InstrumentConfig::ConfigMode);

		private:
			// Dmy objects to handle a generic (undefined / unstuffed) DAdapter.
			//  The stuffed adapter only provides ID and basic DmdBus access.
			//  The DMD instrument object is not loaded.  To get the DMD instrument
			//   loaded the adapter ID must be properly configured.
			class DmyDmdBus : public Core::InstrumentBusSM {
				Core::Plx9656 _plxFrontEnd; // Object for Dmd register access.
				Core::PciConfigBus *_dmdCfgBus;
				Core::EventLink _eventLink;
			public:
				DmyDmdBus(const Core::InstrumentInfo&, InstrumentPciFabric&, Core::RegisterBus&);
				~DmyDmdBus();
				Core::Plx9656 &getFrontEnd() { return _plxFrontEnd; }
				bool isAlive(Core::HWContext&, std::ostream *str=0) const;
				Core::RegisterBus &getAssignedRegBus(int);
				Core::EventLink &getEventLink() { return _eventLink; }
				bool checkAndClearStatus(Core::TesterBus::ErrorStatus&);
				void hwProbe(Core::HWContext&);
				void configInitialize(Core::HWContext&, ConfigMode);
				void busInit();
			private: // Disallow copies of any kind.
				DmyDmdBus(const DmyDmdBus&);
				DmyDmdBus &operator=(const DmyDmdBus&);
			};

			class DmdIdMod : public Core::InstrumentModule {
				DmyDmdBus &_bus;
				Core::Plx9656::CfgEeprom _cfgEep; // Contains Plx setup and BoardId info.
				Diamond::DmdIdTranslator _idTrans; // Object for Dmd ID access.
				Core::InstrumentId _adpId;
				Core::IdEeprom *findIdEeprom();
				bool validId(Core::HWContext&);
				const Core::InstrumentId &getId() const { return _adpId; }
				bool isAlive(Core::HWContext&, std::ostream *s=0) const;
				void configInitialize(Core::HWContext&, ConfigMode);
				void configFinalize(Core::HWContext&, ConfigMode);
			public:
				DmdIdMod(const Core::InstrumentInfo&, DmyDmdBus&);
				~DmdIdMod();
			private: // Disallow copies of any kind.
				DmdIdMod(const DmdIdMod&);
				DmdIdMod &operator=(const DmdIdMod&);
			};
			DmdRegisterDirector::RegStarter _dmdAccess;
			AdapterCPId _myBus;
			DmyDmdBus   _dmdBus;
			DmdIdMod    _board;

			// Disallow copies of any kind.
			DAdapterInstrument(const DAdapterInstrument&);
			DAdapterInstrument &operator=(const DAdapterInstrument&);
		};
    }
}
#endif //_PHOENIX_DADAPTER_INSTRUMENT_H_
