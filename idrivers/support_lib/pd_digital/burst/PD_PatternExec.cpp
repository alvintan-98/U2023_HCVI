// *****************************************************************************
// PD_PatternExec.cpp
// *****************************************************************************

#include "XDB/Phoenix/derived/registers/PHX_PD3x.h"
#include "config/phx_pd3x/PD3xGlobals.h"
#include "PD_PatternExec.h"
#include "PD_BurstLoader.h"
#include "PD_PatHwAccess.h"
#include "PD_Opcode.h"
#include "PD_PLId.h"
#include "PD_CRCCalc.h"
#include "phx_event_folder_manager.h"
#include "Profiler/Region_Timer.hxx"
#include "testerbus/resource/SiteHelper.h"
#include "UTL_CosmosExceptions.h"

#include <algorithm>
#include <cmath>


using namespace LTXC;
using namespace PHX_PD3x;
using namespace PD_OPCODE;

namespace {
    typedef UTL::SITE SiteNo;
    typedef uint32_t SegmentNo;

    const unsigned int maxFailCaptures           = 1024;   // 1023 fails, 1024 is used for overflow
    const unsigned int maxRestrictedFailCaptures = 16;     // 15 fails, 16 indicate overflow
    const unsigned int disableHistCapt           = 0x1 << 16;
    const unsigned int initOnHistCapt            = 0x3 << 16;

    const unsigned int disableDataCapt           = 0x1 << 18;
    const unsigned int initOnDataCapt            = 0x3 << 18;

    const unsigned int initOffIgnFail            = 0x2 << 20;
    const unsigned int initOnIgnFail             = 0x3 << 20;

    const unsigned int segParallelType           = 0x1 << 24;   // TODO
    const unsigned int segEndFlag                = 0xe << 24;   // TODO

    const unsigned int segRepeatMask             = 0xffff;      // PSOT repeat arg
    const unsigned int histRamVecAddrMask        = 0x3FFFFFFF;  // HIST_PVPGADDR mask
    const int userVecsPerSeqInstr                = 7;
    const int wrdsPerSegment                     = 4;           // num 32-bit words per segment table entry   
    const int sotWrdsAllocModulo                 = 56;          // num 32-bit modulo words per segment order table
    const unsigned int StopOnFailFlag            = 0x1;
    const unsigned int StopOnCountFlag           = 0x2;
    const unsigned int IgnoreCountFlag           = 0x4;

    const int          minUserCycleCount         = 256;
    const int          minUserVecs               = 8;
    const int          minUserCycleCountAtEnd    = 192;
    const int          minVecsAfterBranch        = 2;
    const int       minUserVecsPerSinglePatBurst = 2;
    const unsigned int MAX_JMP_TABLE_SIZE        = 32; // total 36 target caches from block 28 through 63 but for safety 32 cache will be allowed
    const unsigned int maxPVSOTLength            = 1024;

    utl_HWAttr getHwTypeAttr()
    {
        static utl_HWAttr PDFilter;
        if (PDFilter.GetNumHWTypes() == 0) {
            if (PDFilter.GetNumHWTypes() == 0) {
                PDFilter.Add(UTL_RESOURCE_MANAGER::instance()->GetHardwareType(UTL_PHX_HWTYPE_PD3x));
                PDFilter.DisableInvalidPins();
            }
        }
        return PDFilter;
    }        

    void GetSegmentIds(const utl_IPinML& iPins, int /* hwType */, std::vector<unsigned int>& segmentIds)
    {
        segmentIds.clear();
        for (utl_IPinMLIter pinItr = iPins.Begin(); !pinItr.End(); pinItr++) {
            unsigned int segmentId = (*pinItr).GetTesterBusResourceItem().getRegisterBus().getUid();
            bool found = false;
            for (std::vector<unsigned int>::iterator itr = segmentIds.begin(); itr != segmentIds.end(); ++itr) {
                if (segmentId == *itr) {
                    found = true;
                    break;
                }
            }
            if (!found) {
                segmentIds.push_back(segmentId);
            }
        }
    }

    // DebugDump() output assistant
    const char* Indent(int indent)
    {
        static char buffer[257];
        if (indent > 64) indent = 64;
        memset(buffer, ' ', indent*4);
        buffer[indent*4] = '\0';
        return buffer;
    }
}

const char* getActBurstName()
{
    //    UTLBurstExecSupport burstExecSupport(UTLBurstExecSupport::GetActiveBurstId());
    static const char* burstName = (const char*)(UTLBurstExecSupport(UTLBurstExecSupport::GetActiveBurstId()).GetFullName());
    return burstName;
}

const char* getHWTypeName()
{
    static const char* pdHWTypeName = UTL_RESOURCE_MANAGER::instance()->GetHardwareTypeFamilyName(UTL_RESOURCE_MANAGER::instance()->GetHardwareType(UTL_PHX_HWTYPE_PD3x));
    return pdHWTypeName;
}



// ------------------------------------------------------------------------------------------------
//                                      Class PD_ParallelSegmentTable
// ------------------------------------------------------------------------------------------------

PD_ParallelSegmentTable::
~PD_ParallelSegmentTable()
{
    int size = _table.size();
    for (int i = 0; i < size; ++i) {
        delete _table[i];
    }
    if (_tablePatMemId > 0) {
        PD_MTDPatternAllocator *patAlloc = PD_MTDPatternAllocator::Instance();
        if (patAlloc) {
            patAlloc->DeallocPattern(_tablePatMemId);
            patAlloc->FreePid(_tablePatMemId);
        }
        _tablePatMemId = -1;
    }
}

// Add segment table entry.  Max number of entries is 1024.  Returns false with no action if table is full.
bool PD_ParallelSegmentTable::
addSegment(unsigned int startAddr, unsigned int stopAddr, unsigned int repeatCnt,
           bool histCapture, bool dataCapture, bool ignoreFail, bool lastSegment)
{                        
    bool status = false;
    if (_table.size() < maxPVSOTLength) {
        _table.push_back(new ParallelPatSegment(startAddr, stopAddr, repeatCnt, histCapture, dataCapture, ignoreFail, lastSegment));
        status = true;
    }
    return status;
}

// load table into pattern DRAM memory (build memory image and load)
bool PD_ParallelSegmentTable::
loadToDRAM(const utl_IPinML& pins, const Core::Resource &resources, bool loadFromTop)
{
    //Region_Timer rt( "PD_ParallelSegmentTable::loadToDRAM", __FILE__, __LINE__, 0 );
    bool status = true;

    // build Segment Order Table buffer if needed
    int numPats = _table.size();
    if (!numPats)
        return status;

    unsigned int numBufWrds = numPats * wrdsPerSegment;
    unsigned int buffer[numBufWrds];                    // put on stack; assumes size is reasonable
    unsigned int *buf = buffer;
    for (int i = 0; i < numPats; ++i) {
        ParallelPatSegment *seg = _table[i];

        if (seg != NULL) {
            // encode segment attributes
            unsigned attr = 0;
            if (i == 0) {
                if (seg->_histCapture)
                    attr = (initOnHistCapt | disableDataCapt);
                else if (seg->_dataCapture)
                    attr = (initOnDataCapt | disableHistCapt);
                attr |= (seg->_ignoreFail) ? initOnIgnFail : initOffIgnFail;
            }

            *buf++ = seg->_startAddr;
            *buf++ = (seg->_repeatCnt & segRepeatMask) | attr | segParallelType;
            *buf++ = seg->_stopAddr;
            *buf++ = seg->_lastSegment ? segEndFlag : 0;
        }
        else {
            std::stringstream msg;
            msg << "Internal error: Parallel segment pointer is NULL for pattern burst \""
                << getActBurstName() << "\" of digital type \"" << getHWTypeName() << "\".";
            UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, msg.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
            status = false;
        }
    }

    // Allocate pattern memory for table.  
    PD_MTDPatternAllocator* patAlloc = PD_MTDPatternAllocator::Instance();
    unsigned int neededSize = ((numBufWrds + sotWrdsAllocModulo - 1) / sotWrdsAllocModulo) * sotWrdsAllocModulo; // Allocate to next sotWrdsAllocModulo modulo memory

    _tablePatMemId = patAlloc->AllocPid();
    bool status1 = patAlloc->AllocPattern(pins, neededSize, _tablePatMemId, sotWrdsAllocModulo, loadFromTop);
    if (status1 == false) {
        UTLBurstExecSupport burstExecSupport(UTLBurstExecSupport::GetActiveBurstId());
        std::stringstream msg;
        msg << "Failed to allocate parallel segment order table memory for burst \"" 
            << (const char *)(burstExecSupport.GetFullName()) << "\" due to the following errors: "
            << patAlloc->GetErrorString() << " "
            << "Needed to allocate parallel segment order table of size " << numPats << "(MemorySize : " << neededSize  << ").  "
            << "Largest remaining contiguous memory block is "
            << patAlloc->GetLargestFreeSize(pins) << ".";
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, msg.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
        status = false;
    }
    bool status2 = patAlloc->GetPatternInfo(_tablePatMemId, _tableLoadAddr, neededSize);
    if (status2 == false) {
        std::stringstream msg;
        msg << "Internal error: Unable to retrieve pattern load information for parallel segment order table "
            << "for pattern burst \"" << getActBurstName() << "\"  of digital type \"" << getHWTypeName() << "\".";
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, msg.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
        status = false;
    }

    _tableLoadSize = numPats; 

    bool noException = false;
    try {
        // write buffer to DRAM on instrument hardware segments (not pattern segments, as above)
        LTXC::Core::HWContext& hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
        Core::HWContext::ResourcePusher push(hwc, resources);
        PD_PatMemHwAccess().loadBufferToPatMemory(hwc, *buffer, numBufWrds, _tableLoadAddr, true); // use DMA
        noException = true;
    }
    UTL_COSMOS_HANDLE_EXCEPTIONS(NO_SITES, UTL_VOID)
    return (status && noException);
}


void PD_ParallelSegmentTable::
setCacheLoadPtrs(Core::Register &reg) const
{
    PD_PatSeqHwAccess().setParallelSegTableLoadAddr(reg, _tableLoadAddr / userVecsPerSeqInstr, _tableLoadSize);
}


// dump member data
void PD_ParallelSegmentTable::
debugDump(FILE *fp, int indent) const
{
    fprintf(fp, "%sDump of PD_ParallelSegmentTable:\n", Indent(indent));
    fprintf(fp, "%s_tablePatMemId = %u\n", Indent(indent+1), _tablePatMemId);
    fprintf(fp, "%s_tableLoadAddr = %u\n", Indent(indent+1), _tableLoadAddr);
    fprintf(fp, "%s_tableLoadSize = %u\n", Indent(indent+1), _tableLoadSize); 
    int size = _table.size();
    for (int i = 0; i < size; ++i) {
        if (_table[i]) {
            fprintf(fp, "%s_table[%d]:\n", Indent(indent+1), i);
            fprintf(fp, "%s_startAddress = %u\n", Indent(indent+2), _table[i]->_startAddr);
            fprintf(fp, "%s_stopAddr     = %u\n", Indent(indent+2), _table[i]->_stopAddr);
            fprintf(fp, "%s_repeatCount  = %u\n", Indent(indent+2), _table[i]->_repeatCnt);
            fprintf(fp, "%s_histCapture  = %s\n", Indent(indent+2), _table[i]->_histCapture ? "true" : "false");
            fprintf(fp, "%s_dataCapture  = %s\n", Indent(indent+2), _table[i]->_dataCapture ? "true" : "false");
            fprintf(fp, "%s_ignoreFail   = %s\n", Indent(indent+2), _table[i]->_ignoreFail ? "true" : "false");       
            fprintf(fp, "%s_lastSegment  = %s\n", Indent(indent+2), _table[i]->_lastSegment ? "true" : "false");
        }
    }
    fprintf(fp, "%sEnd Dump of PD_ParallelSegmentTable\n", Indent(indent));
}

//******************************************************************************************
//  class PD_ModiStreamBuffer -- uncompressed VectorLoadData for loading OPC and uncompressed data
//      representing the compressed pattern loading image 
//  Update from GX_ulVld class from GX_PatternLV.h to fit with jump/jsr microinstruction update
//******************************************************************************************
class PD_ModiStreamBuffer
{
public:
    PD_ModiStreamBuffer();
   ~PD_ModiStreamBuffer() {};
   void addData( unsigned int modAddr, unsigned int writeLsbMask, unsigned int modLsbValue, unsigned int writeMsbMask, unsigned int modMsbValue );
   void endData();
   int load(Core::Register &reg);

   unsigned int getDataCount() { return totalCount; }
private:
   unsigned int header;
   unsigned int data[PD_PD3PAT::OPC_LOAD_ENUM::NUM_WORD_MODI_OPC_DATA_BUF];
   unsigned int footer;
   unsigned int crc32;
   unsigned int *dptr;
   unsigned int totalCount;
};

PD_ModiStreamBuffer::PD_ModiStreamBuffer() :
        header( PD_PD3PAT::MODI_STRM_KW), 
        footer( PD_PD3PAT::END_STRM_KW << PD_PD3PAT::VLD_STREAM_UNCOMPRESSED_PV_ENUM::PAR_SHIFT), 
        totalCount( 0 )
{
    PD_CRCCalc::initCRC(crc32);
    dptr = data;
}


void PD_ModiStreamBuffer::addData( unsigned int modAddr, unsigned int writeLsbMask, unsigned int modLsbValue, unsigned int writeMsbMask, unsigned int modMsbValue )
{
    *(++dptr) = modAddr;
    *(++dptr) = writeLsbMask;
    *(++dptr) = writeMsbMask;
    *(++dptr) = modLsbValue;
    *(++dptr) = modMsbValue;
    totalCount++;
}

void PD_ModiStreamBuffer::endData()
{
    totalCount = (totalCount - 1) & PD_PD3PAT::VLD_STREAM_VEC_LEN;
    data[0] = totalCount | (header << PD_PD3PAT::VLD_STREAM_UNCOMPRESSED_PV_ENUM::PAR_SHIFT);
    *(++dptr) = footer;
    unsigned int count = (dptr - data) + 1;
    PD_CRCCalc::calcCRC32_posix(crc32, (unsigned char *)data, (count * sizeof(unsigned int)));
    *(++dptr) = crc32;
}


int PD_ModiStreamBuffer::load(Core::Register &reg)
{
    PD_PatMemHwAccess pMemAcc;
    int count = dptr - &data[0];
    if ( count ) {
        PD_PatternLVManager* lvManager = PD_PatternLVManager::Instance();
        PD_PatternLV::callbackVldTest(data, count+1);
        // write to hw
        pMemAcc.loadStreamToPatMemory(reg, data[0], count+1, true);
    }
    return true;
}

// ------------------------------------------------------------------------------------------------
//                                      Class PD_JmpJsrTable
// ------------------------------------------------------------------------------------------------
PD_JmpJsrTable::PD_JmpJsrTable()
{
    clear();
}

PD_JmpJsrTable::~PD_JmpJsrTable()
{
    if (_modiVld)
        delete _modiVld;
    clear();
}

// clear table
void PD_JmpJsrTable::
clear()
{
    lastUsedIndex = -1; 
    _modiVld = 0;
    _jmpToTable.clear();
    for (int i = 0; i < _jmpFromTable.size(); i++) {
        JmpJsrFromData *frmDat = _jmpFromTable[i];
        delete frmDat;
    }
    _jmpFromTable.clear();
}

