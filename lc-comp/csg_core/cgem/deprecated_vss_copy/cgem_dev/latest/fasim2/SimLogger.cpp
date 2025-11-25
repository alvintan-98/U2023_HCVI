//-----------------------------------------------------------------------------
//
//  Workfile:       SimLogger.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia 2004
//
//  Version:        1.0 $
//
//  Date:           10/5/2005 $
//
//  Author:         Victor Dallakyan $
//
//  Description:    Console logger $
//-----------------------------------------------------------------------------
//
//  Modification history: $
//
//  Date:           10/5/2005 $
//  Author:         Victor Dallakyan $
//  Comment:        Initial submission $
//-----------------------------------------------------------------------------

#include "StdAfx.h"
#include "SimLogger.h"

//#define LOGDATE     0x00000001
//#define LOGTIME     0x00000002
//#define LOGFROM     0x00000004
//#define LOGTYPE     0x00000008


#define LONG_F      256


//SimLogger::SimLogger(const char* pszFileName) : Logger()
SimLogger::SimLogger() : Logger()
{
    // default filter values
    m_uiPrefixFilters = 0; //LOGDATE | LOGTIME | LOGFROM | LOGTYPE | LOGMSG;
}

    
SimLogger::~SimLogger()
{
}

//  protected   //
bool SimLogger::output(prm& logData)
{
    prm* plogData = new prm;
    
    plogData->pLogger = this;

    plogData->szDateTime[0] = '\0';
    if (!(isPrefixFiltered(Log_Date) || isPrefixFiltered(Log_Time)))
    {
        strcpy(plogData->szDateTime, logData.szDateTime);
    }
    else if (!isPrefixFiltered(Log_Date))//(m_uiPrefix & LOGDATE) == LOGDATE)
    {
        char* pszBlank = strchr(logData.szDateTime, ' ');
        int nDateLength = pszBlank - logData.szDateTime + 1; // with blank
        strncpy(plogData->szDateTime, logData.szDateTime, nDateLength);
        plogData->szDateTime[nDateLength] = '\0';
    }
    else if (!isPrefixFiltered(Log_Time))//(m_uiPrefix & LOGTIME) == LOGTIME)
    {
        char* pszBlank = strchr(logData.szDateTime, ' ');
        strcpy(plogData->szDateTime, pszBlank + 1); // from time
    }

    if (!isPrefixFiltered(Log_From))
    {
        plogData->sFrom = logData.sFrom;
    }

    if (!isPrefixFiltered(Log_Type))//(m_uiPrefix & LOGTYPE) == LOGTYPE)
    {
        plogData->type = logData.type;
    }

//    strcpy(plogData->szDateTime, logData.szDateTime);
//    plogData->sFrom = logData.sFrom;
//    plogData->type = logData.type;
    plogData->sMsg = logData.sMsg;
    
    // post message to ChildFrm   
    m_pWnd->PostMessage(WM_ADD_TO_EQ_LOG,(WPARAM)plogData, (LPARAM)0);

    return true;
}

//  public; static
LogType SimLogger::GetLogTypeByDesc(const char* pDesc)
{
    return Logger::getLogTypeByDesc(pDesc);
}


bool SimLogger::EnableLogTypeFilter(LogType lt, bool bFilter/*= true*/)
{
    bool bResult = false;
    if (bFilter)
        bResult = addFilter(lt);
    else
        bResult = removeFilter(lt);

    return bResult;
}

bool SimLogger::EnableLogPrefixFilter(LogPrefix lp,
                                      bool bPrefixFilter/*= true*/)
{
    bool bResult = false;
    if (bPrefixFilter)
    {
        m_uiPrefixFilters |= (1 << (int)lp);
        bResult = true;
    }
    else
    {
        m_uiPrefixFilters &= ~(1 << (int)lp);
        bResult = true;
    }

    return bResult;
}

bool SimLogger::isPrefixFiltered(LogPrefix prefix)
{
    bool bRet = false;
    int mm = (1 << (int)prefix);
    if (m_uiPrefixFilters & (1 << (int)prefix))
        bRet = true;

    return bRet;
}


//int SimLogger::GetLogMaxSize()
//{
//    return m_log_Options.m_nLogMaxSize;
//}
//
//void SimLogger::SetLogMaxSize(int nSize)
//{
//    m_log_Options.m_nLogMaxSize = nSize;
//}
//
//COLORREF SimLogger::GetLogBgColor()
//{
//    return m_log_Options.m_crBgColor;
//}
//
//void SimLogger::SetLogBgColor(COLORREF rValue)
//{
//    m_log_Options.m_crBgColor = rValue;
//    //m_ModFlag = true;
//}

//bool SimLogger::GetLogPrefixFilter(LogPrefix eLogPrefix)
//{
//    unsigned int bLogPrefix = m_log_Options.m_uiPrefixFilters & (1 << eLogPrefix);
//
//    return (bLogPrefix != 0);
//};
//
//void SimLogger::SetLogPrefixFilter(LogPrefix eLogPrefix, bool bValue)
//{
//    unsigned int uiPrefix = (1 << eLogPrefix);
//    if (bValue)
//        m_log_Options.m_uiPrefixFilters |= uiPrefix;
//    else
//        m_log_Options.m_uiPrefixFilters &= ~uiPrefix;
//
//    m_ModFlag = true;
//};
//

CHARFORMAT* SimLogger::GetLogCharFormat()
{
    return &(m_log_Options.m_CharFormat);
}

void SimLogger::SetLogCharFormat(CHARFORMAT* pCharFormat)
{
    if (m_log_Options.m_CharFormat.cbSize == pCharFormat->cbSize)
        memcpy(&m_log_Options.m_CharFormat, pCharFormat, sizeof(CHARFORMAT));
    
    m_log_Options.m_CharFormat.dwMask = pCharFormat->dwMask;

    m_log_Options.m_CharFormat.yHeight = pCharFormat->yHeight;
    strcpy(m_log_Options.m_CharFormat.szFaceName, pCharFormat->szFaceName);

    m_log_Options.m_CharFormat.dwEffects = pCharFormat->dwEffects;
    m_ModFlag = true;
}

bool SimLogger::GetLogTypeFilter(LogType eLogType)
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

void SimLogger::SetLogTypeFilter(LogType eLogType, bool bFilter)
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

    m_ModFlag = true;
}


