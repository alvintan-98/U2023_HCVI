////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 2002 by LTX,                 //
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
// Author:  Peter A Reiter
// Module:  EVe_TimeSearch.cxx
// Created: Nov 17, 2003
// Description: ETIC for timing calibration search
//
// History:
//    11-17-03  par  Initial version
//    04/23/04  -mpb- SPR  85951 - Add max_fails argument.
//    05/10/13  -mpb- SPR 104010 - Add need_cpm_reload argument.

#include <etic/EVe_TimeSearch.hxx>

#ifdef TPA
#include <stdio.h>

#if !defined(PATTERN_LOAD_H)
#include <pattern_load.h>
#endif

tr_float_t rd_cal_FATG1_DWC(reg_names, int32 pin, int32 value, int32 eventnum);
tr_float_t rd_cal_FATG2_DWC(reg_names, int32 pin, int32 value, int32 eventnum);
tr_float_t rd_cal_FATG3_DWC(reg_names, int32 pin, int32 value, int32 eventnum);
tr_float_t rd_cal_FATG4_DWC(reg_names, int32 pin, int32 value, int32 eventnum);
tr_float_t rd_cal_FATG1_RWC(reg_names, int32 pin, int32 value, int32 eventnum);
tr_float_t rd_cal_FATG2_RWC(reg_names, int32 pin, int32 value, int32 eventnum);
tr_float_t rd_cal_FATG3_RWC(reg_names, int32 pin, int32 value, int32 eventnum);
tr_float_t rd_cal_FATG4_RWC(reg_names, int32 pin, int32 value, int32 eventnum);
tr_float_t rd_cal_PECVH(reg_names, int32 channel, int32 level, int32);
tr_float_t rd_cal_PECVL(reg_names, int32 channel, int32 level, int32);
tr_float_t rd_cal_PEDVH(reg_names, int32 channel, int32 level, int32);
tr_float_t rd_cal_PEDVL(reg_names, int32 channel, int32 level, int32);
#endif

const reg_names marker_def[] = {FATG1, FATG2, FATG3, FATG4};
bool isTimeRegister (reg_names reg)
{
   return (reg == TGD1 || reg == TGD2 || reg == TGD3 || reg == TGD4 || 
           reg == TGR1 || reg == TGR2 || reg == TGR3 || reg == TGR4 || 
           reg == FATG1 || reg == FATG2 || reg == FATG3 || reg == FATG4);
}
bool isLevelRegister (reg_names reg)
{
   return (reg == PECVH || reg == PECVL || reg == PEDVH || reg == PEDVL);
}
ETIC_DEFINITIONS(EVe_TimeSearch);
#if !TPA
EVe_TimeSearch::
EVe_TimeSearch (int32 search_pins_arg[PINS_PER_TPA],// array of flags definining list of pins to search
                reg_names registers_arg[REGISTER_COUNT],     // Search Marker Array
                int32 timeset_arg[REGISTER_COUNT],    // Search Timeset Array
                boolean compare_mux_arg,            // Set is compare is muxed
                double first_attempt_arg,           // Location of first attempt
                double limit_arg,                   // Limit of search
                boolean drive_mux_arg,              // Set if drive is muxed
                int32 fail_cnt,                     // How many fails to look for
                bool use_calibrated_values_arg, 
                bool ssyncIntClkSearch_arg,         // Search source / sync internal clock search
                int search_type_arg, 
                double pattern_timeout_arg,
                bool need_cpm_reload_arg,
                int care_pin_offset_arg)


   : EVe_BaseEtic(TPA_EticId, LocalEticName, __FILE__, __LINE__, ev_MinorId::NIL),
     compare_mux(compare_mux_arg), drive_mux(drive_mux_arg),
     first_attempt(first_attempt_arg), limit(limit_arg), max_fails(fail_cnt), 
     use_calibrated_values(use_calibrated_values_arg), ssyncIntClkSearch(ssyncIntClkSearch_arg),
     search_type(search_type_arg), 
     pattern_timeout(pattern_timeout_arg),
     cpm_reload(need_cpm_reload_arg),
     care_pin_offset(care_pin_offset_arg)
{
   SetStatusBits(EVe_BaseEtic::InternalEtic);  /* Makes it work like an RTUS */

   COPY_ETIC_DATA(EVe_TimeSearch);
    
   for (int index = 0; index < PINS_PER_TPA; index++) {
      search_pins[index] = search_pins_arg[index];
      // initialize return arrays
      results[index] = -1;
      status[index] = -1;
   }
   for (int index = 0; index < REGISTER_COUNT; index++) {
      timeset[index] = timeset_arg[index];
      registers[index] = registers_arg[index];
   }
}
#endif

