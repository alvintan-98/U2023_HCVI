/* *****************************************************************************
 * File: 	ev_TM_cbit.cxx
 * Created:	11-24-98 by Mark Deome
 * Purpose:	enVision support for CBIT and other SCM constructs.
 * History:
 ******************************************************************************* */

#include <ev_TM_cbit.hxx>
#include <tpa.h>

/* ***************************************************************************** */
/* General SCM support */
#if defined (TPA)
#if 0 || 0
extern int first_hvdp_farm;
#endif
#endif
unsigned short *ev_SCM_addr[2] = { NULL, NULL };
unsigned short ev_SCM_scratch_space = 0;

#define EV_GLBIF_BID		(ev_LBUS_Pointer + 0x00DFF200)
#define EV_GLBIF_START		(ev_LBUS_Pointer + 0x00DE0000)
#define EV_SCM_HEAD1_OFFSET	0x1188
#define EV_SCM_HEAD2_OFFSET	0x2188
#define EV_SCM_BUS_DELAY	1e-3

#define EV_SCM1         0
#define EV_SCM2         1
#define EV_SCM3         2
#define EV_SCM4         7
#define EV_SCM5         8
#define EV_CBIT1        3
#define EV_CBIT2        4
#define EV_CBIT3        5
#define EV_CBIT4        6
#define EV_CBIT5        0x0c
#define EV_CBIT6        0x0d
#define EV_CBIT7        0x0e
#define EV_CBIT8        0x0f

#define WP1s		0xA0
#define WP2s		0x84

#if defined(TPA)
#include <tpa_context.h>
#include <force_trap.h>
#define EV_HEAD		(cxt -> test_head)
#else
#include <tester_struct.h>
#include <glbif_primitives.hxx>
#include <TestProg.hxx>
#define EV_HEAD		(ev_ts->UserConfig.test_head)
#endif

#if defined (VX6_TEMPNT)
boolean isvalid ()
{
#if defined(PHASE_TPA_SIM) || defined(PHASE_TPA)
  boolean IsFX1 = (ev_conf.GetSysType() == EVX_FX1) ? TRUE : FALSE;
#elif defined(PHASE_EXEC_LIB)
  boolean IsFX1 = (evC_TesterType == EVX_FX1) ? TRUE : FALSE;
#endif
return IsFX1;  
}
#endif

boolean ev_SCM_Write (int reg_num, int data, boolean force_it)
{
#if defined (VX6_TEMPNT)
  if (isvalid ())
  return TRUE;
#endif
  
    if ((reg_num >= 0) && (reg_num < EV_SCM_NUM_REGS)) {
	if (force_it || (ev_TC_dpr -> SCMData[reg_num] != (data & EV_SCM_DATA_MASK))) {
	    unsigned short Data = (data & EV_SCM_DATA_MASK) | (reg_num << EV_SCM_ADDR_SHIFT);
	    *ev_SCM_addr[EV_HEAD] = Data;
	    ev_TC_dpr -> SCMData[reg_num] = Data & EV_SCM_DATA_MASK;
	    return TRUE;
	}
    }
    return FALSE;
}

boolean ev_SCM_Write (int reg_num, int data, int mask, boolean force_it)
{
#if defined (VX6_TEMPNT)
  if (isvalid ())
  return TRUE;
#endif
  
    if ((reg_num >= 0) && (reg_num < EV_SCM_NUM_REGS)) {
	if (force_it || ((ev_TC_dpr -> SCMData[reg_num] & mask) != (data & mask))) {
	    data = (data & mask) | (ev_TC_dpr -> SCMData[reg_num] & ~mask);
	    unsigned short Data = (data & EV_SCM_DATA_MASK) | (reg_num << EV_SCM_ADDR_SHIFT);
	    *ev_SCM_addr[EV_HEAD] = Data;
	    ev_TC_dpr -> SCMData[reg_num] = Data & EV_SCM_DATA_MASK;
	    return TRUE;
	}
    }
    return FALSE;
}

int ev_SCM_Read (int reg_num)
{
#if defined (VX6_TEMPNT)
  if (isvalid ())
  return 0;
#endif
    if ((reg_num >= 0) && (reg_num < EV_SCM_NUM_REGS))
	return (int) ev_TC_dpr -> SCMData[reg_num];
    return 0;
}