//COLORREF SimLogger::GetLogltColor(LogType eLogType)
//{
//    switch (eLogType)
//    {
//    case Info:
//        return m_log_Options.m_ltInfo.m_crColor;
//    case Warning:
//        return m_log_Options.m_ltWarning.m_crColor;
//    case PrgError:
//        return m_log_Options.m_ltPrgError.m_crColor;
//    case OtherError:
//        return m_log_Options.m_ltOtherError.m_crColor;
//    case SysError:
//        return m_log_Options.m_ltSysError.m_crColor;
//    case DiagL01:
//        return m_log_Options.m_ltDiagL01.m_crColor;
//    case DiagL02:
//        return m_log_Options.m_ltDiagL02.m_crColor;
//    case DiagL03:
//        return m_log_Options.m_ltDiagL03.m_crColor;
//    case DiagL04:
//        return m_log_Options.m_ltDiagL04.m_crColor;
//    case DiagL05:
//        return m_log_Options.m_ltDiagL05.m_crColor;
//    case DiagL06:
//        return m_log_Options.m_ltDiagL06.m_crColor;
//    case DiagL07:
//        return m_log_Options.m_ltDiagL07.m_crColor;
//    case DiagL08:
//        return m_log_Options.m_ltDiagL08.m_crColor;
//    case DiagL09:
//        return m_log_Options.m_ltDiagL09.m_crColor;
//    case DiagL10:
//        return m_log_Options.m_ltDiagL10.m_crColor;
//    case OtherLog:
//        return m_log_Options.m_ltOtherLog.m_crColor;
//    default:
//        return 0;
//    }
//}
//
//void SimLogger::SetLogltColor(LogType eLogType, COLORREF rValue)
//{
//    switch (eLogType)
//    {
//    case Info:
//        m_log_Options.m_ltInfo.m_crColor = rValue;
//        break;
//    case Warning:
//        m_log_Options.m_ltWarning.m_crColor = rValue;
//        break;
//    case PrgError:
//        m_log_Options.m_ltPrgError.m_crColor = rValue;
//        break;
//    case OtherError:
//        m_log_Options.m_ltOtherError.m_crColor = rValue;
//        break;
//    case SysError:
//        m_log_Options.m_ltSysError.m_crColor = rValue;
//        break;
//    case DiagL01:
//        m_log_Options.m_ltDiagL01.m_crColor = rValue;
//        break;
//    case DiagL02:
//        m_log_Options.m_ltDiagL02.m_crColor = rValue;
//        break;
//    case DiagL03:
//        m_log_Options.m_ltDiagL03.m_crColor = rValue;
//        break;
//    case DiagL04:
//        m_log_Options.m_ltDiagL04.m_crColor = rValue;
//        break;
//    case DiagL05:
//        m_log_Options.m_ltDiagL05.m_crColor = rValue;
//        break;
//    case DiagL06:
//        m_log_Options.m_ltDiagL06.m_crColor = rValue;
//        break;
//    case DiagL07:
//        m_log_Options.m_ltDiagL07.m_crColor = rValue;
//        break;
//    case DiagL08:
//        m_log_Options.m_ltDiagL08.m_crColor = rValue;
//        break;
//    case DiagL09:
//        m_log_Options.m_ltDiagL09.m_crColor = rValue;
//        break;
//    case DiagL10:
//        m_log_Options.m_ltDiagL10.m_crColor = rValue;
//        break;
//    case OtherLog:
//        m_log_Options.m_ltOtherLog.m_crColor = rValue;
//        break;
//    }
//    m_ModFlag = true;
//}
//

//void SimLogger::SetLogltColorByDesc(CString szltDesc,COLORREF rValue)
//{
//    LogType ltKey = SimLogger::GetLogTypeByDesc((LPCTSTR)szltDesc);
//    SetLogltColor(ltKey, rValue);
//    m_ModFlag = true;
//}
//
//void SimLogger::GetLogTypeDescs(CStringArray& arrStrings)
//{
//    arrStrings.Add(SimLogger::getLogTypeDesc(Info));
//    arrStrings.Add(SimLogger::getLogTypeDesc(Warning));
//    arrStrings.Add(SimLogger::getLogTypeDesc(PrgError));
//    arrStrings.Add(SimLogger::getLogTypeDesc(OtherError));
//    arrStrings.Add(SimLogger::getLogTypeDesc(SysError));
//
//    arrStrings.Add(SimLogger::getLogTypeDesc(DiagL01));
//    arrStrings.Add(SimLogger::getLogTypeDesc(DiagL02));
//    arrStrings.Add(SimLogger::getLogTypeDesc(DiagL03));
//    arrStrings.Add(SimLogger::getLogTypeDesc(DiagL04));
//    arrStrings.Add(SimLogger::getLogTypeDesc(DiagL05));
//    arrStrings.Add(SimLogger::getLogTypeDesc(DiagL06));
//    arrStrings.Add(SimLogger::getLogTypeDesc(DiagL08));
//    arrStrings.Add(SimLogger::getLogTypeDesc(DiagL09));
//    arrStrings.Add(SimLogger::getLogTypeDesc(DiagL10));
//    arrStrings.Add(SimLogger::getLogTypeDesc(OtherLog));
//}
//



