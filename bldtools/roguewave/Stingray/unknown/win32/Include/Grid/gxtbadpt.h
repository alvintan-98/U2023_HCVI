#ifndef _GX_TAB_ADAPT_H__
#define _GX_TAB_ADAPT_H__

// Adapter class for CGXTabWnd. If you have a different tab window you can derive from the abstract
// CGXTabWndAdapter class and implement your own adapter

class CGXTabWndAdapter
{
public:
	CGXTabWndAdapter() {};
	virtual ~CGXTabWndAdapter(){};
	
// interface that will be used by CGXTabWndMgr
	
// access
	// this will be called by CGXTabWndMgr to pass in the parent for the window
	// you can use this to create a window (as a child) or to simply render
	virtual void SetParentWnd(CWnd* pParentWnd) = 0;
	
	// return the parent window passed in.
	virtual CWnd* GetParentWnd() const = 0;

	// return the correct tab count
	virtual int GetTabCount() const = 0;

	// return the current selection
	virtual int GetCursel() const = 0;

// view creation
	// view creation interface
	virtual CWnd* CreateView(CRuntimeClass* pViewRuntimeClass,const TCHAR* pszLabel, CCreateContext* pContextDefault) = 0;
	
	//tab window creation interface
	virtual BOOL Create(const TCHAR* pszLabel, CCreateContext* pCreateContext) = 0;
	
// Worksheet
	virtual BOOL InsertWorkSheet(int nInsertBefore, CRuntimeClass* pViewRuntimeClass, CCreateContext* pContext, const TCHAR* pszLabel = 0, UINT nID = 0) = 0;
	virtual BOOL DeleteWorksheet(int nDeleteIndex) = 0;
	virtual BOOL CanInsertWorkSheet() const = 0;
	virtual BOOL CanDeleteWorkSheet() const = 0;
	
// maintenance	
	// perform clean up as appropriate. Do a 'delete this' if this object was allocated on the heap
	virtual void Destroy() = 0;
};


#endif //_GX_TAB_ADAPT_H__
