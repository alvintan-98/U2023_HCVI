

 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : ltx_menus.cxx                
        VERSION NO.     : 1.14
        FILE CREATED    : 11/29/12 14:31:30
        PREVIOUS DELTA  : 03/27/12 07:59:41
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.ltx_menus.cxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  ltx_menus.cxx                    ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***        1.1     04/27/00    First releae of ltx_menus            ***/
/***        1.2     01/15/01    Replace sendExtIntfCommand with      ***/
/***                            HandlerQuery                         ***/
/***  dvo   1.3     01/17/01    Add TesterProfile for ProductionMenu ***/
/***  dvo   1.4     01/17/01    Switch to include TIStdglobal.hxx    ***/
/***  dvo   1.5     08/12/01    GetEIMTesterProfileEvents before     ***/
/***                            writing OperatorMenu TesterProfile   ***/
/***                            event                                ***/
/***  dvo   1.6     08/19/01    Use handlerpolling to control polling***/
/***  dvo   1.7     08/19/01    Eliminate handlerpolling             ***/
/***  dvo   1.8     12/31/01    Move loop to wait for end of test on ***/
/***                            keyboard interrupt to OperatorIntfce ***/
/***  dvo   1.9     05/08/03    Add CheckIfProgramLoaded             ***/
/***  dvo   1.10    08/16/03    Move OPERATOR_MENU_END into the code ***/
/***                            for OperatorMenu to avoid out of     ***/
/***                            order TESTING_BEGIN                  ***/
/***  msh   1.11    11/26/03    Include UserInterfaceUtilities.hxx   ***/
/***  phb   1.12    03/07/12    Coverity Fixes                       ***/
/***  phb   1.13    03/17/12    Coverity - added null terminater to  ***/
/***                            buf in handleStdIn(), changed filename**/
/***                            to strlen(filename)>0 in executeSave ***/
/***  phb   1.14    03/26/12    Coverity Fix clear buf in handleStdIn***/
/***                                                                 ***/
/***********************************************************************/

//////////////////////////////////////////////////////////////////////
//             copyright 1999, LTX Corporation, Westwood, MA
//
// 
// evxa_basic_input.cxx  --  This program will demonstrate the basic
//                     features of the EVXA library, performing
//                     useful operations using the different classes
//                     that are provided in the library.
//
//
//
//  This file is used to handle all the user input.  All functions that
//  are created to talk to the tester can be placed here.
//
//  Revision History:
//
//  99-10-19  Yufeng Xiong   Added test case for is_cadence_program_changed
//  99-05-11  Jim Panopulos  Created
//////////////////////////////////////////////////////////////////////

#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <EVXASupport.hxx>
#include <UserInterfaceUtilities.hxx>
#include <TIStdglobal.hxx>


//---- External Globals -----------------------------------------------------
extern struct TesterObjectsStruct TesterObjects;
extern int exitServerLoop;  //Flag to quit server loop
extern int testerReconnect; //Flag to reconnect to tester.

//---- Globals --------------------------------------------------------------
int startTestOn = 0;
int resultsOn = 0;
int evxioResponseFlag = 0;



//-----------------------------------------------------------------
void executeStart()
{
  if(CheckIfProgramLoaded()) { //program is loaded so execute test
    startTestOn = 1;  
    TesterObjects.Program->clearStatus();
    if(TesterObjects.Program->start(EVXA::NO_WAIT) != EVXA::OK) {
      const char *errbuf = TesterObjects.Program->getStatusBuffer();
      fprintf(stderr, "ERROR executeStart: %s\n", errbuf);
      TesterObjects.Program->clearStatus();
    }
  }
  else
    fprintf(stdout, "Program not loaded\n");
}




//---------------------------------------------------------------
void executeLoad(char *data)
{
  if(CheckIfProgramLoaded()) {
    fprintf(stdout, "Program already loaded\n");
    return;
  }

  int buflen = strlen(data);
  data[buflen-1] = '\0'; //get rid of RETURN char.
  char *parseString = strtok(data, " ");  // get the command
  parseString = strtok(NULL, " ");
  if (parseString != NULL) {
    TesterObjects.Program->clearStatus();
    if(TesterObjects.Program->load(parseString, EVXA::WAIT) != EVXA::OK) {
      const char * errBuf = TesterObjects.Program->getStatusBuffer();
      fprintf(stderr, "ERROR Program Load: %s\n", errBuf);
      TesterObjects.Program->clearStatus();
    } else {
      fprintf(stderr, "Loading program %s, please wait ..\n", parseString);
    }
  }
  else
    fprintf(stderr, "ERROR executeLoad: load <file> (no file found)\n");
}

