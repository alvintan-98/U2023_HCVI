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

#include "Dsq.h"
#include "../StepBusIo.h"

#include "InstrumentConfig.h"

//#include "../DynamicDigital/Include/DsqSys.h"

// Required base class overrides.
STISTATUS StiDsq::BoardInit (UINT slot)
{
//    STISTATUS status = DsqBoardInit(slot);
//    return status;
	STISTATUS status = STISTATUS_ERROR;
	if (dsqSet[slot] != NULL){
		STEPREG data;
		ReadRegister(slot, DSQ_MCLOCK_FILTSEL, &data);	// Initialize shadow.
		dsqSet[slot]->Init();
		status = STISTATUS_OK;
	}
	return status;
}

STISTATUS StiDsq::FPGARev (UINT slot, UINT FPGA, char* name, int* rev)
{
    STISTATUS status = STISTATUS_ERROR;
    *name = '\0';
    *rev = -1;
    STEPREG reg;
    if (FPGA == 0)
        status = StiIDriver::FPGARev(slot, FPGA, name, rev);
    else if (FPGA == 1)
    {
        strcpy (name, "Sequencer");
        ReadRegister (slot, DSQ_OFFSET_REVISION, &reg);
        *rev = reg;
        status = STISTATUS_OK;
    }
    return status;
}

BOOL StiDsq::IsDsq (UINT slot)
{
    if (slot < OEM_TOTAL_SLOTS)
        if (DsqGetTestHeadBoard(slot))
            return TRUE; 
    return FALSE;
}

BOOL StiDsq::IsThis (UINT slot)
{
    return IsDsq(slot);
}

StiDsqBoard* StiDsq::GetBoard (UINT slot)
{
    return DsqGetTestHeadBoard (slot);
}


void StiDsq::SetupBoards ()
{
    StiInstrumentConfig* testerConfig = GetInstrumentConfig();
    StiInstrumentConfig& testerConfiguration = *testerConfig;
	int i;

    for (i = 0 ; i < OEM_TOTAL_SLOTS ; i++)
		SetBoard (i, FALSE);
    if (testerConfig)
        for (i = 0 ; i < OEM_TOTAL_SLOTS ; i++)
        {
            TESTHEAD_SLOT_TYPE slotType = testerConfiguration.GetTHSlotType(i);
    		if (slotType == TH_SLOT_DSQ)
	    		SetBoard (i, TRUE);
	    }
}

void StiDsq::SetBoard (UINT slot, BOOL in)
{
	if ((slot >= 0)&&(slot<OEM_TOTAL_SLOTS)){
		if (in){
			if (dsqSet[slot] == NULL){
				dsqSet[slot] = new DsqSys (slot);
				dsq_cards[dsq_count]= dsqSet[slot];
				dsq_count++;
			}
		}else {
			if (dsqSet[slot] != NULL){
				delete dsqSet[slot];
				dsqSet[slot] = NULL;
				dsq_count--;
				dsq_cards[dsq_count]=NULL;
			}
		}
	}
}


STISTATUS StiDsq::ReadTmuEEPromHeader (UINT slot, StiFlashHeader& eeProm)
{
    return ::ReadTmuEEPromHeader (slot, eeProm);
}


BOOL StiDsq::DetectTmu (UINT slot)
{
    return ::DsqDetectTmu (slot);
}

BOOL StiDsq::SyncShadow (UINT slot)
{
    return DsqSyncShadow (slot);
}

