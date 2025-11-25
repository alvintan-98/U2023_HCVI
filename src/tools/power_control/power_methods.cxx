//
// Copyright (C) Trillium A Division of LTX 1995
//               ALL RIGHTS RESERVED
//
// Author: John Nixon
// Module: power_methods.cxx
// Created: Jun 22, 1995
// Description:
//

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <power.hxx>
#include <power_control.hxx>
#include <power_functs.hxx>

extern unsigned char * pwrbd_ptr;

PwrReg::PwrReg(RegType Reg, int32 Inst = -1):RegPtr()
{
    TypeOfReg = Reg; 
    int32 BaseRegAddr;
    int32 BaseBdAddr = (int32)pwrbd_ptr;
    char Buffer[256];
    
    memset(Buffer,(char)0,256);
    Instance	= Inst & RegDesc[Reg].InstMask;
    LastRead	= 0x00000000;
    LastWrite	= 0x00000000;
    BaseRegAddr	= RegDesc[Reg].BaseRegAddr + (Instance << RegDesc[Reg].LeftShift);
    RegAddr	= (int32 *)(BaseRegAddr + BaseBdAddr);
    ReadOnly	= RegDesc[Reg].ReadOnly;
    ReadMask	= RegDesc[Reg].ReadMask;
    WPBits	= RegDesc[Reg].WPBits;
    WriteMask	= ReadMask | WPBits;
    DataOn	= RegDesc[Reg].DataOn;
    DataOff	= RegDesc[Reg].DataOff;
    WrDly	= RegDesc[Reg].WrDly;
    RdDly	= RegDesc[Reg].RdDly;
    ShmStatus	= NULL;
    ShmDataOn	= RegDesc[Reg].DataOn;
    ShmDataOff	= RegDesc[Reg].DataOff;
    ShmDataMask	= ~RegDesc[Reg].DataOn;

    if (Reg < CrMargNorm)
	sprintf(Buffer,"%s%03d", EV_NS(RegDesc[Reg].BaseName), Instance);
    else if (Reg < ACEn)
	sprintf(Buffer,"%s%s", EV_NS(RegDesc[Reg].BaseName), EV_NS(DCCrateNames[Instance]));
    else if (Reg == ACEn)
	sprintf(Buffer,"%s%s", EV_NS(RegDesc[Reg].BaseName), EV_NS(ACCrateNames[Instance]));
    else
	sprintf(Buffer,"%s", EV_NS(RegDesc[Reg].BaseName));

    RegName = new char[strlen(Buffer)+1];
    strncpy(RegName,Buffer,strlen(Buffer)+1);

    switch(Reg)
    {
      case ChIntMask:
	ShmStatus = (int32 *)&ShPwrState->Channel[Instance].IntMask;
        ShmDataOn = 0;
        ShmDataOff = 1;
        ShmDataMask = 0;
	break;
      case ChInt:
	ShmStatus = (int32 *)&ShPwrState->Channel[Instance].Interrupt;
        ShmDataOn = 1;
        ShmDataOff = 0;
        ShmDataMask = 0;
	break;
      case ChAtten:
	if (ChDesc[Instance].Atten == 2.0)
	    DataOn  = 1;
	else if (ChDesc[Instance].Atten == 10.0)
	    DataOn  = 2;
	else if (ChDesc[Instance].Atten == 20.0)
	    DataOn  = 3;
	else // Assume attenuation = 1.0
	    DataOn  = 0;
	DataOff	= DataOn; 
	break;
      case ChHiLim:
	DataOn	= BitValue(ChDesc[Instance].OnHigh, ChDesc[Instance].Atten);
	DataOff	= BitValue(ChDesc[Instance].OffHigh, ChDesc[Instance].Atten);
	break;
      case ChLoLim:
	DataOn	= BitValue(ChDesc[Instance].OnLow, ChDesc[Instance].Atten);
	DataOff	= BitValue(ChDesc[Instance].OffLow, ChDesc[Instance].Atten);
	break;
      case ChMeas:
	break;
      case CrMargNorm:
	ShmStatus   = (int32 *)&ShPwrState->DCCrate[Instance].Margin;
	ShmDataOn   = (int32)Nominal; 
	ShmDataOff  = (int32)Nominal; 
	ShmDataMask = ~(int32)7; 
	break;
      case CrMargHigh:
	ShmStatus   = (int32 *)&ShPwrState->DCCrate[Instance].Margin;
	ShmDataOn   = (int32)High; 
	ShmDataOff  = (int32)Nominal; 
	ShmDataMask = ~(int32)7; 
	break;
      case CrMargLow:
	ShmStatus   = (int32 *)&ShPwrState->DCCrate[Instance].Margin;
	ShmDataOn   = (int32)Low; 
	ShmDataOff  = (int32)Nominal; 
	ShmDataMask = ~(int32)7; 
	break;
      case CrSwState:
	ShmStatus = (int32 *)&ShPwrState->DCCrate[Instance].SwitchState;
	if (SimulateMode)
	    if (ProperDCCrate((DCCrate)Instance))
		Write(this, DataOn);
	break;
      case CrOSInt:
      case CrSwInt:
      case CrTempInt:
	ShmStatus = (int32 *)&ShPwrState->DCCrate[Instance].IntStatus;
	break;
      case CrOSMask:
      case CrTempMask:
	ShmStatus = (int32 *)&ShPwrState->DCCrate[Instance].IntMasks;
        ShmDataMask = ~ShmDataOff;
	break;
      case CrIntRef1:
      case CrIntRef2:
	ShmStatus = (int32 *)&ShPwrState->DCCrate[Instance].IntRef;
	break;
      case CrDCEn:
	ShmStatus = (int32 *)&ShPwrState->DCCrate[Instance].DCEnState;
	if (SimulateMode)
	    Write(this, DataOn);
	break;
      case CrDigEn:
	ShmStatus = (int32 *)&ShPwrState->DCCrate[Instance].DigEnState;
	if (SimulateMode)
	    Write(this, DataOn);
	break;
      case CrAnaEn:
	ShmStatus = (int32 *)&ShPwrState->DCCrate[Instance].AnaEnState;
	if (SimulateMode)
	    Write(this, DataOn);
	break;
      case CrUtilEn:
	ShmStatus = (int32 *)&ShPwrState->DCCrate[Instance].UtilEnState;
	break;
      case ACEn:
	ShmStatus = (int32 *)&ShPwrState->ACCrate[Instance].ACEnState;
	if (SimulateMode)
	    Write(this, DataOn);
	break;
      case SysBdID:
	ShmStatus = (int32 *)&ShPwrState->PwrBdID.Value;
	sprintf(ShPwrState->PwrBdID.Name, "Bd ID");
	ShmDataMask = -1;
	if (SimulateMode)
	    Write(this, (int32)0x96710CF1);
	ShmDataOn  = Read(this);
	ShmDataOff = Read(this);
	break;
      case SysClk:
	ShmStatus = (int32 *)&ShPwrState->ClockState.Value;
        sprintf(ShPwrState->ClockState.Name, "Clock State");
	break;
      case SysID:
	ShmStatus = (int32 *)&ShPwrState->SysID.Value;
	sprintf(ShPwrState->SysID.Name, "System ID");
	if (SimulateMode)
	    if (DNTSys)
		Write(this, (int32)DeltaNT);
	    else if (D50Sys)
		Write(this, (int32)Delta50);
	    else if (D100Sys)
		Write(this, (int32)Delta100);
	ShmDataOn  = Read(this);
	ShmDataOff = Read(this);
	break;
      case SysMeasVal:
	break;
      case SysEmOffClear:
      case SysEmOffHalt:
      case SysEmOffSend:
      case SysEmOff:
	ShmStatus = (int32 *)&ShPwrState->EmergencyOff;
	break;
      case SysOSInt:
      case SysTempInt:
      case SysIInt:
      case SysVInt:
      case SysCrSwInt:
      case SysSwInt:
      case SysInt:
	ShmStatus = (int32 *)&ShPwrState->SysIntStatus.Value;
        sprintf(ShPwrState->SysIntStatus.Name, "Int Status");
	break;
      case SysOSMask:
      case SysTempMask:
      case SysIMask:
      case SysVMask:
      case SysCrSwMask:
      case SysSwMask:
      case SysEmOffMask:
      case SysVMEIntMask:
      case SysMask:
	ShmStatus = (int32 *)&ShPwrState->SysIntMasks.Value;
        sprintf(ShPwrState->SysIntMasks.Name, "Int Masks");
	break;
      case LastReg:
	break;
    }  //  switch(Reg)
}  //  PwrReg::PwrReg(RegType Reg, int32 Inst = -1):()


