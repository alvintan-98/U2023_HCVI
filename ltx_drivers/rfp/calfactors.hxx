//////////////////////////////////////////////////////////////////////
//             Copyright 1998, LTX Corporation, Westwood, MA
//
// Author: Jerry Rubino
// calfactors.hxx  --  calfactor tables for the rfp
//
// 
//////////////////////////////////////////////////////////////////////
#ifdef CLASS_DOC
NAME
    RFP_CALFACTORS      - Manages the calfactor tables for both heads
    RFP_CALFACTOR_TABLE - Manages the calfactors per head

BASE CLASS
    NONE

DESCRIPTION

    RFP_CALFACTORS:
    ===============
    Calfactors for the rfp tm are accomplished with two separate objects.
    The RFP_DBL_LOOKUP_TAB object is the core object which accomplishes basic
    management and lookup functions on a set of calfactors for a particular
    head, calfactor type (source onetone, source twotone,...), an attenuation
    path through the module, and a port.  This object permits the following
    behaviour:
        * Calfactors consist of pairs of frequencies and calfactors.
        * Calfactor tables consist of arrays of calfactor pairs.
        * A binary search lookup algorithm provides fast calfactor lookups
          and interpolations.
        * Calfactors added from the Cadence interface are sorted and
          checked as they are added.  If there is a duplicate calfactor
          added, it is ignored.  If there is already an entry for a specific
          frequency, but the calfactor differs, a fault is thrown.
        * Calfactor lookups will not attempt to extrapolate.  A fault will
          be thrown if the input frequency is out of range.
        * Calfactor arrays are dynamically allocated and can be of any size.
          This allows for both general and focused calibrations.
        * This object knows nothing about flash memory.
        * Since the calfactor array tables are not of fixed size, a simple
          read and write format is provided which allows the data to be packed
          very tightly in an uncompressed format.  Compression might be a future
          possibility.

    The other major object involved in calfactors is the RFP_CALFACTORS
    object.  This object manages multi-dimensional arrays of
    RFP_DBL_LOOKUP_TABs.  It also manages the flash memory, which is special
    non-volatile read-write memory which stores calfactors on the rfp controller
    board.  A special flash_memcpy routine is provided which writes to flash and
    attempts to mimic the memcpy library function.  There are a couple of things
    to note here:
        * WBIF calfactors are an increment off the measure calfactor.  The wbif
          calfactor has no meaning without a complete measure calfactor.
        * Whenever a change to any part of the calfactors stored in flash is
          made, all the calfactors for that head must be read in first.  Then
          all the calfactor tables are written out all at once.
          This way, if the table sizes of the calfactors has changed, no
          stored calfactors will be corrupted.
        * The flash memory is partitioned in two, one half for each head.  This
          prevents data from one head from contaminating another.
        * The calfactors assume 16 channels of rfp.  If less than 16 channels
          are present, the calfactors for the missing channels should have no
          entries and should take up an insignificant amount of flash memory.
        * Source calfactors are input and stored in dB, while measure calfactors
          are input in dB, but stored in linear scale.  This is done because the
          ADC which measures the output does so in linear scale, and converting
          the calfactors to linear before applying them would be very
          time-consuming.  Responses to queries for measure calfactors from
          ltx-only syntax are converted back to dB before being returned.  This
          creates both an efficient driver, and a transparent interface.

REVISION HISTORY

    99-03-01   gjr     I think it works now.
    98-11-10   gjr     Created


#endif // CLASS_DOC


#ifndef RFP_CALFACTORS_HXX
#define RFP_CALFACTORS_HXX

#include "include/head_util.h"
#include "include/rfp.h"
#include "rfp_local.hxx"
#include "rfp_util.hxx"
#include "rfp_base_object.hxx"
#include "calfactor_type_tab.hxx"
          
