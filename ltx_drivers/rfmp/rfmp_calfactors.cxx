//////////////////////////////////////////////////////////////////////
//             Copyright 1998, LTX Corporation, Westwood, MA
//
// Author: Jerry Rubino
// calfactors.cxx  --  calfactor tables for the rfmp
// 
//////////////////////////////////////////////////////////////////////
#include "rfmp_std_lib_includes.h"
#include "include/ltx_std.h"
#include "include/tm_dbx_lib.ph"
#include "include/tm_macros.h"
#include "rfmp_calfactors.hxx"
#include "rfmp_orig_nominal_data.hxx"
#include "rfmp_local.hxx"
#include "rfmp_complex_math.hxx"

// This allows a little bit of free play in the input frequency
// so numerical errors do not cause trouble
#define MIN_FREQ_SLOP 0.3 // Hz

// Manages the flash state machine
enum FLASH_CPY_MODE
    {
    FLASH_READ,
    FLASH_WRITE
    };

PRIVATE VOID flash_chip_erase (BYTE *buf);
PRIVATE LWORD flash_memcpy ( VOID *dest, VOID *src,
                             size_t bytes, FLASH_CPY_MODE mode );


// Used for returning no calfactor.  Global so it stays in scope
PRIVATE DBL_CAL_ENTRY default_var;

/*-h- LWORD get_caltab_null_val ( RFP_CALFACTOR_TAB caltab, CAL_LOOKUP_PARAMS *lparam, FLOAT *null_val ) 
 * 
 *       caltab    - The calfactor table to get the null value for
 *       *lparam   - The lookup parameters
 *       *null_val - The value of the null  calfactor
 *
 *  This returns the null calfactor value for the vector calfactor.
 *  Note that this is much more complicated than scalar null values
 *  because these go through matrix operations and must resolve to
 *  raw data after the operations.
 *  
 *  1-PORT 3-term
 *  -------------
 *  e_df  =  0  -- forward directivity
 *  e_sf  =  0  -- forward port 1 match
 *  e_rf  =  1  -- forward reflection tracking
 *  
 *  2-PORT 8-term
 *  -------------
 *   t1, t2, t7, t8 = 1 +  j0, others are 0 + j0
 *  
 *  2-PORT 12-term
 *  --------------
 *  e_sf  =  0  -- forward port 1 match
 *  e_lf  =  0  -- forward port 2 match
 *  e_rf  =  1  -- forward reflection tracking
 *  e_tf  =  1  -- forward transmission tracking
 *  e_df  =  0  -- forward directivity
 *  e_xf  =  0  -- forward leakage
 *  e_lr  =  0  -- reverse port 1 match
 *  e_sr  =  0  -- reverse port 2 match
 *  e_rr  =  1  -- reverse reflection tracking
 *  e_tr  =  1  -- reverse transmission tracking
 *  e_dr  =  0  -- reverse directivity
 *  e_xr  =  0  -- reverse leakage
 *  
 *  2-PORT 16-term
 *  --------------
 *    t1   t2  | t5   t6     -- t1, t4, t13, t16 = 1 + j0, others are 0 + j0
 *    t3   t4  | t7   t8
 *   ----------+--------
 *    t9   t10 | t13  t14
 *    t11  t12 | t15  t16
 */
PRIVATE LWORD get_caltab_null_val ( RFMP_CALFACTOR_TAB caltab,
                                    RFMP_COMPLEX_NUM real_imag,
                                    LWORD err_term,
                                    FLOAT *null_val )
    {
    LWORD sts = STS_OK;

    // default
    *null_val = 0.0;

    // Only real nulls have a nonzero value
    if ( RFMP_IMAG_NUM == (RFMP_COMPLEX_NUM)real_imag ) return sts;
    
    if ( RFMP_ONEPORT_CAL    == caltab )
        {
        if ( RFMP_03_ERF == (RFMP_E_TERMS_03)err_term )  *null_val = 1.0;
        }
    else if ( RFMP_TWOPORT_08_CAL == caltab )
        {
        if ( RFMP_08_01 == (RFMP_E_TERMS_08)err_term )  *null_val = 1.0;
        if ( RFMP_08_02 == (RFMP_E_TERMS_08)err_term )  *null_val = 1.0;
        if ( RFMP_08_07 == (RFMP_E_TERMS_08)err_term )  *null_val = 1.0;
        if ( RFMP_08_08 == (RFMP_E_TERMS_08)err_term )  *null_val = 1.0;
        }
    else if ( RFMP_TWOPORT_12_CAL == caltab )
        {
        if ( RFMP_12_RF  == (RFMP_E_TERMS_12)err_term )  *null_val = 1.0;
        if ( RFMP_12_TF  == (RFMP_E_TERMS_12)err_term )  *null_val = 1.0;
        if ( RFMP_12_RR  == (RFMP_E_TERMS_12)err_term )  *null_val = 1.0;
        if ( RFMP_12_TR  == (RFMP_E_TERMS_12)err_term )  *null_val = 1.0;
        }
    else if ( RFMP_TWOPORT_16_CAL == caltab )
        {
        if ( RFMP_16_01  == (RFMP_E_TERMS_16)err_term )  *null_val = 1.0;
        if ( RFMP_16_04  == (RFMP_E_TERMS_16)err_term )  *null_val = 1.0;
        if ( RFMP_16_13  == (RFMP_E_TERMS_16)err_term )  *null_val = 1.0;
        if ( RFMP_16_16  == (RFMP_E_TERMS_16)err_term )  *null_val = 1.0;
        }
    else if ( (RFMP_USER_ONEPORT          == caltab ) ||
              (RFMP_USER_TWOPORT_TO_DUT   == caltab ) ||
              (RFMP_USER_TWOPORT_FR_DUT   == caltab ) ||
              (RFMP_USER_TWOPORT_THRU     == caltab ) )
        {
        if (RFMP_04_S12  == (RFMP_E_TERMS_04)err_term )  *null_val = 1.0;
        if (RFMP_04_S21  == (RFMP_E_TERMS_04)err_term )  *null_val = 1.0;
        }

    return sts;
    }


////////////////////////////////////////////////////////////////////////////
//          SECTION: RFMP_DBL_LOOKUP_TAB
////////////////////////////////////////////////////////////////////////////
LWORD RFMP_DBL_LOOKUP_TAB::search_entries ( DOUBLE dbl, DBL_CAL_ENTRY **lo_val,
               DBL_CAL_ENTRY **hi_val, BOOL fault_on_extrap )
    {
    LWORD sts = STS_OK;
    INT   cur_idx;
    INT   diff_idx;
    INT   lo_idx;
    INT   hi_idx;

    // Initialize to a globally-testable value
    default_var.m_dbl       = dbl;
    default_var.m_calfactor = 0.0;   
    *hi_val = &default_var;
    *lo_val = &default_var;
    
    // These allow a little bit of free play in the input frequency
    // so numerical errors do not cause trouble
    DOUBLE dbl_hi = dbl + (MIN_FREQ_SLOP / 2);
    DOUBLE dbl_lo = dbl - (MIN_FREQ_SLOP / 2);
    
    // Gotta sort before this will work.
    if ( ! (m_caltab_is_sorted) ) sort_caltab();

    // This is a binary search algorithm.  It returns a pointer to the entry
    // below the double requested, and a pointer to the entry above the 
    // double requested.  If the double is matched exactly, the high and
    // low pointer should point to the same address.
    if ( 0 == m_num_entries )
        {
        if ( fault_on_extrap )
            {
            sts_fail ( &sts, __FILE__, __LINE__, RFMP_NO_CALFACTORS_TO_SEARCH );
            }
        }
    else
        {
        lo_idx = 0;
        hi_idx = m_num_entries-1;
        if ( dbl_lo > m_caltab[hi_idx].m_dbl )
            {
            if ( fault_on_extrap )
                {
                printf ( "dbl input = %f, stored hi dbl = %f\n",
                         dbl, m_caltab[hi_idx].m_dbl );
                sts_fail ( &sts, __FILE__, __LINE__, RFMP_FREQ_OUTSIDE_CAL_RANGE );
                }
            }
        else if ( dbl_hi < m_caltab[lo_idx].m_dbl )
            {
            if ( fault_on_extrap )
                {
                printf ( "dbl input = %f, stored low dbl = %f\n",
                         dbl, m_caltab[lo_idx].m_dbl );
                sts_fail ( &sts, __FILE__, __LINE__, RFMP_FREQ_OUTSIDE_CAL_RANGE );
                }
            }
        else  // We are cool
            {
            diff_idx = hi_idx - lo_idx;
            while ( diff_idx > 1 )
                {
                cur_idx = lo_idx + diff_idx/2;
                if ( m_caltab[cur_idx].m_dbl < dbl_lo )
                    {
                    lo_idx = cur_idx;
                    }
                else if ( m_caltab[cur_idx].m_dbl > dbl_hi )
                    {
                    hi_idx = cur_idx;
                    }
                else
                    {
                    hi_idx = cur_idx;
                    lo_idx = cur_idx;
                    }
                diff_idx = hi_idx - lo_idx;
                }

            // Now that we have one or two indices, test each case individually to see if the sought
            // value lands on one of the indices.
            if      ( (m_caltab[hi_idx].m_dbl > dbl_lo) && (m_caltab[hi_idx].m_dbl < dbl_hi) ) lo_idx = hi_idx;
            else if ( (m_caltab[lo_idx].m_dbl > dbl_lo) && (m_caltab[lo_idx].m_dbl < dbl_hi) ) hi_idx = lo_idx;

            *hi_val = &m_caltab[hi_idx];
            *lo_val = &m_caltab[lo_idx];
            }
        }
    return sts;
    }

/*-h- LWORD RFMP_DBL_LOOKUP_TAB::check_for_dup_dbl ( DOUBLE dbl, FLOAT calfactor, DBL_CAL_ENTRY **dbl_match_ptr, BOOL *both_match ) 
 * 
 *       dbl             - The double to look up
 *       **dbl_match_ptr - The pointer to pointer if the dbl matches an existing
 *                         one
 *  This function checks to see if there is a preexisting match on the
 *  dbl passed in, and if so, captures the pointer to it.  This is faster than
 *  the search routine since no sort is required.
 */
LWORD RFMP_DBL_LOOKUP_TAB::check_for_dup_dbl ( DOUBLE dbl,
                                              DBL_CAL_ENTRY **dbl_match_ptr )
    {
    LWORD sts = STS_OK;
    DBL_CAL_ENTRY  *entry = NULL;

    // These allow a little bit of free play in the input frequency
    // so numerical errors do not cause trouble
    DOUBLE dbl_hi = dbl + (MIN_FREQ_SLOP / 2);
    DOUBLE dbl_lo = dbl - (MIN_FREQ_SLOP / 2);

    *dbl_match_ptr  = NULL;

    for ( LWORD i = 0; i < m_num_entries; i++ )
        {
        entry = &(m_caltab[i]);
        // If an entry is within the tolerance, capture it in the pointer.
        if ( (entry->m_dbl < dbl_hi) && (entry->m_dbl > dbl_lo) )
            {
            *dbl_match_ptr = entry;
            break;
            }
        }
    return sts;
    }

// This initializes the class
VOID  RFMP_DBL_LOOKUP_TAB::init ( VOID )
    {
    m_caltab = NULL;
    clear_tab();
    }

VOID  RFMP_DBL_LOOKUP_TAB::dump ( VOID )
    {
    LWORD i;
    printf ( "Caltab: %ld allocated, %ld used\n",
              m_alloc_entry_slots, m_num_entries );
    for ( i = 0; i < m_num_entries; i++ )
        {
        printf ( "  Point %ld (dbl, cal) = ( %9.5f, %9.5f )\n",
                 i, m_caltab[i].m_dbl, m_caltab[i].m_calfactor );
        }
    printf ( "\n" );
    }
    
VOID  RFMP_DBL_LOOKUP_TAB::clear_tab ( VOID )
    {
    if ( NULL != m_caltab ) delete[] m_caltab;
    m_caltab = NULL;
    m_num_entries = 0;
    m_alloc_entry_slots = 0;
    m_caltab_is_sorted = FALSE;
    }

// Writes a caltab to an address in memory, which will be an
// image of the flash memory.  Note that this does not copy
// the stuff directly to flash.
LWORD RFMP_DBL_LOOKUP_TAB::write_tab_to_adr ( BYTE *start_adr, BYTE **end_adr,
                                             BYTE *max_adr, BOOL do_write )
    {
    LWORD sts = STS_OK;
    BYTE *cur_adr = NULL;
    LWORD data_sz;
    LWORD memavl;
    memavl  = (LWORD)max_adr - (LWORD)start_adr;
    data_sz = ( (sizeof(DBL_CAL_ENTRY) ) * m_num_entries) + sizeof (LWORD);
    if ( memavl < data_sz )  sts_fail ( &sts, __FILE__, __LINE__, RFMP_NOT_ENOUGH_ROOM_TO_WRITE_TAB );
    else
        {
        // copy in the number of entries
        cur_adr = start_adr;
        if ( do_write ) memcpy ( start_adr, &m_num_entries, sizeof(LWORD) );       
        cur_adr += sizeof(LWORD);
    
        // copy in the entries themselves
        if ( do_write )
            {
            memcpy ( cur_adr, m_caltab, m_num_entries * sizeof(DBL_CAL_ENTRY) );
            }
        cur_adr += m_num_entries * sizeof(DBL_CAL_ENTRY);
        *end_adr = cur_adr;
        }
    return sts;
    }

// Reads a caltab from an address in memory, which will be an
// image of the flash memory.  Note that this does not copy
// the stuff directly from flash.
LWORD RFMP_DBL_LOOKUP_TAB::load_tab_from_adr  ( BYTE *start_adr, BYTE **end_adr, BYTE *max_adr )
    {
    LWORD sts = STS_OK;
    DBL_CAL_ENTRY entry;
    BYTE  *cur_adr;
    LWORD num_entries;

    // Byte-copy in the number of entries, then the entries themselves.
    // Do not destroy any previous entries.  We do a byte-copy because
    // we do not know the byte boudaries of the memory
    if ( (start_adr + sizeof(LWORD) ) > max_adr )
        {
        sts_fail ( &sts, __FILE__, __LINE__, RFMP_NOT_ENOUGH_ROOM_TO_READ_TAB );
        }
    else
        {
        memcpy ( &num_entries, start_adr, sizeof(LWORD) );
        cur_adr = start_adr + sizeof(LWORD);
        for ( LWORD i = 0; ( (i < num_entries) && (STS_OK == sts) ) ; i++ )
            {
            if ( (cur_adr + sizeof(DBL_CAL_ENTRY) ) > max_adr )
                {
                sts_fail ( &sts, __FILE__, __LINE__, RFMP_NOT_ENOUGH_ROOM_TO_READ_TAB );
                break;
                }
            memcpy ( &entry, cur_adr,  sizeof(DBL_CAL_ENTRY) );
            cur_adr += sizeof (DBL_CAL_ENTRY);
            sts = add_calfactor ( entry.m_dbl, entry.m_calfactor );
            }
        if ( STS_OK == sts )
            {
            // Sort the table after all the additions
            *end_adr = cur_adr;
            sort_caltab();
            }
        }
    return sts;
    }

