#ifndef CSCDPIN96PVB_H_HEADER_INCLUDED
#define CSCDPIN96PVB_H_HEADER_INCLUDED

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
//  $Workfile:   CSCDPIN96PVB.h $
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
//  Description:    Parallel Vector Block for DPIN96 ver 1
//
//--------------------------------------------------------------

#include "CSCBasicTypes.h"
#include <string>

//##Documentation
//## Parallel Vector Block for DPIN96 ver 1.
class CSCDPIN96PVB
{
  public:
    //##Documentation
    //## PVS header field type enumeration.
    enum HdrType
    {
        htNop = 0x00,
        htReset = 0x01,
        htStart = 0x06,
        htEnd = 0x07
    };

    //##Documentation
    //## PVS format enumeration.
    enum HdrFormat
    {
        hfFormat1 = 0x01
    };

    //##Documentation
    //## VMC Functional Op Codes.
    enum OpCode
    {
        Inc         = 0x00,
        Return      = 0x01,
        ScanInc     = 0x02,
        ScanRpt     = 0x03,
        LoopStart1   = 0x04,
        LoopStart2   = 0x05,
        FrmLoopHead1 = 0x06,
        FrmLoopHead2 = 0x07,
        Jump        = 0x08,
        CondRpt     = 0x09,
        CondJump    = 0x0A,
        LoopEnd1    = 0x0C,
        LoopEnd2    = 0x0D,
        CLoad       = 0x10,
        SetFlag     = 0x18,
        ClearFlag   = 0x19,
        Trigger     = 0x1A,
        Eval        = 0x1B,
        Exit        = 0x1F
    };
    //##Documentation
    //## VMC Conditional Op Codes.
    enum CondOpCode
    {
        UnCond      = 0x0,
        ResumeTrig  = 0x1,
        CondSeqF    = 0x5,
        CondEval    = 0x7
    };

    static void getOpCodeName(unsigned int code, std::string &name) {
        switch ( code ) { 
           case Inc: name = "Inc"; break; 
           case Return: name = "Return"; break; 
           case ScanInc: name = "Return"; break; 
           case ScanRpt: name = "ScanRpt"; break; 
           case LoopStart1: name = "LoopStart1"; break; 
           case LoopStart2: name = "LoopStart2"; break; 
           case Jump: name = "Jump"; break; 
           case CondRpt: name = "CondRpt"; break;
           case CondJump: name = "CondJump"; break; 
           case LoopEnd1: name = "LoopEnd1"; break; 
           case LoopEnd2: name = "LoopEnd2"; break; 
           case CLoad: name = "CLoad"; break; 
           case SetFlag: name = "SetFlag"; break; 
           case ClearFlag: name = "ClearFlag"; break; 
           case Trigger: name = "Trigger"; break; 
           case Eval: name = "Eval"; break; 
           case Exit: name = "Exit"; break;
           default: break; 
         } 
    }

    static void getCondOpCodeName(unsigned int code, std::string &name) {
        switch ( code ) { 
           case UnCond: name = "Unconditional"; break;
           case ResumeTrig: name = "Resume Trigger"; break;
           case CondEval: name = "Conditional Eval"; break; 
           default: break; 
         } 
    }
              
    //##Documentation
    //## XRef field mask when cycle couting is enabled.
    static const csc::UINT32 XREFMASK_CNT_EN = 0x7FFF;

    //##Documentation
    //## XRef field mask when cycle couting is disabled.
    static const csc::UINT32 XREFMASK_CNT_DIS = 0xFFFF;

    //##Documentation
    //## Bit inside XRef field that indicates vector tagged for cycle counting.
    static const csc::UINT32 XREFMASK_CNT_TAG = 0x8000;

    //##Documentation
    //## Return number of words to store the data for specified number of signals.
    static csc::UINT32 getSigWords(csc::UINT32 sigCount);

    //##Documentation
    //## Return size in 32 bit words of PVB.
    static csc::UINT32 getSize(csc::UINT32 sigWords, csc::UINT32 bitPerPin)
        { return sigWords * bitPerPin + 4; /*3W-header, 1W-footer, sigWords * bitPerPin-per pin data */}

