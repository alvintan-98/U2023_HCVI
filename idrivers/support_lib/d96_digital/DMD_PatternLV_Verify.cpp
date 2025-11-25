// ***************************************************************************** 

// GX_PatternLV_Verify.cpp
// ***************************************************************************** 


// Author: Gary Tellgren
// Module: DMD_PatternLV_Verify.cpp
// Created: Sept 20, 2016
// Description:
//
// Change Log:
//   GLT 09/20/2016 - Create file to contain PatternVerify code.
//


#if !defined(STAND_ALONE)
#include "EV_Attr.hxx"
#include "DMD_PatternExec.h"
#include "DMD_BurstLoader.h"
#endif

#if !defined(STAND_ALONE)
#include "CInstrumentManager.h"
#include <iostream>
#include <map>                               //    STL vector class
#include <vector>                            //    STL vector class
#include <sstream>
#include <iomanip>
#include "dmd_addr.h"
#include "instrument_generic/generic/Instrument.h" // LTXC::Core::Instrument
#include "instrument_generic/generic/InstrumentBusSM.h"
#endif // !defined(STAND_ALONE)

#include <cmath>
#include <bitset>
#include <algorithm>


#define ERR_MESSAGE_LEN                         1024
const char* ev_Indent (int indent);

#if !defined(STAND_ALONE)

using namespace LTXC;
using namespace Cosmos;

utl_HWAttr &GetD96DigitalFilter();


using namespace LTXC;


union DMDMicroCodeBits {
    uint64_t all;
    struct DMDMicroCodeFields {
	BITFIELD7(
		  uint64_t tset:8,
		  uint64_t fset:8,
		  uint64_t ucode:5,
		  uint64_t cond:3,
		  uint64_t dcStart:1,
		  uint64_t dcEnd:1,
		  uint64_t operand:32
		  )
	    } fields;
    void clear() { all = 0; }
};


bool DMD_PatternLV::
ReadPatternMemory(int slotNum, 
		  unsigned int loadAddr, 
		  int startVec, 
		  int numVec, 
		  std::vector<int > chansToDump,
		  std::vector< std::vector<unsigned int> >& vecMemData,
		  std::vector<uint64_t>& vecUinstData)
{

    bool status = true;

    vecUinstData.resize(numVec);
    vecMemData.resize(96);


    LTXC::Core::HWContext &hwc(LTXC::Core::HWContext::getCurrentThreadHWContext());

    std::stringstream slot;
    slot << "Slot" << slotNum;
    LTXC::Core::Resource rsrc(slot.str());
    LTXC::Core::Instrument &instr(rsrc.getInstrument());
    std::string instName(instr.getName());
    if(instName.find("DD1096") == std::string::npos)
        return false;
    LTXC::Core::RegisterBus &regBus(instr.getBus().getRegisterBus("DmdBus"));
    LTXC::Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(regBus);

    unsigned int active_page = reg.read(0x10); // save the active page
    unsigned int vecAddr = (loadAddr + startVec);

    reg.write(A_BI_PAGE,     0xB);  // vmc0, vmc1
    reg.write(A_VMC_VLD_PTR, vecAddr);

    for (unsigned int vecOffset = 0; vecOffset <numVec && status == true; vecOffset++) {
	unsigned int curVecAddr = vecAddr+vecOffset;

	std::vector<unsigned int> rdat_0;
	std::vector<unsigned int> rdat_1;
	reg.write(A_BI_PAGE, 0x8); // vmc 0
	for (int ridx = 0; ridx < 7; ridx++) {
	    unsigned int rdata = reg.read(A_VMC_VLC_DIRECT_ACCESS | (ridx<<2));
	    rdat_0.push_back(rdata); 
	}
	
	reg.write(A_BI_PAGE, 0x9); // vmc 1
	for (int ridx = 0; ridx < 7; ridx++) {
	    unsigned int rdata = reg.read(A_VMC_VLC_DIRECT_ACCESS | (ridx<<2));
	    rdat_1.push_back(rdata); 
	}
	
	int fset_0 = rdat_0[0] & 0xff;	
	int tset_0 = (rdat_0[0]>>8) &0xff;
	int operand_0 = rdat_0[1];
	int dcStart_0 = (rdat_0[2] >> 3) &0x1;
	int dcEnd_0 = (rdat_0[2] >> 4) & 0x1;
	int opc_0 = (rdat_0[2] >> 8) & 0x1f;
	int cond_0 = (rdat_0[2]>> 13) &0x7;

	DMDMicroCodeBits microCode;
	microCode.clear();
	microCode.fields.fset = fset_0;
	microCode.fields.tset = tset_0;
	microCode.fields.ucode = opc_0;
	microCode.fields.cond = cond_0;
	microCode.fields.dcStart = dcStart_0;
	microCode.fields.dcEnd = dcEnd_0;
	microCode.fields.operand = operand_0;
	if (microCode.fields.ucode == 0x1F &&  microCode.fields.operand ==1) {
	    // remove exit opcodes so compare of HW and Exp instructions works. PatternExit
	    // adds exit instructions to stop location inthe pattern.
	    microCode.fields.ucode = 0;
	    microCode.fields.operand =0;
	}
		

	vecUinstData[vecOffset] = microCode.all;

	
	int fset_1 = rdat_1[0] & 0xff;	
	int tset_1 = (rdat_1[0]>>8) &0xff;
	int operand_1 = rdat_1[1];
	int dcStart_1 = (rdat_1[2] >> 3) &0x1;
	int dcEnd_1 = (rdat_1[2] >> 4) & 0x1;
	int opc_1 = (rdat_1[2] >> 8) & 0x1f;
	int cond_1 = (rdat_1[2]>> 13) &0x7;

	if (fset_0 != fset_1 || tset_0 != tset_1 || operand_0 != operand_1 || dcStart_0 != dcStart_1 || dcEnd_0 != dcEnd_1 || opc_0 != opc_1 || cond_0 != cond_1) {
	    printf ("Verify Error, VMC-1 has differnt non-vector data than VMC-0, vecAddr = %d \n", curVecAddr);
	    status = false;
	}

	// vmc 0 data bits
	uint64_t shiftData = rdat_0[3];
	uint64_t va_0 =  (((rdat_0[2]) >> 16) & 0x0000ffff) | (shiftData << 16);
	shiftData = (rdat_0[5] & 0xffff);
	uint64_t vb_0 = (((rdat_0[4]) >>  0) & 0xffffffff) | shiftData << 32;
	shiftData = rdat_0[6];
	uint64_t vc_0 = (((rdat_0[5]) >> 16) & 0x0000ffff) | (shiftData << 16);

	// vmc 1 data bits
	shiftData = rdat_1[3];
	uint64_t va_1 =  (((rdat_1[2]) >> 16) & 0x0000ffff) | (shiftData << 16);
	shiftData = (rdat_1[5] & 0xffff);
	uint64_t vb_1 = (((rdat_1[4]) >>  0) & 0xffffffff) | shiftData << 32;
	shiftData = rdat_1[6];
	uint64_t vc_1 = (((rdat_1[5]) >> 16) & 0x0000ffff) | (shiftData << 16);

	std::vector<int> vecData;
	vecData.resize(96);
	for (int chindex = 0; chindex < 48; chindex++) {
	    vecData[chindex +  0] = ((va_0 >> chindex) & 0x1)  |  (((vb_0 >> chindex) & 0x1) << 1) | (((vc_0 >> chindex) & 0x1) << 2);
	}
	for (int chindex = 0; chindex < 48; chindex++) {
	    vecData[chindex +  48] = ((va_1 >> chindex) & 0x1)  |  (((vb_1 >> chindex) & 0x1) << 1) | (((vc_1 >> chindex) & 0x1) << 2);
	}

	for (int chindex = 0; chindex < 96; chindex++) {
	    std::vector<unsigned int>& vecChanData = vecMemData[chindex];
	    if (vecChanData.size() < numVec)
		vecChanData.resize(numVec);
	    
	    vecChanData[vecOffset] = vecData[chindex];
	}
	
	reg.write(A_BI_PAGE, 0xB); // vmc0, vmc1
	reg.write(A_VMC_VLC_CSR, 0x400); // VMC_VLC_CSR inc ptr
    }
    
    reg.write(A_BI_PAGE, 0x8); // vmc 0
    reg.write(A_BI_PAGE, 0x9); // vmc 1
    reg.write(A_BI_PAGE, active_page); // restore the active page

    return status;
}