//-----------------------------------------------------------------
void executeUnLoad()
{
  if(CheckIfProgramLoaded()) { //program is loaded so ok to unload
    TesterObjects.Program->clearStatus();
    if(TesterObjects.Program->unload(EVXA::NO_WAIT) != EVXA::OK) {
      const char *errBuf = TesterObjects.Program->getStatusBuffer();
      fprintf(stdout, "ERROR Program Unload: %s\n", errBuf);
      TesterObjects.Program->clearStatus();
    }
  }
  else
    fprintf(stdout, "Program not loaded\n");
}



//----------------------------------------------------------------
void executeAbortSave()
{
  if(!CheckIfProgramLoaded()) { // program not loaded so return
    fprintf(stdout, "Program not loaded\n");
    return;
  }

  TesterObjects.Program->clearStatus();
  if(TesterObjects.Program->sendObjectmanAbort() != EVXA::OK) {
    const char *errBuf = TesterObjects.Program->getStatusBuffer();
    fprintf(stdout, "ERROR Abort Save: %s\n", errBuf);
    TesterObjects.Program->clearStatus();
  }
}
      


//-----------------------------------------------------------------
void executeReset()
{
  if(CheckIfProgramLoaded()) { //program is loaded so ok to reset
    TesterObjects.Program->clearStatus();
    if(TesterObjects.Program->reset() != EVXA::OK) {
      const char *errBuf = TesterObjects.Program->getStatusBuffer();
      fprintf(stdout, "ERROR Program Reset: %s\n", errBuf);
      TesterObjects.Program->clearStatus();
    }
  }
  else
    fprintf(stdout, "Program not loaded\n");
}



//-----------------------------------------------------------------
void executeHardReset()
{
  if(CheckIfProgramLoaded()) { //program is loaded so ok to reset
    TesterObjects.Program->clearStatus();
    if(TesterObjects.Program->reset() != EVXA::OK) {
      const char *errBuf = TesterObjects.Program->getStatusBuffer();
      fprintf(stdout, "ERROR Program Reset sending 1st reset: %s\n", errBuf);
      TesterObjects.Program->clearStatus();
    }
    else {//send 2nd reset to do a hard reset
      if(TesterObjects.Program->reset() != EVXA::OK) {
	const char *errBuf = TesterObjects.Program->getStatusBuffer();
	fprintf(stdout, "ERROR Program Reset sending 2nd reset: %s\n", errBuf);
	TesterObjects.Program->clearStatus();
      }
    }
  }
  else
    fprintf(stdout, "Program not loaded\n");
}

/*---------------------------- Test save command ---------------*/
void executeSave(char *data)
    {
    //retrive filename
    if (!CheckIfProgramLoaded())
        {
        fprintf(stderr, "No program loaded yet!\n");
        return;
        }

    int len = strlen(data);
    data[len-1] = '\0'; //null-terminate it
    char *newname = strtok(data, " ");  //command name
    char oldpname[50] = { '\0' };
    sprintf(oldpname, "%s"/*/%s"*/,
                 TesterObjects.Program->getProgramPath()/*,
                 TesterObjects.Program->getProgramName()*/);
        
    newname = strtok(NULL, " ");  // file name
    char filename[50] = { '\0' };
    char *lastslash = strrchr(oldpname, '/');
    *lastslash = '\0'; //get path name
            
    if (newname != NULL)   // do you specify a filename? - yes
        {
        //if relative path
        if (*newname != '/')
            {
            sprintf(filename, "%s/%s",
                    oldpname, /*TesterObjects.Program->getProgramPath(),*/
                    newname);
            }
        else
            strncpy(filename, newname,sizeof(filename)-1);
        fprintf(stderr, "Save program to %s\n", filename);
        }
    else  // no
        {
        sprintf(filename, "%s/%s.%s", oldpname,
                TesterObjects.Program->getProgramName(), "tp");
        fprintf(stderr, "Save program %s/%s.%s\n", oldpname,
                TesterObjects.Program->getProgramName(), "tp");
        }
        
    TesterObjects.Program->clearStatus();
    if (TesterObjects.Program->save(filename, EVXA::NO_WAIT) != EVXA::OK)
        {
        const char *errbuf = TesterObjects.Program->getStatusBuffer();
        fprintf(stderr, "ERROR program Save: %s\n", errbuf);
        TesterObjects.Program->clearStatus();
        }
    else
        fprintf(stderr, "Saving file %s, please wait ...\n", (strlen(filename) >0) ? filename : TesterObjects.Program->getProgramPath() );
        
    }
        
