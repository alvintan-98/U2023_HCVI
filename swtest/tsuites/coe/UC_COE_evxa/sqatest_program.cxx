//////////////////////////////////////////////////////////////////////
//             Copyright 1999, LTX Corporation, Westwood, MA
//
// 
// evxa_basic_program.cxx  --  	This program will demonstrate the basic
//                          	features of the EVXA library, performing
//                          	useful operations using the different classes
//                          	that are provided in the library.
//
//
//
//  In order to compile and link this program, use the evxa_makefile
//  in this directory. You can use the following command.
//
//          make -f evxa_makefile
//
//  If run without any arguments, e.g.,  evxa_test.sh , it will connect to
//  username_sim and head 1.
//
//
//  Revision History:
//
//  99-07-28  Pal        Created
//  00-10-31  Rob Deming Added more functions to be tested
//////////////////////////////////////////////////////////////////////

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <pwd.h>

#include "evxa/EVXA.hxx"
#include "evxa/TesterConnection.hxx"
#include "evxa/TestheadConnection.hxx"
#include "evxa/ProgramControl.hxx"
#include "evxa/StateNotification.hxx" 
#include "evxa/EVX_Types.hxx"
#include "evxa/EVX_Streams.hxx"
#include "evxa/EVXA_Structs.hxx"
#include "mtplib/evx_typedefs.hxx"


void parseArgs(int argc, char **argv);
void setDefaults();

const int SIZE = 1024;

char testerName[SIZE];
int head;
int timeout;
char programName[SIZE];


