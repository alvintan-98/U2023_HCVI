/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TIRingOscTest.hxx                
        VERSION NO.     : 1.2
        FILE CREATED    : 11/29/12 14:31:38
        PREVIOUS DELTA  : 02/14/08 16:22:54
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TIRingOscTest.hxx
        copyright         Texas Instruments, Inc.
 
 ***********************************************************************/
            
/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TIRingOscTest.hxx                ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***  hho   1.1     01/18/08    First release of TIRingOscTest       ***/
/***  hho   1.2     02/14/08    Add revision comments                ***/
/***********************************************************************/

//******************************************************************************
//
//  Module : TIRingOscTest.hxx
//  Purpose: Header file for TIRingOscTest
//
// NOTE: DO NOT MODIFY THIS FILE.  THIS FILE IS MACHINE GENERATED AND WILL BE
//       AUTOMATICALLY RECREATED.  ANY CHANGES MADE WILL BE LOST.
//
//******************************************************************************

#if !defined(_TIRINGOSCTEST_HXX_)
#define _TIRINGOSCTEST_HXX_

// IMPORT LIBRARIES ************************************************************

#include <tm_globals.hxx>
#include <TMMid.hxx>

// CONSTANT DECLARATION ********************************************************

#if !defined(__DATE__)
#define __DATE__ "NoDate"
#endif

#if !defined(__TIME__)
#define __TIME__ "NoTime"
#endif

// CLASS DECLARATION ***********************************************************

class TIRingOscTest : public evm_BaseTestMethod
{
   public: 

      // The following functions are to be coded by the TestMethod programmer.
      virtual evm_ReturnValue ExecuteWrapper( void ) { return (Execute()); } 
      ev_multi_int32          Execute( void );
      virtual void            MakeReady( EVt_MethodStages stage );
      virtual boolean         ParamCheck( void );
      virtual evm_ReturnValue RTParamCheck( boolean &result );

      // The following functions are coded by the MethodTool in the mid file.
      TIRingOscTest( void );
      ~TIRingOscTest( void );
      virtual void  DebugDump( FILE* the_file = stderr, int the_indent = 0 );
      virtual void  LoadColumn( Shmptr1dArray& the_lp, int column );
      virtual void  UnLoadColumn( Shmptr1dArray& the_lp, int column );
      virtual boolean LoadByColumn() { return TRUE; }
      virtual void  LoadFields( Shmptr1dArray& the_lp );
      virtual void  UnLoadFields( Shmptr1dArray& the_lp );

      // The following functions are initially coded by the MethodTool in the cxx file.
      static const char* CompileDate( void );

   private: 
      // Here are the 'parameters' to the TestMethod.  The TestMethod
      // programmer should use these.
      EV_IntArray                         Test_enable;
      EV_PinArray                         Test_pins;
      EV_IntArray                         Test_result;
      EV_ArgStrArray                      Input_string;
      EV_IntArray                         Update_label;
      EV_IntArray                         Count_label;
      EV_ArgStrArray                      TW_variable;
      EV_PinArray                         Input_pin;
      EV_PinArray                         Output_pin;
      EV_IntArray                         DownCntr_value;
      EV_IntArray                         RO_div_select;
      EV_IntArray                         Max_count_bits;
      EV_ObjectArray                      Levels_setup;
      EV_ObjectArray                      Micro_flow_sequence;
      EV_IntArray                         Pattern_index;
      EV_IntArray                         Low_limit;
      EV_IntArray                         High_limit;
      EV_FloatArray                       Freq_meas;
      EV_ArgStrArray                      Hex_output_string;
      EV_ArgStrArray                      Binary_output_string;
      arg_switch                          Analysis_switch;
      EV_IntArray                         Simulate_results;
      EV_IntArray                         Simulator_measurement;
      EV_IntArray                         Disable_pattern_datalog;
      EV_IntArray                         Execute_sites_serially;
      EV_IntArray                         Log_enable;
      EV_PinArray                         Analysis_pins;
      EV_IntArray                         Post_process_expression;
      arg_switch                          Characterization_switch;
      EV_IntArray                         Characterization_enable;
      EV_PinArray                         Characterization_pins;
      EV_IntArray                         Characterize_by_pin;
      EV_IntArray                         Acquisition_method;
      EV_ObjectArray                      Independent_axis;
      EV_ObjectArray                      Micro_flow_control;
      EV_ObjectArray                      Dependent_axis;
      EV_IntArray                         Characterization_enable_1;
      EV_PinArray                         Characterization_pins_1;
      EV_IntArray                         Characterize_by_pin_1;
      EV_IntArray                         Acquisition_method_1;
      EV_ObjectArray                      Independent_axis_1;
      EV_ObjectArray                      Micro_flow_control_1;
      EV_ObjectArray                      Dependent_axis_1;
      EV_IntArray                         Characterization_enable_2;
      EV_PinArray                         Characterization_pins_2;
      EV_IntArray                         Characterize_by_pin_2;
      EV_IntArray                         Acquisition_method_2;
      EV_ObjectArray                      Independent_axis_2;
      EV_ObjectArray                      Micro_flow_control_2;
      EV_ObjectArray                      Dependent_axis_2;
      EV_IntArray                         Characterization_enable_3;
      EV_PinArray                         Characterization_pins_3;
      EV_IntArray                         Characterize_by_pin_3;
      EV_IntArray                         Acquisition_method_3;
      EV_ObjectArray                      Independent_axis_3;
      EV_ObjectArray                      Micro_flow_control_3;
      EV_ObjectArray                      Dependent_axis_3;
      EV_IntArray                         Characterization_enable_4;
      EV_PinArray                         Characterization_pins_4;
      EV_IntArray                         Characterize_by_pin_4;
      EV_IntArray                         Acquisition_method_4;
      EV_ObjectArray                      Independent_axis_4;
      EV_ObjectArray                      Micro_flow_control_4;
      EV_ObjectArray                      Dependent_axis_4;
}; // class TIRingOscTest */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

