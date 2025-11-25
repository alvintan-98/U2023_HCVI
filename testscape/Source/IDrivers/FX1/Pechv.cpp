/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */


#include "Pechv.h"
#include "InstrumentConfig.h"
#include "../StepBusIo.h"


#define BOARD_ID								0x0000
#define INVENTORY_EEPROM						0x0001
#define BUS_INTERFACE_FPGA_REV					0x0008
#define REG_CAPTURE_FPGA_REV					0x0028
#define VIRTUAL_SLOT_REGISTER					0x000e
#define REG_CAPTURE_VIRTUAL_SLOT_REGISTER		0x002e
#define BOARD_RESET_REGISTER					0x000f

//Board SyncBus enable register  0x00C
#define SYNCBUS_ENABLE      0xC

//Virtual slot map
//format: {physical slot,virtual slot}
//table should sorted by physical slot in ascending order
//however {-1,-1} should be the last entry that marks end of table.
static int exPechvVirtualSlotMap[33][2]={{13,6},{14,4},{15,2},{16,0},{18,1},{19,3},{20,5},{21,7},
				    {45,14},{46,12},{47,10},{48,8},{50,9},{51,11},{52,13},{53,15}, 
				    {77,22},{78,20},{79,18},{80,16},{82,17},{83,19},{84,21},{85,23}, 
				    {109,30},{110,28},{111,26},{112,24},{114,25},{115,27},{116,29},{117,31}, 
				    {-1,-1}};

static int mx20cPechvVirtualSlotMap[33][2] ={{13,7},{14,5},{15,2},{16,0},{18,1},{19,3},{20,4},{21,6},
				    {45,14},{46,12},{47,10},{48,8},{50,9},{51,11},{52,13},{53,15}, 
				    {77,22},{78,20},{79,18},{80,16},{82,17},{83,19},{84,21},{85,23}, 
				    {109,30},{110,28},{111,26},{112,24},{114,25},{115,27},{116,29},{117,31}, 
				    {-1,-1}};

static int (*pechvVirtualSlotMap)[33][2] = NULL;

static void PecHvCheckVirtualSlotMap()
{
	if (pechvVirtualSlotMap==NULL)
	{
		if (StiIDriver::GetSysType()==SYS_MX20C)
			pechvVirtualSlotMap=&mx20cPechvVirtualSlotMap;
		else
			pechvVirtualSlotMap=&exPechvVirtualSlotMap;
	}
}



STISTATUS StiPechv::BoardReset (UINT slot) 
{
	WriteRegister (slot, BOARD_RESET_REGISTER,   0x4); //Requires 0.5 sec delay afterwards
	return STISTATUS_OK; 
}

STISTATUS StiPechv::AllBoardReset()
{
    STISTATUS status = STISTATUS_ERROR;
    int i;
    for (i = 0 ; i < OEM_TOTAL_SLOTS ; i++)
        if (IsThis(i))
        {
            BoardReset(i);
            status = STISTATUS_OK;
        }
    return status;
}

STISTATUS StiPechv::BoardInit (UINT slot) 
{
	STISTATUS result;

	if (GetVirtualSlot(slot)>=0)
		result=EnableHugeBox(slot);
	else
		result=DisableHugeBox(slot);
		
	//initialize syncbus enable register				
	WriteRegister (slot, SYNCBUS_ENABLE, 0x0); 
	return result; //Put all init code here?
}

BOOL      StiPechv::IsThis (UINT slot) {return (GetBoard(slot) != NULL);}


void StiPechv::SetupBoards (void) 
{
    StiInstrumentConfig* testerConfig = GetInstrumentConfig();
	if (testerConfig) 
	{
		int virtSlot=0;
		int counter = 0;

		PecHvCheckVirtualSlotMap();

		for (int i = 0 ; i < OEM_TOTAL_SLOTS ; i++) 
		{
            TESTHEAD_SLOT_TYPE slotType = testerConfig->GetTHSlotType(i);
			if (slotType == TH_SLOT_PECHV) 
			{
				while ((*pechvVirtualSlotMap)[counter][0]!=i && (*pechvVirtualSlotMap)[counter][0]!=-1)
					counter++;
				SetVirtualSlot(i, (*pechvVirtualSlotMap)[counter][1]);
				if ((*pechvVirtualSlotMap)[counter][1]==-1)
				{
					char buf[1024];
					sprintf(buf,"PECFX found in slot %d. This is invalid configuration.",i);
					TraceDriver(buf);
				}
			}			
		}
	}
}

// Internal


StiPechvBoard* StiPechv::GetBoard (UINT slot)
{
	return (StiPechvBoard*)GetTestHeadBoard (slot, TH_SLOT_PECHV);
}

 void StiPechv::SetVirtualSlot(int slot, int virtSlot)
 {
	StiPechvBoard* board = GetBoard(slot);
	if (board)
	{
		board->SetVirtualSlot(virtSlot);
	}
 }

 int StiPechv::GetVirtualSlot(int slot)
 {
	StiPechvBoard* board = GetBoard(slot);
	if (board)
	{
		return board->GetVirtualSlot();
	}
	else
		return -1;
 }

