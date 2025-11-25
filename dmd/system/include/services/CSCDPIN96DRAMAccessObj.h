#ifndef CSCDPIN96DRAMACCESSOBJ_H_HEADER_INCLUDED
#define CSCDPIN96DRAMACCESSOBJ_H_HEADER_INCLUDED

//**************************************************************
//
//  Revision Information:
//
//  $Revision: 19 $
//  $Date:  08/04/03 2:15p $
//  $Author:    sbaghdas $
//
//**************************************************************
//
//  $Workfile:   CSCDPIN96DRAMAccessObj.h $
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
//  Description:    DRAM access object for DPIN96
//
//--------------------------------------------------------------

#include "CSCBasicTypes.h"
#include "CSCDPIN96DRAMField.h"

//##Documentation
//## DRAM pin data setter params object for DPIN96.
class CSCDPIN96DRAMSetParams
{
  public:
    //##Documentation
    //## Destructor.
    virtual ~CSCDPIN96DRAMSetParams() {}
};

//##Documentation
//## DRAM access object for DPIN96.
class CSCDPIN96DRAMAccessObj
{
  public:
    //##Documentation
    //## OpCode types.
    enum OpCodeType
    {
        Increment   = 0x0,
        Repeat      = 0x1,
        LoopStart   = 0x2,
        LoopEnd     = 0x3
    };

    //##Documentation
    //## Destructor.
    virtual ~CSCDPIN96DRAMAccessObj() {}

    //##Documentation
    //## Return DRAM record size in words.
    virtual csc::UINT32 getRecSize(csc::UINT32 sigCount, csc::UINT32 bitPerPin) = 0;

    //##Documentation
    //## Set ICS bits.
    virtual void setICS(csc::UINT32* buf, csc::UINT32 ics) = 0;

    //##Documentation
    //## Return ICS bits.
    virtual csc::UINT32 getICS(csc::UINT32* buf) = 0;

    //##Documentation
    //## Set Cycle Type error.
    virtual void setCycleTypeErr(csc::UINT32* buf, csc::UINT32 cte) = 0;

    //##Documentation
    //## Return Cycle Type error.
    virtual csc::UINT32 getCycleTypeErr(csc::UINT32* buf) = 0;

    //##Documentation
    //## Set Cycle Type data.
    virtual void setCycleTypeData(csc::UINT32* buf, csc::UINT32 ctd) = 0;

    //##Documentation
    //## Return Cycle Type data.
    virtual csc::UINT32 getCycleTypeData(csc::UINT32* buf) = 0;

    //##Documentation
    //## Set FC_START field value.
    virtual void setFCStart(csc::UINT32* buf, csc::UINT32 fs) = 0;

    //##Documentation
    //## Return FC_START field value.
    virtual csc::UINT32 getFCStart(csc::UINT32* buf) = 0;

    //##Documentation
    //## Set FC_END field value.
    virtual void setFCEnd(csc::UINT32* buf, csc::UINT32 fe) = 0;

    //##Documentation
    //## Return FC_END field value.
    virtual csc::UINT32 getFCEnd(csc::UINT32* buf) = 0;

    //##Documentation
    //## Set Assert Scan Data bit.
    virtual void setAssertScanData(csc::UINT32* buf, csc::UINT32 asd) = 0;

    //##Documentation
    //## Return Assert Scan Data bit.
    virtual csc::UINT32 getAssertScanData(csc::UINT32* buf) = 0;

    //##Documentation
    //## Set Op Code.
    virtual void setOpCode(csc::UINT32* buf, csc::UINT32 code) = 0;

    //##Documentation
    //## Return Op Code.
    virtual csc::UINT32 getOpCode(csc::UINT32* buf) = 0;

    //##Documentation
    //## Sets repeat count.
    virtual void setRepeatCount(csc::UINT32* buf, csc::UINT32 uiRepeat) = 0;

    //##Documentation
    //## Returns repeat count.
    virtual csc::UINT32 getRepeatCount(csc::UINT32* buf) = 0;

    //##Documentation
    //## Sets FSet field value.
    virtual void setFSet(csc::UINT32* buf, csc::UINT32 uiFSet) = 0;

    //##Documentation
    //## Returns FSet field value.
    virtual csc::UINT32 getFSet(csc::UINT32* buf) = 0;

    //##Documentation
    //## Sets TSet field value.
    virtual void setTSet(csc::UINT32* buf, csc::UINT32 uiTSet) = 0;

    //##Documentation
    //## Returns TSet field value.
    virtual csc::UINT32 getTSet(csc::UINT32* buf) = 0;

    //##Documentation
    //## Sets xref field value.
    virtual void setXref(csc::UINT32* buf, csc::UINT32 xrefNo, bool cycleCountingEnabled) = 0;

    //##Documentation
    //## Returns xref field value.
    virtual csc::UINT32 getXref(csc::UINT32* buf, bool cycleCountingEnabled) = 0;

    //##Documentation
    //## Set PVB pin data. Currently supports 3bpp.
    //## data Bit0 = A, Bit1 = B, Bit2 = C
    virtual void setPinData(csc::UINT32* buf, csc::UINT32 pin, csc::UINT32 data, CSCDPIN96DRAMSetParams*& pParams) = 0;

    //##Documentation
    //## Returns OpCode value for specific operation.
    virtual csc::UINT32 encodeOpCode(OpCodeType type, csc::UINT32 param) = 0;

    //##Documentation
    //## Returns OpCodeType value for specific OpCode.
    virtual void decodeOpCode(csc::UINT32 code, OpCodeType& type, csc::UINT32& param) = 0;

    //##Documentation
    //## Returns min number of vectors in a loop.
    virtual csc::UINT32 getMinVecInLoop() = 0;

    //##Documentation
    //## Returns number of cycles loop end should be reported before the actual jump.
    virtual csc::UINT32 getLoopEndLatency() = 0;
};

#endif /* CSCDPIN96DRAMACCESSOBJ_H_HEADER_INCLUDED */

