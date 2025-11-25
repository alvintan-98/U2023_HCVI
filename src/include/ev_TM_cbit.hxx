#ifndef EV_TM_CBIT_HXX
#define EV_TM_CBIT_HXX
/* *****************************************************************************
 * File:        ev_TM_cbit.hxx
 * Created:     11-24-98 by Mark Deome
 * Purpose:     enVision support for CBIT and other SCM constructs.
 * History:
 ******************************************************************************* */

#include "mtplib/mtp_boolean.h"

#if defined(TPA) || defined(PHASE_EXEC_LIB) || defined(PHASE_EXEC_TOOLS)
/* ***************************************************************************** */
/* ***************************************************************************** */

#include <evx_include/tc_globals.h>
#include <Pgid.hxx>

/* General SCM support */

#define EV_SCM_NUM_REGS		256
#define EV_SCM_DATA_MASK	0xFF
#define EV_SCM_ADDR_SHIFT	8
#define EV_TC_DPR_CBIT_OFFSET        0
#define EV_TC_DPR_OVICBIT_OFFSET    32
#define EV_TC_DPR_HCOVICBIT_OFFSET  64

	/* Write to an SCM register, affecting all eight bits, return TRUE if write occured */

boolean ev_SCM_Write (int reg_num, int data, boolean force_it = TRUE);
	/* Write to an SCM register, affecting all bits set high in the mask bits, return TRUE if write occured */
boolean ev_SCM_Write (int reg_num, int data, int mask, boolean force_it = TRUE);
	/* Write to an SCM register using software simulated write protects, return TRUE if write occured */
boolean ev_SCM_WriteWP (int reg_num, int data, boolean force_it = TRUE);

	/* Read from an SCM register */
int ev_SCM_Read (int reg_num);
	/* Read from an SCM register, using the write protect mapping */
int ev_SCM_ReadWP (int reg_num);

	/* Load the mapping of write protects for software write protect view */
void ev_SCM_load_WP (int *map, int num_in_map);
	/* Reset the SCM register to a know condition (all zeros) */
void ev_SCM_reset ();
	/* Initialize the data and pointers needed for the drivers above */
void ev_SCM_init ();

/* ETIC support routines for DSCM */

enum EVe_SCM_Action {
    EVe_SCMConnect,
    EVe_SCMDisconn,
    EVe_SCMReset
};
 
enum EVe_SCM_THLine {
    EVe_THPositive,			/* normal interconnect with test head matrix */
    EVe_THNegative,			/* inverted interconnect with test head matrix */
    EVe_DPS1MOhm,			/* DPS connection to test head matrix thru 1M ohm resistor */
    EVe_DPS10MOhm,			/* DPS connection to test head matrix thru 10M ohm resistor */
    EVe_DPSZeroOhm,			/* normal DPS connection to test head matrix */
    EVe_DVMSingleEnded,			/* single ended connection of DVM */
    EVe_DVMDifferential,		/* differential connection of DVM */
    EVe_DVM1MOhm,			/* measure 1M ohm resistor with DVM */
    EVe_DVM10MOhm,			/* measure 10M ohm resistor with DVM */
    EVe_DVMOpen,			/* no resistance in parallel with DVM */
    EVe_THFanOut,			/* Fan out relays of the Matrix (K1 - K4) only */
    EVe_DPSToDVM                        /* Connect DPS to DVM*/
};
 
enum EVe_SCM_SMSLine {
    EVe_SMSSource1,
    EVe_SMSSource2,
    EVe_SMSSource3,
    EVe_SMSSource4,
    EVe_SMSSource5,
    EVe_SMSSource6,
    EVe_SMSSource7,
    EVe_SMSSource8,
    EVe_SMSMeas1,
    EVe_SMSMeas2,
    EVe_SMSMeas3,
    EVe_SMSMeas4,
    EVe_SMSMeas5,
    EVe_SMSMeas6,
    EVe_SMSMeas7,
    EVe_SMSMeas8
};

enum EVe_SCM_PMLine {
    EVe_DutToPM,
    EVe_DPSTrig,
    EVe_ScopeTrig
};

enum EVe_DVM_Action {
    EVe_DVMConnect,
    EVe_DVMDisconn,
    EVe_DVMReset
};

