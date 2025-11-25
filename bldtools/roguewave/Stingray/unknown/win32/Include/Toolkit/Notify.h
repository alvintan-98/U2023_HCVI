/////////////////////////////////////////////////////////////////////////////
// notify.h : Declaration of AgentNotifySink
//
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
// Description:  Declaration of AgentNotifySink
//

#ifndef _AgentNotifySink_h_
#define _AgentNotifySink_h_

#ifndef _OT_AGENTID
#include "toolkit\ot_agentid.h"
#endif

using namespace AgentServerObjects;

//
// Header include diagnostics
//
#if defined(WIN32) && defined(SEC_DBG_HEADER_DIAGNOSTICS)
	#pragma message ( __TIME__ ":  include " __FILE__ )
#endif

#ifdef _SECDLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA    SEC_DATAEXT
#endif //_SECDLL

class AgentNotifySink : public IAgentNotifySinkEx {
public:
	AgentNotifySink() : m_cRefs(0) {}
   ~AgentNotifySink() {}

    STDMETHODIMP QueryInterface(REFIID, LPVOID FAR *);
    STDMETHODIMP_(ULONG) AddRef();
    STDMETHODIMP_(ULONG) Release();

	STDMETHODIMP GetTypeInfoCount(UINT *);
	STDMETHODIMP GetTypeInfo(UINT, LCID, ITypeInfo **);
	STDMETHODIMP GetIDsOfNames(REFIID, OLECHAR **, UINT, LCID, DISPID *);
	STDMETHODIMP Invoke(DISPID, REFIID, LCID, WORD, DISPPARAMS *, VARIANT *, EXCEPINFO *, UINT *);

    STDMETHODIMP raw_Command(long dwCommandID, IUnknown * punkUserInput);
    STDMETHODIMP raw_ActivateInputState(long dwCharID, long bActivated);
    STDMETHODIMP raw_Restart();
    STDMETHODIMP raw_Shutdown();
    STDMETHODIMP raw_VisibleState(long dwCharID, long bVisible, long lCause);
	STDMETHODIMP raw_Click(long dwCharID, short fwKeys, long X, long Y);
	STDMETHODIMP raw_DblClick(long dwCharID, short fwKeys, long X, long Y);
	STDMETHODIMP raw_DragStart(long dwCharID, short fwKeys, long X, long Y);
	STDMETHODIMP raw_DragComplete(long dwCharID, short fwKeys, long X, long Y);
	STDMETHODIMP raw_RequestStart(long dwRequestID);
	STDMETHODIMP raw_RequestComplete(long dwRequestID, long hrStatus);
	STDMETHODIMP raw_BookMark(long dwBookMarkID);
    STDMETHODIMP raw_Idle(long dwCharID, long bStart);
	STDMETHODIMP raw_Move(long dwCharID, long X, long Y, long lCause);
	STDMETHODIMP raw_Size(long dwCharID, long lWidth, long lHeight);
	STDMETHODIMP raw_BalloonVisibleState(long dwCharID, long bVisible);

	STDMETHODIMP raw_HelpComplete(long dwCharID, long dwCommandID, long dwCause);
	STDMETHODIMP raw_ListeningState(long dwCharacterID, long bListenState, long dwCause);
	STDMETHODIMP raw_DefaultCharacterChange(BSTR bszGUID);
	STDMETHODIMP raw_AgentPropertyChange();
	STDMETHODIMP raw_ActiveClientChange(long dwCharID, long lStatus);


private:
	ULONG	m_cRefs;
};

// SEC Extension DLL
// Reset declaration context
//

#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif
