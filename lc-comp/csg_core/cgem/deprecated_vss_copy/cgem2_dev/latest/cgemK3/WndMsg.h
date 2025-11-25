#ifndef WndMsg_h_included
#define WndMsg_h_included
//-----------------------------------------------------------------------------
//
//  Workfile:       WndMsg.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        8/7/2005 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    Window messages definition.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           8/7/2005
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#define WM_CGEMBASE				(WM_USER + 300)
#define WM_LINKSTATECHANGE		(WM_CGEMBASE + 2)
#define WM_CONTROLSTATECHANGE	(WM_CGEMBASE + 3)
#define WM_SPOOLSTATECHANGE		(WM_CGEMBASE + 4)
#define WM_PROCESSSTATECHANGE   (WM_CGEMBASE + 5)
#define WM_TERMINALMESSAGE		(WM_CGEMBASE + 6)

#endif // #ifndef WndMsg_h_included