LWORD RFMP_DBL_LOOKUP_TAB::get_calfactor ( DOUBLE dbl, FLOAT *calfactor, 
                                           BOOL interp_ok, BOOL fault_on_extrap )
    {
    LWORD sts = STS_OK;
    DBL_CAL_ENTRY *lo_val;
    DBL_CAL_ENTRY *hi_val;
    DOUBLE         fraction;
    FLOAT          diffcal;

    sts = search_entries ( dbl, &lo_val, &hi_val, fault_on_extrap );

    // Now interpolate.
    if ( STS_OK == sts ) 
        {
        if ( hi_val == lo_val ) *calfactor = lo_val->m_calfactor;
        else if ( interp_ok )// Gotta interpolate
            {
            fraction = ( dbl - lo_val->m_dbl ) / ( hi_val->m_dbl - lo_val->m_dbl );
            diffcal  = hi_val->m_calfactor - lo_val->m_calfactor;
            *calfactor = lo_val->m_calfactor + ( fraction * diffcal ); 
            }
        else sts_fail ( &sts, __FILE__, __LINE__, RFMP_THIS_FREQ_NOT_CALIBRATED );
        }
    
    return sts;
    }

    
/*-h-  LWORD add_calfactor ( DOUBLE dbl, FLOAT calfactor )
 * 
 *       dbl      - The double to add
 *       calfactor - The calfactor to add
 *       TRUE      - Should we check for duplication of calfactors?(speed issue)
 *
 *  This function adds a calfactor to the calfactor table. If we
 *  have used up all the available memory in the table, we allocate some more
 *  memory and move the array to the new memory location.
 */
LWORD RFMP_DBL_LOOKUP_TAB::add_calfactor    ( DOUBLE dbl, FLOAT calfactor )
    {
    LWORD sts = STS_OK;
    DBL_CAL_ENTRY *dbl_match_ptr = NULL;  // Non-null if this matches one in the database
    DBL_CAL_ENTRY *temp;
    BOOL check_dup = TRUE;

    // This will sort the caltable and check for duplicates.
    // Override at request
    if ( check_dup ) sts = check_for_dup_dbl ( dbl, &dbl_match_ptr );

    // If the double matches a preexisting one ...
    if ( (STS_OK == sts ) && ( NULL != dbl_match_ptr ) )
        {
        // If the calfactors associated with this double do not match, overwrite
        // the calfactor, else leave everything alone.
        dbl_match_ptr->m_calfactor = calfactor;
        }
    else if (STS_OK == sts ) // Totally new calfactor
        {
        // If all the memory slots are filled, add some more
        if ( m_alloc_entry_slots == m_num_entries )
            {
            temp = new DBL_CAL_ENTRY [ m_alloc_entry_slots + MALLOC_INCR ];
            if ( NULL == temp )  sts_fail ( &sts, __FILE__, __LINE__, RFMP_MEMORY_ERROR );
            else 
                {
                if ( 0 != m_num_entries )
                    {
                    memcpy ( temp, m_caltab, m_num_entries * sizeof ( DBL_CAL_ENTRY ) );
                    delete [] m_caltab;
                    }
                m_caltab = temp;
                m_alloc_entry_slots += MALLOC_INCR;
                }
            }
        m_caltab[m_num_entries].m_dbl = dbl;
        m_caltab[m_num_entries].m_calfactor = calfactor;
        m_num_entries++;
        // Set the sort flag, but do not take the time to sort every time.
        m_caltab_is_sorted = FALSE;
        }
    return sts;
    }

////////////////////////////////////////////////////////////////////////////
//          SECTION: RFMP_LOOKUP_LINK
////////////////////////////////////////////////////////////////////////////
LWORD RFMP_LOOKUP_LINK::write_tab_to_adr    ( BYTE *start_adr, BYTE **end_adr,
                            BYTE *max_adr, BOOL do_write )
    {
    LWORD sts = STS_OK;
    BYTE *cur_adr = NULL;

    // copy in the lookup parameters
    cur_adr = start_adr + TRUNC_SIZEOF(CAL_LOOKUP_PARAMS);
    if ( cur_adr > max_adr )  sts_fail ( &sts, __FILE__, __LINE__, RFMP_NOT_ENOUGH_ROOM_TO_WRITE_TAB );
    else
        {
        if ( do_write )
            {
            memcpy ( start_adr, &m_lparam, TRUNC_SIZEOF(CAL_LOOKUP_PARAMS) );
            }

        // copy in the lookup table
        sts = m_lookup.write_tab_to_adr ( cur_adr, &cur_adr,
                                          max_adr, do_write );
        if ( STS_OK == sts ) *end_adr = cur_adr;
        }
    return sts;
    }

LWORD RFMP_LOOKUP_LINK::load_tab_from_adr  ( BYTE *start_adr, BYTE **end_adr, BYTE *max_adr )
    {
    LWORD sts = STS_OK;
    BYTE *cur_adr = NULL;

    // copy in the lookup parameters
    cur_adr = start_adr + TRUNC_SIZEOF(CAL_LOOKUP_PARAMS);
    if ( cur_adr > max_adr )
        {
        sts_fail ( &sts, __FILE__, __LINE__, RFMP_NOT_ENOUGH_ROOM_TO_READ_TAB );
        }
    else
        {
        memcpy ( &m_lparam, start_adr, TRUNC_SIZEOF(CAL_LOOKUP_PARAMS) );       

        // copy in the lookup table
        sts = m_lookup.load_tab_from_adr ( cur_adr, &cur_adr, max_adr );
        if ( STS_OK == sts ) *end_adr = cur_adr;
        }
    return sts;
    }


////////////////////////////////////////////////////////////////////////////
//          SECTION: RFMP_CALTYPE_TAB
////////////////////////////////////////////////////////////////////////////


/*-h- LWORD RFMP_CALTYPE_TAB::get_caltype_tab_ram_usage ( VOID ) 
 * 
 *  This gets the ram usage of all components below the caltype tab
 *  except for the stored states array memory, which is not related
 *  to the efficiency of the storage.
 */
LWORD RFMP_CALTYPE_TAB::get_caltype_tab_ram_usage ( RFMP_CALFACTOR_SOURCE src )
    {
    LWORD sts = STS_OK;
    RFMP_LOOKUP_LINK  *next = NULL;
    RFMP_LOOKUP_LINK  *save = NULL;
    LWORD            bytes_used = 0;

    for ( LWORD i = 0; i < (LWORD)NUM_HASH_BINS; i++ )
        {
        if ( NULL != m_look_link[src][i] ) 
            {
            next = m_look_link[src][i];
            for ( LWORD j = 0; j < m_num_look_links[src][i]; j++ )
                {
                if ( NULL == next )
                    {
                    sts_fail ( &sts, __FILE__, __LINE__, RFMP_SW_FAULT);
                    return 0;
                    }
                    
                save = next;
                next = next->get_next_link();

                bytes_used += save->get_link_ram_usage();
                bytes_used += sizeof(RFMP_LOOKUP_LINK);
                }
            
            // We should be at the end of the links.  Die if not.
            if ( NULL != next )
                {
                sts_fail ( &sts, __FILE__, __LINE__, RFMP_SW_FAULT);
                return 0;
                }
            }
        }
    return bytes_used;
    }

/*-h- LWORD RFMP_CALTYPE_TAB::get_last_link ( RFMP_LOOKUP_LINK *look_link, RFMP_LOOKUP_LINK **last_link ) 
 * 
 *       *look_link  - The starting link to look at
 *       **last_link - The last link in the chain.
 * Returns the number of links in the chain.
 */
LWORD RFMP_CALTYPE_TAB::get_last_link ( RFMP_LOOKUP_LINK *look_link,
                                       RFMP_LOOKUP_LINK **last_link )
    {
    LWORD link_num = 0;

    *last_link = look_link;
    while ( NULL != look_link )
        {
        link_num++;
        *last_link = look_link;
        look_link = look_link->get_next_link();
        }
    return link_num;
    }

/*-h- RFMP_DBL_LOOKUP_TAB *RFMP_CALTYPE_TAB::get_lookup_tab_ptr ( CAL_LOOKUP_PARAMS *lparam ) 
 * 
 *       *lparam - The parameters to match when walking the list
 *       create_if_absent - Make a new caltab if one does not exist
 *                          for this set of lparams.
 * 
 *  This routine figures out which linked list to walk, and then
 *  walks it until it finds a link with the same CAL_LOOKUP_PARAMS.
 *  If it finds such a link, it returns the pointer to the lookup tab, 
 *  else it returns NULL.
 */
RFMP_DBL_LOOKUP_TAB *RFMP_CALTYPE_TAB::get_lookup_tab_ptr ( CAL_LOOKUP_PARAMS *lparam )
    {
    LWORD hash_bin;
    CAL_LOOKUP_PARAMS *list_param;
    RFMP_LOOKUP_LINK      *cur_link  = NULL;
    RFMP_DBL_LOOKUP_TAB   *out_tab    = NULL;
    if ( NULL == lparam )       return NULL;

    // Get the right linked list to search
    hash_bin = lparam->get_hash_bin(NUM_HASH_BINS);
    cur_link = m_look_link[m_cur_type][hash_bin];

    // Walk the list until the lookup params match
    while ( NULL != cur_link )
        {
        list_param = cur_link->get_lparam();
        if ( list_param->is_match ( lparam ) )
            {
            out_tab = cur_link->get_lookup();
            break;
            }
        cur_link = cur_link->get_next_link();
        }
    return out_tab;
    }


/*-h- VOID RFMP_CALTYPE_TAB::clear ( RFMP_CALFACTOR_SOURCE src ) 
 * 
 *  Clears out the entire table. 
 */
LWORD RFMP_CALTYPE_TAB::clear ( RFMP_CALFACTOR_SOURCE src )
    {
    LWORD sts = STS_OK;
    RFMP_LOOKUP_LINK  *next = NULL;
    RFMP_LOOKUP_LINK  *save = NULL;

    for ( LWORD i = 0; i < (LWORD)NUM_HASH_BINS; i++ )
        {
        if ( NULL != m_look_link[src][i] ) 
            {
            next = m_look_link[src][i];
            for ( LWORD j = 0; j < m_num_look_links[src][i]; j++ )
                {
                if ( NULL == next )
                    {
                    sts_fail ( &sts, __FILE__, __LINE__, RFMP_SW_FAULT);
                    return  sts;
                    }
                save = next;
                next = next->get_next_link();
                save->clear();
                delete save;
                save = NULL;
                }
            
            // We should be at the end of the links.  Die if not.
            if ( NULL != next )
                {
                sts_fail ( &sts, __FILE__, __LINE__, RFMP_SW_FAULT);
                return  sts;
                }
            m_num_look_links[src][i] = 0;
            m_look_link[src][i] = NULL;
            }
        }
    return sts;
    }

/*-h- LWORD RFMP_CALTYPE_TAB::init ( LWORD ss )
 * 
 *       ss       - The number of stored states
 *
 * Inits the stored states to flash
 */
LWORD RFMP_CALTYPE_TAB::init ( LWORD ss )
    {
    LWORD sts = STS_OK;
    if ( ss > 0             ) m_st_state = new BYTE [ss];
    if ( NULL == m_st_state )
        {
        sts_fail ( &sts, __FILE__, __LINE__, RFMP_SW_FAULT);
        return sts;
        }
        
    m_num_st_state = ss;
    
    for ( LWORD i = 0; i < ss; i++ ) m_st_state[i] = (BYTE)RFMP_FLASH;
    return sts;
    }

/*-h- LWORD RFMP_CALTYPE_TAB::get_flash_tab_sz ( LWORD *bytes ) 
 * 
 *       *bytes - The number of bytes of flash this table will take up
 *
 *  This function returns the size in bytes of flash required for this table.
 */
LWORD RFMP_CALTYPE_TAB::get_flash_tab_sz  ( LWORD *bytes )
    {
    LWORD sts = STS_OK;
    BYTE *end_adr = NULL;
    BYTE *max_adr = (BYTE *)RFMP_FLASH_PER_HD;
    
    *bytes = 0;
    sts = write_tab_to_adr ( NULL, &end_adr, max_adr, FALSE );
    *bytes = (LWORD)end_adr;
    return sts;
    }

LWORD RFMP_CALTYPE_TAB::write_tab_to_adr  ( BYTE *start_adr, BYTE **end_adr,
                                           BYTE *max_adr, BOOL do_write )
    {
    LWORD sts = STS_OK;
    LWORD num_links = 0;
    BYTE *cur_adr = NULL;
    RFMP_LOOKUP_LINK  *cur_link = NULL;
    
    // Read in all the tables
    cur_adr = start_adr;
    for ( LWORD bin = 0; bin < (LWORD)NUM_HASH_BINS; bin++ )
        {
        if ( (cur_adr + sizeof(LWORD)) > max_adr )
            {
            sts_fail ( &sts, __FILE__, __LINE__, RFMP_NOT_ENOUGH_ROOM_TO_WRITE_TAB );
            break;
            }
        else  // Write out each individual table. Check it with num_links
            {
            cur_link  = m_look_link[RFMP_FLASH][bin];
            num_links = m_num_look_links[RFMP_FLASH][bin];
            if ( do_write ) memcpy ( cur_adr, &num_links, sizeof(LWORD) );
            cur_adr += sizeof(LWORD);
            for ( LWORD i = 0; i < num_links; i++ )
                {
                if ( NULL == cur_link )
                    {
                    sts_fail ( &sts, __FILE__, __LINE__, RFMP_SW_FAULT );
                    break;
                    }
                sts = cur_link->write_tab_to_adr(cur_adr, &cur_adr,
                                                 max_adr, do_write);
                if ( STS_OK != sts ) break;
                cur_link = cur_link->get_next_link();
                }
            // We should be at the end of the links.  Fault if not.
            if ( NULL != cur_link ) sts_fail ( &sts, __FILE__, __LINE__, RFMP_SW_FAULT ); 
            if ( STS_OK != sts ) break;
            }
        }

    if ( STS_OK == sts ) *end_adr = cur_adr;
    return sts;
    }

