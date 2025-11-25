/////////////////////////////////////////////////////////////////////////////
//@doc CODWndComponent
//
//@module OdWndComp.h | Windowed components.
// 
// Objective Views<tm>
// <nl>Copyright (C) 1999, 2002 Rogue Wave Software Inc.               
// 
// This source code is only intended as a supplement to the Objective 
// Views User's Guide and related electronic documentation provided with 
// the library. See these sources for detailed information regarding the 
// Objective Views product.
// 
// Author: Jeff Boenig
// <nl>Created: 8/99
// 
/////////////////////////////////////////////////////////////////////////////

#ifndef __ODWNDCOMP_H__
#define __ODWNDCOMP_H__

// OV Extension DLL
// Initialize declaration context
#ifdef _OVDLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA OV_DATAEXT
#endif // _OVDLL

#include "Views\OdComponent.h"
#include "Views\Properties\OdPropNotifySink.h"

/////////////////////////////////////////////////////////////////////////////
// CODWndComponent
//
//@class This class serves as a base class for windowed components. A
// windowed component encapsulates a window as a component. Each windowed
// component contains a window handle. This class defines the virtual
// function <mf CODWndComponent::CreateWnd> for creating the window
// associated with the component. Derived classes override CreateWnd
// and create a specific type of window.
//
// Windowed components draw themselves in response to WM_PAINT messages,
// like any other window. The virtual OnDraw method is used to position
// the window and make it visible or invisible. The window takes care
// of drawing itself.
//
// Any type of window can used as a windowed component. Examples are
// list boxes, buttons, edit controls, and ActiveX controls.
//
// This class contains a number of functions that are simple wrappers
// around Windows API functions that take a window handle. For complete
// documentation on the wrapper functions, consult the Windows API
// documentation.
//
//@base public | CODPropertyNotifySink<lt>CODComponent<gt>
//
class CODWndComponent : public CODPropertyNotifySink<CODComponent>
{
	DECLARE_SERIAL(CODWndComponent)

// Construction/Destruction
public:
	//@cmember
	/* Constructor. */
	CODWndComponent();
	//@cmember
	/* Copy constructor. */
	CODWndComponent(const CODWndComponent& src);
	//@cmember
	/* Destructor. */
	virtual ~CODWndComponent();

// Attributes
public:
	//@cmember
	/* Window handle. */
	HWND m_hWnd;

protected:
	//@cmember
	/* Local bounding rectangle for component. */
	CRect m_rcLocal;

// Operations
public:

	//@cmember
	/* Creates the window component. */
	virtual BOOL Create(const CRect& rcLocal);

	//@cmember
	/* Creates and returns a window object to caller. */
	virtual BOOL CreateWnd(HWND hParent);

	//@cmember
	/* Destroys the window associated with this component */
	virtual BOOL DestroyWnd();

	//@cmember
	/* Return a pointer to the window. */
	HWND GetWnd() const;

	//@cmember
	/* Determine if specified hwnd is a child or direct descendant of this component. */
	virtual BOOL IsChild(HWND hWnd) const;

	//@cmember
	/* Set input focus to this component. */
	virtual BOOL SetFocus();

	//@cmember
	/* Set the local bounds of the component. */
	void SetLocalBounds(const CRect& rcLocal);

	//@cmember
	/* Returns the value of the hidden flag. */
	BOOL IsHidden() const;

	//@cmember
	/* Sets the value of the hidden flag. */
	void SetHidden(const BOOL bHidden);

	//@cmember
	/* Returns a region surrounding the edges of the component. */
	virtual CODRgn GetEdgeRgn();

	//@cmember
	/* Calculates the bounding rectangle of the component. */
	virtual void CalculateRgn(CODRgn* pRgn);

	//@cmember
	/* Assignment operator. */
	CODWndComponent& operator=(const CODWndComponent& src);

	//@cmember
	/* Creates a copy of this component. */
	virtual CODComponent* Dup() const;

	//@cmember
	/* Positions and shows the window. */
	virtual void OnDraw(CDC* pDC);

	//@cmember
	/* Called when an ambient property is changed. */
	virtual void OnAmbientPropertyChange(const int nPropId);

	//@cmember
	/* Serializes the window component. */
	virtual void Serialize(CArchive& ar);

	/////////////////////////////////////////////////////////////////////////
	// Window handle wrapper functions

	//@cmember
	/* Cast component to window handle. */
	operator HWND() const { return m_hWnd; }

	//@cmember
	/* Get style flags. */
	DWORD GetStyle() const
	{
		ASSERT(::IsWindow(m_hWnd));
		return (DWORD)::GetWindowLong(m_hWnd, GWL_STYLE);
	}

	//@cmember
	/* Get extended style flags. */
	DWORD GetExStyle() const
	{
		ASSERT(::IsWindow(m_hWnd));
		return (DWORD)::GetWindowLong(m_hWnd, GWL_EXSTYLE);
	}

	//@cmember
	/* Get LONG data item associated with window. */
#ifdef _WIN64
	LONG_PTR GetWindowLong(int nIndex) const
	{
		ASSERT(::IsWindow(m_hWnd));
		return ::GetWindowLongPtr(m_hWnd, nIndex);
	}

	LONG_PTR GetWindowLongPtr(int nIndex) const
	{
		ASSERT(::IsWindow(m_hWnd));
		return ::GetWindowLongPtr(m_hWnd, nIndex);
	}

#else //WIN32
	LONG GetWindowLong(int nIndex) const
	{
		ASSERT(::IsWindow(m_hWnd));
		return ::GetWindowLong(m_hWnd, nIndex);
	}
#endif //_WIN64

	//@cmember
	/* Set LONG data item associated with window. */

#ifdef _WIN64
	LONG_PTR SetWindowLong(int nIndex, LONG dwNewLong)
	{
		ASSERT(::IsWindow(m_hWnd));
		return ::SetWindowLongPtr(m_hWnd, nIndex, dwNewLong);
	}

	LONG_PTR SetWindowLongPtr(int nIndex, LONG dwNewLong)
	{
		ASSERT(::IsWindow(m_hWnd));
		return ::SetWindowLongPtr(m_hWnd, nIndex, dwNewLong);
	}
	
#else //WIN32
	LONG SetWindowLong(int nIndex, LONG dwNewLong)
	{
		ASSERT(::IsWindow(m_hWnd));
		return ::SetWindowLong(m_hWnd, nIndex, dwNewLong);
	}
#endif

	//@cmember
	/* Get WORD data item associated with window. */
	WORD GetWindowWord(int nIndex) const
	{
		ASSERT(::IsWindow(m_hWnd));
		return ::GetWindowWord(m_hWnd, nIndex);
	}

	//@cmember
	/* Set WORD data item associated with window. */
	WORD SetWindowWord(int nIndex, WORD wNewWord)
	{
		ASSERT(::IsWindow(m_hWnd));
		return ::SetWindowWord(m_hWnd, nIndex, wNewWord);
	}

	// Message Functions

	//@cmember
	/* Send a message to the window. */
	LRESULT SendMessage(UINT message, WPARAM wParam = 0, LPARAM lParam = 0)
	{
		ASSERT(::IsWindow(m_hWnd));
		return ::SendMessage(m_hWnd,message,wParam,lParam);
	}

	//@cmember
	/* Post a message to the window. */
	BOOL PostMessage(UINT message, WPARAM wParam = 0, LPARAM lParam = 0)
	{
		ASSERT(::IsWindow(m_hWnd));
		return ::PostMessage(m_hWnd,message,wParam,lParam);
	}

	//@cmember
	/* Send notification message to the window. */
	BOOL SendNotifyMessage(UINT message, WPARAM wParam = 0, LPARAM lParam = 0)
	{
		ASSERT(::IsWindow(m_hWnd));
		return ::SendNotifyMessage(m_hWnd, message, wParam, lParam);
	}

	// Window Text Functions

	//@cmember
	/* Set text associated with window. */
	BOOL SetWindowText(LPCTSTR lpszString)
	{
		ASSERT(::IsWindow(m_hWnd));
		return ::SetWindowText(m_hWnd, lpszString);
	}

	//@cmember
	/* Get text associated with window. */
	int GetWindowText(LPTSTR lpszStringBuf, int nMaxCount) const
	{
		ASSERT(::IsWindow(m_hWnd));
		return ::GetWindowText(m_hWnd, lpszStringBuf, nMaxCount);
	}

	//@cmember
	/* Get length of text associated with window. */
	int GetWindowTextLength() const
	{
		ASSERT(::IsWindow(m_hWnd));
		return ::GetWindowTextLength(m_hWnd);
	}

	// Font Functions

	//@cmember
	/* Set the font associated with the window. */
	void SetFont(HFONT hFont, BOOL bRedraw = TRUE)
	{
		ASSERT(::IsWindow(m_hWnd));
		::SendMessage(m_hWnd, WM_SETFONT, (WPARAM)hFont, MAKELPARAM(bRedraw, 0));
	}

	//@cmember
	/* Get the font associated with the window. */
	HFONT GetFont() const
	{
		ASSERT(::IsWindow(m_hWnd));
		return (HFONT)::SendMessage(m_hWnd, WM_GETFONT, 0, 0);
	}

	// Menu Functions (non-child windows only)

	//@cmember
	/* Get the menu associated with the window. */
	HMENU GetMenu() const
	{
		ASSERT(::IsWindow(m_hWnd));
		return ::GetMenu(m_hWnd);
	}

	//@cmember
	/* Set the menu associated with the window. */
	BOOL SetMenu(HMENU hMenu)
	{
		ASSERT(::IsWindow(m_hWnd));
		return ::SetMenu(m_hWnd, hMenu);
	}

