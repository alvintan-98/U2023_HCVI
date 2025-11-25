//
//   Copyright (C) LTX 1997.  All rights reserved.
//
//   File:  expr_prompt.cxx  (formerly Prompt.cxx)
//
//   Created:  Tommie Berry
//
//   Purpose:  UserFunction file Prompt.
//             This UserFunction is used to allow the Test Developer to
//             Prompt the operator for information and put it in the 
//             test options of his choice.
//             
//             Input parameters to this function are as follows:                               
//             ProgramLaunchString    This is a string that will be executed
//                                    under UNIX. The stdout from this program
//                                    will be interpreted one line at a time.
//                                    Each line will have a Test Option name
//                                    followed by the value you want in the option.
//                                    The questions you want to ask the operator
//                                    should be sent to stderr.
//             Launch_in_an_Xterm     Boolean to tell if we want the User program
//                                    launched in an Xterm with "xterm -e pgm"
//             XtermDashOptions       The options for Xterm if used.             
//                                    For example:  -bg red -fg white -fn 12x24
//             
//
//             There is another program named ChildClient that Prompt spawns
//             under the Xterm. This is the process that does the socket etc...
//             This User function actually forks a command like this
//                    xterm -bg red -fg white -e ChildClient port# UserProgram
//             There is no signal handling in this code. Ev_exec does it.
//
//   History:
//      10-2-93  -TEB-  Created
//      8-31-94  -TEB-  Fixed Bug that caused stderr to not show up.
//      10-12-94 -TEB-  Changed to force Test Option creation if it did not exist.
//      03-03-95 -TEB-  Fixed default path to the place eva loaded if ./xx is used.
//                      Also replace the ~/ characters with $HOME.
//      07-07-95 -TEB-  Fixed Prompt so that when a -load is used from the 
//                      connecttool, and there is no directory in front of the
//                      eva name, it won't crash.
//      07-20-95 -TEB-  Fixed Prompt to support environment variables like $HOME.
//                      I also fixed a bug for commands with no ~ or ./
//      08-17-95 -TEB-  Fixed Prompt to append the /path/file.eva to the users
//                      command. This allows the prompt routine to have the eva
//                      name and path as a command line argument.
//	96/02/09 -wmk-  Added SetActiveExtIntf and SetActiveBinMap capabilities.
//      96/06/25 -wmk-  Changed SetActiveFlow to SetActiveNewFlow.
//      97/04/07 -wmk-  Fixed SetWaferId to include SetNextWaferId also. Fixed
//                      SetNextSerial for LotInfo popup. Added the following
//                      TestProg functions/capabilities:
//                      o SetLotStatus              LotInfo        To set Lot Status to [New|Retest|PreBurnIn|PostBurnIn]
//                      o SetBeforeFailCount        Datalog        To change Before Fail Count
//                      o SetAfterFailCount         Datalog        To change After Fail Count
//                      o SetCheckSpecsOnFlownode   Performance    To set Check Specs on FlowNodes
//                      o SetBreakFilter            Breakpoint     To change Breakpoint state
//                      o SetTraceFilter            Trace          To change Trace state
//                      o SetDlogFilter             Datalog        To change Datalog state       (SPR LTXtr08505)
//                      o SetFailOverRideFilter     Override       To change Override state      (SPR LTXtr08505)
//                      o SetActiveTrigger          Object         To set active Trigger object
//                      o SetActiveWaferMap         Object         To set active WaferMap object
//                      o SetCounter                Counters       To set Counter n to Value
//                      o ResetCounters             Counters       To reset Counters
//                      o SetUpdateBreakout         Summary        To set Summary by Site
//                      o SetMode                   TestID         To Concat/Add MajorID with/to MinorID
//                      o
//                      Added new capability to execute any Expression.
//                          Template : Expression anyExpressionString[()]
//                          ie.:       print STDOUT "Expression SetInfoData(\'package\', test_temperature)\n";
//                      Allow Value field to contain '|' for embedded '\n'. Make the substitution
//                          in function 'str_echo'. 
//                      Removed functions that : have no corresponding function in TestProg.hxx anymore -or- 
//                          the User should not be modifying anyway.
//                      Added '-debug' Xterm option. '-debug' gives the Developer information to assist in
//                          debugging Prompt/ProgramLaunchString problems. The '-help' Xterm option now just
//                          lists the available Prompt commands. 
//      00/06/20 -wmk-  Added capability to set new system variables via the TestProgData expressions. Fixed
//                          TestOptions (OperatorVariables) handling.
//
//
//  Quirks:
//  o Commands with no arguments need a space after command and before \n".  ie: print STDOUT "TestProg.ResetCounters \n";
//  o Unlike Break/Trace/Datalog, Override does not update in OperatorTool display (R5.7.x and earlier).
//  o TestProg.SetUser updates the LotInfo, but datalog and summaries retain the
//    User from whence enVision was started.
//  o TestProg.SetProgName updates the TestProg name. Shows in Datalog, but OperatorTool field is not updated.
//  o
//  o
//
//################################################################################
#include <unistd.h>
#include <stdio.h>
#include <sys/types.h>
#include <sys/ioctl.h>
#include <fcntl.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <errno.h>
#include <TestProg.hxx>
#include <expr_func.hxx>

EXTERN_FUNCTION (int getdtablesize,(void));

#define SERV_HOST_ADDR "127.0.0.1"   // localhost , always on same host
#define SERV_TCP_PORT  0             // Let the system pick the port number for the socket   
#define NEVER                        // Compiler directive to bypass obsolete functions.

static const char       *pname = NULL;
static char        My_argv[100][256];// No argument can be longer than 256 characters 
static char       *Pargv[100];       // This limits the number of arguments to 100 on your Xterm 
static int         debug = 0;        // This flag gets set if you put -debug on the Xterm argument list 
static int         HelpFlag = 0;     // This flag gets set if you put -help on the Xterm argument list 
static int         numargs=0;        // used for argument extract routine
static int         ValidTestOptionCount=0, AcceptDelay=0;
struct EV_LOTSTATUS lotstatus;

static const char* const excluded_command = "echo";
// If the user's command is this, then we don't append the .eva file to the command line.

// General error routine used to print the error and do a core dump 
static void err_dump(const char * va_alist)
{
    if (pname != NULL) fprintf(stderr, "%s: ", EV_NS(pname));
    fprintf(stderr, va_alist);
    perror(" "); fflush(stdout); fflush(stderr);
    abort(); 
}


// Read a line from a socket stream descriptor 
static int readline(int fd, char *ptr, int maxlen)
{   int n=0, rc=0;
    char c = ' ';
    for (n=1; n<maxlen; n++) {
        if ((rc=read(fd,&c,1)) == 1) { *ptr++ = c; if (c=='\n') break; }
        else if (rc==0) { if (n==1) return(0); else break; }
        else return(-1); // error 
    }
    *ptr = 0;
    return(n);
}

// Set boolean arguments to UpperCase
static char* UpperCase(char* BooleanState)
{
    for (int c = 0; c <= strlen(BooleanState); c++) { BooleanState[c] = toupper(BooleanState[c]); }
    return(BooleanState);
}

