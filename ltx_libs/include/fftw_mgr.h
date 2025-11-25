/******************************************************************************
 *
 *  LTX Corporation (C) 2001
 *
 *  fftw_mgr.h
 *
 *  FFTW manager classes
 * 
 *  Revisions:
 *  
 *  2003-02-13  ll      Completely reorganized
 *  2001-09-20  ll      Created
 *
 ******************************************************************************/

#undef   FFTW_NS

#include "include/rfftw.h"

#undef NS
#if defined(FFTW_NS)
#define NS FFTW_NS
#endif

#if ( defined(FFTW_ENABLE_FLOAT) && !defined(SP_FFTW_MGR_H )  ) || ( !defined(FFTW_ENABLE_FLOAT) && !defined(DP_FFTW_MGR_H) )

#if defined(FFTW_ENABLE_FLOAT)
#  define SP_FFTW_MGR_H
#else
#  define DP_FFTW_MGR_H
#endif

#include    <stdlib.h>
#include    "include/ltx_std.h"

#define FFTW_MANAGER_ARR_LEN    (64)
#define FIRST_BANK_START_IDX    (0)
#define FIRST_BANK_END_IDX      (15)
#define SECOND_BANK_START_IDX   (16)
#define SECOND_BANK_END_IDX     (31)
#define THIRD_BANK_START_IDX    (32)
#define THIRD_BANK_END_IDX      (47)
#define FOURTH_BANK_START_IDX   (48)
#define FOURTH_BANK_END_IDX     (63)

#define FIRST_BANK_FULL         (0x1)
#define SECOND_BANK_FULL        (0x2)
#define THIRD_BANK_FULL         (0x4)
#define FOURTH_BANK_FULL        (0x8)
#define ALL_BANK_FULL           (0xF)

#if defined( NS )
#  define NS_BEGIN(NS) namespace NS {
#  define NS_END }
#  define NS_PFX(NS) NS::
#else
#  define NS_BEGIN(NS)
#  define NS_END
#  define NS_PFX(NS)
#endif
//
// #define FFTW_MGR_INTERFACE(NS)
NS_BEGIN(NS) 


typedef enum {
    FORWARD_IN,
    INVERSE_IN,
    FORWARD_OUT,
    INVERSE_OUT,
    MAX_FFT_DIR
}FFT_DIR;

typedef enum {
    FORWARD,
    INVERSE,
    MAX_RFFT_DIR
}RFFT_DIR;

typedef enum {
    FIRST_BANK,
    SECOND_BANK,
    THIRD_BANK,
    FOURTH_BANK
}BANK;

typedef struct{
    BANK  bank;
    LWORD sts;
}BANK_INFO;

typedef struct {
    LWORD     len_arr[FFTW_MANAGER_ARR_LEN];
    BANK_INFO bk_info;
}LENGTH_INFO;



class FFTWManager
{
private:
   fftw_plan    _forward_in_place_plan_arr[FFTW_MANAGER_ARR_LEN];
   fftw_plan    _inverse_in_place_plan_arr[FFTW_MANAGER_ARR_LEN];
   fftw_plan    _forward_out_place_plan_arr[FFTW_MANAGER_ARR_LEN];
   fftw_plan    _inverse_out_place_plan_arr[FFTW_MANAGER_ARR_LEN];
   LENGTH_INFO  _len_info[MAX_FFT_DIR];   
   
public:
    FFTWManager();
    ~FFTWManager();

    LWORD   forwardFFT( LWORD length, fftw_complex *in_arr, fftw_complex *out_arr = NULL );
    LWORD   inverseFFT( LWORD length, fftw_complex *in_arr, fftw_complex *out_arr = NULL );
    VOID    reset(VOID);
    VOID    reset(FFT_DIR dir, BANK bank);
    COUNT   get_index(LWORD len, FFT_DIR);
    COUNT   create_index(LWORD len, FFT_DIR);
    COUNT   search_len(LWORD len, FFT_DIR);

/*
    static  LWORD verifyLen( LWORD len, LWORD &log2_len );
    static  LWORD get_log_2_len( LWORD len, LWORD &log2_len );
*/
};

class RFFTWManager
{
private:
    rfftw_plan _forward_plan_arr[FFTW_MANAGER_ARR_LEN];
    rfftw_plan _inverse_plan_arr[FFTW_MANAGER_ARR_LEN];
    LENGTH_INFO  _len_info[MAX_RFFT_DIR];
public:
    RFFTWManager();
   ~RFFTWManager();

    LWORD   forwardFFT( LWORD length, fftw_real *in_arr, fftw_real *out_arr = NULL );
    LWORD   inverseFFT( LWORD length, fftw_real *in_arr, fftw_real *out_arr = NULL );
    VOID    reset(VOID);
    VOID    reset(RFFT_DIR dir, BANK bank);
    COUNT   get_index(LWORD len, RFFT_DIR);
    COUNT   create_index(LWORD len, RFFT_DIR);
    COUNT   search_len(LWORD len, RFFT_DIR);
/*
    static  LWORD verifyLen( LWORD len, LWORD &log2_len );
    static  LWORD get_log_2_len( LWORD len, LWORD &log2_len );
*/
};

extern    FFTWManager     CmplxFFT;
extern    RFFTWManager    RealFFT;

NS_END

#endif