	// Window Size and Position Functions

	//@cmember
	/* Position the window. */
	BOOL MoveWindow(int x, int y, int nWidth, int nHeight, BOOL bRepaint = TRUE)
	{
		ASSERT(::IsWindow(m_hWnd));
		return ::MoveWindow(m_hWnd, x, y, nWidth, nHeight, bRepaint);
	}

	//@cmember
	/* Position the window. */
	BOOL MoveWindow(LPCRECT lpRect, BOOL bRepaint = TRUE)
	{
		ASSERT(::IsWindow(m_hWnd));
		return ::MoveWindow(m_hWnd, lpRect->left, lpRect->top, lpRect->right - lpRect->left, lpRect->bottom - lpRect->top, bRepaint);
	}

	//@cmember
	/* Position the window. */
	BOOL SetWindowPos(HWND hWndInsertAfter, int x, int y, int cx, int cy, UINT nFlags)
	{
		ASSERT(::IsWindow(m_hWnd));
		return ::SetWindowPos(m_hWnd, hWndInsertAfter, x, y, cx, cy, nFlags);
	}

	//@cmember
	/* Position the window. */
	BOOL SetWindowPos(HWND hWndInsertAfter, LPCRECT lpRect, UINT nFlags)
	{
		ASSERT(::IsWindow(m_hWnd));
		return ::SetWindowPos(m_hWnd, hWndInsertAfter, lpRect->left, lpRect->top, lpRect->right - lpRect->left, lpRect->bottom - lpRect->top, nFlags);
	}

	//@cmember
	/* Get bounding rectangle of window. */
	BOOL GetWindowRect(LPRECT lpRect) const
	{
		ASSERT(::IsWindow(m_hWnd));
		return ::GetWindowRect(m_hWnd, lpRect);
	}

	//@cmember
	/* Get bounding rectangle of client area. */
	BOOL GetClientRect(LPRECT lpRect) const
	{
		ASSERT(::IsWindow(m_hWnd));
		return ::GetClientRect(m_hWnd, lpRect);
	}

	// Coordinate Mapping Functions

	//@cmember
	/* Convert point from client to screen coordinates. */
	BOOL ClientToScreen(LPPOINT lpPoint) const
	{
		ASSERT(::IsWindow(m_hWnd));
		return ::ClientToScreen(m_hWnd, lpPoint);
	}

	//@cmember
	/* Convert rectangle from client to screen coordinates. */
	BOOL ClientToScreen(LPRECT lpRect) const
	{
		ASSERT(::IsWindow(m_hWnd));
		if(!::ClientToScreen(m_hWnd, (LPPOINT)lpRect))
			return FALSE;
		return ::ClientToScreen(m_hWnd, ((LPPOINT)lpRect)+1);
	}

	//@cmember
	/* Convert point from screen to client coordinates. */
	BOOL ScreenToClient(LPPOINT lpPoint) const
	{
		ASSERT(::IsWindow(m_hWnd));
		return ::ScreenToClient(m_hWnd, lpPoint);
	}

	//@cmember
	/* Convert rectangle from screen to client coordinates. */
	BOOL ScreenToClient(LPRECT lpRect) const
	{
		ASSERT(::IsWindow(m_hWnd));
		if(!::ScreenToClient(m_hWnd, (LPPOINT)lpRect))
			return FALSE;
		return ::ScreenToClient(m_hWnd, ((LPPOINT)lpRect)+1);
	}

	// Update and Painting Functions

	//@cmember
	/* Get a DC. */
	HDC GetDC()
	{
		ASSERT(::IsWindow(m_hWnd));
		return ::GetDC(m_hWnd);
	}

	//@cmember
	/* Get a window DC. */
	HDC GetWindowDC()
	{
		ASSERT(::IsWindow(m_hWnd));
		return ::GetWindowDC(m_hWnd);
	}

	//@cmember
	/* Release a DC. */
	int ReleaseDC(HDC hDC)
	{
		ASSERT(::IsWindow(m_hWnd));
		return ::ReleaseDC(m_hWnd, hDC);
	}

	//@cmember
	/* Force a window update. */
	BOOL UpdateWindow()
	{
		ASSERT(::IsWindow(m_hWnd));
		return ::UpdateWindow(m_hWnd);
	}

	//@cmember
	/* Set redraw. */
	void SetRedraw(BOOL bRedraw = TRUE)
	{
		ASSERT(::IsWindow(m_hWnd));
		::SendMessage(m_hWnd, WM_SETREDRAW, (WPARAM)bRedraw, 0);
	}

	//@cmember
	/* Get current update rectangle. */
	BOOL GetUpdateRect(LPRECT lpRect, BOOL bErase = FALSE)
	{
		ASSERT(::IsWindow(m_hWnd));
		return ::GetUpdateRect(m_hWnd, lpRect, bErase);
	}

	//@cmember
	/* Get current update region. */
	int GetUpdateRgn(HRGN hRgn, BOOL bErase = FALSE)
	{
		ASSERT(::IsWindow(m_hWnd));
		return ::GetUpdateRgn(m_hWnd, hRgn, bErase);
	}

	//@cmember
	/* Invalidate the window. */
	BOOL Invalidate(BOOL bErase = TRUE)
	{
		ASSERT(::IsWindow(m_hWnd));
		return ::InvalidateRect(m_hWnd, NULL, bErase);
	}

	//@cmember
	/* Invalidate a rectangle. */
	BOOL InvalidateRect(LPCRECT lpRect, BOOL bErase = TRUE)
	{
		ASSERT(::IsWindow(m_hWnd));
		return ::InvalidateRect(m_hWnd, lpRect, bErase);
	}

	//@cmember
	/* Validate a rectangle. */
	BOOL ValidateRect(LPCRECT lpRect)
	{
		ASSERT(::IsWindow(m_hWnd));
		return ::ValidateRect(m_hWnd, lpRect);
	}

	//@cmember
	/* Invalidate a region. */
	void InvalidateRgn(HRGN hRgn, BOOL bErase = TRUE)
	{
		ASSERT(::IsWindow(m_hWnd));
		::InvalidateRgn(m_hWnd, hRgn, bErase);
	}

	//@cmember
	/* Validate a region. */
	BOOL ValidateRgn(HRGN hRgn)
	{
		ASSERT(::IsWindow(m_hWnd));
		return ::ValidateRgn(m_hWnd, hRgn);
	}

	//@cmember
	/* Make the window visible. */
	BOOL ShowWindow(int nCmdShow)
	{
		ASSERT(::IsWindow(m_hWnd));
		return ::ShowWindow(m_hWnd, nCmdShow);
	}

	//@cmember
	/* Determine if window is visible. */
	BOOL IsWindowVisible() const
	{
		ASSERT(::IsWindow(m_hWnd));
		return ::IsWindowVisible(m_hWnd);
	}

	//@cmember
	/* Force the window to redraw. */
	BOOL RedrawWindow(LPCRECT lpRectUpdate = NULL, HRGN hRgnUpdate = NULL, UINT flags = RDW_INVALIDATE | RDW_UPDATENOW | RDW_ERASE)
	{
		ASSERT(::IsWindow(m_hWnd));
		return ::RedrawWindow(m_hWnd, lpRectUpdate, hRgnUpdate, flags);
	}

	// Window State Functions

	//@cmember
	/* Determine if window is enabled. */
	BOOL IsWindowEnabled() const
	{
		ASSERT(::IsWindow(m_hWnd));
		return ::IsWindowEnabled(m_hWnd);
	}

	//@cmember
	/* Enable the window. */
	BOOL EnableWindow(BOOL bEnable = TRUE)
	{
		ASSERT(::IsWindow(m_hWnd));
		return ::EnableWindow(m_hWnd, bEnable);
	}

	/////////////////////////////////////////////////////////////////////////
	// Internal helper functions subject to change.
public:
	SFL_PROPERTY_MAP(CODWndComponent)
private:
	/* Registers property meta-data. */
	bool RegisterProperties();

// Implementation
public:
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif //_DEBUG
};

/////////////////////////////////////////////////////////////////////////////
// CODWndComponent inline methods

//@mfunc Set the local bounds of the component.
//@rdesc void
//@parm Bounding rectangle in local coordinates.
//@comm The local bounds are the bounds of the component prior
// to any transformations (translation, rotation, scaling).
inline void CODWndComponent::SetLocalBounds(const CRect& rcLocal)
{
	m_rcLocal = rcLocal;
}

/////////////////////////////////////////////////////////////////////////////
// CODControlComponent
//
//@class This class encapsulates dialog controls as components. It extends
// the base <c CODWndComponent> with a control ID that is used to identify
// the control on a dialog. The control ID is bundled with command messages
// in order to identify the control that fired a given command.
//
//@base public | CODWndComponent
//
class CODControlComponent : public CODWndComponent
{
	DECLARE_SERIAL(CODControlComponent)

// Construction/Destruction
public:
	//@cmember
	/* Constructor. */
	CODControlComponent(const UINT nCtlID = 1);
	//@cmember
	/* Copy constructor. */
	CODControlComponent(const CODControlComponent& src);
	//@cmember
	/* Destructor. */
	virtual ~CODControlComponent();

// Attributes
protected:
	//@cmember
	/* Control ID. */
	UINT m_nCtlID;

// Operations
public:

	//@cmember
	/* Sets the control ID. */
	void SetControlID(const UINT nCtlID);

	//@cmember
	/* Gets the control ID. */
	UINT GetControlID() const;

