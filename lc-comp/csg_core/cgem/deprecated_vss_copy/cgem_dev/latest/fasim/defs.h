#ifndef _DEFS_H
#define _DEFS_H


#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#pragma warning (disable : 4786)

enum eLogType {GEM_ERROR, GEM_INFO, GEM_MSG, GEM_STATE, GEM_NOTIFY, GEM_EQUIP};

struct LogInfo
{
    unsigned int    nEquip;
    char*           pchMsg;
    eLogType        logType;
};

struct LogInfoStr
{
    unsigned int    nEquip;
    char*           pchMessage;
    eLogType        logType;
};

#define MAX_MSG_LEN             512     //max log message length
#define MAX_PPID                80      //max Process Program name(ID) length
#define MAX_ALARM_NAME          40      //max Alarm Name
#define MAX_PROCESSSTATE_NAME   40      //max Process State Name
#define MAX_VARNAME_NAME        120     //max Variable Name Length
#define MAX_TERMINAL_TEXT       160     //max Terminal text message
#define MAX_RCMD_LEN            256     //max Remote Command name length
#define MAX_THREAD_WAIT_TIME    10000
#endif