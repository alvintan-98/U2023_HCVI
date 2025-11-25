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
// Module:  levels_Cal_DAC.cxx
//
// Purpose: External functions for levels cal/ck/ver
//
// History:
//          070611 -mpb- Rev. 1.0  Created.
//
////////////////////////////////////////////////////////////////////////////////////

#include "levels_funcs.hxx"

// Put Unison header files after legacy Envision header files.  The Envision
// headers to not respect namespaces.
#include "dev/DcvApiDiagSupport.h"
using namespace LTXC;
using namespace DCV;
using namespace DCVAPI;
static boolean Use_MultiSeg = FALSE;  //TRUE;
static boolean debugPrint = FALSE;

PecHV_DacInfo::
PecHV_DacInfo()
{
   int32 pinCnt;
   int infoCnt, segCnt;

   for (pinCnt = 0; pinCnt < PINS_PER_TPA; pinCnt++)
      for (segCnt = 0; segCnt < 4; segCnt++)
         for (infoCnt = 0; infoCnt < EVc_max_DAC_Info; infoCnt++)
            DAC_Cal[pinCnt][segCnt][infoCnt] = NULL;
}

PecHV_DacInfo::
~PecHV_DacInfo()
{
   int32 pinCnt;
   int infoCnt, segCnt;
   double *tmpptr;
   for (pinCnt = 0; pinCnt < PINS_PER_TPA; pinCnt++)
      for (segCnt = 0; segCnt < 4; segCnt++)
         for (infoCnt = 0; infoCnt < EVc_max_DAC_Info; infoCnt++)
         {
            tmpptr = DAC_Cal[pinCnt][segCnt][infoCnt];
            if (tmpptr != NULL)
            {
               delete tmpptr;
               DAC_Cal[pinCnt][segCnt][infoCnt] = NULL;
            }
         }
}

// ********************************************************************
// ****************** PECHV DAC Cal Code ******************************
// ********************************************************************
#if __REPLACED_BY_HARDWARE_CAL__
double convert_offset_code_to_volt (int32 code, int raw_value = 0)
{
   double fs_range;
   double adjust;
//   int dac;
   double volt;

   /* 
    * Convert to voltage from 16-bit code 
    * Normalize to 0.0V since Code 0x7FFF = 0V (ideally)
    */
   fs_range = 3.456;

   adjust = 1.728;

   volt = ((double)code * fs_range) / 65535.0;
   volt -= adjust;

   /* 
    * Apply Offset DAC gain factor after being normalized
    * skip if want direct code to voltage values for datalogging 
    */
//	dac = V100_get_dac_num(dev, chan);
//	if( !raw_value ){
//		volt = (volt * V100Vars[dev].dac_cal[dac].offset_dac[vrange][seg].gain) + V100Vars[dev].dac_cal[dac].offset_dac[vrange][seg].offset;
//	}
   return volt;
}

double convert_gain_code_to_volt (int32 code, int raw_value = 0)
{
   double gain = (code * 0.25) / 65535.0;

   /* Normalize since Code 0x7FFF = Gain of 1 (ideally) */
   gain += 0.875;

      /* skip if want direct code to voltage values for datalogging */
//      if( !raw_value ){
//         gain_mid = V100_get_ideal_dc_gain_mid();
//         dac = V100_get_dac_num(dev, chan);
//         gain = ((gain - gain_mid) * V100Vars[dev].dac_cal[dac].gain_dac[seg].gain) + V100Vars[dev].dac_cal[dac].gain_dac[seg].offset + gain_mid;
//      }
   return gain;
}
#endif // #if __REPLACED_BY_HARDWARE_CAL__

enum saturn_dac_Bits
{
   dac_bit_11,
   dac_bit_12,
   dac_bit_13,
   dac_bit_14,
   dac_bit_15,
   dac_bit_Max
};

//static boolean Use_DMM = TRUE;


static double meas_PPMU(int32 inchan, int numAve = 1000)
{
   int dlycnt = 0, doneIt, measCnt;
   int32 errval, *errptr = &errval;
   double retval, fltVal, total = 0;
   double minMeas = 999.0, maxMeas = -999.0;
   for (measCnt = 0; measCnt < numAve; measCnt++)
   {
      if (tr_sp->reset_flag != EVs_RUN_MODE) return 0.0;

      dlycnt = 0;
      tr_write_int(PEPMEM, ~inchan, 0x18000000, 0);  //Trigger measurement
      do
      {
         doneIt = tr_read_int(TPA_0, PEPMEM, ~inchan, errptr) & 0x88000000;
//         EVt_delay (1e-6, "", __FILE__, __LINE__);
//printf("delay count = %d, PEPMEM = 0x%X\n", dlycnt, tr_read_int(TPA_0, PEPMEM, ~inchan, errptr));
         dlycnt++;
      } while ((dlycnt < 100) && (doneIt != 0));

      if (dlycnt == 100)
      {
         printf("PPMU Measurement timeout!!!!!\n");
         return(0.0);
      }

//      fltVal = convert_Hex(tr_read_int(TPA_0, PEPMEM, ~inchan, errptr) & 0xFFFF);
      fltVal = tr_read_float(TPA_0, PEPMEM, ~inchan);  //This should return a calibrated measurement
      retval = fltVal;
      total+= fltVal;
      if (fltVal < minMeas)
         minMeas = fltVal;
      if (fltVal > maxMeas)
         maxMeas = fltVal;
   }

   if (numAve > 1)
   {
      retval = total / numAve;
//      if (EV_CURTP->GetDlogFilter() == EV_FILTER_ON)
//         printf("Averaged PPMU measurement = %fV for %d measurements (Range %fV to %fV)\n",
//                retval, numAve, minMeas, maxMeas); // 
   }

   return (retval);
}