// Add table entry.  Max number of entries is 32.  Returns false with no action if table full.
// Prior to calling this method, all the jmpToAddr + toLabelOffset are already sorted in the ascending order
// therefore, if the combination of this addr is not found in the list, then need to traverse back the list to find it nearest 
// multiple of 8 addr, if the subrlen fix within the remaining of this blk, then use it and update offset based on current cache addr
// if subrLen is > remain len but <= remainLen + 128 then use this remain and add another cache blk.  if it go beyond one extra cache
// then open new cache blk, mark new cache addr with it original boundary 8 addr, use this blk + another one
bool PD_JmpJsrTable::add(unsigned int jmpFromAddr, unsigned int fromLabelOffset, unsigned int jmpToAddr, unsigned int subrLen, unsigned int opCode)
{
    bool foundTo = false;
    bool foundFrom = false;
    bool isJump = (opCode == CondJump) ? true : false;
    bool status = true; // asuume everything is ok

    int cacheIndex = (_jmpToTable.size() > 0) ? _jmpToTable.size() - 1 : -1;
    bool isShort = true;

    // Jmp/JSr microinstruction actually happen at 1 vector earlier--> so minus 1 from fromLabelOffset
    unsigned int jmpFromLabelOffset = fromLabelOffset - 1;
    unsigned int jmpToCacheAddr = ((jmpToAddr / 8) * 8);         // make sure addr is on a 8 vector boudary
    unsigned int jmpToCacheOffset = (jmpToAddr - jmpToCacheAddr);
    unsigned int requestedLen = subrLen;

    if (requestedLen > CACHE_BLOCK_SIZE)
        isShort = false;

    // Prior to calling this add function, the jmpToAddr are already sorted in ascending order.  Therefore the last item in
    // the _jmpToTable should be <= to jmpToCacheAddr.  Therefore only need to check with the last item in the list, 
    // if it already exists then check if it come from the same jumpFromAdress, if it is the same then dont
    // do anything, otherwise check for more
    if (cacheIndex >= 0) {
        if (_jmpToTable[cacheIndex].first == jmpToCacheAddr) {
            foundTo = true;
            for (int j = 0; j < _jmpFromTable.size() && !foundFrom; j++)
            {
                if ((_jmpFromTable[j]->_jmpFromPatStartHWVecAddr == jmpFromAddr) && 
                    (_jmpFromTable[j]->_jmpFromLabelOffset == jmpFromLabelOffset))
                    foundFrom = true;
            }
        }
    }
    // if the jmpToAddress does not exist in the table yet,
    if (!foundTo || !foundFrom ) {  
        if (isJump) { // if JMP and not in _jmpToTable list, then one new cache block need to be added 
            if (!foundTo) {
                // one new cache block is needed so check if it is ok to add one more
                if (cacheIndex + 1 >= MAX_JMP_TABLE_SIZE) 
                    status = false;
                cacheIndex++;
            }
        } else {
            // if JSR then it's more complicated
            // Check the latest address cache block, to see if it is the closest multiply 8 address of this jmpToCacheAddr and 
            // still have space for this JSR then use it
            if (_jmpToTable.size()) {  
                // if this is the short subroutin and the last cache still fit then use it
                if (jmpToAddr + requestedLen <= _jmpToTable[cacheIndex].first + CACHE_BLOCK_SIZE){
                    foundTo = true;  // no need to add any new cache
                } else {
                    // this is for sure a long subroutin: 
                    // calculate new offset based on cache start addr
                    unsigned int curOffset = jmpToAddr - _jmpToTable[cacheIndex].first;
                    // check if part of it can fit in to this cache (with offset < 8) and part will need one
                    // more cache, then change it status to LONG and one new block is added; otherwise continue
                    // down to take care
                    if (curOffset < 8) {
                        // Definitly need one more cache, check if we still have available cache
                        if (cacheIndex + 1 >= MAX_JMP_TABLE_SIZE) 
                            status = false;
                        foundTo = true;
                    }
                }
                // Update data based on latest cache
                if (foundTo) {
                    if (jmpToAddr < _jmpToTable[cacheIndex].first && requestedLen > CACHE_BLOCK_SIZE) {
                        cacheIndex -=1;
                    }
                    jmpToCacheAddr = _jmpToTable[cacheIndex].first;
                    jmpToCacheOffset = jmpToAddr - jmpToCacheAddr;
                }
            }
            // if not exist yet 
            if (!foundTo) { // then this cache block is completly new
                // since more block is needed so check if it is ok to add one more
                if (cacheIndex + 1 >= MAX_JMP_TABLE_SIZE) 
                    status = false;
                // new cache block add, then update cacheIndex to store
                cacheIndex++;
                // Check if this is a long subroutine then one more block will be needed
                if (requestedLen > CACHE_BLOCK_SIZE) {
                    if (cacheIndex + 1 >= MAX_JMP_TABLE_SIZE)
                        status = false;
                }
            }
        }
        _jmpFromTable.push_back(new JmpJsrFromData(jmpFromAddr, jmpFromLabelOffset, cacheIndex, opCode, jmpToCacheOffset, isShort)); 
        if (cacheIndex >= 0) {
            if (!foundTo)
                _jmpToTable.push_back(std::make_pair(jmpToCacheAddr, cacheIndex));
            // if it need to use existing block + another new one
            if (!isShort) {
                cacheIndex++;
                // use this cache block so just add new opcode operand data
                _jmpToTable.push_back(std::make_pair(jmpToCacheAddr + CACHE_BLOCK_SIZE, cacheIndex));
            }
            if (cacheIndex > lastUsedIndex) {
                lastUsedIndex = cacheIndex;
            }
        }
    }
    return status; 
}

bool PD_JmpJsrTable::getCacheIndex(unsigned int jmpToAddr, unsigned int subrLen, bool *isShort, unsigned int *index, unsigned int *offset)
{
    bool found = false;
    unsigned int jmpToCacheAddr = (jmpToAddr / 8) * 8;   // make sure addr is on a 8 vector boudary
    unsigned int jmpToCacheOffset =  jmpToAddr - jmpToCacheAddr;

    *index = -1;
    *isShort = true;
    int jumpToTableSize(_jmpToTable.size());
    for (int i = 0; i < jumpToTableSize && !found; i++) {
        if (jmpToCacheAddr == _jmpToTable[i].first) {
            found = true;
            *index = _jmpToTable[i].second;
            *offset = jmpToCacheOffset;
            if (((i+1) < jumpToTableSize) && (*offset < 8 && subrLen >= CACHE_BLOCK_SIZE) && (_jmpToTable[i+1].first == jmpToCacheAddr + CACHE_BLOCK_SIZE))
                *isShort = false;        
        }
        else if ((jmpToAddr >= _jmpToTable[i].first) && (jmpToAddr + subrLen <= _jmpToTable[i].first + CACHE_BLOCK_SIZE)) {
            found = true;
            *index = _jmpToTable[i].second;
            *offset = jmpToAddr - _jmpToTable[i].first;
        } else if (((i+1) < jumpToTableSize) && (jmpToCacheOffset < 8 && subrLen >= CACHE_BLOCK_SIZE) && (_jmpToTable[i+1].first == jmpToCacheAddr + CACHE_BLOCK_SIZE)) {
                *isShort = false;
                *index = i;
                *offset = jmpToCacheOffset;
                found = true;
        }
    }
    return found;
}

                                                    
void PD_JmpJsrTable::
setCacheLoadPtrs(Core::Register &reg) const
{
    int i;
    int _jmpToTable_size = (_jmpToTable.size() >= MAX_JMP_TABLE_SIZE) ? MAX_JMP_TABLE_SIZE : _jmpToTable.size();
    if (_jmpToTable_size == 0) return;
    unsigned int addrBuffer[MAX_JMP_TABLE_SIZE];
    for (i = 0; i < _jmpToTable_size; ++i) 
        addrBuffer[i] = (_jmpToTable[i].first & LTXC::PHX_PD3x::SEG1::PD3::SEQ_GOTO_PTR_ADR) | LTXC::PHX_PD3x::SEG1::PD3::SEQ_GOTO_PTR_EN; 
    for (i = _jmpToTable_size; i < MAX_JMP_TABLE_SIZE; ++i) 
        addrBuffer[i] = 0;
    PD_PatSeqHwAccess().setJumpTableCacheLoadAddr(reg, *addrBuffer);
}
                                                       
void PD_JmpJsrTable::
buildModiStream() 
{                          
    if (_jmpFromTable.size() == 0) return;
    if (!_modiVld) {
        _modiVld = new PD_ModiStreamBuffer();
        for ( int i = 0; i < _jmpFromTable.size(); i++) {
            unsigned int startAddr = ((_jmpFromTable[i]->_jmpFromPatStartHWVecAddr)/PD_PD3PAT::PD3PAT_CH_SLICE_SODIMM_ENUM::PAR_SIZE_PER_CH_SLICE) * PD_PD3PAT::PD3PAT_CH_SLICE_SODIMM_ENUM::PAR_NUM_VEC_PER_CH_SLICE;  
            unsigned int labelOffset = _jmpFromTable[i]->_jmpFromLabelOffset;
            unsigned int opcode  = _jmpFromTable[i]->_opCode;
            unsigned int cache_index = _jmpFromTable[i]->_jmpToCacheIndex;
            unsigned int offset = _jmpFromTable[i]->_jmpToCacheOffset;
            // operand : isShort:15 jumpTarget cache index :13:8  offset 6:0
            unsigned int operand = 0;
            if (opcode == CondJump) {
                operand = (cache_index << 8) | (offset & 0x7);
            } else if (opcode == CondJSR) {
                operand = (_jmpFromTable[i]->_isShort << 15) | (cache_index << 8) | (offset & 0x7F);
            }
            _modiVld->addData(startAddr+labelOffset, 0, 0, PD_PD3PAT::OPCODE_MASK | PD_PD3PAT::OPERAND_MASK, (opcode << PD_PD3PAT::OPCODE_SHIFT_BIT) | operand);
        }
        _modiVld->endData();
    }
}
                                                       

void PD_JmpJsrTable::
setVectorJmpIndexes(Core::Register &reg) 
{                          
    if (_jmpFromTable.size() == 0) return;
    //Region_Timer rt("PD_JmpJsrTable::setVectorJmpIndexes()", __FILE__, __LINE__, 0);
    if (_modiVld)
      _modiVld->load(reg);

}


// dump member data
void PD_JmpJsrTable::
debugDump(FILE *fp, int indent) const
{
    fprintf(fp, "%sDump of PD_JmpJsrTable:\n", Indent(indent));
    fprintf(fp, "%slastUsedIndex = %d", Indent(indent+1), lastUsedIndex);
    int i;
    fprintf(fp, "\n");
    fprintf(fp, "%s_JmpFromTable:\n", Indent(indent+1));
    for ( i = 0; i < _jmpFromTable.size(); i++) {
        unsigned int jmpFrAddr = _jmpFromTable[i]->_jmpFromPatStartHWVecAddr/7 + _jmpFromTable[i]->_jmpFromLabelOffset;
        fprintf(fp, "%s_JmpFromTable[%2d]: _jmpFromAddress= 0x%08x (%8u) _jmpToCacheIndex = %2d _jmpToCacheOffset = %2d with _opCode = %s _isShort = %s\n",
                Indent(indent+2), i, jmpFrAddr, jmpFrAddr, _jmpFromTable[i]->_jmpToCacheIndex, _jmpFromTable[i]->_jmpToCacheOffset, (_jmpFromTable[i]->_opCode==CondJump) ? "JMP" : (_jmpFromTable[i]->_opCode== CondJSR) ? "JSR" : "Error", _jmpFromTable[i]->_isShort ? "Yes" : "No");
    }
    fprintf(fp, "%s_JmpToTable:\n", Indent(indent+1));
    for (i = 0; i < _jmpToTable.size(); i++) {
        fprintf(fp, "%s_jmpToTable[%2d] cache index: %2d, cache addr = 0x%08x (%8u)\n", Indent(indent+2), i, _jmpToTable[i].second, _jmpToTable[i].first, _jmpToTable[i].first);
    }
    fprintf(fp, "%sEnd Dump of PD_JmpJsrTable\n", Indent(indent));
}

// ------------------------------------------------------------------------------------------------
//                                      Class PD_PatternExecMgr
// Singleton class that creates / delivers instances of PD_PatternExec for a given burstId
// ------------------------------------------------------------------------------------------------

PD_PatternExecMgr* PD_PatternExecMgr::_instance = NULL;

// Debug printout control flags.  They're static so they can be set within the totalview
// debugger.  They should also be set if an appropriate environment variable is defined.
bool PD_PatternExec::_debugPrint = false;
bool PD_PatternExec::_captureAll = false;
bool PD_PatternExec::_singleThread = false;
bool PD_PatternExec::_stopOnFail = false;

PD_PatternExecMgr::
~PD_PatternExecMgr()
{
    for (std::map<unsigned int, PD_PatternExec *>::iterator iter = _patternExecs.begin(); iter != _patternExecs.end(); ++iter) {
        delete (*iter).second;
    }
}

// Return pointer to singleton
PD_PatternExecMgr* PD_PatternExecMgr::
getInstance()
{
    if (_instance == NULL) {
        _instance = new PD_PatternExecMgr();
        // Initialize the class members one time
        PD_PatternExec::_debugPrint = (getenv("PD_PatternExecDebug") != NULL);
        PD_PatternExec::_captureAll = (getenv("PD_CaptureAll") != NULL);
        PD_PatternExec::_singleThread = (getenv("USING_SINGLETHREAD") != NULL);
        PD_PatternExec::_stopOnFail = (getenv("PD_StopOnFail") != NULL);
    }
    
    return _instance;
}

// Return a reference to an instance of PD_PatternExec for a burstId; create one if necessary
PD_PatternExec& PD_PatternExecMgr::
getPatternExec(unsigned int burstId)
{
    std::map<unsigned int, PD_PatternExec *>::iterator iter = _patternExecs.find(burstId);
    if (iter == _patternExecs.end()) {
        PD_PatternExec* patExec = new PD_PatternExec(burstId);
        _patternExecs[burstId] = patExec;
        return *patExec;
    }
    return *((*iter).second);
}

// Marks all the pattern execs dirty so ExecPrep with be done again. This is called after
// an adapterboard change.
void PD_PatternExecMgr::
MarkExecsDirty()
{
    for(std::map<unsigned int, PD_PatternExec *>::iterator iter = _patternExecs.begin(); iter != _patternExecs.end(); ++iter) {
        PD_PatternExec* pdExec = iter->second;
        if (pdExec)
            pdExec->MarkDirty();
    }

}


// ------------------------------------------------------------------------------------------------
//                                      Class PD_PatternExec
// ------------------------------------------------------------------------------------------------

// A PatternBurst is now embedded in a PatternSetup, so there is no sharing of a PatternExec instance
// across multiple PatternSetups.  Thus there is no need for a per-section cache of PatternExec data.
// The PatternExec instance (burstId) is unique per section.

PD_PatternExec::
PD_PatternExec(unsigned int burstId) :
    _burstId(burstId), _lastSetupIdx(-1), _maxDataRatio(-1),
    _evaluateTransactionCount(-1), _allocateTransactionCount(-1), _digSlices(), _burstExecSupport(burstId)
{
//   if (_singleThread) 
//       std::cout << "Running burst in single thread" << std::endl;
}

PD_PatternExec::
~PD_PatternExec()
{
    for (std::map<int, LTXC::Core::DmaScatterBuffer *>::iterator it1 = _dmaScatter.begin(); it1 != _dmaScatter.end(); ++it1)
        if (it1 -> second != NULL)
            delete it1 -> second;
    _dmaScatter.clear();

    for (std::vector<PD_PatternExec::BurstSetup *>::iterator iter = _burstSetups.begin(); iter != _burstSetups.end(); ++iter) {
        delete *iter;
    }
}


void PD_PatternExec::
MarkDirty() 
{
    for (std::vector<PD_PatternExec::BurstSetup *>::iterator iter = _burstSetups.begin(); iter != _burstSetups.end(); ++iter) {
        PD_PatternExec::BurstSetup* burstSetup = *iter;
        burstSetup->_execPrepTransactionCount = -1;
    }
}


