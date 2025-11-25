#ifndef XS_MICRO_INST_DEF_H
#define XS_MICRO_INST_DEF_H

 /****************************************************************************
   Copyright (C) LTX-Credence 2010. All rights reserved.

   Module:
      XS_MicroInstrDef.h

   Created:
      10/18/2010

   Purpose:
      Contains the definitions of the micro instruction parser for Generic patterns.

 */



#define EV_DIM(aa) (sizeof(aa)/sizeof(aa[0]))	/* meant to be used to size statically intiallized arrays */


#define Vx6_HfmInvalidTCIInstr   -1
#define Vx6_HfmInvalidCondInstr  -2
#define Vx6_HfmInvalidAPGInstr   -3
#define Vx6_HfmInvalidMTOInstr   -4



/*
 * bit pattern for type1 instruc
*/

#define EVi_VX6_NOP			0x00000000
#define EVi_VX6_RPT		        0x00000001
#define EVi_VX6_CPM_COND		0x00000002
#define EVi_VX6_CPM_JSR		        0x00000003
#define EVi_VX6_CPM_CJSR		0x00000004
#define EVi_VX6_CPM_JMP		        0x00000005
#define EVi_VX6_CPM_CJMP		0x00000006
#define EVi_VX6_CPM_ENDL1		0x00000007
#define EVi_VX6_CPM_ENDL2		0x00000008
#define EVi_VX6_CPM_ENDL3		0x00000009
#define EVi_VX6_CPM_ENDL4		0x0000000A
#define EVi_VX6_CPM_RET		        0x0000000B
#define EVi_VX6_CPM_CRET		0x0000000C
#define EVi_VX6_CPM_JSRI		0x0000000D
#define EVi_VX6_CPM_CJSRI		0x0000000E
#define EVi_VX6_CPM_RPTP		0x0000000F
#define EVi_VX6_CPM_FLAG		0x00000010
#define EVi_VX6_CPM_MODE		0x00000011
#define EVi_VX6_CPM_LC1		        0x00000012      // LCn and LCRn instr. must
#define EVi_VX6_CPM_LC2		        0x00000013      // remain in sequential order for
#define EVi_VX6_CPM_LC3		        0x00000014      // checking combination with DCn
#define EVi_VX6_CPM_LC4		        0x00000015
#define EVi_VX6_CPM_LCR1		0x00000016
#define EVi_VX6_CPM_LCR2		0x00000017
#define EVi_VX6_CPM_LCR3		0x00000018
#define EVi_VX6_CPM_LCR4		0x00000019
#define EVi_VX6_CPM_STOP		0x0000001A
#define EVi_VX6_CPM_STOPFAIL		0x0000001B
#define EVi_VX6_CPM_MEMLOG              0x0000001C
#define EVi_VX6_CPM_KA                  0x0000001D

#define EVi_VX6_CPM_TYPE1_MASK	0x0000001F

/*
 * bit pattern for type1 instructions
 */
#define EVi_VX6_DPM_SHD                0x00000002

#define EVi_VX6_DPM_TYPE1_MASK	       0x0000000B





/* 
 * bit pattern for type2 instructinos
 */
#define EVi_VX6_DC1			0x00000100
#define EVi_VX6_DC2			0x00000200
#define EVi_VX6_DC3			0x00000400
#define EVi_VX6_DC4			0x00000800
#define EVi_VX6_APG			0x00001000
#define EVi_VX6_APG_RESET		0x00002000
#define EVi_VX6_FLOG                    0x00004000
#define EVi_VX6_FLOGX2                  0x00008000
#define EVi_VX6_FAIL_ENABLED		0x00010000
#define EVi_VX6_FAIL_DISABLED		0x00020000
#define EVi_VX6_TEST_COUNT_ENABLE	0x00040000
#define EVi_VX6_TEST_COUNT_DISABLE	0x00080000
#define EVi_VX6_FLAG                    0x00100000
#define EVi_VX6_CPM_TYPE2_MASK		0x001F0F00	// APG and APG_RESET are not for programming the tester so mask them

#define EVs_VX6_APG_RESET "APG_RESET"