LWORD RFMP_CALTYPE_TAB::load_tab_from_adr ( BYTE *start_adr, BYTE **end_adr, BYTE *max_adr )
    {
    LWORD sts = STS_OK;
    LWORD num_links = 0;
    BYTE *cur_adr = NULL;
    CAL_LOOKUP_PARAMS *lparam = NULL;
    RFMP_DBL_LOOKUP_TAB   *tab = NULL;
    RFMP_LOOKUP_LINK  *cur_link = NULL;
    RFMP_LOOKUP_LINK  buf;
    DBL_CAL_ENTRY *entry;
    LWORD i,j;

    // Read in all the tables
    cur_adr = start_adr;
    for ( LWORD bin = 0; bin < (LWORD)NUM_HASH_BINS; bin++ )
        {
        if ( (cur_adr + sizeof(LWORD)) > max_adr )
            {
            sts_fail ( &sts, __FILE__, __LINE__, RFMP_NOT_ENOUGH_ROOM_TO_READ_TAB );
            break;
            }
        else  // Get the number of stored links.  Read each one in
              // individually and add each table 
            {
            memcpy ( &num_links, cur_adr, sizeof(LWORD) );
            cur_adr += sizeof(LWORD);
            if ( 0 != num_links )
                {
                for ( i = 0; i < num_links; i++ )
                    {
                    cur_link = &buf;

                    // Clear the link
                    sts = cur_link->init();
                    if ( STS_OK != sts ) break;

                    // Pull in the lookup table from memory
                    sts = cur_link->load_tab_from_adr ( cur_adr, &cur_adr, max_adr );
                    if ( STS_OK != sts ) break;

                    // Add each element in the lookup table to the database
                    tab = cur_link->get_lookup();
                    lparam = cur_link->get_lparam();
                                              
                    for ( j = 0; j < tab->get_num_entries(); j++ )
                        {
                        entry = tab->get_entry(j);
                        sts = add_calfactor ( lparam, entry->m_dbl,
                                              entry->m_calfactor );
                        if ( STS_OK != sts ) break;
                        }
                    if ( STS_OK != sts ) break;
                    
                    // clear the link for another round.
                    cur_link->clear();
                    }
                }
            }
        }

    if ( STS_OK == sts ) *end_adr = cur_adr;
    else ( clear ( RFMP_FLASH ) );
    
    return sts;
    }
        

LWORD RFMP_CALTYPE_TAB::get_calfactor ( CAL_LOOKUP_PARAMS *lparam, BOOL interp_ok,
                                       DOUBLE dbl, FLOAT *calfactor, BOOL fault_on_extrap)
    {
    RFMP_DBL_LOOKUP_TAB   *tab=NULL;
    LWORD sts = STS_OK;
    if ( NULL == lparam ) sts_fail ( &sts, __FILE__, __LINE__, RFMP_SW_FAULT );
    if ( STS_OK == sts )
        {
        tab = get_lookup_tab_ptr( lparam );
        if ( NULL == tab )
            {
           if (fault_on_extrap)
                {
                lparam->dump();
                sts_fail ( &sts, __FILE__, __LINE__, RFMP_NO_CALFACTORS_TO_SEARCH );
                }
            else *calfactor = 0.0;
            }
        else  sts = tab->get_calfactor ( dbl, calfactor, interp_ok, fault_on_extrap );
        RFMP_DEBUG_CALS_( dump_src_bin ( m_cur_type, lparam->get_hash_bin(NUM_HASH_BINS) ) );
        }
    return sts;
    }

LWORD RFMP_CALTYPE_TAB::add_calfactor     ( CAL_LOOKUP_PARAMS *lparam,
                                           DOUBLE dbl, FLOAT  calfactor)
    {
    LWORD hash_bin;
    RFMP_DBL_LOOKUP_TAB   *tab = NULL;
    LWORD sts = STS_OK;
    RFMP_LOOKUP_LINK *new_link  = NULL;
    RFMP_LOOKUP_LINK *last_link = NULL;

    // Add a calfactor to memory
    if ( NULL == lparam ) sts_fail ( &sts, __FILE__, __LINE__, RFMP_SW_FAULT );
    if ( STS_OK == sts )
        {
        // Get the table to add the calfactor to
        tab = get_lookup_tab_ptr( lparam );
        if ( NULL == tab )
            {
            // If one does not exist yet, create a new lookup table link
            // and hook it up to the tail of the appropriate list
            new_link = new RFMP_LOOKUP_LINK;
            if ( NULL == new_link ) sts_fail ( &sts, __FILE__, __LINE__, RFMP_MEMORY_ERROR );
            else
                {
                new_link->set_lparam ( lparam );
                tab = new_link->get_lookup();
                
                // If the head of the list exists, hook this link to its tail.
                // Else, make the new link the head of the list.
                hash_bin = lparam->get_hash_bin(NUM_HASH_BINS);
                if ( NULL != m_look_link[m_cur_type][hash_bin] )
                    {
                    get_last_link ( m_look_link[m_cur_type][hash_bin], &last_link );
                    last_link->set_next_link ( new_link );
                    }
                else  m_look_link[m_cur_type][hash_bin] = new_link;

                ++m_num_look_links[m_cur_type][hash_bin];
                }
            }

        // Now, we have a lookup tab that is connected to a hashed lookup list.
        // Add the calfactor to the lookup tab.
        if ( STS_OK == sts )
            {
            sts = tab->add_calfactor ( dbl, calfactor );
            RFMP_DEBUG_CALS_( printf ( "Adding calfactor ( %12.1f, %8.4f ) for param ", dbl, calfactor) );
            RFMP_DEBUG_CALS_( lparam->dump() );
            }

        RFMP_DEBUG_CALS_( dump_src_bin ( m_cur_type, lparam->get_hash_bin(NUM_HASH_BINS) ) );
        RFMP_DEBUG_CALS_( printf ( "\n" ) );
        }
    
    return sts;
    }

LWORD RFMP_CALTYPE_TAB::store_state       ( LWORD ss )
    {
    LWORD sts = STS_OK;
    if ( NULL == m_st_state )
        {
        sts_fail ( &sts, __FILE__, __LINE__, RFMP_SW_FAULT);
        return sts;
        }
    m_st_state[ss] = (BYTE)m_cur_type;
    return sts;
    }

LWORD RFMP_CALTYPE_TAB::restore_state     ( LWORD ss )
    {
    LWORD sts = STS_OK;
    if ( NULL == m_st_state )
        {
        sts_fail ( &sts, __FILE__, __LINE__, RFMP_SW_FAULT);
        return sts;
        }
    m_cur_type = (RFMP_CALFACTOR_SOURCE)m_st_state[ss];
    return sts;
    }

LWORD RFMP_CALTYPE_TAB::set_tab_src       ( RFMP_CALFACTOR_SOURCE src )
    {
    LWORD sts = STS_OK;
    m_cur_type = src;
    return sts;
    }

VOID  RFMP_CALTYPE_TAB::dump_src_bin ( RFMP_CALFACTOR_SOURCE cf, LWORD hash )
    {
    printf ( " Lookup List [%1d][%3ld] has %ld links, head link at addr %lx",
             cf, hash,
             m_num_look_links[cf][hash],
             (LWORD)m_look_link[cf][hash] );
    }

VOID  RFMP_CALTYPE_TAB::dump ( VOID )
    {
    printf ( "Current Calfactors are : %d\n", m_cur_type );
    for ( LWORD cf = 0; cf < RFMP_NUM_CALFACTOR_SOURCES; cf++ )
        {
        for ( LWORD hash = 0; hash < (LWORD)NUM_HASH_BINS; hash++ )
            {
            if ( (0    != m_num_look_links[cf][hash]) ||
                 (NULL != m_look_link[cf][hash]     ) )
                {
                dump_src_bin ( (RFMP_CALFACTOR_SOURCE)cf, hash );
                printf ( "\n" );
                }
            }
        }
    }


////////////////////////////////////////////////////////////////////////////
//          SECTION: RFMP_FLASH_HEADER
////////////////////////////////////////////////////////////////////////////
LWORD RFMP_FLASH_HEADER::null_hdr ( RFMP_CALFACTOR_TAB tab)
    {
    LWORD sts = STS_OK;
    if ( RFMP_ALL_CALFACTORS == tab ) 
        {
        for ( WORD i = 0; i < NUM_RFMP_CALFACTOR_TABS; i++ )
            {
            null_hdr ( (RFMP_CALFACTOR_TAB)i );
            }
        }
    else if ( RFMP_NO_CALFACTORS == tab ) tab = tab; // do nothing
    else if ( NUM_RFMP_CALFACTOR_TABS > tab ) caltab[tab].tab_start = NULL;
    else  sts_fail ( &sts, __FILE__, __LINE__, RFMP_SW_FAULT);
    return sts;
    }

LWORD RFMP_FLASH_HEADER::get_flash_entry ( RFMP_CALFACTOR_TAB tab,
                                         RFMP_FLASH_ENTRY **flash_entry )
    {
    LWORD sts = STS_OK;
    if ( RFMP_IS_REAL_CALTAB(tab) ) *flash_entry = &caltab[tab];
    else  sts_fail ( &sts, __FILE__, __LINE__, RFMP_SW_FAULT);
    return sts;
    }

BOOL RFMP_FLASH_HEADER::flash_ok_to_read ()       
    {
    BOOL ok_to_read;

    DEBUG_NF (printf ( "Written stamp: Driver = %ld, Flash = %ld\n", (LWORD)WRITTEN_STAMP, written_stamp) );
    DEBUG_NF (printf ( "Driver rev   : Driver = %ld, Flash = %ld\n", (LWORD)RFMP_DRIVER_REV, driver_rev  ) );

    ok_to_read = ( (WRITTEN_STAMP == written_stamp) &&
                   (RFMP_DRIVER_REV == driver_rev  ) );
    DEBUG_(if ( ! ok_to_read ) printf ( "Flash never written to yet\n" ) );
    return ok_to_read;
    //        return FALSE;  // Just an experiment
    }

////////////////////////////////////////////////////////////////////////////
//          SECTION: RFMP_CALFACTORS
////////////////////////////////////////////////////////////////////////////
BYTE *RFMP_CALFACTORS::rfmp_flash_start ( WORD hd )
    {
    BYTE   *flash_start;
    flash_start = (BYTE *)( m_flash_buf + ((hd-1) * RFMP_FLASH_PER_HD) );
    return flash_start;
    }

BYTE *RFMP_CALFACTORS::rfmp_flash_caltab_start ( WORD hd )
    {
    BYTE   *caltab_start;
    caltab_start = (BYTE *)( (LWORD)rfmp_flash_start(hd) + TRUNC_SIZEOF(RFMP_FLASH_HEADER) );
    return caltab_start;
    }

BYTE *RFMP_CALFACTORS::rfmp_flash_end ( WORD hd )
    {
    BYTE   *flash_end;
    flash_end = (BYTE *)( m_flash_buf + ((hd) * RFMP_FLASH_PER_HD) - 1);
    return flash_end;
    }

// Init the software with nominals and other params as needed.
LWORD RFMP_CALFACTORS::add_nom_data_pt ( RFMP_CALFACTOR_SOURCE src , RFMP_CALFACTOR_TAB tab,
                                         WORD hd, WORD port, WORD port2, WORD path,
                                         DOUBLE freq, FLOAT gain )
    {
    LWORD sts = STS_OK;
    CAL_LOOKUP_PARAMS  lp;
    RFMP_CALFACTOR_SOURCE cur_src ;
    if ( path >= global_cal_infotab.get_path1(tab) )
        {
        sts_fail ( &sts, __FILE__, __LINE__, RFMP_SW_FAULT);
        return sts;
        }
    if ( ! RFMP_IS_REAL_CALTAB(tab) )
        {
        sts_fail ( &sts, __FILE__, __LINE__, RFMP_SW_FAULT);
        return sts;
        }

    if      ( RFMP_FLASH   == src ) if ( ! global_cal_infotab.get_use_flash   (tab) )
        {
        sts_fail ( &sts, __FILE__, __LINE__, RFMP_SW_FAULT);
        return sts;
        }
    else if ( RFMP_NOMINAL == src ) if ( ! global_cal_infotab.get_use_nominals(tab) )
        {
        sts_fail ( &sts, __FILE__, __LINE__, RFMP_SW_FAULT);
        return sts;
        }
    else                   
        {
        sts_fail ( &sts, __FILE__, __LINE__, RFMP_SW_FAULT);
        return sts;
        }
    
    if ( (port  > global_cal_infotab.get_port1(tab)) ||
         (port2 > global_cal_infotab.get_port2(tab)) )
        {
        sts_fail ( &sts, __FILE__, __LINE__, RFMP_SW_FAULT );
        return sts;
        }
    
    lp.path1 = path;
    
    // Save the current src ptr before setting it
    cur_src = m_cals[hd-1][tab].get_tab_src();
    m_cals[hd-1][tab].set_tab_src ( src );
    lp.port1 = port;
    lp.port2 = port2;

    for ( lp.path2 = 0; lp.path2 < global_cal_infotab.get_path2(tab); lp.path2++ )
        {
        for ( lp.err_term = 0; lp.err_term < global_cal_infotab.get_err_term(tab); lp.err_term++ )
            {
            for ( lp.src_path_type = 0; lp.src_path_type < global_cal_infotab.get_src_path_type(tab); lp.src_path_type++ )
                {
                for ( lp.real_imag = 0; lp.real_imag < global_cal_infotab.get_real_imag(tab); lp.real_imag++ )
                    {
                    sts = m_cals[hd-1][tab].add_calfactor(&lp, freq, gain );
                    if ( STS_OK != sts )
                        {
                        m_cals[hd-1][tab].set_tab_src ( cur_src );
                        return sts;
                        }
                    }
                }
            }
        }

    // Set the src pointer back
    m_cals[hd-1][tab].set_tab_src ( cur_src );
    return sts;
    }

