#pragma once

#include "MP_DSPCAPT_SegmentReader.h"
#include "core/testerbus/hwaccess/RegisterBus.h"
#include "include/dev/UTLDriverCommon.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "include/user/UnisonInclude.h"
#include "cosmos/cosmlib/exception/Exceptions.h"
#include "cosmos/cosmlib/time/MicroSecDelay.h"
#include "core/testerbus/resource/ResourceItem.h"
#include "include/dev/UnisonResourceManager.h"
#include "include/dev/UTLDriver.h"
#include "support_lib/mp_digital/dsp_capture_support/MP_DSPCAPT_Common.h"
#include "cosmos/cosmlib/thread_support/FutureData.h"
#include "core/testerbus/resource/ResourceManager.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "core/testerbus/manager/TesterItf.h"
#include "include/user/UnisonVars.h"
#include "include/dev/UTLDelayManager.h"
#include "core/testerbus/resource/Resource.h"
#include "include/dev/PinSupport.h"

using namespace UTL;
using namespace MP_DSPCAPT;

namespace MP_DSPCAPT
{
    typedef LTXC::Cosmos::ManagedObjectMap<uint32_t, SegmentReader> SegmentReaderMap;

    /////////////////////////////////////////////////////////////////////////////////////////
    // Class: CaptureReader
    /////////////////////////////////////////////////////////////////////////////////////////
    class CaptureReader
    {
    public:

        // Class constructor
        CaptureReader(const CaptureInfo& captureInfo);

        // Class destructor
        virtual ~CaptureReader();

        // Reset
        virtual void Reset() = 0;

        // Start
        virtual void Start() = 0;

        // Load
        virtual bool LoadData(uint32_t segmentNo, const LoadCaptureData& loadData) = 0;

        // WaitForCapture
        virtual void WaitForCapture(BoolM& isTimeOut) const = 0;

        // Read
        virtual void Read(UnsignedM1D& resultData) = 0;

        // ReadCaptureWordCount
        virtual void ReadCaptureWordCount(UnsignedM& wordCount) const = 0;

        // SetName
        void SetName(const StringS& name)
        {
        	this->name = name;
        }

        // GetName
        const StringS& GetName() const
        {
        	return name;
        }

        // GetCaptureInfo
        const CaptureInfo& GetCaptureInfo() const
        {
        	return captureInfo;
        }

        // SetForceSerial
        void SetForceSerial(const bool forceSerial)
        {
        	this->forceSerial = forceSerial;
        }

        // GetForceSerial
        bool GetForceSerial() const
        {
        	return forceSerial;
        }

        // Dump
        virtual void Dump() const = 0;

        void incRefCount() { ++refCount; }

        void destroy() { if (--refCount <=0) delete this; }

    protected:
        SegmentReaderMap segmentReaderMap;
        StringS name;
        CaptureInfo captureInfo;
        bool  fail;
        bool  forceSerial;
        int refCount;
    };


    /////////////////////////////////////////////////////////////////////////////////////////
    // Class: ParallelCaptureReader
    /////////////////////////////////////////////////////////////////////////////////////////
    class ParallelCaptureReader: public CaptureReader
    {
    public:
        // Class constructor
        ParallelCaptureReader(const CaptureInfo& captureInfo);

        // Class destructor
        virtual ~ParallelCaptureReader();

        // Reset
        virtual void Reset();

        // Start
        virtual void Start();

        // Load
        virtual bool LoadData(uint32_t segmentNo, const LoadCaptureData& loadData);

        // WaitForCapture
        virtual void WaitForCapture(BoolM& isTimeout) const;

        // Read
        virtual void Read(UnsignedM1D& resultData);

        // ReadCaptureWordCount
        virtual void ReadCaptureWordCount(UnsignedM& wordCount) const;

        // Dump
        virtual void Dump() const;
    };
}

