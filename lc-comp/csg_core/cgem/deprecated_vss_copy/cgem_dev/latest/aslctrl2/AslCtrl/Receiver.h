// Receiver.h : header file
//

#if !defined(AFX_DLGPROXY_H__3700E384_5A16_11D7_8360_000102C3DD6C__INCLUDED_)
#define AFX_DLGPROXY_H__3700E384_5A16_11D7_8360_000102C3DD6C__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

/////////////////////////////////////////////////////////////////////////////

class CReceiver 
{
	friend class CAslCtrl;

protected:
	CAslCtrl* m_pDll;
	CReceiver();
	virtual ~CReceiver();
	BOOL m_bProgramStopped;
	BOOL m_bPaused;

public:
	void MessageToClient(short LParam);
	void StringToClient(short nID, LPCTSTR sMes);
	void ParamToClient(short nID, short nVal);
	BOOL IsGemRemote();
};

#endif // !defined(AFX_DLGPROXY_H__3700E384_5A16_11D7_8360_000102C3DD6C__INCLUDED_)
