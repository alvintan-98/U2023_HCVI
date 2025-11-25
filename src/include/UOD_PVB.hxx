#ifndef POC_PVB_HEADER_INCLUDED
#define POC_PVB_HEADER_INCLUDED


//#include "CSCBasicTypes.h"
#include <string>
const unsigned int wsize = 32;

class PVB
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
    //## VMC Op Codes.
    enum OpCode  // D76:72
    {
        Inc         = 0x00,
        Return      = 0x01,
        ScanInc     = 0x02,
        ScanRpt     = 0x03,
        LoopStart1  = 0x04,
        LoopStart2  = 0x05,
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
        Exit        = 0x1F,
    };
    enum CondOpCode // D79:77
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
           case CondSeqF: name = "Conditional SeqF"; break;
           case CondEval: name = "Conditional Eval"; break;
           default: break;
         }
    }

    //##Documentation
    //## XRef field mask when cycle couting is enabled.
    static const unsigned int XREFMASK_CNT_EN = 0x7FFF;

    //##Documentation
    //## XRef field mask when cycle couting is disabled.
    static const unsigned int XREFMASK_CNT_DIS = 0xFFFF;

    //##Documentation
    //## Bit inside XRef field that indicates vector tagged for cycle counting.
    static const unsigned int XREFMASK_CNT_TAG = 0x8000;

    //##Documentation
    //## Return number of words to store the data for specified number of signals.
    static unsigned int getSigWords(unsigned int sigCount);

    //##Documentation
    //## Return size in 32 bit words of PVB.
    static unsigned int getSize(unsigned int sigWords, unsigned int bitPerPin)
        { return sigWords * bitPerPin + 4; /*3W-header, 1W-footer, sigWords * bitPerPin-per pin data */}

    //##Documentation
    //## Set PVB header start signature (hdr_sopvb). Only lower 4 bits are used.
    static void setHeaderStart(unsigned int* buf, HdrType code)
        { buf[0] = (buf[0] & 0xFFFFFFF0) | (((unsigned int)code) & 0xF); }

    //##Documentation
    //## Return PVB header start signature (hdr_sopvb). Only lower 4 bits are used.
    static HdrType getHeaderStart(unsigned int* buf)
        { return (HdrType)(buf[0] & 0xF); }

    //##Documentation
    //## Set PVB format. Only lower 4 bits are used.
    static void setFormat(unsigned int* buf, HdrFormat format)
    { buf[0] = (buf[0] & 0xFFFFFF0F) | ((((unsigned int)format) & 0xF) << 4); }

    //##Documentation
    //## Return PVB format. Only lower 4 bits are used.
    static HdrFormat getFormat(unsigned int* buf)
        { return (HdrFormat)((buf[0] >> 4) & 0xF); }

    //##Documentation
    //## Set signal word count. Only lower 8 bits are used.
    static void setSigWords(unsigned int* buf, unsigned int sigWords)
        { buf[0] = (buf[0] & 0xFFFF00FF) | ((sigWords & 0xFF) << 8); }

    //##Documentation
    //## Return signal word count. Only lower 8 bits are used.
    static unsigned int getSigWords(unsigned int* buf)
        { return ((buf[0] >> 8) & 0xFF); }

    //##Documentation
    //## Set ICS bits.
    static void setICS(unsigned int* buf, unsigned int ics)
        { buf[0] = (buf[0] & 0xFFF8FFFF) | ((ics & 0x7) << 16); }

    //##Documentation
    //## Return ICS bits.
    static unsigned int getICS(unsigned int* buf)
        { return ((buf[0] >> 16) & 0x7); }

    //##Documentation
    //## Set Ignore Fail
    static void setIgnoreFail(unsigned int* buf, unsigned int igf)
        { buf[0] = (buf[0] & 0xFFBFFFFF) | ((igf & 0x1) << 18); }

    //##Documentation
    //## Return Get Ignore Fail
    static unsigned int getIgnoreFail(unsigned int* buf)
        { return ((buf[0] >> 18) & 0x1); }

    //##Documentation
    //## Set Cycle Type error.
    static void setCycleTypeErr(unsigned int* buf, unsigned int cte)
        { buf[0] = (buf[0] & 0xFFF7FFFF) | ((cte & 0x1) << 19); }

    //##Documentation
    //## Return Cycle Type error.
    static unsigned int getCycleTypeErr(unsigned int* buf)
        { return ((buf[0] >> 19) & 0x1); }

    //##Documentation
    //## Set Cycle Type data.
    static void setCycleTypeData(unsigned int* buf, unsigned int ctd)
        { buf[0] = (buf[0] & 0xFFEFFFFF) | ((ctd & 0x1) << 20); }

    //##Documentation
    //## Return Cycle Type data.
    static unsigned int getCycleTypeData(unsigned int* buf)
        { return ((buf[0] >> 20) & 0x1); }

    //##Documentation
    //## Set FC_START field value.
    static void setFCStart(unsigned int* buf, unsigned int fs)
        { buf[0] = (buf[0] & 0xFFDFFFFF) | ((fs & 0x1) << 21); }

    //##Documentation
    //## Return FC_START field value.
    static unsigned int getFCStart(unsigned int* buf)
        { return ((buf[0] >> 21) & 0x1); }

    //##Documentation
    //## Set FC_END field value.
    static void setFCEnd(unsigned int* buf, unsigned int fe)
        { buf[0] = (buf[0] & 0xFFBFFFFF) | ((fe & 0x1) << 22); }

    //##Documentation
    //## Return FC_END field value.
    static unsigned int getFCEnd(unsigned int* buf)
        { return ((buf[0] >> 22) & 0x1); }

    //##Documentation
    //## Set Assert Scan Data bit.
    static void setAssertScanData(unsigned int* buf, unsigned int asd)
        { buf[1] = (buf[0] & 0xFF7FFFFF) | ((asd & 0x1) << 23); }

    //##Documentation
    //## Return Assert Scan Data bit.
    static unsigned int getAssertScanData(unsigned int* buf)
        { return ((buf[0] >> 23) & 0x1); }

    //##Documentation
    //## Set Op Code.  
    static void setOpCode(unsigned int* buf, PVB::OpCode code)
        { buf[0] = (buf[0] & 0xE0FFFFFF) | (((unsigned int)code & 0x1F) << 24); }

    //##Documentation
    //## Return Op Code.
    static PVB::OpCode getOpCode(unsigned int* buf)
        { return (PVB::OpCode)((buf[0] >> 24) & 0x1F); }

    //##Documentation
    //## Set Conditional Op Code - bits 31-29
    static void setCondOpCode(unsigned int* buf, PVB::CondOpCode code)
        { buf[0] = (buf[0] & 0x1FFFFFFF) | ((code & 0x7) << 29); }

    //##Documentation
    //## Return Conditional Op Code.
    static PVB::CondOpCode getCondOpCode(unsigned int* buf)
        {  return (PVB::CondOpCode)((buf[0] >> 29) & 0x7); }

    //##Documentation
    //## Set Idle Bit - indicates that this vector is Idle. (uses one of the reserved bits)
    static void setIdleBit(unsigned int* buf, unsigned int idle)
        { buf[0] = (buf[0] & 0x7FFFFFFF) | ((idle & 0x1) << 31); }

    //##Documentation
    //## Return Idle bit. (uses one of the reserved bits)
    static unsigned int getIdleBit(unsigned int* buf)
        { return ((buf[0] >> 31) & 0x1); }

    //##Documentation
    //## Sets repeat count.
    static void setRepeatCount(unsigned int* buf, unsigned int uiRepeat)
        { buf[1] = uiRepeat; }

    //##Documentation
    //## Returns repeat count.
    static unsigned int getRepeatCount(unsigned int* buf)
        { return buf[1]; } 

    //##Documentation
    //## Sets an integer operand.
    static void setOperand(unsigned int* buf, unsigned int operand)
        { buf[1] = operand; }

    //##Documentation
    //## Returns integer operand.
    static unsigned int getOperand(unsigned int* buf)
        { return buf[1]; } 

    //##Documentation
    //## Sets jump target cache .
    static void setJTC(unsigned int* buf, unsigned int uiCache)
        { buf[1] = (buf[1] & 0x0FFFFFFF) | ((uiCache & 0xF) << 28); }

    //##Documentation
    //## Sets jump address.
    static void setJumpAddress(unsigned int* buf, unsigned int addr)
        { buf[1] =  (buf[1] & 0xFF000000) | (addr & 0x00FFFFFF);  }

    //##Documentation
    //## Returns JTC number
    static unsigned int getJTC(unsigned int* buf)
        { return buf[1] & 0xF0000000; } 

    //##Documentation
    //## Returns Jump address
    static unsigned int getJumpAddress(unsigned int* buf)
        { return buf[1] & 0x00FFFFFF; } 

    //##Documentation
    //## Sets FSet field value.
    static void setFSet(unsigned int* buf, unsigned int uiFSet)
        { buf[2] = (buf[2] & 0xFFFFFF00) | (uiFSet & 0xFF); }

    //##Documentation
    //## Returns FSet field value.
    static unsigned int getFSet(unsigned int* buf)
        { return (buf[2] & 0xFF); }

    //##Documentation
    //## Sets TSet field value.
    static void setTSet(unsigned int* buf, unsigned int uiTSet)
        { buf[2] = (buf[2] & 0xFFFF00FF) | ((uiTSet & 0xFF) << 8); }

    //##Documentation
    //## Returns TSet field value.
    static unsigned int getTSet(unsigned int* buf)
        { return ((buf[2] >> 8) & 0xFF); }

    //##Documentation
    //## Sets xref field value.
    static void setXref(unsigned int* buf, unsigned int xrefNo, bool cycleCountingEnabled)
        { 
            if (cycleCountingEnabled)
                buf[2] = (buf[2] & 0x8000FFFF) | ((xrefNo & 0x7FFF) << 16);
            else
                buf[2] = (buf[2] & 0x0000FFFF) | (xrefNo << 16);
        }

    //##Documentation
    //## Returns xref field value.
    static unsigned int getXref(unsigned int* buf, bool cycleCountingEnabled)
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
    static void enableCycleCounting(unsigned int* buf, bool enable)
        { 
            if (enable)
                buf[2] |= 0x80000000;
            else
                buf[2] &= 0x7FFFFFFF;
        }

    //##Documentation
    //## Returns whether vector for cycle counting is tagged.
    static bool isCycleCountingEnabled(unsigned int* buf)
        { return ((buf[2] & 0x80000000) != 0); }

    //##Documentation
    //## Return PVB footer.
    static unsigned int* getFooter(unsigned int* buf, unsigned int sigWords, 
        unsigned int bitPerPin)
        { return buf + (getSize(sigWords, bitPerPin) - 1); }

    //##Documentation
    //## Set PVB header end signature (hdr_eopvb). Only lower 4 bits are used.
    static void setHeaderEnd(unsigned int* footer, HdrType code)
    { footer[0] = (footer[0] & 0xFFFFFFF0) | (((unsigned int)code) & 0xF); }

    //##Documentation
    //## Return PVB header end signature (hdr_eopvb). Only lower 4 bits are used.
    static HdrType getHeaderEnd(unsigned int* footer)
        { return (HdrType)(footer[0] & 0xF); }

    //##Documentation
    //## Set reserved value. Only lower 12 bits are used.
    static void setReserved(unsigned int* footer, unsigned int reserved)
        { footer[0] = (footer[0] & 0xFFFF000F) | ((reserved & 0xFFF) << 4); }
    
    //##Documentation
    //## Return reserved value. Only lower 12 bits are used.
    static unsigned int getReserved(unsigned int* footer)
        { return ((footer[0] >> 4) & 0xFFF); }

    //##Documentation
    //## Set checksum value. Only lower 16 bits are used.
    static void setCRC16(unsigned int* footer, unsigned int crc16)
        { footer[0] = (footer[0] & 0x0000FFFF) | ((crc16 & 0xFFFF) << 16); }
    
    //##Documentation
    //## Return checksum value. Only lower 16 bits are used.
    static unsigned int getCRC16(unsigned int* footer)
        { return ((footer[0] >> 16) & 0xFFFF); }

    //##Documentation
    //## Set PVB pin data. bitPerPin bits are used from data. Currently supports 3bpp.
    //## data Bit0 = A, Bit1 = B, Bit2 = C
    //static void setPinData(unsigned int* buf, unsigned int sigWords, 
    //    unsigned int bitPerPin, unsigned int pin, unsigned int data);

    inline static void setPinData(unsigned int* buf, unsigned int sigWords, unsigned int bitPerPin, 
        unsigned int pin, unsigned int data)
    {
        
        unsigned int* pos = buf + (3 + (pin / wsize));
        unsigned int shiftPos = pin % wsize;
        unsigned int mask = (1 << shiftPos);
        
        while (bitPerPin--)
        {
            *pos &= (~mask);
            *pos |= (data & 1) << shiftPos;

//            if (data & 0x1)
//            {
//                *pos |= mask;
//            }
//            else
//            {
//                *pos &= (~mask);
//            }
            data >>= 1;
            pos += sigWords;
        }
    }
    

    //##Documentation
    //## Return PVB pin data. bitPerPin bits are used from data. Currently supports 3bpp.
    //## Bit0 = A, Bit1 = B, Bit2 = C
    static unsigned int getPinData(unsigned int* buf, unsigned int sigWords, 
        unsigned int bitPerPin, unsigned int pin);

    //##Documentation
    //## Return size in 32 bit words of PVB header.
    static unsigned int getHeaderSize()
        { return 3 * sizeof(unsigned int); }

    //##Documentation
    //## Return size in 32 bit words of PVB footer.
    static unsigned int getFooterSize()
        { return sizeof(unsigned int); }
};

#endif /* POC_PVB_HEADER_INCLUDED */

