/*******************************************************************************
 *             Copyright 2000, LTX Corporation, Westwood, MA
 *
 * Author: Dang Hai Nguyen
 * complex_math.c  --  
 * 
 *******************************************************************************
 */

#include "rfmp_complex_math.hxx"

#define MAX_ERR_TERM_DIM 12
#define COMPLEX_DIM      2
#define MAX_S_DIM1       2
#define MAX_S_DIM2       2
#define MAGN             0
#define PHAS             1

typedef enum
    {
    EDF            = RFMP_12_DF,
    ERF            = RFMP_12_RF,
    ESF            = RFMP_12_SF,
    E30_l          = RFMP_12_XF,
    ELF            = RFMP_12_LF,
    ETF            = RFMP_12_TF,
    EDR            = RFMP_12_DR,
    ERR            = RFMP_12_RR,
    ESR            = RFMP_12_SR,
    E03_l          = RFMP_12_XR,
    ELR            = RFMP_12_LR,
    ETR            = RFMP_12_TR
    }E_CONST;
        
VOID Ideal_thru (FLOAT s_thru_ideal [2][2][2], LWORD &sts);
VOID S2t_mat(FLOAT S2t_mat_out [2][2][2], FLOAT in1 [2][2][2], LWORD &sts);
VOID Cmat_mul(FLOAT Cmat_mul_out [2][2][2], FLOAT in1 [2][2][2], FLOAT in2 [2][2][2], LWORD &sts);
VOID T2s_mat(FLOAT T2s_mat_out [2][2][2], FLOAT in1 [2][2][2], LWORD &sts);
VOID C2p_mat(FLOAT C2p_mat_out [2][2][2], FLOAT in1 [2][2][2], LWORD &sts);
VOID P2c_mat(FLOAT P2c_mat_out [2][2][2], FLOAT in1 [2][2][2], LWORD &sts);
VOID Cdet_mat(FLOAT Cdet_mat_out [2], FLOAT in1 [2][2][2], LWORD &sts);
VOID C2p_vectors (FLOAT C2p_vectors_out[12][2], FLOAT terms_in_c [12][2], LWORD &sts);
VOID Sp_linear_to_log (FLOAT Sp_linear_to_log_out [2][2][2], FLOAT i [2][2][2], LWORD &sts);
VOID Calculate_raw_meas_data (FLOAT Calculate_raw_meas_data_out [2][2][2],
                              FLOAT S_thru_cart [2][2][2], FLOAT terms_cart [12][2], LWORD &sts);
VOID S_math (FLOAT S_math_out [2][2][2], FLOAT sm [2][2][2], FLOAT e [12][2], LWORD &sts);
VOID Cmat_inv(FLOAT Cmat_inv_out [2][2][2], FLOAT in1 [2][2][2], LWORD &sts);
VOID De_embed_dut_parameter (FLOAT De_embed_dut_parameter_out [2][2][2], FLOAT s_meas_ltx [2][2][2],
                             FLOAT t_ptd_inv [2][2][2], FLOAT t_pfd_inv [2][2][2], LWORD &sts);

/*-h- LWORD complex_to_mag_phase ( FLOAT cmplx[NUM_RFMP_COMPLEX_NUM], RFMP_ANGLE_UNITS units, FLOAT *mag, FLOAT *phase ) 
 * 
 *       cmplx[NUM_RFMP_COMPLEX_NUM] - complex number
 *       units                      - Angle units
 *       *mag                       - out magnitude
 *       *phase                     - out phase
 *  Converts complex numbers to magnitude and phase
 */
LWORD complex_to_mag_phase ( FLOAT cmplx[NUM_RFMP_COMPLEX_NUM],
                             RFMP_ANGLE_UNITS units, FLOAT *mag, FLOAT *phase )
    {
    LWORD sts = STS_OK;
    FLOAT real = cmplx[RFMP_REAL_NUM];
    FLOAT imag = cmplx[RFMP_IMAG_NUM];
    FLOAT loc_phase;
    *mag = sqrt ( (real * real) + (imag * imag) );
    loc_phase = (FLOAT) atan2 ( imag, real );
    if ( RFMP_DEGREE == units ) *phase = (180 * loc_phase) / RFMP_PI ;
    else                       *phase = loc_phase;
    return sts;
    }


/*-h- LWORD complex_add ( FLOAT *addend1, FLOAT *addend2, FLOAT *ans ) 
 * 
 *  Adds two complex (vector) quantities
 */
LWORD complex_add ( FLOAT *addend1, FLOAT *addend2, FLOAT *ans )
    {
    LWORD sts = STS_OK;
    
    ans[0] = addend1[0] + addend2[0];
    ans[1] = addend1[1] + addend2[1];

    return sts;
    }
    
/*-h-  LWORD complex_subtract ( FLOAT *minuend, FLOAT *subtrahend, FLOAT *ans ) 
 * 
 *       *minuend    - Number to subtract from
 *       *subtrahend - Number to subtract
 *       *ans        - The answer
 */
LWORD complex_subtract ( FLOAT *minuend, FLOAT *subtrahend, FLOAT *ans )
    {
    LWORD sts = STS_OK;
    
    ans[0] = minuend[0] - subtrahend[0];
    ans[1] = minuend[1] - subtrahend[1];

    return sts;
    }
    
/*-h-  LWORD complex_multiply ( FLOAT *factor1, FLOAT *factor2, FLOAT *ans ) 
 * 
 *       *factor1 - factor number 1
 *       *factor2 - factor number 2
 *       *ans   - answer
 * Returns the complex multiplication in the form ans[0] = real, ans[1] = imag
 */
LWORD complex_multiply ( FLOAT *factor1, FLOAT *factor2, FLOAT *ans )
    {
    LWORD sts = STS_OK;
    
    ans[0] = ( (factor1[0] * factor2[0]) - (factor1[1] * factor2[1]) );
    ans[1] = ( (factor1[0] * factor2[1]) + (factor1[1] * factor2[0]) );

    return sts;
    }

/*-h-  LWORD complex_divide ( FLOAT *numer, FLOAT *denom, FLOAT *ans ) 
 * 
 *       *numer - numerator 
 *       *denom - denominator
 *       *ans   - answer
 * Returns the complex division in the form ans[0] = real, ans[1] = imag
 */
LWORD complex_divide ( FLOAT *numer, FLOAT *denom, FLOAT *ans )
    {
    LWORD sts = STS_OK;
    FLOAT com_denom = (denom[0] * denom[0]) + (denom[1] * denom[1]);
    
    if ( 0.0 == com_denom ) ;
    else
        {
        ans[0] = (numer[0] * denom[0] + numer[1] * denom[1]) / com_denom;
        ans[1] = (numer[1] * denom[0] - numer[0] * denom[1]) / com_denom;
        }
    return sts;
    }

VOID f_cartesian_to_polar(FLOAT  *cart, FLOAT  *polar)
    {                                                
    polar[0] = sqrt ( (cart[0] * cart[0]) + (cart[1] * cart[1]) );
    polar[1] = (FLOAT) atan2 ( cart[1], cart[0] );
    }                                                
                                                     
VOID d_cartesian_to_polar(DOUBLE *cart, DOUBLE *polar)
    {                                                
    polar[0] = sqrt ( (cart[0] * cart[0]) + (cart[1] * cart[1]) );
    polar[1] = atan2 ( cart[1], cart[0] );
    }                                                
                                                     
VOID f_polar_to_cartesian(FLOAT  *polar, FLOAT  *cart)
    {
    cart[0] = polar[0] * (FLOAT)cos( polar[1] );
    cart[1] = polar[0] * (FLOAT)sin( polar[1] );
    }                                                
                                                     
VOID d_polar_to_cartesian(DOUBLE *polar, DOUBLE *cart)
    {
    cart[0] = polar[0] * cos( polar[1] );
    cart[1] = polar[0] * sin( polar[1] );
    }


/***********************************************************************************************************/

/* determine ideal thru polar or cartesian. */
VOID Ideal_thru (FLOAT s_thru_ideal [2][2][2], LWORD &sts)
    {
    if (STS_OK == sts)
        {
        s_thru_ideal[0][0][0] = 0.0;
        s_thru_ideal[0][0][1] = 0.0;
        s_thru_ideal[0][1][0] = 1.0;
        s_thru_ideal[0][1][1] = 0.0;
        s_thru_ideal[1][0][0] = 1.0;
        s_thru_ideal[1][0][1] = 0.0;
        s_thru_ideal[1][1][0] = 0.0;
        s_thru_ideal[1][1][1] = 0.0;
        }
    }

/* An original driver function */
LWORD Modify_three_error_terms (FLOAT three_terms_out [NUM_RFMP_E_TERMS_03][2],
                                FLOAT three_terms_in [NUM_RFMP_E_TERMS_03][2],
                                FLOAT s_ptd [2][2][2])
    {
    LWORD    sts = STS_OK;
    FLOAT    temp1[2], temp2[2]; 

    FLOAT    one  [2];
    FLOAT    var1 [2];

    FLOAT    edf_new  [2];
    FLOAT    erf_new  [2];
    FLOAT    esf_new  [2];
    FLOAT    edf      [2];
    FLOAT    erf      [2];
    FLOAT    esf      [2];
    FLOAT    erf_ptd  [2];

    /* forward */
    edf [0] = three_terms_in  [RFMP_03_EDF][0];
    edf [1] = three_terms_in  [RFMP_03_EDF][1];
                                       
    erf [0] = three_terms_in  [RFMP_03_ERF][0];
    erf [1] = three_terms_in  [RFMP_03_ERF][1];
                                       
    esf [0] = three_terms_in  [RFMP_03_ESF][0];
    esf [1] = three_terms_in  [RFMP_03_ESF][1];

    DEBUG_(printf ("Oneport correction:\n"));
    DEBUG_(printf ("EDF in = ( %f , %f )\n", three_terms_in [RFMP_03_EDF][0], three_terms_in [RFMP_03_EDF][1] ) );
    DEBUG_(printf ("ERF in = ( %f , %f )\n", three_terms_in [RFMP_03_ERF][0], three_terms_in [RFMP_03_ERF][1] ) );
    DEBUG_(printf ("ESF in = ( %f , %f )\n", three_terms_in [RFMP_03_ESF][0], three_terms_in [RFMP_03_ESF][1] ) );

    one[0] = 1.0;
    one[1] = 0.0;
    
    /***************************************************************************/     
    /* var1    = complex_subtract(one, complex_multiply(esf, s_ptd[0,0])); */
    if (STS_OK == sts)  sts = complex_multiply(esf, s_ptd[0][0], temp1);
    if (STS_OK == sts)  sts = complex_subtract(one, temp1, var1);

    /* edf_new = complex_add (edf, complex_divide( complex_multiply(erf, s_ptd[0,0]), var1) ); */
    if (STS_OK == sts)  sts = complex_multiply(erf, s_ptd[0][0], temp1);
    if (STS_OK == sts)  sts = complex_divide(temp1, var1, temp2);
    if (STS_OK == sts)  sts = complex_add(edf, temp2, edf_new);       /* term 1 */
   
    /***************************************************************************/
    /* erf_ptd = complex_multiply(s_ptd[1,0], s_ptd[0,1]); */
    if (STS_OK == sts)  sts = complex_multiply(s_ptd[1][0], s_ptd[0][1], erf_ptd);

    /* esf_new = complex_add (s_ptd[1,1], complex_divide( complex_multiply(erf_ptd, esf), var1 ) ); */
    if (STS_OK == sts)  sts = complex_multiply(erf_ptd, esf, temp1);
    if (STS_OK == sts)  sts = complex_divide(temp1, var1, temp2);
    if (STS_OK == sts)  sts = complex_add (s_ptd[1][1], temp2, esf_new);  /* term 3 */
   
    /***************************************************************************/
    /* erf_new = complex_divide( complex_multiply(erf , erf_ptd), complex_multiply(var1, var1) ); */
    if (STS_OK == sts)  sts = complex_multiply(erf , erf_ptd, temp1);
    if (STS_OK == sts)  sts = complex_multiply(var1, var1, temp2);
    if (STS_OK == sts)  sts = complex_divide(temp1, temp2, erf_new);         /* term 2 */

    if (STS_OK == sts)
        {
        three_terms_out [RFMP_03_EDF]  [0] = edf_new[0];
        three_terms_out [RFMP_03_EDF]  [1] = edf_new[1];
                                                
        three_terms_out [RFMP_03_ERF]  [0] = erf_new[0];
        three_terms_out [RFMP_03_ERF]  [1] = erf_new[1];
                                                
        three_terms_out [RFMP_03_ESF]  [0] = esf_new[0];
        three_terms_out [RFMP_03_ESF]  [1] = esf_new[1];
        }
    
    DEBUG_(printf ("EDF out = ( %f , %f )\n", three_terms_out [RFMP_03_EDF][0], three_terms_out [RFMP_03_EDF][1] ) );
    DEBUG_(printf ("ERF out = ( %f , %f )\n", three_terms_out [RFMP_03_ERF][0], three_terms_out [RFMP_03_ERF][1] ) );
    DEBUG_(printf ("ESF out = ( %f , %f )\n", three_terms_out [RFMP_03_ESF][0], three_terms_out [RFMP_03_ESF][1] ) );

    return sts;
    }

