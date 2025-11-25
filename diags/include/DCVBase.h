// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Date: May 10, 2010
// File: DCVBase.h
// Description: Base class for DCV tasks
//

#ifndef   INCLUDED_DCVBASE_H
#define   INCLUDED_DCVBASE_H

#include <Pgid.hxx>                 // for ::utl_IPinML
#include <UDSTask.h>                // for UDS::UDSTask
#include "UnisonDlog.h"
#include "dev/UTLResourceManager.h" // /vobs/idriver/include/dev  impl in idrivers/common

const signed int MAX_PHX_SLOTS 			= 64;  //TEMPORARY!!!!! Needs to be defined elsewhere!
const int  FIRST_THCTL_SLOT			= 30;
const int  SECOND_THCTL_SLOT		= 62;
const int  MAX_BUCKET				= 2;
const int  MAX_SLOT_PER_BUCKET		= 20;
const int  IMA_BASE_SLOT[MAX_BUCKET]= { 0, 32};

extern int gDCVTraceIndent; // gets incremented by the DCV_TRACE_BEGIN macro and gets deincremented by DCV_TRACE_END macro

class TaskIncompleteException: public std::exception
{
public:
	char whatdoing[4097];
	char lineNumStr[129];
	TaskIncompleteException(const char* doing, const char* fileName=NULL, const int lineNum=0) throw()
	{
		strncpy( whatdoing, "TaskIncompleteExecption Thrown: ", 128 );
        strncat( whatdoing, doing, 1024 );
        if( fileName!=NULL )
        {
            strncat( whatdoing, " In File ", 128 );
            strncat( whatdoing, fileName, 1024 );
            if( lineNum>0)
            {
                sprintf( lineNumStr,"%i",lineNum);
                strncat( whatdoing, " At Line Num ", 128 );
                strncat( whatdoing, lineNumStr, 128 );
            }
        }

	}
	virtual const char* what() const throw()
	{
		return whatdoing;
	}
};

class DCVBase : public UDS::UDSTask
{
  private:
   bool slotsToTest[MAX_PHX_SLOTS];
   bool imaToTest[MAX_BUCKET];
   static bool legacySetupDone;

public:

	//----------------------------
	// constructor and destructor
	//----------------------------
	DCVBase();
	~DCVBase();

	// Needed by the Datalogger to convert UDS::DlogLevel to DCV::DlogLevel
	static DCV::DlogLevel PubGetDlogLevel();    // Datalog on/off/failsOnly

	// Needed by the Datalogger to convert StringS to const std::string
	static const std::string &PubGetSTDFName();
	static const std::string PubGetTaskName();

	//------------------------------------------------------------------------------------------
	// The following methods provide functionality that is not provided in UTL or UDS
	//------------------------------------------------------------------------------------------

	// Method: GetPinMFromIPinMLIter
	// Description: Gets the PinM for the current value of an internal PinML iterator
	// Example of use:
	//     // Get all pins that match the Hardware Type Attribute in Task Description
	//     const utl_IPinML taskConfiguredIPinML = GetTaskConfiguredPins();
	//     // Iterate through the internal pin list and get a PinM from the internal PinML iterator
	//     for ( utl_IPinMLIter taskConfiguredIPinsIter = taskConfiguredIPinML.Begin();
	//           !taskConfiguredIPinsIter.End();
	//           taskConfiguredIPinsIter++ )
	//     {
	//        PinM pinm;
	//        GetPinMFromIPinMLIter( taskConfiguredIPinsIter, pinm );
	//        std::cout << pinm.GetName() << ", ";
	//     }
	//std::cout << endl;
	static void GetPinMFromIPinMLIter( utl_IPinMLIter& iter, UTL::PinM& pinm );

	int GetChanFromPinM(  const UTL::PinM  &pinm ); // Returns the channel number for pinm passed in

	void GetPinMLFromIPinML( const utl_IPinML& ipinml, UTL::PinML& pinml ); // Returns pinml that corresponds to ipinml passed in


   //SetSlotsToTest - loops through testPins and stuffs the slotsToTest array
   //This will be used by the common resource tests, i.e. board temperature,
   //board ID EEPROM, etc.
   void SetSlotsToTest(utl_IPinML testPins);

   bool TestSlot(int slotNum);
   // Convert an "internal" pinlist to a user pinlist.  Generic drivers only
   // speak in PinML so we need to convert our pins.
   UTL::PinML convertIPinML_to_PinML(utl_IPinML Ipins);

