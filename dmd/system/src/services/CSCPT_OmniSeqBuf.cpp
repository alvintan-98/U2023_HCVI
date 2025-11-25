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
//  $Workfile:   CSCPT_OmniSeqBuf.cpp $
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
//  Description:    CSCPT_OmniSeqBuf class represents a buffer of sequencer instructions for one OMNI.
//
//--------------------------------------------------------------

#include "CSCPT_OmniSeqBuf.h"
#include "CSCPT_SeqBufRec.h"
#include "serialization.h"
using namespace std;
using namespace csc;

CSCPT_OmniSeqBuf::CSCPT_OmniSeqBuf()
{
    m_uiSize = 0;
    for (UINT32 uiRam = 0; uiRam < dpin96::MAX_OMNI_URAM_NUM; ++uiRam)
    {
        m_bufRam[uiRam] = 0;
    }
}

CSCPT_OmniSeqBuf::~CSCPT_OmniSeqBuf()
{
    clear();
}

void CSCPT_OmniSeqBuf::clear()
{
    for (UINT32 uiRam = 0; uiRam < dpin96::MAX_OMNI_URAM_NUM; ++uiRam)
    {
        if (m_bufRam[uiRam])
        {
            delete[] m_bufRam[uiRam];
            m_bufRam[uiRam] = 0;
        }
    }
}

void CSCPT_OmniSeqBuf::init(UINT32 size)
{
    clear();
    m_uiSize = size;
    if (m_uiSize > 0)
    {
        for (UINT32 uiRam = 0; uiRam < dpin96::MAX_OMNI_URAM_NUM; ++uiRam)
        {
            m_bufRam[uiRam] = new UINT32[size];
            memset(m_bufRam[uiRam], 0, size * sizeof(UINT32));
        }
    }
}

void CSCPT_OmniSeqBuf::print(ostream& stream)
{
    for (UINT32 uiPos = 0; uiPos < m_uiSize; ++uiPos)
    {
        for (UINT32 uiRam = 0; uiRam < dpin96::MAX_OMNI_URAM_NUM; ++uiRam)
        {
            stream << m_bufRam[uiRam][uiPos] << " ";
        }
        stream << endl;
    }
}

