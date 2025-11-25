/* Address constants for use in both TMs and TC
 *
 *  03-03-14   dlr   TCOS (TC_MEM_END) size bumped 0x10000 for SPR LTXun26078
 *  99-10-25   cheil Added TC_MAX_MEM_LBIF and TC_MAX_MEM_GLBIF.
 *                   Removed definition of TC_MAX_MEM.
 *  10-06-93   tga   Changed TC_MEM_END from 0xA0000 to 0xE0000.
 *  12-18-89   JFS   Altered to accomodate Ethernet DBUS
 *  15-Dec-84  jfs   Original Coding?
 *  08-May-84  jfs   Modified to include the entire TC MEMORY MAP
 *                   See also dbus.h which no longer has addresses.
 *  16-May-84  jfs   Removed TC_ID and TM_IDs to tm_defs.h
 */                                                               

#define VMEBUG_STACK      0x6000
#define TC_MEM_END        0xF0000    /* max address used by TCOS code, data and stack */
#define TC_MAX_MEM_LBIF   0xC00000   /* max mem addr in LBIF systems */
#define TC_MAX_MEM_GLBIF  0x2000000  /* max mem addr in GLBIF systems */

#define TIMER_BASE        0xE00000
#define DBIF_REG_BASE     0xE08000
#define DBIF_MEM_BASE     0xE10000
#define DBIF_VECTOR_BASE  0x000380   

#define USP_TOP           0x000000      /* not used                   */
#define ISP_TOP           TC_MEM_END 
#define MSP_TOP           0x000000      /* not used                   */
/* above vmebug and int stack */
#define CRASH_DATA        (VMEBUG_STACK)
#define GLOBAL_AREA       (VMEBUG_STACK+0x0200)
#define ENET_RINGS        (VMEBUG_STACK+0x0400)
#define TCOS_ADDR         (VMEBUG_STACK+0x4000)
