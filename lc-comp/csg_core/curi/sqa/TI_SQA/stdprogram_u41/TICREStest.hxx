/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TICREStest.hxx                
        VERSION NO.     : 1.15
        FILE CREATED    : 11/29/12 14:31:33
        PREVIOUS DELTA  : 09/26/05 18:47:58
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TICREStest.hxx
        copyright         Texas Instruments, Inc.
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TICREStest.hxx                   ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***  hho      1.0     06/13/02    First release of TICREStest       ***/
/***  hho      1.1     06/13/02    Add comments                      ***/
/***  hho      1.2     06/13/02    Add comments                      ***/
/***  hho      1.3     06/19/02    Change all CREStest to TICREStest ***/
/***  hho      1.4     06/27/02    Add Worst_pin_max/min and         ***/
/***                               min/max_resistance parameters to  ***/
/***                               analysis.                         ***/
/***  hho      1.5     07/23/02    Add statistical analysis output   ***/
/***                               parameters: mean resistance,      ***/
/***                               standard deviation and 3Sigma     ***/
/***                               parameters: mean resistance,      ***/
/***                               standard deviation and 3Sigma.    ***/
/***  hho      1.6     08/09/02    Add Stat_Analysis_Output parameter***/
/***                               to turn on/off the stat. analysis ***/
/***                               outputs.                          ***/
/***  hho      1.7     06/26/03    Add the Filename argument to the  ***/
/***                               analysis section to allow sending ***/
/***                               outputs to a file.                ***/
/***  hho      1.8     12/16/03    Add multisite to Worst_pin_max_arg***/
/***                               and Worst_pin_min_arg.            ***/
/***  hho      1.9     12/16/03    Updated comments                  ***/
/***  mdu      1.10    04/23/04    Update to add Max_allowed_current ***/
/***  hho      1.11    05/21/04    Add Post_process_expression &     ***/
/***                               Dlog arguments.                   ***/
/***  hho      1.12    05/21/04    Update comments                   ***/
/***  hho      1.13    07/08/05    Delete Preset_pattern_index &     ***/
/***                               Override_pattern_fails arguments. ***/
/***                               Add TWDatalog argument.           ***/
/***  hho      1.14    08/10/05    Change TWDatalog arg. from boolean***/
/***                               to enums: OFF, ON & ON_with_PPID. ***/
/***                               Add RelayPinControl arg. to support**/
/***                               SPARC testware dataloging.        ***/
/***  hho      1.15    09/26/05    Change  Forced_current_1/2_arg    ***/ 
/***                               from ev_multi_float to tr_float_t.***/
/***********************************************************************/

//##############################################################################
//
//   Copyright (C) LTX 1999-2000.  All rights reserved.
//
//   Created:  Jose Avila,  Date 10-30-99
//   Updated:  Mahesh Dua and Ramana Rao, Date 06-27-02
//   Module : TICREStest.hxx
//   Purpose:  Custom resistance Test Method for TI Contact Resistance tests.
//   NOTE: DO NOT MODIFY THIS FILE.  THIS FILE IS MACHINE GENERATED AND WILL BE
//       AUTOMATICALLY RECREATED.  ANY CHANGES MADE WILL BE LOST.
//   History:
//    06-13-02  -HH-  First release of TICREStest.
//    06-19-02  -HH-  Change all CREStest variable to TICREStest.  
//    06-27-02  -HH-  Add Worst_pin_max/min and min/max_resistance parameters to
//                    Analysis section of test method for dataloging purpose.
//    07-23-02  -HH-  Add statistical analysis output parameters: mean 
//		              resistance, standard deviation and three-sigma.
//    08-09-02  -HH-  Add Stat_Analysis_Output parameter to turn on/off the 
//                    stat. analysis outputs.
//    06-26-03  -HH-  Add the Filename argument to the analysis section to allow 
//                    sending outputs to a file.
//    12-16-03 -HH-   Add multisite to Worst_pin_max_arg and Worst_pin_min_arg.
//    12-16-03 -HH-   Updated comments.
//    04-23-04 -MD-   Update to add Max_allowed_current argument
//    05-21-04 -HH-   Add Post_process_expression & Dlog arguments.
//    07-08-05 -HH-   Delete Preset_pattern_index & Override_pattern_fails arguments. 
//                    Add TWDatalog argument.
//    08-10-05 -HH-   Change TWDatalog arg. from boolean to enums: 
//                    OFF, ON & ON_with_PPID.
//                    Add RelayPinControl arg. to support SPARC testware dataloging.
//    09-26-05 -HH-   Change Forced_current_1/2_arg from ev_multi_float to tr_float_t.
//################################################################################

#if !defined(_TICRESTEST_HXX_)
#define _TICRESTEST_HXX_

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

class TICREStest : public evm_BaseTestMethod
{
   public: 
      enum PrnOption { Dataviewer_OFF = 0,
                       Dataviewer_FailOnly = 1,
                       Dataviewer_ALL = 2
      }; // enum PrnOption
      enum TWOption { OFF = 0,
                      ON = 1,
                      ON_with_PPID = 2
      }; // enum TWOption
      enum RelayOption { NonRelay = 0,
                         RelayA = 1,
                         RelayB = 2
      }; // enum RelayOption

      // The following functions are to be coded by the TestMethod programmer.
      virtual evm_ReturnValue ExecuteWrapper( void ) { return (Execute()); } 
      ev_multi_int32          Execute( void );
      virtual void            MakeReady( EVt_MethodStages stage );
      virtual boolean         ParamCheck( void );
      virtual evm_ReturnValue RTParamCheck( boolean &result );

