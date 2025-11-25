//**************************************************************
//
//  Revision Information:
//
//  $Revision: 19 $
//  $Date:  06/02/03 2:15p $
//  $Author:    sbaghdas $
//
//**************************************************************
//
//  $Workfile:   CSCPT_SeqBufDPIN96.cpp $
//
//--------------------------------------------------------------
//
//  Copyright(c) Credence Systems Inc., 2003
//
//  Version:    1.0
//
//  Date:       06/02/03
//
//  Author:     Suren Baghdasaryan
//
//  Description:    CSCPT_SeqBufDPIN96 class represents a buffer of sequencer instructions for one pattern.
//
//--------------------------------------------------------------

#include "CSCPT_SeqBufDPIN96.h"
#include "CSCPT_SeqBufInstructionDPIN96.h"
using namespace std;
using namespace csc;

CSCPT_SeqBufDPIN96::CSCPT_SeqBufDPIN96() : CSCPT_SeqBuf()
{
    m_pSeqBuf = 0;
}

CSCPT_SeqBufDPIN96::~CSCPT_SeqBufDPIN96()
{
    clear();
}

void CSCPT_SeqBufDPIN96::init(csc::VecMemAddr startAddr, csc::UINT32 instrCount)
{
    clear();
    setStartAddr(startAddr);
    m_pSeqBuf = new CSCPT_OmniSeqBuf();
    m_pSeqBuf->init(instrCount);
}

bool CSCPT_SeqBufDPIN96::setRawBuf(char* pBuf)
{
    if (m_pSeqBuf)
    {
        CSCPT_OmniSeqRecPtr ptr;
        m_pSeqBuf->setupPtr(0, ptr);
        UINT32** pPtr = ptr.getPtr();
        for (UINT32 uiRam = 0; uiRam < dpin96::MAX_OMNI_URAM_NUM; ++uiRam)
        {
            memcpy(pPtr[uiRam], pBuf, m_pSeqBuf->getSize() * sizeof(UINT32));
            pBuf += (m_pSeqBuf->getSize() * sizeof(UINT32));
        }
        return true;
    }
    return false;
}

void CSCPT_SeqBufDPIN96::clear()
{
    CSCPT_SeqBuf::clear();
    if (m_pSeqBuf)
    {
        delete m_pSeqBuf;
        m_pSeqBuf = 0;
    }
}

void CSCPT_SeqBufDPIN96::print(ostream& stream)
{
	CSCPT_SeqBuf::print(stream);
	m_pSeqBuf->print(stream);
}

UINT32 CSCPT_SeqBufDPIN96::getRecCountBeforeAddr(VecMemAddr addr)
{
    return m_pSeqBuf->getRecCountBeforeAddr(addr);
}

void CSCPT_SeqBufDPIN96::insertStop(VecMemAddr addr, VecMemAddr patStartAddr, 
                                    CycleCount patStartCycle, CSCAddrCycleConv* pConv)
{
	m_pSeqBuf->insertStop(addr, patStartAddr, patStartCycle, pConv);
}

bool CSCPT_SeqBufDPIN96::removeStop(VecMemAddr addr)
{
	return m_pSeqBuf->removeStop(addr);
}

void CSCPT_SeqBufDPIN96::insert(VecMemAddr addr, UINT32 count, VecMemAddr patStartAddr, 
                                CycleCount patStartCycle, CSCAddrCycleConv* pConv, 
                                vector<CSCPT_SeqBufInstruction*>& vecInstructions,
                                bool bRelocatable)
{
    clearVecInstr(vecInstructions);
    vecInstructions.reserve(count);

    vector<UINT32> vecRecs;
    m_pSeqBuf->insert(addr, count, patStartAddr, patStartCycle, pConv, vecRecs);
    if (bRelocatable && vecRecs.size() > 0)
    {
        m_mapRelocBlocks[(*(vecRecs.begin()))] = vecRecs.size();
    }
    for (vector<UINT32>::iterator iter = vecRecs.begin(); iter != vecRecs.end(); ++iter)
    {
        CSCPT_SeqBufInstructionDPIN96* pInstr = new CSCPT_SeqBufInstructionDPIN96();
        m_pSeqBuf->setupPtr(*iter, *(pInstr->getPtr(0)));
        vecInstructions.push_back(pInstr);
    }
}

CSCPT_SeqBufInstruction* CSCPT_SeqBufDPIN96::getAt(VecMemAddr addr)
{
	CSCPT_SeqBufInstructionDPIN96* pSeqInstr = new CSCPT_SeqBufInstructionDPIN96();
	m_pSeqBuf->getAt(addr, *(pSeqInstr->getPtr(0)));
	return pSeqInstr;
}

