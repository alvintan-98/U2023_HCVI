#ifndef MICRO_INSTR_TYPES_H
#define MICRO_INSTR_TYPES_H

 /****************************************************************************
   Copyright (C) LTX-Credence 2010. All rights reserved.

   Module:
      GenericMicroInstr.h

   Created:
      10/7/2010

   Purpose:
      Contains enums which are used to describe the type of micro-instruction.
      This is used by MicroInstParser.h and GenericMicroInstr.h and any tester
      specific file which will defined the micro-instructions for that tester.
 */


/*
 * specify what we can expect as the next token following a micro instruction
 */
enum Param
{
    EVi_NO_PARAM,
    EVi_LABEL,
    EVi_NON_NUMERIC_LABEL,
    EVi_CONDITION,
    EVi_FLAG,
    EVi_MODE,
    EVi_FAILED_PARAM,
    EVi_APG_INT,
    EVi_FIELD_CHAR,
    EVi_LABEL_COUNT,
    EVi_LC_COUNT,
    EVi_INIT_INT,
    EVi_TRIGGER_REF_NAME,
    EVi_DSP_CONTROL_REF_NAME,
    EVi_SET_FLAG,
    EVi_RESET_FLAG,
    EVi_GENERIC_SUB_NAME,
    EVi_GEN_RPT_VALUE,
    EVi_RPT_VALUE,
    EVi_MAX_PARAM_TYPE
};


// temporary code so we can do pattern compile.

#define EVi_CPM_RPT_INT EVi_RPT_VALUE
#define EVi_DPM_RPT_INT EVi_GEN_RPT_VALUE
#define EVi_ACTION_NAME EVi_Nop
#define EVi_DPM_SHIFT_INT EVi_GEN_RPT_VALUE



enum InstrType {
	EVi_TYPE1,
	EVi_TYPE2,
	EVi_TYPE3,
	EVi_TYPE4,
	EVi_APGW_BANK,
	EVi_APGX_BANK,
	EVi_APGY_BANK,
	EVi_APGZ_BANK,
	EVi_TYPE5,	/* Used for APG X field instruction type (for Delta/STE) */
	EVi_TYPE6,	/* Used for APG Y field instruction type (for Delta/STE) */
	EVi_TYPE7,	/* Used for APG D field instruction type (for Delta/STE) */
	EVi_TYPE8,	/* Used for APG E field instruction type (for Delta/STE) */
	EVi_TYPE9	/* Used for Global field instruction type (VX500) */
};

// EVi_MicroTypes is NOT a  bit-field.
// When its a EVi_RefInst, its upper 2 nibbles contains EVi_RefType.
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
    EVi_OtherInst
};

#define EVi_MicroTypeMask 0xFF

// RefType although is defined as bit-field, but only one value will be set.
// Its kept as bit-field since we want to leave the lower 8-bits for EVi_MicroTypes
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
    EVi_RefCLoopA      = 0x0F00,
    EVi_RefCLoopB      = 0x1000,
    EVi_RefCLoopC      = 0x1100,
    EVi_RefCLoopD      = 0x1200,
    EVi_RefCEndLoopA   = 0x1300,
    EVi_RefCEndLoopB   = 0x1400,
    EVi_RefCEndLoopC   = 0x1500,
    EVi_RefCEndLoopD   = 0x1600,
};
  
#define EVi_MicroRefMask 0xFF00


#endif







