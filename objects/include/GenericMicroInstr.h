
 /****************************************************************************
   Copyright (C) LTX-Credence 2010. All rights reserved.

   Module:
      GenericMicroInstr.h

   Created:
      10/7/2010

   Purpose:
      Contains the definitions of the micro instruction parser for Generic patterns.

 */

#pragma once
#define GENERIC_MICRO_INSTR_H

#include <UTLCommonPatTypes.h>
#include <MicroInstParser.h>




/*
 * all the type1 instructions
 */
static EVi_Instr generic_vlsi_type1_instructions[] = {
    { "NOP",            UTL_GENERIC_NOP,                            EVi_Nop,                                         EVi_NO_PARAM          },
    { "COND",           UTL_GENERIC_COND,                      EVi_OtherInst,                                        EVi_CONDITION         },
    { "JSR",            UTL_GENERIC_JUMP_SUB,                  (EVi_MicroTypes)(+EVi_RefInst | EVi_RefJsr),           EVi_NON_NUMERIC_LABEL },
    { "CJSR",           UTL_GENERIC_COND_JUMP_SUB,             (EVi_MicroTypes)(+EVi_RefInst | EVi_RefJsr),           EVi_NON_NUMERIC_LABEL },
    { "JMP",            UTL_GENERIC_JUMP,                      (EVi_MicroTypes)(+EVi_RefInst | EVi_RefJmp),           EVi_NON_NUMERIC_LABEL },
    { "CJMP",           UTL_GENERIC_COND_JUMP,                 (EVi_MicroTypes)(+EVi_RefInst | EVi_RefJmp),           EVi_NON_NUMERIC_LABEL },
    { "ENDLOOPA",       UTL_GENERIC_END_LOOPA,                 (EVi_MicroTypes)(+EVi_RefInst | EVi_RefEndLoopA),      EVi_NO_PARAM          },
    { "ENDLOOPB",       UTL_GENERIC_END_LOOPB,                 (EVi_MicroTypes)(+EVi_RefInst | EVi_RefEndLoopB),      EVi_NO_PARAM          },
    { "ENDLOOPC",       UTL_GENERIC_END_LOOPC,                 (EVi_MicroTypes)(+EVi_RefInst | EVi_RefEndLoopC),      EVi_NO_PARAM          },
    { "ENDLOOPD",       UTL_GENERIC_END_LOOPD,                 (EVi_MicroTypes)(+EVi_RefInst | EVi_RefEndLoopD),      EVi_NO_PARAM          },
    { "RPT",            UTL_GENERIC_REPEAT,                    EVi_RptInst,                                          EVi_GEN_RPT_VALUE     },
    { "LOOPA",          UTL_GENERIC_START_LOOPA,               (EVi_MicroTypes)(+EVi_RefInst | EVi_RefLoopA),         EVi_GEN_RPT_VALUE     },
    { "LOOPB",          UTL_GENERIC_START_LOOPB,               (EVi_MicroTypes)(+EVi_RefInst | EVi_RefLoopB),         EVi_GEN_RPT_VALUE     },
    { "LOOPC",          UTL_GENERIC_START_LOOPC,               (EVi_MicroTypes)(+EVi_RefInst | EVi_RefLoopC),         EVi_GEN_RPT_VALUE     },
    { "LOOPD",          UTL_GENERIC_START_LOOPD,               (EVi_MicroTypes)(+EVi_RefInst | EVi_RefLoopD),         EVi_GEN_RPT_VALUE     },
    { "MATCHVECTOR",    UTL_GENERIC_MATCH_VECTOR,              EVi_OtherInst,                                        EVi_GEN_RPT_VALUE     },
    { "STOP_IDLE",      UTL_GENERIC_STOP_IDLE,                 EVi_OtherInst,                                        EVi_NO_PARAM          },
    { "STOP_FAIL",      UTL_GENERIC_STOP_FAIL,                 EVi_OtherInst,                                        EVi_NO_PARAM          },
    { "USEQ_FAIL",      UTL_GENERIC_USEQ_FAIL,                 EVi_OtherInst,                                        EVi_NO_PARAM          },
    { "RPT_CPU",        UTL_GENERIC_REPEAT_CPU,                EVi_OtherInst,                                        EVi_NO_PARAM          },
    { "LOOP_CPU",       UTL_GENERIC_START_LOOP_CPU,            (EVi_MicroTypes)(+EVi_RefInst | EVi_RefLoopCPU),       EVi_NO_PARAM          },
    { "ENDLOOP_CPU",    UTL_GENERIC_END_LOOP_CPU,              (EVi_MicroTypes)(+EVi_RefInst | EVi_RefEndLoopCPU),    EVi_NO_PARAM          },
    { "RET",            UTL_GENERIC_RET_SUB,                   EVi_OtherInst,                                        EVi_NO_PARAM          },
    { "CRET",           UTL_GENERIC_COND_RET_SUB,              EVi_OtherInst,                                        EVi_NO_PARAM          },
    { "JSRI",           UTL_GENERIC_JUMP_SUB_INDIRECT,         EVi_OtherInst,                                        EVi_NO_PARAM          },
    { "CJSRI",          UTL_GENERIC_COND_JUMP_SUB_INDIRECT,    EVi_OtherInst,                                        EVi_NO_PARAM          },
    { "LCA",            UTL_GENERIC_LOAD_COUNTERA,             EVi_OtherInst,                                        EVi_LC_COUNT          },
    { "LCB",            UTL_GENERIC_LOAD_COUNTERB,             EVi_OtherInst,                                        EVi_LC_COUNT          },
    { "LCC",            UTL_GENERIC_LOAD_COUNTERC,             EVi_OtherInst,                                        EVi_LC_COUNT          },
    { "LCD",            UTL_GENERIC_LOAD_COUNTERD,             EVi_OtherInst,                                        EVi_LC_COUNT          },
    { "STOP_KA",        UTL_GENERIC_STOP_KEEP_ALIVE,           EVi_OtherInst,                                        EVi_NO_PARAM          },
    { "CENDLOOPA", 	UTL_GENERIC_END_CLOOPA,	            (EVi_MicroTypes)(+EVi_RefInst | EVi_RefCEndLoopA),	     EVi_CONDITION         },
    { "CENDLOOPB",	UTL_GENERIC_END_CLOOPB,	            (EVi_MicroTypes)(+EVi_RefInst | EVi_RefCEndLoopB),	     EVi_CONDITION         },
    { "CENDLOOPC",	UTL_GENERIC_END_CLOOPC,	            (EVi_MicroTypes)(+EVi_RefInst | EVi_RefCEndLoopC),	     EVi_CONDITION         },
    { "CENDLOOPD",	UTL_GENERIC_END_CLOOPD,	            (EVi_MicroTypes)(+EVi_RefInst | EVi_RefCEndLoopD),	     EVi_CONDITION         },
    { "CLOOPA",	 	UTL_GENERIC_START_CLOOPA,	            (EVi_MicroTypes)(+EVi_RefInst | EVi_RefCLoopA),	  EVi_GEN_CLOOP_COUNT_VALUE },
    { "CLOOPB",	 	UTL_GENERIC_START_CLOOPB,	            (EVi_MicroTypes)(+EVi_RefInst | EVi_RefCLoopB),	  EVi_GEN_CLOOP_COUNT_VALUE },
    { "CLOOPC",	 	UTL_GENERIC_START_CLOOPC,	            (EVi_MicroTypes)(+EVi_RefInst | EVi_RefCLoopC),	  EVi_GEN_CLOOP_COUNT_VALUE },
    { "CLOOPD",	 	UTL_GENERIC_START_CLOOPD,	            (EVi_MicroTypes)(+EVi_RefInst | EVi_RefCLoopD),	  EVi_GEN_CLOOP_COUNT_VALUE },
    { "SELECT",         UTL_GENERIC_SELECT,                    EVi_OtherInst,                                        EVi_INIT_INT          },                 /* used for DSP Send 3GL+ */

    // introduced with Stinger (GX)
    { "ENDLOOPE",	UTL_GENERIC_END_LOOPE,                 (EVi_MicroTypes)(+EVi_RefInst | EVi_RefEndLoopE),      EVi_NO_PARAM          },
    { "ENDLOOPF",	UTL_GENERIC_END_LOOPF,                 (EVi_MicroTypes)(+EVi_RefInst | EVi_RefEndLoopF),      EVi_NO_PARAM          },
    { "ENDLOOPG",	UTL_GENERIC_END_LOOPG,                 (EVi_MicroTypes)(+EVi_RefInst | EVi_RefEndLoopG),      EVi_NO_PARAM          },
    { "ENDLOOPH",	UTL_GENERIC_END_LOOPH,                 (EVi_MicroTypes)(+EVi_RefInst | EVi_RefEndLoopH),      EVi_NO_PARAM          },
    { "LOOPE",    	UTL_GENERIC_START_LOOPE, 		(EVi_MicroTypes)(+EVi_RefInst | EVi_RefLoopE),   	EVi_GEN_RPT_VALUE     	},
    { "LOOPF",      UTL_GENERIC_START_LOOPF,       (EVi_MicroTypes)(+EVi_RefInst | EVi_RefLoopF),    	EVi_GEN_RPT_VALUE     	},
    { "LOOPG",      UTL_GENERIC_START_LOOPG,       (EVi_MicroTypes)(+EVi_RefInst | EVi_RefLoopG),    	EVi_GEN_RPT_VALUE     	},
    { "LOOPH",      UTL_GENERIC_START_LOOPH,       (EVi_MicroTypes)(+EVi_RefInst | EVi_RefLoopH),     	EVi_GEN_RPT_VALUE     	},
    { "CLOOPE",	 	UTL_GENERIC_START_CLOOPE,	    (EVi_MicroTypes)(+EVi_RefInst | EVi_RefCLoopE),	  	EVi_GEN_CLOOP_COUNT_VALUE},
    { "CLOOPF",	 	UTL_GENERIC_START_CLOOPF,	    (EVi_MicroTypes)(+EVi_RefInst | EVi_RefCLoopF),	  	EVi_GEN_CLOOP_COUNT_VALUE},
    { "CLOOPG",	 	UTL_GENERIC_START_CLOOPG,	    (EVi_MicroTypes)(+EVi_RefInst | EVi_RefCLoopG),	  	EVi_GEN_CLOOP_COUNT_VALUE},
    { "CLOOPH",	 	UTL_GENERIC_START_CLOOPH,	    (EVi_MicroTypes)(+EVi_RefInst | EVi_RefCLoopH),	  	EVi_GEN_CLOOP_COUNT_VALUE},
    { "CENDLOOPE", 	UTL_GENERIC_END_CLOOPE,	    (EVi_MicroTypes)(+EVi_RefInst | EVi_RefCEndLoopE),	EVi_CONDITION         	},
    { "CENDLOOPF",	UTL_GENERIC_END_CLOOPF,	    (EVi_MicroTypes)(+EVi_RefInst | EVi_RefCEndLoopF),	EVi_CONDITION         	},
    { "CENDLOOPG",	UTL_GENERIC_END_CLOOPG,	    (EVi_MicroTypes)(+EVi_RefInst | EVi_RefCEndLoopG),	EVi_CONDITION         	},
    { "CENDLOOPH",	UTL_GENERIC_END_CLOOPH,	    (EVi_MicroTypes)(+EVi_RefInst | EVi_RefCEndLoopH),	EVi_CONDITION         	},
    { "USEQ",		UTL_GENERIC_USEQ,	    EVi_OtherInst,					EVi_GEN_CLOOP_COUNT_VALUE },
    { "USEQ_END",	UTL_GENERIC_USEQ_END,            EVi_OtherInst,                                    	EVi_NO_PARAM          	},
    { "SPMATCH",	UTL_GENERIC_SINGLE_PASS_MATCH, EVi_OtherInst,                                    	EVi_SPMATCH_TYPE       	},
    { "ARM",	        UTL_GENERIC_ARM,               EVi_OtherInst,                                    	EVi_ARM_VALUE          	}
    
};

