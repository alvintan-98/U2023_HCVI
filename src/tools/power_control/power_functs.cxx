//
// Copyright (C) Trillium A Division of LTX 1995
//               ALL RIGHTS RESERVED
//
// Author: John Nixon
// Module: power_functs.cxx
// Created: Jun 27, 1995
// Description:
//

#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <power.hxx>
#include <power_control.hxx>
#include <power_functs.hxx>
#include <c_varieties.h>

#ifndef LINUX
EXTERN_FUNCTION( unsigned sleep, (unsigned));
#endif

static char InterLockMsg[] = "***** Power Interlock is engaged:  Use Crate or System Switch to turn on power! *****";
static char SwOffMsg[] = "*** %s's switch is in the OFF position cannot power up this crate! ***";

const int MinDCCrate = (int)AnaZero;
const int MaxDCCrate = ((int)(THTwo) + 1);
const int MinACCrate = (int)Analog;
const int MaxACCrate = ((int)(TH2Cooling) + 1);
const int MaxCh      = 256;

boolean NormalIntMasks;
boolean MaskSysOSInt;
boolean MaskCrateOSInt[MaxDCCrate];
boolean MaskSysTempInt;
boolean MaskCrateTempInt[MaxDCCrate];
boolean MaskCrSwInt;
boolean MaskSysSwInt;
boolean MaskEmOff;
boolean MaskVMEInt;
boolean MaskSysIInt;
boolean MaskSysVInt;

PwrSubSys * PwrBdID	  = NULL;
PwrSubSys * SysType	  = NULL;
PwrSubSys * PwrClk	  = NULL;
PwrSubSys * PwrMeasVal	  = NULL;
PwrSubSys * PwrEmOffClear = NULL;
PwrSubSys * PwrEmOffHalt  = NULL;
PwrSubSys * PwrEmOffSend  = NULL;
PwrSubSys * PwrOSInt	  = NULL;
PwrSubSys * PwrOSMask	  = NULL;
PwrSubSys * PwrTempInt	  = NULL;
PwrSubSys * PwrTempMask	  = NULL;
PwrSubSys * PwrIInt	  = NULL;
PwrSubSys * PwrIMask	  = NULL;
PwrSubSys * PwrVInt	  = NULL;
PwrSubSys * PwrVMask	  = NULL;
PwrSubSys * PwrCrSwInt	  = NULL;
PwrSubSys * PwrCrSwMask	  = NULL;
PwrSubSys * PwrSwInt	  = NULL;
PwrSubSys * PwrSwMask	  = NULL;
PwrSubSys * PwrEmOffMask  = NULL;
PwrSubSys * PwrVMEIntMask = NULL;
PwrSubSys * PwrInt	  = NULL;
PwrSubSys * PwrMask	  = NULL;
PwrSubSys * PwrEmOff	  = NULL;
PwrSubSys * PwrLightHorn  = NULL;

PwrSubSys * CrateSwState  = NULL;

PwrSubSys * ACEnable[MaxACCrate];

PwrSubSys * DCEnable[MaxDCCrate];
PwrSubSys * CrateSwInt[MaxDCCrate];
PwrSubSys * CrateTempInt[MaxDCCrate];
PwrSubSys * CrateOSInt[MaxDCCrate];
PwrSubSys * CrateTempMask[MaxDCCrate];
PwrSubSys * CrateOSMask[MaxDCCrate];
PwrSubSys * CrSwSt[MaxDCCrate];
PwrSubSys * ChLimits[MaxDCCrate];
PwrSubSys * CrateMargin[3][MaxDCCrate];

PwrSubSys * ChMask[MaxDCCrate];
PwrSubSys * AllChMask     = NULL;
PwrSubSys * AllChInt      = NULL;
PwrSubSys * AllChLimits   = NULL;
PwrSubSys * ConstChMask   = NULL;
PwrSubSys * ConstChInt    = NULL;
PwrSubSys * ConstChLimits = NULL;
PwrSubSys * AllChMeas     = NULL;

int32 TPAs;
boolean APSBInstalled[4];

boolean HWLockPwr;  // Power Interlock for safety reasons.
boolean PwrSeqError = FALSE;
extern int32 PwrAPIPid;
extern void WaitForAPI();
void ConfigAPSBs(DCCrate Cr);
static boolean OverrideDataLog = FALSE;

boolean UpFlow = FALSE;  // this flag is used in upflow system
extern boolean DNTTestBay;

//*****************************************************************************************************

void PwrPopup(char * Message)
{
    char ThisBuffer[256], * Buf = &ThisBuffer[0];

    if (PwrAPIConnected)
    {
        memset(Buf, (char)0, 256);
        Buf = strncpy(Buf, Message, 255);
        ShPwrState->Api.Msg.WhatAct = -1;
        ShPwrState->Api.Msg.WhatData = 0;
        ShPwrState->Api.Msg.Type = (DmnMsgType & MsgTypeMask);
        memset(ShPwrState->Api.Msg.Text, (char)0, 256);
        sprintf(ShPwrState->Api.Msg.Text, Buf);
        ShPwrState->UsrPwrData |= ApiMsgType;
        WaitForAPI();
        ShPwrState->Api.Msg.WhatAct = 0;
        ShPwrState->Api.Msg.WhatData = 0;
    }  //  if (PwrAPIConnected)
}  //  void PwrPopup(char * Message)

//*****************************************************************************************************

void PwrPopup(char * Message, boolean)
{
    char ThisBuffer[256], * Buf = &ThisBuffer[0];

    if (PwrAPIConnected)
    {
        memset(Buf, (char)0, 256);
        Buf = strncpy(Buf, Message, 255);
        ShPwrState->Api.Msg.WhatAct = -1;
        ShPwrState->Api.Msg.WhatData = -1;
        ShPwrState->Api.Msg.Type = (DmnMsgType & MsgTypeMask);
        memset(ShPwrState->Api.Msg.Text, (char)0, 256);
        sprintf(ShPwrState->Api.Msg.Text, Buf);
        ShPwrState->UsrPwrData |= ApiMsgType;
        WaitForAPI();
        ShPwrState->Api.Msg.WhatAct = 0;
        ShPwrState->Api.Msg.WhatData = 0;
    }  //  if (PwrAPIConnected)
}  //  void PwrPopup(char * Message, boolean)

//*****************************************************************************************************

void LogIt(char * InStr, boolean Err)
{
    char ErrMsg[20];

    if (Err)
        sprintf(ErrMsg,"***** ERROR:  ");
    else
        sprintf(ErrMsg,"              ");
    syslog(LOG_ERR, "%s%s", ErrMsg, InStr);
    PwrDly(0.5);
}  //  void LogIt(char * InStr, boolean Err)

//*****************************************************************************************************

void LogIt(boolean UsePopup, char * InStr, boolean Err)
{
    char ErrMsg[20];

    if (UsePopup)
        PwrPopup(InStr, Err);
    if (Err)
        sprintf(ErrMsg,"***** ERROR:  ");
    else
        sprintf(ErrMsg,"              ");
    syslog(LOG_ERR, "%s%s", ErrMsg, InStr);
    PwrDly(0.5);
}

//*****************************************************************************************************

void LogIt(char * InStr)
{
    syslog(LOG_ERR, InStr);
    PwrDly(0.5);
}

//*****************************************************************************************************

void LogIt(boolean UsePopup, char * InStr)
{
    if (UsePopup)
        PwrPopup(InStr);
    syslog(LOG_ERR, InStr);
    PwrDly(0.5);
}

//*****************************************************************************************************

void PwrDly(float Dly)
{
   while (Dly >= 1.0)
   {
      sleep(1);
      Dly = Dly - 1.0;
   }  //  while (Dly > 1.0)
   while (Dly > 0.0)
      Dly -= 2.0e-6;  // This is a guess and will do until I have a closer approximation
}  //  void PwrDly(float Dly)

//*****************************************************************************************************

int32 BitValue(float Value, float Atten)
{
   unsigned long bitvalue = 0;
   double TmpFl = 0.0;
   if (Value < 0.0)
   {
      TmpFl = ((((Value / Atten) + 10.04) * 16384.0) / 5.018);
      bitvalue = (int32)TmpFl;
      bitvalue =  (bitvalue | 0x00008000) & 0x0000FFF0;
   }  //  if (Value < 0.0)
   else
   {
      TmpFl = (((Value / Atten) * 16384.0) / 5.018);
      bitvalue = (int32)TmpFl;
      bitvalue = (bitvalue & (int32)0x00007FF0);
   }  //  if (Value < 0.0) else
   return((int32)bitvalue);
}  //  int32 BitValue(float Value, float Atten)

//*****************************************************************************************************

float FloatValue(int32 Bits, float Atten)
{
   float FlVal = 0.0;
   unsigned long TmpBits = Bits & 0x00007FF0;
   if (Bits & 0x00008000)
      FlVal = (((((((float)(TmpBits)) / 16384.0) * 5.018) - 10.04) * Atten));
   else
      FlVal = (((((float)(TmpBits)) / 16384.0) * 5.018 * Atten));
   return(FlVal);
}  //  float FloatValue(int32 Bits, float Atten)

//*****************************************************************************************************

void Write(PwrReg * Reg, int32 WrData)
{
    if (Reg == NULL)
    {
	LogIt("Write with Reg = NULL", TRUE);
	return;
    }  //  if (Reg == NULL)
    if ((Reg->ReadOnly) && !SimulateMode)
	return;
    if (PwrIODebug)
    {
        char MsgBuf[256];
        sprintf(MsgBuf, "Write Reg(%s) = 0x%08X;", EV_NS(Reg->RegName), (WrData | Reg->WPBits) & Reg->WriteMask);
	LogIt(MsgBuf);
    }
    Reg->LastWrite = (WrData | Reg->WPBits) & Reg->WriteMask;
    *(int32 *)Reg->RegAddr = Reg->LastWrite;
    PwrDly(Reg->WrDly);
}  //  void Write(PwrReg * Reg, int32 WrData)

//*****************************************************************************************************

void Write(PwrReg * Reg, OnOffData Data)
{
    Write(Reg, ((Data == Off) ? Reg->DataOff : Reg->DataOn));
}  //  void Write(PwrReg * Reg, OnOffData Data)

//*****************************************************************************************************

int32 Read(PwrReg * Reg)
{
    if (Reg == NULL)
    {
	LogIt("Read with Reg = NULL", TRUE);
	return(0);
    }  //  if (Reg == NULL)
    Reg->LastRead = (*(int32 *)Reg->RegAddr) & Reg->ReadMask;
    if (PwrIODebug)
    {
        char MsgBuf[256];
	sprintf(MsgBuf, "Read Reg(%s) = 0x%08X;", EV_NS(Reg->RegName), Reg->LastRead);
        LogIt(MsgBuf);
    }
    PwrDly(Reg->RdDly);
    return(Reg->LastRead);
}  //  int32 Read(PwrReg * Reg)

//*****************************************************************************************************

void UpdateShmStatus(PwrReg * Reg)
{
    if (Reg->ShmStatus == NULL)
	return;
    int32 RdData = Read(Reg);
    if (RdData == Reg->DataOff)
	*Reg->ShmStatus = (*Reg->ShmStatus & Reg->ShmDataMask) | Reg->ShmDataOff;
    else
	*Reg->ShmStatus = (*Reg->ShmStatus & Reg->ShmDataMask) | Reg->ShmDataOn;
    if (PwrShmDebug)
    {
        char MsgBuf[256];
	sprintf(MsgBuf, "*Reg(%s)->ShmStatus = 0x%08X;", EV_NS(Reg->RegName), *Reg->ShmStatus);
        LogIt(MsgBuf);
    }
}  //  void UpdateShmStatus(PwrReg * Reg)

//*****************************************************************************************************

boolean ProperDCCrate(DCCrate Crate)
{
    if (Crate > THTwo)
	return(NotOK);
    if (DNTSys)
    {
	switch(Crate)
	{
	  case BarnTwo:
	  case BarnThree:
	  case PatZero:
	  case PatOne:
//	  case ContZero:  //  This is now the chiller crate for the DNT system
	  case ContOne:
	    return(NotOK);
	}  //  switch(Crate)
    }  //  if (DNTSys)
    else if (D50Sys)
    {
	switch(Crate)
	{
	  case PatZero:
	  case PatOne:
	  case ContOne:
	    return(NotOK);
	}  //  switch(Crate)
    }  //  if (D50Sys)
    return(OK);
}  //  boolean ProperDCCrate(DCCrate Crate)

//*****************************************************************************************************

boolean ProperACCrate(ACCrate Crate)
{
    if ((Crate > TH2Cooling) || (Crate == Aux))
	return(NotOK);
    if (D50Sys && (Crate == Pattern))
	return(NotOK);
    return(OK);
}  //  boolean ProperACCrate(ACCrate Crate)

//*****************************************************************************************************

boolean DCCrateConfigured(DCCrate Crate)
{
    if (Crate > THBoth)
        return(FALSE);
    else
        return((boolean)ShPwrState->DCCrate[Crate].Configured);
}  //  boolean DCCrateConfigured(DCCrate Crate)

//*****************************************************************************************************

boolean ACCrateConfigured(ACCrate Crate)
{
    if (Crate > TH2Cooling)
        return(FALSE);
    else
        return((boolean)ShPwrState->ACCrate[Crate].Configured);
}  //  boolean ACCrateConfigured(ACCrate Crate)


//*****************************************************************************************************

void UpdateConfig()
{
   int CrCnt;
   ACCrate ACCr;
   DCCrate DCCr;
   CrateSwState->UpdateShmData();
   for (CrCnt = MinDCCrate; CrCnt < MaxDCCrate; CrCnt++)
   {
      DCCr = (DCCrate)CrCnt;
      if (DNTSys)
      {
	 switch(CrCnt)
	 {
	    case UtilTHOne:
	    if (ShPwrState->DCCrate[THOne].SwitchState)
	       ShPwrState->DCCrate[CrCnt].Configured = (int32)TRUE;
            ShPwrState->DCCrate[CrCnt].DCEnState = ShPwrState->DCCrate[CrCnt].SwitchState &
	       ShPwrState->DCCrate[AnaZero].DCEnState;
            continue;
	    case UtilTHTwo:
	    if (ShPwrState->DCCrate[THTwo].SwitchState)
	       ShPwrState->DCCrate[CrCnt].Configured = (int32)TRUE;
            ShPwrState->DCCrate[CrCnt].DCEnState = ShPwrState->DCCrate[CrCnt].SwitchState &
	       ShPwrState->DCCrate[AnaZero].DCEnState;
            continue;
	    case BarnZero:
	    case BarnOne:
	    ACCr = TH1Cooling;
	    break;
	    case THOne:
	    ACCr = Control;
	    break;
	    case THTwo:
	    ACCr = TH2Cooling;
	    break;
	    default:
	    ACCr = ACCrUnknown;
	    break;
	 }  //  switch(CrCnt)
	 if (ProperDCCrate(DCCr))
            if (ShPwrState->DCCrate[DCCr].SwitchState)
            {
	       ShPwrState->DCCrate[DCCr].Configured = (int32)TRUE;
	       ShPwrState->ACCrate[WhichACCrate(DCCr)].Configured = (int32)TRUE;
            }  //  if (ShPwrState->DCCrate[DCCr].SwitchState)
	 if (ProperACCrate(ACCr))
	    if (ShPwrState->DCCrate[DCCr].Configured)
	       ShPwrState->ACCrate[ACCr].Configured = (int32)TRUE;
      }  //  if (DNTSys)
      else
      {
	 switch(CrCnt)
	 {
	    case UtilTHOne:
	    if (ShPwrState->DCCrate[THOne].SwitchState)
	       ShPwrState->DCCrate[CrCnt].Configured = (int32)TRUE;
            ShPwrState->DCCrate[CrCnt].DCEnState = ShPwrState->DCCrate[CrCnt].SwitchState &
	       ShPwrState->DCCrate[AnaZero].DCEnState;
            continue;
	    case UtilTHTwo:
	    if (ShPwrState->DCCrate[THTwo].SwitchState)
	       ShPwrState->DCCrate[CrCnt].Configured = (int32)TRUE;
            ShPwrState->DCCrate[CrCnt].DCEnState = ShPwrState->DCCrate[CrCnt].SwitchState &
	       ShPwrState->DCCrate[AnaZero].DCEnState;
            continue;
	    case THOne:
	    ACCr = TH1Cooling;
	    break;
	    case THTwo:
	    ACCr = TH2Cooling;
	    break;
	    default:
	    ACCr = ACCrUnknown;
	    break;
	 }  //  switch(CrCnt)
	 if (ProperDCCrate(DCCr))
            if (ShPwrState->DCCrate[DCCr].SwitchState)
            {
	       ShPwrState->DCCrate[DCCr].Configured = (int32)TRUE;
	       ShPwrState->ACCrate[WhichACCrate(DCCr)].Configured = (int32)TRUE;
	       if (D50Sys)
		  if ((DCCr == BarnZero) || (DCCr == BarnTwo))
		     ShPwrState->DCCrate[DCCr + 1].DCEnState = ShPwrState->DCCrate[DCCr].DCEnState &
			ShPwrState->DCCrate[DCCr + 1].SwitchState;
            }  //  if (ShPwrState->DCCrate[DCCr].SwitchState)
	 if (ProperACCrate(ACCr))
	    if (ShPwrState->DCCrate[DCCr].Configured)
	       ShPwrState->ACCrate[ACCr].Configured = (int32)TRUE;
      }  //  if (DNTSys) else
   }  //  for (CrCnt = MinDCCrate; CrCnt < MaxDCCrate; CrCnt++)
}  //  void UpdateConfig()

//*****************************************************************************************************

void SetChLimits(DCCrate Cr, OnOffData OnOff)
{
    if (!ProperDCCrate(Cr))
        return;
    if ((OnOff == Off) || (ShPwrState->DCCrate[Cr].Margin == (int32)Nominal))
    {
        if ((Cr == THOne) || (Cr == THTwo))
        {
            PwrReg * Reg = ChLimits[Cr]->First;
            while (Reg != NULL)
            {
                if (((ShPwrState->DCCrate[THOne].DCEnState) || (ShPwrState->DCCrate[THTwo].DCEnState)) &&
                    ((Reg->Instance == 231) || (Reg->Instance == 28) || (Reg->Instance == 30)))
                    Write(Reg, On);
                else
                    Write(Reg, OnOff);
                Reg = Reg->Next;
            }  //  while (Reg != NULL)
        }
        else
            ChLimits[Cr]->TurnIt(OnOff);
    }
    else
    {
        PwrReg * Reg = ChLimits[Cr]->First;
        while (Reg != NULL)
        {
            if (ChDesc[Reg->Instance].Marginable)
            {
                float MarginValue = FloatValue(Reg->DataOn, ChDesc[Reg->Instance].Atten);
                if (ShPwrState->DCCrate[Cr].Margin == High)
                    MarginValue += fabs(MarginValue * 0.1);
                else
                    MarginValue -= fabs(MarginValue * 0.1);
                Write(Reg, BitValue(MarginValue, ChDesc[Reg->Instance].Atten));
            }  //  if (ChDesc[Reg->Instance].Marginable)
            else
                Write(Reg,On);
            Reg = Reg->Next;
        }  //  while (Reg != NULL)
    }  //  if (OnOff) else
}  //  void SetChLimits(DCCrate Cr, OnOffData OnOff)

//*****************************************************************************************************

void SetChLimits(DCCrate Cr, OnOffData OnOff, int32 What)
{
    if (!ProperDCCrate(Cr) || ((Cr != THTwo) && (Cr != THOne)))
        return;

    PwrReg * Reg = ChLimits[Cr]->First;
    while (Reg != NULL)
    {
        if (What & T1C)
            if ((Reg->Instance == 28) || (Reg->Instance == 29) || (Reg->Instance == 231))
                Write(Reg, OnOff);
        if (What & T2C)
            if ((Reg->Instance == 30) || (Reg->Instance == 31) || (Reg->Instance == 231))
                Write(Reg, OnOff);
        if (((ShPwrState->ACCrate[TH1Cooling].ACEnState) || (ShPwrState->ACCrate[TH2Cooling].ACEnState)) &&
            ((Reg->Instance == 231) || (Reg->Instance == 28) || (Reg->Instance == 30)))
            Write(Reg, On);
        Reg = Reg->Next;
    }  //  while (Reg != NULL)
}  //  void SetChLimits(DCCrate Cr, OnOffData OnOff, int32 What)

//*****************************************************************************************************

void SetChMasks()
{
    for (int CrCnt = MinDCCrate; CrCnt < MaxDCCrate; CrCnt++)
    {
	if (!ProperDCCrate((DCCrate)CrCnt))
	    continue;
        if ((CrCnt == (int)UtilTHOne) || (CrCnt == (int)UtilTHTwo))
	    ChMask[CrCnt]->TurnIt(On);  //  Turn mask on or disable channel interrupts for this DC crate
	else if (DCCrateConfigured((DCCrate)CrCnt) && (ShPwrState->DCCrate[CrCnt].DCEnState))
        {
	    ChMask[CrCnt]->TurnIt(Off);  //  Turn mask off or enable channel interrupts for this DC crate
            for (int ChCnt = 0; ChCnt < 256; ChCnt++)
                if (((DCCrate)CrCnt == ShPwrState->Channel[ChCnt].InCrate) ||
                    (((DCCrate)CrCnt == AnaZero) && (APSBInstalled[0]) && (ShPwrState->Channel[ChCnt].InCrate == APSBAL)) ||
                    (((DCCrate)CrCnt == AnaZero) && (APSBInstalled[1]) && (ShPwrState->Channel[ChCnt].InCrate == APSBBL)) ||
                    (((DCCrate)CrCnt == AnaOne) && (APSBInstalled[2]) && (ShPwrState->Channel[ChCnt].InCrate == APSBAU)) ||
                    (((DCCrate)CrCnt == AnaOne) && (APSBInstalled[3]) && (ShPwrState->Channel[ChCnt].InCrate == APSBBU)) ||
                    ((((DCCrate)CrCnt == THOne) || ((DCCrate)CrCnt == THTwo)) && (ShPwrState->Channel[ChCnt].InCrate == THBoth)))
                    ShPwrState->Channel[ChCnt].Configured = (int32)TRUE;
        }
	else
	    ChMask[CrCnt]->TurnIt(On);  //  Turn mask on or disable channel interrupts for this DC crate
    }  //  for (int CrCnt = MinDCCrate; CrCnt < MaxDCCrate; CrCnt++)
    if (ShPwrState->DCCrate[THOne].DCEnState)
	Write(ChMask[THOne]->Last, Off);  //  Ensure channel 231 is enabled if THOne in on due to above sequence
				          //  and THTwo being off.  Both THs share cooling level sense ch231
//    ConstChMask->TurnIt(Off);
}  //  void SetChMasks()

