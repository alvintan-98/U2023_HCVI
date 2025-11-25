//******************************************************************************
//
//  Module : envDCV.hxx
//  Purpose: Header file for envDCV
//
// NOTE: DO NOT MODIFY THIS FILE.  THIS FILE IS MACHINE GENERATED AND WILL BE
//       AUTOMATICALLY RECREATED.  ANY CHANGES MADE WILL BE LOST.
//
//******************************************************************************

#if !defined(_ENVDCV_HXX_)
#define _ENVDCV_HXX_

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

class envDCV : public evm_BaseTestMethod
{
   public: 
      // The following functions are to be coded by the TestMethod programmer.
      virtual evm_ReturnValue ExecuteWrapper( void ) { return (Execute()); } 
      tm_rslt                 Execute( void );
      virtual boolean         ParamCheck( void );

      // The following functions are coded by the MethodTool in the mid file.
      envDCV( void );
      ~envDCV( void );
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
      EV_IntArray                         NumberOfTests;
      EV_IntArray                         NumberOfFails;
      int                                 TotalTests;
      int                                 TotalFails;
      arg_switch                          DebugAnalysis;
      arg_switch                          TestCharacteristics;
      boolean                             UseDataLogger;
      EV_IntArray                         PeriodStepEnable;
      EV_FloatArray                       PeriodStart;
      EV_FloatArray                       PeriodStop;
      EV_FloatArray                       PeriodStep;
      EV_IntArray                         GenericInt;
      EV_IntArray                         GenericInt_1;
      EV_IntArray                         GenericInt_2;
      EV_IntArray                         GenericInt_3;
      EV_IntArray                         GenericInt_4;
      EV_IntArray                         GenericInt_5;
      EV_IntArray                         GenericInt_6;
      EV_FloatArray                       GenericFloat;
      evc_Pgid                            PinsUT;
      EV_IntArray                         TestFunction;
      EV_IntArray                         BaseLineMin;
      EV_ArgStrArray                      SequenceTableName;
      EV_ArgStrArray                      SequenceTableName1;
      EV_ArgStrArray                      SequenceTableName2;
      EV_ArgStrArray                      SequenceTableName3;
      EV_ArgStrArray                      SequenceTableName4;
      EV_IntArray                         UseAllPinWrite;
      EV_IntArray                         dlogModeEnum;
      EV_IntArray                         clkselEnum;
      EV_IntArray                         genericEnum;
      EV_IntArray                         genericEnum1;
      EV_IntArray                         compareModeEnum;
      EV_IntArray                         driveModeEnum;
      EV_IntArray                         ssyncEnableEnum;
      EV_IntArray                         ssyncSelectEnum;
      EV_IntArray                         TestExecMode;
      EV_IntArray                         IgnoreAllFails;
      EV_ObjectArray                      PreExecMicroFlow;
      EV_ArgStrArray                      PatternFile;
      EV_ArgStrArray                      PatternFile1;
      EV_ArgStrArray                      PatternFile2;
      EV_ArgStrArray                      PatternFile3;
      EV_ArgStrArray                      PatternFile4;
      EV_ArgStrArray                      TimingFile;
      EV_ArgStrArray                      TimingFile1;
      EV_ArgStrArray                      TimingFile2;
      EV_ArgStrArray                      TimingFile3;
      EV_ArgStrArray                      TimingFile4;
      EV_ObjectArray                      PostExecMicroFlow;
      BaseSymbol*                         LastExecMicroFlow;
      EV_ArgStrArray                      ExpectedFile;
      EV_ArgStrArray                      ExpectedFile1;
      EV_ArgStrArray                      ExpectedFile2;
      EV_ArgStrArray                      ExpectedFile3;
      EV_ArgStrArray                      ExpectedFile4;
      EV_IntArray                         ExpectedCount;
      EV_IntArray                         ExpectedCount_B;
      EV_IntArray                         LogMode;
      BaseSymbol*                         ExactInt;
      EV_ObjectArray                      PinLevels;
      EV_IntArray                         SeqMatchCode;
      EV_IntArray                         SeqMatchMask;
      EV_IntArray                         NoMarkerCal;
      EV_IntArray                         FailCount;
      EV_IntArray                         BdType;
      EV_IntArray                         BdDashMin;
      EV_IntArray                         BdRevMin;
      EV_IntArray                         BdSerMin;
      int                                 PpTestModeUT;
      EV_IntArray                         PpSpeedModeUT;
      EV_IntArray                         PreventMaint;
      friend class                        envDCVDiagContext;

