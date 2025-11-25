/*
 *  Tc_alarms.h -   header defining constants and structures for use
 *                  in dealing with Alarms from TMs and TC based
 *                  drivers.
 */

/*  Alarm mask bit definitions correspond to the TMID for TC-based
 *  drivers, as (1 << tmid).
 */

#define ALM_CBITS       0x00000002
#define ALM_TM_MTX      0x00000004
#define ALM_PM          0x00000008
#define ALM_RS232       0x00000010
#define ALM_USER_GPIB   0x00000020
#define ALM_SYS_GPIB    0x00000040
#define ALM_PM_DUT_MUX  0x00000080
#define ALM_SYNC_PANEL  0x00000100
