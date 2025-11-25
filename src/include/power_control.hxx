//
// Copyright (C) Trillium A Division of LTX 1995
//               ALL RIGHTS RESERVED
//
// Author: John Nixon
// Module: power_control.hxx
// Created: June 21, 1995
// Description:  Include file for the power control modules.
//

#ifndef POWER_CONTROL_HXX
#define POWER_CONTROL_HXX

typedef enum RegType {
    ChIntMask,
    ChInt,
    ChAtten,
    ChHiLim,
    ChLoLim,
    ChMeas,
    CrMargNorm,
    CrMargHigh,
    CrMargLow,
    CrSwState,
    CrSwInt,
    CrTempInt,
    CrTempMask,
    CrOSInt,
    CrOSMask,
    CrIntRef1,
    CrIntRef2,
    CrDCEn,
    CrDigEn,
    CrAnaEn,
    CrUtilEn,
    ACEn,
    SysBdID,      
    SysClk,       
    SysID,        
    SysMeasVal,   
    SysEmOffClear,
    SysEmOffHalt, 
    SysEmOffSend, 
    SysOSInt,     
    SysOSMask,    
    SysTempInt,   
    SysTempMask,  
    SysIInt,      
    SysIMask,     
    SysVInt,      
    SysVMask,     
    SysCrSwInt,   
    SysCrSwMask,  
    SysSwInt,     
    SysSwMask,    
    SysEmOffMask, 
    SysVMEIntMask,
    SysInt,
    SysMask,
    SysEmOff,
    LastReg
};

class PwrReg;

class RegPtr
{
  public:
    RegPtr () { Next = NULL; Previous = NULL; };
    PwrReg * Next;
    PwrReg * Previous;
};

class PwrReg : public RegPtr
{
  public:
    RegType TypeOfReg;
    int32 * RegAddr;
    int32 Instance;
    boolean ReadOnly;
    int32 WriteMask;
    int32 ReadMask;
    int32 LastRead;
    int32 LastWrite;
    int32 DataOn;
    int32 DataOff;
    int32 WPBits;
    float WrDly;
    float RdDly;
    int32 * ShmStatus;
    int32 * OrigShmStatus;
    int32 ShmDataOn;
    int32 ShmDataOff;
    int32 ShmDataMask;
    char * RegName;

    PwrReg(RegType Reg, int32 Inst);
    ~PwrReg() { delete(RegName); };
};

class PwrPtr
{
  public:
    int32 RegCnt;
    PwrReg * First;
    PwrReg * Last;
    void PtrApp(PwrReg * Reg);
    void PtrIns(PwrReg * Reg, PwrReg * Here);
    void PtrDel(PwrReg * Reg);

    PwrPtr() { First = NULL; Last = NULL; RegCnt = 0; };
    ~PwrPtr();
};

class PwrSubSys : public PwrPtr
{
  public:
    char * Name;
    PwrSubSys() { Name = NULL; };
    PwrSubSys(char * Nm);
    PwrSubSys(char * Nm, PwrReg * Reg);
    ~PwrSubSys() { delete(Name); };
    void TurnIt(OnOffData OnOff);
    void UpdateShmData();
    void DumpIt();
};

struct RegisterDescription {
    char BaseName[32];
    int32 BaseRegAddr;
    int32 LeftShift;
    int32 InstMask;
    int32 ReadMask;
    int32 WPBits;
    float WrDly;
    float RdDly;
    int32 DataOn;
    int32 DataOff;
    boolean ReadOnly;
};

extern RegisterDescription RegDesc[];
char * * DCCrateNames;
extern char * Orig_DCCrateNames[];
extern char * DNT_DCCrateNames[];
char * * ACCrateNames;
extern char * Orig_ACCrateNames[];
extern char * DNT_ACCrateNames[];

struct ChannelDescription {
    DCCrate Crate;
    char Name[32];
    float OnHigh;
    float OffHigh;
    float OnLow;
    float OffLow;
    float Atten;
    boolean Marginable;
};

