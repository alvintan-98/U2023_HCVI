//################################################################################
//
//   Copyrightx (C) Trillium A Division of LTX 2007. All rights reserved.
//
//   Module :   FX1_TMU_Path.cxx
//
//   Created:   Harrison T. Chu
//
//   Purpose:   Test object to verify TMU path.
//
//################################################################################


#include "TMU_Path.hxx"

#if !defined(EVM_TMU_HXX)
#include <EVm_TMU.h>
#endif

#if !defined(CHECKER_DLOG_HXX)
#include <checker_dlog.hxx>
#endif

#include <evIterator.hxx>
#include "testerbus/manager/TesterBusIf.h"

using namespace DCV;

static const int32 CMP_MSK      = 0x0000C000;
static const int32 CVL_CMP      = 0x00004000;
static const int32 CVH_CMP      = 0x00008000;
static const int32 DRIVE_NORMAL = 0x00000020;
static const int32 DRIVE_ON     = 0x00000023;
static const int32 DRIVE_OFF    = 0x00000022;
static const int   TMU_Board_Count = 4;
static const int32 CPM_first	   = 16;   //First location of pattern used by timing calibration.
static const int32 CPM_last	   = 128;  //Last  location of pattern used by timing calibration.

static const char *mode_names[]  = { "VOH rise", "VOH fall", "VOL rise", "VOL fall" };
static const char *input_names[] = { "Start", "Stop", "Trigger" };

enum TMUInput { TMUInput_Start, TMUInput_Stop, TMUInput_Count };
// enum TMUEdgeMode { TMUEdgeMode_VOHr, TMUEdgeMode_VOHf, TMUEdgeMode_VOLr, TMUEdgeMode_VOLf, TMUEdgeMode_Count };
enum TMUEdgeMode { TMUEdgeMode_VOHr,  TMUEdgeMode_Count };
// enum TMUTEDEdge { FirstRising_Rising, FirstRising_Falling, FirstFalling_Rising, FirstFalling_Falling, TMUTEDEdge_Count };
enum TMUTEDEdge { FirstRising_Rising, TMUTEDEdge_Count };
static double digital_input[TMU_Board_Count][TMUInput_Count][TMUEdgeMode_Count][PINS_PER_TPA];

void runTmuPath(Vx6DiagContext& pwtctx)
                        {TMU_Path trigger(pwtctx);  trigger.Execute();}

static void prepareTriggerSetup(int pec);

static void SetupPin(int start_pin, int stop_pin, boolean term)
{

   if (term)
   {
      tr_write_float(PEDVH, ~start_pin, 4.0, 0);  //Put cal pin DVL at termination voltage
      tr_write_float(PEDVL, ~start_pin,-1.0, 0);  //Put cal pin CVH at compare point
      tr_write_float(PEVREF,~start_pin, 2.0, 0);  //Put cal pin CVH at compare point
      tr_write_float(PECVH, ~start_pin, 3.0, 0);  //Put cal pin CVH at compare point
      tr_write_float(PECVL, ~start_pin, 1.0, 0);  //Put cal pin CVL at compare point
      tr_write_float(PEDVH, ~stop_pin,  4.0, 0);  //Put cal pin DVL at termination voltage
      tr_write_float(PEDVL, ~stop_pin, -1.0, 0);  //Put cal pin DVL at termination voltage
      tr_write_float(PEVREF,~stop_pin,  2.0, 0);  //Put cal pin CVH at compare point
      tr_write_float(PECVH, ~stop_pin,  3.0, 0);  //Put cal pin CVH at compare point
      tr_write_float(PECVL, ~stop_pin,  1.0, 0);  //Put cal pin CVL at compare point
   }
   else
   {
      tr_write_float(PEDVH,~start_pin, 0.0, 0);  //Put cal pin DVL back to drive voltage
      tr_write_float(PEDVL,~start_pin, 0.0, 0);  //Put cal pin DVL back to drive voltage
      tr_write_float(PEVREF,~start_pin, 0.0, 0); //Put cal pin CVH back out of the way
      tr_write_float(PECVH,~start_pin, 0.0, 0);  //Put cal pin CVH back out of the way
      tr_write_float(PECVL,~start_pin, 0.0, 0);  //Put cal pin CVL back out of the way
      tr_write_float(PEDVH,~stop_pin, 0.0,  0);  //Put cal pin DVL back to drive voltage
      tr_write_float(PEDVL,~stop_pin, 0.0,  0);  //Put cal pin DVL back to drive voltage
      tr_write_float(PEVREF,~stop_pin, 0.0, 0);  //Put cal pin CVH back out of the way
      tr_write_float(PECVH,~stop_pin, 0.0,  0);  //Put cal pin CVH back out of the way
      tr_write_float(PECVL,~stop_pin, 0.0,  0);  //Put cal pin CVL back out of the way
   }
}