#define EVs_VX6_APG "APG"
#define EVs_VX6_FLOG "FLOG"
#define EVs_VX6_TR "TR"
#define EVs_VX6_SLOG "SLOG"






/*
 * bit pattern for type3 instructions
 */
#define EVi_VX6_LDA			0x10000000
#define EVi_VX6_SDP			0x20000000
#define EVi_VX6_LLA			0x40000000
#define EVi_VX6_CPMTRIG                 0x80000000	// Pseudo micro instruction.
							// For setting up the TSINT scope sync channel
#define EVi_VX6_CPMTRIG_uCode           0x10000000
#define EVi_VX6_SELECT 		        0x04000000	// SELECT pseudo-uinst for DSP Send 3GL+

// The odd CPMTRIG is used for the B-Cycle under the DVM mode
#define EVi_VX6_CPMTRIG_ON_ODD  	0x00008000

#define EVi_VX6_ACT_RST                 0x08000000      // Pseudo instructions

                                                          // for Action Bus [Action_reset = Action_init]
#define EVi_VX6_SLOG                    0x02000000      // Pseudo instruction
#define EVi_VX6_SLOG_ODD                0x00000200      // Pseudo instr

#define EVi_VX6_LADDR                   0x00100000     // Instruction to provide address for send memory
#define EVi_VX6_LCNTR                   0x00200000

#define EVi_VX6_CADDR                   0x00400000     // Instruction to provide address for capture memory
#define EVi_VX6_CCNTR                   0x00800000

#define EVi_VX6_CPM_TYPE3_MASK  	0xFFF00000

#define EVe_VX6_CPM_TYPE3_DVM           (EVi_VX6_CPMTRIG | EVi_VX6_SLOG)

/*
 * bit pattern for type3 instructions
 */
#define EVi_VX6_DPMTRIG                0x80000000	// Pseudo micro instruction,
#define EVi_VX6_DPMTRIG_ON_ODD	       0x00008000
#define EVi_VX6_DPMSLOG                0x02000000	// Pseudo micro instruction
#define EVi_VX6_DPMSLOG_ON_ODD         0x00000200	// Pseudo micro instruction


/*
 * bit pattern for type4 instructions
 */
#define EVi_VX6_ACTION                  0x00000100
#define EVi_VX6_SWCCPM			0x00000080
#define EVi_VX6_SWCDPM			0x00000040
#define EVi_VX6_EVINIT                  0x00000020
#define EVi_VX6_EVTRIG                  0x00000010
#define EVi_VX6_START                   0x00000200
#define EVi_VX6_NEXT                    0x00000400
#define EVi_VX6_HOLD                    0x00000800
#define EVi_VX6_BEGIN                   0x00001000
#define EVi_VX6_END                     0x00002000
#define EVi_VX6_AFLOG                   0x00004000

#define EVi_VX6_CPM_TYPE4_MASK  	0x0000FFF0


/*
 * bit pattern for type5 (APG X and Z fields) instructions
 */
#define	EVi_VX6_CPM_APG_X_NOP		0x00000001
#define	EVi_VX6_CPM_APG_X_BGD		0x00000002
#define	EVi_VX6_CPM_APG_X_INV		0x00000003
#define	EVi_VX6_CPM_APG_X_PUT		0x00000004
#define	EVi_VX6_CPM_APG_X_RST		0x00000005
#define	EVi_VX6_CPM_APG_X_INC		0x00000006
#define	EVi_VX6_CPM_APG_X_DEC		0x00000007
#define	EVi_VX6_CPM_APG_X_SWAP		0x00000008
#define	EVi_VX6_CPM_APG_X_ADV		0x00000009
#define	EVi_VX6_CPM_APG_X_GTVP		0x0000000A
#define	EVi_VX6_CPM_APG_X_GTVN		0x0000000B
#define EVi_VX6_CPM_APG_Z_NOP		0x00000100
#define EVi_VX6_CPM_APG_Z_BGD		0x00000200
#define EVi_VX6_CPM_APG_Z_INV		0x00000300
#define EVi_VX6_CPM_APG_Z_PUT		0x00000400
#define EVi_VX6_CPM_APG_Z_RST		0x00000500
#define EVi_VX6_CPM_APG_Z_INC		0x00000600
#define EVi_VX6_CPM_APG_Z_DEC		0x00000700
#define EVi_VX6_CPM_APG_Z_SWAP		0x00000800
#define	EVi_VX6_CPM_APG_Z_ADV		0x00000900
#define	EVi_VX6_CPM_APG_Z_GTVP		0x00000A00
#define	EVi_VX6_CPM_APG_Z_GTVN		0x00000B00

