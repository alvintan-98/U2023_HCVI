#pragma once
//*******************************************************************
//
// Revision Information:
//
//*******************************************************************
//
//	$Workfile: CDCAdcCal.h $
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
// Description: This file describe ADC calibration 
//             
//
// 12/12/03 EG: Created 
//

#ifndef __DCADCCAL_H__
#define __DCADCCAL_H__

#include <sstream>
#include "CDCCalCommon.h"

class CTaskBase;
class CSCDCCalUtil;


//---------------------------------------------------------------------------
// class CDCAdcCal
//---------------------------------------------------------------------------
//##ModelId=4011B7EA03DB


class CSCDCAdcCal
{
public:
   CSCDCAdcCal(TDpinCard* _dpin, CTaskBase *task);
   ~CSCDCAdcCal();
   //##ModelId=4011B7ED00DB
   int calibrate(int&testID);
   //##ModelId=4011B7ED00DC
//   double *verify(const TVerify verify);
   int verify(const TVerify verify, int& testID);
   int measureGnd(const TVerify verify, int& testID);
   static const unsigned int MAX_TP = 32;
private:
   //##ModelId=4011B7ED00E5
   double measAdc(bool printHeaders = true);
   double CP1, CP2, TP0, TP1, TP2;
   double TP[MAX_TP];
   unsigned int m_numTP;
   //##ModelId=4064B9450244
   TDpinCard *dpin;

   CTaskBase     *m_DCInterface;
   CSCDCCalUtil  *m_calUtil;
   unsigned int  m_slot;
   std::stringstream  sout;

};


#endif  // __DCADCCAL_H__

