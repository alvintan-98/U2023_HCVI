// Options.cpp: implementation of the Options class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "fasim2.h"
#include "Options.h"

#ifdef DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif


#define LONG_F      256

#define CopyAbrToStr( s, n ) strcpy(s,#n)

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

Options::Options(const char* pszLogCfgFile)
{
    m_sCfgFileName = pszLogCfgFile;

    m_vecVarGroupName.push_back("Common configuration");
    m_vecVarGroupName.push_back("BgColor");
    m_vecVarGroupName.push_back("CharFormat");
    m_vecVarGroupName.push_back("Log Prefix Filters");
    m_vecVarGroupName.push_back("Log type Filter");
    m_vecVarGroupName.push_back("Log type Colors");

    read();
}

Options::~Options()
{
    if (m_bModified)
        write();
}


int Options::GetLogMaxSize()
{
    return m_log_Options.m_nLogMaxSize;
    m_bModified = true;
}

void Options::SetLogMaxSize(int nSize)
{
    m_log_Options.m_nLogMaxSize = nSize;
    m_bModified = true;
}

COLORREF Options::GetLogBgColor()
{
    return m_log_Options.m_crBgColor;
}

void Options::SetLogBgColor(COLORREF rValue)
{
    m_log_Options.m_crBgColor = rValue;
    m_bModified = true;
}

CHARFORMAT* Options::GetLogCharFormat()
{
    return &m_log_Options.m_CharFormat;
}

void Options::SetLogCharFormat(CHARFORMAT* pCharFormat)
{
    if (m_log_Options.m_CharFormat.cbSize == pCharFormat->cbSize)
        memcpy(&m_log_Options.m_CharFormat, pCharFormat, sizeof(CHARFORMAT));
    
    m_log_Options.m_CharFormat.dwMask = pCharFormat->dwMask;

    m_log_Options.m_CharFormat.yHeight = pCharFormat->yHeight;
    strcpy(m_log_Options.m_CharFormat.szFaceName, pCharFormat->szFaceName);

    m_log_Options.m_CharFormat.dwEffects = pCharFormat->dwEffects;

    m_bModified = true;
}

bool Options::GetLogPrefixFilter(LogPrefix eLogPrefix)
{
    unsigned int bLogPrefix = m_log_Options.m_uiPrefixFilters & (1 << eLogPrefix);

    return (bLogPrefix != 0);
};

void Options::SetLogPrefixFilter(LogPrefix eLogPrefix, bool bValue)
{
    unsigned int uiPrefix = (1 << eLogPrefix);
    if (bValue)
        m_log_Options.m_uiPrefixFilters |= uiPrefix;
    else
        m_log_Options.m_uiPrefixFilters &= ~uiPrefix;

    m_bModified = true;
};


bool Options::GetLogTypeFilter(LogType eLogType)
{
    switch (eLogType)
    {
    case Info:
        return m_log_Options.m_ltInfo.m_bFilter;
    case Warning:
        return m_log_Options.m_ltWarning.m_bFilter;
    case PrgError:
        return m_log_Options.m_ltPrgError.m_bFilter;
    case OtherError:
        return m_log_Options.m_ltOtherError.m_bFilter;
    case SysError:
        return m_log_Options.m_ltSysError.m_bFilter;
    case DiagL01:
        return m_log_Options.m_ltDiagL01.m_bFilter;
    case DiagL02:
        return m_log_Options.m_ltDiagL02.m_bFilter;
    case DiagL03:
        return m_log_Options.m_ltDiagL03.m_bFilter;
    case DiagL04:
        return m_log_Options.m_ltDiagL04.m_bFilter;
    case DiagL05:
        return m_log_Options.m_ltDiagL05.m_bFilter;
    case DiagL06:
        return m_log_Options.m_ltDiagL06.m_bFilter;
    case DiagL07:
        return m_log_Options.m_ltDiagL07.m_bFilter;
    case DiagL08:
        return m_log_Options.m_ltDiagL08.m_bFilter;
    case DiagL09:
        return m_log_Options.m_ltDiagL09.m_bFilter;
    case DiagL10:
        return m_log_Options.m_ltDiagL10.m_bFilter;
    case OtherLog:
        return m_log_Options.m_ltOtherLog.m_bFilter;
    default:
        return false;
    }
}

