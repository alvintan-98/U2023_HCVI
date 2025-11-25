
/*
  History:
     06-17-97  vas    Revised for improved register R/W handling (SPR LTXtr11584)
     07-17-97  vas    Revised for Delta NT (SPR LTXtr12059)
*/

#include <rtus_stubs.h>

#define EVr_CLEAR_BITS		char (0x0)
#define EVr_WRITE_BIT		char (0x8)
#define EVr_READ_BIT		char (0x4)
#define EVr_CLK_BIT		char (0x2)
#define EVr_TMARK		char (0x1)
#define EVr_MAX_TICK		256
#define EVr_MAX_TIMESET		256
#define EVr_RW_BIT		(EVr_NUM_MAP_REGS << 2)

/* ***************************************************************************** */


