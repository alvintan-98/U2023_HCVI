// *************************************************************************************
//  Module      : ReadOperatorInputs.cpp
//  Description : 
//
//  Copyright (C) LTX-Credence Corporation 2007-2010.  All rights reserved.
// *************************************************************************************

#include "ReadOperatorInputs.h"
#include "TIFileIO.hxx"
#include <stdlib.h>
#include "Revision.cxx"

using namespace std;

TMFAMILY_CLASS(ReadOperatorInputs)

static bool RenegadeProgram = false;
static bool StandardLoadComplete = false;

const char        STR_ERROR_BANNER[]            = "ERROR:";
void LogError(const char * fmt, ...)
{
    char DateTime[DATETIME_BUF_SIZE];
    time_t tt = time(0);
    strftime(DateTime, DATETIME_BUF_SIZE-1, "%d %b %Y %H:%M:%S", localtime(&tt));

    char MsgBuf[ERROR_BUF_SIZE];
    int nPrinted = sprintf(MsgBuf, "%s: %s ERROR: ", STR_ERROR_BANNER, DateTime);
    if (fmt)
    {
        va_list argp;
        va_start(argp, fmt);
        nPrinted += vsprintf(&MsgBuf[nPrinted], fmt, argp);
        va_end(argp);
    }
    cerr << MsgBuf << "\n";
}


BoolM ReadOperatorInputs::Initialize()
{
    BoolM init_status(true);   
    return (init_status);
}

