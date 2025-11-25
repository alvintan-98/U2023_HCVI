/*
 * Copyright (c) 1999-2004 Ed Dean
 * All Rights Reserved
 *
 * This software has been provided as part of an overall software project
 * to StepTech Inc. of Hopkington Mass and LTX of Westwood Mass through a software license.
 *
 * This copyright may not be removed or altered in any way.
 */

#ifndef __MsgRoute_h__
#define __MsgRoute_h__

#include "Msg.h"

class ClassUtilsExport MsgRoute : public Dlink
{
 public:

     // copy;
     MsgRoute(const MsgRoute &msgRoute);

     // create;
     MsgRoute(unsigned int (_stdcall *func)(MsgID msg) 
	      = (unsigned int (_stdcall *)(MsgID ))0);

     ~MsgRoute();

     unsigned int RouteMsg(MsgID msg) const;

     const MsgRoute &operator=(const MsgRoute &msgRoute);

 private:

     void Init(void)
	  {
	       m_func = (unsigned int (_stdcall *)(MsgID))0;
	  }

     unsigned int (_stdcall *m_func)(MsgID msg);
};

#endif  //__MsgRoute_h__