void CSCPT_OmniSeqBuf::insertStop(VecMemAddr addr, VecMemAddr patStartAddr, 
                                  csc::CycleCount patStartCycle, CSCAddrCycleConv* pConv)
{
    UINT32* pBuf;
    UINT32 uiRec = getRecAt(addr);
    CycleCount cycCount = CSCPT_SeqBufRec::getCycleCount(m_bufRam, uiRec);
    if (addr == CSCPT_SeqBufRec::getAddr(m_bufRam, uiRec))
    {
        //    address at the beginning of the record
        if (cycCount == 1)
        {
            CSCPT_SeqBufRec::setStopBit(m_bufRam, uiRec, true);
        }
        else
        {
            for (UINT32 uiRam = 0; uiRam < dpin96::MAX_OMNI_URAM_NUM; ++uiRam)
            {
                pBuf = new UINT32[m_uiSize + 1];
                memcpy(pBuf, m_bufRam[uiRam], (uiRec + 1) * sizeof(UINT32));
                pBuf[uiRec + 1] = m_bufRam[uiRam][uiRec];
                memcpy(pBuf + (uiRec + 2), m_bufRam[uiRam] + (uiRec + 1), (m_uiSize - (uiRec + 1)) * sizeof(UINT32));
                delete[] m_bufRam[uiRam];
                m_bufRam[uiRam] = pBuf;
            }
            //    modify previous record
            CSCPT_SeqBufRec::setCycleCount(m_bufRam, uiRec, 1);
            CSCPT_SeqBufRec::setStopBit(m_bufRam, uiRec, true);
            //    modify stop record
            CSCPT_SeqBufRec::setAddr(m_bufRam, uiRec + 1, addr + 1);
            CSCPT_SeqBufRec::setCycleCount(m_bufRam, uiRec + 1, cycCount - 1);
            m_uiSize++;
        }
    }
    else
    {
        //    address in the middle or in the end of the block
        CycleCount addrCycle;
        pConv->getFirstCycleCount(patStartCycle, addr - patStartAddr, addrCycle);
        CycleCount blockCycleCount = CSCPT_SeqBufRec::getCycleCount(m_bufRam, uiRec);
        CycleCount blockStartCycle;
        pConv->getFirstCycleCount(patStartCycle, CSCPT_SeqBufRec::getAddr(m_bufRam, uiRec) - patStartAddr, blockStartCycle);

        if (blockStartCycle + blockCycleCount == addrCycle + 1)
        {
            //    stop inserted at the end
            for (UINT32 uiRam = 0; uiRam < dpin96::MAX_OMNI_URAM_NUM; ++uiRam)
            {
                pBuf = new UINT32[m_uiSize + 1];
                memcpy(pBuf, m_bufRam[uiRam], (uiRec + 1) * sizeof(UINT32));
                pBuf[uiRec + 1] = m_bufRam[uiRam][uiRec];
                memcpy(pBuf + (uiRec + 2), m_bufRam[uiRam] + (uiRec + 1), (m_uiSize - (uiRec + 1)) * sizeof(UINT32));
                delete[] m_bufRam[uiRam];
                m_bufRam[uiRam] = pBuf;
            }
            //    modify previous record
            CSCPT_SeqBufRec::setCycleCount(m_bufRam, uiRec, blockCycleCount - 1);
            //    modify stop record
            CSCPT_SeqBufRec::setAddr(m_bufRam, uiRec + 1, addr);
            CSCPT_SeqBufRec::setCycleCount(m_bufRam, uiRec + 1, 1);
            CSCPT_SeqBufRec::setStopBit(m_bufRam, uiRec + 1, true);
            m_uiSize++;
        }
        else
        {
            //    stop inserted in the middle
            for (UINT32 uiRam = 0; uiRam < dpin96::MAX_OMNI_URAM_NUM; ++uiRam)
            {
                pBuf = new UINT32[m_uiSize + 2];
                memcpy(pBuf, m_bufRam[uiRam], (uiRec + 1) * sizeof(UINT32));
                pBuf[uiRec + 1] = m_bufRam[uiRam][uiRec];
                pBuf[uiRec + 2] = m_bufRam[uiRam][uiRec];
                memcpy(pBuf + (uiRec + 3), m_bufRam[uiRam] + (uiRec + 1), (m_uiSize - (uiRec + 1)) * sizeof(UINT32));
                delete[] m_bufRam[uiRam];
                m_bufRam[uiRam] = pBuf;
            }
            //    modify previous record
            CSCPT_SeqBufRec::setCycleCount(m_bufRam, uiRec, addrCycle - blockStartCycle);
            //    modify stop record
            CSCPT_SeqBufRec::setAddr(m_bufRam, uiRec + 1, addr);
            CSCPT_SeqBufRec::setCycleCount(m_bufRam, uiRec + 1, 1);
            CSCPT_SeqBufRec::setStopBit(m_bufRam, uiRec + 1, true);
            //    modify next record
            CSCPT_SeqBufRec::setAddr(m_bufRam, uiRec + 2, addr + 1);
            CSCPT_SeqBufRec::setCycleCount(m_bufRam, uiRec + 2, blockCycleCount - (addrCycle - blockStartCycle) - 1);
            m_uiSize += 2;
        }
    }
}

bool CSCPT_OmniSeqBuf::removeStop(VecMemAddr addr)
{
    UINT32 uiRec = getRecAt(addr);
    if (addr == CSCPT_SeqBufRec::getAddr(m_bufRam, uiRec) && CSCPT_SeqBufRec::getCycleCount(m_bufRam, uiRec) == 1)
    {
        CSCPT_SeqBufRec::setStopBit(m_bufRam, uiRec, false);
        return true;
    }
    return false;
}

UINT32 CSCPT_OmniSeqBuf::getRecCountBeforeAddr(VecMemAddr addr)
{
    UINT32 uiRec = getRecAt(addr);
    if (addr != CSCPT_SeqBufRec::getAddr(m_bufRam, uiRec))
    {
        return uiRec + 1;
    }
    return uiRec;
}