void ev_SCM_reset ()
{
#if defined (VX6_TEMPNT)
  if (isvalid ())
  return;
#endif
  
	if (ev_TC_dpr )  /* Test for SPR LTXun23928 */
	{
		*ev_SCM_addr[EV_HEAD] = (unsigned short) WP1s;
		ev_TC_dpr -> SCMData[EV_SCM1] = WP1s;
		*ev_SCM_addr[EV_HEAD] = (unsigned short) 0x100 | WP2s;
		ev_TC_dpr -> SCMData[EV_SCM2] = WP2s;
		for (int ii = 2; ii < EV_SCM_NUM_REGS; ii++) {
		*ev_SCM_addr[EV_HEAD] = (unsigned short) (ii << EV_SCM_ADDR_SHIFT);
		ev_TC_dpr -> SCMData[ii] = 0;
		}
	} 
	else
		fprintf (stdout, "Unable to access TC mapped memory:\n"); 

}

void ev_SCM_init ()
{
#if defined (VX6_TEMPNT)
  if (isvalid ())
  return;
#endif    
    tr_assert (ev_TC_dpr != NULL);
#if defined(TPA)
#if defined(PHASE_TPA_SIM)
    ev_SCM_addr[0] =  &ev_SCM_scratch_space;
    ev_SCM_addr[1] =  &ev_SCM_scratch_space;
#else
    long xret = 0;
    unsigned long *xaddr = (unsigned long *) EV_GLBIF_BID;
    ev_boot_routine(VSB_PEEK, &xaddr, &xret);
    if (!xret)        /* if failure, try one more time */
       ev_boot_routine(VSB_PEEK, &xaddr, &xret);
    if (!xret) {
	ev_SCM_addr[0] = &ev_SCM_scratch_space;
	ev_SCM_addr[1] = &ev_SCM_scratch_space;
	fprintf (stdout, "Unable to find GLBIF board id register @ 0x%08X, disabling SCM software\n", EV_GLBIF_BID); 
    }
    else {
	ev_SCM_addr[0] = (unsigned short *) (EV_GLBIF_START + EV_SCM_HEAD1_OFFSET);
	ev_SCM_addr[1] = (unsigned short *) (EV_GLBIF_START + EV_SCM_HEAD2_OFFSET);
	TR_DEBUG1 (TPA_INIT, BIT_20, 0, "ev_SCM_init () - Found SCM reg at 0x%08X", ev_SCM_addr[0]);
    }
#endif
#else
    if (eV_glbif::valid ()) {
	ev_SCM_addr[0] = (unsigned short *) eV_glbif::get_ptr (EV_SCM_HEAD1_OFFSET);
	ev_SCM_addr[1] = (unsigned short *) eV_glbif::get_ptr (EV_SCM_HEAD2_OFFSET);
	TR_DEBUG1 (TPA_INIT, BIT_20, 0, "ev_SCM_init () - Found SCM reg at 0x%08X", ev_SCM_addr[0]);
    }
    else {
	ev_SCM_addr[0] = &ev_SCM_scratch_space;
	ev_SCM_addr[1] = &ev_SCM_scratch_space;
	TR_DEBUG0 (TPA_INIT, BIT_20, 0, "ev_SCM_init () - Could NOT find GLBIF");
    }
#endif
}

/* ***************************************************************************** */
/* ETIC support routines */

#define K1		0x1
#define K2		0x2
#define K3		0x4
#define K4		0x8
#define K5		0x10
#define K6		0x40
#define K1_4		(K1 | K2 | K3 | K4)

#define K7		0x1
#define K8		0x2
#define K9		0x8
#define K10		0x10
#define K11		0x20
#define K12		0x40

#define K13		0x1
#define K14		0x2
#define K15		0x4
#define K16		0x8
#define K17		0x10
#define K18		0x20
#define K19		0x40
#define K20		0x80

#define K21		0x1
#define K22		0x2
#define K23		0x4
#define K24		0x8
#define K25		0x10
#define K26		0x20
#define K27		0x40
#define K28		0x80

#define K1_RULE		1
#define K5P_RULE	2
#define K5N_RULE	4
#define K5_RULE		(K5P_RULE | K5N_RULE)

struct ev_BitControlT {
    unsigned char Reg;
    unsigned char Msk;
    unsigned char Con;
    unsigned char Dis;
};

static ev_BitControlT ev_DSCM1_TH[] = {
    { EV_SCM1,	K5 ,			0, 		0 },		/* EVe_THPositive */
    { EV_SCM1,	K5 ,			K5, 		K5 },		/* EVe_THNegative */
    { EV_SCM1,	K6 | K5 ,		0, 		0 },		/* EVe_DPS1MOhm */
    { EV_SCM1,	K6 | K5 ,		0, 		0 },		/* EVe_DPS10MOhm */
    { EV_SCM1,	K6 | K5 ,		0, 		0 },		/* EVe_DPSZeroOhm */
    { EV_SCM1,	K6 | K5 ,		0, 		0 },		/* EVe_DVMSingleEnded */
    { EV_SCM1,	K6 ,			0, 		0 },		/* EVe_DVMDifferential */
    { EV_SCM1,	K6 | K1_4,		0, 		0 },		/* EVe_DVM1MOhm */
    { EV_SCM1,	K6 | K1_4,		0, 		0 },		/* EVe_DVM10MOhm */
    { EV_SCM1,	K6 ,			0, 		0 },		/* EVe_DVMOpen */
    { EV_SCM1,	0 ,			0, 		0 },		/* EVe_THFanOut */
    { EV_SCM1,  K6 | K5 ,               0,              0 }             /* EVe_DPSToDVM */
};