      // The following functions are coded by the MethodTool in the mid file.
      TICREStest( void );
      ~TICREStest( void );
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
      EV_ObjectArray                      Levels_setup;
      EV_ObjectArray                      Micro_flow_sequence;
      EV_FloatArray                       Forced_current_1;
      EV_FloatArray                       Forced_current_2;
      EV_IntArray                         Stat_Analysis_Output;
      EV_FloatArray                       Max_allowed_current;
      EV_FloatArray                       Max_expected_voltage;
      EV_FloatArray                       Measurement_delay;
      EV_IntArray                         Dlog;
      EV_IntArray                         TWDatalog;
      EV_IntArray                         RelayPinControl;
      EV_FloatArray                       Low_limit;
      EV_FloatArray                       High_limit;
      arg_switch                          Analysis_switch;
      EV_IntArray                         Measurement_averages;
      EV_IntArray                         Simulate_results;
      EV_FloatArray                       Simulator_measurement;
      EV_IntArray                         Log_enable;
      EV_PinArray                         Analysis_pins;
      EV_ArrayIdArray                     Per_pin_measurements;
      EV_PinArray                         Worst_pin_min;
      EV_FloatArray                       min_resistance;
      EV_PinArray                         Worst_pin_max;
      EV_FloatArray                       max_resistance;
      EV_FloatArray                       Mean_Resistance;
      EV_FloatArray                       Standard_Deviation;
      EV_FloatArray                       Three_Sigma_High;
      EV_FloatArray                       Three_Sigma_Low;
      EV_ArgStrArray                      Filename;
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
}; // class TICREStest */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

#define TICREStest_ARGUMENT_ARRAYS \
ev_multi_int32*                     Test_enable_arg      = ( ev_multi_int32* )Test_enable.GetMultiArray(); \
evc_Pgid*                           Test_pins_arg        = ( evc_Pgid* )Test_pins.GetArray(); \
ev_multi_int32*                     Test_result_arg      = ( ev_multi_int32* )Test_result.GetMultiArray(); \
BaseSymbol**                        Levels_setup_arg     = ( BaseSymbol** )Levels_setup.GetArray(); \
BaseSymbol**                        Micro_flow_sequence_arg = ( BaseSymbol** )Micro_flow_sequence.GetArray(); \
tr_float_t*                         Forced_current_1_arg = ( tr_float_t* )Forced_current_1.GetArray(); \
tr_float_t*                         Forced_current_2_arg = ( tr_float_t* )Forced_current_2.GetArray(); \
boolean*                            Stat_Analysis_Output_arg = ( boolean* )Stat_Analysis_Output.GetArray(); \
tr_float_t*                         Max_allowed_current_arg = ( tr_float_t* )Max_allowed_current.GetArray(); \
tr_float_t*                         Max_expected_voltage_arg = ( tr_float_t* )Max_expected_voltage.GetArray(); \
tr_float_t*                         Measurement_delay_arg = ( tr_float_t* )Measurement_delay.GetArray(); \
PrnOption*                          Dlog_arg             = ( PrnOption* )Dlog.GetArray(); \
TWOption*                           TWDatalog_arg        = ( TWOption* )TWDatalog.GetArray(); \
RelayOption*                        RelayPinControl_arg  = ( RelayOption* )RelayPinControl.GetArray(); \
ev_multi_float*                     Low_limit_arg        = ( ev_multi_float* )Low_limit.GetMultiArray(); \
ev_multi_float*                     High_limit_arg       = ( ev_multi_float* )High_limit.GetMultiArray(); \
int*                                Measurement_averages_arg = ( int* )Measurement_averages.GetArray(); \
tm_rslt*                            Simulate_results_arg = ( tm_rslt* )Simulate_results.GetArray(); \
tr_float_t*                         Simulator_measurement_arg = ( tr_float_t* )Simulator_measurement.GetArray(); \
Log*                                Log_enable_arg       = ( Log* )Log_enable.GetArray(); \
evc_Pgid*                           Analysis_pins_arg    = ( evc_Pgid* )Analysis_pins.GetArray(); \
ev_multi_evc_ArrayId*               Per_pin_measurements_arg = ( ev_multi_evc_ArrayId* )Per_pin_measurements.GetMultiArray(); \
ev_multi_evc_Pgid*                  Worst_pin_min_arg    = ( ev_multi_evc_Pgid* )Worst_pin_min.GetMultiArray(); \
ev_multi_float*                     min_resistance_arg   = ( ev_multi_float* )min_resistance.GetMultiArray(); \
ev_multi_evc_Pgid*                  Worst_pin_max_arg    = ( ev_multi_evc_Pgid* )Worst_pin_max.GetMultiArray(); \
ev_multi_float*                     max_resistance_arg   = ( ev_multi_float* )max_resistance.GetMultiArray(); \
ev_multi_float*                     Mean_Resistance_arg  = ( ev_multi_float* )Mean_Resistance.GetMultiArray(); \
ev_multi_float*                     Standard_Deviation_arg = ( ev_multi_float* )Standard_Deviation.GetMultiArray(); \
ev_multi_float*                     Three_Sigma_High_arg = ( ev_multi_float* )Three_Sigma_High.GetMultiArray(); \
ev_multi_float*                     Three_Sigma_Low_arg  = ( ev_multi_float* )Three_Sigma_Low.GetMultiArray(); \
EV_String*                          Filename_arg         = ( EV_String* )Filename.GetArray(); \
ev_multi_boolean*                   Post_process_expression_arg = ( ev_multi_boolean* )Post_process_expression.GetMultiArray(); \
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

#endif // _TICRESTEST_HXX_
