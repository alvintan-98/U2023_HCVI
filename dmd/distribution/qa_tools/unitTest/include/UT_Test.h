//****************************************************************************
//
//   Revision Information:
//
//   $Revision: 19 $
//   $Date: 2/25/03 3:29p $
//   $Author: Dhoskin $
//
//****************************************************************************
//
//   $Workfile: CTestExecutive.cpp $
//
//-----------------------------------------------------------------------------
//
//   Copyright(c) Credence Systems Inc., 2003
//
//   Version:        1.0
//
//   Date:           3/18/03
//
//   Author:         don hoskin
//
//   Description: unit test class
//
//----------------------------------------------------------------------------
#ifndef _H_TT_TEST
#define _H_TT_TEST

#include "TF_Test.h"
#include "DS_Data.h"

//
// I've decided to implement all of the time measuring functions below
// so that we have a suite to use instead of reinvestigating each one again
// as they are required.
//
// The ANSI functions are based on the ANSI standard section 7.12, the clock 
// ticks per second are given by CLOCKS_PER_SECOND.
//
// The Unix timing are based on struct tms, which contains User CPU time, system
// CPU time, both with and without terminated children. All are in clock 
// ticks, and the number of ticks per second are returned by 
// sysconf( _SC_CLK_TCK ).  Time measured with terminated children are 
// only for child processes that the measured process is WAITing for.
//
// The system call system() uses fork(), exec(), and wait_pid(), so
// UNIX_USER_CHILD and UNIX_SYS_CHILD are appropriate for use with it.
//
// Preferred for single processes is ANSI_CLOCK_TICKS and UNIX_USER.
//
// Preferred for system() calls is UNIX_USER_CHILD
//
// ANSI_CALENDER_TIME is pretty much useless, since it has granularity
// of seconds only.
// 
//##ModelId=3EBBD40902F8
enum UT_TIME_TYPE
{
	ANSI_CLOCK_TICKS,
	ANSI_CALENDER_TIME,
	UNIX_USER,
	UNIX_SYS,
	UNIX_USER_CHILD,
	UNIX_SYS_CHILD
};

const int MAX_FILE_LENGTH = 10000;
const int MAX_PATH_EXE_NAME = 1000;

#ifdef RHEL3
#define DEBUG_BIN 		"$DMD/bin_rhel3_debug"
#define RELEASE_BIN 		"$DMD/bin_rhel3_release"
#endif

#ifdef RHEL4
#define DEBUG_BIN 		"$DMD/bin_rhel4_debug"
#define RELEASE_BIN 		"$DMD/bin_rhel4_release"
#endif

#define SWTEST_DIR		"$DMD/../distribution/SWTest"
#define CORE_FT_DIR		"$DMD/../distribution/SWTest/FuncTest"
#define DPIN_DIR		"$DMD/../distribution/SWTest/Regression/DpinTest/prog"
#define UT_BIN			"$DMD/../distribution/qa_tools/unitTest/bin"

#define IT_TOOL_PATH		"$DMD/../distribution/qa_tools/interfaceTesting/scripts"
#define IT_TOOL_NAME		"interface_test.csh"

#define ITT_PROG_DEBUG_BIN 	"$DMD/../distribution/qa_tools/interfaceTestTool/program/bin"
#define ITT_PROG_RELEASE_BIN 	"$DMD/../distribution/qa_tools/interfaceTestTool/program/bin"
#define ITT_EXE_DEBUG_BIN 	"$DMD/../distribution/qa_tools/interfaceTestTool/execution/bin"
#define ITT_EXE_RELEASE_BIN 	"$DMD/../distribution/qa_tools/interfaceTestTool/execution/bin"

#define FD_PATH			"/usr/local/home/field/DIAGS"
#define DIAGS_SRC		"$DMD/src/diags"

//##ModelId=3EA9AFB5034E
class UT_Test : public TF_Test
{
public:
    //##ModelId=3EA9AFB7034B
    UT_Test();
    //##ModelId=3EA9AFB7034C
    ~UT_Test();

    // UTILITIES
    //##ModelId=3EA9AFB7034D
    static bool executeTest( const char *pathName );
    //##ModelId=3EBBD40A00B4
    static bool interpretSystemReturn( int result, const char *pathName );
    //##ModelId=3F3D5CFA0336
    static int 	extractResults( int result, const char *pathName );
	
