//
// Copyright (C) Trillium A Division of LTX 1995
//               ALL RIGHTS RESERVED
//
// Author: John Nixon
// Module: power.hxx
// Created: May 23, 1995
// Description:  Include file for the power control modules.
//

#ifndef POWER_HXX
#define POWER_HXX

#include <tr_typedefs.h>
#include <syslog.h>

typedef enum PassFail { Fail, Pass };

typedef enum SystemType {
    Unknown,
    Delta50,
    Delta55,
    Delta100,
    DeltaST,
    DeltaNT,
    DeltaET,
    DeltaFT
};

typedef enum Margins {
    Nominal = 1 ,
    High    = 2 ,
    Low     = 4 
};

typedef enum DCCrate {
    AnaZero,
    AnaOne,
    BarnZero,
    BarnOne,
    BarnTwo,
    BarnThree,
    PatZero,         //  All Barn Chiller for DNT
    UtilTHOne,
    PatOne,
    UtilTHTwo,
    ContZero,        //  Chiller crate for DNT
    ContOne,
    THOne,
    THTwo,
    THBoth,
    APSBAL,
    APSBBL,
    APSBAU,
    APSBBU,
    MCBDOne,
    MCBDTwo,
    VME,
    Spare,
    DCCrUnknown
};

typedef enum ACCrate {
   Analog,           //  Same for DNT
   Barn,             //  Barn 0 for DNT
   Pattern,          //  Barn 1 for DNT
   Control,          //  Barn 2 for DNT
   TestHead,         //  Same for DNT
   Aux,              //  Alarm for All
   TH1Cooling,       //  Barn and Test Head Cooling for DNT
   TH2Cooling,       //  Barn 3 for DNT
   ACCrUnknown
};

typedef enum OnOffData {
    Off,
    On
};

typedef enum PwrData {
    NTG = 0x00000000,  //  Nothing -- Nada -- etc.
    AN0 = 0x00000001,  //  Analog Crate Zero
    AN1 = 0x00000002,  //  Analog Crate One
    BN0 = 0x00000004,  //  Barn Crate Zero
    BN1 = 0x00000008,  //  Barn Crate One
    BN2 = 0x00000010,  //  Barn Crate Two
    BN3 = 0x00000020,  //  Barn Crate Three
    PT0 = 0x00000040,  //  Pattern Crate Zero
    UT1 = 0x00000080,  //  Utility Test Head One
    PT1 = 0x00000100,  //  Pattern Create One
    UT2 = 0x00000200,  //  Utility Test Head Two
    CT0 = 0x00000400,  //  Control Crate Zero
    CT1 = 0x00000800,  //  Control Crate One
    TH1 = 0x00001000,  //  Test Head One
    TH2 = 0x00002000,  //  Test Head Two
    T1C = 0x00004000,  //  Test Head One Cooling
    T2C = 0x00008000,  //  Test Head Two Cooling
    OS  = 0x00010000,  //  Open Slot
    TMP = 0x00020000,  //  Temperature
    CSW = 0x00040000,  //  Crate Switch
    SSW = 0x00080000,  //  System Switch
    MSK = 0x00100000,  //  Mask 
    VLT = 0x00200000,  //  Voltage
    CUR = 0x00400000,  //  Current
    EMO = 0x00800000,  //  Emergency Off
    VMB = 0x01000000,  //  VME Bus
    SKD = 0x02000000,  //  Socket Debug
    ITD = 0x04000000,  //  Interrupt Debug
    SMD = 0x08000000,  //  Share Memory Debug
    IOD = 0x10000000,  //  IO Debug
    ON  = 0x20000000,  //  On
    OFF = 0x40000000,  //  Off
    EV_INT = 0x80000000   //  Initialize Interrupt for Simulated Interrupt Debugging
};

typedef enum PowerActions {
    Idle   = 0x00000000,  //  Idle -- Waiting -- Done -- etc.
    CycPwr = 0x00000001,  //  Cycling Power
    HanInt = 0x00000002,  //  Handling Interrupt
    HanUsr = 0x00000004,  //  Handling User Request
    Meas   = 0x00000008,  //  Measuring
    MargNm = 0x00000010,  //  Setting Margins to Nominal
    MargHi = 0x00000020,  //  Setting Margins to High
    MargLo = 0x00000040  //  Setting Margins to Low
};

typedef enum DebugActions {
    DmpIntStat  = 0x00000001,
    DmpMskStat  = 0x00000002,
    DmpChMeas   = 0x00000004,
    DmpChStatus = 0x00000008,
    ClrAllInts  = 0x00000010,
    SetNrmMsk   = 0x00000020,
    MaskOS      = 0x00000040,
    MaskTemp    = 0x00000080,
    MaskVolt    = 0x00000100,
    MaskCur     = 0x00000200,
    MaskCrSw    = 0x00000400,
    MaskSysSw   = 0x00000800,
    MaskVME     = 0x00001000,
    MaskEmgOff  = 0x00002000,
    ClrOS       = 0x00004000,
    ClrTemp     = 0x00008000,
    ClrVolt     = 0x00010000,
    ClrCur      = 0x00020000,
    ClrCrSw     = 0x00040000,
    ClrSysSw    = 0x00080000,
    ClrEmOff    = 0x00100000,
    SetChMskOn  = 0x00200000,
    SetChMskOff = 0x00400000,
    FindTempInt = 0x00800000
};

