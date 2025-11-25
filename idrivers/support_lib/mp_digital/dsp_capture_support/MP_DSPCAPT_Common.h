#pragma once

#include <vector>
#include <string>
#include <map>
#include <set>

#include <UnisonDriver.h>
#include <dev/UTLDigitalSupport.h>

#undef DSPCAPT_DEBUG
#define DSPCAPT_DEBUG 1

namespace MP_DSPCAPT
{

    /////////////////////////////////////////////////////////////////////////////////
    typedef std::vector<StringS> StringSVector;

    typedef enum tagCaptureType {
        PARALLEL
    } CaptureType;

    /////////////////////////////////////////////////////////////////////////////////
    // Class: ChannelDescriptor
    /////////////////////////////////////////////////////////////////////////////////
    struct ChannelDescriptor
    {
    public:
        // constructor
        ChannelDescriptor();

        // copy constructor
        ChannelDescriptor(const ChannelDescriptor& other);

        // assignment operator
        ChannelDescriptor& operator=(const ChannelDescriptor& other)
        {
            if (this != &other)
            {
                siteNo = other.siteNo;
                pinIndexNo = other.pinIndexNo;
                segmentNo = other.segmentNo;
                memChannelNo = other.memChannelNo;
                wordIndex = other.wordIndex;
                bitIndex = other.bitIndex;
            }
            return *this;
        }

        // equal operator
        bool operator==(const ChannelDescriptor& other) const
        {
            return ((siteNo == other.siteNo) && (pinIndexNo == other.pinIndexNo) && (segmentNo == other.segmentNo) && (memChannelNo == other.memChannelNo) && wordIndex == other.wordIndex && bitIndex == other.bitIndex);
        }

        // Dump contents
        void Dump() const;

    public:
        UTL::SITE  siteNo;
        uint32_t   pinIndexNo;
        uint32_t   segmentNo;
        uint32_t   memChannelNo;
        int        wordIndex;
        int        bitIndex;
    };

    /////////////////////////////////////////////////////////////////////////////////////////
    typedef std::vector<ChannelDescriptor> ChannelDescriptorVector;
    typedef std::set<UTL::SITE> SiteSet;
    typedef std::set<uint32_t> SegmentSet;
    typedef std::map<uint32_t, SiteSet> SegmentToSiteSetMap;
    typedef std::map<uint32_t, int> SegmentToNumChannelsMap;

    /////////////////////////////////////////////////////////////////////////////////////////
    // Class: CaptureInfo
    /////////////////////////////////////////////////////////////////////////////////////////
    class CaptureInfo
    {
    public:
        // constructor
        CaptureInfo(CaptureType type, size_t numWords);

        // destructor
        ~CaptureInfo();

        // copy constructor
        CaptureInfo(const CaptureInfo& other);

        // assigment operator
        CaptureInfo& operator=(const CaptureInfo& other);

        // equal operator
        bool operator==(const CaptureInfo& other) const;

        // set Capture Pins
        void SetPins(const PinML& Pins)
        {
            pins = Pins;
        }

        // get Capture Pins
        const PinML& GetPins() const
        {
            return pins;
        }

        //  set type of data to be captured (e.g., PARALEL).
        void SetType(CaptureType type)
        {
            this->type =type;
        }

        //  get type of data to be captured (e.g., PARALEL).
        CaptureType GetType() const
        {
            return type;
        }

        // set number of words to be captured
        void SetNumWords(size_t numWords)
        {
            this->numWords = numWords;
        }

        // get number of words to be captured
        size_t GetNumWords() const
        {
            return numWords;
        }

        // get Number of pins per site
        size_t GetNumPins() const
        {
            if (siteSet.size() == 0)
                return siteSet.size();

            return (channelDescriptorVector.size() / siteSet.size());
        }

        // get number of sites. This can be either the total number of sites
        // or the number of sites per segment depending on the context.
        size_t GetNumSites() const
        {
            return siteSet.size();
        }

        // get number of segments involved. This can be either the total number of sites
        // or the number of sites per segment depending on the context.
        size_t GetNumSegments() const
        {
            return segmentSet.size();
        }

