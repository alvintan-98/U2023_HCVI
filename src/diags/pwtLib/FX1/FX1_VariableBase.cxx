//
// Copyright (C) Trillium A Division of LTX 2006
//               ALL RIGHTS RESERVED
//
// Author: Peter Reiter
// Module: FX1_VariableBase.cxx
// Created: May 01, 2006
// Description:
//
// Diagnostics base class parameters used:
//
// PatternFile        - file containing calibration search pattern
// pinInfo
// SequenceTableName  - calibration search sequence
// GenericFloat       - Limit for how far to test the Variable Base. e.g. 1.02 = 2% over standard base period
// GenericFloat_1     - Maximum movement allowed to an edge before it is considered an error (in S)

#include <FX1_VariableBase.hxx>
#include <breakOnFail.hxx>
#include "include/RunTimeData.hxx"
#include <breakInTest.hxx>
#include <etic/EVe_TimeSearch.hxx>

#include "PecFxVco.hxx"

using namespace DCV;

// Note: Set up and restore global settings here so that if the
// user hits reset and bails out of the execute function early,
// then things will get still restored properly
void
runVariableBase (Vx6DiagContext& pwtctx)
{
   /////////////////////////////////////////////////////////////////////////
   // Setup searches to run with calibration values applied
   if (EV_CURTP -> GetSSFlag()) EV_CURTP -> SetSSFlag (FALSE);
   TimeCalSearchOptions::create()->SetUseCalibratedValues(FALSE);
   TimeCalSearchOptions::create()->SetSearchType(TimeCalSearchOptions::BinaryFailToPass);

   VariableBase variableBase(pwtctx);
   variableBase.Execute();
   /////////////////////////////////////////////////////////////////////////
   // HW Reset
   tr_write_int (BASE_PER, ~0, 0, 0);
   TimeCalSearchOptions::create()->SetSearchType(TimeCalSearchOptions::BinaryDetectTransition);
   EV_CURTP -> SetSSFlag (TRUE);
}

VariableBase::
VariableBase(Vx6DiagContext& pwtctx) :
   Vx6DiagTestObjectBase(pwtctx)
{
}