void Options::SetLogTypeFilter(LogType eLogType, bool bFilter)
{
    switch (eLogType)
    {
    case Info:
        m_log_Options.m_ltInfo.m_bFilter = bFilter;
    case Warning:
        m_log_Options.m_ltWarning.m_bFilter = bFilter;
    case PrgError:
        m_log_Options.m_ltPrgError.m_bFilter = bFilter;
    case OtherError:
        m_log_Options.m_ltOtherError.m_bFilter = bFilter;
    case SysError:
        m_log_Options.m_ltSysError.m_bFilter = bFilter;
    case DiagL01:
        m_log_Options.m_ltDiagL01.m_bFilter = bFilter;
    case DiagL02:
        m_log_Options.m_ltDiagL02.m_bFilter = bFilter;
    case DiagL03:
        m_log_Options.m_ltDiagL03.m_bFilter = bFilter;
    case DiagL04:
        m_log_Options.m_ltDiagL04.m_bFilter = bFilter;
    case DiagL05:
        m_log_Options.m_ltDiagL05.m_bFilter = bFilter;
    case DiagL06:
        m_log_Options.m_ltDiagL06.m_bFilter = bFilter;
    case DiagL07:
        m_log_Options.m_ltDiagL07.m_bFilter = bFilter;
    case DiagL08:
        m_log_Options.m_ltDiagL08.m_bFilter = bFilter;
    case DiagL09:
        m_log_Options.m_ltDiagL09.m_bFilter = bFilter;
    case DiagL10:
        m_log_Options.m_ltDiagL10.m_bFilter = bFilter;
    case OtherLog:
        m_log_Options.m_ltOtherLog.m_bFilter = bFilter;
    }

    m_bModified = true;
}


COLORREF Options::GetLogltColor(LogType eLogType)
{
    switch (eLogType)
    {
    case Info:
        return m_log_Options.m_ltInfo.m_crColor;
    case Warning:
        return m_log_Options.m_ltWarning.m_crColor;
    case PrgError:
        return m_log_Options.m_ltPrgError.m_crColor;
    case OtherError:
        return m_log_Options.m_ltOtherError.m_crColor;
    case SysError:
        return m_log_Options.m_ltSysError.m_crColor;
    case DiagL01:
        return m_log_Options.m_ltDiagL01.m_crColor;
    case DiagL02:
        return m_log_Options.m_ltDiagL02.m_crColor;
    case DiagL03:
        return m_log_Options.m_ltDiagL03.m_crColor;
    case DiagL04:
        return m_log_Options.m_ltDiagL04.m_crColor;
    case DiagL05:
        return m_log_Options.m_ltDiagL05.m_crColor;
    case DiagL06:
        return m_log_Options.m_ltDiagL06.m_crColor;
    case DiagL07:
        return m_log_Options.m_ltDiagL07.m_crColor;
    case DiagL08:
        return m_log_Options.m_ltDiagL08.m_crColor;
    case DiagL09:
        return m_log_Options.m_ltDiagL09.m_crColor;
    case DiagL10:
        return m_log_Options.m_ltDiagL10.m_crColor;
    case OtherLog:
        return m_log_Options.m_ltOtherLog.m_crColor;
    default:
        return 0;
    }
}


