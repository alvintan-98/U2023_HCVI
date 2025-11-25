/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

// =========================================================================
// New/Empty test program file.
// 
// Use this file as the starting point for creating Device Test program.
// ========================================================================= 

#include "StdAfx.h"
#include "TestExecApi.h"
#include "RfFlash.h"
#include "StepDll.h"
#include "VectorZFlash.h"
#include "VectorZFile.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#define FLASH_CAL_FREQS 801
DWORD procId;			// needed to connect to the plotter

#ifdef WIN32
extern "C" TESTAPP_API void InitializeSystem(StiDeviceTestObject* testExecutive)
{   // Executed once when this Program is loaded.
    testExec = testExecutive;   // Do not remove this line.
	procId = GetCurrentProcessId();		// needed to connect to the plotter
    tester = new StiTesterApi(*testExec, *sba); // API
}

static DLogPageTest (const void* page1, const void* page2, const char* name, int chip, int page)
{
    if (memcmp(page1, page2, PAGESIZE))
        SetFailed();
    CString comment;
    comment.Format("chip = %d, page = %d", chip, page);
    DLog(AUTONUM, name, comment);
}

static TestDutFlash()
{
    int k;
    double flashData[16];
    double readFlashData[16];
//    short  flashData[64];
//    short  readFlashData[64];
//    int    flashData[32];
//    int    readFlashData[32];
//    char   flashData[128];
//    char   readFlashData[128];
    for (int i = 0 ; i < 4 ; i++)
//        for (int j = 0 ; j < 1024 ; j++)
        for (int j = 0 ; j < 924 ; j++)
        {
//            for (k = 0 ; k < 128; k++)
//                flashData[k] = i * (1024 * 128) + j * 128 + k;
//            for (k = 0 ; k < 16; k++)
//                flashData[k] = i * (1024 * 64) + j * 64 + k;
//            for (k = 0 ; k < 16; k++)
//                flashData[k] = i * (1024 * 32) + j * 32 + k;
            for (k = 0 ; k < 16; k++)
                flashData[k] = i * (1024 * 16) + j * 16 + k;

            if (GetModeVarBool("WriteFlash"))
                WriteDutFlashPage(i, j, (unsigned char*) flashData);
            ReadDutFlashPage (i, j, (unsigned char*) readFlashData);
            DLogPageTest(flashData, readFlashData, "Double Flash Page", i , j);
        }

}

extern "C" TESTAPP_API void RunTest() 
{   // Main Test Program Start 
    // Start writing your test program here.
	CString filename = GetFilePath("RfFlashData.txt");
	VectorZData Data[FLASH_CAL_FREQS];

	if ( ReadVectorZFlash(0, FLASH_CAL_FREQS, Data) == STISTATUS_OK ) {

		DLog(AUTONUM, "Read from flash successful" );
		
		if ( WriteVectorZFile(filename, FLASH_CAL_FREQS, Data) == STISTATUS_OK )
			DLog(AUTONUM, "Data saved to file: ", filename );
		else
			DLog(AUTONUM, "Failed writing to file: ", filename );
	} else
		DLog(AUTONUM, "Read from flash failed" );
}

extern "C" TESTAPP_API BOOL EndTest() 
{   // Executed when RunTest ends
	return TRUE;
}

extern "C" TESTAPP_API void UnLoadTest() 
{   // Executed when this Program is unloaded.
    delete tester;
}
#endif


#ifndef WIN32
#include "TraceMessage.h"

void TraceMessage (const char * message, TRACE_MESSAGE_TYPE type = MESSAGE_TYPE_DEBUG, const char * objectId = "Test Program")
{
	StiTraceForEnvision ( message, STITRACE_DRIVER_CHECKER, STITRACE_STATUS_DEBUG );
}

void FlashToFile( unsigned int NumChips )
{
	char *filename = "/tmp/flash";

	for ( unsigned int chip = 0;  chip < NumChips;  chip++ )
	{
		unsigned int numFreqs = GetVectorZFrequencies( chip );
		VectorZData *Data = new VectorZData[numFreqs];

		if ( !ReadVectorZFlash(chip, numFreqs, Data) == STISTATUS_OK )
		{
			char msg[128];
			sprintf( msg, "Read from flash chip %d failed", chip+1 );
			DLog(AUTONUM, msg );

		} else {

			char fname[128];
			sprintf( fname, "%s%d.txt", filename, chip+1 );

			if ( WriteVectorZFile(fname, numFreqs, Data) == STISTATUS_OK )
				DLog(AUTONUM, "Data saved to file: ", fname );
			else
				DLog(AUTONUM, "Failed writing to file: ", fname );
		}
		delete[] Data;
	}
}

DRIVER_API BOOL ThruFlashToFile( int slot, VERIFY_TYPE type, unsigned long * abort_flag )
{
	FlashToFile( 4 );
}

DRIVER_API BOOL OpenFlashToFile( int slot, VERIFY_TYPE type, unsigned long * abort_flag )
{
	FlashToFile( 2 );
}
#endif
