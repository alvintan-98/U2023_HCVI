//////////////////////////////////////////////////////////////////////
//             Copyright 1998, LTX Corporation, Westwood, MA
//
// Author: Dave Ruhl
// connect_object.hxx  --  
// 
//  01-03-11    pssm    SPR LTXun14139 - included VxWorks files 'vxWorks.h' and 'sysLib.h'
//  00-08-15    dlr     Added 5'th RF gen
//  00-08-04    Created from rfp_connect_object.cxx  
//
//////////////////////////////////////////////////////////////////////
#ifdef VXWORKS
#include "vxWorks.h"
#include "sysLib.h"
#endif /* VXWORKS */

#include "rfmp_std_lib_includes.h"

#include "include/ltx_std.h"
#include "include/rfmp.h"
#include "include/tm_malloc_lib.ph"
#include "rfmp_connect_object.hxx"
#include "rfmp_levels_freq_object.hxx"
#include "include/head_util.h"
#include "include/tm_head_util.h"
#include "include/tm_tbox_lib.ph"
#include "include/rfmp_sts.blt.h"
#include "include/tm_macros.h"
#include "rfmp_local.hxx"

///////////////////////////////////////////////////////////////////
// 
// copy_state function -- Private
//
///////////////////////////////////////////////////////////////////

VOID CONNECT_OBJECT::copy_state(RFMP_CONN_STATE * src, RFMP_CONN_STATE *  dest)
    {
    WORD i;

    for (i=0; i<RFMP_MAX_PORTS; i++) dest->port_state[i] = src->port_state[i];
    for (i=0; i<RFMP_MAX_PORTS; i++) dest->port_gen_assignment[i] = src->port_gen_assignment[i];
    for (i=0; i<NUM_RFMP_GEN_PATHS   ; i++) dest->gen_state[i] = src->gen_state[i]; 
    for (i=0; i<NUM_RFMP_GEN_PATHS   ; i++) dest->gen_port_assignment[i] = src->gen_port_assignment[i];
    dest->lo_use                     = src->lo_use; 
    }                            
///////////////////////////////////////////////////////////////////
// 
// set_state function -- Private
//
///////////////////////////////////////////////////////////////////

VOID  CONNECT_OBJECT::set_state (RFMP_CONN_STATE  * next_state)
    {
    WORD i;
    RFMP_PORT_STATE next, curr;

    //FIRST, Gate off anything thats going to be gated off in the next state
    for (i=0; i<RFMP_MAX_PORTS; i++)
        {
        next =  next_state->port_state[i];
        curr =  cur_state.port_state[i];
        if(PORT_SRC_DISABLED(next) && PORT_SRC_ENABLED(curr)) enable_src(i+1,RFMP_GATE_OFF);
        }
    
    //THEN, disconnect everything thats either disconnected or different in
    //  the next state. If current state is Vector and next state is vector
    //  leave connected. They will get changed when connect is called
    for (i=0; i<RFMP_MAX_PORTS; i++)
        {
        next =  next_state->port_state[i];
        curr =  cur_state.port_state[i];
        
        if( (PORT_IS_MEAS(curr)   && PORT_IS_NOT_MEAS(next)) ||
            (PORT_IS_SCALAR(curr) && PORT_IS_NOT_SCALAR(next)) ||
            (PORT_IS_VECTOR(curr) && PORT_IS_SCALAR(next)) )
            {
            discon_meas(i+1);
            }

        if ( (PORT_IS_SRC(curr)    && PORT_IS_NOT_SRC(next)) ||
             ((curr & SOURCE_MASK) != (next & SOURCE_MASK) ) )
            {
            discon_src(i+1);
            }
        }

    //THEN, we reconnect up everything
    for (i=0; i<RFMP_MAX_PORTS; i++)
        {
        next =  next_state->port_state[i];

        if(PORT_IS_MEAS(next))
            {
            if(PORT_IS_SCALAR(next))
                conn_scalar(i+1);
            else if(PORT_IS_REFLECTED(next))
                conn_reflected(i+1);
            else
                conn_incident(i+1);
            }
        if(PORT_IS_SRC(next))
            {
            if (PORT_IS_TT(next))
                conn_tt(i+1);
            else if(PORT_IS_RF(next))
                conn_rf(i+1);
            else
                conn_aux(i+1);
            }
        }
    //THEN, and gate on anytjing that was gated off in last state 
    for (i=0; i<RFMP_MAX_PORTS; i++)
        {
        next =  next_state->port_state[i];
        curr =  cur_state.port_state[i];
        if(PORT_SRC_DISABLED(curr) && PORT_SRC_ENABLED(next))
            enable_src(i+1,RFMP_GATE_ON);
        }
    
    // Set the LO to sourcing or measuring
    cur_state.lo_use = next_state->lo_use;
    }          
