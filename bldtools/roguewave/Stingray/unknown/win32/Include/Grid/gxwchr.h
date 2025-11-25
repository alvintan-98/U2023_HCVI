// This is a part of the Objective Grid Pro C++ Library.
// Copyright (C) 1999, 2002 Rogue Wave Software Inc.
// All rights reserved.
//
// This source code is only intended as a supplement to
// the Objective Grid Classes Reference and related
// electronic documentation provided with the library.
// See these sources for detailed information regarding
// the Objective Grid product.
//
// Author: Daniel Jebaraj
//
// "gxwchr.h" : interface of the CGXWChar class
//
/////////////////////////////////////////////////////////////////////////////
#ifndef _GX_W_CHR_H__
#define _GX_W_CHR_H__

// simple helper class for wide characters
class CGXWChar
{
public:
// construction
	CGXWChar();
	
	CGXWChar(char* psz, UINT uiPage = CP_ACP, DWORD dwFlags = 0);
	
	CGXWChar(WCHAR* pszW, UINT uiPage = CP_ACP, DWORD dwFlags = 0);
	
	virtual ~CGXWChar();
	
// access interface
	const WCHAR* GetWChar();
	
	// you must take care to realloc and then call SetWChar when you call this
	// call Detach if you do not want to do this
	WCHAR* GetWCharRef();
	
	void Attach(WCHAR* pszW);
	WCHAR* Detach();
	
	// access
	void SetWChar(const WCHAR* pszW);
	void SetChar(const char* psz);

	UINT GetCodePage() const;
	void SetCodePage(UINT uiPage);

	DWORD GetFlags() const;
	void SetFlags(DWORD dwFlags);
	
// static helpers
	// They use defaults for member data
	static WCHAR* ConvertDef(const char* psz);
	static void FreeAllocData(WCHAR*& pszW);
	
protected:
// helpers
	static void ReportError();

	WCHAR* Convert(const char* psz);
	WCHAR* Clone(const WCHAR* pszW);
	
	void Free();

// data
	WCHAR* m_pszWChar;
	
	// code page
	UINT m_uiPage;
	
	// flags
	DWORD m_dwFlags;
};

#endif //_GX_W_CHR_H__
