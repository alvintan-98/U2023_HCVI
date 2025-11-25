//################################################################################
//
//   Copyright  (C) LTX San Jose Digital Division 2005. All rights reserved.
//
//   Module :   envDCV
//   Created:   Harrison Chu
//
//   Purpose:   This TestMethod is a framework used for most Waveform/Timing
//              diagnostics test platform.
//
//   History:
//
//   04/11/05  -htc- Initial Coding.  Cloned from Vx6Diagnostics and converted to
//                   Object Factory Design Pattern with each dcv_TestFunction
//                   coded as its own object.
//   09/26/05  -jnn- Changed name from GenDiag envDCV
//
//###############################################################################

#include "TestHeadSetup.hxx"
#include "include/etic/EVe_TestPins.hxx"
#include "include/etic/EVe_VoltagePs.hxx"
#include "include/etic/EVe_WriteFloat.hxx"
#include "include/gpib.hxx"
#include "include/etic/EVe_VXControl.hxx"
#include "include/hp34401a.hxx"
#include "include/etic/EVe_WriteInt.hxx"
#include "include/etic/EVe_VoltageAdc.hxx"
#include "include/etic/EVe_VoltageCalibrator.hxx"
#include "include/etic/EVe_VoltagePmu.hxx"
#include "include/hp3458a.hxx"
#include "include/etic/BaseEtic.hxx"
#include "include/etic/EVe_TestPinType.hxx"
#include "diagOpVar.hxx"
#include <comSetup.hxx>
#include "normalExecution.hxx"

// Put Unison header files after legacy Envision header files.  The Envision
// headers to not respect namespaces.
#include "Unison.h"
#include "dev/DcvApiDiagSupport.h"
#include "support_lib/include/xs/XS_Utilities.h"  // For XS_VerifyPinGroup


using namespace LTXC;
using namespace DCV;
using namespace DCVAPI;

// include Diag Test Objects here





// Local Object Factory functions
static void StartTest(envDCVDiagContext& ctx);
static void HVrelaysetup(envDCVDiagContext& ctx);
static void HVrelayreset(envDCVDiagContext& ctx);

