// The sole purpose of this header file is to provide a separate page for
// doxygen documentation. It contains no code.

/////////////////////////////////////////////////////////////////////////
/// \anchor mainPg \mainpage Creating Task Libraries for System Maintenance Controller (SMC)
/// 
/// \section sec1_Intro Understanding SMC task libraries
/// 
/// \par
/// System Maintenance Controller (SMC) is a GUI shell, which allows the User to select 
/// diagnostocs calibration and verification tasks from available set of tasks and run 
/// them on the Diamond tester. SMC allows the User to select which tasks to run on which 
/// instruments, set different ways of how they should run by setting various conditions 
/// and putting tasks in loops, provides conditional log output and collects some data statistics.
/// \par
/// To provide all these features SMC keeps in high interaction with tasks it runs by using special
/// interface and task flow control protocol. Each task creates its own iterface by deriving it 
/// from the base Interface class CTaskBase.
/// \par
/// When launched, SMC loads code for tasks from one or more special .so task libraries. Then puts 
/// them in a hierarchy described in \b Task \b Hierarchy \b Definition \b File (The default one 
/// is \a $DMD/sys/dcTaskTree.xml) by matching names of the tasks loaded from libraries with
/// task names from hierarchy definition.
/// \anchor refNaming
/// \par 
/// The special features of SMC task libraries are:\n\n
///     - \b Naming \b convention is used to help SMC to recognize task libraries. Their name
///          should start with \b libSmc prefix. The debug versions should also have \b _d postfix. 
///          For example if we want to name the library \e MyLib the full name should be \e libSmcMyLib.so
///          and the debug version should be \e smcLibMyLib_d.so.
///     - \b Set \b of \b tasks. Each of them has a special interface to communicate with SMC.    
///     - \b Special \b library \b preloading \b code included in the library introducing it to SMC 
///          in a special way and registering each task in SMC.
/// \par
/// Each library can contain one or more tasks. SMC can load multiple task libraries.
/// 
/// \par
/// In this manual we will learn the features of SMC interface, how to create SMC tasks and collect them
/// in special libraries to make available from SMC.
/// 
/// \section sec2_Index Index
/// 
/// \par
/// This manual includes:\n
///   - \ref CTaskBase "CTaskBase SMC interface base class"
///   - \ref pgTaskManual1 "Creating the task code"
///   - \ref pgLib "Assembling tasks into .so library"
/// 
/// \par
/// as well as
///   - \ref pgFAQ "F.A.Q."
///
/// 

