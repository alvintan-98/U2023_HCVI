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
// Author: Haijing Ma
//

// gxsort.h : helper structs for the CGXGridSortImp class
//

#ifndef _GXSORT_H_
#define _GXSORT_H_

/////////////////////////////////////////////////////////////////////////////
// Helper structs 

#if _MFC_VER < 0x0400

// CPtrArray has no GetData() member

class CGXPtrArray: public CPtrArray
{                                         
public:
	void** GetData() { return m_pData; }
};

#endif	

struct CGXSortKey
{
	CGXSortKey();
	~CGXSortKey();

	CStringArray sKeys;
	double* darray;
	ROWCOL nId;
	const CGXSortInfoArray* pSortInfo;
};


#endif //_GXSORT_H_