//*****************************************************************************************************

void SetChMasks(DCCrate Cr)
{
    if (!ProperDCCrate(Cr))
        return;
    if (DCCrateConfigured(Cr) && (ShPwrState->DCCrate[Cr].DCEnState))
	    ChMask[Cr]->TurnIt(Off);  //  Turn mask off or enable channel interrupts for this DC crate
	else
	    ChMask[Cr]->TurnIt(On);  //  Turn mask on or disable channel interrupts for this DC crate
    if (ShPwrState->DCCrate[THOne].DCEnState)
	Write(ChMask[THOne]->Last, Off);  //  Ensure channel 231 is enabled if THOne in on due to above sequence
				          //  and THTwo being off.  Both THs share cooling level sense ch231
}  //  void SetChMasks(DCCrate Cr)

//*****************************************************************************************************

void SetChMasks(DCCrate Cr, int32 What, OnOffData OnOff)
{
    if (!ProperDCCrate(Cr) || ((Cr != THOne) && (Cr != THTwo)))
        return;
    PwrReg * Reg = ChMask[Cr]->First;
    while (Reg != NULL)
    {
        if (What & T1C)
            if ((Reg->Instance == 28) || (Reg->Instance == 29) || (Reg->Instance == 231))
                Write(Reg, OnOff);
        if (What & T2C)
            if ((Reg->Instance == 30) || (Reg->Instance == 31) || (Reg->Instance == 231))
                Write(Reg, OnOff);
        Reg = Reg->Next;
    }  //  while (Reg != NULL)
}  //  void SetChMasks(DCCrate Cr, int32 What, OnOffData OnOff)

//*****************************************************************************************************

void SetChMasks(DCCrate Cr, OnOffData OnOff)
{
    if (!ProperDCCrate(Cr))
        return;
    PwrReg * Reg = ChMask[Cr]->First;
    while (Reg != NULL)
    {
        Write(Reg, OnOff);
        Reg = Reg->Next;
    }  //  while (Reg != NULL)
}  //  void SetChMasks(DCCrate Cr, OnOffData OnOff)

//*****************************************************************************************************

void SetIntMasks()
{
    if (MaskSysOSInt)
	PwrOSMask->TurnIt(On);
    else
	PwrOSMask->TurnIt(Off);

    if ((MaskSysTempInt) || (SysPwrState == Off))
	PwrTempMask->TurnIt(On);
    else
	PwrTempMask->TurnIt(Off);

    if (MaskCrSwInt)
	PwrCrSwMask->TurnIt(On);
    else
	PwrCrSwMask->TurnIt(Off);

    if (MaskSysSwInt)
	PwrSwMask->TurnIt(On);
    else
	PwrSwMask->TurnIt(Off);

    if (MaskEmOff)
	PwrEmOffMask->TurnIt(On);
    else
	PwrEmOffMask->TurnIt(Off);

    if (MaskVMEInt)
	PwrVMEIntMask->TurnIt(On);
    else
	PwrVMEIntMask->TurnIt(Off);

    if (MaskSysIInt)
	PwrIMask->TurnIt(On);
    else
	PwrIMask->TurnIt(Off);

    if (MaskSysVInt)
	PwrVMask->TurnIt(On);
    else
	PwrVMask->TurnIt(Off);

    if (SysPwrState == Off)
    {
        MaskCrateTempInt[UtilTHOne] = TRUE;
        MaskCrateTempInt[UtilTHTwo] = TRUE;
    }
    else
    {
        if (DCCrateConfigured(THOne))  // Leak detect on for THOne
            MaskCrateTempInt[UtilTHOne] = FALSE;
        if (DCCrateConfigured(THTwo))  // Leak detect on for THTwo
            MaskCrateTempInt[UtilTHTwo] = FALSE;
    }

    for (DCCrate Cr = AnaZero; Cr <= THTwo; Cr=(DCCrate)(Cr + AnaOne))
    {
	if (!ProperDCCrate(Cr))
	    continue;

	if ((MaskCrateOSInt[Cr]) || (Cr < THOne))
	    CrateOSMask[Cr]->TurnIt(On);
	else
	    CrateOSMask[Cr]->TurnIt(Off);
        //	if (MaskCrateTempInt[Cr])
	if ((MaskCrateTempInt[Cr]) || (((Cr == THOne) || (Cr == THTwo)) && (!(ShPwrState->DCCrate[AnaZero].DCEnState))))
	    CrateTempMask[Cr]->TurnIt(On);
	else
	    CrateTempMask[Cr]->TurnIt(Off);
        CrateOSMask[Cr]->UpdateShmData();
        CrateTempMask[Cr]->UpdateShmData();
    }  //  for (DCCrate Cr = AnaZero; Cr <= THTwo; Cr++)
}  //  void SetIntMasks()

//*****************************************************************************************************

OnOffData PwrState()
{
    OnOffData State = Off;
    for (int CrCnt = MinACCrate; CrCnt < MaxACCrate; CrCnt++)
    {
	if (!ProperACCrate((ACCrate)CrCnt))
	    continue;
	if (ShPwrState->ACCrate[CrCnt].ACEnState)
	    State = On;
    }  //  for (int CrCnt = MinACCrate; CrCnt < MaxACCrate; CrCnt++)
    return(State);
}  //  OnOffData PwrState()

//*****************************************************************************************************

ACCrate WhichACCrate(DCCrate Crate)
{
   if (DNTSys)
   {
      switch(Crate)
      {
	 case AnaZero:
	 case AnaOne:
	 return(Analog);
	 case BarnZero:
	 return(Barn);
	 case BarnOne:
	 return(Pattern);
	 case THOne:
	 case THTwo:
	 case THBoth:
	 return(TestHead);
	 default:
	 return(ACCrUnknown);
      }  //  switch(Crate)
   }  //  if (DNTSys)
   else
   {
      switch(Crate)
      {
	 case AnaZero:
	 case AnaOne:
	 return(Analog);
	 case BarnZero:
	 case BarnOne:
	 case BarnTwo:
	 case BarnThree:
	 return(Barn);
	 case PatZero:
	 case PatOne:
	 return(Pattern);
	 case ContZero:
	 case ContOne:
	 return(Control);
	 case THOne:
	 case THTwo:
	 case THBoth:
	 return(TestHead);
	 default:
	 return(ACCrUnknown);
      }  //  switch(Crate)
   }  //  if (DNTSys) else
}  //  ACCrate WhichACCrate(DCCrate Crate)

//*****************************************************************************************************

ACCrate WhichTHCCrate(DCCrate Crate)
{
   if (DNTSys)
   {
      switch(Crate)
      {
	 case THOne:
	 return(Control);
	 case THTwo:
	 return(TH2Cooling);
	 default:
	 return(TH1Cooling);
      }  //  switch(Crate)
   }  //  if (DNTSys)
   else
   {
      switch(Crate)
      {
	 case THOne:
	 return(TH1Cooling);
	 case THTwo:
	 return(TH2Cooling);
	 default:
	 return(TH1Cooling);
      }  //  switch(Crate)
   }  //  if (DNTSys) else
}  //  ACCrate WhichACCrate(DCCrate Crate)

//*****************************************************************************************************

boolean AllDCEnStatesOff()
{
    boolean AnyDCEnOn = FALSE;

    for (int CrCnt = MinDCCrate; CrCnt < MaxDCCrate; CrCnt++)
    {
	if ((!ProperDCCrate((DCCrate)CrCnt)) ||
            ((DCCrate)CrCnt == UtilTHOne) ||
            ((DCCrate)CrCnt == UtilTHTwo))
	    continue;
	if (ShPwrState->DCCrate[CrCnt].DCEnState)
	    AnyDCEnOn = TRUE;
    }  //  for (int CrCnt = MinDCCrate; CrCnt < MaxDCCrate; CrCnt++)
    return((boolean)!AnyDCEnOn);
}  //  boolean AllDCEnStatesOff()

//*****************************************************************************************************

boolean AllFanEnStatesOff()     // for upflow
{
    boolean AnyFanEnOn = FALSE;

    for (int FanCnt = (int)Analog; FanCnt < (int)TestHead; FanCnt++)
    {
        if (!ProperACCrate((ACCrate)FanCnt))
            continue;
        if (ShPwrState->ACCrate[FanCnt].ACEnState)
            AnyFanEnOn = TRUE;
    }  //  for (int FanCnt = (int)Analog; FanCnt < (int)TestHead; FanCnt++)
    return((boolean)!AnyFanEnOn);
}  //  boolean AllFanEnStatesOff()

//*****************************************************************************************************

void ClkToggleBoggle(OnOffData OnOff, int32 Count)
{
    PwrVMEIntMask->TurnIt(On);
    for (int Cnt = 0; Cnt < Count; Cnt++)
	PwrClk->TurnIt((OnOffData)(Cnt & 1));
    PwrClk->TurnIt(OnOff);
}  //  void ClkToggleBoggle(OnOffData Off)

//*****************************************************************************************************

void ClrAllInt()
{
    PwrEmOffClear->TurnIt(On);
    PwrEmOffHalt->TurnIt(Off);
    if (!Interrupt)
        PwrLightHorn->TurnIt(On);  //  enable the light and horn circuitry.or turn it off
    PwrMask->TurnIt(On);
    AllChMask->TurnIt(On);
    AllChInt->TurnIt(Off);
    for (int CrCnt = (int)AnaZero; CrCnt <= (int)THTwo; CrCnt++)
    {
	if (ProperDCCrate((DCCrate)CrCnt))
	{
	    CrateTempMask[CrCnt]->TurnIt(On);
	    CrateOSMask[CrCnt]->TurnIt(On);
            if (!Interrupt)
                CrateSwInt[CrCnt]->TurnIt(Off);
	    CrateTempInt[CrCnt]->TurnIt(Off);
	    CrateOSInt[CrCnt]->TurnIt(Off);
	}  //  if (ProperDCCrate(CrCnt)
    }  //  for (DCCrate CrCnt = AnaZero; CrCnt <= THTwo; CrCnt++)
    PwrOSInt->TurnIt(Off);
    PwrTempInt->TurnIt(Off);
    PwrIInt->TurnIt(Off);
    PwrVInt->TurnIt(Off);
    if (!Interrupt)
    {
        PwrCrSwInt->TurnIt(Off);
        PwrSwInt->TurnIt(Off);
	PwrInt->TurnIt(Off);
    }  //  if (!Interrupt)
}  //  void ClrAllInt()

//*****************************************************************************************************

void SetMaskingToNormal()
{
   if (D100Sys)
      NormalIntMasks = (boolean)((ShPwrState->ACCrate[Analog].Configured) &&
				 (ShPwrState->ACCrate[Barn].Configured) &&
				 (ShPwrState->ACCrate[Pattern].Configured) &&
				 (ShPwrState->ACCrate[Control].Configured) &&
				 (ShPwrState->ACCrate[TestHead].Configured));
   else if (DNTSys)
      NormalIntMasks = (boolean)((ShPwrState->ACCrate[Analog].Configured) &&
				 (ShPwrState->ACCrate[Barn].Configured) &&
				 (ShPwrState->ACCrate[TestHead].Configured));
   else
      NormalIntMasks = (boolean)((ShPwrState->ACCrate[Analog].Configured) &&
				 (ShPwrState->ACCrate[Barn].Configured) &&
				 (ShPwrState->ACCrate[Control].Configured) &&
				 (ShPwrState->ACCrate[TestHead].Configured));

   MaskSysOSInt   = FALSE;
   MaskSysTempInt = FALSE;
   MaskCrSwInt	   = FALSE;
   MaskSysSwInt   = FALSE;
   MaskEmOff	   = FALSE;
   MaskVMEInt	   = FALSE;
   MaskSysIInt	   = FALSE;
   MaskSysVInt	   = FALSE;
   for (int CrCnt = MinDCCrate; CrCnt < MaxDCCrate; CrCnt++)
   {
      if (ProperDCCrate((DCCrate)CrCnt))
      {
	 if ((CrCnt == (int)UtilTHOne) || (CrCnt == (int)UtilTHTwo))
	 {
	    if (DCCrateConfigured(THOne) && (CrCnt == (int)UtilTHOne))  // Leak detect on for THOne
	    {
	       MaskCrateTempInt[CrCnt] = FALSE;
	       MaskCrateOSInt[CrCnt]   = TRUE;
	    }  //  if (DCCrateConfigured(THOne) && (CrCnt == (int)UtilTHOne))
	    else if (DCCrateConfigured(THTwo) && (CrCnt == (int)UtilTHTwo))  // Leak detect on for THTwo
	    {
	       MaskCrateTempInt[CrCnt] = FALSE;
	       MaskCrateOSInt[CrCnt]   = TRUE;
	    }  //  else if (DCCrateConfigured(THTwo) && (CrCnt == (int)UtilTHTwo))
	    else
	    {
	       MaskCrateTempInt[CrCnt] = TRUE;
	       MaskCrateOSInt[CrCnt]   = TRUE;
	    }  //  else
	 }  //  if ((CrCnt == (int)UtilTHOne) || (CrCnt == (int)UtilTHTwo))
	 else if ((DNTSys) && (CrCnt == (int)ContZero))
	 {
	    MaskCrateTempInt[CrCnt] = TRUE;
	    MaskCrateOSInt[CrCnt]   = TRUE;
	 }  //  else if ((DNTSys) && (CrCnt == (int)ContZero))
	 else if (DCCrateConfigured((DCCrate)CrCnt) && (ShPwrState->DCCrate[CrCnt].DCEnState))
	 {
	    MaskCrateTempInt[CrCnt] = FALSE;
	    if (CrCnt < (int)THOne)
	       MaskCrateOSInt[CrCnt] = TRUE;
	    else
	       MaskCrateOSInt[CrCnt] = FALSE;
	 }  //  else if (DCCrateConfigured((DCCrate)CrCnt) && (ShPwrState->DCCrate[CrCnt].DCEnSta
	 else
	 {
	    MaskCrateTempInt[CrCnt] = TRUE;
	    MaskCrateOSInt[CrCnt]   = TRUE;
	 }  //  else
      }  //  if (ProperDCCrate((DCCrate)CrCnt))
   }  //  for (int CrCnt = MinDCCrate; CrCnt < MaxDCCrate; CrCnt++)
}  //  void SetMaskingToNormal()

//*****************************************************************************************************