static ev_BitControlT ev_DSCM2_TH[] = {
    { EV_SCM2,	0 ,			0, 		0 },		/* EVe_THPositive */
    { EV_SCM2,	0 ,			0, 		0 },		/* EVe_THNegative */
    { EV_SCM2,	K7|K9|K10|K11|K12 ,	K9|K10|K11,	0 },		/* EVe_DPS1MOhm */
    { EV_SCM2,	K7|K9|K10|K11|K12 ,	K9|K10|K11|K12,	0 },		/* EVe_DPS10MOhm */
    { EV_SCM2,	K7|K9|K10|K11 ,		K9|K10,		0 },		/* EVe_DPSZeroOhm */
    { EV_SCM2,	K7|K8|K9|K10 ,		K7, 		0 },		/* EVe_DVMSingleEnded */
    { EV_SCM2,	K7|K8|K9|K10 ,		K7|K8, 		0 },		/* EVe_DVMDifferential */
    { EV_SCM2,	K7|K8|K9|K10|K11|K12,	K7|K8|K11, 	0 },		/* EVe_DVM1MOhm */
    { EV_SCM2,	K7|K8|K9|K10|K11|K12,	K7|K8|K11|K12,	0 },		/* EVe_DVM10MOhm */
    { EV_SCM2,	K7|K8|K9|K10|K11 ,	K7|K8, 		0 },		/* EVe_DVMOpen */
    { EV_SCM1,	0 ,			0, 		0 },		/* EVe_THFanOut */
    { EV_SCM2,  K7|K8|K9|K10|K11,       K7|K9|K10,      0 }             /* EVe_DPSToDVM */
};
static int ev_DSCM_Rules[] = {
    K1_RULE,			/* EVe_THPositive */
    K1_RULE,			/* EVe_THNegative */
    K1_RULE | K5P_RULE,		/* EVe_DPS1MOhm */
    K1_RULE | K5P_RULE,		/* EVe_DPS10MOhm */
    K1_RULE,			/* EVe_DPSZeroOhm */
    K1_RULE | K5N_RULE,		/* EVe_DVMSingleEnded */
    K1_RULE,			/* EVe_DVMDifferential */
    0,				/* EVe_DVM1MOhm */
    0,				/* EVe_DVM10MOhm */
    0,				/* EVe_DVMOpen */
    K1_RULE,			/* EVe_THFanOut */
    K1_RULE                     /* EVe_DPSToDVM */
};