#define GENERIC_VLSI_TYPE1_INSTR_CNT    (EV_DIM (generic_vlsi_type1_instructions))



/*
// all the SCAN type1 instructions
 */
static EVi_Instr scan_type1_instructions[] = {
    { "NOP",            UTL_GENERIC_NOP,                            EVi_Nop,                                              EVi_NO_PARAM          },
    { "RPT",            UTL_GENERIC_REPEAT,                    EVi_RptInst,                                          EVi_GEN_RPT_VALUE     }
};

#define GENERIC_SCAN_TYPE1_INSTR_CNT    (EV_DIM (scan_type1_instructions))

/*
// all the KAP type1 instructions
 */
static EVi_Instr kap_type1_instructions[] = {
    { "NOP",            UTL_GENERIC_NOP,                            EVi_Nop,                                              EVi_NO_PARAM          },
    { "RPT",            UTL_GENERIC_REPEAT,                    EVi_RptInst,                                          EVi_GEN_RPT_VALUE     },
    { "LOOPA",          UTL_GENERIC_START_LOOPA,               (EVi_MicroTypes)(+EVi_RefInst | EVi_RefLoopA),         EVi_GEN_RPT_VALUE     },
    { "LOOPB",          UTL_GENERIC_START_LOOPB,               (EVi_MicroTypes)(+EVi_RefInst | EVi_RefLoopB),         EVi_GEN_RPT_VALUE     },
    { "LOOPC",          UTL_GENERIC_START_LOOPC,               (EVi_MicroTypes)(+EVi_RefInst | EVi_RefLoopC),         EVi_GEN_RPT_VALUE     },
    { "LOOPD",          UTL_GENERIC_START_LOOPD,               (EVi_MicroTypes)(+EVi_RefInst | EVi_RefLoopD),         EVi_GEN_RPT_VALUE     },
    { "LOOPE",    	UTL_GENERIC_START_LOOPE, 		(EVi_MicroTypes)(+EVi_RefInst | EVi_RefLoopE),   	EVi_GEN_RPT_VALUE     	},
    { "LOOPF",      UTL_GENERIC_START_LOOPF,       (EVi_MicroTypes)(+EVi_RefInst | EVi_RefLoopF),    	EVi_GEN_RPT_VALUE     	},
    { "LOOPG",      UTL_GENERIC_START_LOOPG,       (EVi_MicroTypes)(+EVi_RefInst | EVi_RefLoopG),    	EVi_GEN_RPT_VALUE     	},
    { "LOOPH",      UTL_GENERIC_START_LOOPH,       (EVi_MicroTypes)(+EVi_RefInst | EVi_RefLoopH),     	EVi_GEN_RPT_VALUE     	},
    { "ENDLOOPA",       UTL_GENERIC_END_LOOPA,                 (EVi_MicroTypes)(+EVi_RefInst | EVi_RefEndLoopA),      EVi_NO_PARAM          },
    { "ENDLOOPB",       UTL_GENERIC_END_LOOPB,                 (EVi_MicroTypes)(+EVi_RefInst | EVi_RefEndLoopB),      EVi_NO_PARAM          },
    { "ENDLOOPC",       UTL_GENERIC_END_LOOPC,                 (EVi_MicroTypes)(+EVi_RefInst | EVi_RefEndLoopC),      EVi_NO_PARAM          },
    { "ENDLOOPD",       UTL_GENERIC_END_LOOPD,                 (EVi_MicroTypes)(+EVi_RefInst | EVi_RefEndLoopD),      EVi_NO_PARAM          },
    { "ENDLOOPE",	UTL_GENERIC_END_LOOPE,                 (EVi_MicroTypes)(+EVi_RefInst | EVi_RefEndLoopE),      EVi_NO_PARAM          },
    { "ENDLOOPF",	UTL_GENERIC_END_LOOPF,                 (EVi_MicroTypes)(+EVi_RefInst | EVi_RefEndLoopF),      EVi_NO_PARAM          },
    { "ENDLOOPG",	UTL_GENERIC_END_LOOPG,                 (EVi_MicroTypes)(+EVi_RefInst | EVi_RefEndLoopG),      EVi_NO_PARAM          },
    { "ENDLOOPH",	UTL_GENERIC_END_LOOPH,                 (EVi_MicroTypes)(+EVi_RefInst | EVi_RefEndLoopH),      EVi_NO_PARAM          },
};

