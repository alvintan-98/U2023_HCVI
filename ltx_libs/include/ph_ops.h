#ifndef PH_OPS_H
#define PH_OPS_H
/*
 *  include/ph_ops.h  --  PH Control opcodes.
 *
 *          needs include/global_opcodes.h    
 */

/*
 *
 *  Revisions:
 * 
 *  95-10-16  bnk   Added opcode PH_POWER_STATUS for getting the status 
 *                  of the SA Power from the PH.  Added PH Control Power 
 *                  status bits.
 *  10-28-93  alski Added the PHRS_SET_TIMEOUT (TM_MAX_GLOBAL_OP + 84) opcode.
 *  10-08-92  tga   Added opcodes PHIF_FP_REQ_STS_FLAGS-
 *                  PHIF_FP_CLR_GETPOS. (spr#3258).
 *  09/15/92    pk  spr #521 - add OCS_SET_BAUD_RATE
 *  07-13-92  alb   spr 164: added ENABLE_ML_UP_KEY
 *  04-10-92  ejg   Added PHRS_CLOSE for rs232
 *  04-08-92  ejg   Added PHRS_SET_OPER_MODE for rs232 local loopback
 *  02-26-91  AMM   Added cookies PH_PAUSE_AUTO, PH_RESUME_AUTO
 *                      PH_LOCK_KEYS, PH_UNLOCK_KEYS
 *  06-27-89  JFS   Added opcodes for prober/handler switch.
 *  03-14-89  blk   comment two cookies no longer used.
 *
 */

#define  PH_STATUS            (TM_MAX_GLOBAL_OP +  1) 
#define  PH_DEBUG_MODE        (TM_MAX_GLOBAL_OP +  2) 
#define  TH_BUS_RESET         (TM_MAX_GLOBAL_OP +  3)
#define  PH_SET_REG           (TM_MAX_GLOBAL_OP +  4)
#define  PH_READ_REG          (TM_MAX_GLOBAL_OP +  5)
#define  PH_STATUS_REG        (TM_MAX_GLOBAL_OP +  6)
#define  TH_EE_PWR_ON         (TM_MAX_GLOBAL_OP +  7)

