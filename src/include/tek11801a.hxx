#if !defined(TEK11801A_HXX)
#define TEK11801A_HXX

////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 1995 by LTX,                 //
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
// Author: Wai-Kong Chen 
// File: tek11801a.hxx
// Created: Nov 17, 1995 - Created at SFO at 10:25am
// 
// Description:
//             Include file to supply the interface into the tek11801 scope for the STE and
//             Fusion timing verification.
//
// History:
//           11/17/95  New!
//           990220   -mpb- Updated with more comments.  Added new functions for status.


#if !defined(GPIB_HXX)
#include <gpib.hxx>
#endif

enum ScopeTypes {
   Tek11801,
   WavecrestSIA,
   WavecrestDTS
};
const int16 atva_default_sample_size                =    1;      // Default sample size for atva measurements.
const int16 atva_default_atva_address               =    7;      // Default instrument address.
const int16 atva_output_string_max_length           =  255;      // Maximum length of returned string from instrument.
const int16 atva_tr_min_pin                         =    0;      // Minimum legal pin.
const int16 atva_tr_max_pin                         =  511;      // Maximum legal pin.
const int16 atva_min_trigger_counts                 =    0;      // Minimum legal trigger counts.
const int16 atva_max_trigger_counts                 =  256;      // Maximum legal trigger count.
                                                               
const int32 atva_min_sample_size                    =    1;      // Minimum number of averages.
const int32 atva_max_sample_size                    =   64;      // Maximum number of averages.
const int32 atva_min_level_percentage               =    1;      // Minimum percentage.
const int32 atva_max_level_percentage               =  100;      // Maximum percentage.
                                                               
const float atva_min_measure_time                   =  0.0;      // Minimum measurement time.
const float atva_max_measure_time                   =  5.0;      // Maximum measurement time.

#define atva_user_levels 10001

const float atva_default_measure_time               =    3.0;    // Default measure time.
const float atva_default_GPIB_timeout               =    5.0;    // Default GPIB timeout.

/*  The following are error messages that are returned in the "last_request_was_not_valid" variable.  */
//error_type atva_request_is_valid = {0, "No Error"};
const int16 atva_request_is_valid	            =    0;      // Alls well. No error.
const int16 atva_initialization_error               =    1;      // Error in initialization.
const int16 atva_general_error                      =    2;      // General unexpected error.
const int16 atva_gpib_timeout                       =    3;      // GPIB bus timeout.
const int16 atva_gpib_error                         =    4;      // GPIB error.
const int16 atva_device_error                       =    5;      // Device error.
const int16 atva_execution_error                    =    6;      // Execution error.
const int16 atva_command_error                      =    7;      // Command error.
const int16 atva_query_error                        =    8;      // Query error.
const int16 atva_voltage_value_out_of_range         =   13;      // Illegal voltage.
const int16 atva_sample_size_out_of_range           =   14;      // Sample size is too small or too large.
const int16 atva_D50_scope_sync_2_not_legal         =   15;      // Scope sync 2 not supported on D50 testers.
const int16 atva_illegal_mux_path_pin               =   16;      // Illegal pin selection.
const int16 atva_illegal_measurement_type           =   17;      // Illegal measurement type.
const int16 atva_illegal_trigger_count              =   19;      // Illegal trigger count number.
const int16 atva_illegal_trigger_slope              =   20;      // Illegal slope for arm signal.
const int16 atva_illegal_trigger_input              =   21;      // Illegal input for arm signal.
const int16 atva_illegal_trigger_source             =   23;      // Illegal source for arm signal.
const int16 atva_illegal_channel_selection          =   24;      // Illegal channel selection.
const int16 atva_illegal_level_percentage           =   25;      // Illegal level percentage requested.
const int16 atva_measure_time_out_of_range          =   26;      // Illegal measure time requested.
const int16 atva_no_trigger_happened                =   27;      // Measurement did not trigger.
const int16 atva_illegal_test_head                  =   28;      // Non valid test head.
const int16 atva_illegal_path_mixture               =   30;      // Cannot mix mux and direct paths as yet.
const int16 atva_percentage_not_direct              =   31;      // Cannot use percentages unless
                                                                 // all channels are in direct mode.

const int16 atva_object_not_valid                   =   50;      // robot_object is not valid.
                                                                 
const int16 atva_robot_not_responding               =  100;      // robot box is not responding to request.
const int16 atva_robot_object_not_valid             =  101;      // robot_object is not valid.
const int16 atva_robot_gpib_timeout	            =  120;      // GPIB bus timeout. No response from robot.

enum atva_scope_channel_select
{
   atva_select_ch1,
   atva_select_ch2
};

//enum atva_result_type          {risetime, falltime, t1, t1_mux, t2, t2_mux, overshoot, undershoot};

