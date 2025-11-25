#ifndef TM_TIMER_H
#define TM_TIMER_H
/* 
 *  This header file is the property of LTX Corporation.
 *
 *          Copyright 1987, LTX Corporation
 *
 *
 *  TM_TIMER.H -- address and constant definitons for the MC68230 PI/T
 *  
 *  Revision:
 *  97-11-17	pk	include vxFudge.h if we haven't included tm_arch.h (until all
 *				TM code includes tm_arch.h, we need this
 *	97-10-23	pk	convert to work with PPC603
 *
 *		06/17/87    DAW     modify header
 *              09/28/87    DAW     change macro functions into tm_util format
 *              10/07/88    pbr     removed 'PM_EVENT_ENB' since it is declared in
 *                                            'tm_timer_macros.h'.
 */

#ifndef TM_ARCH_H
#include "include/vxFudge.h"
#endif

/*-----  PORT C DATA REGISTER  -----*/

#define  PM_EVENT_CLR   0x00
#define  PM_ADR_EVT     0x00
#define  PM_ADR_TM      0x02

#define PM_TM_ENB   0x1     /* pc0 bit set to one */
#define PM_TRIG_ON  0x2     /* pc1 bit set to one */

                                  
/*-----  PORT A CONTROL REGISTER  -----*/

#define CINTB_ENB   0x04
#define CINTA_ENB   0x02


/*-----  PORT B CONTROL REGISTER  -----*/

#define TMRIN_ENB   0x04
#define EVENT_ENB   0x02

                 
#ifdef OBSOLETE
                                                                    
/*-----  FUNCTION DEFINITIONS  -----*/
                                          
#define TMR_TO_PORT_A(data) *(BYTE *)(TMR_PADR) = (BYTE)(data)
                                                        
#define PM_BANK_SEL         *(BYTE *)(TMR_PADR)
#define PM_EVENT_LATCH      *(BYTE *)(TMR_PBDR)
#define PM_EVENT_CTRL       *(BYTE *)(TMR_PCDR)
#define RD_LATCHED_EVENT    *(BYTE *)(TMR_PBDR)

#define TMR_ENB_EVENT()       {(*(BYTE *)(TMR_PCDR) |= EVENT_ENB); EIEIO_SYNC;}
#define TMR_DIS_EVENT()       {(*(BYTE *)(TMR_PCDR) &= (~EVENT_ENB)); EIEIO_SYNC;}

#define ENB_TC_EVENTS()       {(PM_EVENT_CTRL = PM_EVENT_ENB | PM_ADR_EVT); EIEIO_SYNC;}
#define DIS_TC_EVENTS()       {(PM_EVENT_CTRL = PM_EVENT_CLR | PM_ADR_TM); EIEIO_SYNC;}

#define ENB_TM_EVENTS()       {(PM_EVENT_CTRL = PM_EVENT_ENB | PM_ADR_TM); EIEIO_SYNC;}
#define DIS_TM_EVENTS()       {(PM_EVENT_CTRL = PM_EVENT_CLR | PM_ADR_TM); EIEIO_SYNC;}

#define ENB_TM_EVENT_RAM()    {(PM_EVENT_CTRL = PM_EVENT_CLR | PM_ADR_TM); EIEIO_SYNC;}

#define ENB_EVENT_LATCH()     {(*(BYTE *)TMR_PGCR = 0x3F); EIEIO_SYNC;}
#define DIS_EVENT_LATCH()     {(*(BYTE *)TMR_PGCR = 0x00); EIEIO_SYNC;}

#define ENB_EVENT_INTRP()     {(*(BYTE *)(TMR_PBCR)  = 0x03); EIEIO_SYNC;}
#define DIS_EVENT_INTRP()     {(*(BYTE *)(TMR_PBCR)  = 0x00); EIEIO_SYNC;}


/*-----  Timer State Defintions  -----*/

#define EVENT_LATCHED       {((*(BYTE *)(TMR_PSR)) & 0x04); EIEIO_SYNC;}

#endif	/* OBSOLETE */

/*-----  NON STRUCTURE BASED ADDRESS DEFINITION  -----*/        

#define  TIMER_BASE     (CBUS_BASE | 0xEC0000)
#define  TMR_PGCR       (CBUS_BASE | 0xEC0001)
#define  TMR_PSRR       (CBUS_BASE | 0xEC0003)
#define  TMR_PADDR      (CBUS_BASE | 0xEC0005)
#define  TMR_PBDDR      (CBUS_BASE | 0xEC0007)
#define  TMR_PCDDR      (CBUS_BASE | 0xEC0009)
#define  TMR_PIVR       (CBUS_BASE | 0xEC000B)
#define  TMR_PACR       (CBUS_BASE | 0xEC000D)
#define  TMR_PBCR       (CBUS_BASE | 0xEC000F)
#define  TMR_PADR       (CBUS_BASE | 0xEC0011)
#define  TMR_PBDR       (CBUS_BASE | 0xEC0013)
#define  TMR_PAAR       (CBUS_BASE | 0xEC0015)
#define  TMR_PBAR       (CBUS_BASE | 0xEC0017)
#define  TMR_PCDR       (CBUS_BASE | 0xEC0019)
#define  TMR_PSR        (CBUS_BASE | 0xEC001B)
#define  TMR_NULL0      (CBUS_BASE | 0xEC001D)
#define  TMR_NULL1      (CBUS_BASE | 0xEC001F)
#define  TMR_TCR        (CBUS_BASE | 0xEC0021)
#define  TMR_TIVR       (CBUS_BASE | 0xEC0023)
#define  TMR_NULL2      (CBUS_BASE | 0xEC0025)
#define  TMR_CPRH       (CBUS_BASE | 0xEC0027)
#define  TMR_CPRM       (CBUS_BASE | 0xEC0029)
#define  TMR_CPRL       (CBUS_BASE | 0xEC002B)
#define  TMR_NULL3      (CBUS_BASE | 0xEC002D)
#define  TMR_CNTRH      (CBUS_BASE | 0xEC002F)
#define  TMR_CNTRM      (CBUS_BASE | 0xEC0031)
#define  TMR_CNTRL      (CBUS_BASE | 0xEC0033)
#define  TMR_TSR        (CBUS_BASE | 0xEC0035)

#endif	/* TM_TIMER_H */
