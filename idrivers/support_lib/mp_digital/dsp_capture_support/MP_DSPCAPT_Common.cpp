#include <stdint.h>
#include <stdio.h>
#include <stdarg.h>
#include <map>
#include "MP_DSPCAPT_Common.h"
#include <XDB/Phoenix/derived/registers/PHX_MP1.h>
#include "dev/UTL_ModelSupport.h" // for UTLRuntimeSupport

using namespace UTL;
using namespace LTXC::PHX_MP1::SEG1::PAT;

namespace MP_DSPCAPT
{
    static const size_t bits_per_int = 32;

    /////////////////////////////////////////////////////////////////////////////////////////
    // Class ChannelDescriptor
    /////////////////////////////////////////////////////////////////////////////////////////

    // constructor
    ChannelDescriptor::ChannelDescriptor():
            siteNo(static_cast<UTL::SITE>(0)),
            pinIndexNo(0),
            segmentNo(0),
            memChannelNo(0),
            wordIndex(0),
            bitIndex(0)
    {
    }

    // copy constructor
    ChannelDescriptor::ChannelDescriptor(const ChannelDescriptor& other):
                            siteNo(other.siteNo),
                            pinIndexNo(other.pinIndexNo),
                            segmentNo(other.segmentNo),
                            memChannelNo(other.memChannelNo),
                            wordIndex(other.wordIndex),
                            bitIndex(other.bitIndex)
    {
    }

    // dump contents
    void ChannelDescriptor::Dump() const
    {
        INDENT(2);

        dprintf("(siteNo = %3d, pinIndexNo = %3d) <-> (segmentNo = %3d, memChannelNo = %3d, wordIndex = %3d, bitIndex = %3d)\n", siteNo, pinIndexNo, segmentNo, memChannelNo, wordIndex, bitIndex);
    }

   /////////////////////////////////////////////////////////////////////////////////////////
   // Class: CaptureInfo
   /////////////////////////////////////////////////////////////////////////////////////////

#define CAPTURE_TYPE_TO_STR(captureType) \
         (((captureType) == PARALLEL) ? "PARALLEL" : "")

    // constructor
    CaptureInfo::CaptureInfo(CaptureType type, size_t numWords): type(type), numWords(numWords), channelDescriptorVector(), segmentSet(), siteSet(), segmentToSiteSetMap(), segmentToNumChannelsMap()
    {
    }

    // copy Constructor
    CaptureInfo::CaptureInfo(const CaptureInfo& other): type(other.type), pins(other.pins), numWords(other.numWords), channelDescriptorVector(other.channelDescriptorVector), segmentSet(other.segmentSet), siteSet(other.siteSet), segmentToSiteSetMap(other.segmentToSiteSetMap), segmentToNumChannelsMap(other.segmentToNumChannelsMap)
    {
    }

    // destructor
    CaptureInfo::~CaptureInfo()
    {
        channelDescriptorVector.clear();
        segmentSet.clear();
        siteSet.clear();
        segmentToSiteSetMap.clear();
        segmentToNumChannelsMap.clear();
        //std::cout << __func__ << std::endl;
    }

    // assigment operator
    CaptureInfo& CaptureInfo::operator=(const CaptureInfo& other)
    {
        if (this != &other)
        {
            type = other.type;
            pins = other.pins;
            numWords = other.numWords;
            channelDescriptorVector = other.channelDescriptorVector;
            segmentSet = other.segmentSet;
            siteSet = other.siteSet;
            segmentToSiteSetMap = other.segmentToSiteSetMap;
            segmentToNumChannelsMap = other.segmentToNumChannelsMap;
        }
        return *this;
    }

    // equal operator
    bool CaptureInfo::operator==(const CaptureInfo& other) const
    {
        return ((type == other.type) && (pins == other.pins) && (numWords == other.numWords) && (channelDescriptorVector == other.channelDescriptorVector) && (segmentSet == other.segmentSet) && (siteSet == other.siteSet) && (segmentToSiteSetMap == other.segmentToSiteSetMap) && (segmentToNumChannelsMap == other.segmentToNumChannelsMap));
    }

    // get SiteSet for a given Segment
    const SiteSet& CaptureInfo::GetSegmentToSiteSet(const uint32_t segmentNo) const
    {
        static SiteSet siteSet;
        if (segmentToSiteSetMap.count(segmentNo) > 0) {
            return segmentToSiteSetMap.at(segmentNo);
        }
        else {
            return siteSet;
        }
    }

