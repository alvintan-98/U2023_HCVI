// ***************************************************************************** 

// GX_PatternLV_Verify.cpp
// ***************************************************************************** 


// Author: Gary Tellgren
// Module: GX_PatternLV_Verify.cpp
// Created: Oct 1, 2010
// Description:
//
// Change Log:
//   GLT 05/24/2016 - Create file to contain PatternVerify code.
//

#include "GX_PatternLV.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/manager/TesterBusIf.h"

#if !defined(STAND_ALONE)
    #include "GX_PatternExec.h"
    #include "XDB/Phoenix/derived/registers/PHX_GX1.h"

    #include "testerbus/manager/InstrumentTable.h"
    #include "instrument_generic/generic/Instrument.h"


#endif

#include "UTLDigitalSupport.h"
#include <vector>

#include "config/phx_gx1/GX1Globals.h"
#include <iomanip>
#include <cmath>
#include <bitset>
#include <algorithm>

// #define DEBUG_MISMATCH_ACROSS_SLOT_AND_SEGMENT 1

#define ERR_MESSAGE_LEN                         1024
const char* ev_Indent (int indent);

#if !defined(STAND_ALONE)
#include <fstream>
#include <iostream>
#include "XDB/Phoenix/derived/registers/THCTL.h"


using namespace LTXC;
using namespace GX_OPCODE;
using namespace PVPG_VECTOR_CACHE;
using namespace GX_STGPAT;
using namespace Cosmos;

using namespace LTXC::PHX_GX1;

using namespace GX;

utl_HWAttr &GetGXDigitalFilter();


using namespace LTXC;
using namespace LTXC::PHX_GX1::SEG1::STG;
using namespace LTXC::PHX_GX1::SEG1::PE;


void GX_PatternLV::
ReadPatternMemory(int slotNum, 
		  int slotSegNum,
		  unsigned int loadAddr, 
		  int startVec, 
		  int numVec, 
		  std::vector<int > chansToDump,
		  std::vector< std::vector<unsigned int> >& vecMemData,
		  std::vector<uint64_t>& vecUinstData)
{

    int numExtraVecs = 0;
    unsigned int startBufVec = loadAddr+startVec;
    if ((startBufVec % 8)  != 0) {
	unsigned int divVec = startBufVec/8;
	unsigned int newstartBufVec = divVec*8;
	numExtraVecs = startBufVec - newstartBufVec;
	startBufVec = newstartBufVec;
	numVec += numExtraVecs;
    }

    unsigned int chanPerSeg = 64;
    unsigned int chunkWordSize = 64;
    unsigned int chanPerWrd = 4;
    unsigned int vecsPerChunk = 8;
    vecUinstData.resize(numVec);
    vecMemData.resize(64);

    Core::Register &reg = Core::HWContext::getCurrentThreadHWContext().getRegister();

    LTXC::Core::Instrument *instr(LTXC::Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slotNum));
    if ( instr ) {
        LTXC::Core::RegisterBus &regBus(instr->getRegisterBusByIndex(slotSegNum));
        reg.setRegisterBus(regBus);
	
	unsigned int vecAddr = (startBufVec)*8;
        unsigned int numChunks = int((numVec + vecsPerChunk - 1) / vecsPerChunk);
        unsigned int startChunkVector = int(vecAddr/vecsPerChunk) * vecsPerChunk;
        if ( vecAddr != startChunkVector )    // Since not starting at modulo vecsPerChunk, need to add another chunk
            numChunks = numChunks + 1;
        unsigned int loadMemAddr = startChunkVector;
        reg.write(VMEM_DAT_P, loadMemAddr & VMEM_DAT_P_ADR);

        std::vector<unsigned int > buffer;
	int vecOffset = 0;
        for ( unsigned int chunk = 0; chunk < numChunks; chunk++ ) {
            // Step 1: read chunkWordSize (64) word chunk of pattern memory
            buffer.clear();
            for ( unsigned int i = 0; i < chunkWordSize; i++  ) {
                unsigned int data = reg.read(VMEM_DAT);
                buffer.push_back(data);
            }

            unsigned int startIdx = 0;
            unsigned int stopIdx  = vecsPerChunk;
	    if (numVec - vecOffset < vecsPerChunk)
		stopIdx = numVec -vecOffset;

            // Step 2: Create/Dump 8 vectors for current chunk of pattern memory
            unsigned int vecIdx = startIdx;
            while ( vecIdx < stopIdx ) { // Loops though vecIdx = 0 to 7
                // Step 2.1: Extract vector data
                unsigned int bufIdx = 0;
                unsigned int chan = 0;
                while ( chan < chanPerSeg ) { // Loops through chan = 0 to 63
                    unsigned int VecDataA = 0;
                    unsigned int VecDataB = 0;
                    unsigned int VecDataC = 0;

                    if ( (chunk * vecsPerChunk + vecIdx) < numVec ) {
                        for ( unsigned int j = 0; j < chansToDump.size(); j++ ) {
                            unsigned int segFirstChanNum = (slotSegNum - 1) * chanPerSeg;
                            unsigned int segLastChanNum = slotSegNum * chanPerSeg - 1;
                            if ( (chansToDump[j] >= segFirstChanNum) && (chansToDump[j] <= segLastChanNum) ) {
                                unsigned int segChanNum = chansToDump[j]-segFirstChanNum;
                                if ( (segChanNum/chanPerWrd)*chanPerWrd == chan ) {
                                    unsigned int chanOffset = (chan == 0) ? segChanNum : (segChanNum % chan);
                                    unsigned int mask = 0xFF << (8*chanOffset);
                                    VecDataA += (buffer[bufIdx] & mask);
                                    VecDataB += (buffer[bufIdx+16] & mask);
                                    VecDataC += (buffer[bufIdx+32] & mask);
                                }
                            }
                        }
                    }

                    for ( unsigned int chanOffset = 0; chanOffset < chanPerWrd; chanOffset++ ) { // Loops though chan1 = 0 to 3
                        unsigned int vecBit = ((VecDataA & (1 << vecIdx)) + (2 * (VecDataB & (1 << vecIdx))) + (4 * (VecDataC & (1 << vecIdx)))) >> vecIdx;
			std::vector<unsigned int>& vecChanData = vecMemData[chan+chanOffset];
			if (vecChanData.size() < numVec)
			    vecChanData.resize(numVec);

                        vecChanData[vecOffset] = vecBit;
                        VecDataA = VecDataA >> vecsPerChunk;
                        VecDataB = VecDataB >> vecsPerChunk;
                        VecDataC = VecDataC >> vecsPerChunk;
                    }
                    bufIdx += 1;
                    chan += chanPerWrd;
                }

                // Step 2.2: Extract instruction/opcode
                unsigned int instIdx = (unsigned int)(vecIdx*2 + 48);
                unsigned int opc_0_31 = buffer[instIdx] & 0xffffffff;
                unsigned int opc_32_63 = buffer[instIdx + 1] & 0xffffffff;
		uint64_t opcode = opc_0_31 | (((uint64_t)opc_32_63) << 32);
		vecUinstData[vecOffset] = opcode;

                vecIdx = vecIdx + 1;
		vecOffset++;
            }
        }

	// if we read extra vectors because the address was not mod 8, remove the extra vectors
	if (numExtraVecs > 0) {
	    for (int channel = 0; channel < 64; channel++) {
		std::vector<unsigned int>& ExpectchannelData = vecMemData[channel];
		if (ExpectchannelData.size() == 0) continue;
		ExpectchannelData.erase(ExpectchannelData.begin(), ExpectchannelData.begin() + numExtraVecs);
	    }
	    vecUinstData.erase(vecUinstData.begin(), vecUinstData.begin()+numExtraVecs);
	}
    }
}