/////////////////////////////////////////////////////////////////////
//
//      ProcessTestProgramOption
//
/////////////////////////////////////////////////////////////////////
static void ProcessTestProgramOption(char *OptionPtr, char *ValuePtr)   // do ValidTestOptionCount++ for each successful change
{
    if (debug) {
        fprintf(stderr, "ProcessTestProgramOption started\n");
        fprintf(stderr, "OptionPtr = '%s'\n", EV_NS(OptionPtr));
        if ((ValuePtr != NULL) && (*ValuePtr != '\0'))
            fprintf(stderr, "ValuePtr  = '%s'\n", EV_NS(ValuePtr));
    }
    // No parameters required (no ValuePtr).
    if (!strcmp(OptionPtr,"TestProg.SetLotStatusToUnknown"))            // Lot Information
    {   EV_CURTP->SetLotStatusToUnknown(); ValidTestOptionCount++; return; }
    if (!strcmp(OptionPtr, "TestProg.ResetCounters"))                   // Counters
    {   EV_CURTP->ResetCounters(); ValidTestOptionCount++; return; }
#ifndef NEVER
    // These member functions have been removed from the test program object because they didn't do anything.
    if (!strcmp(OptionPtr,"TestProg.Execute"))                          // Status          ()  execute test prog
    {   EV_CURTP->Execute(); ValidTestOptionCount++; return; }
    if (!strcmp(OptionPtr,"TestProg.Reset"))                            // Status          ()  reset test prog
    {   EV_CURTP->Reset(); ValidTestOptionCount++; return; }
    if (!strcmp(OptionPtr,"TestProg.BinHist"))                          // Summary         (int number)  output bin history
    {   EV_CURTP->BinHist(i); ValidTestOptionCount++; return; }
    if (!strcmp(OptionPtr,"TestProg.ClearFSum"))                        // Summary         ()  clear final summary
    {   EV_CURTP->ClearFSum(); ValidTestOptionCount++; return; }
    if (!strcmp(OptionPtr,"TestProg.ClearHSum"))                        // Summary         ()  clear bin history
    {   EV_CURTP->ClearHSum(); ValidTestOptionCount++; return; }
    if (!strcmp(OptionPtr,"TestProg.ClearPSum"))                        // Summary         ()  clear partial summary
    {   EV_CURTP->ClearPSum(); ValidTestOptionCount++; return; }
    if (!strcmp(OptionPtr,"TestProg.FinalSum"))                         // Summary         ()  output Final summary
    {   EV_CURTP->FinalSum(); ValidTestOptionCount++; return; }
    if (!strcmp(OptionPtr,"TestProg.PartialSum"))                       // Summary         ()  output partial summary
    {   EV_CURTP->PartialSum(); ValidTestOptionCount++; return; }
    if (!strcmp(OptionPtr,"TestProg.SetFlow"))                          // Test Prog TP    ()  set flow tree to be executed
    {   EV_CURTP->SetFlow(); ValidTestOptionCount++; return; }
    if (!strcmp(OptionPtr,"TestProg.EndCal"))                           // Test Prog TP    ()
    {   EV_CURTP->EndCal(); ValidTestOptionCount++; return; }
    if (!strcmp(OptionPtr,"TestProg.StartCal"))                         // Test Prog TP    ()
    {   EV_CURTP->StartCal(); ValidTestOptionCount++; return; }
#endif

    // These require both parameters
    if ((ValuePtr==NULL) || (*ValuePtr=='\n') || (*ValuePtr=='\0') || (strlen(ValuePtr)<=0)) 
        fprintf(stderr, "Prompt: %s requires parameters\n", EV_NS(OptionPtr));
    // remove all trailing spaces and carriage returns from Value
    while ((ValuePtr[strlen(ValuePtr)-1]=='\n') || (ValuePtr[strlen(ValuePtr)-1]==' ')) ValuePtr[strlen(ValuePtr)-1]='\0'; 

    // enumerated Types
    if (!strcmp(OptionPtr, "TestProg.SetMode")) {               // TestID           (ev_TestId::Concat|Add)
        if      (!strcmp(UpperCase(ValuePtr), "CONCAT"))   EV_CURTP->SetMode(ev_TestId::Concat);
        else if (!strcmp(UpperCase(ValuePtr), "ADD"))      EV_CURTP->SetMode(ev_TestId::Add);
        else    { fprintf(stderr, "Prompt: %s is not a valid parameter for %s!\n", EV_NS(ValuePtr), EV_NS(OptionPtr)); return; }
        ValidTestOptionCount++;
        return;
    }
    if (!strcmp(OptionPtr,"TestProg.SetLotStatus")) {           // Lot Information  (struct EV_LOTSTATUS lotstatus)
                                                                //                   struct EV_LOTSTATUS { EV_LOT_TEST test; EV_LOT_BURN burn; }
        lotstatus = EV_CURTP->GetLotStatus();          // Get current LotStatus
        if      (!strcmp(ValuePtr, "EV_NEW_TEST"))     lotstatus.test = EV_NEW_TEST;
        else if (!strcmp(ValuePtr, "EV_RETEST"))       lotstatus.test = EV_RETEST;  
        else if (!strcmp(ValuePtr, "EV_UNKNOWN_TEST")) lotstatus.test = EV_UNKNOWN_TEST;
        else if (!strcmp(ValuePtr, "EV_PRE_BURN"))     lotstatus.burn = EV_PRE_BURN;
        else if (!strcmp(ValuePtr, "EV_POST_BURN"))    lotstatus.burn = EV_POST_BURN;
        else if (!strcmp(ValuePtr, "EV_UNKNOWN_BURN")) lotstatus.burn = EV_UNKNOWN_BURN;
        else    { fprintf(stderr, "Prompt: %s is not a valid parameter for %s!\n", EV_NS(ValuePtr), EV_NS(OptionPtr)); return; }
        EV_CURTP->SetLotStatus(lotstatus);
        ValidTestOptionCount++;
        return;
    }
    if (!strcmp(OptionPtr,"TestProg.SetExec"))                  // Status           (EV_EXECMODE mode)  (EV_EX_SINGLE|EV_EX_LOOP|EV_EX_LOOPN)
    {   if      (!strcmp(ValuePtr, "EV_EX_SINGLE"))        EV_CURTP->SetExec(EV_EX_SINGLE); 
        else if (!strcmp(ValuePtr, "EV_EX_LOOP"))          EV_CURTP->SetExec(EV_EX_LOOP);
        else if (!strcmp(ValuePtr, "EV_EX_LOOPN"))         EV_CURTP->SetExec(EV_EX_LOOPN);
        else    { fprintf(stderr, "Prompt: %s is not a valid parameter for %s!\n", EV_NS(ValuePtr), EV_NS(OptionPtr)); return; }
        ValidTestOptionCount++;
        return; 
    }
//    if (!strcmp(OptionPtr, "TestProg.SetBreakFilter")) {        // Breakpoint       (EV_FILTER_TYPE bfilter)
//        if      (!strcmp(ValuePtr, "EV_FILTER_OFF"))       EV_CURTP->SetBreakFilter(EV_FILTER_OFF);
//        else if (!strcmp(ValuePtr, "EV_FILTER_ON"))        EV_CURTP->SetBreakFilter(EV_FILTER_ON);
//        else if (!strcmp(ValuePtr, "EV_FILTER_FAIL_ONLY")) EV_CURTP->SetBreakFilter(EV_FILTER_FAIL_ONLY);
//        else if (!strcmp(ValuePtr, "EV_FILTER_AS_TRIG"))   EV_CURTP->SetBreakFilter(EV_FILTER_AS_TRIG);
//        else    { fprintf(stderr, "Prompt: %s is not a valid parameter for %s!\n", EV_NS(ValuePtr), EV_NS(OptionPtr)); return; }
//        ValidTestOptionCount++;
//        return;
//    }
//    if (!strcmp(OptionPtr, "TestProg.SetTraceFilter")) {        // Trace            (EV_FILTER_TYPE tfilter)
//        if      (!strcmp(ValuePtr, "EV_FILTER_OFF"))       EV_CURTP->SetTraceFilter(EV_FILTER_OFF);
//        else if (!strcmp(ValuePtr, "EV_FILTER_ON"))        EV_CURTP->SetTraceFilter(EV_FILTER_ON);
//        else if (!strcmp(ValuePtr, "EV_FILTER_FAIL_ONLY")) EV_CURTP->SetTraceFilter(EV_FILTER_FAIL_ONLY);
//        else if (!strcmp(ValuePtr, "EV_FILTER_AS_TRIG"))   EV_CURTP->SetTraceFilter(EV_FILTER_AS_TRIG);
//        else    { fprintf(stderr, "Prompt: %s is not a valid parameter for %s!\n", EV_NS(ValuePtr), EV_NS(OptionPtr)); return; }
//        ValidTestOptionCount++;
//        return;
//    }
    if (!strcmp(OptionPtr,"TestProg.SetDlogFilter")) {          // Datalog          (EV_FILTER_TYPE dfilter)
        if      (!strcmp(ValuePtr, "EV_FILTER_OFF"))       EV_CURTP->SetDlogFilter(EV_FILTER_OFF);
        else if (!strcmp(ValuePtr, "EV_FILTER_ON"))        EV_CURTP->SetDlogFilter(EV_FILTER_ON);
        else if (!strcmp(ValuePtr, "EV_FILTER_FAIL_ONLY")) EV_CURTP->SetDlogFilter(EV_FILTER_FAIL_ONLY);
        else if (!strcmp(ValuePtr, "EV_FILTER_AS_TRIG"))   EV_CURTP->SetDlogFilter(EV_FILTER_AS_TRIG);
        else    { fprintf(stderr, "Prompt: %s is not a valid parameter for %s!\n", EV_NS(ValuePtr), EV_NS(OptionPtr)); return; }
        ValidTestOptionCount++;
        return;
    }
    if (!strcmp(OptionPtr, "TestProg.SetFailOverRideFilter")) { // Override         (EV_FILTER_TYPE ofilter)
        if      (!strcmp(ValuePtr, "EV_FILTER_OFF"))     EV_CURTP->SetFailOverRideFilter(EV_FILTER_OFF);
        else if (!strcmp(ValuePtr, "EV_FILTER_ON"))      EV_CURTP->SetFailOverRideFilter(EV_FILTER_ON);
        else if (!strcmp(ValuePtr, "EV_FILTER_AS_TRIG")) EV_CURTP->SetFailOverRideFilter(EV_FILTER_AS_TRIG);
        else    { fprintf(stderr, "Prompt: %s is not a valid parameter for %s!\n", EV_NS(ValuePtr), EV_NS(OptionPtr)); return; }
        ValidTestOptionCount++;
        return;
    }
#ifndef NEVER
    if (!strcmp(OptionPtr,"TestProg.SetUserMode")) {            // User Mode        (user_mode new_mode), enum user_mode {NORMAL, TRILLIUM}
        if      (!strcmp(ValuePtr,"NORMAL"))   EV_CURTP->SetUserMode(NORMAL); 
	else if (!strcmp(ValuePtr,"TRILLIUM")) EV_CURTP->SetUserMode(TRILLIUM);
	else    { fprintf(stderr, "Prompt: %s is not a valid parameter for %s!\n", ValuePtr, OptionPtr); return; }
        ValidTestOptionCount++;
        return; 
    }
    if (!strcmp(OptionPtr,"TestProg.SetRunMode"))               // Status           (EV_RUNMODE);   enum EV_RUNMODE  {EV_TP_LOAD,EV_TP_TEST,EV_TP_RETEST}
    {   if      (!strcmp(ValuePtr,"EV_TP_LOAD"))   EV_CURTP->SetRunMode(EV_TP_LOAD); 
        else if (!strcmp(ValuePtr,"EV_TP_TEST"))   EV_CURTP->SetRunMode(EV_TP_TEST);
        else if (!strcmp(ValuePtr,"EV_TP_RETEST")) EV_CURTP->SetRunMode(EV_TP_RETEST);
        else    { fprintf(stderr,"Prompt: %s is not a valid parameter for %s!\n", EV_NS(ValuePtr),EV_NS(OptionPtr)); return; }
        ValidTestOptionCount++;
        return; 
    }
    if (!strcmp(OptionPtr,"TestProg.SetFail"))                  // Status           (EV_FAILMODE mode); enum EV_FAILMODE {EV_FAIL_STOP,EV_FAIL_CONTINUE}
    {   if      (!strcmp(ValuePtr,"EV_FAIL_STOP"))     EV_CURTP->SetFail(EV_FAIL_STOP); 
        else if (!strcmp(ValuePtr,"EV_FAIL_CONTINUE")) EV_CURTP->SetFail(EV_FAIL_CONTINUE);
        else    { fprintf(stderr,"Prompt: %s is not a valid parameter for %s!\n", EV_NS(ValuePtr),EV_NS(OptionPtr)); return; }
        ValidTestOptionCount++;
        return; 
    }
#endif

    // BaseSymbol (Object) Types
    if (!strcmp(OptionPtr, "TestProg.SetActiveTrigger")) {      // Trigger          (BaseSymbol * symbol)
        EVO_Trigger *trig = (EVO_Trigger *)TR_FindSymbol(ValuePtr, EV_TRIGGER);
        if (trig != NULL) {
            EV_CURTP->SetActiveTrigger(trig);
        } else {
            fprintf(stderr, "Prompt: %s is not a valid parameter for %s!\n", EV_NS(ValuePtr),EV_NS(OptionPtr));
            return;
        }
        ValidTestOptionCount++;
        return;
    }
    if (!strcmp(OptionPtr, "TestProg.SetActiveExtIntf")) {	// ExternalInterface (BaseSymbol * symbol)
        BaseSymbol *eim = TR_FindSymbol(ValuePtr, EV_EXTINTF);
        if (eim != NULL) {
            EV_CURTP->SetActiveExtIntf(eim);
        } else {
            fprintf(stderr, "Prompt: %s is not a valid parameter for %s!\n", EV_NS(ValuePtr),EV_NS(OptionPtr));
            return;
        }
        ValidTestOptionCount++;
        return;
    }
    if (!strcmp(OptionPtr,"TestProg.SetActiveLoadboard")) {     // Adapterboard     (BaseSymbol * symbol)
        BaseSymbol *lb = TR_FindSymbol (ValuePtr, EV_LOADBOARD);    
        if (lb != NULL) {
            EV_CURTP->SetActiveLoadboard(lb);
        } else {
            fprintf(stderr,"Prompt: %s is not a valid parameter for %s!\n", EV_NS(ValuePtr),EV_NS(OptionPtr));
            return;
        }
        ValidTestOptionCount++;
        return; 
    }
    if (!strcmp(OptionPtr, "TestProg.SetActiveFlow") ||
        !strcmp(OptionPtr, "TestProg.SetActiveNewFlow")) {      // Flow             (BaseSymbol * symbol)
        if (!strcmp(OptionPtr, "TestProg.SetActiveFlow")) fprintf(stderr, "Prompt: %s accepted, but please use 'TestProg.SetActiveNewFlow'.\n", EV_NS(OptionPtr));
        BaseSymbol *af = TR_FindSymbol(ValuePtr, EV_NEW_FLOW);
        if ( af != NULL) {
            BaseSymbol *oldf = EV_CURTP->GetActiveNewFlow();
    	    if (oldf != NULL) { 
                tr_assert(oldf->GetType() == EV_NEW_FLOW);
    	    }
            EV_CURTP->SetActiveNewFlow(af);
        } else { 
            fprintf(stderr, "Prompt: %s is not a valid parameter for %s!\n", EV_NS(ValuePtr), EV_NS(OptionPtr));
            return;
        }
        ValidTestOptionCount++;
        return; 
    }
    if (!strcmp(OptionPtr, "TestProg.SetActiveBinMap")) {       // Hardware BinMap  (BaseSymbol * symbol)
        BaseSymbol *hardbin_map = TR_FindSymbol(ValuePtr, EV_BIN_MAP);
        if (hardbin_map != NULL) {
            EV_CURTP->SetActiveBinMap(hardbin_map);
        } else {
            fprintf(stderr, "Prompt: %s is not a valid parameter for %s!\n", EV_NS(ValuePtr), EV_NS(OptionPtr));
            return;
        }
        ValidTestOptionCount++;
        return;
    }
    if (!strcmp(OptionPtr, "TestProg.SetActiveWaferMap")) {     // WaferMap         (BaseSymbol * symbol)
        BaseSymbol *wafermap = TR_FindSymbol (ValuePtr, EV_WAFER_DESCRIPTOR);
        if (wafermap != NULL) {
            EV_CURTP->SetActiveWaferMap(wafermap);
        } else {
            fprintf(stderr, "Prompt: %s is not a valid parameter for %s!\n", EV_NS(ValuePtr), EV_NS(OptionPtr));
            return;
        }
        ValidTestOptionCount++;
        return;
    }
#ifndef NEVER
    /* Test Prog TP          (BaseSymbol * symbol);   unset the ActivedFlow, if it is the same one pointed to by symbol.    */
    if (!strcmp(OptionPtr,"TestProg.UnSetActiveFlow"))        
    {   fprintf(stderr,"Prompt: Currently doesn't support TestProg.UnSetActiveFlow\n"); return; }
    /* Test Prog TP          (BaseSymbol * symbol);   unset the ActivedLoadboard, if it is the same one pointed to by symbol*/
    if (!strcmp(OptionPtr,"TestProg.UnSetActiveLoadboard"))  
    {   fprintf(stderr,"Prompt: Currently doesn't support TestProg.UnSetActiveLoadboard\n"); return; }
#endif

    // boolean Types
    if (!strcmp(OptionPtr,"TestProg.SetUpdateFinal"))           // Summary          (boolean b)
    {   if      (!strcmp(UpperCase(ValuePtr), "TRUE"))  EV_CURTP->SetUpdateFinal(TRUE); 
        else if (!strcmp(UpperCase(ValuePtr), "FALSE")) EV_CURTP->SetUpdateFinal(FALSE);
        else    { fprintf(stderr, "Prompt: %s is not a valid parameter for %s!\n", EV_NS(ValuePtr), EV_NS(OptionPtr)); return; }
        ValidTestOptionCount++;
        return; 
    }
    if (!strcmp(OptionPtr,"TestProg.SetClearPartial"))          // Summary          (boolean b)
    {   if      (!strcmp(UpperCase(ValuePtr), "TRUE"))  EV_CURTP->SetClearPartial(TRUE); 
        else if (!strcmp(UpperCase(ValuePtr), "FALSE")) EV_CURTP->SetClearPartial(FALSE);
             else { fprintf(stderr,"Prompt: %s is not a valid parameter for %s!\n", EV_NS(ValuePtr), EV_NS(OptionPtr)); return; }
        ValidTestOptionCount++;
        return; 
    }
    if (!strcmp(OptionPtr,"TestProg.SetClearFinal"))            // Summary          (boolean b)
    {   if      (!strcmp(UpperCase(ValuePtr), "TRUE"))  EV_CURTP->SetClearFinal(TRUE); 
        else if (!strcmp(UpperCase(ValuePtr), "FALSE")) EV_CURTP->SetClearFinal(FALSE);
             else { fprintf(stderr,"Prompt: %s is not a valid parameter for %s!\n", EV_NS(ValuePtr), EV_NS(OptionPtr)); return; }
        ValidTestOptionCount++;
        return; 
    }
    if (!strcmp(OptionPtr,"TestProg.SetUpdateBreakout"))        // Summary          (boolean b)
    {
        if      (!strcmp(UpperCase(ValuePtr), "TRUE"))  EV_CURTP->SetUpdateBreakout(TRUE); 
        else if (!strcmp(UpperCase(ValuePtr), "FALSE")) EV_CURTP->SetUpdateBreakout(FALSE);
        else    { fprintf(stderr, "Prompt: %s is not a valid parameter for %s!\n", EV_NS(ValuePtr), EV_NS(OptionPtr)); return; }
        ValidTestOptionCount++;
        return; 
    }
    if (!strcmp(OptionPtr,"TestProg.SetCheckSpecsOnFlownode"))  // Performance      (boolean)
    {   if      (!strcmp(UpperCase(ValuePtr), "TRUE"))  EV_CURTP->SetCheckSpecsOnFlownode(ev_True); 
        else if (!strcmp(UpperCase(ValuePtr), "FALSE")) EV_CURTP->SetCheckSpecsOnFlownode(ev_False);
        else    { fprintf(stderr, "Prompt: %s is not a valid parameter for %s!\n", EV_NS(ValuePtr), EV_NS(OptionPtr)); return; }
        ValidTestOptionCount++;
        return; 
    }
    if (!strcmp(OptionPtr,"TestProg.SetDefaultDlogMode"))       // Datalog          (boolean m)
      { if      (!strcmp(UpperCase(ValuePtr), "TRUE"))  EV_CURTP->SetDefaultDlogMode(TRUE);      // Sets Buffered Mode
        else if (!strcmp(UpperCase(ValuePtr), "FALSE")) EV_CURTP->SetDefaultDlogMode(FALSE);     // Sets Immediate Mode
        else    { fprintf(stderr, "Prompt: %s is not a valid parameter for %s!\n", EV_NS(ValuePtr), EV_NS(OptionPtr)); return; }
        ValidTestOptionCount++;
        return;
    }
#ifndef NEVER
    if (!strcmp(OptionPtr,"TestProg.SetLoadboard"))             // Test Prog TP     (boolean cal)     { DoCalLoadboard = cal; }
    {   if      (!strcmp(ValuePtr,"TRUE"))  EV_CURTP->SetLoadboard(TRUE); 
        else if (!strcmp(ValuePtr,"FALSE")) EV_CURTP->SetLoadboard(FALSE);
             else { fprintf(stderr,"Prompt: %s is not a valid parameter for %s ?\n", EV_NS(ValuePtr),EV_NS(OptionPtr)); return; }
        ValidTestOptionCount++;
        return; 
    }
    if (!strcmp(OptionPtr,"TestProg.SetLoadCalTables"))         // Test Prog TP     (boolean restore) { RestoreCalTables = restore; }
    {   if      (!strcmp(ValuePtr,"TRUE"))  EV_CURTP->SetLoadCalTables(TRUE); 
        else if (!strcmp(ValuePtr,"FALSE")) EV_CURTP->SetLoadCalTables(FALSE);
             else { fprintf(stderr,"Prompt: %s is not a valid parameter for %s ?\n", EV_NS(ValuePtr),EV_NS(OptionPtr)); return; }
        ValidTestOptionCount++;
        return; 
    }
#endif

    // char * Types
    if (!strcmp(OptionPtr,"TestProg.SetProgName"))              // TestProg - TestProg  (char *s)
    {   EV_CURTP->SetProgName(ValuePtr);
        // XmTextFieldSetString(testprogramTextField, ValuePtr);   // tell the ui too.
        ValidTestOptionCount++; return; }
    if (!strcmp(OptionPtr,"TestProg.SetTPHeader"))              // Comments - TestProg  (char *s)
    {   EV_CURTP->SetTPHeader(ValuePtr);  ValidTestOptionCount++; return; }
    if (!strcmp(OptionPtr,"TestProg.SetTPComment"))             // Comments - TestProg  (char *s)
    {   EV_CURTP->SetTPComment(ValuePtr);  ValidTestOptionCount++; return; }
    if (!strcmp(OptionPtr,"TestProg.SetDlgHeader"))             // Comments - Datalog   (char *s)
    {   EV_CURTP->SetDlgHeader(ValuePtr);  ValidTestOptionCount++; return; }
    if (!strcmp(OptionPtr,"TestProg.SetDlgComment"))            // Comments - Datalog   (char *s)
    {   EV_CURTP->SetDlgComment(ValuePtr);  ValidTestOptionCount++; return; }
    if (!strcmp(OptionPtr,"TestProg.SetSumHeader"))             // Comments - Summary   (char *s)
    {   EV_CURTP->SetSumHeader(ValuePtr);  ValidTestOptionCount++; return; }
    if (!strcmp(OptionPtr,"TestProg.SetSumComment"))            // Comments - Summary   (char *s)
    {   EV_CURTP->SetSumComment(ValuePtr);  ValidTestOptionCount++; return; }
    if (!strcmp(OptionPtr,"TestProg.SetInitHeader"))            // Comments - TesterInit&Quick Diag (char *s)
    {   EV_CURTP->SetInitHeader(ValuePtr);  ValidTestOptionCount++; return; }
    if (!strcmp(OptionPtr,"TestProg.SetInitComment"))           // Comments - TesterInit&Quick Diag (char *s)
    {   EV_CURTP->SetInitComment(ValuePtr);  ValidTestOptionCount++; return; }
    if (!strcmp(OptionPtr,"TestProg.SetGeneratorString"))       // TestId               (char *s)
    {   EV_CURTP->SetGeneratorString(ValuePtr);  ValidTestOptionCount++; return; }
    if (!strcmp(OptionPtr,"TestProg.SetConcatString"))          // TestId               (char *c)
    {   EV_CURTP->SetConcatString(ValuePtr);  ValidTestOptionCount++; return; }
    if (!strcmp(OptionPtr,"TestProg.SetDevice"))                // Lot Information      (char *device)
    {   EV_CURTP->SetDevice(ValuePtr);  ValidTestOptionCount++; return; }
    if (!strcmp(OptionPtr,"TestProg.SetLotId"))                 // Lot Information      (char *lotid)
    {   EV_CURTP->SetLotId(ValuePtr);  ValidTestOptionCount++; return; }
    if (!strcmp(OptionPtr,"TestProg.SetSublotId"))              // Lot Information      (char *sublotid)
    {   EV_CURTP->SetSublotId(ValuePtr);  ValidTestOptionCount++; return; }
    if (!strcmp(OptionPtr,"TestProg.SetLotDesc"))               // Lot Information      (char *d)
    {   EV_CURTP->SetLotDesc(ValuePtr);  ValidTestOptionCount++; return; }
    if (!strcmp(OptionPtr,"TestProg.SetProdId"))                // Lot Information      (char *prodid)
    {   EV_CURTP->SetProdId(ValuePtr);  ValidTestOptionCount++; return; }
    if (!strcmp(OptionPtr,"TestProg.SetFabId"))                 // Lot Information      (char *fabid)
    {   EV_CURTP->SetFabId(ValuePtr);  ValidTestOptionCount++; return; }
    if (!strcmp(OptionPtr,"TestProg.SetWaferId")) {             // Lot Information      (char *waferid)
        EV_CURTP->SetWaferId(ValuePtr);
        EV_CURTP->SetNextWaferId(ValuePtr);
        ValidTestOptionCount++; return; }
    if (!strcmp(OptionPtr,"TestProg.SetPHId"))                  // Lot Information      (char *phid)
    {   EV_CURTP->SetPHId(ValuePtr);  ValidTestOptionCount++; return; }
    if (!strcmp(OptionPtr,"TestProg.SetUser"))                  // Lot Information      (char *userid)
    {   EV_CURTP->SetUser(ValuePtr);  ValidTestOptionCount++; return; }
    if (!strcmp(OptionPtr,"TestProg.SetOpTime"))                // Lot Information      (char *optime)
    {   EV_CURTP->SetOpTime(ValuePtr);  ValidTestOptionCount++; return; }
    if (!strcmp(OptionPtr,"TestProg.SetOperator"))              // Lot Information      (char *op)
    {   EV_CURTP->SetOperator(ValuePtr);  ValidTestOptionCount++; return;  }
    if (!strcmp(OptionPtr,"TestProg.SetShift"))                 // Lot Information      (char *shift)
    {   EV_CURTP->SetShift(ValuePtr);  ValidTestOptionCount++; return; }
#ifndef NEVER
    if (!strcmp(OptionPtr,"TestProg.SetTsName"))                // Tester Status        (char *tshost)
    {   EV_CURTP->SetTsName(ValuePtr);  ValidTestOptionCount++; return; }
    if (!strcmp(OptionPtr,"TestProg.SetTcName"))                // Tester Status        (char *tchost)
    {   EV_CURTP->SetTcName(ValuePtr);  ValidTestOptionCount++; return; }
    if (!strcmp(OptionPtr,"TestProg.SetTesterType"))            // Tester Status        (char *testertype)
    {   EV_CURTP->SetTesterType(ValuePtr);  ValidTestOptionCount++; return; }
    if (!strcmp(OptionPtr,"TestProg.SetDir"))                   // Status               (char *dir); change directory name
    {   EV_CURTP->SetDir(ValuePtr);  ValidTestOptionCount++; return; }
    if (!strcmp(OptionPtr,"TestProg.SetLoadTime"))              // Tester Status        (char *time)
    {   EV_CURTP->SetLoadTime(ValuePtr);  ValidTestOptionCount++; return; }
    if (!strcmp(OptionPtr,"TestProg.SetCalibTime"))             // Tester Status        (char *t)
    {   EV_CURTP->SetCalibTime(ValuePtr);  ValidTestOptionCount++; return; }
    if (!strcmp(OptionPtr,"TestProg.SetMajorId"))               // TestId               (const char*)
    {   EV_CURTP->SetMajorId(ValuePtr);  ValidTestOptionCount++; return; }
    if (!strcmp(OptionPtr,"TestProg.SetMinorId"))               // TestId               (const char*)
    {   EV_CURTP->SetMinorId(ValuePtr);  ValidTestOptionCount++; return; }
#endif

    // int Types
    char *stp = NULL;
    char **ptr = &stp; 
    int i = (int)strtol(ValuePtr, ptr, 10);
    if (stp==ValuePtr) { fprintf(stderr,"Prompt: %s is not a valid parameter for %s!\n", EV_NS(ValuePtr), EV_NS(OptionPtr)); return; }
    // I have an integer from ValuePtr, OK to proceed
    if (!strcmp(OptionPtr,"TestProg.SetCounter"))               // Counters             (int Counter, int Value)
    {   int i2 = (int)atol(stp);
        // fprintf(stderr, "Counter: %d,  Value: %d\n", i, i2);
        EV_CURTP->SetCounter(i, i2);
	ValidTestOptionCount++; return;
    }
    if (!strcmp(OptionPtr,"TestProg.SetDefaultDlogBefore"))     // Datalog              (int b)
    {   EV_CURTP->SetDefaultDlogBefore(i); ValidTestOptionCount++; return; }
    if (!strcmp(OptionPtr,"TestProg.SetDlgSamplingSize"))       // Datalog              (int s)
    {    EV_CURTP->SetDlgSamplingSize(i); ValidTestOptionCount++; return; }
    if (!strcmp(OptionPtr,"TestProg.SetDlgFuncFails"))          // Datalog              (int f)
    {    EV_CURTP->SetDlgFuncFails(i); ValidTestOptionCount++; return; }
    if (!strcmp(OptionPtr,"TestProg.SetBeforeFailCount"))       // Datalog              (int numvec)
    {   EV_CURTP->SetBeforeFailCount(i); ValidTestOptionCount++; return; }
    if (!strcmp(OptionPtr,"TestProg.SetAfterFailCount"))        // Datalog              (int numvec)
    {   EV_CURTP->SetAfterFailCount(i); ValidTestOptionCount++; return; }
    if (!strcmp(OptionPtr,"TestProg.SetNextMajorIdDefault"))    // TestId               (int testidnum)
    {   EV_CURTP->SetNextMajorIdDefault(i); ValidTestOptionCount++; return; }
#ifndef NEVER
    if (!strcmp(OptionPtr,"TestProg.SetTesterUsage"))           // Lot Information      (u_int tusage)
    {   fprintf(stderr,"Prompt: Currently doesn't support TestProg.SetTesterUsage\n"); return; }
    if (!strcmp(OptionPtr,"TestProg.SetHead"))                  // Status               (int testhead)
    {   EV_CURTP->SetHead(i); ValidTestOptionCount++; return; }
    if (!strcmp(OptionPtr,"TestProg.PutRev"))                   // Test Prog TP         (int maj, int min);  Major and Minor program revision
    {   int i2=(int)atol(stp); 
        EV_CURTP->PutRev(i,i2); ValidTestOptionCount++; return; }
    if (!strcmp(OptionPtr,"TestProg.SetMajorId"))               // TestId               (int)
    {    EV_CURTP->SetMajorId(i); ValidTestOptionCount++; return; }
    if (!strcmp(OptionPtr,"TestProg.SetMinorId"))               // TestId               (int)
    {    EV_CURTP->SetMinorId(i); ValidTestOptionCount++; return; }
#endif

    // int16 Types
#ifndef NEVER
    if (!strcmp(OptionPtr,"TestProg.SetBinReport"))             // Summary              (int16 n)
    {    EV_CURTP->SetBinReport(i); ValidTestOptionCount++; return; }
    if (!strcmp(OptionPtr,"TestProg.SetHardResetTime"))         // Function Key Map     (int16 time)
    {    EV_CURTP->SetHardResetTime(i); ValidTestOptionCount++; return; }
    if (!strcmp(OptionPtr,"TestProg.SetTestKey"))               // Function Key Map     (int16 k)
    {    EV_CURTP->SetTestKey(i); ValidTestOptionCount++; return; }
    if (!strcmp(OptionPtr,"TestProg.SetResetKey"))              // Function Key Map     (int16 k)
    {    EV_CURTP->SetResetKey(i); ValidTestOptionCount++; return; }
#endif

    // int32 Types
    if (!strcmp(OptionPtr,"TestProg.SetNextSerial")) {          // Lot Information      (int32 no)
    	EV_CURTP->SetFirstSerial(i);       // Sets ??
	EV_CURTP->SetNextSerial(i);        // Sets the next serial number
	EV_CURTP->SetCurSerial(i);         // Updates the LotInfo Next Serial # field with current serial number from OperatorTool.
        ValidTestOptionCount++; return; }
    if (!strcmp(OptionPtr,"TestProg.SetParamCheck"))            // Performance          (int32 d)
    {    EV_CURTP->SetParamCheck(i); ValidTestOptionCount++; return; }
#ifndef NEVER
    if (!strcmp(OptionPtr,"TestProg.SetLoopNum"))               // Lot Information      (int32 d)
    {    EV_CURTP->SetLoopNum(i); ValidTestOptionCount++; return; }
    if (!strcmp(OptionPtr,"TestProg.SetFirstSerial"))           // Status               (int32 no)   set first serial no
    {    EV_CURTP->SetFirstSerial(i); ValidTestOptionCount++; return; }
    if (!strcmp(OptionPtr,"TestProg.SetCurSerial"))             // Tester Status        (int32 no)   set current serial
    {    EV_CURTP->SetCurSerial(i); ValidTestOptionCount++; return; }
#endif

    fprintf(stderr, "Prompt: %s is not a valid TestProg option for Prompt! Will be skipped.\n", EV_NS(OptionPtr)); 
}

