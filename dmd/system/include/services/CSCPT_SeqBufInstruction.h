#ifndef CSCPT_SEQINSTRUCTION_H_HEADER_INCLUDED
#define CSCPT_SEQINSTRUCTION_H_HEADER_INCLUDED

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
//  $Workfile:   CSCPT_SeqBufInstruction.h $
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
//  Description:    CSCPT_SeqBufInstruction class represents one sequencer instruction in CSCPT_SeqBuf.
//
//--------------------------------------------------------------

#include <ostream>
#include "CSCBasicTypes.h"
#include "CSCPT_OmniID.h"
#include "CSCPT_OmniSeqBuf.h"

//##Documentation
//## CSCPT_SeqBufInstruction class represents one sequencer instruction in CSCPT_SeqBuf.
class CSCPT_SeqBufInstruction
{
public:
    //##Documentation
    //## Sequencer instruction fields.
    enum CSCPT_SeqField
    {
        sfWord0 = 0,
        sfWord1 = 1,
        sfWord2 = 2,
        sfWord3 = 3,
        sfWord4 = 4,
        sfWord5 = 5,
        sfWord6 = 6,
        sfWord7 = 7,
        sfWord8 = 8,
        sfWord9 = 9,
        sfWord10 = 10,
        sfWord11 = 11,
        sfWord12 = 12,
        sfWord13 = 13,

        sfVecMemAddr,
        sfCycleCount,
        sfStopFlag,
        sfVecStart,
        sfFCAEnable
    };

    //##Documentation
    //## Constructor.
    CSCPT_SeqBufInstruction() {}
    
    //##Documentation
    //## Destructor.
    virtual ~CSCPT_SeqBufInstruction() {}
    
    //##Documentation
    //## Prints the contents of the object into a stream.
    virtual void print(std::ostream& stream) = 0;

    //##Documentation
    //## Sets a field in the sequencer instruction.
    virtual void set(csc::UINT32 uiRec, CSCPT_SeqField field, csc::UINT32 uiValue) = 0;

    //##Documentation
    //## Returns a field in the sequencer instruction.
    virtual csc::UINT32 get(const CSCPT_OmniID* pOmniID, csc::UINT32 uiRec, CSCPT_SeqField field) = 0;

    //##Documentation
    //## Returns pointer to a record in CSCPT_OmniSeqBuf.
	virtual CSCPT_OmniSeqRecPtr* getPtr(const CSCPT_OmniID* pOmniID) = 0;

    //##Documentation
    //## Sets LVM bit.
    virtual void setLVMBit(csc::UINT32 uiRec, csc::ResID resID, csc::Channel channel, bool bValue) = 0;
};

#endif /* CSCPT_SEQINSTRUCTION_H_HEADER_INCLUDED */