bool DMD_PatternLV::
ReadScanMemory(int slotNum, 
	       unsigned int startVec, 
	       unsigned int numVec,
	       unsigned int numScanElements,
	       unsigned int vecsPerBoard,
	       unsigned int numScanBuses,
	       std::vector<std::vector<unsigned int>>& scanMemory)
{
    bool status = true;

    DMD_PatternAllocator *PA = DMD_PatternAllocator::Instance();
    LTXC::Core::HWContext &hwc(LTXC::Core::HWContext::getCurrentThreadHWContext());

    std::stringstream slot;
    slot << "Slot" << slotNum;
    LTXC::Core::Resource rsrc(slot.str());
    LTXC::Core::Instrument &instr(rsrc.getInstrument());
    std::string instName(instr.getName());
    if(instName.find("DD1096") == std::string::npos)
        return false;
    LTXC::Core::RegisterBus &regBus(instr.getBus().getRegisterBus("DmdBus"));
    LTXC::Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(regBus);

    unsigned int active_page = reg.read(0x10); // save the active page
    unsigned int vecAddr = startVec;

    reg.write(A_BI_PAGE,     0xB);  // vmc0, vmc1
    reg.write(A_VMC_VLD_PTR, vecAddr);

    int busVecNum = 0;
    for (unsigned int vecOffset = 0; vecOffset <numVec && status == true; vecOffset++) {
	unsigned int curVecAddr = vecAddr+vecOffset;

	std::vector<unsigned int> rdat_0;
	std::vector<unsigned int> rdat_1;
	reg.write(A_BI_PAGE, 0x8); // vmc 0
	for (int ridx = 0; ridx < 7; ridx++) {
	    unsigned int rdata = reg.read(A_VMC_VLC_DIRECT_ACCESS | (ridx<<2));
	    rdat_0.push_back(rdata); 
	}
	
	reg.write(A_BI_PAGE, 0x9); // vmc 1
	for (int ridx = 0; ridx < 7; ridx++) {
	    unsigned int rdata = reg.read(A_VMC_VLC_DIRECT_ACCESS | (ridx<<2));
	    rdat_1.push_back(rdata); 
	}
	
	std::vector<unsigned int> sv;
	sv.resize(72);

	if (busVecNum < numScanBuses) {
	    int scan = 0;
	    uint64_t rdw = 0;
	    uint64_t shiftData = rdat_0[1];
	    rdw = ((rdat_0[0] >> 4) & 0xfffffff) | (shiftData << 28);
	    
	    for(int xx = 0; xx < 36; xx++) {
		sv[scan] = rdw & 0x7;
		rdw = rdw >> 3;
		scan++;
		if (scan == 20) {
		    shiftData = rdat_0[3];
		    rdw = (rdat_0[2] & 0xffffffff) | (shiftData << 32);
		}
	    }
	    
	    scan = 0;
	    shiftData = rdat_0[4];
	    rdw = (0xffff & (rdat_0[3] >> 16)) | (shiftData << 16);
	    rdw = rdw >> 4; // scanid
	    for(int xx = 0; xx < 36; xx++) {
		sv[scan + 36] = rdw & 0x7;
		rdw = rdw >> 3;
		scan++;
		if (scan == 14) {
		    shiftData = rdat_0[5];
		    rdw = (((rdat_0[4] >> 30) & 0x3) | (shiftData << 2)) & 0x3ffffffffLL;
		}
		if (scan == 25) {
		    shiftData = rdat_0[6];
		    rdw = (((rdat_0[5] >> 31) & 0x1) | (shiftData << 1)) & 0x1ffffffffLL;
		}
	    }
	}
	else
	    fill(sv.begin(), sv.end(), 0);

	scanMemory.push_back(sv);

	busVecNum++;
	if (busVecNum == vecsPerBoard)
	    busVecNum = 0;

	reg.write(A_BI_PAGE, 0xB); // vmc0, vmc1
	reg.write(A_VMC_VLC_CSR, 0x400); // VMC_VLC_CSR inc ptr
    }
    
    reg.write(A_BI_PAGE, 0x8); // vmc 0
    reg.write(A_BI_PAGE, 0x9); // vmc 1
    reg.write(A_BI_PAGE, active_page); // restore the active page

    return status;
}