/// \page pgTaskManual1 Creating SMC Task code
/// 
/// \anchor sec2_Tasks
///
/// \par Overview
/// The tasks need a way to communicate with SMC. When talking about creating the tasks for SMC
/// we mean providing the necessary interface and running protocol. For this purpose for each task 
/// a separate interface class should be created derived from \b CTaskBase class defined in 
/// \a $DMD/include/dc/dcTaskBase.h file. Minimal requirements are to override two virtual functions:\n
///     - \b registerTask() , where the task should introduce itself to SMC and\n
///     - \b runTask() , which will be called by SMC when the User decides to run the task.
/// 
/// \par
/// In this section we will create a very basic example of task which we will call \a MyTask. \n
/// We will do the following steps. \n
///     - \ref step1 "Create MyTask class"
///     - \ref step2 "Create registerTask() function body"
///     - \ref step3 "Create runTask() function body"
///     - \ref step4 "Example for Parallel Tasks"
///     - \ref step5 "Example for per-Channel work"
///     - \ref step6 "Exmple of task which does not support flow control"
/// 
/// \anchor step1
/// \par Creating MyTask class
/// \par
/// The minimal version of an interface class will look like this:\n
/// \code
///    #include "dcTaskBase.h"
///    
///    class MyTask : public CTaskBase
///    {
///      public:
///        // Constructor / Destructor
///        MyTask() {}
///        ~MyTask() {}
/// 
///        // Overridden
///        void registerTask();
///        void runTask();
///    };
/// \endcode
/// 
/// \anchor step2
/// \par registerTask() function
/// \par
/// The \e registerTask() function is called for each task by SMC when it loads the task library. 
/// Here the task should introduce itself by providing the following information: \n
///    - \b Name - it will appear to the User in the GUI. It should be exactly the same as
///                in the Task Hierarchy Definition File. If the task with given name is not found
///                there the task will not be loaded. \n
///    - \b Type - diagnostics, verification or calibration \n
///    - \b Serial \b Number \n
///    - \b Revision \b Number \n
///    - \b Description - short description of the task which will be available to the User in the GUI. \n
///    - \b Target \b Instrument this task is designed for \n
/// 
/// \par 
/// Here is an example of minimal implementation of registerTask() function.
/// \code
///    void MyTask::registerTask()
///    {
///        Register("My first task",    // the name of our task
///                 ((std::string(__FILE__) + std::string(__func__)).c_str(), // currently is used as a serial number
///                 "Rev000",  // let this be our revision number for our example.
///                 "An example of SMC task basics created for training purposes"); // the description
/// 
///        // suppose we are going to work on Dpin96 instrument. So, let's make SMC know about it
///        DeclareTargetType(csc::keInstrumentType_DPin96);
///    }
/// \endcode
/// 
/// \par
/// Pretty simple, right? In most cases you will not need to do anything more here. 
/// Note that both Register() and DeclareTargetType() functions \e MUST be called from
/// registerTask() function. Otherwise the task will not appear in SMC.
/// \anchor exAttrib
/// \par
/// In some special cases you may add here one or more filter attributes for your task by calling 
/// \code
///     AssignTaskAttribute("Phase", "Engineering");
/// \endcode
/// This will tell SMC to assign \e Engineering value for \e Phase attribute of this task.
/// If the User chooses \e Engineering from SMC main menu \e View -> \e Filter -> \e Phase 
/// then the task will be shown in the task tree when Dpin96 is selected. If only production 
/// phase tasks are chosen (for example) this task will not be shown.\n
/// If SMC attribute list does not contain \e Phase it will be added to it and appear in the menu.
/// The list of possible choices for filtering will also be updated with the new value if necessary.
/// It is also ok to add more than one value to the same attribute for the same task.
/// \par
/// Attributes may be added to the task also from the Task Hierarchy Definition File. See \ref lib3 "here" for details.
/// The \e Phase attribute is used to be defined there rather than from \e regiserTask() body. It is more convenient 
/// for those attributes which might need change since it doesn't require rebuilding the library.
/// However for those attribute which are not likely to ever change for this task it is better to do
/// via AssignTaskAttribute() call. Always consult with your manager before adding new attribute 
/// not to garbage SMC filter attribute list.
/// \par 
/// See also a \ref tskBsGrpRegister "list of functions for registerTask()" in CTaskBase class.
/// 
/// 
/// \anchor step3
/// \par runTask() function example
/// \par
/// The \e runTask() function is called by SMC when the User starts run session and the turn comes to this task.
/// Below is an example illustrating many SMC interface features and explaining the flow control protocol.
/// We will use here imaginary \b CheckRegister...() as simplified substitutes for useful jobs. 
/// We are going to concentrate here solely on SMC interface usage examples. Customize these features 
/// according to your needs but, please, follow the flow control and statistics support protocol
/// described in the example.
/// \par
/// The task in this example assumes to work with a single board per one call. All outputs to SMC log
/// output window will also go to the file if it is enabled from SMC options.\n
/// \par
/// We will make a number of measurements and assume here that the task will be counted as passed
/// only if none of these measurements fails.
/// \code
///    int MyTask::runTask()
///    {
///        // In this example we will use sprintf() to prepare log messages. 
///        // You are free to use std::string, use stringstream version of LogMessage() function
///        // or choose any other way to create your formatted string.
///        // Here we are creating a buffer for that.
///        char buf[512];
/// 
///        // This message will appear in SMC log output window only "Verbose" is selected for trace options
///        Trace("Hello! \"My first task\" starts running! Cool!\n", keDCTRACE_VERBOSE);
/// 
///        // And this more modest message will always appear if only trace is not totally blocked from SMC options
///        Trace("Starting \"My first task\"...\n", keDCTRACE_ALL);
///
///        // Now let's get target instrument's module/slot location
///        int module, slot;
///        if(!GetTargetLocation(&module, &slot))
///        {
///            // You are not expected to ever get here, however it is a good habit to handle any wrong situation. 
///            Trace("Failed to receive target location\n", keDCTRACE_ALL);
///            return keTR_ABORTED;  // Not passed nor failed
///        }
/// 
///        sprintf(buf, "Starting for Module %d, Slot %d\n", module, slot);
///        LogMessage(buf, keDCLOG_ALL, keLF_AddTimeStamp); // the time will be added at the beginning of the message
/// 
///        // The general return value. If no intermediate test fails it will remain keTR_PASSED till the end
///        teTaskResult retValue = keTR_PASSED;
/// 
///        // An example of one simple measurement
///        //======================================
/// 
///        teDcState ret;
///        teTaskResult result;
///        do
///        {
///            // Make our imaginary measurement and get the result 
///            if(CheckRegisterA())
///            {
///                result = keTR_PASSED;
/// 
///                // You may reflect the results in SMC log output window if necessary
///                // Note that we are calling it with keDCLOG_PASS here
///                LogMessage("The result of measurement A is PASSED\n", keDCLOG_PASS);
///            }
///            else
///            {
///                result = keTR_FAILED;
///                retValue = keTR_FAILED;
///
///                // Here we are calling it with keDCLOG_FAIL
///                LogMessage("The result of measurement A is FAILED\n", keDCLOG_FAIL);
///            }
/// 
/// 
///            // Now let SMC know about the result of this intermediary measurement
///            // to allow it to prepare statistical data and also to support flow
///            // control features.
///            // NOTE that ReportMsrmntResult() should be called for each intermediate measurement
///            // which you would like to be included in statistics!
///            ret = ReportMsrmntResult(result);
/// 
///            // if keCMD_REPEAT_MEASUREMENT is returned the measurement will be repeated again
///        } while(ret == keCMD_REPEAT_MEASUREMENT);
/// 
///        // Here we got when ReportMsrmntResult() has returned value over than keCMD_REPEAT_MEASUREMENT
///        // Check if the User or flow control conditions requests the task to stop.
///        if(ret == keCMD_MAX_FAIL)
///        {
///            // This output is not necessary. SMC inserts a system log about that.
///            Trace("Maximal number of fails has reached...\n", keDCTRACE_TERSE);
///            return keTR_FAILED;
///        }
///        else if(ret == keCMD_STOP)
///        {
///            Trace("Terminated by request...\n", keDCTRACE_TERSE);
///            return keTR_ABORTED;
///        }
/// 
/// 
///        // We are done with our first measurement
/// 
/// 
///        // SMC allows the task to ask the User to make a simple choices, if necessary.
///        // We will ask him/her a dummy question just to show how to do it :)
/// 
///        if(keDC_YES == GetAnswer("We have finished the first measurement.\nDo you want the task to exit now?",
///                                 keDlgType_YESNO, // the User will be shown a dialog with "Yes" and "No" buttons 
///                                 keDC_NO))        // "No" button will be the default offered or returned automatically in batch mode.
///        {
///            Trace("Do not continue by the User's request.\n", keDCTRACE_ALL);
///            return retValue;
///        }
/// 
///        // There is also another method - GetAnswerEx(). Currently we can use it to ask a question only once 
///        // per run session. That means that the dialog will not popup to the user each time SMC calls
///        // this task for different boards or in loops. Instead it will be shown to the user only the first 
///        // call after pressing "run" button. All next calls will return the choice the User makes the first time.
///        teDcAnswer theUserChoice = GetAnswerEx("Please, answer YES, NO or CANCEL. \n You won't be asked again during other calls in this session",
///                                               keDlgType_YESNOCANCEL, // this time the dialog will have Yes No and Cancel buttons
///                                               keDC_YES,  // the default answer as in GetAnswer
///                                               0, // The question ID which allows as to ask multiple single-time questions. See definition for details.
///                                               keDlgEx_ONCEPERSESSION); // this is parameter default value, so you may omit it.
/// 
///        // And let's output the answer so we can check the behavior. We will ALWAYS get answer
///        // regardless if the dialog was shown to the User or not.
///        Trace("You have answered ", keDCTRACE_VERBOSE);
///        switch(theUserChoice)
///        {
///           case keDC_YES:     Trace("YES", keDCTRACE_VERBOSE);
///                              break;
/// 
///           case keDC_NO:      Trace("NO", keDCTRACE_VERBOSE);
///                              break;
/// 
///           case keDC_CANCEL:  Trace("CANCEL", keDCTRACE_VERBOSE);
///                              break;
/// 
///           default:           Trace("???", keDCTRACE_VERBOSE); // We never expect to get here
///        }
///        Trace(" on dummy one-time question\n", keDCTRACE_VERBOSE);
/// 
///        // Now let's stop doing silly things and consider
///
/// 
///        // More complex example
///        //=======================
/// 
///        // Let's invent some weird example. We will test here, 20 groups of, let's say, 5 registers. 
///        // Suppose we have imaginary CheckRegisterB(group, register) function we may use to test them.
///        // We will also count the result of testing a whole group of 5 registers as intermediate 
///        // measurement to include into statistics rather than each register result. 
/// 
///        LogMessage("Starting testing B registers.", keDCLOG_ALL);
/// 
///        // Suppose this CheckRegisterB() function takes significant time. So, we want to create 
///        // a progress indication in SMC to track the progress of our job. 
///        SetProgressText("Testing B group");
/// 
///        // This will make "Testing B group" text appear in correct place of SMC status bar and 
///        // initialize progress indicator value to 0%. Note, that the text should be short enough 
///        // to fit the place in a proper place of the SMC status bar.
///        
///        // We will organize our log outputs as a 20-row table this time. Each row will show 5 values.
///        // Our table will contain only "pass" and "fail" text entries, but you can use this feature
///        // to output any values according your needs.
/// 
///        // Let's prepare a header for this table and 
///        // make it header appear once per each 6 calls to LogMessage().
///        // Warning! Trace() outputs are not counted.
///        // (Of course you will not need to repeat the header  t h a t  often. 
///        //  We take here 6 lines just for an example. )
///        SetDatalogHeaders("_________________________________________ \n"
///                          "Group#| Reg1 | Reg2 | Reg3 | Reg4 | Reg5 |\n"
///                          "------|------|------|------|------|------|\n", 6);
/// 
///        int i, j;
///        for(i = 0;   i < 20;   i++)
///        {
///            // Make our measurement
///            do
///            {
///               // First column is group (row) number
///               sprintf(buf, "   %2d |", i+1);
/// 
///               result = keTR_PASSED;  // keep track if our current attempt of measurement of i-th row 
///
///               for(j = 0;   j < 5;   j++)
///               {
///                   // Make measurement and fill put or fail in appropriate column of a row.
///                   if(CheckRegisterB(i, j))
///                   {
///                       strcat(buf, " pass |");
///                   }
///                   else
///                   {
///                       result = keTR_FAILED;
///                       strcat(buf, " FAIL |");
/// 
///                       retValue = keTR_FAILED;
///                   }
/// 
///                   // Now update the progress indicator
///                   SetProgressState(i * 5 + j);  // i*5+j from 100 measurements makes (i*5+j)%                
/// 
///                   // Now... Since we assumed that CheckRegisterB() function is very slow
///                   // we better call CheckState() not to suspend flow control features.
///                   // There are only 2 possible values for CheckState() - keCMD_STOP and keCMD_CONTINUE
///                   // This makes our job easier.
///                   if(keCMD_STOP == CheckState())
///                   {
///                       // Stop progress indicator. 
///                       SetProgressText(NULL);
/// 
///                       // Unset current datalog header.
///                       SetDatalogHeaders(NULL, 0);
/// 
///                       // Clearing both progress indicator and datalog header is not really necessary
///                       // at this point because we are going to terminate the task right away and
///                       // SMC will reset them both after the task finishes.
/// 
///                       Trace("\nTerminated by request...\n", keDCTRACE_TERSE);
/// 
///                       return keTR_ABORTED;
///                   }
///               }
/// 
///               LogMessage(buf, (result == keTR_PASSED  ?  keDCLOG_PASS  :  keDCLOG_FAIL), keLF_AddNewLine);
/// 
///               ret = ReportMsrmntResult(result);
/// 
///            } while(ret == keCMD_REPEAT_MEASUREMENT);
/// 
///            if(ret == keCMD_MAX_FAIL)
///            {
///               return keTR_FAILED;
///            }
///            else if(ret == keCMD_STOP)
///            {
///               // Skip resetting progress indicator and datalog header here. See comments above.
/// 
///               Trace("\nTerminated by request...\n", keDCTRACE_TERSE);
///               return keTR_ABORTED;
///            }
///        }
/// 
///        // We have finished outputting of our table. It's time to stop current datalog header output
///        SetDatalogHeaders(NULL, 0);
/// 
///        // Depending on what we are doing next we might want to clear progress indicator too.
///        // We may start new progress indicator (right here or later) if we have other slow 
///        // stage in our task.
///        SetProgressText(NULL);
///
///        // If you encounter any fatal error irrelevant to SMC during execution of your task and 
///        // have to terminate without interpreting it as pass nor fail return still with keTR_ABORTED
///        if(AnErrorOccuredSomewhere())
///        {
///            Trace("An internal error condition is occurred. The task is terminating.", keDCTRACE_ALL);
///            return keTR_ABORTED;
///        }
/// 
///        // Let's output the last log in our task.
///        // Here we call LogMessage() with keDCLOG_PASS or keDCLOG_FAIL, but in case of this message
///        // you may choose to output with keDCLOG_ALL. 
///        // You are to choose filtering options for your logs and traces.
///        LogMessage("\nThe task finished with result - ", keDCLOG_ALL); 
///        if(retValue == keTR_PASSED)
///        {
///            LogMessage("PASSED\n", keDCLOG_PASS);
///        }
///        else
///        {
///            LogMessage("FAILED\n", keDCLOG_FAIL);
///        }
/// 
///        // retValue is keTR_PASSED if we had no failures, or keTR_FAILED otherwise.
///        return retValue;
///     }
/// \endcode
///
/// \par
/// The possible log output for this task is shown below. My comments are 
/// inserted in \b << \b .. \b >> blocks. To make the case more interesting
/// the result is shown as if the User had chosen \b Loop \b on \b FAIL from SMC Run options
/// and all log and trace outputs are enabled.
/// \code
///  Hello! "My first task" starts running! Cool!
///  Starting "My first task"...
///  17:15:19 Starting for Module 0, Slot 0     << time added as a result of keLF_AddTimeStamp flag >>
///  The result of measurement A is PASSED
/// 
///  << The both dialogs should have appeared here >>
///  << If run for multiple targets or repeated the second dialog should have appeared only the first time >>
/// 
///  You have answered NO on dummy one-time question
///  Starting testing B registers.
///  _________________________________________ 
///  Group#| Reg1 | Reg2 | Reg3 | Reg4 | Reg5 |
///  ------|------|------|------|------|------|
///      1 | pass | pass | pass | pass | pass |
///      2 | pass | pass | pass | pass | pass |
///      3 | pass | pass | FAIL | pass | pass |
///      3 | pass | pass | pass | pass | pass |  << repeated because of the "Loop on FAIL" run option >>
///      4 | pass | pass | pass | pass | pass |
///      5 | pass | pass | pass | pass | pass |
///  
///  _________________________________________ 
///  Group#| Reg1 | Reg2 | Reg3 | Reg4 | Reg5 |  << the header is repeated after each 6 line of output >>
///  ------|------|------|------|------|------|
///      6 | pass | FAIL | pass | pass | pass |
///      6 | pass | pass | pass | pass | pass |
///      7 | pass | pass | pass | pass | pass |
///      8 | pass | pass | pass | pass | pass |
///      9 | FAIL | pass | pass | pass | pass |
///      9 | pass | pass | pass | pass | pass |
///  
///  _________________________________________ 
///  Group#| Reg1 | Reg2 | Reg3 | Reg4 | Reg5 |
///  ------|------|------|------|------|------|
///     10 | pass | pass | pass | pass | pass |
///     11 | pass | pass | pass | pass | FAIL |
///     11 | pass | pass | pass | pass | pass |
///     12 | pass | pass | pass | pass | pass |
///     13 | pass | pass | pass | pass | pass |
///     14 | pass | pass | pass | FAIL | pass |
///  
///  _________________________________________ 
///  Group#| Reg1 | Reg2 | Reg3 | Reg4 | Reg5 |
///  ------|------|------|------|------|------|
///     14 | pass | pass | pass | pass | pass |
///     15 | pass | pass | pass | pass | pass |
///     16 | pass | pass | pass | pass | pass |
///     17 | pass | pass | FAIL | pass | pass |
///     17 | pass | pass | pass | pass | pass |
///     18 | pass | pass | pass | pass | pass |
///  
///  _________________________________________ 
///  Group#| Reg1 | Reg2 | Reg3 | Reg4 | Reg5 |
///  ------|------|------|------|------|------|
///     19 | pass | pass | pass | pass | pass |
///     20 | pass | FAIL | pass | pass | pass |
///     20 | pass | pass | pass | pass | pass |
/// 
///  The task finished with result - FAILED
/// 
///  >>> SMC: >>> 17:15:23 Task Finished - "My first task"   Result: FAILED
///  
///  
///
///  = SMC ========= S U M M A R Y   R E P O R T =======================================================================
///     ( All channels selected )
///  
///                                           #      T  A  S  K  S    #      M E A S U R E M E N T S      #  TOTAL TIME  |
///                                           # TOTAL |PASSED |FAILED #   TOTAL   |   PASSED  |   FAILED  # TAKEN (h:m:s)|
///   ----------------------------------------#-------+-------+-------#-----------+-----------+-----------#--------------|
///   1) M0:S0  My first task                 #     1 |       |FAILED #        28 |        21 |         7 # 00:00:03.914 |
///   ========================================#=======================#===================================#==============|
///   TOTAL RESULTS:                          #     1 |     0 |     1 #                                   # 00:00:03.914 |
///  
/// \endcode
///   
/// \par
/// The function body looks too complex. In real jobs you may want to divide it to subfunctions. Let's stress
/// the most important points here.\n
/// Please, follow the flow control protocol. A lot of running options offered by SMC to the User
/// depends on that. It means just correct usage of CTaskBase::ReportMsrmntResult() and 
/// CTaskBase::CheckState() functions and proper reaction on returned values.
/// If by some reason your task doesn't support flow control protocol, let SMC know about it by calling
/// DisableFlowControl() from registerTask() function. In this case SMC will be able at least let the User
/// know that run options are disabled for the task.\n
/// We have cases when old tests, which were previously implemented as separate executables had to be 
/// quickly modified to be invoked in SMC libraries. This was done by minimal modifications included 
/// just replacing output functions with SMC log output methods and moving their main() function to runTask(). 
/// No SMC running option works with such tasks.
///   
///   
/// \anchor step4
/// \par Example for Parallel Task
/// \par
/// In the previous example we assumed that our task works with a single board during each call.
/// To process several boards of the same type in different slots this task should be called 
/// for each board separately. For those cases when it is more convenient to test all installed 
/// boards (of the same type!) during one call (we call this tasks parallel) SMC provides 
/// the way described in the following example.
/// \par
/// We will consider here only the simplest example making just one measurement and use minimal log output.
/// We have had enough of it in the previous example and will focus here only in parallel task features. 
/// They include the way to find out which boards are selected for our task to run and the way of 
/// returning the results which boards have failed and which have not.
/// We will use STargetLocation structure for that.
/// \code
///    int MyParallelTask::runTask()
///    {
///         STargetLocation* parrBoardPtrs;
///         int nBoardsSelected;
/// 
///         if(!GetAllTargetsLocation(&nBoardsSelected, &parrBoardPtrs))
///         {
///              Trace("Was not able to get selected targets.\n", keDCTRACE_ALL);
///              return keTR_ABORTED;
///         }
/// 
///         // Now 'nBoardsSelected' contains the number of selected boards
///         // and 'parrBoardPtrs' contains an array of 'nBoardsSelected' pointers to 
///         // STargetLocation objects. One for each selected board.
///         int i;
///         teDcState ret;
///         teTaskResult msrmntResult;
///         STargetLocation* pBoard;
/// 
///         for(i = 0;   i < nBoardsSelected;   i++)
///         {
///             // browse by all boards
///             pBoard = parrBoardPtrs + i;
/// 
///             // Now for i-th board we know its module and slot from 'moduleID' and 'slotID'
///             // members of its STargetLocation object.
/// 
///             // FIRST OF ALL before proceeding with our task let's call module switching routine
///             // which will provide correct switching procedure. If module change has not took place
///             // this will do nothing. So, is better to call it each time we switch to a new board.
///             ProcessModuleChange(pBoard->moduleID);
/// 
///             // Now make our measurement following flow control protocol the same way as above
///             do
///             {
///                 // Let's not waste your attention by outputting any logs...
/// 
///                 if(CheckRegisterC(pBoard->moduleID, pBoard->slotID))
///                     msrmntResult = keTR_PASSED;
///                 else
///                     msrmntResult = keTR_FAILED;
/// 
///                 ret = ReportMsrmntResult(msrmntResult);
/// 
///             } while(ret == keCMD_REPEAT_MEASUREMENT);
/// 
///             // For each board we have to put the result of our job in 'result' member.
///             // Since we are doing just a single measurement for each board in our example
///             // it depends only from it. So, let's do it now.
///             // BTW, it is also ok to put keTR_ABORTED result here if something happens during 
///             // the processing of this board, which makes difficult to choose whether to 
///             // set pass or fail as a result.
///             pBoard->result = msrmntResult;
/// 
///             // Now let's check if we have no termination request
///             if(ret == keCMD_MAX_FAIL)
///             {
///                 // Currently this does not work well for parallel task, because there is no way
///                 // to reset number of failures as well as to collect statistics for each board.
///                 // All intermediate measurements statistics for all boards will be assigned
///                 // to the first selected board.
///                 // Here the number of fails can be reached by accumulating fails from other boards too.
///                 // this question should be considered and solved somehow in the future.
///                 // Currently we would just assign FAILED result to current board.
///                 pBoard->result = keTR_FAILED;
///             }
///             else if(ret == keCMD_STOP)
///             {
///                 Trace("Terminated by request...\n", keDCTRACE_TERSE);
///                 return keTR_ABORTED;
///             }
///          
///             // We finished with this board and ready to switch to the next one.
///         }
/// 
///         // We are done. All boards have been processed and the results are set into 'result'
///         // member of their STargetLocation objects.
///         // The task should do no cleanup of boards array - SMC has created it, SMC will take care of it.
/// 
///         // The only return value considered by SMC for parallel task is keTR_ABORTED.
///         // Pass or fail results SMC takes from boards array. 
///         // So, we  may return here keTR_PASSED or keTR_FAILED whichever you like. Only NOT keTR_ABORTED!
/// 
///         return keTR_PASSED; // or keTR_FAILED. Anything except keTR_ABORTED!
///    }
/// \endcode
/// 
/// \par
/// Important! At the beginning of task session SMC is unaware about which tasks are parallel and which not.
/// Normally it calls runTask() of each selected task for each selected instrument separately. 
/// As soon as SMC gets GetAllTargetsLocation() call from a task during the first call 
/// it considers the task as parallel and treats differently. The task will not be called again for 
/// other selected boards. SMC assumes that all selected boards have already been processed during
/// the first call. SMC will also ignore any value returned from runTask() except keTR_ABORTED, 
/// because it gets the passed/failed results by alternate way.
/// 
/// \par
/// Never call \b GetAllTargetsLocations() from non-parallel tasks!
/// 
/// \anchor step5
/// \par Example for Per-Channel Task
/// \par
/// SMC allows the user to select a subset of channels to test. Here we will see how tasks
/// which are going to work with selected channels can get/set necessary information.
/// \par
/// We will go simple again and have only one measurement for each channel with minimal log output.
/// About general task result we will declare it in this example as passed only if all channel tests pass. 
/// \code
///    int MyPerChannelTask::runTask()
///    {
///        int module, slot;
///        if(!GetTargetLocation(&module, &slot))
///        {
///            Trace("Failed to receive target location\n", keDCTRACE_ALL);
///            return keTR_ABORTED;
///        }
/// 
///        bool bAllChannels = false;
///        teTaskResult result;
///        teTaskResult retValue = keTR_PASSED;
///        teDcState ret;
///
///        int idChannel = GetFirstSelectedChannelID();
///        if(idChannel < 0)
///        {
///            // if idChannel is negative this should be interpreted as "all channels are selected"
///            // SMC doesn't know total number of channels for each board, that's why when the User
///            // selects "All" -1 is returned instead of actual total number of channels
///            idChannel = 0;
///            bAllChannels = true;
///        }
///
///        // Suppose our target board is DPin96. Then we know that it has 96 channels total
///        // Iterate by all selected channels. However, let's secure ourselves in case the User 
///        // entered invalid selection (SMC has not enough information to verify it)
///        // We will check that idChannel doesn't exceed 96.
///        while(idChannel >= 0   &&   idChannel < 96)
///        {
///             // do your measurements or whatever. 
///             // Suppose we have a CheckChannelD() function defined for that.
/// 
///             do
///             {
///                 if(CheckChannelD(module, slot, idChannel))
///                     result = keTR_PASSED;
///                 else
///                 {
///                     result = keTR_FAILED;
///                     retValue = keTR_FAILED;
///                 }
/// 
///                 ret = ReportMsrmntResult(result);
/// 
///             } while(ret == keCMD_REPEAT_MEASUREMENT);
///
///            // Set measurement result keTR_PASSED  or  keTR_FAILED  in 'result' variable;
///            // and report to SMC about it for creating per-channel statistics data
///            SetChannelResult(result, idChannel);
///
///            // ATTENTION! For multitarget (parallel) tasks we will have to set also 
///            // module/slot for an instrument we are currently working on:
///            //         SetChannelResult(result, idChannel, module, slot);
///            // For non-parallel task this is not necessary. Since it works on a single
///            // board per run SMC will determine the module/slot itself.
///
///            // Check if the task is being terminated
///            if(ret == keCMD_MAX_FAIL)
///            {
///                // Here we have the same underdevelopment problem for this feature as for Parallel task.
///                // Let's just return with keTR_FAILED and skip testing other channels.
///                // Since in this example we are making just one measurement per channel
///                // we already have called SetChannelResult() for this channel.
///                // Else if we are in the middle of making measurements for current channel
///                // it might be necessary to call it here:
///                     // SetChannelResult(result, idChannel);
///                return keTR_FAILED;
///            }
///            else if(ret == keCMD_STOP)
///            {
///                Trace("Terminated by request...\n", keDCTRACE_TERSE);
///                return keTR_ABORTED;
///            }
///
///            // Set idChannel to next selected channel
///            if(bAllChannels)
///                idChannel++;
///            else
///                idChannel = GetNextSelectedChannelID(idChannel);
/// 
///            // and loop again till last selected channel
///        }
///
///        return retValue;
///    }
/// \endcode
///
/// 
/// \anchor step6
/// \par Exmple of task, which does not support flow control
/// It is highly discouraged not to suport flow control protocol when you write a new task.
/// However there are special cases when adding flow control modifications is not posible.
/// 
/// \par
/// Part of existing tasks come from times when there was no SMC. Most of them originally were
/// implemented as a separate executable. We needed to adapt these existing tasks and gather into
/// SMC task libraries in a short time. Adding flow control supporting code to them was not trivial.
/// The minimal dapting modifications included just tranfering a code from their \e main() body 
/// to a runTask() function of a wrapper class created for them and adding as less modifications as 
/// possible to replace console output with SMC log output functions. Hope we are not going to meet 
/// such situation again.
/// 
/// \par
/// Another similar case is if we have to call some external (possibly even 3rd party) executable or 
/// system script as a task. Of course we have no chance to customize it for SMC usage and supporting
/// flow control protocl is not possible.
/// 
/// \par
/// So, if we need to do this we still have to create a separate CTasBase-derived interface class
/// for this task and override registerTask() and runTask() functions.
/// 
/// \par
/// SMC iterface has special \e CallExternalAPI() method to run this external code. 
/// Here is an example. Suppose we have to call external "myPath\myExec" executable
/// and give it our module/slot as command line parameters.
/// \code
///    int MyCallExternalExecutableTask::runTask()
///    {
///        int module, slot;
///        if(!GetTargetLocation(&module, &slot))
///        {
///            Trace("Failed to receive target location\n", keDCTRACE_ALL);
///            return keTR_ABORTED;
///        }
///
///        // Now let's construct the command line call we are going to run
///        char buf[256];
///        sprintf(buf, "myPath\myExec module:%d slot:%d", module, slot);
///
///
///        // We are going to execute it with CTaskBase::CallExternalAPI() method.
///        // It provides stdout and stderr redirection to SMC log output window.
///        // We also have to tell SMC which system returned value should be interpreted
///        // as passed. Suppose we are all right with the test if the executable terminetes with 0.
///
///        Trace("Executing ", keDCTRACE_ALL);
///        Trace(buf, keDCTRACE_ALL);
///        Trace("\n\n", keDCTRACE_ALL);
/// 
///        teTaskResult result = CallExternalAPI(buf, 0);
///
///        Trace("Execution result: ", keDCTRACE_ALL);
///        switch(result)
///        {
///            case keTR_PASSED:  Trace("PASSED\n" , keDCTRACE_ALL);
///                               break;
/// 
///            case keTR_FAILED:  Trace("FAILED\n" , keDCTRACE_ALL);
///                               break;
/// 
///            case keTR_ABORTED: Trace("Problems with calling a \"" , keDCTRACE_ALL);
///                               Trace(buf , keDCTRACE_ALL);
///                               Trace("\" command" , keDCTRACE_ALL);
///                               break;
/// 
///            default:           // We never expect to get here
///                               Trace("Does impossible things happen?\n" , keDCTRACE_ALL);
///        }
/// 
///        return result;
///    }
/// \endcode
/// 
/// \par
/// Usually with such tasks we will call CTaskBase::DisableFlowControl() in \e the registerTask() 
/// function. If we do not, SMC will provide only \e 'Stop' feature by simply killing the executing 
/// process. So, if you decide to do so make sure it is not going to trouble tester hardware.
/// 
/// \n\n.
/// 