/////////////////////////////////////////////////////////////////////
//
//     ProcessTestProgDataOption
//
/////////////////////////////////////////////////////////////////////
static void ProcessTestProgDataOption(char *OptionPtr, char *ValuePtr)
{
    //  set_expr("TestProgData.TestTemp", "25C", expr_sts)             Cadence invocation
    //  EV_CURTP->set_expr("TestProgData.TestTemp", TestTemperature)   enVision .cxx invocation
    //  print STDOUT "TestProgData.TestTemp 80C\n";                    Prompt program invocation (Perl)
    if (debug) {
        fprintf(stderr, "Process TestProgData Option : OptionPtr = '%s', ValuePtr = '%s'\n", EV_NS(OptionPtr), EV_NS(ValuePtr));
    }

    // diana, 2/02, LTXun19795:  The call below to EV_CURTP->set_expr use to default
    // the last arg to FALSE which meant it was always doing a JamString.
    // Now I want this to also work for TestProgData other than strings.
    // Much of the existing TestProgData is untyped, so when this original code
    // jammed a string that turned the expression into a string. I want that to
    // continue to work the way it use to. So I need to lookup the expression and
    // check its type and continue to do a JamString for EXPR_NONE and EXPR_STRING. 
    boolean jamExpr = TRUE;
    Expr *ee =  BaseSymbol::ExprLookup(OptionPtr);
    if (ee) {
      ExprFundementalType eType = ee->GetFundementalType();
      if (eType == EXPR_NONE  ||  eType == EXPR_STRING)
	jamExpr = FALSE;
    }
    
    if (ee == NULL || !(EV_CURTP->set_expr(OptionPtr, ValuePtr, jamExpr)))
        fprintf(stderr, "Prompt: \"%s\" is not a valid TestProgData expression (Expr). Will be skipped.\n", EV_NS(OptionPtr));
    else
      ValidTestOptionCount++;
}