void CSCPT_OmniSeqBuf::insert(VecMemAddr addr, UINT32 count, VecMemAddr patStartAddr, CycleCount patStartCycle, 
                              CSCAddrCycleConv* pConv, vector<UINT32>& vecRecs)
{
    UINT32 uiNewRec;
    UINT32* pBuf;
    vecRecs.reserve(count);

    UINT32 uiRec = getRecAt(addr);
//cout << "count = " << count << ", addr = " << addr << ", rec = " << uiRec << endl;
    if (addr <= CSCPT_SeqBufRec::getAddr(m_bufRam, uiRec))
    {
        //  inserting instructions at the beginning
        for (UINT32 uiRam = 0; uiRam < dpin96::MAX_OMNI_URAM_NUM; ++uiRam)
        {
            pBuf = new UINT32[m_uiSize + count];
            memcpy(pBuf, m_bufRam[uiRam], uiRec * sizeof(UINT32));
            for (uiNewRec = 0; uiNewRec < count; ++uiNewRec)
            {
                pBuf[uiRec + uiNewRec] = 0;
                if (uiRam == 0)
                {
                    vecRecs.push_back(uiRec + uiNewRec);
                }
            }
            memcpy(pBuf + (uiRec + uiNewRec), m_bufRam[uiRam] + uiRec, (m_uiSize - uiRec) * sizeof(UINT32));
            delete[] m_bufRam[uiRam];
            m_bufRam[uiRam] = pBuf;
        }
    }
    else
    {
        //  address in the middle or in the end of the block
        //CycleCount cycCount = CSCPT_SeqBufRec::getCycleCount(m_bufRam, uiRec);
        CycleCount addrCycle;
        pConv->getFirstCycleCount(patStartCycle, addr - patStartAddr, addrCycle);
        CycleCount recCycleCount = CSCPT_SeqBufRec::getCycleCount(m_bufRam, uiRec);
        CycleCount recStartCycle;
        pConv->getFirstCycleCount(patStartCycle, CSCPT_SeqBufRec::getAddr(m_bufRam, uiRec) - patStartAddr, recStartCycle);
        if (recStartCycle + recCycleCount == addrCycle)
        {
            //  address inserted at the end of the block
            for (UINT32 uiRam = 0; uiRam < dpin96::MAX_OMNI_URAM_NUM; ++uiRam)
            {
                pBuf = new UINT32[m_uiSize + count];
                memcpy(pBuf, m_bufRam[uiRam], (uiRec + 1) * sizeof(UINT32));
                for (uiNewRec = 0; uiNewRec < count; ++uiNewRec)
                {
                    pBuf[uiRec + 1 + uiNewRec] = 0;
                    if (uiRam == 0)
                    {
                        vecRecs.push_back(uiRec + 1 + uiNewRec);
                    }
                }
                memcpy(pBuf + (uiRec + 1 + uiNewRec), m_bufRam[uiRam] + (uiRec + 1), (m_uiSize - (uiRec + 1)) * sizeof(UINT32));
                delete[] m_bufRam[uiRam];
                m_bufRam[uiRam] = pBuf;
            }
        }
        else
        {
            vector<UINT32> listIteration;
            //  address in the middle of the block
            for (UINT32 uiRam = 0; uiRam < dpin96::MAX_OMNI_URAM_NUM; ++uiRam)
            {
                pBuf = new UINT32[m_uiSize + count + 1];
                memcpy(pBuf, m_bufRam[uiRam], (uiRec + 1) * sizeof(UINT32));
                for (uiNewRec = 0; uiNewRec < count; ++uiNewRec)
                {
                    pBuf[uiRec + 1 + uiNewRec] = 0;
                    if (uiRam == 0)
                    {
                        vecRecs.push_back(uiRec + 1 + uiNewRec);
                    }
                }
                *(pBuf + (uiRec + 1 + uiNewRec)) = *(m_bufRam[uiRam] + uiRec);
                memcpy(pBuf + (uiRec + 2 + uiNewRec), m_bufRam[uiRam] + (uiRec + 1), (m_uiSize - (uiRec + 1)) * sizeof(UINT32));
                delete[] m_bufRam[uiRam];
                m_bufRam[uiRam] = pBuf;
            }
            //  update cycle count and address of the split instruction that was split
            CSCPT_SeqBufRec::setCycleCount(m_bufRam, uiRec, addrCycle - recStartCycle/*patStartCycle*/);
            //CSCPT_SeqBufRec::setAddr(m_bufRam, uiRec + count + 1, 
            //    CSCPT_SeqBufRec::getAddr(m_bufRam, uiRec) + (addrCycle - recStartCycle));
            CSCPT_SeqBufRec::setAddr(m_bufRam, uiRec + count + 1, 
                  CSCPT_SeqBufRec::getAddr(m_bufRam, uiRec) + pConv->getVMemAddr((addrCycle - recStartCycle)
                  + 1/*because cycle count is 1-based*/, listIteration));
            CSCPT_SeqBufRec::setCycleCount(m_bufRam, uiRec + count + 1, recCycleCount - (addrCycle - recStartCycle/*patStartCycle*/));
            m_uiSize++;
        }
    }
    m_uiSize += count;
}

