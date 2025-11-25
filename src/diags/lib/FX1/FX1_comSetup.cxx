//
// Copyright (C) Trillium A Division of LTX 2005
//               ALL RIGHTS RESERVED
//
// Author: Harrison Chu
// Module: FX1_comSetup.cxx
// Created: Apr 11, 2005
// Description:
//

#include "diagCriteria.hxx"
#include "diagLoaders.hxx"
#include "verilogSim.hxx"

// Display boards being tested.

void displayBoards(DCV::DiagCriteriaInt& Criteria)
{
   int     BoardIndex;
   int     serialNo = 0;
  
   Criteria.printf("\nPECVX Boards Under Test:\n\n");

   for (BoardIndex = 0; BoardIndex < NoPexBoardsPerHead; BoardIndex++)
   {
      if (tr_sp->reset_flag != EVs_RUN_MODE)
         return;
      if (ev_ts->GetBdStatus(EVb_PECFX, ~0, BoardIndex) == INSTALLED)
      {
	 serialNo = diagUseHW() ? ev_ts->GetBdSerialNo(EVb_PECFX, 0, BoardIndex) : PEXBID * 10000 + BoardIndex;
	 Criteria.printf("%02i-PECFX  Pins %04i-%04i  Serial #%04i\n", BoardIndex, BoardIndex*16, BoardIndex*16+15, serialNo);
      }  //  if (ev_ts->GetUserBdStatus(PEXBID, ~0, BoardIndex) == INSTALLED)
   }  //  for (BoardIndex = 0; BoardIndex < NoPexBoardsPerHead; BoardIndex++)
}  //   void displayBoards()

 void resetRegistersMode()
{
   int Err;

   tr_read_int(TPA_0, PSTT, ~0, &Err);

   tr_write_int(CBALL,   ~0,          3, 0);              
   tr_write_int(FAFMTMD, ~0, 0x0020002F, 0);              //  IO = ON ;  DATA HI          
   tr_write_int(FAFMTMD, ~0, 0x0020002B, 0);              //  IO = ON ;  DATA LO          
   tr_write_int(FAFMTMD, ~0, 0x00200022, 0);              //  IO = OFF ; DATA = FORCE OFF
   tr_write_int(FAFMTMD, ~0, 0x00200020, 0);              //  IO & DATA = FORCE OFF      
   tr_write_int(CBALL, ~0,            2, 0);
}

 void unMask()
{
    tr_write_int(CBALL,   ~0,          3, 0);              
    tr_write_int(FAPFM, ~0,   0xAAAAAAAA, 0);              
    tr_write_int(CBALL, ~0,            2, 0);
}

 void restoredMask()
{
    tr_write_int(CBALL,   ~0,          3, 0);              
    tr_write_int(FAPFM, ~0,   0xFFFFFFFF, 0);              
    tr_write_int(CBALL, ~0,            2, 0);
}

 void cleanupbeforeleavingTM()
{  
   resetRegistersMode();
   restoredMask();
   tr_write_int(CLKSEL,  ~0, Clk0, 0);
//   system_reset((ev_RTLS_sys_resources)(RESET_DCV));
   clearPatternTimingfileNames();
}


// Local Variables:
// c-file-style: "Ellemtel"
// mode: c++
// End:
