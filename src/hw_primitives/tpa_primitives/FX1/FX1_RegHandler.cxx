#include <hwp.h>

#include <stdio.h>
#include <fcntl.h>
#include <sys/file.h>
#undef PRIVATE
#include <hssbox.h>
#include <stdlib.h>

#include "SystemInit.h"

//temporary hack
/*
extern "C" void EnvisionSetCalibrationDir(char * dir); //Where .var files and rf-frequencies are stored
extern "C" void EnvisionSetPatternDir(char * dir); // Where DD patterns are stored
extern "C" void EnvisionSetInventoryDir(char * dir); // Where boards data and emulation data are stored
extern "C" void EnvisionSetVarDir(char * dir); // Where boards data and emulation data are stored
extern "C" void EnvisionSetLocalVarDir(char * dir); // Where boards data and emulation data are stored
extern "C" void EnvisionSetDlogDir(char * dir); // Where all dlog from checkers is stored
extern "C" void EnvisionSetLtxDir(char * dir); // Where /ltx/extm actually is
extern "C" int ConnectEmulation();
extern "C" int SystemConnect();
*/

//

hsshugebox * ev_HssBox; 

extern int evH_reghandler_get_sim();

void evH_reghandler_hw_reset()
{
	// perform two huge box reads from each SSBA to reset internal state machine to a good state.
/*	int32 data;
	int i, slot;

	for (i=0;i<OEM_CAGES;i++)
	{
		slot = SbaSlotFromCage((SINGLE_CAGE)(i+1));
		if (GetSlotType(slot)==TH_SLOT_SSBA)
		{
			data=tr_read(SSBAHCNT, i);
			data=tr_read(SSBAHCNT, i);	
		}
	}
  *///	ev_conf.SetBusType (EVc_standard_bus_b);
}


void evH_reghandler_hw_bus_reset()
{
	//int32 data;
	int i;

	// Here we perform two huge box reads from each crate to reset internal state machine to a known good state.

	for (i=1;i<OEM_TOTAL_SLOTS;i++)
	{
		if (GetSlotType(i)==TH_SLOT_TMBDFX)
		{
			/*data=*/tr_read(TMREV, int(i / OEM_TESTHEAD_SLOTS)  * 128);
			/*data=*/tr_read(TMREV, int(i / OEM_TESTHEAD_SLOTS) * 128);	
		}	
	}
}

int evH_connect_CX_software()
{
	int res = 0;
	char ltx_path[1024];
	char tester_dir[1024];
	char dir[1024];

	if (getenv("LTX_TESTER")!=NULL)
		snprintf(tester_dir, 1024, "/ltx/testers/%s", getenv("LTX_TESTER"));
	else 
		return 0;

	if (getenv("LTXHOME")!=NULL)
		snprintf(ltx_path, 1024, "%s", getenv("LTXHOME"));
	else 
		return 0;

	snprintf(dir, 1024, "%s/extm/cx/bin/patterns/",ltx_path);
    EnvisionSetPatternDir (dir);

	snprintf(dir, 1024, "%s/extm/cx/cx_data/",ltx_path);
    EnvisionSetVarDir (dir);

	snprintf(dir, 1024, "%s/calfiles/cx_data/",tester_dir);
	EnvisionSetCalibrationDir (dir);

	snprintf(dir, 1024, "%s/calfiles/cx_var/",tester_dir);
	EnvisionSetLocalVarDir (dir);

	snprintf(dir, 1024, "%s/calfiles/",tester_dir);
	EnvisionSetInventoryDir (dir);

	snprintf(dir, 1024, "%s/dlog/",tester_dir);
	EnvisionSetDlogDir (dir);

	snprintf(dir, 1024, "%s/extm",ltx_path);
    EnvisionSetLtxDir (dir);
	res=(evH_reghandler_get_sim())? ConnectEmulation() : SystemConnect();
	evH_reghandler_hw_bus_reset();
	CheckHssSequencerMemSize();
	return res;
}


