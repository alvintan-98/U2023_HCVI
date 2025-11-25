#include <algorithm>

#include "FXPatSeqEntry.h"
#include <FXConst.h>
#include <EVm_Trace.h>
#include <EVm_WriteReg.h>
#include <EVm_Exception.h>

const char FXPatSeqEntry::ptToStr[][PT_LAST] = { "CPM", "CPMK", "DPMO", "KAL", "ILDA", "DPMOS"};
const unsigned32 FXPatSeqEntry::ST_END_OF_PATTERN = 0x80000000;
const unsigned32 FXPatSeqEntry::ST_IGNORE_FAIL    = 0x40000000;

const unsigned32 FXPatSeqEntry::PT_MASK = 0xE0000000;
const unsigned32 FXPatSeqEntry::PT_SHIFT = (32-3);

const unsigned32 FXPatSeqEntry::DPMO_START_MASK = 0x0FFFFFFF;
const unsigned32 FXPatSeqEntry::DPMO_STOP_MASK  = 0x0FFFFFFF;

const unsigned32 CPMPatSeqEntry::CPM_START_MASK  = 0x00003FFF;
const unsigned32 CPMPatSeqEntry::CPM_START_SHIFT = 0;

const unsigned32 CPMPatSeqEntry::CPM_STOP_MASK   = 0x3FFF0000;
const unsigned32 CPMPatSeqEntry::CPM_STOP_SHIFT  = 16;

const int CPMPatSeqEntry::CPM_DEFAULT_SSEL_MODE = 2;
const unsigned32 CPMPatSeqEntry::SSEL_MODE_SHIFT = (32-2);
const unsigned32 CPMPatSeqEntry::SSEL_MODE_MASK = 0xC0000000;
const unsigned32 CPMPatSeqEntry::CPM_SSEL_MODE[4] = {0x00000000, 0x40000000, 0x80000000, 0xC0000000};

void FXPatSeqEntry::AddVectorBlock(VectorBlock* vb)
{
    if (VectorBlockCount() == 0) 
        ProcessStartBlock(vb);
    
    m_vectorBlocks.push_back(vb);
    ProcessLastBlock(vb);
}

int FXPatSeqEntry::VectorBlockCount()
{
    return (int)m_vectorBlocks.size();
}

VectorBlock* FXPatSeqEntry::GetVectorBlock(int index)
{
    return m_vectorBlocks[index];
}


void FXPatSeqEntry::Write(unsigned int address)
{
    if (m_writtenToHardware) 
        return;

    // relies on setting auto-increment off and all pin write on in PatternSequence::Write()
    msd_write_int(DPASTR, address); // remove dependency on addr auto-increment
    msd_write_int(::SQSA, SQSA());
    msd_write_int(::SQSO, SQSO());
    msd_write_int(::SQCN, SQCN());

    m_writtenToHardware = true;
}

int FXPatSeqEntry::SourceSelectMode() const
{
    return 0;
}

CPMPatSeqEntry::CPMPatSeqEntry(MsdPatternExecMode execMode) : FXPatSeqEntry(), 
    m_usingDPMRegisterSend(false), m_usingDSPSend(false), m_execMode(execMode)
{
    SetType(PT_CPM);
    SetSourceSelectMode(CPM_DEFAULT_SSEL_MODE);
}

CPMPatSeqEntry::CPMPatSeqEntry(const CPMPatSeqEntry& pse) : FXPatSeqEntry(pse) 
{
    m_usingDPMRegisterSend = pse.m_usingDPMRegisterSend;
    m_usingDSPSend = pse.m_usingDSPSend;
    m_execMode = pse.m_execMode;
}

void CPMPatSeqEntry::AcceptVectorBlock(VectorBlock *vb)
{
    if (!(vb->Type() == VBT_CPM || vb->Type() == VBT_CPMO || vb->Type() == VBT_DPM || vb->Type() == VBT_CPMBG)) {
        sprintf(traceBuf, "Invalid vector block type %d for CPM sequence table entry", vb->Type());
        throw base_msd_exception(traceBuf, __FILE__, __LINE__);
    }
}

void CPMPatSeqEntry::ProcessStartBlock(VectorBlock *vb)
{
    if (vb->Type() != VBT_DPM) {
        unsigned int startAddr = vb->PhysicalAddress();
        if (m_execMode == MSD_PATTERN_EXEC_DVM) 
            startAddr =  startAddr >> 1;
        
        SetCPMStartAddr(startAddr);
        m_writtenToHardware = false;
    }
}

void CPMPatSeqEntry::ProcessLastBlock(VectorBlock *vb)
{
    // can not use register send from DPM and DSP Send in the same sequence entry
    if (vb->DspSendPins()->NumPins() > 0) {
        if (m_usingDPMRegisterSend) {
            throw base_msd_exception("Can not use both DSP Send and Register Send from DPM in the same pattern.", __FILE__, __LINE__);
        }
        SetSourceSelectMode(1);
        m_usingDSPSend = true;
    }

    if (vb->Type() == VBT_DPM && vb->RegSendPins()->NumPins() > 0 && m_usingDSPSend) {
        throw base_msd_exception("Can not use both DSP Send and Register Send from DPM in the same pattern.", __FILE__, __LINE__);
    }

    if (vb->Type() != VBT_DPM) {
        unsigned int stopAddr = vb->PhysicalAddress()+vb->NumVectors()-1;
        if (m_execMode == MSD_PATTERN_EXEC_DVM) 
            stopAddr = stopAddr >> 1;

        SetCPMStopAddr(stopAddr);
        m_writtenToHardware = false;
    }
}

