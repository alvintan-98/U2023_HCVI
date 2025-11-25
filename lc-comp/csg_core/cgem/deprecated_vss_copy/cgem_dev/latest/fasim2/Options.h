#ifndef Options_h_included
#define Options_h_included
//-----------------------------------------------------------------------------
//
//  Workfile:       Options.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        5/4/2006 (dd/mm/yyyy)
//
//  Author:         Victor Dallakyan
//
//  Description:    interface for the Options class..
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           5/4/2006
//  Author:         Victor Dallakyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000


#include "SimLogger.h"
#include "fasimDef.h"


#define LONG_F      256

class Variable_G
{
public:
    Variable_G()
    {    }

    Variable_G(const char* pszVarGroupName, const char* pszVarName, 
               const char* pszDefaultValue) 
        : m_sGroupName(pszVarGroupName)
        , m_sName(pszVarName)
        , m_sDefaultValue(pszDefaultValue)
    {
    }

    Variable_G(const Variable_G& aVariable)
    {
        m_sGroupName = aVariable.m_sGroupName;
        m_sName  = aVariable.m_sName;
        m_sDefaultValue  = aVariable.m_sDefaultValue;
    }

    virtual ~Variable_G()
    {    }

    //virtual Variable_G& operator = (const Variable_G& aVariable) = 0;

    virtual Var_Type getVarType() = 0;
    
    std::string  m_sGroupName;
    std::string  m_sName;
    std::string  m_sDefaultValue;
};
//typedef Variable*     PVariable;


class Variable_GB : public Variable_G
{
public:
    Variable_GB() 
        : Variable_G()
    {
        m_varType = VT_GB;
        m_sDefaultValue = "0";
        m_bValue = false;
    }

    Variable_GB(const char* pszVarGroupName, const char* pszVarName, 
                const char* pszDefaultValue = "0", bool bValue = false) 
        : Variable_G(pszVarGroupName, pszVarName, pszDefaultValue)
        , m_varType(VT_GB)
        , m_bValue(bValue)
    {
    }

    virtual ~Variable_GB()
    {}

    virtual Variable_GB& operator = (const Variable_GB& aVariable)
    {
        m_sGroupName = aVariable.m_sGroupName;
        m_sName  = aVariable.m_sName;
        m_sDefaultValue  = aVariable.m_sDefaultValue;

        m_varType  = aVariable.m_varType;
        m_bValue  = aVariable.m_bValue;
        return *this;
    }

    void load(const char* pszFileName)
    {
        const char* psect = m_sGroupName.c_str();
        int nDefault = atoi(m_sDefaultValue.c_str());
        unsigned int uiValue = 
            GetPrivateProfileInt(psect, m_sName.c_str(), nDefault, pszFileName);
        m_bValue = (uiValue > 0);

    }

    void store(const char* pszFileName)
    {
        const char* pszSectionName = m_sGroupName.c_str();
        const char* pszVarName = m_sName.c_str();
        std::string strValue;
        format(strValue, "%u", (m_bValue) ? 1 : 0);
        WritePrivateProfileString(pszSectionName, pszVarName, strValue.c_str(),
            pszFileName);
    }

    virtual Var_Type getVarType()
    {   return m_varType;    }

    Var_Type    m_varType;
    bool        m_bValue;
};

class Variable_GA : public Variable_G
{
public:
    Variable_GA() : Variable_G()
    {
        m_varType = VT_GA;
        m_sDefaultValue = "";
    }

    Variable_GA(const char* pszVarGroupName, const char* pszVarName, 
                const char* pszDefaultValue = "", const char* pszValue = "") 
        : Variable_G(pszVarGroupName, pszVarName, pszDefaultValue)
        , m_varType(VT_GA)
        , m_sValue(pszValue)
    {
    }

    virtual ~Variable_GA()
    {}

    virtual Variable_GA& operator = (const Variable_GA& aVariable)
    {
        m_sGroupName = aVariable.m_sGroupName;
        m_sName  = aVariable.m_sName;
        m_sDefaultValue  = aVariable.m_sDefaultValue;

        m_varType  = aVariable.m_varType;
        m_sValue  = aVariable.m_sValue;
        return *this;
    }

    void load(const char* pszFileName)
    {
        const char* psect = m_sGroupName.c_str();
        char szValue[LONG_F + 1];
        const char* pszDefault = m_sDefaultValue.c_str();
        GetPrivateProfileString(psect, m_sName.c_str(), pszDefault, szValue, LONG_F, pszFileName);
        m_sValue = szValue;
    }

    void store(const char* pszFileName)
    {
        const char* pszSectionName = m_sGroupName.c_str();
        const char* pszVarName = m_sName.c_str();
        WritePrivateProfileString(pszSectionName, pszVarName, m_sValue.c_str(), 
            pszFileName);
    }

    virtual Var_Type getVarType()
    {   return m_varType;    }

    Var_Type     m_varType;
    std::string  m_sValue;
};


class Variable_GI : public Variable_G
{
public:
    Variable_GI() : Variable_G()
    {
        m_varType = VT_GI;
        m_sDefaultValue = "0";
        m_nValue = 0;
    }

    Variable_GI(const char* pszVarGroupName, const char* pszVarName, 
                const char* pszDefaultValue = "0", int nValue = 0) 
        : Variable_G(pszVarGroupName, pszVarName, pszDefaultValue)
        , m_varType(VT_GI)
        , m_nValue(nValue)
    {
    }

    virtual ~Variable_GI()
    {}

    virtual Variable_GI& operator = (const Variable_GI& aVariable)
    {
        m_sGroupName = aVariable.m_sGroupName;
        m_sName  = aVariable.m_sName;
        m_sDefaultValue  = aVariable.m_sDefaultValue;

        m_varType  = aVariable.m_varType;
        m_nValue  = aVariable.m_nValue;
        return *this;
    }

    void load(const char* pszFileName)
    {
        const char* psect = m_sGroupName.c_str();
        int nDefault = atoi(m_sDefaultValue.c_str());
        m_nValue = GetPrivateProfileInt(psect, m_sName.c_str(), nDefault , pszFileName);
    }
    
    void store(const char* pszFileName)
    {
        const char* pszSectionName = m_sGroupName.c_str();
        const char* pszVarName = m_sName.c_str();
        std::string strValue;
        format(strValue, "%d", m_nValue);
        WritePrivateProfileString(pszSectionName, pszVarName, strValue.c_str(), 
            pszFileName);
    }

    virtual Var_Type getVarType()
    {   return m_varType;    }

    Var_Type     m_varType;
    int          m_nValue;
};

class Variable_GF : public Variable_G
{
public:
    Variable_GF() : Variable_G()
    {
        m_varType = VT_GF;
        m_sDefaultValue = "0.";
        m_dValue = 0.;
    }

    Variable_GF(const char* pszVarGroupName, const char* pszVarName, 
                const char* pszDefaultValue = "0.", double dValue = 0.) 
        : Variable_G(pszVarGroupName, pszVarName, pszDefaultValue)
        , m_varType(VT_GF)
        , m_dValue(dValue)
    {
    }

    virtual ~Variable_GF()
    {}

    virtual Variable_GF& operator = (const Variable_GF& aVariable)
    {
        m_sGroupName = aVariable.m_sGroupName;
        m_sName  = aVariable.m_sName;
        m_sDefaultValue  = aVariable.m_sDefaultValue;

        m_varType  = aVariable.m_varType;
        m_dValue  = aVariable.m_dValue;
        return *this;
    }

    void load(const char* pszFileName)
    {
        const char* psect = m_sGroupName.c_str();
        char szValue[LONG_F + 1];
        const char* pszDefault = m_sDefaultValue.c_str();
        GetPrivateProfileString(psect, m_sName.c_str(), pszDefault, szValue, LONG_F, pszFileName);
        sscanf(szValue, "f", &m_dValue);
    }

    void store(const char* pszFileName)
    {
        const char* pszSectionName = m_sGroupName.c_str();
        const char* pszVarName = m_sName.c_str();
        std::string strValue;
        format(strValue, "%f", m_dValue);
        WritePrivateProfileString(pszSectionName, pszVarName, strValue.c_str(),
            pszFileName);
    }

    virtual Var_Type getVarType()
    {   return m_varType;    }

    Var_Type    m_varType;
    double      m_dValue;
};

class Variable_GU : public Variable_G
{
public:
    Variable_GU() : Variable_G()
    {
        m_varType = VT_GU;
        m_sDefaultValue = "0";
        m_uiValue = 0;
    }

    Variable_GU(const char* pszVarGroupName, const char* pszVarName, 
                const char* pszDefaultValue = "0", unsigned int uiValue = 0) 
        : Variable_G(pszVarGroupName, pszVarName, pszDefaultValue)
        , m_varType(VT_GU)
        , m_uiValue(uiValue)
    {
    }

    virtual ~Variable_GU()
    {}

    virtual Variable_GU& operator = (const Variable_GU& aVariable)
    {
        m_sGroupName = aVariable.m_sGroupName;
        m_sName  = aVariable.m_sName;
        m_sDefaultValue  = aVariable.m_sDefaultValue;

        m_varType  = aVariable.m_varType;
        m_uiValue  = aVariable.m_uiValue;
        return *this;
    }

    void load(const char* pszFileName)
    {
        const char* psect = m_sGroupName.c_str();
        int nDefault = atoi(m_sDefaultValue.c_str());
        m_uiValue = GetPrivateProfileInt(psect, m_sName.c_str(), nDefault, pszFileName);
    }

    void store(const char* pszFileName)
    {
        const char* pszSectionName = m_sGroupName.c_str();
        const char* pszVarName = m_sName.c_str();
        std::string strValue;
        format(strValue, "%u", m_uiValue);
        WritePrivateProfileString(pszSectionName, pszVarName, strValue.c_str(),
            pszFileName);
    }

    virtual Var_Type getVarType()
    {   return m_varType;    }


    Var_Type     m_varType;
    unsigned int m_uiValue;
};



class Variable_GH : public Variable_G
{
public:
    Variable_GH() : Variable_G()
    {
        m_varType = VT_GH;
        m_sDefaultValue = "0";
        m_uiValue = 0;
    }

    Variable_GH(const char* pszVarGroupName, const char* pszVarName, 
                const char* pszDefaultValue = "0", unsigned int uiValue = 0) 
        : Variable_G(pszVarGroupName, pszVarName, pszDefaultValue)
        , m_varType(VT_GH)
        , m_uiValue(uiValue)
    {
    }

    virtual ~Variable_GH()
    {}

    virtual Variable_GH& operator = (const Variable_GH& aVariable)
    {
        m_sGroupName = aVariable.m_sGroupName;
        m_sName  = aVariable.m_sName;
        m_sDefaultValue  = aVariable.m_sDefaultValue;

        m_varType  = aVariable.m_varType;
        m_uiValue  = aVariable.m_uiValue;
        return *this;
    }

    void load(const char* pszFileName)
    {
        const char* psect = m_sGroupName.c_str();
        const char* pszDefault = m_sDefaultValue.c_str();
        char szValue[LONG_F + 1];
        GetPrivateProfileString(psect, m_sName.c_str(), pszDefault, szValue, LONG_F, pszFileName);
        {
           unsigned long ulColor = 0;
           sscanf(szValue, "%x", &ulColor);
           m_uiValue  = (COLORREF)ulColor;
        }
    }

    void store(const char* pszFileName)
    {
        const char* pszSectionName = m_sGroupName.c_str();
        const char* pszVarName = m_sName.c_str();
        std::string strValue;
        format(strValue, "0x%06x", m_uiValue);
        WritePrivateProfileString(pszSectionName, pszVarName, strValue.c_str(), 
            pszFileName);
    }

    virtual Var_Type getVarType()
    {   return m_varType;    }


    Var_Type     m_varType;
    unsigned int m_uiValue;
};



class Options  
{
public:
	Options(const char* pszLogCfgFile);
	virtual ~Options();


    int GetLogMaxSize();

    void SetLogMaxSize(int nSize);

    COLORREF GetLogBgColor();

    void SetLogBgColor(COLORREF rValue);

    CHARFORMAT* Options::GetLogCharFormat();

    void Options::SetLogCharFormat(CHARFORMAT* pCharFormat);

    bool GetLogPrefixFilter(LogPrefix eLogPrefix);

    void SetLogPrefixFilter(LogPrefix eLogPrefix, bool bValue);

    void SetLogTypeFilter(LogType eLogType, bool bFilter);
    bool GetLogTypeFilter(LogType eLogType);

    void SetLogltColor(LogType eLogType, COLORREF rValue);
    COLORREF GetLogltColor(LogType eLogType);
    void SetLogltColorByDesc(CString szltDesc,COLORREF rValue);
    void GetLogTypeDescs(CStringArray& arrStrings);


    bool IsModified();

    void SetModifiedFlag(bool bModified = true);

    void SaveOptions();

private:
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


    bool isValidCfgFile();
    void read();
    void write();

    bool        m_bModified;
    std::string m_sCfgFileName;
    std::vector<std::string>    m_vecVarGroupName;
    LOG_OPTIONS m_log_Options;
};

#endif // #ifndef Options_h_included