#define RFP_FLASH_ADDR   0xc2200000 /* starting address of the calfactor FLASH memory */
#define RFP_FLASH_SIZE   0x00200000 /* 512k x 8bits x 4 chips = 8 MBytes = 0x20,0000 Bytes */
#define RFP_FLASH_PER_HD (RFP_FLASH_SIZE/MAX_HEAD_NUM)
#define RFP_DRIVER_REV   0x00000008 /* The revision of the driver */
#define WRITTEN_STAMP    0x12345678 /* Dummy constant to check if this mem has */
                                    /* been written before */

// The following macro trims a structure so it is an
// even LWORD size.  Note that the struct must have a
// pad at the end so nothing useful is cut off
#define TRUNC_SIZEOF(x)  (sizeof(LWORD) * (sizeof(x)/sizeof(LWORD)) )
          
const INT MALLOC_INCR   =   2;  // So we do not realloc on every calfactor addition
const INT NUM_HASH_BINS =  67;  // Prime or relatively prime number smaller than largest possible

struct DBL_CAL_ENTRY
    {
    DOUBLE m_dbl;
    FLOAT  m_calfactor;
    };

// This class manages a double lookup table
class RFP_DBL_LOOKUP_TAB
    {
private:
    DBL_CAL_ENTRY      *m_caltab;            // Memory address of table
    LWORD               m_num_entries;       // Number of entries
    BOOL                m_caltab_is_sorted;  // Is this lookup table sorted?
    LWORD               m_alloc_entry_slots; // Number of memory spaces available

    /*-h-  LWORD search_entries ( DOUBLE dbl, DBL_CAL_ENTRY **lo_val,
     *                            DBL_CAL_ENTRY **hi_val, DBL_CAL_ENTRY *caltab, LWORD num_entries, BOOL *is_sorted ) 
     * 
     *       dbl        - The double input to find dbl-calfactor pairs above
     *                     and below this double.
     *       **lo_val    - The pointer to the dbl-calfactor pair below the input dbl
     *       **hi_val    - The pointer to the dbl-calfactor pair above the input dbl
     *       *caltab     - The calfactor table ( nominal or real )
     *       num_entries - The number of entries
     *       *is_sorted  - Is this table sorted already?
     *
     *  This routine performs a binary search and returns pointers to
     *  double-calfactor entries above and below the input double.  If an exact
     *  match to the double is found, the hi and lo pointers are equal.
     */
    LWORD search_entries  ( DOUBLE dbl, DBL_CAL_ENTRY **lo_val,
                            DBL_CAL_ENTRY **hi_val, BOOL fault_on_extrap );

    LWORD check_for_dup_dbl ( DOUBLE dbl, DBL_CAL_ENTRY **dbl_match_ptr );
        
    // Sort routine for quicksort
    static int compare_entries (const VOID *i1,const VOID *j1)
        {
        int ret = 0;
        DBL_CAL_ENTRY *i = (DBL_CAL_ENTRY *)i1;
        DBL_CAL_ENTRY *j = (DBL_CAL_ENTRY *)j1;
        if ( i->m_dbl > j->m_dbl )  ret = 1;
        if ( i->m_dbl < j->m_dbl )  ret = -1;
        return ret;
        }

    VOID  sort_caltab ( VOID )
        {
        qsort ( m_caltab, m_num_entries, sizeof(DBL_CAL_ENTRY), RFP_DBL_LOOKUP_TAB::compare_entries );
        m_caltab_is_sorted = TRUE;
        }

public:
    RFP_DBL_LOOKUP_TAB ( VOID ) { m_caltab = NULL; clear_tab(); }
    ~RFP_DBL_LOOKUP_TAB( VOID ) { clear_tab(); }

    DBL_CAL_ENTRY *get_entry ( LWORD entry ) { return &(m_caltab[entry]); }
    LWORD get_num_entries ( VOID ) { return m_num_entries; }
    VOID  init ( VOID );
    VOID  dump ( VOID );
    VOID  clear_tab ( VOID );
    LWORD get_lookup_tab_ram_usage ( VOID )
        { return ( m_alloc_entry_slots * sizeof ( DBL_CAL_ENTRY ) ); }
    LWORD write_tab_to_adr    ( BYTE *start_adr, BYTE **end_adr,
                                BYTE *max_adr, BOOL do_write );
    LWORD load_tab_from_adr  ( BYTE *start_adr, BYTE **end_adr, BYTE *max_adr );
    LWORD get_calfactor ( DOUBLE dbl, FLOAT *calfactor,
                          BOOL interp_ok, BOOL fault_on_extrap );
    LWORD add_calfactor    ( DOUBLE dbl, FLOAT calfactor );
    };


