//******************************************************************************
//
//  Module : RegSendTrig.hxx
//  Purpose: Header file for RegSendTrig
//
// NOTE: DO NOT MODIFY THIS FILE.  THIS FILE IS MACHINE GENERATED AND WILL BE
//       AUTOMATICALLY RECREATED.  ANY CHANGES MADE WILL BE LOST.
//
//******************************************************************************

#if !defined(_REGSENDTRIG_HXX_)
#define _REGSENDTRIG_HXX_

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

class RegSendTrig : public evm_BaseTestMethod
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
      RegSendTrig( void );
      ~RegSendTrig( void );
      virtual void  DebugDump( FILE* the_file = stderr, int the_indent = 0 );
      virtual void  LoadFields( Shmptr1dArray& the_lp );
      virtual void  UnLoadFields( Shmptr1dArray& the_lp );

      // The following functions are initially coded by the MethodTool in the cxx file.
      static const char* CompileDate( void );

      // Here are the 'parameters' to the TestMethod.  The TestMethod
      // programmer should use these.
   public:
      EV_IntArray                         TestEnable;
   private:
      EV_IntArray                         NumberOfTests;
      EV_IntArray                         NumberOfFails;
      int                                 TotalTests;
      int                                 TotalFails;
      arg_switch                          AnalysisSwitch;
   public:
      EV_IntArray                         Parallel_Start;
      EV_IntArray                         Serial_16_Bit_LSBF_Start;
      EV_IntArray                         Parallel_Trigger_Immediate;
      EV_IntArray                         Parallel_Trigger_End;
      EV_IntArray                         Serial_64_Bit_LSBF_Immediate;
      EV_IntArray                         Serial_64_Bit_LSBF_Trig_End;
      EV_IntArray                         Serial_16_Bit_LSBF_Trig_Immediate;
      EV_IntArray                         Serial_16_Bit_LSBF_Trig_End;
      EV_IntArray                         Serial_48_Bit_LSBF_Trig_Immediate;
      EV_IntArray                         Serial_48_Bit_LSBF_Trig_End;
   private:
      EV_IntArray                         Global_Fail;
      EV_IntArray                         Fail_Count;
      arg_switch                          CharacterizationSwitch;
   public:
      evc_Pgid                            PinUT;
   private:
      EV_ArgStrArray                      PatternFile;
      EV_ArgStrArray                      TimingFile;
      EV_IntArray                         GenericInt;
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
      EV_ObjectArray                      PreMicroflow;
      EV_ObjectArray                      PostMicroflow;
      EV_IntArray                         NoMarkerCal;
      EV_IntArray                         RefClock;
   public:
      EV_IntArray                         BoardType;
   private:
      EV_IntArray                         FactoryTest;
}; // class RegSendTrig */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

#define RegSendTrig_ARGUMENT_ARRAYS \
boolean*                            TestEnable_arg       = ( boolean* )TestEnable.GetArray(); \
int*                                NumberOfTests_arg    = ( int* )NumberOfTests.GetArray(); \
int*                                NumberOfFails_arg    = ( int* )NumberOfFails.GetArray(); \
boolean*                            Parallel_Start_arg   = ( boolean* )Parallel_Start.GetArray(); \
boolean*                            Serial_16_Bit_LSBF_Start_arg = ( boolean* )Serial_16_Bit_LSBF_Start.GetArray(); \
boolean*                            Parallel_Trigger_Immediate_arg = ( boolean* )Parallel_Trigger_Immediate.GetArray(); \
boolean*                            Parallel_Trigger_End_arg = ( boolean* )Parallel_Trigger_End.GetArray(); \
boolean*                            Serial_64_Bit_LSBF_Immediate_arg = ( boolean* )Serial_64_Bit_LSBF_Immediate.GetArray(); \
boolean*                            Serial_64_Bit_LSBF_Trig_End_arg = ( boolean* )Serial_64_Bit_LSBF_Trig_End.GetArray(); \
boolean*                            Serial_16_Bit_LSBF_Trig_Immediate_arg = ( boolean* )Serial_16_Bit_LSBF_Trig_Immediate.GetArray(); \
boolean*                            Serial_16_Bit_LSBF_Trig_End_arg = ( boolean* )Serial_16_Bit_LSBF_Trig_End.GetArray(); \
boolean*                            Serial_48_Bit_LSBF_Trig_Immediate_arg = ( boolean* )Serial_48_Bit_LSBF_Trig_Immediate.GetArray(); \
boolean*                            Serial_48_Bit_LSBF_Trig_End_arg = ( boolean* )Serial_48_Bit_LSBF_Trig_End.GetArray(); \
boolean*                            Global_Fail_arg      = ( boolean* )Global_Fail.GetArray(); \
boolean*                            Fail_Count_arg       = ( boolean* )Fail_Count.GetArray(); \
EV_String*                          PatternFile_arg      = ( EV_String* )PatternFile.GetArray(); \
EV_String*                          TimingFile_arg       = ( EV_String* )TimingFile.GetArray(); \
int*                                GenericInt_arg       = ( int* )GenericInt.GetArray(); \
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
BaseSymbol**                        PreMicroflow_arg     = ( BaseSymbol** )PreMicroflow.GetArray(); \
BaseSymbol**                        PostMicroflow_arg    = ( BaseSymbol** )PostMicroflow.GetArray(); \
boolean*                            NoMarkerCal_arg      = ( boolean* )NoMarkerCal.GetArray(); \
dcv_Clksel*                         RefClock_arg         = ( dcv_Clksel* )RefClock.GetArray(); \
dcv_Boardtype*                      BoardType_arg        = ( dcv_Boardtype* )BoardType.GetArray(); \
boolean*                            FactoryTest_arg      = ( boolean* )FactoryTest.GetArray(); \
int                                 number_of_columns    = TestEnable.GetNumOfElements()

#endif // _REGSENDTRIG_HXX_
