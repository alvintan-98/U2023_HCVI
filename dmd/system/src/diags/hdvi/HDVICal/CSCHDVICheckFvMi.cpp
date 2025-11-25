//////////////////////////////////////////////////////////////////////////////
//
// File: taskXXX.cpp
//
// Copy this file with another name (by replacing XXX with short task name)
// to add a new task to task (.so) library.
// Replace also all "XXX" below in this file.
// Do the same tith taskXXX.h.
// Change sample implenetation of RegisterTask() and RunTask() functions
// according to new task needs.
// Add this file to appropriate task library makefile.
// Do not forget to add AddTask(new taskYouTask); call to OnLoadLibrary()
// function in initYourLibrary.cpp file.
//
//////////////////////////////////////////////////////////////////////////////

#ifdef WIN32
#include <windows.h>
#define  strcasecmp  stricmp
#else
#include <unistd.h>
#endif

#include <string>
#include "CSCHDVIDiags.h"
#include "PhxUtils.h"

using namespace std;

void CheckFvMi_Diagnostics::registerTask()
{
    // Register the task in Diag.Controller's task repository
    // Parameters used:
    // 1) "XXX" is the human readable task name (replace it with a proper name)
    // 2) the task type, either keTSKTYPE_CALIBRATION, keTSKTYPE_DIAGNOSTICS or keTSKTYPE_VERIFICATION.
    //    Do not use other values for 1st version.
    // 3) "11111" stands for task serial number
    // 4) "012" stands for task revision number
    // 5) The last parameter is a short description of the task
    Register(
	"Check V force I measure",
	keTSKTYPE_DIAGNOSTICS,
	"00000",
	"000",
	"Verify FVMI of each VI");

    // Declare target instrument type
    DeclareTargetType(csc::keInstrumentType_HDVI);
}

