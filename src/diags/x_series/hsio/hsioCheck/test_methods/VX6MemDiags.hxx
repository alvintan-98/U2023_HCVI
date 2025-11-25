//******************************************************************************
//
//  Module : VX6MemDiags.hxx
//  Purpose: Header file for VX6MemDiags
//
// NOTE: DO NOT MODIFY THIS FILE.  THIS FILE IS MACHINE GENERATED AND WILL BE
//       AUTOMATICALLY RECREATED.  ANY CHANGES MADE WILL BE LOST.
//
//******************************************************************************

#if !defined(_VX6MEMDIAGS_HXX_)
#define _VX6MEMDIAGS_HXX_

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

class VX6MemDiags : public evm_BaseTestMethod
{
   public: 
      enum TestModeName { FullReadCompare = 0,
                          MajorCarryReadCompare = 1
      }; // enum TestModeName

      // The following functions are to be coded by the TestMethod programmer.
      virtual evm_ReturnValue ExecuteWrapper( void ) { return (Execute()); } 
      tm_rslt                 Execute( void );
      virtual boolean         ParamCheck( void );

      // The following functions are coded by the MethodTool in the mid file.
      VX6MemDiags( void );
      ~VX6MemDiags( void );
      virtual void  DebugDump( FILE* the_file = stderr, int the_indent = 0 );
      virtual void  LoadFields( Shmptr1dArray& the_lp );
      virtual void  UnLoadFields( Shmptr1dArray& the_lp );

      // The following functions are initially coded by the MethodTool in the cxx file.
      static const char* CompileDate( void );
      void setupTask(evc_Pgid testPins, int testSel);  //, int testSel, boolean debugEnable);
   private: 
      // Here are the 'parameters' to the TestMethod.  The TestMethod
      // programmer should use these.
      EV_IntArray                         TestEnabled;
      EV_IntArray                         TestResult;
      EV_IntArray                         NumberOfMemoriesTested;
      EV_IntArray                         NumberOfFailedMemories;
      EV_IntArray                         PeriodStepEnable;
      EV_FloatArray                       PeriodStart;
      EV_FloatArray                       PeriodStop;
      EV_FloatArray                       PeriodStep;
      EV_ArgStrArray                      PatternFile;
      EV_ArgStrArray                      TimingFile;
      arg_switch                          AnalysisSwitch;
      arg_switch                          CharacterizationSwitch;
      TestModeName                        TestMode;
      int                                 FirstWordAddress;
      int                                 EndWordAddress;
      int                                 NoVectPerWord;
      boolean                             AutoIncrement;
      boolean                             LoopOnWrites;
      boolean                             LoopOnReads;
      boolean                             UseInstalledForConfig;
      evc_Pgid                            Pins;
      EV_ObjectArray                      PreExecMicroFlow;
      EV_ObjectArray                      PostExecMicroFlow;
      EV_String                           AddressRegister;
      int                                 AddressRegProtectBits;
      int                                 MajorCarrySpan;
      EV_String                           WriteDataRegister;
      int                                 WriteProtectBits;
      EV_String                           ReadDataRegister;
      int                                 DataMask;
      int                                 PinIncrement;
      EV_String                           MemBoardIDReg;
      EV_String                           BoardName;
      BaseSymbol*                         ExactInt;
      EV_IntArray                         UseSelfTest;
      EV_IntArray                         UseAllPinWrite;
      EV_IntArray                         UniquePinMemWrite;
      EV_IntArray                         PatternSelection;
      EV_IntArray                         NoDataElements;
      EV_IntArray                         Data_00;
      EV_IntArray                         Data_01;
      EV_IntArray                         Data_02;
      EV_IntArray                         Data_03;
      EV_IntArray                         Data_04;
      EV_IntArray                         Data_05;
      EV_IntArray                         Data_06;
      EV_IntArray                         Data_07;
      EV_IntArray                         Data_08;
      EV_IntArray                         Data_09;
      EV_IntArray                         Data_10;
      EV_IntArray                         Data_11;
      EV_IntArray                         Data_12;
      EV_IntArray                         Data_13;
      EV_IntArray                         Data_14;
      EV_IntArray                         Data_15;
      EV_IntArray                         Data_16;
      EV_IntArray                         Data_17;
      EV_IntArray                         Data_18;
      EV_IntArray                         Data_19;
      EV_IntArray                         Data_20;
      EV_IntArray                         Data_21;
      EV_IntArray                         Data_22;
      EV_IntArray                         Data_23;
      EV_IntArray                         Data_24;
      EV_IntArray                         Data_25;
      EV_IntArray                         Data_26;
      EV_IntArray                         Data_27;
      EV_IntArray                         Data_28;
      EV_IntArray                         Data_29;
      EV_IntArray                         Data_30;
      EV_IntArray                         Data_31;
      friend struct memDiagContext;
   public:
         evc_Pgid &getPinsUt() { return(Pins); }
}; // class VX6MemDiags */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

