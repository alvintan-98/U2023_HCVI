#pragma once
/*************************************************************************\
* (c) Copyright 2018 Ltx-Credence Inc, unpublished work.                  *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
/** @file
    @brief BusTypeControllerFactory
    @ingroup ExternalBus */

#include "cosmlib/silo/Silo.h"
#include <string>
namespace LTXC {
    namespace ExtItf {
        class BusTypeController;
        /** Interface BusTypeController plugins must implement to be loaded by the ExternalBusInterface */
        class BusTypeControllerFactoryItf : public Cosmos::SiloFactoryInterface {
            /** Name of BusTypeController (for registration/identification with the ExternalBusInterface. */
            const std::string _strName;
            /** Same as _strName just stored as a PooledString. */
            const Cosmos::PooledString &_pooledStr;
        public:
            /** Interface derived from SiloFactoryInterface for loading
                BusTypeController plugins dynamically. */
            BusTypeControllerFactoryItf(const Cosmos::PooledString& siloName)
                                       : SiloFactoryInterface(siloName, getSilo())
                                       , _strName(siloName.cString())
                                       , _pooledStr(siloName)
                                       {}
            virtual ~BusTypeControllerFactoryItf() {}

            /** BusTypeController specific factory silo. */
            static Cosmos::Silo &getSilo();

            /** Name for debug purposes. */
            const std::string &name() const { return _strName; }
            /** Must be implemented for a SiloFactoryInterface. */
            const std::string &findInstallDir();

            /** Must implement create in derived classes. */
            virtual BusTypeController *create() = 0;

        private:
            /** Cannot be copy-constructed. */
            BusTypeControllerFactoryItf(const BusTypeControllerFactoryItf&) = delete;
            /** Has no assignment operator. */
            BusTypeControllerFactoryItf &operator=(const BusTypeControllerFactoryItf&) = delete;
        };
        /** All BusTypeController drivers must be derived from BusTypeControllerFactory. */
        template <class T> class BusTypeControllerFactory : public BusTypeControllerFactoryItf {
        public:
            /** Instantiation of the BusTypeControllerFactoryItf. */
            BusTypeControllerFactory(const char *instrName): BusTypeControllerFactoryItf(Cosmos::PooledString(instrName)) {}
            virtual ~BusTypeControllerFactory() {}
            /** Creates a BusTypeController for the interface type managed by T. */
            T *create()
                { return new T(); }

        private:
            /** BusTypeControllerFactory cannot be copy-constructed. */
            BusTypeControllerFactory(const BusTypeControllerFactory&) = delete;
            /** BusTypeControllerFactory has no assignment operator. */
            BusTypeControllerFactory &operator=(const BusTypeControllerFactory&) = delete;
        };
    }
}