boolean InitPowerServer()
{
    char MsgBuf[256];

    PwrClk = new PwrSubSys("PwrClk", new PwrReg(SysClk, 0));  // moved this to the top hoping that turning
    // off the clock will improve the io stuff with the power board.
    PwrClk->TurnIt(Off);  //  Turn power monitoring clock off while initializing things

    PwrBdID = new PwrSubSys("PwrBdID", new PwrReg(SysBdID, 0));
    if (PwrShmDebug)
    {
	sprintf(MsgBuf, "ShPwrState->PwrBdID = 0x%08X;", ShPwrState->PwrBdID.Value);
        LogIt(MsgBuf);
    }
    char ErrBuf[256];
    memset(ErrBuf,(char)0, 256);

    //  Do Power Board ID Check and exit if ID check fails
    if (!((ShPwrState->PwrBdID.Value & 0xFF000000) == 0x96000000))
    {
        if (!((ShPwrState->PwrBdID.Value & 0xFF000000) == 0xE4000000))  // board ID of ANDO new power controller board.  12 Mar,1997
        {
            sprintf(ErrBuf,"Power Board ID type is wrong -- expected 0x96xxxxxx -- is 0x%08X", ShPwrState->PwrBdID.Value);
            LogIt(ErrBuf, TRUE);
            return(NotOK);
        }  // if (!((ShPwrState->PwrBdID.Value & 0xFF000000) == 0xE4000000))
        else  // for upflow
        {
            LogIt("--WARNING--  This Power Board ID type is used in upflow system");
            sprintf(MsgBuf, "--WARNING--  Power Board ID (upflow) = 0x%08X",ShPwrState->PwrBdID.Value);
            LogIt(MsgBuf);
            LogIt("--WARNING--  This Power Control Daemon/Server include routine of upflow system");
            UpFlow = TRUE;
        }  // else
    }  //  if (!((ShPwrState->PwrBdID.Value & 0xFF000000) == 0x96000000))

    PwrMask = new PwrSubSys("PwrMask", new PwrReg(SysMask, 0));
    PwrMask->TurnIt(On);
    PwrInt = new PwrSubSys("PwrInt", new PwrReg(SysInt, 0));
    PwrInt->TurnIt(Off);

    PwrVMEIntMask = new PwrSubSys("PwrVMEIntMask", new PwrReg(SysVMEIntMask, 0));
    PwrVMEIntMask->TurnIt(On);  //  Mask Power Board VME interrupts while initializing things

    PwrEmOffMask = new PwrSubSys("PwrEmOffMask", new PwrReg(SysEmOffMask, 0));
    PwrEmOffMask->TurnIt(On);  //  Mask it while initializing things

    SysType = new PwrSubSys("SysType", new PwrReg(SysID, 0));
    if (PwrShmDebug)
    {
	sprintf(MsgBuf, "ShPwrState->SysID.Value = 0x%08X;", ShPwrState->SysID.Value);
        LogIt(MsgBuf);
    }

    //  Do System Type Check for D50 or D100, exit if check fails
    if (DNTSys)
    {
        D50Sys	= FALSE;
        D100Sys	= FALSE;
        ChDesc	= ChDescDNT;
	ACCrateNames = DNT_ACCrateNames;
	DCCrateNames = DNT_DCCrateNames;
        ShPwrState->SysID.Value = (int)DeltaNT;
	CrateDelay[ContZero][Off] = 15.0;  //  Modify ContZero on/off delays for the DNT chiller
	CrateDelay[ContZero][On] = 20.0;
	CrateDelay[THOne][On] = 6.0;  //  Chiller is already on so we don't ahve to wait for it
	CrateDelay[THOne][Off] = 3.0;
	CrateDelay[THTwo][On] = 6.0;
	CrateDelay[THTwo][Off] = 3.0;
	RegDesc[CrMargHigh].WPBits = 0x00088;
	RegDesc[CrMargHigh].DataOn = 0x00042;
	RegDesc[CrMargLow].WPBits  = 0x00020;
	RegDesc[CrMargLow].DataOn  = 0x00010;
	if (DNTTestBay)
	{
	   ChDesc[207].Crate = Spare;
	   ChDesc[208].Crate = Spare;
	}  //  if (DNTTestBay)
    }
    else if (D50Sys)
    {
        D50Sys	= TRUE;
        D100Sys	= FALSE;
        ChDesc	= ChDescD50;
	ACCrateNames = Orig_ACCrateNames;
	DCCrateNames = Orig_DCCrateNames;
        ShPwrState->SysID.Value = (int)Delta50;
    }
    else if (D100Sys)
    {
        D50Sys	= FALSE;
        D100Sys	= TRUE;
        ChDesc	= ChDescD100;
	ACCrateNames = Orig_ACCrateNames;
	DCCrateNames = Orig_DCCrateNames;
        ShPwrState->SysID.Value = (int)Delta100;
    }
    else //if (ShPwrState->SysID.Value == Unknown)
    {
        D50Sys	= FALSE;
        D100Sys	= FALSE;
        ChDesc	= NULL;
	ACCrateNames = NULL;
	DCCrateNames = Orig_DCCrateNames;
        sprintf(ErrBuf, "System type does not equal D50, D100 or DNT -- Reads 0x%08X", ShPwrState->SysID.Value);
        LogIt(ErrBuf, TRUE);
        PwrVMEIntMask->TurnIt(Off);
        PwrClk->TurnIt(On);  //  Turn power monitoring clock on before exiting

        return(NotOK);
    }

    for (int APSBCnt = APSBAL; APSBCnt <= APSBBU; APSBCnt++)
        APSBInstalled[APSBCnt - APSBAL] = FALSE;

    PwrMeasVal    = new PwrSubSys("PwrMeasVal", new PwrReg(SysMeasVal, 0));
    PwrEmOffClear = new PwrSubSys("PwrEmOffClear", new PwrReg(SysEmOffClear, 0));
    PwrEmOffClear->TurnIt(On);
    PwrEmOffHalt  = new PwrSubSys("PwrEmOffHalt", new PwrReg(SysEmOffHalt, 0));
    PwrEmOffSend  = new PwrSubSys("PwrEmOffSend", new PwrReg(SysEmOffSend, 0));
    PwrOSMask     = new PwrSubSys("PwrOSMask", new PwrReg(SysOSMask, 0));
    PwrOSMask->TurnIt(On);
    PwrTempMask = new PwrSubSys("PwrTempMask", new PwrReg(SysTempMask, 0));
    PwrTempMask->TurnIt(On);
    PwrIMask = new PwrSubSys("PwrIMask", new PwrReg(SysIMask, 0));
    PwrIMask->TurnIt(On);
    PwrVMask = new PwrSubSys("PwrVMask", new PwrReg(SysVMask, 0));
    PwrVMask->TurnIt(On);
    PwrCrSwMask = new PwrSubSys("PwrCrSwMask", new PwrReg(SysCrSwMask, 0));
    PwrCrSwMask->TurnIt(On);
    PwrSwMask = new PwrSubSys("PwrSwMask", new PwrReg(SysSwMask, 0));
    PwrSwMask->TurnIt(On);
    PwrOSInt = new PwrSubSys("PwrOSInt", new PwrReg(SysOSInt, 0));
    PwrOSInt->TurnIt(Off);
    PwrTempInt = new PwrSubSys("PwrTempInt", new PwrReg(SysTempInt, 0));
    PwrTempInt->TurnIt(Off);
    PwrIInt = new PwrSubSys("PwrIInt", new PwrReg(SysIInt, 0));
    PwrIInt->TurnIt(Off);
    PwrVInt = new PwrSubSys("PwrVInt", new PwrReg(SysVInt, 0));
    PwrVInt->TurnIt(Off);
    PwrCrSwInt = new PwrSubSys("PwrCrSwInt", new PwrReg(SysCrSwInt, 0));
    PwrCrSwInt->TurnIt(Off);
    PwrSwInt = new PwrSubSys("PwrSwInt", new PwrReg(SysSwInt, 0));
    PwrSwInt->TurnIt(Off);
    PwrEmOff = new PwrSubSys("PwrEmOff", new PwrReg(SysEmOff, 0));

    int CrCnt;
    char Buffer[32];
    for (CrCnt = MinACCrate; CrCnt < MaxACCrate; CrCnt++)
    {
	if (ProperACCrate((ACCrate)CrCnt))
	{
	    memset(Buffer, (char)0, 32);
	    sprintf(Buffer,"ACEnable%s", EV_NS(ACCrateNames[CrCnt]));
	    ACEnable[CrCnt] = new PwrSubSys(Buffer);
	    ACEnable[CrCnt]->PtrApp(new PwrReg(ACEn, CrCnt));
	    ACEnable[CrCnt]->UpdateShmData();
	}  //  if (ProperACCrate((ACCrate)CrCnt))
	else
	    ACEnable[CrCnt] = NULL;
    }  //  for (CrCnt = MinACCrate; CrCnt < MaxACCrate; CrCnt++)
    PwrLightHorn = new PwrSubSys("PwrLightHorn", new PwrReg(ACEn, Aux));
    PwrLightHorn->TurnIt(On);  //  enable the light and horn circuitry.

    PwrSubSys * ECLRef = new PwrSubSys("ECLRef");
    PwrSubSys * TTLRef = new PwrSubSys("TTLRef");
    for (CrCnt = MinDCCrate; CrCnt < MaxDCCrate; CrCnt++)
    {
        if (((DCCrate)CrCnt == AnaZero) || ((DCCrate)CrCnt == AnaOne) || ((DCCrate)CrCnt == UtilTHOne) || ((DCCrate)CrCnt == UtilTHTwo))
        {
            TTLRef->PtrApp(new PwrReg(CrIntRef1, CrCnt));
            //            ECLRef->PtrApp(new PwrReg(CrIntRef2, CrCnt));
        }  //  if (((DCCrate)CrCnt == AnaZero) || ((DCCrate)CrCnt == AnaOne) || ((DCCrate)CrCnt == UtilTHOne) || ((DCCrate)CrCnt == UtilTHTwo))
        else if (((DCCrate)CrCnt == THOne) || ((DCCrate)CrCnt == THTwo))
        {
            TTLRef->PtrApp(new PwrReg(CrIntRef1, CrCnt));
            TTLRef->PtrApp(new PwrReg(CrIntRef2, CrCnt));  // only the test heads have a second interrupt channel
        }  //  if (((DCCrate)CrCnt == THOne) || ((DCCrate)CrCnt == THTwo))
        else
        {
            ECLRef->PtrApp(new PwrReg(CrIntRef1, CrCnt));
            //            ECLRef->PtrApp(new PwrReg(CrIntRef2, CrCnt));
        }  //  else
    }  //  for (CrCnt = MinDCCrate; CrCnt < MaxDCCrate; CrCnt++)
    ECLRef->TurnIt(Off);
    TTLRef->TurnIt(On);
    delete(ECLRef);
    delete(TTLRef);

    PwrSubSys * AllCrateTempMask = new PwrSubSys("AllCrateTempMask");
    for (CrCnt = MinDCCrate; CrCnt < MaxDCCrate; CrCnt++)
        AllCrateTempMask->PtrApp(new PwrReg(CrTempMask, CrCnt));
    AllCrateTempMask->TurnIt(On);
    delete(AllCrateTempMask);

    CrateSwState = new PwrSubSys("CrateSwState");
    int ChCnt;
    for (CrCnt = MinDCCrate; CrCnt < MaxDCCrate; CrCnt++)
    {
	if (ProperDCCrate((DCCrate)CrCnt))
	{
            sprintf(ShPwrState->DCCrate[CrCnt].Name,"%s",EV_NS(DCCrateNames[CrCnt]));
	    CrateSwState->PtrApp(new PwrReg(CrSwState, CrCnt));

            memset(Buffer, (char)0, 32);
            sprintf(Buffer, "CrateMarginLow%s", EV_NS(DCCrateNames[CrCnt]));
	    CrateMargin[LOW][CrCnt] = new PwrSubSys(Buffer, new PwrReg(CrMargLow, CrCnt));

            memset(Buffer, (char)0, 32);
            sprintf(Buffer, "CrateMarginHigh%s", EV_NS(DCCrateNames[CrCnt]));
	    CrateMargin[HIGH][CrCnt] = new PwrSubSys(Buffer, new PwrReg(CrMargHigh, CrCnt));

	    memset(Buffer, (char)0, 32);
	    sprintf(Buffer,"DCEnable%s", EV_NS(DCCrateNames[CrCnt]));
	    DCEnable[CrCnt] = new PwrSubSys(Buffer);
            if (!(((DCCrate)CrCnt == UtilTHOne) || ((DCCrate)CrCnt == UtilTHTwo)))
            {
                DCEnable[CrCnt]->PtrApp(new PwrReg(CrDCEn, CrCnt));
                if ((CrCnt == (int)AnaZero) || (CrCnt == (int)AnaOne))
                {
                    DCEnable[CrCnt]->PtrApp(new PwrReg(CrDigEn, CrCnt));
                    DCEnable[CrCnt]->PtrApp(new PwrReg(CrAnaEn, CrCnt));
                }  //  if ((CrCnt == (int)AnaZero) || (CrCnt == (int)AnaOne))
                DCEnable[CrCnt]->UpdateShmData();
            }  //  if (!(((DCCrate)CrCnt == UtilTHOne) || ((DCCrate)CrCnt == UtilTHTwo)))
            ShPwrState->DCCrate[UtilTHOne].DCEnState = 0;  // Until I figure out what to do with Utility Supplies
            ShPwrState->DCCrate[UtilTHTwo].DCEnState = 0;  // Until I figure out what to do with Utility Supplies

            memset(Buffer, (char)0, 32);
            sprintf(Buffer, "CrateMarginNominal%s", EV_NS(DCCrateNames[CrCnt]));
	    CrateMargin[NOMINAL][CrCnt] = new PwrSubSys(Buffer, new PwrReg(CrMargNorm, CrCnt));
	    if (ShPwrState->DCCrate[CrCnt].DCEnState == Off)  //  If crate is on leave margin settings as is else set to nominal
	       CrateMargin[NOMINAL][CrCnt]->TurnIt(On);

	    memset(Buffer, (char)0, 32);
	    sprintf(Buffer,"ChMask%s", EV_NS(DCCrateNames[CrCnt]));
	    ChMask[CrCnt] = new PwrSubSys(Buffer);
	    memset(Buffer, (char)0, 32);
	    sprintf(Buffer,"ChLimits%s", EV_NS(DCCrateNames[CrCnt]));
	    ChLimits[CrCnt] = new PwrSubSys(Buffer);
	    for (ChCnt = 0; ChCnt < MaxCh; ChCnt++)
	    {
		if ((ChDesc[ChCnt].Crate == (DCCrate)CrCnt) ||
		    ((((DCCrate)CrCnt == THOne) || ((DCCrate)CrCnt == THTwo)) && (ChDesc[ChCnt].Crate == THBoth)) ||
		    ((((DCCrate)CrCnt == BarnZero) || ((DCCrate)CrCnt == BarnOne)) && (ChDesc[ChCnt].Crate == PatZero) && (DNTSys)))
		{
		    ChMask[CrCnt]->PtrApp(new PwrReg(ChIntMask, ChCnt));
		    ChLimits[CrCnt]->PtrApp(new PwrReg(ChHiLim, ChCnt));
		    ChLimits[CrCnt]->PtrApp(new PwrReg(ChLoLim, ChCnt));
		}  //  if (ChDesc[ChCnt].Crate == (DCCrate)CrCnt)
	    }  //  for (ChCnt = 0; ChCnt < MaxCh; ChCnt++)

//	    ChLimits[CrCnt]->DumpIt();

	    memset(Buffer, (char)0, 32);
	    sprintf(Buffer,"CrateOSMask%s", EV_NS(DCCrateNames[CrCnt]));
            if (((DCCrate)CrCnt == UtilTHOne))
                CrateOSMask[CrCnt] = new PwrSubSys("Leak TH1", new PwrReg(CrOSMask, CrCnt));
            else if (((DCCrate)CrCnt == UtilTHTwo))
                CrateOSMask[CrCnt] = new PwrSubSys("Leak TH2", new PwrReg(CrOSMask, CrCnt));
            else
                CrateOSMask[CrCnt] = new PwrSubSys(Buffer, new PwrReg(CrOSMask, CrCnt));
            CrateOSMask[CrCnt]->TurnIt(On);

	    memset(Buffer, (char)0, 32);
	    sprintf(Buffer,"CrateTempMask%s", EV_NS(DCCrateNames[CrCnt]));
            if (((DCCrate)CrCnt == UtilTHOne))
                CrateTempMask[CrCnt] = new PwrSubSys("Leak TH1", new PwrReg(CrTempMask, CrCnt));
            else if (((DCCrate)CrCnt == UtilTHTwo))
                CrateTempMask[CrCnt] = new PwrSubSys("Leak TH2", new PwrReg(CrTempMask, CrCnt));
            else
                CrateTempMask[CrCnt] = new PwrSubSys(Buffer, new PwrReg(CrTempMask, CrCnt));
            CrateTempMask[CrCnt]->TurnIt(On);

	    memset(Buffer, (char)0, 32);
	    sprintf(Buffer,"CrateOSInt%s", EV_NS(DCCrateNames[CrCnt]));
            if (((DCCrate)CrCnt == UtilTHOne))
                CrateOSInt[CrCnt] = new PwrSubSys("Leak TH1", new PwrReg(CrOSInt, CrCnt));
            else if (((DCCrate)CrCnt == UtilTHTwo))
                CrateOSInt[CrCnt] = new PwrSubSys("Leak TH2", new PwrReg(CrOSInt, CrCnt));
            else
                CrateOSInt[CrCnt] = new PwrSubSys(Buffer, new PwrReg(CrOSInt, CrCnt));
            CrateOSInt[CrCnt]->TurnIt(Off);

	    memset(Buffer, (char)0, 32);
	    sprintf(Buffer,"CrateSwInt%s", EV_NS(DCCrateNames[CrCnt]));
	    CrateSwInt[CrCnt] = new PwrSubSys(Buffer, new PwrReg(CrSwInt, CrCnt));
	    CrateSwInt[CrCnt]->TurnIt(Off);

	    memset(Buffer, (char)0, 32);
	    sprintf(Buffer,"CrSwSt%s", EV_NS(DCCrateNames[CrCnt]));
	    CrSwSt[CrCnt] = new PwrSubSys(Buffer, new PwrReg(CrSwState, CrCnt));

	    memset(Buffer, (char)0, 32);
	    sprintf(Buffer,"CrateTempInt%s", EV_NS(DCCrateNames[CrCnt]));
            if (((DCCrate)CrCnt == UtilTHOne))
                CrateTempInt[CrCnt] = new PwrSubSys("Leak TH1", new PwrReg(CrTempInt, CrCnt));
            else if (((DCCrate)CrCnt == UtilTHTwo))
                CrateTempInt[CrCnt] = new PwrSubSys("Leak TH2", new PwrReg(CrTempInt, CrCnt));
            else
                CrateTempInt[CrCnt] = new PwrSubSys(Buffer, new PwrReg(CrTempInt, CrCnt));
            CrateTempInt[CrCnt]->TurnIt(Off);

	}  //  if (ProperDCCrate((DCCrate)CrCnt))
	else
	{
	    DCEnable[CrCnt]             = NULL;
	    ChMask[CrCnt]               = NULL;
	    ChLimits[CrCnt]             = NULL;
	    CrateSwInt[CrCnt]           = NULL;
	    CrateTempInt[CrCnt]         = NULL;
	    CrateOSInt[CrCnt]           = NULL;
	    CrateTempMask[CrCnt]        = NULL;
	    CrateOSMask[CrCnt]          = NULL;
	    CrateMargin[LOW][CrCnt]     = NULL;
	    CrateMargin[HIGH][CrCnt]    = NULL;
	    CrateMargin[NOMINAL][CrCnt] = NULL;
	}  //  if (ProperDCCrate((DCCrate)CrCnt))
    }  //  for (CrCnt = MinDCCrate; CrCnt < MaxDCCrate; CrCnt++)

    UpdateConfig();
    // Remove the configuring of APSBs until such time as HW Eng. can determine how to fix problem with monitoring them
    //ConfigAPSBs(AnaZero);
    //ConfigAPSBs(AnaOne);

    SysPwrState	= PwrState();

    AllChMask = new PwrSubSys("AllChMask");  //  Mask all channels -- will enable later matched with config & power
    AllChInt = new PwrSubSys("AllChInt");
    AllChLimits	= new PwrSubSys("AllChLimits");
    AllChMeas = new PwrSubSys("AllChMeas");

    for (ChCnt = 0; ChCnt < MaxCh; ChCnt++)
    {
	AllChMask->PtrApp(new PwrReg(ChIntMask, ChCnt));
	AllChInt->PtrApp(new PwrReg(ChInt, ChCnt));
	AllChLimits->PtrApp(new PwrReg(ChHiLim, ChCnt));
	AllChLimits->PtrApp(new PwrReg(ChLoLim, ChCnt));
	AllChMeas->PtrApp(new PwrReg(ChMeas, ChCnt));
        sprintf(ShPwrState->Channel[ChCnt].Name,"%s",EV_NS(ChDesc[ChCnt].Name));
        ShPwrState->Channel[ChCnt].InCrate = ChDesc[ChCnt].Crate;
        ShPwrState->Channel[ChCnt].Number = ChCnt;
    }  //  for (ChCnt = 0; ChCnt < MaxCh; ChCnt++)

    AllChLimits->TurnIt(On);
//    AllChLimits->DumpIt();
    AllChMask->TurnIt(On);
    AllChInt->TurnIt(Off);
    AllChMeas->TurnIt(Off);

    PwrSubSys * InitChAtten = new PwrSubSys(" InitChAtten");
    if (InitChAtten)
    {
	for (ChCnt = 0; ChCnt < 32; ChCnt++)
	    InitChAtten->PtrApp(new PwrReg(ChAtten, ChCnt));
	InitChAtten->TurnIt(On);
	delete(InitChAtten);
    }  //  if (InitChAtten)

    ConstChMask	  = new PwrSubSys("ConstChMask");
    ConstChInt	  = new PwrSubSys("ConstChInt");
    ConstChLimits = new PwrSubSys("ConstChLimits");
    for (int Cr = (int)MCBDOne; Cr < Spare; Cr++)
    {
	for (ChCnt = 0; ChCnt < MaxCh; ChCnt++)
	{
	    if (ChDesc[ChCnt].Crate == (DCCrate)Cr)
	    {
		ConstChMask->PtrApp(new PwrReg(ChIntMask, ChCnt));
		ConstChInt->PtrApp(new PwrReg(ChInt, ChCnt));
		ConstChLimits->PtrApp(new PwrReg(ChHiLim, ChCnt));
		ConstChLimits->PtrApp(new PwrReg(ChLoLim, ChCnt));
	    }  //  if (ChDesc[ChCnt].DCCrate == Cr)
	}  //  for (ChCnt = 0; ChCnt < MaxCh; ChCnt++)
    }  //  for (DCCrate Cr = MCBDOne; Cr < Spare; Cr++)
    ConstChInt->TurnIt(Off);
    ConstChMask->TurnIt(On);

    SetMaskingToNormal();

    ClkToggleBoggle(Off, 10);
    //    SetChMasks();
    //    SetIntMasks();
    //    ClrAllInt();
    if (!(OverrideHWLockPwr))
        OverrideHWLockPwr = (boolean)(!(NormalIntMasks));

    if (OverrideHWLockPwr)
        HWLockPwr = FALSE;
    else
        HWLockPwr = (boolean)(SysPwrState == Off);
    //    if (PwrShmDebug)
    //	DumpShmData();
    //    LogIt("Power Server is Ready!");
    return(OK);
}  //  boolean InitPowerServer()

//*****************************************************************************************************
boolean ReInitPowerServer(boolean DoSupplyMeasure);

void PowerDownServer()
{
   //  set power board in a good state regardless of when QUIT is signaled.
   if (PwrEmOffClear)  //  Use this as an indicator of a viable initialization
   {
      PwrClk->TurnIt(Off);
      PwrVMEIntMask->TurnIt(On);
      PwrEmOffMask->TurnIt(On);
      PwrMask->TurnIt(On);
      if (!ReInitPowerServer(FALSE))
	 LogIt("ReInit of Power Server Failed!", TRUE);
      //  set power board to be the main power control but ignore crate switch interrupts
      //  which ignores the interrupt signal when TH load boards are installed or removed.
      PwrVMEIntMask->TurnIt(On);
      PwrEmOffMask->TurnIt(On);
      SysPwrState = PwrState();
      SetChMasks();
      SetIntMasks();
      ClrAllInt();
      if (PwrCrSwMask)
	 PwrCrSwMask->TurnIt(On);
      if (SysPwrState == Off)
	 PwrTempMask->TurnIt(On);
      PwrEmOffMask->TurnIt(Off);
      PwrVMEIntMask->TurnIt(Off);
      PwrClk->TurnIt(On);
   }  //  if (PwrEmOffClear)

   //  remove from memory all that was allocated.
   if (PwrBdID)
      delete(PwrBdID);
   if (SysType)
      delete(SysType);
   if (PwrClk)
      delete(PwrClk);
   if (PwrMeasVal)
      delete(PwrMeasVal);
   if (PwrEmOffClear)
      delete(PwrEmOffClear);
   if (PwrEmOffHalt)
      delete(PwrEmOffHalt);
   if (PwrEmOffSend)
      delete(PwrEmOffSend);
   if (PwrOSInt)
      delete(PwrOSInt);
   if (PwrOSMask)
      delete(PwrOSMask);
   if (PwrTempInt)
      delete(PwrTempInt);
   if (PwrTempMask)
      delete(PwrTempMask);
   if (PwrIInt)
      delete(PwrIInt);
   if (PwrIMask)
      delete(PwrIMask);
   if (PwrVInt)
      delete(PwrVInt);
   if (PwrVMask)
      delete(PwrVMask);
   if (PwrCrSwInt)
      delete(PwrCrSwInt);
   if (PwrCrSwMask)
      delete(PwrCrSwMask);
   if (PwrSwInt)
      delete(PwrSwInt);
   if (PwrSwMask)
      delete(PwrSwMask);
   if (PwrEmOffMask)
      delete(PwrEmOffMask);
   if (PwrVMEIntMask)
      delete(PwrVMEIntMask);
   if (PwrInt)
      delete(PwrInt);
   if (PwrMask)
      delete(PwrMask);
   if (PwrEmOff)
      delete(PwrEmOff);
   if (PwrLightHorn)
      delete(PwrLightHorn);
   if (CrateSwState)
      delete(CrateSwState);
   int CrCnt;
   for (CrCnt = MinACCrate; CrCnt < MaxACCrate; CrCnt++)
   {
      if (ACEnable[CrCnt])
	 delete(ACEnable[CrCnt]);
   }  //  for (CrCnt = MinACCrate; CrCnt < MaxACCrate; CrCnt++)
   for (CrCnt = MinDCCrate; CrCnt < MaxDCCrate; CrCnt++)
   {
      if (DCEnable[CrCnt])
	 delete(DCEnable[CrCnt]);
      if (ChMask[CrCnt])
	 delete(ChMask[CrCnt]);
      if (ChLimits[CrCnt])
	 delete(ChLimits[CrCnt]);
      if (CrateSwInt[CrCnt])
	 delete(CrateSwInt[CrCnt]);
      if (CrSwSt[CrCnt])
	 delete(CrSwSt[CrCnt]);
      if (CrateTempInt[CrCnt])
	 delete(CrateTempInt[CrCnt]);
      if (CrateOSInt[CrCnt])
	 delete(CrateOSInt[CrCnt]);
      if (CrateTempMask[CrCnt])
	 delete(CrateTempMask[CrCnt]);
      if (CrateOSMask[CrCnt])
	 delete(CrateOSMask[CrCnt]);
      if (CrateMargin[LOW][CrCnt])
	 delete(CrateMargin[LOW][CrCnt]);
      if (CrateMargin[HIGH][CrCnt])
	 delete(CrateMargin[HIGH][CrCnt]);
      if (CrateMargin[NOMINAL][CrCnt])
	 delete(CrateMargin[NOMINAL][CrCnt]);
   }  //  for (CrCnt = MinDCCrate; CrCnt < MaxDCCrate; CrCnt++)
   if (AllChMask)
      delete(AllChMask);
   if (AllChInt)
      delete(AllChInt);
   if (AllChLimits)
      delete(AllChLimits);
   if (ConstChMask)
      delete(ConstChMask);
   if (ConstChInt)
      delete(ConstChInt);
   if (ConstChLimits)
      delete(ConstChLimits);
   if (AllChMeas)
      delete(AllChMeas);
}  //  void PowerDownServer()