#define VX6MemDiags_ARGUMENT_ARRAYS \
boolean*                            TestEnabled_arg      = ( boolean* )TestEnabled.GetArray(); \
tm_rslt*                            TestResult_arg       = ( tm_rslt* )TestResult.GetArray(); \
int*                                NumberOfMemoriesTested_arg = ( int* )NumberOfMemoriesTested.GetArray(); \
int*                                NumberOfFailedMemories_arg = ( int* )NumberOfFailedMemories.GetArray(); \
boolean*                            PeriodStepEnable_arg = ( boolean* )PeriodStepEnable.GetArray(); \
tr_float_t*                         PeriodStart_arg      = ( tr_float_t* )PeriodStart.GetArray(); \
tr_float_t*                         PeriodStop_arg       = ( tr_float_t* )PeriodStop.GetArray(); \
tr_float_t*                         PeriodStep_arg       = ( tr_float_t* )PeriodStep.GetArray(); \
EV_String*                          PatternFile_arg      = ( EV_String* )PatternFile.GetArray(); \
EV_String*                          TimingFile_arg       = ( EV_String* )TimingFile.GetArray(); \
BaseSymbol**                        PreExecMicroFlow_arg = ( BaseSymbol** )PreExecMicroFlow.GetArray(); \
BaseSymbol**                        PostExecMicroFlow_arg = ( BaseSymbol** )PostExecMicroFlow.GetArray(); \
boolean*                            UseSelfTest_arg      = ( boolean* )UseSelfTest.GetArray(); \
boolean*                            UseAllPinWrite_arg   = ( boolean* )UseAllPinWrite.GetArray(); \
boolean*                            UniquePinMemWrite_arg = ( boolean* )UniquePinMemWrite.GetArray(); \
int*                                PatternSelection_arg = ( int* )PatternSelection.GetArray(); \
int*                                NoDataElements_arg   = ( int* )NoDataElements.GetArray(); \
int*                                Data_00_arg          = ( int* )Data_00.GetArray(); \
int*                                Data_01_arg          = ( int* )Data_01.GetArray(); \
int*                                Data_02_arg          = ( int* )Data_02.GetArray(); \
int*                                Data_03_arg          = ( int* )Data_03.GetArray(); \
int*                                Data_04_arg          = ( int* )Data_04.GetArray(); \
int*                                Data_05_arg          = ( int* )Data_05.GetArray(); \
int*                                Data_06_arg          = ( int* )Data_06.GetArray(); \
int*                                Data_07_arg          = ( int* )Data_07.GetArray(); \
int*                                Data_08_arg          = ( int* )Data_08.GetArray(); \
int*                                Data_09_arg          = ( int* )Data_09.GetArray(); \
int*                                Data_10_arg          = ( int* )Data_10.GetArray(); \
int*                                Data_11_arg          = ( int* )Data_11.GetArray(); \
int*                                Data_12_arg          = ( int* )Data_12.GetArray(); \
int*                                Data_13_arg          = ( int* )Data_13.GetArray(); \
int*                                Data_14_arg          = ( int* )Data_14.GetArray(); \
int*                                Data_15_arg          = ( int* )Data_15.GetArray(); \
int*                                Data_16_arg          = ( int* )Data_16.GetArray(); \
int*                                Data_17_arg          = ( int* )Data_17.GetArray(); \
int*                                Data_18_arg          = ( int* )Data_18.GetArray(); \
int*                                Data_19_arg          = ( int* )Data_19.GetArray(); \
int*                                Data_20_arg          = ( int* )Data_20.GetArray(); \
int*                                Data_21_arg          = ( int* )Data_21.GetArray(); \
int*                                Data_22_arg          = ( int* )Data_22.GetArray(); \
int*                                Data_23_arg          = ( int* )Data_23.GetArray(); \
int*                                Data_24_arg          = ( int* )Data_24.GetArray(); \
int*                                Data_25_arg          = ( int* )Data_25.GetArray(); \
int*                                Data_26_arg          = ( int* )Data_26.GetArray(); \
int*                                Data_27_arg          = ( int* )Data_27.GetArray(); \
int*                                Data_28_arg          = ( int* )Data_28.GetArray(); \
int*                                Data_29_arg          = ( int* )Data_29.GetArray(); \
int*                                Data_30_arg          = ( int* )Data_30.GetArray(); \
int*                                Data_31_arg          = ( int* )Data_31.GetArray(); \
int                                 number_of_columns    = TestEnabled.GetNumOfElements()

#endif // _VX6MEMDIAGS_HXX_