static void PrintInstructionHelp()
{
    fprintf(stderr,"\n");
    fprintf(stderr,"Command to Print to STDOUT       Parameter              Parameter Type         Description\n");
    fprintf(stderr,"==============================================================================================================================\n");
    fprintf(stderr,">>> TestProg:             (in OperatorTool)\n");
    fprintf(stderr,"TestProg.SetProgName             TheProgName         /* (char *s)              Change TestProg name                         */\n");
    fprintf(stderr,"\n>>> Summary:              (in OperatorTool/Edit/Summary... popup)\n");
    fprintf(stderr,"TestProg.SetUpdateFinal          TRUE | FALSE        /* (boolean b)            Set Update Final After Partial Output        */\n");
    fprintf(stderr,"TestProg.SetClearPartial         TRUE | FALSE        /* (boolean b)            Set Clear Partial After Output               */\n");
    fprintf(stderr,"TestProg.SetClearFinal           TRUE | FALSE        /* (boolean b)            Set Clear Final After Output                 */\n");
    fprintf(stderr,"TestProg.SetUpdateBreakout       TRUE | FALSE        /* (boolean b)            Set Summary by Site                          */\n");
    fprintf(stderr,"\n>>> Comments:             (in OperatorTool/Edit/Comments... popup)\n");
    fprintf(stderr,"TestProg.SetTPHeader             TheTPHeader         /* (char *s)              Set a TestProg Header                        */\n");
    fprintf(stderr,"TestProg.SetTPComment            TheTPComment        /* (char *s)              Set a TestProg Comment                       */\n");
    fprintf(stderr,"TestProg.SetDlgHeader            TheDlgHead          /* (char *s)              Set a Datalog Header                         */\n");
    fprintf(stderr,"TestProg.SetDlgComment           TheDlgCom           /* (char *s)              Set a Datalog Comment                        */\n");
    fprintf(stderr,"TestProg.SetSumHeader            TheHeadSum          /* (char *s)              Set a Summary Header                         */\n");
    fprintf(stderr,"TestProg.SetSumComment           TheSumCom           /* (char *s)              Set a Summary Comment                        */\n");
    fprintf(stderr,"TestProg.SetInitHeader           InitHeader          /* (char *s)              Set a TesterInit&Quick Header                */\n");
    fprintf(stderr,"TestProg.SetInitComment          InitComment         /* (char *s)              Set a TesterInit&Quick Comment               */\n");
    fprintf(stderr,"\n>>> Lot Information:      (in OperatorTool/Edit/Lot Information... popup)\n");
    fprintf(stderr,"TestProg.SetDevice               TheDevice           /* (char *device)         Set the Device name                          */\n");
    fprintf(stderr,"TestProg.SetNextSerial           NextSerial          /* (int32 no)             Set Next Serial #                            */\n");
    fprintf(stderr,"TestProg.SetLotId                TheLotID            /* (char *lotid)          Set Lot ID                                   */\n");
    fprintf(stderr,"TestProg.SetSublotId             SublotId            /* (char *sublotid)       Set SubLot ID                                */\n");
    fprintf(stderr,"TestProg.SetLotStatus            LotStatus           /* enumeration            Set Test/Burn Status                         */\n"); 
    fprintf(stderr,"                                                     /* LotStatus = EV_NEW_TEST | EV_RETEST | EV_UNKNOWN_TEST | EV_PRE_BURN | EV_POST_BURN | EV_UNKNOWN_BURN */\n");
    fprintf(stderr,"TestProg.SetLotStatusToUnknown   <none>              /* ()                     Set Lot Status to Unknown                    */\n");
    fprintf(stderr,"TestProg.SetLotDesc              LotDesc             /* (char *d)              Set Lot Description                          */\n");
    fprintf(stderr,"TestProg.SetProdId               TheProdID           /* (char *prodid)         Set Product ID                               */\n");
    fprintf(stderr,"TestProg.SetFabId                TheFabID            /* (char *fabid)          Set Fabrication ID                           */\n");
    fprintf(stderr,"TestProg.SetWaferId              WaferId             /* (char *waferid)        Set Wafer ID                                 */\n");
    fprintf(stderr,"TestProg.SetPHId                 ThePHID             /* (char *phid)           Set Prober/Handler ID                        */\n");
    fprintf(stderr,"TestProg.SetUser                 User                /* (char *userid)         Set User (in LotInfo only, not in DL/Summary */\n");
    fprintf(stderr,"TestProg.SetOpTime               TheTime             /* (char *optime)         Set Start Time                               */\n");
    fprintf(stderr,"TestProg.SetOperator             TheOperator         /* (char *op)             Set Operator                                 */\n");
    fprintf(stderr,"TestProg.SetShift                Shift               /* (char *shift)          Set Shift                                    */\n");
    fprintf(stderr,"\n>>> Counters:             (in OperatorTool/Edit/Counters... popup)\n");
    fprintf(stderr,"TestProg.SetCounter              Counter Value       /* (int cntr  int value)  Set a Counter with Value                     */\n");
    fprintf(stderr,"TestProg.ResetCounters           <none>              /* ()                     Reset All Counters                           */\n");
    fprintf(stderr,"\n>>> Performance:          (in OperatorTool/Edit/Performance... popup)\n");
    fprintf(stderr,"TestProg.SetParamCheck           ParamCheck          /* (int32 d)              Set Parameter Check : 0 (On), 1 (Off)        */\n");
    fprintf(stderr,"TestProg.SetCheckSpecsOnFlownode TRUE | FALSE        /* (boolean b)            Set Check Specs on FlowNodes                 */\n");
    fprintf(stderr,"\n>>> Datalog:              (in OperatorTool/Setup/Datalog Setup... popup)\n");
    fprintf(stderr,"TestProg.SetDefaultDlogBefore    DefaultDlog         /* (int b)                Set Default Datalog : -1 (Off), 0 (On)       */\n");
    fprintf(stderr,"TestProg.SetDefaultDlogMode      TRUE | FALSE        /* (boolean m)            Set Default Dlog to Buffered/Immediate       */\n");
    fprintf(stderr,"TestProg.SetDlgSamplingSize      DlgSampSize         /* (int s)                Set Dlog Sample Size                         */\n");
    fprintf(stderr,"TestProg.SetDlgFuncFails         DlgFuncFails        /* (int f)                Set Number of Func Fails                     */\n");
    fprintf(stderr,"TestProg.SetBeforeFailCount      CountsBefFail       /* (int numvec)           Set Counts Before Fail                       */\n");
    fprintf(stderr,"TestProg.SetAfterFailCount       CountsAftFail       /* (int numvec)           Set Counts After Fail                        */\n");
    fprintf(stderr,"\n>>> TestID:              (in OperatorTool/Setup/Testid... popup)\n");
    fprintf(stderr,"TestProg.SetGeneratorString      GeneratorStr        /* (char *s)              Format of MajorID Generation                 */\n");
    fprintf(stderr,"TestProg.SetNextMajorIdDefault   NxtMajIdDef         /* (int NextMajorIDNum);  Set Next MajorID Value                       */\n");
    fprintf(stderr,"TestProg.SetMode                 CONCAT | ADD        /* enumeration            Concats/Adds MajorID with/to MinorID         */\n");
    fprintf(stderr,"TestProg.SetConcatString         ConcatString        /* (char *c)              Concatenation Separator                      */\n");
    fprintf(stderr,"\n>>> Active Objects:\n");
    fprintf(stderr,"TestProg.SetActiveTrigger        MyTriggerObject     /* Object Name            Set Active Trigger            (OperatorTool) */\n");
    fprintf(stderr,"TestProg.SetActiveExtIntf        MyExtIntfObject     /* Object Name            Set Active External Interface (OperatorTool) */\n");
    fprintf(stderr,"TestProg.SetActiveLoadboard      MyLoadBoardObject   /* Object Name            Set Active Adapterboard       (OperatorTool) */\n");
    fprintf(stderr,"TestProg.SetActiveNewFlow        MyFlowObject        /* Object Name            Set Active Flow               (OperatorTool) */\n");
    fprintf(stderr,"TestProg.SetActiveBinMap         MyBinMapObject      /* Object Name            Set Active Hardware BinMap    (OperatorTool) */\n");
    fprintf(stderr,"TestProg.SetActiveWaferMap       MyWaferDscrptObject /* Object Name            Set Active WaferMap           (OperatorTool) */\n");
    fprintf(stderr,"\n>>> Mode/Status:\n");
    fprintf(stderr,"TestProg.SetExec                 ExecuteMode         /* enumeration            Set ExecuteMode                              */\n");
    fprintf(stderr,"                                                     /* ExecuteMode = EV_EX_SINGLE | EV_EX_LOOP | EV_EX_LOOPN               */\n");
    fprintf(stderr,"\n>>> Datalog/Override Filters:\n");
//    fprintf(stderr,"TestProg.SetBreakFilter          BreakState          /* enumeration            Set Breakpoint State                         */\n");
//    fprintf(stderr,"                                                     /* BreakState = EV_FILTER_OFF | EV_FILTER_ON | EV_FILTER_FAIL_ONLY | EV_FILTER_AS_TRIG */\n");
//    fprintf(stderr,"TestProg.SetTraceFilter          TraceState          /* enumeration            Set Trace State                              */\n");
//    fprintf(stderr,"                                                     /* TraceState = EV_FILTER_OFF | EV_FILTER_ON | EV_FILTER_FAIL_ONLY | EV_FILTER_AS_TRIG */\n");
    fprintf(stderr,"TestProg.SetDlogFilter           DlogState           /* enumeration            Set Datalog State                            */\n");
    fprintf(stderr,"                                                     /* DlogState = EV_FILTER_OFF | EV_FILTER_ON | EV_FILTER_FAIL_ONLY | EV_FILTER_AS_TRIG  */\n");
    fprintf(stderr,"TestProg.SetFailOverRideFilter   OverrideState       /* enumeration            Set Override State                           */\n");
    fprintf(stderr,"                                                     /* OverrideState = EV_FILTER_OFF | EV_FILTER_ON | EV_FILTER_AS_TRIG    */\n");
    fprintf(stderr,"\n");

    fprintf(stderr,"For TestProgData expressions, specify the expression name, followed by its value. Check the file\n");
    fprintf(stderr,"    \'.../customer/include/TestProgData.hxx\' for available expressions.\n");
    fprintf(stderr,"    Examples:  print STDOUT \"TestProgData.TestTemp 80C\\n\";       ( String )\n");
    fprintf(stderr,"               print STDOUT \"TestProgData.LotBurnInTime 10\\n\";   ( Integer )\n");
    fprintf(stderr,"\n");

    fprintf(stderr,"For TestOptions, specify the name of the TestOption, followed by its value.\n");
    fprintf(stderr,"    Examples:  print STDOUT \"ExecFocusCal TRUE\\n\";       ( Boolean )\n");
    fprintf(stderr,"               print STDOUT \"SomeNumeric 7\\n\";           ( Integer )\n");
    fprintf(stderr,"               print STDOUT \"SomeString \'Savannah\'\\n\";   ( String, notice the single quotes bracketing the User string. )\n");
    fprintf(stderr,"\n");

    fprintf(stderr,"For Expressions, specify the keyword 'Expression', followed by an enVision Library Function (see Help - Expressions)\n");
    fprintf(stderr,"    or by a User-developed UserFunction (see Help - Developing Methods, User Functions).\n");
    fprintf(stderr,"    Examples:  print STDOUT \"Expression IncCounter(4)\\n\";\n");
    fprintf(stderr,"               print STDOUT \"Expression system('/bin/date > TimeStamp')\\n\";\n");
    fprintf(stderr,"               print STDOUT \"Expression SetProductionInfoData($args_list)\\n\";\n");
    fprintf(stderr,"==============================================================================================================================\n\n");

#ifndef NEVER
    fprintf(stderr,"// Tester Status\n");
    fprintf(stderr,"TestProg.SetTsName             TsName       /* Tester Status         (char *tshost);                     */\n");
    fprintf(stderr,"TestProg.SetTcName             TcName       /* Tester Status         (char *tchost);                     */\n");
    fprintf(stderr,"TestProg.SetTesterType         TesterType   /* Tester Status         (char *testertype);                 */\n");
    fprintf(stderr,"TestProg.SetTesterUsage        TesterUsage  /* Lot Information       (u_int tusage);                     */\n");
    fprintf(stderr,"TestProg.SetLoadTime           LoadTime     /* Tester Status         (char *time);                       */\n");
    fprintf(stderr,"// enumerated types\n");
    fprintf(stderr,"TestProg.SetUserMode           NORMAL       /* User Mode (user_mode new_mode), enum user_mode {NORMAL, TRILLIUM};     */\n");
    fprintf(stderr,"TestProg.SetRunMode            EV_TP_LOAD   /* Status (EV_RUNMODE);       enum EV_RUNMODE  {EV_TP_LOAD, EV_TP_TEST, EV_TP_RETEST}; */\n");
    fprintf(stderr,"TestProg.SetFail               EV_FAIL_STOP /* Status (EV_FAILMODE mode); enum EV_FAILMODE {EV_FAIL_STOP, EV_FAIL_CONTINUE}; */\n");
    fprintf(stderr,"// BaseSymbol types\n");
    fprintf(stderr,"TestProg.UnSetActiveFlow       << not supported >>\n");
    fprintf(stderr,"TestProg.UnSetActiveLoadboard  << not supported >>\n");
    fprintf(stderr,"// no parameters required\n");
    fprintf(stderr,"TestProg.Execute                            /* Status                (); execute test prog               */\n");
    fprintf(stderr,"TestProg.Reset                              /* Status                (); reset test prog                 */\n");
    fprintf(stderr,"TestProg.ClearFSum                          /* Summary               (); clear final summary             */\n");
    fprintf(stderr,"TestProg.ClearHSum                          /* Summary               (); clear bin history               */\n");
    fprintf(stderr,"TestProg.ClearPSum                          /* Summary               (); clear partial summary           */\n");
    fprintf(stderr,"TestProg.FinalSum                           /* Summary               (); output Final summary            */\n");
    fprintf(stderr,"TestProg.PartialSum                         /* Summary               (); output partial summary          */\n");
    fprintf(stderr,"TestProg.SetBinReport          BinReport    /* Summary               (int16 n);                          */\n");
    fprintf(stderr,"TestProg.SetFlow                            /* Test Prog TP          (); Set flow tree to be executed    */\n");
    fprintf(stderr,"TestProg.EndCal                             /* Test Prog TP          ();                                 */\n");
    fprintf(stderr,"TestProg.StartCal                           /* Test Prog TP          ();                                 */\n");
    fprintf(stderr,"// boolean types\n");
    fprintf(stderr,"TestProg.SetLoadboard          TRUE         /* Test Prog TP          (boolean cal)     { DoCalLoadboard = cal; }      */\n");
    fprintf(stderr,"TestProg.SetLoadCalTables      TRUE         /* Test Prog TP          (boolean restore) { RestoreCalTables = restore; }*/\n");
    fprintf(stderr,"// char* types\n");
    fprintf(stderr,"TestProg.SetDir                /the/dir     /* Status                (char *dir); change directory name  */\n");
    fprintf(stderr,"TestProg.SetCalibTime          CalibTime    /* Tester Status         (char *t);                          */\n");
    fprintf(stderr,"TestProg.SetMajorId            MajorId      /* TestId                (const char*);                      */\n");
    fprintf(stderr,"TestProg.SetMinorId            MinorId      /* TestId                (const char*);                      */\n");
    fprintf(stderr,"// int types\n");
    fprintf(stderr,"TestProg.BinHist               Hist         /* Summary               (int number);  output bin history   */\n");
    fprintf(stderr,"TestProg.SetHead               Head         /* Status                (int testhead);                     */\n");
    fprintf(stderr,"TestProg.PutRev                Rev                                                                         \n");
    fprintf(stderr,"TestProg.SetHardResetTime      HardResTime  /* Function Key Map      (int16 time);                       */\n");
    fprintf(stderr,"TestProg.SetTestKey            TestKey      /* Function Key Map      (int16 k);                          */\n");
    fprintf(stderr,"TestProg.SetResetKey           ResetKey     /* Function Key Map      (int16 k);                          */\n");
    fprintf(stderr,"TestProg.SetMajorId            MajorId      /* TestId                (int);                              */\n");
    fprintf(stderr,"TestProg.SetMinorId            MinorId      /* TestId                (int);                              */\n");
//  fprintf(stderr,"TestProg.IncCounter            Counter IncrValue   /* (char *s)      Increment a Counter with IncrValue  (OperatorTool) */\n");
    fprintf(stderr,"// int32 types\n");
    fprintf(stderr,"TestProg.SetLoopNum            LoopNum      /* Lot Information       (int32 d);                          */\n");
    fprintf(stderr,"*** TestProg.SetFirstSerial    FirstSerial  /* (int32 no, ev_SiteNumber site = ev_AllSites) Set first Serial #     */\n");
    fprintf(stderr,"*** TestProg.SetCurSerial      CurSerial    /* (int32 no)             Set current Serial #                         */\n");
#endif
}