	//@cmember
	/* Assignment operator. */
	CODControlComponent& operator=(const CODControlComponent& src);

	//@cmember
	/* Creates a copy of this component. */
	virtual CODComponent* Dup() const;

	//@cmember
	/* Serializes the control component. */
	virtual void Serialize(CArchive& ar);

	/////////////////////////////////////////////////////////////////////////
	// Internal helper functions subject to change.
public:
	SFL_PROPERTY_MAP(CODControlComponent)
private:
	/* Registers property meta-data. */
	bool RegisterProperties();

// Implementation
public:
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif //_DEBUG
};

/////////////////////////////////////////////////////////////////////////////
// CODEditComponent
//
//@class This is a windowed component class that encapsulates an edit
// control. It overrides the <mf CODWndComponent::CreateWnd> and creates
// an edit control.
//
// This class contains a number of functions that are simple wrappers
// around Windows API functions that take a window handle. For complete
// documentation on the wrapper functions, consult the Windows API
// documentation.
//
//@base public | CODControlComponent
//
class CODEditComponent : public CODControlComponent
{
	DECLARE_SERIAL(CODEditComponent)

// Construction/Destruction
public:
	//@cmember
	/* Constructor. */
	CODEditComponent(const UINT nCtlID = 1);
	//@cmember
	/* Copy constructor. */
	CODEditComponent(const CODEditComponent& src);
	//@cmember
	/* Destructor. */
	virtual ~CODEditComponent();

// Operations
public:

	//@cmember
	/* Creates and returns a window object to caller. */
	virtual BOOL CreateWnd(HWND hParent);

	//@cmember
	/* Assignment operator. */
	CODEditComponent& operator=(const CODEditComponent& src);

	//@cmember
	/* Creates a copy of this component. */
	virtual CODComponent* Dup() const;

	//@cmember
	/* Serializes the window component. */
	virtual void Serialize(CArchive& ar);

	/////////////////////////////////////////////////////////////////////////
	// Window handle wrapper functions

	//@cmember
	/* Call this function to determine if the last edit operation can be undone. */
	BOOL CanUndo() const
	{
		ASSERT(::IsWindow(m_hWnd));
		return (BOOL)::SendMessage(m_hWnd, EM_CANUNDO, 0, 0L);
	}
	//@cmember
	/* This method retrieves the number of lines in a multiple-line edit control. */
	int GetLineCount() const
	{
		ASSERT(::IsWindow(m_hWnd));
		return (int)::SendMessage(m_hWnd, EM_GETLINECOUNT, 0, 0L);
	}
	//@cmember
	/* This method determines whether the contents of an edit control have been modified. */
	BOOL GetModify() const
	{
		ASSERT(::IsWindow(m_hWnd));
		return (BOOL)::SendMessage(m_hWnd, EM_GETMODIFY, 0, 0L);
	}
	//@cmember
	/* This method sets or clears the modified flag for an edit control. */
	void SetModify(BOOL bModified = TRUE)
	{
		ASSERT(::IsWindow(m_hWnd));
		::SendMessage(m_hWnd, EM_SETMODIFY, bModified, 0L);
	}
	//@cmember
	/* Call this function to get the formatting rectangle of an edit control. */
	void GetRect(LPRECT lpRect) const
	{
		ASSERT(::IsWindow(m_hWnd));
		::SendMessage(m_hWnd, EM_GETRECT, 0, (LPARAM)lpRect);
	}
	//@cmember
	/* Gets the starting and ending character positions of the current selection in an edit control. */
	DWORD GetSel() const
	{
		ASSERT(::IsWindow(m_hWnd));
		return static_cast<int>(::SendMessage(m_hWnd, EM_GETSEL, 0, 0L));
	}
	//@cmember
	/* Gets the starting and ending character positions of the current selection in an edit control. */
	void GetSel(int& nStartChar, int& nEndChar) const
	{
		ASSERT(::IsWindow(m_hWnd));
		::SendMessage(m_hWnd, EM_GETSEL, (WPARAM)&nStartChar, (LPARAM)&nEndChar);
	}
	//@cmember
	/* Retrieves a handle to the memory currently allocated for a multiple-line edit control. */
	HLOCAL GetHandle() const
	{
		ASSERT(::IsWindow(m_hWnd));
		return (HLOCAL)::SendMessage(m_hWnd, EM_GETHANDLE, 0, 0L);
	}
	//@cmember
	/* Sets the handle to the local memory that will be used by a multiple-line edit control. */
	void SetHandle(HLOCAL hBuffer)
	{
		ASSERT(::IsWindow(m_hWnd));
		::SendMessage(m_hWnd, EM_SETHANDLE, (WPARAM)hBuffer, 0L);
	}
	//@cmember
	/* Sets the left and right margins of the edit control. */
	void SetMargins(UINT nLeft, UINT nRight)
	{
		ASSERT(::IsWindow(m_hWnd));
		::SendMessage(m_hWnd, EM_SETMARGINS, EC_LEFTMARGIN|EC_RIGHTMARGIN, MAKELONG(nLeft, nRight));
	}
	//@cmember
	/* Gets the left and right margins of the edit control. */
	DWORD GetMargins() const
	{
		ASSERT(::IsWindow(m_hWnd));
		return (DWORD)::SendMessage(m_hWnd, EM_GETMARGINS, 0, 0L);
	}
	//@cmember
	/* Sets the maximum amount of text this edit control can contain. */
	void SetLimitText(UINT nMax)
	{
		ASSERT(::IsWindow(m_hWnd));
		::SendMessage(m_hWnd, EM_SETLIMITTEXT, nMax, 0L);
	}
	//@cmember
	/* Gets the maximum amount of text this edit control can contain. */
	UINT GetLimitText() const
	{
		ASSERT(::IsWindow(m_hWnd));
		return (UINT)::SendMessage(m_hWnd, EM_GETLIMITTEXT, 0, 0L);
	}
	//@cmember
	/* Retrieves the coordinates of the upper-left corner of a specified character index. */
	POINT PosFromChar(UINT nChar) const
	{
		ASSERT(::IsWindow(m_hWnd));
		POINT point;
		::SendMessage(m_hWnd, EM_POSFROMCHAR, (WPARAM)&point, (LPARAM)nChar);
		return point;
	}
	//@cmember
	/* Retrieves the line and character indices for the character closest to a specified position. */
	int CharFromPos(POINT pt) const
	{
		ASSERT(::IsWindow(m_hWnd));
		return (int)::SendMessage(m_hWnd, EM_CHARFROMPOS, 0, MAKELPARAM(pt.x, pt.y));
	}

	// NOTE: first word in lpszBuffer must contain the size of the buffer!
	//@cmember
	/* Retrieves a line of text from an edit control.*/
	int GetLine(int nIndex, LPTSTR lpszBuffer) const
	{
		ASSERT(::IsWindow(m_hWnd));
		return (int)::SendMessage(m_hWnd, EM_GETLINE, nIndex, (LPARAM)lpszBuffer);
	}
	//@cmember
	/* Retrieves a line of text from an edit control. */
	int GetLine(int nIndex, LPTSTR lpszBuffer, int nMaxLength) const
	{
		ASSERT(::IsWindow(m_hWnd));
		*(LPWORD)lpszBuffer = (WORD)nMaxLength;
		return (int)::SendMessage(m_hWnd, EM_GETLINE, nIndex, (LPARAM)lpszBuffer);
	}

