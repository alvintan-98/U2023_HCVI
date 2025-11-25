/*
 * Copyright (c) 1999-2004 Ed Dean
 * All Rights Reserved
 *
 * This software has been provided as part of an overall software project
 * to StepTech Inc. of Hopkington Mass and LTX of Westwood Mass through a software license.
 *
 * This copyright may not be removed or altered in any way.
 */

#include "MsgRoute.h"

MsgRoute::MsgRoute(const MsgRoute &msgRoute) : Dlink()
{
     Init();

     *this = msgRoute;
}

MsgRoute::MsgRoute(unsigned int (_stdcall *func)(MsgID msg))
{
     Init();

     m_func = func;
}

MsgRoute::~MsgRoute()
{
}

unsigned int 
MsgRoute::RouteMsg(MsgID msg) const
{
     unsigned int ret = ROUTEMSG_OK;

     if (m_func && msg)
     {
	  ret = (*m_func)(msg);
     }
     return ret;
}

const MsgRoute &
MsgRoute::operator=(const MsgRoute &msgRoute)
{
     m_func = msgRoute.m_func;
     return *this;
}

#ifdef TEST_MsgRoute

#include "FuncApiImpl.h"

#ifndef WIN32
#include <iostream.h>
#include <fstream.h>
#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#else
#include <stdarg.h>
#include <iostream>
#include <fstream>
#endif

#include <string>
#ifndef WIN32
#define stricmp strcasecmp
#endif
#include <assert.h>

ObjectList<Msg>     olMsg;

unsigned int _stdcall
PrintMsg(MsgID mid)
{
     Msg *msg = (Msg *)mid;
     if (!msg) assert(0);

     Msg::PrintMsg(mid);

     *msg = "Routed by PrintMsg";

     return ROUTEMSG_IGNORE;
}

int
main(int argc, char **argv)
{
     Msg msg;
     msg.ObjID   ("TEST_MSGROUTE");
     msg.Function("main");
     msg.Type(MSG_TRACEIN);

     msg.FileName(__FILE__);
     msg.Line    (__LINE__);

     msg = "(int argc [";
     msg += argc;
     msg += "] argv = [";
     msg += (unsigned int)argv;
     msg += "], '";

     int i;
     for(i=0; i < argc; i++)
     {
	  msg += argv[i];
	  msg += "', ";
     }

     MsgRoute printMsg(PrintMsg);

     unsigned int ret;
     ret = printMsg.RouteMsg((MsgID)&msg);

     if (ret != ROUTEMSG_IGNORE) assert(0);
     ret = printMsg.RouteMsg((MsgID)&msg);
     if (ret != ROUTEMSG_IGNORE) assert(0);

     return 0;
}
#endif