// Init the software with nominals and other params as needed.
LWORD RFMP_CALFACTORS::add_nom_data ( RFMP_CALFACTOR_SOURCE src , RFMP_CALFACTOR_TAB tab,
                                      WORD hd, WORD port, WORD port2, WORD path,
                                      LWORD numf , DOUBLE *f_list, LWORD numdb, FLOAT *db_gain )
    {
    LWORD sts = STS_OK;
    if ( numf != numdb )
        {
        sts_fail ( &sts, __FILE__, __LINE__, RFMP_SW_FAULT);
        printf ("Numf(%ld) != Numdb(%ld), src = %d, tab = %d, path = %d\n",
                numf,numdb,src,tab,path);
        return sts;
        }
    for ( LWORD i = 0; i < numf; i++ )
        {
        sts = add_nom_data_pt ( src, tab, hd, port, port2, path, f_list[i], db_gain[i] );
        //        printf ( "    add_nom_data_pt ( %5d, %5d, %5d, %20e, %20e );\n",
        //       src, tab, path, f_list[i], db_gain[i] );
        if ( STS_OK != sts )  return sts;
        }
    return sts;
    }

LWORD  RFMP_CALFACTORS::clear_nominals ( WORD hd )
    {
    LWORD sts = STS_OK;
    LWORD i;
    
    for ( i = 0; i < NUM_RFMP_CALFACTOR_TABS; i++ )
        {
        m_cals[hd-1][i].clear ( RFMP_NOMINAL );
        }
    return sts;
    }

LWORD  RFMP_CALFACTORS::clear ( WORD hd,  RFMP_CALFACTOR_TAB tab_type )
    {
    LWORD sts = STS_OK;
    LWORD i;
    
    if ( RFMP_ALL_CALFACTORS == tab_type )
        {// recurse on each type
        for ( i = 0; i < NUM_RFMP_CALFACTOR_TABS; i++ )
            {
            sts = clear ( hd, (RFMP_CALFACTOR_TAB) i );
            if ( STS_OK != sts ) break;
            }
        }
    else
        {
        m_cals[hd-1][tab_type].clear ( RFMP_FLASH );
        }
    return sts;
    }
    

VOID  RFMP_CALFACTORS::prepare ( VOID ) {}

LWORD  RFMP_CALFACTORS::read_flash_hdr ( WORD hd, RFMP_FLASH_HEADER *wr_hdr )
    {
    LWORD sts = STS_OK;
    sts = flash_memcpy ( wr_hdr, rfmp_flash_start(hd),
                         TRUNC_SIZEOF ( RFMP_FLASH_HEADER ), FLASH_READ );

    // If there is no comment yet, save the one from flash in
    // the comment buffer.
    if ( (NO == m_comment_read_yet[hd-1]) && (STS_OK == sts) )
        {
        sts = wr_hdr->read_comment ( m_flash_comment[hd-1] );
        m_comment_read_yet[hd-1] = YES;
        }
    return sts;
    }


// Loads calfactors from flash to memory
LWORD RFMP_CALFACTORS::load ( WORD hd, RFMP_CALFACTOR_TAB tab_type )
    {
    LWORD sts = STS_OK;
    BYTE *start_adr = NULL;
    BYTE *end_adr = NULL;
    BYTE *max_adr = NULL;
    RFMP_FLASH_HEADER *wr_hdr = NULL;
    RFMP_FLASH_ENTRY *flash_entry;
    BYTE *buf = NULL;
    RFMP_CALFACTOR_SOURCE save_src;
    LWORD i;

    wr_hdr = new (RFMP_FLASH_HEADER);
    if ( NULL == wr_hdr )
        {
        sts_fail ( &sts, __FILE__, __LINE__, RFMP_MEMORY_ERROR );
        return(sts);
        }

    if ( RFMP_ALL_CALFACTORS == tab_type )
        {// recurse on each type
        for ( i = 0; i < NUM_RFMP_CALFACTOR_TABS; i++ )
            {
            sts = load ( hd, (RFMP_CALFACTOR_TAB) i );
            if ( STS_OK != sts ) break;
            }
        }
    else if ( RFMP_IS_REAL_CALTAB(tab_type) )
        {
        if ( STS_OK == sts ) sts = read_flash_hdr ( hd, wr_hdr );
        if ( STS_OK == sts ) wr_hdr->get_flash_entry ( tab_type, &flash_entry );
        }

    // Read the calfactors from flash into a buffer.  Then load them from the
    // buffer into the caltables.  Do it on a table by table basis.
    if ( ( RFMP_IS_REAL_CALTAB(tab_type)                               ) &&
         ( TRUE     == wr_hdr->flash_ok_to_read()                 ) &&
         ( TRUE     == global_cal_infotab.get_use_flash(tab_type) ) &&
         ( 0        != flash_entry->bytes                         ) &&
         ( STS_OK   == sts                                        ) )
        {
        buf = new BYTE [flash_entry->bytes];
        if ( NULL == buf ) sts_fail ( &sts, __FILE__, __LINE__, RFMP_MEMORY_ERROR );
        else
            {
            sts = flash_memcpy ( buf, flash_entry->tab_start,
                                 flash_entry->bytes,
                                 FLASH_READ);
            if ( STS_OK == sts )
                {
                flash_entry->tab_start = buf;  // Point to the buffer for checksum_ok()
                if ( ! flash_entry->checksum_ok() )
                    {
                    sts_fail ( &sts, __FILE__, __LINE__, RFMP_BAD_FLASH_CHECKSUM );
                    printf ( "Tab type is %ld: ", (LWORD)tab_type );
                    flash_entry->dump ( YES );
                    }
                }
            // Set the caltable to flash, load the calfactors, and set it back
            // to whatever it was.
            if ( STS_OK == sts )
                {
                start_adr = buf;
                max_adr   = start_adr + flash_entry->bytes;
                save_src  = m_cals[hd-1][tab_type].get_tab_src();
                if ( STS_OK == sts ) sts = m_cals[hd-1][tab_type].set_tab_src(RFMP_FLASH);
                if ( STS_OK == sts ) sts = m_cals[hd-1][tab_type].load_tab_from_adr ( start_adr, &end_adr, max_adr );
                if ( STS_OK == sts ) sts = m_cals[hd-1][tab_type].set_tab_src(save_src);
                }
            delete [] buf;
            buf = NULL;
            }
        }
    delete wr_hdr; wr_hdr = NULL;
    return sts;
    }


// This command sets the current cal table to flash, nominal, or null.
// It also will enable the calfactor table requested if it is not enableed.
LWORD RFMP_CALFACTORS::enable ( WORD hd, RFMP_CALFACTOR_SOURCE type, RFMP_CALFACTOR_TAB tab )
    {
    LWORD sts = STS_OK;
    LWORD i;

    if ( RFMP_ALL_CALFACTORS == tab )
        {// recurse on each type
        for ( i = 0; i < NUM_RFMP_CALFACTOR_TABS; i++ )
            {
            sts = enable ( hd, type, (RFMP_CALFACTOR_TAB) i );
            if ( STS_OK != sts ) break;
            }
        }
    else if ( RFMP_IS_REAL_CALTAB(tab) )
        {
        // We can do this if it is not nominals or if the table can use nominals
        if ( (RFMP_NOMINAL != type            ) ||
             (global_cal_infotab.get_use_nominals(tab)) )
            {
            m_cals[hd-1][tab].set_tab_src(type);
            }
        else if ( (RFMP_NOMINAL == type) &&
                  (! global_cal_infotab.get_use_nominals(tab)) )
            {
            // If we can not use nominals, then use null calfactors.
            m_cals[hd-1][tab].set_tab_src(RFMP_NULL_CAL);
            }
        }
    return sts;
    }

/*-h- LWORD RFMP_CALFACTORS::add_flash_comment ( LWORD *comment ) 
 * 
 *       *comment - The comment to add to flash
 *
 *  This function adds a comment to flash and writes it out.
 */
LWORD RFMP_CALFACTORS::add_flash_comment ( LWORD *comment )
    {
    LWORD sts = STS_OK;
    WORD  hd = get_current_head();
    WORD  hd_index = hd - 1;

    memcpy ( m_flash_comment[hd_index],
             comment,
             sizeof(LWORD) * RFMP_CAL_HDR_COMMENT_BUF_SZ );
    m_comment_read_yet[hd_index] = YES;
    
    // Now write the comment to flash, but do not save any calfactors
    sts = write ( hd,  RFMP_NO_CALFACTORS );
    
    return sts;
    }

/*-h- LWORD RFMP_CALFACTORS::read_flash_comment ( LWORD *comment ) 
 * 
 *       *comment - The array to capture the comment in
 *
 *  This function captures a comment from the buffer that is
 *  read from flash or is to be written to flash.
 */
LWORD RFMP_CALFACTORS::read_flash_comment ( LWORD *comment )
    {
    LWORD sts = STS_OK;
    WORD  hd_index = get_current_head() - 1;
    
    memcpy( comment,
            m_flash_comment[hd_index],
            sizeof(LWORD) * RFMP_CAL_HDR_COMMENT_BUF_SZ );
    return sts;
    }

// Write all real calfactors to flash.
// All in all, this turns out to be a pretty complex operation.
// In order to be able to just write out a single table, we have to:
//     *  Save all the cal tables that are not being written into a
//        local buffer from flash to protect them from being overwritten.
//     *  Write a copy of the current calfactors for the table that needs
//        to be written in the local buffer.
//     *  Add any comments to the flash header 
//     *  Write the new calfactor data and header out to flash.
LWORD RFMP_CALFACTORS::write ( WORD cur_hd, RFMP_CALFACTOR_TAB tab )
    {
    RFMP_FLASH_HEADER *cur_hdr[MAX_HEAD_NUM];
    LWORD sts = STS_OK;
    WORD hd_idx, hd_idx2, hd;
    
    DBX_BEGIN ("RFMP_CALFACTORS::write");
    for (hd_idx = 0; hd_idx < MAX_HEAD_NUM; hd_idx++)
        {
        cur_hdr[hd_idx] = new (RFMP_FLASH_HEADER);
        if ( NULL == cur_hdr[hd_idx] )
            {
            for (hd_idx2 = 0; hd_idx2 < hd_idx; hd_idx2++)   delete cur_hdr[hd_idx2];
            sts_fail ( &sts, __FILE__, __LINE__, RFMP_MEMORY_ERROR );
            return(sts);
            }
        }

    for (hd_idx = 0; hd_idx < MAX_HEAD_NUM; hd_idx++)
        {
        hd = hd_idx+1;
       if ( STS_OK == sts )
            {
            if (cur_hd == (hd)) sts = save_all_cal_tabs (hd,                tab, cur_hdr[hd_idx]);
            else                sts = save_all_cal_tabs (hd, RFMP_NO_CALFACTORS, cur_hdr[hd_idx]);       
            }
        if ( STS_OK == sts )
            {
            if (cur_hd == (hd)) sts = replace_saved_w_current ( hd,                tab, cur_hdr[hd_idx] );
            else                sts = replace_saved_w_current ( hd, RFMP_NO_CALFACTORS, cur_hdr[hd_idx] );
            }
        }

    if ( STS_OK == sts ) flash_chip_erase (m_flash_buf);

    for (hd_idx = 0; hd_idx < MAX_HEAD_NUM; hd_idx++)
        {
        hd = hd_idx+1;
        if ( STS_OK == sts )
            {
            sts = write_new_out_to_flash ( hd, cur_hdr[hd_idx] );
            }
        cur_hdr[hd_idx]->delete_hdr();   // Deletes all allocated memory
        delete cur_hdr[hd_idx];
        cur_hdr[hd_idx] = NULL;
        }

    DBX_END ();
    return sts;
    }

// This writes out the write header to flash.  At this point, the write header
// should have an exact image of the data to be written to flash.
// After we write out the data, we write a header which is referenced to the
// flash memory, and free the local flash header buffers.
LWORD RFMP_CALFACTORS::write_new_out_to_flash ( WORD hd, RFMP_FLASH_HEADER *wr_hdr )
    {
    LWORD sts = STS_OK;
    BYTE *cur_adr;
    cur_adr = rfmp_flash_caltab_start ( hd );
    RFMP_FLASH_HEADER *fl_hdr = NULL;
    DBX_BEGIN ("RFMP_CALFACTORS::write_new_out_to_flash");

    fl_hdr = new (RFMP_FLASH_HEADER);
    if ( NULL == fl_hdr )
        {
        sts_fail ( &sts, __FILE__, __LINE__, RFMP_MEMORY_ERROR );
        return(sts);
        }

    // This is not filled in by the constructor
    fl_hdr->add_comment ( m_flash_comment[hd-1] );
    
    // Copy buffer out to flash.  Free the allocated memory and reassign
    // the real flash start address to the header.
    for ( LWORD i = 0; i < NUM_RFMP_CALFACTOR_TABS; i++ )
        {
        if ( global_cal_infotab.get_use_flash( (RFMP_CALFACTOR_TAB) i ) )
            {
            sts = flash_memcpy ( cur_adr, wr_hdr->caltab[i].tab_start,
                                 wr_hdr->caltab[i].bytes, FLASH_WRITE );
            fl_hdr->caltab[i].tab_start = cur_adr;
            fl_hdr->caltab[i].bytes     = wr_hdr->caltab[i].bytes;
            fl_hdr->caltab[i].checksum  = wr_hdr->caltab[i].checksum;
            cur_adr = (BYTE *)( (LWORD)cur_adr + fl_hdr->caltab[i].bytes );
            }
        if ( STS_OK != sts ) break;
        }
    
    // Now save the twoport setting and write the header info to flash
    fl_hdr->set_twoport_setting( m_cur_hd[hd-1].get_twoport_state() );
    if ( STS_OK == sts )
        {
        sts = flash_memcpy ( rfmp_flash_start(hd), fl_hdr,
                             TRUNC_SIZEOF ( RFMP_FLASH_HEADER ), FLASH_WRITE );
        }
    
    delete fl_hdr;
    fl_hdr = NULL;
    DBX_END ();
    return sts;
    }

