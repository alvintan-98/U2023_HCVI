// Commands.cpp: implementation of the CCommands class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
//#include "fahost.h"
#include "fasim2.h"
#include "Commands.h"

#ifdef DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

#define	KEY_PRMNAME			"NAME"
#define	KEY_TYPE			"TYPE"
#define	KEY_DEF				"DEF"
#define	KEY_MIN				"MIN"
#define	KEY_MAX				"MAX"
#define	KEY_VALUES			"VALUES"
#define	KEY_VALUE_PREFIX    "VALUE"


#define	KEY_NAME				"NAME"
#define	KEY_MSG				"MESSAGE"
#define	KEY_DESC			"DESCRIPTION"
#define	KEY_PARAMS			"PARAMS"

#define	SEC_COMMANDS		"COMMANDS"
#define	KEY_COUNT			"COUNT"
#define	SEC_CMD_PREFIX		"CMD"

#define CARET_RET			"#"

#define	BUF_SIZE			256
#define	BIG_BUF_SIZE		500000	/*	500 Kb	*/

//////////////////////////
//	classes for parameters

//	base abstract class
CParam::~CParam()
{
}


void CParam::assignAttrs(CParam* pParam)
{
    const char* pszN = pParam->GetName();

    SetName(pszN);

    CString str;
	if (pParam->GetAttribStr(attr_def, str))
        SetAttribStr(attr_def, str);
	
    if (pParam->GetAttribStr(attr_min, str))
		SetAttribStr(attr_min, str);

    if (pParam->GetAttribStr(attr_max, str))
		SetAttribStr(attr_max, str);
}


BOOL CParam::SetName(const char* sName)
{
	if (sName)
	{
		m_sName = sName;
		m_sName.TrimLeft();
		m_sName.TrimRight();
		if (m_sName.GetLength() > 0)
			return TRUE;
	}
	return FALSE;
}

CParam*	CParam::Load(const char* sFileName, const char* sSecName)
{
	char buf[BUF_SIZE];
	if (GetPrivateProfileString(sSecName, KEY_PRMNAME, "", buf, BUF_SIZE, 
                                sFileName) > 0)
	{
		CString	str = buf;
		str.TrimLeft();
		str.TrimRight();
		if (str.GetLength() && 
            GetPrivateProfileString(sSecName, KEY_TYPE, "", buf, BUF_SIZE,
                                sFileName) > 0)
		{
			CParam*	pParam;
			if (stricmp(buf, TYPE_INT) == 0)
				pParam = new CIntParam();
			else
			if (stricmp(buf, TYPE_FLOAT) == 0)
				pParam = new CFloatParam();
			else
			if (stricmp(buf, TYPE_STR) == 0)
				pParam = new CStrParam();
//			else
//			if (stricmp(buf, TYPE_ARRAY) == 0)
//				pParam = new CArrayParam();

			else
				return NULL;
			pParam->SetName(str);
			pParam->LoadParam(sFileName, sSecName);
			return pParam;
		}
	}
	return NULL;
}

BOOL	CParam::Save(const char* sFileName, const char* sSecName)
{
	return
       (WritePrivateProfileString(sSecName, KEY_PRMNAME, m_sName, sFileName) &&
        WritePrivateProfileString(sSecName, KEY_TYPE, GetTypeStr(), sFileName));
}

//	class for integer parameter
CIntParam::CIntParam() : CParam()
{
	m_nMin = m_nMax =	m_nDef = 0;
}

CIntParam::~CIntParam()
{
}


BOOL	CIntParam::GetAttribStr(prm_attrib attr, CString& str)
{
	if (AttribSet(attr))
	{
		switch (attr)
		{
		case (attr_def):
			ConvertToString(&m_nDef, str);
			break;
		case (attr_min):
			ConvertToString(&m_nMin, str);
			break;
		case (attr_max):
			ConvertToString(&m_nMax, str);
			break;
		default:
			return FALSE;
		}
		return TRUE;
	}
	return FALSE;
}

BOOL	CIntParam::SetAttribStr(prm_attrib attr, const char* str)
{
	if (Validate(str))
	{
		switch (attr)
		{
		case (attr_def):
			SetDef(atoi(str));
			break;
		case (attr_min):
			SetMin(atoi(str));
			break;
		case (attr_max):
			SetMax(atoi(str));
			break;
		default:
			return FALSE;
		}
		return TRUE;
	}
	return FALSE;
}

