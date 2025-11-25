#pragma once

#include "MP_DSPCAPT_SegmentAccess.h"

namespace MP_DSPCAPT
{
    /////////////////////////////////////////////////////////////////////////////////
    // Class: SegmentReader
    /////////////////////////////////////////////////////////////////////////////////
    class SegmentReader: public LTXC::Cosmos::FutureData
    {
    public:
        // Class constructor
        SegmentReader(CaptureType type, uint32_t segmentNo, const CaptureInfo* captureInfo);

        // Reset
        virtual void Reset() = 0;

        // Start
        virtual void Start() = 0;

        // LoadData
        virtual void LoadData(const LoadCaptureData& loadData) = 0;

        // WaitForCapture
        virtual void WaitForCapture(BoolM& isTimeOut) const = 0;

        // Read
        virtual void Read() = 0;
        virtual void Read_RawData() = 0;

        // ReadCaptureWordCount
        virtual void ReadCaptureWordCount(UnsignedM& wordCount) const = 0;

        // UserCode
        virtual void UserCode();

        // GetCaptureType
        CaptureType GetCaptureType() const
        {
        	return type;
        }

        // GetSegmentNo
        uint32_t GetSegmentNo() const
        {
        	return segmentNo;
        }

        // GetCaptureInfo
        virtual const CaptureInfo* GetCaptureInfo() const
        {
        	return captureInfo;
        }

        // GetResultData
        virtual void SetResultData(UTL::UnsignedM1D* resultData)
        {
        	this->resultData = resultData;
        }

        // GetResultData
        virtual UTL::UnsignedM1D* GetResultData() const
        {
        	return resultData;
        }

        // Dump
        virtual void Dump() const = 0;

    protected:

        // Class destructor - This managed object only calls destructor internally.
        virtual ~SegmentReader();

        // Copy Constructor - Don't allow access.
        SegmentReader(const SegmentReader& segmentReader);

    protected:
        CaptureType          type;
        uint32_t             segmentNo;
        const CaptureInfo*   captureInfo;
        UTL::UnsignedM1D*    resultData;
        SegmentAccess*       segmentAccess;
    };


    /////////////////////////////////////////////////////////////////////////////////
    // Class: ParallelSegmentReader
    /////////////////////////////////////////////////////////////////////////////////
    class ParallelSegmentReader: public SegmentReader
    {
    public:
        // Class constructor.
        ParallelSegmentReader(uint32_t segmentNo, const CaptureInfo* captureInfo);

        // Reset
        virtual void Reset();

        // Start
        virtual void Start();

        // LoadData
        virtual void LoadData(const LoadCaptureData& loadData);

        // WaitForCapture
        virtual void WaitForCapture(BoolM& isTimeOut) const;

        // Read
        virtual void Read();
        virtual void Read_RawData();

        // ReadCaptureWordCount
        virtual void ReadCaptureWordCount(UnsignedM& wordCount) const;

        // Dump
        virtual void Dump() const;

    protected:

        // Class destructor - This managed object only calls destructor internally.
        virtual ~ParallelSegmentReader();

        // SetupSortMaps
        void SetupSortMaps();
        void SetupSortMapsFast(const SiteSet& siteSet, int bitsToShift);
        void SetupSortMaps_optimized();

    private:

        // Copy Constructor - Don't allow.
        ParallelSegmentReader(const ParallelSegmentReader& other);

    protected:
        HWSortMap hwSortMap;
        SortMapEntryVector sortMapEntryVector;
        LTXC::Cosmos::Mutex* mutexPool;
    };
}