static void Preset_pin(DiagPinInfo& pinInfo)
{
   int i, pin;

   for (i = 0; i < pinInfo.noEntries; i++)
   {
      if (tr_sp->reset_flag != EVs_RUN_MODE) break;
      pin = pinInfo.availPins[i];
      tr_write_float(PEDVH,~pin, 0.0, 0);                  //Put cal pin DVL back to drive voltage
      tr_write_float(PEDVL,~pin, 0.0, 0);                  //Put cal pin DVL back to drive voltage
      tr_write_float(PEVREF,~pin, 0.0, 0);                 //Put cal pin CVH back out of the way
      tr_write_float(PECVH,~pin, 0.0, 0);                  //Put cal pin CVH back out of the way
      tr_write_float(PECVL,~pin, 0.0, 0);                  //Put cal pin CVL back out of the way
   }
}
static void mux_desel(int start_pin, int stop_pin)
{
   tr_write_int (PSTMUX, ~start_pin, 0x8080, 0);
   tr_write_int (PSTMUX, ~stop_pin, 0x8080, 0);
   tr_write_int (TMUSEL, ~start_pin, 0x24, 0);            // initialize
   tr_write_int (TMUSEL, ~stop_pin, 0x24, 0);             // initialize
   tr_write_int (TMUSEL2, ~start_pin, 0x8080, 0);         // initialize
   tr_write_int (TMUSEL2, ~stop_pin, 0x8080, 0);          // initialize
}

TMU_Path::TMU_Path(Vx6DiagContext& Pwtctx) :
                  Vx6DiagTestObjectBase(Pwtctx),
                  execPatt(PreExecMicroFlow, PostExecMicroFlow),
                  stopCount(0)
                  {};

/////////////////////////////////////////////////////////////////////////////////////////
//                 Main function
/////////////////////////////////////////////////////////////////////////////////////////

