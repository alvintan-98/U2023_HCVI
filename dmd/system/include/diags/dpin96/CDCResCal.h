#pragma once
//*******************************************************************
//
// Revision Information:
//
//*******************************************************************
//
//	$Workfile: CDCResCal.h $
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
// Description: This file describe Res calibration for DPIN128 board
//             
//
// 12/29/03 EG: Created
//

#ifndef __DCRESCAL_H__
#define __DCRESCAL_H__

#include <sstream>
#include "CDCCalCommon.h"
#include "CSCHP34401AMeter.h"

class CTaskBase;
class CSCDCCalUtil;


//---------------------------------------------------------------------------
// class CSCDCResCal
//---------------------------------------------------------------------------
class CSCDCResCal
{
public:
   CSCDCResCal(TDpinCard* _dpin, CSCHP34401AMeter *_extDMM, CTaskBase *task);
   ~CSCDCResCal();
   int calibrate(int&testID);
private:
   //##ModelId=4011B7EF016A
   double             R[8];
   //##ModelId=4064B948002B
   TDpinCard *dpin;
   //##ModelId=40184C7B008B
   CSCHP34401AMeter  *extDMM;

   CTaskBase         *m_DCInterface;
   CSCDCCalUtil      *m_calUtil;
   unsigned int       m_slot;
   std::stringstream  sout;
};

#endif  // __DCRESCAL_H__

