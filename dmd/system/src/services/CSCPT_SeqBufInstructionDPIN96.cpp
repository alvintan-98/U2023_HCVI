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
//  $Workfile:   CSCPT_SeqBufInstructionDPIN96.cpp $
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
//  Description:    CSCPT_SeqBufInstructionDPIN96 class represents one sequencer instruction in CSCPT_SeqBuf.
//
//--------------------------------------------------------------

#include "CSCPT_SeqBufInstructionDPIN96.h"
#include "CSCPT_SeqBufRec.h"
using namespace std;
using namespace csc;

CSCPT_SeqBufInstructionDPIN96::CSCPT_SeqBufInstructionDPIN96() : CSCPT_SeqBufInstruction()
{
}

CSCPT_SeqBufInstructionDPIN96::~CSCPT_SeqBufInstructionDPIN96()
{
    clear();
}

void CSCPT_SeqBufInstructionDPIN96::clear()
{
	m_ptr.clear();
}
    
void CSCPT_SeqBufInstructionDPIN96::print(ostream& stream)
{
	for (UINT32 uiRam = 0; uiRam < dpin96::MAX_OMNI_URAM_NUM; ++uiRam)
    {
    	stream << *(m_ptr.getPtr()[uiRam]) << " ";
    }
	stream << endl;
}

void CSCPT_SeqBufInstructionDPIN96::set(UINT32 uiRec, CSCPT_SeqField field, UINT32 uiValue)
{
	CSCPT_SeqBufInstructionDPIN96::set(m_ptr, uiRec, field, uiValue);
}

UINT32 CSCPT_SeqBufInstructionDPIN96::get(const CSCPT_OmniID* pOmniID, UINT32 uiRec, CSCPT_SeqField field)
{
	return CSCPT_SeqBufInstructionDPIN96::get(m_ptr, uiRec, field);
}

void CSCPT_SeqBufInstructionDPIN96::set(CSCPT_OmniSeqRecPtr& ptr, UINT32 uiRec, CSCPT_SeqField field, UINT32 uiValue)
{
    UINT32** p = ptr.getPtr();
    if (field >= sfWord0 && field <= sfWord13)
    {
        p[field - sfWord0][uiRec] = uiValue;
    }
    else
    {
        switch (field)
        {
        case (sfVecMemAddr):
            CSCPT_SeqBufRec::setAddr(p, uiRec, uiValue);
            break;
        case (sfCycleCount):
            CSCPT_SeqBufRec::setCycleCount(p, uiRec, uiValue);
            break;
        case (sfStopFlag):
            CSCPT_SeqBufRec::setStopBit(p, uiRec, (uiValue != 0));
            break;
        case (sfVecStart):
            CSCPT_SeqBufRec::setVecStart(p, uiRec, (uiValue != 0));
            break;
        case (sfFCAEnable):
            CSCPT_SeqBufRec::setFCAEnable(p, uiRec, (uiValue != 0));            
            break;
        default:
            break;
        }
    }
}

UINT32 CSCPT_SeqBufInstructionDPIN96::get(CSCPT_OmniSeqRecPtr& ptr, UINT32 uiRec, CSCPT_SeqField field)
{
    if (uiRec < ptr.getSize())
    {
        UINT32** p = ptr.getPtr();
        if (field >= sfWord0 && field <= sfWord13)
        {
            return p[field - sfWord0][uiRec];
        }
        else
        {
            switch (field)
            {
            case (sfVecMemAddr):
                return CSCPT_SeqBufRec::getAddr(p, uiRec);
            case (sfCycleCount):
                return CSCPT_SeqBufRec::getCycleCount(p, uiRec);
            case (sfStopFlag):
                if (CSCPT_SeqBufRec::getStopBit(p, uiRec))
                {
                    return 1;
                }
                return 0;
            case (sfVecStart):
                if (CSCPT_SeqBufRec::getVecStart(p, uiRec))
                {
                    return 1;
                }
                return 0;
            case (sfFCAEnable):
                if (CSCPT_SeqBufRec::getFCAEnable(p, uiRec))
                {
                    return 1;
                }
                return 0;
            default:
                break;
            }
        }
    }
    return 0;
}

void CSCPT_SeqBufInstructionDPIN96::setLVMBit(UINT32 uiRec, csc::ResID resID, Channel channel, bool bValue)
{
    if (uiRec < m_ptr.getSize())
    {
        UINT32** p = m_ptr.getPtr();
        CSCPT_SeqBufRec::setLVMBit(p, uiRec, channel, bValue);
    }
}








