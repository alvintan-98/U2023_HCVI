/*
 * Copyright (c) 1999-2004 Ed Dean
 * All Rights Reserved
 *
 * This software has been provided as part of an overall software project
 * to StepTech Inc. of Hopkington Mass and LTX of Westwood Mass through a software license.
 *
 * This copyright may not be removed or altered in any way.
 */

#include "MsgRouteList.h"

static MsgRouteList masterMsgRouteList;

// copy;
MsgRouteList::MsgRouteList(const MsgRouteList &mrl)
{
     Init();

     *this = mrl;
}

// create;
MsgRouteList::MsgRouteList()
{
     Init();
}

MsgRouteList::~MsgRouteList()
{
     DeleteAllRoutes();
}

void
MsgRouteList::DeleteAllRoutes(void)
{
     MsgRoute *mr = m_firstMsgRoute;
     while(mr)
     {
	  MsgRoute *nmr = (MsgRoute *)mr->Next();
	  delete mr;
	  mr = nmr;
     }
     m_firstMsgRoute = m_lastMsgRoute = (MsgRoute *)0;
     m_numRoutes = 0;
}

// member functions;
void
MsgRouteList::InsertMsgRoute(const MsgRoute          &msgRoute)
{
     MsgRoute *mr = new MsgRoute(msgRoute);

     InsertMsgRoute(mr);
}

void
MsgRouteList::InsertMsgRoute(const MsgRouteList      &msgRouteList)
{
     MsgRoute *mr = msgRouteList.m_lastMsgRoute;

     while(mr)
     {
	  InsertMsgRoute(*mr);
	  mr = (MsgRoute *)mr->Prev();
     }
}
void
MsgRouteList::AppendMsgRoute(const MsgRoute          &msgRoute)
{
     MsgRoute *mr = new MsgRoute(msgRoute);

     AppendMsgRoute(mr);
}

void
MsgRouteList::AppendMsgRoute(const MsgRouteList      &msgRouteList)
{
     MsgRoute *mr = msgRouteList.m_firstMsgRoute;

     while(mr)
     {
	  AppendMsgRoute(*mr);
	  mr = (MsgRoute *)mr->Next();
     }
}
unsigned int 
MsgRouteList::RouteMsg (MsgID msg) const
{
     unsigned int ret = ROUTEMSG_OK;
     if (msg)
     {
	  const MsgRoute *mr = m_firstMsgRoute;

	  while(mr)
	  {
	       ret = mr->RouteMsg(msg);
	       if (ret != ROUTEMSG_OK)
	       {
		    mr = (MsgRoute *)0;
	       }
	       else
	       {
		    mr = (const MsgRoute *)mr->Next();
	       }
	  }
     }
     return ret;
}

const MsgRouteList &
MsgRouteList::operator= (const MsgRouteList &mrl)
{
     DeleteAllRoutes();

     AppendMsgRoute(mrl);
     return *this;
}

const MsgRouteList &
MsgRouteList::operator+=(const MsgRouteList &mrl)
{
     AppendMsgRoute(mrl);
     return *this;
}

const MsgRouteList &
MsgRouteList::operator-=(const MsgRouteList &mrl)
{
     InsertMsgRoute(mrl);
     return *this;
}

void
MsgRouteList::InsertMsgRoute(MsgRoute *mr)
{
     if (m_firstMsgRoute)
     {
	  m_firstMsgRoute->Add((Dlink *)mr, DLINK_ADD_BEFORE_THIS);
	  m_firstMsgRoute = mr;
	  m_numRoutes++;
     }
     else
     {
	  m_firstMsgRoute = m_lastMsgRoute = mr;
	  m_numRoutes = 1;
     }
}


void
MsgRouteList::AppendMsgRoute(MsgRoute *mr)
{
     if (m_lastMsgRoute)
     {
	  m_lastMsgRoute->Add((Dlink *)mr, DLINK_ADD_AFTER_THIS);
	  m_lastMsgRoute = mr;
	  m_numRoutes++;
     }
     else
     {
	  m_firstMsgRoute = m_lastMsgRoute = mr;
	  m_numRoutes = 1;
     }
}

/*** Static members *****/

MsgRouteList *
MsgRouteList::GetMasterRouteList(void)
{
     return &masterMsgRouteList;
}


#ifdef TEST_MsgRouteList

#include "FuncApiImpl.h"

#if defined(WIN32) || defined(V3)
#if defined(WIN32)
#include <stdarg.h>
#else
#include <unistd.h>
#endif
#include <iostream>
#include <fstream>
#else
#include <iostream.h>
#include <fstream.h>
#include <stdlib.h>
#include <stdio.h>
#endif

#include <string>

#ifndef WIN32
#define stricmp strcasecmp
#define _vsnprintf vsnprintf
#endif

#include <assert.h>

ObjectList<Msg>     olMsg;

unsigned int _stdcall
Route1(MsgID mid)
{
     Msg *msg = (Msg *)mid;

     if (msg)
     {
	  *msg = MSG_DEBUG;
     }
     return ROUTEMSG_IGNORE;
}

unsigned int _stdcall
Route2(MsgID mid)
{
     Msg *msg = (Msg *)mid;

     assert(0);
     return ROUTEMSG_IGNORE;
}

unsigned int _stdcall
PrintMsg(MsgID mid)
{
     Msg *msg = (Msg *)mid;

     if (!msg) assert(0);

     Msg::PrintMsg(mid);
     *msg = "Routed by PrintMsg";

     return ROUTEMSG_OK;
}

int
main(int argc, char **argv)
{
     Msg msg;
     msg.ObjID   ("TEST_MSGROUTE");
     msg.Function("main");
     msg.Type    (MSG_TRACEIN);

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

     MsgRouteList mrl;
     mrl.AppendMsgRoute(Route1);
     mrl.AppendMsgRoute(Route2);
     mrl.InsertMsgRoute(PrintMsg);

     unsigned int ret;
     ret = mrl.RouteMsg((MsgID )&msg);

     if (ret != ROUTEMSG_IGNORE)  assert(0);
     if (msg.Type() != MSG_DEBUG) assert(0);

     ret = PrintMsg((MsgID )&msg);
     if (ret != ROUTEMSG_OK) assert(0);

     return 0;
}
#endif
