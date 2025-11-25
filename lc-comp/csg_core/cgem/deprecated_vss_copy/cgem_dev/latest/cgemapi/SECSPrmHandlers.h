#ifndef SECSPrmHandlers_h_included
#define SECSPrmHandlers_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       SECSPrmHandlers.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia 2004
//
//  Version:        1.0
//
//  Date:           6/6/2004
//
//  Author:         Armen Margaryan
//
//  Description:    Primary SECS message handler functions declaration. 
//                  NOTE: this file contains information from 
//                        SEMI E5-1000 © SEMI 1982, 2000 standard
//
//-----------------------------------------------------------------------------
//
//  Modification history:
//
//  Date:           6/6/2004
//  Author:         Armen Margaryan
//  Comment:        Initial submission
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "EquipDrvMgr.h"
#include "secsapi.h"

void checkMsgIsHeaderOnly(ASMsg& recvMsg) throw (CGEMMsgErr, 
	SECSError::SECS_error);

//-----------------------------------------------------------------------------
// STREAM 1 process functions
//-----------------------------------------------------------------------------

///////////////////////////////////////////////////////////////////////////////
//  S1,F1 Are You There Request (R)                               S,H<->E,reply
// 
//  Description:    Checks if the equipment is on-line. 
//                  A function 0 response to this message means the 
//                  communication is inoperative. In the equipment, 
//                  a function 0 is equivalent to a timeout on the receive
//                  timer after issuing S1,F1 to the host.
// 
//  Structure:      Header only
//
///////////////////////////////////////////////////////////////////////////////
void ProcessS1F1 (EquipDrvMgr& mgr, ASMsg& recvMsg, 
                  ASMsg& sendMsg) throw (CGEMMsgErr, SECSError::SECS_error);

///////////////////////////////////////////////////////////////////////////////
//  S1,F3 Selected Equipment Status Request (SSR)				   S,H->E,reply
// 
//  Description:    A request to the equipment to report selected values 
//                  of its status.
//
//  Structure:      The following structure is approved for all 
//                  item formats and should be used by all new implementations:
//                  L,n
//                    1. <SVID1>
//                          .
//                          .
//                    n. <SVIDn>
//
//  Exception:      A zero-length list (structure 1) or item 
//                  (structure 2) means report all SVIDs.
//
///////////////////////////////////////////////////////////////////////////////
void ProcessS1F3 (EquipDrvMgr& mgr, ASMsg& recvMsg, 
                  ASMsg& sendMsg) throw (CGEMMsgErr, SECSError::SECS_error);

///////////////////////////////////////////////////////////////////////////////
//  S1,F11 Status Variable Namelist Request (SVNR)				   S,H->E,reply
// 
//  Description:    A request to the equipment to identify certain 
//					status variables.
//
//  Structure:      L,n
//                    1. <SVID1>
//                          .
//                          .
//                    n. <SVIDn>
//
//  Exception:      A zero length means report all SVIDs.
//
///////////////////////////////////////////////////////////////////////////////
void ProcessS1F11(EquipDrvMgr& mgr, ASMsg& recvMsg, 
                  ASMsg& sendMsg) throw (CGEMMsgErr, SECSError::SECS_error);

///////////////////////////////////////////////////////////////////////////////
//  S1,F13 Establish Communications Request (CR)				  S,H<->E,reply
// 
//  Description:    The purpose of this message is to provide a formal means of
//					initializing communications at a logical application level 
//					both on power-up and following a break in communications. 
//					It should be the following any period where host and 
//					Equipment SECS applications are unable to communicate. 
//					An attempt to send an Establish Communications Request 
//					(S1,F13) should be repeated at programmable intervals 
//					until an Establish Communications Acknowledge(S1,F14) 
//					is received within the transaction timeout period with an 
//					acknowledgement code accepting the establishment.
//
//  Structure:      L,2
//						1. <MDLN>
//						2. <SOFTREV>
//
//  Exception:      The host sends a zero-length list to the equipment.
//
///////////////////////////////////////////////////////////////////////////////
void ProcessS1F13(EquipDrvMgr& mgr, ASMsg& recvMsg, 
                  ASMsg& sendMsg) throw (CGEMMsgErr, SECSError::SECS_error);