//*****************************************************************************************************

void PwrCrUp(int32 What, int32 WhatMask, ACCrate Crate)
{
   if (HWLockPwr && PwrGuiConnected)
   {
      LogIt(TRUE, InterLockMsg, TRUE);
      return;
   }  //  if (HWLockPwr && PwrGuiConnected)
   ShPwrState->ActData |= ON;
   PwrMask->TurnIt(On);
   if (!ACCrateConfigured(Crate))
   {
      if (Crate == ACCrUnknown)
      {
	 char Buf[256];
	 memset(Buf, (char)0, 256);
	 if (What & UT1)
	 {
	    ShPwrState->ActData |= UT1;
	    sprintf(Buf, "Turning On Supply Monitoring for %s", EV_NS(DCEnable[UtilTHOne]->Name));
	    ShPwrState->DCCrate[UtilTHOne].DCEnState = ShPwrState->DCCrate[UtilTHOne].SwitchState;
	    // Until I figure out what to do with Utility Supplies
	    //                ChLimits[UtilTHOne]->TurnIt(On);
	 }  //  if (What & UT1)
	 if (What & UT2)
	 {
	    ShPwrState->ActData |= UT2;
	    sprintf(Buf, "Turning On Supply Monitoring for %s", EV_NS(DCEnable[UtilTHTwo]->Name));
	    ShPwrState->DCCrate[UtilTHTwo].DCEnState = ShPwrState->DCCrate[UtilTHTwo].SwitchState;
	    // Until I figure out what to do with Utility Supplies
	    //                ChLimits[UtilTHTwo]->TurnIt(On);
	 }  //  if (What & UT2)
	 LogIt(Buf);
	 SetChMasks();
      }  //  if (Crate == ACCrUnknown)
      return;
   }  //  if (!ACCrateConfigured(Crate))

   boolean ACOn;
   DCCrate CrCnt, CrBgn, CrEnd;
   int LShft;
   char ErrBuf[256];
   int32 ShftVal;

   memset(ErrBuf, (char)0, 256);
   if (DNTSys)
   {
      switch(Crate)
      {
	 case Analog:
	 ShftVal = AN0;
	 CrBgn = AnaZero;
	 CrEnd = AnaOne;
	 break;
	 case Barn:
	 ShftVal = BN0;
	 CrBgn = BarnZero;
	 CrEnd = BarnZero;
	 break;
	 case Pattern:
	 ShftVal = BN1;
	 CrBgn = BarnOne;
	 CrEnd = BarnOne;
	 break;
	 case Control:
	 ShftVal = BN2;
	 CrBgn = BarnTwo;
	 CrEnd = BarnTwo;
	 break;
	 case TH2Cooling:
	 ShftVal = BN3;
	 CrBgn = BarnThree;
	 CrEnd = BarnThree;
	 break;
	 case TestHead:
	 ShftVal = TH1;
	 CrBgn = THOne;
	 CrEnd = THTwo;
	 break;
	 case TH1Cooling:  //  Treat the DNT chiller as a crate using DCCrate ContZero for DNT chiller.
	 ShftVal = CT0;
	 CrBgn = ContZero;
	 CrEnd = ContZero;
	 break;
      }  //  switch(Crate)
   }  //  if (DNTSys)
   else
   {
      switch(Crate)
      {
	 case Analog:
	 ShftVal = AN0;
	 CrBgn = AnaZero;
	 CrEnd = AnaOne;
	 break;
	 case Barn:
	 ShftVal = BN0;
	 CrBgn = BarnZero;
	 CrEnd = BarnThree;
	 break;
	 case Pattern:
	 ShftVal = PT0;
	 CrBgn = PatZero;
	 CrEnd = PatOne;
	 break;
	 case Control:
	 ShftVal = CT0;
	 CrBgn = ContZero;
	 CrEnd = ContOne;
	 break;
	 case TestHead:
	 ShftVal = TH1;
	 CrBgn = THOne;
	 CrEnd = THTwo;
	 break;
      }  //  switch(Crate)
   }  //  if (DNTSys) else

   if (What & WhatMask)
   {
      for (LShft = 0, CrCnt = CrBgn; CrCnt <= CrEnd; LShft++, CrCnt = (DCCrate)(1 + CrCnt))
      {
	 ACOn = (boolean)ShPwrState->ACCrate[Crate].ACEnState;
	 if ((!DCCrateConfigured(CrCnt)) || ((D50Sys) && ((CrCnt == BarnOne) || (CrCnt == BarnThree))))
	    continue;
	 if (What & (ShftVal << LShft))
	    if ((ShPwrState->DCCrate[CrCnt].SwitchState == (int32)On) || (ConfigOverride))
	    {
	       if ((D50Sys) && ((CrCnt == BarnZero) || (CrCnt == BarnTwo)))
	       {
		  ShPwrState->ActData |= (ShftVal << LShft);
		  if (ShPwrState->DCCrate[CrCnt].SwitchState == (int32)On)
		  {
		     ShPwrState->ActData |= (ShftVal << (LShft + 1));
		  }  //  if (ShPwrState->DCCrate[CrCnt].SwitchState == (int32)On)
		  CrateOSMask[CrCnt]->TurnIt(On);
		  CrateOSMask[CrCnt + 1]->TurnIt(On);
		  CrateTempMask[CrCnt]->TurnIt(On);
		  CrateTempMask[CrCnt + 1]->TurnIt(On);
		  char Buf[256];
		  memset(Buf, (char)0, 256);
		  sprintf(Buf, "Turning On %s & %s", EV_NS(DCEnable[CrCnt]->Name), EV_NS(DCEnable[CrCnt + 1]->Name));
		  LogIt(Buf);
		  if ((!ACOn) && (!((UpFlow) && (Crate == Barn))))  // Normal
		     ACEnable[Crate]->TurnIt(On);
		  else if (UpFlow)  // for upflow
		  {
		     if (AllFanEnStatesOff())
			for (int ACSeqCnt = 0; ACSeqCnt < 3; ACSeqCnt++)  // AC power up same as original sequence
			{
			   ACCrate ACPwrSeq;
			   switch(ACSeqCnt)
			   {
			      case 0:
			      ACPwrSeq = Barn;
			      break;
			      case 1:
			      ACPwrSeq = Control;
			      break;
			      case 2:
			      ACPwrSeq = Analog;
			      break;
			   }  //  switch(ACSeqCnt)
			   if (ACEnable[ACPwrSeq])  // Ensure viable pointer
			   {
			      memset(Buf, '\0', 256);
			      sprintf(Buf, "--WARNING--  POWER ROUTINE OF UPFLOW  Turning On %s", EV_NS(ACEnable[ACPwrSeq]->Name));
			      LogIt(Buf);
			      ACEnable[ACPwrSeq]->TurnIt(On);
			   }  // if (ACEnable[ACPwrSeq])
			}  // for (int ACSeqCnt = 0; ACSeqCnt < 3; ACSeqCnt++)
		  }  // else if (UpFlow)
		  DCEnable[CrCnt]->TurnIt(On);
		  if (ShPwrState->DCCrate[CrCnt].SwitchState == (int32)On)
		     DCEnable[CrCnt + 1]->TurnIt(On);
		  PwrDly(CrateDelay[CrCnt][On]);
		  if (NormalIntMasks)
		  {
		     MaskCrateTempInt[CrCnt] = FALSE;
		     if (ShPwrState->DCCrate[CrCnt + 1].Configured)
			MaskCrateTempInt[CrCnt + 1] = FALSE;
		  }  //  if (NormalIntMasks)
		  SetChLimits(CrCnt,On);
		  if (ShPwrState->DCCrate[CrCnt].SwitchState == (int32)On)
		     SetChLimits((DCCrate)(CrCnt + 1),On);
		  SetChMasks(CrCnt);
		  if (ShPwrState->DCCrate[CrCnt].SwitchState == (int32)On)
		     SetChMasks((DCCrate)(CrCnt + 1));
		  ShPwrState->DCCrate[CrCnt].UtilEnState = 0;  //  No Error yet.
		  ShPwrState->DCCrate[CrCnt + 1].UtilEnState = 0;  //  No Error yet.
		  PassFail CrOne = Measure(CrCnt);
		  PassFail CrTwo = Pass;
		  if (ShPwrState->DCCrate[CrCnt].SwitchState == (int32)On)
		     CrTwo = Measure((DCCrate)(CrCnt + 1));
		  if ((CrOne == Fail) || (CrTwo == Fail))
		  {
		     memset(Buf, (char)0, 256);
		     if (!UpFlow)  // Normal
			sprintf(Buf, "%s %s or %s Channel Measurements Failed -- Turning Off %s & %s",
				EV_NS(PFErrNames[Fail]), EV_NS(DCEnable[CrCnt]->Name), EV_NS(DCEnable[CrCnt + 1]->Name),
				EV_NS(DCEnable[CrCnt]->Name), EV_NS(DCEnable[CrCnt + 1]->Name));
		     else  // for upflow
			sprintf(Buf, "%s %s or %s Channel Measurements Failed -- Powering whole system down",
				EV_NS(PFErrNames[Fail]),EV_NS(DCEnable[CrCnt]->Name), EV_NS(DCEnable[CrCnt + 1]->Name));
		     LogIt(TRUE, Buf, TRUE);
		     //PwrCrDown((What & (ShftVal << LShft)), (What & (ShftVal << LShft)), Crate);
		     PwrCrDown(What, WhatMask, Crate);
		     if (!UpFlow)  // Normal
		     {
			ACEnable[Crate]->TurnIt(Off);
			ShPwrState->DCCrate[CrCnt].UtilEnState = 1;  //  Has been error condition.
			if (ShPwrState->DCCrate[CrCnt].SwitchState == (int32)On)
			   ShPwrState->DCCrate[CrCnt + 1].UtilEnState = 1;  //  Has been error condition.
		     }  // if (!UpFlow)
		     else  // for upflow
		     {
			LogIt("--WARNING--  POWER ROUTINE OF UPFLOW");
			memset(ErrBuf, '\0', 256);
			sprintf(ErrBuf, "*** Powering whole system down!!! ***");
			LogIt(ErrBuf, TRUE);
			PwrSysDown(0x03FFF);
			for (int CrCnt = MinDCCrate; CrCnt < MaxDCCrate; CrCnt++)
			   if ((ProperDCCrate((DCCrate)CrCnt)) && (ShPwrState->DCCrate[CrCnt].Configured))
			      ShPwrState->DCCrate[CrCnt].UtilEnState = 1;  // A Global error condition
		     }  // if (!UpFlow) else
		     PwrSeqError = TRUE;
		     What = 0;
		  }  //  if ((CrOne == Fail) || (CrTwo == Fail))
	       }  //  if ((D50Sys) && ((CrCnt == BarnZero) || (CrCnt == BarnTwo)))
	       else
	       {
		  ShPwrState->ActData |= (ShftVal << LShft);
		  CrateOSMask[CrCnt]->TurnIt(On);
		  CrateTempMask[CrCnt]->TurnIt(On);
		  char Buf[256];
		  memset(Buf, (char)0, 256);
		  sprintf(Buf, "Turning On %s", EV_NS(DCEnable[CrCnt]->Name));
		  LogIt(Buf);
		  if (!DNTSys)
		  {
		     if ((!ACOn) && (!((UpFlow) && ((Crate == Control) || (Crate == Analog)))))  // Normal
			ACEnable[Crate]->TurnIt(On);
		     else if (UpFlow)  // for upflow
		     {
			if (AllFanEnStatesOff())
			   for (int ACSeqCnt = 0; ACSeqCnt < 3; ACSeqCnt++)  // AC power up same as original sequence
			   {
			      ACCrate ACPwrSeq;
			      switch(ACSeqCnt)
			      {
				 case 0:
				 ACPwrSeq = Barn;
				 break;
				 case 1:
				 ACPwrSeq = Control;
				 break;
				 case 2:
				 ACPwrSeq = Analog;
				 break;
			      }  //  switch(ACSeqCnt)

			      if (ACEnable[ACPwrSeq])  // Ensure viable pointer
			      {
				 memset(Buf, '\0', 256);
				 sprintf(Buf, "--WARNING--  POWER ROUTINE OF UPFLOW  Turning On %s", EV_NS(ACEnable[ACPwrSeq]->Name));
				 LogIt(Buf);
				 ACEnable[ACPwrSeq]->TurnIt(On);
			      }  // if (ACEnable[ACPwrSeq])
			   }  // for (int ACSeqCnt = 0; ACSeqCnt < 3; ACSeqCnt++)
		     }  // else if (UpFlow)
		  }  //  if (!DNTSys)
		  if (DNTSys)
		  {
		     if (!ACOn)
			ACEnable[Crate]->TurnIt(On);
		     if ((Crate == Barn) || (Crate == Pattern))
		     {
			CrateMargin[HIGH][CrCnt]->TurnIt(On);  //  Turn on 5V temperature circuit supply
			PwrDly(6.0);
			DCEnable[CrCnt]->TurnIt(On);
			PwrDly(1.0);
			CrateMargin[LOW][CrCnt]->TurnIt(On);  //  Turn on 3.3V supply
		     }  //  if ((Crate == Barn) || (Crate == Pattern))
		     else if (Crate == TestHead)
		     {
			ACEnable[WhichTHCCrate(CrCnt)]->TurnIt(On);
			PwrDly(1.0);
			DCEnable[CrCnt]->TurnIt(On);
		     }  //  if ((Crate == Barn) || (Crate == Pattern)) {} else if (Crate == TestHead)
		     else
		     {
			PwrDly(1.0);
			DCEnable[CrCnt]->TurnIt(On);
		     }  //  if ((Crate == Barn) || (Crate == Pattern)) {} else if (Crate == TestHead) {} else
		  }  //  if (DNTSys)
		  else
		  {
		     if (Crate == TestHead)
		     {
			if (WhichTHCCrate(CrCnt) == TH1Cooling)
			   ShPwrState->ActData |= T1C;
			else
			   ShPwrState->ActData |= T2C;
			ACEnable[WhichTHCCrate(CrCnt)]->TurnIt(On);
			PwrDly(1.0);
		     }  //  if (Crate == TestHead)
		     DCEnable[CrCnt]->TurnIt(On);
		  }  //  if (DNTSys) else
		  PwrDly(CrateDelay[CrCnt][On]);
		  if (NormalIntMasks)
		  {
                     if ((DNTSys) && (CrCnt == ContZero))
                        MaskCrateTempInt[CrCnt] = TRUE;
                     else
                        MaskCrateTempInt[CrCnt] = FALSE;
		     if (Crate == TestHead)
			MaskCrateOSInt[CrCnt] = FALSE;
		  }  //  if (NormalIntMasks)
//		  ChLimits[CrCnt]->DumpIt();
		  SetChLimits(CrCnt,On);
		  SetChMasks(CrCnt);
//		  ChLimits[CrCnt]->DumpIt();
		  ShPwrState->DCCrate[CrCnt].UtilEnState = 0;  //  No Error yet.
		  //if ((CrCnt == (int)AnaZero) || (CrCnt == (int)AnaOne))
		  //ConfigAPSBs((DCCrate)CrCnt);
		  if (Measure(CrCnt) == Fail)
		  {
		     memset(Buf, (char)0, 256);
		     if (!UpFlow)  // Normal
			sprintf(Buf, "%s %s Channel Measurements Failed -- Turning Off %s",
				EV_NS(PFErrNames[Fail]), EV_NS(DCEnable[CrCnt]->Name), EV_NS(DCEnable[CrCnt]->Name));
		     else  // for upflow
			sprintf(Buf, "%s %s Channel Measurements Failed -- Powering whole system down",
				EV_NS(PFErrNames[Fail]), EV_NS(DCEnable[CrCnt]->Name));
		     LogIt(TRUE, Buf, TRUE);
		     //PwrCrDown((What & (ShftVal << LShft)), (What & (ShftVal << LShft)), Crate);
		     PwrCrDown(What, WhatMask, Crate);
		     if (CrCnt == BarnOne)
			PwrCrDown(BN0, BN0, Barn);
		     if (!UpFlow)  // Normal
		     {
			ShPwrState->DCCrate[CrCnt].UtilEnState = 1;  //  Has been error condition.
			ACEnable[Crate]->TurnIt(Off);
		     }  // if (!UpFlow)
		     else  // for upflow
		     {
			LogIt("--WARNING--  POWER ROUTINE OF UPFLOW");
			memset(ErrBuf, '\0', 256);
			sprintf(ErrBuf, "*** Powering whole system down!!! ***");
			LogIt(ErrBuf, TRUE);
			PwrSysDown(0x03FFF);
			for (int CrCnt = MinDCCrate; CrCnt < MaxDCCrate; CrCnt++)
			   if ((ProperDCCrate((DCCrate)CrCnt)) && (ShPwrState->DCCrate[CrCnt].Configured))
			      ShPwrState->DCCrate[CrCnt].UtilEnState = 1;  // A Global error condition
		     }  // if (!UpFlow) else
		     PwrSeqError = TRUE;
		     What = 0;
		  }  //  if (Measure(CrCnt) == Fail)
	       }  //  if ((D50Sys) && ((CrCnt == BarnZero) || (CrCnt == BarnTwo))) else
	    }  //  if ((ShPwrState->DCCrate[CrCnt].SwitchState == (int32)On) || (ConfigOverride))
	    else
	    {
	       sprintf(ErrBuf, SwOffMsg, DCCrateNames[CrCnt]);
	       LogIt(TRUE, ErrBuf, TRUE);
	    }  //  if ((ShPwrState->DCCrate[CrCnt].SwitchState == (int32)On) || (ConfigOverride)) else
	 if (Crate == Pattern)
	 {
	    CrCnt = (DCCrate)(1 + CrCnt);
	    LShft++;
	 }
      }  //  for (LShft = 0, CrCnt = CrBgn; CrCnt <= CrEnd; LShft++, CrCnt++)
   }  //  if (What & WhatMask)
}  //  void PwrCrUp(int32 What, ACCrate Crate)

//*****************************************************************************************************

