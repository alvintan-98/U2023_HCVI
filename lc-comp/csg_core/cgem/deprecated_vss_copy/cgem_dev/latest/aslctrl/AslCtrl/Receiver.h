// Receiver.h : header file
//

#if !defined(AFX_DLGPROXY_H__3700E384_5A16_11D7_8360_000102C3DD6C__INCLUDED_)
#define AFX_DLGPROXY_H__3700E384_5A16_11D7_8360_000102C3DD6C__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

/////////////////////////////////////////////////////////////////////////////

class CAslCtrl;
class CReceiver 
{

public:
	CAslCtrl* m_pDll;
	CReceiver();
	virtual ~CReceiver();

	BOOL m_bAutoLoading;
	BOOL m_bWafer;
	BOOL m_bHandlerSimple;
	BOOL m_bHandlerManual;
	BOOL m_bEnableEndLotWoUpload;
	BOOL m_bAutoStartOnNewLot;

public:
	void MessageToClient(short LParam);
	void StringToClient(short nID, LPCTSTR sMes);
	void IntToClient(short nID, long nVal);
	void DoubleToClient(short nID, double dMes);
	BOOL IsGemRemote();
};

#endif // !defined(AFX_DLGPROXY_H__3700E384_5A16_11D7_8360_000102C3DD6C__INCLUDED_)