      // Here is the member function for initializing the local member data.
      void init_local_member_data( void );
      void free_local_member_data( void );

      // Here is the member function requested by the programmer.
}; // class envDCV */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

#define envDCV_ARGUMENT_ARRAYS \
boolean*                            TestEnabled_arg      = ( boolean* )TestEnabled.GetArray(); \
tm_rslt*                            TestResult_arg       = ( tm_rslt* )TestResult.GetArray(); \
int*                                NumberOfTests_arg    = ( int* )NumberOfTests.GetArray(); \
int*                                NumberOfFails_arg    = ( int* )NumberOfFails.GetArray(); \
boolean*                            PeriodEnable_arg     = ( boolean* )PeriodEnable.GetArray(); \
tr_float_t*                         NominalPeriod_arg    = ( tr_float_t* )NominalPeriod.GetArray(); \
boolean*                            PeriodStepEnable_arg = ( boolean* )PeriodStepEnable.GetArray(); \
tr_float_t*                         PeriodStart_arg      = ( tr_float_t* )PeriodStart.GetArray(); \
tr_float_t*                         PeriodStop_arg       = ( tr_float_t* )PeriodStop.GetArray(); \
tr_float_t*                         PeriodStep_arg       = ( tr_float_t* )PeriodStep.GetArray(); \
int*                                GenericInt_arg       = ( int* )GenericInt.GetArray(); \
int*                                GenericInt_1_arg     = ( int* )GenericInt_1.GetArray(); \
int*                                GenericInt_2_arg     = ( int* )GenericInt_2.GetArray(); \
int*                                GenericInt_3_arg     = ( int* )GenericInt_3.GetArray(); \
int*                                GenericInt_4_arg     = ( int* )GenericInt_4.GetArray(); \
int*                                GenericInt_5_arg     = ( int* )GenericInt_5.GetArray(); \
int*                                GenericInt_6_arg     = ( int* )GenericInt_6.GetArray(); \
tr_float_t*                         GenericFloat_arg     = ( tr_float_t* )GenericFloat.GetArray(); \
const char**                        GenericFloat_unit    = GenericFloat.GetUnit(); \
dcv_TestFunction*                   TestFunction_arg     = ( dcv_TestFunction* )TestFunction.GetArray(); \
int*                                BaseLineMin_arg      = ( int* )BaseLineMin.GetArray(); \
EV_String*                          SequenceTableName_arg = ( EV_String* )SequenceTableName.GetArray(); \
EV_String*                          SequenceTableName1_arg = ( EV_String* )SequenceTableName1.GetArray(); \
EV_String*                          SequenceTableName2_arg = ( EV_String* )SequenceTableName2.GetArray(); \
EV_String*                          SequenceTableName3_arg = ( EV_String* )SequenceTableName3.GetArray(); \
EV_String*                          SequenceTableName4_arg = ( EV_String* )SequenceTableName4.GetArray(); \
boolean*                            UseAllPinWrite_arg   = ( boolean* )UseAllPinWrite.GetArray(); \
dcv_DlogMode*                       dlogModeEnum_arg     = ( dcv_DlogMode* )dlogModeEnum.GetArray(); \
dcv_Clksel*                         clkselEnum_arg       = ( dcv_Clksel* )clkselEnum.GetArray(); \
GenEnum*                            genericEnum_arg      = ( GenEnum* )genericEnum.GetArray(); \
GenEnum1*                           genericEnum1_arg     = ( GenEnum1* )genericEnum1.GetArray(); \
CompModeEnum*                       compareModeEnum_arg  = ( CompModeEnum* )compareModeEnum.GetArray(); \
DrvModeEnum*                        driveModeEnum_arg    = ( DrvModeEnum* )driveModeEnum.GetArray(); \
dcv_SSyncEnable*                    ssyncEnableEnum_arg  = ( dcv_SSyncEnable* )ssyncEnableEnum.GetArray(); \
dcv_SSyncSelect*                    ssyncSelectEnum_arg  = ( dcv_SSyncSelect* )ssyncSelectEnum.GetArray(); \
dcv_ExecMode*                       TestExecMode_arg     = ( dcv_ExecMode* )TestExecMode.GetArray(); \
boolean*                            IgnoreAllFails_arg   = ( boolean* )IgnoreAllFails.GetArray(); \
BaseSymbol**                        PreExecMicroFlow_arg = ( BaseSymbol** )PreExecMicroFlow.GetArray(); \
EV_String*                          PatternFile_arg      = ( EV_String* )PatternFile.GetArray(); \
EV_String*                          PatternFile1_arg     = ( EV_String* )PatternFile1.GetArray(); \
EV_String*                          PatternFile2_arg     = ( EV_String* )PatternFile2.GetArray(); \
EV_String*                          PatternFile3_arg     = ( EV_String* )PatternFile3.GetArray(); \
EV_String*                          PatternFile4_arg     = ( EV_String* )PatternFile4.GetArray(); \
EV_String*                          TimingFile_arg       = ( EV_String* )TimingFile.GetArray(); \
EV_String*                          TimingFile1_arg      = ( EV_String* )TimingFile1.GetArray(); \
EV_String*                          TimingFile2_arg      = ( EV_String* )TimingFile2.GetArray(); \
EV_String*                          TimingFile3_arg      = ( EV_String* )TimingFile3.GetArray(); \
EV_String*                          TimingFile4_arg      = ( EV_String* )TimingFile4.GetArray(); \
BaseSymbol**                        PostExecMicroFlow_arg = ( BaseSymbol** )PostExecMicroFlow.GetArray(); \
EV_String*                          ExpectedFile_arg     = ( EV_String* )ExpectedFile.GetArray(); \
EV_String*                          ExpectedFile1_arg    = ( EV_String* )ExpectedFile1.GetArray(); \
EV_String*                          ExpectedFile2_arg    = ( EV_String* )ExpectedFile2.GetArray(); \
EV_String*                          ExpectedFile3_arg    = ( EV_String* )ExpectedFile3.GetArray(); \
EV_String*                          ExpectedFile4_arg    = ( EV_String* )ExpectedFile4.GetArray(); \
int*                                ExpectedCount_arg    = ( int* )ExpectedCount.GetArray(); \
int*                                ExpectedCount_B_arg  = ( int* )ExpectedCount_B.GetArray(); \
dcv_ResultMode*                     LogMode_arg          = ( dcv_ResultMode* )LogMode.GetArray(); \
BaseSymbol**                        PinLevels_arg        = ( BaseSymbol** )PinLevels.GetArray(); \
int*                                SeqMatchCode_arg     = ( int* )SeqMatchCode.GetArray(); \
int*                                SeqMatchMask_arg     = ( int* )SeqMatchMask.GetArray(); \
boolean*                            NoMarkerCal_arg      = ( boolean* )NoMarkerCal.GetArray(); \
dcv_WaveFormSampleRate*             WaveFormSampleFreq_arg = ( dcv_WaveFormSampleRate* )WaveFormSampleFreq.GetArray(); \
dcv_WaveFormVern*                   WaveFormVernier_arg  = ( dcv_WaveFormVern* )WaveFormVernier.GetArray(); \
dcv_WaveFormSource*                 WaveFormSampleSource_arg = ( dcv_WaveFormSource* )WaveFormSampleSource.GetArray(); \
int*                                FailCount_arg        = ( int* )FailCount.GetArray(); \
int*                                LoopAddr_arg         = ( int* )LoopAddr.GetArray(); \
dcv_LoopMode*                       loopMode_arg         = ( dcv_LoopMode* )loopMode.GetArray(); \
int*                                loopAddress_arg      = ( int* )loopAddress.GetArray(); \
int*                                loopCount_arg        = ( int* )loopCount.GetArray(); \
dcv_Boardtype*                      BdType_arg           = ( dcv_Boardtype* )BdType.GetArray(); \
int*                                BdDashMin_arg        = ( int* )BdDashMin.GetArray(); \
int*                                BdRevMin_arg         = ( int* )BdRevMin.GetArray(); \
int*                                BdSerMin_arg         = ( int* )BdSerMin.GetArray(); \
int*                                PpSpeedModeUT_arg    = ( int* )PpSpeedModeUT.GetArray(); \
boolean*                            PreventMaint_arg     = ( boolean* )PreventMaint.GetArray(); \
int                                 number_of_columns    = TestEnabled.GetNumOfElements()

#endif // _ENVDCV_HXX_
