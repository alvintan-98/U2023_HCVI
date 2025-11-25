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
// rgchange.h

#ifndef __RG_CHNG_H__
#define __RG_CHNG_H__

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

// default implementation to manage dirty state flag
//@doc CRgChange
//@class CRgChange | This class is used by <c CRgProcessor>, <c CRgSubState> and
//<c CRgState> to maintain information about whether their
//states were changed since the last compilation (<mf CRgProcessor::Compile>). If you are
//setting up the scanner statically in the <mf CRgProcessor::Initialize> method 
//as in the deals sample then you do not have to worry about
//checking the flag since you basically need to call Compile only once after you
//have set everything up.
//@xref <c CRgProcessor>
//@base public | CRgChange
struct CRgChange : public IChange
{
// constructor/destructor	
	CRgChange():m_bIsDirty(false){
		 // no implementation
	}

	virtual ~CRgChange(){
		// no implementation
	}

// accessor
	//@cmember
	//You can call this function to check if the dirty flag is set.
	virtual bool IsDirty() const{
		return m_bIsDirty;
	}

// modifier	
	virtual bool SetDirty(bool b = true){
		bool _b = m_bIsDirty; 
		m_bIsDirty = b;
		return _b;
	}

protected:
	bool m_bIsDirty;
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

#endif //__RG_CHNG_H__
