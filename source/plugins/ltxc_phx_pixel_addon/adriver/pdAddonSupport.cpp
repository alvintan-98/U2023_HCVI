/*************************************************************************\
* (c) Copyright 2018-2018, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/
#include "pdAddonSupport.h"
#include "dev/UTLBurstSupport.h"
#include "testerbus/resource/SiteHelper.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "testerbus/resource/SiteRsrcIter.h"
#include "dev/UTLDriverSupport.h"
#include "XDB/Phoenix/derived/registers/PHX_PD1.h"
#include "testerbus/manager/TesterBusIf.h"  // isSimMode()
#include <cmath>

using namespace LTXC;
using namespace LTXC::PHX_PD1::SEG1::PDIG;
using namespace PixelAddon;
using namespace std;

// Uncomment define to enable Region_Timers
// #define DEBUG_PERFORMANCE

// *****************************************************************************
// Support classes
// Implementation for all supported classes
// *****************************************************************************
// ------------------------------------------------------------------------
namespace {
    // DebugDump() output assistant
    const char* Indent(int indent)
    {
        int spaces(indent < 0 ? 0 : indent*4);
        static char buffer[257];
        if (spaces > 256) spaces = 256;
        memset(buffer, ' ', spaces);
        buffer[spaces] = '\0';
        return buffer;
    }
    //////////////////////////////////////////////////////////////
    // PD Addon Section
    //////////////////////////////////////////////////////////////
    static const int NUM_SEGMENTS_PER_BOARD = 1;
    static const int NUM_WORDS_PER_VECTOR = 20;   // 2 bits/channel--> 320channels needs 640bits = 640/32 = 20 words
    static const int PP_VECTOR_MEMORY_SIZE = 20480; // 1K of 20 32-bits word   
    const double CMP_VAL_LSB = 312.5e-6;   // must be the same as PD_MEASURE_SAMPLE_LSB defined in pd.h

    unsigned int encodeDAC(double dac_value, double dac_lsb) {
        return (round(dac_value / dac_lsb));
    }   
    
    double decodeADC(int adc_value, double adc_lsb) {
         return ((signed short)adc_value * adc_lsb);
    }  
}

namespace PixelAddon {                
    std::map<std::pair<int /* slot */, int /* channel */>, int /* volVal */> PdAddSupport::PixelVolCache;
    std::map<std::pair<int /* slot */, int /* channel */>, int /* vohval */> PdAddSupport::PixelVohCache;
    int PD2HWType = -1;
    int PD1HWType = -1;

    class PDPatternAllocator : public UTLMTDPatAllocator {
        public:
    
            // get singleton instance
            static PDPatternAllocator *Instance();
    
            bool AllocPattern(const utl_IPinML& pins, int pid, unsigned int size);
            // Get location and length for a specified pattern id (pid).  Also returns the pins supplied
            // when the pattern region was allocated.
            bool GetPatternInfo(int pid, unsigned int &location, unsigned int &length);
    
            // Find a pattern id for a given physical location on a given tester channel (pin).
            // Also returns the address offset into the pattern region containing the given location.
            // In an MTD application, the same location address may be contained within more than one memory
            // region.  The tester channel (pin) is required to distinguish between memory regions.
            // using UTLMTDPatAllocator::FindPid;
            // int FindPid(const utl_PinSRec& pin, unsigned int location, unsigned int &offset) const;
    
            // allocate a new pid; guarenteed to be unique for this type driver
            int AllocPid();
    
            // free a pid for reuse
            void FreePid(int pid);
    
            // Static API
            // convert between the number of user Patterns in the memory and the number of memory words 
            // required to store the sequence Pattern in PD memory
            static int convertVectorsToMemoryLocations (int vectors);
            static int convertMemoryLocationsToVectors (int memoryLocations);
    
            using UTLMTDPatAllocator::GetLargestFreeSize;
            unsigned int GetLargestFreeSize(const utl_IPinML& pins) const;
    
            void DebugDump(FILE* fp, int indent) const;
    
            void LoadPDSegmentIds(std::vector<unsigned int>& segIds, std::vector<unsigned int>& phySizePerSegment);
    
        private:
    
            // singleton
            PDPatternAllocator();
            ~PDPatternAllocator();
    
            // no copies or assignments
            //  PDPatternAllocator(const PDPatternAllocator &);
            //  PDPatternAllocator &operator= (const PDPatternAllocator &);
    
            void GetSegmentIds(const utl_IPinML& iPins, std::vector<unsigned int>& segmentIds) const;
            // int GetGlobalSegmentId(unsigned int segId) const;
    
            std::vector<int> m_freePidStack;
            int m_nextFreePid;
            std::vector<unsigned int> m_UsedSegIds;
    };
    
    // ------------------------------------------------------------------------------------------------
    //                                      Class PDPatternExec
    // One instance per uniquely named burst
    // ------------------------------------------------------------------------------------------------
    
    class PDPatternExec {
    public:
        PDPatternExec(const char *patternName, const utl_IPinML& iPins, unsigned int numVecs);    
    
        ~PDPatternExec();
        const LTXC::Core::Resource& getAllocatedResources() const { return _allocatedResources; }
        const LTXC::Core::Resource& getCaredResources() const { return _caredResources; }
        const int getAllocatedPinPgid() { return _allocatedPinPgid; }
        const UTL::PinML getPins() const;
        const unsigned int getStartLoadAddr() { return _hwStartLoadAddr; }
        const unsigned int getNumVecs() { return _numVecs; }
        void loadPattern(const utl_IPinML &iPins, UnsignedS2D patternData);    
        bool isEnable() { return _patEnable; }
        void enablePat(const utl_IPinML &iPins);
        void disablePat();
        void collectFail();
        void DebugDump(FILE* fp, int indent);
        LTXC::Core::Resource &getFailResources() { return _failResources; }        
        LTXC::Core::Resource &getFailResourcesByAddrOffset(unsigned int addr) { return _failResourcesByAddrOffset[addr]; }
        unsigned int &getFirstFailAddressOffsetForResource(int rscNum) { return _firstFailAddrOffsetForResource[rscNum]; }
        int getFailStateByResourcesAndAddrOffset(unsigned int addr, int rscNum) { return _failStateByResourcesAndAddrOffset[std::make_pair(addr, rscNum)]; }
    private:
        int               _patId;
        unsigned int      _hwStartLoadAddr;             
        const std::string _patName;
        unsigned int      _numVecs;
        int               _allocatedPinPgid;
        LTXC::Core::Resource _allocatedResources, _caredResources;
        bool              _patEnable;
        bool              _collectFailDone;
        LTXC::Core::Resource _failResources;
        std::map<int, unsigned int> _firstFailAddrOffsetForResource;
        std::map<unsigned int, LTXC::Core::Resource> _failResourcesByAddrOffset;
        std::map<std::pair<unsigned int /* failAddr */, int /* failRscNum */>, int /* State */> _failStateByResourcesAndAddrOffset;
        
    };
           
    // ------------------------------------------------------------------------------------------------
    //                                      Class PDPatternExecMgr
    // Singleton class that creates / delivers instances of PDPatternExec for a given burstId
    // ------------------------------------------------------------------------------------------------
    
    class PDPatternExecMgr {
    public:
        ~PDPatternExecMgr();
    
        // Return pointer to singleton
        static PDPatternExecMgr* getInstance();
        bool allocatePattern(const StringS& patternName, const utl_IPinML& iPins, unsigned int numVecs);
    
        // Return the pointer to a PDPatternExec object for the pattern name
        PDPatternExec* findPattern(const StringS& patternName);
        void deletePattern (const StringS &patternName);
        const std::string &getLastExecPattern() { return _lastExecPat; }
        void setLastExecPattern(const char *patName);
        void DebugDump(FILE* fp, int indent); 
    private:
        PDPatternExecMgr() : _lastExecPat("") {};
        static PDPatternExecMgr* _instance;
        std::string _lastExecPat;
        std::map<std::string, PDPatternExec*>   _patternExecs;          // indexed by patternName
    };
}

// *****************************************************************************
// PDPatternAllocator.cpp
// PD sequence Pattern allocator

// ---------------------------------------------------------------------------

