#ifndef _PHOENIX_XADAPTER_INSTRUMENT_H_
#define _PHOENIX_XADAPTER_INSTRUMENT_H_
/*************************************************************************\    
* (c) Copyright 2010-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 *  Phoenix XSeries standalone Adapter Instrument driver.
 *   Used in the checkout / development of the adapter module.
 *
*/
#include "instrument_generic/generic/Instrument.h"
#include "instrument_generic/i2c/I2cEepromT0.h"
#include "config/infrastructures/PhxAdaptXInfra/AdapterCPIx.h"
#include "config/infrastructures/XseriesInfrastruc/databus/SoftwareI2c.h"
#include "config/infrastructures/XseriesInfrastruc/databus/XseriesIdTranslator.h"

namespace LTXC 
{
    namespace Phoenix {

		class XAdapterInstrument : public Core::Instrument {
		public:
			XAdapterInstrument(const Core::InstrumentId&, InstrumentPciFabric&);
			~XAdapterInstrument();

			static void identifyUnisonIDrivers();
			const std::string &getInstallDir() const;
			const std::string &getFactoryName() const;

			int getResourceSpaceSize() const;
			void getThreadableRsrcTable(ThreadableRsrcTable &threadRsrcs);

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
			// Dmy object to handle a generic (undefined / unstuffed) XAdapter.
			//  The stuffed adapter only provides ID and basic Big/HugeBus access.
			//  The X instrument object is not loaded.  To get the X instrument
			//   loaded the adapter ID must be properly configured.
			class DmyXBrd : public Core::InstrumentBusSM {
				Core::RegisterBus &_bigBus;
				Cosmos::Mutex _i2cMutex; // locks the i2c bus
				Xseries::SoftwareI2c _i2cBus;      // used in I2C_EepromT0
				Core::I2C_EepromT0 _idEep;
				Xseries::XseriesIdTranslator _idTrans; // Object for Xseries ID access.
				Core::InstrumentId _adpId;
				Core::EventLink _eventLink;
				Core::IdEeprom *findIdEeprom();
				bool validId(Core::HWContext&);
				const Core::InstrumentId &getId() const { return _adpId; }
				bool isAlive(Core::HWContext&, std::ostream *str=0) const;
				Core::RegisterBus &getAssignedRegBus(int);
				bool checkAndClearStatus(Core::TesterBus::ErrorStatus&);
				void hwProbe(Core::HWContext&);
				void configInitialize(Core::HWContext&, ConfigMode);
				void configFinalize(Core::HWContext&, ConfigMode);
				void busInit();
				Core::EventLink &getEventLink() { return _eventLink; }
				void print(std::ostream &str) const;
				void displayConfig(Core::HWContext&, std::ostream&, 
								   Core::ConfigDisplay::Flags, const std::string&) const;
			public:
				DmyXBrd(const Core::InstrumentInfo&, Core::RegisterBus&);
				~DmyXBrd();
			private: // Disallow copies of any kind.
				DmyXBrd(const DmyXBrd&);
				DmyXBrd &operator=(const DmyXBrd&);
			};

			AdapterCPIx _myBus;
			DmyXBrd     _xBrd;

			// Disallow copies of any kind.
			XAdapterInstrument(const XAdapterInstrument&);
			XAdapterInstrument &operator=(const XAdapterInstrument&);
		};
    }
}
#endif //_PHOENIX_XADAPTER_INSTRUMENT_H_

