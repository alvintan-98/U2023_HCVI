// MapInfo.cpp : implementation file
//

#include "stdafx.h"
#include "oic.h"
#include "MapInfo.h"


// CMapInfo
CMenu NEAR CMapInfo::menu;     // menu for all HELLO windows

BOOL CMapInfo::Create(LPCTSTR szTitle, LONG style /* = 0 */,
	const RECT& rect /* = rectDefault */,
	CMDIFrameWnd* parent /* = NULL */)
{
	if (menu.m_hMenu == NULL)
		menu.LoadMenu(IDR_MAINFRAME);
	m_hMenuShared = menu.m_hMenu;

	// Register a custom WndClass and create a window.
	// This must be done because CNewHDBinInfo has a custom icon.

	LPCTSTR lpszTestResultsClass =
		  AfxRegisterWndClass(CS_HREDRAW | CS_VREDRAW,
			LoadCursor(NULL, IDC_ARROW),
			(HBRUSH) (COLOR_WINDOW+1),
			LoadIcon(AfxGetInstanceHandle(), MAKEINTRESOURCE(IDR_oicTYPE)));

	return CMDIChildWnd::Create(lpszTestResultsClass, szTitle, style, rect, parent);
}

BEGIN_MESSAGE_MAP(CMapInfo, CMDIChildWnd)
	ON_WM_PAINT()
END_MESSAGE_MAP()
// CMapInfo message handlers

IMPLEMENT_DYNCREATE(CMapInfo, CMDIChildWnd)
CMapInfo::CMapInfo()
: redrawMapButtonsBool(true)
{
//EnableWindow(TRUE);
}

CMapInfo::~CMapInfo()
{
}

void CMapInfo::OnPaint()
{ 
	bool static firstPaintBool =true;
	char buffer[32];

	if(firstPaintBool == true)
	{   
		int left=10; int top=0;
		int squareSizeLength = 10;
		static int size=0;
		static long controlW=0;
		int squareSize = 25;
		int initialOffset = 20;
		int lenArr = squareSizeLength*squareSizeLength;

		firstPaintBool = false;
		for(int i=0;i <lenArr;i++)
		{
			sprintf(buffer,"%d",99);
			left = ((i)%squareSizeLength)*(squareSize+1)+initialOffset;
			top  = ((i)/squareSizeLength)*(squareSize+1)+initialOffset;
			CRect loadBtnRect = new CRect(left,top,left+squareSize,top+squareSize);
			m_mapArrayInfo[i] = new CButton;
			sprintf(buffer,"%-2d",i);
			m_mapArrayInfo[i]->Create(buffer,WS_CHILD|WS_VISIBLE|BS_PUSHBUTTON|SS_CENTER|WS_BORDER,
				loadBtnRect,this,IDC_BUTTON_MAP_INFO1+1);
		}
	}
	if(redrawMapButtonsBool == true)
	{
		int left=10; int top=0;
		int squareSizeLength = 10;
		static int size=0;
		static long controlW=0;
		int squareSize = 25;
		int initialOffset = 20;
		int lenArr = squareSizeLength*squareSizeLength;

		redrawMapButtonsBool = false;
		controlW++;
	//	if(controlW%100000 == 0)	
		{
			size++;
			size = size%1000;
			for(int i=0;i < lenArr;i++)
			{
				char buffer[32];
				int x = (size%100)+25;
				int y = (size%100)+25;
				int left = ((i)%squareSizeLength)*(x+1)+initialOffset+(size%100)*2;
				int top  = ((i)/squareSizeLength)*(x+1)+initialOffset+(size%100)*2;
				sprintf(buffer,"%-2d",i);
				m_mapArrayInfo[i]->SetWindowPos(&CWnd::wndTop,left,top,x,y,SWP_SHOWWINDOW);
				m_mapArrayInfo[i]->SetWindowText(buffer);
			}
		}
	}
	SetRedraw(false);
	ShowWindow(SW_HIDE);
}

