DCV Project: DCV DiagStatus Handling 

Introduction:
-------------
The Unison DCV core infrastructure requires that classes derived from UDSTask return a UDS::DiagStatus value.

enum DiagStatus 
{
		NO_STATUS = 0x0,	// Nothing assigned yet 	
		PASS = 0x1,		// Task passed	Returned by TaskExecute()
		FAIL = 0x2, 	   // Task failed	Returned by TaskExecute()
		DONE = 0x4,	              // Non test Task completed	Returned by TaskExecute()
		RESET = 0x8,	              // Reset hit during task	na
		INCOMPLETE = 0x10,	// Task not run last execution	Returned by TaskExecute()
		DIAG_ERROR = 0x20,	         // System error, driver fault, etc.	Returned by TaskExecute()
		NEEDS_RECAL = 0x40	// missing or outdated calibration	na
	
};

    PASS, FAIL - Task passed or failed.

    DONE - task completed, but there is no pass or fail status.  Typically used with utilities, such as inventory_ck.

    RESET - task was interrupted by user reset event.

    DIAG_ERROR - a DCV task would return the DIAG_ERROR status if it encountered a driver error from a supporting instrument driver.  
        For example, if the OVI driver returned a parameter error during the digital card PMU calibration, then the cal task should return DIAG_ERROR.  
        An error condition from the digital driver, in this example, should result in a FAIL status from the task.

    INCOMPLETE - task finished execution without a RESET or DIAG_ERROR event, but some or all parts of the test were skipped.  
             For example, this status would be returned by the task if a required load board were not present.  

    NEED_RECAL - used internally by the GUI or UDS environment.  Indicates that the calibration interval (as specified in the task description XML file) has expired. 


A uniform scheme for determining the DiagStatus in the TaskExecute() method was needed. 

The solution was to add properties and methods to the DCVBase task class and have the DCVBase::TaskExecute() method call these methods using polymorphism, 
to support determining the DiagStatus value to return to the core infrastructure.

The solution required no change to the UDS core infrastructure.

The solutionl is described in the following software view descriptions.


Task View:
----------
      There are two types of task 
         1) Pass/Fail? type tasks 
     and 2) ?Non-Pass/Fail? type tasks.
           Pass/Fail? type tasks can return: PASS, FAIL, INCOMPLETE or DIAG_ERROR.
           Non-Pass/Fail type tasks can return: DONE, INCOMPLETE or DIAG_ERROR.
      
The solution was to encapsulate a bunch of the repetitive code in DCVBase class methods: 
         1) ClearTaskStatus() 
     and 2) GetTaskStatsu(), 
     and  to create 
         3) a pure virtual DCVTaskExecute() method for the DCVBase::TaskExecute() method call.

The ClearTaskStatus() and GetTaskStatus() methods are not needed to be called in each tasks DCVTaskExecute() method, 
since they are call outside it by DCVBase::TaskExecute().  The task sest the value of IsNonPassFailTypeTask in the constructor 
(if the value is to be true, otherwise its default will be false.) and modifies the values of TaskPass, TaskNoErrors and TaskInComplete 
appropriately prior to returning from the DCVTaskExecute() method.

      

DCVBase Task View:
-----------------
For uniformity several DCVBase properties and methods are provided, to minimize repeating the same code in every task, 
and to centralize the logic that determines the returned DiagStatus.


class DCVBase 
{
  protected:
       bool TaskPass;	// defaults to true.  task sets to false if DLog fails
       bool TaskInComplete;	// defaults to false. task sets to
       bool  TaskNoError; 	// defaults to true. task sets to false if a supporting driver returns and error.
       bool  IsNonPassFailTypeTask; // defaults to false. task sets to true if the task does not perform pass/fail testing .
       DiagStatus TaskStatus;	// defaults to NO_STATUS. determined by GetTaskStatus method.
}

DCVBase::DCVBase()  // constructor clears the task status properties
{ 
       ClearTaskStatus(); 
       IsNonPassFailTypeTask = false;  // Derived class my overrided this in its constructor to be true
} 