void PwrCrDown(int32 What, int32 WhatMask, ACCrate Crate)
{
   ShPwrState->ActData |= OFF;
   if (Crate == ACCrUnknown)
   {
      DCCrate DCr;
      if (What & UT1)
	 DCr = UtilTHOne;
      else if (What & UT2)
	 DCr = UtilTHTwo;
      else
	 DCr = DCCrUnknown;
      if (ProperDCCrate(DCr))
      {
	 char Buf[256];
	 memset(Buf, (char)0, 256);
	 sprintf(Buf, "Turning Off Supply Monitoring for %s", EV_NS(DCEnable[DCr]->Name));
	 LogIt(Buf);
	 ShPwrState->DCCrate[DCr].DCEnState = 0;
      }  //  if (ProperDCCrate(DCr))
      SetChMasks();
      return;
   }  //  if (Crate == ACCrUnknown)

   DCCrate CrCnt, CrBgn, CrEnd;
   int RShft;
   int32 ShftVal;

   PwrMask->TurnIt(On);
   if (DNTSys)
   {
      switch(Crate)
      {
	 case Analog:
	 ShftVal = AN1;
	 CrBgn = AnaOne;
	 CrEnd = AnaZero;
	 break;
	 case Barn:
	 ShftVal = BN0;
	 CrBgn = BarnZero;
	 CrEnd = BarnZero;
	 break;
	 case Pattern:
	 ShftVal = BN1;
	 CrBgn = BarnOne;
	 CrEnd = BarnOne;
	 break;
	 case Control:
	 ShftVal = BN2;
	 CrBgn = BarnTwo;
	 CrEnd = BarnTwo;
	 break;
	 case TH2Cooling:
	 ShftVal = BN3;
	 CrBgn = BarnThree;
	 CrEnd = BarnThree;
	 break;
	 case TH1Cooling:  //  DNT Chiller
	 ShftVal = CT0;
	 CrBgn = ContZero;
	 CrEnd = ContZero;
	 break;
	 case TestHead:
	 ShftVal = TH2;
	 CrBgn = THTwo;
	 CrEnd = THOne;
	 break;
      }  //  switch(Crate)
   }  //  if (DNTSys)
   else
   {
      switch(Crate)
      {
	 case Analog:
	 ShftVal = AN1;
	 CrBgn = AnaOne;
	 CrEnd = AnaZero;
	 break;
	 case Barn:
	 ShftVal = BN3;
	 CrBgn = BarnThree;
	 CrEnd = BarnZero;
	 break;
	 case Pattern:
	 ShftVal = PT1;
	 CrBgn = PatOne;
	 CrEnd = PatZero;
	 break;
	 case Control:
	 ShftVal = CT1;
	 CrBgn = ContOne;
	 CrEnd = ContZero;
	 break;
	 case TestHead:
	 ShftVal = TH2;
	 CrBgn = THTwo;
	 CrEnd = THOne;
	 break;
      }  //  switch(Crate)
   }  //  if (DNTSys)

   if (What & WhatMask)
   {
      for (RShft = 0, CrCnt = CrBgn; CrCnt >= CrEnd; RShft++, CrCnt = (DCCrate)(CrCnt - 1))
      {
	 if ((!ProperDCCrate(CrCnt)) || ((D50Sys) && ((CrCnt == BarnOne) || (CrCnt == BarnThree))) ||
	     (ShPwrState->DCCrate[CrCnt].DCEnState == (int32)Off))
	    continue;
	 if (What & (ShftVal >> RShft))
	 {
	    if ((D50Sys) && ((CrCnt == BarnZero) || (CrCnt == BarnTwo)))
	    {
	       ShPwrState->ActData |= (ShftVal >> RShft);
	       if (ShPwrState->DCCrate[CrCnt + 1].Configured)
		  ShPwrState->ActData |= (ShftVal >> (RShft - 1));
	       CrateOSMask[CrCnt]->TurnIt(On);
	       CrateOSMask[CrCnt + 1]->TurnIt(On);
	       CrateTempMask[CrCnt]->TurnIt(On);
	       CrateTempMask[CrCnt + 1]->TurnIt(On);
	       char Buf[256];
	       memset(Buf, (char)0, 256);
	       sprintf(Buf, "Turning Off %s & %s", EV_NS(DCEnable[CrCnt]->Name),  EV_NS(DCEnable[CrCnt + 1]->Name));
	       LogIt(Buf);
	       DCEnable[CrCnt]->TurnIt(Off);
	       DCEnable[CrCnt + 1]->TurnIt(Off);
	       PwrDly(CrateDelay[CrCnt][Off]);
	       if (NormalIntMasks)
	       {
		  MaskCrateTempInt[CrCnt] = TRUE;
		  MaskCrateOSInt[CrCnt]   = TRUE;
		  MaskCrateTempInt[CrCnt + 1] = TRUE;
		  MaskCrateOSInt[CrCnt + 1]   = TRUE;
	       }  //  if (NormalIntMasks)
	       SetChLimits(CrCnt,Off);
	       SetChLimits((DCCrate)(CrCnt + 1),Off);
	       ShPwrState->DCCrate[CrCnt].UtilEnState = 0;  //  No Error yet.
	       ShPwrState->DCCrate[CrCnt + 1].UtilEnState = 0;  //  No Error yet.
	       PassFail CrOne = Measure(CrCnt);
	       PassFail CrTwo = Pass;
	       if (ShPwrState->DCCrate[CrCnt + 1].Configured)
		  CrTwo = Measure((DCCrate)(CrCnt + 1));
	       if ((CrOne == Fail) || (CrTwo == Fail))
	       {
		  LogIt(TRUE, "Crate Channel Measurements Failed", TRUE);
		  ACEnable[Crate]->TurnIt(Off);
		  ShPwrState->DCCrate[CrCnt].UtilEnState = 1;  //  Has been error
		  if (ShPwrState->DCCrate[CrCnt + 1].Configured)
		     ShPwrState->DCCrate[CrCnt + 1].UtilEnState = 1;  //  Has been error
	       }  //  if ((CrOne == Fail) || (CrTwo == Fail))
	    }  //  if ((D50Sys) && ((CrCnt == BarnZero) || (CrCnt == BarnTwo)))
	    else
	    {
	       ShPwrState->ActData |= (ShftVal >> RShft);
	       CrateOSMask[CrCnt]->TurnIt(On);
	       CrateTempMask[CrCnt]->TurnIt(On);
	       char Buf[256];
	       memset(Buf, (char)0, 256);
	       sprintf(Buf, "Turning Off %s", EV_NS(DCEnable[CrCnt]->Name));
	       LogIt(Buf);
	       if (!DNTSys)
	       {
		  DCEnable[CrCnt]->TurnIt(Off);
		  if (Crate == TestHead)
		  {
		     if (WhichTHCCrate(CrCnt) == TH1Cooling)
			ShPwrState->ActData |= T1C;
		     else
			ShPwrState->ActData |= T2C;
		     ACEnable[WhichTHCCrate(CrCnt)]->TurnIt(Off);
		  }  //  if (Crate == TestHead)
	       }  //  if (!DNTSys)
	       if (DNTSys)
	       {
		  if ((Crate == Barn) || (Crate == Pattern))  //  Barn0 || Barn1
		  {
		     CrateMargin[LOW][CrCnt]->TurnIt(Off);  // Turn off 3.3V Supply
		     PwrDly(1.0);
		     DCEnable[CrCnt]->TurnIt(Off);
		     PwrDly(6.0);
		     CrateMargin[HIGH][CrCnt]->TurnIt(Off);  // Turn off 5V Temperature Supply
//		     ACEnable[Crate]->TurnIt(Off);  //  This line should be deleted when the 15V supplies work properly
		  }  //  if ((Crate == Barn) || (Crate == Pattern))
		  else if ((Crate == TestHead) || (Crate == TH1Cooling))  //  TH || Chiller
		  {
		     DCEnable[CrCnt]->TurnIt(Off);
		     PwrDly(1.0);
		     ACEnable[WhichTHCCrate(CrCnt)]->TurnIt(Off);
		  }  //  else if ((Crate == TestHead) || (Crate == TH1Cooling))
		  else
		  {
		     DCEnable[CrCnt]->TurnIt(Off);
		  }  //  else
               }  //  if (DNTSys)
	       PwrDly(CrateDelay[CrCnt][Off]);
	       if (NormalIntMasks)
	       {
		  MaskCrateTempInt[CrCnt] = TRUE;
		  MaskCrateOSInt[CrCnt]   = TRUE;
	       }  //  if (NormalIntMasks)
	       SetChLimits(CrCnt,Off);
	       ShPwrState->DCCrate[CrCnt].UtilEnState = 0;  //  No Error yet.
	       if (Measure(CrCnt) == Fail)
	       {
		  LogIt(TRUE, "Crate Channel Measurements Failed", TRUE);
		  ACEnable[Crate]->TurnIt(Off);
		  ShPwrState->DCCrate[CrCnt].UtilEnState = 1;  //  Has been error
	       }  //  if (Measure(CrCnt) == Fail)
	    }  //  if ((D50Sys) && ((CrCnt == BarnZero) || (CrCnt == BarnTwo))) else
	 }  //  if (What & (ShftVal >> RShft))
	 if (Crate == Pattern)
	 {
	    CrCnt = (DCCrate)(CrCnt - 1);
	    RShft++;
	 }  //  if (Crate == Pattern)
      }  //  for (RShft = 0, CrCnt = CrBgn; CrCnt >= CrEnd; RShft++, CrCnt--)
   }  //  if (What & WhatMask)
}  //  void PwrCrDown(int32 What, ACCrate Crate)

//*****************************************************************************************************

void PwrTHCUp(int32 What)
{
    ShPwrState->Action |= CycPwr;
    ShPwrState->ActData |= ON;
    char Buf[256];

    if (What & T1C)
    {
        memset(Buf, (char)0, 256);
        sprintf(Buf, "Turning On %s", EV_NS(ACCrateNames[THOne]));
        LogIt(Buf);
        ShPwrState->ActData |= T1C;
        ACEnable[TH1Cooling]->TurnIt(On);
        if (DNTSys)
            ACEnable[Control]->TurnIt(On);
        PwrDly(CrateDelay[THOne][On]);
        SetChLimits(THOne, On, What);
        SetChMasks(THOne, What, Off);
        if (Measure(THOne, What) == Fail)
            LogIt("Crate Channel Measurements Failed", TRUE);
        SetChMasks(THOne, What, On);
    }

    if (What & T2C)
    {
        memset(Buf, (char)0, 256);
        sprintf(Buf, "Turning On %s", EV_NS(ACCrateNames[THTwo]));
        LogIt(Buf);
        ShPwrState->ActData |= T2C;
        if (DNTSys)
            ACEnable[TH1Cooling]->TurnIt(On);
        ACEnable[TH2Cooling]->TurnIt(On);
        PwrDly(CrateDelay[THTwo][On]);
        SetChLimits(THTwo, On, What);
        SetChMasks(THTwo, What, Off);
        if (Measure(THTwo, What) == Fail)
            LogIt("Crate Channel Measurements Failed", TRUE);
        SetChMasks(THTwo, What, On);
    }
}

//*****************************************************************************************************

void PwrTHCDown(int32 What)
{
    ShPwrState->Action |= CycPwr;
    ShPwrState->ActData |= OFF;
    char Buf[256];

    if (What & T1C)
    {
        memset(Buf, (char)0, 256);
        sprintf(Buf, "Turning Off %s", EV_NS(ACCrateNames[THOne]));
        LogIt(Buf);
        ShPwrState->ActData |= T1C;
        if (DNTSys)
            ACEnable[Control]->TurnIt(Off);
        ACEnable[TH1Cooling]->TurnIt(Off);
        PwrDly(CrateDelay[THOne][Off]);
        SetChLimits(THOne, Off, What);
        SetChMasks(THOne, What, Off);
        if (Measure(THOne, What) == Fail)
            LogIt("Crate Channel Measurements Failed", TRUE);
        SetChMasks(THOne, What, On);
    }

    if (What & T2C)
    {
        memset(Buf, (char)0, 256);
        sprintf(Buf, "Turning Off %s", EV_NS(ACCrateNames[THTwo]));
        LogIt(Buf);
        ShPwrState->ActData |= T2C;
        ACEnable[TH2Cooling]->TurnIt(Off);
        if (DNTSys)
            ACEnable[TH1Cooling]->TurnIt(Off);
        PwrDly(CrateDelay[THTwo][Off]);
        SetChLimits(THTwo, Off, What);
        SetChMasks(THTwo, What, Off);
        if (Measure(THTwo, What) == Fail)
            LogIt("Crate Channel Measurements Failed", TRUE);
        SetChMasks(THTwo, What, On);
    }
}

//*****************************************************************************************************

void MeasTHC(int32 What)
{
    ShPwrState->Action |= Meas;
    char Buf[256];

    if (What & T1C)
    {
        memset(Buf, (char)0, 256);
        sprintf(Buf, "Measuring %s", EV_NS(ACCrateNames[THOne]));
        LogIt(Buf);
        ShPwrState->ActData |= T1C;
        SetChMasks(THOne, What, Off);
        if (Measure(THOne, What) == Fail)
            LogIt("Crate Channel Measurements Failed", TRUE);
        SetChMasks(THOne, What, On);
    }

    if (What & T2C)
    {
        memset(Buf, (char)0, 256);
        sprintf(Buf, "Measuring %s", EV_NS(ACCrateNames[THTwo]));
        LogIt(Buf);
        ShPwrState->ActData |= T2C;
        SetChMasks(THTwo, What, Off);
        if (Measure(THTwo, What) == Fail)
            LogIt("Crate Channel Measurements Failed", TRUE);
        SetChMasks(THTwo, What, On);
    }
}

//*****************************************************************************************************

void MeasCrates(int32 What)
{
    ShPwrState->Action |= Meas;
    char Buf[256];

    for (DCCrate Cr = AnaZero; Cr <= THBoth; Cr = (DCCrate)(Cr + 1))
    {
        if (What & (1 << (int)Cr))
        {
            memset(Buf, (char)0, 256);
            sprintf(Buf, "Measuring %s Supplies", EV_NS(DCCrateNames[Cr]));
            LogIt(Buf);
            ShPwrState->ActData |= (1 << (int)Cr);
            SetChLimits(Cr, (OnOffData)ShPwrState->DCCrate[Cr].DCEnState);
            SetChMasks(Cr, Off);
            if (Measure(Cr) == Fail)
                LogIt("Crate Channel Measurements Failed", TRUE);
            SetChMasks(Cr, On);
        }
    }
}

//*****************************************************************************************************

void PwrSysUp(int32 What)
{
   char ErrBuf[256];

   PwrEmOffClear->TurnIt(On);
   PwrSeqError = FALSE;
   PwrMask->TurnIt(On);
   {
      for (int CrCnt = MinDCCrate; CrCnt < MaxDCCrate; CrCnt++)
	 if (ProperDCCrate((DCCrate)CrCnt))
	    ShPwrState->DCCrate[CrCnt].UtilEnState = 0;  // No Error State Yet
   }
   if ((Read(CrateTempInt[UtilTHOne]->First)) && (DCCrateConfigured(THOne)))  // Leak interrupt detected TH 1
   {
      LogIt(TRUE, "System TH1 Leak Interrupt", TRUE);
      CrateTempInt[UtilTHOne]->TurnIt(Off);
      memset(ErrBuf, (char)0, 256);
      sprintf(ErrBuf, "*** %s has a Leak Interrupt ***", EV_NS(CrateTempInt[THOne]->Name));
      LogIt(ErrBuf, TRUE);
      PwrSysDown(0x03FFF);
      PwrLightHorn->TurnIt(Off);  //  Turn on the light and horn.
      return;
   }
   else if ((Read(CrateTempInt[UtilTHTwo]->First)) && (DCCrateConfigured(THTwo)))  // Leak interrupt detected TH 2
   {
      LogIt(TRUE, "System TH2 Leak Interrupt", TRUE);
      CrateTempInt[UtilTHTwo]->TurnIt(Off);
      memset(ErrBuf, (char)0, 256);
      sprintf(ErrBuf, "*** %s has a Leak Interrupt ***", EV_NS(CrateTempInt[THTwo]->Name));
      LogIt(ErrBuf, TRUE);
      PwrSysDown(0x03FFF);
      PwrLightHorn->TurnIt(Off);  //  Turn on the light and horn.
      return;
   }
   if (HWLockPwr && PwrGuiConnected)
   {
      LogIt(TRUE, InterLockMsg);
      return;
   }  //  if (HWLockPwr && PwrGuiConnected)

   PwrLightHorn->TurnIt(On);  //  Turn off the light and horn.
   ShPwrState->Action |= CycPwr;

   UpdateConfig();

   int MaxSeq;
   if (DNTSys)
      MaxSeq = 4;
   else
      MaxSeq = 5;
   for (int SeqCnt = 0; SeqCnt < MaxSeq; SeqCnt++)  // Init Seq Array
   {
      ACCrate PwrSeq;
      switch(SeqCnt)
      {
	 case 0:
	 if (D50Sys || DNTSys)
	    PwrSeq = Barn;
	 else
	    PwrSeq = Analog;
	 break;
	 case 1:
	 if (DNTSys)
	    PwrSeq = Pattern;
	 else
	    PwrSeq = Control;
	 break;
	 case 2:
	 if (DNTSys)
	    PwrSeq = Analog;
	 else if (D50Sys)
	    PwrSeq = Analog;
	 else
	    PwrSeq = Pattern;
	 break;
	 case 3:
	 if (DNTSys)
	    PwrSeq = TestHead;
	 else if (D50Sys)
	    PwrSeq = TestHead;
	 else
	    PwrSeq = Barn;
	 break;
	 case 4:
	 if (D50Sys)
	    PwrSeq = Pattern;
	 else
	    PwrSeq = TestHead;
	 break;
	 case 5:
	 PwrSeq = TestHead;
	 break;
      }  //  switch(SeqCnt)

      if (!ProperACCrate(PwrSeq))
	 continue;

      if (D50Sys)
      {
	 if (What & BN1)
	    What |= BN0;
	 if (What & BN3)
	    What |= BN2;
      }  //  if (D50Sys)

      int32 WhatCrMask;
      switch(PwrSeq)
      {
	 case Analog:
	 WhatCrMask = AN0 | AN1; 
	 break;
	 case Barn:
	 if (DNTSys)
	    WhatCrMask = BN0;
	 else if (D50Sys)
	    WhatCrMask = BN0 | BN2;
	 else
	    WhatCrMask = BN0 | BN1 | BN2 | BN3;
	 break;
	 case Pattern:
	 if (DNTSys)
	    WhatCrMask = BN1;
	 else
	    WhatCrMask = PT0 | PT1; 
	 break;
	 case Control:
	 WhatCrMask = CT0 | CT1; 
	 break;
	 case TestHead:
	 WhatCrMask = TH1 | TH2; 
	 break;
	 default:
	 WhatCrMask = 0; 
      }  //  switch(PwrSeq)

      if (PwrSeq == TestHead)         /* enable Open Slot interupt for following test */
      {
	 PwrOSInt->TurnIt(Off);      /* clear previous interupt */
	 PwrOSMask->TurnIt(Off);
	 if (DCCrateConfigured(THOne)) {
	    CrateOSInt[THOne]->TurnIt(Off);         /* clear previous interupt */
	    CrateOSMask[THOne]->TurnIt(Off);
	 }
	 if (DCCrateConfigured(THTwo)) {
	    CrateOSInt[THTwo]->TurnIt(Off);         /* clear previous interupt */
	    CrateOSMask[THTwo]->TurnIt(Off);
	 }
      }

      if ((PwrSeq == TestHead) && (What & (TH1 | TH2) & WhatCrMask) && (Read(PwrOSInt->First)))
      {
	 LogIt(TRUE, "There is an Open Slot Alarm, cannot power up the Test Head(s)!", TRUE);
	 if ((Read(CrateOSInt[THOne]->First)) && DCCrateConfigured(THOne))
	 {
	    ShPwrState->DCCrate[THOne].UtilEnState = 1;  //  Has been error
	    LogIt("There is an Open Slot Alarm on Test Head One!", TRUE);
	 }
	 if ((Read(CrateOSInt[THTwo]->First)) && DCCrateConfigured(THTwo))
	 {
	    ShPwrState->DCCrate[THTwo].UtilEnState = 1;  //  Has been error
	    LogIt("There is an Open Slot Alarm on Test Head Two!", TRUE);
	 }
	 ACEnable[TestHead]->TurnIt(Off);  //  Done to ensure code meets Hitachi requirements
	 if (DNTSys)
	 {
	    ACEnable[ContZero]->TurnIt(Off);  //  Redundant but it does not hurt to be safe
	    ACEnable[TH2Cooling]->TurnIt(Off);  //  Redundant but it does not hurt to be safe
	 }  //  if (DNTSys)
	 else
	 {
	    ACEnable[TH1Cooling]->TurnIt(Off);  //  Redundant but it does not hurt to be safe
	    ACEnable[TH2Cooling]->TurnIt(Off);  //  Redundant but it does not hurt to be safe
	 }  //  if (DNTSys) else
      }  //  if ((PwrSeq == TestHead) && (What & (TH1 | TH2) & WhatCrMask) && (Read(PwrOSInt->First)))
      else if (DNTSys)
      {
	 if ((What & (BN0 | BN1 | BN2 | BN3 | TH1 | TH2)) && (!PwrSeqError) && (!(ShPwrState->ACCrate[TH1Cooling].ACEnState)))
	    PwrCrUp(CT0, CT0, TH1Cooling);   //  Turn the DNT chiller on before Barns or THs
	 if ((What & WhatCrMask) && (!PwrSeqError))
	    PwrCrUp(What, WhatCrMask, PwrSeq);
      }  //  else if (DNTSys)
      else if ((What & WhatCrMask) && (!PwrSeqError))
	 PwrCrUp(What, WhatCrMask, PwrSeq);
   }  //  for (SeqCnt = MinACCrate; SeqCnt < MaxACCrate; SeqCnt++)

   if ((DNTSys) && ((ShPwrState->DCCrate[BarnZero].DCEnState == (int32)Off) && (ShPwrState->DCCrate[BarnOne].DCEnState == (int32)Off)
		    && (ShPwrState->DCCrate[THOne].DCEnState == (int32)Off) && (ShPwrState->DCCrate[THTwo].DCEnState == (int32)Off)))
      PwrCrDown(CT0, CT0, TH1Cooling);  //  check to ensure chiller is off in case the power up sequence had a problem

   if (AllDCEnStatesOff())
      for (int CrCnt = MinACCrate; CrCnt < MaxACCrate; CrCnt++)
	 if (ACEnable[CrCnt])  // Ensure viable pointer
	 {
	    char Buf[256];
	    memset(Buf, (char)0, 256);
	    sprintf(Buf, "Turning Off %s", EV_NS(ACEnable[CrCnt]->Name));
	    LogIt(Buf);
	    ACEnable[CrCnt]->TurnIt(Off);
	 }  //  if (ACEnable[CrCnt])
}  //  void PwrSysUp(int32 What)

//*****************************************************************************************************

void PwrSysDown(int32 What)
{
   ShPwrState->Action |= CycPwr;

   PwrEmOffClear->TurnIt(On);
   PwrMask->TurnIt(On);
   PwrLightHorn->TurnIt(On);  //  Turn off the light and horn.
   int MaxSeq;
   if (DNTSys)
      MaxSeq = 4;
   else
      MaxSeq = 5;
   for (int SeqCnt = 0; SeqCnt < MaxSeq; SeqCnt++)  // Init Seq Array
   {
      ACCrate PwrSeq;
      switch(SeqCnt)
      {
	 case 0:
	 if (D50Sys)
	    PwrSeq = Pattern;
	 else
	    PwrSeq = TestHead;
	 break;
	 case 1:
	 if (DNTSys)
	    PwrSeq = Analog;
	 else if (D50Sys)
	    PwrSeq = TestHead;
	 else
	    PwrSeq = Barn;
	 break;
	 case 2:
	 if (D50Sys)
	    PwrSeq = Analog;
	 else
	    PwrSeq = Pattern;
	 break;
	 case 3:
	 if (DNTSys)
	    PwrSeq = Barn;
	 else
	    PwrSeq = Control;
	 break;
	 case 4:
	 if (D50Sys)
	    PwrSeq = Barn;
	 else
	    PwrSeq = Analog; 
	 break;
      }  //  switch(SeqCnt)

      if (!ProperACCrate(PwrSeq))
	 continue;

      if (D50Sys)
      {
	 if (What & BN1)
	    What |= BN0;
	 if (What & BN3)
	    What |= BN2;
      }  //  if (D50Sys)

      int32 WhatCrMask;
      switch(PwrSeq)
      {
	 case Analog:
	 WhatCrMask = AN0 | AN1; 
	 break;
	 case Barn:
	 if (DNTSys)
	    WhatCrMask = BN0;
	 else if (D50Sys)
	    WhatCrMask = BN0 | BN2;
	 else
	    WhatCrMask = BN0 | BN1 | BN2 | BN3;
	 break;
	 case Pattern:
	 if (DNTSys)
	    WhatCrMask = BN1;
	 else 
	    WhatCrMask = PT0 | PT1; 
	 break;
	 case Control:
	 if (DNTSys)
	    WhatCrMask = BN2;
	 else 
	    WhatCrMask = CT0 | CT1; 
	 break;
	 case TestHead:
	 WhatCrMask = TH1 | TH2; 
	 break;
	 case TH2Cooling:
	 WhatCrMask = BN3;
	 break;
	 default:
	 WhatCrMask = 0; 
      }  //  switch(PwrSeq)

      if (What & WhatCrMask)
	 PwrCrDown(What, WhatCrMask, PwrSeq);
      if ((DNTSys) && ((ShPwrState->DCCrate[BarnZero].DCEnState == (int32)Off) && (ShPwrState->DCCrate[BarnOne].DCEnState == (int32)Off)
		       && (ShPwrState->DCCrate[THOne].DCEnState == (int32)Off) && (ShPwrState->DCCrate[THTwo].DCEnState == (int32)Off)))
	 PwrCrDown(CT0, CT0, TH1Cooling);
   }  //  for (SeqCnt = MinACCrate; SeqCnt < MaxACCrate; SeqCnt++)

   if (AllDCEnStatesOff())
      for (int CrCnt = MinACCrate; CrCnt < MaxACCrate; CrCnt++)
	 if (ACEnable[CrCnt])  // Ensure viable pointer
	 {
	    char Buf[256];
	    memset(Buf, (char)0, 256);
	    sprintf(Buf, "Turning Off %s", EV_NS(ACEnable[CrCnt]->Name));
	    LogIt(Buf);
	    ACEnable[CrCnt]->TurnIt(Off);
	 }  //  if (ACEnable[CrCnt])

}  //  void PwrSysDown(int32 What)

