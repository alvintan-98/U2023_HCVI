///////////////////////////////////////////////////////////////////////////////
// Stingray Software Extension Classes
// Copyright © 1999, 2002 Rogue Wave Software Inc.  
// All rights reserved.
//
// This source code is only intended as a supplement to
// the Objective Toolkit Class Reference and related
// electronic documentation provided with the library.
// See these sources for detailed information regarding
// the Objective Toolkit product.
//

#ifndef  _SECA_EDITOR_H_
#define  _SECA_EDITOR_H_

#include "toolkit\ActvHost\Tokenizer.h"
#include <afxtempl.h>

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


class SECAColorEditor : public CWnd
{
protected:
   SECATokenizer    *m_pTokenizer;

   int      m_nTopMostLine;   // current line at the very top of window
   int      m_cyChar;         // character height for the current font
   int      m_nHRange;        // range of horizontal scrolling in pixels
   int      m_nHScrollPos;    // horizontal scrolling position in pixels

// editing text members
//---------------------
   int      m_nSaveCount;     // how many times the current file has been saved

// caret manipulation
//-------------------
   int      m_nCaretX;
   int      m_nCaretY;
   BOOL     m_bWeHaveCaret;
   BOOL     m_bMouseCapt;
   BOOL     m_bBadLButDown;

// managing debugging session members
/////////////////////////////////////

public:
   SECAColorEditor( DWORD, LOGFONT *, CWnd *pParent, const CRect& rect );
  ~SECAColorEditor();

   BOOL Create( LPCTSTR lpszClassName, LPCTSTR lpszWindowName, DWORD dwStyle = WS_CHILD | WS_VISIBLE | WS_OVERLAPPEDWINDOW, const RECT& rect = CFrameWnd::rectDefault, CWnd* pParentWnd = NULL, CCreateContext* pContext = NULL );

   virtual  BOOL  IsReadOnly( void ) { return m_bReadOnly; }
   void  SetClientFont( const LOGFONT *, BOOL = TRUE );
   BOOL  LoadText( const TCHAR *, const TCHAR * );
   void  SetItemColor( int, COLORREF, BOOL = FALSE );
   void  SetItemBkgrnd( int, COLORREF, BOOL = FALSE );
   void  SetColLineIndicators( void );
   void  MoveCaretTo( int, BOOL );
   void  MoveCaretTo( int, int, BOOL );

   int   GetText( TCHAR *, int );    // gets the text from the internal buffer
   TCHAR  GetChar( int = -1 );
   TCHAR  GetChar( int, int );
   const TCHAR * GetText( void );
   void  GetText( CString & );
   int   GetTextLength( void );
   void  DeleteLine( int = -1 );

   void  GoToLine( int, BOOL = TRUE );
   int   LineFromChar( int = -1 ) const;
   int   LengthOfLine( int = -1 ) const;
   int   LineLength( int = -1 ) const;
   int   LineIndex( int = -1 ) const;
   int   GetLineCount( void ) const;
   int   GetLine( CString &, int = -1 );
   int   GetLine( TCHAR *, int, int = -1 );
   void  SetSel( int, int, BOOL = FALSE );
   void  ShowErrorLine( int );
   DWORD GetSel( void ) const;
   void  GetSel( int &, int & ) const;
   void  Unselect( void );
   void  MoveCurrLine( int, BOOL = TRUE );
   void  SetSyntaxColoring( BOOL, BOOL = FALSE );
   void  GetCaretPosition( int &, int & ) const;
   int   GetCaretPosition( void ) const;
   const TCHAR * GetCaretWord( BOOL = FALSE );
   void  ShowCurrLine( void );
   void  HideCurrLine( void );

   BOOL  CanUndo( void );
   void  Undo( void );
   void  Cut( void );
   void  Copy( void );
   void  Paste( void );
   void  Delete( void );
   void  SelectAll( void );
   BOOL  Find( const TCHAR *, BOOL = TRUE, BOOL = FALSE,
                                          BOOL = TRUE, BOOL = FALSE );
   BOOL  Replace( const TCHAR *, BOOL = TRUE, BOOL = FALSE );
   int   FindReplaceAll( const TCHAR *, const TCHAR *,
                                          BOOL = TRUE, BOOL = FALSE );
   void  EnableUndo( BOOL = TRUE );
   BOOL  IsUndoEnabled( void ) const;
   BOOL  IsModified( void ) const
			{ return m_pTokenizer && m_pTokenizer->GetModify(); }
   void SetModified(BOOL bModified = TRUE);
   
