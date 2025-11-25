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



#include "epdr.h"
#include "epur.h"
#include "eoote.h"
#include "EquipCfg.h"

const char SCRIPT_VERSION[] = "1.0.0";
const char SCRIPT_DESC_BRIEF[] = "i_pp";
const char SCRIPT_DESC_FULL[] = "Tests the equipment's process program management capabilities";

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
void GuiMsgBox1(unsigned long ulTimeout)
{
	char szMsgboxText[1024] = {0};
	sprintf(szMsgboxText, "%s%s%s%d)\n",
		"Create sample Process program on equipment.\n", 
		"Click OK BEFORE creating PP.\n",
		"(Timeout = " ,
		ulTimeout
		);

	MessageBox( NULL,szMsgboxText, "Operate Equipment" ,MB_OK);
}

void GuiMsgBox2(unsigned long ulTimeout)
{
	char szMsgboxText[1024] = {0};
	sprintf(szMsgboxText, "%s%s%s%d)\n",
		"Edit and Save sample Process program on equipment.\n", 
		"Click OK BEFORE edit and save PP.\n",
		"(Timeout = " ,
		ulTimeout
		);

	MessageBox( NULL,szMsgboxText, "Operate Equipment" ,MB_OK);
}

void GuiMsgBox3(unsigned long ulTimeout)
{
	char szMsgboxText[1024] = {0};
	sprintf(szMsgboxText, "%s%s%s%d)\n",
		"Delete sample Process program on equipment.\n", 
		"Click OK BEFORE delete PP.\n",
		"(Timeout = " ,
		ulTimeout
		);

	MessageBox( NULL,szMsgboxText, "Operate Equipment" ,MB_OK);
}

void GuiMsgBox4(const char* szPPName, unsigned long ulTimeout)
{
	char szMsgboxText[1024] = {0};
	sprintf(szMsgboxText, "%s%s%s%s%s%s%d)\n",
		"Create sample Process program ", 
		szPPName,
		" on equipment\n",
		"and upload it.\n",
		"Click OK BEFORE proceeding.\n",
		"(Timeout = ",
		ulTimeout
		);

	MessageBox( NULL,szMsgboxText, "Operate Equipment" ,MB_OK);
}


void GuiMsgBox5(const char* szPPName, unsigned long ulTimeout)
{
	char szMsgboxText[1024] = {0};
	sprintf(szMsgboxText, "%s%s\n%s%s%d)\n",
		"At equipment download a valid Process program ", 
		szPPName,
		"Click OK BEFORE proceeding.\n",
		"(Timeout = ",
		ulTimeout
		);

	MessageBox( NULL,szMsgboxText, "Operate Equipment" ,MB_OK);
}

void GuiMsgBox6(const char* szPPName, unsigned long ulTimeout)
{
	char szMsgboxText[1024] = {0};
	sprintf(szMsgboxText, "%s%s\n%s%s%d)\n",
		"At equipment download an invalid Process program ", 
		szPPName,
		"Click OK BEFORE proceeding.\n",
		"(Timeout = ",
		ulTimeout
		);

	MessageBox( NULL,szMsgboxText, "Operate Equipment" ,MB_OK);
}

int  GuiMsgBox7(const char* szPPName)
{
	char szMsgboxText[1024] = {0};
	sprintf(szMsgboxText, "%s%s%s\n%s",
		"Equipment program upload request failed.\n",
		"Create a valid PP and call it",
		szPPName, 
		"or cancel and consult Gem Test User's Guide ");

	return MessageBox( NULL,szMsgboxText, "Set Equipment Constants" ,MB_OKCANCEL);
}
void GuiMsgeBox0()
{
	std::string sMsgBoxText;
	sMsgBoxText = "Online/Communicating.\n";

	MessageBox( NULL,sMsgBoxText.c_str(), "Set Equipment" ,MB_OK);

}

