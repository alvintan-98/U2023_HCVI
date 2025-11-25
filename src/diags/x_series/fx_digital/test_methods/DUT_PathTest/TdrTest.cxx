//******************************************************************************
//
//  Module : TdrTest.cxx
//  Purpose: Source file for TdrTest
//
//  2011/04/20  -mpb-  Created from original test case
//
//******************************************************************************

// IMPORT LIBRARIES ************************************************************

#include "TdrTest.hxx"
#include "include/etic/EVe_TestPins.hxx"
#include "include/etic/EVe_VoltagePs.hxx"
#include "include/etic/EVe_WriteFloat.hxx"
#include "include/gpib.hxx"
#include "include/etic/EVe_VXControl.hxx"
#include "include/hp34401a.hxx"
#include "include/etic/EVe_WriteInt.hxx"
#include "include/etic/EVe_VoltageAdc.hxx"
#include "include/etic/EVe_VoltageCalibrator.hxx"
#include "include/etic/EVe_VoltagePmu.hxx"
#include "include/hp3458a.hxx"
#include "include/etic/BaseEtic.hxx"
#include "include/etic/EVe_TestPinType.hxx"
#include "TdrTest.mid"

#include "diagCriteria.hxx"

#if !defined(TDR_FUNC_HXX)
#include <tdr_func.hxx>
#endif
// Put Unison header files after legacy Envision header files.  The Envision
// headers to not respect namespaces.
#include "dev/DcvApiDiagSupport.h"
#include "support_lib/include/xs/XS_Utilities.h"  // For XS_VerifyPinGroup


using namespace LTXC;
using namespace DCV;
using namespace DCVAPI;