void Options::SetLogltColor(LogType eLogType, COLORREF rValue)
{
    switch (eLogType)
    {
    case Info:
        m_log_Options.m_ltInfo.m_crColor = rValue;
        break;
    case Warning:
        m_log_Options.m_ltWarning.m_crColor = rValue;
        break;
    case PrgError:
        m_log_Options.m_ltPrgError.m_crColor = rValue;
        break;
    case OtherError:
        m_log_Options.m_ltOtherError.m_crColor = rValue;
        break;
    case SysError:
        m_log_Options.m_ltSysError.m_crColor = rValue;
        break;
    case DiagL01:
        m_log_Options.m_ltDiagL01.m_crColor = rValue;
        break;
    case DiagL02:
        m_log_Options.m_ltDiagL02.m_crColor = rValue;
        break;
    case DiagL03:
        m_log_Options.m_ltDiagL03.m_crColor = rValue;
        break;
    case DiagL04:
        m_log_Options.m_ltDiagL04.m_crColor = rValue;
        break;
    case DiagL05:
        m_log_Options.m_ltDiagL05.m_crColor = rValue;
        break;
    case DiagL06:
        m_log_Options.m_ltDiagL06.m_crColor = rValue;
        break;
    case DiagL07:
        m_log_Options.m_ltDiagL07.m_crColor = rValue;
        break;
    case DiagL08:
        m_log_Options.m_ltDiagL08.m_crColor = rValue;
        break;
    case DiagL09:
        m_log_Options.m_ltDiagL09.m_crColor = rValue;
        break;
    case DiagL10:
        m_log_Options.m_ltDiagL10.m_crColor = rValue;
        break;
    case OtherLog:
        m_log_Options.m_ltOtherLog.m_crColor = rValue;
        break;
    }
    m_bModified = true;
}

void Options::SetLogltColorByDesc(CString szltDesc,COLORREF rValue)
{
    LogType ltKey = SimLogger::GetLogTypeByDesc((LPCTSTR)szltDesc);
    SetLogltColor(ltKey, rValue);
    m_bModified = true;
}

void Options::GetLogTypeDescs(CStringArray& arrStrings)
{
    arrStrings.Add(SimLogger::getLogTypeDesc(Info));
    arrStrings.Add(SimLogger::getLogTypeDesc(Warning));
    arrStrings.Add(SimLogger::getLogTypeDesc(PrgError));
    arrStrings.Add(SimLogger::getLogTypeDesc(OtherError));
    arrStrings.Add(SimLogger::getLogTypeDesc(SysError));

    arrStrings.Add(SimLogger::getLogTypeDesc(DiagL01));
    arrStrings.Add(SimLogger::getLogTypeDesc(DiagL02));
    arrStrings.Add(SimLogger::getLogTypeDesc(DiagL03));
    arrStrings.Add(SimLogger::getLogTypeDesc(DiagL04));
    arrStrings.Add(SimLogger::getLogTypeDesc(DiagL05));
    arrStrings.Add(SimLogger::getLogTypeDesc(DiagL06));
    arrStrings.Add(SimLogger::getLogTypeDesc(DiagL08));
    arrStrings.Add(SimLogger::getLogTypeDesc(DiagL09));
    arrStrings.Add(SimLogger::getLogTypeDesc(DiagL10));
    arrStrings.Add(SimLogger::getLogTypeDesc(OtherLog));
}



bool Options::IsModified()
{
    return m_bModified;
}

void Options::SetModifiedFlag(bool bModified /*= true*/)
{
    m_bModified = bModified;
}

void Options::SaveOptions()
{
    write();
    m_bModified = false;;
}


bool Options::isValidCfgFile()
{
    // get section names.
    char szReturnBuffer[1024 + 1];  // return buffer
    DWORD nSize = 1024;             // size of return buffer
    const char* pszFileName = m_sCfgFileName.c_str();
    DWORD dwChars = GetPrivateProfileSectionNames(szReturnBuffer, nSize,
        pszFileName);

    if (dwChars == 0)
    {
        // file is not found or has no section.
        return false;
    }
    else
    {
        int nSections = m_vecVarGroupName.size();
        for (int i = 0; i < nSections; i++)
        {
            bool bFound = false;
            const char* pszSectionName = m_vecVarGroupName[i].c_str();

            for (long j = 0; j < dwChars; )
            {
                const char* pszNextName = szReturnBuffer + j;
                if (strcmp(pszNextName, pszSectionName) == 0)
                {
                    bFound = true;
                    break;
                }

                j += strlen(pszNextName) + 1;
            }

            if (!bFound)
            {
                // pointed i-th section is not found.
                return false;
            }
        }
    }

    return true;
}