// This goes into the passed in write header and
//      1) Finds out how many bytes need to be written out to flash for this table
//      2) Allocates a buffer to hold the data going to flash
//      3) Copies the data from the caltable into this buffer
LWORD RFMP_CALFACTORS::replace_saved_w_current ( WORD hd, RFMP_CALFACTOR_TAB tab,
                                                RFMP_FLASH_HEADER *wr_hdr )
    {
    LWORD sts = STS_OK;
    RFMP_FLASH_ENTRY   *flash_entry = NULL;
    LWORD bytes = 0;
    RFMP_CALFACTOR_SOURCE save_src;
    DBX_BEGIN ("RFMP_CALFACTORS::replace_saved_w_current");

    if ( RFMP_ALL_CALFACTORS == tab )
        {// recurse on each type
        for ( LWORD i = 0; i < NUM_RFMP_CALFACTOR_TABS; i++ )
            {
            sts = replace_saved_w_current ( hd, (RFMP_CALFACTOR_TAB) i, wr_hdr );
            if ( STS_OK != sts ) break;
            }
        }
    else if ( RFMP_NO_CALFACTORS == tab );
    else
        {
        if ( global_cal_infotab.get_use_flash( tab ) )
            {
            // Set src to flash, do stuff, then restore 
            save_src = m_cals[hd-1][tab].get_tab_src();
            if ( STS_OK == sts ) sts = m_cals[hd-1][tab].set_tab_src(RFMP_FLASH);
            if ( STS_OK == sts ) sts = m_cals[hd-1][tab].get_flash_tab_sz  ( &bytes );
            
            if ( STS_OK == sts )
                {
                wr_hdr->get_flash_entry ( tab, &flash_entry );
                flash_entry->bytes = bytes;
                flash_entry->tab_start = new BYTE [bytes];
                if ( NULL == flash_entry->tab_start )
                    {
                    sts_fail ( &sts, __FILE__, __LINE__, RFMP_MEMORY_ERROR );
                    flash_entry->bytes = 0;
                    }
                else
                    {
                    sts = get_cal_tab_into_buffer ( hd, tab, flash_entry );
                    flash_entry->add_checksum();
                    }
                }
            // Restore the calfactor mode to whatever it was
            if ( STS_OK == sts ) sts = m_cals[hd-1][tab].set_tab_src(save_src);
            }
        }
    
    DBX_END ();
    return sts;
    }

// This function copies the data out of the calfactor tables into the
// local flash entry buffer.  
LWORD RFMP_CALFACTORS::get_cal_tab_into_buffer ( WORD hd, RFMP_CALFACTOR_TAB tab_type, 
           RFMP_FLASH_ENTRY *flash_entry )
    {
    RFMP_CALFACTOR_SOURCE save_src;
    LWORD sts = STS_OK;
    BYTE *start_adr = NULL;
    BYTE *end_adr   = NULL;
    BYTE *max_adr   = NULL;

    start_adr = flash_entry->tab_start;
    max_adr   = (BYTE *)( (LWORD)start_adr + flash_entry->bytes );

    // Since this is exclusively for flash, set it to flash,
    // do stuff, then restore 
    save_src  = m_cals[hd-1][tab_type].get_tab_src();
    if ( STS_OK == sts ) sts = m_cals[hd-1][tab_type].set_tab_src(RFMP_FLASH);
    if ( STS_OK == sts ) sts = m_cals[hd-1][tab_type].write_tab_to_adr (
                                   start_adr, &end_adr, max_adr, TRUE );
    if ( STS_OK == sts ) sts = m_cals[hd-1][tab_type].set_tab_src(save_src);
                    
    return sts;
    }


/*-h- LWORD RFMP_CALFACTORS::save_all_cal_tabs ( WORD hd, RFMP_CALFACTOR_TAB tab, RFMP_FLASH_HEADER *wr_hdr ) 
 * 
 *       hd      - The head we are on
 *       tab     - The table which is being saved to flash
 *       *wr_hdr - The header which holds the flash info
 *
 *  Ok, here is the deal.  When we want to save the calfactors to flash, we are
 *  saving either all the tables, one specific table, or no tables.  This
 *  routine saves all the existing flash tables that are NOT the table we are
 *  saving from memory.
 */
LWORD RFMP_CALFACTORS::save_all_cal_tabs ( WORD hd, RFMP_CALFACTOR_TAB tab,
                                          RFMP_FLASH_HEADER *wr_hdr )
    {
    LWORD sts = STS_OK;
    RFMP_FLASH_HEADER *save_hdr = NULL;
    LWORD bytes = 0;
    LWORD i;
    DBX_BEGIN ("RFMP_CALFACTORS::save_all_cal_tabs");
     
    save_hdr = new (RFMP_FLASH_HEADER);
    if ( NULL == save_hdr )
        {
        sts_fail ( &sts, __FILE__, __LINE__, RFMP_MEMORY_ERROR );
        return(sts);
        }

    // Get the header info
    sts = read_flash_hdr ( hd, wr_hdr );
    if (FALSE == wr_hdr->flash_ok_to_read() )
        {
        for ( i = 0; i < NUM_RFMP_CALFACTOR_TABS; i++ ) wr_hdr->caltab[i].bytes = 0;
        }

    if ( STS_OK == sts ) *save_hdr = *wr_hdr;
    
    // Init the table start fields back to NULL
    wr_hdr->null_hdr ( RFMP_ALL_CALFACTORS );
    
    // Copy the flash data to allocated buffers.  Store the buffer pointers
    // in the passed in flash header. 
    if ( (tab != RFMP_ALL_CALFACTORS)    &&
         (TRUE == wr_hdr->flash_ok_to_read() ) &&
         (STS_OK == sts)                )
        {
        for ( i = 0; i < NUM_RFMP_CALFACTOR_TABS; i++ )
            {
            if ( (tab != (RFMP_CALFACTOR_TAB)i) &&
                 (TRUE == global_cal_infotab.get_use_flash((RFMP_CALFACTOR_TAB)i)) )
                {
                bytes = wr_hdr->caltab[i].bytes;
                wr_hdr->caltab[i].tab_start = new BYTE [bytes];
                if ( NULL == wr_hdr->caltab[i].tab_start )
                    {
                    sts_fail ( &sts, __FILE__, __LINE__, RFMP_MEMORY_ERROR );
                    wr_hdr->caltab[i].bytes = 0;
                    }
                else   sts = flash_memcpy ( wr_hdr->caltab[i].tab_start,
                                            save_hdr->caltab[i].tab_start,
                                            bytes, FLASH_READ );
                }
            }
        }
    
    delete save_hdr;
    save_hdr = NULL;
    DBX_END ();
    return sts;
    }

/*-h- LWORD RFMP_CALFACTORS::add_cal ( RFMP_CALFACTOR_TAB tab, WORD hd, CAL_LOOKUP_PARAMS *lparam, DOUBLE freq, FLOAT calfactor ) 
 * 
 *       tab       - The calfactor table to use
 *       hd        - The current head
 *       *lparam   - The lookup parameters
 *       freq      - The frequency 
 *       calfactor - The calfactor to add
 *
 *  This function adds a calfactor/frequency pair to the actual calfactors.
 */
LWORD RFMP_CALFACTORS::add_cal  ( RFMP_CALFACTOR_TAB tab, WORD hd,
                                 CAL_LOOKUP_PARAMS *lparam, DOUBLE freq, FLOAT calfactor )
    {
    LWORD sts = STS_OK;
    RFMP_CALFACTOR_SOURCE save = (RFMP_CALFACTOR_SOURCE)NO_ENTRY;
    CAL_LOOKUP_PARAMS lp_local;

    // Copy lparam into a local copy
    lp_local.set ( lparam );
    
    // If this is a calfactor table we mess with, then
    //    1) Make sure we are using FLASH calfactors and save the current 
    //    2) Add the calfactor to memory
    //    3) Set the calfactors we are using back to whatever we saved.
    if ( RFMP_IS_REAL_CALTAB(tab) )
        {
        // If it is the gen_level_cal, we overload the 'port' argument which
        // typically goes from 1-16 with 'gen' which goes from 0-3.  Bumping it
        // up one makes it go from 1-4, which maps better.
        if ( RFMP_GEN_LEVEL_CAL == tab )
            {
            lp_local.port1 += 1;
            }
        save = m_cals[hd-1][tab].get_tab_src();
        sts = m_cals[hd-1][tab].set_tab_src( RFMP_FLASH );
        if ( STS_OK != sts ) return sts;

        RFMP_DEBUG_CALS_( printf("Adding calfactor head %d, type %d", hd, tab) );
        sts = m_cals[hd-1][tab].add_calfactor ( &lp_local, freq, calfactor );
        RFMP_DEBUG_CALS_( printf("\n") );

        sts = m_cals[hd-1][tab].set_tab_src( save );
        }
    else if ( RFMP_NO_CALFACTORS ); // accept this case, but do nothing
    else    sts_fail ( &sts, __FILE__, __LINE__, RFMP_SW_FAULT );    
    return sts;
    }


// Put the NULL_CAL interface here
LWORD RFMP_CALFACTORS::get_cal  ( RFMP_CALFACTOR_TAB tab, WORD hd, 
                                 CAL_LOOKUP_PARAMS *lparam, DOUBLE freq, 
                                 FLOAT *calfactor, RFMP_CALFACTOR_SOURCE src )
    {
    LWORD sts = STS_OK;
    BOOL  interp_ok;
    RFMP_CALFACTOR_SOURCE save = (RFMP_CALFACTOR_SOURCE)NO_ENTRY;
    CAL_LOOKUP_PARAMS lp_local;
    BOOL  fault_on_extrap;
    WORD  tm_port;

    // Copy lparam into a local copy since we change it
    lp_local.set ( lparam );

    // If we do not want the default calfactor source, save the current
    // source and set to the source we want
    if ( (RFMP_CALFACTOR_SOURCE)NO_ENTRY != src )
        {
        save = m_cals[hd-1][tab].get_tab_src();
        sts = m_cals[hd-1][tab].set_tab_src( src );
        }

    // Get the calfactor for the lparams input
    if ( RFMP_IS_REAL_CALTAB(tab) )
        {
        // If it is the gen_level_cal, we overload the 'port' argument which
        // typically goes from 1-16 with 'gen' which goes from 0-3.  Bumping it
        // up one makes it go from 1-4, which maps better.
        if ( RFMP_GEN_LEVEL_CAL == tab )
            {
            lp_local.port1 += 1;
            }
        
        if ( STS_OK == sts )
            {
            // Set all NULL cals and vector nominal cals to 0
            if ( RFMP_NULL_CAL == m_cals[hd-1][tab].get_tab_src() )
                {
                if ( RFMP_IS_VECTOR_PATH(tab) ) 
                    {
                    sts = get_caltab_null_val ( tab,
                                                (RFMP_COMPLEX_NUM)lparam->real_imag,
                                                (LWORD)lparam->err_term,
                                                calfactor );
                    }
                else
                    {
                    *calfactor = 0.0;
                    sts = STS_OK;
                    }
                }
            else if ( (RFMP_NOMINAL == m_cals[hd-1][tab].get_tab_src()) &&
                      (TRUE        == RFMP_IS_VECTOR_PATH(tab))              ) 
                {
                sts = get_caltab_null_val ( tab,
                                            (RFMP_COMPLEX_NUM)lparam->real_imag,
                                            (LWORD)lparam->err_term,
                                            calfactor );
                }
            else
                {
                // Do a lookup on the calfactor
                interp_ok = global_cal_infotab.get_interp_ok(tab);
                fault_on_extrap = (FALSE == global_cal_infotab.get_is_optional(tab) );
                RFMP_DEBUG_CALS_( printf("Getting calfactor head %d, type %d", hd, tab) );
                sts = m_cals[hd-1][tab].get_calfactor ( &lp_local, interp_ok, freq,
                                                        calfactor, fault_on_extrap );
                RFMP_DEBUG_CALS_( printf("\n") );
                }
            }
        }
    else    sts_fail ( &sts, __FILE__, __LINE__, RFMP_SW_FAULT );

    // Adjust the NOMINAL source calfactors for the quad port module.  Note that
    // inventory occurs after nominals are loaded, so we can only adjust them
    // after the fact.  The Actual calfactors will include the quad port
    // module, and NULL calfactors = 0.0, so only nominals require changes.
    if ( (STS_OK == sts) && (RFMP_NOMINAL == m_cals[hd-1][tab].get_tab_src()) )
        {
        if ( (RFMP_SRC_ONETONE == tab) || (RFMP_SRC_TWOTONE == tab) )
            {
            if ( tm_inv_iu_elem_present ( hd, "rfmp_is_quad_port_scm", 1, &sts ) )
                {
                tm_port = rfmp_quad_port_to_tm_chan_map ( lp_local.port1 );
                *calfactor += get_quad_port_src_gain(hd, tm_port, freq, sts);
                }
            }
        else if (RFMP_MEAS_SUB == tab)
            {
            if ( tm_inv_iu_elem_present ( hd, "rfmp_is_quad_port_scm", 1, &sts ) )
                {
                tm_port = rfmp_quad_port_to_tm_chan_map ( lp_local.port1 );
                *calfactor += get_quad_port_msr_gain(hd, tm_port, freq, sts);
                }
            }
        }
    
    // If we changed the source, set it back to what it was.
    if ( (RFMP_CALFACTOR_SOURCE)NO_ENTRY != src )
        {
        if ( STS_OK != sts ) m_cals[hd-1][tab].set_tab_src( save );
        else           sts = m_cals[hd-1][tab].set_tab_src( save );
        }
    
    return sts;
    }



////////////////////////////////////////////////////////////////////////////////
//       Outside cal interface
////////////////////////////////////////////////////////////////////////////////

/*-h- RFMP_CALFACTOR_TAB RFMP_CALFACTORS::get_twoport_state ( WORD hd ) 
 * 
 *  Gets the twoport caltab that is currently being used
 */
RFMP_CALFACTOR_TAB RFMP_CALFACTORS::get_twoport_state ( WORD hd )
    {
    //return ( (RFMP_CALFACTOR_TAB)m_cur_hd[hd-1].get_twoport_state() );
    return ( RFMP_TWOPORT_12_CAL );
    }

/*-h- LWORD RFMP_CALFACTORS::set_twoport_state ( WORD hd, RFMP_CALFACTOR_TAB caltab ) 
 * 
 *       caltab - The twoport caltab to use
 * 
 */
LWORD RFMP_CALFACTORS::set_twoport_state ( WORD hd, RFMP_CALFACTOR_TAB caltab )
    {
    LWORD sts = STS_OK;
    if ( RFMP_IS_TWOPORT_PATH(caltab) )
        {
        m_cur_hd[hd-1].set_twoport_state( (BYTE)caltab );
        }
    else sts_fail ( &sts, __FILE__, __LINE__, RFMP_TWOPORT_CALFACTOR_REQD );

    return sts;
    }

/*-h- LWORD RFMP_CALFACTORS::get_twoport_state_is_match ( WORD hd, RFMP_CALFACTOR_TAB caltab, BOOL *is_match) 
 * 
 *       caltab    - The twoport caltab to use
 *       *is_match - TRUE if the input caltab matches the current
 * This function tests to see if the input caltable is the current
 * twoport caltab.
 */