static int ev_K1_4_Select[] = {
    K1,				/* Board 0, each board represents 16 pins */
    K1,				/* Board 1 */
    K2,				/* Board 2 */
    K2,				/* Board 3 */
    K2,				/* Board 4 */
    K2,				/* Board 5 */
    K3,				/* Board 6 */
    K3,				/* Board 7 */
    K3,				/* Board 8 */
    K3,				/* Board 9 */
    K4,				/* Board 10 */
    K4,				/* Board 11 */
    K4,				/* Board 12 */
    K4,				/* Board 13 */
    K1,				/* Board 14 */
    K1,				/* Board 15 */
    K1,				/* Board 16 */
    K1,				/* Board 17 */
    K2,				/* Board 18 */
    K2,				/* Board 19 */
    K2,				/* Board 20 */
    K2,				/* Board 21 */
    K3,				/* Board 22 */
    K3,				/* Board 23 */
    K3,				/* Board 24 */
    K3,				/* Board 25 */
    K4,				/* Board 26 */
    K4,				/* Board 27 */
    K4,				/* Board 28 */
    K4,				/* Board 29 */
    K1,				/* Board 30 */
    K1,				/* Board 31 */
    K1,				/* Board 32 */
    K1,				/* Board 33 */
    K2,				/* Board 34 */
    K2,				/* Board 35 */
    K2,				/* Board 36 */
    K2,				/* Board 37 */
    K3,				/* Board 38 */
    K3,				/* Board 39 */
    K3,				/* Board 40 */
    K3,				/* Board 41 */
    K4,				/* Board 42 */
    K4,				/* Board 43 */
    K4,				/* Board 44 */
    K4,				/* Board 45 */
    K1,				/* Board 46 */
    K1,				/* Board 47 */
    K1,				/* Board 48 */
    K1,				/* Board 49 */
    K2,				/* Board 50 */
    K2,				/* Board 51 */
    K2,				/* Board 52 */
    K2,				/* Board 53 */
    K3,				/* Board 54 */
    K3,				/* Board 55 */
    K3,				/* Board 56 */
    K3,				/* Board 57 */
    K4,				/* Board 58 */
    K4,				/* Board 59 */
    K4,				/* Board 60 */
    K4,				/* Board 61 */
    K1,				/* Board 62 */
    K1,				/* Board 63 */
};
// Calls to functions in this file use Farm (or tester) channel number
// Each farm board supports two HVDP pin cards
// First HVDP pin card is board 32
// So to convert from farm channel to HVDP pin card, we do following
//  (t_pin - first_hv_farm_channel) >>3
// And use that as an index into ev_HVDP_K1_4_Select instead of ev_K1_4_Select
// to get the correct relays
static int ev_HVDP_K1_4_Select[] = {
    K1,				/* Board 32 */
    K1,				/* Board 33 */
    K2,				/* Board 34 */
    K2,				/* Board 35 */
    K2,				/* Board 36 */
    K2,				/* Board 37 */
    K3,				/* Board 38 */
    K3,				/* Board 39 */
    K3,				/* Board 40 */
    K3,				/* Board 41 */
    K4,				/* Board 42 */
    K4,				/* Board 43 */
    K4,				/* Board 44 */
    K4,				/* Board 45 */
    K1,				/* Board 46 */
    K1,				/* Board 47 */
    K1,				/* Board 48 */
    K1,				/* Board 49 */
    K2,				/* Board 50 */
    K2,				/* Board 51 */
    K2,				/* Board 52 */
    K2,				/* Board 53 */
    K3,				/* Board 54 */
    K3,				/* Board 55 */
    K3,				/* Board 56 */
    K3,				/* Board 57 */
    K4,				/* Board 58 */
    K4,				/* Board 59 */
    K4,				/* Board 60 */
    K4,				/* Board 61 */
    K1,				/* Board 62 */
    K1,				/* Board 63 */
};

int EVe_TH_MatrixRelay (int board_number)
{
    if ((board_number >= 0) && (board_number < EV_DIM (ev_K1_4_Select)))
	return ev_K1_4_Select[board_number];
    return 0;
}

