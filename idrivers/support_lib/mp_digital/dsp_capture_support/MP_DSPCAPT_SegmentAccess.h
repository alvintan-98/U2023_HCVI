#pragma once

#include "MP_DSPCAPT_Common.h"


namespace MP_DSPCAPT
{
    enum SegmentAccessType
    {
        HARDWARE,
        SIMULATOR
    };

    /////////////////////////////////////////////////////////////////////////////////
    //  SegmentAccess Abstract Class
    /////////////////////////////////////////////////////////////////////////////////
    class SegmentAccess
    {
    public:
        SegmentAccess(uint32_t segmentNo, SegmentAccessType type);
        virtual ~SegmentAccess();

        // Reset Capture Memory in the default state for the segment.
        virtual void Reset() = 0;

        // Setup to capture data for the segment.
        virtual void Start(size_t numWords) = 0;

        // Reset HW Sort Map for the segment.
        virtual void ResetMap() = 0;

        // Load default HWSortMap for the segment.
        virtual void LoadDefaultMap() = 0;

        // Load HWSortMap for the segment.
        virtual void LoadMap(const HWSortMap& hwSortMap) = 0;
 
        // Load raw data to capture memory for the segment (for simulation)
        virtual void LoadData(const LoadCaptureData& loadData) = 0;

        // Wait for Capture to finish
        virtual bool WaitForCapture() const = 0;        

        // Read capture memory (Optimized) for the Waveform on a given segment.
        virtual void Read_optimized(unsigned int* dataPtr, unsigned int numUserWords, unsigned int sizePerUserWord) const  = 0;

        // Read capture memory for the Waveform on a given segment.
        virtual void Read(CaptureCache& cache) const = 0;

        // Read capture memory (raw data) for the Waveform on a given segment.
        virtual void ReadRawData(CaptureCache& cache) const = 0;

        // Get capture word count for the segment.
        virtual size_t ReadCaptureWordCount() const = 0;

        // Get segmentNo.
        virtual uint32_t GetSegmentNo() const;

        // Dump the contents of the object
        virtual void Dump() const = 0;

    public:
        static const size_t channelsPerSegment;
        static const size_t numReadsPerVector;

    protected:
        SegmentAccessType type;
        uint32_t segmentNo;
    };

    /////////////////////////////////////////////////////////////////////////////////
    // Class HWSegmentAccess
    /////////////////////////////////////////////////////////////////////////////////
    class HWSegmentAccess: public SegmentAccess
    {
    public:
        HWSegmentAccess(uint32_t segmentNo);
        virtual ~HWSegmentAccess();

        // Reset
        virtual void Reset();

        // Start
        virtual void Start(size_t numWords);

        // Reset
        virtual void ResetMap();

        // Load
        virtual void LoadDefaultMap();

        // Load
        virtual void LoadMap(const HWSortMap& hwSortMap);
 
        // Load
        virtual void LoadData(const LoadCaptureData& loadData);

        // Wait
        virtual bool WaitForCapture() const;

        // Read (optimized)
        virtual void Read_optimized(unsigned int* dataPtr, unsigned int numUserWords, unsigned int sizePerUserWord) const;

        // Read
        virtual void Read(CaptureCache& cache) const;

        // Read (raw data)
        virtual void ReadRawData(CaptureCache& cache) const;

        // ReadCaptureWordCount
        virtual size_t ReadCaptureWordCount() const;

        // Dump the contents of the object
        virtual void Dump() const;
    };

    class SimSegmentAccess: public SegmentAccess
    {
    public:
        SimSegmentAccess(uint32_t segmentNo);
        ~SimSegmentAccess();

        // Reset
        virtual void Reset();

        // Start
        virtual void Start(size_t numWords);

        // Reset
        virtual void ResetMap();

        // Load
        virtual void LoadDefaultMap();

        // Load
        virtual void LoadMap(const HWSortMap& hwSortMap);
  
        // Load
        virtual void LoadData(const LoadCaptureData& loadData);

        // Wait
        virtual bool WaitForCapture() const;

        // Read (optimized)
        virtual void Read_optimized(unsigned int* dataPtr, unsigned int numUserWords, unsigned int sizePerUserWord) const;

        // Read
        virtual void Read(CaptureCache& cache) const;

        // Read (raw data)
        virtual void ReadRawData(CaptureCache& cache) const;

        // ReadCaptureWordCount
        virtual size_t ReadCaptureWordCount() const;

        // Dump the contents of the object
        virtual void Dump() const;

    private:
        HWSegmentAccess hwSegmentAccess;
        HWSortMap hwSortMap;
        LoadCaptureData loadData;
        size_t numWords;
        size_t sizePerWord;
        double dmaReadRate;
        bool simulateDelays;
    };

    /////////////////////////////////////////////////////////////////////////////////
    typedef std::map<uint32_t, SegmentAccess*> SegmentAccessMap;

    /////////////////////////////////////////////////////////////////////////////////
    // MP_DSPCAPT::SegmentAccessMgr
    //
    // A singleton class that keeps track of the MP_DSPCAPT::SegmentAccess objects for
    // the MP_DC_XXX Type Drivers.
    /////////////////////////////////////////////////////////////////////////////////
    class SegmentAccessMgr: public SegmentAccessMap
    {
    public:
        // GetInstance
        static SegmentAccessMgr* GetInstance(SegmentAccessType type = HARDWARE);

        // Get the SegmentAccess object for the specified segment. Create it if it does
        // not exist.
        SegmentAccess* GetSegmentAccess(uint32_t segmentNo);

        // Get the SegmentAccess type to be used by this container
        SegmentAccessType GetSegmentAccessType() const
        {
            return type;
        }

        // Erase
        void Erase(uint32_t segmentNo);

        // Clear
        void Clear();

        // Find
        SegmentAccess* Find(uint32_t segmentNo);

    protected:
        SegmentAccessMgr(SegmentAccessType type = HARDWARE);
        SegmentAccessMgr(const SegmentAccessMgr&);
        SegmentAccessMgr& operator =(const SegmentAccessMgr&);
        ~SegmentAccessMgr();

    private:
        static SegmentAccessMgr* instance;
        SegmentAccessType type;
    };
}
