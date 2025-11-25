/*
** Copyright (C) Trillium A Division of LTX 1995
**               ALL RIGHTS RESERVED
**
** Author: Jeff Danda
** Module: InsInfo.h
** Created: Oct 03, 1995
** Description:
**
** History:
**  2/6/96    -jmd-  Removed NOPs in Dpm, Aps, and Spg control instructions
**  02/26/96  -jmd-  Missing "XB" aps pattern instruction ( changed "XBB" to "XB" )
**  05/08/96  -jmd-  Added D50 compatibility.
**  05/10/96  -jmd-  Inverting APS foreground/background bits
**  08/28/96  -jmd-  Changing SHFTAPG to SHA

    07/29/96  -jmd-  Adapted all classes for D50

*/

#ifndef INSINFO_H
#define INSINFO_H



struct PatternInsStruct {
    char   symbol[16];
    int32  code;
    int32  mask;
};

static struct PatternInsStruct gDpmPatternInsInfo[] = {
    "NOP", 0x0, 0x0,
    "RPT", 0x0, 0x0,
#if D100
    "SHD", 0x80, 0x80
#endif  /* D100 */

    "SHD", 0x8000, 0x8000
};
static int gDpmPatternInsInfoSize = { ( sizeof gDpmPatternInsInfo ) / sizeof( gDpmPatternInsInfo[ 0 ] ) };

#if D100
struct ApsPatternInsStruct {
    char symbol[16];
    int32      code;
    int32      mask;
    reg_names  writeRegister;
};


static struct ApsPatternInsStruct gApsPatternInsInfo[] = {
    "NOP", 0x0, 0x0, APINS1,
    "HOLDXF", 0x0, 0x3, APINS1,
    "INCXF",  0x2, 0x3, APINS1,
    "DECXF",  0x3, 0x3, APINS1,
    "CLRXF",  0x1, 0x3, APINS1,
    "HOLDYF",  0x0, 0xC0, APINS1,
    "INCYF",  0x80, 0xC0, APINS1,
    "DECYF",  0xC0, 0xC0, APINS1,
    "CLRYF",  0x40, 0xC0, APINS1,
    "INCXYF",  0x1000, 0x1000, APINS1,
    "DECXYF",  0x2000, 0x2000, APINS1,
    "HOLDXB",  0x0, 0x30, APINS1,
    "INCXB",  0x20, 0x30, APINS1,
    "DECXB",  0x30, 0x30, APINS1,
    "CLRXB",  0x10, 0x30, APINS1,
    "HOLDYB",  0x0, 0xC00, APINS1,
    "INCYB",  0x800, 0xC00, APINS1,
    "DECYB",  0xC00, 0xC00, APINS1,
    "CLRYB",  0x400, 0xC00, APINS1,
    "INCXYB",  0x4000, 0x4000, APINS1,
    "DECXYB",  0x8000, 0x8000, APINS1,
    "HOLDDF",  0x0, 0x30000, APINS1,
    "CLRDF",  0x10000, 0x30000, APINS1,
    "INCDF",  0x20000, 0x30000, APINS1,
    "DECDF",  0x30000, 0x30000, APINS1,
    "HOLDDB",  0x0, 0x300000, APINS1,
    "CLRDB",  0x100000, 0x300000, APINS1,
    "SETDB",  0x300000, 0x300000, APINS1,
    "LSH0_DB",  0x400000,  0x1C00000, APINS1,
    "LSH1_DB",  0x1400000, 0x1C00000, APINS1,
    "RSH0_DB",  0x800000,  0x1C00000, APINS1,
    "RSH1_DB",  0x1800000, 0x1C00000, APINS1,
    "XF",       0x0, 0xC, APINS1,
    "XB",      0x8, 0xC, APINS1,
    "XFC",      0x4, 0xC, APINS1,
    "XBC",      0xC, 0xC, APINS1,
    "YF",       0x000, 0x300, APINS1,
    "YB",       0x200, 0x300, APINS1,
    "YFC",      0x100, 0x300, APINS1,
    "YBC",      0x300, 0x300, APINS1,
    "DF",       0x00000, 0x80000, APINS1,
    "DB",      0x80000, 0x80000, APINS1,
    /*    "DFC",     0xC0000, 0xC0000, APINS1, */
        "DBC",    0x200000, 0x300000, APINS1,
        "DNOT",  0x40000, 0x40000, APINS1,
    "C1",  0x10000000, 0x10000000, APINS1,
    "C2",  0x20000000, 0x20000000, APINS1,
    "C3",  0x40000000, 0x40000000, APINS1,
    "C4",  0x80000000, 0x80000000, APINS1,
    "LOOP1",  0x10000, 0x10000, APINS2,
    "LOOP2",  0x20000, 0x20000, APINS2,
    "LOOP3",  0x40000, 0x40000, APINS2,
    "LOOP4",  0x80000, 0x80000, APINS2,
    "JMP",  0x8000000, 0x8000000, APINS1
};
static int gApsPatternInsInfoSize = { ( sizeof gApsPatternInsInfo ) / sizeof( gApsPatternInsInfo[ 0 ] ) };