STISTATUS StiPechv::EnableHugeBox (UINT slot) 
{
	StiPechvBoard* board = GetBoard(slot);
	if (board)
	{
		int virtSlot = board -> GetVirtualSlot();
		if (virtSlot>=0 && virtSlot < 128)
		{
			WriteRegister (slot, VIRTUAL_SLOT_REGISTER,   0x8000 | virtSlot);
			WriteRegister (slot, REG_CAPTURE_VIRTUAL_SLOT_REGISTER,   0x8000 | virtSlot);
			board->SetHugeBoxEnabled(TRUE);
			return STISTATUS_OK; 
		}
		else
		{
			char buf [256];
			sprintf(buf,"PECHV Virtual slot table value out of bounds: slot %d value: %d",slot, virtSlot);
			TraceDriver(buf);
		}
	}
    return STISTATUS_ERROR;
}

STISTATUS StiPechv::DisableHugeBox (UINT slot) 
{
	StiPechvBoard* board = GetBoard(slot);
	if (board)
	{
			WriteRegister (slot, VIRTUAL_SLOT_REGISTER,   0x0);
			WriteRegister (slot, REG_CAPTURE_VIRTUAL_SLOT_REGISTER,   0x0);
			board->SetHugeBoxEnabled(FALSE);
			return STISTATUS_OK; 
	}
	return STISTATUS_ERROR;
}

STEPREG StiPechv::ReadInterfaceFpgaRev (UINT slot) 
{
    STEPREG fpgaRev;
    ReadRegister (slot, BUS_INTERFACE_FPGA_REV, &fpgaRev);
    return fpgaRev;
}

STISTATUS StiPechv::FPGARev (UINT slot, UINT FPGA, char* name, int* rev)
{
    STISTATUS status = STISTATUS_ERROR;
    *name = '\0';
    *rev = -1;
    STEPREG reg;
    if (FPGA == 0)
        status = FPGARev(slot, FPGA, name, rev);
    else if (FPGA == 1)
    {
        strcpy (name, "Register Capture");
        ReadRegister (slot, REG_CAPTURE_FPGA_REV, &reg);
        *rev = reg;
        status = STISTATUS_OK;
    }
    return status;
}

//line is 0 based here
STISTATUS StiPechv::SyncBusDrive(UINT slot, unsigned short line)
{
	unsigned short regVal, newVal, mask;
	StiPechvBoard* board = GetBoard(slot);
	if (board) {
		SyncBusDisconnectAllDrivers(slot, line); // disconnect everyone else who is driving the line
		//[0..7] - drive, [8..15] - receive
		regVal = GetShadowedRegister(slot, SYNCBUS_ENABLE);
		//enable drive bit
		newVal = regVal | ( 1 << line);
		//disable receive bit		
		mask = 1 << (line + 8);
		newVal = newVal & ( ~mask);
		
		WriteRegister (slot, SYNCBUS_ENABLE, newVal);
		return STISTATUS_OK; 
	}
	return STISTATUS_ERROR;
}

STISTATUS StiPechv::SyncBusReceive(UINT slot, unsigned short line)
{
	unsigned short regVal, newVal, mask;
	StiPechvBoard* board = GetBoard(slot);
	if (board) {
		//[0..7] - drive, [8..15] - receive
		regVal = GetShadowedRegister(slot, SYNCBUS_ENABLE);
		//disable drive bit
		mask = 1 << line;		
		newVal = regVal & (~mask);
		//enable receive bit		
		newVal = newVal | (1 << (line+8));
		
		WriteRegister (slot, SYNCBUS_ENABLE, newVal);
		return STISTATUS_OK; 
	}
	return STISTATUS_ERROR;
}

STISTATUS StiPechv::SyncBusDisconnectReceive(UINT slot, unsigned short line)
{
	unsigned short regVal, newVal, mask;
	StiPechvBoard* board = GetBoard(slot);
	if (board) {
		//[0..7] - drive, [8..15] - receive
		regVal = GetShadowedRegister(slot, SYNCBUS_ENABLE);
		//disable receive bit		
		mask = 1 << (line + 8);
		newVal = regVal & ( ~mask);
		
		WriteRegister (slot, SYNCBUS_ENABLE, newVal);
		return STISTATUS_OK; 
	}
	return STISTATUS_ERROR;
}

STISTATUS StiPechv::SyncBusDisconnectDrive(UINT slot, unsigned short line)
{
	unsigned short regVal, newVal, mask;
	StiPechvBoard* board = GetBoard(slot);
	if (board) {
		//[0..7] - drive, [8..15] - receive
		regVal = GetShadowedRegister(slot, SYNCBUS_ENABLE);
		//disable drive bit
		mask = 1 << line;		
		newVal = regVal & (~mask);
		
		WriteRegister (slot, SYNCBUS_ENABLE, newVal);
		return STISTATUS_OK; 
	}
	return STISTATUS_ERROR;
}
