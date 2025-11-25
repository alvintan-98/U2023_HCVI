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
// Description: This file describe CmpLevelParallel calibration for 
//             
//
// 01/02/04 EG: Created
//

#ifndef __CSCDCMPLEVELCALPARALLEL_H__
#define __CSCDCMPLEVELCALPARALLEL_H__

#include "CDCCalCommon.h"
#include "/vobs/dmd/system/include/diags/dpin96/CSPEUtil.h"
#include <string>


//---------------------------------------------------------------------------
// class CSCDCCmpLevelCalParallel
//---------------------------------------------------------------------------
//##ModelId=4011B7EB006B
class CSCDCCmpLevelCalParallel : public SPETest
{
public:
   //##ModelId=4011B7ED0384
   CSCDCCmpLevelCalParallel(SPEController * ctrl, TDpinCard* _dpin);
   //##ModelId=4011B7ED038E
   virtual ~CSCDCCmpLevelCalParallel();
   //##ModelId=4011B7ED038F
   int DCCmpCal();
private:
   //##ModelId=4011B7ED0390
   virtual int _DCCmpCal(pate::VRangeSelect VR, pate::Level_Type volt_type);
   //##ModelId=4011B7ED03AC
   double *BSCmpCal(pate::Level_Type volt_type, pate::VRangeSelect vr,
                    double _lo, double _hi, double _lsb, double *mid);
   //##ModelId=4011B7ED03DE
   TBSWhatNext BSWhatNext(const csc::UINT32 ch);
   //##ModelId=4011B7EE0000
   void MeasGain(double *m);
   //##ModelId=4011B7EE0014
   void MeasOffset(double *DAC_CP);
   //##ModelId=4064B94601EB
   TDpinCard *dpin;
   double       *lo, *hi;       // for all ch
   //##ModelId=4011B7ED0244
   bool         *done;          // for all ch
   //##ModelId=4011B7ED024F
   csc::UINT16  *gain;          // the calculated correction value for HW (for all ch)
   //##ModelId=4011B7ED026D
   csc::UINT16  *offset;        // the calculated correction value for HW (for all ch)
   //##ModelId=4011B7ED028A
   double       *m1;    // for all ch
   //##ModelId=4011B7ED029E
   double       *m2;    // for all ch
   csc::UINT32
   //##ModelId=4011B7ED02A9
   num_ch,
   //##ModelId=4011B7ED02C7
   ALL_CH;
   //##ModelId=4011B7ED02E4
   int          ch;             // used by the macro FOR_EACH_CH
   //##ModelId=41FA8A28003D
   pate::VRangeSelect VR;  // current voltage range
   double       CP1, CP2, TP0;          // Cal/Test points per ...[volt_type][VR]
   double       *DAC_CP1, *DAC_CP2;    // the found values by BS (for all ch)
   //##ModelId=40184C790337
   pate::Level_Type   volt_type;
   //##ModelId=4011B7ED0370
   double       *cmpOut;
   csc::UINT32  BS_CMP_READ_SAMPLES;
   double       BS_PDF_LO;
   double       BS_PDF_HI;
};


#endif  //__CSCDCMPLEVELCALPARALLEL_H__
