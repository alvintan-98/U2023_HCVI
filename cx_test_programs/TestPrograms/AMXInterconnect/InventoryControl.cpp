/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */
// =========================================================================

#include "stdafx.h"
#include "TestExecApi.h"
#include "i_square_c.h"
#include "InventoryControl.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

// This code serves the following purposes
// 1. To identify that a test module type is of the correct type for the instrument in a given slot during interconnect
// 2. To allow for the enumeration and indication of all slot Instruments and test modules for inventory listing purposes

const char instrument_to_testModule [][4][30] =
{   // instrumentPN, inst description, test module part number, test module description
	
	"974-0122-00",	"OVI",  "956-0000-00", "OVIVI16HVVI test module",
	"974-0230-00",	"VI16", "956-0001-00", "OVIVI16HVVI test module",
	"974-0259-00",	"HVVI",	"956-0002-00", "OVIVI16HVVI test module",
	"974-0273-00",	"PPVI", "956-0003-00", "PPVI test module",
	"974-0241-00",	"HSDIG", "956-0004-00", "DSPLO test module",
	"974-0250-00",	"HSAWG", "956-0004-00", "DSPHI test module",
	"974-0120-01",	"14bitDIG", "956-0006-00", "DSPLO test module",
	"974-0120-00",	"12bitDIG", "956-0007-00", "DSPLO test module",
	"974-0121-01",	"14bitAWG", "956-0008-00", "DSPLO test module",
	"974-0121-00",	"12bitAWG", "956-0009-00", "DSPLO test module",
	"974-0218-01",	"DSQw/TMU", "956-0010-00", "DSQ test module",
	"974-0217-00",	"DPC",		"956-0011-00", "DPC/HVDP test module",
	"974-0242-00",	"HVDP",		"956-0011-00", "DPC/HVDP test module", 
	"974-0162-00",	"SBA",		"956-1111-01", "SBA test module",
	0,	0,	0,	0
};	

bool TestModuleMatchesInstrument (iic &I2C, int Slot, instrumentToModule * itm)
{
	int i = 0;
	StiFlashHeader inst;

	// get instrument and test module info
	itm->instrumentPresent =  sba->IsThis(Slot) ?  true : false;
	if (itm->instrumentPresent) sba->ReadEEPromHeader(Slot, inst);
	itm->testModulePresent = I2C.PCA9501_Read_BoardInfo(Slot, &itm->cxSumOfModuleOK) ? true : false; 
	
	// Check for a valid test module
	if (itm->testModulePresent)
	{	sprintf (itm->tmFullPNRead, "%s-%s", I2C.m_iicEEPROM.partnumber, I2C.m_iicEEPROM.version);
		i=0;
		while (1)
		{	if (!strcmp(&instrument_to_testModule[i][TM_PN][0], itm->tmFullPNRead)) 
			{	itm->testModuleValid = true;
				sprintf(itm->tmDescription, "%s", &instrument_to_testModule[i][TM_DESCRIP][0]);		
				sprintf(itm->tmFullPN, "%s", &instrument_to_testModule[i][TM_PN][0]);
				
				break;
			}
			if (instrument_to_testModule[i][TM_PN][0] == 0)
			{	itm->testModuleValid = false;
				break;
			}
			i++;
		}
	}
	// Check for a valid instrument
	if (itm->instrumentPresent)
	{	sprintf (itm->instFullPNRead, "%s-%s", inst.GetPartNumber(), inst.GetBoardVersion());
		i=0;
		while (1)
		{	if (!strcmp(&instrument_to_testModule[i][INST_PN][0], itm->instFullPNRead)) 
			{	itm->instrumentValid = true;
				sprintf(itm->instDescription, "%s", &instrument_to_testModule[i][INST_DESCRIP][0]);	
				sprintf(itm->instFullPN, "%s", &instrument_to_testModule[i][INST_PN][0]);	
				break;
			}
			if (instrument_to_testModule[i][INST_PN][0] == 0)
			{	itm->instrumentValid = false;
				break;
			}
			i++;
		}	
	}
	
	if (itm->instrumentValid && itm->testModuleValid) // check module read to module listed according to instrument
	{   if (!strcmp(&instrument_to_testModule[i][TM_PN][0], itm->tmFullPNRead))
			itm->instrumentAndModuleReadyToUse = true;
		else
			itm->instrumentAndModuleReadyToUse = false;
	}
	else
		itm->instrumentAndModuleReadyToUse = false;


return itm->instrumentAndModuleReadyToUse;
}