LWORD RFMP_CALFACTORS::get_twoport_state_is_match ( WORD hd, RFMP_CALFACTOR_TAB caltab,
                                                   BOOL *is_match)
    {
    LWORD sts = STS_OK;
    RFMP_CALFACTOR_TAB cur;
    if ( RFMP_IS_TWOPORT_PATH(caltab) )
        {
        cur = get_twoport_state( hd );
        if ( cur == caltab ) *is_match = TRUE;
        else                 *is_match = FALSE;
        }
    else sts_fail ( &sts, __FILE__, __LINE__, RFMP_TWOPORT_CALFACTOR_REQD );

    return sts;
    }

 
/*-h- LWORD RFMP_CALFACTORS::add_oneport_calfactor ( WORD hd, RFMP_CALFACTOR_TAB caltab, WORD port, WORD measpath, RFMP_TONE_TYPE tone_type, WORD srcpath, WORD err_term, DOUBLE freq, FLOAT calfactor[NUM_RFMP_COMPLEX_NUM] ) 
 * 
 *       hd                             - Which head
 *       caltab                         - Which caltab ( trivial arg )
 *       port                           - Which port
 *       measpath                       - Which measure rfpath 
 *       tone_type                      - Which onetone or twotone src path
 *       srcpath                        - Which src path
 *       err_term                       - Which error term (1-3)
 *       freq                           - Which frequency
 *       calfactor[NUM_RFMP_COMPLEX_NUM] - Incoming calfactor
 *
 *  Adds a oneport calfactor.  Note that the error term is decremented so
 *  it will range to the outside world from 1 - 3.
 */
LWORD RFMP_CALFACTORS::add_oneport_calfactor ( WORD hd, RFMP_CALFACTOR_TAB caltab, WORD port, WORD measpath,
                              RFMP_TONE_TYPE tone_type, WORD srcpath, WORD err_term,
                              DOUBLE freq, FLOAT calfactor[NUM_RFMP_COMPLEX_NUM] )
    {
    LWORD sts = STS_OK;
    CAL_LOOKUP_PARAMS lp[NUM_RFMP_COMPLEX_NUM];
    
    // Since this is decremented, protect against too low an index
    if ( err_term == 0 )
        {
        sts_fail( &sts, __FILE__, __LINE__, RFMP_BAD_ERROR_INDEX );
        return sts;
        }

    // Hardwire srcpath to one value since it is irrelevant
    srcpath = RFMP_VECTOR_SRCPATH;
    
    lp[RFMP_REAL_NUM].set ( (BYTE)port, srcpath, 1, measpath,
                           (BYTE)err_term-1, (BYTE)tone_type, (BYTE)RFMP_REAL_NUM );
    lp[RFMP_IMAG_NUM].set ( (BYTE)port, srcpath, (BYTE)port, measpath,
                           (BYTE)err_term-1, (BYTE)tone_type, (BYTE)RFMP_IMAG_NUM );
    if ( STS_OK == sts ) sts = add_cal ( caltab, hd, &lp[RFMP_REAL_NUM], freq,
                                         calfactor[RFMP_REAL_NUM]);
    if ( STS_OK == sts ) sts = add_cal ( caltab, hd, &lp[RFMP_IMAG_NUM], freq,
                                         calfactor[RFMP_IMAG_NUM]);
    return sts;
    }

/*-h- LWORD RFMP_CALFACTORS::add_twoport_calfactor ( WORD hd, RFMP_CALFACTOR_TAB caltab, WORD measport, WORD srcport, WORD measpath, RFMP_TONE_TYPE tone_type, WORD srcpath, WORD err_term, DOUBLE freq, FLOAT calfactor[NUM_RFMP_COMPLEX_NUM] ) 
 * 
 *       hd                             - Which head
 *       caltab                         - Which caltab ( 8, 12, or 16 )
 *       measport                       - Which measure port
 *       srcport                        - Which source port
 *       measpath                       - Which measure rfpath 
 *       tone_type                      - Which onetone or twotone src path
 *       srcpath                        - Which src path
 *       err_term                       - Which error term (1-16)
 *       freq                           - Which frequency
 *       calfactor[NUM_RFMP_COMPLEX_NUM] - Incoming calfactor
 *
 *  Adds a twoport calfactor.  Note that the error term is decremented so
 *  it will range to the outside world from 1 - 16.
 */
LWORD RFMP_CALFACTORS::add_twoport_calfactor ( WORD hd, RFMP_CALFACTOR_TAB caltab, WORD measport, WORD srcport,
           WORD measpath, RFMP_TONE_TYPE tone_type, WORD srcpath, WORD err_term,
           DOUBLE freq, FLOAT calfactor[NUM_RFMP_COMPLEX_NUM] )
    {
    LWORD sts = STS_OK;
    CAL_LOOKUP_PARAMS lp[NUM_RFMP_COMPLEX_NUM];
    
    // Since this is decremented, protect against too low an index
    if ( err_term == 0 )
        {
        sts_fail( &sts, __FILE__, __LINE__, RFMP_BAD_ERROR_INDEX );
        return sts;
        }

    // Hardwire srcpath to one value since it is irrelevant
    srcpath = RFMP_VECTOR_SRCPATH;
    
    lp[RFMP_REAL_NUM].set ( (BYTE)srcport, srcpath, (BYTE)measport, measpath,
                           (BYTE)err_term-1, (BYTE)tone_type, (BYTE)RFMP_REAL_NUM );
    lp[RFMP_IMAG_NUM].set ( (BYTE)srcport, srcpath, (BYTE)measport, measpath,
                           (BYTE)err_term-1, (BYTE)tone_type, (BYTE)RFMP_IMAG_NUM );
    
    if ( STS_OK == sts ) sts = add_cal ( caltab, hd, &lp[RFMP_REAL_NUM], freq,
                                         calfactor[RFMP_REAL_NUM]);
    if ( STS_OK == sts ) sts = add_cal ( caltab, hd, &lp[RFMP_IMAG_NUM], freq,
                                         calfactor[RFMP_IMAG_NUM]);
    return sts;
    }

/*-h- LWORD RFMP_CALFACTORS::get_oneport_calfactor ( WORD hd, RFMP_CALFACTOR_TAB caltab, WORD port, WORD measpath, RFMP_TONE_TYPE tone_type, WORD srcpath, WORD err_term, DOUBLE freq, FLOAT calfactor[NUM_RFMP_COMPLEX_NUM], RFMP_CALFACTOR_SOURCE src ) 
 * 
 *       hd                             - Which head
 *       caltab                         - Which caltab ( trivial arg )
 *       port                           - Which port
 *       measpath                       - Which measure rfpath 
 *       tone_type                      - Which onetone or twotone src path
 *       srcpath                        - Which src path
 *       err_term                       - Which error term (1-3)
 *       freq                           - Which frequency
 *       calfactor[NUM_RFMP_COMPLEX_NUM] - Outgoing calfactor
 *       src                            - Actual, nominal, or null 
 * 
 *  Gets a oneport calfactor.  Note that the error term is decremented so
 *  it will range to the outside world from 1 - 16.
 */
LWORD RFMP_CALFACTORS::get_oneport_calfactor ( WORD hd, RFMP_CALFACTOR_TAB caltab, WORD port, WORD measpath,
              RFMP_TONE_TYPE tone_type, WORD srcpath, WORD err_term, DOUBLE freq, 
              FLOAT calfactor[NUM_RFMP_COMPLEX_NUM], RFMP_CALFACTOR_SOURCE src )
    {
    LWORD sts = STS_OK;
    CAL_LOOKUP_PARAMS lp[NUM_RFMP_COMPLEX_NUM];
    
    // Since this is decremented, protect against too low an index
    if ( err_term == 0 )
        {
        sts_fail( &sts, __FILE__, __LINE__, RFMP_BAD_ERROR_INDEX );
        return sts;
        }

    // Hardwire srcpath to one value since it is irrelevant
    srcpath = RFMP_VECTOR_SRCPATH;
    
    lp[RFMP_REAL_NUM].set ( (BYTE)port, srcpath, 1, measpath,
                           (BYTE)err_term-1, (BYTE)tone_type, (BYTE)RFMP_REAL_NUM );
    lp[RFMP_IMAG_NUM].set ( (BYTE)port, srcpath, (BYTE)port, measpath,
                           (BYTE)err_term-1, (BYTE)tone_type, (BYTE)RFMP_IMAG_NUM );
    
    if ( STS_OK == sts ) sts = get_cal ( caltab, hd, &lp[RFMP_REAL_NUM], freq,
                                         &calfactor[RFMP_REAL_NUM], src );
    if ( STS_OK == sts ) sts = get_cal ( caltab, hd, &lp[RFMP_IMAG_NUM], freq,
                                         &calfactor[RFMP_IMAG_NUM], src );
    return sts;
    }

/*-h- LWORD RFMP_CALFACTORS::get_twoport_calfactor ( WORD hd, RFMP_CALFACTOR_TAB caltab, WORD measport, WORD srcport, WORD measpath, RFMP_TONE_TYPE tone_type, WORD srcpath, WORD err_term, DOUBLE freq, FLOAT calfactor[NUM_RFMP_COMPLEX_NUM], RFMP_CALFACTOR_SOURCE src ) 
 * 
 *       hd                             - Which head
 *       caltab                         - Which caltab ( 8, 12, or 16 )
 *       measport                       - Which measure port
 *       srcport                        - Which source port
 *       measpath                       - Which measure rfpath 
 *       tone_type                      - Which onetone or twotone src path
 *       srcpath                        - Which src path
 *       err_term                       - Which error term (1-16)
 *       freq                           - Which frequency
 *       calfactor[NUM_RFMP_COMPLEX_NUM] - Outgoing calfactor
 *       src                            - Actual, nominal, or null 
 * 
 *  Gets a twoport calfactor.  Note that the error term is decremented so
 *  it will range to the outside world from 1 - 16.
  */
LWORD RFMP_CALFACTORS::get_twoport_calfactor ( WORD hd, RFMP_CALFACTOR_TAB caltab, WORD measport, WORD srcport, 
          WORD measpath, RFMP_TONE_TYPE tone_type, WORD srcpath, WORD err_term,
          DOUBLE freq, FLOAT calfactor[NUM_RFMP_COMPLEX_NUM], RFMP_CALFACTOR_SOURCE src )
    {
    LWORD sts = STS_OK;
    CAL_LOOKUP_PARAMS lp[NUM_RFMP_COMPLEX_NUM];

    // Since this is decremented, protect against too low an index
    if ( err_term == 0 )
        {
        sts_fail( &sts, __FILE__, __LINE__, RFMP_BAD_ERROR_INDEX );
        return sts;
        }


    // Hardwire srcpath to one value since it is irrelevant
    srcpath = RFMP_VECTOR_SRCPATH;
    
    lp[RFMP_REAL_NUM].set ( (BYTE)srcport, srcpath, (BYTE)measport, measpath,
                           (BYTE)err_term-1, (BYTE)tone_type, (BYTE)RFMP_REAL_NUM );
    lp[RFMP_IMAG_NUM].set ( (BYTE)srcport, srcpath, (BYTE)measport, measpath,
                           (BYTE)err_term-1, (BYTE)tone_type, (BYTE)RFMP_IMAG_NUM );
    
    if ( STS_OK == sts ) sts = get_cal ( caltab, hd, &lp[RFMP_REAL_NUM], freq,
                                         &calfactor[RFMP_REAL_NUM], src );
    if ( STS_OK == sts ) sts = get_cal ( caltab, hd, &lp[RFMP_IMAG_NUM], freq,
                                         &calfactor[RFMP_IMAG_NUM], src );
    return sts;
    }

LWORD RFMP_CALFACTORS::get_user_vector_cals ( WORD hd, RFMP_CALFACTOR_TAB caltab,
                                             WORD measport, WORD srcport, WORD rfpath,
                                             RFMP_TONE_TYPE tone_type, WORD srcpath, DOUBLE freq,
                                             FLOAT user_cal[NUM_RFMP_E_TERMS_04][NUM_RFMP_COMPLEX_NUM],
                                             RFMP_CALFACTOR_SOURCE src )
    {
    LWORD i,j;
    LWORD sts = STS_OK;
    BOOL  use_null_cal = TRUE;
    FLOAT no_entry = 0.0;

    // Get the user calfactors for each term, and set the flag if
    // the calfactor returned is not the 'no entry' calfactor.
    // We are relying on the idea that the calfactors will never all be exactly
    // the same value as 'no entry', which seems fair.
    for ( i = 0; i < NUM_RFMP_E_TERMS_04; i++ )
        {
        if ( RFMP_IS_USER_TWOPORT_CALTAB(caltab) )
            {
            sts = get_twoport_calfactor ( hd, caltab, measport, srcport,
                                          rfpath, tone_type, srcpath, i+1,
                                          freq, user_cal[i], src );
            }
        else
            {
            sts = get_oneport_calfactor ( hd, caltab, measport,
                                          rfpath, tone_type, srcpath, i+1,
                                          freq, user_cal[i], src );
            }
        if ( STS_OK != sts )  return sts;
        if ( TRUE == use_null_cal )
            {
            for ( j = 0; j < NUM_RFMP_COMPLEX_NUM; j++ )
                {
                if ( user_cal[i][j] != no_entry )  use_null_cal = FALSE;
                }
            }
        }

    // If we have to use the null cal, zero out all terms
    if ( TRUE == use_null_cal )
        {
        for ( i = 0; i < NUM_RFMP_E_TERMS_04; i++ )
            {
            for ( j = 0; j < NUM_RFMP_COMPLEX_NUM; j++ )
                {
                get_caltab_null_val ( caltab, (RFMP_COMPLEX_NUM)j, i, &(user_cal[i][j]) );
                }
            }
        }
    
    return sts;
    }