void evH_reghandler_driver_mapping()
{
	hssinterface &hssif(hssinterface::get());
    hssif.enableHugeBox(); //enable huge box

	if (ev_HssBox!=NULL)
		EV_ASSERT0(FALSE, "ev_RegHandler::HSS Pointer is not NULL\n");
	ev_HssBox= &hssif.getHugeBox();
	
	ev_TPAT_Register_Pointer=0;
	ev_TLBD_Pointer = 0;
	ev_LBUS_Pointer = 0;
	evH_connect_CX_software();
}


void evH_reghandler_driver_unmapping()
{
}

/* *****************************************************************************/
ev_GlobalAllPinReadStruct ev_CondensedGlobalRegReadLookup[] = {
#include "FX1_reg_global.h"
};
ev_GlobalAllPinReadStruct *ev_GlobalRegReadLookup = NULL;

void InitializeGlobalRegReadLookup ()
{
    if (ev_GlobalRegReadLookup == NULL) {
	ev_GlobalRegReadLookup = new ev_GlobalAllPinReadStruct [LAST_REG];
	tr_assert (ev_GlobalRegReadLookup != NULL);
	// Initialize the global lookup table with default values
	for (int reg = 0; reg < LAST_REG; reg++) {
	    ev_GlobalAllPinReadStruct &APRStruct = ev_GlobalRegReadLookup[reg];
	    APRStruct.GlobalRegName        = (reg_names) reg;
	    APRStruct.Rule                 = ev_AllPinRead;
	    APRStruct.AlternateRegNames[0] = (reg_names) reg;	// Put the same register name at index 0
	    for (int alt_reg_index = 1; alt_reg_index < EV_NUM_ALT_REG_NAMES; alt_reg_index++) {
		APRStruct.AlternateRegNames[alt_reg_index] = FIRST_REG;	// Rest fill with FIRST_REG
	    }
	}
	// Fill the global lookup table with data from condesed lookup table
	int NumEntries = sizeof (ev_CondensedGlobalRegReadLookup) / sizeof (ev_GlobalAllPinReadStruct);
	for (int index = 0; index < NumEntries; index++) {
	    ev_GlobalAllPinReadStruct &FromStruct = ev_CondensedGlobalRegReadLookup[index];
	    ev_GlobalAllPinReadStruct &ToStruct   = ev_GlobalRegReadLookup [FromStruct.GlobalRegName];
	    ToStruct.Rule = FromStruct.Rule;
	    for (int alt_reg_index = 0; alt_reg_index < EV_NUM_ALT_REG_NAMES; alt_reg_index++) {
		ToStruct.AlternateRegNames[alt_reg_index] = FromStruct.AlternateRegNames[alt_reg_index];
	    }
	}
    }
}

/* *****************************************************************************/

// ev_AllPinRead_FunctionLookup_Table[] is indexed by ev_AllPinRead_Rule
evRegReadPtr ev_AllPinRead_FunctionLookup_Table[ev_MAX_AllPinRead_Rule] = {
    tr_read_FirstInstancePerSystem,	/* ev_ReadFirstInstancePerSystem */
    tr_read_FirstInstancePerBoard,	/* ev_ReadFirstInstancePerBoard  */
    tr_read_AllInstancePerSystem,	/* ev_ReadAllInstancePerSystem   */
    tr_read_AllPinRead			/* ev_AllPinRead                 */
};

/* *****************************************************************************/

static int evReadGlobalAll = -1;
static const char *evReadGlobalAll_string = "EV_READ_GLOBAL_ALL";

