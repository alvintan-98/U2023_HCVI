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
//  $Workfile:   CSCPT_SeqBufAPGDPIN96.cpp $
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
//  Description:    CSCPT_SeqBufAPGDPIN96 class represents a buffer of sequencer instructions for one pattern.
//
//--------------------------------------------------------------

#include "CSCPT_SeqBufAPGDPIN96.h"
#include "CSCPT_SeqBufInstructionAPGDPIN96.h"
#include "CSCPT_SeqBufInstructionDPIN96.h"
#include "CSCPT_SeqBufRec.h"
#include "serialization.h"
using namespace std;
using namespace csc;

CSCPT_SeqBufAPGDPIN96::CSCPT_SeqBufAPGDPIN96() : CSCPT_SeqBuf()
{
}

void CSCPT_SeqBufAPGDPIN96::init(csc::VecMemAddr startAddr, UINT32 instrCount, const vector<ResID>& arrResources)
{
    clear();
    setStartAddr(startAddr);
    CSCPT_OmniID omniId;
    vector<ResID>::const_iterator iter;
    for (iter = arrResources.begin(); iter != arrResources.end(); ++iter)
    {
        for (UINT32 uiOmni = 0; uiOmni < dpin96::OMNI_COUNT; ++uiOmni)
        {
            omniId.setResID(*iter);
            omniId.setOmni(uiOmni);
            m_mapOmniToBuf[omniId] = new CSCPT_OmniSeqBuf();
            m_mapOmniToBuf[omniId]->init(instrCount);
        }
    }
}

CSCPT_SeqBufAPGDPIN96::~CSCPT_SeqBufAPGDPIN96()
{
    clear();
}

void CSCPT_SeqBufAPGDPIN96::clear()
{
    CSCPT_SeqBuf::clear();
    map<CSCPT_OmniID, CSCPT_OmniSeqBuf*, CSCPT_OmniID>::iterator iter;
    for (iter = m_mapOmniToBuf.begin(); iter != m_mapOmniToBuf.end(); ++iter)
    {
        delete iter->second;
    }
    m_mapOmniToBuf.clear();
}

void CSCPT_SeqBufAPGDPIN96::print(ostream& stream)
{
    CSCPT_SeqBuf::print(stream);
    map<CSCPT_OmniID, CSCPT_OmniSeqBuf*, CSCPT_OmniID>::iterator iter;
    for (iter = m_mapOmniToBuf.begin(); iter != m_mapOmniToBuf.end(); ++iter)
    {
        stream << "Resource " << iter->first.getResID() << " OMNI " << iter->first.getOmni() << " :" << endl;
        iter->second->print(stream);
    }
}

UINT32 CSCPT_SeqBufAPGDPIN96::getRecCountBeforeAddr(VecMemAddr addr)
{
    if (m_mapOmniToBuf.size() > 0)
    {
        return m_mapOmniToBuf.begin()->second->getRecCountBeforeAddr(addr);
    }
    return 0;
}

void CSCPT_SeqBufAPGDPIN96::insertStop(VecMemAddr addr, VecMemAddr patStartAddr, 
                                       CycleCount patStartCycle, CSCAddrCycleConv* pConv)
{
    map<CSCPT_OmniID, CSCPT_OmniSeqBuf*, CSCPT_OmniID>::iterator iter;
    for (iter = m_mapOmniToBuf.begin(); iter != m_mapOmniToBuf.end(); ++iter)
    {
        iter->second->insertStop(addr, patStartAddr, patStartCycle, pConv);
    }
}

bool CSCPT_SeqBufAPGDPIN96::removeStop(VecMemAddr addr)
{
    map<CSCPT_OmniID, CSCPT_OmniSeqBuf*, CSCPT_OmniID>::iterator iter;
    for (iter = m_mapOmniToBuf.begin(); iter != m_mapOmniToBuf.end(); ++iter)
    {
        if (!iter->second->removeStop(addr))
        {
            return false;
        }
    }
    return true;
}

