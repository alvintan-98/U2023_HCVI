/////////////////////////////////////////////////////////////////////////////
//@doc CODDropTarget
//@module OdDropTarget.h | Interface of the <c CODDropTarget> class.
//
// Objective Views<tm>
// <nl>Copyright (C) 1999, 2002 Rogue Wave Software Inc.               
//
// This source code is only intended as a supplement to the Objective 
// Views User's Guide and related electronic documentation provided with 
// the library. See these sources for detailed information regarding the 
// Objective Views product.
//
// Author: William Loeb
// <nl>Created: 11/97
//
/////////////////////////////////////////////////////////////////////////////

#ifndef __ODDROPTARGET_H__
#define __ODDROPTARGET_H__

// OV Extension DLL
// Initialize declaration context
#ifdef _OVDLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA OV_DATAEXT
#endif // _OVDLL

class CODViewport;
class CODController;

/////////////////////////////////////////////////////////////////////////////
// CODDropTarget

//@class OLE drop target.
//@base public | COleDropTarget
class CODDropTarget : public COleDropTarget
{
public:
	//@cmember
	/* Constructor. */
	CODDropTarget();
	//@cmember
	/* Destructor. */
	virtual ~CODDropTarget();

// Attributes
protected:
	//@cmember
	/* A pointer to the viewport this drop target is associated with. */
	CODViewport* m_pViewport;
	//@cmember
	/* The set of components being dragged. */
	CODComponentSet m_setComponents;
	//@cmember
	/* The set of components depedent on those being dragged. */
	CODComponentSet m_setDependents;
	//@cmember
	/* Calculates the tracking of the components. */
	CODComponentSetTracker m_compSetTracker;

	//@cmember
	/* The original point where the dragging operation first entered this viewport. */
	CPoint m_ptOrigLog;
	//@cmember
	/* The last point where the component were dragged. */
	CPoint m_ptLastDragOver;
	//@cmember
	/* The bounding rectangle of the components. */
	CRect m_rcCompRect;

	//@cmember
	/* The last key state. */
	DWORD m_dwLastKeyState;
	//@cmember
	/* TRUE if the last tracking needs to be erased. */
	BOOL m_bEraseOldTracking;

	//@cmember
	/* The last horizontal offest of the dragging. */
	int m_nLastMoveX;
	//@cmember
	/* The last vertical offest of the dragging. */
	int m_nLastMoveY;

public:
	//@cmember
	/* Gets the model that the viewport observes. */
	CODModel* GetModel();
	//@cmember
	/* Gets the controller associated with this drop target. */
	CODController* GetCtlr() const;
	//@cmember
	/* Gets the clipboard format used for the dragging operation. */
	CLIPFORMAT GetClipFormat();
	//@cmember
	/* Indicates if text is supported for clipboard operations. */
	BOOL ClipboardTextEnabled() const;
	//@cmember
	/* Indicates if enhanced metafile format is supported for clipboard operations. */
	BOOL ClipboardEnhMetafileEnabled() const;
	//@cmember
	/* Clears the component set from memory. */
	void ClearComponents();

	//@cmember
	/* Returns TRUE if this the drag operation is within one model. */
	virtual BOOL IsSameModel();
	//@cmember
	/* Gets the original components from the model that correspond to the copies used in this class.*/
	virtual void GetOriginalComponents(CODComponentSet* pCompSet);

	//@cmember
	/* Called by the framework when the drag scroll timer fires. */
	virtual void OnDragScroll();

// Overrides
public:
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(COleTestView)
	//@cmember
	/* Called when the drag operation first enters this viewport. */
   virtual DROPEFFECT OnDragEnter(CWnd* pWnd, COleDataObject* pDataObject, DWORD dwKeyState, CPoint point);
   //@cmember
	/* Called when the drag operation leaves this viewport. */
   virtual void OnDragLeave(CWnd* pWnd);
   //@cmember
	/* Called as the components are being dragged across the viewport. */
   virtual DROPEFFECT OnDragOver(CWnd* pWnd, COleDataObject* pDataObject, DWORD dwKeyState, CPoint point);
   //@cmember
	/* Called when the components are dropped onto the viewport. */
   virtual BOOL OnDrop(CWnd* pWnd, COleDataObject* pDataObject, DROPEFFECT dropEffect, CPoint point);
   //@cmember
	/* Called when the components are dragged near the scrollbars. */
   virtual DROPEFFECT OnDragScroll(CWnd* pWnd, DWORD dwKeyState, CPoint point);
	//}}AFX_VIRTUAL

// Implementation
public:
	//@cmember
	/* Registers this drop target as being used for the viewport passed in. */
	virtual BOOL Register(CODViewport* pViewport);
	//@cmember
	/* Serializes a set of components. */
	virtual void SerializeComponents(CArchive& ar, CODComponentSet* pCompSet);

#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

// Generated message map functions
protected:
	//{{AFX_MSG(CODDropTarget)
		// NOTE - the ClassWizard will add and remove member functions here.
		//    DO NOT EDIT what you see in these blocks of generated code !
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

// OV Extension DLL
// Reset declaration context
#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif // __ODDROPTARGET_H__

/////////////////////////////////////////////////////////////////////////////