static char msgBuff [1024];
void TdrTest::setupTask(evc_Pgid inpTestPins)
{



	    //set up test input parameters
	 	XS_VerifyPinGroup (inpTestPins);
		Test_Pins = inpTestPins;
		 AnalysisArgs = SWITCH_ON;

		bool tmpBool = false;
		if(DiagSupportAPI::GetCharParameter("HaltOnTest", tmpBool)) HaltOnTest= tmpBool;
			else	HaltOnTest= false;
		tmpBool = false;
		if(DiagSupportAPI::GetCharParameter("DLogRawMeas", tmpBool)) DLogRawMeas= tmpBool;
			else	DLogRawMeas= false;
		if(DiagSupportAPI::GetCharParameter("DLogRawLevelsMeas", tmpBool)) DLogRawLevelsMeas= tmpBool;
			else	DLogRawLevelsMeas= false;
		if(DiagSupportAPI::GetCharParameter("RunShmoo", tmpBool)) RunShmoo= tmpBool;
			else	RunShmoo= false;
		if(DiagSupportAPI::GetCharParameter("PlotTransitions", tmpBool)) PlotTransitions= tmpBool;
			else	PlotTransitions = false;
		if(DiagSupportAPI::GetCharParameter("PlotGrid", tmpBool)) PlotGrid= tmpBool;
			else	PlotGrid= false;
		if(DiagSupportAPI::GetCharParameter("UseShmooSettings", tmpBool)) UseShmooSettings= tmpBool;
			else	UseShmooSettings= false;
		if(DiagSupportAPI::GetCharParameter("DumpPF_Matrix", tmpBool)) DumpPF_Matrix= tmpBool;
			else	DumpPF_Matrix = false;
		if(DiagSupportAPI::GetCharParameter("DoRepeats", tmpBool)) DoRepeats= tmpBool;
			else	DoRepeats= false;

		int t_int;
		if(DiagSupportAPI::GetCharParameter("ShmooTimeSteps",  t_int))  ShmooTimeSteps= t_int;
			else	ShmooTimeSteps= 50;
		if(DiagSupportAPI::GetCharParameter("ShmooVoltSteps", t_int)) ShmooVoltSteps= t_int;
			else	ShmooVoltSteps= 50;
		if(DiagSupportAPI::GetCharParameter("NumRepeats", t_int)) NumRepeats= t_int;
			else	NumRepeats= 100;

		double t_Float;
		if(DiagSupportAPI::GetCharParameter("ShmooTimeStart", t_Float)) ShmooTimeStart = t_Float;
			else	ShmooTimeStart = 1e-9;
		if(DiagSupportAPI::GetCharParameter("ShmooTimeStop", t_Float)) ShmooTimeStop = t_Float;
			else	ShmooTimeStop= 60e-9;
		if(DiagSupportAPI::GetCharParameter("ShmooVoltStart", t_Float)) ShmooVoltStart = t_Float;
			else	ShmooVoltStart = 0;
		if(DiagSupportAPI::GetCharParameter("ShmooVoltStop", t_Float)) ShmooVoltStop = t_Float;
			else	ShmooVoltStop = 3.0;

}
//------------------------------------------------------------------------------
tm_rslt TdrTest::Execute( void )
{
//   TimeCalSearchOptions::create()->SetUseCalibratedValues(TRUE);  //Set flag to run searches calibrated
   TimeCalSearchOptions::create()->SetUseCalibratedValues(FALSE);  //Reset flag to run searches calibrated
   TimeCalSearchOptions::create()->SetPatternTimeout(1e-3);

   BreakOnFail *BOF;
   BreakInTest *BIT;
   DiagCriteriaFlt diagDLog;

   //EVt_global_result = NO_TEST;
   int TotalTests = 0;
   int TotalFails = 0;

   //Minimum and maximum one-way length from the DCL node to the pogo pin - used in standard cal only
   double EVc_MIN_DCL_POGO_LENGTH = 1.2e-9;
   double EVc_MAX_DCL_POGO_LENGTH = 3.5e-9;
   //19.19375 is MAX RTD.  Default used in TCal is 6.4nS (0x200 or 3.2nS + default of 3.2nS)
   const double EVc_MAX_DCL_SOCKET_LENGTH = 12e-9;

   int32 sstatus = 0, sstatus2 = 0;
   int32 channel, chancnt;
   int32 dcl_condition;
   EV_Pgid temp_pin;

   reg_names smkr = TGR2;
   reg_names vmkr = PECVH;

   //double user_lb_offset[PINS_PER_TPA];   //Holds the loadboard offset for each pin
   //double Rdclclose_delta[PINS_PER_TPA];  //Holds repeatablility data
   double temp_search_result, volt_search_result;
   double temp_search_fall;
   //boolean use_user_offset[PINS_PER_TPA], load_from_file[PINS_PER_TPA];
   int32 cnt;
   int32 hw_baseline = ev_ts->UserConfig.GetBaseline();
   double compare_tweak = 0.375;  //375mV to add to result of CVH search
   double upper_CVH_limit = 2.0;  //Upper limit of level search
   double expected_CVH    = 1.5;
   double lower_CVH_limit = 1.0;  //Lower limit of level search
   double period = 100e-9;
   double T_IO = 312.5e-12;
   double T_25 = period / 4;
   double T_50 = period / 2;
   double T_75 = T_25 + T_50;
   double lb_search_rise[2][PINS_PER_TPA];

   double dvl_Val = 0.0;
   double dvh_Val = 3.0;
   double factor_12_5 = (dvh_Val - dvl_Val) / 8;  //12.5% of whole voltage swing or 25% of rising incident
   double factor_25   = (dvh_Val - dvl_Val) / 4;  //25% of whole voltage swing
   double factor_50   = (dvh_Val - dvl_Val) / 2;  //50% of whole voltage swing
   double factor_75   = dvh_Val - factor_25;      //75% of whole voltage swing
   double factor_87_5 = dvh_Val - factor_12_5;    //87.5% of whole voltage swing or 75% of falling incident
   double cal_PT_25_Incident_Rise = factor_12_5;
   double cal_PT_75_Incident_Rise = factor_50 - factor_12_5;
   double cal_PT_25_Incident_Fall = dvh_Val - factor_12_5;
   double cal_PT_75_Incident_Fall = factor_50 + factor_12_5;
   double cal_PT_25_Reflected_Rise = factor_50 + factor_12_5;
   double cal_PT_75_Reflected_Rise = dvh_Val - factor_12_5;
   double cal_PT_25_Reflected_Fall = factor_50 - factor_12_5;
   double cal_PT_75_Reflected_Fall = dvl_Val + factor_12_5;
   double cal_PT_25   = factor_25;
   double cal_PT_75   = dvh_Val - factor_25;
   double rf_VSwing   = cal_PT_75_Incident_Rise - cal_PT_25_Incident_Rise;

//   printf("DVL val = %f\n", dvl_Val);
//   printf("DVH val = %f\n", dvh_Val);
//   printf("25 RISE Incident cal point = %fV\n", cal_PT_25_Incident_Rise);
//   printf("75 RISE Incident cal point = %fV\n", cal_PT_75_Incident_Rise);
//   printf("25 FALL Incident cal point = %fV\n", cal_PT_25_Incident_Fall);
//   printf("75 FALL Incident cal point = %fV\n", cal_PT_75_Incident_Fall);
//   printf("25 RISE Reflected cal point = %fV\n", cal_PT_25_Reflected_Rise);
//   printf("75 RISE Reflected cal point = %fV\n", cal_PT_75_Reflected_Rise);
//   printf("25 FALL Reflected cal point = %fV\n", cal_PT_25_Reflected_Fall);
//   printf("75 FALL Reflected cal point = %fV\n", cal_PT_75_Reflected_Fall);
//   printf("VSwing for rise/fall measurements = %fV\n", rf_VSwing);

   /*for (cnt = 0; cnt < PINS_PER_TPA; cnt++)
   {
      use_user_offset[cnt] = FALSE;
      load_from_file[cnt] = FALSE;
      user_lb_offset[cnt] = 0.0;
   }*/

   levels(Test_Pins, 0, 3.0, -1.0, -1.0, 0, 0, 0, 0, 0, -1.25, 3.5);  //Initial levels setup

   EVt_delay(10e-3, NULL, __FILE__, __LINE__);
   setRTD(Test_Pins, 0x1200);  //Reset RTD

   LoadPat();

   LoadPeriod(period);

   //TDR to open socket
   int32 measnum = 0;
   int32 maxmeas = 1;

   ReloadTDR_Timing(Test_Pins, T_IO, T_25, T_50, T_75);
   if (TR_DEBUG(TIMING_CAL, BIT_30, FALSE))
      EV_BreakPoint("After timing load");

//      pin_mode(Test_Pins, EV_DRIVER_NC, EV_STROBE_NC, LOAD_ON_PIN, __FILE__, __LINE__, FALSE );
//      pin_mode(Test_Pins, EV_DRIVER_NC, EV_STROBE_NC, NO_TERMINATION, __FILE__, __LINE__, FALSE );
//      pin_mode(Test_Pins, EV_DRIVER_NC, EV_STROBE_NC, VTERM_PIN, __FILE__, __LINE__, FALSE );
   pin_mode(Test_Pins, EV_DRIVER_NC, EV_STROBE_NC, LOAD_VTT, __FILE__, __LINE__, FALSE );

   tr_write_int(FAFMTMD, Test_Pins, FORCE_ON_LO, 0);  //Force all channels ON and LOW
   setRelays(~0, 2, TRUE);  //Open all DCL relays

   diagDLog.displayTestTitle("PECHS Cable Check");
//   diagDLog.printf("Checking PECHS cables using TDR\n\n");

   int32 test_id_save = diagDLog.getTestID();
   int32 pinCnt;
   diagDLog.setTestIDIncrement(0);

   for (dcl_condition = 0; dcl_condition < 2; dcl_condition++)
   {
      //0 = Incident Edge, 1 = Reflected Edge

      if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)0);

      pinCnt = 0;

      if (dcl_condition == 0)
         diagDLog.printf("Measuring Incident Edge\n");
      else
         diagDLog.printf("Measuring Reflected Edge\n");

      for (chancnt = 0; chancnt < Test_Pins.NumPins(); chancnt++)
      {
         if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)0);

         temp_pin = Test_Pins.GetPgid(chancnt);
         channel = temp_pin.GetTCNum();

         if (ev_ts->UserConfig.FX_BoardChan_Map[channel] != EVb_PECHS)
            continue;

         diagDLog.setTestID(test_id_save);

         tr_write_int(FAFMTMD, temp_pin, FORCE_CLEAR, 0);  //Clear force low on drive
         setRelays(~channel, 3);  //Close DCL relay

         lb_search_rise[dcl_condition][channel] = -999;           // initialize.