   void    LegacySetupDone(bool setupDone) { legacySetupDone = setupDone; }
   bool    LegacySetupDone() { return legacySetupDone; }

	DCV::GenericDlog *m_dlog;
private:
	DCV::GenericDlog gen_dlog;               // Private: use m_dlog->DLog()

protected:
    DCV::UnisonDlog* pDatalogger;            // Generic datalogger: new'd in the constructor and deleted in the destructor
    static bool EnableWritePlotFiles;       // True writes the plot files whether plots are turned on or not for PlotFloatS2DArray()
	//-------------------------------------------------------------
	// The following Properties are available to all derived tasks
	//-------------------------------------------------------------

	// Property: DCVTrace
	// Description: To be used by Tasks to provide Debug Trace information when set to "true".
	//              The intent is that, when set to "true", it will output the names of all methods that are entered.
	//              More information can also be provided depending upon the method.
	// Notes: 1) By default it is set to "false".
	//        2) May be set to "true", to enable Debug Trace in all tasks, by setting environment variable "LTXC_DIAG_TRACE_DCV" to anything. Takes affect in the constructor.
	//           csh: use "setenv LTXC_DIAG_TRACE_DCV"
	//                and "unsetenv LTXC_DIAG_TRACE_DCV",
	//           ksh: use "set LTXC_DIAG_TRACE_DCV" or
	//                 or "typeset -x LTXC_DIAG_TRACE_DCV"
	//                and "unset LTXC_DIAG_TRACE_DCV"
	//        3) May be set to "true" any place in the task code and returned to false any place in the task code.

	// Example 1 ( Adding Trace information to each task method):
	//   void RF32DevDemonstration::TaskCleanup(bool is_reset) // Cleanup hardware setup
	//   {
	//      if( DCVTrace )
	//      {
	//         cout << endl << "Executing -> " << GetInternalName() << "::TaskCleanup()" << endl;
	//         cout << endl << "\tis_reset = " << is_reset << endl;
	//       }
	//    ....
	//    }
	// Example 2 ( Debugging )
	//   void RF32DevDemonstration::DCVTaskExecute()
	//   {
	//      DCVTrace = true; // added and set "true" to obtain Debug Trace info from this point on.
	//
	//      if( DCVTrace ) cout << endl << "Executing: " << GetInternalName() << "::DCVTaskExecute()" << endl;
	//
	//      DemonstrateTaskExecute(); // there could be Debug Trace information enabled by DCVTrace in this method too.
	//
	//      if( DCVTrace ) DumpAllDemonstrationInfo();
	//
	//      DCVTrace = false; // set to "false" so that subsequent tasks do not provide the Debug Trace information.
	//   }
    // Example 3 ( Used in the DCV_TRACE_XXX macros )
    //    See macros below
	static bool  DCVTrace;	// Intended to be used by Tasks to provide Debug Trace information.

#define DCV_TRACE_BEGIN(taskMethodNameString) if(DCVTrace){ gDCVTraceIndent++; cout<<"    "; for(int DCV_I=0;DCV_I<gDCVTraceIndent;DCV_I++){cout<<"  ";} cout << GetInternalName() << " " << taskMethodNameString << " " << pthread_self() << " <Begin>" << endl; }
// usage in task:  DCV_TRACE_BEGIN("TaskMethodName") note: indent level increases by 1.

#define DCV_TRACE_END(taskMethodNameString) if(DCVTrace){ cout<<"    "; for(int DCV_I=0;DCV_I<gDCVTraceIndent;DCV_I++){cout<<"  ";} cout << GetInternalName() << " " << taskMethodNameString << " <End  >" << endl; gDCVTraceIndent--;}
// usage in task: DCV_TRACE_END("TaskMethodName")  note: indent level decreases by 1.

#define DCV_TRACE_VAR(varName, varVal) if(DCVTrace){ cout<<"    "; for(int DCV_I=0;DCV_I<gDCVTraceIndent;DCV_I++){cout<<"  ";} cout << "  " << varName << "=" << varVal << endl; }
// usage in task: DCVTRACE_VAR(VariableName) note: indent level does not change.

#define DCV_TRACE_STR(strString) if(DCVTrace){ cout<<"    "; for(int DCV_I=0;DCV_I<gDCVTraceIndent;DCV_I++){cout<<"  ";} cout << "  " << strString << endl; }
// usage in task: DCV_TRACE_STR("Milestone Marker String") note: indent level does not change.

#define DCV_TRACE_BEGIN_STATIC(staticMethodNameString) if(DCVTrace){ gDCVTraceIndent++; cout<<"    "; for(int DCV_I=0;DCV_I<gDCVTraceIndent;DCV_I++){cout<<"  ";}cout << staticMethodNameString << " <Begin> static" << endl; }
// usage in static method:  DCV_TRACE_BEGIN_STATIC("staticMethodName") note: no indent.

#define DCV_TRACE_END_STATIC(staticMethodNameString) if(DCVTrace){ cout<<"    "; for(int DCV_I=0;DCV_I<gDCVTraceIndent;DCV_I++){cout<<"  ";} cout << staticMethodNameString << " <End  > static" << endl; gDCVTraceIndent--; }
// usage in static method:  DCV_TRACE_END_STATIC("staticMethodName") note: indent level decreases by 1.

#define DCV_TRACE_VAR_STATIC(varName, varVal) if(DCVTrace){ cout<<"    "; for(int DCV_I=0;DCV_I<gDCVTraceIndent;DCV_I++){cout<<"  ";} cout << "  " << varName << "=" << varVal << endl; }
// usage in static method: DCVTRACE_VAR_STATIC(VariableName) note: indent level does not change.

#define DCV_TRACE_STR_STATIC(strString) if(DCVTrace){ cout<<"    "; for(int DCV_I=0;DCV_I<gDCVTraceIndent;DCV_I++){cout<<"  ";} cout << "  " << strString << endl; }
// usage in static method: DCV_TRACE_STR_STATIC("Milestone Marker String") note: indent level does not change.

