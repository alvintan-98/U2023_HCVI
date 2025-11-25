/* dbus.h  -  definitions for dbus communication between dsp80 and tc
 */
/*
 *
 *  This source file is the property of LTX Corporation.
 *
 *           Copyright 1984, LTX Corporation
 */
/*
 *  Revision History:
 *  
 *  02-26-91    FLB     Added register commands MSG_ACCEPTED and MSG_REJECTED so
 *                          that the ethernet protocol would be able to handle
 *                          the fact that the TC needs to send a command without
 *                          accepting one that has already been transfered.
 *                      Added the controls for the above commands MSG_ACC_REJ_MSK
 *                          and MSG_ACC_REJ_VAL.
 *  02-25-91    FLB     Added interrupt command CMD_IN_QUEUE so that the TC can be
 *                          told to wait for the TCIF even when conditional get
 *                          is called.
 */
/* assumes include files: 
 *
#include <util/ltx_trans_path.h>
 * #include "include/ltx_std.h"
 */ 

/* Status Bits */

#define STATUS_MASK     0xFF00

/* Handshake Bits */

#define HS_MASK         0x00FF
#define READ_BUF_RDY    0x0004
#define WRITE_BUF_RDY   0x0002
#define TC_CMD_RDY      0x0001  

/* RAM constants */
                    
#define SIZE_RAM        0xa5f0
#define SIZE_16K        (0x3fff + 1)
#define SIZE_64K        (0xffff + 1)
#define RAM_16K         1
#define RAM_64K         2

/******************************************************/
/* TC Command Register Commands */

#define TAKE_BUFFER     1
#define SEND_BUFFER     2
#define BUFFER_EMPTY    3
#define I_WAS_RESET     4 
#define I_CRASHED       5
#define ILL_RESET_CMD   6
#define MESSAGE_REJECTED 7

/* see comment below before changing values for MSG_ACCEPTED and/or MSG_REJECTED */
#define MSG_ACCEPTED    0x28
#define MSG_REJECTED    0x29

/* The values used for ACCEPTED and REJECTED must contain a unique bit pattern
 * so that the enet_poll routine can look for either one and the caller can then
 * test which one was received.  The simplest method is to make one equal an even
 * numbered pattern (MSG_ACCEPTED) and the other equal that plus 1.  The mask and
 * value below will function correctly as long as these assumptions are adhered to
 * whenever MAS_ACCEPTED and MSG_REJECTED are changed.
 */
#define MSG_ACC_REJ_MSK 0xfffe
#define MSG_ACC_REJ_VAL (MSG_ACCEPTED & MSG_REJECTED)
/******************************************************/

/*  "dbus" commands specific to the ethernet implementation.
 */
#define INT_ACKNOWLEDGE 0xFF00
#define TC_RESET        0xFF01
#define TC_POWERUP      0xFF02

/* DSP80 Command Register Commands */   

#define DSP_CMD_MASK    0x00ff

#define I_HAVE_BUFFER   1    

/* Interrupt Register Commands */
                              
#define INT_REG_MASK    0x00ff

#define INT_CLEARED     0
#define RESET_BUTTON    0
#define DO_NOTHING      1
#define REBOOT          2
#define RUN_CHECKER     3
#define ABORT           4  
#define HALT            5
#define STOP            6
#define TRAP_TO_LTXMON  7
#define RST_TO_LTXMON   8
#define TC_RST_TO_TCROM 9              
#define CMD_IN_QUEUE   10

/* DSP80 Register Commands for checker */

#define READ_RAM            51
#define TEST_RAM            52 
#define TEST_EEPROM         53 
#define WRITE_CMD           54
#define TEST_TIMER          55 
#define TEST_LVL7_IRQ       56
#define TEST_HS_IRQ         57 
#define TEST_DSP_IRQ        58
#define CHECKER_CPLT        59

/* TC Command Register commands for checker */
                                                 
#define TC_ALIVE            100
#define DSP80_PWR_DOWN      101

#define TIMEOUT_TCR         102     /* timeout TC Command Register      */
#define TIMEOUT_DCR         103     /* timeout DSP80 Command Register   */
#define TIMEOUT_RBR         104     /* timeout READ_BUF_RDY of HS Reg   */
#define TIMEOUT_WBR         105     /* timeout WRITE_BUF_RDY of HS Reg  */
#define TIMEOUT_LVL7_IRQ    106     /* timeout from level 7 interrupt   */ 
#define TIMEOUT_HS_IRQ      107     /* timeout from handshake interrupt */ 
#define TIMEOUT_DSP_IRQ     108     /* timeout from dsp cmd interrupt   */

#define NOT_READ_RAM        110
#define NOT_TEST_RAM        111
#define RAM_OK              112
#define RAM_ERROR           113 

#define NOT_TEST_EEPROM     120
#define EEPROM_OK           121
#define EEPROM_ERROR        122

#define NOT_WRITE_CMD       130

#define NOT_TEST_TIMER      140
#define TIMER_OK            141
#define TIMER_ERROR         142

#define NOT_TEST_LVL7_IRQ   150 
#define LVL7_IRQ_OK         151 

#define NOT_TEST_HS_IRQ     160
#define HS_IRQ_OK           161  

#define NOT_TEST_DSP_IRQ    170
#define DSP_IRQ_OK          171

#define NOT_CHECKER_CPLT    180




