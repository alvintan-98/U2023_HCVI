//
// Copyright (C) LTX-Credence 2010
//               ALL RIGHTS RESERVED
//
// Module: XS_PeriodTimesetLoad.cpp
// Created: Nov 10, 2010
// Description:
//

#include "vector"
#include "map"
#include "set"
#include "XS_Pattern.h"
#include <XS_TimesetLookup.h>

// include enVision header files for VectorID and WFTNameId
#include <EVP_IdLookup.hxx>
#include <WSVectorDataGlobals.hxx>

#include <tpa.h>

#include <algorithm> 


using namespace XSPatWS;

// ***********************************************************************************************************************************************
//  XS_NormPatternLV Timeset loader
// ***********************************************************************************************************************************************

void XS_NormPatternLV::
TranslateAndLoadWFRefs(const vector<int> &buff, const vector<unsigned8> &GlobalTS, int vectorOffset, int mem_type, bool useLoadXRef) const
{
    UTLInstrPatVarSupport patlv(PatLVId);
    UTLSrcPatVarSupport src_patlv = PatLV.GetSourcePatLV();
    //
    // Need to find out the wftnameid associated with each vector. Since wftnameid 
    // is submited as key by the waveform compiler into the widmanager as key
    // for ts periods.
    std::vector<int> ltogvectorid_lookup =  src_patlv.GetLVectorIdToVectorIdLookup();
    // create buffer for the id to period ltsa lookup
    std::map<int, int> id_to_period_ltsa;

    reg_names ptrReg = (mem_type == EVr_DPM_WID) ? DPASTR : CPMPTR;
    reg_names dataReg = (mem_type == EVr_DPM_WID) ? TSDLTSA : TSCLTSA;
    uint32_t writeMask = (mem_type == EVr_DPM_WID) ? 0xffffffff : 0x3F3F3F3F;
    XSMemoryWriteHelper writeHelper(0, GetPhysicalAddr(), dataReg, ptrReg, 4, writeMask);

    int NumVecs = buff.size();
    for (int vectorIdx = 0; vectorIdx < NumVecs; vectorIdx++)
    {
        // Caches processed vector id for performance.
        std::map<int, int>::iterator id_to_period_ltsaLB = id_to_period_ltsa.lower_bound(buff[vectorIdx]);
        if (id_to_period_ltsaLB == id_to_period_ltsa.end() || id_to_period_ltsaLB->first != buff[vectorIdx])
        {
            EVP_VectorID vector_id(ltogvectorid_lookup[buff[vectorIdx]]);
            int lrefid =  vector_id.GetWFTNameIdValue();
            int ts = (lrefid >= 0 && lrefid < GlobalTS.size()) ? GlobalTS[lrefid] & 0x3F : 0;
            id_to_period_ltsa.insert(id_to_period_ltsaLB, make_pair(buff[vectorIdx], ts));
        }
        //
        // if we are using the load cross-reference, the wftref will be copied into all memory locations
        // associated with this vector (it will be 1:1 other than scan vectors).
        int loadAddress = -1, loadEndAddress = -1;
        if (useLoadXRef)
            GetDestLoadAddress(vectorIdx + vectorOffset, loadAddress, loadEndAddress);
        else
            loadAddress = loadEndAddress = vectorIdx + vectorOffset;

        for (int loadVector = loadAddress; loadVector <= loadEndAddress; loadVector++)
            writeHelper.Write(loadVector, id_to_period_ltsa[buff[vectorIdx]]); 
    }
    writeHelper.FlushBuffer();
}



/* ***************************************************************************** */

int XS_NormPatternLV::
LoadWFRefData (int block, int VectorOffset, int mem_type, const std::vector<unsigned8> & GlobalTS) const
{
    int NumVecs = 0;
    if ((GetLoaderStatus() & XS_InitialLoad) == 0 && ((PatternWorkSpace->GetBlockDirtyFlags(block) & XS_WSVectorIdDirty) == 0 )) {
	NumVecs = PatternWorkSpace->GetBlockSize(block);
	return NumVecs;
    }

    int vector_block_size = GetVectorBlockSize();
    vector<int> buff(vector_block_size, 0);
    NumVecs = GetWFRefBlockData(block, &(buff.front()), vector_block_size);
    if (NumVecs < vector_block_size)
	buff.resize(NumVecs);
    if (NumVecs > 0)
        // Load the VectorIDs, TRUE -> buffer contains local vector ids.
        TranslateAndLoadWFRefs(buff, GlobalTS, VectorOffset, mem_type, true);
    return (NumVecs);
}

/* ***************************************************************************** */

bool XS_NormPatternLV::
LoadWFRefs() const
{
    boolean status = true;

    XS_NormPatternLV *Ptr = (XS_NormPatternLV *)this;
    int NumBlocks = 0;

    tr_assert(GetPID() > 0);

    bool ws_opened = false;
    bool file_opened = false;
    XS_PatternLVStatus LoaderStatus = GetLoaderStatus();
    UTLPatternType Pattern_type = GetPatternType();

    UTLSrcPatVarSupport src_patlv = PatLV.GetSourcePatLV();
    const UTLPatternNamespaceSupport pg = src_patlv.GetPatternNameSpace();
    XS_TimeSetLookup *timeset_lookup = XS_TSLookupManager::Instance()->GetTimeSetLookup(pg.GetID());
    int data_ratio = Pattern_type.GetDataRatio();

    const std::vector<unsigned8> &periods = timeset_lookup -> GetPeriodLTSAddress(UTLDigitalSlice(PatLV.GetDomainId(), data_ratio));
    if (periods.empty())
        return (FALSE);

    int32 mem_type;
    switch (Pattern_type.GetPatternContent())
    {
    case XS_DPM_PAT:
    case UTL_KAP_PAT:
    case UTL_SCAN_PAT:
        mem_type = EVr_DPM_WID;
        break;
    case XS_CPM_PAT:
        mem_type = EVr_CPM_WID;
        break;
    default:
        return (FALSE);
    }
    
    int NumVecs = 0;

    if (PatternWorkSpace == NULL)
    {
        ((XS_PatternLV *)this)->OpenSession(XSPatWS::XS_WS_RND);
        if (PatternWorkSpace == NULL)
            return (false);
    }

    NumBlocks = PatternWorkSpace->GetNumBlocks();

    int multiplier = 1; // by default multiler is 1 (it could be > 1, for KAP pattern)
    if (Pattern_type.GetPatternContent() == UTL_KAP_PAT)
    {
        int total_kap_vectors_loaded = 0;
        multiplier = ((XS_NormPatternLV *)this)->FluffKapNumVectors(total_kap_vectors_loaded);
    }
    for (int ii = 0; ii < multiplier; ii++)  // 1 for CPM/DPM pattern, >= 1 for KAP pattern
    {
        int VectorOffset = 0;
        for (int block = 0; block < NumBlocks; block++)
        {

            NumVecs = 0; 
            NumVecs = LoadWFRefData(block, VectorOffset, mem_type, periods);
            if (NumVecs < 1)
                status = FALSE;
            VectorOffset += NumVecs;
        }
    }

    ResetLoaderStatus(XS_StaleWFRefs);
    // Reset the PatternLV's force_pattern_reaload WFRefs flag (if set)
    ResetForcePatternReloadFlags(XS_StaleWFRefs);

    return (status);
}




