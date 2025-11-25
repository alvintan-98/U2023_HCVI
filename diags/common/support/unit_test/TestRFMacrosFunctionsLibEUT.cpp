//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// TestRFMacrosFunctionsLibEUT.cpp
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif

#include <UnisonDiag.h>
#include "UnisonDlog.h"
#include <unit_test/LtxUtso.h>
#include "RFMacrosFunctions.h"
#include "RFMacrosFunctions.cpp"
#include "DiagCommonSupport.cpp"
#include "rf_library.h"
#include "UnisonDriver.h"

//--------------------------------------
bool test;

TEST(DCVTraceMacros)
{
	//----------------------------------
	// open diag trace
	string TraceFileName = string(LOG_TRACE_DIR) + string(TRACE_FILE_NAME);
	OPEN_TRACE( TraceFileName );
	
	// test whether directory is created
	test = access(LOG_TRACE_DIR, R_OK | W_OK | X_OK) == -1 ? false : true;
	CHECK(test);
	
	// turn on driver diag trace
	DRIVER_TRACE_ON;
	
	// test DIAG_TRACE()
	DIAG_TRACE(TraceFileName);
	
	// test DIAG_TRACE()
	DIAG_TRACE("TraceFileName = /tmp/dcv_log/trace.txt");

	// test DIAG_TRACE_STREAM
	DIAG_TRACE_STREAM << "TraceFileName = " << TraceFileName << endl;
	
	// test DIAG_TRACE_FORMATTED()
	DIAG_TRACE_FORMATTED("TraceFileName = %s", TraceFileName.c_str());
	
	// test whether trace file is created
	std::ifstream infile1("/tmp/dcv_log/trace.txt");
	test = infile1.good();
	CHECK(test);
	
	// check output line
	if (!infile1.eof()) 
	{
		char buffer[256];
		infile1.getline(buffer, 256);
		test = strcmp(buffer, "DIAG_TRACE TestRFMacrosFunctionsLibEUT.cpp 39: TraceFileName = /tmp/dcv_log/trace.txt") == 0;
		CHECK(test);
	}
	
	// check output line
	if (!infile1.eof()) 
	{
	    char buffer[256];
		infile1.getline(buffer, 256);
		test = strcmp(buffer, "DIAG_TRACE TestRFMacrosFunctionsLibEUT.cpp 42: TraceFileName = /tmp/dcv_log/trace.txt") == 0;
		CHECK(test);
	}

	// check output line	
	if (!infile1.eof()) 
	{
		char buffer[256];
		infile1.getline(buffer, 256);
		test = strcmp(buffer, "DIAG_TRACE TestRFMacrosFunctionsLibEUT.cpp 45: TraceFileName = /tmp/dcv_log/trace.txt") == 0;
		CHECK(test);
	}

	// check output line	
	if (!infile1.eof()) 
	{
		char buffer[256];
		infile1.getline(buffer, 256);
		test = strcmp(buffer, "DIAG_TRACE TestRFMacrosFunctionsLibEUT.cpp 48: TraceFileName = /tmp/dcv_log/trace.txt") == 0;
		CHECK(test);
	}
		
	RFMacros::traceFileLineNum = TRACE_LOG_FILE_MAX_LINE_NUM;
	DIAG_TRACE_FORMATTED("TraceFileName = /tmp/dcv_log/trace1.txt");
	
	// test whether new trace file is created
	std::ifstream infile2("/tmp/dcv_log/trace1.txt");
	test = infile2.good();
	CHECK(test);

	// check output line	
	if (!infile2.eof()) 
	{
		char buffer[256];
		infile2.getline(buffer, 256);
		test = strcmp(buffer, "DIAG_TRACE TestRFMacrosFunctionsLibEUT.cpp 92: TraceFileName = /tmp/dcv_log/trace1.txt") == 0;
		CHECK(test); DIAG_TRACE(test);
	}	
	int selectport = 1; DIAG_TRACE(selectport);
	// turn off driver trace
	DRIVER_TRACE_OFF;
	DRIVER_TRACE_CONDITION_ON;
	
	// close trace
	CLOSE_TRACE;
	
	// test whether trace stream is closed
	test = diagTraceStream == NULL;
	CHECK(test);
}

