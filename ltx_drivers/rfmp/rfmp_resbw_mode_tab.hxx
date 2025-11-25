#ifndef RESBW_MODE_TAB_HXX
#define RESBW_MODE_TAB_HXX

#include "include/ltx_std.h"
#include "include/rfmp.h"
#include "include/rfmp_enum_strings.h"
#include "rfmp_local.hxx"
#include "rfmp_util.hxx"

// 20 MHz reference
#define RFMP_REF_CLK      20.0e6   
#define RFMP_BAD_BIN      0
#define RFMP_BAD_HARMONIC 0

enum RFMP_SIN_COS_IDX
    {
    RFMP_COS_IDX = 0,  // Real part
    RFMP_SIN_IDX       // Imaginary part
    };

class RESBW_STATE
   {
private:
    DOUBLE           m_if_freq;       // IF frequency
    POST_PGA_FILTER  m_filter;        // IF bandpass filter                   
    LWORD            m_divider;       // Divides Ref clk freq               
    LWORD            m_meas_samp;     // Number of measure samples            
public:
   RESBW_STATE ( VOID ) { }
   ~RESBW_STATE ( VOID )  { }

   DOUBLE           get_if_freq()   { return m_if_freq   ; }  
   POST_PGA_FILTER  get_filter()    { return m_filter    ; }   
   LWORD            get_divider()   { return m_divider   ; }  
   LWORD            get_meas_samp() { return m_meas_samp ; }

   VOID set (  DOUBLE           if_freq      ,
               POST_PGA_FILTER  filter       ,
               LWORD            divider      ,
               LWORD            meas_samp    )
        {
        m_if_freq      = if_freq;    
        m_filter       = filter;     
        m_divider      = divider;    
        m_meas_samp    = meas_samp;
        }
                 
   VOID copy ( RESBW_STATE st )
        {
        m_if_freq      = st.m_if_freq;    
        m_filter       = st.m_filter;     
        m_divider      = st.m_divider;    
        m_meas_samp    = st.m_meas_samp;
        }
       
   BOOL is_equal ( RESBW_STATE st )
        {
        BOOL result;
        result =  ( (m_if_freq      == st.m_if_freq   ) &&
                    (m_filter       == st.m_filter    ) &&
                    (m_divider      == st.m_divider   ) &&
                    (m_meas_samp    == st.m_meas_samp ) );
        return result;
        }
   };

