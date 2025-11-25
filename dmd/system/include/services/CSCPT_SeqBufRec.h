#ifndef CSCPT_SEQBUFREC_H_HEADER_INCLUDED
#define CSCPT_SEQBUFREC_H_HEADER_INCLUDED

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
//  $Workfile:   CSCPT_SeqBufRec.h $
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

#include <string>
#include "CSCBasicTypes.h"

//##Documentation
//## URAM field object for DPIN96.
class CSCPT_SeqBufRec
{
  public:
    //##Documentation
    //## Sets vector start address field.
   static void setAddr(csc::UINT32** pBuf, csc::UINT32 uiRecIndex, csc::UINT32 uiAddr)
        { pBuf[9][uiRecIndex] = (pBuf[9][uiRecIndex] & 0xE0000000) | (uiAddr & 0x1FFFFFFF); }
//        { pBuf[9][uiRecIndex] = (pBuf[9][uiRecIndex] & 0xC0000000) | (uiAddr & 0x3FFFFFFF); }

    //##Documentation
    //## Returns vector start address field.
   static csc::UINT32 getAddr(csc::UINT32** pBuf, csc::UINT32 uiRecIndex)
        { return pBuf[9][uiRecIndex] & 0x1FFFFFFF; }
//        { return pBuf[9][uiRecIndex] & 0x3FFFFFFF; }

    //##Documentation
    //## Sets address no increment bit value.
   static void setNoIncAddr(csc::UINT32** pBuf, csc::UINT32 uiRecIndex, bool bSet)
   { 
        if (bSet)
        {
            pBuf[9][uiRecIndex] |= 0x40000000; 
        }
        else
        {
            pBuf[9][uiRecIndex] &= 0xBFFFFFFF; 
        }
    }

    //##Documentation
    //## Returns address no increment bit value.
    static bool getNoIncAddr(csc::UINT32** pBuf, csc::UINT32 uiRecIndex)
    {
        return ((pBuf[9][uiRecIndex] & 0x40000000) != 0); 
    }

    //##Documentation
    //## Set start field.
   static void setVecStart(csc::UINT32** pBuf, csc::UINT32 uiRecIndex, bool bSet)
        { 
            if (bSet) 
                pBuf[9][uiRecIndex] |= 0x80000000; 
            else
                pBuf[9][uiRecIndex] &= 0x7FFFFFFF; 
        }

    //##Documentation
    //## Returns start bit value.
   static bool getVecStart(csc::UINT32** pBuf, csc::UINT32 uiRecIndex)
        { return ((pBuf[9][uiRecIndex] & 0x80000000) != 0); }

    //##Documentation
    //## Sets cycle count.
   static void setCycleCount(csc::UINT32** pBuf, csc::UINT32 uiRecIndex, csc::UINT32 uiCycleCount)
        { pBuf[10][uiRecIndex] = uiCycleCount; }

    //##Documentation
    //## Returns cycle count.
   static csc::UINT32 getCycleCount(csc::UINT32** pBuf, csc::UINT32 uiRecIndex)
        { return pBuf[10][uiRecIndex]; }

    //##Documentation
    //## Sets stop bit.
   static void setStopBit(csc::UINT32** pBuf, csc::UINT32 uiRecIndex, bool bStop)
   {
        //  change bit 12 of the 7-th word
        if (bStop) 
            pBuf[7][uiRecIndex]  |= 0x00001000;
        else
            pBuf[7][uiRecIndex]  &= 0xFFFFEFFF;
   }

    //##Documentation
    //## Returns whether the stop bit is set.
   static bool getStopBit(csc::UINT32** pBuf, csc::UINT32 uiRecIndex)
        { return ((pBuf[7][uiRecIndex]  & 0x00001000) != 0); }

    //##Documentation
    //## Sets opcode bits.
   static void setOPC(csc::UINT32** pBuf, csc::UINT32 uiRecIndex, csc::UINT32 uiValue)
        { pBuf[0][uiRecIndex] = (pBuf[0][uiRecIndex] & 0x1FFFFFFF) | (uiValue << 29); }

    //##Documentation
    //## Returns opcode bits.
   static csc::UINT32 getOPC(csc::UINT32** pBuf, csc::UINT32 uiRecIndex)
        { return (pBuf[0][uiRecIndex] >> 29); }


    //##Documentation
    //## Sets LVM enable bit.
   static void setLVMEnable(csc::UINT32** pBuf, csc::UINT32 uiRecIndex, bool bEnable)
   {
        //  change bit 8 of the 8-th word
        if (bEnable)
        {
            pBuf[8][uiRecIndex]  |= 0x00000100;
        }
        else
        {
            pBuf[8][uiRecIndex]  &= 0xFFFFFEFF;
        }
   }

    //##Documentation
    //## Returns whether the LVM enable bit is set.
   static bool getLVMEnable(csc::UINT32** pBuf, csc::UINT32 uiRecIndex)
        { return ((pBuf[8][uiRecIndex]  & 0x00000100) != 0); }

    //##Documentation
    //## Sets LVM branch condition.
   static void setLVMBranch(csc::UINT32** pBuf, csc::UINT32 uiRecIndex, bool bEnable)
   {
        //  change bit 26 of the 11-th word
        if (bEnable)
        {
            pBuf[11][uiRecIndex]  |= 0x04000000;
        }
        else
        {
            pBuf[11][uiRecIndex]  &= 0xFBFFFFFF;
        }
   }