#define EVe_VX6_CPM_APGX_MASK   0x001F001F
#define EVe_VX6_CPM_APGZ_MASK   0x1F001F00
#define EVi_VX6_CPM_TYPE5_MASK  (EVe_VX6_CPM_APGX_MASK | EVe_VX6_CPM_APGZ_MASK)

/*
 * bit pattern for type6 (APG Y field) instructions
 */
#define	EVi_VX6_CPM_APG_Y_NOP		0x00000001
#define	EVi_VX6_CPM_APG_Y_BGD		0x00000002
#define	EVi_VX6_CPM_APG_Y_INV		0x00000003
#define	EVi_VX6_CPM_APG_Y_PUT		0x00000004
#define	EVi_VX6_CPM_APG_Y_RST		0x00000005
#define	EVi_VX6_CPM_APG_Y_INC		0x00000006
#define	EVi_VX6_CPM_APG_Y_DEC		0x00000007
#define	EVi_VX6_CPM_APG_Y_SWAP		0x00000008
#define	EVi_VX6_CPM_APG_Y_ADV		0x00000009
#define	EVi_VX6_CPM_APG_Y_GTVP		0x0000000A
#define	EVi_VX6_CPM_APG_Y_GTVN		0x0000000B

#define EVi_VX6_CPM_TYPE6_MASK	0x001F001F

/*
 * bit pattern for type7 (APG D & F fields) instructions
 */
#define	EVi_VX6_CPM_APG_D_NOP		0x00000001
#define	EVi_VX6_CPM_APG_D_BGD		0x00000002
#define	EVi_VX6_CPM_APG_D_INV		0x00000003
#define	EVi_VX6_CPM_APG_D_PUT		0x00000004
#define	EVi_VX6_CPM_APG_D_RST		0x00000005
#define	EVi_VX6_CPM_APG_D_LSH1		0x00000006
#define	EVi_VX6_CPM_APG_D_LSH0		0x00000007
#define	EVi_VX6_CPM_APG_D_SWAP		0x00000008
#define	EVi_VX6_CPM_APG_D_LROT		0x00000009
#define	EVi_VX6_CPM_APG_F_NOP		0x00000100
#define	EVi_VX6_CPM_APG_F_BGD		0x00000200
#define	EVi_VX6_CPM_APG_F_INV		0x00000300
#define	EVi_VX6_CPM_APG_F_PUT		0x00000400
#define	EVi_VX6_CPM_APG_F_RST		0x00000500
#define	EVi_VX6_CPM_APG_F_LSH1		0x00000600
#define	EVi_VX6_CPM_APG_F_LSH0		0x00000700
#define	EVi_VX6_CPM_APG_F_SWAP		0x00000800
#define	EVi_VX6_CPM_APG_F_LROT		0x00000900

#define EVe_VX6_CPM_APGD_MASK   0x000F000F
#define EVe_VX6_CPM_APGF_MASK   0x0F000F00
#define EVi_VX6_CPM_TYPE7_MASK  (EVe_VX6_CPM_APGD_MASK | EVe_VX6_CPM_APGF_MASK)


/*
 * bit pattern for type8 (APG E & G fields) instructions
 */

