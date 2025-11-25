//******************************************************************************
//
//  Module : StdTimeCalVX6.hxx
//  Purpose: Header file for StdTimeCalVX6
//
// NOTE: DO NOT MODIFY THIS FILE.  THIS FILE IS MACHINE GENERATED AND WILL BE
//       AUTOMATICALLY RECREATED.  ANY CHANGES MADE WILL BE LOST.
//
//******************************************************************************

#if !defined(_STDTIMECALVX6_HXX_)
#define _STDTIMECALVX6_HXX_

// IMPORT LIBRARIES ************************************************************

#include <tm_globals.hxx>

// CONSTANT DECLARATION ********************************************************

#if !defined(__DATE__)
#define __DATE__ "NoDate"
#endif

#if !defined(__TIME__)
#define __TIME__ "NoTime"
#endif

// CLASS DECLARATION ***********************************************************

class StdTimeCalVX6 : public evm_BaseTestMethod
{
   public: 

      // The following functions are to be coded by the TestMethod programmer.
      virtual evm_ReturnValue ExecuteWrapper( void ) { return (Execute()); } 
      ev_multi_int32          Execute( void );
      virtual void            StartUp( void );
      virtual boolean         ParamCheck( void );
      virtual void            Reset( void );
      virtual void            Release( void );
      virtual void            Help( void );
      static  void            ProgramLoad ( void );
      static  void            ProgramUnLoad ( void );
      static  void            ProcessStart ( void );
      static  void            ProcessEnd ( void );
      static  void            ResetRecover( void );

      // The following functions are coded by the MethodTool in the mid file.
      StdTimeCalVX6( void );
      ~StdTimeCalVX6( void );
      virtual void  DebugDump( FILE* the_file = stderr, int the_indent = 0 );
      virtual void  LoadFields( Shmptr1dArray& the_lp );
      virtual void  UnLoadFields( Shmptr1dArray& the_lp );

      // The following functions are initially coded by the MethodTool in the cxx file.
      static const char* CompileDate( void );
      void setupTask(evc_Pgid testPins);
      char TaskName [256];
   private: 
      // Here are the 'parameters' to the TestMethod.  The TestMethod
      // programmer should use these.
      boolean                             Test_Enable;
      evc_Pgid                            DiagPins_TH1;
      evc_Pgid                            DiagPins_TH2;
      evc_Pgid                            CompositeDrivePins_TH1;
      evc_Pgid                            CompositeDrivePins_TH2;
      arg_switch                          DebugAnalysis;
      arg_switch                          TestCharacteristics;
      boolean                             Pin_PS_Capture_Cal;
      boolean                             Fail_PS_Capture_Cal;
      boolean                             Vernier_Span_Cal;
      boolean                             Rise_Fall_Cal;
      boolean                             Load_Board_Length_Measure;
      boolean                             TP_Length_Measure;
      boolean                             Comparator_Align;
      boolean                             Driver_Align;
      boolean                             Measure_Group_Offsets;
      boolean                             FXTMU_Cal;
      boolean                             FXTMU_Verify;
      boolean                             FXTMP_DC_Cal;
      boolean                             FXTMP_DC_Verify;
      boolean                             Save_Cal_File;
      boolean                             Quick_Cheque;
      boolean                             Source_Sync_Cal;
      boolean                             FXTMU_TED_MUX_Verify;

}; // class StdTimeCalVX6 */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

#define StdTimeCalVX6_ARGUMENT_ARRAYS \

#endif // _STDTIMECALVX6_HXX_