	//@cmember
	/* Clears the undo flag of an edit control. */
	void EmptyUndoBuffer()
	{
		ASSERT(::IsWindow(m_hWnd));
		::SendMessage(m_hWnd, EM_EMPTYUNDOBUFFER, 0, 0L);
	}
	//@cmember
	/* Sets the formatting of an edit control. */
	BOOL FmtLines(BOOL bAddEOL)
	{
		ASSERT(::IsWindow(m_hWnd));
		return (BOOL)::SendMessage(m_hWnd, EM_FMTLINES, bAddEOL, 0L);
	}
	//@cmember
	/* Limits the length of the text that the user may enter into an edit control. */
	void LimitText(int nChars = 0)
	{
		ASSERT(::IsWindow(m_hWnd));
		::SendMessage(m_hWnd, EM_LIMITTEXT, nChars, 0L);
	}
	//@cmember
	/* Retrieves the line number of the line that contains the specified character index. */
	int LineFromChar(int nIndex = -1) const
	{
		ASSERT(::IsWindow(m_hWnd));
		return (int)::SendMessage(m_hWnd, EM_LINEFROMCHAR, nIndex, 0L);
	}
	//@cmember
	/* Retrieves the character index of a line within a multiple-line edit control. */
	int LineIndex(int nLine = -1) const
	{
		ASSERT(::IsWindow(m_hWnd));
		return (int)::SendMessage(m_hWnd, EM_LINEINDEX, nLine, 0L);
	}
	//@cmember
	/* Retrieves the length of a line in an edit control. */
	int LineLength(int nLine = -1) const
	{
		ASSERT(::IsWindow(m_hWnd));
		return (int)::SendMessage(m_hWnd, EM_LINELENGTH, nLine, 0L);
	}
	//@cmember
	/* Scrolls the text of a multiple-line edit control. */
	void LineScroll(int nLines, int nChars = 0)
	{
		ASSERT(::IsWindow(m_hWnd));
		::SendMessage(m_hWnd, EM_LINESCROLL, nChars, nLines);
	}
	//@cmember
	/* Replaces the current selection in an edit control with the specified text. */
	void ReplaceSel(LPCTSTR lpszNewText, BOOL bCanUndo = FALSE)
	{
		ASSERT(::IsWindow(m_hWnd));
		::SendMessage(m_hWnd, EM_REPLACESEL, (WPARAM) bCanUndo, (LPARAM)lpszNewText);
	}
	//@cmember
	/* Sets or removes a password character displayed in an edit control when the user enters text. */
	void SetPasswordChar(TCHAR ch)
	{
		ASSERT(::IsWindow(m_hWnd));
		::SendMessage(m_hWnd, EM_SETPASSWORDCHAR, ch, 0L);
	}
	//@cmember
	/* Sets the formatting rectangle of a multiple-line edit control and updates the control. */
	void SetRect(LPCRECT lpRect)
	{
		ASSERT(::IsWindow(m_hWnd));
		::SendMessage(m_hWnd, EM_SETRECT, 0, (LPARAM)lpRect);
	}
	//@cmember
	/* Sets the formatting rectangle of a multiple-line edit control without redrawing the control window. */
	void SetRectNP(LPCRECT lpRect)
	{
		ASSERT(::IsWindow(m_hWnd));
		::SendMessage(m_hWnd, EM_SETRECTNP, 0, (LPARAM)lpRect);
	}
	//@cmember
	/* Selects a range of characters in an edit control. */
	void SetSel(DWORD dwSelection, BOOL bNoScroll = FALSE)
	{
		ASSERT(::IsWindow(m_hWnd));
		::SendMessage(m_hWnd, EM_SETSEL, LOWORD(dwSelection), HIWORD(dwSelection));
		if(!bNoScroll)
			::SendMessage(m_hWnd, EM_SCROLLCARET, 0, 0L);
	}
	//@cmember
	/* Selects a range of characters in an edit control. */
	void SetSel(int nStartChar, int nEndChar, BOOL bNoScroll = FALSE)
	{
		ASSERT(::IsWindow(m_hWnd));
		::SendMessage(m_hWnd, EM_SETSEL, nStartChar, nEndChar);
		if(!bNoScroll)
			::SendMessage(m_hWnd, EM_SCROLLCARET, 0, 0L);
	}
	//@cmember
	/* Sets the tab stops in a multiple-line edit control. */
	BOOL SetTabStops(int nTabStops, LPINT rgTabStops)
	{
		ASSERT(::IsWindow(m_hWnd));
		return (BOOL)::SendMessage(m_hWnd, EM_SETTABSTOPS, nTabStops, (LPARAM)rgTabStops);
	}
	//@cmember
	/* Sets the tab stops in a multiple-line edit control. */
	BOOL SetTabStops()
	{
		ASSERT(::IsWindow(m_hWnd));
		return static_cast<int>(::SendMessage(m_hWnd, EM_SETTABSTOPS, 0, 0L));
	}
	//@cmember
	/* Sets the tab stops in a multiple-line edit control. */
	BOOL SetTabStops(const int& cxEachStop)  
	{
		ASSERT(::IsWindow(m_hWnd));
		return (BOOL)::SendMessage(m_hWnd, EM_SETTABSTOPS, 1, (LPARAM)(LPINT)&cxEachStop);
	}

	// Additional operations
	//@cmember
	/* Scrolls the caret into view. */
	void ScrollCaret()
	{
		ASSERT(::IsWindow(m_hWnd));
		::SendMessage(m_hWnd, EM_SCROLLCARET, 0, 0L);
	}
	//@cmember
	/* Insert text at the given location in the edit control. */
	void InsertText(int nInsertAfterChar, LPCTSTR lpstrText, BOOL bNoScroll = FALSE, BOOL bCanUndo = FALSE)
	{
		SetSel(nInsertAfterChar, nInsertAfterChar, bNoScroll);
		ReplaceSel(lpstrText, bCanUndo);
	}
	//@cmember
	/* Appends text to the current contents of the edit control. */
	void AppendText(LPCTSTR lpstrText, BOOL bNoScroll = FALSE, BOOL bCanUndo = FALSE)
	{
		InsertText(GetWindowTextLength(), lpstrText, bNoScroll, bCanUndo);
	}

	// Clipboard operations
	//@cmember
	/* Undo the last operation in the edit control. */
	BOOL Undo()
	{
		ASSERT(::IsWindow(m_hWnd));
		return (BOOL)::SendMessage(m_hWnd, EM_UNDO, 0, 0L);
	}
	//@cmember
	/* Deletes the current selection in the edit control. */
	void Clear()
	{
		ASSERT(::IsWindow(m_hWnd));
		::SendMessage(m_hWnd, WM_CLEAR, 0, 0L);
	}
	//@cmember
	/* Copies the current selection in the edit control to the Clipboard. */
	void Copy()
	{
		ASSERT(::IsWindow(m_hWnd));
		::SendMessage(m_hWnd, WM_COPY, 0, 0L);
	}
	//@cmember
	/* Deletes the current selection in the edit control and copies it to the Clipboard. */
	void Cut()
	{
		ASSERT(::IsWindow(m_hWnd));
		::SendMessage(m_hWnd, WM_CUT, 0, 0L);
	}
	//@cmember
	/* Inserts the data from the Clipboard into the edit control at the current cursor position. */
	void Paste()
	{
		ASSERT(::IsWindow(m_hWnd));
		::SendMessage(m_hWnd, WM_PASTE, 0, 0L);
	}

	//@cmember
	/* Sets a flag which determines if the edit control is read-only. */
	BOOL SetReadOnly(BOOL bReadOnly = TRUE)
	{
		ASSERT(::IsWindow(m_hWnd));
		return (BOOL)::SendMessage(m_hWnd, EM_SETREADONLY, bReadOnly, 0L);
	}
	//@cmember
	/* Gets the index of the topmost visible line in the edit control. */
	int GetFirstVisibleLine() const
	{
		ASSERT(::IsWindow(m_hWnd));
		return (int)::SendMessage(m_hWnd, EM_GETFIRSTVISIBLELINE, 0, 0L);
	}
	//@cmember
	/* Gets the current password character in the edit control. */
	TCHAR GetPasswordChar() const
	{
		ASSERT(::IsWindow(m_hWnd));
		return (TCHAR)::SendMessage(m_hWnd, EM_GETPASSWORDCHAR, 0, 0L);
	}

	/////////////////////////////////////////////////////////////////////////
	// Internal helper functions subject to change.
public:
	SFL_PROPERTY_MAP(CODEditComponent)
private:
	/* Registers property meta-data. */
	bool RegisterProperties();

// Implementation
public:
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif //_DEBUG
};

/////////////////////////////////////////////////////////////////////////////
// CODButtonComponent
//
//@class This is a windowed component class that encapsulates an button
// control. It overrides the <mf CODWndComponent::CreateWnd> and creates
// an button control.
//
// This class contains a number of functions that are simple wrappers
// around Windows API functions that take a window handle. For complete
// documentation on the wrapper functions, consult the Windows API
// documentation.
//
//@base public | CODControlComponent
//
class CODButtonComponent : public CODControlComponent
{
	DECLARE_SERIAL(CODButtonComponent)

// Construction/Destruction
public:
	//@cmember
	/* Constructor. */
	CODButtonComponent(const UINT nCtlID = 1);
	//@cmember
	/* Copy constructor. */
	CODButtonComponent(const CODButtonComponent& src);
	//@cmember
	/* Destructor. */
	virtual ~CODButtonComponent();

// Operations
public:

	//@cmember
	/* Creates and returns a window object to caller. */
	virtual BOOL CreateWnd(HWND hParent);

	//@cmember
	/* Assignment operator. */
	CODButtonComponent& operator=(const CODButtonComponent& src);

	//@cmember
	/* Creates a copy of this component. */
	virtual CODComponent* Dup() const;

	//@cmember
	/* Serializes the window component. */
	virtual void Serialize(CArchive& ar);

	/////////////////////////////////////////////////////////////////////////
	// Window handle wrapper functions

	//@cmember
	/* Retrieves the check state, highlight state, and focus state of a button control. */
	UINT GetState() const
	{
		ASSERT(::IsWindow(m_hWnd));
		return (UINT)::SendMessage(m_hWnd, BM_GETSTATE, 0, 0L);
	}
	//@cmember
	/* Sets the highlighting state of a button control. */
	void SetState(BOOL bHighlight)
	{
		ASSERT(::IsWindow(m_hWnd));
		::SendMessage(m_hWnd, BM_SETSTATE, bHighlight, 0L);
	}
	//@cmember
	/* Retrieves the check state of a button control. */
	int GetCheck() const
	{
		ASSERT(::IsWindow(m_hWnd));
		return (int)::SendMessage(m_hWnd, BM_GETCHECK, 0, 0L);
	}
	//@cmember
	/* Sets the check state of a button control. */
	void SetCheck(int nCheck)
	{
		ASSERT(::IsWindow(m_hWnd));
		::SendMessage(m_hWnd, BM_SETCHECK, nCheck, 0L);
	}
	//@cmember
	/* Retrieves information about the button control style. */
	UINT GetButtonStyle() const
	{
		ASSERT(::IsWindow(m_hWnd));
#ifdef _WIN64
		return static_cast<UINT>(::GetWindowLongPtr(m_hWnd,GWL_STYLE)) & 0xff;
#else //WIN32
		return (UINT)::GetWindowLong(m_hWnd, GWL_STYLE) & 0xff;
#endif //WIN64
	}
	//@cmember
	/* Changes the style of a button. */
	void SetButtonStyle(UINT nStyle, BOOL bRedraw = TRUE)
	{
		ASSERT(::IsWindow(m_hWnd));
		::SendMessage(m_hWnd, BM_SETSTYLE, nStyle, (LPARAM)bRedraw);
	}

