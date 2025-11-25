#ifndef CSCPT_SEQINSTRUCTIONAPGDPIN96_H_HEADER_INCLUDED
#define CSCPT_SEQINSTRUCTIONAPGDPIN96_H_HEADER_INCLUDED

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
//  $Workfile:   CSCPT_SeqBufInstructionAPGDPIN96.h $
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

#include "CSCPT_SeqBufInstruction.h"

//##Documentation
//## CSCPT_SeqBufInstructionAPGDPIN96 class represents one sequencer instruction in CSCPT_SeqBuf.
class CSCPT_SeqBufInstructionAPGDPIN96 : public CSCPT_SeqBufInstruction
{
public:
    //##Documentation
    //## Constructor.
	CSCPT_SeqBufInstructionAPGDPIN96();
    
    //##Documentation
    //## Destructor.
	virtual ~CSCPT_SeqBufInstructionAPGDPIN96();

    //##Documentation
    //## Creates pointer for specified Omni ID.
    void createPtr(const CSCPT_OmniID& omniID);

    //##Documentation
    //## Prints the contents of the object into a stream.
	virtual void print(std::ostream& stream);

    //##Documentation
    //## Sets a field in the sequencer instruction.
	virtual void set(csc::UINT32 uiRec, CSCPT_SeqField field, csc::UINT32 uiValue);

    //##Documentation
    //## Returns a field in the sequencer instruction.
	virtual csc::UINT32 get(const CSCPT_OmniID* pOmniID, csc::UINT32 uiRec, CSCPT_SeqField field);

    //##Documentation
    //## Returns pointer to a record in CSCPT_OmniSeqBuf.
	virtual CSCPT_OmniSeqRecPtr* getPtr(const CSCPT_OmniID* pOmniID);

    //##Documentation
    //## Sets LVM bit.
    virtual void setLVMBit(csc::UINT32 uiRec, csc::ResID resID, csc::Channel channel, bool bValue);

protected:
    //##Documentation
    //## Clear the content.
	void clear();

    //##Documentation
    //## Pointer to a records in CSCPT_OmniSeqBuf-ers.
	std::map<CSCPT_OmniID, CSCPT_OmniSeqRecPtr*, CSCPT_OmniID> m_mapOmniToPtr;
};

#endif /* CSCPT_SEQINSTRUCTIONAPGDPIN96_H_HEADER_INCLUDED */