LWORD RFMP_CALFACTORS::adjust_twoport_cals ( WORD cals_to_get, 
                                             FLOAT in_cals[RFMP_MAX_TWOPORT_CORR_TERMS][NUM_RFMP_COMPLEX_NUM],
                                             FLOAT user_to_dut[NUM_RFMP_E_TERMS_04][NUM_RFMP_COMPLEX_NUM],
                                             FLOAT user_fr_dut[NUM_RFMP_E_TERMS_04][NUM_RFMP_COMPLEX_NUM],
                                             FLOAT user_thru  [NUM_RFMP_E_TERMS_04][NUM_RFMP_COMPLEX_NUM],
                                             FLOAT cals[RFMP_MAX_TWOPORT_CORR_TERMS][NUM_RFMP_COMPLEX_NUM] )
    {
    LWORD sts = STS_OK;

    if ( 12 == cals_to_get )
        {
        FLOAT in_to_dut[2][2][2];
        FLOAT in_fr_dut[2][2][2];
        FLOAT in_thru  [2][2][2];
        LWORD a,b;
        LWORD term;
        // Reformat so the called routine can work
        for (term = 0; term < NUM_RFMP_E_TERMS_04; term++)
            {
            if      (term == (LWORD)RFMP_04_S11)   { a = 0; b = 0; }
            else if (term == (LWORD)RFMP_04_S12)   { a = 0; b = 1; }
            else if (term == (LWORD)RFMP_04_S21)   { a = 1; b = 0; }
            else   /*term == (LWORD)RFMP_04_S22*/  { a = 1; b = 1; }
            in_to_dut[a][b][0] = user_to_dut[term][0];
            in_to_dut[a][b][1] = user_to_dut[term][1];
            in_fr_dut[a][b][0] = user_fr_dut[term][0];
            in_fr_dut[a][b][1] = user_fr_dut[term][1];
            in_thru  [a][b][0] = user_thru  [term][0];
            in_thru  [a][b][1] = user_thru  [term][1];
            }
        sts = Modify_twelve_error_terms (cals, in_cals,
                                         in_to_dut, in_thru, in_fr_dut );
        }
    else sts_fail ( &sts, __FILE__, __LINE__, RFMP_TWOPORT_CALS_NEED_12_TERMS );
    
    return sts;
    }

LWORD RFMP_CALFACTORS::adjust_oneport_cals ( WORD cals_to_get, 
                                            FLOAT user_cals[NUM_RFMP_E_TERMS_04][NUM_RFMP_COMPLEX_NUM],
                                            FLOAT cals[RFMP_MAX_ONEPORT_CORR_TERMS][NUM_RFMP_COMPLEX_NUM] )
    {
    LWORD sts = STS_OK;
    FLOAT in_cals[RFMP_MAX_ONEPORT_CORR_TERMS][NUM_RFMP_COMPLEX_NUM];
    LWORD i,j;
    
    // Copy raw calfactors into local array
    for (i = 0; i < (LWORD)cals_to_get; i++)
        {
        for (j=0; j < (LWORD)NUM_RFMP_COMPLEX_NUM; j++) in_cals[i][j] = cals[i][j];
        }

    FLOAT in_to_dut[2][2][2];
    LWORD a,b;
    LWORD term;
    // Reformat so the called routine can work
    for (term = 0; term < NUM_RFMP_E_TERMS_04; term++)
        {
        if      (term == (LWORD)RFMP_04_S11)   { a = 0; b = 0; }
        else if (term == (LWORD)RFMP_04_S12)   { a = 0; b = 1; }
        else if (term == (LWORD)RFMP_04_S21)   { a = 1; b = 0; }
        else   /*term == (LWORD)RFMP_04_S22*/  { a = 1; b = 1; }
        in_to_dut[a][b][0] = user_cals[term][0];
        in_to_dut[a][b][1] = user_cals[term][1];
        }
    sts = Modify_three_error_terms (cals, in_cals, in_to_dut);
    return sts;
    }

/*-h- PRIVATE FLOAT wbif_adjust ( DOUBLE if_freq, FLOAT dblevel ) 
 * 
 *  This function adjusts the difference between reality and
 *  the schematic wbif gains.
 */
PRIVATE FLOAT wbif_adjust ( DOUBLE if_freq, FLOAT dblevel )
    {
    FLOAT  adjustment = +7.0;  // Added +34 from spr12721 - was -27
    DOUBLE freq;
    freq = if_freq; // compiler
    return ( dblevel + adjustment );
    }

LWORD RFMP_CALFACTORS::get_measure_cal  ( WORD hd, WORD port, WORD path, 
           DOUBLE freq, DOUBLE if_freq, FLOAT *calfactor, RFMP_CALFACTOR_SOURCE src )
    {
    FLOAT meas_sub_cal, if_sub_cal, user_sub_cal;
    LWORD sts = STS_OK;
    WORD  meas_subpath, if_subpath;
    CAL_LOOKUP_PARAMS meas_lp, if_lp, user_lp;
    
    // First, decompose the measure path into a meas_subpath
    meas_subpath = meas_gain_path[path].get_path_id( TYPE_RFPATH );

    // Then, set up the lookup parameters
    meas_lp.set ( (BYTE)port, meas_subpath );
    
    // Then, add the calfactors 
    if ( STS_OK == sts ) sts = get_cal ( RFMP_MEAS_SUB, hd, &meas_lp, freq,
                                         &meas_sub_cal, src );

    // Do the same for the ifpath
    if_subpath   = meas_gain_path[path].get_path_id( TYPE_IFPATH );
    if      ( WBIF_A9HI       == if_subpath )  if_sub_cal = wbif_adjust ( if_freq, +22.0 );  // dB characterized
    else if ( WBIF_A9LO       == if_subpath )  if_sub_cal = wbif_adjust ( if_freq, +10.0 );  // dB characterized
    else if ( WBIF_A11HI_A9HI == if_subpath )  if_sub_cal = wbif_adjust ( if_freq, +37.0 );  // dB characterized
    else if ( WBIF_A11HI_A9LO == if_subpath )  if_sub_cal = wbif_adjust ( if_freq, +28.0 );  // dB characterized
    else if ( WBIF_A11LO_A9HI == if_subpath )  if_sub_cal = wbif_adjust ( if_freq, +19.0 );  // dB characterized
    else if ( WBIF_A11LO_A9LO == if_subpath )  if_sub_cal = wbif_adjust ( if_freq, +10.0 );  // dB characterized
    else
        {
        if_lp.set   ( (BYTE)port,   if_subpath );
        if ( STS_OK == sts ) sts = get_cal ( RFMP_IF_SUB  , hd, &if_lp, if_freq,
                                             &if_sub_cal, src );
        }

    // Get any possible user calfactors
    user_lp.set ( (BYTE)port, meas_subpath );
    if ( STS_OK == sts ) sts = get_cal ( RFMP_DUT_TO_MEAS, hd, &user_lp, freq,
                                             &user_sub_cal, src );

    if ( STS_OK == sts ) *calfactor = meas_sub_cal + if_sub_cal + user_sub_cal;
    return sts;
    }
    
LWORD RFMP_CALFACTORS::get_onetone_cal  ( WORD hd, WORD port, WORD path, 
                           DOUBLE freq, FLOAT *calfactor, RFMP_CALFACTOR_SOURCE src  )
    {
    LWORD sts = STS_OK;
    FLOAT src_sub_cal, user_sub_cal;
    CAL_LOOKUP_PARAMS onetone_lp, user_lp;

    // First get the LTX calfactor
    onetone_lp.set ( (BYTE)port, path );
    if ( STS_OK == sts ) sts = get_cal ( RFMP_SRC_ONETONE, hd, &onetone_lp, freq, &src_sub_cal, src );

    // Then get the user calfactor
    user_lp.set ( (BYTE)port, path );
    if ( STS_OK == sts ) sts = get_cal (RFMP_SRC_TO_DUT, hd, &user_lp, freq, &user_sub_cal, src );
    
    if ( STS_OK == sts ) *calfactor = src_sub_cal + user_sub_cal;
    return sts;
    }
    
LWORD RFMP_CALFACTORS::get_twotone_cal  ( WORD hd, WORD port, WORD path, 
                           DOUBLE freq,  FLOAT *calfactor, RFMP_CALFACTOR_SOURCE src )
    {
    LWORD sts = STS_OK;
    FLOAT src_sub_cal, user_sub_cal;
    CAL_LOOKUP_PARAMS twotone_lp, user_lp;

    twotone_lp.set ( (BYTE)port, path );
    if ( STS_OK == sts ) sts = get_cal ( RFMP_SRC_TWOTONE, hd, &twotone_lp, freq, &src_sub_cal, src );

    // Then get the user calfactor
    user_lp.set ( (BYTE)port, path + RFMP_SRC_TO_DUT_TWOTONE_INCR );
    if ( STS_OK == sts ) sts = get_cal (RFMP_SRC_TO_DUT, hd, &user_lp, freq, &user_sub_cal, src );
    
    if ( STS_OK == sts ) *calfactor = src_sub_cal + user_sub_cal;
    return sts;
    }
    
LWORD RFMP_CALFACTORS::get_noise_fig_cal  ( WORD hd, WORD port, WORD path, 
                           DOUBLE freq,  FLOAT *calfactor, RFMP_CALFACTOR_SOURCE src )
    {
    LWORD sts = STS_OK;
    CAL_LOOKUP_PARAMS lp;

    lp.set ( (BYTE)port, path );
    sts = get_cal ( RFMP_NOISE_FIGURE_CAL, hd, &lp, freq, calfactor, src );
    return sts;
    }
    
LWORD RFMP_CALFACTORS::get_gain_bw_cal  ( WORD hd, WORD port, WORD path, 
                           DOUBLE freq,  FLOAT *calfactor, RFMP_CALFACTOR_SOURCE src )
    {
    LWORD sts = STS_OK;
    CAL_LOOKUP_PARAMS lp;

    lp.set ( (BYTE)port, path );
    sts = get_cal ( RFMP_GAIN_BANDWIDTH, hd, &lp, freq, calfactor, src );
    return sts;
    }
    
/*-h- LWORD RFMP_CALFACTORS::get_gen_mode_cal ( WORD hd, WORD gen, WORD mode, FLOAT dbmlevel, FLOAT *calfactor, RFMP_CALFACTOR_SOURCE src ) 
 * 
 * This calfactor is a little different in that it overloads a couple of fields with different
 * information.  The calfactor is still a power level delta, but instead of:
 *        calfactor = f(port, path, freq), this calfactor = f(gen, mode, output-level).
 * Thus, it is a delta on the output level since the output-level commanded is not always
 * what you get in all generator modes.  It is also frequency independent.
 * 
 */
LWORD RFMP_CALFACTORS::get_gen_mode_cal  ( WORD hd, WORD gen, WORD mode, 
               FLOAT dbmlevel,  FLOAT *calfactor, RFMP_CALFACTOR_SOURCE src )
    {
    LWORD sts = STS_OK;
    CAL_LOOKUP_PARAMS lp;

    // There is no adjustment for standard mode.
    if ( RFMP_STANDARD_MODE == mode )
        {
        *calfactor = 0.0;
        return sts;
        }

    lp.set ( (BYTE)gen, mode );
    sts = get_cal ( RFMP_GEN_LEVEL_CAL, hd, &lp, (DOUBLE)dbmlevel, calfactor, src );

    // Change the fault to read correctly
    if ( RFMP_NO_CALFACTORS_TO_SEARCH == sts ) sts = RFMP_NO_GEN_CALFACTORS_TO_SEARCH;
    return sts;
    }
    
LWORD RFMP_CALFACTORS::renew_nominals(WORD hd)
    {
    LWORD sts = STS_OK;
    sts = clear_nominals( hd );  // safety
    if (STS_OK == sts)   sts = add_orig_characterized_data ( this, hd, RFMP_NOMINAL );
    return sts;
    }

LWORD RFMP_CALFACTORS::deactivate      (WORD hd)
    {
    LWORD sts = STS_OK;
    WORD  foobar;  // compiler
    foobar = hd;   // compiler
    return sts;
    }


LWORD RFMP_CALFACTORS::activate      (WORD hd)
    {
    LWORD sts = STS_OK;
    LWORD ram_used = 0;

    // See if there are calfactors loaded and set to actual if there are.  Else, nominal
    ram_used = 0;
    for ( LWORD i = 0; i < NUM_RFMP_CALFACTOR_TABS; i++ )
        {
        ram_used += m_cals[hd-1][i].get_caltype_tab_ram_usage (RFMP_FLASH);
        }

    if (0 == ram_used)  enable ( hd, RFMP_NOMINAL,  RFMP_ALL_CALFACTORS );
    else                enable ( hd,   RFMP_FLASH,  RFMP_ALL_CALFACTORS );
     return sts;
    }


LWORD RFMP_CALFACTORS::reinit        (WORD hd){WORD h; h=hd; return STS_OK;}

LWORD RFMP_CALFACTORS::init ( TEXT *name, LWORD ss )
    {
    LWORD sts = STS_OK;
    WORD i;
    WORD hd_idx,hd_idx2;
    RFMP_BASE_OBJECT::init ( name, ss );
    DBX_BEGIN ("RFMP_CALFACTORS::init");

    // Init the stored states for this object for both heads
    for (hd_idx = 0; hd_idx < MAX_HEAD_NUM; hd_idx++)
        {
        m_st_state[hd_idx] = new RFMP_CALFACTOR_STATE[ss];
        if (NULL == m_st_state[hd_idx])
            {
            for (hd_idx2 = 0; hd_idx2 < hd_idx; hd_idx2++)
                {
                delete [] m_st_state[hd_idx2];
                m_st_state[hd_idx2] = NULL;
                }
            sts_fail ( &sts, __FILE__, __LINE__, RFMP_MEMORY_ERROR );
            return(sts);
            }
        }

    // Init the flash comment block for both heads
    for (hd_idx = 0; hd_idx < MAX_HEAD_NUM; hd_idx++)
        {
        m_comment_read_yet[hd_idx] = NO;
        }
    
    // Init the calfactor tables for both heads
    for ( i = 0; i < NUM_RFMP_CALFACTOR_TABS; i++ )
        {
        for (hd_idx = 0; hd_idx < MAX_HEAD_NUM; hd_idx++)
            {
            sts = m_cals[hd_idx][i].init(ss);
            if ( STS_OK != sts ) break;
            }
        }
    
#ifdef SIM
     m_flash_buf = NULL;
    // Allocate a sim buffer for flash and set it up for nominals.
    if ( STS_OK == sts )
        {
        m_flash_buf = new BYTE [RFMP_FLASH_SIZE];
        if ( NULL == m_flash_buf ) sts_fail ( &sts, __FILE__, __LINE__, RFMP_MEMORY_ERROR );
        }
    // Simulate non-volatile flash memory by loading a buffer with nominals,
    // saving it, and then wiping out the loaded calfactors but not the flash buffer.
    if ( STS_OK == sts ) sts = add_orig_characterized_data ( this, 1, RFMP_FLASH );
    if ( STS_OK == sts ) sts = add_orig_characterized_data ( this, 2, RFMP_FLASH );
    if ( STS_OK == sts ) sts = write ( 1,RFMP_ALL_CALFACTORS );
    if ( STS_OK == sts ) sts = write ( 2,RFMP_ALL_CALFACTORS );
    if ( STS_OK == sts ) sts = clear ( 1,RFMP_ALL_CALFACTORS );
    if ( STS_OK == sts ) sts = clear ( 2,RFMP_ALL_CALFACTORS );
#else
    m_flash_buf = (BYTE *)RFMP_FLASH_ADDR;
#endif
    // Abandon Flash
    // if ( STS_OK == sts ) sts = load_calfactors_if_possible ();

    DBX_END ();
    return sts;
    }



