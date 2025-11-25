//******************************************************************************
//
//  Module : TdrTest.hxx
//  Purpose: Header file for TdrTest
//
// NOTE: DO NOT MODIFY THIS FILE.  THIS FILE IS MACHINE GENERATED AND WILL BE
//       AUTOMATICALLY RECREATED.  ANY CHANGES MADE WILL BE LOST.
//
//******************************************************************************

#if !defined(_TDRTEST_HXX_)
#define _TDRTEST_HXX_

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

class TdrTest : public evm_BaseTestMethod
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
      TdrTest( void );
      ~TdrTest( void );
      virtual void  DebugDump( FILE* the_file = stderr, int the_indent = 0 );
      virtual void  LoadFields( Shmptr1dArray& the_lp );
      virtual void  UnLoadFields( Shmptr1dArray& the_lp );

      // The following functions are initially coded by the MethodTool in the cxx file.
      static const char* CompileDate( void );
      void setupTask(evc_Pgid testPins);

   private:
      // Here are the 'parameters' to the TestMethod.  The TestMethod
      // programmer should use these.
      evc_Pgid                            Test_Pins;
      arg_switch                          AnalysisArgs;
      boolean                             HaltOnTest;
      boolean                             DLogRawMeas;
      boolean                             DLogRawLevelsMeas;
      boolean                             RunShmoo;
      boolean                             PlotTransitions;
      boolean                             PlotGrid;
      boolean                             UseShmooSettings;
      tr_float_t                          ShmooTimeStart;
      tr_float_t                          ShmooTimeStop;
      int                                 ShmooTimeSteps;
      tr_float_t                          ShmooVoltStart;
      tr_float_t                          ShmooVoltStop;
      int                                 ShmooVoltSteps;
      boolean                             DumpPF_Matrix;
      boolean                             DoRepeats;
      int                                 NumRepeats;
}; // class TdrTest */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

#define TdrTest_ARGUMENT_ARRAYS \

#endif // _TDRTEST_HXX_