/////////////////////////////////////////////////////////////////////
// This routine reads the socket from ChildClient until it gets '.\n'
// then it terminates.  Each legal line with a TestOption parameter
// name followed by the desired value will be written to the TestOption
// shared memory.  return(0) for eof, otherwise return(1)
/////////////////////////////////////////////////////////////////////
static int str_echo(int sockfd)
{
    int n = 0, done = 0;
    char  line[512], cline[512];
    char *OptionPtr = NULL, *ValuePtr = NULL;
    // Loop through User program, parsing all TestProg.xxxxx options
    while (!done) {
        n = readline(sockfd, line, 512);
        if (n == 0) return(0);                                  // connection terminated EOF
        else if (n < 0) err_dump("Prompt str_echo: readline error");
        if (line[0] == '.') done = 1;                           // last TestProg.xxxxx option
        if ((!done) && (line[0]!='#')) {   
	    strcpy(cline,line);  cline[strlen(cline)-1]='\0';   // delete \n 
            OptionPtr=cline; 
            ValuePtr=strchr(cline,' '); 
            if (ValuePtr != NULL) {
	        *ValuePtr='\0';    ValuePtr++;   while (*ValuePtr==' ') ValuePtr++;
                if (strlen(OptionPtr)<=0) { break; }            // quit listening, we must have an option
                if ((strlen(ValuePtr)<=0) && (!strstr(OptionPtr,"TestProg."))) { break; }  // quit listening 

                // For strings that have '|' for embedded '\n', make the substitution here
                for (int i = 0; i < strlen(ValuePtr); i++) { if (*(ValuePtr+i) == '|') *(ValuePtr+i) = '\n'; }

                // Execute functions of TestProg 
                if (strstr(OptionPtr,"TestProg.")) ProcessTestProgramOption(OptionPtr, ValuePtr);
                else
		// Execute functions of TestProgData            ( new capability added 000619, SPR LTXun11284 )
		if (strstr(OptionPtr, "TestProgData.")) ProcessTestProgDataOption(OptionPtr, ValuePtr);
		else
		// Execute Expressions
		if (!strcmp(OptionPtr, "Expression")) {
		    if (debug) {
		        fprintf(stderr, "Expression processing started\n");
			fprintf(stderr, "OptionPtr = '%s'\n", OptionPtr);
			if (*ValuePtr != '\0')
			    fprintf(stderr, "ValuePtr  = '%s'\n", ValuePtr);
		    }
		    //if (!strcmp(OptionPtr, "Expression")) {
		    Expr SomeExpression (ValuePtr);    // Expression anyExpressionString
		    (void)SomeExpression.GetValue();   // use InstantExpr(...) instead
		    ValidTestOptionCount++;
		    //}
		} 
                else {
                    // Update and/or Create User TestOptions (OperatorVariables (OpVars))
                    if (TR_SymbolExists(EV_NS(OptionPtr))) {
		        if (debug) fprintf(stderr, "TestOption processing (updating) started\n");
                        EVO_Option *obj_ptr = (EVO_Option *) TR_FindSymbol(OptionPtr, EV_TEST_OPTIONS);
                        if (obj_ptr != NULL)  {   
                            Expr *MyExpr = obj_ptr->GetContent();
                            if (MyExpr->Change(ValuePtr)) ValidTestOptionCount++;
                            else fprintf(stderr,"Prompt: This input was not valid: %s %s\n", EV_NS(OptionPtr), EV_NS(ValuePtr));
                        }
                        if (debug) fprintf(stderr, "Setting TestOption %-18s to %-10s\n", EV_NS(OptionPtr), EV_NS(ValuePtr));
                    } else {
		        if (debug) fprintf(stderr, "TestOption processing (creating) started\n");
		        // TestOption did not exist, so create one
			//SharedMemory::lock shmLock;
                        // Create shared memory TestOptions
                        EVO_OptionArray *options = EV_CURTP->GetOptionArray();
	                int row = 0;
                        EVO_Option *option_rec = NULL;
                        while ((option_rec = (*options)[row].dref()) != NULL) { row++; }
                        option_rec = new(BASE_SHMINFO) EVO_Option(OptionPtr); 
                        if (option_rec == NULL)  {
                           fprintf(stderr,"Prompt: Could not create TestOption for this input: %s %s\n", EV_NS(OptionPtr), EV_NS(ValuePtr));
                        } else {
                            // Set the value
                            option_rec->SetContent(ValuePtr, ev_False);
                            (*options)[row] = *option_rec;
                            //option_rec->Register((int) tr_sp -> OperatorToolWinID);
                            //option_rec->Register(EV_CURTP->WindowIDs[0]);
                            if (debug) fprintf(stderr, "Setting TestOption %-18s to %-10s\n", EV_NS(OptionPtr), EV_NS(ValuePtr));
                        }
                    }
                }
            }
        }
        // Could echo back here, but nobody is listening
        // if (writen(sockfd, line,n) != n) err_dump("str_echo: writen error");
    }
    return(1);
}