TEST(DCVLogMacros)
{
	//----------------------------------
	// open data log
	string LogFileName = string(LOG_TRACE_DIR) + string(LOG_FILE_NAME);
	OPEN_LOG( LogFileName );
	
	// test whether directory is created
	test = access(LOG_TRACE_DIR, R_OK | W_OK | X_OK) == -1 ? false : true;
	CHECK(test);
	
	// create new pDatalogger
	DCV::UnisonDlog *pDatalogger = new DCV::UnisonDlog(); // used in the DATA_LOG macros below
	
	// test DATA_LOG_TEST_TITLE()
	DATA_LOG_TEST_TITLE("RAVENCalScalarSource");
	
	// test DATA_LOG()
	PinM gabPin("DCVLogMacros");
	test = DATA_LOG(12, gabPin, 2.0, 2.0, 1.0, 9.0, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT, "Testing DLog() (Passing)", 0, DCV::STDF_RATIO_LINEAR);
	CHECK(test);	
	test = DATA_LOG(12, gabPin, 2.0, 2.0, 1.0, 9.0, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT, "Testing DLog() (Passing)", 0);
	CHECK(test);
	test = DATA_LOG(12, gabPin, 2.0, 2.0, 1.0, 9.0, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT, "Testing DLog() (Passing)");
	CHECK(test);

	// test EXPAND_DATA_LOG()
	EXPANDED_DATA_LOG(1, "Serial");
	
	// test whether trace file is created
	std::ifstream infile1("/tmp/dcv_log/log.txt");
	test = infile1.good();
	CHECK(test);
	
	// check output line
	if (!infile1.eof()) 
	{
		char buffer[256];
		infile1.getline(buffer, 256);
		test = strcmp(buffer, "DATA_LOG TestRFMacrosFunctionsLibEUT.cpp     135       RAVENCalScalarSource") == 0;
		CHECK(test);
	}
	
	// check output line
	if (!infile1.eof()) 
	{
	    char buffer[512];
		infile1.getline(buffer, 512);
		test = strcmp(buffer, "DATA_LOG TestRFMacrosFunctionsLibEUT.cpp     135                test number                 pin               value            expected           low Limit            hi Limit     display Scaling           base Unit                                                                         comment       Digits number           stdfRatio") == 0;
		CHECK(test);
	}

	// check output line	
	if (!infile1.eof()) 
	{
	    char buffer[512];
		infile1.getline(buffer, 512);
		test = strcmp(buffer, "DATA_LOG TestRFMacrosFunctionsLibEUT.cpp     139                         12            UTL_VOID                   2                   2                   1                   9                   7                   2                                                        Testing DLog() (Passing)                   0                   0") == 0;
		CHECK(test);
	}

	// check output line	
	if (!infile1.eof()) 
	{
	    char buffer[512];
		infile1.getline(buffer, 512);
		test = strcmp(buffer, "DATA_LOG TestRFMacrosFunctionsLibEUT.cpp     141                         12            UTL_VOID                   2                   2                   1                   9                   7                   2                                                        Testing DLog() (Passing)                   0") == 0;
		CHECK(test);
	}
	
	// check output line	
	if (!infile1.eof()) 
	{
	    char buffer[512];
		infile1.getline(buffer, 512);
		test = strcmp(buffer, "DATA_LOG TestRFMacrosFunctionsLibEUT.cpp     143                         12            UTL_VOID                   2                   2                   1                   9                   7                   2                                                        Testing DLog() (Passing)") == 0;
		CHECK(test);
	}

	// check output line	
	if (!infile1.eof()) 
	{
	    char buffer[512];
		infile1.getline(buffer, 512);
		test = strcmp(buffer, "DATA_LOG TestRFMacrosFunctionsLibEUT.cpp     147: Serial") == 0;
		CHECK(test);
	}
	
	RFMacros::logFileLineNum = TRACE_LOG_FILE_MAX_LINE_NUM;
	EXPANDED_DATA_LOG(1, "Test id = %d", 1);
	
	// test whether new trace file is created
	std::ifstream infile2("/tmp/dcv_log/log1.txt");
	test = infile2.good();
	CHECK(test);
	
	// check output line	
	if (!infile2.eof()) 
	{
		char buffer[256];
		infile2.getline(buffer, 256);
		test = strcmp(buffer, "DATA_LOG TestRFMacrosFunctionsLibEUT.cpp     209: Test id = 1") == 0;
		CHECK(test);
	}	

	// close log
	CLOSE_LOG;
	
	// test whether log stream is closed
	test = diagLogStream == NULL;
	CHECK(test);

	delete( pDatalogger ); // Clean up the pointerFree up the memory allocated.
}
