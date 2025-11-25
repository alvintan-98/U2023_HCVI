#pragma once

#include <stdint.h>
#include "mtplib/mtp_boolean.h"

#define	EVi_INSTR_LEN	16
#define EVi_COUNT_MASK          0x07FFFFFF

enum EVi_MicroTypes {
    EVi_Nop,
    EVi_RptInst,
    EVi_RefInst,
    EVi_TrigInst,
    EVi_InitInst,
    EVi_NextInst,
    EVi_HoldInst,
    EVi_StartInst,
    EVi_BeginInst,
    EVi_EndInst,
    EVi_AlignInst,
    EVi_OtherInst
};

#define EVi_MicroTypeMask 0xFF

enum EVi_RefType {
  EVi_RefNone       = 0x0100,
  EVi_RefJmp        = 0x0200,
  EVi_RefJsr        = 0x0300,
  EVi_RefLda        = 0x0400,
  EVi_RefLoopA      = 0x0500,
  EVi_RefLoopB      = 0x0600,
  EVi_RefLoopC      = 0x0700,
  EVi_RefLoopD      = 0x0800,
  EVi_RefEndLoopA   = 0x0900,
  EVi_RefEndLoopB   = 0x0A00,
  EVi_RefEndLoopC   = 0x0B00,
  EVi_RefEndLoopD   = 0x0C00,
  EVi_RefLoopCPU    = 0x0D00,
  EVi_RefEndLoopCPU = 0x0E00,
  EVi_RefCLoopA     = 0x0F00,
  EVi_RefCLoopB     = 0x1000,
  EVi_RefCLoopC     = 0x1100,
  EVi_RefCLoopD     = 0x1200,
  EVi_RefCEndLoopA  = 0x1300,
  EVi_RefCEndLoopB  = 0x1400,
  EVi_RefCEndLoopC  = 0x1500,
  EVi_RefCEndLoopD  = 0x1600,

  // new for Stinger (GX)
  EVi_RefEndLoopE   = 0x1700,
  EVi_RefEndLoopF   = 0x1800,
  EVi_RefEndLoopG   = 0x1900,
  EVi_RefEndLoopH   = 0x1A00,
  EVi_RefLoopE      = 0x1B00,
  EVi_RefLoopF      = 0x1C00,
  EVi_RefLoopG      = 0x1D00,
  EVi_RefLoopH      = 0x1E00,
  EVi_RefCLoopE     = 0x1F00,
  EVi_RefCLoopF     = 0x2000,
  EVi_RefCLoopG     = 0x2100,
  EVi_RefCLoopH     = 0x2200,
  EVi_RefCEndLoopE  = 0x2300,
  EVi_RefCEndLoopF  = 0x2400,
  EVi_RefCEndLoopG  = 0x2500,
  EVi_RefCEndLoopH  = 0x2600,
  EVi_RefSartMS  	= 0x2700,
  EVi_RefEndMS  	= 0x2800
};

#define EVi_MicroRefMask 0xFF00

enum InstrType {
        EVi_TYPE1,
        EVi_TYPE2,
        EVi_TYPE3,
        EVi_TYPE4
};

/*
 * specify what we can expect as the next token following a micro instruction
 */

enum Param
{
    EVi_NO_PARAM,
    EVi_NON_NUMERIC_LABEL,
    EVi_CONDITION,
    EVi_LC_COUNT,
    EVi_INIT_INT,
    EVi_TRIGGER_REF_NAME,
    EVi_DSP_CONTROL_REF_NAME,
    EVi_SET_FLAG,
    EVi_RESET_FLAG,
    EVi_GEN_RPT_VALUE,
    EVi_GEN_CLOOP_COUNT_VALUE,
    EVi_ARM_VALUE,
    EVi_SPMATCH_TYPE,
    EVi_MAX_PARAM_TYPE
};
	
/*
 * structure for a type1, type2, or type3 instruction
 */
struct EVi_Instr {
	char		name[EVi_INSTR_LEN]; 	/* name of the instruction */
	uint32_t	bits;			/* instruction bit pattern */
        EVi_MicroTypes  inst_type;              /* type of instruction, ie., rpt, nop, etc.  */
	Param		param_type;		/* type of the next token following the instruction */
};		

	
/*
 * structure for a conditional parameter
 */
struct EVi_Cond {
	char		name[EVi_INSTR_LEN];	/* name of the condition flag */
	uint32_t	bits;			/* bit pattern of the condition flag */
};


/*
 * structure for a flag parameter
 */
