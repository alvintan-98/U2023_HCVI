#include "MP_DSPCAPT_SegmentReader.h"
#include <XDB/Phoenix/derived/registers/PHX_MP1.h>
#include <assert.h>
#include <bitset>
using namespace LTXC;
using namespace PHX_MP1::SEG1::PAT;

namespace MP_DSPCAPT
{
    static const size_t max_pins_per_cache = 128;
    static const size_t bits_per_int = 8 * sizeof(uint32_t);

    /////////////////////////////////////////////////////////////////////////////////////////
    // Class: SegmentReader
    /////////////////////////////////////////////////////////////////////////////////////////

    // Class constructor
    SegmentReader::SegmentReader(CaptureType captureType, uint32_t segmentNo, const CaptureInfo* captureInfo):
        LTXC::Cosmos::FutureData(),
        type(captureType),
        segmentNo(segmentNo),
        captureInfo(captureInfo),
        resultData(0),
        segmentAccess(SegmentAccessMgr::GetInstance()->GetSegmentAccess(segmentNo))
    {
        assert(segmentAccess != NULL);
    }

    // Class copy constructor - Don't use.
    SegmentReader::SegmentReader(const SegmentReader& other):
        LTXC::Cosmos::FutureData(),
        type(other.type),
        segmentNo(other.segmentNo),
        captureInfo(other.captureInfo),
        resultData(other.resultData),
        segmentAccess(other.segmentAccess)
    {
    }

    // Class destructor
    // The destructor in only called internally for this managed object.
    SegmentReader::~SegmentReader()
    {
        //std::cout << __func__ << std::endl;
    }

    // UserCode
    void SegmentReader::UserCode()
    {
    	Read();
    }


    /////////////////////////////////////////////////////////////////////////////////////////
    // Class: ParallelSegmentReader
    /////////////////////////////////////////////////////////////////////////////////////////

    // Class constructor
    ParallelSegmentReader::ParallelSegmentReader(uint32_t segmentNo, const CaptureInfo* captureInfo):
        SegmentReader(PARALLEL, segmentNo, captureInfo),
        hwSortMap(),
        sortMapEntryVector(),
        mutexPool(MutexPool::GetInstance())
    {
        assert(mutexPool != NULL);
    }

    //  Do not use.
    ParallelSegmentReader::ParallelSegmentReader(const ParallelSegmentReader& other):
		SegmentReader(other),
		hwSortMap(other.hwSortMap),
		sortMapEntryVector(other.sortMapEntryVector),
	        mutexPool(MutexPool::GetInstance())
    {
    }

    // Class destructor
    ParallelSegmentReader::~ParallelSegmentReader()
    {
        for (SortMapEntryVector::iterator swSortMapItr = sortMapEntryVector.begin(); swSortMapItr != sortMapEntryVector.end(); ++swSortMapItr)
        {
            delete *swSortMapItr;
        }
    }

    // Reset
    void ParallelSegmentReader::Reset()
    {
        sortMapEntryVector.clear();
        hwSortMap.clear();
        segmentAccess->Reset();

    }

    // Start
    void ParallelSegmentReader::Start()
    {
        segmentAccess->Reset();
        segmentAccess->Start(captureInfo->GetNumWords());
    }

    // Load
    void ParallelSegmentReader::LoadData(const LoadCaptureData& loadData)
    {
        segmentAccess->LoadData(loadData);
    }

    // Wait
    void ParallelSegmentReader::WaitForCapture(BoolM& isTimeOut) const
    {
        const SiteSet& siteSet = captureInfo->GetSegmentToSiteSet(segmentNo);
        bool segmentTimeOut = segmentAccess->WaitForCapture();
        uint32_t segmentWordCount = segmentAccess->ReadCaptureWordCount();
        size_t num_words = captureInfo->GetNumWords();

        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
        {
            SiteSet::iterator siteSetIter = siteSet.find(*siteItr);

            if (siteSetIter != siteSet.end())  // Segment has timeout status for this site.
            {
                if (segmentTimeOut || (segmentWordCount < num_words) )
                {
                    isTimeOut[*siteItr] = segmentTimeOut;
                }
            }
        }
    }

