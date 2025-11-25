#ifndef TMS_GLUE_HXX
#define TMS_GLUE_HXX

//**************************************************************************
//
//             Copyright (C) LTX Corp. 1998.  All Rights Reserved 
//
//**************************************************************************
//
//  Author:      Eric von Bayer
//  Description: Functional Stub interface for dealing with TMS specific
//               functionality in TMS inspecific code.
//  History:     
//    06/22/99 EvB Created
//
//**************************************************************************

#ifdef TMS
// Class names used to prevent errors or cyclic include problems
class evTMSContext;
class evTMSModule;


// This class holds TMS specific Context information
class evTMSContextExt;

// Functional stubs for creating and deleting the TMS specific Context information
evTMSContextExt *TMSCreateContextExt(void);
void TMSDeleteContextExt(evTMSContextExt *cxt);

// Callback to be run on context switching
void TMSContextSwitchCallback(evTMSContext &new_context);


// This class holds TMS specific Context information
class evTMSModuleExt;

// Functional stubs for creating and deleting the TMS specific Context information
evTMSModuleExt *TMSCreateModuleExt(void);
void TMSDeleteModuleExt(evTMSModuleExt *cxt);

// Callback to be run on context switching
void TMSModuleSwitchCallback(evTMSModule &new_context);

#endif

// Get the board ID for the TMS
unsigned int TMSBoardID(void);

// Get the Action Packet Server Host IP 
unsigned int TMSServerHostIP(int head);

// Get the Action Packet Server Host Port 
int TMSServerHostPort(int head);

#endif /* TMS_GLUE_HXX */

