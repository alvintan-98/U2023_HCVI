//////////////////////////////////////////////////////////////////////
//             Copyright 1998, LTX Corporation, Westwood, MA
//
// Author: Jerry Rubino
// external_attenuator.hxx  --  
// 
//   00-08-15    dlr     Added 5'th RF gen
//
//////////////////////////////////////////////////////////////////////
#ifdef CLASS_DOC
NAME
   EXTERNAL_ATTENUATOR

BASE CLASS
    RFMP_BASE_OBJECT

DESCRIPTION
    This class will serve as the interface to the external attenuator
    part of the TH object.  It has the following features:
        * Ability to store its own states
        * Ability to store the next state to set it to

DESIGN IMPLICATIONS
    * The TH object will need to keep the attenuator path constant LWORD
      distinct from the endpoint path constant.

METHODS


REVISION HISTORY

    98-10-17   gjr     Created


#endif // CLASS_DOC

#ifndef EXTERNAL_ATTENUATOR_HXX
#define EXTERNAL_ATTENUATOR_HXX

#include "include/ltx_std.h"
#include "include/rfmp.h"
#include "rfmp_local.hxx"
#include "rfmp_util.hxx"
#include "rfmp_base_object.hxx"

// This class can be used in several different ways,
// which seem to keep on occurring
class LEVEL_PATH_PAIR
    {
public:
    FLOAT  dbmlevel;
    BOOL   is_valid;
    BOOL   gen_is_too_low;
    BOOL   is_under_1db_comp;
    BOOL   path_is_locked;
    WORD   path;
    WORD   path_type;
    VOID   dump ( VOID )
        {
        printf ( "    Is valid is %s, gen is too low is %s, Dbmlevel is : %f\n",
                 is_valid?"TRUE":"FALSE",
                 gen_is_too_low?"TRUE":"FALSE",
                 dbmlevel);
        printf ( "    Path is %d, Path type is %d\n", path, path_type );
        }
    };

// Storage for stored states
class ATTEN_PATH_STATE
    {
private:
    FLOAT            m_port_dbm    ; // The port dbmlevel
    DOUBLE           m_port_freq   ; // The port frequency
    BOOL             m_atten_path_locked ; // Can the path be changed?
    RF_GEN_SHORT_STS m_conn_sts    ; // The type of generator connection
    WORD             m_port        ; // The port the gen is connected to
    BOOL             m_is_gated_on ; //If the gen port is gated on
    WORD             m_atten_path  ; // The ltx hardware attenuator path
                                          //   that the gen is connected to 
public:
    CONSTRUCTOR ATTEN_PATH_STATE ( VOID ) { clear(); }

    ~ATTEN_PATH_STATE ( VOID ) { clear(); }

    LWORD reinit(WORD hd){WORD h; h=hd; return STS_OK;}

     
    WORD  get_atten_path_locked ( VOID )        { return m_atten_path_locked; }
    FLOAT get_port_dbm ( VOID )                 { return m_port_dbm; }
    DOUBLE get_port_freq ( VOID )               { return m_port_freq; }
    WORD  get_port ( VOID )                     { return m_port; }
    WORD  get_atten_path ( VOID )               { return m_atten_path; }
    WORD  get_conn_sts ( VOID )                 { return m_conn_sts; }
    BOOL  get_is_gated_on ( VOID )              { return m_is_gated_on; }
        
    VOID  store_atten_path_locked   ( BOOL atten_path_locked )
                                { m_atten_path_locked = atten_path_locked; }
    VOID  store_port_dbm     ( FLOAT port_dbm) { m_port_dbm = port_dbm;      }
    VOID  store_port_freq    ( DOUBLE freq )   { m_port_freq = freq;         } 
    VOID  store_port         ( WORD port )     { m_port = port;              } 
    VOID  store_atten_path   ( WORD path )     { m_atten_path = path;        } 
    VOID  store_conn_sts     ( WORD conn_sts ) { m_conn_sts = (RF_GEN_SHORT_STS)conn_sts;  } 
    VOID  store_is_gated_on  ( BOOL is_gated_on ) { m_is_gated_on = is_gated_on; }

    VOID clear  ( VOID );
    VOID store ( WORD port, WORD path, WORD conn_sts, 
                 FLOAT port_dbm, DOUBLE freq, BOOL atten_path_locked );
    VOID state_copy ( ATTEN_PATH_STATE &st );
    BOOL state_match ( ATTEN_PATH_STATE &st );
    VOID dump ( VOID );
    };


