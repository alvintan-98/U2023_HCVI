/*
//////////////////////////////////////////////////////////////////////
//             Copyright 1998, LTX Corporation, Westwood, MA
//
// Author: Jerry Rubino
// rfp_local.hxx  --  Global definitions for the rfp directory only
//
// REVISION HISTORY              
//                               
//     98-10-17   gjr     Created
// 
//////////////////////////////////////////////////////////////////////
*/

#ifndef RFP_LOCAL_HXX
#define RFP_LOCAL_HXX

#include "include/ltx_std.h"
#include "include/head_util.h"
#include "include/tm_alarm.h"
#include "include/status.h"
#include "include/tm_macros.h"
#include "include/rfp_sts_msg.h"
#include "include/rfp_sts.blt.h"
#include "include/rfp.h"
#include "rfp_util.hxx"
#include "resbw_mode_tab.hxx"

const FLOAT  MAX_1DB_COMPRESSION = 500.0;  // Set very high if there is no real compression
const DOUBLE LO_GAIN_POINT       = 50.0e+6; // The low  frequency for measuring gain
const DOUBLE HI_GAIN_POINT       = 3.0e+9; // The high frequency for measuring gain
const WORD   RFP_MAX_INLINE_COMPONENTS  = 9;      // The max number of components in a component chain

// This is used in setting the standard mode limits
const DOUBLE RFP_PA_FREQ_LIM  = 50.0e+6;

// Class for storing enum indices of various measure paths
class FIRST_LAST_ENTRY
    {
private:
    INT m_first;
    INT m_last;
public:
    FIRST_LAST_ENTRY ( VOID ) {}
    ~FIRST_LAST_ENTRY ( VOID ) {}
    VOID init ( INT first , INT last  ) { m_first = first; m_last = last; }
    VOID get  ( INT *first, INT *last ) { *first = m_first; *last = m_last; }
    };

// Class for storing the gains of components
class  RFP_GAIN_ENTRY
    {
private:
    FLOAT                  m_gain_low_freq;  // Gain at LO_GAIN_POINT Hz
    FLOAT                  m_gain_high_freq; // Gain at HI_GAIN_POINT Hz
    FLOAT                  m_dbm_1db_comp;   // 1 db compression point
    DOUBLE                 m_freq_min;       // Minimum operating freq
    DOUBLE                 m_freq_max;       // Maximum operating freq
public:
    RFP_GAIN_ENTRY ( VOID ) {};
    virtual ~RFP_GAIN_ENTRY ( VOID ) {};
    
    VOID init ( FLOAT  gain_low_freq, FLOAT  gain_high_freq, FLOAT  dbm_1db_comp,
                DOUBLE freq_min = 1.0e+3, DOUBLE freq_max = 1.0e+12 )
        {
        m_gain_low_freq    = gain_low_freq   ;
        m_gain_high_freq   = gain_high_freq  ;
        m_dbm_1db_comp     = dbm_1db_comp    ;
        m_freq_min         = freq_min        ;
        m_freq_max         = freq_max        ;
        }

    FLOAT  get_gain_low_freq  ( VOID ) { return m_gain_low_freq  ; }
    FLOAT  get_gain_high_freq ( VOID ) { return m_gain_high_freq ; }
    FLOAT  get_dbm_1db_comp   ( VOID ) { return m_dbm_1db_comp   ; }
    DOUBLE get_freq_min       ( VOID ) { return m_freq_min       ; }
    DOUBLE get_freq_max       ( VOID ) { return m_freq_max       ; }
    };

