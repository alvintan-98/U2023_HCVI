/*
 * Copyright (c) 1999-2004 Ed Dean
 * All Rights Reserved
 *
 * This software has been provided as part of an overall software project
 * to StepTech Inc. of Hopkington Mass and LTX of Westwood Mass through a software license.
 *
 * This copyright may not be removed or altered in any way.
 */

#include "MsgList.h"
#include "FuncApiImpl.h"

#include <assert.h>

typedef struct 
{
     MsgType       type;
     unsigned int index;
} MsgTypes;

MsgTypes MsgTypeIndex[] =
{
     {MSG_NORMAL,   1},
     {MSG_TRACEIN,  2},
     {MSG_TRACEOUT, 3},
     {MSG_DEBUG,    4},
     {MSG_WARNING,  5},
     {MSG_ERROR,    6},
     {MSG_FATAL,    7},
};

#define MAX_MSG_TYPES (sizeof(MsgTypeIndex) / sizeof(MsgTypes))

extern ObjectList<MsgList> olMsgList;

MsgList::MsgList(const char *name)
{
     Init();

     m_name = (name != (const char *)0) ? name : "";
}

MsgList::~MsgList()
{
     ClearMsgs(); 
}

signed int          
MsgList::ClearMsgs     (void)
{
     Enter();

     ClearAddedMsgs();

     Msg *m = m_msgList;
     while(m)
     {
	  Msg *n = (Msg *)m->Next();
	  RemoveMessage(m);
	  m = n;
     }

     m = m_queued;
     while(m)
     {
	  Msg *n = (Msg *)m->Next();
	  RemoveMessage(m);
	  m = n;
     }
     m_queued = (Msg *)0;

     ResetCounters();

     Leave();
     return 0;
}


void
MsgList::ClearAddedMsgs(void)
{
     Enter();

     Msg *m = m_addedMsg;
     while(m)
     {
	  Msg *n = (Msg *)m->Next();
	  RemoveMessage(m);
	  m = n;
     }

     Leave();
}


void          
MsgList::ClearAddedCounters(void)       
{ 
     Enter();

     m_addedMsgs   = 0;    

     unsigned int i;
     for(i=0; i < MSG_MAX_TYPES; i++)
     {
	  m_addedMsgType[i] = 0;
     }
     Leave();
}


unsigned int 
MsgList::NumMsgs(void)                         const
{
     return m_numMsgs;
}


unsigned int 
MsgList::NumAddedMsgs        (void)            const
{
     return m_addedMsgs;
}

unsigned int 
MsgList::NumAddedMsgs       (MsgTypeList mtl) const
{
     unsigned int ret = 0;
     unsigned int i;

     Enter();

     for(i = 0; i < MAX_MSG_TYPES; i++)
     {
	  if (mtl & MsgTypeIndex[i].type)
	  {
	       ret += m_addedMsgType[i];
	  }
     }

     Leave();

     return ret;
}    

const Msg    *
MsgList::FirstMsg(void)
{ 
     Enter();
     m_curMsg = m_msgList; 
     Leave();

     return m_curMsg;
}


void          
MsgList::Ignore          (MsgTypeList msgTypes)
{
     Enter();
     m_filter |= (msgTypes & MSG_ALLTYPES);
     Leave();
}


const Msg    *
MsgList::ADDMSG              (const Msg     &msg,
			      const char    *fileName,
			      unsigned int  line)
{
     Enter();

     if (m_filter & msg.Type())
     {
	  Leave();
	  return (const Msg *)0;
     }

     Msg *myMsg = new Msg(msg);
     myMsg->SetThreadID();

     if (fileName && *fileName)
     {
	  myMsg->FileName(fileName);
     }
     if (line)
     {
	  myMsg->Line(line);
     }

     if (m_inRoute)
     {
	  if (m_queued)
	  {
	       m_queued->Add((Dlink *)myMsg);
	  }
	  else
	  {
	       m_queued = myMsg;
	  }
	  Leave();
	  return myMsg;
     }

     m_inRoute = 1;

 AddQueued:

     Leave();
     if (m_MsgRouteList.RouteMsg((MsgID )myMsg) != ROUTEMSG_OK)
     {
	  Enter();
	  if (m_queued)
	  {
	       Msg *t = m_queued;
	       m_queued = (Msg *)m_queued->Next();
	       *myMsg   = *t;
	       delete t;
	       goto AddQueued;
	  }
	  delete myMsg;
	  m_inRoute = 0;
	  Leave();
	  return (const Msg *)0;
     }
     Enter();

     MsgRouteList *masterRouteList = (m_ignoreMasterRoutes) ?
	  (MsgRouteList *)0 : MsgRouteList::GetMasterRouteList();

     Leave();

     if (masterRouteList && 
	 (masterRouteList->RouteMsg((MsgID )myMsg) != ROUTEMSG_OK))
     {
	  Enter();
	
	  if (m_queued)
	  {
	       Msg *t = m_queued;
	       m_queued = (Msg *)m_queued->Next();
	       *myMsg   = *t;
	       delete t;
	       goto AddQueued;
	  }

	  delete myMsg;
	  m_inRoute = 0;
	  Leave();
	  return (const Msg *)0;
     }

     Enter();
     m_inRoute = 0;
     const Msg *ret = ADDMSG(myMsg);

     if (m_queued)
     {
	  Msg *t = m_queued;
	  m_queued = (Msg *)m_queued->Next();
	  myMsg   = new Msg(*t);
	  delete t;
	  goto AddQueued;
     }
   
     Leave();
     return ret;
}

