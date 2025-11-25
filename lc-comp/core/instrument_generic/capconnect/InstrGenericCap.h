/*************************************************************************\
* (c) Copyright 2010-2016 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 *  CAP drivers for:
 *    InstrGeneric.
 *       Instrument
 *       InstrModule
 *
*/

#pragma once

#include "testerbus/capconnect/InstrumentCap.h"
#include "instrument_generic/generic/InstrumentModule.h"

namespace LTXC
{
	namespace Core {
		namespace InstrGeneric { namespace Cap {

			//-----------------------------------------------------------------------
			// Instrument Cap driver
			class InstrGenericCap : public TesterBus::Cap::InstrConfigCap {
				Instrument &_instr;
				~InstrGenericCap(); // Only deletable by baseClass destroy method.

				InstrGenericCap(Instrument&, Cosmos::CapContext&, TesterBus::Cap::InstrConfigCap*);

				//----------------------------------------------------
				// Get object based on current selection item.
				const Cosmos::CapRoute::Node *getIHist(const Cosmos::Token&, Cosmos::CapContext&, Cosmos::CapContext&);
				const Cosmos::CapRoute::Node *getCalSt(const Cosmos::Token&, Cosmos::CapContext&, Cosmos::CapContext&);

				// select string = busName / int = bus#.
				const Cosmos::CapRoute::Node *getRegBus(const Cosmos::Token&, Cosmos::CapContext&, Cosmos::CapContext&);
				// select string = eepromName.
				const Cosmos::CapRoute::Node *getEeprom(const Cosmos::Token&, Cosmos::CapContext&, Cosmos::CapContext&);
				// select string = busName.
				const Cosmos::CapRoute::Node *getI2c (const Cosmos::Token&, Cosmos::CapContext&, Cosmos::CapContext&);
				// select string = busName.
				const Cosmos::CapRoute::Node *getSpi (const Cosmos::Token&, Cosmos::CapContext&, Cosmos::CapContext&);
				// select string = portName.
				const Cosmos::CapRoute::Node *getJTag(const Cosmos::Token&, Cosmos::CapContext&, Cosmos::CapContext&);
				const Cosmos::CapRoute::Node *getUsbP(const Cosmos::Token&, Cosmos::CapContext&, Cosmos::CapContext&);
				// select string = moduleName.
				const Cosmos::CapRoute::Node *getIMod(const Cosmos::Token&, Cosmos::CapContext&, Cosmos::CapContext&);
				// select string = pogoName / int = Relative index.
				const Cosmos::CapRoute::Node *getPogoRItm(const Cosmos::Token&, Cosmos::CapContext&, Cosmos::CapContext&);
				// select index/string <default=hot(0)>
				void getTemp    (const Cosmos::Token&, double&, Cosmos::CapContext&);

				void getMktgName(const Cosmos::Token&, std::string&, Cosmos::CapContext&);

				// List interfaces to see what is available.
				void listRegBuss  (const Cosmos::Token&, Cosmos::ArrayOfString&, int,int, Cosmos::CapContext&);
				void listEeproms  (const Cosmos::Token&, Cosmos::ArrayOfString&, int,int, Cosmos::CapContext&);
				void listI2cBuss  (const Cosmos::Token&, Cosmos::ArrayOfString&, int,int, Cosmos::CapContext&);
				void listSpiBuss  (const Cosmos::Token&, Cosmos::ArrayOfString&, int,int, Cosmos::CapContext&);
				void listJTagPorts(const Cosmos::Token&, Cosmos::ArrayOfString&, int,int, Cosmos::CapContext&);
				void listUsbPorts (const Cosmos::Token&, Cosmos::ArrayOfString&, int,int, Cosmos::CapContext&);
				void listModules  (const Cosmos::Token&, Cosmos::ArrayOfString&, int,int, Cosmos::CapContext&);
				void listPogos    (const Cosmos::Token&, Cosmos::ArrayOfString&, int,int, Cosmos::CapContext&);