///////////////////////////////////////////////////////////////////
// 
// init_hw function -- Public
//
///////////////////////////////////////////////////////////////////

LWORD CONNECT_OBJECT::init_hw(VOID)
    {
    WORD i;
    RFMP_CONN_STATE local_state;
    LWORD sts=STS_OK;

    // Specifically disconnect all ports to be safe
    for (i=1; i<=RFMP_MAX_PORTS; i++)
        {
        if((sts=disconnect(i, RFMP_SRC_AND_MEAS)) !=STS_OK) break;
        }

    // Set the default state
    default_state ( &local_state );
    set_state ( &local_state );
    
    return(sts);
    }   
///////////////////////////////////////////////////////////////////
// 
// store_state function -- Public
//
///////////////////////////////////////////////////////////////////

LWORD  CONNECT_OBJECT::store_state   ( LWORD ss )
    {
     if      (Is_Head_A(cur_active_head)) copy_state(&cur_state , &hd_a_states[ss]);
     else if (Is_Head_B(cur_active_head)) copy_state(&cur_state , &hd_b_states[ss]);
     return STS_OK;
    }
///////////////////////////////////////////////////////////////////
// 
// restore_state function -- Public
//
///////////////////////////////////////////////////////////////////

LWORD  CONNECT_OBJECT::restore_state   ( LWORD ss )
    {
    if      (Is_Head_A(cur_active_head)) copy_state(&hd_a_states[ss], &cur_state );
    else if (Is_Head_B(cur_active_head)) copy_state(&hd_b_states[ss], &cur_state );
    return STS_OK;
    }
///////////////////////////////////////////////////////////////////
// 
// Deactivate function -- Public
//
///////////////////////////////////////////////////////////////////

LWORD CONNECT_OBJECT::deactivate(WORD head)
    {
    LWORD sts = STS_OK;
    
    DBX_BEGIN("CONN_OBJECT.deactivate");

    //The hardware saves the state of the RF Modules, so there is no
    //   need for us to restore the state when the head is activated.
    //   We do need to save the cur state, however,  so when we activate the
    //   head, we can update cur_state to reflect the hardware state for
    //   that head
        
    if     (head == RFMP_HEAD_A) copy_state(&cur_state, &cur_a_state);
    else if(head == RFMP_HEAD_B) copy_state(&cur_state, &cur_b_state);

    DBX_END();
    return sts;
    }

///////////////////////////////////////////////////////////////////
// 
// Activate function -- Public
//
///////////////////////////////////////////////////////////////////

LWORD CONNECT_OBJECT::activate(WORD head)
    {
    DBX_BEGIN("CONN_OBJECT.activate");

    //All we need to do is copy the head state into cur_state
    //  to reflect the hardware state which should not have changed
    //  since it was deactivated.

    //The TH manager will actually set the head mux and switch
    // the generators to this head.

    //The levels_freq_object will need to gate on the sources after
    // the generators have been set up.
    //***NOTE*** they will need to be ghated on, even if the generator
    // and path do not change since they were gated off when the head
    //  was deactivated.

    m_th_manager->activate(head);  // Sets the mux ctl, head mask
    if      (head == RFMP_HEAD_A) copy_state(&cur_a_state, &cur_state);
    else if (head == RFMP_HEAD_B) copy_state(&cur_b_state, &cur_state);
    DBX_END();
    return STS_OK;
    }

///////////////////////////////////////////////////////////////////
//  -- Public
// Enable source. Called to enable an output.
//  If src is gated on, but not enabled, no output
//
///////////////////////////////////////////////////////////////////
LWORD CONNECT_OBJECT::enable_src(WORD port, RFMP_GATE_MODES  gate_sts)
    {
    RFMP_PORT_STATE cps= cur_state.port_state[port-1];

    if( PORT_IS_NOT_SRC(cps) ||
        ((gate_sts == RFMP_GATE_OFF) && PORT_SRC_DISABLED(cps) ) ||
        ((gate_sts == RFMP_GATE_ON ) && PORT_SRC_ENABLED(cps)  ) )
        return STS_OK;

    if(gate_sts == RFMP_GATE_ON)
        {
        m_th_manager->set_src_control(port, TRUE);
        cur_state.port_state[port-1] =
            (RFMP_PORT_STATE)(cur_state.port_state[port-1] | PORT_OUT_ENABLE);
        return(m_th_manager->gate_port_on(port));
        }
    else
        {
        m_th_manager->set_src_control(port, FALSE);
        cur_state.port_state[port-1] =
            (RFMP_PORT_STATE)(cur_state.port_state[port-1] & ~PORT_OUT_ENABLE);
        return(m_th_manager->gate_port_off(port));
        }
    }