void GX_PatternLV::
ReadDspMemory(int slotNum, 
	      int segNum, 
	      unsigned int startVec, 
	      unsigned int numVec,
	      std::vector<unsigned int>& dspMemory)
{
    unsigned int chanPerSeg = 64;
    unsigned int chunkWordSize = 64;
    unsigned int chanPerWrd = 4;
    unsigned int vecsPerChunk = 8;
    
    Core::Register &reg = Core::TesterBusIf().getThreadInfo().getHWContext().getRegister();
    
    LTXC::Core::Instrument *instr(LTXC::Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slotNum));
    if ( instr ) {
        LTXC::Core::RegisterBus &regBus(instr->getRegisterBusByIndex(segNum));
	
	unsigned int numChunks = int((numVec + vecsPerChunk - 1) / vecsPerChunk);
	unsigned int startChunkVector = int(startVec/vecsPerChunk) * vecsPerChunk;
	if ( startVec != startChunkVector )    // Since not starting at modulo vecsPerChunk, need to add another chunk
	    numChunks = numChunks + 1;
	unsigned int loadAddr = (startChunkVector / vecsPerChunk) * chunkWordSize;
        int bufsize = numChunks*64;

        dspMemory.resize( bufsize);
        ArrayOfInt dmaBuffer((int *)dspMemory.data(), bufsize, false);
        // loop to recover from dma interrupt
        long long TryLimit = 3;
        for (int tryCount(TryLimit); tryCount > 0; ) {
            try {
                reg.setRegisterBus(regBus);
                reg.write(VMEM_DAT_P, loadAddr & VMEM_DAT_P_ADR);
                reg.dmaRead(VMEM_DAT, dmaBuffer);
                tryCount = 0; // Good dma, terminate try loop.
            }
            catch (Cosmos::DmaInterrupt &err) {
                if (--tryCount <= 0) {
                    err.prependDetail("DmaInterupt retried "+std::to_string(TryLimit)+" times", true);
                    throw err;
                }
            }
            Cosmos::BaseException::clearException();
        }
	
	int numVecsToRemove = (numChunks*8 == numVec) ? 0 :  8 - (numVec % 8);
	if (numVecsToRemove > 0)
	    dspMemory.resize(bufsize - numVecsToRemove*8);
    }
}




void GX_PatternLV::
CreateVerifyDataByPgid(std::vector< std::vector<short> >& uncompressedData, 
		       int num_vectors, 
		       UTLSrcPatVarSupport &utlSrcPat,  
		       int namespaceId, 
		       UTLDigitalSlice slice,
		       std::vector< std::vector<unsigned int> >& pgidVecMemData)
{  
    GX::ResAllocatorManager *pResAllocMgr = GX::ResAllocatorManager::instance();
    GX::ResAllocator *pResAlloc = pResAllocMgr->GetResourceAllocator(namespaceId);
    GX::ResAllocatorSlice *pResAllocSlice = pResAlloc->GetSlice(slice);



    int num_pins = uncompressedData.size();
    pgidVecMemData.resize(num_pins);

    // create a 2d array pins by vec timeset values, then write the timesets per
    // vector to the file.
    for (int pgid = 0; pgid < uncompressedData.size(); pgid++) {
	if (uncompressedData[pgid].size() > 0) {

	    std::vector<int> dataLookup = pResAllocSlice->GetPatternData(pgid); // get timeset lookup for the pin
	    std::vector<int>::iterator luItr;

	    std::vector<unsigned int>& tsPinData = pgidVecMemData[pgid];
	    tsPinData.resize(num_vectors);
	    std::vector <unsigned int> ltog = utlSrcPat.GetLCellIdToGCellIdLookup(pgid);
	    
	    std::vector<short>& lcellids = uncompressedData[pgid];
	    for (int vec_offset = 0; vec_offset < num_vectors; vec_offset++) {
		short lcellid = lcellids[vec_offset];
		int gcellid = ltog[lcellid];
		UTLGCellSupport gcellIdIndex = UTLGCellSupport(gcellid);
		int data_val = dataLookup[gcellIdIndex.GetCellId()] & GX_STGPAT::STGPAT_DATA_MASK_ENUM::PAR_DATA_MASK;
		tsPinData[vec_offset] =  data_val;
	    }
	}
    }
}