class RFP_GAIN_PATH
    {
private:
    WORD           m_id;
    WORD           m_num_subpaths;
    RFP_GAIN_PATH  *m_subpath[RFP_MAX_INLINE_COMPONENTS];
    WORD           m_num_inline_components;
    RFP_GAIN_ENTRY *m_base;
    FLOAT          m_max_path_level;
    FLOAT          m_max_path_level_6ghz;
    WORD           m_entry[RFP_MAX_INLINE_COMPONENTS];
    LWORD          add_component ( RFP_GAIN_ENTRY *base, WORD entry );
public:
    RFP_GAIN_PATH ( VOID ) { clear(); }
    ~RFP_GAIN_PATH ( VOID ){ clear(); }
             
    VOID clear ( VOID )    { m_base = NULL; m_num_inline_components = 0; }

    LWORD init_multi_path ( RFP_GAIN_ENTRY *base, FLOAT max_level, FLOAT max_level_6ghz,
                            RFP_GAIN_PATH *entry1, RFP_GAIN_PATH *entry2 = NULL );
        
    LWORD init_subpath ( WORD id, RFP_GAIN_ENTRY *base, 
                        WORD entry1,            WORD entry2 = NO_ENTRY, WORD entry3 = NO_ENTRY,
                        WORD entry4 = NO_ENTRY, WORD entry5 = NO_ENTRY, WORD entry6 = NO_ENTRY,
                        WORD entry7 = NO_ENTRY, WORD entry8 = NO_ENTRY, WORD entry9 = NO_ENTRY );

    // Gets the path max path level 
    FLOAT get_max_path_level(RFP_HEAD_CARD_TYPE x)
        {
        FLOAT lvl;
        if (RFP_6GHZ_HEAD_CARD == x) lvl = m_max_path_level_6ghz;
        else                         lvl = m_max_path_level;
        return lvl;
        }

    // Gets the id of the path or of the subpath indexed
    WORD get_path_id ( WORD subpath_idx )
        {
        LWORD sts;
        WORD id = m_id;
        if ( NO_ENTRY == m_id ) // It has subpaths
            {
            if ( m_num_subpaths <= subpath_idx )
                {
                sts_fail ( &sts, __FILE__, __LINE__, RFP_SW_FAULT);
                }
            else  id = m_subpath[subpath_idx]->get_path_id (NO_ENTRY);
            }
        return id;
        }
        
    DOUBLE get_low_max_freq ( WORD start_idx = 0,
                              WORD end_idx = NO_ENTRY )  ;
        
    DOUBLE get_high_min_freq ( WORD start_idx = 0,
                               WORD end_idx = NO_ENTRY )  ;

    RFP_GAIN_ENTRY *get_base_pointer ( VOID ) { return m_base; };

    // Gets the component specified
    WORD get_component ( WORD index ) { return m_entry[index]; }
    WORD get_num_components ( VOID ) { return m_num_inline_components; }
    };

    
class RF_GEN_FAST_MODE_ENTRY
    {
private:
    RFP_GEN_ATTEN_MODES m_atten_mode;  // fixed, electronic
    FLOAT m_db_offset; // Offset from max setting
    FLOAT m_db_range; // How many db can it drop by
        
public:
    CONSTRUCTOR RF_GEN_FAST_MODE_ENTRY ( VOID ) { };
    ~RF_GEN_FAST_MODE_ENTRY ( VOID ) {};

    VOID init (RFP_GEN_ATTEN_MODES atten_mode,
                   FLOAT db_offset, FLOAT db_range )
        {
        m_atten_mode = atten_mode;
        m_db_offset  = db_offset;
        m_db_range   = db_range;
        }

    WORD  get_atten_mode( VOID ) { return ( m_atten_mode ); }
    FLOAT get_db_offset ( VOID ) { return ( m_db_offset  ); }
    FLOAT get_db_range  ( VOID ) { return ( m_db_range   ); }
    };


class RF_GEN_MODEL_ENTRY
    {
private:
    RF_GEN_FAST_MODE_ENTRY *m_mode_tab;
    BOOL    m_phase_settable  ; // Can phase relative to reference be set?
    DOUBLE  m_max_freq        ; // max frequency
    DOUBLE  m_min_freq        ; // min frequency
    FLOAT   m_max_gen_level   ; // max dBm level possible
    FLOAT   m_min_gen_level   ; // max dBm level possible
    LWORD   m_ss_direct       ; // stored states directly supported by the gen per head
    TEXT    *m_ss_prefix      ; // string prefix for activating stored states

public:
    CONSTRUCTOR RF_GEN_MODEL_ENTRY ( VOID )
        {
        m_mode_tab = NULL;
        m_ss_prefix = NULL;
        }
        
    ~RF_GEN_MODEL_ENTRY ( VOID )
        {
        if ( NULL != m_ss_prefix )  delete [] m_ss_prefix;
        m_mode_tab = NULL;
        m_ss_prefix = NULL;
        }

    LWORD init (RF_GEN_FAST_MODE_ENTRY    *mode_tab,
                   BOOL    phase_settable ,
                   DOUBLE  max_freq,
                   DOUBLE  min_freq,
                   FLOAT   max_gen_level   ,
                   FLOAT   min_gen_level   ,
                   LWORD   ss_direct       ,
                   TEXT   *ss_prefix         )
        {
        LWORD sts = STS_OK;
        m_phase_settable  = phase_settable;
        m_max_freq        = max_freq;
        m_min_freq        = min_freq;
        m_max_gen_level   = max_gen_level;
        m_min_gen_level   = min_gen_level;
        m_mode_tab        = mode_tab;
        m_ss_direct       = ss_direct      ;
        m_ss_prefix       = new TEXT [strlen(ss_prefix) + 1];
        if ( NULL == m_ss_prefix )
            {
            sts_fail ( &sts, __FILE__, __LINE__, RFP_SW_FAULT );
            }
        else strcpy ( m_ss_prefix, ss_prefix );
        return sts;
        }

    BOOL  get_phase_settable     ( VOID ) { return ( m_phase_settable ); }
    DOUBLE get_max_freq          ( VOID ) { return ( m_max_freq        ); } 
    DOUBLE get_min_freq          ( VOID ) { return ( m_min_freq        ); } 
    FLOAT get_max_gen_level      ( VOID ) { return ( m_max_gen_level   ); } 
    FLOAT get_min_gen_level      ( VOID ) { return ( m_min_gen_level   ); } 
    LWORD get_ss_direct          ( VOID ) { return ( m_ss_direct       ); } 
    TEXT *get_ss_prefix          ( VOID ) { return ( m_ss_prefix       ); } 
    WORD  get_atten_mode( WORD entry )
        {
        return ( m_mode_tab[entry].get_atten_mode() );
        }
        
    FLOAT get_db_offset ( WORD entry )
        {
        return ( m_mode_tab[entry].get_db_offset() );
        }
        
     FLOAT get_db_range  ( WORD entry )
        {
        return ( m_mode_tab[entry].get_db_range() );
        }
    };

