#ifndef CSCPT_SEQBUF_H_HEADER_INCLUDED
#define CSCPT_SEQBUF_H_HEADER_INCLUDED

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
//  $Workfile:   CSCPT_SeqBuf.h $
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
//  Description:    CSCPT_SeqBuf class represents a buffer of sequencer instructions for one pattern.
//
//--------------------------------------------------------------

#include "CSCBasicTypes.h"
#include "CSCPT_SeqBufInstruction.h"
#include "CSCAddrCycleConv.h"
#include <ostream>
#include <map>
#include <vector>
#include "fbigstream.h"

//##Documentation
//## CSCPT_SeqBuf class represents a buffer of sequencer instructions for one pattern.
class CSCPT_SeqBuf
{
public:
    //##Documentation
    //## Sequencer buffer type.
    enum CSCPT_SeqBufType
    {
        btDpin96 = 0,
        btApgDpin96 = 1
    };

    //##Documentation
    //## Constructor.
    CSCPT_SeqBuf();
    
    //##Documentation
    //## Destructor.
    virtual ~CSCPT_SeqBuf();
    
    //##Documentation
    //## Sets start address of the block.
    void setStartAddr(csc::VecMemAddr startAddr)
        { m_startAddr = startAddr; }

    //##Documentation
    //## Returns start address of the block.
    csc::VecMemAddr getStartAddr()
        { return m_startAddr; }


    //##Documentation
    //## Returns a map of vector memory address to APGLaunch name.
    const std::map<csc::VecMemAddr, std::string>* getAPGLaunches()
        { return &m_mapAddrToAPGLaunch; }

    //##Documentation
    //## Prints the contents of the object into a stream.
    virtual void print(std::ostream& stream);

    //##Documentation
    //## Returns number of instructions before specified address.
    virtual csc::UINT32 getRecCountBeforeAddr(csc::VecMemAddr addr) = 0;

    //##Documentation
    //## Inserts sequencer instruction at address.
    virtual void insertStop(csc::VecMemAddr addr, csc::VecMemAddr patStartAddr, 
        csc::CycleCount patStartCycle, CSCAddrCycleConv* pConv) = 0;

    //##Documentation
    //## Removes sequencer instruction at address. Returns true if
    //## Sequencer instruction at specified address exists.
    virtual bool removeStop(csc::VecMemAddr addr) = 0;

    //##Documentation
    //## Inserts sequencer instructions at address.
    virtual void insert(csc::VecMemAddr addr, csc::UINT32 count, csc::VecMemAddr patStartAddr, 
        csc::CycleCount patStartCycle, CSCAddrCycleConv* pConv,
        std::vector<CSCPT_SeqBufInstruction*>& vecInstructions,
        bool bRelocatable) = 0;

    //##Documentation
    //## Returns sequencer instruction at address.
    virtual CSCPT_SeqBufInstruction* getAt(csc::VecMemAddr addr) = 0;

    //##Documentation
    //## Returns sequencer instruction at specified position.
    virtual CSCPT_SeqBufInstruction* getRecAt(csc::UINT32 uiRec) = 0;

    //##Documentation
    //## Generates sequencer buffer loadable image.
    virtual void generateImage(csc::VecMemAddr startAddr, CSCPT_SeqBuf*& pImage, bool& bStops, csc::VecMemAddr& stopAddr) = 0;

    //##Documentation
    //## Returns wheather the object contains multiple buffers.
    virtual bool isMultiple() = 0;

    //##Documentation
    //## Returns sequencer buffer type.
    virtual CSCPT_SeqBufType getType() = 0;

    //##Documentation
    //## Aggregates data from pointer.
    virtual void aggregate(CSCPT_SeqBufInstruction& instr, bool& bStops, 
        csc::VecMemAddr& stopAddr, csc::UINT32& uiNewRecCount) = 0;

    //##Documentation
    //## Returns number of instructions in the buffer.
    virtual csc::UINT32 getSize() = 0;

    //##Documentation
    //## Returns list of Omni IDs stored in the buffer. Do not delete items of the list!
    virtual void getOmniID(std::vector<const CSCPT_OmniID*>& listOmniID) = 0;

    //##Documentation
    //## Clear vector of instructions.
    static void clearVecInstr(std::vector<CSCPT_SeqBufInstruction*>& vecInstructions);

    //##Documentation
    //## Serializes the object into a stream.
    virtual void serialize(fbigstream& stream, bool bSave, void* pParam);

//amargary (14 March, 2008) - no XML serialization to
//avoid dependencies on libxerces-c.so for CMI
#ifndef NO_XML_SERIALIZATION

    //##Documentation
    //## Serializes the object into XML document.
    virtual void marshal(DOMDocument* doc, DOMElement* parent, void* pParam);

    //##Documentation
    //## Serializes the object from XML document.
    virtual void unmarshal(DOMElement* parent, float fileVer, void* pParam);

#endif

protected:
    //##Documentation
    //## Clear the content.
    void clear();

    //##Documentation
    //## Start address of the block.
    csc::VecMemAddr m_startAddr;

    //##Documentation
    //## Map vector memory address to APGLaunch name.
    std::map<csc::VecMemAddr, std::string> m_mapAddrToAPGLaunch;

    //##Documentation
    //## Map of relocatable block starting record numbers to relocatable block size.
    std::map<csc::UINT32, csc::UINT32> m_mapRelocBlocks;
};

#endif /* CSCPT_SEQBUF_H_HEADER_INCLUDED */

