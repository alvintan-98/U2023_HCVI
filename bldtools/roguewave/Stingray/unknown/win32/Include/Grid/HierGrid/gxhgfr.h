// This is a part of the Objective Grid C++ Library.
// Copyright (C) 1999, 2002 Rogue Wave Software Inc.
// All rights reserved.
//
// This source code is only intended as a supplement to
// the Objective Grid Classes Reference and related
// electronic documentation provided with the library.
// See these sources for detailed information regarding
// the Objective Grid product.
//
// gxhgfr.h : Implementation for Find/Replace in a Hierarchy Grid.

#ifndef GX_HGFRIMP_H
#define GX_HGFRIMP_H

//
// GridMFC Extension DLL
// initialize declaration context
//

#ifdef _GXDLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA    GX_DATAEXT
#endif

class CGXGridFindReplaceImp: public CGXAbstractGridFindReplaceImp
{
public:
	virtual void OnShowFindReplaceDialog(CGXGridCore* pGrid, BOOL bFindOnly);
	virtual void OnFindNext(CGXGridCore * pGrid, LPCTSTR lpszFind, BOOL bNext, BOOL bCase);
	virtual BOOL FindText(CGXGridCore* pGrid, BOOL bSetCell);
	virtual void OnReplaceSel(CGXGridCore* pGrid, LPCTSTR lpszFind, BOOL bNext, BOOL bCase, LPCTSTR lpszReplace);
	virtual void OnReplaceAll(CGXGridCore* pGrid, LPCTSTR lpszFind, LPCTSTR lpszReplace, BOOL bCase);
	virtual void OnFindReplace(CGXGridCore* pGrid, CFindReplaceDialog* pDialog);
	virtual BOOL FindText(CGXGridCore* pGrid, ROWCOL& nRow, ROWCOL& nCol, BOOL bSetCell);
	virtual BOOL FindText(CGXControl* pControl, const GX_FR_STATE& find, ROWCOL nRow, ROWCOL nCol, BOOL bCurrentPos, BOOL bSetCell);
	virtual BOOL ReplaceAll(CGXControl* pControl, const GX_FR_STATE& find, ROWCOL nRow, ROWCOL nCol);
};

class CGXHierarchyGridFindReplaceImp : public CGXGridFindReplaceImp
{
public:
//	virtual void OnShowFindReplaceDialog(CGXGridCore* pGrid, BOOL bFindOnly);
//	virtual void OnFindNext(CGXGridCore * pGrid, LPCTSTR lpszFind, BOOL bNext, BOOL bCase);
	virtual BOOL FindText(CGXGridCore* pGrid, BOOL bSetCell);
	virtual void OnReplaceSel(CGXGridCore* pGrid, LPCTSTR lpszFind, BOOL bNext, BOOL bCase, LPCTSTR lpszReplace);
	virtual void OnReplaceAll(CGXGridCore* pGrid, LPCTSTR lpszFind, LPCTSTR lpszReplace, BOOL bCase);
	virtual void OnFindReplace(CGXGridCore* pGrid, CFindReplaceDialog* pDialog);
	virtual BOOL FindText(CGXGridCore* pGrid, ROWCOL& nRow, ROWCOL& nCol, BOOL bSetCell);
//	virtual BOOL FindText(CGXControl* pControl, const GX_FR_STATE& find, ROWCOL nRow, ROWCOL nCol, BOOL bCurrentPos, BOOL bSetCell);
//	virtual BOOL ReplaceAll(CGXControl* pControl, const GX_FR_STATE& find, ROWCOL nRow, ROWCOL nCol);

	virtual BOOL FindTextInChild(CGXGridCore* pGrid, ROWCOL nChildRow, BOOL bSetCell, BOOL bSetParent);
	virtual void ReplaceAllInChild(CGXGridCore* pGrid, ROWCOL nChildRow, LPCTSTR lpszFind, LPCTSTR lpszReplace, BOOL bCase);
};

//
// GridMFC extension DLL
// reset declaration context
//

#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

//

#endif // GX_HGFRIMP_H
