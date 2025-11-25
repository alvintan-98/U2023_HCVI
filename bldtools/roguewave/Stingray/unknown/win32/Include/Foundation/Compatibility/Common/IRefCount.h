/////////////////////////////////////////////////////////////////////////////
//
// IRefCount.h
//
// Stingray Foundation Library
// Copyright © 1999, 2002 Rogue Wave Software Inc.
// All rights reserved.
// 
// This source code is only intended as a supplement to the Stingray
// Foundation Library and related electronic documentation provided with
// the library. See these sources for detailed information regarding the
// product.
//
//
// Author:       Dean Hallman
// Description:  Declaration of IRefCount interface.
//
// $Header: $
// $NoKeywords: $

// @doc MISC

#ifndef __IREFCOUNT_H__
#define __IREFCOUNT_H__

//
// CMN Extension DLL
// Initialize declaration context
//
#ifdef _CMNDLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA    MVC_DATAEXT
#endif //_CMNDLL


/////////////////////////////////////////////////////////////////////////////
//
// IRefCount
//
//@class 
// IRefCount is an interface that can be mixed into any derivation to allow
// the class instances to be referenced counted.  When the reference count
// reaches zero, the class automatically deletes itself.
// 

class IRefCount
{
protected:
	int m_dwRefCount;

public:
	IRefCount() {
		m_dwRefCount = 0;
	};

	virtual ~IRefCount() {}

	virtual void AddRef() {
		m_dwRefCount++;
	};

	virtual void Release() {
		--m_dwRefCount;
		if (!m_dwRefCount)
			delete this;
	};
};

//
// MVC Extension DLL
// Reset declaration context
//

#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif  // __IREFCOUNT_H__
