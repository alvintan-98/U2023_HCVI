#ifndef WndMsg_h_included
#define WndMsg_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       WndMsg.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia 2004
//
//  Version:        1.0
//
//  Date:           12/7/2004
//
//  Author:         Armen Margaryan
//
//  Description:    Window messages used to send messages to the   
//
//-----------------------------------------------------------------------------
//
//  Modification history:
//
//  Date:           12/7/2004
//  Author:         Armen Margaryan
//  Comment:        Initial submission
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#define WM_CGEMBASE				(WM_USER + 300)
#define WM_ADDTOLOG				(WM_CGEMBASE + 1)
#define WM_LINKSTATECHANGE		(WM_CGEMBASE + 2)
#define WM_CONTROLSTATECHANGE	(WM_CGEMBASE + 3)
#define WM_SPOOLSTATECHANGE		(WM_CGEMBASE + 4)
#define WM_TERMINALMESSAGE		(WM_CGEMBASE + 5)
#define WM_BROADCASTMESSAGE		(WM_CGEMBASE + 6)
#define WM_REMOTECOMMAND		(WM_CGEMBASE + 7)
#define WM_ECCHANGE				(WM_CGEMBASE + 8)
#define WM_DIRLISTCHANGED		(WM_CGEMBASE + 9)
#define WM_BADPPDOWNLOAD		(WM_CGEMBASE + 10)
#define WM_ENABLEGUI			(WM_CGEMBASE + 11)
#define WM_PPSELECT				(WM_CGEMBASE + 12)
#define WM_PROCESSSTATECHANGE	(WM_CGEMBASE + 13)
#define WM_BADPPDOWNLOADED		(WM_CGEMBASE + 14)
#define WM_CGEMECCHANGED		(WM_CGEMBASE + 15)
#define WM_START				(WM_CGEMBASE + 16)
#define WM_STOP					(WM_CGEMBASE + 17)

#endif //#ifndef WndMsg_h_included