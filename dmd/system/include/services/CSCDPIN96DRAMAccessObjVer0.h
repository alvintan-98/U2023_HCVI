#ifndef CSCDPIN96DRAMACCESSOBJVER0_H_HEADER_INCLUDED
#define CSCDPIN96DRAMACCESSOBJVER0_H_HEADER_INCLUDED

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
//  $Workfile:   CSCDPIN96DRAMAccessObjVer0.h $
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
//  Description:    DRAM access object for DPIN96 ver 0
//
//--------------------------------------------------------------

#include "CSCBasicTypes.h"
#include "CSCDPIN96DRAMField.h"
#include "CSCDPIN96DRAMAccessObj.h"
#include "CSCGenericException.h"

//##Documentation
//## DRAM pin data setter params object for DPIN96.
class CSCDPIN96DRAMSetParamsVer0 : public CSCDPIN96DRAMSetParams
{
  public:
    //##Documentation
    //## Constructor.
    CSCDPIN96DRAMSetParamsVer0(csc::UINT32 bitPerPin)
        { m_bitPerPin = bitPerPin; CSCDPIN96DRAMField::getBitInfo(bitPerPin, m_sigPerWord, m_mask); }

    //##Documentation
    //## Destructor.
    virtual ~CSCDPIN96DRAMSetParamsVer0() {}

    //##Documentation
    //## Return number of bits per pin.
    inline csc::UINT32 getBitPerPin() { return m_bitPerPin; }

    //##Documentation
    //## Return number of signals per word for given bits per pin.
    inline csc::UINT32 getSigPerWord() { return m_sigPerWord; }

    //##Documentation
    //## Return bit mask of used bits for given bits per pin.
    inline csc::UINT32 getMask() { return m_mask; }

  protected:
    //##Documentation
    //## Number of bits per pin.
    csc::UINT32 m_bitPerPin;

    //##Documentation
    //## Number of signals per word for given bits per pin.
    csc::UINT32 m_sigPerWord;

    //##Documentation
    //## Bit mask of used bits for given bits per pin.
    csc::UINT32 m_mask;
};

//##Documentation
//## DRAM access object for DPIN96.
class CSCDPIN96DRAMAccessObjVer0 : public CSCDPIN96DRAMAccessObj
{
  public:
    //##Documentation
    //## Return DRAM record size in words.
    virtual csc::UINT32 getRecSize(csc::UINT32 sigCount, csc::UINT32 bitPerPin)
        { return CSCDPIN96DRAMField::getCompiledRecSize(sigCount, bitPerPin); }

    //##Documentation
    //## Set ICS bits.
    virtual void setICS(csc::UINT32* buf, csc::UINT32 ics)
        { CSCDPIN96DRAMField::setICS(buf, ics); }

    //##Documentation
    //## Return ICS bits.
    virtual csc::UINT32 getICS(csc::UINT32* buf)
        { return CSCDPIN96DRAMField::getICS(buf); }

    //##Documentation
    //## Set Cycle Type error.
    virtual void setCycleTypeErr(csc::UINT32* buf, csc::UINT32 cte)
        { CSCDPIN96DRAMField::setCycleTypeErr(buf, cte); }

    //##Documentation
    //## Return Cycle Type error.
    virtual csc::UINT32 getCycleTypeErr(csc::UINT32* buf)
        { return CSCDPIN96DRAMField::getCycleTypeErr(buf); }

    //##Documentation
    //## Set Cycle Type data.
    virtual void setCycleTypeData(csc::UINT32* buf, csc::UINT32 ctd)
        { CSCDPIN96DRAMField::setCycleTypeData(buf, ctd); }

    //##Documentation
    //## Return Cycle Type data.
    virtual csc::UINT32 getCycleTypeData(csc::UINT32* buf)
        { return CSCDPIN96DRAMField::getCycleTypeData(buf); }

    //##Documentation
    //## Set FC_START field value.
    virtual void setFCStart(csc::UINT32* buf, csc::UINT32 fs)
        { CSCDPIN96DRAMField::setFCStart(buf, fs); }

    //##Documentation
    //## Return FC_START field value.
    virtual csc::UINT32 getFCStart(csc::UINT32* buf)
        { return CSCDPIN96DRAMField::getFCStart(buf); }

    //##Documentation
    //## Set FC_END field value.
    virtual void setFCEnd(csc::UINT32* buf, csc::UINT32 fe)
        { CSCDPIN96DRAMField::setFCEnd(buf, fe); }

    //##Documentation
    //## Return FC_END field value.
    virtual csc::UINT32 getFCEnd(csc::UINT32* buf)
        { return CSCDPIN96DRAMField::getFCEnd(buf); }

    //##Documentation
    //## Set Assert Scan Data bit.
    virtual void setAssertScanData(csc::UINT32* buf, csc::UINT32 asd)
        { CSCDPIN96DRAMField::setAssertScanData(buf, asd); }

    //##Documentation
    //## Return Assert Scan Data bit.
    virtual csc::UINT32 getAssertScanData(csc::UINT32* buf)
        { return CSCDPIN96DRAMField::getAssertScanData(buf); }