PDPatternAllocator::
PDPatternAllocator() : UTLMTDPatAllocator(), 
    m_freePidStack(),
    m_nextFreePid(0),
    m_UsedSegIds()
{
    bool isSim = LTXC::Core::TesterBusIf().isSimMode();
    std::vector<unsigned int> segIds;
    std::vector<unsigned int> phySizePerSegment;
    LoadPDSegmentIds(segIds, phySizePerSegment);
    ConfigureLicensing(isSim, segIds, segIds, phySizePerSegment, NUM_SEGMENTS_PER_BOARD);
}

// ---------------------------------------------------------------------------

PDPatternAllocator::~PDPatternAllocator()
{
    // Intentionally left blank
}


// ---------------------------------------------------------------------------

PDPatternAllocator *PDPatternAllocator::Instance()
{
    static PDPatternAllocator *MyInstance = new PDPatternAllocator();
    return MyInstance;
}

// ---------------------------------------------------------------------------

// Static API
// convert the number of user vectors to memory words required to store in Pixel compare pattern memory
int PDPatternAllocator::convertVectorsToMemoryLocations (int size)
{

#ifdef DEBUG_PERFORMANCE
    Region_Timer rt( "convertVectorsToMemoryLocations", __FILE__, __LINE__, 0 );
#endif // DEBUG_PERFORMANCE

    // each channel need 2bits compare data, so 1 user vector requires 20 32-bits words in hw
    int memoryLocations = size * NUM_WORDS_PER_VECTOR;
    return memoryLocations;
}

// ---------------------------------------------------------------------------

// Static API
// convert the number of memory words required to store the compare data to the number user vectors 
int PDPatternAllocator::convertMemoryLocationsToVectors(int memoryLocations)
{

#ifdef DEBUG_PERFORMANCE
    Region_Timer rt( "PDPatternAllocator::convertMemoryLocationsToVectors", __FILE__, __LINE__, 0 );
#endif // DEBUG_PERFORMANCE

    int numVectors = (memoryLocations + (NUM_WORDS_PER_VECTOR - 1)) / NUM_WORDS_PER_VECTOR;
    return numVectors;
}

// ---------------------------------------------------------------------------

void PDPatternAllocator::LoadPDSegmentIds(std::vector<unsigned int>& segIds, std::vector<unsigned int>& phySizePerSegment)
{

#ifdef DEBUG_PERFORMANCE
    Region_Timer rt( "PDPatternAllocator::LoadPDSegmentIds", __FILE__, __LINE__, 0 );
#endif // DEBUG_PERFORMANCE

    segIds.clear();
    phySizePerSegment.clear();

    // Add all PD
    const Core::SitelessHwResource &pdRsrcs = GetAllPixelResources();
    for (LTXC::Core::SegmentRsrcIter segItr(pdRsrcs); !segItr.atEnd(); ++segItr) {
        int id = segItr.getRegisterBus().getUid();
        segIds.push_back(id);
        phySizePerSegment.push_back(PP_VECTOR_MEMORY_SIZE);
    }
}

// ---------------------------------------------------------------------------

void PDPatternAllocator::GetSegmentIds(const utl_IPinML& iPins, std::vector<unsigned int>& segmentIds) const
{

#ifdef DEBUG_PERFORMANCE
    Region_Timer rt( "PDPatternAllocator::GetSegmentIds", __FILE__, __LINE__, 0 );
#endif // DEBUG_PERFORMANCE

    segmentIds.clear();
    // Iterate through all active sites segments for iPins
    for (LTXC::Core::SegmentRsrcIter segIter(iPins.GetFilteredTesterBusResource()); !segIter.atEnd(); ++segIter) {
        unsigned int segmentId = segIter.getRegisterBus().getUid();
        segmentIds.push_back(segmentId);
    }
}

// ---------------------------------------------------------------------------

bool PDPatternAllocator::AllocPattern(const utl_IPinML& pins, int pid, unsigned int numVectors)
{

#ifdef DEBUG_PERFORMANCE
    Region_Timer rt( "PDPatternAllocator::AllocPattern", __FILE__, __LINE__, 0 );
#endif // DEBUG_PERFORMANCE

    GetSegmentIds(pins, m_UsedSegIds);
    return UTLMTDPatAllocator::AllocPattern(m_UsedSegIds, PDPatternAllocator::convertVectorsToMemoryLocations(numVectors), pid, 1, false, 0);
}

// ---------------------------------------------------------------------------

// Get location and length for a specified pattern id (pid).  Also returns the pins supplied
// when the pattern region was allocated.
bool PDPatternAllocator::GetPatternInfo(int pid, unsigned int &locationWords, unsigned int &lengthWords)
{

#ifdef DEBUG_PERFORMANCE
    Region_Timer rt( "PDPatternAllocator::GetPatternInfo", __FILE__, __LINE__, 0 );
#endif // DEBUG_PERFORMANCE

    std::vector<unsigned int> segmentIds;       // unused
    bool status = UTLMTDPatAllocator::GetPatternInfo(pid, locationWords, lengthWords, segmentIds);
    return (status);
}

// ---------------------------------------------------------------------------

// Find a Pattern id for a given physical location on a given segment.
// Also returns the address offset into the pattern region containing the given location.
// In an MTD application, the same location address may be contained within more than one memory
// region.  The tester channel (pin) is required to distinguish between memory regions.
// int PDPatternAllocator::FindPid(const utl_PinSRec& pin,  unsigned int location, unsigned int &offset) const
// {
//     unsigned int segId = pin.GetTesterBusResourceItem().getRegisterBus().getUid();
//     return FindPid(segId, location, offset);
// }

// ---------------------------------------------------------------------------

// get largest total number of free vectors across segments
unsigned int PDPatternAllocator::GetLargestFreeSize(const utl_IPinML& pins) const
{

#ifdef DEBUG_PERFORMANCE
    Region_Timer rt( "int PDPatternAllocator::GetLargestFreeSize", __FILE__, __LINE__, 0 );
#endif // DEBUG_PERFORMANCE

    std::vector<unsigned int> segmentIds;
    GetSegmentIds(pins, segmentIds);
    unsigned int freeSize = 0;
    for (std::vector<unsigned int>::const_iterator itr = segmentIds.begin(); itr != segmentIds.end(); ++itr) {
        unsigned int segFreeSize = GetLargestFreeSize(*itr);
        if (freeSize < segFreeSize) {
            freeSize = segFreeSize;
        }
    }
    return (freeSize);
}

// ---------------------------------------------------------------------------

// allocate a new pid; guaranteed to be unique for this type driver
int PDPatternAllocator::AllocPid()
{

#ifdef DEBUG_PERFORMANCE
    Region_Timer rt( "PDPatternAllocator::AllocPid", __FILE__, __LINE__, 0 );
#endif // DEBUG_PERFORMANCE

    int pid;
    if (! m_freePidStack.empty() ) {
        pid = m_freePidStack.back();
        m_freePidStack.pop_back();
    } else {
        pid = m_nextFreePid++;
    }
    return pid;
}

// ---------------------------------------------------------------------------

// free a pid for reuse
void PDPatternAllocator::FreePid(int pid)
{
    m_freePidStack.push_back(pid);
}

// ---------------------------------------------------------------------------

void PDPatternAllocator::DebugDump(FILE* fp, int indent) const
{
    fprintf(fp, "%sStart of PDPatternAllocator::DebugDump()\n", Indent(indent));
    fprintf(fp, "%sm_freePidStack.size() = %ld\n", Indent(indent+1), m_freePidStack.size());
    fprintf(fp, "%s[ ", Indent(indent+2));
    for (std::vector<int>::const_iterator citer = m_freePidStack.begin(); citer != m_freePidStack.end(); ++citer) {
        fprintf(fp, "%d, ", *citer);
    }
    fprintf(fp, "]\n");
    fprintf(fp, "%sm_nextFreePid = %d\n", Indent(indent+1), m_nextFreePid);
    fprintf(fp, "%sm_UsedSegIds.size() = %ld\n", Indent(indent+1), m_UsedSegIds.size());
    fprintf(fp, "%s[ ", Indent(indent+2));
    for (std::vector<unsigned int>::const_iterator citer = m_UsedSegIds.begin(); citer != m_UsedSegIds.end(); ++citer) {
        fprintf(fp, "%d, ", *citer);
    }
    fprintf(fp, "]\n");
    UTLMTDPatAllocator::DebugDump(fp, indent+1);
    fprintf(fp, "%sEnd of PDPatternAllocator::DebugDump()\n", Indent(indent));
}

