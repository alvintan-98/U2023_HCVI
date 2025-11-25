// ot_agentTT.h
// Stingray Software Extension Classes
// Copyright © 1999, 2002 Rogue Wave Software Inc.  
// All rights reserved.
//
// This source code is only intended as a supplement to the
// Stingray Extension Classes 
// See the Stingray Extension Classes help files for 
// detailed information regarding using SEC classes.
//
// Author:       Praveen Ramesh
// Description:  Declaration SECAgentTooltipListener class. 
//


#ifndef _OT_AGENT_TOOLTIP
#define _OT_AGENT_TOOLTIP

#ifndef __SFL_PLUGIN_H__
#include "Foundation\patterns\mfc\plugin.h"
#endif

#ifndef __SFL_SECWndListener_H__
#include "Foundation\patterns\mfc\Listen.h"
#endif

//
// SEC Extension DLL
// Initialize declaration context
//
#ifdef _SECDLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA    SEC_DATAEXT
#endif //_SECDLL

//@doc SECAgentTooltipListener 
//@class The SECAgentTooltipListener provides you tooltips via agents for the specified windows.
class SECAgentTooltipListener : public stingray::foundation::SECWndListener
{
	DECLARE_DYNAMIC(SECAgentTooltipListener)

public:
	SECAgentTooltipListener();

	BOOL AddTool(CWnd* pWnd, UINT nDelay, LPCTSTR pStr);
	
	UINT m_nDelay;
	CString m_strText;
	BOOL m_bWaitingForTimer;
	SECAgentCharacterExPtr  *m_pptrChar;

	// Generated message map functions
protected:
	//{{AFX_MSG(SECAgentTooltipListener)
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnTimer(SEC_UINT nIDEvent);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

	long m_lTTActID;
};

// Macros to specify a Agent Tooltip for a window

// To be used inside the View/Dialog's .h
#define DECLARE_AGENT_TOOLTIPS() \
	void InitAgentTooltips(SECAgentCharacterExPtr* pptrChar); \

#define TOOLTIP_LISTENER(listenerId) \
	SECAgentTooltipListener m_##listenerId;\

// To be used in the View/Dialog's .cpp
#define BEGIN_AGENT_TOOLTIPS(theClass) \
	void theClass::InitAgentTooltips(SECAgentCharacterExPtr* pptrChar){ \
	
#define TOOLTIP_ENABLE(listenerId, theWnd, theDelay, theText) \
	m_##listenerId.AddTool(theWnd, theDelay, theText); \
	m_##listenerId.m_pptrChar = pptrChar; \

#define END_AGENT_TOOLTIPS() \
	} \


//
// SEC Extension DLL
// Reset declaration context
//

#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif //_OT_AGENT_TOOLTIP