    //##Documentation
    //## Set Op Code.
    virtual void setOpCode(csc::UINT32* buf, csc::UINT32 code)
        { CSCDPIN96DRAMField::setOpCode(buf, (CSCDPIN96DRAMField::OpCode)code); }

    //##Documentation
    //## Return Op Code.
    virtual csc::UINT32 getOpCode(csc::UINT32* buf)
        { return (csc::UINT32)CSCDPIN96DRAMField::getOpCode(buf); }

    //##Documentation
    //## Sets repeat count.
    virtual void setRepeatCount(csc::UINT32* buf, csc::UINT32 uiRepeat)
        { CSCDPIN96DRAMField::setRepeatCount(buf, uiRepeat); }

    //##Documentation
    //## Returns repeat count.
    virtual csc::UINT32 getRepeatCount(csc::UINT32* buf)
        { return CSCDPIN96DRAMField::getRepeatCount(buf); }

    //##Documentation
    //## Sets FSet field value.
    virtual void setFSet(csc::UINT32* buf, csc::UINT32 uiFSet)
        { CSCDPIN96DRAMField::setFSet(buf, uiFSet); }

    //##Documentation
    //## Returns FSet field value.
    virtual csc::UINT32 getFSet(csc::UINT32* buf)
        { return CSCDPIN96DRAMField::getFSet(buf); }

    //##Documentation
    //## Sets TSet field value.
    virtual void setTSet(csc::UINT32* buf, csc::UINT32 uiTSet)
        { CSCDPIN96DRAMField::setTSet(buf, uiTSet); }

    //##Documentation
    //## Returns TSet field value.
    virtual csc::UINT32 getTSet(csc::UINT32* buf)
        { return CSCDPIN96DRAMField::getTSet(buf); }

    //##Documentation
    //## Sets xref field value.
    virtual void setXref(csc::UINT32* buf, csc::UINT32 xrefNo, bool cycleCountingEnabled)
        { CSCDPIN96DRAMField::setXref(buf, xrefNo); }

    //##Documentation
    //## Returns xref field value.
    virtual csc::UINT32 getXref(csc::UINT32* buf, bool cycleCountingEnabled)
        { return CSCDPIN96DRAMField::getXref(buf); }

    //##Documentation
    //## Set PVB pin data. Currently supports 3bpp.
    //## data Bit0 = A, Bit1 = B, Bit2 = C
    virtual void setPinData(csc::UINT32* buf, csc::UINT32 pin, csc::UINT32 data, CSCDPIN96DRAMSetParams*& pParams)
    {
        CSCDPIN96DRAMSetParamsVer0* p = (CSCDPIN96DRAMSetParamsVer0*)pParams;
        CSCDPIN96DRAMField::setBits(buf, p->getBitPerPin(), p->getSigPerWord(), 
            p->getMask(), pin, data);
    }

    //##Documentation
    //## Returns OpCode value for specific operation
    virtual csc::UINT32 encodeOpCode(OpCodeType type, csc::UINT32 param)
    {
        switch (type)
        {
        case (Increment):
            return (csc::UINT32)CSCDPIN96DRAMField::Inc;
        case (Repeat):
            return (csc::UINT32)CSCDPIN96DRAMField::Return;
        case (LoopStart):
            return (csc::UINT32)CSCDPIN96DRAMField::StartLoop;            
        case (LoopEnd):
            switch (param)
            {
            case (0):
                return (csc::UINT32)CSCDPIN96DRAMField::EndLoop1;
            case (1):
                return (csc::UINT32)CSCDPIN96DRAMField::EndLoop2;
            case (2):
                return (csc::UINT32)CSCDPIN96DRAMField::EndLoop3;
            case (3):
                return (csc::UINT32)CSCDPIN96DRAMField::EndLoop4;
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
        case (CSCDPIN96DRAMField::Inc):
            type = Increment;
            break;
        case (CSCDPIN96DRAMField::Return):
            type = Repeat;
            break;
        case (CSCDPIN96DRAMField::StartLoop):
            type = LoopStart;            
            break;
        case (CSCDPIN96DRAMField::EndLoop1):
            type = LoopEnd;
            param = 0;
            break;
        case (CSCDPIN96DRAMField::EndLoop2):
            type = LoopEnd;
            param = 1;
            break;
        case (CSCDPIN96DRAMField::EndLoop3):
            type = LoopEnd;
            param = 2;
            break;
        case (CSCDPIN96DRAMField::EndLoop4):
            type = LoopEnd;
            param = 3;
            break;
        }
    }

    //##Documentation
    //## Returns min number of vectors in a loop.
    virtual csc::UINT32 getMinVecInLoop()
        { return 5; }

    //##Documentation
    //## Returns number of cycles loop end should be reported before the actual jump.
    virtual csc::UINT32 getLoopEndLatency()
        { return 0; }
};

#endif /* CSCDPIN96DRAMACCESSOBJVER0_H_HEADER_INCLUDED */

