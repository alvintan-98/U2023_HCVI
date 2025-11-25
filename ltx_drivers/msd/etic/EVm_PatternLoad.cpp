//
// Copyright (C) LTX 2004
//               ALL RIGHTS RESERVED
//
// Author: Alexei Goriainov
// Module: EVm_PatternLoad.cpp
// Created: Apr 24, 2004
// Description:
//
// History:
//    04-21-04  agoriain  Initial version

#include <string>

#include <EVm_ChanMapImp.h>
#include <EVm_ChanMapPattern.h>
#include <FXDPM.h>
#include <FXCPM.h>
#include <FXCPMOverlay.h>
#include <sys/stat.h>

char vbtToStr[][VBT_LAST] = {"UNK","SVM", "LVM", "CPMO", "DPMO", "CPM", "DPM", "KA", "CPMBG"};


MSD_STATUS msd_unload_pattern_file(FXPatternLoadData* pf)
{
    if (pf == NULL) 
        return MSD_OK;

    PatternList* pl = MSDPatternList();

    // Free memory
    address_t cpmAddr = pf->GetSVMBase();
    address_t dpmAddr = pf->GetLVMBase();
    if (cpmAddr != INVALID_ADDR) {
        MsdCPM().Free(MSD_LOADER_PROC, cpmAddr);
        if (pf->ExecutionMode() == EVP_ExecuteDVM) {
            address_t igenBaseAddr = FXCPM::BaseIGENAddrDVM(cpmAddr);
            if (igenBaseAddr < cpmAddr)
                MsdCPM().Free(MSD_LOADER_PROC, igenBaseAddr);
        }
    }

    if (dpmAddr != INVALID_ADDR) 
        MsdDPM().Free(MSD_LOADER_PROC, dpmAddr);
    address_t psAddr = pf->PatternSequenceAddr();
    MsdDPM().Free(MSD_LOADER_PROC, psAddr);

    // Deallocate used Pgids
    pf->ClearChanMapPgids();
    pf->ClearWaveTypePins();

    MSDDeallocatePgid(pf->UsedPins());
    MSDDeallocatePgid(pf->FirstPin());
    if (int(pf->DspSendPins()) != TR_NULL_PIN && pf->DspSendPins()!=EV_Pgid::NIL) 
        MSDDeallocatePgid(pf->DspSendPins());

    if (int(pf->BurstWaitPins()) != TR_NULL_PIN && pf->BurstWaitPins()!=EV_Pgid::NIL) 
        MSDDeallocatePgid(pf->BurstWaitPins());

    if (pf->CPMOverlayCreated()) {
        MsdDeleteCPMOverlay(pf);
    }

    pl->DeletePatternFile(pf->GetName(), TRUE);
    return MSD_OK;
}


MSD_ETIC_API MSD_STATUS msd_patterns_clear()
{
	MSD_TRY
	FXPatternList * pList = MSDPatternList();
	const PatternFile * pf = pList->FirstPatternFile();
    
    while (pf != NULL){
        msd_unload_pattern_file((FXPatternLoadData*)pf);
		pf = pList->FirstPatternFile();
	}

    pList->ClearUsedPins();
    pList->RemoveAllTimingSets();

	MSD_CATCH(msd_patterns_clear)
    return MSD_OK;
}

void msd_pattern_sequence_dump(PatternSequence* ps)
{
    /*
    sprintf(traceBuf, "PatternSequence = %d entries", ps->EntryCount());
    TraceDebug(traceBuf);

    FXPatSeqEntry* pse = NULL;

    if (ps->EntryCount() > 0) {
        AddTracePrefix("\t");
        sprintf(traceBuf, "Num\tType\t      SQSA         SQCN         SQSO");
        TraceDebug(traceBuf);

        TraceDebug("----------------------------------------------------------------");
        for (int i = 0; i<ps->EntryCount(); i++) {
            pse = ps->GetEntry(i);

            sprintf(traceBuf,"%3d\t%s\t0x%8.8X   0x%8.8X   0x%8.8X", i, pse->TypeStr(), 
                    pse->SQSA(), pse->SQCN(), pse->SQSO());
            TraceDebug(traceBuf);
        }
        RemoveTracePrefix("\t");
    }
    */
}