class RFP_LOOKUP_LINK
    {
public:
    RFP_DBL_LOOKUP_TAB  m_lookup;  
    CAL_LOOKUP_PARAMS   m_lparam;    // Lookup params which are used to evaluate the match
    RFP_LOOKUP_LINK     *m_next;     // In case there is a next link in the linked list

    RFP_LOOKUP_LINK ( VOID )  
        { 
        init();
        }
    ~RFP_LOOKUP_LINK ( VOID ) { clear(); };

    LWORD init ( VOID )
        {
        LWORD sts = STS_OK;
        m_next = NULL; 
        return sts;
        }
        
    LWORD write_tab_to_adr    ( BYTE *start_adr, BYTE **end_adr,
                                BYTE *max_adr, BOOL do_write );

    LWORD load_tab_from_adr  ( BYTE *start_adr, BYTE **end_adr, BYTE *max_adr );
    LWORD get_link_ram_usage ( VOID )
        { return ( m_lookup.get_lookup_tab_ram_usage() ); }

    VOID  set_next_link ( RFP_LOOKUP_LINK *next  ) { m_next = next; }
    VOID  set_lparam    ( CAL_LOOKUP_PARAMS  *lp ) { m_lparam.set ( lp ); }
    RFP_LOOKUP_LINK    *get_next_link ( VOID ) { return m_next;    }
    CAL_LOOKUP_PARAMS  *get_lparam    ( VOID ) { return &m_lparam; }
    RFP_DBL_LOOKUP_TAB *get_lookup    ( VOID ) { return &m_lookup;  }

    VOID clear ( VOID ) 
        {
        m_lookup.clear_tab();
        m_next = NULL;
        }

    };

// This class manages a single type of calfactor
class RFP_CALTYPE_TAB
    {
private:
    LWORD                m_num_look_links[RFP_NUM_CALFACTOR_SOURCES][NUM_HASH_BINS];
    RFP_LOOKUP_LINK      *m_look_link[RFP_NUM_CALFACTOR_SOURCES][NUM_HASH_BINS];
    RFP_CALFACTOR_SOURCE m_cur_type;
        // Note: This field actually stores RFP_CALFACTOR_SOURCE's, but
        //       there is no need for more than a byte to hold this info.
        //       We are just blowing memory if we store this in 4-bytes.
    BYTE                 *m_st_state;
    LWORD                m_num_st_state;

    LWORD get_last_link ( RFP_LOOKUP_LINK *look_link,
                          RFP_LOOKUP_LINK **last_link );
    RFP_DBL_LOOKUP_TAB   *get_lookup_tab_ptr ( CAL_LOOKUP_PARAMS *lparam );
    
public:
    RFP_CALTYPE_TAB ( VOID ) 
        { 
        m_st_state = NULL;
        m_num_st_state = 0;
        m_cur_type = RFP_FLASH;
        for ( INT i = 0; i < NUM_HASH_BINS; i++ )
            {
            for ( LWORD j = 0; j < RFP_NUM_CALFACTOR_SOURCES; j++ )
                {
                m_look_link[j][i] = NULL;
                m_num_look_links[j][i] = 0;
                }
            }
        }

    ~RFP_CALTYPE_TAB( VOID )
        {
        m_num_st_state = 0;
        // Get rid of the stored states table
        if ( NULL != m_st_state )
            {
            delete [] m_st_state;
            m_st_state = NULL;
            }

        // Get rid of the lookup tables
        clear( RFP_NOMINAL );
        clear( RFP_FLASH   );
        }

    LWORD  clear  ( RFP_CALFACTOR_SOURCE src );
    LWORD init ( LWORD ss );
    LWORD get_flash_tab_sz  ( LWORD *bytes );
    LWORD write_tab_to_adr  ( BYTE *start_adr, BYTE **end_adr,
                              BYTE *max_adr, BOOL do_write );
    LWORD load_tab_from_adr ( BYTE *start_adr, BYTE **end_adr, BYTE *max_adr );
    LWORD get_calfactor     ( CAL_LOOKUP_PARAMS *lparam, BOOL interp_ok,
                              DOUBLE dbl, FLOAT *calfactor, BOOL fault_on_extrap);
    LWORD add_calfactor     ( CAL_LOOKUP_PARAMS *lparam, DOUBLE dbl, FLOAT  calfactor);
    LWORD store_state       ( LWORD ss );
    LWORD restore_state     ( LWORD ss );
    LWORD set_tab_src       ( RFP_CALFACTOR_SOURCE src );
    RFP_CALFACTOR_SOURCE  get_tab_src (VOID) { return m_cur_type; }
    VOID  dump ( VOID );
    VOID  dump_src_bin ( RFP_CALFACTOR_SOURCE cf, LWORD hash );
    LWORD get_caltype_tab_ram_usage (  RFP_CALFACTOR_SOURCE src );
    };