//=======================================================================

         if (dcl_condition == 1)  //Reflected edge
         {
            if ((pinCnt % PINS_PER_FARM) == 0)
               diagDLog.printf(".");

//            tr_write_float(PECVH, ~channel, 1.875, 0);  //Make length measurement at the ideal 25% of the reflected edge.
            tr_write_float(PECVH, ~channel, cal_PT_25_Reflected_Rise, 0);  //Make length measurement at the ideal 25% of the reflected edge.

            EVt_delay(10e-3, NULL, __FILE__, __LINE__);

            if (TR_DEBUG(TIMING_CAL, BIT_30, FALSE))
               EV_BreakPoint("LB_Offset -- Before Initial Reflected Edge Time_Search");

            //First rising search at 25% of reflected rising edge
            temp_search_result = CalibrationSearch(channel, smkr, CAL_TIMESET, FALSE,
                                                   T_50 + 5e-9, T_25 - 5e-9,
                                                   FALSE, &sstatus);

            if (sstatus)
            {
               printf ("Dut Length Channel %d, Initial Reflected Edge time search failed\n", channel);

               BOF->create()->now("Timing Calibration -- Halt On Error in LB Length Measurement - Reflected Edge 25% Rising - time search failed");
            }
            else if (DLogRawMeas)
               printf("Channel %4d  Initial Rising Reflected Edge Search = %fnS\n", channel, temp_search_result*1e9);

//=======================================================================

            //For the reflected edge search we want to make sure we take into account
            //variations in the user loadboard impeadance.  To do this we need to measure
            //the level of the reflection.  First get a measured point at 62.5% of the
            //waveform.  Then we set up the compare time to me the first measurement - 750pS
            //and perform a level search at this point to find the plateau level.  Next we
            //set the compare level to this point and perform another time search with this
            //new level and the result  as our reflected edge mesaurement.

            if (TR_DEBUG(TIMING_CAL, BIT_30, FALSE))
               EV_BreakPoint("LB_Offset -- After Initial Reflected Edge Time_Search");

            //NEW - characterize plateau at several different spots
            int timeStep = 0;
            double searchTime = temp_search_result - 750e-12;  //Start off 750pS back
            double initLevVal = 0;
            double maxLevDev = -999.0;
            double minLevDev = 999.0;
            double levDiff, levVarMax;
            //boolean levFail = FALSE;

            do
            {
               //levFail = FALSE;

               //Set compare marker to the first search value - step
               LoadTiming(temp_pin, 0,
                          -1, -1,
                          -1, -1,
                          -1, -1,
                          -1, -1,
                          -1, -1,
                          searchTime, -1,  //SEARCH marker
                          -1, -1,
                          -1, -1);

               if (TR_DEBUG(TIMING_CAL, BIT_30, FALSE))
                  EV_BreakPoint("LB_Offset -- Before Search_CVH");

               //Find new level and add 12.5% of the 1.5V to 3V transition (375mV) to it.
               if (EVt_CONNECTED_TO_TESTER == FALSE)
                  volt_search_result = 0.0;
               else
                  volt_search_result = CalibrationSearch(channel, PECVH, CAL_TIMESET, FALSE,
                                                         1.0, 2.1,
                                                         FALSE, &sstatus);

               levVarMax = 0.08;  //Was 0.07 - try to get a better Cpk

               if (ev_ts->UserConfig.FX_BoardChan_Map[channel] == EVb_PECFX2)
                  levVarMax = 0.1;  //Guesstamate
               else if (ev_ts->UserConfig.FX_BoardChan_Map[channel] == EVb_PECFX)
                  levVarMax = 0.2;  //Guesstamate

               diagDLog.setLower(-levVarMax);
               diagDLog.setUpper(levVarMax);

               if (timeStep == 0)
               {
                  initLevVal  = volt_search_result;
                  levDiff = 0.0;
               }
               else
               {
                  levDiff = volt_search_result - initLevVal;

                  if (levDiff > maxLevDev)
                     maxLevDev = levDiff;
                  if (levDiff < minLevDev)
                     minLevDev = levDiff;
               }

               if (sstatus)
                  printf ("Dut Length Channel %d, CVH search failed\n", channel);
               else
               {
//                     if ((volt_search_result > (initLevVal + levVarMax)) || (volt_search_result < (initLevVal - levVarMax)))
//                  if ((levDiff > levVarMax) || (levDiff < -levVarMax))
//                     printf("-F- level delta of %fmV out of spec @ time %fnS! (initial level %fV, meas %fV)\n",
//                            levDiff * 1e3, searchTime * 1e9, initLevVal, volt_search_result);
                  if (DLogRawLevelsMeas)
                     printf("Channel %4d Level Search Delta = %fmV @ %fnS (raw search = %fV)\n",
                            channel, levDiff * 1e3, searchTime * 1e9, volt_search_result);
               }

               char dlogMsg[64];
               sprintf(dlogMsg, "Channel %d PECHS Cable Test", channel);

               TotalTests++;

               if (!diagDLog.between(channel, "Level Search Delta ", levDiff, dlogMsg))
                  TotalFails++;

               timeStep++;

               if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)0);

               //Decrement searchTime in 50pS steps
               searchTime -= 50e-12;

            } while (searchTime > (lb_search_rise[0][channel] + 2.0e-9));

            volt_search_result += compare_tweak;  //Add in CVH adjustment

           sprintf(msgBuff,"Channel %4d min level diff = %fmV, max level diff = %fmV\n",
                     channel, minLevDev * 1e3, maxLevDev * 1e3);
            diagDLog.dlog_printf(msgBuff);
            if (DLogRawMeas)
               printf("Channel %4d New Compare Level = %fV, diff = %fmV\n", channel, volt_search_result, (volt_search_result - 1.875) * 1000);

            if (TR_DEBUG(TIMING_CAL, BIT_30, FALSE))
               EV_BreakPoint("LB_Offset -- After Search_CVH");

            tr_write_float(PECVH, ~channel, volt_search_result, 0);  //Program new level
            EVt_delay(1e-3, NULL, __FILE__, __LINE__);

            //===============================================================================
            //Rerun the time search at the new level and store this value
            lb_search_rise[dcl_condition][channel] = CalibrationSearch(channel, smkr, CAL_TIMESET, FALSE,
                                                                       T_50 + 5e-9, T_25 - 5e-9,
                                                                       FALSE, &sstatus);

            if (sstatus)
            {
               printf ("Dut Length Channel %d, remeasure rising edge time search failed\n", channel);
//               DLOG->HaltOnError("Timing Calibration -- Halt On Error in LP Length Measurement - Reflected Edge - time search failed");
            }

            if (sstatus)
               printf ("Dut Length Channel %d, time search failed\n", channel);
            else
            {
            	sprintf(msgBuff,"Channel %4d  LB Length Measurement - Rising Reflected Edge = %fnS\n", channel, lb_search_rise[dcl_condition][channel] * 1e9);
            	diagDLog.dlog_printf(msgBuff);
            }
            if (TR_DEBUG(TIMING_CAL, BIT_30, FALSE))
               EV_BreakPoint("LB_Offset -- After Secondary Reflected Edge Time_Search");

            pinCnt++;
         }