int main(int argc, char **argv)
    {
    setDefaults();
    parseArgs(argc, argv);

    // Create a connection to a tester.
    TesterConnection tester(testerName, timeout);
    if (tester.getStatus() != EVXA::OK)
        {
        fprintf(stdout, "\n");
        fprintf(stderr, "Error in TesterConnection constructor:\n%s\n",
                tester.getStatusBuffer());
        exit(1);
        }
    // Create a connection to Testhead.
    TestheadConnection testHead(testerName, head, timeout);
    if (testHead.getStatus() != EVXA::OK)
        {
        fprintf(stdout, "\n");
        fprintf(stderr, "Error in TestheadConnection constructor:\n%s\n",
                testHead.getStatusBuffer());
       exit(1);
       }
    // Create a ProgramControl object.
    ProgramControl prog(testHead);
    if (prog.getStatus() != EVXA::OK)
        {
        fprintf(stdout, "\n");
        fprintf(stderr, "Error in ProgramControl constructor:\n%s\n",
                prog.getStatusBuffer());
       exit(1);
       }
    
    fprintf(stdout, "\n");
    fprintf(stdout, "Tester: %s\n", tester.getName());

    // Print out the software and tester revisions.
    const int getVNum = 1;
    fprintf(stdout, "\n");
    fprintf(stdout, "Software Revision:\t%s\n", EVXA::getRevision(getVNum));
    fprintf(stdout, "Tester Revision:\t%s\n", tester.getTesterRevision(getVNum));

    // Load a program
    system("/ltx/com/cex -c load mv_new.eva");

    // Get the User Info.
    fprintf(stdout, "\n");
    fprintf(stdout, "User Info for head 1:\n");
    fprintf(stdout, "---------------------\n");
    fprintf(stdout, "%s\n", tester.getUserInfo(1));
    

    // Get/Set Break
    fprintf(stdout, "\n");
    fprintf(stdout, "Get/Set Break:\n");
    fprintf(stdout, "------------\n");
    
    fprintf(stdout, "Break value = %d\n", prog.getBreak());
    fprintf(stdout, "Change break value to = %d\n", EVX_FilterFail );
    prog.setBreak(EVX_FilterFail);
    if (prog.getBreak() == EVX_FilterFail)
    	fprintf(stdout, "Set break was successfully changed.\n");
    else
    	fprintf(stdout, "Set break failed.\n");
    fprintf(stdout, "Setting break to value = %d\n", EVX_FilterOff );
    prog.setBreak(EVX_FilterOff);
    if (prog.getBreak() == EVX_FilterOff)
    	fprintf(stdout, "Set break was successfully changed.\n");
    else
    	fprintf(stdout, "Set break failed.\n");
    
    // Get/Set Comments
    fprintf(stdout, "\n");
    fprintf(stdout, "Get/Set Comments:\n");
    fprintf(stdout, "-------------------\n");

    fprintf(stdout, "Comments = %s\n", prog.getComments(EVX_CommentProgramComment));
    fprintf(stdout, "Setting comments to \"This is a Test\"\n");
    prog.setComments(EVX_CommentProgramComment, "This is a Test");
    fprintf(stdout, "Comments = %s\n", prog.getComments(EVX_CommentProgramComment));
    fprintf(stdout, "Resetting comments.\n");
    prog.setComments(EVX_CommentProgramComment, "");
    fprintf(stdout, "Comments = %s\n", prog.getComments(EVX_CommentProgramComment));

    // Counters
    fprintf(stdout, "\n");
    fprintf(stdout, "Counters:\n");
    fprintf(stdout, "----------\n");
    
    fprintf(stdout, "Number of counters = %d\n", prog.getNumberCounters());
    fprintf(stdout, "Value of Counter 1 = %d\n", prog.getCounterValue(1));
    fprintf(stdout, "Setting counter 1 to 20.\n");
    prog.setCounterValue(1, 20);
    fprintf(stdout, "Value of Counter 1 = %d.\n", prog.getCounterValue(1));
    fprintf(stdout, "Resetting all counters.\n");
    prog.resetAllCounters();
    fprintf(stdout, "Value of Counter 1 = %d\n", prog.getCounterValue(1));

    // Lot info
    fprintf(stdout, "\n");
    fprintf(stdout, "Get/Set Lot info:\n");
    fprintf(stdout, "------------------\n");

    fprintf(stdout, "Get lot information = %s\n", prog.getLotInformation(EVX_LotDevice));
    fprintf(stdout, "Setting lot info to \"This is a Test\"\n");
    prog.setLotInformation(EVX_LotDevice, "This is a Test");
    fprintf(stdout, "Get lot information = %s\n", prog.getLotInformation(EVX_LotDevice));
    fprintf(stdout, "Resetting lot information.\n");
    prog.resetAllLotInformation();
    prog.setLotInformation(EVX_LotDevice, "");
    fprintf(stdout, "Get lot information = %s\n", prog.getLotInformation(EVX_LotDevice));

    // Performance
    fprintf(stdout, "\n");
    fprintf(stdout, "Get/Set Performance State:\n");
    fprintf(stdout, "---------------------------\n");

    fprintf(stdout, "Get performance state = %d\n", prog.getPerformanceState(EVX_PerformanceParameter));
    fprintf(stdout, "Setting performance state to 0\n");
    prog.setPerformanceState(EVX_PerformanceParameter, 0);
    fprintf(stdout, "Get performance state = %d\n", prog.getPerformanceState(EVX_PerformanceParameter));
    fprintf(stdout, "Resetting performance state.\n");
    prog.setPerformanceState(EVX_PerformanceParameter, 1);
    fprintf(stdout, "Get performance state = %d\n", prog.getPerformanceState(EVX_PerformanceParameter));
    fprintf(stdout, "Updating the performance state\n");
    if (prog.updatePerformance() == EVXA::OK)
	fprintf(stdout, "Performance state update is successful\n");
    else
	fprintf(stdout, "Performance state update was unsuccessful: %s\n", prog.getStatusBuffer());
    fprintf(stdout, "Get performance string = %s\n", prog.getPerformanceString(EVX_PerformanceProgramLoad));

    // isCadenceLoaded/is Envisionloaded?
    fprintf(stdout, "\n");
    fprintf(stdout, "isCadenceLoaded / isEnvisionLoaded:\n");
    fprintf(stdout, "--------------------------------------\n");
    fprintf(stdout, "Is Cadence Loaded? = %d\n", prog.isCadenceLoaded());
    fprintf(stdout, "Is Envision Loaded? = %d\n", prog.isEnvisionLoaded());
    fprintf(stdout, "Is Led Running? = %d\n", prog.isLedRunning());
    fprintf(stdout, "Is Envision Program Changed? = %d\n", prog.isEnvisionProgramChanged());
    fprintf(stdout, "Is Cadence Program Changed? = %d\n", prog.isCadenceProgramChanged());

    // Unload the program
    system("/ltx/com/cex -c unload");

    // Load a program
    system("/ltx/com/cex -c load evxa_simple.eva");

    fprintf(stdout, "Is Cadence Loaded? = %d\n", prog.isCadenceLoaded());
    fprintf(stdout, "Is Envision Loaded? = %d\n", prog.isEnvisionLoaded());
    fprintf(stdout, "Is Led Running? = %d\n", prog.isLedRunning());
    fprintf(stdout, "Is Program Running? = %d\n", prog.isProgramRunning());
    fprintf(stdout, "Is Envision Program Changed? = %d\n", prog.isEnvisionProgramChanged());
    fprintf(stdout, "Is Cadence Program Changed? = %d\n", prog.isCadenceProgramChanged());

    // EIM's
    fprintf(stdout, "\n");
    fprintf(stdout, "Eims:\n");
    fprintf(stdout, "-------\n");

    fprintf(stdout, "Number of EIM methods = %d\n", prog.getNumEimMethods());
    fprintf(stdout, "EIM method 4 = %s\n", prog.getEimMethod(4));
    fprintf(stdout, "Number of EIM objects = %d\n", prog.getNumEimObjects());
    fprintf(stdout, "EIM object 1 = %s\n", prog.getEimObject(0));
    fprintf(stdout, "Number of Current EIM methods = %d\n", prog.getNumCurrentEimMethods(prog.getEimObject(1)));
    fprintf(stdout, "EIM selected(not EIM method) = %s\n", prog.getEimSelected(prog.getEimObject(0),0));
    fprintf(stdout, "EIM current object  = %s\n", prog.getEimCurrentObject());
    fprintf(stdout, "Delete Eim Object 1.\n");
    prog.deleteEimObject(prog.getEimObject(0));
    fprintf(stdout, "EIM object 1 = %s\n", prog.getEimObject(0));

    // Unload the program
    system("/ltx/com/cex -c unload");

    // Load a program
    system("/ltx/com/cex -c load mv_new.eva");

    // Profiler
    fprintf(stdout, "\n");
    fprintf(stdout, "Profiler Test:\n");
    fprintf(stdout, "---------------\n");
    
    if (prog.profilerStart() == EVXA::OK)
    	fprintf(stdout, "Profiler was started correctly.\n");
    else
    	fprintf(stdout, "Profiler was not started correctly: %s\n", prog.getStatusBuffer());

    if (prog.profilerStop() == EVXA::OK)
    	fprintf(stdout, "Profiler was stopped correctly.\n");
    else
    	fprintf(stdout, "Profiler was not stopped: %s\n", prog.getStatusBuffer());

    if (prog.profilerTransfer("TempProfileName") == EVXA::OK)
    	fprintf(stdout, "Profiler was Transfered correctly.\n");
    else
    	fprintf(stdout, "Profiler was not transfered correctly: %s\n", prog.getStatusBuffer());

    if (prog.profilerReset() == EVXA::OK)
    	fprintf(stdout, "Profiler was reset.\n");
    else
    	fprintf(stdout, "Profiler was not reset: %s\n", prog.getStatusBuffer());

    // Profiler tpa state
    fprintf(stdout, "\n");
    fprintf(stdout, "Get/Set profile tpa state:\n");
    fprintf(stdout, "-------------------\n");

    static int tpaState = prog.getProfilerTpaState();
    fprintf(stdout, "Profiler starting tpa state = %d\n", tpaState);
    fprintf(stdout, "Changing tpa state to state 0\n");
    prog.setProfilerTpaState(0);
    fprintf(stdout, "Profiler new tpa state = %d\n", prog.getProfilerTpaState());
    fprintf(stdout, "Resetting the tpa state to %d\n", tpaState);
    prog.setProfilerTpaState(tpaState);
    fprintf(stdout, "Profiler resetted to state = %d\n", prog.getProfilerTpaState());

    // Profiler tc state
    fprintf(stdout, "\n");
    fprintf(stdout, "Get/Set profile tc state:\n");
    fprintf(stdout, "-------------------\n");

    static int tcState = prog.getProfilerTcState();
    fprintf(stdout, "Profiler starting tc state = %d\n", tcState);
    fprintf(stdout, "Changing tc state to state 0\n");
    prog.setProfilerTcState(0);
    fprintf(stdout, "Profiler new tc state = %d\n", prog.getProfilerTcState());
    fprintf(stdout, "Resetting the tc state to %d\n", tcState);
    prog.setProfilerTcState(tcState);
    fprintf(stdout, "Profiler resetted to state = %d\n", prog.getProfilerTcState());

    // Setting both with setProfileState
    fprintf(stdout, "\n");
    fprintf(stdout, "Set both profile tc/tpa state:\n");
    fprintf(stdout, "-------------------------------\n");
    
    fprintf(stdout, "Setting tpa state to 0, and tc state to 0\n");
    prog.setProfilerState(0,0);
    fprintf(stdout, "Profiler new tpa state = %d\n", prog.getProfilerTpaState());
    fprintf(stdout, "Profiler new tc state  = %d\n", prog.getProfilerTcState());
    fprintf(stdout, "resetting tpa state to %d, and tc state to %d\n",tpaState, tcState);
    prog.setProfilerState(tpaState, tcState);
    fprintf(stdout, "Profiler new tpa state = %d\n", prog.getProfilerTpaState());
    fprintf(stdout, "Profiler new tc state  = %d\n", prog.getProfilerTcState());

    // Profiler mode
    fprintf(stdout, "\n");
    fprintf(stdout, "Get/Set profile mode:\n");
    fprintf(stdout, "----------------------\n");

    static EVX_PROFILER_MODE pState = prog.getProfilerMode();
    fprintf(stdout, "Profiler starting mode = %d\n", pState);
    fprintf(stdout, "Changing mode to 1\n");
    prog.setProfilerMode(EVX_PROFILER_AUTOMATIC);
    fprintf(stdout, "Profiler new mode = %d\n", prog.getProfilerMode());
    fprintf(stdout, "Resetting the mode to %d\n", pState);
    prog.setProfilerMode(pState);
    fprintf(stdout, "Profiler resetted to mode = %d\n", prog.getProfilerMode());

    // Profiler name
    fprintf(stdout, "\n");
    fprintf(stdout, "Get/Set profile name:\n");
    fprintf(stdout, "----------------------\n");

    static const char *pName = "DefaultProfiler";
    fprintf(stdout, "Profiler starting name = %s\n", pName);
    fprintf(stdout, "Changing name to \"Happy Duck\"\n");
    prog.setProfilerName("Happy Duck");
    fprintf(stdout, "Profiler new name = %s\n", prog.getProfilerName());
    fprintf(stdout, "Resetting the name to %s\n", pName);
    prog.setProfilerName(pName);
    fprintf(stdout, "Profiler resetted to name = %s\n", prog.getProfilerName());

    // Freq
    fprintf(stdout, "\n");
    fprintf(stdout, "Get/Set Sample freq:\n");
    fprintf(stdout, "---------------------\n");

    static const char *sFreq = "1";
    fprintf(stdout, "Starting freq = %s\n", sFreq);
    fprintf(stdout, "Changing starting freq to \"2\"\n");
    prog.setSampleFreq("2");
    fprintf(stdout, "New freq = %s\n", prog.getSampleFreq());
    fprintf(stdout, "Resetting the freq to %s\n", sFreq);
    prog.setSampleFreq(sFreq);
    fprintf(stdout, "Freq resetted to = %s\n", prog.getSampleFreq());

    // Failcount
    fprintf(stdout, "\n");
    fprintf(stdout, "Get/Set failcount:\n");
    fprintf(stdout, "--------------------\n");

    static const char *fFail = "1";
    fprintf(stdout, "Starting function failcount = %s\n", fFail);
    fprintf(stdout, "Before fail count = %s\n", fFail);
    fprintf(stdout, "After fail count = %s\n", fFail);
    fprintf(stdout, "Changing function failcount to \"2\"\n");
    fprintf(stdout, "Changing before failcount to \"2\"\n");
    fprintf(stdout, "Changing after failcount to \"2\"\n");
    prog.setFunctionFailcount("2");
    prog.setBeforeFailcount("2");
    prog.setAfterFailcount("2");
    fprintf(stdout, "New function failcount = %s\n", prog.getFunctionFailcount());
    fprintf(stdout, "New before failcount = %s\n", prog.getBeforeFailcount());
    fprintf(stdout, "New after failcount = %s\n", prog.getAfterFailcount());
    fprintf(stdout, "Resetting function failcounts\n");
    prog.setFunctionFailcount(fFail);
    prog.setBeforeFailcount(fFail);
    prog.setAfterFailcount(fFail);
    fprintf(stdout, "Function failcount = %s\n", prog.getFunctionFailcount());
    fprintf(stdout, "Before failcount = %s\n", prog.getBeforeFailcount());
    fprintf(stdout, "After failcount = %s\n", prog.getAfterFailcount());

    // Data log
    fprintf(stdout, "\n");
    fprintf(stdout, "Default datalog:\n");
    fprintf(stdout, "-----------------\n");

    fprintf(stdout, "Get default datalog before = %d\n", prog.getDefaultDatalogBefore());
    fprintf(stdout, "Get default datalog = %d\n", prog.getDefaultDatalog());
    fprintf(stdout, "Set default datalog = 1\n");
    prog.setDefaultDatalog(EVXA::OFF, 1);
    fprintf(stdout, "Get default datalog = %d\n", prog.getDefaultDatalog());
    fprintf(stdout, "Get number of datalogs = %d\n", prog.getNumDatalogs());
    fprintf(stdout, "Get number of datalog formats = %d\n", prog.getNumDatalogs());
    fprintf(stdout, "Get datalog format = %d\n", prog.getNumDatalogFormats());
    fprintf(stdout, "Get datalog string = %s\n", prog.getDatalogFormat(1));
    fprintf(stdout, "Setting datalog string\n");
    if (prog.setDatalogString(1,1,"DatalogString") == EVXA::OK)
	fprintf(stdout, "Successful setting of datalog string\n");
    else
	fprintf(stdout, "Unsuccessful setting of datalog string: %s\n", prog.getStatusBuffer());
 
    // Window Id
    fprintf(stdout, "\n");
    fprintf(stdout, "Window Id:\n");
    fprintf(stdout, "-----------\n");

    fprintf(stdout, "Window Id = %ld\n", prog.getWindowId());
    fprintf(stdout, "Setting window Id = 2\n");
    prog.setWindowId(2);
    fprintf(stdout, "Window Id = %ld\n", prog.getWindowId());
    fprintf(stdout, "Restting window Id = 0\n");
    prog.setWindowId(0);
    fprintf(stdout, "Window Id = %ld\n", prog.getWindowId());
    

    // Testing Multisite
    fprintf(stdout, "\n");
    fprintf(stdout, "Multisite:\n");
    fprintf(stdout, "-----------\n");

    if (prog.setEndOfWafer() == EVXA::OK)
	fprintf(stdout, "Successful setting of end of wafer\n");
    else
	fprintf(stdout, "Unsuccessful setting of end of wafer: %s\n", prog.getStatusBuffer());

    if (prog.setStartOfWafer() == EVXA::OK)
	fprintf(stdout, "Successful setting of start of wafer\n");
    else
	fprintf(stdout, "Unsuccessful setting of start of wafer: %s\n", prog.getStatusBuffer());

    int numSSites = prog.getNumberOfSelectedSites();
    fprintf(stdout, "Number of slelected sites = %d\n", numSSites);
    int numLSites = prog.getNumberOfLoadedSites();
    fprintf(stdout, "Number of loaded sites = %d\n", numLSites);
    int *sSite = prog.getSelectedSites();
    fprintf(stdout, "Selected sites = ");
    int i;
    // Note: Site starts with 1, numSSites is the maximum site + 1
    for (i=1; i<numSSites; i++)
        {
        if (i != numSSites-1)
            fprintf(stdout, "%d, ", sSite[i]);
        else
            fprintf(stdout, "%d\n", sSite[i]);
        }
    int *lSite = prog.getLoadedSites();
    fprintf(stdout, "Loaded sites = ");
    for (i=1; i<numLSites; i++)
        {
        if (i != numLSites-1)
            fprintf(stdout, "%d, ", sSite[i]);
        else
            fprintf(stdout, "%d\n", sSite[i]);
        }
    
    // Testing ID
    fprintf(stdout, "\n");
    fprintf(stdout, "Id:\n");
    fprintf(stdout, "-----\n");
    
    fprintf(stdout, "Major id type = %d\n", prog.getMajorIdType());
    fprintf(stdout, "Minor id type  = %d\n", prog.getMinorIdType());
    
    fprintf(stdout, "Test id mode  = %d\n", prog.getTestIdMode());
    fprintf(stdout, "Set test id mode to 1\n");
    prog.setTestIdMode(EVX_Add);
    fprintf(stdout, "Test id mode  = %d\n", prog.getTestIdMode());
    fprintf(stdout, "resetting test id mode to 0\n");
    prog.setTestIdMode(EVX_Concat);
    fprintf(stdout, "Test id mode  = %d\n", prog.getTestIdMode());
    
    fprintf(stdout, "Test id = %s\n", prog.getTestId(EVX_TestIDConcatStr));     
    fprintf(stdout, "Set test id to 3:0\n");
    prog.setTestId(EVX_TestIDConcatStr, "3:0");
    fprintf(stdout, "Test id = %s\n", prog.getTestId(EVX_TestIDConcatStr));
    fprintf(stdout, "resetting test id to :\n");
    prog.setTestId(EVX_TestIDConcatStr, " : ");
    fprintf(stdout, "Test id = %s\n", prog.getTestId(EVX_TestIDConcatStr));
    
    fprintf(stdout, "Test id(int) = %d\n", prog.getTestIdInt(EVX_IntMajorID));
    fprintf(stdout, "Set test id(int) to 3.\n");
    prog.setTestIdInt(EVX_IntMajorID, 3);
    fprintf(stdout, "Test id(int) = %d\n", prog.getTestIdInt(EVX_IntMajorID));
    fprintf(stdout, "resetting test id(int) to 5\n");
    prog.setTestIdInt(EVX_IntMajorID, 5);
    fprintf(stdout, "Test id(int) = %d\n", prog.getTestIdInt(EVX_IntMajorID));
    
    fprintf(stdout, "\n");
    fprintf(stdout, "Get Tool Name:\n");
    fprintf(stdout, "---------------\n");
    fprintf(stdout, "Tool = %s\n", prog.getToolName(EVX_axis));
    fprintf(stdout, "Tool = %s\n", prog.getToolName(EVX_bin));
    fprintf(stdout, "Tool = %s\n", prog.getToolName(EVX_config));
    fprintf(stdout, "Tool = %s\n", prog.getToolName(EVX_dataviewer));
    fprintf(stdout, "Tool = %s\n", prog.getToolName(EVX_device));
    fprintf(stdout, "Tool = %s\n", prog.getToolName(EVX_error));
    fprintf(stdout, "Tool = %s\n", prog.getToolName(EVX_expr));
    fprintf(stdout, "Tool = %s\n", prog.getToolName(EVX_flow));
    fprintf(stdout, "Tool = %s\n", prog.getToolName(EVX_hardware));
    fprintf(stdout, "Tool = %s\n", prog.getToolName(EVX_levels));
    fprintf(stdout, "Tool = %s\n", prog.getToolName(EVX_log));
    fprintf(stdout, "Tool = %s\n", prog.getToolName(EVX_method));
    fprintf(stdout, "Tool = %s\n", prog.getToolName(EVX_microflow));
    fprintf(stdout, "Tool = %s\n", prog.getToolName(EVX_objectmanager));
    fprintf(stdout, "Tool = %s\n", prog.getToolName(EVX_operator));
    fprintf(stdout, "Tool = %s\n", prog.getToolName(EVX_pattern));
    fprintf(stdout, "Tool = %s\n", prog.getToolName(EVX_pattern_edit));
    fprintf(stdout, "Tool = %s\n", prog.getToolName(EVX_photo_edit));
    fprintf(stdout, "Tool = %s\n", prog.getToolName(EVX_plot_data));
    fprintf(stdout, "Tool = %s\n", prog.getToolName(EVX_plot_view2d));
    fprintf(stdout, "Tool = %s\n", prog.getToolName(EVX_pseq));
    fprintf(stdout, "Tool = %s\n", prog.getToolName(EVX_spec));
    fprintf(stdout, "Tool = %s\n", prog.getToolName(EVX_test));
    fprintf(stdout, "Tool = %s\n", prog.getToolName(EVX_trigger));
    fprintf(stdout, "Tool = %s\n", prog.getToolName(EVX_vary));
    fprintf(stdout, "Tool = %s\n", prog.getToolName(EVX_wf_capture));
    fprintf(stdout, "Tool = %s\n", prog.getToolName(EVX_wafer));
    fprintf(stdout, "Tool = %s\n", prog.getToolName(EVX_waveform));
    fprintf(stdout, "Tool = %s\n", prog.getToolName(EVX_wfcell));
    fprintf(stdout, "Tool = %s\n", prog.getToolName(EVX_pinstate));
    fprintf(stdout, "Tool = %s\n", prog.getToolName(EVX_margin));
    fprintf(stdout, "Tool = %s\n", prog.getToolName(EVX_expr_context));
    fprintf(stdout, "Tool = %s\n", prog.getToolName(EVX_break));
    fprintf(stdout, "Tool = %s\n", prog.getToolName(EVX_memory));
    fprintf(stdout, "Tool = %s\n", prog.getToolName(EVX_bitmap));
    fprintf(stdout, "Tool = %s\n", prog.getToolName(EVX_etest));
    fprintf(stdout, "Tool = %s\n", prog.getToolName(EVX_reserved));
    fprintf(stdout, "Tool = %s\n", prog.getToolName(EVX_pattern_debug));
    fprintf(stdout, "Tool = %s\n", prog.getToolName(EVX_gdt));
    fprintf(stdout, "Tool = %s\n", prog.getToolName(EVX_psetup));
    fprintf(stdout, "Tool = %s\n", prog.getToolName(EVX_ide));
    fprintf(stdout, "Tool = %s\n", prog.getToolName(EVX_spare_10));
    fprintf(stdout, "Tool = %s\n", prog.getToolName(EVX_led));
    fprintf(stdout, "Tool = %s\n", prog.getToolName(EVX_local_editor));
    fprintf(stdout, "Tool = %s\n", prog.getToolName(EVX_smcplus));
    fprintf(stdout, "Tool = %s\n", prog.getToolName(EVX_last_tool));
    

    // Raise the debugger
    fprintf(stdout, "\n");
    fprintf(stdout, "Raise the Debugger:\n");
    fprintf(stdout, "--------------------\n");
    
       prog.raiseCadenceDebugger();
    if (prog.getStatus() == EVXA::OK)
    	fprintf(stdout, "Raising the debugger was successful\n");
    else
    	fprintf(stdout, "Raising the debugger was unsuccessful: %s\n", prog.getStatusBuffer());
    

    // Op vars
    OpVarStruct *opStructGet = prog.getOpVarList();
    OpVarStruct *opStructSet;
    
    int opStructNum;
       
    fprintf(stdout, "\n");
    fprintf(stdout, "Op Vars:\n");
    fprintf(stdout, "---------\n");

    fprintf(stdout, "Number of Op Vars  = %d\n", prog.getNumOpVars());
    for (opStructNum=0; opStructNum<prog.getNumOpVars(); opStructNum++)
        { 
        fprintf(stdout, "%s = %s\n", opStructGet[opStructNum].name,
		opStructGet[opStructNum].value_value);
        }
    
    fprintf(stdout, "Setting Op Var list\n");
    opStructNum = prog.getNumOpVars();
    opStructSet = new OpVarStruct[opStructNum+1];

    for (int i = 0; i < opStructNum; i++)
        opStructSet[i]  = opStructGet[i];
        
    opStructSet[opStructNum].name = strdup("output_my_result");
    opStructSet[opStructNum].value_expression = strdup("FALSE");
    opStructSet[opStructNum].comment = "";
    opStructSet[opStructNum].direction = 0;
    opStructSet[opStructNum].mode = 0;
    opStructSet[opStructNum].value_value = "";
    opStructSet[opStructNum].value_multivalue = "";
    opStructSet[opStructNum].value_multirange = "";
    opStructSet[opStructNum].internal = 0;
    
    prog.setOpVarList(opStructSet, opStructNum+1);

    // Free memory allocated for opStructGet list
    for (int i = 0; i < opStructNum; i++)
        {
        if (opStructGet[i].name) delete [] opStructGet[i].name;
        if (opStructGet[i].value_expression) delete [] opStructGet[i].value_expression;
        if (opStructGet[i].comment) delete [] opStructGet[i].comment;
        if (opStructGet[i].value_value) delete [] opStructGet[i].value_value;
        if (opStructGet[i].value_multivalue) delete [] opStructGet[i].value_multivalue;
        if (opStructGet[i].value_multirange) delete [] opStructGet[i].value_multirange;
        }

    // Free memory allocated strdup()
    free (opStructSet[opStructNum].name);
    free (opStructSet[opStructNum].value_expression);
    
    if (opStructGet)
        delete [] opStructGet;
    
    if (opStructSet)
        delete [] opStructSet;

    fprintf(stdout, "Number of Op Vars  = %d\n", prog.getNumOpVars());
    opStructGet = prog.getOpVarList();
    for (opStructNum=0; opStructNum<prog.getNumOpVars(); opStructNum++)
        {
        fprintf(stdout, "%s = %s\n", opStructGet[opStructNum].name,
		opStructGet[opStructNum].value_value);
        }

    for (int i = 0; i < opStructNum; i++)
        {
        if (opStructGet[i].name) delete [] opStructGet[i].name;
        if (opStructGet[i].value_expression) delete [] opStructGet[i].value_expression;
        if (opStructGet[i].comment) delete [] opStructGet[i].comment;
        if (opStructGet[i].value_value) delete [] opStructGet[i].value_value;
        if (opStructGet[i].value_multivalue) delete [] opStructGet[i].value_multivalue;
        if (opStructGet[i].value_multirange) delete [] opStructGet[i].value_multirange;
        }

    if (opStructGet)
        delete [] opStructGet;
    
    // Force pattern
    fprintf(stdout, "\n");
    fprintf(stdout, "Force Pattern:\n");
    fprintf(stdout, "---------------\n");

    fprintf(stdout, "Force Pattern reload is set to = %d\n", prog.GetForcePatternReload());
    fprintf(stdout, "Change Force Pattern reload\n");
    if (prog.SetForcePatternReload(FALSE,TRUE) == EVXA::OK)
	fprintf(stdout, "Change was successful\n");
    else
	fprintf(stdout, "Change was unsuccessful: %s\n", prog.getStatusBuffer());

    // Skip pattern load
    fprintf(stdout, "\n");
    fprintf(stdout, "Skip Pattern:\n");
    fprintf(stdout, "--------------\n");

    fprintf(stdout, "Skip Pattern load is set to = %d\n", prog.GetSkipPatternLoad());
    fprintf(stdout, "Change Skip Pattern Load\n");
    if (prog.SetSkipPatternLoad(FALSE) == EVXA::OK)
	fprintf(stdout, "Change was successful\n");
    else
	fprintf(stdout, "Change was unsuccessful: %s\n", prog.getStatusBuffer());

    //Get Bin
    fprintf(stdout, "\n");
    fprintf(stdout, "Get bin:\n");
    fprintf(stdout, "--------------\n");
    fprintf(stdout, "Bin name: %s\n", prog.GetBinName(1));
    fprintf(stdout, "Max bin objects: %d\n", prog.GetMaxBinObjects());

     // Get/Set fault check
    fprintf(stdout, "\n");
    fprintf(stdout, "Get/Set fault check:\n");
    fprintf(stdout, "---------------------\n");

    fprintf(stdout, "Fault check is = %d\n", prog.getFaultCheck());
    fprintf(stdout, "Set fault check to 1\n");
    prog.setFaultCheck(1);
    fprintf(stdout, "Fault check is = %d\n", prog.getFaultCheck());
    fprintf(stdout, "Set fault check back to 0\n");
    prog.setFaultCheck(0);
    fprintf(stdout, "Fault check is = %d\n", prog.getFaultCheck());


     // Prepending to LTXPATH
    fprintf(stdout, "\n");
    fprintf(stdout, "Prepending to LTXPATH:\n");
    fprintf(stdout, "---------------------\n");

    if (prog.prepend_LTXPATH("/user/pal/") == EVXA::OK)
	fprintf(stdout, "Prepend was successful\n");
    else
	fprintf(stdout, "Prepend was unsuccessful: %s\n", prog.getStatusBuffer());

    // Reset
    fprintf(stdout, "\n");
    fprintf(stdout, "Reset:\n");
    fprintf(stdout, "--------\n");

    if (prog.reset() == EVXA::OK)
    	fprintf(stdout, "Resetting was successful\n");
    else
    	fprintf(stdout, "resetting was unsuccessful: %s\n\n", prog.getStatusBuffer());
    
    // Unload the program
    system("/ltx/com/cex -c unload");
    
    // Load a program
    system("/ltx/com/cex -c load evxa_simple.eva");

    // Recalibrate the tester
    fprintf(stdout, "\n");
    fprintf(stdout, "Recalibrate the tester:\n");
    fprintf(stdout, "------------------------\n");

    EVXAStatus result;

    prog.clearStatus();
    result = prog.recalibrateTester();
    sleep(5);

    if (result == EVXA::OK)
    	fprintf(stdout, "Recalibrating the tester was successful\n");
    else
    	fprintf(stdout, "Recalibrating the tester was unsuccessful: %s\n", prog.getStatusBuffer());

    sleep(5);

    // Unload the program
    system("/ltx/com/cex -c unload");

    exit(0);
}


