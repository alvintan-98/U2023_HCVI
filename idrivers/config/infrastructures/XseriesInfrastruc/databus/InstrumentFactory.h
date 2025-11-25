#ifndef _XSERIES_INSTRUMENTFACTORY_H_
#define _XSERIES_INSTRUMENTFACTORY_H_
/*************************************************************************\    
* (c) Copyright 2009-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
// Copied from /vobs/idrivers/config/dmd_system/databus/InstrumentFactory.h@@/main/UOP_integration/5
//   gvimdiff /vobs/idrivers/config/dmd_system/databus/InstrumentFactory.h InstrumentFactory.h

/*! @file
 *
 *  Xseries::InstrumentFactory template:
 *    Xseries::InstrFactoryItf for Instruments.
 *
 *  example Usage::
 *
 *   class XYZ {
 *       ...
 *   };
 *
 *   namespace {
 *       LTXC::Xseries::InstrumentFactory<XYZ> classXyzFactory("FactoryXyzName");
 *   }
 *
*/
#include "cosmlib/silo/SiloFactoryInterface.h"
#include "instrument_generic/generic/Instrument.h"

namespace LTXC {
	namespace Xseries {

		class InstrFactoryItf : public Cosmos::SiloFactoryInterface {
			const std::string _strName; 
			std::string _installDir; // the Installation directory.
		public:
			static Cosmos::PooledString configAreaName();
			static Cosmos::Silo &getSilo();

			InstrFactoryItf(const Cosmos::PooledString &name);
			virtual ~InstrFactoryItf();

			virtual Core::Instrument *create(const Core::InstrumentId&, Core::RegisterBus&, Core::RegisterBus* =0 ) =0;
			virtual void identifyUnisonIDrivers() =0;

			const std::string &name() const { return _strName; }
			const std::string &findInstallDir(); // May update _installDir if not set.

			//---------------------------------------------------------------------------
			// Helper for Phoenix Adapter usage to obtain the X-Series instrument.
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

			Core::Instrument *create(const Core::InstrumentId &brdId, Core::RegisterBus &bigBus, Core::RegisterBus *hugeBus) {
				return new T(brdId, bigBus, hugeBus); 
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
#endif // _XSERIES_INSTRUMENTFACTORY_H_
