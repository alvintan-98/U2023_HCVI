#include <string>
#include <vector>
#include <map>
#include <bitset>

#include "MP_DSPCAPT_SegmentAccess.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include <XDB/Phoenix/derived/registers/PHX_MP1.h>

using namespace UTL;
using namespace LTXC;
using namespace Core;
using namespace TesterBus;
using namespace XDB;
using namespace PHX_MP1::SEG1::PAT;
using namespace Cosmos;
using namespace std;

namespace MP_DSPCAPT
{
    const size_t bits_per_int = 8 * sizeof(uint32_t);
    const size_t SegmentAccess::channelsPerSegment = 72;
    const size_t SegmentAccess::numReadsPerVector = (channelsPerSegment + bits_per_int - 1) / bits_per_int;

    /////////////////////////////////////////////////////////////////////////////////
    // MP_DSPCAPT::SegmentAccess
    /////////////////////////////////////////////////////////////////////////////////

    // Class constructor
    SegmentAccess::SegmentAccess(uint32_t segmentNo, SegmentAccessType type):
		segmentNo(segmentNo), type(type)
    {
    }

    // Class destructor.
    SegmentAccess::~SegmentAccess()
    {
    }

    // Get SegmentNo
    uint32_t SegmentAccess::GetSegmentNo() const
    {
      return segmentNo;
    }

    /////////////////////////////////////////////////////////////////////////////////
    // Class: MP_DSPCAPT::SegmentAccessMgr
    //
    // A singleton class that keeps track of the MP_DSPCAPT::SegmentAccess objects for
    // the MP_DC_XXX Type Drivers.
    /////////////////////////////////////////////////////////////////////////////////

    SegmentAccessMgr* SegmentAccessMgr::instance = NULL;

    // class constructor
    SegmentAccessMgr::SegmentAccessMgr(SegmentAccessType type): SegmentAccessMap(), type(type)
    {
    }

    // GetInstance
    SegmentAccessMgr * SegmentAccessMgr::GetInstance(SegmentAccessType type)
    {
        if (!instance)
        {
            instance = new SegmentAccessMgr(type);
        }
        return instance;
    }

    // Get the SegmentAccess object for the specified segment. Create it if it does
    // not exist.
    SegmentAccess* SegmentAccessMgr::GetSegmentAccess(uint32_t segmentNo)
    {
        SegmentAccess* segmentAccess = Find(segmentNo);

        if (segmentAccess == NULL)
        {
            switch (type)
            {
                case HARDWARE:
                    segmentAccess = new HWSegmentAccess(segmentNo);
                    break;

                case SIMULATOR:
                    segmentAccess = new SimSegmentAccess(segmentNo);
                    break;
            }

            (*this)[segmentNo] = segmentAccess;
        }


        return segmentAccess;
    }

    // class destructor
    SegmentAccessMgr::~SegmentAccessMgr()
    {
        clear();
        instance=0;
    }

    // clear
    void SegmentAccessMgr::Clear()
    {
        for (iterator it = begin(); it != end(); it++)
        {
            delete it->second;
        }
        clear();
    }

    // Find
    SegmentAccess* SegmentAccessMgr::Find(uint32_t segmentNo)
    {
        SegmentAccess* segmentAccess = NULL;
        iterator it = find(segmentNo);

        if (it != end())
        {
            segmentAccess = it->second;
        }
        return segmentAccess;
    }

    //////////////////////////////////////////////////////////////////////////////
    // MP_DSPCAPT::HWSegmentAccess
    //////////////////////////////////////////////////////////////////////////////
  
    // class constructor
    HWSegmentAccess::HWSegmentAccess(uint32_t segmentNo):
    	SegmentAccess(segmentNo, HARDWARE)
    {
    }

    // class destructor
    HWSegmentAccess::~HWSegmentAccess()
    {
    }

    // Reset
    void HWSegmentAccess::Reset()
    {
        //std::cout << "HWSegmentAccess::Reset()" << std::endl;
        Register &reg = TesterBusIf().getThreadInfo().getHWContext().getRegister();
        reg.setRegisterBus(*FindRegisterBus(segmentNo));

        reg.write(CGEN_CSR, CGEN_CSR_SOFT_RST);
        //QQQ ask reg.write(CGEN_CSR, CGEN_CSR_HARD_RST);

        // reset data capture address
        reg.write(CSC_DATA_PTR, 0);
    }