//=======================================================================

         else  //Incident edge
         {
            if (TR_DEBUG(TIMING_CAL, BIT_30, FALSE))
               EV_BreakPoint("LB_Offset -- Before Incident Edge Time_Search");

            tr_write_float(PECVH, ~channel, cal_PT_25_Incident_Rise, 0);  //Make first measurement at 25% of the incident rising edge.
            EVt_delay(1e-3, NULL, __FILE__, __LINE__);

            for (measnum = 0; measnum < maxmeas; measnum++)
            {
               lb_search_rise[dcl_condition][channel] = CalibrationSearch(channel, smkr, CAL_TIMESET, FALSE,
                                                                          T_50 + 10e-9, T_25 - 5e-9,
                                                                          FALSE, &sstatus);

            }

            if (sstatus || sstatus2)
            {
               if (sstatus)
                  printf ("Dut Length Channel %d, Incident Edge time search failed\n", channel);
               else if (sstatus2)
                  printf ("Dut Length Channel %d, Incident Edge time search (falling) failed\n", channel);

               BOF->create()->now("Timing Calibration -- Halt On Error in LB Length Measurement - Incident Edge - time search failed");
            }
            else
            {
               sprintf(msgBuff,"Channel %4d  LB Length Measurement - Rising Incident Edge = %fnS\n", channel, lb_search_rise[dcl_condition][channel] * 1e9);
               diagDLog.dlog_printf(msgBuff);
               BIT->create()->now("Timing Calibration -- Halt On Test in LB Length Measurement - Incident Edge - After time search");
            }

            if (TR_DEBUG(TIMING_CAL, BIT_30, FALSE))
               EV_BreakPoint("LB_Offset -- After Incident Edge Time_Search");
         }

         if (TR_DEBUG(TIMING_CAL, BIT_30, FALSE))
            EV_BreakPoint("LB_Offset -- After Time_Search");