/*
bool SimLogger::IsModified()
{
    return m_ModFlag;
}

void SimLogger::SetModifiedFlag(bool bModified / *= true* /)
{
    m_ModFlag = bModified;
}


void SimLogger::readLogCfg()    //const char* pszFileName)//, const char* psect)
{
    const char* pszFileName = m_sCfgFileName.c_str();
    const char* pszVarGroupName = NULL;
    const char*& psect = pszVarGroupName;
    {   // Common configuration
        pszVarGroupName = "Common configuration";
        Variable var(pszVarGroupName, "LOG_MAX_SIZE", VT_GI, "65");  
        loadVarValue(pszFileName, psect, var);
        m_log_Options.m_nLogMaxSize = var.m_nValue;
    }

    {   // [BgColor]
        pszVarGroupName = "BgColor";
        Variable var(pszVarGroupName, "BGCOLOR", VT_GH, "0xffffff");
        loadVarValue(pszFileName, psect, var);
        m_log_Options.m_crBgColor = var.m_uiValue;
    }

    {   // [CharFormat]
        pszVarGroupName = "CharFormat";
        Variable varFName(pszVarGroupName, "FACENAME", VT_GA, "Courier New");
        loadVarValue(pszFileName, psect, varFName);
        strcpy(m_log_Options.m_CharFormat.szFaceName, varFName.m_sValue.c_str());

        Variable varBold(pszVarGroupName, "BOLD", VT_GB, "0");
        loadVarValue(pszFileName, psect, varBold);
        if (varBold.m_bValue)
            m_log_Options.m_CharFormat.dwEffects |= CFE_BOLD;
        else
            m_log_Options.m_CharFormat.dwEffects &= (~CFE_BOLD);


        Variable varItalic(pszVarGroupName, "ITALIC", VT_GB, "0");
        loadVarValue(pszFileName, psect, varItalic);
        if (varItalic.m_bValue)
            m_log_Options.m_CharFormat.dwEffects |= CFE_ITALIC;
        else
            m_log_Options.m_CharFormat.dwEffects &= (~CFE_ITALIC);

        Variable varSize(pszVarGroupName, "SIZE", VT_GU, "10");
        loadVarValue(pszFileName, psect, varSize);
        m_log_Options.m_CharFormat.yHeight = varSize.m_uiValue * 20;
    }

    {   // [Log Prefix Filters]
        pszVarGroupName = "Log Prefix Filters";
        Variable varDate(pszVarGroupName, "Log_Date", VT_GB, "0");
        loadVarValue(pszFileName, psect, varDate);
        SetLogPrefixFilter(Log_Date, varDate.m_bValue);

        Variable varTime(pszVarGroupName, "Log_Time", VT_GB, "0");
        loadVarValue(pszFileName, psect, varTime);
        SetLogPrefixFilter(Log_Time, varTime.m_bValue);

        Variable varFrom(pszVarGroupName, "Log_From", VT_GB, "0");
        loadVarValue(pszFileName, psect, varFrom);
        SetLogPrefixFilter(Log_From, varFrom.m_bValue);

        Variable varType(pszVarGroupName, "Log_Type", VT_GB, "0");
        loadVarValue(pszFileName, psect, varType);
        SetLogPrefixFilter(Log_Type, varType.m_bValue);
    }

    {   // [Log type Filter]
        pszVarGroupName = "Log type Filter";
        {
        Variable var(pszVarGroupName , "INFO_F", VT_GB, "0");
        loadVarValue(pszFileName, psect, var);
        m_log_Options.m_ltInfo.m_bFilter = var.m_bValue;
        }
        {
        Variable var(pszVarGroupName , "WARN_F", VT_GB, "0");
        loadVarValue(pszFileName, psect, var);
        m_log_Options.m_ltWarning.m_bFilter = var.m_bValue;
        }
        {
        Variable var(pszVarGroupName , "PERR_F", VT_GB, "0");
        loadVarValue(pszFileName, psect, var);
        m_log_Options.m_ltPrgError.m_bFilter = var.m_bValue;
        }
        {
        Variable var(pszVarGroupName , "SERR_F", VT_GB, "0");
        loadVarValue(pszFileName, psect, var);
        m_log_Options.m_ltSysError.m_bFilter = var.m_bValue;
        }
        {
        Variable var(pszVarGroupName , "OERR_F", VT_GB, "0");
        loadVarValue(pszFileName, psect, var);
        m_log_Options.m_ltOtherError.m_bFilter = var.m_bValue;
        }
        {
        Variable var(pszVarGroupName , "DI01_F", VT_GB, "0");
        loadVarValue(pszFileName, psect, var);
        m_log_Options.m_ltDiagL01.m_bFilter = var.m_bValue;
        }
        {
        Variable var(pszVarGroupName , "DI02_F", VT_GB, "0");
        loadVarValue(pszFileName, psect, var);
        m_log_Options.m_ltDiagL02.m_bFilter = var.m_bValue;
        }
        {
        Variable var(pszVarGroupName , "DI03_F", VT_GB, "0");
        loadVarValue(pszFileName, psect, var);
        m_log_Options.m_ltDiagL03.m_bFilter = var.m_bValue;
        }
        {
        Variable var(pszVarGroupName , "DI04_F", VT_GB, "0");
        loadVarValue(pszFileName, psect, var);
        m_log_Options.m_ltDiagL04.m_bFilter = var.m_bValue;
        }
        {
        Variable var(pszVarGroupName , "DI05_F", VT_GB, "0");
        loadVarValue(pszFileName, psect, var);
        m_log_Options.m_ltDiagL05.m_bFilter = var.m_bValue;
        }
        {
        Variable var(pszVarGroupName , "DI06_F", VT_GB, "0");
        loadVarValue(pszFileName, psect, var);
        m_log_Options.m_ltDiagL06.m_bFilter = var.m_bValue;
        }
        {
        Variable var(pszVarGroupName , "DI07_F", VT_GB, "0");
        loadVarValue(pszFileName, psect, var);
        m_log_Options.m_ltDiagL07.m_bFilter = var.m_bValue;
        }
        {
        Variable var(pszVarGroupName , "DI08_F", VT_GB, "0");
        loadVarValue(pszFileName, psect, var);
        m_log_Options.m_ltDiagL08.m_bFilter = var.m_bValue;
        }
        {
        Variable var(pszVarGroupName , "DI09_F", VT_GB, "0");
        loadVarValue(pszFileName, psect, var);
        m_log_Options.m_ltDiagL09.m_bFilter = var.m_bValue;
        }
        {
        Variable var(pszVarGroupName , "DI10_F", VT_GB, "0");
        loadVarValue(pszFileName, psect, var);
        m_log_Options.m_ltDiagL10.m_bFilter = var.m_bValue;
        }
        {
        Variable var(pszVarGroupName , "OTHR_F", VT_GB, "0");
        loadVarValue(pszFileName, psect, var);
        m_log_Options.m_ltOtherLog.m_bFilter = var.m_bValue;
        }
    }

    {   // [Log type Colors]
        pszVarGroupName = "Log type Colors";
        {
        Variable var(pszVarGroupName , "INFO_C", VT_GH, "0x000000");
        loadVarValue(pszFileName, psect, var);
        m_log_Options.m_ltInfo.m_crColor = var.m_uiValue;
        }
        {
        Variable var(pszVarGroupName , "WARN_C", VT_GH, "0x008000");
        loadVarValue(pszFileName, psect, var);
        m_log_Options.m_ltWarning.m_crColor = var.m_uiValue;
        }
        {
        Variable var(pszVarGroupName , "PERR_C", VT_GH, "0x0000ff");
        loadVarValue(pszFileName, psect, var);
        m_log_Options.m_ltPrgError.m_crColor = var.m_uiValue;
        }
        {
        Variable var(pszVarGroupName , "SERR_C", VT_GH, "0x0000ff");
        loadVarValue(pszFileName, psect, var);
        m_log_Options.m_ltSysError.m_crColor = var.m_uiValue;
        }
        {
        Variable var(pszVarGroupName , "OERR_C", VT_GH, "0x0000ff");
        loadVarValue(pszFileName, psect, var);
        m_log_Options.m_ltOtherError.m_crColor = var.m_uiValue;
        }
        {
        Variable var(pszVarGroupName , "DI01_C", VT_GH, "0x008000");
        loadVarValue(pszFileName, psect, var);
        m_log_Options.m_ltDiagL01.m_crColor = var.m_uiValue;
        }
        {
        Variable var(pszVarGroupName , "DI02_C", VT_GH, "0x008000");
        loadVarValue(pszFileName, psect, var);
        m_log_Options.m_ltDiagL02.m_crColor = var.m_uiValue;
        }
        {
        Variable var(pszVarGroupName , "DI03_C", VT_GH, "0x008000");
        loadVarValue(pszFileName, psect, var);
        m_log_Options.m_ltDiagL03.m_crColor = var.m_uiValue;
        }
        {
        Variable var(pszVarGroupName , "DI04_C", VT_GH, "0x008000");
        loadVarValue(pszFileName, psect, var);
        m_log_Options.m_ltDiagL04.m_crColor = var.m_uiValue;
        }
        {
        Variable var(pszVarGroupName , "DI05_C", VT_GH, "0x008000");
        loadVarValue(pszFileName, psect, var);
        m_log_Options.m_ltDiagL05.m_crColor = var.m_uiValue;
        }
        {
        Variable var(pszVarGroupName , "DI06_C", VT_GH, "0xff0000");
        loadVarValue(pszFileName, psect, var);
        m_log_Options.m_ltDiagL06.m_crColor = var.m_uiValue;
        }
        {
        Variable var(pszVarGroupName , "DI07_C", VT_GH, "0xff00ff");
        loadVarValue(pszFileName, psect, var);
        m_log_Options.m_ltDiagL07.m_crColor = var.m_uiValue;
        }
        {
        Variable var(pszVarGroupName , "DI08_C", VT_GH, "0x800000");
        loadVarValue(pszFileName, psect, var);
        m_log_Options.m_ltDiagL08.m_crColor = var.m_uiValue;
        }
        {
        Variable var(pszVarGroupName , "DI09_C", VT_GH, "0x800080");
        loadVarValue(pszFileName, psect, var);
        m_log_Options.m_ltDiagL09.m_crColor = var.m_uiValue;
        }
        {
        Variable var(pszVarGroupName , "DI10_C", VT_GH, "0x008000");
        loadVarValue(pszFileName, psect, var);
        m_log_Options.m_ltDiagL10.m_crColor = var.m_uiValue;
        }
        {
        Variable var(pszVarGroupName , "OTHR_C", VT_GH, "0x008000");
        loadVarValue(pszFileName, psect, var);
        m_log_Options.m_ltOtherLog.m_crColor = var.m_uiValue;
        }
    }
}       


void SimLogger::loadVarValue(const char* pszFileName, const char* psect, Variable& var)
{
    char szValue[LONG_F + 1];
    const char* pszVarName = var.m_sName.c_str();
    const char* pszDefault = var.m_sDefaultValue.c_str();
    int nDefault = atoi(pszDefault);
    switch (var.m_varType)
    {
    case VT_GB:
        var.m_uiValue = GetPrivateProfileInt(psect, pszVarName, nDefault, pszFileName);
        var.m_bValue = (var.m_uiValue > 0);
        break;
    case VT_GA:
        GetPrivateProfileString(psect, pszVarName, pszDefault, szValue, LONG_F, pszFileName);
        var.m_sValue = szValue;
        break;
    case VT_GI:
        var.m_nValue = GetPrivateProfileInt(psect, pszVarName, nDefault , pszFileName);
        break;
    case VT_GF:
        GetPrivateProfileString(psect, pszVarName, pszDefault, szValue, LONG_F, pszFileName);
        sscanf(szValue, "f", &var.m_dValue);
        break;
    case VT_GU:
        var.m_uiValue = GetPrivateProfileInt(psect, pszVarName, nDefault, pszFileName);
        break;
    case VT_GH:
        GetPrivateProfileString(psect, pszVarName, pszDefault, szValue, LONG_F, pszFileName);
        {
           unsigned long ulColor = 0;
           sscanf(szValue, "%x", &ulColor);
           var.m_uiValue  = (COLORREF)ulColor;
        }
        break;
    }
}


void SimLogger::writeLogCfg()   //const char* pszFileName)
{
    const char* pszFileName = m_sCfgFileName.c_str();
    const char* pszVarGroupName = NULL;
    const char*& psect = pszVarGroupName;
    {   // [Common configuration]
        pszVarGroupName = "Common configuration";
        Variable var(pszVarGroupName, "LOG_MAX_SIZE", VT_GI, "65"); 
        var.m_nValue = m_log_Options.m_nLogMaxSize;
        storeVarValue(pszFileName, psect, var);
    }

    {   // [BgColor]
        pszVarGroupName = "BgColor";
        Variable var(pszVarGroupName, "BGCOLOR", VT_GH, "0xffffff");
        var.m_uiValue = m_log_Options.m_crBgColor;
        storeVarValue(pszFileName, psect, var);
    }

    {   // [CharFormat]
        pszVarGroupName = "CharFormat";
        Variable varFName(pszVarGroupName, "FACENAME", VT_GA, "Courier New");
        varFName.m_sValue = m_log_Options.m_CharFormat.szFaceName;
        storeVarValue(pszFileName, psect, varFName);

        Variable varBold(pszVarGroupName, "BOLD", VT_GB, "0");
        varBold.m_bValue = 
            ((m_log_Options.m_CharFormat.dwEffects & CFE_BOLD) == CFE_BOLD);
        storeVarValue(pszFileName, psect, varBold);
        
        Variable varItalic(pszVarGroupName, "ITALIC", VT_GB, "0");
        varItalic.m_bValue = 
            ((m_log_Options.m_CharFormat.dwEffects & CFE_ITALIC) == CFE_ITALIC);
        storeVarValue(pszFileName, psect, varItalic);

        Variable varSize(pszVarGroupName, "SIZE", VT_GU, "10");
        varSize.m_uiValue = m_log_Options.m_CharFormat.yHeight / 20;
        storeVarValue(pszFileName, psect, varSize);
    }

    {   // [Log Prefix Filters]
        pszVarGroupName = "Log Prefix Filters";
        Variable varDate(pszVarGroupName, "Log_Date", VT_GB, "1");
        varDate.m_bValue = GetLogPrefixFilter(Log_Date);
        storeVarValue(pszFileName, psect, varDate);

        Variable varTime(pszVarGroupName, "Log_Time", VT_GB, "1");
        varTime.m_bValue = GetLogPrefixFilter(Log_Time);
        storeVarValue(pszFileName, psect, varTime);

        Variable varFrom(pszVarGroupName, "Log_From", VT_GB, "1");
        varFrom.m_bValue = GetLogPrefixFilter(Log_From);
        storeVarValue(pszFileName, psect, varFrom);

        Variable varType(pszVarGroupName, "Log_Type", VT_GB, "1");
        varType.m_bValue = GetLogPrefixFilter(Log_Type);
        storeVarValue(pszFileName, psect, varType);
    }

    {   // [Log type Filter]
        pszVarGroupName = "Log type Filter";
        {
        Variable var(pszVarGroupName , "INFO_F", VT_GB, "0");
        var.m_bValue = m_log_Options.m_ltInfo.m_bFilter;
        storeVarValue(pszFileName, psect, var);
        }
        {
        Variable var(pszVarGroupName , "WARN_F", VT_GB, "0");
        var.m_bValue = m_log_Options.m_ltWarning.m_bFilter;
        storeVarValue(pszFileName, psect, var);
        
        }
        {
        Variable var(pszVarGroupName , "PERR_F", VT_GB, "0");
        var.m_bValue = m_log_Options.m_ltPrgError.m_bFilter;
        storeVarValue(pszFileName, psect, var);
        }
        {
        Variable var(pszVarGroupName , "SERR_F", VT_GB, "0");
        var.m_bValue = m_log_Options.m_ltSysError.m_bFilter;
        storeVarValue(pszFileName, psect, var);
        }
        {
        Variable var(pszVarGroupName , "OERR_F", VT_GB, "0");
        var.m_bValue = m_log_Options.m_ltOtherError.m_bFilter;
        storeVarValue(pszFileName, psect, var);
        }
        {
        Variable var(pszVarGroupName , "DI01_F", VT_GB, "0");
        var.m_bValue = m_log_Options.m_ltDiagL01.m_bFilter;
        storeVarValue(pszFileName, psect, var);
        }
        {
        Variable var(pszVarGroupName , "DI02_F", VT_GB, "0");
        var.m_bValue = m_log_Options.m_ltDiagL02.m_bFilter;
        storeVarValue(pszFileName, psect, var);
        }
        {
        Variable var(pszVarGroupName , "DI03_F", VT_GB, "0");
        var.m_bValue = m_log_Options.m_ltDiagL03.m_bFilter;
        storeVarValue(pszFileName, psect, var);
        }
        {
        Variable var(pszVarGroupName , "DI04_F", VT_GB, "0");
        var.m_bValue = m_log_Options.m_ltDiagL04.m_bFilter;
        storeVarValue(pszFileName, psect, var);
        }
        {
        Variable var(pszVarGroupName , "DI05_F", VT_GB, "0");
        var.m_bValue = m_log_Options.m_ltDiagL05.m_bFilter;
        storeVarValue(pszFileName, psect, var);
        }
        {
        Variable var(pszVarGroupName , "DI06_F", VT_GB, "0");
        var.m_bValue = m_log_Options.m_ltDiagL06.m_bFilter;
        storeVarValue(pszFileName, psect, var);
        }
        {
        Variable var(pszVarGroupName , "DI07_F", VT_GB, "0");
        var.m_bValue = m_log_Options.m_ltDiagL07.m_bFilter;
        storeVarValue(pszFileName, psect, var);
        }
        {
        Variable var(pszVarGroupName , "DI08_F", VT_GB, "0");
        var.m_bValue = m_log_Options.m_ltDiagL08.m_bFilter;
        storeVarValue(pszFileName, psect, var);
        }
        {
        Variable var(pszVarGroupName , "DI09_F", VT_GB, "0");
        var.m_bValue;m_log_Options.m_ltDiagL09.m_bFilter;
        storeVarValue(pszFileName, psect, var);
        }
        {
        Variable var(pszVarGroupName , "DI10_F", VT_GB, "0");
        var.m_bValue = m_log_Options.m_ltDiagL10.m_bFilter;
        storeVarValue(pszFileName, psect, var);
        }
        {
        Variable var(pszVarGroupName , "OTHR_F", VT_GB, "0");
        var.m_bValue = m_log_Options.m_ltOtherLog.m_bFilter;
        storeVarValue(pszFileName, psect, var);
        }
    }

    {   // [Log type Colors]
        pszVarGroupName = "Log type Colors";
        {
        Variable var(pszVarGroupName , "INFO_C", VT_GH, "0x000000");
        var.m_uiValue = m_log_Options.m_ltInfo.m_crColor;
        storeVarValue(pszFileName, psect, var);
        }
        {
        Variable var(pszVarGroupName , "WARN_C", VT_GH, "0x008000");
        var.m_uiValue = m_log_Options.m_ltWarning.m_crColor;
        storeVarValue(pszFileName, psect, var);
        }
        {
        Variable var(pszVarGroupName , "PERR_C", VT_GH, "0x0000ff");
        var.m_uiValue = m_log_Options.m_ltPrgError.m_crColor;
        storeVarValue(pszFileName, psect, var);
        }
        {
        Variable var(pszVarGroupName , "SERR_C", VT_GH, "0x0000ff");
        var.m_uiValue = m_log_Options.m_ltSysError.m_crColor;
        storeVarValue(pszFileName, psect, var);
        }
        {
        Variable var(pszVarGroupName , "OERR_C", VT_GH, "0x0000ff");
        var.m_uiValue = m_log_Options.m_ltOtherError.m_crColor;
        storeVarValue(pszFileName, psect, var);
        }
        {
        Variable var(pszVarGroupName , "DI01_C", VT_GH, "0x008000");
        var.m_uiValue = m_log_Options.m_ltDiagL01.m_crColor;
        storeVarValue(pszFileName, psect, var);
        }
        {
        Variable var(pszVarGroupName , "DI02_C", VT_GH, "0x008000");
        var.m_uiValue = m_log_Options.m_ltDiagL02.m_crColor;
        storeVarValue(pszFileName, psect, var);
        }
        {
        Variable var(pszVarGroupName , "DI03_C", VT_GH, "0x008000");
        var.m_uiValue = m_log_Options.m_ltDiagL03.m_crColor;
        storeVarValue(pszFileName, psect, var);
        }
        {
        Variable var(pszVarGroupName , "DI04_C", VT_GH, "0x008000");
        var.m_uiValue = m_log_Options.m_ltDiagL04.m_crColor;
        storeVarValue(pszFileName, psect, var);
        }
        {
        Variable var(pszVarGroupName , "DI05_C", VT_GH, "0x008000");
        var.m_uiValue = m_log_Options.m_ltDiagL05.m_crColor;
        storeVarValue(pszFileName, psect, var);
        }
        {
        Variable var(pszVarGroupName , "DI06_C", VT_GH, "0xff0000");
        var.m_uiValue = m_log_Options.m_ltDiagL06.m_crColor;
        storeVarValue(pszFileName, psect, var);
        }
        {
        Variable var(pszVarGroupName , "DI07_C", VT_GH, "0xff00ff");
        var.m_uiValue = m_log_Options.m_ltDiagL07.m_crColor;
        storeVarValue(pszFileName, psect, var);
        }
        {
        Variable var(pszVarGroupName , "DI08_C", VT_GH, "0x800000");
        var.m_uiValue = m_log_Options.m_ltDiagL08.m_crColor;
        storeVarValue(pszFileName, psect, var);
        }
        {
        Variable var(pszVarGroupName , "DI09_C", VT_GH, "0x800080");
        var.m_uiValue = m_log_Options.m_ltDiagL09.m_crColor;
        storeVarValue(pszFileName, psect, var);
        }
        {
        Variable var(pszVarGroupName , "DI10_C", VT_GH, "0x008000");
        var.m_uiValue = m_log_Options.m_ltDiagL10.m_crColor;
        storeVarValue(pszFileName, psect, var);
        }
        {
        Variable var(pszVarGroupName , "OTHR_C", VT_GH, "0x008000");
        var.m_uiValue = m_log_Options.m_ltOtherLog.m_crColor;
        storeVarValue(pszFileName, psect, var);
        }
    }
}       


void SimLogger::storeVarValue(const char* pszFileName, 
                              const char* pszSectionName, Variable& var)
{
    const char* pszVarName = var.m_sName.c_str();
    std::string strValue;
    switch (var.m_varType)
    {
    case VT_GB:
        format(strValue, "%u", (var.m_bValue) ? 1 : 0);
        WritePrivateProfileString(pszSectionName, pszVarName, 
            strValue.c_str(), pszFileName);
        break;
    case VT_GA:
        WritePrivateProfileString(pszSectionName, pszVarName, 
            var.m_sValue.c_str(), pszFileName);
        break;
    case VT_GI:
        format(strValue, "%d", var.m_nValue);
        WritePrivateProfileString(pszSectionName, pszVarName, 
            strValue.c_str(), pszFileName);
        break;
    case VT_GF:
        format(strValue, "%f", var.m_dValue);
        WritePrivateProfileString(pszSectionName, pszVarName, 
            strValue.c_str(), pszFileName);
        break;
    case VT_GU:
        format(strValue, "%u", var.m_uiValue);
        WritePrivateProfileString(pszSectionName, pszVarName, 
            strValue.c_str(), pszFileName);
        break;
    case VT_GH:
        format(strValue, "0x%06x", var.m_uiValue);
        WritePrivateProfileString(pszSectionName, pszVarName, 
            strValue.c_str(), pszFileName);
        break;
    }
}

*/