void Options::read()    //const char* pszFileName)//, const char* psect)
{
    const char* pszFileName = m_sCfgFileName.c_str();
    
    m_bModified = !isValidCfgFile();
   
    int iGr = 0;
    const char* pszVarGroupName = NULL;
    const char*& psect = pszVarGroupName;
    {   // Common configuration
        pszVarGroupName = m_vecVarGroupName[iGr++].c_str();
        Variable_GI var(pszVarGroupName, "LOG_MAX_SIZE", "64");
        var.load(pszFileName);
        m_log_Options.m_nLogMaxSize = var.m_nValue;
    }

    {   // [BgColor]
        pszVarGroupName = m_vecVarGroupName[iGr++].c_str();
        Variable_GH var(pszVarGroupName, "BGCOLOR", "0xffffff");
        var.load(pszFileName);
        m_log_Options.m_crBgColor = var.m_uiValue;
    }

    {   // [CharFormat]
        pszVarGroupName = m_vecVarGroupName[iGr++].c_str();
        Variable_GA varFName(pszVarGroupName, "FACENAME", "Courier New");
        varFName.load(pszFileName);
        strcpy(m_log_Options.m_CharFormat.szFaceName, varFName.m_sValue.c_str());

        Variable_GB varBold(pszVarGroupName, "BOLD", "0");
        varBold.load(pszFileName);
        if (varBold.m_bValue)
            m_log_Options.m_CharFormat.dwEffects |= CFE_BOLD;
        else
            m_log_Options.m_CharFormat.dwEffects &= (~CFE_BOLD);

        Variable_GB varItalic(pszVarGroupName, "ITALIC", "0");
        varItalic.load(pszFileName);
        if (varItalic.m_bValue)
            m_log_Options.m_CharFormat.dwEffects |= CFE_ITALIC;
        else
            m_log_Options.m_CharFormat.dwEffects &= (~CFE_ITALIC);

        Variable_GU varSize(pszVarGroupName, "SIZE", "10");
        varSize.load(pszFileName);
        m_log_Options.m_CharFormat.yHeight = varSize.m_uiValue * 20;
    }

    {   // [Log Prefix Filters]
        // get variable values of the "Log Prefix Filters" group.
        pszVarGroupName = m_vecVarGroupName[iGr++].c_str();
        Variable_GB varDate(pszVarGroupName, "Log_Date");
        varDate.load(pszFileName);
        SetLogPrefixFilter(Log_Date, varDate.m_bValue);

        Variable_GB varTime(pszVarGroupName, "Log_Time");
        varTime.load(pszFileName);
        SetLogPrefixFilter(Log_Time, varTime.m_bValue);

        Variable_GB varFrom(pszVarGroupName, "Log_From");
        varFrom.load(pszFileName);
        SetLogPrefixFilter(Log_From, varFrom.m_bValue);

        Variable_GB varType(pszVarGroupName, "Log_Type");
        varType.load(pszFileName);
        SetLogPrefixFilter(Log_Type, varType.m_bValue);
    }

    {   // [Log type Filter]
        // get variable values of the "Log type Filter" group.
        pszVarGroupName = m_vecVarGroupName[iGr++].c_str();
        Variable_GB varINFO(pszVarGroupName, "INFO_F");
        varINFO.load(pszFileName);
        m_log_Options.m_ltInfo.m_bFilter = varINFO.m_bValue;

        Variable_GB varWARN(pszVarGroupName, "WARN_F");
        varWARN.load(pszFileName);
        m_log_Options.m_ltWarning.m_bFilter = varWARN.m_bValue;

        Variable_GB varPERR(pszVarGroupName, "PERR_F");
        varPERR.load(pszFileName);
        m_log_Options.m_ltPrgError.m_bFilter = varPERR.m_bValue;

        Variable_GB varSERR(pszVarGroupName, "SERR_F");
        varSERR.load(pszFileName);
        m_log_Options.m_ltSysError.m_bFilter = varSERR.m_bValue;

        Variable_GB varOERR(pszVarGroupName, "OERR_F");
        varOERR.load(pszFileName);
        m_log_Options.m_ltOtherError.m_bFilter = varOERR.m_bValue;

        Variable_GB varDI01(pszVarGroupName, "DI01_F");
        varDI01.load(pszFileName);
        m_log_Options.m_ltDiagL01.m_bFilter = varDI01.m_bValue;

        Variable_GB varDI02(pszVarGroupName, "DI02_F");
        varDI02.load(pszFileName);
        m_log_Options.m_ltDiagL02.m_bFilter = varDI02.m_bValue;

        Variable_GB varDI03(pszVarGroupName, "DI03_F");
        varDI03.load(pszFileName);
        m_log_Options.m_ltDiagL03.m_bFilter = varDI03.m_bValue;

        Variable_GB varDI04(pszVarGroupName, "DI04_F");
        varDI04.load(pszFileName);
        m_log_Options.m_ltDiagL04.m_bFilter = varDI04.m_bValue;

        Variable_GB varDI05(pszVarGroupName, "DI05_F");
        varDI05.load(pszFileName);
        m_log_Options.m_ltDiagL05.m_bFilter = varDI05.m_bValue;

        Variable_GB varDI06(pszVarGroupName, "DI06_F");
        varDI06.load(pszFileName);
        m_log_Options.m_ltDiagL06.m_bFilter = varDI06.m_bValue;

        Variable_GB varDI07(pszVarGroupName, "DI07_F");
        varDI07.load(pszFileName);
        m_log_Options.m_ltDiagL07.m_bFilter = varDI07.m_bValue;

        Variable_GB varDI08(pszVarGroupName, "DI08_F");
        varDI08.load(pszFileName);
        m_log_Options.m_ltDiagL08.m_bFilter = varDI08.m_bValue;

        Variable_GB varDI09(pszVarGroupName, "DI09_F");
        varDI09.load(pszFileName);
        m_log_Options.m_ltDiagL09.m_bFilter = varDI09.m_bValue;

        Variable_GB varDI10(pszVarGroupName, "DI10_F");
        varDI10.load(pszFileName);
        m_log_Options.m_ltDiagL10.m_bFilter = varDI10.m_bValue;

        Variable_GB varOTHR(pszVarGroupName, "OTHR_F");
        varOTHR.load(pszFileName);
        m_log_Options.m_ltOtherLog.m_bFilter = varOTHR.m_bValue;
    }

    {   // [Log type Colors]
        // get variable values of the "Log type Colors" group.
        pszVarGroupName = m_vecVarGroupName[iGr++].c_str();

        Variable_GH varINFO(pszVarGroupName, "INFO_C", "0x000000");
        varINFO.load(pszFileName);
        m_log_Options.m_ltInfo.m_crColor = varINFO.m_uiValue;

        Variable_GH varWARN(pszVarGroupName, "WARN_C", "0x000000");
        varWARN.load(pszFileName);
        m_log_Options.m_ltWarning.m_crColor = varWARN.m_uiValue;

        Variable_GH varPERR(pszVarGroupName, "PERR_C", "0x0000ff");
        varPERR.load(pszFileName);
        m_log_Options.m_ltPrgError.m_crColor = varPERR.m_uiValue;

        Variable_GH varSERR(pszVarGroupName, "SERR_C", "0x0000ff");
        varSERR.load(pszFileName);
        m_log_Options.m_ltSysError.m_crColor = varSERR.m_uiValue;

        Variable_GH varOERR(pszVarGroupName, "OERR_C", "0x0000ff");
        varOERR.load(pszFileName);
        m_log_Options.m_ltOtherError.m_crColor = varOERR.m_uiValue;

        Variable_GH varDI01(pszVarGroupName, "DI01_C", "0x008000");
        varDI01.load(pszFileName);
        m_log_Options.m_ltDiagL01.m_crColor = varDI01.m_uiValue;

        Variable_GH varDI02(pszVarGroupName, "DI02_C", "0x008000");
        varDI02.load(pszFileName);
        m_log_Options.m_ltDiagL02.m_crColor = varDI02.m_uiValue;

        Variable_GH varDI03(pszVarGroupName, "DI03_C", "0x008000");
        varDI03.load(pszFileName);
        m_log_Options.m_ltDiagL03.m_crColor = varDI03.m_uiValue;

        Variable_GH varDI04(pszVarGroupName, "DI04_C", "0x008000");
        varDI04.load(pszFileName);
        m_log_Options.m_ltDiagL04.m_crColor = varDI04.m_uiValue;

        Variable_GH varDI05(pszVarGroupName, "DI05_C", "0x008000");
        varDI05.load(pszFileName);
        m_log_Options.m_ltDiagL05.m_crColor = varDI05.m_uiValue;

        Variable_GH varDI06(pszVarGroupName, "DI06_C", "0xff0000");
        varDI06.load(pszFileName);
        m_log_Options.m_ltDiagL06.m_crColor = varDI06.m_uiValue;

        Variable_GH varDI07(pszVarGroupName, "DI07_C", "0xff00ff");
        varDI07.load(pszFileName);
        m_log_Options.m_ltDiagL07.m_crColor = varDI07.m_uiValue;

        Variable_GH varDI08(pszVarGroupName, "DI08_C", "0x800000");
        varDI08.load(pszFileName);
        m_log_Options.m_ltDiagL08.m_crColor = varDI08.m_uiValue;

        Variable_GH varDI09(pszVarGroupName, "DI09_C", "0x800080");
        varDI09.load(pszFileName);
        m_log_Options.m_ltDiagL09.m_crColor = varDI09.m_uiValue;

        Variable_GH varDI10(pszVarGroupName, "DI10_C", "0x008000");
        varDI10.load(pszFileName);
        m_log_Options.m_ltDiagL10.m_crColor = varDI10.m_uiValue;

        Variable_GH varOTHR(pszVarGroupName, "OTHR_C", "0x008000");
        varOTHR.load(pszFileName);
        m_log_Options.m_ltOtherLog.m_crColor = varOTHR.m_uiValue;
    }

    if (m_bModified)
        write();
}       