	// Property: CalPass
	// Description: To keep track of the Calibration Status for a Diag Group of Tasks.
	// Notes: 1) By default it is set to "false".
	//        2) Will be set to true in the Setup Task of a Diag Group.
	//        2) Will be AND'd with TaskPassed in DCVBase::TaskExecute after the task's DCVTaskExecute.
	//        3) Will be checked in the Cleanup Task of the Diag Group to determine whether Calibration Data will be saved to the CalFile.
	static bool       CalPass; // Intended to keep track of the Calibration Status for a Diag Group of Tasks. 

  // method that determines if the sequencer is SMCPlus
  UTL::BoolS     IsSequencerSMCPlus();

  //---------------------------------------------------------------------------------
	// The following methods provide access to get OpVars from the envision optool
	//---------------------------------------------------------------------------------

	bool         GetFactoryMode(); // Gets boolean value of "FactoryMode" SMC+ Global Variable or Optool OpVar.

	// These methods are for interim use, until editing of characterizaton parameters in the testtool is provided by the UDS infrastructure..
	UTL::BoolS   GetBoolOpVar( UTL::StringS& opVarName );
	UTL::IntS    GetInt_OpVar( UTL::StringS& opVarName );
	UTL::FloatS  GetFloatOpVar( UTL::StringS& opVarName );
	UTL::StringS GetStringOpVar( UTL::StringS& opVarName );