void ProcessS1F15(EquipDrvMgr& mgr, ASMsg& recvMsg, 
                  ASMsg& sendMsg) throw (CGEMMsgErr, SECSError::SECS_error);

void ProcessS1F17(EquipDrvMgr& mgr, ASMsg& recvMsg, 
                  ASMsg& sendMsg) throw (CGEMMsgErr, SECSError::SECS_error);

//-----------------------------------------------------------------------------
// STREAM 2 process functions
//-----------------------------------------------------------------------------
void ProcessS2F13(EquipDrvMgr& mgr, ASMsg& recvMsg, 
                  ASMsg& sendMsg) throw (CGEMMsgErr, SECSError::SECS_error);

SECS_B checkECVar(EquipDrvMgr& mgr, CDataItem& diRecvVal, 
                  VID uiVID) throw (CGEMMsgErr, SECSError::SECS_error);

void ProcessS2F15(EquipDrvMgr& mgr, ASMsg& recvMsg, 
                  ASMsg& sendMsg) throw (CGEMMsgErr, SECSError::SECS_error);

void ProcessS2F17(EquipDrvMgr& mgr, ASMsg& recvMsg, 
                  ASMsg& sendMsg) throw (CGEMMsgErr, SECSError::SECS_error);

void ProcessS2F23(EquipDrvMgr& mgr, ASMsg& recvMsg, 
                  ASMsg& sendMsg) throw (CGEMMsgErr, SECSError::SECS_error);

void ProcessS2F25(EquipDrvMgr& mgr, ASMsg& recvMsg, 
                  ASMsg& sendMsg) throw (CGEMMsgErr, SECSError::SECS_error);

void ProcessS2F29(EquipDrvMgr& mgr, ASMsg& recvMsg, 
                  ASMsg& sendMsg) throw (CGEMMsgErr, SECSError::SECS_error);

void ProcessS2F31(EquipDrvMgr& mgr, ASMsg& recvMsg, 
                  ASMsg& sendMsg) throw (CGEMMsgErr, SECSError::SECS_error);

void ProcessS2F33(EquipDrvMgr& mgr, ASMsg& recvMsg, 
                  ASMsg& sendMsg) throw (CGEMMsgErr, SECSError::SECS_error);

void ProcessS2F35(EquipDrvMgr& mgr, ASMsg& recvMsg, 
                  ASMsg& sendMsg) throw (CGEMMsgErr, SECSError::SECS_error);

void ProcessS2F37(EquipDrvMgr& mgr, ASMsg& recvMsg, 
                  ASMsg& sendMsg) throw (CGEMMsgErr, SECSError::SECS_error);

void ProcessS2F41(EquipDrvMgr& mgr, ASMsg& recvMsg, 
                  ASMsg& sendMsg) throw (CGEMMsgErr, SECSError::SECS_error);

void ProcessS2F43(EquipDrvMgr& mgr, ASMsg& recvMsg, 
                  ASMsg& sendMsg) throw (CGEMMsgErr, SECSError::SECS_error);

void ProcessS2F45(EquipDrvMgr& mgr, ASMsg& recvMsg, 
                  ASMsg& sendMsg) throw (CGEMMsgErr, SECSError::SECS_error);

void ComposeS2F45Error(CDataItem& diError, SECS_U4 uiVID, SECS_B VLAACK, 
                       SECS_B LVACK, SECS_B LIMITID = 0, SECS_B LIMITACK = 0);

void ProcessS2F47(EquipDrvMgr& mgr, ASMsg& recvMsg, 
                  ASMsg& sendMsg) throw (CGEMMsgErr, SECSError::SECS_error);

//-----------------------------------------------------------------------------
// STREAM 5 process functions
//-----------------------------------------------------------------------------

void ProcessS5F3 (EquipDrvMgr& mgr, ASMsg& recvMsg, 
                  ASMsg& sendMsg) throw (CGEMMsgErr, SECSError::SECS_error);