void msd_pattern_dump(Pattern* p)
{
    const VectorBlock* vb = NULL;
    int numVB = 0;
    
    sprintf(traceBuf, "Pattern = %s", p->PatternName());
    TraceDebug(traceBuf);

    AddTracePrefix("\t");
    sprintf(traceBuf, "Pin Count = %ld", p->GetPatternLabel()->NumPins());
    TraceDebug(traceBuf);

    sprintf(traceBuf, "Vector Count = %ld", p->NumVectors());
    TraceDebug(traceBuf);

    numVB = 0;
    vb = p->GetFirstVectorBlock();
    while (vb != NULL) {
        numVB++;
        vb = (VectorBlock*) vb->Next();
    }

    sprintf(traceBuf, "VectorBlock Count = %d", numVB);
    TraceDebug(traceBuf);

    AddTracePrefix("\t");
    if (numVB > 0) {
        sprintf(traceBuf, "Num\tType\tOffset\tVectors\tCPMAddr\tDPMAddr");
        TraceDebug(traceBuf);
        sprintf(traceBuf, "----------------------------------------------------------------------");
        TraceDebug(traceBuf);

        vb = p->GetFirstVectorBlock();
        numVB = 0;

        char dpmAddr[16];
        char cpmAddr[16];
        
        while (vb != NULL) {
            if (vb->Type() == VBT_DPM || vb->Type() == VBT_DPMO || vb->Type() == VBT_KA) {
                sprintf(dpmAddr, "0x%4.4lX", vb->PhysicalAddress());
                *cpmAddr = '\0';
            }
            else {
                sprintf(cpmAddr, "0x%4.4lX", vb->PhysicalAddress());
                *dpmAddr = '\0';
            }
            sprintf(traceBuf, "%3d\t%s\t0x%4.4lX\t0x%4.4lX\t%6s\t%6s", 
                    numVB, vbtToStr[vb->Type()], vb->BaseOffset(), 
                    vb->NumVectors(), cpmAddr, dpmAddr);

            TraceDebug(traceBuf);
            vb = (VectorBlock*) vb->Next();
            numVB++;
        }
    }
    RemoveTracePrefix("\t\t");
}

void msd_pattern_file_dump(const PatternFile* pf)
{
    sprintf(traceBuf, "Path = %s", pf->GetFullName());
    TraceDebug(traceBuf);

    Pattern* p = pf->GetPattern();
    if (p == NULL) 
        TraceDebug("Pattern = NULL");
    else 
        msd_pattern_dump(p);

    PatternSequence* ps = ((FXPatternLoadData*) pf)->GetPatternSequence();

    if (ps == NULL) 
        TraceDebug("PatternSequence = NULL");
    else {
        AddTracePrefix("\t");
        msd_pattern_sequence_dump(ps);
        RemoveTracePrefix("\t");
    }
}

MSD_STATUS msd_pattern_list_dump()
{
    PatternList* pl = MSDPatternList();

    if (pl == NULL) {
        TraceDebug("Pattern list is NULL.");
        return MSD_OK;
    }

    TraceDebug("---> Pattern list dump begin <---");
    sprintf(traceBuf, "%ld pattern files loaded.", pl->NumPatternFiles());
    TraceDebug(traceBuf);

    int n = 0;

    SetTracePrefix("\t");
    
    const PatternFile* pf = pl->FirstPatternFile();
    while (pf != NULL) {
        n++;

        sprintf(traceBuf, "Pattern file %d: %s", n, pf->GetName());
        TraceDebug(traceBuf);
        
        msd_pattern_file_dump(pf);
        TraceDebug("=================================================================================");
        pf = (const PatternFile*)pf->Next();
    }

    ClearTracePrefix();
    TraceDebug("---> Pattern list dump end <---");
    return MSD_OK;
}

MSD_STATUS msd_timing_set_list_dump()
{
    FXPatternList* pl = MSDPatternList();

    if (pl == NULL) {
        TraceDebug("Pattern list is NULL.");
        return MSD_OK;
    }

    int tsetListSize = pl->TSetListSize();
    sprintf(traceBuf, "%d timing sets allocated.", tsetListSize);
    TraceDebug(traceBuf);

    int n = 0;

    SetTracePrefix("\t");
    
    const TSetRec* tsr;

    TraceDebug("Num Ref Name");
    TraceDebug("------------------------------------------------------------------------");

    for (int i = 0; i < tsetListSize; i++) {
        tsr = pl->GetTSetRec(i);
        if (tsr != NULL) 
            sprintf(traceBuf, "%3d %3d %-40s", i, tsr->RefCount(), tsr->Name());
        else
            sprintf(traceBuf, "%3d     NULL", i);
        TraceDebug(traceBuf);
    }

    ClearTracePrefix();
    return MSD_OK;
}

