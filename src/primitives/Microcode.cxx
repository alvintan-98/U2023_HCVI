/*
 *        Module:  Microcode.cxx
 *        Author:  Ed McLaughlin
 *        Purpose:
 *
 *        This module contains functions (not methods) that deal with 
 *        the decoding of Micromaster CPM and DPM micro instructions.
 *
 *        char* string = CPM_micro_decode(int32 igins,int16 igdata);
 *        char* string = DPM_micro_decode(int8  dpaim);
 *
 *        Note: the function prototypes are defined in Pattern.hxx
 *
 *        The syntax generated was defined in:
 *
 *            Trillium Tester Language Reference Manual
 *            Part Number: 999-7523
 *            Version: 02-01
 */

#include <string.h>
#include "primitives.h"

#define MAX_TYPE1       24
#define MAX_TYPE2       7
#define MAX_TYPE1_MODES 8
#define MAX_TYPE1_FLAGS 7
#define STOP_MODES      6
#define WRITE_PROTECT   0xeaaa
#define SWC_WP          0x80
#define SWC_DPM         0xc0
#define SHD_BIT         0x80

/*  Table of CPM Type 1 micro-instructions data fields  */

typedef enum {
    T1_NONE, T1_IDENT, T1_LABEL, T1_VALUE, T1_FLAG, T1_MODE
}         t1_data;

/*  Table for decodeing CPM Type 1 micro-instructions  */

static struct {
    char      name[5];
    int32     code;
    int32     mask;
    t1_data   type;
}   type1[MAX_TYPE1] =
{
    { "NOP ", 0x000000, 0x417fff, T1_NONE  },
    { "COND", 0x000001, 0x017fff, T1_IDENT },
    { "JSR ", 0x800002, 0xC17fff, T1_LABEL },
    { "CJSR", 0x000004, 0xC17fff, T1_LABEL },
    { "JMP ", 0x800004, 0xC17fff, T1_LABEL },
    { "CJMP", 0x000004, 0xC17fff, T1_LABEL },
    { "INTL", 0x000008, 0x417fff, T1_LABEL },
    { "MJSR", 0x000010, 0x417fff, T1_LABEL },
    { "RPT ", 0x000020, 0x417fff, T1_VALUE },
    { "LDAU", 0x000080, 0x017fff, T1_VALUE },
    { "LDAL", 0x000100, 0x017fff, T1_VALUE },
    { "LLA ", 0x000200, 0x017fff, T1_VALUE },
    { "SHD ", 0x000400, 0x017fff, T1_VALUE },
    { "TSW ", 0x000800, 0x017fff, T1_VALUE },
    { "WCM ", 0x001000, 0x017fff, T1_VALUE },
    { "FLAG", 0x002000, 0x017fff, T1_FLAG  },
    { "MODE", 0x004000, 0x017fff, T1_MODE  },
    { "LC1 ", 0x010000, 0x417fff, T1_VALUE },
    { "LC2 ", 0x030000, 0x417fff, T1_VALUE },
    { "LC3 ", 0x050000, 0x417fff, T1_VALUE },
    { "LC4 ", 0x070000, 0x417fff, T1_VALUE },
    { "RET ", 0xC00000, 0x478fff, T1_NONE  },
    { "CRE ", 0x400000, 0x478fff, T1_NONE  },
};

/*  Table for decodeing CPM Type 1 conditions (COND)  */

static char type1_cond[16][6] =
{
    "TRUE", "PLLF", "res.", "FALSE", "NZC1", "NZC2", "NZC3", "NZC4",
    "CONT", "INTF", "SEQF", "APGF", "F1", "F2", "F3", "res."
};

/*  Table for decodeing CPM Type 1 flags (FLAG)  */

static struct {
    char      name[5];
    int       code;
}   type1_flag[MAX_TYPE1_FLAGS] =
{
    { "F1",   0x0001 },
    { "F2",   0x0004 },
    { "F3",   0x0010 },
    { "INTF", 0x0041 },
    { "CONT", 0x0101 },
    { "SEQF", 0x1001 },
    { "APGF", 0x4001 },
};

/*  Table for decodeing CPM Type 1 modes (MODE)  */

static struct {
    char      name[10];
    int       mask;
    int       code;
}   type1_mode[MAX_TYPE1_MODES] =
{
    { "WXS",       0x0003, 0x0001 },
    { "INTE",      0x000C, 0x0004 },
    { "ITC",       0x0030, 0x0010 },
    { "SWC",       0x00C0, 0x0040 },
    { "IFAIL",     0x0300, 0x0100 },
    { "STOP_PASS", 0x2000, 0x2000 },
    { "STOP_FAIL", 0x4000, 0x4000 },
    { "STOP",      0x8000, 0x8000 },
};

/*  Table for decodeing CPM Type 2 micro-instructions  */

static struct {
    char      name[5];
    int32     code;
    int32     mask;
    t1_data   type;
}   type2[MAX_TYPE2] =
{
    { "DC1",  0x008000, 0x078000 },
    { "DC2",  0x028000, 0x078000 },
    { "DC3",  0x048000, 0x078000 },
    { "DC4",  0x068000, 0x078000 },
    { "SDPE", 0x080000, 0x180000 },
    { "SDP",  0x100000, 0x180000 },
    { "SAP",  0x200000, 0x200000 },
};

static const char *temp_msg = "0";
static char line[100];         /* character string returned  */