//*****************************************************************************************************

void DumpShmData()
{
    char Buf[256];

    LogIt("\n");
    LogIt("*******************************************************");
    LogIt("*******************************************************");
    LogIt("**  Status of Power Control Shared Memory            **");
    LogIt("*******************************************************");
    LogIt("*******************************************************");
    LogIt("\n");
    sprintf(Buf, "ShPwrState->PwrBdID.Value = 0x%08X;",ShPwrState->PwrBdID.Value);
    LogIt(Buf);
    sprintf(Buf, "ShPwrState->SysIntStatus.Value = 0x%08X;",ShPwrState->SysIntStatus.Value);
    LogIt(Buf);
    sprintf(Buf, "ShPwrState->ClockState.Value = 0x%08X;",ShPwrState->ClockState.Value);
    LogIt(Buf);
    sprintf(Buf, "ShPwrState->SysID.Value = 0x%08X;",ShPwrState->SysID.Value);
    LogIt(Buf);
    sprintf(Buf, "ShPwrState->SysIntMasks.Value = 0x%08X;",ShPwrState->SysIntMasks.Value);
    LogIt(Buf);
    sprintf(Buf, "ShPwrState->EmergencyOff = 0x%08X;",ShPwrState->EmergencyOff);
    LogIt(Buf);
    sprintf(Buf, "ShPwrState->UsrPwrData = 0x%08X;",ShPwrState->UsrPwrData);
    LogIt(Buf);
    sprintf(Buf, "ShPwrState->Action = 0x%08X;",ShPwrState->Action);
    LogIt(Buf);
    sprintf(Buf, "ShPwrState->ActData = 0x%08X;",ShPwrState->ActData);
    LogIt(Buf);
    LogIt("\n");
    for (int DCrCnt = AnaZero; DCrCnt <= THTwo; DCrCnt++)
    {
	sprintf(Buf, "ShPwrState->DCCrate[%s].IntMasks = 0x%08X;", EV_NS(DCCrateNames[DCrCnt]),ShPwrState->DCCrate[DCrCnt].IntMasks);
        LogIt(Buf);
	sprintf(Buf, "ShPwrState->DCCrate[%s].Configured = 0x%08X;", EV_NS(DCCrateNames[DCrCnt]),ShPwrState->DCCrate[DCrCnt].Configured);
        LogIt(Buf);
	sprintf(Buf, "ShPwrState->DCCrate[%s].Margin = 0x%08X;", EV_NS(DCCrateNames[DCrCnt]),ShPwrState->DCCrate[DCrCnt].Margin);
        LogIt(Buf);
	sprintf(Buf, "ShPwrState->DCCrate[%s].IntStatus = 0x%08X;", EV_NS(DCCrateNames[DCrCnt]),ShPwrState->DCCrate[DCrCnt].IntStatus);
        LogIt(Buf);
	sprintf(Buf, "ShPwrState->DCCrate[%s].SwitchState = 0x%08X;", EV_NS(DCCrateNames[DCrCnt]),ShPwrState->DCCrate[DCrCnt].SwitchState);
        LogIt(Buf);
	sprintf(Buf, "ShPwrState->DCCrate[%s].IntRef = 0x%08X;", EV_NS(DCCrateNames[DCrCnt]),ShPwrState->DCCrate[DCrCnt].IntRef);
        LogIt(Buf);
	sprintf(Buf, "ShPwrState->DCCrate[%s].DCEnState = 0x%08X;", EV_NS(DCCrateNames[DCrCnt]),ShPwrState->DCCrate[DCrCnt].DCEnState);
        LogIt(Buf);
	sprintf(Buf, "ShPwrState->DCCrate[%s].DigEnState = 0x%08X;", EV_NS(DCCrateNames[DCrCnt]),ShPwrState->DCCrate[DCrCnt].DigEnState);
        LogIt(Buf);
	sprintf(Buf, "ShPwrState->DCCrate[%s].AnaEnState = 0x%08X;", EV_NS(DCCrateNames[DCrCnt]),ShPwrState->DCCrate[DCrCnt].AnaEnState);
        LogIt(Buf);
	sprintf(Buf, "ShPwrState->DCCrate[%s].UtilEnState = 0x%08X;", EV_NS(DCCrateNames[DCrCnt]),ShPwrState->DCCrate[DCrCnt].UtilEnState);
        LogIt(Buf);
        LogIt("\n");
    }  //  for (DCCrate DCrCnt = AnaZero; DCrCnt <= THTwo; DCrCnt++)
    LogIt("\n");
    for (int ACrCnt = Analog; ACrCnt <= TH2Cooling; ACrCnt++)
    {
	sprintf(Buf, "ShPwrState->ACCrate[%s].Configured = 0x%08X;", EV_NS(ACCrateNames[ACrCnt]),ShPwrState->ACCrate[ACrCnt].Configured);
        LogIt(Buf);
	sprintf(Buf, "ShPwrState->ACCrate[%s].ACEnState = 0x%08X;", EV_NS(ACCrateNames[ACrCnt]),ShPwrState->ACCrate[ACrCnt].ACEnState);
        LogIt(Buf);
        LogIt("\n");
    }  //  for (ACCrate ACrCnt = Analog; ACrCnt <= TH2Cooling; ACrCnt++)
    LogIt("\n");
}  //  void DumpShmData()

//*****************************************************************************************************

void InterruptHandler()
{
   char MsgBuf[256];

   PwrMask->TurnIt(On);
   PwrEmOffHalt->TurnIt(On);
   //int RdCnt = 0;
   //while (((Read(PwrEmOffClear->First) & 1) == 0) && (RdCnt < 5))  // Doing this loop as per Power Board description of EMG_OFF register
   //{
   //	sleep(1);
   //   RdCnt += 1;
   //}  //  (((Read(PwrEmOffClear->First) & 1) == 0) || (RdCnt < 5))
   PwrEmOffClear->TurnIt(On);
   PwrEmOffHalt->TurnIt(Off);

   if (InterruptDebug)
   {
      LogIt("\n");
      LogIt("#### Interrupt Handler:  Start ####");
      sprintf(MsgBuf, "Read Reg(SysMask) = 0x%08X;",Read(PwrMask->First));
      LogIt(MsgBuf);
      sprintf(MsgBuf, "Read Reg(SysInt) = 0x%08X;",Read(PwrInt->First));
      LogIt(MsgBuf);
   }  //  if (InterruptDebug)

   {
      for (int CrCnt = MinDCCrate; CrCnt < MaxDCCrate; CrCnt++)
	 if (ProperDCCrate((DCCrate)CrCnt))
	 {
	    ShPwrState->DCCrate[CrCnt].UtilEnState = 0;  // No Error State Yet
	 }  //  if (ProperDCCrate((DCCrate)CrCnt))
      int SlpCnt = 0;
      while ((ShPwrState->UsrPwrData & ApiMsgType) && (SlpCnt < 10))
      {
	 sleep(1);
	 SlpCnt++;
      }  //  while ((ShPwrState->UsrPwrData & ApiMsgType) && (SlpCnt < 10))
   }
   UpdateConfig();
   boolean ChanInt = FALSE; 
   char ErrBuf[256];
   if ((Read(PwrVInt->First)) || (Read(PwrIInt->First)))  //  Voltage or Current Interrupt
   {
      if (PwrVInt->First->LastRead)
      {
	 ShPwrState->ActData |= VLT; 
	 PwrVInt->TurnIt(Off);
	 LogIt(TRUE, "System Voltage Interrupt", TRUE);
      }  //  if (PwrVInt->First->LastRead)
      if (PwrIInt->First->LastRead)
      {
	 ShPwrState->ActData |= CUR; 
	 PwrIInt->TurnIt(Off);
	 LogIt(TRUE, "System Current Interrupt", TRUE);
      }  //  if (PwrIInt->First->LastRead)
      ChanInt = TRUE; 
      int ChCnt;
      DCCrate DCrCnt;
      boolean IntFound = FALSE;
      int FailCount = 0; 
      PwrReg * IntReg;
      PwrReg * MaskReg;
      boolean FlowProblem = FALSE;
      for (DCrCnt = AnaZero; DCrCnt < DCCrUnknown; DCrCnt = (DCCrate)(DCrCnt + 1))
      {
	 IntReg  = AllChInt->First;
	 MaskReg = AllChMask->First;
	 for (ChCnt = 0; ChCnt < MaxCh; ChCnt++)
	 {
	    if (DCrCnt == ChDesc[ChCnt].Crate)
	    {
	       if ((!IntReg) || (!MaskReg))
		  break;
	       if (Read(IntReg))
	       {
		  Write(IntReg, Off);
		  IntFound = TRUE;
		  memset(ErrBuf, (char)0, 256);
		  sprintf(ErrBuf, "+++ Interrupt in %s on Ch %03d;  Ch Mask is %s;", 
			  EV_NS(DCCrateNames[DCrCnt]),
			  IntReg->Instance,
			  EV_NS(OnOffName[(int)(Read(MaskReg) == MaskReg->DataOn)]));
		  if (Measure(IntReg->Instance, ErrBuf) == Fail)
		     FailCount++;
		  if (DNTSys)
		     switch (IntReg->Instance)
		     {
			case 28:
			case 29:
			case 30:
			case 31:
			case 230:
			case 231:
			case 232:
			case 233:
			case 235:
			case 236:
			FlowProblem = TRUE;
			break;
		     }  //  switch (IntReg->Instance)
		  else
		     switch (IntReg->Instance)
		     {
			case 28:
			case 29:
			case 30:
			case 31:
			//case 231:
			FlowProblem = TRUE;
			break;
		     }  //  switch (IntReg->Instance)
	       }  //  if (Read(Reg))
	    }  //  if (DCrCnt == ChDesc[ChCnt].Crate)
	    IntReg	= IntReg->Next;
	    MaskReg	= MaskReg->Next;
	 }  //  for (ChCnt = 0; ChCnt < MaxCh; ChCnt++)
      }  //  for (DCrCnt = AnaZero; DCrCnt < DCCrUnknown; DCrCnt++)
      if (IntFound)
      {
	 PwrSysDown(0x03FFF);
	 for (int CrCnt = MinDCCrate; CrCnt < MaxDCCrate; CrCnt++)
	    if ((ProperDCCrate((DCCrate)CrCnt)) && (ShPwrState->DCCrate[CrCnt].Configured))
	    {
	       ShPwrState->DCCrate[CrCnt].UtilEnState = 1;  // A Global error condition
	    }  //  if ((ProperDCCrate((DCCrate)CrCnt)) && (ShPwrState->DCCrate[CrCnt].Configured))
      }  //  if (IntFound)
      if (FlowProblem)
	 PwrLightHorn->TurnIt(Off);  //  Turn on the light and horn.
      if (IntReg)
	 delete(IntReg);
      if (MaskReg)
	 delete(MaskReg);
   }  //  if ((Read(PwrVInt->First)) || (Read(PwrIInt->First)))

   ChanInt = FALSE; 
   if (Read(PwrOSInt->First))  //  Open Slot Interrupt
   {
      ShPwrState->ActData |= OS; 
      PwrOSInt->TurnIt(Off);
      LogIt(TRUE, "System Open Slot Interrupt", TRUE);
      for (int CrCnt = MinDCCrate; CrCnt < MaxDCCrate; CrCnt++)
      {
	 if (!ProperDCCrate((DCCrate)CrCnt))
	    continue;
	 if (Read(CrateOSInt[CrCnt]->First))
	 {
	    CrateOSInt[CrCnt]->TurnIt(Off);
	    memset(ErrBuf, (char)0, 256);
	    sprintf(ErrBuf, "*** %s has an Open Slot Interrupt ***", EV_NS(CrateOSInt[CrCnt]->Name));
	    LogIt(ErrBuf, TRUE);
	    if ((CrCnt == (int)THOne) || (CrCnt == (int)THTwo))
	       PwrCrDown((TH1 | TH2), (TH1 | TH2), WhichACCrate((DCCrate)CrCnt));  //  Only THs need to be powered off for Open Slot Interrupts
	    ShPwrState->DCCrate[CrCnt].UtilEnState = 1;
	 }  //  if (Read(CrateOSInt[CrCnt]->First))
      }  //  for (int CrCnt = MinDCCrate; CrCnt < MaxDCCrate; CrCnt++)
   }  //  if (Read(PwrOSInt->First))

   if (Read(PwrTempInt->First))  //  Temperature Interrupt 
   {
      ShPwrState->ActData |= TMP;
      PwrTempInt->TurnIt(Off);
      SysPwrState = PwrState();
      boolean TempIntFound = FALSE;
      if (SysPwrState == Off)
      {
	 LogIt("System Temperature Interrupt Found, but", TRUE);
	 LogIt("the system is powered off so the actual source", TRUE);
	 LogIt("of the interrupt cannot be determined.", TRUE);
      }  //  if (SysPwrState == Off)
      else if ((Read(CrateTempInt[UtilTHOne]->First)) && DCCrateConfigured(THOne))  // Leak interrupt detected TH 1
      {
	 TempIntFound = TRUE;
	 LogIt(TRUE, "System TH1 Leak Interrupt", TRUE);
	 CrateTempInt[UtilTHOne]->TurnIt(Off);
	 memset(ErrBuf, (char)0, 256);
	 sprintf(ErrBuf, "*** %s has a Leak Interrupt ***", EV_NS(CrateTempInt[THOne]->Name));
	 LogIt(ErrBuf, TRUE);
	 PwrSysDown(0x03FFF);
	 PwrLightHorn->TurnIt(Off);  //  Turn on the light and horn.
	 for (int CrCnt = MinDCCrate; CrCnt < MaxDCCrate; CrCnt++)
	    if ((ProperDCCrate((DCCrate)CrCnt)) && (ShPwrState->DCCrate[CrCnt].Configured))
	    {
	       ShPwrState->DCCrate[CrCnt].UtilEnState = 1;  // A Global error condition
	    }  //  if ((ProperDCCrate((DCCrate)CrCnt)) && (ShPwrState->DCCrate[CrCnt].Configured))
      }  //  else if ((Read(CrateTempInt[UtilTHOne]->First)) && DCCrateConfigured(THOne))
      else if ((Read(CrateTempInt[UtilTHTwo]->First)) && DCCrateConfigured(THTwo))  // Leak interrupt detected TH 2
      {
	 TempIntFound = TRUE;
	 LogIt(TRUE, "System TH2 Leak Interrupt", TRUE);
	 CrateTempInt[UtilTHTwo]->TurnIt(Off);
	 memset(ErrBuf, (char)0, 256);
	 sprintf(ErrBuf, "*** %s has a Leak Interrupt ***", EV_NS(CrateTempInt[THTwo]->Name));
	 LogIt(ErrBuf, TRUE);
	 PwrSysDown(0x03FFF);
	 PwrLightHorn->TurnIt(Off);  //  Turn on the light and horn.
	 for (int CrCnt = MinDCCrate; CrCnt < MaxDCCrate; CrCnt++)
	    if ((ProperDCCrate((DCCrate)CrCnt)) && (ShPwrState->DCCrate[CrCnt].Configured))
	    {
	       ShPwrState->DCCrate[CrCnt].UtilEnState = 1;  // A Global error condition
	    }  //  if ((ProperDCCrate((DCCrate)CrCnt)) && (ShPwrState->DCCrate[CrCnt].Configured))
      }  //  else if ((Read(CrateTempInt[UtilTHTwo]->First)) && DCCrateConfigured(THTwo))
      else
      {
	 LogIt(TRUE, "System Temperature Interrupt", TRUE);
	 int CrCnt;
	 if (PwrAPIConnected)  //  Try to find interrupt source if enVision is up.
	 {
	    int SlpCnt = 0;
	    while ((ShPwrState->UsrPwrData & ApiMsgType) && (SlpCnt < 10))
	    {
	       sleep(1);
	       SlpCnt++;
	    }  //  while ((ShPwrState->UsrPwrData & ApiMsgType) && (SlpCnt < 10))
	    //  If the PowerAPI can't tell enVision to reset in less than 10 seconds
	    //  enVision or API is not responding in a timely manner and because there
	    //  is a fault the daemon must move on and power the proper sections off.
	    if (SlpCnt < 10)
	       for (CrCnt = MaxDCCrate; CrCnt >= MinDCCrate; CrCnt--)
	       {
		  if (!(ProperDCCrate((DCCrate)CrCnt)))
		     continue;
		  else if (!((ShPwrState->DCCrate[CrCnt].Configured) && (ShPwrState->DCCrate[CrCnt].DCEnState)))
		     continue;  //  When Crate power is off the Crate will normally show a temperature interrupt
		  if (ShPwrState->ACCrate[WhichACCrate((DCCrate)CrCnt)].ACEnState)  // Power still up
		     if ((Read(CrateTempInt[CrCnt]->First)) && ((AN0 | AN1 | TH1 | TH2) & (1 << CrCnt)))
		     {
			ShPwrState->Api.Msg.WhatAct = FindTempInt;
			ShPwrState->Api.Msg.WhatData = 1 << CrCnt;
			ShPwrState->Api.Msg.Type = DmnMsgType;
			memset(ShPwrState->Api.Msg.Text, '\0', 256);
			sprintf(ShPwrState->Api.Msg.Text, "HWDebug");
			ShPwrState->UsrPwrData |= ApiMsgType;
			SlpCnt = 0;
			while ((ShPwrState->UsrPwrData & ApiMsgType) && (SlpCnt < 30))
			{
			   sleep(1);
			   //  If we don't have an answer in 30 seconds enVision is hanging things
			   //  up and because there is a fault the daemon must move on and
			   //  turn the appropriate power section off.
			   SlpCnt++;
			}  //  while ((ShPwrState->UsrPwrData & ApiMsgType) && (SlpCnt < 30))
		     }  //  if ((Read(CrateTempInt[CrCnt]->First)) && ((AN0 | AN1 | TH1 | TH2) & (1 << CrCnt)))
	       }  //  for (int CrCnt = MaxDCCrate; CrCnt >= MinDCCrate; CrCnt--)
	 }  //  if (PwrAPIConnected)

	 for (CrCnt = MaxDCCrate; CrCnt >= MinDCCrate; CrCnt--)
	 {
	    if (!(ProperDCCrate((DCCrate)CrCnt)))
	       continue;
	    else if (!(ShPwrState->DCCrate[CrCnt].DCEnState))
//	    else if (!((ShPwrState->DCCrate[CrCnt].Configured) && (ShPwrState->DCCrate[CrCnt].DCEnState)))
	    {
	       CrateTempMask[CrCnt]->TurnIt(On);
	       CrateTempInt[CrCnt]->TurnIt(Off);
	       continue;
	    }  //  else if (!((ShPwrState->DCCrate[CrCnt].Configured) && (ShPwrState->DCCrate[CrCnt].DCEnState)))
	    if (ShPwrState->ACCrate[WhichACCrate((DCCrate)CrCnt)].ACEnState)  // Power still up
	       if (Read(CrateTempInt[CrCnt]->First))
	       {
		  TempIntFound = TRUE;
		  CrateTempInt[CrCnt]->TurnIt(Off);
		  int32 Crates = 0; 
		  if (DNTSys)
		     switch(CrCnt)
		     {
			case AnaZero:
			case AnaOne:
			Crates = AN0 | AN1;
			break;
			case BarnZero:
			Crates = BN0;
			break;
			case BarnOne:
			Crates = BN1;
			break;
			case BarnTwo:
			Crates = BN2;
			break;
			case BarnThree:
			Crates = BN3;
			break;
			case THOne:
			case THTwo:
			Crates = TH1 | TH2;
			break;
			default:
			continue;
		     }  //  switch(CrCnt)
		  else
		     switch(CrCnt)
		     {
			case AnaZero:
			case AnaOne:
			Crates = AN0 | AN1;
			break;
			case BarnZero:
			case BarnOne:
			case BarnTwo:
			case BarnThree:
			Crates = BN0 | BN1 | BN2 | BN3;
			break;
			case PatZero:
			case PatOne:
			Crates = PT0 | PT1;
			break;
			case ContZero:
			case ContOne:
			Crates = CT0 | CT1;
			break;
			case THOne:
			case THTwo:
			Crates = TH1 | TH2;
			break;
			default:
			continue;
		     }  //  switch(CrCnt)
		  memset(ErrBuf, (char)0, 256);
		  sprintf(ErrBuf, "*** %s has a Temperature Interrupt ***", EV_NS(CrateTempInt[CrCnt]->Name));
		  LogIt(ErrBuf, TRUE);
		  if ((AN0 | AN1) & Crates)
		     PwrCrDown((TH1 | TH2), (TH1 | TH2), WhichACCrate(THOne));  //  Turn off all TH DC crates because Analog is going off
                  if (!UpFlow)  // Normal
                  {
                      PwrCrDown(Crates, Crates, WhichACCrate((DCCrate)CrCnt));  //  Turn off all DC crates for the appropriate AC Crate
                      ACEnable[WhichACCrate((DCCrate)CrCnt)]->TurnIt(Off);  //  Turn Off AC so that the fans are off.
                  }  // if (!UpFlow)
                  else  // for upflow
                  {
                      LogIt("--WARNING--  POWER ROUTINE OF UPFLOW");
                      memset(ErrBuf, '\0', 256);
                      sprintf(ErrBuf, "*** Powering whole system down!!! ***");
                      LogIt(ErrBuf, TRUE);
                      PwrSysDown(0x03FFF);
                  }  // else
		  ShPwrState->DCCrate[CrCnt].UtilEnState = 1;  // An error condition
		  PwrLightHorn->TurnIt(Off);  //  Turn on the light and horn.
	       }  //  if (Read(CrateTempInt[CrCnt]->First))
	 }  //  for (int CrCnt = MaxDCCrate; CrCnt >= MinDCCrate; CrCnt--)
      }  //  else

      if (!TempIntFound)
      {
	 LogIt("System Temperature Interrupt", TRUE);
	 PwrTempInt->TurnIt(Off);
	 memset(ErrBuf, (char)0, 256);
	 sprintf(ErrBuf, "*** System Level Temperature Interrupt latched but cause cannot be determined. ***");
	 LogIt(ErrBuf, TRUE);
	 sprintf(ErrBuf, "*** Powering whole system down!!! ***");
	 LogIt(ErrBuf, TRUE);
	 PwrSysDown(0x03FFF);
	 PwrLightHorn->TurnIt(Off);  //  Turn on the light and horn.
	 for (int CrCnt = MinDCCrate; CrCnt < MaxDCCrate; CrCnt++)
	    if ((ProperDCCrate((DCCrate)CrCnt)) && (ShPwrState->DCCrate[CrCnt].Configured))
	    {
	       ShPwrState->DCCrate[CrCnt].UtilEnState = 1;  // A Global error condition
	       CrateTempInt[CrCnt]->TurnIt(Off);
	    }  //  if ((ProperDCCrate((DCCrate)CrCnt)) && (ShPwrState->DCCrate[CrCnt].Configured))
      }  //  if (!TempIntFound)
   }  //  if (Read(PwrTempInt->First))

   if (Read(PwrCrSwInt->First))  //  Crate Switch Interrupt
   {
      ShPwrState->ActData |= CSW;
      PwrCrSwInt->TurnIt(Off);
      LogIt("System Crate Switch Interrupt", FALSE);
      for (int CrCnt = MinDCCrate; CrCnt < MaxDCCrate; CrCnt++)
      {
	 if (!ProperDCCrate((DCCrate)CrCnt))
	    continue;
	 UpdateConfig();
	 if (Read(CrateSwInt[CrCnt]->First))
	 {
	    CrateSwInt[CrCnt]->TurnIt(Off);
	    memset(ErrBuf, (char)0, 256);
	    sprintf(ErrBuf, "%s has a Crate Switch Interrupt ", EV_NS(CrateSwInt[CrCnt]->Name));
	    LogIt(ErrBuf);
	    if (ShPwrState->DCCrate[CrCnt].SwitchState)
	    {
	       if (PwrAPIConnected)
	       {
		  HWLockPwr = FALSE;
		  switch (CrCnt)
		  {
		     case THOne:
		     case THTwo:
		     if (ShPwrState->SysID.Value == Delta100)
		     {
			PwrCrUp((AN0 | AN1), (AN0 | AN1), WhichACCrate(AnaZero));
			PwrCrUp((AN0 << CrCnt), (AN0 << CrCnt), WhichACCrate((DCCrate)CrCnt));
		     }
		     else
			PwrSysUp(0x03FFF);
		     break;
		     default:
		     PwrCrUp((AN0 << CrCnt), (AN0 << CrCnt), WhichACCrate((DCCrate)CrCnt));
		     break;
		  }
	       }
	       else
		  LogIt("enVision(tm) is not running cannot power up!");
	    }  //  if (ShPwrState->DCCrate[CrCnt].SwitchState)
	    else
	    {
	       switch (CrCnt)
	       {
		  case AnaZero:
		  case AnaOne:
		  PwrCrDown((TH1 | TH2), (TH1 | TH2), WhichACCrate(THOne));
		  PwrCrDown((AN0 << CrCnt), (AN0 << CrCnt), WhichACCrate((DCCrate)CrCnt));
		  break;
		  default:
		  PwrCrDown((AN0 << CrCnt), (AN0 << CrCnt), WhichACCrate((DCCrate)CrCnt));
		  break;
	       }
	    }
	 }  //  if (Read(CrSwInt[CrCnt].First))
      }  //  for (int CrCnt = MinDCCrate; CrCnt < MaxDCCrate; CrCnt++)
   }  //  if (Read(PwrCrSwInt->First))

   if (Read(PwrSwInt->First))  //  System Switch Interrupt
   {
      ShPwrState->ActData |= SSW;
      PwrSwInt->TurnIt(Off);
      LogIt(TRUE, "System Switch Interrupt", FALSE);
      if (SysPwrState == On)
	 PwrSysDown(0x03FFF);
      else
      {
	 if (PwrAPIConnected)
	 {
	    HWLockPwr = FALSE;
	    PwrSysUp(0x03FFF);
	 }
	 else
	    LogIt("enVision(tm) is not running cannot power up!");
      }  //  if (SysPwrState == On) else
   }  //  if (Read(PwrSwInt->First))

   if (FALSE) // (AllDCEnStatesOff())   //  I do not think that this section is necessary anymore
      for (int CrCnt = MinACCrate; CrCnt < MaxACCrate; CrCnt++)
	 if (ACEnable[CrCnt])  // Ensure viable pointer
	 {
	    if (Interrupt)
	    {
	       char Buf[256];
	       memset(Buf, (char)0, 256);
	       sprintf(Buf, "Turning Off %s", EV_NS(ACEnable[CrCnt]->Name));
	       LogIt(Buf);
	    }  //  if (Interrupt)
	    ACEnable[CrCnt]->TurnIt(Off);
	 }  //  if (ACEnable[CrCnt])

   ClkToggleBoggle(Off, 10);
   if (InterruptDebug)
   {
      LogIt("#### Interrupt Handler:  End ####");
      LogIt("\n");
   }
}  // void InterruptHandler()