void GX_PatternLV::
CreateVerifyExpectData(std::vector< std::vector<unsigned int> >& pgidVecMemData, 
		       int slot,
		       std::vector< std::vector<unsigned int> >& channelvecMemData,
		       std::vector<int>& patChannels)
			
			
{

    // map the pgid to the channel numbers for this segment and slot
    std::map <int, std::vector<int> > pgidToChannls;
    std::map <int, std::vector<int> >::iterator pgidToChannlsIter;
    channelvecMemData.resize(192);			    


    UTL::PinML patPinML = m_patLV.GetPins();
    UTL::PinML patternPins;        // Will contain the filtered pins when done.
    utl_IPinMLIter pinItr;
    GX_PatMemHwAccess pMemAcc; 
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());
    if ( patPinML.Valid() ) {
        utl_IPinML ipins = UTL_GetInternalPinML(patPinML);
        // Disable NULL_PINS and pins not of this hwType
        ipins.SetFilter(GetGXDigitalFilter());

        for ( pinItr = ipins.Begin(); !pinItr.End(); pinItr++ ) {
            const utl_PinSRec& pinRec = (*pinItr);
	    int channel = pinRec.GetBoardChannel();
            int pgid = (*pinItr).GetPgid();
	    int pinSlot = (*pinItr).GetBoardSlot();
	    if (pinSlot == slot ) {
		pgidToChannlsIter = pgidToChannls.find(pgid);
		if (pgidToChannlsIter == pgidToChannls.end()) {
		    // add a new entry for this pgid
		    std::vector<int> channels;
		    pgidToChannls[pgid] = channels;
		}
		    
		std::vector<int>& channel_list = pgidToChannls[pgid];
		channel_list.push_back(channel);
		patChannels.push_back(channel);
		    
            }
	}
    }

    
    // create the array of of TSData per channel
    std::vector< std::vector<unsigned int> >::iterator pgidIter;
    int pgid = 0;
    for (pgidIter = pgidVecMemData.begin(); pgidIter != pgidVecMemData.end(); pgidIter++) {
	std::vector<unsigned int>& pinVecMemData = *pgidIter;
	if (pinVecMemData.size() > 0) {
	    std::vector<int> channel_list = pgidToChannls[pgid];
	    std::vector<int>::iterator citer;
	    for (citer = channel_list.begin(); citer != channel_list.end(); citer++) {
		channelvecMemData[*citer] = pinVecMemData;
	    }
	}
	pgid++;
    }
}


bool GX_PatternLV::VerifyPatternBlock(std::vector< std::vector<short> >& uncompressedData, 
				      std::vector<uint64_t>& expecedUinstData,
				      std::map<int,int>& resolvedAddrsMap,
                                      std::map<int,int>& segIdMap,
				      int startVec,
				      int numVectors, 
				      UTLSrcPatVarSupport &utlSrcPat,  
				      int namespaceId, 
				      UTLDigitalSlice slice)
   
{

    bool blockGood = true;
    
    UTL::PinML patPinML = m_patLV.GetPins();
    utl_IPinML iPins = UTL_GetInternalPinML(patPinML);
    // Disable NULL_PINS and pins not of this hwType
    iPins.SetFilter(GetGXDigitalFilter());
    const LTXC::Core::Resource &patRsrcs(iPins.GetFilteredTesterBusResource());
    
    std::vector< std::vector<unsigned int> > pgidVecMemData;
    CreateVerifyDataByPgid(uncompressedData, numVectors, utlSrcPat, namespaceId, slice, pgidVecMemData);
    unsigned int loadAddr = GetParallelPhysicalAddress()/8;

    std::set<int>::iterator slotIter;
    
    LTXC::Core::SegmentRsrcIter segItr(patRsrcs);
    int slotNum = -1;
    std::vector< std::vector<unsigned int> > ExpectMemData;
    std::vector<int> patternChannels;
    for (; !segItr.atEnd(); ++segItr) {
	int newSlot = segItr->getSlotId();
        int segId = segItr->getRegisterBus().getUid();
        int slotSeg = segIdMap[segId];
	if (newSlot != slotNum) {
	    
	    // get the expectData from the pattern object for the current slot
	    slotNum = newSlot;
	    CreateVerifyExpectData(pgidVecMemData, slotNum, ExpectMemData, patternChannels);
	}
	   
	std::vector<unsigned int> HWvecUinstData;
	std::vector< std::vector<unsigned int> > HWvecMemData;
	std::vector<uint64_t> HWUinstData;
	    
	// read the pattern memory from the hardware
	GX_PatternLV::ReadPatternMemory(slotNum, slotSeg, loadAddr,  startVec, numVectors, patternChannels, HWvecMemData, HWUinstData);
	
	// check to see if the HW vector data is the same as the expect data.
	for (int channel = 0; channel < 64; channel++) {
	    bool channelGood = true;
	    std::vector<unsigned int>& ExpectchannelData = ExpectMemData[(slotSeg-1)*64 + channel];
	    if (ExpectchannelData.size() == 0) continue;
	    if (ExpectchannelData.size() == numVectors) {
		std::vector<unsigned int>& HWchannelData = HWvecMemData[channel];
		if (HWchannelData.size() != numVectors) {
		    printf ("Verify Error, Internal error, Pattern %s,  channel data for slot = %d, segment = %d,  startAddr = %d, numVecs = %d, expact and actual data are different sizes\n", GetName().c_str(),  slotNum, slotSeg, startVec, numVectors);
		    channelGood =false;
		}
		else if (std::equal(ExpectchannelData.begin(), ExpectchannelData.end(), HWchannelData.begin()) == false) {
		    printf ("Verify Error, Pattern %s,  vector data for slot = %d, segment %d, startAddr = %d, numVecs = %d, channel = %d, is not loaded correctly\n", GetName().c_str(),  slotNum, slotSeg, startVec, numVectors, channel);
		    DisplayVerifyErrors(ExpectchannelData, HWchannelData);
		    channelGood = false;
		}
	    }
	    else
		channelGood = false;
	    if (channelGood == false) {
		blockGood = false;
	    }
	}
    
    
	// check the micro-instructions
	if (expecedUinstData.size() != HWUinstData.size())
	    blockGood = false;
	else {
	    if (resolvedAddrsMap.size() > 0) {
		// adjust the jmp locations to 0 in the HWData so the expect data compares. We hage
		// no way to get the jump target cache 
		std::map<int, int>::iterator resolvedAddrsIter;
		for (resolvedAddrsIter = resolvedAddrsMap.begin(); resolvedAddrsIter != resolvedAddrsMap.end(); resolvedAddrsIter++) {
		    int offset = resolvedAddrsIter->first;
		    int loc = resolvedAddrsIter->second;
		    int block_offset = offset - startVec;
		    if (block_offset < HWUinstData.size() && block_offset >=0)
			HWUinstData[block_offset] = (HWUinstData[offset]& 0xFFF00000FFFFFFFFLL);
		}
	    }
	    if (std::equal(expecedUinstData.begin(), expecedUinstData.end(), HWUinstData.begin()) == false) {
		printf ("Verify Error, Pattern %s,  micro-instruction data for slot = %d, startAddr = %d, numVecs = %d is not loaded correctly\n", GetName().c_str(),  slotNum, startVec, numVectors);
		blockGood = false;
	    }
	}
    }
    
return blockGood;
}



