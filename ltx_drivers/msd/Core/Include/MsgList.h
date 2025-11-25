/*
 * Copyright (c) 1999-2004 Ed Dean
 * All Rights Reserved
 *
 * This software has been provided as part of an overall software project
 * to StepTech Inc. of Hopkington Mass and LTX of Westwood Mass through a software license.
 *
 * This copyright may not be removed or altered in any way.
 */

#ifndef __Msglist_h__
#define __Msglist_h__

#include "MsgRouteList.h"
#include "CritSec.h"

#define AddMsg(msg) ADDMSG(msg, __FILE__, __LINE__)

class ClassUtilsExport MsgList : public CriticalSection, public Dlink
{
 public:

     // create;
     // If name is NULL or EMPTY the first added message;
     // with a non NULL or EMPTY Object ID will be assigned to the name;
     MsgList(const char *name = (const char *)0);

     // delete;
     ~MsgList();

     //*****************
     //*****************
     // member functions;
     //*****************
     //*****************

     // return the name of the message list;
     // removing messages;

     signed int          ClearMsgs           (void);
     void          ClearAddedMsgs      (void);

     // clearing message counters;

     void          ClearAddedCounters  (void);
     // reading message counters;

     unsigned int NumMsgs             (void)            const;
     unsigned int NumAddedMsgs        (void)            const;
     unsigned int NumAddedMsgs        (MsgTypeList mtl) const;

     // backward compatabity to an older function name;

     unsigned int AddedMsgs           (void)            
	  const { return NumAddedMsgs(); }

     // accessing messages pointers;

     const Msg    *FirstMsg            (void);

     // filtering  messages;
     void          Ignore              (MsgTypeList mtl);

     // adding messages;
     // msg is filtered, routed and then added ;
     // if ROUTEMSG_OK is returned from all routers.;
     // Most C/C++ functions wil use the AddMsg #define;
     // which ill auto set the FileName to __FILE__ ;
     // and the LineNumber to __LINE__;

     const Msg    *ADDMSG              (const Msg &msg,
					const char   *fileName = (const char *)0,
					unsigned int line     = 0);

     // delete a message if it part of the message list;
     // or is being queued for processing;
     // return TRUE (1) is deleted (0) if not part of this message list;

 private:

     const Msg    *ADDMSG              (Msg  *msg);
     void          RemoveMessage       (Msg  *msg);

 public:

     // make all added messages part off the message list;
     // clears added message pointers;
     // resets all add message counters;

     void          ResetCounters       (void);

     MsgRouteList  m_MsgRouteList;


     void    ClearProblem(void);
     void    SetProblem  (void);

 private:

     void Init(void);

     string         m_name;

     MsgTypeList     m_filter;

     bool            m_ignoreMasterRoutes;
     bool            m_inRoute;
     Msg            *m_queued;

     Msg            *m_msgList;
     Msg            *m_curMsg;
     Msg            *m_lastMsg;

     Msg            *m_addedMsg;
     Msg            *m_curAddedMsg;

     // used to set temp error flags so you can quickly decide;
     // a sub function failed;
     bool            m_problem;

     unsigned int   m_numMsgs;
     unsigned int   m_numMsgType  [MSG_MAX_TYPES];

     unsigned int   m_addedMsgs;
     unsigned int   m_addedMsgType[MSG_MAX_TYPES];
};

#endif