	//@cmember
	/* Specifies an icon to be displayed on the button. */
	HICON SetIcon(HICON hIcon)
	{
		ASSERT(::IsWindow(m_hWnd));
		return (HICON)::SendMessage(m_hWnd, BM_SETIMAGE, IMAGE_ICON, (LPARAM)hIcon);
	}
	//@cmember
	/* Retrieves the handle of the icon previously set with SetIcon. */
	HICON GetIcon() const
	{
		ASSERT(::IsWindow(m_hWnd));
		return (HICON)::SendMessage(m_hWnd, BM_GETIMAGE, IMAGE_ICON, 0L);
	}
	//@cmember
	/* Specifies a bitmap to be displayed on the button. */
	HBITMAP SetBitmap(HBITMAP hBitmap)
	{
		ASSERT(::IsWindow(m_hWnd));
		return (HBITMAP)::SendMessage(m_hWnd, BM_SETIMAGE, IMAGE_BITMAP, (LPARAM)hBitmap);
	}
	//@cmember
	/* Retrieves the handle of the bitmap previously set with SetBitmap. */
	HBITMAP GetBitmap() const
	{
		ASSERT(::IsWindow(m_hWnd));
		return (HBITMAP)::SendMessage(m_hWnd, BM_GETIMAGE, IMAGE_BITMAP, 0L);
	}
	//@cmember
	/* Specifies a cursor image to be displayed on the button.*/
	HCURSOR SetCursor(HCURSOR hCursor)
	{
		ASSERT(::IsWindow(m_hWnd));
		return (HCURSOR)::SendMessage(m_hWnd, BM_SETIMAGE, IMAGE_CURSOR, (LPARAM)hCursor);
	}
	//@cmember
	/* Specifies a cursor image to be displayed on the button. */
	HCURSOR GetCursor()
	{
		ASSERT(::IsWindow(m_hWnd));
		return (HCURSOR)::SendMessage(m_hWnd, BM_GETIMAGE, IMAGE_CURSOR, 0L);
	}

	/////////////////////////////////////////////////////////////////////////
	// Internal helper functions subject to change.
public:
	SFL_PROPERTY_MAP(CODButtonComponent)
private:
	/* Registers property meta-data. */
	bool RegisterProperties();

// Implementation
public:
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif //_DEBUG
};

/////////////////////////////////////////////////////////////////////////////
// CODRichEditComponent
//
//@class This is a windowed component class that encapsulates a rich edit
// control. It overrides the <mf CODWndComponent::CreateWnd> and creates
// an rich edit control.
//
// This class contains a number of functions that are simple wrappers
// around Windows API functions that take a window handle. For complete
// documentation on the wrapper functions, consult the Windows API
// documentation.
//
//@base public | CODControlComponent
//
class CODRichEditComponent : public CODControlComponent
{
	DECLARE_SERIAL(CODRichEditComponent)

// Construction/Destruction
public:
	//@cmember
	/* Constructor. */
	CODRichEditComponent(const UINT nCtlID = 1);
	//@cmember
	/* Copy constructor. */
	CODRichEditComponent(const CODRichEditComponent& src);
	//@cmember
	/* Destructor. */
	virtual ~CODRichEditComponent();

// Operations
public:

	//@cmember
	/* Creates the window component. */
	virtual BOOL Create(const CRect& rcLocal);

	//@cmember
	/* Creates and returns a window object to caller. */
	virtual BOOL CreateWnd(HWND hParent);

	//@cmember
	/* Assignment operator. */
	CODRichEditComponent& operator=(const CODRichEditComponent& src);

	//@cmember
	/* Creates a copy of this component. */
	virtual CODComponent* Dup() const;

	//@cmember
	/* Serializes the window component. */
	virtual void Serialize(CArchive& ar);

	/////////////////////////////////////////////////////////////////////////
	// Window handle wrapper functions

	//@cmember
	/* Determines if an editing operation can be undone. */
	BOOL CanUndo() const
	{
		ASSERT(::IsWindow(m_hWnd));
		return (BOOL)::SendMessage(m_hWnd, EM_CANUNDO, 0, 0L);
	}
	//@cmember
	/* Retrieves the number of lines in the rich edit control. */
	int GetLineCount() const
	{
		ASSERT(::IsWindow(m_hWnd));
		return (int)::SendMessage(m_hWnd, EM_GETLINECOUNT, 0, 0L);
	}
	//@cmember
	/* Determines if the contents of this rich edit control have changed since the last save. */
	BOOL GetModify() const
	{
		ASSERT(::IsWindow(m_hWnd));
		return (BOOL)::SendMessage(m_hWnd, EM_GETMODIFY, 0, 0L);
	}
	//@cmember
	/* Sets the modification flag for the rich edit control. */
	void SetModify(BOOL bModified = TRUE)
	{
		ASSERT(::IsWindow(m_hWnd));
		::SendMessage(m_hWnd, EM_SETMODIFY, bModified, 0L);
	}
	//@cmember
	/* Retrieves the formatting rectangle for the rich edit control. */
	void GetRect(LPRECT lpRect) const
	{
		ASSERT(::IsWindow(m_hWnd));
		::SendMessage(m_hWnd, EM_GETRECT, 0, (LPARAM)lpRect);
	}
	//@cmember
	/* Determines the location of a given character within the rich edit control. */
	POINT GetCharPos(long lChar) const
	{
		ASSERT(::IsWindow(m_hWnd));
		POINT pt;
		::SendMessage(m_hWnd, EM_POSFROMCHAR, (WPARAM)&pt, (LPARAM)lChar);
		return pt;
	}
	//@cmember
	/* Sets the options for this rich edit control. */
	UINT SetOptions(WORD wOp, DWORD dwFlags)
	{
		ASSERT(::IsWindow(m_hWnd));
		return (UINT)::SendMessage(m_hWnd, EM_SETOPTIONS, (WPARAM)wOp, (LPARAM)dwFlags);
	}

	// NOTE: first word in lpszBuffer must contain the size of the buffer!
	//@cmember
	/* Retrieves a line of text from the rich edit control. */
	int GetLine(int nIndex, LPTSTR lpszBuffer) const
	{
		ASSERT(::IsWindow(m_hWnd));
		return (int)::SendMessage(m_hWnd, EM_GETLINE, nIndex, (LPARAM)lpszBuffer);
	}
	//@cmember
	/* Retrieves a line of text from the rich edit control. */
	int GetLine(int nIndex, LPTSTR lpszBuffer, int nMaxLength) const
	{
		ASSERT(::IsWindow(m_hWnd));
		*(LPINT)lpszBuffer = nMaxLength;
		return (int)::SendMessage(m_hWnd, EM_GETLINE, nIndex, (LPARAM)lpszBuffer);
	}

