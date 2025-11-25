//-----------------------------------------------------------------------------
//
//  Workfile:       dsur.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        23/4/2007 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    DSUR - Data Set Upload Request.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           23/4/2007
//  Author:         Astghik Barseghyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------



#include "dsur.h"
#include "EquipDB.h"
#include "tdsutils.h"

#include <fstream>
#include <sstream>

const char SCRIPT_VERSION[] = "1.0.0";
const char SCRIPT_DESC_BRIEF[] = "DSUR";
const char SCRIPT_DESC_FULL[] = "Data Set Upload Request";

using namespace cgem;
using namespace amcl::mt;

const char szGemConfPath[]   = "GEMTEST_CONF_PATH";
const char szDSUploadDir[]   = "DSUpload";

bool dsur(HDrv* pDrv, const TestCfgItem* pTestCfg, 
           Logger* pLog, const char* pszDSName,
		   char* tchUploadFilePath,
		   MultiCustomProc& custProc, MultiLockParam& lockParam)
{
    bool bRet = false;
    try
	{
		pLog->add(DiagL06,SCRIPT_DESC_BRIEF, "Scenario script %s started", 
			SCRIPT_DESC_BRIEF);

		CDataItem diSendData;			
		//Reset data set send
		sendS13F9(pDrv, pTestCfg, pLog, diSendData, SCRIPT_DESC_BRIEF);
		
		//Create Data set file with the specified name in the DSUpload folder
		TCHAR tchBuf[512]; //contains gem configuration path
		DWORD dwRet = GetEnvironmentVariable(szGemConfPath, tchBuf, 512);
		if(dwRet == 0)
		{
			pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed. %s %s %s", 
				SCRIPT_DESC_BRIEF, "Configuration path variable", szGemConfPath,
				"does not exist in the environment variables list");
			return false;
		}
	
		strcpy(tchUploadFilePath, tchBuf);
		strcat(tchUploadFilePath, "\\");
		strcat(tchUploadFilePath, szDSUploadDir);
		strcat(tchUploadFilePath, "\\");
		strcat(tchUploadFilePath, pszDSName);

		File file(tchUploadFilePath, "wb");

		SECS_U4 uiHandle = 1;
		SECS_U4 uiChkPnt = 0;

		
		createS13F3(uiHandle, pszDSName, uiChkPnt,  diSendData);
		if(sendS13F3(pDrv, pTestCfg, pLog, diSendData, SCRIPT_DESC_BRIEF))
		{
			SECS_U2 uiDSBufSize = (SECS_U2)pTestCfg->getDSBufferSize();
			SECS_B* pFileBuf = new SECS_B[uiDSBufSize];
			SECS_U2 uiBufSize = 0;
			
			CDataItem diS13F5;
			createS13F5(uiHandle, uiDSBufSize, diS13F5);			
			for(;;)
			{
				SECS_B ACKC13 = -1;
				sendS13F5(pDrv, pTestCfg, pLog, diS13F5, SCRIPT_DESC_BRIEF, 
					uiDSBufSize, pFileBuf, uiBufSize, ACKC13);
				if(ACKC13 == 0)
				{
					file.write(pFileBuf, sizeof(SECS_B), uiBufSize);
				}
				else if(ACKC13 == 8)
				{
					createS13F7(uiHandle, diSendData);
					sendS13F7(pDrv, pTestCfg, pLog, diSendData, SCRIPT_DESC_BRIEF);	
					delete []pFileBuf;
					
					pLog->add(DiagL06, SCRIPT_DESC_BRIEF, "Scenario script %s passed", 
						SCRIPT_DESC_BRIEF);	
					return true;	
				}
				else
				{
					break;
				}
			}			
			delete []pFileBuf;
		}

	
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed", 
			SCRIPT_DESC_BRIEF);	
			
	}
	catch (CGEMErr& FErr) 
	{
		pLog->add(PrgError, SCRIPT_DESC_BRIEF, "Scenario script %s error: %s", 
			SCRIPT_DESC_BRIEF, FErr.what());
	}
	catch (SECSError::SECS_error& SErr) 
	{
		pLog->add(PrgError, SCRIPT_DESC_BRIEF, "Scenario script %s error: %s", 
			SCRIPT_DESC_BRIEF, SErr.ExDescription());
	}
	catch (...) 
	{
		pLog->add(OtherError, SCRIPT_DESC_BRIEF, 
			"Scenario script %s unknown error",
			SCRIPT_DESC_BRIEF);
	}

    return bRet;   
}


