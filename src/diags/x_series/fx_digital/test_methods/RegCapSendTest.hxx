//******************************************************************************
//
//  Module : RegCapSendTest.hxx
//  Purpose: Header file for RegCapSendTest
//
// NOTE: DO NOT MODIFY THIS FILE.  THIS FILE IS MACHINE GENERATED AND WILL BE
//       AUTOMATICALLY RECREATED.  ANY CHANGES MADE WILL BE LOST.
//
//******************************************************************************

#if !defined(_REGCAPSENDTEST_HXX_)
#define _REGCAPSENDTEST_HXX_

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

class RegCapSendTest : public evm_BaseTestMethod
{
   public: 
      enum Regcapsend { Parallel_Mixed_1A = 0,
                        Parallel_Mixed_1B = 1,
                        Parallel_Mixed_1X = 2,
                        Parallel_Mixed_1Y = 3,
                        Serial_4_LSBF = 4,
                        Serial_8_LSBF = 5,
                        Serial_8_MSBF = 6,
                        Serial_12_LSBF = 7,
                        Serial_12_MSBF = 8,
                        Serial_16_LSBF = 9,
                        Serial_16_MSBF = 10,
                        Serial_20_LSBF = 11,
                        Serial_20_MSBF = 12
      }; // enum Regcapsend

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
      RegCapSendTest( void );
      ~RegCapSendTest( void );
      virtual void  DebugDump( FILE* the_file = stderr, int the_indent = 0 );
      virtual void  LoadFields( Shmptr1dArray& the_lp );
      virtual void  UnLoadFields( Shmptr1dArray& the_lp );

      // The following functions are initially coded by the MethodTool in the cxx file.
      static const char* CompileDate( void );

      // Here are the 'parameters' to the TestMethod.  The TestMethod
      // programmer should use these.
   public:
      EV_IntArray                         TestEnable;
      evc_Pgid                            PinUT;
   private:
      EV_ArgStrArray                      PatternFile;
      EV_ArgStrArray                      TimingFile;
      EV_ArgStrArray                      SequenceTable;
   public:
      EV_IntArray                         RegCapSend_Select;
   private:
      EV_IntArray                         Global_Fail;
      EV_IntArray                         Cycle_Count;
      EV_IntArray                         Fail_Count;
      EV_IntArray                         GenericInt;
      EV_IntArray                         GenericInt_1;
      EV_FloatArray                       GenericFloat;
      EV_IntArray                         BoardType;
      EV_ObjectArray                      PreMicroflow;
      EV_ObjectArray                      PostMicroflow;
      EV_IntArray                         NoMarkerCal;
      EV_IntArray                         RefClock;
      arg_switch                          AnalysisSwitch;
      arg_switch                          CharacterizationSwitch;
      EV_IntArray                         NumberOfTests;
      EV_IntArray                         NumberOfFails;
      int                                 TotalTests;
      int                                 TotalFails;
}; // class RegCapSendTest */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

#define RegCapSendTest_ARGUMENT_ARRAYS \
boolean*                            TestEnable_arg       = ( boolean* )TestEnable.GetArray(); \
EV_String*                          PatternFile_arg      = ( EV_String* )PatternFile.GetArray(); \
EV_String*                          TimingFile_arg       = ( EV_String* )TimingFile.GetArray(); \
EV_String*                          SequenceTable_arg    = ( EV_String* )SequenceTable.GetArray(); \
Regcapsend*                         RegCapSend_Select_arg = ( Regcapsend* )RegCapSend_Select.GetArray(); \
boolean*                            Global_Fail_arg      = ( boolean* )Global_Fail.GetArray(); \
boolean*                            Cycle_Count_arg      = ( boolean* )Cycle_Count.GetArray(); \
boolean*                            Fail_Count_arg       = ( boolean* )Fail_Count.GetArray(); \
int*                                GenericInt_arg       = ( int* )GenericInt.GetArray(); \
int*                                GenericInt_1_arg     = ( int* )GenericInt_1.GetArray(); \
tr_float_t*                         GenericFloat_arg     = ( tr_float_t* )GenericFloat.GetArray(); \
const char**                        GenericFloat_unit    = GenericFloat.GetUnit(); \
dcv_Boardtype*                      BoardType_arg        = ( dcv_Boardtype* )BoardType.GetArray(); \
BaseSymbol**                        PreMicroflow_arg     = ( BaseSymbol** )PreMicroflow.GetArray(); \
BaseSymbol**                        PostMicroflow_arg    = ( BaseSymbol** )PostMicroflow.GetArray(); \
boolean*                            NoMarkerCal_arg      = ( boolean* )NoMarkerCal.GetArray(); \
dcv_Clksel*                         RefClock_arg         = ( dcv_Clksel* )RefClock.GetArray(); \
int*                                NumberOfTests_arg    = ( int* )NumberOfTests.GetArray(); \
int*                                NumberOfFails_arg    = ( int* )NumberOfFails.GetArray(); \
int                                 number_of_columns    = TestEnable.GetNumOfElements()

#endif // _REGCAPSENDTEST_HXX_