BOOL	CIntParam::Validate(const char* sValue)
{
	char* pEnd;
	strtol(sValue, &pEnd, 10);
	if (pEnd != sValue + strlen(sValue))
	{
/*		strtol(sValue, &pEnd, 16);
		if (pEnd != sValue + strlen(sValue))*/
			return FALSE;
	}
	return TRUE;
}

BOOL CIntParam::ConvertToString(void* pValue, CString& str)
{
	if (pValue)
	{
		str.Format("%d", *((int*)pValue));
		return TRUE;
	}
	return FALSE;
}

void CIntParam::LoadParam(const char* sFileName, const char* sSecName)
{
	char	buf[BUF_SIZE];

	if (GetPrivateProfileString(sSecName, KEY_DEF, "", buf, BUF_SIZE, sFileName) > 0 &&
			Validate(buf))
	{
		m_dwAttrMask |= attr_def;
		m_nDef = atoi(buf);
	}
	if (GetPrivateProfileString(sSecName, KEY_MIN, "", buf, BUF_SIZE, sFileName) > 0 &&
			Validate(buf))
	{
		m_dwAttrMask |= attr_min;
		m_nMin = atoi(buf);
	}
	if (GetPrivateProfileString(sSecName, KEY_MAX, "", buf, BUF_SIZE, sFileName) > 0 &&
			Validate(buf))
	{
		m_dwAttrMask |= attr_max;
		m_nMax = atoi(buf);
	}
	if (GetPrivateProfileString(sSecName, KEY_VALUES, "", buf, BUF_SIZE, sFileName) > 0)
	{
		int nValues = atoi(buf);
		CString	key;
		for (int i = 0; i < nValues; i++)
		{
			key.Format("%s%d", KEY_VALUE_PREFIX, i + 1);
			if (GetPrivateProfileString(sSecName, key, "", buf, BUF_SIZE, sFileName) > 0 &&
                Validate(buf))
				m_params.AddTail(atoi(buf));
		}
	}
}

BOOL CIntParam::Save(const char* sFileName, const char* sSecName)
{
	if (CParam::Save(sFileName, sSecName))
	{
		CString str;
		if (AttribSet(attr_def))
		{
			ConvertToString(&m_nDef, str);
			WritePrivateProfileString(sSecName, KEY_DEF, str, sFileName);
		}
		else
			WritePrivateProfileString(sSecName, KEY_DEF, NULL, sFileName);
		if (AttribSet(attr_min))
		{
			ConvertToString(&m_nMin, str);
			WritePrivateProfileString(sSecName, KEY_MIN, str, sFileName);
		}
		else
			WritePrivateProfileString(sSecName, KEY_MIN, NULL, sFileName);
		if (AttribSet(attr_max))
		{
			ConvertToString(&m_nMax, str);
			WritePrivateProfileString(sSecName, KEY_MAX, str, sFileName);
		}
		else
			WritePrivateProfileString(sSecName, KEY_MAX, NULL, sFileName);

		CString	key, value;
		value.Format("%d", m_params.GetCount());
		WritePrivateProfileString(sSecName, KEY_VALUES, value, sFileName);
		POSITION pos = m_params.GetHeadPosition();
		int i = 1;
		while (pos)
		{
			key.Format("%s%d", KEY_VALUE_PREFIX, i);
			ConvertToString(&m_params.GetNext(pos), value);
			WritePrivateProfileString(sSecName, key, value, sFileName);
			i++;
		}
		return TRUE;
	}
	return FALSE;
}

BOOL CIntParam::AddValueStr(const char* sValue)
{
	if (Validate(sValue))
	{
		AddValue(atoi(sValue));
		return TRUE;
	}
	return FALSE;
}

BOOL CIntParam::GetValueStr(POSITION& pos, CString& str)
{
	if (pos)
	{
		int i = m_params.GetNext(pos);
		return ConvertToString(&i, str); 
	}
	return FALSE;
}

//	class for float parameter
CFloatParam::CFloatParam() : CParam()
{
	m_fMin = m_fMax = m_fDef = 0.0;
}

CFloatParam::~CFloatParam()
{
}

BOOL CFloatParam::GetAttribStr(prm_attrib attr, CString& str)
{
	if (AttribSet(attr))
	{
		switch (attr)
		{
		case (attr_def):
			ConvertToString(&m_fDef, str);
			break;
		case (attr_min):
			ConvertToString(&m_fMin, str);
			break;
		case (attr_max):
			ConvertToString(&m_fMax, str);
			break;
		default:
			return FALSE;
		}
		return TRUE;
	}
	return FALSE;
}

