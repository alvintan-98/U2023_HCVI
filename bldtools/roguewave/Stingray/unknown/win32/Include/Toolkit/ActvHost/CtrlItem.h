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

#ifndef _CCtrlItem_H
#define _CCtrlItem_H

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

class SECScriptHostDoc;
class SECScriptHostView;

class SECACtrlItem : public COleClientItem
{
	DECLARE_SERIAL(SECACtrlItem)
	SECACtrlItem();

public:
	SECACtrlItem(SECScriptHostDoc* pContainer, const CString &strNameInScrpt, const CRect *initialRect=NULL);
	~SECACtrlItem();

	static CLIPFORMAT	m_cfOleControl;

	CString GetItemName() { return m_strNameInScrpt; }
	CPoint m_ptPos;				//position in document
	CSize GetSize();			//current size
	void SetSize(CSize size);
	CSize GetBaseSize();		//base size
	void SetBaseSize(CSize size);
	CRect GetRect()				//current rect
		{ return CRect(m_ptPos, GetSize()); }
	void SetRect(CRect& rect);

	SECScriptHostDoc* GetDocument()
		{ return (SECScriptHostDoc*)COleClientItem::GetDocument(); }
	void SetDocument(SECScriptHostDoc *pDoc) { m_pDocument = (COleDocument*)pDoc; }
	SECScriptHostView* GetActiveView()
		{ return (SECScriptHostView*)COleClientItem::GetActiveView(); }

    //dragging/pasting
    void  SetDraggedRect(const CRect &rect) { m_DraggedRect = rect; }
    const CRect &GetDraggedRect()			{ return m_DraggedRect; } 
	void  AdjustAfterPaste();

// Operations
	void Dirty();

	void Invalidate(CView* pNotThisView = NULL);
	BOOL UpdateExtent();
	void Move(CRect &rc);
	void ResetSize();
	void GetNativeClipboardData(COleDataSource *pDataSource);

	virtual void Serialize(CArchive& ar); // from CObject - public to call directly
	virtual void SerializeSelectedItems(CArchive& ar);

public: //for property browser

	CString GetID()	const			    { return m_strNameInScrpt; }
	BOOL	SetID(const CString &id, BOOL fThrowException = TRUE);

	BOOL	IsTabStop()	const			{ return m_fTabStop;	}
	void	SetTabStop(BOOL fTabStop)   { m_fTabStop = fTabStop;}

	int		GetTabIndex()	const		{ return m_nTabIndex;	}
	void	SetTabIndex(int idx)		{ m_nTabIndex = idx;	}

	BOOL	IsVisible()	const			{ return m_fVisible;	}
	void    SetVisible(BOOL vis)		{ m_fVisible = vis;		}

// Overridables
protected:
	virtual void OnChange(OLE_NOTIFICATION wNotification, DWORD dwParam);
	virtual BOOL OnChangeItemPosition(const CRect& rectPos);
	virtual void OnActivate();
	virtual COleDataSource* OnGetClipboardData(BOOL bIncludeLink,
		LPPOINT lpOffset, LPSIZE lpSize);
	virtual void OnDeactivateUI(BOOL bUndoable);

public:
	virtual void OnGetItemPosition(CRect& rPosition);
	virtual void WriteItem(CArchive& ar);
	virtual void WriteItemFlatFixed(CArchive& ar);

protected:
	CSize	m_sizeIcon;			//current size
	CSize	m_sizeContent;		//current size
	CSize	m_sizeIconExtent;		//default size
	CSize	m_sizeContentExtent;	//default size
protected: //for proper control contaiment
	CString m_strNameInScrpt;
	BOOL	m_fTabStop;
	int		m_nTabIndex;
    CRect	m_DraggedRect; //in client coords
	BOOL	m_fVisible;	
	BOOL	m_fInitialSizeSpecified;
};

//
// SEC Extension DLL
// Reset declaration context
//

#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif	// _CCtrlItem_H