#if TPA
//
// This class is the guts of the time search. It takes the search parameters and the
// results of each iteration of the search. It calulates the next value to be tested
// in the search. It also figures out when the search is done or has overrun its limit
class Time_Search_Adjust {
public:
    int32 first_search_value; // initial search value
    int32 search_value;       // current search value
    int32 limit_value;        // search value limit
    int32 last_pass_value;    // search value of last passing iteration
    int32 last_pass_cnt, last_fail_cnt; // fail counts of last passing / failing iterations of search
    int32 binary_low_limit;
    int32 binary_high_limit;
    int32 loop_count;
    int search_type;
    boolean search_incr;     // Does search value increment or decrement?
    boolean first_exe;       // flag indicating first execution of the search
    boolean init_cond;       // the pass/fail result of the first test
    boolean done;            // search complete

    Time_Search_Adjust(){ };
    Time_Search_Adjust(int32 first_search_value_arg, int32 limit_value_arg, int32 max_fails, int search_type_arg)
    {
       init (first_search_value_arg, limit_value_arg, max_fails, search_type_arg);
    }
    void init (int32 first_search_value_arg, int32 limit_value_arg, int32 max_fails, int search_type_arg);
    int32 get_search_value() { return search_value; }
    int32 adjust (int32 fail_cnt);
    double fine_adjust ();
    boolean get_done() { return done; }
    boolean get_out_of_range()
    {
       boolean out_of_range = (!first_exe && ((abs(search_value - first_search_value) < 10) || (abs(search_value - limit_value) < 10)));                         
       return out_of_range;
    }
};

// Initialize parameters of the search
void Time_Search_Adjust::
init(int32 first_search_value_arg, int32 limit_value_arg, int32 max_fails, int search_type_arg)
{
   first_search_value = first_search_value_arg;
   limit_value = limit_value_arg; 
   search_incr = (search_value < limit_value) ? TRUE : FALSE;
   done = FALSE;
   loop_count = max_fails;
   search_type = search_type_arg;

   switch (search_type)
   {
      case TimeCalSearchOptions::BinaryPassToFail:      
         binary_low_limit = first_search_value;
         binary_high_limit = limit_value;
         search_value = (binary_low_limit + binary_high_limit) / 2;
         first_exe = FALSE;
         break;
      case TimeCalSearchOptions::BinaryFailToPass:      
         binary_low_limit = limit_value;
         binary_high_limit = first_search_value;
         search_value = (binary_low_limit + binary_high_limit) / 2;
         first_exe = FALSE;
         break;
      default:      
         search_value = first_search_value;
         first_exe = TRUE;
         break;
   }
}

// Takes the fail count of the current iteration (number of fails out of loop_count) and calculates
// the search value for the next iteration. Also figures out when the search is done
int32 Time_Search_Adjust::
adjust (int32 fail_cnt) 
{
   boolean pass_fail = (fail_cnt < (loop_count/2)) ? TRUE : FALSE;

   if (first_exe)
   {
      if (pass_fail)
      {
         binary_low_limit = first_search_value;
         binary_high_limit = limit_value;
      }
      else
      {
         binary_low_limit = limit_value;
         binary_high_limit = first_search_value;
      }
      first_exe = FALSE;
   }
   else
   {
      if (pass_fail)
      {
         last_pass_cnt = fail_cnt;
         binary_low_limit = search_value;
      }
      else
      {
         last_fail_cnt = fail_cnt;
         binary_high_limit = search_value;
      }
   }
   search_value = (binary_low_limit + binary_high_limit) / 2;
   done = (abs(binary_high_limit - binary_low_limit) == 1);
  
   TR_DEBUG5 (TIMING_CAL, BIT_1, FALSE,
              "adjust_binary_search binary_low=%d fail_cnt=%d binary_high=%d search_value=%d done=%d\n",
             binary_low_limit, fail_cnt, binary_high_limit, search_value, done);
   return search_value;
}