//*****************************************************************************************************

PassFail Measure(int32 Channel, char * Msg)
{
    float FMeas;

    PwrReg * MeasReg  = new PwrReg(ChMeas, Channel); 
    PwrReg * HiLimReg = new PwrReg(ChHiLim, Channel);
    PwrReg * LoLimReg = new PwrReg(ChLoLim, Channel);

    int LpCnt = 0;
    PassFail PF	= Fail;
    
    float FLoLim = FloatValue(Read(LoLimReg), ChDesc[Channel].Atten);
    float FHiLim = FloatValue(Read(HiLimReg), ChDesc[Channel].Atten);

    while ((PF == Fail) && (LpCnt < 2))
    {
        int32 MeasBits = Read(PwrMeasVal->First);
        Write(MeasReg, Off);
        Write(MeasReg, On);
        int RdCnt = 0; 
        while (((Read(MeasReg) & 2) == 0) && (RdCnt < 10))
        {
            PwrDly(1.0e-3);
            RdCnt++; 
        }  //  while (((Read(MeasReg) & 2) == 0) && (RdCnt < 10))

        if (SimulateMode)
            FMeas = (FLoLim + FHiLim) / 2;
        else
        {
            if (RdCnt >= 10)
            {
                LogIt("Measurement Timed Out", TRUE);
                return(Fail);
            }  //  if (RdCnt >= 10)
            MeasBits = Read(PwrMeasVal->First);
            FMeas = FloatValue(MeasBits, ChDesc[Channel].Atten);
        }  //  if (SimulateMode) else

        PF = (PassFail)((FMeas >= FLoLim) && (FMeas <= FHiLim));
        LpCnt++;
    }

    ShPwrState->Channel[Channel].Value = FMeas;
    ShPwrState->Channel[Channel].HiLim = FHiLim;
    ShPwrState->Channel[Channel].LoLim = FLoLim;
    char Buf[256];
    memset(Buf, (char)0, 256);
    sprintf(Buf, "%s%s %-20s measured %9.3fV; Exp. Min/Max %9.3fV /%9.3fV", 
	    EV_NS(Msg), EV_NS(PFErrNames[PF]), EV_NS(ChDesc[Channel].Name), FMeas, FLoLim, FHiLim);
    if (!OverrideDataLog)
        LogIt(Buf);

    Write(MeasReg, Off);
    delete(MeasReg);
    delete(HiLimReg);
    delete(LoLimReg);

    return(PF);
}  //  PassFail Measure(int32 Channel)

//*****************************************************************************************************

PassFail Measure(DCCrate Crate)
{
    char CrMsg[256];

    int FailCount = 0; 
    PwrReg * Reg  = AllChMask->First; 
    for (int ChCnt = 0; ChCnt < MaxCh; ChCnt++)
    {
	if ((Crate == ChDesc[ChCnt].Crate) ||
	    (((Crate == THTwo) || (Crate == THOne)) && (ChDesc[ChCnt].Crate == THBoth)) ||
            ((Crate == AnaZero) && (APSBInstalled[0]) && (ChDesc[ChCnt].Crate == APSBAL)) ||
            ((Crate == AnaZero) && (APSBInstalled[1]) && (ChDesc[ChCnt].Crate == APSBBL)) ||
            ((Crate == AnaOne) && (APSBInstalled[2]) && (ChDesc[ChCnt].Crate == APSBAU)) ||
            ((Crate == AnaOne) && (APSBInstalled[3]) && (ChDesc[ChCnt].Crate == APSBBU)) ||
	    (((Crate == BarnZero) || (Crate == BarnOne)) && (ChDesc[ChCnt].Crate == PatZero) && (DNTSys)))
	    if (Read(Reg) == Reg->DataOff)
	    {
		sprintf(CrMsg, "%-11s Ch %03d; ", EV_NS(DCCrateNames[Crate]), Reg->Instance);
		if (Measure(Reg->Instance, CrMsg) == Fail)
		    FailCount++; 
	    }  //  if (Read(Reg))
	Reg = Reg->Next; 
    }  //  for (ChCnt = 0; ChCnt < MaxCh; ChCnt++)
    return((PassFail)(FailCount == 0));
}  //  PassFail Measure(DCCrate Crate)

//*****************************************************************************************************

PassFail Measure(DCCrate Crate, int What)
{
    char CrMsg[256];

    int FailCount = 0; 
    if (!(What & (T1C | T2C)))
        return(Pass);
    PwrReg * Reg  = AllChMask->First; 
    for (int ChCnt = 0; ChCnt < MaxCh; ChCnt++)
    {
	if ((THTwo == ChDesc[ChCnt].Crate) || (THOne == ChDesc[ChCnt].Crate) || (ChDesc[ChCnt].Crate == THBoth))
	    if (Read(Reg) == Reg->DataOff)
	    {
		sprintf(CrMsg, "%-11s Ch %03d; ", EV_NS(DCCrateNames[Crate]), Reg->Instance);
		if (Measure(Reg->Instance, CrMsg) == Fail)
		    FailCount++; 
	    }  //  if (Read(Reg))
	Reg = Reg->Next; 
    }  //  for (ChCnt = 0; ChCnt < MaxCh; ChCnt++)
    return((PassFail)(FailCount == 0));
}  //  PassFail Measure(DCCrate Crate, int What)

//*****************************************************************************************************

void SetUpSWDebug(int32 What)
{
    if (What & IOD)
	if (What & ON)
	    PwrIODebug = TRUE;
	else
	    PwrIODebug = FALSE;

    if (What & SMD)
	if (What & ON)
	    PwrShmDebug	= TRUE;
	else
	    PwrShmDebug	= FALSE;

    if (What & SKD)
	if (What & ON)
	    MessageDebug = TRUE; 
	else
	    MessageDebug = FALSE;

    if (What & ITD)
	if (What & ON)
	    InterruptDebug = TRUE; 
	else
	    InterruptDebug = FALSE;

    if (What & EV_INT)  //  Test Interrupts -- Should be used only in Simulate Mode
    {
	if (What & OS)  //  Setup Open Slot Interrupt
	{
	    PwrOSInt->TurnIt(On);
	    if (What & TH1)
		CrateOSInt[THOne]->TurnIt(On);
	    if (What & TH2)
		CrateOSInt[THTwo]->TurnIt(On);
	}  //  if (What & OS)
	if (What & TMP)  //  Setup Temperature Interrupt
	{
	    PwrTempInt->TurnIt(On);
	    for (DCCrate CrCnt = AnaZero; CrCnt <= THTwo; CrCnt = (DCCrate)(CrCnt + 1))
	    {
		if (!ProperDCCrate(CrCnt))
		    continue;
		if (What & (AN0 << (int)CrCnt))
		    CrateTempInt[CrCnt]->TurnIt(On);
	    }  //  for (DCCrate CrCnt = AnaZero; CrCnt <= THTwo; CrCnt++)
	}  //  if (What & TMP)
	if (What & CSW)  //  Setup Crate Switch Interrupt
	{
	    PwrCrSwInt->TurnIt(On);
	    for (DCCrate CrCnt = AnaZero; CrCnt <= THTwo; CrCnt = (DCCrate)(CrCnt + 1))
	    {
		if (!ProperDCCrate(CrCnt))
		    continue;
		if (What & (AN0 << (int)CrCnt))
		    CrateSwInt[CrCnt]->TurnIt(On);
		if (Read(CrSwSt[CrCnt]->First))
		    CrSwSt[CrCnt]->TurnIt(Off);
		else
		    CrSwSt[CrCnt]->TurnIt(On);
	    }  //  for (DCCrate CrCnt = AnaZero; CrCnt <= THTwo; CrCnt++)
	}  //  if (What & CSW)
	if (What & SSW)  //  Setup System Switch Interrupt
	{
	    PwrSwInt->TurnIt(On);
	}  //  if (What & SSW)
	if (What & VLT)  //  Setup Voltage Interrupt
	{
	}  //  if (What & VLT)
	if (What & CUR)  //  Setup Current Interrupt
	{
	}  //  if (What & CUR)
    }  //  if (What & EV_INT)
}  //  void SetUpSWDebug(int32 What)

//*****************************************************************************************************

void DebugHW(int32 ActHow, int32 OnWhat)
{
    char Buf[256];

    if (PwrShmDebug)
        DumpShmData();


    for (int Cnt = 0; Cnt < 32; Cnt++)
        if (ActHow & (1 << Cnt))
            switch (ActHow & (1 << Cnt))
            {
              case DmpIntStat:
                {
                    PwrReg * Reg = PwrInt->First; 
                    sprintf(Buf, "Reg(%s) = 0x%08X;", EV_NS(Reg->RegName), Read(Reg));
                    LogIt(Buf);
                    Reg = PwrTempInt->First; 
                    sprintf(Buf, "Reg(%s) = 0x%08X: %s", EV_NS(Reg->RegName), Read(Reg), EV_NS(OnOffName[(int)(Read(Reg) == Reg->DataOn)]));
                    LogIt(Buf);
                    Reg = PwrIInt->First; 
                    sprintf(Buf, "Reg(%s) = 0x%08X: %s", EV_NS(Reg->RegName), Read(Reg), EV_NS(OnOffName[(int)(Read(Reg) == Reg->DataOn)]));
                    LogIt(Buf);
                    Reg = PwrVInt->First; 
                    sprintf(Buf, "Reg(%s) = 0x%08X: %s", EV_NS(Reg->RegName), Read(Reg), EV_NS(OnOffName[(int)(Read(Reg) == Reg->DataOn)]));
                    LogIt(Buf);
                    Reg = PwrCrSwInt->First; 
                    sprintf(Buf, "Reg(%s) = 0x%08X: %s", EV_NS(Reg->RegName), Read(Reg), EV_NS(OnOffName[(int)(Read(Reg) == Reg->DataOn)]));
                    LogIt(Buf);
                    Reg = PwrSwInt->First; 
                    sprintf(Buf, "Reg(%s) = 0x%08X: %s", EV_NS(Reg->RegName), Read(Reg), EV_NS(OnOffName[(int)(Read(Reg) == Reg->DataOn)]));
                    LogIt(Buf);
                    for (int CrCnt = AnaZero; CrCnt < DCCrUnknown; CrCnt++)
                    {
                        if (ProperDCCrate((DCCrate)CrCnt))
                        {
                            Reg = CrateSwInt[CrCnt]->First;
                            sprintf(Buf, "Reg(%s) = 0x%08X: %s", EV_NS(Reg->RegName), Read(Reg), EV_NS(OnOffName[(int)(Read(Reg) == Reg->DataOn)]));
                            LogIt(Buf);
                            if (!((CrCnt == (int)UtilTHOne) || (CrCnt == (int)UtilTHTwo)))
                            {
                                Reg = CrateTempInt[CrCnt]->First;
                                sprintf(Buf, "Reg(%s) = 0x%08X: %s", EV_NS(Reg->RegName), Read(Reg), EV_NS(OnOffName[(int)(Read(Reg) == Reg->DataOn)]));
                                LogIt(Buf);
                                Reg = CrateOSInt[CrCnt]->First;
                                sprintf(Buf, "Reg(%s) = 0x%08X: %s", EV_NS(Reg->RegName), Read(Reg), EV_NS(OnOffName[(int)(Read(Reg) == Reg->DataOn)]));
                                LogIt(Buf);
                            }  //  if (!((CrCnt == UtilTHOne) || (CrCnt == UtilTHOne)))
                        }  //  if (ProperDCCrate(CrCnt))
                    }  //  for (int CrCnt = AnaZero; CrCnt < DCCrUnknown; CrCnt++)
                }
                break;
              case DmpMskStat:
                {
                    PwrReg * Reg = PwrMask->First; 
                    sprintf(Buf, "Reg(%s) = 0x%08X;", EV_NS(Reg->RegName), Read(Reg));
                    LogIt(Buf);
                    Reg = PwrOSMask->First; 
                    sprintf(Buf, "Reg(%s) = 0x%08X: %s", EV_NS(Reg->RegName), Read(Reg), EV_NS(OnOffName[(int)(Read(Reg) == Reg->DataOn)]));
                    LogIt(Buf);
                    Reg = PwrTempMask->First; 
                    sprintf(Buf, "Reg(%s) = 0x%08X: %s", EV_NS(Reg->RegName), Read(Reg), EV_NS(OnOffName[(int)(Read(Reg) == Reg->DataOn)]));
                    LogIt(Buf);
                    Reg = PwrIMask->First; 
                    sprintf(Buf, "Reg(%s) = 0x%08X: %s", EV_NS(Reg->RegName), Read(Reg), EV_NS(OnOffName[(int)(Read(Reg) == Reg->DataOn)]));
                    LogIt(Buf);
                    Reg = PwrVMask->First; 
                    sprintf(Buf, "Reg(%s) = 0x%08X: %s", EV_NS(Reg->RegName), Read(Reg), EV_NS(OnOffName[(int)(Read(Reg) == Reg->DataOn)]));
                    LogIt(Buf);
                    Reg = PwrCrSwMask->First; 
                    sprintf(Buf, "Reg(%s) = 0x%08X: %s", EV_NS(Reg->RegName), Read(Reg), EV_NS(OnOffName[(int)(Read(Reg) == Reg->DataOn)]));
                    LogIt(Buf);
                    Reg = PwrSwMask->First; 
                    sprintf(Buf, "Reg(%s) = 0x%08X: %s", EV_NS(Reg->RegName), Read(Reg), EV_NS(OnOffName[(int)(Read(Reg) == Reg->DataOn)]));
                    LogIt(Buf);
                    Reg = PwrEmOffMask->First; 
                    sprintf(Buf, "Reg(%s) = 0x%08X: %s", EV_NS(Reg->RegName), Read(Reg), EV_NS(OnOffName[(int)(Read(Reg) == Reg->DataOn)]));
                    LogIt(Buf);
                    Reg = PwrVMEIntMask->First; 
                    sprintf(Buf, "Reg(%s) = 0x%08X: %s", EV_NS(Reg->RegName), Read(Reg), EV_NS(OnOffName[(int)(Read(Reg) == Reg->DataOn)]));
                    LogIt(Buf);
                    for (DCCrate CrCnt = AnaZero; CrCnt < DCCrUnknown; CrCnt = (DCCrate)(CrCnt + 1))
                    {
                        if (ProperDCCrate(CrCnt))
                        {
                            Reg = CrateTempMask[CrCnt]->First; 
                            sprintf(Buf, "Reg(%s) = 0x%08X: %s", EV_NS(Reg->RegName), Read(Reg), EV_NS(OnOffName[(int)(Read(Reg) == Reg->DataOn)]));
                            LogIt(Buf);
                            if (!((CrCnt == UtilTHOne) || (CrCnt == UtilTHTwo)))
                            {
                                Reg = CrateOSMask[CrCnt]->First;
                                sprintf(Buf, "Reg(%s) = 0x%08X: %s", EV_NS(Reg->RegName), Read(Reg), EV_NS(OnOffName[(int)(Read(Reg) == Reg->DataOn)]));
                                LogIt(Buf);
                            }  //  if (!((CrCnt == UtilTHOne) || (CrCnt == UtilTHOne)))
                        }  //  if (ProperDCCrate(CrCnt))
                    }  //  for (DCCrate CrCnt = AnaZero; CrCnt < DCCrUnknown; CrCnt++)
                }
                break;
              case DmpChMeas:
                {
                    AllChMask->TurnIt(Off);  //  So the measure routine will perform the measurements requested
                    for (DCCrate CrCnt = AnaZero; CrCnt < DCCrUnknown; CrCnt = (DCCrate)(CrCnt + 1))
                    {
                        if (OnWhat & (1 << (int)CrCnt))
                            if (Measure(CrCnt) == Fail)
                                LogIt("Crate Channel Measurements Failed", TRUE);
                    }  //  for (DCCrate CrCnt = AnaZero; CrCnt < DCCrUnknown; CrCnt++)
                    //  Set channel masks back to normal with next two statements
                    AllChMask->TurnIt(On);
                    SetChMasks();
                }
                break;
              case DmpChStatus:
                {
                    PwrReg * IntReg;
                    PwrReg * MaskReg;
                    char Buf[256];
                    for (DCCrate CrCnt = AnaZero; CrCnt < DCCrUnknown; CrCnt = (DCCrate)(CrCnt + 1))
                    {
                        if (OnWhat & (1 << (int)CrCnt))
                        {
                            IntReg  = AllChInt->First;
                            MaskReg = AllChMask->First;
                            for (int ChCnt = 0; ChCnt < MaxCh; ChCnt++)
                            {
                                if (CrCnt == ChDesc[ChCnt].Crate)
                                {
                                    if ((!IntReg) || (!MaskReg))
                                        break;
                                    memset(Buf, (char)0, 256);
                                    sprintf(Buf, "%s Interrupt status on Ch %03d is %s;  Ch Mask is %s;", 
                                            EV_NS(DCCrateNames[CrCnt]),
                                            IntReg->Instance,
                                            EV_NS(OnOffName[Read(IntReg)]),
                                            EV_NS(OnOffName[(int)(Read(MaskReg) == MaskReg->DataOn)]));
                                    LogIt(Buf);
                            }  //  if (CrCnt == ChDesc[ChCnt].Crate)
                            IntReg  = IntReg->Next;
                            MaskReg = MaskReg->Next;
                        }  //  for (ChCnt = 0; ChCnt < MaxCh; ChCnt++)
                        }  //  if (OnWhat & (1 << (int)CrCnt))
                    }  //  for (DCCrate CrCnt = AnaZero; CrCnt < DCCrUnknown; CrCnt++)
                }
                break;
              case ClrAllInts:
                ClrAllInt();
                break;
              case SetNrmMsk:
                SetMaskingToNormal();
                SetChMasks();
                SetIntMasks();
                break;
              case MaskOS:
                if (OnWhat & SYSTEM)
                {
                    MaskSysOSInt = TRUE;
                    PwrOSMask->TurnIt(On);
                }  //  if (OnWhat & SYSTEM)
                {
                    for (int CrCnt = AnaZero; CrCnt < DCCrUnknown; CrCnt++)
                    {
                        if (OnWhat & (1 << CrCnt))
                        {
                            MaskCrateOSInt[CrCnt] = TRUE;
                            CrateOSMask[CrCnt]->TurnIt(On);
                        }  //  if (OnWhat & (1 << CrCnt))
                    }  //  for (int CrCnt = AnaZero; CrCnt < DCCrUnknown; CrCnt++)
                }
                NormalIntMasks = FALSE;
                break;
              case MaskTemp:
                if (OnWhat & SYSTEM)
                {
                    MaskSysTempInt = TRUE;
                    PwrTempMask->TurnIt(On);
                }  //  if (OnWhat & SYSTEM)
                {
                    for (int CrCnt = AnaZero; CrCnt < DCCrUnknown; CrCnt++)
                    {
                        if (OnWhat & (1 << CrCnt))
                        {
                            MaskCrateTempInt[CrCnt] = TRUE;
                            CrateTempMask[CrCnt]->TurnIt(On);
                        }  //  if (OnWhat & (1 << CrCnt))
                    }  //  for (int CrCnt = AnaZero; CrCnt < DCCrUnknown; CrCnt++)
                }
                NormalIntMasks = FALSE;
                break;
              case MaskVolt:
                MaskSysVInt = TRUE; 
                PwrVMask->TurnIt(On);
                NormalIntMasks = FALSE;
                break;
              case MaskCur:
                MaskSysIInt = TRUE; 
                PwrIMask->TurnIt(On);
                NormalIntMasks = FALSE;
                break;
              case MaskCrSw:
                MaskCrSwInt = TRUE;
                PwrCrSwMask->TurnIt(On);
                NormalIntMasks = FALSE;
                break;
              case MaskSysSw:
                MaskSysSwInt = TRUE; 
                PwrSwMask->TurnIt(On);
                NormalIntMasks = FALSE;
                break;
              case MaskVME:
                MaskVMEInt = TRUE; 
                PwrVMEIntMask->TurnIt(On);
                NormalIntMasks = FALSE;
                break;
              case MaskEmgOff:
                MaskEmOff = TRUE; 
                PwrEmOffMask->TurnIt(On);
                NormalIntMasks = FALSE;
                break;
              case ClrOS:
                {
                    for (int CrCnt = AnaZero; CrCnt < DCCrUnknown; CrCnt++)
                    {
                        if (OnWhat & (1 << CrCnt))
                            CrateOSInt[CrCnt]->TurnIt(Off);
                    }  //  for (int CrCnt = AnaZero; CrCnt < DCCrUnknown; CrCnt++)
                }
                PwrOSInt->TurnIt(Off);
                break;
              case ClrTemp:
                {
                    for (int CrCnt = AnaZero; CrCnt < DCCrUnknown; CrCnt++)
                    {
                        if (OnWhat & (1 << CrCnt))
                            CrateTempInt[CrCnt]->TurnIt(Off);
                    }  //  for (int CrCnt = AnaZero; CrCnt < DCCrUnknown; CrCnt++)
                }
                PwrTempInt->TurnIt(Off);
                break;
              case ClrVolt:
                AllChInt->TurnIt(Off);
                PwrVInt->TurnIt(Off);
                break;
              case ClrCur:
                AllChInt->TurnIt(Off);
                PwrIInt->TurnIt(Off);
                break;
              case ClrCrSw:
                {
                    for (int CrCnt = AnaZero; CrCnt < DCCrUnknown; CrCnt++)
                    {
                        if (OnWhat & (1 << CrCnt))
                            CrateSwInt[CrCnt]->TurnIt(Off);
                    }  //  for (int CrCnt = AnaZero; CrCnt < DCCrUnknown; CrCnt++)
                }
                PwrCrSwInt->TurnIt(Off);
                break;
              case ClrSysSw:
                PwrSwInt->TurnIt(Off);
                break;
              case ClrEmOff:
                PwrEmOffClear->TurnIt(On);
                break;
              case SetChMskOn:
                {
                    for (int CrCnt = AnaZero; CrCnt < DCCrUnknown; CrCnt++)
                    {
                        if (OnWhat & (1 << CrCnt))
                            ChMask[CrCnt]->TurnIt(On);
                    }  //  for (int CrCnt = AnaZero; CrCnt < DCCrUnknown; CrCnt++)
                }
                break;
              case SetChMskOff:
                {
                    for (int CrCnt = AnaZero; CrCnt < DCCrUnknown; CrCnt++)
                    {
                        if (OnWhat & (1 << CrCnt))
                            ChMask[CrCnt]->TurnIt(Off);
                    }  //  for (int CrCnt = AnaZero; CrCnt < DCCrUnknown; CrCnt++)
                }
                break;
            }  //  switch(ActHow & (1 << Cnt))
}  //  void DebugHW(int32 ActHow, int32 OnWhat)

