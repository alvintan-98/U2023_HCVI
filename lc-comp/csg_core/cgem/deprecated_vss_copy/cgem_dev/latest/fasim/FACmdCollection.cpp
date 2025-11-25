// FACmdCollection.cpp: implementation of the CFACmdCollection class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
/////////////#include "fahost.h"
#include "FACmdCollection.h"

#ifdef DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif



CFAPrm::CFAPrm(CParam* pPrm)
{
	m_pPrm = pPrm;
}

CFAPrm::~CFAPrm()
{
}

BOOL	CFAPrm::GetValue(int nIndex, CString& sValue)
{
	CVoidList* pList = m_pPrm->GetValues();
	if (pList && nIndex >= 0 && nIndex < pList->GetCount())
	{
		POSITION	pos = pList->GetHeadPosition();
		int			i = 0;

		while (pos && i < nIndex)
		{
			pList->GetNext(pos);
			i++;
		}
		m_pPrm->ConvertToString(pList->GetAt(pos), sValue);
		return TRUE;
	}
	return FALSE;
}

int		CFAPrm::GetValueCount()
{
	CVoidList* pList = m_pPrm->GetValues();
	if (pList)
		return pList->GetCount();
	return 0;
}

BOOL	CFAPrm::GetDesc(CString& sInfo)
{
	CString	str;
	sInfo.Format("%s[%s", m_pPrm->GetName(), m_pPrm->GetTypeStr());
	if (m_pPrm->GetAttribStr(attr_def, str))
		sInfo += ", def=" + str;
	if (m_pPrm->GetAttribStr(attr_min, str))
		sInfo += ", min=" + str;
	if (m_pPrm->GetAttribStr(attr_max, str))
		sInfo += ", max=" + str;
	sInfo += ']';
	return TRUE;
}

BOOL	CFAPrm::GetType(CString& sType)
{
	sType = m_pPrm->GetTypeStr();
	return TRUE;
}

BOOL	CFAPrm::GetDefault(CString& sValue)
{
	if (m_pPrm->AttribSet(attr_def))
	{
		m_pPrm->GetAttribStr(attr_def, sValue);
		return TRUE;
	}
	return FALSE;
}



CFACmd::CFACmd(CCommand* pCmd)
{
	m_pCmd = pCmd;
}

CFACmd::~CFACmd()
{
}

BOOL	CFACmd::GetName(CString& str)
{
	str = m_pCmd->GetName();
	return TRUE;
}

BOOL    CFACmd::GetAbbreviation(CString& str)
{
	str = m_pCmd->GetAbbreviation();
	return TRUE;
}

BOOL	CFACmd::GetDesc(CString& str)
{
	const char* szDesc = m_pCmd->GetDesc();
	if (szDesc && strlen(szDesc))
	{
		str = szDesc;
		return TRUE;
	}
	return FALSE;
}

BOOL	CFACmd::GetHelp(CString& str)
{
	str = m_pCmd->GetName();
	return TRUE;
}

CIPrm*	CFACmd::GetParam(int nIndex)
{
	CParam* pParam = m_pCmd->GetParam(nIndex, NULL);
	if (pParam)
		return new CFAPrm(pParam);
	return NULL;
}

BOOL	CFACmd::GetParams(CIPrmList* pList)
{
	pList->RemoveAll();
	pList->SetSize(0);
	POSITION pos = m_pCmd->GetFirstParamPos();
	while (pos)
		pList->Add(new CFAPrm(m_pCmd->GetNextParam(pos)));
	return FALSE;
}



CFACmdCollection::CFACmdCollection(CCommands* pCommands)
{
	m_pCommands = pCommands;
}

CFACmdCollection::~CFACmdCollection()
{
}

CICmd*	CFACmdCollection::FindByID(HCMD cmd)
{
	return new CFACmd(m_pCommands->GetCommand((POSITION)cmd));
}

CICmd*	CFACmdCollection::FindByName(const char* szName)
{
	CCommand* pCmd = m_pCommands->GetCommand(szName);
	if (pCmd)
		return new CFACmd(pCmd);
	return NULL;
}

void	CFACmdCollection::GetCommandsLike(CICmdList* pList,
                                          const char* szName,
                                          BOOL bExact)
{
	pList->RemoveAll();
	pList->SetSize(0);
	if (bExact)
	{
		CICmd*	pCmd = FindByName(szName);
		if (pCmd)
			pList->Add(pCmd);
	}
	else
	{
		POSITION	pos = m_pCommands->GetFirstPosition();
		CCommand*	pCommand;
		while ((pCommand = m_pCommands->GetCommandLike(szName, pos)) != NULL)
			pList->Add(new CFACmd(pCommand));
	}
}

void	CFACmdCollection::GetAllCommands(CICmdList* pList)
{
	pList->RemoveAll();
	pList->SetSize(0);
	POSITION	pos = m_pCommands->GetFirstPosition();
	while (pos)
		pList->Add(new CFACmd(m_pCommands->GetNext(pos)));
}