double measure_VoltageOutput(EV_Pgid &meas_pin, boolean useDmm = FALSE)
{
   if (useDmm)
      return(MeasureVoltageDmm(meas_pin, 30.0));
   else
      return meas_PPMU(meas_pin.GetTCNum());
}


void write_DAC_Tweak(int32 inChan, int dacBit, int twkVal)
{
   //                  Bit 11   12    13     14       15
   int32 dac_WPs[]     = { 0x4, 0x40, 0x800, 0x20000, 0x1000000 };
   int32 data_Masks[]  = { 0x3, 0x7,  0xF,   0x1F,    0x3F };
   int32 data_Shifts[] = { 0,   3,    7,     12,      18 };
   int32 dacData = dac_WPs[dacBit] | (((twkVal & data_Masks[dacBit]) << data_Shifts[dacBit]));
//   printf("write_DAC_cal - channel %d dacData = 0x%X\n", pinTC, dacData);

   tr_write_int(PECALDAC, ~inChan, dacData, 0);
   EVt_delay (10e-3, "", __FILE__, __LINE__);
}

static void write_SaturnReg(int32 inChan, int32 inAddr, int32 inVal)
{
   tr_write_int(PEDIAGD, ~inChan, inVal, 0);
   EVt_delay (10.0e-3, "", __FILE__, __LINE__);
   tr_write_int(PEDIAGA, ~inChan, 0x20000 | inAddr, 0);  //Write value to Saturn internal DVH register
   EVt_delay (10.0e-3, "", __FILE__, __LINE__);
   tr_write_int(PEDIAGA, ~inChan, 0x0, 0);
   EVt_delay (10.0e-3, "", __FILE__, __LINE__);
}

