/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TIVIARest.hxx                
        VERSION NO.     : 1.5
        FILE CREATED    : 11/29/12 14:31:32
        PREVIOUS DELTA  : 03/11/08 12:04:11
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TIVIARest.hxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TIVIARest.hxx                    ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***        1.1     10/13/00    First releae of TIVIARest            ***/
/***        1.2     11/21/02    Fixed expected resistance duplicate  ***/
/***                            columns                              ***/
/***  hho   1.4     03/11/08    Add TW_variable input argument       ***/
/***  hho   1.5     03/11/08    Update release comment               ***/
/***********************************************************************/

//******************************************************************************
//
//  Module : TIVIARest.hxx
//  Purpose: Header file for TIVIARest
//
// NOTE: DO NOT MODIFY THIS FILE.  THIS FILE IS MACHINE GENERATED AND WILL BE
//       AUTOMATICALLY RECREATED.  ANY CHANGES MADE WILL BE LOST.
//
//******************************************************************************

#if !defined(_TIVIAREST_HXX_)
#define _TIVIAREST_HXX_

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

class TIVIARest : public evm_BaseTestMethod
{
   public: 

      // The following functions are to be coded by the TestMethod programmer.
      virtual evm_ReturnValue ExecuteWrapper( void ) { return (Execute()); } 
      ev_multi_int32          Execute( void );
      virtual void            MakeReady( EVt_MethodStages stage );
      virtual boolean         ParamCheck( void );

      // The following functions are coded by the MethodTool in the mid file.
      TIVIARest( void );
      ~TIVIARest( void );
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
      EV_PinArray                         Test_Voltage_Pin;
      EV_PinArray                         Force_Current_Pin;
      EV_IntArray                         Test_result;
      EV_ArgStrArray                      TW_variable;
      EV_ObjectArray                      Levels_setup;
      EV_ObjectArray                      Micro_flow_sequence;
      EV_FloatArray                       Expected_Resistance;
      EV_FloatArray                       Measured_Resistance;
      EV_FloatArray                       Measurement_delay;
      EV_IntArray                         Make_before_break_relays;
      EV_IntArray                         Preset_pattern_index;
      EV_IntArray                         Override_pattern_fails;
      EV_PinArray                         Preset_pins_high;
      EV_PinArray                         Preset_pins_low;
      EV_IntArray                         Restore_pin_connections;
      arg_switch                          Analysis_switch;
      EV_IntArray                         Measurement_averages;
      EV_IntArray                         Simulate_results;
      EV_FloatArray                       Simulator_measurement;
      EV_IntArray                         Execute_sites_serially;
      EV_IntArray                         Log_enable;
      EV_PinArray                         Analysis_pins;
      EV_ArrayIdArray                     Per_pin_measurements;
      EV_IntArray                         Post_process_expression;
      arg_switch                          Characterization_switch;
      EV_IntArray                         Characterization_enable;
      EV_PinArray                         Characterization_pins;
      EV_ObjectArray                      Independent_axis;
      EV_ObjectArray                      Micro_flow_control;
      EV_IntArray                         Characterization_enable_1;
      EV_PinArray                         Characterization_pins_1;
      EV_ObjectArray                      Independent_axis_1;
      EV_ObjectArray                      Micro_flow_control_1;
      EV_IntArray                         Characterization_enable_2;
      EV_PinArray                         Characterization_pins_2;
      EV_ObjectArray                      Independent_axis_2;
      EV_ObjectArray                      Micro_flow_control_2;
      EV_IntArray                         Characterization_enable_3;
      EV_PinArray                         Characterization_pins_3;
      EV_ObjectArray                      Independent_axis_3;
      EV_ObjectArray                      Micro_flow_control_3;
      EV_IntArray                         Characterization_enable_4;
      EV_PinArray                         Characterization_pins_4;
      EV_ObjectArray                      Independent_axis_4;
      EV_ObjectArray                      Micro_flow_control_4;
}; // class TIVIARest */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