/***********************************************************************************************/

         if ((dcl_condition == 1) && RunShmoo)
         {

            if (UseShmooSettings)
               RunShmooPlot(channel, /*TGR2,*/
                            ShmooVoltSteps, ShmooVoltStart, ShmooVoltStop,
                            ShmooTimeSteps, ShmooTimeStart, ShmooTimeStop,
                            0, EVc_USE_CVH, PlotTransitions, PlotGrid, DumpPF_Matrix);
            else
               RunShmooPlot(channel, /*TGR2,*/
                            50, -100e-3, 3.5,
                            100, lb_search_rise[dcl_condition][channel] - 2e-9, lb_search_rise[dcl_condition][channel] + 15e-9,
                            0, EVc_USE_CVH, PlotTransitions, PlotGrid, DumpPF_Matrix);
         }

/***********************************************************************************************/

         tr_write_int(FAFMTMD, temp_pin, FORCE_ON_LO, 0);  //For pin back to inactive state.
         setRelays(~channel, 2);  //Open DCL relay
      }  //Pin Loop
   }  //for dcl_condition

   char  path[256] = "";                                // Buffer for VFiles
   for (chancnt = 0; chancnt < Test_Pins.NumPins(); chancnt++)
   {
      if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)0);

      temp_pin = Test_Pins.GetPgid(chancnt);
      channel = temp_pin.GetTCNum();

      if (ev_ts->UserConfig.FX_BoardChan_Map[channel] != EVb_PECHS)
         continue;

      sprintf(msgBuff,"Channel %3d measured length = %fnS\n",
                 channel, ((lb_search_rise[1][channel] - lb_search_rise[0][channel]) / 2) * 1e9);
        diagDLog.dlog_printf(msgBuff);
   }  //Pin Loop

