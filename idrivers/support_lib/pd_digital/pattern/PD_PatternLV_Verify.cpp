// ***************************************************************************** 

// PD_PatternLV_Verify.cpp
// ***************************************************************************** 


// Author: Gary Tellgren
// Module: PD_PatternLV_Verify.cpp
// Created: Feb 14, 2020
// Description:
//
// Change Log:
//

#include "PD_PatternLV.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/manager/TesterBusIf.h"

#if !defined(STAND_ALONE)

#include "XDB/Phoenix/derived/registers/PHX_PD3x.h"
#include "PD_PatternExec.h"

#include "XDB/Phoenix/derived/registers/PHX_PD1.h"

#include "testerbus/manager/InstrumentTable.h"
#include "instrument_generic/generic/Instrument.h"


#endif

#include "UTLDigitalSupport.h"
#include <vector>

#include "config/phx_pd1/PD1Globals.h"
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
using namespace PD_OPCODE;
using namespace PVPG_VECTOR_CACHE;
using namespace PD_PD3PAT;
using namespace Cosmos;

using namespace LTXC::PHX_PD1;
using namespace LTXC::PHX_PD3x::SEG1::PD3;

using namespace PD;

utl_HWAttr &GetPDDigitalFilter();


using namespace LTXC;


void PD_PatternLV::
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

    unsigned int chanPerSeg = 80;
    unsigned int chunkWordSize = 56;
    unsigned int chanPerWrd = 4;
    unsigned int vecsPerChunk = 8;
    vecUinstData.resize(numVec);
    vecMemData.resize(80);

    Core::Register &reg = Core::HWContext::getCurrentThreadHWContext().getRegister();

    LTXC::Core::Instrument *instr(LTXC::Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slotNum));
    if ( instr ) {
        LTXC::Core::RegisterBus &regBus(instr->getRegisterBusByIndex(slotSegNum));
        reg.setRegisterBus(regBus);

        reg.write(RDSIZE_ALT, 0xA0000000);  
	
	unsigned int vecAddr = (startBufVec)*7;
        unsigned int numChunks = int((numVec + vecsPerChunk - 1) / vecsPerChunk);
        unsigned int startChunkVector = int(vecAddr/vecsPerChunk) * vecsPerChunk;
        if ( vecAddr != startChunkVector )    // Since not starting at modulo vecsPerChunk, need to add another chunk
            numChunks = numChunks + 1;
        unsigned int loadMemAddr = startChunkVector + PD_PatternMemLoadOffset;
        reg.write(DDRDAT_P, loadMemAddr & DDRDAT_P_ADR);

        std::vector<unsigned int > buffer;
	int vecOffset = 0;
        for ( unsigned int chunk = 0; chunk < numChunks; chunk++ ) {
            // Step 1: read chunkWordSize (56) word chunk of pattern memory
            buffer.clear();
            for ( unsigned int i = 0; i < chunkWordSize; i++  ) {
                unsigned int data = reg.read(DDRDAT);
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
                while ( chan < chanPerSeg ) { // Loops through chan = 0 to 79
                    unsigned int VecDataA = 0;
                    unsigned int VecDataB = 0;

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
                                    VecDataB += (buffer[bufIdx+20] & mask);
                                }
                            }
                        }
                    }

                    for ( unsigned int chanOffset = 0; chanOffset < chanPerWrd; chanOffset++ ) { // Loops though chan1 = 0 to 3
                        unsigned int vecBit = ((VecDataA & (1 << vecIdx)) + (2 * (VecDataB & (1 << vecIdx)))) >> vecIdx;
			std::vector<unsigned int>& vecChanData = vecMemData[chan+chanOffset];
			if (vecChanData.size() < numVec)
			    vecChanData.resize(numVec);

                        vecChanData[vecOffset] = vecBit;
                        VecDataA = VecDataA >> vecsPerChunk;
                        VecDataB = VecDataB >> vecsPerChunk;
                    }
                    bufIdx += 1;
                    chan += chanPerWrd;
                }

                // Step 2.2: Extract instruction/opcode
                unsigned int instIdx = (unsigned int)(vecIdx*2 + 40);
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
	    for (int channel = 0; channel < 80; channel++) {
		std::vector<unsigned int>& ExpectchannelData = vecMemData[channel];
		if (ExpectchannelData.size() == 0) continue;
		ExpectchannelData.erase(ExpectchannelData.begin(), ExpectchannelData.begin() + numExtraVecs);
	    }
	    vecUinstData.erase(vecUinstData.begin(), vecUinstData.begin()+numExtraVecs);
	}
    }
}