	//---------------------------------------------------------------------------------------------------------------------
	// The following Methods and Properties provide common functionality to all derived tasks for handling DiagStatus.
	// The Properties are intended to be modified in the derived tasks as necessary to account for DiagStatus (see example).
	//---------------------------------------------------------------------------------------------------------------------
	//
	// Important Concept: DCVBase::TaskExecute() calls DerivedTask::DCVTaskExecute() to perform task operations.
	//
	//      DiagStatus DCVBase::TaskExecute() // (pure-virtual in UDSTask class)
	//      {
	// 			DiagStatus taskStatus = NO_STATUS;
	//          try
	// 			{
	//          	ClearTaskStatus();             // DCVBase class method ( Clears task status properties: TaskIncomplete, TaskNoErrors and TaskPassed )
	//          	DCVTaskExecute();              // Derived class method ( Pure-virtual in DCVBase class)
	//          	taskStatus = GetTaskStatus();  // DCVBase class method ( Determines DiagStatus value from the task status properties )
	//			}
	//          catch( TaskIncompleteException& e )
	//          {
	// 				cout << e.what() << endl;      // Reports what caused the exception
	//				taskStatus = INCOMPLETE;       // Sets the DiagStatus value to INCOMPLETE
	//			}
	//          return( taskStatus );
	//       }
	//       Note: DCVBase::TaskExecute() may be overridden by providing a TaskExecute() method in the derived task,
	//             however, the DiagStatus must be determined and returned by that method.  Also, the derived task must
	//             contain a stubbed DCVTaskExecute() method to satisfy the compiler, since it is a pure-virtual method.
	//
	// Example of DiagStatus property handling in Tasks:
	//
	//     // DCVBase::ClearTaskStatus() is called before ExecuteDCVTask().
	//
	//     // ExampleTask::DCVTaskExecute()
	//     {
	//      	if( RequiredSetupIsSuccessful==true)  // first example of INCOMPLET DiagStatus. Set to INCOMPLETE when caught.
	//             throw TaskIncompleteException( "Required Setup Was Not Successful");
	//
	//      	// TEST 1
	//      	pDatalogger->DLogTestTitle( TestName1);
	//      	TaskNoError &= IDriverSupportingInstrumentSuccessful();    // Supporting Instrument Driver call that returns error status
	//      	TaskNoError &= IDriverSupportingInstrumentSuccessful();    // Supporting Instrument Driver call that returns error status
	//      	IDriverSupportingInstrument();	....                       // Supporting Instrument Driver call that doesn't return error status
	//      	if( SupportingCodeError  ) TaskNoError = false;	           // Error in Supporting code
	//      	TaskPass &= IDriverInstrumentBeingTestedSuccessful();      // Instrument being Tested Driver that returns error status
	//      	IDriverInstrumentBeingTested();	.....                      // Instrument being Tested Driver that doesn't returns error status
	//      	TaskPass &= pDatalogger->DLog(...);	....                   // DLog call
	//      	TaskPass &= pDatalogger->DLog(...);	....                   // DLog call
	//
	//          if( <something wrong> )  // second example of INCOMPLET DiagStatus. Set to INCOMPLETE when caught.
	//               throw TaskIncompleteException( "Explain What's Wrong" );
	//
	//      	// TEST 2
	//      	if( TestName2_Enabled == true ) // third example of INCOMPLET DiagStatus. TaskIncomplete set to "true" in task.
	//      	{
	//      		pDatalogger->DLogTestTitle( TestName2);
	//      		TaskNoError &= IDriverSupportingInstrumentSuccessful() // Supporting Instrument Driver that returns error status
	//      		TaskPass &= IDriverInstrumentBeingTestedSuccessful();  // Instrument being Tested Driver that returns error status
	//      		TaskPass &= pDatalogger->DLog(...);	........           // DLog
	//      	}
	//      	else
	//      	{
	//      		TaskIncomplete = true;
	//      	}
	//
	//      	// TEST 3
	//      	pDatalogger->DLogTestTitle( TestName3);
	//      	TaskNoError &= IDriverSupportingInstrumentSuccessful();  // Supporting Instrument Driver that returns error status
	//      	TaskPass &= IDriverInstrumentBeingTestedSuccessful();    // Instrument being Tested Driver that returns error status
	//      	TaskPass &= pDatalogger->DLog(...);	                     // DLog
	//
	//       } // DCVTaskExecute()
	//
	//       // DCVBase::GetTaskStatus() is called after ExecuteDCVTask().
	//
	bool TaskPass;                 // "true" by default in ClearTaskStatus(). Anded with each DLog return value in derived tasks . Used by GetTaskStatus().
	bool TaskIncomplete;           // "false" by default in ClearTaskStatus(). Set to "true" if required code is skipped in derived tasks . Used by GetTaskStatus().
	bool TaskNoError;              // "true" by default in ClearTaskStatus(). Anded with Driver calls return boolean values in derived tasks . Used by GetTaskStatus().
	bool IsNonPassFailTypeTask;    // "false" by default in constructor. May be set to "true" in derived tasks. Used by GetTaskStatus().
	UDS::DiagStatus TaskExecute(); // Required by UDSTask. Calls ClearTaskStatus(), DCVTaskExecute() and GetTaskStatus().


