#ifndef secstypes_h_included
#define secstypes_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       secstypes.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        3/3/2007 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    SECS types definition.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           3/3/2007
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#define MAX_MDLN_STR            6
#define MAX_SOFTREV_STR         6
#define TIME12_STR              12
#define TIME16_STR              16
#define MAX_ALARM_TEXT_STR      40
#define MAX_PPID_STR            80

typedef unsigned char       BYTE;
typedef signed int                LONG;

typedef unsigned int        SECS_MSGID;

typedef unsigned int        SECS_TICKET;
typedef unsigned int        SECS_LENGTH;
typedef unsigned int        SECS_SIZE;
typedef int                 SECS_COUNT;
typedef int                 SECS_ERROR;

typedef unsigned int        SECS_VARID;
typedef unsigned int        SECS_DATAID;

typedef unsigned int        SECS_ALID;
typedef unsigned char       SECS_ALCD;

typedef unsigned int        SECS_CEID;
typedef unsigned int        SECS_RPTID;

typedef unsigned char       SECS_BIT;
typedef char                SECS_CHAR;
typedef unsigned char       SECS_BYTE;
typedef unsigned short      SECS_WORD;
typedef unsigned int        SECS_DWORD;

typedef SECS_BYTE*          SECS_POSITION;

typedef unsigned char       SECS_B;
typedef bool                SECS_BOOL;

#ifdef  WIN32
typedef __int64             SECS_I8;
#else
typedef long long           SECS_I8;
#endif
typedef char                SECS_I1;
typedef short               SECS_I2;
typedef int                 SECS_I4;

typedef double              SECS_F8;
typedef float               SECS_F4;

#ifdef  WIN32
typedef unsigned __int64    SECS_U8;
#else
typedef unsigned long long  SECS_U8;
#endif
typedef unsigned char       SECS_U1;
typedef unsigned short      SECS_U2;
typedef unsigned int        SECS_U4;

//  SEMI Item Format Codes
/**
* Enumeration, which used to indicate the SEMI Item Format Codes.
*/
enum eSEMISecsType{
    SEMI_L          = 000,
    SEMI_B          = 010,
    SEMI_BOOL       = 011,
    SEMI_A          = 020,
    SEMI_J          = 021,
    SEMI_I8         = 030,
    SEMI_I1         = 031,
    SEMI_I2         = 032,
    SEMI_I4         = 034,
    SEMI_F8         = 040,
    SEMI_F4         = 044,
    SEMI_U8         = 050,
    SEMI_U1         = 051,
    SEMI_U2         = 052,
    SEMI_U4         = 054,
    SEMI_UNKNOWN    = 071
};

//  SEMI Group Formats (Types) 
/**
* Enumeration, which used to indicate the SEMI Item Format Codes.
* SEMI E5: The notation "3()" indicates any of the signed integer
*          formats (030, 031, 032, 034). The notation "3()" are called 
*          Group Format or Group Type.
*/
enum eSEMIGroupType {
    SEMI_GL        = 00,
    SEMI_GB        = 01,       // 1()
    SEMI_GA        = 02,       // 2()
    SEMI_GI        = 03,       // 3()
    SEMI_GF        = 04,       // 4()
    SEMI_GU        = 05,       // 5()
};

#endif // #ifndef secstypes_h_included
