
/* *****************************************************************************
	RegHandler.cxx
	Created: Mark Deome
	Purpose: Class ev_RegHandler for new register jump table that is
		 dynamically generated vs. the c-struct method that was
		 previously generated via RDBU.
	History:
		 6-11-97 .MED.	Original.
		 6-17-97 .vas.	Added GetWritePtr member function.
		 6-24-97 .vas.	Corrected loop initialization error in Reset.
		 6-19-01 .JCP.  Added code to support TLBD3 in place of tlbd.
		 6-24-02 .vas.  Revised ev_ParSearchData for VX4 (SPR LTXun22040).
		11-20-02 .vas.  Revised Stored State Hardware Registers VX4 (SPR LTXun20896).

   ***************************************************************************** */
#if TPA
#include <hwp.h>

#if defined(PHASE_TPA) 
#include <stdio.h>
#include <fcntl.h>
#include <sys/file.h>
#undef PRIVATE
#include <sys/mman.h>
#include <sys/types.h>
#include <sys/ioctl.h>
#include <ctype.h>
#include <unistd.h>
#include <errno.h>
#endif // PHASE_TPA


/* ***************************************************************************** */

static void RegNopCB (reg_names, int, int)
{
}

static void RegWriteReset (reg_names reg, int t_pin, int value)
{
    evReg.Reset ();
    evReg.Write (reg, t_pin, value);
}

static int RegReadReset (reg_names reg, int t_pin)
{
    evReg.Reset ();
    return evReg.Read (reg, t_pin);
}

int ReadZeros (reg_names /* reg */, int /* t_pin */)
{
    return 0;
}

/* ***************************************************************************** */

#if defined (PHASE_TPA)
/*
static int GPCI_driver_d = -1;
static int GPCI_driver_h = -1;
static int GPCI_driver_d0 = -1;
static int GPCI_driver_d1 = -1;
static int GPCI_driver_h1 = -1;
static int GPCI_driver_h2 = -1;
static int TPAT_Register_driver = -1;
static int TLBD_driver = -1;
static int TLBD2_head_driver = -1;
static int TLBD2_dig_driver = -1;
static int TLBD3_driver = -1;
static int TPAT_Memory_driver = -1;
static int LBUS_driver = -1;
int PVME_DMA32_driver = -1; 
int PVME_DMA64_driver = -1;
*/

extern char            *tpat1_cur_malloc_ptr;
#endif // PHASE_TPA

extern void evH_reghandler_driver_mapping();
extern void evH_reghandler_hw_reg_init();
extern void evH_reghandler_driver_unmapping();
extern void evH_reghandler_hw_reset();
extern int evH_reghandler_get_sim();
extern void evH_reghandler_hw_bus_reset();