    // get NumberOfChannels in use for a given Segment
    int CaptureInfo::GetSegmentToNumChannels(const uint32_t segmentNo) const
    {
        if (segmentToNumChannelsMap.count(segmentNo) > 0) {
            return segmentToNumChannelsMap.at(segmentNo);
        }
        else {
            return 0;
        }
    }

    //  dump contents
    void CaptureInfo::Dump() const
    {
        INDENT(2);

        dprintf("CaptureInfo:\n");
        dprintf("{\n");
        {
            INDENT(2);
            dprintf("type: { %s }\n", CAPTURE_TYPE_TO_STR(type));
            dprintf("numWords: { %4d }\n", numWords);

            dprintf("Segments: {");
            for (SegmentSet::iterator segmentSetIter = segmentSet.begin(); segmentSetIter != segmentSet.end(); ++segmentSetIter)
            {
                printf("%2zd ", (size_t) *segmentSetIter);
            }
            printf("}\n");

            dprintf("Sites: {");
            for (SiteSet::iterator siteSetIter = siteSet.begin(); siteSetIter != siteSet.end(); ++siteSetIter)
            {
                dprintf("%2d ", (size_t) *siteSetIter);
            }
            dprintf("}\n");

            dprintf("SegmentToSiteMap:\n");
            dprintf("{\n");
            for (SegmentSet::iterator segmentSetIter = segmentSet.begin(); segmentSetIter != segmentSet.end(); ++segmentSetIter)
            {
                INDENT(2);
                if (segmentToSiteSetMap.count(*segmentSetIter) > 0) {
                    const SiteSet& tmpSiteSet = segmentToSiteSetMap.at(*segmentSetIter);
                    dprintf("Segment %2d => {", (size_t) *segmentSetIter);                 
                    for (SiteSet::iterator siteSetIter = tmpSiteSet.begin(); siteSetIter != tmpSiteSet.end(); ++siteSetIter)
                    {
                        dprintf("%2d ", (size_t) *siteSetIter);
                    }
                    printf("}\n");
                }
            }
            dprintf("}\n");

            dprintf("SegmentToNumChannelsMap:\n");
            dprintf("{\n");
            for (SegmentSet::iterator segmentSetIter = segmentSet.begin(); segmentSetIter != segmentSet.end(); ++segmentSetIter)
            {
                INDENT(2);
                if (segmentToNumChannelsMap.count(*segmentSetIter) > 0) {
                    const int& tmpNumCh = segmentToNumChannelsMap.at(*segmentSetIter);
                    dprintf("Segment %2d => %3d\n", (size_t) *segmentSetIter, tmpNumCh);
                }
            }
            dprintf("}\n");

            dprintf("ChannelDescriptorVector:\n");
            dprintf("{\n");
            {
                int idx=0;
                for (ChannelDescriptorVector::const_iterator channelDescriptorVectorIter = channelDescriptorVector.begin(); channelDescriptorVectorIter != channelDescriptorVector.end(); ++channelDescriptorVectorIter, ++idx)
                {
                    dprintf("%4d:", idx);
                    channelDescriptorVectorIter->Dump();
                }
            }
            dprintf("}\n");
        }
        dprintf("}\n");      
    }

   static const size_t channels_per_segment = 72;
   static const size_t size_per_segment = ((channels_per_segment + bits_per_int - 1)) / bits_per_int;

   /////////////////////////////////////////////////////////////////////////////////////////
   // Class LoadCaptureData
   /////////////////////////////////////////////////////////////////////////////////////////

   // constructor
   LoadCaptureData::LoadCaptureData(size_t numWords): UintVector(numWords * size_per_segment), numWords(numWords)
   {
   }

   // copy constructor
   LoadCaptureData::LoadCaptureData(const LoadCaptureData& other): UintVector(other), numWords(other.numWords)
   {
   }

   // resize storage area for load data
   void LoadCaptureData::Resize(size_t numWords)
   {
       this->numWords = numWords;
       resize(numWords * size_per_segment);
   }

   // dump contents
   void LoadCaptureData::Dump() const
   {
       INDENT(2);

       dprintf("LoadCaptureData\n");
       dprintf("{\n");
       {
           INDENT(2);
           size_t word_idx = 0;
           size_t load_data_size = size();

           for (size_t idx = 0; idx < load_data_size; idx++)
           {
               if ((idx % size_per_segment) == 0)
                   dprintf("");

               printf("0x%08x", at(idx));

               if (idx < (load_data_size-1))
                   printf(", ");
               else
                   printf("  ");

               if ((idx % size_per_segment) == (size_per_segment - 1))
                   printf(" // %4zd\n", word_idx++);
           }
       }
       dprintf("}\n");
   }

#define GET_DCM_MAP_P_ENABLE_STATE_STRING(value) \
    (((value) & DCM_MAP_P_BITN_WE) ? "ENABLED": "DISABLED")

#define GET_DCM_MAP_ENABLE_STATE_STRING(value) \
    (((value) & DCM_MAP_EN) ? "ENABLED": "DISABLED")

