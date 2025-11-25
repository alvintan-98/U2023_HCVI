//////////////////////////////////////////////////////////////////////
//             Copyright 1998, LTX Corporation, Westwood, MA
//
// Author: Bob Nardi
// rf_module.hxx  --  
// 
//////////////////////////////////////////////////////////////////////

#ifdef CLASS_DOC

NAME
   RFMP_MODULE 
   
BASE CLASS
    RFMP_BASE_OBJECT

DESCRIPTION
    This class serves as the manager for the four port RF module.
    It maintains all of the hardware registers used to write/read from the
    four port RF Module.

METHODS

REVISION HISTORY

    00-08-07    dlr     Created from rfp_module.hxx
    00-08-15    dlr     Added 5th RF gen

#endif // CLASS_DOC

#ifndef RF_MODULE_HXX
#define RF_MODULE_HXX

#include "include/ltx_std.h"
#include "include/tm_reg_classes.hxx"
#include "include/rfmp.h"
#include "include/rfmp_hw_regs.h"
#include "rfmp_base_object.hxx"
#include "include/rfmp_sts.blt.h"
#include "rfmp_util.hxx"
#include "rfmp_debug_calls.hxx"
#include "include/rfmp_enum_strings.h"  
    
    
class RF_MODULE_STATE
    {
public:
    LWORD          rf_gain[4];
    LWORD          aux_gain[4];
    RFMP_PORT_STATE src_state[4];
    BOOL           src_enable[4];

    // Register states
    LWORD m_ports[4][2];
    LWORD m_src[4];
    LWORD m_meas[2];

    RF_MODULE_STATE ( VOID )
        {
        int i;

        for ( i = 0; i < 4; i++ )
            {
            rf_gain[i]     =  SRC1_RF_RESET;
            aux_gain[i]    =  SRC2_AUX_RESET;
            src_state[i]   =  PORT_DISCON;
            src_enable[i]  =  TRUE;
            }

        m_ports[0][PORT_REG1] = (PORT1_RESET);
        m_ports[0][PORT_REG2] = (PORT2_RESET);
        m_ports[1][PORT_REG1] = (PORT1_RESET);
        m_ports[1][PORT_REG2] = (PORT2_RESET);
        m_ports[2][PORT_REG1] = (PORT1_RESET);
        m_ports[2][PORT_REG2] = (PORT2_RESET);
        m_ports[3][PORT_REG1] = (PORT1_RESET);
        m_ports[3][PORT_REG2] = (PORT2_RESET);
        m_src[SRC_REG1]       = (SRC1_RF_RESET);
        m_src[SRC_REG2]       = (SRC2_AUX_RESET);
        m_src[SRC_REG3]       = (SRC3_RF_RESET);
        m_src[SRC_REG4]       = (SRC4_AUX_RESET);
        m_meas[MEAS_REG1]     = (meas1_reg(NO, MEAS1_META_RESET));
        m_meas[MEAS_REG2]     = (0);
        }
        
    VOID copy ( RF_MODULE_STATE &st )
        {
        int i;

        for ( i = 0; i < 4; i++ )
            {
            rf_gain[i]    = st.rf_gain[i];
            aux_gain[i]   = st.aux_gain[i] ;
            src_state[i]  = st.src_state[i] ;
            src_enable[i] = st.src_enable[i] ;

            m_ports[i][0]   = st.m_ports[i][0] ;
            m_ports[i][1]   = st.m_ports[i][1] ;
            m_src[i]        = st.m_src[i] ;
            }
        m_meas[0] = st.m_meas[0];
        m_meas[1] = st.m_meas[1];
        }
    };

