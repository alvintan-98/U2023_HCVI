#pragma once
/*************************************************************************\    
 * (c) Copyright 2011-2013 Ltx-Credence Inc, unpublished work.             *
 *   This computer program includes Confidential, Proprietary Information  *
 *   and is a trade secret of Credence.  All use, disclosure, and/or       *
 *   reproduction is prohibited unless authorized in writing by an officer *
 *   of Ltx-Credence.  All Rights Reserved.                                *
 \*************************************************************************/
/*! @file
 *
 *  ExtPxi::InstrumentFactory template:
 *    Used for instantiation of external Pxi Instruments, that need to be
 *    identified in the InstrumentTable and have associated property Drivers.
 *     R&S RF instruments
 *     GPIB Instruments
 *     USB  Instruments
 *
 *  example Usage::
 *
 *   class XYZ {
 *       ...
 *   };
 *
 *   namespace {
 *       LTXC::ExtPxi::InstrumentFactory<XYZ> classXyzFactory("FactoryXyzName");
 *   }
 *
 */
#include "cosmlib/silo/SiloFactoryInterface.h"
#include "instrument_generic/generic/Instrument.h"

namespace LTXC
{
    namespace PxiRack
    {

        class InstrFactoryItf: public Cosmos::SiloFactoryInterface
        {
            const std::string _strName;
            std::string _installDir;  // the Installation directory.
        public:
            static Cosmos::Silo &getSilo();

            InstrFactoryItf(const Cosmos::PooledString &name);
            virtual ~InstrFactoryItf();

            virtual Core::Instrument *create(const Core::InstrumentId&) =0;
            virtual void identifyUnisonIDrivers() =0;

            const std::string &name() const
            {
                return _strName;
            }
            const std::string &findInstallDir();  // May update _installDir if not set.

        private:
            // Disallowed copies of any type.
            InstrFactoryItf(const InstrFactoryItf&);
            InstrFactoryItf &operator=(const InstrFactoryItf&);
        };

        template<class T> class InstrumentFactory: public InstrFactoryItf
        {
        public:
            InstrumentFactory(const char *instrName) :
                    InstrFactoryItf(Cosmos::PooledString(instrName))
            {
            }
            ~InstrumentFactory()
            {
            }

            Core::Instrument *create(const Core::InstrumentId &brdId)
                        {
                            return new T(brdId);
                        }

            void identifyUnisonIDrivers()
            {
                T::identifyUnisonIDrivers();  // Instrument must provide a static identifyUnisonIDrivers method.
            }

        private:
            // Disallowed copies of any type.
            InstrumentFactory(const InstrumentFactory&);
            InstrumentFactory &operator=(const InstrumentFactory&);
        };
    }
}