enum atva_measurement_type
{
   ATVA_T1_RISE,
   ATVA_T2_RISE,
   ATVA_T3_RISE,
   ATVA_T4_RISE,
   ATVA_T1_FALL,
   ATVA_T2_FALL,
   ATVA_T3_FALL,
   ATVA_T4_FALL,
   ATVA_Risetime,
   ATVA_Falltime, 
   ATVA_Overshoot,
   ATVA_Undershoot,
   ATVA_Period,
   ATVA_CT1_ES1_LOW,
   ATVA_CT1_ES1_HIGH,
   ATVA_CT1_OPEN_LOW,
   ATVA_CT1_OPEN_HIGH,
   ATVA_CT2_ES2_LOW,
   ATVA_CT2_ES2_HIGH,
   ATVA_CT2_CLOSE_LOW,
   ATVA_CT2_CLOSE_HIGH,
   ATVA_CT3_ES1_LOW,
   ATVA_CT3_ES1_HIGH,
   ATVA_CT3_OPEN_LOW,
   ATVA_CT3_OPEN_HIGH,
   ATVA_CT4_ES2_LOW,
   ATVA_CT4_ES2_HIGH ,
   ATVA_CT4_CLOSE_LOW,
   ATVA_CT4_CLOSE_HIGH,
   ATVA_MinPulseWidth_HIGH,
   ATVA_MinPulseWidth_LOW,
   Max_meas_type
};

enum atva_trigger_source
{
   atva_internal_source,
   atva_external_source
};

class eVt_atva
{
      ScopeTypes    scope_type;            // What scope are we hooked up to?
   public:
      eVt_atva(int32 &status,const int16 test_head = 1, const int16 device_address = 7);
      ~eVt_atva (void);                             // No input arguments.

      int32 GetScopeID (char* id);    // Argument which contains the ID string.

      //Initialize scope
      int32 ScopeInit (void);         // No input arguments.

      //Provides a front end for the GPIB->talk() command.
      boolean ScopeTalk (const char* gpib_command);

      //Provides a front end for the GPIB->listen() command, returns valid char count.
      int ScopeListen (char* gpib_response, boolean poll = TRUE);

      int32 GetTimingTolerance  (float &tolerance);  // Instruments timing accuracy tolerance in seconds.
                                                     
      int32 GetVoltageTolerance (float &tolerance);  // Instruments voltage accuracy tolerance in volts.

      void UpdateErrStat(int errval)
      { last_request_was_not_valid = errval; }

      void ClearErrStat()
      { last_request_was_not_valid = atva_request_is_valid; }

      boolean LastReqValid()
      {
         if (last_request_was_not_valid == atva_request_is_valid)
            return(TRUE);
         else
            return(FALSE);
      }

      void OffsetFromTrigger(double inoff) { offset_from_trigger = inoff; }
      double OffsetFromTrigger() { return(offset_from_trigger); }

      void FirstScopeMeas(boolean infirst) {first_meas = infirst; }

   protected:
      int32         last_request_was_not_valid;   // Internal status variable

      int16         actual_atva_address;          // The actual instrument's address that is being used.
      int16         actual_test_head;             // The actual test_head that is being used.
      
      int16         robot_object_active;          // Signifies that the robot object is supossed to be valid.
      eVt_gpib*     GPIB_ptr;                     // Pointer interface into the atva instrument object.
      
      int32         check_meter_status (int call_number = 0);   // Check meter for any errors and set LRWNV variable.
      int32         go_response (int go);                       // Procedure to respond to meters request for go/nogo   
      
      int16         trigger_pending;                   // Indicates that a trigger was supposed to happen.
      int16         valid;                             // Indicates that the object is valid.
      
      float         measurement_delay;                 // Allowed delay for measurements. 
      
      double offset_from_trigger;  //Offset of first edge from trigger

      boolean DoAverages;
      boolean first_meas;

      struct param_struct_tek11801a
      {                    // struct for internal parameter transfers between statements.
            char  data[20];
            int16 update;
      };

      //NOTE:  As of 990222 "active_function" is the only one if these structures that is currently used.
      param_struct_tek11801a  active_function;                   // Function data.

      param_struct_tek11801a  active_channel;                    // Channel for single measurements data.
      param_struct_tek11801a  active_percentage;                 // Percentage/user data.
      param_struct_tek11801a  active_sample_size;                // Sample size data.
      param_struct_tek11801a  active_trigger_source;             // Trigger source data.
      param_struct_tek11801a  active_arming_sequence;            // Arming sequence data.
      param_struct_tek11801a  active_start_arm_input;            // Start arm selection data.
      param_struct_tek11801a  active_stop_arm_input;             // Stop arm selection data.
      param_struct_tek11801a  active_arm1_slope;                 // Arm1 slope data.
      param_struct_tek11801a  active_arm2_slope;                 // Arm2 slope data.
      param_struct_tek11801a  active_start_count;                // Start count data.
      param_struct_tek11801a  active_stop_count;                 // Stop count data.
      param_struct_tek11801a  active_start_vref;                 // Start vref data.
      param_struct_tek11801a  active_stop_vref;                  // Stop vref data.
      param_struct_tek11801a  active_arm1_vref;                  // Arm1 vref data.
      param_struct_tek11801a  active_arm2_vref;                  // Arm2 vref data.

};  //eVt_atva

#endif
    