BOOL CFloatParam::SetAttribStr(prm_attrib attr, const char* str)
{
	if (Validate(str))
	{
		switch (attr)
		{
		case (attr_def):
			SetDef(atof(str));
			break;
		case (attr_min):
			SetMin(atof(str));
			break;
		case (attr_max):
			SetMax(atof(str));
			break;
		default:
			return FALSE;
		}
		return TRUE;
	}
	return FALSE;
}

BOOL CFloatParam::Validate(const char* sValue)
{
	char* pEnd;
	strtod(sValue, &pEnd);
	return (pEnd == (sValue + strlen(sValue)));
}

BOOL CFloatParam::ConvertToString(void* pValue, CString& str)
{
	if (pValue)
	{
		str.Format("%.2f", *((double*)pValue));
		return TRUE;
	}
	return FALSE;
}

void CFloatParam::LoadParam(const char* sFileName, const char* sSecName)
{
	char	buf[BUF_SIZE];

	if (GetPrivateProfileString(sSecName, KEY_DEF, "", buf, BUF_SIZE, sFileName) > 0 &&
			Validate(buf))
	{
		m_dwAttrMask |= attr_def;
		m_fDef = atof(buf);
	}
	if (GetPrivateProfileString(sSecName, KEY_MIN, "", buf, BUF_SIZE, sFileName) > 0 &&
			Validate(buf))
	{
		m_dwAttrMask |= attr_min;
		m_fMin = atof(buf);
	}
	if (GetPrivateProfileString(sSecName, KEY_MAX, "", buf, BUF_SIZE, sFileName) > 0 &&
			Validate(buf))
	{
		m_dwAttrMask |= attr_max;
		m_fMax = atof(buf);
	}
	if (GetPrivateProfileString(sSecName, KEY_VALUES, "", buf, BUF_SIZE, sFileName) > 0)
	{
		int nValues = atoi(buf);
		CString	key;
		for (int i = 0; i < nValues; i++)
		{
			key.Format("%s%d", KEY_VALUE_PREFIX, i + 1);
			if (GetPrivateProfileString(sSecName, key, "", buf, BUF_SIZE, sFileName) > 0 &&
                Validate(buf))
				m_params.AddTail(atof(buf));
		}
	}
}

BOOL CFloatParam::Save(const char* sFileName, const char* sSecName)
{
	if (CParam::Save(sFileName, sSecName))
	{
		CString str;
		if (AttribSet(attr_def))
		{
			ConvertToString(&m_fDef, str);
			WritePrivateProfileString(sSecName, KEY_DEF, str, sFileName);
		}
		else
			WritePrivateProfileString(sSecName, KEY_DEF, NULL, sFileName);
		if (AttribSet(attr_min))
		{
			ConvertToString(&m_fMin, str);
			WritePrivateProfileString(sSecName, KEY_MIN, str, sFileName);
		}
		else
			WritePrivateProfileString(sSecName, KEY_MIN, NULL, sFileName);
		if (AttribSet(attr_max))
		{
			ConvertToString(&m_fMax, str);
			WritePrivateProfileString(sSecName, KEY_MAX, str, sFileName);
		}
		else
			WritePrivateProfileString(sSecName, KEY_MAX, NULL, sFileName);
        
		CString	key, value;
		value.Format("%d", m_params.GetCount());
		WritePrivateProfileString(sSecName, KEY_VALUES, value, sFileName);
		POSITION pos = m_params.GetHeadPosition();
		int i = 1;
		while (pos)
		{
			key.Format("%s%d", KEY_VALUE_PREFIX, i);
			ConvertToString(&m_params.GetNext(pos), value);
			WritePrivateProfileString(sSecName, key, value, sFileName);
			i++;
		}
		return TRUE;
	}
	return FALSE;
}

BOOL CFloatParam::AddValueStr(const char* sValue)
{
	if (Validate(sValue))
	{
		AddValue(atof(sValue));
		return TRUE;
	}
	return FALSE;
}

BOOL CFloatParam::GetValueStr(POSITION& pos, CString& str)
{
	if (pos)
	{
		double d = m_params.GetNext(pos);
		return ConvertToString(&d, str); 
	}
	return FALSE;
}

