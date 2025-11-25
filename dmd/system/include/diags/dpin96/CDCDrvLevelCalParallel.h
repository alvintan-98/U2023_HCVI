//*******************************************************************
//
// Revision Information:
//
//*******************************************************************
//
//	$Workfile: CSCDCDrvLevelCalParallel.h $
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
// Description: This file describe DrvLevelParallel calibration for DPIN128 board
//             
//
// 01/05/04 EG: Created
//

#ifndef __CSCDCDRVLEVELCALPARALLEL_H__
#define __CSCDCDRVLEVELCALPARALLEL_H__

#include "CDCCalCommon.h"

class CTaskBase;
class CSCDCCalUtil;


//---------------------------------------------------------------------------
// class CSCDCDrvLevelCalParallel
//---------------------------------------------------------------------------
class CSCDCDrvLevelCalParallel
{
public:
   CSCDCDrvLevelCalParallel(TDpinCard* _dpin, CTaskBase *taskWrapper);
   //##ModelId=4029245C03B3
   virtual ~CSCDCDrvLevelCalParallel();
   //##ModelId=415DDC500124
   bool Run();
   void setTestMode(TTestMode mode);
   void useCalValues(bool val);
private:
   bool DCDrvCal();
   virtual bool _DCDrvCal(pate::VRangeSelect VR, pate::Level_Type volt_type, unsigned int call_count_index);
   bool verify(pate::Level_Type volt_type, bool apply_offs_cor, bool f_disp = false, int hdrflag = 0 );
   bool diag(pate::Level_Type volt_type, int& testID);

   //##ModelId=40EB4546004C
   bool w_setVolt(const csc::UINT32 grpID, const pate::Level_Type level_type, 
                  const double range, const double value);

   //##ModelId=4029245C03D1
   double *BSDrvCal(pate::Level_Type volt_type, pate::VRangeSelect vr,
                    double _lo, double _hi, double _lsb, double *mid);
   //##ModelId=4029245D0025
   TBSWhatNext BSWhatNext(const csc::UINT32 ch);
   //##ModelId=4029245D0039
   void MeasGain(double *m);
   //##ModelId=4029245D0044
   void MeasOffset(double *DAC_CP);

   //##ModelId=41FA8A2801E2
   pate::Level_Type m_volt_type;


   //##ModelId=4064B947008E
   TDpinCard        *dpin;
   //##ModelId=415DDC4D030C
   CSCSDPIN96Nvm    *nvm;
   double       *lo, *hi;       // for all ch
   //##ModelId=4029245C024A
   bool         *done;          // for all ch
   //##ModelId=415DDC4D0351
   bool         *pass;          // for all ch
   //##ModelId=415DDC4E0095
   bool         *all_pass;
   //##ModelId=4029245C0260
   csc::UINT16  *gain;          // the calculated correction value for HW (for all ch)
   //##ModelId=4029245C0274
   csc::UINT16  *offset;        // the calculated correction value for HW (for all ch)
   //##ModelId=4029245C0291
   double       *m1;    // for all ch
   //##ModelId=4029245C02A5
   double       *m2;    // for all ch
   //##ModelId=415DDC4E01C2
   double       *m3;    // for all ch
   //##ModelId=4064B94700C0
   csc::UINT32
   //##ModelId=4011B7EE0296
   //##ModelId=4029245C02BA
   //##ModelId=41FA8A280200
   num_ch,
   //##ModelId=4011B7EE02B4
   //##ModelId=4029245C02D8
   //##ModelId=41FA8A28021E
   ALL_CH;
   //##ModelId=4029245C02F5
   int          ch;             // used by the macro FOR_EACH_CH

   int selChnls;         //Number Of Selected Channels used by the macro FOR_EACH_SEL_CH
   
   //##ModelId=41FA8A280245
   pate::VRangeSelect VR;  // current voltage range
   double       CP1, CP2, TP0, TP1, TP2;          // Cal/Test points per ...[volt_type][VR]
   double       *DAC_CP1, *DAC_CP2;    // the found values by BS (for all ch)
   //##ModelId=4029245C038B
   double       *cmpOut;
   double       *_min, *_max;
   //##ModelId=415DDC4F03CC
   bool         f_calibrated;
   csc::UINT32  BS_CMP_READ_SAMPLES;
   double       BS_PDF_LO;
   double       BS_PDF_HI;

   CTaskBase         *m_DCInterface;
   CSCDCCalUtil      *m_calUtil;
   std::stringstream  sout;

};


#endif  // __CSCDCDRVLEVELCALPARALLEL_H__