class EXTERNAL_ATTENUATOR : public RFMP_BASE_OBJECT
    {
private:
    TH_MANAGER         *m_th;        // pointer to the th manager
    RFMP_GEN_PATH_TYPE        m_gen_type;   // generator type
    ATTEN_PATH_STATE   m_cur_state;  // The current state
    ATTEN_PATH_STATE   m_next_state; // The next state
    ATTEN_PATH_STATE   m_save_state[MAX_HEAD_NUM];
                                        // The current state when
                                        // heads are switched

    // The attenuator path stored states data tables
    ATTEN_PATH_STATE  *m_state_data[MAX_HEAD_NUM];

public:
    CONSTRUCTOR EXTERNAL_ATTENUATOR ( VOID ) : RFMP_BASE_OBJECT ()
        {
        WORD hd_idx;
        m_th            = NULL;
        for (hd_idx = 0; hd_idx < MAX_HEAD_NUM; hd_idx++)
            {
            m_state_data[hd_idx] = NULL;
            }
        }

    ~EXTERNAL_ATTENUATOR ( VOID )
        {
        WORD hd_idx;
        for (hd_idx = 0; hd_idx < MAX_HEAD_NUM; hd_idx++)
            {
            wipe(hd_idx+1);
            }
        m_th = NULL;
        }

    VOID wipe ( WORD hd );

    VOID init ( TEXT *name, LWORD ss, RFMP_GEN_PATH_TYPE gen_type, TH_MANAGER *th );
        
    LWORD store_state   ( LWORD ss );
    LWORD restore_state ( LWORD ss );
        
    LWORD activate      (WORD hd);
    LWORD deactivate    (WORD hd);
    LWORD reinit        (WORD hd);
    LWORD init_hw       ( VOID );

    DOUBLE get_current_port_freq ( VOID )        { return m_cur_state.get_port_freq(); }
    FLOAT get_current_port_dbm ( VOID )         { return m_cur_state.get_port_dbm(); }
    WORD  get_current_conn_sts ( VOID )         { return m_cur_state.get_conn_sts(); }
    WORD  get_current_port ( VOID )             { return m_cur_state.get_port(); }
    WORD  get_current_atten_path ( VOID )       { return m_cur_state.get_atten_path(); }
    BOOL  get_current_is_gated_on ( VOID )      { return m_cur_state.get_is_gated_on(); }
    BOOL  get_current_atten_path_locked ( VOID )
                                                { return m_cur_state.get_atten_path_locked();}

    DOUBLE get_next_port_freq ( VOID )        { return m_next_state.get_port_freq(); }
    FLOAT get_next_port_dbm ( VOID )         { return m_next_state.get_port_dbm(); }
    WORD  get_next_conn_sts ( VOID )         { return m_next_state.get_conn_sts(); }
    WORD  get_next_port ( VOID )             { return m_next_state.get_port(); }
    WORD  get_next_atten_path ( VOID )       { return m_next_state.get_atten_path(); }
    BOOL  get_next_is_gated_on ( VOID )      { return m_next_state.get_is_gated_on(); }
    BOOL  get_next_atten_path_locked ( VOID )
                                             { return m_next_state.get_atten_path_locked();}

    // Return whether the state will change if the state ss is restored
    BOOL  state_will_change ( LWORD ss );
    VOID  set_next_port ( WORD port );
    VOID  set_next_gate_off (  WORD port );
    VOID  set_next_gate_on ( WORD port );
        
    // It is assumed that the path adj mode will be set before 'set_next_atten'
    VOID  set_next_atten_path_locked (  WORD port, BOOL atten_path_locked );
        
    // It is assumed that the path adj mode will be set before this
    VOID  set_next_atten ( WORD port, WORD path, RF_GEN_SHORT_STS conn_sts,
                   BOOL atten_path_locked, FLOAT port_dbm, DOUBLE port_freq );
         
    LWORD get_level_path_combos ( WORD port, 
                                  DOUBLE freq, FLOAT port_dbmlevel, 
                                  RF_GEN_SHORT_STS conn_sts, RFMP_RANGE_MODE range_mode,
                                  LEVEL_PATH_PAIR *level_path_combo );

    LWORD  set_ext_atten_to_next ( VOID );
    LWORD  set_ext_atten_to_next_gate ( VOID );
    VOID dump ( VOID );
    FLOAT get_max_portlevel ( RFMP_CALFACTORS *cal_obj,
                              WORD port, WORD cal_port, DOUBLE freq,
                              RF_GEN_SHORT_STS conn_sts,
                              RFMP_RANGE_MODE range_mode,
                              FLOAT gen_max_level );

    };        

#endif