// Takes the fail count from the last passing and failing iterations of the search and creates a 
// fine adjustment to the search results based on those values
double Time_Search_Adjust::fine_adjust ()
{
   // To adjust the search result for sub-LSB accuracy we take the difference in fail count between our search result and the
   // ideal transition point of loop_count/2 fails, we divide this by the change in fail count resulting from a one LSB shift in the search value.
   // This should give us the fraction of a LSB that we are off from the center of the transition point.
   // Notes to consider in these calculation:
   // last_pass_count is a passing result and therefore < loop_count/2
   // last_fail_count is a failing result and therefore > loop_count/2
   // So, fail_cnt_per_lsb and fail_cnt from ideal will always be positive.
   // binary_low_limit is the value closest to the transition on the passing side.
   boolean pass_to_fail = binary_low_limit < binary_high_limit;       // true for a pass to fail search, false for a fail to pass search
   double fail_cnt_per_lsb = (last_fail_cnt - last_pass_cnt);      // the change in fail count over a single LSB increment
   double fail_cnt_from_ideal = ((loop_count/2) - last_pass_cnt);  // the number of fail counts we are off from the ideal 50/50 point of loop_count/2
   double correction_val = fail_cnt_from_ideal / fail_cnt_per_lsb; // the sub-LSB correction for the search result
   double corrected_search_result;
   if (pass_to_fail)
      corrected_search_result = (binary_low_limit + correction_val); // add the correction to the search result
   else
      corrected_search_result = (binary_low_limit - correction_val); // subtract the correction from the search result
      
   TR_DEBUG5(TIMING_CAL, BIT_1, FALSE,
            "fine_adjust: last_pass_cnt=%d, last_fail_cnt=%d, binary_low_limit=%d, binary_high_limit=%d, corrected_search=%f\n",
            last_pass_cnt, last_fail_cnt, binary_low_limit, binary_high_limit, corrected_search_result);
   return (corrected_search_result);
}
   

double EVe_TimeSearch::
getCalFactor (reg_names cal_reg, int channel, double level)
{
   double cal_factor = 0;

   switch (cal_reg)
   {
      case TGD1: cal_factor = use_calibrated_values ? rd_cal_FATG1_DWC((reg_names)0, channel, 0, 0) : 0; break;
      case TGD2: cal_factor = use_calibrated_values ? rd_cal_FATG2_DWC((reg_names)0, channel, 0, 0) : 0; break;
      case TGD3: cal_factor = use_calibrated_values ? rd_cal_FATG3_DWC((reg_names)0, channel, 0, 0) : 0; break;
      case TGD4: cal_factor = use_calibrated_values ? rd_cal_FATG4_DWC((reg_names)0, channel, 0, 0) : 0; break;
      case TGR1: cal_factor = use_calibrated_values ? rd_cal_FATG1_RWC((reg_names)0, channel, 0, 0) : 0; break;
      case TGR2: cal_factor = use_calibrated_values ? rd_cal_FATG2_RWC((reg_names)0, channel, 0, 0) : 0; break;
      case TGR3: cal_factor = use_calibrated_values ? rd_cal_FATG3_RWC((reg_names)0, channel, 0, 0) : 0; break;
      case TGR4: cal_factor = use_calibrated_values ? rd_cal_FATG4_RWC((reg_names)0, channel, 0, 0) : 0; break;
      case PECVH: cal_factor = use_calibrated_values ? rd_cal_PECVH((reg_names)0, channel, (int32)level, 0) : -2; break;
      case PECVL: cal_factor = use_calibrated_values ? rd_cal_PECVL((reg_names)0, channel, (int32)level, 0) : -2; break;
      case PEDVH: cal_factor = use_calibrated_values ? rd_cal_PEDVH((reg_names)0, channel, (int32)level, 0) : -2; break;
      case PEDVL: cal_factor = use_calibrated_values ? rd_cal_PEDVL((reg_names)0, channel, (int32)level, 0) : -2; break;
   }
   return cal_factor;
}