const Msg *
MsgList::ADDMSG(Msg *msg)                 
{ 
     Enter();
     if (m_lastMsg) 
     {
	  m_lastMsg->Add((Dlink *)msg, DLINK_ADD_AFTER_THIS);
	  m_lastMsg = msg;
     }
     else
     {
	  m_msgList = m_lastMsg = msg;
	  if (m_name.length() <= 0) m_name = msg->ObjID();
     }
     if (!m_curMsg)
     {
	  m_curMsg = msg;
     }

     if (!m_addedMsg)
     {
	  m_addedMsg = msg;
     }
     if (!m_curAddedMsg)
     {
	  m_curAddedMsg = msg;
     }

     m_numMsgs++;
     m_addedMsgs++;

     unsigned int i;
     for(i=0; i < MAX_MSG_TYPES; i++)
     {
	  if (MsgTypeIndex[i].type == msg->Type())
	  {
	       m_numMsgType  [i] = m_numMsgType  [i] + 1;
	       m_addedMsgType[i] = m_addedMsgType[i] + 1;
	       break;
	  }
     }

     if (m_addedMsgType[5] ||
	 m_addedMsgType[6] ||
	 m_addedMsgType[7])
     {
	  SetProblem();
     }

     Leave();
     return msg;
}
void
MsgList::RemoveMessage(Msg *m)
{
     Enter();
     if (m == m_msgList)
     {
	  m_msgList = (Msg *)m_msgList->Next();
     }
     if (m == m_curAddedMsg)
     {
	  m_curAddedMsg = (Msg *)m_curAddedMsg->Next();
     }
     if (m == m_lastMsg)
     {
	  m_lastMsg = (Msg *)m_lastMsg->Prev();
     }

     if (m == m_addedMsg)
     {
	  m_addedMsg = (Msg *)m_addedMsg->Next();
     }
     if (m == m_curAddedMsg)
     {
	  m_curAddedMsg = (Msg *)m_curAddedMsg->Next();
     }
   
     delete m;
     ResetCounters();
     Leave();

}

void
MsgList::ResetCounters(void)
{
     unsigned int i;

     Enter();

     ClearProblem();

     m_numMsgs  = m_addedMsgs                =        0;

     for(i = 0; i < MSG_MAX_TYPES; i++)
     {
	  m_numMsgType  [i] = 0;
	  m_addedMsgType[i] = 0;
     }

     Msg *m          = m_msgList;
     bool IsAddedMsg = 0;

     while(m)
     {
	  if (m == m_addedMsg)
	  {
	       IsAddedMsg = 1;
	  }
	  m_numMsgs++;

	  for(i=0; i < MAX_MSG_TYPES; i++)
	  {
	       if (MsgTypeIndex[i].type == m->Type())
	       {
		    m_numMsgType[i] = m_numMsgType[i] + 1;
		    if (IsAddedMsg)
		    {
			 m_addedMsgs++;
			 m_addedMsgType[i] = m_addedMsgType[i] + 1;
			 break;
		    }
	       }
	  }
	  m = (Msg *)m->Next();
     }

     if (m_addedMsgType[5] ||
	 m_addedMsgType[6])
     {
	  SetProblem();
     }
     Leave();
}

void    
MsgList::ClearProblem()
{
     Enter();
     m_problem = false;
     Leave();
}

void    
MsgList::SetProblem()
{
     Enter();
     m_problem = false;
     Leave();
}

void
MsgList::Init(void)
{
     m_ignoreMasterRoutes = 0;
     m_inRoute = 0;
     m_queued  = (Msg *)0;
     m_filter  = 0;
     m_problem = false;
    
#ifndef _DEBUG
     Ignore(MSG_TRACEIN | MSG_TRACEOUT | MSG_DEBUG);
#endif
		
     m_msgList  = m_curMsg       = m_lastMsg = (Msg *)0;
     m_addedMsg = m_curAddedMsg              = (Msg *)0;

     ResetCounters();
}


#ifdef TEST_MsgList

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

ObjectList<Msg>     olMsg;
ObjectList<MsgList> olMsgList;

_dllapi ( unsigned int )
     PrintMsg( MsgID msgID )
{
     long ret;
     ret = Msg::PrintMsg(msgID);
     return (long)ret;
}

int
main(int argc, char **argv)
{
     MsgList ml;
     ml.m_MsgRouteList.AppendMsgRoute(PrintMsg);

     NewMsg     (a, "a");
     NewErrorMsg(b, "b");
     NewFatalMsg(c, "c");

     ml.AddMsg(a);
     ml.AddMsg(b);
     ml.AddMsg(c);

     if (ml.AddedMsgs()              != 3) return 1;
     ml.ClearAddedCounters();
     if (ml.AddedMsgs()              != 0) return 1;
     if (ml.NumMsgs()                != 3) return 1;
     if (ml.NumMsgs(MSG_NORMAL)      != 1) return 1;
     if (ml.NumMsgs(MSG_WARNING)     != 0) return 1;
     if (ml.NumMsgs(MSG_ERROR)       != 1) return 1;
     if (ml.NumMsgs(MSG_FATAL)       != 1) return 1;

     ml.ClearMsgs();

     if (ml.AddedMsgs()              != 0) return 1;
     if (ml.NumMsgs()                != 0) return 1;
     if (ml.NumMsgs(MSG_NORMAL)      != 0) return 1;
     if (ml.NumMsgs(MSG_WARNING)     != 0) return 1;
     if (ml.NumMsgs(MSG_ERROR)       != 0) return 1;
     if (ml.NumMsgs(MSG_FATAL)       != 0) return 1;

     ml.AddMsg(a);
     ml.AddMsg(b);
     ml.AddMsg(c);

     return 0;
}

#endif