void CSCPT_SeqBufAPGDPIN96::insert(VecMemAddr addr, UINT32 count, VecMemAddr patStartAddr, 
                                   CycleCount patStartCycle, CSCAddrCycleConv* pConv, 
                                   vector<CSCPT_SeqBufInstruction*>& vecInstructions,
                                   bool bRelocatable)
{
    clearVecInstr(vecInstructions);
    vecInstructions.reserve(count);

    vector<CSCPT_SeqBufInstructionAPGDPIN96*> newInstructions;
    vector<UINT32> vecRecs;
    map<CSCPT_OmniID, CSCPT_OmniSeqBuf*, CSCPT_OmniID>::iterator iter;
    for (iter = m_mapOmniToBuf.begin(); iter != m_mapOmniToBuf.end(); ++iter)
    {
        iter->second->insert(addr, count, patStartAddr, patStartCycle, pConv, vecRecs);
        if (iter == m_mapOmniToBuf.begin())
        {
            if (bRelocatable && vecRecs.size() > 0)
            {
                m_mapRelocBlocks[(*(vecRecs.begin()))] = vecRecs.size();
            }
            for (vector<UINT32>::iterator iterRec = vecRecs.begin(); iterRec != vecRecs.end(); ++iterRec)
            {
                CSCPT_SeqBufInstructionAPGDPIN96* pInstr = new CSCPT_SeqBufInstructionAPGDPIN96();
                newInstructions.push_back(pInstr);
                vecInstructions.push_back(pInstr);
            }
        }
        vector<CSCPT_SeqBufInstructionAPGDPIN96*>::iterator iterSeqInstr = newInstructions.begin();
        for (vector<UINT32>::iterator iterRec = vecRecs.begin(); iterRec != vecRecs.end(); ++iterRec, ++iterSeqInstr)
        {
            CSCPT_SeqBufInstructionAPGDPIN96* pInstr = *iterSeqInstr;
            pInstr->createPtr(iter->first);
            iter->second->setupPtr(*iterRec, *(pInstr->getPtr(&(iter->first))));
        }
        vecRecs.clear();
    }
}

CSCPT_SeqBufInstruction* CSCPT_SeqBufAPGDPIN96::getAt(VecMemAddr addr)
{
    CSCPT_SeqBufInstructionAPGDPIN96* pSeqInstr = new CSCPT_SeqBufInstructionAPGDPIN96();
    map<CSCPT_OmniID, CSCPT_OmniSeqBuf*, CSCPT_OmniID>::iterator iter;
    for (iter = m_mapOmniToBuf.begin(); iter != m_mapOmniToBuf.end(); ++iter)
    {
        pSeqInstr->createPtr(iter->first);
        iter->second->getAt(addr, *(pSeqInstr->getPtr(&(iter->first))));
    }
    return pSeqInstr;
}

CSCPT_SeqBufInstruction* CSCPT_SeqBufAPGDPIN96::getRecAt(UINT32 uiRec)
{
    CSCPT_SeqBufInstructionAPGDPIN96* pSeqInstr = new CSCPT_SeqBufInstructionAPGDPIN96();
    map<CSCPT_OmniID, CSCPT_OmniSeqBuf*, CSCPT_OmniID>::iterator iter;
    for (iter = m_mapOmniToBuf.begin(); iter != m_mapOmniToBuf.end(); ++iter)
    {
        pSeqInstr->createPtr(iter->first);
        iter->second->setupPtr(uiRec, *(pSeqInstr->getPtr(&(iter->first))));
    }
    return pSeqInstr;
}