boolean EVe_TH_Matrix (EVe_SCM_Action action, const EV_Pgid &pins, EVe_SCM_THLine line)
{
    boolean status = FALSE;
    int Mask1 = WP1s;
    int Data1 = WP1s;
    int Mask2 = WP2s;
    int Data2 = WP2s;
    Mask1 |= ev_DSCM1_TH[line].Msk;
    Mask2 |= ev_DSCM2_TH[line].Msk;
    boolean ProcessRules = TRUE;
    if (action == EVe_SCMConnect) {
    	Data1 |= ev_DSCM1_TH[line].Con;
    	Data2 |= ev_DSCM2_TH[line].Con;
    }
    else if (action == EVe_SCMDisconn) {
    	Data1 |= ev_DSCM1_TH[line].Dis;
    	Data2 |= ev_DSCM2_TH[line].Dis;
    }
    else
	ProcessRules = FALSE;
    
    int Rule = ev_DSCM_Rules[line];
    if ((Rule & K5_RULE) && (pins.IsPin () == FALSE))		/* K5 Rule really can only work on single pins */
	Rule &= ~K5_RULE;
    if (ProcessRules && (Rule != 0)) {
#if defined(TPA)
    	int Pin;
    	evTestCh TestPin;
    	TPAPinIterator PinLoop (pins);
    	while ((Pin = PinLoop.Next ()) != TR_NULL_PIN) {
            TPASinglePinIterator SLoop (Pin);
            while((TestPin = SLoop.Next ()) != TR_NULL_PIN) {
            	int32 t_pin = TestPin.Get ();
		if (t_pin < EV_NUM_LOGIC_PINS) {
		    if (Rule & K5P_RULE) {
			Mask1 |= K5;
			if (t_pin & 1)				/* If it's an odd tester channel, enable K5 */
			    Data1 |= K5;
		    }
		    else if (Rule & K5N_RULE) {
			Mask1 |= K5;
			if ((t_pin & 1) == 0)			/* If it's an even tester channel, enable K5 */
			    Data1 |= K5;
		    }
		    if (Rule & K1_RULE) {
                int K_num;
#if 0 || 0
                if(t_pin >=first_hvdp_farm)//See comments for ev_HVDP_K1_4_Select
                    {
                    K_num = ev_HVDP_K1_4_Select[(t_pin - first_hvdp_farm)>>3];
                    }
                else
#endif
		    K_num = ev_K1_4_Select[t_pin >> 4];
		Mask1 |= K_num;
		if (action == EVe_SCMConnect)
		  Data1 |= K_num;
		    }
		}
	    }
  	}
#else
    	int num_pins;
    	int *Pins = pins.GetPinList (num_pins);
    	ev_SiteIterator Iter (EV_CURTP -> GetActiveSites ());
    	for (int site = Iter.Start (); !Iter.Done (); site = Iter.Next ()) {
    	    for (int ii = 0; ii < num_pins; ii++) {
	    	int t_pin = ev_PG_GetTCNum (Pins[ii], site);
		if (t_pin < EV_NUM_LOGIC_PINS) {
		    if (Rule & K5P_RULE) {
			Mask1 |= K5;
			if (t_pin & 1)				/* If it's an odd tester channel, enable K5 */
			    Data1 |= K5;
		    }
		    else if (Rule & K5N_RULE) {
			Mask1 |= K5;
			if ((t_pin & 1) == 0)			/* If it's an even tester channel, enable K5 */
			    Data1 |= K5;
		    }
		    if (Rule & K1_RULE) {
#if defined (TPA)
            int K_num;
#if 0 || 0
                if(t_pin >= first_hvdp_farm)//See comments for ev_HVDP_K1_4_Select
                    {
                    K_num = ev_HVDP_K1_4_Select[(t_pin - first_hvdp_farm)>>3];
                    }
                else
#endif
			        K_num = ev_K1_4_Select[t_pin >> 4];
#else
                 int K_num = ev_K1_4_Select[t_pin >> 4];
#endif                 
			Mask1 |= K_num;
			if (action == EVe_SCMConnect)
			    Data1 |= K_num;
		    }
		}
	    }
	}
#endif		/* #if defined(TPA) */
    }
    if ((Mask1 != 0) && ev_SCM_Write (EV_SCM1, Data1, Mask1, FALSE))
	status = TRUE;
    if ((Mask2 != 0) && ev_SCM_Write (EV_SCM2, Data2, Mask2, FALSE))
	status = TRUE;
    TR_DEBUG9 (TPA_INIT, BIT_21, 0, "EVe_TH_Matrix (%d, %d, %d) - Data1 0x%04X, Mask1 0x%04X, 0x%04X - Data2 0x%04X, Mask2 0x%04X, 0x%04X", 
		action, (int) pins, line, Data1, Mask1, ev_SCM_Read (EV_SCM1), Data2, Mask2, ev_SCM_Read (EV_SCM2));
    return status;
}

boolean EVe_TH_Matrix (EVe_SCM_Action action, int t_pin, EVe_SCM_THLine line)
{
    boolean status = FALSE;
    int Mask1 = WP1s;
    int Data1 = WP1s;
    int Mask2 = WP2s;
    int Data2 = WP2s;
    Mask1 |= ev_DSCM1_TH[line].Msk;
    Mask2 |= ev_DSCM2_TH[line].Msk;
    boolean ProcessRules = TRUE;
    if (action == EVe_SCMConnect) {
    	Data1 |= ev_DSCM1_TH[line].Con;
    	Data2 |= ev_DSCM2_TH[line].Con;
    }
    else if (action == EVe_SCMDisconn) {
    	Data1 |= ev_DSCM1_TH[line].Dis;
    	Data2 |= ev_DSCM2_TH[line].Dis;
    }
    else
	ProcessRules = FALSE;
    
    int Rule = ev_DSCM_Rules[line];
    if (ProcessRules && (Rule != 0) && (t_pin >= 0) && (t_pin < EV_NUM_LOGIC_PINS)) {
	if (Rule & K5P_RULE) {
	    Mask1 |= K5;
	    if (t_pin & 1)				/* If it's an odd tester channel, enable K5 */
		Data1 |= K5;
	}
	else if (Rule & K5N_RULE) {
	    Mask1 |= K5;
	    if ((t_pin & 1) == 0)			/* If it's an even tester channel, enable K5 */
	    	Data1 |= K5;
	}
	if (Rule & K1_RULE) {
#if defined (TPA)
    int K_num;
#if 0 || 0
        if(t_pin >= first_hvdp_farm)//See comments for ev_HVDP_K1_4_Select
            {
            K_num = ev_HVDP_K1_4_Select[(t_pin - first_hvdp_farm)>>3];
            }
        else
#endif
	        K_num = ev_K1_4_Select[t_pin >> 4];
#else
         int K_num = ev_K1_4_Select[t_pin >> 4];
#endif         
	    Mask1 |= K_num;
	    if (action == EVe_SCMConnect)
	    	Data1 |= K_num;
	}
    }
    if ((Mask1 != 0) && ev_SCM_Write (EV_SCM1, Data1, Mask1, FALSE))
	status = TRUE;
    if ((Mask2 != 0) && ev_SCM_Write (EV_SCM2, Data2, Mask2, FALSE))
	status = TRUE;
    TR_DEBUG9 (TPA_INIT, BIT_21, 0, "EVe_TH_Matrix (%d, %d, %d) - Data1 0x%04X, Mask1 0x%04X, 0x%04X - Data2 0x%04X, Mask2 0x%04X, 0x%04X", 
		action, t_pin, line, Data1, Mask1, ev_SCM_Read (EV_SCM1), Data2, Mask2, ev_SCM_Read (EV_SCM2));
    return status;
}