//*****************************************************************************************************

void MarginIt(int32 WhatMargin, int32 WhichCrate)
{
   ShPwrState->Action |= WhatMargin << 4; 
   PwrVMEIntMask->TurnIt(On);  //  Mask Power Board VME interrupts 
   PwrClk->TurnIt(Off);  //  Turn power monitoring clock off
   ShPwrState->ActData |= WhichCrate;

   MARGIN_ENUM MargPtr;
   switch (WhatMargin)
   {
      case Nominal:
         MargPtr = NOMINAL;
         break;
      case High:
         MargPtr = HIGH;
         break;
      case Low:
         MargPtr = LOW;
         break;
   }  //  switch (WhatMargin)

   for (DCCrate CrCnt = AnaZero; CrCnt <= THTwo; CrCnt = (DCCrate)(CrCnt + 1))
   {
      if (!ProperDCCrate(CrCnt))
         continue;
      if (WhichCrate & (1 << CrCnt))
      {
//         PwrIODebug = TRUE;
         CrateMargin[MargPtr][CrCnt]->TurnIt(On);
         if (ShPwrState->DCCrate[CrCnt].DCEnState)
            SetChLimits(CrCnt, On);
//         PwrIODebug = FALSE;
      }  //  if (WhichCrate & CrCnt)
   }  //  for (DCCrate CrCnt = AnaZero; CrCnt <= THTwo; CrCnt = (DCCrate)(CrCnt + 1))

}  //  void MarginIt(int32 What)

//*****************************************************************************************************

void GetPwrBdRdy()
{
    PwrMask->TurnIt(On);
    ClkToggleBoggle(Off, 2);

    ClrAllInt();
    SysPwrState = PwrState(); 
    SetChMasks();
    SetIntMasks();
    AllChMask->UpdateShmData();
    AllChInt->UpdateShmData();
    PwrInt->UpdateShmData();
    PwrMask->UpdateShmData();
    PwrEmOff->UpdateShmData();
    if (PwrShmDebug)
        DumpShmData();
    PwrEmOffMask->TurnIt(Off);
    PwrVMEIntMask->TurnIt(Off);  //  Unmask Power Board VME interrupts 
    PwrClk->TurnIt(On);  //  Turn power monitoring clock on
}  //  void GetPwrBdRdy()

//*****************************************************************************************************

void ClkOffAndMaskIt()
{
    PwrClk->TurnIt(Off);  //  Turn power monitoring clock off
    PwrEmOffMask->TurnIt(On);  //  Mask or Turn EmOff off
    PwrVMEIntMask->TurnIt(On);  //  Mask Power Board VME interrupts 
    PwrMask->TurnIt(On);  //  Mask everything
    for (int CrCnt = MinDCCrate; CrCnt < MaxDCCrate; CrCnt++)
    {
        if (!(ProperDCCrate((DCCrate)CrCnt)))
            continue;
        CrateTempMask[CrCnt]->TurnIt(On);
    }
    ClkToggleBoggle(Off, 10);
}

//*****************************************************************************************************

boolean ReInitPowerServer(boolean DoSupplyMeasure)
{
    PwrClk->TurnIt(Off);  //  Turn power monitoring clock off while initializing things

    PwrMask->TurnIt(On);
    PwrInt->TurnIt(Off);
    PwrVMEIntMask->TurnIt(On);  //  Mask Power Board VME interrupts while initializing things
    PwrEmOffMask->TurnIt(On);  //  Mask it while initializing things
    PwrEmOffClear->TurnIt(On);

    for (int APSBCnt = APSBAL; APSBCnt <= APSBBU; APSBCnt++)
        APSBInstalled[APSBCnt - APSBAL] = FALSE;

    PwrOSMask->TurnIt(On);
    PwrTempMask->TurnIt(On);
    PwrIMask->TurnIt(On);
    PwrVMask->TurnIt(On);
    PwrCrSwMask->TurnIt(On);
    PwrSwMask->TurnIt(On);
    PwrOSInt->TurnIt(Off);
    PwrTempInt->TurnIt(Off);
    PwrIInt->TurnIt(Off);
    PwrVInt->TurnIt(Off);
    PwrCrSwInt->TurnIt(Off);
    PwrSwInt->TurnIt(Off);

    int CrCnt;
    for (CrCnt = MinACCrate; CrCnt < MaxACCrate; CrCnt++)
	if (ProperACCrate((ACCrate)CrCnt))
	    ACEnable[CrCnt]->UpdateShmData();
    
    PwrSubSys * ECLRef = new PwrSubSys("ECLRef");
    PwrSubSys * TTLRef = new PwrSubSys("TTLRef");
    for (CrCnt = MinDCCrate; CrCnt < MaxDCCrate; CrCnt++)
    {
        if (((DCCrate)CrCnt == AnaZero) || ((DCCrate)CrCnt == AnaOne) || ((DCCrate)CrCnt == UtilTHOne) || ((DCCrate)CrCnt == UtilTHTwo))
        {
            TTLRef->PtrApp(new PwrReg(CrIntRef1, CrCnt));
            //            ECLRef->PtrApp(new PwrReg(CrIntRef2, CrCnt));
        }  //  if (((DCCrate)CrCnt == AnaZero) || ((DCCrate)CrCnt == AnaOne) || ((DCCrate)CrCnt == UtilTHOne) || ((DCCrate)CrCnt == UtilTHTwo))
        else if (((DCCrate)CrCnt == THOne) || ((DCCrate)CrCnt == THTwo))
        {
            TTLRef->PtrApp(new PwrReg(CrIntRef1, CrCnt));
            TTLRef->PtrApp(new PwrReg(CrIntRef2, CrCnt));  // only the test heads have a second interrupt channel
        }  //  if (((DCCrate)CrCnt == THOne) || ((DCCrate)CrCnt == THTwo))
        else
        {
            ECLRef->PtrApp(new PwrReg(CrIntRef1, CrCnt));
            //            ECLRef->PtrApp(new PwrReg(CrIntRef2, CrCnt));
        }  //  else
    }  //  for (CrCnt = MinDCCrate; CrCnt < MaxDCCrate; CrCnt++)
    ECLRef->TurnIt(Off);
    TTLRef->TurnIt(On);
    delete(ECLRef);
    delete(TTLRef);
    PwrLightHorn->TurnIt(On);  //  enable the light and horn circuitry.

    int ChCnt;
    for (CrCnt = MinDCCrate; CrCnt < MaxDCCrate; CrCnt++)
    {
	if (ProperDCCrate((DCCrate)CrCnt))
	{
	    if (ShPwrState->DCCrate[CrCnt].DCEnState == Off)  //  If crate is on leave margin settings as is else set to nominal
	       CrateMargin[NOMINAL][CrCnt]->TurnIt(On);
            
            if (!(((DCCrate)CrCnt == UtilTHOne) || ((DCCrate)CrCnt == UtilTHTwo)))
                DCEnable[CrCnt]->UpdateShmData();

            ShPwrState->DCCrate[UtilTHOne].DCEnState = 0;  // Until I figure out what to do with Utility Supplies
            ShPwrState->DCCrate[UtilTHTwo].DCEnState = 0;  // Until I figure out what to do with Utility Supplies

            CrateOSMask[CrCnt]->TurnIt(On);
            CrateTempMask[CrCnt]->TurnIt(On);
            CrateOSInt[CrCnt]->TurnIt(Off);
	    CrateSwInt[CrCnt]->TurnIt(Off);
            CrateTempInt[CrCnt]->TurnIt(Off);
	}  //  if (ProperDCCrate((DCCrate)CrCnt))
    }  //  for (CrCnt = MinDCCrate; CrCnt < MaxDCCrate; CrCnt++)
    
    UpdateConfig();
    //ConfigAPSBs(AnaZero);
    //ConfigAPSBs(AnaOne);

    OverrideDataLog = TRUE;
    if (DoSupplyMeasure)
        for (CrCnt = MinDCCrate; CrCnt < MaxDCCrate; CrCnt++)
        {
            if  (((DCCrate)CrCnt == UtilTHOne) || ((DCCrate)CrCnt == UtilTHTwo))
                continue;
            if ((ProperDCCrate((DCCrate)CrCnt)) && (DCCrateConfigured((DCCrate)CrCnt)))
                MeasCrates(1 << CrCnt);
        }  //  for (CrCnt = MinDCCrate; CrCnt < MaxDCCrate; CrCnt++)
    OverrideDataLog = FALSE;

    SysPwrState	= PwrState(); 

    AllChLimits->TurnIt(On);
    AllChMask->TurnIt(On);
    AllChInt->TurnIt(Off);
    AllChMeas->TurnIt(Off);

    PwrSubSys * InitChAtten = new PwrSubSys(" InitChAtten");
    if (InitChAtten)
    {
	for (ChCnt = 0; ChCnt < 32; ChCnt++)
	    InitChAtten->PtrApp(new PwrReg(ChAtten, ChCnt));
	InitChAtten->TurnIt(On);
	delete(InitChAtten);
    }  //  if (InitChAtten)
    
    ConstChInt->TurnIt(Off);
    ConstChMask->TurnIt(On);

    PwrSubSys * AllCrateTempMask = new PwrSubSys("AllCrateTempMask");
    for (CrCnt = MinDCCrate; CrCnt < MaxDCCrate; CrCnt++)
        AllCrateTempMask->PtrApp(new PwrReg(CrTempMask, CrCnt));
    AllCrateTempMask->TurnIt(On);
    delete(AllCrateTempMask);

    ClrAllInt();
    ClkToggleBoggle(Off, 10);

    SetMaskingToNormal();
    ClrAllInt();

    if (!(OverrideHWLockPwr))
        OverrideHWLockPwr = (boolean)(!(NormalIntMasks));

    if (OverrideHWLockPwr)
        HWLockPwr = FALSE;
    else
        HWLockPwr = (boolean)(SysPwrState == Off);
    return(OK);
}  //  boolean InitPowerServer()

//*****************************************************************************************************

PassFail Measure(int32 Channel, OnOffData OnOff)
{
    float FMeas;

    PwrReg * MeasReg  = new PwrReg(ChMeas, Channel); 
    PwrReg * HiLimReg = new PwrReg(ChHiLim, Channel);
    PwrReg * LoLimReg = new PwrReg(ChLoLim, Channel);

    Write(HiLimReg, OnOff);  // set limit to OnOff value
    Write(LoLimReg, OnOff);  // set limit to OnOff value
    int LpCnt = 0;
    PassFail PF = Fail;
    
    float FLoLim = FloatValue(Read(LoLimReg), ChDesc[Channel].Atten);
    float FHiLim = FloatValue(Read(HiLimReg), ChDesc[Channel].Atten);

    while ((PF == Fail) && (LpCnt < 2))
    {
        int32 MeasBits = Read(PwrMeasVal->First);
        Write(MeasReg, Off);
        Write(MeasReg, On);
        int RdCnt = 0; 
        while (((Read(MeasReg) & 2) == 0) && (RdCnt < 10))
        {
            PwrDly(1.0e-3);
            RdCnt++; 
        }  //  while (((Read(MeasReg) & 2) == 0) && (RdCnt < 10))

        if (SimulateMode)
            FMeas = (FLoLim + FHiLim) / 2;
        else
        {
            if (RdCnt >= 10)
            {
                LogIt("APSB Measurement Timed Out", TRUE);
                return(Fail);
            }  //  if (RdCnt >= 10)
            MeasBits = Read(PwrMeasVal->First);
            FMeas = FloatValue(MeasBits, ChDesc[Channel].Atten);
        }  //  if (SimulateMode) else

        PF = (PassFail)((FMeas >= FLoLim) && (FMeas <= FHiLim));
        LpCnt++;
    }

    ShPwrState->Channel[Channel].Value = FMeas;
    ShPwrState->Channel[Channel].HiLim = FHiLim;
    ShPwrState->Channel[Channel].LoLim = FLoLim;

    Write(MeasReg, Off);
    delete(MeasReg);
    delete(HiLimReg);
    delete(LoLimReg);

    return(PF);
}  //  boolean MeasureAPSB(int32 Channel, OnOffData OnOff)

//*****************************************************************************************************

boolean MeasureAPSB(DCCrate Crate)
{
    int FailCount = 0; 
    for (int ChCnt = 0; ChCnt < MaxCh; ChCnt++)
	if (Crate == ChDesc[ChCnt].Crate)
            if (Measure(ChCnt, On) == Fail)
                FailCount++; 
    return((boolean)(FailCount < 6));
}  //  boolean MeasureAPSB(DCCrate Crate)

//*****************************************************************************************************

void ConfigAPSB(DCCrate APSBCr, PwrSubSys * AnaSys, boolean MaskType)
{
    for (int ChCnt = 0; ChCnt < 256; ChCnt++)
        if (ChDesc[ChCnt].Crate == APSBCr)
            if (MaskType)
                AnaSys->PtrApp(new PwrReg(ChIntMask, ChCnt));
            else
            {
                AnaSys->PtrApp(new PwrReg(ChHiLim, ChCnt));
                AnaSys->PtrApp(new PwrReg(ChLoLim, ChCnt));
            }  //  if (MaskType) else
}  //  void ConfigAPSB(DCCrate APSBCr, PwrSubSys * AnaSys, boolean MaskType)

//*****************************************************************************************************

void ConfigAPSB(DCCrate APSBCr, DCCrate AnaCr)
{
    if (!(APSBInstalled[APSBCr - APSBAL]))
    {
        APSBInstalled[APSBCr - APSBAL] = TRUE;
        ConfigAPSB(APSBCr, ChMask[AnaCr], TRUE);
        ConfigAPSB(APSBCr, ChLimits[AnaCr], FALSE);
    }  //  if (!(APSBInstalled[APSBCr - APSBAL]))
}  //  void ConfigAPSB(DCCrate APSBCr, DCCrate AnaCr)

//*****************************************************************************************************

void DeconfigAPSB(DCCrate APSBCr, PwrSubSys * AnaSys)
{
    PwrReg * CurReg;
    PwrReg * HoldReg;
    CurReg = AnaSys->First;
    while (CurReg != NULL)
    {
        HoldReg = CurReg->Next; 
        if (ChDesc[CurReg->Instance].Crate == APSBCr)
            AnaSys->PtrDel(CurReg);
        CurReg = HoldReg; 
    }  //  while (CurReg != NULL)
}  //  void DeconfigAPSB(DCCrate APSBCr, PwrSubSys * AnaSys)

//*****************************************************************************************************

void DeconfigAPSB(DCCrate APSBCr, DCCrate AnaCr)
{
    APSBInstalled[APSBCr - APSBAL] = FALSE;
    DeconfigAPSB(APSBCr, ChMask[AnaCr]);
    DeconfigAPSB(APSBCr, ChLimits[AnaCr]);
}  //  void DeconfigAPSB(DCCrate APSBCr, DCCrate AnaCr)

