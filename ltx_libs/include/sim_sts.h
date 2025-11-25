/* sim_sts.h  - header defining the status codes for the simulator
 *
 * Revision History
 *
 *      02/19/93    pk  SPR #6131 - eliminate confusion about alarms in the
 *                          simulator by telling the user they are not 
 *                          supported that when/if he/she adds
 *                          them to the status page
 *      04-28-89    JFS Original Coding
 *
 *                    
 *  Assumes:
 *          include "include/status.h"
 */

/* ignore */

#define SIM_STS_OK  0

/* end_ignore */

#define SIM_BAD_COMMAND             (SIM_STS + 0x0001)
#define SIM_BAD_COMMAND_M           "Illegal command received (sim_tm)"
#define SIM_BAD_OPCODE              (SIM_STS + 0x0002)
#define SIM_BAD_OPCODE_M            "Illegal opcode in action packet(sim_tm)"
#define SIM_ACCESS_VIOL             (SIM_STS + 0x0003)
#define SIM_ACCESS_VIOL_M           "Memory access out of bounds (sim_tm)"
#define SIM_DRVR_NAME_TOO_LONG      (SIM_STS + 0x0004)
#define SIM_DRVR_NAME_TOO_LONG_M    "Driver pathname too long (tc simulator)"
#define SIM_BAD_DRVR_NAME           (SIM_STS + 0x0005)
#define SIM_BAD_DRVR_NAME_M         "Driver code not found (tc simulator)"
#define SIM_NO_ALARMS_YET           (SIM_STS + 0x0006)
#define SIM_NO_ALARMS_YET_M         "Alarms are not supported in simulator (ltx/sim)"

