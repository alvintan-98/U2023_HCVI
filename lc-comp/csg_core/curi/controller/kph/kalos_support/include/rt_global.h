#ifndef rt_global_DEFINED
#define rt_global_DEFINED


#include <ktypes.h>
#include <kspec.h>
#include <kstdlib.h>
#include "rt_i960.h"
#include "rt_addr.h"
#include "rt_data.h"
#include "rt_units.h"

#ifdef __cplusplus
extern "C" {
#endif


/* we should use only one flavor of them, thus following should be gone soon */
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
 * PG mode
 */
typedef enum {
  PMODE0 = 0,
  PMODE1 = 1,
  PMODE2 = 2,
  PMODE3 = 3,
  /* alias */
  PVM = PMODE1,
  DBM = PMODE2,
  ECR = PMODE3
} RtPgMode;


/*
 * multiple NVM DUT 
 */
struct _NvmDut {
  UINT id;
  UINT *pinlist;
  struct _NvmDut *next;
};
typedef struct _NvmDut NvmDut;


/* 
 * NVM DUT width 
 */
typedef enum {
  RT_DUT_X1 = 1,
  RT_DUT_X2 = 2,
  RT_DUT_X4 = 4,
  RT_DUT_X8 = 8,
  RT_DUT_X9 = 9,
  RT_DUT_X16 = 16,
  RT_DUT_X18 = 18,
#ifdef KALOS96
  RT_DUT_X32 = 32,
  RT_DUT_X36 = 36
#endif
} RtDutWdth;


/*
 * runtime globals
 */
extern UINT g_pguram[6];
extern UINT g_tguram[2];
extern UINT g_dgram[5];
#ifdef KALOS96
extern UINT g_dgram_s[5];/*for dg in slave pg*/
#endif
extern UINT g_sram[3];
extern struct RtTimFmtSetup g_adcTg;

#ifdef __cplusplus
}
#endif

#endif /* rt_global_DEFINED */