class RESBW_TAB_ENTRY
    {
private:
    RESBW_STATE      m_st;            // state
    DOUBLE           m_samp_freq;     // Sampling frequency                   
    DOUBLE           m_fund_freq;     // Fundamental frequency                
    DOUBLE           m_acq_time;      // Acquisition time (seconds)           
    LWORD            m_harmonic;      // IF freq / Fundamental freq           
    LWORD            m_dsp_func;      // Which dsp function to process with   
    LWORD            m_fft_cos_bin;   // The cos bin to use for the fft       
    LWORD            m_fft_sin_bin;   // The sin bin to use for the fft       
    LWORD            m_mag_fft_bin;   // The magnitude bin to use for the fft 
    LWORD            m_fvm_bin;       // The fvm bin to use.
    FLOAT           *m_sin_tab;       // Cached sin values for fourier volt meter
    FLOAT           *m_cos_tab;       // Cached cos values for fourier volt meter
public:
    CONSTRUCTOR RESBW_TAB_ENTRY ( VOID ) { init(); }

    ~RESBW_TAB_ENTRY ( VOID )
        {
        if (NULL != m_sin_tab) delete [] m_sin_tab;
        if (NULL != m_cos_tab) delete [] m_cos_tab;

        m_sin_tab = NULL;
        m_cos_tab = NULL;
        }

    VOID init ( VOID )
        {
        m_sin_tab = NULL;
        m_cos_tab = NULL;
        }

    VOID set_mode ( const RESBW_STATE &in_state )
        {
        DOUBLE roundoff = 0.5;

        // Set the fundamental state
        m_st.copy ( in_state );
          
        // Derived
        m_samp_freq = RFMP_REF_CLK / ((DOUBLE)m_st.get_divider());
        m_fund_freq = m_samp_freq / ((DOUBLE)m_st.get_meas_samp());
        m_acq_time  =         1.0 / m_fund_freq;

        // Now figure out the dsp function
        if ( TRUE == is_power_of_n  ( m_st.get_meas_samp(), 2 ) ) m_dsp_func = RFMP_FFT;
        else if ( 1 == (m_st.get_meas_samp() & 1) ) /*odd*/       m_dsp_func = RFMP_FSVM;
        else                                                      m_dsp_func = RFMP_RMS;

        // Gotta do this for RESBW_USER     
        if ( RFMP_FFT == m_dsp_func )
            {
            m_harmonic     = (LWORD) (roundoff + (m_st.get_if_freq() / m_fund_freq));
            m_fft_cos_bin  = (2 * m_harmonic) + 1;
            m_fft_sin_bin  = (2 * m_harmonic) + 2;
            m_mag_fft_bin  = m_harmonic + 1;
            m_fvm_bin      = RFMP_BAD_BIN;
            }                
        else if ( RFMP_FSVM == m_dsp_func )          
            {                
            m_harmonic     = (LWORD) (roundoff + (m_st.get_if_freq() / m_fund_freq ));
            m_fft_cos_bin  = RFMP_BAD_BIN;
            m_fft_sin_bin  = RFMP_BAD_BIN;
            m_mag_fft_bin  = RFMP_BAD_BIN;
            m_fvm_bin      = m_harmonic;
            }                
        else    // RMS           
            {                
            m_harmonic     = RFMP_BAD_HARMONIC;
            m_fft_cos_bin  = RFMP_BAD_BIN;
            m_fft_sin_bin  = RFMP_BAD_BIN;
            m_mag_fft_bin  = RFMP_BAD_BIN;
            m_fvm_bin      = RFMP_BAD_BIN;
            }
            
        // Build the cached sin and cosine tables which will speed up the
        // fourier volt meter calculation.  This is based upon formulas in
        // the Cadence users manual.
        /*
         *    Algorithm:
         *    
         *        The cosine part of the answer is gotten from
         *                      N
         *                     --
         *                   2 \       2*PI*i*M
         *        cos_part = -  > cos (--------) * data[i]
         *                   N /           N
         *                     --
         *                     i = 1       
         *
         *        The sine part of the answer is gotten from
         *                      N
         *                     --
         *                   2 \       2*PI*i*M
         *        sin_part = -  > sin (--------) * data[i]
         *                   N /           N
         *                     --
         *                     i = 1       
         *
         */                             
        if ( RFMP_BAD_HARMONIC != m_harmonic )
            {
            // If they have not been allocated before ...
            if ( (NULL == m_sin_tab) && (NULL == m_cos_tab) )
                {
                m_sin_tab = new FLOAT[m_st.get_meas_samp()];
                m_cos_tab = new FLOAT[m_st.get_meas_samp()];
                }
            cache_trig_vals();
            }
        }

    DOUBLE           get_if_freq      ( VOID ) { return ( m_st.get_if_freq()   ); }
    POST_PGA_FILTER  get_filter       ( VOID ) { return ( m_st.get_filter()    ); }            
    LWORD            get_divider      ( VOID ) { return ( m_st.get_divider()   ); }        
    LWORD            get_meas_samp    ( VOID ) { return ( m_st.get_meas_samp() ); }      
    DOUBLE           get_samp_freq    ( VOID ) { return ( m_samp_freq          ); } 
    DOUBLE           get_fund_freq    ( VOID ) { return ( m_fund_freq          ); }
    DOUBLE           get_acq_time     ( VOID ) { return ( m_acq_time           ); }
    LWORD            get_harmonic     ( VOID ) { return ( m_harmonic           ); }     
    LWORD            get_dsp_func     ( VOID ) { return ( m_dsp_func           ); }     
    LWORD            get_fft_cos_bin  ( VOID ) { return ( m_fft_cos_bin        ); }  
    LWORD            get_fft_sin_bin  ( VOID ) { return ( m_fft_sin_bin        ); }  
    LWORD            get_mag_fft_bin  ( VOID ) { return ( m_mag_fft_bin        ); }  
    LWORD            get_fvm_bin      ( VOID ) { return ( m_fvm_bin            ); }      
    RESBW_STATE      get_state        ( VOID ) { return ( m_st                 ); }
        
    /*-h-      VOID get_fvm ( FLOAT *data, FLOAT sin_cos[2] ) 
     * 
     *       *data    - The array of data
     *       *sin_cos - The 2 element array of sin and cosine component
     *
     *   This does a quick fvm for this TM.  We can cheat and use cached
     *   values to speed things up.  This is based upon formulas in
     *   the Cadence users manual.
     */
    VOID   get_fvm ( FLOAT *data, FLOAT sin_cos[2] ) 
        {
        sin_cos[RFMP_SIN_IDX] = 0.0;
        sin_cos[RFMP_COS_IDX] = 0.0;

        for ( LWORD i = 0; i < m_st.get_meas_samp(); i++ )
            {
            sin_cos[RFMP_SIN_IDX] += data[i] * m_sin_tab[i];
            sin_cos[RFMP_COS_IDX] -= data[i] * m_cos_tab[i];
            }
        }

    VOID cache_trig_vals ( VOID )
        {
        DOUBLE harmdbl, sampdbl, idbl, trigarg;
        harmdbl = (FLOAT)m_harmonic;
        sampdbl = (FLOAT)m_st.get_meas_samp();
        for ( LWORD i = 0; i < m_st.get_meas_samp(); i++ )
            {
            idbl = (DOUBLE)i;
            trigarg = 2 * RFMP_PI * idbl * harmdbl / sampdbl;
            m_sin_tab[i] = (FLOAT)( sin ( trigarg ) * 2.0 / sampdbl ) ; 
            m_cos_tab[i] = (FLOAT)( cos ( trigarg ) * 2.0 / sampdbl ) ; 
            }
        }

    VOID print_mode_header ()
        {
        printf ( "%-10s %-10s %-6s %-6s %-6s %-6s %-6s %-6s %-6s %-6s\n",
                 "IF FREQ", "FILTER", "DVDR", "PTS", "DSP", "HARM", "COS",
                 "SIN", "MAG", "FVM" );
        }
                 
    VOID print_mode_entry ( VOID )
        {
        // print the resbw entry
        //         IF   FILT  DIV PTS  DSP HARMONIC COS_BIN      SIN_BIN      MAG_BIN      FVM_BIN
        // ===================================================================================================================
        printf ( "%10f %-10s %6ld %6ld %-6s %6ld %6ld %6ld %6ld %6ld\n",
                  m_st.get_if_freq()  ,
                  get_RFMP_POST_PGA_FILTER_str(m_st.get_filter())  ,
                  m_st.get_divider()  ,
                  m_st.get_meas_samp(),
                  get_RFMP_DSP_MEASUREMENT_TYPE_str (m_dsp_func) ,
                  m_harmonic          ,
                  m_fft_cos_bin       ,
                  m_fft_sin_bin       ,
                  m_mag_fft_bin       ,
                  m_fvm_bin           );
                 
        }
    };

