/*
 * Copyright (c) 1999-2004 Ed Dean
 * All Rights Reserved
 *
 * This software has been provided as part of an overall software project
 * to StepTech Inc. of Hopkington Mass and LTX of Westwood Mass through a software license.
 *
 * This copyright may not be removed or altered in any way.
 */

#include "Msg.h"

#if defined(WIN32)
#include <stdarg.h>
#else
#include <unistd.h>
#endif
#include <iostream>
#include <fstream>

#include <string>
#include <cstring>

#ifndef WIN32
#define stricmp strcasecmp
#define _vsnprintf vsnprintf
#endif

#include "FuncApiImpl.h"

extern ObjectList<Msg> olMsg;

Msg::Msg(const Msg &msg) : Dlink()
{
     Init();

     *this = msg;
}

Msg::Msg(void)
{
     Init();
}

Msg::Msg(const char   *objID,
	 const char   *helpURL)
{
     Init();

     ObjID   (objID);
     HelpURL (helpURL);
}

Msg::Msg(const char *objID,
	 const char *helpURL,
	 const char *funcName)
{
     Init();

     ObjID   (objID);
     HelpURL (helpURL);
     Function(funcName);
}

Msg::~Msg()
{
}

void          
Msg::CreateTime  (time_t newTime)
{
     if (newTime == 0)
     {
	  m_createTime = time(0);
     }
     else
     {
	  m_createTime = newTime;
     }
}

void          
Msg::ObjID   (const char *objID)
{
     if (objID) m_objID = objID;
}

void          
Msg::System  (const char *system)
{
     if (system && *system)
     {
	  m_system = system;
     }
     else
     {
	  char buf[256];
	  unsigned int n = sizeof(buf);
	  memset(buf, 0, sizeof(buf));
#ifdef WIN32
	  GetComputerName(buf, &n);
#else
	  gethostname(buf, n);
#endif
	  m_system = buf;
     }
}

void          
Msg::ModName (const char *modName)
{
     if (modName && *modName)
     {
	  m_modName = modName;
     }
     else
     {
#ifdef WIN32
	  char fileName[256];
	  memset(fileName, 0, sizeof(fileName));
	  GetModuleFileName((HMODULE)0, fileName, sizeof(fileName));
	  m_modName = fileName;
#endif
     }
}

void          
Msg::Function(const char *functionName)
{
     if (functionName) m_functionName = functionName;
}

void          
Msg::FileName(const char *fileName)
{
     if (fileName) m_fileName = fileName;
}

void          
Msg::Line    (unsigned int line)
{
     m_line = line;
}

void          
Msg::Type    (MsgType msgType)
{
     m_msgType = msgType;
     m_msg     = "";
}


void
Msg::HelpURL(const char *helpURL)
{
     if (helpURL) m_helpURL = helpURL;
}

void
Msg::SetThreadID(void)
{
     m_threadID = 
#ifdef WIN32
	  GetCurrentThreadId();
#else
     pthread_self();
#endif
}

const Msg &
Msg::operator= (const MsgType msgType)
{
     m_msgType = msgType;
     m_msg     = "";
     return *this;
}

const Msg &
Msg::operator= (const char *msg)
{
     m_msg = msg;
     if (m_msgType == MSG_TRACEIN)
     {
	  *this -= m_functionName.c_str();
	  *this -= "-> ";
     }
     else if (m_msgType == MSG_TRACEOUT)
     {
	  *this -= m_functionName.c_str();
	  *this -= "<- ";
     }
     return *this;
}

const Msg &
Msg::operator= (unsigned char v)
{
     unsigned char buf[2];
     buf[0] = v; buf[1] = '\0';

     return *this = (char *)buf;
}

const Msg &
Msg::operator= (char          v)
{
     char buf[2];
     buf[0] = v; buf[1] = '\0';

     return *this = buf;
}

const Msg &
Msg::operator= (unsigned int  v)
{
     char buf[20];
     sprintf(buf, "%ud", (unsigned int)v);

     return *this = buf;
}

const Msg &
Msg::operator= (int           v)
{
     char buf[20];
     sprintf(buf, "%d", (int)v);

     return *this = buf;
}

const Msg &
Msg::operator= (unsigned long v)
{
     char buf[20];
     sprintf(buf, "%lu", (unsigned long)v);

     return *this = buf;
}

const Msg &
Msg::operator= (long          v)
{
     char buf[20];
     sprintf(buf, "%ld", (long)v);

     return *this = buf;
}

const Msg &
Msg::operator= (double        v)
{
     char buf[20];
     sprintf(buf, "%f", (double)v);

     return *this = buf;
}