#define GENERIC_KAP_TYPE1_INSTR_CNT    (EV_DIM (kap_type1_instructions))


/* 
 * all the type2 instructions
 */
static EVi_Instr generic_vlsi_type2_instructions[] = {
    { "CA--",           UTL_GENERIC_DCA,                   EVi_OtherInst,          EVi_NO_PARAM },
    { "CB--",           UTL_GENERIC_DCB,                   EVi_OtherInst,          EVi_NO_PARAM },
    { "CC--",           UTL_GENERIC_DCC,                   EVi_OtherInst,          EVi_NO_PARAM },
    { "CD--",           UTL_GENERIC_DCD,                   EVi_OtherInst,          EVi_NO_PARAM },
    { "FAIL_ON",        UTL_GENERIC_FAIL_ENABLED,          EVi_OtherInst,          EVi_NO_PARAM },
    { "FAIL_OFF",       UTL_GENERIC_FAIL_DISABLED,         EVi_OtherInst,          EVi_NO_PARAM },
    { "TC_ON",          UTL_GENERIC_TEST_COUNT_ENABLE,     EVi_OtherInst,          EVi_NO_PARAM },
    { "TC_OFF",         UTL_GENERIC_TEST_COUNT_DISABLE,    EVi_OtherInst,          EVi_NO_PARAM },
    { "FAIL_SEQF",      UTL_GENERIC_FAIL_SEQF,             EVi_OtherInst,          EVi_NO_PARAM },
    { "SETFLAG",        UTL_GENERIC_FLAG,                  EVi_OtherInst,          EVi_SET_FLAG   },
    { "RESETFLAG",      UTL_GENERIC_RESET_FLAG,		EVi_OtherInst,          EVi_RESET_FLAG },
    { "USEQ_WAIT",      UTL_GENERIC_WAIT_USEQ,             EVi_OtherInst,          EVi_NO_PARAM },
};