namespace
{
enum TestsEnum {
		tDlogA = 0,
		tDlogB = 1,
		tDlogC = 2,
		tDlogD =3,
		tHV_DlogA = 4,
		tHV_DlogB = 5,
		tHV_DlogC = 6,
		tHV_DlogD =7,
		subTestDefined = 8
     };
const int maxColumn(subTestDefined );
   const int bistLogTestCount= 2;
    const std::string BistLogTaskNames[bistLogTestCount] = {
        	 "DpmSVMBistLog_200nS_Test",
        	 "DpmDVMBistLog_200nS_Test",
         };
    const std::string BistLogTitleNames[subTestDefined] = {
        	 "DlogA",
        	 "DlogB",
        	 "DlogC",
        	 "DlogD",
        	 "HV_DlogA",
        	 "HV_DlogB",
        	 "HV_DlogC",
        	 "HV_DlogD",

         };
    std::string taskName ;
    std::string titleName ;

}
void envDCV::setupTask(evc_Pgid testPins,int testSel)
{
	 XS_VerifyPinGroup (testPins);
	//XS_VerifyPinGroup((const int&)test_pins);
	 PinsUT = testPins;
//Set up default  non-array data
	TotalTests = 0;
	TotalFails = 0;
	DebugAnalysis = SWITCH_ON;
	TestCharacteristics  = SWITCH_ON;
	UseDataLogger = FALSE;
	 LastExecMicroFlow = 0;
	ExactInt = NULL;
	PpTestModeUT = 0;
	  //Size arrays
	TestEnabled.Alloc(maxColumn);
	TestResult.Alloc(maxColumn);
	NumberOfTests.Alloc(maxColumn);
	NumberOfFails.Alloc(maxColumn);
      PeriodStepEnable.Alloc(maxColumn);
      PeriodStart.Alloc(maxColumn);
      PeriodStop.Alloc(maxColumn);
      PeriodStep.Alloc(maxColumn);
      GenericInt.Alloc(maxColumn);
      GenericInt_1.Alloc(maxColumn);
      GenericInt_2.Alloc(maxColumn);
      GenericInt_3.Alloc(maxColumn);
      GenericInt_4.Alloc(maxColumn);
      GenericInt_5.Alloc(maxColumn);
      GenericInt_6.Alloc(maxColumn);
      GenericFloat.Alloc(maxColumn);
      TestFunction.Alloc(maxColumn);
      BaseLineMin.Alloc(maxColumn);
      SequenceTableName.Alloc(maxColumn);
      SequenceTableName1.Alloc(maxColumn);
      SequenceTableName2.Alloc(maxColumn);
      SequenceTableName3.Alloc(maxColumn);
      SequenceTableName4.Alloc(maxColumn);
      UseAllPinWrite.Alloc(maxColumn);
      dlogModeEnum.Alloc(maxColumn);
      clkselEnum.Alloc(maxColumn);
      genericEnum.Alloc(maxColumn);
      genericEnum1.Alloc(maxColumn);
      compareModeEnum.Alloc(maxColumn);
      driveModeEnum.Alloc(maxColumn);
      ssyncEnableEnum.Alloc(maxColumn);
      ssyncSelectEnum.Alloc(maxColumn);
      TestExecMode.Alloc(maxColumn);
      IgnoreAllFails.Alloc(maxColumn);
      PreExecMicroFlow.Alloc(maxColumn);
      PostExecMicroFlow.Alloc(maxColumn);
      PatternFile.Alloc(maxColumn);
      PatternFile1.Alloc(maxColumn);
      PatternFile2.Alloc(maxColumn);
      PatternFile3.Alloc(maxColumn);
      PatternFile4.Alloc(maxColumn);
      TimingFile.Alloc(maxColumn);
      TimingFile1.Alloc(maxColumn);
      TimingFile2.Alloc(maxColumn);
      TimingFile3.Alloc(maxColumn);
      TimingFile4.Alloc(maxColumn);
      ExpectedFile.Alloc(maxColumn);
      ExpectedFile1.Alloc(maxColumn);
      ExpectedFile2.Alloc(maxColumn);
      ExpectedFile3.Alloc(maxColumn);
      ExpectedFile4.Alloc(maxColumn);
      ExpectedCount.Alloc(maxColumn);
      ExpectedCount_B.Alloc(maxColumn);
      LogMode.Alloc(maxColumn);
      PinLevels.Alloc(maxColumn);
      SeqMatchCode.Alloc(maxColumn);
      SeqMatchMask.Alloc(maxColumn);
      NoMarkerCal.Alloc(maxColumn);
      FailCount.Alloc(maxColumn);
      BdType.Alloc(maxColumn);
      BdDashMin.Alloc(maxColumn);
      BdRevMin.Alloc(maxColumn);
      BdSerMin.Alloc(maxColumn);
      PpSpeedModeUT.Alloc(maxColumn);
      PreventMaint.Alloc(maxColumn);

      taskName = BistLogTaskNames[testSel];

   for (int colNum(0); colNum < maxColumn; colNum++)
    {
      	(TestEnabled.GetArray())[colNum] = FALSE;
    	(TestResult.GetArray())[colNum] = FALSE;
    	(PeriodStart.GetArray())[colNum] = 0;
    	(PeriodStop.GetArray())[colNum] = 0;
    	(PeriodStep.GetArray())[colNum] = 0;
    	(PeriodStepEnable.GetArray())[colNum] = 0;
    	(NumberOfTests.GetArray())[colNum] = 0;
    	(NumberOfFails.GetArray())[colNum] = 0;
    	GenericInt.GetArray()[colNum] = 0x7000;
    	GenericInt_1.GetArray()[colNum] = 64;
    	GenericInt_2.GetArray()[colNum] = 0;
    	GenericInt_3.GetArray()[colNum] = 0;
    	GenericInt_5.GetArray()[colNum] = 0;
    	GenericInt_6.GetArray()[colNum] = 0;
    	genericEnum.GetArray()[colNum] = 0;
		genericEnum1.GetArray()[colNum] = 0;
    	dlogModeEnum.GetArray()[colNum] = (dcv_DlogMode)((colNum & 0x0003) << 8);
    	IgnoreAllFails.GetArray()[colNum] = TRUE;
    	TimingFile.GetArray()[colNum] = "Bist200ns.tmg";
    	ExpectedFile.GetArray()[colNum] = "Bist.exp";
    	ExpectedFile1.GetArray()[colNum] = "Pat_Bist.exp";
    	LogMode.GetArray()[colNum] = dcv_BIST;
     	PpSpeedModeUT.GetArray()[colNum] = 1;
    	PreventMaint.GetArray()[colNum] = FALSE;
    	PinLevels.GetArray()[colNum] = 0;
    	PreExecMicroFlow.GetArray()[colNum] = 0;
    	PostExecMicroFlow.GetArray()[colNum] = 0;

    	if(colNum< 4)
    		GenericInt_4.GetArray()[colNum] = 1;
		else
    		GenericInt_4.GetArray()[colNum] = 2;
    	TestFunction.GetArray()[colNum] =  dcv_TGDrive;

        if(testSel == 0)
         {
        	TestExecMode.GetArray()[colNum] = dcv_Normal;
        	SequenceTableName.GetArray()[colNum] = "SVM_Bist";
        	PatternFile.GetArray()[colNum] = "Bist_SVM.pat";
         }
         else
         {
        	 if(colNum< 4)
        	 {
        		 SequenceTableName.GetArray()[colNum] = "DVM_Bist";
        		 TestExecMode.GetArray()[colNum] = dcv_HFM;
        		 PatternFile.GetArray()[colNum] = "Bist_DVM.pat";
        	 }

        	 else
        	 {
        		 SequenceTableName.GetArray()[colNum] = "SVM_Bist";
        		 TestExecMode.GetArray()[colNum] = dcv_Normal;
        		 PatternFile.GetArray()[colNum] = "Bist_SVM.pat";
        	 }
         }


    }
	bool tmpBool = false;
	if(DiagSupportAPI::GetCharParameter("DlogA", tmpBool)) TestEnabled.GetArray()[tDlogA]= tmpBool;
		else	TestEnabled.GetArray()[tDlogA]= false;
	tmpBool = false;
	if(DiagSupportAPI::GetCharParameter("DlogB", tmpBool)) TestEnabled.GetArray()[tDlogB]= tmpBool;
		else	TestEnabled.GetArray()[tDlogB]= false;
	tmpBool = false;
	if(DiagSupportAPI::GetCharParameter("DlogC", tmpBool)) TestEnabled.GetArray()[tDlogC]= tmpBool;
		else	TestEnabled.GetArray()[tDlogC]= false;
	tmpBool = false;
	if(DiagSupportAPI::GetCharParameter("DlogD", tmpBool)) TestEnabled.GetArray()[tDlogD]= tmpBool;
		else	TestEnabled.GetArray()[tDlogB]= false;
	tmpBool = false;
	if(DiagSupportAPI::GetCharParameter("HV_DlogA", tmpBool)) TestEnabled.GetArray()[tHV_DlogA]= tmpBool;
		else	TestEnabled.GetArray()[tHV_DlogA]= false;
	tmpBool = false;
	if(DiagSupportAPI::GetCharParameter("HV_DlogB", tmpBool)) TestEnabled.GetArray()[tHV_DlogB]= tmpBool;
		else	TestEnabled.GetArray()[tHV_DlogB]= false;
	tmpBool = false;
	if(DiagSupportAPI::GetCharParameter("HV_DlogC", tmpBool)) TestEnabled.GetArray()[tHV_DlogC]= tmpBool;
		else	TestEnabled.GetArray()[tHV_DlogC]= false;
	tmpBool = false;
	if(DiagSupportAPI::GetCharParameter("HV_DlogD", tmpBool)) TestEnabled.GetArray()[tHV_DlogD]= tmpBool;
		else	TestEnabled.GetArray()[tHV_DlogD]= false;



}