    // ReadCaptureWordCount
    void ParallelSegmentReader::ReadCaptureWordCount(UnsignedM& wordCount) const
    {
        const SiteSet& siteSet = captureInfo->GetSegmentToSiteSet(segmentNo);

        uint32_t segmentWordCount = segmentAccess->ReadCaptureWordCount();

        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
        {
            SiteSet::iterator siteSetIter = siteSet.find(*siteItr);

            if (siteSetIter != siteSet.end()) // Segment has capture data for this site.
            {
                if ((segmentWordCount < wordCount[*siteItr]) || (wordCount[*siteItr] == 0))
                    wordCount[*siteItr] = segmentWordCount;
            }
        }
    }

#undef MP_DSPCAPT_DEBUG

    // Read
    void ParallelSegmentReader::Read()  
    {       
        const SiteSet& siteSet = captureInfo->GetSegmentToSiteSet(segmentNo);
        int numChannelsInUse = captureInfo->GetSegmentToNumChannels(segmentNo);

        size_t num_words = std::min(captureInfo->GetNumWords(), segmentAccess->ReadCaptureWordCount());
        size_t num_pins = std::min(captureInfo->GetNumPins(), max_pins_per_cache);
        size_t size_per_vector_dest = (num_pins + bits_per_int -1 ) / bits_per_int;

        // if all pins in one site falls within same segment and no other site shares this segment,
        // do optimized readback, (size_per_vector_dest = size_per_vector_src)
        if ( captureInfo->GetNumPins() == numChannelsInUse  && siteSet.size() == 1 ){
            SetupSortMaps_optimized();
            segmentAccess->ResetMap();    
            segmentAccess->LoadMap(hwSortMap);
            size_t size_per_vector_src =  (hwSortMap.size() + bits_per_int -1) / bits_per_int;

            for (SiteSet::iterator siteSetIter = siteSet.begin(); siteSetIter != siteSet.end(); ++siteSetIter)
            {
                unsigned int *dataPtrStart, *dataPtrEnd;
                (*resultData)[*siteSetIter].GetPointers(dataPtrStart, dataPtrEnd);
                segmentAccess->Read_optimized(dataPtrStart, num_words, size_per_vector_src);
            }
            segmentAccess->LoadDefaultMap();  
            return;
        }
        
        // check to see if the number bits required for the capture can fit into a 32 bit word. If
        // this is possible, setup the SortMap to use the HW sort to do the read and bit swizzle
        if (captureInfo->GetNumPins() * siteSet.size() <= 32) {
            std::vector<unsigned int> bitsToMask = {0, 0x1, 0x3, 0x7, 0xF, 0x1F, 0x3F, 0x7F, 0xFF, 0x1FF, 0x3FF, 0x7FF,  0xFFF, 0x1FFF, 0x3FFF, 0x7FFF, 0xFFFF, 
                                           0x1FFFF, 0x3FFFF, 0x7FFFF, 0xFFFFF, 0x1FFFFF, 0x3FFFFF, 0x7FFFFF, 0xFFFFFF, 0x1FFFFFF, 0x3FFFFFF, 0x7FFFFFF,0xFFFFFFF,
                                           0x1FFFFFFF, 0x3FFFFFFF, 0x7FFFFFFF, 0xFFFFFFFF};
            int bitsToShift = captureInfo->GetNumPins();
            unsigned int bitmask = bitsToMask[bitsToShift];
            
            SetupSortMapsFast(siteSet, bitsToShift);
            segmentAccess->ResetMap();    
            segmentAccess->LoadMap(hwSortMap);
            CaptureCache captureCache(num_words, num_pins);
            segmentAccess->Read(captureCache);

            for (SiteSet::iterator siteSetIter = siteSet.begin(); siteSetIter != siteSet.end(); ++siteSetIter)  { 
                int mutex_idx = *siteSetIter % MutexPool::mutex_pool_size;
                Cosmos::Mutex::Lock siteLock(mutexPool[mutex_idx]);
                
                unsigned int *dataPtrStart, *dataPtrEnd;
                (*resultData)[*siteSetIter].GetPointers(dataPtrStart, dataPtrEnd);
                
                for (size_t word_idx = 0; word_idx < num_words; word_idx++) {
                    dataPtrStart[word_idx] |=   (captureCache[word_idx] & bitmask);
                    captureCache[word_idx] >>= bitsToShift;
                }
             }
            segmentAccess->LoadDefaultMap();    
            return;
        }



        SetupSortMaps();
        segmentAccess->ResetMap();    
        segmentAccess->LoadMap(hwSortMap);
        
        size_t size_per_vector_src =  (hwSortMap.size() + bits_per_int -1) / bits_per_int;

        CaptureCache captureCache(num_words*(size_per_vector_src), num_pins);
        segmentAccess->Read(captureCache);

        for (SortMapEntryVector::const_iterator swSortMapItr = sortMapEntryVector.begin(); swSortMapItr != sortMapEntryVector.end(); ++swSortMapItr)
        {
            const SortMapEntry* sortMapEntry = *swSortMapItr;
            int mutex_idx =sortMapEntry->siteNo % MutexPool::mutex_pool_size;

#ifdef MP_DSPCAPT_DEBUG
            std::cout << "Segment=" << GetSegmentNo() << ", Site=" << *siteItr << " TRY_LOCK mutexPool[" << mutex_idx << "]" << std::endl;
#endif
            Cosmos::Mutex::Lock siteLock(mutexPool[mutex_idx]);
#ifdef MP_DSPCAPT_DEBUG
            std::cout << "Segment=" << GetSegmentNo() << ", Site=" << *siteItr << " LOCK mutexPool[" << mutex_idx << "]" << std::endl;
#endif

            for (size_t word_idx = 0; word_idx < num_words; word_idx++)
            {
                (*resultData)[sortMapEntry->siteNo][(word_idx*size_per_vector_dest) + sortMapEntry->destWordIdx] |= (((captureCache[word_idx*(size_per_vector_src) + sortMapEntry->srcWordIdx] & sortMapEntry->mask) >> sortMapEntry->rightShift) << sortMapEntry->leftShift);

            }  // for word_idx 

#ifdef MP_DSPCAPT_DEBUG
std::cout << "Segment=" << GetSegmentNo() << ", Site=" << *siteItr << " UNLOCK mutexPool[" << mutex_idx << "]" << std::endl;
#endif

        } // for swSortMapItr 

        segmentAccess->LoadDefaultMap();    
    }