bool  GX_PatternLV::
GetReolvedRefs(std::map<int, int>& resolvedAddrsMap)
{


    // get the global refrences and translate there resolved addrs to TS addresses then
    // add them to the list of Addrs/ResolvedAddrs/pids
    UTLInstrPatVarSupport PatLV(GetPatternLVId());
    int NumRefs = 0;
    //int resolvedAddr = -1;
    int dataRatio = m_dataRatio;
   

    UTLSrcPatVarSupport src_patlv = m_patLV.GetSourcePatLV();
    int num_golbal_refs = src_patlv.GetNumMicroInstrRefs();
    for (int gref_index = 0; gref_index < num_golbal_refs; gref_index++) {
	const char* refname = NULL;
	int offset =0;
	int resolved_addr = 0;
	UTL_MicroRefType ref_type;
	UTLSrcPatVarSupport resolved_patlv = src_patlv.GetMicroInstrRef(gref_index, refname, offset, resolved_addr, ref_type);
	if (resolved_patlv.Valid()) {
	    GX_PatternLV* resolved_gxpatlv = this;
	    if (resolved_patlv != src_patlv) {

		// This label is resolved in a different pattern, need to get the GX_PatternLV object
		// where this is resolved to get the resolved address

		UTLPatternSupport parent =  resolved_patlv.GetParent();
		int domain_id = m_patLV.GetDomainId();
		UTLPatternType pattype = m_patLV.GetPatternType();
		
		UTLDigitalSlice digSlice(domain_id, dataRatio);
		UTLInstrPatVarSupport dest_patlv =  parent.GetTranslatedPatternVar(digSlice, pattype);
		resolved_gxpatlv = GX_PatternLVManager::Instance()->GetPatternLV(dest_patlv.GetID());
	    }

	    if (resolved_gxpatlv == NULL) return false;
	    unsigned int loadAddr = (GetParallelPhysicalAddress()/GX_STGPAT::STGPAT_CH_SLICE_SODIMM_ENUM::PAR_SIZE_PER_CH_SLICE) * GX_STGPAT::STGPAT_CH_SLICE_SODIMM_ENUM::PAR_NUM_VEC_PER_CH_SLICE;
	    // resolved addr is in terms of user vectors (micro code locations).
	    //resolvedAddr = loadAddr + resolved_addr;
	    if (offset >0)
		// jumps are always moved up 1 vector fromt the src location,  set offset to 0 because
		// we have no way to get the jmp target cache info for a pattern.
		resolvedAddrsMap[offset-1] = 0;
	}
    }

    return true;
}


void GX_PatternLV::GetScanGwidLookup(GX::ResAllocatorSlice *pResAllocSlice,
				std::vector<unsigned int>& scanGwids,
				UTLSrcPatVarSupport &utlSrcPat, 
				std::vector<int>& validScanPins)

{

    int scanPinCount = validScanPins.size();
    for ( int scanPin = 0; scanPin < scanPinCount; scanPin++ ) {
        int pgid = validScanPins[scanPin];
	
        std::vector<short int> scanIdToLcell = utlSrcPat.GetScanIdToLCellId(pgid);
        std::vector <unsigned int> ltoGCells = utlSrcPat.GetLCellIdToGCellIdLookup(pgid);
	
        int scanIdToLcell_size = scanIdToLcell.size();
        std::vector<int> pinData = pResAllocSlice->GetPatternData(pgid); // 3-bit pattern data indexed by GCell
        int size = pinData.size();

        // only one GWID register to contain 4 entries of 2-bit data
        unsigned int gwidScanDat = 0;
        for (int scanid = 0; scanid < scanIdToLcell_size ; scanid++) {
            short int lcellid = scanIdToLcell[scanid];
            if ( lcellid == -1 )continue;
            unsigned int gcellid = ltoGCells[lcellid];
            UTLGCellSupport gcellIdIndex = UTLGCellSupport(gcellid);

            int dataBit = 0;
            int cellId = gcellIdIndex.GetCellId();
            if (cellId >= 0 && cellId < size)
                dataBit = pinData.at(gcellIdIndex.GetCellId()) & PAT_DATA_MASK_ENUM::SCAN_DATA_MASK; // higher 1 bit from PVPG and lower 2 bits from DSPG
            gwidScanDat += (dataBit << (scanid*2));
        }
	scanGwids.push_back(gwidScanDat);
    }
}


unsigned char GX_PatternLV::
TranslateScanData(int scanPin, 
		  unsigned int scanGwid,
		  std::map<unsigned short, unsigned char>& scanCellLookup,
		  unsigned short localScanData)
{
    unsigned int globalScanData = 0;
    std::map<unsigned short, unsigned char>::iterator scanLookupIter = scanCellLookup.find(localScanData);
    unsigned short lData = localScanData;
    if (scanLookupIter == scanCellLookup.end()) {
	// translate the local ScanData and add an entry into the lookup
	for (int idIndex = 0; idIndex < 4; idIndex++) {
	    int localId = lData & 0x3;
	    int globalId = (scanGwid >> (localId*2)) & 0x3;
	    globalScanData |= (globalId << (idIndex*2));
	    lData >>= 2;
	}
	scanCellLookup[localScanData] = globalScanData;
    }
    else
	globalScanData = scanLookupIter->second;
    return globalScanData;
}


void GX_PatternLV::
DisplayVerifyErrors(const std::vector<unsigned int>& expectedData, const std::vector<unsigned int>& actualData)
{
    std::vector<unsigned int>::const_iterator viter;
    int index = 0;
    for (viter = expectedData.begin(); viter != expectedData.end();viter++,index++) {
	if (*viter != actualData[index])
	    printf ("  expectedData[%d] = 0x%x, actualData[%d] = 0x%x \n",  index, *viter, index, actualData[index]);
    }
    printf ("\n");
}


bool GX_PatternLV::
VerifyScanBlock(int blockNum, 
		unsigned int startVec, 
		UTLSrcPatVarSupport &utlSrcPat, 
		std::vector<int>& validScanPins,
		std::vector<unsigned int>& scanGwids,
		std::vector<std::map<unsigned short, unsigned char>>& scanCellLookup,
		std::map<unsigned int, std::vector<unsigned int>>& segSSPinsToValidScanPins)