    //##Documentation
    //## Set PVB header start signature (hdr_sopvb). Only lower 4 bits are used.
    static void setHeaderStart(csc::UINT32* buf, HdrType code)
        { buf[0] = (buf[0] & 0xFFFFFFF0) | (((csc::UINT32)code) & 0xF); }

    //##Documentation
    //## Return PVB header start signature (hdr_sopvb). Only lower 4 bits are used.
    static HdrType getHeaderStart(csc::UINT32* buf)
        { return (HdrType)(buf[0] & 0xF); }

    //##Documentation
    //## Set PVB format. Only lower 4 bits are used.
    static void setFormat(csc::UINT32* buf, HdrFormat format)
    { buf[0] = (buf[0] & 0xFFFFFF0F) | ((((csc::UINT32)format) & 0xF) << 4); }

    //##Documentation
    //## Return PVB format. Only lower 4 bits are used.
    static HdrFormat getFormat(csc::UINT32* buf)
        { return (HdrFormat)((buf[0] >> 4) & 0xF); }

    //##Documentation
    //## Set signal word count. Only lower 8 bits are used.
    static void setSigWords(csc::UINT32* buf, csc::UINT32 sigWords)
        { buf[0] = (buf[0] & 0xFFFF00FF) | ((sigWords & 0xFF) << 8); }

    //##Documentation
    //## Return signal word count. Only lower 8 bits are used.
    static csc::UINT32 getSigWords(csc::UINT32* buf)
        { return ((buf[0] >> 8) & 0xFF); }

    //##Documentation
    //## Set ICS bits.
    static void setICS(csc::UINT32* buf, csc::UINT32 ics)
        { buf[0] = (buf[0] & 0xFFF8FFFF) | ((ics & 0x7) << 16); }

    //##Documentation
    //## Return ICS bits.
    static csc::UINT32 getICS(csc::UINT32* buf)
        { return ((buf[0] >> 16) & 0x7); }

    //##Documentation
    //## Set Ignore Fail
    static void setIgnoreFail(csc::UINT32* buf, csc::UINT32 igf)
        { buf[0] = (buf[0] & 0xFFBFFFFF) | ((igf & 0x1) << 18); }

    //##Documentation
    //## Return Get Ignore Fail
    static csc::UINT32 getIgnoreFail(csc::UINT32* buf)
        { return ((buf[0] >> 18) & 0x1); }

    //##Documentation
    //## Set Cycle Type error.
    static void setCycleTypeErr(csc::UINT32* buf, csc::UINT32 cte)
        { buf[0] = (buf[0] & 0xFFF7FFFF) | ((cte & 0x1) << 19); }

    //##Documentation
    //## Return Cycle Type error.
    static csc::UINT32 getCycleTypeErr(csc::UINT32* buf)
        { return ((buf[0] >> 19) & 0x1); }

    //##Documentation
    //## Set Cycle Type data.
    static void setCycleTypeData(csc::UINT32* buf, csc::UINT32 ctd)
        { buf[0] = (buf[0] & 0xFFEFFFFF) | ((ctd & 0x1) << 20); }

    //##Documentation
    //## Return Cycle Type data.
    static csc::UINT32 getCycleTypeData(csc::UINT32* buf)
        { return ((buf[0] >> 20) & 0x1); }

    //##Documentation
    //## Set FC_START field value.
    static void setFCStart(csc::UINT32* buf, csc::UINT32 fs)
        { buf[0] = (buf[0] & 0xFFDFFFFF) | ((fs & 0x1) << 21); }

    //##Documentation
    //## Return FC_START field value.
    static csc::UINT32 getFCStart(csc::UINT32* buf)
        { return ((buf[0] >> 21) & 0x1); }

    //##Documentation
    //## Set FC_END field value.
    static void setFCEnd(csc::UINT32* buf, csc::UINT32 fe)
        { buf[0] = (buf[0] & 0xFFBFFFFF) | ((fe & 0x1) << 22); }