evRegReadPtr GetReadPtrForGlobalRegister (reg_names reg_name)
{
    if (evReadGlobalAll == -1) {
	char *env = getenv(evReadGlobalAll_string);
	evReadGlobalAll = (env != NULL) ? TRUE : FALSE;
    }
    evRegReadPtr ReadPtr = tr_read;	// default to tr_read ()
    int NumEntries = sizeof (ev_CondensedGlobalRegReadLookup) / sizeof (ev_GlobalAllPinReadStruct);
    for (int index = 0; index < NumEntries; index++) {
	if (ev_CondensedGlobalRegReadLookup[index].GlobalRegName == reg_name) {
	    // Found global register which needs different read service
	    // Use the rule to get the read function pointer
	    ev_AllPinRead_Rule Rule = ev_CondensedGlobalRegReadLookup[index].Rule;
	    if ((Rule >= ev_ReadFirstInstancePerSystem) && (Rule < ev_MAX_AllPinRead_Rule)) {
		if (evReadGlobalAll == FALSE) {
		    ReadPtr = ev_AllPinRead_FunctionLookup_Table[ev_CondensedGlobalRegReadLookup[index].Rule];
		}
		else {
		    ReadPtr = ev_AllPinRead_FunctionLookup_Table[ev_ReadAllInstancePerSystem];
		}
	    }
	    break;	// out of for (int index = 0; ...) loop
	}
    }
    return (ReadPtr);
}

/* *****************************************************************************/

void ev_DefHWPConfig (reg_names reg)
{
    tr_assert ((reg >= FIRST_REG) && (reg <= LAST_REG));
    evRegWriteSet wset;
    if (reg_info[int (reg)].catch_off > 0) {
	wset[EVr_NormalReg] = wr_catch_std;
	wset[EVr_AllPinWriteReg] = wr_catch_std_allpin;
	wset[EVr_StoredStateReg] = wr_catch_std_SS;
	wset[EVr_AllPinWriteSSReg] = wr_catch_std_allpin_SS;
	evReg.Configure (reg, rd_catch_std, wset);
    }
    else {
	wset[EVr_NormalReg] = tr_write;
	wset[EVr_AllPinWriteReg] =  tr_write;
	wset[EVr_StoredStateReg] = tr_write_SS;
	wset[EVr_AllPinWriteSSReg] =  tr_write_SS;

	evRegReadPtr ReadPtr = tr_read;
	evRegReadPtr AllpinReadPtr = tr_read_AllPinRead;
	if (reg_info[int (reg)].elements == 1) {	// only globals registers would have 1 instance/elements
	    ReadPtr = AllpinReadPtr = GetReadPtrForGlobalRegister (reg);   
	}
	evRegReadSet rset;
	rset[EVr_NormalReadReg] = ReadPtr;
	rset[EVr_AllPinReadReg] = AllpinReadPtr;	

	evReg.Configure (reg, rset, wset);
    }
}

void ev_Ex1HWPConfig (reg_names reg)			// FX1 uses Exception 1 for HSIO
{
    tr_assert ((reg >= FIRST_REG) && (reg <= LAST_REG));
    evRegWriteSet wset;
    if (reg_info[int (reg)].catch_off > 0) {
	tr_assert(0);			// HSIO shouldn't be using Catch memory. If that changes hsio specific versions of
					// the following functions will need to be generated.
    }
    else {
	wset[EVr_NormalReg] = tr_write_hsio;
	wset[EVr_AllPinWriteReg] =  tr_write_hsio;
	wset[EVr_StoredStateReg] = tr_write_SS_hsio;
	wset[EVr_AllPinWriteSSReg] =  tr_write_SS_hsio;

	evRegReadPtr ReadPtr = tr_read_hsio;
	evRegReadPtr AllpinReadPtr = tr_read_AllPinRead_hsio;
	if (reg_info[int (reg)].elements == 1) {	// only globals registers would have 1 instance/elements
	    tr_assert(0);		// HSIO doesn't use FMT0 registers for now. If that changes we need rules
					// for HSIO added to GetReadPtrForGlobalRegister.
	    // ReadPtr = AllpinReadPtr = GetReadPtrForGlobalRegister (reg);   
	}
	evRegReadSet rset;
	rset[EVr_NormalReadReg] = ReadPtr;
	rset[EVr_AllPinReadReg] = AllpinReadPtr;	

	evReg.Configure (reg, rset, wset);
    }
}