void ProcessS5F5 (EquipDrvMgr& mgr, ASMsg& recvMsg, 
                  ASMsg& sendMsg) throw (CGEMMsgErr, SECSError::SECS_error);

void ProcessS5F7 (EquipDrvMgr& mgr, ASMsg& recvMsg, 
                  ASMsg& sendMsg) throw (CGEMMsgErr, SECSError::SECS_error);

//-----------------------------------------------------------------------------
// STREAM 6 process functions
//-----------------------------------------------------------------------------
void ProcessS6F15(EquipDrvMgr& mgr, ASMsg& recvMsg, 
                  ASMsg& sendMsg) throw (CGEMMsgErr, SECSError::SECS_error);

void ProcessS6F17(EquipDrvMgr& mgr, ASMsg& recvMsg, 
                  ASMsg& sendMsg) throw (CGEMMsgErr, SECSError::SECS_error);

void ProcessS6F19(EquipDrvMgr& mgr, ASMsg& recvMsg, 
                  ASMsg& sendMsg) throw (CGEMMsgErr, SECSError::SECS_error);

void ProcessS6F21(EquipDrvMgr& mgr, ASMsg& recvMsg, 
                  ASMsg& sendMsg) throw (CGEMMsgErr, SECSError::SECS_error);

void ProcessS6F23(EquipDrvMgr& mgr, ASMsg& recvMsg, 
                  ASMsg& sendMsg) throw (CGEMMsgErr, SECSError::SECS_error);

//-----------------------------------------------------------------------------
// STREAM 7 process functions
//-----------------------------------------------------------------------------

void ProcessS7F1 (EquipDrvMgr& mgr, ASMsg& recvMsg, 
                  ASMsg& sendMsg) throw (CGEMMsgErr, SECSError::SECS_error);

void ProcessS7F3 (EquipDrvMgr& mgr, ASMsg& recvMsg, 
                  ASMsg& sendMsg) throw (CGEMMsgErr, SECSError::SECS_error);

void ProcessS7F5 (EquipDrvMgr& mgr, ASMsg& recvMsg, 
                  ASMsg& sendMsg) throw (CGEMMsgErr, SECSError::SECS_error);

void ProcessS7F17(EquipDrvMgr& mgr, ASMsg& recvMsg, 
                  ASMsg& sendMsg) throw (CGEMMsgErr, SECSError::SECS_error);

void ProcessS7F19(EquipDrvMgr& mgr, ASMsg& recvMsg, 
                  ASMsg& sendMsg) throw (CGEMMsgErr, SECSError::SECS_error);

//-----------------------------------------------------------------------------
// STREAM 10 process functions
//-----------------------------------------------------------------------------

void ProcessS10F3 (EquipDrvMgr& mgr, ASMsg& recvMsg, 
                  ASMsg& sendMsg) throw (CGEMMsgErr, SECSError::SECS_error);

void ProcessS10F5 (EquipDrvMgr& mgr, ASMsg& recvMsg, 
                  ASMsg& sendMsg) throw (CGEMMsgErr, SECSError::SECS_error);

//-----------------------------------------------------------------------------
// STREAM 13 process functions
//-----------------------------------------------------------------------------

void ProcessS13F1 (EquipDrvMgr& mgr, ASMsg& recvMsg, 
                  ASMsg& sendMsg) throw (CGEMMsgErr, SECSError::SECS_error);

void ProcessS13F3 (EquipDrvMgr& mgr, ASMsg& recvMsg, 
                  ASMsg& sendMsg) throw (CGEMMsgErr, SECSError::SECS_error);

void ProcessS13F5 (EquipDrvMgr& mgr, ASMsg& recvMsg, 
                  ASMsg& sendMsg) throw (CGEMMsgErr, SECSError::SECS_error);

void ProcessS13F7 (EquipDrvMgr& mgr, ASMsg& recvMsg, 
                  ASMsg& sendMsg) throw (CGEMMsgErr, SECSError::SECS_error);

void ProcessS13F9 (EquipDrvMgr& mgr, ASMsg& recvMsg, 
                  ASMsg& sendMsg) throw (CGEMMsgErr, SECSError::SECS_error);


#endif // #ifndef SECSPrmHandlers_h_included
