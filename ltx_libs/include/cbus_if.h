#ifndef CBUS_IF_H
#define CBUS_IF_H
/*
 *  cbus_if.h - contains defininitions of cbus if commands and
 *              handshake bits.
 *
 *	Copyright LTX Corporation, 1985
 *
 *	Revision History:
 *		97-11-18	pk	add support for vxWorks/PPC
 */


#ifdef VXWORKS

#define CBUS_SEM_OK		OK

#define CBUS_SEM_ERROR		ERROR
#define CBUS_SEM_NOT_YET	S_objLib_OBJ_UNAVAILABLE
#define CBUS_SEM_NO_ISR		S_intLib_NOT_ISR_CALLABLE
#define CBUS_SEM_BAD_ID		S_ojbLib_OBJ_ID_ERROR

#endif	/* VXWORKS */

/* Status Flags - Indicators of TM status
 */
#define STATUS_MASK     0xFF00
#define XTRA_ST2_BIT    0x8000 
#define MEAS_ACTIVE     0x4000 
#define TM_BAD_BIT      0x2000
#define BIN_RSLT_BIT    0x1000
#define NXT_LVL_BIT     0x0800
#define MSK_INT_BIT     0x0400
#define NMI_BIT         0x0200
#define ALARM_BIT       0x0100

#define TM_OK_MASK      0x0000
#define BAD_OP_MASK     0x0300   /* ALARM_BIT + NMI_BIT */
#define ON_FIRE         0x0300   /* ALARM_BIT + NMI_BIT */

/* Handshake Flags - Signals of availability of TM resources
 */
#define HNDSHK_MASK     0x00FF
#define COOK_RDY_BIT    0x0080
#define AP_RDY_BIT      0x0040
#define RCV_RDY_BIT     0x0020
#define SEND_RDY_BIT    0x0010
#define TM_MEM_RDY_BIT  0x0008
#define XTRA_HS1_BIT    0x0004
#define XTRA_HS2_BIT    0x0002
#define TM_RDY_BIT      0x0001

#define IDLE_MASK       0x00F9
#define TM_BUSY         0x0000

/*       MODE BITS            
 */
#define MODE_MASK       0xC000
#define CODE_MASK       0x3FFF
#define NORMAL_MODE     0x0000
#define CMD_MODE        0x4000
#define COOKIE_MODE     0x8000
#define GLOBAL_MODE     0xC000

/* TC Action Flags
 */
#define NORMAL_MASK     0x0079
#define AP_SENT         AP_RDY_BIT
#define SAP_SENT        XTRA_HS1_BIT
#define RCV_EMPTIED     RCV_RDY_BIT
#define SEND_FILLED     SEND_RDY_BIT
#define TM_MEM_USED     TM_MEM_RDY_BIT
#define RESERV_HS_2     XTRA_HS2_BIT
#define RESERV_HS_1     SAP_SENT
#define CODE_LOADED     TM_RDY_BIT
#define PH_DATA_RDY     XTRA_HS2_BIT 
#define FAST_MEASURE    0X0080
#define CLR_FAST        0X0100


/* System bit combinations
 */
#define RESYNCH_MASK    (NORMAL_MODE | TM_MEM_USED )
#define MEMORY_BITS     (AP_RDY_BIT | RCV_RDY_BIT | SEND_RDY_BIT | TM_MEM_RDY_BIT)

/* TC Commands to TM_ROM
 */
#define COMMAND_MASK    0x007F
#define LOAD_CODE       0x0040
#define IS_DRVR_LOADED  0x0020
#define RUN_DIAG        0x0010
#define INTRUPT         0x0008
#define GO_TO_DEFAULT   0x0004
#define HALT            0x0002
#define SOFT_RESET      0x0001


#endif /* CBUS_IF_H */