TM_RETURN ReadOperatorInputs::Execute()
{
  TMResultM test_result  = TM_PASS;
  
  if (RunTime.ResetPressed()) {
      SetResult(test_result);
      return TM_HAS_RESULT;
  }
  EVXAStatus status;
  TestheadConnection *th = TestProg.GetProgramControl()->getTestheadConnection();

  //open the TIOperatorInputFile and look for data
  char inputfile[200];
  
  char *testername = getenv("LTX_TESTER");
  int simulation = GetSimulationMode(testername);
  BuildFileNameString(inputfile, TIOperatorInputFile, testername, th->getHead(), simulation);  
  if(access(inputfile, R_OK) == 0) { // file exists
    StandardLoadComplete = true;
    FILE *p1 = fopen(inputfile, "r");
    if(p1 == NULL) {
      th->clearStatus();
      char errString[500];
      sprintf(errString, "ERROR %s FILE PTR = NULL, return\n", inputfile);
      status = th->writeln(EV_DLOG, errString);
      if(status != EVXA::OK) {
  	const char *errBuff = th->getStatusBuffer();
  	fprintf(stderr, "ERROR  FILE PTR EV_DLOG stream not working: %s\n", errBuff);
  	test_result = TM_FAIL;
  	SetResult(test_result);
  	return(TM_HAS_RESULT);
      }
    }
		
        //read the data file
    char inputString[100] = "";
    char dataString[100];
    char newData[100];
    
    int end_of_file = fscanf(p1, "%s", inputString);

    while (end_of_file != EOF) {
      bool set_parameter = false; // Flag to set parameter
      if(!strncasecmp(inputString, "TIOperatorName", 14)) { //found operator name
    	strcpy(inputString, "TIOperatorName");       // Preserve test program case
    	if(!MakeStringEntry(p1, th, dataString, sizeof(dataString), newData)){
    	  test_result = TM_FAIL;
      	  SetResult(test_result);
      	  return(TM_HAS_RESULT);
      	}
      	TestProg.SetOperator(newData);
      }
      
      else if (!strncasecmp(inputString, "TIProgramName", 13)) { //found Program Name
    	strcpy(inputString, "TIProgramName");	   // Preserve test program case
    	if(!MakeStringEntry(p1, th, dataString, sizeof(dataString), newData)) {
    	  test_result = TM_FAIL;
      	  SetResult(test_result);
      	  return(TM_HAS_RESULT);
      	}
    	AddSingleQuotes(newData);		    // Adds single quotes for enVision STRING
    	set_parameter = true;
      }
      
      else if(!strncasecmp(inputString, "TIDeviceProgram", 15)) { //found TIDeviceProgram
    	strcpy(inputString, "TIDeviceProgram");
    	if(!MakeStringEntry(p1, th, dataString, sizeof(dataString), newData)) {
    	  test_result = TM_FAIL;
      	  SetResult(test_result);
      	  return(TM_HAS_RESULT);
      	}
    	AddSingleQuotes(newData); 		   // Adds single quotes for enVision STRING
    	set_parameter = true;
      }
      
      else if(!strncasecmp(inputString, "TIFELot", 7)) { //found Fab lot
    	strcpy(inputString, "TIFELot");
    	if(!MakeStringEntry(p1, th, dataString, sizeof(dataString), newData)) {
    	  test_result = TM_FAIL;
      	  SetResult(test_result);
      	  return(TM_HAS_RESULT);
      	}
      	TestProg.SetLotIdentifier(newData);
    	AddSingleQuotes(newData); 		   // Adds single quotes for enVision STRING
    	set_parameter = true;
      }
      
      else if(!strncasecmp(inputString, "TISMSDeviceName", 15)) { //found SMS Device name
    	strcpy(inputString, "TISMSDeviceName");
    	if(!MakeStringEntry(p1, th, dataString, sizeof(dataString), newData)) {
    	  test_result = TM_FAIL;
          SetResult(test_result);
          return(TM_HAS_RESULT);
        }
        TestProg.SetDevice(newData);
    	AddSingleQuotes(newData);  		  // Adds single quotes for enVision STRING
    	set_parameter = true;
      }
      
      else if(!strncasecmp(inputString, "TISMS370Lot", 11)) { //found SMS Lot
        strcpy(inputString, "TISMS370Lot");
    	if(!MakeStringEntry(p1, th, dataString, sizeof(dataString), newData)) {
    	  test_result = TM_FAIL;
          SetResult(test_result);
          return(TM_HAS_RESULT);
        }
        TestProg.SetSublotIdentifier(newData);
    	AddSingleQuotes(newData);  		  // Adds single quotes for enVision STRING
    	set_parameter = true;
      }
      
      else if(!strncasecmp(inputString, "TIProbeCard", 11)) { //found probe card
    	strcpy(inputString, "TIProbeCard");
    	if(!MakeStringEntry(p1, th, dataString, sizeof(dataString), newData)) {
    	  test_result = TM_FAIL;
          SetResult(test_result);
          return(TM_HAS_RESULT);
        }
    	AddSingleQuotes(newData);  		// Adds single quotes for enVision STRING
        set_parameter = true;
      }
      
      else if(!strncasecmp(inputString, "TIDeviceType", 12)) { //found TIDeviceType
    	strcpy(inputString, "TIDeviceType");
    	if(!MakeOrdinalEntry(p1, th, dataString, sizeof(dataString), inputString, newData)){
    	  test_result = TM_FAIL;
      	  SetResult(test_result);
      	  return(TM_HAS_RESULT);
      	}
    	set_parameter = true;
      }
      
      else if(!strncasecmp(inputString, "TIUTT", 5)) { //found UTT
    	strcpy(inputString, "TIUTT");
    	if(!MakeStringEntry(p1, th, dataString, sizeof(dataString), newData)) {
    	  test_result = TM_FAIL;
      	  SetResult(test_result);
      	  return(TM_HAS_RESULT);
      	}
    	set_parameter = true;
      }
      
      else if(!strncasecmp(inputString, "TICurrPassUTT", 13)) { //found UTT
    	strcpy(inputString, "TICurrPassUTT");
    	if(!MakeStringEntry(p1, th, dataString, sizeof(dataString), newData)) {
    	  test_result = TM_FAIL;
      	  SetResult(test_result);
      	  return(TM_HAS_RESULT);
      	}
    	set_parameter = true;
      }
      
      else if(!strncasecmp(inputString, "TIWorkCenter", 12)) { //found Workcenter 
    	strcpy(inputString, "TIWorkCenter");
    	if(!MakeStringEntry(p1, th, dataString, sizeof(dataString), newData)) {
    	  test_result = TM_FAIL;
      	  SetResult(test_result);
      	  return(TM_HAS_RESULT);
      	}
    	set_parameter = true;
      }
      
      else if(!strncasecmp(inputString, "TITestTempValue", 15)) { //found test temp
    	strcpy(inputString, "TITestTempValue");
    	if(!MakeStringEntry(p1, th, dataString, sizeof(dataString), newData)) {
    	  test_result = TM_FAIL;
      	  SetResult(test_result);
      	  return(TM_HAS_RESULT);
      	}
      	set_parameter = true;
      }
      
      else if(!strncasecmp(inputString, "TITestTemp", 10)) { //found TestTemp
    	strcpy(inputString, "TITestTemp");
    	if(!MakeOrdinalEntry(p1, th, dataString, sizeof(dataString), inputString, newData)) {
    	  test_result = TM_FAIL;
      	  SetResult(test_result);
      	  return(TM_HAS_RESULT);
      	}
      	set_parameter = true;
      }
      
      else if(!strncasecmp(inputString, "TITestType", 10)) { //found TestType
    	strcpy(inputString, "TITestType");
    	if(!MakeOrdinalEntry(p1, th, dataString, sizeof(dataString), inputString, newData)){
    	  test_result = TM_FAIL;
      	  SetResult(test_result);
      	  return(TM_HAS_RESULT);
      	}
      	set_parameter = true;
      }
      
      else if(!strncasecmp(inputString, "TILot", 5)) { //found Lot
    	strcpy(inputString, "TILot");
    	if(!MakeOrdinalEntry(p1, th, dataString, sizeof(dataString), inputString, newData)) {
    	  test_result = TM_FAIL;
      	  SetResult(test_result);
      	  return(TM_HAS_RESULT);
      	}
      	set_parameter = true;
      }
      
      else if(!strncasecmp(inputString, "TIFabSite", 9)) { //found FabSite
    	strcpy(inputString, "TIFabSite");
    	if(!MakeOrdinalEntry(p1, th, dataString, sizeof(dataString), inputString, newData)) {
    	  test_result = TM_FAIL;
      	  SetResult(test_result);
      	  return(TM_HAS_RESULT);
      	}
      	set_parameter = true;
      } 
           
      else if(!strncasecmp(inputString, "TIOvertravel", 12)) { //found ProberOvertravel
    	strcpy(inputString, "TIOvertravel");
    	if(!MakeStringEntry(p1, th, dataString, sizeof(dataString), newData)) {
    	  test_result = TM_FAIL;
      	  SetResult(test_result);
      	  return(TM_HAS_RESULT);
      	}
    	set_parameter = true;
      }
      
      else if(!strncasecmp(inputString, "TIFlatOrientation", 17)) { //found ProberOvertravel
    	strcpy(inputString, "TIFlatOrientation");
    	if(!MakeStringEntry(p1, th, dataString, sizeof(dataString), newData)) {
    	  test_result = TM_FAIL;
      	  SetResult(test_result);
      	  return(TM_HAS_RESULT);
      	}
    	set_parameter = true;
      }
      
      else if(!strncasecmp(inputString, "TIHandlerType", 13)) { 		 //found Handler type
    	strcpy(inputString, "TIHandlerType");
    	if(!MakeOrdinalEntry(p1, th, dataString, sizeof(dataString), inputString, newData)) {
    	  test_result = TM_FAIL;
      	  SetResult(test_result);
      	  return(TM_HAS_RESULT);
      	}
    	char *eimstr = strtok(dataString, " ");
    	TestProg.SetActiveExternalInterface(eimstr);
#if defined(NEW_BUILD)
	if(TestProg.ExternalInterfaceValid(eimstr)){
	  TestProg.SetActiveExternalInterface(eimstr); // Select the correct EIM now
        }
        else {
	  th->clearStatus();
	  status = th->writeln(EV_DLOG, "ERROR setting ActiveExtIntf\n");
        }
#endif
	set_parameter = true;
      }
      
      else if(!strncasecmp(inputString, "TITestSite", 10)) { //found TestSite
        strcpy(inputString, "TITestSite");
        if(!MakeOrdinalEntry(p1, th, dataString, sizeof(dataString), inputString, newData)) {
          test_result = TM_FAIL;
          SetResult(test_result);
          return(TM_HAS_RESULT);
        }
        set_parameter = true;
      }    
        
      else if(!strncasecmp(inputString, "TITestAreaString", 16)) { //found TestAreaString
        strcpy(inputString, "TITestAreaString");
        if(!MakeStringEntry(p1, th, dataString, sizeof(dataString), newData)) {
          test_result = TM_FAIL;
          SetResult(test_result);
          return(TM_HAS_RESULT);
        }
        AddSingleQuotes(newData);
        set_parameter = true;
      }
      
      else if(!strncasecmp(inputString, "TITestArea", 10)) { //found TestArea
        strcpy(inputString, "TITestArea");
        if(!MakeOrdinalEntry(p1, th, dataString, sizeof(dataString), inputString, newData)) {
          test_result = TM_FAIL;
          SetResult(test_result);
          return(TM_HAS_RESULT);
        }
        set_parameter = true;
      }
      
      else if(!strncasecmp(inputString, "TICardType", 10)) { //found Card type
        strcpy(inputString, "TICardType");
        if(!MakeStringEntry(p1, th, dataString, sizeof(dataString), newData)) {
          test_result = TM_FAIL;
          SetResult(test_result);
          return(TM_HAS_RESULT);
        }
        AddSingleQuotes(newData); 		   // Adds single quotes for enVision STRING
        set_parameter = true;
      }
      
      else if(!strncasecmp(inputString, "TIROMCodeSet", 12)) { // Found TIROMCodeSet. Must be before TIROMCode,
        strcpy(inputString, "TIROMCodeSet");		     // otherwise will match TIROMCode
        if(!MakeStringEntry(p1, th, dataString, sizeof(dataString), newData)) {
          test_result = TM_FAIL;
          SetResult(test_result);
          return(TM_HAS_RESULT);
        }
        set_parameter = true;
      }
      
      else if(!strncasecmp(inputString, "TIROMCode", 9)) { //found TIROMCode
        strcpy(inputString, "TIROMCode");
        if(!MakeStringEntry(p1, th, dataString, sizeof(dataString), newData)) {
          test_result = TM_FAIL;
          SetResult(test_result);
          return(TM_HAS_RESULT);
        }
        AddSingleQuotes(newData); 		   // Adds single quotes for enVision STRING
        set_parameter = true;
      }
      
      else if(!strncasecmp(inputString, "TIDieNameSet", 12)) { // Found DieNameSet. Must be before TIDieName, 
        strcpy(inputString, "TIDieNameSet");		     // otherwise will match TIDieName
        if(!MakeStringEntry(p1, th, dataString, sizeof(dataString), newData)) {
          test_result = TM_FAIL;
          SetResult(test_result);
          return(TM_HAS_RESULT);
        }
        set_parameter = true;
      }
      
      else if(!strncasecmp(inputString, "TIDieName", 9)) { //found Die Name
        strcpy(inputString, "TIDieName");
        if(!MakeStringEntry(p1, th, dataString, sizeof(dataString), newData)) {
          test_result = TM_FAIL;
          SetResult(test_result);
          return(TM_HAS_RESULT);
        }
        AddSingleQuotes(newData); 		   // Adds single quotes for enVision STRING
        set_parameter = true;
      }
      
      else if(!strncasecmp(inputString, "TIDesignRevSet", 14)) { //found DesignRevSet. Must before TIDesignRev,
        strcpy(inputString, "TIDesignRevSet");		       // otherwise will match TIDesignRev
        if(!MakeStringEntry(p1, th, dataString, sizeof(dataString), newData)) {
          test_result = TM_FAIL;
          SetResult(test_result);
          return(TM_HAS_RESULT);
        }
        set_parameter = true;
      }  
          
      else if(!strncasecmp(inputString, "TIDesignRev", 11)) { //found Design Rev
        strcpy(inputString, "TIDesignRev");
        if(!MakeStringEntry(p1, th, dataString, sizeof(dataString), newData)) {
          test_result = TM_FAIL;
          SetResult(test_result);
          return(TM_HAS_RESULT);
        }
        AddSingleQuotes(newData); 		   // Adds single quotes for enVision STRING
        set_parameter = true;
      }
      
      else if(!strncasecmp(inputString, "TIZInterfaceBD", 14)) { //found TIZInterfaceBD
        strcpy(inputString, "TIZInterfaceBD");
        if(!MakeStringEntry(p1, th, dataString, sizeof(dataString), newData)) {
          test_result = TM_FAIL;
          SetResult(test_result);
          return(TM_HAS_RESULT);
        }
        AddSingleQuotes(newData); 		   // Adds single quotes for enVision STRING
        set_parameter = true;
      }
      
      else if(!strncasecmp(inputString, "TIFamilyBD", 10)) { //found TIFamilyBD
        strcpy(inputString, "TIFamilyBD");
        if(!MakeStringEntry(p1, th, dataString, sizeof(dataString), newData)) {
          test_result = TM_FAIL;
          SetResult(test_result);
          return(TM_HAS_RESULT);
        }
        AddSingleQuotes(newData); 		   // Adds single quotes for enVision STRING
        set_parameter = true;
      }
      
      else if(!strncasecmp(inputString, "TIOutlierLimit", 14)) { //found TIOutlierLimit
        strcpy(inputString, "TIOutlierLimit");
        if(!MakeStringEntry(p1, th, dataString, sizeof(dataString), newData)) {
          test_result = TM_FAIL;
          SetResult(test_result);
          return(TM_HAS_RESULT);
        }
        set_parameter = true;
      }
      
      else if(!strncasecmp(inputString, "TIOperation", 11)) { //found TIOperation
        strcpy(inputString, "TIOperation");
        if(!MakeStringEntry(p1, th, dataString, sizeof(dataString), newData)) {
          test_result = TM_FAIL;
          SetResult(test_result);
          return(TM_HAS_RESULT);
        }
        set_parameter = true;
      }
      
      else if(!strncasecmp(inputString, "TWLOTDEF", 8)) {	       //found TWLOTDEF
        strcpy(inputString, "TWLOTDEF");
        if(!MakeStringEntry(p1, th, dataString, sizeof(dataString), newData)) {
          test_result = TM_FAIL;
          SetResult(test_result);
          return(TM_HAS_RESULT);
        }
        AddSingleQuotes(newData);		     // Adds single quotes for enVision STRING
        set_parameter = true;
      }
      
      else if(!strncasecmp(inputString, "TWLCMODE", 8)) {	       //found TWLCMODE
        strcpy(inputString, "TWLCMODE");
        if(!MakeStringEntry(p1, th, dataString, sizeof(dataString), newData)) {
          test_result = TM_FAIL;
          SetResult(test_result);
          return(TM_HAS_RESULT);
        }
        AddSingleQuotes(newData);		     // Adds single quotes for enVision STRING
        set_parameter = true;
      }
      
      else if(!strncasecmp(inputString, "TISMSALIAS", 10)) {		  //found TISMSALIAS
        strcpy(inputString, "TISMSAlias");
        if(!MakeStringEntry(p1, th, dataString, sizeof(dataString), newData)) {
          test_result = TM_FAIL;
          SetResult(test_result);
          return(TM_HAS_RESULT);
        }
        AddSingleQuotes(newData);		     // Adds single quotes for enVision STRING
        set_parameter = true;
      }
      
      else if(!strncasecmp(inputString, "TWMATERIALTYPE", 14)) {	      //found TWMATERIALTYPE
        strcpy(inputString, "TIMATERIALTYPE");
        if(!MakeStringEntry(p1, th, dataString, sizeof(dataString), newData)) {
          test_result = TM_FAIL;
          SetResult(test_result);
          return(TM_HAS_RESULT);
        }
        AddSingleQuotes(newData);		     // Adds single quotes for enVision STRING
        set_parameter = true;
      }
      
      else if(!strncasecmp(inputString, "TW_SHIPLOT", 10)) {		  //found TW_SHIPLOT
        strcpy(inputString, "TW_SHIPLOT");
        if(!MakeStringEntry(p1, th, dataString, sizeof(dataString), newData)) {
          test_result = TM_FAIL;
          SetResult(test_result);
          return(TM_HAS_RESULT);
        }
        AddSingleQuotes(newData);		     // Adds single quotes for enVision STRING
        set_parameter = true;
      }
      
      else if(!strncasecmp(inputString, "TWSAPBATCHNO", 12)) {  	  // found TWSAPBATCHNO
        strcpy(inputString, "TISAPBATCHNO");
        if(!MakeStringEntry(p1, th, dataString, sizeof(dataString), newData)) {
          test_result = TM_FAIL;
          SetResult(test_result);
          return(TM_HAS_RESULT);
        }
        AddSingleQuotes(newData);		     // Adds single quotes for enVision STRING
        set_parameter = true;
      }
      
      else if(!strncasecmp(inputString, "TWNUMCARDSITES", 14)) {	      //found TWNUMCARDSITES
        strcpy(inputString, "TWNUMCARDSITES");
        if(!MakeStringEntry(p1, th, dataString, sizeof(dataString), newData)) {
          test_result = TM_FAIL;
          SetResult(test_result);
          return(TM_HAS_RESULT);
        }
        AddSingleQuotes(newData);		     // Adds single quotes for enVision STRING
        set_parameter = true;
      }
      
      else if(!strncasecmp(inputString, "TWLOTCONTROLEVENT", 17)) {		 //found TWLOTCONTROLEVENT
        strcpy(inputString, "TWLOTCONTROLEVENT");
        if(!MakeStringEntry(p1, th, dataString, sizeof(dataString), newData)) {
          test_result = TM_FAIL;
          SetResult(test_result);
          return(TM_HAS_RESULT);
        }
        AddSingleQuotes(newData);		     // Adds single quotes for enVision STRING
        set_parameter = true;
      }
      
      else if(!strncasecmp(inputString, "FACILITY", 10)) {		//found FACILITY
        strcpy(inputString, "FACILITY");
        if(!MakeStringEntry(p1, th, dataString, sizeof(dataString), newData)) {
          test_result = TM_FAIL;
          SetResult(test_result);
          return(TM_HAS_RESULT);
        }
        AddSingleQuotes(newData);		     // Adds single quotes for enVision STRING
        set_parameter = true;
      }
      
      else if(!strncasecmp(inputString, "TISWRFlag", 10)) {		 //found TISWRFlag
        strcpy(inputString, "TISWRFlag");
        if(!MakeStringEntry(p1, th, dataString, sizeof(dataString), newData)) {
          test_result = TM_FAIL;
          SetResult(test_result);
          return(TM_HAS_RESULT);
        }
        AddSingleQuotes(newData);		     // Adds single quotes for enVision STRING
        set_parameter = true;
      }
      
      else if(!strncasecmp(inputString, "ENTITY_GROUP", 12)) {  	    //found TWLCMODE
        strcpy(inputString, "ENTITY_GROUP");
        if(!MakeStringEntry(p1, th, dataString, sizeof(dataString), newData)) {
          test_result = TM_FAIL;
          SetResult(test_result);
          return(TM_HAS_RESULT);
        }
        AddSingleQuotes(newData);		     // Adds single quotes for enVision STRING
        set_parameter = true;
      }
      
      else if(!strncasecmp(inputString, "OPER_QUERIED", 12)) {  	    //found OPER_QUERIED
        strcpy(inputString, "OPER_QUERIED");
        if(!MakeStringEntry(p1, th, dataString, sizeof(dataString), newData)) {
          test_result = TM_FAIL;
          SetResult(test_result);
          return(TM_HAS_RESULT);
        }
        AddSingleQuotes(newData);		     // Adds single quotes for enVision STRING
        set_parameter = true;
      }
      
      else if(!strncasecmp(inputString, "RESCREEN_BINS", 13)) { 	     //found RESCREEN_BINS
        strcpy(inputString, "RESCREEN_BINS");
        if(!MakeStringEntry(p1, th, dataString, sizeof(dataString), newData)) {
          test_result = TM_FAIL;
          SetResult(test_result);
          return(TM_HAS_RESULT);
        }
        AddSingleQuotes(newData);		     // Adds single quotes for enVision STRING
        set_parameter = true;
      }
      
      else if(!strncasecmp(inputString, "TIScreenType", 12)) {  	    //found RESCREEN_BINS
        strcpy(inputString, "TIScreenType");
        if(!MakeOrdinalEntry(p1, th, dataString, sizeof(dataString), inputString, newData)) {
          test_result = TM_FAIL;
          SetResult(test_result);
          return(TM_HAS_RESULT);
        }
        set_parameter = true;
      }
      
      else if(!strncasecmp(inputString, "TISPCEnable", 10)) {		   //found TI SPC Enaable
        strcpy(inputString, "TISPCEnable");
        if(!MakeStringEntry(p1, th, dataString, sizeof(dataString), newData)) {
          test_result = TM_FAIL;
          SetResult(test_result);
          return(TM_HAS_RESULT);
        }
        AddSingleQuotes(newData);		     // Adds single quotes for enVision STRING
        set_parameter = true;
      }
      
      else if(!strncasecmp(inputString, "TWPROGNAME", 10)) {		      //found TWPROGNAME
        strcpy(inputString, "TWPROGNAME");
        if(!MakeStringEntry(p1, th, dataString, sizeof(dataString), newData)) {
          test_result = TM_FAIL;
          SetResult(test_result);
          return(TM_HAS_RESULT);
        }
        AddSingleQuotes(newData);		     // Adds single quotes for enVision STRING
        set_parameter = true;
      }
      
      else if(!strncasecmp(inputString, "TWFORCESPCFAIL", 14)) {		 
        strcpy(inputString, "TWFORCESPCFAIL");
        if(!MakeStringEntry(p1, th, dataString, sizeof(dataString), newData)) {
          test_result = TM_FAIL;
          SetResult(test_result);
          return(TM_HAS_RESULT);
        }
        AddSingleQuotes(newData);		     // Adds single quotes for enVision STRING
        set_parameter = true;
      }
      
      else if(!strncasecmp(inputString, "TWBURNINTYPE", 12)) {  		//found TWBURNINTYPE
        strcpy(inputString, "TWBURNINTYPE");
        if(!MakeStringEntry(p1, th, dataString, sizeof(dataString), newData)) {
          test_result = TM_FAIL;
          SetResult(test_result);
          return(TM_HAS_RESULT);
        }
        AddSingleQuotes(newData);		     // Adds single quotes for enVision STRING
        set_parameter = true;
      }
      
      else if(!strncasecmp(inputString, "TINeedleSoakTime", 16)) { //found TINeedleSoakTime
        strcpy(inputString, "TINeedleSoakTime");
        if(!MakeStringEntry(p1, th, dataString, sizeof(dataString), newData)) {
          test_result = TM_FAIL;
          SetResult(test_result);
          return(TM_HAS_RESULT);
        }
        set_parameter = true;
      }
      
      else if(!strncasecmp(inputString, "TIProberDeviceFile", 18)) { //found TINeedleSoakTime
        strcpy(inputString, "TIProberDeviceFile");
        if(!MakeStringEntry(p1, th, dataString, sizeof(dataString), newData)) {
          test_result = TM_FAIL;
          SetResult(test_result);
          return(TM_HAS_RESULT);
        }
        AddSingleQuotes(newData);
        set_parameter = true;
      }
      
      else if(!strncasecmp(inputString, "TIPINPKG", 8)) {	       //found TI SPC Enaable
        strcpy(inputString, "TIPINPKG");
        if(!MakeStringEntry(p1, th, dataString, sizeof(dataString), newData)) {
          test_result = TM_FAIL;
          SetResult(test_result);
          return(TM_HAS_RESULT);
        }
        AddSingleQuotes(newData);		     // Adds single quotes for enVision STRING
        set_parameter = true;
      }
      
      else if(!strncasecmp(inputString, "TWDIRECTSALE", 12)) {  	    //found TWDirectSale
        strcpy(inputString, "TWDIRECTSALE");
        if(!MakeStringEntry(p1, th, dataString, sizeof(dataString), newData)) {
          test_result = TM_FAIL;
          SetResult(test_result);
          return(TM_HAS_RESULT);
        }
        AddSingleQuotes(newData);		     // Adds single quotes for enVision STRING
        set_parameter = true;
      }
      
      else {						  // Did not find a matching tag
        char *scan_ok = fgets(dataString, sizeof(dataString), p1);  // Read to end of line and dump
      }
/*                                                                           */
/*   This is where the string is used to set the spec parameter in program   */
/*                                                                           */
      if(set_parameter == true)  //parameter needs to be set
      {
        cerr << "Setting " << inputString << " to "<< newData << "\n";
        set_parameter = false;        			 
        Object obj = Object :: Find(inputString);
        if(obj.Valid()) {  //found parameter
          if(obj.GetType() == OBJ_PARAM) {					       
            Parameter myparam = obj;  					  
            if((myparam.SetParameterValue("TIGlobalTypes", PARAM_TYP, StringS(newData))) == false) {
              th->clearStatus();
              char errString[500];
              sprintf(errString, "ERROR changing parameter %s\n", inputString);
              status = th->writeln(EV_DLOG, errString);
              if(status != EVXA::OK) {
           	const char *errBuff = th->getStatusBuffer();
           	fprintf(stderr, "EV_DLOG %s\n", errBuff);
              }
            }
          }
          else { //obj_ptr is NULL
            th->clearStatus();
            char errString[500];
            sprintf(errString, "ERROR EVO_Option = NULL\n");
            status = th->writeln(EV_DLOG, errString);
            if(status != EVXA::OK) {
               const char *errBuff = th->getStatusBuffer();
               fprintf(stderr, "EV_DLOG %s\n", errBuff);
            }
          }
        }
        else { //cannot find symbol for parameter
          th->clearStatus();
          char errString[500];
          sprintf(errString, "ERROR TR_SymbolExists %s = NULL\n", inputString);
          status = th->writeln(EV_DLOG, errString);
          if(status != EVXA::OK) {
            const char *errBuff = th->getStatusBuffer();
            fprintf(stderr, "EV_DLOG %s\n", errBuff);
          }
        }
      }
      end_of_file = fscanf(p1, "%s", inputString); // get next piece of data
    }
    //close the file
    fclose(p1);
    remove(inputfile);                   // Delete file after use to avoid confusion
  }                         
  else { // file doesn't exist or not readable
    if(access(inputfile, F_OK) != 0) {
      if(!StandardLoadComplete) {
    	th->clearStatus();
    	char errString[500];
    	sprintf(errString, "ERROR Could not read %s \n", inputfile);
    	status = th->writeln(EV_DLOG, errString);
    	if(status != EVXA::OK) {
    	  const char *errBuff = th->getStatusBuffer();
    	  fprintf(stderr, "ERROR  EV_DLOG %s doesn't exist: %s\n", inputfile, errBuff);
    	}
    	if(!RenegadeProgram) { TesterProfile(1, "Renegade ProgramLoad"); }    // Only log ProgramLoad once
    	RenegadeProgram = true;
      }
    }
  }  
//  Now, time to read the value of the user-supplied OperatorVariables that will tell
//  us the correct values for AdapterBoard, Flow, and BinMap
//
  char opvarString[100] = "TIAdapterBoard";
  Object obj = Object :: Find(opvarString);

  if(obj.Valid()) {		       // Found OpVar to read
    if(obj.GetType() == OBJ_OPVAR) {
      OpVar myopvar = obj;
      Expression MyExpr=myopvar.GetContent();
      th->clearStatus();
      char errString[500];
      StringS strvar = (MyExpr.GetValue()).GetStringS();
      sprintf(errString, "Setting AdapterBoard value to %s based on value of TIAdapterBoard\n",(const char*)strvar);
      status = th->writeln(EV_DLOG, errString);
      Adapterboard lb = Adapterboard :: Find(strvar);
      TestProg.SetActiveAdapterboard(lb);
    }
    else {	//Opvar_ptr is NULL
      th->clearStatus();
      char errString[500];
      sprintf(errString, "ERROR EVO_Option = NULL\n");
      status = th->writeln(EV_DLOG, errString);
      if(status != EVXA::OK) {
        const char *errBuff = th->getStatusBuffer();
        fprintf(stderr, "EV_DLOG %s\n", errBuff);
      }
    }
  }
  else  {    // Symbol does not exist
    th->clearStatus();
    char errString[500];
    sprintf(errString, "ERROR TR_SymbolExists TIAdapterBoard = NULL\n");
    status = th->writeln(EV_DLOG, errString);
    if(status != EVXA::OK) {
      const char *errBuff = th->getStatusBuffer();
      fprintf(stderr, "EV_DLOG %s\n", errBuff);
    }
  }
	
  strcpy(opvarString, "TIBinMap");
  obj = Object :: Find(opvarString);

  if(obj.Valid()) {		       // Found OpVar to read
    if(obj.GetType() == OBJ_OPVAR) {
      OpVar myopvar = obj;
      Expression MyExpr=myopvar.GetContent();
      th->clearStatus();
      char errString[500];
      StringS strvar = (MyExpr.GetValue()).GetStringS();
      sprintf(errString, "Setting BinMap value to %s based on value of TIBinMap\n",(const char*)strvar);
      status = th->writeln(EV_DLOG, errString);
      BinMap bm = BinMap :: Find(strvar);
      TestProg.SetActiveBinMap(bm);
    }
    else {    //Opvar_ptr is NULL
      th->clearStatus();
      char errString[500];
      sprintf(errString, "ERROR EVO_Option = NULL\n");
      status = th->writeln(EV_DLOG, errString);
      if(status != EVXA::OK) {
        const char *errBuff = th->getStatusBuffer();
        fprintf(stderr, "EV_DLOG %s\n", errBuff);
      }
    }
  }
  else {    // Symbol does not exist
    th->clearStatus();
    char errString[500];
    sprintf(errString, "ERROR TR_SymbolExists TIBinMap = NULL\n");
    status = th->writeln(EV_DLOG, errString);
    if(status != EVXA::OK) {
       const char *errBuff = th->getStatusBuffer();
       fprintf(stderr, "EV_DLOG %s\n", errBuff);
    }
  }

  strcpy(opvarString, "TIFlow");
  obj = Object :: Find(opvarString);

  if(obj.Valid()) {		       // Found OpVar to read
    if(obj.GetType() == OBJ_OPVAR) {
      OpVar myopvar = obj;
      Expression MyExpr=myopvar.GetContent();
      th->clearStatus();
      char errString[500];
      StringS strvar = (MyExpr.GetValue()).GetStringS();
      sprintf(errString, "Setting Flow value to %s based on value of TIFlow\n", (const char*)strvar);
      status = th->writeln(EV_DLOG, errString);		 
      Flow flow1 = Flow :: Find(strvar);
      TestProg.SetActiveFlow(flow1);
    }
    else {    //Opvar_ptr is NULL
      th->clearStatus();
      char errString[500];
      sprintf(errString, "ERROR EVO_Option = NULL\n");
      status = th->writeln(EV_DLOG, errString);
      if(status != EVXA::OK) {
  	const char *errBuff = th->getStatusBuffer();
  	fprintf(stderr, "EV_DLOG %s\n", errBuff);
      }
    }
  }
  else  {    // Symbol does not exist
    th->clearStatus();
    char errString[500];
    sprintf(errString, "ERROR TR_SymbolExists TIFlow = NULL\n");
    status = th->writeln(EV_DLOG, errString);
    if(status != EVXA::OK) {
      const char *errBuff = th->getStatusBuffer();
      fprintf(stderr, "EV_DLOG %s\n", errBuff);
    }
  }

  //EV_CURTP->GlobalUpdate(); //Not needed 

  test_result = TM_PASS;
  SetResult(test_result);
  return TM_HAS_RESULT;

}

