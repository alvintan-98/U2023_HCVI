/*
** Copyright (C) Trillium A Division of LTX 1995
**               ALL RIGHTS RESERVED
**
** Author: Jeff Danda
** Module: EnumsDgo.h
** Created: Sep 26, 1995
** Description:
**
05/08/96  -jmd-  Added D50 compatibility.
07/29/96  -jmd-  Adapted all classes for D50, added Wtm and Emm pattern types


*/



#ifndef ENUMSDGO_H
#define ENUMSDGO_H


#if D100
enum EOnOff {
    On,
    Off,
    UnknownOnOff
};

struct OnOffStruct {
    EOnOff  onOff;
    char    onOffName[ 13 ];
};

static struct OnOffStruct gOnOffInfo[] = {
    On,           "On",
    Off,          "Off",
    UnknownOnOff, "UnknownOnOff"
};
static int gOnOffInfoSize = { ( sizeof gOnOffInfo ) / sizeof( gOnOffInfo[ 0 ] ) };





enum EEnableDisable {
    Disable = 0x0,  /* bit codes used by FLMY.FLYSM.IF (ignore fails) */
    Enable  = 0x1,
    UnknownEnableDisable
};
struct EnableDisableStruct {
    EEnableDisable  enableDisable;
    char            enableDisableName[ 21 ];
};

static struct EnableDisableStruct gEnableDisableInfo[] = {
    Disable,              "Disable",
    Enable,               "Enable",
    UnknownEnableDisable, "UnknownEnableDisable"
};
static int gEnableDisableInfoSize = { ( sizeof gEnableDisableInfo ) / sizeof( gEnableDisableInfo[ 0 ] ) };


////////////////////////////////////////////////////////
//////////////////////  Shifter  ///////////////////////
////////////////////////////////////////////////////////

enum EShifter {
    Parallel       = 0x0,  /* bit codes for FLMY.FLYSM.LM field */
    Serial         = 0x2,
    UnknownShifter = 0x1   /* default to parallel */ 
};
struct ShifterStruct {
    EShifter   shifter;
    char       shifterName[ 15 ];
};

static struct ShifterStruct gShifterInfo[] = {
    Parallel,       "Parallel",
    Serial,         "Serial",
    UnknownShifter, "UnknownShifter"
};
static int gShifterInfoSize = { ( sizeof gShifterInfo ) / sizeof( gShifterInfo[ 0 ] ) };

////////////////////////////////////////////////////////
////////////////////  FailsMode  ///////////////////////
////////////////////////////////////////////////////////


enum EFailsMode {
    Accumulate = 0x0,  /* bit codes for FLYSM */
    MaskFails  = 0x1,
    UnknownFailsMode
};
struct FailsModeStruct {
    EFailsMode   failsMode;
    char         failsModeName[ 17 ];
};

static struct FailsModeStruct gFailsModeInfo[] = {
    Accumulate,       "Accumulate",
    MaskFails,        "MaskFails",
    UnknownFailsMode, "UnknownFailsMode"
};
static int gFailsModeInfoSize = { ( sizeof gFailsModeInfo ) / sizeof( gFailsModeInfo[ 0 ] ) };


////////////////////////////////////////////////////////
////////////////////  ApsSource  ///////////////////////
////////////////////////////////////////////////////////

enum EApsSource {
    ApgSrc = 0,
    SpgSrc = 1,
    UnknownApsSource
};
struct ApsSourceStruct {
    EApsSource   apsSource;
    char         apsSourceName[ 17 ];
};

static struct ApsSourceStruct gApsSourceInfo[] = {
    ApgSrc,           "ApgSrc",
    SpgSrc,           "SpgSrc",
    UnknownApsSource, "UnknownApsSource"
};
static int gApsSourceInfoSize = { ( sizeof gApsSourceInfo ) / sizeof( gApsSourceInfo[ 0 ] ) };
#endif   /* D100 */

////////////////////////////////////////////////////////
//////////////////  PatternType  ///////////////////////
////////////////////////////////////////////////////////

