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
// Module:  levels_CkVrf.cxx
//
// Purpose: External functions for levels checker/verification.
//
// History:
//          070201 -mpb- Rev. 1.0  Created from levels_CkVrf.cxx.
//
////////////////////////////////////////////////////////////////////////////////////

#include <levels_funcs.hxx>
#include "diagMaxLineFilter.hxx"

// Put Unison header files after legacy Envision header files.  The Envision
// headers to not respect namespaces.
#include "dev/DcvApiDiagSupport.h"
#include "xs/XS_Utilities.h"  // For XS_VerifyPinGroup

using namespace LTXC;
using namespace DCV;
using namespace DCVAPI;

#if NO_LONGER_USED
float comp_search(const EV_Pgid &pin, int32 source, float startV, float stopV, float *results, boolean cal);

////********************************************************************////            
////*********************     Comparators  Start  **********************////
////********************************************************************//// 
static void GetFloat(const char *message)
{
   float buffer = 0.0;

   fprintf(stdout, message);
   fscanf(stdin,"%2.3f", &buffer);
   tb_setval = buffer;                   
}

static const char *BP_CMP1 = {
   " At breakpoint for Comparator High (CVH) / Comparator Low (CVL) Tests. This test is used\n\
  to test the comparators voltage trip point\n\n\
  Loop1 = Setect & Deselect Loop1 Button to set\n\
	  so user can manually step through all test values\n\
          This Loop rolls around."
};



static boolean LoopCMP1_a(int phase)
{
   static float *tb_measure = new float[tb_numPins];
   static int *tb_failInfo  = new int[tb_numPins];

   if ( phase == 1 ) {//button press
      if ( (tb_loop >= tb_looplimit) )
         tb_loop = 0;

      tb_setval = tb_CompStart + tb_step * tb_loop;
      tb_testPoint = tb_setval;

      tb_loop = tb_loop + 1;

      if ( tb_CVH )
         fprintf(stdout, "Channel %d CVH Comparator search between %2.4fV & %2.4fV  \n",tb_pinTC,tb_testPoint+0.5, tb_testPoint-0.5);
      else
         fprintf(stdout, "Channel %d CVL Comparator search between %2.4fV & %2.4fV  \n",tb_pinTC,tb_testPoint+0.5, tb_testPoint-0.5);                    

      if ( EVt_CONNECTED_TO_TESTER == FALSE )
         tb_measure[tb_pin_index]= tb_testPoint;

      tb_meas = tb_measure[tb_pin_index];

      fprintf(stdout, "Channel %d Expected = %2.4fV  measured %2.4fV with limits of %2.3fV & %2.3fV \n",tb_pinTC, tb_testPoint,tb_meas, tb_max_limit, tb_min_limit);  

   } else if ( phase == 0 ) {//button depresses
      tb_loop = tb_loop + 1;
      fprintf(stdout, "End  Loop2\n");
   } else { //while loop - continually running
   }
   return TRUE;
}



static evR_DiagLoopDef LoopDefsCMP1[] = {
   { "Loop1", LoopCMP1_a},
};
#endif

////********************************************************************////            
////*********************      Comparators(end)  ***********************////
////********************************************************************////            


