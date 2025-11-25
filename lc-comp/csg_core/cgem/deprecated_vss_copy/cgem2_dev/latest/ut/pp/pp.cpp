//-----------------------------------------------------------------------------
//
//  Workfile:       pp.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        15/4/2006 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    PP-Tests the equipment's process program management capabilities.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           15/4/2006
//  Author:         Astghik Barseghyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------



#include "hpdr.h"
#include "hpur.h"
#include "pdbth.h"
#include "pdr.h"

#include "EquipCfg.h"

const char SCRIPT_VERSION[] = "1.0.0";
const char SCRIPT_DESC_BRIEF[] = "pp";
const char SCRIPT_DESC_FULL[] = "Tests the equipment's process program"
								" management capabilities";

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

int GuiMessageBox()
{
	std::string sText = "Valid PPID request.\n";
	sText += "About to upload valid PPID from the equipment.\n";
	sText += "Click OK to upload or Cancel to edit variable"
		" ValidPPID1 in \"testcfg.xml.\"";
	return (MessageBox(NULL, sText.c_str(),"PP" ,MB_OKCANCEL));
	
}
bool fahRunScript(HDrv* pDrv, const TestCfgItem* pTestCfg, Logger* pLog,
				 MultiCustomProc& custProc, MultiLockParam& lockParam)
{
    bool bRet = true;
	
	pLog->add(DiagL06,SCRIPT_DESC_BRIEF, "Super script %s started", 
		SCRIPT_DESC_BRIEF);

	pLog->add(DiagL08,SCRIPT_DESC_BRIEF, "Get list of programs on equipment");
	if(!pdr(pDrv,pTestCfg,pLog))
	{
		bRet = false;
	}
	
	// check for valid PPID
	WIN32_FIND_DATA FindFileData;
	HANDLE hFind;
	hFind = FindFirstFile(pTestCfg->getValidPPFileForDownload(), &FindFileData);
	if (hFind == INVALID_HANDLE_VALUE)
	{
		int iRet = GuiMessageBox();
		if(iRet == IDOK)
		{
			pLog->add(DiagL08,SCRIPT_DESC_BRIEF, 
				"Host initiated upload of unformatted program");
			PPParam param;
			strcpy(param.m_szPPID ,pTestCfg->getValidPPID1());
			strcpy(param.m_szPPName, pTestCfg->getValidPPFileForDownload());
			param.m_bProgramType = false;
			if(!hpur(pDrv,pTestCfg,pLog,param))
			{
				pLog->add(DiagL07,SCRIPT_DESC_BRIEF, 
					"Attempt to upload %s to %s failed",
				param.m_szPPID,param.m_szPPName);
				return false;
			}
		}
		else if (iRet == IDCANCEL)
		{
			pLog->add(DiagL07,SCRIPT_DESC_BRIEF, 
				"Super script PP failed, expected valid PPID not found"
				" at the equipment");
			return false;
		}

	}
	pLog->add(DiagL08,SCRIPT_DESC_BRIEF, 
		"Host initiated download of unformatted program");
	PPParam param;
	strcpy(param.m_szPPID, pTestCfg->getValidPPID1());
	strcpy(param.m_szPPName , pTestCfg->getValidPPFileForDownload());
	param.m_bProgramType = false;
	param.m_bEquipAccepts = true;
	param.m_bProgramValid = true;
	param.m_waitDLReport = 30 * 1000;
	if(!hpdr(pDrv, pTestCfg, pLog, param))
	{
		bRet = false;
	}

	pLog->add(DiagL08,SCRIPT_DESC_BRIEF, 
		"Host initiated download of another unformatted program");
	strcpy(param.m_szPPID, pTestCfg->getValidPPID2());
	strcpy(param.m_szPPName, pTestCfg->getValidPPFileForDownload());
	param.m_bProgramType = false;
	param.m_bEquipAccepts = true;
	param.m_bProgramValid = true;
	param.m_waitDLReport = 30 * 1000;
	if(!hpdr(pDrv, pTestCfg, pLog, param))
	{
		bRet = false;
	}
	pLog->add(DiagL08,SCRIPT_DESC_BRIEF, 
		"Host initiated download of a second unformatted program");
	strcpy(param.m_szPPID, pTestCfg->getValidPPID3());
	strcpy (param.m_szPPName, pTestCfg->getValidPPFileForDownload());
	param.m_bProgramType = false;
	param.m_bEquipAccepts = true;
	param.m_bProgramValid = true;
	param.m_waitDLReport = 30 * 1000;
	if(!hpdr(pDrv, pTestCfg, pLog, param))
	{
		bRet = false;
	}
	pLog->add(DiagL08,SCRIPT_DESC_BRIEF, 
		"Host initiated download of bad unformatted program");
	strcpy (param.m_szPPID, pTestCfg->getValidPPID1());
	strcpy(param.m_szPPName, pTestCfg->getInvalidPPFileForDownload());
	param.m_bProgramType = false;
	param.m_bEquipAccepts = false;
	param.m_bProgramValid = false;
	param.m_waitDLReport = 30 * 1000;
	if(!hpdr(pDrv, pTestCfg, pLog, param))
	{
		bRet = false;
	}
	pLog->add(DiagL08,SCRIPT_DESC_BRIEF, "Host deletes two programs");
	bool bExpectPass = true;
	std::vector<const char*> vPPID;
	vPPID.push_back( pTestCfg->getValidPPID2());
	vPPID.push_back( pTestCfg->getValidPPID3());
	if(!pdbth(pDrv,pTestCfg,pLog,bExpectPass, vPPID))
	{
		bRet = false;
	}
	pLog->add(DiagL08,SCRIPT_DESC_BRIEF, 
		"Host attempts to delete the same program  again, expect fail");
	bExpectPass = false;
	vPPID.clear();
	vPPID.push_back( pTestCfg->getValidPPID2());
	if(!pdbth(pDrv,pTestCfg,pLog,bExpectPass, vPPID))
	{
		bRet = false;
	}
	
	if(bRet)
	{
		pLog->add(DiagL06,SCRIPT_DESC_BRIEF, "Super script %s passed", 
			SCRIPT_DESC_BRIEF);
	}
	else
	{
		pLog->add(DiagL07,SCRIPT_DESC_BRIEF, "Super script %s failed", 
			SCRIPT_DESC_BRIEF);
	}

    return bRet;
}