#define  OCS_WRITE            (TM_MAX_GLOBAL_OP + 10)         
#define  OCS_READ             (TM_MAX_GLOBAL_OP + 11) 
#define  OCS_MODEV_INPUT      (TM_MAX_GLOBAL_OP + 12) 
#define  OCS_RAW              (TM_MAX_GLOBAL_OP + 13) 
#define  OCS_MENU_1           (TM_MAX_GLOBAL_OP + 14) 
#define  OCS_MENU_2           (TM_MAX_GLOBAL_OP + 15) 
#define  OCS_1_CLEAR          (TM_MAX_GLOBAL_OP + 16) 
#define  OCS_2_CLEAR          (TM_MAX_GLOBAL_OP + 17) 
#define  OCS_SET_TONE         (TM_MAX_GLOBAL_OP + 18) 
#define  OCS_TONE             (TM_MAX_GLOBAL_OP + 19) 
#define  OCS_BEEP             (TM_MAX_GLOBAL_OP + 20) 
#define  OCS_ON_LED           (TM_MAX_GLOBAL_OP + 21) 
#define  OCS_OFF_LED          (TM_MAX_GLOBAL_OP + 22) 
#define  OCS_STATUS           (TM_MAX_GLOBAL_OP + 23) 
#define  OCS_SET_BAUD_RATE    (TM_MAX_GLOBAL_OP + 24) 
#define  PHG_ENABLE           (TM_MAX_GLOBAL_OP + 25) 
#define  PHG_REN              (TM_MAX_GLOBAL_OP + 26) 
#define  PHG_RDIS             (TM_MAX_GLOBAL_OP + 27) 
#define  PHG_TIMEOUT          (TM_MAX_GLOBAL_OP + 28) 
#define  PHG_C_TALK           (TM_MAX_GLOBAL_OP + 29) 
#define  PHG_V_TALK           (TM_MAX_GLOBAL_OP + 30) 
#define  PHG_CC_TALK          (TM_MAX_GLOBAL_OP + 31) 
#define  PHG_CV_TALK          (TM_MAX_GLOBAL_OP + 32) 
#define  PHG_VC_TALK          (TM_MAX_GLOBAL_OP + 33) 
#define  PHG_TALK             (TM_MAX_GLOBAL_OP + 34) 
#define  PHG_LISTEN           (TM_MAX_GLOBAL_OP + 35) 
#define  PHG_POLL             (TM_MAX_GLOBAL_OP + 36) 
#define  PHG_C_POLL           (TM_MAX_GLOBAL_OP + 37) 
#define  PHG_V_POLL           (TM_MAX_GLOBAL_OP + 38) 
#define  PHG_SDCL             (TM_MAX_GLOBAL_OP + 39) 
#define  PHG_C_SDCL           (TM_MAX_GLOBAL_OP + 40) 
#define  PHG_V_SDCL           (TM_MAX_GLOBAL_OP + 41) 
#define  PHG_DCL              (TM_MAX_GLOBAL_OP + 42) 
#define  PHG_TRIGGER          (TM_MAX_GLOBAL_OP + 43) 
#define  PHG_C_TRIGGER        (TM_MAX_GLOBAL_OP + 44) 
#define  PHG_V_TRIGGER        (TM_MAX_GLOBAL_OP + 45) 
#define  PHG_UNT_UNL          (TM_MAX_GLOBAL_OP + 46) 
#define  PHG_ANY_SRQ          (TM_MAX_GLOBAL_OP + 47) 
#define  PHG_SRQ              (TM_MAX_GLOBAL_OP + 48) 
#define  PHG_C_SRQ            (TM_MAX_GLOBAL_OP + 49) 
#define  PHG_V_SRQ            (TM_MAX_GLOBAL_OP + 50) 
#define  PHG_ALL_SRQ          (TM_MAX_GLOBAL_OP + 51) 
#define  PHG_EN_SRQ           (TM_MAX_GLOBAL_OP + 52) 
#define  PHG_C_EN_SRQ         (TM_MAX_GLOBAL_OP + 53) 
#define  PHG_V_EN_SRQ         (TM_MAX_GLOBAL_OP + 54) 
#define  PHG_DIS_SRQ          (TM_MAX_GLOBAL_OP + 55) 
#define  PHG_STATUS           (TM_MAX_GLOBAL_OP + 56) 

#define  PHP_ENABLE           (TM_MAX_GLOBAL_OP + 60) 
#define  PHP_WRITE            (TM_MAX_GLOBAL_OP + 61) 
#define  PHP_READ             (TM_MAX_GLOBAL_OP + 62) 
#define  PHP_STATUS           (TM_MAX_GLOBAL_OP + 63) 

#define  TH_INVENTORY         (TM_MAX_GLOBAL_OP + 71)
#define  TH_EE_INIT           (TM_MAX_GLOBAL_OP + 72) 
#define  TH_WR_EE_ADDR        (TM_MAX_GLOBAL_OP + 78)
                       
#define  PHEE_RD_SOCKET_ADAP  (TM_MAX_GLOBAL_OP + 80) 
#define  PHEE_RD_SWAP_BLOCK   (TM_MAX_GLOBAL_OP + 81)
#define  PHEE_WR_SOCKET_ADAP  (TM_MAX_GLOBAL_OP + 82) 
#define  PHEE_WR_SWAP_BLOCK   (TM_MAX_GLOBAL_OP + 83)

#define  PHRS_SET_TIMEOUT     (TM_MAX_GLOBAL_OP + 84)
#define  PHRS_CLOSE           (TM_MAX_GLOBAL_OP + 85)

