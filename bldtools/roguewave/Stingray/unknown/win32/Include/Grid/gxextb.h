#ifndef _GX_EX_TAB_WND_MGR__
#define _GX_EX_TAB_WND_MGR__

#include "grid\gxtbmgr.h"

//
// GridMFC Extension DLL
// initialize declaration context
//

#if	defined(_GXDLL) && !defined(_GXNOEXTSTATE) 
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA    GX_DATAEXT
#endif


class CGXExTabWndMgr : public CGXTabWndMgr
{
	DECLARE_SERIAL(CGXExTabWndMgr)
public:
	
// constructors / destructors
	CGXExTabWndMgr();
	
	CGXExTabWndMgr(CWnd* pTabParent);
	
	virtual ~CGXExTabWndMgr();

// access
	void SetLDocument(CGXDocument* pDocument);
	
//overrides
	virtual BOOL ReadDocumentsFromArchive(CArchive& ar, CGXDocument* pDocThis, int nIndex = 0);
	virtual BOOL ExIterateAndLoadDocuments(CArchive& ar, CGXDocument* pDocThis, int nIndex);
	
	virtual BOOL StoreDocumentsInArchive(CArchive& ar);
	virtual BOOL ExIterateAndSaveDocuments(CArchive& ar) const;

protected:
	CGXDocument* m_pLoneDocument;

};

//
// GridMFC extension DLL
// reset declaration context
//

#if !defined(_GXNOEXTSTATE) 
#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR
#endif

#endif //_GX_EX_TAB_WND_MGR__