class RESBW_MODE_TAB
    {
private:
    // Only the user table requires stored and per head states
    RESBW_STATE     *m_state_data[MAX_HEAD_NUM];    // The user stored states table
    RESBW_STATE     m_save_state[MAX_HEAD_NUM];      // The user active hd table
    RESBW_TAB_ENTRY resbw_tab[RFMP_NUM_RESBW_MODES]; // The main unchanging table
    LWORD           m_num_ss;
public:
    CONSTRUCTOR RESBW_MODE_TAB ( VOID )
        {
        INT i;
        for ( i = 0; i < MAX_HEAD_NUM; i++ ) m_state_data[i] = NULL;
        }
        
    ~RESBW_MODE_TAB ( VOID )
        {
        INT i;
        for ( i = 0; i < MAX_HEAD_NUM; i++ ) delete [] m_state_data[i];
        }

    LWORD store_state   ( LWORD ss )
        {
        LWORD sts = STS_OK;
        WORD hd_idx = get_current_head() - 1;
        ss--;
        if ( ss < m_num_ss )
            {
            m_state_data[hd_idx][ss].copy(resbw_tab[RFMP_RESBW_USER].get_state());
            }
        else sts_fail ( &sts, __FILE__, __LINE__, RFMP_BAD_STORED_STATE );
        return sts;
        }

    LWORD restore_state   ( LWORD ss )
        {
        WORD hd_idx;
        RESBW_STATE st;
        LWORD sts = STS_OK;

        ss--;
        hd_idx = get_current_head() - 1;

        if ( ss < m_num_ss )
            {
            st.copy ( resbw_tab[RFMP_RESBW_USER].get_state() );
            if ( ! m_state_data[hd_idx][ss].is_equal (st) )
                 {
                 resbw_tab[RFMP_RESBW_USER].set_mode ( m_state_data[hd_idx][ss] );
                 DEBUG_( print_all_mode_entries() );
                 }
            }
        else sts_fail ( &sts, __FILE__, __LINE__, RFMP_BAD_STORED_STATE );
        return sts;
        }

    VOID activate      ( WORD head )
        {
        resbw_tab[RFMP_RESBW_USER].set_mode ( m_save_state[head-1] );
        DEBUG_( print_all_mode_entries() );
        }
        
    VOID deactivate    ( WORD head )
        {
        m_save_state[head-1].copy ( resbw_tab[RFMP_RESBW_USER].get_state() );
        }

    VOID init ( LWORD ss )
        {
        INT i;
        RESBW_STATE st[RFMP_NUM_RESBW_MODES];

        m_num_ss = ss;

        // We must be sure the constructors have been run
        for ( i = 0; i < RFMP_NUM_RESBW_MODES; i++ ) resbw_tab[i].init();
        
        // Build the resbw table
        //                              IF        FILT       DIV  PTS     DSP     HARMONIC           COS_BIN      SIN_BIN      MAG_BIN      FVM_BIN
        //                            ===================================================================================================================
        st[RFMP_RESBW_28        ].set ( 21875.0, FILTER_32KHZ, 175, 4096 );  //  RFMP_FFT ,784,              1569,        1570,        785,         RFMP_BAD_BIN 
        st[RFMP_RESBW_112       ].set ( 21875.0, FILTER_32KHZ, 175, 1024 );  //  RFMP_FFT ,196,              393,         394,         197,         RFMP_BAD_BIN 
        st[RFMP_RESBW_200       ].set ( 16200.0, FILTER_32KHZ, 160,  625 );  //  RFMP_FSVM, 81,              RFMP_BAD_BIN, RFMP_BAD_BIN, RFMP_BAD_BIN, 81          
        st[RFMP_RESBW_450       ].set ( 21875.0, FILTER_32KHZ, 175,  256 );  //  RFMP_FFT , 49,              99,          100,         50,          RFMP_BAD_BIN 
        st[RFMP_RESBW_1000      ].set ( 17000.0, FILTER_32KHZ, 160,  125 );  //  RFMP_FSVM, 17,              RFMP_BAD_BIN, RFMP_BAD_BIN, RFMP_BAD_BIN, 17          
        st[RFMP_RESBW_3125      ].set ( 21875.0, FILTER_32KHZ, 200,   32 );  //  RFMP_FFT , 7,               15,          16,          8,           RFMP_BAD_BIN 
        st[RFMP_RMS_4000        ].set ( 16200.0, FILTER_32KHZ, 160, 4000 );  //  RFMP_RMS ,RFMP_BAD_HARMONIC, RFMP_BAD_BIN, RFMP_BAD_BIN, RFMP_BAD_BIN, RFMP_BAD_BIN 
        st[RFMP_RMS_1000        ].set ( 16200.0, FILTER_32KHZ, 160, 1000 );  //  RFMP_RMS ,RFMP_BAD_HARMONIC, RFMP_BAD_BIN, RFMP_BAD_BIN, RFMP_BAD_BIN, RFMP_BAD_BIN 
        st[RFMP_RMS_4000_64K    ].set ( 16200.0, FILTER_64KHZ, 160, 4000 );  //  RFMP_RMS ,RFMP_BAD_HARMONIC, RFMP_BAD_BIN, RFMP_BAD_BIN, RFMP_BAD_BIN, RFMP_BAD_BIN 
        st[RFMP_RMS_1000_64K    ].set ( 16200.0, FILTER_64KHZ, 160, 1000 );  //  RFMP_RMS ,RFMP_BAD_HARMONIC, RFMP_BAD_BIN, RFMP_BAD_BIN, RFMP_BAD_BIN, RFMP_BAD_BIN 
        st[RFMP_RMS_NOISE       ].set ( 21875.0, FILTER_64KHZ, 175, 4096 );  //  RFMP_FFT ,784,              1569,        1570,        785,         RFMP_BAD_BIN 
        st[RFMP_RESBW_QUAD_30   ].set ( 31250.0, FILTER_64KHZ, 160, 4096 );  //  RFMP_FFT ,1024,              2049,        2050,        1025,        RFMP_BAD_BIN 
        st[RFMP_RESBW_QUAD_122  ].set ( 31250.0, FILTER_64KHZ, 160, 1024 );  //  RFMP_FFT ,256,               513,        514 ,        257,         RFMP_BAD_BIN 
        st[RFMP_RESBW_QUAD_488  ].set ( 31250.0, FILTER_64KHZ, 160,  256 );  //  RFMP_FFT , 64,               129,        130 ,        65,          RFMP_BAD_BIN 
        st[RFMP_RESBW_QUAD_3906 ].set ( 31250.0, FILTER_64KHZ, 160,   32 );  //  RFMP_FFT ,  8,                17,         18 ,         9,          RFMP_BAD_BIN 
        st[RFMP_RESBW_USER      ].set ( 21875.0, FILTER_32KHZ, 175, RFMP_MAX_SAMPLES );
        st[RFMP_RESBW_INTERNAL_1].set ( 21875.0, FILTER_32KHZ, 175, RFMP_MAX_SAMPLES );

        // Now actually setup the modes
        for ( i=0; i < RFMP_NUM_RESBW_MODES; i++ ) resbw_tab[i].set_mode (st[i]);

        // Now setup the saved state
        for ( i = 0; i < MAX_HEAD_NUM; i++ ) m_save_state[i].copy ( st[RFMP_RESBW_USER] );

        // Now allocate stored states
        for ( i = 0; i < MAX_HEAD_NUM; i++ )
            {
            if ( NULL == m_state_data[i] ) m_state_data[i] = new RESBW_STATE[ss];
            }

        DEBUG_( print_all_mode_entries() );
        }

    DOUBLE          get_samp_freq    ( RFMP_RESBW_MODE resbw ) { return ( resbw_tab[resbw].get_samp_freq() ); }
    DOUBLE          get_fund_freq    ( RFMP_RESBW_MODE resbw ) { return ( resbw_tab[resbw].get_fund_freq() ); }
    DOUBLE          get_acq_time     ( RFMP_RESBW_MODE resbw ) { return ( resbw_tab[resbw].get_acq_time() ); }
    DOUBLE          get_if_freq      ( RFMP_RESBW_MODE resbw ) { return ( resbw_tab[resbw].get_if_freq() ); }
    POST_PGA_FILTER get_filter       ( RFMP_RESBW_MODE resbw ) { return ( resbw_tab[resbw].get_filter() ); }
    LWORD           get_divider      ( RFMP_RESBW_MODE resbw ) { return ( resbw_tab[resbw].get_divider() ); }
    LWORD           get_meas_samples ( RFMP_RESBW_MODE resbw ) { return ( resbw_tab[resbw].get_meas_samp() ); }
    LWORD           get_harmonic     ( RFMP_RESBW_MODE resbw ) { return ( resbw_tab[resbw].get_harmonic() ); }
    LWORD           get_dsp_func     ( RFMP_RESBW_MODE resbw ) { return ( resbw_tab[resbw].get_dsp_func() ); }
    LWORD           get_fft_cos_bin  ( RFMP_RESBW_MODE resbw ) { return ( resbw_tab[resbw].get_fft_cos_bin() ); }
    LWORD           get_fft_sin_bin  ( RFMP_RESBW_MODE resbw ) { return ( resbw_tab[resbw].get_fft_sin_bin() ); }
    LWORD           get_mag_fft_bin  ( RFMP_RESBW_MODE resbw ) { return ( resbw_tab[resbw].get_mag_fft_bin() ); }
    LWORD           get_fvm_bin      ( RFMP_RESBW_MODE resbw ) { return ( resbw_tab[resbw].get_fvm_bin() ); } 
    VOID            get_fvm          ( RFMP_RESBW_MODE resbw, FLOAT *data, FLOAT sin_cos[2] )
                                                     { resbw_tab[resbw].get_fvm(data, sin_cos); } 

    // External API
    LWORD set_resbw_mode ( RFMP_RESBW_MODE resbw, DOUBLE if_freq, POST_PGA_FILTER filter, 
                           LWORD divider, LWORD samples )
        {
        LWORD sts = STS_OK;
        RESBW_STATE st, cur;
        
        // First check for errors
        if ( resbw > RFMP_NUM_RESBW_MODES )
            {
            sts_fail ( &sts, __FILE__, __LINE__, RFMP_SW_FAULT );
            }
        if ( (if_freq < RFMP_MIN_IF_FREQ) || (if_freq > RFMP_MAX_IF_FREQ) )
            {
            sts_fail ( &sts, __FILE__, __LINE__, RFMP_BAD_IF_FREQ );
            }
        else if ( (divider < RFMP_MIN_DIVIDER)  || (divider > RFMP_MAX_DIVIDER) )
            {
            sts_fail ( &sts, __FILE__, __LINE__, RFMP_BAD_DIVIDER );
            }
        else if ( samples > RFMP_MAX_SAMPLES )
            {
            sts_fail ( &sts, __FILE__, __LINE__, RFMP_BAD_SAMPLES );
            }

        // If the state is not the same, set a new state and create the mode
        if ( STS_OK == sts )
            {
            st.set   ( if_freq, filter, divider, samples );
            cur.copy ( resbw_tab[resbw].get_state() );
            if ( ! st.is_equal( cur ) )  resbw_tab[resbw].set_mode ( st );

            DEBUG_( printf ( "%2d %-17s ", resbw, get_RFMP_RESBW_MODE_str(resbw) ) );
            DEBUG_( resbw_tab[resbw].print_mode_entry() );
            }
        
        return sts;
        }

    VOID print_all_mode_entries ( VOID )
        {
        WORD i;
        printf ( "%-17s ", "RFMP_RESBW MODE" );
        resbw_tab[0].print_mode_header(); // any will do
        
        for ( i=0; i < RFMP_NUM_RESBW_MODES; i++ )
            {
            printf ( "%-17s ", get_RFMP_RESBW_MODE_str(i) );
            resbw_tab[i].print_mode_entry();
            }
        }
    };

// Create this static/global tab and were all set.
extern RESBW_MODE_TAB global_resbw_tab;

#endif // RESBW_MODE_TAB_HXX