double EVe_TimeSearch::getLSB (reg_names reg)
{
   return (isTimeRegister(reg) ? ev_conf.GetMarkerLSB() : 135.4e-6);
}

double EVe_TimeSearch::convertToFloat (double value, reg_names reg, int channel)
{
   double floatValue = value * getLSB(reg);
   double calFactor = getCalFactor (reg, channel, floatValue);
   return (floatValue + calFactor);
}

int EVe_TimeSearch::convertToInt (double value, reg_names reg, int channel)
{
   double calFactor = getCalFactor (reg, channel, value);
   int intValue = int((value - calFactor) / getLSB(reg));
   return intValue;
}
/****************************************************************************
 *                         Run the pattern                                *
 ****************************************************************************/
void EVe_TimeSearch::
RunPat()
{
   int32 trycnt = 1;
   const float Pattern_Poll_Delay = 1.0e-6;
   const int32 Pattern_Poll_Count = (const int32)(pattern_timeout / Pattern_Poll_Delay);
   int32 clock = 0, busy_status;
   int32 rdval;

   //
   // Start pattern running
   do
   {
      rdval = evReg.Read(TSSMODE, 0) & 0x1;  //look for DOIT bit to be still set
      if (rdval == 1)
      {
         TR_DEBUG1(TIMING_CAL, BIT_4, FALSE, "DOIT bit not clear on try #%d\n", trycnt);
         evReg.Write(TSSMODE, -1, 0x2);  //Attempt to clear DOIT bit
      }
      trycnt++;
   } while ((trycnt < 5) && (rdval == 1));

   if (rdval == 1)
      printf("*****ERROR***** DOIT bit won't go away!!!!!\n");

   evReg.Write(TSSMODE, -1, 3);
   
   evReg.Read(TSSMODE, 0)/* & 0x1*/;  //dummy read, VX4 searches fail without this (not sure why)

   //
   // wait for pattern to complete or time out
   do {
      if (ev_tpa_pause_flag) return;

      ev_delay (Pattern_Poll_Delay); // wait for pattern to complete

      busy_status = evReg.Read(TSSMODE, 0);
      ++clock;
   }
   while ((busy_status & EVr_AC_BUSY_BIT) && (clock <= Pattern_Poll_Count));

   if (clock > Pattern_Poll_Count)
   {
      printf("**FAIL** - Pattern Timed Out!!!. \n");
      evReg.Write(TSSMODE, -1, 0x00A0A00A);
   }
}