void DCVBase:: ClearTaskStatus()  // sets the TaskStatus to NO_STATUS and sets properites to default values and informs the Datalogger of the InternalTaskName.
{
	TaskPass =true;
	TaskNoError=true;
	TaskInComplete=false;
	TaskStatus=NO_STATUS;
	pDatalogger->SetTaskName( GetInternalTaskName() );
}

UDS::DiagStatus DCVBase::GetTaskStatus()  // determines TaskStatus depending on task modified properties
{
	if( IsNonPassFailTypeTask == false) // Pass/Fail type task
	{
		if( TaskPass==false ) 		TaskStatus = FAIL;
		else if( TaskNoERROR==false) 	TaskStatus = DIAG_ERROR;
		else if( TaskInComplete==true) 	TaskStatus = INCOMPLETE;
		else 	TaskStatus = PASS;
	}
	else  // Non-Pass/Fail type task
	{
		if( TaskNoERROR==false) 	TaskStatus = DIAG_ERROR;
		else if( TaskInComplete==true) 	TaskStatus = INCOMPLETE;
		else 	TaskStatus = DONE;
	}
       return( TaskStatus );
}

void DCVBase::DCVExecuteTask() = 0; // pure virtual, must be implemented in derived classes.

UDS::DiagStatus DCVBase::TaskExecute()
{
       ClearTaskStatus();  	                // DCVBase class method
       DCVTaskExecute();  	                // Derived class method
       DiagStatus taskStatus = GetTaskStatus(); // DCVBase class method
       return( taskStatus );
}
// This can be overridden if a program desires to handle the DiagStatus differently...see Override below:




Core Infrastructure View:
-------------------------
Not affected.


ExampleTask:
------------

// DCVBase::ClearTaskStatus() is called before DCVTaskExecute().

ExampleTask::DCVTaskExecute()
{
	if( LoadBoardPresent==true)  // first example of TaskInComplete
	{
		// TEST 1
		pDatalogger->DLogTestTitle( TestName1);
		TaskNoError &= IDriverSupportingInstrumentSuccessful();    // Supporting Instrument Driver call that returns error status
		TaskNoError &= IDriverSupportingInstrumentSuccessful();    // Supporting Instrument Driver call that returns error status
		IDriverSupportingInstrument();		                   // Supporting Instrument Driver call that doesn?t return error status
		if( SupportingCodeError  ) TaskNoError = false;	           // Error in Supporting code
		TaskPass &= IDriverInstrumentBeingTestedSuccessful(        // Instrument being Tested Driver that returns error status
		IDriverInstrumentBeingTested();	 	                   // Instrument being Tested Driver that doesn?t returns error status
		TaskPass &= pDatalogger->DLog(...);		           // DLog call
		TaskPass &= pDatalogger->DLog(...);		           // DLog call
 
		// TEST 2
		if( TestName2_Enabled == true ) // second example of TaskInComplete
		{
			pDatalogger->DLogTestTitle( TestName2);
			TaskNoError &= IDriverSupportingInstrumentSuccessful() // Supporting Instrument Driver that returns error status
			TaskPass &= IDriverInstrumentBeingTestedSuccessful();     // Instrument being Tested Driver that returns error status
			TaskPass &= pDatalogger->DLog(...);		           // DLog
		}
		else
		{
			TaskInComplete = true;
		}
	
		// TEST 3
		pDatalogger->DLogTestTitle( TestName3);
		TaskNoError &= IDriverSupportingInstrumentSuccessful();  // Supporting Instrument Driver that returns error status
		TaskPass &= IDriverInstrumentBeingTestedSuccessful();       // Instrument being Tested Driver that returns error status
		TaskPass &= pDatalogger->DLog(...);	                                     // DLog

		}
		else // Skip this task because the LoadBoard is not present
		{
			TaskInComplete = true;
		}
}

// DCVBase::GetTaskStatus() is called after DCVTaskExecute().
 

Override:
---------
For Instrument programs where this means of handling DiagStatus, it can be overriden as follows:

    The DCVBase::TaskExecute() can be overriden by providing TaskExecute() methods in each of the Instrument program's tasks.
    To compile it will be necessary to provide a dummy <Instrument>Base::DCVTaskExecute() method.
    This was tested and works fine.
