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
//  $Workfile:   CSCPT_SeqBufInstructionAPGDPIN96.cpp $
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
//  Description:    CSCPT_SeqBufInstructionAPGDPIN96 class represents one sequencer instruction in CSCPT_SeqBuf.
//
//--------------------------------------------------------------

#include "CSCPT_SeqBufInstructionAPGDPIN96.h"
#include "CSCPT_SeqBufInstructionDPIN96.h"
#include "CSCPT_SeqBufRec.h"
using namespace std;
using namespace csc;

CSCPT_SeqBufInstructionAPGDPIN96::CSCPT_SeqBufInstructionAPGDPIN96() : CSCPT_SeqBufInstruction()
{
}

CSCPT_SeqBufInstructionAPGDPIN96::~CSCPT_SeqBufInstructionAPGDPIN96()
{
    clear();
}

void CSCPT_SeqBufInstructionAPGDPIN96::clear()
{
	map<CSCPT_OmniID, CSCPT_OmniSeqRecPtr*, CSCPT_OmniID>::iterator iter;
	for (iter = m_mapOmniToPtr.begin(); iter != m_mapOmniToPtr.end(); ++iter)
    {
    	delete iter->second;
    }
	m_mapOmniToPtr.clear();
}

void CSCPT_SeqBufInstructionAPGDPIN96::createPtr(const CSCPT_OmniID& omniID)
{
    m_mapOmniToPtr[omniID] = new CSCPT_OmniSeqRecPtr();
}
    
void CSCPT_SeqBufInstructionAPGDPIN96::print(ostream& stream)
{
	map<CSCPT_OmniID, CSCPT_OmniSeqRecPtr*, CSCPT_OmniID>::iterator iter;
	for (iter = m_mapOmniToPtr.begin(); iter != m_mapOmniToPtr.end(); ++iter)
    {
    	stream << "Resource " << iter->first.getResID() << " OMNI " << iter->first.getOmni() << endl;
    	stream << "\t";
    	for (UINT32 uiRam = 0; uiRam < dpin96::MAX_OMNI_URAM_NUM; ++uiRam)
        {
        	stream << *(iter->second->getPtr()[uiRam]) << " ";
        }
    	stream << endl;
    }
	stream << endl;
}

void CSCPT_SeqBufInstructionAPGDPIN96::set(UINT32 uiRec, CSCPT_SeqField field, UINT32 uiValue)
{
	map<CSCPT_OmniID, CSCPT_OmniSeqRecPtr*, CSCPT_OmniID>::iterator iter;
	for (iter = m_mapOmniToPtr.begin(); iter != m_mapOmniToPtr.end(); ++iter)
    {
    	CSCPT_SeqBufInstructionDPIN96::set(*(iter->second), uiRec, field, uiValue);        
    }
}

UINT32 CSCPT_SeqBufInstructionAPGDPIN96::get(const CSCPT_OmniID* pOmniID, UINT32 uiRec, CSCPT_SeqField field)
{
	map<CSCPT_OmniID, CSCPT_OmniSeqRecPtr*, CSCPT_OmniID>::iterator iter = m_mapOmniToPtr.find(*pOmniID);
	if (iter != m_mapOmniToPtr.end())
    {
    	return CSCPT_SeqBufInstructionDPIN96::get(*(iter->second), uiRec, field);
    }
	return 0;
}

CSCPT_OmniSeqRecPtr* CSCPT_SeqBufInstructionAPGDPIN96::getPtr(const CSCPT_OmniID* pOmniID)
{
    if (pOmniID)
    {
	    map<CSCPT_OmniID, CSCPT_OmniSeqRecPtr*, CSCPT_OmniID>::iterator iter;
	    iter = m_mapOmniToPtr.find(*pOmniID);
	    if (iter != m_mapOmniToPtr.end())
        {
    	    return iter->second;
        }
    }
	return 0;
}

void CSCPT_SeqBufInstructionAPGDPIN96::setLVMBit(UINT32 uiRec, ResID resID, Channel channel, bool bValue)
{
    map<CSCPT_OmniID, CSCPT_OmniSeqRecPtr*, CSCPT_OmniID>::iterator iter;
    UINT32 uiOmni = (channel / 48);
    channel %= 48;
    for (iter = m_mapOmniToPtr.begin(); iter != m_mapOmniToPtr.end(); ++iter)
    {
        if (iter->first.getResID() == resID && iter->first.getOmni() == uiOmni)
        {
            CSCPT_SeqBufRec::setLVMBit(iter->second->getPtr(), uiRec, channel, bValue);
        }
    }
}


