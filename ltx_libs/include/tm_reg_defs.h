/*
 *             Copyright 1985, LTX Corporation, Westwood, MA
 */
/* tmregs.h - Map of TM Registers in standard CBUS Interface
 */
/* WRITE REGISTER ADDRESSES
 */
#define COMMAND_REG         0x00
#define BLAST_INTR          0x02
#define SELECT_VCTR_READ    0x04
#define MASK_CBUS_INTR      0x06
#define RESET_PROC          0x08
#define VCTR_READ_MODE      0x0A
#define ALARM_ENABLE        0x0C
#define ALARM_DISABLE       0x0E
#define CLEAR_ALARMS        0x10
#define LOCAL_GATE          0x12
#define GLOBAL_GATE         0x14
#define SPARE_1             0x16
#define SPARE_2             0x18
#define PROC_MEM_ADDR_HI    0x1A
#define PROC_MEM_ADDR_LO    0x1C
#define PROC_MEM_DATA       0x1E
#define ACTION_PKT_ADDR_HI  0x20
#define ACTION_PKT_ADDR_LO  0x22
#define ACTION_PKT_DATA     0x24
#define SEND_MEM_ADDR_HI    0x26
#define SEND_MEM_ADDR_LO    0x28
#define SEND_MEM_DATA       0x2A
#define RCV_MEM_ADDR_HI     0x2C
#define RCV_MEM_ADDR_LO     0x2E
#define RCV_MEM_DATA        0x30
#define SPARE_1_ADDR_HI     0x32
#define SPARE_1_ADDR_LO     0x34
#define SPARE_1_DATA        0x36
#define SPARE_2_ADDR_HI     0x38
#define SPARE_2_ADDR_LO     0x3A
#define SPARE_2_DATA        0x3C
#define SPARE               0x3E

/* READ REGISTER ADDRESSES
 */
#define STATUS_HS           0x00
