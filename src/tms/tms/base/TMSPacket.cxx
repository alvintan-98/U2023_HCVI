//**************************************************************************
//
//             Copyright (C) LTX Corp. 1999.  All Rights Reserved 
//
//**************************************************************************
//
//  Author:      Eric von Bayer
//  Description: Basic TMS Function Packet implementation.
//  History:     
//    03/19/99 EvB Created
//
//**************************************************************************

#include <stdio.h>

#include <tms/TMSPacket.hxx>
#include <tms/TMSTransport.hxx>
#include <tms/TMSVPtrKludge.hxx>

evt_TMSFunctionPacket::
evt_TMSFunctionPacket(evt_PacketClassID pcid, unsigned int fpid)
  : evt_TMSBasePacket(pcid, fpid) 
{
}


void evt_ErrorFunctionPacket::
Execute(evt_TMSActionPacket &) {
	printf("Function Packet has no implementation in this scope "
		"(PCID = %d, FPID = %d).\n", ClassID(), FunctionID() );
}

void* evt_TMSPackContext::
Shove(void *data, int len) {
	char *tptr = NULL;
	if( ( mem_ptr - mem_base + len ) > mem_size )
		return NULL;
	memcpy(tptr = mem_ptr, data, len);
	mem_ptr += len;
	return (void*) tptr;
}

/*****************************************************************************
	Functions from TMSPacketExt.hxx
*****************************************************************************/
int evt_StringExt::Sizeof(void) {
	return (Pointer() != NULL) ? ( strlen( Pointer() ) + 1) : 0;
}

void* evt_StringExt::Pack(evt_TMSPackContext &cxt) {
	return ( Pointer() != NULL ) ? (cxt.Shove( Pointer(), Sizeof() )) : NULL;
}
