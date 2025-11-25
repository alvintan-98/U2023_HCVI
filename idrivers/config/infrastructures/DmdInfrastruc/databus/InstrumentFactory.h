#pragma once
/*************************************************************************\    
* (c) Copyright 2009-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 *  Diamond::InstrumentFactory template:
 *    Diamond::InstrFactoryItf for Instruments.
 *
 *  example Usage::
 *
 *   class XYZ {
 *       ...
 *   };
 *
 *   namespace {
 *       LTXC::Diamond::InstrumentFactory<XYZ> classXyzFactory("FactoryXyzName");
 *   }
 *
*/
#include "cosmlib/silo/SiloFactoryInterface.h"
#include "instrument_generic/generic/Instrument.h"
#include "instrument_generic/pci/PciDevice.h"

namespace LTXC {
	namespace Diamond {

		class InstrFactoryItf : public Cosmos::SiloFactoryInterface {
			const std::string _strName; 
			std::string _installDir; // the Installation directory.
		public:
			static Cosmos::PooledString configAreaName();
			static Cosmos::Silo &getSilo();

			InstrFactoryItf(const Cosmos::PooledString&);
			virtual ~InstrFactoryItf();

			virtual Core::Instrument *create(const Core::InstrumentId&, Core::PciDevice&) =0;
			virtual void identifyUnisonIDrivers() =0;

#if 0
			void loadIDriver(const std::string&); // Loads 1 IDriver for the instrument.
#endif
			const std::string &name() const { return _strName; }
			const std::string &findInstallDir(); // Updates _installDir if not set.

			//---------------------------------------------------------------------------
			// Helper for Phoenix Adapter usage to obtain the Diamond instrument.
			static InstrFactoryItf *findFactory(const Core::InstrumentId&, bool mustExist);
			//----------------------------------------------------------

		private: // Disallowed copies of any type.
			InstrFactoryItf(const InstrFactoryItf&);
			InstrFactoryItf &operator=(const InstrFactoryItf&);
		};

		template <class T> class InstrumentFactory : public InstrFactoryItf {
		public:
			InstrumentFactory(const char *instrName): InstrFactoryItf(Cosmos::PooledString(instrName)) {}
			~InstrumentFactory() {}

			Core::Instrument *create(const Core::InstrumentId &brdId, Core::PciDevice &pci) {
				return new T(brdId, pci); 
			}

			void identifyUnisonIDrivers() {
				T::identifyUnisonIDrivers(); // Instrument must provide a static identifyUnisonIDrivers method.
			}

		private: // Disallowed copies of any type.
			InstrumentFactory(const InstrumentFactory&);
			InstrumentFactory &operator=(const InstrumentFactory&);
		};
	}
}
