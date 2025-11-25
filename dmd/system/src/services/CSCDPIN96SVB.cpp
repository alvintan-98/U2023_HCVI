//**************************************************************
//
//  Revision Information:
//
//  $Revision: 1 $
//  $Date:  08/04/03 2:15p $
//  $Author:    sbaghdas $
//
//**************************************************************
//
//  $Workfile:   CSCDPIN96SVB.cpp $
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
//  Description:    SCAN Vector Block for DPIN96 ver 1
//
//--------------------------------------------------------------

#include "CSCDPIN96SVB.h"
using namespace csc;


void CSCDPIN96SVB::setScanData(csc::UINT32* buf, csc::UINT32 chainNum, 
         csc::UINT32 vectorNum, csc::UINT32 data)
{
    //one segment contains 8 words (72*3)/32
    //one word contains 9 (3 bit each) vectors + 5 bit tag

    UINT32* pos = buf + 1 + (chainNum * 8) +  (vectorNum / 9);
    UINT32 offset = 5 + 3*(vectorNum % 9);
    *pos = ((*pos) & ~(0x7 << offset)) | ((data & 0x7) << offset);
   
}