void TMU_Path::Execute() {
    int i = 0;
    int32 pstmux, tmusel, tmusel2;
    //char temp_message[256];
    initializeNormalRun(dlogModeEnum, execPatt);
   const int REPEAT_COUNT = 20;
   double tp_lengthOffset = 0;                // TP Length
   ev_multi_float measurements;
   EV_Pgid temp_pin;
   int32 tmu;
   int32 channel;
   int32 status;
   int32 mode;
   int32 refchan[TMU_Board_Count] = {-1, -1, -1, -1}; // Each crate has its own reference channel
   int32 input = 0;
   int32 repeat_count = REPEAT_COUNT;
   int32 repeat_index;
   double repeat_min = TR_NO_FLOAT;
   double repeat_max = TR_NO_FLOAT;
   double repeat_accum = 0;
   double repeat_data[2048];
   double ref_measurement = TR_NO_FLOAT;     // Used to normalize start to stop inputs.
   bool installedTMU[TMU_Board_Count];
   int numOfMode = GenericInt_1 >= TR_NO_INT ? TMUEdgeMode_Count : GenericInt_1;// Speed up the test.
   //int tmu_first_chan, tmu_last_chan;
   int entries = Entries(pinInfo, BdEnumToBd(BdType));
   DiagCriteriaFlt logger;

   EV_Pgid start_chan_res = 0;
   EV_Pgid stop_chan_res = 0;
   EV_Pgid channel_res = 0;
   EV_Pgid crate_ref_res[TMU_Board_Count] = {-1, -1, -1, -1};
   EV_Pgid valid_pins = pinInfo.GetValidPins();
   evPinIterator   pinLoop(valid_pins);
   pinLoop.Start();
   static bool simMode = LTXC::Core::TesterBusIf().isSimMode();

   //initalize installedTMU
   for( int  i = 0 ; i < TMU_Board_Count ; ++i)
	   installedTMU[i] = false;
   
   Preset_pin(pinInfo);
   if (!simMode)
   {
      status = EVm_InitTMU();
      if (!(status ==  MSD_UNSUPPORTED_HW)) // CTMU not found
      {
         EVm_SetTMUNominalCalFactors();     // Be sure to run cal with uncalibrated TMUs
         EVm_InstalledTMUs(installedTMU);
      }
   }
   else
   {
      installedTMU[0] = installedTMU[1] =
	 installedTMU[2] = installedTMU[3] = TRUE;
   }
   // Setup Pattern
   loadFile(PatternFile,TimingFile);

   for (tmu = 0; tmu < TMU_Board_Count; tmu++) // Loop over multiple TMUs
   {
      if (!installedTMU[tmu])      // Check to see if this TMU is installed
	 continue;
      // define the range of channels to be calibrated for each TMU board;
      int tmu_first_chan, tmu_last_chan;
      switch (tmu) {
	 case 0: tmu_first_chan = 0; tmu_last_chan = PINS_PER_TPA; break;
	 case 1: tmu_first_chan = 128; tmu_last_chan = 256; break;
	 case 2: tmu_first_chan = 256; tmu_last_chan = 512; break;
	 case 3: tmu_first_chan = 384; tmu_last_chan = 512; break;
	 default: printf ("should never happen\n");
      }
      pinLoop.Start();
      for (i = 0; i < entries; i++)
      {
         if (tr_sp->reset_flag != EVs_RUN_MODE) break; // Check for reset

         channel = pinAvailable(pinInfo, i,BdEnumToBd(BdType));

         if ((channel%512) < tmu_first_chan || (channel%512) > tmu_last_chan) break;
         // Loop over modes (VOHr, VOHf, VOLr, VOLf)

         if (channel%PINS_PER_PE == 0) DLog.Printf(".");
         channel_res = pinLoop.Next();
         for (mode = 0; mode < numOfMode; mode++)
         {
            // Loop over inputs (start / stop)
            for (input = 0; input < TMUInput_Count; input++)
            {
               // select the reference channel for these measurements
               // refchan[tmu] = (channel/PINS_PER_PE)*PINS_PER_PE;
               refchan[tmu] = channel;  // use same channel for both stop and start to check out both path.
               prepareTriggerSetup(refchan[tmu]);
               crate_ref_res[tmu] = channel_res;
               status = MSD_OK;
               int samples = 1;
               MSD_TMU_INPUT meas_comparator, start_comp, stop_comp, ref_comparator = MSD_TMU_CMPHI_INPUT;
               MSD_TMU_EDGE meas_edge, start_edge, stop_edge, ref_edge = MSD_TMU_RISING_EDGE;
               int32 start_chan, stop_chan;
               //boolean comphi;
               switch (mode)
               {
                  case 0: meas_comparator = MSD_TMU_CMPHI_INPUT; // VOH Rising
                     meas_edge = MSD_TMU_RISING_EDGE;
                     //comphi = TRUE;
                     break;
                  case 1: meas_comparator = MSD_TMU_CMPHI_INPUT; // VOH Falling
                     meas_edge = MSD_TMU_FALLING_EDGE;
                     //comphi = TRUE;
                     break;
                  case 2: meas_comparator = MSD_TMU_CMPLO_INPUT; // VOL Rising
                     meas_edge = MSD_TMU_RISING_EDGE;
                     //comphi = FALSE;
                     break;
                  case 3: meas_comparator = MSD_TMU_CMPLO_INPUT; // VOL Falling
                     meas_edge = MSD_TMU_FALLING_EDGE;
                     //comphi = FALSE;
                     break;
                  default: printf("No such edge mode\n");
                     continue;
               }
               // Configure which input we are measuring, and which is being used as a reference
               if (input == TMUInput_Start)
               {
                  start_chan = channel;
                  stop_chan = refchan[tmu];
                  start_chan_res = channel_res;
                  stop_chan_res = crate_ref_res[tmu];
                  start_edge = meas_edge;
                  stop_edge = ref_edge;
                  start_comp = meas_comparator;
                  stop_comp = ref_comparator;
               }
               else if (input == TMUInput_Stop)
               {
                  start_chan = refchan[tmu];
                  stop_chan = channel;
                  start_chan_res = crate_ref_res[tmu];
                  stop_chan_res = channel_res;
                  start_edge = ref_edge;
                  stop_edge = meas_edge;
                  start_comp = ref_comparator;
                  stop_comp = meas_comparator;
               }
               else
                  printf ("Error: Unknown input\n"); // Should never happen
               SetupPin (start_chan,stop_chan, TRUE);    // Setup Channel for mode

               // Repeatability test
               repeat_min = TR_NO_FLOAT;
               repeat_max = TR_NO_FLOAT;
               repeat_accum = 0;
               repeat_index = 0;
               for (int index = 0; index < repeat_count; index++)
                  repeat_data[index] = TR_NO_FLOAT;

               if (TR_DEBUG(TIMING_CAL, BIT_9, FALSE))
                  repeat_count = REPEAT_COUNT;
               else if (input == TMUInput_Start && mode == TMUEdgeMode_VOHr && channel == refchan[tmu])
                  repeat_count = GenericInt_3 >= TR_NO_INT ? REPEAT_COUNT : GenericInt_3; // the reference measurement is important, lets take a few samples
               // to get the variability down
               else
                  repeat_count = GenericInt_3 >= TR_NO_INT ? REPEAT_COUNT : GenericInt_3; // for debug purpose
               char bp_buf[512], bp1_buf[512];
               for (int repeat = 0; repeat < repeat_count; repeat++)
               {
                  if (tr_sp->reset_flag != EVs_RUN_MODE) break; // Check for reset
                  sprintf (bp_buf, "Before TMU Measurement. Start channel = %d, Stop channel = %d\n", start_chan, stop_chan);
                  DLog.HaltOnTest (bp_buf);
                  if ((!simMode) || (TR_DEBUG(TIMING_CAL, BIT_21, FALSE)))
                  {
                     // Take measurement
                     status |= EVm_SelectTMUInput(MSD_TMU_PIN_INPUT);
                     status |= EVm_SetTMUDelayMeasure(stop_chan_res, start_chan_res,
                                                      start_edge,   // Start Edge
                                                      stop_edge,    // Stop Edge
                                                      samples,      // Sample Count
                                                      start_comp,   // Start comparator
                                                      stop_comp);   // Stop comparator
                     status |= EVm_SetTMUArm(MSD_TMU_ARM_IMMEDIATELY, FALSE);
                     //  Force all bus writes to flush before starting the TMU measurements.
                     int dummy_rd = tr_read_int(TPA_0, TMUSEL, ~refchan[tmu], 0);
                     EVm_TMUWait(20e-6);
                     status |= EVm_TMUStart();
                     tmusel = tr_read_int(TPA_0, TMUSEL, ~refchan[tmu],0);
                     tmusel2 = tr_read_int(TPA_0, TMUSEL2, ~refchan[tmu],0);
                     pstmux = tr_read_int(TPA_0, PSTMUX, ~channel,0);
                     sprintf (bp1_buf, "After setup TMU for Measurement.\n Start channel = %d, Stop channel = %d, tmusel = 0x%8X, tmusel2 = 0x%8X, pstmux = 0x%8X\n", start_chan, stop_chan, tmusel ,tmusel2, pstmux);
                     DLog.HaltOnTest (bp1_buf);
                     execPatt.start(GenericInt >= TR_NO_INT ? 0x3000 : GenericInt);
                     status |= EVm_TMUWait(1e-3);
                     if (!status)
                        status |= EVm_GetTMUMeasurements(TCH(channel), &measurements);
                     tr_write_int(TSSMODE, ~0, 0x82, 0);   // Stop tester loop
                  }
                  else
                  {  // Simulation mode values
                     measurements = ((channel % 64) * 25e-12) + (mode * 5e-12) + ((mode == 1 || mode == 3) ? 30e-9 : 0);
                  }
                  // Track repeatability data
                  repeat_min = (repeat_min == TR_NO_FLOAT) ? (double)measurements : (((double)measurements == TR_NO_FLOAT) ? repeat_min : ((repeat_min < (double)measurements) ? repeat_min : (double)measurements));
                  repeat_max = (repeat_max == TR_NO_FLOAT) ? (double)measurements : (((double)measurements == TR_NO_FLOAT) ? repeat_max : ((repeat_max > (double)measurements) ? repeat_max : (double)measurements));
                  repeat_accum += measurements;
                  repeat_index++;
                  repeat_data[repeat] = measurements;
               }
               //
               // Check measurement for validity
               if (status)
               {
                  // print error message
                  printf ("*** Error: FXTMU Path Check: TMU Driver failure %d: channel=%d mode=%s\n",
                          status, channel, mode_names[mode]);
                  if (channel == refchan[tmu]) // If channel failed and this is the reference channel, reset it to -1
                     refchan[tmu] = -1;

                  digital_input[tmu][input][mode][channel] = TR_NO_FLOAT;
                  DLog.HaltOnError("TMU Patch Check -- Halt On Error in TMU Patch Check");
		  logger.fail(channel);
                  NumberOfFails++;
                  NumberOfTests++;
                  continue; // Skip the datalogging
               }
               if (TR_DEBUG(TIMING_CAL, BIT_9, FALSE)) {
                  double sum_of_squares = 0.0;
                  double stdev = 0.0;
                  double average = (repeat_accum / repeat_index);
                  for (int it = 0; it < repeat_count; it++) {
                     sum_of_squares = sum_of_squares +
                        (repeat_data[it] - average) * (repeat_data[it] - average);
                  }
                  if ((repeat_count > 1) && (sum_of_squares >= 0)) {
                     stdev = sqrt(sum_of_squares/(repeat_count-1));
                  }
                  else {
                     stdev = 0.0;
                  }

                  printf ("TMU delay repeatability refchan=%d channel=%d %s mode=%s min=%fnS max=%fnS avg=%fnS spread=%fnS stdev=%fns\n",
                          refchan[tmu], channel, input_names[input], mode_names[mode],
                          (float)repeat_min*1e9, (float)repeat_max*1e9, (float)average*1e9,
                          (float)(repeat_max - repeat_min)*1e9,
                          (float)stdev*1e9);
               }

               if (repeat_index > 1)
                  measurements = repeat_accum / repeat_index;

               if (input == TMUInput_Start && mode == TMUEdgeMode_VOHr && channel == refchan[tmu])
                  ref_measurement = measurements;

               if (input == TMUInput_Stop && mode == TMUEdgeMode_VOHr && channel == refchan[tmu])
                  measurements = ref_measurement;

               tp_lengthOffset = 0;// does not care what the tp_lengthOffset is
               if (input == TMUInput_Start)
               {
                  digital_input[tmu][input][mode][channel] = (float)measurements - ref_measurement + tp_lengthOffset;
               }
               else
               {
                  digital_input[tmu][input][mode][channel] =(-1 * (float)measurements) - tp_lengthOffset;
               }
               //
               // See if measurement is in range
               char buffer[256];
	       logger.setTarget(0.0);
	       logger.setBounds(-35e-9, 35e-9);
	       logger.setUnit('S');
               sprintf (buffer, "%s %s measurement", input_names[input], mode_names[mode]);
	       if (!logger.between(channel, buffer, digital_input[tmu][input][mode][channel]))
               {
                  digital_input[tmu][input][mode][channel] = TR_NO_FLOAT; // TBD Figure out why this messes up the cal file
                  DLog.HaltOnError("TMU Patch Check -- Halt On Error in TMU Patch Check");
                  NumberOfFails++;
               }
	       logger.setTestID(0);
               NumberOfTests++;
               SetupPin (start_chan, stop_chan, FALSE);    // Setup Channel for mode
               mux_desel(start_chan, stop_chan);
            } // Input Loop
         }  // Mode Loop
      } // Channel Loop
   } // TMU Loop

}