class RF_MODULE : public RFMP_BASE_OBJECT
    {
private:
    TEXT        *m_obj_name;     /* Object name*/
    LWORD       m_num_st_states; /* Number of stored states*/
    BOOL        populated;
    BOOL        m_is_6ghz_card[MAX_HEAD_NUM];

    RF_MODULE_STATE cur;
    RF_MODULE_STATE save[MAX_HEAD_NUM];    // Muxed heads
    RF_MODULE_STATE *m_ss[MAX_HEAD_NUM];   // stored states

    LTX_LWORD_REGISTER ports[4][2];
    LTX_LWORD_REGISTER src[4];

    LTX_LWORD_REGISTER meas[2];

    LTX_LWORD_REGISTER reset_reg;
    LTX_LWORD_REGISTER load_output_regs;
    LTX_LWORD_REGISTER temp_sel_reg;


public:
    CONSTRUCTOR RF_MODULE ( VOID )
        : RFMP_BASE_OBJECT  ()
        {
        WORD hd_idx;
        populated =TRUE;
        for (hd_idx = 0; hd_idx < MAX_HEAD_NUM; hd_idx++) m_is_6ghz_card[hd_idx] = NO;
        }

    ~RF_MODULE ( VOID ) {}

    VOID init ( TEXT *name, LWORD ss ) 
        {
        WORD hd_idx;
        m_obj_name      = name;
        m_num_st_states = ss;

        for (hd_idx = 0; hd_idx < MAX_HEAD_NUM; hd_idx++)
            {
            m_ss[hd_idx] = (RF_MODULE_STATE *) new RF_MODULE_STATE[ss];
            }

        ports[0][PORT_REG1].init_class(WR_ACTIVE_STATIC,"ch0_r1", 0,(LWORD *)0xc2000330,0,dbg_rd_reg,dbg_wr_reg); 
        ports[0][PORT_REG2].init_class(WR_ACTIVE_STATIC,"ch0_r2", 0,(LWORD *)0xc2000334,0,dbg_rd_reg,dbg_wr_reg); 
        ports[1][PORT_REG1].init_class(WR_ACTIVE_STATIC,"ch1_r1", 0,(LWORD *)0xc2000338,0,dbg_rd_reg,dbg_wr_reg); 
        ports[1][PORT_REG2].init_class(WR_ACTIVE_STATIC,"ch1_r2", 0,(LWORD *)0xc200033c,0,dbg_rd_reg,dbg_wr_reg); 
        ports[2][PORT_REG1].init_class(WR_ACTIVE_STATIC,"ch2_r1", 0,(LWORD *)0xc2000340,0,dbg_rd_reg,dbg_wr_reg); 
        ports[2][PORT_REG2].init_class(WR_ACTIVE_STATIC,"ch2_r2", 0,(LWORD *)0xc2000344,0,dbg_rd_reg,dbg_wr_reg); 
        ports[3][PORT_REG1].init_class(WR_ACTIVE_STATIC,"ch3_r1", 0,(LWORD *)0xc2000348,0,dbg_rd_reg,dbg_wr_reg); 
        ports[3][PORT_REG2].init_class(WR_ACTIVE_STATIC,"ch3_r2", 0,(LWORD *)0xc200034c,0,dbg_rd_reg,dbg_wr_reg);

        src[SRC_REG1].init_class(WR_ACTIVE_STATIC,"src_r1", 0,(LWORD *)0xc2000350,0,dbg_rd_reg,dbg_wr_reg);
        src[SRC_REG2].init_class(WR_ACTIVE_STATIC,"src_r2", 0,(LWORD *)0xc2000354,0,dbg_rd_reg,dbg_wr_reg);
        src[SRC_REG3].init_class(WR_ACTIVE_STATIC,"src_r3", 0,(LWORD *)0xc2000358,0,dbg_rd_reg,dbg_wr_reg);
        src[SRC_REG4].init_class(WR_ACTIVE_STATIC,"src_r4", 0,(LWORD *)0xc200035c,0,dbg_rd_reg,dbg_wr_reg);


        meas[MEAS_REG1].init_class(WR_ACTIVE_STATIC,"meas_r1", 0,(LWORD*)0xc2000360,0,dbg_rd_reg,dbg_wr_reg);
        meas[MEAS_REG2].init_class(WR_ACTIVE_STATIC,"meas_r2", 0,(LWORD*)0xc2000364,0,dbg_rd_reg,dbg_wr_reg);
                                                                

        reset_reg.init_class(WR_ACTIVE_STATIC,"reset_port", 0,(LWORD *)0xc20003c0, 0,dbg_rd_reg,dbg_wr_reg);
        load_output_regs.init_class(WR_ACTIVE_STATIC,"load_output_regs", 0,(LWORD*)0xc20003c4,0,dbg_rd_reg,dbg_wr_reg);
        temp_sel_reg.init_class(WR_ACTIVE_STATIC,"temp_sel_reg", 0,(LWORD*)0xc2000368,0,dbg_rd_reg,dbg_wr_reg);
        
        }

    VOID write_state_to_regs ( RF_MODULE_STATE &st )
        {
        ports[0][PORT_REG1].write( st.m_ports[0][PORT_REG1] );
        ports[0][PORT_REG2].write( st.m_ports[0][PORT_REG2] );
        ports[1][PORT_REG1].write( st.m_ports[1][PORT_REG1] );
        ports[1][PORT_REG2].write( st.m_ports[1][PORT_REG2] );
        ports[2][PORT_REG1].write( st.m_ports[2][PORT_REG1] );
        ports[2][PORT_REG2].write( st.m_ports[2][PORT_REG2] );
        ports[3][PORT_REG1].write( st.m_ports[3][PORT_REG1] );
        ports[3][PORT_REG2].write( st.m_ports[3][PORT_REG2] );
        src[SRC_REG1]      .write( st.m_src[SRC_REG1]       );
        src[SRC_REG2]      .write( st.m_src[SRC_REG2]       );
        src[SRC_REG3]      .write( st.m_src[SRC_REG3]       );
        src[SRC_REG4]      .write( st.m_src[SRC_REG4]       );
        meas[MEAS_REG1]    .write( st.m_meas[MEAS_REG1]     );
        meas[MEAS_REG2]    .write( st.m_meas[MEAS_REG2]     );
        }

    VOID save_regs_to_state ( RF_MODULE_STATE &st )
        {
        st.m_ports[0][PORT_REG1] = ports[0][PORT_REG1].get_shadow();
        st.m_ports[0][PORT_REG2] = ports[0][PORT_REG2].get_shadow();
        st.m_ports[1][PORT_REG1] = ports[1][PORT_REG1].get_shadow();
        st.m_ports[1][PORT_REG2] = ports[1][PORT_REG2].get_shadow();
        st.m_ports[2][PORT_REG1] = ports[2][PORT_REG1].get_shadow();
        st.m_ports[2][PORT_REG2] = ports[2][PORT_REG2].get_shadow();
        st.m_ports[3][PORT_REG1] = ports[3][PORT_REG1].get_shadow();
        st.m_ports[3][PORT_REG2] = ports[3][PORT_REG2].get_shadow();
        st.m_src[SRC_REG1]       = src[SRC_REG1]      .get_shadow();
        st.m_src[SRC_REG2]       = src[SRC_REG2]      .get_shadow();
        st.m_src[SRC_REG3]       = src[SRC_REG3]      .get_shadow();
        st.m_src[SRC_REG4]       = src[SRC_REG4]      .get_shadow();
        st.m_meas[MEAS_REG1]     = meas[MEAS_REG1]    .get_shadow();
        st.m_meas[MEAS_REG2]     = meas[MEAS_REG2]    .get_shadow();
        }
        
    LWORD store_state   ( LWORD ss )
        {
        // Theoretically, the cur_state stuff is already setup.  Get the registers
        save_regs_to_state ( cur );
        
        // Now copy into the state table
        m_ss[ ( get_current_head() - 1 ) ][ss].copy ( cur );
        
        return STS_OK;
        }
        
    LWORD restore_state ( LWORD ss )
        {
        // Copy into the current state
        cur.copy ( m_ss[ ( get_current_head() - 1 ) ][ss] );

        // Now set the registers
        write_state_to_regs ( cur );
            
        // Now really set them for the module
        load_output_regs.write(RFMP_PORT_LOAD_OUTPUT);

        return STS_OK;
        }


/*-h-  LWORD restore_hd_state ( WORD head ) 
 * 
 *  This routine restores the state of the hardware from the
 *  last time it was saved on this head.
 */
    LWORD restore_hd_state ( WORD head )
        {
        // Copy into the current state
        cur.copy ( save [ head - 1 ] );

        // Now set the registers
        write_state_to_regs ( cur );
            
        // Now really set them for the module
        load_output_regs.write(RFMP_PORT_LOAD_OUTPUT);

        return STS_OK;
        }
        
/*-h-  LWORD store_hd_state ( WORD head ) 
 * 
 *  This routine saves the state of the hardware on this head.
 */
    LWORD store_hd_state ( WORD head )
        {
        // Theoretically, the cur_state stuff is already setup.  Get the registers
        save_regs_to_state ( cur );
        
        // Now copy into head table
        save[ head - 1 ].copy ( cur );
        
        return STS_OK;
        }
        
    // We simply set the member variable and let subsequent
    // calls set the hardware correctly
    VOID init_hw_for_inventory( WORD hd, BOOL is_6ghz_module )
        {
        //printf ( "6GHZ card HEAD %d set to %s\n", hd, ( is_6ghz_module ? "TRUE" : "FALSE" ) );
        m_is_6ghz_card[hd-1] = is_6ghz_module;
        }
        
        
    LWORD reinit    ( WORD head )  {WORD h;h=head; return STS_OK; }
    VOID init_hw       ( VOID )
        {
        WORD i;
        WORD hd_idx = get_current_head() - 1;

        //This resets all the registers, but we need to write to all
        // registers to clear shadow registers which are used to get
        // the previous contents of registers since the Module registers
        // cannot be read
        reset_reg.write(RFMP_PORT_RESET_BIT);
                                           
        ports[0][PORT_REG1].write(PORT1_RESET);
        ports[0][PORT_REG2].write(PORT2_RESET);
        ports[1][PORT_REG1].write(PORT1_RESET);
        ports[1][PORT_REG2].write(PORT2_RESET);
        ports[2][PORT_REG1].write(PORT1_RESET);
        ports[2][PORT_REG2].write(PORT2_RESET);
        ports[3][PORT_REG1].write(PORT1_RESET);
        ports[3][PORT_REG2].write(PORT2_RESET);
        src[SRC_REG1].write(SRC1_RF_RESET);
        src[SRC_REG2].write(SRC2_AUX_RESET);
        src[SRC_REG3].write(SRC3_RF_RESET);
        src[SRC_REG4].write(SRC4_AUX_RESET);
        meas[MEAS_REG1].write(meas1_reg(m_is_6ghz_card[hd_idx], MEAS1_META_RESET));
        meas[MEAS_REG2].write(0);
        temp_sel_reg.write(0);
        
        for(i=0;i<4; i++)
            {
            cur.rf_gain[i] = SRC1_RF_RESET;
            cur.aux_gain[i] =SRC2_AUX_RESET;
            cur.src_state[i] = PORT_DISCON;
            cur.src_enable[i]=TRUE;
            }
        }
    LWORD set_current_head ( WORD hd )    {WORD h; h=hd;  return STS_OK; }
    BOOL  is_port_avail(WORD port)
        {
        if(port > RFMP_MAX_PORTS)
            return NO;
        if(port/*port RJN exists on this head*/)
            return YES;
        else
            return NO;
        }
    VOID set_src_control(WORD chan, BOOL enb)
        {
        cur.src_enable[chan] = enb;
        }

        ////////////////////////////////////////////
//////////////////// SOURCE CONTROL FUNCTIONS ///////////////
        ////////////////////////////////////////////        

    LWORD conn_chan_to_rf(WORD chan, RFMP_GEN_PATH_TYPE gen)
        {
        RFMP_GEN_PATH_TYPE g;
        g=gen;

        if(chan>3)
            return(RFMP_SW_FAULT);
        switch(chan)
          {
          case 0:
            src[2].write(SRC3_RF_CH0);
            break;
          case 1:
            src[2].write(SRC3_RF_CH1);
            break;
          case 2:
            src[2].write(SRC3_RF_CH2);
            break;
          case 3:
            src[2].write(SRC3_RF_CH3);
            break;
          default:
            return RFMP_SW_FAULT;
            break;
          }
        src[0].write(SRC1_RF_GATE_OFF);
        cur.rf_gain[chan]=SRC1_RF_GATE_OFF;
        cur.src_state[chan] = PORT_RF;

        ports[chan][PORT_REG1].write(PORT1_RESET);
        ports[chan][PORT_REG2].write(PORT2_SOURCE);

        
        load_output_regs.write(RFMP_PORT_LOAD_OUTPUT);
        return STS_OK;
        }
    LWORD conn_chan_to_aux(WORD chan, RFMP_GEN_PATH_TYPE gen)
        {
        RFMP_GEN_PATH_TYPE g;
        g=gen;

        if(chan >3)
            return(RFMP_SW_FAULT);
        switch(chan)
            {
              case 0:
                src[3].write(SRC4_AUX_CH0);
                break;
              case 1:
                src[3].write(SRC4_AUX_CH1);
                break;
              case 2:
                src[3].write(SRC4_AUX_CH2);
                break;
              case 3:
                src[3].write(SRC4_AUX_CH3);
                break;
              default:
                return RFMP_SW_FAULT;
                break;
            }
        src[1].write(SRC2_AUX_GATE_OFF);
        cur.aux_gain[chan]=SRC2_AUX_GATE_OFF;
        cur.src_state[chan] = PORT_AUX;//We don't care if it's AUX or AUX_LO


        ports[chan][PORT_REG1].write(PORT1_RESET);
        ports[chan][PORT_REG2].write(PORT2_SOURCE);

        
        load_output_regs.write(RFMP_PORT_LOAD_OUTPUT);
         return STS_OK;
        }
    LWORD conn_chan_to_tt(WORD chan, RFMP_GEN_PATH_TYPE rf_gen, RFMP_GEN_PATH_TYPE sec_gen)
        {
        RFMP_GEN_PATH_TYPE r, a;
        r=rf_gen;
        a=sec_gen;

        switch(chan)
            {
              case 0:
                src[2].write(SRC3_RF_CH0 );
                break;
              case 1:
                src[2].write(SRC3_RF_CH1 );
                break;
              case 2:
                src[2].write(SRC3_RF_CH2 );
                break;
              case 3:
                src[2].write(SRC3_RF_CH3 );
                break;
              default:
                return RFMP_SW_FAULT;
                break;
            }
        src[SRC_REG1].write(SRC1_RF_GATE_OFF | SRC1_RF_COMBINER);
        cur.rf_gain[chan]=SRC1_RF_GATE_OFF | SRC1_RF_COMBINER;
        cur.src_state[chan] = PORT_TT;//We don't care if it's TT ot TT_LO
        
        src[SRC_REG2].write(SRC2_AUX_GATE_OFF | SRC2_AUX_COMBINER);
        cur.aux_gain[chan] = SRC2_AUX_GATE_OFF | SRC2_AUX_COMBINER;
        
        src[SRC_REG4].write(SRC4_AUX_RESET);


        ports[chan][PORT_REG1].write(PORT1_RESET);
        ports[chan][PORT_REG2].write(PORT2_SOURCE);

        
        load_output_regs.write(RFMP_PORT_LOAD_OUTPUT);
         return STS_OK;
        }

    LWORD gate_chan_on(WORD chan)
        {
        if(cur.src_enable[chan] == FALSE)//Chan has been gated off by Cadence Syntax
            return STS_OK;
        if(cur.src_state[chan] & PORT_RF)
            src[SRC_REG1].write(cur.rf_gain[chan]);
        if(cur.src_state[chan] & PORT_AUX)
            src[SRC_REG2].write(cur.aux_gain[chan]);
        load_output_regs.write(RFMP_PORT_LOAD_OUTPUT);
     
        return STS_OK;
        }
    LWORD gate_chan_off(WORD chan)
        {
        if(cur.src_state[chan] & PORT_RF)
            src[SRC_REG1].write(SRC1_RF_GATE_OFF);
        if(cur.src_state[chan] & PORT_AUX)
            src[SRC_REG2].write(SRC2_AUX_GATE_OFF);

        load_output_regs.write(RFMP_PORT_LOAD_OUTPUT);

        return STS_OK;
        }
        
    LWORD discon_chan_rf(WORD chan,RFMP_GEN_PATH_TYPE gen)
        {
        RFMP_GEN_PATH_TYPE g;
        g =gen;
        
        src[SRC_REG1].write(SRC1_RF_RESET);
        cur.rf_gain[chan]=SRC1_RF_GATE_OFF;
        cur.src_state[chan]=PORT_DISCON;

        src[SRC_REG3].write(SRC3_RF_RESET);

        ports[chan][PORT_REG1].write(PORT1_RESET);
        ports[chan][PORT_REG2].write(PORT2_RESET);

        
        load_output_regs.write(RFMP_PORT_LOAD_OUTPUT);
         return STS_OK;
        }

    LWORD discon_chan_aux(WORD chan,RFMP_GEN_PATH_TYPE gen)
        {
        RFMP_GEN_PATH_TYPE g;
        g =gen;
        

        src[SRC_REG2].write(SRC2_AUX_RESET);
        cur.aux_gain[chan]=SRC2_AUX_GATE_OFF;
        cur.src_state[chan]=PORT_DISCON;

        src[SRC_REG4].write(SRC4_AUX_RESET);


        ports[chan][PORT_REG1].write(PORT1_RESET);
        ports[chan][PORT_REG2].write(PORT2_RESET);

        
        load_output_regs.write(RFMP_PORT_LOAD_OUTPUT);
        return STS_OK;
        }
    LWORD discon_chan_tt(WORD chan,RFMP_GEN_PATH_TYPE rf_gen, RFMP_GEN_PATH_TYPE sec_gen)
        {
        RFMP_GEN_PATH_TYPE g, a;
        g = rf_gen;
        a = sec_gen;
        
        src[SRC_REG1].write(SRC1_RF_RESET);
        cur.rf_gain[chan]=SRC1_RF_GATE_OFF;
        cur.src_state[chan]=PORT_DISCON;

        src[SRC_REG2].write(SRC2_AUX_RESET);
        cur.aux_gain[chan]=SRC2_AUX_GATE_OFF;

        src[SRC_REG3].write(SRC3_RF_RESET);
        src[SRC_REG4].write(SRC4_AUX_RESET);


        ports[chan][PORT_REG1].write(PORT1_RESET);
        ports[chan][PORT_REG2].write(PORT2_RESET);

        
        load_output_regs.write(RFMP_PORT_LOAD_OUTPUT);
        return STS_OK;
        }

    ////////////////////////////////////////////////////////
    //
    //  set_src_gain NOTES:      
    //       
    //       We don't actually set the gain path.
    //       We "assume" that the port has been gated off first.
    //       Then the gain path selected and we save it in either
    //            cur_rf_path or cur_aux_path.
    //       And then gate on should be called when the generator is ready,
    //         to actually set the source path.
    //
    //
    LWORD set_src_gain(WORD chan, RFMP_SRC_GAIN_COMPONENT pre,
                                  RFMP_SRC_GAIN_COMPONENT post)
       {
        LWORD pre_temp  = 0;
        LWORD comb_temp = 0;
        LWORD post_temp = 0;
        LWORD sts =STS_OK;
        
        // Use the "pre" component to determine if it is an rf or aux path
        // and use to set the combiner.
        if( (pre == PRE_RF_0_DB) || (pre ==PRE_RF_NEG_20_DB) )
            {
            cur.rf_gain[chan] &= SRC1_RF_COMB_FORK_MASK;
            if( PORT_IS_TT(cur.src_state[chan]) )   comb_temp = SRC1_RF_COMBINER;
            else                                    comb_temp = SRC1_RF_GATE_OFF;
            cur.rf_gain[chan] |= comb_temp;

            cur.rf_gain[chan] &= SRC1_RF_PRE_FORK_MASK;
            if(pre == PRE_RF_0_DB)             pre_temp = SRC1_RF_IN_THRU;
            else                               pre_temp = SRC1_RF_IN_20DB;
            cur.rf_gain[chan] |= pre_temp;
            }
        else if( (pre == PRE_AUX_0_DB) || (pre == PRE_AUX_NEG_20_DB) )
            {
            cur.aux_gain[chan] &= SRC2_AUX_COMB_FORK_MASK;
            if( PORT_IS_TT(cur.src_state[chan]) ) comb_temp = SRC2_AUX_COMBINER;
            else                                  comb_temp = SRC2_AUX_GATE_OFF;
            cur.aux_gain[chan] |= comb_temp;

            cur.aux_gain[chan] &= SRC2_AUX_PRE_FORK_MASK;
            if(pre == PRE_AUX_0_DB)          pre_temp = SRC2_AUX_IN_THRU;
            else                             pre_temp = SRC2_AUX_IN_20DB;
            cur.aux_gain[chan] |= pre_temp;
            }
        else  sts_fail ( &sts, __FILE__, __LINE__, RFMP_SW_FAULT );

        // The "post" component switches independently of the "pre"
        switch (post)
            {
            case POST_RF_POS_17_DB :
            case POST_RF_NEG_20_DB :
            case POST_RF_POS_30_DB :
                cur.rf_gain[chan] &= SRC1_RF_POST_FORK_MASK;

                if     (post == POST_RF_POS_17_DB) post_temp = SRC1_RF_GAIN;
                else if(post == POST_RF_NEG_20_DB) post_temp = SRC1_RF_ATTEN;
                else if(post == POST_RF_POS_30_DB) post_temp = SRC1_RF_PA;
                else  sts_fail ( &sts, __FILE__, __LINE__, RFMP_SW_FAULT );
                
                cur.rf_gain[chan] |= post_temp;
                break;

            case POST_AUX_POS_17_DB :
            case POST_AUX_NEG_20_DB :
                cur.aux_gain[chan] &= SRC2_AUX_POST_FORK_MASK;
                
                if      (post == POST_AUX_POS_17_DB)   post_temp = SRC2_AUX_GAIN;
                else if (post == POST_AUX_NEG_20_DB)   post_temp = SRC2_AUX_ATTEN;
                else sts_fail ( &sts, __FILE__, __LINE__, RFMP_SW_FAULT );

                cur.aux_gain[chan] |= post_temp;
                break;
            default:
                sts_fail ( &sts, __FILE__, __LINE__, RFMP_SW_FAULT );
                break;
            }

        return(sts);
        }

        //////////////////////////////////////////////
///////////////MEAS CONTROL FUNCTIONS /////////////////////////
        /////////////////////////////////////////////        
LWORD conn_chan_to_scalar(WORD chan)
    {
    WORD hd_idx = get_current_head() - 1;
    if(chan >3)           return(RFMP_SW_FAULT);

    // RJN Doing port writes first because of problem in PLD.
    //     It appears that port writes change measure registers
    ports[chan][PORT_REG1].write(PORT1_SCALAR);
    ports[chan][PORT_REG2].write(PORT2_SCALAR_THRU);

    switch(chan)
      {
      case 0:
        meas[MEAS_REG1].write(meas1_reg(m_is_6ghz_card[hd_idx], MEAS1_META_CH0) + meas1_reg(m_is_6ghz_card[hd_idx], MEAS1_META_DEFAULT));
        break;                                                                                                                         
      case 1:                                                                                                                          
        meas[MEAS_REG1].write(meas1_reg(m_is_6ghz_card[hd_idx], MEAS1_META_CH1) + meas1_reg(m_is_6ghz_card[hd_idx], MEAS1_META_DEFAULT));
        break;                                                                                                                         
      case 2:                                                                                                                          
        meas[MEAS_REG1].write(meas1_reg(m_is_6ghz_card[hd_idx], MEAS1_META_CH2) + meas1_reg(m_is_6ghz_card[hd_idx], MEAS1_META_DEFAULT));
        break;                                                                                                                         
      case 3:                                                                                                                          
        meas[MEAS_REG1].write(meas1_reg(m_is_6ghz_card[hd_idx], MEAS1_META_CH3) + meas1_reg(m_is_6ghz_card[hd_idx], MEAS1_META_DEFAULT));
        break;
      default:
        return RFMP_SW_FAULT;
        break;
      }
        
    meas[MEAS_REG2].write(meas2_reg(m_is_6ghz_card[hd_idx], MEAS2_META_MEASURE_SETUP));
                  
    load_output_regs.write(RFMP_PORT_LOAD_OUTPUT);        
    return STS_OK;
    }

LWORD conn_chan_to_inc(WORD chan)
    {
    WORD hd_idx = get_current_head() - 1;    

    if(chan >3)
        return(RFMP_SW_FAULT);

    // RJN Doing port writes first because of problem in PLD.
    //     It appears that port writes change measure registers
    ports[chan][PORT_REG1].write(PORT1_VECTOR | PORT1_INC_THRU);
    //Leave PORT_REG2 alone since it may be sourcing

    switch(chan)
        {
        case 0:
          meas[MEAS_REG1].write(meas1_reg(m_is_6ghz_card[hd_idx], MEAS1_META_CH0) + meas1_reg(m_is_6ghz_card[hd_idx], MEAS1_META_DEFAULT));
          break;                                                                                                                         
        case 1:                                                                                                                          
          meas[MEAS_REG1].write(meas1_reg(m_is_6ghz_card[hd_idx], MEAS1_META_CH1) + meas1_reg(m_is_6ghz_card[hd_idx], MEAS1_META_DEFAULT));
          break;                                                                                                                         
        case 2:                                                                                                                          
          meas[MEAS_REG1].write(meas1_reg(m_is_6ghz_card[hd_idx], MEAS1_META_CH2) + meas1_reg(m_is_6ghz_card[hd_idx], MEAS1_META_DEFAULT));
          break;                                                                                                                         
        case 3:                                                                                                                          
          meas[MEAS_REG1].write(meas1_reg(m_is_6ghz_card[hd_idx], MEAS1_META_CH3) + meas1_reg(m_is_6ghz_card[hd_idx], MEAS1_META_DEFAULT));
          break;
        default:
          return RFMP_SW_FAULT;
          break;
        }
        
    meas[MEAS_REG2].write(meas2_reg(m_is_6ghz_card[hd_idx], MEAS2_META_MEASURE_SETUP));
                  
    load_output_regs.write(RFMP_PORT_LOAD_OUTPUT);        
    return STS_OK;
    }

LWORD conn_chan_to_ref(WORD chan)
    {
    WORD hd_idx = get_current_head() - 1;
    
    if(chan >3)
        return(RFMP_SW_FAULT);

    // RJN Doing port writes first because of problem in PLD.
    //     It appears that port writes change measure registers
    ports[chan][PORT_REG1].write(PORT1_VECTOR | PORT1_REF_THRU);
    //Leave PORT_REG2 alone since it may be sourcing

    switch(chan)
        {
        case 0:
          meas[MEAS_REG1].write(meas1_reg(m_is_6ghz_card[hd_idx], MEAS1_META_CH0) + meas1_reg(m_is_6ghz_card[hd_idx], MEAS1_META_DEFAULT));
          break;                                                                                                                          
        case 1:                                                                                                                           
          meas[MEAS_REG1].write(meas1_reg(m_is_6ghz_card[hd_idx], MEAS1_META_CH1) + meas1_reg(m_is_6ghz_card[hd_idx], MEAS1_META_DEFAULT));
          break;                                                                                                                          
        case 2:                                                                                                                           
          meas[MEAS_REG1].write(meas1_reg(m_is_6ghz_card[hd_idx], MEAS1_META_CH2) + meas1_reg(m_is_6ghz_card[hd_idx], MEAS1_META_DEFAULT));
          break;                                                                                                                          
        case 3:                                                                                                                           
          meas[MEAS_REG1].write(meas1_reg(m_is_6ghz_card[hd_idx], MEAS1_META_CH3) + meas1_reg(m_is_6ghz_card[hd_idx], MEAS1_META_DEFAULT));
          break;
        default:
          return RFMP_SW_FAULT;
          break;
        }
        
    meas[MEAS_REG2].write(meas2_reg(m_is_6ghz_card[hd_idx], MEAS2_META_MEASURE_SETUP));
                  
    load_output_regs.write(RFMP_PORT_LOAD_OUTPUT);        
    return STS_OK;
    }

LWORD discon_chan_scalar(WORD chan)
    {
    WORD hd_idx = get_current_head() - 1;

    // RJN Doing port writes first because of problem in PLD.
    //     It appears that port writes change measure registers
    ports[chan][PORT_REG1].write(PORT1_RESET);
    ports[chan][PORT_REG2].write(PORT2_RESET);
    meas[MEAS_REG1].write(meas1_reg(m_is_6ghz_card[hd_idx], MEAS1_META_RESET));
    meas[MEAS_REG2].write(meas2_reg(m_is_6ghz_card[hd_idx], MEAS2_META_RESET));
    load_output_regs.write(RFMP_PORT_LOAD_OUTPUT);
    return STS_OK;
    }

LWORD discon_chan_inc(WORD chan)
    {
    WORD hd_idx = get_current_head() - 1;

    // RJN Doing port writes first because of problem in PLD.
    //     It appears that port writes change measure registers
    ports[chan][PORT_REG1].write(PORT1_RESET);
    //leave PORT_REG2 alone, it may be sourcing
    meas[MEAS_REG1].write(meas1_reg(m_is_6ghz_card[hd_idx], MEAS1_META_RESET));
    meas[MEAS_REG2].write(meas2_reg(m_is_6ghz_card[hd_idx], MEAS2_META_RESET));
    load_output_regs.write(RFMP_PORT_LOAD_OUTPUT);
    return STS_OK;
    }

LWORD discon_chan_ref(WORD chan)
    {
    WORD hd_idx = get_current_head() - 1;

    // RJN Doing port writes first because of problem in PLD.
    //     It appears that port writes change measure registers
    ports[chan][PORT_REG1].write(PORT1_RESET);
    //leave PORT_REG2 alone, it may be sourcing
    meas[MEAS_REG1].write(meas1_reg(m_is_6ghz_card[hd_idx], MEAS1_META_RESET));
    meas[MEAS_REG2].write(meas2_reg(m_is_6ghz_card[hd_idx], MEAS2_META_RESET));
    load_output_regs.write(RFMP_PORT_LOAD_OUTPUT);
    return STS_OK;
    }

    
LWORD set_meas_gain(WORD chan, BOOL hi_freq_mix_path,
                    RFMP_MEAS_GAIN_COMPONENT port_path,
                    RFMP_MEAS_GAIN_COMPONENT meas_path)
    {
    LWORD temp, temp2;
    LWORD sts =STS_OK;
    WORD hd_idx = get_current_head() - 1;
    
    switch(port_path)
        {
        case PORT_DIRECT_ATT_NEG_26DB:
          ports[chan][PORT_REG2].write(PORT2_SCALAR_ATTEN);
          break;
          
        case PORT_DIRECT_THRU_NEG_6DB:
          ports[chan][PORT_REG2].write(PORT2_SCALAR_THRU);
          break;
        case PORT_DIRECT_AMP_POS_26DB:
          ports[chan][PORT_REG2].write(PORT2_SCALAR_AMP);
          break;
        case PORT_INC_ATT_AMP_POS_8DB:
          ports[chan][PORT_REG1].write(PORT1_INC_GAIN);
          break;
        case PORT_INC_ATT_THRU_NEG_10DB:
          ports[chan][PORT_REG1].write(PORT1_INC_THRU);
          break;
        case PORT_REFL_ATT_AMP_POS_8DB:
          ports[chan][PORT_REG1].write(PORT1_REF_GAIN);
          break;
        case PORT_REFL_ATT_THRU_NEG_10DB:
          ports[chan][PORT_REG1].write(PORT1_REF_THRU);
          break;
        default:
          sts =RFMP_SW_FAULT;
          break;
        }

    temp  = meas[MEAS_REG1].get_shadow();
    temp2 = meas[MEAS_REG2].get_shadow();

    temp  &= (~meas1_reg(m_is_6ghz_card[hd_idx], MEAS1_META_PATH_MASK)); /*Preserve non-path bits*/
    temp2 &= (~meas2_reg(m_is_6ghz_card[hd_idx], MEAS2_META_PATH_MASK)); /*Preserve non-path bits*/

    // Set the high or low frequency mixer
    temp2 &= (~meas2_reg(m_is_6ghz_card[hd_idx], MEAS2_META_FREQ_MASK));
    if (YES == hi_freq_mix_path)
        {
        temp2 |= (meas2_reg(m_is_6ghz_card[hd_idx], MEAS2_META_HI_FREQ));
        }
    else
        {
        temp2 |= (meas2_reg(m_is_6ghz_card[hd_idx], MEAS2_META_LO_FREQ));
        }

    // Switch paths and amp depending upon meas_path
    if(meas_path == MEAS_ATT_NEG_23DB)
        {
        meas[MEAS_REG1].write(temp  | meas1_reg(m_is_6ghz_card[hd_idx], MEAS1_META_ATTEN));
        meas[MEAS_REG2].write(temp2 | meas2_reg(m_is_6ghz_card[hd_idx], MEAS2_META_ATTEN));
        }
    else if(meas_path == MEAS_THRU_NEG_3DB)
        {
        meas[MEAS_REG1].write(temp  | meas1_reg(m_is_6ghz_card[hd_idx], MEAS1_META_THRU));
        meas[MEAS_REG2].write(temp2 | meas2_reg(m_is_6ghz_card[hd_idx], MEAS2_META_THRU));
        }
    else if(meas_path == MEAS_AMP_POS_15DB)
        {
        meas[MEAS_REG1].write(temp  | meas1_reg(m_is_6ghz_card[hd_idx], MEAS1_META_GAIN));
        meas[MEAS_REG2].write(temp2 | meas2_reg(m_is_6ghz_card[hd_idx], MEAS2_META_GAIN));
        }
    else
        sts =RFMP_SW_FAULT;

    if(sts==STS_OK)
        load_output_regs.write(RFMP_PORT_LOAD_OUTPUT);

    return(sts);
    }

LWORD set_if_gain(WORD chan, RFMP_MEAS_GAIN_COMPONENT A2_gain,
                                         RFMP_MEAS_GAIN_COMPONENT A3_gain)
    {
    LWORD temp, sts = STS_OK;
    WORD hd_idx = get_current_head() - 1;
    
    temp = meas[MEAS_REG2].get_shadow();            
    if(A2_gain == IF_A2_0DB)
        temp &= ~meas2_reg(m_is_6ghz_card[hd_idx], MEAS2_META_A2_ON);
    else if (A2_gain == IF_A2_POS_18DB)
        temp |= meas2_reg(m_is_6ghz_card[hd_idx], MEAS2_META_A2_ON);
    else
        sts =RFMP_SW_FAULT;

    if(A3_gain == IF_A3_0DB)
        temp &= ~meas2_reg(m_is_6ghz_card[hd_idx], MEAS2_META_A3_ON);
    else if (A3_gain == IF_A3_POS_24DB)
        temp |= meas2_reg(m_is_6ghz_card[hd_idx], MEAS2_META_A3_ON);
    else
        sts =RFMP_SW_FAULT;

    if(sts==STS_OK)
        {
        DEBUG_( printf("IF gain = %lx\n",temp) );
        meas[MEAS_REG2].write(temp);
        load_output_regs.write(RFMP_PORT_LOAD_OUTPUT);
        }
    
    return(sts);
    }

LWORD set_wbif_new_gain(WORD chan, RFMP_MEAS_GAIN_COMPONENT A9_gain,
                                   RFMP_MEAS_GAIN_COMPONENT A11_gain)
    {
    LWORD temp, sts = STS_OK;
    WORD hd_idx = get_current_head() - 1;
    
    temp = meas[MEAS_REG2].get_shadow();            
    if(A9_gain == IF_A9_POS_6DB)
        temp &= ~meas2_reg(m_is_6ghz_card[hd_idx], MEAS2_META_A9_ON);
    else if (A9_gain == IF_A9_POS_18DB)
        temp |= meas2_reg(m_is_6ghz_card[hd_idx], MEAS2_META_A9_ON);
    else
        sts =RFMP_SW_FAULT;

    if(A11_gain == IF_A11_0DB)
        temp &= ~meas2_reg(m_is_6ghz_card[hd_idx], MEAS2_META_A11_ON);
    else if (A11_gain == IF_A11_POS_18DB)
        temp |= meas2_reg(m_is_6ghz_card[hd_idx], MEAS2_META_A11_ON);
    else
        sts =RFMP_SW_FAULT;

    if(sts==STS_OK)
        {
        DEBUG_( printf("IF gain = %lx\n",temp) );
        meas[MEAS_REG2].write(temp);
        load_output_regs.write(RFMP_PORT_LOAD_OUTPUT);
        }
    
    return(sts);
    }

LWORD set_wbif_gain(WORD chan, RFMP_MEAS_GAIN_COMPONENT A9_gain)
    {
    LWORD temp, sts = STS_OK;
    WORD hd_idx = get_current_head() - 1;
    
    temp = meas[MEAS_REG2].get_shadow();            
    if(A9_gain == IF_A9_POS_6DB)
        temp &= ~meas2_reg(m_is_6ghz_card[hd_idx], MEAS2_META_A9_ON);
    else if (A9_gain == IF_A9_POS_18DB)
        temp |= meas2_reg(m_is_6ghz_card[hd_idx], MEAS2_META_A9_ON);
    else
        sts =RFMP_SW_FAULT;

    if(sts==STS_OK)
        {
        meas[MEAS_REG2].write(temp);
        load_output_regs.write(RFMP_PORT_LOAD_OUTPUT);
        }
        
    return(sts);
    }

        
LWORD ltx_only_set_wbif_path( WORD type )
    {
    LWORD sts = STS_OK;
    LWORD temp;
    WORD hd_idx = get_current_head() - 1;

    temp = meas[MEAS_REG1].get_shadow();  
    temp &= ~meas1_reg(m_is_6ghz_card[hd_idx], MEAS1_META_WBIF_MASK);

    if (RFMP_LTX_WBIF_OUTPUT_PORT_PATH == type)
        {
        temp |= meas1_reg(m_is_6ghz_card[hd_idx], MEAS1_META_WBIF_SCM_PATH );
        }
    else if (RFMP_LTX_WBIF_DIGITIZER_PATH == type)
        {
        temp |= meas1_reg(m_is_6ghz_card[hd_idx], MEAS1_META_WBIF_IF_PATH );
        }
    else sts_fail ( &sts, __FILE__, __LINE__, RFMP_SW_FAULT );

    if(sts==STS_OK)
        {
        meas[MEAS_REG1].write(temp);
        load_output_regs.write(RFMP_PORT_LOAD_OUTPUT);
        }
    
    return sts;
    }
        
LWORD set_port_coupler_0db(WORD chan){WORD c;c=chan;return STS_OK;}
LWORD set_port_coupler_g18db(WORD chan){WORD c;c=chan;return STS_OK;}

VOID get_reg_status(RFMP_STATUS *s, WORD mod)
    {
    WORD hd_idx = get_current_head() - 1;
    
    s->registers.th_card_typ[mod] = (LWORD)
        ( (YES == m_is_6ghz_card[hd_idx]) ? RFMP_6GHZ_HEAD_CARD : RFMP_3GHZ_HEAD_CARD );
    
    s->registers.ports[(mod * 4) + 0][0] = ports[0][PORT_REG1].get_shadow() & 0x000000ff;
    s->registers.ports[(mod * 4) + 0][1] = ports[0][PORT_REG2].get_shadow() & 0x000000ff;
    s->registers.ports[(mod * 4) + 1][0] = ports[1][PORT_REG1].get_shadow() & 0x000000ff;
    s->registers.ports[(mod * 4) + 1][1] = ports[1][PORT_REG2].get_shadow() & 0x000000ff;
    s->registers.ports[(mod * 4) + 2][0] = ports[2][PORT_REG1].get_shadow() & 0x000000ff;
    s->registers.ports[(mod * 4) + 2][1] = ports[2][PORT_REG2].get_shadow() & 0x000000ff;
    s->registers.ports[(mod * 4) + 3][0] = ports[3][PORT_REG1].get_shadow() & 0x000000ff;
    s->registers.ports[(mod * 4) + 3][1] = ports[3][PORT_REG2].get_shadow() & 0x000000ff;

    s->registers.src[mod][0] = src[SRC_REG1].get_shadow() & 0x000000ff;
    s->registers.src[mod][1] = src[SRC_REG2].get_shadow() & 0x000000ff;
    s->registers.src[mod][2] = src[SRC_REG3].get_shadow() & 0x000000ff;
    s->registers.src[mod][3] = src[SRC_REG4].get_shadow() & 0x000000ff;

    s->registers.meas[mod][0] = meas[MEAS_REG1].get_shadow() & 0x000000ff;
    s->registers.meas[mod][1] = meas[MEAS_REG2].get_shadow() & 0x000000ff;
    s->registers.temp[mod]= temp_sel_reg.get_shadow() & 0x000000ff;
    }

////////////////////////////////////////////////////////////////////////////////        
//  
//  These functions are implemented for low-level control of the
//  source, port, and measure modules for oneport and twoport
//  vector measurements.
//  
////////////////////////////////////////////////////////////////////////////////        
LWORD set_vector_path ( WORD chan, BOOL is_thru )
    {
    LWORD temp;
    WORD  reg        = PORT_REG1;
    LWORD cur_mask   = PORT1_VECT_MASK;
    LWORD next_mask;

    if ( YES == is_thru ) next_mask = PORT1_VECT_THRU;
    else                  next_mask = PORT1_VECT_GAIN;
    
    temp = ports[chan][reg].get_shadow() & ~cur_mask;
    ports[chan][reg].write(temp | next_mask );
    load_output_regs.write(RFMP_PORT_LOAD_OUTPUT);
    return STS_OK;
    }

LWORD set_port_chan_to_src ( WORD chan )
    {
    LWORD temp;
    WORD  reg        = PORT_REG2;
    LWORD cur_mask   = PORT2_SRC_SCAL_MASK;
    LWORD next_mask  = PORT2_SOURCE;
    
    temp = ports[chan][reg].get_shadow() & ~cur_mask;
    ports[chan][reg].write(temp | next_mask );
    load_output_regs.write(RFMP_PORT_LOAD_OUTPUT);
    return STS_OK;
    }

LWORD sw_vect_to_refl ( WORD chan )
    {
    LWORD temp;
    WORD  reg        = PORT_REG1;
    LWORD cur_mask   = PORT1_SW1_MASK;
    LWORD next_mask  = PORT1_SW1_REF;
    
    temp = ports[chan][reg].get_shadow() & ~cur_mask;
    ports[chan][reg].write(temp | next_mask );
    load_output_regs.write(RFMP_PORT_LOAD_OUTPUT);
    return STS_OK;
    }
        
LWORD sw_vect_to_inc ( WORD chan )
    {
    LWORD temp;
    WORD  reg       = PORT_REG1;
    LWORD cur_mask  = PORT1_SW1_MASK;
    LWORD next_mask = PORT1_SW1_INC;

    temp = ports[chan][reg].get_shadow() & ~cur_mask;
    ports[chan][reg].write(temp | next_mask );
    load_output_regs.write(RFMP_PORT_LOAD_OUTPUT);
    return STS_OK;
    }
            
LWORD sw_vect_to_off ( WORD chan )
    {
    LWORD temp;
    WORD  reg       = PORT_REG1;
    LWORD cur_mask  = PORT1_SW1_MASK;
    LWORD next_mask = PORT1_SW1_RESET;

    temp = ports[chan][reg].get_shadow() & ~cur_mask;
    ports[chan][reg].write(temp | next_mask );
    load_output_regs.write(RFMP_PORT_LOAD_OUTPUT);
    return STS_OK;
    }
            
BOOL meas_chan_is_incident( WORD chan )
        {
        BOOL is_incident;
        LWORD temp;
        WORD  reg        = PORT_REG1;        
        temp = ports[chan][reg].get_shadow();
        if ( PORT1_INC_ANY & temp ) is_incident = TRUE;
        else                        is_incident = FALSE;
        return is_incident;
        }

BOOL meas_chan_is_reflected( WORD chan )
        {
        BOOL is_reflected;
        LWORD temp;
        WORD  reg        = PORT_REG1;        
        temp = ports[chan][reg].get_shadow();
        if ( PORT1_REF_ANY & temp ) is_reflected = TRUE;
        else                        is_reflected = FALSE;
        return is_reflected;
        }

/*-h- VOID discon_src_module_from_port_mod ( VOID ) 
 * 
 *  Disconnects switches s21-24 and s25-28,
 *  and sends the port module to a grounded measure path
 *  for max attenuation.
 */
VOID discon_src_chan_from_port_mod ( WORD chan )
    {
    LWORD reg3;
    LWORD reg4;
    LWORD port_reg;

    // Get the current settings 
    reg3     = src[SRC_REG3].get_shadow();
    reg4     = src[SRC_REG4].get_shadow();
    port_reg = ports[chan][PORT_REG2].get_shadow();
    
    // Set s21-24 to GND, and set s25-28 to RF for the chan
    if      ( 0 == chan ) reg3 &= ~SRC3_RF_LAST_STAGE_CH0;
    else if ( 1 == chan ) reg3 &= ~SRC3_RF_LAST_STAGE_CH1;
    else if ( 2 == chan ) reg3 &= ~SRC3_RF_LAST_STAGE_CH2;
    else if ( 3 == chan ) reg3 &= ~SRC3_RF_LAST_STAGE_CH3;
        
    if      ( 0 == chan ) reg4 &= ~SRC4_AUX_LAST_STAGE_CH0;
    else if ( 1 == chan ) reg4 &= ~SRC4_AUX_LAST_STAGE_CH1;
    else if ( 2 == chan ) reg4 &= ~SRC4_AUX_LAST_STAGE_CH2;
    else if ( 3 == chan ) reg4 &= ~SRC4_AUX_LAST_STAGE_CH3;

    // Set the port module to a grounded, attenuated path
    port_reg &= ~(PORT2_SRC_SCAL_MASK);
    port_reg |= (PORT2_SW5_RESET | PORT2_SW6_RESET | PORT2_SW7_ATTEN |
                 PORT2_SW8_SRC   | PORT2_SW9_MEAS  | PORT2_SW10_SOURCE );

    ports[chan][PORT_REG2].write(port_reg);
    src[SRC_REG3].write(reg3);
    src[SRC_REG4].write(reg4);
    load_output_regs.write(RFMP_PORT_LOAD_OUTPUT);
    }

/*-h- VOID conn_src_chan_to_port_mod ( WORD chan, RFMP_CONN_SRC_OPTIONS src ) 
 * 
 *       chan - The channel to connect 
 *       src  - The type of source
 * 
 */
VOID conn_src_chan_to_port_mod ( WORD chan, RFMP_CONN_SRC_OPTIONS src_opt )
    {
    LWORD  reg3;
    LWORD  reg4;
    LWORD  port_reg;

    // Get the current settings and mask off the port logic
    port_reg = ports[chan][PORT_REG2].get_shadow();
    port_reg &= ~(PORT2_SRC_SCAL_MASK);
    port_reg |= PORT2_SOURCE;
    ports[chan][PORT_REG2].write(port_reg);

    // Now take care of the source module
    if ( (RFMP_SRC_RF==src_opt) || (RFMP_CONN_SRC_TWOTONE==src_opt) )
        {
        reg3 = SRC3_RF_RESET;
        reg4 = src[SRC_REG4].get_shadow();
        
        // Apply the new port logic
        if      ( 0 == chan ) reg3 |= SRC3_RF_CH0;
        else if ( 1 == chan ) reg3 |= SRC3_RF_CH1;
        else if ( 2 == chan ) reg3 |= SRC3_RF_CH2;
        else if ( 3 == chan ) reg3 |= SRC3_RF_CH3;

        if      ( 0 == chan ) reg4 &= ~SRC4_AUX_LAST_STAGE_CH0;
        else if ( 1 == chan ) reg4 &= ~SRC4_AUX_LAST_STAGE_CH1;
        else if ( 2 == chan ) reg4 &= ~SRC4_AUX_LAST_STAGE_CH2;
        else if ( 3 == chan ) reg4 &= ~SRC4_AUX_LAST_STAGE_CH3;
        }
    else  // SRC_AUX
        {
        reg3 = src[SRC_REG3].get_shadow();
        reg4 = SRC4_AUX_RESET;
        
        if      ( 0 == chan ) reg4 |= SRC4_AUX_CH0;
        else if ( 1 == chan ) reg4 |= SRC4_AUX_CH1;
        else if ( 2 == chan ) reg4 |= SRC4_AUX_CH2;
        else if ( 3 == chan ) reg4 |= SRC4_AUX_CH3;
        }
    
    src[SRC_REG3].write(reg3);
    src[SRC_REG4].write(reg4);
    load_output_regs.write(RFMP_PORT_LOAD_OUTPUT);
    }
        
/*-h- VOID discon_meas_mod_from_port_mod ( VOID ) 
 *
 *  Disconnects switches s6, s7, and s8 on meas mod
 */
VOID discon_meas_module_from_port_mod ( VOID )
    {
    LWORD temp;
    WORD hd_idx = get_current_head() - 1;
    LWORD clrmask = meas1_reg(m_is_6ghz_card[hd_idx], MEAS1_META_CHAN_MASK);

    // Get the current settings and mask off the port logic
    temp = meas[MEAS_REG1].get_shadow() & ~clrmask;
    
    meas[MEAS_REG1].write(temp);
    load_output_regs.write(RFMP_PORT_LOAD_OUTPUT);
    }

/*-h- VOID conn_meas_module_to_port_mod ( WORD chan ) 
 * 
 *       chan - channel of the module
 *
 *  Connects switches s6, s7, and s8 on meas mod
 */
VOID conn_meas_module_to_port_mod ( WORD chan )
    {
    LWORD temp;
    WORD hd_idx = get_current_head() - 1;
    LWORD clrmask = meas1_reg(m_is_6ghz_card[hd_idx], MEAS1_META_CHAN_MASK);

    // Get the current settings and mask off the port logic
    temp = meas[MEAS_REG1].get_shadow() & ~clrmask;

    // Set the new port logic
    if      ( 0 == chan ) temp |= meas1_reg(m_is_6ghz_card[hd_idx], MEAS1_META_CH0);
    else if ( 1 == chan ) temp |= meas1_reg(m_is_6ghz_card[hd_idx], MEAS1_META_CH1);
    else if ( 2 == chan ) temp |= meas1_reg(m_is_6ghz_card[hd_idx], MEAS1_META_CH2);
    else if ( 3 == chan ) temp |= meas1_reg(m_is_6ghz_card[hd_idx], MEAS1_META_CH3);

    meas[MEAS_REG1].write(temp);
    load_output_regs.write(RFMP_PORT_LOAD_OUTPUT);
    }

/*-h- VOID discon_port_module_measure ( WORD chan ) 
 * 
 *       chan - The port module chan to change
 * 
 *  This function opens up switch 4.
 */
VOID discon_port_module_measure ( WORD chan )
    {
    LWORD  port_reg;

    // Get the current settings and mask off the port logic
    port_reg = ports[chan][PORT_REG1].get_shadow();
    port_reg &= ~(PORT1_SW4_MASK);
    port_reg |= PORT1_SW4_RESET;
    ports[chan][PORT_REG1].write(port_reg);
    load_output_regs.write(RFMP_PORT_LOAD_OUTPUT);
    }

/*-h- VOID conn_port_module_measure ( WORD chan, BOOL is_scalar_path ) 
 * 
 *       is_scalar_path - TRUE if the path is scalar
 *       chan - The port module chan to change
 * 
 *  This function sets switch 4 to scalar or vector path
 */
VOID conn_port_module_measure ( WORD chan, BOOL is_scalar_path )
    {
    LWORD  port_reg;

    // Get the current settings and mask off the port logic
    port_reg = ports[chan][PORT_REG1].get_shadow();
    port_reg &= ~(PORT1_SW4_MASK);

    if ( TRUE == is_scalar_path ) port_reg |= PORT1_SW4_SCALAR;
    else                          port_reg |= PORT1_SW4_VECTOR;
    
    ports[chan][PORT_REG1].write(port_reg);
    load_output_regs.write(RFMP_PORT_LOAD_OUTPUT);
    }

        

LWORD  ltx_only_reg_write (LWORD id, LWORD data, LWORD mask )
    {
    LWORD temp, sts=STS_OK;
    BOOL do_port=FALSE;
    WORD chan=0, reg=0;

    switch(id)
        {
        case 0x30:
          chan=0;
          reg=PORT_REG1;
          do_port=TRUE;
          break;
        case 0x34:
          chan=0;
          reg=PORT_REG2;
          do_port=TRUE;
          break;
        case 0x38:
          chan=1;
          reg=PORT_REG1;
          do_port=TRUE;
          break;
        case 0x3c:
          chan=1;
          reg=PORT_REG2;
          do_port=TRUE;
          break;
        case 0x40:
          chan=2;
          reg=PORT_REG1;
          do_port=TRUE;
          break;
        case 0x44:
          chan=2;
          reg=PORT_REG2;
          do_port=TRUE;
          break;
        case 0x48:
          chan=3;
          reg=PORT_REG1;
          do_port=TRUE;
          break;
        case 0x4c:
          chan=3;
          reg=PORT_REG2;
          do_port=TRUE;
          break;
        case 0x50:
          temp = src[SRC_REG1].get_shadow() & ~mask;
          src[SRC_REG1].write(temp | (data & mask));
          break;
        case 0x54:
          temp = src[SRC_REG2].get_shadow() & ~mask;
          src[SRC_REG2].write(temp | (data & mask));
          break;
        case 0x58:
          temp = src[SRC_REG3].get_shadow() & ~mask;
          src[SRC_REG3].write(temp | (data & mask));
          break;
        case 0x5c:
          temp = src[SRC_REG4].get_shadow() & ~mask;
          src[SRC_REG4].write(temp | (data & mask));
          break;
        case 0x60:
          temp = meas[MEAS_REG1].get_shadow() & ~mask;
          meas[MEAS_REG1].write(temp | (data & mask));
         break;
        case 0x64:
          temp = meas[MEAS_REG2].get_shadow() & ~mask;
          meas[MEAS_REG2].write(temp | (data & mask));
          break;
        case 0x68:
          temp = temp_sel_reg.get_shadow() & ~mask;
          temp_sel_reg.write(temp | (data & mask));
          break;
        default:
          sts_fail ( &sts, __FILE__, __LINE__, RFMP_BAD_REGISTER_NUMBER );
          break;
        }

    if(do_port)
        {
        temp = ports[chan][reg].get_shadow() & ~mask;
        ports[chan][reg].write(temp | (data & mask));
        }
    if(sts == STS_OK)
        load_output_regs.write(RFMP_PORT_LOAD_OUTPUT);
      
    return sts;
    }
        
LWORD  ltx_only_reg_read ( LWORD id, LWORD *val )
    {
    LWORD sts=STS_OK;

    switch(id)
        {
        case 0x30:
          *val = ports[0][PORT_REG1].get_shadow() & 0x000000ff;
          break;
        case 0x34:
          *val = ports[0][PORT_REG2].get_shadow() & 0x000000ff;
          break;
        case 0x38:
          *val = ports[1][PORT_REG1].get_shadow() & 0x000000ff;
          break;
        case 0x3c:
          *val = ports[1][PORT_REG2].get_shadow() & 0x000000ff;
          break;
        case 0x40:
          *val = ports[2][PORT_REG1].get_shadow() & 0x000000ff;
          break;
        case 0x44:
          *val = ports[2][PORT_REG2].get_shadow() & 0x000000ff;
          break;
        case 0x48:
          *val = ports[3][PORT_REG1].get_shadow() & 0x000000ff;
          break;
        case 0x4c:
          *val = ports[3][PORT_REG2].get_shadow() & 0x000000ff;
          break;
        case 0x50:
          *val=src[SRC_REG1].get_shadow() & 0x000000ff;
          break;
        case 0x54:
          *val = src[SRC_REG2].get_shadow() & 0x000000ff;
          break;
        case 0x58:
          *val = src[SRC_REG3].get_shadow() & 0x000000ff;
          break;
        case 0x5c:
          *val = src[SRC_REG4].get_shadow() & 0x000000ff;
          break;
        case 0x60:
          *val = meas[MEAS_REG1].get_shadow() & 0x000000ff;
         break;
        case 0x64:
          *val = meas[MEAS_REG2].get_shadow() & 0x000000ff;
          break;
        case 0x68:
          *val = temp_sel_reg.get_shadow() & 0x000000ff;
          break;
        default:
          sts_fail ( &sts, __FILE__, __LINE__, RFMP_BAD_REGISTER_NUMBER );
          break;
        }

    return sts;
    }

/*-h- TEXT *RFMP_port_mod_sts_into_txt_buf_wr ( WORD chan, TEXT *buf, WORD buflen ) 
 * 
 *       chan   - The channel (0-3) of the port module
 *       *buf   - The buffer to fill
 *       buflen - Size in bytes of the buffer
 *
 *  This is a wrapper for RFMP_port_mod_sts_into_txt_buf()
 */
TEXT *RFMP_port_mod_sts_into_txt_buf_wr ( WORD chan, TEXT *buf, WORD buflen )
    {
    LWORD port_reg[NUM_RFMP_PORT_REGS];
    port_reg[PORT_REG1] = ports[chan][PORT_REG1].get_shadow();
    port_reg[PORT_REG2] = ports[chan][PORT_REG2].get_shadow();

    RFMP_port_mod_sts_into_txt_buf( buf, buflen, port_reg );
    return buf;
    }

/*-h- TEXT *RFMP_meas_mod_sts_into_txt_buf_wr ( TEXT *buf, WORD buflen ) 
 * 
 *       *buf   - The buffer to fill
 *       buflen - Size in bytes of the buffer
 *
 *  This is a wrapper for RFMP_meas_mod_sts_into_txt_buf()
 */
TEXT *RFMP_meas_mod_sts_into_txt_buf_wr ( TEXT *buf, WORD buflen )
    {
    WORD  hd_idx = get_current_head() -1;
    LWORD card_typ;
    LWORD meas_reg[NUM_RFMP_MEAS_REGS];
    meas_reg[MEAS_REG1] = meas[MEAS_REG1].get_shadow();
    meas_reg[MEAS_REG2] = meas[MEAS_REG2].get_shadow();

    card_typ = ( (YES == m_is_6ghz_card[hd_idx]) ?
                 RFMP_6GHZ_HEAD_CARD : RFMP_3GHZ_HEAD_CARD );

    RFMP_meas_mod_sts_into_txt_buf( buf, buflen, card_typ,meas_reg );
    return buf;
    }

/*-h- TEXT *RFMP_src_mod_sts_into_txt_buf_wr ( TEXT *buf, WORD buflen ) 
 * 
 *       *buf   - The buffer to fill
 *       buflen - Size in bytes of the buffer
 *
 *  This is a wrapper for RFMP_src_mod_sts_into_txt_buf()
 */
TEXT *RFMP_src_mod_sts_into_txt_buf_wr ( TEXT *buf, WORD buflen )
    {
    LWORD src_reg[NUM_RFMP_SRC_REGS];
    src_reg[SRC_REG1] = src[SRC_REG1].get_shadow();
    src_reg[SRC_REG2] = src[SRC_REG2].get_shadow();
    src_reg[SRC_REG3] = src[SRC_REG3].get_shadow();
    src_reg[SRC_REG4] = src[SRC_REG4].get_shadow();

    RFMP_src_mod_sts_into_txt_buf( buf, buflen, src_reg );
    return buf;
    }

        
};

#endif