///
/// \page pgLib Assembling tasks into .so library
/// 
/// \par Overview
/// This section guides through steps necessary to make \a MyTask example from 
/// \ref pgTaskManual1 "Creating Task Code" page
/// ready to run from SMC. They include\n
///     - \ref lib1 "Create an SMC task library"
///     - \ref lib2 "Add a task to the library"
///     - \ref lib3 "Add a task to the Task Hierarchy Definition File"
/// 
/// \anchor lib1 
/// \par Creating an SMC task library.
/// 
/// \par
/// To create an SMC task library do the following steps.
/// \par 
/// \b 1. \b Create \b a \b makefile
/// \par
/// Create a makefile for making .so library from your files. Follow the \ref refNaming "Naming conventions" for library name and make it created in \e $DMD/lib.\n
/// Add \e $DMD/include/dc and \e $DMD/include/common to include paths
/// 
/// \par
/// \b 2. \b Add \b $DMD/src/diags/common/dcIinterface.cpp \b file \b to \b sources \b in \b the \b makefile.
/// \par
/// Attention! Do not make any modifications to this file. Include it \e as \e is.
/// 
/// \par
/// \b 3. \b Create \b and \b add \b a \b library \b initialization \b file
/// \par
/// Let's call it for our example \e initMySMCLib.cpp. It should have the following content for the beginning:
/// \code
///     #include <string>
///     #include "CTaskBase.h"
///
///     const char* dcexport_szLibName = "My sample SMC tasks library";
///
///     const char* dcexport_szLibVersion = "1.0";
///
/// 
///     bool OnLibraryLoad()
///     {
///         // task objects will be added here
///         return true;
///     }
///
///     void OnLibraryUnload()
///     {
///         // TODO: Do any data clean up here if you need any.
///     }
/// \endcode
/// IMPORTANT! Do not change the names for variables and functions. Use what is given above \e as \e is.
/// They are used from preload code in dcInterface.cpp file.\n 
/// Put short description of your library in \b dcexport_szLibName variable. 
/// It will be shown to the User in the GUI.\n
/// Keep track of your library versionning in \b dcexport_szLibVersion variable the way you like.
/// It will be possible to see in the GUI. \n
/// We will return to \b OnLibraryLoad() and \b OnLibraryUnload() functions later when adding the tasks.\n\n
/// 
/// \par
/// \b 4. \b Add \b the \b tasks \b to \b the \b library.
/// \par
/// And the last step in creating the library is adding tasks (SMC interfaces) to it.
/// \n\n.
/// 
///
/// 
/// \anchor lib2
/// \par Adding a task to the library
/// 
/// \par
/// \b 1. \b Implement \b an \b interface \b for \b the \b task
/// \par
/// Create definition and implementation code of CTaskBase derived interface for your task as described \ref pgTaskManual1 "here".
/// 
/// \par
/// \b 2. \b Include \b implementation \b .cpp \b file \b in \b library \b makefile
/// 
/// \par
/// \b 3. \b Add \b the \b task \b to \b the \b library \b task \b list
/// \par
/// Do by making the following modifications in your library initialization file 
/// (in our example \e initMySMCLib.cpp)\n
/// Include the header file with your task interface class definition:
/// \code
///     #include "MyTask.h"
/// \endcode
/// Add the following line into \b OnLibraryLoad() function:
/// \code
///     AddTask(new MyTask);
/// \endcode
/// Do not bother about deleting this object. Special interface code from dcInterface.cpp will take care about it. 
/// 
/// \par
/// Add this way as many tasks as you need to your library.
/// \n\n.
/// 
/// \anchor lib3
/// \par Adding a task to the Task Hierarchy Definition File
/// \par
/// Open \e $DMD/sys/dcTaskTree.xml file for editing. \n
/// Decide the right place for your task in the hierarchy. Create a new branch if necessary. \n
/// insert a new node for your task as following.
/// \code
///     <task name="My first task"/>
/// \endcode
/// \b Important! The name should \e exactly match the name given in task's \ref step2 "registerTask()" function!\n
/// You may also set an attribute to your task for filtering possibility in the GUI. An attribute 
/// set for parent node is propagated to children.
/// \code
///     <node name="My Parent Node">
///         <attribute name="Phase" value="engineering">
///         <task name="First child task"/>
///         . . .
///         <task name="Last child task"/>
///     </node>
/// \endcode
/// In this example an attribute set for "My Parent Node" will be propagated for all child tasks.\n
/// An attribute can be set to the task also individually:
/// \code
///     <task name="My first task">
///         <attribute name="Phase" value="production"/>
///     </task>
/// \endcode
/// Any number of attributes can be set. More than one value can be set to the same attribute 
/// (i.e. with the same name) of the task or parent node.
/// \n\n.
/// \par Here you are! The task is now ready to use from SMC.
/// 



