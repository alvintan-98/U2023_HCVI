/*************************************************************
** This is a part of the Objective Edit C++ class library.  **
** Copyright (C) 1999, 2002 Rogue Wave Software Inc.         **
** All rights reserved.                                     **
**                                                          **
** This source code is only intended as a supplement to the **
** Objective Edit Class Reference and related               **
** electronic documentation provided with the library.      **
** See these sources for detailed information regarding the **
** Objective Edit class library.                            **
*************************************************************/

#ifndef __EDITRES_H__
#define __EDITRES_H__

// OE Extension DLL
// Initialize declaration context
#ifdef _SECEDITDLL
	#undef AFX_DATA
	#define AFX_DATA OE_DATAEXT
#endif // _SECEDITDLL

// editres.h
// Placeholder for editres.h as used in OE 1.x
#include "SECEditRes.h"

// Include backward compatibility defines
#include "SECEditRes1xDefine.h"

// OE Extension DLL
// Reset declaration context
#undef AFX_DATA
#define AFX_DATA

#endif //__EDITRES_H__
