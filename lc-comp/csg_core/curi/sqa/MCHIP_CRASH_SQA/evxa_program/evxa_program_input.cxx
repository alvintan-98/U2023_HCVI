//////////////////////////////////////////////////////////////////////
//             Copyright 1999, LTX Corporation, Westwood, MA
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
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <evxa_program_demo.hxx>
#include <iostream>


//---- External Globals -----------------------------------------------------
extern struct TesterObjectsStruct TesterObjects;
extern int exitServerLoop;  //Flag to quit server loop
extern int testerReconnect; //Flag to reconnect to tester.


//---- Globals --------------------------------------------------------------
int startTestOn = 0;
int programReady = 1;
int resultsOn = 0;
int evxioResponseFlag = 0;
int ntimes = 0;
int startIsLooping = 0;
int quitAfterLoop = 0;



//-----------------------------------------------------------------
void commandHandler()
{
    // do a pass of the start loop
    if (programReady && (!startTestOn) && (ntimes > 0))
    {
        if ((!startIsLooping) && (ntimes > 1)) {
            startIsLooping = ntimes;}
        startTestOn = 1;
        ntimes--;

        TesterObjects.Program->clearStatus();
        if (TesterObjects.Program->start(EVXA::NO_WAIT) != EVXA::OK)
        {
            fprintf (stderr, "Execution count-down run number: %d had error\n",
                     ntimes);
            fprintf (stderr, "ERROR executeTest: %s\n",
                     TesterObjects.Program->getStatusBuffer());
            TesterObjects.Program->clearStatus();
        }
    }
    if ((startIsLooping) && (!ntimes) && (programReady) && (!startTestOn)) 
    {
        fprintf (stdout, "Start-loop of %d runs completed\n", 
                startIsLooping);
        startIsLooping = 0;
        if (quitAfterLoop) {
            exitServerLoop = 1;}
    }
}


//-----------------------------------------------------------------
void executeStart (char *data)
{
    // Make sure program is loaded
    if (TesterObjects.Program->isProgramLoaded())
    {
        ntimes = 1;        // default is one start
        quitAfterLoop = 0; // default is to not quit after start-loop

        // See if user specified a count of times to start 
        sscanf (data, "%*s %d %d", &ntimes, &quitAfterLoop);
        if (ntimes < 1)
        {
            fprintf (stderr, "ERROR executeStart: invalid count %d\n", ntimes);
        }
        else if (ntimes > 1)
        {
            printf ("Will execute %d times\n", ntimes);
        }
    }
    else
    {
        printf("Program not loaded\n");
    }
}