PD_PatternExec::BurstSetup* PD_PatternExec::
findBurstSetup(int idx) const
{
    return (idx >= 0 && idx < _burstSetups.size()) ? _burstSetups[idx] : NULL;
}

PD_PatternExec::BurstSetup* PD_PatternExec::
getBurstSetup(int idx)
{
    //Region_Timer rt("PD_PatternExec::getBurstSetup()", __FILE__, __LINE__, 0);
    BurstSetup *retBS = NULL;
    if (idx >= 0) {
        if (idx >= _burstSetups.size())
            _burstSetups.resize(idx + 1);
        if (_burstSetups[idx] == NULL)
            _burstSetups[idx] = new PD_PatternExec::BurstSetup();
        retBS = _burstSetups[idx];
    }
    return retBS;
}

// Get pointer to instrument-specific PatternLV, given a slice and generic UTLPatternSupport object
PD_PatternLV* PD_PatternExec::
getPatternLV(const UTLDigitalSlice& digSlice, const UTLPatternSupport& patSupport)
{
    //Region_Timer rt("PD_PatternExec::getPatternLV()", __FILE__, __LINE__, 0);
    PD_PatternLV* pdPatLV = NULL;
    if (!patSupport.Valid()) {
        std::stringstream msg;
        msg << "Internal error: Invalid parameter patSupport "
            << "for pattern burst \"" << getActBurstName() << "\" of digital type \"" << getHWTypeName() << "\"";
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, msg.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
    }
    else {
        unsigned int digitalTypeId = UTLPatternSupport::GetDigitalTypeId("PD");
        UTLPatternType pdPatType(PD_PAT, digitalTypeId, digSlice.GetDataRatio());

        UTLInstrPatVarSupport transLV = patSupport.GetTranslatedPatternVar(digSlice, pdPatType);
        if (transLV.Valid()) {
            pdPatLV = PD_PatternLVManager::Instance()->GetPatternLV(transLV);
        }
    }
    return pdPatLV;
}

PD_PatternExec::SliceSetup *PD_PatternExec::getPDSliceSetup(int sliceIdx)
{
    char errMsg[1000];
    int patRow = _burstExecSupport.GetPatternRow();     // patRow = -1 if no pattern row selected
    if (patRow < -1) patRow = -1;
    PD_PatternExec::BurstSetup *burstSetup = getBurstSetup(patRow + 1);
    if (burstSetup == NULL) {
        std::stringstream msg;
        msg << "Internal error: Invalid pattern row " << patRow + 1  << " "
            << "for pattern burst \"" << (const char *)(_burstExecSupport.GetFullName()) << "\" of digital type \"" << getHWTypeName() << "\".";
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, errMsg, NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return NULL;
    }
    PD_PatternExec::SliceSetup* sliceSetup = burstSetup->findSliceSetup(sliceIdx);
    if (sliceSetup == NULL) {
        std::stringstream msg;
        msg << "Internal error: Unable to find slice setup at index " << sliceIdx << " "
            << "for pattern burst \"" << (const char *)(_burstExecSupport.GetFullName()) << "\" of digital type \"" << getHWTypeName() << "\".";
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, errMsg, NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return NULL;
    }
    return sliceSetup;
}


void PD_PatternExec::getStartStopAddr(const UTLDigitalSlice& digSlice, PD_PatternLV *patLV, int dataRatio, int row, unsigned int &startAddr, unsigned int &stopAddr)
{
    unsigned int patLoadAddr = patLV->GetParallelPhysicalAddress();
    startAddr = patLoadAddr / userVecsPerSeqInstr;
    stopAddr = startAddr;
    if (_burstExecSupport.GetFlags(row) & UTL_PB_ROW_HAS_ENTRY_LABEL) {
        int srcOffset = (_burstExecSupport.GetEntryLabel(row).GetStartVector(digSlice) * dataRatio);
        int destBeginOffset, destEndOffset =0;
        int singleOffset = patLV->GetGenericDestOffset(srcOffset, destBeginOffset, destEndOffset);
        startAddr += destBeginOffset;
    }    
    if (_burstExecSupport.GetFlags(row) & UTL_PB_ROW_HAS_EXIT_LABEL) {
        int srcOffset = (_burstExecSupport.GetExitLabel(row).GetEndVector(digSlice) * dataRatio);
        int destBeginOffset, destEndOffset =0;
        int singleOffset = patLV->GetGenericDestOffset(srcOffset, destBeginOffset, destEndOffset);
        stopAddr += destBeginOffset;
    } else {
        stopAddr += (patLV->GetPatternSize() - 1);   
    }
}