boolean ev_cbit_Write (int reg_num, int data, int mask);
boolean EVe_TH_Matrix (EVe_DVM_Action, const EV_Pgid &, EVe_SCM_THLine);
boolean EVe_TH_Matrix (EVe_SCM_Action, const EV_Pgid &, EVe_SCM_THLine);
boolean EVe_TH_Matrix (EVe_SCM_Action, int tester_pin, EVe_SCM_THLine);
int EVe_TH_MatrixRelay (int board_number);
boolean EVe_SMS_Matrix (EVe_SCM_Action, const EV_Pgid &, EVe_SCM_SMSLine);
boolean EVe_CBIT_Control (EVe_SCM_Action, const EV_Pgid &);
boolean EVe_CBIT_Control (const EV_Pgid &, int *Data, int DSize);
boolean EVe_PM_Matrix (EVe_SCM_Action, EVe_SCM_PMLine);

//------------------------------------------------------------------
// CBIT COMPATIBILITY DRIVER - start
//------------------------------------------------------------------
boolean ev_vi_cbit( int ev_chan, int command );
int ev_vi_get_cbit( int ev_chan );

#define FIRST_OVICBIT    OVICBIT1
#define LAST_OVICBIT     OVICBIT640

#define FIRST_HCOVICBIT  HCOVICBIT1
#define LAST_HCOVICBIT   HCOVICBIT640

#define FIRST_FXCBIT  FXCBIT1
#define LAST_FXCBIT   FXCBIT64

#define MAX_OVICBIT_CHAN   LAST_OVICBIT - FIRST_OVICBIT + 1
#define MAX_HCOVICBIT_CHAN LAST_HCOVICBIT - FIRST_HCOVICBIT + 1

typedef struct{
    unsigned short ovi_list[MAX_OVICBIT_CHAN];
    unsigned short ovi_count;
    unsigned short hcovi_list[MAX_HCOVICBIT_CHAN];
    unsigned short hcovi_count;
    int ovi_pin_index_list[MAX_OVICBIT_CHAN];
    int ovi_site_list[MAX_OVICBIT_CHAN];
    int hcovi_pin_index_list[MAX_HCOVICBIT_CHAN];
    int hcovi_site_list[MAX_HCOVICBIT_CHAN];
} CBIT_LISTS;

class ev_CBIT_TM
{

public:
    ev_CBIT_TM(){}; // nothing to do because everything is static
    static boolean ValidCBIT(int chan);
    static boolean ValidOVICBIT(int chan){return (chan >= FIRST_OVICBIT && chan <= LAST_OVICBIT);}
    static boolean ValidHCOVICBIT(int chan){return (chan >= FIRST_HCOVICBIT && chan <= LAST_HCOVICBIT);}
    // Note: Only allowing first 64 CBITs for DigitalCBIT by using LAST_DSCM_BITS instead of LAST_CBIT
    static boolean ValidDigitalCBIT(int chan){return (chan >= FIRST_CBIT && chan <= LAST_DSCM_BITS);}
    static boolean ValidDigitalFXCBIT(int chan){return (chan >= FXCBIT1 && chan <= FXCBIT64);}
    
    static unsigned short GetOVICBITChan(int chan){return (chan - FIRST_OVICBIT + 1);}
    static unsigned short GetHCOVICBITChan(int chan){return (chan - FIRST_HCOVICBIT + 1);}
    static unsigned short GetDigitalCBITChan(int chan){return (chan - FIRST_CBIT + 1);}

    static unsigned short GetOVICBITCount(){return cbit_lists.ovi_count;}
    static unsigned short GetHCOVICBITCount(){return cbit_lists.hcovi_count;}
    
    static unsigned short* GetOVICBITList(){return cbit_lists.ovi_list;}
    static unsigned short* GetHCOVICBITList(){return cbit_lists.hcovi_list;}
    
    static void CreateCbitLists(const EV_Pgid pgid);
    static void ResetLists();
    static int CbitError(int sts);
    
    static int GetOVICBITPinIndex(unsigned short chan_index){return cbit_lists.ovi_pin_index_list[chan_index];}
    static int GetOVICBITSite(unsigned short chan_index){return cbit_lists.ovi_site_list[chan_index];}
    static int GetHCOVICBITPinIndex(unsigned short chan_index){return cbit_lists.hcovi_pin_index_list[chan_index];}
    static int GetHCOVICBITSite(unsigned short chan_index){return cbit_lists.hcovi_site_list[chan_index];}
    
    static int GetNumberOfPins(){return NumberOfPins;}
private:
    static CBIT_LISTS cbit_lists;
    static int NumberOfPins;
};

//------------------------------------------------------------------
// CBIT COMPATIBILITY DRIVER - end
//------------------------------------------------------------------

#endif			/* #if defined(TPA) || defined(PHASE_EXEC_LIB) || defined(PHASE_EXEC_TOOLS) */

void evIntializeAttRelay();
boolean IsAttRelayFlagEnable(int chan);
void evSetAttRelayFlag(int chan, boolean flag);

#endif			/* #ifndef EV_TM_CBIT_HXX */