//*********************************************************************************/
//*********************************Local Function**********************************/
//*********************************************************************************/

int TMU_Path::loadFile(const char* PatFile, const char* TmgFile) {
   DiagLoaders load;
   int32 Err;
   boolean  loaded = FALSE;
   int32 sequenceloadaddress = 0;
   int32 stpcnt = 0;

  // **************************************************************************************
  // *  Load the Pattern, Timing and sequence table Objects
  // **************************************************************************************
   loaded = load.both(PatFile, &pinInfo, TmgFile, NoMarkerCal, clkselEnum, BdEnumToBd(BdType));

   if (loaded && *SequenceTableName)
   {
      loaded = load.setSequence(SequenceTableName);
      sequenceloadaddress = tr_read_int(TPA_0, SQST, ~0, &Err);

      tr_write_int(DPASTR,  ~0, sequenceloadaddress, 0);

      stpcnt    = (((tr_read_int(TPA_0, SQSO, ~0, &Err)&0xE0000000) == 0) ||
                   ((tr_read_int(TPA_0, SQSO, ~0, &Err)&0xE0000000) == 0x20000000)) ?
         (tr_read_int(TPA_0, CPASOC, ~0, &Err)) :
         ((tr_read_int(TPA_0, SQSO, ~0, &Err)&0xE0000000) == 0x40000000) ?
         (tr_read_int(TPA_0, SQCN,   ~0, &Err)) :
         1023;
   }

   stopCount = ((GenericInt_1 >= TR_NO_INT) || (GenericInt_1 <= 0)) ? stpcnt : GenericInt_1;


   return loaded ;
}


