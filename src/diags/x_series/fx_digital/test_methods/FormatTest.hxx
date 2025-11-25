//******************************************************************************
//
//  Module : FormatTest.hxx
//  Purpose: Header file for FormatTest
//
// NOTE: DO NOT MODIFY THIS FILE.  THIS FILE IS MACHINE GENERATED AND WILL BE
//       AUTOMATICALLY RECREATED.  ANY CHANGES MADE WILL BE LOST.
//
//******************************************************************************

#if !defined(_FORMATTEST_HXX_)
#define _FORMATTEST_HXX_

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

class FormatTest : public evm_BaseTestMethod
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
      FormatTest( void );
      ~FormatTest( void );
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
      EV_ArgStrArray                      SequenceTable_2;
      EV_ArgStrArray                      SequenceTable_3;
      EV_ArgStrArray                      SequenceTable_4;
      EV_ArgStrArray                      SequenceTable_5;
      EV_ArgStrArray                      SequenceTable_6;
      EV_ArgStrArray                      SequenceTable_7;
      EV_ArgStrArray                      SequenceTable_8;
      EV_ArgStrArray                      SequenceTable_9;
      EV_ArgStrArray                      SequenceTable_10;
      EV_ArgStrArray                      SequenceTable_11;
      EV_ArgStrArray                      SequenceTable_12;
      EV_ArgStrArray                      SequenceTable_13;
      EV_ArgStrArray                      SequenceTable_14;
      EV_ArgStrArray                      SequenceTable_15;
      EV_ArgStrArray                      SequenceTable_16;
      EV_ArgStrArray                      SequenceTable_17;
      EV_IntArray                         Compare_Formats;
      EV_IntArray                         Drive_Pre_Data;
      EV_IntArray                         Drive_Data;
      EV_IntArray                         Drive_Post_Data;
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
}; // class FormatTest */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

#define FormatTest_ARGUMENT_ARRAYS \
boolean*                            TestEnable_arg       = ( boolean* )TestEnable.GetArray(); \
EV_String*                          PatternFile_arg      = ( EV_String* )PatternFile.GetArray(); \
EV_String*                          TimingFile_arg       = ( EV_String* )TimingFile.GetArray(); \
EV_String*                          SequenceTable_arg    = ( EV_String* )SequenceTable.GetArray(); \
EV_String*                          SequenceTable_1_arg  = ( EV_String* )SequenceTable_1.GetArray(); \
EV_String*                          SequenceTable_2_arg  = ( EV_String* )SequenceTable_2.GetArray(); \
EV_String*                          SequenceTable_3_arg  = ( EV_String* )SequenceTable_3.GetArray(); \
EV_String*                          SequenceTable_4_arg  = ( EV_String* )SequenceTable_4.GetArray(); \
EV_String*                          SequenceTable_5_arg  = ( EV_String* )SequenceTable_5.GetArray(); \
EV_String*                          SequenceTable_6_arg  = ( EV_String* )SequenceTable_6.GetArray(); \
EV_String*                          SequenceTable_7_arg  = ( EV_String* )SequenceTable_7.GetArray(); \
EV_String*                          SequenceTable_8_arg  = ( EV_String* )SequenceTable_8.GetArray(); \
EV_String*                          SequenceTable_9_arg  = ( EV_String* )SequenceTable_9.GetArray(); \
EV_String*                          SequenceTable_10_arg = ( EV_String* )SequenceTable_10.GetArray(); \
EV_String*                          SequenceTable_11_arg = ( EV_String* )SequenceTable_11.GetArray(); \
EV_String*                          SequenceTable_12_arg = ( EV_String* )SequenceTable_12.GetArray(); \
EV_String*                          SequenceTable_13_arg = ( EV_String* )SequenceTable_13.GetArray(); \
EV_String*                          SequenceTable_14_arg = ( EV_String* )SequenceTable_14.GetArray(); \
EV_String*                          SequenceTable_15_arg = ( EV_String* )SequenceTable_15.GetArray(); \
EV_String*                          SequenceTable_16_arg = ( EV_String* )SequenceTable_16.GetArray(); \
EV_String*                          SequenceTable_17_arg = ( EV_String* )SequenceTable_17.GetArray(); \
boolean*                            Compare_Formats_arg  = ( boolean* )Compare_Formats.GetArray(); \
boolean*                            Drive_Pre_Data_arg   = ( boolean* )Drive_Pre_Data.GetArray(); \
boolean*                            Drive_Data_arg       = ( boolean* )Drive_Data.GetArray(); \
boolean*                            Drive_Post_Data_arg  = ( boolean* )Drive_Post_Data.GetArray(); \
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

#endif // _FORMATTEST_HXX_
