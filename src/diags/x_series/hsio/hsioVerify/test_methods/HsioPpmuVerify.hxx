//******************************************************************************
//
//  Module : HsioPpmuVerify.hxx
//  Purpose: Header file for HsioPpmuVerify
//
// NOTE: DO NOT MODIFY THIS FILE.  THIS FILE IS MACHINE GENERATED AND WILL BE
//       AUTOMATICALLY RECREATED.  ANY CHANGES MADE WILL BE LOST.
//
//******************************************************************************

#if !defined(_HSIOPPMUVERIFY_HXX_)
#define _HSIOPPMUVERIFY_HXX_

// IMPORT LIBRARIES ************************************************************

#include <tm_globals.hxx>
#include <TMMid.hxx>
#include <IDrivers/LTXdiags.hxx>

// CONSTANT DECLARATION ********************************************************

#if !defined(__DATE__)
#define __DATE__ "NoDate"
#endif

#if !defined(__TIME__)
#define __TIME__ "NoTime"
#endif

// CLASS DECLARATION ***********************************************************

class HsioPpmuVerify : public evm_BaseTestMethod
{
   public: 

      // The following functions are to be coded by the TestMethod programmer.
      virtual evm_ReturnValue ExecuteWrapper( void ) { return (Execute()); } 
      tm_rslt                 Execute( void );
      virtual void            MakeReady( EVt_MethodStages stage );
      virtual void            StartUp( void );
      virtual boolean         ParamCheck( void );
      virtual evm_ReturnValue RTParamCheck( boolean &result );
      virtual void            Reset( void );
      virtual void            Release( void );
      virtual void            Help( void );
      static  void            ProgramLoad ( void );
      static  void            ProgramUnLoad ( void );
      static  void            ProcessStart ( void );
      static  void            ProcessEnd ( void );
      static  void            ResetRecover( void );

      // The following functions are coded by the MethodTool in the mid file.
      HsioPpmuVerify( void );
      ~HsioPpmuVerify( void );
      virtual void  DebugDump( FILE* the_file = stderr, int the_indent = 0 );
      virtual void  LoadFields( Shmptr1dArray& the_lp );
      virtual void  UnLoadFields( Shmptr1dArray& the_lp );

      // The following functions are initially coded by the MethodTool in the cxx file.
      static const char* CompileDate( void );

   private: 
      // Here are the 'parameters' to the TestMethod.  The TestMethod
      // programmer should use these.
      EV_IntArray                         TestEnable;
      EV_IntArray                         ExecutionMode;
      EV_PinArray                         TestPins;
      EV_IntArray                         EnableForceVoltage;
      EV_IntArray                         EnableMeasureVoltage;
      EV_IntArray                         EnableForceCurrentRangeA;
      EV_IntArray                         EnableForceCurrentRangeB;
      EV_IntArray                         EnableMeasureCurrentRangeA;
      EV_IntArray                         EnableMeasureCurrentRangeB;
      EV_IntArray                         EnableVoltageClamp;
      EV_IntArray                         EnableCurrentClampRangeA;
      EV_IntArray                         EnableCurrentClampRangeB;
      arg_switch                          AnalysisEnable;
      EV_FloatArray                       FV_high_pt;
      EV_FloatArray                       FV_low_pt;
      EV_IntArray                         FV_num_pts;
      EV_FloatArray                       MV_high_pt;
      EV_FloatArray                       MV_low_pt;
      EV_IntArray                         MV_num_pts;
      EV_FloatArray                       FI_rangeA_high_pt;
      EV_FloatArray                       FI_rangeA_low_pt;
      EV_IntArray                         FI_rangeA_num_pts;
      EV_FloatArray                       FI_rangeB_high_pt;
      EV_FloatArray                       FI_rangeB_low_pt;
      EV_IntArray                         FI_rangeB_num_pts;
      EV_FloatArray                       MI_rangeA_high_pt;
      EV_FloatArray                       MI_rangeA_low_pt;
      EV_IntArray                         MI_rangeA_num_pts;
      EV_FloatArray                       MI_rangeB_high_pt;
      EV_FloatArray                       MI_rangeB_low_pt;
      EV_IntArray                         MI_rangeB_num_pts;
      EV_FloatArray                       Vch_high_pt;
      EV_FloatArray                       Vch_low_pt;
      EV_IntArray                         Vch_num_pts;
      EV_FloatArray                       Vcl_high_pt;
      EV_FloatArray                       Vcl_low_pt;
      EV_IntArray                         Vcl_num_pts;
      EV_FloatArray                       I_clamp_rangeA_high_pt;
      EV_FloatArray                       I_clamp_rangeA_low_pt;
      EV_IntArray                         I_clamp_rangeA_num_pts;
      EV_FloatArray                       I_clamp_rangeB_high_pt;
      EV_FloatArray                       I_clamp_rangeB_low_pt;
      EV_IntArray                         I_clamp_rangeB_num_pts;
      EV_FloatArray                       Corner_v_start_pt;
      EV_FloatArray                       Corner_v_stop_pt;
      EV_FloatArray                       Corner_i_rngA_start_pt;
      EV_FloatArray                       Corner_i_rngA_stop_pt;
      EV_FloatArray                       Corner_i_rngB_start_pt;
      EV_FloatArray                       Corner_i_rngB_stop_pt;
      EV_IntArray                         Corner_i_num_pts;
      EV_IntArray                         Corner_v_num_pts;
      arg_switch                          CharacterizationEnable;
      EV_IntArray                         Guardband;
      EV_IntArray                         ShowErrorAsPercent;
      EV_IntArray                         GeneratePlotData;
      EV_IntArray                         EnableCornerRngATest;
      EV_IntArray                         EnableCornerRngBTest;
}; // class HsioPpmuVerify */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

