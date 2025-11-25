//*******************************************************************
//
// Revision Information:
//
//*******************************************************************
//
//	$Workfile: CDCLevelFV16Cal.h $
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
// Description: This file describe LevelFV16 calibration for DPIN96 board
//             
//
// 11/08/04 EG: Created
//

#ifndef __DCLEVELFV16CAL_H__
#define __DCLEVELFV16CAL_H__

#include "CDCCalCommon.h"

class CTaskBase;
class CSCDCCalUtil;

//---------------------------------------------------------------------------
// class CSCDCLevelFV16Cal
//---------------------------------------------------------------------------
class CSCDCLevelFV16Cal
{
public:
   CSCDCLevelFV16Cal(TDpinCard* _dpin, CTaskBase *taskWrapper);
   ~CSCDCLevelFV16Cal();
   bool Run();
   void setTestMode(TTestMode mode);
private:
    bool calibrate(pate::Level_Type volt_type);
    bool verify(pate::Level_Type volt_type, bool apply_offs_cor, int hdrflag = 0 );
    void MeasGain(double *m);
    void MeasOffset(double *DAC_CP);
    TDpinCard *dpin;
    CSCSDPIN96Nvm   * nvm;
    int             ch;             // used by the macro FOR_EACH_CH
    int selChnls;         //Number Of Selected Channels used by the macro FOR_EACH_SEL_CH
    int             numPEGrpCh;     // num of ch wired together to one relay
    pate::VRangeSelect    VR;             // current 'voltage' range
    double          *m1, *m2, *m3;  // for all ch
    csc::UINT16     *gain;          // the calculated correction value for HW for all ch
    csc::UINT16     *offset;        // the calculated correction value for HW for all ch
   double      *DAC_CP1;
   pate::Level_Type volt_type;
   double    *DAC_CP2;
   bool      *all_pass;
   double    *_min, *_max;
   bool      f_calibrated;
   csc::UINT32 ALL_CH;
   csc::UINT32 num_ch;
   csc::UINT32 num_pate;
   double CP1;
   double CP2;
   double TP0;
   double TP1;
   double TP2;

   CTaskBase         *m_DCInterface;
   CSCDCCalUtil      *m_calUtil;
   std::stringstream  sout;

};


#endif  // __DCLEVELFV16CAL_H__