void PD_PatternLV::
CreateVerifyDataByPgid(std::vector< std::vector<short> >& uncompressedData, 
		       int num_vectors, 
		       UTLSrcPatVarSupport &utlSrcPat,  
		       int namespaceId, 
		       UTLDigitalSlice slice,
		       std::vector< std::vector<unsigned int> >& pgidVecMemData)
{
    PD::ResAllocatorManager *pResAllocMgr = PD::ResAllocatorManager::instance();
    PD::ResAllocator *pResAlloc = pResAllocMgr->GetResourceAllocator(namespaceId);
    PD::ResAllocatorSlice *pResAllocSlice = pResAlloc->GetSlice(slice);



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
		int data_val = dataLookup[gcellIdIndex.GetCellId()] & PD_PD3PAT::PD3PAT_DATA_MASK_ENUM::PAR_DATA_MASK;
		tsPinData[vec_offset] =  data_val;
	    }
	}
    }
}



void PD_PatternLV::
CreateVerifyExpectData(std::vector< std::vector<unsigned int> >& pgidVecMemData, 
		       int slot,
 		       std::vector< std::vector<unsigned int> >& channelvecMemData,
		       std::vector<int>& patChannels)
			
			
{

    // map the pgid to the channel numbers for this segment and slot
    std::map <int, std::vector<int> > pgidToChannls;
    std::map <int, std::vector<int> >::iterator pgidToChannlsIter;
    channelvecMemData.resize(340);			    

    UTL::PinML patPinML = m_patLV.GetPins();
    UTL::PinML patternPins;        // Will contain the filtered pins when done.
    utl_IPinMLIter pinItr;
    PD_PatMemHwAccess pMemAcc; 
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());
    if ( patPinML.Valid() ) {
        utl_IPinML ipins = UTL_GetInternalPinML(patPinML);
        // Disable NULL_PINS and pins not of this hwType
        ipins.SetFilter(GetPDDigitalFilter());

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


void DisplayUinstVerifyErrors(std::vector<uint64_t>& expectedData, std::vector<uint64_t>& actualData)
{
    std::vector<uint64_t>::const_iterator viter;
    int index = 0;
    for (viter = expectedData.begin(); viter != expectedData.end();viter++,index++) {
	if (*viter != actualData[index])
            std::cout << "  expectedData[" << index <<"] = " << std::showbase << std::hex  << *viter << " actualData[" << std::dec << index << "] = " << std::hex  <<actualData[index] << std::dec << std::endl;
        //	    printf ("  expectedData[%d] = 0x%Lx, actualData[%d] = 0x%Lx \n",  index, *viter, index, actualData[index]);
    }
    printf ("\n");
}

void LoadBlock (int slotNum, 
                int slotSegNum,
                unsigned int loadAddr, 
                int startVec, 
                int numVec, 
                std::vector<uint64_t>& UinstData,
                std::vector< std::vector<unsigned int> >& channelvecMemData,
                std::vector<int>& patChannels)

{

    unsigned int startBufVec = loadAddr+startVec;
    unsigned int chanPerSeg = 80;
    unsigned int chunkWordSize = 56;
    unsigned int chanPerWrd = 4;
    unsigned int vecsPerChunk = 8;
    // create 8 vector chunks which contain pin data for 80ch and 8 uinst to load to DDRDAT

    unsigned int vecAddr = (startBufVec)*7;
    unsigned int numChunks = int((numVec + vecsPerChunk - 1) / vecsPerChunk);

    std::vector<unsigned int> loadPacketMem(numChunks*56,0);

    // convert each group of 8 vectors into a 56 word chunk with 80ch and 8 uninst
    for ( unsigned int chunk = 0; chunk < numChunks; chunk++ ) {
        int vecOffset = chunk*8;
        for (int channel = 0; channel< 80; channel++) {
            // get 8 vectors of data for this channel and write then into the loadPacketMem
            int wordA = channel/4;
            int wordOffset = channel %4;
            int wordB = wordA+20;
            int memChannel = (slotSegNum-1)*80 + channel;
            if (channelvecMemData[memChannel].size() == 0) continue;

            std::vector<unsigned int>& chMemory = channelvecMemData[memChannel];
            unsigned int aData = 0;
            unsigned int bData = 0;
            for (int pinVecOffset = 0; pinVecOffset < 8; pinVecOffset++) {
                int vecData = chMemory[vecOffset+pinVecOffset];
                aData |= (vecData&1) << pinVecOffset;
                bData |= ((vecData&2)>> 1)  << pinVecOffset;
            }
            loadPacketMem[chunk*56+wordA] |= (aData << (wordOffset*8));
            loadPacketMem[chunk*56+wordB] |= (bData << (wordOffset*8));
        }
        
        // fill in the micro-instructions for the 8 vector chunk
        for (int vOffset = 0; vOffset < 8; vOffset++) {
            loadPacketMem[chunk*56+40+vOffset*2] = UinstData[vecOffset+vOffset] & 0xFFFFFFFF;
            loadPacketMem[chunk*56+40+vOffset*2+1] = (UinstData[vecOffset+vOffset] & 0xFFFFFFFF00000000L) >> 32;
        }
    }


    // now load the packetized data to the hardware using DDRDAT
    Core::Register &reg = Core::HWContext::getCurrentThreadHWContext().getRegister();

    LTXC::Core::Instrument *instr(LTXC::Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slotNum));
    if ( instr ) {
        LTXC::Core::RegisterBus &regBus(instr->getRegisterBusByIndex(slotSegNum));
        reg.setRegisterBus(regBus);

        Cosmos::ConstArrayOfInt data((int*) loadPacketMem.data(), numChunks*56, false);
        // loop to recover from dma interrupt
        long long TryLimit = 3;
        for (int tryCount(TryLimit); tryCount > 0; ) {
            try {
                reg.write(DDRDAT_P, (vecAddr+PD_PatternMemLoadOffset) & DDRDAT_P_ADR);
                reg.dmaWrite(DDRDAT, data);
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
}



bool PD_PatternLV::VerifyPatternBlock(std::vector< std::vector<short> >& uncompressedData, 
				      std::vector<uint64_t>& expecedUinstData,
				      std::map<int,int>& resolvedAddrsMap,
                                      std::map<int,int>& segIdMap,
				      int startVec,
				      int numVectors, 
				      UTLSrcPatVarSupport &utlSrcPat,  
				      int namespaceId, 
				      UTLDigitalSlice slice,
                                      bool displayVerifyErrors,
                                      bool loadPattern)
   
{

    bool blockGood = true;
    
    UTL::PinML patPinML = m_patLV.GetPins();
    utl_IPinML iPins = UTL_GetInternalPinML(patPinML);
    // Disable NULL_PINS and pins not of this hwType
    iPins.SetFilter(GetPDDigitalFilter());
    const LTXC::Core::Resource &patRsrcs(iPins.GetFilteredTesterBusResource());
    
    std::vector< std::vector<unsigned int> > pgidVecMemData;
    CreateVerifyDataByPgid(uncompressedData, numVectors, utlSrcPat, namespaceId, slice, pgidVecMemData);
    unsigned int loadAddr = GetParallelPhysicalAddress()/7;

    std::set<int>::iterator slotIter;
    
    LTXC::Core::SegmentRsrcIter segItr(patRsrcs);
    int slotNum = -1;
    std::vector< std::vector<unsigned int> > ExpectMemData;
    std::vector<int> patternChannels;
    for (; !segItr.atEnd(); ++segItr) {
	int newSlot = segItr->getSlotId();
        int segId = segItr->getRegisterBus().getUid();
        int slotSeg = (segIdMap[segId]-1) % 4 + 1;
        
	if (newSlot != slotNum) {
	    
	    // get the expectData from the pattern object for the current slot
	    slotNum = newSlot;
	    patternChannels.clear();
	    CreateVerifyExpectData(pgidVecMemData, slotNum, ExpectMemData, patternChannels);
	}
	   
        if (loadPattern == false) {
            std::vector<unsigned int> HWvecUinstData;
            std::vector< std::vector<unsigned int> > HWvecMemData;
            std::vector<uint64_t> HWUinstData;
            
            // read the pattern memory from the hardware
            PD_PatternLV:: ReadPatternMemory(slotNum, slotSeg, loadAddr,  startVec, numVectors, patternChannels, HWvecMemData, HWUinstData);
            
            // check to see if the HW vector data is the same as the expect data.
            for (int channel = 0; channel < 80; channel++) {
                bool channelGood = true;
                std::vector<unsigned int>& ExpectchannelData = ExpectMemData[(slotSeg-1)*80 + channel];
                if (ExpectchannelData.size() == 0) continue;
                if (ExpectchannelData.size() == numVectors) {
                    std::vector<unsigned int>& HWchannelData = HWvecMemData[channel];
                    if (HWchannelData.size() != numVectors) {
                        printf ("Verify Error, Internal error, Pattern %s,  channel data for slot = %d, segment = %d,  startAddr = %d, numVecs = %d, expact and actual data are different sizes\n", GetName().c_str(),  slotNum, slotSeg, startVec, numVectors);
                        channelGood =false;
                    }
                    else if (std::equal(ExpectchannelData.begin(), ExpectchannelData.end(), HWchannelData.begin()) == false) {
                        if (Core::TesterBus::TesterItf::isSimMode() == false)
                            printf ("Verify Error, Pattern %s,  vector data for slot = %d, segment %d, startAddr = %d, numVecs = %d, channel = %d, is not loaded correctly\n", GetName().c_str(),  slotNum, slotSeg, startVec, numVectors, channel+1);
                        if (displayVerifyErrors) {
                            DisplayVerifyErrors(ExpectchannelData, HWchannelData);
                        }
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
                    if (Core::TesterBus::TesterItf::isSimMode() == false)
                        printf ("Verify Error, Pattern %s,  micro-instruction data for slot = %d, segment = %d, startAddr = %d, numVecs = %d is not loaded correctly\n", GetName().c_str(),  slotNum, slotSeg, startVec, numVectors);
                    if (displayVerifyErrors) {
                        DisplayUinstVerifyErrors(expecedUinstData, HWUinstData);
                    }
                    blockGood = false;
                }
            }
        }
        else {
            LoadBlock (slotNum, slotSeg, loadAddr, startVec, numVectors, expecedUinstData, ExpectMemData, patternChannels);
           
        }
    }       
return blockGood;
}



bool  PD_PatternLV::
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
	    PD_PatternLV* resolved_pdpatlv = this;
	    if (resolved_patlv != src_patlv) {

		// This label is resolved in a different pattern, need to get the PD_PatternLV object
		// where this is resolved to get the resolved address

		UTLPatternSupport parent =  resolved_patlv.GetParent();
		int domain_id = m_patLV.GetDomainId();
		UTLPatternType pattype = m_patLV.GetPatternType();
		
		UTLDigitalSlice digSlice(domain_id, dataRatio);
		UTLInstrPatVarSupport dest_patlv =  parent.GetTranslatedPatternVar(digSlice, pattype);
		resolved_pdpatlv = PD_PatternLVManager::Instance()->GetPatternLV(dest_patlv.GetID());
	    }

	    if (resolved_pdpatlv == NULL) return false;
	    int des_offset = 0;
	    int des_offset_end = 0;
	    resolved_pdpatlv->GetGenericDestOffset(offset, des_offset, des_offset_end);
	    unsigned int loadAddr = (GetParallelPhysicalAddress()/PD_PD3PAT::PD3PAT_CH_SLICE_SODIMM_ENUM::PAR_SIZE_PER_CH_SLICE) * PD_PD3PAT::PD3PAT_CH_SLICE_SODIMM_ENUM::PAR_NUM_VEC_PER_CH_SLICE;
	    // resolved addr is in terms of user vectors (micro code locations).
	    //resolvedAddr = loadAddr + resolved_addr;
	    if (des_offset > 0)
		// jumps are always moved up 1 vector fromt the src location,  set offset to 0 because
		// we have no way to get the jmp target cache info for a pattern.
		resolvedAddrsMap[des_offset-1] = 0;
	}
    }

    return true;
}




void PD_PatternLV::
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



bool PD_PatternLV::
VerifyPattern(UTLDigitalSlice slice, bool displayVerirfyErrors, bool loadPattern)
{
    bool verifyStatus = true;
    printf ("Start PatternVerify Pattern %s, DomainId = %d, DataRatio = %d \n", GetName().c_str(), slice.GetDomainId(), slice.GetDataRatio());

    // get pin information needed to do the verify
    const std::vector<int> &pgidToSigIdLookup = PD::ResAllocatorManager::instance()->GetPgidToSignalIdVector();
    std::vector<int> validPins;      // sig index yields pgid for patternPins - built during filtering
    std::vector<int> sigIdLookup;    // index by pgid yields sigId
    int largestPgid = 0;


    UTL::PinML patPinML = m_patLV.GetPins();
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    if ( patPinML.Valid() ) {
        utl_IPinML iPins = UTL_GetInternalPinML(patPinML);
        // Disable NULL_PINS and pins not of this hwType
        iPins.SetFilter(GetPDDigitalFilter());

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
    UTLPatternSupport utlPat = m_patLV.GetParent();
    UTLSrcPatVarSupport utlSrcPat =  m_patLV.GetSourcePatLV();
    int numBlocks = m_patLV.GetNumBlocks();
    int signalCount = validPins.size();
    std::vector<std::vector<int16_t> > unCompBlockVectorData;
    unCompBlockVectorData.resize(largestPgid + 1);
    int blockVectorCount = utlPat.GetVectorBlockSize();
    int bufferSize = blockVectorCount;
    char errMsg[1024];
    int namespaceId = utlPat.GetPatternNameSpace().GetID();

    // create a map between segId and segIndex;
    
    std::map<int, int> segIdToSegIndex;
    LTXC::Core::Resource allPd3xChannels("PD3x");
    LTXC::Core::SegmentRsrcIter segItr(allPd3xChannels);
    int segIndex = 1;
    for (; !segItr.atEnd(); ++segItr) {
	int slotSeg = 0;
        int segId = segItr->getRegisterBus().getUid();
        segIdToSegIndex[segId] = segIndex;
        segIndex++;
    }
                                    


    PD::ResAllocatorManager *pResAllocMgr = PD::ResAllocatorManager::instance();
    if (pResAllocMgr == NULL)
    {
	sprintf(errMsg, "Problems encounted in \"VerifyPattern\" obtaining resource manager.");
	UTL_ReportError(UTL_ERR_INVALID_CONTEXT, errMsg);
	return false;
    }

    PD::ResAllocator *pResAlloc = pResAllocMgr->GetResourceAllocator(namespaceId);
    if (pResAlloc == NULL)
    {
	sprintf(errMsg, "Problems encounted in \"VerifyPattern\" obtaining resource allocator for namespaceId<%d>d>.", namespaceId);
	UTL_ReportError(UTL_ERR_INVALID_CONTEXT, errMsg);
	return false;
    }

    PD::ResAllocatorSlice *pResAllocSlice = pResAlloc->GetSlice(slice);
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

    // this is the list of pins that was written to the pattern file. The pins are written in the pin index order
    // to access the data use the index into this array. Note: this list can be different than ValidPins because
    // it contains all pattern pins, validPins does not have NULL Pins.
    std::vector<int> patPinList = m_patLV.GetPinList();

    for (int currentBlock = 0; currentBlock < numBlocks; currentBlock++)
    {


	unsigned int* dataPtr = NULL;
	
        int blockSize = blockData[currentBlock].size;

	// Get micro instruction data : Get Indirect Data which was written using AllocateTSBlockData() by translator.
	unsigned int indirectSize = 0;
	std::vector<unsigned int> indirectBuf;
	// index PD_WS_BLOCK_DATA_SIZE contains buffer size needed for getting data blob
        int bufSize = blockSize* 2 + 1;
        std::vector<unsigned int> opcBuf(bufSize);
        int bytesRead = 0;
        dataPtr = &(opcBuf[0]);
        bytesRead = m_patLV.GetTSBlockData (currentBlock, PD_WS_MICROID, (void*&)dataPtr, bufSize*sizeof(int), false, true);
        if (bytesRead == -1) {
            char errMsg[ERR_MESSAGE_LEN];
	    sprintf(errMsg, "PatternVerify internal error, Cannot read micro-instructions from pattern object.");
            UTL_ReportError(UTL_ERR_INVALID_CONTEXT, errMsg);
            return false;
        }

	PD_InstrData instrData;
	instrData.Serialize(dataPtr);
	int numOpcodes = instrData.GetElemCount();

	// get the pattern vector data from the source patternlv object
	bool blockGood = true;
        bool force_seek = true;
        int sigIdx = 0;

        for ( int pinIndex = 0; pinIndex < patPinList.size(); pinIndex++ ) {
            // read all the data and filter it later on if we want to skip any
            int bufferSize = blockVectorCount;
            int pgid = validPins[sigIdx];
            std::vector<int16_t> &dataBuffer = unCompBlockVectorData[pgid];
            dataBuffer.resize(bufferSize);
            if (patPinList[pinIndex] != validPins[sigIdx]) {
                // skip this pin it is not part of the pins to load
                force_seek = true;
                continue;
            }
                    
            //=========== Read pin data - the vertical stripes of vector data ============//
            int numDataBytes = m_patLV.GetTSBlockData(currentBlock, (int)PD_WS_PIN_DATA + pinIndex, (void*)dataBuffer.data(), bufferSize, false, true, force_seek);
            //            force_seek = false;
            sigIdx++;
        }
            

	// Get the local to global mapping for the patternSelect ids for this pattern.
	// These are slice based local patternSelect ids that are seen on the vector.
	std::vector<unsigned int> ltog_psel_array = utlSrcPat.GetLPSelIdToPSelIdLookup();
	// Get info from Resource Allocator where we mapped each global patternSelectId
	// to an entry in the PSEL Map.  Get the index where the PSel channel settings for
	// this patternSelect id are stored in the map.

	std::vector<int> pselExpectData;
	std::vector<unsigned int> dataRatioGwids;
    std::vector<int> vGTS = pResAllocSlice->GetGlobalTimesets();
        std::vector<unsigned int> vectorIdToGwidLookup;
        int status = BuildLVectorIdToGwidLookup(vectorIdToGwidLookup, utlSrcPat);


	// Get expected micro instruction data
	
	
	std::vector<uint64_t> expectUnist;
	PD_PatMemHwAccess pMemAcc;
	const std::map<unsigned int, int>& globalRptIAddr = pResAllocSlice->GetRPTIAddr();
	std::vector<unsigned int> patternSelectIds;
	std::vector<int> lvectorids;

        lvectorids.resize(numOpcodes);
        bytesRead = m_patLV.GetTSBlockData (currentBlock, PD_WS_VECID, (void*)lvectorids.data(), numOpcodes*sizeof(int), false, true);
	
	// only get the RPTI local table once.
	unsigned int rptValue = 0;
	for (int opcodeOffset = 0; opcodeOffset < numOpcodes; opcodeOffset++) {
	    unsigned int tmp[2];
	    unsigned int *tmpPtr = tmp;
	    unsigned int opcode;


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
	
	blockGood = VerifyPatternBlock(unCompBlockVectorData, expectUnist, resolvedAddrsMap, segIdToSegIndex, vec_offset, numOpcodes, utlSrcPat, namespaceId, slice, displayVerirfyErrors,loadPattern);
	if (blockGood == false) {
	    //vectorStatus = false;
	    verifyStatus = false;
	}
		
	vec_offset += numOpcodes;
    }


    UTLPatternType patType = utlSrcPat.GetPatternType();

    if (verifyStatus == false) {
	sprintf(errMsg, "PatternVerify failed");
	UTL_ReportError(UTL_ERR_INVALID_CONTEXT, errMsg);
    }

    printf ("PatternVerify Complete, verify = %s \n", ((verifyStatus) ? "Good" : "Fail"));
    return verifyStatus;
}

#endif