#define HsioPpmuVerify_ARGUMENT_ARRAYS \
boolean*                            TestEnable_arg       = ( boolean* )TestEnable.GetArray(); \
dcv_TM_Exec_Mode*                   ExecutionMode_arg    = ( dcv_TM_Exec_Mode* )ExecutionMode.GetArray(); \
evc_Pgid*                           TestPins_arg         = ( evc_Pgid* )TestPins.GetArray(); \
boolean*                            EnableForceVoltage_arg = ( boolean* )EnableForceVoltage.GetArray(); \
boolean*                            EnableMeasureVoltage_arg = ( boolean* )EnableMeasureVoltage.GetArray(); \
boolean*                            EnableForceCurrentRangeA_arg = ( boolean* )EnableForceCurrentRangeA.GetArray(); \
boolean*                            EnableForceCurrentRangeB_arg = ( boolean* )EnableForceCurrentRangeB.GetArray(); \
boolean*                            EnableMeasureCurrentRangeA_arg = ( boolean* )EnableMeasureCurrentRangeA.GetArray(); \
boolean*                            EnableMeasureCurrentRangeB_arg = ( boolean* )EnableMeasureCurrentRangeB.GetArray(); \
boolean*                            EnableVoltageClamp_arg = ( boolean* )EnableVoltageClamp.GetArray(); \
boolean*                            EnableCurrentClampRangeA_arg = ( boolean* )EnableCurrentClampRangeA.GetArray(); \
boolean*                            EnableCurrentClampRangeB_arg = ( boolean* )EnableCurrentClampRangeB.GetArray(); \
tr_float_t*                         FV_high_pt_arg       = ( tr_float_t* )FV_high_pt.GetArray(); \
tr_float_t*                         FV_low_pt_arg        = ( tr_float_t* )FV_low_pt.GetArray(); \
int*                                FV_num_pts_arg       = ( int* )FV_num_pts.GetArray(); \
tr_float_t*                         MV_high_pt_arg       = ( tr_float_t* )MV_high_pt.GetArray(); \
tr_float_t*                         MV_low_pt_arg        = ( tr_float_t* )MV_low_pt.GetArray(); \
int*                                MV_num_pts_arg       = ( int* )MV_num_pts.GetArray(); \
tr_float_t*                         FI_rangeA_high_pt_arg = ( tr_float_t* )FI_rangeA_high_pt.GetArray(); \
tr_float_t*                         FI_rangeA_low_pt_arg = ( tr_float_t* )FI_rangeA_low_pt.GetArray(); \
int*                                FI_rangeA_num_pts_arg = ( int* )FI_rangeA_num_pts.GetArray(); \
tr_float_t*                         FI_rangeB_high_pt_arg = ( tr_float_t* )FI_rangeB_high_pt.GetArray(); \
tr_float_t*                         FI_rangeB_low_pt_arg = ( tr_float_t* )FI_rangeB_low_pt.GetArray(); \
int*                                FI_rangeB_num_pts_arg = ( int* )FI_rangeB_num_pts.GetArray(); \
tr_float_t*                         MI_rangeA_high_pt_arg = ( tr_float_t* )MI_rangeA_high_pt.GetArray(); \
tr_float_t*                         MI_rangeA_low_pt_arg = ( tr_float_t* )MI_rangeA_low_pt.GetArray(); \
int*                                MI_rangeA_num_pts_arg = ( int* )MI_rangeA_num_pts.GetArray(); \
tr_float_t*                         MI_rangeB_high_pt_arg = ( tr_float_t* )MI_rangeB_high_pt.GetArray(); \
tr_float_t*                         MI_rangeB_low_pt_arg = ( tr_float_t* )MI_rangeB_low_pt.GetArray(); \
int*                                MI_rangeB_num_pts_arg = ( int* )MI_rangeB_num_pts.GetArray(); \
tr_float_t*                         Vch_high_pt_arg      = ( tr_float_t* )Vch_high_pt.GetArray(); \
tr_float_t*                         Vch_low_pt_arg       = ( tr_float_t* )Vch_low_pt.GetArray(); \
int*                                Vch_num_pts_arg      = ( int* )Vch_num_pts.GetArray(); \
tr_float_t*                         Vcl_high_pt_arg      = ( tr_float_t* )Vcl_high_pt.GetArray(); \
tr_float_t*                         Vcl_low_pt_arg       = ( tr_float_t* )Vcl_low_pt.GetArray(); \
int*                                Vcl_num_pts_arg      = ( int* )Vcl_num_pts.GetArray(); \
tr_float_t*                         I_clamp_rangeA_high_pt_arg = ( tr_float_t* )I_clamp_rangeA_high_pt.GetArray(); \
tr_float_t*                         I_clamp_rangeA_low_pt_arg = ( tr_float_t* )I_clamp_rangeA_low_pt.GetArray(); \
int*                                I_clamp_rangeA_num_pts_arg = ( int* )I_clamp_rangeA_num_pts.GetArray(); \
tr_float_t*                         I_clamp_rangeB_high_pt_arg = ( tr_float_t* )I_clamp_rangeB_high_pt.GetArray(); \
tr_float_t*                         I_clamp_rangeB_low_pt_arg = ( tr_float_t* )I_clamp_rangeB_low_pt.GetArray(); \
int*                                I_clamp_rangeB_num_pts_arg = ( int* )I_clamp_rangeB_num_pts.GetArray(); \
tr_float_t*                         Corner_v_start_pt_arg = ( tr_float_t* )Corner_v_start_pt.GetArray(); \
tr_float_t*                         Corner_v_stop_pt_arg = ( tr_float_t* )Corner_v_stop_pt.GetArray(); \
tr_float_t*                         Corner_i_rngA_start_pt_arg = ( tr_float_t* )Corner_i_rngA_start_pt.GetArray(); \
tr_float_t*                         Corner_i_rngA_stop_pt_arg = ( tr_float_t* )Corner_i_rngA_stop_pt.GetArray(); \
tr_float_t*                         Corner_i_rngB_start_pt_arg = ( tr_float_t* )Corner_i_rngB_start_pt.GetArray(); \
tr_float_t*                         Corner_i_rngB_stop_pt_arg = ( tr_float_t* )Corner_i_rngB_stop_pt.GetArray(); \
int*                                Corner_i_num_pts_arg = ( int* )Corner_i_num_pts.GetArray(); \
int*                                Corner_v_num_pts_arg = ( int* )Corner_v_num_pts.GetArray(); \
int*                                Guardband_arg        = ( int* )Guardband.GetArray(); \
boolean*                            ShowErrorAsPercent_arg = ( boolean* )ShowErrorAsPercent.GetArray(); \
dcv_PlotDataFormat*                 GeneratePlotData_arg = ( dcv_PlotDataFormat* )GeneratePlotData.GetArray(); \
boolean*                            EnableCornerRngATest_arg = ( boolean* )EnableCornerRngATest.GetArray(); \
boolean*                            EnableCornerRngBTest_arg = ( boolean* )EnableCornerRngBTest.GetArray(); \
int                                 number_of_columns    = TestEnable.GetNumOfElements()

#endif // _HSIOPPMUVERIFY_HXX_