    // Start
    void HWSegmentAccess::Start(size_t numWords)
    {
        //std::cout << "HWSegmentAccess::Start()" << std::endl;
        Register &reg = TesterBusIf().getThreadInfo().getHWContext().getRegister();
        reg.setRegisterBus(*FindRegisterBus(segmentNo));

        // Enable Capture For prior to Pattern Burst
        //reg.write(CSC_CSR, CSC_CSR_FLUSH_NOW);

        // 1 Limit Store (see CGEN_DATA_LEN)
        reg.write(CGEN_INPUT_FILT_CSR,
        		   // 2 FC Range set by sequencer 0 FC Disabled,
        		   // 2 DC Range set by sequencer
        		   (CGEN_INPUT_FILT_CSR_QUAL_WE
        		   | (2 << CGEN_INPUT_FILT_CSR_FC_QUAL_MD_OFFSET)
        		   | (2 << CGEN_INPUT_FILT_CSR_DC_QUAL_MD_OFFSET)

        		   // ARM Always, TRIGGER Immediate
        		   | (1 << CGEN_INPUT_FILT_CSR_ARM_MD_OFFSET)
        		   | (2 << CGEN_INPUT_FILT_CSR_TRIG_MD_OFFSET)
                           | CGEN_INPUT_FILT_CSR_ARM_TRIG_WE));

        reg.write(CGEN_DATA_LEN, numWords);
    }

    // Reset
    void HWSegmentAccess::ResetMap()
    {
        Register &reg = TesterBusIf().getThreadInfo().getHWContext().getRegister();
        reg.setRegisterBus(*FindRegisterBus(segmentNo));

        // resets DCM_MAP memory
        reg.write(DCM_MAP_P, DCM_MAP_P_CLR_MAP);
    }

    // for debug only
    // Load default HWSortMap
    void HWSegmentAccess::LoadDefaultMap()
    {
        Register &reg = TesterBusIf().getThreadInfo().getHWContext().getRegister();
        reg.setRegisterBus(*FindRegisterBus(segmentNo));

        // WORDN - 2 [ 0:(1 word), 1:(2 words), 2:(3 words), 3 (4 words) ]
        // BITN  - 72 channels one-to-one mapping

        size_t map_idx = 0;
        reg.write(DCM_MAP_P,
                  DCM_MAP_P_WORDN_WE
                  | ( (DCM_MAP_P_WORDN & (2<< DCM_MAP_P_WORDN_OFFSET))  )
                  | DCM_MAP_P_BITN_WE
                  | (map_idx & DCM_MAP_P_BITN) );

        for (; map_idx < 72; map_idx++)
        {
            reg.write(DCM_MAP,  (DCM_MAP_EN | (map_idx & DCM_MAP_SEL)));
        }
    }

    // Load HWSortMap
    void HWSegmentAccess::LoadMap(const HWSortMap& hwSortMap)
    {
        if (hwSortMap.size() > 0)
        {
            Register &reg = TesterBusIf().getThreadInfo().getHWContext().getRegister();
            reg.setRegisterBus(*FindRegisterBus(segmentNo));

            const size_t map_size = hwSortMap.size();
            size_t numWordsPerVector =  (map_size + bits_per_int - 1) / bits_per_int;

            ResetMap();

            size_t map_idx = 0;    
            // set word
            reg.write(DCM_MAP_P,
                      DCM_MAP_P_WORDN_WE
                      | ( (DCM_MAP_P_WORDN & ((numWordsPerVector-1)<< DCM_MAP_P_WORDN_OFFSET))  )
                      | DCM_MAP_P_BITN_WE
                      | (map_idx & DCM_MAP_P_BITN) );

            // set bits
            for (; map_idx < map_size; map_idx++)
            {
                reg.write(DCM_MAP,  hwSortMap[map_idx]);
            }
        }
    }

    // Load
    void HWSegmentAccess::LoadData(const LoadCaptureData& loadData)
    {
    }

