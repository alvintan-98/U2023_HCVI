#ifndef CSCPT_SEQINSTRUCTIONDPIN96_H_HEADER_INCLUDED
#define CSCPT_SEQINSTRUCTIONDPIN96_H_HEADER_INCLUDED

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
//  $Workfile:   CSCPT_SeqBufInstructionDPIN96.h $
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

#include "CSCPT_SeqBufInstruction.h"

//##Documentation
//## CSCPT_SeqBufInstructionDPIN96 class represents one sequencer instruction in CSCPT_SeqBuf.
class CSCPT_SeqBufInstructionDPIN96 : public CSCPT_SeqBufInstruction
{
public:
    //##Documentation
    //## Constructor.
	CSCPT_SeqBufInstructionDPIN96();

    //##Documentation
    //## Destructor.
	virtual ~CSCPT_SeqBufInstructionDPIN96();
    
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
    //## Sets a field in the sequencer instruction.
    static void set(CSCPT_OmniSeqRecPtr& ptr, csc::UINT32 uiRec, CSCPT_SeqField field, csc::UINT32 uiValue);

    //##Documentation
    //## Returns a field in the sequencer instruction.
	static csc::UINT32 get(CSCPT_OmniSeqRecPtr& ptr, csc::UINT32 uiRec, CSCPT_SeqField field);

    //##Documentation
    //## Returns pointer to a record in CSCPT_OmniSeqBuf.
	virtual CSCPT_OmniSeqRecPtr* getPtr(const CSCPT_OmniID* pOmniID)
        { return &m_ptr; }

    //##Documentation
    //## Sets LVM bit.
    virtual void setLVMBit(csc::UINT32 uiRec, csc::ResID resID, csc::Channel channel, bool bValue);

protected:
    //##Documentation
    //## Clear the content.
	void clear();

    //##Documentation
    //## Pointer to a record in CSCPT_OmniSeqBuf.
	CSCPT_OmniSeqRecPtr m_ptr;
};

#endif /* CSCPT_SEQINSTRUCTIONDPIN96_H_HEADER_INCLUDED */