    // UNIT TESTS
    //##ModelId=40B25B1D0304
    static bool UT_generic( DS_Data *data, const char *path, const char *test );
    static bool GUI_generic( DS_Data *data, const char *path, const char *test );
    //##ModelId=418AB6C00346
    static bool FT_core( DS_Data *data, const char *basePath, const char *relPath, const char *test );
    //##ModelId=3EADAAFA01B7
    static bool UT_JFParser_debug( DS_Data *data );
    //##ModelId=3EADAAFA0205
    static bool UT_JFParser_release( DS_Data *data );
    //##ModelId=3EFB69EF0161
    static bool UT_benchmark( DS_Data *data );
    //##ModelId=3EFB69EF0233
    static bool UT_datalogDL_debug( DS_Data *data );
    //##ModelId=3EFB69EF02C0
    static bool UT_datalogDL_release( DS_Data *data );
    //##ModelId=3EFB69F00267
    static bool UT_PatFileLoad_debug( DS_Data *data );
    //##ModelId=3EFB69F002FD
    static bool UT_PatFileLoad_release( DS_Data *data );
    //##ModelId=3EFB69F00393
    static bool UT_SeqFileLoad_debug( DS_Data *data );
    //##ModelId=3EFB69F10042
    static bool UT_SeqFileLoad_release( DS_Data *data );
    //##ModelId=3EFB69F100EC
    static bool UT_SysResSigFilesLoad_debug( DS_Data *data );
    //##ModelId=3EFB69F1018C
    static bool UT_SysResSigFilesLoad_release( DS_Data *data );
    //##ModelId=3F3D5CFC002C
    static bool UT_SigMapGeneration_debug( DS_Data *data );
    //##ModelId=3F3D5CFC00F4
    static bool UT_SigMapGeneration_release( DS_Data *data );
    //##ModelId=3F3D5CFC01D0
    static bool UT_Linker_debug( DS_Data *data );
    //##ModelId=3F3D5CFC02A2
    static bool UT_Linker_release( DS_Data *data );

    // INTERFACE TESTS
    //##ModelId=40B25B200290
    static bool IT_generic( DS_Data *data, 
			    const char *tool_path, 
			    const char *tool_name, 
			    const char *script_path, 
			    const char *script_name, 
			    const char *tool_log_path, 
			    const char *tool_log_name,
		   	    const char *tp_log_name,
		   	    bool tp_log_all );
    //##ModelId=3F6F751D009A
    static bool IT_basic_debug( DS_Data *data );
    //##ModelId=3F6F751D0221
    static bool IT_basic_release( DS_Data *data );
    //##ModelId=3FA967EB027E
    static bool IT_bD_debug( DS_Data *data );
    //##ModelId=3FA967EC006C
    static bool IT_bD_release( DS_Data *data );
    
    // BENCHMARK TESTS
    //##ModelId=3F9EFA0103D3
    static bool SM_dsc_omni_debug( DS_Data *data );
    //##ModelId=3F9EFA0201D5
    static bool SM_dsc_omni_release( DS_Data *data );
    //##ModelId=3F9EFA0203C0
    static bool SM_linker_debug( DS_Data *data );
    //##ModelId=3F9EFA0301D7
    static bool SM_linker_release( DS_Data *data );
    //##ModelId=418AB6C2000A
    static bool SM_dsc_big_debug( DS_Data *data );
    //##ModelId=418AB6C2010E
    static bool SM_dsc_big_release( DS_Data *data );
    //##ModelId=418AB6C20213
    static bool SM_dsc_reallyBig_debug( DS_Data *data );
    //##ModelId=418AB6C20317
    static bool SM_dsc_reallyBig_release( DS_Data *data );
    static bool SM_linker_reallyBig_debug( DS_Data *data );
    static bool SM_linker_reallyBig_release( DS_Data *data );

    //
    // field diags
    // 
    //##ModelId=40C09DEE0227
    static bool FD_field_diags( DS_Data *data, const char *path, const char *diag, const char *log );

    //
    // interface Test Tool tests
    //
    //##ModelId=40744CDB0360
    static bool UT_ExecutionTable_debug( DS_Data *data );
    //##ModelId=40744CDC02C1
    static bool UT_ExecutionTable_release( DS_Data *data );
    //##ModelId=40744CDD016E
    static bool UT_Log_debug( DS_Data *data );
    //##ModelId=40744CDE0007
    static bool UT_Log_release( DS_Data *data );
    //##ModelId=40744CDE0292
    static bool UT_ProfileReader_debug( DS_Data *data );
    //##ModelId=40744CDF0135
    static bool UT_ProfileReader_release( DS_Data *data );
    //##ModelId=40744CDF03CA
    static bool UT_Program_debug( DS_Data *data );
    //##ModelId=40744CE00277
    static bool UT_Program_release( DS_Data *data );
    //##ModelId=40744CE10124
    static bool UT_StateTable_debug( DS_Data *data );
    //##ModelId=40744CE103C2
    static bool UT_StateTable_release( DS_Data *data );
    //##ModelId=40B25B27002D
    static bool UT_Execution_debug( DS_Data *data );
    //##ModelId=40B25B27036C
    static bool UT_Execution_release( DS_Data *data );
    //##ModelId=40758440022E
    static bool FT_Program_debug( DS_Data *data );
    //##ModelId=407584420082
    static bool FT_Program_release( DS_Data *data );
    //##ModelId=40B25B28038C
    static bool FT_No_Seg_debug( DS_Data *data );
    //##ModelId=40B25B2902ED
    static bool FT_No_Seg_release( DS_Data *data );

private:
};


#endif