void setDefaults()
    {
    uid_t uid = getuid();
    char buf_passw[1024];
    int rc;
    struct passwd password;
    struct passwd *passwd_info;

    rc = getpwuid_r(uid, &password, buf_passw, 1024, &passwd_info);

    // Use the passwd info to set the tester name based on the user name.
    if (!passwd_info)
        {
        if (rc != 0)
            errno = rc;
        strcpy(testerName, "sim");
        }
    else
        {
        strcpy(testerName, passwd_info->pw_name);
        strcat(testerName, "_sim");
        }

    head = 1;
    timeout = 5;
    strcpy(programName, "");

    return;
    }


void parseArgs(int argc, char **argv)
    {
    // If there are any arguments, parse them.
    for (int i = 1; i < argc; i++)
        {
        if (!strcmp(argv[i], "-t") || !strcmp(argv[i], "-tester"))
            {
            if ( ++i >= argc )
                {
                fprintf(stderr, "ERROR: found -t/-tester argument but no tester name.\n");
                fprintf(stderr, "       Using tester: %s\n", testerName);
                }
            else
                {
                strcpy(testerName, argv[i]);
                }
            }
        else if (!strcmp(argv[i], "-hd") || !strcmp(argv[i], "-head"))
            {
            if ( ++i >= argc )
                {
                fprintf(stderr, "ERROR: found -hd/-head argument but no head number.\n");
                fprintf(stderr, "       Using head: %d\n", head);
                }
            else
                {
                head = atoi(argv[i]);
                }
            }
        else if (!strcmp(argv[i], "-h") || !strcmp(argv[i], "-help"))
            {
            fprintf(stderr, "\nUsage: %s [-tester testerName] [-head headNum] [-help]\n\n",
                    argv[0]);
            exit(0);
            }
        else
            {
            fprintf(stderr, "ERROR: found unknown argument '%s'.\n", argv[i]);
            fprintf(stderr, "       Ignoring.\n");
            }
        }

    return;
    }
