//////////////////////////////////////////////////////////////////////
//             Copyright 1998, LTX Corporation, Westwood, MA
//
// Author: Shah Alam
// eal_server.hxx 
//
//      This is the header file for the server side of the RPC for the
//	Envision Access Library.
//
//      Server Applications (envif) must include mtplib/eal_server.hxx
//      and must link in any one of the following:
//		/vobs/ltx_mtp/mtplib/sun/eal_server.o
//		/vobs/ltx_mtp/mtplib/envision/eal_server.o
//
//
//////////////////////////////////////////////////////////////////////
#ifndef EAL_SERVER_HXX
#define EAL_SERVER_HXX

#include "include/ipc_msg.hxx"

//RPC hander routine for Envision Access Library
extern int rpc_handler_eal(IPC_MSG& msg);

#endif
 
