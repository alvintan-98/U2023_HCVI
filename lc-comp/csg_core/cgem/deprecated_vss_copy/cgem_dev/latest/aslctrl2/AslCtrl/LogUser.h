#if !defined(LOGUSER_H_INCLUDED)
#define LOGUSER_H_INCLUDED
#pragma once
/////////////////////////////////////////////////////////////////////////////
// LogUser.h

#define LOGFLAG_INFO    0x00000001
#define LOGFLAG_WARNING 0x00000002
#define LOGFLAG_ERROR   0x00000004
#define LOGFLAG_DEBUG   0x00000008
#define LOGFLAG_ALL     0x0000000F

/////////////////////////////////////////////////////////////////////////////

#define LOGUSER_OK                    0
#define LOGUSER_ERROR_INTERNAL        1
#define LOGUSER_ERROR_CREATEEVENT     2
#define LOGUSER_ERROR_OPENMUTEX       3
#define LOGUSER_ERROR_OPENFILEMAPPING 4
#define LOGUSER_ERROR_MAPVIEWOFFILE   5
#define LOGUSER_ERROR_CREATETHREAD    6
#define LOGUSER_ERROR_OVERFLOW        7

/////////////////////////////////////////////////////////////////////////////

typedef int (* LPLOGUSERCONFIG)(UINT);
typedef int (* LPLOGUSERSTRING)(DWORD, LPCSTR);

/////////////////////////////////////////////////////////////////////////////
#endif // !defined(LOGUSER_H_INCLUDED)
