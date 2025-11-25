#ifndef _GX_EX_EX_BASE_H__
#define _GX_EX_EX_BASE_H__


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


class CGXExcelGrid
{

public:
	// Construction
	CGXExcelGrid(CWnd* pGridWnd = NULL, CDocument* pGridDoc = NULL, BOOL bIsViewContext = FALSE);
	virtual ~CGXExcelGrid();

	// operations
	virtual BOOL OnPasteFromClipboardImpl(const CGXRange& rg);
	virtual BOOL OnCheckClipboardFormatImpl();
	virtual BOOL CopyRangeImpl(const CGXRangeList& selList);
	
	virtual BOOL IsFormulaMode();

#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:
	// implemented with typecasting
	virtual CGXGridCore* GetCorePtr();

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

//

#endif //_GX_EX_EX_BASE_H__