/* ***************************************************************************** */

struct ev_SMS_mtx_t {
    int SMSNum;			/* Which SMS this line defaults to */
    int Master;			/* setting that has the master for this setting */
    int Reg1;			/* SCM3 mask setting for the default path */
    int Reg2;			/* SCM4 mask setting for the default path */
};

static struct ev_SMS_mtx_t ev_SMS_matrix[] = {
    { 0,	EVe_SMSSource1,		K17,	0	},    	/* EVe_SMSSource1 */
    { 1,	EVe_SMSSource2,		0,	K25	},    	/* EVe_SMSSource2 */
    { 2,	EVe_SMSSource1,		K18,	0	},    	/* EVe_SMSSource3 */
    { 3,	EVe_SMSSource2,		0,	K26	},    	/* EVe_SMSSource4 */
    { 4,	EVe_SMSSource1,		K19,	0	},    	/* EVe_SMSSource5 */
    { 5,	EVe_SMSSource2,		0,	K27	},    	/* EVe_SMSSource6 */
    { 6,	EVe_SMSSource1,		K20,	0	},    	/* EVe_SMSSource7 */
    { 7,	EVe_SMSSource2,		0,	K28	},    	/* EVe_SMSSource8 */
    { 0,	EVe_SMSMeas1,		K13,	0	},    	/* EVe_SMSMeas1 */
    { 1,	EVe_SMSMeas2,		0,	K21	},    	/* EVe_SMSMeas2 */
    { 2,	EVe_SMSMeas1,		K14,	0	},    	/* EVe_SMSMeas3 */
    { 3,	EVe_SMSMeas2,		0,	K22	},    	/* EVe_SMSMeas4 */
    { 4,	EVe_SMSMeas1,		K15,	0	},    	/* EVe_SMSMeas5 */
    { 5,	EVe_SMSMeas2,		0,	K23	},    	/* EVe_SMSMeas6 */
    { 6,	EVe_SMSMeas1,		K16,	0	},    	/* EVe_SMSMeas7 */
    { 7,	EVe_SMSMeas2,		0,	K24	},    	/* EVe_SMSMeas8 */
};


/* ***************************************************************************** */