#define GENERIC_VLSI_TYPE2_INSTR_CNT	(EV_DIM (generic_vlsi_type2_instructions))
#define GENERIC_SCAN_TYPE2_INSTR_CNT 0


/*
 * all the type4 instructions
 */
static EVi_Instr generic_vlsi_type4_instructions[] = {
	{ "EVTRIG",    	UTL_GENERIC_TRIG,	EVi_TrigInst,	EVi_TRIGGER_REF_NAME },
	{ "EVINIT",     UTL_GENERIC_RESYNC, 	EVi_InitInst,	EVi_TRIGGER_REF_NAME }, 
	{ "START",      UTL_GENERIC_START, 	EVi_StartInst,	EVi_DSP_CONTROL_REF_NAME },
	{ "NEXT",       UTL_GENERIC_NEXT,	EVi_NextInst,	EVi_DSP_CONTROL_REF_NAME },
	{ "HOLD",       UTL_GENERIC_HOLD,	EVi_HoldInst,	EVi_DSP_CONTROL_REF_NAME },
	{ "ALIGN",      UTL_GENERIC_ALIGN,	EVi_AlignInst,	EVi_DSP_CONTROL_REF_NAME }
};

#define GENERIC_VLSI_TYPE4_INSTR_CNT (EV_DIM (generic_vlsi_type4_instructions))


