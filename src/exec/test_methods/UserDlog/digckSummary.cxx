//******************************************************************************
//
//  Module : digckSummary.cxx
//  Purpose: Source file for digckSummary
//
//******************************************************************************

// IMPORT LIBRARIES ************************************************************

#include "digckSummary.hxx"
#include "digckSummary.mid"

#include <etic/EVe_TestPinType.hxx>
#include <etic/EVe_PinTypeMix.hxx>
#include <evIterator.hxx>
#include <ev_datalog.hxx>
#include <tester_struct.h>
#include <HWT_Primitives.hxx>

#include <diagCriteria.hxx>
#include <diagSummary.hxx>

// Local variables
enum ev_Digck_TestType { digck_ParamV, digck_ParamI, digck_ParamHz, digck_Num, digck_Per_shmoo };
static char prevTestName[1024];
static char prevColName[1024];
static char datastr[1024];
static char subDatastr[1024];

// Local functions
static void displayAndUpdateName(EV_DlogHeaderBase& dlog, DiagCriteria *pLogger)
{
   // if current testname is different from prev name, print the current test name
   if (dlog.GetTestObject())
      if (strcmp(prevTestName, dlog.GetTestObject())) {
	 strcpy(datastr, EV_NS(dlog.GetTestObject()));
	 pLogger->displayTestTitle(datastr);
	 strcpy(prevTestName, EV_NS(dlog.GetTestObject()));
      }
   // if current colname is different from prev, print the current column name
   if (dlog.GetTestColTitle())
      if (strcmp( prevColName, dlog.GetTestColTitle())) {
	 strcpy(subDatastr, EV_NS(dlog.GetTestColTitle()));
	 pLogger->displaySubTitle(subDatastr);
	 strcpy(prevColName, EV_NS(dlog.GetTestColTitle()));
      }
}

static void SetupFuncTest(EV_DlogFuncBase& fLog)
{
    DiagCriteriaInt Logger;
    
    // update test name and column name
    displayAndUpdateName(fLog, &Logger);

    int pin = 0; evTestCh ch = 0; int index = 0;
    int site = fLog.GetDLogSiteNum();
    ev_SiteInfo site_info(site);

    //    Logger.setLower( PASS );
    evPinIterator pinLoop(fLog.GetPinDef());
    if ((fLog.GetFailType() == PATTERN_EXECUTION_PASS) || (fLog.GetFailType() == PATTERN_IN_CONTINUOUS_MODE)) {
	while ((pin = pinLoop.Next()) >= 0) {
	    evSinglePinIterator SLoop(pin,TRUE,&site_info);
	    while((ch = SLoop.Next()) != TR_NULL_PIN) {
		int tc = ch.Get();
		Logger.pass(tc);
	    }
	}
    }
    else {
	int idx = 0;
	while ((pin = pinLoop.Next()) >= 0) {
	    evSinglePinIterator SLoop(pin,TRUE,&site_info);
	    while((ch = SLoop.Next()) != TR_NULL_PIN) {
		int tc = ch.Get();
		// SPACE is no-data at VX500. SPACE is filered out
		char testValue;
		while( (testValue = fLog.GetDataA()[idx++]) == ' ');
		if (evH_get_response_log_status(testValue))
		    Logger.pass(tc);
		// testValue is "PASSING CHARACTER" or SPACE is passing in multisegment
		//		if ((testValue == ' ') || evH_get_response_log_status(testValue))
		//		    Logger.above(tc, datastr, PASS);
		else {
		    int fc = fLog.GetCount();   // print fail count
		    Logger.fail(tc, datastr, fc);
		}
	    }
	}
    }
}