        // set Channel Descriptor Map.
        void SetChannelDescriptorVector(const ChannelDescriptorVector& channelDescriptorVector)
        {
            this->channelDescriptorVector = channelDescriptorVector;
        }

        // get Channel Descriptor Map.
        const ChannelDescriptorVector& GetChannelDescriptorVector() const
        {
            return channelDescriptorVector;
        }

        // set Site Set
        void SetSiteSet(const SiteSet& siteSet)
        {
            this->siteSet = siteSet;
        }

        // get Site Set
        const SiteSet& GetSiteSet() const
        {
            return siteSet;
        }

        // set Segment Set
        void SetSegmentSet(const SegmentSet& segmentSet)
        {
            this->segmentSet = segmentSet;
        }

        // get SegmentSet
        const SegmentSet& GetSegmentSet() const
        {
            return segmentSet;
        }

        // set Segment to SiteSet Map
        void SetSegmentToSiteSetMap(const SegmentToSiteSetMap& segmentToSiteSetMap)
        {
            this->segmentToSiteSetMap = segmentToSiteSetMap;
        }

        // get Segment to SiteSet Map
        const SegmentToSiteSetMap& GetSegmentToSiteSetMap() const
        {
            return segmentToSiteSetMap;
        }

        // get SiteSet for a given Segment
        const SiteSet& GetSegmentToSiteSet(const uint32_t segmentNo) const;

        // set Segment to NumberOfChannels(in use) Map
        void SetSegmentToNumChannelsMap(const SegmentToNumChannelsMap& segmentToNumChannelsMap)
        {
            this->segmentToNumChannelsMap = segmentToNumChannelsMap;
        }

        // get Segment to NumberOfChannels(in use) Map
        const SegmentToNumChannelsMap& GetSegmentToNumChannelsMap() const
        {
            return segmentToNumChannelsMap;
        }

        // get Number of Channels in use for a given Segment
        int GetSegmentToNumChannels(const uint32_t segmentNo) const;

        // Dump contents
        void Dump() const;

    private:
        CaptureType type;
        PinML pins;
        size_t numWords;

        ChannelDescriptorVector channelDescriptorVector;
        SegmentSet segmentSet;
        SiteSet siteSet;
        SegmentToSiteSetMap segmentToSiteSetMap;
        SegmentToNumChannelsMap segmentToNumChannelsMap;
    };

    /////////////////////////////////////////////////////////////////////////////////
    typedef std::vector<uint32_t> UintVector;

    /////////////////////////////////////////////////////////////////////////////////
    // Class: LoadCaptureData
    /////////////////////////////////////////////////////////////////////////////////
    class LoadCaptureData: public UintVector
    {
    public:
        // constructor
        LoadCaptureData(size_t numWords = 0);

        // copy constructor
        LoadCaptureData(const LoadCaptureData& other);

        // assignment operator
        LoadCaptureData& operator=(const LoadCaptureData& other)
        {
            if (this != &other)
            {
                UintVector::operator=(other);
                numWords = other.numWords;
            }

            return *this;
        }

        // equals operator
        bool operator==(const LoadCaptureData& other) const
        {
            for (size_t ii = 0; ii < size(); ii++)
            {
                if ((*this)[ii] != other[ii])
                    return false;
            }
            return (numWords == other.numWords);
        }

        // resize storage area for load data
        void Resize(size_t numWords);

        // Get number of words in load data
        size_t GetNumWords() const
        {
            return numWords;
        }

        // Dump contents
        void Dump() const;

    protected:
         size_t numWords;
    };

    /////////////////////////////////////////////////////////////////////////////////
    // Class: HWSortMap
    /////////////////////////////////////////////////////////////////////////////////
    class HWSortMap: public LTXC::Cosmos::ArrayOfInt
    {
    public:
        // constructor
        HWSortMap();

        // copy constructor
        HWSortMap(const HWSortMap& other);

        // assignment operator
        HWSortMap& operator=(const HWSortMap& other)
        {
            if (this != &other)
            {
                LTXC::Cosmos::ArrayOfInt::operator=(other);
            }
            return *this;
        }

