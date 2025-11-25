 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TIMFSearch.hxx                
        VERSION NO.     : 1.2
        FILE CREATED    : 11/29/12 14:31:30
        PREVIOUS DELTA  : 05/06/02 10:52:49
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TIMFSearch.hxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TIMFSearch.cxx                   ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***        1.1     07/22/01    First releae of TIMFSearch           ***/
/***        1.2     04/30/02    Update TIMFSearch for multisite      ***/
/***                                                                 ***/
/***********************************************************************/

/***********************************************************************/
/***                                                                 ***/
/***  TIMFSearch is a TI-specific Test Method that is similar to     ***/
/*** the LTX Method PARmeas. In fact, it was copied from PARMeas and ***/
/*** modified. The modifications allow a LevelsObject and a MicroFlow***/
/*** to be executed immediately before the execution of each point   ***/
/*** of the search. This allows the user to deal with issues such    ***/
/*** as requiring a "timing sync" before each search point, or any   ***/
/*** other special setup requirements that must be repeated for each ***/
/*** point of a search.                                              ***/
/***                                                                 ***/
/***********************************************************************/

//******************************************************************************
//
//  Module : TIMFSearch.hxx
//  Purpose: Header file for TIMFSearch
//
// NOTE: DO NOT MODIFY THIS FILE.  THIS FILE IS MACHINE GENERATED AND WILL BE
//       AUTOMATICALLY RECREATED.  ANY CHANGES MADE WILL BE LOST.
//
//******************************************************************************

#if !defined(_TIMFSEARCH_HXX_)
#define _TIMFSEARCH_HXX_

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

class TIMFSearch : public evm_BaseTestMethod
{
   public: 

      // The following functions are to be coded by the TestMethod programmer.
      virtual evm_ReturnValue ExecuteWrapper( void ) { return (Execute()); } 
      ev_multi_int32          Execute( void );
      virtual void            MakeReady( EVt_MethodStages stage );
      virtual boolean         ParamCheck( void );

      // The following functions are coded by the MethodTool in the mid file.
      TIMFSearch( void );
      ~TIMFSearch( void );
      virtual void  DebugDump( FILE* the_file = stderr, int the_indent = 0 );
      virtual void  LoadFields( Shmptr1dArray& the_lp );
      virtual void  UnLoadFields( Shmptr1dArray& the_lp );

      // The following functions are initially coded by the MethodTool in the cxx file.
      static const char* CompileDate( void );

   private: 
      // Here are the 'parameters' to the TestMethod.  The TestMethod
      // programmer should use these.
      EV_IntArray                     Test_enable;
      EV_PinArray                     Test_pins;
      EV_IntArray                     Test_result;
      EV_ObjectArray                  Levels_setup;
      EV_ObjectArray                  Micro_flow_sequence;
      EV_ObjectArray                  Axis_setup;
      EV_IntArray                     Preset_pattern_index;
      EV_IntArray                     Override_pattern_fails;
      EV_IntArray                     Search_Algorithm;
      EV_FloatArray                   Parameter_results;
      arg_switch                      Analysis_switch;
      EV_IntArray                     Simulate_results;
      EV_FloatArray                   Simulator_measurement;
      EV_IntArray                     Log_enable;
      EV_PinArray                     Analysis_pins;
      arg_switch                      Characterization_switch;
      EV_IntArray                     Characterization_enable;
      EV_PinArray                     Characterization_pins;
      EV_IntArray                     Characterize_by_pin;
      EV_IntArray                     Acquisition_method;
      EV_ObjectArray                  Independent_axis;
      EV_ObjectArray                  Micro_flow_control;
      EV_IntArray                     Characterization_enable_1;
      EV_PinArray                     Characterization_pins_1;
      EV_IntArray                     Characterize_by_pin_1;
      EV_IntArray                     Acquisition_method_1;
      EV_ObjectArray                  Independent_axis_1;
      EV_ObjectArray                  Micro_flow_control_1;
      EV_IntArray                     Characterization_enable_2;
      EV_PinArray                     Characterization_pins_2;
      EV_IntArray                     Characterize_by_pin_2;
      EV_IntArray                     Acquisition_method_2;
      EV_ObjectArray                  Independent_axis_2;
      EV_ObjectArray                  Micro_flow_control_2;
      EV_IntArray                     Characterization_enable_3;
      EV_PinArray                     Characterization_pins_3;
      EV_IntArray                     Characterize_by_pin_3;
      EV_IntArray                     Acquisition_method_3;
      EV_ObjectArray                  Independent_axis_3;
      EV_ObjectArray                  Micro_flow_control_3;
      EV_IntArray                     Characterization_enable_4;
      EV_PinArray                     Characterization_pins_4;
      EV_IntArray                     Characterize_by_pin_4;
      EV_IntArray                     Acquisition_method_4;
      EV_ObjectArray                  Independent_axis_4;
      EV_ObjectArray                  Micro_flow_control_4;
}; // class TIMFSearch */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