static void SetupParamTest(EV_DlogParamBase& pLog, ev_Digck_TestType digckTestType)
{
    DiagCriteriaFlt Logger;
    Logger.set(EngNotFormat);   // display as engineering format
    Logger.setPrecision(3);     // set digit below point to 3
    
    // update test name and column name
    displayAndUpdateName(pLog, &Logger);

    // setup the test unit
    switch (digckTestType) 
	{
	case digck_ParamV:
	    Logger.setUnit('V');   // setup voltage unit
	    break;
	case digck_ParamI:
	    Logger.setUnit('A');   // setup current unit
	    break;
	case digck_ParamHz:
	    Logger.setUnit('H');
	    break;
	case digck_Per_shmoo:
	    Logger.setUnit('s');
	    break;
	default:
	    Logger.setUnit(' ');   // setup no unit
	    break;
	}
    
    int pin = 0; evTestCh ch = 0; int index = 0;
    int site = pLog.GetDLogSiteNum();
    ev_SiteInfo site_info(site);

    evPinIterator pinLoop(pLog.GetPinDef());
    double lowLimit  = pLog.GetMin();
    double highLimit = pLog.GetMax();

    if ((highLimit == TR_NO_FLOAT) && (lowLimit != TR_NO_FLOAT))   // high limit = no exist, low limit = exist
	Logger.setLower( lowLimit );
    else if ((highLimit != TR_NO_FLOAT) && (lowLimit == TR_NO_FLOAT))   // low limit = no exist, high limit = exist
	Logger.setUpper( highLimit );
    else if ((lowLimit != TR_NO_FLOAT) && (highLimit != TR_NO_FLOAT)) {  // high limit = exist, low limit = exist
	Logger.setUpper( highLimit );
	Logger.setLower( lowLimit );
    }

    if (pLog.GetPinDef() != (int32)EV_Pgid::NIL) {   // pins to test exist
	while ((pin = pinLoop.Next()) >= 0) {
	    evSinglePinIterator SLoop(pin,TRUE,&site_info);
	    while((ch = SLoop.Next()) != TR_NULL_PIN) {
		int tc = ch.Get(); double testValue = 0.0;
		// in case of pmu/ppmu test, use each pins value
		if ((digckTestType == digck_ParamV) || (digckTestType == digck_ParamI) || (digckTestType == digck_ParamHz) || (digckTestType == digck_Per_shmoo))
		    testValue = pLog.GetValue(index++);
		else if ( digckTestType == digck_Num )   // in case of test_integer, test_float, use the first value only
		    testValue = pLog.GetValue(0);

		// make decision
		if (digckTestType == digck_Per_shmoo) {
		    if (testValue == TR_NO_FLOAT)   // TR_NO_FLOAT means no_trip on this pin(PASS)
			continue;
		    else
			Logger.fail(tc, testValue);
		}
		else {
		    if ((highLimit == TR_NO_FLOAT) && (lowLimit != TR_NO_FLOAT))   // high limit = no exist, low limit = exist
			Logger.above(tc, datastr, testValue);
		    else if ((highLimit != TR_NO_FLOAT) && (lowLimit == TR_NO_FLOAT))   // low limit = no exist, high limit = exist
			Logger.below(tc, datastr, testValue);
		    else if ((lowLimit != TR_NO_FLOAT) && (highLimit != TR_NO_FLOAT))   // high limit = exist, low limit = exist
			Logger.between(tc, datastr, testValue);
		    else    // both limit = no exist
			continue;
		}
	    }
	}
    }
    else if (digckTestType == digck_Num) {
	double testValue = pLog.GetValue(0);
	if ((highLimit == TR_NO_FLOAT) && (lowLimit != TR_NO_FLOAT))   // high limit = no exist, low limit = exist
	    Logger.above(testValue);
	else if ((highLimit != TR_NO_FLOAT) && (lowLimit == TR_NO_FLOAT))   // low limit = no exist, high limit = exist
	    Logger.below(testValue);
	else if ((lowLimit != TR_NO_FLOAT) && (highLimit != TR_NO_FLOAT))   // high limit = exist, low limit = exist
	    Logger.between(testValue);
    }
}

// Kill all the singletons.
static void kills() {
    DiagFailFilter::kill(); 
    DiagMaxLineFilter::kill();
    DiagPassFilter::kill();
    DiagSummaryReport::kill();
    DiagViewPort::kill();
}

//------------------------------------------------------------------------------
void digckSummary::
Setup(EV_SetupDlog&, FILE*, boolean, void*)
{
}

//------------------------------------------------------------------------------
void digckSummary::
ProgramLoad( void )
{
}

//------------------------------------------------------------------------------
void digckSummary::
ProgramUnLoad( void )
{
}

//------------------------------------------------------------------------------
void digckSummary::
ProcessStart( void )
{
}

//------------------------------------------------------------------------------
void digckSummary::
ProcessEnd( void )
{
}

//------------------------------------------------------------------------------
void digckSummary::
ResetRecover( void )
{
}