/*-h- LWORD CONNECT_OBJECT::make_sure_module_is_available(WORD port) 
 * 
 *       port - the port for the specified module
 *
 *  This function makes sure that the entire module is available
 *  for use.  If not, a fault returns.
 */
LWORD CONNECT_OBJECT::make_sure_module_is_available(WORD port)
    {
    LWORD sts = STS_OK;
    WORD  port_list[PORTS_PER_RFMP_MODULE];
    LWORD i;
    BOOL  port_clear = YES;
    RFMP_MODULE module;

    // Get all the ports on the same module as this one
    module = m_th_manager->get_module_from_port    ( port );
    sts    = m_th_manager->get_all_ports_on_module ( module, port_list );
    if ( STS_OK != sts ) return sts;
    
    // Check to make sure all the ports are clear except for the
    // specific port we are asking for.  
    for ( i = 0; i < PORTS_PER_RFMP_MODULE; i++ )
        {
        if ( 0 != cur_state.port_gen_assignment[port_list[i]-1] )
            {
            port_clear = NO;
            break;
            }
        }

    // If the port is not clear, fault
    if ( NO == port_clear )
        {
        LWORD       fault;
        if      ( RFMP_MODULE_0 == module ) fault = RFMP_MODULE_0_STILL_CONNECTED;
        else if ( RFMP_MODULE_1 == module ) fault = RFMP_MODULE_1_STILL_CONNECTED;
        else if ( RFMP_MODULE_2 == module ) fault = RFMP_MODULE_2_STILL_CONNECTED;
        else if ( RFMP_MODULE_3 == module ) fault = RFMP_MODULE_3_STILL_CONNECTED;
        else                               fault = RFMP_SW_FAULT;
        sts_fail ( &sts, __FILE__, __LINE__, fault );
        }
    return sts;
    }
        


///////////////////////////////////////////////////////////////////
// 
// Get status function -- Public
//
///////////////////////////////////////////////////////////////////
VOID CONNECT_OBJECT::get_status(RFMP_STATUS *s)
    {
    WORD i,p;
    RFMP_PORT_STATE cps;

        
    for(i=0; i<RFMP_MAX_PORTS; i++)
        {
        p=i+1;
        s->port_status[i].state = cur_state.port_state[i];
        s->port_status[i].gen =0;
        cps = cur_state.port_state[i];

        if(PORT_IS_MEAS(cps) || (cps & PORT_AUX_LO))
            s->port_status[i].gen |=  GEN_BIT(local_osc_path(p));
        if(cps & PORT_AUX) /* Secondary gen */
            {
            if( (p==1) || (p==3) || (p==5) || (p==7) )
                s->port_status[i].gen |= GEN_BIT(RFMP_GEN_PATH_3);
            else if ( (p==2) || (p==4) || (p==6) || (p==8) )
                s->port_status[i].gen |= GEN_BIT(RFMP_GEN_PATH_4);
            else if ( (p==9) || (p==11) || (p==13) || (p==15) )
                s->port_status[i].gen |= GEN_BIT(RFMP_GEN_PATH_1);
            else
                s->port_status[i].gen |= GEN_BIT(RFMP_GEN_PATH_2);
            }
        if(cps & PORT_RF) /* Primary gen */
            {
            if( (p==1) || (p==3) || (p==5) || (p==7) )
                s->port_status[i].gen |= GEN_BIT(RFMP_GEN_PATH_1);
            else if ( (p==2) || (p==4) || (p==6) || (p==8) )
                s->port_status[i].gen |= GEN_BIT(RFMP_GEN_PATH_2);
            else if ( (p==9) || (p==11) || (p==13) || (p==15) )
                s->port_status[i].gen |= GEN_BIT(RFMP_GEN_PATH_3);
            else
                s->port_status[i].gen |= GEN_BIT(RFMP_GEN_PATH_4);
            }
        s->src_output_status[i]=m_th_manager->get_src_status(i+1);
        }
    m_th_manager->get_reg_status(s);
    }