/*
 * all the conditional parameters 
 */
static EVi_Cond generic_vlsi_conditions[] = {
    { "F1",         UTL_COND_F1       },
    { "F2",         UTL_COND_F2       },
    { "F3",         UTL_COND_F3       },
    { "!F1",        UTL_COND_NOT_F1   },
    { "!F2",        UTL_COND_NOT_F2   },
    { "!F3",        UTL_COND_NOT_F3   },
    { "NZCA", 	    UTL_COND_NZCA     },
    { "NZCB", 	    UTL_COND_NZCB     },
    { "NZCC",       UTL_COND_NZCC     },
    { "NZCD", 	    UTL_COND_NZCD     },
    { "PASS", 	    UTL_COND_PASS     },
    { "FAIL", 	    UTL_COND_FAIL     },
    { "SEQF",       UTL_COND_SEQF     },
    { "!SEQF", 	    UTL_COND_NOT_SEQF },
    { "GF", 	    UTL_COND_GF       },
    { "!GF", 	    UTL_COND_NOT_GF   },
    { "USBF", 	    UTL_COND_USBF     },
    { "ARMED",      UTL_COND_ARMED      },
    { "!ARMED",     UTL_COND_NOT_ARMED  },
    { "ARM_READY",  UTL_COND_ARM_READY  },
    { "!ARM_READY", UTL_COND_NOT_ARM_READY  },
};
#define GENERIC_VLSI_COND_CNT (EV_DIM (generic_vlsi_conditions))



