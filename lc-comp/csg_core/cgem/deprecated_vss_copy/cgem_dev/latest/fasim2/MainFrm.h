#ifndef MainFrm_h_included
#define MainFrm_h_included
//-----------------------------------------------------------------------------
//
//  Workfile:       MainFrm.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        29/4/2006 (dd/mm/yyyy)
//
//  Author:         Victor Dallakyan
//
//  Description:    interface of the CMainFrame class.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           29/4/2006
//  Author:         Victor Dallakyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------


#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include <list>

#include "PropSheet.h"
#include "EqCfgData.h"

//#include "SimLogger.h"


#define COLOR_DEFAULT    RGB(0, 0, 0)       // Color default value.
#define COLOR_OUT_P      RGB(255, 0, 255)   // Color for output primary messages.
#define COLOR_OUT_S      RGB(128, 0, 128)   // Color for output secondary messages.
#define COLOR_IN_P       RGB(0, 0, 255)     // Color for input primary messages.
#define COLOR_IN_S       RGB(0, 0, 128)     // Color for input secondary messages.
#define COLOR_UNSUCCESS  RGB(255, 0, 0)     // Color for unsuccessfully sent messages.
#define COLOR_ERROR      RGB(255, 0, 0)     // Color for errors.
#define COLOR_DIAGNOSTIC RGB(0, 128, 0)     // Color for diagnostic text.


class CMainFrame : public CMDIFrameWnd
{
	DECLARE_DYNAMIC(CMainFrame)
public:
	CMainFrame();

// Attributes
public:

private:
    CEqCfgData* m_pEqCfgData;    // current creating Equipment
       
/**
* list of Equipments which may be connected to the Host.
*/
    CPtrList    m_listEqCfgData;

    CMenu   m_ContxtMenu;

// Operations
public:

    CEqCfgData*  CreateNewEquipment(void);
    bool    SetNewEquipment();
    void    AddEqCfgData(CEqCfgData*  pEqCfgData);
    void    RemoveEqCfgData(CEqCfgData*  pEqCfgData);

    CEqCfgData* GetBackEqCfgData();
    CEqCfgData* GetLastEqCfgData();    // current creating Equipment

    bool IsExistEq(CEqCfgData*  pEqCfgData);

    void BroadCast(WPARAM wParam);

    CMenu* getContxtMenu();

    CToolBar* getWndToolBar();

    
    ////void getImageListFromToolbar(CImageList*& pImageList);
    
    CImageList* getToolBarImageList();

    void getToolBarBitmapArray(
                       std::vector<unsigned int>& vecToolbarItemIDs,
                       CPtrArray& arrayBmpPtr);

    void getToolBarBitmapArray(std::vector<unsigned int>& vecToolbarItemIDs,
        CImageList* pImageList, CPtrArray& arrayBmpPtr);

    void GetButtonsBitmapIndex(std::vector<unsigned int>& vecToolbarItemIDs,
        std::vector<unsigned int>& vecToolbarBtnBitmapIndex) const;

    
    void getBmpArrayFromImageList(
                                CImageList* pImageList,
                                std::vector<unsigned int>& vecToolbarBtnIndexes,
                                CPtrArray& aBmpPtrs);

    /**
    * Gets Image (CBitmap object) from list of images (CImageList object) by image 
    * index.
    *
    * @param    lstImages A pointer to CImageList object.
    *
    * @param    nImage An index.of the desired image.
    *
    * @param    destBitmap The pointer to the destination bitmap CBitmap object.
    */    
    void GetImageFromList(CImageList *lstImages, int nImage, 
        CBitmap* destBitmap);

private:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CMainFrame)
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CMainFrame();
#ifdef DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:  // control bar embedded members
	CStatusBar  m_wndStatusBar;
	CToolBar    m_wndToolBar;

    BOOL	    m_bCmdChanged;

private:
    CPropSheet*  m_pPropSheet;

void SetEquipmentData(CPropSheet* pCPropSheet,
                      CEqCfgData* pEqCfgData);

void StayOnTop(BOOL bTopmost) const;
void OnStayOnTop() const;


//void GetImageFromList(CImageList *lstImages, int nImage, CBitmap* destBitmap);

// Generated message map functions
protected:
	//{{AFX_MSG(CMainFrame)
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnClose();
	afx_msg void OnFileSaveSessionLogAs();
	afx_msg void OnEditMessageEditor();
	afx_msg void OnEditCut();
	afx_msg void OnEditCopy();
	afx_msg void OnEditPaste();
	afx_msg void OnEditUndo();
	afx_msg void OnUpdateEditCut(CCmdUI* pCmdUI);
	afx_msg void OnUpdateEditCopy(CCmdUI* pCmdUI);
	afx_msg void OnUpdateEditPaste(CCmdUI* pCmdUI);
	afx_msg void OnEditSelectAll();
	afx_msg void OnUpdateEditSelectAll(CCmdUI* pCmdUI);
	afx_msg void OnEditClearContents();
	afx_msg void OnUpdateEditClearContents(CCmdUI* pCmdUI);
	afx_msg void OnViewProperties();
	afx_msg void OnHelpUserManual();
	afx_msg void OnUpdateWindowArrange(CCmdUI* pCmdUI);
	afx_msg void OnPopupSelectall();
	afx_msg void OnPopupClear();
	afx_msg void OnPopupCopy();
	afx_msg void OnPopupCut();
	afx_msg void OnPopupPaste();
	afx_msg void OnUpdatePopupCut(CCmdUI* pCmdUI);
	afx_msg void OnUpdatePopupCopy(CCmdUI* pCmdUI);
	afx_msg void OnUpdatePopupPaste(CCmdUI* pCmdUI);
	afx_msg void OnUpdatePopupClear(CCmdUI* pCmdUI);
	afx_msg void OnUpdatePopupSelectall(CCmdUI* pCmdUI);
	afx_msg void OnInitMenu(CMenu* pMenu);
	afx_msg void OnPopupProperty();
	afx_msg void OnPopupSavesessionlogas();
	afx_msg void OnPopupOptions();
	afx_msg void OnToolsLogoptions();
	afx_msg void OnUpdateToolsLogoptions(CCmdUI* pCmdUI);
	//}}AFX_MSG
    LRESULT OnAddTextToLog(WPARAM wParam, LPARAM lParam);
    LRESULT OnAddSMLToLog(WPARAM wParam, LPARAM lParam);

	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // #ifndef MainFrm_h_included