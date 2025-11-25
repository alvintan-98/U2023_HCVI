/* tm_timer_macros.h    - the include file containing the stucture 
 *                        definitions for setting/controlling the 
 *                        MC68230 timer.  
 *
 *             Copyright 1984-1994, LTX Corporation, Westwood, MA
 *
 * Revision:
 *
 *  10-05-94    bkd     Added ALIGN_BYTE and ALIGN_WORD macros to enable correct
 *                          struct alignment on SUNs.
 *  11-11-91    tga     Added (WORD) typecast in SET_CPR & SET_CNTR  
 *                          macros to prevent C++ warning messages.
 *  08-24-89    yur     Added macros STORE_EVENTS,RESTORE_EVENTS
 *  02-24-89    DST     Cleaned up macro defs for SYMREF  
 *  12-06-88    pbr     Included macro definition of Timer Base
 *  09-29-88    BLK     fixed bug in TIMER_RUNNING.
 *  12-03-87    JEZ     created.
 *
 *  Assumes:    tm_util.h included.
 *              vectors.h included.  
 *              timer.h not included.  
 *
 */

#ifndef TM_TIMER_MACROS_H
#define TM_TIMER_MACROS_H

#include "include/ltx_std.h"

#ifndef TM_TIMER_H
#include "include/tm_timer.h"
#endif

/*----------------------------------------------------------------*/
/*------------ TIMER CHIP  BASED ADDRESS DEFINITION --------------*/
/*----------------------------------------------------------------*/

#ifdef OBSOLETE
#define  TIMER_BASE     0xEC0000
#endif	/* OBSOLETE */

/*----------------------------------------------------------------*/
/*----------------- TIMER CHIP REGISTER STRUCTURE ----------------*/
/*----------------------------------------------------------------*/



typedef struct
    {
    WORD  port_genl_cntl_reg ALIGN_WORD;        /* 00 */
    WORD  port_serv_req_reg ALIGN_WORD;         /* 02 */
    WORD  A_data_dir_reg ALIGN_WORD;            /* 04 */
    WORD  B_data_dir_reg ALIGN_WORD;            /* 06 */
    WORD  C_data_dir_reg ALIGN_WORD;            /* 08 */
    WORD  port_int_vector_reg ALIGN_WORD;       /* 0A */
    WORD  A_cntl_reg ALIGN_WORD;                /* 0C */
    WORD  B_cntl_reg ALIGN_WORD;                /* 0E */
    WORD  A_data_reg ALIGN_WORD;                /* 10 */
    WORD  B_data_reg ALIGN_WORD;                /* 12 */
    WORD  A_alt_reg ALIGN_WORD;                 /* 14 */
    WORD  B_alt_reg ALIGN_WORD;                 /* 16 */
    WORD  C_data_reg ALIGN_WORD;                /* 18 */
    WORD  port_status_reg ALIGN_WORD;           /* 1A */
    LWORD junk ALIGN_WORD;                      /* 1C */
    WORD  timer_cntl_reg ALIGN_WORD;            /* 20 */
    WORD  timer_ivct_reg ALIGN_WORD;            /* 22 */
    WORD  junk1 ALIGN_WORD;                     /* 24 */
    WORD  ctr_high_preld_reg ALIGN_WORD;        /* 26 */
    WORD  ctr_mid_preld_reg ALIGN_WORD;         /* 28 */
    WORD  ctr_low_preld_reg ALIGN_WORD;         /* 2A */
    WORD  junk2 ALIGN_WORD;                     /* 2C */
    WORD  high_cnt_reg ALIGN_WORD;              /* 2E */
    WORD  middle_cnt_reg ALIGN_WORD;            /* 30 */
    WORD  low_cnt_reg ALIGN_WORD;               /* 32 */

    WORD  timer_status_reg ALIGN_WORD;          /* 34 */
    } TIMER_REG_SET;


 
 
/*----------------------------------------------------------------*/
/*--------------- Timer Modes of Operation -----------------------*/
/*----------------------------------------------------------------*/

