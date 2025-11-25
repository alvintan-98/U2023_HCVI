#ifndef CSCPT_OMNISEQBUF_H_HEADER_INCLUDED
#define CSCPT_OMNISEQBUF_H_HEADER_INCLUDED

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
//  $Workfile:   CSCPT_OmniSeqBuf.h $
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

#include "CSCBasicTypes.h"
#include "CDPIN96RegDef.h"
#include "CSCAddrCycleConv.h"

//amargary (14 March, 2008) - no XML serialization to
//avoid dependencies on libxerces-c.so for CMI
#ifndef NO_XML_SERIALIZATION
	#include "XMLSerializer.h"
#endif

#include "fbigstream.h"

//##Documentation
//## Pointer to a record in CSCPT_OmniSeqBuf buffer.
class CSCPT_OmniSeqRecPtr
{
public:
    //##Documentation
    //## Constructor.
    CSCPT_OmniSeqRecPtr()
        { m_uiSize = 0; }

    //##Documentation
    //## Destructor.
    virtual ~CSCPT_OmniSeqRecPtr()
        { clear(); }

    //##Documentation
    //## Clear the content.
    void clear()
        { memset(m_ptr, 0, sizeof(m_ptr)); m_uiSize = 0; }

    //##Documentation
    //## Returns pointer to OMNI buffer record.
    csc::UINT32** getPtr()
        { return m_ptr; }

    //##Documentation
    //## Returns size of the buffer the pointer points to.
    csc::UINT32 getSize()
        { return m_uiSize; }

    //##Documentation
    //## Sets size of the buffer the pointer points to.
    void setSize(csc::UINT32 uiSize)
        { m_uiSize = uiSize; }

protected:
    //##Documentation
    //## Pointer to OMNI buffer record.
    csc::UINT32* m_ptr[dpin96::MAX_OMNI_URAM_NUM];

    //##Documentation
    //## Size of the buffer the pointer points to.
    csc::UINT32 m_uiSize;
};

//##Documentation
//## CSCPT_OmniSeqBuf class represents a buffer of sequencer instructions for one OMNI.
class CSCPT_OmniSeqBuf
{
public:
    //##Documentation
    //## Constructor.
    CSCPT_OmniSeqBuf();

    //##Documentation
    //## Destructor.
    virtual ~CSCPT_OmniSeqBuf();

    //##Documentation
    //## Inits the buffer.
    void init(csc::UINT32 size);
    
    //##Documentation
    //## Prints the contents of the object into a stream.
    virtual void print(std::ostream& stream);

    //##Documentation
    //## Returns number of instructions before specified address.
    csc::UINT32 getRecCountBeforeAddr(csc::VecMemAddr addr);

    //##Documentation
    //## Inserts sequencer instruction at address.
    void insertStop(csc::VecMemAddr addr, csc::VecMemAddr patStartAddr, 
        csc::CycleCount patStartCycle, CSCAddrCycleConv* pConv);

    //##Documentation
    //## Removes sequencer instruction at address. Returns true if
    //## Sequencer instruction at specified address exists.
    bool removeStop(csc::VecMemAddr addr);

    //##Documentation
    //## Inserts sequencer instructions at address.
    void insert(csc::VecMemAddr addr, csc::UINT32 count, 
        csc::VecMemAddr patStartAddr, csc::CycleCount patStartCycle, 
        CSCAddrCycleConv* pConv, std::vector<csc::UINT32>& vecRecs);

    //##Documentation
    //## Returns sequencer instruction at address.
    void getAt(csc::VecMemAddr addr, CSCPT_OmniSeqRecPtr& ptr);

    //##Documentation
    //## Returns record containing the address.
    csc::UINT32 getRecAt(csc::VecMemAddr addr);

    //##Documentation
    //## Sets pointer to specified instruction.
    void setupPtr(csc::UINT32 uiRec, CSCPT_OmniSeqRecPtr& ptr);

    //##Documentation
    //## Returns OMNI buffer size.
    csc::UINT32 getSize()
        { return m_uiSize; }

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
    //## OMNI buffer. 14 RAMs array.
    csc::UINT32* m_bufRam[dpin96::MAX_OMNI_URAM_NUM];

    //##Documentation
    //## OMNI buffer size.
    csc::UINT32 m_uiSize;
};

#endif /* CSCPT_OMNISEQBUF_H_HEADER_INCLUDED */