extern char * OnOffName[];
extern char * PFErrNames[];

extern ChannelDescription * ChDesc;
extern ChannelDescription ChDescDNT[];
extern ChannelDescription ChDescD50[];
extern ChannelDescription ChDescD100[];

extern boolean SimulateMode;
extern boolean DNTSys;
extern boolean D50Sys;
extern boolean D100Sys;
extern boolean Interrupt;
extern boolean InterruptDebug;
extern boolean ConfigOverride;
extern boolean PwrIODebug;
extern boolean PwrShmDebug;
extern boolean MessageDebug;
extern const boolean OK;
extern const boolean NotOK;
extern OnOffData SysPwrState;
extern boolean PwrGuiConnected;
extern boolean PwrAPIConnected;
extern boolean OverrideHWLockPwr;

extern const int MinDCCrate;
extern const int MaxDCCrate;
extern const int MinACCrate;
extern const int MaxACCrate;
extern const int MaxCh;

extern float CrateDelay[(int)THTwo + 1][2];

extern boolean MaskSysOSInt;
extern boolean MaskCrateOSInt[(int)THTwo + 1];
extern boolean MaskSysTempInt;
extern boolean MaskCrateTempInt[(int)THTwo + 1];
extern boolean MaskCrSwInt;
extern boolean MaskSysSwInt;
extern boolean MaskEmOff;
extern boolean MaskVMEInt;
extern boolean MaskSysIInt;
extern boolean MaskSysVInt;
extern boolean MaskChInt[256];
extern boolean NormalIntMasks;

extern PwrSubSys * PwrBdID;
extern PwrSubSys * SysType;
extern PwrSubSys * PwrClk;
extern PwrSubSys * PwrMeasVal;
extern PwrSubSys * PwrEmOffClear;
extern PwrSubSys * PwrEmOffHalt;
extern PwrSubSys * PwrEmOffSend;
extern PwrSubSys * PwrOSInt;
extern PwrSubSys * PwrOSMask;
extern PwrSubSys * PwrTempInt;
extern PwrSubSys * PwrTempMask;
extern PwrSubSys * PwrIInt;
extern PwrSubSys * PwrIMask;
extern PwrSubSys * PwrVInt;
extern PwrSubSys * PwrVMask;
extern PwrSubSys * PwrCrSwInt;
extern PwrSubSys * PwrCrSwMask;
extern PwrSubSys * PwrSwInt;
extern PwrSubSys * PwrSwMask;
extern PwrSubSys * PwrEmOffMask;
extern PwrSubSys * PwrVMEIntMask;
extern PwrSubSys * PwrInt;
extern PwrSubSys * PwrMask;
extern PwrSubSys * PwrEmOff;

extern PwrSubSys * CrateSwState;

extern PwrSubSys * ACEnable[(int)TH2Cooling + 1];

extern PwrSubSys * DCEnable[(int)THTwo + 1];
extern PwrSubSys * CrateSwInt[(int)THTwo + 1];
extern PwrSubSys * CrateTempInt[(int)THTwo + 1];
extern PwrSubSys * CrateOSInt[(int)THTwo + 1];
extern PwrSubSys * CrateTempMask[(int)THTwo + 1];
extern PwrSubSys * CrateOSMask[(int)THTwo + 1];
extern PwrSubSys * CrSwSt[(int)THTwo + 1];
extern PwrSubSys * ChLimits[(int)THTwo + 1];

typedef enum MARGIN_ENUM {
    NOMINAL,
    HIGH,
    LOW
};

extern PwrSubSys * CrateMargin[3][(int)THTwo + 1];

extern PwrSubSys * ChMask[(int)THTwo + 1];
extern PwrSubSys * AllChMask;
extern PwrSubSys * AllChInt;
extern PwrSubSys * AllChLimits;
extern PwrSubSys * ConstChMask;
extern PwrSubSys * ConstChInt;
extern PwrSubSys * ConstChLimits;
extern PwrSubSys * AllChMeas;

extern int32 TPAs;

extern boolean HWLockPwr;

#endif