/*
void DataLog::WriteData()
{
    const char* pszFileName = m_sFileName.c_str();
    std::vector<std::string>& vecSectionName = m_vecVarGroupName;

    std::string szSectionName;
    int nSections = vecSectionName.size();
    for (int i = 0, nStartVar = 0; i < nSections; i++)
    {
        szSectionName = vecSectionName[i];
        WriteData(pszFileName, szSectionName.c_str(), nStartVar, m_pnVarGroupCount[i]);
        nStartVar += m_pnVarGroupCount[i];
    }
}

void DataLog::WriteData(const char* pszFileName, const char* pszSectionName, 
                     int nStartVar, int nVarCount)
{
    for (int iVar = nStartVar; iVar < nStartVar + nVarCount; iVar++)
    {
        Variable& vVar = *(m_pVars[iVar]);
        const char* pszVarName = vVar.m_sName.c_str();
        std::string strValue;
        switch (vVar.m_nGroupType)
        {
        case GB:
            format(strValue, "%u", (vVar.m_bValue) ? 1 : 0);
            WritePrivateProfileString(pszSectionName, pszVarName, 
                strValue.c_str(), pszFileName);
            break;
        case GA:
            WritePrivateProfileString(pszSectionName, pszVarName, 
                vVar.m_sValue.c_str(), pszFileName);
            break;
        case GI:
            format(strValue, "%d", vVar.m_nValue);
            WritePrivateProfileString(pszSectionName, pszVarName, 
                strValue.c_str(), pszFileName);
            break;
        case GF:
            format(strValue, "%f", vVar.m_dValue);
            WritePrivateProfileString(pszSectionName, pszVarName, 
                strValue.c_str(), pszFileName);
            break;
        case GU:
            format(strValue, "%u", vVar.m_uiValue);
            WritePrivateProfileString(pszSectionName, pszVarName, 
                strValue.c_str(), pszFileName);
            break;
        case GH:
            format(strValue, "0x%06x", vVar.m_uiValue);
            WritePrivateProfileString(pszSectionName, pszVarName, 
                strValue.c_str(), pszFileName);
            break;
        }
    }
}

*/



