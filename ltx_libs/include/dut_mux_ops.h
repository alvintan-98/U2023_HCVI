/*
 *  include/dut_mux_ops.h  --  Pacemaker to dut mux driver opcodes.
 *
 *      assumes:
 *              "include/global_opcodes.h"
 *              "include/pm_opcodes.h"
 */
/*
 *  Revision History:
 *  
 *  09-17-90    FLB     Changed values of opcodes so that they are now part of the PM
 *                          opcode set.
 *                      Added definition for FIRST_DUT_MUX_OP so that the dispatcher
 *                          can properly check opcode boundaries.
 */

/*define  PM_CLK_TO_DUT              PM_CLK_TO_DUT    */
#define  DIS_PM_CLK                 PM_DIS_CLK_TO_DUT
#define  DUT_TO_PM_CLK              PM_DUT_TO_CLK    
#define  DIS_DUT                    PM_DIS_DUT_TO_CLK

#define  FIRST_DUT_MUX_OP           PM_CLK_TO_DUT
#define  MAX_DUT_MUX_OP             PM_DIS_DUT_TO_CLK


