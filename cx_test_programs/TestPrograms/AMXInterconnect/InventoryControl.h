/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */
// =========================================================================

enum INSTTOTM
{	INST_PN,
	INST_DESCRIP,
	TM_PN,
	TM_DESCRIP
};


struct instrumentToModule
{
	char	tmFullPN[40];
	char	instFullPN[40];
	char	tmDescription[40];
	char	instDescription[40];

	char	tmFullPNRead[40];
	char	instFullPNRead[40];
	bool	cxSumOfModuleOK;
	
	bool	instrumentPresent;
	bool	testModulePresent;
	bool	instrumentValid;
	bool	testModuleValid;
	bool	instrumentAndModuleReadyToUse;
};


bool TestModuleMatchesInstrument (iic &I2C, int Slot, instrumentToModule * itm);
