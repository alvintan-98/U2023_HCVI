/*
 * Copyright (c) 1999-2004 Ed Dean
 * All Rights Reserved
 *
 * This software has been provided as part of an overall software project
 * to StepTech Inc. of Hopkington Mass and LTX of Westwood Mass through a software license.
 *
 * This copyright may not be removed or altered in any way.
 */

#ifndef __Msg_h__
#define __Msg_h__

#include "TestMsg.h"
#include "Dlink.h"
#include <stdarg.h>
#include <string>
#include <time.h>

#ifdef WS6
using std::string;
#else
using namespace std;
#endif


#define NewMsg(a, x)        \
    Msg a;                  \
    a.FileName(__FILE__);   \
    a.Line    (__LINE__);   \
    a.Type    (MSG_NORMAL); \
    a = x

#define NewTraceInMsg(a, x) \
    Msg a;                  \
    a.FileName(__FILE__);   \
    a.Line    (__LINE__);   \
    a.Type    (MSG_TRACEIN); \
    a = x

#define NewTraceOutMsg(a, x) \
    Msg a;                  \
    a.FileName(__FILE__);   \
    a.Line    (__LINE__);   \
    a.Type    (MSG_TRACEOUT); \
    a = x

#define NewDebugMsg(a, x)   \
    Msg a;                  \
    a.FileName(__FILE__);   \
    a.Line    (__LINE__);   \
    a.Type    (MSG_DEBUG);  \
    a = x

#define NewWarningMsg(a, x) \
    Msg a;                  \
    a.FileName(__FILE__);   \
    a.Line    (__LINE__);   \
    a.Type    (MSG_WARNING); \
    a = x

#define NewErrorMsg(a, x)   \
    Msg a;                  \
    a.FileName(__FILE__);   \
    a.Line    (__LINE__);   \
    a.Type    (MSG_ERROR);  \
    a = x

#define NewFatalMsg(a, x)   \
    Msg a;                  \
    a.FileName(__FILE__);   \
    a.Line    (__LINE__);   \
    a.Type    (MSG_FATAL); \
    a = x

class ClassUtilsExport Msg : public Dlink
{
 public:

     // copy;
     Msg(const Msg &msg);

     // create - auto set system and modname;
     Msg(void);

     Msg(const char *objID,
	 const char *helpURL = (const char *)0); 

     Msg(const char *objID,
	 const char *helpURL,
	 const char *funcName);

     // delete;
     ~Msg();

 public:

     // message modify routines;

     void          CreateTime  (time_t      time);
     void          ObjID       (const char *obj);
     void          System      (const char *system);
     void          ModName     (const char *modName);
     void          Function    (const char *functionName);
     void          FileName    (const char *fileName);
     void          Line        (unsigned int line);
     void          Type        (MsgType type);
     void          HelpURL     (const char *helpURL);
     void          SetThreadID (void);

     const Msg &operator= (const MsgType type);
     const Msg &operator= (const char *msg);
     const Msg &operator= (unsigned char v);
     const Msg &operator= (char          v);
     const Msg &operator= (unsigned int  v);
     const Msg &operator= (int           v);
     const Msg &operator= (unsigned long v);
     const Msg &operator= (long          v);
     const Msg &operator= (double        v);

 public:
     // you can assign messages;
     const Msg &operator= (const Msg &msg);

     // you can append message text onto an exsiting message;
     const Msg &operator+=(const char *msg);
     const Msg &operator+=(unsigned char v);
     const Msg &operator+=(char          v);
     const Msg &operator+=(unsigned int  v);
     const Msg &operator+=(int           v);
     const Msg &operator+=(unsigned long v);
     const Msg &operator+=(long          v);
     const Msg &operator+=(double        v);

     // you can preppend message text onto an exsiting message;
     const Msg &operator-=(const char *msg);
     const Msg &operator-=(unsigned char v);
     const Msg &operator-=(char          v);
     const Msg &operator-=(unsigned int  v);
     const Msg &operator-=(int           v);
     const Msg &operator-=(unsigned long v);
     const Msg &operator-=(long          v);
     const Msg &operator-=(double        v);

 public:

     // info access routines;
     time_t        CreateTime   (void) const { return m_createTime;            }
     const char   *ObjID        (void) const { return m_objID.c_str();         }
     const char   *System       (void) const { return m_system.c_str();        }
     const char   *ModName      (void) const { return m_modName.c_str();       }
     const char   *Function     (void) const { return m_functionName.c_str();  }
     const char   *FileName     (void) const { return m_fileName.c_str();      }
     unsigned int Line         (void) const { return m_line;                  }
     MsgType       Type         (void) const { return m_msgType;               }
     const char   *Message      (void) const { return m_msg.c_str();           }
     signed int          Code         (void) const { return m_code;                  }
     const char   *HelpURL      (void) const { return m_helpURL.c_str();       }
     unsigned int GetThreadID  (void) const { return m_threadID;              }

     bool          IsEmpty      (void) const { return m_msg.empty();           }


 private:

     void Init(void);

     unsigned int m_validID;

     time_t        m_createTime;
     string        m_objID;
     string        m_system;
     string        m_modName;
     string        m_functionName;
     string        m_fileName;
     unsigned int m_line;
     MsgType       m_msgType;
     string        m_msg;
     signed int          m_code;
     string        m_helpURL;
     unsigned int m_threadID;
};

#endif