#define TIVIARest_ARGUMENT_ARRAYS \
ev_multi_int32*                     Test_enable_arg      = ( ev_multi_int32* )Test_enable.GetMultiArray(); \
evc_Pgid*                           Test_Voltage_Pin_arg = ( evc_Pgid* )Test_Voltage_Pin.GetArray(); \
evc_Pgid*                           Force_Current_Pin_arg = ( evc_Pgid* )Force_Current_Pin.GetArray(); \
ev_multi_int32*                     Test_result_arg      = ( ev_multi_int32* )Test_result.GetMultiArray(); \
EV_String*                          TW_variable_arg      = ( EV_String* )TW_variable.GetArray(); \
BaseSymbol**                        Levels_setup_arg     = ( BaseSymbol** )Levels_setup.GetArray(); \
BaseSymbol**                        Micro_flow_sequence_arg = ( BaseSymbol** )Micro_flow_sequence.GetArray(); \
tr_float_t*                         Expected_Resistance_arg = ( tr_float_t* )Expected_Resistance.GetArray(); \
ev_multi_float*                     Measured_Resistance_arg = ( ev_multi_float* )Measured_Resistance.GetMultiArray(); \
tr_float_t*                         Measurement_delay_arg = ( tr_float_t* )Measurement_delay.GetArray(); \
boolean*                            Make_before_break_relays_arg = ( boolean* )Make_before_break_relays.GetArray(); \
int*                                Preset_pattern_index_arg = ( int* )Preset_pattern_index.GetArray(); \
boolean*                            Override_pattern_fails_arg = ( boolean* )Override_pattern_fails.GetArray(); \
evc_Pgid*                           Preset_pins_high_arg = ( evc_Pgid* )Preset_pins_high.GetArray(); \
evc_Pgid*                           Preset_pins_low_arg  = ( evc_Pgid* )Preset_pins_low.GetArray(); \
boolean*                            Restore_pin_connections_arg = ( boolean* )Restore_pin_connections.GetArray(); \
int*                                Measurement_averages_arg = ( int* )Measurement_averages.GetArray(); \
tm_rslt*                            Simulate_results_arg = ( tm_rslt* )Simulate_results.GetArray(); \
tr_float_t*                         Simulator_measurement_arg = ( tr_float_t* )Simulator_measurement.GetArray(); \
boolean*                            Execute_sites_serially_arg = ( boolean* )Execute_sites_serially.GetArray(); \
Log*                                Log_enable_arg       = ( Log* )Log_enable.GetArray(); \
evc_Pgid*                           Analysis_pins_arg    = ( evc_Pgid* )Analysis_pins.GetArray(); \
ev_multi_evc_ArrayId*               Per_pin_measurements_arg = ( ev_multi_evc_ArrayId* )Per_pin_measurements.GetMultiArray(); \
boolean*                            Post_process_expression_arg = ( boolean* )Post_process_expression.GetArray(); \
boolean*                            Characterization_enable_arg = ( boolean* )Characterization_enable.GetArray(); \
evc_Pgid*                           Characterization_pins_arg = ( evc_Pgid* )Characterization_pins.GetArray(); \
BaseSymbol**                        Independent_axis_arg = ( BaseSymbol** )Independent_axis.GetArray(); \
BaseSymbol**                        Micro_flow_control_arg = ( BaseSymbol** )Micro_flow_control.GetArray(); \
boolean*                            Characterization_enable_1_arg = ( boolean* )Characterization_enable_1.GetArray(); \
evc_Pgid*                           Characterization_pins_1_arg = ( evc_Pgid* )Characterization_pins_1.GetArray(); \
BaseSymbol**                        Independent_axis_1_arg = ( BaseSymbol** )Independent_axis_1.GetArray(); \
BaseSymbol**                        Micro_flow_control_1_arg = ( BaseSymbol** )Micro_flow_control_1.GetArray(); \
boolean*                            Characterization_enable_2_arg = ( boolean* )Characterization_enable_2.GetArray(); \
evc_Pgid*                           Characterization_pins_2_arg = ( evc_Pgid* )Characterization_pins_2.GetArray(); \
BaseSymbol**                        Independent_axis_2_arg = ( BaseSymbol** )Independent_axis_2.GetArray(); \
BaseSymbol**                        Micro_flow_control_2_arg = ( BaseSymbol** )Micro_flow_control_2.GetArray(); \
boolean*                            Characterization_enable_3_arg = ( boolean* )Characterization_enable_3.GetArray(); \
evc_Pgid*                           Characterization_pins_3_arg = ( evc_Pgid* )Characterization_pins_3.GetArray(); \
BaseSymbol**                        Independent_axis_3_arg = ( BaseSymbol** )Independent_axis_3.GetArray(); \
BaseSymbol**                        Micro_flow_control_3_arg = ( BaseSymbol** )Micro_flow_control_3.GetArray(); \
boolean*                            Characterization_enable_4_arg = ( boolean* )Characterization_enable_4.GetArray(); \
evc_Pgid*                           Characterization_pins_4_arg = ( evc_Pgid* )Characterization_pins_4.GetArray(); \
BaseSymbol**                        Independent_axis_4_arg = ( BaseSymbol** )Independent_axis_4.GetArray(); \
BaseSymbol**                        Micro_flow_control_4_arg = ( BaseSymbol** )Micro_flow_control_4.GetArray(); \
int                                 number_of_columns    = Test_enable.GetNumOfElements()

#endif // _TIVIAREST_HXX_