#define  PHRS_EN_RTS_CTS      (TM_MAX_GLOBAL_OP + 88)
#define  PHRS_DIS_RTS_CTS     (TM_MAX_GLOBAL_OP + 89)
#define  PHRS_OPEN            (TM_MAX_GLOBAL_OP + 90)
#define  PHRS_SET_PARITY      (TM_MAX_GLOBAL_OP + 91)
#define  PHRS_SET_BPC         (TM_MAX_GLOBAL_OP + 92)
#define  PHRS_SET_STOP_BITS   (TM_MAX_GLOBAL_OP + 93)
#define  PHRS_SET_BAUD_RATE   (TM_MAX_GLOBAL_OP + 94)
#define  PHRS_WRITE           (TM_MAX_GLOBAL_OP + 95)
#define  PHRS_READ            (TM_MAX_GLOBAL_OP + 96)
#define  PHRS_STATUS          (TM_MAX_GLOBAL_OP + 97)
#define  PHRS_SET_EOI         (TM_MAX_GLOBAL_OP + 98)
#define  PHRS_DUMP            (TM_MAX_GLOBAL_OP + 99)
#define  PHRS_SET_OPER_MODE   (TM_MAX_GLOBAL_OP + 100)

/* Opcodes for prober and handler interface 
 */
#define  PHIF_SET_PROMPT      (TM_MAX_GLOBAL_OP + 101)
#define  PHIF_SET_PROTOCOL    (TM_MAX_GLOBAL_OP + 102)
#define  PHIF_SET_ACTIVE_MASK (TM_MAX_GLOBAL_OP + 103)
#define  PHIF_SET_DONTCARE_MASK  (TM_MAX_GLOBAL_OP + 104)
#define  PHIF_SET_START_MASK  (TM_MAX_GLOBAL_OP + 105)
#define  PHIF_SET_BREAK_MASK  (TM_MAX_GLOBAL_OP + 106)
#define  PHIF_SET_ERROR_MASK  (TM_MAX_GLOBAL_OP + 107)
#define  PHIF_BIN_ONE         (TM_MAX_GLOBAL_OP + 108)
#define  PHIF_BIN_MULT        (TM_MAX_GLOBAL_OP + 109)
#define  PHIF_RS_GET_TO_EOI   (TM_MAX_GLOBAL_OP + 110)
#define  PHIF_RS_GET_STR_EOI  (TM_MAX_GLOBAL_OP + 111)
#define  PHIF_RS_GET_N        (TM_MAX_GLOBAL_OP + 112)
#define  PHIF_RS_PUT_N        (TM_MAX_GLOBAL_OP + 113)
#define  PHIF_RESYNCH         (TM_MAX_GLOBAL_OP + 114)
#define  PHIF_DUMP            (TM_MAX_GLOBAL_OP + 115)
#define  PHIF_SET_BIN_DELAY   (TM_MAX_GLOBAL_OP + 116)
#define  PHIF_DISABLE_AUTO_START (TM_MAX_GLOBAL_OP + 117)                            
#define  PHIF_849_CMD         (TM_MAX_GLOBAL_OP + 118)  
#define  PHIF_849_CMD_RSP     (TM_MAX_GLOBAL_OP + 119)  
#define  PHIF_SET_849_U_TOUT  (TM_MAX_GLOBAL_OP + 120)               
#define  PHIF_ENA_GET_INHIB   (TM_MAX_GLOBAL_OP + 121)
#define  PHIF_DIS_GET_INHIB   (TM_MAX_GLOBAL_OP + 122) 

/* Opcode for multi-level menus (spr 164)
 */
#define ENABLE_ML_UP_KEY      (TM_MAX_GLOBAL_OP + 123)

/* Opcodes for functions which can be executed via cookies
 * (see Cookies below) or apks invoked from Cadence. spr#3258.
 */
#define  PHIF_FP_REQ_STS_FLAGS  (TM_MAX_GLOBAL_OP + 124)
#define  PHIF_FP_REQ_DIE_COORDS (TM_MAX_GLOBAL_OP + 125)
#define  PHIF_FP_REQ_SITES      (TM_MAX_GLOBAL_OP + 126)
#define  PHIF_FP_SET_GETPOS     (TM_MAX_GLOBAL_OP + 127)
#define  PHIF_FP_CLR_GETPOS     (TM_MAX_GLOBAL_OP + 128)

#define  PHIF_DIS_EMPTY_SITE_START (TM_MAX_GLOBAL_OP + 131)
#define  PHIF_ENA_EMPTY_SITE_START (TM_MAX_GLOBAL_OP + 132)

#define  PH_MAX_OPCODE        (TM_MAX_GLOBAL_OP + 132)

/* Backtrack... */

#define  PH_EOP               TM_EOAP 

