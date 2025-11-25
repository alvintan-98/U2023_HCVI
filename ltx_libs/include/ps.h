/*
**      This source file is the property of LTX Corporation.
**              Copyright 1987-1994, LTX Corporation, Westwood, MA.
**
**  include/ps.h   --  power source control header.
**
** Revision History
**
**  10-10-94    bkd     Added ALIGN_BYTE and ALIGN_WORD macros to structures to 
**                          enable correct struct alignment on SUNs.
**  11-19-91    jfs     ANSI Conversion.
*/

#ifndef PS_H
#define PS_H

#include "include/ltx_std.h"

#define  EEPROM_EN         0x00000A   /* eeprom bus offset */
#define  EEPROM_DATA       0x00000C   /* eeprom data bus offset */

#define  EE_EN_MASK        0xff00
#define  EE_CLK_MASK       0x00ff
#define  EE_CLK_BP         0x0080     /* clk for backplane eeprom (7) */
#define  EE_EN_BP          0x8000     /* en for backplane eeprom (7) */

#define  CHECK_MASK        0x5a5a

/* A/D Convertor constants. */      
/* Input Line: bits 15:13 */
#define   IN0          0x0000      /* 000xxxxx xxxxxxxx */
#define   IN1          0x2000      /* 001xxxxx xxxxxxxx */
#define   IN2          0x4000      /* 010xxxxx xxxxxxxx */
#define   IN3          0x6000      /* 011xxxxx xxxxxxxx */
#define   IN4          0x8000      /* 100xxxxx xxxxxxxx */
#define   IN5          0xA000      /* 101xxxxx xxxxxxxx */
#define   IN6          0xC000      /* 110xxxxx xxxxxxxx */
#define   IN7          0xE000      /* 111xxxxx xxxxxxxx */

/* Range: bits 12:10 */
#define   RANGE        0x1C00      /* xxx111xx xxxxxxxx */
#define   R128V        0x0000      /* xxx000xx xxxxxxxx */
#define   R64V         0x0400      /* xxx001xx xxxxxxxx */
#define   R32V         0x0800      /* xxx010xx xxxxxxxx */
#define   R16V         0x0C00      /* xxx011xx xxxxxxxx */
#define   R8V          0x1000      /* xxx100xx xxxxxxxx */
#define   R4V          0x1400      /* xxx101xx xxxxxxxx */

/* Polarity: bits 9:8 */
#define   POLARITY     0x0300      /* xxxxxx11 xxxxxxxx */
#define   POS          0x0000      /* xxxxxx00 xxxxxxxx */
#define   NEG          0x0100      /* xxxxxx01 xxxxxxxx */

/* Group Select: bits 7:0 */
#define   SEL0         0x00FE      /* xxxxxxxx 11111110 */ 
#define   SEL1         0x00FD      /* xxxxxxxx 11111101 */
#define   SEL2         0x00FB      /* xxxxxxxx 11111011 */
#define   SEL3         0x00F7      /* xxxxxxxx 11110111 */
#define   SEL4         0x00EF      /* xxxxxxxx 11101111 */
#define   SEL5         0x00DF      /* xxxxxxxx 11011111 */
#define   SEL6         0x00BF      /* xxxxxxxx 10111111 */
#define   SEL7         0x007F      /* xxxxxxxx 01111111 */

/* Special Selections */
#define   TEMP         0x18FF
#define   CALIB        0x1CFF
#define   ADC_INPUT    0x02FF
#define   ADC_GND      0x03FF

#define   CAL1_A       (SEL7+IN4+POS+R4V)
#define   CAL1_B       (SEL7+IN4+POS+R8V)
#define   CAL2_A       (SEL7+IN5+POS+R16V)
#define   CAL2_B       (SEL7+IN5+POS+R32V)
#define   CAL3_A       (SEL7+IN6+POS+R64V)
#define   CAL3_B       (SEL7+IN6+POS+R128V)


/* Data for each crate in the system.
 */         


typedef struct
    {                   
    COUNT    type ALIGN_WORD;             /* crate type */
    LWORD    cc_addr ALIGN_WORD;          /* crate controller base address */
    WORD     srq ALIGN_WORD;              /* unacknowledged service request */
    WORD     power ALIGN_WORD;            /* crate power on/off */
    }  CR_DATA ;


                                    
#endif /* PS_H */