// *****************************************************************************
//      PdAddon Support class implementation
//      Description:
//              Support functions test for pixel addon
// *****************************************************************************


///////////////////////////////////////////////////////////////////////////////////////////////////////
// ------------------------------------------------------------------------------------------------
//                                      Class PDPatternExecMgr (done)
// Singleton class that creates / delivers instances of PDPatternExec for a given burstId
// ------------------------------------------------------------------------------------------------

PDPatternExecMgr* PDPatternExecMgr::_instance = NULL;


PDPatternExecMgr::
~PDPatternExecMgr()
{
    for (std::map<std::string, PDPatternExec *>::iterator iter = _patternExecs.begin(); iter != _patternExecs.end(); ++iter) {
        delete (*iter).second;
    }
}

// Return pointer to singleton
PDPatternExecMgr* PDPatternExecMgr::getInstance()
{
    if (_instance == NULL) {
        _instance = new PDPatternExecMgr();
    }
    
    return _instance;
}

// Return the status of allocation: false if patternName is already allocated, or if not enough memory
bool PDPatternExecMgr::allocatePattern(const StringS& patternName, const utl_IPinML& iPins, unsigned int numVecs)
{

#ifdef DEBUG_PERFORMANCE
    Region_Timer rt( "PDPatternExecMgr::allocatePattern", __FILE__, __LINE__, 0 );
#endif // DEBUG_PERFORMANCE

    std::map<std::string, PDPatternExec *>::iterator iter = _patternExecs.find((const char *)patternName);
    if (iter == _patternExecs.end()) {
        PDPatternExec* patExec = new PDPatternExec(patternName, iPins, numVecs);
        if (patExec) {
            _patternExecs[(const char *)patternName] = patExec;
            return true;
        }
    }
    return false;
}

// ---------------------------------------------------------------------------

void PDPatternExecMgr::DebugDump(FILE* fp, int indent)
{
    fprintf(fp, "%sStart of PDPatternExecMgr::DebugDump()\n", Indent(indent));
    fprintf(fp, "%s_lastExecPat = %s\n", Indent(indent+1), _lastExecPat.c_str());
    fprintf(fp, "%s_patternExecs.size() = %ld\n", Indent(indent+1), _patternExecs.size());
    fprintf(fp, "%s[ ", Indent(indent+2));
    std::map<std::string, PDPatternExec *>::iterator iter = _patternExecs.begin();
    for (; iter != _patternExecs.end(); ++iter) {
        PDPatternExec *patExec = (*iter).second;
        patExec->DebugDump(fp, indent+1);              
    }
    fprintf(fp, "]\n");
    fprintf(fp, "%sEnd of PDPatternExecMgr::DebugDump()\n", Indent(indent));
}

// find the a pattern with this name, if any
PDPatternExec *PDPatternExecMgr::findPattern (const StringS &patName)
{

#ifdef DEBUG_PERFORMANCE
    Region_Timer rt( "*PDPatternExecMgr::findPattern ", __FILE__, __LINE__, 0 );
#endif // DEBUG_PERFORMANCE

    std::map<std::string, PDPatternExec *>::iterator itr = _patternExecs.find ((const char *)patName);
    if (itr != _patternExecs.end ()) {
        return (itr -> second);
    }
    return (NULL);
}
// ---------------------------------------------------------------------------
// remove the pattern with this name.
void PDPatternExecMgr::deletePattern (const StringS &patternName)
{

#ifdef DEBUG_PERFORMANCE
    Region_Timer rt( "PDPatternExecMgr::deletePattern ", __FILE__, __LINE__, 0 );
#endif // DEBUG_PERFORMANCE

    std::map<std::string, PDPatternExec *>::iterator itr = _patternExecs.find ((const char *)patternName);
    if (itr != _patternExecs.end ()) {
        PDPatternExec *pat = itr -> second;
        // remove the pattern itself
        delete (pat);
        pat = NULL;
        _patternExecs.erase (itr);
    }
}

void PDPatternExecMgr::setLastExecPattern(const char *patName)
{
    _lastExecPat = patName;
}
      

// ------------------------------------------------------------------------------------------------
//                                      Class PDPatternExec
// ------------------------------------------------------------------------------------------------

PDPatternExec::
PDPatternExec(const char *patternName, const utl_IPinML& iPins, unsigned int numVecs) :
    _patName(patternName),
    _patId(-1),
    _numVecs(0),
    _hwStartLoadAddr(0),
    _patEnable(false),
    _allocatedPinPgid(-1),
    _collectFailDone(false)
{

#ifdef DEBUG_PERFORMANCE
    Region_Timer rt( "PDPatternExec::PDPatternExec", __FILE__, __LINE__, 0 );
#endif // DEBUG_PERFORMANCE

    // Allocate pattern memory for table.
    PDPatternAllocator* PDPatternAlloc = PDPatternAllocator::Instance();
    _patId = PDPatternAlloc->AllocPid();
    if (PDPatternAlloc->AllocPattern(iPins, _patId, numVecs) == false) {
        std::stringstream msg;
        msg << "Pixel Addon: PDPatternExec() -  Failed to allocate memory for pattern \"" << patternName << "\". "
            << "Needed to allocate pattern of " << numVecs << " vectors. "
            << "Largest remaining contiguous command size is " << PDPatternAllocator::convertMemoryLocationsToVectors(PDPatternAlloc->GetLargestFreeSize(iPins)) << ".";
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, msg.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
    }
    static const int numWordsPerVec = 20;
    unsigned int neededSize = numVecs * numWordsPerVec;
    unsigned int hwStartMemLocation = 0;
    if (PDPatternAlloc->GetPatternInfo(_patId, hwStartMemLocation, neededSize) == false) {
        std::stringstream msg;
        msg << "Pixel Addon: PDPatternExec() - Internal error: Unable to retrieve pattern memory information for pattern\"" << patternName << "\".";
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, msg.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
    }    
    _hwStartLoadAddr = PDPatternAllocator::convertMemoryLocationsToVectors(hwStartMemLocation);
    _numVecs = numVecs;
    _allocatedResources = iPins.GetFilteredTesterBusResource();
    _allocatedPinPgid = iPins.GetPgid();
}

PDPatternExec::
~PDPatternExec()
{
    if (_patId != -1) {
        // Deallocate pattern memory for table.
        PDPatternAllocator* patAlloc = PDPatternAllocator::Instance();
        if (patAlloc) {
            patAlloc->DeallocPattern(_patId);
            patAlloc->FreePid(_patId);
        }
        _patId = -1;
        _patEnable = false;
    }
    
}

// ---------------------------------------------------------------------------

void PDPatternExec::DebugDump(FILE* fp, int indent)
{
    fprintf(fp, "%sStart of PDPatternExec::DebugDump()\n", Indent(indent));
    fprintf(fp, "%s_patName           = %s\n", Indent(indent+1), _patName.c_str());
    fprintf(fp, "%s_patId             = %d\n", Indent(indent+1), _patId);
    fprintf(fp, "%s_numVecs           = %d\n", Indent(indent+1), _numVecs);
    fprintf(fp, "%s_hwStartLoadAddr   = %d\n", Indent(indent+1), _hwStartLoadAddr);
    fprintf(fp, "%s_patEnable         = %s\n", Indent(indent+1), _patEnable ? "TRUE" : "FALSE");
    fprintf(fp, "%s_collectFailDone   = %s\n", Indent(indent+1), _collectFailDone ? " TRUE" : "FALSE");
    fprintf(fp, "%s_allocatedPinPgid  = %d\n", Indent(indent+1), _allocatedPinPgid);
    fprintf(fp, "%s_allocatedResources = ", Indent(indent+1));
    std::cout << _allocatedResources << std::endl;
    fprintf(fp, "%s_caredResources = ", Indent(indent+1));
    std::cout << _caredResources << std::endl;
    
    fprintf(fp, "%s_failResources     = " , Indent(indent+1));
    std::cout << _failResources << std::endl;
    fprintf(fp, "%sFailing Resources By Addr:\n", Indent(indent+1));
     std::map<unsigned int, LTXC::Core::Resource>::const_iterator rsrcIter = _failResourcesByAddrOffset.begin();
    for ( ; rsrcIter != _failResourcesByAddrOffset.end(); ++rsrcIter) {
        fprintf(fp, "%sAddress %d: Resources = ", Indent(indent+2), rsrcIter->first);
        std::cout << rsrcIter->second << std::endl;
    }

    fprintf(fp, "%sFailing State By Resources and Addresss:\n", Indent(indent+1));
    std::map<std::pair<unsigned int /* failAddr */, int /* failRscNum */>, int /* State */>::const_iterator itr = _failStateByResourcesAndAddrOffset.begin();
    for (; itr != _failStateByResourcesAndAddrOffset.end(); ++itr) {
        std::pair<unsigned int, int> key = itr->first;
        if (itr->second != -1)
            fprintf(fp, "%sAddress = %d: Resource# %d:  state = 0x%.2X\n", Indent(indent+2),
                    key.first, key.second, itr->second);
    }
    fprintf(fp, "%sEnd of PDPatternExec::DebugDump()\n", Indent(indent));
}


void PDPatternExec::enablePat(const utl_IPinML &careiPins)
{

#ifdef DEBUG_PERFORMANCE
    Region_Timer rt( "PDPatternExec::enablePat", __FILE__, __LINE__, 0 );
#endif // DEBUG_PERFORMANCE

    _patEnable = true; 
    _collectFailDone = false;
    _failResources.clear();
    _failResourcesByAddrOffset.clear();
    _failStateByResourcesAndAddrOffset.clear();
    _caredResources = careiPins.GetFilteredTesterBusResource();
    Core::Register &reg = Core::HWContext::getCurrentThreadHWContext().getRegister();
    Core::Resource failChRes("PD_FAIL_CH"); 
    Core::SegmentRsrcIter segFailItr(failChRes); 
    for (Core::SegmentRsrcIter segItr(_caredResources /*_allocatedResources*/); !segItr.atEnd(); ++segItr)
    {
        const Core::ResourceId &rsrcId(segItr.currRegisterBus()->getRsrcId());
        reg.setResource(rsrcId); // Talk to all channels
        reg.write(FAIL_CNTR, 0);
        Core::Resource failChRsc("PD_FAIL_CH");
        failChRsc &= rsrcId; // mask with current slot rsrcs 
        reg.setResource(failChRsc);     
        reg.write(FAIL_CH, 0);
        reg.setResource(segItr.getFirstResourceItem());
        // disable CMPEN and reset GLBL_FAIL and CMP_ERR first, then reset start addr prior enable CMPEN
        reg.write(CMP_CSR, CMP_CSR_CMP_ERR | CMP_CSR_GLBL_FAIL);
        reg.write(CMP_MEM_P, (_hwStartLoadAddr & CMP_MEM_P_ADR));
        reg.write(CMP_VECT_CNT, 0);
        reg.write(FAIL_ADR, 0);
        reg.write(CMP_CSR, CMP_CSR_CMPEN_WE | CMP_CSR_CMPEN);
    }
        
}  


void PDPatternExec::disablePat()
{

#ifdef DEBUG_PERFORMANCE
    Region_Timer rt( "PDPatternExec::disablePat", __FILE__, __LINE__, 0 );
#endif // DEBUG_PERFORMANCE

    _patEnable = false; 
    Core::Register &reg = Core::HWContext::getCurrentThreadHWContext().getRegister();
    unsigned int regValue = CMP_CSR_CMPEN_WE | CMP_CSR_CMP_ERR | CMP_CSR_GLBL_FAIL;
    for (Core::SegmentRsrcIter segItr(_caredResources/*_allocatedResources*/); !segItr.atEnd(); ++segItr)
    {
        reg.setResource(segItr.getFirstResourceItem());
        reg.write(CMP_CSR, regValue );
    }
}   


const PinML PDPatternExec::getPins() const
{

#ifdef DEBUG_PERFORMANCE
    Region_Timer rt( "PinML PDPatternExec::getPins", __FILE__, __LINE__, 0 );
#endif // DEBUG_PERFORMANCE

    if (_allocatedPinPgid != -1)
        return UTL_GetPinMLFromPgid(_allocatedPinPgid);
	return UTL_VOID;
}

void PDPatternExec::loadPattern(const utl_IPinML &iPins, UnsignedS2D patternData)
{

#ifdef DEBUG_PERFORMANCE
    Region_Timer rt( "PDPatternExec::loadPattern", __FILE__, __LINE__, 0 );
#endif // DEBUG_PERFORMANCE

    static const int numChannelsPerWord = 16;
    static const int numWordsPerVec = 20;
    static const int mask = 0x3;
    static const int mapUserCharToHwCharTable[4] = { 3, 1, 0, 2 };  
    Core::Register &reg = Core::HWContext::getCurrentThreadHWContext().getRegister();
    int vecSize = patternData.GetSize(1);
    for (Core::SegmentRsrcIter segItr(iPins.GetFilteredTesterBusResource()); !segItr.atEnd(); ++segItr)
    {
        unsigned int vecData[vecSize][numWordsPerVec];
        memset(vecData, 0xffffffff, sizeof(unsigned int) * vecSize * numWordsPerVec);   // default to DONT CARE
        utl_IPinML segPins(iPins);
        segPins.FilterToTesterBusRsrc(*segItr);

        // fill up the data
        for (utl_IPinMLIter pinIter = segPins.Begin(); !pinIter.End(); ++pinIter) 
        {
            const utl_PinSRec &pinSrec = (*pinIter);
            int pinIndex = pinSrec.GetPinIndex();  
            unsigned int* VecPtr;
            unsigned int* endVecPtr;
            patternData[pinIndex].GetPointers(VecPtr, endVecPtr);

            
            int channel = pinSrec.GetBoardChannel();         // 0..319            
            int wordIndex = channel / numChannelsPerWord;    // 0..19
            int channelBit = (channel % numChannelsPerWord) * 2;             // 0, 2, 4, 6, 8, 10, 12, 14, 16, 18, 20..30
            int bitmask = mask << channelBit;            
//            std::cout << "channel = " << channel << " wordIndex = " << wordIndex << " channelBit = " << channelBit << std::endl;
            for (int vecIndex = 0; vecIndex < vecSize; ++vecIndex)
            {
                int data = mapUserCharToHwCharTable[VecPtr[vecIndex]]; 
                int dataIndex = vecIndex * wordIndex;       
                unsigned int newWord = vecData[vecIndex][wordIndex];
                newWord = (newWord & (~bitmask)) | (data << channelBit);
                vecData[vecIndex][wordIndex] = newWord;   
                             
            }
        }
        
//        for (int vecIndex = 0; vecIndex < vecSize; ++vecIndex) {
//            std::cout << "vec #" << vecIndex << std::endl;
//            for (int word = 0; word < 20; ++word)
//                std::cout << "  0x" << std::hex << vecData[vecIndex][word];
//            std::cout << std::endl;
//        }
        // write to hardware
        reg.setResource(segItr.getFirstResourceItem());
        reg.write(CMP_CSR, CMP_CSR_CMPEN_WE);
        reg.write(CMP_MEM_P, (_hwStartLoadAddr & CMP_MEM_P_ADR));
        Cosmos::ConstArrayOfInt data((int *)vecData, numWordsPerVec * vecSize, false);
        reg.dmaWrite(CMP_MEM, data);
    }
}

 
void PDPatternExec::collectFail()
{

#ifdef DEBUG_PERFORMANCE
    Region_Timer rt( "PDPatternExec::collectFail", __FILE__, __LINE__, 0 );
#endif // DEBUG_PERFORMANCE

    static const int maxWords = 10;  // each word contains32 channels
    static const int maxChannelsPerWord = 32; 
    if (!_collectFailDone) 
    {   
//        std::cout << " *********************  Collect Fail start " << std::endl;
        Core::Register &reg = Core::HWContext::getCurrentThreadHWContext().getRegister();
        Core::ResourceManager &rmgr(Core::ResourceManager::Reference());
        // Go through segments that contain cared resources
        for (Core::SegmentRsrcIter segItr(_caredResources); !segItr.atEnd(); ++segItr) 
        {
            // Just collect fail for valid Sites            
            if (segItr -> siteAny()) 
            {
                const LTXC::Cosmos::BitMask &segMask((*segItr).constructMask());
                int segmentId = segItr.getFirstResourceItem().getRegisterBus().getUid();
                const Core::ResourceId &rsrcId(segItr.currRegisterBus()->getRsrcId());
                Core::Resource failChRsc("PD_FAIL_CH");
                failChRsc &= rsrcId; // mask with current slot rsrcs 
                for (Core::RsrcItemIter rItr(failChRsc); !rItr.atEnd(); ++rItr) // go through all failch resource of this segment
                {
                    reg.setResource(*rItr);
                    unsigned int failDat = reg.read(FAIL_CH) & FAIL_CH_FAIL;
                    if (failDat) 
                    {
                        int firstRscNum = rItr.getFirstResourceItem().getRsrcNum();
                        for (int chIdx = 0; chIdx < maxChannelsPerWord; ++chIdx) 
                        {
                            int rscNum = firstRscNum + chIdx;
                            if ((failDat >> chIdx) & 0x1) // resource fail, record it
                            {
                                if (segMask[rscNum]) 
                                {  // resource does belong to cared pin                                
                                    Core::Resource rsrcItm(rmgr.getResourceId(rscNum));
                                    _failResources |= rsrcItm;
                                    reg.setResource(rsrcItm);
                                    unsigned int data = reg.read(FAIL_CNTR); 
                                    unsigned int failAddrOffset = (((data & FAIL_CNTR_FRST_ADR) >> FAIL_CNTR_FRST_ADR_OFFSET) - _hwStartLoadAddr);
                                    int failState = ((data & FAIL_CNTR_HLMX) >> FAIL_CNTR_HLMX_OFFSET) + 16; // indicate fail with 0x10 for bit 4:4
//                                    std::cout << "*** failAddrOffset = " << std::dec << failAddrOffset << " rscNum = " << rscNum << " failState = 0x" << std::hex << failState << std::endl;
                                    _failResourcesByAddrOffset[failAddrOffset] |= rsrcItm;
                                    _firstFailAddrOffsetForResource[rscNum] = failAddrOffset;
                                    _failStateByResourcesAndAddrOffset[std::make_pair(failAddrOffset, rscNum)] = failState;
                                }
                            }
                        }                                     
                    }
                }                    
            }
        }
        _collectFailDone = true;
    }
}