void CSCPT_SeqBufAPGDPIN96::generateImage(VecMemAddr startAddr, CSCPT_SeqBuf*& pImage, bool& bStops, VecMemAddr& stopAddr)
{
    if (m_mapOmniToBuf.size() > 0)
    {
        CSCPT_SeqBufInstruction* pInstr;
        vector<ResID> arrRes;
        if (pImage == 0 || !pImage->isMultiple())
        {
            arrRes.reserve(m_mapOmniToBuf.size() / 2);
            map<CSCPT_OmniID, CSCPT_OmniSeqBuf*, CSCPT_OmniID>::iterator iter;
            for (iter = m_mapOmniToBuf.begin(); iter != m_mapOmniToBuf.end(); ++iter)
            {
                arrRes.push_back(iter->first.getResID());
                ++iter;
            }
        }
        UINT32 uiFirstRec;
        if (pImage == 0)
        {
            pImage = new CSCPT_SeqBufAPGDPIN96();
            ((CSCPT_SeqBufAPGDPIN96*)pImage)->init(startAddr, 0/*m_mapOmniToBuf.begin()->second->getSize()*/, arrRes);
            uiFirstRec = m_mapOmniToBuf.begin()->second->getRecAt(startAddr);
        }
        else
        {
            uiFirstRec = 0/*m_mapOmniToBuf.begin()->second->getRecAt(getStartAddr())*/;
            if (!pImage->isMultiple())
            {
                arrRes.reserve(m_mapOmniToBuf.size() / 2);
                map<CSCPT_OmniID, CSCPT_OmniSeqBuf*, CSCPT_OmniID>::iterator iter;
                for (iter = m_mapOmniToBuf.begin(); iter != m_mapOmniToBuf.end(); ++iter)
                {
                    arrRes.push_back(iter->first.getResID());
                    ++iter;
                }
                CSCPT_SeqBufAPGDPIN96* pNewImage = new CSCPT_SeqBufAPGDPIN96();
                ((CSCPT_SeqBufAPGDPIN96*)pNewImage)->init(startAddr, 0/*m_mapOmniToBuf.begin()->second->getSize()*/, arrRes);
                CSCPT_SeqBufInstruction* pOldInstr;
                pOldInstr = pImage->getAt(startAddr);
                UINT32 uiNewRecCount;
                pNewImage->aggregate(*pOldInstr, bStops, stopAddr, uiNewRecCount);
                delete pOldInstr;
                delete pImage;
                pImage = pNewImage;
            }
        }
        pInstr = getRecAt(uiFirstRec);
        UINT32 uiOldSize = pImage->getSize();
        UINT32 uiNewRecCount;
        pImage->aggregate(*pInstr, bStops, stopAddr, uiNewRecCount);
//cout << "Relocating " << m_mapRelocBlocks.size() << " elements..." << endl;
        ((CSCPT_SeqBufAPGDPIN96*)pImage)->relocate(m_mapRelocBlocks, uiNewRecCount, uiFirstRec, uiOldSize);
        delete pInstr;
    }
}

void CSCPT_SeqBufAPGDPIN96::aggregate(CSCPT_SeqBufInstruction& instr, bool& bStops, VecMemAddr& stopAddr, UINT32& uiNewRecCount)
{
    CSCPT_OmniSeqRecPtr oldPtr, newPtr;
    map<CSCPT_OmniID, CSCPT_OmniSeqBuf*, CSCPT_OmniID>::iterator iter;
    uiNewRecCount = 0;
    for (iter = m_mapOmniToBuf.begin(); iter != m_mapOmniToBuf.end(); ++iter)
    {
        CSCPT_OmniSeqRecPtr* pPtr = instr.getPtr(&(iter->first));
        if (iter == m_mapOmniToBuf.begin())
        {
            //  find out if there is a stop in the buffer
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
        }
        CSCPT_OmniSeqBuf* pOldSeqBuf = iter->second;
        CSCPT_OmniSeqBuf* pNewSeqBuf = new CSCPT_OmniSeqBuf();
        pNewSeqBuf->init(pOldSeqBuf->getSize() + uiNewRecCount);
        pOldSeqBuf->setupPtr(0, oldPtr);
        pNewSeqBuf->setupPtr(0, newPtr);

        //  copy old data
        for (UINT32 uiRam = 0; uiRam < dpin96::MAX_OMNI_URAM_NUM; ++uiRam)
        {
            memcpy(newPtr.getPtr()[uiRam], oldPtr.getPtr()[uiRam], pOldSeqBuf->getSize() * sizeof(UINT32));
        }
        //  copy new data
        for (UINT32 uiRam = 0; uiRam < dpin96::MAX_OMNI_URAM_NUM; ++uiRam)
        {
            memcpy(newPtr.getPtr()[uiRam] + pOldSeqBuf->getSize(), pPtr->getPtr()[uiRam], uiNewRecCount * sizeof(UINT32));
        }
        //  exchange the buffers
        delete pOldSeqBuf;
        iter->second = pNewSeqBuf;
    }
}