   BOOL PreCreateWindow(CREATESTRUCT& cs);   

   CString GetColorEditClass(); 
   void SetColorEditClass(const CString& strColorEditClass);
   CString m_strColorEditClass;			// window class name

protected:  // functions
   int   IsHiLitLine( int = -1 );
   int   GetItemClass( int );
   void  PositionCaret( void );
   int   GetHTextExtent( const TCHAR *, UINT );
   void  RestoreLines( int, int = 1 );
   void  CorrectSelection( int, int, int, int );
   void  KeyBoardInput( UINT, UINT, BOOL = TRUE );
   void  DrawLines( CDC *, int, int, BOOL = FALSE );
   void  AdjustVScrollBar( void );
   void  AdjustHScrollBar( void );
   void  AdjustScrollBars( void );
   BOOL  IsSafeChar( TCHAR );

protected:  // message handlers
   afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
   afx_msg  void  OnPaint();
   afx_msg  void  OnClose();
   afx_msg  void  OnVScroll( UINT, UINT, CScrollBar * );
   afx_msg  void  OnHScroll( UINT, UINT, CScrollBar * );
   afx_msg  void  OnSize( UINT, int, int );
   afx_msg  UINT  OnNcHitTest( CPoint );
   afx_msg  void  OnSetFocus( CWnd * );
   afx_msg  void  OnKillFocus( CWnd * );
   afx_msg  void  OnKeyDown( UINT, UINT, UINT );
   afx_msg  void  OnLButtonDown( UINT, CPoint );
   afx_msg  void  OnLButtonDblClk( UINT, CPoint );
   afx_msg  void  OnMouseMove( UINT, CPoint );
   afx_msg  void  OnLButtonUp( UINT, CPoint );
   afx_msg  void  OnNcLButtonDblClk( UINT, CPoint );
   afx_msg  void  OnChar( UINT, UINT, UINT );
   afx_msg  void  OnNcDestroy();
   DECLARE_MESSAGE_MAP()

protected:
   BOOL        m_bReadOnly;
   TCHAR        m_szCurrFile[ _MAX_PATH ];
   TCHAR        m_szFoundWord[ CURRENTWORDLENGTH ]; // the last word the window
                                                   // was searched for
   TCHAR        m_szReplWith[ CURRENTWORDLENGTH ];  // word used in the last
                                                   // search-replace action

   COLORREF m_clrCurrColor[ SECActiveScript::ITEM_DEFTEXT + 1 ];
   COLORREF m_clrCurrBkgrnd[ SECActiveScript::ITEM_DEFTEXT + 1 ];
   COLORREF m_clrDefColor[ SECActiveScript::ITEM_DEFTEXT + 1 ];
   COLORREF m_clrDefBkgrnd[ SECActiveScript::ITEM_DEFTEXT + 1 ];

   BOOL     m_bSyntaxColor;      // TRUE if syntax coloring requested
   BOOL     m_bCanColorSyntax;   // FALSE if coloring cannot be used usually
                                 // when line is too long
   LOGFONT  m_lf;
   BOOL     m_bDown;
   BOOL     m_bCase;
   BOOL     m_bUntitled;

   void 	AddUserColoredItems();
   int		ClassFromUserToken( int nUserTok );
   CMap< int, int, int, int& > m_userItemClass;

   void		GetTextExpandTabs( CString &strTextToInsert, const TCHAR *pClipbrdText );
   virtual  const TCHAR * GetFileName( void ) const;
   virtual  BOOL  IsUntitled( void ) const;

   virtual  const LOGFONT * GetCurrentFont( void ) const { return &m_lf; }
   virtual  void  SetColors( void ) { }
   virtual  COLORREF GetItemColor( int nItem ) const
                              { return m_clrCurrColor[ nItem ]; }
   virtual  COLORREF GetItemBkgrnd( int nItem ) const
                              { return m_clrCurrBkgrnd[ nItem ]; }
   virtual  COLORREF GetItemDefColor( int nItem ) const
                              { return m_clrDefColor[ nItem ]; }
   virtual  COLORREF GetItemDefBkgrnd( int nItem ) const
                              { return m_clrDefBkgrnd[ nItem ]; }
   virtual  BOOL     IsSyntaxColor( void ) const { return m_bSyntaxColor; }
};

//
// SEC Extension DLL
// Reset declaration context
//

#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif 	// _SECA_EDITOR_H_
