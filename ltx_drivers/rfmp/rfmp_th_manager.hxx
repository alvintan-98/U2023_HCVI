//////////////////////////////////////////////////////////////////////
//             Copyright 1998, LTX Corporation, Westwood, MA
//
// Author: 
// th_manager.hxx  --  
// 
//  00-08-15    dlr     Added 5'th RF gen
//
//////////////////////////////////////////////////////////////////////
#ifdef CLASS_DOC
NAME
    TH_MANAGER

BASE CLASS
    RFMP_BASE_OBJECT

DESCRIPTION
    This class serves as the manager for rfgen to port endpoint connections.

METHODS

REVISION HISTORY

    00-08-07    dlr     Created form rfp_th_manager.hxx

#endif // CLASS_DOC

#ifndef TH_MANAGER_HXX
#define TH_MANAGER_HXX

#include "include/rfmp.h"
#include "include/rfmp_hw_regs.h"
#include "include/tm_head_util.h"
#include "include/head_util.h"
#include "include/tm_tbox_lib.ph"
#include "include/tm_dbx_lib.ph"
#include "include/tm_macros.h"
#include "rfmp_module.hxx"
#include "rfmp_debug_calls.hxx"
#include "rfmp_util.hxx"
    
#define RFMP_HD_A	0x0000	/* mux hardware to Head A: sets MUXA, resets MUXB */
#define RFMP_HD_B	0x0080	/* mux hardware to Head B: sets MUXB, resets MUXB */

#define HD_1_IS_RFCS	0x0001 //Not sure what this stuff does?? RJN
#define HD_2_IS_RFCS	0x0002

// Definition of bits on Module sel register on RFMP Mux card
//    Selects which RF module we are talking too on which head
#define HEAD_A_MUX_MASK  0x00f0
#define HEAD_B_MUX_MASK  0x000f
#define MODULE_0_SEL     0x0088
#define MODULE_1_SEL     0x0044
#define MODULE_2_SEL     0x0022
#define MODULE_3_SEL     0x0011

#define MUXCTL1_HEAD_A_MASK 0x0055
#define MUXCTL1_HEAD_B_MASK 0x0055
    
    
    
    

typedef struct
    {
    RFMP_MODULE  mod;
    RF_MODULE   *rf_mod;
    WORD         chan;
    WORD         mod_sel;
    }RFMP_PORT_TO_HW;

typedef struct
    {
    WORD pm_clk[4] 	     ALIGN_WORD;  /* RFMP_PM_BASE + 0x40 -> 0x46 */
    WORD pm_aux 	     ALIGN_WORD;  /* RFMP_PM_BASE + 0x48 */
    WORD pm_ref 	     ALIGN_WORD;  /* RFMP_PM_BASE + 0x4a */
    WORD gen_cross	     ALIGN_WORD;  /* RFMP_PM_BASE + 0x4c */
    WORD chk_reg	     ALIGN_WORD;  /* RFMP_PM_BASE + 0x4e */
    } RFMP_PM_REGS;

// Kind of small state, but there may be more states later
class TH_MANAGER_STATE
    {
public:
    LWORD m_module_select     ;
    LWORD m_mux_ctl_1         ;
    LWORD m_mux_ctl_2         ;
    LWORD m_pa_en             ;
    LWORD m_if200khz_ctrl     ;
    LWORD m_mod_ctl_1         ;
    LWORD m_mod_ctl_2         ;
    LWORD m_mod_ctl_3         ;
    WORD  m_src_output_status ;
        
 

    VOID store ( LTX_LWORD_REGISTER &mod_sel    ,
                 LTX_LWORD_REGISTER &mux1       ,
                 LTX_LWORD_REGISTER &mux2       ,
                 LTX_LWORD_REGISTER &pa         ,
                 LTX_LWORD_REGISTER &if200      ,
                 LTX_LWORD_REGISTER &mod_ctl_1  ,
                 LTX_LWORD_REGISTER &mod_ctl_2  ,
                 LTX_LWORD_REGISTER &mod_ctl_3  ,
                 WORD   src_output_status    )
        {
        m_module_select     = mod_sel  .get_shadow() ;
        m_mux_ctl_1         = mux1     .get_shadow() ;
        m_mux_ctl_2         = mux2     .get_shadow() ;
        m_pa_en             = pa       .get_shadow() ;
        m_if200khz_ctrl     = if200    .get_shadow() ;
        m_mod_ctl_1         = mod_ctl_1.get_shadow() ;
        m_mod_ctl_2         = mod_ctl_2.get_shadow() ;
        m_mod_ctl_3         = mod_ctl_3.get_shadow() ;
        m_src_output_status = src_output_status    ;
  
        }
                 
    VOID restore ( LTX_LWORD_REGISTER &mod_sel  ,
                   LTX_LWORD_REGISTER &mux1     ,
                   LTX_LWORD_REGISTER &mux2     ,
                   LTX_LWORD_REGISTER &pa       ,
                   LTX_LWORD_REGISTER &if200    ,
                   LTX_LWORD_REGISTER &mod_ctl_1,
                   LTX_LWORD_REGISTER &mod_ctl_2,
                   LTX_LWORD_REGISTER &mod_ctl_3,
                   WORD *src_output_status   )
        {
        mod_sel.write(m_module_select) ;
        mux1     .write(m_mux_ctl_1    ) ;
        mux2     .write(m_mux_ctl_2    ) ;
        pa       .write(m_pa_en        ) ;
        if200    .write(m_if200khz_ctrl) ;
        mod_ctl_1.write(m_mod_ctl_1    ) ;
        mod_ctl_2.write(m_mod_ctl_2    ) ;
        mod_ctl_3.write(m_mod_ctl_3    ) ;
        *src_output_status = m_src_output_status;
        }
                 
    VOID copy ( TH_MANAGER_STATE &st )
        {
        m_module_select     = st.m_module_select  ;
        m_mux_ctl_1         = st.m_mux_ctl_1      ;
        m_mux_ctl_2         = st.m_mux_ctl_2      ;
        m_pa_en             = st.m_pa_en          ;
        m_if200khz_ctrl     = st.m_if200khz_ctrl  ;
        m_mod_ctl_1         = st.m_mod_ctl_1      ;
        m_mod_ctl_2         = st.m_mod_ctl_2      ;
        m_mod_ctl_3         = st.m_mod_ctl_3      ;
        m_src_output_status = st.m_src_output_status;
        }
    };

