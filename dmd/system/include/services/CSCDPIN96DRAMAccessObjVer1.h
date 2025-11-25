#ifndef CSCDPIN96DRAMACCESSOBJVER1_H_HEADER_INCLUDED
#define CSCDPIN96DRAMACCESSOBJVER1_H_HEADER_INCLUDED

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
//  $Workfile:   CSCDPIN96DRAMAccessObjVer1.h $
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
//  Description:    DRAM access object for DPIN96 ver 1
//
//--------------------------------------------------------------

#include "CSCBasicTypes.h"
#include "CSCDPIN96PVB.h"
#include "CSCDPIN96DRAMAccessObj.h"

//##Documentation
//## DRAM pin data setter params object for DPIN96 ver1.
class CSCDPIN96DRAMSetParamsVer1 : public CSCDPIN96DRAMSetParams
{
  public:
    //##Documentation
    //## Constructor.
    CSCDPIN96DRAMSetParamsVer1(csc::UINT32 bitPerPin, csc::UINT32 sigWords)
        { m_bitPerPin = bitPerPin; m_sigWords = sigWords; }

    //##Documentation
    //## Destructor.
    virtual ~CSCDPIN96DRAMSetParamsVer1() {}

    //##Documentation
    //## Return number of bits per pin.
    inline csc::UINT32 getBitPerPin() { return m_bitPerPin; }

    //##Documentation
    //## Return number of signal words.
    inline csc::UINT32 getSigWords() { return m_sigWords; }

  protected:
    //##Documentation
    //## Number of bits per pin.
    csc::UINT32 m_bitPerPin;

    //##Documentation
    //## Number of signal words.
    csc::UINT32 m_sigWords;
};

//##Documentation
//## DRAM access object for DPIN96.
class CSCDPIN96DRAMAccessObjVer1 : public CSCDPIN96DRAMAccessObj
{
  public:
    //##Documentation
    //## Return DRAM record size in words.
    virtual csc::UINT32 getRecSize(csc::UINT32 sigCount, csc::UINT32 bitPerPin)
        { return CSCDPIN96PVB::getSize(CSCDPIN96PVB::getSigWords(sigCount), bitPerPin); }

    //##Documentation
    //## Set ICS bits.
    virtual void setICS(csc::UINT32* buf, csc::UINT32 ics)
        { CSCDPIN96PVB::setICS(buf, ics); }

    //##Documentation
    //## Return ICS bits.
    virtual csc::UINT32 getICS(csc::UINT32* buf)
        { return CSCDPIN96PVB::getICS(buf); }

    //##Documentation
    //## Set Cycle Type error.
    virtual void setCycleTypeErr(csc::UINT32* buf, csc::UINT32 cte)
        { CSCDPIN96PVB::setCycleTypeErr(buf, cte); }

    //##Documentation
    //## Return Cycle Type error.
    virtual csc::UINT32 getCycleTypeErr(csc::UINT32* buf)
        { return CSCDPIN96PVB::getCycleTypeErr(buf); }

    //##Documentation
    //## Set Cycle Type data.
    virtual void setCycleTypeData(csc::UINT32* buf, csc::UINT32 ctd)
        { CSCDPIN96PVB::setCycleTypeData(buf, ctd); }

    //##Documentation
    //## Return Cycle Type data.
    virtual csc::UINT32 getCycleTypeData(csc::UINT32* buf)
        { return CSCDPIN96PVB::getCycleTypeData(buf); }

    //##Documentation
    //## Set FC_START field value.
    virtual void setFCStart(csc::UINT32* buf, csc::UINT32 fs)
        { CSCDPIN96PVB::setFCStart(buf, fs); }

    //##Documentation
    //## Return FC_START field value.
    virtual csc::UINT32 getFCStart(csc::UINT32* buf)
        { return CSCDPIN96PVB::getFCStart(buf); }

    //##Documentation
    //## Set FC_END field value.
    virtual void setFCEnd(csc::UINT32* buf, csc::UINT32 fe)
        { CSCDPIN96PVB::setFCEnd(buf, fe); }

    //##Documentation
    //## Return FC_END field value.
    virtual csc::UINT32 getFCEnd(csc::UINT32* buf)
        { return CSCDPIN96PVB::getFCEnd(buf); }

    //##Documentation
    //## Set Assert Scan Data bit.
    virtual void setAssertScanData(csc::UINT32* buf, csc::UINT32 asd)
        { CSCDPIN96PVB::setAssertScanData(buf, asd); }

    //##Documentation
    //## Return Assert Scan Data bit.
    virtual csc::UINT32 getAssertScanData(csc::UINT32* buf)
        { return CSCDPIN96PVB::getAssertScanData(buf); }

    //##Documentation
    //## Set Op Code.
    virtual void setOpCode(csc::UINT32* buf, csc::UINT32 code)
        { CSCDPIN96PVB::setOpCode(buf, (CSCDPIN96PVB::OpCode)code); }