ev_RegHandler::
ev_RegHandler () : WriteControl (EVr_NormalReg), ReadControl (EVr_NormalReadReg), set_TLBD2_installed (FALSE), TLBD2_installed (FALSE)
{
//	set_TLBD2_installed = TRUE; // this function will define a valid value for TLBD2_installed
	evH_reghandler_driver_mapping();
    for (int ii = 0; ii <= LAST_REG; ii++) {
#if defined (PHASE_TPA) 
	if( reg_info[ii].reg_base_addr >= 0xD0000000 && reg_info[ii].reg_base_addr <= 0xD1FFFFFF) { // Digital
		if (!ev_GPCI_System) { // VSB stuff
			reg_info[ii].reg_base_addr = ev_TPAT_Register_Pointer + (reg_info[ii].reg_base_addr & 0x01FFFFFF);
		} else { // GPCI stuff
			fprintf(stderr,"Not using TPAT disable TPAT registers %d\n", ii);
			if  (reg_info[ii].reg_base_addr >= 0xD1000000) { // TPAT stuff
				reg_info[ii].reg_base_addr = 0;
				reg_info[ii].addr_mask = 0; // no address offset
			}
		}
	} else if ( reg_info[ii].reg_base_addr >= 0xE0000000 && reg_info[ii].reg_base_addr <= 0xE1FFFFFF) { // TestHead
		reg_info[ii].reg_base_addr = ev_TLBD_Pointer + (reg_info[ii].reg_base_addr & 0x00FFFFFF);
	} else if ( reg_info[ii].reg_base_addr >= 0xC0000000 && reg_info[ii].reg_base_addr <= 0xC1FFFFFF) { // TestHead
		reg_info[ii].reg_base_addr = ev_LBUS_Pointer + (reg_info[ii].reg_base_addr & 0x01FFFFFF);
	} else if ( reg_info[ii].reg_base_addr >= 0xD2000000 && reg_info[ii].reg_base_addr <= 0xD3FFFFFF) { // TPAT memory
	  reg_info[ii].reg_base_addr = ev_TPAT_Memory_Pointer + (reg_info[ii].reg_base_addr & 0x01FFFFFF);
	}
	  else if ((reg_info[ii].reg_base_addr  & 0xFF000000) == 0xD4000000) { // Pseudo registers - software registers should not be written to the bus
		reg_info[ii].reg_base_addr = 0;
		reg_info[ii].addr_mask = 0; // no address offset
	  }
	  else if ((reg_info[ii].reg_base_addr  & 0xFF000000) == 0xD8000000) { // non-exisiting analog bus
		reg_info[ii].reg_base_addr = 0;
		reg_info[ii].addr_mask = 0; // no address offset
	}
	if ((reg_info[ii].reg_base_addr  & 0xFF000000) == 0xD8000000) { // non-exisiting analog bus
		reg_info[ii].reg_base_addr = 0;
		reg_info[ii].addr_mask = 0; // no address offset
	}
#endif // PHASE_TPA
	for (int zz = 0; zz <= EVr_AllPinWriteSSReg; zz++)
	    WriteArr[zz][ii] = RegWriteReset;
	WriteArr[EVr_CustomCallback][ii] = RegNopCB;
	for (int yy = 0; yy < EVr_MaxReadRegControl; yy++)
	    ReadArr[yy][ii] = RegReadReset;
    }

}

ev_RegHandler::
~ev_RegHandler ()
{
	evH_reghandler_driver_unmapping(); 
}

void ev_RegHandler::
Reset ()
{	

    evH_reghandler_hw_reset();
    for (int ii = FIRST_REG+1; ii <= LAST_REG; ii++) {
	if (reg_info[ii].config_routine != ev_DefHWPConfig)
	    ev_DefHWPConfig (reg_names (ii));			/* make sure initial setup is there */
	reg_info[ii].config_routine (reg_names (ii));
    }

	evRegWriteSet wset;
    wset[EVr_NormalReg] = RegNopCB;
    wset[EVr_AllPinWriteReg] = RegNopCB;
    wset[EVr_StoredStateReg] = RegNopCB;
    wset[EVr_AllPinWriteSSReg] = RegNopCB;

    Configure (FIRST_REG, ReadZeros, wset);
	Configure (LAST_REG, ReadZeros, wset);

			   
    ConfigureFlags (); // Clear and Rebuild FlagArr
}

static ev_RegControlSelect evRegControlStates[EVr_MaxRegControl][EVr_MaxRegIntent] = {
/*	EVr_AllPinWriteOff	EVr_AllPinWriteOn	EVr_StoredStatedOff	EVr_StoredStatedOn */

    {	EVr_NormalReg,		EVr_AllPinWriteReg,	EVr_NormalReg,		EVr_StoredStateReg },
    {	EVr_NormalReg, 		EVr_AllPinWriteReg,	EVr_AllPinWriteReg,	EVr_AllPinWriteSSReg },
    {	EVr_StoredStateReg,	EVr_AllPinWriteSSReg,	EVr_NormalReg,		EVr_StoredStateReg },
    {	EVr_StoredStateReg,	EVr_AllPinWriteSSReg,	EVr_AllPinWriteReg,	EVr_AllPinWriteSSReg },
    {	EVr_NormalReg,		EVr_AllPinWriteReg,	EVr_NormalReg,		EVr_StoredStateReg }
};

