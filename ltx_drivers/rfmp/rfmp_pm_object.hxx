//////////////////////////////////////////////////////////////////////
//             Copyright 1998, LTX Corporation, Westwood, MA
//
// Author:rjn 
// pm_object.hxx  --  
// 
// 2003-02-28 jvf   SPR LTXun25509 - Added Low Jitter Clock PA syntax
//////////////////////////////////////////////////////////////////////
#ifdef CLASS_DOC
NAME
    PM_OBJECT

BASE CLASS
    RFMP_BASE_OBJECT

DESCRIPTION
    This class serves as the manager for PM connections

METHODS

REVISION HISTORY

    00-08-07    dlr     Created from rfp_pm_object.hxx

#endif // CLASS_DOC

#ifndef PM_OBJECT_HXX
#define PM_OBJECT_HXX


#include "include/rfmp.h"
#include "include/tm_head_util.h"
#include "include/head_util.h"
#include "include/tm_tbox_lib.ph"
#include "include/tm_dbx_lib.ph"
#include "include/tm_macros.h"
#include "rfmp_debug_calls.hxx"
#include "rfmp_util.hxx"



/* RF Reference CLK Control (offset: 4A) */
#define REF_TO_CLK2		0x80
#define ENB_20M_TO_BD_CLK2	0x08
#define ENB_10M_TO_BD_CLK2	0x04
#define ENB_20M_COMP_OUT        0x02
#define ENB_10M_COMP_OUT	0x01
    //#define_REF_ENB_MASK            0x0f
#define REF_CLK_INIT_VAL (REF_TO_CLK2 | ENB_20M_TO_BD_CLK2 | ENB_20M_COMP_OUT)

/* Write /Read Generator Cross Control and GTO Clock PA enable (offset: 4C) */
#define PA_ENABLE(clk)  (1 << clk)

/* Write Check /Read Check,Interrupt Register (offset: 4E) */
#define PM_GPIB_RESET		0x80
#define REF_CONNECTED		0x40	/* diganostic bit */
#define BD_VERSION_MASK		0x70
#define BD_VERSION_SHIFT	0x04

