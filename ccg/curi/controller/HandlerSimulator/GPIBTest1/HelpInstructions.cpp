// HelpInstructions.cpp : implementation file
//

#include "stdafx.h"
#include <constants.h>
#include <string>
#include "GPIBTest1.h"
#include "HelpInstructions.h"


// CHelpInstructions dialog

IMPLEMENT_DYNAMIC(CHelpInstructions, CDialog)
CHelpInstructions::CHelpInstructions(CWnd* pParent /*=NULL*/)
	: CDialog(CHelpInstructions::IDD, pParent)
	,m_helpInfoText(_T(""))
{
		CString line1,line2,line3,line4;
		char lineCharBreak[10]; 
		sprintf(lineCharBreak," ***** ");
		{
			CString lineBreak(lineCharBreak);
			line1.Format("***** LOAD: The load button will load the configuration file. This file should be the c:\\cred_apps\\config\\handleConfiguration.xml file. This is allowed only when the simulation task is idle.");
			m_helpInfoText.SetString(line1);
			m_helpInfoText.Append(lineBreak);
			line2.Format("START: The start button will launch a simulation task to mimic a handler with TTL, GPIB or RS-232 interface connection. This depends on the configuration set inside the configuration XML file.");
			m_helpInfoText.Append(line2);
			m_helpInfoText.Append(lineBreak);
			line3.Format("STOP: The stop button will request a stop of the simulation task.");
			m_helpInfoText.Append(line3);
			m_helpInfoText.AppendChar('\n');
		}
}	

CHelpInstructions::~CHelpInstructions()
{
}

void CHelpInstructions::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_HELP_TEXT, m_helpInfoText);
}


BEGIN_MESSAGE_MAP(CHelpInstructions, CDialog)
END_MESSAGE_MAP()


// CHelpInstructions message handlers