//
//
// Note: Variable base can modify the system clock up to 15% (50 MHz->57.5MHz)
// however, things don't stay properly in proportion and this hoses the calibration
// so it's not very useful. The spec says that variable base can move up to 3.125%
// without requiring recalibration.
//
// TODO: Plot perceived length of period as BASE_PER value changes.
void VariableBase::
Execute()
{
   reg_names marker = TGR2;
   int timeset = 1;
   int entries = Entries(pinInfo, BdEnumToBd(BdType));
   int numOfEdges = (BdEnumToBd(BdType) == 4) ? 3 : 4;
   boolean mux_drive = FALSE, mux_compare = FALSE;
   double Period = 200e-9;
   double edge_time[] = { 50e-9, 150e-9, 250e-9, 350e-9 };
   double search1_result, search2_result;
   const double StandardBase = 625e-12;
   const double BaseLimit = StandardBase * GenericFloat; // Test to % extension of the base period
   const double StandardLSB = StandardBase / 32;
   const double EdgeErrorMax = GenericFloat_1; // This should be a parameter
   const double SearchLimit = GenericFloat_2;
   int32 Err;
   static const char *testName = "Variable Base";
   DiagCriteriaFlt logger; // Datalog object
   logger.setBounds(-EdgeErrorMax, EdgeErrorMax);
   int channel = 0;

   if (entries > 0)
   {
      int vcoChan;
      int vcoVal;
      DiagCriteriaInt vcoLogger(0xA, 0x8, 0xD);
//      vcoLogger.setParameters(0xA, 0x8, 0xD);

      for (int pinIdx = 0; pinIdx < entries; pinIdx++)
      {
         vcoChan = pinAvailable(pinInfo, pinIdx, BdEnumToBd(BdType));
	 if ((vcoChan % 16 == 0))
	 {
	     vcoVal = tr_sp->hwp_to_hw ? CalVCO(VCO_CT, vcoChan) : 0xA;
	     vcoLogger.between(vcoChan, vcoVal, "CT PATGEN PLL");
 	 }

	 vcoVal = tr_sp->hwp_to_hw ? CalVCO(VCO_Pin, vcoChan) : 0xA;
	 vcoLogger.between(vcoChan, vcoVal, "Channel PATGEN PLL");
      }

      channel = pinAvailable(pinInfo, 0, BdEnumToBd(BdType));

      /////////////////////////////////////////////////////////////////////
      // Load pattern and timing
      tr_write_float (BASE_PER, ~0, 0, 0);
      DiagLoaders load;
      boolean loaded = load.both (PatternFile, &pinInfo, NULL, NoMarkerCal, clkselEnum, BdEnumToBd(BdType));
      loaded |= load.setSequence(SequenceTableName);
      if (!loaded)
      {
         printf ("%s ERROR: Unable to load pattern %s\n", testName, (const char *)PatternFile); // error
         return;
      }
      tr_write_int(TSSMODE, ~0, 0x380, 0);  //Set ignore shutdown on fail, reset ignore fail bit
      BreakInTest::create()->now("Break after Pattern Load", testName);      // Stop on Error

      //
      // First test: Verify that Variable Base does something. Modify Variable Base from 0% to +15% and verify
      // that the period changes accordingly.
      //
      // Start loop over Variable Base values, looping from standard base period to standard base period + 15%
      TimeCalSearchOptions::create()->SetSearchType(TimeCalSearchOptions::BinaryFailToPass);
      for (double base = StandardBase; base <= BaseLimit; base+=1e-12)
      {
         int status1, status2;
         double baseRatio = base / StandardBase;
         logger.setBounds(baseRatio-.01, baseRatio+.01); // Set datalog boundaries
         tr_write_float (BASE_PER, ~0, base, 0);      // Set Variable Base Period

         search1_result =
            CalibrationSearch(channel, marker, timeset, mux_drive, (edge_time[0]-50e-9) * baseRatio,
                              (edge_time[0]+50e-9) * baseRatio, mux_compare, &status1);
         search2_result =
            CalibrationSearch(channel, marker, timeset, mux_drive, (edge_time[2]-50e-9) * baseRatio,
                              (edge_time[2]+50e-9) * baseRatio, mux_compare, &status2);

         double measuredRatio = (search2_result - search1_result) / Period;

         // Check for failed searches
         if (status1 || status2)
         {
	     BreakOnFail::create()->now("Calibration Search failed", testName);      // Stop on Error
         }
         else
         {
	     BreakInTest::create()->now("Break After Calibration Search", testName);
         }
	 logger.incrementTestID();
         logger.between (channel, measuredRatio, baseRatio, "Variable Base measured increase");
      }
      // Start loop over Variable Base values, looping from standard base period to standard base period + 15%
      int search_pins[PINS_PER_TPA], pinIdx;
      for (pinIdx = 0; pinIdx < PINS_PER_TPA; pinIdx++)
         search_pins[pinIdx] = 0;
      for (pinIdx = 0; pinIdx < entries; pinIdx++)
      {
         int chan = pinAvailable(pinInfo, pinIdx, BdEnumToBd(BdType));
         search_pins[chan] = 1;
      }

      logger.setScale(DLOG_SCALE_PICO);
      for (double base = StandardBase; base <= BaseLimit; base+=1e-12)
      {
         if (tr_sp->reset_flag != EVs_RUN_MODE) break;

         /////////////////////////////////////////////////////////////////////
         //    Set Variable Base Period
         tr_write_float (BASE_PER, ~0, base, 0);
         /////////////////////////////////////////////////////////////////////
         //    Run Time Search
         // Search for rising edge in the first cycle
         double search_result[PINS_PER_TPA][4], base_result[PINS_PER_TPA][4];
         int status[PINS_PER_TPA];
         logger.setTarget(0.0000);
         logger.setBounds(-EdgeErrorMax, EdgeErrorMax); // Set datalog boundaries

         for (int edge_idx = 0; edge_idx < numOfEdges; edge_idx++)
         {
            double results[PINS_PER_TPA];
            if (edge_idx == 0 || edge_idx == 2)
               TimeCalSearchOptions::create()->SetSearchType(TimeCalSearchOptions::BinaryFailToPass);
            else
               TimeCalSearchOptions::create()->SetSearchType(TimeCalSearchOptions::BinaryPassToFail);
            CalibrationSearch_Parallel(search_pins, results, marker, timeset, mux_drive,
                                       edge_time[edge_idx]-SearchLimit, edge_time[edge_idx]+SearchLimit,
                                       mux_compare, status);
            char mybuffer[80];
            sprintf (mybuffer, "part 2 after search on edge %d", edge_idx);
            BreakInTest::create()->now(mybuffer, testName); // Stop on Trigger
            // Magic that makes this work. The Calibration Search function will modify the LSB resolution as
            // VariableBase changes. That's not what we want, though. We want to keep the original
            // LSB because the markers were written using the original LSB. So, read the TGR4 register,
            // which will still contain the search value and convert it to floating point using the
            // original LSB. This results in an uncalibrated measurement, but we don't care.
            bool brokeOnFail = FALSE;
            logger.setTestIDIncrement(0);
            for (pinIdx = 0; pinIdx < entries; pinIdx++)
            {
               channel = pinAvailable(pinInfo, pinIdx, BdEnumToBd(BdType));

               if (!status[channel]) // Search passed, check the value we measured.
               {
                  search_result[channel][edge_idx] = StandardLSB * tr_read_int (TPA_0, TGR2, ~channel, &Err);

                  if (base == StandardBase)
                  {
                     base_result[channel][edge_idx] = search_result[channel][edge_idx];
                  }
                  else
                  {
                     char buffer[40];
                     snprintf (buffer, sizeof(buffer), "edge %d movement at %f.0pS VB setting", edge_idx, base*1e12);
                     boolean pass = logger.between ((int)channel,
                                                    (double)(search_result[channel][edge_idx] - base_result[channel][edge_idx]), buffer);
                     if (!pass && !brokeOnFail)
                     {
                        NumberOfTests++;
                        NumberOfFails++;
                        BreakOnFail::create()->now("failed part 2", testName); // Stop on fail
                        brokeOnFail = TRUE;
                     }
                     else
                        NumberOfTests++;

                  }
               }
               else // Failing the search indicates a bad result
               {
                  char buffer[80];
                  sprintf (buffer, "timing search failure channel=%d edge=%d range=%7.3f-%7.3f\n",
                           channel, edge_idx, (edge_time[edge_idx]-10e-9)*1e9, (edge_time[edge_idx]+10e-9)*1e9); //SPR 161389 
                  logger.fail (channel, buffer);
                  BreakOnFail::create()->now("Calibration Search failed", testName);      // Stop on Error
                  NumberOfTests++;
                  NumberOfFails++;
               }
            }
            logger.setTestIDIncrement(1);
         } // End loop edge_idx
      } // End Loop baseIdx
   }
}
