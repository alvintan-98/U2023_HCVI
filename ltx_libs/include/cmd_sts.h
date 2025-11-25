/* cmd_sts.h    - contains status codes and messages for commands which 
 *                contain non-zero status numbers.
 */
/*
 *             Copyright 1986, LTX Corporation, Westwood, MA
 */
/* Assumes:
 *
 *  "include/status.h"
 */
/*
 *  Revision History:
 *  
 *  01-23-92    JHP     Added SEND_RUNNING_TP_B and CMD_RUNNING_TP_B which are 
 *                      used to force commands to be sent to running programs. 
 *                      These bits should only be used when the TC is waiting 
 *                      for the command.  They force the TCIF to pass the command
 *                      through, but do nothing to get a TC that is not listening
 *                      to accept a command
 *  12-19-89    FLB     Moved the definitions for QUEUE_WHILE_RUNNING, FORCE_COMMAND
 *                          and LONG_TIMEOUT from file status.h since they more logically
 *                          belong here where the definitiond for their use exist.  
 *                          This is so that users can be forced to use them
 *                          so as to allow the result of their use to be dumped
 *                          properly when debugging the system.  Also added an "_B"
 *                          to them so that all users of these raw bits can be found.
 */
/* Three bits can be turned on in any status sent with a command.
 * The CMD_STS's are made available below so that these can be decoded easily
 * and/or dumped automatically by the system.
 */
#define QUEUE_WHILE_RUNNING_B   0x0001
#define FORCE_COMMAND_B         0x0002
#define LONG_TIMEOUT_B          0x0004
#define SEND_RUNNING_TP_B       0x0008  /* force the TCIF to pass the command 
                                           through to a running program.  The 
                                           TC must be expecting the command */

    /* single bit command statuses */

#define CMD_FORCE_CMD           (CMD_STS + FORCE_COMMAND_B)  
#define CMD_FORCE_CMD_M         "forcing command"
#define CMD_QUEUE_CMD           (CMD_STS + QUEUE_WHILE_RUNNING_B)  
#define CMD_QUEUE_CMD_M         "queueing command"
#define CMD_LONG_TIMEOUT        (CMD_STS + LONG_TIMEOUT_B)
#define CMD_LONG_TIMEOUT_M      "long timeout"
#define CMD_SEND_RUNNING_TP     (CMD_STS + SEND_RUNNING_TP_B) 
#define CMD_SEND_RUNNING_TP_M   "send command to running tc"

    /* double bit command statuses */

#define CMD_FORCE_N_Q_CMD       (CMD_FORCE_CMD | QUEUE_WHILE_RUNNING_B)
#define CMD_FORCE_N_Q_CMD_M     "forcing and queueing command"
#define CMD_QUEUE_W_LT          (CMD_QUEUE_CMD | LONG_TIMEOUT_B)
#define CMD_QUEUE_W_LT_M        "queueing command with long timeout"
#define CMD_FORCE_W_LT          (CMD_FORCE_CMD | LONG_TIMEOUT_B)
#define CMD_FORCE_W_LT_M        "forcing command with long timeout"

    /* all three bits together */

#define CMD_FORCE_N_Q_W_LT      (CMD_FORCE_N_Q_CMD | LONG_TIMEOUT_B)
#define CMD_FORCE_N_Q_W_LT_M    "forcing and queueing command with long timeout"

