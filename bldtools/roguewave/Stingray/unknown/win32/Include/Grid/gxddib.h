// This is a part of the Objective Grid CCE C++ Library.
// Copyright (C) 1999, 2002 Rogue Wave Software Inc. 
// Copyright (C) 1995,1997 Stingray Software
// All rights reserved.
//
// This source code is only intended as a supplement to
// the Objective Grid CCE Classes Reference and related
// electronic documentation provided with the library.
// See these sources for detailed information regarding
// the Objective

#ifndef _GXDDIB_H_
#define _GXDDIB_H_

#if _MFC_VER >= 0x0400 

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


class CGXDataDib : public CGXDIB 
{
public:
// constructor 
	CGXDataDib();
	virtual ~CGXDataDib();
	
	static HANDLE AFXAPI Draw(CDC* pDC, const COleVariant& var, LPRECT lpRect, int nStretchFlags = none, 
		UINT ntAlign = DT_TOP|DT_LEFT, LPRECT lpSrc = NULL, HANDLE hBitmap = NULL, BOOL bFree = FALSE);
	
	// locate the actual bitmap data in a buffer
	static HANDLE AFXAPI LocateBitmap(const COleVariant& var, BOOL bIncludeFileHeader = FALSE);
};

//
// GridMFC extension DLL
// reset declaration context
//

#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif //_MFC_VER >= 0x0400 

#endif //_GXDDIB_H_