/////////////////////////////////////////////////////////////////////////
/// \page pgFAQ Frequently Asked Questions
/// 
/// \section secFAQ Questions list:
/// 
/// \par
/// - 1. \ref Q1 "I've created a new task and succesfully added it to the library, but SMC doesn't show it when I select appropriate target."
/// - 2. \ref Q2 "Do I need to write all my task code in runTask() body?"
/// - 3. \ref Q3 "Do I have to call DisableFlowControl() if I implement the flow control only partially?"
/// - 4. \ref Q4 "What will happen if I don't call these task flow control functions and don't call DisableFlowControl() from registerTask()?" \n
/// - 5. \ref Q5 "I need my task class be initialized by calling the constructor. Where can I do it from to provide initialization parameters?" \n
/// - 6. \ref Q6 "I already have a class which implements my test. I don't want to derive it from CTaskBase class." \n
/// - 7. \ref Q7 "What should I do to provide a customer with an update patch of my SMC task library?" \n
/// - 8. \ref Q8 "How can I make my task available to run only depending on some conditions?" \n
/// - 9. \ref Q9 "Why not to make dcInterface.cpp file a library and use it instead of adding it to the project?" \n
/// - 10. \ref Q10 "Some of log outputs of my task do not appear in SMC log window while others do." \n
/// \par 
/// 
/// \anchor Q1 \par 1. I've created a new task and succesfully added it to the library, but SMC doesn't show it when I select appropriate target.
/// Check the following:
/// - Check if you didn't forget to \ref lib2 "call AddTask()" for your task in \e OnLibraryLoad() function of your SMC library.
/// - Check if you didn't forget to \ref lib3 "add the name of your task to Task Hierarchy Definition File" (\e $DMD/sys/dcTaskTree.xml) 
/// and that entry there exactly matches the name what you have used in \e Register() call from \ref step2 "registerTask()" body.
/// - Check in \e registerTask() functions if you have declared the target you are looking your task under in SMC.
/// - Check from SMC options if it uses the library path and Task Hierarhy Definition File to what you are expected.
/// - Check if your task is not filtered from \e View->FilterTasks... menu.
/// - Finally run SMC again and check if there are no error messages concerning loading your task from the library.
/// \n
///
/// \anchor Q2 \par 2. Do I need to write all my task code in runTask() body?
/// Of course not. You can distribute the code to the other functions and call them from runTask() body. 
/// If necessary you can pass to different functions 'this' pointer to SMC interface class as a parameter to interact
/// with SMC from these functions.
///
/// \anchor Q3 \par 3. Do I have to call DisableFlowControl() if I implement the flow control only partially?
/// First of all it is strongly disadvised to support it partially. Following the protocol 'partially'
/// means that the task will behave 'partially' as the User expects by selecting run options.\n 
/// Then, calling DisableFlowControl() for tasks which do use flow control functions can cause instability
/// in SMC.
/// 
/// \anchor Q4 \par 4. What will happen if I don't call these task flow control functions and don't call DisableFlowControl() from registerTask()?
/// If you do not call ReportMsrmntResult() nor CheckState() functions and not follow flow control support 
/// protocol the various conditional, looping and pause/continue/stop features will not work if chosen by the User.
/// If SMC is informed that task does not support these features by receiving DisableFlowControl() during
/// registerTask() call it will warn the user by disabling appropriate options and during run of this task.
/// Otherwise the User may get confused why the task does not flow the way he chose for it.
/// 
/// \anchor Q5 \par 5. I need my task class be initialized by calling the constructor. Where can I do it from to provide initialization parameters?
/// In such situation you better not modify the constructor of CTaskBase-derived class not to make 
/// complex customisation of SMC code specially for your task. The interface instances for all
/// tasks are created when SMC loads the library and destroyed when SMC is closed. 
/// Besides it might be not the best idea to initialize your task object at the creating moment (i.e. as soon as you run SMC) 
/// and keep it in memory. Have also in mind that you might want to reset initialization data each 
/// time your task is called by SMC again.
/// \n\n
/// Instead it is better to provide a separate Initialize() function which you will call from runTask() body.
/// \n\n
/// Or you may find it more convenient to implement your task in a separate class and
/// create an object from the runTask() function. \n
/// See the example in the question \ref Q6 "I already have a class doing my test. I don't want to derive it from CTaskBase class.".
/// 
/// \anchor Q6 \par 6. I already have a class doing my test. I don't want to derive it from CTaskBase class.
/// All right! Nothing is easier! Suppose you have class called \e MyTaskImplementation. Just create 
/// a separate CTaskBase-derived interface class. Let's call it \e ISmcMyTask. 
/// \code
///     // Create separate interface class. We'll use just minimal implementation.
///     // In most cases this is going to be all you really need.
///     class ISmcMyTask : public CTaskBase
///     {
///       public:
///          ISmcMyTask() {}
///          ~ISmcMyTask() {}
/// 
///       // Overridden
///       void registerTask();
///       int runTask();
///     };
/// \endcode
/// Introduce your task properly in ISMCmyTask::registerTask() function. (We will skip this since 
/// there is nothing particular here).\n\n
/// Add a pointer to CTaskBase interface to your MyTaskImplementation class and initialize it from the constructor.
/// \code
///     class MyTaskImplementation
///     {
///         . . .
/// 
///         // Add a pointer to CTaskBase class (or derived ISmcMyTask, in our case there is 
///         // no difference, since we have used minimal implementation.).
///         CTaskBase* m_pISmc;
/// 
///         . . .
/// 
///         // And add initialization of it to your constructor
///         MyTaskImplementation(CTaskBase* pISmc, ...);
///         
///     };
/// 
/// 
///     MyTaskImplementation::MyTaskImplementation(CTaskBase* pISmc, ...)
///     {
///          m_pISmc = pISmc;
///          . . .
///     }
///\endcode
/// Now you can use 'm_pISmc' from your member functions to request data from SMC and output 
/// your logs to.\n\n
/// Then create simply create and initialize MyTaskImplementation object from runTask()
/// \code
///     int ISmcMyTask::runTask()
///     {
///         // Get data necessary to initialize your task. 
///         // Some of them you will possibly get from SMC using different Get...() methods
///         .  .  .
/// 
///         // Create your MyTaskImplementation object when you are ready
///         MyTaskImplementation myTask(this, ...);
/// 
///         // Use your myTask object to run the task 
/// 
///         .  .  .
///     }
/// \endcode
/// Now you can use your object for running the task and interact with SMC from your 
/// \e MyTaskImplementation member functions by using \e MyTaskImplementation::m_pISmc pointer to 
/// the interface.
/// \n\n
/// Please keep following flow control support protocol while implementing the task.
/// 
/// \anchor Q7 \par 7. What should I do to provide a customer with an update patch of my SMC task library?
/// Just replace at customer side your SMC task library with the new one. It is quite enough unless
/// the new library uses some newly added SMC interface methods, which customer's older version of SMC
/// does not have. In this case SMC executable should be replaced too.\n
/// SMC keeps full backwards compatibility.
/// 
/// \anchor Q8 \par 8. How can I make my task available to run only depending on some conditions?
/// If you can check these conditions from \e registerTask() function and decide not to make
/// your task available to run you can do it right from there.
/// If you don't call \e Register() or \e DeclareTargetType() the task will not appear in SMC. However,
/// since the task is still listed in the Task Hierarchy Definition File (dcTaskTree.xml) SMC
/// will show warning to the User that the task was not found among succesfully loaded tasks. 
/// So, it might be better to register the task as usual and then call CTaskBase::DisableTask() 
/// for itself.\n
/// 
/// \anchor Q9 \par 9. Why not to make dcInterface.cpp file a library and use it instead of adding it to the project?
/// Because the code there references the variables and functions with the same name which should 
/// have different values and contents for each SMC library. Adding it to the project as a library
/// would cause them to conflict with each other.
/// 
/// \anchor Q10 \par 10. Some of log outputs of my task do not appear in SMC log window while others do.
/// Most probably they are filtered. Check the state of log and trace filters in \e Log \e Output part of SMC options.
/// 
