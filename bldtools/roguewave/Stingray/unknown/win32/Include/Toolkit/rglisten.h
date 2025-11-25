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
// rglisten.h

#ifndef __RG_LISTEN_H__
#define __RG_LISTEN_H__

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

class CRgProcessor;

//@doc CRgDefListener 
//@class | This class is added to <c CRgProcessor> class' internal
//list of listeners using the <mf CRgProcessor::AddListener>
//function. Listeners will be notified when a match takes place.
//You will have to derive from this class to listen to the events.
//Usually you will only override OnMatch. Please refer to the deals
//sample for typical usage.
//@xref <c CRgProcessor>
//@base public | CRgChange
struct CRgDefListener : public IClean
{
	//@cmember
	//This method will be called when the processor starts the token scanning process.
	virtual void OnMatchStart(){
		// no implementation
	}
	
	//@cmember
	//This method will be called when the processor finds a match.
	//Please refer to the deals sample for typical usage.
	virtual void OnMatch(RGTOKENID tokenid, CRgString::const_iterator citbegin, CRgString::const_iterator citend,
		DWORD dwOffset, const CRgMatch& actualMatch, CRgProcessor* pProcess){
		// no implementation
	}

	//@cmember
	//This method will be called when the scanning process ends.
	virtual void OnMatchEnd(){
		// no implementation
	}

	//@cmember
	//This method will be called when the state used for scanning changes as a result
	//of a match
	virtual void OnChangeState(const CRgState* pOldState, const CRgState* pNewState,
		CRgString::const_iterator citbegin, CRgString::const_iterator citend, CRgProcessor* pProcess){
		// no implementation
	}

	virtual void Cleanup(){
		// no implementation
	}

	virtual void Destroy(){
		delete this;
	}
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

#endif //__RG_LISTEN_H__
