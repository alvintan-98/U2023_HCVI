//******************************************************************************
//
//  Module : TsetTest.hxx
//  Purpose: Header file for TsetTest
//
// NOTE: DO NOT MODIFY THIS FILE.  THIS FILE IS MACHINE GENERATED AND WILL BE
//       AUTOMATICALLY RECREATED.  ANY CHANGES MADE WILL BE LOST.
//
//******************************************************************************

#if !defined(_TSETTEST_HXX_)
#define _TSETTEST_HXX_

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

class TsetTest : public evm_BaseTestMethod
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
      TsetTest( void );
      ~TsetTest( void );
      virtual void  DebugDump( FILE* the_file = stderr, int the_indent = 0 );
      virtual void  LoadFields( Shmptr1dArray& the_lp );
      virtual void  UnLoadFields( Shmptr1dArray& the_lp );

      // The following functions are initially coded by the MethodTool in the cxx file.
      static const char* CompileDate( void );
      void setupTask(evc_Pgid testPins);

   private: 
      // Here are the 'parameters' to the TestMethod.  The TestMethod
      // programmer should use these.
      EV_IntArray                         TestEnable;
      evc_Pgid                            PinUT;
      EV_ArgStrArray                      PatternFile;
      EV_ArgStrArray                      TimingFile;
      EV_ArgStrArray                      SequenceTable;
      EV_ArgStrArray                      SequenceTable_1;
      EV_IntArray                         TSet_No_Fails;
      EV_IntArray                         TSet_With_Fails;
      EV_IntArray                         Global_Fail;
      EV_IntArray                         Cycle_Count;
      EV_IntArray                         GenericInt;
      EV_IntArray                         GenericInt_1;
      EV_FloatArray                       GenericFloat;
      EV_IntArray                         NoMarkerCal;
      EV_IntArray                         RefClock;
      EV_IntArray                         BoardType;
      EV_ObjectArray                      PreMicroflow;
      EV_ObjectArray                      PostMicroflow;
      arg_switch                          AnalysisSwitch;
      arg_switch                          CharacterizationSwitch;
      EV_IntArray                         NumberOfTests;
      EV_IntArray                         NumberOfFails;
      int                                 TotalTests;
      int                                 TotalFails;
}; // class TsetTest */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

#define TsetTest_ARGUMENT_ARRAYS \
boolean*                            TestEnable_arg       = ( boolean* )TestEnable.GetArray(); \
EV_String*                          PatternFile_arg      = ( EV_String* )PatternFile.GetArray(); \
EV_String*                          TimingFile_arg       = ( EV_String* )TimingFile.GetArray(); \
EV_String*                          SequenceTable_arg    = ( EV_String* )SequenceTable.GetArray(); \
EV_String*                          SequenceTable_1_arg  = ( EV_String* )SequenceTable_1.GetArray(); \
boolean*                            TSet_No_Fails_arg    = ( boolean* )TSet_No_Fails.GetArray(); \
boolean*                            TSet_With_Fails_arg  = ( boolean* )TSet_With_Fails.GetArray(); \
boolean*                            Global_Fail_arg      = ( boolean* )Global_Fail.GetArray(); \
boolean*                            Cycle_Count_arg      = ( boolean* )Cycle_Count.GetArray(); \
int*                                GenericInt_arg       = ( int* )GenericInt.GetArray(); \
int*                                GenericInt_1_arg     = ( int* )GenericInt_1.GetArray(); \
tr_float_t*                         GenericFloat_arg     = ( tr_float_t* )GenericFloat.GetArray(); \
const char**                        GenericFloat_unit    = GenericFloat.GetUnit(); \
boolean*                            NoMarkerCal_arg      = ( boolean* )NoMarkerCal.GetArray(); \
dcv_Clksel*                         RefClock_arg         = ( dcv_Clksel* )RefClock.GetArray(); \
dcv_Boardtype*                      BoardType_arg        = ( dcv_Boardtype* )BoardType.GetArray(); \
BaseSymbol**                        PreMicroflow_arg     = ( BaseSymbol** )PreMicroflow.GetArray(); \
BaseSymbol**                        PostMicroflow_arg    = ( BaseSymbol** )PostMicroflow.GetArray(); \
int*                                NumberOfTests_arg    = ( int* )NumberOfTests.GetArray(); \
int*                                NumberOfFails_arg    = ( int* )NumberOfFails.GetArray(); \
int                                 number_of_columns    = TestEnable.GetNumOfElements()

#endif // _TSETTEST_HXX_