void CSCPT_SeqBufAPGDPIN96::relocate(const map<UINT32, UINT32>& relocBlocks, UINT32 uiCount, UINT32 uiFirstRec, UINT32 uiPatOffs)
{
    CSCPT_OmniSeqRecPtr ptr;
    map<CSCPT_OmniID, CSCPT_OmniSeqBuf*, CSCPT_OmniID>::iterator iter;
    for (iter = m_mapOmniToBuf.begin(); iter != m_mapOmniToBuf.end(); ++iter)
    {
        iter->second->setupPtr(0, ptr);
        //  relocate URAM relocatable records by m_pSeqBuf->getSize()
        map<UINT32, UINT32>::const_iterator iterReloc = relocBlocks.begin();
        while (iterReloc != relocBlocks.end() && iterReloc->first < uiFirstRec + uiCount)
        {
            if (iterReloc->first > uiFirstRec)
            {
                UINT32 uiStartRec = (iterReloc->first - uiFirstRec) + uiPatOffs;
                for (UINT32 uiRelocRec = 0; uiRelocRec < iterReloc->second; ++uiRelocRec)
                {
                    UINT32 uiBranchAddr = CSCPT_SeqBufRec::getBranchAddr(ptr.getPtr(), uiStartRec + uiRelocRec);
                    if (uiBranchAddr >= uiFirstRec)
                    {
                        CSCPT_SeqBufRec::setBranchAddr(ptr.getPtr(), uiStartRec + uiRelocRec, (uiBranchAddr - uiFirstRec) + uiPatOffs);
//cout << "Record# " << uiStartRec + uiRelocRec << ": " << uiBranchAddr << "->" 
//     << (uiBranchAddr - uiFirstRec) + uiPatOffs
//     << " (" << uiStartRec << "," << uiRelocRec << "," << uiFirstRec << "," << uiPatOffs << ")" << endl;
                    }

                }
            }
            ++iterReloc;
        }
    }
}

UINT32 CSCPT_SeqBufAPGDPIN96::getSize()
{
    if (m_mapOmniToBuf.size() > 0)
    {
        return m_mapOmniToBuf.begin()->second->getSize();
    }
    return 0;
}

void CSCPT_SeqBufAPGDPIN96::getOmniID(vector<const CSCPT_OmniID*>& listOmniID)
{
    listOmniID.clear();
    map<CSCPT_OmniID, CSCPT_OmniSeqBuf*, CSCPT_OmniID>::iterator iter;
    for (iter = m_mapOmniToBuf.begin(); iter != m_mapOmniToBuf.end(); ++iter)
    {
        listOmniID.push_back(&iter->first);
    }
}

void CSCPT_SeqBufAPGDPIN96::serialize(fbigstream& stream, bool bSave, void* pParam)
{
    if (bSave)
    {
        CSCPT_SeqBuf::serialize(stream, bSave, pParam);
        mapIO<CSCPT_OmniID, CSCPT_OmniSeqBuf, CSCPT_OmniID>::writeObjToRef(stream, m_mapOmniToBuf, 0, 0);
    }
    else
    {
        clear();
        CSCPT_SeqBuf::serialize(stream, bSave, pParam);
        mapIO<CSCPT_OmniID, CSCPT_OmniSeqBuf, CSCPT_OmniID>::readObjToRef(stream, m_mapOmniToBuf, 0, 0);
    }
}

void CSCPT_SeqBufAPGDPIN96::marshal(DOMDocument* doc, DOMElement* parent, void* pParam)
{
    CSCPT_SeqBuf::marshal(doc, parent, pParam);
    mapXmlIO<CSCPT_OmniID, CSCPT_OmniSeqBuf, CSCPT_OmniID>::writeObjToRef(doc, parent, "mapOmniToBuf", m_mapOmniToBuf, 0, 0);
}

void CSCPT_SeqBufAPGDPIN96::unmarshal(DOMElement* parent, float fileVer, void* pParam)
{
    clear();
    CSCPT_SeqBuf::unmarshal(parent, fileVer, pParam);
    mapXmlIO<CSCPT_OmniID, CSCPT_OmniSeqBuf, CSCPT_OmniID>::readObjToRef(parent, "mapOmniToBuf", m_mapOmniToBuf, fileVer, 0, 0);
}