////////////////////////////////////////////////////////////////////////////////
// The main requirements and recommendations of task run implementation:
// 
//  1. Task must start and finish in test() function
//
//  2. The following information is ready to ask from Diag.Controller:
//
//      bool GetTargetLocation(int* piSlot);
//
//	    bool GetStringParameter(const char* szParameterName, std::string& str);
//	    bool GetIntParameter(const char* szParameterName, int* piPtr);
//	    bool GetFloatParameter(const char* szParameterName, double* pfPtr);
//                      return FALSE if parameter not found.
//
//  3.  Use LogMessage() and Trace() to inform the user about what you need
//      usage:
//
//          LogMessage(const char* szMessage, int logLevel, int flag = 0);
//      , where "logLevel" is one of the keDCLOG_PASS, keDCLOG_FAIL or keDCLOG_ALL
//      and "flag" is 0 or (|)-ed combination of keLF_AddTimeStump and keLF_AddNewLine
//
//          Trace(const char* szText, int traceLevel);
//      , where "logLevel" is the combination of keDCTRACE_VERBOSE, 
//      keDCTRACE_EXPANDED, keDCTRACE_MODERATE or keDCTRACE_TERSE.
//      You may use keDCTRACE_ALL for combinations of all.
//
//  4.  You have to return from test() with one of the following values:
//          keTR_PASSED  - if whole task has passed;
//          keTR_FAILED  - if whole task has failed;
//          keTR_ABORTED - if the task has been interrupted;
//
//  5.  After EACH measurement (Important!) you have to call:
//
//          int ReportMsrmntResult(int result);
//
//      and pass the measurement result (keTR_PASSED or keTR_FAILED) to DiagController.
//      Check return value. If it is:
//          keCMD_REPEAT_MEASUREMENT - keep making that measurement until return value is changed.
//          keCMD_STOP  -  put the hardware in safe state and return with keTR_ABORTED;
//          keCMD_CONTINUE - proceed with next measurement;
//
//      (Andranik - may be we don't need this paragraph here?)
//      ReportMsrmntResult() is used by DiagController to provide the following features:
//          - pause/continue
//          - pause on PASS, FAIL or both
//          - repeating the measurement in case of pause on Pass/Fail
//          - loop on PASS, FAIL or both
//          - terminating the task by User
//          - terminating the task after specified number of Fails
//
//  6.  Task has to call ReportMsrmntResult frequently enough.
//      If, anyway, for some reason, this is inconvenient then call:
//
//          int CheckState();
//
//      Check return values and react on:
//          keCMD_STOP  -  put the hardware in safe state and return with keTR_ABORTED;
//          keCMD_CONTINUE - continue your job;
//
//  7.  If you need to ask the User for commit then call:
//
//          int AskCommit(const char* szMessage);
//
//      The szMessage you provide would be shown to the User when asked for response.
//      Check return value against:
//          keCommit_NOTCOMMIT      - not commit
//          keCommit_COMMIT         - commit
//          keCommit_COMMIT_ON_PASS - commit only if passed
//          keCommit_CANCEL - put the hardware in safe state and return with keTR_ABORTED;
//
//
//
//  Below is a demo/debug example of test() function which you are not
//  obliged to follow.
//
//*****************************************************************************************
//Testsequence
//1. Fill first 72 positions of group memory with 1 VI/Group
//2. Set Every VI on Site 2
//3. Enable Site 2
//4. Verify when group is selected the correct VI is enabled
//5. Enable Site 3
//6. Verify when group is select no VI is selected 
//7. Enable AnySite
//8. Verify when group is selected the correct VI is enabled
//9. Fill group 8190 with all even VI's and 8191 with all odd VI's
//10. Select group 8190 and verify if the even channels are selected
//11. Select group 8191 and verify if the odd channels are selected
//12. Set Every VI to Site 254
//13. Enable Site 254
//14. Select group 8190 and verify if the even channels are selected
//15. Select group 8191 and verify if the odd channels are selected
//*****************************************************************************************
bool CheckFvMi_Diagnostics::test()
{


	// Check for each channel the FV and MI in combination.
	// this checker connects each channel to the on board resistor load and verifies for each range if the values are within accuracy.
	// the checker can be used as a stand alone checker or in cooperation with one of the external calibration instruments
	// (agilent or hp meter)
	// there are two checker options: 
	// a. Quick loop -> used to do a quick verification on a minimum number of check points.
	// b. Perfomance loop -> used to do a performance verification with 11 measurement points.
	
   return result; 
}

void VfImVerification::registerTask()
{
    Register(
	"Dummy Verification",
	keTSKTYPE_VERIFICATION,
	"11111",
	"012",
	"Dummy Task for Verification");
    DeclareTargetType(csc::keInstrumentType_HDVI);
}

