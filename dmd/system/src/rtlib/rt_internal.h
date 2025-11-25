#ifndef rt_internal_DEFINED
#define rt_internal_DEFINED


#include "rt_global.h"


#ifdef __cplusplus
extern "C" {
#endif

/*********************************************************
 ****       Kalos 1                                    ***
 ****       runtme specific defines start here         ***
 *********************************************************/


/* 
 * runtime error reporting macro 
 */
#define RT_ERROR(x) rt_print_error("RT_ERROR> "#x)


/* 
 * runtime read-modify-write macro 
 */
#define RT_RMW(section, addr, data, mask, shift) \
        Kwrite(section, addr, (Kread(section, addr) & ~(mask)) | ((data)<<(shift)))

/* 
 * macros of asic bus wait state insertion 
 */
#define delay_two_pclk(x)    {int pclks=x; while(pclks-->0) Kwrite(TG0, A_BIT_BUCKET, 0x0);}



extern UINT g_hwconf_pac;

/*
 * Analog readback (master or slave)
 */
/* extern UINT g_anc_rb; */


#ifdef __cplusplus
}
#endif

#endif /* rt_internal_DEFINED */
