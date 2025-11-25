//******************************************************************************************
//
// Copyright (C) Trillium A Division of LTX 2006
//               ALL RIGHTS RESERVED
//
// Description: See Header file and notes below.
//
// Author:      Harrison Chu
// Module:      FX1_EMR.cxx
// Created:     August 21th, 2006
//

//******************************************************************************************

#include "EMR.hxx"

// Create diagnostic object and execute the test.

void ExecuteEMRTest(Vx6DiagContext& ctx)
{
   EMR diag(ctx);
   diag.ExecuteTest();
} // end void ExecuteEMRTest

void EMR::ExecuteTest()
{//void EMR::ExecuteTest()
   //boolean ExecStatus = TRUE;
   DiagLoaders        load;
   DiagNormalRun patternRun(PreExecMicroFlow, PostExecMicroFlow);
   Criteria.setAddressPresent();

   load.both(PatternFile, &pinInfo, TimingFile, NoMarkerCal);
   load.setSequence(SequenceTableName);
   initializeNormalRun(dlogModeEnum, patternRun);

   //UDIG port - make sure this bit is cleared;  only pin 0 was being set for some
   //reason and that causes this test to fail.
   tr_write_int( CBALL, ~0, 0x3, 0 );
   tr_write_int( DCLCR, ~0, 0x8, 0 );
   tr_write_int( CBALL, ~0, 0x2, 0 );

//check to see if the test works for first 30 addresses if not change to last
   if ((genericEnum1 == CpmTG4EMR_Even) ||
       (genericEnum1 == CpmTG3EMR_Even)   )
   { //if ((genericEnum1 = CpmTG4EMR_Even) || (genericEnum1 = CpmTG3EMR_Even))
      tr_write_int( CBALL, ~0, 0x3, 0 );
      for ( int addressEps = 0; addressEps < 32; addressEps++ )
      { // for ( int addressEps = 0; addressEps < 32; addressEps++ )
         tr_write_int( FATSPTR, ~0, 0x80 | (addressEps*2), 0);
         if (genericEnum1 == CpmTG4EMR_Even)
            tr_write_int( FATG34EV, ~0, 0xC00000, 0);
         else
            tr_write_int( FATG34EV, ~0, 0xC0, 0);
      } // for ( int addressEps = 0; addressEps < 32; addressEps )

      tr_write_int( CBALL, ~0, 0x2, 0 );

   }  //if ((genericEnum1 = CpmTG4EMR_Even) || (genericEnum1 = CpmTG3EMR_Even))

   if ((genericEnum1 == CpmTG4EMR_Odd) ||
       (genericEnum1 == CpmTG3EMR_Odd)   )
   { //if ((genericEnum1 = CpmTG4EMR_Odd) || (genericEnum1 = CpmTG3EMR_Odd))
      tr_write_int( CBALL, ~0, 0x3, 0 );
      for ( int addressEps = 0; addressEps < 32; addressEps++ )
      { // for ( int addressEps = 0; addressEps < 15; addressEps++ )
         tr_write_int( FATSPTR, ~0, 0x80 | (addressEps*2+1), 0);
         if (genericEnum1 == CpmTG4EMR_Odd)
            tr_write_int( FATG34EV, ~0, 0xC00000, 0);
         else
            tr_write_int( FATG34EV, ~0, 0xC0, 0);
      } // for ( int addressEps = 0; addressEps < 32; addressEps )

      tr_write_int( CBALL, ~0, 0x2, 0 );

   }  //if ((genericEnum1 = CpmTG4EMR_Odd) || (genericEnum1 = CpmTG3EMR_Odd))

   EVt_delay(1, "Delay added", __FILE__, __LINE__);   //WHY?????
   tr_write_int( TSSMODE, ~0, 3, 0);   //WHY?????

   /*ExecStatus =*/ patternRun.start(GenericInt);

   responseLogCheck(ExpectedFile, Head, pinInfo, Criteria, NumberOfTests, NumberOfFails, UseDataLogger);

   if ((genericEnum1 == CpmTG4EMR_Even) ||
       (genericEnum1 == CpmTG3EMR_Even)   )
   { //if ((genericEnum1 = CpmTG4EMR_Even) || (genericEnum1 = CpmTG3EMR_Even))
      tr_write_int( CBALL, ~0, 0x3, 0 );
      for ( int addressEps = 0; addressEps < 32; addressEps++ )
      { // for ( int addressEps = 0; addressEps < 32; addressEps++ )
         tr_write_int( FATSPTR, ~0, 0x80 | (addressEps*2), 0);
         if (genericEnum1 == CpmTG4EMR_Even)
            tr_write_int( FATG34EV, ~0, 0x800000, 0);
         else
            tr_write_int( FATG34EV, ~0, 0x80, 0);
      } // for ( int addressEps = 0; addressEps < 32; addressEps )
      tr_write_int( CBALL, ~0, 0x2, 0 );
   }  //if ((genericEnum1 = CpmTG4EMR_Even) || (genericEnum1 = CpmTG3EMR_Even))

   if ((genericEnum1 == CpmTG4EMR_Odd) ||
       (genericEnum1 == CpmTG3EMR_Odd)   )
   { //if ((genericEnum1 = CpmTG4EMR_Odd) || (genericEnum1 = CpmTG3EMR_Odd))
      tr_write_int( CBALL, ~0, 0x3, 0 );
      for ( int addressEps = 0; addressEps < 32; addressEps++ )
      { // for ( int addressEps = 0; addressEps < 32; addressEps++ )
         tr_write_int( FATSPTR, ~0, 0x80 | (addressEps*2+1), 0);
         if (genericEnum1 == CpmTG4EMR_Odd)
            tr_write_int( FATG34EV, ~0, 0x800000, 0);
         else
            tr_write_int( FATG34EV, ~0, 0x80, 0);
      } // for ( int addressEps = 0; addressEps < 32; addressEps )
      tr_write_int( CBALL, ~0, 0x2, 0 );
   } //if ((genericEnum1 = CpmTG4EMR_Odd) || (genericEnum1 = CpmTG3EMR_Odd))


}////void EMR::ExecuteTest()