/////////////////////////////////////////////////////////////////////////////111//////////////////////////
// PdAddSupport implementation
///////////////////////////////////////////////////////////////////////////////////////////////////////

PdAddSupport::PdAddSupport() 
{
}

//double *PdAddSupport::PixelVohCache = 0;
//double *PdAddSupport::PixelVolCache = 0;

void PdAddSupport::InitCache()
{

#ifdef DEBUG_PERFORMANCE
    Region_Timer rt( "PdAddSupport::InitCache", __FILE__, __LINE__, 0 );
#endif // DEBUG_PERFORMANCE

      PixelVolCache.clear();
      PixelVohCache.clear();
      const Core::SitelessHwResource &pdRsrcs = GetAllPixelResources();
      for (Core::RsrcItemIter riter(pdRsrcs); !riter.atEnd(); ++riter) {
          int slot = riter.getSlotId();
          int channel = riter.getInstrRelativeId();
          PixelVolCache[std::make_pair(slot, channel)] = 0.0;
          PixelVohCache[std::make_pair(slot, channel)] = 0.0;
      }
}


void PdAddSupport::Cleanup()
{

#ifdef DEBUG_PERFORMANCE
    Region_Timer rt( "PdAddSupport::Cleanup", __FILE__, __LINE__, 0 );
#endif // DEBUG_PERFORMANCE

    PDPatternExecMgr *patMgr = PDPatternExecMgr::getInstance();
    if (patMgr) {
        delete patMgr;
        patMgr = 0;
    }
    PixelVohCache.clear();
    PixelVolCache.clear();
}

FloatM1D PdAddSupport::ValidateLevel(const utl_IPinML& iPins, const FloatM& level, FloatM1D &vMeasureRange, const std::string& levelStr) const
{

#ifdef DEBUG_PERFORMANCE
    Region_Timer rt( "PdAddSupport::ValidateLevel", __FILE__, __LINE__, 0 );
#endif // DEBUG_PERFORMANCE

    double Level;
    FloatM1D retLevel(iPins.GetNumPins(), 0.0);  
    
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        SITE site = *siteItr;
		// get pointer to measureVRange
		double *startRangePtr, *endRangePtr;
        double *startLevelPtr, *endLevelPtr;
		vMeasureRange[site].GetPointers(startRangePtr, endRangePtr);
		retLevel[site].GetPointers( startLevelPtr, endLevelPtr);
        
        for (utl_IPinMLIter piter = iPins.Begin(site); !piter.End(); ++piter)
        {
            int pinIndex = piter->GetPinIndex();            
            Level = level[site];
            double range = startRangePtr[pinIndex];
            
            if (piter->GetHardwareType() == PD2HWType)
            {
                if (Level < -10.0 || Level > 20.0)
                {
                    std::stringstream msg;
                    msg << "Pixel Addon: Set" << levelStr.c_str() << "() - Failed to Set" << levelStr.c_str() << "() for Pins \"" << piter->GetPinName() << "\". "
                        << levelStr.c_str() << " = " << Level << "V is out of range [-10.0V, 20.0V] for PD2x instrument." << std::endl;
                    std::cout << msg.str().c_str();
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);        
                    return UTL_VOID;
                }    
            } 
            else if (piter->GetHardwareType() == PD1HWType)
            {
                if (Level < -10.0 || Level > 10.0)
                {
                    std::stringstream msg;
                    msg << "Pixel Addon: Set" << levelStr.c_str() << "() - Failed to Set" << levelStr.c_str() << "() for Pins \"" << piter->GetPinName() << "\". "
                        << levelStr.c_str() << " = " << Level << "V is out of range [-10.0V, 10.0V] for PD1x instrument." << std::endl;
                    std::cout << msg.str().c_str();
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);        
                    return UTL_VOID;
                }    
            }
            if (Level > 10.0 && Level <= 20.0 && (range == PD_VRANGE_10V))
            {
                stringstream msg;
                msg << "Pixel Addon: Conflict measure voltage range was found when Set" << levelStr.c_str() << "() for Pins \"" << piter->GetPinName() << "\". "
                    << "Compare level " << levelStr.c_str() << " = " << Level << "V is out of the range [-10.0V, 10.0V] to match with requested 10.0V Measure Range.";
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
                return UTL_VOID;
            } 
            else if (Level >= -10.0 && Level < 0.0 && (range == PD_VRANGE_20V))
            {
                stringstream msg;
                msg << "Pixel Addon: Conflict measure voltage range was found when Set" << levelStr.c_str() << "() for Pins \"" << piter->GetPinName() << "\". "
                    << "Compare level " << levelStr.c_str() << " = " << Level << "V is out of the range [0.0V, 20.0V] to match with requested 20.0V Measure Range.";
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
                return UTL_VOID;
            }
            startLevelPtr[pinIndex] = (range == PD_VRANGE_10V) ? Level : Level - 10.0;
        }
    }               
    return retLevel;
}