////////////////////////////////////////////////////////////////////////////////////////////
//                                                                                        //
//     Begin Test Method Execute                                                          //
//                                                                                        //
////////////////////////////////////////////////////////////////////////////////////////////

tm_rslt envDCV::Execute(void)
{
	envDCVDiagContext   ctx("envDCV", *this);               // Contains the Pass-in Parameters
  int&             column     = ctx.column;                     // Alias for Context column
  int&             Head       = ctx.Head;                       // Alias for Test Head
  tm_rslt*         testResult = ctx.TestResult;
  int*             noOfTests  = ctx.NumberOfTests;
  int*             noOfFails  = ctx.NumberOfFails;
  int              NumberOfColumns = TestEnabled.GetNumOfElements();
  //boolean          lastColFailed = FALSE;
  char             title[256];

  DiagOpVar        PmMode("ExtendedMode", EXPR_BOOLEAN, FALSE, __FILE__, __LINE__);
  DiagOpVar        simErrors(SimulateErrorsName, EXPR_BOOLEAN, FALSE, __FILE__, __LINE__);

  XS_VerifyPinGroup (PinsUT);

  TotalTests = 0;
  TotalFails = 0;

  for (column = 0; column < NumberOfColumns; column++)
    {
   DiagOpVar        PmMode("ExtendedMode", EXPR_BOOLEAN, FALSE, __FILE__, __LINE__);
   boolean          runPreventiveMaint = PmMode.Boolean();
      testResult[column] = NO_TEST;
      noOfTests[column] = noOfFails[column] = 0;
    }  //  for (column = 0; column < NumberOfColumns; column++)
  //EVt_global_result = NO_TEST;
  //ctx.testObjectName = taskName.c_str();
   sprintf(title, "digital_ck:%s", taskName.c_str()); ///(char*)ctx.testObjectName);
 // sprintf(title,"digital_ck:%s",(char*)ctx.testObjectName);
    
  // ***************************************************************************************
  // *   Tester Setup
  // ***************************************************************************************
    
  DiagCriteriaInt& Criteria = ctx.Criteria;
  Criteria.displayTestTitle(title);
    
  ResetPins(PinsUT);                                    // reset the pin's relays and modes

  //PinLevels[0] =  DiagLevels;
  PinML tmpPinMl = UTL_GetPinMLFromPgid(PinsUT);
  DIGITAL.SetVihVil(tmpPinMl, 4.0, -1.0);
  DIGITAL.SetVohVol(tmpPinMl, 1.0, 3.0);
  DIGITAL.SetIohIol(tmpPinMl, -10.0e-3, 10.0e-3, 2.0);
  DIGITAL.SetVchVcl(tmpPinMl, 5.0, -2.0);
   
  if (ctx.UseDataLogger) 
    displayBoards(Criteria);               // Current version crashes Tpa server

  ctx.SimulateErrors = simErrors.Boolean();
   
  // ***************************************************************************************
  // *   Loop through each Test column
  // ***************************************************************************************
    
  for (column = 0; column < NumberOfColumns; column++)
    {
      if (!ctx.TestEnabled[column] || tr_sp->reset_flag != EVs_RUN_MODE)
	continue;


      // *************************************************************************************
      // *   Verifiy Tester Baseline matches tests minimum baseline requirement
      // *************************************************************************************

      if ((ctx.BaseLineMin[column] != TR_NO_INT) && (ev_ts->TesterHWConfig.GetBaseline() < ctx.BaseLineMin[column]))
	continue;

      // *************************************************************************************
      // *   Verify Prevent Maintenant condition.
      // *************************************************************************************

      if ((ctx.PreventMaint[column]) && (!PmMode.Boolean()))
         continue;

      ctx.setColumnName();

      Criteria.displaySubTitle(BistLogTitleNames[column].c_str());//*ctx.columnName
      Criteria.setAddressPresent();
      resetRegistersMode();
      HVrelaysetup(ctx);
      unMask();
    
      ev_RunTime.ExecuteColumnSetup(column, ctx.PinLevels[column]);

      // *************************************************************************************
      // *   Call the function to Load and Run the dcv_TestFunction Object
      // *************************************************************************************
      
      StartTest(ctx);
      if (tr_sp->reset_flag != EVs_RUN_MODE)
	continue;

      testResult[column] = noOfTests[column] <= 0 ? NO_TEST : noOfFails[column] <= 0 ? PASS : FAIL;

      TotalTests += noOfTests[column];
      TotalFails += noOfFails[column];
    
      Criteria.displayFailPinList();
      //lastColFailed = noOfFails[column] != 0;       
    }  //  for (column = 0; column < NumberOfColumns; column++)

  // ***************************************************************************************
  // *   Cleanup and Test Results
  // ***************************************************************************************
  
  Criteria.displayTestSummary();
  
  //EVt_global_result = TotalTests <= 0 ? NO_TEST : TotalFails <= 0 ? PASS : FAIL;
  tm_rslt tResult = TotalTests <= 0 ? NO_TEST : TotalFails <= 0 ? PASS : FAIL;
  
  cleanupbeforeleavingTM();
   
  HVrelayreset(ctx);

  //EVt_TM_RETURN(EVt_global_result, EVt_result_colors);  //  Returns to Test Indicator Box in upper right corner
  return(tResult);
}  //  tm_rslt envDCV::Execute(void)