LWORD RFMP_CALFACTORS::load_calfactors_if_possible( VOID )
    {
    LWORD sts =  STS_OK;
    WORD  hd = 0;
    RFMP_FLASH_HEADER *wr_hdr = NULL;

    wr_hdr = new (RFMP_FLASH_HEADER);
    if ( NULL == wr_hdr )
        {
        sts_fail ( &sts, __FILE__, __LINE__, RFMP_MEMORY_ERROR );
        return(sts);
        }
     
    // Check if there are calfactors for each head.  If they
    // exist, load real calfactors. 
    for ( hd = 1; hd <= MAX_HEAD_NUM; hd++ )
        {
        sts = enable ( hd, RFMP_FLASH, RFMP_ALL_CALFACTORS );
        if ( STS_OK == sts ) sts = read_flash_hdr ( hd, wr_hdr );
        if ( ( STS_OK == sts ) && ( TRUE   == wr_hdr->flash_ok_to_read() ) )
            {
            sts = load ( hd, RFMP_ALL_CALFACTORS );
            if ( STS_OK == sts )
                {
                m_cur_hd[hd-1].set_twoport_state(wr_hdr->get_twoport_setting());
                }
            }
        else
            {
            DEBUG_ ( printf ( "Warning, Flash unreadable.  Calfactors not loaded\n" ) );
            }
        }

    delete wr_hdr;
    wr_hdr = NULL;
    return sts;
    } 


LWORD RFMP_CALFACTORS::init_hw       ( VOID )
    {
    LWORD sts =  STS_OK;
    LWORD i;
    WORD  hd_index;
    WORD  hd;
    hd       = get_current_head();
    hd_index = hd - 1;

    if ( ( hd_index == 0 ) || ( hd_index == 1 ) )
        {
        // See if there are calfactors loaded and set to actual if there are.  Else, nominal
        LWORD ram_used = 0;
        for ( i = 0; i < NUM_RFMP_CALFACTOR_TABS; i++ )
            {
            ram_used += m_cals[hd-1][i].get_caltype_tab_ram_usage (RFMP_FLASH);
            }
        if (0 == ram_used)  enable ( hd, RFMP_NOMINAL,  RFMP_ALL_CALFACTORS );
        else                enable ( hd,   RFMP_FLASH,  RFMP_ALL_CALFACTORS );
        }
    else
        {
        for ( i = 0; i < NUM_RFMP_CALFACTOR_TABS; i++ )
            {
            sts = m_cals[0][i].set_tab_src ( RFMP_NOMINAL );
            if ( STS_OK != sts ) break;           
            sts = m_cals[1][i].set_tab_src ( RFMP_NOMINAL );
            if ( STS_OK != sts ) break;
            }
        }
    return sts;
    } 

// Every object
LWORD  RFMP_CALFACTORS::ltx_only_contains_reg ( LWORD id, BOOL *has_reg ) {LWORD i;i=id;BOOL*h;h=has_reg; return STS_OK; }
LWORD  RFMP_CALFACTORS::ltx_only_reg_write ( LWORD id, LWORD data, LWORD mask ) {LWORD i,d,m; i=id;d=data;m=mask; return STS_OK; }
LWORD  RFMP_CALFACTORS::ltx_only_reg_read ( LWORD id, LWORD *val ) {LWORD i,*v;i=id;v=val; return STS_OK; }

LWORD  RFMP_CALFACTORS::store_state   ( LWORD ss )
    {
    LWORD sts = STS_OK;
    WORD  hd_index = get_current_head() - 1;

    // Save the current head state
    m_st_state[hd_index][ss].copy( m_cur_hd[hd_index] );

    // Save the individual table states
    for ( LWORD i = 0; i < NUM_RFMP_CALFACTOR_TABS; i++ )
        {
        sts = m_cals[hd_index][i].store_state ( ss );
        if ( STS_OK != sts ) break;
        }
    return sts;
    }

LWORD  RFMP_CALFACTORS::restore_state ( LWORD ss )
    {
    LWORD sts = STS_OK;
    WORD  hd_index = get_current_head() - 1;

    // Restore the current head state
    m_cur_hd[hd_index].copy( m_st_state[hd_index][ss] );

    // Restore the individual table states
    for ( LWORD i = 0; i < NUM_RFMP_CALFACTOR_TABS; i++ )
        {
        sts = m_cals[hd_index][i].restore_state ( ss );
        if ( STS_OK != sts ) break;
        }
    return sts;
    }



/*-h- VOID RFMP_CALFACTORS::get_ram_used ( RFMP_CAL_STATUS *cal_sts ) 
 * 
 *       *cal_sts - The pointer to a calfactor status
 *
 *  This returns the ram used in calfactors for this head
 */
VOID  RFMP_CALFACTORS::get_ram_used  ( RFMP_CAL_STATUS *cal_sts )
    {
    WORD hd = get_current_head();
    
    cal_sts->ram_bytes_used         = 0;
    cal_sts->ram_bytes_used_nominal = 0;
    for ( LWORD i = 0; i < NUM_RFMP_CALFACTOR_TABS; i++ )
        {
        cal_sts->ram_bytes_nom[i] = m_cals[hd-1][i].get_caltype_tab_ram_usage (RFMP_NOMINAL);
        cal_sts->ram_bytes_used_nominal += cal_sts->ram_bytes_nom[i];

        cal_sts->ram_bytes[i]     = m_cals[hd-1][i].get_caltype_tab_ram_usage (RFMP_FLASH);
        cal_sts->ram_bytes_used         += cal_sts->ram_bytes[i];
        }
    }

/*-h- VOID RFMP_CALFACTORS::get_flash_used ( RFMP_CAL_STATUS *cal_sts ) 
 * 
 *       *cal_sts - The pointer to a calfactor status
 *
 *   This returns the flash usage required for the calfactors currently
 *   in the ram.  This is separated out from the ram code because we may
 *   want to know these things separately and not waste time on the other.
 */
VOID  RFMP_CALFACTORS::get_flash_reqd  ( RFMP_CAL_STATUS *cal_sts )
    {
    WORD hd = get_current_head();
    
    cal_sts->max_flash_bytes   = (LWORD)rfmp_flash_end(hd) - (LWORD)rfmp_flash_caltab_start(hd);
    cal_sts->flash_bytes_used = 0;
    for ( LWORD i = 0; i < NUM_RFMP_CALFACTOR_TABS; i++ )
        {
        // If it uses flash, log it, else it is 0
        if ( TRUE == global_cal_infotab.get_use_flash((RFMP_CALFACTOR_TAB)i) )
            {
            m_cals[hd-1][i].get_flash_tab_sz(&cal_sts->flash_bytes[i]);
            cal_sts->flash_bytes_used += cal_sts->flash_bytes[i];
            }
        else cal_sts->flash_bytes[i] = 0;
        }
    cal_sts->flash_bytes_left = cal_sts->max_flash_bytes - cal_sts->flash_bytes_used;
    }


/*-h- VOID RFMP_CALFACTORS::get_status ( RFMP_CAL_STATUS *cal_sts ) 
 * 
 *       *cal_sts - The pointer to a calfactor status
 *
 *  Gets the entire status of the calfactors.
 */
VOID  RFMP_CALFACTORS::get_status  ( RFMP_CAL_STATUS *cal_sts )
    {
    WORD hd = get_current_head();
    cal_sts->twoport_mode = get_twoport_state( hd );
        
    for ( LWORD i = 0; i < NUM_RFMP_CALFACTOR_TABS; i++ )
        {
        cal_sts->cal_type[i] = m_cals[hd-1][i].get_tab_src();
        }
    get_ram_used   ( cal_sts );
    get_flash_reqd ( cal_sts );
    }



////////////////////////////////////////////////////////////////////////////////
////             Flash Control Functions
////////////////////////////////////////////////////////////////////////////////

/*-h-    LWORD flash_read_reset (void)
 ******************************************************************************
 *
 *  Go through the read/reset sequence to reset the FLASH state machine.
 *
 *.............................................................................
 */
PRIVATE VOID flash_read_reset (void)
    {
#ifndef SIM
    LWORD  *wr_addr_1  =  (LWORD *) (RFMP_FLASH_ADDR | (0x5555 << 2));
    LWORD  *wr_addr_2  =  (LWORD *) (RFMP_FLASH_ADDR | (0x2aaa << 2));
    LWORD  *rd_addr_1  =  (LWORD *) RFMP_FLASH_ADDR;
    LWORD  read_value  =  0;

    EIEIO_SYNC; *((LWORD *)wr_addr_1)  =  (LWORD) 0xaaaaaaaa; /* 1st cycle (write) */
    EIEIO_SYNC; *((LWORD *)wr_addr_2)  =  (LWORD) 0x55555555; /* 2nd cycle (write) */
    EIEIO_SYNC; *((LWORD *)wr_addr_1)  =  (LWORD) 0xf0f0f0f0; /* 3rd cycle (write) */
    EIEIO_SYNC;
    read_value  =  *((LWORD *)rd_addr_1);                     /* 4th cycle (read)  */
#endif
    }

/*-h-    VOID write_flash_location (LWORD *wr_addr, LWORD wr_value)
 ******************************************************************************
 *
 *  Write lword wr_value to FLASH location wr_addr
 *
 *.............................................................................
 */
PRIVATE VOID write_flash_location (LWORD *wr_addr, LWORD wr_value)
    {
#ifdef SIM
    *wr_addr = wr_value;
#else
    LWORD  *wr_addr_1  =  (LWORD *)(RFMP_FLASH_ADDR | (0x5555 << 2));
    LWORD  *wr_addr_2  =  (LWORD *)(RFMP_FLASH_ADDR | (0x2aaa << 2));
    LWORD  rd_value    =  0;

    EIEIO_SYNC; *wr_addr_1 = 0xaaaaaaaa; /* 1st cycle (write) */
    EIEIO_SYNC; *wr_addr_2 = 0x55555555; /* 2nd cycle (write) */
    EIEIO_SYNC; *wr_addr_1 = 0xa0a0a0a0; /* 3rd cycle (write) */
    EIEIO_SYNC; *wr_addr   = wr_value;   /* 4th cycle (write) */
    EIEIO_SYNC;

    /*  do data-polling until rd_data equals wr_data: */
    do { rd_value = *wr_addr; } while (rd_value != wr_value);
#endif
    }


/*-h-    VOID flash_chip_erase (BYTE *buf)
 ******************************************************************************
 *
 *  buf - The flash location to erase.  We pass it in so we can
 *        make this callable from an object with differing sim buf.
 *
 *  Erase the whole FLASH memory (fill it with zeros).
 *
 *.............................................................................
 */
PRIVATE VOID flash_chip_erase (BYTE *buf)
    {
#ifndef SIM
    LWORD  *wr_addr_1  =  (LWORD *)(RFMP_FLASH_ADDR | (0x5555 << 2));
    LWORD  *wr_addr_2  =  (LWORD *)(RFMP_FLASH_ADDR | (0x2aaa << 2));
    LWORD  rd_value    =  0;

    EIEIO_SYNC; *wr_addr_1 = 0xaaaaaaaa;  /* 1st cycle (write) */
    EIEIO_SYNC; *wr_addr_2 = 0x55555555;  /* 2nd cycle (write) */
    EIEIO_SYNC; *wr_addr_1 = 0x80808080;  /* 3rd cycle (write) */
    EIEIO_SYNC; *wr_addr_1 = 0xaaaaaaaa;  /* 4th cycle (write) */
    EIEIO_SYNC; *wr_addr_2 = 0x55555555;  /* 5th cycle (write) */
    EIEIO_SYNC; *wr_addr_1 = 0x10101010;  /* 6th cycle (write) */
    EIEIO_SYNC;

    DEBUG_(printf("FLASH: chip erase in progress...\n"));

    do
        {
    rd_value = *((LWORD *)buf); EIEIO_SYNC;
    } while (rd_value != 0xffffffff);
#else
    memset ( buf, 0xff, RFMP_FLASH_SIZE );
#endif
    }


/*-h- LWORD flash_memcpy ( VOID *dest, VOID *src, size_t bytes, FLASH_CPY_MODE mode ) 
 * 
 *       *dest - The pointer to the destination to write to
 *       *src  - The pointer to the source buffer
 *       bytes - The number of bytes
 *       mode  - Defines either writing to flash, or reading from flash
 *
 *   This function copies 'bytes' bytes into or from the flash memory.
 *   Copies data from source to destination by LWORDs.  Will only
 *   work with an even multiple of size LWORD (4) bytes.  Note that the
 *   flash must be fully erased before being write-abled.
 */
PRIVATE LWORD flash_memcpy ( VOID *dest, VOID *src, size_t bytes, FLASH_CPY_MODE mode )
    {
    LWORD *destin, *source;
    LWORD len;
    LWORD i;
    LWORD sts = STS_OK;
    static FLASH_CPY_MODE last_mode = FLASH_WRITE;
    DBX_BEGIN ("flash_memcpy");

    len    = (LWORD) bytes/sizeof(LWORD);
    destin = (LWORD *)dest;
    source = (LWORD *)src;
    
    if ( (bytes%sizeof(LWORD) ) != 0 )
        {
        sts_fail ( &sts, __FILE__, __LINE__, RFMP_SW_FAULT );
        printf ( "In flash_memcpy() mode %s, bytes %ld not a multiple of 4\n",
                 (FLASH_WRITE == mode)?"FLASH_WRITE":"FLASH_READ",
                 (LWORD)bytes );
        }
    else
        {
        if ( FLASH_WRITE == mode )
            {
            for ( i = 0; i < len; i++ )  write_flash_location ( &destin[i], source[i] );
            }
        else  // FLASH_READ
            {
            // If this is not already in read mode ...
            if ( FLASH_READ != last_mode )   flash_read_reset();
            for ( i = 0; i < len; i++ )      destin[i] = source[i] ;
            }
        last_mode = mode;
        }
    DBX_END ();
    return sts;
    }


 