/////////////////////////////////////////////////////////////////////
// This routine separates the arguments, like -fg from the string
// passed into char *strg and puts them in the global array My_argv[].
// This will be used later by execvp to spawn:
//    xterm -bg red -fg white -e ChildClient port# UserProgram
/////////////////////////////////////////////////////////////////////
static void Extract_Arguments(char *strg)
{
    char *ap = NULL,*start = NULL,*stop = NULL;
    char tempargs[256];
    ap=(char *)tempargs;
    if ((strg!=NULL) && (strg[0]!='\0') && (strlen(strg) > 0)) {
        tempargs[0]='\0';
        if ((strg!=NULL) && (strg[0]!='\0')) strcpy(tempargs,strg);
        while (numargs<100) {
            while (*ap==' ') ap++;                              // move to non-space 
            if (*ap != '\0') start=ap; else break;
            while ((*ap!=' ') && (*ap!='\0'))ap++;              // move to next space 
            stop=ap; 
            if ((stop-start)<255) {
                char tmparg[256],*ptmp = NULL;
                strncpy(tmparg,start,stop-start);
                tmparg[stop-start]='\0';
                if ((ptmp=strstr(tmparg,"-wait"))!=NULL) {
                    if (((strlen(tmparg))==5) && (*ap==' ')) {
                        while (*ap==' ') ap++;                  // move to non -pace
                        if ((*ap>='0') && (*ap<='9')) {   
                            AcceptDelay=atoi(ap); 
                            while ((*ap !=' ') && (*ap!='\0')) ap++; // move to next space
                        } 
                        else fprintf(stderr, "Prompt: Number not found after -wait, remaining string = %s\n", EV_NS(ap));
                    }
                    else {
                        if ((*(ptmp+5)>='0') && (*(ptmp+5)<='9')) AcceptDelay=atoi(ptmp+5); 
                        else fprintf(stderr, "Prompt: Problem reading your -wait, string was = %s\n", EV_NS(tmparg));
                    }
                }
                else  strcpy(My_argv[numargs++],tmparg);
                if (debug)
                    fprintf(stderr,"Prompt: Argument in '%s' was '%s'\n", EV_NS(strg), EV_NS(My_argv[numargs-1]));
                if (numargs>98) {
                    fprintf(stderr,"Prompt: Too many args in XtermDashOptions\n"); 
                    break; 
                }
            }
            if (*ap == '\0')  break;
        }
    }
}
            