CSCPT_SeqBufInstruction* CSCPT_SeqBufDPIN96::getRecAt(UINT32 uiRec)
{
	CSCPT_SeqBufInstructionDPIN96* pSeqInstr = new CSCPT_SeqBufInstructionDPIN96();
	m_pSeqBuf->setupPtr(uiRec, *(pSeqInstr->getPtr(0)));
	return pSeqInstr;
}

void CSCPT_SeqBufDPIN96::generateImage(VecMemAddr startAddr, CSCPT_SeqBuf*& pImage, bool& bStops, VecMemAddr& stopAddr)
{
    CSCPT_SeqBufInstruction* pInstr;
    if (pImage == 0)
    {
        pImage = new CSCPT_SeqBufDPIN96();
        ((CSCPT_SeqBufDPIN96*)pImage)->init(startAddr, 0/*m_pSeqBuf->getSize()*/);
        pInstr = getAt(startAddr);
    }
    else
    {
        pInstr = getAt(getStartAddr());
    }
    UINT32 uiNewRecCount;
    pImage->aggregate(*pInstr, bStops, stopAddr, uiNewRecCount);
    delete pInstr;
}

void CSCPT_SeqBufDPIN96::aggregate(CSCPT_SeqBufInstruction& instr, bool& bStops, VecMemAddr& stopAddr, UINT32& uiNewRecCount)
{
    CSCPT_OmniSeqRecPtr* pPtr = instr.getPtr(0);
    //  find out if there is a stop in the buffer
    uiNewRecCount = 0;
    while (!bStops && uiNewRecCount < pPtr->getSize())
    {
        if (CSCPT_SeqBufInstructionDPIN96::get(*pPtr, uiNewRecCount, CSCPT_SeqBufInstruction::sfStopFlag) != 0)
        {
            bStops = true;
            stopAddr = CSCPT_SeqBufInstructionDPIN96::get(*pPtr, uiNewRecCount, CSCPT_SeqBufInstruction::sfVecMemAddr);
        }
        else
        {
            uiNewRecCount++;
        }
    }
    if (bStops)
    {
        uiNewRecCount++;
    }

    CSCPT_OmniSeqRecPtr oldPtr, newPtr;
    CSCPT_OmniSeqBuf* pNewSeqBuf = new CSCPT_OmniSeqBuf();
    pNewSeqBuf->init(m_pSeqBuf->getSize() + uiNewRecCount);

    m_pSeqBuf->setupPtr(0, oldPtr);
    pNewSeqBuf->setupPtr(0, newPtr);
    //  copy old data
    if (m_pSeqBuf->getSize() > 0)
    {
        for (UINT32 uiRam = 0; uiRam < dpin96::MAX_OMNI_URAM_NUM; ++uiRam)
        {
            memcpy(newPtr.getPtr()[uiRam], oldPtr.getPtr()[uiRam], m_pSeqBuf->getSize() * sizeof(UINT32));
        }
    }
    //  copy new data
    for (UINT32 uiRam = 0; uiRam < dpin96::MAX_OMNI_URAM_NUM; ++uiRam)
    {
        memcpy(newPtr.getPtr()[uiRam] + m_pSeqBuf->getSize(), pPtr->getPtr()[uiRam], uiNewRecCount * sizeof(UINT32));
    }
    //  exchange the buffers
    delete m_pSeqBuf;
    m_pSeqBuf = pNewSeqBuf;
}

UINT32 CSCPT_SeqBufDPIN96::getSize()
{
    if (m_pSeqBuf)
    {
        return m_pSeqBuf->getSize();
    }
    return 0;
}

void CSCPT_SeqBufDPIN96::getOmniID(vector<const CSCPT_OmniID*>& listOmniID)
{
    listOmniID.clear();
    listOmniID.push_back(0);
}

void CSCPT_SeqBufDPIN96::serialize(fbigstream& stream, bool bSave, void* pParam)
{
    if (bSave)
    {
        CSCPT_SeqBuf::serialize(stream, bSave, pParam);
        m_pSeqBuf->serialize(stream, bSave, pParam);
    }
    else
    {
        clear();
        CSCPT_SeqBuf::serialize(stream, bSave, pParam);
        m_pSeqBuf = new CSCPT_OmniSeqBuf();
        m_pSeqBuf->serialize(stream, bSave, pParam);
    }
}

void CSCPT_SeqBufDPIN96::marshal(DOMDocument* doc, DOMElement* parent, void* pParam)
{
    CSCPT_SeqBuf::marshal(doc, parent, pParam);
    m_pSeqBuf->marshal(doc, parent, pParam);
}

void CSCPT_SeqBufDPIN96::unmarshal(DOMElement* parent, float fileVer, void* pParam)
{
    clear();
    CSCPT_SeqBuf::unmarshal(parent, fileVer, pParam);
    m_pSeqBuf = new CSCPT_OmniSeqBuf();
    m_pSeqBuf->unmarshal(parent, fileVer, pParam);
}






