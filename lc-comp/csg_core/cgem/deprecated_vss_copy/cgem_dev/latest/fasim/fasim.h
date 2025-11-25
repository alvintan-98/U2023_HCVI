//*****************************************************************************
//
//  Revision Information:
//
//-----------------------------------------------------------------------------
//
//  $Revision:      1 $
//  $Date:          16.02.04 17:17 $
//  $Author:        Victor Dallakyan $
//  $Reason:        Initial Submission $
//
//*****************************************************************************
//
//  $Workfile:      fasim.h $
//
//-----------------------------------------------------------------------------
//
//  Copyright(c) Credence Systems Armenia, 2004
//
//  Version:        0.0.0.1
//
//  Date:           16/02/04
//
//  Author:         Victor Dallakyan
//
//  Description:    main header file for the FASIM application.
//
//-----------------------------------------------------------------------------

#if !defined(AFX_FASIM_H__D669CBD9_8069_4332_8DA0_887B930DCC0E__INCLUDED_)
#define AFX_FASIM_H__D669CBD9_8069_4332_8DA0_887B930DCC0E__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#ifndef __AFXWIN_H__
	#error include 'stdafx.h' before including this file for PCH
#endif


#pragma warning (disable : 4786)

#include "resource.h"       
#include "commondefs.h"

#include "commands.h"       
#include "CmdInterface.h"

#include "HostCfg.h"
#include "GemHost.h"

typedef std::vector<CGemHost*>  VECTOR_GEMHOST;

/////////////////////////////////////////////////////////////////////////////
// CFASimApp:
// See fasim.cpp for the implementation of this class
//

//////////////////////////
//	constants
#define	CONFIG_FOLDER_NAME  "fasimcfg"
#define	DVC_FILE_NAME       "Devices.ini"
#define	CMD_FILE_NAME		"Commands.ini"
#define	SML_FILE_NAME       "SMLMessages.xml"
#define	HELP_FILE_NAME      "fasim_UM.pdf"

#define FASIM_EVENT	"FASIM RUNNING EVENT"

class CFASimApp : public CWinApp
{
public:
	CCommands			m_commands;
	CICmdCollection*	m_pCmdCollection;
    CHostCfg*           m_pHostCfg;

public:
	HMENU		m_hMDIMenu;
	HACCEL	    m_hMDIAccel;

public:
	CFASimApp();

private:
    bool    InitCmdCollection(std::string strCurDir);
    bool    InitHost         (std::string strCurDir);

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CFASimApp)
	public:
	virtual BOOL InitInstance();
	virtual int ExitInstance();
	//}}AFX_VIRTUAL

// Implementation
protected:
	HANDLE	m_hEvent;

public:
	//{{AFX_MSG(CFASimApp)
	afx_msg void OnAppAbout();
		// NOTE - the ClassWizard will add and remove member functions here.
		//    DO NOT EDIT what you see in these blocks of generated code !
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};


/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_FASIM_H__D669CBD9_8069_4332_8DA0_887B930DCC0E__INCLUDED_)