    //##Documentation
    //## Return FC_END field value.
    static csc::UINT32 getFCEnd(csc::UINT32* buf)
        { return ((buf[0] >> 22) & 0x1); }

    //##Documentation
    //## Set Assert Scan Data bit.
    static void setAssertScanData(csc::UINT32* buf, csc::UINT32 asd)
        { buf[1] = (buf[0] & 0xFF7FFFFF) | ((asd & 0x1) << 23); }

    //##Documentation
    //## Return Assert Scan Data bit.
    static csc::UINT32 getAssertScanData(csc::UINT32* buf)
        { return ((buf[0] >> 23) & 0x1); }

    //##Documentation
    //## Set Op Code.  
    static void setOpCode(csc::UINT32* buf, CSCDPIN96PVB::OpCode code)
        { buf[0] = (buf[0] & 0xE0FFFFFF) | (((csc::UINT32)code & 0x1F) << 24); }

    //##Documentation
    //## Return Op Code.
    static CSCDPIN96PVB::OpCode getOpCode(csc::UINT32* buf)
        { return (CSCDPIN96PVB::OpCode)((buf[0] >> 24) & 0x1F); }

    //##Documentation
    //## TBD::Set Conditional Op Code - bits 31-29
    static void setCondOpCode(csc::UINT32* buf, CSCDPIN96PVB::CondOpCode code)
        { buf[0] = (buf[0] & 0x1FFFFFFF) | ((code & 0x7) << 29); }

    //##Documentation
    //## TBD::Return Conditional Op Code.
    static CSCDPIN96PVB::CondOpCode getCondOpCode(csc::UINT32* buf)
        {  return (CSCDPIN96PVB::CondOpCode)((buf[0] >> 29) & 0x7); }

    //##Documentation
    //## Set Idle Bit - indicates that this vector is Idle. (uses one of the reserved bits)
    static void setIdleBit(csc::UINT32* buf, csc::UINT32 idle)
        { buf[0] = (buf[0] & 0x7FFFFFFF) | ((idle & 0x1) << 31); }

    //##Documentation
    //## Return Idle bit. (uses one of the reserved bits)
    static csc::UINT32 getIdleBit(csc::UINT32* buf)
        { return ((buf[0] >> 31) & 0x1); }

    //##Documentation
    //## Sets repeat count.
    static void setRepeatCount(csc::UINT32* buf, csc::UINT32 uiRepeat)
        { buf[1] = uiRepeat; }

    //##Documentation
    //## Sets an integer operand for an opcode.
    static void setOperand(csc::UINT32* buf, csc::UINT32 operand)
        { buf[1] = operand; }

    //##Documentation
    //## Returns repeat count.
    static csc::UINT32 getRepeatCount(csc::UINT32* buf)
        { return buf[1]; } 

    //##Documentation
    //## Returns repeat count.
    static csc::UINT32 getOperand(csc::UINT32* buf)
        { return buf[1]; } 

    //##Documentation
    //## Sets jump target cache .
    static void setJTC(csc::UINT32* buf, csc::UINT32 uiCache)
        { buf[1] = (buf[1] & 0x0FFFFFFF) | ((uiCache & 0xF) << 28); }

    //##Documentation
    //## Sets jump address.
    static void setJumpAddress(csc::UINT32* buf, csc::UINT32 addr)
        { buf[1] =  (buf[1] & 0xFF000000) | (addr & 0x00FFFFFF);  }

    //##Documentation
    //## Returns JTC number
    static csc::UINT32 getJTC(csc::UINT32* buf)
        { return buf[1] & 0xF0000000; } 

    //##Documentation
    //## Returns Jump address
    static csc::UINT32 getJumpAddress(csc::UINT32* buf)
        { return buf[1] & 0x00FFFFFF; } 

    //##Documentation
    //## Sets FSet field value.
    static void setFSet(csc::UINT32* buf, csc::UINT32 uiFSet)
        { buf[2] = (buf[2] & 0xFFFFFF00) | (uiFSet & 0xFF); }

