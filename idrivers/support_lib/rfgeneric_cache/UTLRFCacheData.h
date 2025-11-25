#pragma once
/*************************************************************************\
* (c) Copyright 2022-2022, Cohu Corporation                               *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                All Rights Reserved. *
\*************************************************************************/
#include "support_lib/cache_data/CacheData.h"
#include "include/dev/UTLDriver.h"

namespace UTL 
{
    namespace IDriver {

        class RfSourceCacheData : public CacheData { // A Cosmos::ManagedObject
        protected:
            virtual ~RfSourceCacheData(); // Only deletable via destroy method.
        public:
            RfSourceCacheData();

            static const LTXC::Cosmos::KeyNameToken &getLookupKey();
            static UTL_DRIVER *getGenericDriver();

            virtual void display(std::ostream&, bool fullDetails=true, const std::string &offs="") const;

            void validate(UTL::TestContext&);
            void setup(UTL::TestContext&);
            const PinML &getPins() { return Pins; }

            PinML    Pins;
            FloatM1D Level1;
            FloatM1D Frequency1;
            FloatM1D Level2;
            FloatM1D Frequency2;
            RFPerformanceS Performance;
            //RFSrcPathS Path;
            FloatS     MaxLevel;
            void markUpdated(); // Mark data as updated.

            RfSourceCacheData(const RfSourceCacheData&) = delete; // No Copies.
            RfSourceCacheData &operator=(const RfSourceCacheData&) = delete; // No assignment.
        };

        class RfMeasureCacheData : public CacheData { // A Cosmos::ManagedObject
        protected:
            virtual ~RfMeasureCacheData(); // Only deletable via destroy method.
        public:
            RfMeasureCacheData();
            
            static const LTXC::Cosmos::KeyNameToken &getLookupKey();
            static UTL_DRIVER *getGenericDriver();

            virtual void display(std::ostream&, bool fullDetails=true, const std::string &offs="") const;

            void validate(UTL::TestContext&);
            void setup(UTL::TestContext&);
            const PinML &getPins() { return Pins; }

            PinML    Pins;
            RFMeasureModeS   Mode;
            const FloatM1D   Level;
            const FloatM1D   Frequency;
            const UnsignedS  Harmonic;
            const FloatM1D   ResolutionBandwidth;
            const UnsignedS  Averages;
            const RFAverageModeS AverageMode;
            const RFSyncModeS    SyncMode;
            const BoolS      SyncDDC;
            const BoolS      UTPSync;
            void markUpdated(); // Mark data as updated.

            RfMeasureCacheData(const RfMeasureCacheData&) = delete; // No Copies.
            RfMeasureCacheData &operator=(const RfMeasureCacheData&) = delete; // No assignment.
        };
    }

    enum UTL_RF_SETUP_CACHEDATA_TASK_ENUM
    {
        UTL_RF_SETUP_CACHEDATA_SOURCE_TASK,
        UTL_RF_SETUP_CACHEDATA_MEASURE_TASK
    };        

    struct UTL_RF_SETUP_CACHEDATA_STRUCT : public UTL_GENERIC_STRUCT
    {
        const UTL_RF_SETUP_CACHEDATA_TASK_ENUM   task;
        IDriver::CacheDataPtr                    cachePtr;
        TestContext                             &testContext;

        UTL_RF_SETUP_CACHEDATA_STRUCT(const UTL_RF_SETUP_CACHEDATA_TASK_ENUM Task, IDriver::CacheDataPtr ptr, TestContext &tcxt)
            : task(Task), cachePtr(ptr), testContext(tcxt)
        {
        }
    };
}