//	class for string parameter
CStrParam::CStrParam() : CParam()
{
	m_sDef = "";
}

CStrParam::~CStrParam()
{
}

BOOL CStrParam::GetAttribStr(prm_attrib attr, CString& str)
{
	if (AttribSet(attr))
	{
		switch (attr)
		{
		case (attr_def):
			str = m_sDef;
			break;
		default:
			return FALSE;
		}
		return TRUE;
	}
	return FALSE;
}

BOOL CStrParam::SetAttribStr(prm_attrib attr, const char* str)
{
	if (Validate(str))
	{		
		switch (attr)
		{
		case (attr_def):
			SetDef(str);
			break;
		default:
			return FALSE;
		}
		return TRUE;
	}
	return FALSE;
}

BOOL CStrParam::Validate(const char* sValue)
{
	return (strlen(sValue) > 0);
}

BOOL CStrParam::ConvertToString(void* pValue, CString& str)
{
	if (pValue)
	{
		str = (char*)pValue;
		return TRUE;
	}
	return FALSE;
}

void CStrParam::LoadParam(const char* sFileName, const char* sSecName)
{
	char buf[BUF_SIZE];

	if (GetPrivateProfileString(sSecName, KEY_DEF, "", buf, BUF_SIZE, sFileName) > 0)
	{
		m_dwAttrMask |= attr_def;
		m_sDef = buf;
	}
	if (GetPrivateProfileString(sSecName, KEY_VALUES, "", buf, BUF_SIZE, sFileName) > 0)
	{
		int nValues = atoi(buf);
		CString	key;
		for (int i = 0; i < nValues; i++)
		{
			key.Format("%s%d", KEY_VALUE_PREFIX, i + 1);
			if (GetPrivateProfileString(sSecName, key, "", buf, BUF_SIZE, sFileName) > 0)
				m_params.AddTail(buf);
		}
	}
}

BOOL CStrParam::Save(const char* sFileName, const char* sSecName)
{
	if (CParam::Save(sFileName, sSecName))
	{
		CString str;
		if (AttribSet(attr_def))
			WritePrivateProfileString(sSecName, KEY_DEF, m_sDef, sFileName);
		else
			WritePrivateProfileString(sSecName, KEY_DEF, NULL, sFileName);
		CString	key, value;
		value.Format("%d", m_params.GetCount());
		WritePrivateProfileString(sSecName, KEY_VALUES, value, sFileName);
		POSITION pos = m_params.GetHeadPosition();
		int i = 1;
		while (pos)
		{
			key.Format("%s%d", KEY_VALUE_PREFIX, i);
			WritePrivateProfileString(sSecName, key, m_params.GetNext(pos), sFileName);
			i++;
		}
		return TRUE;
	}
	return FALSE;
}

BOOL CStrParam::AddValueStr(const char* sValue)
{
	if (Validate(sValue))
	{
		AddValue(sValue);
		return TRUE;
	}
	return FALSE;
}

BOOL CStrParam::GetValueStr(POSITION& pos, CString& str)
{
	if (pos)
	{
		str = m_params.GetNext(pos);
		return TRUE; 
	}
	return FALSE;
}

/*
//	class for array parameter
CArrayParam::CArrayParam() : CStrParam()
{
}

CArrayParam::~CArrayParam()
{
}

*/

//	class CCommand for command
CCommand::CCommand()
{
    m_sName = ""; 
    m_sAbbreviation = ""; 
    m_sMsg = ""; 
    m_sDesc = "";
}

/**
*   CCommand object copy constructor
*/
CCommand::CCommand(const CCommand& aCmd)
{
    m_sName = aCmd.m_sName;
    m_sAbbreviation = aCmd.m_sAbbreviation;
	m_sHeader = aCmd.m_sHeader;
	m_sMsg = aCmd.m_sMsg;
	m_sDesc = aCmd.m_sDesc;


    ClearParams();
    
    int nParamsCount = aCmd.GetParamsCount();
	POSITION	pos;
    for (int i = 0; i < nParamsCount; i++)
	{
		CParam* pPrm = aCmd.GetParam(i, &pos);
        prm_type prmType = pPrm->GetType();
        CParam* pParam = NULL;
        if (prmType == type_int)
            pParam = new CIntParam();
        else if (prmType == type_float)
            pParam = new CFloatParam();
        else if (prmType == type_str)
			pParam = new CStrParam();
//		else if (prmType == type_array)
//			pParam = new CArrayParam();

        pParam->assignAttrs(pPrm);

		m_listParams.AddTail(pParam);
    }
}