class RFP_FLASH_ENTRY
    {
public:
    BYTE *tab_start;
    LWORD bytes;
    LWORD checksum;

    RFP_FLASH_ENTRY ( VOID )
        {
        tab_start = NULL;
        bytes = 0;
        checksum = 0;
        }

    ~RFP_FLASH_ENTRY ( VOID ) { clear (); }
        
    LWORD calc_checksum ( VOID )
        {
        LWORD sum = 0;
        for ( LWORD i = 0; i < bytes; i++ )  sum += (LWORD)tab_start[i];
        return sum;
        }
    VOID  add_checksum ( VOID ) { checksum = calc_checksum(); }
    BOOL  checksum_ok ( VOID )
        {
        LWORD sum;
        BOOL  chk_ok; 
        sum = calc_checksum();
        chk_ok = ( checksum == sum );
        return chk_ok;
        }

    VOID clear ( VOID )
        {
        if ( NULL != tab_start  )
            {
            bytes = 0;
            checksum = 0;
            delete [] tab_start;
            tab_start = NULL;
            }
        }
        
    VOID dump ( BOOL carriage_return )
        {
        printf ( "Tab start = %lx, Bytes = %ld, Checksum = %ld",
                 (LWORD)tab_start, bytes, checksum );
        if ( carriage_return ) printf ( "\n" );
        }
        
    };

// This is a hybrid C-C++ object.  Not too pretty.
class RFP_FLASH_HEADER    // One of these per head
    {
public:
    LWORD           written_stamp;
    LWORD           driver_rev;
    LWORD           comment_blk[RFP_CAL_HDR_COMMENT_BUF_SZ];
    RFP_FLASH_ENTRY caltab[NUM_RFP_CALFACTOR_TABS];
    BYTE            twoport_setting;
    LWORD           pad        ;   // Gives this a pad to truncate if needed.
        
    RFP_FLASH_HEADER ( VOID )
        {
        driver_rev     = RFP_DRIVER_REV;
        written_stamp  = WRITTEN_STAMP;
        null_hdr (RFP_ALL_CALFACTORS);
        }
        
    ~RFP_FLASH_HEADER ( VOID ) { null_hdr(RFP_ALL_CALFACTORS); }
    
    /*-h-  LWORD add_comment ( TEXT *comment ) 
     * 
     *       *comment - The comment to add for this head
     *
     *  Adds a comment to be written to flash
     */
    LWORD add_comment ( LWORD *comment )
        {
        LWORD sts = STS_OK;
        memcpy ( comment_blk, comment, sizeof(LWORD) * RFP_CAL_HDR_COMMENT_BUF_SZ);
        return sts;
        }

    LWORD read_comment ( LWORD *comment )
        {
        LWORD sts = STS_OK;
        memcpy( comment, comment_blk, sizeof(LWORD) * RFP_CAL_HDR_COMMENT_BUF_SZ );
        return sts;
        }
        

    VOID delete_hdr ( VOID )
        {
        for ( WORD i = 0; i < NUM_RFP_CALFACTOR_TABS; i++ ) caltab[i].clear();
        }

    VOID set_twoport_setting (BYTE setting) { twoport_setting = setting; };
    BYTE get_twoport_setting (VOID) { return twoport_setting; }
        
    BOOL flash_ok_to_read ();
    LWORD null_hdr ( RFP_CALFACTOR_TAB tab_type );
    LWORD get_flash_entry ( RFP_CALFACTOR_TAB tab_type, RFP_FLASH_ENTRY **flash_entry );
    };