#define TMR_INTERVAL_MODE   0x01
#define TMR_INTERRUPT_MODE  0x02
#define TMR_WATCHDOG_MODE   0x03

      
/*----------------------------------------------------------------*/
/*---------------------- BIT FIELD CONSTANTS ---------------------*/
/*----------------------------------------------------------------*/

/* 
 * General
 */
                      
#define LO              0x00
#define HI              0x01

#define DISABLE         0x00
#define ENABLE          0x01

/*
 *  Port General Control Register
 */

#define MODE_0          0x00      /*  8 bit unidirectional */
#define MODE_1          0x01      /* 16 bit unidirectional */
#define MODE_2          0x02      /*  8 bit bidirectional  */
#define MODE_3          0x03      /* 16 bit bidirectional  */
 
/*
 *  Port Service Request Register
 */

#define NO_DMA          0x00

#define PRI_1234        0x00
#define PRI_2134        0x01
#define PRI_1243        0x02
#define PRI_2143        0x03
#define PRI_3412        0x04
#define PRI_3421        0x05
#define PRI_4312        0x06
#define PRI_4321        0x07

#define PIACK_PIRQ_VEC  0x03

/*
 * Port Control Registers
 */

#define SUBMODE_00      0x00    /* double buffered input */
#define SUBMODE_1X      0x03    /* single buffered output */     

#define INPUT_PIN       0x00

/*
 * Port Interrupt Vector Register
 */

#define PORT_INT_VEC    0x40

/*
 * Port A Data Register
 */

#define PAGE_0          0x00

/*
 * Port C Data Register
 */

#define PM_TO_PM_RAM    0x00
#define TM_TO_PM_RAM    0x01
#define PM_EVENT_CLR    0x00
#define PM_ADR_EVT      0x00
#define PM_ADR_TM       0x02
 
/*
 * Timer Interrupt Vector Register
 */

#define TIMER_INT_VEC   0x44
 
/*
 * Timer Control Register
 */

#define PC2_CLK_PRESCALE    0x00    /* no TIN, CLK, w/ prescaler  */ 
#define TIN_CLK_PRESCALE    0x01    /* TIN, CLK, w/ prescaler     */ 
#define TIN_PRESCALE        0x02    /* TIN, no CLK, w/ prescaler  */ 
#define TIN_NO_PRESCALE     0x03    /* TIN, no CLK, w/o prescaler */ 

#define PRESET_CNT          0x00
#define ROLLOVER            0x01

#define TOUT_TIACK_NO_INT   0x04
#define TOUT_TIACK_INT      0x05

#define INTERVAL_MODE_TIN   0x96
#define INTERVAL_MODE_CLK   0x90
#define INTERRUPT_MODE_TIN  0x86
#define INTERRUPT_MODE_CLK  0x80
#define WATCHDOG_MODE_TIN   0x96
#define WATCHDOG_MODE_CLK   0x90
#define WATCHDOG_MODE_HW    0x92

/*
 * Timer Preload and Counter
 */

#define PRELOAD_COUNT   0xFFFFFF
#define START_COUNT     0xFFFFFF
#define MAX_TMR_COUNT   0xFFFFFF

/*----------------------------------------------------------------*/
/*---------------- TIMER CHIP BIT FIELD DEFINITIONS --------------*/
/*----------------------------------------------------------------*/
/*
 *  general control register bit fields 
 */

#define H1_SENSE        (BIT0)
#define H2_SENSE        (BIT1)
#define H3_SENSE        (BIT2)
#define H4_SENSE        (BIT3)
#define H12_ENABLE      (BIT4)
#define H34_ENABLE      (BIT5)
#define PORT_MODE       (BIT6 | BIT7)


/*
 * port service request register bit fields
 */

#define PORT_INT_CNTL   (BIT0 | BIT1 | BIT2)
#define OPERATION_SEL   (BIT3 | BIT4)
#define SVCRQ_SEL       (BIT5 | BIT6)       /* bit 7 unused */             
                                         

/*
 * port control register bit fields 
 */