void DMD_PatternLV::
DisplayVerifyErrors(const std::vector<unsigned int>& expectedData, const std::vector<unsigned int>& actualData)
{
    std::vector<unsigned int>::const_iterator viter;
    int index = 0;
    for (viter = expectedData.begin(); viter != expectedData.end();viter++,index++) {
	if (*viter != actualData[index])
	    printf ("  expectedData[%d] = 0x%x, actualData[%d] = 0x%x \n",  index, expectedData[index], index, actualData[index]);
    }
    printf ("\n");
}

void DisplayUInstVerifyErrors(const std::vector<uint64_t>& expectedData, const std::vector<uint64_t>& actualData)
{
    std::vector<uint64_t>::const_iterator viter;
    int index = 0;
    for (viter = expectedData.begin(); viter != expectedData.end();viter++,index++) {
	if (*viter != actualData[index])
	    printf ("  expectedData[%d] = 0x%lx, actualData[%d] = 0x%lx \n",  index, expectedData[index], index, actualData[index]);
    }
    printf ("\n");
}


void DMD_PatternLV::
CreateVerifyDataByPgid(std::vector< std::vector<short> >& uncompressedData, 
		       int num_vectors, 
		       UTLSrcPatVarSupport &utlSrcPat,  
		       std::vector < std::vector <int> > &DataLU,
		       std::vector<int> validPins,
		       int namespaceId, 
		       UTLDigitalSlice slice,
		       std::vector< std::vector<unsigned int> >& pgidVecMemData)
{  
    int num_pins = uncompressedData.size();
    pgidVecMemData.resize(num_pins);

    // create a 2d array pins by vec timeset values, then write the timesets per
    // vector to the file.
    for (int pinIndex = 0; pinIndex < validPins.size(); pinIndex++) {
	int pgid = validPins[pinIndex];
	if (uncompressedData[pgid].size() > 0) {

	    std::vector<unsigned int>& tsPinData = pgidVecMemData[pgid];
	    tsPinData.resize(num_vectors);
	    std::vector <unsigned int> ltog = utlSrcPat.GetLCellIdToGCellIdLookup(pgid);
	    
	    std::vector<short>& lcellids = uncompressedData[pgid];
	    for (int vec_offset = 0; vec_offset < num_vectors; vec_offset++) {
		short lcellid = lcellids[vec_offset];
		int dmd_data = DataLU[pinIndex][lcellid];
		tsPinData[vec_offset] =  dmd_data;
	    }
	}
    }
}



