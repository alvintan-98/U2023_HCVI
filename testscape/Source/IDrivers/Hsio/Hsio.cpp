

#include "Hsio.h"
#include "InstrumentConfig.h"
#include "../StepBusIo.h"


#define BOARD_ID                      0x0000
#define INVENTORY_EEPROM              0x0001
#define INTERRUPT_ENABLE              0x0002
#define IRQ_SELECT                    0x0003
#define BUS_INTERFACE_FPGA_REV        0x0008
#define JTAG_PROM                     0x0009
#define BI_FPGA_TEST                  0x000A
#define BOARD_CONTROL                 0x000B
#define SYNCBUS_ENABLE                0x000C
#define SYNCBYS_READBACK              0x000D
#define VIRTUAL_SLOT_REGISTER         0x000E
#define BOARD_RESET_REGISTER          0x000F
#define SYNCBYS_DRIVE_CONFIG          0x0010
#define SYNCBYS_RECEIVE_CONFIG 	      0x0011
#define SD_FPGA_REV                   0x0012
#define SD_FPGA_TEST                  0x0013
#define SD_RAM_BURST_COUNT            0x0014
#define SD_RAM_INDEX_HIGH             0x0015
#define SD_RAM_INDEX_LOW              0x0016
#define SD_RAM_DATA                   0x0017
#define CHANNEL_ID_SELECT             0x0018
#define CHANNEL_SELECT_CONTROL        0x0019
#define CHANNEL_SELECT_HIGH           0x001A
#define CHANNEL_SELECT_LOW            0x001B
//#define REG_CAPTURE_VIRTUAL_SLOT_REGISTER       0x002e

//Virtual slot map
//format: {physical slot,virtual slot}
//table should sorted by physical slot in ascending order
//however {-1,-1} should be the last entry that marks end of table.
static int exHsioVirtualSlotMap[9][2]={{ 13,  0},{ 21, 1},
                                       { 45,  2},{ 53, 3}, 
                                       { 77,  4},{ 85, 5}, 
                                       {109,  6},{117, 7}, 
                                       { -1, -1}};

static int (*hsioVirtualSlotMap)[9][2] = NULL;

static void HsioCheckVirtualSlotMap()
{
    if (hsioVirtualSlotMap==NULL) {
       hsioVirtualSlotMap=&exHsioVirtualSlotMap;
    }
}


STISTATUS StiHsio::BoardReset (UINT slot) 
{
    WriteRegister (slot, BOARD_RESET_REGISTER,   0x4); //Requires 0.5 sec delay afterwards
    return STISTATUS_OK; 
}

STISTATUS StiHsio::AllBoardReset()
{
    STISTATUS status = STISTATUS_ERROR;
    int i;
    for (i = 0 ; i < OEM_TOTAL_SLOTS ; i++)
        if (IsThis(i)) {
            BoardReset(i);
            status = STISTATUS_OK;
        }
    return status;
}

STISTATUS StiHsio::BoardInit (UINT slot) 
{
    STISTATUS result;
    
    if (GetVirtualSlot(slot)>=0)
	result=EnableHugeBox(slot);
    else
	result=DisableHugeBox(slot);
    
    //initialize syncbus enable register				
//May not be needed for HSIO
    WriteRegister (slot, SYNCBUS_ENABLE, 0x0); 
    return result; //Put all init code here?
}

BOOL      StiHsio::IsThis (UINT slot) {return (GetBoard(slot) != NULL);}

void StiHsio::SetupBoards (void) 
{
    StiInstrumentConfig* testerConfig = GetInstrumentConfig();
    
    if (testerConfig) {
	int virtSlot=0;
	int counter = 0;
	
	HsioCheckVirtualSlotMap();
	
	for (int i = 0 ; i < OEM_TOTAL_SLOTS ; i++) {
	    TESTHEAD_SLOT_TYPE slotType = testerConfig->GetTHSlotType(i);
	    if (slotType == TH_SLOT_HSIO) {
		while ((*hsioVirtualSlotMap)[counter][0]!=i && (*hsioVirtualSlotMap)[counter][0]!=-1)
		    counter++;
		SetVirtualSlot(i, (*hsioVirtualSlotMap)[counter][1]);
		if ((*hsioVirtualSlotMap)[counter][1]==-1)	{
		    char buf[1024];
		    sprintf(buf,"HSIO found in slot %d. This is invalid configuration.",i);
		    TraceDriver(buf);
		}
	    }			
	}
    }
}

