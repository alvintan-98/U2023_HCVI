//******************************************************************************
//
//  Module : QTMU_Utils.cxx
//  Purpose: Utility functions, lookup tables, and constants shared by QTMU
//  cal, verify, and checker
//
// History
//
// 2011-04-14 armkhach Spr 133560 -Converted from DiagCriteria to tester->DLog().
//*****************************************************************************


// IMPORT LIBRARIES ************************************************************


#include "IDrivers/Qtmu/QtmuIDriver.h"
#include "QTMU_Utils.hxx"
#include "TraceMessage.h"                 // TRACE_MESSAGE_TYPE
#include "QtmuCk.h"                       // QtmuDcv_StartQtmu
#include "tm_globals.hxx"                 // EVt_CONNECTED_TO_TESTER

#define RESET_PUSHED        (tr_sp->reset_flag != EVs_RUN_MODE)


// These arrays map trigger channels to their corresponding signal inputs and
// vice versa.
const int signalMap[QTMU_TOTAL_INPUTS_PER_BOARD+1] = { 0,
   QTMU_SIGNAL1_A,   QTMU_SIGNAL1_B,   QTMU_SIGNAL2_A,   QTMU_SIGNAL2_B,
   QTMU_SIGNAL3_A,   QTMU_SIGNAL3_B,   QTMU_SIGNAL4_A,   QTMU_SIGNAL4_B,
   QTMU_SIGNAL1_A,   QTMU_SIGNAL2_A,   QTMU_SIGNAL3_A,   QTMU_SIGNAL4_A };

const int triggerMap[QTMU_TOTAL_INPUTS_PER_BOARD+1] = { 0,
   QTMU_TRIGGER1,   QTMU_TRIGGER1,   QTMU_TRIGGER2,   QTMU_TRIGGER2,
   QTMU_TRIGGER3,   QTMU_TRIGGER3,   QTMU_TRIGGER4,   QTMU_TRIGGER4,
   QTMU_TRIGGER1,   QTMU_TRIGGER2,   QTMU_TRIGGER3,   QTMU_TRIGGER4 };


// Print failure codes coming from the driver. These should only happen on
// coding errors, so hopefully a user will never see it.
void printDriverFail (const char *functionName,
                      int slot,
                      int channel)
{  
  char msg[512];
  snprintf(msg, sizeof(msg),"%s: driver call failed: failure code = %d", functionName,
           QtmuErrorCode());
  tester->DLogFailMessage(slot, channel, 0, "", msg);
}

// Get the current state of the comparators. Note that which comparator
// you are actually looking at will be determined by the input mux. Take care
// how it is set up.
bool getComparatorStatus (int slot, int input, int comparator)
{

   UINT state;
   bool rval = 0;
   rval |= (QtmuReadComparatorState(slot, signalMap[input], &state) != STISTATUS_OK);
   if (rval) {
      tester->DLogFailMessage(slot, input /*channel*/,
                              AUTONUM, "",  "getComparatorStatus:  failed calling QtmuReadComparatorState");
   }

   // state should have the value of TUCH0STAT or TUCH1STAT bits 4...6, i.e.
   // the un-latched real-time comparator outputs, already shifted right 4
   // bits.
   if (isQtmuTriggerInput(input))         return ((state     ) & 0x1);
   // aka Comp_Start
   if (comparator == COMP_VOL)        return ((state >> 1) & 0x1);
   // aka Comp_Stop
   if (comparator == COMP_VOH)        return ((state >> 2) & 0x1);
}



// Set the OVI to Max (or Min for a falling edge), then set the OVI to the
// reference level.  We do this to be sure to reset the hysteresis level.
// For use with the hysteresis test.
void 
setupOVISequence(StiVi *ovi, int slot, const char *seqName, int range, double
   level, int rising, int pulse_count)
{
   // 4 ranges:  2.8V direct, 2.8V filtered, 25V, 100V
   const unsigned int Range_Count = 4;
   double max_ovi[Range_Count] = {3.1, 3.1, 16,  16}; // Range of the OVI is +/-16V, but we don't want to send
   double min_ovi[Range_Count] = {-.3, -.3, -6, -16}; // 16V into the direct path.
   int oviSlot = OviSlotForCageSlot(slot);            // Find the OVI in the same cage as the QTMU
   const int wait = 200;   // micro-seconds
   double reset_level = (!rising) ? max_ovi[range] : min_ovi[range];

   // Select the lowest Voltage range which can handle
   // both voltages without range switching
   // (as opposed to 2 separate autorange decisions).
   double maxVoltage = fabs(level);
   if (fabs(reset_level) > maxVoltage)
     maxVoltage = fabs(reset_level);
   VI_RANGES vRange = ViFindVRangeEnum(oviSlot, maxVoltage);
   // double vRangeValue = ViGetRangeValue(vRange);
   // printf("Selected vRange = %gV for %gV to %gV swing\n", 
   //   vRangeValue, reset_level, level);

   //
   // Record OVI sequenceXS
   StiIDriver::ClearSequencer();
   StiIDriver::StartSequenceRecording(seqName);
   for (int counter = 0; counter < pulse_count; counter++)
   {
      ovi->SetVoltage(oviSlot, QTMU_CHECKER_OVI_CHANNEL, reset_level,
        50e-3, -50e-3, VI_RANGE_AUTO, vRange, VI_BAND_DEFAULT);
      StiIDriver::WaitWithSlotWrite(wait, slot);
      ovi->SetVoltage(oviSlot, QTMU_CHECKER_OVI_CHANNEL, level,
        50e-3, -50e-3, VI_RANGE_AUTO, vRange, VI_BAND_DEFAULT);
      StiIDriver::WaitWithSlotWrite(wait, slot);
   }
   StiIDriver::EndSequenceRecording();
}