CCommand::~CCommand()
{
	ClearParams();
}

CCommand& CCommand::operator = (const CCommand& aCmd)
{
    m_sName = aCmd.m_sName;
    m_sAbbreviation = aCmd.m_sAbbreviation;
	m_sHeader = aCmd.m_sHeader;
	m_sMsg = aCmd.m_sMsg;
	m_sDesc = aCmd.m_sDesc;

    ClearParams();
    
    int nParamsCount = aCmd.GetParamsCount();
	POSITION	pos;
    for (int i = 0; i < nParamsCount; i++)
	{
		CParam* pPrm = aCmd.GetParam(i, &pos);
        prm_type prmType = pPrm->GetType();
        CParam* pParam = NULL;
        if (prmType == type_int)
            pParam = new CIntParam();
        else if (prmType == type_float)
            pParam = new CFloatParam();
        else if (prmType == type_str)
			pParam = new CStrParam();
//		else if (prmType == type_array)
//			pParam = new CArrayParam();

        
        pParam->assignAttrs(pPrm);

		m_listParams.AddTail(pParam);
    }

    return *this;
}

BOOL CCommand::SetName(const char* sName)
{ 
	if (sName && strlen(sName) > 0) 
	{ 
		m_sName = sName;
		m_sName.TrimLeft();
		m_sName.TrimRight();

        //Extract  Abbreviation
        ExtractAbbreviation();
        
		return (m_sName.GetLength() > 0);
	}
	return FALSE;
}

//Extract Abbreviation from Name
void CCommand::ExtractAbbreviation()
{
    int i = m_sName.Find('(');
    if (i != -1)
    {
        int j = m_sName.GetLength();
	    m_sAbbreviation = m_sName.Right(j - i);
	    m_sAbbreviation.TrimLeft(); m_sAbbreviation.TrimRight();
        m_sName.Delete(i, j - i);
	    m_sName.TrimLeft(); m_sName.TrimRight();
    }
    else
    {
	    m_sAbbreviation = "";
    }
}


BOOL CCommand::SetAbbreviation(const char* sAbbreviation)
{
	if (sAbbreviation && strlen(sAbbreviation) > 0) 
	{ 
		m_sAbbreviation = sAbbreviation;
		m_sAbbreviation.TrimLeft();
		m_sAbbreviation.TrimRight();
		return (m_sAbbreviation.GetLength() > 0);
	}
	return FALSE;

}

BOOL CCommand::SetMsg(const char* sMsg)
{ 
	if (sMsg && strlen(sMsg) > 0) 
	{ 
		m_sMsg = sMsg;
		m_sMsg.TrimLeft();
		m_sMsg.TrimRight();
		return (m_sMsg.GetLength() > 0);
	}
	return FALSE;
}

BOOL CCommand::SetDesc(const char* sDesc)
{
	if (sDesc) 
	{ 
		m_sDesc = sDesc;
		m_sDesc.TrimLeft();
		m_sDesc.TrimRight();
		return TRUE;
	}
	return FALSE;
}

int CCommand::GetParamsCount() const
{
    return m_listParams.GetCount();
}


void CCommand::GetInfo(CString& info)
{
	if (m_listParams.GetCount() > 0)
	{
		CParam*	pParam;
		POSITION pos = m_listParams.GetHeadPosition();
		info = m_sName + '(';
		while (pos)
		{
			pParam = m_listParams.GetNext(pos);
			info += pParam->GetTypeStr();
			if (pos)
				info += ',';
			else
				info += ')';
		}
	}
	else
		info = m_sName;
}

void CCommand::ClearParams()
{
	POSITION	pos = m_listParams.GetHeadPosition();
	while (pos)
		delete m_listParams.GetNext(pos);
	m_listParams.RemoveAll();
}

void CCommand::SetParams(CPrmList* pList)
{
	ClearParams();
	POSITION pos = pList->GetHeadPosition();
	while (pos)
		m_listParams.AddTail(pList->GetNext(pos));
	pList->RemoveAll();
}

CParam*	CCommand::GetParam(int nIndex, POSITION* pPos) const
{
	if (nIndex >= 0 && nIndex < m_listParams.GetCount())
	{
		POSITION	pos = m_listParams.GetHeadPosition();
		CParam*		pParam;
		int i = 0;
		while (i < nIndex && pos)
		{
			m_listParams.GetNext(pos);
			i++;
		}
		pParam = m_listParams.GetAt(pos);
		if (pPos)
			*pPos = pos;
		return pParam;
	}
	return NULL;
}