///////////////////////////////////////////////////////////////////
// 
// Connect source function -- Public
//
///////////////////////////////////////////////////////////////////
LWORD  CONNECT_OBJECT::conn_source(RFMP_CONN_SRC_OPTIONS opt, WORD port) 
    {

    switch(opt)
        {
        case RFMP_SRC_RF:
          return(conn_rf(port));
          break;
        case RFMP_SRC_AUX:
          return(conn_aux(port));
          break;
        case RFMP_CONN_SRC_TWOTONE:
          return(conn_tt(port));
          break;
        default:
          return RFMP_SW_FAULT;
          break;
                  
        }
    }
        
///////////////////////////////////////////////////////////////////
// 
// Connect measure function -- Public
//
///////////////////////////////////////////////////////////////////

LWORD  CONNECT_OBJECT::conn_meas(RFMP_CONN_MEAS_OPTIONS opt, WORD port) 
    {

    switch(opt)
        {
         case MEAS_SCALAR:
           return(conn_scalar(port));
           break;
         case MEAS_INCIDENT:
           return(conn_incident(port));
           break;
         case MEAS_REFLECTED:
           return(conn_reflected(port));
           break;
         default:
           return RFMP_SW_FAULT;
           break;     
        }
    }
        
///////////////////////////////////////////////////////////////////
// 
// Disconnect function -- Public
//
///////////////////////////////////////////////////////////////////

LWORD  CONNECT_OBJECT::disconnect(WORD port,RFMP_CONNECT_TYPE type) 
    {
    LWORD sts =STS_OK; 


    switch(type)
        {
        case RFMP_SOURCE:
           return(discon_src(port));
           break;
        case RFMP_MEASURE:
           return(discon_meas(port));
           break;
        case RFMP_SRC_AND_MEAS:
           if((sts = discon_src(port)) !=STS_OK)
               return(sts);
           else
               return(discon_meas(port));
           break;
        default:
           return RFMP_SW_FAULT;
           break;                  
        }
    }
        

///////////////////////////////////////////////////////////////////
// 
// enable lo function -- Public
//
///////////////////////////////////////////////////////////////////

LWORD  CONNECT_OBJECT::enable_lo(RFMP_LO_USE use)
    {
    return STS_OK;
    }
        


///////////////////////////////////////////////////////////////////
// 
// Connect RF function -- Private
//    
//     
///////////////////////////////////////////////////////////////////
// Source only
LWORD CONNECT_OBJECT::conn_rf(WORD port)
    {
    LWORD sts = STS_OK;
     RFMP_GEN_PATH_TYPE gen;
    RFMP_PORT_STATE cps= cur_state.port_state[port-1];

    if(PORT_NOT_POPULATED(cps))
        return RFMP_INVALID_PORT_DATA;
    if(PORT_IS_AUX(cps) || PORT_IS_SCALAR(cps))
        return RFMP_PORT_BUSY;
    if(PORT_IS_RF(cps))
        return STS_OK;  // If all ready RF, ignore the command
    else
        {
        // RF1 on ports 1,3,5,7 RF2 on 2,4,6,8, RF3 on 9,11,13,15 RF4 on 10,12,14,16
        gen = get_rf_gen_pri_type ( port );
        if(cur_state.gen_state[gen] == RFMP_GEN_NOT_AVAIL)
            {
            return RFMP_RF_GENERATOR_NOT_AVAIL;
            }
        else if (cur_state.gen_state[gen] != RFMP_GEN_DISCON)
            {
            return RFMP_RF_GENERATOR_BUSY;
            }

        if( (sts=m_th_manager->conn_port_rf(port, gen)) != STS_OK)
            return sts;
        
        cur_state.port_state[port-1] =(RFMP_PORT_STATE)(cur_state.port_state[port-1] | PORT_RF);
        cur_state.gen_state[gen]           = GEN_RFMP;
        cur_state.gen_port_assignment[gen] = port;        
        cur_state.port_gen_assignment[port-1] |= GEN_BIT(gen);
        return STS_OK;
        }
    }

///////////////////////////////////////////////////////////////////
// 
// Connect AUX function -- Private
//
///////////////////////////////////////////////////////////////////