{
    bool blockGood = true;

    UTL::PinML patPinML =  utlSrcPat.GetScanPins();
    utl_IPinML iPins = UTL_GetInternalPinML(patPinML);
    // Disable NULL_PINS and pins not of this hwType
    iPins.SetFilter(GetGXDigitalFilter());
    const LTXC::Core::Resource &patRsrcs(iPins.GetFilteredTesterBusResource());


    int scanPinCount = validScanPins.size();
    int numScanElements = utlSrcPat.GetBlockSize(blockNum, UTL_ScanBlk);
    
    int bufferSize = ((numScanElements-1) / 4 + 1);    // 4 scan vectors compressed to a single int16.
    std::vector<std::vector<short> > unCompBlockScanData;
    unCompBlockScanData.resize(scanPinCount);
    
    // read the umcompressed scan data for all the scan pins
    for ( int scanPin = 0; scanPin < scanPinCount; scanPin++ ) {
	int pgid = validScanPins[scanPin];
	std::vector<short> &uncompDataBuffer = unCompBlockScanData[scanPin];
	uncompDataBuffer.resize(bufferSize);
	
	// Get uncompressed data for debugging. The compressed data from pattern compiler is little endian.
	int numVectorData = utlSrcPat.GetVectorData(blockNum, UTL_ScanBlk, pgid, &uncompDataBuffer[0], bufferSize, false, true);
    }

    // create the expect data based on the number of DSPGs, the DSPG Mode and maximum number of scanPins per segment
    GX_ScanSetup *scanSetup = GX_ScanSetup::getScanSetup(m_scanConfigId);
    if ( scanSetup ) {


	int scanBusCount = scanSetup->getMaxNumScanBusCount();

	int numDspg = scanSetup->getDspgCount();
	int numDspSubRows = scanSetup->getDspcCount();

        // Compute number of 32-bit words needed at 64-bit boundry for each scan channel
	int numScanWords = (((numScanElements * 2) + (64 - 1)) / 64) * 2;
	// Compute how many 32-bit words for single channel in each block
	int wordsPerDspg = 16 / numDspSubRows;
	// Compute number of 512-bits (16 words) blocks to allocate  (one 16 word block per DSPG)
	int numDspgWords = numDspg * 16;
	// Compute memSize in terms of blockSize
	int memSize = ((numScanWords + (wordsPerDspg - 1)) / wordsPerDspg) * numDspgWords;
	int num_pvpg_vecs = memSize/8;
	int numScanInputWords = numScanWords*4;

	
	std::vector<unsigned int> expectData;
	LTXC::Core::SegmentRsrcIter segItr(patRsrcs);
	int segIdx = 0;
	int slotNum = -1;
	std::vector<unsigned int> savedScanSetupToValidScanPins;

	for (; !segItr.atEnd(); ++segItr, segIdx++) {
	    unsigned int newSlot = segItr->getSlotId();
	    unsigned int slotSeg = (segIdx % 3) +1;
	    unsigned int segId = (*segItr).getRegisterBus().getUid();
	    std::vector<unsigned int> ScanSetupPinsToValidScanPins = segSSPinsToValidScanPins[segId];
	    
	    if (savedScanSetupToValidScanPins != ScanSetupPinsToValidScanPins) {
		int scanPinsCountSeg = ScanSetupPinsToValidScanPins.size();
		
		savedScanSetupToValidScanPins = ScanSetupPinsToValidScanPins;
		// get the expectData from the pattern object for the current slot
		slotNum = newSlot;
		expectData.clear();

		int scanOffset = 0;
		int scanPinIndex = 0;
		int wordOffset = 0;
		while (wordOffset < numScanInputWords) {
		    scanPinIndex = 0;
		    while (scanPinIndex < scanBusCount) {
			for (int subRowIndex = 0; subRowIndex < numDspSubRows; subRowIndex++) {
			    for (int wordIndex = 0; wordIndex < wordsPerDspg; wordIndex++) {
				int scanPin = scanPinIndex+subRowIndex;
				if (scanPin < scanPinsCountSeg && wordIndex < numScanWords) {
				    unsigned int globalScanData = 0;
				    // there are 4 input words per output word.
				    for (int byteOffset = 0; byteOffset < 4; byteOffset++) {
					int inIndex = wordOffset + wordIndex*4 +byteOffset;
					if (inIndex < bufferSize) {
					    int validScanPinIndex = ScanSetupPinsToValidScanPins[scanPin];
					    unsigned short localScanData = unCompBlockScanData[validScanPinIndex][inIndex];
					    unsigned char globalScanDataByte = TranslateScanData(validScanPinIndex, scanGwids[validScanPinIndex], scanCellLookup[validScanPinIndex], localScanData);
					    globalScanData |= (globalScanDataByte << (byteOffset<<3));
					}
				    }
				    expectData.push_back(globalScanData);
				}
				else {
				    // the data for the rest of the DspSubRows for this chunk is all 0
				    expectData.push_back(0);
				}
			    }
			}
			scanPinIndex += numDspSubRows;
		    }
		    wordOffset += wordsPerDspg*4;
		}
	    }


	    std::vector<unsigned int> HWScanData;
	    // read the pattern memory from the hardware
	    GX_PatternLV::ReadDspMemory(slotNum, slotSeg, startVec, num_pvpg_vecs, HWScanData);

	    // check the data
	    if (HWScanData.size() != expectData.size()) {
		blockGood =false;
		printf ("Verify Error, Internal error, Pattern %s,  scan data for slot = %d, segment = %d,  startAddr = %d, numVecs = %d, expact and actual data are different sizes\n", GetName().c_str(),  slotNum, slotSeg, startVec, num_pvpg_vecs);
	    }
	    else if (std::equal(expectData.begin(), expectData.end(), HWScanData.begin()) == false) {
		blockGood = false;
		printf ("Verify Error, Pattern %s,  scan data for slot = %d, segment = %d,  startAddr = %d, numVecs = %d, is not loaded correctly\n", GetName().c_str(),  slotNum, slotSeg, startVec, num_pvpg_vecs);
 		DisplayVerifyErrors(expectData, HWScanData);
		blockGood = false;
	    }

	}
    }



    return blockGood;
}