#define STS_CNTL        (BIT0)
#define SVCRQ_ENB       (BIT1)
#define INT_ENB         (BIT2)
#define H_CNTL          (BIT3 | BIT4 | BIT5)
#define SUBMODE         (BIT6 | BIT7)


/*
 * port a data register bit fields 
 */

#define PM_RAM_PAGE     (BIT0 | BIT1 | BIT2 | BIT3)


/*
 * port c data register bit fields 
 */

#define PM_EVENT_ENB    (BIT0)              
#define PM_MEM_ENB      (BIT1)              /* bits 2..7 unused */
                             

/* 
 * port status register bit fields
 */

#define H1S             (BIT0)
#define H2S             (BIT1)
#define H3S             (BIT2)
#define H4S             (BIT3)
#define H1_LEVEL        (BIT4)
#define H2_LEVEL        (BIT5)
#define H3_LEVEL        (BIT6)
#define H4_LEVEL        (BIT7)


/*
 * timer control register bit fields 
 */

#define TIMER_ENB       (BIT0)          
#define CLK_CNTL        (BIT1 | BIT2)       /* bit  3 unused */             
#define ZERO_DETECT     (BIT4)
#define TOUT_TIACK_CNTL (BIT5 | BIT6 | BIT7)
 

/*
 * timer status register bit fields
 */

#define ZERO_DETECT_STS (BIT0)              /* bits 1..7 unused */
                            
/*
 * timer preload and timer counter bit fields
 */

#define CPRH            0xFF0000    /* high byte    */
#define CPRM            0x00FF00    /* middle byte  */
#define CPRL            0x0000FF    /* low byte     */
    
#define CNTH            0xFF0000    /* high byte    */
#define CNTM            0x00FF00    /* middle byte  */
#define CNTL            0x0000FF    /* low byte     */

/*----------------------------------------------------------------*/
/*---------------- TIMER CHIP BIT FIELD MACROS -------------------*/
/*----------------------------------------------------------------*/
/*
 * port general control register macros 
 */

#define SET_PGCR_H1_SENSE(val)                                  \
        {                                                       \
        timer->port_genl_cntl_reg &= ~H1_SENSE;                 \
        timer->port_genl_cntl_reg |=  (val & H1_SENSE);         \
	EIEIO_SYNC; \
        }

#define SET_PGCR_H2_SENSE(val)                                  \
        {                                                       \
        timer->port_genl_cntl_reg &= ~H2_SENSE;                 \
        timer->port_genl_cntl_reg |=  ((val << 1) & H2_SENSE);  \
	EIEIO_SYNC; \
        }
                                                               
#define SET_PGCR_H3_SENSE(val)                                  \
        {                                                       \
        timer->port_genl_cntl_reg &= ~H3_SENSE;                 \
        timer->port_genl_cntl_reg |=  ((val << 2) & H3_SENSE);  \
	EIEIO_SYNC; \
        }

#define SET_PGCR_H4_SENSE(val)                                  \
        {                                                       \
        timer->port_genl_cntl_reg &= ~H4_SENSE;                 \
        timer->port_genl_cntl_reg |=  ((val << 3) & H4_SENSE);  \
	EIEIO_SYNC; \
        }

#define SET_PGCR_H12_ENABLE(val)                                \
        {                                                       \
        timer->port_genl_cntl_reg &= ~H12_ENABLE;               \
        timer->port_genl_cntl_reg |=  ((val << 4) & H12_ENABLE);\
	EIEIO_SYNC; \
        }

#define SET_PGCR_H34_ENABLE(val)                                \
        {                                                       \
        timer->port_genl_cntl_reg &= ~H34_ENABLE;               \
        timer->port_genl_cntl_reg |=  ((val << 5) & H34_ENABLE);\
	EIEIO_SYNC; \
        }

#define SET_PGCR_PORT_MODE(val)                                 \
        {                                                       \
        timer->port_genl_cntl_reg &= ~PORT_MODE;                \
        timer->port_genl_cntl_reg |=  ((val << 6) & PORT_MODE); \
	EIEIO_SYNC; \
        }

