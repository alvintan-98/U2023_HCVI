//---------------------------------------------------------------------------

//*******************************************************************
//
// Revision Information:
//
//*******************************************************************
//
//	$Workfile: CDCPpmuCalMV.h $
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
// Description: This file describes PpmuMV calibration for DPIN128 board
//             
//
// 01/06/04 EG: Created
//

#ifndef __DCPPMUCALMV_H__
#define __DCPPMUCALMV_H__

#include "CDCCalCommon.h"

class CTaskBase;
class CSCDCCalUtil;


//---------------------------------------------------------------------------
// class CSCDCPpmuCalMV
//---------------------------------------------------------------------------
class CSCDCPpmuCalMV
{
public:
   CSCDCPpmuCalMV(TDpinCard* _dpin, CTaskBase *taskWrapper);
   //##ModelId=4011B7EF0156
   virtual ~CSCDCPpmuCalMV();
   bool Run();
   bool calibrate();
   bool verify(bool apply_offs_cor);
   void setTestMode(TTestMode mode);
private:
   //##ModelId=4011B7EF0160
    virtual void CalcGainOffsetCorrections();
   //##ModelId=4064B947020B
   TDpinCard       * dpin;
   //##ModelId=415DDC56021E
   CSCSDPIN96Nvm   * nvm;
   csc::UINT32
   //##ModelId=4011B7EF0035
          num_ch,
   //##ModelId=4011B7EF0053
   ALL_CH;
   //##ModelId=4011B7EF0070
   int                  ch;                     // used by the macro FOR_EACH_CH

   int selChnls;         //Number Of Selected Channels used by the macro FOR_EACH_SEL_CH


   //##ModelId=41069F8B016D
   int             numPEGrpCh;                  // num of ch wired together to one relay
   //##ModelId=41FA8A290200
   pate::VRangeSelect         VR;                     // current 'voltage' range
   //##ModelId=41FA8A290215
   pate::IRangeSelect         IR;                     // current 'current' range
   double               *DAC_CP1, *DAC_CP2;    // the found values by BS
   double               CP1, CP2, TP0, TP1, TP2;          // Cal/Test points per ...[volt_type][VR]
   //##ModelId=40184C7A0309
   pate::Level_Type           volt_type;
   double               *m1, *m2;
   double               *_min, *_max;
   //##ModelId=4011B7EF012E
   double               *gainMV;                // the calculated correction value for HW
   //##ModelId=4011B7EF0142
   double               *offsetMV;              // the calculated correction value for HW
   //##ModelId=415DDC570319
   bool                 *all_pass;
   //##ModelId=415DDC58005D
   bool                 f_calibrated;

   CTaskBase         *m_DCInterface;
   CSCDCCalUtil      *m_calUtil;
   std::stringstream  sout;

};
                                 
#endif // __DCPPMUCALMV_H__