/* Cookies */                                        
#define PH_PAUSE_AUTO       (CK_MAX_GLB_CKY + 23) /*AMM*/
#define PH_RESUME_AUTO      (CK_MAX_GLB_CKY + 22) /*AMM*/
#define PH_LOCK_KEYS        (CK_MAX_GLB_CKY + 21) /*AMM*/
#define PH_UNLOCK_KEYS      (CK_MAX_GLB_CKY + 20) /*AMM*/
#define PHIF_REQ_STS_FLAGS  (CK_MAX_GLB_CKY + 19)
#define PHIF_REQ_DIE_COORDS (CK_MAX_GLB_CKY + 18)
#define PHIF_REQ_SITES      (CK_MAX_GLB_CKY + 17)
#define PHIF_SET_GETPOS     (CK_MAX_GLB_CKY + 16)
#define PHIF_CLR_GETPOS     (CK_MAX_GLB_CKY + 15)
#define PHIF_SET_MULTISITE  (CK_MAX_GLB_CKY + 14)
#define PHIF_CLR_MULTISITE  (CK_MAX_GLB_CKY + 13)
#define PHIF_RESET_PROBER   (CK_MAX_GLB_CKY + 12)
#define PH_SET_AUTO         (CK_MAX_GLB_CKY + 11)
#define PH_CLR_AUTO         (CK_MAX_GLB_CKY + 10)
#define PH_SET_EOPGM        (CK_MAX_GLB_CKY + 9)
#define PH_CLR_EOPGM        (CK_MAX_GLB_CKY + 8)
#define OCS_ABORT_ENABLE    (CK_MAX_GLB_CKY + 6)  /* no longer used  */
#define OCS_ABORT_DISABLE   (CK_MAX_GLB_CKY + 5)  /* no longer used  */
#define OCS_STRING_REQ      (CK_MAX_GLB_CKY + 4)
#define OCS_TOK_REQ         (CK_MAX_GLB_CKY + 3)
#define INQ_INPUT_RDY       (CK_MAX_GLB_CKY + 2)
#define PH_RESYNCH          (CK_MAX_GLB_CKY + 1)


/* Response handshake bits. */

#define  SERL_INPUT_RDY  0x0010
#define  PARL_INPUT_RDY  0x0008
#define  GPIB_INPUT_RDY  0x0004
#define  OCS_INPUT_RDY   0x0002
#define  NO_INPUT_RDY    0x0001 

/* PH Control Power status bits. */

#define PH_HEAD_ON       0x0001
#define PH_SM_HEAD_ON    0x0002
#define PH_SA_POWER_OFF  0x0004
#define PH_B_HEAD_EE_ON  0x0008
#define PH_SET_SA_OFF    0x0010
#define PH_B_SYNCHRO     0x0020

/* Flags */ 

#define  OCS_DEF_LOC      -1
#define  OCS_DEF_TONE     -1

#define  PHG_EOI           1
#define  PHG_NO_EOI        0
#define  PHG_D_END         1
#define  PHG_END           2
#define  PHG_EOS           3
#define  PHG_COUNT         4
#define  PHG_IMM_HLT       0
#define  PHG_HLT_TIP       1
#define  PHE_DEF_ADR      -1

#define  PHEE_PART_NUM     1
#define  PHEE_VAR          2
#define  PHEE_SNUM         3
#define  PHEE_REV          4
                            
/* RS232 constants */
            
#define  PHRS_NO_PARITY    0
#define  PHRS_EVEN_PARITY  2
#define  PHRS_ODD_PARITY   1
#define  PHRS_BLK_ERRMODE  0
#define  PHRS_CHAR_ERRMODE 1
#define  PHRS_FULL_DUPLEX  0
#define  PHRS_LOCAL_LOOP   1

/* PHIF Protocol Constant symbols */
#define PHIF_NONE          0
#define PHIF_PARALLEL      1
#define PHIF_SERIAL        2
#define PHIF_IEEE849       3
#define PHIF_GPIB          4
#define PHIF_FAST849       5
#define PHIF_P849_CMDSEQ   6
#define PHIF_MAX_PROTOCOL  6

#endif  /* PH_OPS_H */
