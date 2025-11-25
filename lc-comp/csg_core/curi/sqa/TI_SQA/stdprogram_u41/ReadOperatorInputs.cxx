 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : ReadOperatorInputs.cxx                
        VERSION NO.     : 1.66
        FILE CREATED    : 11/29/12 14:31:29
        PREVIOUS DELTA  : 09/19/11 16:10:53
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.ReadOperatorInputs.cxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  ReadOperatorInputs.cxx           ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***        1.1     10/08/00    SCCS release of ReadOperatorInputs   ***/
/***  dvo   1.2     10/08/00    Fix position of "return" call in file***/
/***                            reading segment of code              ***/
/***  dvo   1.3     10/10/00    Use global file name list, update for***/
/***                            all TI standard names and types      ***/
/***  dvo   1.4     10/11/00    Change all TI standard variables from***/
/***                            OperatorVariables to Spec Parameters ***/
/***  dvo   1.5     10/11/00    Change writelns to use fprints string***/
/***  dvo   1.6     10/13/00    Transfer by enumerated type symbols  ***/
/***  dvo   1.7     10/13/00    Add TITestTempValue                  ***/
/***  dvo   1.8     10/15/00    Add support for setting LoadBoard    ***/
/***  dvo   1.9     10/15/00    Add support for setting Flow, BinMap ***/
/***  dvo   1.10    10/15/00    Remove OperatorInputData after read  ***/
/***  dvo   1.11    10/16/00    Move OperatorInputData to central    ***/
/***                            location (/opt/ltx/ltx_os/testers...)***/
/***  dvo   1.12    10/16/00    Clean up output to dataviewer        ***/
/***  dvo   1.13    11/02/00    More clean up output to dataviewer   ***/
/***  dvo   1.14    12/17/00    Move BuildFileNameString to shared   ***/
/***  dvo   1.15    12/17/00    Correct args to BuildFileNameString  ***/
/***  dvo   1.16    12/19/00    Chg TIFileNames.hxx to TIFileIO.hxx  ***/
/***  dvo   1.17    12/20/00    Use TIFileIO, get correct head number***/
/***  dvo   1.18    05/22/01    Set Active External Interface based  ***/
/***                            on user input                        ***/
/***  dvo   1.19    05/22/01    Use strtok to be sure blanks are     ***/
/***                            skipped when setting external EIM    ***/
/***  dvo   1.20    06/01/01    Major cleanup of code, moving all    ***/
/***                            string manipulation into functions;  ***/
/***                            Add support for TICardType           ***/
/***  dvo   1.21    06/01/01    Make TICardType Ordinal              ***/
/***  dvo   1.22    06/01/01    Debug TICardType entry               ***/
/***  dvo   1.23    06/04/01    Remove unused tempString             ***/
/***  dvo   1.24    06/19/01    Change TESTER_NAME to LTX_TESTER for ***/
/***                            R10.8                                ***/
/***  dvo   1.25    08/24/01    Output string types (TIFELot,        ***/
/***                            TISMS370Lot, TISMSDeviceName) to spec***/
/***  dvo   1.26    10/02/01    Add additional TestWare/LotControl   ***/
/***                            variables                            ***/
/***  dvo   1.27    10/19/01    Add correct return values, add Global***/
/***                            Update                               ***/
/***  dvo   1.28    02/11/02    Add TIProberOvertravel, fix char     ***/
/***                            counts on several string compares    ***/
/***  dvo   1.29    04/08/02    AddSingleQuotes for TIDesignRev,     ***/
/***                            TIDieName                            ***/
/***  dvo   1.30    04/28/02    Add TIOutlierLimit                   ***/
/***  dvo   1.31    08/31/03    Add testerprofile output Load/Unload ***/
/***                            codes for TI standard programs loaded***/
/***                            through means other than tpfusion    ***/
/***  dvo   1.32    12/05/03    Send TIProbeCard value to program if ***/
/***                            it was found in lotinfo1 file        ***/
/***  dvo   1.33    12/22/03    Save StandardLoadComplete status and ***/
/***                            use to guard sending RenegadeProgram ***/
/***  dvo   1.34    02/19/04    Fix testhead number in simulation    ***/
/***  dvo   1.35    02/26/04    Fix simulation check logic           ***/
/***  dvo   1.36    04/06/04    Add support for TITestAreaString     ***/
/***  dvo   1.37    04/08/04    Add TWLOTDEF                         ***/
/***  dvo   1.38    04/09/04    Add TWLCMODE                         ***/
/***  dvo   1.39    04/26/04    Add OPER_QUERIED, RESCREEN_BINS, and ***/
/***                            LCSCREENTYPE                         ***/
/***  dvo   1.40    04/26/04    Change LCSCREENTYPE to ordinal so it ***/
/***                            will be validated                    ***/
/***  dvo   1.41    04/27/04    Change LCSCREENTYPE to               ***/
/***                            TWLotControlScreenType               ***/
/***  wbb   1.42    05/02/04    Change TWLotControlScreenType to     ***/
/***                            TIScreenType                         ***/
/***  dvo   1.43    05/05/04    Add TISPCEnable                      ***/
/***  dvo   1.44    05/08/04    Add TWPROG                           ***/
/***  dvo   1.45    05/08/04    Add TIOperation                      ***/
/***  dvo   1.46    05/16/04    Add TWFORCESPCFAIL and TWBURNINTYPE  ***/
/***  dvo   1.47    06/16/04    Add TINeedleSoakTime                 ***/
/***  dvo   1.48    07/19/04    Clean up Dataviewer output           ***/
/***  dvo   1.49    07/25/04    Clean up of fprintf statements       ***/
/***  dvo   1.50    09/14/04    Change name from TIProberOvertravel  ***/
/***                            to TIOvertravel                      ***/
/***  dvo   1.51    10/24/04    Add Revision to TesterProfile output ***/
/***  dvo   1.52    10/24/04    Remove extraneous permission check on***/
/***                            testerprofile files which caused bad ***/
/***                            RenegadeProgram crashes; Add LogError***/
/***                            to support LogError in TIFileIO      ***/
/***  dvo   1.53    10/24/04    Make all lotinfo tag names case-     ***/
/***                            insensitive; Do not do compare of    ***/
/***                            value if tag is not found; Change    ***/
/***                            TWPROG to TWPROGNAME; Add            ***/
/***                            TIFlatOrientation                    ***/
/***  dvo   1.54    10/26/04    Fix bug with TIROMCode, TIDieName,   ***/
/***                            and TIDesignRev variables being      ***/
/***                            overwritten by the Set values        ***/
/***  dvo   1.55    11/19/04    Add TIProberDeviceFile               ***/
/***  dvo   1.56    12/14/04    AddSingleQuotes to TIProberDeviceFile***/
/***  dvo   1.57    01/18/07    Change testerstatus file to "w" and  ***/
/***                            write testerstatus before profile    ***/
/***  dvo   1.58    06/03/07    Add ENTITY_GROUP                     ***/
/***  dvo   1.59    01/12/07    Ensure RenegadeProgramLoad logged to ***/
/***                            testerprofile only once/program load ***/
/***  dvo   1.60    09/04/08    Changes for R15.2 compatibility      ***/
/***  dvo   1.61    09/09/08    Add TIPINPKG lotinfo variable        ***/
/***  dvo   1.62    03/16/09    Add rollover support for log files   ***/
/***  dvo   1.63    07/31/10    Change TICardType to STRING          ***/
/***  ags   1.64    08/06/10    Add TWDirectSale                     ***/
/***  dvo   1.65    10/12/10    Add SMSALIAS, TWMATERIALTYPE,        ***/
/***                            TW_SHIPLOT, TWSAPBATGCHNO, FACILITY, ***/
/***                            TWNUMCARDSITES, TWLOTCONTROLEVENT,   ***/
/***                            TISWRFlag and HandlerSoakTime to S   ***/
/***                            message                              ***/
/***  dvo   1.66    09/19/11    Passthrough ZInterfaceBd and FamilyBD***/
/***                                                                 ***/
/***********************************************************************/


