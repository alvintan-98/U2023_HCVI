/*
 * Copyright (c) 1999-2004 Ed Dean
 * All Rights Reserved
 *
 * This software has been provided as part of an overall software project
 * to StepTech Inc. of Hopkington Mass and LTX of Westwood Mass through a software license.
 *
 * This copyright may not be removed or altered in any way.
 */

#ifndef __MsgRouteList_h__
#define __MsgRouteList_h__

#include "MsgRoute.h"

class ClassUtilsExport MsgRouteList
{
 public:

     // copy;
     MsgRouteList (const MsgRouteList &mrl);

     // create;
     MsgRouteList ();

     ~MsgRouteList();

     // member functions;
     void          DeleteAllRoutes (void);
     void          InsertMsgRoute  (const MsgRoute          &msgRoute);
     void          InsertMsgRoute  (const MsgRouteList      &msgRouteList);
     void          AppendMsgRoute  (const MsgRoute          &msgRoute);
     void          AppendMsgRoute  (const MsgRouteList      &msgRouteList);
     // do all routes until ROUTEMSG_OK is not returned;
     // return value of last MsgRoute function called;
     // returns ROUTEMSG_OK if no routes defined.

     unsigned int RouteMsg        (MsgID msg) const;

     const MsgRouteList &operator= (const MsgRouteList &mrl);
    
     // append list;
     const MsgRouteList &operator+=(const MsgRouteList &mrl);

     // insert list;
     const MsgRouteList &operator-=(const MsgRouteList &mrl);

     static MsgRouteList *GetMasterRouteList    (void);

 private:

     void          InsertMsgRoute  (MsgRoute *mr);
     void          AppendMsgRoute  (MsgRoute *mr);

     void Init(void) 
	  {
	       m_firstMsgRoute = m_lastMsgRoute = (MsgRoute *)0;
	       m_numRoutes = 0;
	  }

     MsgRoute *m_firstMsgRoute;
     MsgRoute *m_lastMsgRoute;

     unsigned int m_numRoutes;
};

#endif