/*
 * all the flag parameters
 */
static EVi_Flag generic_vlsi_flags[] = {
    { "F1",         UTL_GENERIC_FLAG_F1,        "ON",   "OFF" , true },
    { "F2",         UTL_GENERIC_FLAG_F2,        "ON",   "OFF" , true },
    { "F3",         UTL_GENERIC_FLAG_F3,        "ON",   "OFF" , true },
    { "CPU",        UTL_GENERIC_FLAG_CPU,       "ON",   "OFF" , true },
    { "SEQF",       UTL_GENERIC_FLAG_SEQF,      "ON",   "OFF" , true },
    { "GF",         UTL_GENERIC_FLAG_GF,        "ON",   "OFF" , true },
    { "USBF",       UTL_GENERIC_FLAG_USBF,      "ON",   "OFF" , true },
    { "ARMED",      UTL_GENERIC_FLAG_ARMED,     "ON",   "OFF" , true },
    { "ARM_BUSY",   UTL_GENERIC_FLAG_ARM_BUSY,  "ON",   "OFF" , true }
};
#define GENERIC_VLSI_FLAG_CNT (EV_DIM (generic_vlsi_flags))


/*
 * bit pattern for arm_types
 */
#define UTL_GENERIC_ARM_DDR3_DQS_WL   0x80000001
#define UTL_GENERIC_ARM_LPDDR3_DQS_WL 0x80000002
#define UTL_GENERIC_ARM_LPDDR3_CA_TR  0x80000003

/*
 * all the ARM parameters
 */
static EVi_ArmType generic_vlsi_arm_types[] = {
    { "DDR3_DQS_WL",         UTL_GENERIC_ARM_DDR3_DQS_WL },
    { "LPDDR3_DQS_WL",       UTL_GENERIC_ARM_LPDDR3_DQS_WL },
    { "LPDDR3_CA_TR",        UTL_GENERIC_ARM_LPDDR3_CA_TR }
};
#define GENERIC_VLSI_ARM_CNT (EV_DIM (generic_vlsi_arm_types))



/*
 * bit pattern for SPMatch types
 */
#define UTL_GENERIC_SPMATCH_CMP     0x80000001
#define UTL_GENERIC_SPMATCH_CMP_DRV 0x80000002

/*
 * all the SPMatch parameters
 */
static EVi_SPMatchType generic_vlsi_spmatch_types[] = {
    { "CMP",         UTL_GENERIC_SPMATCH_CMP },
    { "CMP_DRV",     UTL_GENERIC_SPMATCH_CMP_DRV },
};
#define GENERIC_VLSI_SPMATCH_CNT (EV_DIM (generic_vlsi_spmatch_types))


/*
 * This is a dummy definition for RPT symbol argument case (also used for APG counter symbols)
 */
#define EVi_RPT_PIPE            0x0000000C


/*
 * The symbol table for CPM RPT instruction
 */
static EVi_Instr generic_rpt_instructions[] = {
        { "SendPipeline", EVi_RPT_PIPE },
        { "MatchPipeline", EVi_RPT_PIPE }
};
#define GENERIC_RPT_INSTR_CNT (EV_DIM (generic_rpt_instructions))
extern const int VX6_RPT_DPMPIPELINE;
extern const int VX6_RPT_MATCHPIPELINE;