LWORD CONNECT_OBJECT::conn_aux(WORD port)
    {
    LWORD sts = STS_OK;
     RFMP_GEN_PATH_TYPE gen;
    RFMP_PORT_STATE cps= cur_state.port_state[port-1];

    if(PORT_NOT_POPULATED(cps))
        return RFMP_INVALID_PORT_DATA;
    if((cps & PORT_RF) || PORT_IS_SCALAR(cps))
        return RFMP_PORT_BUSY;
    if((cps & PORT_AUX) || (cps & PORT_AUX_LO))
        return STS_OK;  // If all ready AUX of some kind, ignore the command
       
    // RF3 on ports 1,3,5,7 RF4 on 2,4,6,8, RF1 on 9,11,13,15 RF2 on 10,12,14,16
    gen = get_rf_gen_sec_type ( port );

    if(cur_state.gen_state[gen] == RFMP_GEN_NOT_AVAIL)
        return RFMP_RF_GENERATOR_NOT_AVAIL;
    else if (cur_state.gen_state[gen] != RFMP_GEN_DISCON)
        return RFMP_RF_GENERATOR_BUSY;
    if( (sts=m_th_manager->conn_port_aux(port, gen)) != STS_OK)
        return sts;

    cur_state.gen_state[gen]     =RFMP_GEN_AUX;
    cur_state.port_state[port-1] =(RFMP_PORT_STATE)(cur_state.port_state[port-1] | PORT_AUX);
           
    //else
       // {
       // cur_state.gen_state[gen]     =GEN_AUX_LO;
       // cur_state.port_state[port-1] =(RFMP_PORT_STATE)(cur_state.port_state[port-1] | PORT_AUX_LO);
       // }(dlr)
    cur_state.gen_port_assignment[gen] =port;
    cur_state.port_gen_assignment[port-1] |= GEN_BIT(gen);
    return STS_OK;
    }

///////////////////////////////////////////////////////////////////
// 
// Connect TT function -- Private
//
///////////////////////////////////////////////////////////////////

LWORD CONNECT_OBJECT::conn_tt(WORD port)
    {
    LWORD sts = STS_OK;
     RFMP_GEN_PATH_TYPE rf_gen, sec_gen;
    RFMP_PORT_STATE cps= cur_state.port_state[port-1];

    if(PORT_NOT_POPULATED(cps))
        return RFMP_INVALID_PORT_DATA;
    if(PORT_IS_TT(cps))
        return STS_OK;
    if(PORT_IS_SRC(cps) || PORT_IS_SCALAR(cps))
        return RFMP_PORT_BUSY;

    rf_gen  = get_rf_gen_pri_type  ( port );
    sec_gen = get_rf_gen_sec_type ( port );
      
    if((cur_state.gen_state[rf_gen] == RFMP_GEN_NOT_AVAIL) ||
           (cur_state.gen_state[sec_gen] == RFMP_GEN_NOT_AVAIL))
        return RFMP_RF_GENERATOR_NOT_AVAIL;
    else if ((cur_state.gen_state[rf_gen] != RFMP_GEN_DISCON)||
             (cur_state.gen_state[sec_gen] != RFMP_GEN_DISCON))
        return RFMP_RF_GENERATOR_BUSY;

    if( (sts=m_th_manager->conn_port_tt(port, rf_gen, sec_gen)) != STS_OK)
        return sts;

    cur_state.port_state[port-1] =(RFMP_PORT_STATE)(cur_state.port_state[port-1] |  PORT_RF);        
    //if(aux_gen == RFMP_GEN_PATH_3 || aux_gen == RFMP_GEN_PATH_1 || aux_gen == RFMP_GEN_PATH_2 || aux_gen == RFMP_GEN_PATH_4)
        //{
    cur_state.gen_state[sec_gen]     =RFMP_GEN_AUX_TT;
    cur_state.port_state[port-1] =(RFMP_PORT_STATE)(cur_state.port_state[port-1] | PORT_AUX);
        //}    
    //else
        //{
       // cur_state.gen_state[aux_gen]     =GEN_AUX_LO_TT;
        //cur_state.port_state[port-1] =(RFMP_PORT_STATE)(cur_state.port_state[port-1]|  PORT_AUX_LO);
        //} (dlr)

    cur_state.gen_state[rf_gen]            = GEN_RFMP_TT; 
    cur_state.gen_port_assignment[sec_gen] = port;
    cur_state.gen_port_assignment[rf_gen]  = port;
    cur_state.port_gen_assignment[port-1] |= GEN_BIT(sec_gen);
    cur_state.port_gen_assignment[port-1] |= GEN_BIT(rf_gen);
    return STS_OK;
    }