	////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	// The following Limits methods calculate the Expected, LoLimit and HiLimit based on an XVal, based on the XML Limits and Parameters.
	// See Example use at the end of file for Get<PWL,2Point,Line or Polynomial>TaskLimits() methods:
	////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	bool GetPWLTaskLimits(     // will return true if found.  Uses Limits WITH Conditions.
							const UTL::StringS &BaseLimitName,  // Limit BaseName for BaseLimitName_N number of conditions. Limit names are BaseLimitName_LIM<1..N>
							const UTL::FloatS &XVal,			// Get Limit at XVal 
							UTL::FloatS &Expected,       		// Expected value
							UTL::FloatS &LoLimit,        		// Low limit returned value
							UTL::FloatS &HiLimit,        		// High limit returned value
							const UTL::FloatS &ExDef,        	// Expect default value
							const UTL::FloatS &LoDef,        	// Low default value
							const UTL::FloatS &HiDef) const;    // High default value 

	bool Get2ConditionTaskLimits(     // will return true if found. Uses Limits WITH Conditions.
							const UTL::StringS &LimitName1,     // Condition1 Limits name
							const UTL::StringS &LimitName2,     // Condition2 Limits name
							const UTL::FloatS &XVal,			// Get Limit at XVal 
							UTL::FloatS &Expected,       		// Expected value
							UTL::FloatS &LoLimit,        		// Low limit returned value
							UTL::FloatS &HiLimit,        		// High limit returned value
							const UTL::FloatS &ExDef,        	// Expect default value
							const UTL::FloatS &LoDef,        	// Low default value
							const UTL::FloatS &HiDef) const;    // High default value 

	bool GetLineTaskLimits(     // will return true if found. Uses Limits WITHOUT Conditions
							const UTL::StringS &LimitName,      // Limits from Line Y = M*X + B. Expected = B  
							const UTL::StringS &SlopeName,      // Parameter M 
							const UTL::FloatS &XVal,			// Get Limit at XVal 
							UTL::FloatS &Expected,       		// Expected value
							UTL::FloatS &LoLimit,        		// Low limit returned value
							UTL::FloatS &HiLimit,        		// High limit returned value
							const UTL::FloatS &ExDef,        	// Expect default value
							const UTL::FloatS &LoDef,        	// Low default value
							const UTL::FloatS &HiDef) const;    // High default value 

	bool GetPolynomialTaskLimits(     // will return true if found. Uses Limits WITHOUT Conditions.
							const UTL::StringS &LimitName,      // Limits from Line Y = M2*X^2 + M1*X + B. Expected = B
							const UTL::StringS &M1Name,      	// Parameter M1 * X 
							const UTL::StringS &M2Name,      	// Parameter M2 * x^2 
							const UTL::FloatS &XVal,			// Get Limit at XVal 
							UTL::FloatS &Expected,       		// Expected value
							UTL::FloatS &LoLimit,        		// Low limit returned value
							UTL::FloatS &HiLimit,        		// High limit returned value
							const UTL::FloatS &ExDef,        	// Expect default value
							const UTL::FloatS &LoDef,        	// Low default value
							const UTL::FloatS &HiDef) const;    // High default value 

	bool GetPolynomialTaskLimits(     // will return true if found.  Uses Limits WITHOUT Conditions
							const UTL::StringS &LimitName,      // Limits from Line Y = M3*X^3 M2*X^2 + M1*X + B. Expected = B
							const UTL::StringS &M1Name,      	// Parameter M1 * X 
							const UTL::StringS &M2Name,      	// Parameter M2 * x^2 
							const UTL::StringS &M3Name,      	// Parameter M3 * x^3
							const UTL::FloatS &XVal,			// Get Limit at XVal 
							UTL::FloatS &Expected,       		// Expected value
							UTL::FloatS &LoLimit,        		// Low limit returned value
							UTL::FloatS &HiLimit,        		// High limit returned value
							const UTL::FloatS &ExDef,        	// Expect default value
							const UTL::FloatS &LoDef,        	// Low default value
							const UTL::FloatS &HiDef) const;    // High default value 