// Start SubTest here.
//   One can create an object from the heap or just call a function and return.
//   The subtest is responsible for incrementing its copy of NumberOfTests and NumberOfFails 
//   to return status information to the main loop above.

static void StartTest(envDCVDiagContext& ctx)
{

	DiagContext   ctx_one("envDCV", ctx.pinInfo.pinGroup);
	//fill ut ctx_one
	/************************************************/
	//ctx_one.column(ctx.column),
    //testMethodName(ctx.testMethodName),
	int column = ctx.column;
	ctx_one.TestObjectName = ctx.testObjectName ;
    //columnName(ctx.columnName),
	ctx_one.NumberOfTests = ctx.NumberOfTests[column];
	ctx_one.NumberOfFails = ctx.NumberOfFails[column];

//SPR 162529 - Removed, causes crash due to running out of available PGIDs.
//This copy is also unnecessary as the pinInfo member of DiagSContext class
//is initialized in its constructor.
//	ctx_one.pinInfo = ctx.pinInfo;

	ctx_one.Criteria = ctx.Criteria;
	ctx_one.TestFunction = ctx.TestFunction[column];
	//ctx_one.LBStatus = ctx.LBStatus;

	ctx_one.UseDataLogger       = ctx.UseDataLogger;

	ctx_one.BaseLineMin         = ctx.BaseLineMin[column];

	ctx_one.GenericInt          = ctx.GenericInt[column];
	ctx_one.GenericInt_1        = ctx.GenericInt_1[column];
	ctx_one.GenericInt_2        = ctx.GenericInt_2[column];
	ctx_one.GenericInt_3        = ctx.GenericInt_3[column];
	ctx_one.GenericInt_4        = ctx.GenericInt_4[column];
	ctx_one.GenericInt_5        = ctx.GenericInt_5[column];
	ctx_one.GenericInt_6        = ctx.GenericInt_6[column];

	ctx_one.GenericFloat		= ctx.GenericFloat[column];

	ctx_one.SequenceTableName  	= ctx.SequenceTableName[column];
	ctx_one.SequenceTableName1  = ctx.SequenceTableName1[column];
	ctx_one.SequenceTableName2  = ctx.SequenceTableName2[column];
	ctx_one.SequenceTableName3  = ctx.SequenceTableName3[column];
	ctx_one.SequenceTableName4  = ctx.SequenceTableName4[column];

	ctx_one.UseAllPinWrite      = ctx.UseAllPinWrite[column];
	ctx_one.dlogModeEnum        = ctx.dlogModeEnum[column];
	ctx_one.clkselEnum          = ctx.clkselEnum[column];
	ctx_one.genericEnum         = ctx.genericEnum[column];
	ctx_one.genericEnum1        = ctx.genericEnum1[column];
	ctx_one.compareModeEnum     = ctx.compareModeEnum[column];
	ctx_one.driveModeEnum       = ctx.driveModeEnum[column];
	ctx_one.ssyncEnableEnum     = ctx.ssyncEnableEnum[column];
	ctx_one.ssyncSelectEnum     = ctx.ssyncSelectEnum[column];
	ctx_one.IgnoreAllFails      = ctx.IgnoreAllFails[column];
	ctx_one.TestExecMode        = ctx.TestExecMode[column];

	ctx_one.PreExecMicroFlow    = ctx.PreExecMicroFlow;

	ctx_one.PatternFile 		= ctx.PatternFile [column];
	ctx_one.PatternFile1 		= ctx.PatternFile1 [column];
	ctx_one.PatternFile2 		= ctx.PatternFile2 [column];
	ctx_one.PatternFile3 		= ctx.PatternFile3 [column];
	ctx_one.PatternFile4 		= ctx.PatternFile4 [column];

	ctx_one.TimingFile 			= ctx.TimingFile [column];
	ctx_one.TimingFile1 		= ctx.TimingFile1 [column];
	ctx_one.TimingFile2 		= ctx.TimingFile2 [column];
	ctx_one.TimingFile3 		= ctx.TimingFile3 [column];
	ctx_one.TimingFile4 		= ctx.TimingFile4 [column];

	ctx_one.PostExecMicroFlow   = ctx.PostExecMicroFlow;

	ctx_one.ExpectedFile  		= ctx.ExpectedFile[column];
	ctx_one.ExpectedFile1   	= ctx.ExpectedFile1[column];
	ctx_one.ExpectedFile2  		= ctx.ExpectedFile2[column];
	ctx_one.ExpectedFile3   	= ctx.ExpectedFile3[column];
	ctx_one.ExpectedFile4  		= ctx.ExpectedFile4[column];


	ctx_one.ExpectedCount       = ctx.ExpectedCount[column] >= TR_NO_INT ? 0x0 : ctx.ExpectedCount[column];
	ctx_one.ExpectedCount_B     = ctx.ExpectedCount_B[column] >= TR_NO_INT ? 0x0 : ctx.ExpectedCount_B[column];

	//ctx_one.LogMode             = ctx.LogMode[column];

	ctx_one.PeriodStepEnable    = ctx.PeriodStepEnable[column];
	ctx_one.PeriodStart         = ctx.PeriodStart[column] >= TR_NO_INT ? 0x0 : ctx.PeriodStart[column];
	ctx_one.PeriodStop          = ctx.PeriodStop[column] >= TR_NO_INT ? 0x0 : ctx.PeriodStop[column];
	ctx_one.PeriodStep          = ctx.PeriodStep[column] >= TR_NO_INT ? 0x0 : ctx.PeriodStep[column];

	ctx_one.SeqMatchCode        = ctx.SeqMatchCode[column];
	ctx_one.SeqMatchMask        = ctx.SeqMatchMask[column];
	ctx_one.NoMarkerCal         = ctx.NoMarkerCal[column];

	ctx_one.FailCount           = ctx.FailCount[column] >= TR_NO_INT ? 0x0 : ctx.FailCount[column];

	ctx_one.BdType              = ctx.BdType[column];
	ctx_one.BdDashMin           = ctx.BdDashMin[column];
	ctx_one.BdRevMin            = ctx.BdRevMin[column];
	ctx_one.BdSerMin            = ctx.BdSerMin[column];

	ctx_one.PpTestModeUT        = ctx.PpTestModeUT;
	ctx_one.PpSpeedModeUT       = ctx.PpSpeedModeUT[column];

	ctx_one.SimulateMode        = !diagUseHW();                         // true when simulating hardware.
	ctx_one.SimulateErrors      = ctx.SimulateErrors;
	ctx_one.Head                = ctx.Head;

	/************************************************/


   dcv_TestFunction test = ctx.TestFunction[ctx.column];

   switch (test)
   {
      case dcv_TGStrobe:
      case dcv_TGDrive:
           runnormalExecution(ctx_one);
      return;
      case dcv_APGMicro:
          // runApgDiag(ctx_one);
      return;
      
      default:
      ctx.Criteria.printf("Error: Object not found\n");
      return;
   }  //  switch (test)
}  //  static void StartTest(envDCVDiagContext& ctx)

static void HVrelaysetup(envDCVDiagContext& ctx)
{  
   int pin, i;
   for (i = 0; i < ctx.pinInfo.noHVEntries; i++)
   {
      pin = ctx.pinInfo.availHVPins[i];
      tr_write_int(PERLY, ~pin, 0x3300, 0);
   }
}

static void HVrelayreset(envDCVDiagContext& ctx)
{
   int pin, i;
   for (i = 0; i < ctx.pinInfo.noHVEntries; i++)
   {
      pin = ctx.pinInfo.availHVPins[i];
      tr_write_int(PERLY, ~pin, 0x2200, 0);
   }
}

inline boolean envDCV::ParamCheck(void) {return ev_True;}
const  char*   envDCV::CompileDate ()   {return __DATE__ " " __TIME__;}

#include "envDCV.mid"
//------------------------------------------------------------------------------
void envDCV::init_local_member_data( void )
{
// This is to be implemented for local member data.
} // envDCV::init_local_member_data */

//------------------------------------------------------------------------------
void envDCV::free_local_member_data( void )
{
// This is to be implemented for local member data.
} // envDCV::free_local_member_data */

//------------------------------------------------------------------------------
