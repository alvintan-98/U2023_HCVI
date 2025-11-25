#ifndef RFP_UTIL_PH 
#define RFP_UTIL_PH 

/* rfp_util.hxx
 *
 *  ANSI Prototype declarations for rfp_util.c
 *
 *  Revision History:
 *      98-12-12        gjr    moved to rfp/rfp_util.hxx. Added
 *                             get_current_head() 
 *	98-12-01    	rjn    cloned from include/rf3g_util.ph
 *
 */
#ifdef _LTX_CXX
extern "C" 
    {
#endif
#define RFP_PI           ((DOUBLE)3.14159265358979323846)

typedef struct timespec RFP_TIME_TYPE;
extern  TEXT  global_err_buf[ RFP_ERR_BUF_SZ ];


IMPORT (../rfp/rfp_util.c)  VOID sts_fail ( LWORD *sts, TEXT *fname, LWORD line, LWORD msg );
IMPORT (../rfp/rfp_util.c)  VOID rfp_memcpy(VOID *pDst, VOID *pSrc, unsigned len);
IMPORT (../rfp/rfp_util.c)  WORD rfp_set_fault(LWORD fault);
IMPORT (../rfp/rfp_util.c)  WORD get_current_head ( VOID );
IMPORT (../rfp/rfp_util.c)  FLOAT dbmToVolts (FLOAT dbm);
IMPORT (../rfp/rfp_util.c)  FLOAT dbmToWatts (FLOAT dbm);
IMPORT (../rfp/rfp_util.c)  FLOAT voltsToDbm (FLOAT volts);
IMPORT (../rfp/rfp_util.c)  FLOAT voltsToWatts (FLOAT volts);
IMPORT (../rfp/rfp_util.c)  FLOAT voltageGainToDb(FLOAT voltageGain);
IMPORT (../rfp/rfp_util.c)  FLOAT dbToVoltageGain(FLOAT db);
IMPORT (../rfp/rfp_util.c)  FLOAT pwrGainToDb(FLOAT pwrGain);
IMPORT (../rfp/rfp_util.c)  FLOAT dbToPwrGain(FLOAT db);
IMPORT (../rfp/rfp_util.c)  RFP_TIME_TYPE  rfp_get_current_time ( VOID );
IMPORT (../rfp/rfp_util.c)  DOUBLE rfp_get_time_elapsed ( RFP_TIME_TYPE start );
IMPORT (../rfp/rfp_util.c)  VOID  rfp_internal_wait ( FLOAT seconds );
IMPORT (../rfp/rfp_util.c)  BOOL  is_power_of_n ( LWORD num, LWORD base );
IMPORT (../rfp/rfp_util.c)  LWORD get_nearest_power_of_n_below ( LWORD num, LWORD base );
IMPORT (../rfp/rfp_util.c)  FLOAT f_f_interpolate( FLOAT x1, FLOAT y1, FLOAT x2, FLOAT y2, FLOAT x );
IMPORT (../rfp/rfp_util.c)  DOUBLE f_d_interpolate( FLOAT x1, DOUBLE y1, FLOAT x2, DOUBLE y2, FLOAT x );
IMPORT (../rfp/rfp_util.c)  FLOAT d_f_interpolate( DOUBLE x1, FLOAT y1, DOUBLE x2, FLOAT y2, DOUBLE x );
IMPORT (../rfp/rfp_util.c)  DOUBLE d_d_interpolate( DOUBLE x1, DOUBLE y1, DOUBLE x2, DOUBLE y2, DOUBLE x );
#ifdef _LTX_CXX
    }
#endif

#endif  /* RFP_UTIL_PH */