        // equals operator
        bool operator==(const HWSortMap& other) const
        {
            for (size_t ii = 1; ii < size(); ii++)
            {
                if ((*this)[ii] != other[ii])
                    return false;
            }

            return true;
        }

        // Dump contents
        void Dump() const;
    };

    /////////////////////////////////////////////////////////////////////////////////
    // Class: SortMapEntry
    /////////////////////////////////////////////////////////////////////////////////
    struct SortMapEntry
    {
        UTL::SITE siteNo;
        uint32_t destWordIdx;
        uint32_t srcWordIdx;
        uint32_t mask;
        uint32_t leftShift;
        uint32_t rightShift;

    };

    typedef std::vector<SortMapEntry*> SortMapEntryVector;

    /////////////////////////////////////////////////////////////////////////////////
    // Class: CaptureCache
    /////////////////////////////////////////////////////////////////////////////////
    class CaptureCache: public LTXC::Cosmos::ArrayOfInt
    {
    public:
        // constructor
        CaptureCache(size_t WordSize = 0, size_t numPins = 0);

        // copy constructor
        CaptureCache(const CaptureCache& other);

        // assigment operator
        CaptureCache& operator=(const CaptureCache& other)
        {
            if (this != &other)
            {
                LTXC::Cosmos::ArrayOfInt::operator=(other);
                numWords = other.numWords;
                numPins = other.numPins;
                sizePerWord = other.sizePerWord;
            }
            return *this;
        }

        // equal operator
        bool operator==(const CaptureCache& other) const
        {
            for (size_t ii = 0; ii < size(); ii++)
            {
                if ((*this)[ii] != other[ii])
                    return false;
            }

            return ((numWords == other.numWords) && (numPins == other.numPins) && (sizePerWord == other.sizePerWord));
        }

        // resize captureCache to numWord x numPins
        void Resize(size_t numWords, size_t numPins);

        // get number of words in captureCache
        size_t GetNumWords() const
        {
            return numWords;
        }

        // get number of pin per word in captureCache
        size_t GetNumPins() const
        {
            return numPins;
        }

        // Dump contents
        void Dump() const;

    protected:
         size_t numWords;
         size_t numPins;
         size_t sizePerWord;
    };

    /////////////////////////////////////////////////////////////////////////////////
    // Class: MutexPool
    /////////////////////////////////////////////////////////////////////////////////
    namespace MutexPool
    {
        // Get the instance of the MutexPool for this section.
        LTXC::Cosmos::Mutex* GetInstance();
        const size_t mutex_pool_size = 16;
    };

    /////////////////////////////////////////////////////////////////////////////////
    // Core RegisterBus Hooks
    /////////////////////////////////////////////////////////////////////////////////
    LTXC::Core::RegisterBus* FindRegisterBus(uint32_t segmentNo);
    uint32_t GetSegmentNo(const LTXC::Core::RegisterBus* registerBus);

    /////////////////////////////////////////////////////////////////////////////
    // DEBUG SUPPORT
    /////////////////////////////////////////////////////////////////////////////
#ifdef DSPCAPT_DEBUG

#define tr(x) printf("<%s : %d>\n",  __FUNCTION__ ,x);

    /////////////////////////////////////////////////////////////////////////////
    struct StopWatch
    {
        StopWatch();
        static double rdtsc(void);
        static void delay(double time);

    private:
        double m_start;
        double m_stop;
        double m_time;

        static double m_value;
    };

    /////////////////////////////////////////////////////////////////////////////
    class Indent
    {
    private:
        int inc;
        static int value;

    public:
        Indent(int inc = 2);
        ~Indent();

        static int getValue();
    };

#define INDENT(val) Indent __var__(val)

    /////////////////////////////////////////////////////////////////////////////
    void dprintf(const char* format, ...);
    void dump(const void* pMem, int nBytes, int uFormat, int nTimes);
    void dump(const void* pMem, int vectorWidth, int numVectors);
    void dump(const UTL::UnsignedM1D& data, size_t numBits, size_t numLines = 0);
#endif // DSPCAPT_DEBUG

}