PwrPtr::~PwrPtr()
{
    PwrReg * Current;
    PwrReg * Hold;

    Current = Last;
    while (Current != NULL)
    {
	Hold = Current->Previous;
	delete(Current);
	Current	= Hold; 
	RegCnt -= 1; 
    }  //  while (Current->Previous != NULL) 
}  //  PwrPtr::~PwrPtr()

void PwrPtr::PtrApp(PwrReg * Reg)
{
    if ((First == NULL) || (Last == NULL))
    {
	First	      = Reg;
	Last	      = Reg;
	Reg->Next     = NULL;
	Reg->Previous = NULL; 
    }  //  if ((First == NULL) || (Last == NULL))
    else
    {
	Last->Next    = Reg;
	Reg->Previous = Last;
	Reg->Next     = NULL;
	Last	      = Reg; 
    }  //  else (!((First == NULL) || (Last == NULL)))
    RegCnt += 1; 
}  //  void PwrPtr::PtrApp(PwrReg * Reg)

void PwrPtr::PtrDel(PwrReg * Reg)
{
    if (Reg == First)
    {
	First		= Reg->Next;
	First->Previous	= NULL;
    }  //  if (Reg == First)
    else if (Reg == Last)
    {
	Last	   = Reg->Previous;
	Last->Next = NULL;
    }  //  else if (Reg == Last)
    else
    {
	Reg->Previous->Next = Reg->Next;
	Reg->Next->Previous = Reg->Previous; 
    }  //  else
    delete(Reg);
    RegCnt -= 1; 
}  //  void PwrPtr::PtrDel(PwrReg * Reg)