    // Wait
    bool HWSegmentAccess::WaitForCapture() const
    {   
        bool isBusy = true;

        UTL_PROPERTY_MANAGER *PM = NULL;
        UTL_DRIVER_MANAGER *DM = UTL_DRIVER_MANAGER::GetDriverManager();
        if (DM) {
            PM = DM -> GetPropertyManager(DIGITAL_NAME);
        }
        if (!DM || !PM) {
            return (isBusy);
        }

        FloatS captCompleteTimeout;
        PM->GetProperty(DIGITAL_PR_TIMEOUT, captCompleteTimeout);

	CpuTickTime timeStart;
        double timeElapsed(CpuTickTime().time(timeStart));

        Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
        Register &reg = TesterBusIf().getThreadInfo().getHWContext().getRegister();
        reg.setRegisterBus(*FindRegisterBus(segmentNo));       

        Core::HwStatus::TagPtr tag(reg.getTag(0)); // setResource must be called prior
        tag->append(Core::HwStatus::Event(reg.getStatusItem("CSC_BUSY"), Core::HwStatus::IsClear), (int)(captCompleteTimeout*1e6)); 
        hwc.usDelay() |= tag.get();

        isBusy = reg.getStatusItem("CSC_BUSY")->isSet();     
        if (isBusy) {
            hwc.usDelay().wait(); // wait for clear of run_en bit (pat not busy)
            isBusy = reg.getStatusItem("CSC_BUSY")->isSet();        
        }
        return (isBusy);
    }

    // ReadCaptureWordCount
    size_t HWSegmentAccess::ReadCaptureWordCount() const
    {
        Register &reg = TesterBusIf().getThreadInfo().getHWContext().getRegister();
        reg.setRegisterBus(*FindRegisterBus(segmentNo));

        return reg.read(CSC_DATA) & CSC_DATA_VAL;
    }

    // Read (optimized)
    void HWSegmentAccess::Read_optimized(unsigned int* dataPtr, unsigned int numUserWords, unsigned int sizePerUserWord) const
    {
        //std::cout << "HWSegmentAccess::Read_optimized()" << std::endl;
        Register &reg = TesterBusIf().getThreadInfo().getHWContext().getRegister();


        // loop to recover from dma interrupt
        long long TryLimit = 3;
        for (int tryCount(TryLimit); tryCount > 0; ) {
            try {
                reg.setRegisterBus(*FindRegisterBus(segmentNo));
                
                numUserWords = min (numUserWords, reg.read(CSC_DATA) & CSC_DATA_VAL);
                
                reg.write(DCM_MAP_P, (DCM_MAP_P_VEC_DATA_MD_WE | DCM_MAP_P_VEC_DATA_MD));  
                reg.write(CLC_PTR, (CLC_PTR_DATA_MD | 0x0) );
                //reg.write(CLC_CSR, CLC_CSR_FLUSH_NOW);
                
                unsigned int totalBytes(numUserWords * sizePerUserWord * sizeof(unsigned int));
                Cosmos::ArrayOfInt darr((int*)&dataPtr[0], (totalBytes/sizeof(unsigned int)), false);
                
                reg.dmaRead(CLC_DAT_0, darr);
                tryCount = 0; // Good dma, terminate try loop.
            }
            catch (LTXC::Cosmos::DmaInterrupt& err) {
                if (--tryCount <= 0) {
                    err.prependDetail("DmaInterupt retried "+std::to_string(TryLimit)+" times", true);
                    throw err;
                }
            }
          Cosmos::BaseException::clearException();
        }
    }

    // Read
    void HWSegmentAccess::Read(CaptureCache& captureCache) const
    {
        //std::cout << "HWSegmentAccess::Read()" << std::endl;
        Register &reg = TesterBusIf().getThreadInfo().getHWContext().getRegister();

        // loop to recover from dma interrupt
        long long TryLimit = 3;
        for (int tryCount(TryLimit); tryCount > 0; ) {
            try {
                reg.setRegisterBus(*FindRegisterBus(segmentNo));
                
                reg.write(DCM_MAP_P, (DCM_MAP_P_VEC_DATA_MD_WE | DCM_MAP_P_VEC_DATA_MD));
                reg.write(CLC_PTR, (CLC_PTR_DATA_MD | 0x0) );
                //reg.write(CLC_CSR, CLC_CSR_FLUSH_NOW);
                
                reg.dmaRead(CLC_DAT_0, captureCache);
                tryCount = 0; // Good dma, terminate try loop.
            }
            catch (LTXC::Cosmos::DmaInterrupt& err) {
                if (--tryCount <= 0) {
                    err.prependDetail("DmaInterupt retried "+std::to_string(TryLimit)+" times", true);
                    throw err;
                }
            }
            Cosmos::BaseException::clearException();
        }
    }

