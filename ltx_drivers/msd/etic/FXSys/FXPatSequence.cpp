#include <FXPatSequence.h>
#include <FXPatSeqEntry.h>
#include <EVm_Exception.h>
#include "msd/etic/EVm_Trace.h"
#include <EVm_WriteReg.h>
#include <algorithm>

const unsigned int PatternSequence::DPM_VECTORS_PER_SEQUENCE_ENTRY = 4; // per Niraj Rangwala e-mail

PatternSequence::PatternSequence(const Pattern& p) : m_pattern(&p)
{
    VectorBlock* vBlock = NULL;
    VectorBlock* nextBlock = NULL;
    VectorBlockType blkType;

    CPMPatSeqEntry* prevCPMEntry = NULL;
    CPMPatSeqEntry* currentCPMEntry = NULL;
    DPMOPatSeqEntry* currentDPMOEntry = NULL;

    int n = 0;
    vBlock = (VectorBlock*) p.GetFirstVectorBlock();

    if (vBlock == NULL) {
        sprintf(traceBuf, "No vectors found in pattern");
        throw base_msd_exception(traceBuf, __FILE__, __LINE__);
    }

    try {
        while (vBlock) {
            blkType = vBlock->Type();

            switch (blkType) {
            case VBT_DPMO: {                 
                if (!currentDPMOEntry) {
                    currentDPMOEntry = new DPMOPatSeqEntry;
                    AddEntry(currentDPMOEntry);
                }
                currentDPMOEntry->AddVectorBlock(vBlock);

                if (prevCPMEntry) {
                    prevCPMEntry->SetNextDPMOEntry(currentDPMOEntry);
                    prevCPMEntry = NULL;
                }

                currentCPMEntry = NULL;
                break;
            }
            case VBT_KA:{
                KALPatSeqEntry* kalEntry = new KALPatSeqEntry;
                kalEntry->AddVectorBlock(vBlock);
                AddEntry(kalEntry);
    
                if (prevCPMEntry) {
                    prevCPMEntry->SetNextDPMOEntry(kalEntry);
                    prevCPMEntry = NULL;
                }
                currentCPMEntry = NULL;
                currentDPMOEntry = NULL;

                vBlock = (VectorBlock*)vBlock->Next();
                n++;
                while (vBlock) {
                    blkType = vBlock->Type();
                    if (blkType == VBT_KA) {
                        kalEntry->AddVectorBlock(vBlock);
                    }
                    else {
                        sprintf(traceBuf, "Pattern loader internal error: only keep alive block can follow keep alive block.");
                        throw base_msd_exception(traceBuf, __FILE__, __LINE__);
                    }
                    vBlock = (VectorBlock*)vBlock->Next();
                    n++;
                }
                break;
            }

            case VBT_CPM: {
                if (currentCPMEntry == NULL) {
                    currentCPMEntry = new CPMPatSeqEntry(p.ExecMode());
                    AddEntry(currentCPMEntry);
                    prevCPMEntry = currentCPMEntry;
                }

                currentCPMEntry->AddVectorBlock(vBlock);
                currentDPMOEntry = NULL;
                break;
            }

            case VBT_DPM:{
                if (currentCPMEntry == NULL) {
                    throw base_msd_exception("Pattern loader internal error: VBT_DPM block must follow VBT_CPMBG block.", __FILE__, __LINE__);
                }

                currentCPMEntry->AddVectorBlock(vBlock);
                currentDPMOEntry = NULL;
                break;
            }

            case VBT_CPMBG: {
                if (n == 0) {
                    ILDAPatSeqEntry* ildaEntry = new ILDAPatSeqEntry;
                    VectorBlock* dpmBlock = (VectorBlock*) vBlock->Next();
                    if (dpmBlock->Type() != VBT_DPM) {
                        delete ildaEntry;
                        throw base_msd_exception("Pattern loader internal error: VBT_CPMBG block must be followed by VBT_DPM block", __FILE__, __LINE__);
                    }
                    ildaEntry->AddVectorBlock(dpmBlock);
                    AddEntry(ildaEntry);

                    if (currentCPMEntry != NULL) {
                        throw base_msd_exception("Pattern loader internal error: currentCPMEntry != NULL on first vector block.", __FILE__, __LINE__);
                    }

                    currentCPMEntry = new CPMPatSeqEntry(p.ExecMode());
                    AddEntry(currentCPMEntry);
                    prevCPMEntry = currentCPMEntry;
                }
                else {
                    if (currentCPMEntry == NULL) {
                        throw base_msd_exception("Pattern loader internal error: VBT_CPMBG block must follow VBT_CPM block or be the first block in the pattern.", __FILE__, __LINE__);
                    }
                }
                currentCPMEntry->AddVectorBlock(vBlock);
                currentDPMOEntry = NULL;
                break;
            }
            case VBT_CPMO: {
                CPMPatSeqEntry* cpmoEntry = new CPMPatSeqEntry(p.ExecMode());
                cpmoEntry->AddVectorBlock(vBlock);
                AddEntry(cpmoEntry);
                prevCPMEntry = cpmoEntry;
                currentCPMEntry = NULL;
                currentDPMOEntry = NULL;
                break;
            }        

            default:
                // invalid vector block
                sprintf(traceBuf, "Pattern loader internal error: unrecognized vector block type %d, block number %d)", int(vBlock->Type()), n); 
                throw base_msd_exception(traceBuf, __FILE__, __LINE__);
            }

            if (vBlock) {
                vBlock = (VectorBlock*)vBlock->Next();
                n++;
            }
        }
    }
    catch (...) {
        Clear();
        throw;
    }
    SetEndBit();    
}


