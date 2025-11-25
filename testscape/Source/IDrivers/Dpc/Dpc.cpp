/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

//---------------------------------------------------------------------------
// OVI api level for StepTech OEM system.
// 
// This modules essential function is to lookup and translate PinMap
// entries into a multisite list of slot/pin combinations.
//
// PinMaps are specified by name (CString&), index (int), and class (StiPinMap&).
// A straight pass through call is also provided.
//---------------------------------------------------------------------------

#include "Dpc.h"

#include "InstrumentConfig.h"


// Example API functions
// Required base class overrides.
STISTATUS StiDpc::BoardInit (UINT slot)
{
   // STISTATUS status = DpcBoardInit(slot); //that level doesnt know about DpcSys
	STISTATUS status = STISTATUS_ERROR;
	if (dpcInstance[slot] != NULL){
		dpcInstance[slot]->Init();
		status = STISTATUS_OK;
	}
	return status;
}


BOOL StiDpc::SyncShadow (UINT slot)
{
    return DpcSyncShadow (slot);
}

STISTATUS StiDpc::FPGARev (UINT slot, UINT FPGA, char* name, int* rev)
{
    STISTATUS status = STISTATUS_ERROR;
    *name = '\0';
    *rev = -1;
    STEPREG reg;
	STEPREG mask = 0xFF00;
    if (FPGA == 0)
        status = StiIDriver::FPGARev(slot, FPGA, name, rev);
    else 
	{
		if ( GetDpcBoard(slot) != NULL )
		{
			if (FPGA == 1)
			{
				strcpy (name, "SVM");
				reg = GetDpcBoard(slot)->BaseBoard()->GetReg ((DPC_SVM_STATUS));
				reg = (reg & mask) >> 8;
				*rev = reg;
				status = STISTATUS_OK;
			}
			else if (FPGA == 2)
			{
				strcpy (name, "LVM");
				reg = GetDpcBoard(slot)->BaseBoard()->GetReg ((DPC_LVM_STATUS));
				reg = (reg & mask) >> 8;
				*rev = reg;
				status = STISTATUS_OK;
			}
			else if (FPGA == 3)
			{
				strcpy (name, "HRAM");
				reg = GetDpcBoard(slot)->BaseBoard()->GetReg ((DPC_HRAM_STATUS));
				reg = (reg & mask) >> 8;
				*rev = reg;
				status = STISTATUS_OK;
			}
			else if (FPGA == 4)
			{
				strcpy (name, "RRAM");
				reg = GetDpcBoard(slot)->BaseBoard()->GetReg ((DPC_RRAM_STATUS));
				reg = (reg & mask) >> 8;
				*rev = reg;
				status = STISTATUS_OK;
			}
			else if (FPGA == 5)
			{
				strcpy (name, "TMU SYNC");
				reg = GetDpcBoard(slot)->BaseBoard()->GetReg ((DPC_TMU_SYNC_STATUS));
				reg = (reg & mask) >> 8;
				*rev = reg;
				status = STISTATUS_OK;
			}
		}
    }
    return status;
}

BOOL StiDpc::IsDpc (UINT slot)
{
    if (slot < OEM_TOTAL_SLOTS)
        if (DpcGetTestHeadBoard(slot))
            return TRUE; 
    return FALSE;
}

BOOL StiDpc::IsThis (UINT slot)
{
    return IsDpc(slot);
}

StiDpcBoard* StiDpc::GetBoard (UINT slot)
{
    return DpcGetTestHeadBoard (slot);
}

void StiDpc::SetupBoards ()
{
    StiInstrumentConfig* testerConfig = GetInstrumentConfig();
    StiInstrumentConfig& testerConfiguration = *testerConfig;

	int i,j;
    for (i = 0 ; i < OEM_TOTAL_SLOTS ; i++)
		SetBoard (i, FALSE);

	if (testerConfig) {
        for (i = 0 ; i < OEM_TOTAL_SLOTS ; i++) {
            TESTHEAD_SLOT_TYPE slotType = testerConfiguration.GetTHSlotType(i);
			//only dpc boards with the dsq in the same cage will be initialized
			if (slotType == TH_SLOT_DSQ) {
				for (j = 0 ; j < OEM_TOTAL_SLOTS ; j++) {
					//if j and i belong to the same cage
					if ( (j>>5) == (i>>5) ){
						TESTHEAD_SLOT_TYPE slotType = testerConfiguration.GetTHSlotType(j);
    					if ( (slotType == TH_SLOT_DPC) || (slotType == TH_SLOT_DPC2) ) {
    						SetBoard (j, TRUE);
							((StiDpcBoard*) testerConfiguration.GetTHBoardPtr(j))->SetDsqSlot(i);
						}
					}
				}
			}
    	}
	}
}

void StiDpc::SetBoard (UINT slot, BOOL in)
{
	if ((slot >= 0)&&(slot<OEM_TOTAL_SLOTS)){
		if (in){
			if (dpcInstance[slot] == NULL){
				dpcInstance[slot] = new DpcSys (slot);
				dpc_cards[dpc_count] = dpcInstance[slot];
				dpc_count++;
			}
		}else {
			if (dpcInstance[slot] != NULL){
				delete dpcInstance[slot];
				dpcInstance[slot] = NULL;
				dpc_count--;
				dpc_cards[dpc_count] = NULL;
			}
		}
	}

}


DpcSys * StiDpc::GetDpcBoard(UINT slot)
{
	return dpcInstance[slot];
}