// Yux: test to see if a program is changed

void executeIsChanged()
{
    if (!TesterObjects.Program->isCadenceLoaded()) {
        fprintf(stdout, "No program is loaded yet!\n");
        return;
    }
    if (TesterObjects.Program->isCadenceProgramChanged()) {
        fprintf(stdout, "Program %s is changed!\n",
                TesterObjects.Program->getProgramName());
    } else {
        fprintf(stdout, "Program %s is not changed!\n",
                TesterObjects.Program->getProgramName());
    }
}

//-----------------------------------------------------------------
void executeHelp()
{
  fprintf(stdout, "Here is a list of valid commands\n");
  fprintf(stdout, "quit - exits the program\n");
  fprintf(stdout, "reconnect - reconnect to the tester\n");
  fprintf(stdout, "start - execute the test\n");
  fprintf(stdout, "results - display test results\n");
  fprintf(stdout, "noresults - turn off test results\n");
  fprintf(stdout, "load <filename> - load the given file\n");
  fprintf(stdout, "save [filename] - save the loaded file as [filename]\n");
  fprintf(stdout, "reset - issue a reset to the tester\n");
  fprintf(stdout, "hardreset - issue a hard reset to the tester\n");
  fprintf(stdout, "changed - tell if the loaded program is changed\n");
  fprintf(stdout, "unload - unload the loaded program\n");
  fprintf(stdout, "help - display command help\n");
}

//-----------------------------------------------------------------
void executeEvxioResponse(char *buf)
{
  if(TesterObjects.evxioPtr->EvxioResponse(buf) != EVXA::OK) {
    const char *errBuf = TesterObjects.evxioPtr->getStatusBuffer();
    fprintf(stderr, "ERROR evxio response: %s\n", errBuf);
    TesterObjects.evxioPtr->clearStatus();
  }
}

      

//-----------------------------------------------------------------
// This is the callback that handles Notifications coming from stdin.
void handleStdIn()
{
  char buf[BUFSIZ];

  memset(buf,0x00,sizeof(buf));
  read(fileno(stdin), buf, BUFSIZ - 1);
  strcat(buf,"\0");
  
  if(evxioResponseFlag == 1) { //send the string back to evxio
    evxioResponseFlag = 0;
    executeEvxioResponse(buf);
  }
  else if(!strncmp(buf,"quit",4)) { //exit program
    exitServerLoop = 1;
  }
  else if(!strncmp(buf, "reconnect", 9)) { // reconnect to tester
    exitServerLoop = 1;
    testerReconnect = 1;
  }
  else if (!strncmp(buf, "start", 5)) { //send the test command
    executeStart();
  }
  else if (!strncmp(buf, "results", 7)) { //show test results if tester is running
    resultsOn = 1;
  }
  else if (!strncmp(buf, "noresults", 9)) { // turn off test results
    resultsOn = 0;
  }
  else if(!strncmp(buf, "load", 4)) {
    executeLoad(buf);
  }
  else if(!strncmp(buf, "unload", 6)) {
    executeUnLoad();
  }
  else if (!strncmp(buf, "save", 4)) {
    executeSave(buf);
  }
  else if(!strncmp(buf, "reset", 5)) {
    executeReset();
  }
  else if(!strncmp(buf, "hardreset", 9)) {
    executeHardReset();
  }
  else if(!strncmp(buf, "help", 4)) {
    executeHelp();
  }
  else if(!strncmp(buf, "abortsave", 9)) {
    executeAbortSave();
  }
  else if(!strncmp(buf, "changed", 7)) {
    executeIsChanged();
  }
  else {

     TesterObjects.Program->clearStatus();
   
     GetEIMTesterProfileEvents();
     TesterProfile("Production Menu", OPERATOR_MENU);
     ProductionMenu();
  }
}