PatternSequence::~PatternSequence()
{
    Clear();
}

void PatternSequence::AddEntry(FXPatSeqEntry* e)
{
    m_sequence.push_back(e);
}

int PatternSequence::EntryCount()
{
    return (int)m_sequence.size();
}


int PatternSequence::PatchCount()
{
    return (int)m_patches.size();
}

FXPatSeqEntry* PatternSequence::GetEntry(int index)
{
    return (FXPatSeqEntry*) m_sequence[index];
}

void PatternSequence::SetEntry(int index, FXPatSeqEntry* pse)
{
    m_sequence[index] = pse;
}


PatSeqEntryPatchData* PatternSequence::GetPatch(int index)
{
    return (PatSeqEntryPatchData*) m_patches[index];
}


void PatternSequence::Clear()
{
    int i;
    for (i = 0; i < EntryCount(); i++)
        delete GetEntry(i);
    
    for (i = 0; i < PatchCount(); i++) {
        PatSeqEntryPatchData* patch = GetPatch(i);
        delete patch->OriginalEntry();
        delete patch;
    }

    m_sequence.clear();
    m_patches.clear();
}

void PatternSequence::Write()
{
    if (!StartAddrValid()) 
        throw e_invalid_addr(m_startAddr, __FILE__, __LINE__);

    FXPatSeqEntry* pse;
    msd_write_int(CBALL, 0x0B);   	// all pin write on, exec off
    for (int i = 0; i < EntryCount(); i++) {
        pse = GetEntry(i);
        pse->Write(m_startAddr+i*4);
    }
    msd_write_int(CBALL, 0x2);		// all pin write off
}

void PatternSequence::SetEndBit()
{
    FXPatSeqEntry* pse = GetEntry(EntryCount() - 1);
    if (pse->Type() != PT_KAL) // end bit should not be set on keep alive entry
        pse->SetEndBit(true); 
}

void PatternSequence::ApplyPatch(int index, FXPatSeqEntry* newEntry)
{
    FXPatSeqEntry* originalEntry = GetEntry(index);
    PatSeqEntryPatchData* patchData = new PatSeqEntryPatchData(index, originalEntry);
    m_patches.push_back(patchData);
    SetEntry(index, newEntry);
}