    // Read_RawData()
    void ParallelSegmentReader::Read_RawData() // for debug Only, no data is returned
    {
        std::cout << "ParallelSegmentReader::Read_RawData(), CLC_DAT_1" << std::endl;

#ifdef MP_DSPCAPT_DEBUG
        size_t num_words = captureInfo->GetNumWords();
        size_t num_pins = std::min(captureInfo->GetNumPins(), max_pins_per_cache);
        uint32_t mem_addr = 0;

        CaptureCache captureCache((num_words/8)*20, 32);

        // reset cache  KK_ToDo:  remove
        for (int i=0; i<((num_words/8)*20); i++)      
        {          
           captureCache[i] = 0;
        }

        segmentAccess->ReadRawData(captureCache);
 
        for (int i=0; i<((num_words/8)*20); i+=20)
        {
           std::bitset<8> ch_00((captureCache[i] & 0x000000FF) >> 0 );
           std::bitset<8> ch_01((captureCache[i] & 0x0000FF00) >> 8 );
           std::bitset<8> ch_02((captureCache[i] & 0x00FF0000) >> 16);
           std::bitset<8> ch_03((captureCache[i] & 0xFF000000) >> 24);

           std::bitset<8> ch_04((captureCache[i+1] & 0x000000FF) >> 0 );
           std::bitset<8> ch_05((captureCache[i+1] & 0x0000FF00) >> 8 );
           std::bitset<8> ch_06((captureCache[i+1] & 0x00FF0000) >> 16);
           std::bitset<8> ch_07((captureCache[i+1] & 0xFF000000) >> 24);

           std::bitset<8> ch_08((captureCache[i+2] & 0x000000FF) >> 0 );
           std::bitset<8> ch_09((captureCache[i+2] & 0x0000FF00) >> 8 );
           std::bitset<8> ch_10((captureCache[i+2] & 0x00FF0000)>> 16);
           std::bitset<8> ch_11((captureCache[i+2] & 0xFF000000)>> 24);

           std::bitset<8> ch_12((captureCache[i+3] & 0x000000FF) >> 0 );
           std::bitset<8> ch_13((captureCache[i+3] & 0x0000FF00) >> 8 );
           std::bitset<8> ch_14((captureCache[i+3] & 0x00FF0000) >> 16);
           std::bitset<8> ch_15((captureCache[i+3] & 0xFF000000) >> 24);
                                                                
           std::bitset<8> ch_16((captureCache[i+4] & 0x000000FF) >> 0 );
           std::bitset<8> ch_17((captureCache[i+4] & 0x0000FF00) >> 8 );
           std::bitset<8> ch_18((captureCache[i+4] & 0x00FF0000) >> 16);
           std::bitset<8> ch_19((captureCache[i+4] & 0xFF000000) >> 24);
                                                                
           std::bitset<8> ch_20((captureCache[i+5] & 0x000000FF) >> 0 );
           std::bitset<8> ch_21((captureCache[i+5] & 0x0000FF00) >> 8 );
           std::bitset<8> ch_22((captureCache[i+5] & 0x00FF0000) >> 16);
           std::bitset<8> ch_23((captureCache[i+5] & 0xFF000000) >> 24);

           std::bitset<8> ch_24((captureCache[i+6] & 0x000000FF) >> 0 );
           std::bitset<8> ch_25((captureCache[i+6] & 0x0000FF00) >> 8 );
           std::bitset<8> ch_26((captureCache[i+6] & 0x00FF0000) >> 16);
           std::bitset<8> ch_27((captureCache[i+6] & 0xFF000000) >> 24);
                                                                 
           std::bitset<8> ch_28((captureCache[i+7] & 0x000000FF) >> 0 );
           std::bitset<8> ch_29((captureCache[i+7] & 0x0000FF00) >> 8 );
           std::bitset<8> ch_30((captureCache[i+7] & 0x00FF0000) >> 16);
           std::bitset<8> ch_31((captureCache[i+7] & 0xFF000000) >> 24);
                                                                 
           std::bitset<8> ch_32((captureCache[i+8] & 0x000000FF) >> 0 );
           std::bitset<8> ch_33((captureCache[i+8] & 0x0000FF00) >> 8 );
           std::bitset<8> ch_34((captureCache[i+8] & 0x00FF0000) >> 16);
           std::bitset<8> ch_35((captureCache[i+8] & 0xFF000000) >> 24);
                                 
           std::bitset<8> ch_36((captureCache[i+9] & 0x000000FF) >> 0 );
           std::bitset<8> ch_37((captureCache[i+9] & 0x0000FF00) >> 8 );
           std::bitset<8> ch_38((captureCache[i+9] & 0x00FF0000) >> 16);
           std::bitset<8> ch_39((captureCache[i+9] & 0xFF000000) >> 24);
                                 
           std::bitset<8> ch_40((captureCache[i+10] & 0x000000FF) >> 0 );
           std::bitset<8> ch_41((captureCache[i+10] & 0x0000FF00) >> 8 );
           std::bitset<8> ch_42((captureCache[i+10] & 0x00FF0000) >> 16);
           std::bitset<8> ch_43((captureCache[i+10] & 0xFF000000) >> 24);
                                                                  
           std::bitset<8> ch_44((captureCache[i+11] & 0x000000FF) >> 0 );
           std::bitset<8> ch_45((captureCache[i+11] & 0x0000FF00) >> 8 );
           std::bitset<8> ch_46((captureCache[i+11] & 0x00FF0000) >> 16);
           std::bitset<8> ch_47((captureCache[i+11] & 0xFF000000) >> 24);
                                                                  
           std::bitset<8> ch_48((captureCache[i+12] & 0x000000FF) >> 0 );
           std::bitset<8> ch_49((captureCache[i+12] & 0x0000FF00) >> 8 );
           std::bitset<8> ch_50((captureCache[i+12] & 0x00FF0000) >> 16);
           std::bitset<8> ch_51((captureCache[i+12] & 0xFF000000) >> 24);

           std::bitset<8> ch_52((captureCache[i+13] & 0x000000FF) >> 0 );
           std::bitset<8> ch_53((captureCache[i+13] & 0x0000FF00) >> 8 );
           std::bitset<8> ch_54((captureCache[i+13] & 0x00FF0000) >> 16);
           std::bitset<8> ch_55((captureCache[i+13] & 0xFF000000) >> 24);
                                                                  
           std::bitset<8> ch_56((captureCache[i+14] & 0x000000FF) >> 0 );
           std::bitset<8> ch_57((captureCache[i+14] & 0x0000FF00) >> 8 );
           std::bitset<8> ch_58((captureCache[i+14] & 0x00FF0000) >> 16);
           std::bitset<8> ch_59((captureCache[i+14] & 0xFF000000) >> 24);
                                                                  
           std::bitset<8> ch_60((captureCache[i+15] & 0x000000FF) >> 0 );
           std::bitset<8> ch_61((captureCache[i+15] & 0x0000FF00) >> 8 );
           std::bitset<8> ch_62((captureCache[i+15] & 0x00FF0000) >> 16);
           std::bitset<8> ch_63((captureCache[i+15] & 0xFF000000) >> 24);
                                 
           std::bitset<8> ch_64((captureCache[i+16] & 0x000000FF) >> 0 );
           std::bitset<8> ch_65((captureCache[i+16] & 0x0000FF00) >> 8 );
           std::bitset<8> ch_66((captureCache[i+16] & 0x00FF0000) >> 16);
           std::bitset<8> ch_67((captureCache[i+16] & 0xFF000000) >> 24);
                                 
           std::bitset<8> ch_68((captureCache[i+17] & 0x000000FF) >> 0 );
           std::bitset<8> ch_69((captureCache[i+17] & 0x0000FF00) >> 8 );
           std::bitset<8> ch_70((captureCache[i+17] & 0x00FF0000) >> 16);
           std::bitset<8> ch_71((captureCache[i+17] & 0xFF000000) >> 24);

           std::cout << "Data_Readback_Raw[" << (i/20) << "]" << std::endl;

           std::cout << "\t" << "Ch_03=[" << ch_03 << "], Ch_02=[" << ch_02 << "], Ch_01=[" << ch_01 << "], Ch_00=[" << ch_00 << "]" << std::endl;
           std::cout << "\t" << "Ch_07=[" << ch_07 << "], Ch_06=[" << ch_06 << "], Ch_05=[" << ch_05 << "], Ch_04=[" << ch_04 << "]" << std::endl;
           std::cout << "\t" << "Ch_11=[" << ch_11 << "], Ch_10=[" << ch_10 << "], Ch_09=[" << ch_09 << "], Ch_08=[" << ch_08 << "]" << std::endl;
           std::cout << "\t" << "Ch_15=[" << ch_15 << "], Ch_14=[" << ch_14 << "], Ch_13=[" << ch_13 << "], Ch_12=[" << ch_12 << "]" << std::endl;
           std::cout << "\t" << "Ch_19=[" << ch_19 << "], Ch_18=[" << ch_18 << "], Ch_17=[" << ch_17 << "], Ch_16=[" << ch_16 << "]" << std::endl;
           std::cout << "\t" << "Ch_23=[" << ch_23 << "], Ch_22=[" << ch_22 << "], Ch_21=[" << ch_21 << "], Ch_20=[" << ch_20 << "]" << std::endl;
           std::cout << "\t" << "Ch_27=[" << ch_27 << "], Ch_26=[" << ch_26 << "], Ch_25=[" << ch_25 << "], Ch_24=[" << ch_24 << "]" << std::endl;
           std::cout << "\t" << "Ch_31=[" << ch_31 << "], Ch_30=[" << ch_30 << "], Ch_29=[" << ch_29 << "], Ch_28=[" << ch_28 << "]" << std::endl;
           std::cout << "\t" << "Ch_35=[" << ch_35 << "], Ch_34=[" << ch_34 << "], Ch_33=[" << ch_33 << "], Ch_32=[" << ch_32 << "]" << std::endl;
           std::cout << "\t" << "Ch_39=[" << ch_39 << "], Ch_38=[" << ch_38 << "], Ch_37=[" << ch_37 << "], Ch_36=[" << ch_36 << "]" << std::endl;
           std::cout << "\t" << "Ch_43=[" << ch_43 << "], Ch_42=[" << ch_42 << "], Ch_41=[" << ch_41 << "], Ch_40=[" << ch_40 << "]" << std::endl;
           std::cout << "\t" << "Ch_47=[" << ch_47 << "], Ch_46=[" << ch_46 << "], Ch_45=[" << ch_45 << "], Ch_44=[" << ch_44 << "]" << std::endl;
           std::cout << "\t" << "Ch_51=[" << ch_51 << "], Ch_50=[" << ch_50 << "], Ch_49=[" << ch_49 << "], Ch_48=[" << ch_48 << "]" << std::endl;
           std::cout << "\t" << "Ch_55=[" << ch_55 << "], Ch_54=[" << ch_54 << "], Ch_53=[" << ch_53 << "], Ch_52=[" << ch_52 << "]" << std::endl;
           std::cout << "\t" << "Ch_59=[" << ch_59 << "], Ch_58=[" << ch_58 << "], Ch_57=[" << ch_57 << "], Ch_56=[" << ch_56 << "]" << std::endl;
           std::cout << "\t" << "Ch_63=[" << ch_63 << "], Ch_62=[" << ch_62 << "], Ch_61=[" << ch_61 << "], Ch_60=[" << ch_60 << "]" << std::endl;
           std::cout << "\t" << "Ch_67=[" << ch_67 << "], Ch_66=[" << ch_66 << "], Ch_65=[" << ch_65 << "], Ch_64=[" << ch_64 << "]" << std::endl;
           std::cout << "\t" << "Ch_71=[" << ch_71 << "], Ch_70=[" << ch_70 << "], Ch_69=[" << ch_69 << "], Ch_68=[" << ch_68 << "]" << std::endl;

           std::cout << "\tCycle Count=" << captureCache[i+18] << std::endl;
           std::cout << "\tVector Address=0x" << std::hex << captureCache[i+19] << std::dec << std::endl;                   
        }
#endif 
    }

