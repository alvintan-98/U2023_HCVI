
//*******************************************************************
//
// Revision Information:
//
//*******************************************************************
//
//	$Workfile: CDCPpmuCalFI.h $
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
// Description: This file describe PpmuCalFI calibration for DPIN96 board
//
//
// 07/21/04 EG: Created
//

#ifndef __PPMUCALFI_H__
#define __PPMUCALFI_H__

#include "CDCCalCommon.h"

class CTaskBase;
class CSCDCCalUtil;

//---------------------------------------------------------------------------
// class CSCDCPpmuCalFI
//---------------------------------------------------------------------------
class CSCDCPpmuCalFI
{
public:
   CSCDCPpmuCalFI(TDpinCard* _dpin, CTaskBase *taskWrapper);
   //##ModelId=4106A44301F6
   ~CSCDCPpmuCalFI();
   bool Run();
   void setTestMode(TTestMode mode);
private:
    void MeasurePoints(double *iLow, double *iHigh);

   void Adc2SH(int ch);

   //##ModelId=4106A442039A
    TDpinCard *dpin;
   //##ModelId=415DDC530039
    CSCSDPIN96Nvm   * nvm;

   //##ModelId=4106A44203C1
    int             ch;             // used by the macro FOR_EACH_CH

    int selChnls;         //Number Of Selected Channels used by the macro FOR_EACH_SEL_CH

   //##ModelId=4106A44203D5
    int             numPEGrpCh;     // num of ch wired together to one relay
   //##ModelId=41FA8A290021
    pate::IRangeSelect    IR;             // current 'current' range
    double          *m1, *m2, *m3;  // for all ch
   //##ModelId=4106A443005D
    double     *gain;          // the calculated correction value for HW for all ch
   //##ModelId=4106A4430085
    double     *offset;        // the calculated correction value for HW for all ch
    double          *offset_per_chan;

   //##ModelId=4106A44300B6
   double      *DAC_CP1;
   //##ModelId=415DDC530088
   bool        *all_pass;
   double      *_min_offset_per_ch,  *_max_offset_per_ch;
   double      *_min_gain_per_ch,    *_max_gain_per_ch;
   double      *_min_imeas_err_per_ch,    *_max_imeas_err_per_ch;

   //##ModelId=41FA8A29003E
   pate::Level_Type volt_type;

   //##ModelId=4106A44300F2
   double *DAC_CP2;

   //##ModelId=4106A4430107
   csc::UINT32 ALL_CH;

   //##ModelId=4106A4430139
   csc::UINT32 num_ch;

   //##ModelId=4106A4430175
   csc::UINT32 num_pate;
   //##ModelId=4106A44301A6
   double CP1;

   //##ModelId=4106A44301C4
   double CP2;

   //##ModelId=4106A44301D8
   double TP0;

   CTaskBase         *m_DCInterface;
   CSCDCCalUtil      *m_calUtil;
   std::stringstream  sout;

};


#endif  // __PPMUCALFI_H__

