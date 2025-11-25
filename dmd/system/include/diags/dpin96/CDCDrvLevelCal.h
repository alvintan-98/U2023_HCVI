//*******************************************************************
//
// Revision Information:
//
//*******************************************************************
//
//	$Workfile: CDCDrvLevelCal.h $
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
// Description: This file describe DrvLevel calibration for DPIN128 board
//
//
// 12/30/03 EG: Created
//

#ifndef __DCDRVLEVELCAL_H__
#define __DCDRVLEVELCAL_H__

#include "CDCCalCommon.h"

class CTaskBase;
class CSCDCCalUtil;

//---------------------------------------------------------------------------
// class CSCDCDrvLevelCal
//---------------------------------------------------------------------------
class CSCDCDrvLevelCal
{
public:
   CSCDCDrvLevelCal(TDpinCard* _dpin, CTaskBase *taskWrapper);
   //##ModelId=4029245C01D2
   ~CSCDCDrvLevelCal();
   bool Run();
   void setTestMode(TTestMode mode);
   void useCalValues(bool val);

private:
    bool calibrate(pate::Level_Type volt_type, int& testID);
    bool verify(pate::Level_Type volt_type, bool apply_offs_cor, int hdrflag = 0);
#if defined(DRIVER_CHAR)
    bool characterize(pate::Level_Type volt_type, bool apply_offs_cor);
#endif
   //##ModelId=4029245C01D4
    void MeasGain(double *m);
   //##ModelId=4029245C01F0
    void MeasOffset(double *DAC_CP);
   //##ModelId=4064B9460372
    TDpinCard *dpin;
   //##ModelId=415DDC4A00EA
    CSCSDPIN96Nvm   * nvm;
   //##ModelId=4029245C0060
    int             ch;             // used by the macro FOR_EACH_CH

    int selChnls;         //Number Of Selected Channels used by the macro FOR_EACH_SEL_CH

   //##ModelId=4092CE5100BC
    int             numPEGrpCh;     // num of ch wired together to one relay
   //##ModelId=41FA8A28014C
    pate::VRangeSelect    VR;             // current 'voltage' range
    double          *m1, *m2, *m3;  // for all ch
   //##ModelId=4029245C00F6
    csc::UINT16     *gain;          // the calculated correction value for HW for all ch
   //##ModelId=4029245C010B
    csc::UINT16     *offset;        // the calculated correction value for HW for all ch
   //##ModelId=4029245C0128
   double      *DAC_CP1;
   //##ModelId=41FA8A280160
   pate::Level_Type volt_type;
   //##ModelId=4029245C013C
   double    *DAC_CP2;
   //##ModelId=415DDC4A013A
   bool      *all_pass;
   double    *_min, *_max;
   //##ModelId=415DDC4B00B9
   bool      f_calibrated;
   //##ModelId=4029245C0151
   csc::UINT32 ALL_CH;
   //##ModelId=4029245C016F
   csc::UINT32 num_ch;
   //##ModelId=4029245C0197
   csc::UINT32 num_pate;
   //##ModelId=4029245C0088
   double CP1;
   //##ModelId=4029245C0092
   double CP2;
   //##ModelId=4029245C00B0
   double TP0;
   //##ModelId=415DDC4B01DB
   double TP1;
   //##ModelId=415DDC4B02FE
   double TP2;

   CTaskBase         *m_DCInterface;
   CSCDCCalUtil      *m_calUtil;
   std::stringstream  sout;

};


#endif  // __DCDRVLEVELCAL_H__

