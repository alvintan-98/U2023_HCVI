#pragma once
//*******************************************************************
//
// Revision Information:
//
//*******************************************************************
//
//	$Workfile: CDCVrefCal.h $
//
//-------------------------------------------------------------------
//
// Copyright (C) 2003 Credence Systems Corporation
//
// Version: 1.0
// 
// Date:	
// Author:  Emil Goranov 
//                                   
// Description: This file describes Vref calibration for DPIN128 board
//             
//
// 12/12/03 EG: Created
//

#ifndef __DCVREFCAL_H__
#define __DCVREFCAL_H__

#include <sstream>
#include "CDCCalCommon.h"

#include "CSCHP34401AMeter.h"

class CTaskBase;
class CSCDCCalUtil;


//---------------------------------------------------------------------------
// class CDCVrefCal
//---------------------------------------------------------------------------
//---------------------------------------------------------------------------


class CSCDCVrefCal
{
public:
   CSCDCVrefCal(TDpinCard* _dpin, CSCHP34401AMeter *_extDMM, CTaskBase *task);
   ~CSCDCVrefCal();
   //##ModelId=4011B7EF0229
   int calibrate(int& testID);
   int verify(const TVerify verifyint, int& testID);
   static const unsigned int MAX_TP = 32;

private:
   double CP1, CP2, TP0, TP1, TP2;
   double TP[MAX_TP];
   //##ModelId=4064B948013A
   TDpinCard *dpin;
   //##ModelId=40184C7B0140
   CSCHP34401AMeter  *extDMM;

   CTaskBase         *m_DCInterface;
   CSCDCCalUtil      *m_calUtil;
   unsigned int       m_slot;
   std::stringstream  sout;
   unsigned int       m_numTP;

};


#endif  // __DCVREFCAL_H__