	//@cmember
	/* Determines if the contents of the Clipboard can be pasted into the rich edit control. */
	BOOL CanPaste(UINT nFormat = 0) const
	{
		ASSERT(::IsWindow(m_hWnd));
		return (BOOL)::SendMessage(m_hWnd, EM_CANPASTE, nFormat, 0L);
	}
	//@cmember
	/* Gets the current text selected in the rich edit control.  */
	void GetSel(long& nStartChar, long& nEndChar) const
	{
		ASSERT(::IsWindow(m_hWnd));
		CHARRANGE cr;
		::SendMessage(m_hWnd, EM_EXGETSEL, 0, (LPARAM)&cr);
		nStartChar = cr.cpMin;
		nEndChar = cr.cpMax;
	}
	//@cmember
	/* Gets the starting and ending positions of the current selection in the rich edit control. */
	void GetSel(CHARRANGE &cr) const
	{
		ASSERT(::IsWindow(m_hWnd));
		::SendMessage(m_hWnd, EM_EXGETSEL, 0, (LPARAM)&cr);
	}
	//@cmember
	/* Limits the amount of text a user can enter into the rich edit control. */
	void LimitText(long nChars = 0)
	{
		ASSERT(::IsWindow(m_hWnd));
		::SendMessage(m_hWnd, EM_EXLIMITTEXT, 0, nChars);
	}
	//@cmember
	/* Determines which line contains the given character. */
	long LineFromChar(long nIndex) const
	{
		ASSERT(::IsWindow(m_hWnd));
		return (long)::SendMessage(m_hWnd, EM_EXLINEFROMCHAR, 0, nIndex);
	}
	//@cmember
	/* Sets the selection in the rich edit control. */
	int SetSel(long nStartChar, long nEndChar)
	{
		ASSERT(::IsWindow(m_hWnd));
		CHARRANGE cr;
		cr.cpMin = nStartChar;
		cr.cpMax = nEndChar;
		return (int)::SendMessage(m_hWnd, EM_EXSETSEL, 0, (LPARAM)&cr);
	}
	//@cmember
	/* Sets the selection in the rich edit control. */
	int SetSel(CHARRANGE &cr)
	{
		ASSERT(::IsWindow(m_hWnd));
		return (int)::SendMessage(m_hWnd, EM_EXSETSEL, 0, (LPARAM)&cr);
	}
	//@cmember
	/* Retrieves the current default character formatting attributes in the rich edit control. */
	DWORD GetDefaultCharFormat(CHARFORMAT &cf) const
	{
		ASSERT(::IsWindow(m_hWnd));
		cf.cbSize = sizeof(CHARFORMAT);
		return (DWORD)::SendMessage(m_hWnd, EM_GETCHARFORMAT, 0, (LPARAM)&cf);
	}
	//@cmember
	/* Retrieves the character formatting attributes in the current selection in the rich edit control. */
	DWORD GetSelectionCharFormat(CHARFORMAT &cf) const
	{
		ASSERT(::IsWindow(m_hWnd));
		cf.cbSize = sizeof(CHARFORMAT);
		return (DWORD)::SendMessage(m_hWnd, EM_GETCHARFORMAT, 1, (LPARAM)&cf);
	}
	//@cmember
	/* Retrieves the event mask for the rich edit control. */
	long GetEventMask() const
	{
		ASSERT(::IsWindow(m_hWnd));
		return (long)::SendMessage(m_hWnd, EM_GETEVENTMASK, 0, 0L);
	}
	//@cmember
	/* Gets the current amount of text the rich edit control will accept. */
	long GetLimitText() const
	{
		ASSERT(::IsWindow(m_hWnd));
		return (long)::SendMessage(m_hWnd, EM_GETLIMITTEXT, 0, 0L);
	}
	//@cmember
	/* Retrieves the paragraph formatting attributes in the current selection in the rich edit control. */
	DWORD GetParaFormat(PARAFORMAT &pf) const
	{
		ASSERT(::IsWindow(m_hWnd));
		pf.cbSize = sizeof(PARAFORMAT);
		return (DWORD)::SendMessage(m_hWnd, EM_GETPARAFORMAT, 0, (LPARAM)&pf);
	}
	// richedit EM_GETSELTEXT is ANSI
	//@cmember
	/* Gets the text of the current selection in the rich edit control. */
	long GetSelText(LPSTR lpBuf) const
	{
		ASSERT(::IsWindow(m_hWnd));
		return (long)::SendMessage(m_hWnd, EM_GETSELTEXT, 0, (LPARAM)lpBuf);
	}
	//@cmember
	/* Retrieves the type of contents in the current selection in the rich edit control. */
	WORD GetSelectionType() const
	{
		ASSERT(::IsWindow(m_hWnd));
		return (WORD)::SendMessage(m_hWnd, EM_SELECTIONTYPE, 0, 0L);
	}
	//@cmember
	/* Sets the background color of the rich edit control. */
	COLORREF SetBackgroundColor(BOOL bSysColor, COLORREF cr)
	{
		ASSERT(::IsWindow(m_hWnd));
		return (COLORREF)::SendMessage(m_hWnd, EM_SETBKGNDCOLOR, bSysColor, cr);
	}
	//@cmember
	/* Sets the default character format in the rich edit control. */
	BOOL SetDefaultCharFormat(CHARFORMAT &cf)
	{
		ASSERT(::IsWindow(m_hWnd));
		cf.cbSize = sizeof(CHARFORMAT);
		return (BOOL)::SendMessage(m_hWnd, EM_SETCHARFORMAT, 0, (LPARAM)&cf);
	}
	//@cmember
	/* Sets the character formatting attributes in the current selection in the rich edit control. */
	BOOL SetSelectionCharFormat(CHARFORMAT &cf)
	{
		ASSERT(::IsWindow(m_hWnd));
		cf.cbSize = sizeof(CHARFORMAT);
		return (BOOL)::SendMessage(m_hWnd, EM_SETCHARFORMAT, SCF_SELECTION, (LPARAM)&cf);
	}
	//@cmember
	/* Sets the character formatting attributes in the current word in the rich edit control. */
	BOOL SetWordCharFormat(CHARFORMAT &cf)
	{
		ASSERT(::IsWindow(m_hWnd));
		cf.cbSize = sizeof(CHARFORMAT);
		return (BOOL)::SendMessage(m_hWnd, EM_SETCHARFORMAT, SCF_SELECTION|SCF_WORD, (LPARAM)&cf);
	}
	//@cmember
	/* Sets the event mask for the rich edit control. */
	DWORD SetEventMask(DWORD dwEventMask)
	{
		ASSERT(::IsWindow(m_hWnd));
		return (DWORD)::SendMessage(m_hWnd, EM_SETEVENTMASK, 0, dwEventMask);
	}
	//@cmember
	/* Sets the paragraph format for the rich edit control. */
	BOOL SetParaFormat(PARAFORMAT &pf)
	{
		ASSERT(::IsWindow(m_hWnd));
		pf.cbSize = sizeof(PARAFORMAT);
		return (BOOL)::SendMessage(m_hWnd, EM_SETPARAFORMAT, 0, (LPARAM)&pf);
	}
	//@cmember
	/* Sets the target output device for the rich edit control. */
	BOOL SetTargetDevice(HDC hDC, long lLineWidth)
	{
		ASSERT(::IsWindow(m_hWnd));
		return (BOOL)::SendMessage(m_hWnd, EM_SETTARGETDEVICE, (WPARAM)hDC, lLineWidth);
	}
	//@cmember
	/* Gets the length of the text in the rich edit control. */
	long GetTextLength() const
	{
		ASSERT(::IsWindow(m_hWnd));
		return (long)::SendMessage(m_hWnd, WM_GETTEXTLENGTH, 0, 0L);
	}
	//@cmember
	/* Sets the read-only option for the rich edit control. */
	BOOL SetReadOnly(BOOL bReadOnly = TRUE)
	{
		ASSERT(::IsWindow(m_hWnd));
		return (BOOL)::SendMessage(m_hWnd, EM_SETREADONLY, bReadOnly, 0L);
	}
	//@cmember
	/* Gets the index of the topmost visible line in the rich edit control. */
	int GetFirstVisibleLine() const
	{
		ASSERT(::IsWindow(m_hWnd));
		return (int)::SendMessage(m_hWnd, EM_GETFIRSTVISIBLELINE, 0, 0L);
	}

	//@cmember
	/* Empties the undo buffer in the rich edit control. */
	void EmptyUndoBuffer()
	{
		ASSERT(::IsWindow(m_hWnd));
		::SendMessage(m_hWnd, EM_EMPTYUNDOBUFFER, 0, 0L);
	}

	//@cmember
	/* Get the character index of a line within the rich edit control. */
	int LineIndex(int nLine = -1) const
	{
		ASSERT(::IsWindow(m_hWnd));
		return (int)::SendMessage(m_hWnd, EM_LINEINDEX, nLine, 0L);
	}
	//@cmember
	/* Get the line length of the specified line. */
	int LineLength(int nLine = -1) const
	{
		ASSERT(::IsWindow(m_hWnd));
		return (int)::SendMessage(m_hWnd, EM_LINELENGTH, nLine, 0L);
	}
	//@cmember
	/* Scroll the rich edit control. */
	BOOL LineScroll(int nLines, int nChars = 0)
	{
		ASSERT(::IsWindow(m_hWnd));
		return (BOOL)::SendMessage(m_hWnd, EM_LINESCROLL, nChars, nLines);
	}
	//@cmember
	/* Replace the current selection. */
	void ReplaceSel(LPCTSTR lpszNewText, BOOL bCanUndo = FALSE)
	{
		ASSERT(::IsWindow(m_hWnd));
		::SendMessage(m_hWnd, EM_REPLACESEL, (WPARAM) bCanUndo, (LPARAM)lpszNewText);
	}
	//@cmember
	/* Sets the formatting rectangle for the rich edit control.  */
	void SetRect(LPCRECT lpRect)
	{
		ASSERT(::IsWindow(m_hWnd));
		::SendMessage(m_hWnd, EM_SETRECT, 0, (LPARAM)lpRect);
	}

	//@cmember
	/* Displays a portion of the contents of the rich edit control. */
	BOOL DisplayBand(LPRECT pDisplayRect)
	{
		ASSERT(::IsWindow(m_hWnd));
		return (BOOL)::SendMessage(m_hWnd, EM_DISPLAYBAND, 0, (LPARAM)pDisplayRect);
	}
	//@cmember
	/* Locate text within the rich edit control. */
	long FindText(DWORD dwFlags, FINDTEXTEX* pFindText) const
	{
		ASSERT(::IsWindow(m_hWnd));
		return (long)::SendMessage(m_hWnd, EM_FINDTEXTEX, dwFlags, (LPARAM)pFindText);
	}
	//@cmember
	/* Format a specified range in the rich edit control. */
	long FormatRange(FORMATRANGE* pfr, BOOL bDisplay = TRUE)
	{
		ASSERT(::IsWindow(m_hWnd));
		return (long)::SendMessage(m_hWnd, EM_FORMATRANGE, (WPARAM)bDisplay, (LPARAM)pfr);
	}
	//@cmember
	/* Hide the current selection in the rich edit control. */
	void HideSelection(BOOL bHide, BOOL bPerm)
	{
		ASSERT(::IsWindow(m_hWnd));
		::SendMessage(m_hWnd, EM_HIDESELECTION, bHide, bPerm);
	}
	//@cmember
	/* Inserts the contents of the Clipboard into the rich edit control in the specified data format.  */
	void PasteSpecial(UINT nClipFormat, DWORD dvAspect = 0, HMETAFILE hMF = 0)
	{
		ASSERT(::IsWindow(m_hWnd));
		REPASTESPECIAL reps;
		reps.dwAspect = dvAspect;
		reps.dwParam = (SEC_DWORD)hMF;
		::SendMessage(m_hWnd, EM_PASTESPECIAL, nClipFormat, (LPARAM)&reps);
	}
	//@cmember
	/* Forces the rich edit control to send request resize messages.*/
	void RequestResize()
	{
		ASSERT(::IsWindow(m_hWnd));
		::SendMessage(m_hWnd, EM_REQUESTRESIZE, 0, 0L);
	}
	//@cmember
	/* Inserts text from an input stream. */
	long StreamIn(int nFormat, EDITSTREAM& es)
	{
		ASSERT(::IsWindow(m_hWnd));
		return (long)::SendMessage(m_hWnd, EM_STREAMIN, nFormat, (LPARAM)&es);
	}
	//@cmember
	/* Stores text from the rich edit control into an output stream. */
	long StreamOut(int nFormat, EDITSTREAM& es)
	{
		ASSERT(::IsWindow(m_hWnd));
		return (long)::SendMessage(m_hWnd, EM_STREAMOUT, nFormat, (LPARAM)&es);
	}

