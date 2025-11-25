#ifndef SimLogger_h_included
#define SimLogger_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       ConLogger.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia 2004
//
//  Version:        1.0 $
//
//  Date:           10/5/2004 $
//
//  Author:         Victor Dallakyan $
//
//  Description:    Console logger. $
//-----------------------------------------------------------------------------
//
//  Modification history: $
//
//  Date:           10/5/2004 $
//  Author:         Victor Dallakyan $
//  Comment:        Initial submission $
//-----------------------------------------------------------------------------


#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "Logger.h"

#include "fasimDef.h"


/**
* Predefined prefix of log.
*/
enum LogPrefix
{
    Log_Date,
    Log_Time,
    Log_From,
    Log_Type,
};

//#define LOGDATE     0x00000001
//#define LOGTIME     0x00000002
//#define LOGFROM     0x00000004
//#define LOGTYPE     0x00000008

enum Var_Type
{
    VT_GL,
    VT_GB,
    VT_GA,
    VT_GI,
    VT_GF,
    VT_GU,
    VT_GH
};

#define COLOR_DEFAULT    RGB(0, 0, 0)       // Color default value.
#define COLOR_OUT_P      RGB(255, 0, 255)   // Color for output primary messages.
#define COLOR_OUT_S      RGB(128, 0, 128)   // Color for output secondary messages.
#define COLOR_IN_P       RGB(0, 0, 255)     // Color for input primary messages.
#define COLOR_IN_S       RGB(0, 0, 128)     // Color for input secondary messages.
#define COLOR_UNSUCCESS  RGB(255, 0, 0)     // Color for unsuccessfully sent messages.
#define COLOR_ERROR      RGB(255, 0, 0)     // Color for errors.
#define COLOR_DIAGNOSTIC RGB(0, 128, 0)     // Color for diagnostic text.


//struct LOGPREFIX
//{
//    bool bDate;
//    bool bTime;
//    bool bFrom;
//    bool bType;
//};

/**
* struct of the filter and Color for log information.
*/
struct LOGTYPE_FC
{
    LOGTYPE_FC()
    {
        m_bFilter = false;
        m_crColor = RGB(0,0,0);
    };

    LOGTYPE_FC(COLORREF crColor, bool bFilter)
        : m_crColor(crColor)
        , m_bFilter(bFilter)
    {
    };

    ~LOGTYPE_FC() {};

    bool     m_bFilter;
    COLORREF m_crColor;
};

struct LOG_OPTIONS
{
    LOG_OPTIONS()
    {
        m_nLogMaxSize = 64;
        m_uiPrefixFilters = 0x00000000;
        
        m_crBgColor = RGB(255, 255, 255);
        
        // init CharFormat
        m_CharFormat.dwMask = CFM_COLOR | CFM_ITALIC | CFM_BOLD | CFM_FACE |
                              CFM_SIZE;
        m_CharFormat.dwEffects &= ~CFE_AUTOCOLOR;
	    m_CharFormat.crTextColor = RGB(0,0,0);
        //m_CharFormat.dwMask |= CFM_ITALIC | CFM_BOLD |= CFM_FACE;
        strcpy(m_CharFormat.szFaceName, "Courier New");
        //m_CharFormat.dwMask |= CFM_SIZE;
        m_CharFormat.yHeight = 200;

        // init Filters and their text colors
        m_ltInfo.m_crColor          = COLOR_DEFAULT;
        m_ltWarning.m_crColor       = COLOR_DIAGNOSTIC;
        m_ltPrgError.m_crColor      = COLOR_ERROR;  
        m_ltOtherError.m_crColor    = COLOR_ERROR;
        m_ltSysError.m_crColor      = COLOR_ERROR;
        m_ltDiagL01.m_crColor       = COLOR_DIAGNOSTIC;
        m_ltDiagL02.m_crColor       = COLOR_DIAGNOSTIC;
        m_ltDiagL03.m_crColor       = COLOR_DIAGNOSTIC;
        m_ltDiagL04.m_crColor       = COLOR_DIAGNOSTIC;
        m_ltDiagL05.m_crColor       = COLOR_DIAGNOSTIC;
        m_ltDiagL06.m_crColor       = COLOR_IN_P;
        m_ltDiagL07.m_crColor       = COLOR_OUT_P;
        m_ltDiagL08.m_crColor       = COLOR_IN_S;
        m_ltDiagL09.m_crColor       = COLOR_OUT_S;
        m_ltDiagL10.m_crColor       = COLOR_DIAGNOSTIC;
        m_ltOtherLog.m_crColor      = COLOR_DIAGNOSTIC;
    };

    int         m_nLogMaxSize;
    COLORREF    m_crBgColor;
    CHARFORMAT  m_CharFormat;
    unsigned int m_uiPrefixFilters;

    LOGTYPE_FC  m_ltInfo;
    LOGTYPE_FC  m_ltWarning;
    LOGTYPE_FC  m_ltPrgError;  
    LOGTYPE_FC  m_ltOtherError;
    LOGTYPE_FC  m_ltSysError;
    LOGTYPE_FC  m_ltDiagL01;
    LOGTYPE_FC  m_ltDiagL02;
    LOGTYPE_FC  m_ltDiagL03;
    LOGTYPE_FC  m_ltDiagL04;
    LOGTYPE_FC  m_ltDiagL05;
    LOGTYPE_FC  m_ltDiagL06;
    LOGTYPE_FC  m_ltDiagL07;
    LOGTYPE_FC  m_ltDiagL08;
    LOGTYPE_FC  m_ltDiagL09;
    LOGTYPE_FC  m_ltDiagL10;
    LOGTYPE_FC  m_ltOtherLog;
};

class SimLogger : public Logger  
{
public:
	SimLogger();//const char* pszFileName);
	virtual ~SimLogger();

    static LogType GetLogTypeByDesc(const char* pDesc);
    /**
    * Enable/disable Logger Filter by type of a log.
    */
    bool EnableLogTypeFilter(LogType lt, bool bFilter = true);

    bool EnableLogPrefixFilter(LogPrefix lp, bool bSetPrefix = true);

    bool isPrefixFiltered(LogPrefix prefix);

///====
//    int GetLogMaxSize();
//    void SetLogMaxSize(int nSize);
//
//    COLORREF GetLogBgColor();
//    void SetLogBgColor(COLORREF rValue);

    CHARFORMAT* GetLogCharFormat();
    void SetLogCharFormat(CHARFORMAT* pCharFormat);

    bool GetLogPrefixFilter(LogPrefix eLogPrefix);
    void SetLogPrefixFilter(LogPrefix eLogPrefix, bool bValue);

    bool GetLogTypeFilter(LogType eLogType);
    void SetLogTypeFilter(LogType eLogType, bool bFilter);

    COLORREF GetLogltColor(LogType eLogType);
    void SetLogltColor(LogType eLogType, COLORREF rValue);

    void SetLogltColorByDesc(CString szltDesc,COLORREF rValue);

    void GetLogTypeDescs(CStringArray& arrStrings);

//    bool IsModified();
//
//    void SetModifiedFlag( bool bModified = true );

//    bool getLogData_INI() throw (FAHSErr);
//    bool setLogData_INI() throw (FAHSErr);


    CWnd*   m_pWnd; // Pointer to CChildFrame
///====
protected:
    virtual bool output(prm& logData);

    unsigned int m_uiPrefixFilters;
    //LOGPREFIX m_logPrefix;
    LOG_OPTIONS m_log_Options;

private:
/*
    void InitLogBgColor();
    void InitLogPrefix();
    void InitLogCharFormat();
    void InitLogFilters();
    void InitLogColorCollection();

    void setLogMaxSize() throw (FAHSErr);
    void getLogMaxSize() throw (FAHSErr);
    
    void getBgColor() throw (FAHSErr);
    void setBgColor() throw (FAHSErr);
    
    void getCharFormat() throw (FAHSErr);
    void setCharFormat() throw (FAHSErr);
    
    void getLogPrefix() throw (FAHSErr);
    void setLogPrefix() throw (FAHSErr);
    
    void getLogTypeFilters() throw (FAHSErr);
    void setLogTypeFilters() throw (FAHSErr);
    
    void getLogTypeColors() throw (FAHSErr);
    void setLogTypeColors() throw (FAHSErr);
*/
    struct Variable
{
    Variable(const char* pszVarGroupName, const char* pszVarName, 
    Var_Type varType, const char* pszDefaultValue, bool bValue = false, 
    const char* pszValue = "", int nValue = 0, double dValue = 0., unsigned int uiValue = 0) 
        : m_sGroupName(pszVarGroupName)
        , m_sName(pszVarName)
        , m_varType(varType)
        , m_sDefaultValue(pszDefaultValue)
        , m_bValue(bValue)
        , m_sValue(pszValue)
        , m_nValue(nValue)
        , m_dValue(dValue)
        , m_uiValue(uiValue)

    {
    };
    std::string  m_sGroupName;
    std::string  m_sName;
    Var_Type     m_varType;
    std::string  m_sDefaultValue;
    bool         m_bValue;
    std::string  m_sValue;
    int          m_nValue;
    double       m_dValue;
    unsigned int m_uiValue;
};
//typedef Variable*     PVariable;


    void readLogCfg();//const char* pszFileName);
    void writeLogCfg();//const char* pszFileName);

    void loadVarValue(const char* pszFileName, const char* psect, Variable& var);

    void storeVarValue(const char* pszFileName, const char* pszSectionName, 
        Variable& var);

    bool        m_ModFlag;
    std::string m_sCfgFileName;
};

//class SimLoggerWnd : public SimLogger
//{
//    
//};

#endif // #ifndef SimLogger_h_included

