///////////////////////////////////////////////////////////////////////////////
// Stingray Software Extension Classes
// Copyright © 1999, 2002 Rogue Wave Software Inc.  
// All rights reserved.
//
// This source code is only intended as a supplement to
// the Objective Toolkit Class Reference and related
// electronic documentation provided with the library.
// See these sources for detailed information regarding
// the Objective Toolkit product.
//

#ifndef __SECJSCRIPTLANGUAGE_H_
#define __SECJSCRIPTLANGUAGE_H_

#include "toolkit\ActvHost\LangObj.h"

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

class SECAJScriptLang : public SECALangAwareObj
{
public:
  virtual CString EventForItem( const CString &strItem,
								const CString &strEventName);

  virtual CString EventHandler( const CString &strItem,
								const SECA_EventParamArray &params );
};

//
// SEC Extension DLL
// Reset declaration context
//

#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif		// __SECJSCRIPTLANGUAGE_H_