void DMD_PatternLV::
CreateVerifyExpectData(std::vector< std::vector<unsigned int> >& pgidVecMemData, 
		       std::vector<int> validPins,
		       int slot,
		       std::vector< std::vector<unsigned int> >& channelvecMemData,
		       std::vector<int>& patChannels)
			
			
{

    // map the pgid to the channel numbers for this segment and slot
    std::map <int, std::vector<int> > pgidToChannls;
    std::map <int, std::vector<int> >::iterator pgidToChannlsIter;
    channelvecMemData.resize(96);			    


    UTL::PinML patPinML = PatLV.GetPins();
    UTL::PinML patternPins;        // Will contain the filtered pins when done.
    utl_IPinMLIter pinItr;
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());
    if ( patPinML.Valid() ) {
        utl_IPinML ipins = UTL_GetInternalPinML(patPinML);
        // Disable NULL_PINS and pins not of this hwType
        ipins.SetFilter(GetD96DigitalFilter());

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


bool DMD_PatternLV::VerifyPatternBlock(std::vector< std::vector<short> >& uncompressedData, 
				      std::vector<uint64_t>& expecedUinstData,
				      std::map<int,int>& resolvedAddrsMap,
				      std::vector < std::vector <int> > &DataLU,
				      std::vector<int> validPins,
				      int startVec,
				      int numVectors, 
				      UTLSrcPatVarSupport &utlSrcPat,  
				      int namespaceId, 
				      UTLDigitalSlice slice)
   
{

    bool blockGood = true;
    
    UTL::PinML patPinML = PatLV.GetPins();
    utl_IPinML iPins = UTL_GetInternalPinML(patPinML);
    // Disable NULL_PINS and pins not of this hwType
    iPins.SetFilter(GetD96DigitalFilter());
    const LTXC::Core::Resource &patRsrcs(iPins.GetFilteredTesterBusResource());
    
    std::vector< std::vector<unsigned int> > pgidVecMemData;
    CreateVerifyDataByPgid(uncompressedData, numVectors, utlSrcPat, DataLU, validPins, namespaceId, slice, pgidVecMemData);
    unsigned int loadAddr = physical_addr;

    
    LTXC::Core::SegmentRsrcIter segItr(patRsrcs);
    int segIdx = 0;
    int slotNum = -1;
    for (; !segItr.atEnd(); ++segItr, segIdx++) {

	std::vector< std::vector<unsigned int> > ExpectMemData;
	std::vector<int> patternChannels;

	int newSlot = segItr->getSlotId();
	int slotSeg = (segIdx % 3) +1;
	if (newSlot != slotNum) {
	    
	    // get the expectData from the pattern object for the current slot
	    slotNum = newSlot;
	    CreateVerifyExpectData(pgidVecMemData, validPins, slotNum, ExpectMemData, patternChannels);
	}
	   
	std::vector<unsigned int> HWvecUinstData;
	std::vector< std::vector<unsigned int> > HWvecMemData;
	std::vector<uint64_t> HWUinstData;
	    
	// read the pattern memory from the hardware
	bool rstatus = DMD_PatternLV::ReadPatternMemory(slotNum, loadAddr,  startVec, numVectors, patternChannels, HWvecMemData, HWUinstData);
	if (rstatus == false) continue;
	
	// check to see if the HW vector data is the same as the expect data.
	for (int channel = 0; channel < 96; channel++) {
	    bool channelGood = true;
	    std::vector<unsigned int>& ExpectchannelData = ExpectMemData[channel];
	    if (ExpectchannelData.size() == 0) continue;
	    if (ExpectchannelData.size() == numVectors) {
		std::vector<unsigned int>& HWchannelData = HWvecMemData[channel];
		if (HWchannelData.size() != numVectors) {
		    printf ("Verify Error, Internal error, Pattern %s,  channel data for slot = %d, segment = %d,  startAddr = %d, numVecs = %d, expact and actual data are different sizes\n", GetName(),  slotNum, slotSeg, loadAddr+startVec, numVectors);
		    channelGood =false;
		}
		else if (std::equal(ExpectchannelData.begin(), ExpectchannelData.end(), HWchannelData.begin()) == false) {
		    printf ("Verify Error, Pattern %s,  vector data for slot = %d, segment %d, startAddr = %d, numVecs = %d, channel = %d, is not loaded correctly\n", GetName(),  slotNum, slotSeg, loadAddr+startVec, numVectors, channel);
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
			HWUinstData[block_offset] = (HWUinstData[offset]& 0xFFFFFFFF00000000LL);
		}
	    }
	    if (std::equal(expecedUinstData.begin(), expecedUinstData.end(), HWUinstData.begin()) == false) {
		printf ("Verify Error, Pattern %s,  micro-instruction data for slot = %d, startAddr = %d, numVecs = %d is not loaded correctly\n", GetName(),  slotNum, loadAddr+startVec, numVectors);
 		DisplayUInstVerifyErrors(expecedUinstData, HWUinstData);
		blockGood = false;
	    }
	}
    }
    
return blockGood;
}



bool  DMD_PatternLV::
GetReolvedRefs(std::map<int, int>& resolvedAddrsMap)
{


    // get the global refrences and translate there resolved addrs to TS addresses then
    // add them to the list of Addrs/ResolvedAddrs/pids
    int NumRefs = 0;
    //int resolvedAddr = -1;

    UTLSrcPatVarSupport src_patlv = PatLV.GetSourcePatLV();
    int num_golbal_refs = src_patlv.GetNumMicroInstrRefs();
    for (int gref_index = 0; gref_index < num_golbal_refs; gref_index++) {
	const char* refname = NULL;
	int offset =0;
	int resolved_addr = 0;
	UTL_MicroRefType ref_type;
	UTLSrcPatVarSupport resolved_patlv = src_patlv.GetMicroInstrRef(gref_index, refname, offset, resolved_addr, ref_type);
	if (resolved_patlv.Valid()) {
	    DMD_PatternLV* resolved_d96patlv = this;
	    if (resolved_patlv != src_patlv) {

		// This label is resolved in a different pattern, need to get the DMD_PatternLV object
		// where this is resolved to get the resolved address

		UTLPatternSupport parent =  resolved_patlv.GetParent();
		int domain_id = PatLV.GetDomainId();
		UTLPatternType pattype = PatLV.GetPatternType();
		
		UTLDigitalSlice digSlice(domain_id, 1);
		UTLInstrPatVarSupport dest_patlv =  parent.GetTranslatedPatternVar(digSlice, pattype);
		resolved_d96patlv = DMD_PatternLVManager::Instance()->GetPatternLV(dest_patlv.GetID());
	    }

	    if (resolved_d96patlv == NULL) return false;
	    unsigned int loadAddr = physical_addr;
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

bool GetScanPinsToLoad(int slot,
		       std::vector<int>& validScanPins,
		       std::vector<int>& scanPgidsToLoad)

{
    std::vector<int>::iterator scanPinIter;
    bool containsScanPins = false;
    for (scanPinIter = validScanPins.begin(); scanPinIter != validScanPins.end(); scanPinIter++) {
	int pgid = *scanPinIter;
	UTL::PinML patPinML = UTL_GetPinMLFromPgid(*scanPinIter);
	if ( patPinML.Valid() ) {
	    utl_IPinML ipins = UTL_GetInternalPinML(patPinML);
	    // Disable NULL_PINS and pins not of this hwType
	    ipins.SetFilter(GetD96DigitalFilter());
	    
	    utl_IPinMLIter pinItr;
	    for ( pinItr = ipins.Begin(NO_SITES); !pinItr.End(); pinItr++ ) {
		const utl_PinSRec& pinRec = (*pinItr);
		int pinSlot = (*pinItr).GetBoardSlot();
		if (pinSlot == slot ) {
		    containsScanPins = true;
		    scanPgidsToLoad.push_back(pgid);
		}
	    }
	}
    }
    return containsScanPins;
}

bool DMD_PatternLV::
VerifyPattern(UTLDigitalSlice slice, int hwType)
{
    printf ("Start PatternVerify Pattern %s, DomainId = %d, DataRatio = %d \n", GetName(), slice.GetDomainId(), 1);

    // get pin information needed to do the verify
    std::vector<int> validPins;      // sig index yields pgid for patternPins - built during filtering
    std::vector<int> validScanPins;  // sig index yields pgid for scan patternPins - built during filtering
    std::vector<int> sigIdLookup;    // index by pgid yields sigId
    std::vector<int> scanPinIndexToPatternPinIndex;  // a scan index yields an equivalent pin index where the pin is located in patternPins
    std::vector< std::vector<int16_t> > scanIdToLCellId;

    int largestPgid = 0;
    UTLSrcPatVarSupport utlSrcPat = PatLV.GetSourcePatLV();

    bool bHasScan = SetupPins(slice, utlSrcPat, validPins, validScanPins, sigIdLookup, scanPinIndexToPatternPinIndex, largestPgid);
    std::vector< int > pgidToScanPinIndex(largestPgid+1,-1);

    int scanPinCount = validScanPins.size();
    std::vector < std::vector <int> > ScanDataLU(scanPinCount);
    std::vector<DMD_PatScanChainData> ScanChainData;
    int num_scan_elements = 0;
    unsigned int signalCount = validPins.size();
    int largestPinDefined = 0;
    bool status = false;

    CSCRM_ResMap   *pResMap = CSCRM_ResMap::getInterface();
    CSCRM_InstrumentTypeInfo* instrTypeInfo = pResMap->getInstrumentTypeByType(csc::keInstrumentType_DPin96);
    unsigned int firstSignalID = instrTypeInfo->getFirstSigGroup();

    UTLPatternSupport utlPat = PatLV.GetParent();
    int namespaceId = utlPat.GetPatternNameSpace().GetID();
    const PatternGroupLookup& lkTable = DMD_WFCManager::Instance()->GetPatternGroupLookup(namespaceId);
    const LookUpTable& tsetLookup = lkTable.GetTmSetLookupTable();
    const LookUpTable& fsetLookup = lkTable.GetFmtSetLookupTable();
    const DataLookUpTable& dataLookup = lkTable.GetDataLookupTable();

    std::vector < std::vector <int> > DataLU(signalCount);
    status = BuildDataLookup(signalCount, utlSrcPat, dataLookup, DataLU, validPins, sigIdLookup, pResMap, firstSignalID, largestPinDefined);

    std::vector<unsigned int> vectorIdToGwidLookup;
    status = BuildLVectorIdToGwidLookup(vectorIdToGwidLookup, utlSrcPat);



    DMD_PatternExec* patExec = NULL;

    int vec_offset = 0;
    bool verifyStatus = true;
    int numBlocks = utlSrcPat.GetNumDigitalSliceBlocks(slice, UTL_NormalBlk);

    std::vector<std::vector<short> > unCompBlockVectorData;
    unCompBlockVectorData.resize(largestPgid + 1);
    int blockVectorCount = utlPat.GetVectorBlockSize();
    int bufferSize = blockVectorCount;
    char errMsg[1024];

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

	// get the pattern vector data from the source patternlv object
	bool blockGood = true;
	int numVecs = utlSrcPat.GetDigitalSliceBlockSize(slice, currentBlock, UTL_NormalBlk);
	for (int sigIdx = 0; sigIdx < signalCount; sigIdx++)
	{
	    int pgid = validPins[sigIdx];
	    if (sigIdLookup.size() > 0)
	    {
		// uncompressed data for debug
		std::vector<short> &uncompDataBuffer = unCompBlockVectorData[pgid];
		uncompDataBuffer.resize(bufferSize);
		// Get uncompressed data for debugging.
		int numVectorData = utlSrcPat.GetVectorData(currentBlock, UTL_NormalBlk, pgid, &uncompDataBuffer[0], bufferSize, false, true);
	    }
	    else
	    {
		sprintf(errMsg, "Problems encountered in \"VerifyPattern\" SignalID lookup table is empty.");
		UTL_ReportError(UTL_ERR_INVALID_CONTEXT, errMsg);
		return false;
	    }
	}

	std::vector<int> lvectorids = utlSrcPat.GetVectorIds(currentBlock, true);
        std::vector<unsigned int> vectorIdToGwidLookup;
        int status = BuildLVectorIdToGwidLookup(vectorIdToGwidLookup, utlSrcPat);


	// Get expected micro instruction data
	
	int numMicros = utlSrcPat.GetBlockSize(currentBlock, UTL_NormalBlk);
	unsigned int* dataPtr = NULL;
	
	// Get micro instruction data : Get Indirect Data which was written using AllocateTSBlockData() by translator.
	unsigned int indirectSize = 0;
	std::vector<unsigned int> indirectBuf;
	// index DMD_WS_BLOCK_DATA_SIZE contains buffer size needed for getting data blob
	int size = sizeof(unsigned int);
	/*int bytesRead =*/ PatLV.GetTSBlockData(currentBlock, DMD_BlockDataSize, (void *)&indirectSize, size, false, true);
	if (indirectSize > 0)   {
	    indirectBuf.resize(indirectSize);
	    dataPtr = &(indirectBuf[0]);
	    // index DMD_WS_BLOCK_DATA contains data blob
	    /*bytesRead =*/ PatLV.GetTSBlockData(currentBlock, DMD_BlockData, (void *&)dataPtr, indirectSize, false, true);
	}
	if (dataPtr == NULL)  {
	    char errMsg[1024];
	    sprintf(errMsg, "PatternVerify internal error, Cannot read micro-instructions from pattern object.");
	    UTL_ReportError(UTL_ERR_INVALID_CONTEXT, errMsg);
	    return false;
	}
	
	std::vector<uint64_t> expectUnist;
	DMD_InstrData instrData;
	instrData.Serialize(dataPtr);

	int numOpcodes = *dataPtr;
	
	unsigned int rptValue = 0;
	for (int opcodeOffset = 0; opcodeOffset < numOpcodes; opcodeOffset++) {
	    unsigned int tmp[2];
	    unsigned int *tmpPtr = tmp;

	    DMDMicroCodeBits microInst;
	    microInst.clear();
	    unsigned int opcode;

	    // Get expected Period Timset
	    // set global timeset
	    unsigned int vecId = opcodeOffset;
	    unsigned int vidOffset = opcodeOffset;
	    unsigned int vidx = lvectorids[vecId];
	    int gwid = vectorIdToGwidLookup[vidx];

	    LookUpTable::const_iterator tsItr = tsetLookup.find(gwid);
	    csc::UINT32 tset =  (tsItr != tsetLookup.end()) ? tsItr->second : -1;
	    LookUpTable::const_iterator fsItr = fsetLookup.find(gwid);
	    csc::UINT32 fset = (fsItr != fsetLookup.end()) ? fsItr->second : -1;

	    if (instrData[opcodeOffset].GetWFT() == 255) {
		// tset and fset are 255 when inserting vectors for MatchVectpr
		tset = 255;
		fset = 255;
	    }

	    microInst.fields.tset = tset;
	    microInst.fields.fset = fset;
	    microInst.fields.ucode = instrData[opcodeOffset].GetMicroInstr();
	    microInst.fields.cond = instrData[opcodeOffset].GetCondMicroInstr();
	    microInst.fields.dcStart = instrData[opcodeOffset].GetDCStart();
	    microInst.fields.dcEnd = instrData[opcodeOffset].GetDCEnd();
	    
	    unsigned int operand = 0;
	    if ((instrData[opcodeOffset].GetFlags() & DMD_InstMatchPipeline) == DMD_InstMatchPipeline) {
		operand = utlPat.GetPatternMatchPipeline() -2;
		instrData[opcodeOffset].SetOperand(operand);
	    }

	    if ((instrData[opcodeOffset].GetFlags() & DMD_InstSendPipeline) == DMD_InstSendPipeline) {
		operand = utlPat.GetPatternSendPipeline() -2;
		instrData[opcodeOffset].SetOperand(operand);
	    }
	    
	    // check to see if this micro-instruction contains a label reference
	    std::map<int, int>::const_iterator addrIter = resolvedAddrsMap.find(opcodeOffset+vec_offset);
	    if (addrIter != resolvedAddrsMap.end()) {
		int addr = addrIter->second;
		// update the reference location
		instrData[opcodeOffset].SetOperand(addr);
	    }

	    microInst.fields.operand = instrData[opcodeOffset].GetOperand();
	    if (microInst.fields.ucode == 0x1F) {
		if (microInst.fields.operand ==1) {
		    // remove exit opcodes so compare of HW and Exp instructions works. PatternExit
		    // adds exit instructions to stop location inthe pattern.
		    microInst.fields.ucode = 0;
		    microInst.fields.operand =0;
		}
		if (microInst.fields.operand == 0 &&  microInst.fields.tset == 255) {
		    // this is part of a matchVector translation, we need to add 3 vectors of cellids in the
		    // the uncompressed data which have the same data as the vector offset opcodeOffset -1
		    numVecs += 3;  // 3 extra vectors because of expanding the MatchVector 
		    unsigned int vidx = lvectorids[opcodeOffset-1];
		    std::vector<int>::iterator lvectidIt = lvectorids.begin();
		    lvectorids.insert(lvectidIt+opcodeOffset-1, 3, vidx);

		    for (int pinIndex = 0; pinIndex < validPins.size(); pinIndex++) {
			int pgid = validPins[pinIndex];
			if (unCompBlockVectorData[pgid].size() > 0) {
			    std::vector<short>& lcellids = unCompBlockVectorData[pgid];
			    short lcellid = lcellids[opcodeOffset-1];
			    std::vector<short>::iterator it = lcellids.begin();
			    lcellids.insert(it+opcodeOffset-1, 3, lcellid);
			}
		    }
		}
	    }
		
	    expectUnist.push_back(microInst.all);
	}
	
	blockGood = VerifyPatternBlock(unCompBlockVectorData, expectUnist, resolvedAddrsMap, DataLU, validPins, vec_offset, numVecs, utlSrcPat, namespaceId, slice);
	if (blockGood == false) {
	    //vectorStatus = false;
	    verifyStatus = false;
	}
		
	vec_offset += numVecs;
    }


    UTLPatternType patType = utlSrcPat.GetPatternType();
    if (patType.GetPatternContent() == UTL_SCAN_PAT) {
	
	if (bHasScan) {
	    int chainCount=0;
	    DMD_ScanSetup *scanSetup = NULL;
	    bool complete_load = true;
	    
	    bHasScan = GetScanLookups(utlSrcPat, dataLookup, scanSetup, scanIdToLCellId, ScanDataLU, ScanChainData, 
				      pgidToScanPinIndex, scanPinIndexToPatternPinIndex, validScanPins, validPins,
				      scanPinCount, complete_load, num_scan_elements, chainCount, largestPgid);

	    std::vector<std::vector<int16>> scanVectorData;  // per scan pin scan data lcellids;
	    scanVectorData.resize(scanPinCount);
	    int scanMode = scanSetup->GetScanMode();
	    int vecsPerBoard = 0x1 <<scanMode;

	    int numScanBlocks = utlSrcPat.GetNumBlocks(UTL_ScanBlk);
	    for (int scanBlock = 0; scanBlock< numScanBlocks; ++scanBlock) {
	    
	    
		int num_scan_elements = utlSrcPat.GetBlockSize(scanBlock, UTL_ScanBlk);
		for (int scanPinIndex = 0; scanPinIndex < scanPinCount; scanPinIndex++) {
		    
		    int bufferSize = (num_scan_elements-1) /4 +1;
		
		    int16 data_buffer[bufferSize];
		    std::vector<int16>&  scanCellData = scanVectorData[scanPinIndex];
		    int pgid = validScanPins[scanPinIndex];
		    std::vector<int16>& scanid_to_lcellid = scanIdToLCellId[scanPinIndex];
		    
		    int numVectorData = utlSrcPat.GetVectorData(scanBlock, UTL_ScanBlk, pgid, data_buffer, bufferSize, false, complete_load);
		    if (numVectorData == -1) {
			sprintf(errMsg, "Internal error in DMD_PatternLV::VerifyPattern, GetVectorData failed");
			UTL_ReportError(UTL_ERR_GENERIC_WARNING, errMsg);
			return false;
		    }
		
		    for (int scan_cell_index = 0; scan_cell_index < num_scan_elements; scan_cell_index++) {
			int word_index = scan_cell_index / 4;
			int word_shift = (scan_cell_index % 4) *2;
			int scanId = (data_buffer[word_index] >> word_shift) & 0x3;
			
			int lcellid = scanid_to_lcellid[scanId];
			scanCellData.push_back(lcellid);
		    }
		}
		
	    }



	    UTL::PinML patPinML = PatLV.GetPins();
	    utl_IPinML iPins = UTL_GetInternalPinML(patPinML);
	    // Disable NULL_PINS and pins not of this hwType
	    iPins.SetFilter(GetD96DigitalFilter());
	    const LTXC::Core::Resource &patRsrcs(iPins.GetFilteredTesterBusResource());
	    LTXC::Core::SegmentRsrcIter segItr(patRsrcs);

	    int segIdx = 0;
	    int slotNum = -1;
	    for (; !segItr.atEnd(); ++segItr, segIdx++) {

		int slotNum = segItr->getSlotId();
		std::vector<int> scanPgidsToLoad;
		bool containsScan = GetScanPinsToLoad(slotNum, validScanPins, scanPgidsToLoad);

		if (containsScan) {
		    // calculate the expected size of the data

		    // create the expect data for the scan
		    std::vector<DMD_PatScanChainData>::iterator scanChainData_it;
		    std::vector<std::vector<unsigned int>> scanExpectData;

		    int numVectorsPerBus = (num_scan_elements -1) / 72 +1;
		    unsigned int numVecs = vecsPerBoard* numVectorsPerBus;
		    scanExpectData.resize(numVecs);

		    int startElement = 0;
		    int scanElement = 0;
		    int busNumber =0;
		    int busStartVec = 0;
		    int numScanBuses  = 0;
		    while (startElement < num_scan_elements) {
			busNumber = 0;
			// fill in the blockVectorData for each scan chain for this block
			for (scanChainData_it = ScanChainData.begin(); scanChainData_it != ScanChainData.end(); scanChainData_it++)  {
			    unsigned int dmd_data = 0;
			    std::vector<unsigned int>& sv = scanExpectData[busStartVec+scanChainData_it->ChainId];
			    if ((scanChainData_it->ScanPinLoc1 >= 0 && find(scanPgidsToLoad.begin(), scanPgidsToLoad.end(), validScanPins[scanChainData_it->ScanPinLoc1]) == scanPgidsToLoad.end()) ||
				(scanChainData_it->ScanPinLoc2 >= 0 && find(scanPgidsToLoad.begin(), scanPgidsToLoad.end(), validScanPins[scanChainData_it->ScanPinLoc2]) == scanPgidsToLoad.end()))
				continue;

			    if (scanChainData_it->NumPins == 1)   {

				// this chain uses all three bits for on scan pin
				if (scanChainData_it->ScanPinLoc1 >= 0)  {
				    scanChainData_it->blockVectorData1 = scanVectorData[scanChainData_it->ScanPinLoc1].data();
				    for (scanElement = startElement; scanElement < num_scan_elements; scanElement++) {
					int16 lcellid = scanChainData_it->blockVectorData1[scanElement];
					dmd_data = ScanDataLU[scanChainData_it->ScanPinLoc1][lcellid];
					sv.push_back(dmd_data);
					if (scanElement == num_scan_elements-1) {
					    // end of the scan chain, fill the rest with 0
					    for (;  scanElement-startElement < 71; scanElement++)
						sv.push_back(0);
					}
				    
					if (scanElement - startElement +1 == 72) {
					    break;
					}
				    }
				}
				busNumber++;
				if (startElement == 0)
				    numScanBuses++;
			    }
			    else {
				// the pattern is sharing the 3 bits betweens input and output pins, Get the data for
				// int input and output pins.
				for (scanElement = startElement; scanElement < num_scan_elements; scanElement++) {
				    unsigned int dmd_data1 = 0;
				    unsigned int dmd_data2 = 0;

				    if (scanChainData_it->ScanPinLoc1 >= 0)  {
					
					scanChainData_it->blockVectorData1 = scanVectorData[scanChainData_it->ScanPinLoc1].data();
					int16 lcellid = scanChainData_it->blockVectorData1[scanElement] ;
					dmd_data1 = ScanDataLU[scanChainData_it->ScanPinLoc1][lcellid];
				    }
				    
				    if (scanChainData_it->ScanPinLoc2 >= 0 && find(scanPgidsToLoad.begin(), scanPgidsToLoad.end(), validScanPins[scanChainData_it->ScanPinLoc2]) != scanPgidsToLoad.end())  {
					scanChainData_it->blockVectorData2 = scanVectorData[scanChainData_it->ScanPinLoc2].data();
					int16 lcellid = scanChainData_it->blockVectorData2[scanElement] ;
					dmd_data2 = ScanDataLU[scanChainData_it->ScanPinLoc2][lcellid];
				    }
				    dmd_data = (dmd_data1 | dmd_data2);
				    sv.push_back(dmd_data);
				    if (scanElement == num_scan_elements-1) {
					// end of the scan chain, fill the rest with 0
					for (;  scanElement-startElement < 71; scanElement++)
					    sv.push_back(0);
				    }
				    if (scanElement - startElement +1 == 72) {
					break;
				    }
				}
				busNumber++;
				if (startElement == 0)
				    numScanBuses++;
			    }
			}

			int numRemoved = 0;
			for (int vindex = 0; vindex < vecsPerBoard-1; vindex++) {
			    if (scanExpectData[busStartVec+vindex-numRemoved].empty()) {
				scanExpectData.erase(scanExpectData.begin()+busStartVec+vindex-numRemoved);
				numRemoved++;
			    }
			}
			if (numRemoved > 0)
			    scanExpectData.resize(scanExpectData.size()+numRemoved);

			for (int vindex = busNumber; vindex < vecsPerBoard; vindex++) {
			    // add empty vectors for the remaining busses that are not used.
			    std::vector<unsigned int>& sv = scanExpectData[busStartVec+vindex];
			    sv.resize(72);
			    fill(sv.begin(), sv.end(), 0);
			}

			busStartVec += vecsPerBoard;
			startElement = scanElement+1;
		    }
		    
		    // read the scan data from the hardware
		    
		    DMD_PatternAllocator *PA = DMD_PatternAllocator::Instance();
		    unsigned int  startVec = PA->GetScanAddr(GetPID());
		    
		    std::vector< std::vector<unsigned int> > ExpectMemData;
		    std::vector<int> patternChannels;
		    
		    
		    std::vector<std::vector<unsigned int>> scanHWMemory;
		    status = ReadScanMemory(slotNum, startVec, numVecs, num_scan_elements, vecsPerBoard, numScanBuses, scanHWMemory);
		    if (status == false) {
			printf ("Verify Error, Pattern %s,  scan data for slot = %d, startAddr = %d, numVecs = %d, cannot read HardwareData\n", GetName(),  slotNum, startVec, numVecs);
			verifyStatus = false;
		    }
		    // check the expectData versus the data from the hardware
		    else {
			for (int vecIndex =0; vecIndex < numVecs; vecIndex++) {
			    std::vector<unsigned int>& scanExpectVecData = scanExpectData[vecIndex];
			    std::vector<unsigned int>& scanHWVecData = scanHWMemory[vecIndex];
			    if (scanExpectVecData.size() != scanHWVecData.size()) {
				printf ("Verify internal Error, Pattern %s,  scan data for slot = %d, loadAddr = %d, offset = %d, expect size different from HW size \n", GetName(),  slotNum, startVec, vecIndex);
				verifyStatus = false;
			    }
			    else if (std::equal(scanExpectVecData.begin(), scanExpectVecData.end(), scanHWVecData.begin()) == false) {
				printf ("Verify Error, Pattern %s,  scan data for slot = %d, loadAddr = %d, offset = %d, is not loaded correctly\n", GetName(),  slotNum, startVec, vecIndex);
				DisplayVerifyErrors(scanExpectVecData, scanHWVecData);
				verifyStatus = false;
			    }
			}
		    }
		    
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