	// Additional operations
	//@cmember
	/* Scroll caret into view. */
	void ScrollCaret()
	{
		ASSERT(::IsWindow(m_hWnd));
		::SendMessage(m_hWnd, EM_SCROLLCARET, 0, 0L);
	}
	//@cmember
	/* Insert text into the rich edit control at after the specified character. */
	int InsertText(long nInsertAfterChar, LPCTSTR lpstrText, BOOL bCanUndo = FALSE)
	{
		int nRet = SetSel(nInsertAfterChar, nInsertAfterChar);
		ReplaceSel(lpstrText, bCanUndo);
		return nRet;
	}
	//@cmember
	/* Append text to the rich edit control. */
	int AppendText(LPCTSTR lpstrText, BOOL bCanUndo = FALSE)
	{
		return InsertText(GetWindowTextLength(), lpstrText, bCanUndo);
	}

	// Clipboard operations
	//@cmember
	/* Undo the last operation on the rich edit control. */
	BOOL Undo()
	{
		ASSERT(::IsWindow(m_hWnd));
		return (BOOL)::SendMessage(m_hWnd, EM_UNDO, 0, 0L);
	}
	//@cmember
	/* Empty the contents of the rich edit control. */
	void Clear()
	{
		ASSERT(::IsWindow(m_hWnd));
		::SendMessage(m_hWnd, WM_CLEAR, 0, 0L);
	}
	//@cmember
	/* Copy the contents of the rich edit control to the Clipboard. */
	void Copy()
	{
		ASSERT(::IsWindow(m_hWnd));
		::SendMessage(m_hWnd, WM_COPY, 0, 0L);
	}
	//@cmember
	/* Cut the current selection in the rich edit control and copy it to the clipboard. */
	void Cut()
	{
		ASSERT(::IsWindow(m_hWnd));
		::SendMessage(m_hWnd, WM_CUT, 0, 0L);
	}
	//@cmember
	/* Paste the contents of the Clipboard into the rich edit control. */
	void Paste()
	{
		ASSERT(::IsWindow(m_hWnd));
		::SendMessage(m_hWnd, WM_PASTE, 0, 0L);
	}

	// OLE support
	//@cmember
	/* Retrieves a pointer to the IRichEditOle interface for this rich edit control. */
	IRichEditOle* GetIRichEditOle() const
	{
		ASSERT(::IsWindow(m_hWnd));
		IRichEditOle *pRichItem = NULL;
		::SendMessage(m_hWnd, EM_GETOLEINTERFACE, 0, (LPARAM)&pRichItem);
		return pRichItem;
	}
	//@cmember
	/* Sets the IRichEditOleCallback COM object for this rich edit control. */
	BOOL SetOLECallback(IRichEditOleCallback* pCallback)
	{
		ASSERT(::IsWindow(m_hWnd));
		return (BOOL)::SendMessage(m_hWnd, EM_SETOLECALLBACK, 0, (LPARAM)pCallback);
	}

	/////////////////////////////////////////////////////////////////////////
	// Internal helper functions subject to change.
public:
	SFL_PROPERTY_MAP(CODRichEditComponent)
private:
	/* Registers property meta-data. */
	bool RegisterProperties();

// Implementation
public:
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif //_DEBUG
};

/////////////////////////////////////////////////////////////////////////////
// CODListBoxComponent
//
//@class This is a windowed component class that encapsulates a list box
// control. It overrides the <mf CODWndComponent::CreateWnd> and creates
// an list box control.
//
// This class contains a number of functions that are simple wrappers
// around Windows API functions that take a window handle. For complete
// documentation on the wrapper functions, consult the Windows API
// documentation.
//
//@base public | CODControlComponent
//
class CODListBoxComponent : public CODControlComponent
{
	DECLARE_SERIAL(CODListBoxComponent)

// Construction/Destruction
public:
	//@cmember
	/* Constructor. */
	CODListBoxComponent(const UINT nCtlID = 1);
	//@cmember
	/* Copy constructor. */
	CODListBoxComponent(const CODListBoxComponent& src);
	//@cmember
	/* Destructor. */
	virtual ~CODListBoxComponent();

// Operations
public:

	//@cmember
	/* Creates and returns a window object to caller. */
	virtual BOOL CreateWnd(HWND hParent);

	//@cmember
	/* Assignment operator. */
	CODListBoxComponent& operator=(const CODListBoxComponent& src);

	//@cmember
	/* Creates a copy of this component. */
	virtual CODComponent* Dup() const;

	//@cmember
	/* Serializes the window component. */
	virtual void Serialize(CArchive& ar);

	/////////////////////////////////////////////////////////////////////////
	// Window handle wrapper functions
	// for entire listbox

	//@cmember
	/* Returns the number of strings in a list box. */
	int GetCount() const
	{
		ASSERT(::IsWindow(m_hWnd));
		return (int)::SendMessage(m_hWnd, LB_GETCOUNT, 0, 0L);
	}
	//@cmember
	/* Returns the width in pixels that a list box can be scrolled horizontally. */
	int GetHorizontalExtent() const
	{
		ASSERT(::IsWindow(m_hWnd));
		return (int)::SendMessage(m_hWnd, LB_GETHORIZONTALEXTENT, 0, 0L);
	}
	//@cmember
	/* Sets the width in pixels that a list box can be scrolled horizontally. */
	void SetHorizontalExtent(int cxExtent)
	{
		ASSERT(::IsWindow(m_hWnd));
		::SendMessage(m_hWnd, LB_SETHORIZONTALEXTENT, cxExtent, 0L);
	}
	//@cmember
	/* Returns the index of the first visible string in a list box. */
	int GetTopIndex() const
	{
		ASSERT(::IsWindow(m_hWnd));
		return (int)::SendMessage(m_hWnd, LB_GETTOPINDEX, 0, 0L);
	}
	//@cmember
	/* Sets the zero-based index of the first visible string in a list box. */
	int SetTopIndex(int nIndex)
	{
		ASSERT(::IsWindow(m_hWnd));
		return (int)::SendMessage(m_hWnd, LB_SETTOPINDEX, nIndex, 0L);
	}
	//@cmember
	/* Retrieves the locale identifier for a list box. */
	LCID GetLocale() const
	{
		ASSERT(::IsWindow(m_hWnd));
		return (LCID)::SendMessage(m_hWnd, LB_GETLOCALE, 0, 0L);
	}
	//@cmember
	/* Sets the locale identifier for a list box. */
	LCID SetLocale(LCID nNewLocale)
	{
		ASSERT(::IsWindow(m_hWnd));
		return (LCID)::SendMessage(m_hWnd, LB_SETLOCALE, (WPARAM)nNewLocale, 0L);
	}
	//@cmember
	/* Preallocates blocks of memory for list box items and strings. */
	int InitStorage(int nItems, UINT nBytes)
	{
		ASSERT(::IsWindow(m_hWnd));
		return (int)::SendMessage(m_hWnd, LB_INITSTORAGE, (WPARAM)nItems, nBytes);
	}
	//@cmember
	/* Returns the index of the list-box item nearest a point. */
	UINT ItemFromPoint(POINT pt, BOOL& bOutside) const
	{
		ASSERT(::IsWindow(m_hWnd));
		DWORD dw = (DWORD)::SendMessage(m_hWnd, LB_ITEMFROMPOINT, 0, MAKELPARAM(pt.x, pt.y));
		bOutside = !!HIWORD(dw);
		return LOWORD(dw);
	}

	// for single-selection listboxes
	//@cmember
	/* Returns the zero-based index of the currently selected string in a list box. */
	int GetCurSel() const
	{
		ASSERT(::IsWindow(m_hWnd));
		ASSERT(!(GetStyle() & LBS_MULTIPLESEL));
		return (int)::SendMessage(m_hWnd, LB_GETCURSEL, 0, 0L);
	}
	//@cmember
	/* Selects a list-box string. */
	int SetCurSel(int nSelect)
	{
		ASSERT(::IsWindow(m_hWnd));
		ASSERT(!(GetStyle() & LBS_MULTIPLESEL));
		return (int)::SendMessage(m_hWnd, LB_SETCURSEL, nSelect, 0L);
	}