bool VfImVerification::test()
{
   char buf[500];
   bool UseAgilent=false;
   int iChannel;
   vector<double> iranges;
   vector<double> vranges;
   int iIRangeCounter;

   Trace(GetName(), keDCTRACE_TERSE);
   Trace("\nStarting the test:\n", keDCTRACE_ALL);

   // Get Slot of the board being tested
   int iSlot;
   if(!GetTargetLocation(&iSlot))
   {
       // React on missing slot information (theoretically, this cannot happen)
       Trace("No slot information provided.\n", keDCTRACE_ALL);
       return keTR_ABORTED;
   }

   // Get parameters (examples)
   string str;
   int intParam;
   double floatParam;
   if(!GetStringParameter("My parameter 1", str)
       || !GetIntParameter("Parameter 2", &intParam)
       || !GetFloatParameter("Parameter 3", &floatParam))
   {
       // react on missing parameters here
   }

   // This is an example of log message with timestamp
   // AND newline added at the end.
   // NOTE: Usage of trailing '\n' is more preferable, than using 
   // keLF_AddNewLine flag.
   // LogMessage("An example of log message with timestump and newline",
   //             keDCLOG_ALL, keLF_AddTimeStamp | keLF_AddNewLine);

   LogMessage("Do VFIM verification on all ranges", keDCLOG_ALL, keLF_AddTimeStamp | keLF_AddNewLine);

   // init calibration meter
	 // SPR 148885 -- DMM Software Project -- 
	 // The CSC34401AMeter class is now a wrapper around the Unison DMM generic
	 // driver.  Diags can call InventoryUnitPresent() to find out what type of
	 // meter is actually present on the system.
   m_meter = new CSC34401AMeter();  // initialize cal-meter    	
	 if (! SYS.InventoryUnitPresent("hp3458a_sys"))
   {
        LogMessage("No Agilent 3458A DMM Available", keDCLOG_ALL, keLF_AddTimeStamp | keLF_AddNewLine);   
        UseAgilent=false;
   }
   else
   	UseAgilent=true;


   // reset whole hdvi board
   for (currentChannel = firstChannel(); currentChannel< lastChannel(); currentChannel++)
   {
       setChannel(firstChannel());	// select 1st available channel
       // reset channel
       inst()->reset(sig(),RESET_SETTINGS);
       inst()->reset(sig(),RESET_CONNECTIONS);
   }   
   
   for(iChannel = firstChannel(); iChannel <= lastChannel();iChannel++)
   {
	// first initialize the calibration dataset.
	if(UseAgilent)
	{
		
	inst()->getAvailableIRanges(iranges);
	for ( iIRangeCounter = 0 ; iIRangeCounter < iranges.size() ; iIRangeCounter++)
	    {
	        VerifyVFMI(iChannel,3.6,irange.At(iIRangeCounter),iRangeCounter);
		VerifyVFMI(iChannel,7.0,irange.At(iIRangeCounter),iRangeCounter);
	    }
	}
    }

    if((m_meter !=0)
    {
    	// remove connection with meter
    	delete m_meter;
    	m_meter=0;
    }


   // below the stuff of the dummy checker. Will be removed in future.

   // Start making 100 measurements
   for (int i = 0; i < 100; i++) 
   {
       // Suppose we are making measurement
       sprintf(buf, "Making measurement %d\n", i+1);
       Trace(buf, keDCTRACE_ALL);

       int msrResult;
       // Simulate some measurement results
       // (each 20-th failed)
       if (i%20 != 0)
       {
          msrResult = keDCLOG_FAIL;
          strcpy(buf, "*FAIL*\n");
       }
       else 
       {
          msrResult = keDCLOG_PASS;
          strcpy(buf, " PASS \n");
       }
       // we used keDCLOG_FAIL and keDCLOG_PASS just as a simple
       // way to indicate the result. Just to use ready values.

       // --- BJW, 2005-03-07
       // Changed DCLOG_ALL to a variable
       LogMessage(buf, msrResult);


       //~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
	   // TODO: Suppose we made our measurement here
	   //~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

       // Report measurement result to Diag Controller Server.
       // In case of "Pause on Pass(Fail)" DC Server would return from that 
       // function only after the User pressed "Continue" or "Abort" button 
       // (return values in that case would be keCMD_CONTINUE or keCMD_STOP.)
       // In case of "Loop on Pass(Fail)" (which is processed in DC server) or
       // if the User chooses "Repeat" in "Pause on Pass(Fail)" case the return 
       // value would be keCMD_REPEAT_MEASUREMENT.
       int ret = ReportMsrmntResult((msrResult == keDCLOG_PASS)? keTR_PASSED : keTR_FAILED);
       if (ret == keCMD_REPEAT_MEASUREMENT)
       {
           // Repeat last measurement ("Repeat" on "Pause on pass/fail"
           // or "Loop on pass/fail")
           i--;
           Trace("Repeating the measurement\n", keDCTRACE_TERSE);

           continue;
       }
       else if (ret == keCMD_STOP || ret == keCMD_MAX_FAIL)
       {
           str = GetName();
           str += " Interrupted by User\n";
           Trace( str.c_str(), keDCTRACE_ALL);

           // TODO: Put the tester in a safe state and...
           return keTR_ABORTED;
       }
   }

    // If you need to ask for a commitment do it as in the following example
    //======================================================================

    Trace("Requesting commit...\n", keDCTRACE_ALL);
    // A dialog would be shown to the User. The function returns after 
    // the User closes dialog by pressing "Commit", "Not commit",
    // "Commit on pass" or "Stop task" buton.
    // The result is saved in 'commit' variable.
    // This feature is typically used in a calibration task.
    int commit = AskCommit("Place here the commit text which would appear in GUI dialog to the User");

    switch (commit)
    {
        case keCommit_NOTCOMMIT:    
                LogMessage("Commit rejected\n", keDCLOG_ALL);
                break;
        case keCommit_COMMIT:
                LogMessage("Commit confirmed\n", keDCLOG_ALL);
                break;
        case keCommit_COMMIT_ON_PASS:
                LogMessage("Commit confirmed only if passed\n", keDCLOG_ALL);
                break;
        case keCommit_CANCEL:
                str = GetName();
                str += " Interrupted by User\n";
                Trace( str.c_str(), keDCTRACE_ALL);

                // TODO: Put the tester in a safe state and...
                return keTR_ABORTED;
        default:
                // Theoretically impossible:
            LogMessage("Unknown commit command received\n", keDCLOG_ALL);
    }


   // All measurements have been done
   // Decide what to return Pass or Fail and...

   return keTR_FAILED; // or keTR_PASSED
}

bool VfImVerification::VerifyVFMI(int iChannel,double FvRange, double MiRange, int iMiRangeCounter)
{

    int iMeasPoint,iMaxPoints, iResistorBankSize, iUsedBankResistor;    
    double dblForceStep,dblForceValue,dblMeasureValue,dblRefValue;
    double dblAccuracy, dblFvExpected, dblMiExpected;
    double dblResistorValue;
    double dblAvgCount = 10; // -> 2^10 = 1024 measurements
    double dblResistorBankValues[] = {62e3.0, 7.5e3, 1.0e3, 120.0, 6.8, 3.9, 3.9, 3.9, 3.9 };
    int iResistorBankCode[] = {0x100, 0x200, 0x400, 0x800, 0x1000, 0x2000, 0x6000, 0x1E000, 0x1FE000};
    int iMiRanges[] = {0, 1, 2, 3, 4, 5};	// without ganged ranges..
    bool NoCurrentCheck = false;
    char szBuf[MaxLen];

    // init checker.
    iResistorBankSize = 9;
    iMaxPoints = 11;    
    dblForceStep = (FvRange*2.0)/iMaxPoints;
    
    // todo-> replace the current default values of the resistor bank with values which are generated during calibration.
    
    // select the right resistor in combination with the selected Mi and Fv Range.
    iUsedBankResistor=0;
    while(iUsedBankResistor<iResistorBankSize)
    {
      if(FvRange > (MiRange * dblResistorBankValues[iUsedBankResistor]))
	break;
    }
	
    if(iUsedBankResistor>=iResistorBankSize)
      // no resistor combination possible 
	NoCurrentCheck = true;    	
		
    // configure agilent meter for measuring voltages.
    m_meter.confVoltRng(A3458A_defaultVolt, 1);    // configure as voltage -> line now only available for reference purpose.    
    
    // select and configure hdvi channel
    setChannel(iChannel);	// select 1st available channel   
    // reset this channel
    inst()->reset(sig(),RESET_SETTINGS);
    inst()->reset(sig(),RESET_CONNECTIONS);
    PhxUtils::DmdBus_waitMilliSecDly(slot(), 50);
    
    // connect calbus to hdvi -> niek is creating a function for this one.
    WRITE( REG_CAL_BUS, 0x5);    // close K1J and K3J

    if(NoCurrentCheck==false)
	WRITE( REG_CAL_LOCAL, iResistorBankCode[iUsedBankResistor] + 0x3);	// close K1CA and K2Ca and select local measurement resistor
    else
        WRITE( REG_CAL_LOCAL,0x3);	// close K1CA and K2Ca, without closing a resistor.    
    
    // set ADC to calbus -> only done when we want to use the checker without calibration meter.
    // and then only when we want to take a measurement.
    // WRITE(REG_TEST_COMMAND,0x10);   
    
    // set channel to vis mode    
    inst()->setGroupMode(sig(),HDVI_VIS);
    // set to VFVM mode, 
    inst()->setForceMode(sig(),VFIM);
    
    // set Measure Current range.
    inst()->setILimitHi(sig(),MiRange,MiRange);
    inst()->setILimitLo(sig(),MiRange,-MiRange);
    
    for(iMeasPoint=0;iMeasPoint<=iMaxPoints;iMeasPoint++)
    {
    	
    	dblForceValue = (dblForceStep*iMeasPoint)-FvRange;
    	// force meter to the right connection
    	inst()->setVForce(sig(),FvRange,dblForceValue);
    	
    	inst()->turnOn();
    	PhxUtils::DmdBus_waitMilliSecDly(slot(), 10);
    	m_meter->readmeter(dblRefValue);    	
    	// read current into dblMeasureValue
    	inst()->doIM(sig(),dblAvgCount,MiRange,dblMeasureValue);
    	
    	// gate off 
    	inst()->turnOff();
    	    	    	
    	// temporary testnumber definition:
    	// F = Force(1) or Measure(2)
    	// T = Voltage(1) or Current(2)
    	// FF = function: 00 -> paramtetric, 01 and higher: clamps and so on.
    	// RR = Range(0...5)
    	// XX = Measure point (0....11):
    	// combined: FTFFRRXX
    	// ex: FV= 11000000
    	//     MV= 21000000
    	//     FI= 12000000
    	//     MI= 22000000
    	// example of logging into screen
    	
    	//sprintf(szBuf,"Slot, Channel, Testnumber, Measured, Lo_limit, Expected, Hi_limit, Remarks");
    	
    	// a.  compare dblForceValue with dblRefValue -> is FV within accuracy?
    	iTestNumber = 11000000 + ((int)(FvRange*10))*100 + iMeasPoint;
    	dblAccuracy = FvRange * 1e-3;	// 1000 ppm    	
    	
    	sprintf(szBuf,"%d, %d, %d, %g, %g, %g, %g, FV VR%g",
    		slot(),iChannel,iTestNumber,dblRefValue,
    		dblFvExpected-dblAccuracy,dblFvExpected,dblFvExpected+dblAccuracy,FvRange);
    	LogMessage(szBuf,keDCLOG_ALL, keLF_AddTimeStamp | keLF_AddNewLine);
    	// b.  compare (dblMeasureValue*dblResistorBankValues[iUsedBankResistor]) with dblRefValue -> is MI within accuracy?
    	
    	if(!NoCurrentCheck)
    	{    		
	    	iTestNumber = 22000000 + (iMiRangeCounter*100) + iMeasPoint;
	    	
	    	dblMiExpected = (dblFvExpected/dblResistorBankValues[iUsedBankResistor]);
	    	dblAccuracy = MiRange*2.5e-3 + fabs(dblMiExpected)*2.5e-3;		    	
	    	
	    	sprintf(szBuf,"%d, %d, %d, %g, %g, %g, %g, MI IR%d",
	    		slot(),iChannel,iTestNumber,dblRefValue,
	    		dblMiExpected-dblAccuracy,dblMiExpected,dblMiExpected+dblAccuracy,iMiRangeCounter);
	    	LogMessage(szBuf,keDCLOG_ALL, keLF_AddTimeStamp | keLF_AddNewLine);
	}
    	
    	// next point.    	
    }
    
    // connect calbus to hdvi -> niek is creating a function for this one.
    WRITE( REG_CAL_BUS, 0x0);    // open K1J, K2J and K3J
    WRITE( REG_CAL_LOCAL,0x0);	// open K1CA and K2Ca and resistor connectio
    // reset this channel
    inst()->reset(sig(),RESET_SETTINGS);
    inst()->reset(sig(),RESET_CONNECTIONS);
    
    return bPassFail;
}