tm_rslt CompTest(Opt_struct &Opt)
{
   tm_rslt Tst_result = NO_TEST;
   tm_rslt  tst_rslt = FAIL;
   EV_Pgid pin, test_pins = Opt.test_pins;
   XS_VerifyPinGroup(test_pins);

   struct TResult_struct {
      tm_rslt cvh;
      tm_rslt cvl;
   };
//   struct TResult_struct pin_result[3][MAX_TESTER_PINS_ARRAYSIZE];

   char datastr[1024];
   char bdname[16];
   unsigned const buflen = 64;
   char gbstr[buflen];
//   int numPins;
   int   pin_index = 0;
   int   looplimit = 0;
//   int   fail_cnt  = 0;
//   int   max_fail  = 50;
   int32 pinTC;
//   int32 thloop = ev_ts->UserConfig.test_head;
   int32 loop = 0;   
   int32 Tcl_MIN = 0;
   int32 Tch_MAX = 0;
//   float value[3][MAX_TESTER_PINS_ARRAYSIZE];
//   float expect[3][MAX_TESTER_PINS_ARRAYSIZE];
   float step      = 1.0;
//   float cvl_val   = 0.0;
//   float cvhval    = 0.0;
   float setval    = 0.0;
   float testPoint = 0.0;
//   float vervalue  = 0.0;
   float max_limit = 0.0;
   float min_limit = 0.0;
//   float addGain   = 1.0;
//   float CMPpt[2] = { Opt.comp_high_pt, Opt.comp_low_pt};

   float *measure = new float[MAX_TESTER_PINS_ARRAYSIZE];
   int *failInfo  = new int[MAX_TESTER_PINS_ARRAYSIZE];

   DCV_PlotFile *results = new DCV_PlotFile(Opt.generatePlotData);

//   BreakInTest *HO_Test;
//   BreakOnFail *HO_Error;
   DiagCriteriaFlt   Logger;
   // if ( Opt.showErrorAsPercent )  Logger.set(PercentError); // obsolete
   Logger.set(FloatFormat);
   Logger.setErrorPresent();
   Logger.setAttributeColumnTitle("test");
   Logger.setAttributeColumnWidth(20);
   Logger.setUnit("V");
   Logger.setDisableScaling(FALSE);
   Logger.setScale(DLOG_SCALE_AUTO);

//   tb_CVH = 1;//flag debug routine to tell it to use the CVH measure
//   tb_test_pins = test_pins;

   //0=FX 1=HV 2=HS 3=HD
   switch(Opt.boardType)
   {
      case Pec_FX:
      sprintf(bdname, "PECFX");
      Tcl_MIN = 0x0;
      Tch_MAX = 0xFFFF;
      break;
      case Pec_HV:
      sprintf(bdname, "PECHV");
      Tcl_MIN = 0x0;
      Tch_MAX = 0xFFFF;
      break;
      case Pec_HS:
      sprintf(bdname, "PECHS");
      Tcl_MIN = 0x0;
      Tch_MAX = 0xFFFF;
      break;
      case Pec_HD:
      sprintf(bdname, "PECHD");
      Tcl_MIN = 0x0;
      Tch_MAX = 0xFFFF;
      break;
   }

   // don't run if no pins are configured or LB status is not good
   if ( test_pins.NumPins() > 0 )
   {
      levels(test_pins, 0.0, 3.0, 1.0, 2.0, 10.0e-3, 10.0e-3, -10.0e-3, -10.0e-3, 1.5, TR_NO_FLOAT, TR_NO_FLOAT);

      write_int(PETCL, test_pins, Tcl_MIN);  
      write_int(PETCH, test_pins, Tch_MAX); 
      write_int(DCLCR, test_pins, 0xC000000); //disable clamps
      
      //  CVH 
      DiagMaxLineFilter::create()->reset();

      results->SetFileName("CVHError");
      results->SetPlotComment("CVHError");
      results->SetUnitsX("V");
      results->SetUnitsY("mV");

      if (Opt.Execution_Mode == Verification)
         sprintf(datastr, "Verify PEC CVH");
      else
         sprintf(datastr, "Check PEC CVH");

      Logger.displaySubTitle(datastr);
      Logger.setTestIDIncrement(0);
      Logger.setTestID(Logger.getTestID() + getTestID_Off(Opt.boardType));

      if ( (Opt.comp_num_pts > 0) && (Opt.comp_num_pts <= 500) ) {
         results->SetNumPts(Opt.comp_num_pts);
         looplimit = Opt.comp_num_pts;
         if ( Opt.comp_num_pts > 1 )
            step = ((Opt.comp_high_pt - Opt.comp_low_pt) / (Opt.comp_num_pts - 1));
         else
            step = 0;
      } else
         looplimit = 0;
//      tb_looplimit = looplimit;
//      tb_step = step;    
//      tb_CompStart = Opt.comp_high_pt; 

      if (!Opt.useSerialMeas)
      {
         pin_mode(test_pins, EV_DRIVER_ANRZ, EV_STROBE_NC, LOAD_OFF_PIN, __FILE__, __LINE__, FALSE );
         connect_pins(test_pins, DCL, 0.003, __FILE__, __LINE__, FALSE);
      }
      else
         tr_write_int(PEMODE, test_pins, 0x400, 0);  //Make sure loads are in 'normal' mode.

      set_pins(test_pins, LS_OFF, "", __FILE__, __LINE__ );

      //special_case_values is used for the HV card only due to the dual spec for this level. 
      //It is to test comparators at values with and without the transmission clamps enabled.
      float  special_case_values_cvh[4] = {reg_limits[R01PECVH+1].min_limit, 0.0, reg_limits[R01PECVH+1].max_limit, reg_limits[R01PECVH].max_limit};  

      for ( loop = 0; loop < looplimit; loop++ )
      { //loop
//         tb_loop = loop;
         setval = Opt.comp_low_pt + step * loop;
	 
	 if( (setval > OVI_MAX_VOLTAGE) && (Opt.useSerialMeas && (Opt.measInstr == MeasUsingPMU)) )  setval = OVI_MAX_VOLTAGE;
	 
	 if( (Opt.boardType == Pec_HV) && (looplimit == 4) && !(Opt.useSerialMeas && (Opt.measInstr == MeasUsingPMU)) ){//running special case
	    setval = special_case_values_cvh[loop];
	    if( (setval >= reg_limits[R01PECVH+1].min_limit) && (setval <= reg_limits[R01PECVH+1].max_limit) )
	       write_int(DCLCR, test_pins, 0x8000000);//enable clamps
	    else
	       write_int(DCLCR, test_pins, 0xC000000);//disable clamps
	 }

//         tb_CompStart = Opt.comp_low_pt; 
         sprintf(datastr,"CVH @ %4.2f V", setval);
         sprintf(gbstr, EV_NS(datastr));
         if (Opt.guardband < 100) {
            char gbstr2[buflen];
            snprintf(gbstr2, buflen, "%s  Guardband = %d%c", gbstr, Opt.guardband, 0x25);
            strncpy(gbstr, gbstr2, buflen);
         }
         Logger.setTarget( setval );
         Logger.setUpper( max_limit = setval + GetCompAcc(setval, Opt.guardband, Opt.boardType, Opt.Execution_Mode) );
         Logger.setLower( min_limit = setval - GetCompAcc(setval, Opt.guardband, Opt.boardType, Opt.Execution_Mode) );
//         tb_max_limit = max_limit;//TestBay Variable
//         tb_min_limit = min_limit;//TestBay Variable
         testPoint = setval;
//         tb_testPoint = testPoint;

         if ( EVt_CONNECTED_TO_TESTER == TRUE )
            CompMeas( 1/*CVH*/, testPoint, testPoint+0.5, testPoint-0.5, measure, failInfo, Opt);

         for ( pin_index = 0; pin_index < test_pins.NumPins(); pin_index++ )
         {
	    if ( tr_sp->reset_flag != EVs_RUN_MODE ){ if (results != NULL) delete results; delete [] failInfo; delete [] measure; return NO_TEST; }
            
            pin = test_pins.GetPgid(pin_index);
            pinTC = pin.GetTCNum();
//            tb_pinTC = pinTC;
//            tb_pin_index = pin_index;

            results->pin_passed[pinTC] = TRUE;
            results->expected[loop][0] = setval;
            if ( EVt_CONNECTED_TO_TESTER == FALSE )
               results->data[loop][pinTC] = setval;
            else
               results->data[loop][pinTC] =  measure[pin_index];//comp_search(pin, 1, Opt.CMPpt[loop] - 1.5, Opt.CMPpt[loop] + 1.5, 1);

            tst_rslt = PASS;
            if ( !Logger.between( pinTC, datastr, results->data[loop][pinTC], DLOG_SCALE_AUTO, gbstr ) )
            {
               Tst_result = tst_rslt = FAIL;
               results->pin_passed[pinTC] = FALSE;  
//               strcat(tb_DlogStr,datastr);strcat(tb_DlogStr, BP_CMP1);strcat(tb_DlogStr," - Halt On Error!");
//               HO_Error->create()->now(tb_DlogStr, LoopDefsCMP1, sizeof(LoopDefsCMP1)/sizeof(LoopDefsCMP1[0]));
//               tb_DlogStr[0]='\0';
            }
            else if ( Tst_result != FAIL )
            {
               Tst_result = PASS;
//               strcat(tb_DlogStr,datastr);strcat(tb_DlogStr, BP_CMP1);strcat(tb_DlogStr," - Halt On Test!");
//               HO_Test->create()->now(tb_DlogStr, LoopDefsCMP1, sizeof(LoopDefsCMP1)/sizeof(LoopDefsCMP1[0]));
//               tb_DlogStr[0]='\0';
            }
         }//pin_index

         Logger.incrementTestID(testPointInc);
      }//loop

      disconnect_pins(test_pins, DCL, 0.001, __FILE__, __LINE__, FALSE);

      if (Opt.generatePlotData != NO_FILE)
         results->GeneratePlotFiles();

      ////  CVL
//      tb_CVH = 0; //flag debug routine to tell it to use the CVL measure
      DiagMaxLineFilter::create()->reset();
      results->SetFileName("CVLError");
      results->SetPlotComment("CVLError");
      results->SetUnitsX("V");
      results->SetUnitsY("mV");

      if (Opt.Execution_Mode == Verification)
         sprintf(datastr, "Verify PEC CVL");
      else
         sprintf(datastr, "Check PEC CVL");

      Logger.displaySubTitle(datastr);
      Logger.setTestIDIncrement(0);
      Logger.setTestID(Logger.getTestID() + getTestID_Off(Opt.boardType));

      if ( (Opt.comp_num_pts > 0) && (Opt.comp_num_pts <= 500) )
      {
         results->SetNumPts(Opt.comp_num_pts);
         looplimit = Opt.comp_num_pts;
         if ( Opt.comp_num_pts > 1 )
            step = ((Opt.comp_high_pt - Opt.comp_low_pt) / (Opt.comp_num_pts - 1));
         else
            step = 0;
      } else
         looplimit = 0;

      if (!Opt.useSerialMeas)
	 connect_pins(test_pins, DCL, 0.003, __FILE__, __LINE__, FALSE);
      else
         tr_write_int(PEMODE, test_pins, 0x400, 0);  //Make sure loads are in 'normal' mode.
      write_int(DCLCR, test_pins, 0xC000000); //disable clamps

//          connect_pins(test_pins, DCL, 0.005);
//       }

      //special_case_values is used for the HV card only due to the dual spec for this level. 
      //It is to test comparators at values with and without the transmission clamps enabled.
      float special_case_values_cvl[4] = {reg_limits[R01PECVL+1].min_limit, 0.0, reg_limits[R01PECVL+1].max_limit, reg_limits[R01PECVL].max_limit};  

      for ( loop = 0; loop < looplimit; loop++ )
      {
//         tb_loop = loop;
         setval = Opt.comp_low_pt + step * loop;

	 if( (setval > OVI_MAX_VOLTAGE) && (Opt.useSerialMeas && (Opt.measInstr == MeasUsingPMU)) )  setval = OVI_MAX_VOLTAGE;

	 if( (Opt.boardType == Pec_HV) && (looplimit == 4) && !(Opt.useSerialMeas && (Opt.measInstr == MeasUsingPMU)) ){//running special case
	    setval = special_case_values_cvl[loop];
	    if( (setval >= reg_limits[R01PECVL+1].min_limit) && (setval <= reg_limits[R01PECVL+1].max_limit) )
	       write_int(DCLCR, test_pins, 0x8000000);//enable clamps
	    else
	       write_int(DCLCR, test_pins, 0xC000000);//disable clamps
	 }

//         tb_setval = setval; //TestBay Variable
         sprintf(datastr,"CVL @ %4.2f V", setval);
         sprintf(gbstr, EV_NS(datastr));
         if (Opt.guardband < 100) {
            char gbstr2[buflen];
            snprintf(gbstr2, buflen, "%s  Guardband = %d%c", gbstr, Opt.guardband, 0x25);
            strncpy(gbstr, gbstr2, buflen);
         }
         Logger.setTarget( setval );
         Logger.setUpper( max_limit = setval + GetCompAcc(setval, Opt.guardband, Opt.boardType, Opt.Execution_Mode) );
//         tb_max_limit = max_limit;//TestBay Variable
//         tb_min_limit = min_limit;//TestBay Variable
         Logger.setLower( min_limit = setval - GetCompAcc(setval, Opt.guardband, Opt.boardType, Opt.Execution_Mode) );


         testPoint = setval;

//         tb_testPoint = testPoint;
         if ( EVt_CONNECTED_TO_TESTER == TRUE )
            CompMeas(0/*CVL*/, testPoint, testPoint+0.5, testPoint-0.5, measure, failInfo, Opt);

         for ( pin_index = 0; pin_index < test_pins.NumPins(); pin_index++ )
         {
	    if ( tr_sp->reset_flag != EVs_RUN_MODE ){ if (results != NULL) delete results; delete [] failInfo; delete [] measure; return NO_TEST; }
            
//            tb_pin_index = pin_index;

            pin   = test_pins.GetPgid(pin_index); 
//            tb_pin = pin; //TestBay Variable
            pinTC = pin.GetTCNum();
//            tb_pinTC = pinTC; //TestBay Variable

            results->pin_passed[pinTC] = TRUE;
            results->expected[loop][0] = setval;
            if ( EVt_CONNECTED_TO_TESTER == FALSE )
               results->data[loop][pinTC] = setval;
            else
               results->data[loop][pinTC] =  measure[pin_index];
            tst_rslt = PASS;
            if ( !Logger.between( pinTC, datastr, results->data[loop][pinTC], DLOG_SCALE_AUTO, gbstr ) )
            {
               Tst_result = tst_rslt = FAIL;
//               strcat(tb_DlogStr,datastr);strcat(tb_DlogStr, BP_CMP1);strcat(tb_DlogStr," - Halt On Error!");
//               HO_Error->create()->now(tb_DlogStr, LoopDefsCMP1, sizeof(LoopDefsCMP1)/sizeof(LoopDefsCMP1[0]));
//               tb_DlogStr[0]='\0';
            }
            else
            {
               if ( Tst_result != FAIL )
                  Tst_result = PASS;

//               strcat(tb_DlogStr,datastr);strcat(tb_DlogStr, BP_CMP1);strcat(tb_DlogStr," - Halt On Test!");
//               HO_Test->create()->now(tb_DlogStr, LoopDefsCMP1, sizeof(LoopDefsCMP1)/sizeof(LoopDefsCMP1[0]));
//               tb_DlogStr[0]='\0';
            }
         }//pin_index

         Logger.incrementTestID(testPointInc);
      }// loop


      if (Opt.generatePlotData != NO_FILE)
         results->GeneratePlotFiles();

      pin_mode(test_pins, EV_DRIVER_ANRZ, EV_STROBE_NC, LOAD_OFF_PIN, __FILE__, __LINE__, FALSE );
      set_pins(test_pins, LS_OFF, "", __FILE__, __LINE__ );
      levels(test_pins, TR_NO_FLOAT, TR_NO_FLOAT, 1.0, 2.0, TR_NO_FLOAT, TR_NO_FLOAT,
             TR_NO_FLOAT, TR_NO_FLOAT, 0.0, TR_NO_FLOAT, TR_NO_FLOAT);                        

      //Make sure we open all the relays so as to not affect other tests.
      disconnect_pins(test_pins, PPMU, 0.001, __FILE__, __LINE__, FALSE);
      disconnect_pins(test_pins, DCL, 0.001, __FILE__, __LINE__, FALSE);
      write_int(DCLCR, test_pins, 0xC000000); //disable clamps
      
      Logger.displayFailPinList();
   }  //end pins>0

   delete [] failInfo;
   delete [] measure;
   if (results != NULL) delete results;

   return(Tst_result);
}  //end CompTest   

