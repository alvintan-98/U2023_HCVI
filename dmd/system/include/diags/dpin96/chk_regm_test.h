#include "CSCKalosRT.h"
#include <vector>
#include <string>
#include <iostream>
#include <memory>


#ifdef __cplusplus
extern "C" {
#endif

extern CSCKalosRT* pRT;

#include <assert.h>

extern std::shared_ptr<UINT> cd_vplist; 
extern int K_cnt;      /* total number of K2read and K2write              */
extern int K2burst_cnt; /* total number of K2burstread and K2burstwrite */
#define MAX_REG_NAME_LEN  30

/* regular regmem tests */
#define DATA_55		0x55555555
#define DATA_AA		0xaaaaaaaa
extern void chk_regm_cent(UINT asic, RtAddress reg, unsigned int &testID);

/* memory burst rd/wr test */
extern void chk_regm_bst_cent(UINT asic, RtAddress reg);
extern void chk_regm_bst_chan(UINT asic, RtAddress reg);

/*
 * Write the whole RAM specified by "reg" with dataEven to even locations
 * and dataOdd to odd locations
 */
extern void BurstWriteTwoData(UINT asic, RtAddress reg, UINT dataEven, UINT dataOdd);

extern STATUS BurstReadCentralRam(UINT asic, RtAddress reg, UINT size, 
						   UINT dataEven, UINT dataOdd, STATUS *fflg, UINT *fcnt,
                           unsigned int & testID, const char * comment);
extern STATUS BurstReadChannelRam(UINT asic, RtAddress reg, UINT size, 
						   UINT dataEven, UINT dataOdd, STATUS *fflg, UINT *fcnt);


extern void WaitUsec(UINT pause);

/**********************************************************************
 **     Save/Restore Register/Memory Content Function
 **     -- chk_regm_save
 **     -- chk_regm_rstr
 **********************************************************************
 * chk_regm_save_cent -- Save central register/memory content before
 *                       call chk_regm_cent
 * chk_regm_save_chan -- Save channel register/memory content before
 *                       call chk_regm_chan
 * chk_regm_rstr_cent -- Restore central register/memory content after 
 *                       call chk_regm_cent
 * chk_regm_rstr_chan -- Restore central register/memory content after 
 *                       call chk_regm_chan
 *
 * Parameters
 *      asic   -- Name of ASIC under test, like OMNI, ANC, etc.
 *      addr   -- Offset address of the register, or offset start 
 *                address of the memory, of asic under test
 *      size   -- Reg/mem depth, size = 1 for register
 *      pData  -- Pointer to data saved and needs to be restored.
 *                Save function allocates necessary memory dynamically
 *                then stores data into memory.
 *                Restore function writes data back to reg/mem then 
 *                frees memory.
 *                So save func and restore func have to be called in 
 *                pair to prevent memory leak.
 * Returns
 *      chk_regm_save_cent/chan - returns pointer to saved data
 *
 **********************************************************************/
extern void chk_regm_save_chan(UINT asic, RtAddress reg, std::vector<UINT> &pData);
extern void chk_regm_rstr_chan(UINT asic, RtAddress reg, std::vector<UINT> &pData);

/*
 * Debug Variable:
 *   cd_debug_flags.int1 - value 1 to clear memory with all 1's;
 *                         other values to clear memory with all 0's.
 */
extern void ClearMemory(UINT asic, RtAddress reg);

/*
 * regm_print_cnt
 * --------------
 * print number of K2read and K2write for normal regmem test.
 * print number of K2burstread and K2burstwrite for burst regmem test.
 *
 * is BstRegm - TRUE for burst regmem, FALSE for normal regmem.
 * cnt        - number or read/write.
 */
extern void regm_print_cnt(BOOL isBstRegm, int cnt);

/*
 * Trace enable for register read in regmem tests
 */
extern BOOL g_regmemReadTrace;

BOOL InitRegmemNameList();
BOOL regmem_enable(const char* regname);

#ifdef __cplusplus
}
#endif