///////////////////////////////////////////////////////////////////
// 
// Connect SCALAR function -- Private
//
///////////////////////////////////////////////////////////////////

LWORD CONNECT_OBJECT::conn_scalar(WORD port)
    {
    LWORD sts = STS_OK;
    RFMP_PORT_STATE cps= cur_state.port_state[port-1];

    if(PORT_NOT_POPULATED(cps))
        sts_fail ( &sts, __FILE__, __LINE__,  RFMP_INVALID_PORT_DATA) ;
    else if(PORT_IS_SRC(cps) || PORT_IS_VECTOR(cps))
        sts_fail ( &sts, __FILE__, __LINE__,  RFMP_PORT_BUSY) ;
    else if(PORT_IS_SCALAR(cps))
        return STS_OK;
    else if(cur_state.lo_use != USE_AS_MEASURE)
        sts_fail ( &sts, __FILE__, __LINE__,  RFMP_LO_IS_SOURCE) ;
    else if(cur_state.gen_state[local_osc_path(port)] == RFMP_GEN_NOT_AVAIL)
         sts_fail ( &sts, __FILE__, __LINE__,  RFMP_RF_GENERATOR_NOT_AVAIL) ;
    else if(cur_state.gen_state[local_osc_path(port)] != RFMP_GEN_DISCON)
         sts_fail ( &sts, __FILE__, __LINE__,  RFMP_LO_IN_USE) ;

    if ( STS_OK != sts ) return sts;
    
    if( (sts=m_th_manager->conn_port_scalar(port)) != STS_OK)
         return sts;
    cur_state.port_state[port-1] =(RFMP_PORT_STATE)(cur_state.port_state[port-1]| PORT_SCAL);
    cur_state.gen_state[local_osc_path(port)] = RFMP_GEN_LO;
    cur_state.gen_port_assignment[local_osc_path(port)] =port;
    cur_state.port_gen_assignment[port-1] |= GEN_BIT(local_osc_path(port));
    return STS_OK;
    }

///////////////////////////////////////////////////////////////////
// 
// Connect INCIDENT function -- Private
//
///////////////////////////////////////////////////////////////////

LWORD CONNECT_OBJECT::conn_incident(WORD port)
    {
    LWORD sts          = STS_OK;
    RFMP_PORT_STATE cps =cur_state.port_state[port-1];
        
    if(PORT_NOT_POPULATED(cps))
        return RFMP_INVALID_PORT_DATA;
    if(PORT_IS_SCALAR(cps))
        return RFMP_PORT_BUSY;
    if(cur_state.lo_use != USE_AS_MEASURE)
        return RFMP_LO_IS_SOURCE;
    if(cur_state.gen_state[local_osc_path(port)] == RFMP_GEN_NOT_AVAIL)
        return RFMP_RF_GENERATOR_NOT_AVAIL;
    if(cur_state.gen_state[local_osc_path(port)] != RFMP_GEN_DISCON)
        return RFMP_LO_IN_USE;
#ifdef DONT_TRY_TO_OPTIMIZE
    if(cps & PORT_REFLECTED)
        return (switch_ref_to_inc(port));
#endif
    if(cps & PORT_INCIDENT)
        return STS_OK;
    
    if( (sts=m_th_manager->conn_port_incident(port)) != STS_OK)
        return sts;

    cur_state.port_state[port-1] =(RFMP_PORT_STATE)(cur_state.port_state[port-1]| PORT_INCIDENT);
    cur_state.gen_state[local_osc_path(port)] = RFMP_GEN_LO;
    cur_state.gen_port_assignment[local_osc_path(port)] =port;
    cur_state.port_gen_assignment[port-1] |= GEN_BIT(local_osc_path(port));
    return STS_OK;
    }

///////////////////////////////////////////////////////////////////
// 
// Connect REFLECTED function -- Private
//
///////////////////////////////////////////////////////////////////

