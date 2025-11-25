//******************************************************************************
//
//  Module : HsioPpmuCal.hxx
//  Purpose: Header file for HsioPpmuCal
//
// NOTE: DO NOT MODIFY THIS FILE.  THIS FILE IS MACHINE GENERATED AND WILL BE
//       AUTOMATICALLY RECREATED.  ANY CHANGES MADE WILL BE LOST.
//
//******************************************************************************

#if !defined(_HSIOPPMUCAL_HXX_)
#define _HSIOPPMUCAL_HXX_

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

class HsioPpmuCal : public evm_BaseTestMethod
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
      HsioPpmuCal( void );
      ~HsioPpmuCal( void );
      virtual void  DebugDump( FILE* the_file = stderr, int the_indent = 0 );
      virtual void  LoadFields( Shmptr1dArray& the_lp );
      virtual void  UnLoadFields( Shmptr1dArray& the_lp );

      // The following functions are initially coded by the MethodTool in the cxx file.
      static const char* CompileDate( void );

   private: 
      // Here are the 'parameters' to the TestMethod.  The TestMethod
      // programmer should use these.
      boolean                             TestEnable;
      dcv_TM_Exec_Mode                    ExecutionMode;
      evc_Pgid                            TestPins;
      boolean                             EnableForceVoltage;
      boolean                             EnableMeasureVoltage;
      boolean                             EnableForceCurrentRangeA;
      boolean                             EnableForceCurrentRangeB;
      boolean                             EnableMeasureCurrentRangeA;
      boolean                             EnableMeasureCurrentRangeB;
      boolean                             EnableVoltageClamp;
      arg_switch                          AnalysisEnable;
      tr_float_t                          FV_high_pt;
      tr_float_t                          FV_low_pt;
      int                                 FV_num_pts;
      tr_float_t                          MV_high_pt;
      tr_float_t                          MV_low_pt;
      int                                 MV_num_pts;
      tr_float_t                          FI_rangeA_high_pt;
      tr_float_t                          FI_rangeA_low_pt;
      int                                 FI_rangeA_num_pts;
      tr_float_t                          FI_rangeB_high_pt;
      tr_float_t                          FI_rangeB_low_pt;
      int                                 FI_rangeB_num_pts;
      tr_float_t                          MI_rangeA_high_pt;
      tr_float_t                          MI_rangeA_low_pt;
      int                                 MI_rangeA_num_pts;
      tr_float_t                          MI_rangeB_high_pt;
      tr_float_t                          MI_rangeB_low_pt;
      int                                 MI_rangeB_num_pts;
      tr_float_t                          Vch_high_pt;
      tr_float_t                          Vch_low_pt;
      int                                 Vch_num_pts;
      tr_float_t                          Vcl_high_pt;
      tr_float_t                          Vcl_low_pt;
      int                                 Vcl_num_pts;
      arg_switch                          CharacterizationEnable;
      int                                 Guardband;
      boolean                             ShowErrorAsPercent;
      dcv_PlotDataFormat                  GeneratePlotData;
      boolean                             Enable_CMRR_Cal;
      boolean                             SaveCalfile;
}; // class HsioPpmuCal */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

#define HsioPpmuCal_ARGUMENT_ARRAYS \

#endif // _HSIOPPMUCAL_HXX_