//******************************************************************************
//
//  Module : ReadOperatorInputs.cxx
//  Purpose: Source file for ReadOperatorInputs
//
//******************************************************************************

// IMPORT LIBRARIES ************************************************************

#include "ReadOperatorInputs.hxx"
#include "ReadOperatorInputs.mid"
#include "TIFileIO.hxx"
#include <TestProg.hxx>
#include <EVO_Parameter.hxx>
#include <stdlib.h>
#include "Revision.cxx"
static boolean RenegadeProgram = FALSE;
static boolean StandardLoadComplete = FALSE;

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


//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
ev_multi_int32 ReadOperatorInputs::Execute( void )
{
    EVXAStatus status;
  TestheadConnection *th = EV_CURTP->GetProgramControlPtr()->getTestheadConnection();

  //open the TIOperatorInputFile and look for data
  char inputfile[200];

  char *testername = getenv("LTX_TESTER");
  int simulation = GetSimulationMode(testername);
  BuildFileNameString(inputfile, TIOperatorInputFile, testername, th->getHead(), simulation);
  if(access(inputfile, R_OK) == 0) {                          // file exists
    StandardLoadComplete = TRUE;
    FILE *p1 = fopen(inputfile, "r");
    if(p1 == NULL) {
      th->clearStatus();
      char errString[500];
      sprintf(errString, "ERROR %s FILE PTR = NULL, return\n", inputfile);
      status = th->writeln(EV_DLOG, errString);
      if(status != EVXA::OK) {
	const char *errBuff = th->getStatusBuffer();
	fprintf(stderr, "ERROR  FILE PTR EV_DLOG stream not working: %s\n", errBuff);
      return(( ev_multi_int32 )0 );
      }
    }
      
    //read the data file
    char inputString[100] = "";
    char dataString[100];
    char newData[100];
    
    int end_of_file = fscanf(p1, "%s", inputString);

    while (end_of_file != EOF) {
      boolean set_parameter = FALSE; // Flag to set parameter
      if(!strncasecmp(inputString, "TIOperatorName", 14)) { //found operator name
        strcpy(inputString, "TIOperatorName");       // Preserve test program case
        if  (!MakeStringEntry(p1, th, dataString, sizeof(dataString), newData))
          return ( ev_multi_int32 )0;
	EV_CURTP->SetOperator(newData);
      }

      else if(!strncasecmp(inputString, "TIProgramName", 13)) { //found Program Name
        strcpy(inputString, "TIProgramName");       // Preserve test program case
        if  (!MakeStringEntry(p1, th, dataString, sizeof(dataString), newData))
          return ( ev_multi_int32 )0;
        AddSingleQuotes(newData);                    // Adds single quotes for enVision STRING
        set_parameter = TRUE;
      }

      else if(!strncasecmp(inputString, "TIDeviceProgram", 15)) { //found TIDeviceProgram
        strcpy(inputString, "TIDeviceProgram");
        if  (!MakeStringEntry(p1, th, dataString, sizeof(dataString), newData))
          return ( ev_multi_int32 )0;
        AddSingleQuotes(newData);                    // Adds single quotes for enVision STRING
        set_parameter = TRUE;
      }

      else if(!strncasecmp(inputString, "TIFELot", 7)) { //found Fab lot
        strcpy(inputString, "TIFELot");
        if  (!MakeStringEntry(p1, th, dataString, sizeof(dataString), newData))
          return ( ev_multi_int32 )0;
	EV_CURTP->SetLotId(newData);
        AddSingleQuotes(newData);                    // Adds single quotes for enVision STRING
        set_parameter = TRUE;
      }

      else if(!strncasecmp(inputString, "TISMSDeviceName", 15)) { //found SMS Device name
        strcpy(inputString, "TISMSDeviceName");
        if  (!MakeStringEntry(p1, th, dataString, sizeof(dataString), newData))
          return ( ev_multi_int32 )0;
	EV_CURTP->SetDevice(newData);
        AddSingleQuotes(newData);                    // Adds single quotes for enVision STRING
        set_parameter = TRUE;
      }

      else if(!strncasecmp(inputString, "TISMS370Lot", 11)) { //found SMS Lot
        strcpy(inputString, "TISMS370Lot");
        if  (!MakeStringEntry(p1, th, dataString, sizeof(dataString), newData))
          return ( ev_multi_int32 )0;
	EV_CURTP->SetSublotId(newData);
        AddSingleQuotes(newData);                    // Adds single quotes for enVision STRING
        set_parameter = TRUE;
      }

      else if(!strncasecmp(inputString, "TIProbeCard", 11)) { //found probe card
        strcpy(inputString, "TIProbeCard");
        if  (!MakeStringEntry(p1, th, dataString, sizeof(dataString), newData))
          return ( ev_multi_int32 )0;
          AddSingleQuotes(newData);                  // Adds single quotes for enVision STRING
	set_parameter = TRUE;
      }
      
      else if(!strncasecmp(inputString, "TIDeviceType", 12)) { //found TIDeviceType
        strcpy(inputString, "TIDeviceType");
        if (!MakeOrdinalEntry(p1, th, dataString, sizeof(dataString), inputString, newData))
          return ( ev_multi_int32 )0;
        set_parameter = TRUE;
      }

      else if(!strncasecmp(inputString, "TIUTT", 5)) { //found UTT
        strcpy(inputString, "TIUTT");
        if  (!MakeStringEntry(p1, th, dataString, sizeof(dataString), newData))
          return ( ev_multi_int32 )0;
        set_parameter = TRUE;
      }

      else if(!strncasecmp(inputString, "TICurrPassUTT", 13)) { //found UTT
        strcpy(inputString, "TICurrPassUTT");
        if  (!MakeStringEntry(p1, th, dataString, sizeof(dataString), newData))
          return ( ev_multi_int32 )0;
        set_parameter = TRUE;
      }

      else if(!strncasecmp(inputString, "TIWorkCenter", 12)) { //found Workcenter 
        strcpy(inputString, "TIWorkCenter");
        if  (!MakeStringEntry(p1, th, dataString, sizeof(dataString), newData))
          return ( ev_multi_int32 )0;
        set_parameter = TRUE;
      }


      else if(!strncasecmp(inputString, "TITestTempValue", 15)) { //found test temp
        strcpy(inputString, "TITestTempValue");
        if  (!MakeStringEntry(p1, th, dataString, sizeof(dataString), newData))
          return ( ev_multi_int32 )0;
	set_parameter = TRUE;
      }
      
      else if(!strncasecmp(inputString, "TITestTemp", 10)) { //found TestTemp
        strcpy(inputString, "TITestTemp");
        if (!MakeOrdinalEntry(p1, th, dataString, sizeof(dataString), inputString, newData))
          return ( ev_multi_int32 )0;
	set_parameter = TRUE;
      }
      
      else if(!strncasecmp(inputString, "TITestType", 10)) { //found TestType
        strcpy(inputString, "TITestType");
        if (!MakeOrdinalEntry(p1, th, dataString, sizeof(dataString), inputString, newData))
          return ( ev_multi_int32 )0;
	set_parameter = TRUE;
      }
      
      else if(!strncasecmp(inputString, "TILot", 5)) { //found Lot
        strcpy(inputString, "TILot");
        if (!MakeOrdinalEntry(p1, th, dataString, sizeof(dataString), inputString, newData))
          return ( ev_multi_int32 )0;
	set_parameter = TRUE;
      }
      
      else if(!strncasecmp(inputString, "TIFabSite", 9)) { //found FabSite
        strcpy(inputString, "TIFabSite");
        if (!MakeOrdinalEntry(p1, th, dataString, sizeof(dataString), inputString, newData))
          return ( ev_multi_int32 )0;
	set_parameter = TRUE;
      }
      
      else if(!strncasecmp(inputString, "TIOvertravel", 12)) { //found ProberOvertravel
        strcpy(inputString, "TIOvertravel");
        if  (!MakeStringEntry(p1, th, dataString, sizeof(dataString), newData))
          return ( ev_multi_int32 )0;
        set_parameter = TRUE;
      }

      else if(!strncasecmp(inputString, "TIFlatOrientation", 17)) { //found ProberOvertravel
        strcpy(inputString, "TIFlatOrientation");
        if  (!MakeStringEntry(p1, th, dataString, sizeof(dataString), newData))
          return ( ev_multi_int32 )0;
        set_parameter = TRUE;
      }

      else if(!strncasecmp(inputString, "TIHandlerType", 13)) {                  //found Handler type
        strcpy(inputString, "TIHandlerType");
        if (!MakeOrdinalEntry(p1, th, dataString, sizeof(dataString), inputString, newData))
          return ( ev_multi_int32 )0;

        char *eimstr = strtok(dataString, " ");                             // Select the correct EIM now
        if (TR_SymbolExists(eimstr)) {
          BaseSymbol* eimtoset = TR_FindSymbol(eimstr, EV_EXTINTF);
          EV_CURTP->SetActiveExtIntf(eimtoset);
        }
        else {
	  th->clearStatus();
	  status = th->writeln(EV_DLOG, "ERROR setting ActiveExtIntf\n");
        }

	set_parameter = TRUE;
      }
      
      else if(!strncasecmp(inputString, "TITestSite", 10)) { //found TestSite
        strcpy(inputString, "TITestSite");
        if (!MakeOrdinalEntry(p1, th, dataString, sizeof(dataString), inputString, newData))
          return ( ev_multi_int32 )0;
	set_parameter = TRUE;
      }
      
      else if(!strncasecmp(inputString, "TITestAreaString", 16)) { //found TestAreaString
        strcpy(inputString, "TITestAreaString");
        if (!MakeStringEntry(p1, th, dataString, sizeof(dataString), newData))
          return ( ev_multi_int32 )0;
        AddSingleQuotes(newData);
        set_parameter = TRUE;
      }

      else if(!strncasecmp(inputString, "TITestArea", 10)) { //found TestArea
        strcpy(inputString, "TITestArea");
        if (!MakeOrdinalEntry(p1, th, dataString, sizeof(dataString), inputString, newData))
          return ( ev_multi_int32 )0;
        set_parameter = TRUE;
      }

      else if(!strncasecmp(inputString, "TICardType", 10)) { //found Card type
        strcpy(inputString, "TICardType");
        if (!MakeStringEntry(p1, th, dataString, sizeof(dataString), newData))
          return ( ev_multi_int32 )0;
        AddSingleQuotes(newData);                    // Adds single quotes for enVision STRING
        set_parameter = TRUE;
      }

      else if(!strncasecmp(inputString, "TIROMCodeSet", 12)) { // Found TIROMCodeSet. Must be before TIROMCode,
        strcpy(inputString, "TIROMCodeSet");                   // otherwise will match TIROMCode
        if  (!MakeStringEntry(p1, th, dataString, sizeof(dataString), newData))
          return ( ev_multi_int32 )0;
        set_parameter = TRUE;
      }

      else if(!strncasecmp(inputString, "TIROMCode", 9)) { //found TIROMCode
        strcpy(inputString, "TIROMCode");
        if  (!MakeStringEntry(p1, th, dataString, sizeof(dataString), newData))
          return ( ev_multi_int32 )0;
        AddSingleQuotes(newData);                    // Adds single quotes for enVision STRING
        set_parameter = TRUE;
      }

      else if(!strncasecmp(inputString, "TIDieNameSet", 12)) { // Found DieNameSet. Must be before TIDieName, 
        strcpy(inputString, "TIDieNameSet");                   // otherwise will match TIDieName
        if  (!MakeStringEntry(p1, th, dataString, sizeof(dataString), newData))
          return ( ev_multi_int32 )0;
        set_parameter = TRUE;
      }

      else if(!strncasecmp(inputString, "TIDieName", 9)) { //found Die Name
        strcpy(inputString, "TIDieName");
        if  (!MakeStringEntry(p1, th, dataString, sizeof(dataString), newData))
          return ( ev_multi_int32 )0;
        AddSingleQuotes(newData);                    // Adds single quotes for enVision STRING
        set_parameter = TRUE;
      }

      else if(!strncasecmp(inputString, "TIDesignRevSet", 14)) { //found DesignRevSet. Must before TIDesignRev,
        strcpy(inputString, "TIDesignRevSet");                   // otherwise will match TIDesignRev
        if  (!MakeStringEntry(p1, th, dataString, sizeof(dataString), newData))
          return ( ev_multi_int32 )0;
        set_parameter = TRUE;
      }
      
      else if(!strncasecmp(inputString, "TIDesignRev", 11)) { //found Design Rev
        strcpy(inputString, "TIDesignRev");
        if  (!MakeStringEntry(p1, th, dataString, sizeof(dataString), newData))
          return ( ev_multi_int32 )0;
        AddSingleQuotes(newData);                    // Adds single quotes for enVision STRING
        set_parameter = TRUE;
      }

      else if(!strncasecmp(inputString, "TIZInterfaceBD", 14)) { //found TIZInterfaceBD
        strcpy(inputString, "TIZInterfaceBD");
        if  (!MakeStringEntry(p1, th, dataString, sizeof(dataString), newData))
          return ( ev_multi_int32 )0;
        AddSingleQuotes(newData);                    // Adds single quotes for enVision STRING
        set_parameter = TRUE;
      }

      else if(!strncasecmp(inputString, "TIFamilyBD", 10)) { //found TIFamilyBD
        strcpy(inputString, "TIFamilyBD");
        if  (!MakeStringEntry(p1, th, dataString, sizeof(dataString), newData))
          return ( ev_multi_int32 )0;
        AddSingleQuotes(newData);                    // Adds single quotes for enVision STRING
        set_parameter = TRUE;
      }

      else if(!strncasecmp(inputString, "TIOutlierLimit", 14)) { //found TIOutlierLimit
        strcpy(inputString, "TIOutlierLimit");
        if  (!MakeStringEntry(p1, th, dataString, sizeof(dataString), newData))
          return ( ev_multi_int32 )0;
        set_parameter = TRUE;
      }

      else if(!strncasecmp(inputString, "TIOperation", 11)) { //found TIOperation
        strcpy(inputString, "TIOperation");
        if  (!MakeStringEntry(p1, th, dataString, sizeof(dataString), newData))
          return ( ev_multi_int32 )0;
        set_parameter = TRUE;
      }

      else if(!strncasecmp(inputString, "TWLOTDEF", 8)) {              //found TWLOTDEF
        strcpy(inputString, "TWLOTDEF");
        if  (!MakeStringEntry(p1, th, dataString, sizeof(dataString), newData))
          return ( ev_multi_int32 )0;
        AddSingleQuotes(newData);                    // Adds single quotes for enVision STRING
        set_parameter = TRUE;
      }

      else if(!strncasecmp(inputString, "TWLCMODE", 8)) {              //found TWLCMODE
        strcpy(inputString, "TWLCMODE");
        if  (!MakeStringEntry(p1, th, dataString, sizeof(dataString), newData))
          return ( ev_multi_int32 )0;
        AddSingleQuotes(newData);                    // Adds single quotes for enVision STRING
        set_parameter = TRUE;
      }

      else if(!strncasecmp(inputString, "TISMSALIAS", 10)) {              //found TISMSALIAS
        strcpy(inputString, "TISMSAlias");
        if  (!MakeStringEntry(p1, th, dataString, sizeof(dataString), newData))
          return ( ev_multi_int32 )0;
        AddSingleQuotes(newData);                    // Adds single quotes for enVision STRING
        set_parameter = TRUE;
      }

      else if(!strncasecmp(inputString, "TWMATERIALTYPE", 14)) {              //found TWMATERIALTYPE
        strcpy(inputString, "TIMATERIALTYPE");
        if  (!MakeStringEntry(p1, th, dataString, sizeof(dataString), newData))
          return ( ev_multi_int32 )0;
        AddSingleQuotes(newData);                    // Adds single quotes for enVision STRING
        set_parameter = TRUE;
      }

      else if(!strncasecmp(inputString, "TW_SHIPLOT", 10)) {              //found TW_SHIPLOT
        strcpy(inputString, "TW_SHIPLOT");
        if  (!MakeStringEntry(p1, th, dataString, sizeof(dataString), newData))
          return ( ev_multi_int32 )0;
        AddSingleQuotes(newData);                    // Adds single quotes for enVision STRING
        set_parameter = TRUE;
      }

      else if(!strncasecmp(inputString, "TWSAPBATCHNO", 12)) {            // found TWSAPBATCHNO
        strcpy(inputString, "TISAPBATCHNO");
        if  (!MakeStringEntry(p1, th, dataString, sizeof(dataString), newData))
          return ( ev_multi_int32 )0;
        AddSingleQuotes(newData);                    // Adds single quotes for enVision STRING
        set_parameter = TRUE;
      }

      else if(!strncasecmp(inputString, "TWNUMCARDSITES", 14)) {              //found TWNUMCARDSITES
        strcpy(inputString, "TWNUMCARDSITES");
        if  (!MakeStringEntry(p1, th, dataString, sizeof(dataString), newData))
          return ( ev_multi_int32 )0;
        AddSingleQuotes(newData);                    // Adds single quotes for enVision STRING
        set_parameter = TRUE;
      }

      else if(!strncasecmp(inputString, "TWLOTCONTROLEVENT", 17)) {              //found TWLOTCONTROLEVENT
        strcpy(inputString, "TWLOTCONTROLEVENT");
        if  (!MakeStringEntry(p1, th, dataString, sizeof(dataString), newData))
          return ( ev_multi_int32 )0;
        AddSingleQuotes(newData);                    // Adds single quotes for enVision STRING
        set_parameter = TRUE;
      }

      else if(!strncasecmp(inputString, "FACILITY", 10)) {              //found FACILITY
        strcpy(inputString, "FACILITY");
        if  (!MakeStringEntry(p1, th, dataString, sizeof(dataString), newData))
          return ( ev_multi_int32 )0;
        AddSingleQuotes(newData);                    // Adds single quotes for enVision STRING
        set_parameter = TRUE;
      }

      else if(!strncasecmp(inputString, "TISWRFlag", 10)) {              //found TISWRFlag
        strcpy(inputString, "TISWRFlag");
        if  (!MakeStringEntry(p1, th, dataString, sizeof(dataString), newData))
          return ( ev_multi_int32 )0;
        AddSingleQuotes(newData);                    // Adds single quotes for enVision STRING
        set_parameter = TRUE;
      }

      else if(!strncasecmp(inputString, "ENTITY_GROUP", 12)) {              //found TWLCMODE
        strcpy(inputString, "ENTITY_GROUP");
        if  (!MakeStringEntry(p1, th, dataString, sizeof(dataString), newData))
          return ( ev_multi_int32 )0;
        AddSingleQuotes(newData);                    // Adds single quotes for enVision STRING
        set_parameter = TRUE;
      }

      else if(!strncasecmp(inputString, "OPER_QUERIED", 12)) {              //found OPER_QUERIED
        strcpy(inputString, "OPER_QUERIED");
        if  (!MakeStringEntry(p1, th, dataString, sizeof(dataString), newData))
          return ( ev_multi_int32 )0;
        AddSingleQuotes(newData);                    // Adds single quotes for enVision STRING
        set_parameter = TRUE;
      }

      else if(!strncasecmp(inputString, "RESCREEN_BINS", 13)) {              //found RESCREEN_BINS
        strcpy(inputString, "RESCREEN_BINS");
        if  (!MakeStringEntry(p1, th, dataString, sizeof(dataString), newData))
          return ( ev_multi_int32 )0;
        AddSingleQuotes(newData);                    // Adds single quotes for enVision STRING
        set_parameter = TRUE;
      }

      else if(!strncasecmp(inputString, "TIScreenType", 12)) {              //found RESCREEN_BINS
        strcpy(inputString, "TIScreenType");
        if (!MakeOrdinalEntry(p1, th, dataString, sizeof(dataString), inputString, newData))
          return ( ev_multi_int32 )0;
        set_parameter = TRUE;
      }

      else if(!strncasecmp(inputString, "TISPCEnable", 10)) {              //found TI SPC Enaable
        strcpy(inputString, "TISPCEnable");
        if  (!MakeStringEntry(p1, th, dataString, sizeof(dataString), newData))
          return ( ev_multi_int32 )0;
        AddSingleQuotes(newData);                    // Adds single quotes for enVision STRING
        set_parameter = TRUE;
      }

      else if(!strncasecmp(inputString, "TWPROGNAME", 10)) {                  //found TWPROGNAME
        strcpy(inputString, "TWPROGNAME");
        if  (!MakeStringEntry(p1, th, dataString, sizeof(dataString), newData))
          return ( ev_multi_int32 )0;
        AddSingleQuotes(newData);                    // Adds single quotes for enVision STRING
        set_parameter = TRUE;
      }

      else if(!strncasecmp(inputString, "TWFORCESPCFAIL", 14)) {                 
        strcpy(inputString, "TWFORCESPCFAIL");
        if  (!MakeStringEntry(p1, th, dataString, sizeof(dataString), newData))
          return ( ev_multi_int32 )0;
        AddSingleQuotes(newData);                    // Adds single quotes for enVision STRING
        set_parameter = TRUE;
      }

      else if(!strncasecmp(inputString, "TWBURNINTYPE", 12)) {                  //found TWBURNINTYPE
        strcpy(inputString, "TWBURNINTYPE");
        if  (!MakeStringEntry(p1, th, dataString, sizeof(dataString), newData))
          return ( ev_multi_int32 )0;
        AddSingleQuotes(newData);                    // Adds single quotes for enVision STRING
        set_parameter = TRUE;
      }

      else if(!strncasecmp(inputString, "TINeedleSoakTime", 16)) { //found TINeedleSoakTime
        strcpy(inputString, "TINeedleSoakTime");
        if  (!MakeStringEntry(p1, th, dataString, sizeof(dataString), newData))
          return ( ev_multi_int32 )0;
        set_parameter = TRUE;
      }

      else if(!strncasecmp(inputString, "TIProberDeviceFile", 18)) { //found TINeedleSoakTime
        strcpy(inputString, "TIProberDeviceFile");
        if  (!MakeStringEntry(p1, th, dataString, sizeof(dataString), newData))
          return ( ev_multi_int32 )0;
        AddSingleQuotes(newData);
        set_parameter = TRUE;
      }

      else if(!strncasecmp(inputString, "TIPINPKG", 8)) {              //found TI SPC Enaable
        strcpy(inputString, "TIPINPKG");
        if  (!MakeStringEntry(p1, th, dataString, sizeof(dataString), newData))
          return ( ev_multi_int32 )0;
        AddSingleQuotes(newData);                    // Adds single quotes for enVision STRING
        set_parameter = TRUE;
      }

      else if(!strncasecmp(inputString, "TWDIRECTSALE", 12)) {              //found TWDirectSale
        strcpy(inputString, "TWDIRECTSALE");
        if  (!MakeStringEntry(p1, th, dataString, sizeof(dataString), newData))
          return ( ev_multi_int32 )0;
        AddSingleQuotes(newData);                    // Adds single quotes for enVision STRING
        set_parameter = TRUE;
      }

      else {                                              // Did not find a matching tag
        char *scan_ok = fgets(dataString, sizeof(dataString), p1);  // Read to end of line and dump
      }


/*                                                                           */
/*   This is where the string is used to set the spec parameter in program   */
/*                                                                           */

      if(set_parameter == TRUE)  //parameter needs to be set
      {
        cerr << "Setting " << inputString << " to "<< newData << "\n";

	set_parameter = FALSE;
	if(TR_SymbolExists(inputString) ) { //found parameter
	  EVO_Parameter *obj_ptr = (EVO_Parameter *) TR_FindSymbol (inputString, EV_PARAM);
	  if(obj_ptr != NULL) {
	      if (obj_ptr->ChangeExpr(1, newData) == 0) {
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
      if (access(inputfile, F_OK) != 0) 
      {
        if (!StandardLoadComplete)
        {
          th->clearStatus();
          char errString[500];
          sprintf(errString, "ERROR Could not read %s \n", inputfile);
          status = th->writeln(EV_DLOG, errString);
          if(status != EVXA::OK) 
          {
            const char *errBuff = th->getStatusBuffer();
            fprintf(stderr, "ERROR  EV_DLOG %s doesn't exist: %s\n", inputfile, errBuff);
          }
          if (!RenegadeProgram) { TesterProfile(1, "Renegade ProgramLoad"); }    // Only log ProgramLoad once
          RenegadeProgram = TRUE;
        }
      }
  }  

//  Now, time to read the value of the user-supplied OperatorVariables that will tell
//  us the correct values for AdapterBoard, Flow, and BinMap
//
  char opvarString[100] = "TIAdapterBoard";
  if(TR_SymbolExists(opvarString)) {                   // Found OpVar to read
    EVO_Option *opvar_ptr = (EVO_Option *) TR_FindSymbol(opvarString, EV_TEST_OPTIONS);
    if (opvar_ptr != NULL) {
      Expr *MyExpr=opvar_ptr->GetContent();
      th->clearStatus();
      char errString[500];
      sprintf(errString, "Setting AdapterBoard value to %s based on value of TIAdapterBoard\n",MyExpr->GetValue(NATURAL_FORMAT));
      status = th->writeln(EV_DLOG, errString);
      BaseSymbol *lb = TR_FindSymbol(MyExpr->GetValue(NATURAL_FORMAT), EV_LOADBOARD);
      EV_CURTP->SetActiveLoadboard(lb);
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
    sprintf(errString, "ERROR TR_SymbolExists TIAdapterBoard = NULL\n");
    status = th->writeln(EV_DLOG, errString);
    if(status != EVXA::OK) {
      const char *errBuff = th->getStatusBuffer();
      fprintf(stderr, "EV_DLOG %s\n", errBuff);
    }
  }

  strcpy(opvarString, "TIBinMap");
  if(TR_SymbolExists(opvarString)) {                   // Found OpVar to read
    EVO_Option *opvar_ptr = (EVO_Option *) TR_FindSymbol(opvarString, EV_TEST_OPTIONS);
    if (opvar_ptr != NULL) {
      Expr *MyExpr=opvar_ptr->GetContent();
      th->clearStatus();
      char errString[500];
      sprintf(errString, "Setting BinMap value to %s based on value of TIBinMap\n",MyExpr->GetValue(NATURAL_FORMAT));
      status = th->writeln(EV_DLOG, errString);
      BaseSymbol *bm = TR_FindSymbol(MyExpr->GetValue(NATURAL_FORMAT), EV_BIN_MAP);
      EV_CURTP->SetActiveBinMap(bm);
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
    sprintf(errString, "ERROR TR_SymbolExists TIBinMap = NULL\n");
    status = th->writeln(EV_DLOG, errString);
    if(status != EVXA::OK) {
      const char *errBuff = th->getStatusBuffer();
      fprintf(stderr, "EV_DLOG %s\n", errBuff);
    }
  }

  
  strcpy(opvarString, "TIFlow");
  if(TR_SymbolExists(opvarString)) {                   // Found OpVar to read
    EVO_Option *opvar_ptr = (EVO_Option *) TR_FindSymbol(opvarString, EV_TEST_OPTIONS);
    if (opvar_ptr != NULL) {
      Expr *MyExpr=opvar_ptr->GetContent();
      th->clearStatus();
      char errString[500];
      sprintf(errString, "Setting Flow value to %s based on value of TIFlow\n",MyExpr->GetValue(NATURAL_FORMAT));
      status = th->writeln(EV_DLOG, errString);
      BaseSymbol *flow = TR_FindSymbol(MyExpr->GetValue(NATURAL_FORMAT), EV_NEW_FLOW);
      EV_CURTP->SetActiveNewFlow(flow);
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

  
  EV_CURTP->GlobalUpdate(); 
  return(( ev_multi_int32 )TRUE ); // default return.  Need to be replaced by programmer
} // ReadOperatorInputs::Execute */


boolean ReadOperatorInputs::MakeStringEntry(FILE* p1, TestheadConnection* th, char* datastr, int datasize, char* resultstr)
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
  return TRUE;
}

boolean ReadOperatorInputs::MakeOrdinalEntry(FILE* p1, TestheadConnection* th, char* datastr, int datasize, char* inputstr, char* resultstr)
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
  return TRUE;
  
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


  TestheadConnection *th = EV_CURTP->GetProgramControlPtr()->getTestheadConnection();


  char *testername = getenv("LTX_TESTER");
  int simulation;
  simulation = GetSimulationMode(testername);
  BuildFileNameString(profilefile, TesterProfileFile, testername, th->getHead(), simulation);
  BuildFileNameString(statusfile,  TesterStatusFile, testername, th->getHead(), simulation);
  BuildDateTimeString(time(0), datetime);
// Had to split the sprintf into two parts, don't know why. Always got a sigsegv if I did not
  sprintf(oeebuf, "%5d%-22.22s%-10.10s%-20.20s%-15.15s %-9.9s %-9.9s  %-30.30s%2.2c%12.12s %-5.5s %-20.20s %-20.20s", 
          profiletype, datetime, getenv("USER"), EV_CURTP->GetProgName(), "",
          "", "", profilecmt, 'E', "0",
          StdProgRev, "", "");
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




//------------------------------------------------------------------------------
void ReadOperatorInputs::StartUp( void )
{
} // ReadOperatorInputs::StartUp */

//------------------------------------------------------------------------------
boolean ReadOperatorInputs::ParamCheck( void )
{
   return(( boolean )TRUE );  // default return; need to be replaced by programmer
} // ReadOperatorInputs::ParamCheck */

//------------------------------------------------------------------------------
void ReadOperatorInputs::Reset( void )
{
} // ReadOperatorInputs::Reset */

//------------------------------------------------------------------------------
void ReadOperatorInputs::Release( void )
{
} // ReadOperatorInputs::Release */

//------------------------------------------------------------------------------
void ReadOperatorInputs::Help( void )
{
} // ReadOperatorInputs::Help */

//------------------------------------------------------------------------------
void ReadOperatorInputs::ProgramLoad( void )
{
} // ReadOperatorInputs::ProgramLoad */

//------------------------------------------------------------------------------
void ReadOperatorInputs::ProgramUnLoad( void )
{
  if (RenegadeProgram)
  {
    TesterProfile(3, "End Renegade Program");

  }
} // ReadOperatorInputs::ProgramUnLoad */

//------------------------------------------------------------------------------
void ReadOperatorInputs::ProcessStart( void )
{
} // ReadOperatorInputs::ProcessStart */

//------------------------------------------------------------------------------
void ReadOperatorInputs::ProcessEnd( void )
{
} // ReadOperatorInputs::ProcessEnd */

//------------------------------------------------------------------------------
void ReadOperatorInputs::ResetRecover( void )
{
} // ReadOperatorInputs::ResetRecover */

//------------------------------------------------------------------------------
const char* ReadOperatorInputs::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // ReadOperatorInputs::CompileDate */