bool ReadOperatorInputs::MakeStringEntry(FILE* p1, TestheadConnection* th, char* datastr, int datasize, char* resultstr)
{
  EVXAStatus status;

  char *scan_ok = fgets(datastr, datasize, p1);
  if(scan_ok == NULL) {
    th->clearStatus();
    status = th->writeln(EV_DLOG, "ERROR getting TIOperatorName, return\n");
    if(status != EVXA::OK) {
      const char *errBuff = th->getStatusBuffer();
      fprintf(stderr, "ERROR TIOperatorName EV_DLOG stream not working: %s\n", errBuff);
    }
    return 0 ;
  }
  //get rid of newline
  int len=strlen(datastr);
  datastr[len-1] = '\0';
  strcpy(resultstr, datastr + 1);  // get rid of space
  return true;
}

bool ReadOperatorInputs::MakeOrdinalEntry(FILE* p1, TestheadConnection* th, char* datastr, int datasize, char* inputstr, char* resultstr)
{
  char tempstr[100];
  EVXAStatus status;
  
  char *scan_ok = fgets(datastr, datasize, p1);
  if(scan_ok == NULL) {
    th->clearStatus();
    status = th->writeln(EV_DLOG, "ERROR getting %s, return\n", inputstr);
    if(status != EVXA::OK) {
      const char *errBuff = th->getStatusBuffer();
      fprintf(stderr, "ERROR %s EV_DLOG stream not working: %s\n", inputstr, errBuff);
    }
    return 0;
  }
  //get rid of newline
  int len=strlen(datastr);
  datastr[len-1] = '\0';
  strcpy(tempstr, "value(");
  strcat(tempstr, inputstr);
  strcat(tempstr, ":");
  strcat(tempstr, datastr+1);   // add one to eliminate space
  strcat(tempstr, ")");
  strcpy(resultstr, tempstr);
  return true;
  
}

