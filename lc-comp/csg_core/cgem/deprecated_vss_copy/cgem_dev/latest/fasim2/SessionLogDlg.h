#ifndef SessionLogDlg_h_included
#define SessionLogDlg_h_included
//-----------------------------------------------------------------------------
//
//  Workfile:       SessionLogDlg.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        24/3/2006 (dd/mm/yyyy)
//
//  Author:         Victor Dallakyan
//
//  Description:    .
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           24/3/2006
//  Author:         Victor Dallakyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000


#define MAX_TIME_BUF_LEN    128

#include <vector>

/////////////////////////////////////////////////////////////////////////////
// CSessionLogDlg dialog

class CSessionLogDlg : public CDialog
{
// Construction
public:
	CSessionLogDlg(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
    SimLogger*  m_pSimLogger;
    
    int         m_nLogMaxSize;
    COLORREF    m_crBackground;
    CHARFORMAT* m_pCharFormat;
    //LOGPREFIX   m_lpPrefix;


	//{{AFX_DATA(CSessionLogDlg)
	enum { IDD = IDD_SESSIONLOG };
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CSessionLogDlg)
	public:
    virtual BOOL Create(CWnd* pParentWnd);
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
public:

    void SetLoggger(void* pSimLogger);

    void SetLogMaxSize();
    
    void SetLogBgColor();

    void SetLogFont();

    void SetLogOptions();

    bool SetLogCharFormat();
    
/**
* Function adds text to the log window with Red or Blue Color.
*
* @param szText A pointer to the adding text.
*
* @param crColor A specifier an RGB Color of the being added text.
*/
//    void	AddLog(const char* szText, COLORREF dwColor);

    void	AddLog(void* pLogData);

/**
* Function saves session log text in the file.
*/
    void	SaveAs(void);

private:
    void EnableLogPrefixFilter(LogPrefix logPrefix, bool bEnPrefix = true);
    void EnableLogTypeFilter(LogType logType, bool bEnTypeFilter = true);
    
//    void CSessionLogDlg::GetImageFromList(CImageList *lstImages, 
//                             int nImage, CBitmap* destBitmap);

    /**
    * Function saves session log text in the file.
    *
    * @param szFileName A pointer to file name character buffer.
    */
	void	Save(const char* szFileName);
    
    void	ScrollToEnd();

//    //[Apr 27, 2006]
//    /**
//    * get ToolBar ImageList of all Bitmaps
//    *
//    * @return   The pointer to CImageList object of the all Toolbar Bitmaps.
//    */
//    CImageList* getToolBarImageList();

//    /**
//    * get ToolBar BitmapArray of Bitmaps, which IDs are given.
//    *
//    * @param    vecToolbarItemIDs A vector of the given Toolbar button IDs.
//    *
//    * @param    pImageList The pointer to CImageList object of the all Toolbar 
//    *           Bitmaps.
//    *
//    * @param    arrayBmpPtr The reference to the array of bitmaps (CBitmap objects)
//    *           which will content Toolbar Bitmaps.
//    */
//    void getToolBarBitmapArray(std::vector<unsigned int>& vecToolbarItemIDs,
//        CImageList* pImageList, CPtrArray& arrayBmpPtr);

//    /**
//    * get Bitmap Indexes for given ToolBar buttons.
//    *
//    * @param    vecToolbarItemIDs A reference to a vector of the given Toolbar 
//    *           button IDs.
//    *
//    * @param    vecToolbarBtnBitmapIndex The reference to the vector for given 
//    *           ToolBar button indexes.
//
//    *
//    * @param    arrayBmpPtr The reference to the array of bitmaps (CBitmap objects)
//    *           which will content Toolbar Bitmaps.
//    */
//    void GetButtonsBitmapIndex(std::vector<unsigned int>& vecToolbarItemIDs,
//        std::vector<unsigned int>& vecToolbarBtnBitmapIndex) const;
//
//    void getToolBarCmdIndexes(std::vector<unsigned int>& vecMenuItemIDs,
//                              std::vector<unsigned int>& vecMenuItem_Indexes);
    
//    bool SetBitmapToMenuFromToolbar(CMenu* menu, CBitmap& bitmapCut,
//        CBitmap& bitmapCopy, CBitmap& bitmapPaste, CBitmap& bitmapDelete);

//    bool SetBitmapToMenuFromToolbar(CMenu* menu, CImageList* pImageList,
//    CBitmap& bitmapCut, CBitmap& bitmapCopy, CBitmap& bitmapPaste,
//    CBitmap& bitmapDelete, CBitmap& bitmapProperties);

    //[Apr 27, 2006]
    //bool getBmpArrayFromImageList(CImageList* pImageList, CPtrArray& aBmpPtrs);
    
//    void getBmpArrayFromImageList(CImageList* pImageList,
//                                std::vector<unsigned int>& vecMenuItem_Indexes,
//                                CPtrArray& aBmpPtrs);

    //bool SetBitmapToMenuFromArray(CMenu* menu, CPtrArray& aBmpPtrs);

    /**
    * Function sets Bitmaps to menu item with given IDs.
    *
    * @param    pMenu A pointer to modified menu.
    *
    * @param    uiMenuItem_IDs The reference to menu modified item IDs.
    *
    * @param    arrayBmpPtr The reference to the array of bitmaps (CBitmap 
    *           objects) for menu modified items.
    */
    void SetBitmapToMenuFromArray(CMenu* pMenu, 
        std::vector<unsigned int>& vecMenuItemIDs, CPtrArray& arrayBmpPtr);

	int	        m_nTextLen;
    bool        m_PauseState;

protected:

	// Generated message map functions
	//{{AFX_MSG(CSessionLogDlg)
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnButtonPause();
	afx_msg void OnRclickRichedit1(NMHDR* pNMHDR, LRESULT* pResult);
	virtual BOOL OnInitDialog();
	afx_msg void OnButtonOptions();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // #ifndef SessionLogDlg_h_included
