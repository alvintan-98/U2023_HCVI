#ifndef CSCPT_SEQBUFAPGDPIN96_H_HEADER_INCLUDED
#define CSCPT_SEQBUFAPGDPIN96_H_HEADER_INCLUDED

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
//  $Workfile:   CSCPT_SeqBufAPGDPIN96.h $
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

#include "CSCPT_SeqBuf.h"
#include <vector>

//##Documentation
//## CSCPT_SeqBufAPGDPIN96 class represents a buffer of sequencer instructions for one pattern.
class CSCPT_SeqBufAPGDPIN96 : public CSCPT_SeqBuf
{
public:
    //##Documentation
    //## Constructor.
    CSCPT_SeqBufAPGDPIN96();

    //##Documentation
    //## Destructor.
	virtual ~CSCPT_SeqBufAPGDPIN96();

    //##Documentation
    //## Initializes the object.
    void init(csc::VecMemAddr startAddr, csc::UINT32 instrCount, const std::vector<csc::ResID>& arrResources);

    //##Documentation
    //## Prints the contents of the object into a stream.
	virtual void print(std::ostream& stream);

    //##Documentation
    //## Returns number of instructions before specified address.
    virtual csc::UINT32 getRecCountBeforeAddr(csc::VecMemAddr addr);

    //##Documentation
    //## Inserts sequencer instruction at address.
	virtual void insertStop(csc::VecMemAddr addr, csc::VecMemAddr patStartAddr, 
        csc::CycleCount patStartCycle, CSCAddrCycleConv* pConv);

    //##Documentation
    //## Removes sequencer instruction at address. Returns true if
    //## Sequencer instruction at specified address exists.
	virtual bool removeStop(csc::VecMemAddr addr);

    //##Documentation
    //## Inserts sequencer instructions at address.
    virtual void insert(csc::VecMemAddr addr, csc::UINT32 count, csc::VecMemAddr patStartAddr, 
        csc::CycleCount patStartCycle, CSCAddrCycleConv* pConv, 
        std::vector<CSCPT_SeqBufInstruction*>& vecInstructions,
        bool bRelocatable);

    //##Documentation
    //## Returns sequencer instruction at address.
	virtual CSCPT_SeqBufInstruction* getAt(csc::VecMemAddr addr);

    //##Documentation
    //## Returns sequencer instruction at specified position.
    virtual CSCPT_SeqBufInstruction* getRecAt(csc::UINT32 uiRec);

    //##Documentation
    //## Generates sequencer buffer loadable image.
    virtual void generateImage(csc::VecMemAddr startAddr, CSCPT_SeqBuf*& pImage, bool& bStops, csc::VecMemAddr& stopAddr);

    //##Documentation
    //## Returns wheather the object contains multiple buffers.
	virtual bool isMultiple()
        { return true; }

    //##Documentation
    //## Returns sequencer buffer type.
    virtual CSCPT_SeqBufType getType()
        { return btApgDpin96; }

    //##Documentation
    //## Aggregates data from pointer.
    virtual void aggregate(CSCPT_SeqBufInstruction& instr, bool& bStops, 
        csc::VecMemAddr& stopAddr, csc::UINT32& uiNewRecCount);

    //##Documentation
    //## Returns number of instructions in the buffer.
    virtual csc::UINT32 getSize();

    //##Documentation
    //## Returns list of Omni IDs stored in the buffer. Do not delete items of the list!
    virtual void getOmniID(std::vector<const CSCPT_OmniID*>& listOmniID);

    //##Documentation
    //## Serializes the object into a stream.
    virtual void serialize(fbigstream& stream, bool bSave, void* pParam);

    //##Documentation
    //## Serializes the object into XML document.
    virtual void marshal(DOMDocument* doc, DOMElement* parent, void* pParam);

    //##Documentation
    //## Serializes the object from XML document.
    virtual void unmarshal(DOMElement* parent, float fileVer, void* pParam);

protected:
    //##Documentation
    //## Clear the content.
    void clear();

    //##Documentation
    //## Relocates branch address by specified offset.
    void relocate(const std::map<csc::UINT32, csc::UINT32>& relocBlocks, 
        csc::UINT32 uiNewRecCount, csc::UINT32 uiOffset, csc::UINT32 uiPatOffs);

    //##Documentation
    //## Map OMNI ID to its buffer.
	std::map<CSCPT_OmniID, CSCPT_OmniSeqBuf*, CSCPT_OmniID> m_mapOmniToBuf;
};

#endif /* CSCPT_SEQBUFAPGDPIN96_H_HEADER_INCLUDED */