#define TIRingOscTest_ARGUMENT_ARRAYS \
ev_multi_int32*                     Test_enable_arg      = ( ev_multi_int32* )Test_enable.GetMultiArray(); \
evc_Pgid*                           Test_pins_arg        = ( evc_Pgid* )Test_pins.GetArray(); \
ev_multi_int32*                     Test_result_arg      = ( ev_multi_int32* )Test_result.GetMultiArray(); \
ev_multi_str*                       Input_string_arg     = ( ev_multi_str* )Input_string.GetMultiArray(); \
int32*                              Update_label_arg     = ( int32* )Update_label.GetArray(); \
int32*                              Count_label_arg      = ( int32* )Count_label.GetArray(); \
EV_String*                          TW_variable_arg      = ( EV_String* )TW_variable.GetArray(); \
evc_Pgid*                           Input_pin_arg        = ( evc_Pgid* )Input_pin.GetArray(); \
evc_Pgid*                           Output_pin_arg       = ( evc_Pgid* )Output_pin.GetArray(); \
int*                                DownCntr_value_arg   = ( int* )DownCntr_value.GetArray(); \
int*                                RO_div_select_arg    = ( int* )RO_div_select.GetArray(); \
int*                                Max_count_bits_arg   = ( int* )Max_count_bits.GetArray(); \
BaseSymbol**                        Levels_setup_arg     = ( BaseSymbol** )Levels_setup.GetArray(); \
BaseSymbol**                        Micro_flow_sequence_arg = ( BaseSymbol** )Micro_flow_sequence.GetArray(); \
int*                                Pattern_index_arg    = ( int* )Pattern_index.GetArray(); \
int*                                Low_limit_arg        = ( int* )Low_limit.GetArray(); \
int*                                High_limit_arg       = ( int* )High_limit.GetArray(); \
ev_multi_float*                     Freq_meas_arg        = ( ev_multi_float* )Freq_meas.GetMultiArray(); \
ev_multi_str*                       Hex_output_string_arg = ( ev_multi_str* )Hex_output_string.GetMultiArray(); \
ev_multi_str*                       Binary_output_string_arg = ( ev_multi_str* )Binary_output_string.GetMultiArray(); \
tm_rslt*                            Simulate_results_arg = ( tm_rslt* )Simulate_results.GetArray(); \
boolean*                            Simulator_measurement_arg = ( boolean* )Simulator_measurement.GetArray(); \
boolean*                            Disable_pattern_datalog_arg = ( boolean* )Disable_pattern_datalog.GetArray(); \
boolean*                            Execute_sites_serially_arg = ( boolean* )Execute_sites_serially.GetArray(); \
Log*                                Log_enable_arg       = ( Log* )Log_enable.GetArray(); \
evc_Pgid*                           Analysis_pins_arg    = ( evc_Pgid* )Analysis_pins.GetArray(); \
ev_multi_boolean*                   Post_process_expression_arg = ( ev_multi_boolean* )Post_process_expression.GetMultiArray(); \
boolean*                            Characterization_enable_arg = ( boolean* )Characterization_enable.GetArray(); \
evc_Pgid*                           Characterization_pins_arg = ( evc_Pgid* )Characterization_pins.GetArray(); \
boolean*                            Characterize_by_pin_arg = ( boolean* )Characterize_by_pin.GetArray(); \
Char_method*                        Acquisition_method_arg = ( Char_method* )Acquisition_method.GetArray(); \
BaseSymbol**                        Independent_axis_arg = ( BaseSymbol** )Independent_axis.GetArray(); \
BaseSymbol**                        Micro_flow_control_arg = ( BaseSymbol** )Micro_flow_control.GetArray(); \
BaseSymbol**                        Dependent_axis_arg   = ( BaseSymbol** )Dependent_axis.GetArray(); \
boolean*                            Characterization_enable_1_arg = ( boolean* )Characterization_enable_1.GetArray(); \
evc_Pgid*                           Characterization_pins_1_arg = ( evc_Pgid* )Characterization_pins_1.GetArray(); \
boolean*                            Characterize_by_pin_1_arg = ( boolean* )Characterize_by_pin_1.GetArray(); \
Char_method*                        Acquisition_method_1_arg = ( Char_method* )Acquisition_method_1.GetArray(); \
BaseSymbol**                        Independent_axis_1_arg = ( BaseSymbol** )Independent_axis_1.GetArray(); \
BaseSymbol**                        Micro_flow_control_1_arg = ( BaseSymbol** )Micro_flow_control_1.GetArray(); \
BaseSymbol**                        Dependent_axis_1_arg = ( BaseSymbol** )Dependent_axis_1.GetArray(); \
boolean*                            Characterization_enable_2_arg = ( boolean* )Characterization_enable_2.GetArray(); \
evc_Pgid*                           Characterization_pins_2_arg = ( evc_Pgid* )Characterization_pins_2.GetArray(); \
boolean*                            Characterize_by_pin_2_arg = ( boolean* )Characterize_by_pin_2.GetArray(); \
Char_method*                        Acquisition_method_2_arg = ( Char_method* )Acquisition_method_2.GetArray(); \
BaseSymbol**                        Independent_axis_2_arg = ( BaseSymbol** )Independent_axis_2.GetArray(); \
BaseSymbol**                        Micro_flow_control_2_arg = ( BaseSymbol** )Micro_flow_control_2.GetArray(); \
BaseSymbol**                        Dependent_axis_2_arg = ( BaseSymbol** )Dependent_axis_2.GetArray(); \
boolean*                            Characterization_enable_3_arg = ( boolean* )Characterization_enable_3.GetArray(); \
evc_Pgid*                           Characterization_pins_3_arg = ( evc_Pgid* )Characterization_pins_3.GetArray(); \
boolean*                            Characterize_by_pin_3_arg = ( boolean* )Characterize_by_pin_3.GetArray(); \
Char_method*                        Acquisition_method_3_arg = ( Char_method* )Acquisition_method_3.GetArray(); \
BaseSymbol**                        Independent_axis_3_arg = ( BaseSymbol** )Independent_axis_3.GetArray(); \
BaseSymbol**                        Micro_flow_control_3_arg = ( BaseSymbol** )Micro_flow_control_3.GetArray(); \
BaseSymbol**                        Dependent_axis_3_arg = ( BaseSymbol** )Dependent_axis_3.GetArray(); \
boolean*                            Characterization_enable_4_arg = ( boolean* )Characterization_enable_4.GetArray(); \
evc_Pgid*                           Characterization_pins_4_arg = ( evc_Pgid* )Characterization_pins_4.GetArray(); \
boolean*                            Characterize_by_pin_4_arg = ( boolean* )Characterize_by_pin_4.GetArray(); \
Char_method*                        Acquisition_method_4_arg = ( Char_method* )Acquisition_method_4.GetArray(); \
BaseSymbol**                        Independent_axis_4_arg = ( BaseSymbol** )Independent_axis_4.GetArray(); \
BaseSymbol**                        Micro_flow_control_4_arg = ( BaseSymbol** )Micro_flow_control_4.GetArray(); \
BaseSymbol**                        Dependent_axis_4_arg = ( BaseSymbol** )Dependent_axis_4.GetArray(); \
int                                 number_of_columns    = Test_enable.GetNumOfElements()

#endif // _TIRINGOSCTEST_HXX_
