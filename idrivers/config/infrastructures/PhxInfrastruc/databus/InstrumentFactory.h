#pragma once
#ifndef _PHOENIX_INSTRUMENTFACTORY_H_
#define _PHOENIX_INSTRUMENTFACTORY_H_
/*************************************************************************\    
* (c) Copyright 2009-2017 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 *  Phoenix::InstrumentFactory template:
 *    Phoenix::InstrFactoryItf for Instruments.
 *
 *  NOTE: Phoenix::LoadBoardFactory is defined as part of 
 *         the Loadboard interface in: ../../loadboard/LoadBoard.h
 * 
 *  example Usage::
 *
 *   class XYZ {
 *       ...
 *   };
 *
 *   namespace {
 *       LTXC::Phoenix::InstrumentFactory<XYZ> classXyzFactory("FactoryXyzName");
 *   }
 *
*/
#include "cosmlib/silo/SiloFactoryInterface.h"
#include "instrument_generic/generic/Instrument.h"
#include "InstrumentPciFabric.h"

namespace LTXC
{
	namespace Phoenix {

		//-------------------------------------------------------------------
		class InstrFactoryItf : public Cosmos::SiloFactoryInterface {
			const std::string _strName; 
			std::string _installDir; // the Installation directory.
		public:
			InstrFactoryItf(const Cosmos::PooledString&);
			virtual ~InstrFactoryItf();

			static Cosmos::Silo &getSilo();

			virtual Core::Instrument *create(const Core::InstrumentId&, InstrumentPciFabric&) =0;
			virtual void identifyUnisonIDrivers() =0;

			const std::string &name() const { return _strName; }
			const std::string &findInstallDir(); // Updates _installDir if not set.

		private: //< Disallowed copies of any type.
			InstrFactoryItf(InstrFactoryItf const &) = delete;
			InstrFactoryItf &operator=(InstrFactoryItf const &) = delete;
		};

		//-------------------------------------------------------------------
		template <class T> class InstrumentFactory : public InstrFactoryItf {
			InstrumentPciFabric::InterfaceType _itfType;
		public:
			InstrumentFactory(const char *instrName, InstrumentPciFabric::InterfaceType t=InstrumentPciFabric::NativeCPI):
			    InstrFactoryItf(Cosmos::PooledString(instrName)), _itfType(t) {}
			~InstrumentFactory() {}

			Core::Instrument *create(const Core::InstrumentId &brdId, InstrumentPciFabric &fabric) {
				fabric.establishInterfaceType(_itfType);
				return new T(brdId, fabric); }

			void identifyUnisonIDrivers() {
				T::identifyUnisonIDrivers(); // Instrument must provide a static identifyUnisonIDrivers method.
			}

		private: //< Disallowed copies of any type.
			InstrumentFactory(const InstrumentFactory&);
			InstrumentFactory &operator=(const InstrumentFactory&);
		};
		//-----------------------------------------------------------------------------
	}
}

#endif // _PHOENIX_INSTRUMENTFACTORY_H_
