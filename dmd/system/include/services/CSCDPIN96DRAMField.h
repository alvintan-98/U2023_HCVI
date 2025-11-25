#ifndef CSCDPIN96DRAMFIELD_H_HEADER_INCLUDED
#define CSCDPIN96DRAMFIELD_H_HEADER_INCLUDED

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
//  $Workfile:   CSCDPIN96DRAMField.h $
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
//  Description:    DRAM field object for DPIN96
//
//--------------------------------------------------------------

//##ModelId=4060ADBF01AF

#include <cstring>				// for memset()

#include "CSCDPIN96PVB.h"

//##Documentation
//## DRAM field object for DPIN96.
//## WARNING! all setters assume that the previous value of the field is 0
//## use clear() to clear fields of the records before usage 
//## this is done for performance.
class CSCDPIN96DRAMField
{
  public:
    //##Documentation
    //## DRAM Op Codes.
    enum OpCode
    {
        Inc = 0x0,
        Return = 0x1,
        Call = 0x2,
        Goto = 0x3,
        StartScan = 0x4,
        StartVec = 0x5,
        StartLoop = 0x8,
        StartInfiniteLoop = 0x9,
        EndLoop1 = 0xF,
        EndLoop2 = 0xE,
        EndLoop3 = 0xD,
        EndLoop4 = 0xC
    };


    //##Documentation
    //## Returns DRAM record size in words in prelinked pattern
   static csc::UINT32 getCompiledRecSize(csc::UINT32 sigCount, csc::UINT32 bitPerPin)
    {
        if (sigCount % (32 / bitPerPin))
        {
            return sigCount / (32 / bitPerPin) + 4;
        }
        else
        {
            return sigCount / (32 / bitPerPin) + 3;
        }
    }

    //##Documentation
    //## Returns DRAM record size in words in postlinked pattern
   static csc::UINT32 getLinkedRecSize() { return 7; }

    //##Documentation
    //## Returns number of bytes for each per-pin section
   static csc::UINT32 getPPinSecSize() { return 6; }

    //##Documentation
    //## Returns number of words of control data in DRAM record
   static csc::UINT32 getCtrlWordCount() { return 3; }

    //##Documentation
    //## Returns number of bytes of control data in DRAM record
   static csc::UINT32 getCtrlByteCount() { return 10; }

    //##Documentation
    //## Returns number of bits of scan ID
   static csc::UINT32 getScanIdBitCount() { return 4; }

    //##Documentation
    //## Returns number of bits for each scan vector
   static csc::UINT32 getScanVectorBitCount() { return 3; }

    //##Documentation
    //## Returns number of scan vectors in a single DRAM record.
   static csc::UINT32 getNumScanVectorsPerAddress() { return 72; }

    //##Documentation
    //## Clears all the fields. Remember to do it in case of buffer reuse
    //## since all setters assume that the previous value of the field is 0
    //## this is done for performance.
   //##ModelId=4060ADBF028C
   static void clear(csc::UINT32* pDRAMRec, csc::UINT32 uiSize)
        { memset(pDRAMRec, 0, uiSize * sizeof(csc::UINT32)); }

    //##Documentation
    //## Sets FSet field value.
   //##ModelId=4060ADC00097
   static void setFSet(csc::UINT32* pDRAMRec, csc::UINT32 uiFSet)
        { pDRAMRec[0] = (pDRAMRec[0] & 0xFFFFFF00) | (uiFSet & 0xFF); }

    //##Documentation
    //## Returns FSet field value.
   //##ModelId=4060ADC000A2
   static csc::UINT32 getFSet(csc::UINT32* pDRAMRec)
        { return (pDRAMRec[0] & 0xFF); }

    //##Documentation
    //## Sets TSet field value.
   //##ModelId=4060ADBF02C8
   static void setTSet(csc::UINT32* pDRAMRec, csc::UINT32 uiTSet)
        { pDRAMRec[0] = (pDRAMRec[0] & 0xFFFF00FF) | ((uiTSet & 0xFF) << 8); }

    //##Documentation
    //## Returns TSet field value.
   //##ModelId=4060ADC0008D
   static csc::UINT32 getTSet(csc::UINT32* pDRAMRec)
        { return ((pDRAMRec[0] >> 8) & 0xFF); }

    //##Documentation
    //## Sets repeat count.
   //##ModelId=4060ADBF02A8
   static void setRepeatCount(csc::UINT32* pDRAMRec, csc::UINT32 uiRepeat)
        { pDRAMRec[1] = uiRepeat; }

