/**********************************************************************
 *  File:     rt_pg_internal.h
 *  Author:   Lan Hu, Lisa Xiang
 *  	      Copyright 2001, Credence Systems Corp.
 *
 *  This interface defines pattern generator run time internal 
 *  functions for Kalos II Omni chips.
 *  Some of the functions are generic, so that can be called by otehr
 *  subsections like TG, ANC, etc.
 *
 **********************************************************************/

#ifndef rt_pg_internal_DEFINED
#define rt_pg_internal_DEFINED

#include "rt_global.h"
#include "assert.h"
#include "ktypes_64.h"
#include "iomanip"

#ifdef __cplusplus
extern "C" {
#endif


/*********************************************************
 ****        Kalos 2 Specific                          ***
 *********************************************************/

/*
 * rt_is_valid_omni
 * ----------------
 * It checks whether "omni" has the valid value in a set or get 
 * function. If "omni" is not valid, rt error message is printed and 
 * this function returns FALSE, otherwise, TRUE is returned.
 *
 * isSetFunc - TRUE should be passed if calling by a set function
 *             FALSE should be passed if calling by a get function
 * funcName  - name of the rt function that calls this function
 */
extern BOOL rt_is_valid_omni(BOOL isSetFunc, UINT omni, 
				const char *funcName);

/*
 * rt_is_valid_emu
 * ---------------
 * It checks whether "emu" has the valid value in a set or get function.
 * If "emu" is not valid, rt error message is printed and this function 
 * returns FALSE, otherwise, TRUE is returned.
 *
 * isSetFunc - TRUE should be passed if calling by a set function
 *             FALSE should be passed if calling by a get function
 * funcName  - name of the rt function that calls this function
 */
extern BOOL rt_is_valid_emu(BOOL isSetFunc, UINT emu, 
				const char *funcName);

/*
 * rt_is_null_pointer
 * ------------------
 * It checks whether ptr is a null pointer. If so, rt error message
 * is printed and function returns TRUE, otherwise, FALSE is returned.
 *
 * ptr       - the pointer needs to check
 * ptrName   - the name of the pointer (using by error message)
 * funcName  - name of the rt function that calls this function
 */
extern BOOL rt_is_null_pointer(const UINT *ptr, const char *ptrName, 
				const char *funcName);

/*
 * rt_is_valid_value
 * rt_is_valid_value64
 * -------------------
 * They check whether val is a valid variable value. If not, rt 
 * error message is printed and function returns FALSE, otherwise, 
 * TRUE is returned.
 *
 * rt_is_valid_value should be called for UINT variables.
 * rt_is_valid_value64 should be called for UINT64 variables.
 *
 * val       - value to check boundary
 * maxVal    - the maximum meaningful value
 * valName   - variable name who has the value
 * funcName  - name of the rt function that calls this function
 */
extern BOOL rt_is_valid_value(UINT val, UINT maxVal, 
				const char *valName, const char *funcName);
extern BOOL rt_is_valid_value64(UINT64 val, UINT64 maxVal, 
				const char *valName, const char *funcName);

/*
 * rt_is_valid_chnl
 * ----------------
 * It checks whether a value is a valid channel number. This
 * includes normal channels and utility channels.
 * If the value is not valid, rt error message is printed and 
 * this function returns FALSE, otherwise, TRUE is returned.
 *
 * val      - value to test
 * listName - name of the list, like "datalist", "vplist", etc.
 * funcName - name of the rt function that calls this function
 */
BOOL rt_is_valid_chnl(UINT val, const char *listName, const char *funcName);

/*
 * rt_is_valid_ram_offsets
 * -----------------------
 * It checks whether both startaddr and endaddr are valid.
 * It returns FALSE and prints error messages if startaddr >= size,
 * or endaddr >= size, or startaddr is greater than endaddr.
 *
 * startaddr - starting address offset of the RAM
 * endaddr   - ending address offset of the RAM
 * size      - size of the RAM
 * funcName  - name of the rt function that calls this function
 */

extern BOOL rt_is_valid_ram_offsets(UINT startaddr, UINT endaddr, 
				UINT size, const char *funcName);

/*
 * rt_is_valid_resource
 * --------------------
 * It returns TRUE if "rsrc" is a valid resource value, otherwise,
 * FALSE is returned.
 *
 * The "rsrc" should be an enum type value defined by shifting "1", 
 * not consecutive numbers. For example, for "lc":
 *	enum RtLc {
 *		RT_LC0    = 1<<0,
 *		RT_LC1    = 1<<1,
 *		RT_LC2    = 1<<2,
 *		RT_LC3    = 1<<3,
 *		RT_LC_ALL = 0xf
 *	};
 * For set function, valid "lc" value can be any one and or'ed result
 * of above enum values. For get function, valid "lc" value can be
 * any one of RT_LC0/1/2/3 but not or'ed result.
 *
 * isSetFunc  - TRUE should be passed if calling by a set function
 *              FALSE should be passed if calling by a get function
 * rsrc       - resource, i.e. dg, topo, scr, lc, cfg, etc.
 * rsrcName   - resource name, i.e. "dg", "topo", "scr", "lc", etc.
 * maxRsrcVal - max resource value, i.e. RT_DG_ALL, RT_LC_ALL, etc.
 * funcName   - name of the rt function that calls this function
 */

extern BOOL rt_is_valid_resource(BOOL isSetFunc, UINT rsrc, 
				const char *rsrcName, UINT maxRsrcVal, const char *funcName);
/*
 * rt_pg_set_null_vp
 * -----------------
 * Set null vp so no channel is selected.
 * This function shall be called at the end of a function 
 * whenever rt_vp_set_vp is called earlier. By doing this only
 * a write, instead of read-write pair, is done for a write operation
 * on real hardware.
 */

extern STATUS rt_pg_set_null_vp(void);

#ifdef __cplusplus
}
#endif

#endif /* rt_pg_internal_DEFINED */