#define	EVi_VX6_CPM_APG_E_NOP		0x00000001
#define	EVi_VX6_CPM_APG_E_BGD		0x00000002
#define	EVi_VX6_CPM_APG_E_INV		0x00000003
#define	EVi_VX6_CPM_APG_E_PUT		0x00000004
#define	EVi_VX6_CPM_APG_E_RST		0x00000005
#define	EVi_VX6_CPM_APG_E_LSH1		0x00000006
#define	EVi_VX6_CPM_APG_E_LSH0		0x00000007
#define	EVi_VX6_CPM_APG_E_SWAP		0x00000008
#define	EVi_VX6_CPM_APG_E_LROT		0x00000009
#define	EVi_VX6_CPM_APG_G_NOP		0x00000100
#define	EVi_VX6_CPM_APG_G_BGD		0x00000200
#define	EVi_VX6_CPM_APG_G_INV		0x00000300
#define	EVi_VX6_CPM_APG_G_PUT		0x00000400
#define	EVi_VX6_CPM_APG_G_RST		0x00000500
#define	EVi_VX6_CPM_APG_G_LSH1		0x00000600
#define	EVi_VX6_CPM_APG_G_LSH0		0x00000700
#define	EVi_VX6_CPM_APG_G_SWAP		0x00000800
#define	EVi_VX6_CPM_APG_G_LROT		0x00000900

#define EVe_VX6_CPM_APGE_MASK   0x000F000F
#define EVe_VX6_CPM_APGG_MASK   0x0F000F00
#define EVi_VX6_CPM_TYPE8_MASK  (EVe_VX6_CPM_APGE_MASK | EVe_VX6_CPM_APGG_MASK)

/*
 * bit pattern for type9 (APG E field) instructions
 */
#define	EVi_VX6_CPM_GET		0x00000001
#define	EVi_VX6_CPM_HLG		0x00000002

#define EVi_VX6_CPM_TYPE9_MASK	0x000F000F
							


/*
 * bit pattern for conditions
 */
#define EVi_VX6_COND_TRUE 		0x40000000
#define EVi_VX6_COND_EXTD2 		0x40000001
#define EVi_VX6_COND_FAIL 		0x40000002
#define EVi_VX6_COND_PASS 		0x40000003
#define EVi_VX6_COND_NZC1 		0x40000004
#define EVi_VX6_COND_NZC2 		0x40000005
#define EVi_VX6_COND_NZC3 		0x40000006
#define EVi_VX6_COND_NZC4 		0x40000007
#define EVi_VX6_COND_CONT 		0x40000008
#define EVi_VX6_COND_SEQF		0x4000000A
#define EVi_VX6_COND_F1		        0x4000000C
#define EVi_VX6_COND_F2		        0x4000000D
#define EVi_VX6_COND_F3		        0x4000000E
#define EVi_VX6_COND_GF	                0x4000000F
#define EVi_VX6_COND_CPU		0x40000010
#define EVi_VX6_COND_NOT_FAIL 		0x40000102
#define EVi_VX6_COND_NOT_NZC1 		0x40000104
#define EVi_VX6_COND_NOT_NZC2 		0x40000105
#define EVi_VX6_COND_NOT_NZC3 		0x40000106
#define EVi_VX6_COND_NOT_NZC4 		0x40000107
#define EVi_VX6_COND_NOT_CONT 		0x40000108
#define EVi_VX6_COND_NOT_SEQF		0x4000010A
#define EVi_VX6_COND_NOT_F1		0x4000010C
#define EVi_VX6_COND_NOT_F2		0x4000010D
#define EVi_VX6_COND_NOT_F3		0x4000010E
#define EVi_VX6_COND_NOT_GF		0x4000010F
#define EVi_VX6_COND_FALSE 		0x40000100
#define EVi_VX6_COND_NOT_CPU            0x40000110





/*
 * bit pattern for flags
 */
#define EVi_VX6_FLAG_F1 		0x80000001
#define EVi_VX6_FLAG_F2 		0x80000004
#define EVi_VX6_FLAG_F3 		0x80000010
#define EVi_VX6_FLAG_NSTRST 		0x80000040
#define EVi_VX6_FLAG_CONT 		0x80000100
#define EVi_VX6_FLAG_GF 		0x80000400							  
#define EVi_VX6_FLAG_SEQF 		0x80001000
#define EVi_VX6_FLAG_F4 		0x80004000



/*
 * bit pattern for modesx
 */
#define EVi_VX6_MODE_TCI 		0xC0000010
#define EVi_VX6_MODE_IFAIL 		0xC0000100


#endif