LWORD CONNECT_OBJECT::conn_reflected(WORD port)
    {
    LWORD sts          = STS_OK;
    RFMP_PORT_STATE cps =cur_state.port_state[port-1];
        
    if(PORT_NOT_POPULATED(cps))
        return RFMP_INVALID_PORT_DATA;
    if(PORT_IS_SCALAR(cps))
        return RFMP_PORT_BUSY;
    if(cur_state.lo_use != USE_AS_MEASURE)
        return RFMP_LO_IS_SOURCE;
    if(cur_state.gen_state[local_osc_path(port)] == RFMP_GEN_NOT_AVAIL)
        return RFMP_RF_GENERATOR_NOT_AVAIL;
    if(cur_state.gen_state[local_osc_path(port)] != RFMP_GEN_DISCON)
        return RFMP_LO_IN_USE;
#ifdef DONT_TRY_TO_OPTIMIZE
    if(cps & PORT_INCIDENT)
        return (switch_inc_to_ref(port));
#endif
    if(cps & PORT_REFLECTED)
        return STS_OK;

    if( (sts=m_th_manager->conn_port_reflected(port)) != STS_OK)
         return sts;

    cur_state.port_state[port-1] =(RFMP_PORT_STATE)(cur_state.port_state[port-1]| PORT_REFLECTED);
    cur_state.gen_state[local_osc_path(port)]           = RFMP_GEN_LO;
    cur_state.gen_port_assignment[local_osc_path(port)] =port;
    cur_state.port_gen_assignment[port-1] |= GEN_BIT(local_osc_path(port));
    return STS_OK;
    }

///////////////////////////////////////////////////////////////////
// 
//  Functions to switch between vector modes without changing the connections
// 
///////////////////////////////////////////////////////////////////
LWORD CONNECT_OBJECT::switch_inc_to_ref(WORD port)
    {
    cur_state.port_state[port-1] =(RFMP_PORT_STATE)(cur_state.port_state[port-1] & ~PORT_INCIDENT);
    cur_state.port_state[port-1] =(RFMP_PORT_STATE)(cur_state.port_state[port-1] |  PORT_REFLECTED);
    return ( m_th_manager->vector_path_to_reflected (port) );
    }

LWORD CONNECT_OBJECT::switch_ref_to_inc(WORD port)
    {
    cur_state.port_state[port-1] =(RFMP_PORT_STATE)(cur_state.port_state[port-1] & ~PORT_REFLECTED);
    cur_state.port_state[port-1] =(RFMP_PORT_STATE)(cur_state.port_state[port-1] |  PORT_INCIDENT);
    return ( m_th_manager->vector_path_to_incident (port) );
    }



///////////////////////////////////////////////////////////////////
// 
// Disconnect  source function -- Private
//
///////////////////////////////////////////////////////////////////

LWORD CONNECT_OBJECT::discon_src(WORD port)
    {
    LWORD sts          = STS_OK;
    RFMP_PORT_STATE cps =cur_state.port_state[port-1];
    RFMP_GEN_PATH_TYPE rf_gen, sec_gen;
        
    if(PORT_NOT_POPULATED(cps))
        return RFMP_INVALID_PORT_DATA;
    if(PORT_IS_NOT_SRC(cps))
        return STS_OK;
 
    if      (port == 1 || port == 3 || port == 5 || port == 7)    rf_gen = RFMP_GEN_PATH_1;
    else if (port == 2 || port == 4 || port == 6 || port == 8)    rf_gen = RFMP_GEN_PATH_2;
    else if (port == 9 || port == 11|| port ==13 || port == 15)   rf_gen = RFMP_GEN_PATH_3;
    else   rf_gen = RFMP_GEN_PATH_4; /*ports 10,12,14,16*/
   
    //if(cps & PORT_AUX_LO)(dlr)
       // aux_gen =local_osc_path(port);
    // else
    sec_gen = get_rf_gen_sec_type ( port );
 
    if(PORT_IS_TT(cps))
        {
        if( (sts=m_th_manager->discon_port_tt(port, rf_gen, sec_gen)) != STS_OK)
            return sts;
        cur_state.port_state[port-1]  =(RFMP_PORT_STATE)(cps & ~SOURCE_MASK);
        cur_state.port_gen_assignment[port-1] &= GEN_MASK(rf_gen);
        cur_state.port_gen_assignment[port-1] &= GEN_MASK(sec_gen);
        cur_state.gen_state[rf_gen]               = RFMP_GEN_DISCON;
        cur_state.gen_state[sec_gen]               = RFMP_GEN_DISCON;
        cur_state.gen_port_assignment[rf_gen]     =RFMP_MAX_PORTS+1;
        cur_state.gen_port_assignment[sec_gen]     =RFMP_MAX_PORTS+1;
        return STS_OK;
        }
    if(cps & PORT_RF)
        {
        if( (sts=m_th_manager->discon_port_rf(port, rf_gen)) != STS_OK)
            return sts;
        cur_state.port_state[port-1]=(RFMP_PORT_STATE)(cur_state.port_state[port-1]& ~SOURCE_MASK);
        cur_state.port_gen_assignment[port-1] &= GEN_MASK(rf_gen);
        cur_state.gen_state[rf_gen]               = RFMP_GEN_DISCON;
        cur_state.gen_port_assignment[rf_gen]     =RFMP_MAX_PORTS+1;
        return STS_OK;
        }
    //Must Be AUX or AUX_LO
    if( (sts=m_th_manager->discon_port_aux(port, sec_gen)) != STS_OK)
        return sts;
    cur_state.port_state[port-1]=(RFMP_PORT_STATE)(cur_state.port_state[port-1]& ~SOURCE_MASK);
                        
    cur_state.port_gen_assignment[port-1] &= GEN_MASK(sec_gen);
    cur_state.gen_state[sec_gen]               = RFMP_GEN_DISCON;
    cur_state.gen_port_assignment[sec_gen]     =RFMP_MAX_PORTS+1;
    return STS_OK;
    }