void EVe_TimeSearch::
Execute()
{
   Time_Search_Adjust search_adjust[PINS_PER_TPA]; // the class that tracks each search
   boolean done;                                   // flag searches done
   int current_timeset = timeset[0];               // Tracks what FATSPTR is currently set to
   //
   // Hardware initialization
   ////////////////////////////////////////////////////////
   evReg.Write (CPATM1, 0, 0x8);             // Mode = Stop disabled
   evReg.Write (CBALL, 0, 3);		     // Write to all pins
   evReg.Write (FATSPTR, 0, timeset[0] | EVr_FATSPTR_WP); // select the cal timeset on all pins
   evReg.Write (FAFMTMD, 0, 0x200000);       // Unmask all fails into RELOG
   evReg.Write (FAPFM, 0, 0xAAAAAAAA);       // Unmask pin fails
   evReg.Write (CBALL, 0, 2);		     // Turn off write to all pins      

   // SPR 104010
   // If flag is set, mark CPM as dirty
   /////////////////////////////////////////////////////////
   if (cpm_reload)
      PatternManagement::ForceCpmReload (16, 127);
   //
   // Init Time_Search_Adjust class instances
   /////////////////////////////////////////////////////////
   for (int channel = 0; channel < PINS_PER_TPA; channel++)
   {
      // skip pins not in search list, or odd pins in comp mux mode, or even pins in drive mux mode
      if (!search_pins[channel] || (compare_mux  && (channel % 2)) || (drive_mux && !(channel % 2)))
         continue;

      int search_pin = (ssyncIntClkSearch) ? ssyncClkPin(channel) : compare_mux ? channel + 1 : channel;

      // Apply cal factor and convert to integer value
      int32 first_search_value = convertToInt(first_attempt, registers[0], search_pin);
      int32 limit_value = convertToInt(limit, registers[0], search_pin);
      search_adjust[channel].init (first_search_value, limit_value, max_fails, search_type);
   }
   //
   // Main search loop
   ////////////////////////////////////////////////////////
   do
   {
      if (ev_tpa_pause_flag) return;    // check for reset

      //
      // Write the updated search values into hardware
      /////////////////////////////////////////////////////
      for (int reg_idx = 0; reg_idx < REGISTER_COUNT; reg_idx++)
      {
         if (registers[reg_idx] < 0) continue;

         // This extra write to the timeset pointer register takes time, so make really sure it's
         // necessary before we do it.
         if (current_timeset != timeset[reg_idx] && isTimeRegister(registers[reg_idx]))
         {       
            evReg.Write (CBALL, 0, 3);		     // Write to all pins
            evReg.Write (FATSPTR, 0, timeset[reg_idx] | EVr_FATSPTR_WP); // select the search timeset
            evReg.Write (CBALL, 0, 2);		     // Turn off write to all pins      
            current_timeset = timeset[reg_idx];
         }
         for (int channel = 0; channel < PINS_PER_TPA; channel++)
         {
            // skip pins not in search list, or odd pins in comp mux mode, or even pins in drive mux mode
            if (!search_pins[channel] || (compare_mux  && (channel % 2)) || (drive_mux && !(channel % 2)))
               continue;

            if (search_adjust[channel].get_done() || search_adjust[channel].get_out_of_range())
               continue; // skip if this channel is already done or out of range
            //
            // for a mux comparator search we will be moving the strobe on the odd channel.
            // for source/sync clk search move the edge on clock channel
            int search_pin = (ssyncIntClkSearch) ? ssyncClkPin(channel) : compare_mux ? channel + 1 : channel;
            int32 search_value = search_adjust[channel].get_search_value();

            //
            // we could be moving up to 4 markers in different time sets. The first one in the list
            // will be the main marker, the other 3 track it. This loop writes the hardware for all
            // 4 markers.
            int marker_search_value;
            if (reg_idx == 0)
            {
               marker_search_value = search_value;
            }
            else
            {
               // Convert the hardware value for the first marker to a calibrated time value
               double calibrated_search_value = convertToFloat (search_value, registers[0], search_pin);
               // Convert the calibrated time value to a hardware value for this marker
               marker_search_value = convertToInt (calibrated_search_value, registers[reg_idx], search_pin);
            }
            evReg.Write(registers[reg_idx], search_pin, marker_search_value); // modify timeset with search value
         }
      }

      if (!tr_sp->hwp_to_reg_sim){
	//
	// Run the pattern
	////////////////////////////////////////////////////////
	if (isLevelRegister(registers[0]))
	    ev_delay (1e-4); // settling time for levels
	RunPat();
      }

      //
      // Check the results of the pattern run
      ////////////////////////////////////////////////////////
      done = TRUE;
      for (int channel = 0; channel < PINS_PER_TPA; channel++)
      {
         // skip pins not in search list, or odd pins in comp mux mode, or even pins in drive mux mode
         if (!search_pins[channel] || (compare_mux  && (channel % 2)) || (drive_mux && !(channel % 2)))
            continue;

         // skip if this channel is already done or out of range
         if (search_adjust[channel].get_done() || search_adjust[channel].get_out_of_range())
            continue;

         int32 fail_cnt = 0;
         //
         // For drive mux searches, we search odd pins, but the result comes out on the even channel comparator
         // For compare mux searches, we search even pins, but read the results on the odd pin comparator
         int result_channel = (drive_mux == TRUE) ? channel-1 : (compare_mux ? channel+1 : channel);

         //
         //If the care pin offset is valid then apply it.
         if (care_pin_offset != TR_NO_INT)
            result_channel += care_pin_offset;

	 if (tr_sp->hwp_to_reg_sim) {
            // this should make the result end up at midpoint of search +/- 50 LSBs depending on channel
            int target = int32((first_attempt + limit) / (getLSB(registers[0]) * 2)) + (channel % 100) - 50;
            fail_cnt = (search_adjust[channel].get_search_value() >  target) ? 0 : max_fails;
         }
	 else {
	     // read number of loops in the pattern that failed, should be between 0 and loop_count
	     fail_cnt = evReg.Read(PFCNT, result_channel);
	 }        
         search_adjust[channel].adjust(fail_cnt); // calculate the next search value based on fail count

         // check to see if the search has completed or gone out of range
         if (!search_adjust[channel].get_done() && !search_adjust[channel].get_out_of_range()) 
            done = FALSE;

         TR_DEBUG3(TIMING_CAL, BIT_1, FALSE, "-- Channel %4d  fail count = %d for a marker value of %f",
           channel, fail_cnt, getLSB(registers[0]) * search_adjust[channel].get_search_value() * 1e9);
      }
   } //End Iterative Linear Search Function
   while (!done);

   //
   // Cleanup, calculate results and check for errors
   /////////////////////////////////////////////////////////////////////////////////
   for (int channel = 0; channel < PINS_PER_TPA; channel++)
   {
      // skip pins not in search list, or odd pins in comp mux mode, or even pins in drive mux mode
      if (!search_pins[channel] || (compare_mux  && (channel % 2)) || (drive_mux && !(channel % 2)))
         continue;

      if (search_adjust[channel].get_out_of_range())
      {
         status[channel] = 0x1001;
         results[channel] = 999e-9;
      }
      else
      {
         int search_pin = (ssyncIntClkSearch) ? ssyncClkPin(channel) : compare_mux ? channel + 1 : channel;

         status[channel] = 0;
         results[channel] = convertToFloat (search_adjust[channel].fine_adjust(), registers[0], search_pin);
      }
      TR_DEBUG2(TIMING_CAL, BIT_1, FALSE, "Exiting fine averaging search - channel %d "
                "search_result = %fnS", channel, results[channel] * 1e9);
   }
}
#endif  // ifdef TPA