/*
void SimLogger::readLogCommonCfg(const char* pszFileName, const char* psect)
{
    std::string szSectionName;
    int nSections = vecSectionName.size();
    for (int i = 0, nStartVar = 0; i < nSections; i++)
    {
        szSectionName = vecSectionName[i];

    for (int iVar = nStartVar; iVar < nStartVar + nVarCount; iVar++)
    {
        char szValue[LONG_F + 1];
        Variable& dataVar = *(m_pVars[iVar]);
        const char* pszVarName = dataVar.m_sName.c_str();
        const char* pszDefault = dataVar.m_sDefaltValue.c_str();
        int nDefault = atoi(pszDefault);
        switch (dataVar.m_nGroupType)
        {
        case GB:
            dataVar.m_uiValue = GetPrivateProfileInt(psect, pszVarName, nDefault, pszFileName);
            dataVar.m_bValue = (dataVar.m_uiValue > 0);
            break;
        case GA:
            GetPrivateProfileString(psect, pszVarName, pszDefault, szValue, LONG_F, pszFileName);
            dataVar.m_sValue = szValue;
            break;
        case GI:
            dataVar.m_nValue = GetPrivateProfileInt(psect, pszVarName, nDefault , pszFileName);
            break;
        case GF:
            GetPrivateProfileString(psect, pszVarName, pszDefault, szValue, LONG_F, pszFileName);
            sscanf(szValue, "f", &dataVar.m_dValue);
            break;
        case GU:
            dataVar.m_uiValue = GetPrivateProfileInt(psect, pszVarName, nDefault, pszFileName);
            break;
        case GH:
            GetPrivateProfileString(psect, pszVarName, pszDefault, szValue, LONG_F, pszFileName);
            {
               unsigned long ulColor = 0;
               sscanf(szValue, "%x", &ulColor);
               dataVar.m_uiValue  = (COLORREF)ulColor;
            }
            break;
        }
    }
}

*/