void ReadOperatorInputs::AddSingleQuotes(char* cnvtstr)
{
  char tempstr[512];
  strcpy(tempstr, "'");
  strcat(tempstr, cnvtstr);
  strcat(tempstr, "'");
  strcpy(cnvtstr, tempstr);
}

void ReadOperatorInputs::TesterProfile(int profiletype, const char* profilecmt)
{
  char profilefile[250];
  char statusfile[250];
  char datetime[30];
  char oeebuf[512];

  TestheadConnection *th = TestProg.GetProgramControl()->getTestheadConnection();

  char *testername = getenv("LTX_TESTER");
  int simulation;
  simulation = GetSimulationMode(testername);
  BuildFileNameString(profilefile, TesterProfileFile, testername, th->getHead(), simulation);
  BuildFileNameString(statusfile,  TesterStatusFile, testername, th->getHead(), simulation);
  BuildDateTimeString(time(0), datetime);
// Had to split the sprintf into two parts, don't know why. Always got a sigsegv if I did not
  sprintf(oeebuf, "%5d%-22.22s%-10.10s%-20.20s%-15.15s %-9.9s %-9.9s  %-30.30s%2.2c%12.12s %-5.5s %-20.20s %-20.20s", 
          profiletype, datetime, getenv("USER"), (const char* )SYS.GetProgramFileName(), "",
          "", "", profilecmt, 'E', "0",
          (const char*)StdProgRev, "", "");
  sprintf(oeebuf, "%s SEGN=%-4.4s LOGP=%-4.4d", oeebuf, "1", 0);
  WriteTIFile(statusfile, "w", oeebuf, NOROLLOVER);
  WriteTIFile(profilefile, "a", oeebuf, NOROLLOVER);
}

int ReadOperatorInputs::GetSimulationMode(char* tname)
{
  if (strstr(tname, "_sim") == 0) 
    return 0;
  else
    return 1;
}

BoolM ReadOperatorInputs::ParamCheck()
{
    StringS error_message;
    BoolM param_check_status = true;

    return param_check_status;
}

ReadOperatorInputs::ReadOperatorInputs()
{
}