#if !TPA

TimeCalSearchOptions* TimeCalSearchOptions::singleton = 0;

TimeCalSearchOptions* TimeCalSearchOptions::
create() 
{
    if (!singleton) 
    { 
    singleton = new TimeCalSearchOptions; 
    singleton->init();
    }
    return singleton;
} 

void TimeCalSearchOptions::
init()
{
    use_calibrated_values = FALSE;
    ssyncIntClkSearch = FALSE;
    searchType = BinaryDetectTransition;
    pattern_timeout = 50e-6;
    need_cpm_reload = FALSE;
    carePinOffset = TR_NO_INT;
    useCarePinOffset = FALSE;
}

void TimeCalSearchOptions::
SetUseCalibratedValues (bool use_calibrated_values_arg) 
{
    use_calibrated_values = use_calibrated_values_arg;
}

bool TimeCalSearchOptions::
GetUseCalibratedValues () 
{ 
    return use_calibrated_values;
}
bool TimeCalSearchOptions::
GetSSyncIntClkSearch () 
{ 
    return ssyncIntClkSearch;
}

void TimeCalSearchOptions::
SetPatternTimeout ( double pattern_timeout_arg ) 
{ 
    pattern_timeout = pattern_timeout_arg; 
}

double TimeCalSearchOptions::
GetPatternTimeout () 
{
    return pattern_timeout; 
}

void TimeCalSearchOptions::
SetSearchType (TimeCalSearchOptions::SearchTypeEnum searchType_arg) 
{
    searchType = searchType_arg; 
}

TimeCalSearchOptions::SearchTypeEnum TimeCalSearchOptions::
GetSearchType () 
{
    return searchType; 
}

