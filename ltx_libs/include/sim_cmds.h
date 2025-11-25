/*  sim_cmds.h  - header file which defines codes used by the EBUS
**                simulation code.
**
**          Copyright 1986, LTX Corporation, Westwood, MA
**
** Revision History: 
**  05/09/94    bkd     Added SIM_TM_ACCEPT, SIM_TM_REJECT commands as part of 
**                          mailbox to socket conversion.
**  04/25/89    JFS     Original coding
*/
                                            
/*
**  SIMULATOR COMMANDS
*/
#define SIM_SET_TMID    0xC001
#define SIM_SET_STS     0xC002
#define SIM_SET_HS      0xC003
#define SIM_CMD         0xC004
#define SIM_CKY         0xC005
#define SIM_CLR_FAULT   0xC006
#define SIM_SEND_AP     0xC007
#define SIM_READ_DATA   0xC008
#define SIM_DATA        0xC009       
#define SIM_RD_FAULT    0xC00A
#define SIM_TM_ACCEPT   0xC00B      /* TC has accepted connection with this TM */
#define SIM_TM_REJECT   0xC00C      /* TC has rejected connection with this TM */