// ********************************************************
// ************** Upper DAC bit calibration ***************
// ********************************************************
tm_rslt CalPECHV_DAC_Bits(Opt_struct &Opt)
{
   tm_rslt  Tst_result = NO_TEST;

   EV_Pgid pin, test_pins = Opt.test_pins;
   char datStr[64];
//   int32 rdval;
   int32 errval, *errptr = &errval;
   int32 calpt_1, calpt_2;
   int32 pin_index, pinTC;
   double mv_1, mv_2, fltval, fltval2;
   double dac_LSB, dac_Span;
//   double stepVal, stepTarget = 0.0;
//   double initialStep, expectStep;
   double lsbTarg = 537.11e-6;  //New value   //470.9e-6; olde value

//   int calBit, numBits, stepCnt;
//   int calVal;
   int32 dac_CalPts[5][2] = {{0x7000, 0x7800},
                             {0x6000, 0x7000},
                             {0x5000, 0x7000},
                             {0x3000, 0x7000},
                             {0x7FFF, 0x8000}};
//   int max_DAC_Bits[] = {2, 3, 4, 5, 6};

   DiagCriteriaFlt  Logger;
   // if (Opt.showErrorAsPercent)  Logger.set(PercentError); // obsolete
   Logger.set(FloatFormat);
   Logger.setErrorPresent();
   Logger.setAttributeColumnTitle("test", "at value");
   Logger.setAttributeColumnWidth(20);
   Logger.displaySubTitle("  Calibrating PECHV DAC bits");

   //Reset PPMU averages to 0 for now.
   tr_write_int(PPAV, ~0, 0x80000000, 0);

   for (pin_index = 0; pin_index < test_pins.NumPins(); pin_index++)
   {
      if (tr_sp->reset_flag != EVs_RUN_MODE) return NO_TEST;

      pin = test_pins.GetPgid(pin_index);
      pinTC = pin.GetTCNum();

      if ((pinTC % 2) == 1)
         continue;

      Logger.setTarget(lsbTarg);
      Logger.setUpper(lsbTarg + 50e-6);  //emperically derived value
      Logger.setLower(lsbTarg - 50e-6);

      tr_write_int(PERLY, ~pinTC, 0x2330, 0);  //Close PE and BUS relays
//         connect_pins(pin, DCL, 0.005, __FILE__, __LINE__, FALSE );                        

      tr_write_int(PEDVL, ~pinTC, 0x1800, 0);  //-2V
      tr_write_float(PEDVHGN, ~pinTC, 1.0, 0);
      tr_write_float(PEDVHOF, ~pinTC, 0.0, 0);
      tr_write_int(FAFMTMD, ~pinTC, 0x2F, 0);

      tr_write_int(PEPMEM, ~pinTC, 0x4220000, 0);   //Select DVH input to MUX
      tr_write_int(PPMUCR, ~pinTC, 0xF000, 0);  //Set up PPMU for FV/MV

//      printf("\nCalibrating channel %4d DAC --",
//             pinTC);
      calpt_1 = 0x2800;  //0V
      calpt_2 = 0xC800;  //20V

      //The DAC cal bits are accessed through the PECALDAC register (Saturn registers 0xC00 & 0xC01)
      int32 clear_All = 0x1020844;
      tr_write_int(PECALDAC, ~pinTC, clear_All, 0);  //Clear out all 

      write_SaturnReg(pinTC, 0, calpt_1);
      EVt_delay (10e-3, "", __FILE__, __LINE__);

//EV_BreakPoint("break after write to DVH cal pt 1");

      if (EVt_CONNECTED_TO_TESTER)
         mv_1 = measure_VoltageOutput(pin);
      else
         mv_1 = -3.0;

      if (tr_sp->reset_flag != EVs_RUN_MODE) return NO_TEST;

      write_SaturnReg(pinTC, 0, calpt_2);
      EVt_delay (10e-3, "", __FILE__, __LINE__);

//EV_BreakPoint("break after write to DVH cal pt 2");

      if (EVt_CONNECTED_TO_TESTER)
         mv_2 = measure_VoltageOutput(pin);
      else
         mv_2 = 25.0;

      dac_Span = mv_2 - mv_1;
      dac_LSB = dac_Span / (calpt_2 - calpt_1);
      if (debugPrint)
         printf("Channel %d mv_1 = %f, mv_2 = %f, dac_Span = %f, dac_LSB = %f\n",
                pinTC, mv_1, mv_2, dac_Span, dac_LSB);

      if (!Logger.between(pinTC, "PECHV DAC LSB", dac_LSB))
      {
         Tst_result = FAIL;
      }
      else if (Tst_result != FAIL)
         Tst_result = PASS;
//      printf(" LSB = %fuV -- Span = %fV, 0x1000 = %fV, 0xF000 = %fV\n",
//             dac_LSB * 1e6, dac_Span, mv_1, mv_2);

      if (tr_sp->reset_flag != EVs_RUN_MODE) return NO_TEST;

      //int32 expDiffInt;
//      int32 hexval_1, hexval_2, hex_Diff;
      double flt_Diff, expDiffFlt;
      double stepError, maxAllowed;

      int dacNum;
      int dacStart = 2;  //don't run bits 11 and 12 for now
      int dacStop  = 5;
      int corrFact = 0;  //correction factor (in LSBs)
      int bitNum;

      for (dacNum = dacStart; dacNum < dacStop; dacNum++)
      {
         if (tr_sp->reset_flag != EVs_RUN_MODE) return NO_TEST;

         calpt_1 = dac_CalPts[dacNum][0];
         calpt_2 = dac_CalPts[dacNum][1];
         //expDiffInt = calpt_2 - calpt_1;
         expDiffFlt = (calpt_2 - calpt_1) * dac_LSB;

//====================================
         //NOTE: maxAllowed is probably not needed once we make
         //the measurement system behave better.
         double tweakExtra = 5.0e-3;  //a little extra room due to meas uncertainty
         switch (dacNum)
         {
            //set DAC bit number and max allowable adjustment
            case 0:
            bitNum = 11;
            maxAllowed = 3 * dac_LSB;
            break;
            case 1:
            bitNum = 12;
            maxAllowed = 9 * dac_LSB;
            break;
            case 2:
            bitNum = 13;
            maxAllowed = (21 * dac_LSB) + tweakExtra;
            break;
            case 3:
            bitNum = 14;
            maxAllowed = (45 * dac_LSB) + tweakExtra;
            break;
            case 4:
            bitNum = 15;
            maxAllowed = (93 * dac_LSB) + tweakExtra;
            break;
         }
//====================================
         sprintf(datStr, "PECHV DAC Bit %d Cal", bitNum);

         boolean done = FALSE;
         int stepCnt = 0;
         int32 dacAddr, bestCode = 0;
         double /*prevError,*/  bestError = 999.0;

         corrFact = 0;
         do
         {
            int corrLsbs = 0;
            switch(dacNum)
            {
               case 0:
               corrLsbs = (corrFact & 1) * 3;
               if (corrFact && 2)
                  corrLsbs *= -1;
               break;
               case 1:
               corrLsbs = (corrFact & 0x3) * 3;
               if ((corrFact & 0x4) != 0)
                  corrLsbs *= -1;
               break;
               case 2:
               corrLsbs = (corrFact & 0x7) * 3;
               if ((corrFact & 0x8) != 0)
                  corrLsbs *= -1;
               break;
               case 3:
               corrLsbs = (corrFact & 0xF) * 3;
               if ((corrFact & 0x10) != 0)
                  corrLsbs *= -1;
               break;
               case 4:
               corrLsbs = (corrFact & 0x1F) * 3;
               if ((corrFact & 0x20) != 0)
                  corrLsbs *= -1;
               break;
            }

            if (EVt_CONNECTED_TO_TESTER)
            {
               //Write correction tweak to PECALDAC register
               write_DAC_Tweak(pinTC, dacNum, corrFact);

               //Read back internal register in Saturn chip
               if (dacNum < 2)
                  dacAddr = 0xC001;  //bits 11 - 13
               else
                  dacAddr = 0xC000;  //bit 14 & 15
               tr_write_int(PEDIAGA, ~pinTC, dacAddr, 0);
               EVt_delay (10e-3, "", __FILE__, __LINE__);

               if (EV_CURTP->GetDlogFilter() == EV_FILTER_ON)
               {
                  if (debugPrint)
                  {
                     printf("\nCorrection factor of 0x%X = %d LSBs\n", corrFact, corrLsbs);
                     printf("PECALDAC = 0x%X\n", tr_read_int(TPA_0, PECALDAC, ~pinTC, errptr));
                     printf("Saturn Reg 0x%X = 0x%X\n", dacAddr, (tr_read_int(TPA_0, PEDIAGD, ~pinTC, errptr) & 0xFFFF));
                  }
               }

               if (tr_sp->reset_flag != EVs_RUN_MODE) return NO_TEST;

               write_SaturnReg(pinTC, 0, calpt_1);
               EVt_delay (10e-3, "", __FILE__, __LINE__);

               fltval = measure_VoltageOutput(pin);

               if (debugPrint)
                  printf("bit %d calpt_1 = 0x%X measured  %f\n", bitNum, calpt_1, fltval);

               if (tr_sp->reset_flag != EVs_RUN_MODE) return NO_TEST;

               write_SaturnReg(pinTC, 0, calpt_2);
               EVt_delay (10e-3, "", __FILE__, __LINE__);

               fltval2 = measure_VoltageOutput(pin);

               if (debugPrint)
                  printf("bit %d calpt_2 = 0x%X meaured %f\n", bitNum, calpt_2, fltval2);

               flt_Diff = fltval2 - fltval;

               if (tr_sp->reset_flag != EVs_RUN_MODE) return NO_TEST;

               if (debugPrint)
               {
                  if (expDiffFlt < 1.0)
                     printf("Expected change = %fmV for %d LSB change\n", expDiffFlt * 1000, (calpt_2 - calpt_1));
                  else
                     printf("Expected change = %fV for %d LSB change\n", expDiffFlt, (calpt_2 - calpt_1));
//         printf("BIT %d hex difference for DAC adj of 0x%X = 0x%X\n", bitNum, DAC_Adj, hex_Diff);
                  if (flt_Diff < 1.0)
//                  printf("BIT %d difference for DAC adj of 0x%X = %fmV\n", bitNum, DAC_Adj, flt_Diff * 1000);
                     printf("BIT %d difference for DAC adj of 0x%X = %fmV\n", bitNum, corrFact, flt_Diff * 1000);
                  else
//                  printf("BIT %d difference for DAC adj of 0x%X = %fV\n", bitNum, DAC_Adj, flt_Diff);
                     printf("BIT %d difference for DAC adj of 0x%X = %fV\n", bitNum, corrFact, flt_Diff);
               }

               stepError = expDiffFlt - flt_Diff;
               if (debugPrint)
               {
                  if (fabs(stepError) < 1.0)
                     printf("Difference from expected = %fmV\n", stepError * 1000);
                  else
                     printf("Difference from expected = %fV\n", stepError);
               }

               if (fabs(stepError)> maxAllowed)
               {
                  printf("*** Channel %4d bit %d measured difference of %fmV is over max correctable value of %fmV\n",
                         pinTC, bitNum, stepError * 1000, maxAllowed * 1000);
                  corrFact = 0;
                  BreakPoint_Levels(FALSE, "DAC bit search fuction got lost!");
                  break;
               }
               else
                  BreakPoint_Levels(TRUE, "DAC Bit Calibration Breakpoint");

               if (fabs(stepError) < (dac_LSB * 3))  //1e-3)
               {
                  done = TRUE;
                  if (EV_CURTP->GetDlogFilter() == EV_FILTER_ON)
                     printf("Channel %4d bit %d found good correction factor of 0x%X (%d LSBS) -- step error = %fmV -- num step = %d\n",
                            pinTC, bitNum, corrFact, corrLsbs, stepError * 1000, stepCnt);
                  int shftVal = 0;
                  switch(bitNum)
                  {
                     case 11: shftVal = 0;   break;
                     case 12: shftVal = 3;   break;
                     case 13: shftVal = 7;   break;
                     case 14: shftVal = 12;  break;
                     case 15: shftVal = 18;  break;
                  }

                  Opt.CResultsptr[pinTC].DAC_Bits |= (corrFact << shftVal);
               }
               else
               {
                  if (fabs(stepError) < fabs(bestError))
                  {
                     bestError = stepError;
                     bestCode = corrFact;
                     if (debugPrint)
                        printf("Best error = %fmV @ code of 0x%X\n", bestError * 1000, bestCode);
                  }
                  
                  int bits = (int)((fabs(stepError) / dac_LSB) / 3);
//               if (bitNum > 3)
//               {
//                  double tempError = fabs(stepError);
//                  if (stepError > 3.0e-3)
//                     bits -= 1;
//               }
//               if (bits == 0) bits = 1;  //We have to try to correct for something here

                  int32 ckVal;
                  boolean negCorr = FALSE;
                  switch(dacNum)
                  {
                     case 0:
                        ckVal = corrFact & 0x1; 
                        if ((corrFact & 2) != 0)
                           negCorr = TRUE;
                        break;
                     case 1:
                        ckVal = corrFact & 0x3;
                        if ((corrFact & 4) != 0)
                           negCorr = TRUE;
                        break;
                     case 2:
                        ckVal = corrFact & 0x7;
                        if ((corrFact & 8) != 0)
                           negCorr = TRUE;
                        break;
                     case 3:
                        ckVal = corrFact & 0xF;
                        if ((corrFact & 0x10) != 0)
                           negCorr = TRUE;
                        break;
                     case 4:
                        ckVal = corrFact & 0x1F;
                        if ((corrFact & 0x20) != 0)
                           negCorr = TRUE;
                        break;
                  }

                  if (ckVal == 0)
                     corrFact = bits;
                  else
                  {
                     if (negCorr && (stepError < 0))
                        corrFact += bits;
                     else if (corrFact >= bits)
                        corrFact -= bits;
/*
                     else
                     {
                        if (dacNum == 4)
                        {
                           if (corrFact == bits)
                              corrFact += bits;    
                           else if (corrFact > bits)
                              corrFact -= bits;    
                        }
                        else if (corrFact >= bits)
                           corrFact -= bits;
                     }
*/
                  }

                  //if our error is negative, add in the upper bit to reverse
                  //the correction sign.
                  if (stepError < 0)
                     switch(dacNum)
                     {
                        case 0: corrFact |= 2;  break;
                        case 1: corrFact |= 4;  break;
                        case 2: corrFact |= 8;  break;
                        case 3: corrFact |= 0x10;  break;
                        case 4: corrFact |= 0x20;  break;
                     }

                  if (debugPrint)
                  {
                     if (stepError > 0)
                        printf("Applying %d", bits * 3);
                     else
                        printf("Applying -%d", bits * 3);

                     printf(" LSB correction for error value of %fmV\n", stepError * 1000);
                  }

                  //prevError = stepError;
                  stepCnt++;
               }  //if error is not low enough
            }  //if (EVt_CONNECTED_TO_TESTER)
            else
               done = TRUE;
         } while (!done && (stepCnt < 10));

         if (stepCnt == 10)
         {
            printf("Ack!! - bit %d couldn't find a really good value.  Best correction code was 0x%X with an error of %fmV\n",
                   bitNum, bestCode, bestError * 1000);
            corrFact = bestCode;
         }

         if (EVt_CONNECTED_TO_TESTER)
         {
            int shftVal = 0;
            switch(bitNum)
            {
               case 11: shftVal = 0;   break;
               case 12: shftVal = 3;   break;
               case 13: shftVal = 7;   break;
               case 14: shftVal = 12;  break;
               case 15: shftVal = 18;  break;
            }

            Opt.CResultsptr[pinTC].DAC_Bits |= (corrFact << shftVal);
         }
      }  //DAC loop

      if (!EVt_CONNECTED_TO_TESTER)
         Opt.CResultsptr[pinTC].DAC_Bits = pinTC;
//         disconnect_pins(pin, DCL, 0.005, __FILE__, __LINE__, FALSE );                        
      tr_write_int(PERLY, ~pinTC, 0x220, 0);  //Open PE and BUS relays
   }  //pin looop

   return(Tst_result);
}  //CalPECHV_DAC_Bits