MSD_ETIC_API MSD_STATUS msd_pattern_labels_dump(const char* patternName)
{
    PatternList* pl = MSDPatternList();

    if (pl == NULL) {
        TraceDebug("Pattern list is NULL.");
        return MSD_OK;
    }

    const PatternFile* pf = pl->FindPatternFile(patternName);
    if (pf == NULL) {
        sprintf(traceBuf, "Pattern \"%s\" is not loaded.", patternName);
        TraceDebug(traceBuf);
        return MSD_OK;
    }

    VectorLabel *vecLabel = (VectorLabel *)pf->GetPattern()->FirstVectorLabel();
    if (vecLabel == NULL) {
        sprintf(traceBuf, "No vector labels in pattern \"%s\".", patternName);
        TraceDebug(traceBuf);
        return MSD_OK;
    }

    int n = 1;
    
    sprintf(traceBuf, "Pattern \"%s\": %ld vector labels.", patternName, pf->GetPattern()->NumVectorLabels());
    TraceDebug(traceBuf);
    SetTracePrefix("\t");
    sprintf(traceBuf, "%3s %-40s %-6s %-6s Glob\tLoc\tWave\tPat", "Num", "Name", "Offset", "Addr");
    TraceDebug(traceBuf);
    TraceDebug("----------------------------------------------------------------------------------------------------------");

    // scan all vector labels    
    while (vecLabel != 0) {
        sprintf(traceBuf, "%3d %-40s 0x%4.4lX 0x%4.4lX %3d\t%2d\t%3d\t%2d", n,
                vecLabel->Name(),
                vecLabel->Offset(),
                vecLabel->PhysicalAddress(),
                vecLabel->IsGlobal()? 1 : 0,
                vecLabel->IsLocal()? 1 : 0,
                vecLabel->IsWave()? 1 : 0,
                vecLabel->IsPattern()? 1 : 0);
        TraceDebug(traceBuf);

        // get next label
        vecLabel = (VectorLabel*) vecLabel->Next();
        n++;
    }
    ClearTracePrefix();
    return MSD_OK;
}

MSD_ETIC_API MSD_STATUS msd_dpm_sim_dump(const EV_Pgid pgid, unsigned int startAddr, unsigned int numVectors)
{
    return MSD_OK;
}

MSD_ETIC_API MSD_STATUS msd_cpm_sim_dump(const EV_Pgid pgid, unsigned int startAddr, unsigned int numVectors)
{	
    return MSD_OK;
}

MSD_ETIC_API MSD_STATUS msd_dpm_dump(const EV_Pgid pgid, unsigned int startAddr, unsigned int numVectors)
{
    //TO DO: implement msd_dpm_dump using FXDPM::Unload instead of direct simulator access
    return msd_dpm_sim_dump(pgid,startAddr,numVectors);
}

MSD_ETIC_API MSD_STATUS msd_cpm_dump(const EV_Pgid pgid, unsigned int startAddr, unsigned int numVectors)
{
    //TO DO: implement msd_cpm_dump using FXDPM::Unload instead of direct simulator access
    return msd_cpm_sim_dump(pgid,startAddr,numVectors);
}


MSD_ETIC_API MSD_STATUS msd_pattern_dpm_dump(const char* patternName)
{
    const PatternList* pl = MSDPatternList();
    const PatternFile* pf = pl->FindPatternFile(patternName);

    if (pf == NULL) {
        sprintf(traceBuf, "Pattern \"%s\" is not loaded.", patternName);
        TraceDebug(traceBuf);
        return MSD_OK;
    }

    if (pf->GetPattern() == NULL) {
        sprintf(traceBuf, "Pattern \"%s\" is not loaded completely.", patternName);
        TraceDebug(traceBuf);
        return MSD_OK;
    }

    EV_Pgid pgid = MSDPatternLabelPgid(pf->GetPattern());
    
    msd_dpm_dump(pgid, pf->GetLVMBase(), pf->GetLVMNumVectors());
    
    return MSD_OK;
}

MSD_ETIC_API MSD_STATUS msd_pattern_cpm_dump(const char* patternName)
{
    const PatternList* pl = MSDPatternList();
    const PatternFile* pf = pl->FindPatternFile(patternName);

    if (pf == NULL) {
        sprintf(traceBuf, "Pattern \"%s\" is not loaded.", patternName);
        TraceDebug(traceBuf);
        return MSD_OK;
    }

    if (pf->GetPattern() == NULL) {
        sprintf(traceBuf, "Pattern \"%s\" is not loaded completely.", patternName);
        TraceDebug(traceBuf);
        return MSD_OK;
    }

    EV_Pgid pgid = MSDPatternLabelPgid(pf->GetPattern());
    
    msd_cpm_dump(pgid, pf->GetSVMBase(), pf->GetSVMNumVectors());
    
    return MSD_OK;
}


MSD_ETIC_API MSD_STATUS EVm_PatternDump(const char* patternName, const char* fileName, const int flags)
{
    //TO DO: implement EVm_PatternDump(const char* patternName, const char fileName, const int flags)
    return MSD_ERROR;
}