// Get the vector data for a pgid from the src pattern that correspond to the
// specified destination blockNum. The src blocks and destination blocks are not
// always the same, if the pattern is a DataRatio > 1 pattern, the destination
// pattern will contain more vectors than the source pattern for the lvectorids.
// Also the source pattern could have different block sizes if the block was split
// by an InsertVector into full block. This method takes these differences into
// acount to get the correct source data.
void GX_PatternLV::
GetSrcVecData(UTLDigitalSlice slice, 
	      int blockNum,
	      int blockOffset,
	      int blockSize,
	      int pgid,
	      int bufferSize,
	      UTLSrcPatVarSupport utlSrcPat,
	      std::vector<short> &uncompDataBuffer)

{
    int numSrcBlocks = utlSrcPat.GetNumDigitalSliceBlocks(slice);
    int numDestBlocks = m_patLV.GetNumBlocks();
    bool readDirect= false;
    if (blockNum < numSrcBlocks) {
	int srcBlockSize = utlSrcPat.GetDigitalSliceBlockSize(slice, blockNum);
	int srcBlockOffset = utlSrcPat.GetDigitalSliceBlockStartOffset(slice, blockNum);
	// check to see of the source and dest blocking is the same, if it is read
	// the ids directly from the source block using the blockNum
	if (blockOffset == srcBlockOffset && blockSize == srcBlockSize) 
	    readDirect = true;
    }
    
    if (readDirect) {
	// Get uncompressed data for debugging.
	int numVectorData = utlSrcPat.GetVectorData(blockNum, UTL_NormalBlk, pgid, &uncompDataBuffer[0], bufferSize, false, true);
    }

    else {

	// the source and desitination block size are different we need to read blockSize
	// vectors of data from the source pat into the lvectorIds and pSelIds.

	// get the first and last vector of the block in terms of the src vectors
	int dataRatio = slice.GetDataRatio();
	int vecsPerBlock = (8192/dataRatio) * dataRatio;
	
	// get the target vectors in the source pattern
	unsigned int targetVecBlkStart = blockNum * vecsPerBlock;
	unsigned int targetVecBlkEnd = targetVecBlkStart + blockSize -1;;
	
	// find the src blocks that contain the ids we need, read the blk ids and 
	// fill in the lvectorIds, and pSelIds arrays
	unsigned int blkStart = 0;
	unsigned int blkEnd = 0;
	bool done = false;
	
	// fill in the lvectorIds, the number of source blocks are different for dataRatio
	// patterns and patterns the have split blocks. Fill in the lvectorIds that correspond
	// to the destination blockNum
	uncompDataBuffer.clear();
	for (int srcBlk = 0; srcBlk < numSrcBlocks && done == false; srcBlk++) {
	    // get size of the block in the DR workspace.
	    int blockSize = utlSrcPat.GetDigitalSliceBlockSize(slice,srcBlk);
	    blkEnd = blkStart + blockSize -1;
	    if ((targetVecBlkStart >= blkStart && targetVecBlkStart <= blkEnd) || 
		(targetVecBlkEnd >= blkStart && targetVecBlkEnd <= blkEnd)) {
		// the start of the target vectors or the end of the target vectors is in this block, read the data from
		// the DataRatio1 workspace and transfer the contents to the return arrays
		std::vector<short> srcVectorData;
		srcVectorData.resize(bufferSize);
		int numVectorData = utlSrcPat.GetVectorData(srcBlk, UTL_NormalBlk, pgid, &srcVectorData[0], bufferSize, false, true);
		int startIndex = 0;
		int endIndex = numVectorData-1;
		if (targetVecBlkStart >= blkStart && targetVecBlkStart <= blkEnd)
		    startIndex = targetVecBlkStart - blkStart;
		if (targetVecBlkEnd >= blkStart && targetVecBlkEnd <= blkEnd) {
		    endIndex = targetVecBlkEnd - blkStart;
		    done = true;
		}
		for (int vecIndex=startIndex; vecIndex <= endIndex; vecIndex++) {
		    uncompDataBuffer.push_back(srcVectorData[vecIndex]);
		}
	    }
	    blkStart += blockSize;
	}
    }
}