void PatternSequence::RestoreSequence()
{
    unsigned int entryAddr;
    int entryIndex;
    FXPatSeqEntry* originalEntry;
    FXPatSeqEntry* patchEntry;

    for (int i = 0; i < PatchCount(); i++) {
        PatSeqEntryPatchData* patch = GetPatch(i);
        entryIndex = patch->Index();
        originalEntry = patch->OriginalEntry();

        patchEntry = GetEntry(entryIndex);
        SetEntry(entryIndex, originalEntry);
        originalEntry->SetModified();

        delete patchEntry;
        delete patch;
    }
    m_patches.clear();
}

const char* PatternSequence::SetPatternStartLabel(const char* name)
{
    unsigned int startOffset;
    unsigned int startAddr;
    const VectorLabel* vecLabel;

    if (name && *name) {
        vecLabel = m_pattern->FindVectorLabel(name);
        if (NULL == vecLabel) {
            sprintf (traceBuf, "Label \"%s\" not found.", name);
            throw base_msd_exception(traceBuf, __FILE__, __LINE__);
        }
    }
    else
        vecLabel = m_pattern->GetPatternLabel();

    startOffset = vecLabel->Offset();
    startAddr = vecLabel->PhysicalAddress();

    FXPatSeqEntry* pse;
    VectorBlock* vb;
    VectorBlock* startBlock = NULL;
    FXPatSeqEntry* startEntry = NULL;
    int startEntryIndex = -1;
    unsigned int baseOffset;
    unsigned int blockVectorCount;

    RestoreSequence();

    for (int i = 0; i < EntryCount(); i++) {
        pse = GetEntry(i);

        for (int v = 0; v < pse->VectorBlockCount(); v++) {
            vb = pse->GetVectorBlock(v);
            baseOffset = vb->BaseOffset();
            blockVectorCount = vb->NumVectors();

            if (startOffset >= baseOffset && startOffset < baseOffset + blockVectorCount) {
                startBlock = vb;
                break;
            }
        }

        if (startBlock != NULL) {
            startEntry = pse;
            startEntryIndex = i;
            break;
        }
    }

//    3. If label is in CPM vector block and the offset in the block
//       is not 0, patch the starting address (SQCN) in the sequence table.
//    4. If label is the first vector in DPM block, and this DPM block
//       is not the first block in the pattern, patch preceding sequence table entry
//       with ILDA sequence entry.

    if (startBlock->Type() == VBT_CPMBG) {
        if (startOffset != baseOffset) 
            throw base_msd_exception("Can not start in the middle of DPM block.", __FILE__, __LINE__);

        vb = (VectorBlock*) startBlock->Next();

        if (vb->Type() != VBT_DPM) 
            throw base_msd_exception("CPMBG vector block must be followed by its DPM block", __FILE__, __LINE__);

        if (startEntryIndex > 1) {
            ILDAPatSeqEntry* newEntry = new ILDAPatSeqEntry();
            newEntry->AddVectorBlock(vb);
            ApplyPatch(startEntryIndex - 1, newEntry);
        }
    }

    if (startBlock->Type() == VBT_CPMO || 
        startBlock->Type() == VBT_CPM || 
        startBlock->Type() == VBT_CPMBG) {

        if (startAddr == INVALID_ADDR) {
            throw base_msd_exception("Internal error: Can not determine CPM pattern start addr .", __FILE__, __LINE__);
        }
        CPMPatSeqEntry* cpmEntry = (CPMPatSeqEntry*) pse;
        if (startAddr > cpmEntry->GetCPMStartAddr()) {
            // patch pattern start address
            CPMPatSeqEntry* newEntry = new CPMPatSeqEntry(*cpmEntry);
            newEntry->SetCPMStartAddr(startAddr);
            ApplyPatch(startEntryIndex,newEntry);
        }
    }

    if (startBlock->Type() == VBT_CPMBG) 
        startEntryIndex--; // have to start from ILDA entry

    m_patternStartEntryOffset = startEntryIndex;
	return vecLabel->Name();
}


void PatternSequence::WritePatternStartData()
{
    Write();
    unsigned int entryAddr = m_startAddr + 4 * m_patternStartEntryOffset;

    msd_write_int(SQST, entryAddr);
}