void prepareTriggerSetup(int pec)
{
   int cchn = pec;

   //setup timeset for clock
   tr_write_int(TSPTRCTC,~0,0x80,0);
   tr_write_int(TGD12EVCTC,~cchn,0x0a300a2,0);
   tr_write_int(TGD34EVCTC,~cchn,0x0a000a4,0);
   tr_write_int(TGD1CTC,~cchn,0x000,0);
   tr_write_int(TGD2CTC,~cchn,0x200,0);
   tr_write_int(TGD3CTC,~cchn,0x0,0);
   tr_write_int(TGD4CTC,~cchn,0x0,0);
   tr_write_int(TSPTRCTC,~0,0x81,0);
   tr_write_int(TGD12EVCTC,~cchn,0x0a300a2,0);
   tr_write_int(TGD34EVCTC,~cchn,0x0a000a5,0);
   tr_write_int(TGD1CTC,~cchn,0x000,0);
   tr_write_int(TGD2CTC,~cchn,0x200,0);
   tr_write_int(TGD3CTC,~cchn,0x0,0);
   tr_write_int(TGD4CTC,~cchn,0x0,0);

//    EVt_delay(1, "Delay added", __FILE__, __LINE__);
}
//   tr_write_int (FAFMTMD,   ~cchn,  0x20,       0);

//    tr_write_int (FATSPTR,   ~cchn,  0x80,       0);
//    tr_write_float (TGD1,    ~cchn,  0.0e-9,     0);
//    tr_write_float (TGD2,    ~cchn,  0.0e-9,     0);
//    tr_write_float (TGD3,    ~cchn,  0.0e-9,     0);
//    tr_write_float (TGD4,    ~cchn,  0.0e-9,     0);
//    tr_write_int (TGD12EV,   ~cchn,  0x00a500a0, 0);
//    tr_write_int (TGD34EV,   ~cchn,  0x00a000a0, 0);

//    tr_write_int (FATSPTR,   ~cchn,  0x81,       0);
//    tr_write_float (TGD1,    ~cchn,  0.0e-9,     0);
//    tr_write_float (TGD2,    ~cchn,  0.0e-9,     0);
//    tr_write_float (TGD3,    ~cchn,  0.0e-9,     0);
//    tr_write_float (TGD4,    ~cchn,  0.0e-9,     0);
//    tr_write_int (TGD12EV,   ~cchn,  0x00a400a0, 0);
//    tr_write_int (TGD34EV,   ~cchn,  0x00a000a0, 0);

// }