#define TIMFSearch_ARGUMENT_ARRAYS \
Seq_en*                         Test_enable_arg                 = ( Seq_en* )Test_enable.GetArray(); \
evc_Pgid*                       Test_pins_arg                   = ( evc_Pgid* )Test_pins.GetArray(); \
ev_multi_int32*                 Test_result_arg                 = ( ev_multi_int32* )Test_result.GetMultiArray(); \
BaseSymbol**                    Levels_setup_arg                = ( BaseSymbol** )Levels_setup.GetArray(); \
BaseSymbol**                    Micro_flow_sequence_arg         = ( BaseSymbol** )Micro_flow_sequence.GetArray(); \
BaseSymbol**                    Axis_setup_arg                  = ( BaseSymbol** )Axis_setup.GetArray(); \
int*                            Preset_pattern_index_arg        = ( int* )Preset_pattern_index.GetArray(); \
boolean*                        Override_pattern_fails_arg      = ( boolean* )Override_pattern_fails.GetArray(); \
Search_method*                  Search_Algorithm_arg            = ( Search_method* )Search_Algorithm.GetArray(); \
ev_multi_float*                 Parameter_results_arg           = ( ev_multi_float* )Parameter_results.GetMultiArray(); \
tm_rslt*                        Simulate_results_arg            = ( tm_rslt* )Simulate_results.GetArray(); \
tr_float_t*                     Simulator_measurement_arg       = ( tr_float_t* )Simulator_measurement.GetArray(); \
const char**                    Simulator_measurement_unit      = Simulator_measurement.GetUnit(); \
Log*                            Log_enable_arg                  = ( Log* )Log_enable.GetArray(); \
evc_Pgid*                       Analysis_pins_arg               = ( evc_Pgid* )Analysis_pins.GetArray(); \
boolean*                        Characterization_enable_arg     = ( boolean* )Characterization_enable.GetArray(); \
evc_Pgid*                       Characterization_pins_arg       = ( evc_Pgid* )Characterization_pins.GetArray(); \
boolean*                        Characterize_by_pin_arg         = ( boolean* )Characterize_by_pin.GetArray(); \
Char_method*                    Acquisition_method_arg          = ( Char_method* )Acquisition_method.GetArray(); \
BaseSymbol**                    Independent_axis_arg            = ( BaseSymbol** )Independent_axis.GetArray(); \
BaseSymbol**                    Micro_flow_control_arg          = ( BaseSymbol** )Micro_flow_control.GetArray(); \
boolean*                        Characterization_enable_1_arg   = ( boolean* )Characterization_enable_1.GetArray(); \
evc_Pgid*                       Characterization_pins_1_arg     = ( evc_Pgid* )Characterization_pins_1.GetArray(); \
boolean*                        Characterize_by_pin_1_arg       = ( boolean* )Characterize_by_pin_1.GetArray(); \
Char_method*                    Acquisition_method_1_arg        = ( Char_method* )Acquisition_method_1.GetArray(); \
BaseSymbol**                    Independent_axis_1_arg          = ( BaseSymbol** )Independent_axis_1.GetArray(); \
BaseSymbol**                    Micro_flow_control_1_arg        = ( BaseSymbol** )Micro_flow_control_1.GetArray(); \
boolean*                        Characterization_enable_2_arg   = ( boolean* )Characterization_enable_2.GetArray(); \
evc_Pgid*                       Characterization_pins_2_arg     = ( evc_Pgid* )Characterization_pins_2.GetArray(); \
boolean*                        Characterize_by_pin_2_arg       = ( boolean* )Characterize_by_pin_2.GetArray(); \
Char_method*                    Acquisition_method_2_arg        = ( Char_method* )Acquisition_method_2.GetArray(); \
BaseSymbol**                    Independent_axis_2_arg          = ( BaseSymbol** )Independent_axis_2.GetArray(); \
BaseSymbol**                    Micro_flow_control_2_arg        = ( BaseSymbol** )Micro_flow_control_2.GetArray(); \
boolean*                        Characterization_enable_3_arg   = ( boolean* )Characterization_enable_3.GetArray(); \
evc_Pgid*                       Characterization_pins_3_arg     = ( evc_Pgid* )Characterization_pins_3.GetArray(); \
boolean*                        Characterize_by_pin_3_arg       = ( boolean* )Characterize_by_pin_3.GetArray(); \
Char_method*                    Acquisition_method_3_arg        = ( Char_method* )Acquisition_method_3.GetArray(); \
BaseSymbol**                    Independent_axis_3_arg          = ( BaseSymbol** )Independent_axis_3.GetArray(); \
BaseSymbol**                    Micro_flow_control_3_arg        = ( BaseSymbol** )Micro_flow_control_3.GetArray(); \
boolean*                        Characterization_enable_4_arg   = ( boolean* )Characterization_enable_4.GetArray(); \
evc_Pgid*                       Characterization_pins_4_arg     = ( evc_Pgid* )Characterization_pins_4.GetArray(); \
boolean*                        Characterize_by_pin_4_arg       = ( boolean* )Characterize_by_pin_4.GetArray(); \
Char_method*                    Acquisition_method_4_arg        = ( Char_method* )Acquisition_method_4.GetArray(); \
BaseSymbol**                    Independent_axis_4_arg          = ( BaseSymbol** )Independent_axis_4.GetArray(); \
BaseSymbol**                    Micro_flow_control_4_arg        = ( BaseSymbol** )Micro_flow_control_4.GetArray(); \
int                             number_of_columns               = Test_enable.GetNumOfElements()

#endif // _TIMFSEARCH_HXX_