class RFP_SRC_PATH_LIST
    {
private:
    WORD m_path_list [RFP_NUM_RANGE_MODES]
                     [NUM_RFP_TONE_TYPES]
                     [NUM_SHORT_GEN_TYPES]
                     [RFP_MAX_SRC_PATHS+1];
public:
    RFP_SRC_PATH_LIST(VOID)
        {
        for ( WORD i = 0; i < RFP_NUM_RANGE_MODES; i++ )
            for ( WORD j = 0; j < NUM_RFP_TONE_TYPES; j++ )
                for ( WORD k = 0; k < NUM_SHORT_GEN_TYPES; k++ )
                    for ( WORD l = 0; l < (RFP_MAX_SRC_PATHS+1); l++ )
                        m_path_list[i][j][k][l] = NO_ENTRY;
        }
    ~RFP_SRC_PATH_LIST(VOID){}

    VOID add ( RFP_RANGE_MODE range_mode,
               RFP_TONE_TYPE tone_type,
               SHORT_GEN_TYPE gen_type,
               WORD *path_list )
        {
        WORD i;
        WORD num_paths = path_list[0];
        for ( i = 0; i <= num_paths; i++ )
            {
            m_path_list[range_mode][tone_type][gen_type][i] = path_list[i];
            }
        }
      
    WORD get_num_entries ( RFP_RANGE_MODE range_mode,
                           RFP_TONE_TYPE tone_type,
                           SHORT_GEN_TYPE gen_type )
        {
        return ( m_path_list[range_mode][tone_type][gen_type][0] );
        }

    WORD get_entry ( RFP_RANGE_MODE range_mode,
                     RFP_TONE_TYPE tone_type,
                     SHORT_GEN_TYPE gen_type,
                     WORD entry )
        {
        WORD ans = NO_ENTRY;
        if ( entry < get_num_entries(range_mode,tone_type,gen_type ) )
            {
            ans = ( m_path_list[range_mode][tone_type][gen_type][entry+1] );
            }
        return ans;
        }
    };
   

// Class declarations allow compilation without class definitions
class    CONNECT_OBJECT         ;
class    TH_MANAGER             ;
class    LEVELS_FREQ_OBJECT     ;
class    RFP_CALFACTORS         ;
class    RFP_MEASURE_OBJECT     ;
class    RFP_CALCULATION_OBJECT ;
class    RFP_LOCAL_VAR_OBJECT   ;
class    GPIB_BUS               ;
  


