#ifndef CSCDPIN96SEQBUFFER_H_HEADER_INCLUDED
#define CSCDPIN96SEQBUFFER_H_HEADER_INCLUDED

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
//  $Workfile:   CSCDPIN96SeqBuffer.h $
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
//  Description:    Sequencer instruction for DPIN96
//
//--------------------------------------------------------------

/*
//##ModelId=407AD09A018D
#include <string>                            //    STL string class
#include "CSCBasicTypes.h"

//##Documentation
//## URAM field object for DPIN96.
class CSCDPIN96SeqBuffer
{
  public:
    //##Documentation
    //## Sets vector start address field.
   //##ModelId=407AD0A0032F
   static void setVecStartAddr(csc::UINT32* pBuf, csc::UINT32 uiRecCount,
       csc::UINT32 uiRecIndex, csc::UINT32 uiAddr)
        { pBuf[9 * uiRecCount + uiRecIndex] = 
            (pBuf[9 * uiRecCount + uiRecIndex] & 0xC0000000) | (uiAddr & 0x3FFFFFFF); }

    //##Documentation
    //## Returns vector start address field.
   //##ModelId=407AD0A00389
   static csc::UINT32 getVecStartAddr(csc::UINT32* pBuf, csc::UINT32 uiRecCount,
       csc::UINT32 uiRecIndex)
        { return pBuf[9 * uiRecCount + uiRecIndex] & 0x3FFFFFFF; }

    //##Documentation
    //## Sets address no increment bit value.
   static void setNoIncAddr(csc::UINT32* pBuf, csc::UINT32 uiRecCount,
       csc::UINT32 uiRecIndex, bool bSet)
   { 
        if (bSet)
        {
            pBuf[9 * uiRecCount + uiRecIndex] |= 0x40000000; 
        }
        else
        {
            pBuf[9 * uiRecCount + uiRecIndex] &= 0xBFFFFFFF; 
        }
    }

    //##Documentation
    //## Returns address no increment bit value.
    static bool getNoIncAddr(csc::UINT32* pBuf, csc::UINT32 uiRecCount,
       csc::UINT32 uiRecIndex)
    {
        return ((pBuf[9 * uiRecCount + uiRecIndex] & 0x40000000) != 0); 
    }

    //##Documentation
    //## Set start field.
   static void setVecStart(csc::UINT32* pBuf, csc::UINT32 uiRecCount,
       csc::UINT32 uiRecIndex, bool bSet)
        { 
            if (bSet) 
                pBuf[9 * uiRecCount + uiRecIndex] |= 0x80000000; 
            else
                pBuf[9 * uiRecCount + uiRecIndex] &= 0x7FFFFFFF; 
        }

    //##Documentation
    //## Returns start bit value.
   static bool getVecStart(csc::UINT32* pBuf, csc::UINT32 uiRecCount, csc::UINT32 uiRecIndex)
        { return ((pBuf[9 * uiRecCount + uiRecIndex] & 0x80000000) != 0); }

    //##Documentation
    //## Sets cycle count.
   //##ModelId=407AD0A003A9
   static void setCycleCount(csc::UINT32* pBuf, csc::UINT32 uiRecCount,
       csc::UINT32 uiRecIndex, csc::UINT32 uiCycleCount)
        { pBuf[10 * uiRecCount + uiRecIndex] = uiCycleCount; }

    //##Documentation
    //## Returns cycle count.
   //##ModelId=407AD0A003E3
   static csc::UINT32 getCycleCount(csc::UINT32* pBuf, csc::UINT32 uiRecCount,
       csc::UINT32 uiRecIndex)
        { return pBuf[10 * uiRecCount + uiRecIndex]; }

    //##Documentation
    //## Sets stop bit.
   //##ModelId=407AD0A1001A
   static void setStopBit(csc::UINT32* pBuf, csc::UINT32 uiRecCount,
       csc::UINT32 uiRecIndex, bool bStop)
   {
        //  change bit 12 of the 7-th word
        if (bStop) 
            pBuf[7 * uiRecCount + uiRecIndex]  |= 0x00001000;
        else
            pBuf[7 * uiRecCount + uiRecIndex]  &= 0xFFFFEFFF;
   }

    //##Documentation
    //## Returns whether the stop bit is set.
   //##ModelId=407AD0A10042
   static bool getStopBit(csc::UINT32* pBuf, csc::UINT32 uiRecCount,
       csc::UINT32 uiRecIndex)
        { return ((pBuf[7 * uiRecCount + uiRecIndex]  & 0x00001000) != 0); }




    //##Documentation
    //## Sets opcode bits.
   //##ModelId=42015DEF000F
   static void setOPC(csc::UINT32* pBuf, csc::UINT32 uiRecCount,
       csc::UINT32 uiRecIndex, csc::UINT32 uiValue)
        { pBuf[0 * uiRecCount + uiRecIndex] = 
            (pBuf[0 * uiRecCount + uiRecIndex] & 0x1FFFFFFF) | (uiValue << 29); }

    //##Documentation
    //## Returns opcode bits.
   //##ModelId=42015DEF0022
   static csc::UINT32 getOPC(csc::UINT32* pBuf, csc::UINT32 uiRecCount,
       csc::UINT32 uiRecIndex)
        { return (pBuf[0 * uiRecCount + uiRecIndex] >> 29); }


    //##Documentation
    //## Sets LVM enable bit.
   //##ModelId=42015DEF002E
   static void setLVMEnable(csc::UINT32* pBuf, csc::UINT32 uiRecCount,
       csc::UINT32 uiRecIndex, bool bEnable)
   {
        //  change bit 8 of the 8-th word
        if (bEnable)
        {
            pBuf[8 * uiRecCount + uiRecIndex]  |= 0x00000100;
        }
        else
        {
            pBuf[8 * uiRecCount + uiRecIndex]  &= 0xFFFFFEFF;
        }
   }

    //##Documentation
    //## Returns whether the LVM enable bit is set.
   //##ModelId=42015DEF0034
   static bool getLVMEnable(csc::UINT32* pBuf, csc::UINT32 uiRecCount,
       csc::UINT32 uiRecIndex)
        { return ((pBuf[8 * uiRecCount + uiRecIndex]  & 0x00000100) != 0); }

    //##Documentation
    //## Sets LVM branch condition.
   //##ModelId=42015DEF0040
   static void setLVMBranch(csc::UINT32* pBuf, csc::UINT32 uiRecCount,
       csc::UINT32 uiRecIndex, bool bEnable)
   {
        //  change bit 26 of the 11-th word
        if (bEnable)
        {
            pBuf[11 * uiRecCount + uiRecIndex]  |= 0x04000000;
        }
        else
        {
            pBuf[11 * uiRecCount + uiRecIndex]  &= 0xFBFFFFFF;
        }
   }

    //##Documentation
    //## Returns whether the LVM branch condition is set.
   //##ModelId=42015DEF004E
   static bool getLVMBranch(csc::UINT32* pBuf, csc::UINT32 uiRecCount,
       csc::UINT32 uiRecIndex)
        { return ((pBuf[11 * uiRecCount + uiRecIndex]  & 0x04000000) != 0); }

    //##Documentation
    //## Enables/disables the LVM cycle counter.
   //##ModelId=42015DEF0053
   static void setLVMCounter(csc::UINT32* pBuf, csc::UINT32 uiRecCount,
       csc::UINT32 uiRecIndex, bool bEnable)
   {
        //  change bit 29 of the 11-th word
        if (bEnable)
        {
            pBuf[11 * uiRecCount + uiRecIndex]  |= 0x20000000;
        }
        else
        {
            pBuf[11 * uiRecCount + uiRecIndex]  &= 0xDFFFFFFF;
        }
   }

    //##Documentation
    //## Returns whether the LVM cycle counter is enables.
   //##ModelId=42015DEF0060
   static bool getLVMCounter(csc::UINT32* pBuf, csc::UINT32 uiRecCount,
       csc::UINT32 uiRecIndex)
        { return ((pBuf[11 * uiRecCount + uiRecIndex]  & 0x20000000) != 0); }

    //##Documentation
    //## Enables/disables the Error Catch Ram.
   //##ModelId=42015DEF006D
   static void setECREnable(csc::UINT32* pBuf, csc::UINT32 uiRecCount,
       csc::UINT32 uiRecIndex, bool bEnable)
   {
        //  change bit 31 of the 11-th word
        if (bEnable)
        {
            pBuf[11 * uiRecCount + uiRecIndex]  |= 0x80000000;
        }
        else
        {
            pBuf[11 * uiRecCount + uiRecIndex]  &= 0x7FFFFFFF;
        }
   }

    //##Documentation
    //## Returns whether the Error Catch Ram is enables.
   //##ModelId=42015DEF0073
   static bool getECREnable(csc::UINT32* pBuf, csc::UINT32 uiRecCount,
       csc::UINT32 uiRecIndex)
        { return ((pBuf[11 * uiRecCount + uiRecIndex]  & 0x80000000) != 0); }

    //##Documentation
    //## Enables/disables the cycle up count.
   //##ModelId=42015DEF007F
   static void setCycleUpCount(csc::UINT32* pBuf, csc::UINT32 uiRecCount,
       csc::UINT32 uiRecIndex, bool bEnable)
   {
        //  change bit 23 of the 13-th word
        if (bEnable)
        {
            pBuf[13 * uiRecCount + uiRecIndex]  |= 0x00800000;
        }
        else
        {
            pBuf[13 * uiRecCount + uiRecIndex]  &= 0xFF7FFFFF;
        }
   }

    //##Documentation
    //## Returns whether the cycle up count is enables.
   //##ModelId=42015DEF008C
   static bool getCycleUpCount(csc::UINT32* pBuf, csc::UINT32 uiRecCount,
       csc::UINT32 uiRecIndex)
        { return ((pBuf[13 * uiRecCount + uiRecIndex]  & 0x00800000) != 0); }


    //##Documentation
    //## Sets Fail Counter A enable bit.
   static void setFCAEnable(csc::UINT32* pBuf, csc::UINT32 uiRecCount, csc::UINT32 uiRecIndex, bool bEnable)
   {
        //  change bit 28 of the 8-th word
        if (bEnable)
        {
            pBuf[8 * uiRecCount + uiRecIndex]  |= 0x10000000;
        }
        else
        {
            pBuf[8 * uiRecCount + uiRecIndex]  &= 0xEFFFFFFF;
        }
   }

    //##Documentation
    //## Returns Fail Counter A enable bit.
   static bool getFCAEnable(csc::UINT32* pBuf, csc::UINT32 uiRecCount, csc::UINT32 uiRecIndex)
        { return ((pBuf[8 * uiRecCount + uiRecIndex]  & 0x10000000) != 0); }


};

*/
#endif /* CSCDPIN96SEQBUFFER_H_HEADER_INCLUDED */