/*************************************************************************************************************/
LWORD Modify_twelve_error_terms (FLOAT twelve_terms_out [12][2], FLOAT twelve_terms_in [12][2],
                                 FLOAT s_ptd [2][2][2], FLOAT s_thru [2][2][2],
                                 FLOAT s_pfd [2][2][2] )  
    {
    /* all input terms in cartesian format */
    LWORD    sts = STS_OK;
    FLOAT    temp11[2][2][2], temp12[2][2][2], temp13[2][2][2];
    FLOAT    temp1[2], temp2[2], temp3[2];

    FLOAT    one  [2];
    FLOAT    var1 [2];
    FLOAT    var2 [2];
    FLOAT    x    [2];

    FLOAT    edf_new  [2];
    FLOAT    erf_new  [2];
    FLOAT    esf_new  [2];

    FLOAT    edr_new  [2];
    FLOAT    err_new  [2];
    FLOAT    esr_new  [2];

    FLOAT    elf_new  [2];
    FLOAT    elr_new  [2];

    FLOAT    edf  [2];
    FLOAT    erf  [2];
    FLOAT    esf  [2];
    FLOAT    elf  [2];
    FLOAT    etf  [2];

    FLOAT    edr  [2];
    FLOAT    err  [2];
    FLOAT    esr  [2];
    FLOAT    elr  [2];
    FLOAT    etr  [2];

    FLOAT    etf_new  [2];
    FLOAT    etr_new  [2];
  
    FLOAT    erf_ptd  [2];
    FLOAT    erf_pfd  [2];

    FLOAT    combined_ptd_thru_pfd     [2][2][2];

    FLOAT    s_comb               [2][2][2];
    FLOAT    s_comb_pol           [2][2][2];

    FLOAT    var3                 [2][2][2];

    FLOAT    s_pfd_prime          [2][2][2];
    FLOAT    s_ptd_prime          [2][2][2];

    FLOAT    erf_ptd_prime        [2];
    FLOAT    erf_pfd_prime        [2];
    FLOAT    storage              [2][2][2];
    FLOAT    ltx_thru             [2][2][2];

    one[0] = 1.0;
    one[1] = 0.0;
   
    /* storage  = s_thru; */
    memcpy ( storage, s_thru, 2*2*2*sizeof(FLOAT) ); 
    
    Ideal_thru(temp11,sts);
    P2c_mat(ltx_thru, temp11, sts);
    
    /* forward */
    edf [0] = twelve_terms_in  [EDF][0];
    edf [1] = twelve_terms_in  [EDF][1];
                                       
    erf [0] = twelve_terms_in  [ERF][0];
    erf [1] = twelve_terms_in  [ERF][1];
                                       
    esf [0] = twelve_terms_in  [ESF][0];
    esf [1] = twelve_terms_in  [ESF][1];
                                       
    elf [0] = twelve_terms_in  [ELF][0];
    elf [1] = twelve_terms_in  [ELF][1];
                                       
    etf [0] = twelve_terms_in  [ETF][0];
    etf [1] = twelve_terms_in  [ETF][1];
   
    /***************************************************************************/     
    /* var1    = complex_subtract(one, complex_multiply(esf, s_ptd[0,0])); */
    if (STS_OK == sts)  sts = complex_multiply(esf, s_ptd[0][0], temp1);
    if (STS_OK == sts)  sts = complex_subtract(one, temp1, var1);

    /* edf_new = complex_add (edf, complex_divide( complex_multiply(erf, s_ptd[0,0]), var1) ); */
    if (STS_OK == sts)  sts = complex_multiply(erf, s_ptd[0][0], temp1);
    if (STS_OK == sts)  sts = complex_divide(temp1, var1, temp2);
    if (STS_OK == sts)  sts = complex_add(edf, temp2, edf_new);       /* term 1 */
   
    /***************************************************************************/
    /* erf_ptd = complex_multiply(s_ptd[1,0], s_ptd[0,1]); */
    if (STS_OK == sts)  sts = complex_multiply(s_ptd[1][0], s_ptd[0][1], erf_ptd);
    /* erf_pfd = complex_multiply(s_pfd[1,0], s_pfd[0,1]); */
    if (STS_OK == sts)  sts = complex_multiply(s_pfd[1][0], s_pfd[0][1], erf_pfd);

    /* esf_new = complex_add (s_ptd[1,1], complex_divide( complex_multiply(erf_ptd, esf), var1 ) ); */
    if (STS_OK == sts)  sts = complex_multiply(erf_ptd, esf, temp1);
    if (STS_OK == sts)  sts = complex_divide(temp1, var1, temp2);
    if (STS_OK == sts)  sts = complex_add (s_ptd[1][1], temp2, esf_new);  /* term 3 */
   
    /***************************************************************************/
    /* erf_new = complex_divide( complex_multiply(erf , erf_ptd), complex_multiply(var1, var1) ); */
    if (STS_OK == sts)  sts = complex_multiply(erf , erf_ptd, temp1);
    if (STS_OK == sts)  sts = complex_multiply(var1, var1, temp2);
    if (STS_OK == sts)  sts = complex_divide(temp1, temp2, erf_new);         /* term 2 */
   
    /***************************************************************************/
    /* s_ptd_prime = T2s_mat( Cmat_mul( S2t_mat(s_ptd), S2t_mat(s_thru))); */
    if (STS_OK == sts)
        {
        S2t_mat(temp11,s_ptd,sts);
        S2t_mat(temp12,s_thru,sts);
        Cmat_mul(temp13,temp11, temp12,sts);
        T2s_mat(s_ptd_prime,temp13,sts);    /* cartesian.*/
        }
    /* s_pfd_prime = T2s_mat( Cmat_mul( S2t_mat(s_thru), S2t_mat(s_pfd))); */
    if (STS_OK == sts)
        {
        S2t_mat(temp11,s_thru,sts);
        S2t_mat(temp12,s_pfd,sts);
        Cmat_mul(temp13,temp11, temp12,sts);
        T2s_mat(s_pfd_prime,temp13,sts);    /* cartesian.*/
        }
    /* erf_ptd_prime = complex_multiply(s_ptd_prime[1,0], s_ptd_prime[0,1]); */
    if (STS_OK == sts)  sts = complex_multiply(s_ptd_prime[1][0], s_ptd_prime[0][1], erf_ptd_prime);
    /* erf_pfd_prime = complex_multiply(s_pfd_prime[1,0], s_pfd_prime[0,1]); */
    if (STS_OK == sts)  sts = complex_multiply(s_pfd_prime[1][0], s_pfd_prime[0][1], erf_pfd_prime);

    /* var2        = complex_subtract (one, complex_multiply(elf, s_pfd_prime[1,1]));*/
    if (STS_OK == sts)  sts = complex_multiply(elf, s_pfd_prime[1][1], temp1);
    if (STS_OK == sts)  sts = complex_subtract (one, temp1, var2);
    /* elf_new     = complex_add (s_pfd_prime[0,0], complex_divide( complex_multiply(erf_pfd_prime, elf), var2 ) );*/
    if (STS_OK == sts)  sts = complex_multiply(erf_pfd_prime, elf, temp1);
    if (STS_OK == sts)  sts = complex_divide(temp1, var2, temp2);
    if (STS_OK == sts)  sts = complex_add (s_pfd_prime[0][0], temp2, elf_new);    /* term 5.*/
   
    /***************************************************************************/
    /* var3 = Cmat_mul( S2t_mat(s_ptd) , S2t_mat(s_thru) ); */
    if (STS_OK == sts)
        {
        S2t_mat(temp11,s_ptd,sts);
        S2t_mat(temp12,s_thru,sts);
        Cmat_mul( var3, temp11, temp12, sts );
        }
    /* combined_ptd_thru_pfd = T2s_mat( Cmat_mul( var3,   S2t_mat(s_pfd) ) ); */
    if (STS_OK == sts)
        {
        S2t_mat(temp11,s_pfd,sts);
        Cmat_mul(temp12,var3,temp11,sts);
        T2s_mat( combined_ptd_thru_pfd, temp12, sts );
        }
    if (STS_OK == sts)  memcpy ( s_comb, combined_ptd_thru_pfd, 2*2*2*sizeof(FLOAT) );
    if (STS_OK == sts)  C2p_mat(s_comb_pol, combined_ptd_thru_pfd, sts);
   
    /***************************************************************************/
   
    /* var1     = complex_subtract( one,  complex_add ( complex_multiply(esf_new, ltx_thru[0,0]) , complex_multiply (elf_new, ltx_thru[1,1]) ) );*/
    if (STS_OK == sts)  sts = complex_multiply(esf_new, ltx_thru[0][0], temp1);
    if (STS_OK == sts)  sts = complex_multiply(elf_new, ltx_thru[1][1], temp2);
    if (STS_OK == sts)  sts = complex_add(temp1, temp2, temp3);
    if (STS_OK == sts)  sts = complex_subtract(one, temp3, var1);
    /* var2     = complex_add( var1, complex_multiply ( complex_multiply (esf_new, elf_new) , Cdet_mat(ltx_thru) ) ); */
    if (STS_OK == sts)  sts = complex_multiply(esf_new, elf_new, temp1);
    if (STS_OK == sts)  Cdet_mat(temp2, ltx_thru,sts);
    if (STS_OK == sts)  sts = complex_multiply(temp1, temp2, temp3);
    if (STS_OK == sts)  sts = complex_add(var1, temp3, var2);
    /* var1     = complex_multiply( var2, complex_multiply ( etf , s_comb[1,0]) );*/
    if (STS_OK == sts)  sts = complex_multiply (etf, s_comb[1][0], temp1);
    if (STS_OK == sts)  sts = complex_multiply(var2, temp1, var1);

    /* x       = complex_subtract( one,  complex_add ( complex_multiply(esf, s_comb[0,0]) , complex_multiply(elf, s_comb[1,1]) ) );*/
    if (STS_OK == sts)  sts = complex_multiply(esf, s_comb[0][0], temp1);
    if (STS_OK == sts)  sts = complex_multiply(elf, s_comb[1][1], temp2);
    if (STS_OK == sts)  sts = complex_add(temp1, temp2, temp3);
    if (STS_OK == sts)  sts = complex_subtract(one, temp3, x);
    /* var2    = complex_multiply( complex_add( x, complex_multiply ( complex_multiply (esf, elf) , Cdet_mat(s_comb) ) ), ltx_thru[1,0] );*/
    if (STS_OK == sts)  sts = complex_multiply(esf, elf, temp1);
    if (STS_OK == sts)  Cdet_mat(temp2, s_comb,sts);
    if (STS_OK == sts)  sts = complex_multiply(temp1, temp2, temp3);
    if (STS_OK == sts)  sts = complex_add(x, temp3, temp1);
    if (STS_OK == sts)  sts = complex_multiply(temp1, ltx_thru[1][0], var2);
   
    /* etf_new = complex_divide (var1,var2); */
    if (STS_OK == sts)  sts = complex_divide (var1,var2,etf_new);                                             /* term 6 */
   
    /***************************************************************************/
   
    /* reverse */
    edr [0] = twelve_terms_in  [EDR][0];
    edr [1] = twelve_terms_in  [EDR][1];
                                       
    err [0] = twelve_terms_in  [ERR][0];
    err [1] = twelve_terms_in  [ERR][1];
                                       
    esr [0] = twelve_terms_in  [ESR][0];
    esr [1] = twelve_terms_in  [ESR][1];
                                       
    elr [0] = twelve_terms_in  [ELR][0];
    elr [1] = twelve_terms_in  [ELR][1];
                                       
    etr [0] = twelve_terms_in  [ETR][0];
    etr [1] = twelve_terms_in  [ETR][1];

    /* var1    = complex_subtract(one, complex_multiply(esr, s_pfd[1,1])); */
    if (STS_OK == sts)  sts = complex_multiply(esr, s_pfd[1][1], temp1);
    if (STS_OK == sts)  sts = complex_subtract(one, temp1, var1);

    /* edr_new = complex_add (edr, complex_divide( complex_multiply(err, s_pfd[1,1]), var1) ); */
    if (STS_OK == sts)  sts = complex_multiply(err, s_pfd[1][1], temp1);
    if (STS_OK == sts)  sts = complex_divide(temp1, var1, temp2);
    if (STS_OK == sts)  sts = complex_add (edr, temp2, edr_new );                    /* term 7 */

    /***************************************************************************/
    /* erf_ptd = complex_multiply(s_ptd[1,0], s_ptd[0,1]); */
    if (STS_OK == sts)  sts = complex_multiply(s_ptd[1][0], s_ptd[0][1], erf_ptd);

    /* erf_pfd = complex_multiply(s_pfd[1,0], s_pfd[0,1]); */
    if (STS_OK == sts)  sts = complex_multiply(s_pfd[1][0], s_pfd[0][1], erf_pfd);

    /***************************************************************************/
    /* esr_new = complex_add (s_pfd[0,0], complex_divide( complex_multiply(erf_pfd, esr), var1 ) ); */
    if (STS_OK == sts)  sts = complex_multiply(erf_pfd, esr, temp1);
    if (STS_OK == sts)  sts = complex_divide(temp1, var1, temp2);
    if (STS_OK == sts)  sts = complex_add(s_pfd[0][0], temp2, esr_new);               /* term 9 */
   
    /***************************************************************************/
    /* err_new = complex_divide( complex_multiply(err , erf_pfd), complex_multiply(var1, var1) ); */
    if (STS_OK == sts)  sts = complex_multiply(err, erf_pfd, temp1);
    if (STS_OK == sts)  sts = complex_multiply(var1, var1, temp2);
    if (STS_OK == sts)  sts = complex_divide(temp1, temp2, err_new);                      /* term 8 */
   
    /***************************************************************************/
    /* var2    = complex_subtract(one, complex_multiply(elr, s_ptd_prime[0,0]));*/
    if (STS_OK == sts)  sts = complex_multiply(elr, s_ptd_prime[0][0], temp1);
    if (STS_OK == sts)  sts = complex_subtract(one, temp1, var2);
    /* elr_new = complex_add (s_ptd_prime[1,1], complex_divide( complex_multiply(erf_ptd_prime, elr), var2 ) );*/
    if (STS_OK == sts)  sts = complex_multiply(erf_ptd_prime, elr, temp1);
    if (STS_OK == sts)  sts = complex_divide(temp1, var2, temp2);
    if (STS_OK == sts)  sts = complex_add(s_ptd_prime[1][1], temp2, elr_new);   /* term 11.*/
   
    /***************************************************************************/
    /* var1     = complex_subtract( one,  complex_add ( complex_multiply(esr_new, ltx_thru[1,1]) , complex_multiply (elr_new, ltx_thru[0,0]) ) );*/
    if (STS_OK == sts)  sts = complex_multiply(esr_new, ltx_thru[1][1], temp1);
    if (STS_OK == sts)  sts = complex_multiply(elr_new, ltx_thru[0][0], temp2);
    if (STS_OK == sts)  sts = complex_add(temp1, temp2, temp3);
    if (STS_OK == sts)  sts = complex_subtract(one, temp3, var1);
    /* x        = complex_add( var1, complex_multiply ( complex_multiply (esr_new, elr_new) , Cdet_mat(ltx_thru) ) ); */
    if (STS_OK == sts)  sts = complex_multiply(esr_new, elr_new, temp1);
    if (STS_OK == sts)  Cdet_mat(temp2,ltx_thru,sts);
    if (STS_OK == sts)  sts = complex_multiply(temp1, temp2, temp3);
    if (STS_OK == sts)  sts = complex_add(var1, temp3, x);
    /* var1     = complex_multiply( x   , complex_multiply ( etr , s_comb[0,1]) );*/
    if (STS_OK == sts)  sts = complex_multiply (etr, s_comb[0][1], temp1);
    if (STS_OK == sts)  sts = complex_multiply(x, temp1, var1);

    /* x       = complex_subtract( one,  complex_add ( complex_multiply(esr, s_comb[1,1]) , complex_multiply(elr, s_comb[0,0]) ) );*/
    if (STS_OK == sts)  sts = complex_multiply(esr, s_comb[1][1], temp1);
    if (STS_OK == sts)  sts = complex_multiply(elr, s_comb[0][0], temp2);
    if (STS_OK == sts)  sts = complex_add(temp1, temp2, temp3);
    if (STS_OK == sts)  sts = complex_subtract(one, temp3, x);
    /* var2    = complex_multiply( complex_add(x, complex_multiply ( complex_multiply (esr, elr) , Cdet_mat(s_comb) ) ), ltx_thru[0,1] );*/
    if (STS_OK == sts)  sts = complex_multiply(esr, elr, temp1);
    if (STS_OK == sts)  Cdet_mat(temp2,s_comb,sts);
    if (STS_OK == sts)  sts = complex_multiply(temp1, temp2, temp3);
    if (STS_OK == sts)  sts = complex_add(x, temp3, temp1);
    if (STS_OK == sts)  sts = complex_multiply(temp1, ltx_thru[0][1], var2);

    /* etr_new = complex_divide (var1,var2); */
    if (STS_OK == sts)  sts = complex_divide (var1,var2, etr_new);                              /* term 12 */

    /***************************************************************************/
    if (STS_OK == sts)
        {
        twelve_terms_out [EDF]  [0] = edf_new[0];
        twelve_terms_out [EDF]  [1] = edf_new[1];
                                                
        twelve_terms_out [ERF]  [0] = erf_new[0];
        twelve_terms_out [ERF]  [1] = erf_new[1];
                                                
        twelve_terms_out [ESF]  [0] = esf_new[0];
        twelve_terms_out [ESF]  [1] = esf_new[1];
                                                
        twelve_terms_out [E30_l][0] = twelve_terms_in [E30_l][0];
        twelve_terms_out [E30_l][1] = twelve_terms_in [E30_l][1];
                                                
        twelve_terms_out [ELF]  [0] = elf_new[0];
        twelve_terms_out [ELF]  [1] = elf_new[1];

        twelve_terms_out [ETF]  [0] = etf_new[0];
        twelve_terms_out [ETF]  [1] = etf_new[1];
                                                
        twelve_terms_out [EDR]  [0] = edr_new[0];
        twelve_terms_out [EDR]  [1] = edr_new[1];
                                                
        twelve_terms_out [ERR]  [0] = err_new[0];
        twelve_terms_out [ERR]  [1] = err_new[1];
                                                
        twelve_terms_out [ESR]  [0] = esr_new[0];
        twelve_terms_out [ESR]  [1] = esr_new[1];
                                                
        twelve_terms_out [E03_l][0] = twelve_terms_in [E03_l][0];
        twelve_terms_out [E03_l][1] = twelve_terms_in [E03_l][1];

        twelve_terms_out [ELR]  [0] = elr_new[0];
        twelve_terms_out [ELR]  [1] = elr_new[1];
                                                
        twelve_terms_out [ETR]  [0] = etr_new[0];
        twelve_terms_out [ETR]  [1] = etr_new[1];
        }                                       

    
#ifdef DONT_KNOW_WHAT_THIS_IS
    /* out_terms_pol = C2p_vectors (twelve_terms_out); */
    /* in_terms_pol  = C2p_vectors (twelve_terms_in);  */
    if (STS_OK == sts)  C2p_vectors (out_terms_pol, twelve_terms_out, sts);
    if (STS_OK == sts)  C2p_vectors (in_terms_pol, twelve_terms_in, sts);
    
    if false
        {
        Ideal_thru(temp11,sts);
        s_dut     = temp11;                   /*  polar */
   
        s_dut     = combined_ptd_thru_pfd;    /* s_thru */
        s_dut     = s_ptd;
        s_dut     = s_thru;
        s_dut     = s_pfd;
    
        s_dut     = s_thru;

        /* s_dut_log = Sp_linear_to_log (C2p_mat(s_dut)); */
        C2p_mat(temp11, s_dut, sts);
        Sp_linear_to_log (s_dut_log, temp11, sts);
   
        /* t_meas    = Cmat_mul( Cmat_mul ( S2t_mat(s_ptd,sts), S2t_mat(s_dut,sts) ),S2t_mat(s_pfd,sts),sts );*/
        /* play_dut  = T2s_mat (t_meas,sts); */
        S2t_mat(temp11,s_ptd,sts);
        S2t_mat(temp12,s_dut,sts);
        Cmat_mul ( temp13, temp11, temp12, sts );
        S2t_mat(temp14,s_pfd,sts);
        Cmat_mul( t_meas, temp13, temp14, sts );
        T2s_mat (play_dut, t_meas, sts);

        /* s_meas_cart = Calculate_raw_meas_data ( play_dut, twelve_terms_in, sts);  */
        Calculate_raw_meas_data ( s_meas_cart, play_dut, twelve_terms_in, sts);  /* measured values.*/
   
        /* s_actual_1  = S_math (s_meas_cart, twelve_terms_out, sts); */
        S_math (s_actual_1, s_meas_cart, twelve_terms_out, sts);                    /* new cal plan.*/
            
        /* s_actual_2  = P2c_mat(Sp_log_to_linear( S_math (s_meas_cart, twelve_terms_in,sts),sts),sts);*/
        S_math (temp11,s_meas_cart, twelve_terms_in);
        Sp_log_to_linear(temp12,temp11,sts);        
        P2c_mat(s_actual_2,temp12,sts);
   
        /* var3        = Cmat_mul( Cmat_inv( S2t_mat(s_ptd,sts),sts), S2t_mat (s_actual_2,sts ),sts );*/
        /* s_actual_2  = Cmat_mul (var3, Cmat_inv ( S2t_mat(s_pfd,sts),sts ),sts );*/
        /* var3        = C2p_mat( T2s_mat (s_actual_2, sts), sts );*/
        /* s_actual_2  = Sp_linear_to_log (var3, sts);*/
        S2t_mat(temp11,s_ptd,sts);
        Cmat_inv(temp12,temp11,sts);
        S2t_mat (temp13,s_actual_2,sts);
        Cmat_mul( var3, temp12, temp13, sts );
        S2t_mat(temp11,s_pfd,sts);
        Cmat_inv ( temp12,temp11,sts );
        Cmat_mul ( s_actual_2, var3, temp12, sts );
        T2s_mat (temp11,s_actual_2, sts);
        C2p_mat( var3, temp11, sts );        
        Sp_linear_to_log (s_actual_2, var3, sts);
   
        if false                /* Cmat_inv (t_ptd, sts) and C_mat_inv (t_pfd, sts) --precompute t parameters.*/
            {
            stop_timer;
            start_timer;
            /* final_values  = T2s_mat ( Cmat_mul ( Cmat_mul( s_ptd,
             *                                              S2t_mat(play_dut,sts),sts ) , s_pfd, sts ), sts );  7.032ms.*/
            S2t_mat(temp11,play_dut,sts);
            Cmat_mul( temp12,s_ptd,temp11,sts );
            Cmat_mul ( temp13, temp12, s_pfd, sts )
            T2s_mat ( final_values, temp13, sts ); /* 7.032ms.*/
            /* S2t_mat ( final_values, play_dut, sts);  -- 2.048ms  */
            exec_time = stop_timer;
            }
   
        /* final_values =  Sp_linear_to_log(De_embed_dut_parameter (play_dut, Cmat_inv( S2t_mat(s_ptd,sts),sts), Cmat_inv( S2t_mat(s_pfd,sts),sts),sts );*/
        Cmat_inv( temp11,S2t_mat(s_ptd,sts);
        S2t_mat(temp12,s_pfd,sts);
        Cmat_inv( temp13,temp12,sts);
        De_embed_dut_parameter (temp14,play_dut, temp11,sts);
        Sp_linear_to_log(final_values, temp14, temp13,sts );
        }
#endif
    return sts;
    }
   
/*****************************************************************************************/

/* conversion of S parameters to T parameters 
 * This function converts a [2][2][2] S parameter array to [2][2][2] T parameter array
 * all input and output arrays are Cartesian format!.
 */
VOID S2t_mat(FLOAT S2t_mat_out[2][2][2], FLOAT in1 [2][2][2], LWORD &sts)
    {    
    FLOAT    det_S[2];
    FLOAT    in_copy[2];
    FLOAT    one[2];

    one[RFMP_REAL_NUM]=1.0;
    one[RFMP_IMAG_NUM]=0.0;                

    if (STS_OK == sts)  Cdet_mat (det_S, in1, sts);                /* cartesian determinant of s parameters.*/
    /* S2t_mat_out[0,0] = complex_divide(-1.0*det_S,    in1[1,0]); */
    if (STS_OK == sts)
        {
        det_S[0] = -1.0 * det_S[0];
        det_S[1] = -1.0 * det_S[1];
        sts = complex_divide(det_S,     in1[1][0], S2t_mat_out[0][0]);   /* T11 */
        }
    /* S2t_mat_out[0,1] = complex_divide(in1[0,0],      in1[1,0]); */
    if (STS_OK == sts)  sts = complex_divide(in1[0][0],      in1[1][0], S2t_mat_out[0][1]);   /* T12 */
    /* S2t_mat_out[1,0] = complex_divide(-1.0*in1[1,1], in1[1,0]); */
    if (STS_OK == sts)
        {
        /* in_copy takes the place of in1[1][1] */
        in_copy[0] = -1.0 * in1[1][1][0];
        in_copy[1] = -1.0 * in1[1][1][1];
        sts = complex_divide(in_copy, in1[1][0], S2t_mat_out[1][0]);   /* T21 */
        }
    /* S2t_mat_out[1,1] = complex_divide(one,           in1[1,0]); */
    if (STS_OK == sts)  sts = complex_divide(one,            in1[1][0], S2t_mat_out[1][1]);   /* T22 */
    }

/******************************************************************************************/

/* complex matrix multiply [2][2]*[2][2] complex
 * This function expects in1 and in2 in Cartesian format.and returns
 * the result in cartesian format
 * Example:
 *
 * |-- real     imag         real     imag   --|  |-- real     imag         real  imag   --|
 * |      in1[0][0]             in1[0][1]        |  |    in2[0][0]             in2[0][1]     --|
 * |                                           | *|                                      --|
 * |      in1[1][0]             in1[1][1]        |  |    in2[1][0]             in2[1][1]     --|
 * |--                                       --|  |--                                    --|
 */
VOID Cmat_mul(FLOAT Cmat_mul_out[2][2][2], FLOAT in1 [2][2][2], FLOAT in2 [2][2][2], LWORD &sts)
    {
    FLOAT    temp1[2], temp2[2];

    /* Cmat_mul_out[0,0] = complex_multiply(in1[0,0],in2[0,0])+complex_multiply(in1[0,1],in2[1,0]);*/
    if (STS_OK == sts)  sts = complex_multiply(in1[0][0],in2[0][0],temp1); 
    if (STS_OK == sts)  sts = complex_multiply(in1[0][1],in2[1][0],temp2);
    if (STS_OK == sts)  Cmat_mul_out[0][0][0] = temp1[0] + temp2[0];
    if (STS_OK == sts)  Cmat_mul_out[0][0][1] = temp1[1] + temp2[1];

    /* Cmat_mul_out[0,1] = complex_multiply(in1[0,0],in2[0,1])+complex_multiply(in1[0,1],in2[1,1]);*/
    if (STS_OK == sts)  sts = complex_multiply(in1[0][0],in2[0][1],temp1);
    if (STS_OK == sts)  sts = complex_multiply(in1[0][1],in2[1][1],temp2);
    if (STS_OK == sts)  Cmat_mul_out[0][1][0] = temp1[0] + temp2[0];
    if (STS_OK == sts)  Cmat_mul_out[0][1][1] = temp1[1] + temp2[1];

    /* Cmat_mul_out[1,0] = complex_multiply(in1[1,0],in2[0,0])+complex_multiply(in1[1,1],in2[1,0]);*/
    if (STS_OK == sts)  sts = complex_multiply(in1[1][0],in2[0][0],temp1); 
    if (STS_OK == sts)  sts = complex_multiply(in1[1][1],in2[1][0],temp2);
    if (STS_OK == sts)  Cmat_mul_out[1][0][0] = temp1[0] + temp2[0];
    if (STS_OK == sts)  Cmat_mul_out[1][0][1] = temp1[1] + temp2[1];

    /* Cmat_mul_out[1,1] = complex_multiply(in1[1,0],in2[0,1])+complex_multiply(in1[1,1],in2[1,1]);*/
    if (STS_OK == sts)  sts = complex_multiply(in1[1][0],in2[0][1],temp1); 
    if (STS_OK == sts)  sts = complex_multiply(in1[1][1],in2[1][1],temp2); 
    if (STS_OK == sts)  Cmat_mul_out[1][1][0] = temp1[0] + temp2[0];
    if (STS_OK == sts)  Cmat_mul_out[1][1][1] = temp1[1] + temp2[1];
    }

/*****************************************************************************************/

/* conversion of T parameters to S parameters
 * This function converts a [2][2][2] T parameter array to [2][2][2] S parameter array
 * format, all input and output arrays are Cartesian format!.
 */
VOID T2s_mat(FLOAT T2s_mat_out [2][2][2], FLOAT in1 [2][2][2], LWORD &sts)
    {
    FLOAT   one   [2];
    FLOAT   in_copy[2];
    FLOAT   temp1[2], temp2[2];
    
    one[RFMP_REAL_NUM]=1.0;
    one[RFMP_IMAG_NUM]=0.0;

    /* T2s_mat_out[1,0] = complex_divide(one,                             in1[1,1]); 
     * T2s_mat_out[0,0] = complex_multiply(in1[0,1],                          T2s_mat_out[1,0]);
     * T2s_mat_out[0,1] = complex_subtract(in1[0,0],complex_multiply(complex_multiply(in1[0,1],in1[1,0]), T2s_mat_out[1,0])); 
     * T2s_mat_out[1,1] = complex_multiply(-1.0*in1[1,0],                     T2s_mat_out[1,0]);  
     */
    if (STS_OK == sts)  sts = complex_divide(one, in1[1][1],T2s_mat_out[1][0]);  /* S21 */ 
    if (STS_OK == sts)  sts = complex_multiply(in1[0][1], T2s_mat_out[1][0],T2s_mat_out[0][0]);  /* S11 */
    if (STS_OK == sts)  sts = complex_multiply(in1[0][1],in1[1][0],temp1);    
    if (STS_OK == sts)  sts = complex_multiply(temp1,T2s_mat_out[1][0],temp2);               
    if (STS_OK == sts)  sts = complex_subtract(in1[0][0],temp2,T2s_mat_out[0][1]);       /* S12 */
    if (STS_OK == sts)
        {
        in_copy[0] = -1.0 * in1[1][0][0];
        in_copy[1] = -1.0 * in1[1][0][1];
        sts = complex_multiply(in_copy, T2s_mat_out[1][0],T2s_mat_out[1][1]);  /* S22 */
        }
    }

/*******************************************************************************************/

/* conversion of cartesian to polar for [2][2][2] array
 * This function converts a [2][2][2] array from Cartesian format to Polar
 * format, where phase is in degrees.
 */
VOID C2p_mat(FLOAT C2p_mat_out[2][2][2], FLOAT in1 [2][2][2], LWORD &sts)
    {

    if (STS_OK == sts)
        {
        f_cartesian_to_polar(in1[0][0], C2p_mat_out[0][0]);     /* polar  mag = C2p_mat_out[0][0][0] , phase = C2p_mat_out[0][0][1] */
        f_cartesian_to_polar(in1[0][1], C2p_mat_out[0][1]);
        f_cartesian_to_polar(in1[1][0], C2p_mat_out[1][0]);
        f_cartesian_to_polar(in1[1][1], C2p_mat_out[1][1]);

        /* Convert to degrees */
        C2p_mat_out[0][0][PHAS] *= 180/RFMP_PI;
        C2p_mat_out[0][1][PHAS] *= 180/RFMP_PI;
        C2p_mat_out[1][0][PHAS] *= 180/RFMP_PI;
        C2p_mat_out[1][1][PHAS] *= 180/RFMP_PI;
        }
        
    }

/*****************************************************************************************/

/* conversion of polar to cartesian for [2][2][2] array
 * This function converts a [2][2][2] array from Polar format (phase in degrees)
 * to Cartesian format.
 */
VOID P2c_mat(FLOAT P2c_mat_out [2][2][2], FLOAT in1 [2][2][2], LWORD &sts)
    {
    FLOAT in_copy[2][2][2];
    WORD  i,j;

    if (STS_OK != sts) return;

    for ( i = 0; i < 2; i++ )
        {
        for ( j = 0; j < 2; j++ )
            {
            in_copy[i][j][MAGN] = in1[i][j][MAGN];
            in_copy[i][j][PHAS] = in1[i][j][PHAS] * RFMP_PI/180;
            }
        }
        
    f_polar_to_cartesian(in_copy[0][0], P2c_mat_out[0][0]);      /* real= P2c_mat_out[0][0][0] , imaginary = P2c_mat_out[0][0][1] */
    f_polar_to_cartesian(in_copy[0][1], P2c_mat_out[0][1]);
    f_polar_to_cartesian(in_copy[1][0], P2c_mat_out[1][0]);
    f_polar_to_cartesian(in_copy[1][1], P2c_mat_out[1][1]);
    }
        
/***************************************************************************************/

/* complex determinant of [2][2][2] cartesian array
 * This function calculates the complex determinant of a [2][2][2] Cartesian 
 * array. and returns the determinant in cartesian format.
 */
VOID Cdet_mat(FLOAT Cdet_mat_out [2], FLOAT in1 [2][2][2], LWORD &sts)
    {
    FLOAT temp1[2];
    FLOAT temp2[2];
    
    /* Cdet_mat_out = complex_multiply(in1[0,0],in1[1,1])-complex_multiply(in1[1,0],in1[0,1]);*/
    if (STS_OK == sts)  sts = complex_multiply(in1[0][0],in1[1][1],temp1);
    if (STS_OK == sts)  sts = complex_multiply(in1[1][0],in1[0][1],temp2); 
    if (STS_OK == sts)
        {
        Cdet_mat_out[0] = temp1[0] - temp2[0];
        Cdet_mat_out[1] = temp1[1] - temp2[1];
        }
    }

/*************************************************************************************/

VOID C2p_vectors (FLOAT C2p_vectors_out [12][2], FLOAT terms_in_c [12][2], LWORD &sts)
    {
    WORD    in_size;
    WORD    i;
    FLOAT   local_var [2];

    if (STS_OK != sts) return;
                            
    in_size = MAX_ERR_TERM_DIM;    

    for (i = 0; i < in_size; i++ )
        {
        local_var[0]      = terms_in_c [i][0];
        local_var[1]      = terms_in_c [i][1];
        f_cartesian_to_polar(local_var, C2p_vectors_out[i]);
        C2p_vectors_out[i][PHAS] *= 180/RFMP_PI;
        }
    }

/**************************************************************************************/

/* this procedure converts linear s polar parameters to logarithmic form.
 */
VOID Sp_linear_to_log (FLOAT Sp_linear_to_log_out [2][2][2], FLOAT i [2][2][2], LWORD &sts)
    {

    if (STS_OK == sts)
        {
        Sp_linear_to_log_out[0][0][PHAS] = i[0][0][PHAS];
        Sp_linear_to_log_out[0][1][PHAS] = i[0][1][PHAS];
        Sp_linear_to_log_out[1][0][PHAS] = i[1][0][PHAS];
        Sp_linear_to_log_out[1][1][PHAS] = i[1][1][PHAS];
        Sp_linear_to_log_out[0][0][MAGN]=20.0*log10( i[0][0][MAGN]+(0.01E-9) );/*...+.01nv*/
        Sp_linear_to_log_out[0][1][MAGN]=20.0*log10( i[0][1][MAGN]+(0.01E-9) );/*...+.01nv*/
        Sp_linear_to_log_out[1][0][MAGN]=20.0*log10( i[1][0][MAGN]+(0.01E-9) );/*...+.01nv*/
        Sp_linear_to_log_out[1][1][MAGN]=20.0*log10( i[1][1][MAGN]+(0.01E-9) );/*...+.01nv*/
        }
        
    }

/**************************************************************************************/

/* S_meas_cart */
VOID Calculate_raw_meas_data (FLOAT Calculate_raw_meas_data_out [2][2][2],
                              FLOAT S_thru_cart [2][2][2], FLOAT terms_cart [12][2], LWORD &sts)
    {
    FLOAT    temp1[2], temp2[2], temp3[2];

    FLOAT   denom_f     [2];
    FLOAT   denom_r     [2];
    FLOAT   S_thru      [2][2][2];
    FLOAT   det_S_thru  [2];
    FLOAT   one         [2];
    FLOAT   var         [2];

    one [0] = 1.0;
    one [1] = 0.0;

    /***********************  Reverse engineer calibration equations. ********************/

    /* Determine measured vectors in cartesian format. */
    /* S_thru         = S_thru_cart; */
    memcpy ( S_thru, S_thru_cart, 2*2*2*sizeof(FLOAT) );     

    /* forward */
    /* var         = complex_subtract( complex_subtract( one,complex_multiply(terms_cart[ESF],S_thru[0,0])),complex_multiply( terms_cart[ELF],S_thru[1,1]));*/
    if (STS_OK == sts)  sts = complex_multiply(terms_cart[ESF],S_thru[0][0], temp1);
    if (STS_OK == sts)  sts = complex_subtract(one,temp1, temp2);
    if (STS_OK == sts)  sts = complex_multiply(terms_cart[ELF],S_thru[1][1], temp3);
    if (STS_OK == sts)  sts = complex_subtract(temp2, temp3, var);
    /* det_S_thru  = Cdet_mat(S_thru) */
    if (STS_OK == sts)  Cdet_mat(det_S_thru,S_thru,sts);
    /* denom_f     = complex_add (var, complex_multiply( det_S_thru, complex_multiply(terms_cart[ESF],terms_cart[ELF]) ) );*/
    if (STS_OK == sts)  sts = complex_multiply(terms_cart[ESF],terms_cart[ELF], temp1);
    if (STS_OK == sts)  sts = complex_multiply(det_S_thru, temp1, temp2);
    if (STS_OK == sts)  sts = complex_add(var, temp2, denom_f);

    /* var         = complex_divide( complex_subtract (S_thru[0,0], complex_multiply(terms_cart[ELF], det_S_thru)), denom_f);*/
    if (STS_OK == sts)  sts = complex_multiply(terms_cart[ELF], det_S_thru, temp1);
    if (STS_OK == sts)  sts = complex_subtract (S_thru[0][0], temp1, temp2);
    if (STS_OK == sts)  sts = complex_divide(temp2, denom_f, var);
    /* Calculate_raw_meas_data_out[0,0] = complex_add (terms_cart[EDF], complex_multiply(terms_cart[ERF], var) )*/
    if (STS_OK == sts)  sts = complex_multiply(terms_cart[ERF], var, temp1);
    if (STS_OK == sts)  sts = complex_add(terms_cart[EDF], temp1, Calculate_raw_meas_data_out[0][0]);
    /* Calculate_raw_meas_data_out[1,0] = complex_add (terms_cart[E30_l], complex_multiply(terms_cart[ETF], complex_divide(S_thru[1,0], denom_f) ) );*/
    if (STS_OK == sts)  sts = complex_divide(S_thru[1][0], denom_f, temp1);
    if (STS_OK == sts)  sts = complex_multiply(terms_cart[ETF], temp1, temp2);
    if (STS_OK == sts)  sts = complex_add(terms_cart[E30_l], temp2, Calculate_raw_meas_data_out[1][0]);

    /* reverse */
    /* var         = complex_subtract( complex_subtract( one, complex_multiply(terms_cart[ELR],S_thru[0,0]) ),complex_multiply( terms_cart[ESR],S_thru[1,1]));*/
    if (STS_OK == sts)  sts = complex_multiply(terms_cart[ELR],S_thru[0][0], temp1);
    if (STS_OK == sts)  sts = complex_subtract(one, temp1, temp2);
    if (STS_OK == sts)  sts = complex_multiply(terms_cart[ESR],S_thru[1][1], temp3);
    if (STS_OK == sts)  sts = complex_subtract(temp2,temp3, var);
    /* denom_r     = complex_add (var, complex_multiply( det_S_thru, complex_multiply(terms_cart[ESR], terms_cart[ELR]) ) );*/
    if (STS_OK == sts)  sts = complex_multiply(terms_cart[ESR], terms_cart[ELR], temp1);
    if (STS_OK == sts)  sts = complex_multiply(det_S_thru, temp1, temp2);
    if (STS_OK == sts)  sts = complex_add(var, temp2, denom_r);

    /* var         = complex_divide( complex_subtract (S_thru[1,1], complex_multiply(terms_cart[ELR], det_S_thru)), denom_r);*/
    if (STS_OK == sts)  sts = complex_multiply(terms_cart[ELR], det_S_thru, temp1);
    if (STS_OK == sts)  sts = complex_subtract(S_thru[1][1], temp1, temp2);
    if (STS_OK == sts)  sts = complex_divide(temp2, denom_r, var);
    /* Calculate_raw_meas_data_out[1,1] = complex_add (terms_cart[EDR], complex_multiply(terms_cart[ERR],var) );*/
    if (STS_OK == sts)  sts = complex_multiply(terms_cart[ERR],var, temp1);
    if (STS_OK == sts)  sts = complex_add(terms_cart[EDR], temp1, Calculate_raw_meas_data_out[1][1]);
    /* Calculate_raw_meas_data_out[0,1] = complex_add (terms_cart[E03_l], complex_multiply(terms_cart[ETR], complex_divide(S_thru[0,1], denom_r) ) );*/
    if (STS_OK == sts)  sts = complex_divide(S_thru[0][1], denom_r, temp1);
    if (STS_OK == sts)  sts = complex_multiply(terms_cart[ETR], temp1, temp2);
    if (STS_OK == sts)  sts = complex_add(terms_cart[E03_l], temp2, Calculate_raw_meas_data_out[0][1]);
    }
        
/*****************************************************************************************/

/* modified by ljl. April 19th 1997. : execution time reduced to 10.66ms from 14ms.
 * calculates calibrated S parameters from measured parameters and error terms
 * complex_divide(a,b) ... complex division       a/b
 * complex_multiply(a,b) ... complex multiplication a*b
 * complex_subtract(a,b) ... complex subtraction    a-b
 * complex_multiply(a,b) ... complex addition       a+b
 *     complex multiply function.
 *     ---------------------------
 *     o[RFMP_REAL_NUM]=in1[RFMP_REAL_NUM]*in2[RFMP_REAL_NUM]-in1[RFMP_IMAG_NUM]*in2[RFMP_IMAG_NUM]
 *     o[RFMP_IMAG_NUM]=in1[RFMP_REAL_NUM]*in2[RFMP_IMAG_NUM]+in1[RFMP_IMAG_NUM]*in2[RFMP_REAL_NUM]
 * sm[2][2][2]  --measured s parameters
 * e[12][2]    --twelve complex error terms
 */
VOID S_math (FLOAT S_math_out[2][2][2], FLOAT sm [2][2][2], FLOAT e [12][2], LWORD &sts)
    {
    FLOAT    temp1[2], temp2[2], temp3[2], temp4[2];

    FLOAT     sa[2][2][2];  /* actual s parameters */
    FLOAT     sa_cpy[2][2][2];  /* actual s parameters */
    /* FLOAT  S_math_out[2][2][2];   actual s parameters  log format for magnitude. */
    FLOAT     a[2];       /* intermediate variables */
    FLOAT     b[2];
    FLOAT     c[2];
    FLOAT     d[2];
    FLOAT     f[2];
    FLOAT     one[2];     /* 1+j0 gets loaded into this */
    FLOAT     var1[2];
    FLOAT     var2[2];
    FLOAT     var3[2];

    /* EDF       =          1 --E00     -- =  1          -- forward directivity
     * ERF       =          2 --E10E01  -- =  2          -- forward reflection transmission
     * ESF       =          3 --E11     -- =  3          -- coupler match
     * E30_l     =          4 --E30     -- =  4          -- forward isolation
     * ELF       =          5 --E22     -- =  5          -- forward load match 
     * ETF       =          6 --E10E32  -- =  6          -- forward transmission
     
     * EDR       =          7 --E33_    -- =  7          -- reverse directivity
     * ERR       =          8 --E23_E32 -- =  8          -- reverse reflection transmission
     * ESR       =          9 --E22_    -- =  9          -- reverse match
     * E03_l     =         10 --E03_    -- = 10          -- reverse isolation
     * ELR       =         11 --E11_    -- = 11          -- reverse load match 
     * ETR       =         12 --E23_E01_-- = 12          -- reverse transmission
     */
     
    /* load one with 1+j0 */
    one[RFMP_REAL_NUM]=1.0;
    one[RFMP_IMAG_NUM]=0.0;

    /* fun */
    /* a=complex_divide(sm[1,0]-e[E30_l ],e[ETF  ] );
     * b=complex_divide(sm[1,1]-e[EDR   ],e[ERR  ] );
     * c=complex_divide(sm[0,0]-e[EDF   ],e[ERF  ] );
     * d=complex_divide(sm[0,1]-e[E03_l ],e[ETR  ] );
     * var1   = complex_multiply(b,e[ESR]);
     * var2   = complex_multiply(c,e[ESF]);
     * var3   = complex_multiply(a,d);
     */
    if (STS_OK == sts)
        {
        temp1[0] = sm[1][0][0]-e[E30_l ][0];
        temp1[1] = sm[1][0][1]-e[E30_l ][1];
        sts = complex_divide(temp1, e[ETF  ], a );
        }
    if (STS_OK == sts)
        {
        temp1[0] = sm[1][1][0]-e[EDR   ][0];
        temp1[1] = sm[1][1][1]-e[EDR   ][1];
        sts = complex_divide(temp1, e[ERR  ], b );
        }
    if (STS_OK == sts)
        {
        temp1[0] = sm[0][0][0]-e[EDF   ][0];
        temp1[1] = sm[0][0][1]-e[EDF   ][1];
        sts = complex_divide(temp1, e[ERF  ], c );
        }
    if (STS_OK == sts)
        {
        temp1[0] = sm[0][1][0]-e[E03_l ][0];
        temp1[1] = sm[0][1][1]-e[E03_l ][1];
        sts = complex_divide(temp1, e[ETR  ], d );
        }
    if (STS_OK == sts)  sts = complex_multiply(b,e[ESR], var1);
    if (STS_OK == sts)  sts = complex_multiply(c,e[ESF], var2);
    if (STS_OK == sts)  sts = complex_multiply(a,d, var3       );

    /* add one to complex cartesian values to save time. */
    if (STS_OK == sts)  var1[0]=var1[0]+1.0;
    if (STS_OK == sts)  var2[0]=var2[0]+1.0;

    /* f=Cm(var2,var1)-Cm(var3,Cm(e[ELF],e[ELR])) */
    if (STS_OK == sts)  sts = complex_multiply(e[ELF],e[ELR],temp1);
    if (STS_OK == sts)  sts = complex_multiply(var2,var1,temp2);
    if (STS_OK == sts)  sts = complex_multiply(var3,temp1,temp3);
    if (STS_OK == sts)
        {
        f[0]   = temp2[0] - temp3[0];
        f[1]   = temp2[1] - temp3[1];
        }
        
    /* more fun */
    /* sa[0,0]=complex_divide(complex_multiply(c,var1)-complex_multiply(e[ELF],var3),f);
     * sa[0,1]=complex_divide(complex_multiply(d,one+complex_multiply(c,e[ESF]-e[ELR])),f);  
     * sa[1,0]=complex_divide(complex_multiply(a,one+complex_multiply(b,e[ESR]-e[ELF])),f);  
     * sa[1,1]=complex_divide(complex_multiply(b,var2)-complex_multiply(e[ELR],var3),f);
     */
    if (STS_OK == sts)  sts = complex_multiply(c,var1,temp1);
    if (STS_OK == sts)  sts = complex_multiply(e[ELF],var3,temp2);
    if (STS_OK == sts)
        {
        temp3[0] = temp1[0] - temp2[0];
        temp3[1] = temp1[1] - temp2[1];
        sts = complex_divide(temp3,f,sa[0][0]);
        }
    if (STS_OK == sts)
        {
        temp4[0] = e[ESF][0]-e[ELR][0];
        temp4[1] = e[ESF][1]-e[ELR][1];
        sts = complex_multiply(c, temp4, temp1);
        }
    if (STS_OK == sts)
        {
        temp2[0] = one[0] + temp1[0];
        temp2[1] = one[1] + temp1[1];
        sts = complex_multiply(d,temp2,temp3);
        }
    if (STS_OK == sts)  sts = complex_divide(temp3,f,sa[0][1]);  /* can also precompute e[ESF] -e[ELR].*/
    if (STS_OK == sts)
        {
        temp4[0] = e[ESR][0]-e[ELF][0];
        temp4[1] = e[ESR][1]-e[ELF][1];
        sts = complex_multiply(b, temp4, temp1);
        }
    if (STS_OK == sts)
        {
        temp2[0] = one[0] + temp1[0];
        temp2[1] = one[1] + temp1[1];
        sts = complex_multiply(a,temp2,temp3);
        }
    if (STS_OK == sts)  sts = complex_divide(temp3,f,sa[1][0]);  /* can also precompute e[ESR] -e[ELF].*/
    if (STS_OK == sts)  sts = complex_multiply(b,var2,temp1);
    if (STS_OK == sts)  sts = complex_multiply(e[ELR],var3,temp2);
    if (STS_OK == sts)
        {
        temp3[0] = temp1[0] - temp2[0];
        temp3[1] = temp1[1] - temp2[1];
        sts = complex_divide(temp3,f,sa[1][1]);
        }
        
    /* cartesian to polar */
    if (STS_OK == sts)
        {
        memcpy ( sa_cpy, sa, 2*2*2*sizeof(FLOAT) );
        f_cartesian_to_polar(sa_cpy[0][0], sa[0][0]);
        f_cartesian_to_polar(sa_cpy[0][1], sa[0][1]);
        f_cartesian_to_polar(sa_cpy[1][0], sa[1][0]);
        f_cartesian_to_polar(sa_cpy[1][1], sa[1][1]);
        }
        
    /* S_math_out=Sp_linear_to_log(sa); */
    if (STS_OK == sts)
        {
        S_math_out[0][0][PHAS]  = sa[0][0][PHAS] *180/RFMP_PI;
        S_math_out[0][1][PHAS]  = sa[0][1][PHAS] *180/RFMP_PI;
        S_math_out[1][0][PHAS]  = sa[1][0][PHAS] *180/RFMP_PI;
        S_math_out[1][1][PHAS]  = sa[1][1][PHAS] *180/RFMP_PI;
        S_math_out[0][0][MAGN]=20.0*log10( sa[0][0][MAGN]+(0.01E-9) ); /* ...+.01nv.*/
        S_math_out[0][1][MAGN]=20.0*log10( sa[0][1][MAGN]+(0.01E-9) ); /* ...+.01nv.*/
        S_math_out[1][0][MAGN]=20.0*log10( sa[1][0][MAGN]+(0.01E-9) ); /* ...+.01nv.*/
        S_math_out[1][1][MAGN]=20.0*log10( sa[1][1][MAGN]+(0.01E-9) ); /* ...+.01nv.*/
        }
        
    /* done */
    }

/***************************************************************************************/

/* complex matrix inverse [2][2][2]
 * This function expects in1 in Cartesian format.and returns
 * the inverse matrix of in1 in cartesian format
 * input.
 * |--                   --|
 * | in1[0][0]  ,  in1[0][1] |
 * |                       |
 * | in1[1][0]  ,  in1[1][1] |
 * |--                   --|
 * 
 * output.
 * |--                   --|
 * |  in1[1][1] , -in1[0][1] |       1.0
 * |                       | *   -------
 * | -in1[1][0] ,  in1[0][0] |     det (in1)  
 * |--                   --|
 *                        where det (in1) = in[0][0]*in1[1][1] - in1[0][1]*in1[1][0]
 */  
VOID Cmat_inv(FLOAT Cmat_inv_out [2][2][2], FLOAT in1 [2][2][2], LWORD &sts)
    {
    FLOAT         det_in1[2];
    FLOAT         scalar_mag[2];

    if (STS_OK == sts)  Cdet_mat(det_in1, in1,sts);                            /* cartesian determinant of in1.*/
    if (STS_OK == sts)  f_cartesian_to_polar(det_in1, scalar_mag);
    if (scalar_mag[1] != 0.0)                             /* avoid matrix singularity.*/
        {
        /* Cmat_inv_out[0,0] =  complex_divide(in1[1,1],det_in1); */
        if (STS_OK == sts)  sts = complex_divide(in1[1][1],det_in1,Cmat_inv_out[0][0]);
        if (STS_OK == sts)
            {
            /* Cmat_inv_out[0,1] = -1.0*complex_divide(in1[0,1],det_in1); */
            sts = complex_divide(in1[0][1],det_in1,Cmat_inv_out[0][1]);
            Cmat_inv_out[0][1][0] = -1.0 * Cmat_inv_out[0][1][0];
            Cmat_inv_out[0][1][1] = -1.0 * Cmat_inv_out[0][1][1];
            }
        if (STS_OK == sts)
            {
            /* Cmat_inv_out[1,0] = -1.0*complex_divide(in1[1,0],det_in1); */
            sts = complex_divide(in1[1][0],det_in1,Cmat_inv_out[1][0]);
            Cmat_inv_out[1][0][0] = -1.0 * Cmat_inv_out[1][0][0];
            Cmat_inv_out[1][0][1] = -1.0 * Cmat_inv_out[1][0][1];
            }
        /* Cmat_inv_out[1,1] =  complex_divide(in1[0,0],det_in1); */
        if (STS_OK == sts)  sts = complex_divide(in1[0][0],det_in1,Cmat_inv_out[1][1]);
        }    
    else
        {
        printf( "Determinant does not exist ! see function <<Cmat_inv>> in module Complex_math");
        /* return(in1);                               inverse does not exist.*/
        }
    }
    
/******************************************************************************************/

/* deembedded S parameters
 * -----------------------------------------------------------------------------------
 *  all terms in cartesian format.   --- 8.2ms
 * 
 * ----------------------------------------------------------------
 *            path                                       path
 *            to                   DUT                   from
 *            DUT                                        DUT
 * 
 * ----------------------------------------------------------------
 * s_meas_ltx       [2][2][2]   -- linear                    cartesian format
 * t_ptd_inv        [2][2][2]   -- path to   dut.            cartesian format
 * t_pfd_inv        [2][2][2]   -- path from dut.            cartesian format
 */   
VOID De_embed_dut_parameter (FLOAT De_embed_dut_parameter_out [2][2][2], FLOAT s_meas_ltx [2][2][2], 
                             FLOAT t_ptd_inv [2][2][2], FLOAT t_pfd_inv [2][2][2], LWORD &sts)
    {
    FLOAT   s_actual [2][2][2];   /* de-embedded dut parameter cartesian format */
    FLOAT    temp11[2][2][2], temp12[2][2][2], temp13[2][2][2];

    if (STS_OK == sts)
        {
        S2t_mat (temp11,s_meas_ltx,sts);
        Cmat_mul(temp12,t_ptd_inv,temp11,sts);
        Cmat_mul(temp13,temp12,t_pfd_inv,sts);
        T2s_mat(s_actual,temp13,sts);
        }
    C2p_mat( De_embed_dut_parameter_out, s_actual, sts );
    }

/********************************************************************************************/


#ifdef NO_OUTSIDE_INCLUDES_NECESSARY
int main (void)
    {
    LWORD    sts = STS_OK;
    /* TESTING Modify_twelve_error_terms */
    FLOAT   twelve_terms_in       [12][2]  ;     /*                   cartesian */
    FLOAT   s_ptd                 [2][2][2];     /* path to   dut.    cartesian */
    FLOAT   s_thru                [2][2][2];     /* thru.             cartesian */ 
    FLOAT   s_pfd                 [2][2][2];     /* path from dut.    cartesian */
    FLOAT   twelve_terms_out      [12][2]  ; 
    COUNT   dim1, dim2, dim3;

    printf ( "TESTING Modify_twelve_error_terms\n\n" );

    twelve_terms_in[0][0]  = 0.1;
    twelve_terms_in[0][1]  = 0.2;
    twelve_terms_in[1][0]  = 0.3;
    twelve_terms_in[1][1]  = 0.4;
    twelve_terms_in[2][0]  = 0.5;
    twelve_terms_in[2][1]  = 0.6;
    twelve_terms_in[3][0]  = 0.7;
    twelve_terms_in[3][1]  = 0.8;
    twelve_terms_in[4][0]  = 0.9;
    twelve_terms_in[4][1]  = 0.1;
    twelve_terms_in[5][0]  = 0.2;
    twelve_terms_in[5][1]  = 0.3;
    twelve_terms_in[6][0]  = 0.4;
    twelve_terms_in[6][1]  = 0.5; 
    twelve_terms_in[7][0]  = 0.6;
    twelve_terms_in[7][1]  = 0.7;
    twelve_terms_in[8][0]  = 0.8;
    twelve_terms_in[8][1]  = 0.9;
    twelve_terms_in[9][0]  = 0.1;   
    twelve_terms_in[9][1]  = 0.2;  
    twelve_terms_in[10][0] = 0.3;
    twelve_terms_in[10][1] = 0.4;
    twelve_terms_in[11][0] = 0.5;
    twelve_terms_in[11][1] = 0.6;
    
    for ( dim1 = 0; dim1 < MAX_ERR_TERM_DIM; dim1++ )
        {
        printf ( "twelve_terms_in[%d] = \t", dim1 );
        for ( dim2 = 0; dim2 < COMPLEX_DIM; dim2++ )
            {
            printf ( "%f\t", twelve_terms_in[dim1][dim2] );
            }
        printf ( "\n" );
        }
    printf ("\n" );
        
    s_ptd[0][0][0] = 0.7;
    s_ptd[0][0][1] = 0.8;       
    s_ptd[0][1][0] = 0.9;
    s_ptd[0][1][1] = 0.1;
    s_ptd[1][0][0] = 0.2;
    s_ptd[1][0][1] = 0.3;
    s_ptd[1][1][0] = 0.4;
    s_ptd[1][1][1] = 0.5;
    
    for ( dim1 = 0; dim1 < MAX_S_DIM1; dim1++ )
        {
        for ( dim2 = 0; dim2 < MAX_S_DIM2; dim2++ )
            {
            printf ( "s_ptd[%d][%d] = \t", dim1, dim2 );
            for ( dim3 = 0; dim3 < COMPLEX_DIM; dim3++ )
                {
                printf ( "%f\t", s_ptd[dim1][dim2][dim3] );
                }
            printf ( "\n" );
            }
        }
    printf ( "\n" );

    s_thru[0][0][0] = 0.6;
    s_thru[0][0][1] = 0.7;
    s_thru[0][1][0] = 0.8;
    s_thru[0][1][1] = 0.9;
    s_thru[1][0][0] = 0.1;
    s_thru[1][0][1] = 0.2;
    s_thru[1][1][0] = 0.3;
    s_thru[1][1][1] = 0.4;
    
    for ( dim1 = 0; dim1 < MAX_S_DIM1; dim1++ )
        {
        for ( dim2 = 0; dim2 < MAX_S_DIM2; dim2++ )
            {
            printf ( "s_thru[%d][%d] = \t", dim1, dim2 );
            for ( dim3 = 0; dim3 < COMPLEX_DIM; dim3++ )
                {
                printf ( "%f\t", s_thru[dim1][dim2][dim3] );
                }
            printf ( "\n" );
            }
        }
    printf ( "\n" );
    
    s_pfd[0][0][0] = 0.5;
    s_pfd[0][0][1] = 0.6;
    s_pfd[0][1][0] = 0.7;
    s_pfd[0][1][1] = 0.8;
    s_pfd[1][0][0] = 0.9;
    s_pfd[1][0][1] = 0.1;
    s_pfd[1][1][0] = 0.2;
    s_pfd[1][1][1] = 0.3;

    for ( dim1 = 0; dim1 < MAX_S_DIM1; dim1++ )
        {
        for ( dim2 = 0; dim2 < MAX_S_DIM2; dim2++ )
            {
            printf ( "s_pfd[%d][%d] = \t", dim1, dim2 );
            for ( dim3 = 0; dim3 < COMPLEX_DIM; dim3++ )
                {
                printf ( "%f\t", s_pfd[dim1][dim2][dim3] );
                }
            printf ( "\n" );
            }
        }
    printf ( "\n" );
                                                  
    Modify_twelve_error_terms (twelve_terms_out, twelve_terms_in, s_ptd, s_thru, s_pfd, sts );    
    
    for ( dim1 = 0; dim1 < MAX_ERR_TERM_DIM; dim1++ )
        {
        printf ( "twelve_terms_out[%d] = \t", dim1 );
        for ( dim2 = 0; dim2 < COMPLEX_DIM; dim2++ )
            {
            printf ( "%f\t", twelve_terms_out[dim1][dim2] );
            }
        printf ( "\n" );
        }
    printf ( "\n\n\n\n" );                                            
    
    /* TESTING S2t_mat */ 
    FLOAT S2t_mat_in [2][2][2], S2t_mat_out [2][2][2];
    printf ( "TESTING S2t_mat\n\n" );

    memcpy ( S2t_mat_in, s_ptd, 2*2*2*sizeof(FLOAT) );
    for ( dim1 = 0; dim1 < MAX_S_DIM1; dim1++ )
        {
        for ( dim2 = 0; dim2 < MAX_S_DIM2; dim2++ )
            {
            printf ( "S2t_mat_in[%d][%d] = \t", dim1, dim2 );
            for ( dim3 = 0; dim3 < COMPLEX_DIM; dim3++ )
                {
                printf ( "%f\t", S2t_mat_in[dim1][dim2][dim3] );
                }
            printf ( "\n" );
            }
        }
    printf ( "\n" );

    S2t_mat ( S2t_mat_out, S2t_mat_in, sts );
    for ( dim1 = 0; dim1 < MAX_S_DIM1; dim1++ )
        {
        for ( dim2 = 0; dim2 < MAX_S_DIM2; dim2++ )
            {
            printf ( "S2t_mat_out[%d][%d] = \t", dim1, dim2 );
            for ( dim3 = 0; dim3 < COMPLEX_DIM; dim3++ )
                {
                printf ( "%f\t", S2t_mat_out[dim1][dim2][dim3] );
                }
            printf ( "\n" );
            }
        }
    printf ( "\n\n\n\n" );

    /* TESTING Cmat_mul */ 
    FLOAT Cmat_mul_in1 [2][2][2], Cmat_mul_in2 [2][2][2], Cmat_mul_out [2][2][2];
    printf ( "TESTING Cmat_mul\n\n" );
    
    S2t_mat ( Cmat_mul_in1, s_ptd, sts );
    S2t_mat ( Cmat_mul_in2, s_thru, sts );
    Cmat_mul ( Cmat_mul_out, Cmat_mul_in1, Cmat_mul_in2, sts );

    for ( dim1 = 0; dim1 < MAX_S_DIM1; dim1++ )
        {
        for ( dim2 = 0; dim2 < MAX_S_DIM2; dim2++ )
            {
            printf ( "Cmat_mul_in1[%d][%d] = \t", dim1, dim2 );
            for ( dim3 = 0; dim3 < COMPLEX_DIM; dim3++ )
                {
                printf ( "%f\t", Cmat_mul_in1[dim1][dim2][dim3] );
                }
            printf ( "\n" );
            }
        }
    printf ( "\n" );
    
    for ( dim1 = 0; dim1 < MAX_S_DIM1; dim1++ )
        {
        for ( dim2 = 0; dim2 < MAX_S_DIM2; dim2++ )
            {
            printf ( "Cmat_mul_in2[%d][%d] = \t", dim1, dim2 );
            for ( dim3 = 0; dim3 < COMPLEX_DIM; dim3++ )
                {
                printf ( "%f\t", Cmat_mul_in2[dim1][dim2][dim3] );
                }
            printf ( "\n" );
            }
        }
    printf ( "\n" );
    
    for ( dim1 = 0; dim1 < MAX_S_DIM1; dim1++ )
        {
        for ( dim2 = 0; dim2 < MAX_S_DIM2; dim2++ )
            {
            printf ( "Cmat_mul_out[%d][%d] = \t", dim1, dim2 );
            for ( dim3 = 0; dim3 < COMPLEX_DIM; dim3++ )
                {
                printf ( "%f\t", Cmat_mul_out[dim1][dim2][dim3] );
                }
            printf ( "\n" );
            }
        }
    printf ( "\n\n\n\n" );

    /* TESTING T2s_mat */
    FLOAT T2s_mat_in [2][2][2], T2s_mat_out [2][2][2];
    printf ( "TESTING T2s_mat\n\n" );
    
    memcpy ( T2s_mat_in, Cmat_mul_out, 2*2*2*sizeof(FLOAT) );
    T2s_mat ( T2s_mat_out, T2s_mat_in, sts );

    for ( dim1 = 0; dim1 < MAX_S_DIM1; dim1++ )
        {
        for ( dim2 = 0; dim2 < MAX_S_DIM2; dim2++ )
            {
            printf ( "T2s_mat_in[%d][%d] = \t", dim1, dim2 );
            for ( dim3 = 0; dim3 < COMPLEX_DIM; dim3++ )
                {
                printf ( "%f\t", T2s_mat_in[dim1][dim2][dim3] );
                }
            printf ( "\n" );
            }
        }
    printf ( "\n" );
    
    for ( dim1 = 0; dim1 < MAX_S_DIM1; dim1++ )
        {
        for ( dim2 = 0; dim2 < MAX_S_DIM2; dim2++ )
            {
            printf ( "T2s_mat_out[%d][%d] = \t", dim1, dim2 );
            for ( dim3 = 0; dim3 < COMPLEX_DIM; dim3++ )
                {
                printf ( "%f\t", T2s_mat_out[dim1][dim2][dim3] );
                }
            printf ( "\n" );
            }
        }
    printf ( "\n\n\n\n" );
    
    /* TESTING C2p_mat */
    FLOAT C2p_mat_in [2][2][2], C2p_mat_out [2][2][2];
    printf ( "TESTING C2p_mat\n\n" );
    
    memcpy ( C2p_mat_in, s_ptd, 2*2*2*sizeof(FLOAT) );
    C2p_mat ( C2p_mat_out, C2p_mat_in, sts );
    
    for ( dim1 = 0; dim1 < MAX_S_DIM1; dim1++ )
        {
        for ( dim2 = 0; dim2 < MAX_S_DIM2; dim2++ )
            {
            printf ( "C2p_mat_in[%d][%d] = \t", dim1, dim2 );
            for ( dim3 = 0; dim3 < COMPLEX_DIM; dim3++ )
                {
                printf ( "%f\t", C2p_mat_in[dim1][dim2][dim3] );
                }
            printf ( "\n" );
            }
        }
    printf ( "\n" );
    
    for ( dim1 = 0; dim1 < MAX_S_DIM1; dim1++ )
        {
        for ( dim2 = 0; dim2 < MAX_S_DIM2; dim2++ )
            {
            printf ( "C2p_mat_out[%d][%d] = \t", dim1, dim2 );
            for ( dim3 = 0; dim3 < COMPLEX_DIM; dim3++ )
                {
                printf ( "%f\t", C2p_mat_out[dim1][dim2][dim3] );
                }
            printf ( "\n" );
            }
        }
    printf ( "\n\n\n\n" );

    /* TESTING P2c_mat */
    FLOAT P2c_mat_in [2][2][2], P2c_mat_out [2][2][2];
    printf ( "TESTING P2c_mat\n\n" );
    
    memcpy ( P2c_mat_in, C2p_mat_out, 2*2*2*sizeof(FLOAT) );
    P2c_mat ( P2c_mat_out, P2c_mat_in, sts );
    
    for ( dim1 = 0; dim1 < MAX_S_DIM1; dim1++ )
        {
        for ( dim2 = 0; dim2 < MAX_S_DIM2; dim2++ )
            {
            printf ( "P2c_mat_in[%d][%d] = \t", dim1, dim2 );
            for ( dim3 = 0; dim3 < COMPLEX_DIM; dim3++ )
                {
                printf ( "%f\t", P2c_mat_in[dim1][dim2][dim3] );
                }
            printf ( "\n" );
            }
        }
    printf ( "\n" );

    for ( dim1 = 0; dim1 < MAX_S_DIM1; dim1++ )
        {
        for ( dim2 = 0; dim2 < MAX_S_DIM2; dim2++ )
            {
            printf ( "P2c_mat_out[%d][%d] = \t", dim1, dim2 );
            for ( dim3 = 0; dim3 < COMPLEX_DIM; dim3++ )
                {
                printf ( "%f\t", P2c_mat_out[dim1][dim2][dim3] );
                }
            printf ( "\n" );
            }
        }
    printf ( "\n\n\n\n" );

    /* TESTING Cdet_mat */
    FLOAT Cdet_mat_in [2][2][2], Cdet_mat_out[2];
    printf ( "TESTING Cdet_mat\n\n" );
    
    memcpy ( Cdet_mat_in, s_ptd, 2*2*2*sizeof(FLOAT) );
    Cdet_mat ( Cdet_mat_out, Cdet_mat_in, sts );

    for ( dim1 = 0; dim1 < MAX_S_DIM1; dim1++ )
        {
        for ( dim2 = 0; dim2 < MAX_S_DIM2; dim2++ )
            {
            printf ( "Cdet_mat_in[%d][%d] = \t", dim1, dim2 );
            for ( dim3 = 0; dim3 < COMPLEX_DIM; dim3++ )
                {
                printf ( "%f\t", Cdet_mat_in[dim1][dim2][dim3] );
                }
            printf ( "\n" );
            }
        }
    printf ( "\n" );
    
    for ( dim1 = 0; dim1 < MAX_S_DIM1; dim1++ )
        {
        printf ( "Cdet_mat_out[%d] = \t %f \n", dim1, Cdet_mat_out[dim1] );
        }
    printf ( "\n\n\n\n" );

    /* TESTING C2p_vectors */
    FLOAT C2p_vectors_in [12][2], C2p_vectors_out [12][2];
    printf ( "TESTING C2p_vectors\n\n" );
    
    memcpy ( C2p_vectors_in, twelve_terms_out, 12*2*sizeof(FLOAT) );
    C2p_vectors ( C2p_vectors_out, C2p_vectors_in, sts );

    for ( dim1 = 0; dim1 < MAX_ERR_TERM_DIM; dim1++ )
        {
        printf ( "C2p_vectors_in[%d] = \t", dim1 );
        for ( dim2 = 0; dim2 < COMPLEX_DIM; dim2++ )
            {
            printf ( "%f\t", C2p_vectors_in[dim1][dim2] );
            }
        printf ( "\n" );
        }
    printf ("\n" );
    
    for ( dim1 = 0; dim1 < MAX_ERR_TERM_DIM; dim1++ )
        {
        printf ( "C2p_vectors_out[%d] = \t", dim1 );
        for ( dim2 = 0; dim2 < COMPLEX_DIM; dim2++ )
            {
            printf ( "%f\t", C2p_vectors_out[dim1][dim2] );
            }
        printf ( "\n" );
        }
    printf ( "\n\n\n\n" );

    /* TESTING Sp_linear_to_log */
    FLOAT Sp_linear_to_log_in [2][2][2], Sp_linear_to_log_out [2][2][2];
    printf ( "TESTING Sp_linear_to_log\n\n" );
    
    C2p_mat ( Sp_linear_to_log_in, s_ptd, sts );
    Sp_linear_to_log ( Sp_linear_to_log_out, Sp_linear_to_log_in, sts );

    for ( dim1 = 0; dim1 < MAX_S_DIM1; dim1++ )
        {
        for ( dim2 = 0; dim2 < MAX_S_DIM2; dim2++ )
            {
            printf ( "Sp_linear_to_log_in[%d][%d] = \t", dim1, dim2 );
            for ( dim3 = 0; dim3 < COMPLEX_DIM; dim3++ )
                {
                printf ( "%f\t", Sp_linear_to_log_in[dim1][dim2][dim3] );
                }
            printf ( "\n" );
            }
        }
    printf ( "\n" );
    
    for ( dim1 = 0; dim1 < MAX_S_DIM1; dim1++ )
        {
        for ( dim2 = 0; dim2 < MAX_S_DIM2; dim2++ )
            {
            printf ( "Sp_linear_to_log_out[%d][%d] = \t", dim1, dim2 );
            for ( dim3 = 0; dim3 < COMPLEX_DIM; dim3++ )
                {
                printf ( "%f\t", Sp_linear_to_log_out[dim1][dim2][dim3] );
                }
            printf ( "\n" );
            }
        }
    printf ( "\n\n\n\n" );

    /* TESTING Calculate_raw_meas_data */
    FLOAT Calculate_raw_meas_data_in1 [2][2][2], Calculate_raw_meas_data_in2 [12][2], Calculate_raw_meas_data_out [2][2][2];
    printf ( "TESTING Calculate_raw_meas_data\n\n" );

    memcpy ( Calculate_raw_meas_data_in1, s_ptd, 2*2*2*sizeof(FLOAT) );
    memcpy ( Calculate_raw_meas_data_in2, twelve_terms_in, 12*2*sizeof(FLOAT) );
    Calculate_raw_meas_data ( Calculate_raw_meas_data_out, Calculate_raw_meas_data_in1, Calculate_raw_meas_data_in2,sts );

    for ( dim1 = 0; dim1 < MAX_S_DIM1; dim1++ )
        {
        for ( dim2 = 0; dim2 < MAX_S_DIM2; dim2++ )
            {
            printf ( "Calculate_raw_meas_data_in1[%d][%d] = \t", dim1, dim2 );
            for ( dim3 = 0; dim3 < COMPLEX_DIM; dim3++ )
                {
                printf ( "%f\t", Calculate_raw_meas_data_in1[dim1][dim2][dim3] );
                }
            printf ( "\n" );
            }
        }
    printf ( "\n" );
    
    for ( dim1 = 0; dim1 < MAX_ERR_TERM_DIM; dim1++ )
        {
        printf ( "Calculate_raw_meas_data_in2[%d] = \t", dim1 );
        for ( dim2 = 0; dim2 < COMPLEX_DIM; dim2++ )
            {
            printf ( "%f\t", Calculate_raw_meas_data_in2[dim1][dim2] );
            }
        printf ( "\n" );
        }
    printf ("\n" );
        
    for ( dim1 = 0; dim1 < MAX_S_DIM1; dim1++ )
        {
        for ( dim2 = 0; dim2 < MAX_S_DIM2; dim2++ )
            {
            printf ( "Calculate_raw_meas_data_out[%d][%d] = \t", dim1, dim2 );
            for ( dim3 = 0; dim3 < COMPLEX_DIM; dim3++ )
                {
                printf ( "%f\t", Calculate_raw_meas_data_out[dim1][dim2][dim3] );
                }
            printf ( "\n" );
            }
        }
    printf ( "\n\n\n\n" );

    /* TESTING S_math */
    FLOAT S_math_in1 [2][2][2], S_math_in2 [12][2], S_math_out [2][2][2];
    printf ( "TESTING S_math\n\n" );
    
    memcpy ( S_math_in1, s_ptd, 2*2*2*sizeof(FLOAT) );
    memcpy ( S_math_in2, twelve_terms_out, 12*2*sizeof(FLOAT) );
    S_math ( S_math_out, S_math_in1, S_math_in2, sts );

    for ( dim1 = 0; dim1 < MAX_S_DIM1; dim1++ )
        {
        for ( dim2 = 0; dim2 < MAX_S_DIM2; dim2++ )
            {
            printf ( "S_math_in1[%d][%d] = \t", dim1, dim2 );
            for ( dim3 = 0; dim3 < COMPLEX_DIM; dim3++ )
                {
                printf ( "%f\t", S_math_in1[dim1][dim2][dim3] );
                }
            printf ( "\n" );
            }
        }
    printf ( "\n" );
    
    for ( dim1 = 0; dim1 < MAX_ERR_TERM_DIM; dim1++ )
        {
        printf ( "S_math_in2[%d] = \t", dim1 );
        for ( dim2 = 0; dim2 < COMPLEX_DIM; dim2++ )
            {
            printf ( "%f\t", S_math_in2[dim1][dim2] );
            }
        printf ( "\n" );
        }
    printf ("\n" );
        
    for ( dim1 = 0; dim1 < MAX_S_DIM1; dim1++ )
        {
        for ( dim2 = 0; dim2 < MAX_S_DIM2; dim2++ )
            {
            printf ( "S_math_out[%d][%d] = \t", dim1, dim2 );
            for ( dim3 = 0; dim3 < COMPLEX_DIM; dim3++ )
                {
                printf ( "%f\t", S_math_out[dim1][dim2][dim3] );
                }
            printf ( "\n" );
            }
        }
    printf ( "\n\n\n\n" );

    /* TESTING Cmat_inv */
    FLOAT Cmat_inv_in [2][2][2], Cmat_inv_out [2][2][2];
    printf ( "TESTING Cmat_inv\n\n" );
    
    memcpy ( Cmat_inv_in, s_ptd, 2*2*2*sizeof(FLOAT) );
    Cmat_inv ( Cmat_inv_out, s_ptd, sts );
    
    for ( dim1 = 0; dim1 < MAX_S_DIM1; dim1++ )
        {
        for ( dim2 = 0; dim2 < MAX_S_DIM2; dim2++ )
            {
            printf ( "Cmat_inv_in[%d][%d] = \t", dim1, dim2 );
            for ( dim3 = 0; dim3 < COMPLEX_DIM; dim3++ )
                {
                printf ( "%f\t", Cmat_inv_in[dim1][dim2][dim3] );
                }
            printf ( "\n" );
            }
        }
    printf ( "\n" );
        
    for ( dim1 = 0; dim1 < MAX_S_DIM1; dim1++ )
        {
        for ( dim2 = 0; dim2 < MAX_S_DIM2; dim2++ )
            {
            printf ( "Cmat_inv_out[%d][%d] = \t", dim1, dim2 );
            for ( dim3 = 0; dim3 < COMPLEX_DIM; dim3++ )
                {
                printf ( "%f\t", Cmat_inv_out[dim1][dim2][dim3] );
                }
            printf ( "\n" );
            }
        }
    printf ( "\n\n\n\n" );

    /* TESTING De_embed_dut_parameter */
    FLOAT De_embed_dut_parameter_in1 [2][2][2], De_embed_dut_parameter_in2 [2][2][2];
    FLOAT De_embed_dut_parameter_in3 [2][2][2], De_embed_dut_parameter_out [2][2][2];
    FLOAT out1 [2][2][2], out2 [2][2][2];
    printf ( "TESTING De_embed_dut_parameter\n\n" );
    
    memcpy ( De_embed_dut_parameter_in1, s_thru, 2*2*2*sizeof(FLOAT) );
    
    S2t_mat(out1, s_ptd, sts);
    Cmat_inv ( De_embed_dut_parameter_in2, out1, sts );

    S2t_mat(out2, s_pfd, sts);
    Cmat_inv ( De_embed_dut_parameter_in3, out2, sts );

    De_embed_dut_parameter ( De_embed_dut_parameter_out, De_embed_dut_parameter_in1,
                                                          De_embed_dut_parameter_in2,
                                                          De_embed_dut_parameter_in3, sts );

    for ( dim1 = 0; dim1 < MAX_S_DIM1; dim1++ )
        {
        for ( dim2 = 0; dim2 < MAX_S_DIM2; dim2++ )
            {
            printf ( "De_embed_dut_parameter_in[%d][%d] = \t", dim1, dim2 );
            for ( dim3 = 0; dim3 < COMPLEX_DIM; dim3++ )
                {
                printf ( "%f\t", De_embed_dut_parameter_in1[dim1][dim2][dim3] );
                }
            printf ( "\n" );
            }
        }
    printf ( "\n" );
    
    for ( dim1 = 0; dim1 < MAX_S_DIM1; dim1++ )
        {
        for ( dim2 = 0; dim2 < MAX_S_DIM2; dim2++ )
            {
            printf ( "De_embed_dut_parameter_in2[%d][%d] = \t", dim1, dim2 );
            for ( dim3 = 0; dim3 < COMPLEX_DIM; dim3++ )
                {
                printf ( "%f\t", De_embed_dut_parameter_in2[dim1][dim2][dim3] );
                }
            printf ( "\n" );
            }
        }
    printf ( "\n" );
    
    for ( dim1 = 0; dim1 < MAX_S_DIM1; dim1++ )
        {
        for ( dim2 = 0; dim2 < MAX_S_DIM2; dim2++ )
            {
            printf ( "De_embed_dut_parameter_in3[%d][%d] = \t", dim1, dim2 );
            for ( dim3 = 0; dim3 < COMPLEX_DIM; dim3++ )
                {
                printf ( "%f\t", De_embed_dut_parameter_in3[dim1][dim2][dim3] );
                }
            printf ( "\n" );
            }
        }
    printf ( "\n" );
    
    for ( dim1 = 0; dim1 < MAX_S_DIM1; dim1++ )
        {
        for ( dim2 = 0; dim2 < MAX_S_DIM2; dim2++ )
            {
            printf ( "De_embed_dut_parameter_out[%d][%d] = \t", dim1, dim2 );
            for ( dim3 = 0; dim3 < COMPLEX_DIM; dim3++ )
                {
                printf ( "%f\t", De_embed_dut_parameter_out[dim1][dim2][dim3] );
                }
            printf ( "\n" );
            }
        }
    printf ( "\n\n\n\n\n\n\n\n" );
    }
#endif /* NO_OUTSIDE ... */