    // Read (raw data)
    void HWSegmentAccess::ReadRawData(CaptureCache& captureCache) const
    {
        Register &reg = TesterBusIf().getThreadInfo().getHWContext().getRegister();

        // loop to recover from dma interrupt
        long long TryLimit = 3;
        for (int tryCount(TryLimit); tryCount > 0; ) {
            try {
                reg.setRegisterBus(*FindRegisterBus(segmentNo));
                
                std:: cout << "CSC_DATA_PTR=" << (reg.read(CSC_DATA_PTR)) << std::endl;
                
                reg.write(CLC_PTR, 0x0 | CLC_PTR_DATA_MD);
                //reg.write(CLC_CSR, CLC_CSR_FLUSH_NOW);
                
                // reads raw data 20 (32 bit) read for each instruction (1 instrn = 8 user vectors)
                // MemCh3[v7:v0], MemCh2[v7:v0], MemCh1[v7:v0], MemCh0[v7:v0]
                // ...
                // MemCh71[v7:v0], MemCh70[v7:v0], MemCh69[v7:v0], MemCh68[v7:v0]
                // need to check the behavior in new FW
                reg.dmaRead(CLC_DAT_1, captureCache);
                
                tryCount = 0; // Good dma, terminate try loop.
            }
            catch (LTXC::Cosmos::DmaInterrupt& err) {
                if (--tryCount <= 0) {
                    err.prependDetail("DmaInterupt retried "+std::to_string(TryLimit)+" times", true);
                    throw err;
                }
            }
            Cosmos::BaseException::clearException();
        }

        reg.write(CLC_PTR, 0x0 | CLC_PTR_DATA_MD);
    }

    // Dump the contents of the Segment Access object
    void HWSegmentAccess::Dump() const
    {
        INDENT(2);
        dprintf("HWSegmentAccess {\n");
        {
            INDENT(2);
            dprintf("channelsPerSegment = %4d\n", channelsPerSegment);
            dprintf("numReadsPerVector = %4d\n",numReadsPerVector);
            dprintf("type = %4d\n",type);
            dprintf("segmentNo = %4d\n",segmentNo);
        }
        dprintf("}\n");
    }

    /////////////////////////////////////////////////////////////////////////////////
    // MP_DSPCAPT::SimSegmentAccess
    /////////////////////////////////////////////////////////////////////////////////

    // Class constructor.
    SimSegmentAccess::SimSegmentAccess(uint32_t segmentNo) :
            SegmentAccess(segmentNo, SIMULATOR),
            hwSegmentAccess(segmentNo),
            hwSortMap(),
            loadData(),
            numWords(0),
            sizePerWord(numReadsPerVector),
            dmaReadRate(300e6),
            simulateDelays(true)
    {
    }

    // Class destructor.
    SimSegmentAccess::~SimSegmentAccess()
    {
        hwSortMap.clear();
        loadData.clear();
    }

    // SimSegmentAccess::Reset
    void SimSegmentAccess::Reset()
    {
        hwSegmentAccess.Reset();
        hwSortMap.clear();
        loadData.clear();
        numWords = 0;
        sizePerWord = numReadsPerVector;
    }

    // SimSegmentAccess::Start
    void SimSegmentAccess::Start(size_t numWords)
    {
        hwSegmentAccess.Start(numWords);
        this->numWords = numWords;
    }

    // SimSegmentAccess::ResetMap
    void SimSegmentAccess::ResetMap()
    {
        hwSegmentAccess.ResetMap();
    }

    // SimSegmentAccess::LoadDefaultMap
    void SimSegmentAccess::LoadDefaultMap()
    {
        hwSegmentAccess.LoadDefaultMap();
    }