void CPMPatSeqEntry::SetNextDPMOEntry(DPMOPatSeqEntry* dpmoEntry)
{
    m_SQSA = (m_SQSA & (~DPMO_START_MASK)) | (dpmoEntry->SQSA() & DPMO_START_MASK);
    m_SQSO = (m_SQSO & (~DPMO_STOP_MASK)) | (dpmoEntry->SQSO() & DPMO_STOP_MASK);
    if (dpmoEntry->Type() == PT_KAL) 
        SetType(PT_CPMK);
    m_writtenToHardware = false;
}


void CPMPatSeqEntry::SetCPMStartAddr(unsigned int addr)
{
    m_SQCN = (m_SQCN & (~CPM_START_MASK)) | ((addr & CPM_START_MASK) << CPM_START_SHIFT);
    m_writtenToHardware = false;
}

void CPMPatSeqEntry::SetCPMStopAddr(unsigned int addr)
{
    m_SQCN = (m_SQCN & (~CPM_STOP_MASK)) | ((addr & (CPM_STOP_MASK >> CPM_STOP_SHIFT)) << CPM_STOP_SHIFT);
    m_writtenToHardware = false;
}

unsigned int CPMPatSeqEntry::GetCPMStartAddr() const
{
    unsigned int startAddr = (m_SQCN & CPM_START_MASK) >> CPM_START_SHIFT;
    return startAddr;
}

DPMOPatSeqEntry::DPMOPatSeqEntry() : FXPatSeqEntry(), m_patternCount(0)
{
    SetType(PT_DPMO);
}

void DPMOPatSeqEntry::AcceptVectorBlock(VectorBlock *vb)
{
    if (vb->Type() != VBT_DPMO) {
        sprintf(traceBuf, "Invalid vector block type %d for DPMO sequence table entry", vb->Type());
        throw base_msd_exception(traceBuf, __FILE__, __LINE__);
    }
}

void DPMOPatSeqEntry::ProcessStartBlock(VectorBlock *vb)
{
    // Set DPMO start address here
    m_patternCount = 0;
    m_SQSA = (m_SQSA & (~DPMO_START_MASK)) | (vb->PhysicalAddress() & DPMO_START_MASK);
    m_SQSO = (m_SQSO & (~DPMO_STOP_MASK)) | (vb->PhysicalAddress() & DPMO_STOP_MASK);
    m_writtenToHardware = false;
}

void DPMOPatSeqEntry::ProcessLastBlock(VectorBlock *vb)
{
    unsigned int numCycles = vb->NumCycles();
    if (!numCycles)
        throw base_msd_exception("Internal loader error: DPM block with 0 cycle count encountered in pattern sequence", __FILE__, __LINE__);
    
    m_patternCount += numCycles;
    m_SQCN = m_patternCount;

    unsigned int numVecs = vb->NumVectors();
    unsigned32 stopAddr = m_SQSO & DPMO_STOP_MASK;
    stopAddr = stopAddr + numVecs - 1;
    m_SQSO = (m_SQSO & (~DPMO_STOP_MASK)) | (stopAddr & DPMO_STOP_MASK);
    m_writtenToHardware = false;
}


KALPatSeqEntry::KALPatSeqEntry() : DPMOPatSeqEntry(), m_currentKABlock(NULL)
{
    SetType(PT_KAL);
}

void KALPatSeqEntry::AcceptVectorBlock(VectorBlock *vb)
{
    if (vb->Type() != VBT_KA) {
        sprintf(traceBuf, "Invalid vector block type %d for KAL sequence table entry", vb->Type());
        throw base_msd_exception(traceBuf, __FILE__, __LINE__);
    }
}


void KALPatSeqEntry::ProcessLastBlock(VectorBlock *vb)
{
    if (VectorBlockCount() > 1) 
        return;

    DPMOPatSeqEntry::ProcessLastBlock(vb);
    m_currentKABlock = vb;
}

void KALPatSeqEntry::SetEndBit(bool endBit) 
{
    // end bit should never be set for Keep alive patterns
    return;
}

ILDAPatSeqEntry::ILDAPatSeqEntry() : FXPatSeqEntry()
{
    SetType(PT_ILDA);
}

void ILDAPatSeqEntry::AcceptVectorBlock(VectorBlock *vb)
{
    if (vb->Type() != VBT_DPM) {
        sprintf(traceBuf, "Invalid vector block type %d for ILDA sequence table entry", vb->Type());
        throw base_msd_exception(traceBuf, __FILE__, __LINE__);
    }
}

void ILDAPatSeqEntry::ProcessStartBlock(VectorBlock *vb)
{
    m_SQSA = (m_SQSA & (~DPMO_START_MASK)) | (vb->PhysicalAddress() & DPMO_START_MASK);
    m_writtenToHardware = false;
}

void ILDAPatSeqEntry::ProcessLastBlock(VectorBlock *vb)
{
     // do nothing here
}