struct EVi_Flag {
	char		name[EVi_INSTR_LEN];	/* name of the flag */
	uint32_t	bits;			/* bit pattern of the flag */
	char		on_state[EVi_INSTR_LEN];	/* ON */
	char		off_state[EVi_INSTR_LEN];	/* OFF */
	boolean		write_protect;
};


/*
 * structure for a mode parameter
 */
struct EVi_Mode {
	char		name[EVi_INSTR_LEN];	/* name of the mode */
	uint32_t	bits;			/* bit pattern of the mode */
	char		on_state[EVi_INSTR_LEN];	/* ON/CPM */
	char		off_state[EVi_INSTR_LEN];	/* OFF/DPM */
	boolean		write_protect;
};

/*
 * structure for a ARM parameter
 */
struct EVi_ArmType {
	char		name[EVi_INSTR_LEN];	/* name of the arm flag */
	uint32_t	bits;			/* bit pattern of the arm flag */
};


/*
 * structure for a SPMatch parameter
 */
struct EVi_SPMatchType {
	char		name[EVi_INSTR_LEN];	/* name of the SPMatch flag */
	uint32_t	bits;			/* bit pattern of the SPMatch flag */
};


/*
 * key ranges as inputs to the EV_Trie object, here, i am reserving 100 slots for each instruction type;
 * as an example, if the key returned from EV_Trie object is a number between FIRST_COND, and LAST_COND, 
 * then i kown the token being parsed is a conditional parameter
 */
enum KeyRanges {
	EVi_FIRST_TYPE1_INSTR	= 0,
	EVi_LAST_TYPE1_INSTR	= EVi_FIRST_TYPE1_INSTR + 99,
	EVi_FIRST_TYPE2_INSTR	= EVi_LAST_TYPE1_INSTR + 1,
	EVi_LAST_TYPE2_INSTR	= EVi_FIRST_TYPE2_INSTR + 99,
	EVi_FIRST_TYPE3_INSTR	= EVi_LAST_TYPE2_INSTR + 1,
	EVi_LAST_TYPE3_INSTR	= EVi_FIRST_TYPE3_INSTR + 99,
	EVi_FIRST_COND		= EVi_LAST_TYPE2_INSTR + 1,
	EVi_LAST_COND		= EVi_FIRST_COND + 99,
	EVi_FIRST_FLAG		= EVi_LAST_COND + 1,
	EVi_LAST_FLAG		= EVi_FIRST_FLAG + 99,
	EVi_FIRST_ARM_TYPE      = EVi_LAST_FLAG + 1,
	EVi_LAST_ARM_TYPE       = EVi_FIRST_ARM_TYPE +99,
	EVi_FIRST_SPMATCH_TYPE  = EVi_LAST_ARM_TYPE + 1,
	EVi_LAST_SPMATCH_TYPE   = EVi_FIRST_SPMATCH_TYPE +99,
	EVi_FIRST_TYPE4_INSTR	= EVi_LAST_SPMATCH_TYPE + 1,
	EVi_LAST_TYPE4_INSTR	= EVi_FIRST_TYPE4_INSTR + 99,
        EVi_FIRST_RPT_SYMB      = EVi_LAST_TYPE4_INSTR + 1,    /* Special symbols for CPM RPT instruction */
        EVi_LAST_RPT_SYMB       = EVi_FIRST_RPT_SYMB + 99
};


/*
 * prefixes to dis-ambigious among common names, example, F1, F2, F3.
 */
#define EVi_COND_PREFIX	"C_"
#define EVi_FLAG_PREFIX	"F_"
#define EVi_MODE_PREFIX	"M_"


/*
 * for masking out the high order two bits; since conditional, flag, mode, and value parameters
 * are all placed in the 'value' member variable, we need some way to tell what is actually
 * stored in the 'value' member variable, and the high order two bits are used for that purpose
 */
#define	EVi_VALUE_BIT_MASK	0x3FFFFFFF


struct EVi_Catagory {
	char    name[EVi_INSTR_LEN];
	int     value;
	short   get_next_param;
};


#define EVi_CATAGORY_CNT         4


#define EVi_TRIG_UI_NAME "TRIG"
#define EVi_RESYNC_UI_NAME "RESYNC"

#define EVi_START_UI_NAME "START"
#define EVi_NEXT_UI_NAME  "NEXT"
#define EVi_HOLD_UI_NAME  "HOLD"
#define EVi_BEGIN_UI_NAME "BEGIN"
#define EVi_END_UI_NAME   "END"
#define EVi_ALIGN_UI_NAME "ALIGN"







