//
// Copyright (C) Trillium A Division of LTX 1995
//               ALL RIGHTS RESERVED
//
// Author: John Nixon
// Module: power_functs.hxx
// Created: Jun 27, 1995
// Description:
//

#ifndef POWER_FUNCTS_HXX
#define POWER_FUNCTS_HXX

extern void Write(PwrReg * Reg, int32 WrData);
extern void Write(PwrReg * Reg, OnOffData Data);
extern int32 Read(PwrReg * Reg);
extern void UpdateShmStatus(PwrReg * Reg);
extern int32 BitValue(float Value, float Atten);
extern float FloatValue(int32 Bits, float Atten);
extern void PwrDly(float Dly);
extern boolean InitPowerServer();
extern void PowerDownServer();
extern boolean ProperDCCrate(DCCrate Crate);
extern boolean ProperACCrate(ACCrate Crate);
extern boolean DCCrateConfigured(DCCrate Crate);
extern boolean ACCrateConfigured(ACCrate Crate);
extern void UpdateConfig();
extern void SetChMasks();
extern void SetIntMasks();
extern void ClrAllInt();
extern OnOffData PwrState();
extern void PwrSysUp(int32 What);
extern void PwrSysDown(int32 What);
extern void PwrTHCUp(int32 What);
extern void PwrTHCDown(int32 What);
extern void MeasTHC(int32 What);
extern void PwrCrUp(int32 What, int32 WhatMask, ACCrate Crate);
extern void PwrCrDown(int32 What, int32 WhatMask, ACCrate Crate);
extern ACCrate WhichACCrate(DCCrate Crate);
extern ACCrate WhichTHCCrate(DCCrate Crate);
extern void DumpShmData();
extern void InterruptHandler();
extern PassFail Measure(int32 Channel, char * Msg);
extern PassFail Measure(DCCrate Crate);
extern PassFail Measure(DCCrate Crate, int32 What);
extern void SetUpSWDebug(int32 What);
extern void DebugHW(int32 ActHow, int32 OnWhat);

extern void InitTPAs();
extern void MarginIt(int32 WhichCrate, int32 WhatMargin);
extern void LogIt(char * InStr, boolean Err);
extern void LogIt(boolean UsePopup, char * InStr, boolean Err);
extern void LogIt(char * InStr);
extern void LogIt(boolean UsePopup, char * InStr);

#endif