class TH_MANAGER : public RFMP_BASE_OBJECT
    {
private:
    TEXT        *m_obj_name;     /* Object name*/
    LWORD       m_num_st_states; /* Number of stored states*/

    TH_MANAGER_STATE save_thm[MAX_HEAD_NUM];
    TH_MANAGER_STATE *st_state[MAX_HEAD_NUM];
    
    WORD  cur_head_mask       ;  // These are not state variables since
    LWORD cur_muxctl1_hd_mask ;  // they can be determined from the head
        
    RF_MODULE mod0;
    RF_MODULE mod1;
    RF_MODULE mod2;
    RF_MODULE mod3;

        
    LTX_LWORD_REGISTER th_mux_reg, head_type_reg; //These are registers in Mission Control
    LTX_LWORD_REGISTER module_sel_reg;//This is on Mux card and does not require parallel load
                                      //It selects which RF module will be enabled and must be
                                      //set before calling an RF_MODULE.

    LTX_LWORD_REGISTER mux_ctl_1, mux_ctl_2;
    LTX_LWORD_REGISTER pa_en, if200khz_ctrl;
    LTX_LWORD_REGISTER load_output_regs;
    LTX_LWORD_REGISTER temp_ctrl, mod_ctrl_1, mod_ctrl_2, mod_ctrl_3;
    LTX_LWORD_REGISTER dac_1_1, dac_1_2, dac_2_1, dac_2_2;
      
    RFMP_PORT_TO_HW port_tab[RFMP_MAX_PORTS];

    WORD src_output_status;
    //BOOL src_output_status[RFMP_MAX_PORTS];
  
    VOID set_src_output_status ( WORD port, BOOL t_or_f )
        {
        if ( TRUE == t_or_f )  src_output_status |= (1 << (port-1) );
        else                   src_output_status &= ( ~(1 << (port-1) ) );
        }
    
    BOOL get_src_output_status ( WORD port )
        {
        BOOL result;
        if ( src_output_status & (1 << (port-1) ) ) result = TRUE;
        else result = FALSE;
        return result;
        }

public:
    CONSTRUCTOR TH_MANAGER ( VOID )
        : RFMP_BASE_OBJECT  ()
        {
        }

    ~TH_MANAGER ( VOID ) {}

LWORD set_head_mux_reg (VOID)
    {
    LWORD sts = NO_HEAD;

    DBX_BEGIN("TH_MANAGER.set_head_mux_reg");
    if (Is_Head_A(cur_active_head))
        {
#ifndef SIM
        //            th_mux_reg.write(RFMP_HD_A & LSW_MASK);
        *((LWORD *)0xc200032c)=(LWORD )(RFMP_HD_A & LSW_MASK);
        //Not sure why this is here, but copying RG3G RJN
        head_type_reg.write((HD_1_IS_RFCS | HD_2_IS_RFCS));
#endif
        sts =(LWORD)~NO_HEAD; 
        }
    else if (Is_Head_B(cur_active_head))
        {
#ifndef SIM
        //            th_mux_reg.write(RFMP_HD_B & LSW_MASK);
        *((LWORD *)0xc200032c)=(LWORD )(RFMP_HD_B & LSW_MASK);
        //Not sure why this is here, but copying RG3G RJN
        head_type_reg.write((HD_1_IS_RFCS | HD_2_IS_RFCS));
#endif
        sts =(LWORD)~NO_HEAD; 
        }
    else
        {
        printf("     No head active\n");
        sts =NO_HEAD;
        }
    DBX_END();
    return (sts);
    }
                
VOID init ( TEXT *name, LWORD ss = 2000 ) 
    {
    WORD hd_idx;
    DBX_BEGIN("TH_MANAGER.init");
        
    m_obj_name      = name;
    m_num_st_states =ss;

    for (hd_idx = 0; hd_idx < MAX_HEAD_NUM; hd_idx++) st_state[hd_idx] = new TH_MANAGER_STATE[ss];

    mod0.init("mod0", ss);
    mod1.init("mod1", ss);
    mod2.init("mod2", ss);
    mod3.init("mod3", ss);

    port_tab[0].mod     = RFMP_MODULE_0;
    port_tab[0].rf_mod  = &mod0;
    port_tab[0].chan    = 0;
    port_tab[0].mod_sel = MODULE_0_SEL;
          
    port_tab[1].mod     =  RFMP_MODULE_1;
    port_tab[1].rf_mod  =  &mod1;
    port_tab[1].chan    = 0;
    port_tab[1].mod_sel = MODULE_1_SEL;
        
    port_tab[2].mod     = RFMP_MODULE_0;
    port_tab[2].rf_mod  = &mod0;
    port_tab[2].chan    = 1; 
    port_tab[2].mod_sel = MODULE_0_SEL;
        
    port_tab[3].mod     = RFMP_MODULE_1;
    port_tab[3].rf_mod  = &mod1;
    port_tab[3].chan    = 1;
    port_tab[3].mod_sel = MODULE_1_SEL;
        
    port_tab[4].mod     = RFMP_MODULE_0;
    port_tab[4].rf_mod  = &mod0;
    port_tab[4].chan    = 2; 
    port_tab[4].mod_sel = MODULE_0_SEL;
        
    port_tab[5].mod     = RFMP_MODULE_1;
    port_tab[5].rf_mod  = &mod1;
    port_tab[5].chan    = 2; 
    port_tab[5].mod_sel = MODULE_1_SEL;
        
    port_tab[6].mod     = RFMP_MODULE_0;
    port_tab[6].rf_mod  = &mod0;
    port_tab[6].chan    = 3; 
    port_tab[6].mod_sel = MODULE_0_SEL;
        
    port_tab[7].mod     = RFMP_MODULE_1;
    port_tab[7].rf_mod  = &mod1;
    port_tab[7].chan    = 3;
    port_tab[7].mod_sel = MODULE_1_SEL;

    port_tab[8].mod     = RFMP_MODULE_2;
    port_tab[8].rf_mod  = &mod2;
    port_tab[8].chan    = 0; 
    port_tab[8].mod_sel = MODULE_2_SEL;
        
    port_tab[9].mod     = RFMP_MODULE_3;
    port_tab[9].rf_mod  = &mod3;
    port_tab[9].chan    = 0; 
    port_tab[9].mod_sel = MODULE_3_SEL;
        
    port_tab[10].mod    = RFMP_MODULE_2;
    port_tab[10].rf_mod = &mod2;
    port_tab[10].chan   = 1; 
    port_tab[10].mod_sel = MODULE_2_SEL;
        
    port_tab[11].mod    = RFMP_MODULE_3;
    port_tab[11].rf_mod = &mod3;
    port_tab[11].chan   = 1;
    port_tab[11].mod_sel = MODULE_3_SEL;
        
    port_tab[12].mod    = RFMP_MODULE_2;
    port_tab[12].rf_mod = &mod2;
    port_tab[12].chan   = 2; 
    port_tab[12].mod_sel = MODULE_2_SEL;
       
    port_tab[13].mod    = RFMP_MODULE_3;
    port_tab[13].rf_mod = &mod3;
    port_tab[13].chan   = 2; 
    port_tab[13].mod_sel = MODULE_3_SEL;
        
    port_tab[14].mod    = RFMP_MODULE_2;
    port_tab[14].rf_mod = &mod2;
    port_tab[14].chan   = 3; 
    port_tab[14].mod_sel = MODULE_2_SEL;
        
    port_tab[15].mod    = RFMP_MODULE_3;
    port_tab[15].rf_mod = &mod3;
    port_tab[15].chan   = 3;
    port_tab[15].mod_sel = MODULE_3_SEL;

    cur_head_mask = 0;
    cur_muxctl1_hd_mask = 0;

    //Make all register names the same size so the status display looks good
    th_mux_reg.init_class(WR_ACTIVE_STATIC,
                          "th_mux_reg       ", 0, (LWORD*) 0xc200032c,0,dbg_rd_reg,dbg_wr_reg);
    head_type_reg.init_class(WR_ACTIVE_STATIC,
                          "head_type_reg    ", 0, (LWORD*)0xc2000328,0,dbg_rd_reg,dbg_wr_reg);                                 
    module_sel_reg.init_class(WR_ACTIVE_STATIC,
                          "module_sel_reg 80", 0, (LWORD*)0xc2000380,0,dbg_rd_reg,dbg_wr_reg);
    mux_ctl_1.init_class(WR_ACTIVE_STATIC,
                          "mux_ctl_1      88", 0, (LWORD*)0xc2000388,0,dbg_rd_reg,dbg_wr_reg);
    mux_ctl_2.init_class(WR_ACTIVE_STATIC,
                          "mux_ctl_2      8c", 0, (LWORD*)0xc200038c,0,dbg_rd_reg,dbg_wr_reg);
    pa_en.init_class(WR_ACTIVE_STATIC,
                          "pa_en          94", 0, (LWORD*)0xc2000394,0,dbg_rd_reg,dbg_wr_reg);
    if200khz_ctrl.init_class(WR_ACTIVE_STATIC,
                          "if200khz_ctrl  90", 0, (LWORD*)0xc2000390,0,dbg_rd_reg,dbg_wr_reg);

    load_output_regs.init_class(WR_ACTIVE_STATIC,
                          "load_output_regs ", 0,(LWORD*)0xc20003c4,0,dbg_rd_reg,dbg_wr_reg);

    temp_ctrl.init_class(WR_ACTIVE_STATIC,
                          "temp_ctrl_reg  98", 0,(LWORD*)0xc2000398,0,dbg_rd_reg,dbg_wr_reg);
    mod_ctrl_1.init_class(WR_ACTIVE_STATIC,
                          "mod_ctrl_1     a0", 0,(LWORD*)0xc20003a0,0,dbg_rd_reg,dbg_wr_reg);
    mod_ctrl_2.init_class(WR_ACTIVE_STATIC,
                          "mod_ctrl_2     a4", 0,(LWORD*)0xc20003a4,0,dbg_rd_reg,dbg_wr_reg);
    mod_ctrl_3.init_class(WR_ACTIVE_STATIC,
                          "mod_ctrl_3     a8", 0,(LWORD*)0xc20003a8,0,dbg_rd_reg,dbg_wr_reg);

    dac_1_1.init_class(WR_ACTIVE_STATIC,
                          "dac_1_1        b0", 0,(LWORD*)0xc20003b0,0,dbg_rd_reg,dbg_wr_reg);
    dac_1_2.init_class(WR_ACTIVE_STATIC,
                          "dac_1_2        b4", 0,(LWORD*)0xc20003b4,0,dbg_rd_reg,dbg_wr_reg);
    dac_2_1.init_class(WR_ACTIVE_STATIC,
                          "dac_2_1        b8", 0,(LWORD*)0xc20003b8,0,dbg_rd_reg,dbg_wr_reg);
    dac_2_2.init_class(WR_ACTIVE_STATIC,
                          "dac_2_2        bc", 0,(LWORD*)0xc20003bc,0,dbg_rd_reg,dbg_wr_reg);
    
    for(WORD i=0; i<RFMP_MAX_PORTS; i++)     set_src_output_status( i+1, FALSE );
                                 
    DBX_END();
    }

LWORD store_state   ( LWORD ss )
    {
    LWORD sts = STS_OK;
    LWORD mod_sel_save = module_sel_reg.get_shadow();
    WORD  head = get_current_head();
    st_state[head-1][ss].store ( module_sel_reg, mux_ctl_1, mux_ctl_2,
                                 pa_en, if200khz_ctrl,
                                 mod_ctrl_1, mod_ctrl_2, mod_ctrl_3,
                                 src_output_status );
    
    if ( sts == STS_OK )
        {
        module_sel_reg.write(MODULE_0_SEL & cur_head_mask);
        sts = mod0.store_state(ss);
        }
    if ( sts == STS_OK )
        {
        module_sel_reg.write(MODULE_1_SEL & cur_head_mask);
        sts = mod1.store_state(ss);
        }
    if ( sts == STS_OK )
        {
        module_sel_reg.write(MODULE_2_SEL & cur_head_mask);
        sts = mod2.store_state(ss);
        }
    if ( sts == STS_OK )
        {
        module_sel_reg.write(MODULE_3_SEL & cur_head_mask);
        sts = mod3.store_state(ss);
        }

    module_sel_reg.write(mod_sel_save & cur_head_mask);
    return sts;
    }
        
LWORD restore_state ( LWORD ss )
    {
    LWORD sts = STS_OK;
    WORD  head = get_current_head();
    
    if ( sts == STS_OK )
        {
        module_sel_reg.write(MODULE_0_SEL & cur_head_mask);
        sts = mod0.restore_state(ss);
        }
    if ( sts == STS_OK )
        {
        module_sel_reg.write(MODULE_1_SEL & cur_head_mask);
        sts = mod1.restore_state(ss);
        }
    if ( sts == STS_OK )
        {
        module_sel_reg.write(MODULE_2_SEL & cur_head_mask);
        sts = mod2.restore_state(ss);
        }
    if ( sts == STS_OK )
        {
        module_sel_reg.write(MODULE_3_SEL & cur_head_mask);
        sts = mod3.restore_state(ss);
        }

    st_state[head-1][ss].restore ( module_sel_reg, mux_ctl_1, mux_ctl_2,
                                   pa_en, if200khz_ctrl,
                                   mod_ctrl_1, mod_ctrl_2, mod_ctrl_3,
                                   &src_output_status );
    load_output_regs.write(0x80);
    return sts;
    }

        
LWORD activate      ( WORD hd )
    {
    LWORD sts = STS_OK;
    DBX_BEGIN("TH_MANAGER.activate");        

    set_head_mux_reg();

    // First set head globals
    if(hd == RFMP_HEAD_A)
        {
        cur_head_mask =  HEAD_A_MUX_MASK;
        cur_muxctl1_hd_mask=MUXCTL1_HEAD_A_MASK;
        }
    else if(hd == RFMP_HEAD_B)
        {
        cur_head_mask =  HEAD_B_MUX_MASK;
        cur_muxctl1_hd_mask=MUXCTL1_HEAD_B_MASK;
        }
    else
        {
        cur_head_mask = 0;
        cur_muxctl1_hd_mask = 0;
        }

    // Set up the inventory-dependent stuff
    init_hw_for_inventory ();
    
    // Now restore the per-head state
    sts = restore_th_hd_state ( hd );

    DBX_END();
    return sts;
    }

LWORD deactivate    ( WORD hd )
    {
    return store_th_hd_state ( hd );
    }
        
LWORD restore_th_hd_state   ( WORD hd )
    {
    LWORD sts = STS_OK;
    
    // Protect against bad head
    if ( (hd == RFMP_HEAD_A) || (hd == RFMP_HEAD_B) )
        {
        if ( sts == STS_OK )
            {
            module_sel_reg.write(MODULE_0_SEL & cur_head_mask);
            sts = mod0.restore_hd_state(hd);
            }
        if ( sts == STS_OK )
            {
            module_sel_reg.write(MODULE_1_SEL & cur_head_mask);
            sts = mod1.restore_hd_state(hd);
            }
        if ( sts == STS_OK )
            {
            module_sel_reg.write(MODULE_2_SEL & cur_head_mask);
            sts = mod2.restore_hd_state(hd);
            }
        if ( sts == STS_OK )
            {
            module_sel_reg.write(MODULE_3_SEL & cur_head_mask);
            sts = mod3.restore_hd_state(hd);
            }

        // Lastly, restore the upper level registers
        save_thm[hd-1].restore ( module_sel_reg, mux_ctl_1, mux_ctl_2,
                                 pa_en, if200khz_ctrl,
                                 mod_ctrl_1, mod_ctrl_2, mod_ctrl_3,
                                 &src_output_status );
        load_output_regs.write(0x80);
        }
    return (sts);
    }
        
/*-h- LWORD store_th_hd_state ( WORD hd ) 
 * 
 *       hd - The head involved
 *
 *  Stores the state of the current head.  Note that
 *  we do not need to set the module select since we
 *  are only reading shadow registers.
 */
LWORD store_th_hd_state  ( WORD hd )
    {
    LWORD sts = STS_OK;
    
    save_thm[hd-1].store ( module_sel_reg, mux_ctl_1, mux_ctl_2,
                           pa_en, if200khz_ctrl,
                           mod_ctrl_1, mod_ctrl_2, mod_ctrl_3,
                           src_output_status );
    if ( sts == STS_OK )  sts = mod0.store_hd_state(hd);
    if ( sts == STS_OK )  sts = mod1.store_hd_state(hd);
    if ( sts == STS_OK )  sts = mod2.store_hd_state(hd);
    if ( sts == STS_OK )  sts = mod3.store_hd_state(hd);

    return sts;
    }

LWORD reinit        ( WORD hd ){WORD h; h=hd;  return STS_OK; }

VOID init_hw       ( VOID )
    {
    mod0.init_hw();
    mod1.init_hw();
    mod2.init_hw();
    mod3.init_hw();
    for(WORD i=0; i<RFMP_MAX_PORTS; i++)     set_src_output_status( i+1, FALSE );

    //All mux registers are reset when any port module
    //writes to the reset register which is done in init.hw above.
    //Since we rely on the mux shadow registers, however, we must write
    //all zeros to the mux registers so they match the hardware state.
    module_sel_reg.write(0);
    mux_ctl_1.write(0);
    mux_ctl_2.write(0);
    if200khz_ctrl.write(0);
    pa_en.write(0);
    temp_ctrl.write(0);
    mod_ctrl_1.write(MC1_TOTAL_RESET);
    mod_ctrl_2.write(MC2_TOTAL_RESET);
    mod_ctrl_3.write(MC3_TOTAL_RESET);
    dac_1_1.write(0);
    dac_1_2.write(0);
    dac_2_1.write(0);
    dac_2_2.write(0);
    }

/*-h- VOID init_hw_for_inventory (VOID) 
 * 
 *  This routine initializes the hardware when the inventory
 *  is completed.
 */
VOID init_hw_for_inventory (VOID)
    {
    WORD i;
    BOOL is_6ghz_module = NO;
    WORD hd = get_current_head();
    
    for(i=0; i<RFMP_MAX_PORTS; i++)
        {
        /* Just look for 1 of the 4 chans, since they are all the same */
        if (0 == port_tab[i].chan)
            {
            is_6ghz_module = is_6ghz_head_card ( hd, i+1 );

            // Set the variables for both heads, and rely upon the
            // init_hw to reset the config for this head.  Subsequent
            // calls will set the other head.
            port_tab[i].rf_mod->init_hw_for_inventory( hd, is_6ghz_module );
            }
        }
    }
        

BOOL  is_port_avail(WORD port)
    {
    if(port > RFMP_MAX_PORTS)
        return NO;
    if(port/*port RJN exists on this head*/)
        return YES;
    else
        return YES;
    }


RFMP_MODULE get_module_from_port ( WORD port )
    {
    return port_tab[port-1].mod;
    }


LWORD get_all_ports_on_module (RFMP_MODULE module,
                               WORD port_list[PORTS_PER_RFMP_MODULE] )
    {
    LWORD sts = STS_OK;
    WORD i,j;
    RF_MODULE *mod[NUM_RFMP_MODULES] = { &mod0, &mod1, &mod2, &mod3 };

    j = 0;
    for ( i = 0; i < RFMP_MAX_PORTS; i++ )
        {
        if ( port_tab[i].rf_mod == mod[module] ) port_list[j++] = i+1;
        }
    if ( PORTS_PER_RFMP_MODULE != j ) sts_fail ( &sts, __FILE__, __LINE__,  RFMP_SW_FAULT );
    return sts;
    }
        
BOOL get_src_status(WORD port){return( get_src_output_status(port) );}

VOID get_reg_status(RFMP_STATUS *s)
    {
    
    mod0.get_reg_status(s,0);
    mod1.get_reg_status(s,1);
    mod2.get_reg_status(s,2);
    mod3.get_reg_status(s,3);

    s->registers.mux[RFMP_MUX_MODULE_SEL       ] = module_sel_reg.get_shadow() & 0x000000ff;
    s->registers.mux[RFMP_MUX_RF_MUX_CTL_1     ] = mux_ctl_1.get_shadow() & 0x000000ff;
    s->registers.mux[RFMP_MUX_RF_MUX_CTL_2     ] = mux_ctl_2.get_shadow() & 0x000000ff;
    s->registers.mux[RFMP_MUX_IF_200KHZ        ] = if200khz_ctrl.get_shadow() & 0x000000ff;
    s->registers.mux[RFMP_MUX_POWER_AMP        ] = pa_en.get_shadow() & 0x000000ff;
    s->registers.mux[RFMP_MUX_TEMP_CTL         ] = temp_ctrl.get_shadow() & 0x000000ff;
    s->registers.mux[RFMP_MUX_MODULATION_CTL_1 ] = mod_ctrl_1.get_shadow() & 0x000000ff;
    s->registers.mux[RFMP_MUX_MODULATION_CTL_2 ] = mod_ctrl_2.get_shadow() & 0x000000ff;
    s->registers.mux[RFMP_MUX_MODULATION_CTL_3 ] = mod_ctrl_3.get_shadow() & 0x000000ff;
    s->registers.mux[RFMP_MUX_DAC_1_1          ] = dac_1_1.get_shadow() & 0x000000ff;
    s->registers.mux[RFMP_MUX_DAC_1_2          ] = dac_1_2.get_shadow() & 0x000000ff;
    s->registers.mux[RFMP_MUX_DAC_2_1          ] = dac_2_1.get_shadow() & 0x000000ff;
    s->registers.mux[RFMP_MUX_DAC_2_2          ] = dac_2_2.get_shadow() & 0x000000ff;
    }
  
LWORD gate_port_off(WORD port)
    {
    set_src_output_status( port, FALSE );
    module_sel_reg.write(port_tab[port-1].mod_sel & cur_head_mask);
    return (port_tab[port-1].rf_mod->gate_chan_off(port_tab[port-1].chan));
    }
        

LWORD gate_port_on(WORD port)
    {
    set_src_output_status( port, TRUE );
    module_sel_reg.write(port_tab[port-1].mod_sel & cur_head_mask);
    return ( port_tab[port-1].rf_mod->gate_chan_on(port_tab[port-1].chan));
    }

///////////////////////////////////////////////
//      
// This is function called as a result of Cadence syntax to gate on/off     
// a port. It sets flag in rf_module that prevents it from turning on
// the output. 
//      
// The gate_port_on/gate_port_off functions above are called by levels freq
// object but are ignored if output has been disabled by Cadence gate off
// syntax.
//      
// In addition, the connect object will call gate_port_on or gate_port_off
// after it calls set_src_control
//      
///////////////////////////////////////////////
VOID set_src_control(WORD port, BOOL enb)
    {
    module_sel_reg.write(port_tab[port-1].mod_sel & cur_head_mask);
    port_tab[port-1].rf_mod->set_src_control(port_tab[port-1].chan, enb);
    }

VOID set_rf_mux_pri(WORD port)
    {
    LWORD temp, mask;
        
    //Save current setting of mux_ctrl_1 register 
    temp = mux_ctl_1.get_shadow();

    //Set up mask to preserve everything except the bit we
    //want to set/reset

    if (port==1 || port==3 || port==5 || port==7)
        mask=0xfc;//mask everything but RF#1 bits
    else if (port==2 || port==4 || port==6 || port==8)  
        mask=0xf3;//mask everything but RF#2 bits
    else if (port==9 || port==11|| port==13 || port==15) 
        mask=0x3f;//mask everything but RF#3 bits
    else    //ports 10,12,14,16
        mask=0xcf;//mask everything but RF#4 bits
    
    //Mask other heads bit
    mask |= ~cur_muxctl1_hd_mask;
 
    //Apply mask to preserved data
    temp &=mask;
 
    if(port>8)
        temp |= ~mask;//Setting the bit is a primary connection on RF#3 and RF#4

    mux_ctl_1.write(temp);
    }

/*VOID set_rf_mux(WORD port)
    {
    LWORD temp, mask;
        
    //Save current setting of mux_ctrl_1 register 
    temp = mux_ctl_1.get_shadow();

    //Set up mask to preserve everything except the bit we
    //want to set/reset

    if (port==1 || port==3 || port==5 || port==7) 
        mask=0xfc;//mask everything but RF#1 bits
    else if (port==2 || port==4 || port==6 || port==8)  
        mask=0xf3;//mask everything but RF#2 bits
    else if (port==9 || port==11|| port==13 || port==15) 
        mask=0x3f;//mask everything but RF#3 bits
    else   // ports 10,12,14,16
        mask=0xcf;//mask everything but RF#4 bits

    if(port & 1)
      mask=0xfc;//mask everything but RF#1 bits
    else
      mask=0xf3;//mask everything but RF#2 bits

    //Mask other heads bit
    mask |= ~cur_muxctl1_hd_mask;
    //Apply mask to preserved data
    temp &=mask;
        
    if(port>8)
      temp|= ~mask;//Set the bit, otherwise it will be reset
    mux_ctl_1.write(temp);
    }Replaced with set_rf_mux_pri (dlr)*/

VOID set_rf_mux_sec (WORD port)
    {
    LWORD mux1, mux2, mask;
        
    mux1 = mux_ctl_1.get_shadow();
    mux2 = mux_ctl_2.get_shadow();
        
    if (port==1 || port==3 || port==5 || port==7) 
        mask=0x3f;//mask everything but RF#3 bits
    else if (port==2 || port==4 || port==6 || port==8)  
        mask=0xcf;//mask everything but RF#4 bits
    else if (port==9 || port==11|| port==13 || port==15) 
        mask=0xfc;//mask everything but RF#1 bits
    else    //ports 10,12,14,16
        mask=0xf3;//mask everything but RF#2 bits
  
    mask |= ~cur_muxctl1_hd_mask;
    mux1 &=mask;

    if (port>8)    
        mux1 |= ~mask;//Setting the bit is a secondary connection on RF#1 and RF#2
        
    mux_ctl_1.write(mux1);
    //Removed mux_ctl_2.write (dlr)
    }
/*VOID set_aux_mux(WORD port, RFMP_GEN_PATH_TYPE gen)
    {
    LWORD mux1, mux2, mask;
        
    mux1 = mux_ctl_1.get_shadow();
    mux2 = mux_ctl_2.get_shadow();
        
    if(port & 1)
        mask = 0x3f;
    else
        mask = 0xcf;
        
    mask |= ~cur_muxctl1_hd_mask;
    mux1 &=mask;

    if(port>8)
        mux1 |= ~mask;//Set the bit, otherwise it will be reset

    mux_ctl_1.write(mux1);

    if(!(port & 1)) //If even port, ignore LO
        mux2 &=0xcf;
    else if(gen==RFMP_LOCAL_OSC)//If odd port and using LO, connect it
        {
        mux2 &=0x8f;
        mux2 |= 0x40;            
        }
    else//if odd port and no LO, connnect up AUX
        {
        mux2 &=0xcf;
        mux2 |=0x30;
        }

    mux_ctl_2.write(mux2);
    }Replaced with set_rf_mux_sec (dlr)*/

VOID set_meas_mux(WORD port)
    {
    LWORD temp, mask;
          
    temp = mux_ctl_2.get_shadow();
    mask = 0x30;//Save AUX control bits
    if (cur_head_mask == HEAD_A_MUX_MASK)
        mask |= 0x0a;//Preserve HD B bits
    else
        mask |=0x05;//Preserve HD A bits
    temp &=mask;
    if(port>8 &&  (cur_head_mask == HEAD_A_MUX_MASK))
        temp |=0x5;
    else if(port>8 &&  (cur_head_mask == HEAD_B_MUX_MASK))
        temp |=0x0a;

    if(!(port & 1))//If even port
        temp|=0x80;//Connect LO to even ports

    mux_ctl_2.write(temp);

#ifdef MIGHT_NEED_THIS_LATER
    LWORD  mod_sel;
    temp=if200khz_ctrl.get_shadow();
    temp &= ~cur_head_mask;//preserve other head
    mod_sel= port_tab[port-1].mod_sel;
    if(mod_sel == MODULE_1_SEL)
        temp |= (0x22 & cur_head_mask);
    else if(mod_sel == MODULE_2_SEL)
        temp |= (0x11 & cur_head_mask);
    else if (mod_sel == MODULE_3_SEL)
        temp |= (0x55 & cur_head_mask);

    //If MODULE_0_SEL, temp contains correct setting

    if200khz_ctrl.write(temp);

#endif  // MIGHT_NEED...
    
    }

LWORD conn_port_rf(WORD port,RFMP_GEN_PATH_TYPE gen)
    {
    set_src_output_status( port, FALSE );
    
    //write to module sel register on MUX card so we write to correct
    //RF Module. This must be done before calling rf_module.
    module_sel_reg.write(port_tab[port-1].mod_sel & cur_head_mask);
    //Set up the MUX card to rout the RF through.
    set_rf_mux_pri(port);

    //Then call port module to set up rest of connection.
    //Port Control Module will write to the parallel load register
    //to transfer all registers to output at the same time. Therefore we
    //must have the mux_ctl_1 register set first before we make this call.
    return(port_tab[port-1].rf_mod->conn_chan_to_rf(port_tab[port-1].chan, gen));
                                                       
    }

LWORD conn_port_aux(WORD port, RFMP_GEN_PATH_TYPE gen)
    {
    set_src_output_status( port, FALSE );
    module_sel_reg.write(port_tab[port-1].mod_sel & cur_head_mask);
    set_rf_mux_sec(port);
    return(port_tab[port-1].rf_mod->conn_chan_to_aux(port_tab[port-1].chan,gen));
    }
                                                                 
LWORD conn_port_tt(WORD port, RFMP_GEN_PATH_TYPE rf_gen, RFMP_GEN_PATH_TYPE sec_gen)
    {
    set_src_output_status( port, FALSE );
    module_sel_reg.write(port_tab[port-1].mod_sel & cur_head_mask);
    set_rf_mux_pri(port);
    set_rf_mux_sec(port);
    return(port_tab[port-1].rf_mod->conn_chan_to_tt(port_tab[port-1].chan,rf_gen, sec_gen));
    }
 
VOID conn_port_meas_mux(WORD port)
    {           
    module_sel_reg.write(port_tab[port-1].mod_sel & cur_head_mask);
    set_meas_mux(port);
    }

LWORD conn_port_scalar(WORD port)
    {           
    module_sel_reg.write(port_tab[port-1].mod_sel & cur_head_mask);
    set_meas_mux(port);
    return(port_tab[port-1].rf_mod->conn_chan_to_scalar(port_tab[port-1].chan));
    }

LWORD conn_port_incident(WORD port)
    {
    module_sel_reg.write(port_tab[port-1].mod_sel & cur_head_mask);
    set_meas_mux(port);
    return(port_tab[port-1].rf_mod->conn_chan_to_inc(port_tab[port-1].chan));
    }
LWORD conn_port_reflected(WORD port)
    {
    module_sel_reg.write(port_tab[port-1].mod_sel & cur_head_mask);
    set_meas_mux(port);
    return(port_tab[port-1].rf_mod->conn_chan_to_ref(port_tab[port-1].chan));
    }

LWORD discon_port_rf(WORD port,RFMP_GEN_PATH_TYPE gen)
    {
    LWORD sts=STS_OK;
    WORD mod_sel;
        
    mod_sel =port_tab[port-1].mod_sel & cur_head_mask;
    module_sel_reg.write(mod_sel);
        
    sts=port_tab[port-1].rf_mod->discon_chan_rf(port_tab[port-1].chan,gen);
    if(sts != STS_OK)
        return(sts);

    pa_en.write(pa_en.get_shadow() & ~mod_sel);//Turn off PA if on
    return(sts);
    }
                                                        
        
LWORD discon_port_aux(WORD port,RFMP_GEN_PATH_TYPE gen)
    {
    module_sel_reg.write(port_tab[port-1].mod_sel & cur_head_mask);
    return(port_tab[port-1].rf_mod->discon_chan_aux(port_tab[port-1].chan, gen));
    }
                                                        
        
LWORD discon_port_tt(WORD port,RFMP_GEN_PATH_TYPE rf_gen, RFMP_GEN_PATH_TYPE sec_gen)
    {
    module_sel_reg.write(port_tab[port-1].mod_sel & cur_head_mask);
    return(port_tab[port-1].rf_mod->discon_chan_tt(port_tab[port-1].chan,
                                                    rf_gen, sec_gen));
    }
        
LWORD discon_port_scalar(WORD port)
    {
    module_sel_reg.write(port_tab[port-1].mod_sel & cur_head_mask);
    return(port_tab[port-1].rf_mod->discon_chan_scalar(port_tab[port-1].chan));
   }
        
LWORD discon_port_incident(WORD port)
    {
    module_sel_reg.write(port_tab[port-1].mod_sel & cur_head_mask);
    return(port_tab[port-1].rf_mod->discon_chan_inc(port_tab[port-1].chan));
   }
LWORD discon_port_reflected(WORD port)
    {
    module_sel_reg.write(port_tab[port-1].mod_sel & cur_head_mask);
    return(port_tab[port-1].rf_mod->discon_chan_ref(port_tab[port-1].chan));
   }

        
LWORD reset_port(WORD port){WORD p; p=port; return STS_OK;}

LWORD set_meas_gain ( WORD port, BOOL hi_freq_mix_path,
                      RFMP_MEAS_GAIN_COMPONENT port_path,
                      RFMP_MEAS_GAIN_COMPONENT meas_path,
                      RFMP_MEAS_GAIN_COMPONENT a2_gain,
                      RFMP_MEAS_GAIN_COMPONENT a3_gain)
    {
    LWORD sts = STS_OK;

    module_sel_reg.write(port_tab[port-1].mod_sel & cur_head_mask);        
    sts = port_tab[port-1].rf_mod->set_meas_gain(port_tab[port-1].chan,
                                                 hi_freq_mix_path, port_path, meas_path);
    if(sts == STS_OK)
        sts = port_tab[port-1].rf_mod->set_if_gain(port_tab[port-1].chan, a2_gain, a3_gain);

    return (sts);
    }

LWORD set_meas_gain_wbif_new ( WORD port, BOOL hi_freq_mix_path,
                               RFMP_MEAS_GAIN_COMPONENT port_path,
                               RFMP_MEAS_GAIN_COMPONENT meas_path,
                               RFMP_MEAS_GAIN_COMPONENT a9_gain,
                               RFMP_MEAS_GAIN_COMPONENT a11_gain)
    {
    LWORD sts = STS_OK;

    module_sel_reg.write(port_tab[port-1].mod_sel & cur_head_mask);        
    sts = port_tab[port-1].rf_mod->set_meas_gain(port_tab[port-1].chan,
                                                 hi_freq_mix_path, port_path, meas_path);
    if(sts == STS_OK)
        sts = port_tab[port-1].rf_mod->set_wbif_new_gain(port_tab[port-1].chan, a9_gain, a11_gain);

    return (sts);
    }

LWORD  set_meas_gain_wbif (WORD port, BOOL hi_freq_mix_path,
                           RFMP_MEAS_GAIN_COMPONENT port_path,
                           RFMP_MEAS_GAIN_COMPONENT meas_path,
                           RFMP_MEAS_GAIN_COMPONENT A9_gain)
    {
    LWORD sts = STS_OK;

    module_sel_reg.write(port_tab[port-1].mod_sel & cur_head_mask);
    sts = port_tab[port-1].rf_mod->set_meas_gain(port_tab[port-1].chan,
                                                 hi_freq_mix_path, port_path, meas_path);
    if(sts==STS_OK)
        sts = port_tab[port-1].rf_mod->set_wbif_gain(port_tab[port-1].chan, A9_gain);

    return (sts);
    }
        
LWORD ltx_only_set_wbif_path( WORD port, WORD type )
    {
    LWORD sts;
    sts = port_tab[port-1].rf_mod->ltx_only_set_wbif_path(type);
    return sts;
    }
                
/////////////////////////////////////////////////////////////
//
//  set_src_gain
//       NOTE:
//        If the PA is enabled when this function is called and needs to
//        be turned off, we must turn it off "BEFORE" changing the gain
//        settings in the src_module.
//        If the PA is disabled when this function is called, and needs
//        to be turned on, we must turn it on "AFTER" changing the gain
//        settings in the src_module.               
//

LWORD set_src_gain (WORD port, RFMP_SRC_GAIN_COMPONENT pre,
                                   RFMP_SRC_GAIN_COMPONENT post)
    {
    LWORD temp, sts=STS_OK;
    BOOL pa_state;
    WORD mod_sel;

    mod_sel = port_tab[port-1].mod_sel & cur_head_mask;
        
    temp=pa_en.get_shadow();//get state of PA enables
    if(temp & mod_sel)
        pa_state = TRUE;
    else
        pa_state=FALSE;

    //Ignore pa if post is a POST_AUX.. operation
    if((pa_state == TRUE) && ((post == POST_RF_POS_17_DB) ||
                            (post == POST_RF_NEG_20_DB)))
        pa_en.write(temp & (~mod_sel));//Turn it off
               
    module_sel_reg.write(mod_sel);
        
    sts=port_tab[port-1].rf_mod->set_src_gain(port_tab[port-1].chan,pre,post);
    if(sts != STS_OK)
        return(sts);
         
    if((pa_state == FALSE) && (post == POST_RF_POS_30_DB))
        pa_en.write(temp | mod_sel);
    return(sts);
    }

LWORD set_port_chan_to_src ( WORD port )
    {
    LWORD sts = STS_OK;
    module_sel_reg.write(port_tab[port-1].mod_sel & cur_head_mask);
    sts = port_tab[port-1].rf_mod->set_port_chan_to_src(port_tab[port-1].chan);
    return sts;
    }
        
LWORD set_vector_path ( WORD port, BOOL is_thru )
    {
    LWORD sts = STS_OK;
    module_sel_reg.write(port_tab[port-1].mod_sel & cur_head_mask);
    sts = port_tab[port-1].rf_mod->set_vector_path(port_tab[port-1].chan, is_thru);
    return sts;
    }

LWORD vector_path_to_reflected ( WORD port )
    {
    LWORD sts = STS_OK;
    module_sel_reg.write(port_tab[port-1].mod_sel & cur_head_mask);
    sts = port_tab[port-1].rf_mod->sw_vect_to_refl(port_tab[port-1].chan);
    return sts;
    }

LWORD vector_path_to_incident ( WORD port )
    {
    LWORD sts = STS_OK;
    module_sel_reg.write(port_tab[port-1].mod_sel & cur_head_mask);
    sts = port_tab[port-1].rf_mod->sw_vect_to_inc(port_tab[port-1].chan);
    return sts;
    }

LWORD vector_path_to_off ( WORD port )
    {
    LWORD sts = STS_OK;
    module_sel_reg.write(port_tab[port-1].mod_sel & cur_head_mask);
    sts = port_tab[port-1].rf_mod->sw_vect_to_off(port_tab[port-1].chan);
    return sts;
    }
        
BOOL meas_is_incident( WORD port )
    {
    BOOL is_incident;
    is_incident = port_tab[port-1].rf_mod->meas_chan_is_incident(port_tab[port-1].chan);
    return is_incident;
    }

BOOL meas_is_reflected( WORD port )
    {
    BOOL is_reflected;
    is_reflected = port_tab[port-1].rf_mod->meas_chan_is_reflected(port_tab[port-1].chan);
    return is_reflected;
    }

        
/*-h- LWORD switch_src_port ( WORD from_port, WORD to_port ) 
 * 
 *       from_port - port to switch off
 *       to_port   - port to switch on
 *
 *  Note: This call does not maintain state, so
 *        the user must restore it's state when done
 */
LWORD switch_rf_src_port ( WORD from_port, WORD to_port )
    {
    WORD to_chan   = port_tab[to_port-1].chan;
    WORD from_chan = port_tab[from_port-1].chan;
    
    // Turns off the from-port on the from module
    module_sel_reg.write(port_tab[from_port-1].mod_sel & cur_head_mask);
    port_tab[from_port-1].rf_mod->discon_src_chan_from_port_mod( from_chan );
    
    // Turns on the to-port on the from module
    module_sel_reg.write(port_tab[to_port-1].mod_sel & cur_head_mask);
    set_rf_mux_pri(to_port);
    port_tab[to_port-1].rf_mod->conn_src_chan_to_port_mod( to_chan, RFMP_SRC_RF);
    return STS_OK;
    }

/*-h- LWORD switch_meas_port ( WORD from_port, WORD to_port, BOOL is_scalar_path ) 
 * 
 *       from_port      - port to switch off
 *       to_port        - port to switch on
 *       is_scalar_path - TRUE if this is a scalar path to switch to
 *
 *  Note: This call does not maintain state, so
 *        the user must restore it's state when done
 *
 *  This function:
 *      * Disconnects the "from" measure port from the "from" port card
 *      * Deactivates the measure path on the "from" port card
 *      * Connects the "to" measure port to the "to" port card
 *      * Activates the measure path on the "to" port card
 */
LWORD switch_meas_port ( WORD from_port, WORD to_port, BOOL is_scalar_path )
    {
    LWORD sts = STS_OK;
    WORD to_chan   = port_tab[to_port-1  ].chan;
    WORD from_chan = port_tab[from_port-1].chan;

    // Turns off the from-port on the from module
    module_sel_reg.write(port_tab[from_port-1].mod_sel & cur_head_mask);
    port_tab[from_port-1].rf_mod->discon_meas_module_from_port_mod();
    port_tab[from_port-1].rf_mod->discon_port_module_measure( from_chan );
    

    // Turns on the to-port on the from module
    module_sel_reg.write(port_tab[to_port-1].mod_sel & cur_head_mask);
    set_meas_mux(to_port);
    port_tab[from_port-1].rf_mod->conn_meas_module_to_port_mod( to_chan );
    port_tab[to_port-1].rf_mod->conn_port_module_measure( to_chan, is_scalar_path );

    return sts;
    }

/*-h- VOID print_th_mod_regs (VOID) 
 * 
 *  Prints out a readable status of all the registers in the
 *  testhead modules on the current head on standard out.
 */
VOID print_th_mod_regs (VOID)
    {
    TEXT  buf[256];     // Should be enough
    LWORD buf_len = 256;
    RF_MODULE *mod_array[NUM_RFMP_MODULES] = { &mod0, &mod1, &mod2, &mod3 };
    WORD i;
    WORD to_chan;
    
    printf ( "\nSource Modules:\n" );
    printf ( "Mod %s\n", RFMP_src_mod_header_into_txt_buf ( buf, buf_len ) );
    printf ( "=== %s\n", RFMP_src_mod_underline_into_txt_buf ( buf, buf_len ) );
    for ( i=0; i<NUM_RFMP_MODULES; i++ )
        {
        printf ( "%3d %s\n", i,
                 mod_array[i]->RFMP_src_mod_sts_into_txt_buf_wr(buf, buf_len) );
        }
    
    printf ( "\nMeasure Modules:\n" );
    printf ( "Mod %s\n", RFMP_meas_mod_header_into_txt_buf ( buf, buf_len ) );
    printf ( "=== %s\n", RFMP_meas_mod_underline_into_txt_buf ( buf, buf_len ) );
    for ( i=0; i<NUM_RFMP_MODULES; i++ )
        {
        printf ( "%3d %s\n", i,
                 mod_array[i]->RFMP_meas_mod_sts_into_txt_buf_wr(buf, buf_len) );
        }
    
    printf ( "\nPort Modules:\n" );
    printf ( "Port %s\n", RFMP_port_mod_header_into_txt_buf ( buf, buf_len ) );
    printf ( "==== %s\n", RFMP_port_mod_underline_into_txt_buf ( buf, buf_len ) );
    for ( i=0; i<RFMP_MAX_PORTS; i++ )
        {
        to_chan = port_tab[i].chan;   // Channel of the module, not the portnum
        printf ( "%4d %s\n", i+1,
        port_tab[i].rf_mod->RFMP_port_mod_sts_into_txt_buf_wr(to_chan, buf, buf_len) );
        }
    printf ( "\n" );
    }
        
        
        
LWORD  ltx_only_reg_write_mod( WORD mod, LWORD id, LWORD data, LWORD mask )
    {

    switch(mod)
        {
        case 0:
          module_sel_reg.write(MODULE_0_SEL & cur_head_mask);
         return(mod0.ltx_only_reg_write(id, data, mask));
          break;
        case 1:
          module_sel_reg.write(MODULE_1_SEL & cur_head_mask);     
         return(mod1.ltx_only_reg_write(id, data, mask));
          break;
        case 2:
          module_sel_reg.write(MODULE_2_SEL & cur_head_mask);     
         return(mod2.ltx_only_reg_write(id, data, mask));
          break;
        case 3:
          module_sel_reg.write(MODULE_3_SEL & cur_head_mask);     
         return(mod3.ltx_only_reg_write(id, data, mask));
          break;
        default:
          return RFMP_SW_FAULT;
          break;
        }
    }
        
LWORD  ltx_only_reg_write_mux  (LWORD id, LWORD data, LWORD mask )
    {
    LWORD temp, sts=STS_OK;

    //Need to get_shadow because registers are not read-able
    switch(id)
        {
        case MUX_MODULE_SEL:
          temp = module_sel_reg.get_shadow() & ~mask;
          module_sel_reg.write(temp | (data & mask));
          break;
        case MUX_RF_MUX_CTL_1:
          temp = mux_ctl_1.get_shadow() & ~mask;
          mux_ctl_1.write(temp | (data & mask));
          load_output_regs.write(0x80);
          break;
        case MUX_RF_MUX_CTL_2:
          temp = mux_ctl_2.get_shadow() & ~mask;
          mux_ctl_2.write(temp | (data & mask));
          load_output_regs.write(0x80);
          break;
        case MUX_IF_200KHZ:
          temp = if200khz_ctrl.get_shadow() & ~mask;
          if200khz_ctrl.write(temp | (data & mask));
          break;
        case MUX_POWER_AMP:
          temp = pa_en.get_shadow() & ~mask;
          pa_en.write(temp | (data & mask));
          break;
        case MUX_TEMP_CTL:
          temp = temp_ctrl.get_shadow() & ~mask;
          temp_ctrl.write(temp | (data & mask));
          break;
        case MUX_MODULATION_CTL_1:
          temp = mod_ctrl_1.get_shadow() & ~mask;
          mod_ctrl_1.write(temp | (data & mask));
          break;
        case MUX_MODULATION_CTL_2:
          temp = mod_ctrl_2.get_shadow() & ~mask;
          mod_ctrl_2.write(temp | (data & mask));
          break;
        case MUX_MODULATION_CTL_3:
          temp = mod_ctrl_3.get_shadow() & ~mask;
          mod_ctrl_3.write(temp | (data & mask));
          break;
        case MUX_DAC_1_1:
          temp = dac_1_1.get_shadow() & ~mask;
          dac_1_1.write(temp | (data & mask));
          break;
        case MUX_DAC_1_2:
          temp = dac_1_2.get_shadow() & ~mask;
          dac_1_2.write(temp | (data & mask));
          break;
        case MUX_DAC_2_1:
          temp = dac_2_1.get_shadow() & ~mask;
          dac_2_1.write(temp | (data & mask));
          break;
        case MUX_DAC_2_2:
          temp = dac_2_2.get_shadow() & ~mask;
          dac_2_2.write(temp | (data & mask));
          break;
        default:
          sts_fail ( &sts, __FILE__, __LINE__, RFMP_BAD_REGISTER_NUMBER );
          break;
        }
    return(sts);
    }
LWORD  ltx_only_reg_read_mod (WORD mod, LWORD id, LWORD *val )
    {

    switch(mod)
        {
        case 0:
          module_sel_reg.write(MODULE_0_SEL & cur_head_mask);     
         return(mod0.ltx_only_reg_read(id, val));
          break;
        case 1:
          module_sel_reg.write(MODULE_1_SEL & cur_head_mask);     
         return(mod1.ltx_only_reg_read(id, val));
          break;
        case 2:
          module_sel_reg.write(MODULE_2_SEL & cur_head_mask);     
         return(mod2.ltx_only_reg_read(id, val));
          break;
        case 3:
          module_sel_reg.write(MODULE_3_SEL & cur_head_mask);     
         return(mod3.ltx_only_reg_read(id, val));
          break;
        default:
          return RFMP_SW_FAULT;
          break;
        }
    }

LWORD  ltx_only_reg_read_mux(LWORD id, LWORD *val)
    {
    LWORD sts=STS_OK;

    //Registers are no read-able so need to get shadow
    switch(id)
        {
        case MUX_MODULE_SEL:
          *val = module_sel_reg.get_shadow() & 0x000000ff;
          break;
        case MUX_MODULE_OE:
          sts_fail ( &sts, __FILE__, __LINE__, RFMP_BAD_REGISTER_NUMBER );
          break;
        case MUX_RF_MUX_CTL_1:
          *val = mux_ctl_1.get_shadow() & 0x000000ff;
          break;
        case MUX_RF_MUX_CTL_2:
          *val = mux_ctl_2.get_shadow() & 0x000000ff;
          break;
        case MUX_IF_200KHZ:
          *val = if200khz_ctrl.get_shadow() & 0x000000ff;
          break;
        case MUX_POWER_AMP:
          *val = pa_en.get_shadow() & 0x000000ff;
          break;
        case MUX_TEMP_CTL:
          *val = temp_ctrl.get_shadow() & 0x000000ff;
          break;
        case MUX_MODULATION_CTL_1:
          *val = mod_ctrl_1.get_shadow() & 0x000000ff;
          break;
        case MUX_MODULATION_CTL_2:
          *val = mod_ctrl_2.get_shadow() & 0x000000ff;
          break;
        case MUX_MODULATION_CTL_3:
          *val = mod_ctrl_3.get_shadow() & 0x000000ff;
          break;
        case MUX_DAC_1_1:
          *val = dac_1_1.get_shadow() & 0x000000ff;
          break;
        case MUX_DAC_1_2:
          *val = dac_1_2.get_shadow() & 0x000000ff;
          break;
        case MUX_DAC_2_1:
          *val = dac_2_1.get_shadow() & 0x000000ff;
          break;
        case MUX_DAC_2_2:
          *val = dac_2_2.get_shadow() & 0x000000ff;
          break;
        default:
          sts_fail ( &sts, __FILE__, __LINE__, RFMP_BAD_REGISTER_NUMBER );
          break;
        }
    return(sts);
    }

LWORD set_mod_power_input(RFMP_GEN_PATH_TYPE gen_type, RFMP_MODULATION_POWER_INPUTS power_input)
        {
        LWORD sts=STS_OK;
       
        switch(power_input)
            {
            case POWER_DAC:
                if (gen_type == RFMP_GEN_PATH_1)
                    sts=ltx_only_reg_write_mux (MUX_MODULATION_CTL_2,
                                                MC2_DAC1_GEN1, MC2_GEN1_MASK);
                else if (gen_type == RFMP_GEN_PATH_2)
                    sts=ltx_only_reg_write_mux (MUX_MODULATION_CTL_2,
                                                MC2_DAC2_GEN2, MC2_GEN2_MASK);
                else if (gen_type == RFMP_GEN_PATH_4)
                    sts=ltx_only_reg_write_mux (MUX_MODULATION_CTL_2,
                                                MC2_DAC2_GEN2, MC2_GEN2_MASK);
                else  sts=RFMP_SW_FAULT; 
                break;
            case POWER_CHAN_1:
                if (gen_type == RFMP_GEN_PATH_1)
                    sts=ltx_only_reg_write_mux (MUX_MODULATION_CTL_2,
                                                MC2_AM_1_GEN1, MC2_GEN1_MASK);
                else if (gen_type == RFMP_GEN_PATH_2)
                    sts=ltx_only_reg_write_mux (MUX_MODULATION_CTL_2,
                                                MC2_AM_1_GEN12, MC2_GEN12_MASK);
                else if (gen_type == RFMP_GEN_PATH_4)
                    sts=ltx_only_reg_write_mux (MUX_MODULATION_CTL_2,
                                                MC2_AM_1_GEN12, MC2_GEN12_MASK);
                else  sts=RFMP_SW_FAULT; 
                break;
            case POWER_CHAN_2:
                if      (gen_type == RFMP_GEN_PATH_1)  sts=RFMP_MOD_UNSUPPORTED_CONNECTION;      
                else if (gen_type == RFMP_GEN_PATH_2)
                    sts = ltx_only_reg_write_mux (MUX_MODULATION_CTL_2,
                                                  MC2_AM_2_GEN2, MC2_GEN2_MASK);
                else if (gen_type == RFMP_GEN_PATH_4)
                    sts = ltx_only_reg_write_mux (MUX_MODULATION_CTL_2,
                                                  MC2_AM_2_GEN2, MC2_GEN2_MASK);
                else  sts=RFMP_SW_FAULT;
                break;       
            default:
                sts=RFMP_SW_FAULT;;
                break;
            }
        return (sts);
        }

LWORD reset_all_modulation_input ( VOID )
        { return ( reset_modulation_input( AM_EXT_IQ_PULSE ) ); }
        
LWORD  reset_modulation_input( RFP_MODULATION_TYPES mod_typ )        
    {
    LWORD sts=STS_OK;

    if (mod_typ & IQ_MOD)
        {
        if (STS_OK == sts) sts=ltx_only_reg_write_mux (MUX_MODULATION_CTL_1,
                                                       MC1_TOTAL_RESET, (LWORD)~0 );    
        }

    if (mod_typ & AM_EXTERNAL)
        {
        if (STS_OK == sts) sts=ltx_only_reg_write_mux (MUX_MODULATION_CTL_2,
                                                       MC2_TOTAL_RESET, (LWORD)~0 );    
        }

    if (mod_typ & PULSE_MOD)
        {
        if (STS_OK == sts) sts=ltx_only_reg_write_mux (MUX_MODULATION_CTL_3,
                                                       MC3_TOTAL_RESET, (LWORD)~0 );    
        }
    
    return (sts);
    }

        
LWORD  set_modulation_input (RFMP_GEN_PATH_TYPE gen_type,RFMP_MODULATION_INPUTS mod_input)
    {
    LWORD sts=STS_OK;
   
    if ( mod_input == NO_MOD_INPUT )
        {
        // To reset all registers:
        // set rfmp ltx_internal_use_only register mux 16#a0 to 16#00 with mask of 16#ff
        // set rfmp ltx_internal_use_only register mux 16#a4 to 16#00 with mask of 16#ff
        // set rfmp ltx_internal_use_only register mux 16#a8 to 16#00 with mask of 16#ff
        if (gen_type == NO_ENTRY) // All gens
            {
            if (STS_OK == sts) sts=ltx_only_reg_write_mux (MUX_MODULATION_CTL_1,
                                                           MC1_TOTAL_RESET, (LWORD)~0 );            
            if (STS_OK == sts) sts=ltx_only_reg_write_mux (MUX_MODULATION_CTL_2,
                                                           MC2_TOTAL_RESET, (LWORD)~0 );            
            if (STS_OK == sts) sts=ltx_only_reg_write_mux (MUX_MODULATION_CTL_3,
                                                           MC3_TOTAL_RESET, (LWORD)~0 );            
            }
        }
            
    if ( mod_input & IQ_CHAN_1 )
        {
        if (gen_type == RFMP_GEN_PATH_1)
            {
            if (STS_OK == sts) sts=ltx_only_reg_write_mux (MUX_MODULATION_CTL_1,
                                                           GEN1_IQ_CHAN1, IQ_CHAN1_VIA_GEN1_MASK);
            }
        else if (gen_type == RFMP_GEN_PATH_2)
            {
            if (STS_OK == sts) sts=ltx_only_reg_write_mux (MUX_MODULATION_CTL_1,
                                                           GEN2_IQ_CHAN1, IQ_CHAN1_VIA_GEN2_MASK);
            }
        else if (gen_type == RFMP_GEN_PATH_3) // Supported on 865-2815-01 ONLY!!
            {
            if (STS_OK == sts) sts=ltx_only_reg_write_mux (MUX_MODULATION_CTL_1,
                                                           AUX_IQ_CHAN1_VIA_GEN1, AUX_IQ_CHAN1_VIA_GEN1_MASK);
            }
        else if (gen_type == RFMP_GEN_PATH_4)
            {
            if (STS_OK == sts) sts=RFMP_MOD_UNSUPPORTED_CONNECTION;           
            }
        else if (STS_OK == sts) sts=RFMP_SW_FAULT; 
        }

    if ( mod_input & IQ_CHAN_2 )
        {
        if (gen_type == RFMP_GEN_PATH_1)
            {
            if (STS_OK == sts) sts=RFMP_MOD_UNSUPPORTED_CONNECTION;
            }
        else if (gen_type == RFMP_GEN_PATH_2)
            {
            if (STS_OK == sts) sts=ltx_only_reg_write_mux (MUX_MODULATION_CTL_1,
                                                           GEN2_IQ_CHAN2, IQ_CHAN2_MASK );
            }
        else if (gen_type == RFMP_GEN_PATH_3) // Supported on 865-2815-01 ONLY!!
            {
            if (STS_OK == sts) sts=ltx_only_reg_write_mux (MUX_MODULATION_CTL_1,
                                                           AUX_IQ_CHAN2, AUX_IQ_CHAN2_MASK);
            }
        else if (gen_type == RFMP_GEN_PATH_4)
            {
            if (STS_OK == sts) sts=RFMP_MOD_UNSUPPORTED_CONNECTION;
            }
        else sts=RFMP_SW_FAULT; 
        }

    if ( mod_input & AM_DAC )
        {
        if (gen_type == RFMP_GEN_PATH_1)
            {
            if (STS_OK == sts) sts=ltx_only_reg_write_mux (MUX_MODULATION_CTL_2,
                                                           MC2_DAC1_GEN1, MC2_GEN1_MASK );
            }
        else if (gen_type == RFMP_GEN_PATH_2)
            {
            if (STS_OK == sts) sts=ltx_only_reg_write_mux (MUX_MODULATION_CTL_2,
                                                           MC2_DAC2_GEN2, MC2_GEN2_MASK);
            }
        else if (gen_type == RFMP_GEN_PATH_3) 
            {
            if (STS_OK == sts) sts=RFMP_MOD_UNSUPPORTED_CONNECTION;
            }
        else if (gen_type == RFMP_GEN_PATH_4)
            {
            if (STS_OK == sts) sts=RFMP_MOD_UNSUPPORTED_CONNECTION;
            }
        else if (STS_OK == sts) sts=RFMP_SW_FAULT; 
        }

    if ( mod_input & AM_CHAN_1 )
        {
        if (gen_type == RFMP_GEN_PATH_1)
            {
            if (STS_OK == sts) sts=ltx_only_reg_write_mux (MUX_MODULATION_CTL_2,
                                                           MC2_AM_1_GEN1, MC2_GEN1_MASK);  
            }
        else if (gen_type == RFMP_GEN_PATH_2)
            {
            if (STS_OK == sts) sts=ltx_only_reg_write_mux (MUX_MODULATION_CTL_2,
                                                           MC2_AM_1_GEN12, MC2_GEN12_MASK);
            }
        else if (gen_type == RFMP_GEN_PATH_3) 
            {
            if (STS_OK == sts) sts=RFMP_MOD_UNSUPPORTED_CONNECTION;
            }
         else if (gen_type == RFMP_GEN_PATH_4)
            {
            if (STS_OK == sts) sts=RFMP_MOD_UNSUPPORTED_CONNECTION;
            }
        else if (STS_OK == sts) sts=RFMP_SW_FAULT; 
        }

    if ( mod_input & AM_CHAN_2 )
        {
        if (gen_type == RFMP_GEN_PATH_1)
            {
            if (STS_OK == sts) sts=RFMP_MOD_UNSUPPORTED_CONNECTION;
            }
        else if (gen_type == RFMP_GEN_PATH_2)
            {
            if (STS_OK == sts) sts=ltx_only_reg_write_mux (MUX_MODULATION_CTL_2,
                                                           MC2_AM_2_GEN2, MC2_GEN2_MASK);
            }
        else if (gen_type == RFMP_GEN_PATH_3) 
            {
            if (STS_OK == sts) sts=RFMP_MOD_UNSUPPORTED_CONNECTION;
            }
        else if (gen_type == RFMP_GEN_PATH_4)
            {
            if (STS_OK == sts) sts=RFMP_MOD_UNSUPPORTED_CONNECTION;
            }
        else if (STS_OK == sts) sts=RFMP_SW_FAULT; 
        }
            
    if ( mod_input & PULSE_CHAN_1 )
        {
        if (gen_type == RFMP_GEN_PATH_1)
            {
            if (STS_OK == sts) sts=ltx_only_reg_write_mux (MUX_MODULATION_CTL_3,
                                                           MC3_GEN1_PULSE1_ON, MC3_GEN1_PULSE_MASK);
            }
        else if (gen_type == RFMP_GEN_PATH_2)
            {
            if (STS_OK == sts) sts=ltx_only_reg_write_mux (MUX_MODULATION_CTL_3,
                                                           MC3_GEN2_PULSE1_ON, MC3_GEN2_PULSE_MASK);
            }
        else if (gen_type == RFMP_GEN_PATH_3)
            {
            if (STS_OK == sts) sts=RFMP_MOD_UNSUPPORTED_CONNECTION;
            }
        else if (gen_type == RFMP_GEN_PATH_4)
            {
            if (STS_OK == sts) sts=RFMP_MOD_UNSUPPORTED_CONNECTION;
            }
        else if (STS_OK == sts) sts=RFMP_SW_FAULT; 
        }
            
    if ( mod_input & PULSE_CHAN_2 )
        {
        if (gen_type == RFMP_GEN_PATH_1)
            {
            if (STS_OK == sts) sts=RFMP_MOD_UNSUPPORTED_CONNECTION;
            }
        else if (gen_type == RFMP_GEN_PATH_2)
            {
            if (STS_OK == sts) sts=ltx_only_reg_write_mux (MUX_MODULATION_CTL_3,
                                                           MC3_GEN2_PULSE2_ON, MC3_GEN2_PULSE_MASK);        
            }
        else if (gen_type == RFMP_GEN_PATH_3) 
            {
            if (STS_OK == sts) sts=RFMP_MOD_UNSUPPORTED_CONNECTION;
            }
        else if (gen_type == RFMP_GEN_PATH_4)
            {
            if (STS_OK == sts) sts=RFMP_MOD_UNSUPPORTED_CONNECTION;     
            }
        else if (STS_OK == sts) sts=RFMP_SW_FAULT; 
        }
   
        
    return(sts);
    }
};//End Class TH_MANAGER
#endif