static struct PatternInsStruct gSpgPatternInsInfo[] = {
    "NOP", 0x0, 0x0,
    "RPT", 0x0, 0x3,
    "SHD", 0x0, 0x3
};
static int gSpgPatternInsInfoSize = { ( sizeof gSpgPatternInsInfo ) / sizeof( gSpgPatternInsInfo[ 0 ] ) };
#endif  /* D100 */



///////////////////  Control Instructions  ////////////////////

struct ControlInsStruct {
    char       symbol[16];
    int32      code;
    int32      mask;
};

static struct ControlInsStruct gCpmControlInsInfo[] = {
    "NOP",  0x00000000, 0xFFFFFFFF,
    "COND",  0x00000001, 0xFFFFFFFF,
    "JSR",  0x00800006, 0xFFFFFFFF,
    "CJSR",  0x00000006, 0xFFFFFFFF,
    "JMP",  0x00800004, 0xFFFFFFFF,
    "CJMP",  0x00000004, 0xFFFFFFFF,
    "RET",  0x00C00000, 0xFFFFFFFF,
    "CRET",  0x00400000, 0xFFFFFFFF,
    "JSRI",  0x00C00006, 0xFFFFFFFF,
    "CJSRI",  0x00400006, 0xFFFFFFFF,
    "RPT",  0x00000020, 0xFFFFFFFF,
    "RPTP",  0x00000040, 0xFFFFFFFF,
    "XLABEL",  0x00000080, 0xFFFFFFFF,
    "TSM",  0x00000800, 0xFFFFFFFF,
    "WCM",  0x00001000, 0xFFFFFFFF,
    "FLAG",  0x00002000, 0xFFFFFFFF,
    "MODE",  0x00004000, 0xFFFFFFFF,
    "LC1",  0x00018000, 0xFFFFFFFF,
    "LC2",  0x00028000, 0xFFFFFFFF,
    "LC3",  0x00048000, 0xFFFFFFFF,
    "LC4",  0x00088000, 0xFFFFFFFF,
    "DC1",  0x00010000, 0xFFFFFFFF,
    "DC2",  0x00020000, 0xFFFFFFFF,
    "DC3",  0x00040000, 0xFFFFFFFF,
    "DC4",  0x00080000, 0xFFFFFFFF
};
static int gCpmControlInsInfoSize = { ( sizeof gCpmControlInsInfo ) / sizeof( gCpmControlInsInfo[ 0 ] ) };


