// This is a part of the Objective Grid C++ Library.
// Copyright (C) 1999, 2002 Rogue Wave Software Inc.
// All rights reserved.
//
// This source code is only intended as a supplement to
// the Objective Grid Classes Reference and related
// electronic documentation provided with the library.
// See these sources for detailed information regarding
// the Objective Grid product.

#ifndef _GX_DAO_BMP_H__
#define _GX_DAO_BMP_H__

#ifndef _GXCTRLI_H
#include "grid\gxctrli.h"
#endif

/* compile this file only if DAO is supported
 */
#if _MFC_VER >= 0x0400 && !defined(_AFX_NO_DAO_SUPPORT)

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
// CGXDaoBitmap control

class CGXDaoBitmap : public CGXStatic
{
	DECLARE_CONTROL(CGXDaoBitmap)

// Construction
public:
	// Constructor & Destructor
	CGXDaoBitmap(CGXGridCore* pGrid);
	virtual ~CGXDaoBitmap(){};
	virtual void Draw(CDC* pDC, CRect rect, ROWCOL nRow, ROWCOL nCol, const CGXStyle& style, const CGXStyle* pStandardStyle);
};

//
// GridMFC extension DLL
// reset declaration context
//

#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif ///* compile this file only if DAO is supported
//_MFC_VER >= 0x0400 && !defined(_AFX_NO_DAO_SUPPORT)


#endif //_GX_DAO_BMP_H__

