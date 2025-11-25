#ifndef RFMP_UTIL_PH 
#define RFMP_UTIL_PH 

/* rfmp_util.hxx
 *
 *  ANSI Prototype declarations for rfmp_util.c
 *
 *  Revision History:
 *  
 *  00-08-07    dlr     Created from rfp_util.hxx
 */
#include "include/ltx_std.h"
#include "include/tm_inventory_iudb.h"
    
#define RFMP_PI           ((DOUBLE)3.14159265358979323846)

typedef struct timespec RFMP_TIME_TYPE;
extern  TEXT  global_err_buf[ RFMP_ERR_BUF_SZ ];
    
#ifdef _LTX_CXX
extern "C" 
    {
#endif

IMPORT (../rfmp/rfmp_util.c) VOID sts_fail ( LWORD *sts, TEXT *fname, LWORD line, LWORD msg );

IMPORT (../rfmp/rfmp_util.c) BOOL quad_port_mod_is_present ( LWORD *sts, BOOL reset_cache );
IMPORT (../rfmp/rfmp_util.c) VOID rfmp_memcpy(VOID *pDst, VOID *pSrc, unsigned len);
IMPORT (../rfmp/rfmp_util.c) WORD rfmp_set_fault(LWORD fault);
IMPORT (../rfmp/rfmp_util.c) WORD get_current_head ( VOID );
IMPORT (../rfmp/rfmp_util.c) FLOAT dbmToVolts (FLOAT dbm);
IMPORT (../rfmp/rfmp_util.c) FLOAT dbmToWatts (FLOAT dbm);
IMPORT (../rfmp/rfmp_util.c) FLOAT voltsToDbm (FLOAT volts);
IMPORT (../rfmp/rfmp_util.c) FLOAT voltsToWatts (FLOAT volts);
IMPORT (../rfmp/rfmp_util.c) FLOAT voltageGainToDb(FLOAT voltageGain);
IMPORT (../rfmp/rfmp_util.c) FLOAT dbToVoltageGain(FLOAT db);
IMPORT (../rfmp/rfmp_util.c) FLOAT pwrGainToDb(FLOAT pwrGain);
IMPORT (../rfmp/rfmp_util.c) FLOAT dbToPwrGain(FLOAT db);
IMPORT (../rfmp/rfmp_util.c) RFMP_TIME_TYPE  rfmp_get_current_time ( VOID );
IMPORT (../rfmp/rfmp_util.c) DOUBLE rfmp_get_time_elapsed ( RFMP_TIME_TYPE start );
IMPORT (../rfmp/rfmp_util.c) VOID  rfmp_internal_wait ( FLOAT seconds );
IMPORT (../rfmp/rfmp_util.c) BOOL  is_power_of_n ( LWORD num, LWORD base );
IMPORT (../rfmp/rfmp_util.c) VOID sts_clear_err_buf(VOID);
IMPORT (../rfmp/rfmp_util.c) FLOAT f_f_interpolate( FLOAT x1, FLOAT y1, FLOAT x2, FLOAT y2, FLOAT x );
IMPORT (../rfmp/rfmp_util.c) DOUBLE f_d_interpolate( FLOAT x1, DOUBLE y1, FLOAT x2, DOUBLE y2, FLOAT x );
IMPORT (../rfmp/rfmp_util.c) FLOAT d_f_interpolate( DOUBLE x1, FLOAT y1, DOUBLE x2, FLOAT y2, DOUBLE x );
IMPORT (../rfmp/rfmp_util.c) DOUBLE d_d_interpolate( DOUBLE x1, DOUBLE y1, DOUBLE x2, DOUBLE y2, DOUBLE x );

#ifdef _LTX_CXX
    }
#endif

#endif  /* RFMP_UTIL_PH */


