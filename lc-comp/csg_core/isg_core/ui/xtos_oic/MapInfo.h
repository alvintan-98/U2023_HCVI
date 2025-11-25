#pragma once

#define MAX_HBIN				32
#define MAX_SBIN				250
#define MAX_BIN				    130
#define MAX_TESTIO_CHAR         5000
#define NUM_SITES				16

// CMapInfo frame

class CMapInfo : public CMDIChildWnd
{
private:
	using CMDIChildWnd::Create;
	CButton* m_mapArrayInfo[10000];
public:
	CMapInfo();           // protected constructor used by dynamic creation
	BOOL Create(LPCTSTR szTitle, LONG style = 0,
				const RECT& rect = rectDefault,
				CMDIFrameWnd* pParent = NULL);


protected:
	DECLARE_DYNCREATE(CMapInfo)
	static CMenu NEAR menu;     // menu for all HELLO windows
	virtual ~CMapInfo();

	// message handlers
	//{{AFX_MSG(CHelloWnd)
	afx_msg void OnPaint();
	DECLARE_MESSAGE_MAP();

//public:
//	enum m_myConstants {NUM_SITES=16, MAX_HBIN=32 , MAX_SBIN=250 ,MAX_BIN=130 , MAX_TESTIO_CHAR=5000};
private:
	// // do we need to redraw the map buttons
	bool redrawMapButtonsBool;
public:

	bool lf_SetRedrawMapButtons(bool redrawBool2)
	{
		redrawMapButtonsBool = redrawBool2;
		return redrawMapButtonsBool;
	}
};


