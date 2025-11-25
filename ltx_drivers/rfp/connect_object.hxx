//////////////////////////////////////////////////////////////////////
//             Copyright 1998, LTX Corporation, Westwood, MA
//
// Author: Bob Nardi
// connect_object.hxx  --  
// 
//////////////////////////////////////////////////////////////////////
#ifdef CLASS_DOC
NAME
    CONNECT_OBJECT

BASE CLASS
    RFP_BASE_OBJECT

DESCRIPTION
    This class serves as the manager for rfgen to port endpoint connections.

METHODS

REVISION HISTORY

    98-11-13   gjr     Created shell

#endif // CLASS_DOC

#ifndef CONNECT_OBJECT_HXX
#define CONNECT_OBJECT_HXX

#include "include/ltx_std.h"
#include "include/rfp.h"
#include "include/tm_malloc_lib.ph"
#include "rfp_base_object.hxx"
    //#include "rfp_brick.hxx"
#include "th_manager.hxx"
#include "levels_freq_object.hxx"

typedef struct 
    {
    RFP_PORT_STATE port_state[RFP_MAX_PORTS];
    WORD  port_gen_assignment[RFP_MAX_PORTS];
    RF_GEN_CONNECT_STS  gen_state[NUM_RF_GEN];
    WORD     gen_port_assignment[NUM_RF_GEN];
    RFP_LO_USE                        lo_use;
    } RFP_CONN_STATE;
        

class CONNECT_OBJECT : public RFP_BASE_OBJECT
    {
private:

    TEXT        *m_obj_name;     /* Object name*/
    LWORD       m_num_st_states; /* Number of stored states*/

    RFP_CONN_STATE cur_a_state;
    RFP_CONN_STATE cur_b_state;
    RFP_CONN_STATE cur_state;
    RFP_CONN_STATE *hd_a_states;
    RFP_CONN_STATE *hd_b_states;

      
    TH_MANAGER * m_th_manager;
    LEVELS_FREQ_OBJECT * m_levels_freq_object;

    LWORD conn_rf(WORD port);
    LWORD conn_aux(WORD port);
    LWORD conn_tt(WORD port_num);
        
    LWORD conn_scalar(WORD port);
    LWORD conn_incident(WORD port);
    LWORD conn_reflected(WORD port);

    LWORD discon_src(WORD port_num);
    LWORD discon_meas(WORD port_num);

    VOID  copy_state(RFP_CONN_STATE * src, RFP_CONN_STATE * dest);
    VOID  set_state (RFP_CONN_STATE * new_state);
    VOID  init_ss(void){}
    BOOL  is_state_defined(LWORD ss){LWORD s; s =ss; return NO;}

    LWORD store_conn_states(LWORD ss){LWORD s; s =ss; return STS_OK;}
    LWORD store_gen_states(LWORD ss){LWORD s; s =ss; return STS_OK;}
    LWORD store_lo_state(LWORD ss) {LWORD s; s =ss; return STS_OK;}

    LWORD load_conn_states(LWORD ss){LWORD s; s =ss; return STS_OK;}
    LWORD load_gen_states(LWORD ss){LWORD s; s =ss; return STS_OK;}
    LWORD load_lo_state(LWORD ss){LWORD s; s =ss; return STS_OK;}

    VOID default_state ( RFP_CONN_STATE *st );
        
public:
    CONSTRUCTOR CONNECT_OBJECT ( VOID )
        : RFP_BASE_OBJECT ( )
        {
        }

    ~CONNECT_OBJECT ( VOID ) {}

    VOID init ( TEXT *name, LWORD ss, TH_MANAGER * th, LEVELS_FREQ_OBJECT * levels_freq_object ); 

    LWORD  store_state   ( LWORD ss );
    LWORD  restore_state ( LWORD ss );
    LWORD  activate      ( WORD head );
    LWORD  deactivate    ( WORD head );
    LWORD  reinit        (WORD head){WORD h; h=head;return STS_OK;}
    LWORD  init_hw       ( VOID );
    LWORD  set_current_head ( WORD hd )    {WORD h; h=hd; return STS_OK; }

    RF_GEN_TYPE get_rf_gen_type  ( WORD port );
    RF_GEN_TYPE get_aux_gen_type ( WORD port );
    LWORD  enable_lo(RFP_LO_USE use);
    LWORD  conn_source(RFP_CONN_SRC_OPTIONS opt, WORD port) ;        
    LWORD  conn_meas(RFP_CONN_MEAS_OPTIONS opt, WORD port );
    LWORD  disconnect(WORD port, RFP_CONNECT_TYPE type);

    LWORD  make_sure_module_is_available(WORD port);
        
    LWORD switch_inc_to_ref(WORD port_num);
    LWORD switch_ref_to_inc(WORD port_num);

    WORD   get_gen_port_assignment(RF_GEN_TYPE gen)
        {return(cur_state.gen_port_assignment[gen]);}

    VOID get_status (RFP_STATUS  *s);
    WORD   get_port_gen_assignment(WORD port)
        {return(cur_state.port_gen_assignment[port-1]);}
    RFP_PORT_STATE get_port_state(WORD port)
        {return(cur_state.port_state[port-1]);}
    LWORD enable_src(WORD port, RFP_GATE_MODES  gate_sts);

        
    // Every object
    LWORD  ltx_only_contains_reg ( LWORD id, BOOL *has_reg )
        {
         LWORD i;
         BOOL *h;

         i = id;
         h =has_reg; 
         
        return STS_OK;
        }
        
    LWORD  ltx_only_reg_write ( LWORD id, LWORD data, LWORD mask )
        {
         LWORD i;
         LWORD d;
         LWORD m;

         i = id;
         d = data;
         m =mask;
                  
        return STS_OK;
        }
        
    LWORD  ltx_only_reg_read ( LWORD id, LWORD *val ) 
        {
        LWORD i;
        LWORD *v;

        i = id;
        v =val; 
        return STS_OK;
        }

         
    };

#endif // CONNECT_OBJECT_HXX