    // Dump
    void ParallelSegmentReader::Dump() const
    {
        INDENT(2);

        dprintf("Parallel Reader SegmentNo %d\n", segmentNo);
        dprintf("{\n");
        dprintf("}\n");
    }

    // Setup (optimized)
    void ParallelSegmentReader::SetupSortMaps_optimized()
    {
        if (hwSortMap.size() != 0)
            return;

        // Build HW Sort Map, no SW swizzling in optimized version
        ChannelDescriptorVector& channelDescriptorVector = const_cast<ChannelDescriptorVector&>(captureInfo->GetChannelDescriptorVector());
        const ChannelDescriptor* descriptor = channelDescriptorVector.data();

        size_t hw_sort_map_size = captureInfo->GetSegmentToNumChannels(segmentNo);
        hwSortMap.resize(hw_sort_map_size);

        for (size_t ii = 0; ii < channelDescriptorVector.size(); ii++, descriptor++)
        {
            if (segmentNo == descriptor->segmentNo)
            {
                hwSortMap[descriptor->bitIndex] = DCM_MAP_EN | (descriptor->memChannelNo & DCM_MAP_SEL);
            }
        }
    }

    // Setup
    void ParallelSegmentReader::SetupSortMapsFast(const SiteSet& siteSet, int bitsToShift)
    {
        if (hwSortMap.size() != 0)
            return;

        std::map<UTL::SITE, int> siteToSiteIndex;
        int siteIndex = 0;
        for (SiteSet::iterator ssIter = siteSet.begin(); ssIter != siteSet.end(); ++ssIter) {
            siteToSiteIndex[*ssIter] = siteIndex;
            siteIndex++;
        }

        // Build HW & SW Sort Map
        ChannelDescriptorVector& channelDescriptorVector = const_cast<ChannelDescriptorVector&>(captureInfo->GetChannelDescriptorVector());
        const ChannelDescriptor* descriptor = channelDescriptorVector.data();

        size_t hw_sort_map_size =  siteSet.size()*bitsToShift;
        hwSortMap.resize(hw_sort_map_size);

        SortMapEntry currSortMapEntry;
        SortMapEntry* sortMapEntry = NULL;

        size_t map_idx = 0;

        for (size_t ii = 0; ii < channelDescriptorVector.size(); ii++, descriptor++)
        {
            if (segmentNo == descriptor->segmentNo)
            {
                int siteIndex = siteToSiteIndex[descriptor->siteNo];
                hwSortMap[descriptor->bitIndex + (siteIndex*bitsToShift)] = DCM_MAP_EN | (descriptor->memChannelNo & DCM_MAP_SEL);
            }
        }
    }