    //##Documentation
    //## Returns whether the LVM branch condition is set.
   static bool getLVMBranch(csc::UINT32** pBuf, csc::UINT32 uiRecIndex)
        { return ((pBuf[11][uiRecIndex]  & 0x04000000) != 0); }

    //##Documentation
    //## Enables/disables the LVM cycle counter.
   static void setLVMCounter(csc::UINT32** pBuf, csc::UINT32 uiRecIndex, bool bEnable)
   {
        //  change bit 29 of the 11-th word
        if (bEnable)
        {
            pBuf[11][uiRecIndex]  |= 0x20000000;
        }
        else
        {
            pBuf[11][uiRecIndex]  &= 0xDFFFFFFF;
        }
   }

    //##Documentation
    //## Returns whether the LVM cycle counter is enables.
   static bool getLVMCounter(csc::UINT32** pBuf, csc::UINT32 uiRecIndex)
        { return ((pBuf[11][uiRecIndex]  & 0x20000000) != 0); }

    //##Documentation
    //## Enables/disables the Error Catch Ram.
   static void setECREnable(csc::UINT32** pBuf, csc::UINT32 uiRecIndex, bool bEnable)
   {
        //  change bit 31 of the 11-th word
        if (bEnable)
        {
            pBuf[11][uiRecIndex]  |= 0x80000000;
        }
        else
        {
            pBuf[11][uiRecIndex]  &= 0x7FFFFFFF;
        }
   }

    //##Documentation
    //## Returns whether the Error Catch Ram is enables.
   static bool getECREnable(csc::UINT32** pBuf, csc::UINT32 uiRecIndex)
        { return ((pBuf[11][uiRecIndex]  & 0x80000000) != 0); }

    //##Documentation
    //## Enables/disables the cycle up count.
   static void setCycleUpCount(csc::UINT32** pBuf, csc::UINT32 uiRecIndex, bool bEnable)
   {
        //  change bit 23 of the 13-th word
        if (bEnable)
        {
            pBuf[13][uiRecIndex]  |= 0x00800000;
        }
        else
        {
            pBuf[13][uiRecIndex]  &= 0xFF7FFFFF;
        }
   }

    //##Documentation
    //## Returns whether the cycle up count is enables.
   static bool getCycleUpCount(csc::UINT32** pBuf, csc::UINT32 uiRecIndex)
        { return ((pBuf[13][uiRecIndex]  & 0x00800000) != 0); }

    //##Documentation
    //## Sets LVM bit in algorithmic mode.
   static void setLVMBit(csc::UINT32** pBuf, csc::UINT32 uiRecIndex, csc::Channel channel, bool bValue)
   {
       if (channel < 32)
       {
           if (bValue)
           {
               pBuf[9][uiRecIndex] |= (1 << channel);
           }
           else
           {
               pBuf[9][uiRecIndex] &= (~(1 << channel));
           }
       }
       else
       {
           if (bValue)
           {
               pBuf[10][uiRecIndex] |= (1 << (channel - 32));
           }
           else
           {
               pBuf[10][uiRecIndex] &= (~(1 << (channel - 32)));
           }
       }
   }
           
    //##Documentation
    //## Returns LVM bit in algorithmic mode.
   static bool getLVMBit(csc::UINT32** pBuf, csc::UINT32 uiRecIndex, csc::Channel channel)
   {
       if (channel < 32)
       {
           return ((pBuf[9][uiRecIndex] & (1 << channel)) != 0);
       }
       else
       {
           return ((pBuf[10][uiRecIndex] & (1 << (channel - 32))) != 0);
       }
   }

    //##Documentation
    //## Sets branch address.
   static void setBranchAddr(csc::UINT32** pBuf, csc::UINT32 uiRecIndex, csc::UINT32 uiBranchAddr)
        { pBuf[0][uiRecIndex]  = (pBuf[0][uiRecIndex] & 0xFFF000FF) | ((uiBranchAddr & 0xFFF) << 8); }

    //##Documentation
    //## Returns branch address.
   static csc::UINT32 getBranchAddr(csc::UINT32** pBuf, csc::UINT32 uiRecIndex)
        { return ((pBuf[0][uiRecIndex] >> 8) & 0xFFF); }



    //##Documentation
    //## Sets FailCounter A enable bit.
   static void setFCAEnable(csc::UINT32** pBuf, csc::UINT32 uiRecIndex, bool bEnable)
   {
        //  change bit 8 of the 8-th word
        if (bEnable)
        {
            pBuf[8][uiRecIndex]  |= 0x10000000;
        }
        else
        {
            pBuf[8][uiRecIndex]  &= 0xEFFFFFFF;
        }
   }

    //##Documentation
    //## Returns FailCounter A enable bit.
   static bool getFCAEnable(csc::UINT32** pBuf, csc::UINT32 uiRecIndex)
        { return ((pBuf[8][uiRecIndex]  & 0x10000000) != 0); }

};

#endif /* CSCPT_SEQBUFREC_H_HEADER_INCLUDED */