#define SET_PGCR_EVENT_LATCH(val) \
        {\
        timer->port_genl_cntl_reg = (timer->port_genl_cntl_reg & 0xFF00) | 0x3F;\
	EIEIO_SYNC; \
        }

/*
 * port service request register macros
 */

#define SET_PSRR_PORT_INT_CNTL(val)                             \
        {                                                       \
        timer->port_serv_req_reg  &= ~PORT_INT_CNTL;            \
        timer->port_serv_req_reg  |= (val & PORT_INT_CNTL);     \
	EIEIO_SYNC; \
        }

#define SET_PSRR_OPERATION_SEL(val)                             \
        {                                                       \
        timer->port_serv_req_reg  &= ~OPERATION_SEL;            \
        timer->port_serv_req_reg  |= ((val << 3) & OPERATION_SEL); \
	EIEIO_SYNC; \
        }

#define SET_PSRR_SVCRQ_SEL(val)                                 \
        {                                                       \
        timer->port_serv_req_reg  &= ~SVCRQ_SEL;                \
        timer->port_serv_req_reg  |= ((val << 5) & SVCRQ_SEL);  \
	EIEIO_SYNC; \
        }

/*
 * port interrupt vector register macros
 */

#define SET_PIVR_PORT_INT_VECTOR(val) \
        { \
        timer->port_int_vector_reg = val;\
	EIEIO_SYNC; \
        }

/*
 * port a control register macros
 */

#define SET_PACR_STS_CNTL(val)                                  \
        {                                                       \
        timer->A_cntl_reg   &= ~STS_CNTL;                       \
        timer->A_cntl_reg   |= (val & STS_CNTL);                \
	EIEIO_SYNC; \
        }

#define SET_PACR_SVCRQ_ENB(val)                                 \
        {                                                       \
        timer->A_cntl_reg   &= ~SVCRQ_ENB;                      \
        timer->A_cntl_reg   |= ((val << 1) & SVCRQ_ENB);        \
	EIEIO_SYNC; \
        }

#define SET_PACR_INT_ENB(val)                                   \
        {                                                       \
        timer->A_cntl_reg   &= ~INT_ENB;                        \
        timer->A_cntl_reg   |= ((val << 2) & INT_ENB);          \
	EIEIO_SYNC; \
        }

#define SET_PACR_H_CNTL(val)                                    \
        {                                                       \
        timer->A_cntl_reg   &= ~H_CNTL;                         \
        timer->A_cntl_reg   |= ((val << 3) & H_CNTL);           \
	EIEIO_SYNC; \
        }

#define SET_PACR_SUBMODE(val)                                   \
        {                                                       \
        timer->A_cntl_reg   &= ~SUBMODE;                        \
        timer->A_cntl_reg   |= ((val << 6) & SUBMODE);          \
	EIEIO_SYNC; \
        }

/*
 * port b control register macros
 */

#define SET_PBCR_STS_CNTL(val)                                  \
        {                                                       \
        timer->B_cntl_reg   &= ~STS_CNTL;                       \
        timer->B_cntl_reg   |= (val & STS_CNTL);                \
	EIEIO_SYNC; \
        }

#define SET_PBCR_SVCRQ_ENB(val)                                 \
        {                                                       \
        timer->B_cntl_reg   &= ~SVCRQ_ENB;                      \
        timer->B_cntl_reg   |= ((val << 1) & SVCRQ_ENB);        \
	EIEIO_SYNC; \
        }

#define SET_PBCR_INT_ENB(val)                                   \
        {                                                       \
        timer->B_cntl_reg   &= ~INT_ENB;                        \
        timer->B_cntl_reg   |= ((val << 2) & INT_ENB);          \
	EIEIO_SYNC; \
        }

#define SET_PBCR_H_CNTL(val)                                    \
        {                                                       \
        timer->B_cntl_reg   &= ~H_CNTL;                         \
        timer->B_cntl_reg   |= ((val << 3) & H_CNTL);           \
	EIEIO_SYNC; \
        }

