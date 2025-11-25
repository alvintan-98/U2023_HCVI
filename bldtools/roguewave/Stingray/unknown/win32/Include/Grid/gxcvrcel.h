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
// Author: Stefan Hoenig
//

// gxcvrcel.h : Covered Cells

#ifndef _GXCVRCEL_H_
#define _GXCVRCEL_H_

#ifndef _GXABSTR_H_
#include "grid\gxabstr.h"
#endif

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

/////////////////////////////////////////////////////////////////////////////
// class CGXCoverCellPool

class CGXCoveredCellPool: public CObject
{
	DECLARE_DYNCREATE(CGXCoveredCellPool)

public:
	CGXCoveredCellPool();

	static void AFXAPI ImplementCoveredCellPool();

	// Range to be checked
	CGXPtrArrayPtrArray   m_SpanPool;

	virtual POSITION GetSpanCellsRowCol(ROWCOL nRow, ROWCOL nCol);
	virtual BOOL StoreSpanCellsRowCol(ROWCOL nRow, ROWCOL nCol, ROWCOL nToRow, ROWCOL nToCol, POSITION pos);

	void InitFromRangeList(const CGXRangeList* pRangeList);

	void MakeEmpty();
};


/////////////////////////////////////////////////////////////////////////////

//
// GridMFC extension DLL
// reset declaration context
//

#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

//

#endif //_GXCVRCEL_H_
