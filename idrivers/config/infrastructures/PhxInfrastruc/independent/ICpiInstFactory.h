#ifndef _PHOENIX_ICPI_INSTRUMENTFACTORY_H_
#define _PHOENIX_ICPI_INSTRUMENTFACTORY_H_
/*************************************************************************\    
* (c) Copyright 2012-2012 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 *  Phoenix::ICpi::InstrumentFactory template:
 *    Used for instantiation of independent CPI based Instruments.
 *    Driver name= ICpi_xxxxx
 *
 *     Individual instruments are given Id, PciDevice, and PciMap
 *       PciDevice represents the independent CPI pci device identified for this instrument.
 *       PciMap represents all the known (recongized) devices in the indepentent CPI tree.
 *        This include the CPI device (and possibly others).  The pciMap gives the instrument 
 *        the opportunity to claim other related devices if needed.
 *
 *  example Usage::
 *
 *   class XYZ {
 *       ...
 *   };
 *
 *   namespace {
 *       LTXC::Phoenix::ICpi::InstrumentFactory<XYZ> classXyzFactory("FactoryXyzName");
 *   }
 *
*/
#include "cosmlib/silo/SiloFactoryInterface.h"
#include "instrument_generic/generic/Instrument.h"

namespace LTXC {
	namespace Phoenix {
        class ClaimablePciDevice;

		namespace ICpi {

			class InstrFactoryItf : public Cosmos::SiloFactoryInterface {
				const std::string _strName; 
				std::string _installDir; // the Installation directory.
			public:
				static Cosmos::Silo &getSilo();

				InstrFactoryItf(const Cosmos::PooledString &name);
				virtual ~InstrFactoryItf();

				virtual Core::Instrument *create(const Core::InstrumentId&, ClaimablePciDevice&,
												 const std::map<int,ClaimablePciDevice*>&) =0;
				virtual void identifyUnisonIDrivers() =0;

				const std::string &name() const { return _strName; }
				const std::string &findInstallDir(); // May update _installDir if not set.

				// Helper for Phoenix Adapter usage to obtain the ICPI instrument.
				static InstrFactoryItf *findFactory(const Core::InstrumentId&, bool mustExist);

			private: // Disallowed copies of any type.
				InstrFactoryItf(const InstrFactoryItf&);
				InstrFactoryItf &operator=(const InstrFactoryItf&);
			};

			template <class T> class InstrumentFactory : public InstrFactoryItf {
			public:
				InstrumentFactory(const char *instrName): InstrFactoryItf(Cosmos::PooledString(instrName)) {}
				~InstrumentFactory() {}

				Core::Instrument *create(const Core::InstrumentId &brdId, ClaimablePciDevice &pci, 
										 const std::map<int,ClaimablePciDevice*> &pciMap) {
					return new T(brdId, pci, pciMap); 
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
}
#endif // _PHOENIX_ICPI_INSTRUMENTFACTORY_H_
