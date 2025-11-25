//******************************************************************************
//
//  Module : Fxtmu_multi_tmu.hxx
//  Purpose: Header file for Fxtmu_multi_tmu
//
// NOTE: DO NOT MODIFY THIS FILE.  THIS FILE IS MACHINE GENERATED AND WILL BE
//       AUTOMATICALLY RECREATED.  ANY CHANGES MADE WILL BE LOST.
//
//******************************************************************************

#if !defined(_FXTMU_MULTI_TMU_HXX_)
#define _FXTMU_MULTI_TMU_HXX_

// IMPORT LIBRARIES ************************************************************

#include <tm_globals.h>

// CONSTANT DECLARATION ********************************************************

#if !defined(__DATE__)
#define __DATE__ "NoDate"
#endif

#if !defined(__TIME__)
#define __TIME__ "NoTime"
#endif

// CLASS DECLARATION ***********************************************************

class Fxtmu_multi_tmu : public evm_BaseTestMethod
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
      Fxtmu_multi_tmu( void );
      ~Fxtmu_multi_tmu( void );
      virtual void  DebugDump( FILE* the_file = stderr, int the_indent = 0 );
      virtual void  LoadFields( Shmptr1dArray& the_lp );
      virtual void  UnLoadFields( Shmptr1dArray& the_lp );

      // The following functions are initially coded by the MethodTool in the cxx file.
      static const char* CompileDate( void );

      // Here are the 'parameters' to the TestMethod.  The TestMethod
      // programmer should use these.
      boolean                             Fxtmu_multi_tmu_test;
      evc_Pgid                            TestPins;
      EV_String                           PatternFile;
      EV_String                           TimingFile;
      EV_String                           SequenceTableName;
      int                                 base_test_id;
      arg_switch                          Analysis_Arguments;
      BaseSymbol*                         PreExecMicroFlow;
      BaseSymbol*                         PostExecMicroFlow;
      tr_float_t                          trigger_delay;
      arg_switch                          characterization_args;
}; // class Fxtmu_multi_tmu */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

#define Fxtmu_multi_tmu_ARGUMENT_ARRAYS \

#endif // _FXTMU_MULTI_TMU_HXX_
