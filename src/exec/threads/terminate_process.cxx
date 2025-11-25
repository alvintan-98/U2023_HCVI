//////////////////////////////////////////////////////////////////////
//             Copyright 2002, LTX Corporation, Westwood, MA
//
// Author: Yufeng Xiong
// terminate_process.cxx  --  
//
// Define the function that can be called from any thread to terminate
// the whole process
//////////////////////////////////////////////////////////////////////

#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <string.h>
#include <signal.h>
#include <pthread.h>

#include "mtplib/mtp_client.hxx"
#include "rtm.hxx"

void ghost_cleanup();


