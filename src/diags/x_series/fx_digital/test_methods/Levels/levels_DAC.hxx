////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 2007 by LTX,                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX reserves all rights, title and interest with respect to copying,        //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
//
// Module:  levels_DAC.hxx
//
// Purpose: Class definition for PecHV_DacInfo
//
// History:
//          070611 -mpb- Rev. 1.0  Created.
//
////////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation 2007
//               ALL RIGHTS RESERVED
//

#if !defined(LEVELS_DAC_HXX)
#define LEVELS_DAC_HXX

#include "tester_config.h"
               
enum DAC_Info
{
   EVc_OffDAC_Gain,
   EVc_OffDAC_Offset,
   EVc_GainDAC_Gain,
   EVc_GainDAC_Offset,
   EVc_max_DAC_Info
};

enum DAC_Cal_Info
{
   EVc_OffDAC_Info,
   EVc_GainDAC_Info
};

class PecHV_DacInfo
{
   private:
      struct dacInfo
      {
         double OffDAC_Gain;
         double OffDAC_Offset;
         double GainDAC_Gain;
         double GainDAC_Offset;
      };

      double *DAC_Cal[PINS_PER_TPA][4][EVc_max_DAC_Info];

   public:

      PecHV_DacInfo();
      ~PecHV_DacInfo();
};
#endif
