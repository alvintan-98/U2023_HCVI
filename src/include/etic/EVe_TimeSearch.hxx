////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 2003 by LTX,                 //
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
//    10/17/04  par SPR 94076 - add searchType and patternTimeout arguments
//    05/10/13  -mpb- SPR 104010 - Add need_cpm_reload argument.

#ifndef EVE_TIMESEARCH_HXX
#define EVE_TIMESEARCH_HXX

#include <etic/BaseEtic.hxx>

const int REGISTER_COUNT = 4; // Maximum number of markers that can be moved per search step
const int MAX_FAILS_DEFAULT = 400; // Default number of fails to look for in a pattern.

class EVe_TimeSearch : public EVe_BaseEtic
{
   public:
      EVe_TimeSearch (int32 search_pins_arg[PINS_PER_TPA], // Array of flags defining list of pins to search
                      reg_names registers_arg[REGISTER_COUNT], // Search Marker
                      int32 timesets_arg[REGISTER_COUNT],  // Search Timeset
                      boolean compare_mux_arg,             // Set if compare muxed
                      double first_attempt_arg,            // Location of first attempt
                      double limit_arg,                    // Limit of search
                      boolean   drive_mux_arg,             // Set if drive muxed
                      int32 fail_cnt,                      // How many fails to look for
                      bool use_calibrated_values_arg,      // Use calibrated search values
                      bool ssyncIntClkSearch_arg,          // Search source / sync internal clock
                      int search_type_arg,                 // Type of search (linear, binary, etc)
                      double pattern_timeout_arg,          // Timeout for pattern execution in seconds
                      bool need_cpm_reload_arg,            // Flag that tells us to reload CPM used by timing cal
                      int care_pin_offset_arg);            // Care pin offset value

      reg_names registers[REGISTER_COUNT];
      int32 timeset[REGISTER_COUNT];
      int32 max_fails;
      boolean compare_mux;
      boolean drive_mux;
      double first_attempt;
      double limit;
      int32 search_pins[PINS_PER_TPA];
      double results[PINS_PER_TPA];
      int status[PINS_PER_TPA];
      bool use_calibrated_values;
      bool ssyncIntClkSearch;
      int search_type;
      double pattern_timeout;
      bool cpm_reload;
      int care_pin_offset;
      ETIC_DECLARATIONS(EVe_TimeSearch);
      
#if TPA
      void RunPat();
      double getCalFactor (reg_names cal_reg, int channel, double level);
      double getLSB (reg_names reg);
      double convertToFloat (double value, reg_names reg, int channel);
      int convertToInt (double value, reg_names reg, int channel);
      int ssyncClkPin(int pinIdx){return ((pinIdx/16)*16 + (((pinIdx%16) < 8) ? 8 : 6));};
#endif
};


// This class is a singleton which is used to set options for TimeCalSearch
class TimeCalSearchOptions
{
   public:
      enum SearchTypeEnum {
         BinaryDetectTransition,
         BinaryPassToFail,
         BinaryFailToPass
      };
#if !TPA
   private:
      bool use_calibrated_values;
      bool ssyncIntClkSearch;
      SearchTypeEnum searchType;
      double pattern_timeout;
      static TimeCalSearchOptions* singleton;
      boolean need_cpm_reload;

      int carePinOffset;
      boolean useCarePinOffset;

   public:
      static  TimeCalSearchOptions* create();
      void init();
      void SetUseCalibratedValues (bool use_calibrated_values_arg);
      bool GetUseCalibratedValues ();
      bool GetSSyncIntClkSearch ();
      void SetPatternTimeout ( double pattern_timeout_arg );
      double GetPatternTimeout ();
      void SetSearchType (TimeCalSearchOptions::SearchTypeEnum searchType_arg);
      TimeCalSearchOptions::SearchTypeEnum GetSearchType ();
      void SetNeedCpmReload(bool reload_cpm);
      bool GetNeedCpmReload();
      void SetUseCarePinOffset(boolean use_care_pin);
      boolean GetUseCarePinOffset();
      void SetCarePinOffset(int care_pin_offset);
      int  GetCarePinOffset();
      ~TimeCalSearchOptions();
#endif
};

#if !TPA
double
TimeCalSearch(int32 pin_num,                           // Search Pin
              int32 marker,                            // Search Marker
              int32 timeset,                           // Search Timeset
              boolean compare_mux,                     // compare mux
              double first_attempt,                    // Location of first attempt
              double limit,                            // Limit of search
              boolean drive_mux,                       // drive mux mode
              int32 *status,                           // pass/fail return status
              int32 max_fails = MAX_FAILS_DEFAULT);    // How many fails to count

double
CalibrationSearch(
              int32 pin_num,                           // Search Pin
              reg_names marker,                        // Search Marker
              int32 timeset,                           // Search Timeset
              boolean compare_mux,                     // compare mux
              double first_attempt,                    // Location of first attempt
              double limit,                            // Limit of search
              boolean drive_mux,                       // drive mux mode
              int32 *status,                           // pass/fail return status
              int32 max_fails = MAX_FAILS_DEFAULT);    // How many fails to count
   
void
CalibrationSearch_Parallel (
              int32 search_pins[PINS_PER_TPA],         // Array of pins to search
              double results[PINS_PER_TPA],            // Return array of search results
              reg_names marker,                        // Search Marker
              int32 timeset,                           // Search Timeset
              boolean compare_mux,                     // compare mux
              double first_attempt,                    // Location of first attempt
              double limit,                            // Limit of search
              boolean drive_mux,                       // drive mux mode
              int32 status[PINS_PER_TPA],              // return array of pass/fail status
              int32 max_fails = MAX_FAILS_DEFAULT);    // How many fails to count

#endif//#if !TPA
#endif