static struct ControlInsStruct gCpmCondModeFlagDataInfo[] = {
    "NOP", 0x0, 0x00000000,
    "TRUE", 0x0, 0xFFFFFFF0,
    "EXTCD", 0x1, 0xFFFFFFF0,
    "FAIL", 0x2, 0xFFFFFFF0,
    "PASS", 0x3, 0xFFFFFFF0,
    "NZC1", 0x4, 0xFFFFFFF0,
    "NZC2", 0x5, 0xFFFFFFF0,
    "NZC3", 0x6, 0xFFFFFFF0,
    ".CONT", 0x8, 0xFFFFFFF0,
    "SPARE", 0x9, 0xFFFFFFF0,
    "SEQF", 0xA, 0xFFFFFFF0,
    "APGF", 0xB, 0xFFFFFFF0,
    "F1", 0xC, 0xFFFFFFF0,
    "F2", 0xD, 0xFFFFFFF0,
    "F3", 0xD, 0xFFFFFFF0,
    "APGF", 0xC000, 0x00000000,
    "SEQF", 0x3000, 0x00000000,
    "CONT", 0x300, 0x00000000,
    "NSTRST", 0xC0, 0x00000000,
    "FLAG3", 0x30, 0x00000000,
    "FLAG2", 0xC, 0x00000000,
    "FLAG1", 0x3, 0x00000000,
    "STOP", 0x8000, 0x00000000,
    "STOPONFAIL", 0x4000, 0x00000000,
    "WAKEAPG", 0x2000, 0x00000000,
    "WAKELSSD", 0x1000, 0x00000000,
    "TRKON", 0xC00, 0x00000000,
    "IFAIL", 0x300, 0x00000000,
    "SWC", 0xC0, 0x00000000,
    "TCI", 0x30, 0x00000000,
    "SLEEP", 0xC, 0x00000000,
    "WXS", 0x3, 0x00000000
};
static int gCpmCondModeFlagDataInfoSize = { ( sizeof gCpmControlInsInfo ) / sizeof( gCpmCondModeFlagDataInfo[ 0 ] ) };

#if D100
static struct ControlInsStruct gDpmControlInsInfo[] = {
    /*    "NOP", 0x00000000, 0x00FFFFFFF,*/
    "LDA", 0x10000000, 0x00FFFFFFF,
    "SDP",  0x20000000, 0x00FFFFFFF,
    "SHD",  0x40000000, 0x00FFFFFFF
};
static int gDpmControlInsInfoSize = { ( sizeof gDpmControlInsInfo ) / sizeof( gDpmControlInsInfo[ 0 ] ) };
#endif  /* D100 */

static struct ControlInsStruct gDpmControlInsInfo[] = {
    /*    "NOP", 0x00000000, 0x00FFFFFFF,*/
    "LDA", 0x00000004, 0x00FFFFFFF,
    "SDP",  0x20000001, 0x00FFFFFFF,
    "SHD",  0x00000000, 0x00FFFFFFF   /* ??? */
};
static int gDpmControlInsInfoSize = { ( sizeof gDpmControlInsInfo ) / sizeof( gDpmControlInsInfo[ 0 ] ) };



#if D100
static struct ControlInsStruct gApsControlInsInfo[] = {
    /*    "NOP", 0x0, 0x0,*/
    "LAA",  0x800, 0x800,
    "SAP",  0x1000, 0x1000,
    "SHA",  0x2000, 0x2000,
    "SHFTFLM",  0x4000, 0x4000,
    "LOGFLM",  0x8000, 0x8000
};
static int gApsControlInsInfoSize = { ( sizeof gApsControlInsInfo ) / sizeof( gApsControlInsInfo[ 0 ] ) };


static struct ControlInsStruct gSpgControlInsInfo[] = {
    /*    "NOP", 0x00000000, 0x00000000,*/
    "LDS",  0x10000000, 0x10000000,
    "SSP",  0x20000000, 0x20000000,
    "SHS",  0x40000000, 0x40000000
};
static int gSpgControlInsInfoSize = { ( sizeof gSpgControlInsInfo ) / sizeof( gSpgControlInsInfo[ 0 ] ) };
#endif  /* D100 */

/*
** Local Variables:
** mode: c
** End:
*/
#endif