   /////////////////////////////////////////////////////////////////////////////////////////
   // Class HWSortMap
   /////////////////////////////////////////////////////////////////////////////////////////

   // constructor
   HWSortMap::HWSortMap(): LTXC::Cosmos::ArrayOfInt()
   {
   }

   // copy constructor
   HWSortMap::HWSortMap(const HWSortMap& other): LTXC::Cosmos::ArrayOfInt(other)
   {
   }

   // dump contents
   void HWSortMap::Dump() const
   {
       INDENT(2);

       dprintf("HWSortMap\n");
       dprintf("{\n");
       {
           INDENT(2);
/*
           int value = (*this)[0];
           int wordn = (value & DCM_MAP_P_WORDN) >> DCM_MAP_P_WORDN_OFFSET;
           dprintf("WORDN = %4d (%4d words for %3d bit words in map output)\n", wordn, wordn+1, (wordn+1) * bits_per_int);

           value = (*this)[0];
           dprintf("%s, pin %4d // %2d\n", GET_DCM_MAP_P_ENABLE_STATE_STRING(value), value & DCM_MAP_P_BITN, 0);
*/
           for (size_t idx = 0; idx < size(); idx++)
           {
               int value = (*this)[idx];
               dprintf("%s, pin %4d // %2d\n", GET_DCM_MAP_ENABLE_STATE_STRING(value), value & DCM_MAP_SEL, idx);
           }
       }
       dprintf("}\n");
   }

   /////////////////////////////////////////////////////////////////////////////////////////
   // Class CaptureCache
   /////////////////////////////////////////////////////////////////////////////////////////

   // constructor
    CaptureCache::CaptureCache(size_t numWords, size_t numPins): LTXC::Cosmos::ArrayOfInt(), numWords(numWords), numPins(numPins), sizePerWord((numPins + bits_per_int - 1) / bits_per_int)
    {
        resize(numWords * sizePerWord);
    }

    // copy constructor
    CaptureCache::CaptureCache(const CaptureCache& other): LTXC::Cosmos::ArrayOfInt(other), numWords(other.numWords), numPins(other.numPins), sizePerWord(other.sizePerWord)
    {
    }

    // resize captureCache to numWord x numPins
    void CaptureCache::Resize(size_t numWords, size_t numPins)
    {
        this->numWords = numWords;
        this->numPins = numPins;
        sizePerWord = (numPins + bits_per_int - 1) / bits_per_int;
        resize(numWords * sizePerWord);
    }

    // Dump contents
   void CaptureCache::Dump() const
   {
       INDENT(2);

       dprintf("CaptureCache\n");
       dprintf("{\n");
       {
           INDENT(2);
           size_t word_idx = 0;
           size_t cache_size = size();

           for (size_t idx = 0; idx < cache_size; idx++)
           {
               if ((idx % sizePerWord) == 0)
                   dprintf("");

               printf("0x%08x", (*this)[idx]);

               if (idx < (cache_size-1))
                   printf(", ");
               else
                   printf("  ");

               if ((idx % sizePerWord) == (sizePerWord - 1))
                   printf(" // %4zd\n", word_idx++);
           }
       }
       dprintf("}\n");
   }

     /////////////////////////////////////////////////////////////////////////////////////////
     // Class MP_DSPCAPT::MutexPool
     /////////////////////////////////////////////////////////////////////////////////////////

     static LTXC::Cosmos::Mutex* mutexPoolInstanceList[UTL_PROPERTY_NUMBER_OF_CONCURRENT_SECTIONS + 1];

     // return MutexPool instance for this Section.
     LTXC::Cosmos::Mutex* MutexPool::GetInstance()
     {
         uint32_t sectionNo = UTLRuntimeSupport::GetActiveSection() + 1;

         if (mutexPoolInstanceList[sectionNo] == NULL)
         {
             mutexPoolInstanceList[sectionNo] = new LTXC::Cosmos::Mutex[mutex_pool_size];
         }

         assert(mutexPoolInstanceList[sectionNo] != NULL);
         return mutexPoolInstanceList[sectionNo];
     }