void ev_RegHandler::
UpdateControl (ev_RegControlIntent intent)
{
    if ((intent >= 0) && (intent < EVr_MaxRegIntent))
	WriteControl = evRegControlStates[WriteControl][intent];
    ReadControl = ((WriteControl == EVr_AllPinWriteReg) || (WriteControl == EVr_AllPinWriteSSReg)) ? EVr_AllPinReadReg : EVr_NormalReadReg;
}

void ev_RegHandler::
Configure (reg_names reg, evRegReadPtr rptr, const evRegWriteSet &wset)
{
    tr_assert ((reg >= FIRST_REG) && (reg <= LAST_REG));
    if (rptr != NULL) {
	for (int yy = 0; yy < EVr_MaxReadRegControl; yy++) {
	    ReadArr[yy][int (reg)] = rptr;
	}
	tr_assert (rptr != RegReadReset);
    }
    int ii = 0;
    for ( ii = 0; ii <= EVr_AllPinWriteSSReg; ii++) {
	if (wset[ii] != NULL) {
	    WriteArr[ii][int (reg)] = wset[ii];
	    tr_assert (WriteArr[ii][int (reg)] != RegWriteReset);
	}
    }
}

void ev_RegHandler::
Configure (reg_names reg, const evRegReadSet &rset, const evRegWriteSet &wset)
{
    tr_assert ((reg >= FIRST_REG) && (reg <= LAST_REG));

    int ii = 0;
    for ( ii = 0; ii < EVr_MaxReadRegControl; ii++) {
	if (rset[ii] != NULL) {	
	    ReadArr[ii][int (reg)] = rset[ii];
	    tr_assert (ReadArr[ii][int (reg)] != RegReadReset);
	}
    }

    for ( ii = 0; ii <= EVr_AllPinWriteSSReg; ii++) {
	if (wset[ii] != NULL) {
	    WriteArr[ii][int (reg)] = wset[ii];
	    tr_assert (WriteArr[ii][int (reg)] != RegWriteReset);
	}
    }
}

void ev_RegHandler::
Write (reg_names reg, int t_pin, int32 value) const
{
    WriteArr[WriteControl][int (reg)] (reg, t_pin, value);
}

int ev_RegHandler::
Read (reg_names reg, int t_pin) const
{
    return ReadArr[ReadControl][int (reg)] (reg, t_pin);
}

ev_RegReadControlSelect ev_RegHandler::
GetReadControl () const
{
    return ReadControl;
}

  /* returns currently selected write routine pointer */
evRegWritePtr ev_RegHandler::
GetWritePtr (reg_names reg)
{
    return WriteArr[WriteControl][int (reg)];
}

boolean ev_RegHandler::
CheckFlag (reg_names reg, char flag)
{
    if ((reg >= FIRST_REG) && (reg <= LAST_REG))
	return (boolean)((FlagArr[int (reg)] & flag) == flag);
    return FALSE;
}

void ev_RegHandler::
ClearFlags ()
{
    for (int ii = FIRST_REG; ii <= LAST_REG; ii++)
	FlagArr[ii] = 0;
}

void ev_RegHandler::
ConfigureFlags ()
{
    ClearFlags ();

    for (int ii = FIRST_REG; ii <= LAST_REG; ii++)
    {
	switch ((reg_names)ii)
	{
	    /* FARMNT registers */
	    case FATSPTR:
	    case TGD1:
	    case TGD2:
	    case TGD3:
	    case TGD4:
	    case TGD12EV:
	    case TGD34EV:
	    case TGR1:
	    case TGR2:
	    case TGR3:
	    case TGR4:
	    case TGR12EV:
	    case TGR34EV:
		FlagArr[ii] |= EV_REGFLAG_DIGSS;
		break;
	    default:
		break;
	}
    }
}

void ev_RegHandler::
BusReset () 
{
	evH_reghandler_hw_bus_reset();
}


#endif		/* #if TPA */