PwrSubSys::PwrSubSys(char * Nm)
{
    Name = new char[strlen(Nm)+1];
    strncpy(Name,Nm,strlen(Nm)+1);
}  //  void PwrSubSys::PwrSubSys(char * Nm)

PwrSubSys::PwrSubSys(char * Nm, PwrReg * Reg)
{
    Name = new char[strlen(Nm)+1];
    strncpy(Name,Nm,strlen(Nm)+1);
    PtrApp(Reg);
    UpdateShmData();
}  //  void PwrSubSys::PwrSubSys(char * Nm)

void PwrSubSys::TurnIt(OnOffData OnOff)
{
    PwrReg * CurReg;
    if (OnOff)
    {
	CurReg = First;
	while (CurReg != NULL)
	{
	    Write(CurReg, OnOff);
	    CurReg = CurReg->Next; 
	}  //  while (CurReg != NULL)
    }  //  if (OnOff)
    else
    {
	CurReg = Last;
	while (CurReg != NULL)
	{
	    Write(CurReg, OnOff);
	    CurReg = CurReg->Previous; 
	}  //  while (CurReg != NULL)
    }  //  if (OnOff) else
    UpdateShmData();
}  //  void PwrSubSys::Write(OnOffData OnOff)

void PwrSubSys::UpdateShmData()
{
    PwrReg * CurReg = First;
    while (CurReg != NULL)
    {
	UpdateShmStatus(CurReg);
	CurReg = CurReg->Next; 
    }  //  while (CurReg != NULL)
}  //  void PwrSubSys::UpdateShmData()