//################################################################# Execute
//#                                                                       #
//#  This is the actual main UserFunction, where execution starts.        #
//#  See header of this program for input parameters.                     #
//#                                                                       #
//#########################################################################
ExprValueType expr_prompt( EXPR_FUNC_ARGS )
{
    EXTRACT_EXPR_FUNC_ARGS4( float_reference, sProgramLaunchString, sLaunch_in_an_Xterm, sXtermDashOptions );

    if (Expr::GetProcessType() != EXPR_PROC_EXEC)
        return *float_reference.GetFloatPtr();
   
    const char* ProgramLaunchString  = sProgramLaunchString.GetCharPtr();
    const char* XtermDashOptions     = sXtermDashOptions.GetCharPtr();
    boolean Launch_in_an_Xterm = FALSE;
    if (sLaunch_in_an_Xterm.GetValue() != 0.0)
        Launch_in_an_Xterm = TRUE;
   
    int  n               = 0,i=0,arg=0,sockfd = 0, newsockfd = 0, childpid=-1;
    char OP[1024];                      // temporary holder for changed options string
    pname                = "Prompt UserFunction in Ev_exec";
    char *pp = NULL;
    char MyProgramLaunchString[2048];
    //char EnvProgramLaunchString[2048];
    struct sockaddr_in cli_addr, serv_addr;

    MyProgramLaunchString[0] = '\0'; 

    AcceptDelay = 11;                   // this will be set to a different integer if user passes -waitNN
    ValidTestOptionCount = 0;           // this will be incremented after each test option is set.
    // Quit if no command given 
    if ((ProgramLaunchString==NULL) || (ProgramLaunchString[0]=='\0')) 
    {
       fprintf(stderr,"Prompt function: No User Command given in Argument 1\n");
       *float_reference.GetFloatPtr() = FALSE; 
       return(FALSE);
    }
    else
    {   // Add the appropriate directory to the front of the program launch string
        if ((ProgramLaunchString[0]=='.') && (ProgramLaunchString[1]=='/'))
	{
            char tmp[2048];
	    char *ptrtmp = NULL;
	    strcpy(tmp, EV_CURTP->GetDir());
	    ptrtmp = strrchr(tmp, '/');
	    
	    if (ptrtmp != NULL)
	    {
		*ptrtmp	= '\0';
		strcpy(MyProgramLaunchString,tmp);
		strcat(MyProgramLaunchString,"/");
		strcat(MyProgramLaunchString,ProgramLaunchString+2);
	    }
	    else
	    {
		fprintf(stderr,"Prompt Warning: If you use the -load option in ConnectTool,\n");
		fprintf(stderr,"                your Prompt function will not work with ./ ,\n");
		fprintf(stderr,"                until you .eva save your program once or\n");
		fprintf(stderr,"                if your executable is in your path.\n");
		strcpy(MyProgramLaunchString,ProgramLaunchString+2);
	    }
	}
        else if ( (ProgramLaunchString[0]=='.') && (ProgramLaunchString[1]=='.') && (ProgramLaunchString[2]=='/') )
	{
            char tmp[2048];
	    char *ptrtmp = NULL;
	    strcpy(tmp,EV_CURTP->GetDir());
	    ptrtmp = strrchr(tmp,'/');
	    
	    if (ptrtmp != NULL)
	    {
		*ptrtmp	= '\0';
		strcpy(MyProgramLaunchString,tmp);
		strcat(MyProgramLaunchString,"/../");
		strcat(MyProgramLaunchString,ProgramLaunchString+3);
	    }
	    else
	    {
		fprintf(stderr,"Prompt Warning: If you use the -load option in ConnectTool,\n");
		fprintf(stderr,"                your Prompt function will not work with ./ ,\n");
		fprintf(stderr,"                until you eva save your program once or\n");
		fprintf(stderr,"                if your executable is in your path.\n");
		strcpy(MyProgramLaunchString,ProgramLaunchString+3);
	    }
	}
	else
	{
	    if ( (ProgramLaunchString[0]=='~') && (ProgramLaunchString[1]=='/'))
	    {
	        snprintf(MyProgramLaunchString,sizeof(MyProgramLaunchString),"%s/%s",getenv("HOME"),ProgramLaunchString+2);
	    }
	    else { strcat(MyProgramLaunchString,ProgramLaunchString);}
	}
	// Replace any $env variables with appropriate string (Hack for Bill Kordes)

	char NewString[2048],NewEnv[2048];
	int t = 0,GotDollar = 0,EnvCount = 0;

	NewString[0] = '\0'; 
	GotDollar = 0; 
	NewEnv[0] = '\0'; EnvCount=0; 
	for (t = 0; t < strlen(MyProgramLaunchString)+1; t++)
	{
	    if (MyProgramLaunchString[t]=='$')  {GotDollar = 1; }
	    else
	    {
		if (GotDollar==1) 
		{
		    if ((MyProgramLaunchString[t]=='/') || (MyProgramLaunchString[t]=='\0'))
		    {
				GotDollar = 0;
				if (getenv(NewEnv)) 
				{
					strncat(NewString,getenv(NewEnv), 2040); 
					NewEnv[0]='\0';
					EnvCount=0; 
				}
				else
				{
					strncat(NewString, "$", sizeof(NewString) - strlen(NewString) - 1);
					strncat(NewString, NewEnv, sizeof(NewString) - strlen(NewString) - 1); 
					NewEnv[0] = '\0';
					EnvCount = 0; 
				}
				if (MyProgramLaunchString[t]=='/') 
				{
					strncat(NewString,"/", sizeof(NewString) - strlen(NewString) - 1);
				}
			}
		    else { NewEnv[EnvCount++] = MyProgramLaunchString[t]; NewEnv[EnvCount]='\0';}
		}
		else
		{
		    int L	   = strlen(NewString);
		    NewString[L]   = MyProgramLaunchString[t];
		    NewString[L+1] = '\0';
		}
		    
	    }
	    // if (debug) fprintf(stderr,"%-10d %s\n", t,EV_NS(NewString));
	}
	strcpy(MyProgramLaunchString, NewString);
    }

    debug = HelpFlag = 0;
    numargs = 0;
    if ((XtermDashOptions!=NULL) && (XtermDashOptions[0]!='\0'))  
        strcpy(OP, XtermDashOptions);
    else strcpy(OP, "     ");
    // Set debug mode 'On' if -debug in XtermDashOptions
    pp=strstr(OP, "-debug"); 
    if (pp != NULL) { debug = 1; *pp = '\0'; }
    // Set help mode 'On' if -help in XtermDashOptions
    pp = strstr(OP, "-help"); 
    if (pp != NULL) { HelpFlag = 1; *pp = '\0'; }

    for (i=0; i<100; i++) { My_argv[i][0]='\0'; Pargv[i]=My_argv[i]; }

    if (debug) fprintf(stderr,"Command to execute = '%s'\n", EV_NS(MyProgramLaunchString));
    if (debug) fprintf(stderr,"Launch_in_an_Xterm = %d\n", Launch_in_an_Xterm);
    if (debug) fprintf(stderr,"XtermDashOptions   = '%s'\n", EV_NS(XtermDashOptions));
    if (HelpFlag) { PrintInstructionHelp(); }
    if (debug) fprintf(stderr,"Opening the TCP socket...\n");
    // Open a TCP socket (an Internet stream socket )
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0)
        err_dump("server: can't open stream socket");
    
    if (debug) fprintf(stderr,"Getting Ready to bind socket...\n");
    // Bind our local address so that the client can sent to us. 
    memset((char *) &serv_addr, (char)0, sizeof(serv_addr));
    serv_addr.sin_family      = AF_INET;
    serv_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    serv_addr.sin_port        = htons(0); // let sys pick number
    if ( (::bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0 ) ) {
        fprintf(stderr,"Prompt Function: Could not Bind to socket.\n");
        fprintf(stderr,"Prompt Function: Check the parameters passed tp Prompt().\n");
        fprintf(stderr,"Prompt Function: example usage: Prompt('UserProgram', TRUE, '-bg red')\n");
        *float_reference.GetFloatPtr() = FALSE; 
        return(FALSE);
    }
    struct sockaddr_in server;
    socklen_t length = sizeof( server);
    if (getsockname(sockfd, (struct sockaddr *)&server, &length) < 0) {
        fprintf(stderr,"Prompt Function: Could not Getsockname of socket.\n");
        fprintf(stderr,"Prompt Function: Check the parameters passed to Prompt().\n");
        fprintf(stderr,"Prompt Function: example usage: Prompt('UserProgram', TRUE, '-bg red')\n");
    }

    // Fill up the argv array "Pargv" with command line arguments
    //                                                  argv[0] [1..n]      [n+1]   [n+2]    [n+3] [n+4]      
    if (Launch_in_an_Xterm) {                        // Xterm   DashOptions  -e  ChildClient port# UserProgram
        strcpy(My_argv[numargs++],  "xterm");        // the command 
        Extract_Arguments(OP);
        strcpy(My_argv[numargs++],  "-e");           // -e argument added 
        sprintf(My_argv[numargs++], "ChildClient");
        sprintf(My_argv[numargs++], "%d", ntohs(server.sin_port));
        if (strlen(MyProgramLaunchString) > 0)
            strncpy(My_argv[numargs++], MyProgramLaunchString, 255); // the command
        if (strncmp(MyProgramLaunchString, excluded_command, strlen(excluded_command)) != 0)
        {
            sprintf(My_argv[numargs++], " %s", EV_NS(EV_CURTP->GetDir()));
        }
    }            
    //                                                               argv[0]     [1]     [2]      [3..n]
    else {                                           // no Xterm..   ChildClient port# UserProgram DashOptions
                                                     // no Xterm wanted, User Program will use Ev_exec window.
        strcpy(My_argv[numargs++],  "ChildClient");  // the command for argv[0]
        sprintf(My_argv[numargs++], "%d", ntohs(server.sin_port));
        if (strlen(MyProgramLaunchString) > 0)
            strncpy(My_argv[numargs++], MyProgramLaunchString, 255); // the command
        if (strncmp(MyProgramLaunchString, excluded_command, strlen(excluded_command)) != 0)
        {
            sprintf(My_argv[numargs++], " %s", EV_NS(EV_CURTP->GetDir()));
        }
        Extract_Arguments(OP);
    }
    
    Pargv[numargs]=NULL; // execvp needs this NULL to know when to stop looking at args
    listen(sockfd, 5);
    
    int done = 0;
    socklen_t clilen = sizeof(cli_addr);
    childpid = fork();
    if ( childpid < 0 ) err_dump("Prompt server: fork error");
    else {
        if (childpid ==0) { // Child Code
	    int total = getdtablesize();
	    for (int u = 4; u < total; u++) close(u);           // close all the I/O except for stdio, stdout, stderr
	    if (debug) {
	        for (int q=0; q<100; q++) {
		    if (Pargv[q]!=NULL) 
		        fprintf(stderr,"Prompt Child: argv[%2d] = '%s'\n", q, EV_NS(Pargv[q]));  
		    else break; 
		}
	    }
	    if (Launch_in_an_Xterm)
	        execvp("xterm", Pargv);                         // This is the actual Xterm, spawn
	    else execvp("ChildClient", Pargv);                  // This is ChildClient, spawn
	    fprintf(stderr,"Prompt Child: ChildClient not in your path.\n");
	    exit(0); // never reached. Child morfed into Xterm or ChildClient
	}
            else  {  // Parent code
	        while (!done) {  // Wait for client connection 
		    if (debug) fprintf(stderr,"Prompt Parent: AcceptDelay being used is %d\n", AcceptDelay);
		    int TryCount=0,GoodAccept=0;
		    while ((TryCount++<AcceptDelay) && (!GoodAccept)) {
		        newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &clilen);
			if (newsockfd < 0) sleep(1);
			else { 
			    done = str_echo(newsockfd);         // Get lines from ChildClient/UserProgram
			    done = 1;                           // This will stop us from doing the while again after one launch
			    GoodAccept = 1;                     // Get out of accept loop
			    close(newsockfd); close(sockfd);    // Done, get out
			}
		    }
		    if (GoodAccept==0) {                        // Never connected, get out with error and return false
		        done = 1;
			close(sockfd);  // Done , Get out
			fprintf(stderr,"Prompt Parent: returning FALSE because ChildClient never\n");
			fprintf(stderr,"               connected back to me\n");
			fprintf(stderr,"Prompt Parent: errno=%d ...", errno); perror(NULL);
			fprintf(stderr,"Prompt Parent: If you are on an extremely slow system\n");
			fprintf(stderr,"               you can extend this timeout by placing a -waitNN in the\n");
			fprintf(stderr,"               3rd parameter of your Prompt() function call.\n");
			fprintf(stderr,"               NN is the integer number of seconds to wait, ");
			fprintf(stderr,"               10 seconds is the default.\n");
			fprintf(stderr,"               The -waitNN option will be stripped off before calling Xterm.\n");
			*float_reference.GetFloatPtr() = FALSE; 
			return(FALSE);
		    }
		}
            }
    }
    if (debug) fprintf(stderr, "\n>>> Number of TestProgramOptions processed: %d\n", ValidTestOptionCount);
    if (ValidTestOptionCount == 0) {
        *float_reference.GetFloatPtr() = FALSE; 
	return(FALSE);
    } else {
        *float_reference.GetFloatPtr() = TRUE; 
	return(TRUE);
    }
}

// Local Variables:
// c-file-style: "Ellemtel"
// mode: c++
// End:
