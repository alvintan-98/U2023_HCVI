// fasim2.h : main header file for the FASIM2 application
//

#if !defined(AFX_FASIM2_H__FDC7BE3B_2CED_4AA8_8EE5_9ADCC5DC98C2__INCLUDED_)
#define AFX_FASIM2_H__FDC7BE3B_2CED_4AA8_8EE5_9ADCC5DC98C2__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#ifndef __AFXWIN_H__
	#error include 'stdafx.h' before including this file for PCH
#endif

#include "resource.h"       // main symbols

#include <string>
#include "SimLogger.h"

/////////////////////////////////////////////////////////////////////////////
// CFasim2App:
// See fasim2.cpp for the implementation of this class
//

//////////////////////////
//	constants
#define	CONFIG_FOLDER_NAME      "fasim2cfg"
#define	CMD_FILE_NAME		    "Commands.ini"
#define	OPTIONS_FILE_NAME	        "Options.ini"
#define	HLP_FILE_NAME           "fasim_UM.pdf"

#define FASIM_EVENT     	"FASIM2 RUNNING EVENT"

#include "FACmdCollection.h"

//#include "LogFormat.h"
#include "SimLogger.h"

#include "Options.h"

class CFasim2App : public CWinApp
{
public:
	CFasim2App();

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CFasim2App)
	public:
	virtual BOOL InitInstance();
	virtual int ExitInstance();
	//}}AFX_VIRTUAL

// Implementation
	//{{AFX_MSG(CFasim2App)
	afx_msg void OnAppAbout();
	afx_msg void OnFileNew();
	afx_msg void OnFileOpen();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

public:
    bool GetFlagNewEqDoc(void);
    void ResetFlagNewEqDoc(void);

    const char* GetCurDir(void) const;
    
    const char* GetCmdMsgCfgFile(void) const;

    int GetLogMaxSize();
    void SetLogMaxSize(int nSize);

    COLORREF GetLogBgColor();
    void SetLogBgColor(COLORREF rValue);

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

    //SimLogger* getSimLogger();
    
    void SaveOptions();


    CCommands			m_commands;
	CICmdCollection*	m_pCmdCollection;
    CWnd*               m_CloseWnd;

    Options*            m_pOptions;
//    SimLogger*          m_pSimLogger;

protected:
//	HANDLE	m_hEvent;

private:
    const char* GetOptionsFile(void) const;
    const char* GenerateOptionsFile();

    const char* SetCmdMsgCfgFile(void);
    
    bool InitCmdCollection(const char* pszCmdMsgFile);

    std::string     m_strCurDir;
    std::string     m_strCmdMsgFile;
    std::string     m_strLogCfgFile;

    bool        m_bIsNewEqDoc;
};


/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_FASIM2_H__FDC7BE3B_2CED_4AA8_8EE5_9ADCC5DC98C2__INCLUDED_)
