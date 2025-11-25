////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 2004 by LTX,                 //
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
// Author: Michael P. Bruno
// Module: EVc_TCalBoards.hxx
// Created: Sep 20, 2004
// Description:
//         Class definition for EVc_TesterBoards.
// History:
//            040920  -mpb- New!
//
//
////////////////////////////////////////////////////////////////////////////////////

#if !defined(EVC_TCALBOARDS_HXX)
#define EVC_TCALBOARDS_HXX

#include "tester_config.h"

class EVc_TesterBoards //Holds all tester board information
//struct EVc_TesterBoards //Holds all tester board information
{
   private:
      int32 pec_sn[EVc_MAX_GROUPS];
      tr_float_t pec_temp[EVc_MAX_GROUPS];
      evC_board_types_t boardType[EVc_MAX_GROUPS];
      int32 tmbd_sn;
      int32 facb_sn;

   public:
      int32 PEC_SN(int32 brdnum) { return (pec_sn[brdnum]); }
      void PEC_SN(int32 brdnum, int32 inval) { pec_sn[brdnum] = inval; }

      tr_float_t PEC_Temp(int32 brdnum) { return (pec_temp[brdnum]); }
      void PEC_Temp(int32 brdnum, int32 inval) { pec_temp[brdnum] = inval; }

      int32 TMBD_SN() { return tmbd_sn; }
      void TMBD_SN(int32 inval) { tmbd_sn = inval; }

      int32 FACB_SN() { return facb_sn; }
      void FACB_SN(int32 inval) { facb_sn = inval; }

      evC_board_types_t Board_Type(int32 brdnum) {return (boardType[brdnum]); }
      void Board_Type(int32 brdnum, evC_board_types_t inval) { boardType[brdnum] = inval; }

      EVc_TesterBoards();
};

#endif