static ev_BitControlT ev_DSCM_CBITs[] = {
    { EV_CBIT1,	0x1,	0x1,	0x0 },	
    { EV_CBIT1,	0x2,	0x2,	0x0 },	
    { EV_CBIT1,	0x4,	0x4,	0x0 },	
    { EV_CBIT1,	0x8,	0x8,	0x0 },	
    { EV_CBIT1,	0x10,	0x10,	0x0 },	
    { EV_CBIT1,	0x20,	0x20,	0x0 },	
    { EV_CBIT1,	0x40,	0x40,	0x0 },	
    { EV_CBIT1,	0x80,	0x80,	0x0 },	
    { EV_CBIT2,	0x1,	0x1,	0x0 },	
    { EV_CBIT2,	0x2,	0x2,	0x0 },	
    { EV_CBIT2,	0x4,	0x4,	0x0 },	
    { EV_CBIT2,	0x8,	0x8,	0x0 },	
    { EV_CBIT2,	0x10,	0x10,	0x0 },	
    { EV_CBIT2,	0x20,	0x20,	0x0 },	
    { EV_CBIT2,	0x40,	0x40,	0x0 },	
    { EV_CBIT2,	0x80,	0x80,	0x0 },	
    { EV_CBIT3,	0x1,	0x1,	0x0 },	
    { EV_CBIT3,	0x2,	0x2,	0x0 },	
    { EV_CBIT3,	0x4,	0x4,	0x0 },	
    { EV_CBIT3,	0x8,	0x8,	0x0 },	
    { EV_CBIT3,	0x10,	0x10,	0x0 },	
    { EV_CBIT3,	0x20,	0x20,	0x0 },	
    { EV_CBIT3,	0x40,	0x40,	0x0 },	
    { EV_CBIT3,	0x80,	0x80,	0x0 },	
    { EV_CBIT4,	0x1,	0x1,	0x0 },	
    { EV_CBIT4,	0x2,	0x2,	0x0 },	
    { EV_CBIT4,	0x4,	0x4,	0x0 },	
    { EV_CBIT4,	0x8,	0x8,	0x0 },	
    { EV_CBIT4,	0x10,	0x10,	0x0 },	
    { EV_CBIT4,	0x20,	0x20,	0x0 },	
    { EV_CBIT4,	0x40,	0x40,	0x0 },	
    { EV_CBIT4,	0x80,	0x80,	0x0 },
    { EV_CBIT5,	0x1,	0x1,	0x0 },	
    { EV_CBIT5,	0x2,	0x2,	0x0 },	
    { EV_CBIT5,	0x4,	0x4,	0x0 },	
    { EV_CBIT5,	0x8,	0x8,	0x0 },	
    { EV_CBIT5,	0x10,	0x10,	0x0 },	
    { EV_CBIT5,	0x20,	0x20,	0x0 },	
    { EV_CBIT5,	0x40,	0x40,	0x0 },	
    { EV_CBIT5,	0x80,	0x80,	0x0 },	
    { EV_CBIT6,	0x1,	0x1,	0x0 },	
    { EV_CBIT6,	0x2,	0x2,	0x0 },	
    { EV_CBIT6,	0x4,	0x4,	0x0 },	
    { EV_CBIT6,	0x8,	0x8,	0x0 },	
    { EV_CBIT6,	0x10,	0x10,	0x0 },	
    { EV_CBIT6,	0x20,	0x20,	0x0 },	
    { EV_CBIT6,	0x40,	0x40,	0x0 },	
    { EV_CBIT6,	0x80,	0x80,	0x0 },	
    { EV_CBIT7,	0x1,	0x1,	0x0 },	
    { EV_CBIT7,	0x2,	0x2,	0x0 },	
    { EV_CBIT7,	0x4,	0x4,	0x0 },	
    { EV_CBIT7,	0x8,	0x8,	0x0 },	
    { EV_CBIT7,	0x10,	0x10,	0x0 },	
    { EV_CBIT7,	0x20,	0x20,	0x0 },	
    { EV_CBIT7,	0x40,	0x40,	0x0 },	
    { EV_CBIT7,	0x80,	0x80,	0x0 },	
    { EV_CBIT8,	0x1,	0x1,	0x0 },	
    { EV_CBIT8,	0x2,	0x2,	0x0 },	
    { EV_CBIT8,	0x4,	0x4,	0x0 },	
    { EV_CBIT8,	0x8,	0x8,	0x0 },	
    { EV_CBIT8,	0x10,	0x10,	0x0 },	
    { EV_CBIT8,	0x20,	0x20,	0x0 },	
    { EV_CBIT8,	0x40,	0x40,	0x0 },	
    { EV_CBIT8,	0x80,	0x80,	0x0 },
    
};

boolean EVe_CBIT_Control (EVe_SCM_Action action, const EV_Pgid &pins)
{
    boolean status = FALSE;
    int Masks[EV_SCM_NUM_REGS];
    memset (Masks, char (0), sizeof (Masks));
    int Datas[EV_SCM_NUM_REGS];
    memset (Datas, char (0xFF), sizeof (Datas));
#if defined(TPA)
    int Pin;
    evTestCh TestPin;
    TPAPinIterator PinLoop (pins);
    while ((Pin = PinLoop.Next ()) != TR_NULL_PIN) {
        TPASinglePinIterator SLoop (Pin);
        while((TestPin = SLoop.Next ()) != TR_NULL_PIN) {
            int32 t_pin = TestPin.Get ();
	    if ((t_pin >= FIRST_CBIT) && (t_pin <= LAST_DSCM_BITS)) {
		int cbit = t_pin - FIRST_CBIT;
		int reg_index = ev_DSCM_CBITs[cbit].Reg;
		Masks[reg_index] |= ev_DSCM_CBITs[cbit].Msk;
		if (action == EVe_SCMConnect)
		    Datas[reg_index] &= ~ev_DSCM_CBITs[cbit].Con;
		// No need to code for handling EVe_SCMDisconn,
		// since by default Datas[] contains that value.
		// else if (action == EVe_SCMDisconn)
		//     Datas[reg_index] |= ev_DSCM_CBITs[cbit].Dis;
	    }
	}
    }
#else
    int num_pins;
    int *Pins = pins.GetPinList (num_pins);
    ev_SiteIterator Iter (EV_CURTP -> GetActiveSites ());
    for (int site = Iter.Start (); !Iter.Done (); site = Iter.Next ()) {
    	for (int ii = 0; ii < num_pins; ii++) {
	    int t_pin = ev_PG_GetTCNum (Pins[ii], site);
	    if ((t_pin >= FIRST_CBIT) && (t_pin <= LAST_DSCM_BITS)) {
		int cbit = t_pin - FIRST_CBIT;
		int reg_index = ev_DSCM_CBITs[cbit].Reg;
		Masks[reg_index] |= ev_DSCM_CBITs[cbit].Msk;
		if (action == EVe_SCMConnect)
		    Datas[reg_index] &= ~ev_DSCM_CBITs[cbit].Con;
		// No need to code for handling EVe_SCMDisconn,
		// since by default Datas[] contains that value.
		// else if (action == EVe_SCMDisconn)
		//     Datas[reg_index] |= ev_DSCM_CBITs[cbit].Dis;
	    }
	}
    }
#endif		/* #if defined(TPA) */
    for (int ii = EV_CBIT1; ii <= EV_CBIT8; ii++)
	if ((Masks[ii] != 0) && ev_SCM_Write (ii, Datas[ii], Masks[ii], FALSE))
	    status = TRUE;
    return status;
}

