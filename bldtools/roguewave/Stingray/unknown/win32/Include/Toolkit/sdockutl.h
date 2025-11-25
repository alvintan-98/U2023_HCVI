/////////////////////////////////////////////////////////////////////////////
// sdockutl.h : SECDockViewsUtil functions
//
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
// Author:       
// Description:  SECDockViewsUtils functions
//
#ifndef __SDOCKUTL_H__
#define __SDOCKUTL_H__

#ifndef __SDOCKFRM_H__
#include "toolkit\sdockfrm.h"
#endif

namespace SECDockViewsUtil {

	//@func Activate any visible docking frame
	BOOL OnActivateDockable ( SECDockableFrame* pwndExclude = NULL );

	//@func Determine if there is an MDI child that can be activated.
	BOOL CanActivateMDIChild ( CWnd* pwndExclude = NULL );

	//@func Given a dockable frame, determine if it and its parents are visible
	BOOL IsDockableFrameVisible ( SECDockableFrame* pwndTest );
}

#endif // __SDOCKUTL_H__