//===============================================
//===============================================
//===============================================

   diagDLog.displayFailPinList();

   diagDLog.displayTestSummary();

   TimeCalSearchOptions::create()->SetUseCalibratedValues(TRUE);  //Set flag to run searches calibrated
   tm_rslt testResult = TotalTests <= 0 ? NO_TEST : TotalFails <= 0 ? PASS : FAIL;

   //EVt_TM_RETURN(EVt_global_result, EVt_result_colors);  //  Returns to Test Indicator Box in upper right corner
   return  testResult;
} // TdrTest::Execute */


//------------------------------------------------------------------------------
void TdrTest::MakeReady( EVt_MethodStages  )
{
} // TdrTest::MakeReady */

//------------------------------------------------------------------------------
void TdrTest::StartUp( void )
{
} // TdrTest::StartUp */

//------------------------------------------------------------------------------
boolean TdrTest::ParamCheck( void )
{
   return(( boolean )TRUE );  // default return; need to be replaced by programmer
} // TdrTest::ParamCheck */

//------------------------------------------------------------------------------
evm_ReturnValue TdrTest::RTParamCheck( boolean &result )
{
   result = (( boolean )TRUE );  // default result; need to be replaced by programmer
   return ( 0 );  // default return; need to be replaced by programmer
} // TdrTest::RTParamCheck */

//------------------------------------------------------------------------------
void TdrTest::Reset( void )
{
} // TdrTest::Reset */

//------------------------------------------------------------------------------
void TdrTest::Release( void )
{
} // TdrTest::Release */

//------------------------------------------------------------------------------
void TdrTest::Help( void )
{
} // TdrTest::Help */

//------------------------------------------------------------------------------
void TdrTest::ProgramLoad( void )
{
} // TdrTest::ProgramLoad */

//------------------------------------------------------------------------------
void TdrTest::ProgramUnLoad( void )
{
} // TdrTest::ProgramUnLoad */

//------------------------------------------------------------------------------
void TdrTest::ProcessStart( void )
{
} // TdrTest::ProcessStart */

//------------------------------------------------------------------------------
void TdrTest::ProcessEnd( void )
{
} // TdrTest::ProcessEnd */

//------------------------------------------------------------------------------
void TdrTest::ResetRecover( void )
{
} // TdrTest::ResetRecover */

//------------------------------------------------------------------------------
const char* TdrTest::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // TdrTest::CompileDate */

//------------------------------------------------------------------------------