boolean EVe_CBIT_Control (const EV_Pgid &pins, int *Data, int DSize)
{
    boolean status = FALSE;
    int Masks[EV_SCM_NUM_REGS];
    memset (Masks, char (0), sizeof (Masks));
    int Datas[EV_SCM_NUM_REGS];
    memset (Datas, char (0xFF), sizeof (Datas));
    int NumBits = DSize * 32;
    int bit_num = 0;
#if defined(TPA)
    int Pin;
    evTestCh TestPin;
    TPAPinIterator PinLoop (pins);
    while ((Pin = PinLoop.Next ()) != TR_NULL_PIN) {
	if (bit_num < NumBits) {
	    int bit_data = (Data[bit_num >> 5] >> (bit_num & 0x1F)) & 1;
            TPASinglePinIterator SLoop (Pin);
            while((TestPin = SLoop.Next ()) != TR_NULL_PIN) {
            	int32 t_pin = TestPin.Get ();
	    	if ((t_pin >= FIRST_CBIT) && (t_pin <= LAST_DSCM_BITS)) {
		    int cbit = t_pin - FIRST_CBIT;
		    int reg_index = ev_DSCM_CBITs[cbit].Reg;
		    Masks[reg_index] |= ev_DSCM_CBITs[cbit].Msk;
		    if (bit_data != 0)
			Datas[reg_index] &= ~ev_DSCM_CBITs[cbit].Con;
		}
	    }
	    bit_num++;
    	}
    }
#else
    int num_pins;
    int *Pins = pins.GetPinList (num_pins);
    ev_SiteIterator Iter (EV_CURTP -> GetActiveSites ());
    for (int ii = 0; ii < num_pins; ii++) {
	if (bit_num < NumBits) {
	    int bit_data = (Data[bit_num >> 5] >> (bit_num & 0x1F)) & 1;
    	    for (int site = Iter.Start (); !Iter.Done (); site = Iter.Next ()) {
	    	int t_pin = ev_PG_GetTCNum (Pins[ii], site);
	    	if ((t_pin >= FIRST_CBIT) && (t_pin <= LAST_DSCM_BITS)) {
		    int cbit = t_pin - FIRST_CBIT;
		    int reg_index = ev_DSCM_CBITs[cbit].Reg;
		    Masks[reg_index] |= ev_DSCM_CBITs[cbit].Msk;
		    if (bit_data != 0)
			Datas[reg_index] &= ~ev_DSCM_CBITs[cbit].Con;
		}
	    }
	    bit_num++;
    	}
    }
#endif		/* #if defined(TPA) */
    for (int jj = EV_CBIT1; jj <= EV_CBIT8; jj++)
	if ((Masks[jj] != 0) && ev_SCM_Write (jj, Datas[jj], Masks[jj], FALSE))
	    status = TRUE;
    return status;
}

//-------------------------------------------------------------
// CBIT COMPATIBILITY DRIVER
//-------------------------------------------------------------
#include <ev_TM_cbit.hxx>

int ev_CBIT_TM::NumberOfPins = 0;

boolean ev_CBIT_TM::ValidCBIT(int chan)
{
    return( ValidOVICBIT(chan) || ValidHCOVICBIT(chan) || ValidDigitalCBIT(chan) || ValidDigitalFXCBIT(chan) );
}