bool GX_PatternLV::
VerifyPattern(UTLDigitalSlice slice)
{
    printf ("Start PatternVerify Pattern %s, DomainId = %d, DataRatio = %d \n", GetName().c_str(), slice.GetDomainId(), slice.GetDataRatio());

    // get pin information needed to do the verify
    const std::vector<int> &pgidToSigIdLookup = GX::ResAllocatorManager::instance()->GetPgidToSignalIdVector();
    std::vector<int> validPins;      // sig index yields pgid for patternPins - built during filtering
    std::vector<int> sigIdLookup;    // index by pgid yields sigId
    int largestPgid = 0;


    UTL::PinML patPinML = m_patLV.GetPins();
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    if ( patPinML.Valid() ) {
        utl_IPinML iPins = UTL_GetInternalPinML(patPinML);
        // Disable NULL_PINS and pins not of this hwType
        iPins.SetFilter(GetGXDigitalFilter());

	for (utl_IPinMLIter pinItr = iPins.Begin(NO_SITES); !pinItr.End(); pinItr++ ) {
            const utl_PinSRec& pinRec = (*pinItr);
	    int pgid = pinRec.GetPgid();
	    largestPgid = (pgid > largestPgid) ? pgid : largestPgid;
	    validPins.push_back(pgid);
	    int sigId = (pgidToSigIdLookup.size() > 0) ? pgidToSigIdLookup[pgid] : -1;
	    sigIdLookup.push_back(sigId);
	}
    }




    int vec_offset = 0;
    bool verifyStatus = true;
    UTLPatternSupport utlPat = m_patLV.GetParent();
    UTLSrcPatVarSupport utlSrcPat =  m_patLV.GetSourcePatLV();
    int numBlocks = m_patLV.GetNumBlocks();
    int signalCount = validPins.size();
    std::vector<std::vector<short> > unCompBlockVectorData;
    unCompBlockVectorData.resize(largestPgid + 1);
    int blockVectorCount = utlPat.GetVectorBlockSize();
    int bufferSize = blockVectorCount;
    char errMsg[1024];
    int namespaceId = utlPat.GetPatternNameSpace().GetID();


    // create a map between segId and segIndex;
    
    std::map<int, int> segIdToSegIndex;
    LTXC::Core::Resource allGXChannels("GX1");
    allGXChannels |= LTXC::Core::Resource("GX1_256");
    LTXC::Core::SegmentRsrcIter segItr(allGXChannels);
    int segIndex = 1;
    for (; !segItr.atEnd(); ++segItr) {
	int slotSeg = 0;
        int segId = segItr->getRegisterBus().getUid();
        segIdToSegIndex[segId] = segIndex;
        segIndex++;
    }

    GX::ResAllocatorManager *pResAllocMgr = GX::ResAllocatorManager::instance();
    if (pResAllocMgr == NULL)
    {
	sprintf(errMsg, "Problems encounted in \"VerifyPattern\" obtaining resource manager.");
	UTL_ReportError(UTL_ERR_INVALID_CONTEXT, errMsg);
	return false;
    }

    GX::ResAllocator *pResAlloc = pResAllocMgr->GetResourceAllocator(namespaceId);
    if (pResAlloc == NULL)
    {
	sprintf(errMsg, "Problems encounted in \"VerifyPattern\" obtaining resource allocator for namespaceId<%d>d>.", namespaceId);
	UTL_ReportError(UTL_ERR_INVALID_CONTEXT, errMsg);
	return false;
    }

    GX::ResAllocatorSlice *pResAllocSlice = pResAlloc->GetSlice(slice);
    if (pResAllocSlice == NULL)
    {
	sprintf(errMsg, "Problems encounted in \"VefiryPattern\" obtaining resource allocator for DomainId<%d> and DataRatio<%d>.", slice.GetDomainId(), slice.GetDataRatio());
	UTL_ReportError(UTL_ERR_INVALID_CONTEXT, errMsg);
	return false;
    }

    //int vectorStatus = true;
    std::map<int, int> resolvedAddrsMap;
    verifyStatus = GetReolvedRefs(resolvedAddrsMap);
    if (verifyStatus == false) {
	printf ("PatternVerify failed, cannot get resolve the pattern references.\n");
	sprintf(errMsg, "PatternVerify failed, cannot get resolve the pattern references.");
	UTL_ReportError(UTL_ERR_INVALID_CONTEXT, errMsg);
	return false;
    }

    for (int currentBlock = 0; currentBlock < numBlocks; currentBlock++)
    {


	unsigned int* dataPtr = NULL;
	
	// Get micro instruction data : Get Indirect Data which was written using AllocateTSBlockData() by translator.
	unsigned int indirectSize = 0;
	std::vector<unsigned int> indirectBuf;
	// index GX_WS_BLOCK_DATA_SIZE contains buffer size needed for getting data blob
	int size = sizeof(unsigned int);
	/*int bytesRead =*/ m_patLV.GetTSBlockData(currentBlock, GX_WS_BLOCK_DATA_SIZE, (void *)&indirectSize, size, false, true);
	if (indirectSize > 0)   {
	    indirectBuf.resize(indirectSize);
	    dataPtr = &(indirectBuf[0]);
	    // index GX_WS_BLOCK_DATA contains data blob
	    /*bytesRead =*/ m_patLV.GetTSBlockData(currentBlock, GX_WS_BLOCK_DATA, (void *&)dataPtr, indirectSize, false, true);
	}
	if (dataPtr == NULL)  {
	    char errMsg[1024];
	    sprintf(errMsg, "PatternVerify internal error, Cannot read micro-instructions from pattern object.");
	    UTL_ReportError(UTL_ERR_INVALID_CONTEXT, errMsg);
	    return false;
	}

	GX_InstrData instrData;
	instrData.Serialize(dataPtr);
	int numOpcodes = instrData.GetElemCount();

	// get the pattern vector data from the source patternlv object
	bool blockGood = true;
	for (int sigIdx = 0; sigIdx < signalCount; sigIdx++)
	{
	    int pgid = validPins[sigIdx];
	    if (sigIdLookup.size() > 0)
	    {
		// uncompressed data for debug
		std::vector<short> &uncompDataBuffer = unCompBlockVectorData[pgid];
		uncompDataBuffer.resize(bufferSize);
		GetSrcVecData(slice, currentBlock, vec_offset, numOpcodes, pgid, bufferSize, utlSrcPat, uncompDataBuffer);
	    }
	    else
	    {
		sprintf(errMsg, "Problems encountered in \"VerifyPattern\" SignalID lookup table is empty.");
		UTL_ReportError(UTL_ERR_INVALID_CONTEXT, errMsg);
		return false;
	    }
	}

	// Get the local to global mapping for the patternSelect ids for this pattern.
	// These are slice based local patternSelect ids that are seen on the vector.
	std::vector<unsigned int> ltog_psel_array = utlSrcPat.GetLPSelIdToPSelIdLookup();
	// Get info from Resource Allocator where we mapped each global patternSelectId
	// to an entry in the PSEL Map.  Get the index where the PSel channel settings for
	// this patternSelect id are stored in the map.

	std::vector<int> pselExpectData;
        std::vector<int> vPSel = pResAllocSlice->GetPatSelectAddr();
	std::vector<int> vGTS = pResAllocSlice->GetGlobalTimesets();
	std::vector<unsigned int> dataRatioGwids;
        std::vector<unsigned int> vectorIdToGwidLookup;
        int status = BuildLVectorIdToGwidLookup(vectorIdToGwidLookup, utlSrcPat);


	// Get expected micro instruction data
	
	
	std::vector<uint64_t> expectUnist;
	GX_PatMemHwAccess pMemAcc;
	const std::map<unsigned int, int>& globalRptIAddr = pResAllocSlice->GetRPTIAddr();

	// modify jsr opcodes to jsrm for refrences that are calling MSPG pattern subroutines
	if (m_modify_to_mjsr.size() > 0) {
	    std::vector<unsigned int>::iterator mspg_iter;
	    for (mspg_iter = m_modify_to_mjsr.begin(); mspg_iter != m_modify_to_mjsr.end(); mspg_iter++) {
		instrData.ModifyJsrInstrToJsrM(*mspg_iter);
	    }
	}
	

	std::vector<unsigned int> patternSelectIds;
	std::vector<int> lvectorids;
	GetSrcIds(slice, currentBlock, vec_offset, numOpcodes, utlSrcPat, true, lvectorids, patternSelectIds);

	
	// only get the RPTI local table once.
	unsigned int rptValue = 0;
	for (int opcodeOffset = 0; opcodeOffset < numOpcodes; opcodeOffset++) {
	    unsigned int tmp[2];
	    unsigned int *tmpPtr = tmp;
	    unsigned int opcode;

	    // Get expected PatSelect information
	    unsigned int localPselId = patternSelectIds[opcodeOffset];
	    unsigned int globalPSelId = ltog_psel_array[localPselId];
	    UTLPatSelectSupport utlPatSel = UTLPatSelectSupport(globalPSelId);
	    int psel = vPSel[utlPatSel.GetPatSelIdIndex()];
	    instrData[opcodeOffset].SetPatSrcSel(psel);	    

	    // Get expected Period Timset
	    // set global timeset
	    unsigned int vecId = opcodeOffset/m_dataRatio;
	    unsigned int vidOffset = opcodeOffset % m_dataRatio;
	    unsigned int vidx = lvectorids[vecId];
	    unsigned int gwid = vectorIdToGwidLookup[vidx];
	    if (m_dataRatio > 1) {
		if (vidOffset == 0) {
		    // get the gwids for each dataRatio index
		    UTLDomainGWidSupport dgwidID(gwid);
		    dgwidID.GetGWidIds(slice, dataRatioGwids);
		}
		gwid = dataRatioGwids[vidOffset];
	    }
	    
	    UTLGWidSupport gwidID(gwid);
	    unsigned int gwidIdx = gwidID.GetCellId();
	    unsigned int tSet = vGTS[gwidIdx];
	    instrData[opcodeOffset].SetTimeSet(tSet);

	    // Get expected opcode 

	    instrData[opcodeOffset].GetOpcode(&opcode);
	    if (instrData[opcodeOffset].ContainsMatchPipeline()) {
		unsigned int operand = utlPat.GetPatternMatchPipeline() -2;
		instrData[opcodeOffset].SetOperand(operand);
	    }
	    
	    if (opcode == CondIndirRpt) {
		// convert to global indirect data address
		unsigned int operand;
		int rptIindex = 0;
		instrData[opcodeOffset].GetOperand(&operand);
		unsigned int rptValue = GetRptIByIndex(operand);
		const std::map<unsigned int, int> ::const_iterator globalRptIterator = globalRptIAddr.find(rptValue);
	    if (globalRptIterator != globalRptIAddr.end()) // found the value in the table
		{
		    rptIindex = globalRptIterator->second;
		}
	    else
		{
		    sprintf(errMsg, "Unable to process the micro instruction <RPT %d> ", rptValue);
		    UTL_ReportError(UTL_ERR_INVALID_CONTEXT, errMsg);
		    return false;
		}

		instrData[opcodeOffset].SetOperand(rptIindex);
	    }
	    // check to see if this micro-instruction contains a label reference
	    std::map<int, int>::const_iterator addrIter = resolvedAddrsMap.find(opcodeOffset+vec_offset);
	    if (addrIter != resolvedAddrsMap.end()) {
		int addr = addrIter->second;
		// update the reference location
		instrData[opcodeOffset].SetOperand(addr);
	    }
	    
	    uint64_t instr = instrData[opcodeOffset].GetInstr();
	    expectUnist.push_back(instr);
	}
	
	blockGood = VerifyPatternBlock(unCompBlockVectorData, expectUnist, resolvedAddrsMap, segIdToSegIndex, vec_offset, numOpcodes, utlSrcPat, namespaceId, slice);
	if (blockGood == false) {
	    //vectorStatus = false;
	    verifyStatus = false;
	}
		
	vec_offset += numOpcodes;
    }


    UTLPatternType patType = utlSrcPat.GetPatternType();
    if (patType.GetPatternContent() == UTL_SCAN_PAT) {


	bool blockGood = false;
	int numScanBlocks =  utlSrcPat.GetNumDigitalSliceBlocks(slice, UTL_ScanBlk);
	if (numScanBlocks > 0 ) {
	    UTL::PinML scanPins;  // will contain completely filtered scan pins
	    std::vector<int> validScanPins;
	    int largestScanPgid = -1;
	    int scanPinCount = GetValidScanPins(utlSrcPat, validScanPins, scanPins, largestScanPgid);
	    utl_IPinML iPins = UTL_GetInternalPinML(scanPins);
	    LTXC::Core::Resource scanRsrcs = iPins.GetFilteredTesterBusResource();

	    GX_ScanSetup *scanSetup = GX_ScanSetup::getScanSetup(m_scanConfigId);
	    if (scanSetup == NULL) {
		return false;
	    }
	    std::map<unsigned int, std::vector<unsigned int > > segScanSetupPins;
	    segScanSetupPins = scanSetup->getSegChanOffsetMap();

	    // create lookup between scanSetupPins and ValidScanPins per segment
	    std::map<unsigned int, std::vector<unsigned int > > segSSPinsToValidScanPins;
	    CreateScanSetupToValidScanPinsLookup(scanRsrcs, segScanSetupPins, validScanPins,segSSPinsToValidScanPins);

	    std::vector<unsigned int> scanGwids;
	    GetScanGwidLookup(pResAllocSlice, scanGwids, utlSrcPat, validScanPins);

	    // translate local scan words to global scan words.
	    std::vector<std::map<unsigned short, unsigned char>> scanCellLookup;
	    scanCellLookup.resize(scanPinCount);

	    if (scanPinCount > 0) {
		unsigned int scanLoadAddr = (GetScanPhysicalAddress() / 64) * 8;
		for (int scanBlockNum = 0; scanBlockNum < numScanBlocks; scanBlockNum++) {
		    blockGood = VerifyScanBlock(scanBlockNum, scanLoadAddr, utlSrcPat, validScanPins, scanGwids, scanCellLookup, 
						segSSPinsToValidScanPins);
		    if (blockGood)
			scanLoadAddr += GX_PatternLV::GetNumPVPGVectorsForScanChainVectors(blockVectorCount*4);
		    else
			verifyStatus = false;
		}
	    }
	}
    }

    if (verifyStatus == false) {
	sprintf(errMsg, "PatternVerify failed");
	UTL_ReportError(UTL_ERR_INVALID_CONTEXT, errMsg);
    }

    printf ("PatternVerify Complete, verify = %s \n", ((verifyStatus) ? "Good" : "Fail"));
    return verifyStatus;
}

#endif