/*
Examples of using Get<PWL,2Point,Line or Polynomial>TaskLimits() methods:

	////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	EX:1 - GetPWLTaskLimits example.  Uses Limits WITH Conditions.
	////////////////////////////////////////////////////////////////////////////////////////////////////////////////
       <Limits Name="GainPoints_LIM1">
            <Type>Float</Type>
			<Condition>+10.0</Condition>
            <Expect>+0.0</Expect           <<-----note: Expected is between LowLimit and HiLimit
            <LowLimit>-25.0</LowLimit>
            <HighLimit>+25.0</HighLimit>
        </Limits>
        <Limits Name="GainPoints_LIM2">
            <Type>Float</Type>
			<Condition>+100.0</Condition>
            <Expect>-10.0</Expect>         <<-----note: Expected is between LowLimit and HiLimit
            <LowLimit>-60.0</LowLimit>
            <HighLimit>+40.0</HighLimit>
        </Limits>
        <Limits Name="GainPoints_LIM3">
            <Type>Float</Type>
			<Condition>+1000.0</Condition>
            <Expect>-50.0</Expect>         <<-----note: Expected is between LowLimit and HiLimit
            <LowLimit>-150.0</LowLimit>
            <HighLimit>+50.0</HighLimit>
        </Limits>
        <Parameter Name="GainPoints_N">
            <Type>Int</Type>
            <Value>3</Value>               <<-----note: N value is the number of Limits
        </Parameter>

 	FloatS MyXVal = 5.0;
	bool foundLimit = false;
	StringS baseLimitName = "GainPoints";
	foundLimit = GetPWLTaskLimits( baseLimitName, MyXVal, MyExp, MyLoLim, MyHiLim, 0.0, 0.0, 0.0 );
	if( foundLimit==true)
		cout << "MyXVal=" << MyXVal << " MyExp=" << MyExp << " MyLoLim=" << MyLoLim <<  " MyHiLim=" << MyHiLim << endl;
	else
		cout << "Limit not Found: BaseName = " << baseLimitName << endl;

	////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	EX: 2 - Get2ConditionTaskLimits example.  Uses Limits WITH Conditions.
	////////////////////////////////////////////////////////////////////////////////////////////////////////////////
       <Limits Name="GainPoints_LIM1">
            <Type>Float</Type>
			<Condition>+10.0</Condition>
            <Expect>+0.0</Expect>           <<-----note: Expected is between LowLimit and HiLimit
            <LowLimit>-25.0</LowLimit>
            <HighLimit>+25.0</HighLimit>
        </Limits>
        <Limits Name="GainPoints_LIM2">
            <Type>Float</Type>
			<Condition>+100.0</Condition>
            <Expect>-10.0</Expect>          <<-----note: Expected is between LowLimit and HiLimit
            <LowLimit>-60.0</LowLimit>
            <HighLimit>+40.0</HighLimit>
        </Limits>

 	FloatS MyXVal = 5.0;
	bool foundLimit = false;

	foundLimit = Get2ConditionTaskLimits( "GainPoints", MyXVal, MyExp, MyLoLim, MyHiLim, 0.0, 0.0, 0.0 );
	cout << "2Point: MyXVal=" << MyXVal << " MyExp=" << MyExp << " MyLoLim=" << MyLoLim <<  " MyHiLim=" << MyHiLim << endl;

	foundLimit = Get2ConditionTaskLimits( "GainPoints_LIM1", "GainPoints_LIM2", MyXVal, MyExp, MyLoLim, MyHiLim, 0.0, 0.0, 0.0 );
	cout << "2Point: MyXVal=" << MyXVal << " MyExp=" << MyExp << " MyLoLim=" << MyLoLim <<  " MyHiLim=" << MyHiLim << endl;



	////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	EX: 3 - GetLineTaskLimits ( Y = M*X + B ). Uses Limits WITHOUT Conditions.
	////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	    <Limits Name="Line_TOL">
            <Type>Float</Type>
            <Expect>+1000.0</Expect>      <<---- Line Offset B( at X=0 )
            <LowLimit>-100.0</LowLimit>   <<---- LoTolerance around the line
            <HighLimit>+50.0</HighLimit>  <<---- HiTolerance around the line
        </Limits>
         <Parameter Name="Line_M">
            <Type>Float</Type>
            <Value>-0.1</Value>           <<----Slope of line M
        </Parameter>

	MyXVal=600.0;
	foundLimit = GetLineTaskLimits( "Line_TOL", "Line2_M",
									  MyXVal, MyExp, MyLoLim, MyHiLim, 0.0, 0.0, 0.0 );
	if( foundLimit==true)
		cout << "LineLimits(M): MyXVal=" << MyXVal << " MyExp=" << MyExp << " MyLoLim=" << MyLoLim <<  " MyHiLim=" << MyHiLim << endl;
	else
		cout << "Limit not Found: Line_TOL or Parameter not Found: Line_M " << endl;


	////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	EX: 4 - GetPolynominalTaskLimits (2nd order curve: Y = M1*X + M2*X^2 +B ).  Uses Limits WITHOUT Conditions.
	////////////////////////////////////////////////////////////////////////////////////////////////////////////////
     <Limits Name="PolyLine_TOL">
         <Type>Float</Type>              
         <Expect>+1000.0</Expect>        <<---- Polynomial Offset B ( at X=0 )
         <LowLimit>-100.0</LowLimit>     <<---- LoTolerance around the line
         <HighLimit>+50.0</HighLimit>    <<---- HiTolerance around the line
     </Limits>
      <Parameter Name="PolyLine_M1">
         <Type>Float</Type>
         <Value>-0.1</Value>             <<----M1
     </Parameter>
     <Parameter Name="PolyLine_M2">
        <Type>Float</Type>
        <Value>-0.01</Value>             <<----M2
    </Parameter>

	MyXVal=600.0;
	foundLimit = GetPolynomialTaskLimits( "PolyLine_TOL", "PolyLine_M1", "PolyLine_M2", 
									  MyXVal, MyExp, MyLoLim, MyHiLim, 0.0, 0.0, 0.0 );
	if( foundLimit==true)
		cout << "GetPolynomialTaskLimits(2): MyXVal=" << MyXVal << " MyExp=" << MyExp << " MyLoLim=" << MyLoLim <<  " MyHiLim=" << MyHiLim << endl;
	else
		cout << "Limit not Found: PolyLine_TOL or Parameters not Found: PolyLine_M1 or PolyLine_M2 " << endl;

	////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	EX: 5 - GetPolynominalTaskLimits (3rd order curve: Y = M1*X + M2*X^2 M3*X^3+B).  Uses Limits WITHOUT Conditions.
	////////////////////////////////////////////////////////////////////////////////////////////////////////////////
     <Limits Name="PolyLine_TOL">
         <Type>Float</Type>              
         <Expect>+1000.0</Expect>        <<---- Polynomial Offset B ( at X=0 )
         <LowLimit>-100.0</LowLimit>     <<---- LoTolerance around the line
         <HighLimit>+50.0</HighLimit>    <<---- HiTolerance around the line
     </Limits>
      <Parameter Name="PolyLine_M1">
         <Type>Float</Type>
         <Value>-0.1</Value>             <<----M1
     </Parameter>
     <Parameter Name="PolyLine_M2">
        <Type>Float</Type>
        <Value>-0.01</Value>             <<----M2
    </Parameter>
    <Parameter Name="PolyLine_M3">
       <Type>Float</Type>
       <Value>-0.0001</Value>             <<----M3
   </Parameter>

	MyXVal=600.0;
	foundLimit = GetPolynomialTaskLimits( "PolyLine_TOL", "PolyLine_M1", "PolyLine_M2", "PolyLine_M3",
									  MyXVal, MyExp, MyLoLim, MyHiLim, 0.0, 0.0, 0.0 );
	if( foundLimit==true)
		cout << "GetPolynomialTaskLimits(3): MyXVal=" << MyXVal << " MyExp=" << MyExp << " MyLoLim=" << MyLoLim <<  " MyHiLim=" << MyHiLim << endl;
	else
		cout << "Limit not Found: PolyLine_TOL or Parameters not Found: PolyLine_M, PolyLine_M2 or PolyLine_M3 " << endl;

*/


	// Calculated and returns a TestID which is the result of multiplying all of the arguments by the indicated power of 10.
	unsigned int GetDlogTestID(    
								unsigned int multiplyby100M,
								unsigned int multiplyby10M,
								unsigned int multiplyby1M,
								unsigned int multiplyby100K,
								unsigned int multiplyby10K,
							    unsigned int multiplyby1K,
							    unsigned int multiplyby100,
							    unsigned int multiplyby10,
							    unsigned int multiplyby1
							   );




private:
	void ClearTaskStatus();            // Called only by TaskExecute().
	void setAbortStatus();
	UDS::DiagStatus GetTaskStatus();   // Called only by TaskExecute().
	// SPR 136419:  Changed DCVTaskExecute() back to pure virtual
	// (removes change made in SPR 132172)
	virtual void DCVTaskExecute() = 0; // Called only by TaskExecute().

}; // class DCVBase

#endif /* INCLUDED_DCVBASE_H */