//------------------------------------------------------------------------------
void digckSummary::
GenericEvent(EV_DlogType dltype, EV_DlogBase &dlog, FILE *, boolean)
{

      
    switch(dltype) {
        case EV_DLStartTest:                             /* EV_TestDlog class */
    	    if  (TR_FindSymbol("EnableDigckLog", EV_TEST_OPTIONS)) {
	        // initialize prev name array for display
	        sprintf( prevTestName, "" );
	        sprintf( prevColName, "");

	        DiagSummaryReport::create()->displayStart();
	        kills();
	    }
	    else
	        tr_error_handler(XSEVERE, STD_CAL, ERR_TR, "DIGCK_DATALOG_ERROR", 0, __FILE__,__LINE__);
	    break;
        case EV_DLEndTest:                               /* EV_EndOfTestDlog class */
    	    DiagSummaryReport::create()->displaySummary(TRUE);
	    break;
        case EV_DLTestPatterns:                          /* EV_PatsDlog class */
    	    {
		EV_PatsDlog *ptr = (EV_PatsDlog *)dlog;
		if (ptr != NULL)
		    SetupFuncTest(*ptr);
	    }
	    break;
        case EV_DLTestFloat:                             /* EV_FloatDlog class */
    	    {
		EV_FloatDlog *ptr = (EV_FloatDlog *)dlog;
		if (ptr != NULL)
		   if (ptr -> GetLogMsg() != NULL) {
		      // reject the STDF datalog packets coming from the datalogger
		      if (!strncmp(ptr -> GetLogMsg(), "DCV_Dlog", 8)) return; 

		      if (strcmp(ptr -> GetLogMsg(), "Per_shmoo") == 0)
			 SetupParamTest(*ptr, digck_Per_shmoo);
		      else
			 SetupParamTest(*ptr, digck_Num);
		   }
	    }
	    break;
        case EV_DLTestInt:                               /* EV_IntDlog class */
    	    {

		EV_IntDlog *ptr = (EV_IntDlog *)dlog;
		if (ptr != NULL)
		{
		   // reject the STDF datalog packets coming from the datalogger
		   if (!strncmp(ptr -> GetLogMsg(), "DCV_Dlog", 8)) return; 

    		    SetupParamTest(*ptr, digck_Num);
		}
	    }
	    break;
        case EV_DLTestVoltagePMU:                        /* EV_VoltagePMUDlog class */
    	    {
		EV_VoltagePMUDlog *ptr = (EV_VoltagePMUDlog *)dlog;
		if (ptr != NULL)
		    SetupParamTest( *ptr, digck_ParamV );
	    }
	    break;
        case EV_DLTestVoltageADC:                        /* EV_VoltageAdcDlog class */
    	    {
		EV_VoltageAdcDlog *ptr = (EV_VoltageAdcDlog *)dlog;
		if (ptr != NULL)
		    SetupParamTest( *ptr, digck_ParamV );
	    }
	    break;
        case EV_DLTestCurrentPMU:                        /* EV_CurrentPMUDlog class */
    	    {
		EV_CurrentPMUDlog *ptr = (EV_CurrentPMUDlog *)dlog;
		if (ptr != NULL)
		    SetupParamTest( *ptr, digck_ParamI );
	    }
	    break;
        case EV_DLTestFrequency:                         /* EV_FrequencyDlog class */
    	    {
		EV_FrequencyDlog *ptr = (EV_FrequencyDlog *)dlog;
		if (ptr != NULL)
		    SetupParamTest( *ptr, digck_ParamHz );
	    }
	    break;
        case EV_DLText:                                  /* EV_TextDlog class */
        case EV_DLCharacterize:                          /* EV_CharacterizeDlog class */
        case EV_DLTestCurrentPS:                         /* EV_CurrentPSDlog class */
        case EV_DLTestCurrentPSPattern:                  /* EV_CurPSPatDlog class */
        case EV_DLTestPins:                              /* EV_PinsDlog class */
        case EV_DLTestPinsSeq:                           /* EV_PSeqDlog class */
        case EV_DLTestPinType:                           /* EV_PinsTypeDlog class */
        case EV_DLTestCapacitance:                       /* EV_CapacitanceDlog class */
        case EV_DLTestLinearity:                         /* EV_LinearityDlog class */
        case EV_DLTestRedundancy:                        /* EV_RedundancyDlog class */
        case EV_DLSetup:                                 /* EV_SetupDlog class */
        case EV_DLExecStart:                             /* EV_ExecStartDlog class */
        case EV_DLExecEnd:                               /* EV_ExecEndDlog class */
        case EV_DLReset:                                 /* EV_ResetDlog class */
        case EV_DLSummary:                               /* EV_SummaryDlog class */
        case EV_DLWafer:                                 /* EV_WaferDlog class */
        case EV_DLRelease:                               /* EV_ReleaseDlog class */
        default:                                /* catch any future events */
	    break;
    }
}


//------------------------------------------------------------------------------
const char* digckSummary::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // digckSummary::CompileDate */