void TimeCalSearchOptions::
SetNeedCpmReload(bool reload_cpm) 
{ 
    need_cpm_reload = reload_cpm; 
}

bool TimeCalSearchOptions::
GetNeedCpmReload() 
{ 
    return need_cpm_reload; 
}

void TimeCalSearchOptions::
SetUseCarePinOffset(boolean use_care_pin) 
{ 
    useCarePinOffset = use_care_pin; 
}

boolean TimeCalSearchOptions::
GetUseCarePinOffset() 
{ 
    return useCarePinOffset; 
}

void TimeCalSearchOptions::
SetCarePinOffset(int care_pin_offset) 
{ 
    carePinOffset = care_pin_offset; 
}

int  TimeCalSearchOptions::
GetCarePinOffset() 
{ 
    return carePinOffset; 
}

TimeCalSearchOptions::
~TimeCalSearchOptions() 
{
}

int32
CheckOptions (const char *func_name,
              reg_names markers[REGISTER_COUNT],    // Search Markers
              int32 timesets[REGISTER_COUNT],   // Search Timesets
              double /*first_attempt*/,           // Location of first attempt
              double /*limit*/,                   // Limit of search
              int32 fail_count)               // How many fails to count
{
   bool failed = FALSE;
   for (int index = 0; index < REGISTER_COUNT; index++)
   {   
      if (!isTimeRegister (markers[index]) && !isLevelRegister(markers[index]) && markers[index] != -1)
      {
         printf ("%s error: Marker value of %d is illegal.\n", 
                 func_name, markers[index]);
         failed = TRUE;
      }
      if (timesets[index] < -1 || timesets[index] > 63)
      {
         printf ("%s error: Timeset value of %d is illegal. Legal timeset values are -1 to 63\n", 
                 func_name, timesets[index]);
         failed = TRUE;

      }
   }
//    if (first_attempt < -3)
//    {
//          printf ("%s error: first_attempt value of %fns is illegal. Legal first_attempt values are >= 0\n", 
//                  func_name, first_attempt*1e9);
//          failed = TRUE;
//    }
//    if (limit < -3)
//    {
//          printf ("%s error: limit value of %fns is illegal. Legal limit values are >= 0\n", 
//                  func_name, limit*1e9);
//          failed = TRUE;
//    }
   if (fail_count <= 1)
   {
         printf ("%s error: fail_count value of %d is illegal. Legal fail_count values are >= 2\n", 
                 func_name, fail_count);
         failed = TRUE;
   }
   return (failed ? -1 : 0);
} 

double
TimeCalSearch(int32 pin_num,       // Search Pin
              int32 marker,        // Search Marker
              int32 timeset,       // Search Timeset
              boolean compare_mux, // Set if compare muxed
              double first_attempt,// Location of first attempt
              double limit,        // Limit of search
              boolean drive_mux,   // Set if drive muxed
              int32 *status,       // return pass/fail result
              int32 max_fails)    // How many fails to count

{

   return CalibrationSearch (pin_num, marker_def[marker], timeset, compare_mux, 
                             first_attempt, limit, drive_mux, status, max_fails);
}

double
CalibrationSearch(
              int32 pin_num,       // Search Pin
              reg_names marker,    // Search Marker
              int32 timeset,       // Search Timeset
              boolean compare_mux, // Set if compare muxed
              double first_attempt,// Location of first attempt
              double limit,        // Limit of search
              boolean drive_mux,   // Set if drive muxed
              int32 *status,       // return pass/fail result
              int32 max_fails)     // How many fails to count