     // find RegisterBus from segmentNo
     LTXC::Core::RegisterBus* FindRegisterBus(uint32_t segmentNo)
     {
         LTXC::Core::RegisterBus* registerBus = NULL;
         LTXC::Core::ResourceManager::SegmentGroups::const_iterator it =
                LTXC::Core::ResourceManager::Reference().getSegmentGroups().find(segmentNo);

         if (it != LTXC::Core::ResourceManager::Reference().getSegmentGroups().end())
         {
             registerBus = it->second.first;
         }
         return registerBus;
     }



     // get Segment No from RegisterBus;
     uint32_t GetSegmentNo(const LTXC::Core::RegisterBus* registerBus)
     {
         return (uint32_t) registerBus->getUid();
     }

/////////////////////////////////////////////////////////////////////////////////

   // Dump contents of ResultData
   void Dump(const UTL::UnsignedM1D& resultData, size_t sizePerVector)
   {
       dprintf("\nResultData\n");
       dprintf("{\n");
       {
           INDENT(2);
           size_t num_active_sites = ActiveSites.GetNumSites();

           size_t site_idx = 0;
           for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr, site_idx++)
           {
               dprintf("// SITE%d\n", *siteItr);
               dprintf("{\n");

               {
                   INDENT(2);
                   size_t word_idx = 0;
                   size_t result_data_size = resultData.GetSize();

                   for (size_t idx = 0; idx < result_data_size; idx++)
                   {
                       if ((idx % sizePerVector) == 0)
                           dprintf("");

                       printf("0x%08x", resultData[*siteItr][idx]);

                       if (idx < (result_data_size-1))
                           printf(", ");
                       else
                           printf("  ");

                       if ((idx % sizePerVector) == (sizePerVector - 1))
                           printf(" // %4zd\n", word_idx++);
                   }
               }

               if (site_idx != num_active_sites - 1)
                   dprintf("},\n");
               else
                   dprintf("}\n");
           }
       }
       dprintf("}\n");
   }

    // Dump contents of SortMapEntryVector
    void Dump(const SortMapEntryVector& sortMapEntryVector)
    {
       INDENT(2);

       dprintf("SortMapEntryVector\n");
       dprintf("{\n");
       {
           INDENT(2);

           int map_idx = 0;
           for (SortMapEntryVector::const_iterator iter = sortMapEntryVector.begin(); iter != sortMapEntryVector.end(); iter++, map_idx++)
           {
               const SortMapEntry* swSortMapEntry = *iter;
               dprintf("%4d ==> { Site = %2d, destWordIdx = %2d, srcWordIdx = %2d, mask = %#08x, leftShift = %2d, rightShift = %2d  }\n",
                        map_idx, swSortMapEntry->siteNo, swSortMapEntry->destWordIdx, swSortMapEntry->srcWordIdx, swSortMapEntry->mask, swSortMapEntry->leftShift, swSortMapEntry->rightShift);
           }
       }
       dprintf("}\n");
    } 

#ifdef DSPCAPT_DEBUG

/////////////////////////////////////////////////////////////////////////////////
    int Indent::value;

    Indent::Indent(int inc)
    {
        this->inc = inc;
        value += this->inc;
    }

    Indent::~Indent()
    {
        value -= this->inc;
    }

    int Indent::getValue()
    {
        return value;
    }

/////////////////////////////////////////////////////////////////////////////////
    void dprintf(const char* format, ...)
    {
        for (int i = 0; i < Indent::getValue(); i++)
            ::printf(" ");

        va_list arglist;
        va_start(arglist, format);
        ::vprintf(format, arglist);
        va_end(arglist);
    }

    /////////////////////////////////////////////////////////////////////////////
    StopWatch::StopWatch() :
            m_start(rdtsc()),
            m_stop(0),
            m_time(0)
    {

    }


    double StopWatch::rdtsc(void)
    {
        unsigned long long ticks = LTXC::Cosmos::CpuTickTime::readCpuClockCount();  // 32_to_64_porting
        return 1.0e-6 / m_value * ticks;
        /*
        unsigned hi, lo;
        __asm__ __volatile__ ("rdtsc" : "=a"(lo), "=d"(hi));
        return 1.0e-6 / m_value * ((unsigned long long) lo | ((unsigned long long) hi << 32));
        */
    }


    void StopWatch::delay(double time)
    {
        double start = rdtsc();
        while (time + start - rdtsc() > 0)
            ;
    }

    double StopWatch::m_value = 2804.23;
//    double StopWatch::m_value = 2793.2814376354;

#endif // DSPCAPT_DEBUG
}


