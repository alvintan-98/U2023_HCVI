#pragma once
/*************************************************************************\
* (c) Copyright 2022-2022, Cohu Corporation                               *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                All Rights Reserved. *
\*************************************************************************/
#include "testerbus/hwstate/HwDesiredState.h"
#include "cosmlib/managed_object/ManagedObjectContainers.h"
// IDriver::CacheData : Contains the User test-setup desired state for a section of the system.
//  CacheData must be subclassed by the GenericIDriver for each area it supports.
//   CacheData is process in the validate / setup methods by the registered IDrivers.


namespace UTL 
{
    class PinML;
    class TestContext;

    namespace IDriver {
        class HwState;
        typedef std::vector<HwState*> HwStateVector;

        class CacheData : public LTXC::Core::TesterBus::HwDesiredState { // A Cosmos::ManagedObject
            HwStateVector _hwStateTable;

        protected:
            virtual ~CacheData(); // Only deletable via destroy method.
            CacheData(const LTXC::Cosmos::KeyNameToken&);

        public:
            // *************************************************
            // ***** Required method for all CacheData subClasses:
            //  Should be implemented as a static method at the subclass level.
            // static UTL_DRIVER *getGenericDriver() = 0;
            // *************************************************

            void clearHwStateTable();
            void appendHwState(HwState*);

            const HwStateVector getHwStateTable() { return _hwStateTable; }

            // All implementations must provide validate / setup methods.
            virtual void validate(UTL::TestContext&) = 0; // All implementations must provide validation method.
            virtual void setup(UTL::TestContext&) = 0;    // All implementations must provide setup method.
            // All implementations must provide the Pins that are associated with this cache.
            //  This PinML will direct what pins are to be processed in the validate / setup methods.
            //  For PinLess caches / GenericAreas, the pinML can be UTL_VOID.
            virtual const PinML &getPins() = 0;

            CacheData(const CacheData&) = delete; // No Copies.
            CacheData &operator=(const CacheData&) = delete; // No assignment.
        };
        typedef LTXC::Cosmos::ManagedObjectPointer<CacheData> CacheDataPtr;
    }
}
