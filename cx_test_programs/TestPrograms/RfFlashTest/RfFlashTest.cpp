/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

// =========================================================================
// New/Empty test program file.
// 
// Use this file as the starting point for creating Device Test program.
// ========================================================================= 

#include "stdafx.h"
#include "TestExecApi.h"
#include "RfFlashTest.h"
#include "RfFlash.h"
#include "StepDll.h"

#include "VectorZFlash.h"
#include "VectorZFile.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

DWORD procId;			// needed to connect to the plotter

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

#define FLASH_CAL_FREQS 801

extern "C" TESTAPP_API void RunTest() 
{   // Main Test Program Start 
    // Start writing your test program here.
    if (GetModeVarBool("TestFlash"))
        TestDutFlash();
    VectorZData calData[FLASH_CAL_FREQS];
    VectorZData fCalData[FLASH_CAL_FREQS];
	CString comment;
    CString fileName = GetFilePath("RFMSP_12.txt");
    if (ReadVectorZFile(fileName, FLASH_CAL_FREQS, calData) == STISTATUS_OK)
    {
        if (GetModeVarBool("WriteFlash"))
            WriteVectorZFlash (0, FLASH_CAL_FREQS, calData);

		DLog(AUTONUM, "Number of Frequencies", GetVectorZFrequencies(0), 801, 801, U_INT);
        if (ReadVectorZFlash (0, FLASH_CAL_FREQS, fCalData) == STISTATUS_OK)
        {
            if (memcmp (calData, fCalData, sizeof (calData)))
            {
                comment = "No compare";
                SetFailed();
            }
        }
        else
        {
            comment = "No read back";
            SetFailed();
        }
    }
    else
    {
        comment = "No file";
        SetFailed();
    }

    DLog(AUTONUM, "Cal Data Loaded", comment);
}

extern "C" TESTAPP_API BOOL EndTest() 
{   // Executed when RunTest ends
	return TRUE;
}

extern "C" TESTAPP_API void UnLoadTest() 
{   // Executed when this Program is unloaded.
    delete tester;
}