#define SET_PBCR_SUBMODE(val)                                   \
        {                                                       \
        timer->B_cntl_reg   &= ~SUBMODE;                        \
        timer->B_cntl_reg   |= ((val << 6) & SUBMODE);          \
	EIEIO_SYNC; \
        }

#define SET_PBCR_ENABLE() \
        { \
        timer->B_cntl_reg = (timer->B_cntl_reg & 0xFF00) | 0x03;\
	EIEIO_SYNC; \
        }

#define SET_PBCR_DISABLE() \
        { \
        timer->B_cntl_reg = (timer->B_cntl_reg & 0xFF00) | 0x00;\
	EIEIO_SYNC; \
        }

/*
 * port data direction registers macros
 */

#define SET_PADDR(val)         {(timer->A_data_dir_reg   = (val)); EIEIO_SYNC;}

#define SET_PBDDR(val)         {(timer->B_data_dir_reg   = (val)); EIEIO_SYNC;}

#define SET_PCDDR(val)         {(timer->C_data_dir_reg   = (val)); EIEIO_SYNC;}

/*
 * port a data register macros
 */

#define SET_PADR_PM_RAM_PAGE(val)                               \
        {                                                       \
        timer->A_data_reg   &= ~PM_RAM_PAGE;                    \
        timer->A_data_reg   |= (val & PM_RAM_PAGE);             \
	EIEIO_SYNC; \
        }

/*
 * port b data register macros
 */      

#define GET_PBDR_WORD()        (timer->B_data_reg)
#define GET_PBDR()             (timer->B_data_reg & 0xFF)

/*
 * port c data register macros
 */

#define SET_PCDR_PM_MEM_ENB(val)                                \
        {                                                       \
        timer->C_data_reg   &= ~PM_MEM_ENB;                     \
        timer->C_data_reg   |= ((val << 1) & PM_MEM_ENB);       \
	EIEIO_SYNC; \
        }
    
#define SET_PCDR_PM_EVENT_ENB(val)                              \
        {                                                       \
        timer->C_data_reg   &= ~PM_EVENT_ENB;                   \
        timer->C_data_reg   |= (val & PM_EVENT_ENB);            \
	EIEIO_SYNC; \
        }

#define SET_PCDR_ENB_TC_EVENTS() {(timer->C_data_reg = (timer->C_data_reg & 0xFF00) | PM_EVENT_ENB | PM_ADR_EVT ); EIEIO_SYNC;}
    
#define SET_PCDR_TM_MEM_ENABLE() {(timer->C_data_reg = (timer->C_data_reg & 0xFF00) | PM_EVENT_CLR | PM_ADR_TM); EIEIO_SYNC;}

#define STORE_EVENTS(val)     allow_events[val] = timer->C_data_reg & PM_EVENT_ENB 
#define RESTORE_EVENTS(val)   timer->C_data_reg |= (allow_events[val] & PM_EVENT_ENB) 

/*
 * port status register macros
 */

#define GET_PSR_H1S()       (timer->port_status_reg & H1S)

#define GET_PSR_H2S()       ((timer->port_status_reg & H2S) >> 1)

#define GET_PSR_H3S()       ((timer->port_status_reg & H3S) >> 2)

#define GET_PSR_H4S()       ((timer->port_status_reg & H4S) >> 3)

#define GET_PSR_H1_LEVEL()  ((timer->port_status_reg & H1_LEVEL) >> 4)

#define GET_PSR_H2_LEVEL()  ((timer->port_status_reg & H2_LEVEL) >> 5)

#define GET_PSR_H3_LEVEL()  ((timer->port_status_reg & H3_LEVEL) >> 6)

#define GET_PSR_H4_LEVEL()  ((timer->port_status_reg & H4_LEVEL) >> 7)

/*
 * timer control register macros
 */

#define SET_TCR(val)               (timer->timer_cntl_reg   = val)

#define SET_TCR_TIMER_ENB(val)                                  \
        {                                                       \
        timer->timer_cntl_reg   &= ~TIMER_ENB;                  \
        timer->timer_cntl_reg   |= (val & TIMER_ENB);           \
	EIEIO_SYNC; \
        }