// small class, but might expand
class RFP_CALFACTOR_STATE
    {
private:
    BYTE              m_twoport;
public:
    RFP_CALFACTOR_STATE (VOID) { m_twoport = (BYTE)RFP_TWOPORT_12_CAL; }
    LWORD copy ( RFP_CALFACTOR_STATE &st ) { m_twoport = st.m_twoport; return STS_OK; }
    BYTE get_twoport_state (VOID) { return m_twoport; }
    LWORD set_twoport_state (BYTE twoport) { m_twoport = twoport; return STS_OK; }
    };

class RFP_CALFACTORS : public RFP_BASE_OBJECT
    {
private:
    BOOL                 m_comment_read_yet[MAX_HEAD_NUM];
    LWORD                m_flash_comment[MAX_HEAD_NUM][RFP_CAL_HDR_COMMENT_BUF_SZ];
    RFP_CALTYPE_TAB      m_cals[MAX_HEAD_NUM][NUM_RFP_CALFACTOR_TABS];
    BYTE                *m_flash_buf;
    RFP_CALFACTOR_STATE  m_cur_hd[MAX_HEAD_NUM];
    RFP_CALFACTOR_STATE *m_st_state[MAX_HEAD_NUM];
        
    BYTE *rfp_flash_start ( WORD hd );
    BYTE *rfp_flash_caltab_start ( WORD hd ) ;
    BYTE *rfp_flash_end ( WORD hd ) ;
    LWORD init_nom ( RFP_CALFACTOR_TAB tab, WORD path, FLOAT null_val,
                                 FLOAT param0 , FLOAT param1 , FLOAT param2 ,
                                 FLOAT param3 , FLOAT param4 , FLOAT param5 ,
                                 FLOAT param6 , FLOAT param7 , FLOAT param8 ,
                                 FLOAT param9 , FLOAT param10, FLOAT param11,
                                 FLOAT param12, FLOAT param13 );
    LWORD read_flash_hdr ( WORD hd, RFP_FLASH_HEADER *wr_hdr ) ;
    LWORD write_new_out_to_flash ( WORD hd, RFP_FLASH_HEADER *wr_hdr ) ;
    LWORD replace_saved_w_current ( WORD hd, RFP_CALFACTOR_TAB tab,
                                    RFP_FLASH_HEADER *wr_hdr ) ;
    LWORD get_cal_tab_into_buffer ( WORD hd, RFP_CALFACTOR_TAB tab_type,
                                    RFP_FLASH_ENTRY *flash_entry );
    LWORD get_bytes_to_write ( WORD hd, RFP_CALFACTOR_TAB tab_type, LWORD *bytes,
                               WORD max_ports, WORD max_paths) ;
    LWORD save_all_cal_tabs ( WORD hd, RFP_CALFACTOR_TAB tab, RFP_FLASH_HEADER *wr_hdr ) ;
    LWORD load_calfactors_if_possible( VOID );
    LWORD init_nominal_info ( VOID ) ;
    LWORD init_tab_info ( WORD hd, RFP_CALFACTOR_SOURCE src );
public:
    RFP_CALFACTORS ( VOID )  {}
    ~RFP_CALFACTORS ( VOID )  {}

    LWORD  clear ( WORD hd,  RFP_CALFACTOR_TAB tab_type ) ;

    LWORD  clear_single_tab ( WORD hd, RFP_CALFACTOR_TAB tab ) ;

    LWORD  clear_nominals ( WORD hd );
        
    VOID  prepare ( VOID ) ;
 
    LWORD enable ( WORD hd, RFP_CALFACTOR_SOURCE type, RFP_CALFACTOR_TAB tab ) ;

    LWORD add_flash_comment (  LWORD *comment );
    LWORD read_flash_comment ( LWORD *comment );
        
    LWORD write ( WORD hd, RFP_CALFACTOR_TAB tab ) ;

    LWORD load ( WORD hd, RFP_CALFACTOR_TAB tab ) ;

    LWORD add_nom_data_pt ( RFP_CALFACTOR_SOURCE src , RFP_CALFACTOR_TAB tab,
                            WORD hd, WORD port, WORD port2, WORD path,
                            DOUBLE freq, FLOAT gain );

    LWORD add_nom_data ( RFP_CALFACTOR_SOURCE src , RFP_CALFACTOR_TAB tab,
                         WORD hd, WORD port, WORD port2, WORD path,
                         LWORD numf , DOUBLE *f_list, LWORD numdb, FLOAT *db_gain );

    LWORD add_cal  ( RFP_CALFACTOR_TAB tab, WORD hd, CAL_LOOKUP_PARAMS *lparam,
                     DOUBLE freq, FLOAT calfactor );

    LWORD get_cal  ( RFP_CALFACTOR_TAB tab, WORD hd, CAL_LOOKUP_PARAMS *lparam,
                     DOUBLE freq, FLOAT *calfactor,
                     RFP_CALFACTOR_SOURCE src = (RFP_CALFACTOR_SOURCE)NO_ENTRY );

    LWORD get_twoport_state_is_match ( WORD hd, RFP_CALFACTOR_TAB caltab, BOOL *is_match);
    LWORD set_twoport_state ( WORD hd, RFP_CALFACTOR_TAB caltab ) ;
    RFP_CALFACTOR_TAB get_twoport_state ( WORD hd );
        
    LWORD add_oneport_calfactor ( WORD hd, RFP_CALFACTOR_TAB caltab, WORD port, WORD measpath,
                                  RFP_TONE_TYPE tone_type, WORD srcpath, WORD err_term,
                                  DOUBLE freq, FLOAT calfactor[NUM_RFP_COMPLEX_NUM] );

    LWORD add_twoport_calfactor ( WORD hd, RFP_CALFACTOR_TAB caltab, WORD measport, WORD srcport, WORD measpath,
                                  RFP_TONE_TYPE tone_type, WORD srcpath, WORD err_term,
                                  DOUBLE freq, FLOAT calfactor[NUM_RFP_COMPLEX_NUM] );

    LWORD get_oneport_calfactor ( WORD hd, RFP_CALFACTOR_TAB caltab, WORD port, WORD measpath,
                                  RFP_TONE_TYPE tone_type, WORD srcpath, WORD err_term,
                                  DOUBLE freq, FLOAT calfactor[NUM_RFP_COMPLEX_NUM],
                                  RFP_CALFACTOR_SOURCE src = (RFP_CALFACTOR_SOURCE)NO_ENTRY);

    LWORD get_twoport_calfactor ( WORD hd, RFP_CALFACTOR_TAB caltab, WORD measport, WORD srcport, WORD measpath,
                                  RFP_TONE_TYPE tone_type, WORD srcpath, WORD err_term,
                                  DOUBLE freq, FLOAT calfactor[NUM_RFP_COMPLEX_NUM],
                                  RFP_CALFACTOR_SOURCE src = (RFP_CALFACTOR_SOURCE)NO_ENTRY);

    LWORD get_user_vector_cals ( WORD hd, RFP_CALFACTOR_TAB caltab,
                                 WORD measport, WORD srcport, WORD rfpath,
                                 RFP_TONE_TYPE tone_type, WORD srcpath, DOUBLE freq,
                                 FLOAT user_cal[NUM_RFP_E_TERMS_04][NUM_RFP_COMPLEX_NUM],
                                 RFP_CALFACTOR_SOURCE src );

    LWORD adjust_twoport_cals ( WORD cals_to_get, 
                                FLOAT in_cals[RFP_MAX_TWOPORT_CORR_TERMS][NUM_RFP_COMPLEX_NUM],
                                FLOAT user_to_dut[NUM_RFP_E_TERMS_04][NUM_RFP_COMPLEX_NUM],
                                FLOAT user_fr_dut[NUM_RFP_E_TERMS_04][NUM_RFP_COMPLEX_NUM],
                                FLOAT user_thru  [NUM_RFP_E_TERMS_04][NUM_RFP_COMPLEX_NUM],
                                FLOAT adj_cals[RFP_MAX_TWOPORT_CORR_TERMS][NUM_RFP_COMPLEX_NUM] );

    LWORD adjust_oneport_cals ( WORD cals_to_get, 
                                FLOAT user_cals[NUM_RFP_E_TERMS_04][NUM_RFP_COMPLEX_NUM],
                                FLOAT cals[RFP_MAX_ONEPORT_CORR_TERMS][NUM_RFP_COMPLEX_NUM] );

    LWORD get_onetone_cal  ( WORD hd, WORD port, WORD path, DOUBLE freq,
                             FLOAT *calfactor,
                             RFP_CALFACTOR_SOURCE src = (RFP_CALFACTOR_SOURCE)NO_ENTRY );
    LWORD get_twotone_cal  ( WORD hd, WORD port, WORD path, DOUBLE freq,
                             FLOAT *calfactor,
                             RFP_CALFACTOR_SOURCE src = (RFP_CALFACTOR_SOURCE)NO_ENTRY );
    LWORD get_measure_cal  ( WORD hd, WORD port, WORD path, 
                             DOUBLE freq, DOUBLE if_freq,
                             FLOAT *calfactor,
                             RFP_CALFACTOR_SOURCE src = (RFP_CALFACTOR_SOURCE)NO_ENTRY );
    LWORD get_noise_fig_cal  ( WORD hd, WORD port, WORD path, DOUBLE freq,
                              FLOAT *calfactor,
                              RFP_CALFACTOR_SOURCE src = (RFP_CALFACTOR_SOURCE)NO_ENTRY );
    LWORD get_gain_bw_cal  ( WORD hd, WORD port, WORD path, DOUBLE freq,
                             FLOAT *calfactor,
                             RFP_CALFACTOR_SOURCE src = (RFP_CALFACTOR_SOURCE)NO_ENTRY );
  
    LWORD get_gen_mode_cal  ( WORD hd, WORD gen, WORD mode, 
                              FLOAT dbmlevel,  FLOAT *calfactor, 
                              RFP_CALFACTOR_SOURCE src = (RFP_CALFACTOR_SOURCE)NO_ENTRY );

    VOID  get_ram_used    ( RFP_CAL_STATUS *cal_sts );
    VOID  get_flash_reqd  ( RFP_CAL_STATUS *cal_sts );
    VOID  get_status      ( RFP_CAL_STATUS *cal_sts );
    LWORD renew_nominals (WORD hd) ;
        
    LWORD activate      (WORD hd) ;

    LWORD deactivate    (WORD hd) ;

    LWORD reinit        (WORD hd) ;

    LWORD store_state   ( LWORD ss ) ;
  
    LWORD restore_state ( LWORD ss ) ;

    LWORD init ( TEXT *name, LWORD ss = 0 ) ;

    LWORD init_hw       ( VOID ) ;
         
    LWORD  ltx_only_contains_reg ( LWORD id, BOOL *has_reg ) ;
 
    LWORD  ltx_only_reg_write ( LWORD id, LWORD data, LWORD mask ) ;
 
    LWORD  ltx_only_reg_read ( LWORD id, LWORD *val ) ;
    };
#endif // RFP_CALFACTORS_HXX