////////////////////// Global Variables ////////////////////////////////////////
IMPORT(rfp_local.cxx)  RFP_SRC_PATH_LIST *glbl_src_path_list;
IMPORT(rfp_wrappers.c) RFP_STATUS        global_status_buf;
IMPORT(rfp_wrappers.c) RFP_PORT_LIST     port_list;        // The global port list
IMPORT(rfp_wrappers.c) RFP_PORT_LIST     port_list2;       // The other global port list
IMPORT(rfp_main.c)     FILE              *global_ostream;  // The global output pointer
IMPORT(rfp_local.cxx)  RFP_GAIN_ENTRY    src_comp[NUM_SRC_GAIN_COMPONENTS];
IMPORT(rfp_local.cxx)  RFP_GAIN_ENTRY    meas_comp[NUM_MEAS_GAIN_COMPONENTS];
IMPORT(rfp_local.cxx)  RFP_GAIN_PATH     src_gain_path [NUM_RFP_SRC_PATHS];
IMPORT(rfp_local.cxx)  RFP_GAIN_PATH     src_gain_twotone_path [NUM_RFP_SRC_TWOTONE_PATHS];
IMPORT(rfp_local.cxx)  RFP_GAIN_PATH     meas_gain_path [NUM_RFP_MEASURE_PATHS];
IMPORT(rfp_local.cxx)  RFP_GAIN_PATH     meas_subpath[NUM_MEAS_GAIN_SUBPATHS];
IMPORT(rfp_local.cxx)  RFP_GAIN_PATH     if_subpath[NUM_IF_GAIN_SUBPATHS];
IMPORT(rfp_local.cxx)  FLOAT             if_vect_gains [NUM_IF_GAIN_SUBPATHS];
IMPORT(rfp_local.cxx)  RF_GEN_MODEL_ENTRY  global_rf_gen_tab[];
IMPORT(rfp_local.cxx)  FIRST_LAST_ENTRY  meas_f_l_tab[RFP_NUM_ATTEN_PATH_MODES ]
                                                     [RFP_NUM_CONN_MEAS_OPTIONS]
                                                     [RFP_NUM_WBIF_OUTPUT_OPTS];

///////////////////// Function prototypes /////////////////////////////////
IMPORT(rfp_local.cxx) VOID              init_gen_tables ( VOID );
IMPORT(rfp_local.cxx) VOID              init_global_gain_tables ( VOID );

// These utility functions are used in a couple of places
VOID get_caltab_from_path_type  ( RFP_PATH_TYPES path_type, RFP_CALFACTOR_TAB *caltab );
VOID gen_short_sts_to_tone_type ( RF_GEN_SHORT_STS conn_sts, RFP_TONE_TYPE *tone_type );
VOID gen_type_to_short_type     ( RF_GEN_TYPE in_gen_type, SHORT_GEN_TYPE *gen_type  );
VOID src_short_type_to_gen_type ( WORD port_gens, SHORT_GEN_TYPE short_type,
                                  RF_GEN_TYPE *gen_type, BOOL lo_is_src = FALSE );
RF_GEN_SHORT_STS rfp_port_state_to_short_sts ( RF_GEN_TYPE gen,
                                               RFP_PORT_STATE conn_state );

VOID get_gain_path (RF_GEN_SHORT_STS conn_sts, RFP_GAIN_PATH  **gain_path );
VOID get_path_type (RF_GEN_SHORT_STS conn_sts, RFP_PATH_TYPES *path_type );

// src path
VOID get_first_and_last_path_index ( RF_GEN_SHORT_STS conn_sts, RF_GEN_TYPE gen_type,
                                     INT *first, INT *last );
// meas path
VOID get_first_and_last_meas_path_index ( RF_GEN_SHORT_STS conn_sts, INT *first, INT *last,
                                          RFP_ATTEN_PATH_MODE mode, WBIF_OUTPUT_OPTS opt,
                                          RFP_CONN_MEAS_OPTIONS meas_path );
LWORD get_atten_measure_path ( WORD hd, WORD port, INT first, INT last,
                               FLOAT level, DOUBLE freq, RFP_MEASURE_PATHS *path );

LWORD get_atten_vector_measure_path ( WORD hd, WORD port, INT first, INT last,
                                      FLOAT level, DOUBLE freq,
                                      RFP_MEASURE_PATHS *path );

// 6ghz measure head card
RFP_HEAD_CARD_TYPE get_head_card_type( WORD hd, WORD port );
BOOL  is_6ghz_head_card ( WORD hd, WORD port   );
LWORD meas1_reg ( BOOL is_6ghz_card, LWORD typ );
LWORD meas2_reg ( BOOL is_6ghz_card, LWORD typ );
                                   
                                   

// Conversions of units
LWORD any_level_units_to_dbm ( RFP_VOLTS_DBM units, FLOAT level_in, FLOAT *dbm_out );
LWORD any_ratio_to_pct ( FLOAT ratio, RFP_RATIO_UNITS ratio_units, FLOAT *ratio_pct );

// Global inventory tracking variable
extern BOOL global_inventory_run;

#endif  /* RFP_LOCAL_HXX*/