			public:
				//----------------------------------------------------
				// All access is thru registered cap interface which is
				//  managed by our Factory which is only object with access.
				class Factory : public Cosmos::CapFactory {
                    ConfigDisplay::Flags _cfgFlags; // Save certain flags to modify how errors are reported
					void setCfgFlgs(const Cosmos::Token&, int flgs, Cosmos::CapContext&, bool) { _cfgFlags = (ConfigDisplay::Flags)(flgs & 0xFF80); }
					void getCfgErrs(const Cosmos::Token&, Cosmos::ArrayOfString&, int,int, Cosmos::CapContext&);
                    
                    // For access to instrument directly from instrument table.
                    void selectSlot(const Cosmos::Token&, int, Cosmos::CapContext&, bool);
                    void listSlots (const Cosmos::Token&, Cosmos::ArrayOfInt&, int,int, Cosmos::CapContext&);
                    const Cosmos::CapRoute::Node *getInst(const Cosmos::Token&, Cosmos::CapContext&, Cosmos::CapContext&);
                    
				public:
					Factory(); // Only supported as singleton, exception otherwise.
					~Factory();

					const Cosmos::CapImpl::DriverDesc &getDescription() const;
					InstrGenericCap *driverTokenHandler (Cosmos::CapContext&, Cosmos::CapImpl::CallBack*);
					Factory *factoryTokenHandler (Cosmos::CapContext&, Cosmos::CapImpl::CallBack*) { return this; }
					static const Cosmos::CapRoute::Node *stuff(Cosmos::CapContext&, Instrument&);

					void doInit(Cosmos::CapContext&);
					void doReset(Cosmos::CapContext&);

				private: // Disallow any copies.
					Factory(const Factory&);
					Factory &operator=(const Factory&);
				};

			private: // Disallow copies of any kind.
				InstrGenericCap(const InstrGenericCap&);
				InstrGenericCap &operator=(const InstrGenericCap&);
			};

			//-----------------------------------------------------------------------
			// InstrModule Cap driver.
			class InstrModuleCap : public TesterBus::Cap::InstrConfigCap {
				InstrumentModule &_iMod;
				~InstrModuleCap(); // Only deletable by baseClass destroy method.

				InstrModuleCap(InstrumentModule&, Cosmos::CapContext&, TesterBus::Cap::InstrConfigCap*);

				//----------------------------------------------------
				// select string = FpgaName.
				const Cosmos::CapRoute::Node *getFpga(const Cosmos::Token&, Cosmos::CapContext&, Cosmos::CapContext&);
				void listFpgas(const Cosmos::Token&, Cosmos::ArrayOfString&, int,int, Cosmos::CapContext&);

				// select string = EepromName.
				const Cosmos::CapRoute::Node *getEeprom(const Cosmos::Token&, Cosmos::CapContext&, Cosmos::CapContext&);
				void listEeproms  (const Cosmos::Token&, std::string&, Cosmos::CapContext&);
				void getTemp    (const Cosmos::Token&, double&, Cosmos::CapContext&);

			public:
				//----------------------------------------------------
				// All access is thru registered cap interface which is
				//  managed by our Factory which is only object with access.
				class Factory : public Cosmos::CapFactory {
				public:
					Factory(); // Only supported as singleton, exception otherwise.
					~Factory();

					const Cosmos::CapImpl::DriverDesc &getDescription() const;
					InstrModuleCap *driverTokenHandler (Cosmos::CapContext&, Cosmos::CapImpl::CallBack*);
					static const Cosmos::CapRoute::Node *stuff(Cosmos::CapContext&, InstrumentModule&);

					void doInit(Cosmos::CapContext&);
					void doReset(Cosmos::CapContext&);

				private: // Disallow any copies.
					Factory(const Factory&);
					Factory &operator=(const Factory&);
				};

			private: // Disallow copies of any kind.
				InstrModuleCap(const InstrModuleCap&);
				InstrModuleCap &operator=(const InstrModuleCap&);
			};
			//-----------------------------------------------------------------------
		}}
	}
}