    //##Documentation
    //## Returns FSet field value.
    static csc::UINT32 getFSet(csc::UINT32* buf)
        { return (buf[2] & 0xFF); }

    //##Documentation
    //## Sets TSet field value.
    static void setTSet(csc::UINT32* buf, csc::UINT32 uiTSet)
        { buf[2] = (buf[2] & 0xFFFF00FF) | ((uiTSet & 0xFF) << 8); }

    //##Documentation
    //## Returns TSet field value.
    static csc::UINT32 getTSet(csc::UINT32* buf)
        { return ((buf[2] >> 8) & 0xFF); }

    //##Documentation
    //## Sets xref field value.
    static void setXref(csc::UINT32* buf, csc::UINT32 xrefNo, bool cycleCountingEnabled)
        { 
            if (cycleCountingEnabled)
                buf[2] = (buf[2] & 0x8000FFFF) | ((xrefNo & 0x7FFF) << 16);
            else
                buf[2] = (buf[2] & 0x0000FFFF) | (xrefNo << 16);
        }

    //##Documentation
    //## Returns xref field value.
    static csc::UINT32 getXref(csc::UINT32* buf, bool cycleCountingEnabled)
        { 
            if (cycleCountingEnabled)
            {
                return ((buf[2] >> 16) & 0x7FFF);
            }
            else
            {
                return (buf[2] >> 16); 
            }
        }

    //##Documentation
    //## Tags a vector for cycle counting.
    static void enableCycleCounting(csc::UINT32* buf, bool enable)
        { 
            if (enable)
                buf[2] |= 0x80000000;
            else
                buf[2] &= 0x7FFFFFFF;
        }

    //##Documentation
    //## Returns whether vector for cycle counting is tagged.
    static bool isCycleCountingEnabled(csc::UINT32* buf)
        { return ((buf[2] & 0x80000000) != 0); }

    //##Documentation
    //## Return PVB footer.
    static csc::UINT32* getFooter(csc::UINT32* buf, csc::UINT32 sigWords, 
        csc::UINT32 bitPerPin)
        { return buf + (getSize(sigWords, bitPerPin) - 1); }

    //##Documentation
    //## Set PVB header end signature (hdr_eopvb). Only lower 4 bits are used.
    static void setHeaderEnd(csc::UINT32* footer, HdrType code)
    { footer[0] = (footer[0] & 0xFFFFFFF0) | (((csc::UINT32)code) & 0xF); }

    //##Documentation
    //## Return PVB header end signature (hdr_eopvb). Only lower 4 bits are used.
    static HdrType getHeaderEnd(csc::UINT32* footer)
        { return (HdrType)(footer[0] & 0xF); }

    //##Documentation
    //## Set reserved value. Only lower 12 bits are used.
    static void setReserved(csc::UINT32* footer, csc::UINT32 reserved)
        { footer[0] = (footer[0] & 0xFFFF000F) | ((reserved & 0xFFF) << 4); }
    
    //##Documentation
    //## Return reserved value. Only lower 12 bits are used.
    static csc::UINT32 getReserved(csc::UINT32* footer)
        { return ((footer[0] >> 4) & 0xFFF); }

    //##Documentation
    //## Set checksum value. Only lower 16 bits are used.
    static void setCRC16(csc::UINT32* footer, csc::UINT32 crc16)
        { footer[0] = (footer[0] & 0x0000FFFF) | ((crc16 & 0xFFFF) << 16); }
    
    //##Documentation
    //## Return checksum value. Only lower 16 bits are used.
    static csc::UINT32 getCRC16(csc::UINT32* footer)
        { return ((footer[0] >> 16) & 0xFFFF); }


    //##Documentation
    //## Return size in 32 bit words of PVB header.
    static csc::UINT32 getHeaderSize()
        { return 3 * sizeof(csc::UINT32); }

    //##Documentation
    //## Return size in 32 bit words of PVB footer.
    static csc::UINT32 getFooterSize()
        { return sizeof(csc::UINT32); }
};

#endif /* CSCDPIN96PVB_H_HEADER_INCLUDED */

