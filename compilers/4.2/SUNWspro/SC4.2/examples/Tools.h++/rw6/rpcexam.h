/*
 *	Copyright 08 Sep 1993 Sun Microsystems, Inc.  All Rights Reserved.
 *
 *	@(#)rpcexam.h	1.3 08 Sep 1993 12:57:15
 */



const unsigned long DEMOPROG = 0x20000dad; // Some program number or other
const unsigned long DEMOVERS = 1;
const unsigned long DEMOPROC = 1;

typedef void *(*rpcproc_t)(XDR*, void*);