bool fahRunScript(HDrv* pDrv, const TestCfgItem* pTestCfg, Logger* pLog,
				  MultiCustomProc& custProc, MultiLockParam& lockParam)
{
    bool bRet = true;
	
	cgem::EquipDB equipDB(pTestCfg->getEquipConfigPath());
	
	pLog->add(DiagL06,SCRIPT_DESC_BRIEF, "Super script %s started", 
		SCRIPT_DESC_BRIEF);
	
	GuiMsgeBox0();
	pLog->add(DiagL08,SCRIPT_DESC_BRIEF, "Enable all events");
	if(!enableAllEvents(pDrv))
	{
		return false;
	}

	unsigned long ulTimeout = pTestCfg->getWaitSF();
	GuiMsgBox1(ulTimeout);
	pLog->add(DiagL08,SCRIPT_DESC_BRIEF, "Create any sample PP at the equipment");
	
	std::list<SMsg> lstMsgRecv;
	std::list<pairSF> lstSF;
	pairSF pSF;
	pSF.first = 6;
	pSF.second = 11;
	lstSF.push_back(pSF);
	unsigned long ulWaitS6F11 = pTestCfg->getWaitSF();
	prepareWait(lstSF, ulWaitS6F11, custProc, lockParam);
	bool bEoote = eoote(pDrv, pTestCfg, pLog, CE_GEM_PPCHANGE_EVENT,
		equipDB.getCEID(CE_GEM_PPCHANGE_EVENT), true, ulTimeout, 
		custProc, lockParam);

	if(!bEoote)
	{
		bRet = false;
	}

	GuiMsgBox2(ulTimeout);
	pLog->add(DiagL08,SCRIPT_DESC_BRIEF, "Edit and Save PP at the equipment");
	prepareWait(lstSF, ulWaitS6F11, custProc, lockParam);
	bEoote = eoote(pDrv, pTestCfg, pLog, CE_GEM_PPCHANGE_EVENT,
		equipDB.getCEID(CE_GEM_PPCHANGE_EVENT), true, ulTimeout, 
		custProc, lockParam);

	if(!bEoote)
	{
		bRet = false;
	}


	GuiMsgBox3(ulTimeout);
	pLog->add(DiagL08,SCRIPT_DESC_BRIEF, "Delete PP at the equipment");
	prepareWait(lstSF, ulWaitS6F11, custProc, lockParam);
	bEoote = eoote(pDrv, pTestCfg, pLog, CE_GEM_PPCHANGE_EVENT,
		equipDB.getCEID(CE_GEM_PPCHANGE_EVENT), true, ulTimeout, 
		custProc, lockParam);

	if(!bEoote)
	{
		bRet = false;
	}

	GuiMsgBox4(pTestCfg->getValidPPID2(), ulTimeout);
	pLog->add(DiagL08,SCRIPT_DESC_BRIEF, 
		"Create sample PP %s at equipment and upload it from equipment",
		pTestCfg->getValidPPID2());
	
	EPURParam param;
	param.m_bGrantFlag = true;
	param.m_bProgramType = false; // unformatted
	strcpy(param.m_szPPFileName, pTestCfg->getValidPPID2());
	param.m_ulWaitULRequest = pTestCfg->getWaitSF();

	bool bEpur = epur(pDrv, pTestCfg, pLog, param, custProc, lockParam);

	if(!bEpur)
	{
		if(GuiMsgBox7(pTestCfg->getValidPPID2()) == IDCANCEL)
		{
			pLog->add(DiagL07,SCRIPT_DESC_BRIEF, "Super script %s failed", 
				SCRIPT_DESC_BRIEF);
			return false;
		}
		
	}

	GuiMsgBox5(pTestCfg->getValidPPID2(), ulTimeout);
	pLog->add(DiagL08,SCRIPT_DESC_BRIEF, "Download PP %s", 
		pTestCfg->getValidPPID2());
	
	PPParam ppParam;
	ppParam.m_bProgramType = false;
	ppParam.m_waitDLRequest = pTestCfg->getWaitSF();
	ppParam.m_waitDLReport = 30;
	strcpy(ppParam.m_szPPName, pTestCfg->getValidPPID2() );
	ppParam.m_bProgramValid = true;
	ppParam.m_bEquipAccepts = true;
	ppParam.m_CEIDInvalid = equipDB.getCEID(CE_GEM_BADDOWLOAD_EVENT);
	
	bool bEpdr = epdr(pDrv, pTestCfg, pLog, ppParam, custProc, lockParam);
	if(!bEpdr)
	{
		bRet = false;
	}
	
	GuiMsgBox6(pTestCfg->getInvalidPPFileForDownload(), ulTimeout);
	pLog->add(DiagL08,SCRIPT_DESC_BRIEF, "Download PP %s", 
		pTestCfg->getInvalidPPFileForDownload());
	if( ppParam.m_CEIDInvalid)
	{
		ppParam.m_bEquipAccepts = false;
	}
	else
	{
		ppParam.m_bEquipAccepts = true;
	}
	ppParam.m_bProgramType = false;
	ppParam.m_waitDLRequest = pTestCfg->getWaitSF();
	ppParam.m_waitDLReport = 30;
	strcpy(ppParam.m_szPPName, pTestCfg->getInvalidPPFileForDownload());
	ppParam.m_bProgramValid = false;
	ppParam.m_CEIDInvalid = equipDB.getCEID(CE_GEM_BADDOWLOAD_EVENT);
	
	bEpdr = epdr(pDrv, pTestCfg, pLog, ppParam, custProc, lockParam);	
	if(!bEpdr)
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