    //##Documentation
    //## Return Op Code.
    virtual csc::UINT32 getOpCode(csc::UINT32* buf)
        { return (csc::UINT32)CSCDPIN96PVB::getOpCode(buf); }

    //##Documentation
    //## Sets repeat count.
    virtual void setRepeatCount(csc::UINT32* buf, csc::UINT32 uiRepeat)
        { CSCDPIN96PVB::setRepeatCount(buf, uiRepeat); }

    //##Documentation
    //## Returns repeat count.
    virtual csc::UINT32 getRepeatCount(csc::UINT32* buf)
        { return CSCDPIN96PVB::getRepeatCount(buf); }

    //##Documentation
    //## Sets FSet field value.
    virtual void setFSet(csc::UINT32* buf, csc::UINT32 uiFSet)
        { CSCDPIN96PVB::setFSet(buf, uiFSet); }

    //##Documentation
    //## Returns FSet field value.
    virtual csc::UINT32 getFSet(csc::UINT32* buf)
        { return CSCDPIN96PVB::getFSet(buf); }

    //##Documentation
    //## Sets TSet field value.
    virtual void setTSet(csc::UINT32* buf, csc::UINT32 uiTSet)
        { CSCDPIN96PVB::setTSet(buf, uiTSet); }

    //##Documentation
    //## Returns TSet field value.
    virtual csc::UINT32 getTSet(csc::UINT32* buf)
        { return CSCDPIN96PVB::getTSet(buf); }

    //##Documentation
    //## Sets xref field value.
    virtual void setXref(csc::UINT32* buf, csc::UINT32 xrefNo, bool cycleCountingEnabled)
        { CSCDPIN96PVB::setXref(buf, xrefNo, cycleCountingEnabled); }

    //##Documentation
    //## Returns xref field value.
    virtual csc::UINT32 getXref(csc::UINT32* buf, bool cycleCountingEnabled)
        { return CSCDPIN96PVB::getXref(buf, cycleCountingEnabled); }

    //##Documentation
    //## Set PVB pin data. Currently supports 3bpp.
    //## data Bit0 = A, Bit1 = B, Bit2 = C
    virtual void setPinData(csc::UINT32* buf, csc::UINT32 pin, csc::UINT32 data, CSCDPIN96DRAMSetParams*& pParams)
    {
        CSCDPIN96DRAMSetParamsVer1* p = (CSCDPIN96DRAMSetParamsVer1*)pParams;
        CSCDPIN96PVB::setPinData(buf, p->getSigWords(), p->getBitPerPin(), pin, data);
    }

    //##Documentation
    //## Returns OpCode value for specific operation
    virtual csc::UINT32 encodeOpCode(OpCodeType type, csc::UINT32 param)
    {
        switch (type)
        {
        case (Increment):
            return (csc::UINT32)CSCDPIN96PVB::Inc;
        case (Repeat):
            return (csc::UINT32)CSCDPIN96PVB::Return;
        case (LoopStart):
            switch (param)
            {
            case (0):
                return (csc::UINT32)CSCDPIN96PVB::LoopStart1;            
            case (1):
                return (csc::UINT32)CSCDPIN96PVB::LoopStart2;            
            default:
                THROW(CSCErrorLoopNesting, "Max loop nesting level supported is 4");
            }
        case (LoopEnd):
            switch (param)
            {
            case (0):
                return (csc::UINT32)CSCDPIN96PVB::LoopEnd1;
            case (1):
                return (csc::UINT32)CSCDPIN96PVB::LoopEnd2;
            default:
                THROW(CSCErrorLoopNesting, "Max loop nesting level supported is 4");
            }
        default:
            return 0;
        }
    }

    //##Documentation
    //## Returns OpCodeType value for specific OpCode
    virtual void decodeOpCode(csc::UINT32 code, OpCodeType& type, csc::UINT32& param)
    {
        switch (code)
        {
        case (CSCDPIN96PVB::Inc):
            type = Increment;
            break;
        case (CSCDPIN96PVB::Return):
            type = Repeat;
            break;
        case (CSCDPIN96PVB::LoopStart1):
            type = LoopStart;            
            param = 0;
            break;
        case (CSCDPIN96PVB::LoopStart2):
            type = LoopStart;            
            param = 1;
            break;
        case (CSCDPIN96PVB::LoopEnd1):
            type = LoopEnd;
            param = 0;
            break;
        case (CSCDPIN96PVB::LoopEnd2):
            type = LoopEnd;
            param = 1;
            break;
        }
    }

    //##Documentation
    //## Returns min number of vectors in a loop.
    virtual csc::UINT32 getMinVecInLoop()
        { return 3; }

    //##Documentation
    //## Returns number of cycles loop end should be reported before the actual jump.
    virtual csc::UINT32 getLoopEndLatency()
        { return 1; }
};

#endif /* CSCDPIN96DRAMACCESSOBJVER1_H_HEADER_INCLUDED */

