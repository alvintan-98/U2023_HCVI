/*
 * File: rt_global.h
 * -----------------
 * This interface defines global variables for 
 * Kalos II Omni chips.
 */
#ifndef rt_global_DEFINED
#define rt_global_DEFINED


#include <ktypes.h>
#include <assert.h>
//#include <kstdlib.h>
//#include "rt_debug.h"

#ifdef __cplusplus
extern "C" {
#endif


/* we should use only one flavor of them, thus following should be 
 * gone soon */
//##ModelId=3FCF75B80157
#ifndef OK
#define OK      0
#endif

#ifndef ERROR
#define ERROR   -1
#endif

#define KRT_OK      OK
#define KRT_ERROR   ERROR

/* 
 * FLAG 
 */
#define RT_ENA	0
#define RT_DIS	1

#define RT_ON   0
#define RT_OFF  1

/*
 * multiple NVM DUT
 * ----------------
 * For Kalos I
 * After rt_tg.h is updated to Kalos 2 specific, this
 * struct might be deleted.
 */
 /*
struct _NvmDut {
    
  UINT id;
   
  UINT *pinlist;
   
  struct _NvmDut *next;
};
typedef struct _NvmDut NvmDut;
 */

/* 
 * NVM DUT Width 
 * -------------
 * This enum has a similar version in rt_pg.h which is called
 * RtDgShfSel, so RtDutWdth might not be used in Kalos II if no other
 * functions need it.
 * After rt_tg.h and kpat.h are updated to Kalos 2 specific, this
 * enum might be deleted.
 */

 /*
typedef enum {
  RT_DUT_X1 = 1,
  RT_DUT_X2 = 2,
  RT_DUT_X4 = 4,
  RT_DUT_X8 = 8,
  RT_DUT_X9 = 9,
  RT_DUT_X16 = 16,
  RT_DUT_X18 = 18,
  RT_DUT_X32 = 32,
  RT_DUT_X36 = 36
} RtDutWdth;

 */  
/*
 * Runtime Global Variables
 */

extern UINT g_dgram[9];   /* Data Generator RAM */


#ifdef __cplusplus
}
#endif

#endif /* rt_global_DEFINED */
