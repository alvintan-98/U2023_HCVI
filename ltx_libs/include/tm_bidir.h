/*******************************************************************************
 *  TM_BIDIR.H  -   Header file for LTX2 and EDITOR (Status Page) used for
 *                      test statements dispatching action packets to more than
 *                      one device.
 *
 *      Copyright 1990, 1997, LTX Corporation, Westwood, MA
 *******************************************************************************
 */

/*******************************************************************************
 *  REVISION HISTORY:   (Most Recent First)
 *     
 *  97-07-31    rice    Added RF3G support.
 *  10-23-91    DRE     Added LASER_NORMAL_OUTPUT and LASER_REMOTE_OUTPUT
 *  06/03/91    pk      Add PVI_FLAG_SYS, PVI_SEQ_CLK_SYS
 *  09-18-90    FLB     Changed DUT_CONN_SYS from 0 to 1 so that it would not
 *                          match that used for PM Clock Lines.
 *  06-06-90    FLB     Changed entries for DP_MC_?? to match driver changes.
 *  05-01-90    ALEX    Created original with DUT_?*, DP_MC_?* and DP_TL_?*
 *******************************************************************************
 */


#define NO_SET              0

/*  STATEMENTS:
 *  "connect dut to pm clock <iexpr>"
 *  "disconnect dut from pm clock"
 */
#define DUT_CONN_SYS        1
#define DUT_CONN_SRC        0

/*  STATEMENTS:
 *  "connect dp master clock <OPTIONS> to pm line <wexpr>"
 *  "disconnect dp master clock <OPTIONS> from pm line <wexpr>"
 *
 *  Where:  OPTIONS = "internal reference" or "doubled reference" or
 *                    "source1" or "source2".
 *
 *  WARNING:    NONE OF THESE CONSTANTS SHOULD HAVE VALUE ZERO (0).
 */
#define DP_MC_SYS           1

#define DP_MC_REF           1
#define DP_MC_SRC1          2
#define DP_MC_SRC2          3
/*  STATEMENTS:
 *  "connect dp timeline [invert] <OPTIONS> to pmclock line <wexpr>"
 *  "disconnect dp timeline [invert] <OPTIONS> from pmclock line <wexpr>"
 *
 *  Where:  OPTIONS = "a" or "b" or "c".
 *
 *  WARNING:    NONE OF THESE CONSTANTS SHOULD HAVE VALUE ZERO (0).
 */
#define DP_TL_SYS           2

#define DP_TL_A             1
#define DP_TL_B             2
#define DP_TL_C             3   

/*  STATEMENTS:
 *  "connect pvi seq_clk to drive pm clock <set_word_expr>"
 *  "connect pvi flag to drive pm clock <set_word_expr>"
 *
 *  WARNING:    NONE OF THESE CONSTANTS SHOULD HAVE VALUE ZERO (0).
*/
#define PVI_SEQ_CLK_SYS     1
#define PVI_FLAG_SYS        2

/*  STATEMENTS:
 *  "enable laser [remote] output on pm line[s] [1..4]"
 *  "disable laser [remote] output on pm line[s] [1..4]"
 *
 *  WARNING:    NONE OF THESE CONSTANTS SHOULD HAVE VALUE ZERO (0).
*/
#define LASER_NORMAL_OUTPUT 1
#define LASER_REMOTE_OUTPUT 2

/*  STATEMENTS:
 *    connect rf3g |reference | to drive pm line[s] <word-set-expr>
 *                 |clock     |
 *                 |flag1     |
 *                 |flag2     |
 *
 *  WARNING:    NONE OF THESE CONSTANTS SHOULD HAVE VALUE ZERO (0).
*/
#define RF3G_REFERENCE_SYS  1
#define RF3G_CLOCK_SYS      2
#define RF3G_FLAG1_SYS      3
#define RF3G_FLAG2_SYS      4

