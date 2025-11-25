//-----------------------------------------------------------------------------
//
//  Workfile:       ctrc.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        19/1/2007 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    TDS-Transfer Data Set.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           19/1/2007
//  Author:         Astghik Barseghyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#include "utils.h"
#include "cgem.h"
#include "eidsdr.h"
#include "hidsdr.h"
#include "eidsur.h"
#include "hidsur.h"
#include "tdsumwwc.h"
#include "tdsumwle.h"


const char SCRIPT_VERSION[] = "1.0.0";
const char SCRIPT_DESC_BRIEF[] = "i_tds";
const char SCRIPT_DESC_FULL[] = "Transfer data set";

using namespace cgem;

const char* fahGetScriptVersion()
{
    return SCRIPT_VERSION;
}

const char* fahGetScriptDescBrief()
{
    return SCRIPT_DESC_BRIEF;
}

const char* fahGetScriptDescFull()
{
    return SCRIPT_DESC_FULL;
}

void guiMsgeBox0()
{
	std::string sMsgBoxText;
	sMsgBoxText = "Online/Communicating.\n";

	MessageBox( NULL,sMsgBoxText.c_str(), "Set Equipment" ,MB_OK);

}
void guiMsgBox1(const char* szPPName,  unsigned long ulTimeout)
{
	char szMsgboxText[1024] = {0};
	sprintf(szMsgboxText, "%s%s\n%s%s%d)\n",
	"At equipment download a valid data set ", 
		szPPName,
		"Click OK BEFORE proceeding.\n",
		"(Timeout = ",
		ulTimeout
		);

	MessageBox( NULL,szMsgboxText, "Operate Equipment" ,MB_OK);
}
void guiMsgBox2(const char* szPPName)
{
	char szMsgboxText[1024] = {0};
	sprintf(szMsgboxText, "%s%s\n%s",
		"At equipment delete a valid data set ", 
		szPPName,
		"Click OK AFTER proceeding.\n");

	MessageBox( NULL,szMsgboxText, "Operate Equipment" ,MB_OK);
}


void guiMsgBox3(unsigned long ulTimeout)
{
	char szMsgboxText[1024] = {0};
	sprintf(szMsgboxText, "%s%s%s%d)\n",
		"At equipment upload a valid data set\n ", 
		"Click OK BEFORE proceeding.\n",
		"(Timeout = ",
		ulTimeout
		);

	MessageBox( NULL,szMsgboxText, "Operate Equipment" ,MB_OK);
}

void guiMsgBox4()
{
	char szMsgboxText[1024] = {0};
	sprintf(szMsgboxText, "%s",
		"Now the host will upload the data set"); 		

	MessageBox(NULL,szMsgboxText, "Operate Equipment" ,MB_OK);
}

void guiMsgBox5()
{
	char szMsgboxText[1024] = {0};
	sprintf(szMsgboxText, "%s",
		"Now the host will download the data set"); 		

	MessageBox(NULL,szMsgboxText, "Operate Equipment" ,MB_OK);
}
bool comapreFiles(const char* pszDownloadedPath,const char* pszUploadedPath)
{

	File fileDownloaded(pszDownloadedPath, "rb");
	File fileUploaded(pszDownloadedPath, "rb");

	if(File::getSize(pszDownloadedPath) != File::getSize(pszUploadedPath))
	{
		return false;//the files are not equal
	}
	const int iBufSize = 1024;
	
	SECS_B* pDownloadedFileBuf = new SECS_B[iBufSize];
	SECS_B* pUploadedFileBuf = new SECS_B[iBufSize];

	unsigned long ulFileSize = File::getSize(pszDownloadedPath);
	for(unsigned long i = 0; i < ulFileSize; i+= iBufSize)
	{
		fileDownloaded.read(pDownloadedFileBuf, sizeof(SECS_B), iBufSize);
		fileUploaded.read(pUploadedFileBuf, sizeof(SECS_B), iBufSize);
		if(memcmp(pDownloadedFileBuf, pUploadedFileBuf, iBufSize))
		{
			return false; //the content of files are not equal
		}

	}
	return true;
	
	
}
bool fahRunScript(HDrv* pDrv, const TestCfgItem* pTestCfg, Logger* pLog,
				   MultiCustomProc& custProc, MultiLockParam& lockParam)
{
	pLog->add(DiagL06,SCRIPT_DESC_BRIEF, "Scenario script %s started", 
		SCRIPT_DESC_BRIEF);   
	
	bool bRet = true;

	assert(pDrv != NULL);
	assert(pTestCfg != NULL);
	assert(pLog != NULL);

	guiMsgeBox0();

	std::string sPath = pTestCfg->getValidDataSetForDownload();
	
	//get the file name from the full path
	std::string::size_type pos = sPath.find_last_of('\\');
	char sFileName[MAX_DSNAME_STR + 1];
	memset(sFileName, 0, MAX_DSNAME_STR + 1);
	sPath.copy(sFileName, sPath.length() - (pos + 1), pos + 1);

	//equipment initiated data set download request	
	unsigned long ulWaitS13F3 = pTestCfg->getWaitSF();	
	guiMsgBox1(sFileName, ulWaitS13F3);
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Equipment sends a "
		"data set(%s) download  request to host", sFileName); 
	if(!eidsdr(pDrv, pTestCfg, pLog, ulWaitS13F3, custProc, lockParam))
	{
		bRet = false;
	}

	TCHAR tchUploadFilePath[1024]; //a buffer to store uploaded file path
	//equipment initiated data set upload request
	guiMsgBox3(ulWaitS13F3);
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Equipment sends a "
		"data set(%s) upload  request to host", sFileName); 
	if(!eidsur(pDrv, pTestCfg, pLog, ulWaitS13F3, tchUploadFilePath, 
		custProc, lockParam))
	{
		bRet = false;
	}

	if(bRet)
	{
		if(!comapreFiles(sPath.c_str(), tchUploadFilePath))
		{
			bRet = false;
			pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "The downloaded %s"
				" and uploaded %s files are not equal",
				sPath, tchUploadFilePath); 
		}
		else
		{
			pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "The downloaded %s"
				" and uploaded %s files are equal",
				sPath.c_str(), tchUploadFilePath); 

		}
	}
	//host initiated data set download request
	guiMsgBox2(sFileName);	
	guiMsgBox5();
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Host asks equipment to send a "
		"data set(%s) download  request", sFileName); 

	if(!hidsdr(pDrv, pTestCfg, pLog, sFileName, ulWaitS13F3, custProc, lockParam))
	{
		bRet = false;
	}	

	//host initiated data set upload request
	guiMsgBox4();		
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Host asks equipment to send a "
		"data set(%s) upload  request", sFileName); 

	
	memset(tchUploadFilePath, 0, 1024);//clean the buffer to store the new uploaded file path;
	if(!hidsur(pDrv, pTestCfg, pLog, sFileName, tchUploadFilePath,
		custProc, lockParam))
	{
		bRet = false;
	}

	if(!tdsumwwc(pDrv, pTestCfg, pLog))
	{
		bRet = false;
	}

	if(!tdsumwle(pDrv, pTestCfg, pLog, sFileName))
	{
		bRet = false;
	}


	if(bRet)
	{
		pLog->add(DiagL06,SCRIPT_DESC_BRIEF, "Scenario script %s passed",
			SCRIPT_DESC_BRIEF);
	}
	else
	{
		pLog->add(DiagL07,SCRIPT_DESC_BRIEF, "Scenario script %s failed", 
			SCRIPT_DESC_BRIEF);
	}

	return bRet;
}