    //##Documentation
    //## Returns repeat count.
   //##ModelId=4060ADBF02BD
   static csc::UINT32 getRepeatCount(csc::UINT32* pDRAMRec)
        { return pDRAMRec[1]; } 

    //##Documentation
    //## Sets jump label.
   static void setJumpLabel(csc::UINT32* pDRAMRec, csc::UINT32 uiLabel)
        { pDRAMRec[1] = (uiLabel & 0x1F); }

    //##Documentation
    //## Returns jump label.
   static csc::UINT32 getJumpLabel(csc::UINT32* pDRAMRec)
        { return (pDRAMRec[1] & 0x1F); } 

    //##Documentation
    //## Sets xref field value.
   //##ModelId=4060ADC000C9
   static void setXref(csc::UINT32* pDRAMRec, csc::UINT32 xrefNo)
        { pDRAMRec[0] = (pDRAMRec[0] & 0x0000FFFF) | (xrefNo << 16); }

    //##Documentation
    //## Returns xref field value.
   //##ModelId=4060ADC000D4
   static csc::UINT32 getXref(csc::UINT32* pDRAMRec)
        { return (pDRAMRec[0] >> 16); }

    //##Documentation
    //## Sets ICS bits.
   static void setICS(csc::UINT32* pDRAMRec, csc::UINT32 uiStoreVector)
        { pDRAMRec[2] = (pDRAMRec[2] & 0xFFFFFFF8) | (uiStoreVector & 0x7); }

    //##Documentation
    //## Returns ICS bits.
   static csc::UINT32 getICS(csc::UINT32* pDRAMRec)
        { return (pDRAMRec[2] & 0x7); }

    //##Documentation
    //## Sets Cycle Type error.
   static void setCycleTypeErr(csc::UINT32* pDRAMRec, csc::UINT32 uiCycleTypeErr)
        { pDRAMRec[2] = (pDRAMRec[2] & 0xFFFFFFF7) | ((uiCycleTypeErr & 0x1) << 3); }

    //##Documentation
    //## Returns Cycle Type error.
   static csc::UINT32 getCycleTypeErr(csc::UINT32* pDRAMRec)
        { return (pDRAMRec[2] & 0x8) >> 3; }

    //##Documentation
    //## Sets Cycle Type data.
   static void setCycleTypeData(csc::UINT32* pDRAMRec, csc::UINT32 uiCycleTypeData)
        { pDRAMRec[2] = (pDRAMRec[2] & 0xFFFFFFEF) | ((uiCycleTypeData & 0x1) << 4); }

    //##Documentation
    //## Returns Cycle Type data.
   static csc::UINT32 getCycleTypeData(csc::UINT32* pDRAMRec)
        { return (pDRAMRec[2] & 0x10) >> 4; }

    //##Documentation
    //## Sets FC_START field value.
   static void setFCStart(csc::UINT32* pDRAMRec, csc::UINT32 uiFCStart)
        { pDRAMRec[2] = (pDRAMRec[2] & 0xFFFFFFDF) | ((uiFCStart & 0x1) << 5); }

    //##Documentation
    //## Returns FC_START field value.
   static csc::UINT32 getFCStart(csc::UINT32* pDRAMRec)
        { return (pDRAMRec[2] & 0x20) >> 5; }

    //##Documentation
    //## Sets FC_END field value.
   static void setFCEnd(csc::UINT32* pDRAMRec, csc::UINT32 uiFCEnd)
        { pDRAMRec[2] = (pDRAMRec[2] & 0xFFFFFFBF) | ((uiFCEnd & 0x1) << 6); }

    //##Documentation
    //## Returns FC_END field value.
   static csc::UINT32 getFCEnd(csc::UINT32* pDRAMRec)
        { return (pDRAMRec[2] & 0x40) >> 6; }

    //In VMC DC_Start and DC_End using the same bits with Cycle_TypeErr and Cycle_TypeData
   // Eric Add setDCStart(), getDCStart(), setDCEnd(), getDCEnd()

    //##Documentation
    //## Sets DC_START field value.
    // 9/14/2006
    // DC_Start is bit 67
   static void setDCStart(csc::UINT32* pDRAMRec, csc::UINT32 uiDCStart)
        { pDRAMRec[2] = (pDRAMRec[2] & 0xFFFFFFF7) | ((uiDCStart & 0x1) << 3); }

    //##Documentation
    //## Returns DC_START field value.
    // 9/14/2006
    // DC_Start is bit 67
   static csc::UINT32 getDCStart(csc::UINT32* pDRAMRec)
        { return (pDRAMRec[2] & 0x8) >> 3; }