BOOL CCommand::Load(const char* sFileName, const char* sSecName)
{
	char buf[BUF_SIZE];
	if (GetPrivateProfileString(sSecName, KEY_NAME, "", buf, BUF_SIZE, sFileName) > 0)
	{
		m_sName = buf;
		m_sName.TrimLeft();
		m_sName.TrimRight();
    
        //Extract Abbreviation from Name 
        ExtractAbbreviation();

		char* pBuf = NULL;
		pBuf = (char*)VirtualAlloc(NULL, BIG_BUF_SIZE, MEM_COMMIT, PAGE_READWRITE);
		if (m_sName.GetLength() > 0 &&
				GetPrivateProfileString(sSecName, KEY_MSG, "", pBuf, BIG_BUF_SIZE, sFileName) > 0)
		{
			m_sMsg = pBuf;
			VirtualFree(pBuf, BIG_BUF_SIZE, MEM_RELEASE);
			m_sMsg.TrimLeft();
			m_sMsg.TrimRight();
			if (GetPrivateProfileString(sSecName, KEY_DESC, "", buf, BUF_SIZE, sFileName) > 0)
			{
				m_sDesc = buf;
				m_sDesc.TrimLeft();
				m_sDesc.TrimRight();
			}
			if (m_sMsg.GetLength() > 0 &&
					GetPrivateProfileString(sSecName, KEY_PARAMS, "", buf, BUF_SIZE, sFileName) > 0)
			{
				CString	str;
				m_sMsg.Replace("n\\n", "\r\n");
				m_sMsg.Replace("\\\\", "\\");
				int nCount = atoi(buf);
				CParam*	pParam;
				for (int i = 0; i < nCount; i++)
				{
					str.Format("%s_PRM%d", sSecName, i + 1);
					pParam = CParam::Load(sFileName, str);
					if (pParam)
						m_listParams.AddTail(pParam);
					else
					{
						delete pParam;
						ClearParams();
						return FALSE;
					}
				}
				return TRUE;
			}		
		}
	}
	return FALSE;
}

BOOL CCommand::Save(const char* sFileName, const char* sSecName)
{
	if (m_sName.GetLength() > 0 && 
        m_sMsg.GetLength() > 0)
	{
        CString sName(m_sName);
        sName += " " + m_sAbbreviation;
        if (WritePrivateProfileString(sSecName, KEY_NAME, sName, sFileName) )
        {

		    CString	str(m_sMsg);
		    str.Replace("\\", "\\\\");
		    str.Replace("\r\n", "n\\n");
		    {

		        if (  WritePrivateProfileString(sSecName, KEY_MSG, str, sFileName) &&
			          WritePrivateProfileString(sSecName, KEY_DESC, m_sDesc, sFileName) )
		        {
			        str.Format("%d", m_listParams.GetCount());
			        if (WritePrivateProfileString(sSecName, KEY_PARAMS, str, sFileName))
			        {
				        CParam* pParam;
				        POSITION pos = m_listParams.GetHeadPosition();
				        int i = 1;
				        while (pos)
				        {
					        pParam = m_listParams.GetNext(pos);
					        str.Format("%s_PRM%d", sSecName, i);
					        pParam->Save(sFileName, str);
					        i++;
				        }
				        return TRUE;
			        }
		        }
		    }
	    }
    }
	return FALSE;
}

//	class CCommands for command collection
CCommands::CCommands()
{

}

CCommands::~CCommands()
{
	Clear();
}

// protected function
// This method cleans commands map and list
void CCommands::Clear()
{
	m_mapCommands.RemoveAll();
	POSITION	pos = m_listCommands.GetHeadPosition();
	CString		key;
	while (pos)
		delete m_listCommands.GetNext(pos);
	m_listCommands.RemoveAll();
}


int CCommands::GetCount()
{
    return m_listCommands.GetCount();
}

POSITION CCommands::GetFirstPosition()
{
    return m_listCommands.GetHeadPosition();
}

CCommand* CCommands::GetNext(POSITION& pos)
{
    return m_listCommands.GetNext(pos);
}

