/*  revision  history : most recent first 
 *
 *  16-aug-89   NDG    : Added POP_ARRAY_CLR_HEADER
 *  16-Jan-03   Ken    ; Added size in words on stack table.
 */

#define LWSIZE(size) (((size)+(sizeof(LWORD)-1))/sizeof(LWORD))
#define RND_TO_LWORD(size) (((size)+(sizeof(LWORD)-1)) & ~(sizeof(LWORD)-1))

/* Ways to address variables: local, global, tmethod_data, local indirect, */
/* and tmethod_data indirect.  First 3 values must never change since they */
/* are used as indexes into instruction tables in "gen_instr.c".           */

#define G_LCL      0
#define G_GBL      1
#define G_TMD      2
#define G_LCL_IND  3
#define G_TMD_IND  4

/* operand size ON STACK in WORDS                 */
/* This differs because of LWORD stack alignment. */
 
#define G_STK_ADDR_WSIZE    2
#define G_STK_SHORT_WSIZE   2
#define G_STK_WORD_WSIZE    2
#define G_STK_INTG_WSIZE    2
#define G_STK_USGN_WSIZE    2
#define G_STK_OBJ_WSIZE     2
#define G_STK_FLT_WSIZE     2
#define G_STK_DBL_WSIZE     4
#define G_STK_BOOL_WSIZE    2
#define G_STK_STR_WSIZE     128

/* operand size definitions in WORDS */
 
#define G_SHORT_WSIZE   1
#define G_WORD_WSIZE    1
#define G_INTG_WSIZE    2
#define G_USGN_WSIZE    2
#define G_OBJ_WSIZE     2
#define G_FLT_WSIZE     2
#define G_DBL_WSIZE     4
#define G_BOOL_WSIZE    1
#define G_STR_WSIZE     128

/* operand size definitions in BYTES */

#define G_SHORT_BSIZE   2
#define G_WORD_BSIZE    2
#define G_INTG_BSIZE    4
#define G_USGN_BSIZE    4
#define G_OBJ_BSIZE     4
#define G_FLT_BSIZE     4
#define G_DBL_BSIZE     8
#define G_BOOL_BSIZE    2
#define G_STR_BSIZE     256

/* For Action Packets */
#define SHORT_AP_SIZE   8
                             
/* BIFS that does not really exist */
#define  POP_ARRAY_CLR_HEADER  -1

