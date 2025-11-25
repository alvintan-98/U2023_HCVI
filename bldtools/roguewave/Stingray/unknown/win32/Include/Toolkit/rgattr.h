// This is a part of the Objective Toolkit C++ Library.
// Copyright © 1999, 2002 Rogue Wave Software Inc.  
// All rights reserved.
//
// This source code is only intended as a supplement to
// the Objective Toolkit Classes Reference and related
// electronic documentation provided with the library.
// See these sources for detailed information regarding
// the Objective Toolkit product.
//
// Author: Daniel Jebaraj
//
// rgattr.h

#ifndef __RG_ATTR_H__
#define __RG_ATTR_H__

#if _MSC_VER >= 1200

//
// Header include diagnostics
//
#if defined(WIN32) && defined(SEC_DBG_HEADER_DIAGNOSTICS)
	#pragma message ( __TIME__ ":  include " __FILE__ )
#endif

#include "rgbase.h"

//
// SEC Extension DLL
// Initialize declaration context
//

#ifdef _SECDLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA    SEC_DATAEXT
#endif //_SECDLL

namespace stingray_ot_rg {

template<typename eT>
struct CRgAttribute_T
{
// constructor/destructor
	CRgAttribute_T():m_nData(0){
		// no implementation
	}

	CRgAttribute_T(DWORD dw){
		m_nData = dw;
	}

	~CRgAttribute_T(){
		// no implementation
	}

// Accessors
	bool IsSet(eT e) const{
		return (m_nData & e);
	}
	
// modifiers
	void Set(eT e){
		m_nData = m_nData | e;
	}

	void Remove(eT e){
		m_nData = m_nData & (~e);
	}

	void SetAll(){
		m_nData = INT_MAX;
	}

	void ResetAll(){
		m_nData = 0;
	}

// data
protected:
	int m_nData;
};

}; //stingray::namespace ot_rg

//
// SEC Extension DLL
// Reset declaration context
//

#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif //#if _MSC_VER >= 1200

#endif //__RG_ATTR_H__