    //##Documentation
    //## Sets DC_END field value.
    // DC_End is bit 68
   static void setDCEnd(csc::UINT32* pDRAMRec, csc::UINT32 uiDCEnd)
        { pDRAMRec[2] = (pDRAMRec[2] & 0xFFFFFFEF) | ((uiDCEnd & 0x1) << 4); }

    //##Documentation
    //## Returns DC_END field value.
   static csc::UINT32 getDCEnd(csc::UINT32* pDRAMRec)
        { return (pDRAMRec[2] & 0x10) >> 4; }

    //##Documentation
    //## Sets Assert Scan Data bit.
   static void setAssertScanData(csc::UINT32* pDRAMRec, csc::UINT32 uiAssertScanData)
        { pDRAMRec[1] = (pDRAMRec[2] & 0xFFFFFF7F) | ((uiAssertScanData & 0x1) << 7); }

    //##Documentation
    //## Returns Assert Scan Data bit.
   static csc::UINT32 getAssertScanData(csc::UINT32* pDRAMRec)
        { return (pDRAMRec[2] & 0x80) >> 7; }

    //##Documentation
    //## Sets Op Code.
   static void setOpCode(csc::UINT32* pDRAMRec, OpCode code)
        { pDRAMRec[2] = (pDRAMRec[2] & 0xFFFFF0FF) | (((csc::UINT32)code & 0xF) << 8); }

    //##Documentation
    //## Returns Op Code.
   static OpCode getOpCode(csc::UINT32* pDRAMRec)
        { return (OpCode)((pDRAMRec[2] & 0x00001F00) >> 8); }

    //##Documentation
    //## Sets Op Code.
   static void setVMCOpCode(csc::UINT32* pDRAMRec, CSCDPIN96PVB::OpCode code)
        { pDRAMRec[2] = (pDRAMRec[2] & 0xFFFFE0FF) | (((csc::UINT32)code & 0x1F) << 8); }

    //##Documentation
    //## Sets Condition.
   static void setVMCCond(csc::UINT32* pDRAMRec, CSCDPIN96PVB::CondOpCode cond)
        { pDRAMRec[2] = (pDRAMRec[2] & 0xFFFF1FFF) | (((csc::UINT32)cond & 0x7) << 13); }

    //##Documentation
    //## Returns Op Code.
   static CSCDPIN96PVB::OpCode getVMCOpCode(csc::UINT32* pDRAMRec)
        { return (CSCDPIN96PVB::OpCode)((pDRAMRec[2] & 0x00001F00) >> 8); }


    //##Documentation
    //## Sets Idle bit
   static void setIdleBit(csc::UINT32* pDRAMRec, csc::UINT32 uiIdleBit)
        { pDRAMRec[2] = (pDRAMRec[2] & 0xFFFF7FFF) | ((uiIdleBit & 0x1) << 15); }

    //##Documentation
    //## Returns Idle bit.
   static csc::UINT32 getIdleBit(csc::UINT32* pDRAMRec)
        { return ((pDRAMRec[2] >>15 ) & 0x1); }
   
   //##Documentation
    //## Sets signal bits.
   //##ModelId=4060ADC000DE
   static void getBitInfo(csc::UINT32 uiBitsPerPin, 
                          csc::UINT32& uiSigPerWord, csc::UINT32& uiMask)
        { uiSigPerWord = (32 / uiBitsPerPin); uiMask = (1 << uiBitsPerPin) - 1; }

      
    //##Documentation
    //## Returns signal bits.
   //##ModelId=4060ADC0010F
   static csc::UINT32 getBits(csc::UINT32* pDRAMRec, 
       const csc::UINT32 uiBitsPerPin, const csc::UINT32 uiSigPerWord, 
       const csc::UINT32 uiMask, const csc::UINT32 uiSignal)
       { return (pDRAMRec[(uiSignal / uiSigPerWord) + 3] >> ((uiSignal % uiSigPerWord) * uiBitsPerPin)) & uiMask; }


   //##Documentation
   //## Sets channel bits and returns masks.
   static void setBits(csc::UINT32* pDRAMRec, const csc::UINT32 uiBitsPerPin, 
       const csc::UINT32 uiChannel, const csc::UINT32 uiValue, csc::UINT32* pDRAMRecMasks);
       
    //##Documentation
    //## Returns channel bits.
   //##ModelId=41ACED910265
   static csc::UINT32 getBits(csc::UINT32* pDRAMRec, const csc::UINT32 uiBitsPerPin, 
       const csc::UINT32 uiChannel);
};

#endif /* CSCDPIN96DRAMFIELD_H_HEADER_INCLUDED */

