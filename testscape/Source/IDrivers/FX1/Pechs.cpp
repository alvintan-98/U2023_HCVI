

#include "Pechs.h"
#include "InstrumentConfig.h"
#include "../StepBusIo.h"


#define BOARD_ID						0x0000
#define INVENTORY_EEPROM					0x0001
#define BUS_INTERFACE_FPGA_REV					0x0008
#define REG_CAPTURE_FPGA_REV					0x0028
#define VIRTUAL_SLOT_REGISTER					0x000e
#define REG_CAPTURE_VIRTUAL_SLOT_REGISTER        		0x002e
#define BOARD_RESET_REGISTER					0x000f

//Board SyncBus enable register  0x00C
#define SYNCBUS_ENABLE      0xC

//Virtual slot map
//format: {physical slot,virtual slot}
//table should sorted by physical slot in ascending order
//however {-1,-1} should be the last entry that marks end of table.
static int exPechsVirtualSlotMap[33][2]={{13,6},{14,4},{15,2},{16,0},{18,1},{19,3},{20,5},{21,7},
				    {45,14},{46,12},{47,10},{48,8},{50,9},{51,11},{52,13},{53,15}, 
				    {77,22},{78,20},{79,18},{80,16},{82,17},{83,19},{84,21},{85,23}, 
				    {109,30},{110,28},{111,26},{112,24},{114,25},{115,27},{116,29},{117,31}, 
				    {-1,-1}};

static int mx20cPechsVirtualSlotMap[33][2] ={{13,7},{14,5},{15,2},{16,0},{18,1},{19,3},{20,4},{21,6},
				    {45,14},{46,12},{47,10},{48,8},{50,9},{51,11},{52,13},{53,15}, 
				    {77,22},{78,20},{79,18},{80,16},{82,17},{83,19},{84,21},{85,23}, 
				    {109,30},{110,28},{111,26},{112,24},{114,25},{115,27},{116,29},{117,31}, 
				    {-1,-1}};

static int (*pechsVirtualSlotMap)[33][2] = NULL;

static void PecHsCheckVirtualSlotMap()
{
    if (pechsVirtualSlotMap==NULL) {
	if (StiIDriver::GetSysType()==SYS_MX20C)
	    pechsVirtualSlotMap=&mx20cPechsVirtualSlotMap;
	else
	    pechsVirtualSlotMap=&exPechsVirtualSlotMap;
    }
}



STISTATUS StiPechs::BoardReset (UINT slot) 
{
    WriteRegister (slot, BOARD_RESET_REGISTER,   0x4); //Requires 0.5 sec delay afterwards
    return STISTATUS_OK; 
}

STISTATUS StiPechs::AllBoardReset()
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

STISTATUS StiPechs::BoardInit (UINT slot) 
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

BOOL      StiPechs::IsThis (UINT slot) {return (GetBoard(slot) != NULL);}

void StiPechs::SetupBoards (void) 
{
    StiInstrumentConfig* testerConfig = GetInstrumentConfig();
    
    if (testerConfig) {
	int virtSlot=0;
	int counter = 0;
	
	PecHsCheckVirtualSlotMap();
	
	for (int i = 0 ; i < OEM_TOTAL_SLOTS ; i++) {
	    TESTHEAD_SLOT_TYPE slotType = testerConfig->GetTHSlotType(i);
	    if (slotType == TH_SLOT_PECHS) {
		while ((*pechsVirtualSlotMap)[counter][0]!=i && (*pechsVirtualSlotMap)[counter][0]!=-1)
		    counter++;
		SetVirtualSlot(i, (*pechsVirtualSlotMap)[counter][1]);
		if ((*pechsVirtualSlotMap)[counter][1]==-1)	{
		    char buf[1024];
		    sprintf(buf,"PECFX found in slot %d. This is invalid configuration.",i);
		    TraceDriver(buf);
		}
	    }			
	}
    }
}

// Internal
StiPechsBoard* StiPechs::GetBoard (UINT slot)
{
    return (StiPechsBoard*)GetTestHeadBoard (slot, TH_SLOT_PECHS);
}

void StiPechs::SetVirtualSlot(int slot, int virtSlot)
{
    StiPechsBoard* board = GetBoard(slot);
    if (board) {
	board->SetVirtualSlot(virtSlot);
    }
}

int StiPechs::GetVirtualSlot(int slot)
{
    StiPechsBoard* board = GetBoard(slot);
    if (board)	{
	return board->GetVirtualSlot();
    }
    else
	return -1;
}

STISTATUS StiPechs::EnableHugeBox (UINT slot) 
{
    StiPechsBoard* board = GetBoard(slot);
    if (board) {
	int virtSlot = board -> GetVirtualSlot();
	if (virtSlot>=0 && virtSlot < 128) {
	    WriteRegister (slot, VIRTUAL_SLOT_REGISTER,   0x8000 | virtSlot);
	    WriteRegister (slot, REG_CAPTURE_VIRTUAL_SLOT_REGISTER,   0x8000 | virtSlot);
	    board->SetHugeBoxEnabled(TRUE);
	    return STISTATUS_OK; 
	}
	else {
	    char buf [256];
	    sprintf(buf,"PECHS Virtual slot table value out of bounds: slot %d value: %d", slot, virtSlot);
	    TraceDriver(buf);
	}
    }
    return STISTATUS_ERROR;
}

STISTATUS StiPechs::DisableHugeBox (UINT slot) 
{
    StiPechsBoard* board = GetBoard(slot);
    if (board) {
	WriteRegister (slot, VIRTUAL_SLOT_REGISTER,   0x0);
	WriteRegister (slot, REG_CAPTURE_VIRTUAL_SLOT_REGISTER,   0x0);
	board->SetHugeBoxEnabled(FALSE);
	return STISTATUS_OK; 
    }
    return STISTATUS_ERROR;
}

STEPREG StiPechs::ReadInterfaceFpgaRev (UINT slot) 
{
    STEPREG fpgaRev;
    ReadRegister (slot, BUS_INTERFACE_FPGA_REV, &fpgaRev);
    return fpgaRev;
}

STISTATUS StiPechs::FPGARev (UINT slot, UINT FPGA, char* name, int* rev)
{
    STISTATUS status = STISTATUS_ERROR;
    *name = '\0';
    *rev = -1;
    STEPREG reg;
    if (FPGA == 0)
        status = FPGARev(slot, FPGA, name, rev);
    else if (FPGA == 1) {
        strcpy (name, "Register Capture");
        ReadRegister (slot, REG_CAPTURE_FPGA_REV, &reg);
        *rev = reg;
        status = STISTATUS_OK;
    }
    return status;
}

//line is 0 based here
STISTATUS StiPechs::SyncBusDrive(UINT slot, unsigned short line)
{
    unsigned short regVal, newVal, mask;
    StiPechsBoard* board = GetBoard(slot);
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

STISTATUS StiPechs::SyncBusReceive(UINT slot, unsigned short line)
{
    unsigned short regVal, newVal, mask;
    StiPechsBoard* board = GetBoard(slot);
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

STISTATUS StiPechs::SyncBusDisconnectReceive(UINT slot, unsigned short line)
{
    unsigned short regVal, newVal, mask;
    StiPechsBoard* board = GetBoard(slot);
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

STISTATUS StiPechs::SyncBusDisconnectDrive(UINT slot, unsigned short line)
{
    unsigned short regVal, newVal, mask;
    StiPechsBoard* board = GetBoard(slot);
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