typedef enum DebugWhat {
    ANAZERO     = 0x00000001,
    ANAONE      = 0x00000002,
    BARNZERO    = 0x00000004,
    BARNONE     = 0x00000008,
    BARNTWO     = 0x00000010,
    BARNTHREE   = 0x00000020,
    PATZERO     = 0x00000040,
    UTILTHONE   = 0x00000080,
    PATONE      = 0x00000100,
    UTILTHTWO   = 0x00000200,
    CONTZERO    = 0x00000400,
    CONTONE     = 0x00000800,
    THONE       = 0x00001000,
    THTWO       = 0x00002000,
    THBOTH      = 0x00004000,
    APSBALO     = 0x00008000,
    APSBBLO     = 0x00010000,
    APSBAUP     = 0x00020000,
    APSBBUP     = 0x00040000,
    MCBDONE     = 0x00080000,
    MCBDTWO     = 0x00100000,
    VMEBUS      = 0x00200000,
    SPARE       = 0x00400000,
    ALLCRATES   = 0x00800000,  //  but spare and unknown
    SYSTEM      = 0x01000000
};
    
typedef enum PwrCmd {
    NoMessage               = 0x00000000,
    PowerUp                 = 0x00000001,
    PowerDown               = 0x00000002,
    MEASURE                 = 0x00000004,
    Margin                  = 0x00000008, 
    OverrideConfig          = 0x00000010,
    ClearInterrupt          = 0x00000020,
    MaskInterrupt           = 0x00000040,
    SWDebug                 = 0x00000080,
    HWDebug                 = 0x00000100,
    APIGONE                 = 0x00000200,
    GUIGONE                 = 0x00000400,
    ConnectToTool           = 0x00000800,
    ConnectToAPI            = 0x00001000,
    Reset_enVision          = 0x00002000,
    Update_Config           = 0x00004000,
    Reset_Hardware          = 0x00008000,
    Set_TPAT_Clock_Internal = 0x00010000,
    PrintPowerStatus        = 0x00020000,
    Set_TPAT_Timing         = 0x00040000,
    Done                    = 0x00080000,
    Spare10                 = 0x00100000,
    Spare09                 = 0x00200000,
    Spare08                 = 0x00400000,
    Spare07                 = 0x00800000,
    Spare06                 = 0x01000000,
    Spare05                 = 0x02000000,
    Spare04                 = 0x04000000,
    Spare03                 = 0x08000000,
    Spare02                 = 0x10000000,
    Spare01                 = 0x20000000,
    Spare00                 = 0x40000000,
    QUIT                    = 0x80000000
};

struct DCSubSysSt
{
    char Name[256];
    int32 IntMasks;
    int32 Configured;
    int32 Margin;
    int32 IntStatus;
    int32 SwitchState;
    int32 IntRef;
    int32 DCEnState;
    int32 DigEnState;
    int32 AnaEnState;
    int32 UtilEnState;
};

struct ACSubSysSt
{
    char Name[256];
    int32 Configured;
    int32 ACEnState;
};

struct ChSubSysSt
{
    DCCrate InCrate;
    char Name[256];
    int32 Number;
    int32 Configured;
    int32 IntMask;
    int32 Interrupt;
    float Value;
    float HiLim;
    float LoLim;
};

struct PwrMsgStruct {
    signed int Type;
    int pid;
    char Text[256];
    signed int WhatAct;
    signed int WhatData;
    char PAD[16];
};

#define MsgSize (256)

struct ProcSt
{
    char Name[256];
    int32 Connected;
    int32 PID;
    PwrMsgStruct Msg;
};

struct PwrSubSysSt
{
    char Name[256];
    int32 Value;
};

struct PwrSysSt
{
    PwrSubSysSt PwrBdID;
    PwrSubSysSt SysIntStatus;
    PwrSubSysSt ClockState;
    PwrSubSysSt SysID;
    PwrSubSysSt SysIntMasks;
    int32 EmergencyOff;
    int32 UsrPwrData;
    int32 MarginData;
    int32 Action;
    int32 ActData;
    int32 DbgAct;
    int32 DbgData;
    DCSubSysSt DCCrate[THTwo + 1 + 4];
    ACSubSysSt ACCrate[THTwo + 1 + 4];
    ChSubSysSt Channel[256 + 32];
    ProcSt Gui;
    ProcSt Api;
    ProcSt Dmn;  // rev 0 had Dmn & Gui Reversed.
    char PAD[1024];
};

#define PwrKey  ((key_t)(257161))
#define PwrSegSize sizeof(PwrSysSt)

extern PwrSysSt * ShPwrState;

#define PwrShmRev (1)  //  This will need to change every time the shm definition and/or the shm usage changes.
#define PwrRevShft (16)

#define MsgTypeMask (0x0000FFFF)
#define DmnMsgType ((1) | (PwrShmRev << PwrRevShft))
#define ApiMsgType (2)
#define TlMsgType (4)

#endif