bool PdAddSupport::ValidateLevels(const utl_IPinML& iPins, 
                                  const FloatM& volLevel, 
                                  const FloatM& vohLevel, 
                                  FloatM1D& vMeasureRange, 
                                  const std::string& volLevelStr, 
                                  const std::string& vohLevelStr,
                                  FloatM1D& Vol,
                                  FloatM1D& Voh
                                  ) const 
{
    bool valid = true;


#ifdef DEBUG_PERFORMANCE
    Region_Timer rt( "PdAddSupport::ValidateLevel", __FILE__, __LINE__, 0 );
#endif // DEBUG_PERFORMANCE

    double volValue;
    double vohValue;
    double Level;
    std::string levelStr;
    
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        SITE site = *siteItr;
        // get pointer to measureVRange
        double *startRangePtr, *endRangePtr;
        double *startVolPtr, *endVolPtr;
        double *startVohPtr, *endVohPtr;
        double *startLevelPtr;
        vMeasureRange[site].GetPointers(startRangePtr, endRangePtr);
        Vol[site].GetPointers( startVolPtr, endVolPtr);
        Voh[site].GetPointers( startVohPtr, endVohPtr);
        
        for (utl_IPinMLIter piter = iPins.Begin(site); !piter.End() && valid; ++piter)  {
            int pinIndex = piter->GetPinIndex();            
            volValue = volLevel[site];
            vohValue = vohLevel[site];
            double range = startRangePtr[pinIndex];
            for (int levelIndex = 0; levelIndex < 2; levelIndex++) {
                if (levelIndex == 0) {
                    Level = vohValue;
                    levelStr = vohLevelStr;
                    startLevelPtr = startVohPtr;
                }
                else {
                    Level = volValue;
                    levelStr = volLevelStr;
                    startLevelPtr = startVolPtr;
                }
                if (piter->GetHardwareType() == PD2HWType)
                {
                    if (Level < -10.0 || Level > 20.0)
                    {
                        std::stringstream msg;
                        msg << "Pixel Addon: Set" << levelStr.c_str() << "() - Failed to Set" << levelStr.c_str() << "() for Pins \"" << piter->GetPinName() << "\". "
                            << levelStr.c_str() << " = " << Level << "V is out of range [-10.0V, 20.0V] for PD2x instrument." << std::endl;
                        std::cout << msg.str().c_str();
                        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);        
                        valid = false;
                    }    
                } 

                else if (piter->GetHardwareType() == PD1HWType)
                {
                    if (Level < -10.0 || Level > 10.0)
                    {
                        std::stringstream msg;
                        msg << "Pixel Addon: Set" << levelStr.c_str() << "() - Failed to Set" << levelStr.c_str() << "() for Pins \"" << piter->GetPinName() << "\". "
                            << levelStr.c_str() << " = " << Level << "V is out of range [-10.0V, 10.0V] for PD1x instrument." << std::endl;
                        std::cout << msg.str().c_str();
                        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);        
                        valid = false;
                    }    
                }
                else if (Level > 10.0 && Level <= 20.0 && (range == PD_VRANGE_10V))
                {
                    stringstream msg;
                    msg << "Pixel Addon: Conflict measure voltage range was found when Set" << levelStr.c_str() << "() for Pins \"" << piter->GetPinName() << "\". "
                        << "Compare level " << levelStr.c_str() << " = " << Level << "V is out of the range [-10.0V, 10.0V] to match with requested 10.0V Measure Range.";
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    valid = false;
                } 
                else if (Level >= -10.0 && Level < 0.0 && (range == PD_VRANGE_20V))
                {
                    stringstream msg;
                    msg << "Pixel Addon: Conflict measure voltage range was found when Set" << levelStr.c_str() << "() for Pins \"" << piter->GetPinName() << "\". "
                        << "Compare level " << levelStr.c_str() << " = " << Level << "V is out of the range [0.0V, 20.0V] to match with requested 20.0V Measure Range.";
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    valid = false;
                }
                startLevelPtr[pinIndex] = (range == PD_VRANGE_10V) ? Level : Level - 10.0;
            }
        }
    }               


    return valid;
}


void PdAddSupport::ReadVoh(const utl_IPinML& pins, FloatM1D& value, const FloatM1D& mVRange)
{

#ifdef DEBUG_PERFORMANCE
    Region_Timer rt( "PdAddSupport::ReadVoh", __FILE__, __LINE__, 0 );
#endif // DEBUG_PERFORMANCE

    bool const isSim(Core::TesterBusIf().isSimMode());
    utl_IPinMLIter piter(pins.Begin());
    utl_IRWFloatM1DIter valueItr(value, piter); 
    utl_IRFloatM1DIter rangeItr(mVRange, piter);  
    Core::Register &reg = Core::HWContext::getCurrentThreadHWContext().getRegister();

    for (; !piter.End(); ++piter)
    {
        if (isSim) {
            int slot = (*piter).GetBoardSlot();
            int channel = (*piter).GetBoardChannel();
            *valueItr = PixelVohCache[std::make_pair(slot, channel)];
        } else {        
            reg.setResource(piter->GetTesterBusResourceItem());
            unsigned int vohInt = (reg.read(CMPH) & CMPH_VAL) >> CMPH_VAL_OFFSET;
            *valueItr = decodeADC(vohInt, CMP_VAL_LSB);
        }
        if (*rangeItr > PD_VRANGE_10V)
            *valueItr += 10.0;        
    }
}


void PdAddSupport::WriteVoh(const utl_IPinML& pins, const FloatM1D& value)
{

#ifdef DEBUG_PERFORMANCE
    Region_Timer rt( "PdAddSupport::WriteVoh", __FILE__, __LINE__, 0 );
#endif // DEBUG_PERFORMANCE

    Core::Register &reg = Core::HWContext::getCurrentThreadHWContext().getRegister();
    utl_IPinMLIter piter = pins.Begin();
    utl_IRFloatM1DIter valueItr(value, piter); 
    for (; !piter.End(); ++piter)
    {
        reg.setResource(piter->GetTesterBusResourceItem());        
        reg.write(CMPH, ((encodeDAC(*valueItr, CMP_VAL_LSB) << CMPH_VAL_OFFSET) & CMPH_VAL));
        int slot = (*piter).GetBoardSlot();
        int channel = (*piter).GetBoardChannel();
        PixelVohCache[std::make_pair(slot, channel)] = *valueItr;
    }    
}




void PdAddSupport::ReadVol(const utl_IPinML& pins, FloatM1D& value, const FloatM1D& mVRange)
{

#ifdef DEBUG_PERFORMANCE
    Region_Timer rt( "PdAddSupport::ReadVol", __FILE__, __LINE__, 0 );
#endif // DEBUG_PERFORMANCE

    bool const isSim(Core::TesterBusIf().isSimMode());
    utl_IPinMLIter piter(pins.Begin());
    utl_IRWFloatM1DIter valueItr(value, piter);
    utl_IRFloatM1DIter rangeItr(mVRange, piter);

    Core::Register &reg = Core::HWContext::getCurrentThreadHWContext().getRegister();
    for (; !piter.End(); ++piter)
    {
        if (isSim) {
            int slot = (*piter).GetBoardSlot();
            int channel = (*piter).GetBoardChannel();
            *valueItr = PixelVolCache[std::make_pair(slot, channel)];        
        } else {
            reg.setResource(piter->GetTesterBusResourceItem());
            unsigned int volInt = (reg.read(CMPL) & CMPL_VAL) >> CMPL_VAL_OFFSET;
            *valueItr = decodeADC(volInt, CMP_VAL_LSB);
        }
        if (*rangeItr > PD_VRANGE_10V)
            *valueItr += 10.0;            
    }
}

void PdAddSupport::WriteVol(const utl_IPinML& pins, const FloatM1D& value)
{    

#ifdef DEBUG_PERFORMANCE
    Region_Timer rt( "PdAddSupport::WriteVol", __FILE__, __LINE__, 0 );
#endif // DEBUG_PERFORMANCE

    Core::Register &reg = Core::HWContext::getCurrentThreadHWContext().getRegister();
    utl_IPinMLIter piter = pins.Begin();
    utl_IRFloatM1DIter valueItr(value, piter);
    for ( ; !piter.End(); ++piter)
    {
        reg.setResource(piter->GetTesterBusResourceItem());
        reg.write(CMPL, ((encodeDAC(*valueItr, CMP_VAL_LSB) << CMPL_VAL_OFFSET) & CMPL_VAL));        
        int slot = (*piter).GetBoardSlot();
        int channel = (*piter).GetBoardChannel();
        PixelVolCache[std::make_pair(slot, channel)] = *valueItr;
    }    
}