//---------------------------------------------------------------
void executeLoad(char *data)
{
  if(TesterObjects.Program->isProgramLoaded()) {
    fprintf(stdout, "Program already loaded\n");
    return;
  }

  int buflen = strlen(data);
  data[buflen-1] = '\0'; //get rid of RETURN char.
  char *parseString = strtok(data, " ");  // get the command
  parseString = strtok(NULL, " ");
  if (parseString != NULL) {
    TesterObjects.Program->clearStatus();
    if(TesterObjects.Program->load(parseString, EVXA::NO_WAIT) != EVXA::OK) {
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
  if(TesterObjects.Program->isProgramLoaded()) { //program is loaded so ok to unload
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
  if(!TesterObjects.Program->isProgramLoaded()) { // program not loaded so return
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
  if(TesterObjects.Program->isProgramLoaded()) { //program is loaded so ok to reset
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
  if(TesterObjects.Program->isProgramLoaded()) { //program is loaded so ok to reset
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
    if (!TesterObjects.Program->isProgramLoaded() &&
            !TesterObjects.Program->isCadenceLoaded())
        {
        fprintf(stderr, "No program loaded yet!\n");
        return;
        }

    int len = strlen(data); //whole command, including "save"
    char *newname = NULL;
    if ( len > 0 ) {
        data[len-1] = '\0'; //null-terminate it
        newname = strtok(data, " ");  //command name
        }
    char oldpname[50] = { '\0' };
    sprintf(oldpname, "%s", TesterObjects.Program->getProgramPath());
        
    char filename[50] = { '\0' };
    newname = strtok(NULL, " ");  // file name
    if (newname != NULL)   // do you specify a filename? - yes
        {
        char *lastslash = strrchr(oldpname, '/');
        *lastslash = '\0'; //get path name
            
        //if relative path
        if (*newname != '/')
            {
            sprintf(filename, "%s/%s",
                    oldpname, /*TesterObjects.Program->getProgramPath(),*/
                    newname);
            }
        else
            strcpy(filename, newname);
            fprintf(stdout, "Saving program to %s\n", filename);
        }
     else  // no, use the name it has
        {
        sprintf(filename, "%s", TesterObjects.Program->getProgramPath());
        fprintf(stdout, "Saving program %s\n", filename);
        }
      
     TesterObjects.Program->clearStatus();
     if (TesterObjects.Program->save(filename) != EVXA::OK)
         {
         const char *errbuf = TesterObjects.Program->getStatusBuffer();
         fprintf(stderr, "ERROR program Save: %s\n", errbuf);
         TesterObjects.Program->clearStatus();
         }
     else
         fprintf(stdout, "Saved file %s\n", filename);
         
     }
        
/*---------------------------- Changed command ---------------*/
// Yux: test to see if a program is changed

void executeIsChanged()
{
    if (!TesterObjects.Program->isProgramLoaded() &&
            !TesterObjects.Program->isCadenceLoaded()) {
        fprintf(stdout, "No program is loaded yet!\n");
        return;
    }
    if (TesterObjects.Program->isCadenceProgramChanged() || 
            TesterObjects.Program->isEnvisionProgramChanged()) {
        if (TesterObjects.Program->isCadenceProgramChanged()){
            fprintf(stdout, "Program %s Cadence is changed!\n",
                TesterObjects.Program->getProgramPath()); }
        if (TesterObjects.Program->isEnvisionProgramChanged()){
            fprintf(stdout, "Program %s enVision is changed!\n",
                TesterObjects.Program->getProgramPath()); }
    } else {
        fprintf(stdout, "Program %s is not changed!\n",
                TesterObjects.Program->getProgramPath());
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
  fprintf(stdout, "validatepkg - validate active adapterboard\n");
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
void executeValidatePkg()
{
  if(TesterObjects.Program->isProgramLoaded()) { //program is loaded so ok to programvalidate
    TesterObjects.Program->clearStatus();
    if(TesterObjects.Program->ProgramValidate( EVC_PKG_SAMEPIN_ASSIGN, EVC_HEADER_ON, EVC_CONTINUE_ON_ERROR ) != EVXA::OK) {
      const char *errBuf = TesterObjects.Program->getStatusBuffer();
      fprintf(stdout, "ERROR Validate Package: %s\n", errBuf);
      TesterObjects.Program->clearStatus();
    }
  }
  else
    fprintf(stdout, "Program not loaded\n");
}

//-----------------------------------------------------------------
void executeTestersites()
{
    const int num_sites = 5;
    int sites[num_sites] = {1, 1, 0, 1, 0};
    
    if(TesterObjects.Program->isProgramLoaded()) { //program is loaded so ok to programvalidate
	TesterObjects.Program->clearStatus();
	TesterObjects.Program->setSelectedSites(num_sites, sites);
    }
}

//-----------------------------------------------------------------
void executeAddsites()
{
    const int num_sites = 5;
    int sites[num_sites] = {1, 1, 1, 1, 1};
    
    if(TesterObjects.Program->isProgramLoaded()) { //program is loaded so ok to programvalidate
	TesterObjects.Program->clearStatus();
	TesterObjects.Program->setSelectedSites(num_sites, sites);
    }
}

//-----------------------------------------------------------------
void executeGetTestersites()
{
   
    if(TesterObjects.Program->isProgramLoaded()) { //program is loaded so ok to programvalidate
	int num_sites = TesterObjects.Program->getNumberOfSelectedSites();
	std::cout<< "executeGetTestersites num_sites=" << num_sites << std::endl;
	if (num_sites > 0) {
	    int *sites = TesterObjects.Program->getSelectedSites();
	    for (int ii=1; ii<num_sites; ii++) {
		std::cout<< "site"<<ii<<" " << sites[ii] << std::endl;
	    }
	}
	
    }
}

//-----------------------------------------------------------------
void executeSetWafer()
{
    const int num_sites = 5;
    int sites[num_sites] = {1, 1, 1, 1, 1};
    int xcoord[num_sites] = {0, -1, -2, 3, 4};
    int ycoord[num_sites] = {0, 10, 11, 12, 13};
    
    if(TesterObjects.Program->isProgramLoaded()) { //program is loaded so ok to programvalidate
	TesterObjects.Program->clearStatus();
	TesterObjects.Program->setWaferCoords(num_sites, sites, xcoord, ycoord);
    }
}

//-----------------------------------------------------------------
void executeGetWafer()
{
   
    if(TesterObjects.Program->isProgramLoaded()) { //program is loaded so ok to programvalidate
	int num_sites = TesterObjects.Program->getNumberOfSelectedSites();
	std::cout<< "executeGetTestersites num_sites=" << num_sites << std::endl;
	if (num_sites > 0) {
	    int *sites = new int[num_sites];
	    int *xcoord = new int[num_sites];
	    int *ycoord = new int[num_sites];
	    TesterObjects.Program->getWaferCoords(num_sites, sites, xcoord, ycoord);
	    for (int ii=1; ii<num_sites; ii++) {
		fprintf(stdout, "site%d: %d %d %d\n", ii, sites[ii], xcoord[ii], ycoord[ii]);
	    }
	    delete []sites;
	    delete []xcoord;
	    delete []ycoord;
	}	
    }
}

//-----------------------------------------------------------------
void executeGetRobots()
{
   
    if(TesterObjects.Program->isProgramLoaded()) { //program is loaded so ok to programvalidate
	std::vector<std::string> robotList;
	TesterObjects.Program->getRobotNames(robotList);
	int num_robots = robotList.size();
	fprintf(stdout, "numrobots %d\n", num_robots);
	for (int ii=0; ii<num_robots; ii++)
	    fprintf(stdout,"%s\n", robotList[ii].c_str());
    }
}

void executeRobotStart()
{
    TesterObjects.Program->faprocInvoke("start");
}


void executeRobotStop()
{
    TesterObjects.Program->faprocInvoke("End Lot", "wait_end_DUT_test");
}


void executeActiveRobot()
{
    std::string obj_name = TesterObjects.Program->getActiveExtInterfaceObject();    
    std::string robot_name = TesterObjects.Program->getRobotEquipFromObject(obj_name); 
    fprintf(stdout, "Active ExtIntf: %s Robot: %s\n", obj_name.c_str(), robot_name.c_str());
}
	
void executeSetActiveRobot(char *data)
{
    int len = strlen(data); //whole command, including "setactiverobot"
    char *newname = NULL;
    if ( len > 0 ) {
        data[len-1] = '\0'; //null-terminate it
        newname = strtok(data, " ");  //command name
	newname = strtok(NULL, " ");
	fprintf(stdout, "SetActiveRobot: %s\n", newname);
	TesterObjects.Program->setActiveExtInterfaceObject(newname);
    }
}

void executeVerifyPatterns()
{
    fprintf(stdout, "Executing VerifyPatterns\n");
    int result = TesterObjects.Program->VerifyPatterns();
    fprintf(stdout, "VerifyPatterns: %d\n", result);

}

void executeGetLog(char *data)
{
    fprintf(stdout, "Executing GetLog\n");
    int site_num = 0;
    sscanf (data, "%*s %d", &site_num);
    int result =  TesterObjects.Program->LogGetIntData("foo", 0, 0, site_num);
    fprintf(stdout, "executeGetLog result=%d\n", result);
}

void executeSmcPlus()
{
    EVXAStatus status =  TesterObjects.Program->newDiagnosticSession();
    fprintf(stdout, "executeSmcPlus status %s\n", status == EVXA::OK ? "GOOD" : "BAD");
}

void executeFCMD()
{
    std::string temp;
    TesterObjects.Program->faprocInvoke("Current Equipment:GPIB:Query","GetTemperatureStatus");
    TesterObjects.Program->faprocGet("Current Equipment:GPIB:Query",temp);
}


//-----------------------------------------------------------------
// This is the callback that handles Notifications coming from stdin.
void handleStdIn()
{
  char buf[BUFSIZ] = "";

  read(fileno(stdin), buf, BUFSIZ);
  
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
    executeStart(buf);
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
  else if(!strncmp(buf, "validatepkg", 11)) {
    executeValidatePkg();
  }
  else if(!strncmp(buf, "testersites", 11)) {
    executeTestersites();
  }
  else if(!strncmp(buf, "addsites", 8)) {
    executeAddsites();
  }
  else if(!strncmp(buf, "gettestersites", 14)) {
    executeGetTestersites();
  }
  else if(!strncmp(buf, "setwafer", 8)) {
    executeSetWafer();
  }
  else if(!strncmp(buf, "getwafer", 8)) {
    executeGetWafer();
  }
  else if(!strncmp(buf, "getrobots", 9)) {
    executeGetRobots();
  }
  else if(!strncmp(buf, "robotstart", 10)) {
    executeRobotStart();
  }
  else if(!strncmp(buf, "robotstop", 9)) {
    executeRobotStop();
  }
  else if(!strncmp(buf, "activerobot", 11)) {
    executeActiveRobot();
  }
  else if(!strncmp(buf, "setactiverobot", 9)) {
    executeSetActiveRobot(buf);
  }
  else if (!strncmp(buf, "verifypatterns", 10)) {
    executeVerifyPatterns();
  }
  else if (!strncmp(buf, "getlog", 6)) {
    executeGetLog(buf);
  }
  else if (!strncmp(buf, "smcplus", 7)) {
    executeSmcPlus();
  }
  else if (!strncmp(buf, "fcmd", 4)) {
    executeFCMD();
  }
  else 
    fprintf(stdout, "Invalid command: %s\n", buf);
}