{
   int32 search_pins[PINS_PER_TPA];
   reg_names markers[REGISTER_COUNT];
   int32 timesets[REGISTER_COUNT];

   for (int index = 0; index < PINS_PER_TPA; index++)
      search_pins[index] = (index == pin_num) ? 1 : 0;

   for (int index = 0; index < REGISTER_COUNT; index++)
   {
      markers[index] = (index == 0) ? marker : (reg_names)-1;
      timesets[index] = (index == 0) ? timeset : -1;
   }

   if (CheckOptions ("TimeCalSearch", markers, timesets, first_attempt, limit, max_fails))
   {
      *status = -1;
      return 999e-9;
   }

   bool ssyncIntClkSearch = TimeCalSearchOptions::create()->GetSSyncIntClkSearch();
   bool useCalibratedValues = TimeCalSearchOptions::create()->GetUseCalibratedValues();
   TimeCalSearchOptions::SearchTypeEnum searchType = TimeCalSearchOptions::create()->GetSearchType();
   double patternTimeout = TimeCalSearchOptions::create()->GetPatternTimeout();
   bool needCpmReload = TimeCalSearchOptions::create()->GetNeedCpmReload();
   boolean useCarePinOffset = TimeCalSearchOptions::create()->GetUseCarePinOffset();
   int carePinOffset = (useCarePinOffset) ? TimeCalSearchOptions::create()->GetCarePinOffset() : TR_NO_INT;

   EVe_TimeSearch *etic = new EVe_TimeSearch (search_pins, markers, timesets, compare_mux,
                                              first_attempt, limit, drive_mux, max_fails, 
                                              useCalibratedValues, ssyncIntClkSearch, searchType,
                                              patternTimeout, needCpmReload, carePinOffset);

   etic->DoRPC(TRUE);

   if (TR_DEBUG(TIMING_CAL, BIT_30, FALSE))
      EV_BreakPoint("Break after time search");

   *status = etic->status[pin_num];
   return (etic->results[pin_num]);
}

void
CalibrationSearch_Parallel (
                        int32 search_pins[PINS_PER_TPA],// array of flags defining pins to search
                        double results[PINS_PER_TPA],   // return search results
                        reg_names marker,               // Search Marker
                        int32 timeset,                  // Search Timeset
                        boolean compare_mux,            // Set if compare muxed
                        double first_attempt,           // Location of first attempt
                        double limit,                   // Limit of search
                        boolean drive_mux,              // Set if drive muxed
                        int32 status[PINS_PER_TPA],     // return pass/fail results
                        int32 fail_count)               // How many fails to count

{
   reg_names markers[REGISTER_COUNT];
   int32 timesets[REGISTER_COUNT];

   for (int index = 0; index < REGISTER_COUNT; index++)
   {
      markers[index] = (index == 0) ? marker : (reg_names)-1;
      timesets[index] = (index == 0) ? timeset : -1;
   }

   if (CheckOptions ("TimeCalSearch_Parallel", markers, timesets, first_attempt, limit, fail_count))
   {
      for (int index = 0; index < PINS_PER_TPA; index++)
         status[index] = -1;
      return;
   }

   bool useCalibratedValues = TimeCalSearchOptions::create()->GetUseCalibratedValues();
   bool ssyncIntClkSearch = TimeCalSearchOptions::create()->GetSSyncIntClkSearch();
   TimeCalSearchOptions::SearchTypeEnum searchType = TimeCalSearchOptions::create()->GetSearchType();
   double patternTimeout = TimeCalSearchOptions::create()->GetPatternTimeout();
   bool needCpmReload = TimeCalSearchOptions::create()->GetNeedCpmReload();
   boolean useCarePinOffset = TimeCalSearchOptions::create()->GetUseCarePinOffset();
   int carePinOffset = (useCarePinOffset) ? TimeCalSearchOptions::create()->GetCarePinOffset() : TR_NO_INT;

   EVe_TimeSearch *etic = new EVe_TimeSearch (search_pins, markers, timesets, compare_mux,
                                              first_attempt, limit, drive_mux, fail_count,
                                              useCalibratedValues, ssyncIntClkSearch, searchType,
                                              patternTimeout, needCpmReload, carePinOffset);

   etic->DoRPC(TRUE);

   if (TR_DEBUG(TIMING_CAL, BIT_30, FALSE))
      EV_BreakPoint("Break after time search");

   for (int index = 0; index < PINS_PER_TPA; index++)
   {
      results[index] = etic->results[index];
      status[index] = etic->status[index];
   }
}

#endif //endif !TPA
