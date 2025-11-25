

//*******************************************************************
//
// Revision Information:
//
//*******************************************************************
//
//	$Workfile: CDCDmmLevelChar.h $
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
// Description: This file describes Vref calibration for 
//             
//
// 07/01/04 EG: Created
//

#ifndef __DCDMMLEVELCHAR_H__
#define __DCDMMLEVELCHAR_H__

#include "CDCCalCommon.h"

#include "CSCHP34401AMeter.h"
#include <string>

#include "dcTaskBase.h"


//---------------------------------------------------------------------------
// class CDCDmmLevelChar
//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
//##ModelId=4106A43D0342
class CSCDCDmmLevelChar
{
public:
   //##ModelId=4106A44200D2
   CSCDCDmmLevelChar(TDpinCard* _dpin, CSCHP34401AMeter *_extDMM, CTaskBase *dcInterface);
   //##ModelId=4106A44200F1
   CSCDCDmmLevelChar(TDpinCard* _dpin, CTaskBase *dcInterface);
   //##ModelId=4106A4420104
   ~CSCDCDmmLevelChar();
   //##ModelId=4106A442010E
   //int Run(double * DUT_GND);
   bool Run();
private:
   /*void custom_chart(const char *title, const double *y_data, const double *x_data, const int size, const double ymin, const double ymax,  const int xpoints);
   void custom_hist(const char *title, const double y_data[], const unsigned size);
   double _stdev(const double v[], const unsigned n) const;
   double _average(const double v[], const unsigned n) const;*/
private:
   //##ModelId=4106A4420122
    void Create(TDpinCard* _dpin, CSCHP34401AMeter* _extDMM, CTaskBase *dcInterface);
   //##ModelId=4106A441035D
   TDpinCard    *dpin;
   //##ModelId=4106A441037B
   CSCHP34401AMeter  *extDMM;
   //##ModelId=4106A4410399
   csc::UINT32  ALL_CH;
   //##ModelId=4106A44103CB
   csc::UINT32  num_ch;
   //##ModelId=4106A4420015
   csc::UINT32  num_pate;
   //##ModelId=4106A4420050
   int          ch;             // used by the macro FOR_EACH_CH
   //##ModelId=4106A442006E
   int          numPEGrpCh;     // num of ch wired together to one relay
   //##ModelId=4106A4420096
   bool         f_delete_extDMM;
   //##ModelId=4106A44200B4
   bool         f_dmdInitOK;
   //double       *x_data, *y_data;

   CTaskBase *m_dcInterface;
};         

#endif  // __DCDMMLEVELCHAR_H__