// Internal
StiHsioBoard* StiHsio::GetBoard (UINT slot)
{
    return (StiHsioBoard*)GetTestHeadBoard (slot, TH_SLOT_HSIO);
}

void StiHsio::SetVirtualSlot(int slot, int virtSlot)
{
    StiHsioBoard* board = GetBoard(slot);
    if (board) {
	board->SetVirtualSlot(virtSlot);
    }
}

int StiHsio::GetVirtualSlot(int slot)
{
    StiHsioBoard* board = GetBoard(slot);
    if (board)	{
	return board->GetVirtualSlot();
    }
    else
	return -1;
}

STISTATUS StiHsio::EnableHugeBox (UINT slot) 
{
    StiHsioBoard* board = GetBoard(slot);
    if (board) {
	int virtSlot = board -> GetVirtualSlot();
	if (virtSlot>=0 && virtSlot < 128) {
	    WriteRegister (slot, VIRTUAL_SLOT_REGISTER,   0x8000 | virtSlot);
//	    WriteRegister (slot, REG_CAPTURE_VIRTUAL_SLOT_REGISTER,   0x8000 | virtSlot);
	    board->SetHugeBoxEnabled(TRUE);
	    return STISTATUS_OK; 
	}
	else {
	    char buf [256];
	    sprintf(buf,"HSIO Virtual slot table value out of bounds: slot %d value: %d", slot, virtSlot);
	    TraceDriver(buf);
	}
    }
    return STISTATUS_ERROR;
}

STISTATUS StiHsio::DisableHugeBox (UINT slot) 
{
    StiHsioBoard* board = GetBoard(slot);
    if (board) {
	WriteRegister (slot, VIRTUAL_SLOT_REGISTER,   0x0);
//	WriteRegister (slot, REG_CAPTURE_VIRTUAL_SLOT_REGISTER,   0x0);
	board->SetHugeBoxEnabled(FALSE);
	return STISTATUS_OK; 
    }
    return STISTATUS_ERROR;
}

STEPREG StiHsio::ReadInterfaceFpgaRev (UINT slot) 
{
    STEPREG fpgaRev;
    ReadRegister (slot, BUS_INTERFACE_FPGA_REV, &fpgaRev);
    return fpgaRev;
}

STISTATUS StiHsio::FPGARev (UINT slot, UINT FPGA, char* name, int* rev)
{
    STISTATUS status = STISTATUS_ERROR;
    *name = '\0';
    *rev = -1;
    STEPREG reg;
    if (FPGA == 0)
        status = FPGARev(slot, FPGA, name, rev);
    else if (FPGA == 1) {
        strcpy (name, "SD");
        ReadRegister (slot, SD_FPGA_REV, &reg);
        *rev = reg;
        status = STISTATUS_OK;
    }
    return status;
}

//line is 0 based here
STISTATUS StiHsio::SyncBusDrive(UINT slot, unsigned short line)
{
    unsigned short regVal, newVal, mask;
    StiHsioBoard* board = GetBoard(slot);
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

STISTATUS StiHsio::SyncBusReceive(UINT slot, unsigned short line)
{
    unsigned short regVal, newVal, mask;
    StiHsioBoard* board = GetBoard(slot);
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

STISTATUS StiHsio::SyncBusDisconnectReceive(UINT slot, unsigned short line)
{
    unsigned short regVal, newVal, mask;
    StiHsioBoard* board = GetBoard(slot);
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

STISTATUS StiHsio::SyncBusDisconnectDrive(UINT slot, unsigned short line)
{
    unsigned short regVal, newVal, mask;
    StiHsioBoard* board = GetBoard(slot);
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

// ---------------------------------------------------------------------------