/*
bool SimLogger::getLogCfg() throw (FAHSErr)
{
    bool bRet = true;
    try
    {
        getLogMaxSize();
        getBgColor();
        getCharFormat();
        getLogPrefix();
        getLogTypeFilters();
        getLogTypeColors();
    }
    catch(DataErr& exc)
    {
        std::string sErrDesc;
        format(sErrDesc, "%s", exc.what());
        throw FAHSErr(sErrDesc);
    }

    return bRet;
}

*/


/*

//////////////////////////////////////////////////////////////////////////
// private functions

void SimLogger::getLogMaxSize() throw (DataErr)
{
    // get variable values of the "BgColor" group.
    m_CfgLogData->getVarValue("LOG_MAX_SIZE", &m_nLogMaxSize);
}

void SimLogger::getBgColor() throw (DataErr)
{
    // get variable values of the "BgColor" group.
    m_CfgLogData->getVarValue("BGCOLOR", &m_crBgColor);
}

void SimLogger::getCharFormat() throw (DataErr)
{
    // get variable values of the "CharFormat" group.
    m_CfgLogData->getVarValue("FACENAME", m_CharFormat.szFaceName);

    bool bBold;
    m_CfgLogData->getVarValue("BOLD", &bBold);
    if (bBold)
        m_CharFormat.dwEffects |= CFE_BOLD;

    bool bItalic;
    m_CfgLogData->getVarValue("ITALIC", &bItalic);
    if (bItalic)
        m_CharFormat.dwEffects |= CFE_ITALIC;

    long nlSize;
    m_CfgLogData->getVarValue("SIZE", &nlSize);
    m_CharFormat.yHeight = nlSize * 20;
}

void SimLogger::getLogPrefix() throw (DataErr)
{
    // get variable values of the "Log Prefix" group.
    m_CfgLogData->getVarValue("Log_Date", &m_lpPrefix.bDate);
    m_CfgLogData->getVarValue("Log_Time", &m_lpPrefix.bTime);
    m_CfgLogData->getVarValue("Log_From", &m_lpPrefix.bFrom);
    m_CfgLogData->getVarValue("Log_Type", &m_lpPrefix.bType);
    m_CfgLogData->getVarValue("Log_Msg",  &m_lpPrefix.bMsg);
}

void SimLogger::getLogTypeFilters() throw (DataErr)
{
    // get variable values of the "Log type Filter" group.
    m_CfgLogData->getVarValue("INFO_F", &m_ltInfo.m_bFilter);
    m_CfgLogData->getVarValue("WARN_F", &m_ltWarning.m_bFilter);
    m_CfgLogData->getVarValue("PERR_F", &m_ltPrgError.m_bFilter);
    m_CfgLogData->getVarValue("OERR_F", &m_ltOtherError.m_bFilter);
    m_CfgLogData->getVarValue("SERR_F", &m_ltSysError.m_bFilter);

    m_CfgLogData->getVarValue("DI01_F", &m_ltDiagL01.m_bFilter);
    m_CfgLogData->getVarValue("DI02_F", &m_ltDiagL02.m_bFilter);
    m_CfgLogData->getVarValue("DI03_F", &m_ltDiagL03.m_bFilter);
    m_CfgLogData->getVarValue("DI04_F", &m_ltDiagL04.m_bFilter);
    m_CfgLogData->getVarValue("DI05_F", &m_ltDiagL05.m_bFilter);
    m_CfgLogData->getVarValue("DI06_F", &m_ltDiagL06.m_bFilter);
    m_CfgLogData->getVarValue("DI07_F", &m_ltDiagL07.m_bFilter);
    m_CfgLogData->getVarValue("DI08_F", &m_ltDiagL08.m_bFilter);
    m_CfgLogData->getVarValue("DI09_F", &m_ltDiagL09.m_bFilter);
    m_CfgLogData->getVarValue("DI10_F", &m_ltDiagL10.m_bFilter);

    m_CfgLogData->getVarValue("OTHR_F", &m_ltOtherLog.m_bFilter);
}

void SimLogger::getLogTypeColors() throw (DataErr)
{
    // get variable values of the "Log type Colors" group.
    m_CfgLogData->getVarValue("INFO_C", &m_ltInfo.m_crColor);
    m_CfgLogData->getVarValue("WARN_C", &m_ltWarning.m_crColor);
    m_CfgLogData->getVarValue("PERR_C", &m_ltPrgError.m_crColor);
    m_CfgLogData->getVarValue("OERR_C", &m_ltOtherError.m_crColor);
    m_CfgLogData->getVarValue("SERR_C", &m_ltSysError.m_crColor);

    m_CfgLogData->getVarValue("DI01_C", &m_ltDiagL01.m_crColor);
    m_CfgLogData->getVarValue("DI02_C", &m_ltDiagL02.m_crColor);
    m_CfgLogData->getVarValue("DI03_C", &m_ltDiagL03.m_crColor);
    m_CfgLogData->getVarValue("DI04_C", &m_ltDiagL04.m_crColor);
    m_CfgLogData->getVarValue("DI05_C", &m_ltDiagL05.m_crColor);
    m_CfgLogData->getVarValue("DI06_C", &m_ltDiagL06.m_crColor);
    m_CfgLogData->getVarValue("DI07_C", &m_ltDiagL07.m_crColor);
    m_CfgLogData->getVarValue("DI08_C", &m_ltDiagL08.m_crColor);
    m_CfgLogData->getVarValue("DI09_C", &m_ltDiagL09.m_crColor);
    m_CfgLogData->getVarValue("DI10_C", &m_ltDiagL10.m_crColor);

    m_CfgLogData->getVarValue("OTHR_C", &m_ltOtherLog.m_crColor);
}

//////////////////////////////////////////////////////////////////////////
//  Saving

bool SimLogger::IsModified()
{
    return m_ModFlag;
}

void SimLogger::SetModifiedFlag(bool bModified / *= true* /)
{
    m_ModFlag = bModified;
}

//bool SimLogger::Save(const char* pszFileName)
bool SimLogger::setLogCfg() throw (FAHSErr)
{
    bool bRet = true;
    try
    {
        setLogMaxSize();
        setBgColor();
        setCharFormat();
        setLogPrefix();
        setLogTypeFilters();
        setLogTypeColors();
    }
    catch(DataErr& exc)
    {
        std::string sErrDesc;
        format(sErrDesc, "%s", exc.what());
        throw FAHSErr(sErrDesc);
    }

//    m_CfgLogData->WriteData(pszFileName);

    return bRet;
}

void SimLogger::setLogMaxSize() throw (FAHSErr)
{
    try
    {
        // get variable values of the "BgColor" group.
        m_CfgLogData->setVarValue("LOG_MAX_SIZE", &m_nLogMaxSize);
    }
    catch(DataErr& exc)
    {
        std::string sErrDesc;
        format(sErrDesc, "%s", exc.what());
        throw FAHSErr(sErrDesc);
    }
}

void SimLogger::setBgColor() throw (FAHSErr)
{
    try
    {
        // get variable values of the "BgColor" group.
        m_CfgLogData->setVarValue("BGCOLOR", &m_crBgColor);
    }
    catch(DataErr& exc)
    {
        std::string sErrDesc;
        format(sErrDesc, "%s", exc.what());
        throw FAHSErr(sErrDesc);
    }
}

void SimLogger::setCharFormat() throw (FAHSErr)
{
    try
    {
        // get variable values of the "CharFormat" group.
        m_CfgLogData->setVarValue("FACENAME", m_CharFormat.szFaceName);

        bool bBold = ((m_CharFormat.dwEffects & CFE_BOLD) == CFE_BOLD);
        m_CfgLogData->setVarValue("BOLD", &bBold);

        bool bItalic = (m_CharFormat.dwEffects & CFE_ITALIC) == CFE_ITALIC;
        m_CfgLogData->setVarValue("ITALIC", &bItalic);

        long nlSize = m_CharFormat.yHeight / 20;
        m_CfgLogData->setVarValue("SIZE", &nlSize);
    }
    catch(DataErr& exc)
    {
        std::string sErrDesc;
        format(sErrDesc, "%s", exc.what());
        throw FAHSErr(sErrDesc);
    }
}

void SimLogger::setLogPrefix() throw (FAHSErr)
{
    try
    {
        // set variable values of the "Log Prefix" group.
        m_CfgLogData->setVarValue("Log_Date", &m_lpPrefix.bDate);
        m_CfgLogData->setVarValue("Log_Time", &m_lpPrefix.bTime);
        m_CfgLogData->setVarValue("Log_From", &m_lpPrefix.bFrom);
        m_CfgLogData->setVarValue("Log_Type", &m_lpPrefix.bType);
        m_CfgLogData->setVarValue("Log_Msg",  &m_lpPrefix.bMsg);
    }
    catch(DataErr& exc)
    {
        std::string sErrDesc;
        format(sErrDesc, "%s", exc.what());
        throw FAHSErr(sErrDesc);
    }
}

void SimLogger::setLogTypeFilters() throw (FAHSErr)
{
    try
    {
        // set variable values of the "Log type Filter" group.
        m_CfgLogData->setVarValue("INFO_F", &m_ltInfo.m_bFilter);
        m_CfgLogData->setVarValue("WARN_F", &m_ltWarning.m_bFilter);
        m_CfgLogData->setVarValue("PERR_F", &m_ltPrgError.m_bFilter);
        m_CfgLogData->setVarValue("OERR_F", &m_ltOtherError.m_bFilter);
        m_CfgLogData->setVarValue("SERR_F", &m_ltSysError.m_bFilter);

        m_CfgLogData->setVarValue("DI01_F", &m_ltDiagL01.m_bFilter);
        m_CfgLogData->setVarValue("DI02_F", &m_ltDiagL02.m_bFilter);
        m_CfgLogData->setVarValue("DI03_F", &m_ltDiagL03.m_bFilter);
        m_CfgLogData->setVarValue("DI04_F", &m_ltDiagL04.m_bFilter);
        m_CfgLogData->setVarValue("DI05_F", &m_ltDiagL05.m_bFilter);
        m_CfgLogData->setVarValue("DI06_F", &m_ltDiagL06.m_bFilter);
        m_CfgLogData->setVarValue("DI07_F", &m_ltDiagL07.m_bFilter);
        m_CfgLogData->setVarValue("DI08_F", &m_ltDiagL08.m_bFilter);
        m_CfgLogData->setVarValue("DI09_F", &m_ltDiagL09.m_bFilter);
        m_CfgLogData->setVarValue("DI10_F", &m_ltDiagL10.m_bFilter);

        m_CfgLogData->setVarValue("OTHR_F", &m_ltOtherLog.m_bFilter);
    }
    catch(DataErr& exc)
    {
        std::string sErrDesc;
        format(sErrDesc, "%s", exc.what());
        throw FAHSErr(sErrDesc);
    }
}

void SimLogger::setLogTypeColors() throw (FAHSErr)
{
    try
    {
        // set variable values of the "Log type Colors" group.
        m_CfgLogData->setVarValue("INFO_C", &m_ltInfo.m_crColor);
        m_CfgLogData->setVarValue("WARN_C", &m_ltWarning.m_crColor);
        m_CfgLogData->setVarValue("PERR_C", &m_ltPrgError.m_crColor);
        m_CfgLogData->setVarValue("OERR_C", &m_ltOtherError.m_crColor);
        m_CfgLogData->setVarValue("SERR_C", &m_ltSysError.m_crColor);

        m_CfgLogData->setVarValue("DI01_C", &m_ltDiagL01.m_crColor);
        m_CfgLogData->setVarValue("DI02_C", &m_ltDiagL02.m_crColor);
        m_CfgLogData->setVarValue("DI03_C", &m_ltDiagL03.m_crColor);
        m_CfgLogData->setVarValue("DI04_C", &m_ltDiagL04.m_crColor);
        m_CfgLogData->setVarValue("DI05_C", &m_ltDiagL05.m_crColor);
        m_CfgLogData->setVarValue("DI06_C", &m_ltDiagL06.m_crColor);
        m_CfgLogData->setVarValue("DI07_C", &m_ltDiagL07.m_crColor);
        m_CfgLogData->setVarValue("DI08_C", &m_ltDiagL08.m_crColor);
        m_CfgLogData->setVarValue("DI09_C", &m_ltDiagL09.m_crColor);
        m_CfgLogData->setVarValue("DI10_C", &m_ltDiagL10.m_crColor);

        m_CfgLogData->setVarValue("OTHR_C", &m_ltOtherLog.m_crColor);
    }
    catch(DataErr& exc)
    {
        std::string sErrDesc;
        format(sErrDesc, "%s", exc.what());
        throw FAHSErr(sErrDesc);
    }
}

*/