// Extract jump table targets for a burst.
// If single row execution is specified, the table will be built for the currently selected row.  
// Otherwise the jump table built will be for the entire burst.
// First collect all JMP/JSR microinstructions, add them to the list then sort the list
// based on jmpToAddress, then go over the list and build up JmpJsr Cache table
bool PD_PatternExec::
buildJmpJsrTable(PD_PatternExec::BurstSetup& burstSetup, int fromPatRow, int toPatRow)
{
    bool status = true;
    char errMsg[1000];
    int lastNonReferencePatRow = toPatRow;

    // Iterate through the pattern list and find out the last non-reference pattern
    for (int row = toPatRow; row >= fromPatRow; --row) {
        UTL_PB_ROW_STATUS_FLAGS flag = _burstExecSupport.GetFlags(row);
        if (flag & UTL_PB_ROW_HAS_REF_PATTERN)  // if the pattern is reference then continue
            continue;
        else {
            lastNonReferencePatRow = row;
            break;
        }
    }
                                                            
    // Iterate through the digital slices for each pattern.  Because the data rate will be
    // different for each slice, the number of tester vectors for each slice will be different,
    // as may be the pattern load address and any label offsets for each slice.
    int dsIdx = 0;
    //Region_Timer rt("PD_PatternExec::buildJmpJsrTable()", __FILE__, __LINE__, 0);
    for (std::vector<UTLDigitalSlice>::const_iterator dsIter = _digSlices.begin(); status && (dsIter != _digSlices.end()); ++dsIter, ++dsIdx) {
        int dataRatio = (*dsIter).GetDataRatio();
        PD_PatternExec::SliceSetup* sliceSetup = burstSetup.getSliceSetup(dsIdx);
        if (sliceSetup == NULL) {
            std::stringstream msg;
            msg << "Internal error: Unable to find slice setup at index " << dsIdx << " with data ratio " << dataRatio << " "
                << "for pattern burst \"" << (const char *)(_burstExecSupport.GetFullName()) << "\" of digital type \"" << getHWTypeName() << "\".";
            UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, msg.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
            status = false;
            continue;
        }

        int toPatLoadAddr, fromPatLoadAddr;
        int toSrcOffset(-1), fromSrcOffset(-1);

        // Vector of sorted label and its related reference information for this slice
        std::vector < MyPDJmpJsrStruct > LabelVec;

        for (int row = fromPatRow; status && (row <= toPatRow); row++) {
            UTLPatternSupport patSupport = _burstExecSupport.GetPattern(row);
            if (patSupport.Valid()) {
                UTLSrcPatVarSupport fromSrcPatVar = patSupport.GetSourcePatternVar(*dsIter);
                if (fromSrcPatVar.Valid()) {
                    UTLPatternSupport fromSrcPat = fromSrcPatVar.GetParent();
                    PD_PatternLV *fromPatLV = getPatternLV(*dsIter, fromSrcPat);                    
                    if (fromPatLV != NULL) {
                        // Retrieve Start and Stop address of current execution pattern burst
                        unsigned int startAddr(0), stopAddr(0);
                        getStartStopAddr(*dsIter, fromPatLV, dataRatio, row, startAddr, stopAddr);
                        // Check if there is any branch microinstruction at the last 2 vectors of the burst segment

                        UTLPatternMicroInstrData invalidMicroData;
                        unsigned int invalidVec = -1;
                        if (stopAddr - startAddr < minVecsAfterBranch) continue;    
                        if (fromPatLV->InvalidLastVector(stopAddr, minVecsAfterBranch, invalidMicroData, invalidVec)) { 
                            std::stringstream msg;
                            msg << "For digital type \"" << getHWTypeName() << "\", pattern branch instructions on the last two vectors of any of the patterns within a pattern burst is not supported. "
                                << "For pattern burst \"" << (const char *)(_burstExecSupport.GetFullName()) << "\", detected usage of branch micro-instruction " 
                                << "\"" << invalidMicroData.GetInstStr() << "\" on vector " << invalidVec << " " 
                                << "in pattern \"" << fromSrcPatVar.GetName().c_str() << "\" at row " << row << ".  "
                                << "Pattern burst \"" << (const char *)(_burstExecSupport.GetFullName()) << "\" will not be executed."; 
                            UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, msg.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
                            status = false;
                            continue;
                        } 
                        // Check for MicroInstruction JSR, JMP
                        fromPatLoadAddr = fromPatLV->GetParallelPhysicalAddress();

                        int numRefs = fromSrcPatVar.GetNumMicroInstrRefs();
                        for (int refIdx = 0; status && (refIdx < numRefs); refIdx++) {
                            const char* refName(NULL);              
                            UTL_MicroRefType refType;

                            // Query Jump/Jsr to information
                            UTLSrcPatVarSupport toSrcPatVar = fromSrcPatVar.GetMicroInstrRef(refIdx, refName, fromSrcOffset, toSrcOffset, refType);
                            bool valid = toSrcPatVar.Valid();
                            if (valid && (refType == UTL_MICRO_REF_JMP || refType == UTL_MICRO_REF_JSR || 
                                          refType == UTL_MICRO_REF_ENDLOOP_CPU)) {
                                UTLPatternSupport toSrcPat = toSrcPatVar.GetParent();

                                // get the from location for the reference in terms of the Instr PatternLV. The Instr PatternLV
                                // can have compressed vectors, thus contain less vectors that the src PatternLV. The following
                                // converts the src pattern offset into the Instr PatternLV offset.
                                int fromDestOffset, destEndOffset =0;
                                int singleOffset = fromPatLV->GetGenericDestOffset(fromSrcOffset, fromDestOffset, destEndOffset);

                                // calculate jmpFromAddr in user term
                                unsigned int jmpToAddr = -1;
                                unsigned int jmpFromAddr = (fromPatLoadAddr / userVecsPerSeqInstr) + (fromDestOffset * dataRatio);

                                if (((jmpFromAddr < startAddr) || (jmpFromAddr > stopAddr)) && refType == UTL_MICRO_REF_JMP)
                                    continue; // not our burst

                                if (status && (refType == UTL_MICRO_REF_JMP || refType == UTL_MICRO_REF_JSR)) {
                                    unsigned int opCode = (refType==UTL_MICRO_REF_JMP) ? CondJump : CondJSR;
                                    // get patternLV for "jump to" pattern
                                    PD_PatternLV* toPatLV = getPatternLV(*dsIter, toSrcPat);
                                    if (toPatLV == NULL) {
                                        std::stringstream msg;
                                        msg << "Internal error: Unable to retrieve PD_PatternLV object for pattern \""
                                            << toSrcPatVar.GetName().c_str() << "\", "
                                            << "for pattern burst \"" << (const char *)(_burstExecSupport.GetFullName()) << "\" of digital type \"" << getHWTypeName() << "\".  "
                                            << "Pattern burst \"" << (const char *)(_burstExecSupport.GetFullName()) << "\" will not be executed.";
                                        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, msg.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
                                        status = false;
                                    }
                                    else if (toSrcOffset != -2) {  // indicates a return value needing to be skipped                              
                                        toPatLoadAddr = toPatLV->GetParallelPhysicalAddress();

                                        // get the from location for the reference in terms of the Instr PatternLV. The Instr PatternLV
                                        // can have compressed vectors, thus contain less vectors that the src PatternLV. The following
                                        // converts the src pattern offset into the Instr PatternLV offset.
                                        int toDestOffset, destEndOffset =0;
                                        int singleOffset = toPatLV->GetGenericDestOffset(toSrcOffset, toDestOffset, destEndOffset);

                                        // calculate jmpToAddr in user term
                                        jmpToAddr =  (toPatLoadAddr / userVecsPerSeqInstr) +  (toDestOffset * dataRatio);
                                        std::string label(refName); 
                                        unsigned int subrLen = 0; 
                                        if (status && (refType == UTL_MICRO_REF_JMP)) {
                                            // Validate that we are not jumping from one pattern to another.
                                            if (fromPatLV != toPatLV) {
                                                std::stringstream msg;
                                                msg << "For digital type \"" << getHWTypeName() << "\", Branching JMP and CJMP micro-instruction from one pattern to another is not allowed.  "
                                                    << "The JMP or CJMP micro instruction on vector " << fromSrcOffset
                                                    << " jumps to a label \"" << label.c_str() << "\" in a different pattern \"" << toSrcPatVar.GetName().c_str() << "\".  "
                                                    << "Pattern burst \"" << (const char *)(_burstExecSupport.GetFullName())
                                                    << "\" will not be executed."; 
                                                UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, msg.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
                                                status = false;
                                            }
                                            // Validate that we are not jumping outside of the pattern 
                                            if ( (jmpToAddr < startAddr) || (jmpToAddr > stopAddr) ) {
                                                std::stringstream msg;
                                                msg << "For digital type \"" << getHWTypeName() << "\", Branching JMP and CJMP micro-instruction outside a pattern burst is not allowed.  "
                                                    << "The JMP or CJMP micro instruction on vector " << fromSrcOffset
                                                    << " jumps to a label \"" << label.c_str() << "\" outside the vectors executed by this pattern burst.  "
                                                    << "Pattern burst \"" << (const char *)(_burstExecSupport.GetFullName())
                                                    << "\" will not be executed."; 
                                                UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, msg.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
                                                status = false;
                                            }
                                        }
                                        if (status == true) {
                                            if ((opCode == CondJump) || ((opCode == CondJSR) && (fromPatLV->SubmitJsrRef(label, fromSrcOffset, toPatLV, toSrcOffset, subrLen) == true))) {
                                                if (opCode == CondJump) {
                                                    if (jmpFromAddr == jmpToAddr) continue; // with next for (int refIdx = 0; ...)
                                                }
                                                JmpJsrRecord rec(fromPatLoadAddr, fromDestOffset * dataRatio, jmpToAddr, subrLen, opCode);
                                                // cout << "opCode = " << opCode << " jmpFromAddr = " << jmpFromAddr << "jmpToAddr = " << jmpToAddr << " stopAddr = " << stopAddr << " minUserCycleCountAtEnd = " << minUserCycleCountAtEnd << endl;
                                                // validate 192 cycles restrictions TODO may change, ask Tim
                                                bool endedInStop = false;
                                                if ((opCode == CondJump) && (row < lastNonReferencePatRow) && !(toPatLV->ValidateCycleCounts(*dsIter, jmpToAddr, stopAddr, minUserCycleCountAtEnd, endedInStop)) && endedInStop == false) {
                                                    std::stringstream msg;
                                                    msg << "For digital type \"" << getHWTypeName() << "\", no jump to label allowed within the last "
                                                        << minUserCycleCountAtEnd << " cycles of pattern burst rows, except the last row. "
                                                        << "For pattern burst \"" << (const char *)(_burstExecSupport.GetFullName()) << "\", detected jumping within last "
                                                        << minUserCycleCountAtEnd << " cycles of pattern \"" << toSrcPatVar.GetName().c_str() << "\" at row " << row << ". "
                                                        << "Pattern burst \"" << (const char *)(_burstExecSupport.GetFullName()) << "\" will not be executed."; 
                                                    UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, msg.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
                                                    status = false;                                                
                                                } else if ((opCode == CondJSR) && (row < lastNonReferencePatRow) && !(fromPatLV->ValidateCycleCounts(*dsIter, jmpFromAddr+1, stopAddr, minUserCycleCountAtEnd, endedInStop)) && endedInStop == false) {
                                                    std::stringstream msg;
                                                    msg << "For digital type \"" << getHWTypeName() << "\", no subroutine calls are allowed within the last "
                                                        << minUserCycleCountAtEnd << " cycles of pattern burst rows, except the last row. "
                                                        << "For pattern burst \"" << (const char *)(_burstExecSupport.GetFullName()) << "\", detected subroutine call within last "
                                                        << minUserCycleCountAtEnd << " cycles of pattern \"" << fromSrcPatVar.GetName().c_str() << "\" at row " << row << ". "
                                                        << "Pattern burst \"" << (const char *)(_burstExecSupport.GetFullName()) << "\" will not be executed."; 
                                                    UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, msg.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
                                                    status = false; 
                                                } else {                                               if (status == true)                                              
                                                    LabelVec.push_back(MyPDJmpJsrStruct(jmpToAddr, rec));
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        if (status == true) {
            // sort labelVec
            std::sort(LabelVec.begin(), LabelVec.end(), less_than_key());
            // Now add to cache
            bool jmpJsrStatus = true; 
            for (int i = 0; i < LabelVec.size(); i++) {
                JmpJsrRecord &st = LabelVec[i]._jmpJsrRec;
                jmpJsrStatus &= sliceSetup->_jmpJsrTable.add(st.fromPatLoadAddr, st.fromSrcOffset, st.toPatAddr, st.subrLen, st.opCode);                                    
            }

            if (jmpJsrStatus == false) {
                status = false;
                std::stringstream msg;
                msg << "For digital type \"" << getHWTypeName() << "\", each pattern burst is limited to " << MAX_JMP_TABLE_SIZE << " jump target cache entries."
                    << " Each unique JMP target usage takes a single jump target cache entry. Each unique JSR target usage can take up to 2 jump target cache entries." 
                    << " Pattern burst \"" << (const char *)(_burstExecSupport.GetFullName()) << "\""
                    << " has a total of " << LabelVec.size() << " unique JMP/JSR usages requiring " << sliceSetup->_jmpJsrTable._jmpToTable.size() << " jump target cache entries." 
                    << " Pattern burst \"" << (const char *)(_burstExecSupport.GetFullName()) << "\" will not be executed."; 
                UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, msg.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
            } 
            if (status == true) { 
                // Build MODI Stream
                sliceSetup->_jmpJsrTable.buildModiStream();
            }
        }
        // Clear LabelVec
        LabelVec.clear();
    }
    return status;
}

// Extract parallel segment order tables for a burst.  If single row execution is specified,
// the tables will be built for the currently selected row.  Otherwise the tables will be for the entire burst.
bool PD_PatternExec::
buildSegmentOrderTables(PD_PatternExec::BurstSetup& burstSetup, int fromPatRow, int toPatRow)
{
    bool status = false;
    const unsigned int rptCnt = 1;      // execute segment only once
    char errMsg[1000];
    int lastNonReferencePatRow = toPatRow;

    //Region_Timer rt("PD_PatternExec::buildSegmentOrderTables()", __FILE__, __LINE__, 0);
    // Iterate through the pattern list and find out the last non-reference pattern
    for (int row = toPatRow; row >= fromPatRow; --row) {
        UTL_PB_ROW_STATUS_FLAGS flag = _burstExecSupport.GetFlags(row);
        if (flag & UTL_PB_ROW_HAS_REF_PATTERN)  // if the pattern is reference then continue
            continue;
        else {
            lastNonReferencePatRow = row;
            break;
        }
    }

    // Iterate through the patterns and build the Parallel Segment Order table per slice
    for (int row = fromPatRow; row <= toPatRow; row++) {
        bool histCapt = (row == fromPatRow); // hist capture = true on first segment, false on others
        bool lastSeg = (row == lastNonReferencePatRow);
        UTLPatternSupport patSupport = _burstExecSupport.GetPattern(row);
        if (patSupport.Valid()) {
            // Iterate through the digital slices for each pattern.  Because the data rate will be
            // different for each slice, the number of tester vectors for each slice will be different,
            // as may the pattern load address and any label offsets for each slice.
            int dsIdx = 0;

            const bool ignoreFail = false;      // init ignore fail = false
            const bool dataCapt = false;        // init data capture = false

            PD_MTDPatternAllocator* patAlloc = PD_MTDPatternAllocator::Instance();
            for (std::vector<UTLDigitalSlice>::const_iterator dsIter = _digSlices.begin(); dsIter != _digSlices.end(); ++dsIter, ++dsIdx) {
                int dataRatio = (*dsIter).GetDataRatio();
                PD_PatternLV* patLV = getPatternLV(*dsIter, patSupport);
                if (!patLV)
                    continue;

                PD_PatternExec::SliceSetup* sliceSetup = burstSetup.getSliceSetup(dsIdx);
                if (sliceSetup == NULL) {
                    std::stringstream msg;
                    msg << "Internal error: Unable to find slice setup at index " << dsIdx << ", with data ratio " << dataRatio << " "
                        << "for pattern burst \"" << (const char *)(_burstExecSupport.GetFullName()) << "\" of digital type \"" << getHWTypeName() << "\".";
                    UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, msg.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    return false;
                    
                }
                // get resources (channels) to those in this slice that are of my instrument type
                PinML pins = _burstExecSupport.GetPins(*dsIter);
                sliceSetup->_iPinML = UTL_GetInternalPinML(pins);
                sliceSetup->_iPinML.SetFilter(getHwTypeAttr());
                const Core::Resource myRsrcs(sliceSetup->_iPinML.GetFilteredTesterBusResource());
                // Store the resource for later used
                sliceSetup->setResources(myRsrcs);
                
                // Check if more then one sites are shared in a segment then enable capture only 16 fails per pin feature
                // As long it is enable, it stay enable unless user run single site
                sliceSetup->prepareDatalogSetup(); // TODO understand datalog

                unsigned int patLoadAddr = 0xffffffff;
                unsigned int wrdLength = 0xffffffff;  // unused
                if (!(patAlloc->GetPatternInfo(patLV->GetParallelPID(), patLoadAddr, wrdLength))) {
                    std::stringstream msg;
                    msg << "Internal error: Unable to get load address/size for pattern \""
                        << (const char*)(patSupport.GetName()) << "\", with data ratio " << dataRatio
                        << " for pattern burst \"" << (const char *)(_burstExecSupport.GetFullName()) << "\" of digital type \"" << getHWTypeName() << "\".";
                    UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, msg.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    return false;
                }
                unsigned int startAddr(0), stopAddr(0);
                getStartStopAddr(*dsIter, patLV, dataRatio, row, startAddr, stopAddr);
                // dont care about reference patterns
                if (_burstExecSupport.GetFlags(row) & UTL_PB_ROW_HAS_REF_PATTERN)
                    continue;
                if (lastSeg && (row == fromPatRow))  { // just single pattern / burst 
                    if (((stopAddr - startAddr) + 1) < minUserVecsPerSinglePatBurst) {
                        std::stringstream msg;
                        msg << "For digital type \"" << getHWTypeName() 
                            << "\", minimum required number of vectors for single executed pattern burst is "
                            << minUserVecsPerSinglePatBurst << ". "
                            << "For pattern burst \"" << (const char *)(_burstExecSupport.GetFullName()) 
                            << "\", row " << row << " using pattern \"" <<  (const char *)(patSupport.GetName()) << "\" has only "
                            << ((stopAddr - startAddr) + 1) << " vector(s).  "
                            << "Pattern burst \"" << (const char *)(_burstExecSupport.GetFullName()) << "\" will not be executed."; 
                        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, msg.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
                        return false;
                    }
                } else { // if there are more patterns in the burst
                    // Validate that all table entries has atleast 8 vectors and 256 cycles except incase of HALT
                    const int minUserCycles = minUserCycleCount;
                    if (((stopAddr - startAddr) + 1) < minUserVecs) {
                        std::stringstream msg;
                        msg << "For digital type \"" << getHWTypeName() 
                            << "\", minimum required number of vectors for a pattern row in a multiple excecuted patterns burst is "
                            << minUserVecs  << ". "
                            << "For pattern burst \"" << (const char *)(_burstExecSupport.GetFullName()) 
                            << "\", row " << row << " using pattern \"" << (const char *)(patSupport.GetName()) << "\" has only "
                            << ((stopAddr - startAddr) + 1) << " vector(s).  "
                            << "Pattern burst \"" << (const char *)(_burstExecSupport.GetFullName()) << "\" will not be executed. "; 
                        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, msg.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
                        return false;
                    }
                    bool endedInStop = false;
                    if (patLV->ValidateCycleCounts(*dsIter, startAddr, stopAddr, minUserCycles, endedInStop) == false && endedInStop == false) {
                        std::stringstream msg;
                        msg << "For digital type \"" << getHWTypeName()
                            << "\", minimum required number of cycles for pattern row in a multiple executed patterns burst is "
                            << minUserCycles  << ". "
                            << "For pattern burst \"" << (const char *)(_burstExecSupport.GetFullName()) 
                            << "\", row " << row << " using pattern \"" << (const char *)(patSupport.GetName()) << "\" has less than minimum required cycles. "
                            << "Pattern burst \"" << (const char *)(_burstExecSupport.GetFullName()) << "\" will not be executed. "; 
                        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, msg.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
                        return false;
                    }
                }

                // record Parallel Segment            
                if (!(sliceSetup->_parallelSegmentTable.addSegment(startAddr, stopAddr, 
                                  rptCnt, histCapt, dataCapt, ignoreFail, lastSeg))) {
                    std::stringstream msg;
                    msg << "For digital type \"" << getHWTypeName() << "\", maximum number of patterns allowed within a burst is limited to " 
                        << maxPVSOTLength << ". "
                        << "Pattern burst \"" << (const char *)(_burstExecSupport.GetFullName()) << "\", contains more than allowed number of patterns. "
                        << "Pattern burst \"" << (const char *)(_burstExecSupport.GetFullName()) << "\" will not be executed."; 
                    UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, msg.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    return false;
                }
                status = true;
            }
        }
    }
    return status;
}

// Load the burst setup parallel segment order tables to pattern memory.
bool PD_PatternExec::
loadSegmentOrderTables(PD_PatternExec::BurstSetup& burstSetup)
{
    // Iterate through the slices and load the Parallel Segment Order tables
    // into pattern DRAM.
    // Also build map<sliceId, <vector<segmentIds>> for DPSMgr
    std::vector<unsigned int> segmentIDVect;
    bool status = true;
    bool loadFromTop = (_burstExecSupport.GetNumDigitalSlices() > 1) ? true : false;
    int numSlices = burstSetup._sliceSetups.size();
    for (unsigned int dsIdx = 0; dsIdx < numSlices; dsIdx++) {
        PD_PatternExec::SliceSetup* sliceSetup = burstSetup.findSliceSetup(dsIdx);
        if (sliceSetup == NULL) {
            char errMsg[1000];
            sprintf(errMsg, "Internal error: Unable to find slice setup at index %d for pattern burst \"%s\" of digital type \"%s\".", dsIdx, (const char *)(_burstExecSupport.GetFullName()), getHWTypeName());
            UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, errMsg, NO_SITES, UTL_VOID, __FILE__, __LINE__);
            return false;
        }
        status &= sliceSetup->_parallelSegmentTable.loadToDRAM(sliceSetup->_iPinML, sliceSetup->_segResources, loadFromTop);

        GetSegmentIds(sliceSetup->_iPinML, -1, segmentIDVect);   
        burstSetup.sliceSegmentIDVectMap[dsIdx] = segmentIDVect;
    }
    return status;
}

// Build up _digSlices list for this pattern exec
bool PD_PatternExec::
Evaluate()
{
    Region_Timer rt("PD_PatternExec::Evaluate()", __FILE__, __LINE__, 0);

//    if (_debugPrint) TODO
//        printf("PD_PatternExec::Evaluate(): Pattern Burst \"%s\"\n", (const char *)(_burstExecSupport.GetFullName());

    // Return if no change to the transaction count; we're up-to-date
    int transCount = _burstExecSupport.GetResolveTransactionCount();
    if (transCount == _evaluateTransactionCount)
        return true;
    _maxDataRatio = -1;
    _digSlices.clear();
    // get the maximum data ratio across all slices; will be the same for single row execution
    _maxDataRatio = 1;
    UTLDigitalSliceIter dsIter = _burstExecSupport.GetDigitalSliceIter();
    SitesContext site_cxt(LOADED_SITES_TYPE); // will cause LoadedSites to be enforced for the duration of this scope
    bool updateTransCount = false;
    for (dsIter.Begin(getHwTypeAttr()); !dsIter.End(); ++dsIter) {
        UTLDigitalSlice digSlice = (*dsIter);
        const UTL::PinML slicePins = _burstExecSupport.GetPins(digSlice);
        utl_IPinML iPins = UTL_GetInternalPinML(slicePins);
        iPins.SetFilter(getHwTypeAttr());
        const LTXC::Core::Resource& sliceFilteredRsrc = iPins.GetFilteredTesterBusResource();
        if (sliceFilteredRsrc.any()) {
            updateTransCount = true;
            _digSlices.push_back(digSlice); // Build list of valid digital slices to process
            int dataRatio = (digSlice).GetDataRatio();
            if (dataRatio > _maxDataRatio)
                _maxDataRatio = dataRatio;
        }
    }
    if (updateTransCount)
        _evaluateTransactionCount = transCount;

    return true;
}

// Validate burst constraints
// Validate burst:
// TODO still needed? needed for _allocateTransactionCount?
bool PD_PatternExec::
Allocate()
{
    Region_Timer rt("PD_PatternExec::Allocate()", __FILE__, __LINE__, 0);
    bool retStatus = true;
//    if (_debugPrint) TODO
//        printf("PD_PatternExec::Allocate(): Pattern Burst \"%s\"\n", (const char *)(_burstExecSupport.GetFullName());

    // Get out, if ther are no digital slices to allocate (possible if there are no PD3x pins involved)
    if (_digSlices.size() == 0) {
        return true;
    }

    // Return if no change to the transaction count; we're up-to-date
    int transCount = _burstExecSupport.GetResolveTransactionCount();
    if (transCount == _allocateTransactionCount) {
        return true;
    }
    _allocateTransactionCount = transCount;

    return retStatus;
}

// Create a BurstSetup for this burst (row-selection) if one doesn't exist.  Check the
// PatternSetup PatternBurst transaction count and rebuild and reload segment order tables
// and jump tables to DRAM and record their location.  Validate overall burst usage doesn't
// exceed the maximum size for any table.
bool PD_PatternExec::
ExecPrep()
{
    PD_TesterBusTracer TraceScope(PD_TesterBusTracer::PB_ExecPrep);
    Region_Timer rt("PD_PatternExec::ExecPrep()", __FILE__, __LINE__, 0);
    bool status = true;

    int patRow = _burstExecSupport.GetPatternRow(); // patRow = -1 if no pattern row selected
    if (patRow < -1) patRow = -1;
 
    PD_PatternExec::BurstSetup *burstSetup = getBurstSetup(patRow + 1);
    if (burstSetup == NULL) {
        char errMsg[256];
        sprintf(errMsg, "Internal error: Invalid pattern row %d for Pattern Burst \"%s\" of digital type \"%s\".", patRow + 1, (const char *)(_burstExecSupport.GetFullName()), getHWTypeName()); //SPR 161389
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, errMsg, NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return false;
    }

    // Return if no change to the transaction count; we're up-to-date
    int transCount = _burstExecSupport.GetResolveTransactionCount();
    if (transCount == burstSetup->_execPrepTransactionCount)
        return true;

    // delete any previous slice setup data, then build new slice setup data
    burstSetup->deleteSliceSetups();
    int fromPatRow = (patRow < 0) ? 0 : patRow;
    int toPatRow = (patRow < 0) ? _burstExecSupport.GetNumRows() - 1 : patRow;
    // build JSR/JMP
    SitesContext site_cxt(LOADED_SITES_TYPE); // will cause LoadedSites to be enforced for the duration of this scope
    status = buildJmpJsrTable(*burstSetup, fromPatRow, toPatRow);
    if (status == true) 
    {
        // build sot
        status = buildSegmentOrderTables(*burstSetup, fromPatRow, toPatRow);
        // load segment order tables to pattern memory
        if (status == true) {            
            status = loadSegmentOrderTables(*burstSetup);
            if (status == true) {
                burstSetup->_execPrepTransactionCount = transCount;
            }
        }
    }
    return status;
}


////////////////////////////////////////////////////////////////////////////////
class PD_LoadSetupBee: public LTXC::Cosmos::FutureData
{
public:
    PD_PatternExec::SliceSetup* _sliceSetup;
    Core::DmaScatterBuffer *_dmaBuffer;
    int _segmentId;
    Core::Resource _rsrc;
    // Eventhough they are ItemPtrList, they only contains one item since it is only one segment resource at a time
    HwStatusItems _patRunEnList, _lvlBusyList;
    bool _status;
    bool useDmaScatter; 
    LTXC::Cosmos::MicroSecDelay _remDly; // Remaining delay to rollup to parent.  
    Core::HWContext& _parContext;  // Parent thread hw context reference (Note: Only use its address/reference in sub-thread. Do NOT use its content, as they could change and are not thread-safe for accessing)
    Cosmos::BitMask _sites;        // Sites to run with under thread context (assigned during constructor and used to validate during UserCode)
    LTXC::Cosmos::MicroSecDelay &remainingDly() { return _remDly; }  
public:
    PD_LoadSetupBee(PD_PatternExec::SliceSetup* sliceSetup, int segmentId, Core::Resource rsrc, Core::DmaScatterBuffer *dmaBuffer) :
        _sliceSetup(sliceSetup), _segmentId(segmentId), _parContext(Core::HWContext::getCurrentThreadHWContext()), _rsrc(rsrc), _sites(_parContext.getSites()), _dmaBuffer(dmaBuffer), _status(true)
    {
        useDmaScatter = false;
        if (sliceSetup->_jmpJsrTable._jmpFromTable.size()) {
            useDmaScatter = true;
        }
    }
    virtual void UserCode()
    {
        Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
        bool runningInParent(&hwc == &_parContext);
        if (!runningInParent) { // If current UserCode is NOT running in parent thread, make sure current thread sites are in-sync with parent thread sites (cached during constructor).
            hwc.usDelay().clear();              // Clear any remnants from threads delay.
            if (_sites != hwc.getSites())
                Core::ResourceManager::Reference().setCurrThreadSiteMask(_sites);
        } else {
            remainingDly() = hwc.usDelay();
        }
        Core::Register& reg(hwc.getRegister());
        Core::HWContext::ResourcePusher push(hwc, _rsrc);
        if (useDmaScatter) {
            Core::HWContext::RegisterPusher regPusher1(hwc, *_dmaBuffer);
            _status = _sliceSetup->loadSetup(hwc, _segmentId);
            if (_status && _dmaBuffer->size()) {

                // loop to recover from dma interrupt
                long long TryLimit = 3;
                for (int tryCount(TryLimit); tryCount > 0; ) {
                    try {
                        reg.setResource(hwc.getResource());
                        reg.dmaScatter(*_dmaBuffer);
                        tryCount = 0; // Good dma, terminate try loop.
                    }
                    catch (LTXC::Cosmos::DmaInterrupt &err) {
                        if (--tryCount <= 0) {
                            err.prependDetail("DmaInterupt retried "+std::to_string(TryLimit)+" times", true);
                            throw err;
                        }
                    }
                    Cosmos::BaseException::clearException();
                }
            }
        } else 
            _status = _sliceSetup->loadSetup(hwc, _segmentId);
        Core::HWContext::RegisterPusher regPusher2(hwc, reg);
        // check if modi stream was ok
        if (_sliceSetup->_jmpJsrTable._jmpFromTable.size())
            pMemAcc.completeLoadStreamToPatMemory(reg);
        // cache pointers are now setup, so issue the "prime directive"
        seqAccess.primeCaches(hwc, _patRunEnList, _lvlBusyList);
        // Capture remaining delay for rollup into parent.
        if (!runningInParent) { // If current UserCode is NOT running in parent thread, make sure current thread sites are in-sync with parent thread sites (cached during constructor).
            remainingDly() = hwc.usDelay();
        } else {
            remainingDly() |= hwc.usDelay();
        }
        hwc.usDelay().clear(); // Clear thread delay so only referenced once.
    }
    void CheckForErrors();
protected:
    virtual ~PD_LoadSetupBee()     // Can be deleted only  by dispose method.
    {}
private:
    PD_PatSeqHwAccess seqAccess;
    PD_PatMemHwAccess pMemAcc;
};

void PD_LoadSetupBee::
CheckForErrors()
{
    if (hasException()) {
        if (getBaseException() != NULL)
            UTL_ReportError(UTL_ERR_INTERNAL, getBaseException() -> what());
        else if (!getStdExceptionString().empty())
            UTL_ReportError(UTL_ERR_INTERNAL, getStdExceptionString().c_str());
        else 
            UTL_ReportError(UTL_ERR_INTERNAL, "PD_LoadSetupBee::CheckForErrors() : Encountered an unknown exception in PDLoadSetup");
    }
}

// Prepare registers to execute a burst, including address pointers to segment tables and
// jump tables.  The burst is actually started later by sending a trigger from the global
// digital driver.
bool PD_PatternExec::
Execute()
{


    PD_TesterBusTracer TraceScope(PD_TesterBusTracer::PB_Execute);
    Region_Timer rt("PD_PatternExec::Execute()", __FILE__, __LINE__, 0);
    char errMsg[1000];
    bool status = true;

    // Run Evaluate(), Allocate(), and ExecPrep() in case an incremental edit of the pattern burst requires
    // updating the BurstSetup. This will do nothing (and return true) if the burst setup is already up to date.
    if (Evaluate() == false || Allocate() == false || ExecPrep() == false)
        return false;

    // Get out, if ther are no digital slices to execute (possible if there are no PD3x pins involved)
    if (_digSlices.size() == 0) {
        return true;
    }

    bool noException = false;
    try {  
        int patRow = _burstExecSupport.GetPatternRow();     // patRow = -1 if no pattern row selected
        if (patRow < -1) patRow = -1;
        PD_PatternExec::BurstSetup *burstSetup = getBurstSetup(patRow + 1);
        if (burstSetup == NULL) {
            sprintf(errMsg, "Internal error: Invalid pattern row %d for Pattern Burst \"%s\"of digital type \"%s\".", patRow + 1, (const char *)(_burstExecSupport.GetFullName()), getHWTypeName());
            UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, errMsg, NO_SITES, UTL_VOID, __FILE__, __LINE__);
            return false;
        }

        Core::HWContext& parHwc(Core::TesterBusIf().getThreadInfo().getHWContext());
        Core::Register &reg(parHwc.getRegister());
        PD_PatSeqHwAccess seqAccess;
        // This will select the correct EventFolder for HWMS or not. Can change on a per Burst basis
        PhxEventFolderMgr *event_mgr = PhxEventFolderMgr::Instance();
        if (event_mgr != NULL)
            event_mgr -> SetFolderFailType(_burstExecSupport.HasHardwareMultisite() ? PhxEventFolderMgr::PerSiteFail : PhxEventFolderMgr::GlobalFail);


        if (status == false) return status;
        {
            //Region_Timer rt("PD_PatternExec::Execute() - PD_LoadSetupBee", __FILE__, __LINE__, 0);
            int dsIdx = 0;
            // Iterate through the digital slices for this burst and set registers if they've changed since last programmed.
            for (std::vector<UTLDigitalSlice>::const_iterator dsIter = _digSlices.begin(); dsIter != _digSlices.end(); ++dsIter, ++dsIdx ) 
            {
                // Setup hardware segments within a slice.  All of my slice resources are set the same.
                PD_PatternExec::SliceSetup* sliceSetup = burstSetup->getSliceSetup(dsIdx);
                if (status && (sliceSetup != NULL)) {
                    // Extract setup that depends on runtime modifiers; results are stored to SliceSetup data.
                    status = sliceSetup->extractRuntimeSetup(_burstExecSupport, *dsIter);
                    if (status)
                    {
                        HwStatusItems patRunEnList, lvlBusyList;

                        LTXC::Cosmos::MicroSecDelay timeOut(500000);                    
                        LTXC::Cosmos::ManagedObjectVector<PD_LoadSetupBee> hive;
                        
                        PD_LoadSetupBee* bee;

                        for (Core::SegmentRsrcIter segItr(sliceSetup->_segResources); !segItr.atEnd() && status; ++segItr)
                        {
                            int segmentId = segItr->currRegisterBus()->getUid();
                            Core::DmaScatterBuffer *dmaBuffer = _dmaScatter[segmentId];
                            if (dmaBuffer == NULL) {
                                dmaBuffer = new Core::DmaScatterBuffer(reg);
                                _dmaScatter[segmentId] = dmaBuffer;
                            }
                            dmaBuffer->clear();
                            hive.push_back(new PD_LoadSetupBee(sliceSetup, segmentId, *segItr, dmaBuffer));
                        }
                        if (_singleThread) 
                        {   // serial
                            //cout << "run one by one" << endl;
                            //Region_Timer rt("PD_PatternExec::Execute() - UserCode", __FILE__, __LINE__, 0);
                            for (LTXC::Cosmos::ManagedObjectVector<PD_LoadSetupBee>::const_iterator it = hive.begin(); it != hive.end(); ++it)
                            {
                                bee = *it;
                                bee->UserCode();
                            }
                        }
                        else {
                            //cout << "run in parallel" << endl;
                            //Region_Timer rt("PD_PatternExec::Execute() - UserCode", __FILE__, __LINE__, 0);

                            Cosmos::FutureData::ThreadPool::Reserve(hive.size());
                            for (LTXC::Cosmos::ManagedObjectVector<PD_LoadSetupBee>::const_iterator it = hive.begin(); it != hive.end(); ++it)
                            {
                                bee = *it;
                                bee->triggerExecution();
                            }
                            for (LTXC::Cosmos::ManagedObjectVector<PD_LoadSetupBee>::const_iterator it = hive.begin(); it != hive.end(); ++it)
                            {
                                bee = *it;
                                bee->waitForDone(timeOut);
                                bee->CheckForErrors();
                            }
                        }
                        // join results
                        for (LTXC::Cosmos::ManagedObjectVector<PD_LoadSetupBee>::const_iterator it = hive.begin(); it != hive.end(); ++it)
                        {
                            bee = *it;
                           
                            patRunEnList.insert(patRunEnList.end(), bee->_patRunEnList.begin(), bee->_patRunEnList.end());
                            //lvlBusyList.insert(lvlBusyList.end(), bee->_lvlBusyList.begin(), bee->_lvlBusyList.end()); Mahesh revisit
                            parHwc.usDelay() |= bee->remainingDly(); // Rollup remaining delays.
                            bee->remainingDly().clear(); // Then clear so only handled once.
                        }
                        // Wait for prime and pipeline reset to be done
                        const Core::Resource mySliceRsrcs(sliceSetup->_iPinML.GetFilteredTesterBusResource());
                        Core::HWContext::ResourcePusher push(parHwc, mySliceRsrcs);

                        // TEMPORARY code to prevent burst execution errors, PD has no digital support now
                        seqAccess.waitForPrimeDone(parHwc, patRunEnList, lvlBusyList);
                    } 
                    if (status == false) return status;
                }
                else {
                    sprintf(errMsg, "Internal error: Unable to find slice setup with digital domain \"%s\", and data ratio %d for pattern burst \"%s\" of digital type \"%s\".",
                            (const char *) ((*dsIter).GetDomainName()), (*dsIter).GetDataRatio(), (const char *)(_burstExecSupport.GetFullName()), getHWTypeName());
                    UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, errMsg, NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    status = false;
                }
            }
        }

        noException = true;
    }
    UTL_COSMOS_HANDLE_EXCEPTIONS(NO_SITES, UTL_VOID)
    return (status && noException);
}


unsigned int PD_PatternExec::GetJmpJsrTableSizeForSlice(const UTLDigitalSlice &ds) const
{
    unsigned int jmpJsrTableSize = 0;
    int patRow = _burstExecSupport.GetPatternRow(); // patRow = -1 if no pattern row selected
    PD_PatternExec::BurstSetup *burstSetup = findBurstSetup(patRow + 1);
    if(burstSetup) {
        std::vector<UTLDigitalSlice>::const_iterator dsIter;
        dsIter = std::find (_digSlices.begin(), _digSlices.end(), ds);
        if (dsIter != _digSlices.end ())
        {
            int dsIdx = std::distance<std::vector<UTLDigitalSlice>::const_iterator>(_digSlices.begin(), dsIter);
            PD_PatternExec::SliceSetup* sliceSetup = burstSetup->findSliceSetup(dsIdx);
            if(sliceSetup)
                jmpJsrTableSize = sliceSetup->_jmpJsrTable._jmpToTable.size();
        }
    }
    return jmpJsrTableSize;    
}

bool PD_PatternExec::GetJmpJsrCacheIndex(const UTLDigitalSlice &ds, unsigned int toUserVecAddr, unsigned int subrLen, bool *isShort, unsigned int *index, unsigned int *offset, const std::string &label)
{
    bool status = true;
    char errMsg[1000];
    // Iterate through the digital slices for this burst and find the matching digSlice
    // then query the needed information equivalent to toUserVecAddr
    int dsIdx = 0;
    int patRow = _burstExecSupport.GetPatternRow();     // patRow = -1 if no pattern row selected
    PD_PatternExec::BurstSetup *burstSetup = getBurstSetup(patRow + 1);
    std::vector<UTLDigitalSlice>::const_iterator dsIter;
    dsIter = std::find (_digSlices.begin(), _digSlices.end(), ds);
    if (dsIter != _digSlices.end ())
    {
        int dsIdx = std::distance<std::vector<UTLDigitalSlice>::const_iterator>(_digSlices.begin(), dsIter);
        PD_PatternExec::SliceSetup* sliceSetup = burstSetup->findSliceSetup(dsIdx);
        if (!sliceSetup) {
            sprintf(errMsg,
                "Internal error: Unable to find slice Setup for digital domain \"%s\", data ratio %d for pattern burst \"%s\" of digital type \"%s\".", \
                    (const char *) ((*dsIter).GetDomainName()), (*dsIter).GetDataRatio(), (const char *)(_burstExecSupport.GetFullName()), getHWTypeName());
            UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, errMsg, NO_SITES, UTL_VOID, __FILE__, __LINE__);
            status = false;
        }
        else if (sliceSetup->_jmpJsrTable.getCacheIndex(toUserVecAddr, subrLen, isShort, index, offset) == false) {
            if (UTL_DRIVER_MANAGER::IsExtendedValidation()) {
                std::stringstream errMsg;
                errMsg << "The destinations to JSRI must be known by the pattern system as valid subroutine start addresses. "
                       << "Pattern label \"" << label.c_str() << "\" in pattern burst \"" << (const char *)(_burstExecSupport.GetFullName()) 
                       << "\" is not a valid " << getHWTypeName() << " subroutine start address.";
                UTL_ReportExtValidationError(errMsg.str().c_str());
            }
            status = false;
        }
    } else {
        sprintf(errMsg,
            "Internal error: Unable to find matching UTLDigitalSlice object for requested user vectorAddr %d with digital domain \"%s\", data ratio %d for pattern burst \"%s\"of digital type \"%s\".", \
                toUserVecAddr, (const char *) (ds.GetDomainName()), ds.GetDataRatio(), (const char *)(_burstExecSupport.GetFullName()), getHWTypeName());
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, errMsg, NO_SITES, UTL_VOID, __FILE__, __LINE__);
        status = false;
    }
    return status;
}

                                               
void PD_PatternExec::SetJSRI()
{
    PD_TesterBusTracer TraceScope(PD_TesterBusTracer::PB_Execute);
    Region_Timer rt("PD_PatternExec::SetJSRI()", __FILE__, __LINE__, 0);
    if(_burstExecSupport.HasJSRIUsage() == false)
        return;
    bool hasHardwareMultisite(_burstExecSupport.HasHardwareMultisite());
    bool isSingleValueJSRI(_burstExecSupport.IsSingleValueJSRI());
    if (!hasHardwareMultisite && !isSingleValueJSRI) {
        if (UTL_DRIVER_MANAGER::IsExtendedValidation()) {
            std::stringstream errMsg;
            errMsg << "Attempt to execute Pattern burst \"" << (const char *)(_burstExecSupport.GetFullName()) << "\""
                   << " in non-PerSite mode after calling DIGITAL.SetJSRIAddress(label) with a label that has different values for active sites.";
            UTL_ReportExtValidationError(errMsg.str().c_str());
        }
        return;
    }

    int patRow = _burstExecSupport.GetPatternRow();     // patRow = -1 if no pattern row selected
    if (patRow < -1) patRow = -1;

    PD_PatternExec::BurstSetup *burstSetup = getBurstSetup(patRow + 1);
    if (burstSetup == NULL) {
        char errMsg[256];
        sprintf(errMsg, "Internal error: Invalid pattern row %d for Pattern Burst \"%s\" of digital type \"%s\".", patRow + 1, (const char *)(_burstExecSupport.GetFullName()), getHWTypeName());  //SPR 161389
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, errMsg, NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return;
    }

    int dsIdx = 0;
    for (std::vector<UTLDigitalSlice>::const_iterator dsIter = _digSlices.begin(); dsIter != _digSlices.end(); ++dsIter, ++dsIdx) {
        int dataRatio = (*dsIter).GetDataRatio();
        PD_PatternExec::SliceSetup* sliceSetup = burstSetup->getSliceSetup(dsIdx);
        if (sliceSetup == NULL) {
            std::stringstream msg;
            msg << "Internal error: Unable to find slice setup at index " << dsIdx << " with data ratio " << dataRatio << " "
                << "for pattern burst \"" << (const char *)(_burstExecSupport.GetFullName()) << "\" of digital type \"" << getHWTypeName() << "\".";
            UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, msg.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
            continue;
        }
        if (sliceSetup->_segResources.empty()) continue; // only process slices that apply to PD pins
        PD_PatSeqHwAccess seqAccess;
        Core::HWContext& hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
        Core::HWContext::ResourcePusher pushit(hwc, sliceSetup->_segResources);
        bool doneSiteLoop = false;
        LTXC::Core::SiteHelper siteHelper;
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End() && !doneSiteLoop; ++siteItr) 
        {
            IntS jsriLabelId = ((isSingleValueJSRI == true) ? _burstExecSupport.GetJSRILabelId() : _burstExecSupport.GetJSRILabelId(UTL::SITE(*siteItr)));
            if(jsriLabelId == -1) {
                if(UTL_DRIVER_MANAGER::IsExtendedValidation()) {
                   std::stringstream errMsg;
                   errMsg << "Attempt to execute pattern burst \"" << (const char *)(_burstExecSupport.GetFullName()) << "\""  
                          << " of digital type \"" << getHWTypeName() << "\"."
                          << " which has JSRI or CJSRI micro-instructions without first calling DIGITAL.SetJSRIAddress(Label)";
                   UTL_ReportExtValidationError(errMsg.str().c_str());
               }
               if (hasHardwareMultisite == false || isSingleValueJSRI == true)
                   doneSiteLoop = true;
               continue;
            }
            PD_PLId pdPlid(*dsIter, jsriLabelId);
            std::string label = (const char *)pdPlid.GetLabelName(); 
            PD_PatternLV* pdPatLV = pdPlid.GetPatternLV();
            if (pdPatLV != NULL) {
                int patLoadAddr = pdPatLV->GetParallelPhysicalAddress();
                int labelOffset = pdPlid.GetVectorOffset();
                int jsriAddr = (patLoadAddr/7) + labelOffset * dataRatio; // TODO
                unsigned int index = 0;
                unsigned int offset = 0;
                bool isShort = true;
                unsigned int subrLen = 0;
                
                if (pdPatLV->GetSubrLength(label, labelOffset, subrLen)) 
                {
                    if (GetJmpJsrCacheIndex(*dsIter, jsriAddr, subrLen, &isShort, &index, &offset, label)) 
                    {
                        if (hasHardwareMultisite == true) {
                            if (isSingleValueJSRI) {
                                seqAccess.setJSRI(hwc, index, offset, isShort);
                                doneSiteLoop = true;
                            }
                            else {
                                Cosmos::BitMask actSite;
                                actSite += *siteItr;
                                siteHelper.changeSites(actSite);
                                seqAccess.setJSRI(hwc, index, offset, isShort);
                            }
                        }  else {
                            // if it is not HWMS, then only do first site JSRILabel (same value for all sites)
                            // and then get out of the sites loop
                            siteHelper.changeSites(LTXC::Core::ResourceManager::Reference().getLoadedSites());
                            seqAccess.setJSRI(hwc, index, offset, isShort);
                            doneSiteLoop = true;
                        }
                    }
                    else {
                        if (hasHardwareMultisite == false)
                            doneSiteLoop = true;
                        continue;
                    }
                } else {
                    std::stringstream errMsg;
                    errMsg << "Internal error in SetJSRI(): Unable to get subroutine length for label \""
                           << label.c_str() << "\" in pattern burst \"" << (const char *)(_burstExecSupport.GetFullName()) << "\"  of digital type \"" << getHWTypeName() << "\".";
                    UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, errMsg.str().c_str(),  NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    break;
                }
            } else {
                std::stringstream errMsg;
                errMsg << "Internal error in SetJSRI(): Unable to get PD_PatternLV object for label \""
                       << label.c_str() << "\" in pattern burst \"" << (const char *)(_burstExecSupport.GetFullName()) << "\" of digital type \"" << getHWTypeName() << "\".";
                UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, errMsg.str().c_str(),  NO_SITES, UTL_VOID, __FILE__, __LINE__);
                break;
            }
        }
    }
}

// Dump member data and subordinate class member data
void PD_PatternExec::
debugDump(FILE *fp, int indent) const
{
    fprintf(fp, "%sDump of PD_PatternExec for burst  \"%s\" (_burstId = %u, 0x%08x):\n", Indent(indent), (const char *)(_burstExecSupport.GetFullName()), _burstId, _burstId);
    fprintf(fp, "%s_lastSetupIdx = %d\n", Indent(indent+1), _lastSetupIdx);
    fprintf(fp, "%s_maxDataRatio = %d\n", Indent(indent+1), _maxDataRatio);

    fprintf(fp, "%s_evaluateTransactionCount = %d\n", Indent(indent+1), _evaluateTransactionCount);
    fprintf(fp, "%s_allocateTransactionCount = %d\n", Indent(indent+1), _allocateTransactionCount);
    int ds_size = _digSlices.size();
    fprintf(fp, "%sDump of _digSlices: _digSlices.size()  = %d \n", Indent(indent+1), ds_size);
    int i = 0;
    for (std::vector<UTLDigitalSlice>::const_iterator dsIter = _digSlices.begin(); dsIter != _digSlices.end(); ++dsIter) {
        UTLDigitalSlice ds = *dsIter;
        fprintf(fp, "%s_digSlices[%d]: _domainId = %d, _dataRatio = %d", Indent(indent+2), i++, ds.GetDomainId(), ds.GetDataRatio());
    }
    fprintf(fp, "%sEnd Dump of _digSlices\n", Indent(indent+1));
    // dump burst setups / slice setups
    int size = _burstSetups.size();
    for (int i = 0; i < size; ++i) {
        if (_burstSetups[i] != NULL) {
            _burstSetups[i]->debugDump(fp, indent+2);
        }
    }
}

// ------------------------------------------------------------------------------------------------
//                                      Class PD_PatternExec::BurstSetup (Done)
// ------------------------------------------------------------------------------------------------

// TODO: If we delete the slices, the allocated pattern memory will be deallocated.  Should we retain
// the slice setups so we retain the allocated memory segments and simply reuse them unless they grow in size?

// Delete all contained SliceSetups
void PD_PatternExec::BurstSetup::
deleteSliceSetups()
{
    for (std::vector<PD_PatternExec::SliceSetup *>::iterator iter = _sliceSetups.begin(); iter != _sliceSetups.end(); ++iter) {
        delete *iter;
    }
    _sliceSetups.clear();
}

// Get pointer to an existing SliceSetup given an index.  Returns NULL if entry is not found.
PD_PatternExec::SliceSetup* PD_PatternExec::BurstSetup::
findSliceSetup(int idx) const
{
    return (idx >= 0 && idx < _sliceSetups.size()) ? _sliceSetups[idx] : NULL;
}

// Get pointer to a slice burstSetup given an index.  Creates an instance of SliceSetup if not found.
PD_PatternExec::SliceSetup* PD_PatternExec::BurstSetup::
getSliceSetup(int idx)
{
    //Region_Timer rt("PD_PatternExec::Execute() - getSliceSetup", __FILE__, __LINE__, 0);
    PD_PatternExec::SliceSetup *slice = findSliceSetup(idx);
    if (slice) return slice;
    if (idx >= 0) {
        if (idx >= _sliceSetups.size())
            _sliceSetups.resize(idx + 1);
        if (_sliceSetups[idx] == NULL)
            slice = new PD_PatternExec::SliceSetup();
        _sliceSetups[idx] = slice;
        return slice;
    }
    return NULL;
}

void PD_PatternExec::BurstSetup::
debugDump(FILE *fp, int indent) const
{
    fprintf(fp, "%sDump BurstSetup: \n", Indent(indent));
    fprintf(fp, "%s_allocateTransactionCount = %d\n", Indent(indent+1), _allocateTransactionCount);
    fprintf(fp, "%s_execPrepTransactionCount = %d\n", Indent(indent+1), _execPrepTransactionCount);
    int size = _sliceSetups.size();
    for (int i = 0; i < size; ++i) {
        _sliceSetups[i]->debugDump(fp, indent+2);
    }
    fprintf(fp, "%sEnd Dump BurstSetup: \n", Indent(indent));
}

// ------------------------------------------------------------------------------------------------
//                                      Class PD_PatternExec::SliceSetup
// ------------------------------------------------------------------------------------------------



// Extract runtime modifier setup for a given slice
bool PD_PatternExec::SliceSetup::
extractRuntimeSetup(const UTLBurstExecSupport& burstExecSupport, const UTLDigitalSlice& slice)
{
    //Region_Timer rt("PD_PatternExec::SliceSetup::extractRuntimeSetup()", __FILE__, __LINE__, 0);
    static Sites savedSites = ActiveSites; 
    bool status = true;
    char errMsg[1000];

    // set default setup values
    _useStopOnFail = PD_PatternExec::_stopOnFail;
    _stopOnFail = PD_PatternExec::_stopOnFail;
    _collectSize = 0;
    _useIgnoreCount = false;
    _ignoreCount = 0;
    _useStopOnCount = false;
    _stopOnCount = 0;
    _KAPStartAddr = 0;
    _KAPNumSeqInstrs = 0;
    _checkOverflow = false;
    _enableDlog16 = false;

    PD_PatternExec &pExec = PD_PatternExecMgr::getInstance()->getPatternExec(UTLBurstExecSupport::GetActiveBurstId());
    // extract values from test method API parameters
    UTL_PB_RTVFlags rtvFlags = burstExecSupport.GetRTVFlags();
    int task;
    switch (task = UTLBurstExecSupport::GetActiveTask()) {
        
        case UTL_BURST_START:               // StartPattern()
        case UTL_BURST_TEST:                // TestPattern()
        { 
            // Setup for data logging if needed
            _collectSize = UTLBurstExecSupport::GetActiveDatalogSize();
            // deliberate fall through
        }
        
        case UTL_BURST_EXEC:            // ExecutePattern()
        case UTL_BURST_CAP_FAIL:        // CaptureFailCycles()
        case UTL_BURST_CAP_ALL:         // CaptureAllCycles()
        {

            // Handle the optional IgnoreCount parameter.  UTLBurstExecSupport::GetIgnoreCount() returns
            // either the IgnoreCount specified in a named PatternSetup burst definition, or the IgnoreCount
            // given in an API call, which overrides the value in the burst definition.
            _useIgnoreCount |= (((rtvFlags & UTL_PB_IGNCNT_CHANGE) != 0) || (savedSites != ActiveSites));
            if (_useIgnoreCount) {
                _ignoreCount = burstExecSupport.GetIgnoreCount(slice);
                if (_ignoreCount < 0) {
                    _ignoreCount = 0;
                }
                _ignoreCount *= slice.GetDataRatio();
            }
    
            // Handle the optional StopOnCount parameter, which comes from the PatternSetup burst definition.
            // StopOnCount only applies when these user APIs are used with a named burst (including those bursts
            // containing only a single pattern).  StopOnCount does not apply when these APIs are used with a
            // single named pattern.
            _useStopOnCount |= (((rtvFlags & UTL_PB_STPCNT_CHANGE) != 0) || (savedSites != ActiveSites));
            if (_useStopOnCount) {
                _stopOnCount = burstExecSupport.GetStopOnCount(slice);
                if (_stopOnCount < 0) {
                    _stopOnCount = 0;
                }
                _stopOnCount *= slice.GetDataRatio();
            }
            // Determine whether to enable max 16 fails per pin capture
            unsigned int maxFails = maxFailCaptures;
            // if it is !HWMS and shared sites per segment and more than one active sites, enableDlog16 and set maxFails to 16
            if (!(burstExecSupport.HasHardwareMultisite())) {
                if ( isSharedSegment() ) {
                    if (burstExecSupport.GetBurstActiveSites().GetNumSites() > 1) {
                        _enableDlog16 = true;
                        maxFails = maxRestrictedFailCaptures;
                    }
                } 
            }

            if (_collectSize > maxFails) {
                _collectSize = maxFails;
                _checkOverflow = true;
            }
            savedSites = ActiveSites;
        }
        break;

        default:
            break;
    }

    // If burst uses a keep-alive pattern, get the KAP start address and number of vectors.
    // This can't be done in ExecPrep() because the user can change the keep-alive pattern at
    // any time via SetKeepAlivePattern().
    if (burstExecSupport.HasKeepAliveReference()) {
        UTLPatternSupport kaPatSupport = burstExecSupport.GetKeepAlivePattern();
        if (kaPatSupport.Valid()) {
            PD_PatternLV *patLV = PD_PatternExec::getPatternLV(slice, kaPatSupport);
            if (patLV != NULL) {
                // get KAP start address and number of sequencer instructions
                _KAPNumSeqInstrs = patLV->GetPatternSize();
                if (_KAPNumSeqInstrs < minUserVecs)
                { 
                    std::stringstream msg;
                    msg << "For digital type \"" << getHWTypeName() << "\", minimum number of keep alive pattern size is " 
                        <<  minUserVecs << ". "
                        << "Active keep alive pattern \"" << patLV->GetName().c_str() << "\" used for pattern burst \"" 
                        << (const char *)(burstExecSupport.GetFullName()) << "\" contains only "
                        << _KAPNumSeqInstrs  << " vector(s)."
                        << "Pattern burst \"" << (const char *)(burstExecSupport.GetFullName()) << "\" will not be executed."; 
                    UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, msg.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    status = false;
                }

                unsigned int kapNumWrds;        // unused
                //utl_IPinML iPins = UTL_GetInternalPinML(_pinML);
                status = PD_MTDPatternAllocator::Instance()->GetPatternInfo(patLV->GetParPId(), _KAPStartAddr, kapNumWrds);
                if (status == false)
                {
                    sprintf (errMsg, "\nInternal error: Unable to get load address/size for pattern \"%s\" in the pattern burst \"%s\" of digital type \"%s\".", (const char *)(kaPatSupport.GetName()), (const char *)(burstExecSupport.GetFullName()), getHWTypeName());
                    UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, errMsg, NO_SITES, UTL_VOID, __FILE__, __LINE__);
                }
            }
        }
    }
    return status;
}


// Load a slice setup to the currently established resources for a single hardware segment.
// This function is thread-safe and can be multi-threaded with one thread per hardware segment.
bool PD_PatternExec::SliceSetup::
loadSetup(Core::HWContext& hwc, int segmentId)
{
    bool noException = false;
    unsigned int fccCtrlFlag = 0;
    if (_useStopOnFail) fccCtrlFlag = StopOnFailFlag;
    if (_useStopOnCount) fccCtrlFlag |= StopOnCountFlag;
    if (_useIgnoreCount) fccCtrlFlag |= IgnoreCountFlag;

    try {
        PD_PatSeqHwAccess seqAccess;
        PD_HistRamHwAccess histAccess;
        Core::Register &reg(hwc.getRegister());
        for (Core::SegmentRsrcIter rtr(hwc.getResource()); !rtr.atEnd(); ++rtr) {
            Core::Resource fRsrc(rtr.getFirstResourceItem());
            Core::HWContext::ResourcePusher push(hwc, fRsrc);
            reg.setResource(fRsrc);
            seqAccess.clearCacheLoadEnables(reg);
            if (fccCtrlFlag)
                seqAccess.setFccControl(reg, fccCtrlFlag, _stopOnFail, _stopOnCount, _ignoreCount);

            // reset history ram to normal mode: No Wrap, log only fails data, arm immediatly and trigger off
            histAccess.resetHistRamCapture(reg, _captureAll, _enableDlog16);

            // enable/disable keepalive pattern based on _KAPNumSeqInstrs
            if (_KAPNumSeqInstrs)
                seqAccess.setKeepAliveCacheLoadAddr(reg, _KAPStartAddr/userVecsPerSeqInstr, _KAPNumSeqInstrs);
            seqAccess.setKeepAliveEnable(reg, _KAPNumSeqInstrs > 0);

            // set segment order cache 
            _parallelSegmentTable.setCacheLoadPtrs(reg);

            // Set jump cache
            _jmpJsrTable.setCacheLoadPtrs(reg);
            _jmpJsrTable.setVectorJmpIndexes(reg);

            noException = true;
        }
    }
    UTL_COSMOS_HANDLE_EXCEPTIONS(NO_SITES, UTL_VOID)
    return (noException);
}


void PD_PatternExec::SliceSetup::
prepareDatalogSetup()
{
    // Determine whether to enable max 15 fails per pin capture
    _iPinML.SetFilter(getHwTypeAttr());
    std::map<SegmentNo, SiteNo> SegmentToSite;
    std::set<SegmentNo> SegmentSet;
    _sharedSegment = false;
 
    for (SiteIter siteItr = LoadedSites.Begin(); !siteItr.End() && !_sharedSegment; ++siteItr) {
        for (utl_IPinMLIter piter = _iPinML.Begin(*siteItr); !piter.End() && !_sharedSegment; piter++) { // walk user pins
            Core::Resource siteRsrcs = (*piter).GetTesterBusResourceItem();
            SegmentNo segmentId = siteRsrcs.getRegisterBus().getUid();
            if (SegmentSet.find(segmentId) == SegmentSet.end()) {
                SegmentSet.insert(segmentId);
                SegmentToSite[segmentId] = *siteItr;
            } else {
                if (SegmentToSite[segmentId] != *siteItr)
                    _sharedSegment = true;
            }
        }
    }
}

void PD_PatternExec::SliceSetup::
debugDump(FILE *fp, int indent) const
{
    fprintf(fp, "%sDump SliceSetup: \n", Indent(indent));  
    _parallelSegmentTable.debugDump(fp, indent+1);
    _jmpJsrTable.debugDump(fp, indent+1);
    fprintf(fp, "%s_resources = ", Indent(indent+1));
    fprintf(fp, "%ssegResources = ", Indent(indent+1));
    std::cout << _segResources << std::endl;
    fprintf(fp, "%s_stopOnFail = %s, _useStopOnFail: %s\n", Indent(indent+1),
        (_stopOnFail ? "true" : "false"), (_useStopOnFail ? "true" : "false"));
    fprintf(fp, "%s_collectSize = %d\n", Indent(indent+1), _collectSize );
    fprintf(fp, "%s_ignoreCount = %d, _useIgnoreCount: %s\n", Indent(indent+1), _ignoreCount, _useIgnoreCount ? "true" : "false");
    fprintf(fp, "%s_stopOnCount = %d, _useStopOnCount: %s\n", Indent(indent+1), _stopOnCount, _useStopOnCount ? "true" : "false");
    fprintf(fp, "%s_KAPStartAddr = 0x%x (%u)\n", Indent(indent+1), _KAPStartAddr, _KAPStartAddr);
    fprintf(fp, "%s_KAPNumSeqInstrs = %u\n", Indent(indent+1), _KAPNumSeqInstrs);
    fprintf(fp, "%s_enableDlog16 = %s\n", Indent(indent+1), _enableDlog16 ? "true" : "false");
    fprintf(fp, "%s_checkOverflow = %s\n", Indent(indent+1), _checkOverflow ? "true" : "false");
    fprintf(fp, "%s_sharedSegment = %s\n", Indent(indent+1), _sharedSegment ? "true" : "false");
}

// -------------------------------------------------------------------------------------------
//                                      Class PD_HistoryRam
// -------------------------------------------------------------------------------------------
class PD_HistRamCaptBee: public LTXC::Cosmos::FutureData
{
public:
    Core::Resource _rsrc;
    int _segmentId;
    unsigned int _startAddr;
    unsigned int _maxFails;
    std::vector<unsigned int> _addrBuffer;
    std::vector<unsigned int> _cycleBuffer;
    std::vector<unsigned int> _failDatBuffer;
    Core::HWContext& _parContext;  // Parent thread hw context reference (Note: Only use its address/reference in sub-thread. Do NOT use its content, as they could change and are not thread-safe for accessing)
    Cosmos::BitMask _sites;        // Sites to run with under thread context (assigned during constructor and used to validate during UserCode)
public:
    PD_HistRamCaptBee(int segmentId, Core::Resource rsrc, unsigned int startAddr, unsigned int maxFails) :
            _segmentId(segmentId), _parContext(Core::HWContext::getCurrentThreadHWContext()), _rsrc(rsrc), _sites(_parContext.getSites()), 
            _startAddr(startAddr), _maxFails(maxFails)
    {

    }
    virtual void UserCode()
    {
        PD_HistRamHwAccess hrAccess;
        //cout<<"_segmentId = "<< _segmentId<< "rsrc = " << _rsrc << endl;
        Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
        bool runningInParent(&hwc == &_parContext);
        if (!runningInParent) { // If current UserCode is NOT running in parent thread, make sure current thread sites are in-sync with parent thread sites (cached during constructor).
            hwc.usDelay().clear();              // Clear any remnants from threads delay.
            if (_sites != hwc.getSites())
                Core::ResourceManager::Reference().setCurrThreadSiteMask(_sites);
        }
        Core::HWContext::ResourcePusher push(hwc, _rsrc);
        unsigned int numCycleFails = hrAccess.getHistRamWriteAddressPtr(hwc);
        if (numCycleFails > 0) {
            // Depending on whether we have shared site segment, all numCyckeFails will be stored, or just user requested
            // size will be used to store in local structure data for later used
            if (numCycleFails > _maxFails)
                numCycleFails = _maxFails;
            hrAccess.getHistRamFailInfo(hwc, _startAddr, numCycleFails, _addrBuffer, _cycleBuffer, _failDatBuffer);     
        }
    }
    void CheckForErrors();
protected:
    virtual ~PD_HistRamCaptBee() {}    // Can be deleted only  by dispose method.
};

void PD_HistRamCaptBee::
CheckForErrors()
{
    if (hasException()) {
        if (getBaseException() != NULL)
            UTL_ReportError(UTL_ERR_INTERNAL, getBaseException() -> what());
        else if (!getStdExceptionString().empty())
            UTL_ReportError(UTL_ERR_INTERNAL, getStdExceptionString().c_str());
        else 
           UTL_ReportError(UTL_ERR_INTERNAL, "PD_HistRamCaptBee::CheckForErrors() : Encountered an unknown exception in PDHistRamCapture");
    }
}


void PD_HistoryRam::
retrieveHistRamCaptureData(const PinML& slicePins, unsigned int startAddr, unsigned int maxCycles)
{
    // convert slice pins to TesterBus resources of type MP (myRsrcs)
    utl_IPinML iPins = UTL_GetInternalPinML(slicePins);
    iPins.SetFilter(getHwTypeAttr());
    _myResources = iPins.GetFilteredTesterBusResource();

    if (PD_PatternExec::_debugPrint) std::cout << "PD_HistoryRam::retrieveCaptureData(), _myResources: " 
                                               << _myResources <<  std::endl;

    Core::ResourceManager &rsrcMgr(Core::ResourceManager::Reference());

    // Cleanup before filling them with fresh data
    _failingResourcesByCycle.clear();
    _failingVectorsByCycle.clear();

    LTXC::Cosmos::MicroSecDelay timeOut(500000);
    LTXC::Cosmos::ManagedObjectMap<int, PD_HistRamCaptBee> hive;
    PD_HistRamCaptBee* bee;

    for (Core::SegmentRsrcIter segItr(_myResources); !segItr.atEnd(); ++segItr)
    {
        // Just collect fail for valid Sites
        if (segItr -> siteAny()) {
            int segmentId = segItr->currRegisterBus()->getUid();
            hive.insert(segmentId, new PD_HistRamCaptBee(segmentId, *segItr, startAddr, maxCycles));
        }
    }

    Cosmos::FutureData::ThreadPool::Reserve(hive.size());
    for (LTXC::Cosmos::ManagedObjectMap<int, PD_HistRamCaptBee>::const_iterator it = hive.begin(); it != hive.end(); ++it)
    {
        bee = it->second;
        bee->triggerExecution();

    }
    for (LTXC::Cosmos::ManagedObjectMap<int, PD_HistRamCaptBee>::const_iterator it = hive.begin(); it != hive.end(); ++it)
    {
        bee = it->second;
        bee->waitForDone(timeOut);
    }
    for (LTXC::Cosmos::ManagedObjectMap<int, PD_HistRamCaptBee>::const_iterator it = hive.begin(); it != hive.end(); ++it)
    {
        bee = it->second;
        bee->CheckForErrors();
    }
    // For each segment (board) in _myResources, read back capture data beginning at the capture "startAddr"
    // for up to "maxCycles" or the number actually captured, whichever is smaller.  Store the failing
    // pin data in maps which accumulate fail data by cycle across segments.
    static const unsigned int failWrdsPerCycle = 4;
    static const int bitsPerWord = 8 * sizeof(unsigned int); // TODO
    for (Core::SegmentRsrcIter segItr(_myResources); !segItr.atEnd(); ++segItr) {
        // Just collect fail for valid Sites
        if (segItr -> siteAny()) {
            int segmentId = segItr->currRegisterBus()->getUid();
            int baseRscr = segItr->currRegisterBus()->getBaseRsrc();

            //cout << "segmentId = " << segmentId << endl;
            bee = hive.find(segmentId);
            int numCycleFails = bee->_cycleBuffer.size();
            if (numCycleFails > 0) {
                const Cosmos::BitMask &segMask(segItr.getCurrIterMask());

                // transfer data from the segment readback buffer to maps that combine cycle results across segments
                unsigned int* failDatPtr = bee->_failDatBuffer.data();
                unsigned int* addrPtr = bee->_addrBuffer.data();
                unsigned int* cyclePtr = bee->_cycleBuffer.data();
          
                for (unsigned int cycleIdx = 0; cycleIdx < numCycleFails; cycleIdx++) {
                    unsigned int vectorAddr = *addrPtr++ & histRamVecAddrMask;                                        
                    unsigned int cycleNum = *cyclePtr++;
                    int chan = 0;                                                              
                    int prntIdx = 0;
                    for (int i = 0; i < failWrdsPerCycle; i++, failDatPtr++) {
                        if (i == 3) {
                            failDatPtr++;
                            break;  // the last word is 0 and does not contain any fail info
                        }
                        int bit = 0;
                        while (chan < MAX_RESOURCES_PER_SEGMENT) { // TODO, unit testing for 80 channels
                            if (*failDatPtr & (1 << bit)) {
                                Core::ResourceItem &chanRsrc(rsrcMgr.getResourceItem(segMask.first() + chan));
                                _failingResourcesByCycle[cycleNum] |= chanRsrc;
                            }
                            if (++bit >= bitsPerWord) {
                                chan++;
                                break;
                            }
                            chan++;
                        }
                    }
                    _failingVectorsByCycle[cycleNum] = vectorAddr; 
                    // std::cout << " **** cycleNum = " << cycleNum << " failAddr = " <<  vectorAddr << std::endl;
                }
            }
        }
    }
}


// Return the number of fail cycles occur in this site
unsigned int PD_HistoryRam::
getNumHistRamCapturedCycles(UTL::SITE site, vector<unsigned int> &cycleVec) const
{
    // get my resources for the given site
    Core::ResourceManager &rsrcMgr(Core::ResourceManager::Reference());
    const Core::ResourceGroup &siteGroup(rsrcMgr.getSiteGroup(site));
    Core::Resource siteRsrcs(siteGroup);
    siteRsrcs &= _myResources;

    // Clear the content before sto start filling with fresh data
    cycleVec.clear();

    // walk captured cycles and determine which contain one or more of my site resources
    unsigned int numCycles = 0;
    if (PD_PatternExec::_debugPrint) std::cout << "PD_HistoryRam::getNumCapturedCycles()::" << std::endl;
    FailingResources::const_iterator iter = _failingResourcesByCycle.begin();
    for ( ; iter != _failingResourcesByCycle.end(); ++iter) {
        Core::Resource cycleSiteRsrcs(iter->second);
        cycleSiteRsrcs &= siteRsrcs;
        if (cycleSiteRsrcs.any()) {
            cycleVec.push_back(iter->first);
            numCycles++;
        }
    }
    return numCycles;
}

bool PD_HistoryRam::
getNextHistRamFailCycleData(unsigned int cycleNum, unsigned int& vectorAddr, Core::Resource& failingRsrcs)
{
    FailingResources::const_iterator _failingResourcesIter = _failingResourcesByCycle.find(cycleNum);
    FailingVectors::const_iterator   _failingVectorsIter   = _failingVectorsByCycle.find(cycleNum);
    if (_failingResourcesIter != _failingResourcesByCycle.end() && _failingVectorsIter != _failingVectorsByCycle.end()) {
        vectorAddr = _failingVectorsIter->second;
        failingRsrcs = _failingResourcesIter->second;
        return true;
    }
    return false;
   
}

void PD_HistoryRam::
debugDump(FILE *fp, int indent) const
{
    fprintf(fp, "%sDump of PD_HistoryRam:\n", Indent(indent));

    fprintf(fp, "%s_myResources = ", Indent(indent+1));
    std::cout << _myResources << std::endl;

    fprintf(fp, "%sFailing Resources By Cycle:\n", Indent(indent+1));
    FailingResources::const_iterator rsrcIter = _failingResourcesByCycle.begin();
    for ( ; rsrcIter != _failingResourcesByCycle.end(); ++rsrcIter) {
        fprintf(fp, "%sCycle %d: Resources = ", Indent(indent+2), rsrcIter->first);
        std::cout << rsrcIter->second << std::endl;
    }

    fprintf(fp, "%sFailing Vector Addresses By Cycle:\n", Indent(indent+1));
    FailingVectors::const_iterator itr = _failingVectorsByCycle.begin();
    for( ; itr != _failingVectorsByCycle.end(); ++itr) {
        unsigned int cycle = itr->first;
        fprintf(fp, "%sCycle %d: Vector Addr = 0x%x (%u)\n", Indent(indent+2),
                    cycle, itr->second, itr->second);
    }
    fprintf(fp, "%sEnd Dump of PD_HistoryRam\n", Indent(indent));
}

// ------------------------------------------------------------------------------------------------
//                                      Class PD_FailCaptureData
// ------------------------------------------------------------------------------------------------
// ------------------------------------------------------------------------------------------------
class PDFailCaptBee: public LTXC::Cosmos::FutureData
{
public:
    Core::Resource _rsrc;
    int _segmentId;
    unsigned int _startAddr;
    unsigned int _maxFails;
    std::vector<unsigned int> _failCaptBuffer;
    Core::HWContext& _parContext;  // Parent thread hw context reference (Note: Only use its address/reference in sub-thread. Do NOT use its content, as they could change and are not thread-safe for accessing)
    Cosmos::BitMask _sites;        // Sites to run with under thread context (assigned during constructor and used to validate during UserCode)
public:
    PDFailCaptBee(int segmentId, Core::Resource rsrc, unsigned int startAddr, unsigned int maxFails) :
            _segmentId(segmentId), _parContext(Core::HWContext::getCurrentThreadHWContext()), _rsrc(rsrc), _sites(_parContext.getSites()), _startAddr(startAddr), _maxFails(maxFails)
    {
        _failCaptBuffer.clear();
    }
    virtual void UserCode()
    {
        PD_PatCaptHwAccess captAccess;
        Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
        bool runningInParent(&hwc == &_parContext);
        if (!runningInParent) { // If current UserCode is NOT running in parent thread, make sure current thread sites are in-sync with parent thread sites (cached during constructor).
            hwc.usDelay().clear();              // Clear any remnants from threads delay.
            if (_sites != hwc.getSites())
                Core::ResourceManager::Reference().setCurrThreadSiteMask(_sites);
        }
        Core::HWContext::ResourcePusher push(hwc, _rsrc);

        //cout<<"_segmentId = "<< _segmentId<< "rsrc = " << _rsrc << endl;
        double maxNumPages = ceil(((double)_maxFails * 2.0)/63.0);
        unsigned int maxSize = static_cast<unsigned int>(static_cast<int>(maxNumPages)) * 192;

        double numPagesRead = ceil((double)captAccess.getCurrentCaptAddress(hwc)/32);
        unsigned int bufSize = static_cast<unsigned int>(static_cast<int>(numPagesRead)) * 192;
        
        if (bufSize > maxSize) {
            bufSize = maxSize;
        }
        // get from CSC_PTR, not sure if it is all 
        if (bufSize> 0) {
            // Query all raw capture data
            captAccess.getFailCaptureData(hwc, _startAddr, _failCaptBuffer, bufSize);
        }
    }
    void CheckForErrors();
protected:
    virtual ~PDFailCaptBee() {}    // Can be deleted only  by dispose method.
};

void PDFailCaptBee::
CheckForErrors()
{
    if (hasException()) {
        if (getBaseException() != NULL)
            UTL_ReportError(UTL_ERR_INTERNAL, getBaseException() -> what());
        else if (!getStdExceptionString().empty())
            UTL_ReportError(UTL_ERR_INTERNAL, getStdExceptionString().c_str());
        else 
           UTL_ReportError(UTL_ERR_INTERNAL, "PDFailCaptBee::CheckForErrors(): Encountered an unknown exception in PDHistRamCapture");
    }
}

void PD_FailCaptureData::
retrieveFailCaptureData(const PinML& slicePins, unsigned int startAddr, unsigned int maxCycles)
{

    // convert slice pins to TesterBus resources of type MP (myRsrcs)
    utl_IPinML iPins = UTL_GetInternalPinML(slicePins);
    iPins.SetFilter(getHwTypeAttr());
    _myResources = iPins.GetFilteredTesterBusResource();

    Core::ResourceManager &rsrcMgr(Core::ResourceManager::Reference());

    // Clear the content before sto start filling with fresh data
    _failingResourcesByCycle.clear();

    // For each segment (board) in _myResources, read back capture data beginning at the capture "startAddr"
    // for up to "maxCycles" or the number actually captured, whichever is smaller.  Store the failing
    // pin data in maps which accumulate fail data by cycle across segments.
    LTXC::Cosmos::MicroSecDelay timeOut(500000);
    LTXC::Cosmos::ManagedObjectMap<int, PDFailCaptBee> hive;
    PDFailCaptBee* bee;

    for (Core::SegmentRsrcIter segItr(_myResources); !segItr.atEnd(); ++segItr)
    {
        // Just collect fail for valid Sites
        if (segItr -> siteAny()) {
            Core::Resource rsrcSeg(segItr.getFirstResourceItem().getRegisterBus().getRsrcId()); // all resources of current segment
            int segmentId = segItr.getFirstResourceItem().getRegisterBus().getUid();
            hive.insert(segmentId, new PDFailCaptBee(segmentId, rsrcSeg, startAddr, maxCycles));
        }
    }
    Cosmos::FutureData::ThreadPool::Reserve(hive.size());
    for (LTXC::Cosmos::ManagedObjectMap<int, PDFailCaptBee>::const_iterator it = hive.begin(); it != hive.end(); ++it)
    {
        bee = it->second;
        bee->triggerExecution();
    }
    for (LTXC::Cosmos::ManagedObjectMap<int, PDFailCaptBee>::const_iterator it = hive.begin(); it != hive.end(); ++it)
    {
        bee = it->second;
        bee->waitForDone(timeOut);
    }
    for (LTXC::Cosmos::ManagedObjectMap<int, PDFailCaptBee>::const_iterator it = hive.begin(); it != hive.end(); ++it)
    {
        bee = it->second;
        bee->CheckForErrors();
    }

    // For each segment (board) in _myResources, read back capture data beginning at the capture "startAddr"
    // for up to "maxCycles" or the number actually captured, whichever is smaller.  Store the failing
    // pin data in maps which accumulate fail data by cycle across segments.

    for (Core::SegmentRsrcIter segItr(_myResources); !segItr.atEnd(); ++segItr) {
        // Just collect fail for valid Sites
        if (segItr -> siteAny()) {
            int segmentId = segItr->currRegisterBus()->getUid();
            //cout<<"_segmentId = "<< segmentId << endl;
            bee = hive.find(segmentId);
            int bufSize = bee->_failCaptBuffer.size();
            if ( bufSize > 0)
            {
                unsigned int *bufPtr = bee->_failCaptBuffer.data();
                const int numDWordsPerPacket = 3;
                const int numPacketsPerPage = 64;
                const int numDWordsPerPage = numPacketsPerPage * numDWordsPerPacket;
                const int boardChannels = 80;
                const int lastBitsInWord = 31;
                unsigned int hdrPacket0_31;
                unsigned int hdrPacket32_63;
                const int lastPacketBit = 31;
                unsigned int cycleNum = -1;
                bool done = false;
                
                const Cosmos::BitMask &segMask(segItr.getCurrIterMask());
                unsigned int ptrLoc = 0;
                // calculate the number of 64-packets Pages
                unsigned int numPages = bufSize / numDWordsPerPage;
                for (int Page = 0; Page < numPages && !done; Page++) {
                    hdrPacket0_31 = bee->_failCaptBuffer[ptrLoc + 189];
                    hdrPacket32_63 = bee->_failCaptBuffer[ptrLoc + 190];
                    unsigned int hdrPacket = hdrPacket0_31;
                    if ((hdrPacket32_63 >> lastPacketBit) & 1)
                        done = true;
                    int n = 0;
                    bool doneProcess = false;
                    bool testCountPacket = false;
                    // Process all packets except the last header packets
                    for (int packet = 0; packet < numPacketsPerPage - 1 && !doneProcess; packet++) {
                        if ((hdrPacket >> n ) & 1) // test count packet
                        {                        
                            if (testCountPacket==true) // 2 continuos testcount packet, end here
                                doneProcess = true;
                            else {
                                cycleNum = *bufPtr++; // first 32 bits is the count
                                bufPtr+=2;                    // skip second and the third 32 bit words are 0
                                testCountPacket = true;
                            }
                        } else { // fail packet
                            testCountPacket = false;
                            int chan = 0;                                                              
                            const int bitsPerWord = 8 * sizeof(unsigned int);
                            int prntIdx = 0;
                            for (int i = 0; i < numDWordsPerPacket; i++, bufPtr++) {
                                int bit = 0;
                                while (chan < boardChannels) {
                                    if (*bufPtr & (1 << bit)) {
                                        Core::ResourceItem &chanRsrc(rsrcMgr.getResourceItem(segMask.first() + chan));
                                        _failingResourcesByCycle[cycleNum] |= chanRsrc;
                                    }
                                    if (++bit >= bitsPerWord) {
                                        chan++;
                                        break;
                                    }
                                    chan++;
                                }
                            }
                            cycleNum++;  // update next cycleNum if next packet is also a fail packet                        
                        }
                        n++;
                        if (packet == lastBitsInWord) {
                            hdrPacket = hdrPacket32_63;
                            n = 0;
                        }
                    }
                    // skip over the 3 32-bits of HDR packets
                    bufPtr+=3;
                    // update pointer Location
                    ptrLoc += numDWordsPerPage;
                }
            }
        }
    }
}


// Return the number of fail cycles occur in this site
unsigned int PD_FailCaptureData::
getNumFailCaptureCycles(UTL::SITE site, vector<unsigned int> &cycleVec) const
{
    // get my resources for the given site
    Core::ResourceManager &rsrcMgr(Core::ResourceManager::Reference());
    const Core::ResourceGroup &siteGroup(rsrcMgr.getSiteGroup(site));
    Core::Resource siteRsrcs(siteGroup);
    siteRsrcs &= _myResources;

    // Clear the content before filling with fresh data
    cycleVec.clear();

    // walk captured cycles and determine which contain one or more of my site resources
    unsigned int numCycles = 0;
    FailingResources::const_iterator iter = _failingResourcesByCycle.begin();
    for ( ; iter != _failingResourcesByCycle.end(); ++iter) {
        Core::Resource cycleSiteRsrcs(iter->second);
        cycleSiteRsrcs &= siteRsrcs;
        if (cycleSiteRsrcs.any()) {
            cycleVec.push_back(iter->first);
            numCycles++;
        }
    }
    return numCycles;
}



bool PD_FailCaptureData::
getNextFailCaptureCycleData(unsigned int cycleNum, Core::Resource& failingRsrcs)
{
    FailingResources::const_iterator  _failingResourcesIter = _failingResourcesByCycle.find(cycleNum);
    if (_failingResourcesIter != _failingResourcesByCycle.end()) {
        failingRsrcs = _failingResourcesIter->second;
        return true;
    }
    return false;
}

// get the cycle number of the last fail captured.
unsigned int PD_FailCaptureData::getLastFailCycle()
{
    if (_failingResourcesByCycle.size() == 0) return 0;

    FailingResources::const_reverse_iterator  _failingResourcesIter = _failingResourcesByCycle.crbegin();
    return _failingResourcesIter->first;
}

// return number of fails captured independent of site
unsigned int PD_FailCaptureData::getNumFailCycles()
{
    return _failingResourcesByCycle.size();
}


void PD_FailCaptureData::
debugDump(FILE *fp, int indent) const
{
    fprintf(fp, "%sDump of PD_FailCaptureData:\n", Indent(indent));

    fprintf(fp, "%s_myResources = ", Indent(indent+1));
    std::cout << _myResources << std::endl;

    fprintf(fp, "%sFailing Resources By Cycle:\n", Indent(indent+1));
    FailingResources::const_iterator rsrcIter = _failingResourcesByCycle.begin();
    for ( ; rsrcIter != _failingResourcesByCycle.end(); ++rsrcIter) {
        fprintf(fp, "%sCycle %d: Resources = ", Indent(indent+2), rsrcIter->first);
        std::cout << rsrcIter->second << std::endl;
    }
    fprintf(fp, "%sEnd Dump of PD_FailCaptureData\n", Indent(indent));
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

PD_SiteBool::PD_SiteBool() :
    m_hwms(false), m_bool(false), m_bitmask()
{
    /* Intentionally left blank */
}

// ---------------------------------------------------------------------------

PD_SiteBool::~PD_SiteBool()
{
    /* Intentionally left blank */
}

// ---------------------------------------------------------------------------

PD_SiteBool::PD_SiteBool(const PD_SiteBool&ot) :
    m_hwms(ot.m_hwms), m_bool(ot.m_bool), m_bitmask(ot.m_bitmask)
{
    /* Intentionally left blank */
}

// ---------------------------------------------------------------------------

PD_SiteBool& PD_SiteBool::operator=(const PD_SiteBool& ot)
{
    m_hwms = ot.m_hwms;
    m_bool = ot.m_bool;
    m_bitmask = ot.m_bitmask;
    return (*this);
}

// ---------------------------------------------------------------------------

PD_SiteBool& PD_SiteBool::operator= (const bool& b)
{
    m_bool = b;
    if (m_hwms) {
        LTXC::Core::HWContext &hwc(LTXC::Core::HWContext::getCurrentThreadHWContext());
        if (b) {
            m_bitmask += hwc.getSites();
        }
        else {
            m_bitmask -= hwc.getSites();
        }
    }
    return (*this);
}

// ---------------------------------------------------------------------------

void PD_SiteBool::SetHWMS(bool hwms)
{
    m_hwms = hwms;
}

// ---------------------------------------------------------------------------

bool PD_SiteBool::GetHWMS() const
{
    return m_hwms;
}


// ---------------------------------------------------------------------------

bool PD_SiteBool::IsEqual(const bool& b, int siteIndex) const
{
    if (siteIndex && m_hwms) 
        return (m_bitmask[siteIndex] == b) ;
    else
        return (m_bool == b);
}

// ---------------------------------------------------------------------------

bool PD_SiteBool::AnyEqual(const bool& b) const
{
    if (m_hwms) {
        const LTXC::Core::HWContext &hwc(LTXC::Core::HWContext::getCurrentThreadHWContext());
        const LTXC::Cosmos::BitMask &hwc_sites = hwc.getSites();
        if (b) {
            return (m_bitmask.hasIntersect(hwc_sites));
        }
        return (m_bitmask.fullyContains(hwc_sites) ? false : true);
    }
    return (m_bool == b);
}

// ---------------------------------------------------------------------------

bool PD_SiteBool::AllEqual(const bool& b) const
{
    if (m_hwms) {
        const LTXC::Core::HWContext &hwc(LTXC::Core::HWContext::getCurrentThreadHWContext());
        const LTXC::Cosmos::BitMask &hwc_sites = hwc.getSites();
        if (b) {
            return (m_bitmask.fullyContains(hwc_sites));
        }
        return (m_bitmask.empty() || m_bitmask.isExclusive(hwc_sites));
    }
    return (m_bool == b);
}

// ---------------------------------------------------------------------------

std::ostream &operator<<(std::ostream& ostr, const PD_SiteBool& sb)
{
    ostr << "PD_SiteBool (this=" << &sb << ") { m_hwms: " << sb.m_hwms << ", m_bool: " << sb.m_bool << ", m_bitmask: " << sb.m_bitmask << " }";
    return ostr;
}