///////////////////////////////////////////////////////////////////
// 
// Disconnect  measure function -- Private
//
///////////////////////////////////////////////////////////////////

LWORD CONNECT_OBJECT::discon_meas(WORD port)
    {
    LWORD sts          = STS_OK;
    RFMP_PORT_STATE cps =cur_state.port_state[port-1];
        
    if(PORT_NOT_POPULATED(cps))
        return RFMP_INVALID_PORT_DATA;
    if(PORT_IS_NOT_MEAS(cps))
        return STS_OK;
    
    if(PORT_IS_SCALAR(cps))
        sts=m_th_manager->discon_port_scalar(port);
    else if(cps & PORT_INCIDENT)
             sts=m_th_manager->discon_port_incident(port);
    else
        sts=m_th_manager->discon_port_reflected(port);

    if(sts != STS_OK)
          return(sts);

    cur_state.port_state[port-1] =RFMP_PORT_STATE(cur_state.port_state[port-1]& ~MEASURE_MASK);
    cur_state.port_gen_assignment[port-1] &= GEN_MASK(local_osc_path(port));
    cur_state.gen_state[local_osc_path(port)]               = RFMP_GEN_DISCON;
    cur_state.gen_port_assignment[local_osc_path(port)]     =RFMP_MAX_PORTS+1;
    return STS_OK;
    }
///////////////////////////////////////////////////////////////////
// 
// Init function -- Public
//
///////////////////////////////////////////////////////////////////

VOID CONNECT_OBJECT::init ( TEXT *name, LWORD ss, TH_MANAGER * th, LEVELS_FREQ_OBJECT * levels_freq_object ) 
    {
    m_obj_name           = name;
    m_num_st_states      = ss;
    m_th_manager         = th;
    m_levels_freq_object = levels_freq_object;

    DBX_BEGIN("CONN_OBJECT.init");

    // Set the default states for hd a, b, and current
    default_state ( &cur_a_state );
    default_state ( &cur_b_state );
    default_state ( &cur_state );

    hd_a_states =(RFMP_CONN_STATE *) new RFMP_CONN_STATE[ss];
    hd_b_states =(RFMP_CONN_STATE *) new RFMP_CONN_STATE[ss];

    DBX_END();        
    }

VOID CONNECT_OBJECT::default_state ( RFMP_CONN_STATE *st )
    {
    WORD i;
    assert ( NULL != st );

    // Set the ports to the default state
    for(i=0; i<RFMP_MAX_PORTS; i++)
        {
        st->port_state[i] = (RFMP_PORT_STATE)(PORT_DISCON | PORT_OUT_ENABLE);
        st->port_gen_assignment[i] = 0;
        }

    // Set the generator states to the default state
    for (i=0; i < NUM_RFMP_GEN_PATHS; i++)
        {
        if(!m_levels_freq_object->is_gen_avail(RFMP_GEN_PATH_TO_GEN_TYPE(i)))
            {
            st->gen_state[i] = RFMP_GEN_NOT_AVAIL;
            }
        else st->gen_state[i] = RFMP_GEN_DISCON;

        st->gen_port_assignment[i]   =RFMP_MAX_PORTS+1; 
        }

    // Default the lo to measure status
    st->lo_use = USE_AS_MEASURE;
    }