// Start a measurement and test to see if it completed
int 
getTMUMeasured(unsigned int slot, unsigned int input, int wait_count)
{
   bool done = 0;
   int counter = 0;
   bool rval = 0;


   if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE; // detect reset
   rval |= ((QtmuStart(slot, signalMap[input])) != STISTATUS_OK); // Start TMU Measurement
   // Read TMU Result
   while (!done && counter++ < wait_count)
   {
      if (tr_sp->reset_flag != EVs_RUN_MODE) return false;
      if (EVt_CONNECTED_TO_TESTER) {
	 if (isQtmuTriggerInput(input))
	    rval |= (QtmuTriggerStatus (slot, signalMap[input], &done) != STISTATUS_OK);
	 else
	    rval |= (QtmuMeasurementStatus (slot, input, &done) != STISTATUS_OK);
      }
      else
	 done = 1;
      StiIDriver::WaitWithSlotWrite(1, slot);
   }
   if (rval)
      printDriverFail ("getTMUMeasured", slot, input);

   return ((done) ? 1 : 0); // return pass / failed result
}

// run an OVI sequence to trip the compare hysteresis from the right
// direction, then read the comparator output.
int
getCompStatus(int slot, int input, int comparator, const char *seqName)
{
   StiIDriver::StartSequence(seqName);
   StiIDriver::WaitForSequencer();
   StiIDriver::AbortSequence();
   int state = getComparatorStatus(slot, input, comparator);
   return (static_cast<int>(state));
}


// Binary search a comparator to find the transition between successful
// measurements and failed measurements.  This should be the level to which we
// have programmed the OVI pulse, so the comparator level ends up the same as
// the OVI reference level.
bool
level_search (int slot, int input, int comparator, int range, int invert,
   double ref_level, bool useSelfTest, double high_limit, double low_limit,
   double &midpoint, const char *seqName, int wait_count)
{
   const double ConvergeLimit = 1e-3;
   double high = high_limit, low = low_limit;
   int rval = 0;


   while (fabs (high - low) > ConvergeLimit)  
   {
      if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE; // detect reset

      midpoint = (high + low) / 2.0;                                // test level for this iteration of search
      //
      // program test level into comparator
      if (isQtmuTriggerInput(input))
	 QtmuSetVtrig (slot, input, midpoint);
      else
      {
	 QtmuSetVoh (slot, input, midpoint);
	 QtmuSetVol (slot, input, midpoint);
      }
      // Do the measurement. We don't care about the results, only if a
      // measurement was successfully taken. A successful measurement
      // indicates the comparator was in the passing range.  The
      // success/failure of the measurement is the basis of binary search.

      // This asserts Voh/Vol levels.
      rval |= (QtmuStart(slot, signalMap[input]) != STISTATUS_OK);
      int counter = 0;
      const int averaging = 5; // How many times to repeat the sample. For enhanced accuracy
      for (int averaging_idx = 0; averaging_idx < averaging; averaging_idx++)
      {
         if (useSelfTest)
	    counter += getTMUMeasured(slot, input, wait_count);
	 else
	    counter += getCompStatus(slot, input, comparator, seqName);

      }
      bool failed_measurement = (counter > averaging/2);
      if (!EVt_CONNECTED_TO_TESTER)                                         // Simulation mode results
	 failed_measurement = ((midpoint < (high_limit + low_limit)/2) ^ (comparator == COMP_VOL));

      if (failed_measurement)
	 low = midpoint;
      else
	 high = midpoint;
   } // while binary search

   bool passed = fabs (midpoint - low_limit) > 2*ConvergeLimit && fabs (midpoint - high_limit) > 2*ConvergeLimit;
   if (rval)
      printDriverFail("level_search", slot, input);

   return (passed && !rval);
}