enum DAC_SegInfo
{
   seg_MIN,
   seg_10_pct,
   seg_90_pct,
   seg_MAX
};

//Low, 10%, 90%, High
int32 cal_Segs[4][4] =
{
   {     0,  0x666, 0x3999, 0x3FFF},
   {0x4000, 0x4999, 0x7999, 0x7FFF},
   {0x8000, 0x8999, 0xB999, 0xBFFF},
   {0xC000, 0xC999, 0xF999, 0xFFFF}
};

tm_rslt CalPECHV_DACs(Opt_struct &Opt)
{
   tm_rslt  Tst_result = NO_TEST;

   EV_Pgid pin, test_pins = Opt.test_pins;
//   boolean firstPin;
   int segcnt;
//   char datStr[64];
//   int32 rdval;
//   int32 errval, *errptr = &errval;
//   int32 calpt_lo, calpt_hi, calpt_Mid;
   int32 pin_index, pinTC;
//   double fltval_lo, fltval_hi;
//   double vmidval = 11.0;  //selected VMID value that part normally runs at.
//   double offDac_Gain = 1.0, offDac_Offset = 0.0;
//   double caled_offset_val = 0.0;
//   double mv_lo, mv_hi, mv_mid, mv_max;
//   double gain_lo, gain_hi;

   //Repeatability related vars
//   int32 rptcnt;
//   double minval = 999.0, maxval = -999.0;
//   int32 min_hex = 0xFFFF, max_hex = 0;
//   int32 max_rpts = 1;  //(Meas_Ref_Repeats) ? Num_Repeats : 1;
   EVc_SearchResults pin_result;

   //Conditionals to be removed(?) in the future
   //maxSeg is how many segments to use.  If FALSE we're just going to use
   //cal points of 0x1000 and 0xF000
//   int maxSeg = (Use_MultiSeg == TRUE) ? 4 : 1;

   InitCalData(EVc_DAC_Cal, Opt, pin_result);
   
   CalPECHV_DAC_Bits(Opt);  //Calibrate upper DAC bits
   if (tr_sp->reset_flag != EVs_RUN_MODE) return NO_TEST;

   for (pin_index = 0; pin_index < test_pins.NumPins(); pin_index++)
   {
      pin = test_pins.GetPgid(pin_index);
      pinTC = pin.GetTCNum();
      for (segcnt = 0; segcnt < 3; segcnt++)
      {
         Opt.CResultsptr[pinTC].OffsDAC[segcnt].gain = 1.0;
         Opt.CResultsptr[pinTC].OffsDAC[segcnt].offset = 0.0;
         Opt.CResultsptr[pinTC].GainDAC[segcnt].gain = 1.0;
         Opt.CResultsptr[pinTC].GainDAC[segcnt].offset = 0.0;
      }
   }

#if __REPLACED_BY_HARDWARE_CAL__
   DiagCriteriaFlt  Logger;
   // if (Opt.showErrorAsPercent)  Logger.set(PercentError); // obsolete
   Logger.set(FloatFormat);
   Logger.setErrorPresent();
   Logger.setAttributeColumnTitle("test", "at value");
   Logger.setAttributeColumnWidth(30);

   calpt_lo = 0x1000;
   calpt_Mid = 0x7FFF;
   calpt_hi = 0xF000;
   fltval_lo = convert_offset_code_to_volt(calpt_lo);
   fltval_hi = convert_offset_code_to_volt(calpt_hi);

   double gainTarg = 1.0;
   double offTarg = 0.0;

   // ********************************************************
   // ***************** Offset DAC calibration *****************
   // ********************************************************
   Logger.displaySubTitle("  Calibrating PECHV PEIC Offset DACs");
   if ((!Use_MultiSeg) && (EV_CURTP->GetDlogFilter() == EV_FILTER_ON))
   {
      printf("default calpt_lo = 0x%X (fltval_lo = %f)\n", calpt_lo, fltval_lo);
      printf("default calpt_hi = 0x%X (fltval_hi = %f)\n", calpt_hi, fltval_hi);
   }

   firstPin = TRUE;
   for (pin_index = 0; pin_index < test_pins.NumPins(); pin_index++)
   {
      if (tr_sp->reset_flag != EVs_RUN_MODE) return NO_TEST;

      pin = test_pins.GetPgid(pin_index);
      pinTC = pin.GetTCNum();

      if ((pinTC % 2) == 1)
         continue;

      tr_write_int(PERLY, ~pinTC, 0x2330, 0);  //Close PE and BUS relays
//         connect_pins(pin, DCL, 0.005, __FILE__, __LINE__, FALSE );
      tr_write_int(FAFMTMD, ~pinTC, 0x2F, 0);  //Force driver ON/HIGH
      tr_write_int(PEDVH, ~pinTC, 0x1800, 0);  //-2V
      tr_write_int(PEDVHOF, ~pinTC, calpt_Mid, 0);
      tr_write_int(PEDVHGN, ~pinTC, calpt_Mid, 0);
      tr_write_int(PEDVH, ~pinTC, calpt_Mid, 0);
      EVt_delay (10e-3, "", __FILE__, __LINE__);

      for (segcnt = 0; segcnt < maxSeg; segcnt++)
      {
         if (Use_MultiSeg)
         {
            calpt_lo = cal_Segs[segcnt][1];  //10% point of segment
            calpt_hi = cal_Segs[segcnt][2];  //90% point of segment
         }
         fltval_lo = convert_offset_code_to_volt(calpt_lo);
         fltval_hi = convert_offset_code_to_volt(calpt_hi);
//         if (firstPin && Use_MultiSeg && debugPrint)
         if (firstPin && Use_MultiSeg && (EV_CURTP->GetDlogFilter() == EV_FILTER_ON))
         {
            printf("segment %d calpt_lo = 0x%X (fltval_lo = %f)\n", segcnt, calpt_lo, fltval_lo);
            printf("segment %d calpt_hi = 0x%X (fltval_hi = %f)\n", segcnt, calpt_hi, fltval_hi);
         }

         tr_write_int(PEDVHOF, ~pinTC, calpt_lo, 0);
         EVt_delay (10e-3, "", __FILE__, __LINE__);

         if (EVt_CONNECTED_TO_TESTER)
         {
            mv_lo = measure_VoltageOutput(pin);  //, TRUE);
            mv_lo -= vmidval;

            if (tr_sp->reset_flag != EVs_RUN_MODE) return NO_TEST;

            tr_write_int(PEDVHOF, ~pinTC, calpt_hi, 0);
            EVt_delay (10e-3, "", __FILE__, __LINE__);

            mv_hi = measure_VoltageOutput(pin);  //, TRUE);
            mv_hi -= vmidval;

            offDac_Gain = (mv_hi - mv_lo) / (fltval_hi - fltval_lo);
         }
         else
            offDac_Gain = 1.0;

         Logger.setTarget(gainTarg);
         Logger.setUpper(gainTarg + 0.125);  //hardware max adjust
         Logger.setLower(gainTarg - 0.125);
         sprintf(datStr, "Segment %d Offset DAC gain", segcnt);

         if (!Logger.between(pinTC, datStr, offDac_Gain))
         {
            Tst_result = FAIL;
//            Opt.dacInfo->set_DAC_Data(pinTC, EVc_OffDAC_Gain, segcnt, 1.0);
            Opt.CResultsptr[pinTC].Valid       = 0;// 0=bad cal; 1=good cal 
            Opt.CResultsptr[pinTC].OffsDAC[segcnt].gain = Opt.OldCalptr[pinTC].OffsDAC[segcnt].gain;
         }
         else
         {
            if (Tst_result != FAIL)
               Tst_result = PASS; 
//            Opt.dacInfo->set_DAC_Data(pinTC, EVc_OffDAC_Gain, segcnt, offDac_Gain);
            Opt.CResultsptr[pinTC].OffsDAC[segcnt].gain = offDac_Gain;
         }

         Logger.setTarget(offTarg);
         Logger.setUpper(offTarg + 1.729);  //hardware max adjust
         Logger.setLower(offTarg - 1.729);
         sprintf(datStr, "Segment %d Offset DAC offset", segcnt);

         if (EVt_CONNECTED_TO_TESTER)
            offDac_Offset = mv_hi - (offDac_Gain * fltval_hi);
         else
            offDac_Offset = 0.0;

         if (!Logger.between(pinTC, datStr, offDac_Offset))
         {
            Tst_result = FAIL;
//            Opt.dacInfo->set_DAC_Data(pinTC, EVc_OffDAC_Offset, segcnt, 0.0);
            Opt.CResultsptr[pinTC].OffsDAC[segcnt].offset = Opt.OldCalptr[pinTC].OffsDAC[segcnt].offset;
         }
         else
         {
            if (Tst_result != FAIL)
               Tst_result = PASS;
//            Opt.dacInfo->set_DAC_Data(pinTC, EVc_OffDAC_Offset, segcnt, offDac_Offset);
            Opt.CResultsptr[pinTC].OffsDAC[segcnt].offset = offDac_Offset;
         }
//         if (debugPrint)
//            printf("Channel %4d segment %d Offset DAC gain = %f, offset = %f\n",
//                   pinTC, segcnt, offDac_Gain, offDac_Offset);

         caled_offset_val = (0.0 - offDac_Offset) / offDac_Gain;
//         if (EV_CURTP->GetDlogFilter() == EV_FILTER_ON)
//            printf("Channel %d segment %d calibrated offset DAC value for a programmed offset of 0.0 = %f\n",
//                   pinTC, segcnt, caled_offset_val);

      }  //segment loop

      if (firstPin)
         firstPin = FALSE;

      tr_write_int(PERLY, ~pinTC, 0x2220, 0);  //Open PE and BUS relays
   }  //pin loop

   // ********************************************************
   // ***************** Gain DAC calibration *****************
   // ********************************************************
   Logger.displaySubTitle("  Calibrating PECHV PEIC Gain DACs");

//   int32 vmax_HEX = 0xF000;
//   double vmaxval = 27.0;  //0xFFFF
   int32 vmax_HEX = 0xE000;
   double vmaxval = 23.0;  //0xE000
   double gainDac_Gain = 1.0, gainDac_Offset = 0.0;
   vmidval = 11.0;
      
   firstPin = TRUE;
   for (pin_index = 0; pin_index < test_pins.NumPins(); pin_index++)
   {
      if (tr_sp->reset_flag != EVs_RUN_MODE) return NO_TEST;

      pin = test_pins.GetPgid(pin_index);
      pinTC = pin.GetTCNum();

      if ((pinTC % 2) == 1)
         continue;

      tr_write_int(PERLY, ~pinTC, 0x2330, 0);  //Close PE and BUS relays
//         connect_pins(pin, DCL, 0.005, __FILE__, __LINE__, FALSE );                        
      tr_write_int(FAFMTMD, ~pinTC, 0x2F, 0);  //Force driver ON/HIGH
      tr_write_float(PEDVHOF, ~pinTC, caled_offset_val, 0);
      tr_write_int(PEDVH, ~pinTC, vmax_HEX, 0);
      EVt_delay (10e-3, "", __FILE__, __LINE__);

      for (segcnt = 0; segcnt < maxSeg; segcnt++)
      {
         if (Use_MultiSeg)
         {
            calpt_lo = cal_Segs[segcnt][1];  //10% point of segment
            calpt_hi = cal_Segs[segcnt][2];  //90% point of segment
         }
         fltval_lo = convert_gain_code_to_volt(calpt_lo);
         fltval_hi = convert_gain_code_to_volt(calpt_hi);
//         if (firstPin && Use_MultiSeg && (EV_CURTP->GetDlogFilter() == EV_FILTER_ON))
//         {
//            printf("segment %d calpt_lo = 0x%X (fltval_lo = %f)\n", segcnt, calpt_lo, fltval_lo);
//            printf("segment %d calpt_hi = 0x%X (fltval_hi = %f)\n", segcnt, calpt_hi, fltval_hi);
//         }
//         firstPin = FALSE;

         tr_write_int(PEDVHGN, ~pinTC, calpt_lo, 0);
         EVt_delay (10e-3, "", __FILE__, __LINE__);

         if (EVt_CONNECTED_TO_TESTER)
         {
            mv_lo = measure_VoltageOutput(pin);  //, TRUE);
            gain_lo = (mv_lo - vmidval - caled_offset_val) / (vmaxval - vmidval);
//         if (EV_CURTP->GetDlogFilter() == EV_FILTER_ON)
//         {
//            printf("Channel %4d mv_lo = %fV\n", pinTC, mv_lo);
//            printf("Channel %4d gain_lo = %fV\n", pinTC, gain_lo);
//         }

            if (tr_sp->reset_flag != EVs_RUN_MODE) return NO_TEST;

            tr_write_int(PEDVHGN, ~pinTC, calpt_hi, 0);
            EVt_delay (10e-3, "", __FILE__, __LINE__);

            mv_hi = measure_VoltageOutput(pin);  //, TRUE);
            gain_hi = (mv_hi - vmidval - caled_offset_val) / (vmaxval - vmidval);
//         if (EV_CURTP->GetDlogFilter() == EV_FILTER_ON)
//         {
//           printf("Channel %4d mv_hi = %fV\n", pinTC, mv_hi);
//            printf("Channel %4d gain_hi = %fV\n", pinTC, gain_hi);
//         }

            //gain = (gain_high - gain_low) / (Vhigh - Vlow)
            gainDac_Gain = (gain_hi - gain_lo) / (fltval_hi - fltval_lo);
         }
         else
            gainDac_Gain = 1.0;

         Logger.setTarget(gainTarg);
         Logger.setUpper(gainTarg + 0.125);  //hardware max adjust
         Logger.setLower(gainTarg - 0.125);
         sprintf(datStr, "Segment %d Gain DAC gain", segcnt);

         if (!Logger.between(pinTC, datStr, gainDac_Gain))
         {
            Tst_result = FAIL;
//            Opt.dacInfo->set_DAC_Data(pinTC, EVc_GainDAC_Gain, segcnt, 1.0);
            Opt.CResultsptr[pinTC].GainDAC[segcnt].gain = Opt.OldCalptr[pinTC].GainDAC[segcnt].gain;
         }
         else
         {
            if (Tst_result != FAIL)
               Tst_result = PASS;
//            Opt.dacInfo->set_DAC_Data(pinTC, EVc_GainDAC_Gain, segcnt, gainDac_Gain);
            Opt.CResultsptr[pinTC].GainDAC[segcnt].gain = gainDac_Gain;
         }

         Logger.setTarget(offTarg);
         Logger.setUpper(offTarg + 1.729);  //hardware max adjust
         Logger.setLower(offTarg - 1.729);
         sprintf(datStr, "Segment %d Gain DAC offset", segcnt);

         if (EVt_CONNECTED_TO_TESTER)
//            gainDac_Offset = (gain_hi - 1.0) - (Opt.dacInfo->get_DAC_Data(pinTC, EVc_OffDAC_Gain, segcnt) * (fltval_hi - 1.0));
            gainDac_Offset = (gain_hi - 1.0) - (Opt.CResultsptr[pinTC].OffsDAC[segcnt].gain * (fltval_hi - 1.0));
         else
            gainDac_Offset = 0.0;

         if (!Logger.between(pinTC, datStr, gainDac_Offset))
         {
            Tst_result = FAIL;
//            Opt.dacInfo->set_DAC_Data(pinTC, EVc_GainDAC_Offset, segcnt, 0.0);
            Opt.CResultsptr[pinTC].GainDAC[segcnt].offset = Opt.OldCalptr[pinTC].GainDAC[segcnt].offset;
         }
         else
         {
            if (Tst_result != FAIL)
               Tst_result = PASS;
//            Opt.dacInfo->set_DAC_Data(pinTC, EVc_GainDAC_Offset, segcnt, gainDac_Offset);
            Opt.CResultsptr[pinTC].GainDAC[segcnt].offset = gainDac_Offset;
         }

//         if (EV_CURTP->GetDlogFilter() == EV_FILTER_ON)
//            printf("Channel %4d segment %d Gain DAC gain = %f, offset = %f\n",
//                   pinTC, segcnt, gainDac_Gain, gainDac_Offset);

         //real gain = (((prog_gain - gain_mid) - gainDAC.Offset) / gainDAC.Gain) + gain_mid
//         double caled_gain_val = (((1.0 - 1.0) - gainDac_Offset) / gainDac_Gain) + 1.0;
//         if (EV_CURTP->GetDlogFilter() == EV_FILTER_ON)
//            printf("Channel %d segment %d calibrated gain DAC value for a programmed value of 1.0 = %f\n",
//                   pinTC, segcnt, caled_gain_val);

      }  //segment loop

      tr_write_int(PEPMEM, ~pinTC, 0x4000000, 0);   //Select GND
      tr_write_int(PERLY, ~pinTC, 0x2220, 0);  //Open PE and BUS relays
   }  //pin loop
#endif

   return(Tst_result);
}  //CalPECHV_DACs

