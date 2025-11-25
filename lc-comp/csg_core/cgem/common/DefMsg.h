#ifndef DefMsg_h_included
#define DefMsg_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       DefMsg.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia 2004
//
//  Version:        1.0
//
//  Date:           31/3/2004
//
//  Author:         Armen Margaryan
//
//  Description:    Default primary SECS messages processing functions 
//					declaration
//
//-----------------------------------------------------------------------------
//
//  Modification history:
//
//  Date:           31/3/2004
//  Author:         Armen Margaryan
//  Comment:        Initial submission
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "HostCntl.h"

/** 
*   These functions are used to process incoming primary SECS messages. 
*
*   If you want to add your own processing function or override existing 
*   you should declare your own function, implement it and use HostCntl
*   addMsgHandler() function, so the HostDrvMgr will call your own message
*   handler. Note, that pvNotify parameter contains the address of user 
*   notification callback object if it is previously registered via setNote... 
*   functions, so if you plan to override these default functions, 
*   you can still use existing notification mechanism
*   (the limitation is to use right notification callback in appropriate 
*   process function) or develop your own.
*
*   It is not necessary to declare your own process functions here. 
*
*   If your processing function found an error while processing
*   the incoming message the process function should return false value,
*   otherwise true. 
*/


/** 
*   Processes primary SECS message
*
*   @param iHandle handle of HostCntl which should process incoming message
*
*   @param recvMsg received message
*
*   @param sendMsg message, that should be sent as a reply on received message
*   
*   @param pvNotify pointer to notification callback object if previously 
*   registered via HostCntl's setNoteXXX functions, see HostCntl class 
*   declaration
*/

bool ProcessS1F1 (int iHandle, ASMsg& recvMsg, ASMsg& sendMsg, void* pvNotify);
bool ProcessS1F13(int iHandle, ASMsg& recvMsg, ASMsg& sendMsg, void* pvNotify);
bool ProcessS2F17(int iHandle, ASMsg& recvMsg, ASMsg& sendMsg, void* pvNotify);
bool ProcessS5F1 (int iHandle, ASMsg& recvMsg, ASMsg& sendMsg, void* pvNotify);
bool ProcessS6F1 (int iHandle, ASMsg& recvMsg, ASMsg& sendMsg, void* pvNotify);
bool ProcessS6F3 (int iHandle, ASMsg& recvMsg, ASMsg& sendMsg, void* pvNotify);
bool ProcessS6F9 (int iHandle, ASMsg& recvMsg, ASMsg& sendMsg, void* pvNotify);
bool ProcessS6F11(int iHandle, ASMsg& recvMsg, ASMsg& sendMsg, void* pvNotify);
bool ProcessS6F13(int iHandle, ASMsg& recvMsg, ASMsg& sendMsg, void* pvNotify);
bool ProcessS9F1 (int iHandle, ASMsg& recvMsg, ASMsg& sendMsg, void* pvNotify);
bool ProcessS9F3 (int iHandle, ASMsg& recvMsg, ASMsg& sendMsg, void* pvNotify);
bool ProcessS9F5 (int iHandle, ASMsg& recvMsg, ASMsg& sendMsg, void* pvNotify);
bool ProcessS9F7 (int iHandle, ASMsg& recvMsg, ASMsg& sendMsg, void* pvNotify);
bool ProcessS9F9 (int iHandle, ASMsg& recvMsg, ASMsg& sendMsg, void* pvNotify);
bool ProcessS9F11(int iHandle, ASMsg& recvMsg, ASMsg& sendMsg, void* pvNotify);
bool ProcessS9F13(int iHandle, ASMsg& recvMsg, ASMsg& sendMsg, void* pvNotify);
bool ProcessS10F1(int iHandle, ASMsg& recvMsg, ASMsg& sendMsg, void* pvNotify);

#endif // #ifndef DefMsg_h_included