void PdAddSupport::WriteVolVoh(const utl_IPinML& pins, const FloatM1D& VolValue, const FloatM1D& VohValue)
{

#ifdef DEBUG_PERFORMANCE
    Region_Timer rt( "PdAddSupport::WriteVolVoh", __FILE__, __LINE__, 0 );
#endif // DEBUG_PERFORMANCE

    Core::Register &reg = Core::HWContext::getCurrentThreadHWContext().getRegister();
    utl_IPinMLIter piter = pins.Begin();
    utl_IRFloatM1DIter volValueItr(VolValue, piter);
    utl_IRFloatM1DIter vohValueItr(VohValue, piter);
    for ( ; !piter.End(); ++piter)
    {
        reg.setResource(piter->GetTesterBusResourceItem());
        reg.write(CMPL, ((encodeDAC(*volValueItr, CMP_VAL_LSB) << CMPL_VAL_OFFSET) & CMPL_VAL));        
        reg.write(CMPH, ((encodeDAC(*vohValueItr, CMP_VAL_LSB) << CMPH_VAL_OFFSET) & CMPH_VAL));        
        int slot = (*piter).GetBoardSlot();
        int channel = (*piter).GetBoardChannel();
        PixelVolCache[std::make_pair(slot, channel)] = *volValueItr;
        PixelVohCache[std::make_pair(slot, channel)] = *vohValueItr;
    }    
}


bool PdAddSupport::AllocatePattern(const StringS& PatternName, const utl_IPinML& Pins, const IntS& Size)
{

#ifdef DEBUG_PERFORMANCE
    Region_Timer rt( "PdAddSupport::AllocatePattern", __FILE__, __LINE__, 0 );
#endif // DEBUG_PERFORMANCE

    if (PDPatternExecMgr::getInstance()->findPattern(PatternName))
    {
        std::stringstream msg;
        msg << "Pixel Addon: AllocatePattern() - Failed to allocate memory for pattern \"" << PatternName << "\". "
            << "Pattern is already allocated." << std::endl;
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, msg.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);  
        return false;      
    } else {
        return PDPatternExecMgr::getInstance()->allocatePattern(PatternName, Pins, Size);
    }   
}

void PdAddSupport::DeallocatePattern(const StringS& PatternName)
{

#ifdef DEBUG_PERFORMANCE
    Region_Timer rt( "PdAddSupport::DeallocatePattern", __FILE__, __LINE__, 0 );
#endif // DEBUG_PERFORMANCE

    PDPatternExecMgr::getInstance()->deletePattern(PatternName);
}

void PdAddSupport::LoadPattern(const StringS& PatternName, const utl_IPinML& iPins, const UnsignedS2D& PatternData)
{

#ifdef DEBUG_PERFORMANCE
    Region_Timer rt( "PdAddSupport::LoadPattern", __FILE__, __LINE__, 0 );
#endif // DEBUG_PERFORMANCE

    if (iPins.GetNumPins() != PatternData.GetSize(2))   // dim = 2 for numPins, 1 for vectors
    {
        std::stringstream msg;
        msg << "Pixel Addon: LoadPattern() - Failed to load pattern \"" << PatternName << "\". "
            << "Number of Pins = " << iPins.GetNumPins() << " and PatternData pins dimension = " << PatternData.GetSize(2) << " are not compatible." << std::endl;
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);        
        return;    
    }

    PDPatternExec *patExec = PDPatternExecMgr::getInstance()->findPattern(PatternName);
    if (!patExec) 
    {
        std::stringstream msg;
        msg << "Pixel Addon: LoadPattern() - Failed to load pattern \"" << PatternName << "\". "
            << "Pattern has not been allocated." << std::endl;
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);        
        return;    
    }    
    int pinPgid = iPins.GetPgid();
    int allocatedPgid = patExec->getAllocatedPinPgid();
    // if (iPins.GetPgid() != patExec->getAllocatedPinPgid())
    if (pinPgid != allocatedPgid)
    {
        std::stringstream msg;
        msg << "Pixel Addon: LoadPattern() - Failed to load pattern \"" << PatternName << "\". "
            << "Pins has been allocated are not the same as requested pins in load pattern." << std::endl;
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);        
        return;        
    }
    // Change the site context to loaded site
    {
        LTXC::Core::SiteHelper siteHelper;
        siteHelper.changeSites(LTXC::Core::ResourceManager::Reference().getLoadedSites());
        patExec->loadPattern(iPins, PatternData);
    }
}


void PdAddSupport::EnablePattern(const StringS& PatternName, const utl_IPinML& Pins)
{

#ifdef DEBUG_PERFORMANCE
    Region_Timer rt( "PdAddSupport::EnablePattern", __FILE__, __LINE__, 0 );
#endif // DEBUG_PERFORMANCE

    PDPatternExec *patExec = 0;
    bool enable = true;
    const char *patName;
    if (PatternName == UTL_VOID) 
    {
        PDPatternExecMgr *patMgr = PDPatternExecMgr::getInstance();
        patName = patMgr->getLastExecPattern().c_str();
        //PDPatternExecMgr::getInstance()->setLastExecPattern("");
        enable = false;
    } 
    else { 
        patName = (const char *)PatternName;
        PDPatternExecMgr::getInstance()->setLastExecPattern(patName);
    }
    patExec = PDPatternExecMgr::getInstance()->findPattern(patName);
    if (!patExec) 
    {
        std::stringstream msg;
        msg << "Pixel Addon: EnablePattern() - Failed to locate pattern \"" << patName << "\". "
            << "PatternName can not be found." << std::endl;
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, msg.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);        
        return;    
    }
    PinML testCarePins;
    if (!Pins.Valid())
        testCarePins = patExec->getPins();
     else {
        // in this context, test care pins is the intersection of user pins, and pattern loaded pins     
        testCarePins = UTL_GetPinMLFromPgid(Pins.GetPgid()) * patExec->getPins();
    }
    utl_IPinML careiPins = UTL_GetInternalPinML(testCarePins);
    careiPins.SetFilter(GetPixelHWAttrFilter());
    
    // Change the site context to loaded site
    LTXC::Core::SiteHelper siteHelper;
    siteHelper.changeSites(LTXC::Core::ResourceManager::Reference().getLoadedSites());    
    if (enable == true)
        patExec->enablePat(careiPins);
    else {   // diable pattern, also clear fail: Question: Do we need to set GLBL_FAIL?
        patExec->disablePat();
    }
}

TMResultM PdAddSupport::GetPatternResult()
{

#ifdef DEBUG_PERFORMANCE
    Region_Timer rt( "PdAddSupport::GetPatternResult", __FILE__, __LINE__, 0 );
#endif // DEBUG_PERFORMANCE

    TMResultM ResultM(TM_NOTEST);
    PDPatternExecMgr *patMgr = PDPatternExecMgr::getInstance();
    PDPatternExec *patExec = patMgr->findPattern(patMgr->getLastExecPattern().c_str());
    if (patExec && patExec->isEnable())
    {
        patExec->collectFail();
//        patExec->DebugDump(stdout, 0);
        const LTXC::Core::Resource &rsrcs = patExec->getCaredResources();
        // get fail status per-site,            
        // walk sites and set per-site result based on failing resources of caredPins
        for (Core::SiteRsrcIter siteItr(rsrcs); !siteItr.atEnd(); ++siteItr) {
            SITE site = (UTL::SITE) (siteItr.getSiteId());
            if (site == NO_SITES) continue; // Skip the bad site
            ResultM[site] = TM_PASS;
            if (patExec->getFailResources().hasIntersect(siteItr.getCurrIterMask())) {
                ResultM[site] = TM_FAIL;
            }
        }                
    }    
    return ResultM;
}