enum EPatternType {
    Cpm,
    Dpm,
#if D100
    Spg,
    Aps,
    Scrambler,
#endif   /* D100 */
    Wtm,
    Emm,
    UnknownPatternType
};

struct PatternTypeStruct {
    EPatternType   patternType;
    char           patternTypeName[ 19 ];
};

static struct PatternTypeStruct gPatternTypeInfo[] = {
    Cpm,       "Cpm",
    Dpm,       "Dpm",
#if D100
    Spg,       "Spg",
    Aps,       "Apg",
    Scrambler, "Scrambler",
#endif   /* D100 */
    Wtm,       "Wtm",
    Emm,       "Emm",
    UnknownPatternType, "UnknownPatternType"
};
static int gPatternTypeInfoSize = { ( sizeof gPatternTypeInfo ) / sizeof( gPatternTypeInfo[ 0 ] ) };


////////////////////////////////////////////////////////
//////////////////  DiagObjType  ///////////////////////
////////////////////////////////////////////////////////

enum EDiagObjType {
#if D100
    ApsConfig,
#endif   /* D100 */
    Pattern,
#if D100
    ApgXBar,
    ApsXBar,
    FailXBar,
#endif   /* D100 */
    UnknownDiagObjType
};

struct DiagObjTypeStruct {
    EDiagObjType   diagObjType;
    char           diagObjTypeName[ 20 ];
};

static struct DiagObjTypeStruct gDiagObjTypeInfo[] = {
#if D100
    ApsConfig,           "ApsConfig",
#endif   /* D100 */
    Pattern,             "Pattern",
#if D100
    ApgXBar,             "ApgXBar",
    ApsXBar,             "ApsXBar",
    FailXBar,            "FailXBar",
#endif   /* D100 */
    UnknownDiagObjType,  "UnknownDiagObjType"
};

static int gDiagObjTypeInfoSize = { ( sizeof gDiagObjTypeInfo ) / sizeof( gDiagObjTypeInfo[ 0 ] ) };


////////////////////////////////////////////////////////
//////////////////  FLMY Board  ///////////////////////
////////////////////////////////////////////////////////

#if D100
enum EFillData {
    FillZero = 0,
    FillOne  = 1,
    UnKnownFillData
};
struct FillDataStruct {
    EFillData   fillData;
    char        fillDataName[ 16 ];
};

static struct FillDataStruct gFillDataInfo[] = {
    FillZero,         "FillZero",
    FillOne,          "FillOne",
    UnKnownFillData,  "UnKnownFillData",
};

static int gFillDataInfoSize = { ( sizeof gFillDataInfo ) / sizeof( gFillDataInfo[ 0 ] ) };




enum EABSCodes {
    X12_Y4 = 0,
    X11_Y5 = 0x01,
    X10_Y6 = 0x03,
    X9_Y7  = 0x07,
    X8_Y8  = 0x0F,
    X7_Y9  = 0x1F,
    X6_Y10 = 0x3F,
    X5_Y11 = 0x7F,
    X4_Y12 = 0xFF,
    UnKnownABSCode
};
struct ABSCodesStruct {
    EABSCodes   absCodes;
    char        absCodesName[ 15 ];
};

static struct ABSCodesStruct gABSCodesInfo[] = {
    X12_Y4,          "X12_Y4",
    X11_Y5,          "X11_Y5",
    X10_Y6,          "X10_Y6",
    X9_Y7,           "X9_Y7",
    X8_Y8,           "X8_Y8",
    X7_Y9,           "X7_Y9",
    X6_Y10,          "X6_Y10",
    X5_Y11,          "X5_Y11",
    X4_Y12,          "X4_Y12",
    UnKnownABSCode, "UnKnownABSCode"
};

static int gABSCodesInfoSize = { ( sizeof gABSCodesInfo ) / sizeof( gABSCodesInfo[ 0 ] ) };

#endif  /* D100 */


/*
** Local Variables:
** mode: c
** End:
*/
#endif