void Options::write()   //const char* pszFileName)
{
    const char* pszFileName = m_sCfgFileName.c_str();

    int iGr = 0;
    const char* pszVarGroupName = NULL;
    const char*& psect = pszVarGroupName;
    {   // [Common configuration]
        pszVarGroupName = m_vecVarGroupName[iGr++].c_str();
        Variable_GI varSize(pszVarGroupName, "LOG_MAX_SIZE", "64");
        varSize.m_nValue = m_log_Options.m_nLogMaxSize;
        varSize.store(pszFileName);
    }

    {   // [BgColor]
        pszVarGroupName = m_vecVarGroupName[iGr++].c_str();
        Variable_GH varBgColor(pszVarGroupName, "BGCOLOR", "0xffffff");
        varBgColor.m_uiValue = m_log_Options.m_crBgColor;
        varBgColor.store(pszFileName);
    }

    {   // [CharFormat]
        pszVarGroupName = m_vecVarGroupName[iGr++].c_str();
        Variable_GA varFName(pszVarGroupName, "FACENAME", "Courier New");
        varFName.m_sValue = m_log_Options.m_CharFormat.szFaceName;
        varFName.store(pszFileName);

        Variable_GB varBold(pszVarGroupName, "BOLD");
        varBold.m_bValue = 
            ((m_log_Options.m_CharFormat.dwEffects & CFE_BOLD) == CFE_BOLD);
        varBold.store(pszFileName);
        
        Variable_GB varItalic(pszVarGroupName, "ITALIC");
        varItalic.m_bValue = 
            ((m_log_Options.m_CharFormat.dwEffects & CFE_BOLD) == CFE_BOLD);
        varItalic.store(pszFileName);

        Variable_GU varSize(pszVarGroupName, "SIZE", "10");
        varSize.m_uiValue = m_log_Options.m_CharFormat.yHeight / 20;
        varSize.store(pszFileName);
    }

    {   // [Log Prefix Filters]
        pszVarGroupName = m_vecVarGroupName[iGr++].c_str();
        Variable_GB varDate(pszVarGroupName, "Log_Date");
        varDate.m_bValue = GetLogPrefixFilter(Log_Date);
        varDate.store(pszFileName);

        Variable_GB varTime(pszVarGroupName, "Log_Time");
        varTime.m_bValue = GetLogPrefixFilter(Log_Time);
        varTime.store(pszFileName);

        Variable_GB varFrom(pszVarGroupName, "Log_From");
        varFrom.m_bValue = GetLogPrefixFilter(Log_From);
        varFrom.store(pszFileName);

        Variable_GB varType(pszVarGroupName, "Log_Type");
        varType.m_bValue = GetLogPrefixFilter(Log_Type);
        varType.store(pszFileName);
    }

    {   // [Log type Filter]
        pszVarGroupName = m_vecVarGroupName[iGr++].c_str();
        Variable_GB varINFO(pszVarGroupName, "INFO_F");
        varINFO.m_bValue = m_log_Options.m_ltInfo.m_bFilter;
        varINFO.store(pszFileName);

        Variable_GB varWARN(pszVarGroupName, "WARN_F");
        varWARN.m_bValue = m_log_Options.m_ltWarning.m_bFilter;
        varWARN.store(pszFileName);
        
        Variable_GB varPERR(pszVarGroupName, "PERR_F");
        varPERR.m_bValue = m_log_Options.m_ltPrgError.m_bFilter;
        varPERR.store(pszFileName);

        Variable_GB varSERR(pszVarGroupName, "SERR_F");
        varSERR.m_bValue = m_log_Options.m_ltSysError.m_bFilter;
        varSERR.store(pszFileName);

        Variable_GB varOERR(pszVarGroupName, "OERR_F");
        varOERR.m_bValue = m_log_Options.m_ltOtherError.m_bFilter;
        varOERR.store(pszFileName);

        Variable_GB varDI01(pszVarGroupName, "DI01_F");
        varDI01.m_bValue = m_log_Options.m_ltDiagL01.m_bFilter;
        varDI01.store(pszFileName);

        Variable_GB varDI02(pszVarGroupName, "DI02_F");
        varDI02.m_bValue = m_log_Options.m_ltDiagL02.m_bFilter;
        varDI02.store(pszFileName);

        Variable_GB varDI03(pszVarGroupName, "DI03_F");
        varDI03.m_bValue = m_log_Options.m_ltDiagL03.m_bFilter;
        varDI03.store(pszFileName);

        Variable_GB varDI04(pszVarGroupName, "DI04_F");
        varDI04.m_bValue = m_log_Options.m_ltDiagL04.m_bFilter;
        varDI04.store(pszFileName);

        Variable_GB varDI05(pszVarGroupName, "DI05_F");
        varDI05.m_bValue = m_log_Options.m_ltDiagL05.m_bFilter;
        varDI05.store(pszFileName);

        Variable_GB varDI06(pszVarGroupName, "DI06_F");
        varDI06.m_bValue = m_log_Options.m_ltDiagL06.m_bFilter;
        varDI06.store(pszFileName);

        Variable_GB varDI07(pszVarGroupName, "DI07_F");
        varDI07.m_bValue = m_log_Options.m_ltDiagL07.m_bFilter;
        varDI07.store(pszFileName);

        Variable_GB varDI08(pszVarGroupName, "DI08_F");
        varDI08.m_bValue = m_log_Options.m_ltDiagL08.m_bFilter;
        varDI08.store(pszFileName);

        Variable_GB varDI09(pszVarGroupName, "DI09_F");
        varDI09.m_bValue;m_log_Options.m_ltDiagL09.m_bFilter;
        varDI09.store(pszFileName);

        Variable_GB varDI10(pszVarGroupName, "DI10_F");
        varDI10.m_bValue = m_log_Options.m_ltDiagL10.m_bFilter;
        varDI10.store(pszFileName);

        Variable_GB varOTHR(pszVarGroupName, "OTHR_F");
        varOTHR.m_bValue = m_log_Options.m_ltOtherLog.m_bFilter;
        varOTHR.store(pszFileName);
    }

    {   // [Log type Colors]
        pszVarGroupName = m_vecVarGroupName[iGr++].c_str();

        Variable_GH varINFO(pszVarGroupName, "INFO_C", "0x000000");
        varINFO.m_uiValue = m_log_Options.m_ltInfo.m_crColor;
        varINFO.store(pszFileName);

        Variable_GH varWARN(pszVarGroupName, "WARN_C", "0x000000");
        varWARN.m_uiValue = m_log_Options.m_ltWarning.m_crColor;
        varWARN.store(pszFileName);

        Variable_GH varPERR(pszVarGroupName, "PERR_C", "0x0000ff");
        varPERR.m_uiValue = m_log_Options.m_ltPrgError.m_crColor;
        varPERR.store(pszFileName);

        Variable_GH varSERR(pszVarGroupName, "SERR_C", "0x0000ff");
        varSERR.m_uiValue = m_log_Options.m_ltSysError.m_crColor;
        varSERR.store(pszFileName);

        Variable_GH varOERR(pszVarGroupName, "OERR_C", "0x0000ff");
        varOERR.m_uiValue = m_log_Options.m_ltOtherError.m_crColor;
        varOERR.store(pszFileName);

        Variable_GH varDI01(pszVarGroupName, "DI01_C", "0x008000");
        varDI01.m_uiValue = m_log_Options.m_ltDiagL01.m_crColor;
        varDI01.store(pszFileName);
        
        Variable_GH varDI02(pszVarGroupName, "DI02_C", "0x008000");
        varDI02.m_uiValue = m_log_Options.m_ltDiagL02.m_crColor;
        varDI02.store(pszFileName);

        Variable_GH varDI03(pszVarGroupName, "DI03_C", "0x008000");
        varDI03.m_uiValue = m_log_Options.m_ltDiagL03.m_crColor;
        varDI03.store(pszFileName);

        Variable_GH varDI04(pszVarGroupName, "DI04_C", "0x008000");
        varDI04.m_uiValue = m_log_Options.m_ltDiagL04.m_crColor;
        varDI04.store(pszFileName);

        Variable_GH varDI05(pszVarGroupName, "DI05_C", "0x008000");
        varDI05.m_uiValue = m_log_Options.m_ltDiagL05.m_crColor;
        varDI05.store(pszFileName);

        Variable_GH varDI06(pszVarGroupName, "DI06_C", "0xff0000");
        varDI06.m_uiValue = m_log_Options.m_ltDiagL06.m_crColor;
        varDI06.store(pszFileName);

        Variable_GH varDI07(pszVarGroupName, "DI07_C", "0xff00ff");
        varDI07.m_uiValue = m_log_Options.m_ltDiagL07.m_crColor;
        varDI07.store(pszFileName);

        Variable_GH varDI08(pszVarGroupName, "DI08_C", "0x800000");
        varDI08.m_uiValue = m_log_Options.m_ltDiagL08.m_crColor;
        varDI08.store(pszFileName);

        Variable_GH varDI09(pszVarGroupName, "DI09_C", "0x800080");
        varDI09.m_uiValue = m_log_Options.m_ltDiagL09.m_crColor;
        varDI09.store(pszFileName);

        Variable_GH varDI10(pszVarGroupName, "DI10_C", "0x008000");
        varDI10.m_uiValue = m_log_Options.m_ltDiagL10.m_crColor;
        varDI10.store(pszFileName);

        Variable_GH varOTHR(pszVarGroupName, "OTHR_C", "0x008000");
        varOTHR.m_uiValue = m_log_Options.m_ltOtherLog.m_crColor;
        varOTHR.store(pszFileName);
    }

    m_bModified = false;
}       