// only fill States data when there are fails, otherwise return simStates result
void PdAddSupport::ReadDatalogStates(const utl_IPinML& iPins, UnsignedM& Offset, UnsignedM1D &States)
{

#ifdef DEBUG_PERFORMANCE
    Region_Timer rt( "PdAddSupport::ReadDatalogStates", __FILE__, __LINE__, 0 );
#endif // DEBUG_PERFORMANCE

    static const int numChannelPerWord = 16;
    static const int numWordsPerVec = 20;
    static const int mask = 0x3;
    
    Offset = 0;
    // get fail counts per-site    
    PDPatternExecMgr *patMgr = PDPatternExecMgr::getInstance();
    PDPatternExec *patExec = patMgr->findPattern(patMgr->getLastExecPattern().c_str());
    if (patExec && patExec->isEnable())
    {
    
        patExec->collectFail();
        int numVecs = patExec->getNumVecs();
        // default offset to numVecs for all site, then later store the first fail address offset found for the site
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) 
            Offset[*siteItr] = numVecs; 
                    
        Core::Register &reg = Core::HWContext::getCurrentThreadHWContext().getRegister();
        // patExec->DebugDump(stdout, 0);
        LTXC::Core::Resource &failRsrc(patExec->getFailResources());
        const Core::Resource &pdRsrcs(iPins.GetFilteredTesterBusResource()); 
        for (Core::SegmentRsrcIter segIter(pdRsrcs); !segIter.atEnd(); ++segIter)
        {
            for (Core::RsrcItemIter rsrcIter(*segIter); !rsrcIter.atEnd(); ++rsrcIter) 
            {
                if (failRsrc.hasIntersect(rsrcIter.getCurrIterMask()))
                {
                    SITE site = (UTL::SITE) (rsrcIter.getSiteId());
                    int rscNum = rsrcIter.getResourceItem().getRsrcNum(); 
                    unsigned int minSiteOffset = Offset[site];  
                    Offset[site] = std::min(minSiteOffset, patExec->getFirstFailAddressOffsetForResource(rscNum));
                }
            }    
        }

        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) 
        {
            unsigned int* siteStates;
            unsigned int* siteStatesEnd;
            States[*siteItr].GetPointers(siteStates, siteStatesEnd);

            utl_IPinMLIter piter = iPins.Begin(*siteItr);
            reg.setResource(piter->GetTesterBusResourceItem());
            unsigned int failAddrOffset = Offset[*siteItr];
            if ((int)failAddrOffset < numVecs)  // There is fails in the site
            {                    
                Core::Resource &failRscAtAddrOffset = patExec->getFailResourcesByAddrOffset(failAddrOffset);
                //std::cout << "failRscAtAddrOffset = " << failRscAtAddrOffset << std::endl;
                if (!failRscAtAddrOffset.empty())  
                {
                    int prevWordRead = -1;
                    unsigned int failData = 0;
                    for (utl_IPinMLIter piter = iPins.Begin(*siteItr);!piter.End(); ++piter) 
                    {
                        int pinIndex = (*piter).GetPinIndex();
                        int state = 999;  // Default to unknown state, is this final???
                        const LTXC::Core::ResourceItem& TBRsrc = piter->GetTesterBusResourceItem();

                        if (failRscAtAddrOffset.contains(TBRsrc)) {
                            int rscNum(piter->GetTesterBusResourceItem().getRsrcNum());
                            state = patExec->getFailStateByResourcesAndAddrOffset(failAddrOffset, rscNum);  
                        }
                        siteStates[pinIndex] = state;
                    }
                }
            }
        }
    }
}

void PdAddSupport::ReadDatalogString(const utl_IPinML& iPins, UnsignedM& Offset, StringM& Datalog)
{

#ifdef DEBUG_PERFORMANCE
    Region_Timer rt( "PdAddSupport::ReadDatalogString", __FILE__, __LINE__, 0 );
#endif // DEBUG_PERFORMANCE

    Core::Register &reg = Core::HWContext::getCurrentThreadHWContext().getRegister();
    PDPatternExecMgr *patMgr = PDPatternExecMgr::getInstance();
    PDPatternExec *patExec = patMgr->findPattern(patMgr->getLastExecPattern().c_str());
    int numPins = iPins.GetNumPins();
    Offset  = 0;
    if (patExec && patExec->isEnable())
    {
        patExec->collectFail();
        int numVecs = patExec->getNumVecs();
        // default offset to numVecs for all site, then later store the first fail address offset found for the site
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) 
            Offset[*siteItr] = numVecs; 
                    
        LTXC::Core::Resource &failRsrc(patExec->getFailResources());
        const Core::Resource &pdRsrcs(iPins.GetFilteredTesterBusResource()); 
        for (Core::SegmentRsrcIter segIter(pdRsrcs); !segIter.atEnd(); ++segIter)
        {
            for (Core::RsrcItemIter rsrcIter(*segIter); !rsrcIter.atEnd(); ++rsrcIter) 
            {
                if (failRsrc.hasIntersect(rsrcIter.getCurrIterMask()))
                {
                    SITE site = (UTL::SITE) (rsrcIter.getSiteId());
                    int rscNum = rsrcIter.getResourceItem().getRsrcNum(); 
                    unsigned int minSiteOffset = Offset[site];  
                    Offset[site] = std::min(minSiteOffset, patExec->getFirstFailAddressOffsetForResource(rscNum));
                }
            }    
        }

                
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) 
        {
            std::string str(numPins, '.');
            utl_IPinMLIter piter = iPins.Begin(*siteItr);
            reg.setResource(piter->GetTesterBusResourceItem());
            unsigned int failAddrOffset = Offset[*siteItr];
            if ((int)failAddrOffset < numVecs)  // site has fails
            {
                Core::Resource &failRscAtAddrOffset = patExec->getFailResourcesByAddrOffset(failAddrOffset);
                for (utl_IPinMLIter piter = iPins.Begin(*siteItr); !piter.End(); piter++) 
                { 
                    int pinIdx = piter->GetPinIndex();   
                    if (failRscAtAddrOffset.contains(piter->GetTesterBusResourceItem()))
                        str[pinIdx] = 'F'; 
                }
            }
            StringS siteDatalog(str.c_str());
            Datalog[*siteItr] = siteDatalog;
        }
    }
    else {
        std::string str(numPins, '.');
        StringM logData(str.c_str());
        Datalog = logData;
    }
}

void PdAddSupport::ReadFailCounter(const utl_IPinML& iPins, UnsignedM1D& value)
{

#ifdef DEBUG_PERFORMANCE
    Region_Timer rt( "PdAddSupport::ReadFailCounter", __FILE__, __LINE__, 0 );
#endif // DEBUG_PERFORMANCE

    Core::Register &reg = Core::HWContext::getCurrentThreadHWContext().getRegister();
    PDPatternExecMgr *patMgr = PDPatternExecMgr::getInstance();
    PDPatternExec *patExec = patMgr->findPattern(patMgr->getLastExecPattern().c_str());
    const LTXC::Core::Resource &caredRrc = patExec->getCaredResources();
    
    if (patExec && patExec->isEnable())
    {
        // get fail counts per-site, per-pin
        value = 0;
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            unsigned int* siteValue;
            unsigned int* siteValueEnd;
            value[*siteItr].GetPointers(siteValue, siteValueEnd);
            for (utl_IPinMLIter piter = iPins.Begin(*siteItr); !piter.End(); piter++) {
                int pinIdx =(*piter).GetPinIndex();  
                const LTXC::Core::ResourceItem& TBRsrc = piter->GetTesterBusResourceItem();
                if (caredRrc.contains(TBRsrc)) {
                    reg.setResource(TBRsrc);
                    siteValue[pinIdx] = reg.read(FAIL_CNTR) & FAIL_CNTR_DAT;
                }
            }
        }
    }
}

UnsignedM PdAddSupport::ReadExecCount(const utl_IPinML& iPins)
{

#ifdef DEBUG_PERFORMANCE
    Region_Timer rt( "PdAddSupport::ReadExecCount", __FILE__, __LINE__, 0 );
#endif // DEBUG_PERFORMANCE

    Core::Register &reg = Core::HWContext::getCurrentThreadHWContext().getRegister();
    UnsignedM retCount(0);
    PDPatternExecMgr *patMgr = PDPatternExecMgr::getInstance();
    PDPatternExec *patExec = patMgr->findPattern(patMgr->getLastExecPattern().c_str());
    if (patExec && patExec->isEnable())
    {
        // get exec count per site
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) 
        {
            utl_IPinMLIter piter = iPins.Begin(*siteItr); 
            reg.setResource(piter->GetTesterBusResourceItem());
            retCount[*siteItr] = reg.read(CMP_VECT_CNT) & CMP_VECT_CNT_VAL;
        }
    }
    return retCount;
}

void PdAddSupport::DebugDump(FILE *fp, int indent, const StringS &patName)
{
    
    PDPatternExecMgr::getInstance()->findPattern(patName)->DebugDump(fp, 0);
}

// ---------------------------------------------------------------------------