	// for multiple-selection listboxes
	//@cmember
	/* Returns the selection state of a list-box item. */
	int GetSel(int nIndex) const           
	{
		ASSERT(::IsWindow(m_hWnd));
		return (int)::SendMessage(m_hWnd, LB_GETSEL, nIndex, 0L);
	}
	//@cmember
	/* Selects or deselects a list-box item in a multiple-selection list box. */
	int SetSel(int nIndex, BOOL bSelect = TRUE)
	{
		ASSERT(::IsWindow(m_hWnd));
		ASSERT(GetStyle() & LBS_MULTIPLESEL);
		return (int)::SendMessage(m_hWnd, LB_SETSEL, bSelect, nIndex);
	}
	//@cmember
	/* Returns the number of strings currently selected in a multiple-selection list box. */
	int GetSelCount() const
	{
		ASSERT(::IsWindow(m_hWnd));
		ASSERT(GetStyle() & LBS_MULTIPLESEL);
		return (int)::SendMessage(m_hWnd, LB_GETSELCOUNT, 0, 0L);
	}
	//@cmember
	/* Returns the indices of the strings currently selected in a list box. */
	int GetSelItems(int nMaxItems, LPINT rgIndex) const
	{
		ASSERT(::IsWindow(m_hWnd));
		ASSERT(GetStyle() & LBS_MULTIPLESEL);
		return (int)::SendMessage(m_hWnd, LB_GETSELITEMS, nMaxItems, (LPARAM)rgIndex);
	}
	//@cmember
	/* Sets the anchor in a multiple-selection list box to begin an extended selection. */
	void SetAnchorIndex(int nIndex)
	{
		ASSERT(::IsWindow(m_hWnd));
		ASSERT(GetStyle() & LBS_MULTIPLESEL);
		::SendMessage(m_hWnd, LB_SETANCHORINDEX, nIndex, 0L);
	}
	//@cmember
	/* Retrieves the zero-based index of the current anchor item in a list box. */
	int GetAnchorIndex() const
	{
		ASSERT(::IsWindow(m_hWnd));
		ASSERT(GetStyle() & LBS_MULTIPLESEL);
		return (int)::SendMessage(m_hWnd, LB_GETANCHORINDEX, 0, 0L);
	}

	// for listbox items
	//@cmember
	/* Returns the 32/64-bit value associated with the list-box item. */
	SEC_DWORD GetItemData(int nIndex) const
	{
		ASSERT(::IsWindow(m_hWnd));
		return ::SendMessage(m_hWnd, LB_GETITEMDATA, nIndex, 0L);
	}
	
	//@cmember
	/* Sets the 32/64-bit value associated with the list-box item. */
	int SetItemData(int nIndex, SEC_DWORD dwItemData)
	{
		ASSERT(::IsWindow(m_hWnd));
		return (int)::SendMessage(m_hWnd, LB_SETITEMDATA, nIndex, (LPARAM)dwItemData);
	}
	//@cmember
	/* Returns a pointer to a list-box item. */
	void* GetItemDataPtr(int nIndex) const
	{
		ASSERT(::IsWindow(m_hWnd));
		return (LPVOID)::SendMessage(m_hWnd, LB_GETITEMDATA, nIndex, 0L);
	}
	
	//@cmember
	/* Sets a pointer to the list-box item. */
	int SetItemDataPtr(int nIndex, void* pData)
	{
		ASSERT(::IsWindow(m_hWnd));
		return static_cast<int>(SetItemData(nIndex, (SEC_DWORD)pData));
	}
	//@cmember
	/* Returns the bounding rectangle of the list-box item as it is currently displayed. */
	int GetItemRect(int nIndex, LPRECT lpRect) const
	{
		ASSERT(::IsWindow(m_hWnd));
		return (int)::SendMessage(m_hWnd, LB_GETITEMRECT, nIndex, (LPARAM)lpRect);
	}
	//@cmember
	/* Copies a list-box item into a buffer. */
	int GetText(int nIndex, LPTSTR lpszBuffer) const
	{
		ASSERT(::IsWindow(m_hWnd));
		return (int)::SendMessage(m_hWnd, LB_GETTEXT, nIndex, (LPARAM)lpszBuffer);
	}
	//@cmember
	/* Returns the length in bytes of a list-box item. */
	int GetTextLen(int nIndex) const
	{
		ASSERT(::IsWindow(m_hWnd));
		return (int)::SendMessage(m_hWnd, LB_GETTEXTLEN, nIndex, 0L);
	}

	// Settable only attributes
	//@cmember
	/* Sets the column width of a multicolumn list box. */
	void SetColumnWidth(int cxWidth)
	{
		ASSERT(::IsWindow(m_hWnd)); ::SendMessage(m_hWnd, LB_SETCOLUMNWIDTH, cxWidth, 0L);
	}
	//@cmember
	/* Sets the tab-stop positions in a list box. */
	BOOL SetTabStops(int nTabStops, LPINT rgTabStops)
	{
		ASSERT(::IsWindow(m_hWnd));
		return (BOOL)::SendMessage(m_hWnd, LB_SETTABSTOPS, nTabStops, (LPARAM)rgTabStops);
	}
	//@cmember
	/* Sets the tab-stop positions in a list box. */
	BOOL SetTabStops()
	{
		ASSERT(::IsWindow(m_hWnd));
		return (BOOL)::SendMessage(m_hWnd, LB_SETTABSTOPS, 0, 0L);
	}
	//@cmember
	/* Sets the tab-stop positions in a list box. */
	BOOL SetTabStops(const int& cxEachStop)  
	{
		ASSERT(::IsWindow(m_hWnd));
		return (BOOL)::SendMessage(m_hWnd, LB_SETTABSTOPS, 1, (LPARAM)(LPINT)&cxEachStop);
	}

	//@cmember
	/* Sets the height of items in a list box. */
	int SetItemHeight(int nIndex, UINT cyItemHeight)
	{
		ASSERT(::IsWindow(m_hWnd));
		return (int)::SendMessage(m_hWnd, LB_SETITEMHEIGHT, nIndex, MAKELONG(cyItemHeight, 0));
	}
	//@cmember
	/* Determines the height of items in a list box. */
	int GetItemHeight(int nIndex) const
	{
		ASSERT(::IsWindow(m_hWnd));
		return (int)::SendMessage(m_hWnd, LB_GETITEMHEIGHT, nIndex, 0L);
	}
	//@cmember
	/*  Finds the first list-box string that matches a specified string.  */
	int FindStringExact(int nIndexStart, LPCTSTR lpszFind) const
	{
		ASSERT(::IsWindow(m_hWnd));
		return (int)::SendMessage(m_hWnd, LB_FINDSTRINGEXACT, nIndexStart, (LPARAM)lpszFind);
	}
	//@cmember
	/* Determines the index of the item that has the focus rectangle in a multiple-selection list box. */
	int GetCaretIndex() const
	{
		ASSERT(::IsWindow(m_hWnd));
		return (int)::SendMessage(m_hWnd, LB_GETCARETINDEX, 0, 0);
	}
	//@cmember
	/* Sets the focus rectangle to the item at the specified index in a multiple-selection list box. */
	int SetCaretIndex(int nIndex, BOOL bScroll = TRUE)
	{
		ASSERT(::IsWindow(m_hWnd));
		return (int)::SendMessage(m_hWnd, LB_SETCARETINDEX, nIndex, MAKELONG(bScroll, 0));
	}

	// manipulating listbox items
	//@cmember
	/* Adds a string to a list box. */
	int AddString(LPCTSTR lpszItem)
	{
		ASSERT(::IsWindow(m_hWnd));
		return (int)::SendMessage(m_hWnd, LB_ADDSTRING, 0, (LPARAM)lpszItem);
	}
	//@cmember
	/* Deletes a string from a list box. */
	int DeleteString(UINT nIndex)
	{
		ASSERT(::IsWindow(m_hWnd));
		return (int)::SendMessage(m_hWnd, LB_DELETESTRING, nIndex, 0L);
	}
	//@cmember
	/* Inserts a string at a specific location in a list box. */
	int InsertString(int nIndex, LPCTSTR lpszItem)
	{
		ASSERT(::IsWindow(m_hWnd));
		return (int)::SendMessage(m_hWnd, LB_INSERTSTRING, nIndex, (LPARAM)lpszItem);
	}
	//@cmember
	/* Clears all the entries from a list box. */
	void ResetContent()
	{
		ASSERT(::IsWindow(m_hWnd));
		::SendMessage(m_hWnd, LB_RESETCONTENT, 0, 0L);
	}
	//@cmember
	/* Adds filenames from the current directory to a list box. */
	int Dir(UINT attr, LPCTSTR lpszWildCard)
	{
		ASSERT(::IsWindow(m_hWnd));
		return (int)::SendMessage(m_hWnd, LB_DIR, attr, (LPARAM)lpszWildCard);
	}

	// selection helpers
	//@cmember
	/* Searches for a string in a list box. */
	int FindString(int nStartAfter, LPCTSTR lpszItem) const
	{
		ASSERT(::IsWindow(m_hWnd));
		return (int)::SendMessage(m_hWnd, LB_FINDSTRING, nStartAfter, (LPARAM)lpszItem);
	}
	//@cmember
	/* Searches for and selects a string in a single-selection list box. */
	int SelectString(int nStartAfter, LPCTSTR lpszItem)
	{
		ASSERT(::IsWindow(m_hWnd));
		return (int)::SendMessage(m_hWnd, LB_SELECTSTRING, nStartAfter, (LPARAM)lpszItem);
	}
	//@cmember
	/* Selects or deselects a range of strings in a multiple-selection list box. */
	int SelItemRange(BOOL bSelect, int nFirstItem, int nLastItem)
	{
		ASSERT(::IsWindow(m_hWnd));
		return bSelect ? (int)::SendMessage(m_hWnd, LB_SELITEMRANGEEX, nFirstItem, nLastItem) : (int)::SendMessage(m_hWnd, LB_SELITEMRANGEEX, nLastItem, nFirstItem);
	}

	/////////////////////////////////////////////////////////////////////////
	// Internal helper functions subject to change.
public:
	SFL_PROPERTY_MAP(CODListBoxComponent)
private:
	/* Registers property meta-data. */
	bool RegisterProperties();

// Implementation
public:
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif //_DEBUG
};

/////////////////////////////////////////////////////////////////////////////

// OV Extension DLL
// Reset declaration context
#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif // __ODWNDCOMP_H__