const Msg &
Msg::operator= (const Msg &msg)
{
     m_createTime   = msg.m_createTime;
     m_objID        = msg.m_objID;
     m_system       = msg.m_system;
     m_modName      = msg.m_modName;
     m_functionName = msg.m_functionName;
     m_fileName     = msg.m_fileName;
     m_line         = msg.m_line;
     m_msgType      = msg.m_msgType;
     m_msg          = msg.m_msg;
     m_code         = msg.m_code;
     m_helpURL      = msg.m_helpURL;
     m_threadID     = msg.m_threadID;

     return *this;
}

const Msg &
Msg::operator+=(const char *msg)
{
     m_msg += msg;
     return *this;
}

const Msg &
Msg::operator+=(unsigned char v)
{
     unsigned char buf[10];

     if (isprint(v))
     {
	  buf[0] = v; buf[1] = '\0';
     }
     else
     {
	  _snprintf((char *)buf, 9, "0x%02x", (unsigned int)v);
     }

     return *this += (char *)buf;
}

const Msg &
Msg::operator+=(char          v)
{
     char buf[10];
     if (isprint(v))
     {
	  buf[0] = v; buf[1] = '\0';
     }
     else
     {
	  _snprintf(buf, 9, "0x%02x", (unsigned int)v);
     }

     return *this += buf;
}

const Msg &
Msg::operator+=(unsigned int  v)
{
     char buf[20];
     sprintf(buf, "%ud", (unsigned int)v);

     return *this += buf;
}

const Msg &
Msg::operator+=(int           v)
{
     char buf[20];
     sprintf(buf, "%d", (int)v);

     return *this += buf;
}

const Msg &
Msg::operator+=(unsigned long v)
{
     char buf[20];
     sprintf(buf, "%lu", (unsigned long)v);

     return *this += buf;
}

const Msg &
Msg::operator+=(long          v)
{
     char buf[20];
     sprintf(buf, "%ld", (long)v);

     return *this += buf;
}

const Msg &
Msg::operator+=(double        v)
{
     char buf[20];
     sprintf(buf, "%f", (double)v);

     return *this += buf;
}

const Msg &
Msg::operator-=(const char *msg)
{
     string tmp;

     tmp    = m_msg;
     m_msg  = msg;
     m_msg += tmp;

     return *this;
}

const Msg &
Msg::operator-=(unsigned char v)
{
     char buf[10];

     if (isprint(v))
     {
	  buf[0] = v; buf[1] = '\0';
     }
     else
     {
	  _snprintf(buf, 9, "0x%02x", (unsigned int)v);
     }

     return *this -= (char *)buf;
}

const Msg &
Msg::operator-=(char          v)
{
     unsigned char buf[10];

     if (isprint(v))
     {
	  buf[0] = v; buf[1] = '\0';
     }
     else
     {
	  _snprintf((char *)buf, 9, "0x%02x", (unsigned int)v);
     }

     return *this -= (char *)buf;
}

const Msg &
Msg::operator-=(unsigned int  v)
{
     char buf[20];
     sprintf(buf, "%ud", (unsigned int)v);

     return *this -= buf;
}

const Msg &
Msg::operator-=(int           v)
{
     char buf[20];
     sprintf(buf, "%d", (int)v);

     return *this -= buf;
}

const Msg &
Msg::operator-=(unsigned long v)
{
     char buf[20];
     sprintf(buf, "%lu", (unsigned long)v);

     return *this -= buf;
}

const Msg &
Msg::operator-=(long          v)
{
     char buf[20];
     sprintf(buf, "%ld", (long)v);

     return *this -= buf;
}

const Msg &
Msg::operator-=(double        v)
{
     char buf[20];
     sprintf(buf, "%f", (double)v);

     return *this -= buf;
}

void 
Msg::Init(void)
{
     m_validID    = 0x4671;

     m_msgType    = MSG_NORMAL;
     m_line       = 0;
     m_code       = 0;

     System    ((const char *) 0);
     ModName   ((const char *) 0);
     CreateTime((unsigned int)0);
     SetThreadID();
}

#ifdef TEST_Msg

ObjectList<Msg> olMsg;

Msg msg("TEST_MSG");

int
main(int argc, char **argv)
{
     msg.Function(argv[0]);
     msg.FileName(__FILE__);
     msg.Line    (__LINE__);
     msg.Type    (MSG_TRACEIN);
     msg.Message ("- Called with %ld args", 
		  (signed int) argc);

     Msg::PrintMsg((MsgID)&msg);

     string t = msg.Message();

     msg += "\nthis is a test";

     if (t == msg.Message()) return 1;
     t += "\nthis is a test";

     if (t != msg.Message()) return 1;

     NewMsg(a1, "a1");
     NewMsg(a2, "a2");

     if (a1.Line() +1 != a2.Line()) return 1;

     Msg b;

     return 0;
}

#endif