    // SimSegmentAccess::LoadMap
    void SimSegmentAccess::LoadMap(const HWSortMap& hwSortMap)
    {
        hwSegmentAccess.LoadMap(hwSortMap);
        this->hwSortMap = hwSortMap;
        sizePerWord = (hwSortMap.size() + bits_per_int - 1) / bits_per_int;
    }

    // SimSegmentAccess::LoadData
    void SimSegmentAccess::LoadData(const LoadCaptureData& loadData)
    {
        hwSegmentAccess.LoadData(loadData);
    	this->loadData = loadData;
    }

    // SimSegmentAccess::WaitForCapture
    bool SimSegmentAccess::WaitForCapture() const
    {
        size_t dest_size = numWords;
        size_t src_size = loadData.size();
        size_t dest_num_bits = hwSortMap.size();

        if (simulateDelays)
        {
            StopWatch::delay(15 * 15e-6 + ((double) dest_size * sizeof(uint32_t)) / dmaReadRate);
        }
        return false;
    }

    // SimSegmentAccess::ReadCaptureWordCount
    size_t SimSegmentAccess::ReadCaptureWordCount() const
    {
        size_t hwNumWords = hwSegmentAccess.ReadCaptureWordCount();
        return numWords;
    }

    // SimSegmentAccess::ReadOptimized
    void SimSegmentAccess::Read_optimized(unsigned int* dataPtr, unsigned int numUserWords, unsigned int sizePerUserWord) const
    {
        size_t num_bits_enabled = hwSortMap.size();
        size_t num_reads_enabled = (hwSortMap.size() + bits_per_int - 1)/bits_per_int;

        for (size_t bit_idx = 0; bit_idx < num_bits_enabled; bit_idx++)
        {
            if (hwSortMap[bit_idx] & DCM_MAP_EN)
            {
                unsigned int mem_channel = hwSortMap[bit_idx] & DCM_MAP_SEL;

                for (size_t word_idx = 0; word_idx<numWords; word_idx++)
                {
                    if (loadData[word_idx * numReadsPerVector + (mem_channel / bits_per_int)] & (1 << (mem_channel % bits_per_int)))
                    {
                        dataPtr[word_idx * num_reads_enabled + (bit_idx / bits_per_int)] |= (1 << (bit_idx % bits_per_int));
                    }
                }
            }
        }
    }
        
    // SimSegmentAccess::Read
    void SimSegmentAccess::Read(CaptureCache& captureCache) const
    {
        hwSegmentAccess.Read(captureCache);

        size_t num_bits_enabled = hwSortMap.size();
        size_t num_reads_enabled = (hwSortMap.size() + bits_per_int - 1)/bits_per_int;

        for (size_t bit_idx = 0; bit_idx < num_bits_enabled; bit_idx++)
        {
            if (hwSortMap[bit_idx] & DCM_MAP_EN)
            {
                unsigned int mem_channel = hwSortMap[bit_idx] & DCM_MAP_SEL;

                for (size_t word_idx = 0; word_idx<numWords; word_idx++)
                {
                    if (loadData[word_idx * numReadsPerVector + (mem_channel / bits_per_int)] & (1 << (mem_channel % bits_per_int)))
                    {
                        captureCache[word_idx * num_reads_enabled + (bit_idx / bits_per_int)] |= (1 << (bit_idx % bits_per_int));
                    }
                }
            }
        }

    }

    // SimSegmentAccess::ReadRawData
    void SimSegmentAccess::ReadRawData(CaptureCache& captureCache) const
    {
    }

    //  SimSegmentAccess::Dump
    void SimSegmentAccess::Dump() const
    {
        INDENT(2);
        dprintf("SimSegmentAccess {\n");
        {
            INDENT(2);
            hwSegmentAccess.Dump();
            dprintf("channelsPerSegment = %4d\n", channelsPerSegment);
            dprintf("numReadsPerVector = %4d\n",numReadsPerVector);
            dprintf("type = %4d\n",type);
            dprintf("segmentNo = %4d\n",segmentNo);
            dprintf("numWords = %4d\n", numWords);
            dprintf("sizePerWord = %4d\n", sizePerWord);
            dprintf("dmaReadRate = %4d\n", dmaReadRate);
            dprintf("simulatedDelays = %4d\n", simulateDelays);
            hwSortMap.Dump();
            loadData.Dump();
        }
        dprintf("}\n");
    }
}