void CSCPT_OmniSeqBuf::getAt(VecMemAddr addr, CSCPT_OmniSeqRecPtr& ptr)
{
    UINT32 uiRec = getRecAt(addr);
    setupPtr(uiRec, ptr);
}

void CSCPT_OmniSeqBuf::setupPtr(UINT32 uiRec, CSCPT_OmniSeqRecPtr& ptr)
{
    for (UINT32 uiRam = 0; uiRam < dpin96::MAX_OMNI_URAM_NUM; ++uiRam)
    {
        ptr.getPtr()[uiRam] = m_bufRam[uiRam] + uiRec;
    }
    ptr.setSize(m_uiSize - uiRec);
}

UINT32 CSCPT_OmniSeqBuf::getRecAt(VecMemAddr addr)
{
    UINT32 uiRec = 0;
    UINT32 uiSkipped = 0;
    bool bFound = false;
    while (!bFound && uiRec < m_uiSize)
    {
        if (CSCPT_SeqBufRec::getLVMEnable(m_bufRam, uiRec))
        {
            VecMemAddr recAddr = CSCPT_SeqBufRec::getAddr(m_bufRam, uiRec);
            if (addr > recAddr)
            {
                ++uiRec;
                uiSkipped = 0;
            }
            else
            if (addr < recAddr)
            {
                if (uiRec > 0)
                {
                    uiRec -= (1 + uiSkipped);
                }
                bFound = true;
            }
            else
            if (addr == recAddr)
            {
                bFound = true;
            }
        }
        else
        {
            ++uiSkipped;
            ++uiRec;
        }
    }
    if (!bFound)
    {
        --uiRec;
    }
    return uiRec;
}

void CSCPT_OmniSeqBuf::serialize(fbigstream& stream, bool bSave, void* pParam)
{
    if (bSave)
    {
        writeStream(stream, m_uiSize);
        for (UINT32 uiRam = 0; uiRam < dpin96::MAX_OMNI_URAM_NUM; ++uiRam)
        {
            writeStream(stream, (char*)m_bufRam[uiRam], m_uiSize * sizeof(UINT32));
        }
    }
    else
    {
        clear();
        UINT32 uiSize;
        readStream(stream, uiSize);
        init(uiSize); //  calls clear()
        for (UINT32 uiRam = 0; uiRam < dpin96::MAX_OMNI_URAM_NUM; ++uiRam)
        {
            readStream(stream, (char*)m_bufRam[uiRam], m_uiSize * sizeof(UINT32));
        }
    }
}

void CSCPT_OmniSeqBuf::marshal(DOMDocument* doc, DOMElement* parent, void* pParam)
{
    XMLSerializer::setAttr(parent, "size", m_uiSize);
    char buf[32];
    for (UINT32 uiRam = 0; uiRam < dpin96::MAX_OMNI_URAM_NUM; ++uiRam)
    {
        sprintf(buf, "ram%u", uiRam);
        arrayXmlIO<UINT32>::writeValue(doc, parent, buf, m_bufRam[uiRam], m_uiSize);
    }
}

void CSCPT_OmniSeqBuf::unmarshal(DOMElement* parent, float fileVer, void* pParam)
{
    clear();
    UINT32 uiSize;
    XMLSerializer::getAttr(parent, "size", uiSize);
    init(uiSize); //  calls clear()
    char buf[32];
    for (UINT32 uiRam = 0; uiRam < dpin96::MAX_OMNI_URAM_NUM; ++uiRam)
    {
        sprintf(buf, "ram%u", uiRam);
        arrayXmlIO<UINT32>::readValue(parent, buf, m_bufRam[uiRam]);
    }
}