// Add command to the list and map
POSITION CCommands::AddCommand(CCommand* pCmd)
{
    //allow case insensitive commands
    CString sCmdNameUpper(pCmd->GetName());
    sCmdNameUpper.MakeUpper();
    
    void*		p;
    if (pCmd && !m_mapCommands.Lookup(sCmdNameUpper, p))
	{
        POSITION	pos = m_listCommands.GetTailPosition();
		while (pos)
		{
			POSITION	prev = pos;
			CCommand*	pItem = m_listCommands.GetPrev(pos);
            if (pItem && stricmp(sCmdNameUpper, pItem->GetName()) >= 0)
			{
				pos = prev;
				break;
			}
		}
		if (pos)
			pos = m_listCommands.InsertAfter(pos, pCmd);
		else
			pos = m_listCommands.AddHead(pCmd);
        m_mapCommands.SetAt(sCmdNameUpper, pos);
		return pos;
	}
	return NULL;
}

BOOL CCommands::RemCommand(CCommand* pCmd)
{
    //allow case insensitive commands
    CString sCmdNameUpper(pCmd->GetName());
    sCmdNameUpper.MakeUpper();

	void* p;
    if (pCmd && m_mapCommands.Lookup(sCmdNameUpper, p))
	{
		m_listCommands.RemoveAt((POSITION)p);
        m_mapCommands.RemoveKey(sCmdNameUpper);
		return TRUE;
	}
	return FALSE;
}

CCommand* CCommands::GetCommand(const char* sName)
{
    //allow case insensitive commands
    CString sCmdNameUpper(sName);
    sCmdNameUpper.MakeUpper();   

	void* p;
	if (m_mapCommands.Lookup(sCmdNameUpper, p))
		return m_listCommands.GetAt((POSITION)p);
	return NULL;
}

CCommand* CCommands::GetCommandLike(const char* sName, POSITION& pos)
{
	CString	str;
	CCommand* pCommand;
	while (pos)
	{
		pCommand = m_listCommands.GetNext(pos);
		str = pCommand->GetName();
		if ((UINT)str.GetLength() >= strlen(sName) && 
				stricmp(str.Left(strlen(sName)), sName) == 0)
				return pCommand;
	}
	return NULL;
}

CCommand* CCommands::GetCommand(POSITION pos)
{
    return m_listCommands.GetAt(pos);
}


// Load commands from ini (Commands.ini) file
// If any command section is damaged or omitted 
// the loading is continues for next one.
BOOL CCommands::Load(const char* sFileName)
{
    BOOL bRet = FALSE;

    m_nLoadedCmdCount = -1;	
    char buf[BUF_SIZE];
	if (GetPrivateProfileString(SEC_COMMANDS, KEY_COUNT, "", buf, BUF_SIZE, sFileName) > 0)
	{
        bRet = TRUE;
		int nCmdCount = atoi(buf);
        m_nLoadableCmdCount = nCmdCount;
		CCommand* pCmd;
		CString	str;
        m_nLoadedCmdCount = 0;
		for (int i = 0; i < nCmdCount; i++)
		{
			pCmd = new CCommand();
			str.Format("%s%d", SEC_CMD_PREFIX, i + 1);

			if (pCmd->Load(sFileName, str))
			{
                m_nLoadedCmdCount ++;//= i + 1;
                // Add command to List
				AddCommand(pCmd);
			}
			else
			{
                if (bRet)
                {
                    bRet = FALSE;
                    m_FirstErrorLoadCmdSection = str;
                }
			}
		}
	}
    return bRet;
}

BOOL CCommands::Save(const char* sFileName)
{
	CString str;
	str.Format("%d", m_listCommands.GetCount());
	if (WritePrivateProfileString(SEC_COMMANDS, KEY_COUNT, str, sFileName))
	{
		POSITION pos = m_listCommands.GetHeadPosition();
		CCommand* pCmd;
		int	i = 1;
		while (pos)
		{
			pCmd = m_listCommands.GetNext(pos);
			str.Format("%s%d", SEC_CMD_PREFIX, i);
			pCmd->Save(sFileName, str);
			i++;
		}
		return TRUE;
	}
	return FALSE;
}


int CCommands::GetLoadableCmdCount()
{
    return m_nLoadableCmdCount;
}

int CCommands::GetLoadedCmdCount()
{
    return m_nLoadedCmdCount;
}

CString CCommands::GetFirstErrorLoadCmdSection()
{
    return m_FirstErrorLoadCmdSection;
}

