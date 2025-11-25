
//*******************************************************************
//
// Revision Information:
//
//*******************************************************************
//
//	$Workfile: CDCGndLevelCal.h $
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
// Description: This file describe GndLevel calibration for DPIN96 board
//
//
// 06/29/04 EG: Created
//

#ifndef __DCGNDLEVELCAL_H__
#define __DCGNDLEVELCAL_H__

#include "CDCCalCommon.h"

class CTaskBase;
class CSCDCCalUtil;

//---------------------------------------------------------------------------
// class CSCDCGndLevelCal
//---------------------------------------------------------------------------
//##ModelId=4106A43E004A
class CSCDCGndLevelCal
{
public:
   CSCDCGndLevelCal(TDpinCard* _dpin, CTaskBase *taskWrapper);
   //##ModelId=4106A4420353
   ~CSCDCGndLevelCal();
   //##ModelId=4106A4420354
   int Run(double * DUT_GND);
private:
   //##ModelId=4106A4420264
    TDpinCard *dpin;

   //##ModelId=4106A442028B
    int             ch;             // used by the macro FOR_EACH_CH

    int selChnls;         //Number Of Selected Channels used by the macro FOR_EACH_SEL_CH

   //##ModelId=4106A4420295
    int             numPEGrpCh;     // num of ch wired together to one relay
   //##ModelId=4106A44202A0
    csc::UINT32     ALL_CH;
   //##ModelId=4106A44202D2
    csc::UINT32     num_ch;
   //##ModelId=4106A4420304
    csc::UINT32     num_pate;

   CTaskBase         *m_DCInterface;
   CSCDCCalUtil      *m_calUtil;
   std::stringstream  sout;

};


#endif  // __DCGNDLEVELCAL_H__

