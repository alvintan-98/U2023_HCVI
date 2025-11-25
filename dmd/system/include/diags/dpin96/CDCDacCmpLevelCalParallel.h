//*******************************************************************
//
// Revision Information:
//
//*******************************************************************
//
//	$Workfile: CSCDCCmpLevelCalParallel.h $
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
// Description: This file describe CmpLevelParallel calibration for DPIN128 board
//             
//
// 01/02/04 EG: Created
//

#ifndef __CSCDDACCMPLEVELCALPARALLEL_H__
#define __CSCDDACCMPLEVELCALPARALLEL_H__

#include "CDCCalCommon.h"

class CTaskBase;
class CSCDCCalUtil;

//---------------------------------------------------------------------------
// class CSCDCDacCmpLevelCalParallel
//---------------------------------------------------------------------------
//##ModelId=4106A43D02E8
class CSCDCDacCmpLevelCalParallel
{
public:
   CSCDCDacCmpLevelCalParallel
       (TDpinCard* _dpin, CTaskBase *taskWrapper, TTestMode mode);
   //##ModelId=4106A4410275
   virtual ~CSCDCDacCmpLevelCalParallel();
   bool Run();
private:
   bool DCCmpCal();
   bool verify(pate::Level_Type volt_type, bool apply_offs_cor, bool f_disp = false, int hdrflag = 0);
   bool diag(pate::Level_Type volt_type, int& testID);

   virtual bool _DCCmpCal(pate::VRangeSelect VR, pate::Level_Type volt_type, unsigned int call_count_index);
   //##ModelId=4106A44102A8
   double *BSCmpCal(pate::Level_Type volt_type, pate::VRangeSelect vr,
                    double _lo, double _hi, double _lsb, double *mid);
   //##ModelId=4106A44102F8
   TBSWhatNext BSWhatNext(const csc::UINT32 ch);
   //##ModelId=4106A441030C
   void MeasGain(double *m);
   //##ModelId=4106A441032A
   void MeasOffset(double *DAC_CP);
   //##ModelId=4106A4400383
   TDpinCard        *dpin;
   //##ModelId=415DDC45027E
   CSCSDPIN96Nvm    *nvm;
   double           *lo, *hi;       // for all ch
   bool             *done, *pass;   // for all ch
   //##ModelId=415DDC460011
   bool             *all_pass;
   //##ModelId=4106A44003CA
   csc::UINT16      *gain;          // the calculated correction value for HW (for all ch)
   //##ModelId=4106A441000A
   csc::UINT16      *offset;        // the calculated correction value for HW (for all ch)
   double           *m1, *m2, *m3;  // for all ch
   csc::UINT32
   //##ModelId=4106A4410096
   num_ch,
   //##ModelId=4106A44100C8
   ALL_CH;
   //##ModelId=4106A4410103
   int          ch;                  // used by the macro FOR_EACH_CH

   int selChnls;         //Number Of Selected Channels used by the macro FOR_EACH_SEL_CH

   //##ModelId=41FA8A2800A1
   pate::VRangeSelect VR;  // current voltage range
   double       CP1, CP2, TP0, TP1, TP2; // Cal/Test points per ...[volt_type][VR]
   double       *DAC_CP1, *DAC_CP2;      // the found values by BS (for all ch)
   //##ModelId=41FA8A2800B5
   pate::Level_Type   volt_type;
   //##ModelId=4106A4410243
   double       *cmpOut;
   double       *_min, *_max;
   //##ModelId=415DDC470208
   bool         f_calibrated;
   csc::UINT32  BS_CMP_READ_SAMPLES;
   double       BS_PDF_LO;
   double       BS_PDF_HI;

   CTaskBase         *m_DCInterface;
   CSCDCCalUtil      *m_calUtil;
   std::stringstream  sout;

};


#endif  //__CSCDDACCMPLEVELCALPARALLEL_H__
