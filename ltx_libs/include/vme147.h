/*
 *  This include file contains constants and structures pertinent to
 *  the programming of components of the VME147 68030 processor card
 */

/*  Revision History
 *
 *  11-15-89    JFS     Added definitions for VME147 RTC.
 *  11-13-89    JFS     Original Coding
 */

/*  VME147 MK48T02 BBRAM and RTC chip defs 
 */
#define RTCADDR_147   0xFFFE07F8

/* control register bits */
#define RTC147_RUN         0x00
#define RTC147_WRITE_BIT   0x80
#define RTC147_READ_BIT    0x40
#define RTC147_CAL_SIGN    0x20
#define RTC147_KICK_START  0x80
#define RTC147_STOP_BIT    0x80

typedef struct rtc147_t
    {
    BYTE    ctl;          /* R/W control byte register */
    BYTE    sc;           /* R/W seconds 2-nibble BCD  */
    BYTE    mn;           /* R/W minutes 2-nibble BCD  */
    BYTE    hr;           /* R/W hours   2-nibble BCD  */
    BYTE    wkday;        /* R/  day of week (Sun=1, Sat=7 */
    BYTE    dy;           /* R/W day of month 2-nibble BCD  */
    BYTE    mo;           /* R/W month   2-nibble BCD  */
    BYTE    yr;           /* R/W year    2-nibble BCD  */
    } RTC147_T;

/* VME147 Tick timer definitions
 */
#define TIMER_REGS_147          (0xFFFE1010)
typedef struct
    {
    WORD    preload1;   /* R/W preload register     0xFFFE1010 */
    WORD    count1;     /* R   current count value  0xFFFE1012 */
    WORD    preload2;   /* R/W preload register     0xFFFE1014 */
    WORD    count2;     /* R   current count value  0xFFFE1016 */
    BYTE    icr1;       /* R/W Interrupt control    0xFFFE1018 */
    BYTE    ctrl1;      /* R/W Timer control Reg    0xFFFE1019 */
    BYTE    icr2;       /* R/W Interrupt control    0xFFFE101A */
    BYTE    ctrl2;      /* R/W Timer control Reg    0xFFFE101B */
    } TIMER_147;

/* interrupt level for timer in VME147 (same as for 133)
 */
#define TIMER_INT_LVL_147       (5)            
#define TIMER_INT_ENA_147       (0x08)
#define TIMER_TMR_DIS_147       (0x00)
#define TIMER_TMR_ENA_147       (0x01)
#define TIMER_CNT_ENA_147       (0x02)
#define TIMER_OVF_CLR_147       (0x04)
#define TIMER_CLR_INT_147       (0x80)

#define MIN_WAIT_ADJUST_147     (160000.0)
/* The preload is 65536 - MIN_WAIT_ADJUST/4 */
#define TIMER_147_QSEC          (25536)     /* preload for 0.25 sec intervals */
#define MIN_WAIT_PERIODS_147    (11)        /* statement overhead */

