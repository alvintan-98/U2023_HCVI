//////////////////////////////////////////////////////////////////
//    rf_gen_type_tab.hxx    Resolution Bandwidth Parameters for RFMP
//
//////////////////////////////////////////////////////////////////

#ifdef CLASS_DOC

NAME
    RF_GEN_TYPE_TAB

BASE CLASS
    NONE

DESCRIPTION
    This is a static table of all the rf gen specific parameters.
    Care has been taken to make this table:
        1) Independent of the order of the RF_GEN_TYPES
        2) Importable by all subsystems which may use it.  This is
           done by keeping everything in a .hxx/inline

DATA TYPES
    RF_GEN_TYPE - The rf generator lookup variable

METHODS

NOTE
    Create a single static/global instance of this class to prevent it from
    being recreated every time it is instantiated.

REVISION HISTORY

    00-08-07    dlr     Created from rfp_gen_type_tab.hxx

#endif // CLASS_DOC

#ifndef RF_GEN_TYPE_TAB_HXX
#define RF_GEN_TYPE_TAB_HXX

#include "include/ltx_std.h"
#include "include/rfmp.h"
#include "include/rfmp_local.hxx"

enum RF_GEN_TYPE
    {
    RF_GEN_SMHU   = 0,
    RF_GEN_SME03     ,
    RF_GEN_SMIQ      ,
    NUM_RF_GEN_TYPES  // Cheap way to get the number of modes
    };

class RF_GEN_TAB_ENTRY
    {
private:
    FLOAT   m_max_elec_atten  ; // max dBm electronic attenuation
    FLOAT   m_min_elec_atten  ; // min dBm electronic attenuation
    FLOAT   m_max_fixed_atten ; // max dBm fixed attenuation
    FLOAT   m_min_fixed_atten ; // min dBm fixed attenuation
    LWORD   m_ss_direct       ; // stored states directly supported by the gen
    TEXT    *m_ss_prefix      ; // string prefix for activating stored states

public:
    CONSTRUCTOR RF_GEN_TAB_ENTRY ( VOID ) { m_ss_prefix = NULL; }
    ~RF_GEN_TAB_ENTRY ( VOID )
        {
        if ( NULL != m_ss_prefix )  delete [] m_ss_prefix;
        }

    VOID add_mode (FLOAT   max_elec_atten  ,
                   FLOAT   min_elec_atten  ,
                   FLOAT   max_fixed_atten ,
                   FLOAT   min_fixed_atten ,
                   LWORD   ss_direct       ,
                   TEXT   *ss_prefix         )
        {
        m_max_elec_atten  = max_elec_atten ;
        m_min_elec_atten  = min_elec_atten ;
        m_max_fixed_atten = max_fixed_atten;
        m_min_fixed_atten = min_fixed_atten;
        m_ss_direct       = ss_direct      ;
        m_ss_prefix       = new TEXT [strlen(ss_prefix) + 1];
        assert ( NULL != m_ss_prefix );
        strcpy ( m_ss_prefix, ss_prefix );
        }

    FLOAT get_max_elec_atten     ( VOID ) { return ( m_max_elec_atten     ); } 
    FLOAT get_min_elec_atten     ( VOID ) { return ( m_min_elec_atten     ); } 
    FLOAT get_max_fixed_atten    ( VOID ) { return ( m_max_fixed_atten    ); } 
    FLOAT get_min_fixed_atten    ( VOID ) { return ( m_min_fixed_atten    ); } 
    LWORD get_ss_direct          ( VOID ) { return ( m_ss_direct          ); } 
    TEXT *get_ss_prefix          ( VOID ) { return ( m_ss_prefix          ); } 
    };


class RF_GEN_TYPE_TAB
    {
private:
    RF_GEN_TAB_ENTRY rf_gen_tab[NUM_RF_GEN_TYPES];

public:
    CONSTRUCTOR RF_GEN_TYPE_TAB ( VOID )
        {
        rf_gen_tab[RF_GEN_SMHU ].add_mode   ( 0.0, -20.0, 0.0, -120.0, 500, "!" );
        rf_gen_tab[RF_GEN_SME03].add_mode   ( 0.0, -20.0, 0.0, -120.0, 500, "!" );
        rf_gen_tab[RF_GEN_SMIQ ].add_mode   ( 0.0, -20.0, 0.0, -120.0, 500, "!" );
        }

    ~RF_GEN_TYPE_TAB ( VOID )  { }

    FLOAT get_max_elec_atten  ( RF_GEN_TYPE rf_gen ) { return ( rf_gen_tab[rf_gen].get_max_elec_atten () ); }
    FLOAT get_min_elec_atten  ( RF_GEN_TYPE rf_gen ) { return ( rf_gen_tab[rf_gen].get_min_elec_atten () ); }
    FLOAT get_max_fixed_atten ( RF_GEN_TYPE rf_gen ) { return ( rf_gen_tab[rf_gen].get_max_fixed_atten() ); }
    FLOAT get_min_fixed_atten ( RF_GEN_TYPE rf_gen ) { return ( rf_gen_tab[rf_gen].get_min_fixed_atten() ); }
    LWORD get_ss_direct       ( RF_GEN_TYPE rf_gen ) { return ( rf_gen_tab[rf_gen].get_ss_direct      () ); }
    TEXT *get_ss_prefix       ( RF_GEN_TYPE rf_gen ) { return ( rf_gen_tab[rf_gen].get_ss_prefix      () ); }
    };

// Create this static/global tab and were all set.
extern RF_GEN_TAB global_rf_gen_tab;

#endif // RF_GEN_TYPE_TAB_HXX