#define TIMER_RUNNING()            (timer->timer_cntl_reg & TIMER_ENB)

#define SET_TCR_CLK_CNTL(val)                                   \
        {                                                       \
        timer->timer_cntl_reg   &= ~CLK_CNTL;                   \
        timer->timer_cntl_reg   |= ((val << 1) & CLK_CNTL);     \
	EIEIO_SYNC; \
        }

#define SET_TCR_ZERO_DETECT(val)                                \
        {                                                       \
        timer->timer_cntl_reg   &= ~ZERO_DETECT;                \
        timer->timer_cntl_reg   |= ((val << 4) & ZERO_DETECT);  \
	EIEIO_SYNC; \
        }

#define SET_TCR_TOUT_TIACK_CNTL(val)                            \
        {                                                       \
        timer->timer_cntl_reg   &= ~TOUT_TIACK_CNTL;            \
        timer->timer_cntl_reg   |= ((val << 5) & TOUT_TIACK_CNTL); \
	EIEIO_SYNC; \
        }

#define GET_TCR_TOUT_TIACK_CNTL()   ((timer->timer_cntl_reg & TOUT_TIACK_CNTL) >> 5)

/*
 * timer interrupt vector register macros
 */

#define SET_TIVR_TIMER_INT_VECTOR(val) \
        {\
        timer->timer_ivct_reg   = (val);\
	EIEIO_SYNC; \
        }

/*
 * timer status register macros
 */

#define GET_TSR_ZERO_DETECT_STS()    (timer->timer_status_reg & ZERO_DETECT_STS);

#define SET_TSR_ZERO_DETECT_STS(val)                            \
        {                                                       \
        timer->timer_status_reg  &= ~ZERO_DETECT_STS;           \
        timer->timer_status_reg  |= (val & ZERO_DETECT_STS);    \
	EIEIO_SYNC; \
        }

/*
 * set timer preload and timer counter macros
 */

#define SET_CPR(val)                                            \
        {                                                       \
        timer->ctr_high_preld_reg   = (WORD)((val & CPRH) >> 16);     \
        timer->ctr_mid_preld_reg    = (WORD)((val & CPRM) >>  8);     \
        timer->ctr_low_preld_reg    = (WORD) (val & CPRL);            \
	EIEIO_SYNC; \
        }

#define SET_CNTR(val)                                           \
        {                                                       \
        timer->high_cnt_reg         = (WORD)((val & CNTH) >> 16);     \
        timer->middle_cnt_reg       = (WORD)((val & CNTM) >>  8);     \
        timer->low_cnt_reg          = (WORD) (val & CNTL);            \
	EIEIO_SYNC; \
        }

#define GET_CNTR1     ((timer->high_cnt_reg   & 0xFF) << 16)
#define GET_CNTR2     ((timer->middle_cnt_reg & 0xFF) <<  8)
#define GET_CNTR3     (timer->low_cnt_reg     & 0xFF)

#define GET_CNTR()    ( GET_CNTR1 | GET_CNTR2 | GET_CNTR3 )


/*----------------------------------------------------------------*/
/*----------- TIMER & PORT INTERRUPT HANDLER MACROS --------------*/
/*----------------------------------------------------------------*/
                                                           
#define PORT1_INT_HANDLER(handler)  {(*(LWORD *)PORT_H1_AD = (LWORD)handler); EIEIO_SYNC;}

#define PORT2_INT_HANDLER(handler)  {(*(LWORD *)PORT_H2_AD = (LWORD)handler); EIEIO_SYNC;}

#define PORT3_INT_HANDLER(handler)  {(*(LWORD *)PORT_H3_AD = (LWORD)handler); EIEIO_SYNC;}

#define PORT4_INT_HANDLER(handler)  {(*(LWORD *)PORT_H4_AD = (LWORD)handler); EIEIO_SYNC;}

#define TMR_INT_HANDLER(handler)    {(*(LWORD *)TMR_INT_AD = (LWORD)handler); EIEIO_SYNC;}


#endif