#define	GPIB_CHAN2_INT		0x04
#define GPIB_CHAN1_INT		0x02
#define GPIB_ANY_CHAN_INT	0x01

    
class PM_OBJECT : public RFMP_BASE_OBJECT
    {
private:
    TEXT        *m_obj_name;     /* Object name*/
    LWORD       m_num_st_states; /* Number of stored states*/

    LTX_WORD_REGISTER pm_clk[4];  //
    LTX_WORD_REGISTER aux_clk;
    LTX_WORD_REGISTER ref_clk;
    LTX_WORD_REGISTER cross_clk;
    LTX_WORD_REGISTER chk_clk;
        
      
        

public:
    CONSTRUCTOR PM_OBJECT ( VOID )
        : RFMP_BASE_OBJECT  ()
        {
        }

    ~PM_OBJECT ( VOID ) {}

    VOID init ( TEXT *name, LWORD ss = 0 ) 
        {
        DBX_BEGIN("PM_OBJECT.init");
        
        m_obj_name      = name;
        m_num_st_states =ss;
        
        pm_clk[0].init_class(WR_ACTIVE_STATIC,
                             "pm_clk_0       40", 0, (WORD*) 0xc1800040,0,dbg_rd_reg,dbg_wr_reg);
        pm_clk[1].init_class(WR_ACTIVE_STATIC,
                             "pm_clk_1       42", 0, (WORD*) 0xc1800042,0,dbg_rd_reg,dbg_wr_reg);
        pm_clk[2].init_class(WR_ACTIVE_STATIC,
                             "pm_clk_2       44", 0, (WORD*) 0xc1800044,0,dbg_rd_reg,dbg_wr_reg);
        pm_clk[3].init_class(WR_ACTIVE_STATIC,
                             "pm_clk_3       46", 0, (WORD*) 0xc1800046,0,dbg_rd_reg,dbg_wr_reg);
        aux_clk.init_class(WR_ACTIVE_STATIC,
                             "aux_clk        48", 0, (WORD*) 0xc1800048,0,dbg_rd_reg,dbg_wr_reg);
        ref_clk.init_class(WR_ACTIVE_STATIC,
                             "ref_clk        4a", 0, (WORD*) 0xc180004a,0,dbg_rd_reg,dbg_wr_reg);
        cross_clk.init_class(WR_ACTIVE_STATIC,
                             "cross_clk      4c", 0, (WORD*) 0xc180004c,0,dbg_rd_reg,dbg_wr_reg);
        chk_clk.init_class(WR_ACTIVE_STATIC,
                             "chk_clk        4e", 0, (WORD*) 0xc180004e,0,dbg_rd_reg,dbg_wr_reg);
        DBX_END();

        }
    LWORD store_state   ( LWORD ss )      {LWORD s; s=ss; return STS_OK; }
    LWORD restore_state ( LWORD ss )      {LWORD s; s=ss;  return STS_OK; }
    LWORD activate      ( WORD hd ){WORD h; h=hd; return STS_OK; }
    LWORD deactivate    ( WORD hd ){WORD h; h=hd; return STS_OK; }
    LWORD reinit        ( WORD hd ){WORD h; h=hd;  return STS_OK; }

    VOID init_ref_clk(VOID)
        {ref_clk.write(REF_CLK_INIT_VAL);}

    VOID reset_board(VOID)
        {chk_clk.write(PM_GPIB_RESET);chk_clk.write(0);}

    VOID init_hw       ( VOID )
        {
        reset_board();
        pm_clk[0].write(0);
        pm_clk[1].write(0);
        pm_clk[2].write(0);
        pm_clk[3].write(0);
        aux_clk.write(0);
        init_ref_clk();
        }

    VOID reset_rfmp       ( VOID )
        {
        pm_clk[0].write(0);
        pm_clk[1].write(0);
        pm_clk[2].write(0);
        pm_clk[3].write(0);
        aux_clk.write(0);
        init_ref_clk();
        }
      
        
        
LWORD  ltx_only_reg_write ( LWORD id, LWORD data, LWORD mask )
    {
    LWORD temp, sts=STS_OK;

    switch(id)
        {
        case 0x40:
          temp = pm_clk[0].read() & ~mask;
          pm_clk[0].write(temp | (data & mask));
          break;
        case 0x42:
          temp = pm_clk[1].read() & ~mask;
          pm_clk[1].write(temp | (data & mask));
          break;
        case 0x44:
          temp = pm_clk[2].read() & ~mask;
          pm_clk[2].write(temp | (data & mask));
          break;
        case 0x46:
          temp = pm_clk[3].read() & ~mask;
          pm_clk[3].write(temp | (data & mask));
          break;
        case 0x48:
          temp = aux_clk.read() & ~mask;
          aux_clk.write(temp | (data & mask));
          break;
        case 0x4a:
          temp = ref_clk.read() & ~mask;
          ref_clk.write(temp | (data & mask));
          break;
        case 0x4c:
          temp = cross_clk.read() & ~mask;
          cross_clk.write(temp | (data & mask));
          break;
        case 0x4e:
          temp = chk_clk.read() & ~mask;
          chk_clk.write(temp | (data & mask));
          break;
        default:
          sts_fail ( &sts, __FILE__, __LINE__, RFMP_BAD_REGISTER_NUMBER );
          break;
        }
    return STS_OK;
    }
        
LWORD  ltx_only_reg_read ( LWORD id, LWORD *val )
    {
    LWORD sts=STS_OK;

    switch(id)
        {
        case 0x40:
          *val = pm_clk[0].read() & 0x000000ff;
          break;
        case 0x42:
          *val = pm_clk[1].read() & 0x000000ff;
          break;
        case 0x44:
          *val = pm_clk[2].read() & 0x000000ff;
          break;
        case 0x46:
          *val = pm_clk[3].read() & 0x000000ff;
          break;
        case 0x48:
          *val = aux_clk.read() & 0x000000ff;
          break;
        case 0x4a:
          *val = ref_clk.read() & 0x000000ff;
          break;
        case 0x4c:
          *val = cross_clk.read() & 0x000000ff;
          break;
        case 0x4e:
          *val = chk_clk.read() & 0x000000ff;
          break;
        default:
          sts_fail ( &sts, __FILE__, __LINE__, RFMP_BAD_REGISTER_NUMBER );
          break;
        }
    return STS_OK;
    }
VOID get_status (RFMP_STATUS *s)
    {

    strncpy(s->registers.clk[0].name, pm_clk[0].get_reg_name(),RFMP_MAX_REG_NAME_SIZE -1);
    s->registers.clk[0].val = pm_clk[0].read() & 0x000000ff;
          
    strncpy(s->registers.clk[1].name, pm_clk[1].get_reg_name(),RFMP_MAX_REG_NAME_SIZE -1);
    s->registers.clk[1].val = pm_clk[1].read() & 0x000000ff;
          
    strncpy(s->registers.clk[2].name, pm_clk[2].get_reg_name(),RFMP_MAX_REG_NAME_SIZE -1);
    s->registers.clk[2].val = pm_clk[2].read() & 0x000000ff;
          
    strncpy(s->registers.clk[3].name, pm_clk[3].get_reg_name(),RFMP_MAX_REG_NAME_SIZE -1);
    s->registers.clk[3].val = pm_clk[3].read() & 0x000000ff;
          
    strncpy(s->registers.clk[4].name, aux_clk.get_reg_name(),RFMP_MAX_REG_NAME_SIZE -1);
    s->registers.clk[4].val = aux_clk.read() & 0x000000ff;
          
    strncpy(s->registers.clk[5].name, ref_clk.get_reg_name(),RFMP_MAX_REG_NAME_SIZE -1);
    s->registers.clk[5].val = ref_clk.read() & 0x000000ff;
          
    strncpy(s->registers.clk[6].name, cross_clk.get_reg_name(),RFMP_MAX_REG_NAME_SIZE -1);
    s->registers.clk[6].val = cross_clk.read() & 0x000000ff;
          
    strncpy(s->registers.clk[7].name, chk_clk.get_reg_name(),RFMP_MAX_REG_NAME_SIZE -1);
    s->registers.clk[7].val = chk_clk.read() & 0x000000ff;
    }
};

#endif