    // Setup
    void ParallelSegmentReader::SetupSortMaps()
    {
        if (hwSortMap.size() != 0)
            return;

        // Build HW & SW Sort Map
        ChannelDescriptorVector& channelDescriptorVector = const_cast<ChannelDescriptorVector&>(captureInfo->GetChannelDescriptorVector());
        const ChannelDescriptor* descriptor = channelDescriptorVector.data();

        size_t hw_sort_map_size =  captureInfo->GetSegmentToNumChannels(segmentNo);
        hwSortMap.resize(hw_sort_map_size);

        SortMapEntry currSortMapEntry;
        SortMapEntry* sortMapEntry = NULL;

        size_t map_idx = 0;

        for (size_t ii = 0; ii < channelDescriptorVector.size(); ii++, descriptor++)
        {
            if (segmentNo == descriptor->segmentNo)
            {
                hwSortMap[map_idx] = DCM_MAP_EN | (descriptor->memChannelNo & DCM_MAP_SEL);
                currSortMapEntry.siteNo = descriptor->siteNo;
                currSortMapEntry.destWordIdx =  descriptor->wordIndex; 
                currSortMapEntry.srcWordIdx = map_idx / bits_per_int;
                size_t src_bit = map_idx % bits_per_int;
                currSortMapEntry.mask = 1 << src_bit;

                size_t dest_bit = descriptor->bitIndex % bits_per_int;
                if (src_bit > dest_bit) {
                    currSortMapEntry.leftShift = 0;
                    currSortMapEntry.rightShift = src_bit - dest_bit;
                }
                else {
                    currSortMapEntry.leftShift = dest_bit - src_bit;
                    currSortMapEntry.rightShift = 0;
                }

                sortMapEntry = new SortMapEntry(currSortMapEntry);
                sortMapEntryVector.push_back(sortMapEntry);
                map_idx++;
            }
        }
    }

}


