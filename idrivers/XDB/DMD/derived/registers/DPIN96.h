#if !defined(_DMD_DPIN96_H_)
#define _DMD_DPIN96_H_

#include "testerbus/xdb/RegTypes.h"

namespace LTXC {
  namespace DMD_DPIN96 {
    namespace DMD {
      namespace DPIN96_BI { 
     // Begin Module BI
        // Definitions for BI_BI::BI_REV
        constexpr  XDB::REG_ADDR_TYPE BI_REV = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_REV_BI_REV = 0xffffffff;
        constexpr   int BI_REV_BI_REV_OFFSET = 0;
        constexpr   int BI_REV_BI_REV_RESET = 0x0;
        // Definitions for BI_BI::BI_RST
        constexpr  XDB::REG_ADDR_TYPE BI_RST = 0x8;
        constexpr   XDB::REG_MASK_TYPE BI_RST_BI_RST = 0x3fff;
        constexpr   int BI_RST_BI_RST_OFFSET = 0;
        constexpr   int BI_RST_BI_RST_RESET = 0x0;
        // Definitions for BI_BI::BI_LB_CHK
        constexpr  XDB::REG_ADDR_TYPE BI_LB_CHK = 0x38;
        constexpr   XDB::REG_MASK_TYPE BI_LB_CHK_BI_LB_CHK = 0xffffffff;
        constexpr   int BI_LB_CHK_BI_LB_CHK_OFFSET = 0;
        constexpr   int BI_LB_CHK_BI_LB_CHK_RESET = 0x0;
        // Definitions for BI_BI::BI_PAGE
        constexpr  XDB::REG_ADDR_TYPE BI_PAGE = 0x10;
        constexpr   XDB::REG_MASK_TYPE BI_PAGE_BI_PAGE = 0x1f;
        constexpr   int BI_PAGE_BI_PAGE_OFFSET = 0;
        constexpr   int BI_PAGE_BI_PAGE_RESET = 0x0;
        // Definitions for BI_BI::BI_ALRM
        constexpr  XDB::REG_ADDR_TYPE BI_ALRM = 0x98;
        constexpr   XDB::REG_MASK_TYPE BI_ALRM_BI_ALRM = 0x7ffffff;
        constexpr   int BI_ALRM_BI_ALRM_OFFSET = 0;
        constexpr   int BI_ALRM_BI_ALRM_RESET = 0x0;
        // Definitions for BI_BI::BI_T_ALRM_VAL
        constexpr  XDB::REG_ADDR_TYPE BI_T_ALRM_VAL = 0x18;
        constexpr   XDB::REG_MASK_TYPE BI_T_ALRM_VAL_BI_T_ALRM_VAL = 0x3fffff;
        constexpr   int BI_T_ALRM_VAL_BI_T_ALRM_VAL_OFFSET = 0;
        constexpr   int BI_T_ALRM_VAL_BI_T_ALRM_VAL_RESET = 0x0;
        // Definitions for BI_BI::BI_MM_HST_D_BSE
        constexpr  XDB::REG_ADDR_TYPE BI_MM_HST_D_BSE = 0x58;
        constexpr   XDB::REG_MASK_TYPE BI_MM_HST_D_BSE_BI_MM_HST_D_BSE = 0xffff;
        constexpr   int BI_MM_HST_D_BSE_BI_MM_HST_D_BSE_OFFSET = 0;
        constexpr   int BI_MM_HST_D_BSE_BI_MM_HST_D_BSE_RESET = 0x0;
        // Definitions for BI_BI::BI_MM_HST_D_SZ
        constexpr  XDB::REG_ADDR_TYPE BI_MM_HST_D_SZ = 0x60;
        constexpr   XDB::REG_MASK_TYPE BI_MM_HST_D_SZ_BI_MM_HST_D_SZ = 0x7fff;
        constexpr   int BI_MM_HST_D_SZ_BI_MM_HST_D_SZ_OFFSET = 0;
        constexpr   int BI_MM_HST_D_SZ_BI_MM_HST_D_SZ_RESET = 0x0;
        // Definitions for BI_BI::BI_MM_HST_MSG_BSE
        constexpr  XDB::REG_ADDR_TYPE BI_MM_HST_MSG_BSE = 0x68;
        constexpr   XDB::REG_MASK_TYPE BI_MM_HST_MSG_BSE_BI_MM_HST_MSG_BSE = 0xffffffff;
        constexpr   int BI_MM_HST_MSG_BSE_BI_MM_HST_MSG_BSE_OFFSET = 0;
        constexpr   int BI_MM_HST_MSG_BSE_BI_MM_HST_MSG_BSE_RESET = 0x0;
        // Definitions for BI_BI::BI_MM_MOD_CNTL
        constexpr  XDB::REG_ADDR_TYPE BI_MM_MOD_CNTL = 0x78;
        constexpr   XDB::REG_MASK_TYPE BI_MM_MOD_CNTL_BI_MM_MOD_CNTL = 0x3ffff;
        constexpr   int BI_MM_MOD_CNTL_BI_MM_MOD_CNTL_OFFSET = 0;
        constexpr   int BI_MM_MOD_CNTL_BI_MM_MOD_CNTL_RESET = 0x0;
        // Definitions for BI_BI::BI_TRG_ARM
        constexpr  XDB::REG_ADDR_TYPE BI_TRG_ARM = 0xa0;
        constexpr   XDB::REG_MASK_TYPE BI_TRG_ARM_BI_TRG_ARM = 0xff;
        constexpr   int BI_TRG_ARM_BI_TRG_ARM_OFFSET = 0;
        constexpr   int BI_TRG_ARM_BI_TRG_ARM_RESET = 0x0;
        // Definitions for BI_BI::BI_TRG_WR_DLY
        constexpr  XDB::REG_ADDR_TYPE BI_TRG_WR_DLY = 0xe0;
        constexpr   XDB::REG_MASK_TYPE BI_TRG_WR_DLY_BI_TRG_WR_DLY = 0xffff;
        constexpr   int BI_TRG_WR_DLY_BI_TRG_WR_DLY_OFFSET = 0;
        constexpr   int BI_TRG_WR_DLY_BI_TRG_WR_DLY_RESET = 0x0;
        // Definitions for BI_BI::BI_TRG_RD_DLY
        constexpr  XDB::REG_ADDR_TYPE BI_TRG_RD_DLY = 0xe8;
        constexpr   XDB::REG_MASK_TYPE BI_TRG_RD_DLY_BI_TRG_RD_DLY = 0xffff;
        constexpr   int BI_TRG_RD_DLY_BI_TRG_RD_DLY_OFFSET = 0;
        constexpr   int BI_TRG_RD_DLY_BI_TRG_RD_DLY_RESET = 0x0;
        // Definitions for BI_BI::BI_TRG_DLY
        constexpr  XDB::REG_ADDR_TYPE BI_TRG_DLY = 0xf0;
        constexpr   XDB::REG_MASK_TYPE BI_TRG_DLY_BI_TRG_DLY = 0xffff;
        constexpr   int BI_TRG_DLY_BI_TRG_DLY_OFFSET = 0;
        constexpr   int BI_TRG_DLY_BI_TRG_DLY_RESET = 0x0;
        // Definitions for BI_BI::BI_TRG_RATE
        constexpr  XDB::REG_ADDR_TYPE BI_TRG_RATE = 0xf8;
        constexpr   XDB::REG_MASK_TYPE BI_TRG_RATE_BI_TRG_RATE = 0xff;
        constexpr   int BI_TRG_RATE_BI_TRG_RATE_OFFSET = 0;
        constexpr   int BI_TRG_RATE_BI_TRG_RATE_RESET = 0x0;
        // Definitions for BI_BI::BI_TRG_DAT
        constexpr  XDB::REG_ADDR_TYPE BI_TRG_DAT = 0x400;
        constexpr   XDB::REG_MASK_TYPE BI_TRG_DAT_BI_TRG_DAT = 0xffffffff;
        constexpr   int BI_TRG_DAT_BI_TRG_DAT_OFFSET = 0;
        constexpr   int BI_TRG_DAT_BI_TRG_DAT_RESET = 0x0;
        // Definitions for BI_BI::BI_TRG_ADD
        constexpr  XDB::REG_ADDR_TYPE BI_TRG_ADD = 0x800;
        constexpr   XDB::REG_MASK_TYPE BI_TRG_ADD_BI_TRG_ADD = 0xffffffff;
        constexpr   int BI_TRG_ADD_BI_TRG_ADD_OFFSET = 0;
        constexpr   int BI_TRG_ADD_BI_TRG_ADD_RESET = 0x0;
        // Definitions for BI_BI::BI_FF_DPTH
        constexpr  XDB::REG_ADDR_TYPE BI_FF_DPTH = 0x100;
        constexpr   XDB::REG_MASK_TYPE BI_FF_DPTH_BI_FF_DPTH = 0x1ff;
        constexpr   int BI_FF_DPTH_BI_FF_DPTH_OFFSET = 0;
        constexpr   int BI_FF_DPTH_BI_FF_DPTH_RESET = 0x0;
        // Definitions for BI_BI::BI_BRST_STRT
        constexpr  XDB::REG_ADDR_TYPE BI_BRST_STRT = 0x108;
        constexpr   XDB::REG_MASK_TYPE BI_BRST_STRT_BI_BRST_STRT = 0x7fffff;
        constexpr   int BI_BRST_STRT_BI_BRST_STRT_OFFSET = 0;
        constexpr   int BI_BRST_STRT_BI_BRST_STRT_RESET = 0x0;
        // Definitions for BI_BI::BI_BRST_CNT_RQST
        constexpr  XDB::REG_ADDR_TYPE BI_BRST_CNT_RQST = 0x110;
        constexpr   XDB::REG_MASK_TYPE BI_BRST_CNT_RQST_BI_BRST_CNT_RQST = 0xfffff;
        constexpr   int BI_BRST_CNT_RQST_BI_BRST_CNT_RQST_OFFSET = 0;
        constexpr   int BI_BRST_CNT_RQST_BI_BRST_CNT_RQST_RESET = 0x0;
        // Definitions for BI_BI::BI_BRST_CNT_CMPLT
        constexpr  XDB::REG_ADDR_TYPE BI_BRST_CNT_CMPLT = 0x118;
        constexpr   XDB::REG_MASK_TYPE BI_BRST_CNT_CMPLT_BI_BRST_CNT_CMPLT = 0x1;
        constexpr   int BI_BRST_CNT_CMPLT_BI_BRST_CNT_CMPLT_OFFSET = 0;
        constexpr   int BI_BRST_CNT_CMPLT_BI_BRST_CNT_CMPLT_RESET = 0x0;
        // Definitions for BI_BI::BI_BRST_RD_MOD
        constexpr  XDB::REG_ADDR_TYPE BI_BRST_RD_MOD = 0x120;
        constexpr   XDB::REG_MASK_TYPE BI_BRST_RD_MOD_BI_BRST_RD_MOD = 0x3;
        constexpr   int BI_BRST_RD_MOD_BI_BRST_RD_MOD_OFFSET = 0;
        constexpr   int BI_BRST_RD_MOD_BI_BRST_RD_MOD_RESET = 0x0;
        // Definitions for BI_BI::BI_PE_CNT_RD
        constexpr  XDB::REG_ADDR_TYPE BI_PE_CNT_RD = 0x128;
        constexpr   XDB::REG_MASK_TYPE BI_PE_CNT_RD_BI_PE_CNT_RD = 0xffffffff;
        constexpr   int BI_PE_CNT_RD_BI_PE_CNT_RD_OFFSET = 0;
        constexpr   int BI_PE_CNT_RD_BI_PE_CNT_RD_RESET = 0x0;
        // Definitions for BI_BI::BI_CAL_BUS_RLY
        constexpr  XDB::REG_ADDR_TYPE BI_CAL_BUS_RLY = 0x130;
        constexpr   XDB::REG_MASK_TYPE BI_CAL_BUS_RLY_BI_CAL_BUS_RLY = 0x1;
        constexpr   int BI_CAL_BUS_RLY_BI_CAL_BUS_RLY_OFFSET = 0;
        constexpr   int BI_CAL_BUS_RLY_BI_CAL_BUS_RLY_RESET = 0x0;
        // Definitions for BI_BI::BI_SCOP_MUX_A
        constexpr  XDB::REG_ADDR_TYPE BI_SCOP_MUX_A = 0x138;
        constexpr   XDB::REG_MASK_TYPE BI_SCOP_MUX_A_BI_SCOP_MUX_A = 0x3f;
        constexpr   int BI_SCOP_MUX_A_BI_SCOP_MUX_A_OFFSET = 0;
        constexpr   int BI_SCOP_MUX_A_BI_SCOP_MUX_A_RESET = 0x0;
        // Definitions for BI_BI::BI_SCOP_MUX_B
        constexpr  XDB::REG_ADDR_TYPE BI_SCOP_MUX_B = 0x140;
        constexpr   XDB::REG_MASK_TYPE BI_SCOP_MUX_B_BI_SCOP_MUX_B = 0x3f;
        constexpr   int BI_SCOP_MUX_B_BI_SCOP_MUX_B_OFFSET = 0;
        constexpr   int BI_SCOP_MUX_B_BI_SCOP_MUX_B_RESET = 0x0;
        // Definitions for BI_BI::BI_TRG_BKPL
        constexpr  XDB::REG_ADDR_TYPE BI_TRG_BKPL = 0x148;
        constexpr   XDB::REG_MASK_TYPE BI_TRG_BKPL_BI_TRG_BKPL = 0x1fffff;
        constexpr   int BI_TRG_BKPL_BI_TRG_BKPL_OFFSET = 0;
        constexpr   int BI_TRG_BKPL_BI_TRG_BKPL_RESET = 0x0;
        // Definitions for BI_BI::BI_FF_BUF_DPTH
        constexpr  XDB::REG_ADDR_TYPE BI_FF_BUF_DPTH = 0x150;
        constexpr   XDB::REG_MASK_TYPE BI_FF_BUF_DPTH_BI_FF_BUF_DPTH = 0xffff;
        constexpr   int BI_FF_BUF_DPTH_BI_FF_BUF_DPTH_OFFSET = 0;
        constexpr   int BI_FF_BUF_DPTH_BI_FF_BUF_DPTH_RESET = 0x0;
        // Definitions for BI_BI::BI_MOD_REV
        constexpr  XDB::REG_ADDR_TYPE BI_MOD_REV = 0x158;
        constexpr   XDB::REG_MASK_TYPE BI_MOD_REV_BI_MOD_REV = 0xffffffff;
        constexpr   int BI_MOD_REV_BI_MOD_REV_OFFSET = 0;
        constexpr   int BI_MOD_REV_BI_MOD_REV_RESET = 0x0;
        // Definitions for BI_BI::BI_CUR_IFIFO_DTA
        constexpr  XDB::REG_ADDR_TYPE BI_CUR_IFIFO_DTA = 0x160;
        constexpr   XDB::REG_MASK_TYPE BI_CUR_IFIFO_DTA_BI_CUR_IFIFO_DTA = 0xffffffff;
        constexpr   int BI_CUR_IFIFO_DTA_BI_CUR_IFIFO_DTA_OFFSET = 0;
        constexpr   int BI_CUR_IFIFO_DTA_BI_CUR_IFIFO_DTA_RESET = 0x0;
        // Definitions for BI_BI::BI_CUR_IFIFO_CNT
        constexpr  XDB::REG_ADDR_TYPE BI_CUR_IFIFO_CNT = 0x168;
        constexpr   XDB::REG_MASK_TYPE BI_CUR_IFIFO_CNT_BI_CUR_IFIFO_CNT = 0xffffffff;
        constexpr   int BI_CUR_IFIFO_CNT_BI_CUR_IFIFO_CNT_OFFSET = 0;
        constexpr   int BI_CUR_IFIFO_CNT_BI_CUR_IFIFO_CNT_RESET = 0x0;
        // Definitions for BI_BI::BI_CUR_IFIFO_STAT
        constexpr  XDB::REG_ADDR_TYPE BI_CUR_IFIFO_STAT = 0x170;
        constexpr   XDB::REG_MASK_TYPE BI_CUR_IFIFO_STAT_BI_CUR_IFIFO_STAT = 0xffff;
        constexpr   int BI_CUR_IFIFO_STAT_BI_CUR_IFIFO_STAT_OFFSET = 0;
        constexpr   int BI_CUR_IFIFO_STAT_BI_CUR_IFIFO_STAT_RESET = 0x0;
        // Definitions for BI_BI::BI_MM_RD_ST_ADD
        constexpr  XDB::REG_ADDR_TYPE BI_MM_RD_ST_ADD = 0x178;
        constexpr   XDB::REG_MASK_TYPE BI_MM_RD_ST_ADD_BI_MM_RD_ST_ADD = 0x3fffffff;
        constexpr   int BI_MM_RD_ST_ADD_BI_MM_RD_ST_ADD_OFFSET = 0;
        constexpr   int BI_MM_RD_ST_ADD_BI_MM_RD_ST_ADD_RESET = 0x0;
        // Definitions for BI_BI::BI_MM_RD_SP_ADD
        constexpr  XDB::REG_ADDR_TYPE BI_MM_RD_SP_ADD = 0x180;
        constexpr   XDB::REG_MASK_TYPE BI_MM_RD_SP_ADD_BI_MM_RD_SP_ADD = 0x1fffff;
        constexpr   int BI_MM_RD_SP_ADD_BI_MM_RD_SP_ADD_OFFSET = 0;
        constexpr   int BI_MM_RD_SP_ADD_BI_MM_RD_SP_ADD_RESET = 0x0;
        // Definitions for BI_BI::BI_MM_RD_ID
        constexpr  XDB::REG_ADDR_TYPE BI_MM_RD_ID = 0x188;
        constexpr   XDB::REG_MASK_TYPE BI_MM_RD_ID_BI_MM_RD_ID = 0xffffffff;
        constexpr   int BI_MM_RD_ID_BI_MM_RD_ID_OFFSET = 0;
        constexpr   int BI_MM_RD_ID_BI_MM_RD_ID_RESET = 0x0;
        // Definitions for BI_BI::BI_DPIN96_ID
        constexpr  XDB::REG_ADDR_TYPE BI_DPIN96_ID = 0x190;
        constexpr   XDB::REG_MASK_TYPE BI_DPIN96_ID_BI_DPIN96_ID = 0xffffffff;
        constexpr   int BI_DPIN96_ID_BI_DPIN96_ID_OFFSET = 0;
        constexpr   int BI_DPIN96_ID_BI_DPIN96_ID_RESET = 0x0;
        // Definitions for BI_BI::BI_DPIN96_FAIL_STAT
        constexpr  XDB::REG_ADDR_TYPE BI_DPIN96_FAIL_STAT = 0x198;
        constexpr   XDB::REG_MASK_TYPE BI_DPIN96_FAIL_STAT_BI_DPIN96_FAIL_STAT = 0x1ffff;
        constexpr   int BI_DPIN96_FAIL_STAT_BI_DPIN96_FAIL_STAT_OFFSET = 0;
        constexpr   int BI_DPIN96_FAIL_STAT_BI_DPIN96_FAIL_STAT_RESET = 0x0;
        // Definitions for BI_BI::BI_FAIL_OUT_TMR
        constexpr  XDB::REG_ADDR_TYPE BI_FAIL_OUT_TMR = 0x1a4;
        constexpr   XDB::REG_MASK_TYPE BI_FAIL_OUT_TMR_BI_FAIL_OUT_TMR = 0xffff;
        constexpr   int BI_FAIL_OUT_TMR_BI_FAIL_OUT_TMR_OFFSET = 0;
        constexpr   int BI_FAIL_OUT_TMR_BI_FAIL_OUT_TMR_RESET = 0x0;
        // Definitions for BI_BI::BI_FAIL_IN_TMR
        constexpr  XDB::REG_ADDR_TYPE BI_FAIL_IN_TMR = 0x1a8;
        constexpr   XDB::REG_MASK_TYPE BI_FAIL_IN_TMR_BI_FAIL_IN_TMR = 0xffff;
        constexpr   int BI_FAIL_IN_TMR_BI_FAIL_IN_TMR_OFFSET = 0;
        constexpr   int BI_FAIL_IN_TMR_BI_FAIL_IN_TMR_RESET = 0x0;
        // Definitions for BI_BI::BI_LB_CHK_LTCH
        constexpr  XDB::REG_ADDR_TYPE BI_LB_CHK_LTCH = 0x40;
        constexpr   XDB::REG_MASK_TYPE BI_LB_CHK_LTCH_BI_LB_CHK_LTCH = 0x7fffff;
        constexpr   int BI_LB_CHK_LTCH_BI_LB_CHK_LTCH_OFFSET = 0;
        constexpr   int BI_LB_CHK_LTCH_BI_LB_CHK_LTCH_RESET = 0x0;
        // Definitions for BI_BI::BI_PWR_CTRL
        constexpr  XDB::REG_ADDR_TYPE BI_PWR_CTRL = 0x48;
        constexpr   XDB::REG_MASK_TYPE BI_PWR_CTRL_BI_PWR_CTRL = 0x7ffffff;
        constexpr   int BI_PWR_CTRL_BI_PWR_CTRL_OFFSET = 0;
        constexpr   int BI_PWR_CTRL_BI_PWR_CTRL_RESET = 0x0;
        // Definitions for BI_BI::BI_COMP_TRIG_ENA
        constexpr  XDB::REG_ADDR_TYPE BI_COMP_TRIG_ENA = 0xc0;
        constexpr   XDB::REG_MASK_TYPE BI_COMP_TRIG_ENA_BI_COMP_TRIG_ENA = 0xff;
        constexpr   int BI_COMP_TRIG_ENA_BI_COMP_TRIG_ENA_OFFSET = 0;
        constexpr   int BI_COMP_TRIG_ENA_BI_COMP_TRIG_ENA_RESET = 0x0;
        // Definitions for BI_BI::BI_FW_REV
        constexpr  XDB::REG_ADDR_TYPE BI_FW_REV = 0x4;
        constexpr   XDB::REG_MASK_TYPE BI_FW_REV_BI_FW_REV = 0xffffff;
        constexpr   int BI_FW_REV_BI_FW_REV_OFFSET = 0;
        constexpr   int BI_FW_REV_BI_FW_REV_RESET = 0x0;
        // Definitions for BI_BI::BI_MASTER_PHYS_ADDR
        constexpr  XDB::REG_ADDR_TYPE BI_MASTER_PHYS_ADDR = 0x1c0;
        constexpr   XDB::REG_MASK_TYPE BI_MASTER_PHYS_ADDR_BI_MASTER_PHYS_ADDR = 0xffffff80;
        constexpr   int BI_MASTER_PHYS_ADDR_BI_MASTER_PHYS_ADDR_OFFSET = 7;
        constexpr   int BI_MASTER_PHYS_ADDR_BI_MASTER_PHYS_ADDR_RESET = 0x0;
        // Definitions for BI_BI::BI_MASTER_CURR_ADDR
        constexpr  XDB::REG_ADDR_TYPE BI_MASTER_CURR_ADDR = 0x1c4;
        constexpr   XDB::REG_MASK_TYPE BI_MASTER_CURR_ADDR_BI_MASTER_CURR_ADDR = 0xffffff80;
        constexpr   int BI_MASTER_CURR_ADDR_BI_MASTER_CURR_ADDR_OFFSET = 7;
        constexpr   int BI_MASTER_CURR_ADDR_BI_MASTER_CURR_ADDR_RESET = 0x0;
        // Definitions for BI_BI::BI_MASTER_MODE_CSR0
        constexpr  XDB::REG_ADDR_TYPE BI_MASTER_MODE_CSR0 = 0x1c8;
        constexpr   XDB::REG_MASK_TYPE BI_MASTER_MODE_CSR0_BI_MASTER_MODE_CSR0 = 0x7ffff;
        constexpr   int BI_MASTER_MODE_CSR0_BI_MASTER_MODE_CSR0_OFFSET = 0;
        constexpr   int BI_MASTER_MODE_CSR0_BI_MASTER_MODE_CSR0_RESET = 0x0;
        // Definitions for BI_BI::BI_MASTER_CRC32
        constexpr  XDB::REG_ADDR_TYPE BI_MASTER_CRC32 = 0x1cc;
        constexpr   XDB::REG_MASK_TYPE BI_MASTER_CRC32_BI_MASTER_CRC32 = 0xffffffff;
        constexpr   int BI_MASTER_CRC32_BI_MASTER_CRC32_OFFSET = 0;
        constexpr   int BI_MASTER_CRC32_BI_MASTER_CRC32_RESET = 0x0;
        // Definitions for BI_BI::BI_DMA_BURST_COUNT
        constexpr  XDB::REG_ADDR_TYPE BI_DMA_BURST_COUNT = 0x1f0;
        constexpr   XDB::REG_MASK_TYPE BI_DMA_BURST_COUNT_BI_DMA_BURST_COUNT = 0xffffc;
        constexpr   int BI_DMA_BURST_COUNT_BI_DMA_BURST_COUNT_OFFSET = 2;
        constexpr   int BI_DMA_BURST_COUNT_BI_DMA_BURST_COUNT_RESET = 0x0;
        // Definitions for BI_BI::BI_JTAG_CSR
        constexpr  XDB::REG_ADDR_TYPE BI_JTAG_CSR = 0x1e0;
        constexpr   XDB::REG_MASK_TYPE BI_JTAG_CSR_BI_JTAG_CSR = 0x1ff;
        constexpr   int BI_JTAG_CSR_BI_JTAG_CSR_OFFSET = 0;
        constexpr   int BI_JTAG_CSR_BI_JTAG_CSR_RESET = 0x0;
        // Definitions for BI_BI::BI_COUNT_WRITE_CYCLE
        constexpr  XDB::REG_ADDR_TYPE BI_COUNT_WRITE_CYCLE = 0x200;
        constexpr   XDB::REG_MASK_TYPE BI_COUNT_WRITE_CYCLE_BI_COUNT_WRITE_CYCLE = 0xffffffff;
        constexpr   int BI_COUNT_WRITE_CYCLE_BI_COUNT_WRITE_CYCLE_OFFSET = 0;
        constexpr   int BI_COUNT_WRITE_CYCLE_BI_COUNT_WRITE_CYCLE_RESET = 0x0;
        // Definitions for BI_BI::BI_COUNT_READ_CYCLE
        constexpr  XDB::REG_ADDR_TYPE BI_COUNT_READ_CYCLE = 0x204;
        constexpr   XDB::REG_MASK_TYPE BI_COUNT_READ_CYCLE_BI_COUNT_READ_CYCLE = 0xffffffff;
        constexpr   int BI_COUNT_READ_CYCLE_BI_COUNT_READ_CYCLE_OFFSET = 0;
        constexpr   int BI_COUNT_READ_CYCLE_BI_COUNT_READ_CYCLE_RESET = 0x0;
        // Definitions for BI_BI::BI_COUNT_TIMEOUT_RD_ACC
        constexpr  XDB::REG_ADDR_TYPE BI_COUNT_TIMEOUT_RD_ACC = 0x210;
        constexpr   XDB::REG_MASK_TYPE BI_COUNT_TIMEOUT_RD_ACC_BI_COUNT_TIMEOUT_RD_ACC = 0xffff;
        constexpr   int BI_COUNT_TIMEOUT_RD_ACC_BI_COUNT_TIMEOUT_RD_ACC_OFFSET = 0;
        constexpr   int BI_COUNT_TIMEOUT_RD_ACC_BI_COUNT_TIMEOUT_RD_ACC_RESET = 0x0;
        // Definitions for BI_BI::BI_COUNT_TIMEOUT_RD_VAL
        constexpr  XDB::REG_ADDR_TYPE BI_COUNT_TIMEOUT_RD_VAL = 0x214;
        constexpr   XDB::REG_MASK_TYPE BI_COUNT_TIMEOUT_RD_VAL_BI_COUNT_TIMEOUT_RD_VAL = 0xffff;
        constexpr   int BI_COUNT_TIMEOUT_RD_VAL_BI_COUNT_TIMEOUT_RD_VAL_OFFSET = 0;
        constexpr   int BI_COUNT_TIMEOUT_RD_VAL_BI_COUNT_TIMEOUT_RD_VAL_RESET = 0x0;
        // Definitions for BI_BI::BI_COUNT_TIMEOUT_WR_RDY
        constexpr  XDB::REG_ADDR_TYPE BI_COUNT_TIMEOUT_WR_RDY = 0x218;
        constexpr   XDB::REG_MASK_TYPE BI_COUNT_TIMEOUT_WR_RDY_BI_COUNT_TIMEOUT_WR_RDY = 0xffff;
        constexpr   int BI_COUNT_TIMEOUT_WR_RDY_BI_COUNT_TIMEOUT_WR_RDY_OFFSET = 0;
        constexpr   int BI_COUNT_TIMEOUT_WR_RDY_BI_COUNT_TIMEOUT_WR_RDY_RESET = 0x0;
        // Definitions for BI_BI::BI_XLATE_BASE0
        constexpr  XDB::REG_ADDR_TYPE BI_XLATE_BASE0 = 0x1000;
        constexpr   XDB::REG_MASK_TYPE BI_XLATE_BASE0_BI_XLATE_BASE0 = 0xffffff;
        constexpr   int BI_XLATE_BASE0_BI_XLATE_BASE0_OFFSET = 0;
        constexpr   int BI_XLATE_BASE0_BI_XLATE_BASE0_RESET = 0x0;
        // Definitions for BI_BI::BI_XLATE_BASE1
        constexpr  XDB::REG_ADDR_TYPE BI_XLATE_BASE1 = 0x1004;
        constexpr   XDB::REG_MASK_TYPE BI_XLATE_BASE1_BI_XLATE_BASE1 = 0xffffff;
        constexpr   int BI_XLATE_BASE1_BI_XLATE_BASE1_OFFSET = 0;
        constexpr   int BI_XLATE_BASE1_BI_XLATE_BASE1_RESET = 0x0;
        // Definitions for BI_BI::BI_XLATE_BASE2
        constexpr  XDB::REG_ADDR_TYPE BI_XLATE_BASE2 = 0x1008;
        constexpr   XDB::REG_MASK_TYPE BI_XLATE_BASE2_BI_XLATE_BASE2 = 0xffffff;
        constexpr   int BI_XLATE_BASE2_BI_XLATE_BASE2_OFFSET = 0;
        constexpr   int BI_XLATE_BASE2_BI_XLATE_BASE2_RESET = 0x0;
        // Definitions for BI_BI::BI_XLATE_BASE3
        constexpr  XDB::REG_ADDR_TYPE BI_XLATE_BASE3 = 0x100c;
        constexpr   XDB::REG_MASK_TYPE BI_XLATE_BASE3_BI_XLATE_BASE3 = 0xffffff;
        constexpr   int BI_XLATE_BASE3_BI_XLATE_BASE3_OFFSET = 0;
        constexpr   int BI_XLATE_BASE3_BI_XLATE_BASE3_RESET = 0x0;
        // Definitions for BI_BI::BI_XLATE_BASE4
        constexpr  XDB::REG_ADDR_TYPE BI_XLATE_BASE4 = 0x1010;
        constexpr   XDB::REG_MASK_TYPE BI_XLATE_BASE4_BI_XLATE_BASE4 = 0xffffff;
        constexpr   int BI_XLATE_BASE4_BI_XLATE_BASE4_OFFSET = 0;
        constexpr   int BI_XLATE_BASE4_BI_XLATE_BASE4_RESET = 0x0;
        // Definitions for BI_BI::BI_XLATE_BASE5
        constexpr  XDB::REG_ADDR_TYPE BI_XLATE_BASE5 = 0x1014;
        constexpr   XDB::REG_MASK_TYPE BI_XLATE_BASE5_BI_XLATE_BASE5 = 0xffffff;
        constexpr   int BI_XLATE_BASE5_BI_XLATE_BASE5_OFFSET = 0;
        constexpr   int BI_XLATE_BASE5_BI_XLATE_BASE5_RESET = 0x0;
        // Definitions for BI_BI::BI_XLATE_BASE6
        constexpr  XDB::REG_ADDR_TYPE BI_XLATE_BASE6 = 0x1018;
        constexpr   XDB::REG_MASK_TYPE BI_XLATE_BASE6_BI_XLATE_BASE6 = 0xffffff;
        constexpr   int BI_XLATE_BASE6_BI_XLATE_BASE6_OFFSET = 0;
        constexpr   int BI_XLATE_BASE6_BI_XLATE_BASE6_RESET = 0x0;
        // Definitions for BI_BI::BI_XLATE_BASE7
        constexpr  XDB::REG_ADDR_TYPE BI_XLATE_BASE7 = 0x101c;
        constexpr   XDB::REG_MASK_TYPE BI_XLATE_BASE7_BI_XLATE_BASE7 = 0xffffff;
        constexpr   int BI_XLATE_BASE7_BI_XLATE_BASE7_OFFSET = 0;
        constexpr   int BI_XLATE_BASE7_BI_XLATE_BASE7_RESET = 0x0;
        // Definitions for BI_BI::BI_XLATE_BASE8
        constexpr  XDB::REG_ADDR_TYPE BI_XLATE_BASE8 = 0x1020;
        constexpr   XDB::REG_MASK_TYPE BI_XLATE_BASE8_BI_XLATE_BASE8 = 0xffffff;
        constexpr   int BI_XLATE_BASE8_BI_XLATE_BASE8_OFFSET = 0;
        constexpr   int BI_XLATE_BASE8_BI_XLATE_BASE8_RESET = 0x0;
        // Definitions for BI_BI::BI_XLATE_BASE9
        constexpr  XDB::REG_ADDR_TYPE BI_XLATE_BASE9 = 0x1024;
        constexpr   XDB::REG_MASK_TYPE BI_XLATE_BASE9_BI_XLATE_BASE9 = 0xffffff;
        constexpr   int BI_XLATE_BASE9_BI_XLATE_BASE9_OFFSET = 0;
        constexpr   int BI_XLATE_BASE9_BI_XLATE_BASE9_RESET = 0x0;
        // Definitions for BI_BI::BI_XLATE_BASE10
        constexpr  XDB::REG_ADDR_TYPE BI_XLATE_BASE10 = 0x1028;
        constexpr   XDB::REG_MASK_TYPE BI_XLATE_BASE10_BI_XLATE_BASE10 = 0xffffff;
        constexpr   int BI_XLATE_BASE10_BI_XLATE_BASE10_OFFSET = 0;
        constexpr   int BI_XLATE_BASE10_BI_XLATE_BASE10_RESET = 0x0;
        // Definitions for BI_BI::BI_XLATE_BASE11
        constexpr  XDB::REG_ADDR_TYPE BI_XLATE_BASE11 = 0x102c;
        constexpr   XDB::REG_MASK_TYPE BI_XLATE_BASE11_BI_XLATE_BASE11 = 0xffffff;
        constexpr   int BI_XLATE_BASE11_BI_XLATE_BASE11_OFFSET = 0;
        constexpr   int BI_XLATE_BASE11_BI_XLATE_BASE11_RESET = 0x0;
        // Definitions for BI_BI::BI_XLATE_MASK0
        constexpr  XDB::REG_ADDR_TYPE BI_XLATE_MASK0 = 0x1100;
        constexpr   XDB::REG_MASK_TYPE BI_XLATE_MASK0_BI_XLATE_MASK0 = 0xffffff;
        constexpr   int BI_XLATE_MASK0_BI_XLATE_MASK0_OFFSET = 0;
        constexpr   int BI_XLATE_MASK0_BI_XLATE_MASK0_RESET = 0x0;
        // Definitions for BI_BI::BI_XLATE_MASK1
        constexpr  XDB::REG_ADDR_TYPE BI_XLATE_MASK1 = 0x1104;
        constexpr   XDB::REG_MASK_TYPE BI_XLATE_MASK1_BI_XLATE_MASK1 = 0xffffff;
        constexpr   int BI_XLATE_MASK1_BI_XLATE_MASK1_OFFSET = 0;
        constexpr   int BI_XLATE_MASK1_BI_XLATE_MASK1_RESET = 0x0;
        // Definitions for BI_BI::BI_XLATE_MASK2
        constexpr  XDB::REG_ADDR_TYPE BI_XLATE_MASK2 = 0x1108;
        constexpr   XDB::REG_MASK_TYPE BI_XLATE_MASK2_BI_XLATE_MASK2 = 0xffffff;
        constexpr   int BI_XLATE_MASK2_BI_XLATE_MASK2_OFFSET = 0;
        constexpr   int BI_XLATE_MASK2_BI_XLATE_MASK2_RESET = 0x0;
        // Definitions for BI_BI::BI_XLATE_MASK3
        constexpr  XDB::REG_ADDR_TYPE BI_XLATE_MASK3 = 0x110c;
        constexpr   XDB::REG_MASK_TYPE BI_XLATE_MASK3_BI_XLATE_MASK3 = 0xffffff;
        constexpr   int BI_XLATE_MASK3_BI_XLATE_MASK3_OFFSET = 0;
        constexpr   int BI_XLATE_MASK3_BI_XLATE_MASK3_RESET = 0x0;
        // Definitions for BI_BI::BI_XLATE_MASK4
        constexpr  XDB::REG_ADDR_TYPE BI_XLATE_MASK4 = 0x1110;
        constexpr   XDB::REG_MASK_TYPE BI_XLATE_MASK4_BI_XLATE_MASK4 = 0xffffff;
        constexpr   int BI_XLATE_MASK4_BI_XLATE_MASK4_OFFSET = 0;
        constexpr   int BI_XLATE_MASK4_BI_XLATE_MASK4_RESET = 0x0;
        // Definitions for BI_BI::BI_XLATE_MASK5
        constexpr  XDB::REG_ADDR_TYPE BI_XLATE_MASK5 = 0x1114;
        constexpr   XDB::REG_MASK_TYPE BI_XLATE_MASK5_BI_XLATE_MASK5 = 0xffffff;
        constexpr   int BI_XLATE_MASK5_BI_XLATE_MASK5_OFFSET = 0;
        constexpr   int BI_XLATE_MASK5_BI_XLATE_MASK5_RESET = 0x0;
        // Definitions for BI_BI::BI_XLATE_MASK6
        constexpr  XDB::REG_ADDR_TYPE BI_XLATE_MASK6 = 0x1118;
        constexpr   XDB::REG_MASK_TYPE BI_XLATE_MASK6_BI_XLATE_MASK6 = 0xffffff;
        constexpr   int BI_XLATE_MASK6_BI_XLATE_MASK6_OFFSET = 0;
        constexpr   int BI_XLATE_MASK6_BI_XLATE_MASK6_RESET = 0x0;
        // Definitions for BI_BI::BI_XLATE_MASK7
        constexpr  XDB::REG_ADDR_TYPE BI_XLATE_MASK7 = 0x111c;
        constexpr   XDB::REG_MASK_TYPE BI_XLATE_MASK7_BI_XLATE_MASK7 = 0xffffff;
        constexpr   int BI_XLATE_MASK7_BI_XLATE_MASK7_OFFSET = 0;
        constexpr   int BI_XLATE_MASK7_BI_XLATE_MASK7_RESET = 0x0;
        // Definitions for BI_BI::BI_XLATE_MASK8
        constexpr  XDB::REG_ADDR_TYPE BI_XLATE_MASK8 = 0x1120;
        constexpr   XDB::REG_MASK_TYPE BI_XLATE_MASK8_BI_XLATE_MASK8 = 0xffffff;
        constexpr   int BI_XLATE_MASK8_BI_XLATE_MASK8_OFFSET = 0;
        constexpr   int BI_XLATE_MASK8_BI_XLATE_MASK8_RESET = 0x0;
        // Definitions for BI_BI::BI_XLATE_MASK9
        constexpr  XDB::REG_ADDR_TYPE BI_XLATE_MASK9 = 0x1124;
        constexpr   XDB::REG_MASK_TYPE BI_XLATE_MASK9_BI_XLATE_MASK9 = 0xffffff;
        constexpr   int BI_XLATE_MASK9_BI_XLATE_MASK9_OFFSET = 0;
        constexpr   int BI_XLATE_MASK9_BI_XLATE_MASK9_RESET = 0x0;
        // Definitions for BI_BI::BI_XLATE_MASK10
        constexpr  XDB::REG_ADDR_TYPE BI_XLATE_MASK10 = 0x1128;
        constexpr   XDB::REG_MASK_TYPE BI_XLATE_MASK10_BI_XLATE_MASK10 = 0xffffff;
        constexpr   int BI_XLATE_MASK10_BI_XLATE_MASK10_OFFSET = 0;
        constexpr   int BI_XLATE_MASK10_BI_XLATE_MASK10_RESET = 0x0;
        // Definitions for BI_BI::BI_XLATE_MASK11
        constexpr  XDB::REG_ADDR_TYPE BI_XLATE_MASK11 = 0x112c;
        constexpr   XDB::REG_MASK_TYPE BI_XLATE_MASK11_BI_XLATE_MASK11 = 0xffffff;
        constexpr   int BI_XLATE_MASK11_BI_XLATE_MASK11_OFFSET = 0;
        constexpr   int BI_XLATE_MASK11_BI_XLATE_MASK11_RESET = 0x0;
        // Definitions for BI_BI::BI_XLATE_DEST0
        constexpr  XDB::REG_ADDR_TYPE BI_XLATE_DEST0 = 0x1200;
        constexpr   XDB::REG_MASK_TYPE BI_XLATE_DEST0_BI_XLATE_DEST0 = 0x1fffffff;
        constexpr   int BI_XLATE_DEST0_BI_XLATE_DEST0_OFFSET = 0;
        constexpr   int BI_XLATE_DEST0_BI_XLATE_DEST0_RESET = 0x0;
        // Definitions for BI_BI::BI_XLATE_DEST1
        constexpr  XDB::REG_ADDR_TYPE BI_XLATE_DEST1 = 0x1204;
        constexpr   XDB::REG_MASK_TYPE BI_XLATE_DEST1_BI_XLATE_DEST1 = 0x1fffffff;
        constexpr   int BI_XLATE_DEST1_BI_XLATE_DEST1_OFFSET = 0;
        constexpr   int BI_XLATE_DEST1_BI_XLATE_DEST1_RESET = 0x0;
        // Definitions for BI_BI::BI_XLATE_DEST2
        constexpr  XDB::REG_ADDR_TYPE BI_XLATE_DEST2 = 0x1208;
        constexpr   XDB::REG_MASK_TYPE BI_XLATE_DEST2_BI_XLATE_DEST2 = 0x1fffffff;
        constexpr   int BI_XLATE_DEST2_BI_XLATE_DEST2_OFFSET = 0;
        constexpr   int BI_XLATE_DEST2_BI_XLATE_DEST2_RESET = 0x0;
        // Definitions for BI_BI::BI_XLATE_DEST3
        constexpr  XDB::REG_ADDR_TYPE BI_XLATE_DEST3 = 0x120c;
        constexpr   XDB::REG_MASK_TYPE BI_XLATE_DEST3_BI_XLATE_DEST3 = 0x1fffffff;
        constexpr   int BI_XLATE_DEST3_BI_XLATE_DEST3_OFFSET = 0;
        constexpr   int BI_XLATE_DEST3_BI_XLATE_DEST3_RESET = 0x0;
        // Definitions for BI_BI::BI_XLATE_DEST4
        constexpr  XDB::REG_ADDR_TYPE BI_XLATE_DEST4 = 0x1210;
        constexpr   XDB::REG_MASK_TYPE BI_XLATE_DEST4_BI_XLATE_DEST4 = 0x1fffffff;
        constexpr   int BI_XLATE_DEST4_BI_XLATE_DEST4_OFFSET = 0;
        constexpr   int BI_XLATE_DEST4_BI_XLATE_DEST4_RESET = 0x0;
        // Definitions for BI_BI::BI_XLATE_DEST5
        constexpr  XDB::REG_ADDR_TYPE BI_XLATE_DEST5 = 0x1214;
        constexpr   XDB::REG_MASK_TYPE BI_XLATE_DEST5_BI_XLATE_DEST5 = 0x1fffffff;
        constexpr   int BI_XLATE_DEST5_BI_XLATE_DEST5_OFFSET = 0;
        constexpr   int BI_XLATE_DEST5_BI_XLATE_DEST5_RESET = 0x0;
        // Definitions for BI_BI::BI_XLATE_DEST6
        constexpr  XDB::REG_ADDR_TYPE BI_XLATE_DEST6 = 0x1218;
        constexpr   XDB::REG_MASK_TYPE BI_XLATE_DEST6_BI_XLATE_DEST6 = 0x1fffffff;
        constexpr   int BI_XLATE_DEST6_BI_XLATE_DEST6_OFFSET = 0;
        constexpr   int BI_XLATE_DEST6_BI_XLATE_DEST6_RESET = 0x0;
        // Definitions for BI_BI::BI_XLATE_DEST7
        constexpr  XDB::REG_ADDR_TYPE BI_XLATE_DEST7 = 0x121c;
        constexpr   XDB::REG_MASK_TYPE BI_XLATE_DEST7_BI_XLATE_DEST7 = 0x1fffffff;
        constexpr   int BI_XLATE_DEST7_BI_XLATE_DEST7_OFFSET = 0;
        constexpr   int BI_XLATE_DEST7_BI_XLATE_DEST7_RESET = 0x0;
        // Definitions for BI_BI::BI_XLATE_DEST8
        constexpr  XDB::REG_ADDR_TYPE BI_XLATE_DEST8 = 0x1220;
        constexpr   XDB::REG_MASK_TYPE BI_XLATE_DEST8_BI_XLATE_DEST8 = 0x1fffffff;
        constexpr   int BI_XLATE_DEST8_BI_XLATE_DEST8_OFFSET = 0;
        constexpr   int BI_XLATE_DEST8_BI_XLATE_DEST8_RESET = 0x0;
        // Definitions for BI_BI::BI_XLATE_DEST9
        constexpr  XDB::REG_ADDR_TYPE BI_XLATE_DEST9 = 0x1224;
        constexpr   XDB::REG_MASK_TYPE BI_XLATE_DEST9_BI_XLATE_DEST9 = 0x1fffffff;
        constexpr   int BI_XLATE_DEST9_BI_XLATE_DEST9_OFFSET = 0;
        constexpr   int BI_XLATE_DEST9_BI_XLATE_DEST9_RESET = 0x0;
        // Definitions for BI_BI::BI_XLATE_DEST10
        constexpr  XDB::REG_ADDR_TYPE BI_XLATE_DEST10 = 0x1228;
        constexpr   XDB::REG_MASK_TYPE BI_XLATE_DEST10_BI_XLATE_DEST10 = 0x1fffffff;
        constexpr   int BI_XLATE_DEST10_BI_XLATE_DEST10_OFFSET = 0;
        constexpr   int BI_XLATE_DEST10_BI_XLATE_DEST10_RESET = 0x0;
        // Definitions for BI_BI::BI_XLATE_DEST11
        constexpr  XDB::REG_ADDR_TYPE BI_XLATE_DEST11 = 0x122c;
        constexpr   XDB::REG_MASK_TYPE BI_XLATE_DEST11_BI_XLATE_DEST11 = 0x1fffffff;
        constexpr   int BI_XLATE_DEST11_BI_XLATE_DEST11_OFFSET = 0;
        constexpr   int BI_XLATE_DEST11_BI_XLATE_DEST11_RESET = 0x0;
        // Definitions for BI_BI::BI_ADDR_PAGE_DBG
        constexpr  XDB::REG_ADDR_TYPE BI_ADDR_PAGE_DBG = 0x21c;
        constexpr   XDB::REG_MASK_TYPE BI_ADDR_PAGE_DBG_BI_ADDR_PAGE_DBG = 0xffffffff;
        constexpr   int BI_ADDR_PAGE_DBG_BI_ADDR_PAGE_DBG_OFFSET = 0;
        constexpr   int BI_ADDR_PAGE_DBG_BI_ADDR_PAGE_DBG_RESET = 0x0;
        // Definitions for BI_BI::BI_EVENT_CSR
        constexpr  XDB::REG_ADDR_TYPE BI_EVENT_CSR = 0xcc;
        constexpr   XDB::REG_MASK_TYPE BI_EVENT_CSR_BI_EVENT_CSR = 0xffffffff;
        constexpr   int BI_EVENT_CSR_BI_EVENT_CSR_OFFSET = 0;
        constexpr   int BI_EVENT_CSR_BI_EVENT_CSR_RESET = 0x0;
        // Definitions for BI_BI::BI_IC_EVENT_CTRL
        constexpr  XDB::REG_ADDR_TYPE BI_IC_EVENT_CTRL = 0xd0;
        constexpr   XDB::REG_MASK_TYPE BI_IC_EVENT_CTRL_BI_IC_EVENT_CTRL = 0xffffffff;
        constexpr   int BI_IC_EVENT_CTRL_BI_IC_EVENT_CTRL_OFFSET = 0;
        constexpr   int BI_IC_EVENT_CTRL_BI_IC_EVENT_CTRL_RESET = 0x0;
        // Definitions for BI_BI::BI_BP_EVENT_CTRL
        constexpr  XDB::REG_ADDR_TYPE BI_BP_EVENT_CTRL = 0xd4;
        constexpr   XDB::REG_MASK_TYPE BI_BP_EVENT_CTRL_BI_BP_EVENT_CTRL = 0xffffffff;
        constexpr   int BI_BP_EVENT_CTRL_BI_BP_EVENT_CTRL_OFFSET = 0;
        constexpr   int BI_BP_EVENT_CTRL_BI_BP_EVENT_CTRL_RESET = 0x0;
        // Definitions for BI_BI::BI_IC_EVENT_LPBK
        constexpr  XDB::REG_ADDR_TYPE BI_IC_EVENT_LPBK = 0xd8;
        constexpr   XDB::REG_MASK_TYPE BI_IC_EVENT_LPBK_BI_IC_EVENT_LPBK = 0xffffffff;
        constexpr   int BI_IC_EVENT_LPBK_BI_IC_EVENT_LPBK_OFFSET = 0;
        constexpr   int BI_IC_EVENT_LPBK_BI_IC_EVENT_LPBK_RESET = 0x0;
        // Definitions for BI_BI::BI_BP_EVENT_LPBK
        constexpr  XDB::REG_ADDR_TYPE BI_BP_EVENT_LPBK = 0xdc;
        constexpr   XDB::REG_MASK_TYPE BI_BP_EVENT_LPBK_BI_BP_EVENT_LPBK = 0xffffffff;
        constexpr   int BI_BP_EVENT_LPBK_BI_BP_EVENT_LPBK_OFFSET = 0;
        constexpr   int BI_BP_EVENT_LPBK_BI_BP_EVENT_LPBK_RESET = 0x0;
        // End Module BI
#ifdef INSTALL_REGTABLE
        void installRegTable(XDB::RegisterTable *tbl) {
            XDB::RegisterTable &myRegs = tbl->addLevel("DPIN96_BI");
            // Module BI
            myRegs.add(new XDB::RegisterInfo("BI_ADDR_PAGE_DBG", BI_ADDR_PAGE_DBG, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("BI_ALRM", BI_ALRM, 0, 0x7ffffff));
            myRegs.add(new XDB::RegisterInfo("BI_BP_EVENT_CTRL", BI_BP_EVENT_CTRL, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("BI_BP_EVENT_LPBK", BI_BP_EVENT_LPBK, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("BI_BRST_CNT_CMPLT", BI_BRST_CNT_CMPLT, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("BI_BRST_CNT_RQST", BI_BRST_CNT_RQST, 0, 0xfffff));
            myRegs.add(new XDB::RegisterInfo("BI_BRST_RD_MOD", BI_BRST_RD_MOD, 0, 0x3));
            myRegs.add(new XDB::RegisterInfo("BI_BRST_STRT", BI_BRST_STRT, 0, 0x7fffff));
            myRegs.add(new XDB::RegisterInfo("BI_CAL_BUS_RLY", BI_CAL_BUS_RLY, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("BI_COMP_TRIG_ENA", BI_COMP_TRIG_ENA, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("BI_COUNT_READ_CYCLE", BI_COUNT_READ_CYCLE, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("BI_COUNT_TIMEOUT_RD_ACC", BI_COUNT_TIMEOUT_RD_ACC, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("BI_COUNT_TIMEOUT_RD_VAL", BI_COUNT_TIMEOUT_RD_VAL, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("BI_COUNT_TIMEOUT_WR_RDY", BI_COUNT_TIMEOUT_WR_RDY, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("BI_COUNT_WRITE_CYCLE", BI_COUNT_WRITE_CYCLE, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("BI_CUR_IFIFO_CNT", BI_CUR_IFIFO_CNT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("BI_CUR_IFIFO_DTA", BI_CUR_IFIFO_DTA, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("BI_CUR_IFIFO_STAT", BI_CUR_IFIFO_STAT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("BI_DMA_BURST_COUNT", BI_DMA_BURST_COUNT, 0, 0xffffc));
            myRegs.add(new XDB::RegisterInfo("BI_DPIN96_FAIL_STAT", BI_DPIN96_FAIL_STAT, 0, 0x1ffff));
            myRegs.add(new XDB::RegisterInfo("BI_DPIN96_ID", BI_DPIN96_ID, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("BI_EVENT_CSR", BI_EVENT_CSR, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("BI_FAIL_IN_TMR", BI_FAIL_IN_TMR, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("BI_FAIL_OUT_TMR", BI_FAIL_OUT_TMR, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("BI_FF_BUF_DPTH", BI_FF_BUF_DPTH, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("BI_FF_DPTH", BI_FF_DPTH, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("BI_FW_REV", BI_FW_REV, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("BI_IC_EVENT_CTRL", BI_IC_EVENT_CTRL, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("BI_IC_EVENT_LPBK", BI_IC_EVENT_LPBK, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("BI_JTAG_CSR", BI_JTAG_CSR, 0, 0x1ff));
            myRegs.add(new XDB::RegisterInfo("BI_LB_CHK", BI_LB_CHK, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("BI_LB_CHK_LTCH", BI_LB_CHK_LTCH, 0, 0x7fffff));
            myRegs.add(new XDB::RegisterInfo("BI_MASTER_CRC32", BI_MASTER_CRC32, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("BI_MASTER_CURR_ADDR", BI_MASTER_CURR_ADDR, 0, 0xffffff80));
            myRegs.add(new XDB::RegisterInfo("BI_MASTER_MODE_CSR0", BI_MASTER_MODE_CSR0, 0, 0x7ffff));
            myRegs.add(new XDB::RegisterInfo("BI_MASTER_PHYS_ADDR", BI_MASTER_PHYS_ADDR, 0, 0xffffff80));
            myRegs.add(new XDB::RegisterInfo("BI_MM_HST_D_BSE", BI_MM_HST_D_BSE, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("BI_MM_HST_D_SZ", BI_MM_HST_D_SZ, 0, 0x7fff));
            myRegs.add(new XDB::RegisterInfo("BI_MM_HST_MSG_BSE", BI_MM_HST_MSG_BSE, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("BI_MM_MOD_CNTL", BI_MM_MOD_CNTL, 0, 0x3ffff));
            myRegs.add(new XDB::RegisterInfo("BI_MM_RD_ID", BI_MM_RD_ID, 0, 0xffffffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(BI_MM_RD_ID_BI_MM_RD_ID), static_cast<unsigned int>(BI_MM_RD_ID_BI_MM_RD_ID), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("BI_MM_RD_SP_ADD", BI_MM_RD_SP_ADD, 0, 0x1fffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(BI_MM_RD_SP_ADD_BI_MM_RD_SP_ADD), static_cast<unsigned int>(BI_MM_RD_SP_ADD_BI_MM_RD_SP_ADD), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("BI_MM_RD_ST_ADD", BI_MM_RD_ST_ADD, 0, 0x3fffffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(BI_MM_RD_ST_ADD_BI_MM_RD_ST_ADD), static_cast<unsigned int>(BI_MM_RD_ST_ADD_BI_MM_RD_ST_ADD), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("BI_MOD_REV", BI_MOD_REV, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("BI_PAGE", BI_PAGE, 0, 0x1f));
            myRegs.add(new XDB::RegisterInfo("BI_PE_CNT_RD", BI_PE_CNT_RD, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("BI_PWR_CTRL", BI_PWR_CTRL, 0, 0x7ffffff));
            myRegs.add(new XDB::RegisterInfo("BI_REV", BI_REV, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("BI_RST", BI_RST, 0, 0x3fff));
            myRegs.add(new XDB::RegisterInfo("BI_SCOP_MUX_A", BI_SCOP_MUX_A, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("BI_SCOP_MUX_B", BI_SCOP_MUX_B, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("BI_TRG_ADD", BI_TRG_ADD, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("BI_TRG_ARM", BI_TRG_ARM, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("BI_TRG_BKPL", BI_TRG_BKPL, 0, 0x1fffff));
            myRegs.add(new XDB::RegisterInfo("BI_TRG_DAT", BI_TRG_DAT, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("BI_TRG_DLY", BI_TRG_DLY, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("BI_TRG_RATE", BI_TRG_RATE, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("BI_TRG_RD_DLY", BI_TRG_RD_DLY, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("BI_TRG_WR_DLY", BI_TRG_WR_DLY, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("BI_T_ALRM_VAL", BI_T_ALRM_VAL, 0, 0x3fffff));
            myRegs.add(new XDB::RegisterInfo("BI_XLATE_BASE0", BI_XLATE_BASE0, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("BI_XLATE_BASE1", BI_XLATE_BASE1, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("BI_XLATE_BASE10", BI_XLATE_BASE10, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("BI_XLATE_BASE11", BI_XLATE_BASE11, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("BI_XLATE_BASE2", BI_XLATE_BASE2, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("BI_XLATE_BASE3", BI_XLATE_BASE3, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("BI_XLATE_BASE4", BI_XLATE_BASE4, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("BI_XLATE_BASE5", BI_XLATE_BASE5, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("BI_XLATE_BASE6", BI_XLATE_BASE6, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("BI_XLATE_BASE7", BI_XLATE_BASE7, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("BI_XLATE_BASE8", BI_XLATE_BASE8, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("BI_XLATE_BASE9", BI_XLATE_BASE9, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("BI_XLATE_DEST0", BI_XLATE_DEST0, 0, 0x1fffffff));
            myRegs.add(new XDB::RegisterInfo("BI_XLATE_DEST1", BI_XLATE_DEST1, 0, 0x1fffffff));
            myRegs.add(new XDB::RegisterInfo("BI_XLATE_DEST10", BI_XLATE_DEST10, 0, 0x1fffffff));
            myRegs.add(new XDB::RegisterInfo("BI_XLATE_DEST11", BI_XLATE_DEST11, 0, 0x1fffffff));
            myRegs.add(new XDB::RegisterInfo("BI_XLATE_DEST2", BI_XLATE_DEST2, 0, 0x1fffffff));
            myRegs.add(new XDB::RegisterInfo("BI_XLATE_DEST3", BI_XLATE_DEST3, 0, 0x1fffffff));
            myRegs.add(new XDB::RegisterInfo("BI_XLATE_DEST4", BI_XLATE_DEST4, 0, 0x1fffffff));
            myRegs.add(new XDB::RegisterInfo("BI_XLATE_DEST5", BI_XLATE_DEST5, 0, 0x1fffffff));
            myRegs.add(new XDB::RegisterInfo("BI_XLATE_DEST6", BI_XLATE_DEST6, 0, 0x1fffffff));
            myRegs.add(new XDB::RegisterInfo("BI_XLATE_DEST7", BI_XLATE_DEST7, 0, 0x1fffffff));
            myRegs.add(new XDB::RegisterInfo("BI_XLATE_DEST8", BI_XLATE_DEST8, 0, 0x1fffffff));
            myRegs.add(new XDB::RegisterInfo("BI_XLATE_DEST9", BI_XLATE_DEST9, 0, 0x1fffffff));
            myRegs.add(new XDB::RegisterInfo("BI_XLATE_MASK0", BI_XLATE_MASK0, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("BI_XLATE_MASK1", BI_XLATE_MASK1, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("BI_XLATE_MASK10", BI_XLATE_MASK10, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("BI_XLATE_MASK11", BI_XLATE_MASK11, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("BI_XLATE_MASK2", BI_XLATE_MASK2, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("BI_XLATE_MASK3", BI_XLATE_MASK3, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("BI_XLATE_MASK4", BI_XLATE_MASK4, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("BI_XLATE_MASK5", BI_XLATE_MASK5, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("BI_XLATE_MASK6", BI_XLATE_MASK6, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("BI_XLATE_MASK7", BI_XLATE_MASK7, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("BI_XLATE_MASK8", BI_XLATE_MASK8, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("BI_XLATE_MASK9", BI_XLATE_MASK9, 0, 0xffffff));
        }
#endif // INSTALL_REGTABLE
      } // End DPIN96_BI
      namespace DPIN96_IC { 
     // Begin Module ICSys
        // Definitions for ICSys_ICSys::IC_RST
        constexpr  XDB::REG_ADDR_TYPE IC_RST = 0x100000;
        constexpr   XDB::REG_MASK_TYPE IC_RST_IC_RST_GLB = 0x1;
        constexpr   int IC_RST_IC_RST_GLB_OFFSET = 0;
        constexpr   int IC_RST_IC_RST_GLB_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_RST_IC_RST_IC = 0x2;
        constexpr   int IC_RST_IC_RST_IC_OFFSET = 1;
        constexpr   int IC_RST_IC_RST_IC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_RST_IC_RST_PG = 0x4;
        constexpr   int IC_RST_IC_RST_PG_OFFSET = 2;
        constexpr   int IC_RST_IC_RST_PG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_RST_IC_RST_PE = 0x8;
        constexpr   int IC_RST_IC_RST_PE_OFFSET = 3;
        constexpr   int IC_RST_IC_RST_PE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_RST_IC_RST_ANLG = 0x10;
        constexpr   int IC_RST_IC_RST_ANLG_OFFSET = 4;
        constexpr   int IC_RST_IC_RST_ANLG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_RST_IC_RST_EEPROM = 0x20;
        constexpr   int IC_RST_IC_RST_EEPROM_OFFSET = 5;
        constexpr   int IC_RST_IC_RST_EEPROM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_RST_IC_DISABLE_PCLK = 0x10000;
        constexpr   int IC_RST_IC_DISABLE_PCLK_OFFSET = 16;
        constexpr   int IC_RST_IC_DISABLE_PCLK_RESET = 0x0;
        // Definitions for ICSys_ICSys::IC_CH_REG
        constexpr  XDB::REG_ADDR_TYPE IC_CH_REG = 0x100004;
        constexpr   XDB::REG_MASK_TYPE IC_CH_REG_IC_CH_REG = 0x1fff;
        constexpr   int IC_CH_REG_IC_CH_REG_OFFSET = 0;
        constexpr   int IC_CH_REG_IC_CH_REG_RESET = 0x0;
        // Definitions for ICSys_ICSys::IC_PG_STRT
        constexpr  XDB::REG_ADDR_TYPE IC_PG_STRT = 0x100008;
        constexpr   XDB::REG_MASK_TYPE IC_PG_STRT_IC_PG_STRT = 0x1;
        constexpr   int IC_PG_STRT_IC_PG_STRT_OFFSET = 0;
        constexpr   int IC_PG_STRT_IC_PG_STRT_RESET = 0x0;
        // Definitions for ICSys_ICSys::IC_PG_STOP
        constexpr  XDB::REG_ADDR_TYPE IC_PG_STOP = 0x10000c;
        constexpr   XDB::REG_MASK_TYPE IC_PG_STOP_IC_PG_STOP = 0x1;
        constexpr   int IC_PG_STOP_IC_PG_STOP_OFFSET = 0;
        constexpr   int IC_PG_STOP_IC_PG_STOP_RESET = 0x0;
        // Definitions for ICSys_ICSys::ANS_ADC_DAT
        constexpr  XDB::REG_ADDR_TYPE ANS_ADC_DAT = 0x100040;
        constexpr   XDB::REG_MASK_TYPE ANS_ADC_DAT_ANS_ADC_DAT = 0xffff;
        constexpr   int ANS_ADC_DAT_ANS_ADC_DAT_OFFSET = 0;
        constexpr   int ANS_ADC_DAT_ANS_ADC_DAT_RESET = 0x0;
        // Definitions for ICSys_ICSys::ANS_ADC_STRT
        constexpr  XDB::REG_ADDR_TYPE ANS_ADC_STRT = 0x100044;
        constexpr   XDB::REG_MASK_TYPE ANS_ADC_STRT_ANS_ADC_STRT = 0x1;
        constexpr   int ANS_ADC_STRT_ANS_ADC_STRT_OFFSET = 0;
        constexpr   int ANS_ADC_STRT_ANS_ADC_STRT_RESET = 0x0;
        // Definitions for ICSys_ICSys::IC_ADC_CSR
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_CSR = 0x100020;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CSR_CNV_START_CAL_BUSY = 0x1;
        constexpr   int IC_ADC_CSR_CNV_START_CAL_BUSY_OFFSET = 0;
        constexpr   int IC_ADC_CSR_CNV_START_CAL_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CSR_START_DMA_DMA_BUSY = 0x2;
        constexpr   int IC_ADC_CSR_START_DMA_DMA_BUSY_OFFSET = 1;
        constexpr   int IC_ADC_CSR_START_DMA_DMA_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CSR_SELECT_DIAG_DATA = 0x4;
        constexpr   int IC_ADC_CSR_SELECT_DIAG_DATA_OFFSET = 2;
        constexpr   int IC_ADC_CSR_SELECT_DIAG_DATA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CSR_RESET_CAL_OPERATION = 0x8;
        constexpr   int IC_ADC_CSR_RESET_CAL_OPERATION_OFFSET = 3;
        constexpr   int IC_ADC_CSR_RESET_CAL_OPERATION_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CSR_FIFO_STATUS = 0xff0;
        constexpr   int IC_ADC_CSR_FIFO_STATUS_OFFSET = 4;
        constexpr   int IC_ADC_CSR_FIFO_STATUS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CSR_FIFO_FULL = 0x1000;
        constexpr   int IC_ADC_CSR_FIFO_FULL_OFFSET = 12;
        constexpr   int IC_ADC_CSR_FIFO_FULL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CSR_FIFO_EMPTY = 0x2000;
        constexpr   int IC_ADC_CSR_FIFO_EMPTY_OFFSET = 13;
        constexpr   int IC_ADC_CSR_FIFO_EMPTY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CSR_FIFO_OVERFLOW = 0x4000;
        constexpr   int IC_ADC_CSR_FIFO_OVERFLOW_OFFSET = 14;
        constexpr   int IC_ADC_CSR_FIFO_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CSR_FIFO_UNDERFLOW = 0x8000;
        constexpr   int IC_ADC_CSR_FIFO_UNDERFLOW_OFFSET = 15;
        constexpr   int IC_ADC_CSR_FIFO_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CSR_CONV_SEQ_STATES = 0xf0000;
        constexpr   int IC_ADC_CSR_CONV_SEQ_STATES_OFFSET = 16;
        constexpr   int IC_ADC_CSR_CONV_SEQ_STATES_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CSR_DMA_SEQ_STATES = 0x1f00000;
        constexpr   int IC_ADC_CSR_DMA_SEQ_STATES_OFFSET = 20;
        constexpr   int IC_ADC_CSR_DMA_SEQ_STATES_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CSR_IC_ADC_CSR_27_25 = 0xe000000;
        constexpr   int IC_ADC_CSR_IC_ADC_CSR_27_25_OFFSET = 25;
        constexpr   int IC_ADC_CSR_IC_ADC_CSR_27_25_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CSR_ADC_BUSY_ERROR = 0x10000000;
        constexpr   int IC_ADC_CSR_ADC_BUSY_ERROR_OFFSET = 28;
        constexpr   int IC_ADC_CSR_ADC_BUSY_ERROR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CSR_IC_ADC_CSR_31_29 = 0xe0000000;
        constexpr   int IC_ADC_CSR_IC_ADC_CSR_31_29_OFFSET = 29;
        constexpr   int IC_ADC_CSR_IC_ADC_CSR_31_29_RESET = 0x0;
        // Definitions for ICSys_ICSys::ANS_ADC_IN_RLY_CNTL
        constexpr  XDB::REG_ADDR_TYPE ANS_ADC_IN_RLY_CNTL = 0x100050;
        constexpr   XDB::REG_MASK_TYPE ANS_ADC_IN_RLY_CNTL_ANS_ADC_IN_RLY_CNTL = 0xffffff;
        constexpr   int ANS_ADC_IN_RLY_CNTL_ANS_ADC_IN_RLY_CNTL_OFFSET = 0;
        constexpr   int ANS_ADC_IN_RLY_CNTL_ANS_ADC_IN_RLY_CNTL_RESET = 0x0;
        // Definitions for ICSys_ICSys::ANS_ADC_CAL_RLY_CNTL
        constexpr  XDB::REG_ADDR_TYPE ANS_ADC_CAL_RLY_CNTL = 0x100054;
        constexpr   XDB::REG_MASK_TYPE ANS_ADC_CAL_RLY_CNTL_ANS_ADC_CAL_RLY_CNTL = 0xffff;
        constexpr   int ANS_ADC_CAL_RLY_CNTL_ANS_ADC_CAL_RLY_CNTL_OFFSET = 0;
        constexpr   int ANS_ADC_CAL_RLY_CNTL_ANS_ADC_CAL_RLY_CNTL_RESET = 0x0;
        // Definitions for ICSys_ICSys::IC_SRDS_BSY
        constexpr  XDB::REG_ADDR_TYPE IC_SRDS_BSY = 0x10008c;
        constexpr   XDB::REG_MASK_TYPE IC_SRDS_BSY_IC_SRDS_BSY = 0x3f;
        constexpr   int IC_SRDS_BSY_IC_SRDS_BSY_OFFSET = 0;
        constexpr   int IC_SRDS_BSY_IC_SRDS_BSY_RESET = 0x0;
        // Definitions for ICSys_ICSys::IC_INV
        constexpr  XDB::REG_ADDR_TYPE IC_INV = 0x100090;
        constexpr   XDB::REG_MASK_TYPE IC_INV_IC_INV = 0x1;
        constexpr   int IC_INV_IC_INV_OFFSET = 0;
        constexpr   int IC_INV_IC_INV_RESET = 0x0;
        // Definitions for ICSys_ICSys::IC_PE_GRP_SEL
        constexpr  XDB::REG_ADDR_TYPE IC_PE_GRP_SEL = 0x100094;
        constexpr   XDB::REG_MASK_TYPE IC_PE_GRP_SEL_IC_PE_GRP_SEL = 0xf;
        constexpr   int IC_PE_GRP_SEL_IC_PE_GRP_SEL_OFFSET = 0;
        constexpr   int IC_PE_GRP_SEL_IC_PE_GRP_SEL_RESET = 0x0;
        // Definitions for ICSys_ICSys::IC_SF_PIPE_DPTH
        constexpr  XDB::REG_ADDR_TYPE IC_SF_PIPE_DPTH = 0x100084;
        constexpr   XDB::REG_MASK_TYPE IC_SF_PIPE_DPTH_IC_SF_PIPE_DPTH = 0x1ffffff;
        constexpr   int IC_SF_PIPE_DPTH_IC_SF_PIPE_DPTH_OFFSET = 0;
        constexpr   int IC_SF_PIPE_DPTH_IC_SF_PIPE_DPTH_RESET = 0x0;
        // Definitions for ICSys_ICSys::IC_SF_BRD_LOOP_EN
        constexpr  XDB::REG_ADDR_TYPE IC_SF_BRD_LOOP_EN = 0x100088;
        constexpr   XDB::REG_MASK_TYPE IC_SF_BRD_LOOP_EN_IC_SF_BRD_LOOP_EN = 0x3f;
        constexpr   int IC_SF_BRD_LOOP_EN_IC_SF_BRD_LOOP_EN_OFFSET = 0;
        constexpr   int IC_SF_BRD_LOOP_EN_IC_SF_BRD_LOOP_EN_RESET = 0x0;
        // Definitions for ICSys_ICSys::IC_TIMER1
        constexpr  XDB::REG_ADDR_TYPE IC_TIMER1 = 0x1004a0;
        constexpr   XDB::REG_MASK_TYPE IC_TIMER1_IC_TIMER1 = 0xffffffff;
        constexpr   int IC_TIMER1_IC_TIMER1_OFFSET = 0;
        constexpr   int IC_TIMER1_IC_TIMER1_RESET = 0x0;
        // Definitions for ICSys_ICSys::IC_TIMER2
        constexpr  XDB::REG_ADDR_TYPE IC_TIMER2 = 0x1004a4;
        constexpr   XDB::REG_MASK_TYPE IC_TIMER2_IC_TIMER2 = 0xffffffff;
        constexpr   int IC_TIMER2_IC_TIMER2_OFFSET = 0;
        constexpr   int IC_TIMER2_IC_TIMER2_RESET = 0x0;
        // Definitions for ICSys_ICSys::IC_TIMER3
        constexpr  XDB::REG_ADDR_TYPE IC_TIMER3 = 0x1004a8;
        constexpr   XDB::REG_MASK_TYPE IC_TIMER3_IC_TIMER3 = 0xffffffff;
        constexpr   int IC_TIMER3_IC_TIMER3_OFFSET = 0;
        constexpr   int IC_TIMER3_IC_TIMER3_RESET = 0x0;
        // Definitions for ICSys_ICSys::IC_TIMER3_RST
        constexpr  XDB::REG_ADDR_TYPE IC_TIMER3_RST = 0x1004b8;
        constexpr   XDB::REG_MASK_TYPE IC_TIMER3_RST_IC_TIMER3_RST = 0x1;
        constexpr   int IC_TIMER3_RST_IC_TIMER3_RST_OFFSET = 0;
        constexpr   int IC_TIMER3_RST_IC_TIMER3_RST_RESET = 0x0;
        // Definitions for ICSys_ICSys::IC_TMU_SEL_A
        constexpr  XDB::REG_ADDR_TYPE IC_TMU_SEL_A = 0x100100;
        constexpr   XDB::REG_MASK_TYPE IC_TMU_SEL_A_IC_TMU_SEL_A = 0xffffffff;
        constexpr   int IC_TMU_SEL_A_IC_TMU_SEL_A_OFFSET = 0;
        constexpr   int IC_TMU_SEL_A_IC_TMU_SEL_A_RESET = 0x0;
        // Definitions for ICSys_ICSys::IC_TMU_SEL_B
        constexpr  XDB::REG_ADDR_TYPE IC_TMU_SEL_B = 0x100104;
        constexpr   XDB::REG_MASK_TYPE IC_TMU_SEL_B_IC_TMU_SEL_B = 0xffffffff;
        constexpr   int IC_TMU_SEL_B_IC_TMU_SEL_B_OFFSET = 0;
        constexpr   int IC_TMU_SEL_B_IC_TMU_SEL_B_RESET = 0x0;
        // Definitions for ICSys_ICSys::IC_TMU_FC_VALUE
        constexpr  XDB::REG_ADDR_TYPE IC_TMU_FC_VALUE = 0x100108;
        constexpr   XDB::REG_MASK_TYPE IC_TMU_FC_VALUE_IC_TMU_FC_VALUE = 0xffffffff;
        constexpr   int IC_TMU_FC_VALUE_IC_TMU_FC_VALUE_OFFSET = 0;
        constexpr   int IC_TMU_FC_VALUE_IC_TMU_FC_VALUE_RESET = 0x0;
        // Definitions for ICSys_ICSys::IC_TMU_FC_RANGE
        constexpr  XDB::REG_ADDR_TYPE IC_TMU_FC_RANGE = 0x10010c;
        constexpr   XDB::REG_MASK_TYPE IC_TMU_FC_RANGE_IC_TMU_FC_RANGE = 0xffffffff;
        constexpr   int IC_TMU_FC_RANGE_IC_TMU_FC_RANGE_OFFSET = 0;
        constexpr   int IC_TMU_FC_RANGE_IC_TMU_FC_RANGE_RESET = 0x0;
        // Definitions for ICSys_ICSys::IC_TMU_FC_STATUS
        constexpr  XDB::REG_ADDR_TYPE IC_TMU_FC_STATUS = 0x100110;
        constexpr   XDB::REG_MASK_TYPE IC_TMU_FC_STATUS_IC_TMU_FC_STATUS_BUSY = 0x1;
        constexpr   int IC_TMU_FC_STATUS_IC_TMU_FC_STATUS_BUSY_OFFSET = 0;
        constexpr   int IC_TMU_FC_STATUS_IC_TMU_FC_STATUS_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_TMU_FC_STATUS_IC_TMU_FC_STATUS_OVERFLOW = 0x2;
        constexpr   int IC_TMU_FC_STATUS_IC_TMU_FC_STATUS_OVERFLOW_OFFSET = 1;
        constexpr   int IC_TMU_FC_STATUS_IC_TMU_FC_STATUS_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_TMU_FC_STATUS_IC_TMU_FC_STATUS_MEASURE = 0x4;
        constexpr   int IC_TMU_FC_STATUS_IC_TMU_FC_STATUS_MEASURE_OFFSET = 2;
        constexpr   int IC_TMU_FC_STATUS_IC_TMU_FC_STATUS_MEASURE_RESET = 0x0;
        // Definitions for ICSys_ICSys::IC_TMU_FC_START
        constexpr  XDB::REG_ADDR_TYPE IC_TMU_FC_START = 0x100114;
        constexpr   XDB::REG_MASK_TYPE IC_TMU_FC_START_IC_TMU_FC_START_START = 0x1;
        constexpr   int IC_TMU_FC_START_IC_TMU_FC_START_START_OFFSET = 0;
        constexpr   int IC_TMU_FC_START_IC_TMU_FC_START_START_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_TMU_FC_START_IC_TMU_FC_START_TRIG_DETERMINE = 0x6;
        constexpr   int IC_TMU_FC_START_IC_TMU_FC_START_TRIG_DETERMINE_OFFSET = 1;
        constexpr   int IC_TMU_FC_START_IC_TMU_FC_START_TRIG_DETERMINE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_TMU_FC_START_IC_TMU_FC_START_TRIGGER = 0x8;
        constexpr   int IC_TMU_FC_START_IC_TMU_FC_START_TRIGGER_OFFSET = 3;
        constexpr   int IC_TMU_FC_START_IC_TMU_FC_START_TRIGGER_RESET = 0x0;
        // Definitions for ICSys_ICSys::IC_TMU_INTC_STATUS
        constexpr  XDB::REG_ADDR_TYPE IC_TMU_INTC_STATUS = 0x100118;
        constexpr   XDB::REG_MASK_TYPE IC_TMU_INTC_STATUS_IC_TMU_INTC_STATUS_BUSY = 0x1;
        constexpr   int IC_TMU_INTC_STATUS_IC_TMU_INTC_STATUS_BUSY_OFFSET = 0;
        constexpr   int IC_TMU_INTC_STATUS_IC_TMU_INTC_STATUS_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_TMU_INTC_STATUS_IC_TMU_INTC_STATUS_OVERFLOW = 0x2;
        constexpr   int IC_TMU_INTC_STATUS_IC_TMU_INTC_STATUS_OVERFLOW_OFFSET = 1;
        constexpr   int IC_TMU_INTC_STATUS_IC_TMU_INTC_STATUS_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_TMU_INTC_STATUS_IC_TMU_INTC_STATUS_MEASURE = 0x4;
        constexpr   int IC_TMU_INTC_STATUS_IC_TMU_INTC_STATUS_MEASURE_OFFSET = 2;
        constexpr   int IC_TMU_INTC_STATUS_IC_TMU_INTC_STATUS_MEASURE_RESET = 0x0;
        // Definitions for ICSys_ICSys::IC_TMU_INTC_START
        constexpr  XDB::REG_ADDR_TYPE IC_TMU_INTC_START = 0x10011c;
        constexpr   XDB::REG_MASK_TYPE IC_TMU_INTC_START_IC_TMU_INTC_START_START = 0x1;
        constexpr   int IC_TMU_INTC_START_IC_TMU_INTC_START_START_OFFSET = 0;
        constexpr   int IC_TMU_INTC_START_IC_TMU_INTC_START_START_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_TMU_INTC_START_IC_TMU_INTC_START_TRIG_DETERMINE = 0x6;
        constexpr   int IC_TMU_INTC_START_IC_TMU_INTC_START_TRIG_DETERMINE_OFFSET = 1;
        constexpr   int IC_TMU_INTC_START_IC_TMU_INTC_START_TRIG_DETERMINE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_TMU_INTC_START_IC_TMU_INTC_START_TRIGGER = 0x8;
        constexpr   int IC_TMU_INTC_START_IC_TMU_INTC_START_TRIGGER_OFFSET = 3;
        constexpr   int IC_TMU_INTC_START_IC_TMU_INTC_START_TRIGGER_RESET = 0x0;
        // Definitions for ICSys_ICSys::IC_TMU_INTC_VALUE
        constexpr  XDB::REG_ADDR_TYPE IC_TMU_INTC_VALUE = 0x100120;
        constexpr   XDB::REG_MASK_TYPE IC_TMU_INTC_VALUE_IC_TMU_INTC_VALUE = 0xffffffff;
        constexpr   int IC_TMU_INTC_VALUE_IC_TMU_INTC_VALUE_OFFSET = 0;
        constexpr   int IC_TMU_INTC_VALUE_IC_TMU_INTC_VALUE_RESET = 0x0;
        // Definitions for ICSys_ICSys::IC_GSF_COLLECTOR_CSR
        constexpr  XDB::REG_ADDR_TYPE IC_GSF_COLLECTOR_CSR = 0x100080;
        constexpr   XDB::REG_MASK_TYPE IC_GSF_COLLECTOR_CSR_IC_GSF_COLLECTOR_CSR = 0x3f;
        constexpr   int IC_GSF_COLLECTOR_CSR_IC_GSF_COLLECTOR_CSR_OFFSET = 0;
        constexpr   int IC_GSF_COLLECTOR_CSR_IC_GSF_COLLECTOR_CSR_RESET = 0x0;
        // Definitions for ICSys_ICSys::IC_OMNI_URAM_INIT_CSR
        constexpr  XDB::REG_ADDR_TYPE IC_OMNI_URAM_INIT_CSR = 0x100500;
        constexpr   XDB::REG_MASK_TYPE IC_OMNI_URAM_INIT_CSR_IC_OMNI_URAM_INIT_CSR = 0x3ff;
        constexpr   int IC_OMNI_URAM_INIT_CSR_IC_OMNI_URAM_INIT_CSR_OFFSET = 0;
        constexpr   int IC_OMNI_URAM_INIT_CSR_IC_OMNI_URAM_INIT_CSR_RESET = 0x0;
        // Definitions for ICSys_ICSys::IC_COUNT_LOCAL_SF_OMNI0
        constexpr  XDB::REG_ADDR_TYPE IC_COUNT_LOCAL_SF_OMNI0 = 0x100070;
        constexpr   XDB::REG_MASK_TYPE IC_COUNT_LOCAL_SF_OMNI0_IC_COUNT_LOCAL_SF_OMNI0 = 0xffffffff;
        constexpr   int IC_COUNT_LOCAL_SF_OMNI0_IC_COUNT_LOCAL_SF_OMNI0_OFFSET = 0;
        constexpr   int IC_COUNT_LOCAL_SF_OMNI0_IC_COUNT_LOCAL_SF_OMNI0_RESET = 0x0;
        // Definitions for ICSys_ICSys::IC_COUNT_LOCAL_SF_OMNI1
        constexpr  XDB::REG_ADDR_TYPE IC_COUNT_LOCAL_SF_OMNI1 = 0x100074;
        constexpr   XDB::REG_MASK_TYPE IC_COUNT_LOCAL_SF_OMNI1_IC_COUNT_LOCAL_SF_OMNI1 = 0xffffffff;
        constexpr   int IC_COUNT_LOCAL_SF_OMNI1_IC_COUNT_LOCAL_SF_OMNI1_OFFSET = 0;
        constexpr   int IC_COUNT_LOCAL_SF_OMNI1_IC_COUNT_LOCAL_SF_OMNI1_RESET = 0x0;
        // Definitions for ICSys_ICSys::IC_COUNT_LOCAL_SF
        constexpr  XDB::REG_ADDR_TYPE IC_COUNT_LOCAL_SF = 0x100078;
        constexpr   XDB::REG_MASK_TYPE IC_COUNT_LOCAL_SF_IC_COUNT_LOCAL_SF = 0xffffffff;
        constexpr   int IC_COUNT_LOCAL_SF_IC_COUNT_LOCAL_SF_OFFSET = 0;
        constexpr   int IC_COUNT_LOCAL_SF_IC_COUNT_LOCAL_SF_RESET = 0x0;
        // Definitions for ICSys_ICSys::IC_COUNT_GLOBAL_SF
        constexpr  XDB::REG_ADDR_TYPE IC_COUNT_GLOBAL_SF = 0x10007c;
        constexpr   XDB::REG_MASK_TYPE IC_COUNT_GLOBAL_SF_IC_COUNT_GLOBAL_SF = 0xffffffff;
        constexpr   int IC_COUNT_GLOBAL_SF_IC_COUNT_GLOBAL_SF_OFFSET = 0;
        constexpr   int IC_COUNT_GLOBAL_SF_IC_COUNT_GLOBAL_SF_RESET = 0x0;
        // Definitions for ICSys_ICSys::IC_DELAY_EN
        constexpr  XDB::REG_ADDR_TYPE IC_DELAY_EN = 0x100130;
        constexpr   XDB::REG_MASK_TYPE IC_DELAY_EN_IC_DELAY_EN = 0x7ff;
        constexpr   int IC_DELAY_EN_IC_DELAY_EN_OFFSET = 0;
        constexpr   int IC_DELAY_EN_IC_DELAY_EN_RESET = 0x0;
        // Definitions for ICSys_ICSys::IC_EVENT_GLOBAL_CSR
        constexpr  XDB::REG_ADDR_TYPE IC_EVENT_GLOBAL_CSR = 0x100200;
        constexpr   XDB::REG_MASK_TYPE IC_EVENT_GLOBAL_CSR_IC_EVENT_GLOBAL_CSR = 0xffffffff;
        constexpr   int IC_EVENT_GLOBAL_CSR_IC_EVENT_GLOBAL_CSR_OFFSET = 0;
        constexpr   int IC_EVENT_GLOBAL_CSR_IC_EVENT_GLOBAL_CSR_RESET = 0x0;
        // Definitions for ICSys_ICSys::IC_EVENT_GLOBAL_STAT
        constexpr  XDB::REG_ADDR_TYPE IC_EVENT_GLOBAL_STAT = 0x100204;
        constexpr   XDB::REG_MASK_TYPE IC_EVENT_GLOBAL_STAT_IC_EVENT_GLOBAL_STAT = 0xffffffff;
        constexpr   int IC_EVENT_GLOBAL_STAT_IC_EVENT_GLOBAL_STAT_OFFSET = 0;
        constexpr   int IC_EVENT_GLOBAL_STAT_IC_EVENT_GLOBAL_STAT_RESET = 0x0;
        // Definitions for ICSys_ICSys::IC_EVENT_GLOBAL_STAT_1
        constexpr  XDB::REG_ADDR_TYPE IC_EVENT_GLOBAL_STAT_1 = 0x100220;
        constexpr   XDB::REG_MASK_TYPE IC_EVENT_GLOBAL_STAT_1_IC_EVENT_GLOBAL_STAT_1 = 0xffffffff;
        constexpr   int IC_EVENT_GLOBAL_STAT_1_IC_EVENT_GLOBAL_STAT_1_OFFSET = 0;
        constexpr   int IC_EVENT_GLOBAL_STAT_1_IC_EVENT_GLOBAL_STAT_1_RESET = 0x0;
        // Definitions for ICSys_ICSys::IC_BI_EVENT_IN_CTRL
        constexpr  XDB::REG_ADDR_TYPE IC_BI_EVENT_IN_CTRL = 0x100208;
        constexpr   XDB::REG_MASK_TYPE IC_BI_EVENT_IN_CTRL_IC_BI_EVENT_IN_CTRL = 0xffffffff;
        constexpr   int IC_BI_EVENT_IN_CTRL_IC_BI_EVENT_IN_CTRL_OFFSET = 0;
        constexpr   int IC_BI_EVENT_IN_CTRL_IC_BI_EVENT_IN_CTRL_RESET = 0x0;
        // Definitions for ICSys_ICSys::IC_BI_EVENT_OUT_CTRL
        constexpr  XDB::REG_ADDR_TYPE IC_BI_EVENT_OUT_CTRL = 0x10020c;
        constexpr   XDB::REG_MASK_TYPE IC_BI_EVENT_OUT_CTRL_IC_BI_EVENT_OUT_CTRL = 0xffffffff;
        constexpr   int IC_BI_EVENT_OUT_CTRL_IC_BI_EVENT_OUT_CTRL_OFFSET = 0;
        constexpr   int IC_BI_EVENT_OUT_CTRL_IC_BI_EVENT_OUT_CTRL_RESET = 0x0;
        // Definitions for ICSys_ICSys::IC_VMC0_EVENT_IO_CTRL
        constexpr  XDB::REG_ADDR_TYPE IC_VMC0_EVENT_IO_CTRL = 0x100210;
        constexpr   XDB::REG_MASK_TYPE IC_VMC0_EVENT_IO_CTRL_IC_VMC0_EVENT_IO_CTRL = 0xffffffff;
        constexpr   int IC_VMC0_EVENT_IO_CTRL_IC_VMC0_EVENT_IO_CTRL_OFFSET = 0;
        constexpr   int IC_VMC0_EVENT_IO_CTRL_IC_VMC0_EVENT_IO_CTRL_RESET = 0x0;
        // Definitions for ICSys_ICSys::IC_VMC0_EVENT_IO_CTRL_1
        constexpr  XDB::REG_ADDR_TYPE IC_VMC0_EVENT_IO_CTRL_1 = 0x100214;
        constexpr   XDB::REG_MASK_TYPE IC_VMC0_EVENT_IO_CTRL_1_IC_VMC0_EVENT_IO_CTRL_1 = 0xffffffff;
        constexpr   int IC_VMC0_EVENT_IO_CTRL_1_IC_VMC0_EVENT_IO_CTRL_1_OFFSET = 0;
        constexpr   int IC_VMC0_EVENT_IO_CTRL_1_IC_VMC0_EVENT_IO_CTRL_1_RESET = 0x0;
        // Definitions for ICSys_ICSys::IC_VMC1_EVENT_IO_CTRL
        constexpr  XDB::REG_ADDR_TYPE IC_VMC1_EVENT_IO_CTRL = 0x100218;
        constexpr   XDB::REG_MASK_TYPE IC_VMC1_EVENT_IO_CTRL_IC_VMC1_EVENT_IO_CTRL = 0xffffffff;
        constexpr   int IC_VMC1_EVENT_IO_CTRL_IC_VMC1_EVENT_IO_CTRL_OFFSET = 0;
        constexpr   int IC_VMC1_EVENT_IO_CTRL_IC_VMC1_EVENT_IO_CTRL_RESET = 0x0;
        // Definitions for ICSys_ICSys::IC_VMC1_EVENT_IO_CTRL_1
        constexpr  XDB::REG_ADDR_TYPE IC_VMC1_EVENT_IO_CTRL_1 = 0x10021c;
        constexpr   XDB::REG_MASK_TYPE IC_VMC1_EVENT_IO_CTRL_1_IC_VMC1_EVENT_IO_CTRL_1 = 0xffffffff;
        constexpr   int IC_VMC1_EVENT_IO_CTRL_1_IC_VMC1_EVENT_IO_CTRL_1_OFFSET = 0;
        constexpr   int IC_VMC1_EVENT_IO_CTRL_1_IC_VMC1_EVENT_IO_CTRL_1_RESET = 0x0;
      // End Module ICSys
      // Begin Module ICVPM
        // Definitions for ICVPM_ICVPM::IC_VP_MAP_RAM
        constexpr  XDB::REG_ADDR_TYPE IC_VP_MAP_RAM = 0x120000;
        constexpr   XDB::REG_MASK_TYPE IC_VP_MAP_RAM_IC_VP_MAP_RAM = 0xffffff;
        constexpr   int IC_VP_MAP_RAM_IC_VP_MAP_RAM_OFFSET = 0;
        constexpr   int IC_VP_MAP_RAM_IC_VP_MAP_RAM_RESET = 0x0;
        // Definitions for ICVPM_ICVPM::IC_VP_MAP_RAM1
        constexpr  XDB::REG_ADDR_TYPE IC_VP_MAP_RAM1 = 0x128000;
        constexpr   XDB::REG_MASK_TYPE IC_VP_MAP_RAM1_IC_VP_MAP_RAM1 = 0xffffff;
        constexpr   int IC_VP_MAP_RAM1_IC_VP_MAP_RAM1_OFFSET = 0;
        constexpr   int IC_VP_MAP_RAM1_IC_VP_MAP_RAM1_RESET = 0x0;
        // Definitions for ICVPM_ICVPM::IC_VP_MAP_RAM2
        constexpr  XDB::REG_ADDR_TYPE IC_VP_MAP_RAM2 = 0x130000;
        constexpr   XDB::REG_MASK_TYPE IC_VP_MAP_RAM2_IC_VP_MAP_RAM2 = 0xffffff;
        constexpr   int IC_VP_MAP_RAM2_IC_VP_MAP_RAM2_OFFSET = 0;
        constexpr   int IC_VP_MAP_RAM2_IC_VP_MAP_RAM2_RESET = 0x0;
        // Definitions for ICVPM_ICVPM::IC_VP_MAP_RAM3
        constexpr  XDB::REG_ADDR_TYPE IC_VP_MAP_RAM3 = 0x138000;
        constexpr   XDB::REG_MASK_TYPE IC_VP_MAP_RAM3_IC_VP_MAP_RAM3 = 0xffffff;
        constexpr   int IC_VP_MAP_RAM3_IC_VP_MAP_RAM3_OFFSET = 0;
        constexpr   int IC_VP_MAP_RAM3_IC_VP_MAP_RAM3_RESET = 0x0;
      // End Module ICVPM
      // Begin Module ICEPP
        // Definitions for ICEPP_ICEPP::IC_EE_RD_DATA
        constexpr  XDB::REG_ADDR_TYPE IC_EE_RD_DATA = 0x140000;
        constexpr   XDB::REG_MASK_TYPE IC_EE_RD_DATA_IC_EE_RD_DATA = 0xffff;
        constexpr   int IC_EE_RD_DATA_IC_EE_RD_DATA_OFFSET = 0;
        constexpr   int IC_EE_RD_DATA_IC_EE_RD_DATA_RESET = 0x0;
      // End Module ICEPP
      // Begin Module ICHA
        // Definitions for ICHA_ICHA::IC_EE_ADDR
        constexpr  XDB::REG_ADDR_TYPE IC_EE_ADDR = 0x150008;
        constexpr   XDB::REG_MASK_TYPE IC_EE_ADDR_IC_EE_ADDR = 0x3fffff;
        constexpr   int IC_EE_ADDR_IC_EE_ADDR_OFFSET = 0;
        constexpr   int IC_EE_ADDR_IC_EE_ADDR_RESET = 0x0;
        // Definitions for ICHA_ICHA::IC_EE_DATA
        constexpr  XDB::REG_ADDR_TYPE IC_EE_DATA = 0x150010;
        constexpr   XDB::REG_MASK_TYPE IC_EE_DATA_IC_EE_DATA = 0xffff;
        constexpr   int IC_EE_DATA_IC_EE_DATA_OFFSET = 0;
        constexpr   int IC_EE_DATA_IC_EE_DATA_RESET = 0x0;
        // Definitions for ICHA_ICHA::IC_PE_CNT
        constexpr  XDB::REG_ADDR_TYPE IC_PE_CNT = 0x150018;
        constexpr   XDB::REG_MASK_TYPE IC_PE_CNT_IC_PE_CNT = 0xffffffff;
        constexpr   int IC_PE_CNT_IC_PE_CNT_OFFSET = 0;
        constexpr   int IC_PE_CNT_IC_PE_CNT_RESET = 0x0;
        // Definitions for ICHA_ICHA::IC_PMU_I_RNG
        constexpr  XDB::REG_ADDR_TYPE IC_PMU_I_RNG = 0x150040;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_I_RNG_IC_PMU_I_RNG = 0xff;
        constexpr   int IC_PMU_I_RNG_IC_PMU_I_RNG_OFFSET = 0;
        constexpr   int IC_PMU_I_RNG_IC_PMU_I_RNG_RESET = 0x0;
        // Definitions for ICHA_ICHA::IC_PMU_V_RNG
        constexpr  XDB::REG_ADDR_TYPE IC_PMU_V_RNG = 0x150048;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_V_RNG_IC_PMU_V_RNG = 0xfff;
        constexpr   int IC_PMU_V_RNG_IC_PMU_V_RNG_OFFSET = 0;
        constexpr   int IC_PMU_V_RNG_IC_PMU_V_RNG_RESET = 0x0;
        // Definitions for ICHA_ICHA::IC_PMU_CFG
        constexpr  XDB::REG_ADDR_TYPE IC_PMU_CFG = 0x150050;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_CFG_IC_PMU_CFG = 0x1fff;
        constexpr   int IC_PMU_CFG_IC_PMU_CFG_OFFSET = 0;
        constexpr   int IC_PMU_CFG_IC_PMU_CFG_RESET = 0x0;
        // Definitions for ICHA_ICHA::IC_PMU_SEL
        constexpr  XDB::REG_ADDR_TYPE IC_PMU_SEL = 0x150058;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_SEL_IC_PMU_SEL = 0x7f;
        constexpr   int IC_PMU_SEL_IC_PMU_SEL_OFFSET = 0;
        constexpr   int IC_PMU_SEL_IC_PMU_SEL_RESET = 0x0;
        // Definitions for ICHA_ICHA::IC_SCOP_TP1
        constexpr  XDB::REG_ADDR_TYPE IC_SCOP_TP1 = 0x150070;
        constexpr   XDB::REG_MASK_TYPE IC_SCOP_TP1_IC_SCOP_TP1 = 0xffffffff;
        constexpr   int IC_SCOP_TP1_IC_SCOP_TP1_OFFSET = 0;
        constexpr   int IC_SCOP_TP1_IC_SCOP_TP1_RESET = 0x0;
        // Definitions for ICHA_ICHA::IC_SCOP_TP2
        constexpr  XDB::REG_ADDR_TYPE IC_SCOP_TP2 = 0x150078;
        constexpr   XDB::REG_MASK_TYPE IC_SCOP_TP2_IC_SCOP_TP2 = 0xffffffff;
        constexpr   int IC_SCOP_TP2_IC_SCOP_TP2_OFFSET = 0;
        constexpr   int IC_SCOP_TP2_IC_SCOP_TP2_RESET = 0x0;
        // Definitions for ICHA_ICHA::IC_BUS_CFG
        constexpr  XDB::REG_ADDR_TYPE IC_BUS_CFG = 0x150000;
        constexpr   XDB::REG_MASK_TYPE IC_BUS_CFG_IC_BUS_CFG = 0x3ff;
        constexpr   int IC_BUS_CFG_IC_BUS_CFG_OFFSET = 0;
        constexpr   int IC_BUS_CFG_IC_BUS_CFG_RESET = 0x0;
        // Definitions for ICHA_ICHA::IC_EE_SEC
        constexpr  XDB::REG_ADDR_TYPE IC_EE_SEC = 0x150080;
        constexpr   XDB::REG_MASK_TYPE IC_EE_SEC_IC_EE_SEC = 0xffffffff;
        constexpr   int IC_EE_SEC_IC_EE_SEC_OFFSET = 0;
        constexpr   int IC_EE_SEC_IC_EE_SEC_RESET = 0x0;
        // Definitions for ICHA_ICHA::IC_EE_SEC_STRT
        constexpr  XDB::REG_ADDR_TYPE IC_EE_SEC_STRT = 0x150088;
        constexpr   XDB::REG_MASK_TYPE IC_EE_SEC_STRT_IC_EE_SEC_STRT = 0x3fffff;
        constexpr   int IC_EE_SEC_STRT_IC_EE_SEC_STRT_OFFSET = 0;
        constexpr   int IC_EE_SEC_STRT_IC_EE_SEC_STRT_RESET = 0x0;
        // Definitions for ICHA_ICHA::IC_EE_SEC_SZ
        constexpr  XDB::REG_ADDR_TYPE IC_EE_SEC_SZ = 0x150090;
        constexpr   XDB::REG_MASK_TYPE IC_EE_SEC_SZ_IC_EE_SEC_SZ = 0x3fffff;
        constexpr   int IC_EE_SEC_SZ_IC_EE_SEC_SZ_OFFSET = 0;
        constexpr   int IC_EE_SEC_SZ_IC_EE_SEC_SZ_RESET = 0x0;
        // Definitions for ICHA_ICHA::IC_REV
        constexpr  XDB::REG_ADDR_TYPE IC_REV = 0x150020;
        constexpr   XDB::REG_MASK_TYPE IC_REV_IC_REV = 0xffffffff;
        constexpr   int IC_REV_IC_REV_OFFSET = 0;
        constexpr   int IC_REV_IC_REV_RESET = 0x0;
        // Definitions for ICHA_ICHA::IC_FW_REV
        constexpr  XDB::REG_ADDR_TYPE IC_FW_REV = 0x150024;
        constexpr   XDB::REG_MASK_TYPE IC_FW_REV_IC_FW_REV = 0xffffff;
        constexpr   int IC_FW_REV_IC_FW_REV_OFFSET = 0;
        constexpr   int IC_FW_REV_IC_FW_REV_RESET = 0x0;
        // Definitions for ICHA_ICHA::IC_DCM_SCRAM_REMAP_VALUE
        constexpr  XDB::REG_ADDR_TYPE IC_DCM_SCRAM_REMAP_VALUE = 0x150100;
        constexpr   XDB::REG_MASK_TYPE IC_DCM_SCRAM_REMAP_VALUE_IC_DCM_SCRAM_REMAP_VALUE = 0x3f;
        constexpr   int IC_DCM_SCRAM_REMAP_VALUE_IC_DCM_SCRAM_REMAP_VALUE_OFFSET = 0;
        constexpr   int IC_DCM_SCRAM_REMAP_VALUE_IC_DCM_SCRAM_REMAP_VALUE_RESET = 0x0;
        // Definitions for ICHA_ICHA::IC_DCM_SCRAM_REMAP_VALUE2
        constexpr  XDB::REG_ADDR_TYPE IC_DCM_SCRAM_REMAP_VALUE2 = 0x150800;
        constexpr   XDB::REG_MASK_TYPE IC_DCM_SCRAM_REMAP_VALUE2_IC_DCM_SCRAM_REMAP_VALUE2 = 0x3f;
        constexpr   int IC_DCM_SCRAM_REMAP_VALUE2_IC_DCM_SCRAM_REMAP_VALUE2_OFFSET = 0;
        constexpr   int IC_DCM_SCRAM_REMAP_VALUE2_IC_DCM_SCRAM_REMAP_VALUE2_RESET = 0x0;
        // Definitions for ICHA_ICHA::IC_DCM_TRANSFER_CSR0
        constexpr  XDB::REG_ADDR_TYPE IC_DCM_TRANSFER_CSR0 = 0x1501a0;
        constexpr   XDB::REG_MASK_TYPE IC_DCM_TRANSFER_CSR0_IC_DCM_TRANSFER_CSR0 = 0xffffffff;
        constexpr   int IC_DCM_TRANSFER_CSR0_IC_DCM_TRANSFER_CSR0_OFFSET = 0;
        constexpr   int IC_DCM_TRANSFER_CSR0_IC_DCM_TRANSFER_CSR0_RESET = 0x0;
        // Definitions for ICHA_ICHA::IC_DCM_SCRAM_CSR0
        constexpr  XDB::REG_ADDR_TYPE IC_DCM_SCRAM_CSR0 = 0x150180;
        constexpr   XDB::REG_MASK_TYPE IC_DCM_SCRAM_CSR0_IC_DCM_SCRAM_CSR0 = 0x3fff;
        constexpr   int IC_DCM_SCRAM_CSR0_IC_DCM_SCRAM_CSR0_OFFSET = 0;
        constexpr   int IC_DCM_SCRAM_CSR0_IC_DCM_SCRAM_CSR0_RESET = 0x0;
        // Definitions for ICHA_ICHA::IC_DCM_SCRAM_CSR1
        constexpr  XDB::REG_ADDR_TYPE IC_DCM_SCRAM_CSR1 = 0x150184;
        constexpr   XDB::REG_MASK_TYPE IC_DCM_SCRAM_CSR1_IC_DCM_SCRAM_CSR1 = 0x3ff;
        constexpr   int IC_DCM_SCRAM_CSR1_IC_DCM_SCRAM_CSR1_OFFSET = 0;
        constexpr   int IC_DCM_SCRAM_CSR1_IC_DCM_SCRAM_CSR1_RESET = 0x0;
        // Definitions for ICHA_ICHA::IC_DCM_SCRAM_PSB_ENABLE
        constexpr  XDB::REG_ADDR_TYPE IC_DCM_SCRAM_PSB_ENABLE = 0x150188;
        constexpr   XDB::REG_MASK_TYPE IC_DCM_SCRAM_PSB_ENABLE_IC_DCM_SCRAM_PSB_ENABLE = 0xffffffff;
        constexpr   int IC_DCM_SCRAM_PSB_ENABLE_IC_DCM_SCRAM_PSB_ENABLE_OFFSET = 0;
        constexpr   int IC_DCM_SCRAM_PSB_ENABLE_IC_DCM_SCRAM_PSB_ENABLE_RESET = 0x0;
        // Definitions for ICHA_ICHA::IC_DCM_SCRAM_PSB_ENABLE2
        constexpr  XDB::REG_ADDR_TYPE IC_DCM_SCRAM_PSB_ENABLE2 = 0x15018c;
        constexpr   XDB::REG_MASK_TYPE IC_DCM_SCRAM_PSB_ENABLE2_IC_DCM_SCRAM_PSB_ENABLE2 = 0xffffffff;
        constexpr   int IC_DCM_SCRAM_PSB_ENABLE2_IC_DCM_SCRAM_PSB_ENABLE2_OFFSET = 0;
        constexpr   int IC_DCM_SCRAM_PSB_ENABLE2_IC_DCM_SCRAM_PSB_ENABLE2_RESET = 0x0;
        // Definitions for ICHA_ICHA::IC_DCM_SCRAM_XFER_LENGTH
        constexpr  XDB::REG_ADDR_TYPE IC_DCM_SCRAM_XFER_LENGTH = 0x150190;
        constexpr   XDB::REG_MASK_TYPE IC_DCM_SCRAM_XFER_LENGTH_IC_DCM_SCRAM_XFER_LENGTH = 0xfff80;
        constexpr   int IC_DCM_SCRAM_XFER_LENGTH_IC_DCM_SCRAM_XFER_LENGTH_OFFSET = 7;
        constexpr   int IC_DCM_SCRAM_XFER_LENGTH_IC_DCM_SCRAM_XFER_LENGTH_RESET = 0x0;
        // Definitions for ICHA_ICHA::IC_DCM_SCRAM_CURR_LENGTH
        constexpr  XDB::REG_ADDR_TYPE IC_DCM_SCRAM_CURR_LENGTH = 0x150194;
        constexpr   XDB::REG_MASK_TYPE IC_DCM_SCRAM_CURR_LENGTH_IC_DCM_SCRAM_CURR_LENGTH = 0xfff80;
        constexpr   int IC_DCM_SCRAM_CURR_LENGTH_IC_DCM_SCRAM_CURR_LENGTH_OFFSET = 7;
        constexpr   int IC_DCM_SCRAM_CURR_LENGTH_IC_DCM_SCRAM_CURR_LENGTH_RESET = 0x0;
        // Definitions for ICHA_ICHA::IC_MASTER_CRC32
        constexpr  XDB::REG_ADDR_TYPE IC_MASTER_CRC32 = 0x150198;
        constexpr   XDB::REG_MASK_TYPE IC_MASTER_CRC32_IC_MASTER_CRC32 = 0xffffffff;
        constexpr   int IC_MASTER_CRC32_IC_MASTER_CRC32_OFFSET = 0;
        constexpr   int IC_MASTER_CRC32_IC_MASTER_CRC32_RESET = 0x0;
        // Definitions for ICHA_ICHA::IC_SIGNAL_ID
        constexpr  XDB::REG_ADDR_TYPE IC_SIGNAL_ID = 0x150200;
        constexpr   XDB::REG_MASK_TYPE IC_SIGNAL_ID_IC_SIGNAL_ID_VALUE = 0xfff;
        constexpr   int IC_SIGNAL_ID_IC_SIGNAL_ID_VALUE_OFFSET = 0;
        constexpr   int IC_SIGNAL_ID_IC_SIGNAL_ID_VALUE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SIGNAL_ID_IC_SIGNAL_ID_NONE = 0x1000;
        constexpr   int IC_SIGNAL_ID_IC_SIGNAL_ID_NONE_OFFSET = 12;
        constexpr   int IC_SIGNAL_ID_IC_SIGNAL_ID_NONE_RESET = 0x0;
        // Definitions for ICHA_ICHA::IC_SITE_ID
        constexpr  XDB::REG_ADDR_TYPE IC_SITE_ID = 0x150400;
        constexpr   XDB::REG_MASK_TYPE IC_SITE_ID_IC_SITE_ID_VALUE = 0xff;
        constexpr   int IC_SITE_ID_IC_SITE_ID_VALUE_OFFSET = 0;
        constexpr   int IC_SITE_ID_IC_SITE_ID_VALUE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SITE_ID_IC_SITE_ID_NONE = 0x100;
        constexpr   int IC_SITE_ID_IC_SITE_ID_NONE_OFFSET = 8;
        constexpr   int IC_SITE_ID_IC_SITE_ID_NONE_RESET = 0x0;
        // Definitions for ICHA_ICHA::IC_SITE_QUAL
        constexpr  XDB::REG_ADDR_TYPE IC_SITE_QUAL = 0x150600;
        constexpr   XDB::REG_MASK_TYPE IC_SITE_QUAL_IC_SITE_QUAL = 0xffffffff;
        constexpr   int IC_SITE_QUAL_IC_SITE_QUAL_OFFSET = 0;
        constexpr   int IC_SITE_QUAL_IC_SITE_QUAL_RESET = 0x0;
        // Definitions for ICHA_ICHA::IC_CH_ACTIVE
        constexpr  XDB::REG_ADDR_TYPE IC_CH_ACTIVE = 0x150620;
        constexpr   XDB::REG_MASK_TYPE IC_CH_ACTIVE_IC_CH_ACTIVE = 0xffffffff;
        constexpr   int IC_CH_ACTIVE_IC_CH_ACTIVE_OFFSET = 0;
        constexpr   int IC_CH_ACTIVE_IC_CH_ACTIVE_RESET = 0x0;
        // Definitions for ICHA_ICHA::IC_VPM_XFER_CONTROL
        constexpr  XDB::REG_ADDR_TYPE IC_VPM_XFER_CONTROL = 0x150630;
        constexpr   XDB::REG_MASK_TYPE IC_VPM_XFER_CONTROL_IC_VPM_XFER_CONTROL = 0x1;
        constexpr   int IC_VPM_XFER_CONTROL_IC_VPM_XFER_CONTROL_OFFSET = 0;
        constexpr   int IC_VPM_XFER_CONTROL_IC_VPM_XFER_CONTROL_RESET = 0x0;
        // Definitions for ICHA_ICHA::IC_VPM_XFER_DEST0
        constexpr  XDB::REG_ADDR_TYPE IC_VPM_XFER_DEST0 = 0x150634;
        constexpr   XDB::REG_MASK_TYPE IC_VPM_XFER_DEST0_IC_VPM_XFER_DEST0 = 0x7ffffc;
        constexpr   int IC_VPM_XFER_DEST0_IC_VPM_XFER_DEST0_OFFSET = 2;
        constexpr   int IC_VPM_XFER_DEST0_IC_VPM_XFER_DEST0_RESET = 0x0;
        // Definitions for ICHA_ICHA::IC_VPM_XFER_DEST1
        constexpr  XDB::REG_ADDR_TYPE IC_VPM_XFER_DEST1 = 0x150638;
        constexpr   XDB::REG_MASK_TYPE IC_VPM_XFER_DEST1_IC_VPM_XFER_DEST1 = 0x7ffffc;
        constexpr   int IC_VPM_XFER_DEST1_IC_VPM_XFER_DEST1_OFFSET = 2;
        constexpr   int IC_VPM_XFER_DEST1_IC_VPM_XFER_DEST1_RESET = 0x0;
      // End Module ICHA
      // Begin Module ICHB
        // Definitions for ICHB_ICHB::PE_LVL_DVH
        constexpr  XDB::REG_ADDR_TYPE PE_LVL_DVH = 0x160000;
        constexpr   XDB::REG_MASK_TYPE PE_LVL_DVH_PE_LVL_DVH = 0xffff;
        constexpr   int PE_LVL_DVH_PE_LVL_DVH_OFFSET = 0;
        constexpr   int PE_LVL_DVH_PE_LVL_DVH_RESET = 0x0;
        // Definitions for ICHB_ICHB::PE_LVL_DVL
        constexpr  XDB::REG_ADDR_TYPE PE_LVL_DVL = 0x160004;
        constexpr   XDB::REG_MASK_TYPE PE_LVL_DVL_PE_LVL_DVL = 0xffff;
        constexpr   int PE_LVL_DVL_PE_LVL_DVL_OFFSET = 0;
        constexpr   int PE_LVL_DVL_PE_LVL_DVL_RESET = 0x0;
        // Definitions for ICHB_ICHB::PE_LVL_VTT
        constexpr  XDB::REG_ADDR_TYPE PE_LVL_VTT = 0x160008;
        constexpr   XDB::REG_MASK_TYPE PE_LVL_VTT_PE_LVL_VTT = 0xffff;
        constexpr   int PE_LVL_VTT_PE_LVL_VTT_OFFSET = 0;
        constexpr   int PE_LVL_VTT_PE_LVL_VTT_RESET = 0x0;
        // Definitions for ICHB_ICHB::PE_LVL_CVA
        constexpr  XDB::REG_ADDR_TYPE PE_LVL_CVA = 0x16000c;
        constexpr   XDB::REG_MASK_TYPE PE_LVL_CVA_PE_LVL_CVA = 0xffff;
        constexpr   int PE_LVL_CVA_PE_LVL_CVA_OFFSET = 0;
        constexpr   int PE_LVL_CVA_PE_LVL_CVA_RESET = 0x0;
        // Definitions for ICHB_ICHB::PE_LVL_CVB
        constexpr  XDB::REG_ADDR_TYPE PE_LVL_CVB = 0x160010;
        constexpr   XDB::REG_MASK_TYPE PE_LVL_CVB_PE_LVL_CVB = 0xffff;
        constexpr   int PE_LVL_CVB_PE_LVL_CVB_OFFSET = 0;
        constexpr   int PE_LVL_CVB_PE_LVL_CVB_RESET = 0x0;
        // Definitions for ICHB_ICHB::PE_LVL_CVA_PPMU
        constexpr  XDB::REG_ADDR_TYPE PE_LVL_CVA_PPMU = 0x160014;
        constexpr   XDB::REG_MASK_TYPE PE_LVL_CVA_PPMU_PE_LVL_CVA_PPMU = 0xffff;
        constexpr   int PE_LVL_CVA_PPMU_PE_LVL_CVA_PPMU_OFFSET = 0;
        constexpr   int PE_LVL_CVA_PPMU_PE_LVL_CVA_PPMU_RESET = 0x0;
        // Definitions for ICHB_ICHB::PE_LVL_CVB_PPMU
        constexpr  XDB::REG_ADDR_TYPE PE_LVL_CVB_PPMU = 0x160018;
        constexpr   XDB::REG_MASK_TYPE PE_LVL_CVB_PPMU_PE_LVL_CVB_PPMU = 0xffff;
        constexpr   int PE_LVL_CVB_PPMU_PE_LVL_CVB_PPMU_OFFSET = 0;
        constexpr   int PE_LVL_CVB_PPMU_PE_LVL_CVB_PPMU_RESET = 0x0;
        // Definitions for ICHB_ICHB::PE_LVL_V_FV
        constexpr  XDB::REG_ADDR_TYPE PE_LVL_V_FV = 0x16001c;
        constexpr   XDB::REG_MASK_TYPE PE_LVL_V_FV_PE_LVL_V_FV = 0xffff;
        constexpr   int PE_LVL_V_FV_PE_LVL_V_FV_OFFSET = 0;
        constexpr   int PE_LVL_V_FV_PE_LVL_V_FV_RESET = 0x0;
        // Definitions for ICHB_ICHB::PE_LVL_V_FI
        constexpr  XDB::REG_ADDR_TYPE PE_LVL_V_FI = 0x160020;
        constexpr   XDB::REG_MASK_TYPE PE_LVL_V_FI_PE_LVL_V_FI = 0xffff;
        constexpr   int PE_LVL_V_FI_PE_LVL_V_FI_OFFSET = 0;
        constexpr   int PE_LVL_V_FI_PE_LVL_V_FI_RESET = 0x0;
        // Definitions for ICHB_ICHB::PE_LVL_V_CL_HI
        constexpr  XDB::REG_ADDR_TYPE PE_LVL_V_CL_HI = 0x160024;
        constexpr   XDB::REG_MASK_TYPE PE_LVL_V_CL_HI_PE_LVL_V_CL_HI = 0xffff;
        constexpr   int PE_LVL_V_CL_HI_PE_LVL_V_CL_HI_OFFSET = 0;
        constexpr   int PE_LVL_V_CL_HI_PE_LVL_V_CL_HI_RESET = 0x0;
        // Definitions for ICHB_ICHB::PE_LVL_V_CL_LO
        constexpr  XDB::REG_ADDR_TYPE PE_LVL_V_CL_LO = 0x160028;
        constexpr   XDB::REG_MASK_TYPE PE_LVL_V_CL_LO_PE_LVL_V_CL_LO = 0xffff;
        constexpr   int PE_LVL_V_CL_LO_PE_LVL_V_CL_LO_OFFSET = 0;
        constexpr   int PE_LVL_V_CL_LO_PE_LVL_V_CL_LO_RESET = 0x0;
        // Definitions for ICHB_ICHB::PE_LVL_DAC_CFG0
        constexpr  XDB::REG_ADDR_TYPE PE_LVL_DAC_CFG0 = 0x16002c;
        constexpr   XDB::REG_MASK_TYPE PE_LVL_DAC_CFG0_PE_LVL_DAC_CFG0 = 0xffff;
        constexpr   int PE_LVL_DAC_CFG0_PE_LVL_DAC_CFG0_OFFSET = 0;
        constexpr   int PE_LVL_DAC_CFG0_PE_LVL_DAC_CFG0_RESET = 0x0;
        // Definitions for ICHB_ICHB::PE_LVL_DAC_CFG1
        constexpr  XDB::REG_ADDR_TYPE PE_LVL_DAC_CFG1 = 0x160030;
        constexpr   XDB::REG_MASK_TYPE PE_LVL_DAC_CFG1_PE_LVL_DAC_CFG1 = 0xffff;
        constexpr   int PE_LVL_DAC_CFG1_PE_LVL_DAC_CFG1_OFFSET = 0;
        constexpr   int PE_LVL_DAC_CFG1_PE_LVL_DAC_CFG1_RESET = 0x0;
        // Definitions for ICHB_ICHB::PE_OFS_DVH
        constexpr  XDB::REG_ADDR_TYPE PE_OFS_DVH = 0x160040;
        constexpr   XDB::REG_MASK_TYPE PE_OFS_DVH_PE_OFS_DVH = 0xffff;
        constexpr   int PE_OFS_DVH_PE_OFS_DVH_OFFSET = 0;
        constexpr   int PE_OFS_DVH_PE_OFS_DVH_RESET = 0x0;
        // Definitions for ICHB_ICHB::PE_OFS_DVL
        constexpr  XDB::REG_ADDR_TYPE PE_OFS_DVL = 0x160044;
        constexpr   XDB::REG_MASK_TYPE PE_OFS_DVL_PE_OFS_DVL = 0xffff;
        constexpr   int PE_OFS_DVL_PE_OFS_DVL_OFFSET = 0;
        constexpr   int PE_OFS_DVL_PE_OFS_DVL_RESET = 0x0;
        // Definitions for ICHB_ICHB::PE_OFS_VTT
        constexpr  XDB::REG_ADDR_TYPE PE_OFS_VTT = 0x160048;
        constexpr   XDB::REG_MASK_TYPE PE_OFS_VTT_PE_OFS_VTT = 0xffff;
        constexpr   int PE_OFS_VTT_PE_OFS_VTT_OFFSET = 0;
        constexpr   int PE_OFS_VTT_PE_OFS_VTT_RESET = 0x0;
        // Definitions for ICHB_ICHB::PE_OFS_CVA
        constexpr  XDB::REG_ADDR_TYPE PE_OFS_CVA = 0x16004c;
        constexpr   XDB::REG_MASK_TYPE PE_OFS_CVA_PE_OFS_CVA = 0xffff;
        constexpr   int PE_OFS_CVA_PE_OFS_CVA_OFFSET = 0;
        constexpr   int PE_OFS_CVA_PE_OFS_CVA_RESET = 0x0;
        // Definitions for ICHB_ICHB::PE_OFS_CVB
        constexpr  XDB::REG_ADDR_TYPE PE_OFS_CVB = 0x160050;
        constexpr   XDB::REG_MASK_TYPE PE_OFS_CVB_PE_OFS_CVB = 0xffff;
        constexpr   int PE_OFS_CVB_PE_OFS_CVB_OFFSET = 0;
        constexpr   int PE_OFS_CVB_PE_OFS_CVB_RESET = 0x0;
        // Definitions for ICHB_ICHB::PE_OFS_CVA_PPMU
        constexpr  XDB::REG_ADDR_TYPE PE_OFS_CVA_PPMU = 0x160054;
        constexpr   XDB::REG_MASK_TYPE PE_OFS_CVA_PPMU_PE_OFS_CVA_PPMU = 0xffff;
        constexpr   int PE_OFS_CVA_PPMU_PE_OFS_CVA_PPMU_OFFSET = 0;
        constexpr   int PE_OFS_CVA_PPMU_PE_OFS_CVA_PPMU_RESET = 0x0;
        // Definitions for ICHB_ICHB::PE_OFS_CVB_PPMU
        constexpr  XDB::REG_ADDR_TYPE PE_OFS_CVB_PPMU = 0x160058;
        constexpr   XDB::REG_MASK_TYPE PE_OFS_CVB_PPMU_PE_OFS_CVB_PPMU = 0xffff;
        constexpr   int PE_OFS_CVB_PPMU_PE_OFS_CVB_PPMU_OFFSET = 0;
        constexpr   int PE_OFS_CVB_PPMU_PE_OFS_CVB_PPMU_RESET = 0x0;
        // Definitions for ICHB_ICHB::PE_OFS_V_FV
        constexpr  XDB::REG_ADDR_TYPE PE_OFS_V_FV = 0x16005c;
        constexpr   XDB::REG_MASK_TYPE PE_OFS_V_FV_PE_OFS_V_FV = 0xffff;
        constexpr   int PE_OFS_V_FV_PE_OFS_V_FV_OFFSET = 0;
        constexpr   int PE_OFS_V_FV_PE_OFS_V_FV_RESET = 0x0;
        // Definitions for ICHB_ICHB::PE_OFS_V_FI
        constexpr  XDB::REG_ADDR_TYPE PE_OFS_V_FI = 0x160060;
        constexpr   XDB::REG_MASK_TYPE PE_OFS_V_FI_PE_OFS_V_FI = 0xffff;
        constexpr   int PE_OFS_V_FI_PE_OFS_V_FI_OFFSET = 0;
        constexpr   int PE_OFS_V_FI_PE_OFS_V_FI_RESET = 0x0;
        // Definitions for ICHB_ICHB::PE_OFS_V_CL_HI
        constexpr  XDB::REG_ADDR_TYPE PE_OFS_V_CL_HI = 0x160064;
        constexpr   XDB::REG_MASK_TYPE PE_OFS_V_CL_HI_PE_OFS_V_CL_HI = 0xffff;
        constexpr   int PE_OFS_V_CL_HI_PE_OFS_V_CL_HI_OFFSET = 0;
        constexpr   int PE_OFS_V_CL_HI_PE_OFS_V_CL_HI_RESET = 0x0;
        // Definitions for ICHB_ICHB::PE_OFS_V_CL_LO
        constexpr  XDB::REG_ADDR_TYPE PE_OFS_V_CL_LO = 0x160068;
        constexpr   XDB::REG_MASK_TYPE PE_OFS_V_CL_LO_PE_OFS_V_CL_LO = 0xffff;
        constexpr   int PE_OFS_V_CL_LO_PE_OFS_V_CL_LO_OFFSET = 0;
        constexpr   int PE_OFS_V_CL_LO_PE_OFS_V_CL_LO_RESET = 0x0;
        // Definitions for ICHB_ICHB::PE_OFS_DAC_CFG0
        constexpr  XDB::REG_ADDR_TYPE PE_OFS_DAC_CFG0 = 0x16006c;
        constexpr   XDB::REG_MASK_TYPE PE_OFS_DAC_CFG0_PE_OFS_DAC_CFG0 = 0xffff;
        constexpr   int PE_OFS_DAC_CFG0_PE_OFS_DAC_CFG0_OFFSET = 0;
        constexpr   int PE_OFS_DAC_CFG0_PE_OFS_DAC_CFG0_RESET = 0x0;
        // Definitions for ICHB_ICHB::PE_OFS_DAC_CFG1
        constexpr  XDB::REG_ADDR_TYPE PE_OFS_DAC_CFG1 = 0x160070;
        constexpr   XDB::REG_MASK_TYPE PE_OFS_DAC_CFG1_PE_OFS_DAC_CFG1 = 0xffff;
        constexpr   int PE_OFS_DAC_CFG1_PE_OFS_DAC_CFG1_OFFSET = 0;
        constexpr   int PE_OFS_DAC_CFG1_PE_OFS_DAC_CFG1_RESET = 0x0;
        // Definitions for ICHB_ICHB::PE_GN_DVH
        constexpr  XDB::REG_ADDR_TYPE PE_GN_DVH = 0x160080;
        constexpr   XDB::REG_MASK_TYPE PE_GN_DVH_PE_GN_DVH = 0xffff;
        constexpr   int PE_GN_DVH_PE_GN_DVH_OFFSET = 0;
        constexpr   int PE_GN_DVH_PE_GN_DVH_RESET = 0x0;
        // Definitions for ICHB_ICHB::PE_GN_DVL
        constexpr  XDB::REG_ADDR_TYPE PE_GN_DVL = 0x160084;
        constexpr   XDB::REG_MASK_TYPE PE_GN_DVL_PE_GN_DVL = 0xffff;
        constexpr   int PE_GN_DVL_PE_GN_DVL_OFFSET = 0;
        constexpr   int PE_GN_DVL_PE_GN_DVL_RESET = 0x0;
        // Definitions for ICHB_ICHB::PE_GN_VTT
        constexpr  XDB::REG_ADDR_TYPE PE_GN_VTT = 0x160088;
        constexpr   XDB::REG_MASK_TYPE PE_GN_VTT_PE_GN_VTT = 0xffff;
        constexpr   int PE_GN_VTT_PE_GN_VTT_OFFSET = 0;
        constexpr   int PE_GN_VTT_PE_GN_VTT_RESET = 0x0;
        // Definitions for ICHB_ICHB::PE_GN_CVA
        constexpr  XDB::REG_ADDR_TYPE PE_GN_CVA = 0x16008c;
        constexpr   XDB::REG_MASK_TYPE PE_GN_CVA_PE_GN_CVA = 0xffff;
        constexpr   int PE_GN_CVA_PE_GN_CVA_OFFSET = 0;
        constexpr   int PE_GN_CVA_PE_GN_CVA_RESET = 0x0;
        // Definitions for ICHB_ICHB::PE_GN_CVB
        constexpr  XDB::REG_ADDR_TYPE PE_GN_CVB = 0x160090;
        constexpr   XDB::REG_MASK_TYPE PE_GN_CVB_PE_GN_CVB = 0xffff;
        constexpr   int PE_GN_CVB_PE_GN_CVB_OFFSET = 0;
        constexpr   int PE_GN_CVB_PE_GN_CVB_RESET = 0x0;
        // Definitions for ICHB_ICHB::PE_GN_CVA_PPMU
        constexpr  XDB::REG_ADDR_TYPE PE_GN_CVA_PPMU = 0x160094;
        constexpr   XDB::REG_MASK_TYPE PE_GN_CVA_PPMU_PE_GN_CVA_PPMU = 0xffff;
        constexpr   int PE_GN_CVA_PPMU_PE_GN_CVA_PPMU_OFFSET = 0;
        constexpr   int PE_GN_CVA_PPMU_PE_GN_CVA_PPMU_RESET = 0x0;
        // Definitions for ICHB_ICHB::PE_GN_CVB_PPMU
        constexpr  XDB::REG_ADDR_TYPE PE_GN_CVB_PPMU = 0x160098;
        constexpr   XDB::REG_MASK_TYPE PE_GN_CVB_PPMU_PE_GN_CVB_PPMU = 0xffff;
        constexpr   int PE_GN_CVB_PPMU_PE_GN_CVB_PPMU_OFFSET = 0;
        constexpr   int PE_GN_CVB_PPMU_PE_GN_CVB_PPMU_RESET = 0x0;
        // Definitions for ICHB_ICHB::PE_GN_V_FV
        constexpr  XDB::REG_ADDR_TYPE PE_GN_V_FV = 0x16009c;
        constexpr   XDB::REG_MASK_TYPE PE_GN_V_FV_PE_GN_V_FV = 0xffff;
        constexpr   int PE_GN_V_FV_PE_GN_V_FV_OFFSET = 0;
        constexpr   int PE_GN_V_FV_PE_GN_V_FV_RESET = 0x0;
        // Definitions for ICHB_ICHB::PE_GN_V_FI
        constexpr  XDB::REG_ADDR_TYPE PE_GN_V_FI = 0x1600a0;
        constexpr   XDB::REG_MASK_TYPE PE_GN_V_FI_PE_GN_V_FI = 0xffff;
        constexpr   int PE_GN_V_FI_PE_GN_V_FI_OFFSET = 0;
        constexpr   int PE_GN_V_FI_PE_GN_V_FI_RESET = 0x0;
        // Definitions for ICHB_ICHB::PE_GN_V_CL_HI
        constexpr  XDB::REG_ADDR_TYPE PE_GN_V_CL_HI = 0x1600a4;
        constexpr   XDB::REG_MASK_TYPE PE_GN_V_CL_HI_PE_GN_V_CL_HI = 0xffff;
        constexpr   int PE_GN_V_CL_HI_PE_GN_V_CL_HI_OFFSET = 0;
        constexpr   int PE_GN_V_CL_HI_PE_GN_V_CL_HI_RESET = 0x0;
        // Definitions for ICHB_ICHB::PE_GN_V_CL_LO
        constexpr  XDB::REG_ADDR_TYPE PE_GN_V_CL_LO = 0x1600a8;
        constexpr   XDB::REG_MASK_TYPE PE_GN_V_CL_LO_PE_GN_V_CL_LO = 0xffff;
        constexpr   int PE_GN_V_CL_LO_PE_GN_V_CL_LO_OFFSET = 0;
        constexpr   int PE_GN_V_CL_LO_PE_GN_V_CL_LO_RESET = 0x0;
        // Definitions for ICHB_ICHB::PE_GN_DAC_CFG0
        constexpr  XDB::REG_ADDR_TYPE PE_GN_DAC_CFG0 = 0x1600ac;
        constexpr   XDB::REG_MASK_TYPE PE_GN_DAC_CFG0_PE_GN_DAC_CFG0 = 0xffff;
        constexpr   int PE_GN_DAC_CFG0_PE_GN_DAC_CFG0_OFFSET = 0;
        constexpr   int PE_GN_DAC_CFG0_PE_GN_DAC_CFG0_RESET = 0x0;
        // Definitions for ICHB_ICHB::PE_GN_DAC_CFG1
        constexpr  XDB::REG_ADDR_TYPE PE_GN_DAC_CFG1 = 0x1600b0;
        constexpr   XDB::REG_MASK_TYPE PE_GN_DAC_CFG1_PE_GN_DAC_CFG1 = 0xffff;
        constexpr   int PE_GN_DAC_CFG1_PE_GN_DAC_CFG1_OFFSET = 0;
        constexpr   int PE_GN_DAC_CFG1_PE_GN_DAC_CFG1_RESET = 0x0;
        // Definitions for ICHB_ICHB::PE_DRV_DIN_T
        constexpr  XDB::REG_ADDR_TYPE PE_DRV_DIN_T = 0x160100;
        constexpr   XDB::REG_MASK_TYPE PE_DRV_DIN_T_PE_D_Z = 0x7;
        constexpr   int PE_DRV_DIN_T_PE_D_Z_OFFSET = 0;
        constexpr   int PE_DRV_DIN_T_PE_D_Z_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_DRV_DIN_T_PE_EN_Z = 0x38;
        constexpr   int PE_DRV_DIN_T_PE_EN_Z_OFFSET = 3;
        constexpr   int PE_DRV_DIN_T_PE_EN_Z_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_DRV_DIN_T_SEL_D_BP = 0xc0;
        constexpr   int PE_DRV_DIN_T_SEL_D_BP_OFFSET = 6;
        constexpr   int PE_DRV_DIN_T_SEL_D_BP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_DRV_DIN_T_SEL_EN_BP = 0x300;
        constexpr   int PE_DRV_DIN_T_SEL_EN_BP_OFFSET = 8;
        constexpr   int PE_DRV_DIN_T_SEL_EN_BP_RESET = 0x0;
        // Definitions for ICHB_ICHB::PE_DRV_CFG
        constexpr  XDB::REG_ADDR_TYPE PE_DRV_CFG = 0x160104;
        constexpr   XDB::REG_MASK_TYPE PE_DRV_CFG_PE_SEL_D = 0xf;
        constexpr   int PE_DRV_CFG_PE_SEL_D_OFFSET = 0;
        constexpr   int PE_DRV_CFG_PE_SEL_D_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_DRV_CFG_PE_SEL_SV_EN = 0x30;
        constexpr   int PE_DRV_CFG_PE_SEL_SV_EN_OFFSET = 4;
        constexpr   int PE_DRV_CFG_PE_SEL_SV_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_DRV_CFG_PE_FAST_HIZ_EN = 0xc0;
        constexpr   int PE_DRV_CFG_PE_FAST_HIZ_EN_OFFSET = 6;
        constexpr   int PE_DRV_CFG_PE_FAST_HIZ_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_DRV_CFG_PE_HIZ_OVRD = 0x300;
        constexpr   int PE_DRV_CFG_PE_HIZ_OVRD_OFFSET = 8;
        constexpr   int PE_DRV_CFG_PE_HIZ_OVRD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_DRV_CFG_PE_SEL_EN_OR = 0xc00;
        constexpr   int PE_DRV_CFG_PE_SEL_EN_OR_OFFSET = 10;
        constexpr   int PE_DRV_CFG_PE_SEL_EN_OR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_DRV_CFG_PE_XOR = 0xe000;
        constexpr   int PE_DRV_CFG_PE_XOR_OFFSET = 13;
        constexpr   int PE_DRV_CFG_PE_XOR_RESET = 0x0;
        // Definitions for ICHB_ICHB::PE_DRV_CNTL
        constexpr  XDB::REG_ADDR_TYPE PE_DRV_CNTL = 0x160108;
        constexpr   XDB::REG_MASK_TYPE PE_DRV_CNTL_PE_SEL_RT_D_CPU = 0x3;
        constexpr   int PE_DRV_CNTL_PE_SEL_RT_D_CPU_OFFSET = 0;
        constexpr   int PE_DRV_CNTL_PE_SEL_RT_D_CPU_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_DRV_CNTL_PE_SEL_RT_EN_CPU = 0xc;
        constexpr   int PE_DRV_CNTL_PE_SEL_RT_EN_CPU_OFFSET = 2;
        constexpr   int PE_DRV_CNTL_PE_SEL_RT_EN_CPU_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_DRV_CNTL_PE_SEL_RT_SV_CPU = 0x30;
        constexpr   int PE_DRV_CNTL_PE_SEL_RT_SV_CPU_OFFSET = 4;
        constexpr   int PE_DRV_CNTL_PE_SEL_RT_SV_CPU_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_DRV_CNTL_PE_DR_MOD = 0xc0;
        constexpr   int PE_DRV_CNTL_PE_DR_MOD_OFFSET = 6;
        constexpr   int PE_DRV_CNTL_PE_DR_MOD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_DRV_CNTL_PE_HLD_D = 0xc00;
        constexpr   int PE_DRV_CNTL_PE_HLD_D_OFFSET = 10;
        constexpr   int PE_DRV_CNTL_PE_HLD_D_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_DRV_CNTL_PE_HLD_EN = 0x3000;
        constexpr   int PE_DRV_CNTL_PE_HLD_EN_OFFSET = 12;
        constexpr   int PE_DRV_CNTL_PE_HLD_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_DRV_CNTL_PE_HLD_SV = 0xc000;
        constexpr   int PE_DRV_CNTL_PE_HLD_SV_OFFSET = 14;
        constexpr   int PE_DRV_CNTL_PE_HLD_SV_RESET = 0x0;
        // Definitions for ICHB_ICHB::PE_D_DSK
        constexpr  XDB::REG_ADDR_TYPE PE_D_DSK = 0x16010c;
        constexpr   XDB::REG_MASK_TYPE PE_D_DSK_PE_D_FD = 0x1f;
        constexpr   int PE_D_DSK_PE_D_FD_OFFSET = 0;
        constexpr   int PE_D_DSK_PE_D_FD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_D_DSK_PE_SEL_D_FD = 0xc0;
        constexpr   int PE_D_DSK_PE_SEL_D_FD_OFFSET = 6;
        constexpr   int PE_D_DSK_PE_SEL_D_FD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_D_DSK_PE_D_CD = 0x3f00;
        constexpr   int PE_D_DSK_PE_D_CD_OFFSET = 8;
        constexpr   int PE_D_DSK_PE_D_CD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_D_DSK_PE_SEL_D_CD = 0xc000;
        constexpr   int PE_D_DSK_PE_SEL_D_CD_OFFSET = 14;
        constexpr   int PE_D_DSK_PE_SEL_D_CD_RESET = 0x0;
        // Definitions for ICHB_ICHB::PE_D_FEAD
        constexpr  XDB::REG_ADDR_TYPE PE_D_FEAD = 0x160110;
        constexpr   XDB::REG_MASK_TYPE PE_D_FEAD_PE_D_FFEA = 0x1f;
        constexpr   int PE_D_FEAD_PE_D_FFEA_OFFSET = 0;
        constexpr   int PE_D_FEAD_PE_D_FFEA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_D_FEAD_PE_SEL_D_FFEA = 0xc0;
        constexpr   int PE_D_FEAD_PE_SEL_D_FFEA_OFFSET = 6;
        constexpr   int PE_D_FEAD_PE_SEL_D_FFEA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_D_FEAD_PE_D_CFEA = 0x3f00;
        constexpr   int PE_D_FEAD_PE_D_CFEA_OFFSET = 8;
        constexpr   int PE_D_FEAD_PE_D_CFEA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_D_FEAD_PE_SEL_D_CFEA = 0xc000;
        constexpr   int PE_D_FEAD_PE_SEL_D_CFEA_OFFSET = 14;
        constexpr   int PE_D_FEAD_PE_SEL_D_CFEA_RESET = 0x0;
        // Definitions for ICHB_ICHB::PE_EN_DSK
        constexpr  XDB::REG_ADDR_TYPE PE_EN_DSK = 0x160114;
        constexpr   XDB::REG_MASK_TYPE PE_EN_DSK_PE_EN_FD = 0x1f;
        constexpr   int PE_EN_DSK_PE_EN_FD_OFFSET = 0;
        constexpr   int PE_EN_DSK_PE_EN_FD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_EN_DSK_PE_SEL_EN_FD = 0xc0;
        constexpr   int PE_EN_DSK_PE_SEL_EN_FD_OFFSET = 6;
        constexpr   int PE_EN_DSK_PE_SEL_EN_FD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_EN_DSK_PE_EN_CD = 0x3f00;
        constexpr   int PE_EN_DSK_PE_EN_CD_OFFSET = 8;
        constexpr   int PE_EN_DSK_PE_EN_CD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_EN_DSK_PE_SEL_EN_CD = 0xc000;
        constexpr   int PE_EN_DSK_PE_SEL_EN_CD_OFFSET = 14;
        constexpr   int PE_EN_DSK_PE_SEL_EN_CD_RESET = 0x0;
        // Definitions for ICHB_ICHB::PE_EN_FEAD
        constexpr  XDB::REG_ADDR_TYPE PE_EN_FEAD = 0x160118;
        constexpr   XDB::REG_MASK_TYPE PE_EN_FEAD_PE_EN_FFEA = 0x1f;
        constexpr   int PE_EN_FEAD_PE_EN_FFEA_OFFSET = 0;
        constexpr   int PE_EN_FEAD_PE_EN_FFEA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_EN_FEAD_PE_SEL_EN_FFEA = 0xc0;
        constexpr   int PE_EN_FEAD_PE_SEL_EN_FFEA_OFFSET = 6;
        constexpr   int PE_EN_FEAD_PE_SEL_EN_FFEA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_EN_FEAD_PE_EN_CFEA = 0x3f00;
        constexpr   int PE_EN_FEAD_PE_EN_CFEA_OFFSET = 8;
        constexpr   int PE_EN_FEAD_PE_EN_CFEA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_EN_FEAD_PE_SEL_EN_CFEA = 0xc000;
        constexpr   int PE_EN_FEAD_PE_SEL_EN_CFEA_OFFSET = 14;
        constexpr   int PE_EN_FEAD_PE_SEL_EN_CFEA_RESET = 0x0;
        // Definitions for ICHB_ICHB::PE_DRV_DOUT_T
        constexpr  XDB::REG_ADDR_TYPE PE_DRV_DOUT_T = 0x16011c;
        constexpr   XDB::REG_MASK_TYPE PE_DRV_DOUT_T_PE_RO_DVL = 0x1f;
        constexpr   int PE_DRV_DOUT_T_PE_RO_DVL_OFFSET = 0;
        constexpr   int PE_DRV_DOUT_T_PE_RO_DVL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_DRV_DOUT_T_PE_RO_DVH = 0x3e0;
        constexpr   int PE_DRV_DOUT_T_PE_RO_DVH_OFFSET = 5;
        constexpr   int PE_DRV_DOUT_T_PE_RO_DVH_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_DRV_DOUT_T_PE_RO_VTT = 0x7c00;
        constexpr   int PE_DRV_DOUT_T_PE_RO_VTT_OFFSET = 10;
        constexpr   int PE_DRV_DOUT_T_PE_RO_VTT_RESET = 0x0;
        // Definitions for ICHB_ICHB::PE_COMP_CFG
        constexpr  XDB::REG_ADDR_TYPE PE_COMP_CFG = 0x160140;
        constexpr   XDB::REG_MASK_TYPE PE_COMP_CFG_PE_COMP_SEL_MU = 0x7;
        constexpr   int PE_COMP_CFG_PE_COMP_SEL_MU_OFFSET = 0;
        constexpr   int PE_COMP_CFG_PE_COMP_SEL_MU_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_COMP_CFG_PE_COMP_SEL_CH_MUX = 0x30;
        constexpr   int PE_COMP_CFG_PE_COMP_SEL_CH_MUX_OFFSET = 4;
        constexpr   int PE_COMP_CFG_PE_COMP_SEL_CH_MUX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_COMP_CFG_PE_SEL_CPU_COMP = 0xc0;
        constexpr   int PE_COMP_CFG_PE_SEL_CPU_COMP_OFFSET = 6;
        constexpr   int PE_COMP_CFG_PE_SEL_CPU_COMP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_COMP_CFG_PE_CPU_COMP = 0x700;
        constexpr   int PE_COMP_CFG_PE_CPU_COMP_OFFSET = 8;
        constexpr   int PE_COMP_CFG_PE_CPU_COMP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_COMP_CFG_PE_COMP_BP = 0x1800;
        constexpr   int PE_COMP_CFG_PE_COMP_BP_OFFSET = 11;
        constexpr   int PE_COMP_CFG_PE_COMP_BP_RESET = 0x0;
        // Definitions for ICHB_ICHB::PE_COMP_A_DSK
        constexpr  XDB::REG_ADDR_TYPE PE_COMP_A_DSK = 0x160144;
        constexpr   XDB::REG_MASK_TYPE PE_COMP_A_DSK_PE_COMP_A_FD = 0x1f;
        constexpr   int PE_COMP_A_DSK_PE_COMP_A_FD_OFFSET = 0;
        constexpr   int PE_COMP_A_DSK_PE_COMP_A_FD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_COMP_A_DSK_PE_SEL_COMP_A_FD = 0xc0;
        constexpr   int PE_COMP_A_DSK_PE_SEL_COMP_A_FD_OFFSET = 6;
        constexpr   int PE_COMP_A_DSK_PE_SEL_COMP_A_FD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_COMP_A_DSK_PE_COMP_A_CD = 0x3f00;
        constexpr   int PE_COMP_A_DSK_PE_COMP_A_CD_OFFSET = 8;
        constexpr   int PE_COMP_A_DSK_PE_COMP_A_CD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_COMP_A_DSK_PE_SEL_COMP_A_CD = 0xc000;
        constexpr   int PE_COMP_A_DSK_PE_SEL_COMP_A_CD_OFFSET = 14;
        constexpr   int PE_COMP_A_DSK_PE_SEL_COMP_A_CD_RESET = 0x0;
        // Definitions for ICHB_ICHB::PE_COMP_A_FEAD
        constexpr  XDB::REG_ADDR_TYPE PE_COMP_A_FEAD = 0x160148;
        constexpr   XDB::REG_MASK_TYPE PE_COMP_A_FEAD_PE_COMP_A_FFEA = 0x3f;
        constexpr   int PE_COMP_A_FEAD_PE_COMP_A_FFEA_OFFSET = 0;
        constexpr   int PE_COMP_A_FEAD_PE_COMP_A_FFEA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_COMP_A_FEAD_PE_SEL_COMP_A_FFEA = 0x180;
        constexpr   int PE_COMP_A_FEAD_PE_SEL_COMP_A_FFEA_OFFSET = 7;
        constexpr   int PE_COMP_A_FEAD_PE_SEL_COMP_A_FFEA_RESET = 0x0;
        // Definitions for ICHB_ICHB::PE_COMP_B_DSK
        constexpr  XDB::REG_ADDR_TYPE PE_COMP_B_DSK = 0x16014c;
        constexpr   XDB::REG_MASK_TYPE PE_COMP_B_DSK_PE_COMP_B_FD = 0x1f;
        constexpr   int PE_COMP_B_DSK_PE_COMP_B_FD_OFFSET = 0;
        constexpr   int PE_COMP_B_DSK_PE_COMP_B_FD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_COMP_B_DSK_PE_SEL_COMP_B_FD = 0xc0;
        constexpr   int PE_COMP_B_DSK_PE_SEL_COMP_B_FD_OFFSET = 6;
        constexpr   int PE_COMP_B_DSK_PE_SEL_COMP_B_FD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_COMP_B_DSK_PE_COMP_B_CD = 0x3f00;
        constexpr   int PE_COMP_B_DSK_PE_COMP_B_CD_OFFSET = 8;
        constexpr   int PE_COMP_B_DSK_PE_COMP_B_CD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_COMP_B_DSK_PE_SEL_COMP_B_CD = 0xc000;
        constexpr   int PE_COMP_B_DSK_PE_SEL_COMP_B_CD_OFFSET = 14;
        constexpr   int PE_COMP_B_DSK_PE_SEL_COMP_B_CD_RESET = 0x0;
        // Definitions for ICHB_ICHB::PE_COMP_B_FEAD
        constexpr  XDB::REG_ADDR_TYPE PE_COMP_B_FEAD = 0x160150;
        constexpr   XDB::REG_MASK_TYPE PE_COMP_B_FEAD_PE_COMP_B_FFEA = 0x3f;
        constexpr   int PE_COMP_B_FEAD_PE_COMP_B_FFEA_OFFSET = 0;
        constexpr   int PE_COMP_B_FEAD_PE_COMP_B_FFEA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_COMP_B_FEAD_PE_SEL_COMP_B_FFEA = 0x180;
        constexpr   int PE_COMP_B_FEAD_PE_SEL_COMP_B_FFEA_OFFSET = 7;
        constexpr   int PE_COMP_B_FEAD_PE_SEL_COMP_B_FFEA_RESET = 0x0;
        // Definitions for ICHB_ICHB::PE_COMP_DIAG
        constexpr  XDB::REG_ADDR_TYPE PE_COMP_DIAG = 0x160154;
        constexpr   XDB::REG_MASK_TYPE PE_COMP_DIAG_PE_RING_OSC = 0x7f;
        constexpr   int PE_COMP_DIAG_PE_RING_OSC_OFFSET = 0;
        constexpr   int PE_COMP_DIAG_PE_RING_OSC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_COMP_DIAG_PE_CPU_PULSE = 0x180;
        constexpr   int PE_COMP_DIAG_PE_CPU_PULSE_OFFSET = 7;
        constexpr   int PE_COMP_DIAG_PE_CPU_PULSE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_COMP_DIAG_PE_SEL_MU_RT = 0xf000;
        constexpr   int PE_COMP_DIAG_PE_SEL_MU_RT_OFFSET = 12;
        constexpr   int PE_COMP_DIAG_PE_SEL_MU_RT_RESET = 0x0;
        // Definitions for ICHB_ICHB::PE_PPMU_CFG
        constexpr  XDB::REG_ADDR_TYPE PE_PPMU_CFG = 0x160180;
        constexpr   XDB::REG_MASK_TYPE PE_PPMU_CFG_PE_FI_FV = 0x3;
        constexpr   int PE_PPMU_CFG_PE_FI_FV_OFFSET = 0;
        constexpr   int PE_PPMU_CFG_PE_FI_FV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_PPMU_CFG_PE_MI_MV = 0xc;
        constexpr   int PE_PPMU_CFG_PE_MI_MV_OFFSET = 2;
        constexpr   int PE_PPMU_CFG_PE_MI_MV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_PPMU_CFG_PE_PPMU_LOOP = 0x30;
        constexpr   int PE_PPMU_CFG_PE_PPMU_LOOP_OFFSET = 4;
        constexpr   int PE_PPMU_CFG_PE_PPMU_LOOP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_PPMU_CFG_PE_PPMU_SEL_MU = 0xc0;
        constexpr   int PE_PPMU_CFG_PE_PPMU_SEL_MU_OFFSET = 6;
        constexpr   int PE_PPMU_CFG_PE_PPMU_SEL_MU_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_PPMU_CFG_PE_PPMU_SEL_MV = 0x300;
        constexpr   int PE_PPMU_CFG_PE_PPMU_SEL_MV_OFFSET = 8;
        constexpr   int PE_PPMU_CFG_PE_PPMU_SEL_MV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_PPMU_CFG_PE_CL_EN = 0xc00;
        constexpr   int PE_PPMU_CFG_PE_CL_EN_OFFSET = 10;
        constexpr   int PE_PPMU_CFG_PE_CL_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_PPMU_CFG_PE_PPMU_EN = 0x3000;
        constexpr   int PE_PPMU_CFG_PE_PPMU_EN_OFFSET = 12;
        constexpr   int PE_PPMU_CFG_PE_PPMU_EN_RESET = 0x0;
        // Definitions for ICHB_ICHB::PE_PPMU_IR
        constexpr  XDB::REG_ADDR_TYPE PE_PPMU_IR = 0x160184;
        constexpr   XDB::REG_MASK_TYPE PE_PPMU_IR_PE_PPMU_IR = 0x1ff;
        constexpr   int PE_PPMU_IR_PE_PPMU_IR_OFFSET = 0;
        constexpr   int PE_PPMU_IR_PE_PPMU_IR_RESET = 0x0;
        // Definitions for ICHB_ICHB::PE_PPMU_EXT_F_S
        constexpr  XDB::REG_ADDR_TYPE PE_PPMU_EXT_F_S = 0x160188;
        constexpr   XDB::REG_MASK_TYPE PE_PPMU_EXT_F_S_EN_EXT_F = 0x3;
        constexpr   int PE_PPMU_EXT_F_S_EN_EXT_F_OFFSET = 0;
        constexpr   int PE_PPMU_EXT_F_S_EN_EXT_F_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_PPMU_EXT_F_S_EN_EXT_SENSE = 0xc;
        constexpr   int PE_PPMU_EXT_F_S_EN_EXT_SENSE_OFFSET = 2;
        constexpr   int PE_PPMU_EXT_F_S_EN_EXT_SENSE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_PPMU_EXT_F_S_SEL_EXT_SENSE = 0x30;
        constexpr   int PE_PPMU_EXT_F_S_SEL_EXT_SENSE_OFFSET = 4;
        constexpr   int PE_PPMU_EXT_F_S_SEL_EXT_SENSE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_PPMU_EXT_F_S_SEL_EXT_DAC = 0xc0;
        constexpr   int PE_PPMU_EXT_F_S_SEL_EXT_DAC_OFFSET = 6;
        constexpr   int PE_PPMU_EXT_F_S_SEL_EXT_DAC_RESET = 0x0;
        // Definitions for ICHB_ICHB::PE_PPMU_DIAG
        constexpr  XDB::REG_ADDR_TYPE PE_PPMU_DIAG = 0x16018c;
        constexpr   XDB::REG_MASK_TYPE PE_PPMU_DIAG_MU_DIAG = 0x1f;
        constexpr   int PE_PPMU_DIAG_MU_DIAG_OFFSET = 0;
        constexpr   int PE_PPMU_DIAG_MU_DIAG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_PPMU_DIAG_SEL_MU_DIAG = 0xc0;
        constexpr   int PE_PPMU_DIAG_SEL_MU_DIAG_OFFSET = 6;
        constexpr   int PE_PPMU_DIAG_SEL_MU_DIAG_RESET = 0x0;
        // Definitions for ICHB_ICHB::PE_PPMU_VR
        constexpr  XDB::REG_ADDR_TYPE PE_PPMU_VR = 0x160190;
        constexpr   XDB::REG_MASK_TYPE PE_PPMU_VR_VR_DRV = 0x7;
        constexpr   int PE_PPMU_VR_VR_DRV_OFFSET = 0;
        constexpr   int PE_PPMU_VR_VR_DRV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_PPMU_VR_VR_COMP = 0x38;
        constexpr   int PE_PPMU_VR_VR_COMP_OFFSET = 3;
        constexpr   int PE_PPMU_VR_VR_COMP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_PPMU_VR_VR_FV = 0x1c0;
        constexpr   int PE_PPMU_VR_VR_FV_OFFSET = 6;
        constexpr   int PE_PPMU_VR_VR_FV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_PPMU_VR_VR_PPMU = 0xe00;
        constexpr   int PE_PPMU_VR_VR_PPMU_OFFSET = 9;
        constexpr   int PE_PPMU_VR_VR_PPMU_RESET = 0x0;
        // Definitions for ICHB_ICHB::PE_CENT_MNTR
        constexpr  XDB::REG_ADDR_TYPE PE_CENT_MNTR = 0x1601c0;
        constexpr   XDB::REG_MASK_TYPE PE_CENT_MNTR_PE_MON_OE = 0x3;
        constexpr   int PE_CENT_MNTR_PE_MON_OE_OFFSET = 0;
        constexpr   int PE_CENT_MNTR_PE_MON_OE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CENT_MNTR_PE_SEL_MON = 0xc;
        constexpr   int PE_CENT_MNTR_PE_SEL_MON_OFFSET = 2;
        constexpr   int PE_CENT_MNTR_PE_SEL_MON_RESET = 0x0;
        // Definitions for ICHB_ICHB::PE_CPU_FORCE
        constexpr  XDB::REG_ADDR_TYPE PE_CPU_FORCE = 0x1601c4;
        constexpr   XDB::REG_MASK_TYPE PE_CPU_FORCE_PE_CPU_D = 0x3;
        constexpr   int PE_CPU_FORCE_PE_CPU_D_OFFSET = 0;
        constexpr   int PE_CPU_FORCE_PE_CPU_D_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CPU_FORCE_PE_CPU_EN = 0xc;
        constexpr   int PE_CPU_FORCE_PE_CPU_EN_OFFSET = 2;
        constexpr   int PE_CPU_FORCE_PE_CPU_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CPU_FORCE_PE_CPU_SV = 0x30;
        constexpr   int PE_CPU_FORCE_PE_CPU_SV_OFFSET = 4;
        constexpr   int PE_CPU_FORCE_PE_CPU_SV_RESET = 0x0;
        // Definitions for ICHB_ICHB::PE_PLL
        constexpr  XDB::REG_ADDR_TYPE PE_PLL = 0x1601c8;
        constexpr   XDB::REG_MASK_TYPE PE_PLL_PE_PLL_Z = 0x7;
        constexpr   int PE_PLL_PE_PLL_Z_OFFSET = 0;
        constexpr   int PE_PLL_PE_PLL_Z_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_PLL_PE_V_SWNG = 0x38;
        constexpr   int PE_PLL_PE_V_SWNG_OFFSET = 3;
        constexpr   int PE_PLL_PE_V_SWNG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_PLL_PE_F_CLMP = 0x1c0;
        constexpr   int PE_PLL_PE_F_CLMP_OFFSET = 6;
        constexpr   int PE_PLL_PE_F_CLMP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_PLL_PE_PLL_DIS = 0x600;
        constexpr   int PE_PLL_PE_PLL_DIS_OFFSET = 9;
        constexpr   int PE_PLL_PE_PLL_DIS_RESET = 0x0;
        // Definitions for ICHB_ICHB::PE_RST
        constexpr  XDB::REG_ADDR_TYPE PE_RST = 0x1601cc;
        constexpr   XDB::REG_MASK_TYPE PE_RST_PE_RST = 0xffff;
        constexpr   int PE_RST_PE_RST_OFFSET = 0;
        constexpr   int PE_RST_PE_RST_RESET = 0x0;
        // Definitions for ICHB_ICHB::PE_DIE_ID
        constexpr  XDB::REG_ADDR_TYPE PE_DIE_ID = 0x1601fc;
        constexpr   XDB::REG_MASK_TYPE PE_DIE_ID_PE_DIE_ID = 0xffff;
        constexpr   int PE_DIE_ID_PE_DIE_ID_OFFSET = 0;
        constexpr   int PE_DIE_ID_PE_DIE_ID_RESET = 0x0;
        // Definitions for ICHB_ICHB::PE_LOOP_EN
        constexpr  XDB::REG_ADDR_TYPE PE_LOOP_EN = 0x1601d0;
        constexpr   XDB::REG_MASK_TYPE PE_LOOP_EN_PE_LOOP_EN = 0x1;
        constexpr   int PE_LOOP_EN_PE_LOOP_EN_OFFSET = 0;
        constexpr   int PE_LOOP_EN_PE_LOOP_EN_RESET = 0x0;
        // Definitions for ICHB_ICHB::PE_UPPER_DAC_CAL
        constexpr  XDB::REG_ADDR_TYPE PE_UPPER_DAC_CAL = 0x160358;
        constexpr   XDB::REG_MASK_TYPE PE_UPPER_DAC_CAL_PE_UPPER_DAC_CAL = 0xffff;
        constexpr   int PE_UPPER_DAC_CAL_PE_UPPER_DAC_CAL_OFFSET = 0;
        constexpr   int PE_UPPER_DAC_CAL_PE_UPPER_DAC_CAL_RESET = 0x0;
        // Definitions for ICHB_ICHB::PE_MID_DAC_CAL
        constexpr  XDB::REG_ADDR_TYPE PE_MID_DAC_CAL = 0x16035c;
        constexpr   XDB::REG_MASK_TYPE PE_MID_DAC_CAL_PE_MID_DAC_CAL = 0xffff;
        constexpr   int PE_MID_DAC_CAL_PE_MID_DAC_CAL_OFFSET = 0;
        constexpr   int PE_MID_DAC_CAL_PE_MID_DAC_CAL_RESET = 0x0;
      // End Module ICHB
      // Begin Module ICHC
        // Definitions for ICHC_ICHC::IC_PE_PMU_RNG_CTL
        constexpr  XDB::REG_ADDR_TYPE IC_PE_PMU_RNG_CTL = 0x170400;
        constexpr   XDB::REG_MASK_TYPE IC_PE_PMU_RNG_CTL_IC_PE_PMU_RNG_CTL = 0xf;
        constexpr   int IC_PE_PMU_RNG_CTL_IC_PE_PMU_RNG_CTL_OFFSET = 0;
        constexpr   int IC_PE_PMU_RNG_CTL_IC_PE_PMU_RNG_CTL_RESET = 0x0;
        // Definitions for ICHC_ICHC::IC_PE_OFS_CVA_PPMU_RNGD
        constexpr  XDB::REG_ADDR_TYPE IC_PE_OFS_CVA_PPMU_RNGD = 0x170000;
        constexpr   XDB::REG_MASK_TYPE IC_PE_OFS_CVA_PPMU_RNGD_IC_PE_OFS_CVA_PPMU_RNGD = 0xffff;
        constexpr   int IC_PE_OFS_CVA_PPMU_RNGD_IC_PE_OFS_CVA_PPMU_RNGD_OFFSET = 0;
        constexpr   int IC_PE_OFS_CVA_PPMU_RNGD_IC_PE_OFS_CVA_PPMU_RNGD_RESET = 0x0;
        // Definitions for ICHC_ICHC::IC_PE_OFS_CVB_PPMU_RNGD
        constexpr  XDB::REG_ADDR_TYPE IC_PE_OFS_CVB_PPMU_RNGD = 0x170080;
        constexpr   XDB::REG_MASK_TYPE IC_PE_OFS_CVB_PPMU_RNGD_IC_PE_OFS_CVB_PPMU_RNGD = 0xffff;
        constexpr   int IC_PE_OFS_CVB_PPMU_RNGD_IC_PE_OFS_CVB_PPMU_RNGD_OFFSET = 0;
        constexpr   int IC_PE_OFS_CVB_PPMU_RNGD_IC_PE_OFS_CVB_PPMU_RNGD_RESET = 0x0;
        // Definitions for ICHC_ICHC::IC_PE_OFS_V_FV_RNGD
        constexpr  XDB::REG_ADDR_TYPE IC_PE_OFS_V_FV_RNGD = 0x170100;
        constexpr   XDB::REG_MASK_TYPE IC_PE_OFS_V_FV_RNGD_IC_PE_OFS_V_FV_RNGD = 0xffff;
        constexpr   int IC_PE_OFS_V_FV_RNGD_IC_PE_OFS_V_FV_RNGD_OFFSET = 0;
        constexpr   int IC_PE_OFS_V_FV_RNGD_IC_PE_OFS_V_FV_RNGD_RESET = 0x0;
        // Definitions for ICHC_ICHC::IC_PE_OFS_V_FI_RNGD
        constexpr  XDB::REG_ADDR_TYPE IC_PE_OFS_V_FI_RNGD = 0x170180;
        constexpr   XDB::REG_MASK_TYPE IC_PE_OFS_V_FI_RNGD_IC_PE_OFS_V_FI_RNGD = 0xffff;
        constexpr   int IC_PE_OFS_V_FI_RNGD_IC_PE_OFS_V_FI_RNGD_OFFSET = 0;
        constexpr   int IC_PE_OFS_V_FI_RNGD_IC_PE_OFS_V_FI_RNGD_RESET = 0x0;
        // Definitions for ICHC_ICHC::IC_PE_GN_CVA_PPMU_RNGD
        constexpr  XDB::REG_ADDR_TYPE IC_PE_GN_CVA_PPMU_RNGD = 0x170200;
        constexpr   XDB::REG_MASK_TYPE IC_PE_GN_CVA_PPMU_RNGD_IC_PE_GN_CVA_PPMU_RNGD = 0xffff;
        constexpr   int IC_PE_GN_CVA_PPMU_RNGD_IC_PE_GN_CVA_PPMU_RNGD_OFFSET = 0;
        constexpr   int IC_PE_GN_CVA_PPMU_RNGD_IC_PE_GN_CVA_PPMU_RNGD_RESET = 0x0;
        // Definitions for ICHC_ICHC::IC_PE_GN_CVB_PPMU_RNGD
        constexpr  XDB::REG_ADDR_TYPE IC_PE_GN_CVB_PPMU_RNGD = 0x170280;
        constexpr   XDB::REG_MASK_TYPE IC_PE_GN_CVB_PPMU_RNGD_IC_PE_GN_CVB_PPMU_RNGD = 0xffff;
        constexpr   int IC_PE_GN_CVB_PPMU_RNGD_IC_PE_GN_CVB_PPMU_RNGD_OFFSET = 0;
        constexpr   int IC_PE_GN_CVB_PPMU_RNGD_IC_PE_GN_CVB_PPMU_RNGD_RESET = 0x0;
        // Definitions for ICHC_ICHC::IC_PE_GN_V_FV_RNGD
        constexpr  XDB::REG_ADDR_TYPE IC_PE_GN_V_FV_RNGD = 0x170300;
        constexpr   XDB::REG_MASK_TYPE IC_PE_GN_V_FV_RNGD_IC_PE_GN_V_FV_RNGD = 0xffff;
        constexpr   int IC_PE_GN_V_FV_RNGD_IC_PE_GN_V_FV_RNGD_OFFSET = 0;
        constexpr   int IC_PE_GN_V_FV_RNGD_IC_PE_GN_V_FV_RNGD_RESET = 0x0;
        // Definitions for ICHC_ICHC::IC_PE_GN_V_FI_RNGD
        constexpr  XDB::REG_ADDR_TYPE IC_PE_GN_V_FI_RNGD = 0x170380;
        constexpr   XDB::REG_MASK_TYPE IC_PE_GN_V_FI_RNGD_IC_PE_GN_V_FI_RNGD = 0xffff;
        constexpr   int IC_PE_GN_V_FI_RNGD_IC_PE_GN_V_FI_RNGD_OFFSET = 0;
        constexpr   int IC_PE_GN_V_FI_RNGD_IC_PE_GN_V_FI_RNGD_RESET = 0x0;
        // End Module ICHC
#ifdef INSTALL_REGTABLE
        void installRegTable(XDB::RegisterTable *tbl) {
            XDB::RegisterTable &myRegs = tbl->addLevel("DPIN96_IC");
            // Module ICSys
            myRegs.add(new XDB::RegisterInfo("ANS_ADC_CAL_RLY_CNTL", ANS_ADC_CAL_RLY_CNTL, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("ANS_ADC_DAT", ANS_ADC_DAT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("ANS_ADC_IN_RLY_CNTL", ANS_ADC_IN_RLY_CNTL, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("ANS_ADC_STRT", ANS_ADC_STRT, 0, 0x1),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(ANS_ADC_STRT_ANS_ADC_STRT), static_cast<unsigned int>(ANS_ADC_STRT_ANS_ADC_STRT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_CSR", IC_ADC_CSR, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_BI_EVENT_IN_CTRL", IC_BI_EVENT_IN_CTRL, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_BI_EVENT_OUT_CTRL", IC_BI_EVENT_OUT_CTRL, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_CH_REG", IC_CH_REG, 0, 0x1fff));
            myRegs.add(new XDB::RegisterInfo("IC_COUNT_GLOBAL_SF", IC_COUNT_GLOBAL_SF, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_COUNT_LOCAL_SF", IC_COUNT_LOCAL_SF, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_COUNT_LOCAL_SF_OMNI0", IC_COUNT_LOCAL_SF_OMNI0, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_COUNT_LOCAL_SF_OMNI1", IC_COUNT_LOCAL_SF_OMNI1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_DELAY_EN", IC_DELAY_EN, 0, 0x7ff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(IC_DELAY_EN_IC_DELAY_EN), static_cast<unsigned int>(IC_DELAY_EN_IC_DELAY_EN), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IC_EVENT_GLOBAL_CSR", IC_EVENT_GLOBAL_CSR, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_EVENT_GLOBAL_STAT", IC_EVENT_GLOBAL_STAT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_EVENT_GLOBAL_STAT_1", IC_EVENT_GLOBAL_STAT_1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_GSF_COLLECTOR_CSR", IC_GSF_COLLECTOR_CSR, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("IC_INV", IC_INV, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("IC_OMNI_URAM_INIT_CSR", IC_OMNI_URAM_INIT_CSR, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("IC_PE_GRP_SEL", IC_PE_GRP_SEL, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("IC_PG_STOP", IC_PG_STOP, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("IC_PG_STRT", IC_PG_STRT, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("IC_RST", IC_RST, 0, 0x1003f),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(IC_RST_IC_RST_GLB), static_cast<unsigned int>(IC_RST_IC_RST_GLB),
                           "W", static_cast<unsigned int>(IC_RST_IC_RST_IC), static_cast<unsigned int>(IC_RST_IC_RST_IC),
                           "W", static_cast<unsigned int>(IC_RST_IC_RST_PG), static_cast<unsigned int>(IC_RST_IC_RST_PG),
                           "W", static_cast<unsigned int>(IC_RST_IC_RST_PE), static_cast<unsigned int>(IC_RST_IC_RST_PE),
                           "W", static_cast<unsigned int>(IC_RST_IC_RST_ANLG), static_cast<unsigned int>(IC_RST_IC_RST_ANLG),
                           "W", static_cast<unsigned int>(IC_RST_IC_RST_EEPROM), static_cast<unsigned int>(IC_RST_IC_RST_EEPROM),
                           "W", static_cast<unsigned int>(IC_RST_IC_DISABLE_PCLK), static_cast<unsigned int>(IC_RST_IC_DISABLE_PCLK), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IC_SF_BRD_LOOP_EN", IC_SF_BRD_LOOP_EN, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("IC_SF_PIPE_DPTH", IC_SF_PIPE_DPTH, 0, 0x1ffffff));
            myRegs.add(new XDB::RegisterInfo("IC_SRDS_BSY", IC_SRDS_BSY, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("IC_TIMER1", IC_TIMER1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_TIMER2", IC_TIMER2, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_TIMER3", IC_TIMER3, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_TIMER3_RST", IC_TIMER3_RST, 0, 0x1),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(IC_TIMER3_RST_IC_TIMER3_RST), static_cast<unsigned int>(IC_TIMER3_RST_IC_TIMER3_RST), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IC_TMU_FC_RANGE", IC_TMU_FC_RANGE, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_TMU_FC_START", IC_TMU_FC_START, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("IC_TMU_FC_STATUS", IC_TMU_FC_STATUS, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_TMU_FC_VALUE", IC_TMU_FC_VALUE, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_TMU_INTC_START", IC_TMU_INTC_START, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("IC_TMU_INTC_STATUS", IC_TMU_INTC_STATUS, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_TMU_INTC_VALUE", IC_TMU_INTC_VALUE, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_TMU_SEL_A", IC_TMU_SEL_A, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_TMU_SEL_B", IC_TMU_SEL_B, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_VMC0_EVENT_IO_CTRL", IC_VMC0_EVENT_IO_CTRL, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_VMC0_EVENT_IO_CTRL_1", IC_VMC0_EVENT_IO_CTRL_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_VMC1_EVENT_IO_CTRL", IC_VMC1_EVENT_IO_CTRL, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_VMC1_EVENT_IO_CTRL_1", IC_VMC1_EVENT_IO_CTRL_1, 0, 0xffffffff));
            // Module ICVPM
            myRegs.add(new XDB::RegisterInfo("IC_VP_MAP_RAM", IC_VP_MAP_RAM, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("IC_VP_MAP_RAM1", IC_VP_MAP_RAM1, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("IC_VP_MAP_RAM2", IC_VP_MAP_RAM2, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("IC_VP_MAP_RAM3", IC_VP_MAP_RAM3, 0, 0xffffff));
            // Module ICEPP
            myRegs.add(new XDB::RegisterInfo("IC_EE_RD_DATA", IC_EE_RD_DATA, 0, 0x0));
            // Module ICHA
            myRegs.add(new XDB::RegisterInfo("IC_BUS_CFG", IC_BUS_CFG, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("IC_CH_ACTIVE", IC_CH_ACTIVE, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_DCM_SCRAM_CSR0", IC_DCM_SCRAM_CSR0, 0, 0x3fff));
            myRegs.add(new XDB::RegisterInfo("IC_DCM_SCRAM_CSR1", IC_DCM_SCRAM_CSR1, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("IC_DCM_SCRAM_CURR_LENGTH", IC_DCM_SCRAM_CURR_LENGTH, 0, 0xfff80));
            myRegs.add(new XDB::RegisterInfo("IC_DCM_SCRAM_PSB_ENABLE", IC_DCM_SCRAM_PSB_ENABLE, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_DCM_SCRAM_PSB_ENABLE2", IC_DCM_SCRAM_PSB_ENABLE2, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_DCM_SCRAM_REMAP_VALUE", IC_DCM_SCRAM_REMAP_VALUE, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("IC_DCM_SCRAM_REMAP_VALUE2", IC_DCM_SCRAM_REMAP_VALUE2, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("IC_DCM_SCRAM_XFER_LENGTH", IC_DCM_SCRAM_XFER_LENGTH, 0, 0xfff80));
            myRegs.add(new XDB::RegisterInfo("IC_DCM_TRANSFER_CSR0", IC_DCM_TRANSFER_CSR0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_EE_ADDR", IC_EE_ADDR, 0, 0x3fffff));
            myRegs.add(new XDB::RegisterInfo("IC_EE_DATA", IC_EE_DATA, 0, 0xffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(IC_EE_DATA_IC_EE_DATA), static_cast<unsigned int>(IC_EE_DATA_IC_EE_DATA), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IC_EE_SEC", IC_EE_SEC, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_EE_SEC_STRT", IC_EE_SEC_STRT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_EE_SEC_SZ", IC_EE_SEC_SZ, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_FW_REV", IC_FW_REV, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_MASTER_CRC32", IC_MASTER_CRC32, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_PE_CNT", IC_PE_CNT, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_PMU_CFG", IC_PMU_CFG, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_PMU_I_RNG", IC_PMU_I_RNG, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_PMU_SEL", IC_PMU_SEL, 0, 0x7f));
            myRegs.add(new XDB::RegisterInfo("IC_PMU_V_RNG", IC_PMU_V_RNG, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_REV", IC_REV, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_SCOP_TP1", IC_SCOP_TP1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_SCOP_TP2", IC_SCOP_TP2, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_SIGNAL_ID", IC_SIGNAL_ID, 0, 0x1fff));
            myRegs.add(new XDB::RegisterInfo("IC_SITE_ID", IC_SITE_ID, 0, 0x1ff));
            myRegs.add(new XDB::RegisterInfo("IC_SITE_QUAL", IC_SITE_QUAL, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_VPM_XFER_CONTROL", IC_VPM_XFER_CONTROL, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("IC_VPM_XFER_DEST0", IC_VPM_XFER_DEST0, 0, 0x7ffffc));
            myRegs.add(new XDB::RegisterInfo("IC_VPM_XFER_DEST1", IC_VPM_XFER_DEST1, 0, 0x7ffffc));
            // Module ICHB
            myRegs.add(new XDB::RegisterInfo("PE_CENT_MNTR", PE_CENT_MNTR, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("PE_COMP_A_DSK", PE_COMP_A_DSK, 0, 0xffdf));
            myRegs.add(new XDB::RegisterInfo("PE_COMP_A_FEAD", PE_COMP_A_FEAD, 0, 0x1bf));
            myRegs.add(new XDB::RegisterInfo("PE_COMP_B_DSK", PE_COMP_B_DSK, 0, 0xffdf));
            myRegs.add(new XDB::RegisterInfo("PE_COMP_B_FEAD", PE_COMP_B_FEAD, 0, 0x1bf));
            myRegs.add(new XDB::RegisterInfo("PE_COMP_CFG", PE_COMP_CFG, 0, 0x1ff7));
            myRegs.add(new XDB::RegisterInfo("PE_COMP_DIAG", PE_COMP_DIAG, 0, 0xf1ff));
            myRegs.add(new XDB::RegisterInfo("PE_CPU_FORCE", PE_CPU_FORCE, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("PE_DIE_ID", PE_DIE_ID, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("PE_DRV_CFG", PE_DRV_CFG, 0, 0xefff));
            myRegs.add(new XDB::RegisterInfo("PE_DRV_CNTL", PE_DRV_CNTL, 0, 0xfcff));
            myRegs.add(new XDB::RegisterInfo("PE_DRV_DIN_T", PE_DRV_DIN_T, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("PE_DRV_DOUT_T", PE_DRV_DOUT_T, 0, 0x7fff));
            myRegs.add(new XDB::RegisterInfo("PE_D_DSK", PE_D_DSK, 0, 0xffdf));
            myRegs.add(new XDB::RegisterInfo("PE_D_FEAD", PE_D_FEAD, 0, 0xffdf));
            myRegs.add(new XDB::RegisterInfo("PE_EN_DSK", PE_EN_DSK, 0, 0xffdf));
            myRegs.add(new XDB::RegisterInfo("PE_EN_FEAD", PE_EN_FEAD, 0, 0xffdf));
            myRegs.add(new XDB::RegisterInfo("PE_GN_CVA", PE_GN_CVA, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PE_GN_CVA_PPMU", PE_GN_CVA_PPMU, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PE_GN_CVB", PE_GN_CVB, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PE_GN_CVB_PPMU", PE_GN_CVB_PPMU, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PE_GN_DAC_CFG0", PE_GN_DAC_CFG0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PE_GN_DAC_CFG1", PE_GN_DAC_CFG1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PE_GN_DVH", PE_GN_DVH, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PE_GN_DVL", PE_GN_DVL, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PE_GN_VTT", PE_GN_VTT, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PE_GN_V_CL_HI", PE_GN_V_CL_HI, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PE_GN_V_CL_LO", PE_GN_V_CL_LO, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PE_GN_V_FI", PE_GN_V_FI, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PE_GN_V_FV", PE_GN_V_FV, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PE_LOOP_EN", PE_LOOP_EN, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PE_LVL_CVA", PE_LVL_CVA, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PE_LVL_CVA_PPMU", PE_LVL_CVA_PPMU, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PE_LVL_CVB", PE_LVL_CVB, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PE_LVL_CVB_PPMU", PE_LVL_CVB_PPMU, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PE_LVL_DAC_CFG0", PE_LVL_DAC_CFG0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PE_LVL_DAC_CFG1", PE_LVL_DAC_CFG1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PE_LVL_DVH", PE_LVL_DVH, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PE_LVL_DVL", PE_LVL_DVL, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PE_LVL_VTT", PE_LVL_VTT, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PE_LVL_V_CL_HI", PE_LVL_V_CL_HI, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PE_LVL_V_CL_LO", PE_LVL_V_CL_LO, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PE_LVL_V_FI", PE_LVL_V_FI, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PE_LVL_V_FV", PE_LVL_V_FV, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PE_MID_DAC_CAL", PE_MID_DAC_CAL, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PE_OFS_CVA", PE_OFS_CVA, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PE_OFS_CVA_PPMU", PE_OFS_CVA_PPMU, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PE_OFS_CVB", PE_OFS_CVB, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PE_OFS_CVB_PPMU", PE_OFS_CVB_PPMU, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PE_OFS_DAC_CFG0", PE_OFS_DAC_CFG0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PE_OFS_DAC_CFG1", PE_OFS_DAC_CFG1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PE_OFS_DVH", PE_OFS_DVH, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PE_OFS_DVL", PE_OFS_DVL, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PE_OFS_VTT", PE_OFS_VTT, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PE_OFS_V_CL_HI", PE_OFS_V_CL_HI, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PE_OFS_V_CL_LO", PE_OFS_V_CL_LO, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PE_OFS_V_FI", PE_OFS_V_FI, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PE_OFS_V_FV", PE_OFS_V_FV, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PE_PLL", PE_PLL, 0, 0x7ff));
            myRegs.add(new XDB::RegisterInfo("PE_PPMU_CFG", PE_PPMU_CFG, 0, 0x3fff));
            myRegs.add(new XDB::RegisterInfo("PE_PPMU_DIAG", PE_PPMU_DIAG, 0, 0xdf));
            myRegs.add(new XDB::RegisterInfo("PE_PPMU_EXT_F_S", PE_PPMU_EXT_F_S, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("PE_PPMU_IR", PE_PPMU_IR, 0, 0x1ff));
            myRegs.add(new XDB::RegisterInfo("PE_PPMU_VR", PE_PPMU_VR, 0, 0xfff));
            myRegs.add(new XDB::RegisterInfo("PE_RST", PE_RST, 0, 0xffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(PE_RST_PE_RST), static_cast<unsigned int>(PE_RST_PE_RST), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("PE_UPPER_DAC_CAL", PE_UPPER_DAC_CAL, 0, 0xffff));
            // Module ICHC
            myRegs.add(new XDB::RegisterInfo("IC_PE_GN_CVA_PPMU_RNGD", IC_PE_GN_CVA_PPMU_RNGD, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_PE_GN_CVB_PPMU_RNGD", IC_PE_GN_CVB_PPMU_RNGD, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_PE_GN_V_FI_RNGD", IC_PE_GN_V_FI_RNGD, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_PE_GN_V_FV_RNGD", IC_PE_GN_V_FV_RNGD, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_PE_OFS_CVA_PPMU_RNGD", IC_PE_OFS_CVA_PPMU_RNGD, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_PE_OFS_CVB_PPMU_RNGD", IC_PE_OFS_CVB_PPMU_RNGD, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_PE_OFS_V_FI_RNGD", IC_PE_OFS_V_FI_RNGD, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_PE_OFS_V_FV_RNGD", IC_PE_OFS_V_FV_RNGD, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_PE_PMU_RNG_CTL", IC_PE_PMU_RNG_CTL, 0, 0xf));
        }
#endif // INSTALL_REGTABLE
      } // End DPIN96_IC
      namespace DPIN96_IC_32MEG { 
     // Begin Module ICHA_32meg
        // Definitions for ICHA_32meg_ICHA_32meg::IC_FIFO_STATUS
        constexpr  XDB::REG_ADDR_TYPE IC_FIFO_STATUS = 0x15007c;
        constexpr   XDB::REG_MASK_TYPE IC_FIFO_STATUS_IC_FIFO_STATUS = 0xffff;
        constexpr   int IC_FIFO_STATUS_IC_FIFO_STATUS_OFFSET = 0;
        constexpr   int IC_FIFO_STATUS_IC_FIFO_STATUS_RESET = 0x0;
        // Definitions for ICHA_32meg_ICHA_32meg::IC_FIFO_DEPTH
        constexpr  XDB::REG_ADDR_TYPE IC_FIFO_DEPTH = 0x150074;
        constexpr   XDB::REG_MASK_TYPE IC_FIFO_DEPTH_IC_FIFO_DEPTH = 0xff;
        constexpr   int IC_FIFO_DEPTH_IC_FIFO_DEPTH_OFFSET = 0;
        constexpr   int IC_FIFO_DEPTH_IC_FIFO_DEPTH_RESET = 0x0;
        // Definitions for ICHA_32meg_ICHA_32meg::IC_MEAS_CSR
        constexpr  XDB::REG_ADDR_TYPE IC_MEAS_CSR = 0x150028;
        constexpr   XDB::REG_MASK_TYPE IC_MEAS_CSR_IC_MEAS_CSR = 0xfff;
        constexpr   int IC_MEAS_CSR_IC_MEAS_CSR_OFFSET = 0;
        constexpr   int IC_MEAS_CSR_IC_MEAS_CSR_RESET = 0x0;
        // Definitions for ICHA_32meg_ICHA_32meg::IC_MEAS_DLY
        constexpr  XDB::REG_ADDR_TYPE IC_MEAS_DLY = 0x150030;
        constexpr   XDB::REG_MASK_TYPE IC_MEAS_DLY_IC_MEAS_DLY = 0xfffff;
        constexpr   int IC_MEAS_DLY_IC_MEAS_DLY_OFFSET = 0;
        constexpr   int IC_MEAS_DLY_IC_MEAS_DLY_RESET = 0x0;
        // Definitions for ICHA_32meg_ICHA_32meg::IC_MEAS_CH_MAP
        constexpr  XDB::REG_ADDR_TYPE IC_MEAS_CH_MAP = 0x150034;
        constexpr   XDB::REG_MASK_TYPE IC_MEAS_CH_MAP_IC_MEAS_CH_MAP = 0xffffffff;
        constexpr   int IC_MEAS_CH_MAP_IC_MEAS_CH_MAP_OFFSET = 0;
        constexpr   int IC_MEAS_CH_MAP_IC_MEAS_CH_MAP_RESET = 0x0;
      // End Module ICHA_32meg
      // Begin Module ICSys_32meg
        // Definitions for ICSys_32meg_ICSys_32meg::IC_TSSR_CSR
        constexpr  XDB::REG_ADDR_TYPE IC_TSSR_CSR = 0x100134;
        constexpr   XDB::REG_MASK_TYPE IC_TSSR_CSR_IC_TSSR_CSR = 0xffffffff;
        constexpr   int IC_TSSR_CSR_IC_TSSR_CSR_OFFSET = 0;
        constexpr   int IC_TSSR_CSR_IC_TSSR_CSR_RESET = 0x0;
        // Definitions for ICSys_32meg_ICSys_32meg::IC_TSSR_MEMORY_SIZE
        constexpr  XDB::REG_ADDR_TYPE IC_TSSR_MEMORY_SIZE = 0x100138;
        constexpr   XDB::REG_MASK_TYPE IC_TSSR_MEMORY_SIZE_IC_TSSR_MEMORY_SIZE = 0xffffffff;
        constexpr   int IC_TSSR_MEMORY_SIZE_IC_TSSR_MEMORY_SIZE_OFFSET = 0;
        constexpr   int IC_TSSR_MEMORY_SIZE_IC_TSSR_MEMORY_SIZE_RESET = 0x0;
        // Definitions for ICSys_32meg_ICSys_32meg::IC_TSSR_FSET_MAP
        constexpr  XDB::REG_ADDR_TYPE IC_TSSR_FSET_MAP = 0x100140;
        constexpr   XDB::REG_MASK_TYPE IC_TSSR_FSET_MAP_IC_TSSR_FSET_MAP = 0xffffffff;
        constexpr   int IC_TSSR_FSET_MAP_IC_TSSR_FSET_MAP_OFFSET = 0;
        constexpr   int IC_TSSR_FSET_MAP_IC_TSSR_FSET_MAP_RESET = 0x0;
        // Definitions for ICSys_32meg_ICSys_32meg::IC_TSSR_TSET_MAP
        constexpr  XDB::REG_ADDR_TYPE IC_TSSR_TSET_MAP = 0x100160;
        constexpr   XDB::REG_MASK_TYPE IC_TSSR_TSET_MAP_IC_TSSR_TSET_MAP = 0xffffffff;
        constexpr   int IC_TSSR_TSET_MAP_IC_TSSR_TSET_MAP_OFFSET = 0;
        constexpr   int IC_TSSR_TSET_MAP_IC_TSSR_TSET_MAP_RESET = 0x0;
        // End Module ICSys_32meg
#ifdef INSTALL_REGTABLE
        void installRegTable(XDB::RegisterTable *tbl) {
            XDB::RegisterTable &myRegs = tbl->addLevel("DPIN96_IC_32MEG");
            // Module ICHA_32meg
            myRegs.add(new XDB::RegisterInfo("IC_FIFO_DEPTH", IC_FIFO_DEPTH, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("IC_FIFO_STATUS", IC_FIFO_STATUS, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_MEAS_CH_MAP", IC_MEAS_CH_MAP, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_MEAS_CSR", IC_MEAS_CSR, 0, 0xfff));
            myRegs.add(new XDB::RegisterInfo("IC_MEAS_DLY", IC_MEAS_DLY, 0, 0xfffff));
            // Module ICSys_32meg
            myRegs.add(new XDB::RegisterInfo("IC_TSSR_CSR", IC_TSSR_CSR, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_TSSR_FSET_MAP", IC_TSSR_FSET_MAP, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_TSSR_MEMORY_SIZE", IC_TSSR_MEMORY_SIZE, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_TSSR_TSET_MAP", IC_TSSR_TSET_MAP, 0, 0xffffffff));
        }
#endif // INSTALL_REGTABLE
      } // End DPIN96_IC_32MEG
      namespace VMC_64MEG { 
     // Begin Module VMC_VLOAD_64Meg
        // Definitions for VMC_VLOAD_64Meg_VMC_VLOAD_64Meg::VMC_VLD_PTR
        constexpr  XDB::REG_ADDR_TYPE VMC_VLD_PTR = 0x4010;
        constexpr   XDB::REG_MASK_TYPE VMC_VLD_PTR_VMC_VLD_PTR = 0x3ffffff;
        constexpr   int VMC_VLD_PTR_VMC_VLD_PTR_OFFSET = 0;
        constexpr   int VMC_VLD_PTR_VMC_VLD_PTR_RESET = 0x0;
        // Definitions for VMC_VLOAD_64Meg_VMC_VLOAD_64Meg::VMC_VLD_COUNT_EXPECT
        constexpr  XDB::REG_ADDR_TYPE VMC_VLD_COUNT_EXPECT = 0x4018;
        constexpr   XDB::REG_MASK_TYPE VMC_VLD_COUNT_EXPECT_VMC_VLD_COUNT_EXPECT = 0x3ffffff;
        constexpr   int VMC_VLD_COUNT_EXPECT_VMC_VLD_COUNT_EXPECT_OFFSET = 0;
        constexpr   int VMC_VLD_COUNT_EXPECT_VMC_VLD_COUNT_EXPECT_RESET = 0x0;
        // Definitions for VMC_VLOAD_64Meg_VMC_VLOAD_64Meg::VMC_VLD_COUNT_ACTUAL
        constexpr  XDB::REG_ADDR_TYPE VMC_VLD_COUNT_ACTUAL = 0x401c;
        constexpr   XDB::REG_MASK_TYPE VMC_VLD_COUNT_ACTUAL_VMC_VLD_COUNT_ACTUAL = 0x3ffffff;
        constexpr   int VMC_VLD_COUNT_ACTUAL_VMC_VLD_COUNT_ACTUAL_OFFSET = 0;
        constexpr   int VMC_VLD_COUNT_ACTUAL_VMC_VLD_COUNT_ACTUAL_RESET = 0x0;
        // Definitions for VMC_VLOAD_64Meg_VMC_VLOAD_64Meg::VMC_VLD_BAD_HDR_COUNT
        constexpr  XDB::REG_ADDR_TYPE VMC_VLD_BAD_HDR_COUNT = 0x4020;
        constexpr   XDB::REG_MASK_TYPE VMC_VLD_BAD_HDR_COUNT_VMC_VLD_BAD_HDR_COUNT = 0x3ffffff;
        constexpr   int VMC_VLD_BAD_HDR_COUNT_VMC_VLD_BAD_HDR_COUNT_OFFSET = 0;
        constexpr   int VMC_VLD_BAD_HDR_COUNT_VMC_VLD_BAD_HDR_COUNT_RESET = 0x0;
        // Definitions for VMC_VLOAD_64Meg_VMC_VLOAD_64Meg::VMC_VLD_BAD_HDR_1ST_ERR
        constexpr  XDB::REG_ADDR_TYPE VMC_VLD_BAD_HDR_1ST_ERR = 0x4028;
        constexpr   XDB::REG_MASK_TYPE VMC_VLD_BAD_HDR_1ST_ERR_VMC_VLD_BAD_HDR_1ST_ERR = 0x3ffffff;
        constexpr   int VMC_VLD_BAD_HDR_1ST_ERR_VMC_VLD_BAD_HDR_1ST_ERR_OFFSET = 0;
        constexpr   int VMC_VLD_BAD_HDR_1ST_ERR_VMC_VLD_BAD_HDR_1ST_ERR_RESET = 0x0;
        // Definitions for VMC_VLOAD_64Meg_VMC_VLOAD_64Meg::VMC_VLD_BAD_CRC16_COUNT
        constexpr  XDB::REG_ADDR_TYPE VMC_VLD_BAD_CRC16_COUNT = 0x4024;
        constexpr   XDB::REG_MASK_TYPE VMC_VLD_BAD_CRC16_COUNT_VMC_VLD_BAD_CRC16_COUNT = 0x3ffffff;
        constexpr   int VMC_VLD_BAD_CRC16_COUNT_VMC_VLD_BAD_CRC16_COUNT_OFFSET = 0;
        constexpr   int VMC_VLD_BAD_CRC16_COUNT_VMC_VLD_BAD_CRC16_COUNT_RESET = 0x0;
        // Definitions for VMC_VLOAD_64Meg_VMC_VLOAD_64Meg::VMC_VLD_BAD_CRC16_1ST_ERR
        constexpr  XDB::REG_ADDR_TYPE VMC_VLD_BAD_CRC16_1ST_ERR = 0x402c;
        constexpr   XDB::REG_MASK_TYPE VMC_VLD_BAD_CRC16_1ST_ERR_VMC_VLD_BAD_CRC16_1ST_ERR = 0x3ffffff;
        constexpr   int VMC_VLD_BAD_CRC16_1ST_ERR_VMC_VLD_BAD_CRC16_1ST_ERR_OFFSET = 0;
        constexpr   int VMC_VLD_BAD_CRC16_1ST_ERR_VMC_VLD_BAD_CRC16_1ST_ERR_RESET = 0x0;
        // Definitions for VMC_VLOAD_64Meg_VMC_VLOAD_64Meg::VMC_VLC_CSR
        constexpr  XDB::REG_ADDR_TYPE VMC_VLC_CSR = 0x4080;
        constexpr   XDB::REG_MASK_TYPE VMC_VLC_CSR_VMC_VLC_CSR = 0xffffffff;
        constexpr   int VMC_VLC_CSR_VMC_VLC_CSR_OFFSET = 0;
        constexpr   int VMC_VLC_CSR_VMC_VLC_CSR_RESET = 0x0;
      // End Module VMC_VLOAD_64Meg
      // Begin Module VMC_VMM_64Meg
        // Definitions for VMC_VMM_64Meg_VMC_VMM_64Meg::VMC_VMM_START_PTR
        constexpr  XDB::REG_ADDR_TYPE VMC_VMM_START_PTR = 0x4f54;
        constexpr   XDB::REG_MASK_TYPE VMC_VMM_START_PTR_VMC_VMM_START_PTR = 0x3ffffff;
        constexpr   int VMC_VMM_START_PTR_VMC_VMM_START_PTR_OFFSET = 0;
        constexpr   int VMC_VMM_START_PTR_VMC_VMM_START_PTR_RESET = 0x0;
        // Definitions for VMC_VMM_64Meg_VMC_VMM_64Meg::VMC_VMM_STOP_PTR
        constexpr  XDB::REG_ADDR_TYPE VMC_VMM_STOP_PTR = 0x4f58;
        constexpr   XDB::REG_MASK_TYPE VMC_VMM_STOP_PTR_VMC_VMM_STOP_PTR = 0x3ffffff;
        constexpr   int VMC_VMM_STOP_PTR_VMC_VMM_STOP_PTR_OFFSET = 0;
        constexpr   int VMC_VMM_STOP_PTR_VMC_VMM_STOP_PTR_RESET = 0x0;
        // Definitions for VMC_VMM_64Meg_VMC_VMM_64Meg::VMC_VMM_MEM_ERR_CNT
        constexpr  XDB::REG_ADDR_TYPE VMC_VMM_MEM_ERR_CNT = 0x4f60;
        constexpr   XDB::REG_MASK_TYPE VMC_VMM_MEM_ERR_CNT_VMC_VMM_MEM_ERR_CNT = 0x3ffffff;
        constexpr   int VMC_VMM_MEM_ERR_CNT_VMC_VMM_MEM_ERR_CNT_OFFSET = 0;
        constexpr   int VMC_VMM_MEM_ERR_CNT_VMC_VMM_MEM_ERR_CNT_RESET = 0x0;
        // Definitions for VMC_VMM_64Meg_VMC_VMM_64Meg::VMC_VMM_ERR_ADDR
        constexpr  XDB::REG_ADDR_TYPE VMC_VMM_ERR_ADDR = 0x4f64;
        constexpr   XDB::REG_MASK_TYPE VMC_VMM_ERR_ADDR_VMC_VMM_ERR_ADDR = 0x3ffffff;
        constexpr   int VMC_VMM_ERR_ADDR_VMC_VMM_ERR_ADDR_OFFSET = 0;
        constexpr   int VMC_VMM_ERR_ADDR_VMC_VMM_ERR_ADDR_RESET = 0x0;
      // End Module VMC_VMM_64Meg
      // Begin Module VMC_SEQ_64Meg
        // Definitions for VMC_SEQ_64Meg_VMC_SEQ_64Meg::VMC_PVC_RUN_PTR
        constexpr  XDB::REG_ADDR_TYPE VMC_PVC_RUN_PTR = 0x2010;
        constexpr   XDB::REG_MASK_TYPE VMC_PVC_RUN_PTR_VMC_PVC_RUN_PTR = 0x3ffffff;
        constexpr   int VMC_PVC_RUN_PTR_VMC_PVC_RUN_PTR_OFFSET = 0;
        constexpr   int VMC_PVC_RUN_PTR_VMC_PVC_RUN_PTR_RESET = 0x0;
        // Definitions for VMC_SEQ_64Meg_VMC_SEQ_64Meg::VMC_PVC_RUN_BASE
        constexpr  XDB::REG_ADDR_TYPE VMC_PVC_RUN_BASE = 0x2014;
        constexpr   XDB::REG_MASK_TYPE VMC_PVC_RUN_BASE_VMC_PVC_RUN_BASE = 0x3ffffc0;
        constexpr   int VMC_PVC_RUN_BASE_VMC_PVC_RUN_BASE_OFFSET = 6;
        constexpr   int VMC_PVC_RUN_BASE_VMC_PVC_RUN_BASE_RESET = 0x0;
        // Definitions for VMC_SEQ_64Meg_VMC_SEQ_64Meg::VMC_SEQ_CURR_IPTR
        constexpr  XDB::REG_ADDR_TYPE VMC_SEQ_CURR_IPTR = 0x201c;
        constexpr   XDB::REG_MASK_TYPE VMC_SEQ_CURR_IPTR_VMC_SEQ_CURR_IPTR = 0xffffffff;
        constexpr   int VMC_SEQ_CURR_IPTR_VMC_SEQ_CURR_IPTR_OFFSET = 0;
        constexpr   int VMC_SEQ_CURR_IPTR_VMC_SEQ_CURR_IPTR_RESET = 0x0;
        // Definitions for VMC_SEQ_64Meg_VMC_SEQ_64Meg::VMC_SEQ_GOTO_PTR_4
        constexpr  XDB::REG_ADDR_TYPE VMC_SEQ_GOTO_PTR_4 = 0x2050;
        constexpr   XDB::REG_MASK_TYPE VMC_SEQ_GOTO_PTR_4_VMC_SEQ_GOTO_PTR_4 = 0x3ffffff;
        constexpr   int VMC_SEQ_GOTO_PTR_4_VMC_SEQ_GOTO_PTR_4_OFFSET = 0;
        constexpr   int VMC_SEQ_GOTO_PTR_4_VMC_SEQ_GOTO_PTR_4_RESET = 0x0;
        // Definitions for VMC_SEQ_64Meg_VMC_SEQ_64Meg::VMC_SEQ_GOTO_PTR_5
        constexpr  XDB::REG_ADDR_TYPE VMC_SEQ_GOTO_PTR_5 = 0x2054;
        constexpr   XDB::REG_MASK_TYPE VMC_SEQ_GOTO_PTR_5_VMC_SEQ_GOTO_PTR_5 = 0x3ffffff;
        constexpr   int VMC_SEQ_GOTO_PTR_5_VMC_SEQ_GOTO_PTR_5_OFFSET = 0;
        constexpr   int VMC_SEQ_GOTO_PTR_5_VMC_SEQ_GOTO_PTR_5_RESET = 0x0;
        // Definitions for VMC_SEQ_64Meg_VMC_SEQ_64Meg::VMC_SEQ_GOTO_PTR_6
        constexpr  XDB::REG_ADDR_TYPE VMC_SEQ_GOTO_PTR_6 = 0x2058;
        constexpr   XDB::REG_MASK_TYPE VMC_SEQ_GOTO_PTR_6_VMC_SEQ_GOTO_PTR_6 = 0x3ffffff;
        constexpr   int VMC_SEQ_GOTO_PTR_6_VMC_SEQ_GOTO_PTR_6_OFFSET = 0;
        constexpr   int VMC_SEQ_GOTO_PTR_6_VMC_SEQ_GOTO_PTR_6_RESET = 0x0;
        // Definitions for VMC_SEQ_64Meg_VMC_SEQ_64Meg::VMC_SEQ_GOTO_PTR_7
        constexpr  XDB::REG_ADDR_TYPE VMC_SEQ_GOTO_PTR_7 = 0x205c;
        constexpr   XDB::REG_MASK_TYPE VMC_SEQ_GOTO_PTR_7_VMC_SEQ_GOTO_PTR_7 = 0x3ffffff;
        constexpr   int VMC_SEQ_GOTO_PTR_7_VMC_SEQ_GOTO_PTR_7_OFFSET = 0;
        constexpr   int VMC_SEQ_GOTO_PTR_7_VMC_SEQ_GOTO_PTR_7_RESET = 0x0;
        // End Module VMC_SEQ_64Meg
#ifdef INSTALL_REGTABLE
        void installRegTable(XDB::RegisterTable *tbl) {
            XDB::RegisterTable &myRegs = tbl->addLevel("VMC_64MEG");
            // Module VMC_VLOAD_64Meg
            myRegs.add(new XDB::RegisterInfo("VMC_VLC_CSR", VMC_VLC_CSR, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_VLD_BAD_CRC16_1ST_ERR", VMC_VLD_BAD_CRC16_1ST_ERR, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("VMC_VLD_BAD_CRC16_COUNT", VMC_VLD_BAD_CRC16_COUNT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("VMC_VLD_BAD_HDR_1ST_ERR", VMC_VLD_BAD_HDR_1ST_ERR, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("VMC_VLD_BAD_HDR_COUNT", VMC_VLD_BAD_HDR_COUNT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("VMC_VLD_COUNT_ACTUAL", VMC_VLD_COUNT_ACTUAL, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("VMC_VLD_COUNT_EXPECT", VMC_VLD_COUNT_EXPECT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("VMC_VLD_PTR", VMC_VLD_PTR, 0, 0x3ffffff));
            // Module VMC_VMM_64Meg
            myRegs.add(new XDB::RegisterInfo("VMC_VMM_ERR_ADDR", VMC_VMM_ERR_ADDR, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("VMC_VMM_MEM_ERR_CNT", VMC_VMM_MEM_ERR_CNT, 0, 0x3ffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_VMM_START_PTR", VMC_VMM_START_PTR, 0, 0x3ffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_VMM_STOP_PTR", VMC_VMM_STOP_PTR, 0, 0x3ffffff));
            // Module VMC_SEQ_64Meg
            myRegs.add(new XDB::RegisterInfo("VMC_PVC_RUN_BASE", VMC_PVC_RUN_BASE, 0, 0x3ffffc0));
            myRegs.add(new XDB::RegisterInfo("VMC_PVC_RUN_PTR", VMC_PVC_RUN_PTR, 0, 0x3ffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_SEQ_CURR_IPTR", VMC_SEQ_CURR_IPTR, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_SEQ_GOTO_PTR_4", VMC_SEQ_GOTO_PTR_4, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("VMC_SEQ_GOTO_PTR_5", VMC_SEQ_GOTO_PTR_5, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("VMC_SEQ_GOTO_PTR_6", VMC_SEQ_GOTO_PTR_6, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("VMC_SEQ_GOTO_PTR_7", VMC_SEQ_GOTO_PTR_7, 0, 0x0));
        }
#endif // INSTALL_REGTABLE
      } // End VMC_64MEG
      namespace DPIN96_VMC { 
     // Begin Module VMC
        // Definitions for VMC_VMC::VMC_RST_0
        constexpr  XDB::REG_ADDR_TYPE VMC_RST_0 = 0x80000;
        constexpr   XDB::REG_MASK_TYPE VMC_RST_0_VMC_RST = 0x7;
        constexpr   int VMC_RST_0_VMC_RST_OFFSET = 0;
        constexpr   int VMC_RST_0_VMC_RST_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_FW_REV_0
        constexpr  XDB::REG_ADDR_TYPE VMC_FW_REV_0 = 0x80004;
        constexpr   XDB::REG_MASK_TYPE VMC_FW_REV_0_VMC_FW_REV = 0xffffff;
        constexpr   int VMC_FW_REV_0_VMC_FW_REV_OFFSET = 0;
        constexpr   int VMC_FW_REV_0_VMC_FW_REV_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_TEST_REG_0
        constexpr  XDB::REG_ADDR_TYPE VMC_TEST_REG_0 = 0x80008;
        constexpr   XDB::REG_MASK_TYPE VMC_TEST_REG_0_VMC_TEST_REG = 0xffffffff;
        constexpr   int VMC_TEST_REG_0_VMC_TEST_REG_OFFSET = 0;
        constexpr   int VMC_TEST_REG_0_VMC_TEST_REG_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_TEST_POINT_REG_0
        constexpr  XDB::REG_ADDR_TYPE VMC_TEST_POINT_REG_0 = 0x8000c;
        constexpr   XDB::REG_MASK_TYPE VMC_TEST_POINT_REG_0_VMC_TEST_POINT_REG = 0x1;
        constexpr   int VMC_TEST_POINT_REG_0_VMC_TEST_POINT_REG_OFFSET = 0;
        constexpr   int VMC_TEST_POINT_REG_0_VMC_TEST_POINT_REG_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_SIGNAL_ID_0
        constexpr  XDB::REG_ADDR_TYPE VMC_SIGNAL_ID_0 = 0x81000;
        constexpr   XDB::REG_MASK_TYPE VMC_SIGNAL_ID_0_VMC_SIGNAL_ID = 0x1fff;
        constexpr   int VMC_SIGNAL_ID_0_VMC_SIGNAL_ID_OFFSET = 0;
        constexpr   int VMC_SIGNAL_ID_0_VMC_SIGNAL_ID_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_SITE_ID_0
        constexpr  XDB::REG_ADDR_TYPE VMC_SITE_ID_0 = 0x81100;
        constexpr   XDB::REG_MASK_TYPE VMC_SITE_ID_0_VMC_SITE_ID = 0x1ff;
        constexpr   int VMC_SITE_ID_0_VMC_SITE_ID_OFFSET = 0;
        constexpr   int VMC_SITE_ID_0_VMC_SITE_ID_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_SCAN_CFG_BUS_0
        constexpr  XDB::REG_ADDR_TYPE VMC_SCAN_CFG_BUS_0 = 0x81800;
        constexpr   XDB::REG_MASK_TYPE VMC_SCAN_CFG_BUS_0_VMC_SCAN_CFG_BUS = 0xffff;
        constexpr   int VMC_SCAN_CFG_BUS_0_VMC_SCAN_CFG_BUS_OFFSET = 0;
        constexpr   int VMC_SCAN_CFG_BUS_0_VMC_SCAN_CFG_BUS_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_VGEN_CSR_0
        constexpr  XDB::REG_ADDR_TYPE VMC_VGEN_CSR_0 = 0x82000;
        constexpr   XDB::REG_MASK_TYPE VMC_VGEN_CSR_0_VMC_VGEN_CSR = 0xffffffff;
        constexpr   int VMC_VGEN_CSR_0_VMC_VGEN_CSR_OFFSET = 0;
        constexpr   int VMC_VGEN_CSR_0_VMC_VGEN_CSR_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_VGEN_CACHE_STATUS_0
        constexpr  XDB::REG_ADDR_TYPE VMC_VGEN_CACHE_STATUS_0 = 0x82004;
        constexpr   XDB::REG_MASK_TYPE VMC_VGEN_CACHE_STATUS_0_VMC_VGEN_CACHE_STATUS = 0xffffffff;
        constexpr   int VMC_VGEN_CACHE_STATUS_0_VMC_VGEN_CACHE_STATUS_OFFSET = 0;
        constexpr   int VMC_VGEN_CACHE_STATUS_0_VMC_VGEN_CACHE_STATUS_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_VGEN_CSR2_0
        constexpr  XDB::REG_ADDR_TYPE VMC_VGEN_CSR2_0 = 0x82008;
        constexpr   XDB::REG_MASK_TYPE VMC_VGEN_CSR2_0_VMC_VGEN_CSR2 = 0xffffffff;
        constexpr   int VMC_VGEN_CSR2_0_VMC_VGEN_CSR2_OFFSET = 0;
        constexpr   int VMC_VGEN_CSR2_0_VMC_VGEN_CSR2_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_VGEN_STAT_0
        constexpr  XDB::REG_ADDR_TYPE VMC_VGEN_STAT_0 = 0x8200c;
        constexpr   XDB::REG_MASK_TYPE VMC_VGEN_STAT_0_VMC_VGEN_STAT = 0xffffffff;
        constexpr   int VMC_VGEN_STAT_0_VMC_VGEN_STAT_OFFSET = 0;
        constexpr   int VMC_VGEN_STAT_0_VMC_VGEN_STAT_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_PVC_RUN_PTR_0
        constexpr  XDB::REG_ADDR_TYPE VMC_PVC_RUN_PTR_0 = 0x82010;
        constexpr   XDB::REG_MASK_TYPE VMC_PVC_RUN_PTR_0_VMC_PVC_RUN_PTR = 0x1ffffff;
        constexpr   int VMC_PVC_RUN_PTR_0_VMC_PVC_RUN_PTR_OFFSET = 0;
        constexpr   int VMC_PVC_RUN_PTR_0_VMC_PVC_RUN_PTR_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_PVC_RUN_BASE_0
        constexpr  XDB::REG_ADDR_TYPE VMC_PVC_RUN_BASE_0 = 0x82014;
        constexpr   XDB::REG_MASK_TYPE VMC_PVC_RUN_BASE_0_VMC_PVC_RUN_BASE = 0x1ffffc0;
        constexpr   int VMC_PVC_RUN_BASE_0_VMC_PVC_RUN_BASE_OFFSET = 6;
        constexpr   int VMC_PVC_RUN_BASE_0_VMC_PVC_RUN_BASE_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_SEQ_IPTR_CHKSUM_0
        constexpr  XDB::REG_ADDR_TYPE VMC_SEQ_IPTR_CHKSUM_0 = 0x82018;
        constexpr   XDB::REG_MASK_TYPE VMC_SEQ_IPTR_CHKSUM_0_VMC_SEQ_IPTR_CHKSUM = 0xffffffff;
        constexpr   int VMC_SEQ_IPTR_CHKSUM_0_VMC_SEQ_IPTR_CHKSUM_OFFSET = 0;
        constexpr   int VMC_SEQ_IPTR_CHKSUM_0_VMC_SEQ_IPTR_CHKSUM_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_SEQ_CURR_IPTR_0
        constexpr  XDB::REG_ADDR_TYPE VMC_SEQ_CURR_IPTR_0 = 0x8201c;
        constexpr   XDB::REG_MASK_TYPE VMC_SEQ_CURR_IPTR_0_VMC_SEQ_CURR_IPTR = 0xffffffff;
        constexpr   int VMC_SEQ_CURR_IPTR_0_VMC_SEQ_CURR_IPTR_OFFSET = 0;
        constexpr   int VMC_SEQ_CURR_IPTR_0_VMC_SEQ_CURR_IPTR_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_SEQ_GOTO_PTR_4_0
        constexpr  XDB::REG_ADDR_TYPE VMC_SEQ_GOTO_PTR_4_0 = 0x82050;
        constexpr   XDB::REG_MASK_TYPE VMC_SEQ_GOTO_PTR_4_0_VMC_SEQ_GOTO_PTR_4 = 0x1ffffff;
        constexpr   int VMC_SEQ_GOTO_PTR_4_0_VMC_SEQ_GOTO_PTR_4_OFFSET = 0;
        constexpr   int VMC_SEQ_GOTO_PTR_4_0_VMC_SEQ_GOTO_PTR_4_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_SEQ_GOTO_PTR_5_0
        constexpr  XDB::REG_ADDR_TYPE VMC_SEQ_GOTO_PTR_5_0 = 0x82054;
        constexpr   XDB::REG_MASK_TYPE VMC_SEQ_GOTO_PTR_5_0_VMC_SEQ_GOTO_PTR_5 = 0x1ffffff;
        constexpr   int VMC_SEQ_GOTO_PTR_5_0_VMC_SEQ_GOTO_PTR_5_OFFSET = 0;
        constexpr   int VMC_SEQ_GOTO_PTR_5_0_VMC_SEQ_GOTO_PTR_5_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_SEQ_GOTO_PTR_6_0
        constexpr  XDB::REG_ADDR_TYPE VMC_SEQ_GOTO_PTR_6_0 = 0x82058;
        constexpr   XDB::REG_MASK_TYPE VMC_SEQ_GOTO_PTR_6_0_VMC_SEQ_GOTO_PTR_6 = 0x1ffffff;
        constexpr   int VMC_SEQ_GOTO_PTR_6_0_VMC_SEQ_GOTO_PTR_6_OFFSET = 0;
        constexpr   int VMC_SEQ_GOTO_PTR_6_0_VMC_SEQ_GOTO_PTR_6_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_SEQ_GOTO_PTR_7_0
        constexpr  XDB::REG_ADDR_TYPE VMC_SEQ_GOTO_PTR_7_0 = 0x8205c;
        constexpr   XDB::REG_MASK_TYPE VMC_SEQ_GOTO_PTR_7_0_VMC_SEQ_GOTO_PTR_7 = 0x1ffffff;
        constexpr   int VMC_SEQ_GOTO_PTR_7_0_VMC_SEQ_GOTO_PTR_7_OFFSET = 0;
        constexpr   int VMC_SEQ_GOTO_PTR_7_0_VMC_SEQ_GOTO_PTR_7_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_SCAN_ID_0
        constexpr  XDB::REG_ADDR_TYPE VMC_SCAN_ID_0 = 0x82200;
        constexpr   XDB::REG_MASK_TYPE VMC_SCAN_ID_0_VMC_SCAN_ID = 0x3f;
        constexpr   int VMC_SCAN_ID_0_VMC_SCAN_ID_OFFSET = 0;
        constexpr   int VMC_SCAN_ID_0_VMC_SCAN_ID_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_SCAN_CSR_0
        constexpr  XDB::REG_ADDR_TYPE VMC_SCAN_CSR_0 = 0x83100;
        constexpr   XDB::REG_MASK_TYPE VMC_SCAN_CSR_0_VMC_SCAN_CSR = 0x3ffff;
        constexpr   int VMC_SCAN_CSR_0_VMC_SCAN_CSR_OFFSET = 0;
        constexpr   int VMC_SCAN_CSR_0_VMC_SCAN_CSR_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_SCAN_RUN_PTR_0
        constexpr  XDB::REG_ADDR_TYPE VMC_SCAN_RUN_PTR_0 = 0x83110;
        constexpr   XDB::REG_MASK_TYPE VMC_SCAN_RUN_PTR_0_VMC_SCAN_RUN_PTR = 0x1ffffff;
        constexpr   int VMC_SCAN_RUN_PTR_0_VMC_SCAN_RUN_PTR_OFFSET = 0;
        constexpr   int VMC_SCAN_RUN_PTR_0_VMC_SCAN_RUN_PTR_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_SCAN_RUN_OFFSET_0
        constexpr  XDB::REG_ADDR_TYPE VMC_SCAN_RUN_OFFSET_0 = 0x83114;
        constexpr   XDB::REG_MASK_TYPE VMC_SCAN_RUN_OFFSET_0_VMC_SCAN_RUN_OFFSET = 0x7f;
        constexpr   int VMC_SCAN_RUN_OFFSET_0_VMC_SCAN_RUN_OFFSET_OFFSET = 0;
        constexpr   int VMC_SCAN_RUN_OFFSET_0_VMC_SCAN_RUN_OFFSET_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_PVL_STREAM_0
        constexpr  XDB::REG_ADDR_TYPE VMC_PVL_STREAM_0 = 0x84000;
        constexpr   XDB::REG_MASK_TYPE VMC_PVL_STREAM_0_VMC_PVL_STREAM = 0xffffffff;
        constexpr   int VMC_PVL_STREAM_0_VMC_PVL_STREAM_OFFSET = 0;
        constexpr   int VMC_PVL_STREAM_0_VMC_PVL_STREAM_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_SVL_STREAM_0
        constexpr  XDB::REG_ADDR_TYPE VMC_SVL_STREAM_0 = 0x84004;
        constexpr   XDB::REG_MASK_TYPE VMC_SVL_STREAM_0_VMC_SVL_STREAM = 0xffffffff;
        constexpr   int VMC_SVL_STREAM_0_VMC_SVL_STREAM_OFFSET = 0;
        constexpr   int VMC_SVL_STREAM_0_VMC_SVL_STREAM_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_VLD_PTR_0
        constexpr  XDB::REG_ADDR_TYPE VMC_VLD_PTR_0 = 0x84010;
        constexpr   XDB::REG_MASK_TYPE VMC_VLD_PTR_0_VMC_VLD_PTR = 0x1ffffff;
        constexpr   int VMC_VLD_PTR_0_VMC_VLD_PTR_OFFSET = 0;
        constexpr   int VMC_VLD_PTR_0_VMC_VLD_PTR_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_VLD_CSR_0
        constexpr  XDB::REG_ADDR_TYPE VMC_VLD_CSR_0 = 0x84014;
        constexpr   XDB::REG_MASK_TYPE VMC_VLD_CSR_0_VMC_VLD_CSR = 0x1fffffff;
        constexpr   int VMC_VLD_CSR_0_VMC_VLD_CSR_OFFSET = 0;
        constexpr   int VMC_VLD_CSR_0_VMC_VLD_CSR_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_VLD_COUNT_EXPECT_0
        constexpr  XDB::REG_ADDR_TYPE VMC_VLD_COUNT_EXPECT_0 = 0x84018;
        constexpr   XDB::REG_MASK_TYPE VMC_VLD_COUNT_EXPECT_0_VMC_VLD_COUNT_EXPECT = 0x1ffffff;
        constexpr   int VMC_VLD_COUNT_EXPECT_0_VMC_VLD_COUNT_EXPECT_OFFSET = 0;
        constexpr   int VMC_VLD_COUNT_EXPECT_0_VMC_VLD_COUNT_EXPECT_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_VLD_COUNT_ACTUAL_0
        constexpr  XDB::REG_ADDR_TYPE VMC_VLD_COUNT_ACTUAL_0 = 0x8401c;
        constexpr   XDB::REG_MASK_TYPE VMC_VLD_COUNT_ACTUAL_0_VMC_VLD_COUNT_ACTUAL = 0x1ffffff;
        constexpr   int VMC_VLD_COUNT_ACTUAL_0_VMC_VLD_COUNT_ACTUAL_OFFSET = 0;
        constexpr   int VMC_VLD_COUNT_ACTUAL_0_VMC_VLD_COUNT_ACTUAL_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_VLD_BAD_HDR_COUNT_0
        constexpr  XDB::REG_ADDR_TYPE VMC_VLD_BAD_HDR_COUNT_0 = 0x84020;
        constexpr   XDB::REG_MASK_TYPE VMC_VLD_BAD_HDR_COUNT_0_VMC_VLD_BAD_HDR_COUNT = 0x1ffffff;
        constexpr   int VMC_VLD_BAD_HDR_COUNT_0_VMC_VLD_BAD_HDR_COUNT_OFFSET = 0;
        constexpr   int VMC_VLD_BAD_HDR_COUNT_0_VMC_VLD_BAD_HDR_COUNT_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_VLD_BAD_HDR_1ST_ERR_0
        constexpr  XDB::REG_ADDR_TYPE VMC_VLD_BAD_HDR_1ST_ERR_0 = 0x84028;
        constexpr   XDB::REG_MASK_TYPE VMC_VLD_BAD_HDR_1ST_ERR_0_VMC_VLD_BAD_HDR_1ST_ERR = 0x1ffffff;
        constexpr   int VMC_VLD_BAD_HDR_1ST_ERR_0_VMC_VLD_BAD_HDR_1ST_ERR_OFFSET = 0;
        constexpr   int VMC_VLD_BAD_HDR_1ST_ERR_0_VMC_VLD_BAD_HDR_1ST_ERR_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_VLD_BAD_CRC16_COUNT_0
        constexpr  XDB::REG_ADDR_TYPE VMC_VLD_BAD_CRC16_COUNT_0 = 0x84024;
        constexpr   XDB::REG_MASK_TYPE VMC_VLD_BAD_CRC16_COUNT_0_VMC_VLD_BAD_CRC16_COUNT = 0x1ffffff;
        constexpr   int VMC_VLD_BAD_CRC16_COUNT_0_VMC_VLD_BAD_CRC16_COUNT_OFFSET = 0;
        constexpr   int VMC_VLD_BAD_CRC16_COUNT_0_VMC_VLD_BAD_CRC16_COUNT_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_VLD_BAD_CRC16_1ST_ERR_0
        constexpr  XDB::REG_ADDR_TYPE VMC_VLD_BAD_CRC16_1ST_ERR_0 = 0x8402c;
        constexpr   XDB::REG_MASK_TYPE VMC_VLD_BAD_CRC16_1ST_ERR_0_VMC_VLD_BAD_CRC16_1ST_ERR = 0x1ffffff;
        constexpr   int VMC_VLD_BAD_CRC16_1ST_ERR_0_VMC_VLD_BAD_CRC16_1ST_ERR_OFFSET = 0;
        constexpr   int VMC_VLD_BAD_CRC16_1ST_ERR_0_VMC_VLD_BAD_CRC16_1ST_ERR_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_VLD_FINAL_CRC16_0
        constexpr  XDB::REG_ADDR_TYPE VMC_VLD_FINAL_CRC16_0 = 0x84030;
        constexpr   XDB::REG_MASK_TYPE VMC_VLD_FINAL_CRC16_0_VMC_VLD_FINAL_CRC16 = 0xffff;
        constexpr   int VMC_VLD_FINAL_CRC16_0_VMC_VLD_FINAL_CRC16_OFFSET = 0;
        constexpr   int VMC_VLD_FINAL_CRC16_0_VMC_VLD_FINAL_CRC16_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_VLD_FINAL_CRC32_0
        constexpr  XDB::REG_ADDR_TYPE VMC_VLD_FINAL_CRC32_0 = 0x84034;
        constexpr   XDB::REG_MASK_TYPE VMC_VLD_FINAL_CRC32_0_VMC_VLD_FINAL_CRC32 = 0xffffffff;
        constexpr   int VMC_VLD_FINAL_CRC32_0_VMC_VLD_FINAL_CRC32_OFFSET = 0;
        constexpr   int VMC_VLD_FINAL_CRC32_0_VMC_VLD_FINAL_CRC32_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_VLC_DA_MASK_0
        constexpr  XDB::REG_ADDR_TYPE VMC_VLC_DA_MASK_0 = 0x8403c;
        constexpr   XDB::REG_MASK_TYPE VMC_VLC_DA_MASK_0_VMC_VLC_DA_MASK = 0xffffffff;
        constexpr   int VMC_VLC_DA_MASK_0_VMC_VLC_DA_MASK_OFFSET = 0;
        constexpr   int VMC_VLC_DA_MASK_0_VMC_VLC_DA_MASK_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_VLC_DIRECT_ACCESS_0
        constexpr  XDB::REG_ADDR_TYPE VMC_VLC_DIRECT_ACCESS_0 = 0x84040;
        constexpr   XDB::REG_MASK_TYPE VMC_VLC_DIRECT_ACCESS_0_VMC_VLC_DIRECT_ACCESS = 0xffffffff;
        constexpr   int VMC_VLC_DIRECT_ACCESS_0_VMC_VLC_DIRECT_ACCESS_OFFSET = 0;
        constexpr   int VMC_VLC_DIRECT_ACCESS_0_VMC_VLC_DIRECT_ACCESS_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_VLC_DIRECT_ACCESS_0_0
        constexpr  XDB::REG_ADDR_TYPE VMC_VLC_DIRECT_ACCESS_0_0 = 0x840c0;
        constexpr   XDB::REG_MASK_TYPE VMC_VLC_DIRECT_ACCESS_0_0_VMC_VLC_DIRECT_ACCESS_0 = 0xffffffff;
        constexpr   int VMC_VLC_DIRECT_ACCESS_0_0_VMC_VLC_DIRECT_ACCESS_0_OFFSET = 0;
        constexpr   int VMC_VLC_DIRECT_ACCESS_0_0_VMC_VLC_DIRECT_ACCESS_0_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_VLC_DIRECT_ACCESS_1_0
        constexpr  XDB::REG_ADDR_TYPE VMC_VLC_DIRECT_ACCESS_1_0 = 0x840c8;
        constexpr   XDB::REG_MASK_TYPE VMC_VLC_DIRECT_ACCESS_1_0_VMC_VLC_DIRECT_ACCESS_1 = 0xffffffff;
        constexpr   int VMC_VLC_DIRECT_ACCESS_1_0_VMC_VLC_DIRECT_ACCESS_1_OFFSET = 0;
        constexpr   int VMC_VLC_DIRECT_ACCESS_1_0_VMC_VLC_DIRECT_ACCESS_1_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_VLC_DIRECT_ACCESS_2_0
        constexpr  XDB::REG_ADDR_TYPE VMC_VLC_DIRECT_ACCESS_2_0 = 0x840d0;
        constexpr   XDB::REG_MASK_TYPE VMC_VLC_DIRECT_ACCESS_2_0_VMC_VLC_DIRECT_ACCESS_2 = 0xffffffff;
        constexpr   int VMC_VLC_DIRECT_ACCESS_2_0_VMC_VLC_DIRECT_ACCESS_2_OFFSET = 0;
        constexpr   int VMC_VLC_DIRECT_ACCESS_2_0_VMC_VLC_DIRECT_ACCESS_2_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_VLC_DIRECT_ACCESS_3_0
        constexpr  XDB::REG_ADDR_TYPE VMC_VLC_DIRECT_ACCESS_3_0 = 0x840d8;
        constexpr   XDB::REG_MASK_TYPE VMC_VLC_DIRECT_ACCESS_3_0_VMC_VLC_DIRECT_ACCESS_3 = 0xffffffff;
        constexpr   int VMC_VLC_DIRECT_ACCESS_3_0_VMC_VLC_DIRECT_ACCESS_3_OFFSET = 0;
        constexpr   int VMC_VLC_DIRECT_ACCESS_3_0_VMC_VLC_DIRECT_ACCESS_3_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_VLC_DIRECT_ACCESS_4_0
        constexpr  XDB::REG_ADDR_TYPE VMC_VLC_DIRECT_ACCESS_4_0 = 0x840e0;
        constexpr   XDB::REG_MASK_TYPE VMC_VLC_DIRECT_ACCESS_4_0_VMC_VLC_DIRECT_ACCESS_4 = 0xffffffff;
        constexpr   int VMC_VLC_DIRECT_ACCESS_4_0_VMC_VLC_DIRECT_ACCESS_4_OFFSET = 0;
        constexpr   int VMC_VLC_DIRECT_ACCESS_4_0_VMC_VLC_DIRECT_ACCESS_4_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_VLC_DIRECT_ACCESS_5_0
        constexpr  XDB::REG_ADDR_TYPE VMC_VLC_DIRECT_ACCESS_5_0 = 0x840e8;
        constexpr   XDB::REG_MASK_TYPE VMC_VLC_DIRECT_ACCESS_5_0_VMC_VLC_DIRECT_ACCESS_5 = 0xffffffff;
        constexpr   int VMC_VLC_DIRECT_ACCESS_5_0_VMC_VLC_DIRECT_ACCESS_5_OFFSET = 0;
        constexpr   int VMC_VLC_DIRECT_ACCESS_5_0_VMC_VLC_DIRECT_ACCESS_5_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_VLC_DIRECT_ACCESS_6_0
        constexpr  XDB::REG_ADDR_TYPE VMC_VLC_DIRECT_ACCESS_6_0 = 0x840f0;
        constexpr   XDB::REG_MASK_TYPE VMC_VLC_DIRECT_ACCESS_6_0_VMC_VLC_DIRECT_ACCESS_6 = 0xffffffff;
        constexpr   int VMC_VLC_DIRECT_ACCESS_6_0_VMC_VLC_DIRECT_ACCESS_6_OFFSET = 0;
        constexpr   int VMC_VLC_DIRECT_ACCESS_6_0_VMC_VLC_DIRECT_ACCESS_6_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_VLC_STOP_VECTOR_0_0
        constexpr  XDB::REG_ADDR_TYPE VMC_VLC_STOP_VECTOR_0_0 = 0x84060;
        constexpr   XDB::REG_MASK_TYPE VMC_VLC_STOP_VECTOR_0_0_VMC_VLC_STOP_VECTOR_0 = 0xffffffff;
        constexpr   int VMC_VLC_STOP_VECTOR_0_0_VMC_VLC_STOP_VECTOR_0_OFFSET = 0;
        constexpr   int VMC_VLC_STOP_VECTOR_0_0_VMC_VLC_STOP_VECTOR_0_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_VLC_STOP_VECTOR_1_0
        constexpr  XDB::REG_ADDR_TYPE VMC_VLC_STOP_VECTOR_1_0 = 0x84064;
        constexpr   XDB::REG_MASK_TYPE VMC_VLC_STOP_VECTOR_1_0_VMC_VLC_STOP_VECTOR_1 = 0xffffffff;
        constexpr   int VMC_VLC_STOP_VECTOR_1_0_VMC_VLC_STOP_VECTOR_1_OFFSET = 0;
        constexpr   int VMC_VLC_STOP_VECTOR_1_0_VMC_VLC_STOP_VECTOR_1_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_VLC_STOP_VECTOR_2_0
        constexpr  XDB::REG_ADDR_TYPE VMC_VLC_STOP_VECTOR_2_0 = 0x84068;
        constexpr   XDB::REG_MASK_TYPE VMC_VLC_STOP_VECTOR_2_0_VMC_VLC_STOP_VECTOR_2 = 0xffffffff;
        constexpr   int VMC_VLC_STOP_VECTOR_2_0_VMC_VLC_STOP_VECTOR_2_OFFSET = 0;
        constexpr   int VMC_VLC_STOP_VECTOR_2_0_VMC_VLC_STOP_VECTOR_2_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_VLC_STOP_VECTOR_3_0
        constexpr  XDB::REG_ADDR_TYPE VMC_VLC_STOP_VECTOR_3_0 = 0x8406c;
        constexpr   XDB::REG_MASK_TYPE VMC_VLC_STOP_VECTOR_3_0_VMC_VLC_STOP_VECTOR_3 = 0xffffffff;
        constexpr   int VMC_VLC_STOP_VECTOR_3_0_VMC_VLC_STOP_VECTOR_3_OFFSET = 0;
        constexpr   int VMC_VLC_STOP_VECTOR_3_0_VMC_VLC_STOP_VECTOR_3_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_VLC_STOP_VECTOR_4_0
        constexpr  XDB::REG_ADDR_TYPE VMC_VLC_STOP_VECTOR_4_0 = 0x84070;
        constexpr   XDB::REG_MASK_TYPE VMC_VLC_STOP_VECTOR_4_0_VMC_VLC_STOP_VECTOR_4 = 0xffffffff;
        constexpr   int VMC_VLC_STOP_VECTOR_4_0_VMC_VLC_STOP_VECTOR_4_OFFSET = 0;
        constexpr   int VMC_VLC_STOP_VECTOR_4_0_VMC_VLC_STOP_VECTOR_4_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_VLC_STOP_VECTOR_5_0
        constexpr  XDB::REG_ADDR_TYPE VMC_VLC_STOP_VECTOR_5_0 = 0x84074;
        constexpr   XDB::REG_MASK_TYPE VMC_VLC_STOP_VECTOR_5_0_VMC_VLC_STOP_VECTOR_5 = 0xffffffff;
        constexpr   int VMC_VLC_STOP_VECTOR_5_0_VMC_VLC_STOP_VECTOR_5_OFFSET = 0;
        constexpr   int VMC_VLC_STOP_VECTOR_5_0_VMC_VLC_STOP_VECTOR_5_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_VLC_STOP_VECTOR_6_0
        constexpr  XDB::REG_ADDR_TYPE VMC_VLC_STOP_VECTOR_6_0 = 0x84078;
        constexpr   XDB::REG_MASK_TYPE VMC_VLC_STOP_VECTOR_6_0_VMC_VLC_STOP_VECTOR_6 = 0xffffffff;
        constexpr   int VMC_VLC_STOP_VECTOR_6_0_VMC_VLC_STOP_VECTOR_6_OFFSET = 0;
        constexpr   int VMC_VLC_STOP_VECTOR_6_0_VMC_VLC_STOP_VECTOR_6_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_VLC_CSR_0
        constexpr  XDB::REG_ADDR_TYPE VMC_VLC_CSR_0 = 0x84080;
        constexpr   XDB::REG_MASK_TYPE VMC_VLC_CSR_0_VMC_VLC_CSR = 0x1fffffff;
        constexpr   int VMC_VLC_CSR_0_VMC_VLC_CSR_OFFSET = 0;
        constexpr   int VMC_VLC_CSR_0_VMC_VLC_CSR_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_CLC_DIRECT_ACCESS_0
        constexpr  XDB::REG_ADDR_TYPE VMC_CLC_DIRECT_ACCESS_0 = 0x85040;
        constexpr   XDB::REG_MASK_TYPE VMC_CLC_DIRECT_ACCESS_0_VMC_CLC_DIRECT_ACCESS = 0xffffffff;
        constexpr   int VMC_CLC_DIRECT_ACCESS_0_VMC_CLC_DIRECT_ACCESS_OFFSET = 0;
        constexpr   int VMC_CLC_DIRECT_ACCESS_0_VMC_CLC_DIRECT_ACCESS_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_CLC_DIRECT_ACCESS_0_0
        constexpr  XDB::REG_ADDR_TYPE VMC_CLC_DIRECT_ACCESS_0_0 = 0x850c0;
        constexpr   XDB::REG_MASK_TYPE VMC_CLC_DIRECT_ACCESS_0_0_VMC_CLC_DIRECT_ACCESS_0 = 0xffffffff;
        constexpr   int VMC_CLC_DIRECT_ACCESS_0_0_VMC_CLC_DIRECT_ACCESS_0_OFFSET = 0;
        constexpr   int VMC_CLC_DIRECT_ACCESS_0_0_VMC_CLC_DIRECT_ACCESS_0_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_CLC_DIRECT_ACCESS_1_0
        constexpr  XDB::REG_ADDR_TYPE VMC_CLC_DIRECT_ACCESS_1_0 = 0x850c8;
        constexpr   XDB::REG_MASK_TYPE VMC_CLC_DIRECT_ACCESS_1_0_VMC_CLC_DIRECT_ACCESS_1 = 0xffffffff;
        constexpr   int VMC_CLC_DIRECT_ACCESS_1_0_VMC_CLC_DIRECT_ACCESS_1_OFFSET = 0;
        constexpr   int VMC_CLC_DIRECT_ACCESS_1_0_VMC_CLC_DIRECT_ACCESS_1_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_CLC_DIRECT_ACCESS_2_0
        constexpr  XDB::REG_ADDR_TYPE VMC_CLC_DIRECT_ACCESS_2_0 = 0x850d0;
        constexpr   XDB::REG_MASK_TYPE VMC_CLC_DIRECT_ACCESS_2_0_VMC_CLC_DIRECT_ACCESS_2 = 0xffffffff;
        constexpr   int VMC_CLC_DIRECT_ACCESS_2_0_VMC_CLC_DIRECT_ACCESS_2_OFFSET = 0;
        constexpr   int VMC_CLC_DIRECT_ACCESS_2_0_VMC_CLC_DIRECT_ACCESS_2_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_CLC_CSR_0
        constexpr  XDB::REG_ADDR_TYPE VMC_CLC_CSR_0 = 0x85020;
        constexpr   XDB::REG_MASK_TYPE VMC_CLC_CSR_0_VMC_CLC_CSR = 0x1fffffff;
        constexpr   int VMC_CLC_CSR_0_VMC_CLC_CSR_OFFSET = 0;
        constexpr   int VMC_CLC_CSR_0_VMC_CLC_CSR_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_CLC_PTR_0
        constexpr  XDB::REG_ADDR_TYPE VMC_CLC_PTR_0 = 0x85000;
        constexpr   XDB::REG_MASK_TYPE VMC_CLC_PTR_0_VMC_CLC_PTR = 0x1ffffff;
        constexpr   int VMC_CLC_PTR_0_VMC_CLC_PTR_OFFSET = 0;
        constexpr   int VMC_CLC_PTR_0_VMC_CLC_PTR_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_CSC_CSR_0
        constexpr  XDB::REG_ADDR_TYPE VMC_CSC_CSR_0 = 0x85104;
        constexpr   XDB::REG_MASK_TYPE VMC_CSC_CSR_0_VMC_CSC_CSR = 0x3ffffff;
        constexpr   int VMC_CSC_CSR_0_VMC_CSC_CSR_OFFSET = 0;
        constexpr   int VMC_CSC_CSR_0_VMC_CSC_CSR_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_CSC_PTR_0
        constexpr  XDB::REG_ADDR_TYPE VMC_CSC_PTR_0 = 0x85100;
        constexpr   XDB::REG_MASK_TYPE VMC_CSC_PTR_0_VMC_CSC_PTR = 0x1ffffff;
        constexpr   int VMC_CSC_PTR_0_VMC_CSC_PTR_OFFSET = 0;
        constexpr   int VMC_CSC_PTR_0_VMC_CSC_PTR_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_CGEN_CSR_0
        constexpr  XDB::REG_ADDR_TYPE VMC_CGEN_CSR_0 = 0x85200;
        constexpr   XDB::REG_MASK_TYPE VMC_CGEN_CSR_0_VMC_CGEN_CSR = 0xfffff;
        constexpr   int VMC_CGEN_CSR_0_VMC_CGEN_CSR_OFFSET = 0;
        constexpr   int VMC_CGEN_CSR_0_VMC_CGEN_CSR_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_CAPTURE_COUNT_0
        constexpr  XDB::REG_ADDR_TYPE VMC_CAPTURE_COUNT_0 = 0x85204;
        constexpr   XDB::REG_MASK_TYPE VMC_CAPTURE_COUNT_0_VMC_CAPTURE_COUNT = 0x1ffffff;
        constexpr   int VMC_CAPTURE_COUNT_0_VMC_CAPTURE_COUNT_OFFSET = 0;
        constexpr   int VMC_CAPTURE_COUNT_0_VMC_CAPTURE_COUNT_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_CAPTURE_COUNT_DC_0
        constexpr  XDB::REG_ADDR_TYPE VMC_CAPTURE_COUNT_DC_0 = 0x85208;
        constexpr   XDB::REG_MASK_TYPE VMC_CAPTURE_COUNT_DC_0_VMC_CAPTURE_COUNT_DC = 0x1ffffff;
        constexpr   int VMC_CAPTURE_COUNT_DC_0_VMC_CAPTURE_COUNT_DC_OFFSET = 0;
        constexpr   int VMC_CAPTURE_COUNT_DC_0_VMC_CAPTURE_COUNT_DC_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_CAPTURE_COUNT_FC_0
        constexpr  XDB::REG_ADDR_TYPE VMC_CAPTURE_COUNT_FC_0 = 0x8520c;
        constexpr   XDB::REG_MASK_TYPE VMC_CAPTURE_COUNT_FC_0_VMC_CAPTURE_COUNT_FC = 0x1ffffff;
        constexpr   int VMC_CAPTURE_COUNT_FC_0_VMC_CAPTURE_COUNT_FC_OFFSET = 0;
        constexpr   int VMC_CAPTURE_COUNT_FC_0_VMC_CAPTURE_COUNT_FC_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_DCM_CSR_0
        constexpr  XDB::REG_ADDR_TYPE VMC_DCM_CSR_0 = 0x85300;
        constexpr   XDB::REG_MASK_TYPE VMC_DCM_CSR_0_VMC_DCM_CSR = 0x7fffffff;
        constexpr   int VMC_DCM_CSR_0_VMC_DCM_CSR_OFFSET = 0;
        constexpr   int VMC_DCM_CSR_0_VMC_DCM_CSR_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_DCM_RANGE_START_0
        constexpr  XDB::REG_ADDR_TYPE VMC_DCM_RANGE_START_0 = 0x85304;
        constexpr   XDB::REG_MASK_TYPE VMC_DCM_RANGE_START_0_VMC_DCM_RANGE_START = 0x1ffffff;
        constexpr   int VMC_DCM_RANGE_START_0_VMC_DCM_RANGE_START_OFFSET = 0;
        constexpr   int VMC_DCM_RANGE_START_0_VMC_DCM_RANGE_START_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_DCM_RANGE_STOP_0
        constexpr  XDB::REG_ADDR_TYPE VMC_DCM_RANGE_STOP_0 = 0x85308;
        constexpr   XDB::REG_MASK_TYPE VMC_DCM_RANGE_STOP_0_VMC_DCM_RANGE_STOP = 0x1ffffff;
        constexpr   int VMC_DCM_RANGE_STOP_0_VMC_DCM_RANGE_STOP_OFFSET = 0;
        constexpr   int VMC_DCM_RANGE_STOP_0_VMC_DCM_RANGE_STOP_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_DCM_HIT_COUNT_0
        constexpr  XDB::REG_ADDR_TYPE VMC_DCM_HIT_COUNT_0 = 0x8530c;
        constexpr   XDB::REG_MASK_TYPE VMC_DCM_HIT_COUNT_0_VMC_DCM_HIT_COUNT = 0x1ffffff;
        constexpr   int VMC_DCM_HIT_COUNT_0_VMC_DCM_HIT_COUNT_OFFSET = 0;
        constexpr   int VMC_DCM_HIT_COUNT_0_VMC_DCM_HIT_COUNT_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_STAT_FLG_0
        constexpr  XDB::REG_ADDR_TYPE VMC_STAT_FLG_0 = 0x85400;
        constexpr   XDB::REG_MASK_TYPE VMC_STAT_FLG_0_VMC_STAT_FLG = 0xff;
        constexpr   int VMC_STAT_FLG_0_VMC_STAT_FLG_OFFSET = 0;
        constexpr   int VMC_STAT_FLG_0_VMC_STAT_FLG_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_STAT_FLG_SET_0
        constexpr  XDB::REG_ADDR_TYPE VMC_STAT_FLG_SET_0 = 0x85404;
        constexpr   XDB::REG_MASK_TYPE VMC_STAT_FLG_SET_0_VMC_STAT_FLG_SET = 0xff;
        constexpr   int VMC_STAT_FLG_SET_0_VMC_STAT_FLG_SET_OFFSET = 0;
        constexpr   int VMC_STAT_FLG_SET_0_VMC_STAT_FLG_SET_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_STAT_FLG_CLR_0
        constexpr  XDB::REG_ADDR_TYPE VMC_STAT_FLG_CLR_0 = 0x85408;
        constexpr   XDB::REG_MASK_TYPE VMC_STAT_FLG_CLR_0_VMC_STAT_FLG_CLR = 0xff;
        constexpr   int VMC_STAT_FLG_CLR_0_VMC_STAT_FLG_CLR_OFFSET = 0;
        constexpr   int VMC_STAT_FLG_CLR_0_VMC_STAT_FLG_CLR_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_TRIG_FLG_EN_0
        constexpr  XDB::REG_ADDR_TYPE VMC_TRIG_FLG_EN_0 = 0x85420;
        constexpr   XDB::REG_MASK_TYPE VMC_TRIG_FLG_EN_0_VMC_TRIG_FLG_EN = 0xff;
        constexpr   int VMC_TRIG_FLG_EN_0_VMC_TRIG_FLG_EN_OFFSET = 0;
        constexpr   int VMC_TRIG_FLG_EN_0_VMC_TRIG_FLG_EN_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_TRIG_FLG_GEN_0
        constexpr  XDB::REG_ADDR_TYPE VMC_TRIG_FLG_GEN_0 = 0x85424;
        constexpr   XDB::REG_MASK_TYPE VMC_TRIG_FLG_GEN_0_VMC_TRIG_FLG_GEN = 0xff;
        constexpr   int VMC_TRIG_FLG_GEN_0_VMC_TRIG_FLG_GEN_OFFSET = 0;
        constexpr   int VMC_TRIG_FLG_GEN_0_VMC_TRIG_FLG_GEN_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_VLC_AUTO_INC_0
        constexpr  XDB::REG_ADDR_TYPE VMC_VLC_AUTO_INC_0 = 0x84084;
        constexpr   XDB::REG_MASK_TYPE VMC_VLC_AUTO_INC_0_VMC_VLC_AUTO_INC = 0x7fff;
        constexpr   int VMC_VLC_AUTO_INC_0_VMC_VLC_AUTO_INC_OFFSET = 0;
        constexpr   int VMC_VLC_AUTO_INC_0_VMC_VLC_AUTO_INC_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_CLC_AUTO_INC_0
        constexpr  XDB::REG_ADDR_TYPE VMC_CLC_AUTO_INC_0 = 0x85024;
        constexpr   XDB::REG_MASK_TYPE VMC_CLC_AUTO_INC_0_VMC_CLC_AUTO_INC = 0x7f;
        constexpr   int VMC_CLC_AUTO_INC_0_VMC_CLC_AUTO_INC_OFFSET = 0;
        constexpr   int VMC_CLC_AUTO_INC_0_VMC_CLC_AUTO_INC_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_VGEN_LOCAL_CTRLR_0
        constexpr  XDB::REG_ADDR_TYPE VMC_VGEN_LOCAL_CTRLR_0 = 0x82020;
        constexpr   XDB::REG_MASK_TYPE VMC_VGEN_LOCAL_CTRLR_0_VMC_VGEN_LOCAL_CTRLR = 0xffffffff;
        constexpr   int VMC_VGEN_LOCAL_CTRLR_0_VMC_VGEN_LOCAL_CTRLR_OFFSET = 0;
        constexpr   int VMC_VGEN_LOCAL_CTRLR_0_VMC_VGEN_LOCAL_CTRLR_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_VGEN_DBG_EMU_ADDR_0
        constexpr  XDB::REG_ADDR_TYPE VMC_VGEN_DBG_EMU_ADDR_0 = 0x82024;
        constexpr   XDB::REG_MASK_TYPE VMC_VGEN_DBG_EMU_ADDR_0_VMC_VGEN_DBG_EMU_ADDR = 0xffffffff;
        constexpr   int VMC_VGEN_DBG_EMU_ADDR_0_VMC_VGEN_DBG_EMU_ADDR_OFFSET = 0;
        constexpr   int VMC_VGEN_DBG_EMU_ADDR_0_VMC_VGEN_DBG_EMU_ADDR_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_VGEN_TAGGED_COUNT_OMNI_0
        constexpr  XDB::REG_ADDR_TYPE VMC_VGEN_TAGGED_COUNT_OMNI_0 = 0x82030;
        constexpr   XDB::REG_MASK_TYPE VMC_VGEN_TAGGED_COUNT_OMNI_0_VMC_VGEN_TAGGED_COUNT_OMNI = 0xffffffff;
        constexpr   int VMC_VGEN_TAGGED_COUNT_OMNI_0_VMC_VGEN_TAGGED_COUNT_OMNI_OFFSET = 0;
        constexpr   int VMC_VGEN_TAGGED_COUNT_OMNI_0_VMC_VGEN_TAGGED_COUNT_OMNI_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_VGEN_TAGGED_COUNT_VMC_0
        constexpr  XDB::REG_ADDR_TYPE VMC_VGEN_TAGGED_COUNT_VMC_0 = 0x82034;
        constexpr   XDB::REG_MASK_TYPE VMC_VGEN_TAGGED_COUNT_VMC_0_VMC_VGEN_TAGGED_COUNT_VMC = 0xffffffff;
        constexpr   int VMC_VGEN_TAGGED_COUNT_VMC_0_VMC_VGEN_TAGGED_COUNT_VMC_OFFSET = 0;
        constexpr   int VMC_VGEN_TAGGED_COUNT_VMC_0_VMC_VGEN_TAGGED_COUNT_VMC_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_VGEN_CONCURRENT_COUNT_0
        constexpr  XDB::REG_ADDR_TYPE VMC_VGEN_CONCURRENT_COUNT_0 = 0x82038;
        constexpr   XDB::REG_MASK_TYPE VMC_VGEN_CONCURRENT_COUNT_0_VMC_VGEN_CONCURRENT_COUNT = 0xffffffff;
        constexpr   int VMC_VGEN_CONCURRENT_COUNT_0_VMC_VGEN_CONCURRENT_COUNT_OFFSET = 0;
        constexpr   int VMC_VGEN_CONCURRENT_COUNT_0_VMC_VGEN_CONCURRENT_COUNT_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_VGEN_CONCURRENT_ERR_VAL_0
        constexpr  XDB::REG_ADDR_TYPE VMC_VGEN_CONCURRENT_ERR_VAL_0 = 0x8203c;
        constexpr   XDB::REG_MASK_TYPE VMC_VGEN_CONCURRENT_ERR_VAL_0_VMC_VGEN_CONCURRENT_ERR_VAL = 0xffffffff;
        constexpr   int VMC_VGEN_CONCURRENT_ERR_VAL_0_VMC_VGEN_CONCURRENT_ERR_VAL_OFFSET = 0;
        constexpr   int VMC_VGEN_CONCURRENT_ERR_VAL_0_VMC_VGEN_CONCURRENT_ERR_VAL_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_CGEN_CYCLE_COUNT_0
        constexpr  XDB::REG_ADDR_TYPE VMC_CGEN_CYCLE_COUNT_0 = 0x85210;
        constexpr   XDB::REG_MASK_TYPE VMC_CGEN_CYCLE_COUNT_0_VMC_CGEN_CYCLE_COUNT = 0xffffffff;
        constexpr   int VMC_CGEN_CYCLE_COUNT_0_VMC_CGEN_CYCLE_COUNT_OFFSET = 0;
        constexpr   int VMC_CGEN_CYCLE_COUNT_0_VMC_CGEN_CYCLE_COUNT_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_CGEN_TRIGGER_COUNT_0
        constexpr  XDB::REG_ADDR_TYPE VMC_CGEN_TRIGGER_COUNT_0 = 0x85218;
        constexpr   XDB::REG_MASK_TYPE VMC_CGEN_TRIGGER_COUNT_0_VMC_CGEN_TRIGGER_COUNT = 0xffffffff;
        constexpr   int VMC_CGEN_TRIGGER_COUNT_0_VMC_CGEN_TRIGGER_COUNT_OFFSET = 0;
        constexpr   int VMC_CGEN_TRIGGER_COUNT_0_VMC_CGEN_TRIGGER_COUNT_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_CGEN_CAPTURE_LENGTH_0
        constexpr  XDB::REG_ADDR_TYPE VMC_CGEN_CAPTURE_LENGTH_0 = 0x85220;
        constexpr   XDB::REG_MASK_TYPE VMC_CGEN_CAPTURE_LENGTH_0_VMC_CGEN_CAPTURE_LENGTH = 0x1ffffff;
        constexpr   int VMC_CGEN_CAPTURE_LENGTH_0_VMC_CGEN_CAPTURE_LENGTH_OFFSET = 0;
        constexpr   int VMC_CGEN_CAPTURE_LENGTH_0_VMC_CGEN_CAPTURE_LENGTH_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_CGEN_INPUT_FILTER_CSR_0
        constexpr  XDB::REG_ADDR_TYPE VMC_CGEN_INPUT_FILTER_CSR_0 = 0x85230;
        constexpr   XDB::REG_MASK_TYPE VMC_CGEN_INPUT_FILTER_CSR_0_VMC_CGEN_INPUT_FILTER_CSR = 0x7ffffff;
        constexpr   int VMC_CGEN_INPUT_FILTER_CSR_0_VMC_CGEN_INPUT_FILTER_CSR_OFFSET = 0;
        constexpr   int VMC_CGEN_INPUT_FILTER_CSR_0_VMC_CGEN_INPUT_FILTER_CSR_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_CGEN_ARM_ADDR_0
        constexpr  XDB::REG_ADDR_TYPE VMC_CGEN_ARM_ADDR_0 = 0x85234;
        constexpr   XDB::REG_MASK_TYPE VMC_CGEN_ARM_ADDR_0_VMC_CGEN_ARM_ADDR = 0x1ffffff;
        constexpr   int VMC_CGEN_ARM_ADDR_0_VMC_CGEN_ARM_ADDR_OFFSET = 0;
        constexpr   int VMC_CGEN_ARM_ADDR_0_VMC_CGEN_ARM_ADDR_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_CGEN_DBG_CAPTURE_DATA0_0
        constexpr  XDB::REG_ADDR_TYPE VMC_CGEN_DBG_CAPTURE_DATA0_0 = 0x852a0;
        constexpr   XDB::REG_MASK_TYPE VMC_CGEN_DBG_CAPTURE_DATA0_0_VMC_CGEN_DBG_CAPTURE_DATA0 = 0xffffffff;
        constexpr   int VMC_CGEN_DBG_CAPTURE_DATA0_0_VMC_CGEN_DBG_CAPTURE_DATA0_OFFSET = 0;
        constexpr   int VMC_CGEN_DBG_CAPTURE_DATA0_0_VMC_CGEN_DBG_CAPTURE_DATA0_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_CGEN_DBG_CAPTURE_DATA1_0
        constexpr  XDB::REG_ADDR_TYPE VMC_CGEN_DBG_CAPTURE_DATA1_0 = 0x852a4;
        constexpr   XDB::REG_MASK_TYPE VMC_CGEN_DBG_CAPTURE_DATA1_0_VMC_CGEN_DBG_CAPTURE_DATA1 = 0xffff;
        constexpr   int VMC_CGEN_DBG_CAPTURE_DATA1_0_VMC_CGEN_DBG_CAPTURE_DATA1_OFFSET = 0;
        constexpr   int VMC_CGEN_DBG_CAPTURE_DATA1_0_VMC_CGEN_DBG_CAPTURE_DATA1_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_CGEN_DBG_CAPTURE_ADDR_0
        constexpr  XDB::REG_ADDR_TYPE VMC_CGEN_DBG_CAPTURE_ADDR_0 = 0x852a8;
        constexpr   XDB::REG_MASK_TYPE VMC_CGEN_DBG_CAPTURE_ADDR_0_VMC_CGEN_DBG_CAPTURE_ADDR = 0xffffffff;
        constexpr   int VMC_CGEN_DBG_CAPTURE_ADDR_0_VMC_CGEN_DBG_CAPTURE_ADDR_OFFSET = 0;
        constexpr   int VMC_CGEN_DBG_CAPTURE_ADDR_0_VMC_CGEN_DBG_CAPTURE_ADDR_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_CGEN_DBG_CONTEXT_DATA0_0
        constexpr  XDB::REG_ADDR_TYPE VMC_CGEN_DBG_CONTEXT_DATA0_0 = 0x852b0;
        constexpr   XDB::REG_MASK_TYPE VMC_CGEN_DBG_CONTEXT_DATA0_0_VMC_CGEN_DBG_CONTEXT_DATA0 = 0xffffffff;
        constexpr   int VMC_CGEN_DBG_CONTEXT_DATA0_0_VMC_CGEN_DBG_CONTEXT_DATA0_OFFSET = 0;
        constexpr   int VMC_CGEN_DBG_CONTEXT_DATA0_0_VMC_CGEN_DBG_CONTEXT_DATA0_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_CGEN_DBG_CONTEXT_DATA1_0
        constexpr  XDB::REG_ADDR_TYPE VMC_CGEN_DBG_CONTEXT_DATA1_0 = 0x852b4;
        constexpr   XDB::REG_MASK_TYPE VMC_CGEN_DBG_CONTEXT_DATA1_0_VMC_CGEN_DBG_CONTEXT_DATA1 = 0xffff;
        constexpr   int VMC_CGEN_DBG_CONTEXT_DATA1_0_VMC_CGEN_DBG_CONTEXT_DATA1_OFFSET = 0;
        constexpr   int VMC_CGEN_DBG_CONTEXT_DATA1_0_VMC_CGEN_DBG_CONTEXT_DATA1_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_CGEN_DBG_STORE_DATA0_0
        constexpr  XDB::REG_ADDR_TYPE VMC_CGEN_DBG_STORE_DATA0_0 = 0x852c0;
        constexpr   XDB::REG_MASK_TYPE VMC_CGEN_DBG_STORE_DATA0_0_VMC_CGEN_DBG_STORE_DATA0 = 0xffffffff;
        constexpr   int VMC_CGEN_DBG_STORE_DATA0_0_VMC_CGEN_DBG_STORE_DATA0_OFFSET = 0;
        constexpr   int VMC_CGEN_DBG_STORE_DATA0_0_VMC_CGEN_DBG_STORE_DATA0_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_CGEN_DBG_STORE_DATA1_0
        constexpr  XDB::REG_ADDR_TYPE VMC_CGEN_DBG_STORE_DATA1_0 = 0x852c4;
        constexpr   XDB::REG_MASK_TYPE VMC_CGEN_DBG_STORE_DATA1_0_VMC_CGEN_DBG_STORE_DATA1 = 0xffffffff;
        constexpr   int VMC_CGEN_DBG_STORE_DATA1_0_VMC_CGEN_DBG_STORE_DATA1_OFFSET = 0;
        constexpr   int VMC_CGEN_DBG_STORE_DATA1_0_VMC_CGEN_DBG_STORE_DATA1_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_CGEN_DBG_STORE_DATA2_0
        constexpr  XDB::REG_ADDR_TYPE VMC_CGEN_DBG_STORE_DATA2_0 = 0x852c8;
        constexpr   XDB::REG_MASK_TYPE VMC_CGEN_DBG_STORE_DATA2_0_VMC_CGEN_DBG_STORE_DATA2 = 0xffffffff;
        constexpr   int VMC_CGEN_DBG_STORE_DATA2_0_VMC_CGEN_DBG_STORE_DATA2_OFFSET = 0;
        constexpr   int VMC_CGEN_DBG_STORE_DATA2_0_VMC_CGEN_DBG_STORE_DATA2_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_CGEN_DBG_CAPTURE_CRC32_LO_0
        constexpr  XDB::REG_ADDR_TYPE VMC_CGEN_DBG_CAPTURE_CRC32_LO_0 = 0x852d0;
        constexpr   XDB::REG_MASK_TYPE VMC_CGEN_DBG_CAPTURE_CRC32_LO_0_VMC_CGEN_DBG_CAPTURE_CRC32_LO = 0xffffffff;
        constexpr   int VMC_CGEN_DBG_CAPTURE_CRC32_LO_0_VMC_CGEN_DBG_CAPTURE_CRC32_LO_OFFSET = 0;
        constexpr   int VMC_CGEN_DBG_CAPTURE_CRC32_LO_0_VMC_CGEN_DBG_CAPTURE_CRC32_LO_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_CGEN_DBG_CAPTURE_CRC32_HI_0
        constexpr  XDB::REG_ADDR_TYPE VMC_CGEN_DBG_CAPTURE_CRC32_HI_0 = 0x852d4;
        constexpr   XDB::REG_MASK_TYPE VMC_CGEN_DBG_CAPTURE_CRC32_HI_0_VMC_CGEN_DBG_CAPTURE_CRC32_HI = 0xffffffff;
        constexpr   int VMC_CGEN_DBG_CAPTURE_CRC32_HI_0_VMC_CGEN_DBG_CAPTURE_CRC32_HI_OFFSET = 0;
        constexpr   int VMC_CGEN_DBG_CAPTURE_CRC32_HI_0_VMC_CGEN_DBG_CAPTURE_CRC32_HI_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_CGEN_DES_CSR_0
        constexpr  XDB::REG_ADDR_TYPE VMC_CGEN_DES_CSR_0 = 0x85240;
        constexpr   XDB::REG_MASK_TYPE VMC_CGEN_DES_CSR_0_VMC_CGEN_DES_CSR = 0xffffffff;
        constexpr   int VMC_CGEN_DES_CSR_0_VMC_CGEN_DES_CSR_OFFSET = 0;
        constexpr   int VMC_CGEN_DES_CSR_0_VMC_CGEN_DES_CSR_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_CGEN_DES_SEQNUM_0
        constexpr  XDB::REG_ADDR_TYPE VMC_CGEN_DES_SEQNUM_0 = 0x85244;
        constexpr   XDB::REG_MASK_TYPE VMC_CGEN_DES_SEQNUM_0_VMC_CGEN_DES_SEQNUM = 0xffffffff;
        constexpr   int VMC_CGEN_DES_SEQNUM_0_VMC_CGEN_DES_SEQNUM_OFFSET = 0;
        constexpr   int VMC_CGEN_DES_SEQNUM_0_VMC_CGEN_DES_SEQNUM_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_CGEN_DES_COUNT_0
        constexpr  XDB::REG_ADDR_TYPE VMC_CGEN_DES_COUNT_0 = 0x85248;
        constexpr   XDB::REG_MASK_TYPE VMC_CGEN_DES_COUNT_0_VMC_CGEN_DES_COUNT = 0xffffffff;
        constexpr   int VMC_CGEN_DES_COUNT_0_VMC_CGEN_DES_COUNT_OFFSET = 0;
        constexpr   int VMC_CGEN_DES_COUNT_0_VMC_CGEN_DES_COUNT_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_CGEN_DES0_0
        constexpr  XDB::REG_ADDR_TYPE VMC_CGEN_DES0_0 = 0x85250;
        constexpr   XDB::REG_MASK_TYPE VMC_CGEN_DES0_0_VMC_CGEN_DES0 = 0xffffffff;
        constexpr   int VMC_CGEN_DES0_0_VMC_CGEN_DES0_OFFSET = 0;
        constexpr   int VMC_CGEN_DES0_0_VMC_CGEN_DES0_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_CGEN_DES1_0
        constexpr  XDB::REG_ADDR_TYPE VMC_CGEN_DES1_0 = 0x85258;
        constexpr   XDB::REG_MASK_TYPE VMC_CGEN_DES1_0_VMC_CGEN_DES1 = 0xffffffff;
        constexpr   int VMC_CGEN_DES1_0_VMC_CGEN_DES1_OFFSET = 0;
        constexpr   int VMC_CGEN_DES1_0_VMC_CGEN_DES1_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_CGEN_DES2_0
        constexpr  XDB::REG_ADDR_TYPE VMC_CGEN_DES2_0 = 0x85260;
        constexpr   XDB::REG_MASK_TYPE VMC_CGEN_DES2_0_VMC_CGEN_DES2 = 0xffffffff;
        constexpr   int VMC_CGEN_DES2_0_VMC_CGEN_DES2_OFFSET = 0;
        constexpr   int VMC_CGEN_DES2_0_VMC_CGEN_DES2_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_CGEN_DES3_0
        constexpr  XDB::REG_ADDR_TYPE VMC_CGEN_DES3_0 = 0x85268;
        constexpr   XDB::REG_MASK_TYPE VMC_CGEN_DES3_0_VMC_CGEN_DES3 = 0xffffffff;
        constexpr   int VMC_CGEN_DES3_0_VMC_CGEN_DES3_OFFSET = 0;
        constexpr   int VMC_CGEN_DES3_0_VMC_CGEN_DES3_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_CGEN_DES0_COUNT_0
        constexpr  XDB::REG_ADDR_TYPE VMC_CGEN_DES0_COUNT_0 = 0x85254;
        constexpr   XDB::REG_MASK_TYPE VMC_CGEN_DES0_COUNT_0_VMC_CGEN_DES0_COUNT = 0xffffffff;
        constexpr   int VMC_CGEN_DES0_COUNT_0_VMC_CGEN_DES0_COUNT_OFFSET = 0;
        constexpr   int VMC_CGEN_DES0_COUNT_0_VMC_CGEN_DES0_COUNT_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_CGEN_DES1_COUNT_0
        constexpr  XDB::REG_ADDR_TYPE VMC_CGEN_DES1_COUNT_0 = 0x8525c;
        constexpr   XDB::REG_MASK_TYPE VMC_CGEN_DES1_COUNT_0_VMC_CGEN_DES1_COUNT = 0xffffffff;
        constexpr   int VMC_CGEN_DES1_COUNT_0_VMC_CGEN_DES1_COUNT_OFFSET = 0;
        constexpr   int VMC_CGEN_DES1_COUNT_0_VMC_CGEN_DES1_COUNT_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_CGEN_DES2_COUNT_0
        constexpr  XDB::REG_ADDR_TYPE VMC_CGEN_DES2_COUNT_0 = 0x85264;
        constexpr   XDB::REG_MASK_TYPE VMC_CGEN_DES2_COUNT_0_VMC_CGEN_DES2_COUNT = 0xffffffff;
        constexpr   int VMC_CGEN_DES2_COUNT_0_VMC_CGEN_DES2_COUNT_OFFSET = 0;
        constexpr   int VMC_CGEN_DES2_COUNT_0_VMC_CGEN_DES2_COUNT_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_CGEN_DES3_COUNT_0
        constexpr  XDB::REG_ADDR_TYPE VMC_CGEN_DES3_COUNT_0 = 0x8526c;
        constexpr   XDB::REG_MASK_TYPE VMC_CGEN_DES3_COUNT_0_VMC_CGEN_DES3_COUNT = 0xffffffff;
        constexpr   int VMC_CGEN_DES3_COUNT_0_VMC_CGEN_DES3_COUNT_OFFSET = 0;
        constexpr   int VMC_CGEN_DES3_COUNT_0_VMC_CGEN_DES3_COUNT_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_DCM_DES_FILTER_0
        constexpr  XDB::REG_ADDR_TYPE VMC_DCM_DES_FILTER_0 = 0x85310;
        constexpr   XDB::REG_MASK_TYPE VMC_DCM_DES_FILTER_0_VMC_DCM_DES_FILTER = 0xffffffff;
        constexpr   int VMC_DCM_DES_FILTER_0_VMC_DCM_DES_FILTER_OFFSET = 0;
        constexpr   int VMC_DCM_DES_FILTER_0_VMC_DCM_DES_FILTER_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_DCM_DES_SEQNUM_0
        constexpr  XDB::REG_ADDR_TYPE VMC_DCM_DES_SEQNUM_0 = 0x85314;
        constexpr   XDB::REG_MASK_TYPE VMC_DCM_DES_SEQNUM_0_VMC_DCM_DES_SEQNUM = 0xffffffff;
        constexpr   int VMC_DCM_DES_SEQNUM_0_VMC_DCM_DES_SEQNUM_OFFSET = 0;
        constexpr   int VMC_DCM_DES_SEQNUM_0_VMC_DCM_DES_SEQNUM_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_RTE_IO_CTRL_0
        constexpr  XDB::REG_ADDR_TYPE VMC_RTE_IO_CTRL_0 = 0x85430;
        constexpr   XDB::REG_MASK_TYPE VMC_RTE_IO_CTRL_0_VMC_RTE_IO_CTRL = 0xffffffff;
        constexpr   int VMC_RTE_IO_CTRL_0_VMC_RTE_IO_CTRL_OFFSET = 0;
        constexpr   int VMC_RTE_IO_CTRL_0_VMC_RTE_IO_CTRL_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_RTE_IN_CSR0_0
        constexpr  XDB::REG_ADDR_TYPE VMC_RTE_IN_CSR0_0 = 0x85434;
        constexpr   XDB::REG_MASK_TYPE VMC_RTE_IN_CSR0_0_VMC_RTE_IN_CSR0 = 0xffffffff;
        constexpr   int VMC_RTE_IN_CSR0_0_VMC_RTE_IN_CSR0_OFFSET = 0;
        constexpr   int VMC_RTE_IN_CSR0_0_VMC_RTE_IN_CSR0_RESET = 0x0;
      // End Module VMC
      // Begin Module VMC
        // Definitions for VMC_VMC::VMC_RST_1
        constexpr  XDB::REG_ADDR_TYPE VMC_RST_1 = 0x480000;
        constexpr   XDB::REG_MASK_TYPE VMC_RST_1_VMC_RST = 0x7;
        constexpr   int VMC_RST_1_VMC_RST_OFFSET = 0;
        constexpr   int VMC_RST_1_VMC_RST_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_FW_REV_1
        constexpr  XDB::REG_ADDR_TYPE VMC_FW_REV_1 = 0x480004;
        constexpr   XDB::REG_MASK_TYPE VMC_FW_REV_1_VMC_FW_REV = 0xffffff;
        constexpr   int VMC_FW_REV_1_VMC_FW_REV_OFFSET = 0;
        constexpr   int VMC_FW_REV_1_VMC_FW_REV_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_TEST_REG_1
        constexpr  XDB::REG_ADDR_TYPE VMC_TEST_REG_1 = 0x480008;
        constexpr   XDB::REG_MASK_TYPE VMC_TEST_REG_1_VMC_TEST_REG = 0xffffffff;
        constexpr   int VMC_TEST_REG_1_VMC_TEST_REG_OFFSET = 0;
        constexpr   int VMC_TEST_REG_1_VMC_TEST_REG_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_TEST_POINT_REG_1
        constexpr  XDB::REG_ADDR_TYPE VMC_TEST_POINT_REG_1 = 0x48000c;
        constexpr   XDB::REG_MASK_TYPE VMC_TEST_POINT_REG_1_VMC_TEST_POINT_REG = 0x1;
        constexpr   int VMC_TEST_POINT_REG_1_VMC_TEST_POINT_REG_OFFSET = 0;
        constexpr   int VMC_TEST_POINT_REG_1_VMC_TEST_POINT_REG_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_SIGNAL_ID_1
        constexpr  XDB::REG_ADDR_TYPE VMC_SIGNAL_ID_1 = 0x481000;
        constexpr   XDB::REG_MASK_TYPE VMC_SIGNAL_ID_1_VMC_SIGNAL_ID = 0x1fff;
        constexpr   int VMC_SIGNAL_ID_1_VMC_SIGNAL_ID_OFFSET = 0;
        constexpr   int VMC_SIGNAL_ID_1_VMC_SIGNAL_ID_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_SITE_ID_1
        constexpr  XDB::REG_ADDR_TYPE VMC_SITE_ID_1 = 0x481100;
        constexpr   XDB::REG_MASK_TYPE VMC_SITE_ID_1_VMC_SITE_ID = 0x1ff;
        constexpr   int VMC_SITE_ID_1_VMC_SITE_ID_OFFSET = 0;
        constexpr   int VMC_SITE_ID_1_VMC_SITE_ID_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_SCAN_CFG_BUS_1
        constexpr  XDB::REG_ADDR_TYPE VMC_SCAN_CFG_BUS_1 = 0x481800;
        constexpr   XDB::REG_MASK_TYPE VMC_SCAN_CFG_BUS_1_VMC_SCAN_CFG_BUS = 0xffff;
        constexpr   int VMC_SCAN_CFG_BUS_1_VMC_SCAN_CFG_BUS_OFFSET = 0;
        constexpr   int VMC_SCAN_CFG_BUS_1_VMC_SCAN_CFG_BUS_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_VGEN_CSR_1
        constexpr  XDB::REG_ADDR_TYPE VMC_VGEN_CSR_1 = 0x482000;
        constexpr   XDB::REG_MASK_TYPE VMC_VGEN_CSR_1_VMC_VGEN_CSR = 0xffffffff;
        constexpr   int VMC_VGEN_CSR_1_VMC_VGEN_CSR_OFFSET = 0;
        constexpr   int VMC_VGEN_CSR_1_VMC_VGEN_CSR_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_VGEN_CACHE_STATUS_1
        constexpr  XDB::REG_ADDR_TYPE VMC_VGEN_CACHE_STATUS_1 = 0x482004;
        constexpr   XDB::REG_MASK_TYPE VMC_VGEN_CACHE_STATUS_1_VMC_VGEN_CACHE_STATUS = 0xffffffff;
        constexpr   int VMC_VGEN_CACHE_STATUS_1_VMC_VGEN_CACHE_STATUS_OFFSET = 0;
        constexpr   int VMC_VGEN_CACHE_STATUS_1_VMC_VGEN_CACHE_STATUS_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_VGEN_CSR2_1
        constexpr  XDB::REG_ADDR_TYPE VMC_VGEN_CSR2_1 = 0x482008;
        constexpr   XDB::REG_MASK_TYPE VMC_VGEN_CSR2_1_VMC_VGEN_CSR2 = 0xffffffff;
        constexpr   int VMC_VGEN_CSR2_1_VMC_VGEN_CSR2_OFFSET = 0;
        constexpr   int VMC_VGEN_CSR2_1_VMC_VGEN_CSR2_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_VGEN_STAT_1
        constexpr  XDB::REG_ADDR_TYPE VMC_VGEN_STAT_1 = 0x48200c;
        constexpr   XDB::REG_MASK_TYPE VMC_VGEN_STAT_1_VMC_VGEN_STAT = 0xffffffff;
        constexpr   int VMC_VGEN_STAT_1_VMC_VGEN_STAT_OFFSET = 0;
        constexpr   int VMC_VGEN_STAT_1_VMC_VGEN_STAT_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_PVC_RUN_PTR_1
        constexpr  XDB::REG_ADDR_TYPE VMC_PVC_RUN_PTR_1 = 0x482010;
        constexpr   XDB::REG_MASK_TYPE VMC_PVC_RUN_PTR_1_VMC_PVC_RUN_PTR = 0x1ffffff;
        constexpr   int VMC_PVC_RUN_PTR_1_VMC_PVC_RUN_PTR_OFFSET = 0;
        constexpr   int VMC_PVC_RUN_PTR_1_VMC_PVC_RUN_PTR_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_PVC_RUN_BASE_1
        constexpr  XDB::REG_ADDR_TYPE VMC_PVC_RUN_BASE_1 = 0x482014;
        constexpr   XDB::REG_MASK_TYPE VMC_PVC_RUN_BASE_1_VMC_PVC_RUN_BASE = 0x1ffffc0;
        constexpr   int VMC_PVC_RUN_BASE_1_VMC_PVC_RUN_BASE_OFFSET = 6;
        constexpr   int VMC_PVC_RUN_BASE_1_VMC_PVC_RUN_BASE_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_SEQ_IPTR_CHKSUM_1
        constexpr  XDB::REG_ADDR_TYPE VMC_SEQ_IPTR_CHKSUM_1 = 0x482018;
        constexpr   XDB::REG_MASK_TYPE VMC_SEQ_IPTR_CHKSUM_1_VMC_SEQ_IPTR_CHKSUM = 0xffffffff;
        constexpr   int VMC_SEQ_IPTR_CHKSUM_1_VMC_SEQ_IPTR_CHKSUM_OFFSET = 0;
        constexpr   int VMC_SEQ_IPTR_CHKSUM_1_VMC_SEQ_IPTR_CHKSUM_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_SEQ_CURR_IPTR_1
        constexpr  XDB::REG_ADDR_TYPE VMC_SEQ_CURR_IPTR_1 = 0x48201c;
        constexpr   XDB::REG_MASK_TYPE VMC_SEQ_CURR_IPTR_1_VMC_SEQ_CURR_IPTR = 0xffffffff;
        constexpr   int VMC_SEQ_CURR_IPTR_1_VMC_SEQ_CURR_IPTR_OFFSET = 0;
        constexpr   int VMC_SEQ_CURR_IPTR_1_VMC_SEQ_CURR_IPTR_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_SEQ_GOTO_PTR_4_1
        constexpr  XDB::REG_ADDR_TYPE VMC_SEQ_GOTO_PTR_4_1 = 0x482050;
        constexpr   XDB::REG_MASK_TYPE VMC_SEQ_GOTO_PTR_4_1_VMC_SEQ_GOTO_PTR_4 = 0x1ffffff;
        constexpr   int VMC_SEQ_GOTO_PTR_4_1_VMC_SEQ_GOTO_PTR_4_OFFSET = 0;
        constexpr   int VMC_SEQ_GOTO_PTR_4_1_VMC_SEQ_GOTO_PTR_4_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_SEQ_GOTO_PTR_5_1
        constexpr  XDB::REG_ADDR_TYPE VMC_SEQ_GOTO_PTR_5_1 = 0x482054;
        constexpr   XDB::REG_MASK_TYPE VMC_SEQ_GOTO_PTR_5_1_VMC_SEQ_GOTO_PTR_5 = 0x1ffffff;
        constexpr   int VMC_SEQ_GOTO_PTR_5_1_VMC_SEQ_GOTO_PTR_5_OFFSET = 0;
        constexpr   int VMC_SEQ_GOTO_PTR_5_1_VMC_SEQ_GOTO_PTR_5_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_SEQ_GOTO_PTR_6_1
        constexpr  XDB::REG_ADDR_TYPE VMC_SEQ_GOTO_PTR_6_1 = 0x482058;
        constexpr   XDB::REG_MASK_TYPE VMC_SEQ_GOTO_PTR_6_1_VMC_SEQ_GOTO_PTR_6 = 0x1ffffff;
        constexpr   int VMC_SEQ_GOTO_PTR_6_1_VMC_SEQ_GOTO_PTR_6_OFFSET = 0;
        constexpr   int VMC_SEQ_GOTO_PTR_6_1_VMC_SEQ_GOTO_PTR_6_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_SEQ_GOTO_PTR_7_1
        constexpr  XDB::REG_ADDR_TYPE VMC_SEQ_GOTO_PTR_7_1 = 0x48205c;
        constexpr   XDB::REG_MASK_TYPE VMC_SEQ_GOTO_PTR_7_1_VMC_SEQ_GOTO_PTR_7 = 0x1ffffff;
        constexpr   int VMC_SEQ_GOTO_PTR_7_1_VMC_SEQ_GOTO_PTR_7_OFFSET = 0;
        constexpr   int VMC_SEQ_GOTO_PTR_7_1_VMC_SEQ_GOTO_PTR_7_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_SCAN_ID_1
        constexpr  XDB::REG_ADDR_TYPE VMC_SCAN_ID_1 = 0x482200;
        constexpr   XDB::REG_MASK_TYPE VMC_SCAN_ID_1_VMC_SCAN_ID = 0x3f;
        constexpr   int VMC_SCAN_ID_1_VMC_SCAN_ID_OFFSET = 0;
        constexpr   int VMC_SCAN_ID_1_VMC_SCAN_ID_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_SCAN_CSR_1
        constexpr  XDB::REG_ADDR_TYPE VMC_SCAN_CSR_1 = 0x483100;
        constexpr   XDB::REG_MASK_TYPE VMC_SCAN_CSR_1_VMC_SCAN_CSR = 0x3ffff;
        constexpr   int VMC_SCAN_CSR_1_VMC_SCAN_CSR_OFFSET = 0;
        constexpr   int VMC_SCAN_CSR_1_VMC_SCAN_CSR_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_SCAN_RUN_PTR_1
        constexpr  XDB::REG_ADDR_TYPE VMC_SCAN_RUN_PTR_1 = 0x483110;
        constexpr   XDB::REG_MASK_TYPE VMC_SCAN_RUN_PTR_1_VMC_SCAN_RUN_PTR = 0x1ffffff;
        constexpr   int VMC_SCAN_RUN_PTR_1_VMC_SCAN_RUN_PTR_OFFSET = 0;
        constexpr   int VMC_SCAN_RUN_PTR_1_VMC_SCAN_RUN_PTR_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_SCAN_RUN_OFFSET_1
        constexpr  XDB::REG_ADDR_TYPE VMC_SCAN_RUN_OFFSET_1 = 0x483114;
        constexpr   XDB::REG_MASK_TYPE VMC_SCAN_RUN_OFFSET_1_VMC_SCAN_RUN_OFFSET = 0x7f;
        constexpr   int VMC_SCAN_RUN_OFFSET_1_VMC_SCAN_RUN_OFFSET_OFFSET = 0;
        constexpr   int VMC_SCAN_RUN_OFFSET_1_VMC_SCAN_RUN_OFFSET_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_PVL_STREAM_1
        constexpr  XDB::REG_ADDR_TYPE VMC_PVL_STREAM_1 = 0x484000;
        constexpr   XDB::REG_MASK_TYPE VMC_PVL_STREAM_1_VMC_PVL_STREAM = 0xffffffff;
        constexpr   int VMC_PVL_STREAM_1_VMC_PVL_STREAM_OFFSET = 0;
        constexpr   int VMC_PVL_STREAM_1_VMC_PVL_STREAM_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_SVL_STREAM_1
        constexpr  XDB::REG_ADDR_TYPE VMC_SVL_STREAM_1 = 0x484004;
        constexpr   XDB::REG_MASK_TYPE VMC_SVL_STREAM_1_VMC_SVL_STREAM = 0xffffffff;
        constexpr   int VMC_SVL_STREAM_1_VMC_SVL_STREAM_OFFSET = 0;
        constexpr   int VMC_SVL_STREAM_1_VMC_SVL_STREAM_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_VLD_PTR_1
        constexpr  XDB::REG_ADDR_TYPE VMC_VLD_PTR_1 = 0x484010;
        constexpr   XDB::REG_MASK_TYPE VMC_VLD_PTR_1_VMC_VLD_PTR = 0x1ffffff;
        constexpr   int VMC_VLD_PTR_1_VMC_VLD_PTR_OFFSET = 0;
        constexpr   int VMC_VLD_PTR_1_VMC_VLD_PTR_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_VLD_CSR_1
        constexpr  XDB::REG_ADDR_TYPE VMC_VLD_CSR_1 = 0x484014;
        constexpr   XDB::REG_MASK_TYPE VMC_VLD_CSR_1_VMC_VLD_CSR = 0x1fffffff;
        constexpr   int VMC_VLD_CSR_1_VMC_VLD_CSR_OFFSET = 0;
        constexpr   int VMC_VLD_CSR_1_VMC_VLD_CSR_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_VLD_COUNT_EXPECT_1
        constexpr  XDB::REG_ADDR_TYPE VMC_VLD_COUNT_EXPECT_1 = 0x484018;
        constexpr   XDB::REG_MASK_TYPE VMC_VLD_COUNT_EXPECT_1_VMC_VLD_COUNT_EXPECT = 0x1ffffff;
        constexpr   int VMC_VLD_COUNT_EXPECT_1_VMC_VLD_COUNT_EXPECT_OFFSET = 0;
        constexpr   int VMC_VLD_COUNT_EXPECT_1_VMC_VLD_COUNT_EXPECT_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_VLD_COUNT_ACTUAL_1
        constexpr  XDB::REG_ADDR_TYPE VMC_VLD_COUNT_ACTUAL_1 = 0x48401c;
        constexpr   XDB::REG_MASK_TYPE VMC_VLD_COUNT_ACTUAL_1_VMC_VLD_COUNT_ACTUAL = 0x1ffffff;
        constexpr   int VMC_VLD_COUNT_ACTUAL_1_VMC_VLD_COUNT_ACTUAL_OFFSET = 0;
        constexpr   int VMC_VLD_COUNT_ACTUAL_1_VMC_VLD_COUNT_ACTUAL_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_VLD_BAD_HDR_COUNT_1
        constexpr  XDB::REG_ADDR_TYPE VMC_VLD_BAD_HDR_COUNT_1 = 0x484020;
        constexpr   XDB::REG_MASK_TYPE VMC_VLD_BAD_HDR_COUNT_1_VMC_VLD_BAD_HDR_COUNT = 0x1ffffff;
        constexpr   int VMC_VLD_BAD_HDR_COUNT_1_VMC_VLD_BAD_HDR_COUNT_OFFSET = 0;
        constexpr   int VMC_VLD_BAD_HDR_COUNT_1_VMC_VLD_BAD_HDR_COUNT_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_VLD_BAD_HDR_1ST_ERR_1
        constexpr  XDB::REG_ADDR_TYPE VMC_VLD_BAD_HDR_1ST_ERR_1 = 0x484028;
        constexpr   XDB::REG_MASK_TYPE VMC_VLD_BAD_HDR_1ST_ERR_1_VMC_VLD_BAD_HDR_1ST_ERR = 0x1ffffff;
        constexpr   int VMC_VLD_BAD_HDR_1ST_ERR_1_VMC_VLD_BAD_HDR_1ST_ERR_OFFSET = 0;
        constexpr   int VMC_VLD_BAD_HDR_1ST_ERR_1_VMC_VLD_BAD_HDR_1ST_ERR_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_VLD_BAD_CRC16_COUNT_1
        constexpr  XDB::REG_ADDR_TYPE VMC_VLD_BAD_CRC16_COUNT_1 = 0x484024;
        constexpr   XDB::REG_MASK_TYPE VMC_VLD_BAD_CRC16_COUNT_1_VMC_VLD_BAD_CRC16_COUNT = 0x1ffffff;
        constexpr   int VMC_VLD_BAD_CRC16_COUNT_1_VMC_VLD_BAD_CRC16_COUNT_OFFSET = 0;
        constexpr   int VMC_VLD_BAD_CRC16_COUNT_1_VMC_VLD_BAD_CRC16_COUNT_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_VLD_BAD_CRC16_1ST_ERR_1
        constexpr  XDB::REG_ADDR_TYPE VMC_VLD_BAD_CRC16_1ST_ERR_1 = 0x48402c;
        constexpr   XDB::REG_MASK_TYPE VMC_VLD_BAD_CRC16_1ST_ERR_1_VMC_VLD_BAD_CRC16_1ST_ERR = 0x1ffffff;
        constexpr   int VMC_VLD_BAD_CRC16_1ST_ERR_1_VMC_VLD_BAD_CRC16_1ST_ERR_OFFSET = 0;
        constexpr   int VMC_VLD_BAD_CRC16_1ST_ERR_1_VMC_VLD_BAD_CRC16_1ST_ERR_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_VLD_FINAL_CRC16_1
        constexpr  XDB::REG_ADDR_TYPE VMC_VLD_FINAL_CRC16_1 = 0x484030;
        constexpr   XDB::REG_MASK_TYPE VMC_VLD_FINAL_CRC16_1_VMC_VLD_FINAL_CRC16 = 0xffff;
        constexpr   int VMC_VLD_FINAL_CRC16_1_VMC_VLD_FINAL_CRC16_OFFSET = 0;
        constexpr   int VMC_VLD_FINAL_CRC16_1_VMC_VLD_FINAL_CRC16_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_VLD_FINAL_CRC32_1
        constexpr  XDB::REG_ADDR_TYPE VMC_VLD_FINAL_CRC32_1 = 0x484034;
        constexpr   XDB::REG_MASK_TYPE VMC_VLD_FINAL_CRC32_1_VMC_VLD_FINAL_CRC32 = 0xffffffff;
        constexpr   int VMC_VLD_FINAL_CRC32_1_VMC_VLD_FINAL_CRC32_OFFSET = 0;
        constexpr   int VMC_VLD_FINAL_CRC32_1_VMC_VLD_FINAL_CRC32_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_VLC_DA_MASK_1
        constexpr  XDB::REG_ADDR_TYPE VMC_VLC_DA_MASK_1 = 0x48403c;
        constexpr   XDB::REG_MASK_TYPE VMC_VLC_DA_MASK_1_VMC_VLC_DA_MASK = 0xffffffff;
        constexpr   int VMC_VLC_DA_MASK_1_VMC_VLC_DA_MASK_OFFSET = 0;
        constexpr   int VMC_VLC_DA_MASK_1_VMC_VLC_DA_MASK_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_VLC_DIRECT_ACCESS_1
        constexpr  XDB::REG_ADDR_TYPE VMC_VLC_DIRECT_ACCESS_1 = 0x484040;
        constexpr   XDB::REG_MASK_TYPE VMC_VLC_DIRECT_ACCESS_1_VMC_VLC_DIRECT_ACCESS = 0xffffffff;
        constexpr   int VMC_VLC_DIRECT_ACCESS_1_VMC_VLC_DIRECT_ACCESS_OFFSET = 0;
        constexpr   int VMC_VLC_DIRECT_ACCESS_1_VMC_VLC_DIRECT_ACCESS_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_VLC_DIRECT_ACCESS_0_1
        constexpr  XDB::REG_ADDR_TYPE VMC_VLC_DIRECT_ACCESS_0_1 = 0x4840c0;
        constexpr   XDB::REG_MASK_TYPE VMC_VLC_DIRECT_ACCESS_0_1_VMC_VLC_DIRECT_ACCESS_0 = 0xffffffff;
        constexpr   int VMC_VLC_DIRECT_ACCESS_0_1_VMC_VLC_DIRECT_ACCESS_0_OFFSET = 0;
        constexpr   int VMC_VLC_DIRECT_ACCESS_0_1_VMC_VLC_DIRECT_ACCESS_0_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_VLC_DIRECT_ACCESS_1_1
        constexpr  XDB::REG_ADDR_TYPE VMC_VLC_DIRECT_ACCESS_1_1 = 0x4840c8;
        constexpr   XDB::REG_MASK_TYPE VMC_VLC_DIRECT_ACCESS_1_1_VMC_VLC_DIRECT_ACCESS_1 = 0xffffffff;
        constexpr   int VMC_VLC_DIRECT_ACCESS_1_1_VMC_VLC_DIRECT_ACCESS_1_OFFSET = 0;
        constexpr   int VMC_VLC_DIRECT_ACCESS_1_1_VMC_VLC_DIRECT_ACCESS_1_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_VLC_DIRECT_ACCESS_2_1
        constexpr  XDB::REG_ADDR_TYPE VMC_VLC_DIRECT_ACCESS_2_1 = 0x4840d0;
        constexpr   XDB::REG_MASK_TYPE VMC_VLC_DIRECT_ACCESS_2_1_VMC_VLC_DIRECT_ACCESS_2 = 0xffffffff;
        constexpr   int VMC_VLC_DIRECT_ACCESS_2_1_VMC_VLC_DIRECT_ACCESS_2_OFFSET = 0;
        constexpr   int VMC_VLC_DIRECT_ACCESS_2_1_VMC_VLC_DIRECT_ACCESS_2_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_VLC_DIRECT_ACCESS_3_1
        constexpr  XDB::REG_ADDR_TYPE VMC_VLC_DIRECT_ACCESS_3_1 = 0x4840d8;
        constexpr   XDB::REG_MASK_TYPE VMC_VLC_DIRECT_ACCESS_3_1_VMC_VLC_DIRECT_ACCESS_3 = 0xffffffff;
        constexpr   int VMC_VLC_DIRECT_ACCESS_3_1_VMC_VLC_DIRECT_ACCESS_3_OFFSET = 0;
        constexpr   int VMC_VLC_DIRECT_ACCESS_3_1_VMC_VLC_DIRECT_ACCESS_3_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_VLC_DIRECT_ACCESS_4_1
        constexpr  XDB::REG_ADDR_TYPE VMC_VLC_DIRECT_ACCESS_4_1 = 0x4840e0;
        constexpr   XDB::REG_MASK_TYPE VMC_VLC_DIRECT_ACCESS_4_1_VMC_VLC_DIRECT_ACCESS_4 = 0xffffffff;
        constexpr   int VMC_VLC_DIRECT_ACCESS_4_1_VMC_VLC_DIRECT_ACCESS_4_OFFSET = 0;
        constexpr   int VMC_VLC_DIRECT_ACCESS_4_1_VMC_VLC_DIRECT_ACCESS_4_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_VLC_DIRECT_ACCESS_5_1
        constexpr  XDB::REG_ADDR_TYPE VMC_VLC_DIRECT_ACCESS_5_1 = 0x4840e8;
        constexpr   XDB::REG_MASK_TYPE VMC_VLC_DIRECT_ACCESS_5_1_VMC_VLC_DIRECT_ACCESS_5 = 0xffffffff;
        constexpr   int VMC_VLC_DIRECT_ACCESS_5_1_VMC_VLC_DIRECT_ACCESS_5_OFFSET = 0;
        constexpr   int VMC_VLC_DIRECT_ACCESS_5_1_VMC_VLC_DIRECT_ACCESS_5_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_VLC_DIRECT_ACCESS_6_1
        constexpr  XDB::REG_ADDR_TYPE VMC_VLC_DIRECT_ACCESS_6_1 = 0x4840f0;
        constexpr   XDB::REG_MASK_TYPE VMC_VLC_DIRECT_ACCESS_6_1_VMC_VLC_DIRECT_ACCESS_6 = 0xffffffff;
        constexpr   int VMC_VLC_DIRECT_ACCESS_6_1_VMC_VLC_DIRECT_ACCESS_6_OFFSET = 0;
        constexpr   int VMC_VLC_DIRECT_ACCESS_6_1_VMC_VLC_DIRECT_ACCESS_6_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_VLC_STOP_VECTOR_0_1
        constexpr  XDB::REG_ADDR_TYPE VMC_VLC_STOP_VECTOR_0_1 = 0x484060;
        constexpr   XDB::REG_MASK_TYPE VMC_VLC_STOP_VECTOR_0_1_VMC_VLC_STOP_VECTOR_0 = 0xffffffff;
        constexpr   int VMC_VLC_STOP_VECTOR_0_1_VMC_VLC_STOP_VECTOR_0_OFFSET = 0;
        constexpr   int VMC_VLC_STOP_VECTOR_0_1_VMC_VLC_STOP_VECTOR_0_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_VLC_STOP_VECTOR_1_1
        constexpr  XDB::REG_ADDR_TYPE VMC_VLC_STOP_VECTOR_1_1 = 0x484064;
        constexpr   XDB::REG_MASK_TYPE VMC_VLC_STOP_VECTOR_1_1_VMC_VLC_STOP_VECTOR_1 = 0xffffffff;
        constexpr   int VMC_VLC_STOP_VECTOR_1_1_VMC_VLC_STOP_VECTOR_1_OFFSET = 0;
        constexpr   int VMC_VLC_STOP_VECTOR_1_1_VMC_VLC_STOP_VECTOR_1_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_VLC_STOP_VECTOR_2_1
        constexpr  XDB::REG_ADDR_TYPE VMC_VLC_STOP_VECTOR_2_1 = 0x484068;
        constexpr   XDB::REG_MASK_TYPE VMC_VLC_STOP_VECTOR_2_1_VMC_VLC_STOP_VECTOR_2 = 0xffffffff;
        constexpr   int VMC_VLC_STOP_VECTOR_2_1_VMC_VLC_STOP_VECTOR_2_OFFSET = 0;
        constexpr   int VMC_VLC_STOP_VECTOR_2_1_VMC_VLC_STOP_VECTOR_2_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_VLC_STOP_VECTOR_3_1
        constexpr  XDB::REG_ADDR_TYPE VMC_VLC_STOP_VECTOR_3_1 = 0x48406c;
        constexpr   XDB::REG_MASK_TYPE VMC_VLC_STOP_VECTOR_3_1_VMC_VLC_STOP_VECTOR_3 = 0xffffffff;
        constexpr   int VMC_VLC_STOP_VECTOR_3_1_VMC_VLC_STOP_VECTOR_3_OFFSET = 0;
        constexpr   int VMC_VLC_STOP_VECTOR_3_1_VMC_VLC_STOP_VECTOR_3_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_VLC_STOP_VECTOR_4_1
        constexpr  XDB::REG_ADDR_TYPE VMC_VLC_STOP_VECTOR_4_1 = 0x484070;
        constexpr   XDB::REG_MASK_TYPE VMC_VLC_STOP_VECTOR_4_1_VMC_VLC_STOP_VECTOR_4 = 0xffffffff;
        constexpr   int VMC_VLC_STOP_VECTOR_4_1_VMC_VLC_STOP_VECTOR_4_OFFSET = 0;
        constexpr   int VMC_VLC_STOP_VECTOR_4_1_VMC_VLC_STOP_VECTOR_4_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_VLC_STOP_VECTOR_5_1
        constexpr  XDB::REG_ADDR_TYPE VMC_VLC_STOP_VECTOR_5_1 = 0x484074;
        constexpr   XDB::REG_MASK_TYPE VMC_VLC_STOP_VECTOR_5_1_VMC_VLC_STOP_VECTOR_5 = 0xffffffff;
        constexpr   int VMC_VLC_STOP_VECTOR_5_1_VMC_VLC_STOP_VECTOR_5_OFFSET = 0;
        constexpr   int VMC_VLC_STOP_VECTOR_5_1_VMC_VLC_STOP_VECTOR_5_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_VLC_STOP_VECTOR_6_1
        constexpr  XDB::REG_ADDR_TYPE VMC_VLC_STOP_VECTOR_6_1 = 0x484078;
        constexpr   XDB::REG_MASK_TYPE VMC_VLC_STOP_VECTOR_6_1_VMC_VLC_STOP_VECTOR_6 = 0xffffffff;
        constexpr   int VMC_VLC_STOP_VECTOR_6_1_VMC_VLC_STOP_VECTOR_6_OFFSET = 0;
        constexpr   int VMC_VLC_STOP_VECTOR_6_1_VMC_VLC_STOP_VECTOR_6_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_VLC_CSR_1
        constexpr  XDB::REG_ADDR_TYPE VMC_VLC_CSR_1 = 0x484080;
        constexpr   XDB::REG_MASK_TYPE VMC_VLC_CSR_1_VMC_VLC_CSR = 0x1fffffff;
        constexpr   int VMC_VLC_CSR_1_VMC_VLC_CSR_OFFSET = 0;
        constexpr   int VMC_VLC_CSR_1_VMC_VLC_CSR_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_CLC_DIRECT_ACCESS_1
        constexpr  XDB::REG_ADDR_TYPE VMC_CLC_DIRECT_ACCESS_1 = 0x485040;
        constexpr   XDB::REG_MASK_TYPE VMC_CLC_DIRECT_ACCESS_1_VMC_CLC_DIRECT_ACCESS = 0xffffffff;
        constexpr   int VMC_CLC_DIRECT_ACCESS_1_VMC_CLC_DIRECT_ACCESS_OFFSET = 0;
        constexpr   int VMC_CLC_DIRECT_ACCESS_1_VMC_CLC_DIRECT_ACCESS_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_CLC_DIRECT_ACCESS_0_1
        constexpr  XDB::REG_ADDR_TYPE VMC_CLC_DIRECT_ACCESS_0_1 = 0x4850c0;
        constexpr   XDB::REG_MASK_TYPE VMC_CLC_DIRECT_ACCESS_0_1_VMC_CLC_DIRECT_ACCESS_0 = 0xffffffff;
        constexpr   int VMC_CLC_DIRECT_ACCESS_0_1_VMC_CLC_DIRECT_ACCESS_0_OFFSET = 0;
        constexpr   int VMC_CLC_DIRECT_ACCESS_0_1_VMC_CLC_DIRECT_ACCESS_0_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_CLC_DIRECT_ACCESS_1_1
        constexpr  XDB::REG_ADDR_TYPE VMC_CLC_DIRECT_ACCESS_1_1 = 0x4850c8;
        constexpr   XDB::REG_MASK_TYPE VMC_CLC_DIRECT_ACCESS_1_1_VMC_CLC_DIRECT_ACCESS_1 = 0xffffffff;
        constexpr   int VMC_CLC_DIRECT_ACCESS_1_1_VMC_CLC_DIRECT_ACCESS_1_OFFSET = 0;
        constexpr   int VMC_CLC_DIRECT_ACCESS_1_1_VMC_CLC_DIRECT_ACCESS_1_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_CLC_DIRECT_ACCESS_2_1
        constexpr  XDB::REG_ADDR_TYPE VMC_CLC_DIRECT_ACCESS_2_1 = 0x4850d0;
        constexpr   XDB::REG_MASK_TYPE VMC_CLC_DIRECT_ACCESS_2_1_VMC_CLC_DIRECT_ACCESS_2 = 0xffffffff;
        constexpr   int VMC_CLC_DIRECT_ACCESS_2_1_VMC_CLC_DIRECT_ACCESS_2_OFFSET = 0;
        constexpr   int VMC_CLC_DIRECT_ACCESS_2_1_VMC_CLC_DIRECT_ACCESS_2_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_CLC_CSR_1
        constexpr  XDB::REG_ADDR_TYPE VMC_CLC_CSR_1 = 0x485020;
        constexpr   XDB::REG_MASK_TYPE VMC_CLC_CSR_1_VMC_CLC_CSR = 0x1fffffff;
        constexpr   int VMC_CLC_CSR_1_VMC_CLC_CSR_OFFSET = 0;
        constexpr   int VMC_CLC_CSR_1_VMC_CLC_CSR_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_CLC_PTR_1
        constexpr  XDB::REG_ADDR_TYPE VMC_CLC_PTR_1 = 0x485000;
        constexpr   XDB::REG_MASK_TYPE VMC_CLC_PTR_1_VMC_CLC_PTR = 0x1ffffff;
        constexpr   int VMC_CLC_PTR_1_VMC_CLC_PTR_OFFSET = 0;
        constexpr   int VMC_CLC_PTR_1_VMC_CLC_PTR_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_CSC_CSR_1
        constexpr  XDB::REG_ADDR_TYPE VMC_CSC_CSR_1 = 0x485104;
        constexpr   XDB::REG_MASK_TYPE VMC_CSC_CSR_1_VMC_CSC_CSR = 0x3ffffff;
        constexpr   int VMC_CSC_CSR_1_VMC_CSC_CSR_OFFSET = 0;
        constexpr   int VMC_CSC_CSR_1_VMC_CSC_CSR_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_CSC_PTR_1
        constexpr  XDB::REG_ADDR_TYPE VMC_CSC_PTR_1 = 0x485100;
        constexpr   XDB::REG_MASK_TYPE VMC_CSC_PTR_1_VMC_CSC_PTR = 0x1ffffff;
        constexpr   int VMC_CSC_PTR_1_VMC_CSC_PTR_OFFSET = 0;
        constexpr   int VMC_CSC_PTR_1_VMC_CSC_PTR_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_CGEN_CSR_1
        constexpr  XDB::REG_ADDR_TYPE VMC_CGEN_CSR_1 = 0x485200;
        constexpr   XDB::REG_MASK_TYPE VMC_CGEN_CSR_1_VMC_CGEN_CSR = 0xfffff;
        constexpr   int VMC_CGEN_CSR_1_VMC_CGEN_CSR_OFFSET = 0;
        constexpr   int VMC_CGEN_CSR_1_VMC_CGEN_CSR_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_CAPTURE_COUNT_1
        constexpr  XDB::REG_ADDR_TYPE VMC_CAPTURE_COUNT_1 = 0x485204;
        constexpr   XDB::REG_MASK_TYPE VMC_CAPTURE_COUNT_1_VMC_CAPTURE_COUNT = 0x1ffffff;
        constexpr   int VMC_CAPTURE_COUNT_1_VMC_CAPTURE_COUNT_OFFSET = 0;
        constexpr   int VMC_CAPTURE_COUNT_1_VMC_CAPTURE_COUNT_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_CAPTURE_COUNT_DC_1
        constexpr  XDB::REG_ADDR_TYPE VMC_CAPTURE_COUNT_DC_1 = 0x485208;
        constexpr   XDB::REG_MASK_TYPE VMC_CAPTURE_COUNT_DC_1_VMC_CAPTURE_COUNT_DC = 0x1ffffff;
        constexpr   int VMC_CAPTURE_COUNT_DC_1_VMC_CAPTURE_COUNT_DC_OFFSET = 0;
        constexpr   int VMC_CAPTURE_COUNT_DC_1_VMC_CAPTURE_COUNT_DC_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_CAPTURE_COUNT_FC_1
        constexpr  XDB::REG_ADDR_TYPE VMC_CAPTURE_COUNT_FC_1 = 0x48520c;
        constexpr   XDB::REG_MASK_TYPE VMC_CAPTURE_COUNT_FC_1_VMC_CAPTURE_COUNT_FC = 0x1ffffff;
        constexpr   int VMC_CAPTURE_COUNT_FC_1_VMC_CAPTURE_COUNT_FC_OFFSET = 0;
        constexpr   int VMC_CAPTURE_COUNT_FC_1_VMC_CAPTURE_COUNT_FC_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_DCM_CSR_1
        constexpr  XDB::REG_ADDR_TYPE VMC_DCM_CSR_1 = 0x485300;
        constexpr   XDB::REG_MASK_TYPE VMC_DCM_CSR_1_VMC_DCM_CSR = 0x7fffffff;
        constexpr   int VMC_DCM_CSR_1_VMC_DCM_CSR_OFFSET = 0;
        constexpr   int VMC_DCM_CSR_1_VMC_DCM_CSR_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_DCM_RANGE_START_1
        constexpr  XDB::REG_ADDR_TYPE VMC_DCM_RANGE_START_1 = 0x485304;
        constexpr   XDB::REG_MASK_TYPE VMC_DCM_RANGE_START_1_VMC_DCM_RANGE_START = 0x1ffffff;
        constexpr   int VMC_DCM_RANGE_START_1_VMC_DCM_RANGE_START_OFFSET = 0;
        constexpr   int VMC_DCM_RANGE_START_1_VMC_DCM_RANGE_START_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_DCM_RANGE_STOP_1
        constexpr  XDB::REG_ADDR_TYPE VMC_DCM_RANGE_STOP_1 = 0x485308;
        constexpr   XDB::REG_MASK_TYPE VMC_DCM_RANGE_STOP_1_VMC_DCM_RANGE_STOP = 0x1ffffff;
        constexpr   int VMC_DCM_RANGE_STOP_1_VMC_DCM_RANGE_STOP_OFFSET = 0;
        constexpr   int VMC_DCM_RANGE_STOP_1_VMC_DCM_RANGE_STOP_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_DCM_HIT_COUNT_1
        constexpr  XDB::REG_ADDR_TYPE VMC_DCM_HIT_COUNT_1 = 0x48530c;
        constexpr   XDB::REG_MASK_TYPE VMC_DCM_HIT_COUNT_1_VMC_DCM_HIT_COUNT = 0x1ffffff;
        constexpr   int VMC_DCM_HIT_COUNT_1_VMC_DCM_HIT_COUNT_OFFSET = 0;
        constexpr   int VMC_DCM_HIT_COUNT_1_VMC_DCM_HIT_COUNT_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_STAT_FLG_1
        constexpr  XDB::REG_ADDR_TYPE VMC_STAT_FLG_1 = 0x485400;
        constexpr   XDB::REG_MASK_TYPE VMC_STAT_FLG_1_VMC_STAT_FLG = 0xff;
        constexpr   int VMC_STAT_FLG_1_VMC_STAT_FLG_OFFSET = 0;
        constexpr   int VMC_STAT_FLG_1_VMC_STAT_FLG_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_STAT_FLG_SET_1
        constexpr  XDB::REG_ADDR_TYPE VMC_STAT_FLG_SET_1 = 0x485404;
        constexpr   XDB::REG_MASK_TYPE VMC_STAT_FLG_SET_1_VMC_STAT_FLG_SET = 0xff;
        constexpr   int VMC_STAT_FLG_SET_1_VMC_STAT_FLG_SET_OFFSET = 0;
        constexpr   int VMC_STAT_FLG_SET_1_VMC_STAT_FLG_SET_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_STAT_FLG_CLR_1
        constexpr  XDB::REG_ADDR_TYPE VMC_STAT_FLG_CLR_1 = 0x485408;
        constexpr   XDB::REG_MASK_TYPE VMC_STAT_FLG_CLR_1_VMC_STAT_FLG_CLR = 0xff;
        constexpr   int VMC_STAT_FLG_CLR_1_VMC_STAT_FLG_CLR_OFFSET = 0;
        constexpr   int VMC_STAT_FLG_CLR_1_VMC_STAT_FLG_CLR_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_TRIG_FLG_EN_1
        constexpr  XDB::REG_ADDR_TYPE VMC_TRIG_FLG_EN_1 = 0x485420;
        constexpr   XDB::REG_MASK_TYPE VMC_TRIG_FLG_EN_1_VMC_TRIG_FLG_EN = 0xff;
        constexpr   int VMC_TRIG_FLG_EN_1_VMC_TRIG_FLG_EN_OFFSET = 0;
        constexpr   int VMC_TRIG_FLG_EN_1_VMC_TRIG_FLG_EN_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_TRIG_FLG_GEN_1
        constexpr  XDB::REG_ADDR_TYPE VMC_TRIG_FLG_GEN_1 = 0x485424;
        constexpr   XDB::REG_MASK_TYPE VMC_TRIG_FLG_GEN_1_VMC_TRIG_FLG_GEN = 0xff;
        constexpr   int VMC_TRIG_FLG_GEN_1_VMC_TRIG_FLG_GEN_OFFSET = 0;
        constexpr   int VMC_TRIG_FLG_GEN_1_VMC_TRIG_FLG_GEN_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_VLC_AUTO_INC_1
        constexpr  XDB::REG_ADDR_TYPE VMC_VLC_AUTO_INC_1 = 0x484084;
        constexpr   XDB::REG_MASK_TYPE VMC_VLC_AUTO_INC_1_VMC_VLC_AUTO_INC = 0x7fff;
        constexpr   int VMC_VLC_AUTO_INC_1_VMC_VLC_AUTO_INC_OFFSET = 0;
        constexpr   int VMC_VLC_AUTO_INC_1_VMC_VLC_AUTO_INC_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_CLC_AUTO_INC_1
        constexpr  XDB::REG_ADDR_TYPE VMC_CLC_AUTO_INC_1 = 0x485024;
        constexpr   XDB::REG_MASK_TYPE VMC_CLC_AUTO_INC_1_VMC_CLC_AUTO_INC = 0x7f;
        constexpr   int VMC_CLC_AUTO_INC_1_VMC_CLC_AUTO_INC_OFFSET = 0;
        constexpr   int VMC_CLC_AUTO_INC_1_VMC_CLC_AUTO_INC_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_VGEN_LOCAL_CTRLR_1
        constexpr  XDB::REG_ADDR_TYPE VMC_VGEN_LOCAL_CTRLR_1 = 0x482020;
        constexpr   XDB::REG_MASK_TYPE VMC_VGEN_LOCAL_CTRLR_1_VMC_VGEN_LOCAL_CTRLR = 0xffffffff;
        constexpr   int VMC_VGEN_LOCAL_CTRLR_1_VMC_VGEN_LOCAL_CTRLR_OFFSET = 0;
        constexpr   int VMC_VGEN_LOCAL_CTRLR_1_VMC_VGEN_LOCAL_CTRLR_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_VGEN_DBG_EMU_ADDR_1
        constexpr  XDB::REG_ADDR_TYPE VMC_VGEN_DBG_EMU_ADDR_1 = 0x482024;
        constexpr   XDB::REG_MASK_TYPE VMC_VGEN_DBG_EMU_ADDR_1_VMC_VGEN_DBG_EMU_ADDR = 0xffffffff;
        constexpr   int VMC_VGEN_DBG_EMU_ADDR_1_VMC_VGEN_DBG_EMU_ADDR_OFFSET = 0;
        constexpr   int VMC_VGEN_DBG_EMU_ADDR_1_VMC_VGEN_DBG_EMU_ADDR_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_VGEN_TAGGED_COUNT_OMNI_1
        constexpr  XDB::REG_ADDR_TYPE VMC_VGEN_TAGGED_COUNT_OMNI_1 = 0x482030;
        constexpr   XDB::REG_MASK_TYPE VMC_VGEN_TAGGED_COUNT_OMNI_1_VMC_VGEN_TAGGED_COUNT_OMNI = 0xffffffff;
        constexpr   int VMC_VGEN_TAGGED_COUNT_OMNI_1_VMC_VGEN_TAGGED_COUNT_OMNI_OFFSET = 0;
        constexpr   int VMC_VGEN_TAGGED_COUNT_OMNI_1_VMC_VGEN_TAGGED_COUNT_OMNI_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_VGEN_TAGGED_COUNT_VMC_1
        constexpr  XDB::REG_ADDR_TYPE VMC_VGEN_TAGGED_COUNT_VMC_1 = 0x482034;
        constexpr   XDB::REG_MASK_TYPE VMC_VGEN_TAGGED_COUNT_VMC_1_VMC_VGEN_TAGGED_COUNT_VMC = 0xffffffff;
        constexpr   int VMC_VGEN_TAGGED_COUNT_VMC_1_VMC_VGEN_TAGGED_COUNT_VMC_OFFSET = 0;
        constexpr   int VMC_VGEN_TAGGED_COUNT_VMC_1_VMC_VGEN_TAGGED_COUNT_VMC_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_VGEN_CONCURRENT_COUNT_1
        constexpr  XDB::REG_ADDR_TYPE VMC_VGEN_CONCURRENT_COUNT_1 = 0x482038;
        constexpr   XDB::REG_MASK_TYPE VMC_VGEN_CONCURRENT_COUNT_1_VMC_VGEN_CONCURRENT_COUNT = 0xffffffff;
        constexpr   int VMC_VGEN_CONCURRENT_COUNT_1_VMC_VGEN_CONCURRENT_COUNT_OFFSET = 0;
        constexpr   int VMC_VGEN_CONCURRENT_COUNT_1_VMC_VGEN_CONCURRENT_COUNT_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_VGEN_CONCURRENT_ERR_VAL_1
        constexpr  XDB::REG_ADDR_TYPE VMC_VGEN_CONCURRENT_ERR_VAL_1 = 0x48203c;
        constexpr   XDB::REG_MASK_TYPE VMC_VGEN_CONCURRENT_ERR_VAL_1_VMC_VGEN_CONCURRENT_ERR_VAL = 0xffffffff;
        constexpr   int VMC_VGEN_CONCURRENT_ERR_VAL_1_VMC_VGEN_CONCURRENT_ERR_VAL_OFFSET = 0;
        constexpr   int VMC_VGEN_CONCURRENT_ERR_VAL_1_VMC_VGEN_CONCURRENT_ERR_VAL_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_CGEN_CYCLE_COUNT_1
        constexpr  XDB::REG_ADDR_TYPE VMC_CGEN_CYCLE_COUNT_1 = 0x485210;
        constexpr   XDB::REG_MASK_TYPE VMC_CGEN_CYCLE_COUNT_1_VMC_CGEN_CYCLE_COUNT = 0xffffffff;
        constexpr   int VMC_CGEN_CYCLE_COUNT_1_VMC_CGEN_CYCLE_COUNT_OFFSET = 0;
        constexpr   int VMC_CGEN_CYCLE_COUNT_1_VMC_CGEN_CYCLE_COUNT_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_CGEN_TRIGGER_COUNT_1
        constexpr  XDB::REG_ADDR_TYPE VMC_CGEN_TRIGGER_COUNT_1 = 0x485218;
        constexpr   XDB::REG_MASK_TYPE VMC_CGEN_TRIGGER_COUNT_1_VMC_CGEN_TRIGGER_COUNT = 0xffffffff;
        constexpr   int VMC_CGEN_TRIGGER_COUNT_1_VMC_CGEN_TRIGGER_COUNT_OFFSET = 0;
        constexpr   int VMC_CGEN_TRIGGER_COUNT_1_VMC_CGEN_TRIGGER_COUNT_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_CGEN_CAPTURE_LENGTH_1
        constexpr  XDB::REG_ADDR_TYPE VMC_CGEN_CAPTURE_LENGTH_1 = 0x485220;
        constexpr   XDB::REG_MASK_TYPE VMC_CGEN_CAPTURE_LENGTH_1_VMC_CGEN_CAPTURE_LENGTH = 0x1ffffff;
        constexpr   int VMC_CGEN_CAPTURE_LENGTH_1_VMC_CGEN_CAPTURE_LENGTH_OFFSET = 0;
        constexpr   int VMC_CGEN_CAPTURE_LENGTH_1_VMC_CGEN_CAPTURE_LENGTH_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_CGEN_INPUT_FILTER_CSR_1
        constexpr  XDB::REG_ADDR_TYPE VMC_CGEN_INPUT_FILTER_CSR_1 = 0x485230;
        constexpr   XDB::REG_MASK_TYPE VMC_CGEN_INPUT_FILTER_CSR_1_VMC_CGEN_INPUT_FILTER_CSR = 0x7ffffff;
        constexpr   int VMC_CGEN_INPUT_FILTER_CSR_1_VMC_CGEN_INPUT_FILTER_CSR_OFFSET = 0;
        constexpr   int VMC_CGEN_INPUT_FILTER_CSR_1_VMC_CGEN_INPUT_FILTER_CSR_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_CGEN_ARM_ADDR_1
        constexpr  XDB::REG_ADDR_TYPE VMC_CGEN_ARM_ADDR_1 = 0x485234;
        constexpr   XDB::REG_MASK_TYPE VMC_CGEN_ARM_ADDR_1_VMC_CGEN_ARM_ADDR = 0x1ffffff;
        constexpr   int VMC_CGEN_ARM_ADDR_1_VMC_CGEN_ARM_ADDR_OFFSET = 0;
        constexpr   int VMC_CGEN_ARM_ADDR_1_VMC_CGEN_ARM_ADDR_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_CGEN_DBG_CAPTURE_DATA0_1
        constexpr  XDB::REG_ADDR_TYPE VMC_CGEN_DBG_CAPTURE_DATA0_1 = 0x4852a0;
        constexpr   XDB::REG_MASK_TYPE VMC_CGEN_DBG_CAPTURE_DATA0_1_VMC_CGEN_DBG_CAPTURE_DATA0 = 0xffffffff;
        constexpr   int VMC_CGEN_DBG_CAPTURE_DATA0_1_VMC_CGEN_DBG_CAPTURE_DATA0_OFFSET = 0;
        constexpr   int VMC_CGEN_DBG_CAPTURE_DATA0_1_VMC_CGEN_DBG_CAPTURE_DATA0_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_CGEN_DBG_CAPTURE_DATA1_1
        constexpr  XDB::REG_ADDR_TYPE VMC_CGEN_DBG_CAPTURE_DATA1_1 = 0x4852a4;
        constexpr   XDB::REG_MASK_TYPE VMC_CGEN_DBG_CAPTURE_DATA1_1_VMC_CGEN_DBG_CAPTURE_DATA1 = 0xffff;
        constexpr   int VMC_CGEN_DBG_CAPTURE_DATA1_1_VMC_CGEN_DBG_CAPTURE_DATA1_OFFSET = 0;
        constexpr   int VMC_CGEN_DBG_CAPTURE_DATA1_1_VMC_CGEN_DBG_CAPTURE_DATA1_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_CGEN_DBG_CAPTURE_ADDR_1
        constexpr  XDB::REG_ADDR_TYPE VMC_CGEN_DBG_CAPTURE_ADDR_1 = 0x4852a8;
        constexpr   XDB::REG_MASK_TYPE VMC_CGEN_DBG_CAPTURE_ADDR_1_VMC_CGEN_DBG_CAPTURE_ADDR = 0xffffffff;
        constexpr   int VMC_CGEN_DBG_CAPTURE_ADDR_1_VMC_CGEN_DBG_CAPTURE_ADDR_OFFSET = 0;
        constexpr   int VMC_CGEN_DBG_CAPTURE_ADDR_1_VMC_CGEN_DBG_CAPTURE_ADDR_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_CGEN_DBG_CONTEXT_DATA0_1
        constexpr  XDB::REG_ADDR_TYPE VMC_CGEN_DBG_CONTEXT_DATA0_1 = 0x4852b0;
        constexpr   XDB::REG_MASK_TYPE VMC_CGEN_DBG_CONTEXT_DATA0_1_VMC_CGEN_DBG_CONTEXT_DATA0 = 0xffffffff;
        constexpr   int VMC_CGEN_DBG_CONTEXT_DATA0_1_VMC_CGEN_DBG_CONTEXT_DATA0_OFFSET = 0;
        constexpr   int VMC_CGEN_DBG_CONTEXT_DATA0_1_VMC_CGEN_DBG_CONTEXT_DATA0_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_CGEN_DBG_CONTEXT_DATA1_1
        constexpr  XDB::REG_ADDR_TYPE VMC_CGEN_DBG_CONTEXT_DATA1_1 = 0x4852b4;
        constexpr   XDB::REG_MASK_TYPE VMC_CGEN_DBG_CONTEXT_DATA1_1_VMC_CGEN_DBG_CONTEXT_DATA1 = 0xffff;
        constexpr   int VMC_CGEN_DBG_CONTEXT_DATA1_1_VMC_CGEN_DBG_CONTEXT_DATA1_OFFSET = 0;
        constexpr   int VMC_CGEN_DBG_CONTEXT_DATA1_1_VMC_CGEN_DBG_CONTEXT_DATA1_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_CGEN_DBG_STORE_DATA0_1
        constexpr  XDB::REG_ADDR_TYPE VMC_CGEN_DBG_STORE_DATA0_1 = 0x4852c0;
        constexpr   XDB::REG_MASK_TYPE VMC_CGEN_DBG_STORE_DATA0_1_VMC_CGEN_DBG_STORE_DATA0 = 0xffffffff;
        constexpr   int VMC_CGEN_DBG_STORE_DATA0_1_VMC_CGEN_DBG_STORE_DATA0_OFFSET = 0;
        constexpr   int VMC_CGEN_DBG_STORE_DATA0_1_VMC_CGEN_DBG_STORE_DATA0_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_CGEN_DBG_STORE_DATA1_1
        constexpr  XDB::REG_ADDR_TYPE VMC_CGEN_DBG_STORE_DATA1_1 = 0x4852c4;
        constexpr   XDB::REG_MASK_TYPE VMC_CGEN_DBG_STORE_DATA1_1_VMC_CGEN_DBG_STORE_DATA1 = 0xffffffff;
        constexpr   int VMC_CGEN_DBG_STORE_DATA1_1_VMC_CGEN_DBG_STORE_DATA1_OFFSET = 0;
        constexpr   int VMC_CGEN_DBG_STORE_DATA1_1_VMC_CGEN_DBG_STORE_DATA1_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_CGEN_DBG_STORE_DATA2_1
        constexpr  XDB::REG_ADDR_TYPE VMC_CGEN_DBG_STORE_DATA2_1 = 0x4852c8;
        constexpr   XDB::REG_MASK_TYPE VMC_CGEN_DBG_STORE_DATA2_1_VMC_CGEN_DBG_STORE_DATA2 = 0xffffffff;
        constexpr   int VMC_CGEN_DBG_STORE_DATA2_1_VMC_CGEN_DBG_STORE_DATA2_OFFSET = 0;
        constexpr   int VMC_CGEN_DBG_STORE_DATA2_1_VMC_CGEN_DBG_STORE_DATA2_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_CGEN_DBG_CAPTURE_CRC32_LO_1
        constexpr  XDB::REG_ADDR_TYPE VMC_CGEN_DBG_CAPTURE_CRC32_LO_1 = 0x4852d0;
        constexpr   XDB::REG_MASK_TYPE VMC_CGEN_DBG_CAPTURE_CRC32_LO_1_VMC_CGEN_DBG_CAPTURE_CRC32_LO = 0xffffffff;
        constexpr   int VMC_CGEN_DBG_CAPTURE_CRC32_LO_1_VMC_CGEN_DBG_CAPTURE_CRC32_LO_OFFSET = 0;
        constexpr   int VMC_CGEN_DBG_CAPTURE_CRC32_LO_1_VMC_CGEN_DBG_CAPTURE_CRC32_LO_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_CGEN_DBG_CAPTURE_CRC32_HI_1
        constexpr  XDB::REG_ADDR_TYPE VMC_CGEN_DBG_CAPTURE_CRC32_HI_1 = 0x4852d4;
        constexpr   XDB::REG_MASK_TYPE VMC_CGEN_DBG_CAPTURE_CRC32_HI_1_VMC_CGEN_DBG_CAPTURE_CRC32_HI = 0xffffffff;
        constexpr   int VMC_CGEN_DBG_CAPTURE_CRC32_HI_1_VMC_CGEN_DBG_CAPTURE_CRC32_HI_OFFSET = 0;
        constexpr   int VMC_CGEN_DBG_CAPTURE_CRC32_HI_1_VMC_CGEN_DBG_CAPTURE_CRC32_HI_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_CGEN_DES_CSR_1
        constexpr  XDB::REG_ADDR_TYPE VMC_CGEN_DES_CSR_1 = 0x485240;
        constexpr   XDB::REG_MASK_TYPE VMC_CGEN_DES_CSR_1_VMC_CGEN_DES_CSR = 0xffffffff;
        constexpr   int VMC_CGEN_DES_CSR_1_VMC_CGEN_DES_CSR_OFFSET = 0;
        constexpr   int VMC_CGEN_DES_CSR_1_VMC_CGEN_DES_CSR_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_CGEN_DES_SEQNUM_1
        constexpr  XDB::REG_ADDR_TYPE VMC_CGEN_DES_SEQNUM_1 = 0x485244;
        constexpr   XDB::REG_MASK_TYPE VMC_CGEN_DES_SEQNUM_1_VMC_CGEN_DES_SEQNUM = 0xffffffff;
        constexpr   int VMC_CGEN_DES_SEQNUM_1_VMC_CGEN_DES_SEQNUM_OFFSET = 0;
        constexpr   int VMC_CGEN_DES_SEQNUM_1_VMC_CGEN_DES_SEQNUM_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_CGEN_DES_COUNT_1
        constexpr  XDB::REG_ADDR_TYPE VMC_CGEN_DES_COUNT_1 = 0x485248;
        constexpr   XDB::REG_MASK_TYPE VMC_CGEN_DES_COUNT_1_VMC_CGEN_DES_COUNT = 0xffffffff;
        constexpr   int VMC_CGEN_DES_COUNT_1_VMC_CGEN_DES_COUNT_OFFSET = 0;
        constexpr   int VMC_CGEN_DES_COUNT_1_VMC_CGEN_DES_COUNT_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_CGEN_DES0_1
        constexpr  XDB::REG_ADDR_TYPE VMC_CGEN_DES0_1 = 0x485250;
        constexpr   XDB::REG_MASK_TYPE VMC_CGEN_DES0_1_VMC_CGEN_DES0 = 0xffffffff;
        constexpr   int VMC_CGEN_DES0_1_VMC_CGEN_DES0_OFFSET = 0;
        constexpr   int VMC_CGEN_DES0_1_VMC_CGEN_DES0_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_CGEN_DES1_1
        constexpr  XDB::REG_ADDR_TYPE VMC_CGEN_DES1_1 = 0x485258;
        constexpr   XDB::REG_MASK_TYPE VMC_CGEN_DES1_1_VMC_CGEN_DES1 = 0xffffffff;
        constexpr   int VMC_CGEN_DES1_1_VMC_CGEN_DES1_OFFSET = 0;
        constexpr   int VMC_CGEN_DES1_1_VMC_CGEN_DES1_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_CGEN_DES2_1
        constexpr  XDB::REG_ADDR_TYPE VMC_CGEN_DES2_1 = 0x485260;
        constexpr   XDB::REG_MASK_TYPE VMC_CGEN_DES2_1_VMC_CGEN_DES2 = 0xffffffff;
        constexpr   int VMC_CGEN_DES2_1_VMC_CGEN_DES2_OFFSET = 0;
        constexpr   int VMC_CGEN_DES2_1_VMC_CGEN_DES2_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_CGEN_DES3_1
        constexpr  XDB::REG_ADDR_TYPE VMC_CGEN_DES3_1 = 0x485268;
        constexpr   XDB::REG_MASK_TYPE VMC_CGEN_DES3_1_VMC_CGEN_DES3 = 0xffffffff;
        constexpr   int VMC_CGEN_DES3_1_VMC_CGEN_DES3_OFFSET = 0;
        constexpr   int VMC_CGEN_DES3_1_VMC_CGEN_DES3_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_CGEN_DES0_COUNT_1
        constexpr  XDB::REG_ADDR_TYPE VMC_CGEN_DES0_COUNT_1 = 0x485254;
        constexpr   XDB::REG_MASK_TYPE VMC_CGEN_DES0_COUNT_1_VMC_CGEN_DES0_COUNT = 0xffffffff;
        constexpr   int VMC_CGEN_DES0_COUNT_1_VMC_CGEN_DES0_COUNT_OFFSET = 0;
        constexpr   int VMC_CGEN_DES0_COUNT_1_VMC_CGEN_DES0_COUNT_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_CGEN_DES1_COUNT_1
        constexpr  XDB::REG_ADDR_TYPE VMC_CGEN_DES1_COUNT_1 = 0x48525c;
        constexpr   XDB::REG_MASK_TYPE VMC_CGEN_DES1_COUNT_1_VMC_CGEN_DES1_COUNT = 0xffffffff;
        constexpr   int VMC_CGEN_DES1_COUNT_1_VMC_CGEN_DES1_COUNT_OFFSET = 0;
        constexpr   int VMC_CGEN_DES1_COUNT_1_VMC_CGEN_DES1_COUNT_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_CGEN_DES2_COUNT_1
        constexpr  XDB::REG_ADDR_TYPE VMC_CGEN_DES2_COUNT_1 = 0x485264;
        constexpr   XDB::REG_MASK_TYPE VMC_CGEN_DES2_COUNT_1_VMC_CGEN_DES2_COUNT = 0xffffffff;
        constexpr   int VMC_CGEN_DES2_COUNT_1_VMC_CGEN_DES2_COUNT_OFFSET = 0;
        constexpr   int VMC_CGEN_DES2_COUNT_1_VMC_CGEN_DES2_COUNT_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_CGEN_DES3_COUNT_1
        constexpr  XDB::REG_ADDR_TYPE VMC_CGEN_DES3_COUNT_1 = 0x48526c;
        constexpr   XDB::REG_MASK_TYPE VMC_CGEN_DES3_COUNT_1_VMC_CGEN_DES3_COUNT = 0xffffffff;
        constexpr   int VMC_CGEN_DES3_COUNT_1_VMC_CGEN_DES3_COUNT_OFFSET = 0;
        constexpr   int VMC_CGEN_DES3_COUNT_1_VMC_CGEN_DES3_COUNT_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_DCM_DES_FILTER_1
        constexpr  XDB::REG_ADDR_TYPE VMC_DCM_DES_FILTER_1 = 0x485310;
        constexpr   XDB::REG_MASK_TYPE VMC_DCM_DES_FILTER_1_VMC_DCM_DES_FILTER = 0xffffffff;
        constexpr   int VMC_DCM_DES_FILTER_1_VMC_DCM_DES_FILTER_OFFSET = 0;
        constexpr   int VMC_DCM_DES_FILTER_1_VMC_DCM_DES_FILTER_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_DCM_DES_SEQNUM_1
        constexpr  XDB::REG_ADDR_TYPE VMC_DCM_DES_SEQNUM_1 = 0x485314;
        constexpr   XDB::REG_MASK_TYPE VMC_DCM_DES_SEQNUM_1_VMC_DCM_DES_SEQNUM = 0xffffffff;
        constexpr   int VMC_DCM_DES_SEQNUM_1_VMC_DCM_DES_SEQNUM_OFFSET = 0;
        constexpr   int VMC_DCM_DES_SEQNUM_1_VMC_DCM_DES_SEQNUM_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_RTE_IO_CTRL_1
        constexpr  XDB::REG_ADDR_TYPE VMC_RTE_IO_CTRL_1 = 0x485430;
        constexpr   XDB::REG_MASK_TYPE VMC_RTE_IO_CTRL_1_VMC_RTE_IO_CTRL = 0xffffffff;
        constexpr   int VMC_RTE_IO_CTRL_1_VMC_RTE_IO_CTRL_OFFSET = 0;
        constexpr   int VMC_RTE_IO_CTRL_1_VMC_RTE_IO_CTRL_RESET = 0x0;
        // Definitions for VMC_VMC::VMC_RTE_IN_CSR0_1
        constexpr  XDB::REG_ADDR_TYPE VMC_RTE_IN_CSR0_1 = 0x485434;
        constexpr   XDB::REG_MASK_TYPE VMC_RTE_IN_CSR0_1_VMC_RTE_IN_CSR0 = 0xffffffff;
        constexpr   int VMC_RTE_IN_CSR0_1_VMC_RTE_IN_CSR0_OFFSET = 0;
        constexpr   int VMC_RTE_IN_CSR0_1_VMC_RTE_IN_CSR0_RESET = 0x0;
        // End Module VMC
#ifdef INSTALL_REGTABLE
        void installRegTable(XDB::RegisterTable *tbl) {
            XDB::RegisterTable &myRegs = tbl->addLevel("DPIN96_VMC");
            // Module VMC_0
            myRegs.add(new XDB::RegisterInfo("VMC_CAPTURE_COUNT_0", VMC_CAPTURE_COUNT_0, 0, 0x1ffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_CAPTURE_COUNT_DC_0", VMC_CAPTURE_COUNT_DC_0, 0, 0x1ffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_CAPTURE_COUNT_FC_0", VMC_CAPTURE_COUNT_FC_0, 0, 0x1ffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_CGEN_ARM_ADDR_0", VMC_CGEN_ARM_ADDR_0, 0, 0x1ffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_CGEN_CAPTURE_LENGTH_0", VMC_CGEN_CAPTURE_LENGTH_0, 0, 0x1ffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_CGEN_CSR_0", VMC_CGEN_CSR_0, 0, 0xfffff));
            myRegs.add(new XDB::RegisterInfo("VMC_CGEN_CYCLE_COUNT_0", VMC_CGEN_CYCLE_COUNT_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_CGEN_DBG_CAPTURE_ADDR_0", VMC_CGEN_DBG_CAPTURE_ADDR_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_CGEN_DBG_CAPTURE_CRC32_HI_0", VMC_CGEN_DBG_CAPTURE_CRC32_HI_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_CGEN_DBG_CAPTURE_CRC32_LO_0", VMC_CGEN_DBG_CAPTURE_CRC32_LO_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_CGEN_DBG_CAPTURE_DATA0_0", VMC_CGEN_DBG_CAPTURE_DATA0_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_CGEN_DBG_CAPTURE_DATA1_0", VMC_CGEN_DBG_CAPTURE_DATA1_0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("VMC_CGEN_DBG_CONTEXT_DATA0_0", VMC_CGEN_DBG_CONTEXT_DATA0_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_CGEN_DBG_CONTEXT_DATA1_0", VMC_CGEN_DBG_CONTEXT_DATA1_0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("VMC_CGEN_DBG_STORE_DATA0_0", VMC_CGEN_DBG_STORE_DATA0_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_CGEN_DBG_STORE_DATA1_0", VMC_CGEN_DBG_STORE_DATA1_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_CGEN_DBG_STORE_DATA2_0", VMC_CGEN_DBG_STORE_DATA2_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_CGEN_DES0_0", VMC_CGEN_DES0_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_CGEN_DES0_COUNT_0", VMC_CGEN_DES0_COUNT_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_CGEN_DES1_0", VMC_CGEN_DES1_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_CGEN_DES1_COUNT_0", VMC_CGEN_DES1_COUNT_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_CGEN_DES2_0", VMC_CGEN_DES2_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_CGEN_DES2_COUNT_0", VMC_CGEN_DES2_COUNT_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_CGEN_DES3_0", VMC_CGEN_DES3_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_CGEN_DES3_COUNT_0", VMC_CGEN_DES3_COUNT_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_CGEN_DES_COUNT_0", VMC_CGEN_DES_COUNT_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_CGEN_DES_CSR_0", VMC_CGEN_DES_CSR_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_CGEN_DES_SEQNUM_0", VMC_CGEN_DES_SEQNUM_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_CGEN_INPUT_FILTER_CSR_0", VMC_CGEN_INPUT_FILTER_CSR_0, 0, 0x7ffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_CGEN_TRIGGER_COUNT_0", VMC_CGEN_TRIGGER_COUNT_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_CLC_AUTO_INC_0", VMC_CLC_AUTO_INC_0, 0, 0x7f));
            myRegs.add(new XDB::RegisterInfo("VMC_CLC_CSR_0", VMC_CLC_CSR_0, 0, 0x1fffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_CLC_DIRECT_ACCESS_0", VMC_CLC_DIRECT_ACCESS_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_CLC_DIRECT_ACCESS_0_0", VMC_CLC_DIRECT_ACCESS_0_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_CLC_DIRECT_ACCESS_1_0", VMC_CLC_DIRECT_ACCESS_1_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_CLC_DIRECT_ACCESS_2_0", VMC_CLC_DIRECT_ACCESS_2_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_CLC_PTR_0", VMC_CLC_PTR_0, 0, 0x1ffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_CSC_CSR_0", VMC_CSC_CSR_0, 0, 0x3ffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_CSC_PTR_0", VMC_CSC_PTR_0, 0, 0x1ffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_DCM_CSR_0", VMC_DCM_CSR_0, 0, 0x7fffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_DCM_DES_FILTER_0", VMC_DCM_DES_FILTER_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_DCM_DES_SEQNUM_0", VMC_DCM_DES_SEQNUM_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_DCM_HIT_COUNT_0", VMC_DCM_HIT_COUNT_0, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("VMC_DCM_RANGE_START_0", VMC_DCM_RANGE_START_0, 0, 0x1ffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_DCM_RANGE_STOP_0", VMC_DCM_RANGE_STOP_0, 0, 0x1ffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_FW_REV_0", VMC_FW_REV_0, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("VMC_PVC_RUN_BASE_0", VMC_PVC_RUN_BASE_0, 0, 0x1ffffc0));
            myRegs.add(new XDB::RegisterInfo("VMC_PVC_RUN_PTR_0", VMC_PVC_RUN_PTR_0, 0, 0x1ffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_PVL_STREAM_0", VMC_PVL_STREAM_0, 0, 0xffffffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(VMC_PVL_STREAM_0_VMC_PVL_STREAM), static_cast<unsigned int>(VMC_PVL_STREAM_0_VMC_PVL_STREAM), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("VMC_RST_0", VMC_RST_0, 0, 0x7),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(VMC_RST_0_VMC_RST), static_cast<unsigned int>(VMC_RST_0_VMC_RST), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("VMC_RTE_IN_CSR0_0", VMC_RTE_IN_CSR0_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_RTE_IO_CTRL_0", VMC_RTE_IO_CTRL_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_SCAN_CFG_BUS_0", VMC_SCAN_CFG_BUS_0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("VMC_SCAN_CSR_0", VMC_SCAN_CSR_0, 0, 0x3ffff));
            myRegs.add(new XDB::RegisterInfo("VMC_SCAN_ID_0", VMC_SCAN_ID_0, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("VMC_SCAN_RUN_OFFSET_0", VMC_SCAN_RUN_OFFSET_0, 0, 0x7f));
            myRegs.add(new XDB::RegisterInfo("VMC_SCAN_RUN_PTR_0", VMC_SCAN_RUN_PTR_0, 0, 0x1ffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_SEQ_CURR_IPTR_0", VMC_SEQ_CURR_IPTR_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_SEQ_GOTO_PTR_4_0", VMC_SEQ_GOTO_PTR_4_0, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("VMC_SEQ_GOTO_PTR_5_0", VMC_SEQ_GOTO_PTR_5_0, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("VMC_SEQ_GOTO_PTR_6_0", VMC_SEQ_GOTO_PTR_6_0, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("VMC_SEQ_GOTO_PTR_7_0", VMC_SEQ_GOTO_PTR_7_0, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("VMC_SEQ_IPTR_CHKSUM_0", VMC_SEQ_IPTR_CHKSUM_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_SIGNAL_ID_0", VMC_SIGNAL_ID_0, 0, 0x1fff));
            myRegs.add(new XDB::RegisterInfo("VMC_SITE_ID_0", VMC_SITE_ID_0, 0, 0x1ff));
            myRegs.add(new XDB::RegisterInfo("VMC_STAT_FLG_0", VMC_STAT_FLG_0, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("VMC_STAT_FLG_CLR_0", VMC_STAT_FLG_CLR_0, 0, 0xff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(VMC_STAT_FLG_CLR_0_VMC_STAT_FLG_CLR), static_cast<unsigned int>(VMC_STAT_FLG_CLR_0_VMC_STAT_FLG_CLR), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("VMC_STAT_FLG_SET_0", VMC_STAT_FLG_SET_0, 0, 0xff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(VMC_STAT_FLG_SET_0_VMC_STAT_FLG_SET), static_cast<unsigned int>(VMC_STAT_FLG_SET_0_VMC_STAT_FLG_SET), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("VMC_SVL_STREAM_0", VMC_SVL_STREAM_0, 0, 0xffffffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(VMC_SVL_STREAM_0_VMC_SVL_STREAM), static_cast<unsigned int>(VMC_SVL_STREAM_0_VMC_SVL_STREAM), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("VMC_TEST_POINT_REG_0", VMC_TEST_POINT_REG_0, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("VMC_TEST_REG_0", VMC_TEST_REG_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_TRIG_FLG_EN_0", VMC_TRIG_FLG_EN_0, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("VMC_TRIG_FLG_GEN_0", VMC_TRIG_FLG_GEN_0, 0, 0xff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(VMC_TRIG_FLG_GEN_0_VMC_TRIG_FLG_GEN), static_cast<unsigned int>(VMC_TRIG_FLG_GEN_0_VMC_TRIG_FLG_GEN), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("VMC_VGEN_CACHE_STATUS_0", VMC_VGEN_CACHE_STATUS_0, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("VMC_VGEN_CONCURRENT_COUNT_0", VMC_VGEN_CONCURRENT_COUNT_0, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("VMC_VGEN_CONCURRENT_ERR_VAL_0", VMC_VGEN_CONCURRENT_ERR_VAL_0, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("VMC_VGEN_CSR2_0", VMC_VGEN_CSR2_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_VGEN_CSR_0", VMC_VGEN_CSR_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_VGEN_DBG_EMU_ADDR_0", VMC_VGEN_DBG_EMU_ADDR_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_VGEN_LOCAL_CTRLR_0", VMC_VGEN_LOCAL_CTRLR_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_VGEN_STAT_0", VMC_VGEN_STAT_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_VGEN_TAGGED_COUNT_OMNI_0", VMC_VGEN_TAGGED_COUNT_OMNI_0, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("VMC_VGEN_TAGGED_COUNT_VMC_0", VMC_VGEN_TAGGED_COUNT_VMC_0, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("VMC_VLC_AUTO_INC_0", VMC_VLC_AUTO_INC_0, 0, 0x7fff));
            myRegs.add(new XDB::RegisterInfo("VMC_VLC_CSR_0", VMC_VLC_CSR_0, 0, 0x1fffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_VLC_DA_MASK_0", VMC_VLC_DA_MASK_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_VLC_DIRECT_ACCESS_0", VMC_VLC_DIRECT_ACCESS_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_VLC_DIRECT_ACCESS_0_0", VMC_VLC_DIRECT_ACCESS_0_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_VLC_DIRECT_ACCESS_1_0", VMC_VLC_DIRECT_ACCESS_1_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_VLC_DIRECT_ACCESS_2_0", VMC_VLC_DIRECT_ACCESS_2_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_VLC_DIRECT_ACCESS_3_0", VMC_VLC_DIRECT_ACCESS_3_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_VLC_DIRECT_ACCESS_4_0", VMC_VLC_DIRECT_ACCESS_4_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_VLC_DIRECT_ACCESS_5_0", VMC_VLC_DIRECT_ACCESS_5_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_VLC_DIRECT_ACCESS_6_0", VMC_VLC_DIRECT_ACCESS_6_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_VLC_STOP_VECTOR_0_0", VMC_VLC_STOP_VECTOR_0_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_VLC_STOP_VECTOR_1_0", VMC_VLC_STOP_VECTOR_1_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_VLC_STOP_VECTOR_2_0", VMC_VLC_STOP_VECTOR_2_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_VLC_STOP_VECTOR_3_0", VMC_VLC_STOP_VECTOR_3_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_VLC_STOP_VECTOR_4_0", VMC_VLC_STOP_VECTOR_4_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_VLC_STOP_VECTOR_5_0", VMC_VLC_STOP_VECTOR_5_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_VLC_STOP_VECTOR_6_0", VMC_VLC_STOP_VECTOR_6_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_VLD_BAD_CRC16_1ST_ERR_0", VMC_VLD_BAD_CRC16_1ST_ERR_0, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("VMC_VLD_BAD_CRC16_COUNT_0", VMC_VLD_BAD_CRC16_COUNT_0, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("VMC_VLD_BAD_HDR_1ST_ERR_0", VMC_VLD_BAD_HDR_1ST_ERR_0, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("VMC_VLD_BAD_HDR_COUNT_0", VMC_VLD_BAD_HDR_COUNT_0, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("VMC_VLD_COUNT_ACTUAL_0", VMC_VLD_COUNT_ACTUAL_0, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("VMC_VLD_COUNT_EXPECT_0", VMC_VLD_COUNT_EXPECT_0, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("VMC_VLD_CSR_0", VMC_VLD_CSR_0, 0, 0x1fffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_VLD_FINAL_CRC16_0", VMC_VLD_FINAL_CRC16_0, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("VMC_VLD_FINAL_CRC32_0", VMC_VLD_FINAL_CRC32_0, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("VMC_VLD_PTR_0", VMC_VLD_PTR_0, 0, 0x1ffffff));
            // Module VMC_1
            myRegs.add(new XDB::RegisterInfo("VMC_CAPTURE_COUNT_1", VMC_CAPTURE_COUNT_1, 0, 0x1ffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_CAPTURE_COUNT_DC_1", VMC_CAPTURE_COUNT_DC_1, 0, 0x1ffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_CAPTURE_COUNT_FC_1", VMC_CAPTURE_COUNT_FC_1, 0, 0x1ffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_CGEN_ARM_ADDR_1", VMC_CGEN_ARM_ADDR_1, 0, 0x1ffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_CGEN_CAPTURE_LENGTH_1", VMC_CGEN_CAPTURE_LENGTH_1, 0, 0x1ffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_CGEN_CSR_1", VMC_CGEN_CSR_1, 0, 0xfffff));
            myRegs.add(new XDB::RegisterInfo("VMC_CGEN_CYCLE_COUNT_1", VMC_CGEN_CYCLE_COUNT_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_CGEN_DBG_CAPTURE_ADDR_1", VMC_CGEN_DBG_CAPTURE_ADDR_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_CGEN_DBG_CAPTURE_CRC32_HI_1", VMC_CGEN_DBG_CAPTURE_CRC32_HI_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_CGEN_DBG_CAPTURE_CRC32_LO_1", VMC_CGEN_DBG_CAPTURE_CRC32_LO_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_CGEN_DBG_CAPTURE_DATA0_1", VMC_CGEN_DBG_CAPTURE_DATA0_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_CGEN_DBG_CAPTURE_DATA1_1", VMC_CGEN_DBG_CAPTURE_DATA1_1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("VMC_CGEN_DBG_CONTEXT_DATA0_1", VMC_CGEN_DBG_CONTEXT_DATA0_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_CGEN_DBG_CONTEXT_DATA1_1", VMC_CGEN_DBG_CONTEXT_DATA1_1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("VMC_CGEN_DBG_STORE_DATA0_1", VMC_CGEN_DBG_STORE_DATA0_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_CGEN_DBG_STORE_DATA1_1", VMC_CGEN_DBG_STORE_DATA1_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_CGEN_DBG_STORE_DATA2_1", VMC_CGEN_DBG_STORE_DATA2_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_CGEN_DES0_1", VMC_CGEN_DES0_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_CGEN_DES0_COUNT_1", VMC_CGEN_DES0_COUNT_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_CGEN_DES1_1", VMC_CGEN_DES1_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_CGEN_DES1_COUNT_1", VMC_CGEN_DES1_COUNT_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_CGEN_DES2_1", VMC_CGEN_DES2_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_CGEN_DES2_COUNT_1", VMC_CGEN_DES2_COUNT_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_CGEN_DES3_1", VMC_CGEN_DES3_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_CGEN_DES3_COUNT_1", VMC_CGEN_DES3_COUNT_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_CGEN_DES_COUNT_1", VMC_CGEN_DES_COUNT_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_CGEN_DES_CSR_1", VMC_CGEN_DES_CSR_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_CGEN_DES_SEQNUM_1", VMC_CGEN_DES_SEQNUM_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_CGEN_INPUT_FILTER_CSR_1", VMC_CGEN_INPUT_FILTER_CSR_1, 0, 0x7ffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_CGEN_TRIGGER_COUNT_1", VMC_CGEN_TRIGGER_COUNT_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_CLC_AUTO_INC_1", VMC_CLC_AUTO_INC_1, 0, 0x7f));
            myRegs.add(new XDB::RegisterInfo("VMC_CLC_CSR_1", VMC_CLC_CSR_1, 0, 0x1fffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_CLC_DIRECT_ACCESS_0_1", VMC_CLC_DIRECT_ACCESS_0_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_CLC_DIRECT_ACCESS_1", VMC_CLC_DIRECT_ACCESS_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_CLC_DIRECT_ACCESS_1_1", VMC_CLC_DIRECT_ACCESS_1_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_CLC_DIRECT_ACCESS_2_1", VMC_CLC_DIRECT_ACCESS_2_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_CLC_PTR_1", VMC_CLC_PTR_1, 0, 0x1ffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_CSC_CSR_1", VMC_CSC_CSR_1, 0, 0x3ffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_CSC_PTR_1", VMC_CSC_PTR_1, 0, 0x1ffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_DCM_CSR_1", VMC_DCM_CSR_1, 0, 0x7fffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_DCM_DES_FILTER_1", VMC_DCM_DES_FILTER_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_DCM_DES_SEQNUM_1", VMC_DCM_DES_SEQNUM_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_DCM_HIT_COUNT_1", VMC_DCM_HIT_COUNT_1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("VMC_DCM_RANGE_START_1", VMC_DCM_RANGE_START_1, 0, 0x1ffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_DCM_RANGE_STOP_1", VMC_DCM_RANGE_STOP_1, 0, 0x1ffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_FW_REV_1", VMC_FW_REV_1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("VMC_PVC_RUN_BASE_1", VMC_PVC_RUN_BASE_1, 0, 0x1ffffc0));
            myRegs.add(new XDB::RegisterInfo("VMC_PVC_RUN_PTR_1", VMC_PVC_RUN_PTR_1, 0, 0x1ffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_PVL_STREAM_1", VMC_PVL_STREAM_1, 0, 0xffffffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(VMC_PVL_STREAM_1_VMC_PVL_STREAM), static_cast<unsigned int>(VMC_PVL_STREAM_1_VMC_PVL_STREAM), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("VMC_RST_1", VMC_RST_1, 0, 0x7),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(VMC_RST_1_VMC_RST), static_cast<unsigned int>(VMC_RST_1_VMC_RST), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("VMC_RTE_IN_CSR0_1", VMC_RTE_IN_CSR0_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_RTE_IO_CTRL_1", VMC_RTE_IO_CTRL_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_SCAN_CFG_BUS_1", VMC_SCAN_CFG_BUS_1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("VMC_SCAN_CSR_1", VMC_SCAN_CSR_1, 0, 0x3ffff));
            myRegs.add(new XDB::RegisterInfo("VMC_SCAN_ID_1", VMC_SCAN_ID_1, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("VMC_SCAN_RUN_OFFSET_1", VMC_SCAN_RUN_OFFSET_1, 0, 0x7f));
            myRegs.add(new XDB::RegisterInfo("VMC_SCAN_RUN_PTR_1", VMC_SCAN_RUN_PTR_1, 0, 0x1ffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_SEQ_CURR_IPTR_1", VMC_SEQ_CURR_IPTR_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_SEQ_GOTO_PTR_4_1", VMC_SEQ_GOTO_PTR_4_1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("VMC_SEQ_GOTO_PTR_5_1", VMC_SEQ_GOTO_PTR_5_1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("VMC_SEQ_GOTO_PTR_6_1", VMC_SEQ_GOTO_PTR_6_1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("VMC_SEQ_GOTO_PTR_7_1", VMC_SEQ_GOTO_PTR_7_1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("VMC_SEQ_IPTR_CHKSUM_1", VMC_SEQ_IPTR_CHKSUM_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_SIGNAL_ID_1", VMC_SIGNAL_ID_1, 0, 0x1fff));
            myRegs.add(new XDB::RegisterInfo("VMC_SITE_ID_1", VMC_SITE_ID_1, 0, 0x1ff));
            myRegs.add(new XDB::RegisterInfo("VMC_STAT_FLG_1", VMC_STAT_FLG_1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("VMC_STAT_FLG_CLR_1", VMC_STAT_FLG_CLR_1, 0, 0xff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(VMC_STAT_FLG_CLR_1_VMC_STAT_FLG_CLR), static_cast<unsigned int>(VMC_STAT_FLG_CLR_1_VMC_STAT_FLG_CLR), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("VMC_STAT_FLG_SET_1", VMC_STAT_FLG_SET_1, 0, 0xff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(VMC_STAT_FLG_SET_1_VMC_STAT_FLG_SET), static_cast<unsigned int>(VMC_STAT_FLG_SET_1_VMC_STAT_FLG_SET), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("VMC_SVL_STREAM_1", VMC_SVL_STREAM_1, 0, 0xffffffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(VMC_SVL_STREAM_1_VMC_SVL_STREAM), static_cast<unsigned int>(VMC_SVL_STREAM_1_VMC_SVL_STREAM), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("VMC_TEST_POINT_REG_1", VMC_TEST_POINT_REG_1, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("VMC_TEST_REG_1", VMC_TEST_REG_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_TRIG_FLG_EN_1", VMC_TRIG_FLG_EN_1, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("VMC_TRIG_FLG_GEN_1", VMC_TRIG_FLG_GEN_1, 0, 0xff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(VMC_TRIG_FLG_GEN_1_VMC_TRIG_FLG_GEN), static_cast<unsigned int>(VMC_TRIG_FLG_GEN_1_VMC_TRIG_FLG_GEN), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("VMC_VGEN_CACHE_STATUS_1", VMC_VGEN_CACHE_STATUS_1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("VMC_VGEN_CONCURRENT_COUNT_1", VMC_VGEN_CONCURRENT_COUNT_1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("VMC_VGEN_CONCURRENT_ERR_VAL_1", VMC_VGEN_CONCURRENT_ERR_VAL_1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("VMC_VGEN_CSR2_1", VMC_VGEN_CSR2_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_VGEN_CSR_1", VMC_VGEN_CSR_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_VGEN_DBG_EMU_ADDR_1", VMC_VGEN_DBG_EMU_ADDR_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_VGEN_LOCAL_CTRLR_1", VMC_VGEN_LOCAL_CTRLR_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_VGEN_STAT_1", VMC_VGEN_STAT_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_VGEN_TAGGED_COUNT_OMNI_1", VMC_VGEN_TAGGED_COUNT_OMNI_1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("VMC_VGEN_TAGGED_COUNT_VMC_1", VMC_VGEN_TAGGED_COUNT_VMC_1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("VMC_VLC_AUTO_INC_1", VMC_VLC_AUTO_INC_1, 0, 0x7fff));
            myRegs.add(new XDB::RegisterInfo("VMC_VLC_CSR_1", VMC_VLC_CSR_1, 0, 0x1fffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_VLC_DA_MASK_1", VMC_VLC_DA_MASK_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_VLC_DIRECT_ACCESS_0_1", VMC_VLC_DIRECT_ACCESS_0_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_VLC_DIRECT_ACCESS_1", VMC_VLC_DIRECT_ACCESS_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_VLC_DIRECT_ACCESS_1_1", VMC_VLC_DIRECT_ACCESS_1_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_VLC_DIRECT_ACCESS_2_1", VMC_VLC_DIRECT_ACCESS_2_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_VLC_DIRECT_ACCESS_3_1", VMC_VLC_DIRECT_ACCESS_3_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_VLC_DIRECT_ACCESS_4_1", VMC_VLC_DIRECT_ACCESS_4_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_VLC_DIRECT_ACCESS_5_1", VMC_VLC_DIRECT_ACCESS_5_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_VLC_DIRECT_ACCESS_6_1", VMC_VLC_DIRECT_ACCESS_6_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_VLC_STOP_VECTOR_0_1", VMC_VLC_STOP_VECTOR_0_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_VLC_STOP_VECTOR_1_1", VMC_VLC_STOP_VECTOR_1_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_VLC_STOP_VECTOR_2_1", VMC_VLC_STOP_VECTOR_2_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_VLC_STOP_VECTOR_3_1", VMC_VLC_STOP_VECTOR_3_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_VLC_STOP_VECTOR_4_1", VMC_VLC_STOP_VECTOR_4_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_VLC_STOP_VECTOR_5_1", VMC_VLC_STOP_VECTOR_5_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_VLC_STOP_VECTOR_6_1", VMC_VLC_STOP_VECTOR_6_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_VLD_BAD_CRC16_1ST_ERR_1", VMC_VLD_BAD_CRC16_1ST_ERR_1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("VMC_VLD_BAD_CRC16_COUNT_1", VMC_VLD_BAD_CRC16_COUNT_1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("VMC_VLD_BAD_HDR_1ST_ERR_1", VMC_VLD_BAD_HDR_1ST_ERR_1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("VMC_VLD_BAD_HDR_COUNT_1", VMC_VLD_BAD_HDR_COUNT_1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("VMC_VLD_COUNT_ACTUAL_1", VMC_VLD_COUNT_ACTUAL_1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("VMC_VLD_COUNT_EXPECT_1", VMC_VLD_COUNT_EXPECT_1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("VMC_VLD_CSR_1", VMC_VLD_CSR_1, 0, 0x1fffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_VLD_FINAL_CRC16_1", VMC_VLD_FINAL_CRC16_1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("VMC_VLD_FINAL_CRC32_1", VMC_VLD_FINAL_CRC32_1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("VMC_VLD_PTR_1", VMC_VLD_PTR_1, 0, 0x1ffffff));
        }
#endif // INSTALL_REGTABLE
      } // End DPIN96_VMC
      namespace DPIN96_VMC_32MEG { 
     // Begin Module VMC_32meg
        // Definitions for VMC_32meg_VMC_32meg::VMC_VMM_DA0_0
        constexpr  XDB::REG_ADDR_TYPE VMC_VMM_DA0_0 = 0x84f00;
        constexpr   XDB::REG_MASK_TYPE VMC_VMM_DA0_0_VMC_VMM_DA0 = 0xffffffff;
        constexpr   int VMC_VMM_DA0_0_VMC_VMM_DA0_OFFSET = 0;
        constexpr   int VMC_VMM_DA0_0_VMC_VMM_DA0_RESET = 0x0;
        // Definitions for VMC_32meg_VMC_32meg::VMC_VMM_DA1_0
        constexpr  XDB::REG_ADDR_TYPE VMC_VMM_DA1_0 = 0x84f04;
        constexpr   XDB::REG_MASK_TYPE VMC_VMM_DA1_0_VMC_VMM_DA1 = 0xffffffff;
        constexpr   int VMC_VMM_DA1_0_VMC_VMM_DA1_OFFSET = 0;
        constexpr   int VMC_VMM_DA1_0_VMC_VMM_DA1_RESET = 0x0;
        // Definitions for VMC_32meg_VMC_32meg::VMC_VMM_DA2_0
        constexpr  XDB::REG_ADDR_TYPE VMC_VMM_DA2_0 = 0x84f08;
        constexpr   XDB::REG_MASK_TYPE VMC_VMM_DA2_0_VMC_VMM_DA2 = 0xffffffff;
        constexpr   int VMC_VMM_DA2_0_VMC_VMM_DA2_OFFSET = 0;
        constexpr   int VMC_VMM_DA2_0_VMC_VMM_DA2_RESET = 0x0;
        // Definitions for VMC_32meg_VMC_32meg::VMC_VMM_DA3_0
        constexpr  XDB::REG_ADDR_TYPE VMC_VMM_DA3_0 = 0x84f0c;
        constexpr   XDB::REG_MASK_TYPE VMC_VMM_DA3_0_VMC_VMM_DA3 = 0xffffffff;
        constexpr   int VMC_VMM_DA3_0_VMC_VMM_DA3_OFFSET = 0;
        constexpr   int VMC_VMM_DA3_0_VMC_VMM_DA3_RESET = 0x0;
        // Definitions for VMC_32meg_VMC_32meg::VMC_VMM_DA4_0
        constexpr  XDB::REG_ADDR_TYPE VMC_VMM_DA4_0 = 0x84f10;
        constexpr   XDB::REG_MASK_TYPE VMC_VMM_DA4_0_VMC_VMM_DA4 = 0xffffffff;
        constexpr   int VMC_VMM_DA4_0_VMC_VMM_DA4_OFFSET = 0;
        constexpr   int VMC_VMM_DA4_0_VMC_VMM_DA4_RESET = 0x0;
        // Definitions for VMC_32meg_VMC_32meg::VMC_VMM_DA5_0
        constexpr  XDB::REG_ADDR_TYPE VMC_VMM_DA5_0 = 0x84f14;
        constexpr   XDB::REG_MASK_TYPE VMC_VMM_DA5_0_VMC_VMM_DA5 = 0xffffffff;
        constexpr   int VMC_VMM_DA5_0_VMC_VMM_DA5_OFFSET = 0;
        constexpr   int VMC_VMM_DA5_0_VMC_VMM_DA5_RESET = 0x0;
        // Definitions for VMC_32meg_VMC_32meg::VMC_VMM_DA6_0
        constexpr  XDB::REG_ADDR_TYPE VMC_VMM_DA6_0 = 0x84f18;
        constexpr   XDB::REG_MASK_TYPE VMC_VMM_DA6_0_VMC_VMM_DA6 = 0xffffffff;
        constexpr   int VMC_VMM_DA6_0_VMC_VMM_DA6_OFFSET = 0;
        constexpr   int VMC_VMM_DA6_0_VMC_VMM_DA6_RESET = 0x0;
        // Definitions for VMC_32meg_VMC_32meg::VMC_VMM_MSK0_0
        constexpr  XDB::REG_ADDR_TYPE VMC_VMM_MSK0_0 = 0x84f1c;
        constexpr   XDB::REG_MASK_TYPE VMC_VMM_MSK0_0_VMC_VMM_MSK0 = 0xffffffff;
        constexpr   int VMC_VMM_MSK0_0_VMC_VMM_MSK0_OFFSET = 0;
        constexpr   int VMC_VMM_MSK0_0_VMC_VMM_MSK0_RESET = 0x0;
        // Definitions for VMC_32meg_VMC_32meg::VMC_VMM_MSK1_0
        constexpr  XDB::REG_ADDR_TYPE VMC_VMM_MSK1_0 = 0x84f20;
        constexpr   XDB::REG_MASK_TYPE VMC_VMM_MSK1_0_VMC_VMM_MSK1 = 0xffffffff;
        constexpr   int VMC_VMM_MSK1_0_VMC_VMM_MSK1_OFFSET = 0;
        constexpr   int VMC_VMM_MSK1_0_VMC_VMM_MSK1_RESET = 0x0;
        // Definitions for VMC_32meg_VMC_32meg::VMC_VMM_MSK2_0
        constexpr  XDB::REG_ADDR_TYPE VMC_VMM_MSK2_0 = 0x84f24;
        constexpr   XDB::REG_MASK_TYPE VMC_VMM_MSK2_0_VMC_VMM_MSK2 = 0xffffffff;
        constexpr   int VMC_VMM_MSK2_0_VMC_VMM_MSK2_OFFSET = 0;
        constexpr   int VMC_VMM_MSK2_0_VMC_VMM_MSK2_RESET = 0x0;
        // Definitions for VMC_32meg_VMC_32meg::VMC_VMM_MSK3_0
        constexpr  XDB::REG_ADDR_TYPE VMC_VMM_MSK3_0 = 0x84f28;
        constexpr   XDB::REG_MASK_TYPE VMC_VMM_MSK3_0_VMC_VMM_MSK3 = 0xffffffff;
        constexpr   int VMC_VMM_MSK3_0_VMC_VMM_MSK3_OFFSET = 0;
        constexpr   int VMC_VMM_MSK3_0_VMC_VMM_MSK3_RESET = 0x0;
        // Definitions for VMC_32meg_VMC_32meg::VMC_VMM_MSK4_0
        constexpr  XDB::REG_ADDR_TYPE VMC_VMM_MSK4_0 = 0x84f2c;
        constexpr   XDB::REG_MASK_TYPE VMC_VMM_MSK4_0_VMC_VMM_MSK4 = 0xffffffff;
        constexpr   int VMC_VMM_MSK4_0_VMC_VMM_MSK4_OFFSET = 0;
        constexpr   int VMC_VMM_MSK4_0_VMC_VMM_MSK4_RESET = 0x0;
        // Definitions for VMC_32meg_VMC_32meg::VMC_VMM_MSK5_0
        constexpr  XDB::REG_ADDR_TYPE VMC_VMM_MSK5_0 = 0x84f30;
        constexpr   XDB::REG_MASK_TYPE VMC_VMM_MSK5_0_VMC_VMM_MSK5 = 0xffffffff;
        constexpr   int VMC_VMM_MSK5_0_VMC_VMM_MSK5_OFFSET = 0;
        constexpr   int VMC_VMM_MSK5_0_VMC_VMM_MSK5_RESET = 0x0;
        // Definitions for VMC_32meg_VMC_32meg::VMC_VMM_MSK6_0
        constexpr  XDB::REG_ADDR_TYPE VMC_VMM_MSK6_0 = 0x84f34;
        constexpr   XDB::REG_MASK_TYPE VMC_VMM_MSK6_0_VMC_VMM_MSK6 = 0xffffffff;
        constexpr   int VMC_VMM_MSK6_0_VMC_VMM_MSK6_OFFSET = 0;
        constexpr   int VMC_VMM_MSK6_0_VMC_VMM_MSK6_RESET = 0x0;
        // Definitions for VMC_32meg_VMC_32meg::VMC_VMM_EXP0_0
        constexpr  XDB::REG_ADDR_TYPE VMC_VMM_EXP0_0 = 0x84f38;
        constexpr   XDB::REG_MASK_TYPE VMC_VMM_EXP0_0_VMC_VMM_EXP0 = 0xffffffff;
        constexpr   int VMC_VMM_EXP0_0_VMC_VMM_EXP0_OFFSET = 0;
        constexpr   int VMC_VMM_EXP0_0_VMC_VMM_EXP0_RESET = 0x0;
        // Definitions for VMC_32meg_VMC_32meg::VMC_VMM_EXP1_0
        constexpr  XDB::REG_ADDR_TYPE VMC_VMM_EXP1_0 = 0x84f3c;
        constexpr   XDB::REG_MASK_TYPE VMC_VMM_EXP1_0_VMC_VMM_EXP1 = 0xffffffff;
        constexpr   int VMC_VMM_EXP1_0_VMC_VMM_EXP1_OFFSET = 0;
        constexpr   int VMC_VMM_EXP1_0_VMC_VMM_EXP1_RESET = 0x0;
        // Definitions for VMC_32meg_VMC_32meg::VMC_VMM_EXP2_0
        constexpr  XDB::REG_ADDR_TYPE VMC_VMM_EXP2_0 = 0x84f40;
        constexpr   XDB::REG_MASK_TYPE VMC_VMM_EXP2_0_VMC_VMM_EXP2 = 0xffffffff;
        constexpr   int VMC_VMM_EXP2_0_VMC_VMM_EXP2_OFFSET = 0;
        constexpr   int VMC_VMM_EXP2_0_VMC_VMM_EXP2_RESET = 0x0;
        // Definitions for VMC_32meg_VMC_32meg::VMC_VMM_EXP3_0
        constexpr  XDB::REG_ADDR_TYPE VMC_VMM_EXP3_0 = 0x84f44;
        constexpr   XDB::REG_MASK_TYPE VMC_VMM_EXP3_0_VMC_VMM_EXP3 = 0xffffffff;
        constexpr   int VMC_VMM_EXP3_0_VMC_VMM_EXP3_OFFSET = 0;
        constexpr   int VMC_VMM_EXP3_0_VMC_VMM_EXP3_RESET = 0x0;
        // Definitions for VMC_32meg_VMC_32meg::VMC_VMM_EXP4_0
        constexpr  XDB::REG_ADDR_TYPE VMC_VMM_EXP4_0 = 0x84f48;
        constexpr   XDB::REG_MASK_TYPE VMC_VMM_EXP4_0_VMC_VMM_EXP4 = 0xffffffff;
        constexpr   int VMC_VMM_EXP4_0_VMC_VMM_EXP4_OFFSET = 0;
        constexpr   int VMC_VMM_EXP4_0_VMC_VMM_EXP4_RESET = 0x0;
        // Definitions for VMC_32meg_VMC_32meg::VMC_VMM_EXP5_0
        constexpr  XDB::REG_ADDR_TYPE VMC_VMM_EXP5_0 = 0x84f4c;
        constexpr   XDB::REG_MASK_TYPE VMC_VMM_EXP5_0_VMC_VMM_EXP5 = 0xffffffff;
        constexpr   int VMC_VMM_EXP5_0_VMC_VMM_EXP5_OFFSET = 0;
        constexpr   int VMC_VMM_EXP5_0_VMC_VMM_EXP5_RESET = 0x0;
        // Definitions for VMC_32meg_VMC_32meg::VMC_VMM_EXP6_0
        constexpr  XDB::REG_ADDR_TYPE VMC_VMM_EXP6_0 = 0x84f50;
        constexpr   XDB::REG_MASK_TYPE VMC_VMM_EXP6_0_VMC_VMM_EXP6 = 0xffffffff;
        constexpr   int VMC_VMM_EXP6_0_VMC_VMM_EXP6_OFFSET = 0;
        constexpr   int VMC_VMM_EXP6_0_VMC_VMM_EXP6_RESET = 0x0;
        // Definitions for VMC_32meg_VMC_32meg::VMC_VMM_START_PTR_0
        constexpr  XDB::REG_ADDR_TYPE VMC_VMM_START_PTR_0 = 0x84f54;
        constexpr   XDB::REG_MASK_TYPE VMC_VMM_START_PTR_0_VMC_VMM_START_PTR = 0x1ffffff;
        constexpr   int VMC_VMM_START_PTR_0_VMC_VMM_START_PTR_OFFSET = 0;
        constexpr   int VMC_VMM_START_PTR_0_VMC_VMM_START_PTR_RESET = 0x0;
        // Definitions for VMC_32meg_VMC_32meg::VMC_VMM_STOP_PTR_0
        constexpr  XDB::REG_ADDR_TYPE VMC_VMM_STOP_PTR_0 = 0x84f58;
        constexpr   XDB::REG_MASK_TYPE VMC_VMM_STOP_PTR_0_VMC_VMM_STOP_PTR = 0x1ffffff;
        constexpr   int VMC_VMM_STOP_PTR_0_VMC_VMM_STOP_PTR_OFFSET = 0;
        constexpr   int VMC_VMM_STOP_PTR_0_VMC_VMM_STOP_PTR_RESET = 0x0;
        // Definitions for VMC_32meg_VMC_32meg::VMC_VMM_CSR_0
        constexpr  XDB::REG_ADDR_TYPE VMC_VMM_CSR_0 = 0x84f5c;
        constexpr   XDB::REG_MASK_TYPE VMC_VMM_CSR_0_VMC_VMM_CSR = 0xffffffff;
        constexpr   int VMC_VMM_CSR_0_VMC_VMM_CSR_OFFSET = 0;
        constexpr   int VMC_VMM_CSR_0_VMC_VMM_CSR_RESET = 0x0;
        // Definitions for VMC_32meg_VMC_32meg::VMC_VMM_MEM_ERR_CNT_0
        constexpr  XDB::REG_ADDR_TYPE VMC_VMM_MEM_ERR_CNT_0 = 0x84f60;
        constexpr   XDB::REG_MASK_TYPE VMC_VMM_MEM_ERR_CNT_0_VMC_VMM_MEM_ERR_CNT = 0x1ffffff;
        constexpr   int VMC_VMM_MEM_ERR_CNT_0_VMC_VMM_MEM_ERR_CNT_OFFSET = 0;
        constexpr   int VMC_VMM_MEM_ERR_CNT_0_VMC_VMM_MEM_ERR_CNT_RESET = 0x0;
        // Definitions for VMC_32meg_VMC_32meg::VMC_VMM_ERR_ADDR_0
        constexpr  XDB::REG_ADDR_TYPE VMC_VMM_ERR_ADDR_0 = 0x84f64;
        constexpr   XDB::REG_MASK_TYPE VMC_VMM_ERR_ADDR_0_VMC_VMM_ERR_ADDR = 0x1ffffff;
        constexpr   int VMC_VMM_ERR_ADDR_0_VMC_VMM_ERR_ADDR_OFFSET = 0;
        constexpr   int VMC_VMM_ERR_ADDR_0_VMC_VMM_ERR_ADDR_RESET = 0x0;
        // Definitions for VMC_32meg_VMC_32meg::VMC_CMM_DA0_0
        constexpr  XDB::REG_ADDR_TYPE VMC_CMM_DA0_0 = 0x85f80;
        constexpr   XDB::REG_MASK_TYPE VMC_CMM_DA0_0_VMC_CMM_DA0 = 0xffffffff;
        constexpr   int VMC_CMM_DA0_0_VMC_CMM_DA0_OFFSET = 0;
        constexpr   int VMC_CMM_DA0_0_VMC_CMM_DA0_RESET = 0x0;
        // Definitions for VMC_32meg_VMC_32meg::VMC_CMM_DA1_0
        constexpr  XDB::REG_ADDR_TYPE VMC_CMM_DA1_0 = 0x85f84;
        constexpr   XDB::REG_MASK_TYPE VMC_CMM_DA1_0_VMC_CMM_DA1 = 0xffffffff;
        constexpr   int VMC_CMM_DA1_0_VMC_CMM_DA1_OFFSET = 0;
        constexpr   int VMC_CMM_DA1_0_VMC_CMM_DA1_RESET = 0x0;
        // Definitions for VMC_32meg_VMC_32meg::VMC_CMM_DA2_0
        constexpr  XDB::REG_ADDR_TYPE VMC_CMM_DA2_0 = 0x85f88;
        constexpr   XDB::REG_MASK_TYPE VMC_CMM_DA2_0_VMC_CMM_DA2 = 0xffffffff;
        constexpr   int VMC_CMM_DA2_0_VMC_CMM_DA2_OFFSET = 0;
        constexpr   int VMC_CMM_DA2_0_VMC_CMM_DA2_RESET = 0x0;
        // Definitions for VMC_32meg_VMC_32meg::VMC_CMM_MSK0_0
        constexpr  XDB::REG_ADDR_TYPE VMC_CMM_MSK0_0 = 0x85f8c;
        constexpr   XDB::REG_MASK_TYPE VMC_CMM_MSK0_0_VMC_CMM_MSK0 = 0xffffffff;
        constexpr   int VMC_CMM_MSK0_0_VMC_CMM_MSK0_OFFSET = 0;
        constexpr   int VMC_CMM_MSK0_0_VMC_CMM_MSK0_RESET = 0x0;
        // Definitions for VMC_32meg_VMC_32meg::VMC_CMM_MSK1_0
        constexpr  XDB::REG_ADDR_TYPE VMC_CMM_MSK1_0 = 0x85f90;
        constexpr   XDB::REG_MASK_TYPE VMC_CMM_MSK1_0_VMC_CMM_MSK1 = 0xffffffff;
        constexpr   int VMC_CMM_MSK1_0_VMC_CMM_MSK1_OFFSET = 0;
        constexpr   int VMC_CMM_MSK1_0_VMC_CMM_MSK1_RESET = 0x0;
        // Definitions for VMC_32meg_VMC_32meg::VMC_CMM_MSK2_0
        constexpr  XDB::REG_ADDR_TYPE VMC_CMM_MSK2_0 = 0x85f94;
        constexpr   XDB::REG_MASK_TYPE VMC_CMM_MSK2_0_VMC_CMM_MSK2 = 0xffffffff;
        constexpr   int VMC_CMM_MSK2_0_VMC_CMM_MSK2_OFFSET = 0;
        constexpr   int VMC_CMM_MSK2_0_VMC_CMM_MSK2_RESET = 0x0;
        // Definitions for VMC_32meg_VMC_32meg::VMC_CMM_EXP0_0
        constexpr  XDB::REG_ADDR_TYPE VMC_CMM_EXP0_0 = 0x85f98;
        constexpr   XDB::REG_MASK_TYPE VMC_CMM_EXP0_0_VMC_CMM_EXP0 = 0xffffffff;
        constexpr   int VMC_CMM_EXP0_0_VMC_CMM_EXP0_OFFSET = 0;
        constexpr   int VMC_CMM_EXP0_0_VMC_CMM_EXP0_RESET = 0x0;
        // Definitions for VMC_32meg_VMC_32meg::VMC_CMM_EXP1_0
        constexpr  XDB::REG_ADDR_TYPE VMC_CMM_EXP1_0 = 0x85f9c;
        constexpr   XDB::REG_MASK_TYPE VMC_CMM_EXP1_0_VMC_CMM_EXP1 = 0xffffffff;
        constexpr   int VMC_CMM_EXP1_0_VMC_CMM_EXP1_OFFSET = 0;
        constexpr   int VMC_CMM_EXP1_0_VMC_CMM_EXP1_RESET = 0x0;
        // Definitions for VMC_32meg_VMC_32meg::VMC_CMM_EXP2_0
        constexpr  XDB::REG_ADDR_TYPE VMC_CMM_EXP2_0 = 0x85fa0;
        constexpr   XDB::REG_MASK_TYPE VMC_CMM_EXP2_0_VMC_CMM_EXP2 = 0xffffffff;
        constexpr   int VMC_CMM_EXP2_0_VMC_CMM_EXP2_OFFSET = 0;
        constexpr   int VMC_CMM_EXP2_0_VMC_CMM_EXP2_RESET = 0x0;
        // Definitions for VMC_32meg_VMC_32meg::VMC_CMM_START_PTR_0
        constexpr  XDB::REG_ADDR_TYPE VMC_CMM_START_PTR_0 = 0x85fa4;
        constexpr   XDB::REG_MASK_TYPE VMC_CMM_START_PTR_0_VMC_CMM_START_PTR = 0x1ffffff;
        constexpr   int VMC_CMM_START_PTR_0_VMC_CMM_START_PTR_OFFSET = 0;
        constexpr   int VMC_CMM_START_PTR_0_VMC_CMM_START_PTR_RESET = 0x0;
        // Definitions for VMC_32meg_VMC_32meg::VMC_CMM_STOP_PTR_0
        constexpr  XDB::REG_ADDR_TYPE VMC_CMM_STOP_PTR_0 = 0x85fa8;
        constexpr   XDB::REG_MASK_TYPE VMC_CMM_STOP_PTR_0_VMC_CMM_STOP_PTR = 0x1ffffff;
        constexpr   int VMC_CMM_STOP_PTR_0_VMC_CMM_STOP_PTR_OFFSET = 0;
        constexpr   int VMC_CMM_STOP_PTR_0_VMC_CMM_STOP_PTR_RESET = 0x0;
        // Definitions for VMC_32meg_VMC_32meg::VMC_CMM_CSR_0
        constexpr  XDB::REG_ADDR_TYPE VMC_CMM_CSR_0 = 0x85fac;
        constexpr   XDB::REG_MASK_TYPE VMC_CMM_CSR_0_VMC_CMM_CSR = 0xffffffff;
        constexpr   int VMC_CMM_CSR_0_VMC_CMM_CSR_OFFSET = 0;
        constexpr   int VMC_CMM_CSR_0_VMC_CMM_CSR_RESET = 0x0;
        // Definitions for VMC_32meg_VMC_32meg::VMC_CMM_MEM_ERR_CNT_0
        constexpr  XDB::REG_ADDR_TYPE VMC_CMM_MEM_ERR_CNT_0 = 0x85fb0;
        constexpr   XDB::REG_MASK_TYPE VMC_CMM_MEM_ERR_CNT_0_VMC_CMM_MEM_ERR_CNT = 0x1ffffff;
        constexpr   int VMC_CMM_MEM_ERR_CNT_0_VMC_CMM_MEM_ERR_CNT_OFFSET = 0;
        constexpr   int VMC_CMM_MEM_ERR_CNT_0_VMC_CMM_MEM_ERR_CNT_RESET = 0x0;
        // Definitions for VMC_32meg_VMC_32meg::VMC_CMM_ERR_ADDR_0
        constexpr  XDB::REG_ADDR_TYPE VMC_CMM_ERR_ADDR_0 = 0x85fb4;
        constexpr   XDB::REG_MASK_TYPE VMC_CMM_ERR_ADDR_0_VMC_CMM_ERR_ADDR = 0x1ffffff;
        constexpr   int VMC_CMM_ERR_ADDR_0_VMC_CMM_ERR_ADDR_OFFSET = 0;
        constexpr   int VMC_CMM_ERR_ADDR_0_VMC_CMM_ERR_ADDR_RESET = 0x0;
        // Definitions for VMC_32meg_VMC_32meg::VMC_FCC_TSTCA_0
        constexpr  XDB::REG_ADDR_TYPE VMC_FCC_TSTCA_0 = 0x82110;
        constexpr   XDB::REG_MASK_TYPE VMC_FCC_TSTCA_0_VMC_FCC_TSTCA = 0xffffffff;
        constexpr   int VMC_FCC_TSTCA_0_VMC_FCC_TSTCA_OFFSET = 0;
        constexpr   int VMC_FCC_TSTCA_0_VMC_FCC_TSTCA_RESET = 0x0;
        // Definitions for VMC_32meg_VMC_32meg::VMC_FCC_TSTCB_0
        constexpr  XDB::REG_ADDR_TYPE VMC_FCC_TSTCB_0 = 0x82114;
        constexpr   XDB::REG_MASK_TYPE VMC_FCC_TSTCB_0_VMC_FCC_TSTCB = 0xffffffff;
        constexpr   int VMC_FCC_TSTCB_0_VMC_FCC_TSTCB_OFFSET = 0;
        constexpr   int VMC_FCC_TSTCB_0_VMC_FCC_TSTCB_RESET = 0x0;
        // Definitions for VMC_32meg_VMC_32meg::VMC_FCC_CSR_0
        constexpr  XDB::REG_ADDR_TYPE VMC_FCC_CSR_0 = 0x82104;
        constexpr   XDB::REG_MASK_TYPE VMC_FCC_CSR_0_VMC_FCC_CSR = 0x3ff;
        constexpr   int VMC_FCC_CSR_0_VMC_FCC_CSR_OFFSET = 0;
        constexpr   int VMC_FCC_CSR_0_VMC_FCC_CSR_RESET = 0x0;
        // Definitions for VMC_32meg_VMC_32meg::VMC_FUNC_CSR_0
        constexpr  XDB::REG_ADDR_TYPE VMC_FUNC_CSR_0 = 0x82100;
        constexpr   XDB::REG_MASK_TYPE VMC_FUNC_CSR_0_VMC_FUNC_CSR = 0x1f;
        constexpr   int VMC_FUNC_CSR_0_VMC_FUNC_CSR_OFFSET = 0;
        constexpr   int VMC_FUNC_CSR_0_VMC_FUNC_CSR_RESET = 0x0;
        // Definitions for VMC_32meg_VMC_32meg::VMC_FCC_IFC_0
        constexpr  XDB::REG_ADDR_TYPE VMC_FCC_IFC_0 = 0x82108;
        constexpr   XDB::REG_MASK_TYPE VMC_FCC_IFC_0_VMC_FCC_IFC = 0xffffffff;
        constexpr   int VMC_FCC_IFC_0_VMC_FCC_IFC_OFFSET = 0;
        constexpr   int VMC_FCC_IFC_0_VMC_FCC_IFC_RESET = 0x0;
        // Definitions for VMC_32meg_VMC_32meg::VMC_FCC_TRC_0
        constexpr  XDB::REG_ADDR_TYPE VMC_FCC_TRC_0 = 0x8210c;
        constexpr   XDB::REG_MASK_TYPE VMC_FCC_TRC_0_VMC_FCC_TRC = 0xffffffff;
        constexpr   int VMC_FCC_TRC_0_VMC_FCC_TRC_OFFSET = 0;
        constexpr   int VMC_FCC_TRC_0_VMC_FCC_TRC_RESET = 0x0;
        // Definitions for VMC_32meg_VMC_32meg::VMC_PFC_FAIL_COUNT_0
        constexpr  XDB::REG_ADDR_TYPE VMC_PFC_FAIL_COUNT_0 = 0x86000;
        constexpr   XDB::REG_MASK_TYPE VMC_PFC_FAIL_COUNT_0_VMC_PFC_FAIL_COUNT = 0xffffffff;
        constexpr   int VMC_PFC_FAIL_COUNT_0_VMC_PFC_FAIL_COUNT_OFFSET = 0;
        constexpr   int VMC_PFC_FAIL_COUNT_0_VMC_PFC_FAIL_COUNT_RESET = 0x0;
        // Definitions for VMC_32meg_VMC_32meg::VMC_PFC_FAIL_FLAG_0
        constexpr  XDB::REG_ADDR_TYPE VMC_PFC_FAIL_FLAG_0 = 0x86100;
        constexpr   XDB::REG_MASK_TYPE VMC_PFC_FAIL_FLAG_0_VMC_PFC_FAIL_FLAG = 0xffffff;
        constexpr   int VMC_PFC_FAIL_FLAG_0_VMC_PFC_FAIL_FLAG_OFFSET = 0;
        constexpr   int VMC_PFC_FAIL_FLAG_0_VMC_PFC_FAIL_FLAG_RESET = 0x0;
        // Definitions for VMC_32meg_VMC_32meg::VMC_RTE_IO_CTRL_1_0
        constexpr  XDB::REG_ADDR_TYPE VMC_RTE_IO_CTRL_1_0 = 0x85438;
        constexpr   XDB::REG_MASK_TYPE VMC_RTE_IO_CTRL_1_0_VMC_RTE_IO_CTRL_1 = 0xffffffff;
        constexpr   int VMC_RTE_IO_CTRL_1_0_VMC_RTE_IO_CTRL_1_OFFSET = 0;
        constexpr   int VMC_RTE_IO_CTRL_1_0_VMC_RTE_IO_CTRL_1_RESET = 0x0;
        // Definitions for VMC_32meg_VMC_32meg::VMC_VLC_LFSR_0
        constexpr  XDB::REG_ADDR_TYPE VMC_VLC_LFSR_0 = 0x84088;
        constexpr   XDB::REG_MASK_TYPE VMC_VLC_LFSR_0_VMC_VLC_LFSR = 0xffffffff;
        constexpr   int VMC_VLC_LFSR_0_VMC_VLC_LFSR_OFFSET = 0;
        constexpr   int VMC_VLC_LFSR_0_VMC_VLC_LFSR_RESET = 0x0;
        // Definitions for VMC_32meg_VMC_32meg::VMC_PAT_START_CSR_0
        constexpr  XDB::REG_ADDR_TYPE VMC_PAT_START_CSR_0 = 0x82118;
        constexpr   XDB::REG_MASK_TYPE VMC_PAT_START_CSR_0_VMC_PAT_START_CSR = 0xff;
        constexpr   int VMC_PAT_START_CSR_0_VMC_PAT_START_CSR_OFFSET = 0;
        constexpr   int VMC_PAT_START_CSR_0_VMC_PAT_START_CSR_RESET = 0x0;
        // Definitions for VMC_32meg_VMC_32meg::VMC_RESUME_CSR_0
        constexpr  XDB::REG_ADDR_TYPE VMC_RESUME_CSR_0 = 0x8211c;
        constexpr   XDB::REG_MASK_TYPE VMC_RESUME_CSR_0_VMC_RESUME_CSR = 0xff;
        constexpr   int VMC_RESUME_CSR_0_VMC_RESUME_CSR_OFFSET = 0;
        constexpr   int VMC_RESUME_CSR_0_VMC_RESUME_CSR_RESET = 0x0;
        // Definitions for VMC_32meg_VMC_32meg::VMC_RESUME_LATENCY_CNT_0
        constexpr  XDB::REG_ADDR_TYPE VMC_RESUME_LATENCY_CNT_0 = 0x82120;
        constexpr   XDB::REG_MASK_TYPE VMC_RESUME_LATENCY_CNT_0_VMC_RESUME_LATENCY_CNT = 0x1ffffff;
        constexpr   int VMC_RESUME_LATENCY_CNT_0_VMC_RESUME_LATENCY_CNT_OFFSET = 0;
        constexpr   int VMC_RESUME_LATENCY_CNT_0_VMC_RESUME_LATENCY_CNT_RESET = 0x0;
        // Definitions for VMC_32meg_VMC_32meg::VMC_RESUME_LATENCY_MEAS_0
        constexpr  XDB::REG_ADDR_TYPE VMC_RESUME_LATENCY_MEAS_0 = 0x82124;
        constexpr   XDB::REG_MASK_TYPE VMC_RESUME_LATENCY_MEAS_0_VMC_RESUME_LATENCY_MEAS = 0xffffff;
        constexpr   int VMC_RESUME_LATENCY_MEAS_0_VMC_RESUME_LATENCY_MEAS_OFFSET = 0;
        constexpr   int VMC_RESUME_LATENCY_MEAS_0_VMC_RESUME_LATENCY_MEAS_RESET = 0x0;
        // Definitions for VMC_32meg_VMC_32meg::VGEN_FRAME_0
        constexpr  XDB::REG_ADDR_TYPE VGEN_FRAME_0 = 0x82128;
        constexpr   XDB::REG_MASK_TYPE VGEN_FRAME_0_VGEN_FRAME = 0xffff;
        constexpr   int VGEN_FRAME_0_VGEN_FRAME_OFFSET = 0;
        constexpr   int VGEN_FRAME_0_VGEN_FRAME_RESET = 0x0;
        // Definitions for VMC_32meg_VMC_32meg::PAT_TRG_DLY_0
        constexpr  XDB::REG_ADDR_TYPE PAT_TRG_DLY_0 = 0x8212c;
        constexpr   XDB::REG_MASK_TYPE PAT_TRG_DLY_0_PAT_TRG_DLY = 0x3f;
        constexpr   int PAT_TRG_DLY_0_PAT_TRG_DLY_OFFSET = 0;
        constexpr   int PAT_TRG_DLY_0_PAT_TRG_DLY_RESET = 0x0;
      // End Module VMC_32meg
      // Begin Module VMC_32meg
        // Definitions for VMC_32meg_VMC_32meg::VMC_VMM_DA0_1
        constexpr  XDB::REG_ADDR_TYPE VMC_VMM_DA0_1 = 0x484f00;
        constexpr   XDB::REG_MASK_TYPE VMC_VMM_DA0_1_VMC_VMM_DA0 = 0xffffffff;
        constexpr   int VMC_VMM_DA0_1_VMC_VMM_DA0_OFFSET = 0;
        constexpr   int VMC_VMM_DA0_1_VMC_VMM_DA0_RESET = 0x0;
        // Definitions for VMC_32meg_VMC_32meg::VMC_VMM_DA1_1
        constexpr  XDB::REG_ADDR_TYPE VMC_VMM_DA1_1 = 0x484f04;
        constexpr   XDB::REG_MASK_TYPE VMC_VMM_DA1_1_VMC_VMM_DA1 = 0xffffffff;
        constexpr   int VMC_VMM_DA1_1_VMC_VMM_DA1_OFFSET = 0;
        constexpr   int VMC_VMM_DA1_1_VMC_VMM_DA1_RESET = 0x0;
        // Definitions for VMC_32meg_VMC_32meg::VMC_VMM_DA2_1
        constexpr  XDB::REG_ADDR_TYPE VMC_VMM_DA2_1 = 0x484f08;
        constexpr   XDB::REG_MASK_TYPE VMC_VMM_DA2_1_VMC_VMM_DA2 = 0xffffffff;
        constexpr   int VMC_VMM_DA2_1_VMC_VMM_DA2_OFFSET = 0;
        constexpr   int VMC_VMM_DA2_1_VMC_VMM_DA2_RESET = 0x0;
        // Definitions for VMC_32meg_VMC_32meg::VMC_VMM_DA3_1
        constexpr  XDB::REG_ADDR_TYPE VMC_VMM_DA3_1 = 0x484f0c;
        constexpr   XDB::REG_MASK_TYPE VMC_VMM_DA3_1_VMC_VMM_DA3 = 0xffffffff;
        constexpr   int VMC_VMM_DA3_1_VMC_VMM_DA3_OFFSET = 0;
        constexpr   int VMC_VMM_DA3_1_VMC_VMM_DA3_RESET = 0x0;
        // Definitions for VMC_32meg_VMC_32meg::VMC_VMM_DA4_1
        constexpr  XDB::REG_ADDR_TYPE VMC_VMM_DA4_1 = 0x484f10;
        constexpr   XDB::REG_MASK_TYPE VMC_VMM_DA4_1_VMC_VMM_DA4 = 0xffffffff;
        constexpr   int VMC_VMM_DA4_1_VMC_VMM_DA4_OFFSET = 0;
        constexpr   int VMC_VMM_DA4_1_VMC_VMM_DA4_RESET = 0x0;
        // Definitions for VMC_32meg_VMC_32meg::VMC_VMM_DA5_1
        constexpr  XDB::REG_ADDR_TYPE VMC_VMM_DA5_1 = 0x484f14;
        constexpr   XDB::REG_MASK_TYPE VMC_VMM_DA5_1_VMC_VMM_DA5 = 0xffffffff;
        constexpr   int VMC_VMM_DA5_1_VMC_VMM_DA5_OFFSET = 0;
        constexpr   int VMC_VMM_DA5_1_VMC_VMM_DA5_RESET = 0x0;
        // Definitions for VMC_32meg_VMC_32meg::VMC_VMM_DA6_1
        constexpr  XDB::REG_ADDR_TYPE VMC_VMM_DA6_1 = 0x484f18;
        constexpr   XDB::REG_MASK_TYPE VMC_VMM_DA6_1_VMC_VMM_DA6 = 0xffffffff;
        constexpr   int VMC_VMM_DA6_1_VMC_VMM_DA6_OFFSET = 0;
        constexpr   int VMC_VMM_DA6_1_VMC_VMM_DA6_RESET = 0x0;
        // Definitions for VMC_32meg_VMC_32meg::VMC_VMM_MSK0_1
        constexpr  XDB::REG_ADDR_TYPE VMC_VMM_MSK0_1 = 0x484f1c;
        constexpr   XDB::REG_MASK_TYPE VMC_VMM_MSK0_1_VMC_VMM_MSK0 = 0xffffffff;
        constexpr   int VMC_VMM_MSK0_1_VMC_VMM_MSK0_OFFSET = 0;
        constexpr   int VMC_VMM_MSK0_1_VMC_VMM_MSK0_RESET = 0x0;
        // Definitions for VMC_32meg_VMC_32meg::VMC_VMM_MSK1_1
        constexpr  XDB::REG_ADDR_TYPE VMC_VMM_MSK1_1 = 0x484f20;
        constexpr   XDB::REG_MASK_TYPE VMC_VMM_MSK1_1_VMC_VMM_MSK1 = 0xffffffff;
        constexpr   int VMC_VMM_MSK1_1_VMC_VMM_MSK1_OFFSET = 0;
        constexpr   int VMC_VMM_MSK1_1_VMC_VMM_MSK1_RESET = 0x0;
        // Definitions for VMC_32meg_VMC_32meg::VMC_VMM_MSK2_1
        constexpr  XDB::REG_ADDR_TYPE VMC_VMM_MSK2_1 = 0x484f24;
        constexpr   XDB::REG_MASK_TYPE VMC_VMM_MSK2_1_VMC_VMM_MSK2 = 0xffffffff;
        constexpr   int VMC_VMM_MSK2_1_VMC_VMM_MSK2_OFFSET = 0;
        constexpr   int VMC_VMM_MSK2_1_VMC_VMM_MSK2_RESET = 0x0;
        // Definitions for VMC_32meg_VMC_32meg::VMC_VMM_MSK3_1
        constexpr  XDB::REG_ADDR_TYPE VMC_VMM_MSK3_1 = 0x484f28;
        constexpr   XDB::REG_MASK_TYPE VMC_VMM_MSK3_1_VMC_VMM_MSK3 = 0xffffffff;
        constexpr   int VMC_VMM_MSK3_1_VMC_VMM_MSK3_OFFSET = 0;
        constexpr   int VMC_VMM_MSK3_1_VMC_VMM_MSK3_RESET = 0x0;
        // Definitions for VMC_32meg_VMC_32meg::VMC_VMM_MSK4_1
        constexpr  XDB::REG_ADDR_TYPE VMC_VMM_MSK4_1 = 0x484f2c;
        constexpr   XDB::REG_MASK_TYPE VMC_VMM_MSK4_1_VMC_VMM_MSK4 = 0xffffffff;
        constexpr   int VMC_VMM_MSK4_1_VMC_VMM_MSK4_OFFSET = 0;
        constexpr   int VMC_VMM_MSK4_1_VMC_VMM_MSK4_RESET = 0x0;
        // Definitions for VMC_32meg_VMC_32meg::VMC_VMM_MSK5_1
        constexpr  XDB::REG_ADDR_TYPE VMC_VMM_MSK5_1 = 0x484f30;
        constexpr   XDB::REG_MASK_TYPE VMC_VMM_MSK5_1_VMC_VMM_MSK5 = 0xffffffff;
        constexpr   int VMC_VMM_MSK5_1_VMC_VMM_MSK5_OFFSET = 0;
        constexpr   int VMC_VMM_MSK5_1_VMC_VMM_MSK5_RESET = 0x0;
        // Definitions for VMC_32meg_VMC_32meg::VMC_VMM_MSK6_1
        constexpr  XDB::REG_ADDR_TYPE VMC_VMM_MSK6_1 = 0x484f34;
        constexpr   XDB::REG_MASK_TYPE VMC_VMM_MSK6_1_VMC_VMM_MSK6 = 0xffffffff;
        constexpr   int VMC_VMM_MSK6_1_VMC_VMM_MSK6_OFFSET = 0;
        constexpr   int VMC_VMM_MSK6_1_VMC_VMM_MSK6_RESET = 0x0;
        // Definitions for VMC_32meg_VMC_32meg::VMC_VMM_EXP0_1
        constexpr  XDB::REG_ADDR_TYPE VMC_VMM_EXP0_1 = 0x484f38;
        constexpr   XDB::REG_MASK_TYPE VMC_VMM_EXP0_1_VMC_VMM_EXP0 = 0xffffffff;
        constexpr   int VMC_VMM_EXP0_1_VMC_VMM_EXP0_OFFSET = 0;
        constexpr   int VMC_VMM_EXP0_1_VMC_VMM_EXP0_RESET = 0x0;
        // Definitions for VMC_32meg_VMC_32meg::VMC_VMM_EXP1_1
        constexpr  XDB::REG_ADDR_TYPE VMC_VMM_EXP1_1 = 0x484f3c;
        constexpr   XDB::REG_MASK_TYPE VMC_VMM_EXP1_1_VMC_VMM_EXP1 = 0xffffffff;
        constexpr   int VMC_VMM_EXP1_1_VMC_VMM_EXP1_OFFSET = 0;
        constexpr   int VMC_VMM_EXP1_1_VMC_VMM_EXP1_RESET = 0x0;
        // Definitions for VMC_32meg_VMC_32meg::VMC_VMM_EXP2_1
        constexpr  XDB::REG_ADDR_TYPE VMC_VMM_EXP2_1 = 0x484f40;
        constexpr   XDB::REG_MASK_TYPE VMC_VMM_EXP2_1_VMC_VMM_EXP2 = 0xffffffff;
        constexpr   int VMC_VMM_EXP2_1_VMC_VMM_EXP2_OFFSET = 0;
        constexpr   int VMC_VMM_EXP2_1_VMC_VMM_EXP2_RESET = 0x0;
        // Definitions for VMC_32meg_VMC_32meg::VMC_VMM_EXP3_1
        constexpr  XDB::REG_ADDR_TYPE VMC_VMM_EXP3_1 = 0x484f44;
        constexpr   XDB::REG_MASK_TYPE VMC_VMM_EXP3_1_VMC_VMM_EXP3 = 0xffffffff;
        constexpr   int VMC_VMM_EXP3_1_VMC_VMM_EXP3_OFFSET = 0;
        constexpr   int VMC_VMM_EXP3_1_VMC_VMM_EXP3_RESET = 0x0;
        // Definitions for VMC_32meg_VMC_32meg::VMC_VMM_EXP4_1
        constexpr  XDB::REG_ADDR_TYPE VMC_VMM_EXP4_1 = 0x484f48;
        constexpr   XDB::REG_MASK_TYPE VMC_VMM_EXP4_1_VMC_VMM_EXP4 = 0xffffffff;
        constexpr   int VMC_VMM_EXP4_1_VMC_VMM_EXP4_OFFSET = 0;
        constexpr   int VMC_VMM_EXP4_1_VMC_VMM_EXP4_RESET = 0x0;
        // Definitions for VMC_32meg_VMC_32meg::VMC_VMM_EXP5_1
        constexpr  XDB::REG_ADDR_TYPE VMC_VMM_EXP5_1 = 0x484f4c;
        constexpr   XDB::REG_MASK_TYPE VMC_VMM_EXP5_1_VMC_VMM_EXP5 = 0xffffffff;
        constexpr   int VMC_VMM_EXP5_1_VMC_VMM_EXP5_OFFSET = 0;
        constexpr   int VMC_VMM_EXP5_1_VMC_VMM_EXP5_RESET = 0x0;
        // Definitions for VMC_32meg_VMC_32meg::VMC_VMM_EXP6_1
        constexpr  XDB::REG_ADDR_TYPE VMC_VMM_EXP6_1 = 0x484f50;
        constexpr   XDB::REG_MASK_TYPE VMC_VMM_EXP6_1_VMC_VMM_EXP6 = 0xffffffff;
        constexpr   int VMC_VMM_EXP6_1_VMC_VMM_EXP6_OFFSET = 0;
        constexpr   int VMC_VMM_EXP6_1_VMC_VMM_EXP6_RESET = 0x0;
        // Definitions for VMC_32meg_VMC_32meg::VMC_VMM_START_PTR_1
        constexpr  XDB::REG_ADDR_TYPE VMC_VMM_START_PTR_1 = 0x484f54;
        constexpr   XDB::REG_MASK_TYPE VMC_VMM_START_PTR_1_VMC_VMM_START_PTR = 0x1ffffff;
        constexpr   int VMC_VMM_START_PTR_1_VMC_VMM_START_PTR_OFFSET = 0;
        constexpr   int VMC_VMM_START_PTR_1_VMC_VMM_START_PTR_RESET = 0x0;
        // Definitions for VMC_32meg_VMC_32meg::VMC_VMM_STOP_PTR_1
        constexpr  XDB::REG_ADDR_TYPE VMC_VMM_STOP_PTR_1 = 0x484f58;
        constexpr   XDB::REG_MASK_TYPE VMC_VMM_STOP_PTR_1_VMC_VMM_STOP_PTR = 0x1ffffff;
        constexpr   int VMC_VMM_STOP_PTR_1_VMC_VMM_STOP_PTR_OFFSET = 0;
        constexpr   int VMC_VMM_STOP_PTR_1_VMC_VMM_STOP_PTR_RESET = 0x0;
        // Definitions for VMC_32meg_VMC_32meg::VMC_VMM_CSR_1
        constexpr  XDB::REG_ADDR_TYPE VMC_VMM_CSR_1 = 0x484f5c;
        constexpr   XDB::REG_MASK_TYPE VMC_VMM_CSR_1_VMC_VMM_CSR = 0xffffffff;
        constexpr   int VMC_VMM_CSR_1_VMC_VMM_CSR_OFFSET = 0;
        constexpr   int VMC_VMM_CSR_1_VMC_VMM_CSR_RESET = 0x0;
        // Definitions for VMC_32meg_VMC_32meg::VMC_VMM_MEM_ERR_CNT_1
        constexpr  XDB::REG_ADDR_TYPE VMC_VMM_MEM_ERR_CNT_1 = 0x484f60;
        constexpr   XDB::REG_MASK_TYPE VMC_VMM_MEM_ERR_CNT_1_VMC_VMM_MEM_ERR_CNT = 0x1ffffff;
        constexpr   int VMC_VMM_MEM_ERR_CNT_1_VMC_VMM_MEM_ERR_CNT_OFFSET = 0;
        constexpr   int VMC_VMM_MEM_ERR_CNT_1_VMC_VMM_MEM_ERR_CNT_RESET = 0x0;
        // Definitions for VMC_32meg_VMC_32meg::VMC_VMM_ERR_ADDR_1
        constexpr  XDB::REG_ADDR_TYPE VMC_VMM_ERR_ADDR_1 = 0x484f64;
        constexpr   XDB::REG_MASK_TYPE VMC_VMM_ERR_ADDR_1_VMC_VMM_ERR_ADDR = 0x1ffffff;
        constexpr   int VMC_VMM_ERR_ADDR_1_VMC_VMM_ERR_ADDR_OFFSET = 0;
        constexpr   int VMC_VMM_ERR_ADDR_1_VMC_VMM_ERR_ADDR_RESET = 0x0;
        // Definitions for VMC_32meg_VMC_32meg::VMC_CMM_DA0_1
        constexpr  XDB::REG_ADDR_TYPE VMC_CMM_DA0_1 = 0x485f80;
        constexpr   XDB::REG_MASK_TYPE VMC_CMM_DA0_1_VMC_CMM_DA0 = 0xffffffff;
        constexpr   int VMC_CMM_DA0_1_VMC_CMM_DA0_OFFSET = 0;
        constexpr   int VMC_CMM_DA0_1_VMC_CMM_DA0_RESET = 0x0;
        // Definitions for VMC_32meg_VMC_32meg::VMC_CMM_DA1_1
        constexpr  XDB::REG_ADDR_TYPE VMC_CMM_DA1_1 = 0x485f84;
        constexpr   XDB::REG_MASK_TYPE VMC_CMM_DA1_1_VMC_CMM_DA1 = 0xffffffff;
        constexpr   int VMC_CMM_DA1_1_VMC_CMM_DA1_OFFSET = 0;
        constexpr   int VMC_CMM_DA1_1_VMC_CMM_DA1_RESET = 0x0;
        // Definitions for VMC_32meg_VMC_32meg::VMC_CMM_DA2_1
        constexpr  XDB::REG_ADDR_TYPE VMC_CMM_DA2_1 = 0x485f88;
        constexpr   XDB::REG_MASK_TYPE VMC_CMM_DA2_1_VMC_CMM_DA2 = 0xffffffff;
        constexpr   int VMC_CMM_DA2_1_VMC_CMM_DA2_OFFSET = 0;
        constexpr   int VMC_CMM_DA2_1_VMC_CMM_DA2_RESET = 0x0;
        // Definitions for VMC_32meg_VMC_32meg::VMC_CMM_MSK0_1
        constexpr  XDB::REG_ADDR_TYPE VMC_CMM_MSK0_1 = 0x485f8c;
        constexpr   XDB::REG_MASK_TYPE VMC_CMM_MSK0_1_VMC_CMM_MSK0 = 0xffffffff;
        constexpr   int VMC_CMM_MSK0_1_VMC_CMM_MSK0_OFFSET = 0;
        constexpr   int VMC_CMM_MSK0_1_VMC_CMM_MSK0_RESET = 0x0;
        // Definitions for VMC_32meg_VMC_32meg::VMC_CMM_MSK1_1
        constexpr  XDB::REG_ADDR_TYPE VMC_CMM_MSK1_1 = 0x485f90;
        constexpr   XDB::REG_MASK_TYPE VMC_CMM_MSK1_1_VMC_CMM_MSK1 = 0xffffffff;
        constexpr   int VMC_CMM_MSK1_1_VMC_CMM_MSK1_OFFSET = 0;
        constexpr   int VMC_CMM_MSK1_1_VMC_CMM_MSK1_RESET = 0x0;
        // Definitions for VMC_32meg_VMC_32meg::VMC_CMM_MSK2_1
        constexpr  XDB::REG_ADDR_TYPE VMC_CMM_MSK2_1 = 0x485f94;
        constexpr   XDB::REG_MASK_TYPE VMC_CMM_MSK2_1_VMC_CMM_MSK2 = 0xffffffff;
        constexpr   int VMC_CMM_MSK2_1_VMC_CMM_MSK2_OFFSET = 0;
        constexpr   int VMC_CMM_MSK2_1_VMC_CMM_MSK2_RESET = 0x0;
        // Definitions for VMC_32meg_VMC_32meg::VMC_CMM_EXP0_1
        constexpr  XDB::REG_ADDR_TYPE VMC_CMM_EXP0_1 = 0x485f98;
        constexpr   XDB::REG_MASK_TYPE VMC_CMM_EXP0_1_VMC_CMM_EXP0 = 0xffffffff;
        constexpr   int VMC_CMM_EXP0_1_VMC_CMM_EXP0_OFFSET = 0;
        constexpr   int VMC_CMM_EXP0_1_VMC_CMM_EXP0_RESET = 0x0;
        // Definitions for VMC_32meg_VMC_32meg::VMC_CMM_EXP1_1
        constexpr  XDB::REG_ADDR_TYPE VMC_CMM_EXP1_1 = 0x485f9c;
        constexpr   XDB::REG_MASK_TYPE VMC_CMM_EXP1_1_VMC_CMM_EXP1 = 0xffffffff;
        constexpr   int VMC_CMM_EXP1_1_VMC_CMM_EXP1_OFFSET = 0;
        constexpr   int VMC_CMM_EXP1_1_VMC_CMM_EXP1_RESET = 0x0;
        // Definitions for VMC_32meg_VMC_32meg::VMC_CMM_EXP2_1
        constexpr  XDB::REG_ADDR_TYPE VMC_CMM_EXP2_1 = 0x485fa0;
        constexpr   XDB::REG_MASK_TYPE VMC_CMM_EXP2_1_VMC_CMM_EXP2 = 0xffffffff;
        constexpr   int VMC_CMM_EXP2_1_VMC_CMM_EXP2_OFFSET = 0;
        constexpr   int VMC_CMM_EXP2_1_VMC_CMM_EXP2_RESET = 0x0;
        // Definitions for VMC_32meg_VMC_32meg::VMC_CMM_START_PTR_1
        constexpr  XDB::REG_ADDR_TYPE VMC_CMM_START_PTR_1 = 0x485fa4;
        constexpr   XDB::REG_MASK_TYPE VMC_CMM_START_PTR_1_VMC_CMM_START_PTR = 0x1ffffff;
        constexpr   int VMC_CMM_START_PTR_1_VMC_CMM_START_PTR_OFFSET = 0;
        constexpr   int VMC_CMM_START_PTR_1_VMC_CMM_START_PTR_RESET = 0x0;
        // Definitions for VMC_32meg_VMC_32meg::VMC_CMM_STOP_PTR_1
        constexpr  XDB::REG_ADDR_TYPE VMC_CMM_STOP_PTR_1 = 0x485fa8;
        constexpr   XDB::REG_MASK_TYPE VMC_CMM_STOP_PTR_1_VMC_CMM_STOP_PTR = 0x1ffffff;
        constexpr   int VMC_CMM_STOP_PTR_1_VMC_CMM_STOP_PTR_OFFSET = 0;
        constexpr   int VMC_CMM_STOP_PTR_1_VMC_CMM_STOP_PTR_RESET = 0x0;
        // Definitions for VMC_32meg_VMC_32meg::VMC_CMM_CSR_1
        constexpr  XDB::REG_ADDR_TYPE VMC_CMM_CSR_1 = 0x485fac;
        constexpr   XDB::REG_MASK_TYPE VMC_CMM_CSR_1_VMC_CMM_CSR = 0xffffffff;
        constexpr   int VMC_CMM_CSR_1_VMC_CMM_CSR_OFFSET = 0;
        constexpr   int VMC_CMM_CSR_1_VMC_CMM_CSR_RESET = 0x0;
        // Definitions for VMC_32meg_VMC_32meg::VMC_CMM_MEM_ERR_CNT_1
        constexpr  XDB::REG_ADDR_TYPE VMC_CMM_MEM_ERR_CNT_1 = 0x485fb0;
        constexpr   XDB::REG_MASK_TYPE VMC_CMM_MEM_ERR_CNT_1_VMC_CMM_MEM_ERR_CNT = 0x1ffffff;
        constexpr   int VMC_CMM_MEM_ERR_CNT_1_VMC_CMM_MEM_ERR_CNT_OFFSET = 0;
        constexpr   int VMC_CMM_MEM_ERR_CNT_1_VMC_CMM_MEM_ERR_CNT_RESET = 0x0;
        // Definitions for VMC_32meg_VMC_32meg::VMC_CMM_ERR_ADDR_1
        constexpr  XDB::REG_ADDR_TYPE VMC_CMM_ERR_ADDR_1 = 0x485fb4;
        constexpr   XDB::REG_MASK_TYPE VMC_CMM_ERR_ADDR_1_VMC_CMM_ERR_ADDR = 0x1ffffff;
        constexpr   int VMC_CMM_ERR_ADDR_1_VMC_CMM_ERR_ADDR_OFFSET = 0;
        constexpr   int VMC_CMM_ERR_ADDR_1_VMC_CMM_ERR_ADDR_RESET = 0x0;
        // Definitions for VMC_32meg_VMC_32meg::VMC_FCC_TSTCA_1
        constexpr  XDB::REG_ADDR_TYPE VMC_FCC_TSTCA_1 = 0x482110;
        constexpr   XDB::REG_MASK_TYPE VMC_FCC_TSTCA_1_VMC_FCC_TSTCA = 0xffffffff;
        constexpr   int VMC_FCC_TSTCA_1_VMC_FCC_TSTCA_OFFSET = 0;
        constexpr   int VMC_FCC_TSTCA_1_VMC_FCC_TSTCA_RESET = 0x0;
        // Definitions for VMC_32meg_VMC_32meg::VMC_FCC_TSTCB_1
        constexpr  XDB::REG_ADDR_TYPE VMC_FCC_TSTCB_1 = 0x482114;
        constexpr   XDB::REG_MASK_TYPE VMC_FCC_TSTCB_1_VMC_FCC_TSTCB = 0xffffffff;
        constexpr   int VMC_FCC_TSTCB_1_VMC_FCC_TSTCB_OFFSET = 0;
        constexpr   int VMC_FCC_TSTCB_1_VMC_FCC_TSTCB_RESET = 0x0;
        // Definitions for VMC_32meg_VMC_32meg::VMC_FCC_CSR_1
        constexpr  XDB::REG_ADDR_TYPE VMC_FCC_CSR_1 = 0x482104;
        constexpr   XDB::REG_MASK_TYPE VMC_FCC_CSR_1_VMC_FCC_CSR = 0x3ff;
        constexpr   int VMC_FCC_CSR_1_VMC_FCC_CSR_OFFSET = 0;
        constexpr   int VMC_FCC_CSR_1_VMC_FCC_CSR_RESET = 0x0;
        // Definitions for VMC_32meg_VMC_32meg::VMC_FUNC_CSR_1
        constexpr  XDB::REG_ADDR_TYPE VMC_FUNC_CSR_1 = 0x482100;
        constexpr   XDB::REG_MASK_TYPE VMC_FUNC_CSR_1_VMC_FUNC_CSR = 0x1f;
        constexpr   int VMC_FUNC_CSR_1_VMC_FUNC_CSR_OFFSET = 0;
        constexpr   int VMC_FUNC_CSR_1_VMC_FUNC_CSR_RESET = 0x0;
        // Definitions for VMC_32meg_VMC_32meg::VMC_FCC_IFC_1
        constexpr  XDB::REG_ADDR_TYPE VMC_FCC_IFC_1 = 0x482108;
        constexpr   XDB::REG_MASK_TYPE VMC_FCC_IFC_1_VMC_FCC_IFC = 0xffffffff;
        constexpr   int VMC_FCC_IFC_1_VMC_FCC_IFC_OFFSET = 0;
        constexpr   int VMC_FCC_IFC_1_VMC_FCC_IFC_RESET = 0x0;
        // Definitions for VMC_32meg_VMC_32meg::VMC_FCC_TRC_1
        constexpr  XDB::REG_ADDR_TYPE VMC_FCC_TRC_1 = 0x48210c;
        constexpr   XDB::REG_MASK_TYPE VMC_FCC_TRC_1_VMC_FCC_TRC = 0xffffffff;
        constexpr   int VMC_FCC_TRC_1_VMC_FCC_TRC_OFFSET = 0;
        constexpr   int VMC_FCC_TRC_1_VMC_FCC_TRC_RESET = 0x0;
        // Definitions for VMC_32meg_VMC_32meg::VMC_PFC_FAIL_COUNT_1
        constexpr  XDB::REG_ADDR_TYPE VMC_PFC_FAIL_COUNT_1 = 0x486000;
        constexpr   XDB::REG_MASK_TYPE VMC_PFC_FAIL_COUNT_1_VMC_PFC_FAIL_COUNT = 0xffffffff;
        constexpr   int VMC_PFC_FAIL_COUNT_1_VMC_PFC_FAIL_COUNT_OFFSET = 0;
        constexpr   int VMC_PFC_FAIL_COUNT_1_VMC_PFC_FAIL_COUNT_RESET = 0x0;
        // Definitions for VMC_32meg_VMC_32meg::VMC_PFC_FAIL_FLAG_1
        constexpr  XDB::REG_ADDR_TYPE VMC_PFC_FAIL_FLAG_1 = 0x486100;
        constexpr   XDB::REG_MASK_TYPE VMC_PFC_FAIL_FLAG_1_VMC_PFC_FAIL_FLAG = 0xffffff;
        constexpr   int VMC_PFC_FAIL_FLAG_1_VMC_PFC_FAIL_FLAG_OFFSET = 0;
        constexpr   int VMC_PFC_FAIL_FLAG_1_VMC_PFC_FAIL_FLAG_RESET = 0x0;
        // Definitions for VMC_32meg_VMC_32meg::VMC_RTE_IO_CTRL_1_1
        constexpr  XDB::REG_ADDR_TYPE VMC_RTE_IO_CTRL_1_1 = 0x485438;
        constexpr   XDB::REG_MASK_TYPE VMC_RTE_IO_CTRL_1_1_VMC_RTE_IO_CTRL_1 = 0xffffffff;
        constexpr   int VMC_RTE_IO_CTRL_1_1_VMC_RTE_IO_CTRL_1_OFFSET = 0;
        constexpr   int VMC_RTE_IO_CTRL_1_1_VMC_RTE_IO_CTRL_1_RESET = 0x0;
        // Definitions for VMC_32meg_VMC_32meg::VMC_VLC_LFSR_1
        constexpr  XDB::REG_ADDR_TYPE VMC_VLC_LFSR_1 = 0x484088;
        constexpr   XDB::REG_MASK_TYPE VMC_VLC_LFSR_1_VMC_VLC_LFSR = 0xffffffff;
        constexpr   int VMC_VLC_LFSR_1_VMC_VLC_LFSR_OFFSET = 0;
        constexpr   int VMC_VLC_LFSR_1_VMC_VLC_LFSR_RESET = 0x0;
        // Definitions for VMC_32meg_VMC_32meg::VMC_PAT_START_CSR_1
        constexpr  XDB::REG_ADDR_TYPE VMC_PAT_START_CSR_1 = 0x482118;
        constexpr   XDB::REG_MASK_TYPE VMC_PAT_START_CSR_1_VMC_PAT_START_CSR = 0xff;
        constexpr   int VMC_PAT_START_CSR_1_VMC_PAT_START_CSR_OFFSET = 0;
        constexpr   int VMC_PAT_START_CSR_1_VMC_PAT_START_CSR_RESET = 0x0;
        // Definitions for VMC_32meg_VMC_32meg::VMC_RESUME_CSR_1
        constexpr  XDB::REG_ADDR_TYPE VMC_RESUME_CSR_1 = 0x48211c;
        constexpr   XDB::REG_MASK_TYPE VMC_RESUME_CSR_1_VMC_RESUME_CSR = 0xff;
        constexpr   int VMC_RESUME_CSR_1_VMC_RESUME_CSR_OFFSET = 0;
        constexpr   int VMC_RESUME_CSR_1_VMC_RESUME_CSR_RESET = 0x0;
        // Definitions for VMC_32meg_VMC_32meg::VMC_RESUME_LATENCY_CNT_1
        constexpr  XDB::REG_ADDR_TYPE VMC_RESUME_LATENCY_CNT_1 = 0x482120;
        constexpr   XDB::REG_MASK_TYPE VMC_RESUME_LATENCY_CNT_1_VMC_RESUME_LATENCY_CNT = 0x1ffffff;
        constexpr   int VMC_RESUME_LATENCY_CNT_1_VMC_RESUME_LATENCY_CNT_OFFSET = 0;
        constexpr   int VMC_RESUME_LATENCY_CNT_1_VMC_RESUME_LATENCY_CNT_RESET = 0x0;
        // Definitions for VMC_32meg_VMC_32meg::VMC_RESUME_LATENCY_MEAS_1
        constexpr  XDB::REG_ADDR_TYPE VMC_RESUME_LATENCY_MEAS_1 = 0x482124;
        constexpr   XDB::REG_MASK_TYPE VMC_RESUME_LATENCY_MEAS_1_VMC_RESUME_LATENCY_MEAS = 0xffffff;
        constexpr   int VMC_RESUME_LATENCY_MEAS_1_VMC_RESUME_LATENCY_MEAS_OFFSET = 0;
        constexpr   int VMC_RESUME_LATENCY_MEAS_1_VMC_RESUME_LATENCY_MEAS_RESET = 0x0;
        // Definitions for VMC_32meg_VMC_32meg::VGEN_FRAME_1
        constexpr  XDB::REG_ADDR_TYPE VGEN_FRAME_1 = 0x482128;
        constexpr   XDB::REG_MASK_TYPE VGEN_FRAME_1_VGEN_FRAME = 0xffff;
        constexpr   int VGEN_FRAME_1_VGEN_FRAME_OFFSET = 0;
        constexpr   int VGEN_FRAME_1_VGEN_FRAME_RESET = 0x0;
        // Definitions for VMC_32meg_VMC_32meg::PAT_TRG_DLY_1
        constexpr  XDB::REG_ADDR_TYPE PAT_TRG_DLY_1 = 0x48212c;
        constexpr   XDB::REG_MASK_TYPE PAT_TRG_DLY_1_PAT_TRG_DLY = 0x3f;
        constexpr   int PAT_TRG_DLY_1_PAT_TRG_DLY_OFFSET = 0;
        constexpr   int PAT_TRG_DLY_1_PAT_TRG_DLY_RESET = 0x0;
        // End Module VMC_32meg
#ifdef INSTALL_REGTABLE
        void installRegTable(XDB::RegisterTable *tbl) {
            XDB::RegisterTable &myRegs = tbl->addLevel("DPIN96_VMC_32MEG");
            // Module VMC_32meg_0
            myRegs.add(new XDB::RegisterInfo("PAT_TRG_DLY_0", PAT_TRG_DLY_0, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("VGEN_FRAME_0", VGEN_FRAME_0, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("VMC_CMM_CSR_0", VMC_CMM_CSR_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_CMM_DA0_0", VMC_CMM_DA0_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_CMM_DA1_0", VMC_CMM_DA1_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_CMM_DA2_0", VMC_CMM_DA2_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_CMM_ERR_ADDR_0", VMC_CMM_ERR_ADDR_0, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("VMC_CMM_EXP0_0", VMC_CMM_EXP0_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_CMM_EXP1_0", VMC_CMM_EXP1_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_CMM_EXP2_0", VMC_CMM_EXP2_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_CMM_MEM_ERR_CNT_0", VMC_CMM_MEM_ERR_CNT_0, 0, 0x1ffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_CMM_MSK0_0", VMC_CMM_MSK0_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_CMM_MSK1_0", VMC_CMM_MSK1_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_CMM_MSK2_0", VMC_CMM_MSK2_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_CMM_START_PTR_0", VMC_CMM_START_PTR_0, 0, 0x1ffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_CMM_STOP_PTR_0", VMC_CMM_STOP_PTR_0, 0, 0x1ffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_FCC_CSR_0", VMC_FCC_CSR_0, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("VMC_FCC_IFC_0", VMC_FCC_IFC_0, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("VMC_FCC_TRC_0", VMC_FCC_TRC_0, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("VMC_FCC_TSTCA_0", VMC_FCC_TSTCA_0, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("VMC_FCC_TSTCB_0", VMC_FCC_TSTCB_0, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("VMC_FUNC_CSR_0", VMC_FUNC_CSR_0, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("VMC_PAT_START_CSR_0", VMC_PAT_START_CSR_0, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("VMC_PFC_FAIL_COUNT_0", VMC_PFC_FAIL_COUNT_0, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("VMC_PFC_FAIL_FLAG_0", VMC_PFC_FAIL_FLAG_0, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("VMC_RESUME_CSR_0", VMC_RESUME_CSR_0, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("VMC_RESUME_LATENCY_CNT_0", VMC_RESUME_LATENCY_CNT_0, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("VMC_RESUME_LATENCY_MEAS_0", VMC_RESUME_LATENCY_MEAS_0, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("VMC_RTE_IO_CTRL_1_0", VMC_RTE_IO_CTRL_1_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_VLC_LFSR_0", VMC_VLC_LFSR_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_VMM_CSR_0", VMC_VMM_CSR_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_VMM_DA0_0", VMC_VMM_DA0_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_VMM_DA1_0", VMC_VMM_DA1_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_VMM_DA2_0", VMC_VMM_DA2_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_VMM_DA3_0", VMC_VMM_DA3_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_VMM_DA4_0", VMC_VMM_DA4_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_VMM_DA5_0", VMC_VMM_DA5_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_VMM_DA6_0", VMC_VMM_DA6_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_VMM_ERR_ADDR_0", VMC_VMM_ERR_ADDR_0, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("VMC_VMM_EXP0_0", VMC_VMM_EXP0_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_VMM_EXP1_0", VMC_VMM_EXP1_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_VMM_EXP2_0", VMC_VMM_EXP2_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_VMM_EXP3_0", VMC_VMM_EXP3_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_VMM_EXP4_0", VMC_VMM_EXP4_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_VMM_EXP5_0", VMC_VMM_EXP5_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_VMM_EXP6_0", VMC_VMM_EXP6_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_VMM_MEM_ERR_CNT_0", VMC_VMM_MEM_ERR_CNT_0, 0, 0x1ffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_VMM_MSK0_0", VMC_VMM_MSK0_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_VMM_MSK1_0", VMC_VMM_MSK1_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_VMM_MSK2_0", VMC_VMM_MSK2_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_VMM_MSK3_0", VMC_VMM_MSK3_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_VMM_MSK4_0", VMC_VMM_MSK4_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_VMM_MSK5_0", VMC_VMM_MSK5_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_VMM_MSK6_0", VMC_VMM_MSK6_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_VMM_START_PTR_0", VMC_VMM_START_PTR_0, 0, 0x1ffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_VMM_STOP_PTR_0", VMC_VMM_STOP_PTR_0, 0, 0x1ffffff));
            // Module VMC_32meg_1
            myRegs.add(new XDB::RegisterInfo("PAT_TRG_DLY_1", PAT_TRG_DLY_1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("VGEN_FRAME_1", VGEN_FRAME_1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("VMC_CMM_CSR_1", VMC_CMM_CSR_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_CMM_DA0_1", VMC_CMM_DA0_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_CMM_DA1_1", VMC_CMM_DA1_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_CMM_DA2_1", VMC_CMM_DA2_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_CMM_ERR_ADDR_1", VMC_CMM_ERR_ADDR_1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("VMC_CMM_EXP0_1", VMC_CMM_EXP0_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_CMM_EXP1_1", VMC_CMM_EXP1_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_CMM_EXP2_1", VMC_CMM_EXP2_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_CMM_MEM_ERR_CNT_1", VMC_CMM_MEM_ERR_CNT_1, 0, 0x1ffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_CMM_MSK0_1", VMC_CMM_MSK0_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_CMM_MSK1_1", VMC_CMM_MSK1_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_CMM_MSK2_1", VMC_CMM_MSK2_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_CMM_START_PTR_1", VMC_CMM_START_PTR_1, 0, 0x1ffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_CMM_STOP_PTR_1", VMC_CMM_STOP_PTR_1, 0, 0x1ffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_FCC_CSR_1", VMC_FCC_CSR_1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("VMC_FCC_IFC_1", VMC_FCC_IFC_1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("VMC_FCC_TRC_1", VMC_FCC_TRC_1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("VMC_FCC_TSTCA_1", VMC_FCC_TSTCA_1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("VMC_FCC_TSTCB_1", VMC_FCC_TSTCB_1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("VMC_FUNC_CSR_1", VMC_FUNC_CSR_1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("VMC_PAT_START_CSR_1", VMC_PAT_START_CSR_1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("VMC_PFC_FAIL_COUNT_1", VMC_PFC_FAIL_COUNT_1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("VMC_PFC_FAIL_FLAG_1", VMC_PFC_FAIL_FLAG_1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("VMC_RESUME_CSR_1", VMC_RESUME_CSR_1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("VMC_RESUME_LATENCY_CNT_1", VMC_RESUME_LATENCY_CNT_1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("VMC_RESUME_LATENCY_MEAS_1", VMC_RESUME_LATENCY_MEAS_1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("VMC_RTE_IO_CTRL_1_1", VMC_RTE_IO_CTRL_1_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_VLC_LFSR_1", VMC_VLC_LFSR_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_VMM_CSR_1", VMC_VMM_CSR_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_VMM_DA0_1", VMC_VMM_DA0_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_VMM_DA1_1", VMC_VMM_DA1_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_VMM_DA2_1", VMC_VMM_DA2_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_VMM_DA3_1", VMC_VMM_DA3_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_VMM_DA4_1", VMC_VMM_DA4_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_VMM_DA5_1", VMC_VMM_DA5_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_VMM_DA6_1", VMC_VMM_DA6_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_VMM_ERR_ADDR_1", VMC_VMM_ERR_ADDR_1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("VMC_VMM_EXP0_1", VMC_VMM_EXP0_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_VMM_EXP1_1", VMC_VMM_EXP1_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_VMM_EXP2_1", VMC_VMM_EXP2_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_VMM_EXP3_1", VMC_VMM_EXP3_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_VMM_EXP4_1", VMC_VMM_EXP4_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_VMM_EXP5_1", VMC_VMM_EXP5_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_VMM_EXP6_1", VMC_VMM_EXP6_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_VMM_MEM_ERR_CNT_1", VMC_VMM_MEM_ERR_CNT_1, 0, 0x1ffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_VMM_MSK0_1", VMC_VMM_MSK0_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_VMM_MSK1_1", VMC_VMM_MSK1_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_VMM_MSK2_1", VMC_VMM_MSK2_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_VMM_MSK3_1", VMC_VMM_MSK3_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_VMM_MSK4_1", VMC_VMM_MSK4_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_VMM_MSK5_1", VMC_VMM_MSK5_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_VMM_MSK6_1", VMC_VMM_MSK6_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_VMM_START_PTR_1", VMC_VMM_START_PTR_1, 0, 0x1ffffff));
            myRegs.add(new XDB::RegisterInfo("VMC_VMM_STOP_PTR_1", VMC_VMM_STOP_PTR_1, 0, 0x1ffffff));
        }
#endif // INSTALL_REGTABLE
      } // End DPIN96_VMC_32MEG
      namespace DPIN96_OMNI { 
     // Begin Module OMNIL
        // Definitions for OMNIL_OMNIL::OM_CH_REG_0
        constexpr  XDB::REG_ADDR_TYPE OM_CH_REG_0 = 0x200004;
        constexpr   XDB::REG_MASK_TYPE OM_CH_REG_0_OM_CH_REG = 0x1fff;
        constexpr   int OM_CH_REG_0_OM_CH_REG_OFFSET = 0;
        constexpr   int OM_CH_REG_0_OM_CH_REG_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::OM_PG_STRT_0
        constexpr  XDB::REG_ADDR_TYPE OM_PG_STRT_0 = 0x200008;
        constexpr   XDB::REG_MASK_TYPE OM_PG_STRT_0_OM_PG_STRT = 0x1;
        constexpr   int OM_PG_STRT_0_OM_PG_STRT_OFFSET = 0;
        constexpr   int OM_PG_STRT_0_OM_PG_STRT_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::OM_PG_STOP_0
        constexpr  XDB::REG_ADDR_TYPE OM_PG_STOP_0 = 0x20000c;
        constexpr   XDB::REG_MASK_TYPE OM_PG_STOP_0_OM_PG_STOP = 0x1;
        constexpr   int OM_PG_STOP_0_OM_PG_STOP_OFFSET = 0;
        constexpr   int OM_PG_STOP_0_OM_PG_STOP_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::OM_DUM_0
        constexpr  XDB::REG_ADDR_TYPE OM_DUM_0 = 0x200010;
        constexpr   XDB::REG_MASK_TYPE OM_DUM_0_OM_DUM = 0xffffffff;
        constexpr   int OM_DUM_0_OM_DUM_OFFSET = 0;
        constexpr   int OM_DUM_0_OM_DUM_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::OM_INV_RD_0
        constexpr  XDB::REG_ADDR_TYPE OM_INV_RD_0 = 0x200014;
        constexpr   XDB::REG_MASK_TYPE OM_INV_RD_0_OM_INV_RD = 0x1;
        constexpr   int OM_INV_RD_0_OM_INV_RD_OFFSET = 0;
        constexpr   int OM_INV_RD_0_OM_INV_RD_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CYC_CMP_0
        constexpr  XDB::REG_ADDR_TYPE PG_CYC_CMP_0 = 0x200040;
        constexpr   XDB::REG_MASK_TYPE PG_CYC_CMP_0_PG_CYC_CMP = 0xffffffff;
        constexpr   int PG_CYC_CMP_0_PG_CYC_CMP_OFFSET = 0;
        constexpr   int PG_CYC_CMP_0_PG_CYC_CMP_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CYC_CNTR_0
        constexpr  XDB::REG_ADDR_TYPE PG_CYC_CNTR_0 = 0x200044;
        constexpr   XDB::REG_MASK_TYPE PG_CYC_CNTR_0_PG_CYC_CNTR = 0xffffffff;
        constexpr   int PG_CYC_CNTR_0_PG_CYC_CNTR_OFFSET = 0;
        constexpr   int PG_CYC_CNTR_0_PG_CYC_CNTR_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_FLG_EN0_0
        constexpr  XDB::REG_ADDR_TYPE PG_FLG_EN0_0 = 0x200048;
        constexpr   XDB::REG_MASK_TYPE PG_FLG_EN0_0_PG_FLG_EN0 = 0xffffffff;
        constexpr   int PG_FLG_EN0_0_PG_FLG_EN0_OFFSET = 0;
        constexpr   int PG_FLG_EN0_0_PG_FLG_EN0_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_FLG_EN1_0
        constexpr  XDB::REG_ADDR_TYPE PG_FLG_EN1_0 = 0x20004c;
        constexpr   XDB::REG_MASK_TYPE PG_FLG_EN1_0_PG_FLG_EN1 = 0xff;
        constexpr   int PG_FLG_EN1_0_PG_FLG_EN1_OFFSET = 0;
        constexpr   int PG_FLG_EN1_0_PG_FLG_EN1_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_FLG0_0
        constexpr  XDB::REG_ADDR_TYPE PG_FLG0_0 = 0x200050;
        constexpr   XDB::REG_MASK_TYPE PG_FLG0_0_PG_FLG0 = 0xffffffff;
        constexpr   int PG_FLG0_0_PG_FLG0_OFFSET = 0;
        constexpr   int PG_FLG0_0_PG_FLG0_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_FLG1_0
        constexpr  XDB::REG_ADDR_TYPE PG_FLG1_0 = 0x200054;
        constexpr   XDB::REG_MASK_TYPE PG_FLG1_0_PG_FLG1 = 0xff;
        constexpr   int PG_FLG1_0_PG_FLG1_OFFSET = 0;
        constexpr   int PG_FLG1_0_PG_FLG1_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_LC0_0
        constexpr  XDB::REG_ADDR_TYPE PG_LC0_0 = 0x200060;
        constexpr   XDB::REG_MASK_TYPE PG_LC0_0_PG_LC0 = 0xffffffff;
        constexpr   int PG_LC0_0_PG_LC0_OFFSET = 0;
        constexpr   int PG_LC0_0_PG_LC0_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_LC1_0
        constexpr  XDB::REG_ADDR_TYPE PG_LC1_0 = 0x200064;
        constexpr   XDB::REG_MASK_TYPE PG_LC1_0_PG_LC1 = 0xffffffff;
        constexpr   int PG_LC1_0_PG_LC1_OFFSET = 0;
        constexpr   int PG_LC1_0_PG_LC1_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_LC2_0
        constexpr  XDB::REG_ADDR_TYPE PG_LC2_0 = 0x200068;
        constexpr   XDB::REG_MASK_TYPE PG_LC2_0_PG_LC2 = 0xffffffff;
        constexpr   int PG_LC2_0_PG_LC2_OFFSET = 0;
        constexpr   int PG_LC2_0_PG_LC2_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_LC3_0
        constexpr  XDB::REG_ADDR_TYPE PG_LC3_0 = 0x20006c;
        constexpr   XDB::REG_MASK_TYPE PG_LC3_0_PG_LC3 = 0xffffffff;
        constexpr   int PG_LC3_0_PG_LC3_OFFSET = 0;
        constexpr   int PG_LC3_0_PG_LC3_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_REF_ADD_0
        constexpr  XDB::REG_ADDR_TYPE PG_REF_ADD_0 = 0x200070;
        constexpr   XDB::REG_MASK_TYPE PG_REF_ADD_0_PG_REF_ADD = 0x7ff;
        constexpr   int PG_REF_ADD_0_PG_REF_ADD_OFFSET = 0;
        constexpr   int PG_REF_ADD_0_PG_REF_ADD_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_REF_PRE_0
        constexpr  XDB::REG_ADDR_TYPE PG_REF_PRE_0 = 0x200074;
        constexpr   XDB::REG_MASK_TYPE PG_REF_PRE_0_PG_REF_PRE = 0xffffffff;
        constexpr   int PG_REF_PRE_0_PG_REF_PRE_OFFSET = 0;
        constexpr   int PG_REF_PRE_0_PG_REF_PRE_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_RPT_0
        constexpr  XDB::REG_ADDR_TYPE PG_RPT_0 = 0x200078;
        constexpr   XDB::REG_MASK_TYPE PG_RPT_0_PG_RPT = 0xffffffff;
        constexpr   int PG_RPT_0_PG_RPT_OFFSET = 0;
        constexpr   int PG_RPT_0_PG_RPT_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_URAM_ADD_0
        constexpr  XDB::REG_ADDR_TYPE PG_URAM_ADD_0 = 0x20007c;
        constexpr   XDB::REG_MASK_TYPE PG_URAM_ADD_0_PG_URAM_ADD = 0x7ff;
        constexpr   int PG_URAM_ADD_0_PG_URAM_ADD_OFFSET = 0;
        constexpr   int PG_URAM_ADD_0_PG_URAM_ADD_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CYC_MOD_0
        constexpr  XDB::REG_ADDR_TYPE PG_CYC_MOD_0 = 0x200080;
        constexpr   XDB::REG_MASK_TYPE PG_CYC_MOD_0_PG_CYC_MOD = 0x1;
        constexpr   int PG_CYC_MOD_0_PG_CYC_MOD_OFFSET = 0;
        constexpr   int PG_CYC_MOD_0_PG_CYC_MOD_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_REF_MOD_0
        constexpr  XDB::REG_ADDR_TYPE PG_REF_MOD_0 = 0x200084;
        constexpr   XDB::REG_MASK_TYPE PG_REF_MOD_0_PG_REF_MOD = 0x1;
        constexpr   int PG_REF_MOD_0_PG_REF_MOD_OFFSET = 0;
        constexpr   int PG_REF_MOD_0_PG_REF_MOD_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CYC_CMP_STOP_EN_0
        constexpr  XDB::REG_ADDR_TYPE PG_CYC_CMP_STOP_EN_0 = 0x200088;
        constexpr   XDB::REG_MASK_TYPE PG_CYC_CMP_STOP_EN_0_PG_CYC_CMP_STOP_EN = 0x1;
        constexpr   int PG_CYC_CMP_STOP_EN_0_PG_CYC_CMP_STOP_EN_OFFSET = 0;
        constexpr   int PG_CYC_CMP_STOP_EN_0_PG_CYC_CMP_STOP_EN_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::TG_STRT_PER_0
        constexpr  XDB::REG_ADDR_TYPE TG_STRT_PER_0 = 0x20008c;
        constexpr   XDB::REG_MASK_TYPE TG_STRT_PER_0_TG_STRT_PER = 0x1;
        constexpr   int TG_STRT_PER_0_TG_STRT_PER_OFFSET = 0;
        constexpr   int TG_STRT_PER_0_TG_STRT_PER_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::TG_FRC_DFLT_PER_0
        constexpr  XDB::REG_ADDR_TYPE TG_FRC_DFLT_PER_0 = 0x200090;
        constexpr   XDB::REG_MASK_TYPE TG_FRC_DFLT_PER_0_TG_FRC_DFLT_PER = 0x1;
        constexpr   int TG_FRC_DFLT_PER_0_TG_FRC_DFLT_PER_OFFSET = 0;
        constexpr   int TG_FRC_DFLT_PER_0_TG_FRC_DFLT_PER_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::TG_DFLT_PER_VAL_0
        constexpr  XDB::REG_ADDR_TYPE TG_DFLT_PER_VAL_0 = 0x200094;
        constexpr   XDB::REG_MASK_TYPE TG_DFLT_PER_VAL_0_TG_DFLT_PER_VAL = 0xffffff;
        constexpr   int TG_DFLT_PER_VAL_0_TG_DFLT_PER_VAL_OFFSET = 0;
        constexpr   int TG_DFLT_PER_VAL_0_TG_DFLT_PER_VAL_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::TG_SCF_CMP_0
        constexpr  XDB::REG_ADDR_TYPE TG_SCF_CMP_0 = 0x200098;
        constexpr   XDB::REG_MASK_TYPE TG_SCF_CMP_0_TG_SCF_CMP = 0x7fff;
        constexpr   int TG_SCF_CMP_0_TG_SCF_CMP_OFFSET = 0;
        constexpr   int TG_SCF_CMP_0_TG_SCF_CMP_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_CMP_AX_0
        constexpr  XDB::REG_ADDR_TYPE PG_CG_CMP_AX_0 = 0x200100;
        constexpr   XDB::REG_MASK_TYPE PG_CG_CMP_AX_0_PG_CG_CMP_AX = 0xffff;
        constexpr   int PG_CG_CMP_AX_0_PG_CG_CMP_AX_OFFSET = 0;
        constexpr   int PG_CG_CMP_AX_0_PG_CG_CMP_AX_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_CMP_AY_0
        constexpr  XDB::REG_ADDR_TYPE PG_CG_CMP_AY_0 = 0x200104;
        constexpr   XDB::REG_MASK_TYPE PG_CG_CMP_AY_0_PG_CG_CMP_AY = 0xffff;
        constexpr   int PG_CG_CMP_AY_0_PG_CG_CMP_AY_OFFSET = 0;
        constexpr   int PG_CG_CMP_AY_0_PG_CG_CMP_AY_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_CMP_AZ_0
        constexpr  XDB::REG_ADDR_TYPE PG_CG_CMP_AZ_0 = 0x200108;
        constexpr   XDB::REG_MASK_TYPE PG_CG_CMP_AZ_0_PG_CG_CMP_AZ = 0xff;
        constexpr   int PG_CG_CMP_AZ_0_PG_CG_CMP_AZ_OFFSET = 0;
        constexpr   int PG_CG_CMP_AZ_0_PG_CG_CMP_AZ_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_CMP_BX_0
        constexpr  XDB::REG_ADDR_TYPE PG_CG_CMP_BX_0 = 0x20010c;
        constexpr   XDB::REG_MASK_TYPE PG_CG_CMP_BX_0_PG_CG_CMP_BX = 0xffff;
        constexpr   int PG_CG_CMP_BX_0_PG_CG_CMP_BX_OFFSET = 0;
        constexpr   int PG_CG_CMP_BX_0_PG_CG_CMP_BX_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_CMP_BY_0
        constexpr  XDB::REG_ADDR_TYPE PG_CG_CMP_BY_0 = 0x200110;
        constexpr   XDB::REG_MASK_TYPE PG_CG_CMP_BY_0_PG_CG_CMP_BY = 0xffff;
        constexpr   int PG_CG_CMP_BY_0_PG_CG_CMP_BY_OFFSET = 0;
        constexpr   int PG_CG_CMP_BY_0_PG_CG_CMP_BY_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_CMP_BZ_0
        constexpr  XDB::REG_ADDR_TYPE PG_CG_CMP_BZ_0 = 0x200114;
        constexpr   XDB::REG_MASK_TYPE PG_CG_CMP_BZ_0_PG_CG_CMP_BZ = 0xff;
        constexpr   int PG_CG_CMP_BZ_0_PG_CG_CMP_BZ_OFFSET = 0;
        constexpr   int PG_CG_CMP_BZ_0_PG_CG_CMP_BZ_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_CMP_CX_0
        constexpr  XDB::REG_ADDR_TYPE PG_CG_CMP_CX_0 = 0x200118;
        constexpr   XDB::REG_MASK_TYPE PG_CG_CMP_CX_0_PG_CG_CMP_CX = 0xffff;
        constexpr   int PG_CG_CMP_CX_0_PG_CG_CMP_CX_OFFSET = 0;
        constexpr   int PG_CG_CMP_CX_0_PG_CG_CMP_CX_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_CMP_CY_0
        constexpr  XDB::REG_ADDR_TYPE PG_CG_CMP_CY_0 = 0x20011c;
        constexpr   XDB::REG_MASK_TYPE PG_CG_CMP_CY_0_PG_CG_CMP_CY = 0xffff;
        constexpr   int PG_CG_CMP_CY_0_PG_CG_CMP_CY_OFFSET = 0;
        constexpr   int PG_CG_CMP_CY_0_PG_CG_CMP_CY_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_CMP_CZ_0
        constexpr  XDB::REG_ADDR_TYPE PG_CG_CMP_CZ_0 = 0x200120;
        constexpr   XDB::REG_MASK_TYPE PG_CG_CMP_CZ_0_PG_CG_CMP_CZ = 0xff;
        constexpr   int PG_CG_CMP_CZ_0_PG_CG_CMP_CZ_OFFSET = 0;
        constexpr   int PG_CG_CMP_CZ_0_PG_CG_CMP_CZ_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_CMP_DX_0
        constexpr  XDB::REG_ADDR_TYPE PG_CG_CMP_DX_0 = 0x200124;
        constexpr   XDB::REG_MASK_TYPE PG_CG_CMP_DX_0_PG_CG_CMP_DX = 0xffff;
        constexpr   int PG_CG_CMP_DX_0_PG_CG_CMP_DX_OFFSET = 0;
        constexpr   int PG_CG_CMP_DX_0_PG_CG_CMP_DX_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_CMP_DY_0
        constexpr  XDB::REG_ADDR_TYPE PG_CG_CMP_DY_0 = 0x200128;
        constexpr   XDB::REG_MASK_TYPE PG_CG_CMP_DY_0_PG_CG_CMP_DY = 0xffff;
        constexpr   int PG_CG_CMP_DY_0_PG_CG_CMP_DY_OFFSET = 0;
        constexpr   int PG_CG_CMP_DY_0_PG_CG_CMP_DY_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_CMP_DZ_0
        constexpr  XDB::REG_ADDR_TYPE PG_CG_CMP_DZ_0 = 0x20012c;
        constexpr   XDB::REG_MASK_TYPE PG_CG_CMP_DZ_0_PG_CG_CMP_DZ = 0xff;
        constexpr   int PG_CG_CMP_DZ_0_PG_CG_CMP_DZ_OFFSET = 0;
        constexpr   int PG_CG_CMP_DZ_0_PG_CG_CMP_DZ_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_CMP_EX_0
        constexpr  XDB::REG_ADDR_TYPE PG_CG_CMP_EX_0 = 0x200130;
        constexpr   XDB::REG_MASK_TYPE PG_CG_CMP_EX_0_PG_CG_CMP_EX = 0xffff;
        constexpr   int PG_CG_CMP_EX_0_PG_CG_CMP_EX_OFFSET = 0;
        constexpr   int PG_CG_CMP_EX_0_PG_CG_CMP_EX_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_CMP_EY_0
        constexpr  XDB::REG_ADDR_TYPE PG_CG_CMP_EY_0 = 0x200134;
        constexpr   XDB::REG_MASK_TYPE PG_CG_CMP_EY_0_PG_CG_CMP_EY = 0xffff;
        constexpr   int PG_CG_CMP_EY_0_PG_CG_CMP_EY_OFFSET = 0;
        constexpr   int PG_CG_CMP_EY_0_PG_CG_CMP_EY_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_CMP_EZ_0
        constexpr  XDB::REG_ADDR_TYPE PG_CG_CMP_EZ_0 = 0x200138;
        constexpr   XDB::REG_MASK_TYPE PG_CG_CMP_EZ_0_PG_CG_CMP_EZ = 0xff;
        constexpr   int PG_CG_CMP_EZ_0_PG_CG_CMP_EZ_OFFSET = 0;
        constexpr   int PG_CG_CMP_EZ_0_PG_CG_CMP_EZ_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_CMP_FX_0
        constexpr  XDB::REG_ADDR_TYPE PG_CG_CMP_FX_0 = 0x20013c;
        constexpr   XDB::REG_MASK_TYPE PG_CG_CMP_FX_0_PG_CG_CMP_FX = 0xffff;
        constexpr   int PG_CG_CMP_FX_0_PG_CG_CMP_FX_OFFSET = 0;
        constexpr   int PG_CG_CMP_FX_0_PG_CG_CMP_FX_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_CMP_FY_0
        constexpr  XDB::REG_ADDR_TYPE PG_CG_CMP_FY_0 = 0x200140;
        constexpr   XDB::REG_MASK_TYPE PG_CG_CMP_FY_0_PG_CG_CMP_FY = 0xffff;
        constexpr   int PG_CG_CMP_FY_0_PG_CG_CMP_FY_OFFSET = 0;
        constexpr   int PG_CG_CMP_FY_0_PG_CG_CMP_FY_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_CMP_FZ_0
        constexpr  XDB::REG_ADDR_TYPE PG_CG_CMP_FZ_0 = 0x200144;
        constexpr   XDB::REG_MASK_TYPE PG_CG_CMP_FZ_0_PG_CG_CMP_FZ = 0xff;
        constexpr   int PG_CG_CMP_FZ_0_PG_CG_CMP_FZ_OFFSET = 0;
        constexpr   int PG_CG_CMP_FZ_0_PG_CG_CMP_FZ_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_EN_AX_0
        constexpr  XDB::REG_ADDR_TYPE PG_CG_EN_AX_0 = 0x200180;
        constexpr   XDB::REG_MASK_TYPE PG_CG_EN_AX_0_PG_CG_EN_AX = 0xffff;
        constexpr   int PG_CG_EN_AX_0_PG_CG_EN_AX_OFFSET = 0;
        constexpr   int PG_CG_EN_AX_0_PG_CG_EN_AX_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_EN_AY_0
        constexpr  XDB::REG_ADDR_TYPE PG_CG_EN_AY_0 = 0x200184;
        constexpr   XDB::REG_MASK_TYPE PG_CG_EN_AY_0_PG_CG_EN_AY = 0xffff;
        constexpr   int PG_CG_EN_AY_0_PG_CG_EN_AY_OFFSET = 0;
        constexpr   int PG_CG_EN_AY_0_PG_CG_EN_AY_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_EN_AZ_0
        constexpr  XDB::REG_ADDR_TYPE PG_CG_EN_AZ_0 = 0x200188;
        constexpr   XDB::REG_MASK_TYPE PG_CG_EN_AZ_0_PG_CG_EN_AZ = 0xff;
        constexpr   int PG_CG_EN_AZ_0_PG_CG_EN_AZ_OFFSET = 0;
        constexpr   int PG_CG_EN_AZ_0_PG_CG_EN_AZ_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_EN_BX_0
        constexpr  XDB::REG_ADDR_TYPE PG_CG_EN_BX_0 = 0x20018c;
        constexpr   XDB::REG_MASK_TYPE PG_CG_EN_BX_0_PG_CG_EN_BX = 0xffff;
        constexpr   int PG_CG_EN_BX_0_PG_CG_EN_BX_OFFSET = 0;
        constexpr   int PG_CG_EN_BX_0_PG_CG_EN_BX_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_EN_BY_0
        constexpr  XDB::REG_ADDR_TYPE PG_CG_EN_BY_0 = 0x200190;
        constexpr   XDB::REG_MASK_TYPE PG_CG_EN_BY_0_PG_CG_EN_BY = 0xffff;
        constexpr   int PG_CG_EN_BY_0_PG_CG_EN_BY_OFFSET = 0;
        constexpr   int PG_CG_EN_BY_0_PG_CG_EN_BY_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_EN_BZ_0
        constexpr  XDB::REG_ADDR_TYPE PG_CG_EN_BZ_0 = 0x200194;
        constexpr   XDB::REG_MASK_TYPE PG_CG_EN_BZ_0_PG_CG_EN_BZ = 0xff;
        constexpr   int PG_CG_EN_BZ_0_PG_CG_EN_BZ_OFFSET = 0;
        constexpr   int PG_CG_EN_BZ_0_PG_CG_EN_BZ_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_EN_CX_0
        constexpr  XDB::REG_ADDR_TYPE PG_CG_EN_CX_0 = 0x200198;
        constexpr   XDB::REG_MASK_TYPE PG_CG_EN_CX_0_PG_CG_EN_CX = 0xffff;
        constexpr   int PG_CG_EN_CX_0_PG_CG_EN_CX_OFFSET = 0;
        constexpr   int PG_CG_EN_CX_0_PG_CG_EN_CX_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_EN_CY_0
        constexpr  XDB::REG_ADDR_TYPE PG_CG_EN_CY_0 = 0x20019c;
        constexpr   XDB::REG_MASK_TYPE PG_CG_EN_CY_0_PG_CG_EN_CY = 0xffff;
        constexpr   int PG_CG_EN_CY_0_PG_CG_EN_CY_OFFSET = 0;
        constexpr   int PG_CG_EN_CY_0_PG_CG_EN_CY_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_EN_CZ_0
        constexpr  XDB::REG_ADDR_TYPE PG_CG_EN_CZ_0 = 0x2001a0;
        constexpr   XDB::REG_MASK_TYPE PG_CG_EN_CZ_0_PG_CG_EN_CZ = 0xff;
        constexpr   int PG_CG_EN_CZ_0_PG_CG_EN_CZ_OFFSET = 0;
        constexpr   int PG_CG_EN_CZ_0_PG_CG_EN_CZ_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_EN_DX_0
        constexpr  XDB::REG_ADDR_TYPE PG_CG_EN_DX_0 = 0x2001a4;
        constexpr   XDB::REG_MASK_TYPE PG_CG_EN_DX_0_PG_CG_EN_DX = 0xffff;
        constexpr   int PG_CG_EN_DX_0_PG_CG_EN_DX_OFFSET = 0;
        constexpr   int PG_CG_EN_DX_0_PG_CG_EN_DX_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_EN_DY_0
        constexpr  XDB::REG_ADDR_TYPE PG_CG_EN_DY_0 = 0x2001a8;
        constexpr   XDB::REG_MASK_TYPE PG_CG_EN_DY_0_PG_CG_EN_DY = 0xffff;
        constexpr   int PG_CG_EN_DY_0_PG_CG_EN_DY_OFFSET = 0;
        constexpr   int PG_CG_EN_DY_0_PG_CG_EN_DY_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_EN_DZ_0
        constexpr  XDB::REG_ADDR_TYPE PG_CG_EN_DZ_0 = 0x2001ac;
        constexpr   XDB::REG_MASK_TYPE PG_CG_EN_DZ_0_PG_CG_EN_DZ = 0xff;
        constexpr   int PG_CG_EN_DZ_0_PG_CG_EN_DZ_OFFSET = 0;
        constexpr   int PG_CG_EN_DZ_0_PG_CG_EN_DZ_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_EN_EX_0
        constexpr  XDB::REG_ADDR_TYPE PG_CG_EN_EX_0 = 0x2001b0;
        constexpr   XDB::REG_MASK_TYPE PG_CG_EN_EX_0_PG_CG_EN_EX = 0xffff;
        constexpr   int PG_CG_EN_EX_0_PG_CG_EN_EX_OFFSET = 0;
        constexpr   int PG_CG_EN_EX_0_PG_CG_EN_EX_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_EN_EY_0
        constexpr  XDB::REG_ADDR_TYPE PG_CG_EN_EY_0 = 0x2001b4;
        constexpr   XDB::REG_MASK_TYPE PG_CG_EN_EY_0_PG_CG_EN_EY = 0xffff;
        constexpr   int PG_CG_EN_EY_0_PG_CG_EN_EY_OFFSET = 0;
        constexpr   int PG_CG_EN_EY_0_PG_CG_EN_EY_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_EN_EZ_0
        constexpr  XDB::REG_ADDR_TYPE PG_CG_EN_EZ_0 = 0x2001b8;
        constexpr   XDB::REG_MASK_TYPE PG_CG_EN_EZ_0_PG_CG_EN_EZ = 0xff;
        constexpr   int PG_CG_EN_EZ_0_PG_CG_EN_EZ_OFFSET = 0;
        constexpr   int PG_CG_EN_EZ_0_PG_CG_EN_EZ_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_EN_FX_0
        constexpr  XDB::REG_ADDR_TYPE PG_CG_EN_FX_0 = 0x2001bc;
        constexpr   XDB::REG_MASK_TYPE PG_CG_EN_FX_0_PG_CG_EN_FX = 0xffff;
        constexpr   int PG_CG_EN_FX_0_PG_CG_EN_FX_OFFSET = 0;
        constexpr   int PG_CG_EN_FX_0_PG_CG_EN_FX_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_EN_FY_0
        constexpr  XDB::REG_ADDR_TYPE PG_CG_EN_FY_0 = 0x2001c0;
        constexpr   XDB::REG_MASK_TYPE PG_CG_EN_FY_0_PG_CG_EN_FY = 0xffff;
        constexpr   int PG_CG_EN_FY_0_PG_CG_EN_FY_OFFSET = 0;
        constexpr   int PG_CG_EN_FY_0_PG_CG_EN_FY_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_EN_FZ_0
        constexpr  XDB::REG_ADDR_TYPE PG_CG_EN_FZ_0 = 0x2001c4;
        constexpr   XDB::REG_MASK_TYPE PG_CG_EN_FZ_0_PG_CG_EN_FZ = 0xff;
        constexpr   int PG_CG_EN_FZ_0_PG_CG_EN_FZ_OFFSET = 0;
        constexpr   int PG_CG_EN_FZ_0_PG_CG_EN_FZ_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_IDX_AX_0
        constexpr  XDB::REG_ADDR_TYPE PG_CG_IDX_AX_0 = 0x200200;
        constexpr   XDB::REG_MASK_TYPE PG_CG_IDX_AX_0_PG_CG_IDX_AX = 0xf;
        constexpr   int PG_CG_IDX_AX_0_PG_CG_IDX_AX_OFFSET = 0;
        constexpr   int PG_CG_IDX_AX_0_PG_CG_IDX_AX_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_IDX_AY_0
        constexpr  XDB::REG_ADDR_TYPE PG_CG_IDX_AY_0 = 0x200204;
        constexpr   XDB::REG_MASK_TYPE PG_CG_IDX_AY_0_PG_CG_IDX_AY = 0xf;
        constexpr   int PG_CG_IDX_AY_0_PG_CG_IDX_AY_OFFSET = 0;
        constexpr   int PG_CG_IDX_AY_0_PG_CG_IDX_AY_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_IDX_AZ_0
        constexpr  XDB::REG_ADDR_TYPE PG_CG_IDX_AZ_0 = 0x200208;
        constexpr   XDB::REG_MASK_TYPE PG_CG_IDX_AZ_0_PG_CG_IDX_AZ = 0xf;
        constexpr   int PG_CG_IDX_AZ_0_PG_CG_IDX_AZ_OFFSET = 0;
        constexpr   int PG_CG_IDX_AZ_0_PG_CG_IDX_AZ_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_IDX_BX_0
        constexpr  XDB::REG_ADDR_TYPE PG_CG_IDX_BX_0 = 0x20020c;
        constexpr   XDB::REG_MASK_TYPE PG_CG_IDX_BX_0_PG_CG_IDX_BX = 0xf;
        constexpr   int PG_CG_IDX_BX_0_PG_CG_IDX_BX_OFFSET = 0;
        constexpr   int PG_CG_IDX_BX_0_PG_CG_IDX_BX_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_IDX_BY_0
        constexpr  XDB::REG_ADDR_TYPE PG_CG_IDX_BY_0 = 0x200210;
        constexpr   XDB::REG_MASK_TYPE PG_CG_IDX_BY_0_PG_CG_IDX_BY = 0xf;
        constexpr   int PG_CG_IDX_BY_0_PG_CG_IDX_BY_OFFSET = 0;
        constexpr   int PG_CG_IDX_BY_0_PG_CG_IDX_BY_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_IDX_BZ_0
        constexpr  XDB::REG_ADDR_TYPE PG_CG_IDX_BZ_0 = 0x200214;
        constexpr   XDB::REG_MASK_TYPE PG_CG_IDX_BZ_0_PG_CG_IDX_BZ = 0xf;
        constexpr   int PG_CG_IDX_BZ_0_PG_CG_IDX_BZ_OFFSET = 0;
        constexpr   int PG_CG_IDX_BZ_0_PG_CG_IDX_BZ_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_IDX_CX_0
        constexpr  XDB::REG_ADDR_TYPE PG_CG_IDX_CX_0 = 0x200218;
        constexpr   XDB::REG_MASK_TYPE PG_CG_IDX_CX_0_PG_CG_IDX_CX = 0xf;
        constexpr   int PG_CG_IDX_CX_0_PG_CG_IDX_CX_OFFSET = 0;
        constexpr   int PG_CG_IDX_CX_0_PG_CG_IDX_CX_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_IDX_CY_0
        constexpr  XDB::REG_ADDR_TYPE PG_CG_IDX_CY_0 = 0x20021c;
        constexpr   XDB::REG_MASK_TYPE PG_CG_IDX_CY_0_PG_CG_IDX_CY = 0xf;
        constexpr   int PG_CG_IDX_CY_0_PG_CG_IDX_CY_OFFSET = 0;
        constexpr   int PG_CG_IDX_CY_0_PG_CG_IDX_CY_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_IDX_CZ_0
        constexpr  XDB::REG_ADDR_TYPE PG_CG_IDX_CZ_0 = 0x200220;
        constexpr   XDB::REG_MASK_TYPE PG_CG_IDX_CZ_0_PG_CG_IDX_CZ = 0xf;
        constexpr   int PG_CG_IDX_CZ_0_PG_CG_IDX_CZ_OFFSET = 0;
        constexpr   int PG_CG_IDX_CZ_0_PG_CG_IDX_CZ_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_IDX_DX_0
        constexpr  XDB::REG_ADDR_TYPE PG_CG_IDX_DX_0 = 0x200224;
        constexpr   XDB::REG_MASK_TYPE PG_CG_IDX_DX_0_PG_CG_IDX_DX = 0xf;
        constexpr   int PG_CG_IDX_DX_0_PG_CG_IDX_DX_OFFSET = 0;
        constexpr   int PG_CG_IDX_DX_0_PG_CG_IDX_DX_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_IDX_DY_0
        constexpr  XDB::REG_ADDR_TYPE PG_CG_IDX_DY_0 = 0x200228;
        constexpr   XDB::REG_MASK_TYPE PG_CG_IDX_DY_0_PG_CG_IDX_DY = 0xf;
        constexpr   int PG_CG_IDX_DY_0_PG_CG_IDX_DY_OFFSET = 0;
        constexpr   int PG_CG_IDX_DY_0_PG_CG_IDX_DY_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_IDX_DZ_0
        constexpr  XDB::REG_ADDR_TYPE PG_CG_IDX_DZ_0 = 0x20022c;
        constexpr   XDB::REG_MASK_TYPE PG_CG_IDX_DZ_0_PG_CG_IDX_DZ = 0xf;
        constexpr   int PG_CG_IDX_DZ_0_PG_CG_IDX_DZ_OFFSET = 0;
        constexpr   int PG_CG_IDX_DZ_0_PG_CG_IDX_DZ_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_IDX_EX_0
        constexpr  XDB::REG_ADDR_TYPE PG_CG_IDX_EX_0 = 0x200230;
        constexpr   XDB::REG_MASK_TYPE PG_CG_IDX_EX_0_PG_CG_IDX_EX = 0xf;
        constexpr   int PG_CG_IDX_EX_0_PG_CG_IDX_EX_OFFSET = 0;
        constexpr   int PG_CG_IDX_EX_0_PG_CG_IDX_EX_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_IDX_EY_0
        constexpr  XDB::REG_ADDR_TYPE PG_CG_IDX_EY_0 = 0x200234;
        constexpr   XDB::REG_MASK_TYPE PG_CG_IDX_EY_0_PG_CG_IDX_EY = 0xf;
        constexpr   int PG_CG_IDX_EY_0_PG_CG_IDX_EY_OFFSET = 0;
        constexpr   int PG_CG_IDX_EY_0_PG_CG_IDX_EY_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_IDX_EZ_0
        constexpr  XDB::REG_ADDR_TYPE PG_CG_IDX_EZ_0 = 0x200238;
        constexpr   XDB::REG_MASK_TYPE PG_CG_IDX_EZ_0_PG_CG_IDX_EZ = 0xf;
        constexpr   int PG_CG_IDX_EZ_0_PG_CG_IDX_EZ_OFFSET = 0;
        constexpr   int PG_CG_IDX_EZ_0_PG_CG_IDX_EZ_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_IDX_FX_0
        constexpr  XDB::REG_ADDR_TYPE PG_CG_IDX_FX_0 = 0x20023c;
        constexpr   XDB::REG_MASK_TYPE PG_CG_IDX_FX_0_PG_CG_IDX_FX = 0xf;
        constexpr   int PG_CG_IDX_FX_0_PG_CG_IDX_FX_OFFSET = 0;
        constexpr   int PG_CG_IDX_FX_0_PG_CG_IDX_FX_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_IDX_FY_0
        constexpr  XDB::REG_ADDR_TYPE PG_CG_IDX_FY_0 = 0x200240;
        constexpr   XDB::REG_MASK_TYPE PG_CG_IDX_FY_0_PG_CG_IDX_FY = 0xf;
        constexpr   int PG_CG_IDX_FY_0_PG_CG_IDX_FY_OFFSET = 0;
        constexpr   int PG_CG_IDX_FY_0_PG_CG_IDX_FY_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_IDX_FZ_0
        constexpr  XDB::REG_ADDR_TYPE PG_CG_IDX_FZ_0 = 0x200244;
        constexpr   XDB::REG_MASK_TYPE PG_CG_IDX_FZ_0_PG_CG_IDX_FZ = 0xf;
        constexpr   int PG_CG_IDX_FZ_0_PG_CG_IDX_FZ_OFFSET = 0;
        constexpr   int PG_CG_IDX_FZ_0_PG_CG_IDX_FZ_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_PRE_AX_0
        constexpr  XDB::REG_ADDR_TYPE PG_CG_PRE_AX_0 = 0x200280;
        constexpr   XDB::REG_MASK_TYPE PG_CG_PRE_AX_0_PG_CG_PRE_AX = 0xffff;
        constexpr   int PG_CG_PRE_AX_0_PG_CG_PRE_AX_OFFSET = 0;
        constexpr   int PG_CG_PRE_AX_0_PG_CG_PRE_AX_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_PRE_AY_0
        constexpr  XDB::REG_ADDR_TYPE PG_CG_PRE_AY_0 = 0x200284;
        constexpr   XDB::REG_MASK_TYPE PG_CG_PRE_AY_0_PG_CG_PRE_AY = 0xffff;
        constexpr   int PG_CG_PRE_AY_0_PG_CG_PRE_AY_OFFSET = 0;
        constexpr   int PG_CG_PRE_AY_0_PG_CG_PRE_AY_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_PRE_AZ_0
        constexpr  XDB::REG_ADDR_TYPE PG_CG_PRE_AZ_0 = 0x200288;
        constexpr   XDB::REG_MASK_TYPE PG_CG_PRE_AZ_0_PG_CG_PRE_AZ = 0xff;
        constexpr   int PG_CG_PRE_AZ_0_PG_CG_PRE_AZ_OFFSET = 0;
        constexpr   int PG_CG_PRE_AZ_0_PG_CG_PRE_AZ_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_PRE_BX_0
        constexpr  XDB::REG_ADDR_TYPE PG_CG_PRE_BX_0 = 0x20028c;
        constexpr   XDB::REG_MASK_TYPE PG_CG_PRE_BX_0_PG_CG_PRE_BX = 0xffff;
        constexpr   int PG_CG_PRE_BX_0_PG_CG_PRE_BX_OFFSET = 0;
        constexpr   int PG_CG_PRE_BX_0_PG_CG_PRE_BX_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_PRE_BY_0
        constexpr  XDB::REG_ADDR_TYPE PG_CG_PRE_BY_0 = 0x200290;
        constexpr   XDB::REG_MASK_TYPE PG_CG_PRE_BY_0_PG_CG_PRE_BY = 0xffff;
        constexpr   int PG_CG_PRE_BY_0_PG_CG_PRE_BY_OFFSET = 0;
        constexpr   int PG_CG_PRE_BY_0_PG_CG_PRE_BY_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_PRE_BZ_0
        constexpr  XDB::REG_ADDR_TYPE PG_CG_PRE_BZ_0 = 0x200294;
        constexpr   XDB::REG_MASK_TYPE PG_CG_PRE_BZ_0_PG_CG_PRE_BZ = 0xff;
        constexpr   int PG_CG_PRE_BZ_0_PG_CG_PRE_BZ_OFFSET = 0;
        constexpr   int PG_CG_PRE_BZ_0_PG_CG_PRE_BZ_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_PRE_CX_0
        constexpr  XDB::REG_ADDR_TYPE PG_CG_PRE_CX_0 = 0x200298;
        constexpr   XDB::REG_MASK_TYPE PG_CG_PRE_CX_0_PG_CG_PRE_CX = 0xffff;
        constexpr   int PG_CG_PRE_CX_0_PG_CG_PRE_CX_OFFSET = 0;
        constexpr   int PG_CG_PRE_CX_0_PG_CG_PRE_CX_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_PRE_CY_0
        constexpr  XDB::REG_ADDR_TYPE PG_CG_PRE_CY_0 = 0x20029c;
        constexpr   XDB::REG_MASK_TYPE PG_CG_PRE_CY_0_PG_CG_PRE_CY = 0xffff;
        constexpr   int PG_CG_PRE_CY_0_PG_CG_PRE_CY_OFFSET = 0;
        constexpr   int PG_CG_PRE_CY_0_PG_CG_PRE_CY_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_PRE_CZ_0
        constexpr  XDB::REG_ADDR_TYPE PG_CG_PRE_CZ_0 = 0x2002a0;
        constexpr   XDB::REG_MASK_TYPE PG_CG_PRE_CZ_0_PG_CG_PRE_CZ = 0xff;
        constexpr   int PG_CG_PRE_CZ_0_PG_CG_PRE_CZ_OFFSET = 0;
        constexpr   int PG_CG_PRE_CZ_0_PG_CG_PRE_CZ_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_PRE_DX_0
        constexpr  XDB::REG_ADDR_TYPE PG_CG_PRE_DX_0 = 0x2002a4;
        constexpr   XDB::REG_MASK_TYPE PG_CG_PRE_DX_0_PG_CG_PRE_DX = 0xffff;
        constexpr   int PG_CG_PRE_DX_0_PG_CG_PRE_DX_OFFSET = 0;
        constexpr   int PG_CG_PRE_DX_0_PG_CG_PRE_DX_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_PRE_DY_0
        constexpr  XDB::REG_ADDR_TYPE PG_CG_PRE_DY_0 = 0x2002a8;
        constexpr   XDB::REG_MASK_TYPE PG_CG_PRE_DY_0_PG_CG_PRE_DY = 0xffff;
        constexpr   int PG_CG_PRE_DY_0_PG_CG_PRE_DY_OFFSET = 0;
        constexpr   int PG_CG_PRE_DY_0_PG_CG_PRE_DY_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_PRE_DZ_0
        constexpr  XDB::REG_ADDR_TYPE PG_CG_PRE_DZ_0 = 0x2002ac;
        constexpr   XDB::REG_MASK_TYPE PG_CG_PRE_DZ_0_PG_CG_PRE_DZ = 0xff;
        constexpr   int PG_CG_PRE_DZ_0_PG_CG_PRE_DZ_OFFSET = 0;
        constexpr   int PG_CG_PRE_DZ_0_PG_CG_PRE_DZ_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_PRE_EX_0
        constexpr  XDB::REG_ADDR_TYPE PG_CG_PRE_EX_0 = 0x2002b0;
        constexpr   XDB::REG_MASK_TYPE PG_CG_PRE_EX_0_PG_CG_PRE_EX = 0xffff;
        constexpr   int PG_CG_PRE_EX_0_PG_CG_PRE_EX_OFFSET = 0;
        constexpr   int PG_CG_PRE_EX_0_PG_CG_PRE_EX_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_PRE_EY_0
        constexpr  XDB::REG_ADDR_TYPE PG_CG_PRE_EY_0 = 0x2002b4;
        constexpr   XDB::REG_MASK_TYPE PG_CG_PRE_EY_0_PG_CG_PRE_EY = 0xffff;
        constexpr   int PG_CG_PRE_EY_0_PG_CG_PRE_EY_OFFSET = 0;
        constexpr   int PG_CG_PRE_EY_0_PG_CG_PRE_EY_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_PRE_EZ_0
        constexpr  XDB::REG_ADDR_TYPE PG_CG_PRE_EZ_0 = 0x2002b8;
        constexpr   XDB::REG_MASK_TYPE PG_CG_PRE_EZ_0_PG_CG_PRE_EZ = 0xff;
        constexpr   int PG_CG_PRE_EZ_0_PG_CG_PRE_EZ_OFFSET = 0;
        constexpr   int PG_CG_PRE_EZ_0_PG_CG_PRE_EZ_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_PRE_FX_0
        constexpr  XDB::REG_ADDR_TYPE PG_CG_PRE_FX_0 = 0x2002bc;
        constexpr   XDB::REG_MASK_TYPE PG_CG_PRE_FX_0_PG_CG_PRE_FX = 0xffff;
        constexpr   int PG_CG_PRE_FX_0_PG_CG_PRE_FX_OFFSET = 0;
        constexpr   int PG_CG_PRE_FX_0_PG_CG_PRE_FX_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_PRE_FY_0
        constexpr  XDB::REG_ADDR_TYPE PG_CG_PRE_FY_0 = 0x2002c0;
        constexpr   XDB::REG_MASK_TYPE PG_CG_PRE_FY_0_PG_CG_PRE_FY = 0xffff;
        constexpr   int PG_CG_PRE_FY_0_PG_CG_PRE_FY_OFFSET = 0;
        constexpr   int PG_CG_PRE_FY_0_PG_CG_PRE_FY_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_PRE_FZ_0
        constexpr  XDB::REG_ADDR_TYPE PG_CG_PRE_FZ_0 = 0x2002c4;
        constexpr   XDB::REG_MASK_TYPE PG_CG_PRE_FZ_0_PG_CG_PRE_FZ = 0xff;
        constexpr   int PG_CG_PRE_FZ_0_PG_CG_PRE_FZ_OFFSET = 0;
        constexpr   int PG_CG_PRE_FZ_0_PG_CG_PRE_FZ_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_AX_0
        constexpr  XDB::REG_ADDR_TYPE PG_CG_AX_0 = 0x200300;
        constexpr   XDB::REG_MASK_TYPE PG_CG_AX_0_PG_CG_AX = 0xffff;
        constexpr   int PG_CG_AX_0_PG_CG_AX_OFFSET = 0;
        constexpr   int PG_CG_AX_0_PG_CG_AX_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_AY_0
        constexpr  XDB::REG_ADDR_TYPE PG_CG_AY_0 = 0x200304;
        constexpr   XDB::REG_MASK_TYPE PG_CG_AY_0_PG_CG_AY = 0xffff;
        constexpr   int PG_CG_AY_0_PG_CG_AY_OFFSET = 0;
        constexpr   int PG_CG_AY_0_PG_CG_AY_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_AZ_0
        constexpr  XDB::REG_ADDR_TYPE PG_CG_AZ_0 = 0x200308;
        constexpr   XDB::REG_MASK_TYPE PG_CG_AZ_0_PG_CG_AZ = 0xff;
        constexpr   int PG_CG_AZ_0_PG_CG_AZ_OFFSET = 0;
        constexpr   int PG_CG_AZ_0_PG_CG_AZ_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_BX_0
        constexpr  XDB::REG_ADDR_TYPE PG_CG_BX_0 = 0x20030c;
        constexpr   XDB::REG_MASK_TYPE PG_CG_BX_0_PG_CG_BX = 0xffff;
        constexpr   int PG_CG_BX_0_PG_CG_BX_OFFSET = 0;
        constexpr   int PG_CG_BX_0_PG_CG_BX_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_BY_0
        constexpr  XDB::REG_ADDR_TYPE PG_CG_BY_0 = 0x200310;
        constexpr   XDB::REG_MASK_TYPE PG_CG_BY_0_PG_CG_BY = 0xffff;
        constexpr   int PG_CG_BY_0_PG_CG_BY_OFFSET = 0;
        constexpr   int PG_CG_BY_0_PG_CG_BY_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_BZ_0
        constexpr  XDB::REG_ADDR_TYPE PG_CG_BZ_0 = 0x200314;
        constexpr   XDB::REG_MASK_TYPE PG_CG_BZ_0_PG_CG_BZ = 0xff;
        constexpr   int PG_CG_BZ_0_PG_CG_BZ_OFFSET = 0;
        constexpr   int PG_CG_BZ_0_PG_CG_BZ_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_CX_0
        constexpr  XDB::REG_ADDR_TYPE PG_CG_CX_0 = 0x200318;
        constexpr   XDB::REG_MASK_TYPE PG_CG_CX_0_PG_CG_CX = 0xffff;
        constexpr   int PG_CG_CX_0_PG_CG_CX_OFFSET = 0;
        constexpr   int PG_CG_CX_0_PG_CG_CX_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_CY_0
        constexpr  XDB::REG_ADDR_TYPE PG_CG_CY_0 = 0x20031c;
        constexpr   XDB::REG_MASK_TYPE PG_CG_CY_0_PG_CG_CY = 0xffff;
        constexpr   int PG_CG_CY_0_PG_CG_CY_OFFSET = 0;
        constexpr   int PG_CG_CY_0_PG_CG_CY_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_CZ_0
        constexpr  XDB::REG_ADDR_TYPE PG_CG_CZ_0 = 0x200320;
        constexpr   XDB::REG_MASK_TYPE PG_CG_CZ_0_PG_CG_CZ = 0xff;
        constexpr   int PG_CG_CZ_0_PG_CG_CZ_OFFSET = 0;
        constexpr   int PG_CG_CZ_0_PG_CG_CZ_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_DX_0
        constexpr  XDB::REG_ADDR_TYPE PG_CG_DX_0 = 0x200324;
        constexpr   XDB::REG_MASK_TYPE PG_CG_DX_0_PG_CG_DX = 0xffff;
        constexpr   int PG_CG_DX_0_PG_CG_DX_OFFSET = 0;
        constexpr   int PG_CG_DX_0_PG_CG_DX_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_DY_0
        constexpr  XDB::REG_ADDR_TYPE PG_CG_DY_0 = 0x200328;
        constexpr   XDB::REG_MASK_TYPE PG_CG_DY_0_PG_CG_DY = 0xffff;
        constexpr   int PG_CG_DY_0_PG_CG_DY_OFFSET = 0;
        constexpr   int PG_CG_DY_0_PG_CG_DY_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_DZ_0
        constexpr  XDB::REG_ADDR_TYPE PG_CG_DZ_0 = 0x20032c;
        constexpr   XDB::REG_MASK_TYPE PG_CG_DZ_0_PG_CG_DZ = 0xff;
        constexpr   int PG_CG_DZ_0_PG_CG_DZ_OFFSET = 0;
        constexpr   int PG_CG_DZ_0_PG_CG_DZ_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_EX_0
        constexpr  XDB::REG_ADDR_TYPE PG_CG_EX_0 = 0x200330;
        constexpr   XDB::REG_MASK_TYPE PG_CG_EX_0_PG_CG_EX = 0xffff;
        constexpr   int PG_CG_EX_0_PG_CG_EX_OFFSET = 0;
        constexpr   int PG_CG_EX_0_PG_CG_EX_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_EY_0
        constexpr  XDB::REG_ADDR_TYPE PG_CG_EY_0 = 0x200334;
        constexpr   XDB::REG_MASK_TYPE PG_CG_EY_0_PG_CG_EY = 0xffff;
        constexpr   int PG_CG_EY_0_PG_CG_EY_OFFSET = 0;
        constexpr   int PG_CG_EY_0_PG_CG_EY_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_EZ_0
        constexpr  XDB::REG_ADDR_TYPE PG_CG_EZ_0 = 0x200338;
        constexpr   XDB::REG_MASK_TYPE PG_CG_EZ_0_PG_CG_EZ = 0xff;
        constexpr   int PG_CG_EZ_0_PG_CG_EZ_OFFSET = 0;
        constexpr   int PG_CG_EZ_0_PG_CG_EZ_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_FX_0
        constexpr  XDB::REG_ADDR_TYPE PG_CG_FX_0 = 0x20033c;
        constexpr   XDB::REG_MASK_TYPE PG_CG_FX_0_PG_CG_FX = 0xffff;
        constexpr   int PG_CG_FX_0_PG_CG_FX_OFFSET = 0;
        constexpr   int PG_CG_FX_0_PG_CG_FX_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_FY_0
        constexpr  XDB::REG_ADDR_TYPE PG_CG_FY_0 = 0x200340;
        constexpr   XDB::REG_MASK_TYPE PG_CG_FY_0_PG_CG_FY = 0xffff;
        constexpr   int PG_CG_FY_0_PG_CG_FY_OFFSET = 0;
        constexpr   int PG_CG_FY_0_PG_CG_FY_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_FZ_0
        constexpr  XDB::REG_ADDR_TYPE PG_CG_FZ_0 = 0x200344;
        constexpr   XDB::REG_MASK_TYPE PG_CG_FZ_0_PG_CG_FZ = 0xff;
        constexpr   int PG_CG_FZ_0_PG_CG_FZ_OFFSET = 0;
        constexpr   int PG_CG_FZ_0_PG_CG_FZ_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_SCR_MX_MA_0
        constexpr  XDB::REG_ADDR_TYPE PG_SCR_MX_MA_0 = 0x200400;
        constexpr   XDB::REG_MASK_TYPE PG_SCR_MX_MA_0_PG_SCR_MX_MA = 0x3f;
        constexpr   int PG_SCR_MX_MA_0_PG_SCR_MX_MA_OFFSET = 0;
        constexpr   int PG_SCR_MX_MA_0_PG_SCR_MX_MA_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_SCR_MX_MB_0
        constexpr  XDB::REG_ADDR_TYPE PG_SCR_MX_MB_0 = 0x200440;
        constexpr   XDB::REG_MASK_TYPE PG_SCR_MX_MB_0_PG_SCR_MX_MB = 0x3f;
        constexpr   int PG_SCR_MX_MB_0_PG_SCR_MX_MB_OFFSET = 0;
        constexpr   int PG_SCR_MX_MB_0_PG_SCR_MX_MB_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_SCR_MX_MC_0
        constexpr  XDB::REG_ADDR_TYPE PG_SCR_MX_MC_0 = 0x200480;
        constexpr   XDB::REG_MASK_TYPE PG_SCR_MX_MC_0_PG_SCR_MX_MC = 0x3f;
        constexpr   int PG_SCR_MX_MC_0_PG_SCR_MX_MC_OFFSET = 0;
        constexpr   int PG_SCR_MX_MC_0_PG_SCR_MX_MC_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_SCR_DB_MX_EN_M_0
        constexpr  XDB::REG_ADDR_TYPE PG_SCR_DB_MX_EN_M_0 = 0x2004c0;
        constexpr   XDB::REG_MASK_TYPE PG_SCR_DB_MX_EN_M_0_PG_SCR_DB_MX_EN_M = 0x1;
        constexpr   int PG_SCR_DB_MX_EN_M_0_PG_SCR_DB_MX_EN_M_OFFSET = 0;
        constexpr   int PG_SCR_DB_MX_EN_M_0_PG_SCR_DB_MX_EN_M_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_SCR_DB_MX_DAT_MX_0
        constexpr  XDB::REG_ADDR_TYPE PG_SCR_DB_MX_DAT_MX_0 = 0x2004c4;
        constexpr   XDB::REG_MASK_TYPE PG_SCR_DB_MX_DAT_MX_0_PG_SCR_DB_MX_DAT_MX = 0xffff;
        constexpr   int PG_SCR_DB_MX_DAT_MX_0_PG_SCR_DB_MX_DAT_MX_OFFSET = 0;
        constexpr   int PG_SCR_DB_MX_DAT_MX_0_PG_SCR_DB_MX_DAT_MX_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_SCR_DB_MX_DAT_MY_0
        constexpr  XDB::REG_ADDR_TYPE PG_SCR_DB_MX_DAT_MY_0 = 0x2004c8;
        constexpr   XDB::REG_MASK_TYPE PG_SCR_DB_MX_DAT_MY_0_PG_SCR_DB_MX_DAT_MY = 0xffff;
        constexpr   int PG_SCR_DB_MX_DAT_MY_0_PG_SCR_DB_MX_DAT_MY_OFFSET = 0;
        constexpr   int PG_SCR_DB_MX_DAT_MY_0_PG_SCR_DB_MX_DAT_MY_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_SCR_DB_MX_DAT_MZ_0
        constexpr  XDB::REG_ADDR_TYPE PG_SCR_DB_MX_DAT_MZ_0 = 0x2004cc;
        constexpr   XDB::REG_MASK_TYPE PG_SCR_DB_MX_DAT_MZ_0_PG_SCR_DB_MX_DAT_MZ = 0xff;
        constexpr   int PG_SCR_DB_MX_DAT_MZ_0_PG_SCR_DB_MX_DAT_MZ_OFFSET = 0;
        constexpr   int PG_SCR_DB_MX_DAT_MZ_0_PG_SCR_DB_MX_DAT_MZ_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_SCR_MX_NA_0
        constexpr  XDB::REG_ADDR_TYPE PG_SCR_MX_NA_0 = 0x200500;
        constexpr   XDB::REG_MASK_TYPE PG_SCR_MX_NA_0_PG_SCR_MX_NA = 0x3f;
        constexpr   int PG_SCR_MX_NA_0_PG_SCR_MX_NA_OFFSET = 0;
        constexpr   int PG_SCR_MX_NA_0_PG_SCR_MX_NA_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_SCR_MX_NB_0
        constexpr  XDB::REG_ADDR_TYPE PG_SCR_MX_NB_0 = 0x200540;
        constexpr   XDB::REG_MASK_TYPE PG_SCR_MX_NB_0_PG_SCR_MX_NB = 0x3f;
        constexpr   int PG_SCR_MX_NB_0_PG_SCR_MX_NB_OFFSET = 0;
        constexpr   int PG_SCR_MX_NB_0_PG_SCR_MX_NB_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_SCR_MX_NC_0
        constexpr  XDB::REG_ADDR_TYPE PG_SCR_MX_NC_0 = 0x200580;
        constexpr   XDB::REG_MASK_TYPE PG_SCR_MX_NC_0_PG_SCR_MX_NC = 0x3f;
        constexpr   int PG_SCR_MX_NC_0_PG_SCR_MX_NC_OFFSET = 0;
        constexpr   int PG_SCR_MX_NC_0_PG_SCR_MX_NC_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_SCR_DB_MX_EN_N_0
        constexpr  XDB::REG_ADDR_TYPE PG_SCR_DB_MX_EN_N_0 = 0x2005c0;
        constexpr   XDB::REG_MASK_TYPE PG_SCR_DB_MX_EN_N_0_PG_SCR_DB_MX_EN_N = 0x1;
        constexpr   int PG_SCR_DB_MX_EN_N_0_PG_SCR_DB_MX_EN_N_OFFSET = 0;
        constexpr   int PG_SCR_DB_MX_EN_N_0_PG_SCR_DB_MX_EN_N_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_SCR_DB_MX_DAT_NX_0
        constexpr  XDB::REG_ADDR_TYPE PG_SCR_DB_MX_DAT_NX_0 = 0x2005c4;
        constexpr   XDB::REG_MASK_TYPE PG_SCR_DB_MX_DAT_NX_0_PG_SCR_DB_MX_DAT_NX = 0xffff;
        constexpr   int PG_SCR_DB_MX_DAT_NX_0_PG_SCR_DB_MX_DAT_NX_OFFSET = 0;
        constexpr   int PG_SCR_DB_MX_DAT_NX_0_PG_SCR_DB_MX_DAT_NX_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_SCR_DB_MX_DAT_NY_0
        constexpr  XDB::REG_ADDR_TYPE PG_SCR_DB_MX_DAT_NY_0 = 0x2005c8;
        constexpr   XDB::REG_MASK_TYPE PG_SCR_DB_MX_DAT_NY_0_PG_SCR_DB_MX_DAT_NY = 0xffff;
        constexpr   int PG_SCR_DB_MX_DAT_NY_0_PG_SCR_DB_MX_DAT_NY_OFFSET = 0;
        constexpr   int PG_SCR_DB_MX_DAT_NY_0_PG_SCR_DB_MX_DAT_NY_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_SCR_DB_MX_DAT_NZ_0
        constexpr  XDB::REG_ADDR_TYPE PG_SCR_DB_MX_DAT_NZ_0 = 0x2005cc;
        constexpr   XDB::REG_MASK_TYPE PG_SCR_DB_MX_DAT_NZ_0_PG_SCR_DB_MX_DAT_NZ = 0xff;
        constexpr   int PG_SCR_DB_MX_DAT_NZ_0_PG_SCR_DB_MX_DAT_NZ_OFFSET = 0;
        constexpr   int PG_SCR_DB_MX_DAT_NZ_0_PG_SCR_DB_MX_DAT_NZ_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_SCR_OUT_M0_0
        constexpr  XDB::REG_ADDR_TYPE PG_SCR_OUT_M0_0 = 0x2005d0;
        constexpr   XDB::REG_MASK_TYPE PG_SCR_OUT_M0_0_PG_SCR_OUT_M0 = 0xffffffff;
        constexpr   int PG_SCR_OUT_M0_0_PG_SCR_OUT_M0_OFFSET = 0;
        constexpr   int PG_SCR_OUT_M0_0_PG_SCR_OUT_M0_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_SCR_OUT_M1_0
        constexpr  XDB::REG_ADDR_TYPE PG_SCR_OUT_M1_0 = 0x2005d4;
        constexpr   XDB::REG_MASK_TYPE PG_SCR_OUT_M1_0_PG_SCR_OUT_M1 = 0xffff;
        constexpr   int PG_SCR_OUT_M1_0_PG_SCR_OUT_M1_OFFSET = 0;
        constexpr   int PG_SCR_OUT_M1_0_PG_SCR_OUT_M1_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_SCR_OUT_N0_0
        constexpr  XDB::REG_ADDR_TYPE PG_SCR_OUT_N0_0 = 0x2005d8;
        constexpr   XDB::REG_MASK_TYPE PG_SCR_OUT_N0_0_PG_SCR_OUT_N0 = 0xffffffff;
        constexpr   int PG_SCR_OUT_N0_0_PG_SCR_OUT_N0_OFFSET = 0;
        constexpr   int PG_SCR_OUT_N0_0_PG_SCR_OUT_N0_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_SCR_OUT_N1_0
        constexpr  XDB::REG_ADDR_TYPE PG_SCR_OUT_N1_0 = 0x2005dc;
        constexpr   XDB::REG_MASK_TYPE PG_SCR_OUT_N1_0_PG_SCR_OUT_N1 = 0xffff;
        constexpr   int PG_SCR_OUT_N1_0_PG_SCR_OUT_N1_OFFSET = 0;
        constexpr   int PG_SCR_OUT_N1_0_PG_SCR_OUT_N1_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_HST_ADD_0
        constexpr  XDB::REG_ADDR_TYPE PG_HST_ADD_0 = 0x200600;
        constexpr   XDB::REG_MASK_TYPE PG_HST_ADD_0_PG_HST_ADD = 0x3f;
        constexpr   int PG_HST_ADD_0_PG_HST_ADD_OFFSET = 0;
        constexpr   int PG_HST_ADD_0_PG_HST_ADD_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_HST_OVER_0
        constexpr  XDB::REG_ADDR_TYPE PG_HST_OVER_0 = 0x200604;
        constexpr   XDB::REG_MASK_TYPE PG_HST_OVER_0_PG_HST_OVER = 0x1;
        constexpr   int PG_HST_OVER_0_PG_HST_OVER_OFFSET = 0;
        constexpr   int PG_HST_OVER_0_PG_HST_OVER_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_ARM_LC0_CMP_0
        constexpr  XDB::REG_ADDR_TYPE PG_ARM_LC0_CMP_0 = 0x200610;
        constexpr   XDB::REG_MASK_TYPE PG_ARM_LC0_CMP_0_PG_ARM_LC0_CMP = 0xffffffff;
        constexpr   int PG_ARM_LC0_CMP_0_PG_ARM_LC0_CMP_OFFSET = 0;
        constexpr   int PG_ARM_LC0_CMP_0_PG_ARM_LC0_CMP_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_ARM_LC1_CMP_0
        constexpr  XDB::REG_ADDR_TYPE PG_ARM_LC1_CMP_0 = 0x200614;
        constexpr   XDB::REG_MASK_TYPE PG_ARM_LC1_CMP_0_PG_ARM_LC1_CMP = 0xffffffff;
        constexpr   int PG_ARM_LC1_CMP_0_PG_ARM_LC1_CMP_OFFSET = 0;
        constexpr   int PG_ARM_LC1_CMP_0_PG_ARM_LC1_CMP_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_ARM_LC2_CMP_0
        constexpr  XDB::REG_ADDR_TYPE PG_ARM_LC2_CMP_0 = 0x200618;
        constexpr   XDB::REG_MASK_TYPE PG_ARM_LC2_CMP_0_PG_ARM_LC2_CMP = 0xffffffff;
        constexpr   int PG_ARM_LC2_CMP_0_PG_ARM_LC2_CMP_OFFSET = 0;
        constexpr   int PG_ARM_LC2_CMP_0_PG_ARM_LC2_CMP_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_ARM_LC3_CMP_0
        constexpr  XDB::REG_ADDR_TYPE PG_ARM_LC3_CMP_0 = 0x20061c;
        constexpr   XDB::REG_MASK_TYPE PG_ARM_LC3_CMP_0_PG_ARM_LC3_CMP = 0xffffffff;
        constexpr   int PG_ARM_LC3_CMP_0_PG_ARM_LC3_CMP_OFFSET = 0;
        constexpr   int PG_ARM_LC3_CMP_0_PG_ARM_LC3_CMP_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_ARM_URAM_CMP_0
        constexpr  XDB::REG_ADDR_TYPE PG_ARM_URAM_CMP_0 = 0x200620;
        constexpr   XDB::REG_MASK_TYPE PG_ARM_URAM_CMP_0_PG_ARM_URAM_CMP = 0x7ff;
        constexpr   int PG_ARM_URAM_CMP_0_PG_ARM_URAM_CMP_OFFSET = 0;
        constexpr   int PG_ARM_URAM_CMP_0_PG_ARM_URAM_CMP_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_ARM_RPT_CMP_0
        constexpr  XDB::REG_ADDR_TYPE PG_ARM_RPT_CMP_0 = 0x200624;
        constexpr   XDB::REG_MASK_TYPE PG_ARM_RPT_CMP_0_PG_ARM_RPT_CMP = 0xffffffff;
        constexpr   int PG_ARM_RPT_CMP_0_PG_ARM_RPT_CMP_OFFSET = 0;
        constexpr   int PG_ARM_RPT_CMP_0_PG_ARM_RPT_CMP_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_ARM_CYC_CMP_0
        constexpr  XDB::REG_ADDR_TYPE PG_ARM_CYC_CMP_0 = 0x200628;
        constexpr   XDB::REG_MASK_TYPE PG_ARM_CYC_CMP_0_PG_ARM_CYC_CMP = 0xffffffff;
        constexpr   int PG_ARM_CYC_CMP_0_PG_ARM_CYC_CMP_OFFSET = 0;
        constexpr   int PG_ARM_CYC_CMP_0_PG_ARM_CYC_CMP_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_ARM_REF_CMP_0
        constexpr  XDB::REG_ADDR_TYPE PG_ARM_REF_CMP_0 = 0x20062c;
        constexpr   XDB::REG_MASK_TYPE PG_ARM_REF_CMP_0_PG_ARM_REF_CMP = 0xffffffff;
        constexpr   int PG_ARM_REF_CMP_0_PG_ARM_REF_CMP_OFFSET = 0;
        constexpr   int PG_ARM_REF_CMP_0_PG_ARM_REF_CMP_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_ARM_STK_CMP_0
        constexpr  XDB::REG_ADDR_TYPE PG_ARM_STK_CMP_0 = 0x200630;
        constexpr   XDB::REG_MASK_TYPE PG_ARM_STK_CMP_0_PG_ARM_STK_CMP = 0xf;
        constexpr   int PG_ARM_STK_CMP_0_PG_ARM_STK_CMP_OFFSET = 0;
        constexpr   int PG_ARM_STK_CMP_0_PG_ARM_STK_CMP_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_ARM_LVM_ADD_CMP_0
        constexpr  XDB::REG_ADDR_TYPE PG_ARM_LVM_ADD_CMP_0 = 0x200634;
        constexpr   XDB::REG_MASK_TYPE PG_ARM_LVM_ADD_CMP_0_PG_ARM_LVM_ADD_CMP = 0xffffffff;
        constexpr   int PG_ARM_LVM_ADD_CMP_0_PG_ARM_LVM_ADD_CMP_OFFSET = 0;
        constexpr   int PG_ARM_LVM_ADD_CMP_0_PG_ARM_LVM_ADD_CMP_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_ARM_MAT_CMP_0
        constexpr  XDB::REG_ADDR_TYPE PG_ARM_MAT_CMP_0 = 0x200638;
        constexpr   XDB::REG_MASK_TYPE PG_ARM_MAT_CMP_0_PG_ARM_MAT_CMP = 0xffff;
        constexpr   int PG_ARM_MAT_CMP_0_PG_ARM_MAT_CMP_OFFSET = 0;
        constexpr   int PG_ARM_MAT_CMP_0_PG_ARM_MAT_CMP_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_ARM_LVM_CYC_CMP_0
        constexpr  XDB::REG_ADDR_TYPE PG_ARM_LVM_CYC_CMP_0 = 0x20063c;
        constexpr   XDB::REG_MASK_TYPE PG_ARM_LVM_CYC_CMP_0_PG_ARM_LVM_CYC_CMP = 0xffffffff;
        constexpr   int PG_ARM_LVM_CYC_CMP_0_PG_ARM_LVM_CYC_CMP_OFFSET = 0;
        constexpr   int PG_ARM_LVM_CYC_CMP_0_PG_ARM_LVM_CYC_CMP_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_ARM_ADD_M_CMP0_0
        constexpr  XDB::REG_ADDR_TYPE PG_ARM_ADD_M_CMP0_0 = 0x200640;
        constexpr   XDB::REG_MASK_TYPE PG_ARM_ADD_M_CMP0_0_PG_ARM_ADD_M_CMP0 = 0xffffffff;
        constexpr   int PG_ARM_ADD_M_CMP0_0_PG_ARM_ADD_M_CMP0_OFFSET = 0;
        constexpr   int PG_ARM_ADD_M_CMP0_0_PG_ARM_ADD_M_CMP0_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_ARM_ADD_M_CMP1_0
        constexpr  XDB::REG_ADDR_TYPE PG_ARM_ADD_M_CMP1_0 = 0x200644;
        constexpr   XDB::REG_MASK_TYPE PG_ARM_ADD_M_CMP1_0_PG_ARM_ADD_M_CMP1 = 0xff;
        constexpr   int PG_ARM_ADD_M_CMP1_0_PG_ARM_ADD_M_CMP1_OFFSET = 0;
        constexpr   int PG_ARM_ADD_M_CMP1_0_PG_ARM_ADD_M_CMP1_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_ARM_ADD_N_CMP0_0
        constexpr  XDB::REG_ADDR_TYPE PG_ARM_ADD_N_CMP0_0 = 0x200648;
        constexpr   XDB::REG_MASK_TYPE PG_ARM_ADD_N_CMP0_0_PG_ARM_ADD_N_CMP0 = 0xffffffff;
        constexpr   int PG_ARM_ADD_N_CMP0_0_PG_ARM_ADD_N_CMP0_OFFSET = 0;
        constexpr   int PG_ARM_ADD_N_CMP0_0_PG_ARM_ADD_N_CMP0_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_ARM_ADD_N_CMP1_0
        constexpr  XDB::REG_ADDR_TYPE PG_ARM_ADD_N_CMP1_0 = 0x20064c;
        constexpr   XDB::REG_MASK_TYPE PG_ARM_ADD_N_CMP1_0_PG_ARM_ADD_N_CMP1 = 0xff;
        constexpr   int PG_ARM_ADD_N_CMP1_0_PG_ARM_ADD_N_CMP1_OFFSET = 0;
        constexpr   int PG_ARM_ADD_N_CMP1_0_PG_ARM_ADD_N_CMP1_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_ARM_DAT_M_CMP0_0
        constexpr  XDB::REG_ADDR_TYPE PG_ARM_DAT_M_CMP0_0 = 0x200650;
        constexpr   XDB::REG_MASK_TYPE PG_ARM_DAT_M_CMP0_0_PG_ARM_DAT_M_CMP0 = 0xffffffff;
        constexpr   int PG_ARM_DAT_M_CMP0_0_PG_ARM_DAT_M_CMP0_OFFSET = 0;
        constexpr   int PG_ARM_DAT_M_CMP0_0_PG_ARM_DAT_M_CMP0_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_ARM_DAT_M_CMP1_0
        constexpr  XDB::REG_ADDR_TYPE PG_ARM_DAT_M_CMP1_0 = 0x200654;
        constexpr   XDB::REG_MASK_TYPE PG_ARM_DAT_M_CMP1_0_PG_ARM_DAT_M_CMP1 = 0xf;
        constexpr   int PG_ARM_DAT_M_CMP1_0_PG_ARM_DAT_M_CMP1_OFFSET = 0;
        constexpr   int PG_ARM_DAT_M_CMP1_0_PG_ARM_DAT_M_CMP1_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_ARM_DAT_N_CMP0_0
        constexpr  XDB::REG_ADDR_TYPE PG_ARM_DAT_N_CMP0_0 = 0x200658;
        constexpr   XDB::REG_MASK_TYPE PG_ARM_DAT_N_CMP0_0_PG_ARM_DAT_N_CMP0 = 0xffffffff;
        constexpr   int PG_ARM_DAT_N_CMP0_0_PG_ARM_DAT_N_CMP0_OFFSET = 0;
        constexpr   int PG_ARM_DAT_N_CMP0_0_PG_ARM_DAT_N_CMP0_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_ARM_DAT_N_CMP1_0
        constexpr  XDB::REG_ADDR_TYPE PG_ARM_DAT_N_CMP1_0 = 0x20065c;
        constexpr   XDB::REG_MASK_TYPE PG_ARM_DAT_N_CMP1_0_PG_ARM_DAT_N_CMP1 = 0xf;
        constexpr   int PG_ARM_DAT_N_CMP1_0_PG_ARM_DAT_N_CMP1_OFFSET = 0;
        constexpr   int PG_ARM_DAT_N_CMP1_0_PG_ARM_DAT_N_CMP1_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_TRIG_LC0_CMP_0
        constexpr  XDB::REG_ADDR_TYPE PG_TRIG_LC0_CMP_0 = 0x200660;
        constexpr   XDB::REG_MASK_TYPE PG_TRIG_LC0_CMP_0_PG_TRIG_LC0_CMP = 0xffffffff;
        constexpr   int PG_TRIG_LC0_CMP_0_PG_TRIG_LC0_CMP_OFFSET = 0;
        constexpr   int PG_TRIG_LC0_CMP_0_PG_TRIG_LC0_CMP_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_TRIG_LC1_CMP_0
        constexpr  XDB::REG_ADDR_TYPE PG_TRIG_LC1_CMP_0 = 0x200664;
        constexpr   XDB::REG_MASK_TYPE PG_TRIG_LC1_CMP_0_PG_TRIG_LC1_CMP = 0xffffffff;
        constexpr   int PG_TRIG_LC1_CMP_0_PG_TRIG_LC1_CMP_OFFSET = 0;
        constexpr   int PG_TRIG_LC1_CMP_0_PG_TRIG_LC1_CMP_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_TRIG_LC2_CMP_0
        constexpr  XDB::REG_ADDR_TYPE PG_TRIG_LC2_CMP_0 = 0x200668;
        constexpr   XDB::REG_MASK_TYPE PG_TRIG_LC2_CMP_0_PG_TRIG_LC2_CMP = 0xffffffff;
        constexpr   int PG_TRIG_LC2_CMP_0_PG_TRIG_LC2_CMP_OFFSET = 0;
        constexpr   int PG_TRIG_LC2_CMP_0_PG_TRIG_LC2_CMP_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_TRIG_LC3_CMP_0
        constexpr  XDB::REG_ADDR_TYPE PG_TRIG_LC3_CMP_0 = 0x20066c;
        constexpr   XDB::REG_MASK_TYPE PG_TRIG_LC3_CMP_0_PG_TRIG_LC3_CMP = 0xffffffff;
        constexpr   int PG_TRIG_LC3_CMP_0_PG_TRIG_LC3_CMP_OFFSET = 0;
        constexpr   int PG_TRIG_LC3_CMP_0_PG_TRIG_LC3_CMP_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_TRIG_URAM_CMP_0
        constexpr  XDB::REG_ADDR_TYPE PG_TRIG_URAM_CMP_0 = 0x200670;
        constexpr   XDB::REG_MASK_TYPE PG_TRIG_URAM_CMP_0_PG_TRIG_URAM_CMP = 0x7ff;
        constexpr   int PG_TRIG_URAM_CMP_0_PG_TRIG_URAM_CMP_OFFSET = 0;
        constexpr   int PG_TRIG_URAM_CMP_0_PG_TRIG_URAM_CMP_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_TRIG_RPT_CMP_0
        constexpr  XDB::REG_ADDR_TYPE PG_TRIG_RPT_CMP_0 = 0x200674;
        constexpr   XDB::REG_MASK_TYPE PG_TRIG_RPT_CMP_0_PG_TRIG_RPT_CMP = 0xffffffff;
        constexpr   int PG_TRIG_RPT_CMP_0_PG_TRIG_RPT_CMP_OFFSET = 0;
        constexpr   int PG_TRIG_RPT_CMP_0_PG_TRIG_RPT_CMP_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_TRIG_CYC_CMP_0
        constexpr  XDB::REG_ADDR_TYPE PG_TRIG_CYC_CMP_0 = 0x200678;
        constexpr   XDB::REG_MASK_TYPE PG_TRIG_CYC_CMP_0_PG_TRIG_CYC_CMP = 0xffffffff;
        constexpr   int PG_TRIG_CYC_CMP_0_PG_TRIG_CYC_CMP_OFFSET = 0;
        constexpr   int PG_TRIG_CYC_CMP_0_PG_TRIG_CYC_CMP_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_TRIG_REF_CMP_0
        constexpr  XDB::REG_ADDR_TYPE PG_TRIG_REF_CMP_0 = 0x20067c;
        constexpr   XDB::REG_MASK_TYPE PG_TRIG_REF_CMP_0_PG_TRIG_REF_CMP = 0xffffffff;
        constexpr   int PG_TRIG_REF_CMP_0_PG_TRIG_REF_CMP_OFFSET = 0;
        constexpr   int PG_TRIG_REF_CMP_0_PG_TRIG_REF_CMP_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_TRIG_STK_CMP_0
        constexpr  XDB::REG_ADDR_TYPE PG_TRIG_STK_CMP_0 = 0x200680;
        constexpr   XDB::REG_MASK_TYPE PG_TRIG_STK_CMP_0_PG_TRIG_STK_CMP = 0xf;
        constexpr   int PG_TRIG_STK_CMP_0_PG_TRIG_STK_CMP_OFFSET = 0;
        constexpr   int PG_TRIG_STK_CMP_0_PG_TRIG_STK_CMP_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_TRIG_LVM_ADD_CMP_0
        constexpr  XDB::REG_ADDR_TYPE PG_TRIG_LVM_ADD_CMP_0 = 0x200684;
        constexpr   XDB::REG_MASK_TYPE PG_TRIG_LVM_ADD_CMP_0_PG_TRIG_LVM_ADD_CMP = 0xffffffff;
        constexpr   int PG_TRIG_LVM_ADD_CMP_0_PG_TRIG_LVM_ADD_CMP_OFFSET = 0;
        constexpr   int PG_TRIG_LVM_ADD_CMP_0_PG_TRIG_LVM_ADD_CMP_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_TRIG_MAT_CMP_0
        constexpr  XDB::REG_ADDR_TYPE PG_TRIG_MAT_CMP_0 = 0x200688;
        constexpr   XDB::REG_MASK_TYPE PG_TRIG_MAT_CMP_0_PG_TRIG_MAT_CMP = 0xffff;
        constexpr   int PG_TRIG_MAT_CMP_0_PG_TRIG_MAT_CMP_OFFSET = 0;
        constexpr   int PG_TRIG_MAT_CMP_0_PG_TRIG_MAT_CMP_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_TRIG_LVM_CYC_CMP_0
        constexpr  XDB::REG_ADDR_TYPE PG_TRIG_LVM_CYC_CMP_0 = 0x20068c;
        constexpr   XDB::REG_MASK_TYPE PG_TRIG_LVM_CYC_CMP_0_PG_TRIG_LVM_CYC_CMP = 0xffffffff;
        constexpr   int PG_TRIG_LVM_CYC_CMP_0_PG_TRIG_LVM_CYC_CMP_OFFSET = 0;
        constexpr   int PG_TRIG_LVM_CYC_CMP_0_PG_TRIG_LVM_CYC_CMP_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_TRIG_ADD_M_CMP0_0
        constexpr  XDB::REG_ADDR_TYPE PG_TRIG_ADD_M_CMP0_0 = 0x200690;
        constexpr   XDB::REG_MASK_TYPE PG_TRIG_ADD_M_CMP0_0_PG_TRIG_ADD_M_CMP0 = 0xffffffff;
        constexpr   int PG_TRIG_ADD_M_CMP0_0_PG_TRIG_ADD_M_CMP0_OFFSET = 0;
        constexpr   int PG_TRIG_ADD_M_CMP0_0_PG_TRIG_ADD_M_CMP0_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_TRIG_ADD_M_CMP1_0
        constexpr  XDB::REG_ADDR_TYPE PG_TRIG_ADD_M_CMP1_0 = 0x200694;
        constexpr   XDB::REG_MASK_TYPE PG_TRIG_ADD_M_CMP1_0_PG_TRIG_ADD_M_CMP1 = 0xff;
        constexpr   int PG_TRIG_ADD_M_CMP1_0_PG_TRIG_ADD_M_CMP1_OFFSET = 0;
        constexpr   int PG_TRIG_ADD_M_CMP1_0_PG_TRIG_ADD_M_CMP1_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_TRIG_ADD_N_CMP0_0
        constexpr  XDB::REG_ADDR_TYPE PG_TRIG_ADD_N_CMP0_0 = 0x200698;
        constexpr   XDB::REG_MASK_TYPE PG_TRIG_ADD_N_CMP0_0_PG_TRIG_ADD_N_CMP0 = 0xffffffff;
        constexpr   int PG_TRIG_ADD_N_CMP0_0_PG_TRIG_ADD_N_CMP0_OFFSET = 0;
        constexpr   int PG_TRIG_ADD_N_CMP0_0_PG_TRIG_ADD_N_CMP0_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_TRIG_ADD_N_CMP1_0
        constexpr  XDB::REG_ADDR_TYPE PG_TRIG_ADD_N_CMP1_0 = 0x20069c;
        constexpr   XDB::REG_MASK_TYPE PG_TRIG_ADD_N_CMP1_0_PG_TRIG_ADD_N_CMP1 = 0xff;
        constexpr   int PG_TRIG_ADD_N_CMP1_0_PG_TRIG_ADD_N_CMP1_OFFSET = 0;
        constexpr   int PG_TRIG_ADD_N_CMP1_0_PG_TRIG_ADD_N_CMP1_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_TRIG_DAT_M_CMP0_0
        constexpr  XDB::REG_ADDR_TYPE PG_TRIG_DAT_M_CMP0_0 = 0x2006a0;
        constexpr   XDB::REG_MASK_TYPE PG_TRIG_DAT_M_CMP0_0_PG_TRIG_DAT_M_CMP0 = 0xffffffff;
        constexpr   int PG_TRIG_DAT_M_CMP0_0_PG_TRIG_DAT_M_CMP0_OFFSET = 0;
        constexpr   int PG_TRIG_DAT_M_CMP0_0_PG_TRIG_DAT_M_CMP0_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_TRIG_DAT_M_CMP1_0
        constexpr  XDB::REG_ADDR_TYPE PG_TRIG_DAT_M_CMP1_0 = 0x2006a4;
        constexpr   XDB::REG_MASK_TYPE PG_TRIG_DAT_M_CMP1_0_PG_TRIG_DAT_M_CMP1 = 0xf;
        constexpr   int PG_TRIG_DAT_M_CMP1_0_PG_TRIG_DAT_M_CMP1_OFFSET = 0;
        constexpr   int PG_TRIG_DAT_M_CMP1_0_PG_TRIG_DAT_M_CMP1_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_TRIG_DAT_N_CMP0_0
        constexpr  XDB::REG_ADDR_TYPE PG_TRIG_DAT_N_CMP0_0 = 0x2006a8;
        constexpr   XDB::REG_MASK_TYPE PG_TRIG_DAT_N_CMP0_0_PG_TRIG_DAT_N_CMP0 = 0xffffffff;
        constexpr   int PG_TRIG_DAT_N_CMP0_0_PG_TRIG_DAT_N_CMP0_OFFSET = 0;
        constexpr   int PG_TRIG_DAT_N_CMP0_0_PG_TRIG_DAT_N_CMP0_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_TRIG_DAT_N_CMP1_0
        constexpr  XDB::REG_ADDR_TYPE PG_TRIG_DAT_N_CMP1_0 = 0x2006ac;
        constexpr   XDB::REG_MASK_TYPE PG_TRIG_DAT_N_CMP1_0_PG_TRIG_DAT_N_CMP1 = 0xf;
        constexpr   int PG_TRIG_DAT_N_CMP1_0_PG_TRIG_DAT_N_CMP1_OFFSET = 0;
        constexpr   int PG_TRIG_DAT_N_CMP1_0_PG_TRIG_DAT_N_CMP1_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_ARM_LC0_EN_0
        constexpr  XDB::REG_ADDR_TYPE PG_ARM_LC0_EN_0 = 0x2006b0;
        constexpr   XDB::REG_MASK_TYPE PG_ARM_LC0_EN_0_PG_ARM_LC0_EN = 0x1;
        constexpr   int PG_ARM_LC0_EN_0_PG_ARM_LC0_EN_OFFSET = 0;
        constexpr   int PG_ARM_LC0_EN_0_PG_ARM_LC0_EN_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_ARM_LC1_EN_0
        constexpr  XDB::REG_ADDR_TYPE PG_ARM_LC1_EN_0 = 0x2006b4;
        constexpr   XDB::REG_MASK_TYPE PG_ARM_LC1_EN_0_PG_ARM_LC1_EN = 0x1;
        constexpr   int PG_ARM_LC1_EN_0_PG_ARM_LC1_EN_OFFSET = 0;
        constexpr   int PG_ARM_LC1_EN_0_PG_ARM_LC1_EN_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_ARM_LC2_EN_0
        constexpr  XDB::REG_ADDR_TYPE PG_ARM_LC2_EN_0 = 0x2006b8;
        constexpr   XDB::REG_MASK_TYPE PG_ARM_LC2_EN_0_PG_ARM_LC2_EN = 0x1;
        constexpr   int PG_ARM_LC2_EN_0_PG_ARM_LC2_EN_OFFSET = 0;
        constexpr   int PG_ARM_LC2_EN_0_PG_ARM_LC2_EN_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_ARM_LC3_EN_0
        constexpr  XDB::REG_ADDR_TYPE PG_ARM_LC3_EN_0 = 0x2006bc;
        constexpr   XDB::REG_MASK_TYPE PG_ARM_LC3_EN_0_PG_ARM_LC3_EN = 0x1;
        constexpr   int PG_ARM_LC3_EN_0_PG_ARM_LC3_EN_OFFSET = 0;
        constexpr   int PG_ARM_LC3_EN_0_PG_ARM_LC3_EN_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_ARM_URAM_EN_0
        constexpr  XDB::REG_ADDR_TYPE PG_ARM_URAM_EN_0 = 0x2006c0;
        constexpr   XDB::REG_MASK_TYPE PG_ARM_URAM_EN_0_PG_ARM_URAM_EN = 0x1;
        constexpr   int PG_ARM_URAM_EN_0_PG_ARM_URAM_EN_OFFSET = 0;
        constexpr   int PG_ARM_URAM_EN_0_PG_ARM_URAM_EN_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_ARM_RPT_EN_0
        constexpr  XDB::REG_ADDR_TYPE PG_ARM_RPT_EN_0 = 0x2006c4;
        constexpr   XDB::REG_MASK_TYPE PG_ARM_RPT_EN_0_PG_ARM_RPT_EN = 0x1;
        constexpr   int PG_ARM_RPT_EN_0_PG_ARM_RPT_EN_OFFSET = 0;
        constexpr   int PG_ARM_RPT_EN_0_PG_ARM_RPT_EN_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_ARM_CYC_EN_0
        constexpr  XDB::REG_ADDR_TYPE PG_ARM_CYC_EN_0 = 0x2006c8;
        constexpr   XDB::REG_MASK_TYPE PG_ARM_CYC_EN_0_PG_ARM_CYC_EN = 0x1;
        constexpr   int PG_ARM_CYC_EN_0_PG_ARM_CYC_EN_OFFSET = 0;
        constexpr   int PG_ARM_CYC_EN_0_PG_ARM_CYC_EN_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_ARM_REF_EN_0
        constexpr  XDB::REG_ADDR_TYPE PG_ARM_REF_EN_0 = 0x2006cc;
        constexpr   XDB::REG_MASK_TYPE PG_ARM_REF_EN_0_PG_ARM_REF_EN = 0x1;
        constexpr   int PG_ARM_REF_EN_0_PG_ARM_REF_EN_OFFSET = 0;
        constexpr   int PG_ARM_REF_EN_0_PG_ARM_REF_EN_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_ARM_STK_EN_0
        constexpr  XDB::REG_ADDR_TYPE PG_ARM_STK_EN_0 = 0x2006d0;
        constexpr   XDB::REG_MASK_TYPE PG_ARM_STK_EN_0_PG_ARM_STK_EN = 0x1;
        constexpr   int PG_ARM_STK_EN_0_PG_ARM_STK_EN_OFFSET = 0;
        constexpr   int PG_ARM_STK_EN_0_PG_ARM_STK_EN_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_ARM_LVM_ADD_EN_0
        constexpr  XDB::REG_ADDR_TYPE PG_ARM_LVM_ADD_EN_0 = 0x2006d4;
        constexpr   XDB::REG_MASK_TYPE PG_ARM_LVM_ADD_EN_0_PG_ARM_LVM_ADD_EN = 0x1;
        constexpr   int PG_ARM_LVM_ADD_EN_0_PG_ARM_LVM_ADD_EN_OFFSET = 0;
        constexpr   int PG_ARM_LVM_ADD_EN_0_PG_ARM_LVM_ADD_EN_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_ARM_MAT_EN_0
        constexpr  XDB::REG_ADDR_TYPE PG_ARM_MAT_EN_0 = 0x2006d8;
        constexpr   XDB::REG_MASK_TYPE PG_ARM_MAT_EN_0_PG_ARM_MAT_EN = 0x1;
        constexpr   int PG_ARM_MAT_EN_0_PG_ARM_MAT_EN_OFFSET = 0;
        constexpr   int PG_ARM_MAT_EN_0_PG_ARM_MAT_EN_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_ARM_LVM_CYC_EN_0
        constexpr  XDB::REG_ADDR_TYPE PG_ARM_LVM_CYC_EN_0 = 0x2006dc;
        constexpr   XDB::REG_MASK_TYPE PG_ARM_LVM_CYC_EN_0_PG_ARM_LVM_CYC_EN = 0x1;
        constexpr   int PG_ARM_LVM_CYC_EN_0_PG_ARM_LVM_CYC_EN_OFFSET = 0;
        constexpr   int PG_ARM_LVM_CYC_EN_0_PG_ARM_LVM_CYC_EN_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_ARM_ADD_M_EN_0
        constexpr  XDB::REG_ADDR_TYPE PG_ARM_ADD_M_EN_0 = 0x2006e0;
        constexpr   XDB::REG_MASK_TYPE PG_ARM_ADD_M_EN_0_PG_ARM_ADD_M_EN = 0x1;
        constexpr   int PG_ARM_ADD_M_EN_0_PG_ARM_ADD_M_EN_OFFSET = 0;
        constexpr   int PG_ARM_ADD_M_EN_0_PG_ARM_ADD_M_EN_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_ARM_ADD_N_EN_0
        constexpr  XDB::REG_ADDR_TYPE PG_ARM_ADD_N_EN_0 = 0x2006e4;
        constexpr   XDB::REG_MASK_TYPE PG_ARM_ADD_N_EN_0_PG_ARM_ADD_N_EN = 0x1;
        constexpr   int PG_ARM_ADD_N_EN_0_PG_ARM_ADD_N_EN_OFFSET = 0;
        constexpr   int PG_ARM_ADD_N_EN_0_PG_ARM_ADD_N_EN_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_ARM_DAT_M_EN_0
        constexpr  XDB::REG_ADDR_TYPE PG_ARM_DAT_M_EN_0 = 0x2006e8;
        constexpr   XDB::REG_MASK_TYPE PG_ARM_DAT_M_EN_0_PG_ARM_DAT_M_EN = 0x1;
        constexpr   int PG_ARM_DAT_M_EN_0_PG_ARM_DAT_M_EN_OFFSET = 0;
        constexpr   int PG_ARM_DAT_M_EN_0_PG_ARM_DAT_M_EN_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_ARM_DAT_N_EN_0
        constexpr  XDB::REG_ADDR_TYPE PG_ARM_DAT_N_EN_0 = 0x2006ec;
        constexpr   XDB::REG_MASK_TYPE PG_ARM_DAT_N_EN_0_PG_ARM_DAT_N_EN = 0x1;
        constexpr   int PG_ARM_DAT_N_EN_0_PG_ARM_DAT_N_EN_OFFSET = 0;
        constexpr   int PG_ARM_DAT_N_EN_0_PG_ARM_DAT_N_EN_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_TRIG_LC0_EN_0
        constexpr  XDB::REG_ADDR_TYPE PG_TRIG_LC0_EN_0 = 0x2006f0;
        constexpr   XDB::REG_MASK_TYPE PG_TRIG_LC0_EN_0_PG_TRIG_LC0_EN = 0x1;
        constexpr   int PG_TRIG_LC0_EN_0_PG_TRIG_LC0_EN_OFFSET = 0;
        constexpr   int PG_TRIG_LC0_EN_0_PG_TRIG_LC0_EN_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_TRIG_LC1_EN_0
        constexpr  XDB::REG_ADDR_TYPE PG_TRIG_LC1_EN_0 = 0x2006f4;
        constexpr   XDB::REG_MASK_TYPE PG_TRIG_LC1_EN_0_PG_TRIG_LC1_EN = 0x1;
        constexpr   int PG_TRIG_LC1_EN_0_PG_TRIG_LC1_EN_OFFSET = 0;
        constexpr   int PG_TRIG_LC1_EN_0_PG_TRIG_LC1_EN_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_TRIG_LC2_EN_0
        constexpr  XDB::REG_ADDR_TYPE PG_TRIG_LC2_EN_0 = 0x2006f8;
        constexpr   XDB::REG_MASK_TYPE PG_TRIG_LC2_EN_0_PG_TRIG_LC2_EN = 0x1;
        constexpr   int PG_TRIG_LC2_EN_0_PG_TRIG_LC2_EN_OFFSET = 0;
        constexpr   int PG_TRIG_LC2_EN_0_PG_TRIG_LC2_EN_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_TRIG_LC3_EN_0
        constexpr  XDB::REG_ADDR_TYPE PG_TRIG_LC3_EN_0 = 0x2006fc;
        constexpr   XDB::REG_MASK_TYPE PG_TRIG_LC3_EN_0_PG_TRIG_LC3_EN = 0x1;
        constexpr   int PG_TRIG_LC3_EN_0_PG_TRIG_LC3_EN_OFFSET = 0;
        constexpr   int PG_TRIG_LC3_EN_0_PG_TRIG_LC3_EN_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_TRIG_URAM_EN_0
        constexpr  XDB::REG_ADDR_TYPE PG_TRIG_URAM_EN_0 = 0x200700;
        constexpr   XDB::REG_MASK_TYPE PG_TRIG_URAM_EN_0_PG_TRIG_URAM_EN = 0x1;
        constexpr   int PG_TRIG_URAM_EN_0_PG_TRIG_URAM_EN_OFFSET = 0;
        constexpr   int PG_TRIG_URAM_EN_0_PG_TRIG_URAM_EN_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_TRIG_RPT_EN_0
        constexpr  XDB::REG_ADDR_TYPE PG_TRIG_RPT_EN_0 = 0x200704;
        constexpr   XDB::REG_MASK_TYPE PG_TRIG_RPT_EN_0_PG_TRIG_RPT_EN = 0x1;
        constexpr   int PG_TRIG_RPT_EN_0_PG_TRIG_RPT_EN_OFFSET = 0;
        constexpr   int PG_TRIG_RPT_EN_0_PG_TRIG_RPT_EN_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_TRIG_CYC_EN_0
        constexpr  XDB::REG_ADDR_TYPE PG_TRIG_CYC_EN_0 = 0x200708;
        constexpr   XDB::REG_MASK_TYPE PG_TRIG_CYC_EN_0_PG_TRIG_CYC_EN = 0x1;
        constexpr   int PG_TRIG_CYC_EN_0_PG_TRIG_CYC_EN_OFFSET = 0;
        constexpr   int PG_TRIG_CYC_EN_0_PG_TRIG_CYC_EN_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_TRIG_REF_EN_0
        constexpr  XDB::REG_ADDR_TYPE PG_TRIG_REF_EN_0 = 0x20070c;
        constexpr   XDB::REG_MASK_TYPE PG_TRIG_REF_EN_0_PG_TRIG_REF_EN = 0x1;
        constexpr   int PG_TRIG_REF_EN_0_PG_TRIG_REF_EN_OFFSET = 0;
        constexpr   int PG_TRIG_REF_EN_0_PG_TRIG_REF_EN_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_TRIG_STK_EN_0
        constexpr  XDB::REG_ADDR_TYPE PG_TRIG_STK_EN_0 = 0x200710;
        constexpr   XDB::REG_MASK_TYPE PG_TRIG_STK_EN_0_PG_TRIG_STK_EN = 0x1;
        constexpr   int PG_TRIG_STK_EN_0_PG_TRIG_STK_EN_OFFSET = 0;
        constexpr   int PG_TRIG_STK_EN_0_PG_TRIG_STK_EN_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_TRIG_LVM_ADD_EN_0
        constexpr  XDB::REG_ADDR_TYPE PG_TRIG_LVM_ADD_EN_0 = 0x200714;
        constexpr   XDB::REG_MASK_TYPE PG_TRIG_LVM_ADD_EN_0_PG_TRIG_LVM_ADD_EN = 0x1;
        constexpr   int PG_TRIG_LVM_ADD_EN_0_PG_TRIG_LVM_ADD_EN_OFFSET = 0;
        constexpr   int PG_TRIG_LVM_ADD_EN_0_PG_TRIG_LVM_ADD_EN_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_TRIG_MAT_EN_0
        constexpr  XDB::REG_ADDR_TYPE PG_TRIG_MAT_EN_0 = 0x200718;
        constexpr   XDB::REG_MASK_TYPE PG_TRIG_MAT_EN_0_PG_TRIG_MAT_EN = 0x1;
        constexpr   int PG_TRIG_MAT_EN_0_PG_TRIG_MAT_EN_OFFSET = 0;
        constexpr   int PG_TRIG_MAT_EN_0_PG_TRIG_MAT_EN_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_TRIG_LVM_CYC_EN_0
        constexpr  XDB::REG_ADDR_TYPE PG_TRIG_LVM_CYC_EN_0 = 0x20071c;
        constexpr   XDB::REG_MASK_TYPE PG_TRIG_LVM_CYC_EN_0_PG_TRIG_LVM_CYC_EN = 0x1;
        constexpr   int PG_TRIG_LVM_CYC_EN_0_PG_TRIG_LVM_CYC_EN_OFFSET = 0;
        constexpr   int PG_TRIG_LVM_CYC_EN_0_PG_TRIG_LVM_CYC_EN_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_TRIG_ADD_M_EN_0
        constexpr  XDB::REG_ADDR_TYPE PG_TRIG_ADD_M_EN_0 = 0x200720;
        constexpr   XDB::REG_MASK_TYPE PG_TRIG_ADD_M_EN_0_PG_TRIG_ADD_M_EN = 0x1;
        constexpr   int PG_TRIG_ADD_M_EN_0_PG_TRIG_ADD_M_EN_OFFSET = 0;
        constexpr   int PG_TRIG_ADD_M_EN_0_PG_TRIG_ADD_M_EN_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_TRIG_ADD_N_EN_0
        constexpr  XDB::REG_ADDR_TYPE PG_TRIG_ADD_N_EN_0 = 0x200724;
        constexpr   XDB::REG_MASK_TYPE PG_TRIG_ADD_N_EN_0_PG_TRIG_ADD_N_EN = 0x1;
        constexpr   int PG_TRIG_ADD_N_EN_0_PG_TRIG_ADD_N_EN_OFFSET = 0;
        constexpr   int PG_TRIG_ADD_N_EN_0_PG_TRIG_ADD_N_EN_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_TRIG_DAT_M_EN_0
        constexpr  XDB::REG_ADDR_TYPE PG_TRIG_DAT_M_EN_0 = 0x200728;
        constexpr   XDB::REG_MASK_TYPE PG_TRIG_DAT_M_EN_0_PG_TRIG_DAT_M_EN = 0x1;
        constexpr   int PG_TRIG_DAT_M_EN_0_PG_TRIG_DAT_M_EN_OFFSET = 0;
        constexpr   int PG_TRIG_DAT_M_EN_0_PG_TRIG_DAT_M_EN_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_TRIG_DAT_N_EN_0
        constexpr  XDB::REG_ADDR_TYPE PG_TRIG_DAT_N_EN_0 = 0x20072c;
        constexpr   XDB::REG_MASK_TYPE PG_TRIG_DAT_N_EN_0_PG_TRIG_DAT_N_EN = 0x1;
        constexpr   int PG_TRIG_DAT_N_EN_0_PG_TRIG_DAT_N_EN_OFFSET = 0;
        constexpr   int PG_TRIG_DAT_N_EN_0_PG_TRIG_DAT_N_EN_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_HST_MOD_STV_0
        constexpr  XDB::REG_ADDR_TYPE PG_HST_MOD_STV_0 = 0x200730;
        constexpr   XDB::REG_MASK_TYPE PG_HST_MOD_STV_0_PG_HST_MOD_STV = 0x1;
        constexpr   int PG_HST_MOD_STV_0_PG_HST_MOD_STV_OFFSET = 0;
        constexpr   int PG_HST_MOD_STV_0_PG_HST_MOD_STV_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_HST_MOD_SOF_0
        constexpr  XDB::REG_ADDR_TYPE PG_HST_MOD_SOF_0 = 0x200734;
        constexpr   XDB::REG_MASK_TYPE PG_HST_MOD_SOF_0_PG_HST_MOD_SOF = 0x1;
        constexpr   int PG_HST_MOD_SOF_0_PG_HST_MOD_SOF_OFFSET = 0;
        constexpr   int PG_HST_MOD_SOF_0_PG_HST_MOD_SOF_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_ARM_MOD_0
        constexpr  XDB::REG_ADDR_TYPE PG_ARM_MOD_0 = 0x200738;
        constexpr   XDB::REG_MASK_TYPE PG_ARM_MOD_0_PG_ARM_MOD = 0x1;
        constexpr   int PG_ARM_MOD_0_PG_ARM_MOD_OFFSET = 0;
        constexpr   int PG_ARM_MOD_0_PG_ARM_MOD_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_TRIG_MOD_0
        constexpr  XDB::REG_ADDR_TYPE PG_TRIG_MOD_0 = 0x20073c;
        constexpr   XDB::REG_MASK_TYPE PG_TRIG_MOD_0_PG_TRIG_MOD = 0x1;
        constexpr   int PG_TRIG_MOD_0_PG_TRIG_MOD_OFFSET = 0;
        constexpr   int PG_TRIG_MOD_0_PG_TRIG_MOD_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_HST_STOP_CNTR_0
        constexpr  XDB::REG_ADDR_TYPE PG_HST_STOP_CNTR_0 = 0x200740;
        constexpr   XDB::REG_MASK_TYPE PG_HST_STOP_CNTR_0_PG_HST_STOP_CNTR = 0x3f;
        constexpr   int PG_HST_STOP_CNTR_0_PG_HST_STOP_CNTR_OFFSET = 0;
        constexpr   int PG_HST_STOP_CNTR_0_PG_HST_STOP_CNTR_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_TRIG_SF_EN_0
        constexpr  XDB::REG_ADDR_TYPE PG_TRIG_SF_EN_0 = 0x200744;
        constexpr   XDB::REG_MASK_TYPE PG_TRIG_SF_EN_0_PG_TRIG_SF_EN = 0x1;
        constexpr   int PG_TRIG_SF_EN_0_PG_TRIG_SF_EN_OFFSET = 0;
        constexpr   int PG_TRIG_SF_EN_0_PG_TRIG_SF_EN_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_DBG_CMP_0
        constexpr  XDB::REG_ADDR_TYPE PG_DBG_CMP_0 = 0x200748;
        constexpr   XDB::REG_MASK_TYPE PG_DBG_CMP_0_PG_DBG_CMP = 0xffffffff;
        constexpr   int PG_DBG_CMP_0_PG_DBG_CMP_OFFSET = 0;
        constexpr   int PG_DBG_CMP_0_PG_DBG_CMP_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_DBG_MOD_0
        constexpr  XDB::REG_ADDR_TYPE PG_DBG_MOD_0 = 0x20074c;
        constexpr   XDB::REG_MASK_TYPE PG_DBG_MOD_0_PG_DBG_LC0 = 0x1;
        constexpr   int PG_DBG_MOD_0_PG_DBG_LC0_OFFSET = 0;
        constexpr   int PG_DBG_MOD_0_PG_DBG_LC0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_DBG_MOD_0_PG_DBG_LC1 = 0x2;
        constexpr   int PG_DBG_MOD_0_PG_DBG_LC1_OFFSET = 1;
        constexpr   int PG_DBG_MOD_0_PG_DBG_LC1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_DBG_MOD_0_PG_DBG_LC2 = 0x4;
        constexpr   int PG_DBG_MOD_0_PG_DBG_LC2_OFFSET = 2;
        constexpr   int PG_DBG_MOD_0_PG_DBG_LC2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_DBG_MOD_0_PG_DBG_LC3 = 0x8;
        constexpr   int PG_DBG_MOD_0_PG_DBG_LC3_OFFSET = 3;
        constexpr   int PG_DBG_MOD_0_PG_DBG_LC3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_DBG_MOD_0_PG_DBG_RPT = 0x10;
        constexpr   int PG_DBG_MOD_0_PG_DBG_RPT_OFFSET = 4;
        constexpr   int PG_DBG_MOD_0_PG_DBG_RPT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_DBG_MOD_0_PG_DBG_MAT = 0x20;
        constexpr   int PG_DBG_MOD_0_PG_DBG_MAT_OFFSET = 5;
        constexpr   int PG_DBG_MOD_0_PG_DBG_MAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_DBG_MOD_0_PG_DBG_REF = 0x40;
        constexpr   int PG_DBG_MOD_0_PG_DBG_REF_OFFSET = 6;
        constexpr   int PG_DBG_MOD_0_PG_DBG_REF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_DBG_MOD_0_PG_DBG_LVM_CYC = 0x80;
        constexpr   int PG_DBG_MOD_0_PG_DBG_LVM_CYC_OFFSET = 7;
        constexpr   int PG_DBG_MOD_0_PG_DBG_LVM_CYC_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_DG_MX_COIN_IN_X_M_0
        constexpr  XDB::REG_ADDR_TYPE PG_DG_MX_COIN_IN_X_M_0 = 0x200a00;
        constexpr   XDB::REG_MASK_TYPE PG_DG_MX_COIN_IN_X_M_0_PG_DG_MX_COIN_IN_X_M = 0x3f;
        constexpr   int PG_DG_MX_COIN_IN_X_M_0_PG_DG_MX_COIN_IN_X_M_OFFSET = 0;
        constexpr   int PG_DG_MX_COIN_IN_X_M_0_PG_DG_MX_COIN_IN_X_M_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_DG_MX_COIN_IN_Y_M_0
        constexpr  XDB::REG_ADDR_TYPE PG_DG_MX_COIN_IN_Y_M_0 = 0x200a40;
        constexpr   XDB::REG_MASK_TYPE PG_DG_MX_COIN_IN_Y_M_0_PG_DG_MX_COIN_IN_Y_M = 0x3f;
        constexpr   int PG_DG_MX_COIN_IN_Y_M_0_PG_DG_MX_COIN_IN_Y_M_OFFSET = 0;
        constexpr   int PG_DG_MX_COIN_IN_Y_M_0_PG_DG_MX_COIN_IN_Y_M_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_DG_MX_IN_J_M_0
        constexpr  XDB::REG_ADDR_TYPE PG_DG_MX_IN_J_M_0 = 0x200b00;
        constexpr   XDB::REG_MASK_TYPE PG_DG_MX_IN_J_M_0_PG_DG_MX_IN_J_M = 0x3f;
        constexpr   int PG_DG_MX_IN_J_M_0_PG_DG_MX_IN_J_M_OFFSET = 0;
        constexpr   int PG_DG_MX_IN_J_M_0_PG_DG_MX_IN_J_M_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_DG_MX_IN_K_M_0
        constexpr  XDB::REG_ADDR_TYPE PG_DG_MX_IN_K_M_0 = 0x200c00;
        constexpr   XDB::REG_MASK_TYPE PG_DG_MX_IN_K_M_0_PG_DG_MX_IN_K_M = 0x3f;
        constexpr   int PG_DG_MX_IN_K_M_0_PG_DG_MX_IN_K_M_OFFSET = 0;
        constexpr   int PG_DG_MX_IN_K_M_0_PG_DG_MX_IN_K_M_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_TP_MX_M_0
        constexpr  XDB::REG_ADDR_TYPE PG_TP_MX_M_0 = 0x200d00;
        constexpr   XDB::REG_MASK_TYPE PG_TP_MX_M_0_PG_TP_MX_M = 0x3f;
        constexpr   int PG_TP_MX_M_0_PG_TP_MX_M_OFFSET = 0;
        constexpr   int PG_TP_MX_M_0_PG_TP_MX_M_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_DG_MX_COIN_IN_X_N_0
        constexpr  XDB::REG_ADDR_TYPE PG_DG_MX_COIN_IN_X_N_0 = 0x200d40;
        constexpr   XDB::REG_MASK_TYPE PG_DG_MX_COIN_IN_X_N_0_PG_DG_MX_COIN_IN_X_N = 0x3f;
        constexpr   int PG_DG_MX_COIN_IN_X_N_0_PG_DG_MX_COIN_IN_X_N_OFFSET = 0;
        constexpr   int PG_DG_MX_COIN_IN_X_N_0_PG_DG_MX_COIN_IN_X_N_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_DG_MX_COIN_IN_Y_N_0
        constexpr  XDB::REG_ADDR_TYPE PG_DG_MX_COIN_IN_Y_N_0 = 0x200d80;
        constexpr   XDB::REG_MASK_TYPE PG_DG_MX_COIN_IN_Y_N_0_PG_DG_MX_COIN_IN_Y_N = 0x3f;
        constexpr   int PG_DG_MX_COIN_IN_Y_N_0_PG_DG_MX_COIN_IN_Y_N_OFFSET = 0;
        constexpr   int PG_DG_MX_COIN_IN_Y_N_0_PG_DG_MX_COIN_IN_Y_N_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_DG_MX_IN_J_N_0
        constexpr  XDB::REG_ADDR_TYPE PG_DG_MX_IN_J_N_0 = 0x200e00;
        constexpr   XDB::REG_MASK_TYPE PG_DG_MX_IN_J_N_0_PG_DG_MX_IN_J_N = 0x3f;
        constexpr   int PG_DG_MX_IN_J_N_0_PG_DG_MX_IN_J_N_OFFSET = 0;
        constexpr   int PG_DG_MX_IN_J_N_0_PG_DG_MX_IN_J_N_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_DG_MX_IN_K_N_0
        constexpr  XDB::REG_ADDR_TYPE PG_DG_MX_IN_K_N_0 = 0x201000;
        constexpr   XDB::REG_MASK_TYPE PG_DG_MX_IN_K_N_0_PG_DG_MX_IN_K_N = 0x3f;
        constexpr   int PG_DG_MX_IN_K_N_0_PG_DG_MX_IN_K_N_OFFSET = 0;
        constexpr   int PG_DG_MX_IN_K_N_0_PG_DG_MX_IN_K_N_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_TP_MX_N_0
        constexpr  XDB::REG_ADDR_TYPE PG_TP_MX_N_0 = 0x201200;
        constexpr   XDB::REG_MASK_TYPE PG_TP_MX_N_0_PG_TP_MX_N = 0x3f;
        constexpr   int PG_TP_MX_N_0_PG_TP_MX_N_OFFSET = 0;
        constexpr   int PG_TP_MX_N_0_PG_TP_MX_N_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_DBM_ADD_MX_0
        constexpr  XDB::REG_ADDR_TYPE PG_DBM_ADD_MX_0 = 0x201300;
        constexpr   XDB::REG_MASK_TYPE PG_DBM_ADD_MX_0_PG_DBM_ADD_MX = 0x3f;
        constexpr   int PG_DBM_ADD_MX_0_PG_DBM_ADD_MX_OFFSET = 0;
        constexpr   int PG_DBM_ADD_MX_0_PG_DBM_ADD_MX_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_DBM_ADD_SRC_0
        constexpr  XDB::REG_ADDR_TYPE PG_DBM_ADD_SRC_0 = 0x201400;
        constexpr   XDB::REG_MASK_TYPE PG_DBM_ADD_SRC_0_PG_DBM_ADD_SRC = 0x3;
        constexpr   int PG_DBM_ADD_SRC_0_PG_DBM_ADD_SRC_OFFSET = 0;
        constexpr   int PG_DBM_ADD_SRC_0_PG_DBM_ADD_SRC_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_DBM_ADD_MIN_0
        constexpr  XDB::REG_ADDR_TYPE PG_DBM_ADD_MIN_0 = 0x201404;
        constexpr   XDB::REG_MASK_TYPE PG_DBM_ADD_MIN_0_PG_DBM_ADD_MIN = 0xffffffff;
        constexpr   int PG_DBM_ADD_MIN_0_PG_DBM_ADD_MIN_OFFSET = 0;
        constexpr   int PG_DBM_ADD_MIN_0_PG_DBM_ADD_MIN_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_DBM_ADD_MAX_0
        constexpr  XDB::REG_ADDR_TYPE PG_DBM_ADD_MAX_0 = 0x201408;
        constexpr   XDB::REG_MASK_TYPE PG_DBM_ADD_MAX_0_PG_DBM_ADD_MAX = 0xffffffff;
        constexpr   int PG_DBM_ADD_MAX_0_PG_DBM_ADD_MAX_OFFSET = 0;
        constexpr   int PG_DBM_ADD_MAX_0_PG_DBM_ADD_MAX_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_SCOP_MX_0
        constexpr  XDB::REG_ADDR_TYPE PG_SCOP_MX_0 = 0x20140c;
        constexpr   XDB::REG_MASK_TYPE PG_SCOP_MX_0_PG_SCOP_MX = 0xf;
        constexpr   int PG_SCOP_MX_0_PG_SCOP_MX_OFFSET = 0;
        constexpr   int PG_SCOP_MX_0_PG_SCOP_MX_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::TG_DBG_SW_CFG_0
        constexpr  XDB::REG_ADDR_TYPE TG_DBG_SW_CFG_0 = 0x201410;
        constexpr   XDB::REG_MASK_TYPE TG_DBG_SW_CFG_0_TG_SW_TIM = 0xf;
        constexpr   int TG_DBG_SW_CFG_0_TG_SW_TIM_OFFSET = 0;
        constexpr   int TG_DBG_SW_CFG_0_TG_SW_TIM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_DBG_SW_CFG_0_TG_SW_PW = 0xf0;
        constexpr   int TG_DBG_SW_CFG_0_TG_SW_PW_OFFSET = 4;
        constexpr   int TG_DBG_SW_CFG_0_TG_SW_PW_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_COM_RAM_ADD_CNTR_0
        constexpr  XDB::REG_ADDR_TYPE PG_COM_RAM_ADD_CNTR_0 = 0x201418;
        constexpr   XDB::REG_MASK_TYPE PG_COM_RAM_ADD_CNTR_0_PG_COM_RAM_ADD_CNTR = 0x3ff;
        constexpr   int PG_COM_RAM_ADD_CNTR_0_PG_COM_RAM_ADD_CNTR_OFFSET = 0;
        constexpr   int PG_COM_RAM_ADD_CNTR_0_PG_COM_RAM_ADD_CNTR_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_STAT_0
        constexpr  XDB::REG_ADDR_TYPE PG_STAT_0 = 0x201424;
        constexpr   XDB::REG_MASK_TYPE PG_STAT_0_PG_BUSY = 0x1;
        constexpr   int PG_STAT_0_PG_BUSY_OFFSET = 0;
        constexpr   int PG_STAT_0_PG_BUSY_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_SET_FLG0_0
        constexpr  XDB::REG_ADDR_TYPE PG_SET_FLG0_0 = 0x201428;
        constexpr   XDB::REG_MASK_TYPE PG_SET_FLG0_0_PG_SET_FLG0 = 0xffffffff;
        constexpr   int PG_SET_FLG0_0_PG_SET_FLG0_OFFSET = 0;
        constexpr   int PG_SET_FLG0_0_PG_SET_FLG0_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_SET_FLG1_0
        constexpr  XDB::REG_ADDR_TYPE PG_SET_FLG1_0 = 0x20142c;
        constexpr   XDB::REG_MASK_TYPE PG_SET_FLG1_0_PG_SET_FLG1 = 0xff;
        constexpr   int PG_SET_FLG1_0_PG_SET_FLG1_OFFSET = 0;
        constexpr   int PG_SET_FLG1_0_PG_SET_FLG1_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CLR_FLG0_0
        constexpr  XDB::REG_ADDR_TYPE PG_CLR_FLG0_0 = 0x201430;
        constexpr   XDB::REG_MASK_TYPE PG_CLR_FLG0_0_PG_CLR_FLG0 = 0xffffffff;
        constexpr   int PG_CLR_FLG0_0_PG_CLR_FLG0_OFFSET = 0;
        constexpr   int PG_CLR_FLG0_0_PG_CLR_FLG0_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CLR_FLG1_0
        constexpr  XDB::REG_ADDR_TYPE PG_CLR_FLG1_0 = 0x201434;
        constexpr   XDB::REG_MASK_TYPE PG_CLR_FLG1_0_PG_CLR_FLG1 = 0xff;
        constexpr   int PG_CLR_FLG1_0_PG_CLR_FLG1_OFFSET = 0;
        constexpr   int PG_CLR_FLG1_0_PG_CLR_FLG1_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_EM_FF_DAT_MX0_0
        constexpr  XDB::REG_ADDR_TYPE PG_EM_FF_DAT_MX0_0 = 0x201490;
        constexpr   XDB::REG_MASK_TYPE PG_EM_FF_DAT_MX0_0_PG_EM_DGM_DBM0_MX0 = 0x3;
        constexpr   int PG_EM_FF_DAT_MX0_0_PG_EM_DGM_DBM0_MX0_OFFSET = 0;
        constexpr   int PG_EM_FF_DAT_MX0_0_PG_EM_DGM_DBM0_MX0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_EM_FF_DAT_MX0_0_PG_EM_DGN_DBM0_MX0 = 0xc;
        constexpr   int PG_EM_FF_DAT_MX0_0_PG_EM_DGN_DBM0_MX0_OFFSET = 2;
        constexpr   int PG_EM_FF_DAT_MX0_0_PG_EM_DGN_DBM0_MX0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_EM_FF_DAT_MX0_0_PG_EM_DGM_DBM1_MX0 = 0x30;
        constexpr   int PG_EM_FF_DAT_MX0_0_PG_EM_DGM_DBM1_MX0_OFFSET = 4;
        constexpr   int PG_EM_FF_DAT_MX0_0_PG_EM_DGM_DBM1_MX0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_EM_FF_DAT_MX0_0_PG_EM_DGN_DBM1_MX0 = 0xc0;
        constexpr   int PG_EM_FF_DAT_MX0_0_PG_EM_DGN_DBM1_MX0_OFFSET = 6;
        constexpr   int PG_EM_FF_DAT_MX0_0_PG_EM_DGN_DBM1_MX0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_EM_FF_DAT_MX0_0_PG_EM_LVM_M_MX0 = 0x300;
        constexpr   int PG_EM_FF_DAT_MX0_0_PG_EM_LVM_M_MX0_OFFSET = 8;
        constexpr   int PG_EM_FF_DAT_MX0_0_PG_EM_LVM_M_MX0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_EM_FF_DAT_MX0_0_PG_EM_LVM_N_MX0 = 0xc00;
        constexpr   int PG_EM_FF_DAT_MX0_0_PG_EM_LVM_N_MX0_OFFSET = 10;
        constexpr   int PG_EM_FF_DAT_MX0_0_PG_EM_LVM_N_MX0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_EM_FF_DAT_MX0_0_PG_EM_LVM_O_MX0 = 0x3000;
        constexpr   int PG_EM_FF_DAT_MX0_0_PG_EM_LVM_O_MX0_OFFSET = 12;
        constexpr   int PG_EM_FF_DAT_MX0_0_PG_EM_LVM_O_MX0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_EM_FF_DAT_MX0_0_PG_EM_LVM_P_MX0 = 0xc000;
        constexpr   int PG_EM_FF_DAT_MX0_0_PG_EM_LVM_P_MX0_OFFSET = 14;
        constexpr   int PG_EM_FF_DAT_MX0_0_PG_EM_LVM_P_MX0_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_EM_FF_DAT_MX1_0
        constexpr  XDB::REG_ADDR_TYPE PG_EM_FF_DAT_MX1_0 = 0x201494;
        constexpr   XDB::REG_MASK_TYPE PG_EM_FF_DAT_MX1_0_PG_EM_DGM_DBM0_MX1 = 0x3;
        constexpr   int PG_EM_FF_DAT_MX1_0_PG_EM_DGM_DBM0_MX1_OFFSET = 0;
        constexpr   int PG_EM_FF_DAT_MX1_0_PG_EM_DGM_DBM0_MX1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_EM_FF_DAT_MX1_0_PG_EM_DGN_DBM0_MX1 = 0xc;
        constexpr   int PG_EM_FF_DAT_MX1_0_PG_EM_DGN_DBM0_MX1_OFFSET = 2;
        constexpr   int PG_EM_FF_DAT_MX1_0_PG_EM_DGN_DBM0_MX1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_EM_FF_DAT_MX1_0_PG_EM_DGM_DBM1_MX1 = 0x30;
        constexpr   int PG_EM_FF_DAT_MX1_0_PG_EM_DGM_DBM1_MX1_OFFSET = 4;
        constexpr   int PG_EM_FF_DAT_MX1_0_PG_EM_DGM_DBM1_MX1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_EM_FF_DAT_MX1_0_PG_EM_DGN_DBM1_MX1 = 0xc0;
        constexpr   int PG_EM_FF_DAT_MX1_0_PG_EM_DGN_DBM1_MX1_OFFSET = 6;
        constexpr   int PG_EM_FF_DAT_MX1_0_PG_EM_DGN_DBM1_MX1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_EM_FF_DAT_MX1_0_PG_EM_LVM_M_MX1 = 0x300;
        constexpr   int PG_EM_FF_DAT_MX1_0_PG_EM_LVM_M_MX1_OFFSET = 8;
        constexpr   int PG_EM_FF_DAT_MX1_0_PG_EM_LVM_M_MX1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_EM_FF_DAT_MX1_0_PG_EM_LVM_N_MX1 = 0xc00;
        constexpr   int PG_EM_FF_DAT_MX1_0_PG_EM_LVM_N_MX1_OFFSET = 10;
        constexpr   int PG_EM_FF_DAT_MX1_0_PG_EM_LVM_N_MX1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_EM_FF_DAT_MX1_0_PG_EM_LVM_O_MX1 = 0x3000;
        constexpr   int PG_EM_FF_DAT_MX1_0_PG_EM_LVM_O_MX1_OFFSET = 12;
        constexpr   int PG_EM_FF_DAT_MX1_0_PG_EM_LVM_O_MX1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_EM_FF_DAT_MX1_0_PG_EM_LVM_P_MX1 = 0xc000;
        constexpr   int PG_EM_FF_DAT_MX1_0_PG_EM_LVM_P_MX1_OFFSET = 14;
        constexpr   int PG_EM_FF_DAT_MX1_0_PG_EM_LVM_P_MX1_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_EM_FF_DAT_MX2_0
        constexpr  XDB::REG_ADDR_TYPE PG_EM_FF_DAT_MX2_0 = 0x201498;
        constexpr   XDB::REG_MASK_TYPE PG_EM_FF_DAT_MX2_0_PG_EM_DGM_DBM0_MX2 = 0x3;
        constexpr   int PG_EM_FF_DAT_MX2_0_PG_EM_DGM_DBM0_MX2_OFFSET = 0;
        constexpr   int PG_EM_FF_DAT_MX2_0_PG_EM_DGM_DBM0_MX2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_EM_FF_DAT_MX2_0_PG_EM_DGN_DBM0_MX2 = 0xc;
        constexpr   int PG_EM_FF_DAT_MX2_0_PG_EM_DGN_DBM0_MX2_OFFSET = 2;
        constexpr   int PG_EM_FF_DAT_MX2_0_PG_EM_DGN_DBM0_MX2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_EM_FF_DAT_MX2_0_PG_EM_DGM_DBM1_MX2 = 0x30;
        constexpr   int PG_EM_FF_DAT_MX2_0_PG_EM_DGM_DBM1_MX2_OFFSET = 4;
        constexpr   int PG_EM_FF_DAT_MX2_0_PG_EM_DGM_DBM1_MX2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_EM_FF_DAT_MX2_0_PG_EM_DGN_DBM1_MX2 = 0xc0;
        constexpr   int PG_EM_FF_DAT_MX2_0_PG_EM_DGN_DBM1_MX2_OFFSET = 6;
        constexpr   int PG_EM_FF_DAT_MX2_0_PG_EM_DGN_DBM1_MX2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_EM_FF_DAT_MX2_0_PG_EM_LVM_M_MX2 = 0x300;
        constexpr   int PG_EM_FF_DAT_MX2_0_PG_EM_LVM_M_MX2_OFFSET = 8;
        constexpr   int PG_EM_FF_DAT_MX2_0_PG_EM_LVM_M_MX2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_EM_FF_DAT_MX2_0_PG_EM_LVM_N_MX2 = 0xc00;
        constexpr   int PG_EM_FF_DAT_MX2_0_PG_EM_LVM_N_MX2_OFFSET = 10;
        constexpr   int PG_EM_FF_DAT_MX2_0_PG_EM_LVM_N_MX2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_EM_FF_DAT_MX2_0_PG_EM_LVM_O_MX2 = 0x3000;
        constexpr   int PG_EM_FF_DAT_MX2_0_PG_EM_LVM_O_MX2_OFFSET = 12;
        constexpr   int PG_EM_FF_DAT_MX2_0_PG_EM_LVM_O_MX2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_EM_FF_DAT_MX2_0_PG_EM_LVM_P_MX2 = 0xc000;
        constexpr   int PG_EM_FF_DAT_MX2_0_PG_EM_LVM_P_MX2_OFFSET = 14;
        constexpr   int PG_EM_FF_DAT_MX2_0_PG_EM_LVM_P_MX2_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_EM_FF_DAT_MX3_0
        constexpr  XDB::REG_ADDR_TYPE PG_EM_FF_DAT_MX3_0 = 0x20149c;
        constexpr   XDB::REG_MASK_TYPE PG_EM_FF_DAT_MX3_0_PG_EM_DGM_DBM0_MX3 = 0x3;
        constexpr   int PG_EM_FF_DAT_MX3_0_PG_EM_DGM_DBM0_MX3_OFFSET = 0;
        constexpr   int PG_EM_FF_DAT_MX3_0_PG_EM_DGM_DBM0_MX3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_EM_FF_DAT_MX3_0_PG_EM_DGN_DBM0_MX3 = 0xc;
        constexpr   int PG_EM_FF_DAT_MX3_0_PG_EM_DGN_DBM0_MX3_OFFSET = 2;
        constexpr   int PG_EM_FF_DAT_MX3_0_PG_EM_DGN_DBM0_MX3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_EM_FF_DAT_MX3_0_PG_EM_DGM_DBM1_MX3 = 0x30;
        constexpr   int PG_EM_FF_DAT_MX3_0_PG_EM_DGM_DBM1_MX3_OFFSET = 4;
        constexpr   int PG_EM_FF_DAT_MX3_0_PG_EM_DGM_DBM1_MX3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_EM_FF_DAT_MX3_0_PG_EM_DGN_DBM1_MX3 = 0xc0;
        constexpr   int PG_EM_FF_DAT_MX3_0_PG_EM_DGN_DBM1_MX3_OFFSET = 6;
        constexpr   int PG_EM_FF_DAT_MX3_0_PG_EM_DGN_DBM1_MX3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_EM_FF_DAT_MX3_0_PG_EM_LVM_M_MX3 = 0x300;
        constexpr   int PG_EM_FF_DAT_MX3_0_PG_EM_LVM_M_MX3_OFFSET = 8;
        constexpr   int PG_EM_FF_DAT_MX3_0_PG_EM_LVM_M_MX3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_EM_FF_DAT_MX3_0_PG_EM_LVM_N_MX3 = 0xc00;
        constexpr   int PG_EM_FF_DAT_MX3_0_PG_EM_LVM_N_MX3_OFFSET = 10;
        constexpr   int PG_EM_FF_DAT_MX3_0_PG_EM_LVM_N_MX3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_EM_FF_DAT_MX3_0_PG_EM_LVM_O_MX3 = 0x3000;
        constexpr   int PG_EM_FF_DAT_MX3_0_PG_EM_LVM_O_MX3_OFFSET = 12;
        constexpr   int PG_EM_FF_DAT_MX3_0_PG_EM_LVM_O_MX3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_EM_FF_DAT_MX3_0_PG_EM_LVM_P_MX3 = 0xc000;
        constexpr   int PG_EM_FF_DAT_MX3_0_PG_EM_LVM_P_MX3_OFFSET = 14;
        constexpr   int PG_EM_FF_DAT_MX3_0_PG_EM_LVM_P_MX3_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_EM_FF_ES_MX0_0
        constexpr  XDB::REG_ADDR_TYPE PG_EM_FF_ES_MX0_0 = 0x2014a0;
        constexpr   XDB::REG_MASK_TYPE PG_EM_FF_ES_MX0_0_PG_EM_FF_ES_MX0 = 0x1;
        constexpr   int PG_EM_FF_ES_MX0_0_PG_EM_FF_ES_MX0_OFFSET = 0;
        constexpr   int PG_EM_FF_ES_MX0_0_PG_EM_FF_ES_MX0_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_EM_FF_ES_MX1_0
        constexpr  XDB::REG_ADDR_TYPE PG_EM_FF_ES_MX1_0 = 0x2014a4;
        constexpr   XDB::REG_MASK_TYPE PG_EM_FF_ES_MX1_0_PG_EM_FF_ES_MX1 = 0x1;
        constexpr   int PG_EM_FF_ES_MX1_0_PG_EM_FF_ES_MX1_OFFSET = 0;
        constexpr   int PG_EM_FF_ES_MX1_0_PG_EM_FF_ES_MX1_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_EM_FF_ES_MX2_0
        constexpr  XDB::REG_ADDR_TYPE PG_EM_FF_ES_MX2_0 = 0x2014a8;
        constexpr   XDB::REG_MASK_TYPE PG_EM_FF_ES_MX2_0_PG_EM_FF_ES_MX2 = 0x1;
        constexpr   int PG_EM_FF_ES_MX2_0_PG_EM_FF_ES_MX2_OFFSET = 0;
        constexpr   int PG_EM_FF_ES_MX2_0_PG_EM_FF_ES_MX2_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_EM_FF_ES_MX3_0
        constexpr  XDB::REG_ADDR_TYPE PG_EM_FF_ES_MX3_0 = 0x2014ac;
        constexpr   XDB::REG_MASK_TYPE PG_EM_FF_ES_MX3_0_PG_EM_FF_ES_MX3 = 0x1;
        constexpr   int PG_EM_FF_ES_MX3_0_PG_EM_FF_ES_MX3_OFFSET = 0;
        constexpr   int PG_EM_FF_ES_MX3_0_PG_EM_FF_ES_MX3_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_EM0_MAIN_DAT_MOD_0
        constexpr  XDB::REG_ADDR_TYPE PG_EM0_MAIN_DAT_MOD_0 = 0x201480;
        constexpr   XDB::REG_MASK_TYPE PG_EM0_MAIN_DAT_MOD_0_PG_EM0_MAIN_DAT_MOD = 0x7;
        constexpr   int PG_EM0_MAIN_DAT_MOD_0_PG_EM0_MAIN_DAT_MOD_OFFSET = 0;
        constexpr   int PG_EM0_MAIN_DAT_MOD_0_PG_EM0_MAIN_DAT_MOD_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_EM0_ALT_DAT_MOD_0
        constexpr  XDB::REG_ADDR_TYPE PG_EM0_ALT_DAT_MOD_0 = 0x201484;
        constexpr   XDB::REG_MASK_TYPE PG_EM0_ALT_DAT_MOD_0_PG_EM0_ALT_DAT_MOD = 0x7;
        constexpr   int PG_EM0_ALT_DAT_MOD_0_PG_EM0_ALT_DAT_MOD_OFFSET = 0;
        constexpr   int PG_EM0_ALT_DAT_MOD_0_PG_EM0_ALT_DAT_MOD_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_EM1_MAIN_DAT_MOD_0
        constexpr  XDB::REG_ADDR_TYPE PG_EM1_MAIN_DAT_MOD_0 = 0x201488;
        constexpr   XDB::REG_MASK_TYPE PG_EM1_MAIN_DAT_MOD_0_PG_EM1_MAIN_DAT_MOD = 0x7;
        constexpr   int PG_EM1_MAIN_DAT_MOD_0_PG_EM1_MAIN_DAT_MOD_OFFSET = 0;
        constexpr   int PG_EM1_MAIN_DAT_MOD_0_PG_EM1_MAIN_DAT_MOD_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_EM1_ALT_DAT_MOD_0
        constexpr  XDB::REG_ADDR_TYPE PG_EM1_ALT_DAT_MOD_0 = 0x20148c;
        constexpr   XDB::REG_MASK_TYPE PG_EM1_ALT_DAT_MOD_0_PG_EM1_ALT_DAT_MOD = 0x7;
        constexpr   int PG_EM1_ALT_DAT_MOD_0_PG_EM1_ALT_DAT_MOD_OFFSET = 0;
        constexpr   int PG_EM1_ALT_DAT_MOD_0_PG_EM1_ALT_DAT_MOD_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_EM_MAIN_ADD_MOD_0
        constexpr  XDB::REG_ADDR_TYPE PG_EM_MAIN_ADD_MOD_0 = 0x2014b8;
        constexpr   XDB::REG_MASK_TYPE PG_EM_MAIN_ADD_MOD_0_PG_EM_MAIN_ADD_MOD = 0x7;
        constexpr   int PG_EM_MAIN_ADD_MOD_0_PG_EM_MAIN_ADD_MOD_OFFSET = 0;
        constexpr   int PG_EM_MAIN_ADD_MOD_0_PG_EM_MAIN_ADD_MOD_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_EM_ALT_ADD_MOD_0
        constexpr  XDB::REG_ADDR_TYPE PG_EM_ALT_ADD_MOD_0 = 0x2014bc;
        constexpr   XDB::REG_MASK_TYPE PG_EM_ALT_ADD_MOD_0_PG_EM_ALT_ADD_MOD = 0x7;
        constexpr   int PG_EM_ALT_ADD_MOD_0_PG_EM_ALT_ADD_MOD_OFFSET = 0;
        constexpr   int PG_EM_ALT_ADD_MOD_0_PG_EM_ALT_ADD_MOD_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::TG_OUT_MX_A_0
        constexpr  XDB::REG_ADDR_TYPE TG_OUT_MX_A_0 = 0x2014c0;
        constexpr   XDB::REG_MASK_TYPE TG_OUT_MX_A_0_TG_OUT_MX_A = 0x7;
        constexpr   int TG_OUT_MX_A_0_TG_OUT_MX_A_OFFSET = 0;
        constexpr   int TG_OUT_MX_A_0_TG_OUT_MX_A_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::TG_OUT_MX_B_0
        constexpr  XDB::REG_ADDR_TYPE TG_OUT_MX_B_0 = 0x2014c4;
        constexpr   XDB::REG_MASK_TYPE TG_OUT_MX_B_0_TG_OUT_MX_B = 0x7;
        constexpr   int TG_OUT_MX_B_0_TG_OUT_MX_B_OFFSET = 0;
        constexpr   int TG_OUT_MX_B_0_TG_OUT_MX_B_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::TG_OUT_MX_C_0
        constexpr  XDB::REG_ADDR_TYPE TG_OUT_MX_C_0 = 0x2014c8;
        constexpr   XDB::REG_MASK_TYPE TG_OUT_MX_C_0_TG_OUT_MX_C = 0x7;
        constexpr   int TG_OUT_MX_C_0_TG_OUT_MX_C_OFFSET = 0;
        constexpr   int TG_OUT_MX_C_0_TG_OUT_MX_C_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::TG_OUT_MX_D_0
        constexpr  XDB::REG_ADDR_TYPE TG_OUT_MX_D_0 = 0x2014cc;
        constexpr   XDB::REG_MASK_TYPE TG_OUT_MX_D_0_TG_OUT_MX_D = 0x7;
        constexpr   int TG_OUT_MX_D_0_TG_OUT_MX_D_OFFSET = 0;
        constexpr   int TG_OUT_MX_D_0_TG_OUT_MX_D_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_TP_SW_M_0
        constexpr  XDB::REG_ADDR_TYPE PG_TP_SW_M_0 = 0x2014dc;
        constexpr   XDB::REG_MASK_TYPE PG_TP_SW_M_0_PG_TP_SW_M = 0x1;
        constexpr   int PG_TP_SW_M_0_PG_TP_SW_M_OFFSET = 0;
        constexpr   int PG_TP_SW_M_0_PG_TP_SW_M_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_TP_SW_O_0
        constexpr  XDB::REG_ADDR_TYPE PG_TP_SW_O_0 = 0x2014e0;
        constexpr   XDB::REG_MASK_TYPE PG_TP_SW_O_0_PG_TP_SW_O = 0x1;
        constexpr   int PG_TP_SW_O_0_PG_TP_SW_O_OFFSET = 0;
        constexpr   int PG_TP_SW_O_0_PG_TP_SW_O_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_TP_SW_N_0
        constexpr  XDB::REG_ADDR_TYPE PG_TP_SW_N_0 = 0x2014e4;
        constexpr   XDB::REG_MASK_TYPE PG_TP_SW_N_0_PG_TP_SW_N = 0x1;
        constexpr   int PG_TP_SW_N_0_PG_TP_SW_N_OFFSET = 0;
        constexpr   int PG_TP_SW_N_0_PG_TP_SW_N_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_TP_SW_P_0
        constexpr  XDB::REG_ADDR_TYPE PG_TP_SW_P_0 = 0x2014e8;
        constexpr   XDB::REG_MASK_TYPE PG_TP_SW_P_0_PG_TP_SW_P = 0x1;
        constexpr   int PG_TP_SW_P_0_PG_TP_SW_P_OFFSET = 0;
        constexpr   int PG_TP_SW_P_0_PG_TP_SW_P_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_DEL_MX_0
        constexpr  XDB::REG_ADDR_TYPE PG_DEL_MX_0 = 0x2014ec;
        constexpr   XDB::REG_MASK_TYPE PG_DEL_MX_0_PG_DEL_MX = 0xf;
        constexpr   int PG_DEL_MX_0_PG_DEL_MX_OFFSET = 0;
        constexpr   int PG_DEL_MX_0_PG_DEL_MX_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_ECR_ADD_SRC_0
        constexpr  XDB::REG_ADDR_TYPE PG_ECR_ADD_SRC_0 = 0x2014f8;
        constexpr   XDB::REG_MASK_TYPE PG_ECR_ADD_SRC_0_PG_ECR_ADD_SRC = 0x1;
        constexpr   int PG_ECR_ADD_SRC_0_PG_ECR_ADD_SRC_OFFSET = 0;
        constexpr   int PG_ECR_ADD_SRC_0_PG_ECR_ADD_SRC_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_ECR_ADD_FF_0
        constexpr  XDB::REG_ADDR_TYPE PG_ECR_ADD_FF_0 = 0x201c00;
        constexpr   XDB::REG_MASK_TYPE PG_ECR_ADD_FF_0_PG_ECR_ADD_FF = 0xffffffff;
        constexpr   int PG_ECR_ADD_FF_0_PG_ECR_ADD_FF_OFFSET = 0;
        constexpr   int PG_ECR_ADD_FF_0_PG_ECR_ADD_FF_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_MAT_FF_EARLY_0
        constexpr  XDB::REG_ADDR_TYPE PG_MAT_FF_EARLY_0 = 0x218400;
        constexpr   XDB::REG_MASK_TYPE PG_MAT_FF_EARLY_0_PG_MAT_FF_EARLY = 0xffff;
        constexpr   int PG_MAT_FF_EARLY_0_PG_MAT_FF_EARLY_OFFSET = 0;
        constexpr   int PG_MAT_FF_EARLY_0_PG_MAT_FF_EARLY_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_MAT_FF_LATE_0
        constexpr  XDB::REG_ADDR_TYPE PG_MAT_FF_LATE_0 = 0x218480;
        constexpr   XDB::REG_MASK_TYPE PG_MAT_FF_LATE_0_PG_MAT_FF_LATE = 0xffff;
        constexpr   int PG_MAT_FF_LATE_0_PG_MAT_FF_LATE_OFFSET = 0;
        constexpr   int PG_MAT_FF_LATE_0_PG_MAT_FF_LATE_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_EM0_DB_FF_A_0
        constexpr  XDB::REG_ADDR_TYPE PG_EM0_DB_FF_A_0 = 0x218800;
        constexpr   XDB::REG_MASK_TYPE PG_EM0_DB_FF_A_0_PG_EM0_DB_FF_A = 0xffffffff;
        constexpr   int PG_EM0_DB_FF_A_0_PG_EM0_DB_FF_A_OFFSET = 0;
        constexpr   int PG_EM0_DB_FF_A_0_PG_EM0_DB_FF_A_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_EM0_DB_FF_AM_0
        constexpr  XDB::REG_ADDR_TYPE PG_EM0_DB_FF_AM_0 = 0x218840;
        constexpr   XDB::REG_MASK_TYPE PG_EM0_DB_FF_AM_0_PG_EM0_DB_FF_AM = 0xffff;
        constexpr   int PG_EM0_DB_FF_AM_0_PG_EM0_DB_FF_AM_OFFSET = 0;
        constexpr   int PG_EM0_DB_FF_AM_0_PG_EM0_DB_FF_AM_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_EM0_DB_FF_B_0
        constexpr  XDB::REG_ADDR_TYPE PG_EM0_DB_FF_B_0 = 0x218880;
        constexpr   XDB::REG_MASK_TYPE PG_EM0_DB_FF_B_0_PG_EM0_DB_FF_B = 0xffffffff;
        constexpr   int PG_EM0_DB_FF_B_0_PG_EM0_DB_FF_B_OFFSET = 0;
        constexpr   int PG_EM0_DB_FF_B_0_PG_EM0_DB_FF_B_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_EM0_DB_FF_BM_0
        constexpr  XDB::REG_ADDR_TYPE PG_EM0_DB_FF_BM_0 = 0x2188c0;
        constexpr   XDB::REG_MASK_TYPE PG_EM0_DB_FF_BM_0_PG_EM0_DB_FF_BM = 0xffff;
        constexpr   int PG_EM0_DB_FF_BM_0_PG_EM0_DB_FF_BM_OFFSET = 0;
        constexpr   int PG_EM0_DB_FF_BM_0_PG_EM0_DB_FF_BM_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_EM1_DB_FF_C_0
        constexpr  XDB::REG_ADDR_TYPE PG_EM1_DB_FF_C_0 = 0x218900;
        constexpr   XDB::REG_MASK_TYPE PG_EM1_DB_FF_C_0_PG_EM1_DB_FF_C = 0xffffffff;
        constexpr   int PG_EM1_DB_FF_C_0_PG_EM1_DB_FF_C_OFFSET = 0;
        constexpr   int PG_EM1_DB_FF_C_0_PG_EM1_DB_FF_C_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_EM1_DB_FF_CM_0
        constexpr  XDB::REG_ADDR_TYPE PG_EM1_DB_FF_CM_0 = 0x218940;
        constexpr   XDB::REG_MASK_TYPE PG_EM1_DB_FF_CM_0_PG_EM1_DB_FF_CM = 0xffff;
        constexpr   int PG_EM1_DB_FF_CM_0_PG_EM1_DB_FF_CM_OFFSET = 0;
        constexpr   int PG_EM1_DB_FF_CM_0_PG_EM1_DB_FF_CM_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_EM1_DB_FF_D_0
        constexpr  XDB::REG_ADDR_TYPE PG_EM1_DB_FF_D_0 = 0x218980;
        constexpr   XDB::REG_MASK_TYPE PG_EM1_DB_FF_D_0_PG_EM1_DB_FF_D = 0xffffffff;
        constexpr   int PG_EM1_DB_FF_D_0_PG_EM1_DB_FF_D_OFFSET = 0;
        constexpr   int PG_EM1_DB_FF_D_0_PG_EM1_DB_FF_D_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_EM1_DB_FF_DM_0
        constexpr  XDB::REG_ADDR_TYPE PG_EM1_DB_FF_DM_0 = 0x2189c0;
        constexpr   XDB::REG_MASK_TYPE PG_EM1_DB_FF_DM_0_PG_EM1_DB_FF_DM = 0xffff;
        constexpr   int PG_EM1_DB_FF_DM_0_PG_EM1_DB_FF_DM_OFFSET = 0;
        constexpr   int PG_EM1_DB_FF_DM_0_PG_EM1_DB_FF_DM_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_EM0_DB_FF_ES_0
        constexpr  XDB::REG_ADDR_TYPE PG_EM0_DB_FF_ES_0 = 0x218a00;
        constexpr   XDB::REG_MASK_TYPE PG_EM0_DB_FF_ES_0_PG_EM0_TS = 0xff;
        constexpr   int PG_EM0_DB_FF_ES_0_PG_EM0_TS_OFFSET = 0;
        constexpr   int PG_EM0_DB_FF_ES_0_PG_EM0_TS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_EM0_DB_FF_ES_0_PG_EM0_FS = 0xff00;
        constexpr   int PG_EM0_DB_FF_ES_0_PG_EM0_FS_OFFSET = 8;
        constexpr   int PG_EM0_DB_FF_ES_0_PG_EM0_FS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_EM0_DB_FF_ES_0_PG_EM0_STV = 0x10000;
        constexpr   int PG_EM0_DB_FF_ES_0_PG_EM0_STV_OFFSET = 16;
        constexpr   int PG_EM0_DB_FF_ES_0_PG_EM0_STV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_EM0_DB_FF_ES_0_PG_EM0_IGNF = 0x20000;
        constexpr   int PG_EM0_DB_FF_ES_0_PG_EM0_IGNF_OFFSET = 17;
        constexpr   int PG_EM0_DB_FF_ES_0_PG_EM0_IGNF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_EM0_DB_FF_ES_0_PG_EM0_SCOP = 0x40000;
        constexpr   int PG_EM0_DB_FF_ES_0_PG_EM0_SCOP_OFFSET = 18;
        constexpr   int PG_EM0_DB_FF_ES_0_PG_EM0_SCOP_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_EM1_DB_FF_ES_0
        constexpr  XDB::REG_ADDR_TYPE PG_EM1_DB_FF_ES_0 = 0x218a40;
        constexpr   XDB::REG_MASK_TYPE PG_EM1_DB_FF_ES_0_PG_EM1_TS = 0xff;
        constexpr   int PG_EM1_DB_FF_ES_0_PG_EM1_TS_OFFSET = 0;
        constexpr   int PG_EM1_DB_FF_ES_0_PG_EM1_TS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_EM1_DB_FF_ES_0_PG_EM1_FS = 0xff00;
        constexpr   int PG_EM1_DB_FF_ES_0_PG_EM1_FS_OFFSET = 8;
        constexpr   int PG_EM1_DB_FF_ES_0_PG_EM1_FS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_EM1_DB_FF_ES_0_PG_EM1_STV = 0x10000;
        constexpr   int PG_EM1_DB_FF_ES_0_PG_EM1_STV_OFFSET = 16;
        constexpr   int PG_EM1_DB_FF_ES_0_PG_EM1_STV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_EM1_DB_FF_ES_0_PG_EM1_IGNF = 0x20000;
        constexpr   int PG_EM1_DB_FF_ES_0_PG_EM1_IGNF_OFFSET = 17;
        constexpr   int PG_EM1_DB_FF_ES_0_PG_EM1_IGNF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_EM1_DB_FF_ES_0_PG_EM1_SCOP = 0x40000;
        constexpr   int PG_EM1_DB_FF_ES_0_PG_EM1_SCOP_OFFSET = 18;
        constexpr   int PG_EM1_DB_FF_ES_0_PG_EM1_SCOP_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_STOP_COND_0
        constexpr  XDB::REG_ADDR_TYPE PG_STOP_COND_0 = 0x2014d0;
        constexpr   XDB::REG_MASK_TYPE PG_STOP_COND_0_PG_STOP_URAM = 0x1;
        constexpr   int PG_STOP_COND_0_PG_STOP_URAM_OFFSET = 0;
        constexpr   int PG_STOP_COND_0_PG_STOP_URAM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_STOP_COND_0_PG_STOP_BRA = 0x2;
        constexpr   int PG_STOP_COND_0_PG_STOP_BRA_OFFSET = 1;
        constexpr   int PG_STOP_COND_0_PG_STOP_BRA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_STOP_COND_0_PG_STOP_NO_BRA = 0x4;
        constexpr   int PG_STOP_COND_0_PG_STOP_NO_BRA_OFFSET = 2;
        constexpr   int PG_STOP_COND_0_PG_STOP_NO_BRA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_STOP_COND_0_PG_STOP_CYC = 0x8;
        constexpr   int PG_STOP_COND_0_PG_STOP_CYC_OFFSET = 3;
        constexpr   int PG_STOP_COND_0_PG_STOP_CYC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_STOP_COND_0_PG_STOP_FAIL = 0x10;
        constexpr   int PG_STOP_COND_0_PG_STOP_FAIL_OFFSET = 4;
        constexpr   int PG_STOP_COND_0_PG_STOP_FAIL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_STOP_COND_0_PG_STOP_MAT = 0x20;
        constexpr   int PG_STOP_COND_0_PG_STOP_MAT_OFFSET = 5;
        constexpr   int PG_STOP_COND_0_PG_STOP_MAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_STOP_COND_0_PG_STOP_MD = 0x40;
        constexpr   int PG_STOP_COND_0_PG_STOP_MD_OFFSET = 6;
        constexpr   int PG_STOP_COND_0_PG_STOP_MD_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_BRA_COND0_0
        constexpr  XDB::REG_ADDR_TYPE PG_BRA_COND0_0 = 0x2014d4;
        constexpr   XDB::REG_MASK_TYPE PG_BRA_COND0_0_PG_BRA_SF = 0x1;
        constexpr   int PG_BRA_COND0_0_PG_BRA_SF_OFFSET = 0;
        constexpr   int PG_BRA_COND0_0_PG_BRA_SF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_BRA_COND0_0_PG_BRA_PF = 0x2;
        constexpr   int PG_BRA_COND0_0_PG_BRA_PF_OFFSET = 1;
        constexpr   int PG_BRA_COND0_0_PG_BRA_PF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_BRA_COND0_0_PG_BRA_LC0 = 0x4;
        constexpr   int PG_BRA_COND0_0_PG_BRA_LC0_OFFSET = 2;
        constexpr   int PG_BRA_COND0_0_PG_BRA_LC0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_BRA_COND0_0_PG_BRA_LC1 = 0x8;
        constexpr   int PG_BRA_COND0_0_PG_BRA_LC1_OFFSET = 3;
        constexpr   int PG_BRA_COND0_0_PG_BRA_LC1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_BRA_COND0_0_PG_BRA_LC2 = 0x10;
        constexpr   int PG_BRA_COND0_0_PG_BRA_LC2_OFFSET = 4;
        constexpr   int PG_BRA_COND0_0_PG_BRA_LC2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_BRA_COND0_0_PG_BRA_LC3 = 0x20;
        constexpr   int PG_BRA_COND0_0_PG_BRA_LC3_OFFSET = 5;
        constexpr   int PG_BRA_COND0_0_PG_BRA_LC3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_BRA_COND0_0_PG_BRA_CG = 0x40;
        constexpr   int PG_BRA_COND0_0_PG_BRA_CG_OFFSET = 6;
        constexpr   int PG_BRA_COND0_0_PG_BRA_CG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_BRA_COND0_0_PG_BRA_FLG = 0x80;
        constexpr   int PG_BRA_COND0_0_PG_BRA_FLG_OFFSET = 7;
        constexpr   int PG_BRA_COND0_0_PG_BRA_FLG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_BRA_COND0_0_PG_BRA_LVM = 0x100;
        constexpr   int PG_BRA_COND0_0_PG_BRA_LVM_OFFSET = 8;
        constexpr   int PG_BRA_COND0_0_PG_BRA_LVM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_BRA_COND0_0_PG_BRA_MAT = 0x200;
        constexpr   int PG_BRA_COND0_0_PG_BRA_MAT_OFFSET = 9;
        constexpr   int PG_BRA_COND0_0_PG_BRA_MAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_BRA_COND0_0_PG_BRA_ANC_BZ = 0x400;
        constexpr   int PG_BRA_COND0_0_PG_BRA_ANC_BZ_OFFSET = 10;
        constexpr   int PG_BRA_COND0_0_PG_BRA_ANC_BZ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_BRA_COND0_0_PG_BRA_DRAM_BZ = 0x800;
        constexpr   int PG_BRA_COND0_0_PG_BRA_DRAM_BZ_OFFSET = 11;
        constexpr   int PG_BRA_COND0_0_PG_BRA_DRAM_BZ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_BRA_COND0_0_PG_BRA_EM0_ECR = 0x1000;
        constexpr   int PG_BRA_COND0_0_PG_BRA_EM0_ECR_OFFSET = 12;
        constexpr   int PG_BRA_COND0_0_PG_BRA_EM0_ECR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_BRA_COND0_0_PG_BRA_EM1_ECR = 0x2000;
        constexpr   int PG_BRA_COND0_0_PG_BRA_EM1_ECR_OFFSET = 13;
        constexpr   int PG_BRA_COND0_0_PG_BRA_EM1_ECR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_BRA_COND0_0_PG_BRA_BLK0 = 0x4000;
        constexpr   int PG_BRA_COND0_0_PG_BRA_BLK0_OFFSET = 14;
        constexpr   int PG_BRA_COND0_0_PG_BRA_BLK0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_BRA_COND0_0_PG_BRA_BLK1 = 0x8000;
        constexpr   int PG_BRA_COND0_0_PG_BRA_BLK1_OFFSET = 15;
        constexpr   int PG_BRA_COND0_0_PG_BRA_BLK1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_BRA_COND0_0_PG_BRA_NO_SF = 0x10000;
        constexpr   int PG_BRA_COND0_0_PG_BRA_NO_SF_OFFSET = 16;
        constexpr   int PG_BRA_COND0_0_PG_BRA_NO_SF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_BRA_COND0_0_PG_BRA_NO_PF = 0x20000;
        constexpr   int PG_BRA_COND0_0_PG_BRA_NO_PF_OFFSET = 17;
        constexpr   int PG_BRA_COND0_0_PG_BRA_NO_PF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_BRA_COND0_0_PG_BRA_NO_LC0 = 0x40000;
        constexpr   int PG_BRA_COND0_0_PG_BRA_NO_LC0_OFFSET = 18;
        constexpr   int PG_BRA_COND0_0_PG_BRA_NO_LC0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_BRA_COND0_0_PG_BRA_NO_LC1 = 0x80000;
        constexpr   int PG_BRA_COND0_0_PG_BRA_NO_LC1_OFFSET = 19;
        constexpr   int PG_BRA_COND0_0_PG_BRA_NO_LC1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_BRA_COND0_0_PG_BRA_NO_LC2 = 0x100000;
        constexpr   int PG_BRA_COND0_0_PG_BRA_NO_LC2_OFFSET = 20;
        constexpr   int PG_BRA_COND0_0_PG_BRA_NO_LC2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_BRA_COND0_0_PG_BRA_NO_LC3 = 0x200000;
        constexpr   int PG_BRA_COND0_0_PG_BRA_NO_LC3_OFFSET = 21;
        constexpr   int PG_BRA_COND0_0_PG_BRA_NO_LC3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_BRA_COND0_0_PG_BRA_NO_CG = 0x400000;
        constexpr   int PG_BRA_COND0_0_PG_BRA_NO_CG_OFFSET = 22;
        constexpr   int PG_BRA_COND0_0_PG_BRA_NO_CG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_BRA_COND0_0_PG_BRA_NO_FLG = 0x800000;
        constexpr   int PG_BRA_COND0_0_PG_BRA_NO_FLG_OFFSET = 23;
        constexpr   int PG_BRA_COND0_0_PG_BRA_NO_FLG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_BRA_COND0_0_PG_BRA_NO_LVM = 0x1000000;
        constexpr   int PG_BRA_COND0_0_PG_BRA_NO_LVM_OFFSET = 24;
        constexpr   int PG_BRA_COND0_0_PG_BRA_NO_LVM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_BRA_COND0_0_PG_BRA_NO_MAT = 0x2000000;
        constexpr   int PG_BRA_COND0_0_PG_BRA_NO_MAT_OFFSET = 25;
        constexpr   int PG_BRA_COND0_0_PG_BRA_NO_MAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_BRA_COND0_0_PG_BRA_NO_ANC_BZ = 0x4000000;
        constexpr   int PG_BRA_COND0_0_PG_BRA_NO_ANC_BZ_OFFSET = 26;
        constexpr   int PG_BRA_COND0_0_PG_BRA_NO_ANC_BZ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_BRA_COND0_0_PG_BRA_NO_DRAM_BZ = 0x8000000;
        constexpr   int PG_BRA_COND0_0_PG_BRA_NO_DRAM_BZ_OFFSET = 27;
        constexpr   int PG_BRA_COND0_0_PG_BRA_NO_DRAM_BZ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_BRA_COND0_0_PG_BRA_NO_EM0_ECR = 0x10000000;
        constexpr   int PG_BRA_COND0_0_PG_BRA_NO_EM0_ECR_OFFSET = 28;
        constexpr   int PG_BRA_COND0_0_PG_BRA_NO_EM0_ECR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_BRA_COND0_0_PG_BRA_NO_EM1_ECR = 0x20000000;
        constexpr   int PG_BRA_COND0_0_PG_BRA_NO_EM1_ECR_OFFSET = 29;
        constexpr   int PG_BRA_COND0_0_PG_BRA_NO_EM1_ECR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_BRA_COND0_0_PG_BRA_NO_BLK0 = 0x40000000;
        constexpr   int PG_BRA_COND0_0_PG_BRA_NO_BLK0_OFFSET = 30;
        constexpr   int PG_BRA_COND0_0_PG_BRA_NO_BLK0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_BRA_COND0_0_PG_BRA_NO_BLK1 = 0x80000000;
        constexpr   int PG_BRA_COND0_0_PG_BRA_NO_BLK1_OFFSET = 31;
        constexpr   int PG_BRA_COND0_0_PG_BRA_NO_BLK1_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_BRA_COND1_0
        constexpr  XDB::REG_ADDR_TYPE PG_BRA_COND1_0 = 0x21c03c;
        constexpr   XDB::REG_MASK_TYPE PG_BRA_COND1_0_PG_BRA_MDF = 0x1;
        constexpr   int PG_BRA_COND1_0_PG_BRA_MDF_OFFSET = 0;
        constexpr   int PG_BRA_COND1_0_PG_BRA_MDF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_BRA_COND1_0_PG_BRA_NO_MDF = 0x2;
        constexpr   int PG_BRA_COND1_0_PG_BRA_NO_MDF_OFFSET = 1;
        constexpr   int PG_BRA_COND1_0_PG_BRA_NO_MDF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_BRA_COND1_0_PG_BRA_INV = 0x4;
        constexpr   int PG_BRA_COND1_0_PG_BRA_INV_OFFSET = 2;
        constexpr   int PG_BRA_COND1_0_PG_BRA_INV_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_ECR_ADD_MX_0
        constexpr  XDB::REG_ADDR_TYPE PG_ECR_ADD_MX_0 = 0x201500;
        constexpr   XDB::REG_MASK_TYPE PG_ECR_ADD_MX_0_PG_ECR_ADD_MX = 0x3f;
        constexpr   int PG_ECR_ADD_MX_0_PG_ECR_ADD_MX_OFFSET = 0;
        constexpr   int PG_ECR_ADD_MX_0_PG_ECR_ADD_MX_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_SCR_RAM_MA_0
        constexpr  XDB::REG_ADDR_TYPE PG_SCR_RAM_MA_0 = 0x204000;
        constexpr   XDB::REG_MASK_TYPE PG_SCR_RAM_MA_0_PG_SCR_RAM_MA = 0x3ff;
        constexpr   int PG_SCR_RAM_MA_0_PG_SCR_RAM_MA_OFFSET = 0;
        constexpr   int PG_SCR_RAM_MA_0_PG_SCR_RAM_MA_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_SCR_RAM_MB_0
        constexpr  XDB::REG_ADDR_TYPE PG_SCR_RAM_MB_0 = 0x205000;
        constexpr   XDB::REG_MASK_TYPE PG_SCR_RAM_MB_0_PG_SCR_RAM_MB = 0x3ff;
        constexpr   int PG_SCR_RAM_MB_0_PG_SCR_RAM_MB_OFFSET = 0;
        constexpr   int PG_SCR_RAM_MB_0_PG_SCR_RAM_MB_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_SCR_RAM_MC_0
        constexpr  XDB::REG_ADDR_TYPE PG_SCR_RAM_MC_0 = 0x206000;
        constexpr   XDB::REG_MASK_TYPE PG_SCR_RAM_MC_0_PG_SCR_RAM_MC = 0x3ff;
        constexpr   int PG_SCR_RAM_MC_0_PG_SCR_RAM_MC_OFFSET = 0;
        constexpr   int PG_SCR_RAM_MC_0_PG_SCR_RAM_MC_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_SCR_RAM_NA_0
        constexpr  XDB::REG_ADDR_TYPE PG_SCR_RAM_NA_0 = 0x207000;
        constexpr   XDB::REG_MASK_TYPE PG_SCR_RAM_NA_0_PG_SCR_RAM_NA = 0x3ff;
        constexpr   int PG_SCR_RAM_NA_0_PG_SCR_RAM_NA_OFFSET = 0;
        constexpr   int PG_SCR_RAM_NA_0_PG_SCR_RAM_NA_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_SCR_RAM_NB_0
        constexpr  XDB::REG_ADDR_TYPE PG_SCR_RAM_NB_0 = 0x208000;
        constexpr   XDB::REG_MASK_TYPE PG_SCR_RAM_NB_0_PG_SCR_RAM_NB = 0x3ff;
        constexpr   int PG_SCR_RAM_NB_0_PG_SCR_RAM_NB_OFFSET = 0;
        constexpr   int PG_SCR_RAM_NB_0_PG_SCR_RAM_NB_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_SCR_RAM_NC_0
        constexpr  XDB::REG_ADDR_TYPE PG_SCR_RAM_NC_0 = 0x209000;
        constexpr   XDB::REG_MASK_TYPE PG_SCR_RAM_NC_0_PG_SCR_RAM_NC = 0x3ff;
        constexpr   int PG_SCR_RAM_NC_0_PG_SCR_RAM_NC_OFFSET = 0;
        constexpr   int PG_SCR_RAM_NC_0_PG_SCR_RAM_NC_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::TG_PER_RAM_0
        constexpr  XDB::REG_ADDR_TYPE TG_PER_RAM_0 = 0x20c000;
        constexpr   XDB::REG_MASK_TYPE TG_PER_RAM_0_TG_PER_RAM = 0xffffff;
        constexpr   int TG_PER_RAM_0_TG_PER_RAM_OFFSET = 0;
        constexpr   int TG_PER_RAM_0_TG_PER_RAM_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::TG_PER_EXP_RAM_0
        constexpr  XDB::REG_ADDR_TYPE TG_PER_EXP_RAM_0 = 0x21c400;
        constexpr   XDB::REG_MASK_TYPE TG_PER_EXP_RAM_0_TG_PER_EXP_RAM = 0xffffffff;
        constexpr   int TG_PER_EXP_RAM_0_TG_PER_EXP_RAM_OFFSET = 0;
        constexpr   int TG_PER_EXP_RAM_0_TG_PER_EXP_RAM_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_TP_RAM0_M_0
        constexpr  XDB::REG_ADDR_TYPE PG_TP_RAM0_M_0 = 0x20c400;
        constexpr   XDB::REG_MASK_TYPE PG_TP_RAM0_M_0_PG_TP_RAM0_M = 0x3ffff;
        constexpr   int PG_TP_RAM0_M_0_PG_TP_RAM0_M_OFFSET = 0;
        constexpr   int PG_TP_RAM0_M_0_PG_TP_RAM0_M_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_TP_RAM1_M_0
        constexpr  XDB::REG_ADDR_TYPE PG_TP_RAM1_M_0 = 0x20c800;
        constexpr   XDB::REG_MASK_TYPE PG_TP_RAM1_M_0_PG_TP_RAM1_M = 0x3ffff;
        constexpr   int PG_TP_RAM1_M_0_PG_TP_RAM1_M_OFFSET = 0;
        constexpr   int PG_TP_RAM1_M_0_PG_TP_RAM1_M_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_TP_RAM0_N_0
        constexpr  XDB::REG_ADDR_TYPE PG_TP_RAM0_N_0 = 0x20cc00;
        constexpr   XDB::REG_MASK_TYPE PG_TP_RAM0_N_0_PG_TP_RAM0_N = 0x3ffff;
        constexpr   int PG_TP_RAM0_N_0_PG_TP_RAM0_N_OFFSET = 0;
        constexpr   int PG_TP_RAM0_N_0_PG_TP_RAM0_N_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_TP_RAM1_N_0
        constexpr  XDB::REG_ADDR_TYPE PG_TP_RAM1_N_0 = 0x20d400;
        constexpr   XDB::REG_MASK_TYPE PG_TP_RAM1_N_0_PG_TP_RAM1_N = 0x3ffff;
        constexpr   int PG_TP_RAM1_N_0_PG_TP_RAM1_N_OFFSET = 0;
        constexpr   int PG_TP_RAM1_N_0_PG_TP_RAM1_N_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_DG_RAM0_M_0
        constexpr  XDB::REG_ADDR_TYPE PG_DG_RAM0_M_0 = 0x210500;
        constexpr   XDB::REG_MASK_TYPE PG_DG_RAM0_M_0_PG_DG_RAM0_M = 0x3ffff;
        constexpr   int PG_DG_RAM0_M_0_PG_DG_RAM0_M_OFFSET = 0;
        constexpr   int PG_DG_RAM0_M_0_PG_DG_RAM0_M_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_DG_RAM1_M_0
        constexpr  XDB::REG_ADDR_TYPE PG_DG_RAM1_M_0 = 0x210600;
        constexpr   XDB::REG_MASK_TYPE PG_DG_RAM1_M_0_PG_DG_RAM1_M = 0x3ffff;
        constexpr   int PG_DG_RAM1_M_0_PG_DG_RAM1_M_OFFSET = 0;
        constexpr   int PG_DG_RAM1_M_0_PG_DG_RAM1_M_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_DG_RAM2_M_0
        constexpr  XDB::REG_ADDR_TYPE PG_DG_RAM2_M_0 = 0x210700;
        constexpr   XDB::REG_MASK_TYPE PG_DG_RAM2_M_0_PG_DG_RAM2_M = 0x3ffff;
        constexpr   int PG_DG_RAM2_M_0_PG_DG_RAM2_M_OFFSET = 0;
        constexpr   int PG_DG_RAM2_M_0_PG_DG_RAM2_M_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_DG_RAM3_M_0
        constexpr  XDB::REG_ADDR_TYPE PG_DG_RAM3_M_0 = 0x210800;
        constexpr   XDB::REG_MASK_TYPE PG_DG_RAM3_M_0_PG_DG_RAM3_M = 0x3ffff;
        constexpr   int PG_DG_RAM3_M_0_PG_DG_RAM3_M_OFFSET = 0;
        constexpr   int PG_DG_RAM3_M_0_PG_DG_RAM3_M_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_DG_RAM4_M_0
        constexpr  XDB::REG_ADDR_TYPE PG_DG_RAM4_M_0 = 0x210900;
        constexpr   XDB::REG_MASK_TYPE PG_DG_RAM4_M_0_PG_DG_RAM4_M = 0x3ffff;
        constexpr   int PG_DG_RAM4_M_0_PG_DG_RAM4_M_OFFSET = 0;
        constexpr   int PG_DG_RAM4_M_0_PG_DG_RAM4_M_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_DG_RAM5_M_0
        constexpr  XDB::REG_ADDR_TYPE PG_DG_RAM5_M_0 = 0x210a00;
        constexpr   XDB::REG_MASK_TYPE PG_DG_RAM5_M_0_PG_DG_RAM5_M = 0x3ffff;
        constexpr   int PG_DG_RAM5_M_0_PG_DG_RAM5_M_OFFSET = 0;
        constexpr   int PG_DG_RAM5_M_0_PG_DG_RAM5_M_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_DG_RAM6_M_0
        constexpr  XDB::REG_ADDR_TYPE PG_DG_RAM6_M_0 = 0x210b00;
        constexpr   XDB::REG_MASK_TYPE PG_DG_RAM6_M_0_PG_ALU_FUNC_M = 0x6000;
        constexpr   int PG_DG_RAM6_M_0_PG_ALU_FUNC_M_OFFSET = 13;
        constexpr   int PG_DG_RAM6_M_0_PG_ALU_FUNC_M_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_DG_RAM6_M_0_PG_SHFT_SEL_M = 0x78000;
        constexpr   int PG_DG_RAM6_M_0_PG_SHFT_SEL_M_OFFSET = 15;
        constexpr   int PG_DG_RAM6_M_0_PG_SHFT_SEL_M_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_DG_RAM6_M_0_PG_DG_OUT_M = 0x300000;
        constexpr   int PG_DG_RAM6_M_0_PG_DG_OUT_M_OFFSET = 20;
        constexpr   int PG_DG_RAM6_M_0_PG_DG_OUT_M_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_DG_RAM6_M_0_PG_DBM_SEL1_M = 0xc00000;
        constexpr   int PG_DG_RAM6_M_0_PG_DBM_SEL1_M_OFFSET = 22;
        constexpr   int PG_DG_RAM6_M_0_PG_DBM_SEL1_M_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_DG_RAM7_M_0
        constexpr  XDB::REG_ADDR_TYPE PG_DG_RAM7_M_0 = 0x210c00;
        constexpr   XDB::REG_MASK_TYPE PG_DG_RAM7_M_0_PG_DG_RAM7_M = 0x3ffff;
        constexpr   int PG_DG_RAM7_M_0_PG_DG_RAM7_M_OFFSET = 0;
        constexpr   int PG_DG_RAM7_M_0_PG_DG_RAM7_M_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_DG_RAM8_M_0
        constexpr  XDB::REG_ADDR_TYPE PG_DG_RAM8_M_0 = 0x210d00;
        constexpr   XDB::REG_MASK_TYPE PG_DG_RAM8_M_0_PG_DG_RAM8_M = 0x3ffff;
        constexpr   int PG_DG_RAM8_M_0_PG_DG_RAM8_M_OFFSET = 0;
        constexpr   int PG_DG_RAM8_M_0_PG_DG_RAM8_M_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_DG_RAM0_N_0
        constexpr  XDB::REG_ADDR_TYPE PG_DG_RAM0_N_0 = 0x210e00;
        constexpr   XDB::REG_MASK_TYPE PG_DG_RAM0_N_0_PG_DG_RAM0_N = 0x3ffff;
        constexpr   int PG_DG_RAM0_N_0_PG_DG_RAM0_N_OFFSET = 0;
        constexpr   int PG_DG_RAM0_N_0_PG_DG_RAM0_N_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_DG_RAM1_N_0
        constexpr  XDB::REG_ADDR_TYPE PG_DG_RAM1_N_0 = 0x210f00;
        constexpr   XDB::REG_MASK_TYPE PG_DG_RAM1_N_0_PG_DG_RAM1_N = 0x3ffff;
        constexpr   int PG_DG_RAM1_N_0_PG_DG_RAM1_N_OFFSET = 0;
        constexpr   int PG_DG_RAM1_N_0_PG_DG_RAM1_N_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_DG_RAM2_N_0
        constexpr  XDB::REG_ADDR_TYPE PG_DG_RAM2_N_0 = 0x211000;
        constexpr   XDB::REG_MASK_TYPE PG_DG_RAM2_N_0_PG_DG_RAM2_N = 0x3ffff;
        constexpr   int PG_DG_RAM2_N_0_PG_DG_RAM2_N_OFFSET = 0;
        constexpr   int PG_DG_RAM2_N_0_PG_DG_RAM2_N_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_DG_RAM3_N_0
        constexpr  XDB::REG_ADDR_TYPE PG_DG_RAM3_N_0 = 0x211100;
        constexpr   XDB::REG_MASK_TYPE PG_DG_RAM3_N_0_PG_DG_RAM3_N = 0x3ffff;
        constexpr   int PG_DG_RAM3_N_0_PG_DG_RAM3_N_OFFSET = 0;
        constexpr   int PG_DG_RAM3_N_0_PG_DG_RAM3_N_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_DG_RAM4_N_0
        constexpr  XDB::REG_ADDR_TYPE PG_DG_RAM4_N_0 = 0x211200;
        constexpr   XDB::REG_MASK_TYPE PG_DG_RAM4_N_0_PG_DG_RAM4_N = 0x3ffff;
        constexpr   int PG_DG_RAM4_N_0_PG_DG_RAM4_N_OFFSET = 0;
        constexpr   int PG_DG_RAM4_N_0_PG_DG_RAM4_N_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_DG_RAM5_N_0
        constexpr  XDB::REG_ADDR_TYPE PG_DG_RAM5_N_0 = 0x211300;
        constexpr   XDB::REG_MASK_TYPE PG_DG_RAM5_N_0_PG_DG_RAM5_N = 0x3ffff;
        constexpr   int PG_DG_RAM5_N_0_PG_DG_RAM5_N_OFFSET = 0;
        constexpr   int PG_DG_RAM5_N_0_PG_DG_RAM5_N_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_DG_RAM6_N_0
        constexpr  XDB::REG_ADDR_TYPE PG_DG_RAM6_N_0 = 0x211400;
        constexpr   XDB::REG_MASK_TYPE PG_DG_RAM6_N_0_PG_ALU_FUNC_N = 0x6000;
        constexpr   int PG_DG_RAM6_N_0_PG_ALU_FUNC_N_OFFSET = 13;
        constexpr   int PG_DG_RAM6_N_0_PG_ALU_FUNC_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_DG_RAM6_N_0_PG_SHFT_SEL_N = 0x78000;
        constexpr   int PG_DG_RAM6_N_0_PG_SHFT_SEL_N_OFFSET = 15;
        constexpr   int PG_DG_RAM6_N_0_PG_SHFT_SEL_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_DG_RAM6_N_0_PG_DG_OUT_N = 0x300000;
        constexpr   int PG_DG_RAM6_N_0_PG_DG_OUT_N_OFFSET = 20;
        constexpr   int PG_DG_RAM6_N_0_PG_DG_OUT_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_DG_RAM6_N_0_PG_DBM_SEL1_N = 0xc00000;
        constexpr   int PG_DG_RAM6_N_0_PG_DBM_SEL1_N_OFFSET = 22;
        constexpr   int PG_DG_RAM6_N_0_PG_DBM_SEL1_N_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_DG_RAM7_N_0
        constexpr  XDB::REG_ADDR_TYPE PG_DG_RAM7_N_0 = 0x211500;
        constexpr   XDB::REG_MASK_TYPE PG_DG_RAM7_N_0_PG_DG_RAM7_N = 0x3ffff;
        constexpr   int PG_DG_RAM7_N_0_PG_DG_RAM7_N_OFFSET = 0;
        constexpr   int PG_DG_RAM7_N_0_PG_DG_RAM7_N_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_DG_RAM8_N_0
        constexpr  XDB::REG_ADDR_TYPE PG_DG_RAM8_N_0 = 0x211600;
        constexpr   XDB::REG_MASK_TYPE PG_DG_RAM8_N_0_PG_DG_RAM8_N = 0x3ffff;
        constexpr   int PG_DG_RAM8_N_0_PG_DG_RAM8_N_OFFSET = 0;
        constexpr   int PG_DG_RAM8_N_0_PG_DG_RAM8_N_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_HST_RAM_ALL_0
        constexpr  XDB::REG_ADDR_TYPE PG_HST_RAM_ALL_0 = 0x27c000;
        constexpr   XDB::REG_MASK_TYPE PG_HST_RAM_ALL_0_PG_HST_RAM_ALL = 0xffffffff;
        constexpr   int PG_HST_RAM_ALL_0_PG_HST_RAM_ALL_OFFSET = 0;
        constexpr   int PG_HST_RAM_ALL_0_PG_HST_RAM_ALL_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_HST_CYC_CNTR_0
        constexpr  XDB::REG_ADDR_TYPE PG_HST_CYC_CNTR_0 = 0x27c100;
        constexpr   XDB::REG_MASK_TYPE PG_HST_CYC_CNTR_0_PG_HST_CYC_CNTR = 0xffffffff;
        constexpr   int PG_HST_CYC_CNTR_0_PG_HST_CYC_CNTR_OFFSET = 0;
        constexpr   int PG_HST_CYC_CNTR_0_PG_HST_CYC_CNTR_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_HST_LC0_0
        constexpr  XDB::REG_ADDR_TYPE PG_HST_LC0_0 = 0x27c200;
        constexpr   XDB::REG_MASK_TYPE PG_HST_LC0_0_PG_HST_LC0 = 0xffffffff;
        constexpr   int PG_HST_LC0_0_PG_HST_LC0_OFFSET = 0;
        constexpr   int PG_HST_LC0_0_PG_HST_LC0_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_HST_LC1_0
        constexpr  XDB::REG_ADDR_TYPE PG_HST_LC1_0 = 0x27c300;
        constexpr   XDB::REG_MASK_TYPE PG_HST_LC1_0_PG_HST_LC1 = 0xffffffff;
        constexpr   int PG_HST_LC1_0_PG_HST_LC1_OFFSET = 0;
        constexpr   int PG_HST_LC1_0_PG_HST_LC1_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_HST_LC2_0
        constexpr  XDB::REG_ADDR_TYPE PG_HST_LC2_0 = 0x27c400;
        constexpr   XDB::REG_MASK_TYPE PG_HST_LC2_0_PG_HST_LC2 = 0xffffffff;
        constexpr   int PG_HST_LC2_0_PG_HST_LC2_OFFSET = 0;
        constexpr   int PG_HST_LC2_0_PG_HST_LC2_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_HST_LC3_0
        constexpr  XDB::REG_ADDR_TYPE PG_HST_LC3_0 = 0x27c500;
        constexpr   XDB::REG_MASK_TYPE PG_HST_LC3_0_PG_HST_LC3 = 0xffffffff;
        constexpr   int PG_HST_LC3_0_PG_HST_LC3_OFFSET = 0;
        constexpr   int PG_HST_LC3_0_PG_HST_LC3_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_HST_RPT_0
        constexpr  XDB::REG_ADDR_TYPE PG_HST_RPT_0 = 0x27c600;
        constexpr   XDB::REG_MASK_TYPE PG_HST_RPT_0_PG_HST_RPT = 0xffffffff;
        constexpr   int PG_HST_RPT_0_PG_HST_RPT_OFFSET = 0;
        constexpr   int PG_HST_RPT_0_PG_HST_RPT_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_HST_REF_0
        constexpr  XDB::REG_ADDR_TYPE PG_HST_REF_0 = 0x27c700;
        constexpr   XDB::REG_MASK_TYPE PG_HST_REF_0_PG_HST_REF_CNTR = 0xffff;
        constexpr   int PG_HST_REF_0_PG_HST_REF_CNTR_OFFSET = 0;
        constexpr   int PG_HST_REF_0_PG_HST_REF_CNTR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_HST_REF_0_PG_HST_DEAD_DUT = 0xff0000;
        constexpr   int PG_HST_REF_0_PG_HST_DEAD_DUT_OFFSET = 16;
        constexpr   int PG_HST_REF_0_PG_HST_DEAD_DUT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_HST_REF_0_PG_HST_DUT_FAIL = 0xff000000;
        constexpr   int PG_HST_REF_0_PG_HST_DUT_FAIL_OFFSET = 24;
        constexpr   int PG_HST_REF_0_PG_HST_DUT_FAIL_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_HST_LVM_ADD_0
        constexpr  XDB::REG_ADDR_TYPE PG_HST_LVM_ADD_0 = 0x27c800;
        constexpr   XDB::REG_MASK_TYPE PG_HST_LVM_ADD_0_PG_HST_LVM_ADD = 0xffffffff;
        constexpr   int PG_HST_LVM_ADD_0_PG_HST_LVM_ADD_OFFSET = 0;
        constexpr   int PG_HST_LVM_ADD_0_PG_HST_LVM_ADD_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_HST_LVM_CYC_0
        constexpr  XDB::REG_ADDR_TYPE PG_HST_LVM_CYC_0 = 0x27ca00;
        constexpr   XDB::REG_MASK_TYPE PG_HST_LVM_CYC_0_PG_HST_LVM_CYC = 0xffffffff;
        constexpr   int PG_HST_LVM_CYC_0_PG_HST_LVM_CYC_OFFSET = 0;
        constexpr   int PG_HST_LVM_CYC_0_PG_HST_LVM_CYC_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_ERL_FF_LC0_0
        constexpr  XDB::REG_ADDR_TYPE PG_ERL_FF_LC0_0 = 0x280080;
        constexpr   XDB::REG_MASK_TYPE PG_ERL_FF_LC0_0_PG_ERL_FF_LC0 = 0xffffffff;
        constexpr   int PG_ERL_FF_LC0_0_PG_ERL_FF_LC0_OFFSET = 0;
        constexpr   int PG_ERL_FF_LC0_0_PG_ERL_FF_LC0_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_ERL_FF_LC1_0
        constexpr  XDB::REG_ADDR_TYPE PG_ERL_FF_LC1_0 = 0x280100;
        constexpr   XDB::REG_MASK_TYPE PG_ERL_FF_LC1_0_PG_ERL_FF_LC1 = 0xffffffff;
        constexpr   int PG_ERL_FF_LC1_0_PG_ERL_FF_LC1_OFFSET = 0;
        constexpr   int PG_ERL_FF_LC1_0_PG_ERL_FF_LC1_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_ERL_FF_LC2_0
        constexpr  XDB::REG_ADDR_TYPE PG_ERL_FF_LC2_0 = 0x280180;
        constexpr   XDB::REG_MASK_TYPE PG_ERL_FF_LC2_0_PG_ERL_FF_LC2 = 0xffffffff;
        constexpr   int PG_ERL_FF_LC2_0_PG_ERL_FF_LC2_OFFSET = 0;
        constexpr   int PG_ERL_FF_LC2_0_PG_ERL_FF_LC2_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_ERL_FF_LC3_0
        constexpr  XDB::REG_ADDR_TYPE PG_ERL_FF_LC3_0 = 0x280200;
        constexpr   XDB::REG_MASK_TYPE PG_ERL_FF_LC3_0_PG_ERL_FF_LC3 = 0xffffffff;
        constexpr   int PG_ERL_FF_LC3_0_PG_ERL_FF_LC3_OFFSET = 0;
        constexpr   int PG_ERL_FF_LC3_0_PG_ERL_FF_LC3_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_ERL_FF_RPT_0
        constexpr  XDB::REG_ADDR_TYPE PG_ERL_FF_RPT_0 = 0x280280;
        constexpr   XDB::REG_MASK_TYPE PG_ERL_FF_RPT_0_PG_ERL_FF_RPT = 0xffffffff;
        constexpr   int PG_ERL_FF_RPT_0_PG_ERL_FF_RPT_OFFSET = 0;
        constexpr   int PG_ERL_FF_RPT_0_PG_ERL_FF_RPT_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_ERL_FF_REF_0
        constexpr  XDB::REG_ADDR_TYPE PG_ERL_FF_REF_0 = 0x280300;
        constexpr   XDB::REG_MASK_TYPE PG_ERL_FF_REF_0_PG_ERL_FF_REF = 0xffffffff;
        constexpr   int PG_ERL_FF_REF_0_PG_ERL_FF_REF_OFFSET = 0;
        constexpr   int PG_ERL_FF_REF_0_PG_ERL_FF_REF_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_ERL_FF_LVM_ADD_0
        constexpr  XDB::REG_ADDR_TYPE PG_ERL_FF_LVM_ADD_0 = 0x280380;
        constexpr   XDB::REG_MASK_TYPE PG_ERL_FF_LVM_ADD_0_PG_ERL_FF_LVM_ADD = 0xffffffff;
        constexpr   int PG_ERL_FF_LVM_ADD_0_PG_ERL_FF_LVM_ADD_OFFSET = 0;
        constexpr   int PG_ERL_FF_LVM_ADD_0_PG_ERL_FF_LVM_ADD_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_ERL_FF_LVM_CYC_0
        constexpr  XDB::REG_ADDR_TYPE PG_ERL_FF_LVM_CYC_0 = 0x280400;
        constexpr   XDB::REG_MASK_TYPE PG_ERL_FF_LVM_CYC_0_PG_ERL_FF_LVM_CYC = 0xffffffff;
        constexpr   int PG_ERL_FF_LVM_CYC_0_PG_ERL_FF_LVM_CYC_OFFSET = 0;
        constexpr   int PG_ERL_FF_LVM_CYC_0_PG_ERL_FF_LVM_CYC_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_ERL_FF_MAT_URAM_0
        constexpr  XDB::REG_ADDR_TYPE PG_ERL_FF_MAT_URAM_0 = 0x280480;
        constexpr   XDB::REG_MASK_TYPE PG_ERL_FF_MAT_URAM_0_PG_ERL_FF_MAT_URAM = 0xffffffff;
        constexpr   int PG_ERL_FF_MAT_URAM_0_PG_ERL_FF_MAT_URAM_OFFSET = 0;
        constexpr   int PG_ERL_FF_MAT_URAM_0_PG_ERL_FF_MAT_URAM_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_LT_FF_CYC_CNTR_0
        constexpr  XDB::REG_ADDR_TYPE PG_LT_FF_CYC_CNTR_0 = 0x284000;
        constexpr   XDB::REG_MASK_TYPE PG_LT_FF_CYC_CNTR_0_PG_LT_FF_CYC_CNTR = 0xffffffff;
        constexpr   int PG_LT_FF_CYC_CNTR_0_PG_LT_FF_CYC_CNTR_OFFSET = 0;
        constexpr   int PG_LT_FF_CYC_CNTR_0_PG_LT_FF_CYC_CNTR_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_LT_FF_LC0_0
        constexpr  XDB::REG_ADDR_TYPE PG_LT_FF_LC0_0 = 0x284100;
        constexpr   XDB::REG_MASK_TYPE PG_LT_FF_LC0_0_PG_LT_FF_LC0 = 0xffffffff;
        constexpr   int PG_LT_FF_LC0_0_PG_LT_FF_LC0_OFFSET = 0;
        constexpr   int PG_LT_FF_LC0_0_PG_LT_FF_LC0_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_LT_FF_LC1_0
        constexpr  XDB::REG_ADDR_TYPE PG_LT_FF_LC1_0 = 0x284200;
        constexpr   XDB::REG_MASK_TYPE PG_LT_FF_LC1_0_PG_LT_FF_LC1 = 0xffffffff;
        constexpr   int PG_LT_FF_LC1_0_PG_LT_FF_LC1_OFFSET = 0;
        constexpr   int PG_LT_FF_LC1_0_PG_LT_FF_LC1_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_LT_FF_LC2_0
        constexpr  XDB::REG_ADDR_TYPE PG_LT_FF_LC2_0 = 0x284300;
        constexpr   XDB::REG_MASK_TYPE PG_LT_FF_LC2_0_PG_LT_FF_LC2 = 0xffffffff;
        constexpr   int PG_LT_FF_LC2_0_PG_LT_FF_LC2_OFFSET = 0;
        constexpr   int PG_LT_FF_LC2_0_PG_LT_FF_LC2_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_LT_FF_LC3_0
        constexpr  XDB::REG_ADDR_TYPE PG_LT_FF_LC3_0 = 0x284400;
        constexpr   XDB::REG_MASK_TYPE PG_LT_FF_LC3_0_PG_LT_FF_LC3 = 0xffffffff;
        constexpr   int PG_LT_FF_LC3_0_PG_LT_FF_LC3_OFFSET = 0;
        constexpr   int PG_LT_FF_LC3_0_PG_LT_FF_LC3_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_LT_FF_RPT_0
        constexpr  XDB::REG_ADDR_TYPE PG_LT_FF_RPT_0 = 0x284500;
        constexpr   XDB::REG_MASK_TYPE PG_LT_FF_RPT_0_PG_LT_FF_RPT = 0xffffffff;
        constexpr   int PG_LT_FF_RPT_0_PG_LT_FF_RPT_OFFSET = 0;
        constexpr   int PG_LT_FF_RPT_0_PG_LT_FF_RPT_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_LT_FF_REF_0
        constexpr  XDB::REG_ADDR_TYPE PG_LT_FF_REF_0 = 0x284600;
        constexpr   XDB::REG_MASK_TYPE PG_LT_FF_REF_0_PG_LT_FF_REF = 0xffffffff;
        constexpr   int PG_LT_FF_REF_0_PG_LT_FF_REF_OFFSET = 0;
        constexpr   int PG_LT_FF_REF_0_PG_LT_FF_REF_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_LT_FF_LVM_ADD_0
        constexpr  XDB::REG_ADDR_TYPE PG_LT_FF_LVM_ADD_0 = 0x284700;
        constexpr   XDB::REG_MASK_TYPE PG_LT_FF_LVM_ADD_0_PG_LT_FF_LVM_ADD = 0xffffffff;
        constexpr   int PG_LT_FF_LVM_ADD_0_PG_LT_FF_LVM_ADD_OFFSET = 0;
        constexpr   int PG_LT_FF_LVM_ADD_0_PG_LT_FF_LVM_ADD_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_LT_FF_LVM_CYC_0
        constexpr  XDB::REG_ADDR_TYPE PG_LT_FF_LVM_CYC_0 = 0x284800;
        constexpr   XDB::REG_MASK_TYPE PG_LT_FF_LVM_CYC_0_PG_LT_FF_LVM_CYC = 0xffffffff;
        constexpr   int PG_LT_FF_LVM_CYC_0_PG_LT_FF_LVM_CYC_OFFSET = 0;
        constexpr   int PG_LT_FF_LVM_CYC_0_PG_LT_FF_LVM_CYC_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_LT_FF_MAT_URAM_0
        constexpr  XDB::REG_ADDR_TYPE PG_LT_FF_MAT_URAM_0 = 0x284900;
        constexpr   XDB::REG_MASK_TYPE PG_LT_FF_MAT_URAM_0_PG_LT_FF_MAT_URAM = 0xffffffff;
        constexpr   int PG_LT_FF_MAT_URAM_0_PG_LT_FF_MAT_URAM_OFFSET = 0;
        constexpr   int PG_LT_FF_MAT_URAM_0_PG_LT_FF_MAT_URAM_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_LT_FF_DAT0_0
        constexpr  XDB::REG_ADDR_TYPE PG_LT_FF_DAT0_0 = 0x284a00;
        constexpr   XDB::REG_MASK_TYPE PG_LT_FF_DAT0_0_PG_LT_FF_DAT0 = 0xffffffff;
        constexpr   int PG_LT_FF_DAT0_0_PG_LT_FF_DAT0_OFFSET = 0;
        constexpr   int PG_LT_FF_DAT0_0_PG_LT_FF_DAT0_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_LT_FF_DAT1_0
        constexpr  XDB::REG_ADDR_TYPE PG_LT_FF_DAT1_0 = 0x284b00;
        constexpr   XDB::REG_MASK_TYPE PG_LT_FF_DAT1_0_PG_LT_FF_DAT1 = 0xffffffff;
        constexpr   int PG_LT_FF_DAT1_0_PG_LT_FF_DAT1_OFFSET = 0;
        constexpr   int PG_LT_FF_DAT1_0_PG_LT_FF_DAT1_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_LT_FF_DAT2_0
        constexpr  XDB::REG_ADDR_TYPE PG_LT_FF_DAT2_0 = 0x284c00;
        constexpr   XDB::REG_MASK_TYPE PG_LT_FF_DAT2_0_PG_LT_FF_DAT2 = 0xffffffff;
        constexpr   int PG_LT_FF_DAT2_0_PG_LT_FF_DAT2_OFFSET = 0;
        constexpr   int PG_LT_FF_DAT2_0_PG_LT_FF_DAT2_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_LT_FF_DAT3_0
        constexpr  XDB::REG_ADDR_TYPE PG_LT_FF_DAT3_0 = 0x284d00;
        constexpr   XDB::REG_MASK_TYPE PG_LT_FF_DAT3_0_PG_LT_FF_DAT3 = 0xffffffff;
        constexpr   int PG_LT_FF_DAT3_0_PG_LT_FF_DAT3_OFFSET = 0;
        constexpr   int PG_LT_FF_DAT3_0_PG_LT_FF_DAT3_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_LT_FF_DAT4_0
        constexpr  XDB::REG_ADDR_TYPE PG_LT_FF_DAT4_0 = 0x284e00;
        constexpr   XDB::REG_MASK_TYPE PG_LT_FF_DAT4_0_PG_LT_FF_DAT4 = 0xffffffff;
        constexpr   int PG_LT_FF_DAT4_0_PG_LT_FF_DAT4_OFFSET = 0;
        constexpr   int PG_LT_FF_DAT4_0_PG_LT_FF_DAT4_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_COM_RAM0_0
        constexpr  XDB::REG_ADDR_TYPE PG_COM_RAM0_0 = 0x214000;
        constexpr   XDB::REG_MASK_TYPE PG_COM_RAM0_0_PG_COM_RAM0 = 0xffffffff;
        constexpr   int PG_COM_RAM0_0_PG_COM_RAM0_OFFSET = 0;
        constexpr   int PG_COM_RAM0_0_PG_COM_RAM0_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_COM_RAM1_0
        constexpr  XDB::REG_ADDR_TYPE PG_COM_RAM1_0 = 0x215000;
        constexpr   XDB::REG_MASK_TYPE PG_COM_RAM1_0_PG_COM_RAM1 = 0xff;
        constexpr   int PG_COM_RAM1_0_PG_COM_RAM1_OFFSET = 0;
        constexpr   int PG_COM_RAM1_0_PG_COM_RAM1_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::OM_VP_RAM0_0
        constexpr  XDB::REG_ADDR_TYPE OM_VP_RAM0_0 = 0x220000;
        constexpr   XDB::REG_MASK_TYPE OM_VP_RAM0_0_OM_VP_RAM0 = 0xffffff;
        constexpr   int OM_VP_RAM0_0_OM_VP_RAM0_OFFSET = 0;
        constexpr   int OM_VP_RAM0_0_OM_VP_RAM0_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::OM_VP_RAM1_0
        constexpr  XDB::REG_ADDR_TYPE OM_VP_RAM1_0 = 0x228000;
        constexpr   XDB::REG_MASK_TYPE OM_VP_RAM1_0_OM_VP_CHAN_MSB = 0xffffff;
        constexpr   int OM_VP_RAM1_0_OM_VP_CHAN_MSB_OFFSET = 0;
        constexpr   int OM_VP_RAM1_0_OM_VP_CHAN_MSB_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE OM_VP_RAM1_0_OM_VP_UTIL_A = 0x1000000;
        constexpr   int OM_VP_RAM1_0_OM_VP_UTIL_A_OFFSET = 24;
        constexpr   int OM_VP_RAM1_0_OM_VP_UTIL_A_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE OM_VP_RAM1_0_OM_VP_UTIL_B = 0x2000000;
        constexpr   int OM_VP_RAM1_0_OM_VP_UTIL_B_OFFSET = 25;
        constexpr   int OM_VP_RAM1_0_OM_VP_UTIL_B_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_ANC_ACML_RAM_0
        constexpr  XDB::REG_ADDR_TYPE PG_ANC_ACML_RAM_0 = 0x278000;
        constexpr   XDB::REG_MASK_TYPE PG_ANC_ACML_RAM_0_PG_ANC_ACML_RAM = 0xffff;
        constexpr   int PG_ANC_ACML_RAM_0_PG_ANC_ACML_RAM_OFFSET = 0;
        constexpr   int PG_ANC_ACML_RAM_0_PG_ANC_ACML_RAM_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_IR_MSK0_0
        constexpr  XDB::REG_ADDR_TYPE PG_IR_MSK0_0 = 0x2183e4;
        constexpr   XDB::REG_MASK_TYPE PG_IR_MSK0_0_PG_IR_MSK0 = 0xffffffff;
        constexpr   int PG_IR_MSK0_0_PG_IR_MSK0_OFFSET = 0;
        constexpr   int PG_IR_MSK0_0_PG_IR_MSK0_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_IR_MSK1_0
        constexpr  XDB::REG_ADDR_TYPE PG_IR_MSK1_0 = 0x2183e8;
        constexpr   XDB::REG_MASK_TYPE PG_IR_MSK1_0_PG_IR_MSK1 = 0xff;
        constexpr   int PG_IR_MSK1_0_PG_IR_MSK1_OFFSET = 0;
        constexpr   int PG_IR_MSK1_0_PG_IR_MSK1_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_IR_MSKG_0
        constexpr  XDB::REG_ADDR_TYPE PG_IR_MSKG_0 = 0x2183ec;
        constexpr   XDB::REG_MASK_TYPE PG_IR_MSKG_0_PG_IR_STOP = 0x1;
        constexpr   int PG_IR_MSKG_0_PG_IR_STOP_OFFSET = 0;
        constexpr   int PG_IR_MSKG_0_PG_IR_STOP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_IR_MSKG_0_PG_IR_SF = 0x2;
        constexpr   int PG_IR_MSKG_0_PG_IR_SF_OFFSET = 1;
        constexpr   int PG_IR_MSKG_0_PG_IR_SF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_IR_MSKG_0_PG_IR_FLG = 0x4;
        constexpr   int PG_IR_MSKG_0_PG_IR_FLG_OFFSET = 2;
        constexpr   int PG_IR_MSKG_0_PG_IR_FLG_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_IR_REG_0
        constexpr  XDB::REG_ADDR_TYPE PG_IR_REG_0 = 0x2183f0;
        constexpr   XDB::REG_MASK_TYPE PG_IR_REG_0_PG_IR_REG = 0x7;
        constexpr   int PG_IR_REG_0_PG_IR_REG_OFFSET = 0;
        constexpr   int PG_IR_REG_0_PG_IR_REG_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_IR_OUT_0
        constexpr  XDB::REG_ADDR_TYPE PG_IR_OUT_0 = 0x2183f4;
        constexpr   XDB::REG_MASK_TYPE PG_IR_OUT_0_PG_IR_OUT = 0x7;
        constexpr   int PG_IR_OUT_0_PG_IR_OUT_OFFSET = 0;
        constexpr   int PG_IR_OUT_0_PG_IR_OUT_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_URAM1_0
        constexpr  XDB::REG_ADDR_TYPE PG_URAM1_0 = 0x244000;
        constexpr   XDB::REG_MASK_TYPE PG_URAM1_0_UR_CGAX_INV = 0x1;
        constexpr   int PG_URAM1_0_UR_CGAX_INV_OFFSET = 0;
        constexpr   int PG_URAM1_0_UR_CGAX_INV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM1_0_UR_CGAX_MAIN = 0xe;
        constexpr   int PG_URAM1_0_UR_CGAX_MAIN_OFFSET = 1;
        constexpr   int PG_URAM1_0_UR_CGAX_MAIN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM1_0_UR_CGAX_ALT = 0x70;
        constexpr   int PG_URAM1_0_UR_CGAX_ALT_OFFSET = 4;
        constexpr   int PG_URAM1_0_UR_CGAX_ALT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM1_0_UR_CGAY_INV = 0x80;
        constexpr   int PG_URAM1_0_UR_CGAY_INV_OFFSET = 7;
        constexpr   int PG_URAM1_0_UR_CGAY_INV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM1_0_UR_CGAY_MAIN = 0x700;
        constexpr   int PG_URAM1_0_UR_CGAY_MAIN_OFFSET = 8;
        constexpr   int PG_URAM1_0_UR_CGAY_MAIN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM1_0_UR_CGAY_ALT = 0x3800;
        constexpr   int PG_URAM1_0_UR_CGAY_ALT_OFFSET = 11;
        constexpr   int PG_URAM1_0_UR_CGAY_ALT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM1_0_UR_CGAZ_INV = 0x4000;
        constexpr   int PG_URAM1_0_UR_CGAZ_INV_OFFSET = 14;
        constexpr   int PG_URAM1_0_UR_CGAZ_INV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM1_0_UR_CGAZ_MAIN = 0x38000;
        constexpr   int PG_URAM1_0_UR_CGAZ_MAIN_OFFSET = 15;
        constexpr   int PG_URAM1_0_UR_CGAZ_MAIN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM1_0_UR_CGAZ_ALT = 0x1c0000;
        constexpr   int PG_URAM1_0_UR_CGAZ_ALT_OFFSET = 18;
        constexpr   int PG_URAM1_0_UR_CGAZ_ALT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM1_0_UR_CGA_LK = 0x1e00000;
        constexpr   int PG_URAM1_0_UR_CGA_LK_OFFSET = 21;
        constexpr   int PG_URAM1_0_UR_CGA_LK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM1_0_UR_CGBX_INV = 0x2000000;
        constexpr   int PG_URAM1_0_UR_CGBX_INV_OFFSET = 25;
        constexpr   int PG_URAM1_0_UR_CGBX_INV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM1_0_UR_CGBX_MAIN = 0x1c000000;
        constexpr   int PG_URAM1_0_UR_CGBX_MAIN_OFFSET = 26;
        constexpr   int PG_URAM1_0_UR_CGBX_MAIN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM1_0_UR_CGBX_ALT = 0xe0000000;
        constexpr   int PG_URAM1_0_UR_CGBX_ALT_OFFSET = 29;
        constexpr   int PG_URAM1_0_UR_CGBX_ALT_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_URAM2_0
        constexpr  XDB::REG_ADDR_TYPE PG_URAM2_0 = 0x248000;
        constexpr   XDB::REG_MASK_TYPE PG_URAM2_0_UR_CGBY_INV = 0x1;
        constexpr   int PG_URAM2_0_UR_CGBY_INV_OFFSET = 0;
        constexpr   int PG_URAM2_0_UR_CGBY_INV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM2_0_UR_CGBY_MAIN = 0xe;
        constexpr   int PG_URAM2_0_UR_CGBY_MAIN_OFFSET = 1;
        constexpr   int PG_URAM2_0_UR_CGBY_MAIN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM2_0_UR_CGBY_ALT = 0x70;
        constexpr   int PG_URAM2_0_UR_CGBY_ALT_OFFSET = 4;
        constexpr   int PG_URAM2_0_UR_CGBY_ALT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM2_0_UR_CGBZ_INV = 0x80;
        constexpr   int PG_URAM2_0_UR_CGBZ_INV_OFFSET = 7;
        constexpr   int PG_URAM2_0_UR_CGBZ_INV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM2_0_UR_CGBZ_MAIN = 0x700;
        constexpr   int PG_URAM2_0_UR_CGBZ_MAIN_OFFSET = 8;
        constexpr   int PG_URAM2_0_UR_CGBZ_MAIN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM2_0_UR_CGBZ_ALT = 0x3800;
        constexpr   int PG_URAM2_0_UR_CGBZ_ALT_OFFSET = 11;
        constexpr   int PG_URAM2_0_UR_CGBZ_ALT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM2_0_UR_CGB_LK = 0x3c000;
        constexpr   int PG_URAM2_0_UR_CGB_LK_OFFSET = 14;
        constexpr   int PG_URAM2_0_UR_CGB_LK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM2_0_UR_CGCX_INV = 0x40000;
        constexpr   int PG_URAM2_0_UR_CGCX_INV_OFFSET = 18;
        constexpr   int PG_URAM2_0_UR_CGCX_INV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM2_0_UR_CGCX_MAIN = 0x380000;
        constexpr   int PG_URAM2_0_UR_CGCX_MAIN_OFFSET = 19;
        constexpr   int PG_URAM2_0_UR_CGCX_MAIN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM2_0_UR_CGCX_ALT = 0x1c00000;
        constexpr   int PG_URAM2_0_UR_CGCX_ALT_OFFSET = 22;
        constexpr   int PG_URAM2_0_UR_CGCX_ALT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM2_0_UR_CGCY_INV = 0x2000000;
        constexpr   int PG_URAM2_0_UR_CGCY_INV_OFFSET = 25;
        constexpr   int PG_URAM2_0_UR_CGCY_INV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM2_0_UR_CGCY_MAIN = 0x1c000000;
        constexpr   int PG_URAM2_0_UR_CGCY_MAIN_OFFSET = 26;
        constexpr   int PG_URAM2_0_UR_CGCY_MAIN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM2_0_UR_CGCY_ALT = 0xe0000000;
        constexpr   int PG_URAM2_0_UR_CGCY_ALT_OFFSET = 29;
        constexpr   int PG_URAM2_0_UR_CGCY_ALT_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_URAM3_0
        constexpr  XDB::REG_ADDR_TYPE PG_URAM3_0 = 0x24c000;
        constexpr   XDB::REG_MASK_TYPE PG_URAM3_0_UR_CGCZ_INV = 0x1;
        constexpr   int PG_URAM3_0_UR_CGCZ_INV_OFFSET = 0;
        constexpr   int PG_URAM3_0_UR_CGCZ_INV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM3_0_UR_CGCZ_MAIN = 0xe;
        constexpr   int PG_URAM3_0_UR_CGCZ_MAIN_OFFSET = 1;
        constexpr   int PG_URAM3_0_UR_CGCZ_MAIN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM3_0_UR_CGCZ_ALT = 0x70;
        constexpr   int PG_URAM3_0_UR_CGCZ_ALT_OFFSET = 4;
        constexpr   int PG_URAM3_0_UR_CGCZ_ALT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM3_0_UR_CGC_LK = 0x780;
        constexpr   int PG_URAM3_0_UR_CGC_LK_OFFSET = 7;
        constexpr   int PG_URAM3_0_UR_CGC_LK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM3_0_UR_CGDX_INV = 0x800;
        constexpr   int PG_URAM3_0_UR_CGDX_INV_OFFSET = 11;
        constexpr   int PG_URAM3_0_UR_CGDX_INV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM3_0_UR_CGDX_MAIN = 0x7000;
        constexpr   int PG_URAM3_0_UR_CGDX_MAIN_OFFSET = 12;
        constexpr   int PG_URAM3_0_UR_CGDX_MAIN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM3_0_UR_CGDX_ALT = 0x38000;
        constexpr   int PG_URAM3_0_UR_CGDX_ALT_OFFSET = 15;
        constexpr   int PG_URAM3_0_UR_CGDX_ALT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM3_0_UR_CGDY_INV = 0x40000;
        constexpr   int PG_URAM3_0_UR_CGDY_INV_OFFSET = 18;
        constexpr   int PG_URAM3_0_UR_CGDY_INV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM3_0_UR_CGDY_MAIN = 0x380000;
        constexpr   int PG_URAM3_0_UR_CGDY_MAIN_OFFSET = 19;
        constexpr   int PG_URAM3_0_UR_CGDY_MAIN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM3_0_UR_CGDY_ALT = 0x1c00000;
        constexpr   int PG_URAM3_0_UR_CGDY_ALT_OFFSET = 22;
        constexpr   int PG_URAM3_0_UR_CGDY_ALT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM3_0_UR_CGDZ_INV = 0x2000000;
        constexpr   int PG_URAM3_0_UR_CGDZ_INV_OFFSET = 25;
        constexpr   int PG_URAM3_0_UR_CGDZ_INV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM3_0_UR_CGDZ_MAIN = 0x1c000000;
        constexpr   int PG_URAM3_0_UR_CGDZ_MAIN_OFFSET = 26;
        constexpr   int PG_URAM3_0_UR_CGDZ_MAIN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM3_0_UR_CGDZ_ALT = 0xe0000000;
        constexpr   int PG_URAM3_0_UR_CGDZ_ALT_OFFSET = 29;
        constexpr   int PG_URAM3_0_UR_CGDZ_ALT_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_URAM4_0
        constexpr  XDB::REG_ADDR_TYPE PG_URAM4_0 = 0x250000;
        constexpr   XDB::REG_MASK_TYPE PG_URAM4_0_UR_CGD_LK = 0xf;
        constexpr   int PG_URAM4_0_UR_CGD_LK_OFFSET = 0;
        constexpr   int PG_URAM4_0_UR_CGD_LK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM4_0_UR_CGEX_INV = 0x10;
        constexpr   int PG_URAM4_0_UR_CGEX_INV_OFFSET = 4;
        constexpr   int PG_URAM4_0_UR_CGEX_INV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM4_0_UR_CGEX_MAIN = 0xe0;
        constexpr   int PG_URAM4_0_UR_CGEX_MAIN_OFFSET = 5;
        constexpr   int PG_URAM4_0_UR_CGEX_MAIN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM4_0_UR_CGEX_ALT = 0x700;
        constexpr   int PG_URAM4_0_UR_CGEX_ALT_OFFSET = 8;
        constexpr   int PG_URAM4_0_UR_CGEX_ALT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM4_0_UR_CGEY_INV = 0x800;
        constexpr   int PG_URAM4_0_UR_CGEY_INV_OFFSET = 11;
        constexpr   int PG_URAM4_0_UR_CGEY_INV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM4_0_UR_CGEY_MAIN = 0x7000;
        constexpr   int PG_URAM4_0_UR_CGEY_MAIN_OFFSET = 12;
        constexpr   int PG_URAM4_0_UR_CGEY_MAIN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM4_0_UR_CGEY_ALT = 0x38000;
        constexpr   int PG_URAM4_0_UR_CGEY_ALT_OFFSET = 15;
        constexpr   int PG_URAM4_0_UR_CGEY_ALT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM4_0_UR_CGEZ_INV = 0x40000;
        constexpr   int PG_URAM4_0_UR_CGEZ_INV_OFFSET = 18;
        constexpr   int PG_URAM4_0_UR_CGEZ_INV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM4_0_UR_CGEZ_MAIN = 0x380000;
        constexpr   int PG_URAM4_0_UR_CGEZ_MAIN_OFFSET = 19;
        constexpr   int PG_URAM4_0_UR_CGEZ_MAIN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM4_0_UR_CGEZ_ALT = 0x1c00000;
        constexpr   int PG_URAM4_0_UR_CGEZ_ALT_OFFSET = 22;
        constexpr   int PG_URAM4_0_UR_CGEZ_ALT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM4_0_UR_CGE_LK = 0x1e000000;
        constexpr   int PG_URAM4_0_UR_CGE_LK_OFFSET = 25;
        constexpr   int PG_URAM4_0_UR_CGE_LK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM4_0_UR_CGFX_MAIN = 0xe0000000;
        constexpr   int PG_URAM4_0_UR_CGFX_MAIN_OFFSET = 29;
        constexpr   int PG_URAM4_0_UR_CGFX_MAIN_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_URAM5_0
        constexpr  XDB::REG_ADDR_TYPE PG_URAM5_0 = 0x254000;
        constexpr   XDB::REG_MASK_TYPE PG_URAM5_0_UR_CGFX_INV = 0x1;
        constexpr   int PG_URAM5_0_UR_CGFX_INV_OFFSET = 0;
        constexpr   int PG_URAM5_0_UR_CGFX_INV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM5_0_UR_CGFX_ALT = 0xe;
        constexpr   int PG_URAM5_0_UR_CGFX_ALT_OFFSET = 1;
        constexpr   int PG_URAM5_0_UR_CGFX_ALT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM5_0_UR_CGFY_INV = 0x10;
        constexpr   int PG_URAM5_0_UR_CGFY_INV_OFFSET = 4;
        constexpr   int PG_URAM5_0_UR_CGFY_INV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM5_0_UR_CGFY_MAIN = 0xe0;
        constexpr   int PG_URAM5_0_UR_CGFY_MAIN_OFFSET = 5;
        constexpr   int PG_URAM5_0_UR_CGFY_MAIN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM5_0_UR_CGFY_ALT = 0x700;
        constexpr   int PG_URAM5_0_UR_CGFY_ALT_OFFSET = 8;
        constexpr   int PG_URAM5_0_UR_CGFY_ALT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM5_0_UR_CGFZ_INV = 0x800;
        constexpr   int PG_URAM5_0_UR_CGFZ_INV_OFFSET = 11;
        constexpr   int PG_URAM5_0_UR_CGFZ_INV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM5_0_UR_CGFZ_MAIN = 0x7000;
        constexpr   int PG_URAM5_0_UR_CGFZ_MAIN_OFFSET = 12;
        constexpr   int PG_URAM5_0_UR_CGFZ_MAIN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM5_0_UR_CGFZ_ALT = 0x38000;
        constexpr   int PG_URAM5_0_UR_CGFZ_ALT_OFFSET = 15;
        constexpr   int PG_URAM5_0_UR_CGFZ_ALT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM5_0_UR_CGF_LK = 0x3c0000;
        constexpr   int PG_URAM5_0_UR_CGF_LK_OFFSET = 18;
        constexpr   int PG_URAM5_0_UR_CGF_LK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM5_0_UR_LD_CGA = 0x400000;
        constexpr   int PG_URAM5_0_UR_LD_CGA_OFFSET = 22;
        constexpr   int PG_URAM5_0_UR_LD_CGA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM5_0_UR_LD_CGB = 0x800000;
        constexpr   int PG_URAM5_0_UR_LD_CGB_OFFSET = 23;
        constexpr   int PG_URAM5_0_UR_LD_CGB_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM5_0_UR_LD_CGC = 0x1000000;
        constexpr   int PG_URAM5_0_UR_LD_CGC_OFFSET = 24;
        constexpr   int PG_URAM5_0_UR_LD_CGC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM5_0_UR_LD_CGD = 0x2000000;
        constexpr   int PG_URAM5_0_UR_LD_CGD_OFFSET = 25;
        constexpr   int PG_URAM5_0_UR_LD_CGD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM5_0_UR_LD_CGE = 0x4000000;
        constexpr   int PG_URAM5_0_UR_LD_CGE_OFFSET = 26;
        constexpr   int PG_URAM5_0_UR_LD_CGE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM5_0_UR_LD_CGF = 0x8000000;
        constexpr   int PG_URAM5_0_UR_LD_CGF_OFFSET = 27;
        constexpr   int PG_URAM5_0_UR_LD_CGF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM5_0_UR_LD_CG_X = 0x10000000;
        constexpr   int PG_URAM5_0_UR_LD_CG_X_OFFSET = 28;
        constexpr   int PG_URAM5_0_UR_LD_CG_X_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM5_0_UR_LD_CG_Y = 0x20000000;
        constexpr   int PG_URAM5_0_UR_LD_CG_Y_OFFSET = 29;
        constexpr   int PG_URAM5_0_UR_LD_CG_Y_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM5_0_UR_LD_CG_Z = 0x40000000;
        constexpr   int PG_URAM5_0_UR_LD_CG_Z_OFFSET = 30;
        constexpr   int PG_URAM5_0_UR_LD_CG_Z_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM5_0_UR_LD_LC3 = 0x80000000;
        constexpr   int PG_URAM5_0_UR_LD_LC3_OFFSET = 31;
        constexpr   int PG_URAM5_0_UR_LD_LC3_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_URAM6_0
        constexpr  XDB::REG_ADDR_TYPE PG_URAM6_0 = 0x258000;
        constexpr   XDB::REG_MASK_TYPE PG_URAM6_0_UR_LD_DAT0 = 0xffffffff;
        constexpr   int PG_URAM6_0_UR_LD_DAT0_OFFSET = 0;
        constexpr   int PG_URAM6_0_UR_LD_DAT0_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_URAM7_0
        constexpr  XDB::REG_ADDR_TYPE PG_URAM7_0 = 0x25c000;
        constexpr   XDB::REG_MASK_TYPE PG_URAM7_0_UR_LD_DAT1 = 0xff;
        constexpr   int PG_URAM7_0_UR_LD_DAT1_OFFSET = 0;
        constexpr   int PG_URAM7_0_UR_LD_DAT1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM7_0_UR_LD_EN = 0x100;
        constexpr   int PG_URAM7_0_UR_LD_EN_OFFSET = 8;
        constexpr   int PG_URAM7_0_UR_LD_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM7_0_UR_LD_EOC = 0x200;
        constexpr   int PG_URAM7_0_UR_LD_EOC_OFFSET = 9;
        constexpr   int PG_URAM7_0_UR_LD_EOC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM7_0_UR_REF_BRA_EN = 0x400;
        constexpr   int PG_URAM7_0_UR_REF_BRA_EN_OFFSET = 10;
        constexpr   int PG_URAM7_0_UR_REF_BRA_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM7_0_UR_RPT = 0x800;
        constexpr   int PG_URAM7_0_UR_RPT_OFFSET = 11;
        constexpr   int PG_URAM7_0_UR_RPT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM7_0_UR_STOP = 0x1000;
        constexpr   int PG_URAM7_0_UR_STOP_OFFSET = 12;
        constexpr   int PG_URAM7_0_UR_STOP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM7_0_UR_CG_CMPX = 0x2000;
        constexpr   int PG_URAM7_0_UR_CG_CMPX_OFFSET = 13;
        constexpr   int PG_URAM7_0_UR_CG_CMPX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM7_0_UR_CG_CMPY = 0x4000;
        constexpr   int PG_URAM7_0_UR_CG_CMPY_OFFSET = 14;
        constexpr   int PG_URAM7_0_UR_CG_CMPY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM7_0_UR_CG_CMPZ = 0x8000;
        constexpr   int PG_URAM7_0_UR_CG_CMPZ_OFFSET = 15;
        constexpr   int PG_URAM7_0_UR_CG_CMPZ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM7_0_UR_TS = 0xff0000;
        constexpr   int PG_URAM7_0_UR_TS_OFFSET = 16;
        constexpr   int PG_URAM7_0_UR_TS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM7_0_UR_SS = 0xff000000;
        constexpr   int PG_URAM7_0_UR_SS_OFFSET = 24;
        constexpr   int PG_URAM7_0_UR_SS_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_URAM8_0
        constexpr  XDB::REG_ADDR_TYPE PG_URAM8_0 = 0x260000;
        constexpr   XDB::REG_MASK_TYPE PG_URAM8_0_UR_STOP_FAIL = 0x1;
        constexpr   int PG_URAM8_0_UR_STOP_FAIL_OFFSET = 0;
        constexpr   int PG_URAM8_0_UR_STOP_FAIL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM8_0_UR_STOP_MAT = 0x2;
        constexpr   int PG_URAM8_0_UR_STOP_MAT_OFFSET = 1;
        constexpr   int PG_URAM8_0_UR_STOP_MAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM8_0_UR_BRA_MAT = 0x4;
        constexpr   int PG_URAM8_0_UR_BRA_MAT_OFFSET = 2;
        constexpr   int PG_URAM8_0_UR_BRA_MAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM8_0_UR_BRA_NO_MAT = 0x8;
        constexpr   int PG_URAM8_0_UR_BRA_NO_MAT_OFFSET = 3;
        constexpr   int PG_URAM8_0_UR_BRA_NO_MAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM8_0_UR_PF_EN = 0x10;
        constexpr   int PG_URAM8_0_UR_PF_EN_OFFSET = 4;
        constexpr   int PG_URAM8_0_UR_PF_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM8_0_UR_SCOP = 0x20;
        constexpr   int PG_URAM8_0_UR_SCOP_OFFSET = 5;
        constexpr   int PG_URAM8_0_UR_SCOP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM8_0_UR_STV = 0x40;
        constexpr   int PG_URAM8_0_UR_STV_OFFSET = 6;
        constexpr   int PG_URAM8_0_UR_STV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM8_0_UR_IGNF = 0x80;
        constexpr   int PG_URAM8_0_UR_IGNF_OFFSET = 7;
        constexpr   int PG_URAM8_0_UR_IGNF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM8_0_UR_LVM_EN = 0x100;
        constexpr   int PG_URAM8_0_UR_LVM_EN_OFFSET = 8;
        constexpr   int PG_URAM8_0_UR_LVM_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM8_0_UR_DS_M = 0x1fe00;
        constexpr   int PG_URAM8_0_UR_DS_M_OFFSET = 9;
        constexpr   int PG_URAM8_0_UR_DS_M_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM8_0_UR_STOP_BRA = 0x20000;
        constexpr   int PG_URAM8_0_UR_STOP_BRA_OFFSET = 17;
        constexpr   int PG_URAM8_0_UR_STOP_BRA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM8_0_UR_HLD = 0x40000;
        constexpr   int PG_URAM8_0_UR_HLD_OFFSET = 18;
        constexpr   int PG_URAM8_0_UR_HLD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM8_0_UR_BRA_HLD = 0x80000;
        constexpr   int PG_URAM8_0_UR_BRA_HLD_OFFSET = 19;
        constexpr   int PG_URAM8_0_UR_BRA_HLD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM8_0_UR_BRA_NO_CG = 0x100000;
        constexpr   int PG_URAM8_0_UR_BRA_NO_CG_OFFSET = 20;
        constexpr   int PG_URAM8_0_UR_BRA_NO_CG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM8_0_UR_BRA_NO_FLG = 0x200000;
        constexpr   int PG_URAM8_0_UR_BRA_NO_FLG_OFFSET = 21;
        constexpr   int PG_URAM8_0_UR_BRA_NO_FLG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM8_0_UR_BRA_NO_LC3 = 0x400000;
        constexpr   int PG_URAM8_0_UR_BRA_NO_LC3_OFFSET = 22;
        constexpr   int PG_URAM8_0_UR_BRA_NO_LC3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM8_0_UR_BRA_NO_LC2 = 0x800000;
        constexpr   int PG_URAM8_0_UR_BRA_NO_LC2_OFFSET = 23;
        constexpr   int PG_URAM8_0_UR_BRA_NO_LC2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM8_0_UR_BRA_NO_LC1 = 0x1000000;
        constexpr   int PG_URAM8_0_UR_BRA_NO_LC1_OFFSET = 24;
        constexpr   int PG_URAM8_0_UR_BRA_NO_LC1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM8_0_UR_BRA_NO_LC0 = 0x2000000;
        constexpr   int PG_URAM8_0_UR_BRA_NO_LC0_OFFSET = 25;
        constexpr   int PG_URAM8_0_UR_BRA_NO_LC0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM8_0_UR_BRA_NO_PF = 0x4000000;
        constexpr   int PG_URAM8_0_UR_BRA_NO_PF_OFFSET = 26;
        constexpr   int PG_URAM8_0_UR_BRA_NO_PF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM8_0_UR_BRA_NO_SF = 0x8000000;
        constexpr   int PG_URAM8_0_UR_BRA_NO_SF_OFFSET = 27;
        constexpr   int PG_URAM8_0_UR_BRA_NO_SF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM8_0_UR_FC_A_EN = 0x10000000;
        constexpr   int PG_URAM8_0_UR_FC_A_EN_OFFSET = 28;
        constexpr   int PG_URAM8_0_UR_FC_A_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM8_0_UR_FC_A_RST = 0x20000000;
        constexpr   int PG_URAM8_0_UR_FC_A_RST_OFFSET = 29;
        constexpr   int PG_URAM8_0_UR_FC_A_RST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM8_0_UR_FC_B_EN = 0x40000000;
        constexpr   int PG_URAM8_0_UR_FC_B_EN_OFFSET = 30;
        constexpr   int PG_URAM8_0_UR_FC_B_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM8_0_UR_FC_B_RST = 0x80000000;
        constexpr   int PG_URAM8_0_UR_FC_B_RST_OFFSET = 31;
        constexpr   int PG_URAM8_0_UR_FC_B_RST_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_URAM9_0
        constexpr  XDB::REG_ADDR_TYPE PG_URAM9_0 = 0x264000;
        constexpr   XDB::REG_MASK_TYPE PG_URAM9_0_UR_MC_ADDR = 0xffffff;
        constexpr   int PG_URAM9_0_UR_MC_ADDR_OFFSET = 0;
        constexpr   int PG_URAM9_0_UR_MC_ADDR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM9_0_UR_MC_HOLD = 0x40000000;
        constexpr   int PG_URAM9_0_UR_MC_HOLD_OFFSET = 30;
        constexpr   int PG_URAM9_0_UR_MC_HOLD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM9_0_UR_MC_BRANCH = 0x80000000;
        constexpr   int PG_URAM9_0_UR_MC_BRANCH_OFFSET = 31;
        constexpr   int PG_URAM9_0_UR_MC_BRANCH_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_URAM10_0
        constexpr  XDB::REG_ADDR_TYPE PG_URAM10_0 = 0x268000;
        constexpr   XDB::REG_MASK_TYPE PG_URAM10_0_PG_URAM10 = 0xffffffff;
        constexpr   int PG_URAM10_0_PG_URAM10_OFFSET = 0;
        constexpr   int PG_URAM10_0_PG_URAM10_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_URAM11_0
        constexpr  XDB::REG_ADDR_TYPE PG_URAM11_0 = 0x26c000;
        constexpr   XDB::REG_MASK_TYPE PG_URAM11_0_UR_DS_N = 0xff;
        constexpr   int PG_URAM11_0_UR_DS_N_OFFSET = 0;
        constexpr   int PG_URAM11_0_UR_DS_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM11_0_UR_ADD_M = 0x700;
        constexpr   int PG_URAM11_0_UR_ADD_M_OFFSET = 8;
        constexpr   int PG_URAM11_0_UR_ADD_M_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM11_0_UR_ADD_N = 0x3800;
        constexpr   int PG_URAM11_0_UR_ADD_N_OFFSET = 11;
        constexpr   int PG_URAM11_0_UR_ADD_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM11_0_UR_DAT_M = 0x1c000;
        constexpr   int PG_URAM11_0_UR_DAT_M_OFFSET = 14;
        constexpr   int PG_URAM11_0_UR_DAT_M_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM11_0_UR_DAT_N = 0xe0000;
        constexpr   int PG_URAM11_0_UR_DAT_N_OFFSET = 17;
        constexpr   int PG_URAM11_0_UR_DAT_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM11_0_UR_CG_INV_EOC = 0x100000;
        constexpr   int PG_URAM11_0_UR_CG_INV_EOC_OFFSET = 20;
        constexpr   int PG_URAM11_0_UR_CG_INV_EOC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM11_0_UR_BRA_PF = 0x200000;
        constexpr   int PG_URAM11_0_UR_BRA_PF_OFFSET = 21;
        constexpr   int PG_URAM11_0_UR_BRA_PF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM11_0_UR_BRA_SF = 0x400000;
        constexpr   int PG_URAM11_0_UR_BRA_SF_OFFSET = 22;
        constexpr   int PG_URAM11_0_UR_BRA_SF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM11_0_UR_STOP_NO_BRA = 0x800000;
        constexpr   int PG_URAM11_0_UR_STOP_NO_BRA_OFFSET = 23;
        constexpr   int PG_URAM11_0_UR_STOP_NO_BRA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM11_0_UR_BRA_ANC_BZ = 0x1000000;
        constexpr   int PG_URAM11_0_UR_BRA_ANC_BZ_OFFSET = 24;
        constexpr   int PG_URAM11_0_UR_BRA_ANC_BZ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM11_0_UR_BRA_NO_ANC_BZ = 0x2000000;
        constexpr   int PG_URAM11_0_UR_BRA_NO_ANC_BZ_OFFSET = 25;
        constexpr   int PG_URAM11_0_UR_BRA_NO_ANC_BZ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM11_0_UR_BRA_LVM = 0x4000000;
        constexpr   int PG_URAM11_0_UR_BRA_LVM_OFFSET = 26;
        constexpr   int PG_URAM11_0_UR_BRA_LVM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM11_0_UR_BRA_NO_LVM = 0x8000000;
        constexpr   int PG_URAM11_0_UR_BRA_NO_LVM_OFFSET = 27;
        constexpr   int PG_URAM11_0_UR_BRA_NO_LVM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM11_0_UR_BRA_INV = 0x10000000;
        constexpr   int PG_URAM11_0_UR_BRA_INV_OFFSET = 28;
        constexpr   int PG_URAM11_0_UR_BRA_INV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM11_0_UR_LVM_CNTR_EN = 0x20000000;
        constexpr   int PG_URAM11_0_UR_LVM_CNTR_EN_OFFSET = 29;
        constexpr   int PG_URAM11_0_UR_LVM_CNTR_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM11_0_UR_DBM_EN = 0x40000000;
        constexpr   int PG_URAM11_0_UR_DBM_EN_OFFSET = 30;
        constexpr   int PG_URAM11_0_UR_DBM_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM11_0_UR_ECR_EN = 0x80000000;
        constexpr   int PG_URAM11_0_UR_ECR_EN_OFFSET = 31;
        constexpr   int PG_URAM11_0_UR_ECR_EN_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_URAM12_0
        constexpr  XDB::REG_ADDR_TYPE PG_URAM12_0 = 0x270000;
        constexpr   XDB::REG_MASK_TYPE PG_URAM12_0_UR_MAT = 0xffff;
        constexpr   int PG_URAM12_0_UR_MAT_OFFSET = 0;
        constexpr   int PG_URAM12_0_UR_MAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM12_0_UR_BRA_CG = 0x10000;
        constexpr   int PG_URAM12_0_UR_BRA_CG_OFFSET = 16;
        constexpr   int PG_URAM12_0_UR_BRA_CG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM12_0_UR_LD_OPC = 0x3e0000;
        constexpr   int PG_URAM12_0_UR_LD_OPC_OFFSET = 17;
        constexpr   int PG_URAM12_0_UR_LD_OPC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM12_0_UR_EM_CFG_SEL = 0xc00000;
        constexpr   int PG_URAM12_0_UR_EM_CFG_SEL_OFFSET = 22;
        constexpr   int PG_URAM12_0_UR_EM_CFG_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM12_0_UR_BRA_DRAM_BZ = 0x1000000;
        constexpr   int PG_URAM12_0_UR_BRA_DRAM_BZ_OFFSET = 24;
        constexpr   int PG_URAM12_0_UR_BRA_DRAM_BZ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM12_0_UR_BRA_NO_DRAM_BZ = 0x2000000;
        constexpr   int PG_URAM12_0_UR_BRA_NO_DRAM_BZ_OFFSET = 25;
        constexpr   int PG_URAM12_0_UR_BRA_NO_DRAM_BZ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM12_0_UR_REF_LD_EN = 0x4000000;
        constexpr   int PG_URAM12_0_UR_REF_LD_EN_OFFSET = 26;
        constexpr   int PG_URAM12_0_UR_REF_LD_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM12_0_UR_REF_CNT_EN = 0x8000000;
        constexpr   int PG_URAM12_0_UR_REF_CNT_EN_OFFSET = 27;
        constexpr   int PG_URAM12_0_UR_REF_CNT_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM12_0_UR_BRA_EM0_ECR = 0x10000000;
        constexpr   int PG_URAM12_0_UR_BRA_EM0_ECR_OFFSET = 28;
        constexpr   int PG_URAM12_0_UR_BRA_EM0_ECR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM12_0_UR_BRA_NO_EM0_ECR = 0x20000000;
        constexpr   int PG_URAM12_0_UR_BRA_NO_EM0_ECR_OFFSET = 29;
        constexpr   int PG_URAM12_0_UR_BRA_NO_EM0_ECR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM12_0_UR_BRA_EM1_ECR = 0x40000000;
        constexpr   int PG_URAM12_0_UR_BRA_EM1_ECR_OFFSET = 30;
        constexpr   int PG_URAM12_0_UR_BRA_EM1_ECR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM12_0_UR_BRA_NO_EM1_ECR = 0x80000000;
        constexpr   int PG_URAM12_0_UR_BRA_NO_EM1_ECR_OFFSET = 31;
        constexpr   int PG_URAM12_0_UR_BRA_NO_EM1_ECR_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_URAM13_0
        constexpr  XDB::REG_ADDR_TYPE PG_URAM13_0 = 0x274000;
        constexpr   XDB::REG_MASK_TYPE PG_URAM13_0_UR_RST_LC0 = 0x1;
        constexpr   int PG_URAM13_0_UR_RST_LC0_OFFSET = 0;
        constexpr   int PG_URAM13_0_UR_RST_LC0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM13_0_UR_RST_LC1 = 0x2;
        constexpr   int PG_URAM13_0_UR_RST_LC1_OFFSET = 1;
        constexpr   int PG_URAM13_0_UR_RST_LC1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM13_0_UR_RST_LC2 = 0x4;
        constexpr   int PG_URAM13_0_UR_RST_LC2_OFFSET = 2;
        constexpr   int PG_URAM13_0_UR_RST_LC2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM13_0_UR_RST_LC3 = 0x8;
        constexpr   int PG_URAM13_0_UR_RST_LC3_OFFSET = 3;
        constexpr   int PG_URAM13_0_UR_RST_LC3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM13_0_UR_RST_MAT = 0x10;
        constexpr   int PG_URAM13_0_UR_RST_MAT_OFFSET = 4;
        constexpr   int PG_URAM13_0_UR_RST_MAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM13_0_UR_BRA_BLK0 = 0x20;
        constexpr   int PG_URAM13_0_UR_BRA_BLK0_OFFSET = 5;
        constexpr   int PG_URAM13_0_UR_BRA_BLK0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM13_0_UR_BRA_NO_BLK0 = 0x40;
        constexpr   int PG_URAM13_0_UR_BRA_NO_BLK0_OFFSET = 6;
        constexpr   int PG_URAM13_0_UR_BRA_NO_BLK0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM13_0_UR_EMU_MEM_SEL = 0xe00;
        constexpr   int PG_URAM13_0_UR_EMU_MEM_SEL_OFFSET = 9;
        constexpr   int PG_URAM13_0_UR_EMU_MEM_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM13_0_UR_BRA_BLK1 = 0x1000;
        constexpr   int PG_URAM13_0_UR_BRA_BLK1_OFFSET = 12;
        constexpr   int PG_URAM13_0_UR_BRA_BLK1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM13_0_UR_BRA_NO_BLK1 = 0x2000;
        constexpr   int PG_URAM13_0_UR_BRA_NO_BLK1_OFFSET = 13;
        constexpr   int PG_URAM13_0_UR_BRA_NO_BLK1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM13_0_UR_BRA_MDF = 0x4000;
        constexpr   int PG_URAM13_0_UR_BRA_MDF_OFFSET = 14;
        constexpr   int PG_URAM13_0_UR_BRA_MDF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM13_0_UR_BRA_NO_MDF = 0x8000;
        constexpr   int PG_URAM13_0_UR_BRA_NO_MDF_OFFSET = 15;
        constexpr   int PG_URAM13_0_UR_BRA_NO_MDF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM13_0_UR_MD_MDF_SEL = 0xf0000;
        constexpr   int PG_URAM13_0_UR_MD_MDF_SEL_OFFSET = 16;
        constexpr   int PG_URAM13_0_UR_MD_MDF_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM13_0_UR_MD_SET_SEL = 0x300000;
        constexpr   int PG_URAM13_0_UR_MD_SET_SEL_OFFSET = 20;
        constexpr   int PG_URAM13_0_UR_MD_SET_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM13_0_UR_MD_SET_EN = 0x400000;
        constexpr   int PG_URAM13_0_UR_MD_SET_EN_OFFSET = 22;
        constexpr   int PG_URAM13_0_UR_MD_SET_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM13_0_UR_CYC_CNT_EN = 0x800000;
        constexpr   int PG_URAM13_0_UR_CYC_CNT_EN_OFFSET = 23;
        constexpr   int PG_URAM13_0_UR_CYC_CNT_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM13_0_UR_FS = 0xff000000;
        constexpr   int PG_URAM13_0_UR_FS_OFFSET = 24;
        constexpr   int PG_URAM13_0_UR_FS_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_MD_FDUT_0
        constexpr  XDB::REG_ADDR_TYPE PG_MD_FDUT_0 = 0x2183a0;
        constexpr   XDB::REG_MASK_TYPE PG_MD_FDUT_0_PG_MD_FDUT = 0xff;
        constexpr   int PG_MD_FDUT_0_PG_MD_FDUT_OFFSET = 0;
        constexpr   int PG_MD_FDUT_0_PG_MD_FDUT_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_MD_DUT_EN_0
        constexpr  XDB::REG_ADDR_TYPE PG_MD_DUT_EN_0 = 0x2183a8;
        constexpr   XDB::REG_MASK_TYPE PG_MD_DUT_EN_0_PG_MD_DUT_EN = 0xff;
        constexpr   int PG_MD_DUT_EN_0_PG_MD_DUT_EN_OFFSET = 0;
        constexpr   int PG_MD_DUT_EN_0_PG_MD_DUT_EN_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_MD_CFG0_0
        constexpr  XDB::REG_ADDR_TYPE PG_MD_CFG0_0 = 0x2183ac;
        constexpr   XDB::REG_MASK_TYPE PG_MD_CFG0_0_PG_MD_CFG0 = 0xf;
        constexpr   int PG_MD_CFG0_0_PG_MD_CFG0_OFFSET = 0;
        constexpr   int PG_MD_CFG0_0_PG_MD_CFG0_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_MD_CFG1_0
        constexpr  XDB::REG_ADDR_TYPE PG_MD_CFG1_0 = 0x20009c;
        constexpr   XDB::REG_MASK_TYPE PG_MD_CFG1_0_PG_MD_CFG1 = 0xf;
        constexpr   int PG_MD_CFG1_0_PG_MD_CFG1_OFFSET = 0;
        constexpr   int PG_MD_CFG1_0_PG_MD_CFG1_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_MD_PFSF_SEL_0
        constexpr  XDB::REG_ADDR_TYPE PG_MD_PFSF_SEL_0 = 0x2183b0;
        constexpr   XDB::REG_MASK_TYPE PG_MD_PFSF_SEL_0_PG_MD_PFSF_SEL = 0x1;
        constexpr   int PG_MD_PFSF_SEL_0_PG_MD_PFSF_SEL_OFFSET = 0;
        constexpr   int PG_MD_PFSF_SEL_0_PG_MD_PFSF_SEL_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_MD_DF_INV_0
        constexpr  XDB::REG_ADDR_TYPE PG_MD_DF_INV_0 = 0x21c044;
        constexpr   XDB::REG_MASK_TYPE PG_MD_DF_INV_0_PG_MD_DF_INV = 0xff;
        constexpr   int PG_MD_DF_INV_0_PG_MD_DF_INV_OFFSET = 0;
        constexpr   int PG_MD_DF_INV_0_PG_MD_DF_INV_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_MD_STOP_EN_0
        constexpr  XDB::REG_ADDR_TYPE PG_MD_STOP_EN_0 = 0x2183b4;
        constexpr   XDB::REG_MASK_TYPE PG_MD_STOP_EN_0_PG_MD_STOP_EN = 0x1;
        constexpr   int PG_MD_STOP_EN_0_PG_MD_STOP_EN_OFFSET = 0;
        constexpr   int PG_MD_STOP_EN_0_PG_MD_STOP_EN_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_MD_LD_SEL_0
        constexpr  XDB::REG_ADDR_TYPE PG_MD_LD_SEL_0 = 0x2183b8;
        constexpr   XDB::REG_MASK_TYPE PG_MD_LD_SEL_0_PG_MD_SET0 = 0xff;
        constexpr   int PG_MD_LD_SEL_0_PG_MD_SET0_OFFSET = 0;
        constexpr   int PG_MD_LD_SEL_0_PG_MD_SET0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_MD_LD_SEL_0_PG_MD_SET1 = 0xff00;
        constexpr   int PG_MD_LD_SEL_0_PG_MD_SET1_OFFSET = 8;
        constexpr   int PG_MD_LD_SEL_0_PG_MD_SET1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_MD_LD_SEL_0_PG_MD_SET2 = 0xff0000;
        constexpr   int PG_MD_LD_SEL_0_PG_MD_SET2_OFFSET = 16;
        constexpr   int PG_MD_LD_SEL_0_PG_MD_SET2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_MD_LD_SEL_0_PG_MD_SET3 = 0xff000000;
        constexpr   int PG_MD_LD_SEL_0_PG_MD_SET3_OFFSET = 24;
        constexpr   int PG_MD_LD_SEL_0_PG_MD_SET3_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_MD_MX_DUT0_0
        constexpr  XDB::REG_ADDR_TYPE PG_MD_MX_DUT0_0 = 0x218000;
        constexpr   XDB::REG_MASK_TYPE PG_MD_MX_DUT0_0_PG_MD_MX_DUT0 = 0x3f;
        constexpr   int PG_MD_MX_DUT0_0_PG_MD_MX_DUT0_OFFSET = 0;
        constexpr   int PG_MD_MX_DUT0_0_PG_MD_MX_DUT0_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_MD_MX_DUT1_0
        constexpr  XDB::REG_ADDR_TYPE PG_MD_MX_DUT1_0 = 0x218080;
        constexpr   XDB::REG_MASK_TYPE PG_MD_MX_DUT1_0_PG_MD_MX_DUT1 = 0x3f;
        constexpr   int PG_MD_MX_DUT1_0_PG_MD_MX_DUT1_OFFSET = 0;
        constexpr   int PG_MD_MX_DUT1_0_PG_MD_MX_DUT1_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_MD_MX_DUT2_0
        constexpr  XDB::REG_ADDR_TYPE PG_MD_MX_DUT2_0 = 0x218100;
        constexpr   XDB::REG_MASK_TYPE PG_MD_MX_DUT2_0_PG_MD_MX_DUT2 = 0x3f;
        constexpr   int PG_MD_MX_DUT2_0_PG_MD_MX_DUT2_OFFSET = 0;
        constexpr   int PG_MD_MX_DUT2_0_PG_MD_MX_DUT2_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_MD_MX_DUT3_0
        constexpr  XDB::REG_ADDR_TYPE PG_MD_MX_DUT3_0 = 0x218180;
        constexpr   XDB::REG_MASK_TYPE PG_MD_MX_DUT3_0_PG_MD_MX_DUT3 = 0x3f;
        constexpr   int PG_MD_MX_DUT3_0_PG_MD_MX_DUT3_OFFSET = 0;
        constexpr   int PG_MD_MX_DUT3_0_PG_MD_MX_DUT3_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_MD_MX_DUT4_0
        constexpr  XDB::REG_ADDR_TYPE PG_MD_MX_DUT4_0 = 0x218200;
        constexpr   XDB::REG_MASK_TYPE PG_MD_MX_DUT4_0_PG_MD_MX_DUT4 = 0x3f;
        constexpr   int PG_MD_MX_DUT4_0_PG_MD_MX_DUT4_OFFSET = 0;
        constexpr   int PG_MD_MX_DUT4_0_PG_MD_MX_DUT4_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_MD_MX_DUT5_0
        constexpr  XDB::REG_ADDR_TYPE PG_MD_MX_DUT5_0 = 0x218280;
        constexpr   XDB::REG_MASK_TYPE PG_MD_MX_DUT5_0_PG_MD_MX_DUT5 = 0x3f;
        constexpr   int PG_MD_MX_DUT5_0_PG_MD_MX_DUT5_OFFSET = 0;
        constexpr   int PG_MD_MX_DUT5_0_PG_MD_MX_DUT5_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_MD_MX_DUT6_0
        constexpr  XDB::REG_ADDR_TYPE PG_MD_MX_DUT6_0 = 0x218300;
        constexpr   XDB::REG_MASK_TYPE PG_MD_MX_DUT6_0_PG_MD_MX_DUT6 = 0x3f;
        constexpr   int PG_MD_MX_DUT6_0_PG_MD_MX_DUT6_OFFSET = 0;
        constexpr   int PG_MD_MX_DUT6_0_PG_MD_MX_DUT6_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_MD_MX_DUT7_0
        constexpr  XDB::REG_ADDR_TYPE PG_MD_MX_DUT7_0 = 0x218380;
        constexpr   XDB::REG_MASK_TYPE PG_MD_MX_DUT7_0_PG_MD_MX_DUT7 = 0x3f;
        constexpr   int PG_MD_MX_DUT7_0_PG_MD_MX_DUT7_OFFSET = 0;
        constexpr   int PG_MD_MX_DUT7_0_PG_MD_MX_DUT7_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_MD_RST_EN_0
        constexpr  XDB::REG_ADDR_TYPE PG_MD_RST_EN_0 = 0x21c000;
        constexpr   XDB::REG_MASK_TYPE PG_MD_RST_EN_0_PG_MD_RST_EN = 0x1;
        constexpr   int PG_MD_RST_EN_0_PG_MD_RST_EN_OFFSET = 0;
        constexpr   int PG_MD_RST_EN_0_PG_MD_RST_EN_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_MD_MX_WE_0
        constexpr  XDB::REG_ADDR_TYPE PG_MD_MX_WE_0 = 0x2183bc;
        constexpr   XDB::REG_MASK_TYPE PG_MD_MX_WE_0_PG_MD_MX_WE = 0xf;
        constexpr   int PG_MD_MX_WE_0_PG_MD_MX_WE_OFFSET = 0;
        constexpr   int PG_MD_MX_WE_0_PG_MD_MX_WE_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_MD_MX_IGNF_0
        constexpr  XDB::REG_ADDR_TYPE PG_MD_MX_IGNF_0 = 0x2183c0;
        constexpr   XDB::REG_MASK_TYPE PG_MD_MX_IGNF_0_PG_MD_MX_IGNF = 0xf;
        constexpr   int PG_MD_MX_IGNF_0_PG_MD_MX_IGNF_OFFSET = 0;
        constexpr   int PG_MD_MX_IGNF_0_PG_MD_MX_IGNF_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_BLK_CNTR_SEL0_0
        constexpr  XDB::REG_ADDR_TYPE PG_BLK_CNTR_SEL0_0 = 0x2183c4;
        constexpr   XDB::REG_MASK_TYPE PG_BLK_CNTR_SEL0_0_PG_BLK_CNTR_SEL0 = 0x1f;
        constexpr   int PG_BLK_CNTR_SEL0_0_PG_BLK_CNTR_SEL0_OFFSET = 0;
        constexpr   int PG_BLK_CNTR_SEL0_0_PG_BLK_CNTR_SEL0_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_REF_HI16_0
        constexpr  XDB::REG_ADDR_TYPE PG_REF_HI16_0 = 0x2183c8;
        constexpr   XDB::REG_MASK_TYPE PG_REF_HI16_0_PG_REF_HI16 = 0x1;
        constexpr   int PG_REF_HI16_0_PG_REF_HI16_OFFSET = 0;
        constexpr   int PG_REF_HI16_0_PG_REF_HI16_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_BAD_BLK_RAM0_0
        constexpr  XDB::REG_ADDR_TYPE PG_BAD_BLK_RAM0_0 = 0x21a000;
        constexpr   XDB::REG_MASK_TYPE PG_BAD_BLK_RAM0_0_PG_BAD_BLK_RAM0 = 0xffffffff;
        constexpr   int PG_BAD_BLK_RAM0_0_PG_BAD_BLK_RAM0_OFFSET = 0;
        constexpr   int PG_BAD_BLK_RAM0_0_PG_BAD_BLK_RAM0_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_BAD_BLK_RAM1_0
        constexpr  XDB::REG_ADDR_TYPE PG_BAD_BLK_RAM1_0 = 0x21e000;
        constexpr   XDB::REG_MASK_TYPE PG_BAD_BLK_RAM1_0_PG_BAD_BLK_RAM1 = 0xffffffff;
        constexpr   int PG_BAD_BLK_RAM1_0_PG_BAD_BLK_RAM1_OFFSET = 0;
        constexpr   int PG_BAD_BLK_RAM1_0_PG_BAD_BLK_RAM1_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_BLK_PFSF_SEL_0
        constexpr  XDB::REG_ADDR_TYPE PG_BLK_PFSF_SEL_0 = 0x2183cc;
        constexpr   XDB::REG_MASK_TYPE PG_BLK_PFSF_SEL_0_PG_BLK_PFSF_SEL = 0x1;
        constexpr   int PG_BLK_PFSF_SEL_0_PG_BLK_PFSF_SEL_OFFSET = 0;
        constexpr   int PG_BLK_PFSF_SEL_0_PG_BLK_PFSF_SEL_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_TOT_SF_SEL_0
        constexpr  XDB::REG_ADDR_TYPE PG_TOT_SF_SEL_0 = 0x21c004;
        constexpr   XDB::REG_MASK_TYPE PG_TOT_SF_SEL_0_PG_TOT_SF_SEL = 0x1;
        constexpr   int PG_TOT_SF_SEL_0_PG_TOT_SF_SEL_OFFSET = 0;
        constexpr   int PG_TOT_SF_SEL_0_PG_TOT_SF_SEL_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_EM_ACT0_0
        constexpr  XDB::REG_ADDR_TYPE PG_EM_ACT0_0 = 0x21c028;
        constexpr   XDB::REG_MASK_TYPE PG_EM_ACT0_0_PG_EM_ACT0 = 0x1;
        constexpr   int PG_EM_ACT0_0_PG_EM_ACT0_OFFSET = 0;
        constexpr   int PG_EM_ACT0_0_PG_EM_ACT0_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_EM_ACT1_0
        constexpr  XDB::REG_ADDR_TYPE PG_EM_ACT1_0 = 0x21c02c;
        constexpr   XDB::REG_MASK_TYPE PG_EM_ACT1_0_PG_EM_ACT1 = 0x1;
        constexpr   int PG_EM_ACT1_0_PG_EM_ACT1_OFFSET = 0;
        constexpr   int PG_EM_ACT1_0_PG_EM_ACT1_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_EM_ACT2_0
        constexpr  XDB::REG_ADDR_TYPE PG_EM_ACT2_0 = 0x21c030;
        constexpr   XDB::REG_MASK_TYPE PG_EM_ACT2_0_PG_EM_ACT2 = 0x1;
        constexpr   int PG_EM_ACT2_0_PG_EM_ACT2_OFFSET = 0;
        constexpr   int PG_EM_ACT2_0_PG_EM_ACT2_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_EM_ACT3_0
        constexpr  XDB::REG_ADDR_TYPE PG_EM_ACT3_0 = 0x21c034;
        constexpr   XDB::REG_MASK_TYPE PG_EM_ACT3_0_PG_EM_ACT3 = 0x1;
        constexpr   int PG_EM_ACT3_0_PG_EM_ACT3_OFFSET = 0;
        constexpr   int PG_EM_ACT3_0_PG_EM_ACT3_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_BLK_MD_EN_0
        constexpr  XDB::REG_ADDR_TYPE PG_BLK_MD_EN_0 = 0x21c038;
        constexpr   XDB::REG_MASK_TYPE PG_BLK_MD_EN_0_PG_BLK_MD_EN = 0x1;
        constexpr   int PG_BLK_MD_EN_0_PG_BLK_MD_EN_OFFSET = 0;
        constexpr   int PG_BLK_MD_EN_0_PG_BLK_MD_EN_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_TP_MIX_M_0
        constexpr  XDB::REG_ADDR_TYPE PG_TP_MIX_M_0 = 0x21c040;
        constexpr   XDB::REG_MASK_TYPE PG_TP_MIX_M_0_PG_TP_MIX_MA = 0xff;
        constexpr   int PG_TP_MIX_M_0_PG_TP_MIX_MA_OFFSET = 0;
        constexpr   int PG_TP_MIX_M_0_PG_TP_MIX_MA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_TP_MIX_M_0_PG_TP_MIX_MB = 0xff00;
        constexpr   int PG_TP_MIX_M_0_PG_TP_MIX_MB_OFFSET = 8;
        constexpr   int PG_TP_MIX_M_0_PG_TP_MIX_MB_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_TP_MIX_N_0
        constexpr  XDB::REG_ADDR_TYPE PG_TP_MIX_N_0 = 0x21c048;
        constexpr   XDB::REG_MASK_TYPE PG_TP_MIX_N_0_PG_TP_MIX_NA = 0xff;
        constexpr   int PG_TP_MIX_N_0_PG_TP_MIX_NA_OFFSET = 0;
        constexpr   int PG_TP_MIX_N_0_PG_TP_MIX_NA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_TP_MIX_N_0_PG_TP_MIX_NB = 0xff00;
        constexpr   int PG_TP_MIX_N_0_PG_TP_MIX_NB_OFFSET = 8;
        constexpr   int PG_TP_MIX_N_0_PG_TP_MIX_NB_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_ECR_ADD_MIN_0
        constexpr  XDB::REG_ADDR_TYPE PG_ECR_ADD_MIN_0 = 0x21c090;
        constexpr   XDB::REG_MASK_TYPE PG_ECR_ADD_MIN_0_PG_ECR_ADD_MIN = 0xffffffff;
        constexpr   int PG_ECR_ADD_MIN_0_PG_ECR_ADD_MIN_OFFSET = 0;
        constexpr   int PG_ECR_ADD_MIN_0_PG_ECR_ADD_MIN_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_ECR_ADD_MAX_0
        constexpr  XDB::REG_ADDR_TYPE PG_ECR_ADD_MAX_0 = 0x21c094;
        constexpr   XDB::REG_MASK_TYPE PG_ECR_ADD_MAX_0_PG_ECR_ADD_MAX = 0xffffffff;
        constexpr   int PG_ECR_ADD_MAX_0_PG_ECR_ADD_MAX_OFFSET = 0;
        constexpr   int PG_ECR_ADD_MAX_0_PG_ECR_ADD_MAX_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_K2_XA_0
        constexpr  XDB::REG_ADDR_TYPE PG_K2_XA_0 = 0x21c098;
        constexpr   XDB::REG_MASK_TYPE PG_K2_XA_0_PG_K2_XA = 0x1;
        constexpr   int PG_K2_XA_0_PG_K2_XA_OFFSET = 0;
        constexpr   int PG_K2_XA_0_PG_K2_XA_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_LVM_ADD_MIN_0
        constexpr  XDB::REG_ADDR_TYPE PG_LVM_ADD_MIN_0 = 0x21c09c;
        constexpr   XDB::REG_MASK_TYPE PG_LVM_ADD_MIN_0_PG_LVM_ADD_MIN = 0xffffffff;
        constexpr   int PG_LVM_ADD_MIN_0_PG_LVM_ADD_MIN_OFFSET = 0;
        constexpr   int PG_LVM_ADD_MIN_0_PG_LVM_ADD_MIN_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_LVM_ADD_MAX_0
        constexpr  XDB::REG_ADDR_TYPE PG_LVM_ADD_MAX_0 = 0x21c0bc;
        constexpr   XDB::REG_MASK_TYPE PG_LVM_ADD_MAX_0_PG_LVM_ADD_MAX = 0xffffffff;
        constexpr   int PG_LVM_ADD_MAX_0_PG_LVM_ADD_MAX_OFFSET = 0;
        constexpr   int PG_LVM_ADD_MAX_0_PG_LVM_ADD_MAX_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_FLG_DEL_SEL_0
        constexpr  XDB::REG_ADDR_TYPE PG_FLG_DEL_SEL_0 = 0x21c800;
        constexpr   XDB::REG_MASK_TYPE PG_FLG_DEL_SEL_0_PG_FLG_DEL_SEL = 0xf;
        constexpr   int PG_FLG_DEL_SEL_0_PG_FLG_DEL_SEL_OFFSET = 0;
        constexpr   int PG_FLG_DEL_SEL_0_PG_FLG_DEL_SEL_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_RAM_SUB_RTN_STCK_0
        constexpr  XDB::REG_ADDR_TYPE PG_RAM_SUB_RTN_STCK_0 = 0x284f00;
        constexpr   XDB::REG_MASK_TYPE PG_RAM_SUB_RTN_STCK_0_PG_RAM_SUB_RTN_STCK = 0x7ff;
        constexpr   int PG_RAM_SUB_RTN_STCK_0_PG_RAM_SUB_RTN_STCK_OFFSET = 0;
        constexpr   int PG_RAM_SUB_RTN_STCK_0_PG_RAM_SUB_RTN_STCK_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_SHTC_DG_FF_0
        constexpr  XDB::REG_ADDR_TYPE PG_SHTC_DG_FF_0 = 0x284f40;
        constexpr   XDB::REG_MASK_TYPE PG_SHTC_DG_FF_0_PG_SHTC_DG_FF = 0xffffffff;
        constexpr   int PG_SHTC_DG_FF_0_PG_SHTC_DG_FF_OFFSET = 0;
        constexpr   int PG_SHTC_DG_FF_0_PG_SHTC_DG_FF_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_SHTC_DG_FF_MSB_0
        constexpr  XDB::REG_ADDR_TYPE PG_SHTC_DG_FF_MSB_0 = 0x284f80;
        constexpr   XDB::REG_MASK_TYPE PG_SHTC_DG_FF_MSB_0_PG_SHTC_DG_FF_MSB = 0xffff;
        constexpr   int PG_SHTC_DG_FF_MSB_0_PG_SHTC_DG_FF_MSB_OFFSET = 0;
        constexpr   int PG_SHTC_DG_FF_MSB_0_PG_SHTC_DG_FF_MSB_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_STOP_SF_0
        constexpr  XDB::REG_ADDR_TYPE PG_STOP_SF_0 = 0x2183fc;
        constexpr   XDB::REG_MASK_TYPE PG_STOP_SF_0_PG_STOP_SF = 0x1;
        constexpr   int PG_STOP_SF_0_PG_STOP_SF_OFFSET = 0;
        constexpr   int PG_STOP_SF_0_PG_STOP_SF_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_PF_STRT_0
        constexpr  XDB::REG_ADDR_TYPE PG_PF_STRT_0 = 0x21cc00;
        constexpr   XDB::REG_MASK_TYPE PG_PF_STRT_0_PG_PF_STRT = 0x1;
        constexpr   int PG_PF_STRT_0_PG_PF_STRT_OFFSET = 0;
        constexpr   int PG_PF_STRT_0_PG_PF_STRT_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_PF_END_0
        constexpr  XDB::REG_ADDR_TYPE PG_PF_END_0 = 0x21cc04;
        constexpr   XDB::REG_MASK_TYPE PG_PF_END_0_PG_PF_END = 0x1;
        constexpr   int PG_PF_END_0_PG_PF_END_OFFSET = 0;
        constexpr   int PG_PF_END_0_PG_PF_END_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_SF_CLCT_0
        constexpr  XDB::REG_ADDR_TYPE PG_SF_CLCT_0 = 0x21cc20;
        constexpr   XDB::REG_MASK_TYPE PG_SF_CLCT_0_PG_SF_CLCT = 0x1f;
        constexpr   int PG_SF_CLCT_0_PG_SF_CLCT_OFFSET = 0;
        constexpr   int PG_SF_CLCT_0_PG_SF_CLCT_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_SF_END_0
        constexpr  XDB::REG_ADDR_TYPE PG_SF_END_0 = 0x21cc24;
        constexpr   XDB::REG_MASK_TYPE PG_SF_END_0_PG_SF_END = 0x1;
        constexpr   int PG_SF_END_0_PG_SF_END_OFFSET = 0;
        constexpr   int PG_SF_END_0_PG_SF_END_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_SF_DEL_0
        constexpr  XDB::REG_ADDR_TYPE PG_SF_DEL_0 = 0x21cc28;
        constexpr   XDB::REG_MASK_TYPE PG_SF_DEL_0_PG_SF_DEL = 0x1f;
        constexpr   int PG_SF_DEL_0_PG_SF_DEL_OFFSET = 0;
        constexpr   int PG_SF_DEL_0_PG_SF_DEL_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_SF_BACK_DEL_0
        constexpr  XDB::REG_ADDR_TYPE PG_SF_BACK_DEL_0 = 0x21cc2c;
        constexpr   XDB::REG_MASK_TYPE PG_SF_BACK_DEL_0_PG_SF_BACK_DEL = 0x1f;
        constexpr   int PG_SF_BACK_DEL_0_PG_SF_BACK_DEL_OFFSET = 0;
        constexpr   int PG_SF_BACK_DEL_0_PG_SF_BACK_DEL_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_SF_IN_DEL_0
        constexpr  XDB::REG_ADDR_TYPE PG_SF_IN_DEL_0 = 0x21cc30;
        constexpr   XDB::REG_MASK_TYPE PG_SF_IN_DEL_0_PG_SF_IN_DEL = 0x1f;
        constexpr   int PG_SF_IN_DEL_0_PG_SF_IN_DEL_OFFSET = 0;
        constexpr   int PG_SF_IN_DEL_0_PG_SF_IN_DEL_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_SF_BACK_OUT_DEL_0
        constexpr  XDB::REG_ADDR_TYPE PG_SF_BACK_OUT_DEL_0 = 0x21cc34;
        constexpr   XDB::REG_MASK_TYPE PG_SF_BACK_OUT_DEL_0_PG_SF_BACK_OUT_DEL = 0x1f;
        constexpr   int PG_SF_BACK_OUT_DEL_0_PG_SF_BACK_OUT_DEL_OFFSET = 0;
        constexpr   int PG_SF_BACK_OUT_DEL_0_PG_SF_BACK_OUT_DEL_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_SF_OUT_REG_0
        constexpr  XDB::REG_ADDR_TYPE PG_SF_OUT_REG_0 = 0x21cc38;
        constexpr   XDB::REG_MASK_TYPE PG_SF_OUT_REG_0_PG_SF_OUT_REG = 0x1;
        constexpr   int PG_SF_OUT_REG_0_PG_SF_OUT_REG_OFFSET = 0;
        constexpr   int PG_SF_OUT_REG_0_PG_SF_OUT_REG_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_SF_IN_BACK_REG_0
        constexpr  XDB::REG_ADDR_TYPE PG_SF_IN_BACK_REG_0 = 0x21cc3c;
        constexpr   XDB::REG_MASK_TYPE PG_SF_IN_BACK_REG_0_PG_SF_IN_BACK_REG = 0x1;
        constexpr   int PG_SF_IN_BACK_REG_0_PG_SF_IN_BACK_REG_OFFSET = 0;
        constexpr   int PG_SF_IN_BACK_REG_0_PG_SF_IN_BACK_REG_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_ANC_BSY_CLCT_0
        constexpr  XDB::REG_ADDR_TYPE PG_ANC_BSY_CLCT_0 = 0x21cc40;
        constexpr   XDB::REG_MASK_TYPE PG_ANC_BSY_CLCT_0_PG_ANC_BSY_CLCT = 0x1f;
        constexpr   int PG_ANC_BSY_CLCT_0_PG_ANC_BSY_CLCT_OFFSET = 0;
        constexpr   int PG_ANC_BSY_CLCT_0_PG_ANC_BSY_CLCT_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_ANC_BSY_END_0
        constexpr  XDB::REG_ADDR_TYPE PG_ANC_BSY_END_0 = 0x21cc44;
        constexpr   XDB::REG_MASK_TYPE PG_ANC_BSY_END_0_PG_ANC_BSY_END = 0x1;
        constexpr   int PG_ANC_BSY_END_0_PG_ANC_BSY_END_OFFSET = 0;
        constexpr   int PG_ANC_BSY_END_0_PG_ANC_BSY_END_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_ANC_BSY_DEL_0
        constexpr  XDB::REG_ADDR_TYPE PG_ANC_BSY_DEL_0 = 0x21cc48;
        constexpr   XDB::REG_MASK_TYPE PG_ANC_BSY_DEL_0_PG_ANC_BSY_DEL = 0x1f;
        constexpr   int PG_ANC_BSY_DEL_0_PG_ANC_BSY_DEL_OFFSET = 0;
        constexpr   int PG_ANC_BSY_DEL_0_PG_ANC_BSY_DEL_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_ANC_BSY_BACK_DEL_0
        constexpr  XDB::REG_ADDR_TYPE PG_ANC_BSY_BACK_DEL_0 = 0x21cc4c;
        constexpr   XDB::REG_MASK_TYPE PG_ANC_BSY_BACK_DEL_0_PG_ANC_BSY_BACK_DEL = 0x1f;
        constexpr   int PG_ANC_BSY_BACK_DEL_0_PG_ANC_BSY_BACK_DEL_OFFSET = 0;
        constexpr   int PG_ANC_BSY_BACK_DEL_0_PG_ANC_BSY_BACK_DEL_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_ANC_BSY_IN_DEL_0
        constexpr  XDB::REG_ADDR_TYPE PG_ANC_BSY_IN_DEL_0 = 0x21cc50;
        constexpr   XDB::REG_MASK_TYPE PG_ANC_BSY_IN_DEL_0_PG_ANC_BSY_IN_DEL = 0x1f;
        constexpr   int PG_ANC_BSY_IN_DEL_0_PG_ANC_BSY_IN_DEL_OFFSET = 0;
        constexpr   int PG_ANC_BSY_IN_DEL_0_PG_ANC_BSY_IN_DEL_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_ANC_BSY_BACK_OUT_DEL_0
        constexpr  XDB::REG_ADDR_TYPE PG_ANC_BSY_BACK_OUT_DEL_0 = 0x21cc54;
        constexpr   XDB::REG_MASK_TYPE PG_ANC_BSY_BACK_OUT_DEL_0_PG_ANC_BSY_BACK_OUT_DEL = 0x1f;
        constexpr   int PG_ANC_BSY_BACK_OUT_DEL_0_PG_ANC_BSY_BACK_OUT_DEL_OFFSET = 0;
        constexpr   int PG_ANC_BSY_BACK_OUT_DEL_0_PG_ANC_BSY_BACK_OUT_DEL_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_ANC_BSY_OUT_REG_0
        constexpr  XDB::REG_ADDR_TYPE PG_ANC_BSY_OUT_REG_0 = 0x21cc58;
        constexpr   XDB::REG_MASK_TYPE PG_ANC_BSY_OUT_REG_0_PG_ANC_BSY_OUT_REG = 0x1;
        constexpr   int PG_ANC_BSY_OUT_REG_0_PG_ANC_BSY_OUT_REG_OFFSET = 0;
        constexpr   int PG_ANC_BSY_OUT_REG_0_PG_ANC_BSY_OUT_REG_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_ANC_BSY_IN_BACK_REG_0
        constexpr  XDB::REG_ADDR_TYPE PG_ANC_BSY_IN_BACK_REG_0 = 0x21cc5c;
        constexpr   XDB::REG_MASK_TYPE PG_ANC_BSY_IN_BACK_REG_0_PG_ANC_BSY_IN_BACK_REG = 0x1;
        constexpr   int PG_ANC_BSY_IN_BACK_REG_0_PG_ANC_BSY_IN_BACK_REG_OFFSET = 0;
        constexpr   int PG_ANC_BSY_IN_BACK_REG_0_PG_ANC_BSY_IN_BACK_REG_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_DRAM_BSY_CLCT_0
        constexpr  XDB::REG_ADDR_TYPE PG_DRAM_BSY_CLCT_0 = 0x21cc60;
        constexpr   XDB::REG_MASK_TYPE PG_DRAM_BSY_CLCT_0_PG_DRAM_BSY_CLCT = 0x1f;
        constexpr   int PG_DRAM_BSY_CLCT_0_PG_DRAM_BSY_CLCT_OFFSET = 0;
        constexpr   int PG_DRAM_BSY_CLCT_0_PG_DRAM_BSY_CLCT_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_DRAM_BSY_END_0
        constexpr  XDB::REG_ADDR_TYPE PG_DRAM_BSY_END_0 = 0x21cc64;
        constexpr   XDB::REG_MASK_TYPE PG_DRAM_BSY_END_0_PG_DRAM_BSY_END = 0x1;
        constexpr   int PG_DRAM_BSY_END_0_PG_DRAM_BSY_END_OFFSET = 0;
        constexpr   int PG_DRAM_BSY_END_0_PG_DRAM_BSY_END_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_DRAM_BSY_DEL_0
        constexpr  XDB::REG_ADDR_TYPE PG_DRAM_BSY_DEL_0 = 0x21cc68;
        constexpr   XDB::REG_MASK_TYPE PG_DRAM_BSY_DEL_0_PG_DRAM_BSY_DEL = 0x1f;
        constexpr   int PG_DRAM_BSY_DEL_0_PG_DRAM_BSY_DEL_OFFSET = 0;
        constexpr   int PG_DRAM_BSY_DEL_0_PG_DRAM_BSY_DEL_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_DRAM_BSY_BACK_DEL_0
        constexpr  XDB::REG_ADDR_TYPE PG_DRAM_BSY_BACK_DEL_0 = 0x21cc6c;
        constexpr   XDB::REG_MASK_TYPE PG_DRAM_BSY_BACK_DEL_0_PG_DRAM_BSY_BACK_DEL = 0x1f;
        constexpr   int PG_DRAM_BSY_BACK_DEL_0_PG_DRAM_BSY_BACK_DEL_OFFSET = 0;
        constexpr   int PG_DRAM_BSY_BACK_DEL_0_PG_DRAM_BSY_BACK_DEL_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_DRAM_BSY_IN_DEL_0
        constexpr  XDB::REG_ADDR_TYPE PG_DRAM_BSY_IN_DEL_0 = 0x21cc70;
        constexpr   XDB::REG_MASK_TYPE PG_DRAM_BSY_IN_DEL_0_PG_DRAM_BSY_IN_DEL = 0x1f;
        constexpr   int PG_DRAM_BSY_IN_DEL_0_PG_DRAM_BSY_IN_DEL_OFFSET = 0;
        constexpr   int PG_DRAM_BSY_IN_DEL_0_PG_DRAM_BSY_IN_DEL_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_DRAM_BSY_BACK_OUT_DEL_0
        constexpr  XDB::REG_ADDR_TYPE PG_DRAM_BSY_BACK_OUT_DEL_0 = 0x21cc74;
        constexpr   XDB::REG_MASK_TYPE PG_DRAM_BSY_BACK_OUT_DEL_0_PG_DRAM_BSY_BACK_OUT_DEL = 0x1f;
        constexpr   int PG_DRAM_BSY_BACK_OUT_DEL_0_PG_DRAM_BSY_BACK_OUT_DEL_OFFSET = 0;
        constexpr   int PG_DRAM_BSY_BACK_OUT_DEL_0_PG_DRAM_BSY_BACK_OUT_DEL_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_DRAM_BSY_OUT_REG_0
        constexpr  XDB::REG_ADDR_TYPE PG_DRAM_BSY_OUT_REG_0 = 0x21cc78;
        constexpr   XDB::REG_MASK_TYPE PG_DRAM_BSY_OUT_REG_0_PG_DRAM_BSY_OUT_REG = 0x1;
        constexpr   int PG_DRAM_BSY_OUT_REG_0_PG_DRAM_BSY_OUT_REG_OFFSET = 0;
        constexpr   int PG_DRAM_BSY_OUT_REG_0_PG_DRAM_BSY_OUT_REG_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_DRAM_BSY_IN_BACK_REG_0
        constexpr  XDB::REG_ADDR_TYPE PG_DRAM_BSY_IN_BACK_REG_0 = 0x21cc7c;
        constexpr   XDB::REG_MASK_TYPE PG_DRAM_BSY_IN_BACK_REG_0_PG_DRAM_BSY_IN_BACK_REG = 0x1;
        constexpr   int PG_DRAM_BSY_IN_BACK_REG_0_PG_DRAM_BSY_IN_BACK_REG_OFFSET = 0;
        constexpr   int PG_DRAM_BSY_IN_BACK_REG_0_PG_DRAM_BSY_IN_BACK_REG_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_IN_EM0_ES_EXT_0
        constexpr  XDB::REG_ADDR_TYPE PG_IN_EM0_ES_EXT_0 = 0x285000;
        constexpr   XDB::REG_MASK_TYPE PG_IN_EM0_ES_EXT_0_PG_IN_EM0_ES_EXT = 0x7ffff;
        constexpr   int PG_IN_EM0_ES_EXT_0_PG_IN_EM0_ES_EXT_OFFSET = 0;
        constexpr   int PG_IN_EM0_ES_EXT_0_PG_IN_EM0_ES_EXT_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_IN_EM0_A_DAT_0
        constexpr  XDB::REG_ADDR_TYPE PG_IN_EM0_A_DAT_0 = 0x285004;
        constexpr   XDB::REG_MASK_TYPE PG_IN_EM0_A_DAT_0_PG_IN_EM0_A_DAT = 0xffffffff;
        constexpr   int PG_IN_EM0_A_DAT_0_PG_IN_EM0_A_DAT_OFFSET = 0;
        constexpr   int PG_IN_EM0_A_DAT_0_PG_IN_EM0_A_DAT_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_IN_EM0_A_DAT_MS_0
        constexpr  XDB::REG_ADDR_TYPE PG_IN_EM0_A_DAT_MS_0 = 0x285008;
        constexpr   XDB::REG_MASK_TYPE PG_IN_EM0_A_DAT_MS_0_PG_IN_EM0_A_DAT_MS = 0xffff;
        constexpr   int PG_IN_EM0_A_DAT_MS_0_PG_IN_EM0_A_DAT_MS_OFFSET = 0;
        constexpr   int PG_IN_EM0_A_DAT_MS_0_PG_IN_EM0_A_DAT_MS_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_IN_EM0_B_DAT_0
        constexpr  XDB::REG_ADDR_TYPE PG_IN_EM0_B_DAT_0 = 0x28500c;
        constexpr   XDB::REG_MASK_TYPE PG_IN_EM0_B_DAT_0_PG_IN_EM0_B_DAT = 0xffffffff;
        constexpr   int PG_IN_EM0_B_DAT_0_PG_IN_EM0_B_DAT_OFFSET = 0;
        constexpr   int PG_IN_EM0_B_DAT_0_PG_IN_EM0_B_DAT_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_IN_EM0_B_DAT_MS_0
        constexpr  XDB::REG_ADDR_TYPE PG_IN_EM0_B_DAT_MS_0 = 0x285010;
        constexpr   XDB::REG_MASK_TYPE PG_IN_EM0_B_DAT_MS_0_PG_IN_EM0_B_DAT_MS = 0xffff;
        constexpr   int PG_IN_EM0_B_DAT_MS_0_PG_IN_EM0_B_DAT_MS_OFFSET = 0;
        constexpr   int PG_IN_EM0_B_DAT_MS_0_PG_IN_EM0_B_DAT_MS_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_IN_EM0_A_DAT_EN_0
        constexpr  XDB::REG_ADDR_TYPE PG_IN_EM0_A_DAT_EN_0 = 0x285014;
        constexpr   XDB::REG_MASK_TYPE PG_IN_EM0_A_DAT_EN_0_PG_IN_EM0_A_DAT_EN = 0x1;
        constexpr   int PG_IN_EM0_A_DAT_EN_0_PG_IN_EM0_A_DAT_EN_OFFSET = 0;
        constexpr   int PG_IN_EM0_A_DAT_EN_0_PG_IN_EM0_A_DAT_EN_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_IN_EM0_B_DAT_EN_0
        constexpr  XDB::REG_ADDR_TYPE PG_IN_EM0_B_DAT_EN_0 = 0x285018;
        constexpr   XDB::REG_MASK_TYPE PG_IN_EM0_B_DAT_EN_0_PG_IN_EM0_B_DAT_EN = 0x1;
        constexpr   int PG_IN_EM0_B_DAT_EN_0_PG_IN_EM0_B_DAT_EN_OFFSET = 0;
        constexpr   int PG_IN_EM0_B_DAT_EN_0_PG_IN_EM0_B_DAT_EN_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_IN_EM0_ECR_FLG_0
        constexpr  XDB::REG_ADDR_TYPE PG_IN_EM0_ECR_FLG_0 = 0x28501c;
        constexpr   XDB::REG_MASK_TYPE PG_IN_EM0_ECR_FLG_0_PG_IN_EM0_ECR_FLG = 0x1;
        constexpr   int PG_IN_EM0_ECR_FLG_0_PG_IN_EM0_ECR_FLG_OFFSET = 0;
        constexpr   int PG_IN_EM0_ECR_FLG_0_PG_IN_EM0_ECR_FLG_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_OUT_EM0_CH_1_SF_0
        constexpr  XDB::REG_ADDR_TYPE PG_OUT_EM0_CH_1_SF_0 = 0x285020;
        constexpr   XDB::REG_MASK_TYPE PG_OUT_EM0_CH_1_SF_0_PG_OUT_EM0_CH_1_SF = 0xffffffff;
        constexpr   int PG_OUT_EM0_CH_1_SF_0_PG_OUT_EM0_CH_1_SF_OFFSET = 0;
        constexpr   int PG_OUT_EM0_CH_1_SF_0_PG_OUT_EM0_CH_1_SF_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_OUT_EM0_CH_1_SF_MS_0
        constexpr  XDB::REG_ADDR_TYPE PG_OUT_EM0_CH_1_SF_MS_0 = 0x285024;
        constexpr   XDB::REG_MASK_TYPE PG_OUT_EM0_CH_1_SF_MS_0_PG_OUT_EM0_CH_1_SF_MS = 0xffff;
        constexpr   int PG_OUT_EM0_CH_1_SF_MS_0_PG_OUT_EM0_CH_1_SF_MS_OFFSET = 0;
        constexpr   int PG_OUT_EM0_CH_1_SF_MS_0_PG_OUT_EM0_CH_1_SF_MS_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_OUT_EM0_CH_2_SF_0
        constexpr  XDB::REG_ADDR_TYPE PG_OUT_EM0_CH_2_SF_0 = 0x285028;
        constexpr   XDB::REG_MASK_TYPE PG_OUT_EM0_CH_2_SF_0_PG_OUT_EM0_CH_2_SF = 0xffffffff;
        constexpr   int PG_OUT_EM0_CH_2_SF_0_PG_OUT_EM0_CH_2_SF_OFFSET = 0;
        constexpr   int PG_OUT_EM0_CH_2_SF_0_PG_OUT_EM0_CH_2_SF_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_OUT_EM0_CH_2_SF_MS_0
        constexpr  XDB::REG_ADDR_TYPE PG_OUT_EM0_CH_2_SF_MS_0 = 0x28502c;
        constexpr   XDB::REG_MASK_TYPE PG_OUT_EM0_CH_2_SF_MS_0_PG_OUT_EM0_CH_2_SF_MS = 0xffff;
        constexpr   int PG_OUT_EM0_CH_2_SF_MS_0_PG_OUT_EM0_CH_2_SF_MS_OFFSET = 0;
        constexpr   int PG_OUT_EM0_CH_2_SF_MS_0_PG_OUT_EM0_CH_2_SF_MS_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_OUT_EM0_ADD_0
        constexpr  XDB::REG_ADDR_TYPE PG_OUT_EM0_ADD_0 = 0x285030;
        constexpr   XDB::REG_MASK_TYPE PG_OUT_EM0_ADD_0_PG_OUT_EM0_ADD = 0xffffffff;
        constexpr   int PG_OUT_EM0_ADD_0_PG_OUT_EM0_ADD_OFFSET = 0;
        constexpr   int PG_OUT_EM0_ADD_0_PG_OUT_EM0_ADD_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_OUT_EM0_ADD_ALT_0
        constexpr  XDB::REG_ADDR_TYPE PG_OUT_EM0_ADD_ALT_0 = 0x285034;
        constexpr   XDB::REG_MASK_TYPE PG_OUT_EM0_ADD_ALT_0_PG_OUT_EM0_ADD_ALT = 0xffffffff;
        constexpr   int PG_OUT_EM0_ADD_ALT_0_PG_OUT_EM0_ADD_ALT_OFFSET = 0;
        constexpr   int PG_OUT_EM0_ADD_ALT_0_PG_OUT_EM0_ADD_ALT_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_OUT_EM_MEM_SEL_0
        constexpr  XDB::REG_ADDR_TYPE PG_OUT_EM_MEM_SEL_0 = 0x285038;
        constexpr   XDB::REG_MASK_TYPE PG_OUT_EM_MEM_SEL_0_PG_OUT_EM_MEM_SEL = 0x7;
        constexpr   int PG_OUT_EM_MEM_SEL_0_PG_OUT_EM_MEM_SEL_OFFSET = 0;
        constexpr   int PG_OUT_EM_MEM_SEL_0_PG_OUT_EM_MEM_SEL_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_OUT_EM_XFR_0
        constexpr  XDB::REG_ADDR_TYPE PG_OUT_EM_XFR_0 = 0x28503c;
        constexpr   XDB::REG_MASK_TYPE PG_OUT_EM_XFR_0_PG_OUT_EM_XFR = 0x1;
        constexpr   int PG_OUT_EM_XFR_0_PG_OUT_EM_XFR_OFFSET = 0;
        constexpr   int PG_OUT_EM_XFR_0_PG_OUT_EM_XFR_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_OUT_EM_ALT_XFR_0
        constexpr  XDB::REG_ADDR_TYPE PG_OUT_EM_ALT_XFR_0 = 0x285040;
        constexpr   XDB::REG_MASK_TYPE PG_OUT_EM_ALT_XFR_0_PG_OUT_EM_ALT_XFR = 0x1;
        constexpr   int PG_OUT_EM_ALT_XFR_0_PG_OUT_EM_ALT_XFR_OFFSET = 0;
        constexpr   int PG_OUT_EM_ALT_XFR_0_PG_OUT_EM_ALT_XFR_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_OUT_EM_XFR2_0
        constexpr  XDB::REG_ADDR_TYPE PG_OUT_EM_XFR2_0 = 0x285044;
        constexpr   XDB::REG_MASK_TYPE PG_OUT_EM_XFR2_0_PG_OUT_EM_XFR2 = 0x1;
        constexpr   int PG_OUT_EM_XFR2_0_PG_OUT_EM_XFR2_OFFSET = 0;
        constexpr   int PG_OUT_EM_XFR2_0_PG_OUT_EM_XFR2_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_OUT_EM_ALT_XFR2_0
        constexpr  XDB::REG_ADDR_TYPE PG_OUT_EM_ALT_XFR2_0 = 0x285048;
        constexpr   XDB::REG_MASK_TYPE PG_OUT_EM_ALT_XFR2_0_PG_OUT_EM_ALT_XFR2 = 0x1;
        constexpr   int PG_OUT_EM_ALT_XFR2_0_PG_OUT_EM_ALT_XFR2_OFFSET = 0;
        constexpr   int PG_OUT_EM_ALT_XFR2_0_PG_OUT_EM_ALT_XFR2_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_OUT_EM_DRAM_STRT_0
        constexpr  XDB::REG_ADDR_TYPE PG_OUT_EM_DRAM_STRT_0 = 0x28504c;
        constexpr   XDB::REG_MASK_TYPE PG_OUT_EM_DRAM_STRT_0_PG_OUT_EM_DRAM_STRT = 0x1;
        constexpr   int PG_OUT_EM_DRAM_STRT_0_PG_OUT_EM_DRAM_STRT_OFFSET = 0;
        constexpr   int PG_OUT_EM_DRAM_STRT_0_PG_OUT_EM_DRAM_STRT_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_OUT_EM0_BDIR_A_0
        constexpr  XDB::REG_ADDR_TYPE PG_OUT_EM0_BDIR_A_0 = 0x285050;
        constexpr   XDB::REG_MASK_TYPE PG_OUT_EM0_BDIR_A_0_PG_OUT_EM0_BDIR_A = 0x1;
        constexpr   int PG_OUT_EM0_BDIR_A_0_PG_OUT_EM0_BDIR_A_OFFSET = 0;
        constexpr   int PG_OUT_EM0_BDIR_A_0_PG_OUT_EM0_BDIR_A_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_OUT_EM0_BDIR_B_0
        constexpr  XDB::REG_ADDR_TYPE PG_OUT_EM0_BDIR_B_0 = 0x285054;
        constexpr   XDB::REG_MASK_TYPE PG_OUT_EM0_BDIR_B_0_PG_OUT_EM0_BDIR_B = 0x1;
        constexpr   int PG_OUT_EM0_BDIR_B_0_PG_OUT_EM0_BDIR_B_OFFSET = 0;
        constexpr   int PG_OUT_EM0_BDIR_B_0_PG_OUT_EM0_BDIR_B_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_IN_EM1_ES_EXT_0
        constexpr  XDB::REG_ADDR_TYPE PG_IN_EM1_ES_EXT_0 = 0x285058;
        constexpr   XDB::REG_MASK_TYPE PG_IN_EM1_ES_EXT_0_PG_IN_EM1_ES_EXT = 0x7ffff;
        constexpr   int PG_IN_EM1_ES_EXT_0_PG_IN_EM1_ES_EXT_OFFSET = 0;
        constexpr   int PG_IN_EM1_ES_EXT_0_PG_IN_EM1_ES_EXT_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_IN_EM1_C_DAT_0
        constexpr  XDB::REG_ADDR_TYPE PG_IN_EM1_C_DAT_0 = 0x28505c;
        constexpr   XDB::REG_MASK_TYPE PG_IN_EM1_C_DAT_0_PG_IN_EM1_C_DAT = 0xffffffff;
        constexpr   int PG_IN_EM1_C_DAT_0_PG_IN_EM1_C_DAT_OFFSET = 0;
        constexpr   int PG_IN_EM1_C_DAT_0_PG_IN_EM1_C_DAT_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_IN_EM1_C_DAT_MS_0
        constexpr  XDB::REG_ADDR_TYPE PG_IN_EM1_C_DAT_MS_0 = 0x285060;
        constexpr   XDB::REG_MASK_TYPE PG_IN_EM1_C_DAT_MS_0_PG_IN_EM1_C_DAT_MS = 0xffff;
        constexpr   int PG_IN_EM1_C_DAT_MS_0_PG_IN_EM1_C_DAT_MS_OFFSET = 0;
        constexpr   int PG_IN_EM1_C_DAT_MS_0_PG_IN_EM1_C_DAT_MS_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_IN_EM1_D_DAT_0
        constexpr  XDB::REG_ADDR_TYPE PG_IN_EM1_D_DAT_0 = 0x285064;
        constexpr   XDB::REG_MASK_TYPE PG_IN_EM1_D_DAT_0_PG_IN_EM1_D_DAT = 0xffffffff;
        constexpr   int PG_IN_EM1_D_DAT_0_PG_IN_EM1_D_DAT_OFFSET = 0;
        constexpr   int PG_IN_EM1_D_DAT_0_PG_IN_EM1_D_DAT_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_IN_EM1_D_DAT_MS_0
        constexpr  XDB::REG_ADDR_TYPE PG_IN_EM1_D_DAT_MS_0 = 0x285068;
        constexpr   XDB::REG_MASK_TYPE PG_IN_EM1_D_DAT_MS_0_PG_IN_EM1_D_DAT_MS = 0xffff;
        constexpr   int PG_IN_EM1_D_DAT_MS_0_PG_IN_EM1_D_DAT_MS_OFFSET = 0;
        constexpr   int PG_IN_EM1_D_DAT_MS_0_PG_IN_EM1_D_DAT_MS_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_IN_EM1_C_DAT_EN_0
        constexpr  XDB::REG_ADDR_TYPE PG_IN_EM1_C_DAT_EN_0 = 0x28506c;
        constexpr   XDB::REG_MASK_TYPE PG_IN_EM1_C_DAT_EN_0_PG_IN_EM1_C_DAT_EN = 0x1;
        constexpr   int PG_IN_EM1_C_DAT_EN_0_PG_IN_EM1_C_DAT_EN_OFFSET = 0;
        constexpr   int PG_IN_EM1_C_DAT_EN_0_PG_IN_EM1_C_DAT_EN_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_IN_EM1_D_DAT_EN_0
        constexpr  XDB::REG_ADDR_TYPE PG_IN_EM1_D_DAT_EN_0 = 0x285070;
        constexpr   XDB::REG_MASK_TYPE PG_IN_EM1_D_DAT_EN_0_PG_IN_EM1_D_DAT_EN = 0x1;
        constexpr   int PG_IN_EM1_D_DAT_EN_0_PG_IN_EM1_D_DAT_EN_OFFSET = 0;
        constexpr   int PG_IN_EM1_D_DAT_EN_0_PG_IN_EM1_D_DAT_EN_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_IN_EM1_ECR_FLG_0
        constexpr  XDB::REG_ADDR_TYPE PG_IN_EM1_ECR_FLG_0 = 0x285074;
        constexpr   XDB::REG_MASK_TYPE PG_IN_EM1_ECR_FLG_0_PG_IN_EM1_ECR_FLG = 0x1;
        constexpr   int PG_IN_EM1_ECR_FLG_0_PG_IN_EM1_ECR_FLG_OFFSET = 0;
        constexpr   int PG_IN_EM1_ECR_FLG_0_PG_IN_EM1_ECR_FLG_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_OUT_EM1_CH_1_SF_0
        constexpr  XDB::REG_ADDR_TYPE PG_OUT_EM1_CH_1_SF_0 = 0x285078;
        constexpr   XDB::REG_MASK_TYPE PG_OUT_EM1_CH_1_SF_0_PG_OUT_EM1_CH_1_SF = 0xffffffff;
        constexpr   int PG_OUT_EM1_CH_1_SF_0_PG_OUT_EM1_CH_1_SF_OFFSET = 0;
        constexpr   int PG_OUT_EM1_CH_1_SF_0_PG_OUT_EM1_CH_1_SF_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_OUT_EM1_CH_1_SF_MS_0
        constexpr  XDB::REG_ADDR_TYPE PG_OUT_EM1_CH_1_SF_MS_0 = 0x28507c;
        constexpr   XDB::REG_MASK_TYPE PG_OUT_EM1_CH_1_SF_MS_0_PG_OUT_EM1_CH_1_SF_MS = 0xffff;
        constexpr   int PG_OUT_EM1_CH_1_SF_MS_0_PG_OUT_EM1_CH_1_SF_MS_OFFSET = 0;
        constexpr   int PG_OUT_EM1_CH_1_SF_MS_0_PG_OUT_EM1_CH_1_SF_MS_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_OUT_EM1_CH_2_SF_0
        constexpr  XDB::REG_ADDR_TYPE PG_OUT_EM1_CH_2_SF_0 = 0x285080;
        constexpr   XDB::REG_MASK_TYPE PG_OUT_EM1_CH_2_SF_0_PG_OUT_EM1_CH_2_SF = 0xffffffff;
        constexpr   int PG_OUT_EM1_CH_2_SF_0_PG_OUT_EM1_CH_2_SF_OFFSET = 0;
        constexpr   int PG_OUT_EM1_CH_2_SF_0_PG_OUT_EM1_CH_2_SF_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_OUT_EM1_CH_2_SF_MS_0
        constexpr  XDB::REG_ADDR_TYPE PG_OUT_EM1_CH_2_SF_MS_0 = 0x285084;
        constexpr   XDB::REG_MASK_TYPE PG_OUT_EM1_CH_2_SF_MS_0_PG_OUT_EM1_CH_2_SF_MS = 0xffff;
        constexpr   int PG_OUT_EM1_CH_2_SF_MS_0_PG_OUT_EM1_CH_2_SF_MS_OFFSET = 0;
        constexpr   int PG_OUT_EM1_CH_2_SF_MS_0_PG_OUT_EM1_CH_2_SF_MS_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_OUT_EM1_BDIR_C_0
        constexpr  XDB::REG_ADDR_TYPE PG_OUT_EM1_BDIR_C_0 = 0x285088;
        constexpr   XDB::REG_MASK_TYPE PG_OUT_EM1_BDIR_C_0_PG_OUT_EM1_BDIR_C = 0x1;
        constexpr   int PG_OUT_EM1_BDIR_C_0_PG_OUT_EM1_BDIR_C_OFFSET = 0;
        constexpr   int PG_OUT_EM1_BDIR_C_0_PG_OUT_EM1_BDIR_C_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_OUT_EM1_BDIR_D_0
        constexpr  XDB::REG_ADDR_TYPE PG_OUT_EM1_BDIR_D_0 = 0x28508c;
        constexpr   XDB::REG_MASK_TYPE PG_OUT_EM1_BDIR_D_0_PG_OUT_EM1_BDIR_D = 0x1;
        constexpr   int PG_OUT_EM1_BDIR_D_0_PG_OUT_EM1_BDIR_D_OFFSET = 0;
        constexpr   int PG_OUT_EM1_BDIR_D_0_PG_OUT_EM1_BDIR_D_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_DB_DRV_EM_TOP_OUT_0
        constexpr  XDB::REG_ADDR_TYPE PG_DB_DRV_EM_TOP_OUT_0 = 0x285090;
        constexpr   XDB::REG_MASK_TYPE PG_DB_DRV_EM_TOP_OUT_0_PG_DB_DRV_EM_TOP_OUT = 0x1;
        constexpr   int PG_DB_DRV_EM_TOP_OUT_0_PG_DB_DRV_EM_TOP_OUT_OFFSET = 0;
        constexpr   int PG_DB_DRV_EM_TOP_OUT_0_PG_DB_DRV_EM_TOP_OUT_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_DB_DRV_EM_TOP_IN_0
        constexpr  XDB::REG_ADDR_TYPE PG_DB_DRV_EM_TOP_IN_0 = 0x285094;
        constexpr   XDB::REG_MASK_TYPE PG_DB_DRV_EM_TOP_IN_0_PG_DB_DRV_EM_TOP_IN = 0x1;
        constexpr   int PG_DB_DRV_EM_TOP_IN_0_PG_DB_DRV_EM_TOP_IN_OFFSET = 0;
        constexpr   int PG_DB_DRV_EM_TOP_IN_0_PG_DB_DRV_EM_TOP_IN_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_DB_DRV_EM_BTM_OUT_0
        constexpr  XDB::REG_ADDR_TYPE PG_DB_DRV_EM_BTM_OUT_0 = 0x285098;
        constexpr   XDB::REG_MASK_TYPE PG_DB_DRV_EM_BTM_OUT_0_PG_DB_DRV_EM_BTM_OUT = 0x1;
        constexpr   int PG_DB_DRV_EM_BTM_OUT_0_PG_DB_DRV_EM_BTM_OUT_OFFSET = 0;
        constexpr   int PG_DB_DRV_EM_BTM_OUT_0_PG_DB_DRV_EM_BTM_OUT_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_DB_DRV_EM_BTM_IN_0
        constexpr  XDB::REG_ADDR_TYPE PG_DB_DRV_EM_BTM_IN_0 = 0x28509c;
        constexpr   XDB::REG_MASK_TYPE PG_DB_DRV_EM_BTM_IN_0_PG_DB_DRV_EM_BTM_IN = 0x1;
        constexpr   int PG_DB_DRV_EM_BTM_IN_0_PG_DB_DRV_EM_BTM_IN_OFFSET = 0;
        constexpr   int PG_DB_DRV_EM_BTM_IN_0_PG_DB_DRV_EM_BTM_IN_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_IN_DRAM_BSY_0
        constexpr  XDB::REG_ADDR_TYPE PG_IN_DRAM_BSY_0 = 0x2850a0;
        constexpr   XDB::REG_MASK_TYPE PG_IN_DRAM_BSY_0_PG_IN_DRAM_BSY = 0x1;
        constexpr   int PG_IN_DRAM_BSY_0_PG_IN_DRAM_BSY_OFFSET = 0;
        constexpr   int PG_IN_DRAM_BSY_0_PG_IN_DRAM_BSY_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_IN_ANC_BSY_0
        constexpr  XDB::REG_ADDR_TYPE PG_IN_ANC_BSY_0 = 0x2850a4;
        constexpr   XDB::REG_MASK_TYPE PG_IN_ANC_BSY_0_PG_IN_ANC_BSY = 0x1;
        constexpr   int PG_IN_ANC_BSY_0_PG_IN_ANC_BSY_OFFSET = 0;
        constexpr   int PG_IN_ANC_BSY_0_PG_IN_ANC_BSY_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_IN_ANC_FAIL_0
        constexpr  XDB::REG_ADDR_TYPE PG_IN_ANC_FAIL_0 = 0x2850a8;
        constexpr   XDB::REG_MASK_TYPE PG_IN_ANC_FAIL_0_PG_IN_ANC_FAIL = 0x1;
        constexpr   int PG_IN_ANC_FAIL_0_PG_IN_ANC_FAIL_OFFSET = 0;
        constexpr   int PG_IN_ANC_FAIL_0_PG_IN_ANC_FAIL_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_EM_PRT_PSV0_0
        constexpr  XDB::REG_ADDR_TYPE PG_EM_PRT_PSV0_0 = 0x21cc80;
        constexpr   XDB::REG_MASK_TYPE PG_EM_PRT_PSV0_0_PG_EM_PRT_PSV0 = 0xf;
        constexpr   int PG_EM_PRT_PSV0_0_PG_EM_PRT_PSV0_OFFSET = 0;
        constexpr   int PG_EM_PRT_PSV0_0_PG_EM_PRT_PSV0_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_EM_PRT_PSV1_0
        constexpr  XDB::REG_ADDR_TYPE PG_EM_PRT_PSV1_0 = 0x21cc84;
        constexpr   XDB::REG_MASK_TYPE PG_EM_PRT_PSV1_0_PG_EM_PRT_PSV1 = 0xf;
        constexpr   int PG_EM_PRT_PSV1_0_PG_EM_PRT_PSV1_OFFSET = 0;
        constexpr   int PG_EM_PRT_PSV1_0_PG_EM_PRT_PSV1_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_EM_PRT_PSV2_0
        constexpr  XDB::REG_ADDR_TYPE PG_EM_PRT_PSV2_0 = 0x21cc88;
        constexpr   XDB::REG_MASK_TYPE PG_EM_PRT_PSV2_0_PG_EM_PRT_PSV2 = 0xf;
        constexpr   int PG_EM_PRT_PSV2_0_PG_EM_PRT_PSV2_OFFSET = 0;
        constexpr   int PG_EM_PRT_PSV2_0_PG_EM_PRT_PSV2_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_EM_PRT_PSV3_0
        constexpr  XDB::REG_ADDR_TYPE PG_EM_PRT_PSV3_0 = 0x21cc8c;
        constexpr   XDB::REG_MASK_TYPE PG_EM_PRT_PSV3_0_PG_EM_PRT_PSV3 = 0xf;
        constexpr   int PG_EM_PRT_PSV3_0_PG_EM_PRT_PSV3_OFFSET = 0;
        constexpr   int PG_EM_PRT_PSV3_0_PG_EM_PRT_PSV3_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_OUT_FLG_DEL_0
        constexpr  XDB::REG_ADDR_TYPE PG_OUT_FLG_DEL_0 = 0x21cc90;
        constexpr   XDB::REG_MASK_TYPE PG_OUT_FLG_DEL_0_PG_OUT_FLG_DEL = 0xf;
        constexpr   int PG_OUT_FLG_DEL_0_PG_OUT_FLG_DEL_OFFSET = 0;
        constexpr   int PG_OUT_FLG_DEL_0_PG_OUT_FLG_DEL_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_ANC_ACML_RAM_ADDR_0
        constexpr  XDB::REG_ADDR_TYPE PG_ANC_ACML_RAM_ADDR_0 = 0x21cc94;
        constexpr   XDB::REG_MASK_TYPE PG_ANC_ACML_RAM_ADDR_0_PG_ANC_ACML_RAM_ADDR = 0x3ff;
        constexpr   int PG_ANC_ACML_RAM_ADDR_0_PG_ANC_ACML_RAM_ADDR_OFFSET = 0;
        constexpr   int PG_ANC_ACML_RAM_ADDR_0_PG_ANC_ACML_RAM_ADDR_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_ANC_ACML_OVFL_0
        constexpr  XDB::REG_ADDR_TYPE PG_ANC_ACML_OVFL_0 = 0x21cc98;
        constexpr   XDB::REG_MASK_TYPE PG_ANC_ACML_OVFL_0_PG_ANC_ACML_OVFL = 0x1;
        constexpr   int PG_ANC_ACML_OVFL_0_PG_ANC_ACML_OVFL_OFFSET = 0;
        constexpr   int PG_ANC_ACML_OVFL_0_PG_ANC_ACML_OVFL_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_SF_DEL_2_0
        constexpr  XDB::REG_ADDR_TYPE PG_SF_DEL_2_0 = 0x21cc9c;
        constexpr   XDB::REG_MASK_TYPE PG_SF_DEL_2_0_PG_SF_DEL_2 = 0x1;
        constexpr   int PG_SF_DEL_2_0_PG_SF_DEL_2_OFFSET = 0;
        constexpr   int PG_SF_DEL_2_0_PG_SF_DEL_2_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_SF_BACK_DEL_2_0
        constexpr  XDB::REG_ADDR_TYPE PG_SF_BACK_DEL_2_0 = 0x21cca0;
        constexpr   XDB::REG_MASK_TYPE PG_SF_BACK_DEL_2_0_PG_SF_BACK_DEL_2 = 0x1;
        constexpr   int PG_SF_BACK_DEL_2_0_PG_SF_BACK_DEL_2_OFFSET = 0;
        constexpr   int PG_SF_BACK_DEL_2_0_PG_SF_BACK_DEL_2_RESET = 0x0;
      // End Module OMNIL
      // Begin Module OMNIL
        // Definitions for OMNIL_OMNIL::OM_CH_REG_1
        constexpr  XDB::REG_ADDR_TYPE OM_CH_REG_1 = 0x600004;
        constexpr   XDB::REG_MASK_TYPE OM_CH_REG_1_OM_CH_REG = 0x1fff;
        constexpr   int OM_CH_REG_1_OM_CH_REG_OFFSET = 0;
        constexpr   int OM_CH_REG_1_OM_CH_REG_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::OM_PG_STRT_1
        constexpr  XDB::REG_ADDR_TYPE OM_PG_STRT_1 = 0x600008;
        constexpr   XDB::REG_MASK_TYPE OM_PG_STRT_1_OM_PG_STRT = 0x1;
        constexpr   int OM_PG_STRT_1_OM_PG_STRT_OFFSET = 0;
        constexpr   int OM_PG_STRT_1_OM_PG_STRT_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::OM_PG_STOP_1
        constexpr  XDB::REG_ADDR_TYPE OM_PG_STOP_1 = 0x60000c;
        constexpr   XDB::REG_MASK_TYPE OM_PG_STOP_1_OM_PG_STOP = 0x1;
        constexpr   int OM_PG_STOP_1_OM_PG_STOP_OFFSET = 0;
        constexpr   int OM_PG_STOP_1_OM_PG_STOP_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::OM_DUM_1
        constexpr  XDB::REG_ADDR_TYPE OM_DUM_1 = 0x600010;
        constexpr   XDB::REG_MASK_TYPE OM_DUM_1_OM_DUM = 0xffffffff;
        constexpr   int OM_DUM_1_OM_DUM_OFFSET = 0;
        constexpr   int OM_DUM_1_OM_DUM_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::OM_INV_RD_1
        constexpr  XDB::REG_ADDR_TYPE OM_INV_RD_1 = 0x600014;
        constexpr   XDB::REG_MASK_TYPE OM_INV_RD_1_OM_INV_RD = 0x1;
        constexpr   int OM_INV_RD_1_OM_INV_RD_OFFSET = 0;
        constexpr   int OM_INV_RD_1_OM_INV_RD_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CYC_CMP_1
        constexpr  XDB::REG_ADDR_TYPE PG_CYC_CMP_1 = 0x600040;
        constexpr   XDB::REG_MASK_TYPE PG_CYC_CMP_1_PG_CYC_CMP = 0xffffffff;
        constexpr   int PG_CYC_CMP_1_PG_CYC_CMP_OFFSET = 0;
        constexpr   int PG_CYC_CMP_1_PG_CYC_CMP_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CYC_CNTR_1
        constexpr  XDB::REG_ADDR_TYPE PG_CYC_CNTR_1 = 0x600044;
        constexpr   XDB::REG_MASK_TYPE PG_CYC_CNTR_1_PG_CYC_CNTR = 0xffffffff;
        constexpr   int PG_CYC_CNTR_1_PG_CYC_CNTR_OFFSET = 0;
        constexpr   int PG_CYC_CNTR_1_PG_CYC_CNTR_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_FLG_EN0_1
        constexpr  XDB::REG_ADDR_TYPE PG_FLG_EN0_1 = 0x600048;
        constexpr   XDB::REG_MASK_TYPE PG_FLG_EN0_1_PG_FLG_EN0 = 0xffffffff;
        constexpr   int PG_FLG_EN0_1_PG_FLG_EN0_OFFSET = 0;
        constexpr   int PG_FLG_EN0_1_PG_FLG_EN0_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_FLG_EN1_1
        constexpr  XDB::REG_ADDR_TYPE PG_FLG_EN1_1 = 0x60004c;
        constexpr   XDB::REG_MASK_TYPE PG_FLG_EN1_1_PG_FLG_EN1 = 0xff;
        constexpr   int PG_FLG_EN1_1_PG_FLG_EN1_OFFSET = 0;
        constexpr   int PG_FLG_EN1_1_PG_FLG_EN1_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_FLG0_1
        constexpr  XDB::REG_ADDR_TYPE PG_FLG0_1 = 0x600050;
        constexpr   XDB::REG_MASK_TYPE PG_FLG0_1_PG_FLG0 = 0xffffffff;
        constexpr   int PG_FLG0_1_PG_FLG0_OFFSET = 0;
        constexpr   int PG_FLG0_1_PG_FLG0_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_FLG1_1
        constexpr  XDB::REG_ADDR_TYPE PG_FLG1_1 = 0x600054;
        constexpr   XDB::REG_MASK_TYPE PG_FLG1_1_PG_FLG1 = 0xff;
        constexpr   int PG_FLG1_1_PG_FLG1_OFFSET = 0;
        constexpr   int PG_FLG1_1_PG_FLG1_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_LC0_1
        constexpr  XDB::REG_ADDR_TYPE PG_LC0_1 = 0x600060;
        constexpr   XDB::REG_MASK_TYPE PG_LC0_1_PG_LC0 = 0xffffffff;
        constexpr   int PG_LC0_1_PG_LC0_OFFSET = 0;
        constexpr   int PG_LC0_1_PG_LC0_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_LC1_1
        constexpr  XDB::REG_ADDR_TYPE PG_LC1_1 = 0x600064;
        constexpr   XDB::REG_MASK_TYPE PG_LC1_1_PG_LC1 = 0xffffffff;
        constexpr   int PG_LC1_1_PG_LC1_OFFSET = 0;
        constexpr   int PG_LC1_1_PG_LC1_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_LC2_1
        constexpr  XDB::REG_ADDR_TYPE PG_LC2_1 = 0x600068;
        constexpr   XDB::REG_MASK_TYPE PG_LC2_1_PG_LC2 = 0xffffffff;
        constexpr   int PG_LC2_1_PG_LC2_OFFSET = 0;
        constexpr   int PG_LC2_1_PG_LC2_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_LC3_1
        constexpr  XDB::REG_ADDR_TYPE PG_LC3_1 = 0x60006c;
        constexpr   XDB::REG_MASK_TYPE PG_LC3_1_PG_LC3 = 0xffffffff;
        constexpr   int PG_LC3_1_PG_LC3_OFFSET = 0;
        constexpr   int PG_LC3_1_PG_LC3_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_REF_ADD_1
        constexpr  XDB::REG_ADDR_TYPE PG_REF_ADD_1 = 0x600070;
        constexpr   XDB::REG_MASK_TYPE PG_REF_ADD_1_PG_REF_ADD = 0x7ff;
        constexpr   int PG_REF_ADD_1_PG_REF_ADD_OFFSET = 0;
        constexpr   int PG_REF_ADD_1_PG_REF_ADD_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_REF_PRE_1
        constexpr  XDB::REG_ADDR_TYPE PG_REF_PRE_1 = 0x600074;
        constexpr   XDB::REG_MASK_TYPE PG_REF_PRE_1_PG_REF_PRE = 0xffffffff;
        constexpr   int PG_REF_PRE_1_PG_REF_PRE_OFFSET = 0;
        constexpr   int PG_REF_PRE_1_PG_REF_PRE_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_RPT_1
        constexpr  XDB::REG_ADDR_TYPE PG_RPT_1 = 0x600078;
        constexpr   XDB::REG_MASK_TYPE PG_RPT_1_PG_RPT = 0xffffffff;
        constexpr   int PG_RPT_1_PG_RPT_OFFSET = 0;
        constexpr   int PG_RPT_1_PG_RPT_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_URAM_ADD_1
        constexpr  XDB::REG_ADDR_TYPE PG_URAM_ADD_1 = 0x60007c;
        constexpr   XDB::REG_MASK_TYPE PG_URAM_ADD_1_PG_URAM_ADD = 0x7ff;
        constexpr   int PG_URAM_ADD_1_PG_URAM_ADD_OFFSET = 0;
        constexpr   int PG_URAM_ADD_1_PG_URAM_ADD_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CYC_MOD_1
        constexpr  XDB::REG_ADDR_TYPE PG_CYC_MOD_1 = 0x600080;
        constexpr   XDB::REG_MASK_TYPE PG_CYC_MOD_1_PG_CYC_MOD = 0x1;
        constexpr   int PG_CYC_MOD_1_PG_CYC_MOD_OFFSET = 0;
        constexpr   int PG_CYC_MOD_1_PG_CYC_MOD_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_REF_MOD_1
        constexpr  XDB::REG_ADDR_TYPE PG_REF_MOD_1 = 0x600084;
        constexpr   XDB::REG_MASK_TYPE PG_REF_MOD_1_PG_REF_MOD = 0x1;
        constexpr   int PG_REF_MOD_1_PG_REF_MOD_OFFSET = 0;
        constexpr   int PG_REF_MOD_1_PG_REF_MOD_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CYC_CMP_STOP_EN_1
        constexpr  XDB::REG_ADDR_TYPE PG_CYC_CMP_STOP_EN_1 = 0x600088;
        constexpr   XDB::REG_MASK_TYPE PG_CYC_CMP_STOP_EN_1_PG_CYC_CMP_STOP_EN = 0x1;
        constexpr   int PG_CYC_CMP_STOP_EN_1_PG_CYC_CMP_STOP_EN_OFFSET = 0;
        constexpr   int PG_CYC_CMP_STOP_EN_1_PG_CYC_CMP_STOP_EN_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::TG_STRT_PER_1
        constexpr  XDB::REG_ADDR_TYPE TG_STRT_PER_1 = 0x60008c;
        constexpr   XDB::REG_MASK_TYPE TG_STRT_PER_1_TG_STRT_PER = 0x1;
        constexpr   int TG_STRT_PER_1_TG_STRT_PER_OFFSET = 0;
        constexpr   int TG_STRT_PER_1_TG_STRT_PER_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::TG_FRC_DFLT_PER_1
        constexpr  XDB::REG_ADDR_TYPE TG_FRC_DFLT_PER_1 = 0x600090;
        constexpr   XDB::REG_MASK_TYPE TG_FRC_DFLT_PER_1_TG_FRC_DFLT_PER = 0x1;
        constexpr   int TG_FRC_DFLT_PER_1_TG_FRC_DFLT_PER_OFFSET = 0;
        constexpr   int TG_FRC_DFLT_PER_1_TG_FRC_DFLT_PER_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::TG_DFLT_PER_VAL_1
        constexpr  XDB::REG_ADDR_TYPE TG_DFLT_PER_VAL_1 = 0x600094;
        constexpr   XDB::REG_MASK_TYPE TG_DFLT_PER_VAL_1_TG_DFLT_PER_VAL = 0xffffff;
        constexpr   int TG_DFLT_PER_VAL_1_TG_DFLT_PER_VAL_OFFSET = 0;
        constexpr   int TG_DFLT_PER_VAL_1_TG_DFLT_PER_VAL_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::TG_SCF_CMP_1
        constexpr  XDB::REG_ADDR_TYPE TG_SCF_CMP_1 = 0x600098;
        constexpr   XDB::REG_MASK_TYPE TG_SCF_CMP_1_TG_SCF_CMP = 0x7fff;
        constexpr   int TG_SCF_CMP_1_TG_SCF_CMP_OFFSET = 0;
        constexpr   int TG_SCF_CMP_1_TG_SCF_CMP_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_CMP_AX_1
        constexpr  XDB::REG_ADDR_TYPE PG_CG_CMP_AX_1 = 0x600100;
        constexpr   XDB::REG_MASK_TYPE PG_CG_CMP_AX_1_PG_CG_CMP_AX = 0xffff;
        constexpr   int PG_CG_CMP_AX_1_PG_CG_CMP_AX_OFFSET = 0;
        constexpr   int PG_CG_CMP_AX_1_PG_CG_CMP_AX_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_CMP_AY_1
        constexpr  XDB::REG_ADDR_TYPE PG_CG_CMP_AY_1 = 0x600104;
        constexpr   XDB::REG_MASK_TYPE PG_CG_CMP_AY_1_PG_CG_CMP_AY = 0xffff;
        constexpr   int PG_CG_CMP_AY_1_PG_CG_CMP_AY_OFFSET = 0;
        constexpr   int PG_CG_CMP_AY_1_PG_CG_CMP_AY_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_CMP_AZ_1
        constexpr  XDB::REG_ADDR_TYPE PG_CG_CMP_AZ_1 = 0x600108;
        constexpr   XDB::REG_MASK_TYPE PG_CG_CMP_AZ_1_PG_CG_CMP_AZ = 0xff;
        constexpr   int PG_CG_CMP_AZ_1_PG_CG_CMP_AZ_OFFSET = 0;
        constexpr   int PG_CG_CMP_AZ_1_PG_CG_CMP_AZ_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_CMP_BX_1
        constexpr  XDB::REG_ADDR_TYPE PG_CG_CMP_BX_1 = 0x60010c;
        constexpr   XDB::REG_MASK_TYPE PG_CG_CMP_BX_1_PG_CG_CMP_BX = 0xffff;
        constexpr   int PG_CG_CMP_BX_1_PG_CG_CMP_BX_OFFSET = 0;
        constexpr   int PG_CG_CMP_BX_1_PG_CG_CMP_BX_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_CMP_BY_1
        constexpr  XDB::REG_ADDR_TYPE PG_CG_CMP_BY_1 = 0x600110;
        constexpr   XDB::REG_MASK_TYPE PG_CG_CMP_BY_1_PG_CG_CMP_BY = 0xffff;
        constexpr   int PG_CG_CMP_BY_1_PG_CG_CMP_BY_OFFSET = 0;
        constexpr   int PG_CG_CMP_BY_1_PG_CG_CMP_BY_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_CMP_BZ_1
        constexpr  XDB::REG_ADDR_TYPE PG_CG_CMP_BZ_1 = 0x600114;
        constexpr   XDB::REG_MASK_TYPE PG_CG_CMP_BZ_1_PG_CG_CMP_BZ = 0xff;
        constexpr   int PG_CG_CMP_BZ_1_PG_CG_CMP_BZ_OFFSET = 0;
        constexpr   int PG_CG_CMP_BZ_1_PG_CG_CMP_BZ_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_CMP_CX_1
        constexpr  XDB::REG_ADDR_TYPE PG_CG_CMP_CX_1 = 0x600118;
        constexpr   XDB::REG_MASK_TYPE PG_CG_CMP_CX_1_PG_CG_CMP_CX = 0xffff;
        constexpr   int PG_CG_CMP_CX_1_PG_CG_CMP_CX_OFFSET = 0;
        constexpr   int PG_CG_CMP_CX_1_PG_CG_CMP_CX_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_CMP_CY_1
        constexpr  XDB::REG_ADDR_TYPE PG_CG_CMP_CY_1 = 0x60011c;
        constexpr   XDB::REG_MASK_TYPE PG_CG_CMP_CY_1_PG_CG_CMP_CY = 0xffff;
        constexpr   int PG_CG_CMP_CY_1_PG_CG_CMP_CY_OFFSET = 0;
        constexpr   int PG_CG_CMP_CY_1_PG_CG_CMP_CY_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_CMP_CZ_1
        constexpr  XDB::REG_ADDR_TYPE PG_CG_CMP_CZ_1 = 0x600120;
        constexpr   XDB::REG_MASK_TYPE PG_CG_CMP_CZ_1_PG_CG_CMP_CZ = 0xff;
        constexpr   int PG_CG_CMP_CZ_1_PG_CG_CMP_CZ_OFFSET = 0;
        constexpr   int PG_CG_CMP_CZ_1_PG_CG_CMP_CZ_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_CMP_DX_1
        constexpr  XDB::REG_ADDR_TYPE PG_CG_CMP_DX_1 = 0x600124;
        constexpr   XDB::REG_MASK_TYPE PG_CG_CMP_DX_1_PG_CG_CMP_DX = 0xffff;
        constexpr   int PG_CG_CMP_DX_1_PG_CG_CMP_DX_OFFSET = 0;
        constexpr   int PG_CG_CMP_DX_1_PG_CG_CMP_DX_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_CMP_DY_1
        constexpr  XDB::REG_ADDR_TYPE PG_CG_CMP_DY_1 = 0x600128;
        constexpr   XDB::REG_MASK_TYPE PG_CG_CMP_DY_1_PG_CG_CMP_DY = 0xffff;
        constexpr   int PG_CG_CMP_DY_1_PG_CG_CMP_DY_OFFSET = 0;
        constexpr   int PG_CG_CMP_DY_1_PG_CG_CMP_DY_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_CMP_DZ_1
        constexpr  XDB::REG_ADDR_TYPE PG_CG_CMP_DZ_1 = 0x60012c;
        constexpr   XDB::REG_MASK_TYPE PG_CG_CMP_DZ_1_PG_CG_CMP_DZ = 0xff;
        constexpr   int PG_CG_CMP_DZ_1_PG_CG_CMP_DZ_OFFSET = 0;
        constexpr   int PG_CG_CMP_DZ_1_PG_CG_CMP_DZ_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_CMP_EX_1
        constexpr  XDB::REG_ADDR_TYPE PG_CG_CMP_EX_1 = 0x600130;
        constexpr   XDB::REG_MASK_TYPE PG_CG_CMP_EX_1_PG_CG_CMP_EX = 0xffff;
        constexpr   int PG_CG_CMP_EX_1_PG_CG_CMP_EX_OFFSET = 0;
        constexpr   int PG_CG_CMP_EX_1_PG_CG_CMP_EX_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_CMP_EY_1
        constexpr  XDB::REG_ADDR_TYPE PG_CG_CMP_EY_1 = 0x600134;
        constexpr   XDB::REG_MASK_TYPE PG_CG_CMP_EY_1_PG_CG_CMP_EY = 0xffff;
        constexpr   int PG_CG_CMP_EY_1_PG_CG_CMP_EY_OFFSET = 0;
        constexpr   int PG_CG_CMP_EY_1_PG_CG_CMP_EY_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_CMP_EZ_1
        constexpr  XDB::REG_ADDR_TYPE PG_CG_CMP_EZ_1 = 0x600138;
        constexpr   XDB::REG_MASK_TYPE PG_CG_CMP_EZ_1_PG_CG_CMP_EZ = 0xff;
        constexpr   int PG_CG_CMP_EZ_1_PG_CG_CMP_EZ_OFFSET = 0;
        constexpr   int PG_CG_CMP_EZ_1_PG_CG_CMP_EZ_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_CMP_FX_1
        constexpr  XDB::REG_ADDR_TYPE PG_CG_CMP_FX_1 = 0x60013c;
        constexpr   XDB::REG_MASK_TYPE PG_CG_CMP_FX_1_PG_CG_CMP_FX = 0xffff;
        constexpr   int PG_CG_CMP_FX_1_PG_CG_CMP_FX_OFFSET = 0;
        constexpr   int PG_CG_CMP_FX_1_PG_CG_CMP_FX_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_CMP_FY_1
        constexpr  XDB::REG_ADDR_TYPE PG_CG_CMP_FY_1 = 0x600140;
        constexpr   XDB::REG_MASK_TYPE PG_CG_CMP_FY_1_PG_CG_CMP_FY = 0xffff;
        constexpr   int PG_CG_CMP_FY_1_PG_CG_CMP_FY_OFFSET = 0;
        constexpr   int PG_CG_CMP_FY_1_PG_CG_CMP_FY_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_CMP_FZ_1
        constexpr  XDB::REG_ADDR_TYPE PG_CG_CMP_FZ_1 = 0x600144;
        constexpr   XDB::REG_MASK_TYPE PG_CG_CMP_FZ_1_PG_CG_CMP_FZ = 0xff;
        constexpr   int PG_CG_CMP_FZ_1_PG_CG_CMP_FZ_OFFSET = 0;
        constexpr   int PG_CG_CMP_FZ_1_PG_CG_CMP_FZ_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_EN_AX_1
        constexpr  XDB::REG_ADDR_TYPE PG_CG_EN_AX_1 = 0x600180;
        constexpr   XDB::REG_MASK_TYPE PG_CG_EN_AX_1_PG_CG_EN_AX = 0xffff;
        constexpr   int PG_CG_EN_AX_1_PG_CG_EN_AX_OFFSET = 0;
        constexpr   int PG_CG_EN_AX_1_PG_CG_EN_AX_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_EN_AY_1
        constexpr  XDB::REG_ADDR_TYPE PG_CG_EN_AY_1 = 0x600184;
        constexpr   XDB::REG_MASK_TYPE PG_CG_EN_AY_1_PG_CG_EN_AY = 0xffff;
        constexpr   int PG_CG_EN_AY_1_PG_CG_EN_AY_OFFSET = 0;
        constexpr   int PG_CG_EN_AY_1_PG_CG_EN_AY_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_EN_AZ_1
        constexpr  XDB::REG_ADDR_TYPE PG_CG_EN_AZ_1 = 0x600188;
        constexpr   XDB::REG_MASK_TYPE PG_CG_EN_AZ_1_PG_CG_EN_AZ = 0xff;
        constexpr   int PG_CG_EN_AZ_1_PG_CG_EN_AZ_OFFSET = 0;
        constexpr   int PG_CG_EN_AZ_1_PG_CG_EN_AZ_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_EN_BX_1
        constexpr  XDB::REG_ADDR_TYPE PG_CG_EN_BX_1 = 0x60018c;
        constexpr   XDB::REG_MASK_TYPE PG_CG_EN_BX_1_PG_CG_EN_BX = 0xffff;
        constexpr   int PG_CG_EN_BX_1_PG_CG_EN_BX_OFFSET = 0;
        constexpr   int PG_CG_EN_BX_1_PG_CG_EN_BX_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_EN_BY_1
        constexpr  XDB::REG_ADDR_TYPE PG_CG_EN_BY_1 = 0x600190;
        constexpr   XDB::REG_MASK_TYPE PG_CG_EN_BY_1_PG_CG_EN_BY = 0xffff;
        constexpr   int PG_CG_EN_BY_1_PG_CG_EN_BY_OFFSET = 0;
        constexpr   int PG_CG_EN_BY_1_PG_CG_EN_BY_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_EN_BZ_1
        constexpr  XDB::REG_ADDR_TYPE PG_CG_EN_BZ_1 = 0x600194;
        constexpr   XDB::REG_MASK_TYPE PG_CG_EN_BZ_1_PG_CG_EN_BZ = 0xff;
        constexpr   int PG_CG_EN_BZ_1_PG_CG_EN_BZ_OFFSET = 0;
        constexpr   int PG_CG_EN_BZ_1_PG_CG_EN_BZ_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_EN_CX_1
        constexpr  XDB::REG_ADDR_TYPE PG_CG_EN_CX_1 = 0x600198;
        constexpr   XDB::REG_MASK_TYPE PG_CG_EN_CX_1_PG_CG_EN_CX = 0xffff;
        constexpr   int PG_CG_EN_CX_1_PG_CG_EN_CX_OFFSET = 0;
        constexpr   int PG_CG_EN_CX_1_PG_CG_EN_CX_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_EN_CY_1
        constexpr  XDB::REG_ADDR_TYPE PG_CG_EN_CY_1 = 0x60019c;
        constexpr   XDB::REG_MASK_TYPE PG_CG_EN_CY_1_PG_CG_EN_CY = 0xffff;
        constexpr   int PG_CG_EN_CY_1_PG_CG_EN_CY_OFFSET = 0;
        constexpr   int PG_CG_EN_CY_1_PG_CG_EN_CY_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_EN_CZ_1
        constexpr  XDB::REG_ADDR_TYPE PG_CG_EN_CZ_1 = 0x6001a0;
        constexpr   XDB::REG_MASK_TYPE PG_CG_EN_CZ_1_PG_CG_EN_CZ = 0xff;
        constexpr   int PG_CG_EN_CZ_1_PG_CG_EN_CZ_OFFSET = 0;
        constexpr   int PG_CG_EN_CZ_1_PG_CG_EN_CZ_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_EN_DX_1
        constexpr  XDB::REG_ADDR_TYPE PG_CG_EN_DX_1 = 0x6001a4;
        constexpr   XDB::REG_MASK_TYPE PG_CG_EN_DX_1_PG_CG_EN_DX = 0xffff;
        constexpr   int PG_CG_EN_DX_1_PG_CG_EN_DX_OFFSET = 0;
        constexpr   int PG_CG_EN_DX_1_PG_CG_EN_DX_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_EN_DY_1
        constexpr  XDB::REG_ADDR_TYPE PG_CG_EN_DY_1 = 0x6001a8;
        constexpr   XDB::REG_MASK_TYPE PG_CG_EN_DY_1_PG_CG_EN_DY = 0xffff;
        constexpr   int PG_CG_EN_DY_1_PG_CG_EN_DY_OFFSET = 0;
        constexpr   int PG_CG_EN_DY_1_PG_CG_EN_DY_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_EN_DZ_1
        constexpr  XDB::REG_ADDR_TYPE PG_CG_EN_DZ_1 = 0x6001ac;
        constexpr   XDB::REG_MASK_TYPE PG_CG_EN_DZ_1_PG_CG_EN_DZ = 0xff;
        constexpr   int PG_CG_EN_DZ_1_PG_CG_EN_DZ_OFFSET = 0;
        constexpr   int PG_CG_EN_DZ_1_PG_CG_EN_DZ_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_EN_EX_1
        constexpr  XDB::REG_ADDR_TYPE PG_CG_EN_EX_1 = 0x6001b0;
        constexpr   XDB::REG_MASK_TYPE PG_CG_EN_EX_1_PG_CG_EN_EX = 0xffff;
        constexpr   int PG_CG_EN_EX_1_PG_CG_EN_EX_OFFSET = 0;
        constexpr   int PG_CG_EN_EX_1_PG_CG_EN_EX_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_EN_EY_1
        constexpr  XDB::REG_ADDR_TYPE PG_CG_EN_EY_1 = 0x6001b4;
        constexpr   XDB::REG_MASK_TYPE PG_CG_EN_EY_1_PG_CG_EN_EY = 0xffff;
        constexpr   int PG_CG_EN_EY_1_PG_CG_EN_EY_OFFSET = 0;
        constexpr   int PG_CG_EN_EY_1_PG_CG_EN_EY_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_EN_EZ_1
        constexpr  XDB::REG_ADDR_TYPE PG_CG_EN_EZ_1 = 0x6001b8;
        constexpr   XDB::REG_MASK_TYPE PG_CG_EN_EZ_1_PG_CG_EN_EZ = 0xff;
        constexpr   int PG_CG_EN_EZ_1_PG_CG_EN_EZ_OFFSET = 0;
        constexpr   int PG_CG_EN_EZ_1_PG_CG_EN_EZ_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_EN_FX_1
        constexpr  XDB::REG_ADDR_TYPE PG_CG_EN_FX_1 = 0x6001bc;
        constexpr   XDB::REG_MASK_TYPE PG_CG_EN_FX_1_PG_CG_EN_FX = 0xffff;
        constexpr   int PG_CG_EN_FX_1_PG_CG_EN_FX_OFFSET = 0;
        constexpr   int PG_CG_EN_FX_1_PG_CG_EN_FX_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_EN_FY_1
        constexpr  XDB::REG_ADDR_TYPE PG_CG_EN_FY_1 = 0x6001c0;
        constexpr   XDB::REG_MASK_TYPE PG_CG_EN_FY_1_PG_CG_EN_FY = 0xffff;
        constexpr   int PG_CG_EN_FY_1_PG_CG_EN_FY_OFFSET = 0;
        constexpr   int PG_CG_EN_FY_1_PG_CG_EN_FY_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_EN_FZ_1
        constexpr  XDB::REG_ADDR_TYPE PG_CG_EN_FZ_1 = 0x6001c4;
        constexpr   XDB::REG_MASK_TYPE PG_CG_EN_FZ_1_PG_CG_EN_FZ = 0xff;
        constexpr   int PG_CG_EN_FZ_1_PG_CG_EN_FZ_OFFSET = 0;
        constexpr   int PG_CG_EN_FZ_1_PG_CG_EN_FZ_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_IDX_AX_1
        constexpr  XDB::REG_ADDR_TYPE PG_CG_IDX_AX_1 = 0x600200;
        constexpr   XDB::REG_MASK_TYPE PG_CG_IDX_AX_1_PG_CG_IDX_AX = 0xf;
        constexpr   int PG_CG_IDX_AX_1_PG_CG_IDX_AX_OFFSET = 0;
        constexpr   int PG_CG_IDX_AX_1_PG_CG_IDX_AX_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_IDX_AY_1
        constexpr  XDB::REG_ADDR_TYPE PG_CG_IDX_AY_1 = 0x600204;
        constexpr   XDB::REG_MASK_TYPE PG_CG_IDX_AY_1_PG_CG_IDX_AY = 0xf;
        constexpr   int PG_CG_IDX_AY_1_PG_CG_IDX_AY_OFFSET = 0;
        constexpr   int PG_CG_IDX_AY_1_PG_CG_IDX_AY_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_IDX_AZ_1
        constexpr  XDB::REG_ADDR_TYPE PG_CG_IDX_AZ_1 = 0x600208;
        constexpr   XDB::REG_MASK_TYPE PG_CG_IDX_AZ_1_PG_CG_IDX_AZ = 0xf;
        constexpr   int PG_CG_IDX_AZ_1_PG_CG_IDX_AZ_OFFSET = 0;
        constexpr   int PG_CG_IDX_AZ_1_PG_CG_IDX_AZ_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_IDX_BX_1
        constexpr  XDB::REG_ADDR_TYPE PG_CG_IDX_BX_1 = 0x60020c;
        constexpr   XDB::REG_MASK_TYPE PG_CG_IDX_BX_1_PG_CG_IDX_BX = 0xf;
        constexpr   int PG_CG_IDX_BX_1_PG_CG_IDX_BX_OFFSET = 0;
        constexpr   int PG_CG_IDX_BX_1_PG_CG_IDX_BX_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_IDX_BY_1
        constexpr  XDB::REG_ADDR_TYPE PG_CG_IDX_BY_1 = 0x600210;
        constexpr   XDB::REG_MASK_TYPE PG_CG_IDX_BY_1_PG_CG_IDX_BY = 0xf;
        constexpr   int PG_CG_IDX_BY_1_PG_CG_IDX_BY_OFFSET = 0;
        constexpr   int PG_CG_IDX_BY_1_PG_CG_IDX_BY_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_IDX_BZ_1
        constexpr  XDB::REG_ADDR_TYPE PG_CG_IDX_BZ_1 = 0x600214;
        constexpr   XDB::REG_MASK_TYPE PG_CG_IDX_BZ_1_PG_CG_IDX_BZ = 0xf;
        constexpr   int PG_CG_IDX_BZ_1_PG_CG_IDX_BZ_OFFSET = 0;
        constexpr   int PG_CG_IDX_BZ_1_PG_CG_IDX_BZ_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_IDX_CX_1
        constexpr  XDB::REG_ADDR_TYPE PG_CG_IDX_CX_1 = 0x600218;
        constexpr   XDB::REG_MASK_TYPE PG_CG_IDX_CX_1_PG_CG_IDX_CX = 0xf;
        constexpr   int PG_CG_IDX_CX_1_PG_CG_IDX_CX_OFFSET = 0;
        constexpr   int PG_CG_IDX_CX_1_PG_CG_IDX_CX_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_IDX_CY_1
        constexpr  XDB::REG_ADDR_TYPE PG_CG_IDX_CY_1 = 0x60021c;
        constexpr   XDB::REG_MASK_TYPE PG_CG_IDX_CY_1_PG_CG_IDX_CY = 0xf;
        constexpr   int PG_CG_IDX_CY_1_PG_CG_IDX_CY_OFFSET = 0;
        constexpr   int PG_CG_IDX_CY_1_PG_CG_IDX_CY_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_IDX_CZ_1
        constexpr  XDB::REG_ADDR_TYPE PG_CG_IDX_CZ_1 = 0x600220;
        constexpr   XDB::REG_MASK_TYPE PG_CG_IDX_CZ_1_PG_CG_IDX_CZ = 0xf;
        constexpr   int PG_CG_IDX_CZ_1_PG_CG_IDX_CZ_OFFSET = 0;
        constexpr   int PG_CG_IDX_CZ_1_PG_CG_IDX_CZ_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_IDX_DX_1
        constexpr  XDB::REG_ADDR_TYPE PG_CG_IDX_DX_1 = 0x600224;
        constexpr   XDB::REG_MASK_TYPE PG_CG_IDX_DX_1_PG_CG_IDX_DX = 0xf;
        constexpr   int PG_CG_IDX_DX_1_PG_CG_IDX_DX_OFFSET = 0;
        constexpr   int PG_CG_IDX_DX_1_PG_CG_IDX_DX_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_IDX_DY_1
        constexpr  XDB::REG_ADDR_TYPE PG_CG_IDX_DY_1 = 0x600228;
        constexpr   XDB::REG_MASK_TYPE PG_CG_IDX_DY_1_PG_CG_IDX_DY = 0xf;
        constexpr   int PG_CG_IDX_DY_1_PG_CG_IDX_DY_OFFSET = 0;
        constexpr   int PG_CG_IDX_DY_1_PG_CG_IDX_DY_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_IDX_DZ_1
        constexpr  XDB::REG_ADDR_TYPE PG_CG_IDX_DZ_1 = 0x60022c;
        constexpr   XDB::REG_MASK_TYPE PG_CG_IDX_DZ_1_PG_CG_IDX_DZ = 0xf;
        constexpr   int PG_CG_IDX_DZ_1_PG_CG_IDX_DZ_OFFSET = 0;
        constexpr   int PG_CG_IDX_DZ_1_PG_CG_IDX_DZ_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_IDX_EX_1
        constexpr  XDB::REG_ADDR_TYPE PG_CG_IDX_EX_1 = 0x600230;
        constexpr   XDB::REG_MASK_TYPE PG_CG_IDX_EX_1_PG_CG_IDX_EX = 0xf;
        constexpr   int PG_CG_IDX_EX_1_PG_CG_IDX_EX_OFFSET = 0;
        constexpr   int PG_CG_IDX_EX_1_PG_CG_IDX_EX_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_IDX_EY_1
        constexpr  XDB::REG_ADDR_TYPE PG_CG_IDX_EY_1 = 0x600234;
        constexpr   XDB::REG_MASK_TYPE PG_CG_IDX_EY_1_PG_CG_IDX_EY = 0xf;
        constexpr   int PG_CG_IDX_EY_1_PG_CG_IDX_EY_OFFSET = 0;
        constexpr   int PG_CG_IDX_EY_1_PG_CG_IDX_EY_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_IDX_EZ_1
        constexpr  XDB::REG_ADDR_TYPE PG_CG_IDX_EZ_1 = 0x600238;
        constexpr   XDB::REG_MASK_TYPE PG_CG_IDX_EZ_1_PG_CG_IDX_EZ = 0xf;
        constexpr   int PG_CG_IDX_EZ_1_PG_CG_IDX_EZ_OFFSET = 0;
        constexpr   int PG_CG_IDX_EZ_1_PG_CG_IDX_EZ_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_IDX_FX_1
        constexpr  XDB::REG_ADDR_TYPE PG_CG_IDX_FX_1 = 0x60023c;
        constexpr   XDB::REG_MASK_TYPE PG_CG_IDX_FX_1_PG_CG_IDX_FX = 0xf;
        constexpr   int PG_CG_IDX_FX_1_PG_CG_IDX_FX_OFFSET = 0;
        constexpr   int PG_CG_IDX_FX_1_PG_CG_IDX_FX_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_IDX_FY_1
        constexpr  XDB::REG_ADDR_TYPE PG_CG_IDX_FY_1 = 0x600240;
        constexpr   XDB::REG_MASK_TYPE PG_CG_IDX_FY_1_PG_CG_IDX_FY = 0xf;
        constexpr   int PG_CG_IDX_FY_1_PG_CG_IDX_FY_OFFSET = 0;
        constexpr   int PG_CG_IDX_FY_1_PG_CG_IDX_FY_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_IDX_FZ_1
        constexpr  XDB::REG_ADDR_TYPE PG_CG_IDX_FZ_1 = 0x600244;
        constexpr   XDB::REG_MASK_TYPE PG_CG_IDX_FZ_1_PG_CG_IDX_FZ = 0xf;
        constexpr   int PG_CG_IDX_FZ_1_PG_CG_IDX_FZ_OFFSET = 0;
        constexpr   int PG_CG_IDX_FZ_1_PG_CG_IDX_FZ_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_PRE_AX_1
        constexpr  XDB::REG_ADDR_TYPE PG_CG_PRE_AX_1 = 0x600280;
        constexpr   XDB::REG_MASK_TYPE PG_CG_PRE_AX_1_PG_CG_PRE_AX = 0xffff;
        constexpr   int PG_CG_PRE_AX_1_PG_CG_PRE_AX_OFFSET = 0;
        constexpr   int PG_CG_PRE_AX_1_PG_CG_PRE_AX_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_PRE_AY_1
        constexpr  XDB::REG_ADDR_TYPE PG_CG_PRE_AY_1 = 0x600284;
        constexpr   XDB::REG_MASK_TYPE PG_CG_PRE_AY_1_PG_CG_PRE_AY = 0xffff;
        constexpr   int PG_CG_PRE_AY_1_PG_CG_PRE_AY_OFFSET = 0;
        constexpr   int PG_CG_PRE_AY_1_PG_CG_PRE_AY_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_PRE_AZ_1
        constexpr  XDB::REG_ADDR_TYPE PG_CG_PRE_AZ_1 = 0x600288;
        constexpr   XDB::REG_MASK_TYPE PG_CG_PRE_AZ_1_PG_CG_PRE_AZ = 0xff;
        constexpr   int PG_CG_PRE_AZ_1_PG_CG_PRE_AZ_OFFSET = 0;
        constexpr   int PG_CG_PRE_AZ_1_PG_CG_PRE_AZ_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_PRE_BX_1
        constexpr  XDB::REG_ADDR_TYPE PG_CG_PRE_BX_1 = 0x60028c;
        constexpr   XDB::REG_MASK_TYPE PG_CG_PRE_BX_1_PG_CG_PRE_BX = 0xffff;
        constexpr   int PG_CG_PRE_BX_1_PG_CG_PRE_BX_OFFSET = 0;
        constexpr   int PG_CG_PRE_BX_1_PG_CG_PRE_BX_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_PRE_BY_1
        constexpr  XDB::REG_ADDR_TYPE PG_CG_PRE_BY_1 = 0x600290;
        constexpr   XDB::REG_MASK_TYPE PG_CG_PRE_BY_1_PG_CG_PRE_BY = 0xffff;
        constexpr   int PG_CG_PRE_BY_1_PG_CG_PRE_BY_OFFSET = 0;
        constexpr   int PG_CG_PRE_BY_1_PG_CG_PRE_BY_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_PRE_BZ_1
        constexpr  XDB::REG_ADDR_TYPE PG_CG_PRE_BZ_1 = 0x600294;
        constexpr   XDB::REG_MASK_TYPE PG_CG_PRE_BZ_1_PG_CG_PRE_BZ = 0xff;
        constexpr   int PG_CG_PRE_BZ_1_PG_CG_PRE_BZ_OFFSET = 0;
        constexpr   int PG_CG_PRE_BZ_1_PG_CG_PRE_BZ_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_PRE_CX_1
        constexpr  XDB::REG_ADDR_TYPE PG_CG_PRE_CX_1 = 0x600298;
        constexpr   XDB::REG_MASK_TYPE PG_CG_PRE_CX_1_PG_CG_PRE_CX = 0xffff;
        constexpr   int PG_CG_PRE_CX_1_PG_CG_PRE_CX_OFFSET = 0;
        constexpr   int PG_CG_PRE_CX_1_PG_CG_PRE_CX_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_PRE_CY_1
        constexpr  XDB::REG_ADDR_TYPE PG_CG_PRE_CY_1 = 0x60029c;
        constexpr   XDB::REG_MASK_TYPE PG_CG_PRE_CY_1_PG_CG_PRE_CY = 0xffff;
        constexpr   int PG_CG_PRE_CY_1_PG_CG_PRE_CY_OFFSET = 0;
        constexpr   int PG_CG_PRE_CY_1_PG_CG_PRE_CY_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_PRE_CZ_1
        constexpr  XDB::REG_ADDR_TYPE PG_CG_PRE_CZ_1 = 0x6002a0;
        constexpr   XDB::REG_MASK_TYPE PG_CG_PRE_CZ_1_PG_CG_PRE_CZ = 0xff;
        constexpr   int PG_CG_PRE_CZ_1_PG_CG_PRE_CZ_OFFSET = 0;
        constexpr   int PG_CG_PRE_CZ_1_PG_CG_PRE_CZ_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_PRE_DX_1
        constexpr  XDB::REG_ADDR_TYPE PG_CG_PRE_DX_1 = 0x6002a4;
        constexpr   XDB::REG_MASK_TYPE PG_CG_PRE_DX_1_PG_CG_PRE_DX = 0xffff;
        constexpr   int PG_CG_PRE_DX_1_PG_CG_PRE_DX_OFFSET = 0;
        constexpr   int PG_CG_PRE_DX_1_PG_CG_PRE_DX_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_PRE_DY_1
        constexpr  XDB::REG_ADDR_TYPE PG_CG_PRE_DY_1 = 0x6002a8;
        constexpr   XDB::REG_MASK_TYPE PG_CG_PRE_DY_1_PG_CG_PRE_DY = 0xffff;
        constexpr   int PG_CG_PRE_DY_1_PG_CG_PRE_DY_OFFSET = 0;
        constexpr   int PG_CG_PRE_DY_1_PG_CG_PRE_DY_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_PRE_DZ_1
        constexpr  XDB::REG_ADDR_TYPE PG_CG_PRE_DZ_1 = 0x6002ac;
        constexpr   XDB::REG_MASK_TYPE PG_CG_PRE_DZ_1_PG_CG_PRE_DZ = 0xff;
        constexpr   int PG_CG_PRE_DZ_1_PG_CG_PRE_DZ_OFFSET = 0;
        constexpr   int PG_CG_PRE_DZ_1_PG_CG_PRE_DZ_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_PRE_EX_1
        constexpr  XDB::REG_ADDR_TYPE PG_CG_PRE_EX_1 = 0x6002b0;
        constexpr   XDB::REG_MASK_TYPE PG_CG_PRE_EX_1_PG_CG_PRE_EX = 0xffff;
        constexpr   int PG_CG_PRE_EX_1_PG_CG_PRE_EX_OFFSET = 0;
        constexpr   int PG_CG_PRE_EX_1_PG_CG_PRE_EX_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_PRE_EY_1
        constexpr  XDB::REG_ADDR_TYPE PG_CG_PRE_EY_1 = 0x6002b4;
        constexpr   XDB::REG_MASK_TYPE PG_CG_PRE_EY_1_PG_CG_PRE_EY = 0xffff;
        constexpr   int PG_CG_PRE_EY_1_PG_CG_PRE_EY_OFFSET = 0;
        constexpr   int PG_CG_PRE_EY_1_PG_CG_PRE_EY_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_PRE_EZ_1
        constexpr  XDB::REG_ADDR_TYPE PG_CG_PRE_EZ_1 = 0x6002b8;
        constexpr   XDB::REG_MASK_TYPE PG_CG_PRE_EZ_1_PG_CG_PRE_EZ = 0xff;
        constexpr   int PG_CG_PRE_EZ_1_PG_CG_PRE_EZ_OFFSET = 0;
        constexpr   int PG_CG_PRE_EZ_1_PG_CG_PRE_EZ_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_PRE_FX_1
        constexpr  XDB::REG_ADDR_TYPE PG_CG_PRE_FX_1 = 0x6002bc;
        constexpr   XDB::REG_MASK_TYPE PG_CG_PRE_FX_1_PG_CG_PRE_FX = 0xffff;
        constexpr   int PG_CG_PRE_FX_1_PG_CG_PRE_FX_OFFSET = 0;
        constexpr   int PG_CG_PRE_FX_1_PG_CG_PRE_FX_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_PRE_FY_1
        constexpr  XDB::REG_ADDR_TYPE PG_CG_PRE_FY_1 = 0x6002c0;
        constexpr   XDB::REG_MASK_TYPE PG_CG_PRE_FY_1_PG_CG_PRE_FY = 0xffff;
        constexpr   int PG_CG_PRE_FY_1_PG_CG_PRE_FY_OFFSET = 0;
        constexpr   int PG_CG_PRE_FY_1_PG_CG_PRE_FY_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_PRE_FZ_1
        constexpr  XDB::REG_ADDR_TYPE PG_CG_PRE_FZ_1 = 0x6002c4;
        constexpr   XDB::REG_MASK_TYPE PG_CG_PRE_FZ_1_PG_CG_PRE_FZ = 0xff;
        constexpr   int PG_CG_PRE_FZ_1_PG_CG_PRE_FZ_OFFSET = 0;
        constexpr   int PG_CG_PRE_FZ_1_PG_CG_PRE_FZ_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_AX_1
        constexpr  XDB::REG_ADDR_TYPE PG_CG_AX_1 = 0x600300;
        constexpr   XDB::REG_MASK_TYPE PG_CG_AX_1_PG_CG_AX = 0xffff;
        constexpr   int PG_CG_AX_1_PG_CG_AX_OFFSET = 0;
        constexpr   int PG_CG_AX_1_PG_CG_AX_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_AY_1
        constexpr  XDB::REG_ADDR_TYPE PG_CG_AY_1 = 0x600304;
        constexpr   XDB::REG_MASK_TYPE PG_CG_AY_1_PG_CG_AY = 0xffff;
        constexpr   int PG_CG_AY_1_PG_CG_AY_OFFSET = 0;
        constexpr   int PG_CG_AY_1_PG_CG_AY_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_AZ_1
        constexpr  XDB::REG_ADDR_TYPE PG_CG_AZ_1 = 0x600308;
        constexpr   XDB::REG_MASK_TYPE PG_CG_AZ_1_PG_CG_AZ = 0xff;
        constexpr   int PG_CG_AZ_1_PG_CG_AZ_OFFSET = 0;
        constexpr   int PG_CG_AZ_1_PG_CG_AZ_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_BX_1
        constexpr  XDB::REG_ADDR_TYPE PG_CG_BX_1 = 0x60030c;
        constexpr   XDB::REG_MASK_TYPE PG_CG_BX_1_PG_CG_BX = 0xffff;
        constexpr   int PG_CG_BX_1_PG_CG_BX_OFFSET = 0;
        constexpr   int PG_CG_BX_1_PG_CG_BX_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_BY_1
        constexpr  XDB::REG_ADDR_TYPE PG_CG_BY_1 = 0x600310;
        constexpr   XDB::REG_MASK_TYPE PG_CG_BY_1_PG_CG_BY = 0xffff;
        constexpr   int PG_CG_BY_1_PG_CG_BY_OFFSET = 0;
        constexpr   int PG_CG_BY_1_PG_CG_BY_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_BZ_1
        constexpr  XDB::REG_ADDR_TYPE PG_CG_BZ_1 = 0x600314;
        constexpr   XDB::REG_MASK_TYPE PG_CG_BZ_1_PG_CG_BZ = 0xff;
        constexpr   int PG_CG_BZ_1_PG_CG_BZ_OFFSET = 0;
        constexpr   int PG_CG_BZ_1_PG_CG_BZ_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_CX_1
        constexpr  XDB::REG_ADDR_TYPE PG_CG_CX_1 = 0x600318;
        constexpr   XDB::REG_MASK_TYPE PG_CG_CX_1_PG_CG_CX = 0xffff;
        constexpr   int PG_CG_CX_1_PG_CG_CX_OFFSET = 0;
        constexpr   int PG_CG_CX_1_PG_CG_CX_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_CY_1
        constexpr  XDB::REG_ADDR_TYPE PG_CG_CY_1 = 0x60031c;
        constexpr   XDB::REG_MASK_TYPE PG_CG_CY_1_PG_CG_CY = 0xffff;
        constexpr   int PG_CG_CY_1_PG_CG_CY_OFFSET = 0;
        constexpr   int PG_CG_CY_1_PG_CG_CY_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_CZ_1
        constexpr  XDB::REG_ADDR_TYPE PG_CG_CZ_1 = 0x600320;
        constexpr   XDB::REG_MASK_TYPE PG_CG_CZ_1_PG_CG_CZ = 0xff;
        constexpr   int PG_CG_CZ_1_PG_CG_CZ_OFFSET = 0;
        constexpr   int PG_CG_CZ_1_PG_CG_CZ_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_DX_1
        constexpr  XDB::REG_ADDR_TYPE PG_CG_DX_1 = 0x600324;
        constexpr   XDB::REG_MASK_TYPE PG_CG_DX_1_PG_CG_DX = 0xffff;
        constexpr   int PG_CG_DX_1_PG_CG_DX_OFFSET = 0;
        constexpr   int PG_CG_DX_1_PG_CG_DX_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_DY_1
        constexpr  XDB::REG_ADDR_TYPE PG_CG_DY_1 = 0x600328;
        constexpr   XDB::REG_MASK_TYPE PG_CG_DY_1_PG_CG_DY = 0xffff;
        constexpr   int PG_CG_DY_1_PG_CG_DY_OFFSET = 0;
        constexpr   int PG_CG_DY_1_PG_CG_DY_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_DZ_1
        constexpr  XDB::REG_ADDR_TYPE PG_CG_DZ_1 = 0x60032c;
        constexpr   XDB::REG_MASK_TYPE PG_CG_DZ_1_PG_CG_DZ = 0xff;
        constexpr   int PG_CG_DZ_1_PG_CG_DZ_OFFSET = 0;
        constexpr   int PG_CG_DZ_1_PG_CG_DZ_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_EX_1
        constexpr  XDB::REG_ADDR_TYPE PG_CG_EX_1 = 0x600330;
        constexpr   XDB::REG_MASK_TYPE PG_CG_EX_1_PG_CG_EX = 0xffff;
        constexpr   int PG_CG_EX_1_PG_CG_EX_OFFSET = 0;
        constexpr   int PG_CG_EX_1_PG_CG_EX_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_EY_1
        constexpr  XDB::REG_ADDR_TYPE PG_CG_EY_1 = 0x600334;
        constexpr   XDB::REG_MASK_TYPE PG_CG_EY_1_PG_CG_EY = 0xffff;
        constexpr   int PG_CG_EY_1_PG_CG_EY_OFFSET = 0;
        constexpr   int PG_CG_EY_1_PG_CG_EY_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_EZ_1
        constexpr  XDB::REG_ADDR_TYPE PG_CG_EZ_1 = 0x600338;
        constexpr   XDB::REG_MASK_TYPE PG_CG_EZ_1_PG_CG_EZ = 0xff;
        constexpr   int PG_CG_EZ_1_PG_CG_EZ_OFFSET = 0;
        constexpr   int PG_CG_EZ_1_PG_CG_EZ_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_FX_1
        constexpr  XDB::REG_ADDR_TYPE PG_CG_FX_1 = 0x60033c;
        constexpr   XDB::REG_MASK_TYPE PG_CG_FX_1_PG_CG_FX = 0xffff;
        constexpr   int PG_CG_FX_1_PG_CG_FX_OFFSET = 0;
        constexpr   int PG_CG_FX_1_PG_CG_FX_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_FY_1
        constexpr  XDB::REG_ADDR_TYPE PG_CG_FY_1 = 0x600340;
        constexpr   XDB::REG_MASK_TYPE PG_CG_FY_1_PG_CG_FY = 0xffff;
        constexpr   int PG_CG_FY_1_PG_CG_FY_OFFSET = 0;
        constexpr   int PG_CG_FY_1_PG_CG_FY_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CG_FZ_1
        constexpr  XDB::REG_ADDR_TYPE PG_CG_FZ_1 = 0x600344;
        constexpr   XDB::REG_MASK_TYPE PG_CG_FZ_1_PG_CG_FZ = 0xff;
        constexpr   int PG_CG_FZ_1_PG_CG_FZ_OFFSET = 0;
        constexpr   int PG_CG_FZ_1_PG_CG_FZ_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_SCR_MX_MA_1
        constexpr  XDB::REG_ADDR_TYPE PG_SCR_MX_MA_1 = 0x600400;
        constexpr   XDB::REG_MASK_TYPE PG_SCR_MX_MA_1_PG_SCR_MX_MA = 0x3f;
        constexpr   int PG_SCR_MX_MA_1_PG_SCR_MX_MA_OFFSET = 0;
        constexpr   int PG_SCR_MX_MA_1_PG_SCR_MX_MA_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_SCR_MX_MB_1
        constexpr  XDB::REG_ADDR_TYPE PG_SCR_MX_MB_1 = 0x600440;
        constexpr   XDB::REG_MASK_TYPE PG_SCR_MX_MB_1_PG_SCR_MX_MB = 0x3f;
        constexpr   int PG_SCR_MX_MB_1_PG_SCR_MX_MB_OFFSET = 0;
        constexpr   int PG_SCR_MX_MB_1_PG_SCR_MX_MB_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_SCR_MX_MC_1
        constexpr  XDB::REG_ADDR_TYPE PG_SCR_MX_MC_1 = 0x600480;
        constexpr   XDB::REG_MASK_TYPE PG_SCR_MX_MC_1_PG_SCR_MX_MC = 0x3f;
        constexpr   int PG_SCR_MX_MC_1_PG_SCR_MX_MC_OFFSET = 0;
        constexpr   int PG_SCR_MX_MC_1_PG_SCR_MX_MC_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_SCR_DB_MX_EN_M_1
        constexpr  XDB::REG_ADDR_TYPE PG_SCR_DB_MX_EN_M_1 = 0x6004c0;
        constexpr   XDB::REG_MASK_TYPE PG_SCR_DB_MX_EN_M_1_PG_SCR_DB_MX_EN_M = 0x1;
        constexpr   int PG_SCR_DB_MX_EN_M_1_PG_SCR_DB_MX_EN_M_OFFSET = 0;
        constexpr   int PG_SCR_DB_MX_EN_M_1_PG_SCR_DB_MX_EN_M_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_SCR_DB_MX_DAT_MX_1
        constexpr  XDB::REG_ADDR_TYPE PG_SCR_DB_MX_DAT_MX_1 = 0x6004c4;
        constexpr   XDB::REG_MASK_TYPE PG_SCR_DB_MX_DAT_MX_1_PG_SCR_DB_MX_DAT_MX = 0xffff;
        constexpr   int PG_SCR_DB_MX_DAT_MX_1_PG_SCR_DB_MX_DAT_MX_OFFSET = 0;
        constexpr   int PG_SCR_DB_MX_DAT_MX_1_PG_SCR_DB_MX_DAT_MX_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_SCR_DB_MX_DAT_MY_1
        constexpr  XDB::REG_ADDR_TYPE PG_SCR_DB_MX_DAT_MY_1 = 0x6004c8;
        constexpr   XDB::REG_MASK_TYPE PG_SCR_DB_MX_DAT_MY_1_PG_SCR_DB_MX_DAT_MY = 0xffff;
        constexpr   int PG_SCR_DB_MX_DAT_MY_1_PG_SCR_DB_MX_DAT_MY_OFFSET = 0;
        constexpr   int PG_SCR_DB_MX_DAT_MY_1_PG_SCR_DB_MX_DAT_MY_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_SCR_DB_MX_DAT_MZ_1
        constexpr  XDB::REG_ADDR_TYPE PG_SCR_DB_MX_DAT_MZ_1 = 0x6004cc;
        constexpr   XDB::REG_MASK_TYPE PG_SCR_DB_MX_DAT_MZ_1_PG_SCR_DB_MX_DAT_MZ = 0xff;
        constexpr   int PG_SCR_DB_MX_DAT_MZ_1_PG_SCR_DB_MX_DAT_MZ_OFFSET = 0;
        constexpr   int PG_SCR_DB_MX_DAT_MZ_1_PG_SCR_DB_MX_DAT_MZ_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_SCR_MX_NA_1
        constexpr  XDB::REG_ADDR_TYPE PG_SCR_MX_NA_1 = 0x600500;
        constexpr   XDB::REG_MASK_TYPE PG_SCR_MX_NA_1_PG_SCR_MX_NA = 0x3f;
        constexpr   int PG_SCR_MX_NA_1_PG_SCR_MX_NA_OFFSET = 0;
        constexpr   int PG_SCR_MX_NA_1_PG_SCR_MX_NA_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_SCR_MX_NB_1
        constexpr  XDB::REG_ADDR_TYPE PG_SCR_MX_NB_1 = 0x600540;
        constexpr   XDB::REG_MASK_TYPE PG_SCR_MX_NB_1_PG_SCR_MX_NB = 0x3f;
        constexpr   int PG_SCR_MX_NB_1_PG_SCR_MX_NB_OFFSET = 0;
        constexpr   int PG_SCR_MX_NB_1_PG_SCR_MX_NB_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_SCR_MX_NC_1
        constexpr  XDB::REG_ADDR_TYPE PG_SCR_MX_NC_1 = 0x600580;
        constexpr   XDB::REG_MASK_TYPE PG_SCR_MX_NC_1_PG_SCR_MX_NC = 0x3f;
        constexpr   int PG_SCR_MX_NC_1_PG_SCR_MX_NC_OFFSET = 0;
        constexpr   int PG_SCR_MX_NC_1_PG_SCR_MX_NC_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_SCR_DB_MX_EN_N_1
        constexpr  XDB::REG_ADDR_TYPE PG_SCR_DB_MX_EN_N_1 = 0x6005c0;
        constexpr   XDB::REG_MASK_TYPE PG_SCR_DB_MX_EN_N_1_PG_SCR_DB_MX_EN_N = 0x1;
        constexpr   int PG_SCR_DB_MX_EN_N_1_PG_SCR_DB_MX_EN_N_OFFSET = 0;
        constexpr   int PG_SCR_DB_MX_EN_N_1_PG_SCR_DB_MX_EN_N_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_SCR_DB_MX_DAT_NX_1
        constexpr  XDB::REG_ADDR_TYPE PG_SCR_DB_MX_DAT_NX_1 = 0x6005c4;
        constexpr   XDB::REG_MASK_TYPE PG_SCR_DB_MX_DAT_NX_1_PG_SCR_DB_MX_DAT_NX = 0xffff;
        constexpr   int PG_SCR_DB_MX_DAT_NX_1_PG_SCR_DB_MX_DAT_NX_OFFSET = 0;
        constexpr   int PG_SCR_DB_MX_DAT_NX_1_PG_SCR_DB_MX_DAT_NX_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_SCR_DB_MX_DAT_NY_1
        constexpr  XDB::REG_ADDR_TYPE PG_SCR_DB_MX_DAT_NY_1 = 0x6005c8;
        constexpr   XDB::REG_MASK_TYPE PG_SCR_DB_MX_DAT_NY_1_PG_SCR_DB_MX_DAT_NY = 0xffff;
        constexpr   int PG_SCR_DB_MX_DAT_NY_1_PG_SCR_DB_MX_DAT_NY_OFFSET = 0;
        constexpr   int PG_SCR_DB_MX_DAT_NY_1_PG_SCR_DB_MX_DAT_NY_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_SCR_DB_MX_DAT_NZ_1
        constexpr  XDB::REG_ADDR_TYPE PG_SCR_DB_MX_DAT_NZ_1 = 0x6005cc;
        constexpr   XDB::REG_MASK_TYPE PG_SCR_DB_MX_DAT_NZ_1_PG_SCR_DB_MX_DAT_NZ = 0xff;
        constexpr   int PG_SCR_DB_MX_DAT_NZ_1_PG_SCR_DB_MX_DAT_NZ_OFFSET = 0;
        constexpr   int PG_SCR_DB_MX_DAT_NZ_1_PG_SCR_DB_MX_DAT_NZ_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_SCR_OUT_M0_1
        constexpr  XDB::REG_ADDR_TYPE PG_SCR_OUT_M0_1 = 0x6005d0;
        constexpr   XDB::REG_MASK_TYPE PG_SCR_OUT_M0_1_PG_SCR_OUT_M0 = 0xffffffff;
        constexpr   int PG_SCR_OUT_M0_1_PG_SCR_OUT_M0_OFFSET = 0;
        constexpr   int PG_SCR_OUT_M0_1_PG_SCR_OUT_M0_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_SCR_OUT_M1_1
        constexpr  XDB::REG_ADDR_TYPE PG_SCR_OUT_M1_1 = 0x6005d4;
        constexpr   XDB::REG_MASK_TYPE PG_SCR_OUT_M1_1_PG_SCR_OUT_M1 = 0xffff;
        constexpr   int PG_SCR_OUT_M1_1_PG_SCR_OUT_M1_OFFSET = 0;
        constexpr   int PG_SCR_OUT_M1_1_PG_SCR_OUT_M1_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_SCR_OUT_N0_1
        constexpr  XDB::REG_ADDR_TYPE PG_SCR_OUT_N0_1 = 0x6005d8;
        constexpr   XDB::REG_MASK_TYPE PG_SCR_OUT_N0_1_PG_SCR_OUT_N0 = 0xffffffff;
        constexpr   int PG_SCR_OUT_N0_1_PG_SCR_OUT_N0_OFFSET = 0;
        constexpr   int PG_SCR_OUT_N0_1_PG_SCR_OUT_N0_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_SCR_OUT_N1_1
        constexpr  XDB::REG_ADDR_TYPE PG_SCR_OUT_N1_1 = 0x6005dc;
        constexpr   XDB::REG_MASK_TYPE PG_SCR_OUT_N1_1_PG_SCR_OUT_N1 = 0xffff;
        constexpr   int PG_SCR_OUT_N1_1_PG_SCR_OUT_N1_OFFSET = 0;
        constexpr   int PG_SCR_OUT_N1_1_PG_SCR_OUT_N1_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_HST_ADD_1
        constexpr  XDB::REG_ADDR_TYPE PG_HST_ADD_1 = 0x600600;
        constexpr   XDB::REG_MASK_TYPE PG_HST_ADD_1_PG_HST_ADD = 0x3f;
        constexpr   int PG_HST_ADD_1_PG_HST_ADD_OFFSET = 0;
        constexpr   int PG_HST_ADD_1_PG_HST_ADD_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_HST_OVER_1
        constexpr  XDB::REG_ADDR_TYPE PG_HST_OVER_1 = 0x600604;
        constexpr   XDB::REG_MASK_TYPE PG_HST_OVER_1_PG_HST_OVER = 0x1;
        constexpr   int PG_HST_OVER_1_PG_HST_OVER_OFFSET = 0;
        constexpr   int PG_HST_OVER_1_PG_HST_OVER_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_ARM_LC0_CMP_1
        constexpr  XDB::REG_ADDR_TYPE PG_ARM_LC0_CMP_1 = 0x600610;
        constexpr   XDB::REG_MASK_TYPE PG_ARM_LC0_CMP_1_PG_ARM_LC0_CMP = 0xffffffff;
        constexpr   int PG_ARM_LC0_CMP_1_PG_ARM_LC0_CMP_OFFSET = 0;
        constexpr   int PG_ARM_LC0_CMP_1_PG_ARM_LC0_CMP_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_ARM_LC1_CMP_1
        constexpr  XDB::REG_ADDR_TYPE PG_ARM_LC1_CMP_1 = 0x600614;
        constexpr   XDB::REG_MASK_TYPE PG_ARM_LC1_CMP_1_PG_ARM_LC1_CMP = 0xffffffff;
        constexpr   int PG_ARM_LC1_CMP_1_PG_ARM_LC1_CMP_OFFSET = 0;
        constexpr   int PG_ARM_LC1_CMP_1_PG_ARM_LC1_CMP_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_ARM_LC2_CMP_1
        constexpr  XDB::REG_ADDR_TYPE PG_ARM_LC2_CMP_1 = 0x600618;
        constexpr   XDB::REG_MASK_TYPE PG_ARM_LC2_CMP_1_PG_ARM_LC2_CMP = 0xffffffff;
        constexpr   int PG_ARM_LC2_CMP_1_PG_ARM_LC2_CMP_OFFSET = 0;
        constexpr   int PG_ARM_LC2_CMP_1_PG_ARM_LC2_CMP_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_ARM_LC3_CMP_1
        constexpr  XDB::REG_ADDR_TYPE PG_ARM_LC3_CMP_1 = 0x60061c;
        constexpr   XDB::REG_MASK_TYPE PG_ARM_LC3_CMP_1_PG_ARM_LC3_CMP = 0xffffffff;
        constexpr   int PG_ARM_LC3_CMP_1_PG_ARM_LC3_CMP_OFFSET = 0;
        constexpr   int PG_ARM_LC3_CMP_1_PG_ARM_LC3_CMP_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_ARM_URAM_CMP_1
        constexpr  XDB::REG_ADDR_TYPE PG_ARM_URAM_CMP_1 = 0x600620;
        constexpr   XDB::REG_MASK_TYPE PG_ARM_URAM_CMP_1_PG_ARM_URAM_CMP = 0x7ff;
        constexpr   int PG_ARM_URAM_CMP_1_PG_ARM_URAM_CMP_OFFSET = 0;
        constexpr   int PG_ARM_URAM_CMP_1_PG_ARM_URAM_CMP_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_ARM_RPT_CMP_1
        constexpr  XDB::REG_ADDR_TYPE PG_ARM_RPT_CMP_1 = 0x600624;
        constexpr   XDB::REG_MASK_TYPE PG_ARM_RPT_CMP_1_PG_ARM_RPT_CMP = 0xffffffff;
        constexpr   int PG_ARM_RPT_CMP_1_PG_ARM_RPT_CMP_OFFSET = 0;
        constexpr   int PG_ARM_RPT_CMP_1_PG_ARM_RPT_CMP_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_ARM_CYC_CMP_1
        constexpr  XDB::REG_ADDR_TYPE PG_ARM_CYC_CMP_1 = 0x600628;
        constexpr   XDB::REG_MASK_TYPE PG_ARM_CYC_CMP_1_PG_ARM_CYC_CMP = 0xffffffff;
        constexpr   int PG_ARM_CYC_CMP_1_PG_ARM_CYC_CMP_OFFSET = 0;
        constexpr   int PG_ARM_CYC_CMP_1_PG_ARM_CYC_CMP_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_ARM_REF_CMP_1
        constexpr  XDB::REG_ADDR_TYPE PG_ARM_REF_CMP_1 = 0x60062c;
        constexpr   XDB::REG_MASK_TYPE PG_ARM_REF_CMP_1_PG_ARM_REF_CMP = 0xffffffff;
        constexpr   int PG_ARM_REF_CMP_1_PG_ARM_REF_CMP_OFFSET = 0;
        constexpr   int PG_ARM_REF_CMP_1_PG_ARM_REF_CMP_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_ARM_STK_CMP_1
        constexpr  XDB::REG_ADDR_TYPE PG_ARM_STK_CMP_1 = 0x600630;
        constexpr   XDB::REG_MASK_TYPE PG_ARM_STK_CMP_1_PG_ARM_STK_CMP = 0xf;
        constexpr   int PG_ARM_STK_CMP_1_PG_ARM_STK_CMP_OFFSET = 0;
        constexpr   int PG_ARM_STK_CMP_1_PG_ARM_STK_CMP_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_ARM_LVM_ADD_CMP_1
        constexpr  XDB::REG_ADDR_TYPE PG_ARM_LVM_ADD_CMP_1 = 0x600634;
        constexpr   XDB::REG_MASK_TYPE PG_ARM_LVM_ADD_CMP_1_PG_ARM_LVM_ADD_CMP = 0xffffffff;
        constexpr   int PG_ARM_LVM_ADD_CMP_1_PG_ARM_LVM_ADD_CMP_OFFSET = 0;
        constexpr   int PG_ARM_LVM_ADD_CMP_1_PG_ARM_LVM_ADD_CMP_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_ARM_MAT_CMP_1
        constexpr  XDB::REG_ADDR_TYPE PG_ARM_MAT_CMP_1 = 0x600638;
        constexpr   XDB::REG_MASK_TYPE PG_ARM_MAT_CMP_1_PG_ARM_MAT_CMP = 0xffff;
        constexpr   int PG_ARM_MAT_CMP_1_PG_ARM_MAT_CMP_OFFSET = 0;
        constexpr   int PG_ARM_MAT_CMP_1_PG_ARM_MAT_CMP_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_ARM_LVM_CYC_CMP_1
        constexpr  XDB::REG_ADDR_TYPE PG_ARM_LVM_CYC_CMP_1 = 0x60063c;
        constexpr   XDB::REG_MASK_TYPE PG_ARM_LVM_CYC_CMP_1_PG_ARM_LVM_CYC_CMP = 0xffffffff;
        constexpr   int PG_ARM_LVM_CYC_CMP_1_PG_ARM_LVM_CYC_CMP_OFFSET = 0;
        constexpr   int PG_ARM_LVM_CYC_CMP_1_PG_ARM_LVM_CYC_CMP_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_ARM_ADD_M_CMP0_1
        constexpr  XDB::REG_ADDR_TYPE PG_ARM_ADD_M_CMP0_1 = 0x600640;
        constexpr   XDB::REG_MASK_TYPE PG_ARM_ADD_M_CMP0_1_PG_ARM_ADD_M_CMP0 = 0xffffffff;
        constexpr   int PG_ARM_ADD_M_CMP0_1_PG_ARM_ADD_M_CMP0_OFFSET = 0;
        constexpr   int PG_ARM_ADD_M_CMP0_1_PG_ARM_ADD_M_CMP0_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_ARM_ADD_M_CMP1_1
        constexpr  XDB::REG_ADDR_TYPE PG_ARM_ADD_M_CMP1_1 = 0x600644;
        constexpr   XDB::REG_MASK_TYPE PG_ARM_ADD_M_CMP1_1_PG_ARM_ADD_M_CMP1 = 0xff;
        constexpr   int PG_ARM_ADD_M_CMP1_1_PG_ARM_ADD_M_CMP1_OFFSET = 0;
        constexpr   int PG_ARM_ADD_M_CMP1_1_PG_ARM_ADD_M_CMP1_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_ARM_ADD_N_CMP0_1
        constexpr  XDB::REG_ADDR_TYPE PG_ARM_ADD_N_CMP0_1 = 0x600648;
        constexpr   XDB::REG_MASK_TYPE PG_ARM_ADD_N_CMP0_1_PG_ARM_ADD_N_CMP0 = 0xffffffff;
        constexpr   int PG_ARM_ADD_N_CMP0_1_PG_ARM_ADD_N_CMP0_OFFSET = 0;
        constexpr   int PG_ARM_ADD_N_CMP0_1_PG_ARM_ADD_N_CMP0_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_ARM_ADD_N_CMP1_1
        constexpr  XDB::REG_ADDR_TYPE PG_ARM_ADD_N_CMP1_1 = 0x60064c;
        constexpr   XDB::REG_MASK_TYPE PG_ARM_ADD_N_CMP1_1_PG_ARM_ADD_N_CMP1 = 0xff;
        constexpr   int PG_ARM_ADD_N_CMP1_1_PG_ARM_ADD_N_CMP1_OFFSET = 0;
        constexpr   int PG_ARM_ADD_N_CMP1_1_PG_ARM_ADD_N_CMP1_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_ARM_DAT_M_CMP0_1
        constexpr  XDB::REG_ADDR_TYPE PG_ARM_DAT_M_CMP0_1 = 0x600650;
        constexpr   XDB::REG_MASK_TYPE PG_ARM_DAT_M_CMP0_1_PG_ARM_DAT_M_CMP0 = 0xffffffff;
        constexpr   int PG_ARM_DAT_M_CMP0_1_PG_ARM_DAT_M_CMP0_OFFSET = 0;
        constexpr   int PG_ARM_DAT_M_CMP0_1_PG_ARM_DAT_M_CMP0_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_ARM_DAT_M_CMP1_1
        constexpr  XDB::REG_ADDR_TYPE PG_ARM_DAT_M_CMP1_1 = 0x600654;
        constexpr   XDB::REG_MASK_TYPE PG_ARM_DAT_M_CMP1_1_PG_ARM_DAT_M_CMP1 = 0xf;
        constexpr   int PG_ARM_DAT_M_CMP1_1_PG_ARM_DAT_M_CMP1_OFFSET = 0;
        constexpr   int PG_ARM_DAT_M_CMP1_1_PG_ARM_DAT_M_CMP1_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_ARM_DAT_N_CMP0_1
        constexpr  XDB::REG_ADDR_TYPE PG_ARM_DAT_N_CMP0_1 = 0x600658;
        constexpr   XDB::REG_MASK_TYPE PG_ARM_DAT_N_CMP0_1_PG_ARM_DAT_N_CMP0 = 0xffffffff;
        constexpr   int PG_ARM_DAT_N_CMP0_1_PG_ARM_DAT_N_CMP0_OFFSET = 0;
        constexpr   int PG_ARM_DAT_N_CMP0_1_PG_ARM_DAT_N_CMP0_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_ARM_DAT_N_CMP1_1
        constexpr  XDB::REG_ADDR_TYPE PG_ARM_DAT_N_CMP1_1 = 0x60065c;
        constexpr   XDB::REG_MASK_TYPE PG_ARM_DAT_N_CMP1_1_PG_ARM_DAT_N_CMP1 = 0xf;
        constexpr   int PG_ARM_DAT_N_CMP1_1_PG_ARM_DAT_N_CMP1_OFFSET = 0;
        constexpr   int PG_ARM_DAT_N_CMP1_1_PG_ARM_DAT_N_CMP1_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_TRIG_LC0_CMP_1
        constexpr  XDB::REG_ADDR_TYPE PG_TRIG_LC0_CMP_1 = 0x600660;
        constexpr   XDB::REG_MASK_TYPE PG_TRIG_LC0_CMP_1_PG_TRIG_LC0_CMP = 0xffffffff;
        constexpr   int PG_TRIG_LC0_CMP_1_PG_TRIG_LC0_CMP_OFFSET = 0;
        constexpr   int PG_TRIG_LC0_CMP_1_PG_TRIG_LC0_CMP_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_TRIG_LC1_CMP_1
        constexpr  XDB::REG_ADDR_TYPE PG_TRIG_LC1_CMP_1 = 0x600664;
        constexpr   XDB::REG_MASK_TYPE PG_TRIG_LC1_CMP_1_PG_TRIG_LC1_CMP = 0xffffffff;
        constexpr   int PG_TRIG_LC1_CMP_1_PG_TRIG_LC1_CMP_OFFSET = 0;
        constexpr   int PG_TRIG_LC1_CMP_1_PG_TRIG_LC1_CMP_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_TRIG_LC2_CMP_1
        constexpr  XDB::REG_ADDR_TYPE PG_TRIG_LC2_CMP_1 = 0x600668;
        constexpr   XDB::REG_MASK_TYPE PG_TRIG_LC2_CMP_1_PG_TRIG_LC2_CMP = 0xffffffff;
        constexpr   int PG_TRIG_LC2_CMP_1_PG_TRIG_LC2_CMP_OFFSET = 0;
        constexpr   int PG_TRIG_LC2_CMP_1_PG_TRIG_LC2_CMP_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_TRIG_LC3_CMP_1
        constexpr  XDB::REG_ADDR_TYPE PG_TRIG_LC3_CMP_1 = 0x60066c;
        constexpr   XDB::REG_MASK_TYPE PG_TRIG_LC3_CMP_1_PG_TRIG_LC3_CMP = 0xffffffff;
        constexpr   int PG_TRIG_LC3_CMP_1_PG_TRIG_LC3_CMP_OFFSET = 0;
        constexpr   int PG_TRIG_LC3_CMP_1_PG_TRIG_LC3_CMP_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_TRIG_URAM_CMP_1
        constexpr  XDB::REG_ADDR_TYPE PG_TRIG_URAM_CMP_1 = 0x600670;
        constexpr   XDB::REG_MASK_TYPE PG_TRIG_URAM_CMP_1_PG_TRIG_URAM_CMP = 0x7ff;
        constexpr   int PG_TRIG_URAM_CMP_1_PG_TRIG_URAM_CMP_OFFSET = 0;
        constexpr   int PG_TRIG_URAM_CMP_1_PG_TRIG_URAM_CMP_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_TRIG_RPT_CMP_1
        constexpr  XDB::REG_ADDR_TYPE PG_TRIG_RPT_CMP_1 = 0x600674;
        constexpr   XDB::REG_MASK_TYPE PG_TRIG_RPT_CMP_1_PG_TRIG_RPT_CMP = 0xffffffff;
        constexpr   int PG_TRIG_RPT_CMP_1_PG_TRIG_RPT_CMP_OFFSET = 0;
        constexpr   int PG_TRIG_RPT_CMP_1_PG_TRIG_RPT_CMP_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_TRIG_CYC_CMP_1
        constexpr  XDB::REG_ADDR_TYPE PG_TRIG_CYC_CMP_1 = 0x600678;
        constexpr   XDB::REG_MASK_TYPE PG_TRIG_CYC_CMP_1_PG_TRIG_CYC_CMP = 0xffffffff;
        constexpr   int PG_TRIG_CYC_CMP_1_PG_TRIG_CYC_CMP_OFFSET = 0;
        constexpr   int PG_TRIG_CYC_CMP_1_PG_TRIG_CYC_CMP_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_TRIG_REF_CMP_1
        constexpr  XDB::REG_ADDR_TYPE PG_TRIG_REF_CMP_1 = 0x60067c;
        constexpr   XDB::REG_MASK_TYPE PG_TRIG_REF_CMP_1_PG_TRIG_REF_CMP = 0xffffffff;
        constexpr   int PG_TRIG_REF_CMP_1_PG_TRIG_REF_CMP_OFFSET = 0;
        constexpr   int PG_TRIG_REF_CMP_1_PG_TRIG_REF_CMP_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_TRIG_STK_CMP_1
        constexpr  XDB::REG_ADDR_TYPE PG_TRIG_STK_CMP_1 = 0x600680;
        constexpr   XDB::REG_MASK_TYPE PG_TRIG_STK_CMP_1_PG_TRIG_STK_CMP = 0xf;
        constexpr   int PG_TRIG_STK_CMP_1_PG_TRIG_STK_CMP_OFFSET = 0;
        constexpr   int PG_TRIG_STK_CMP_1_PG_TRIG_STK_CMP_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_TRIG_LVM_ADD_CMP_1
        constexpr  XDB::REG_ADDR_TYPE PG_TRIG_LVM_ADD_CMP_1 = 0x600684;
        constexpr   XDB::REG_MASK_TYPE PG_TRIG_LVM_ADD_CMP_1_PG_TRIG_LVM_ADD_CMP = 0xffffffff;
        constexpr   int PG_TRIG_LVM_ADD_CMP_1_PG_TRIG_LVM_ADD_CMP_OFFSET = 0;
        constexpr   int PG_TRIG_LVM_ADD_CMP_1_PG_TRIG_LVM_ADD_CMP_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_TRIG_MAT_CMP_1
        constexpr  XDB::REG_ADDR_TYPE PG_TRIG_MAT_CMP_1 = 0x600688;
        constexpr   XDB::REG_MASK_TYPE PG_TRIG_MAT_CMP_1_PG_TRIG_MAT_CMP = 0xffff;
        constexpr   int PG_TRIG_MAT_CMP_1_PG_TRIG_MAT_CMP_OFFSET = 0;
        constexpr   int PG_TRIG_MAT_CMP_1_PG_TRIG_MAT_CMP_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_TRIG_LVM_CYC_CMP_1
        constexpr  XDB::REG_ADDR_TYPE PG_TRIG_LVM_CYC_CMP_1 = 0x60068c;
        constexpr   XDB::REG_MASK_TYPE PG_TRIG_LVM_CYC_CMP_1_PG_TRIG_LVM_CYC_CMP = 0xffffffff;
        constexpr   int PG_TRIG_LVM_CYC_CMP_1_PG_TRIG_LVM_CYC_CMP_OFFSET = 0;
        constexpr   int PG_TRIG_LVM_CYC_CMP_1_PG_TRIG_LVM_CYC_CMP_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_TRIG_ADD_M_CMP0_1
        constexpr  XDB::REG_ADDR_TYPE PG_TRIG_ADD_M_CMP0_1 = 0x600690;
        constexpr   XDB::REG_MASK_TYPE PG_TRIG_ADD_M_CMP0_1_PG_TRIG_ADD_M_CMP0 = 0xffffffff;
        constexpr   int PG_TRIG_ADD_M_CMP0_1_PG_TRIG_ADD_M_CMP0_OFFSET = 0;
        constexpr   int PG_TRIG_ADD_M_CMP0_1_PG_TRIG_ADD_M_CMP0_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_TRIG_ADD_M_CMP1_1
        constexpr  XDB::REG_ADDR_TYPE PG_TRIG_ADD_M_CMP1_1 = 0x600694;
        constexpr   XDB::REG_MASK_TYPE PG_TRIG_ADD_M_CMP1_1_PG_TRIG_ADD_M_CMP1 = 0xff;
        constexpr   int PG_TRIG_ADD_M_CMP1_1_PG_TRIG_ADD_M_CMP1_OFFSET = 0;
        constexpr   int PG_TRIG_ADD_M_CMP1_1_PG_TRIG_ADD_M_CMP1_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_TRIG_ADD_N_CMP0_1
        constexpr  XDB::REG_ADDR_TYPE PG_TRIG_ADD_N_CMP0_1 = 0x600698;
        constexpr   XDB::REG_MASK_TYPE PG_TRIG_ADD_N_CMP0_1_PG_TRIG_ADD_N_CMP0 = 0xffffffff;
        constexpr   int PG_TRIG_ADD_N_CMP0_1_PG_TRIG_ADD_N_CMP0_OFFSET = 0;
        constexpr   int PG_TRIG_ADD_N_CMP0_1_PG_TRIG_ADD_N_CMP0_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_TRIG_ADD_N_CMP1_1
        constexpr  XDB::REG_ADDR_TYPE PG_TRIG_ADD_N_CMP1_1 = 0x60069c;
        constexpr   XDB::REG_MASK_TYPE PG_TRIG_ADD_N_CMP1_1_PG_TRIG_ADD_N_CMP1 = 0xff;
        constexpr   int PG_TRIG_ADD_N_CMP1_1_PG_TRIG_ADD_N_CMP1_OFFSET = 0;
        constexpr   int PG_TRIG_ADD_N_CMP1_1_PG_TRIG_ADD_N_CMP1_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_TRIG_DAT_M_CMP0_1
        constexpr  XDB::REG_ADDR_TYPE PG_TRIG_DAT_M_CMP0_1 = 0x6006a0;
        constexpr   XDB::REG_MASK_TYPE PG_TRIG_DAT_M_CMP0_1_PG_TRIG_DAT_M_CMP0 = 0xffffffff;
        constexpr   int PG_TRIG_DAT_M_CMP0_1_PG_TRIG_DAT_M_CMP0_OFFSET = 0;
        constexpr   int PG_TRIG_DAT_M_CMP0_1_PG_TRIG_DAT_M_CMP0_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_TRIG_DAT_M_CMP1_1
        constexpr  XDB::REG_ADDR_TYPE PG_TRIG_DAT_M_CMP1_1 = 0x6006a4;
        constexpr   XDB::REG_MASK_TYPE PG_TRIG_DAT_M_CMP1_1_PG_TRIG_DAT_M_CMP1 = 0xf;
        constexpr   int PG_TRIG_DAT_M_CMP1_1_PG_TRIG_DAT_M_CMP1_OFFSET = 0;
        constexpr   int PG_TRIG_DAT_M_CMP1_1_PG_TRIG_DAT_M_CMP1_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_TRIG_DAT_N_CMP0_1
        constexpr  XDB::REG_ADDR_TYPE PG_TRIG_DAT_N_CMP0_1 = 0x6006a8;
        constexpr   XDB::REG_MASK_TYPE PG_TRIG_DAT_N_CMP0_1_PG_TRIG_DAT_N_CMP0 = 0xffffffff;
        constexpr   int PG_TRIG_DAT_N_CMP0_1_PG_TRIG_DAT_N_CMP0_OFFSET = 0;
        constexpr   int PG_TRIG_DAT_N_CMP0_1_PG_TRIG_DAT_N_CMP0_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_TRIG_DAT_N_CMP1_1
        constexpr  XDB::REG_ADDR_TYPE PG_TRIG_DAT_N_CMP1_1 = 0x6006ac;
        constexpr   XDB::REG_MASK_TYPE PG_TRIG_DAT_N_CMP1_1_PG_TRIG_DAT_N_CMP1 = 0xf;
        constexpr   int PG_TRIG_DAT_N_CMP1_1_PG_TRIG_DAT_N_CMP1_OFFSET = 0;
        constexpr   int PG_TRIG_DAT_N_CMP1_1_PG_TRIG_DAT_N_CMP1_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_ARM_LC0_EN_1
        constexpr  XDB::REG_ADDR_TYPE PG_ARM_LC0_EN_1 = 0x6006b0;
        constexpr   XDB::REG_MASK_TYPE PG_ARM_LC0_EN_1_PG_ARM_LC0_EN = 0x1;
        constexpr   int PG_ARM_LC0_EN_1_PG_ARM_LC0_EN_OFFSET = 0;
        constexpr   int PG_ARM_LC0_EN_1_PG_ARM_LC0_EN_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_ARM_LC1_EN_1
        constexpr  XDB::REG_ADDR_TYPE PG_ARM_LC1_EN_1 = 0x6006b4;
        constexpr   XDB::REG_MASK_TYPE PG_ARM_LC1_EN_1_PG_ARM_LC1_EN = 0x1;
        constexpr   int PG_ARM_LC1_EN_1_PG_ARM_LC1_EN_OFFSET = 0;
        constexpr   int PG_ARM_LC1_EN_1_PG_ARM_LC1_EN_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_ARM_LC2_EN_1
        constexpr  XDB::REG_ADDR_TYPE PG_ARM_LC2_EN_1 = 0x6006b8;
        constexpr   XDB::REG_MASK_TYPE PG_ARM_LC2_EN_1_PG_ARM_LC2_EN = 0x1;
        constexpr   int PG_ARM_LC2_EN_1_PG_ARM_LC2_EN_OFFSET = 0;
        constexpr   int PG_ARM_LC2_EN_1_PG_ARM_LC2_EN_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_ARM_LC3_EN_1
        constexpr  XDB::REG_ADDR_TYPE PG_ARM_LC3_EN_1 = 0x6006bc;
        constexpr   XDB::REG_MASK_TYPE PG_ARM_LC3_EN_1_PG_ARM_LC3_EN = 0x1;
        constexpr   int PG_ARM_LC3_EN_1_PG_ARM_LC3_EN_OFFSET = 0;
        constexpr   int PG_ARM_LC3_EN_1_PG_ARM_LC3_EN_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_ARM_URAM_EN_1
        constexpr  XDB::REG_ADDR_TYPE PG_ARM_URAM_EN_1 = 0x6006c0;
        constexpr   XDB::REG_MASK_TYPE PG_ARM_URAM_EN_1_PG_ARM_URAM_EN = 0x1;
        constexpr   int PG_ARM_URAM_EN_1_PG_ARM_URAM_EN_OFFSET = 0;
        constexpr   int PG_ARM_URAM_EN_1_PG_ARM_URAM_EN_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_ARM_RPT_EN_1
        constexpr  XDB::REG_ADDR_TYPE PG_ARM_RPT_EN_1 = 0x6006c4;
        constexpr   XDB::REG_MASK_TYPE PG_ARM_RPT_EN_1_PG_ARM_RPT_EN = 0x1;
        constexpr   int PG_ARM_RPT_EN_1_PG_ARM_RPT_EN_OFFSET = 0;
        constexpr   int PG_ARM_RPT_EN_1_PG_ARM_RPT_EN_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_ARM_CYC_EN_1
        constexpr  XDB::REG_ADDR_TYPE PG_ARM_CYC_EN_1 = 0x6006c8;
        constexpr   XDB::REG_MASK_TYPE PG_ARM_CYC_EN_1_PG_ARM_CYC_EN = 0x1;
        constexpr   int PG_ARM_CYC_EN_1_PG_ARM_CYC_EN_OFFSET = 0;
        constexpr   int PG_ARM_CYC_EN_1_PG_ARM_CYC_EN_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_ARM_REF_EN_1
        constexpr  XDB::REG_ADDR_TYPE PG_ARM_REF_EN_1 = 0x6006cc;
        constexpr   XDB::REG_MASK_TYPE PG_ARM_REF_EN_1_PG_ARM_REF_EN = 0x1;
        constexpr   int PG_ARM_REF_EN_1_PG_ARM_REF_EN_OFFSET = 0;
        constexpr   int PG_ARM_REF_EN_1_PG_ARM_REF_EN_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_ARM_STK_EN_1
        constexpr  XDB::REG_ADDR_TYPE PG_ARM_STK_EN_1 = 0x6006d0;
        constexpr   XDB::REG_MASK_TYPE PG_ARM_STK_EN_1_PG_ARM_STK_EN = 0x1;
        constexpr   int PG_ARM_STK_EN_1_PG_ARM_STK_EN_OFFSET = 0;
        constexpr   int PG_ARM_STK_EN_1_PG_ARM_STK_EN_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_ARM_LVM_ADD_EN_1
        constexpr  XDB::REG_ADDR_TYPE PG_ARM_LVM_ADD_EN_1 = 0x6006d4;
        constexpr   XDB::REG_MASK_TYPE PG_ARM_LVM_ADD_EN_1_PG_ARM_LVM_ADD_EN = 0x1;
        constexpr   int PG_ARM_LVM_ADD_EN_1_PG_ARM_LVM_ADD_EN_OFFSET = 0;
        constexpr   int PG_ARM_LVM_ADD_EN_1_PG_ARM_LVM_ADD_EN_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_ARM_MAT_EN_1
        constexpr  XDB::REG_ADDR_TYPE PG_ARM_MAT_EN_1 = 0x6006d8;
        constexpr   XDB::REG_MASK_TYPE PG_ARM_MAT_EN_1_PG_ARM_MAT_EN = 0x1;
        constexpr   int PG_ARM_MAT_EN_1_PG_ARM_MAT_EN_OFFSET = 0;
        constexpr   int PG_ARM_MAT_EN_1_PG_ARM_MAT_EN_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_ARM_LVM_CYC_EN_1
        constexpr  XDB::REG_ADDR_TYPE PG_ARM_LVM_CYC_EN_1 = 0x6006dc;
        constexpr   XDB::REG_MASK_TYPE PG_ARM_LVM_CYC_EN_1_PG_ARM_LVM_CYC_EN = 0x1;
        constexpr   int PG_ARM_LVM_CYC_EN_1_PG_ARM_LVM_CYC_EN_OFFSET = 0;
        constexpr   int PG_ARM_LVM_CYC_EN_1_PG_ARM_LVM_CYC_EN_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_ARM_ADD_M_EN_1
        constexpr  XDB::REG_ADDR_TYPE PG_ARM_ADD_M_EN_1 = 0x6006e0;
        constexpr   XDB::REG_MASK_TYPE PG_ARM_ADD_M_EN_1_PG_ARM_ADD_M_EN = 0x1;
        constexpr   int PG_ARM_ADD_M_EN_1_PG_ARM_ADD_M_EN_OFFSET = 0;
        constexpr   int PG_ARM_ADD_M_EN_1_PG_ARM_ADD_M_EN_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_ARM_ADD_N_EN_1
        constexpr  XDB::REG_ADDR_TYPE PG_ARM_ADD_N_EN_1 = 0x6006e4;
        constexpr   XDB::REG_MASK_TYPE PG_ARM_ADD_N_EN_1_PG_ARM_ADD_N_EN = 0x1;
        constexpr   int PG_ARM_ADD_N_EN_1_PG_ARM_ADD_N_EN_OFFSET = 0;
        constexpr   int PG_ARM_ADD_N_EN_1_PG_ARM_ADD_N_EN_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_ARM_DAT_M_EN_1
        constexpr  XDB::REG_ADDR_TYPE PG_ARM_DAT_M_EN_1 = 0x6006e8;
        constexpr   XDB::REG_MASK_TYPE PG_ARM_DAT_M_EN_1_PG_ARM_DAT_M_EN = 0x1;
        constexpr   int PG_ARM_DAT_M_EN_1_PG_ARM_DAT_M_EN_OFFSET = 0;
        constexpr   int PG_ARM_DAT_M_EN_1_PG_ARM_DAT_M_EN_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_ARM_DAT_N_EN_1
        constexpr  XDB::REG_ADDR_TYPE PG_ARM_DAT_N_EN_1 = 0x6006ec;
        constexpr   XDB::REG_MASK_TYPE PG_ARM_DAT_N_EN_1_PG_ARM_DAT_N_EN = 0x1;
        constexpr   int PG_ARM_DAT_N_EN_1_PG_ARM_DAT_N_EN_OFFSET = 0;
        constexpr   int PG_ARM_DAT_N_EN_1_PG_ARM_DAT_N_EN_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_TRIG_LC0_EN_1
        constexpr  XDB::REG_ADDR_TYPE PG_TRIG_LC0_EN_1 = 0x6006f0;
        constexpr   XDB::REG_MASK_TYPE PG_TRIG_LC0_EN_1_PG_TRIG_LC0_EN = 0x1;
        constexpr   int PG_TRIG_LC0_EN_1_PG_TRIG_LC0_EN_OFFSET = 0;
        constexpr   int PG_TRIG_LC0_EN_1_PG_TRIG_LC0_EN_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_TRIG_LC1_EN_1
        constexpr  XDB::REG_ADDR_TYPE PG_TRIG_LC1_EN_1 = 0x6006f4;
        constexpr   XDB::REG_MASK_TYPE PG_TRIG_LC1_EN_1_PG_TRIG_LC1_EN = 0x1;
        constexpr   int PG_TRIG_LC1_EN_1_PG_TRIG_LC1_EN_OFFSET = 0;
        constexpr   int PG_TRIG_LC1_EN_1_PG_TRIG_LC1_EN_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_TRIG_LC2_EN_1
        constexpr  XDB::REG_ADDR_TYPE PG_TRIG_LC2_EN_1 = 0x6006f8;
        constexpr   XDB::REG_MASK_TYPE PG_TRIG_LC2_EN_1_PG_TRIG_LC2_EN = 0x1;
        constexpr   int PG_TRIG_LC2_EN_1_PG_TRIG_LC2_EN_OFFSET = 0;
        constexpr   int PG_TRIG_LC2_EN_1_PG_TRIG_LC2_EN_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_TRIG_LC3_EN_1
        constexpr  XDB::REG_ADDR_TYPE PG_TRIG_LC3_EN_1 = 0x6006fc;
        constexpr   XDB::REG_MASK_TYPE PG_TRIG_LC3_EN_1_PG_TRIG_LC3_EN = 0x1;
        constexpr   int PG_TRIG_LC3_EN_1_PG_TRIG_LC3_EN_OFFSET = 0;
        constexpr   int PG_TRIG_LC3_EN_1_PG_TRIG_LC3_EN_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_TRIG_URAM_EN_1
        constexpr  XDB::REG_ADDR_TYPE PG_TRIG_URAM_EN_1 = 0x600700;
        constexpr   XDB::REG_MASK_TYPE PG_TRIG_URAM_EN_1_PG_TRIG_URAM_EN = 0x1;
        constexpr   int PG_TRIG_URAM_EN_1_PG_TRIG_URAM_EN_OFFSET = 0;
        constexpr   int PG_TRIG_URAM_EN_1_PG_TRIG_URAM_EN_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_TRIG_RPT_EN_1
        constexpr  XDB::REG_ADDR_TYPE PG_TRIG_RPT_EN_1 = 0x600704;
        constexpr   XDB::REG_MASK_TYPE PG_TRIG_RPT_EN_1_PG_TRIG_RPT_EN = 0x1;
        constexpr   int PG_TRIG_RPT_EN_1_PG_TRIG_RPT_EN_OFFSET = 0;
        constexpr   int PG_TRIG_RPT_EN_1_PG_TRIG_RPT_EN_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_TRIG_CYC_EN_1
        constexpr  XDB::REG_ADDR_TYPE PG_TRIG_CYC_EN_1 = 0x600708;
        constexpr   XDB::REG_MASK_TYPE PG_TRIG_CYC_EN_1_PG_TRIG_CYC_EN = 0x1;
        constexpr   int PG_TRIG_CYC_EN_1_PG_TRIG_CYC_EN_OFFSET = 0;
        constexpr   int PG_TRIG_CYC_EN_1_PG_TRIG_CYC_EN_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_TRIG_REF_EN_1
        constexpr  XDB::REG_ADDR_TYPE PG_TRIG_REF_EN_1 = 0x60070c;
        constexpr   XDB::REG_MASK_TYPE PG_TRIG_REF_EN_1_PG_TRIG_REF_EN = 0x1;
        constexpr   int PG_TRIG_REF_EN_1_PG_TRIG_REF_EN_OFFSET = 0;
        constexpr   int PG_TRIG_REF_EN_1_PG_TRIG_REF_EN_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_TRIG_STK_EN_1
        constexpr  XDB::REG_ADDR_TYPE PG_TRIG_STK_EN_1 = 0x600710;
        constexpr   XDB::REG_MASK_TYPE PG_TRIG_STK_EN_1_PG_TRIG_STK_EN = 0x1;
        constexpr   int PG_TRIG_STK_EN_1_PG_TRIG_STK_EN_OFFSET = 0;
        constexpr   int PG_TRIG_STK_EN_1_PG_TRIG_STK_EN_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_TRIG_LVM_ADD_EN_1
        constexpr  XDB::REG_ADDR_TYPE PG_TRIG_LVM_ADD_EN_1 = 0x600714;
        constexpr   XDB::REG_MASK_TYPE PG_TRIG_LVM_ADD_EN_1_PG_TRIG_LVM_ADD_EN = 0x1;
        constexpr   int PG_TRIG_LVM_ADD_EN_1_PG_TRIG_LVM_ADD_EN_OFFSET = 0;
        constexpr   int PG_TRIG_LVM_ADD_EN_1_PG_TRIG_LVM_ADD_EN_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_TRIG_MAT_EN_1
        constexpr  XDB::REG_ADDR_TYPE PG_TRIG_MAT_EN_1 = 0x600718;
        constexpr   XDB::REG_MASK_TYPE PG_TRIG_MAT_EN_1_PG_TRIG_MAT_EN = 0x1;
        constexpr   int PG_TRIG_MAT_EN_1_PG_TRIG_MAT_EN_OFFSET = 0;
        constexpr   int PG_TRIG_MAT_EN_1_PG_TRIG_MAT_EN_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_TRIG_LVM_CYC_EN_1
        constexpr  XDB::REG_ADDR_TYPE PG_TRIG_LVM_CYC_EN_1 = 0x60071c;
        constexpr   XDB::REG_MASK_TYPE PG_TRIG_LVM_CYC_EN_1_PG_TRIG_LVM_CYC_EN = 0x1;
        constexpr   int PG_TRIG_LVM_CYC_EN_1_PG_TRIG_LVM_CYC_EN_OFFSET = 0;
        constexpr   int PG_TRIG_LVM_CYC_EN_1_PG_TRIG_LVM_CYC_EN_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_TRIG_ADD_M_EN_1
        constexpr  XDB::REG_ADDR_TYPE PG_TRIG_ADD_M_EN_1 = 0x600720;
        constexpr   XDB::REG_MASK_TYPE PG_TRIG_ADD_M_EN_1_PG_TRIG_ADD_M_EN = 0x1;
        constexpr   int PG_TRIG_ADD_M_EN_1_PG_TRIG_ADD_M_EN_OFFSET = 0;
        constexpr   int PG_TRIG_ADD_M_EN_1_PG_TRIG_ADD_M_EN_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_TRIG_ADD_N_EN_1
        constexpr  XDB::REG_ADDR_TYPE PG_TRIG_ADD_N_EN_1 = 0x600724;
        constexpr   XDB::REG_MASK_TYPE PG_TRIG_ADD_N_EN_1_PG_TRIG_ADD_N_EN = 0x1;
        constexpr   int PG_TRIG_ADD_N_EN_1_PG_TRIG_ADD_N_EN_OFFSET = 0;
        constexpr   int PG_TRIG_ADD_N_EN_1_PG_TRIG_ADD_N_EN_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_TRIG_DAT_M_EN_1
        constexpr  XDB::REG_ADDR_TYPE PG_TRIG_DAT_M_EN_1 = 0x600728;
        constexpr   XDB::REG_MASK_TYPE PG_TRIG_DAT_M_EN_1_PG_TRIG_DAT_M_EN = 0x1;
        constexpr   int PG_TRIG_DAT_M_EN_1_PG_TRIG_DAT_M_EN_OFFSET = 0;
        constexpr   int PG_TRIG_DAT_M_EN_1_PG_TRIG_DAT_M_EN_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_TRIG_DAT_N_EN_1
        constexpr  XDB::REG_ADDR_TYPE PG_TRIG_DAT_N_EN_1 = 0x60072c;
        constexpr   XDB::REG_MASK_TYPE PG_TRIG_DAT_N_EN_1_PG_TRIG_DAT_N_EN = 0x1;
        constexpr   int PG_TRIG_DAT_N_EN_1_PG_TRIG_DAT_N_EN_OFFSET = 0;
        constexpr   int PG_TRIG_DAT_N_EN_1_PG_TRIG_DAT_N_EN_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_HST_MOD_STV_1
        constexpr  XDB::REG_ADDR_TYPE PG_HST_MOD_STV_1 = 0x600730;
        constexpr   XDB::REG_MASK_TYPE PG_HST_MOD_STV_1_PG_HST_MOD_STV = 0x1;
        constexpr   int PG_HST_MOD_STV_1_PG_HST_MOD_STV_OFFSET = 0;
        constexpr   int PG_HST_MOD_STV_1_PG_HST_MOD_STV_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_HST_MOD_SOF_1
        constexpr  XDB::REG_ADDR_TYPE PG_HST_MOD_SOF_1 = 0x600734;
        constexpr   XDB::REG_MASK_TYPE PG_HST_MOD_SOF_1_PG_HST_MOD_SOF = 0x1;
        constexpr   int PG_HST_MOD_SOF_1_PG_HST_MOD_SOF_OFFSET = 0;
        constexpr   int PG_HST_MOD_SOF_1_PG_HST_MOD_SOF_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_ARM_MOD_1
        constexpr  XDB::REG_ADDR_TYPE PG_ARM_MOD_1 = 0x600738;
        constexpr   XDB::REG_MASK_TYPE PG_ARM_MOD_1_PG_ARM_MOD = 0x1;
        constexpr   int PG_ARM_MOD_1_PG_ARM_MOD_OFFSET = 0;
        constexpr   int PG_ARM_MOD_1_PG_ARM_MOD_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_TRIG_MOD_1
        constexpr  XDB::REG_ADDR_TYPE PG_TRIG_MOD_1 = 0x60073c;
        constexpr   XDB::REG_MASK_TYPE PG_TRIG_MOD_1_PG_TRIG_MOD = 0x1;
        constexpr   int PG_TRIG_MOD_1_PG_TRIG_MOD_OFFSET = 0;
        constexpr   int PG_TRIG_MOD_1_PG_TRIG_MOD_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_HST_STOP_CNTR_1
        constexpr  XDB::REG_ADDR_TYPE PG_HST_STOP_CNTR_1 = 0x600740;
        constexpr   XDB::REG_MASK_TYPE PG_HST_STOP_CNTR_1_PG_HST_STOP_CNTR = 0x3f;
        constexpr   int PG_HST_STOP_CNTR_1_PG_HST_STOP_CNTR_OFFSET = 0;
        constexpr   int PG_HST_STOP_CNTR_1_PG_HST_STOP_CNTR_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_TRIG_SF_EN_1
        constexpr  XDB::REG_ADDR_TYPE PG_TRIG_SF_EN_1 = 0x600744;
        constexpr   XDB::REG_MASK_TYPE PG_TRIG_SF_EN_1_PG_TRIG_SF_EN = 0x1;
        constexpr   int PG_TRIG_SF_EN_1_PG_TRIG_SF_EN_OFFSET = 0;
        constexpr   int PG_TRIG_SF_EN_1_PG_TRIG_SF_EN_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_DBG_CMP_1
        constexpr  XDB::REG_ADDR_TYPE PG_DBG_CMP_1 = 0x600748;
        constexpr   XDB::REG_MASK_TYPE PG_DBG_CMP_1_PG_DBG_CMP = 0xffffffff;
        constexpr   int PG_DBG_CMP_1_PG_DBG_CMP_OFFSET = 0;
        constexpr   int PG_DBG_CMP_1_PG_DBG_CMP_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_DBG_MOD_1
        constexpr  XDB::REG_ADDR_TYPE PG_DBG_MOD_1 = 0x60074c;
        constexpr   XDB::REG_MASK_TYPE PG_DBG_MOD_1_PG_DBG_LC0 = 0x1;
        constexpr   int PG_DBG_MOD_1_PG_DBG_LC0_OFFSET = 0;
        constexpr   int PG_DBG_MOD_1_PG_DBG_LC0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_DBG_MOD_1_PG_DBG_LC1 = 0x2;
        constexpr   int PG_DBG_MOD_1_PG_DBG_LC1_OFFSET = 1;
        constexpr   int PG_DBG_MOD_1_PG_DBG_LC1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_DBG_MOD_1_PG_DBG_LC2 = 0x4;
        constexpr   int PG_DBG_MOD_1_PG_DBG_LC2_OFFSET = 2;
        constexpr   int PG_DBG_MOD_1_PG_DBG_LC2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_DBG_MOD_1_PG_DBG_LC3 = 0x8;
        constexpr   int PG_DBG_MOD_1_PG_DBG_LC3_OFFSET = 3;
        constexpr   int PG_DBG_MOD_1_PG_DBG_LC3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_DBG_MOD_1_PG_DBG_RPT = 0x10;
        constexpr   int PG_DBG_MOD_1_PG_DBG_RPT_OFFSET = 4;
        constexpr   int PG_DBG_MOD_1_PG_DBG_RPT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_DBG_MOD_1_PG_DBG_MAT = 0x20;
        constexpr   int PG_DBG_MOD_1_PG_DBG_MAT_OFFSET = 5;
        constexpr   int PG_DBG_MOD_1_PG_DBG_MAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_DBG_MOD_1_PG_DBG_REF = 0x40;
        constexpr   int PG_DBG_MOD_1_PG_DBG_REF_OFFSET = 6;
        constexpr   int PG_DBG_MOD_1_PG_DBG_REF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_DBG_MOD_1_PG_DBG_LVM_CYC = 0x80;
        constexpr   int PG_DBG_MOD_1_PG_DBG_LVM_CYC_OFFSET = 7;
        constexpr   int PG_DBG_MOD_1_PG_DBG_LVM_CYC_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_DG_MX_COIN_IN_X_M_1
        constexpr  XDB::REG_ADDR_TYPE PG_DG_MX_COIN_IN_X_M_1 = 0x600a00;
        constexpr   XDB::REG_MASK_TYPE PG_DG_MX_COIN_IN_X_M_1_PG_DG_MX_COIN_IN_X_M = 0x3f;
        constexpr   int PG_DG_MX_COIN_IN_X_M_1_PG_DG_MX_COIN_IN_X_M_OFFSET = 0;
        constexpr   int PG_DG_MX_COIN_IN_X_M_1_PG_DG_MX_COIN_IN_X_M_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_DG_MX_COIN_IN_Y_M_1
        constexpr  XDB::REG_ADDR_TYPE PG_DG_MX_COIN_IN_Y_M_1 = 0x600a40;
        constexpr   XDB::REG_MASK_TYPE PG_DG_MX_COIN_IN_Y_M_1_PG_DG_MX_COIN_IN_Y_M = 0x3f;
        constexpr   int PG_DG_MX_COIN_IN_Y_M_1_PG_DG_MX_COIN_IN_Y_M_OFFSET = 0;
        constexpr   int PG_DG_MX_COIN_IN_Y_M_1_PG_DG_MX_COIN_IN_Y_M_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_DG_MX_IN_J_M_1
        constexpr  XDB::REG_ADDR_TYPE PG_DG_MX_IN_J_M_1 = 0x600b00;
        constexpr   XDB::REG_MASK_TYPE PG_DG_MX_IN_J_M_1_PG_DG_MX_IN_J_M = 0x3f;
        constexpr   int PG_DG_MX_IN_J_M_1_PG_DG_MX_IN_J_M_OFFSET = 0;
        constexpr   int PG_DG_MX_IN_J_M_1_PG_DG_MX_IN_J_M_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_DG_MX_IN_K_M_1
        constexpr  XDB::REG_ADDR_TYPE PG_DG_MX_IN_K_M_1 = 0x600c00;
        constexpr   XDB::REG_MASK_TYPE PG_DG_MX_IN_K_M_1_PG_DG_MX_IN_K_M = 0x3f;
        constexpr   int PG_DG_MX_IN_K_M_1_PG_DG_MX_IN_K_M_OFFSET = 0;
        constexpr   int PG_DG_MX_IN_K_M_1_PG_DG_MX_IN_K_M_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_TP_MX_M_1
        constexpr  XDB::REG_ADDR_TYPE PG_TP_MX_M_1 = 0x600d00;
        constexpr   XDB::REG_MASK_TYPE PG_TP_MX_M_1_PG_TP_MX_M = 0x3f;
        constexpr   int PG_TP_MX_M_1_PG_TP_MX_M_OFFSET = 0;
        constexpr   int PG_TP_MX_M_1_PG_TP_MX_M_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_DG_MX_COIN_IN_X_N_1
        constexpr  XDB::REG_ADDR_TYPE PG_DG_MX_COIN_IN_X_N_1 = 0x600d40;
        constexpr   XDB::REG_MASK_TYPE PG_DG_MX_COIN_IN_X_N_1_PG_DG_MX_COIN_IN_X_N = 0x3f;
        constexpr   int PG_DG_MX_COIN_IN_X_N_1_PG_DG_MX_COIN_IN_X_N_OFFSET = 0;
        constexpr   int PG_DG_MX_COIN_IN_X_N_1_PG_DG_MX_COIN_IN_X_N_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_DG_MX_COIN_IN_Y_N_1
        constexpr  XDB::REG_ADDR_TYPE PG_DG_MX_COIN_IN_Y_N_1 = 0x600d80;
        constexpr   XDB::REG_MASK_TYPE PG_DG_MX_COIN_IN_Y_N_1_PG_DG_MX_COIN_IN_Y_N = 0x3f;
        constexpr   int PG_DG_MX_COIN_IN_Y_N_1_PG_DG_MX_COIN_IN_Y_N_OFFSET = 0;
        constexpr   int PG_DG_MX_COIN_IN_Y_N_1_PG_DG_MX_COIN_IN_Y_N_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_DG_MX_IN_J_N_1
        constexpr  XDB::REG_ADDR_TYPE PG_DG_MX_IN_J_N_1 = 0x600e00;
        constexpr   XDB::REG_MASK_TYPE PG_DG_MX_IN_J_N_1_PG_DG_MX_IN_J_N = 0x3f;
        constexpr   int PG_DG_MX_IN_J_N_1_PG_DG_MX_IN_J_N_OFFSET = 0;
        constexpr   int PG_DG_MX_IN_J_N_1_PG_DG_MX_IN_J_N_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_DG_MX_IN_K_N_1
        constexpr  XDB::REG_ADDR_TYPE PG_DG_MX_IN_K_N_1 = 0x601000;
        constexpr   XDB::REG_MASK_TYPE PG_DG_MX_IN_K_N_1_PG_DG_MX_IN_K_N = 0x3f;
        constexpr   int PG_DG_MX_IN_K_N_1_PG_DG_MX_IN_K_N_OFFSET = 0;
        constexpr   int PG_DG_MX_IN_K_N_1_PG_DG_MX_IN_K_N_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_TP_MX_N_1
        constexpr  XDB::REG_ADDR_TYPE PG_TP_MX_N_1 = 0x601200;
        constexpr   XDB::REG_MASK_TYPE PG_TP_MX_N_1_PG_TP_MX_N = 0x3f;
        constexpr   int PG_TP_MX_N_1_PG_TP_MX_N_OFFSET = 0;
        constexpr   int PG_TP_MX_N_1_PG_TP_MX_N_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_DBM_ADD_MX_1
        constexpr  XDB::REG_ADDR_TYPE PG_DBM_ADD_MX_1 = 0x601300;
        constexpr   XDB::REG_MASK_TYPE PG_DBM_ADD_MX_1_PG_DBM_ADD_MX = 0x3f;
        constexpr   int PG_DBM_ADD_MX_1_PG_DBM_ADD_MX_OFFSET = 0;
        constexpr   int PG_DBM_ADD_MX_1_PG_DBM_ADD_MX_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_DBM_ADD_SRC_1
        constexpr  XDB::REG_ADDR_TYPE PG_DBM_ADD_SRC_1 = 0x601400;
        constexpr   XDB::REG_MASK_TYPE PG_DBM_ADD_SRC_1_PG_DBM_ADD_SRC = 0x3;
        constexpr   int PG_DBM_ADD_SRC_1_PG_DBM_ADD_SRC_OFFSET = 0;
        constexpr   int PG_DBM_ADD_SRC_1_PG_DBM_ADD_SRC_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_DBM_ADD_MIN_1
        constexpr  XDB::REG_ADDR_TYPE PG_DBM_ADD_MIN_1 = 0x601404;
        constexpr   XDB::REG_MASK_TYPE PG_DBM_ADD_MIN_1_PG_DBM_ADD_MIN = 0xffffffff;
        constexpr   int PG_DBM_ADD_MIN_1_PG_DBM_ADD_MIN_OFFSET = 0;
        constexpr   int PG_DBM_ADD_MIN_1_PG_DBM_ADD_MIN_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_DBM_ADD_MAX_1
        constexpr  XDB::REG_ADDR_TYPE PG_DBM_ADD_MAX_1 = 0x601408;
        constexpr   XDB::REG_MASK_TYPE PG_DBM_ADD_MAX_1_PG_DBM_ADD_MAX = 0xffffffff;
        constexpr   int PG_DBM_ADD_MAX_1_PG_DBM_ADD_MAX_OFFSET = 0;
        constexpr   int PG_DBM_ADD_MAX_1_PG_DBM_ADD_MAX_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_SCOP_MX_1
        constexpr  XDB::REG_ADDR_TYPE PG_SCOP_MX_1 = 0x60140c;
        constexpr   XDB::REG_MASK_TYPE PG_SCOP_MX_1_PG_SCOP_MX = 0xf;
        constexpr   int PG_SCOP_MX_1_PG_SCOP_MX_OFFSET = 0;
        constexpr   int PG_SCOP_MX_1_PG_SCOP_MX_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::TG_DBG_SW_CFG_1
        constexpr  XDB::REG_ADDR_TYPE TG_DBG_SW_CFG_1 = 0x601410;
        constexpr   XDB::REG_MASK_TYPE TG_DBG_SW_CFG_1_TG_SW_TIM = 0xf;
        constexpr   int TG_DBG_SW_CFG_1_TG_SW_TIM_OFFSET = 0;
        constexpr   int TG_DBG_SW_CFG_1_TG_SW_TIM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_DBG_SW_CFG_1_TG_SW_PW = 0xf0;
        constexpr   int TG_DBG_SW_CFG_1_TG_SW_PW_OFFSET = 4;
        constexpr   int TG_DBG_SW_CFG_1_TG_SW_PW_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_COM_RAM_ADD_CNTR_1
        constexpr  XDB::REG_ADDR_TYPE PG_COM_RAM_ADD_CNTR_1 = 0x601418;
        constexpr   XDB::REG_MASK_TYPE PG_COM_RAM_ADD_CNTR_1_PG_COM_RAM_ADD_CNTR = 0x3ff;
        constexpr   int PG_COM_RAM_ADD_CNTR_1_PG_COM_RAM_ADD_CNTR_OFFSET = 0;
        constexpr   int PG_COM_RAM_ADD_CNTR_1_PG_COM_RAM_ADD_CNTR_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_STAT_1
        constexpr  XDB::REG_ADDR_TYPE PG_STAT_1 = 0x601424;
        constexpr   XDB::REG_MASK_TYPE PG_STAT_1_PG_BUSY = 0x1;
        constexpr   int PG_STAT_1_PG_BUSY_OFFSET = 0;
        constexpr   int PG_STAT_1_PG_BUSY_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_SET_FLG0_1
        constexpr  XDB::REG_ADDR_TYPE PG_SET_FLG0_1 = 0x601428;
        constexpr   XDB::REG_MASK_TYPE PG_SET_FLG0_1_PG_SET_FLG0 = 0xffffffff;
        constexpr   int PG_SET_FLG0_1_PG_SET_FLG0_OFFSET = 0;
        constexpr   int PG_SET_FLG0_1_PG_SET_FLG0_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_SET_FLG1_1
        constexpr  XDB::REG_ADDR_TYPE PG_SET_FLG1_1 = 0x60142c;
        constexpr   XDB::REG_MASK_TYPE PG_SET_FLG1_1_PG_SET_FLG1 = 0xff;
        constexpr   int PG_SET_FLG1_1_PG_SET_FLG1_OFFSET = 0;
        constexpr   int PG_SET_FLG1_1_PG_SET_FLG1_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CLR_FLG0_1
        constexpr  XDB::REG_ADDR_TYPE PG_CLR_FLG0_1 = 0x601430;
        constexpr   XDB::REG_MASK_TYPE PG_CLR_FLG0_1_PG_CLR_FLG0 = 0xffffffff;
        constexpr   int PG_CLR_FLG0_1_PG_CLR_FLG0_OFFSET = 0;
        constexpr   int PG_CLR_FLG0_1_PG_CLR_FLG0_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_CLR_FLG1_1
        constexpr  XDB::REG_ADDR_TYPE PG_CLR_FLG1_1 = 0x601434;
        constexpr   XDB::REG_MASK_TYPE PG_CLR_FLG1_1_PG_CLR_FLG1 = 0xff;
        constexpr   int PG_CLR_FLG1_1_PG_CLR_FLG1_OFFSET = 0;
        constexpr   int PG_CLR_FLG1_1_PG_CLR_FLG1_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_EM_FF_DAT_MX0_1
        constexpr  XDB::REG_ADDR_TYPE PG_EM_FF_DAT_MX0_1 = 0x601490;
        constexpr   XDB::REG_MASK_TYPE PG_EM_FF_DAT_MX0_1_PG_EM_DGM_DBM0_MX0 = 0x3;
        constexpr   int PG_EM_FF_DAT_MX0_1_PG_EM_DGM_DBM0_MX0_OFFSET = 0;
        constexpr   int PG_EM_FF_DAT_MX0_1_PG_EM_DGM_DBM0_MX0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_EM_FF_DAT_MX0_1_PG_EM_DGN_DBM0_MX0 = 0xc;
        constexpr   int PG_EM_FF_DAT_MX0_1_PG_EM_DGN_DBM0_MX0_OFFSET = 2;
        constexpr   int PG_EM_FF_DAT_MX0_1_PG_EM_DGN_DBM0_MX0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_EM_FF_DAT_MX0_1_PG_EM_DGM_DBM1_MX0 = 0x30;
        constexpr   int PG_EM_FF_DAT_MX0_1_PG_EM_DGM_DBM1_MX0_OFFSET = 4;
        constexpr   int PG_EM_FF_DAT_MX0_1_PG_EM_DGM_DBM1_MX0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_EM_FF_DAT_MX0_1_PG_EM_DGN_DBM1_MX0 = 0xc0;
        constexpr   int PG_EM_FF_DAT_MX0_1_PG_EM_DGN_DBM1_MX0_OFFSET = 6;
        constexpr   int PG_EM_FF_DAT_MX0_1_PG_EM_DGN_DBM1_MX0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_EM_FF_DAT_MX0_1_PG_EM_LVM_M_MX0 = 0x300;
        constexpr   int PG_EM_FF_DAT_MX0_1_PG_EM_LVM_M_MX0_OFFSET = 8;
        constexpr   int PG_EM_FF_DAT_MX0_1_PG_EM_LVM_M_MX0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_EM_FF_DAT_MX0_1_PG_EM_LVM_N_MX0 = 0xc00;
        constexpr   int PG_EM_FF_DAT_MX0_1_PG_EM_LVM_N_MX0_OFFSET = 10;
        constexpr   int PG_EM_FF_DAT_MX0_1_PG_EM_LVM_N_MX0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_EM_FF_DAT_MX0_1_PG_EM_LVM_O_MX0 = 0x3000;
        constexpr   int PG_EM_FF_DAT_MX0_1_PG_EM_LVM_O_MX0_OFFSET = 12;
        constexpr   int PG_EM_FF_DAT_MX0_1_PG_EM_LVM_O_MX0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_EM_FF_DAT_MX0_1_PG_EM_LVM_P_MX0 = 0xc000;
        constexpr   int PG_EM_FF_DAT_MX0_1_PG_EM_LVM_P_MX0_OFFSET = 14;
        constexpr   int PG_EM_FF_DAT_MX0_1_PG_EM_LVM_P_MX0_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_EM_FF_DAT_MX1_1
        constexpr  XDB::REG_ADDR_TYPE PG_EM_FF_DAT_MX1_1 = 0x601494;
        constexpr   XDB::REG_MASK_TYPE PG_EM_FF_DAT_MX1_1_PG_EM_DGM_DBM0_MX1 = 0x3;
        constexpr   int PG_EM_FF_DAT_MX1_1_PG_EM_DGM_DBM0_MX1_OFFSET = 0;
        constexpr   int PG_EM_FF_DAT_MX1_1_PG_EM_DGM_DBM0_MX1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_EM_FF_DAT_MX1_1_PG_EM_DGN_DBM0_MX1 = 0xc;
        constexpr   int PG_EM_FF_DAT_MX1_1_PG_EM_DGN_DBM0_MX1_OFFSET = 2;
        constexpr   int PG_EM_FF_DAT_MX1_1_PG_EM_DGN_DBM0_MX1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_EM_FF_DAT_MX1_1_PG_EM_DGM_DBM1_MX1 = 0x30;
        constexpr   int PG_EM_FF_DAT_MX1_1_PG_EM_DGM_DBM1_MX1_OFFSET = 4;
        constexpr   int PG_EM_FF_DAT_MX1_1_PG_EM_DGM_DBM1_MX1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_EM_FF_DAT_MX1_1_PG_EM_DGN_DBM1_MX1 = 0xc0;
        constexpr   int PG_EM_FF_DAT_MX1_1_PG_EM_DGN_DBM1_MX1_OFFSET = 6;
        constexpr   int PG_EM_FF_DAT_MX1_1_PG_EM_DGN_DBM1_MX1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_EM_FF_DAT_MX1_1_PG_EM_LVM_M_MX1 = 0x300;
        constexpr   int PG_EM_FF_DAT_MX1_1_PG_EM_LVM_M_MX1_OFFSET = 8;
        constexpr   int PG_EM_FF_DAT_MX1_1_PG_EM_LVM_M_MX1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_EM_FF_DAT_MX1_1_PG_EM_LVM_N_MX1 = 0xc00;
        constexpr   int PG_EM_FF_DAT_MX1_1_PG_EM_LVM_N_MX1_OFFSET = 10;
        constexpr   int PG_EM_FF_DAT_MX1_1_PG_EM_LVM_N_MX1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_EM_FF_DAT_MX1_1_PG_EM_LVM_O_MX1 = 0x3000;
        constexpr   int PG_EM_FF_DAT_MX1_1_PG_EM_LVM_O_MX1_OFFSET = 12;
        constexpr   int PG_EM_FF_DAT_MX1_1_PG_EM_LVM_O_MX1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_EM_FF_DAT_MX1_1_PG_EM_LVM_P_MX1 = 0xc000;
        constexpr   int PG_EM_FF_DAT_MX1_1_PG_EM_LVM_P_MX1_OFFSET = 14;
        constexpr   int PG_EM_FF_DAT_MX1_1_PG_EM_LVM_P_MX1_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_EM_FF_DAT_MX2_1
        constexpr  XDB::REG_ADDR_TYPE PG_EM_FF_DAT_MX2_1 = 0x601498;
        constexpr   XDB::REG_MASK_TYPE PG_EM_FF_DAT_MX2_1_PG_EM_DGM_DBM0_MX2 = 0x3;
        constexpr   int PG_EM_FF_DAT_MX2_1_PG_EM_DGM_DBM0_MX2_OFFSET = 0;
        constexpr   int PG_EM_FF_DAT_MX2_1_PG_EM_DGM_DBM0_MX2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_EM_FF_DAT_MX2_1_PG_EM_DGN_DBM0_MX2 = 0xc;
        constexpr   int PG_EM_FF_DAT_MX2_1_PG_EM_DGN_DBM0_MX2_OFFSET = 2;
        constexpr   int PG_EM_FF_DAT_MX2_1_PG_EM_DGN_DBM0_MX2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_EM_FF_DAT_MX2_1_PG_EM_DGM_DBM1_MX2 = 0x30;
        constexpr   int PG_EM_FF_DAT_MX2_1_PG_EM_DGM_DBM1_MX2_OFFSET = 4;
        constexpr   int PG_EM_FF_DAT_MX2_1_PG_EM_DGM_DBM1_MX2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_EM_FF_DAT_MX2_1_PG_EM_DGN_DBM1_MX2 = 0xc0;
        constexpr   int PG_EM_FF_DAT_MX2_1_PG_EM_DGN_DBM1_MX2_OFFSET = 6;
        constexpr   int PG_EM_FF_DAT_MX2_1_PG_EM_DGN_DBM1_MX2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_EM_FF_DAT_MX2_1_PG_EM_LVM_M_MX2 = 0x300;
        constexpr   int PG_EM_FF_DAT_MX2_1_PG_EM_LVM_M_MX2_OFFSET = 8;
        constexpr   int PG_EM_FF_DAT_MX2_1_PG_EM_LVM_M_MX2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_EM_FF_DAT_MX2_1_PG_EM_LVM_N_MX2 = 0xc00;
        constexpr   int PG_EM_FF_DAT_MX2_1_PG_EM_LVM_N_MX2_OFFSET = 10;
        constexpr   int PG_EM_FF_DAT_MX2_1_PG_EM_LVM_N_MX2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_EM_FF_DAT_MX2_1_PG_EM_LVM_O_MX2 = 0x3000;
        constexpr   int PG_EM_FF_DAT_MX2_1_PG_EM_LVM_O_MX2_OFFSET = 12;
        constexpr   int PG_EM_FF_DAT_MX2_1_PG_EM_LVM_O_MX2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_EM_FF_DAT_MX2_1_PG_EM_LVM_P_MX2 = 0xc000;
        constexpr   int PG_EM_FF_DAT_MX2_1_PG_EM_LVM_P_MX2_OFFSET = 14;
        constexpr   int PG_EM_FF_DAT_MX2_1_PG_EM_LVM_P_MX2_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_EM_FF_DAT_MX3_1
        constexpr  XDB::REG_ADDR_TYPE PG_EM_FF_DAT_MX3_1 = 0x60149c;
        constexpr   XDB::REG_MASK_TYPE PG_EM_FF_DAT_MX3_1_PG_EM_DGM_DBM0_MX3 = 0x3;
        constexpr   int PG_EM_FF_DAT_MX3_1_PG_EM_DGM_DBM0_MX3_OFFSET = 0;
        constexpr   int PG_EM_FF_DAT_MX3_1_PG_EM_DGM_DBM0_MX3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_EM_FF_DAT_MX3_1_PG_EM_DGN_DBM0_MX3 = 0xc;
        constexpr   int PG_EM_FF_DAT_MX3_1_PG_EM_DGN_DBM0_MX3_OFFSET = 2;
        constexpr   int PG_EM_FF_DAT_MX3_1_PG_EM_DGN_DBM0_MX3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_EM_FF_DAT_MX3_1_PG_EM_DGM_DBM1_MX3 = 0x30;
        constexpr   int PG_EM_FF_DAT_MX3_1_PG_EM_DGM_DBM1_MX3_OFFSET = 4;
        constexpr   int PG_EM_FF_DAT_MX3_1_PG_EM_DGM_DBM1_MX3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_EM_FF_DAT_MX3_1_PG_EM_DGN_DBM1_MX3 = 0xc0;
        constexpr   int PG_EM_FF_DAT_MX3_1_PG_EM_DGN_DBM1_MX3_OFFSET = 6;
        constexpr   int PG_EM_FF_DAT_MX3_1_PG_EM_DGN_DBM1_MX3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_EM_FF_DAT_MX3_1_PG_EM_LVM_M_MX3 = 0x300;
        constexpr   int PG_EM_FF_DAT_MX3_1_PG_EM_LVM_M_MX3_OFFSET = 8;
        constexpr   int PG_EM_FF_DAT_MX3_1_PG_EM_LVM_M_MX3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_EM_FF_DAT_MX3_1_PG_EM_LVM_N_MX3 = 0xc00;
        constexpr   int PG_EM_FF_DAT_MX3_1_PG_EM_LVM_N_MX3_OFFSET = 10;
        constexpr   int PG_EM_FF_DAT_MX3_1_PG_EM_LVM_N_MX3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_EM_FF_DAT_MX3_1_PG_EM_LVM_O_MX3 = 0x3000;
        constexpr   int PG_EM_FF_DAT_MX3_1_PG_EM_LVM_O_MX3_OFFSET = 12;
        constexpr   int PG_EM_FF_DAT_MX3_1_PG_EM_LVM_O_MX3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_EM_FF_DAT_MX3_1_PG_EM_LVM_P_MX3 = 0xc000;
        constexpr   int PG_EM_FF_DAT_MX3_1_PG_EM_LVM_P_MX3_OFFSET = 14;
        constexpr   int PG_EM_FF_DAT_MX3_1_PG_EM_LVM_P_MX3_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_EM_FF_ES_MX0_1
        constexpr  XDB::REG_ADDR_TYPE PG_EM_FF_ES_MX0_1 = 0x6014a0;
        constexpr   XDB::REG_MASK_TYPE PG_EM_FF_ES_MX0_1_PG_EM_FF_ES_MX0 = 0x1;
        constexpr   int PG_EM_FF_ES_MX0_1_PG_EM_FF_ES_MX0_OFFSET = 0;
        constexpr   int PG_EM_FF_ES_MX0_1_PG_EM_FF_ES_MX0_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_EM_FF_ES_MX1_1
        constexpr  XDB::REG_ADDR_TYPE PG_EM_FF_ES_MX1_1 = 0x6014a4;
        constexpr   XDB::REG_MASK_TYPE PG_EM_FF_ES_MX1_1_PG_EM_FF_ES_MX1 = 0x1;
        constexpr   int PG_EM_FF_ES_MX1_1_PG_EM_FF_ES_MX1_OFFSET = 0;
        constexpr   int PG_EM_FF_ES_MX1_1_PG_EM_FF_ES_MX1_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_EM_FF_ES_MX2_1
        constexpr  XDB::REG_ADDR_TYPE PG_EM_FF_ES_MX2_1 = 0x6014a8;
        constexpr   XDB::REG_MASK_TYPE PG_EM_FF_ES_MX2_1_PG_EM_FF_ES_MX2 = 0x1;
        constexpr   int PG_EM_FF_ES_MX2_1_PG_EM_FF_ES_MX2_OFFSET = 0;
        constexpr   int PG_EM_FF_ES_MX2_1_PG_EM_FF_ES_MX2_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_EM_FF_ES_MX3_1
        constexpr  XDB::REG_ADDR_TYPE PG_EM_FF_ES_MX3_1 = 0x6014ac;
        constexpr   XDB::REG_MASK_TYPE PG_EM_FF_ES_MX3_1_PG_EM_FF_ES_MX3 = 0x1;
        constexpr   int PG_EM_FF_ES_MX3_1_PG_EM_FF_ES_MX3_OFFSET = 0;
        constexpr   int PG_EM_FF_ES_MX3_1_PG_EM_FF_ES_MX3_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_EM0_MAIN_DAT_MOD_1
        constexpr  XDB::REG_ADDR_TYPE PG_EM0_MAIN_DAT_MOD_1 = 0x601480;
        constexpr   XDB::REG_MASK_TYPE PG_EM0_MAIN_DAT_MOD_1_PG_EM0_MAIN_DAT_MOD = 0x7;
        constexpr   int PG_EM0_MAIN_DAT_MOD_1_PG_EM0_MAIN_DAT_MOD_OFFSET = 0;
        constexpr   int PG_EM0_MAIN_DAT_MOD_1_PG_EM0_MAIN_DAT_MOD_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_EM0_ALT_DAT_MOD_1
        constexpr  XDB::REG_ADDR_TYPE PG_EM0_ALT_DAT_MOD_1 = 0x601484;
        constexpr   XDB::REG_MASK_TYPE PG_EM0_ALT_DAT_MOD_1_PG_EM0_ALT_DAT_MOD = 0x7;
        constexpr   int PG_EM0_ALT_DAT_MOD_1_PG_EM0_ALT_DAT_MOD_OFFSET = 0;
        constexpr   int PG_EM0_ALT_DAT_MOD_1_PG_EM0_ALT_DAT_MOD_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_EM1_MAIN_DAT_MOD_1
        constexpr  XDB::REG_ADDR_TYPE PG_EM1_MAIN_DAT_MOD_1 = 0x601488;
        constexpr   XDB::REG_MASK_TYPE PG_EM1_MAIN_DAT_MOD_1_PG_EM1_MAIN_DAT_MOD = 0x7;
        constexpr   int PG_EM1_MAIN_DAT_MOD_1_PG_EM1_MAIN_DAT_MOD_OFFSET = 0;
        constexpr   int PG_EM1_MAIN_DAT_MOD_1_PG_EM1_MAIN_DAT_MOD_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_EM1_ALT_DAT_MOD_1
        constexpr  XDB::REG_ADDR_TYPE PG_EM1_ALT_DAT_MOD_1 = 0x60148c;
        constexpr   XDB::REG_MASK_TYPE PG_EM1_ALT_DAT_MOD_1_PG_EM1_ALT_DAT_MOD = 0x7;
        constexpr   int PG_EM1_ALT_DAT_MOD_1_PG_EM1_ALT_DAT_MOD_OFFSET = 0;
        constexpr   int PG_EM1_ALT_DAT_MOD_1_PG_EM1_ALT_DAT_MOD_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_EM_MAIN_ADD_MOD_1
        constexpr  XDB::REG_ADDR_TYPE PG_EM_MAIN_ADD_MOD_1 = 0x6014b8;
        constexpr   XDB::REG_MASK_TYPE PG_EM_MAIN_ADD_MOD_1_PG_EM_MAIN_ADD_MOD = 0x7;
        constexpr   int PG_EM_MAIN_ADD_MOD_1_PG_EM_MAIN_ADD_MOD_OFFSET = 0;
        constexpr   int PG_EM_MAIN_ADD_MOD_1_PG_EM_MAIN_ADD_MOD_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_EM_ALT_ADD_MOD_1
        constexpr  XDB::REG_ADDR_TYPE PG_EM_ALT_ADD_MOD_1 = 0x6014bc;
        constexpr   XDB::REG_MASK_TYPE PG_EM_ALT_ADD_MOD_1_PG_EM_ALT_ADD_MOD = 0x7;
        constexpr   int PG_EM_ALT_ADD_MOD_1_PG_EM_ALT_ADD_MOD_OFFSET = 0;
        constexpr   int PG_EM_ALT_ADD_MOD_1_PG_EM_ALT_ADD_MOD_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::TG_OUT_MX_A_1
        constexpr  XDB::REG_ADDR_TYPE TG_OUT_MX_A_1 = 0x6014c0;
        constexpr   XDB::REG_MASK_TYPE TG_OUT_MX_A_1_TG_OUT_MX_A = 0x7;
        constexpr   int TG_OUT_MX_A_1_TG_OUT_MX_A_OFFSET = 0;
        constexpr   int TG_OUT_MX_A_1_TG_OUT_MX_A_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::TG_OUT_MX_B_1
        constexpr  XDB::REG_ADDR_TYPE TG_OUT_MX_B_1 = 0x6014c4;
        constexpr   XDB::REG_MASK_TYPE TG_OUT_MX_B_1_TG_OUT_MX_B = 0x7;
        constexpr   int TG_OUT_MX_B_1_TG_OUT_MX_B_OFFSET = 0;
        constexpr   int TG_OUT_MX_B_1_TG_OUT_MX_B_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::TG_OUT_MX_C_1
        constexpr  XDB::REG_ADDR_TYPE TG_OUT_MX_C_1 = 0x6014c8;
        constexpr   XDB::REG_MASK_TYPE TG_OUT_MX_C_1_TG_OUT_MX_C = 0x7;
        constexpr   int TG_OUT_MX_C_1_TG_OUT_MX_C_OFFSET = 0;
        constexpr   int TG_OUT_MX_C_1_TG_OUT_MX_C_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::TG_OUT_MX_D_1
        constexpr  XDB::REG_ADDR_TYPE TG_OUT_MX_D_1 = 0x6014cc;
        constexpr   XDB::REG_MASK_TYPE TG_OUT_MX_D_1_TG_OUT_MX_D = 0x7;
        constexpr   int TG_OUT_MX_D_1_TG_OUT_MX_D_OFFSET = 0;
        constexpr   int TG_OUT_MX_D_1_TG_OUT_MX_D_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_TP_SW_M_1
        constexpr  XDB::REG_ADDR_TYPE PG_TP_SW_M_1 = 0x6014dc;
        constexpr   XDB::REG_MASK_TYPE PG_TP_SW_M_1_PG_TP_SW_M = 0x1;
        constexpr   int PG_TP_SW_M_1_PG_TP_SW_M_OFFSET = 0;
        constexpr   int PG_TP_SW_M_1_PG_TP_SW_M_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_TP_SW_O_1
        constexpr  XDB::REG_ADDR_TYPE PG_TP_SW_O_1 = 0x6014e0;
        constexpr   XDB::REG_MASK_TYPE PG_TP_SW_O_1_PG_TP_SW_O = 0x1;
        constexpr   int PG_TP_SW_O_1_PG_TP_SW_O_OFFSET = 0;
        constexpr   int PG_TP_SW_O_1_PG_TP_SW_O_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_TP_SW_N_1
        constexpr  XDB::REG_ADDR_TYPE PG_TP_SW_N_1 = 0x6014e4;
        constexpr   XDB::REG_MASK_TYPE PG_TP_SW_N_1_PG_TP_SW_N = 0x1;
        constexpr   int PG_TP_SW_N_1_PG_TP_SW_N_OFFSET = 0;
        constexpr   int PG_TP_SW_N_1_PG_TP_SW_N_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_TP_SW_P_1
        constexpr  XDB::REG_ADDR_TYPE PG_TP_SW_P_1 = 0x6014e8;
        constexpr   XDB::REG_MASK_TYPE PG_TP_SW_P_1_PG_TP_SW_P = 0x1;
        constexpr   int PG_TP_SW_P_1_PG_TP_SW_P_OFFSET = 0;
        constexpr   int PG_TP_SW_P_1_PG_TP_SW_P_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_DEL_MX_1
        constexpr  XDB::REG_ADDR_TYPE PG_DEL_MX_1 = 0x6014ec;
        constexpr   XDB::REG_MASK_TYPE PG_DEL_MX_1_PG_DEL_MX = 0xf;
        constexpr   int PG_DEL_MX_1_PG_DEL_MX_OFFSET = 0;
        constexpr   int PG_DEL_MX_1_PG_DEL_MX_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_ECR_ADD_SRC_1
        constexpr  XDB::REG_ADDR_TYPE PG_ECR_ADD_SRC_1 = 0x6014f8;
        constexpr   XDB::REG_MASK_TYPE PG_ECR_ADD_SRC_1_PG_ECR_ADD_SRC = 0x1;
        constexpr   int PG_ECR_ADD_SRC_1_PG_ECR_ADD_SRC_OFFSET = 0;
        constexpr   int PG_ECR_ADD_SRC_1_PG_ECR_ADD_SRC_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_ECR_ADD_FF_1
        constexpr  XDB::REG_ADDR_TYPE PG_ECR_ADD_FF_1 = 0x601c00;
        constexpr   XDB::REG_MASK_TYPE PG_ECR_ADD_FF_1_PG_ECR_ADD_FF = 0xffffffff;
        constexpr   int PG_ECR_ADD_FF_1_PG_ECR_ADD_FF_OFFSET = 0;
        constexpr   int PG_ECR_ADD_FF_1_PG_ECR_ADD_FF_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_MAT_FF_EARLY_1
        constexpr  XDB::REG_ADDR_TYPE PG_MAT_FF_EARLY_1 = 0x618400;
        constexpr   XDB::REG_MASK_TYPE PG_MAT_FF_EARLY_1_PG_MAT_FF_EARLY = 0xffff;
        constexpr   int PG_MAT_FF_EARLY_1_PG_MAT_FF_EARLY_OFFSET = 0;
        constexpr   int PG_MAT_FF_EARLY_1_PG_MAT_FF_EARLY_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_MAT_FF_LATE_1
        constexpr  XDB::REG_ADDR_TYPE PG_MAT_FF_LATE_1 = 0x618480;
        constexpr   XDB::REG_MASK_TYPE PG_MAT_FF_LATE_1_PG_MAT_FF_LATE = 0xffff;
        constexpr   int PG_MAT_FF_LATE_1_PG_MAT_FF_LATE_OFFSET = 0;
        constexpr   int PG_MAT_FF_LATE_1_PG_MAT_FF_LATE_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_EM0_DB_FF_A_1
        constexpr  XDB::REG_ADDR_TYPE PG_EM0_DB_FF_A_1 = 0x618800;
        constexpr   XDB::REG_MASK_TYPE PG_EM0_DB_FF_A_1_PG_EM0_DB_FF_A = 0xffffffff;
        constexpr   int PG_EM0_DB_FF_A_1_PG_EM0_DB_FF_A_OFFSET = 0;
        constexpr   int PG_EM0_DB_FF_A_1_PG_EM0_DB_FF_A_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_EM0_DB_FF_AM_1
        constexpr  XDB::REG_ADDR_TYPE PG_EM0_DB_FF_AM_1 = 0x618840;
        constexpr   XDB::REG_MASK_TYPE PG_EM0_DB_FF_AM_1_PG_EM0_DB_FF_AM = 0xffff;
        constexpr   int PG_EM0_DB_FF_AM_1_PG_EM0_DB_FF_AM_OFFSET = 0;
        constexpr   int PG_EM0_DB_FF_AM_1_PG_EM0_DB_FF_AM_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_EM0_DB_FF_B_1
        constexpr  XDB::REG_ADDR_TYPE PG_EM0_DB_FF_B_1 = 0x618880;
        constexpr   XDB::REG_MASK_TYPE PG_EM0_DB_FF_B_1_PG_EM0_DB_FF_B = 0xffffffff;
        constexpr   int PG_EM0_DB_FF_B_1_PG_EM0_DB_FF_B_OFFSET = 0;
        constexpr   int PG_EM0_DB_FF_B_1_PG_EM0_DB_FF_B_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_EM0_DB_FF_BM_1
        constexpr  XDB::REG_ADDR_TYPE PG_EM0_DB_FF_BM_1 = 0x6188c0;
        constexpr   XDB::REG_MASK_TYPE PG_EM0_DB_FF_BM_1_PG_EM0_DB_FF_BM = 0xffff;
        constexpr   int PG_EM0_DB_FF_BM_1_PG_EM0_DB_FF_BM_OFFSET = 0;
        constexpr   int PG_EM0_DB_FF_BM_1_PG_EM0_DB_FF_BM_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_EM1_DB_FF_C_1
        constexpr  XDB::REG_ADDR_TYPE PG_EM1_DB_FF_C_1 = 0x618900;
        constexpr   XDB::REG_MASK_TYPE PG_EM1_DB_FF_C_1_PG_EM1_DB_FF_C = 0xffffffff;
        constexpr   int PG_EM1_DB_FF_C_1_PG_EM1_DB_FF_C_OFFSET = 0;
        constexpr   int PG_EM1_DB_FF_C_1_PG_EM1_DB_FF_C_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_EM1_DB_FF_CM_1
        constexpr  XDB::REG_ADDR_TYPE PG_EM1_DB_FF_CM_1 = 0x618940;
        constexpr   XDB::REG_MASK_TYPE PG_EM1_DB_FF_CM_1_PG_EM1_DB_FF_CM = 0xffff;
        constexpr   int PG_EM1_DB_FF_CM_1_PG_EM1_DB_FF_CM_OFFSET = 0;
        constexpr   int PG_EM1_DB_FF_CM_1_PG_EM1_DB_FF_CM_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_EM1_DB_FF_D_1
        constexpr  XDB::REG_ADDR_TYPE PG_EM1_DB_FF_D_1 = 0x618980;
        constexpr   XDB::REG_MASK_TYPE PG_EM1_DB_FF_D_1_PG_EM1_DB_FF_D = 0xffffffff;
        constexpr   int PG_EM1_DB_FF_D_1_PG_EM1_DB_FF_D_OFFSET = 0;
        constexpr   int PG_EM1_DB_FF_D_1_PG_EM1_DB_FF_D_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_EM1_DB_FF_DM_1
        constexpr  XDB::REG_ADDR_TYPE PG_EM1_DB_FF_DM_1 = 0x6189c0;
        constexpr   XDB::REG_MASK_TYPE PG_EM1_DB_FF_DM_1_PG_EM1_DB_FF_DM = 0xffff;
        constexpr   int PG_EM1_DB_FF_DM_1_PG_EM1_DB_FF_DM_OFFSET = 0;
        constexpr   int PG_EM1_DB_FF_DM_1_PG_EM1_DB_FF_DM_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_EM0_DB_FF_ES_1
        constexpr  XDB::REG_ADDR_TYPE PG_EM0_DB_FF_ES_1 = 0x618a00;
        constexpr   XDB::REG_MASK_TYPE PG_EM0_DB_FF_ES_1_PG_EM0_TS = 0xff;
        constexpr   int PG_EM0_DB_FF_ES_1_PG_EM0_TS_OFFSET = 0;
        constexpr   int PG_EM0_DB_FF_ES_1_PG_EM0_TS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_EM0_DB_FF_ES_1_PG_EM0_FS = 0xff00;
        constexpr   int PG_EM0_DB_FF_ES_1_PG_EM0_FS_OFFSET = 8;
        constexpr   int PG_EM0_DB_FF_ES_1_PG_EM0_FS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_EM0_DB_FF_ES_1_PG_EM0_STV = 0x10000;
        constexpr   int PG_EM0_DB_FF_ES_1_PG_EM0_STV_OFFSET = 16;
        constexpr   int PG_EM0_DB_FF_ES_1_PG_EM0_STV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_EM0_DB_FF_ES_1_PG_EM0_IGNF = 0x20000;
        constexpr   int PG_EM0_DB_FF_ES_1_PG_EM0_IGNF_OFFSET = 17;
        constexpr   int PG_EM0_DB_FF_ES_1_PG_EM0_IGNF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_EM0_DB_FF_ES_1_PG_EM0_SCOP = 0x40000;
        constexpr   int PG_EM0_DB_FF_ES_1_PG_EM0_SCOP_OFFSET = 18;
        constexpr   int PG_EM0_DB_FF_ES_1_PG_EM0_SCOP_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_EM1_DB_FF_ES_1
        constexpr  XDB::REG_ADDR_TYPE PG_EM1_DB_FF_ES_1 = 0x618a40;
        constexpr   XDB::REG_MASK_TYPE PG_EM1_DB_FF_ES_1_PG_EM1_TS = 0xff;
        constexpr   int PG_EM1_DB_FF_ES_1_PG_EM1_TS_OFFSET = 0;
        constexpr   int PG_EM1_DB_FF_ES_1_PG_EM1_TS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_EM1_DB_FF_ES_1_PG_EM1_FS = 0xff00;
        constexpr   int PG_EM1_DB_FF_ES_1_PG_EM1_FS_OFFSET = 8;
        constexpr   int PG_EM1_DB_FF_ES_1_PG_EM1_FS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_EM1_DB_FF_ES_1_PG_EM1_STV = 0x10000;
        constexpr   int PG_EM1_DB_FF_ES_1_PG_EM1_STV_OFFSET = 16;
        constexpr   int PG_EM1_DB_FF_ES_1_PG_EM1_STV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_EM1_DB_FF_ES_1_PG_EM1_IGNF = 0x20000;
        constexpr   int PG_EM1_DB_FF_ES_1_PG_EM1_IGNF_OFFSET = 17;
        constexpr   int PG_EM1_DB_FF_ES_1_PG_EM1_IGNF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_EM1_DB_FF_ES_1_PG_EM1_SCOP = 0x40000;
        constexpr   int PG_EM1_DB_FF_ES_1_PG_EM1_SCOP_OFFSET = 18;
        constexpr   int PG_EM1_DB_FF_ES_1_PG_EM1_SCOP_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_STOP_COND_1
        constexpr  XDB::REG_ADDR_TYPE PG_STOP_COND_1 = 0x6014d0;
        constexpr   XDB::REG_MASK_TYPE PG_STOP_COND_1_PG_STOP_URAM = 0x1;
        constexpr   int PG_STOP_COND_1_PG_STOP_URAM_OFFSET = 0;
        constexpr   int PG_STOP_COND_1_PG_STOP_URAM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_STOP_COND_1_PG_STOP_BRA = 0x2;
        constexpr   int PG_STOP_COND_1_PG_STOP_BRA_OFFSET = 1;
        constexpr   int PG_STOP_COND_1_PG_STOP_BRA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_STOP_COND_1_PG_STOP_NO_BRA = 0x4;
        constexpr   int PG_STOP_COND_1_PG_STOP_NO_BRA_OFFSET = 2;
        constexpr   int PG_STOP_COND_1_PG_STOP_NO_BRA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_STOP_COND_1_PG_STOP_CYC = 0x8;
        constexpr   int PG_STOP_COND_1_PG_STOP_CYC_OFFSET = 3;
        constexpr   int PG_STOP_COND_1_PG_STOP_CYC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_STOP_COND_1_PG_STOP_FAIL = 0x10;
        constexpr   int PG_STOP_COND_1_PG_STOP_FAIL_OFFSET = 4;
        constexpr   int PG_STOP_COND_1_PG_STOP_FAIL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_STOP_COND_1_PG_STOP_MAT = 0x20;
        constexpr   int PG_STOP_COND_1_PG_STOP_MAT_OFFSET = 5;
        constexpr   int PG_STOP_COND_1_PG_STOP_MAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_STOP_COND_1_PG_STOP_MD = 0x40;
        constexpr   int PG_STOP_COND_1_PG_STOP_MD_OFFSET = 6;
        constexpr   int PG_STOP_COND_1_PG_STOP_MD_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_BRA_COND0_1
        constexpr  XDB::REG_ADDR_TYPE PG_BRA_COND0_1 = 0x6014d4;
        constexpr   XDB::REG_MASK_TYPE PG_BRA_COND0_1_PG_BRA_SF = 0x1;
        constexpr   int PG_BRA_COND0_1_PG_BRA_SF_OFFSET = 0;
        constexpr   int PG_BRA_COND0_1_PG_BRA_SF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_BRA_COND0_1_PG_BRA_PF = 0x2;
        constexpr   int PG_BRA_COND0_1_PG_BRA_PF_OFFSET = 1;
        constexpr   int PG_BRA_COND0_1_PG_BRA_PF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_BRA_COND0_1_PG_BRA_LC0 = 0x4;
        constexpr   int PG_BRA_COND0_1_PG_BRA_LC0_OFFSET = 2;
        constexpr   int PG_BRA_COND0_1_PG_BRA_LC0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_BRA_COND0_1_PG_BRA_LC1 = 0x8;
        constexpr   int PG_BRA_COND0_1_PG_BRA_LC1_OFFSET = 3;
        constexpr   int PG_BRA_COND0_1_PG_BRA_LC1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_BRA_COND0_1_PG_BRA_LC2 = 0x10;
        constexpr   int PG_BRA_COND0_1_PG_BRA_LC2_OFFSET = 4;
        constexpr   int PG_BRA_COND0_1_PG_BRA_LC2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_BRA_COND0_1_PG_BRA_LC3 = 0x20;
        constexpr   int PG_BRA_COND0_1_PG_BRA_LC3_OFFSET = 5;
        constexpr   int PG_BRA_COND0_1_PG_BRA_LC3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_BRA_COND0_1_PG_BRA_CG = 0x40;
        constexpr   int PG_BRA_COND0_1_PG_BRA_CG_OFFSET = 6;
        constexpr   int PG_BRA_COND0_1_PG_BRA_CG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_BRA_COND0_1_PG_BRA_FLG = 0x80;
        constexpr   int PG_BRA_COND0_1_PG_BRA_FLG_OFFSET = 7;
        constexpr   int PG_BRA_COND0_1_PG_BRA_FLG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_BRA_COND0_1_PG_BRA_LVM = 0x100;
        constexpr   int PG_BRA_COND0_1_PG_BRA_LVM_OFFSET = 8;
        constexpr   int PG_BRA_COND0_1_PG_BRA_LVM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_BRA_COND0_1_PG_BRA_MAT = 0x200;
        constexpr   int PG_BRA_COND0_1_PG_BRA_MAT_OFFSET = 9;
        constexpr   int PG_BRA_COND0_1_PG_BRA_MAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_BRA_COND0_1_PG_BRA_ANC_BZ = 0x400;
        constexpr   int PG_BRA_COND0_1_PG_BRA_ANC_BZ_OFFSET = 10;
        constexpr   int PG_BRA_COND0_1_PG_BRA_ANC_BZ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_BRA_COND0_1_PG_BRA_DRAM_BZ = 0x800;
        constexpr   int PG_BRA_COND0_1_PG_BRA_DRAM_BZ_OFFSET = 11;
        constexpr   int PG_BRA_COND0_1_PG_BRA_DRAM_BZ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_BRA_COND0_1_PG_BRA_EM0_ECR = 0x1000;
        constexpr   int PG_BRA_COND0_1_PG_BRA_EM0_ECR_OFFSET = 12;
        constexpr   int PG_BRA_COND0_1_PG_BRA_EM0_ECR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_BRA_COND0_1_PG_BRA_EM1_ECR = 0x2000;
        constexpr   int PG_BRA_COND0_1_PG_BRA_EM1_ECR_OFFSET = 13;
        constexpr   int PG_BRA_COND0_1_PG_BRA_EM1_ECR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_BRA_COND0_1_PG_BRA_BLK0 = 0x4000;
        constexpr   int PG_BRA_COND0_1_PG_BRA_BLK0_OFFSET = 14;
        constexpr   int PG_BRA_COND0_1_PG_BRA_BLK0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_BRA_COND0_1_PG_BRA_BLK1 = 0x8000;
        constexpr   int PG_BRA_COND0_1_PG_BRA_BLK1_OFFSET = 15;
        constexpr   int PG_BRA_COND0_1_PG_BRA_BLK1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_BRA_COND0_1_PG_BRA_NO_SF = 0x10000;
        constexpr   int PG_BRA_COND0_1_PG_BRA_NO_SF_OFFSET = 16;
        constexpr   int PG_BRA_COND0_1_PG_BRA_NO_SF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_BRA_COND0_1_PG_BRA_NO_PF = 0x20000;
        constexpr   int PG_BRA_COND0_1_PG_BRA_NO_PF_OFFSET = 17;
        constexpr   int PG_BRA_COND0_1_PG_BRA_NO_PF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_BRA_COND0_1_PG_BRA_NO_LC0 = 0x40000;
        constexpr   int PG_BRA_COND0_1_PG_BRA_NO_LC0_OFFSET = 18;
        constexpr   int PG_BRA_COND0_1_PG_BRA_NO_LC0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_BRA_COND0_1_PG_BRA_NO_LC1 = 0x80000;
        constexpr   int PG_BRA_COND0_1_PG_BRA_NO_LC1_OFFSET = 19;
        constexpr   int PG_BRA_COND0_1_PG_BRA_NO_LC1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_BRA_COND0_1_PG_BRA_NO_LC2 = 0x100000;
        constexpr   int PG_BRA_COND0_1_PG_BRA_NO_LC2_OFFSET = 20;
        constexpr   int PG_BRA_COND0_1_PG_BRA_NO_LC2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_BRA_COND0_1_PG_BRA_NO_LC3 = 0x200000;
        constexpr   int PG_BRA_COND0_1_PG_BRA_NO_LC3_OFFSET = 21;
        constexpr   int PG_BRA_COND0_1_PG_BRA_NO_LC3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_BRA_COND0_1_PG_BRA_NO_CG = 0x400000;
        constexpr   int PG_BRA_COND0_1_PG_BRA_NO_CG_OFFSET = 22;
        constexpr   int PG_BRA_COND0_1_PG_BRA_NO_CG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_BRA_COND0_1_PG_BRA_NO_FLG = 0x800000;
        constexpr   int PG_BRA_COND0_1_PG_BRA_NO_FLG_OFFSET = 23;
        constexpr   int PG_BRA_COND0_1_PG_BRA_NO_FLG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_BRA_COND0_1_PG_BRA_NO_LVM = 0x1000000;
        constexpr   int PG_BRA_COND0_1_PG_BRA_NO_LVM_OFFSET = 24;
        constexpr   int PG_BRA_COND0_1_PG_BRA_NO_LVM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_BRA_COND0_1_PG_BRA_NO_MAT = 0x2000000;
        constexpr   int PG_BRA_COND0_1_PG_BRA_NO_MAT_OFFSET = 25;
        constexpr   int PG_BRA_COND0_1_PG_BRA_NO_MAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_BRA_COND0_1_PG_BRA_NO_ANC_BZ = 0x4000000;
        constexpr   int PG_BRA_COND0_1_PG_BRA_NO_ANC_BZ_OFFSET = 26;
        constexpr   int PG_BRA_COND0_1_PG_BRA_NO_ANC_BZ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_BRA_COND0_1_PG_BRA_NO_DRAM_BZ = 0x8000000;
        constexpr   int PG_BRA_COND0_1_PG_BRA_NO_DRAM_BZ_OFFSET = 27;
        constexpr   int PG_BRA_COND0_1_PG_BRA_NO_DRAM_BZ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_BRA_COND0_1_PG_BRA_NO_EM0_ECR = 0x10000000;
        constexpr   int PG_BRA_COND0_1_PG_BRA_NO_EM0_ECR_OFFSET = 28;
        constexpr   int PG_BRA_COND0_1_PG_BRA_NO_EM0_ECR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_BRA_COND0_1_PG_BRA_NO_EM1_ECR = 0x20000000;
        constexpr   int PG_BRA_COND0_1_PG_BRA_NO_EM1_ECR_OFFSET = 29;
        constexpr   int PG_BRA_COND0_1_PG_BRA_NO_EM1_ECR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_BRA_COND0_1_PG_BRA_NO_BLK0 = 0x40000000;
        constexpr   int PG_BRA_COND0_1_PG_BRA_NO_BLK0_OFFSET = 30;
        constexpr   int PG_BRA_COND0_1_PG_BRA_NO_BLK0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_BRA_COND0_1_PG_BRA_NO_BLK1 = 0x80000000;
        constexpr   int PG_BRA_COND0_1_PG_BRA_NO_BLK1_OFFSET = 31;
        constexpr   int PG_BRA_COND0_1_PG_BRA_NO_BLK1_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_BRA_COND1_1
        constexpr  XDB::REG_ADDR_TYPE PG_BRA_COND1_1 = 0x61c03c;
        constexpr   XDB::REG_MASK_TYPE PG_BRA_COND1_1_PG_BRA_MDF = 0x1;
        constexpr   int PG_BRA_COND1_1_PG_BRA_MDF_OFFSET = 0;
        constexpr   int PG_BRA_COND1_1_PG_BRA_MDF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_BRA_COND1_1_PG_BRA_NO_MDF = 0x2;
        constexpr   int PG_BRA_COND1_1_PG_BRA_NO_MDF_OFFSET = 1;
        constexpr   int PG_BRA_COND1_1_PG_BRA_NO_MDF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_BRA_COND1_1_PG_BRA_INV = 0x4;
        constexpr   int PG_BRA_COND1_1_PG_BRA_INV_OFFSET = 2;
        constexpr   int PG_BRA_COND1_1_PG_BRA_INV_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_ECR_ADD_MX_1
        constexpr  XDB::REG_ADDR_TYPE PG_ECR_ADD_MX_1 = 0x601500;
        constexpr   XDB::REG_MASK_TYPE PG_ECR_ADD_MX_1_PG_ECR_ADD_MX = 0x3f;
        constexpr   int PG_ECR_ADD_MX_1_PG_ECR_ADD_MX_OFFSET = 0;
        constexpr   int PG_ECR_ADD_MX_1_PG_ECR_ADD_MX_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_SCR_RAM_MA_1
        constexpr  XDB::REG_ADDR_TYPE PG_SCR_RAM_MA_1 = 0x604000;
        constexpr   XDB::REG_MASK_TYPE PG_SCR_RAM_MA_1_PG_SCR_RAM_MA = 0x3ff;
        constexpr   int PG_SCR_RAM_MA_1_PG_SCR_RAM_MA_OFFSET = 0;
        constexpr   int PG_SCR_RAM_MA_1_PG_SCR_RAM_MA_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_SCR_RAM_MB_1
        constexpr  XDB::REG_ADDR_TYPE PG_SCR_RAM_MB_1 = 0x605000;
        constexpr   XDB::REG_MASK_TYPE PG_SCR_RAM_MB_1_PG_SCR_RAM_MB = 0x3ff;
        constexpr   int PG_SCR_RAM_MB_1_PG_SCR_RAM_MB_OFFSET = 0;
        constexpr   int PG_SCR_RAM_MB_1_PG_SCR_RAM_MB_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_SCR_RAM_MC_1
        constexpr  XDB::REG_ADDR_TYPE PG_SCR_RAM_MC_1 = 0x606000;
        constexpr   XDB::REG_MASK_TYPE PG_SCR_RAM_MC_1_PG_SCR_RAM_MC = 0x3ff;
        constexpr   int PG_SCR_RAM_MC_1_PG_SCR_RAM_MC_OFFSET = 0;
        constexpr   int PG_SCR_RAM_MC_1_PG_SCR_RAM_MC_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_SCR_RAM_NA_1
        constexpr  XDB::REG_ADDR_TYPE PG_SCR_RAM_NA_1 = 0x607000;
        constexpr   XDB::REG_MASK_TYPE PG_SCR_RAM_NA_1_PG_SCR_RAM_NA = 0x3ff;
        constexpr   int PG_SCR_RAM_NA_1_PG_SCR_RAM_NA_OFFSET = 0;
        constexpr   int PG_SCR_RAM_NA_1_PG_SCR_RAM_NA_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_SCR_RAM_NB_1
        constexpr  XDB::REG_ADDR_TYPE PG_SCR_RAM_NB_1 = 0x608000;
        constexpr   XDB::REG_MASK_TYPE PG_SCR_RAM_NB_1_PG_SCR_RAM_NB = 0x3ff;
        constexpr   int PG_SCR_RAM_NB_1_PG_SCR_RAM_NB_OFFSET = 0;
        constexpr   int PG_SCR_RAM_NB_1_PG_SCR_RAM_NB_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_SCR_RAM_NC_1
        constexpr  XDB::REG_ADDR_TYPE PG_SCR_RAM_NC_1 = 0x609000;
        constexpr   XDB::REG_MASK_TYPE PG_SCR_RAM_NC_1_PG_SCR_RAM_NC = 0x3ff;
        constexpr   int PG_SCR_RAM_NC_1_PG_SCR_RAM_NC_OFFSET = 0;
        constexpr   int PG_SCR_RAM_NC_1_PG_SCR_RAM_NC_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::TG_PER_RAM_1
        constexpr  XDB::REG_ADDR_TYPE TG_PER_RAM_1 = 0x60c000;
        constexpr   XDB::REG_MASK_TYPE TG_PER_RAM_1_TG_PER_RAM = 0xffffff;
        constexpr   int TG_PER_RAM_1_TG_PER_RAM_OFFSET = 0;
        constexpr   int TG_PER_RAM_1_TG_PER_RAM_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::TG_PER_EXP_RAM_1
        constexpr  XDB::REG_ADDR_TYPE TG_PER_EXP_RAM_1 = 0x61c400;
        constexpr   XDB::REG_MASK_TYPE TG_PER_EXP_RAM_1_TG_PER_EXP_RAM = 0xffffffff;
        constexpr   int TG_PER_EXP_RAM_1_TG_PER_EXP_RAM_OFFSET = 0;
        constexpr   int TG_PER_EXP_RAM_1_TG_PER_EXP_RAM_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_TP_RAM0_M_1
        constexpr  XDB::REG_ADDR_TYPE PG_TP_RAM0_M_1 = 0x60c400;
        constexpr   XDB::REG_MASK_TYPE PG_TP_RAM0_M_1_PG_TP_RAM0_M = 0x3ffff;
        constexpr   int PG_TP_RAM0_M_1_PG_TP_RAM0_M_OFFSET = 0;
        constexpr   int PG_TP_RAM0_M_1_PG_TP_RAM0_M_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_TP_RAM1_M_1
        constexpr  XDB::REG_ADDR_TYPE PG_TP_RAM1_M_1 = 0x60c800;
        constexpr   XDB::REG_MASK_TYPE PG_TP_RAM1_M_1_PG_TP_RAM1_M = 0x3ffff;
        constexpr   int PG_TP_RAM1_M_1_PG_TP_RAM1_M_OFFSET = 0;
        constexpr   int PG_TP_RAM1_M_1_PG_TP_RAM1_M_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_TP_RAM0_N_1
        constexpr  XDB::REG_ADDR_TYPE PG_TP_RAM0_N_1 = 0x60cc00;
        constexpr   XDB::REG_MASK_TYPE PG_TP_RAM0_N_1_PG_TP_RAM0_N = 0x3ffff;
        constexpr   int PG_TP_RAM0_N_1_PG_TP_RAM0_N_OFFSET = 0;
        constexpr   int PG_TP_RAM0_N_1_PG_TP_RAM0_N_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_TP_RAM1_N_1
        constexpr  XDB::REG_ADDR_TYPE PG_TP_RAM1_N_1 = 0x60d400;
        constexpr   XDB::REG_MASK_TYPE PG_TP_RAM1_N_1_PG_TP_RAM1_N = 0x3ffff;
        constexpr   int PG_TP_RAM1_N_1_PG_TP_RAM1_N_OFFSET = 0;
        constexpr   int PG_TP_RAM1_N_1_PG_TP_RAM1_N_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_DG_RAM0_M_1
        constexpr  XDB::REG_ADDR_TYPE PG_DG_RAM0_M_1 = 0x610500;
        constexpr   XDB::REG_MASK_TYPE PG_DG_RAM0_M_1_PG_DG_RAM0_M = 0x3ffff;
        constexpr   int PG_DG_RAM0_M_1_PG_DG_RAM0_M_OFFSET = 0;
        constexpr   int PG_DG_RAM0_M_1_PG_DG_RAM0_M_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_DG_RAM1_M_1
        constexpr  XDB::REG_ADDR_TYPE PG_DG_RAM1_M_1 = 0x610600;
        constexpr   XDB::REG_MASK_TYPE PG_DG_RAM1_M_1_PG_DG_RAM1_M = 0x3ffff;
        constexpr   int PG_DG_RAM1_M_1_PG_DG_RAM1_M_OFFSET = 0;
        constexpr   int PG_DG_RAM1_M_1_PG_DG_RAM1_M_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_DG_RAM2_M_1
        constexpr  XDB::REG_ADDR_TYPE PG_DG_RAM2_M_1 = 0x610700;
        constexpr   XDB::REG_MASK_TYPE PG_DG_RAM2_M_1_PG_DG_RAM2_M = 0x3ffff;
        constexpr   int PG_DG_RAM2_M_1_PG_DG_RAM2_M_OFFSET = 0;
        constexpr   int PG_DG_RAM2_M_1_PG_DG_RAM2_M_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_DG_RAM3_M_1
        constexpr  XDB::REG_ADDR_TYPE PG_DG_RAM3_M_1 = 0x610800;
        constexpr   XDB::REG_MASK_TYPE PG_DG_RAM3_M_1_PG_DG_RAM3_M = 0x3ffff;
        constexpr   int PG_DG_RAM3_M_1_PG_DG_RAM3_M_OFFSET = 0;
        constexpr   int PG_DG_RAM3_M_1_PG_DG_RAM3_M_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_DG_RAM4_M_1
        constexpr  XDB::REG_ADDR_TYPE PG_DG_RAM4_M_1 = 0x610900;
        constexpr   XDB::REG_MASK_TYPE PG_DG_RAM4_M_1_PG_DG_RAM4_M = 0x3ffff;
        constexpr   int PG_DG_RAM4_M_1_PG_DG_RAM4_M_OFFSET = 0;
        constexpr   int PG_DG_RAM4_M_1_PG_DG_RAM4_M_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_DG_RAM5_M_1
        constexpr  XDB::REG_ADDR_TYPE PG_DG_RAM5_M_1 = 0x610a00;
        constexpr   XDB::REG_MASK_TYPE PG_DG_RAM5_M_1_PG_DG_RAM5_M = 0x3ffff;
        constexpr   int PG_DG_RAM5_M_1_PG_DG_RAM5_M_OFFSET = 0;
        constexpr   int PG_DG_RAM5_M_1_PG_DG_RAM5_M_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_DG_RAM6_M_1
        constexpr  XDB::REG_ADDR_TYPE PG_DG_RAM6_M_1 = 0x610b00;
        constexpr   XDB::REG_MASK_TYPE PG_DG_RAM6_M_1_PG_ALU_FUNC_M = 0x6000;
        constexpr   int PG_DG_RAM6_M_1_PG_ALU_FUNC_M_OFFSET = 13;
        constexpr   int PG_DG_RAM6_M_1_PG_ALU_FUNC_M_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_DG_RAM6_M_1_PG_SHFT_SEL_M = 0x78000;
        constexpr   int PG_DG_RAM6_M_1_PG_SHFT_SEL_M_OFFSET = 15;
        constexpr   int PG_DG_RAM6_M_1_PG_SHFT_SEL_M_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_DG_RAM6_M_1_PG_DG_OUT_M = 0x300000;
        constexpr   int PG_DG_RAM6_M_1_PG_DG_OUT_M_OFFSET = 20;
        constexpr   int PG_DG_RAM6_M_1_PG_DG_OUT_M_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_DG_RAM6_M_1_PG_DBM_SEL1_M = 0xc00000;
        constexpr   int PG_DG_RAM6_M_1_PG_DBM_SEL1_M_OFFSET = 22;
        constexpr   int PG_DG_RAM6_M_1_PG_DBM_SEL1_M_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_DG_RAM7_M_1
        constexpr  XDB::REG_ADDR_TYPE PG_DG_RAM7_M_1 = 0x610c00;
        constexpr   XDB::REG_MASK_TYPE PG_DG_RAM7_M_1_PG_DG_RAM7_M = 0x3ffff;
        constexpr   int PG_DG_RAM7_M_1_PG_DG_RAM7_M_OFFSET = 0;
        constexpr   int PG_DG_RAM7_M_1_PG_DG_RAM7_M_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_DG_RAM8_M_1
        constexpr  XDB::REG_ADDR_TYPE PG_DG_RAM8_M_1 = 0x610d00;
        constexpr   XDB::REG_MASK_TYPE PG_DG_RAM8_M_1_PG_DG_RAM8_M = 0x3ffff;
        constexpr   int PG_DG_RAM8_M_1_PG_DG_RAM8_M_OFFSET = 0;
        constexpr   int PG_DG_RAM8_M_1_PG_DG_RAM8_M_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_DG_RAM0_N_1
        constexpr  XDB::REG_ADDR_TYPE PG_DG_RAM0_N_1 = 0x610e00;
        constexpr   XDB::REG_MASK_TYPE PG_DG_RAM0_N_1_PG_DG_RAM0_N = 0x3ffff;
        constexpr   int PG_DG_RAM0_N_1_PG_DG_RAM0_N_OFFSET = 0;
        constexpr   int PG_DG_RAM0_N_1_PG_DG_RAM0_N_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_DG_RAM1_N_1
        constexpr  XDB::REG_ADDR_TYPE PG_DG_RAM1_N_1 = 0x610f00;
        constexpr   XDB::REG_MASK_TYPE PG_DG_RAM1_N_1_PG_DG_RAM1_N = 0x3ffff;
        constexpr   int PG_DG_RAM1_N_1_PG_DG_RAM1_N_OFFSET = 0;
        constexpr   int PG_DG_RAM1_N_1_PG_DG_RAM1_N_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_DG_RAM2_N_1
        constexpr  XDB::REG_ADDR_TYPE PG_DG_RAM2_N_1 = 0x611000;
        constexpr   XDB::REG_MASK_TYPE PG_DG_RAM2_N_1_PG_DG_RAM2_N = 0x3ffff;
        constexpr   int PG_DG_RAM2_N_1_PG_DG_RAM2_N_OFFSET = 0;
        constexpr   int PG_DG_RAM2_N_1_PG_DG_RAM2_N_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_DG_RAM3_N_1
        constexpr  XDB::REG_ADDR_TYPE PG_DG_RAM3_N_1 = 0x611100;
        constexpr   XDB::REG_MASK_TYPE PG_DG_RAM3_N_1_PG_DG_RAM3_N = 0x3ffff;
        constexpr   int PG_DG_RAM3_N_1_PG_DG_RAM3_N_OFFSET = 0;
        constexpr   int PG_DG_RAM3_N_1_PG_DG_RAM3_N_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_DG_RAM4_N_1
        constexpr  XDB::REG_ADDR_TYPE PG_DG_RAM4_N_1 = 0x611200;
        constexpr   XDB::REG_MASK_TYPE PG_DG_RAM4_N_1_PG_DG_RAM4_N = 0x3ffff;
        constexpr   int PG_DG_RAM4_N_1_PG_DG_RAM4_N_OFFSET = 0;
        constexpr   int PG_DG_RAM4_N_1_PG_DG_RAM4_N_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_DG_RAM5_N_1
        constexpr  XDB::REG_ADDR_TYPE PG_DG_RAM5_N_1 = 0x611300;
        constexpr   XDB::REG_MASK_TYPE PG_DG_RAM5_N_1_PG_DG_RAM5_N = 0x3ffff;
        constexpr   int PG_DG_RAM5_N_1_PG_DG_RAM5_N_OFFSET = 0;
        constexpr   int PG_DG_RAM5_N_1_PG_DG_RAM5_N_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_DG_RAM6_N_1
        constexpr  XDB::REG_ADDR_TYPE PG_DG_RAM6_N_1 = 0x611400;
        constexpr   XDB::REG_MASK_TYPE PG_DG_RAM6_N_1_PG_ALU_FUNC_N = 0x6000;
        constexpr   int PG_DG_RAM6_N_1_PG_ALU_FUNC_N_OFFSET = 13;
        constexpr   int PG_DG_RAM6_N_1_PG_ALU_FUNC_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_DG_RAM6_N_1_PG_SHFT_SEL_N = 0x78000;
        constexpr   int PG_DG_RAM6_N_1_PG_SHFT_SEL_N_OFFSET = 15;
        constexpr   int PG_DG_RAM6_N_1_PG_SHFT_SEL_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_DG_RAM6_N_1_PG_DG_OUT_N = 0x300000;
        constexpr   int PG_DG_RAM6_N_1_PG_DG_OUT_N_OFFSET = 20;
        constexpr   int PG_DG_RAM6_N_1_PG_DG_OUT_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_DG_RAM6_N_1_PG_DBM_SEL1_N = 0xc00000;
        constexpr   int PG_DG_RAM6_N_1_PG_DBM_SEL1_N_OFFSET = 22;
        constexpr   int PG_DG_RAM6_N_1_PG_DBM_SEL1_N_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_DG_RAM7_N_1
        constexpr  XDB::REG_ADDR_TYPE PG_DG_RAM7_N_1 = 0x611500;
        constexpr   XDB::REG_MASK_TYPE PG_DG_RAM7_N_1_PG_DG_RAM7_N = 0x3ffff;
        constexpr   int PG_DG_RAM7_N_1_PG_DG_RAM7_N_OFFSET = 0;
        constexpr   int PG_DG_RAM7_N_1_PG_DG_RAM7_N_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_DG_RAM8_N_1
        constexpr  XDB::REG_ADDR_TYPE PG_DG_RAM8_N_1 = 0x611600;
        constexpr   XDB::REG_MASK_TYPE PG_DG_RAM8_N_1_PG_DG_RAM8_N = 0x3ffff;
        constexpr   int PG_DG_RAM8_N_1_PG_DG_RAM8_N_OFFSET = 0;
        constexpr   int PG_DG_RAM8_N_1_PG_DG_RAM8_N_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_HST_RAM_ALL_1
        constexpr  XDB::REG_ADDR_TYPE PG_HST_RAM_ALL_1 = 0x67c000;
        constexpr   XDB::REG_MASK_TYPE PG_HST_RAM_ALL_1_PG_HST_RAM_ALL = 0xffffffff;
        constexpr   int PG_HST_RAM_ALL_1_PG_HST_RAM_ALL_OFFSET = 0;
        constexpr   int PG_HST_RAM_ALL_1_PG_HST_RAM_ALL_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_HST_CYC_CNTR_1
        constexpr  XDB::REG_ADDR_TYPE PG_HST_CYC_CNTR_1 = 0x67c100;
        constexpr   XDB::REG_MASK_TYPE PG_HST_CYC_CNTR_1_PG_HST_CYC_CNTR = 0xffffffff;
        constexpr   int PG_HST_CYC_CNTR_1_PG_HST_CYC_CNTR_OFFSET = 0;
        constexpr   int PG_HST_CYC_CNTR_1_PG_HST_CYC_CNTR_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_HST_LC0_1
        constexpr  XDB::REG_ADDR_TYPE PG_HST_LC0_1 = 0x67c200;
        constexpr   XDB::REG_MASK_TYPE PG_HST_LC0_1_PG_HST_LC0 = 0xffffffff;
        constexpr   int PG_HST_LC0_1_PG_HST_LC0_OFFSET = 0;
        constexpr   int PG_HST_LC0_1_PG_HST_LC0_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_HST_LC1_1
        constexpr  XDB::REG_ADDR_TYPE PG_HST_LC1_1 = 0x67c300;
        constexpr   XDB::REG_MASK_TYPE PG_HST_LC1_1_PG_HST_LC1 = 0xffffffff;
        constexpr   int PG_HST_LC1_1_PG_HST_LC1_OFFSET = 0;
        constexpr   int PG_HST_LC1_1_PG_HST_LC1_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_HST_LC2_1
        constexpr  XDB::REG_ADDR_TYPE PG_HST_LC2_1 = 0x67c400;
        constexpr   XDB::REG_MASK_TYPE PG_HST_LC2_1_PG_HST_LC2 = 0xffffffff;
        constexpr   int PG_HST_LC2_1_PG_HST_LC2_OFFSET = 0;
        constexpr   int PG_HST_LC2_1_PG_HST_LC2_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_HST_LC3_1
        constexpr  XDB::REG_ADDR_TYPE PG_HST_LC3_1 = 0x67c500;
        constexpr   XDB::REG_MASK_TYPE PG_HST_LC3_1_PG_HST_LC3 = 0xffffffff;
        constexpr   int PG_HST_LC3_1_PG_HST_LC3_OFFSET = 0;
        constexpr   int PG_HST_LC3_1_PG_HST_LC3_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_HST_RPT_1
        constexpr  XDB::REG_ADDR_TYPE PG_HST_RPT_1 = 0x67c600;
        constexpr   XDB::REG_MASK_TYPE PG_HST_RPT_1_PG_HST_RPT = 0xffffffff;
        constexpr   int PG_HST_RPT_1_PG_HST_RPT_OFFSET = 0;
        constexpr   int PG_HST_RPT_1_PG_HST_RPT_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_HST_REF_1
        constexpr  XDB::REG_ADDR_TYPE PG_HST_REF_1 = 0x67c700;
        constexpr   XDB::REG_MASK_TYPE PG_HST_REF_1_PG_HST_REF_CNTR = 0xffff;
        constexpr   int PG_HST_REF_1_PG_HST_REF_CNTR_OFFSET = 0;
        constexpr   int PG_HST_REF_1_PG_HST_REF_CNTR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_HST_REF_1_PG_HST_DEAD_DUT = 0xff0000;
        constexpr   int PG_HST_REF_1_PG_HST_DEAD_DUT_OFFSET = 16;
        constexpr   int PG_HST_REF_1_PG_HST_DEAD_DUT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_HST_REF_1_PG_HST_DUT_FAIL = 0xff000000;
        constexpr   int PG_HST_REF_1_PG_HST_DUT_FAIL_OFFSET = 24;
        constexpr   int PG_HST_REF_1_PG_HST_DUT_FAIL_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_HST_LVM_ADD_1
        constexpr  XDB::REG_ADDR_TYPE PG_HST_LVM_ADD_1 = 0x67c800;
        constexpr   XDB::REG_MASK_TYPE PG_HST_LVM_ADD_1_PG_HST_LVM_ADD = 0xffffffff;
        constexpr   int PG_HST_LVM_ADD_1_PG_HST_LVM_ADD_OFFSET = 0;
        constexpr   int PG_HST_LVM_ADD_1_PG_HST_LVM_ADD_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_HST_LVM_CYC_1
        constexpr  XDB::REG_ADDR_TYPE PG_HST_LVM_CYC_1 = 0x67ca00;
        constexpr   XDB::REG_MASK_TYPE PG_HST_LVM_CYC_1_PG_HST_LVM_CYC = 0xffffffff;
        constexpr   int PG_HST_LVM_CYC_1_PG_HST_LVM_CYC_OFFSET = 0;
        constexpr   int PG_HST_LVM_CYC_1_PG_HST_LVM_CYC_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_ERL_FF_LC0_1
        constexpr  XDB::REG_ADDR_TYPE PG_ERL_FF_LC0_1 = 0x680080;
        constexpr   XDB::REG_MASK_TYPE PG_ERL_FF_LC0_1_PG_ERL_FF_LC0 = 0xffffffff;
        constexpr   int PG_ERL_FF_LC0_1_PG_ERL_FF_LC0_OFFSET = 0;
        constexpr   int PG_ERL_FF_LC0_1_PG_ERL_FF_LC0_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_ERL_FF_LC1_1
        constexpr  XDB::REG_ADDR_TYPE PG_ERL_FF_LC1_1 = 0x680100;
        constexpr   XDB::REG_MASK_TYPE PG_ERL_FF_LC1_1_PG_ERL_FF_LC1 = 0xffffffff;
        constexpr   int PG_ERL_FF_LC1_1_PG_ERL_FF_LC1_OFFSET = 0;
        constexpr   int PG_ERL_FF_LC1_1_PG_ERL_FF_LC1_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_ERL_FF_LC2_1
        constexpr  XDB::REG_ADDR_TYPE PG_ERL_FF_LC2_1 = 0x680180;
        constexpr   XDB::REG_MASK_TYPE PG_ERL_FF_LC2_1_PG_ERL_FF_LC2 = 0xffffffff;
        constexpr   int PG_ERL_FF_LC2_1_PG_ERL_FF_LC2_OFFSET = 0;
        constexpr   int PG_ERL_FF_LC2_1_PG_ERL_FF_LC2_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_ERL_FF_LC3_1
        constexpr  XDB::REG_ADDR_TYPE PG_ERL_FF_LC3_1 = 0x680200;
        constexpr   XDB::REG_MASK_TYPE PG_ERL_FF_LC3_1_PG_ERL_FF_LC3 = 0xffffffff;
        constexpr   int PG_ERL_FF_LC3_1_PG_ERL_FF_LC3_OFFSET = 0;
        constexpr   int PG_ERL_FF_LC3_1_PG_ERL_FF_LC3_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_ERL_FF_RPT_1
        constexpr  XDB::REG_ADDR_TYPE PG_ERL_FF_RPT_1 = 0x680280;
        constexpr   XDB::REG_MASK_TYPE PG_ERL_FF_RPT_1_PG_ERL_FF_RPT = 0xffffffff;
        constexpr   int PG_ERL_FF_RPT_1_PG_ERL_FF_RPT_OFFSET = 0;
        constexpr   int PG_ERL_FF_RPT_1_PG_ERL_FF_RPT_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_ERL_FF_REF_1
        constexpr  XDB::REG_ADDR_TYPE PG_ERL_FF_REF_1 = 0x680300;
        constexpr   XDB::REG_MASK_TYPE PG_ERL_FF_REF_1_PG_ERL_FF_REF = 0xffffffff;
        constexpr   int PG_ERL_FF_REF_1_PG_ERL_FF_REF_OFFSET = 0;
        constexpr   int PG_ERL_FF_REF_1_PG_ERL_FF_REF_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_ERL_FF_LVM_ADD_1
        constexpr  XDB::REG_ADDR_TYPE PG_ERL_FF_LVM_ADD_1 = 0x680380;
        constexpr   XDB::REG_MASK_TYPE PG_ERL_FF_LVM_ADD_1_PG_ERL_FF_LVM_ADD = 0xffffffff;
        constexpr   int PG_ERL_FF_LVM_ADD_1_PG_ERL_FF_LVM_ADD_OFFSET = 0;
        constexpr   int PG_ERL_FF_LVM_ADD_1_PG_ERL_FF_LVM_ADD_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_ERL_FF_LVM_CYC_1
        constexpr  XDB::REG_ADDR_TYPE PG_ERL_FF_LVM_CYC_1 = 0x680400;
        constexpr   XDB::REG_MASK_TYPE PG_ERL_FF_LVM_CYC_1_PG_ERL_FF_LVM_CYC = 0xffffffff;
        constexpr   int PG_ERL_FF_LVM_CYC_1_PG_ERL_FF_LVM_CYC_OFFSET = 0;
        constexpr   int PG_ERL_FF_LVM_CYC_1_PG_ERL_FF_LVM_CYC_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_ERL_FF_MAT_URAM_1
        constexpr  XDB::REG_ADDR_TYPE PG_ERL_FF_MAT_URAM_1 = 0x680480;
        constexpr   XDB::REG_MASK_TYPE PG_ERL_FF_MAT_URAM_1_PG_ERL_FF_MAT_URAM = 0xffffffff;
        constexpr   int PG_ERL_FF_MAT_URAM_1_PG_ERL_FF_MAT_URAM_OFFSET = 0;
        constexpr   int PG_ERL_FF_MAT_URAM_1_PG_ERL_FF_MAT_URAM_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_LT_FF_CYC_CNTR_1
        constexpr  XDB::REG_ADDR_TYPE PG_LT_FF_CYC_CNTR_1 = 0x684000;
        constexpr   XDB::REG_MASK_TYPE PG_LT_FF_CYC_CNTR_1_PG_LT_FF_CYC_CNTR = 0xffffffff;
        constexpr   int PG_LT_FF_CYC_CNTR_1_PG_LT_FF_CYC_CNTR_OFFSET = 0;
        constexpr   int PG_LT_FF_CYC_CNTR_1_PG_LT_FF_CYC_CNTR_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_LT_FF_LC0_1
        constexpr  XDB::REG_ADDR_TYPE PG_LT_FF_LC0_1 = 0x684100;
        constexpr   XDB::REG_MASK_TYPE PG_LT_FF_LC0_1_PG_LT_FF_LC0 = 0xffffffff;
        constexpr   int PG_LT_FF_LC0_1_PG_LT_FF_LC0_OFFSET = 0;
        constexpr   int PG_LT_FF_LC0_1_PG_LT_FF_LC0_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_LT_FF_LC1_1
        constexpr  XDB::REG_ADDR_TYPE PG_LT_FF_LC1_1 = 0x684200;
        constexpr   XDB::REG_MASK_TYPE PG_LT_FF_LC1_1_PG_LT_FF_LC1 = 0xffffffff;
        constexpr   int PG_LT_FF_LC1_1_PG_LT_FF_LC1_OFFSET = 0;
        constexpr   int PG_LT_FF_LC1_1_PG_LT_FF_LC1_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_LT_FF_LC2_1
        constexpr  XDB::REG_ADDR_TYPE PG_LT_FF_LC2_1 = 0x684300;
        constexpr   XDB::REG_MASK_TYPE PG_LT_FF_LC2_1_PG_LT_FF_LC2 = 0xffffffff;
        constexpr   int PG_LT_FF_LC2_1_PG_LT_FF_LC2_OFFSET = 0;
        constexpr   int PG_LT_FF_LC2_1_PG_LT_FF_LC2_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_LT_FF_LC3_1
        constexpr  XDB::REG_ADDR_TYPE PG_LT_FF_LC3_1 = 0x684400;
        constexpr   XDB::REG_MASK_TYPE PG_LT_FF_LC3_1_PG_LT_FF_LC3 = 0xffffffff;
        constexpr   int PG_LT_FF_LC3_1_PG_LT_FF_LC3_OFFSET = 0;
        constexpr   int PG_LT_FF_LC3_1_PG_LT_FF_LC3_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_LT_FF_RPT_1
        constexpr  XDB::REG_ADDR_TYPE PG_LT_FF_RPT_1 = 0x684500;
        constexpr   XDB::REG_MASK_TYPE PG_LT_FF_RPT_1_PG_LT_FF_RPT = 0xffffffff;
        constexpr   int PG_LT_FF_RPT_1_PG_LT_FF_RPT_OFFSET = 0;
        constexpr   int PG_LT_FF_RPT_1_PG_LT_FF_RPT_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_LT_FF_REF_1
        constexpr  XDB::REG_ADDR_TYPE PG_LT_FF_REF_1 = 0x684600;
        constexpr   XDB::REG_MASK_TYPE PG_LT_FF_REF_1_PG_LT_FF_REF = 0xffffffff;
        constexpr   int PG_LT_FF_REF_1_PG_LT_FF_REF_OFFSET = 0;
        constexpr   int PG_LT_FF_REF_1_PG_LT_FF_REF_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_LT_FF_LVM_ADD_1
        constexpr  XDB::REG_ADDR_TYPE PG_LT_FF_LVM_ADD_1 = 0x684700;
        constexpr   XDB::REG_MASK_TYPE PG_LT_FF_LVM_ADD_1_PG_LT_FF_LVM_ADD = 0xffffffff;
        constexpr   int PG_LT_FF_LVM_ADD_1_PG_LT_FF_LVM_ADD_OFFSET = 0;
        constexpr   int PG_LT_FF_LVM_ADD_1_PG_LT_FF_LVM_ADD_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_LT_FF_LVM_CYC_1
        constexpr  XDB::REG_ADDR_TYPE PG_LT_FF_LVM_CYC_1 = 0x684800;
        constexpr   XDB::REG_MASK_TYPE PG_LT_FF_LVM_CYC_1_PG_LT_FF_LVM_CYC = 0xffffffff;
        constexpr   int PG_LT_FF_LVM_CYC_1_PG_LT_FF_LVM_CYC_OFFSET = 0;
        constexpr   int PG_LT_FF_LVM_CYC_1_PG_LT_FF_LVM_CYC_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_LT_FF_MAT_URAM_1
        constexpr  XDB::REG_ADDR_TYPE PG_LT_FF_MAT_URAM_1 = 0x684900;
        constexpr   XDB::REG_MASK_TYPE PG_LT_FF_MAT_URAM_1_PG_LT_FF_MAT_URAM = 0xffffffff;
        constexpr   int PG_LT_FF_MAT_URAM_1_PG_LT_FF_MAT_URAM_OFFSET = 0;
        constexpr   int PG_LT_FF_MAT_URAM_1_PG_LT_FF_MAT_URAM_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_LT_FF_DAT0_1
        constexpr  XDB::REG_ADDR_TYPE PG_LT_FF_DAT0_1 = 0x684a00;
        constexpr   XDB::REG_MASK_TYPE PG_LT_FF_DAT0_1_PG_LT_FF_DAT0 = 0xffffffff;
        constexpr   int PG_LT_FF_DAT0_1_PG_LT_FF_DAT0_OFFSET = 0;
        constexpr   int PG_LT_FF_DAT0_1_PG_LT_FF_DAT0_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_LT_FF_DAT1_1
        constexpr  XDB::REG_ADDR_TYPE PG_LT_FF_DAT1_1 = 0x684b00;
        constexpr   XDB::REG_MASK_TYPE PG_LT_FF_DAT1_1_PG_LT_FF_DAT1 = 0xffffffff;
        constexpr   int PG_LT_FF_DAT1_1_PG_LT_FF_DAT1_OFFSET = 0;
        constexpr   int PG_LT_FF_DAT1_1_PG_LT_FF_DAT1_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_LT_FF_DAT2_1
        constexpr  XDB::REG_ADDR_TYPE PG_LT_FF_DAT2_1 = 0x684c00;
        constexpr   XDB::REG_MASK_TYPE PG_LT_FF_DAT2_1_PG_LT_FF_DAT2 = 0xffffffff;
        constexpr   int PG_LT_FF_DAT2_1_PG_LT_FF_DAT2_OFFSET = 0;
        constexpr   int PG_LT_FF_DAT2_1_PG_LT_FF_DAT2_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_LT_FF_DAT3_1
        constexpr  XDB::REG_ADDR_TYPE PG_LT_FF_DAT3_1 = 0x684d00;
        constexpr   XDB::REG_MASK_TYPE PG_LT_FF_DAT3_1_PG_LT_FF_DAT3 = 0xffffffff;
        constexpr   int PG_LT_FF_DAT3_1_PG_LT_FF_DAT3_OFFSET = 0;
        constexpr   int PG_LT_FF_DAT3_1_PG_LT_FF_DAT3_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_LT_FF_DAT4_1
        constexpr  XDB::REG_ADDR_TYPE PG_LT_FF_DAT4_1 = 0x684e00;
        constexpr   XDB::REG_MASK_TYPE PG_LT_FF_DAT4_1_PG_LT_FF_DAT4 = 0xffffffff;
        constexpr   int PG_LT_FF_DAT4_1_PG_LT_FF_DAT4_OFFSET = 0;
        constexpr   int PG_LT_FF_DAT4_1_PG_LT_FF_DAT4_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_COM_RAM0_1
        constexpr  XDB::REG_ADDR_TYPE PG_COM_RAM0_1 = 0x614000;
        constexpr   XDB::REG_MASK_TYPE PG_COM_RAM0_1_PG_COM_RAM0 = 0xffffffff;
        constexpr   int PG_COM_RAM0_1_PG_COM_RAM0_OFFSET = 0;
        constexpr   int PG_COM_RAM0_1_PG_COM_RAM0_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_COM_RAM1_1
        constexpr  XDB::REG_ADDR_TYPE PG_COM_RAM1_1 = 0x615000;
        constexpr   XDB::REG_MASK_TYPE PG_COM_RAM1_1_PG_COM_RAM1 = 0xff;
        constexpr   int PG_COM_RAM1_1_PG_COM_RAM1_OFFSET = 0;
        constexpr   int PG_COM_RAM1_1_PG_COM_RAM1_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::OM_VP_RAM0_1
        constexpr  XDB::REG_ADDR_TYPE OM_VP_RAM0_1 = 0x620000;
        constexpr   XDB::REG_MASK_TYPE OM_VP_RAM0_1_OM_VP_RAM0 = 0xffffff;
        constexpr   int OM_VP_RAM0_1_OM_VP_RAM0_OFFSET = 0;
        constexpr   int OM_VP_RAM0_1_OM_VP_RAM0_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::OM_VP_RAM1_1
        constexpr  XDB::REG_ADDR_TYPE OM_VP_RAM1_1 = 0x628000;
        constexpr   XDB::REG_MASK_TYPE OM_VP_RAM1_1_OM_VP_CHAN_MSB = 0xffffff;
        constexpr   int OM_VP_RAM1_1_OM_VP_CHAN_MSB_OFFSET = 0;
        constexpr   int OM_VP_RAM1_1_OM_VP_CHAN_MSB_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE OM_VP_RAM1_1_OM_VP_UTIL_A = 0x1000000;
        constexpr   int OM_VP_RAM1_1_OM_VP_UTIL_A_OFFSET = 24;
        constexpr   int OM_VP_RAM1_1_OM_VP_UTIL_A_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE OM_VP_RAM1_1_OM_VP_UTIL_B = 0x2000000;
        constexpr   int OM_VP_RAM1_1_OM_VP_UTIL_B_OFFSET = 25;
        constexpr   int OM_VP_RAM1_1_OM_VP_UTIL_B_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_ANC_ACML_RAM_1
        constexpr  XDB::REG_ADDR_TYPE PG_ANC_ACML_RAM_1 = 0x678000;
        constexpr   XDB::REG_MASK_TYPE PG_ANC_ACML_RAM_1_PG_ANC_ACML_RAM = 0xffff;
        constexpr   int PG_ANC_ACML_RAM_1_PG_ANC_ACML_RAM_OFFSET = 0;
        constexpr   int PG_ANC_ACML_RAM_1_PG_ANC_ACML_RAM_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_IR_MSK0_1
        constexpr  XDB::REG_ADDR_TYPE PG_IR_MSK0_1 = 0x6183e4;
        constexpr   XDB::REG_MASK_TYPE PG_IR_MSK0_1_PG_IR_MSK0 = 0xffffffff;
        constexpr   int PG_IR_MSK0_1_PG_IR_MSK0_OFFSET = 0;
        constexpr   int PG_IR_MSK0_1_PG_IR_MSK0_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_IR_MSK1_1
        constexpr  XDB::REG_ADDR_TYPE PG_IR_MSK1_1 = 0x6183e8;
        constexpr   XDB::REG_MASK_TYPE PG_IR_MSK1_1_PG_IR_MSK1 = 0xff;
        constexpr   int PG_IR_MSK1_1_PG_IR_MSK1_OFFSET = 0;
        constexpr   int PG_IR_MSK1_1_PG_IR_MSK1_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_IR_MSKG_1
        constexpr  XDB::REG_ADDR_TYPE PG_IR_MSKG_1 = 0x6183ec;
        constexpr   XDB::REG_MASK_TYPE PG_IR_MSKG_1_PG_IR_STOP = 0x1;
        constexpr   int PG_IR_MSKG_1_PG_IR_STOP_OFFSET = 0;
        constexpr   int PG_IR_MSKG_1_PG_IR_STOP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_IR_MSKG_1_PG_IR_SF = 0x2;
        constexpr   int PG_IR_MSKG_1_PG_IR_SF_OFFSET = 1;
        constexpr   int PG_IR_MSKG_1_PG_IR_SF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_IR_MSKG_1_PG_IR_FLG = 0x4;
        constexpr   int PG_IR_MSKG_1_PG_IR_FLG_OFFSET = 2;
        constexpr   int PG_IR_MSKG_1_PG_IR_FLG_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_IR_REG_1
        constexpr  XDB::REG_ADDR_TYPE PG_IR_REG_1 = 0x6183f0;
        constexpr   XDB::REG_MASK_TYPE PG_IR_REG_1_PG_IR_REG = 0x7;
        constexpr   int PG_IR_REG_1_PG_IR_REG_OFFSET = 0;
        constexpr   int PG_IR_REG_1_PG_IR_REG_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_IR_OUT_1
        constexpr  XDB::REG_ADDR_TYPE PG_IR_OUT_1 = 0x6183f4;
        constexpr   XDB::REG_MASK_TYPE PG_IR_OUT_1_PG_IR_OUT = 0x7;
        constexpr   int PG_IR_OUT_1_PG_IR_OUT_OFFSET = 0;
        constexpr   int PG_IR_OUT_1_PG_IR_OUT_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_URAM1_1
        constexpr  XDB::REG_ADDR_TYPE PG_URAM1_1 = 0x644000;
        constexpr   XDB::REG_MASK_TYPE PG_URAM1_1_UR_CGAX_INV = 0x1;
        constexpr   int PG_URAM1_1_UR_CGAX_INV_OFFSET = 0;
        constexpr   int PG_URAM1_1_UR_CGAX_INV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM1_1_UR_CGAX_MAIN = 0xe;
        constexpr   int PG_URAM1_1_UR_CGAX_MAIN_OFFSET = 1;
        constexpr   int PG_URAM1_1_UR_CGAX_MAIN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM1_1_UR_CGAX_ALT = 0x70;
        constexpr   int PG_URAM1_1_UR_CGAX_ALT_OFFSET = 4;
        constexpr   int PG_URAM1_1_UR_CGAX_ALT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM1_1_UR_CGAY_INV = 0x80;
        constexpr   int PG_URAM1_1_UR_CGAY_INV_OFFSET = 7;
        constexpr   int PG_URAM1_1_UR_CGAY_INV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM1_1_UR_CGAY_MAIN = 0x700;
        constexpr   int PG_URAM1_1_UR_CGAY_MAIN_OFFSET = 8;
        constexpr   int PG_URAM1_1_UR_CGAY_MAIN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM1_1_UR_CGAY_ALT = 0x3800;
        constexpr   int PG_URAM1_1_UR_CGAY_ALT_OFFSET = 11;
        constexpr   int PG_URAM1_1_UR_CGAY_ALT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM1_1_UR_CGAZ_INV = 0x4000;
        constexpr   int PG_URAM1_1_UR_CGAZ_INV_OFFSET = 14;
        constexpr   int PG_URAM1_1_UR_CGAZ_INV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM1_1_UR_CGAZ_MAIN = 0x38000;
        constexpr   int PG_URAM1_1_UR_CGAZ_MAIN_OFFSET = 15;
        constexpr   int PG_URAM1_1_UR_CGAZ_MAIN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM1_1_UR_CGAZ_ALT = 0x1c0000;
        constexpr   int PG_URAM1_1_UR_CGAZ_ALT_OFFSET = 18;
        constexpr   int PG_URAM1_1_UR_CGAZ_ALT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM1_1_UR_CGA_LK = 0x1e00000;
        constexpr   int PG_URAM1_1_UR_CGA_LK_OFFSET = 21;
        constexpr   int PG_URAM1_1_UR_CGA_LK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM1_1_UR_CGBX_INV = 0x2000000;
        constexpr   int PG_URAM1_1_UR_CGBX_INV_OFFSET = 25;
        constexpr   int PG_URAM1_1_UR_CGBX_INV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM1_1_UR_CGBX_MAIN = 0x1c000000;
        constexpr   int PG_URAM1_1_UR_CGBX_MAIN_OFFSET = 26;
        constexpr   int PG_URAM1_1_UR_CGBX_MAIN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM1_1_UR_CGBX_ALT = 0xe0000000;
        constexpr   int PG_URAM1_1_UR_CGBX_ALT_OFFSET = 29;
        constexpr   int PG_URAM1_1_UR_CGBX_ALT_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_URAM2_1
        constexpr  XDB::REG_ADDR_TYPE PG_URAM2_1 = 0x648000;
        constexpr   XDB::REG_MASK_TYPE PG_URAM2_1_UR_CGBY_INV = 0x1;
        constexpr   int PG_URAM2_1_UR_CGBY_INV_OFFSET = 0;
        constexpr   int PG_URAM2_1_UR_CGBY_INV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM2_1_UR_CGBY_MAIN = 0xe;
        constexpr   int PG_URAM2_1_UR_CGBY_MAIN_OFFSET = 1;
        constexpr   int PG_URAM2_1_UR_CGBY_MAIN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM2_1_UR_CGBY_ALT = 0x70;
        constexpr   int PG_URAM2_1_UR_CGBY_ALT_OFFSET = 4;
        constexpr   int PG_URAM2_1_UR_CGBY_ALT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM2_1_UR_CGBZ_INV = 0x80;
        constexpr   int PG_URAM2_1_UR_CGBZ_INV_OFFSET = 7;
        constexpr   int PG_URAM2_1_UR_CGBZ_INV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM2_1_UR_CGBZ_MAIN = 0x700;
        constexpr   int PG_URAM2_1_UR_CGBZ_MAIN_OFFSET = 8;
        constexpr   int PG_URAM2_1_UR_CGBZ_MAIN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM2_1_UR_CGBZ_ALT = 0x3800;
        constexpr   int PG_URAM2_1_UR_CGBZ_ALT_OFFSET = 11;
        constexpr   int PG_URAM2_1_UR_CGBZ_ALT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM2_1_UR_CGB_LK = 0x3c000;
        constexpr   int PG_URAM2_1_UR_CGB_LK_OFFSET = 14;
        constexpr   int PG_URAM2_1_UR_CGB_LK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM2_1_UR_CGCX_INV = 0x40000;
        constexpr   int PG_URAM2_1_UR_CGCX_INV_OFFSET = 18;
        constexpr   int PG_URAM2_1_UR_CGCX_INV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM2_1_UR_CGCX_MAIN = 0x380000;
        constexpr   int PG_URAM2_1_UR_CGCX_MAIN_OFFSET = 19;
        constexpr   int PG_URAM2_1_UR_CGCX_MAIN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM2_1_UR_CGCX_ALT = 0x1c00000;
        constexpr   int PG_URAM2_1_UR_CGCX_ALT_OFFSET = 22;
        constexpr   int PG_URAM2_1_UR_CGCX_ALT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM2_1_UR_CGCY_INV = 0x2000000;
        constexpr   int PG_URAM2_1_UR_CGCY_INV_OFFSET = 25;
        constexpr   int PG_URAM2_1_UR_CGCY_INV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM2_1_UR_CGCY_MAIN = 0x1c000000;
        constexpr   int PG_URAM2_1_UR_CGCY_MAIN_OFFSET = 26;
        constexpr   int PG_URAM2_1_UR_CGCY_MAIN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM2_1_UR_CGCY_ALT = 0xe0000000;
        constexpr   int PG_URAM2_1_UR_CGCY_ALT_OFFSET = 29;
        constexpr   int PG_URAM2_1_UR_CGCY_ALT_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_URAM3_1
        constexpr  XDB::REG_ADDR_TYPE PG_URAM3_1 = 0x64c000;
        constexpr   XDB::REG_MASK_TYPE PG_URAM3_1_UR_CGCZ_INV = 0x1;
        constexpr   int PG_URAM3_1_UR_CGCZ_INV_OFFSET = 0;
        constexpr   int PG_URAM3_1_UR_CGCZ_INV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM3_1_UR_CGCZ_MAIN = 0xe;
        constexpr   int PG_URAM3_1_UR_CGCZ_MAIN_OFFSET = 1;
        constexpr   int PG_URAM3_1_UR_CGCZ_MAIN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM3_1_UR_CGCZ_ALT = 0x70;
        constexpr   int PG_URAM3_1_UR_CGCZ_ALT_OFFSET = 4;
        constexpr   int PG_URAM3_1_UR_CGCZ_ALT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM3_1_UR_CGC_LK = 0x780;
        constexpr   int PG_URAM3_1_UR_CGC_LK_OFFSET = 7;
        constexpr   int PG_URAM3_1_UR_CGC_LK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM3_1_UR_CGDX_INV = 0x800;
        constexpr   int PG_URAM3_1_UR_CGDX_INV_OFFSET = 11;
        constexpr   int PG_URAM3_1_UR_CGDX_INV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM3_1_UR_CGDX_MAIN = 0x7000;
        constexpr   int PG_URAM3_1_UR_CGDX_MAIN_OFFSET = 12;
        constexpr   int PG_URAM3_1_UR_CGDX_MAIN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM3_1_UR_CGDX_ALT = 0x38000;
        constexpr   int PG_URAM3_1_UR_CGDX_ALT_OFFSET = 15;
        constexpr   int PG_URAM3_1_UR_CGDX_ALT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM3_1_UR_CGDY_INV = 0x40000;
        constexpr   int PG_URAM3_1_UR_CGDY_INV_OFFSET = 18;
        constexpr   int PG_URAM3_1_UR_CGDY_INV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM3_1_UR_CGDY_MAIN = 0x380000;
        constexpr   int PG_URAM3_1_UR_CGDY_MAIN_OFFSET = 19;
        constexpr   int PG_URAM3_1_UR_CGDY_MAIN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM3_1_UR_CGDY_ALT = 0x1c00000;
        constexpr   int PG_URAM3_1_UR_CGDY_ALT_OFFSET = 22;
        constexpr   int PG_URAM3_1_UR_CGDY_ALT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM3_1_UR_CGDZ_INV = 0x2000000;
        constexpr   int PG_URAM3_1_UR_CGDZ_INV_OFFSET = 25;
        constexpr   int PG_URAM3_1_UR_CGDZ_INV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM3_1_UR_CGDZ_MAIN = 0x1c000000;
        constexpr   int PG_URAM3_1_UR_CGDZ_MAIN_OFFSET = 26;
        constexpr   int PG_URAM3_1_UR_CGDZ_MAIN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM3_1_UR_CGDZ_ALT = 0xe0000000;
        constexpr   int PG_URAM3_1_UR_CGDZ_ALT_OFFSET = 29;
        constexpr   int PG_URAM3_1_UR_CGDZ_ALT_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_URAM4_1
        constexpr  XDB::REG_ADDR_TYPE PG_URAM4_1 = 0x650000;
        constexpr   XDB::REG_MASK_TYPE PG_URAM4_1_UR_CGD_LK = 0xf;
        constexpr   int PG_URAM4_1_UR_CGD_LK_OFFSET = 0;
        constexpr   int PG_URAM4_1_UR_CGD_LK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM4_1_UR_CGEX_INV = 0x10;
        constexpr   int PG_URAM4_1_UR_CGEX_INV_OFFSET = 4;
        constexpr   int PG_URAM4_1_UR_CGEX_INV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM4_1_UR_CGEX_MAIN = 0xe0;
        constexpr   int PG_URAM4_1_UR_CGEX_MAIN_OFFSET = 5;
        constexpr   int PG_URAM4_1_UR_CGEX_MAIN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM4_1_UR_CGEX_ALT = 0x700;
        constexpr   int PG_URAM4_1_UR_CGEX_ALT_OFFSET = 8;
        constexpr   int PG_URAM4_1_UR_CGEX_ALT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM4_1_UR_CGEY_INV = 0x800;
        constexpr   int PG_URAM4_1_UR_CGEY_INV_OFFSET = 11;
        constexpr   int PG_URAM4_1_UR_CGEY_INV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM4_1_UR_CGEY_MAIN = 0x7000;
        constexpr   int PG_URAM4_1_UR_CGEY_MAIN_OFFSET = 12;
        constexpr   int PG_URAM4_1_UR_CGEY_MAIN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM4_1_UR_CGEY_ALT = 0x38000;
        constexpr   int PG_URAM4_1_UR_CGEY_ALT_OFFSET = 15;
        constexpr   int PG_URAM4_1_UR_CGEY_ALT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM4_1_UR_CGEZ_INV = 0x40000;
        constexpr   int PG_URAM4_1_UR_CGEZ_INV_OFFSET = 18;
        constexpr   int PG_URAM4_1_UR_CGEZ_INV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM4_1_UR_CGEZ_MAIN = 0x380000;
        constexpr   int PG_URAM4_1_UR_CGEZ_MAIN_OFFSET = 19;
        constexpr   int PG_URAM4_1_UR_CGEZ_MAIN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM4_1_UR_CGEZ_ALT = 0x1c00000;
        constexpr   int PG_URAM4_1_UR_CGEZ_ALT_OFFSET = 22;
        constexpr   int PG_URAM4_1_UR_CGEZ_ALT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM4_1_UR_CGE_LK = 0x1e000000;
        constexpr   int PG_URAM4_1_UR_CGE_LK_OFFSET = 25;
        constexpr   int PG_URAM4_1_UR_CGE_LK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM4_1_UR_CGFX_MAIN = 0xe0000000;
        constexpr   int PG_URAM4_1_UR_CGFX_MAIN_OFFSET = 29;
        constexpr   int PG_URAM4_1_UR_CGFX_MAIN_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_URAM5_1
        constexpr  XDB::REG_ADDR_TYPE PG_URAM5_1 = 0x654000;
        constexpr   XDB::REG_MASK_TYPE PG_URAM5_1_UR_CGFX_INV = 0x1;
        constexpr   int PG_URAM5_1_UR_CGFX_INV_OFFSET = 0;
        constexpr   int PG_URAM5_1_UR_CGFX_INV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM5_1_UR_CGFX_ALT = 0xe;
        constexpr   int PG_URAM5_1_UR_CGFX_ALT_OFFSET = 1;
        constexpr   int PG_URAM5_1_UR_CGFX_ALT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM5_1_UR_CGFY_INV = 0x10;
        constexpr   int PG_URAM5_1_UR_CGFY_INV_OFFSET = 4;
        constexpr   int PG_URAM5_1_UR_CGFY_INV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM5_1_UR_CGFY_MAIN = 0xe0;
        constexpr   int PG_URAM5_1_UR_CGFY_MAIN_OFFSET = 5;
        constexpr   int PG_URAM5_1_UR_CGFY_MAIN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM5_1_UR_CGFY_ALT = 0x700;
        constexpr   int PG_URAM5_1_UR_CGFY_ALT_OFFSET = 8;
        constexpr   int PG_URAM5_1_UR_CGFY_ALT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM5_1_UR_CGFZ_INV = 0x800;
        constexpr   int PG_URAM5_1_UR_CGFZ_INV_OFFSET = 11;
        constexpr   int PG_URAM5_1_UR_CGFZ_INV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM5_1_UR_CGFZ_MAIN = 0x7000;
        constexpr   int PG_URAM5_1_UR_CGFZ_MAIN_OFFSET = 12;
        constexpr   int PG_URAM5_1_UR_CGFZ_MAIN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM5_1_UR_CGFZ_ALT = 0x38000;
        constexpr   int PG_URAM5_1_UR_CGFZ_ALT_OFFSET = 15;
        constexpr   int PG_URAM5_1_UR_CGFZ_ALT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM5_1_UR_CGF_LK = 0x3c0000;
        constexpr   int PG_URAM5_1_UR_CGF_LK_OFFSET = 18;
        constexpr   int PG_URAM5_1_UR_CGF_LK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM5_1_UR_LD_CGA = 0x400000;
        constexpr   int PG_URAM5_1_UR_LD_CGA_OFFSET = 22;
        constexpr   int PG_URAM5_1_UR_LD_CGA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM5_1_UR_LD_CGB = 0x800000;
        constexpr   int PG_URAM5_1_UR_LD_CGB_OFFSET = 23;
        constexpr   int PG_URAM5_1_UR_LD_CGB_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM5_1_UR_LD_CGC = 0x1000000;
        constexpr   int PG_URAM5_1_UR_LD_CGC_OFFSET = 24;
        constexpr   int PG_URAM5_1_UR_LD_CGC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM5_1_UR_LD_CGD = 0x2000000;
        constexpr   int PG_URAM5_1_UR_LD_CGD_OFFSET = 25;
        constexpr   int PG_URAM5_1_UR_LD_CGD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM5_1_UR_LD_CGE = 0x4000000;
        constexpr   int PG_URAM5_1_UR_LD_CGE_OFFSET = 26;
        constexpr   int PG_URAM5_1_UR_LD_CGE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM5_1_UR_LD_CGF = 0x8000000;
        constexpr   int PG_URAM5_1_UR_LD_CGF_OFFSET = 27;
        constexpr   int PG_URAM5_1_UR_LD_CGF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM5_1_UR_LD_CG_X = 0x10000000;
        constexpr   int PG_URAM5_1_UR_LD_CG_X_OFFSET = 28;
        constexpr   int PG_URAM5_1_UR_LD_CG_X_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM5_1_UR_LD_CG_Y = 0x20000000;
        constexpr   int PG_URAM5_1_UR_LD_CG_Y_OFFSET = 29;
        constexpr   int PG_URAM5_1_UR_LD_CG_Y_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM5_1_UR_LD_CG_Z = 0x40000000;
        constexpr   int PG_URAM5_1_UR_LD_CG_Z_OFFSET = 30;
        constexpr   int PG_URAM5_1_UR_LD_CG_Z_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM5_1_UR_LD_LC3 = 0x80000000;
        constexpr   int PG_URAM5_1_UR_LD_LC3_OFFSET = 31;
        constexpr   int PG_URAM5_1_UR_LD_LC3_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_URAM6_1
        constexpr  XDB::REG_ADDR_TYPE PG_URAM6_1 = 0x658000;
        constexpr   XDB::REG_MASK_TYPE PG_URAM6_1_UR_LD_DAT0 = 0xffffffff;
        constexpr   int PG_URAM6_1_UR_LD_DAT0_OFFSET = 0;
        constexpr   int PG_URAM6_1_UR_LD_DAT0_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_URAM7_1
        constexpr  XDB::REG_ADDR_TYPE PG_URAM7_1 = 0x65c000;
        constexpr   XDB::REG_MASK_TYPE PG_URAM7_1_UR_LD_DAT1 = 0xff;
        constexpr   int PG_URAM7_1_UR_LD_DAT1_OFFSET = 0;
        constexpr   int PG_URAM7_1_UR_LD_DAT1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM7_1_UR_LD_EN = 0x100;
        constexpr   int PG_URAM7_1_UR_LD_EN_OFFSET = 8;
        constexpr   int PG_URAM7_1_UR_LD_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM7_1_UR_LD_EOC = 0x200;
        constexpr   int PG_URAM7_1_UR_LD_EOC_OFFSET = 9;
        constexpr   int PG_URAM7_1_UR_LD_EOC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM7_1_UR_REF_BRA_EN = 0x400;
        constexpr   int PG_URAM7_1_UR_REF_BRA_EN_OFFSET = 10;
        constexpr   int PG_URAM7_1_UR_REF_BRA_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM7_1_UR_RPT = 0x800;
        constexpr   int PG_URAM7_1_UR_RPT_OFFSET = 11;
        constexpr   int PG_URAM7_1_UR_RPT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM7_1_UR_STOP = 0x1000;
        constexpr   int PG_URAM7_1_UR_STOP_OFFSET = 12;
        constexpr   int PG_URAM7_1_UR_STOP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM7_1_UR_CG_CMPX = 0x2000;
        constexpr   int PG_URAM7_1_UR_CG_CMPX_OFFSET = 13;
        constexpr   int PG_URAM7_1_UR_CG_CMPX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM7_1_UR_CG_CMPY = 0x4000;
        constexpr   int PG_URAM7_1_UR_CG_CMPY_OFFSET = 14;
        constexpr   int PG_URAM7_1_UR_CG_CMPY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM7_1_UR_CG_CMPZ = 0x8000;
        constexpr   int PG_URAM7_1_UR_CG_CMPZ_OFFSET = 15;
        constexpr   int PG_URAM7_1_UR_CG_CMPZ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM7_1_UR_TS = 0xff0000;
        constexpr   int PG_URAM7_1_UR_TS_OFFSET = 16;
        constexpr   int PG_URAM7_1_UR_TS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM7_1_UR_SS = 0xff000000;
        constexpr   int PG_URAM7_1_UR_SS_OFFSET = 24;
        constexpr   int PG_URAM7_1_UR_SS_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_URAM8_1
        constexpr  XDB::REG_ADDR_TYPE PG_URAM8_1 = 0x660000;
        constexpr   XDB::REG_MASK_TYPE PG_URAM8_1_UR_STOP_FAIL = 0x1;
        constexpr   int PG_URAM8_1_UR_STOP_FAIL_OFFSET = 0;
        constexpr   int PG_URAM8_1_UR_STOP_FAIL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM8_1_UR_STOP_MAT = 0x2;
        constexpr   int PG_URAM8_1_UR_STOP_MAT_OFFSET = 1;
        constexpr   int PG_URAM8_1_UR_STOP_MAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM8_1_UR_BRA_MAT = 0x4;
        constexpr   int PG_URAM8_1_UR_BRA_MAT_OFFSET = 2;
        constexpr   int PG_URAM8_1_UR_BRA_MAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM8_1_UR_BRA_NO_MAT = 0x8;
        constexpr   int PG_URAM8_1_UR_BRA_NO_MAT_OFFSET = 3;
        constexpr   int PG_URAM8_1_UR_BRA_NO_MAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM8_1_UR_PF_EN = 0x10;
        constexpr   int PG_URAM8_1_UR_PF_EN_OFFSET = 4;
        constexpr   int PG_URAM8_1_UR_PF_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM8_1_UR_SCOP = 0x20;
        constexpr   int PG_URAM8_1_UR_SCOP_OFFSET = 5;
        constexpr   int PG_URAM8_1_UR_SCOP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM8_1_UR_STV = 0x40;
        constexpr   int PG_URAM8_1_UR_STV_OFFSET = 6;
        constexpr   int PG_URAM8_1_UR_STV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM8_1_UR_IGNF = 0x80;
        constexpr   int PG_URAM8_1_UR_IGNF_OFFSET = 7;
        constexpr   int PG_URAM8_1_UR_IGNF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM8_1_UR_LVM_EN = 0x100;
        constexpr   int PG_URAM8_1_UR_LVM_EN_OFFSET = 8;
        constexpr   int PG_URAM8_1_UR_LVM_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM8_1_UR_DS_M = 0x1fe00;
        constexpr   int PG_URAM8_1_UR_DS_M_OFFSET = 9;
        constexpr   int PG_URAM8_1_UR_DS_M_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM8_1_UR_STOP_BRA = 0x20000;
        constexpr   int PG_URAM8_1_UR_STOP_BRA_OFFSET = 17;
        constexpr   int PG_URAM8_1_UR_STOP_BRA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM8_1_UR_HLD = 0x40000;
        constexpr   int PG_URAM8_1_UR_HLD_OFFSET = 18;
        constexpr   int PG_URAM8_1_UR_HLD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM8_1_UR_BRA_HLD = 0x80000;
        constexpr   int PG_URAM8_1_UR_BRA_HLD_OFFSET = 19;
        constexpr   int PG_URAM8_1_UR_BRA_HLD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM8_1_UR_BRA_NO_CG = 0x100000;
        constexpr   int PG_URAM8_1_UR_BRA_NO_CG_OFFSET = 20;
        constexpr   int PG_URAM8_1_UR_BRA_NO_CG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM8_1_UR_BRA_NO_FLG = 0x200000;
        constexpr   int PG_URAM8_1_UR_BRA_NO_FLG_OFFSET = 21;
        constexpr   int PG_URAM8_1_UR_BRA_NO_FLG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM8_1_UR_BRA_NO_LC3 = 0x400000;
        constexpr   int PG_URAM8_1_UR_BRA_NO_LC3_OFFSET = 22;
        constexpr   int PG_URAM8_1_UR_BRA_NO_LC3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM8_1_UR_BRA_NO_LC2 = 0x800000;
        constexpr   int PG_URAM8_1_UR_BRA_NO_LC2_OFFSET = 23;
        constexpr   int PG_URAM8_1_UR_BRA_NO_LC2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM8_1_UR_BRA_NO_LC1 = 0x1000000;
        constexpr   int PG_URAM8_1_UR_BRA_NO_LC1_OFFSET = 24;
        constexpr   int PG_URAM8_1_UR_BRA_NO_LC1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM8_1_UR_BRA_NO_LC0 = 0x2000000;
        constexpr   int PG_URAM8_1_UR_BRA_NO_LC0_OFFSET = 25;
        constexpr   int PG_URAM8_1_UR_BRA_NO_LC0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM8_1_UR_BRA_NO_PF = 0x4000000;
        constexpr   int PG_URAM8_1_UR_BRA_NO_PF_OFFSET = 26;
        constexpr   int PG_URAM8_1_UR_BRA_NO_PF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM8_1_UR_BRA_NO_SF = 0x8000000;
        constexpr   int PG_URAM8_1_UR_BRA_NO_SF_OFFSET = 27;
        constexpr   int PG_URAM8_1_UR_BRA_NO_SF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM8_1_UR_FC_A_EN = 0x10000000;
        constexpr   int PG_URAM8_1_UR_FC_A_EN_OFFSET = 28;
        constexpr   int PG_URAM8_1_UR_FC_A_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM8_1_UR_FC_A_RST = 0x20000000;
        constexpr   int PG_URAM8_1_UR_FC_A_RST_OFFSET = 29;
        constexpr   int PG_URAM8_1_UR_FC_A_RST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM8_1_UR_FC_B_EN = 0x40000000;
        constexpr   int PG_URAM8_1_UR_FC_B_EN_OFFSET = 30;
        constexpr   int PG_URAM8_1_UR_FC_B_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM8_1_UR_FC_B_RST = 0x80000000;
        constexpr   int PG_URAM8_1_UR_FC_B_RST_OFFSET = 31;
        constexpr   int PG_URAM8_1_UR_FC_B_RST_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_URAM9_1
        constexpr  XDB::REG_ADDR_TYPE PG_URAM9_1 = 0x664000;
        constexpr   XDB::REG_MASK_TYPE PG_URAM9_1_UR_MC_ADDR = 0xffffff;
        constexpr   int PG_URAM9_1_UR_MC_ADDR_OFFSET = 0;
        constexpr   int PG_URAM9_1_UR_MC_ADDR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM9_1_UR_MC_HOLD = 0x40000000;
        constexpr   int PG_URAM9_1_UR_MC_HOLD_OFFSET = 30;
        constexpr   int PG_URAM9_1_UR_MC_HOLD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM9_1_UR_MC_BRANCH = 0x80000000;
        constexpr   int PG_URAM9_1_UR_MC_BRANCH_OFFSET = 31;
        constexpr   int PG_URAM9_1_UR_MC_BRANCH_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_URAM10_1
        constexpr  XDB::REG_ADDR_TYPE PG_URAM10_1 = 0x668000;
        constexpr   XDB::REG_MASK_TYPE PG_URAM10_1_PG_URAM10 = 0xffffffff;
        constexpr   int PG_URAM10_1_PG_URAM10_OFFSET = 0;
        constexpr   int PG_URAM10_1_PG_URAM10_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_URAM11_1
        constexpr  XDB::REG_ADDR_TYPE PG_URAM11_1 = 0x66c000;
        constexpr   XDB::REG_MASK_TYPE PG_URAM11_1_UR_DS_N = 0xff;
        constexpr   int PG_URAM11_1_UR_DS_N_OFFSET = 0;
        constexpr   int PG_URAM11_1_UR_DS_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM11_1_UR_ADD_M = 0x700;
        constexpr   int PG_URAM11_1_UR_ADD_M_OFFSET = 8;
        constexpr   int PG_URAM11_1_UR_ADD_M_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM11_1_UR_ADD_N = 0x3800;
        constexpr   int PG_URAM11_1_UR_ADD_N_OFFSET = 11;
        constexpr   int PG_URAM11_1_UR_ADD_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM11_1_UR_DAT_M = 0x1c000;
        constexpr   int PG_URAM11_1_UR_DAT_M_OFFSET = 14;
        constexpr   int PG_URAM11_1_UR_DAT_M_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM11_1_UR_DAT_N = 0xe0000;
        constexpr   int PG_URAM11_1_UR_DAT_N_OFFSET = 17;
        constexpr   int PG_URAM11_1_UR_DAT_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM11_1_UR_CG_INV_EOC = 0x100000;
        constexpr   int PG_URAM11_1_UR_CG_INV_EOC_OFFSET = 20;
        constexpr   int PG_URAM11_1_UR_CG_INV_EOC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM11_1_UR_BRA_PF = 0x200000;
        constexpr   int PG_URAM11_1_UR_BRA_PF_OFFSET = 21;
        constexpr   int PG_URAM11_1_UR_BRA_PF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM11_1_UR_BRA_SF = 0x400000;
        constexpr   int PG_URAM11_1_UR_BRA_SF_OFFSET = 22;
        constexpr   int PG_URAM11_1_UR_BRA_SF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM11_1_UR_STOP_NO_BRA = 0x800000;
        constexpr   int PG_URAM11_1_UR_STOP_NO_BRA_OFFSET = 23;
        constexpr   int PG_URAM11_1_UR_STOP_NO_BRA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM11_1_UR_BRA_ANC_BZ = 0x1000000;
        constexpr   int PG_URAM11_1_UR_BRA_ANC_BZ_OFFSET = 24;
        constexpr   int PG_URAM11_1_UR_BRA_ANC_BZ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM11_1_UR_BRA_NO_ANC_BZ = 0x2000000;
        constexpr   int PG_URAM11_1_UR_BRA_NO_ANC_BZ_OFFSET = 25;
        constexpr   int PG_URAM11_1_UR_BRA_NO_ANC_BZ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM11_1_UR_BRA_LVM = 0x4000000;
        constexpr   int PG_URAM11_1_UR_BRA_LVM_OFFSET = 26;
        constexpr   int PG_URAM11_1_UR_BRA_LVM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM11_1_UR_BRA_NO_LVM = 0x8000000;
        constexpr   int PG_URAM11_1_UR_BRA_NO_LVM_OFFSET = 27;
        constexpr   int PG_URAM11_1_UR_BRA_NO_LVM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM11_1_UR_BRA_INV = 0x10000000;
        constexpr   int PG_URAM11_1_UR_BRA_INV_OFFSET = 28;
        constexpr   int PG_URAM11_1_UR_BRA_INV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM11_1_UR_LVM_CNTR_EN = 0x20000000;
        constexpr   int PG_URAM11_1_UR_LVM_CNTR_EN_OFFSET = 29;
        constexpr   int PG_URAM11_1_UR_LVM_CNTR_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM11_1_UR_DBM_EN = 0x40000000;
        constexpr   int PG_URAM11_1_UR_DBM_EN_OFFSET = 30;
        constexpr   int PG_URAM11_1_UR_DBM_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM11_1_UR_ECR_EN = 0x80000000;
        constexpr   int PG_URAM11_1_UR_ECR_EN_OFFSET = 31;
        constexpr   int PG_URAM11_1_UR_ECR_EN_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_URAM12_1
        constexpr  XDB::REG_ADDR_TYPE PG_URAM12_1 = 0x670000;
        constexpr   XDB::REG_MASK_TYPE PG_URAM12_1_UR_MAT = 0xffff;
        constexpr   int PG_URAM12_1_UR_MAT_OFFSET = 0;
        constexpr   int PG_URAM12_1_UR_MAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM12_1_UR_BRA_CG = 0x10000;
        constexpr   int PG_URAM12_1_UR_BRA_CG_OFFSET = 16;
        constexpr   int PG_URAM12_1_UR_BRA_CG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM12_1_UR_LD_OPC = 0x3e0000;
        constexpr   int PG_URAM12_1_UR_LD_OPC_OFFSET = 17;
        constexpr   int PG_URAM12_1_UR_LD_OPC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM12_1_UR_EM_CFG_SEL = 0xc00000;
        constexpr   int PG_URAM12_1_UR_EM_CFG_SEL_OFFSET = 22;
        constexpr   int PG_URAM12_1_UR_EM_CFG_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM12_1_UR_BRA_DRAM_BZ = 0x1000000;
        constexpr   int PG_URAM12_1_UR_BRA_DRAM_BZ_OFFSET = 24;
        constexpr   int PG_URAM12_1_UR_BRA_DRAM_BZ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM12_1_UR_BRA_NO_DRAM_BZ = 0x2000000;
        constexpr   int PG_URAM12_1_UR_BRA_NO_DRAM_BZ_OFFSET = 25;
        constexpr   int PG_URAM12_1_UR_BRA_NO_DRAM_BZ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM12_1_UR_REF_LD_EN = 0x4000000;
        constexpr   int PG_URAM12_1_UR_REF_LD_EN_OFFSET = 26;
        constexpr   int PG_URAM12_1_UR_REF_LD_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM12_1_UR_REF_CNT_EN = 0x8000000;
        constexpr   int PG_URAM12_1_UR_REF_CNT_EN_OFFSET = 27;
        constexpr   int PG_URAM12_1_UR_REF_CNT_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM12_1_UR_BRA_EM0_ECR = 0x10000000;
        constexpr   int PG_URAM12_1_UR_BRA_EM0_ECR_OFFSET = 28;
        constexpr   int PG_URAM12_1_UR_BRA_EM0_ECR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM12_1_UR_BRA_NO_EM0_ECR = 0x20000000;
        constexpr   int PG_URAM12_1_UR_BRA_NO_EM0_ECR_OFFSET = 29;
        constexpr   int PG_URAM12_1_UR_BRA_NO_EM0_ECR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM12_1_UR_BRA_EM1_ECR = 0x40000000;
        constexpr   int PG_URAM12_1_UR_BRA_EM1_ECR_OFFSET = 30;
        constexpr   int PG_URAM12_1_UR_BRA_EM1_ECR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM12_1_UR_BRA_NO_EM1_ECR = 0x80000000;
        constexpr   int PG_URAM12_1_UR_BRA_NO_EM1_ECR_OFFSET = 31;
        constexpr   int PG_URAM12_1_UR_BRA_NO_EM1_ECR_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_URAM13_1
        constexpr  XDB::REG_ADDR_TYPE PG_URAM13_1 = 0x674000;
        constexpr   XDB::REG_MASK_TYPE PG_URAM13_1_UR_RST_LC0 = 0x1;
        constexpr   int PG_URAM13_1_UR_RST_LC0_OFFSET = 0;
        constexpr   int PG_URAM13_1_UR_RST_LC0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM13_1_UR_RST_LC1 = 0x2;
        constexpr   int PG_URAM13_1_UR_RST_LC1_OFFSET = 1;
        constexpr   int PG_URAM13_1_UR_RST_LC1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM13_1_UR_RST_LC2 = 0x4;
        constexpr   int PG_URAM13_1_UR_RST_LC2_OFFSET = 2;
        constexpr   int PG_URAM13_1_UR_RST_LC2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM13_1_UR_RST_LC3 = 0x8;
        constexpr   int PG_URAM13_1_UR_RST_LC3_OFFSET = 3;
        constexpr   int PG_URAM13_1_UR_RST_LC3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM13_1_UR_RST_MAT = 0x10;
        constexpr   int PG_URAM13_1_UR_RST_MAT_OFFSET = 4;
        constexpr   int PG_URAM13_1_UR_RST_MAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM13_1_UR_BRA_BLK0 = 0x20;
        constexpr   int PG_URAM13_1_UR_BRA_BLK0_OFFSET = 5;
        constexpr   int PG_URAM13_1_UR_BRA_BLK0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM13_1_UR_BRA_NO_BLK0 = 0x40;
        constexpr   int PG_URAM13_1_UR_BRA_NO_BLK0_OFFSET = 6;
        constexpr   int PG_URAM13_1_UR_BRA_NO_BLK0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM13_1_UR_EMU_MEM_SEL = 0xe00;
        constexpr   int PG_URAM13_1_UR_EMU_MEM_SEL_OFFSET = 9;
        constexpr   int PG_URAM13_1_UR_EMU_MEM_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM13_1_UR_BRA_BLK1 = 0x1000;
        constexpr   int PG_URAM13_1_UR_BRA_BLK1_OFFSET = 12;
        constexpr   int PG_URAM13_1_UR_BRA_BLK1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM13_1_UR_BRA_NO_BLK1 = 0x2000;
        constexpr   int PG_URAM13_1_UR_BRA_NO_BLK1_OFFSET = 13;
        constexpr   int PG_URAM13_1_UR_BRA_NO_BLK1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM13_1_UR_BRA_MDF = 0x4000;
        constexpr   int PG_URAM13_1_UR_BRA_MDF_OFFSET = 14;
        constexpr   int PG_URAM13_1_UR_BRA_MDF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM13_1_UR_BRA_NO_MDF = 0x8000;
        constexpr   int PG_URAM13_1_UR_BRA_NO_MDF_OFFSET = 15;
        constexpr   int PG_URAM13_1_UR_BRA_NO_MDF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM13_1_UR_MD_MDF_SEL = 0xf0000;
        constexpr   int PG_URAM13_1_UR_MD_MDF_SEL_OFFSET = 16;
        constexpr   int PG_URAM13_1_UR_MD_MDF_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM13_1_UR_MD_SET_SEL = 0x300000;
        constexpr   int PG_URAM13_1_UR_MD_SET_SEL_OFFSET = 20;
        constexpr   int PG_URAM13_1_UR_MD_SET_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM13_1_UR_MD_SET_EN = 0x400000;
        constexpr   int PG_URAM13_1_UR_MD_SET_EN_OFFSET = 22;
        constexpr   int PG_URAM13_1_UR_MD_SET_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM13_1_UR_CYC_CNT_EN = 0x800000;
        constexpr   int PG_URAM13_1_UR_CYC_CNT_EN_OFFSET = 23;
        constexpr   int PG_URAM13_1_UR_CYC_CNT_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_URAM13_1_UR_FS = 0xff000000;
        constexpr   int PG_URAM13_1_UR_FS_OFFSET = 24;
        constexpr   int PG_URAM13_1_UR_FS_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_MD_FDUT_1
        constexpr  XDB::REG_ADDR_TYPE PG_MD_FDUT_1 = 0x6183a0;
        constexpr   XDB::REG_MASK_TYPE PG_MD_FDUT_1_PG_MD_FDUT = 0xff;
        constexpr   int PG_MD_FDUT_1_PG_MD_FDUT_OFFSET = 0;
        constexpr   int PG_MD_FDUT_1_PG_MD_FDUT_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_MD_DUT_EN_1
        constexpr  XDB::REG_ADDR_TYPE PG_MD_DUT_EN_1 = 0x6183a8;
        constexpr   XDB::REG_MASK_TYPE PG_MD_DUT_EN_1_PG_MD_DUT_EN = 0xff;
        constexpr   int PG_MD_DUT_EN_1_PG_MD_DUT_EN_OFFSET = 0;
        constexpr   int PG_MD_DUT_EN_1_PG_MD_DUT_EN_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_MD_CFG0_1
        constexpr  XDB::REG_ADDR_TYPE PG_MD_CFG0_1 = 0x6183ac;
        constexpr   XDB::REG_MASK_TYPE PG_MD_CFG0_1_PG_MD_CFG0 = 0xf;
        constexpr   int PG_MD_CFG0_1_PG_MD_CFG0_OFFSET = 0;
        constexpr   int PG_MD_CFG0_1_PG_MD_CFG0_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_MD_CFG1_1
        constexpr  XDB::REG_ADDR_TYPE PG_MD_CFG1_1 = 0x60009c;
        constexpr   XDB::REG_MASK_TYPE PG_MD_CFG1_1_PG_MD_CFG1 = 0xf;
        constexpr   int PG_MD_CFG1_1_PG_MD_CFG1_OFFSET = 0;
        constexpr   int PG_MD_CFG1_1_PG_MD_CFG1_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_MD_PFSF_SEL_1
        constexpr  XDB::REG_ADDR_TYPE PG_MD_PFSF_SEL_1 = 0x6183b0;
        constexpr   XDB::REG_MASK_TYPE PG_MD_PFSF_SEL_1_PG_MD_PFSF_SEL = 0x1;
        constexpr   int PG_MD_PFSF_SEL_1_PG_MD_PFSF_SEL_OFFSET = 0;
        constexpr   int PG_MD_PFSF_SEL_1_PG_MD_PFSF_SEL_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_MD_DF_INV_1
        constexpr  XDB::REG_ADDR_TYPE PG_MD_DF_INV_1 = 0x61c044;
        constexpr   XDB::REG_MASK_TYPE PG_MD_DF_INV_1_PG_MD_DF_INV = 0xff;
        constexpr   int PG_MD_DF_INV_1_PG_MD_DF_INV_OFFSET = 0;
        constexpr   int PG_MD_DF_INV_1_PG_MD_DF_INV_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_MD_STOP_EN_1
        constexpr  XDB::REG_ADDR_TYPE PG_MD_STOP_EN_1 = 0x6183b4;
        constexpr   XDB::REG_MASK_TYPE PG_MD_STOP_EN_1_PG_MD_STOP_EN = 0x1;
        constexpr   int PG_MD_STOP_EN_1_PG_MD_STOP_EN_OFFSET = 0;
        constexpr   int PG_MD_STOP_EN_1_PG_MD_STOP_EN_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_MD_LD_SEL_1
        constexpr  XDB::REG_ADDR_TYPE PG_MD_LD_SEL_1 = 0x6183b8;
        constexpr   XDB::REG_MASK_TYPE PG_MD_LD_SEL_1_PG_MD_SET0 = 0xff;
        constexpr   int PG_MD_LD_SEL_1_PG_MD_SET0_OFFSET = 0;
        constexpr   int PG_MD_LD_SEL_1_PG_MD_SET0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_MD_LD_SEL_1_PG_MD_SET1 = 0xff00;
        constexpr   int PG_MD_LD_SEL_1_PG_MD_SET1_OFFSET = 8;
        constexpr   int PG_MD_LD_SEL_1_PG_MD_SET1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_MD_LD_SEL_1_PG_MD_SET2 = 0xff0000;
        constexpr   int PG_MD_LD_SEL_1_PG_MD_SET2_OFFSET = 16;
        constexpr   int PG_MD_LD_SEL_1_PG_MD_SET2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_MD_LD_SEL_1_PG_MD_SET3 = 0xff000000;
        constexpr   int PG_MD_LD_SEL_1_PG_MD_SET3_OFFSET = 24;
        constexpr   int PG_MD_LD_SEL_1_PG_MD_SET3_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_MD_MX_DUT0_1
        constexpr  XDB::REG_ADDR_TYPE PG_MD_MX_DUT0_1 = 0x618000;
        constexpr   XDB::REG_MASK_TYPE PG_MD_MX_DUT0_1_PG_MD_MX_DUT0 = 0x3f;
        constexpr   int PG_MD_MX_DUT0_1_PG_MD_MX_DUT0_OFFSET = 0;
        constexpr   int PG_MD_MX_DUT0_1_PG_MD_MX_DUT0_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_MD_MX_DUT1_1
        constexpr  XDB::REG_ADDR_TYPE PG_MD_MX_DUT1_1 = 0x618080;
        constexpr   XDB::REG_MASK_TYPE PG_MD_MX_DUT1_1_PG_MD_MX_DUT1 = 0x3f;
        constexpr   int PG_MD_MX_DUT1_1_PG_MD_MX_DUT1_OFFSET = 0;
        constexpr   int PG_MD_MX_DUT1_1_PG_MD_MX_DUT1_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_MD_MX_DUT2_1
        constexpr  XDB::REG_ADDR_TYPE PG_MD_MX_DUT2_1 = 0x618100;
        constexpr   XDB::REG_MASK_TYPE PG_MD_MX_DUT2_1_PG_MD_MX_DUT2 = 0x3f;
        constexpr   int PG_MD_MX_DUT2_1_PG_MD_MX_DUT2_OFFSET = 0;
        constexpr   int PG_MD_MX_DUT2_1_PG_MD_MX_DUT2_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_MD_MX_DUT3_1
        constexpr  XDB::REG_ADDR_TYPE PG_MD_MX_DUT3_1 = 0x618180;
        constexpr   XDB::REG_MASK_TYPE PG_MD_MX_DUT3_1_PG_MD_MX_DUT3 = 0x3f;
        constexpr   int PG_MD_MX_DUT3_1_PG_MD_MX_DUT3_OFFSET = 0;
        constexpr   int PG_MD_MX_DUT3_1_PG_MD_MX_DUT3_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_MD_MX_DUT4_1
        constexpr  XDB::REG_ADDR_TYPE PG_MD_MX_DUT4_1 = 0x618200;
        constexpr   XDB::REG_MASK_TYPE PG_MD_MX_DUT4_1_PG_MD_MX_DUT4 = 0x3f;
        constexpr   int PG_MD_MX_DUT4_1_PG_MD_MX_DUT4_OFFSET = 0;
        constexpr   int PG_MD_MX_DUT4_1_PG_MD_MX_DUT4_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_MD_MX_DUT5_1
        constexpr  XDB::REG_ADDR_TYPE PG_MD_MX_DUT5_1 = 0x618280;
        constexpr   XDB::REG_MASK_TYPE PG_MD_MX_DUT5_1_PG_MD_MX_DUT5 = 0x3f;
        constexpr   int PG_MD_MX_DUT5_1_PG_MD_MX_DUT5_OFFSET = 0;
        constexpr   int PG_MD_MX_DUT5_1_PG_MD_MX_DUT5_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_MD_MX_DUT6_1
        constexpr  XDB::REG_ADDR_TYPE PG_MD_MX_DUT6_1 = 0x618300;
        constexpr   XDB::REG_MASK_TYPE PG_MD_MX_DUT6_1_PG_MD_MX_DUT6 = 0x3f;
        constexpr   int PG_MD_MX_DUT6_1_PG_MD_MX_DUT6_OFFSET = 0;
        constexpr   int PG_MD_MX_DUT6_1_PG_MD_MX_DUT6_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_MD_MX_DUT7_1
        constexpr  XDB::REG_ADDR_TYPE PG_MD_MX_DUT7_1 = 0x618380;
        constexpr   XDB::REG_MASK_TYPE PG_MD_MX_DUT7_1_PG_MD_MX_DUT7 = 0x3f;
        constexpr   int PG_MD_MX_DUT7_1_PG_MD_MX_DUT7_OFFSET = 0;
        constexpr   int PG_MD_MX_DUT7_1_PG_MD_MX_DUT7_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_MD_RST_EN_1
        constexpr  XDB::REG_ADDR_TYPE PG_MD_RST_EN_1 = 0x61c000;
        constexpr   XDB::REG_MASK_TYPE PG_MD_RST_EN_1_PG_MD_RST_EN = 0x1;
        constexpr   int PG_MD_RST_EN_1_PG_MD_RST_EN_OFFSET = 0;
        constexpr   int PG_MD_RST_EN_1_PG_MD_RST_EN_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_MD_MX_WE_1
        constexpr  XDB::REG_ADDR_TYPE PG_MD_MX_WE_1 = 0x6183bc;
        constexpr   XDB::REG_MASK_TYPE PG_MD_MX_WE_1_PG_MD_MX_WE = 0xf;
        constexpr   int PG_MD_MX_WE_1_PG_MD_MX_WE_OFFSET = 0;
        constexpr   int PG_MD_MX_WE_1_PG_MD_MX_WE_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_MD_MX_IGNF_1
        constexpr  XDB::REG_ADDR_TYPE PG_MD_MX_IGNF_1 = 0x6183c0;
        constexpr   XDB::REG_MASK_TYPE PG_MD_MX_IGNF_1_PG_MD_MX_IGNF = 0xf;
        constexpr   int PG_MD_MX_IGNF_1_PG_MD_MX_IGNF_OFFSET = 0;
        constexpr   int PG_MD_MX_IGNF_1_PG_MD_MX_IGNF_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_BLK_CNTR_SEL0_1
        constexpr  XDB::REG_ADDR_TYPE PG_BLK_CNTR_SEL0_1 = 0x6183c4;
        constexpr   XDB::REG_MASK_TYPE PG_BLK_CNTR_SEL0_1_PG_BLK_CNTR_SEL0 = 0x1f;
        constexpr   int PG_BLK_CNTR_SEL0_1_PG_BLK_CNTR_SEL0_OFFSET = 0;
        constexpr   int PG_BLK_CNTR_SEL0_1_PG_BLK_CNTR_SEL0_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_REF_HI16_1
        constexpr  XDB::REG_ADDR_TYPE PG_REF_HI16_1 = 0x6183c8;
        constexpr   XDB::REG_MASK_TYPE PG_REF_HI16_1_PG_REF_HI16 = 0x1;
        constexpr   int PG_REF_HI16_1_PG_REF_HI16_OFFSET = 0;
        constexpr   int PG_REF_HI16_1_PG_REF_HI16_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_BAD_BLK_RAM0_1
        constexpr  XDB::REG_ADDR_TYPE PG_BAD_BLK_RAM0_1 = 0x61a000;
        constexpr   XDB::REG_MASK_TYPE PG_BAD_BLK_RAM0_1_PG_BAD_BLK_RAM0 = 0xffffffff;
        constexpr   int PG_BAD_BLK_RAM0_1_PG_BAD_BLK_RAM0_OFFSET = 0;
        constexpr   int PG_BAD_BLK_RAM0_1_PG_BAD_BLK_RAM0_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_BAD_BLK_RAM1_1
        constexpr  XDB::REG_ADDR_TYPE PG_BAD_BLK_RAM1_1 = 0x61e000;
        constexpr   XDB::REG_MASK_TYPE PG_BAD_BLK_RAM1_1_PG_BAD_BLK_RAM1 = 0xffffffff;
        constexpr   int PG_BAD_BLK_RAM1_1_PG_BAD_BLK_RAM1_OFFSET = 0;
        constexpr   int PG_BAD_BLK_RAM1_1_PG_BAD_BLK_RAM1_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_BLK_PFSF_SEL_1
        constexpr  XDB::REG_ADDR_TYPE PG_BLK_PFSF_SEL_1 = 0x6183cc;
        constexpr   XDB::REG_MASK_TYPE PG_BLK_PFSF_SEL_1_PG_BLK_PFSF_SEL = 0x1;
        constexpr   int PG_BLK_PFSF_SEL_1_PG_BLK_PFSF_SEL_OFFSET = 0;
        constexpr   int PG_BLK_PFSF_SEL_1_PG_BLK_PFSF_SEL_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_TOT_SF_SEL_1
        constexpr  XDB::REG_ADDR_TYPE PG_TOT_SF_SEL_1 = 0x61c004;
        constexpr   XDB::REG_MASK_TYPE PG_TOT_SF_SEL_1_PG_TOT_SF_SEL = 0x1;
        constexpr   int PG_TOT_SF_SEL_1_PG_TOT_SF_SEL_OFFSET = 0;
        constexpr   int PG_TOT_SF_SEL_1_PG_TOT_SF_SEL_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_EM_ACT0_1
        constexpr  XDB::REG_ADDR_TYPE PG_EM_ACT0_1 = 0x61c028;
        constexpr   XDB::REG_MASK_TYPE PG_EM_ACT0_1_PG_EM_ACT0 = 0x1;
        constexpr   int PG_EM_ACT0_1_PG_EM_ACT0_OFFSET = 0;
        constexpr   int PG_EM_ACT0_1_PG_EM_ACT0_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_EM_ACT1_1
        constexpr  XDB::REG_ADDR_TYPE PG_EM_ACT1_1 = 0x61c02c;
        constexpr   XDB::REG_MASK_TYPE PG_EM_ACT1_1_PG_EM_ACT1 = 0x1;
        constexpr   int PG_EM_ACT1_1_PG_EM_ACT1_OFFSET = 0;
        constexpr   int PG_EM_ACT1_1_PG_EM_ACT1_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_EM_ACT2_1
        constexpr  XDB::REG_ADDR_TYPE PG_EM_ACT2_1 = 0x61c030;
        constexpr   XDB::REG_MASK_TYPE PG_EM_ACT2_1_PG_EM_ACT2 = 0x1;
        constexpr   int PG_EM_ACT2_1_PG_EM_ACT2_OFFSET = 0;
        constexpr   int PG_EM_ACT2_1_PG_EM_ACT2_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_EM_ACT3_1
        constexpr  XDB::REG_ADDR_TYPE PG_EM_ACT3_1 = 0x61c034;
        constexpr   XDB::REG_MASK_TYPE PG_EM_ACT3_1_PG_EM_ACT3 = 0x1;
        constexpr   int PG_EM_ACT3_1_PG_EM_ACT3_OFFSET = 0;
        constexpr   int PG_EM_ACT3_1_PG_EM_ACT3_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_BLK_MD_EN_1
        constexpr  XDB::REG_ADDR_TYPE PG_BLK_MD_EN_1 = 0x61c038;
        constexpr   XDB::REG_MASK_TYPE PG_BLK_MD_EN_1_PG_BLK_MD_EN = 0x1;
        constexpr   int PG_BLK_MD_EN_1_PG_BLK_MD_EN_OFFSET = 0;
        constexpr   int PG_BLK_MD_EN_1_PG_BLK_MD_EN_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_TP_MIX_M_1
        constexpr  XDB::REG_ADDR_TYPE PG_TP_MIX_M_1 = 0x61c040;
        constexpr   XDB::REG_MASK_TYPE PG_TP_MIX_M_1_PG_TP_MIX_MA = 0xff;
        constexpr   int PG_TP_MIX_M_1_PG_TP_MIX_MA_OFFSET = 0;
        constexpr   int PG_TP_MIX_M_1_PG_TP_MIX_MA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_TP_MIX_M_1_PG_TP_MIX_MB = 0xff00;
        constexpr   int PG_TP_MIX_M_1_PG_TP_MIX_MB_OFFSET = 8;
        constexpr   int PG_TP_MIX_M_1_PG_TP_MIX_MB_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_TP_MIX_N_1
        constexpr  XDB::REG_ADDR_TYPE PG_TP_MIX_N_1 = 0x61c048;
        constexpr   XDB::REG_MASK_TYPE PG_TP_MIX_N_1_PG_TP_MIX_NA = 0xff;
        constexpr   int PG_TP_MIX_N_1_PG_TP_MIX_NA_OFFSET = 0;
        constexpr   int PG_TP_MIX_N_1_PG_TP_MIX_NA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PG_TP_MIX_N_1_PG_TP_MIX_NB = 0xff00;
        constexpr   int PG_TP_MIX_N_1_PG_TP_MIX_NB_OFFSET = 8;
        constexpr   int PG_TP_MIX_N_1_PG_TP_MIX_NB_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_ECR_ADD_MIN_1
        constexpr  XDB::REG_ADDR_TYPE PG_ECR_ADD_MIN_1 = 0x61c090;
        constexpr   XDB::REG_MASK_TYPE PG_ECR_ADD_MIN_1_PG_ECR_ADD_MIN = 0xffffffff;
        constexpr   int PG_ECR_ADD_MIN_1_PG_ECR_ADD_MIN_OFFSET = 0;
        constexpr   int PG_ECR_ADD_MIN_1_PG_ECR_ADD_MIN_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_ECR_ADD_MAX_1
        constexpr  XDB::REG_ADDR_TYPE PG_ECR_ADD_MAX_1 = 0x61c094;
        constexpr   XDB::REG_MASK_TYPE PG_ECR_ADD_MAX_1_PG_ECR_ADD_MAX = 0xffffffff;
        constexpr   int PG_ECR_ADD_MAX_1_PG_ECR_ADD_MAX_OFFSET = 0;
        constexpr   int PG_ECR_ADD_MAX_1_PG_ECR_ADD_MAX_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_K2_XA_1
        constexpr  XDB::REG_ADDR_TYPE PG_K2_XA_1 = 0x61c098;
        constexpr   XDB::REG_MASK_TYPE PG_K2_XA_1_PG_K2_XA = 0x1;
        constexpr   int PG_K2_XA_1_PG_K2_XA_OFFSET = 0;
        constexpr   int PG_K2_XA_1_PG_K2_XA_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_LVM_ADD_MIN_1
        constexpr  XDB::REG_ADDR_TYPE PG_LVM_ADD_MIN_1 = 0x61c09c;
        constexpr   XDB::REG_MASK_TYPE PG_LVM_ADD_MIN_1_PG_LVM_ADD_MIN = 0xffffffff;
        constexpr   int PG_LVM_ADD_MIN_1_PG_LVM_ADD_MIN_OFFSET = 0;
        constexpr   int PG_LVM_ADD_MIN_1_PG_LVM_ADD_MIN_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_LVM_ADD_MAX_1
        constexpr  XDB::REG_ADDR_TYPE PG_LVM_ADD_MAX_1 = 0x61c0bc;
        constexpr   XDB::REG_MASK_TYPE PG_LVM_ADD_MAX_1_PG_LVM_ADD_MAX = 0xffffffff;
        constexpr   int PG_LVM_ADD_MAX_1_PG_LVM_ADD_MAX_OFFSET = 0;
        constexpr   int PG_LVM_ADD_MAX_1_PG_LVM_ADD_MAX_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_FLG_DEL_SEL_1
        constexpr  XDB::REG_ADDR_TYPE PG_FLG_DEL_SEL_1 = 0x61c800;
        constexpr   XDB::REG_MASK_TYPE PG_FLG_DEL_SEL_1_PG_FLG_DEL_SEL = 0xf;
        constexpr   int PG_FLG_DEL_SEL_1_PG_FLG_DEL_SEL_OFFSET = 0;
        constexpr   int PG_FLG_DEL_SEL_1_PG_FLG_DEL_SEL_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_RAM_SUB_RTN_STCK_1
        constexpr  XDB::REG_ADDR_TYPE PG_RAM_SUB_RTN_STCK_1 = 0x684f00;
        constexpr   XDB::REG_MASK_TYPE PG_RAM_SUB_RTN_STCK_1_PG_RAM_SUB_RTN_STCK = 0x7ff;
        constexpr   int PG_RAM_SUB_RTN_STCK_1_PG_RAM_SUB_RTN_STCK_OFFSET = 0;
        constexpr   int PG_RAM_SUB_RTN_STCK_1_PG_RAM_SUB_RTN_STCK_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_SHTC_DG_FF_1
        constexpr  XDB::REG_ADDR_TYPE PG_SHTC_DG_FF_1 = 0x684f40;
        constexpr   XDB::REG_MASK_TYPE PG_SHTC_DG_FF_1_PG_SHTC_DG_FF = 0xffffffff;
        constexpr   int PG_SHTC_DG_FF_1_PG_SHTC_DG_FF_OFFSET = 0;
        constexpr   int PG_SHTC_DG_FF_1_PG_SHTC_DG_FF_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_SHTC_DG_FF_MSB_1
        constexpr  XDB::REG_ADDR_TYPE PG_SHTC_DG_FF_MSB_1 = 0x684f80;
        constexpr   XDB::REG_MASK_TYPE PG_SHTC_DG_FF_MSB_1_PG_SHTC_DG_FF_MSB = 0xffff;
        constexpr   int PG_SHTC_DG_FF_MSB_1_PG_SHTC_DG_FF_MSB_OFFSET = 0;
        constexpr   int PG_SHTC_DG_FF_MSB_1_PG_SHTC_DG_FF_MSB_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_STOP_SF_1
        constexpr  XDB::REG_ADDR_TYPE PG_STOP_SF_1 = 0x6183fc;
        constexpr   XDB::REG_MASK_TYPE PG_STOP_SF_1_PG_STOP_SF = 0x1;
        constexpr   int PG_STOP_SF_1_PG_STOP_SF_OFFSET = 0;
        constexpr   int PG_STOP_SF_1_PG_STOP_SF_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_PF_STRT_1
        constexpr  XDB::REG_ADDR_TYPE PG_PF_STRT_1 = 0x61cc00;
        constexpr   XDB::REG_MASK_TYPE PG_PF_STRT_1_PG_PF_STRT = 0x1;
        constexpr   int PG_PF_STRT_1_PG_PF_STRT_OFFSET = 0;
        constexpr   int PG_PF_STRT_1_PG_PF_STRT_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_PF_END_1
        constexpr  XDB::REG_ADDR_TYPE PG_PF_END_1 = 0x61cc04;
        constexpr   XDB::REG_MASK_TYPE PG_PF_END_1_PG_PF_END = 0x1;
        constexpr   int PG_PF_END_1_PG_PF_END_OFFSET = 0;
        constexpr   int PG_PF_END_1_PG_PF_END_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_SF_CLCT_1
        constexpr  XDB::REG_ADDR_TYPE PG_SF_CLCT_1 = 0x61cc20;
        constexpr   XDB::REG_MASK_TYPE PG_SF_CLCT_1_PG_SF_CLCT = 0x1f;
        constexpr   int PG_SF_CLCT_1_PG_SF_CLCT_OFFSET = 0;
        constexpr   int PG_SF_CLCT_1_PG_SF_CLCT_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_SF_END_1
        constexpr  XDB::REG_ADDR_TYPE PG_SF_END_1 = 0x61cc24;
        constexpr   XDB::REG_MASK_TYPE PG_SF_END_1_PG_SF_END = 0x1;
        constexpr   int PG_SF_END_1_PG_SF_END_OFFSET = 0;
        constexpr   int PG_SF_END_1_PG_SF_END_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_SF_DEL_1
        constexpr  XDB::REG_ADDR_TYPE PG_SF_DEL_1 = 0x61cc28;
        constexpr   XDB::REG_MASK_TYPE PG_SF_DEL_1_PG_SF_DEL = 0x1f;
        constexpr   int PG_SF_DEL_1_PG_SF_DEL_OFFSET = 0;
        constexpr   int PG_SF_DEL_1_PG_SF_DEL_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_SF_BACK_DEL_1
        constexpr  XDB::REG_ADDR_TYPE PG_SF_BACK_DEL_1 = 0x61cc2c;
        constexpr   XDB::REG_MASK_TYPE PG_SF_BACK_DEL_1_PG_SF_BACK_DEL = 0x1f;
        constexpr   int PG_SF_BACK_DEL_1_PG_SF_BACK_DEL_OFFSET = 0;
        constexpr   int PG_SF_BACK_DEL_1_PG_SF_BACK_DEL_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_SF_IN_DEL_1
        constexpr  XDB::REG_ADDR_TYPE PG_SF_IN_DEL_1 = 0x61cc30;
        constexpr   XDB::REG_MASK_TYPE PG_SF_IN_DEL_1_PG_SF_IN_DEL = 0x1f;
        constexpr   int PG_SF_IN_DEL_1_PG_SF_IN_DEL_OFFSET = 0;
        constexpr   int PG_SF_IN_DEL_1_PG_SF_IN_DEL_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_SF_BACK_OUT_DEL_1
        constexpr  XDB::REG_ADDR_TYPE PG_SF_BACK_OUT_DEL_1 = 0x61cc34;
        constexpr   XDB::REG_MASK_TYPE PG_SF_BACK_OUT_DEL_1_PG_SF_BACK_OUT_DEL = 0x1f;
        constexpr   int PG_SF_BACK_OUT_DEL_1_PG_SF_BACK_OUT_DEL_OFFSET = 0;
        constexpr   int PG_SF_BACK_OUT_DEL_1_PG_SF_BACK_OUT_DEL_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_SF_OUT_REG_1
        constexpr  XDB::REG_ADDR_TYPE PG_SF_OUT_REG_1 = 0x61cc38;
        constexpr   XDB::REG_MASK_TYPE PG_SF_OUT_REG_1_PG_SF_OUT_REG = 0x1;
        constexpr   int PG_SF_OUT_REG_1_PG_SF_OUT_REG_OFFSET = 0;
        constexpr   int PG_SF_OUT_REG_1_PG_SF_OUT_REG_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_SF_IN_BACK_REG_1
        constexpr  XDB::REG_ADDR_TYPE PG_SF_IN_BACK_REG_1 = 0x61cc3c;
        constexpr   XDB::REG_MASK_TYPE PG_SF_IN_BACK_REG_1_PG_SF_IN_BACK_REG = 0x1;
        constexpr   int PG_SF_IN_BACK_REG_1_PG_SF_IN_BACK_REG_OFFSET = 0;
        constexpr   int PG_SF_IN_BACK_REG_1_PG_SF_IN_BACK_REG_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_ANC_BSY_CLCT_1
        constexpr  XDB::REG_ADDR_TYPE PG_ANC_BSY_CLCT_1 = 0x61cc40;
        constexpr   XDB::REG_MASK_TYPE PG_ANC_BSY_CLCT_1_PG_ANC_BSY_CLCT = 0x1f;
        constexpr   int PG_ANC_BSY_CLCT_1_PG_ANC_BSY_CLCT_OFFSET = 0;
        constexpr   int PG_ANC_BSY_CLCT_1_PG_ANC_BSY_CLCT_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_ANC_BSY_END_1
        constexpr  XDB::REG_ADDR_TYPE PG_ANC_BSY_END_1 = 0x61cc44;
        constexpr   XDB::REG_MASK_TYPE PG_ANC_BSY_END_1_PG_ANC_BSY_END = 0x1;
        constexpr   int PG_ANC_BSY_END_1_PG_ANC_BSY_END_OFFSET = 0;
        constexpr   int PG_ANC_BSY_END_1_PG_ANC_BSY_END_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_ANC_BSY_DEL_1
        constexpr  XDB::REG_ADDR_TYPE PG_ANC_BSY_DEL_1 = 0x61cc48;
        constexpr   XDB::REG_MASK_TYPE PG_ANC_BSY_DEL_1_PG_ANC_BSY_DEL = 0x1f;
        constexpr   int PG_ANC_BSY_DEL_1_PG_ANC_BSY_DEL_OFFSET = 0;
        constexpr   int PG_ANC_BSY_DEL_1_PG_ANC_BSY_DEL_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_ANC_BSY_BACK_DEL_1
        constexpr  XDB::REG_ADDR_TYPE PG_ANC_BSY_BACK_DEL_1 = 0x61cc4c;
        constexpr   XDB::REG_MASK_TYPE PG_ANC_BSY_BACK_DEL_1_PG_ANC_BSY_BACK_DEL = 0x1f;
        constexpr   int PG_ANC_BSY_BACK_DEL_1_PG_ANC_BSY_BACK_DEL_OFFSET = 0;
        constexpr   int PG_ANC_BSY_BACK_DEL_1_PG_ANC_BSY_BACK_DEL_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_ANC_BSY_IN_DEL_1
        constexpr  XDB::REG_ADDR_TYPE PG_ANC_BSY_IN_DEL_1 = 0x61cc50;
        constexpr   XDB::REG_MASK_TYPE PG_ANC_BSY_IN_DEL_1_PG_ANC_BSY_IN_DEL = 0x1f;
        constexpr   int PG_ANC_BSY_IN_DEL_1_PG_ANC_BSY_IN_DEL_OFFSET = 0;
        constexpr   int PG_ANC_BSY_IN_DEL_1_PG_ANC_BSY_IN_DEL_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_ANC_BSY_BACK_OUT_DEL_1
        constexpr  XDB::REG_ADDR_TYPE PG_ANC_BSY_BACK_OUT_DEL_1 = 0x61cc54;
        constexpr   XDB::REG_MASK_TYPE PG_ANC_BSY_BACK_OUT_DEL_1_PG_ANC_BSY_BACK_OUT_DEL = 0x1f;
        constexpr   int PG_ANC_BSY_BACK_OUT_DEL_1_PG_ANC_BSY_BACK_OUT_DEL_OFFSET = 0;
        constexpr   int PG_ANC_BSY_BACK_OUT_DEL_1_PG_ANC_BSY_BACK_OUT_DEL_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_ANC_BSY_OUT_REG_1
        constexpr  XDB::REG_ADDR_TYPE PG_ANC_BSY_OUT_REG_1 = 0x61cc58;
        constexpr   XDB::REG_MASK_TYPE PG_ANC_BSY_OUT_REG_1_PG_ANC_BSY_OUT_REG = 0x1;
        constexpr   int PG_ANC_BSY_OUT_REG_1_PG_ANC_BSY_OUT_REG_OFFSET = 0;
        constexpr   int PG_ANC_BSY_OUT_REG_1_PG_ANC_BSY_OUT_REG_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_ANC_BSY_IN_BACK_REG_1
        constexpr  XDB::REG_ADDR_TYPE PG_ANC_BSY_IN_BACK_REG_1 = 0x61cc5c;
        constexpr   XDB::REG_MASK_TYPE PG_ANC_BSY_IN_BACK_REG_1_PG_ANC_BSY_IN_BACK_REG = 0x1;
        constexpr   int PG_ANC_BSY_IN_BACK_REG_1_PG_ANC_BSY_IN_BACK_REG_OFFSET = 0;
        constexpr   int PG_ANC_BSY_IN_BACK_REG_1_PG_ANC_BSY_IN_BACK_REG_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_DRAM_BSY_CLCT_1
        constexpr  XDB::REG_ADDR_TYPE PG_DRAM_BSY_CLCT_1 = 0x61cc60;
        constexpr   XDB::REG_MASK_TYPE PG_DRAM_BSY_CLCT_1_PG_DRAM_BSY_CLCT = 0x1f;
        constexpr   int PG_DRAM_BSY_CLCT_1_PG_DRAM_BSY_CLCT_OFFSET = 0;
        constexpr   int PG_DRAM_BSY_CLCT_1_PG_DRAM_BSY_CLCT_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_DRAM_BSY_END_1
        constexpr  XDB::REG_ADDR_TYPE PG_DRAM_BSY_END_1 = 0x61cc64;
        constexpr   XDB::REG_MASK_TYPE PG_DRAM_BSY_END_1_PG_DRAM_BSY_END = 0x1;
        constexpr   int PG_DRAM_BSY_END_1_PG_DRAM_BSY_END_OFFSET = 0;
        constexpr   int PG_DRAM_BSY_END_1_PG_DRAM_BSY_END_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_DRAM_BSY_DEL_1
        constexpr  XDB::REG_ADDR_TYPE PG_DRAM_BSY_DEL_1 = 0x61cc68;
        constexpr   XDB::REG_MASK_TYPE PG_DRAM_BSY_DEL_1_PG_DRAM_BSY_DEL = 0x1f;
        constexpr   int PG_DRAM_BSY_DEL_1_PG_DRAM_BSY_DEL_OFFSET = 0;
        constexpr   int PG_DRAM_BSY_DEL_1_PG_DRAM_BSY_DEL_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_DRAM_BSY_BACK_DEL_1
        constexpr  XDB::REG_ADDR_TYPE PG_DRAM_BSY_BACK_DEL_1 = 0x61cc6c;
        constexpr   XDB::REG_MASK_TYPE PG_DRAM_BSY_BACK_DEL_1_PG_DRAM_BSY_BACK_DEL = 0x1f;
        constexpr   int PG_DRAM_BSY_BACK_DEL_1_PG_DRAM_BSY_BACK_DEL_OFFSET = 0;
        constexpr   int PG_DRAM_BSY_BACK_DEL_1_PG_DRAM_BSY_BACK_DEL_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_DRAM_BSY_IN_DEL_1
        constexpr  XDB::REG_ADDR_TYPE PG_DRAM_BSY_IN_DEL_1 = 0x61cc70;
        constexpr   XDB::REG_MASK_TYPE PG_DRAM_BSY_IN_DEL_1_PG_DRAM_BSY_IN_DEL = 0x1f;
        constexpr   int PG_DRAM_BSY_IN_DEL_1_PG_DRAM_BSY_IN_DEL_OFFSET = 0;
        constexpr   int PG_DRAM_BSY_IN_DEL_1_PG_DRAM_BSY_IN_DEL_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_DRAM_BSY_BACK_OUT_DEL_1
        constexpr  XDB::REG_ADDR_TYPE PG_DRAM_BSY_BACK_OUT_DEL_1 = 0x61cc74;
        constexpr   XDB::REG_MASK_TYPE PG_DRAM_BSY_BACK_OUT_DEL_1_PG_DRAM_BSY_BACK_OUT_DEL = 0x1f;
        constexpr   int PG_DRAM_BSY_BACK_OUT_DEL_1_PG_DRAM_BSY_BACK_OUT_DEL_OFFSET = 0;
        constexpr   int PG_DRAM_BSY_BACK_OUT_DEL_1_PG_DRAM_BSY_BACK_OUT_DEL_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_DRAM_BSY_OUT_REG_1
        constexpr  XDB::REG_ADDR_TYPE PG_DRAM_BSY_OUT_REG_1 = 0x61cc78;
        constexpr   XDB::REG_MASK_TYPE PG_DRAM_BSY_OUT_REG_1_PG_DRAM_BSY_OUT_REG = 0x1;
        constexpr   int PG_DRAM_BSY_OUT_REG_1_PG_DRAM_BSY_OUT_REG_OFFSET = 0;
        constexpr   int PG_DRAM_BSY_OUT_REG_1_PG_DRAM_BSY_OUT_REG_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_DRAM_BSY_IN_BACK_REG_1
        constexpr  XDB::REG_ADDR_TYPE PG_DRAM_BSY_IN_BACK_REG_1 = 0x61cc7c;
        constexpr   XDB::REG_MASK_TYPE PG_DRAM_BSY_IN_BACK_REG_1_PG_DRAM_BSY_IN_BACK_REG = 0x1;
        constexpr   int PG_DRAM_BSY_IN_BACK_REG_1_PG_DRAM_BSY_IN_BACK_REG_OFFSET = 0;
        constexpr   int PG_DRAM_BSY_IN_BACK_REG_1_PG_DRAM_BSY_IN_BACK_REG_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_IN_EM0_ES_EXT_1
        constexpr  XDB::REG_ADDR_TYPE PG_IN_EM0_ES_EXT_1 = 0x685000;
        constexpr   XDB::REG_MASK_TYPE PG_IN_EM0_ES_EXT_1_PG_IN_EM0_ES_EXT = 0x7ffff;
        constexpr   int PG_IN_EM0_ES_EXT_1_PG_IN_EM0_ES_EXT_OFFSET = 0;
        constexpr   int PG_IN_EM0_ES_EXT_1_PG_IN_EM0_ES_EXT_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_IN_EM0_A_DAT_1
        constexpr  XDB::REG_ADDR_TYPE PG_IN_EM0_A_DAT_1 = 0x685004;
        constexpr   XDB::REG_MASK_TYPE PG_IN_EM0_A_DAT_1_PG_IN_EM0_A_DAT = 0xffffffff;
        constexpr   int PG_IN_EM0_A_DAT_1_PG_IN_EM0_A_DAT_OFFSET = 0;
        constexpr   int PG_IN_EM0_A_DAT_1_PG_IN_EM0_A_DAT_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_IN_EM0_A_DAT_MS_1
        constexpr  XDB::REG_ADDR_TYPE PG_IN_EM0_A_DAT_MS_1 = 0x685008;
        constexpr   XDB::REG_MASK_TYPE PG_IN_EM0_A_DAT_MS_1_PG_IN_EM0_A_DAT_MS = 0xffff;
        constexpr   int PG_IN_EM0_A_DAT_MS_1_PG_IN_EM0_A_DAT_MS_OFFSET = 0;
        constexpr   int PG_IN_EM0_A_DAT_MS_1_PG_IN_EM0_A_DAT_MS_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_IN_EM0_B_DAT_1
        constexpr  XDB::REG_ADDR_TYPE PG_IN_EM0_B_DAT_1 = 0x68500c;
        constexpr   XDB::REG_MASK_TYPE PG_IN_EM0_B_DAT_1_PG_IN_EM0_B_DAT = 0xffffffff;
        constexpr   int PG_IN_EM0_B_DAT_1_PG_IN_EM0_B_DAT_OFFSET = 0;
        constexpr   int PG_IN_EM0_B_DAT_1_PG_IN_EM0_B_DAT_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_IN_EM0_B_DAT_MS_1
        constexpr  XDB::REG_ADDR_TYPE PG_IN_EM0_B_DAT_MS_1 = 0x685010;
        constexpr   XDB::REG_MASK_TYPE PG_IN_EM0_B_DAT_MS_1_PG_IN_EM0_B_DAT_MS = 0xffff;
        constexpr   int PG_IN_EM0_B_DAT_MS_1_PG_IN_EM0_B_DAT_MS_OFFSET = 0;
        constexpr   int PG_IN_EM0_B_DAT_MS_1_PG_IN_EM0_B_DAT_MS_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_IN_EM0_A_DAT_EN_1
        constexpr  XDB::REG_ADDR_TYPE PG_IN_EM0_A_DAT_EN_1 = 0x685014;
        constexpr   XDB::REG_MASK_TYPE PG_IN_EM0_A_DAT_EN_1_PG_IN_EM0_A_DAT_EN = 0x1;
        constexpr   int PG_IN_EM0_A_DAT_EN_1_PG_IN_EM0_A_DAT_EN_OFFSET = 0;
        constexpr   int PG_IN_EM0_A_DAT_EN_1_PG_IN_EM0_A_DAT_EN_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_IN_EM0_B_DAT_EN_1
        constexpr  XDB::REG_ADDR_TYPE PG_IN_EM0_B_DAT_EN_1 = 0x685018;
        constexpr   XDB::REG_MASK_TYPE PG_IN_EM0_B_DAT_EN_1_PG_IN_EM0_B_DAT_EN = 0x1;
        constexpr   int PG_IN_EM0_B_DAT_EN_1_PG_IN_EM0_B_DAT_EN_OFFSET = 0;
        constexpr   int PG_IN_EM0_B_DAT_EN_1_PG_IN_EM0_B_DAT_EN_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_IN_EM0_ECR_FLG_1
        constexpr  XDB::REG_ADDR_TYPE PG_IN_EM0_ECR_FLG_1 = 0x68501c;
        constexpr   XDB::REG_MASK_TYPE PG_IN_EM0_ECR_FLG_1_PG_IN_EM0_ECR_FLG = 0x1;
        constexpr   int PG_IN_EM0_ECR_FLG_1_PG_IN_EM0_ECR_FLG_OFFSET = 0;
        constexpr   int PG_IN_EM0_ECR_FLG_1_PG_IN_EM0_ECR_FLG_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_OUT_EM0_CH_1_SF_1
        constexpr  XDB::REG_ADDR_TYPE PG_OUT_EM0_CH_1_SF_1 = 0x685020;
        constexpr   XDB::REG_MASK_TYPE PG_OUT_EM0_CH_1_SF_1_PG_OUT_EM0_CH_1_SF = 0xffffffff;
        constexpr   int PG_OUT_EM0_CH_1_SF_1_PG_OUT_EM0_CH_1_SF_OFFSET = 0;
        constexpr   int PG_OUT_EM0_CH_1_SF_1_PG_OUT_EM0_CH_1_SF_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_OUT_EM0_CH_1_SF_MS_1
        constexpr  XDB::REG_ADDR_TYPE PG_OUT_EM0_CH_1_SF_MS_1 = 0x685024;
        constexpr   XDB::REG_MASK_TYPE PG_OUT_EM0_CH_1_SF_MS_1_PG_OUT_EM0_CH_1_SF_MS = 0xffff;
        constexpr   int PG_OUT_EM0_CH_1_SF_MS_1_PG_OUT_EM0_CH_1_SF_MS_OFFSET = 0;
        constexpr   int PG_OUT_EM0_CH_1_SF_MS_1_PG_OUT_EM0_CH_1_SF_MS_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_OUT_EM0_CH_2_SF_1
        constexpr  XDB::REG_ADDR_TYPE PG_OUT_EM0_CH_2_SF_1 = 0x685028;
        constexpr   XDB::REG_MASK_TYPE PG_OUT_EM0_CH_2_SF_1_PG_OUT_EM0_CH_2_SF = 0xffffffff;
        constexpr   int PG_OUT_EM0_CH_2_SF_1_PG_OUT_EM0_CH_2_SF_OFFSET = 0;
        constexpr   int PG_OUT_EM0_CH_2_SF_1_PG_OUT_EM0_CH_2_SF_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_OUT_EM0_CH_2_SF_MS_1
        constexpr  XDB::REG_ADDR_TYPE PG_OUT_EM0_CH_2_SF_MS_1 = 0x68502c;
        constexpr   XDB::REG_MASK_TYPE PG_OUT_EM0_CH_2_SF_MS_1_PG_OUT_EM0_CH_2_SF_MS = 0xffff;
        constexpr   int PG_OUT_EM0_CH_2_SF_MS_1_PG_OUT_EM0_CH_2_SF_MS_OFFSET = 0;
        constexpr   int PG_OUT_EM0_CH_2_SF_MS_1_PG_OUT_EM0_CH_2_SF_MS_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_OUT_EM0_ADD_1
        constexpr  XDB::REG_ADDR_TYPE PG_OUT_EM0_ADD_1 = 0x685030;
        constexpr   XDB::REG_MASK_TYPE PG_OUT_EM0_ADD_1_PG_OUT_EM0_ADD = 0xffffffff;
        constexpr   int PG_OUT_EM0_ADD_1_PG_OUT_EM0_ADD_OFFSET = 0;
        constexpr   int PG_OUT_EM0_ADD_1_PG_OUT_EM0_ADD_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_OUT_EM0_ADD_ALT_1
        constexpr  XDB::REG_ADDR_TYPE PG_OUT_EM0_ADD_ALT_1 = 0x685034;
        constexpr   XDB::REG_MASK_TYPE PG_OUT_EM0_ADD_ALT_1_PG_OUT_EM0_ADD_ALT = 0xffffffff;
        constexpr   int PG_OUT_EM0_ADD_ALT_1_PG_OUT_EM0_ADD_ALT_OFFSET = 0;
        constexpr   int PG_OUT_EM0_ADD_ALT_1_PG_OUT_EM0_ADD_ALT_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_OUT_EM_MEM_SEL_1
        constexpr  XDB::REG_ADDR_TYPE PG_OUT_EM_MEM_SEL_1 = 0x685038;
        constexpr   XDB::REG_MASK_TYPE PG_OUT_EM_MEM_SEL_1_PG_OUT_EM_MEM_SEL = 0x7;
        constexpr   int PG_OUT_EM_MEM_SEL_1_PG_OUT_EM_MEM_SEL_OFFSET = 0;
        constexpr   int PG_OUT_EM_MEM_SEL_1_PG_OUT_EM_MEM_SEL_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_OUT_EM_XFR_1
        constexpr  XDB::REG_ADDR_TYPE PG_OUT_EM_XFR_1 = 0x68503c;
        constexpr   XDB::REG_MASK_TYPE PG_OUT_EM_XFR_1_PG_OUT_EM_XFR = 0x1;
        constexpr   int PG_OUT_EM_XFR_1_PG_OUT_EM_XFR_OFFSET = 0;
        constexpr   int PG_OUT_EM_XFR_1_PG_OUT_EM_XFR_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_OUT_EM_ALT_XFR_1
        constexpr  XDB::REG_ADDR_TYPE PG_OUT_EM_ALT_XFR_1 = 0x685040;
        constexpr   XDB::REG_MASK_TYPE PG_OUT_EM_ALT_XFR_1_PG_OUT_EM_ALT_XFR = 0x1;
        constexpr   int PG_OUT_EM_ALT_XFR_1_PG_OUT_EM_ALT_XFR_OFFSET = 0;
        constexpr   int PG_OUT_EM_ALT_XFR_1_PG_OUT_EM_ALT_XFR_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_OUT_EM_XFR2_1
        constexpr  XDB::REG_ADDR_TYPE PG_OUT_EM_XFR2_1 = 0x685044;
        constexpr   XDB::REG_MASK_TYPE PG_OUT_EM_XFR2_1_PG_OUT_EM_XFR2 = 0x1;
        constexpr   int PG_OUT_EM_XFR2_1_PG_OUT_EM_XFR2_OFFSET = 0;
        constexpr   int PG_OUT_EM_XFR2_1_PG_OUT_EM_XFR2_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_OUT_EM_ALT_XFR2_1
        constexpr  XDB::REG_ADDR_TYPE PG_OUT_EM_ALT_XFR2_1 = 0x685048;
        constexpr   XDB::REG_MASK_TYPE PG_OUT_EM_ALT_XFR2_1_PG_OUT_EM_ALT_XFR2 = 0x1;
        constexpr   int PG_OUT_EM_ALT_XFR2_1_PG_OUT_EM_ALT_XFR2_OFFSET = 0;
        constexpr   int PG_OUT_EM_ALT_XFR2_1_PG_OUT_EM_ALT_XFR2_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_OUT_EM_DRAM_STRT_1
        constexpr  XDB::REG_ADDR_TYPE PG_OUT_EM_DRAM_STRT_1 = 0x68504c;
        constexpr   XDB::REG_MASK_TYPE PG_OUT_EM_DRAM_STRT_1_PG_OUT_EM_DRAM_STRT = 0x1;
        constexpr   int PG_OUT_EM_DRAM_STRT_1_PG_OUT_EM_DRAM_STRT_OFFSET = 0;
        constexpr   int PG_OUT_EM_DRAM_STRT_1_PG_OUT_EM_DRAM_STRT_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_OUT_EM0_BDIR_A_1
        constexpr  XDB::REG_ADDR_TYPE PG_OUT_EM0_BDIR_A_1 = 0x685050;
        constexpr   XDB::REG_MASK_TYPE PG_OUT_EM0_BDIR_A_1_PG_OUT_EM0_BDIR_A = 0x1;
        constexpr   int PG_OUT_EM0_BDIR_A_1_PG_OUT_EM0_BDIR_A_OFFSET = 0;
        constexpr   int PG_OUT_EM0_BDIR_A_1_PG_OUT_EM0_BDIR_A_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_OUT_EM0_BDIR_B_1
        constexpr  XDB::REG_ADDR_TYPE PG_OUT_EM0_BDIR_B_1 = 0x685054;
        constexpr   XDB::REG_MASK_TYPE PG_OUT_EM0_BDIR_B_1_PG_OUT_EM0_BDIR_B = 0x1;
        constexpr   int PG_OUT_EM0_BDIR_B_1_PG_OUT_EM0_BDIR_B_OFFSET = 0;
        constexpr   int PG_OUT_EM0_BDIR_B_1_PG_OUT_EM0_BDIR_B_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_IN_EM1_ES_EXT_1
        constexpr  XDB::REG_ADDR_TYPE PG_IN_EM1_ES_EXT_1 = 0x685058;
        constexpr   XDB::REG_MASK_TYPE PG_IN_EM1_ES_EXT_1_PG_IN_EM1_ES_EXT = 0x7ffff;
        constexpr   int PG_IN_EM1_ES_EXT_1_PG_IN_EM1_ES_EXT_OFFSET = 0;
        constexpr   int PG_IN_EM1_ES_EXT_1_PG_IN_EM1_ES_EXT_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_IN_EM1_C_DAT_1
        constexpr  XDB::REG_ADDR_TYPE PG_IN_EM1_C_DAT_1 = 0x68505c;
        constexpr   XDB::REG_MASK_TYPE PG_IN_EM1_C_DAT_1_PG_IN_EM1_C_DAT = 0xffffffff;
        constexpr   int PG_IN_EM1_C_DAT_1_PG_IN_EM1_C_DAT_OFFSET = 0;
        constexpr   int PG_IN_EM1_C_DAT_1_PG_IN_EM1_C_DAT_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_IN_EM1_C_DAT_MS_1
        constexpr  XDB::REG_ADDR_TYPE PG_IN_EM1_C_DAT_MS_1 = 0x685060;
        constexpr   XDB::REG_MASK_TYPE PG_IN_EM1_C_DAT_MS_1_PG_IN_EM1_C_DAT_MS = 0xffff;
        constexpr   int PG_IN_EM1_C_DAT_MS_1_PG_IN_EM1_C_DAT_MS_OFFSET = 0;
        constexpr   int PG_IN_EM1_C_DAT_MS_1_PG_IN_EM1_C_DAT_MS_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_IN_EM1_D_DAT_1
        constexpr  XDB::REG_ADDR_TYPE PG_IN_EM1_D_DAT_1 = 0x685064;
        constexpr   XDB::REG_MASK_TYPE PG_IN_EM1_D_DAT_1_PG_IN_EM1_D_DAT = 0xffffffff;
        constexpr   int PG_IN_EM1_D_DAT_1_PG_IN_EM1_D_DAT_OFFSET = 0;
        constexpr   int PG_IN_EM1_D_DAT_1_PG_IN_EM1_D_DAT_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_IN_EM1_D_DAT_MS_1
        constexpr  XDB::REG_ADDR_TYPE PG_IN_EM1_D_DAT_MS_1 = 0x685068;
        constexpr   XDB::REG_MASK_TYPE PG_IN_EM1_D_DAT_MS_1_PG_IN_EM1_D_DAT_MS = 0xffff;
        constexpr   int PG_IN_EM1_D_DAT_MS_1_PG_IN_EM1_D_DAT_MS_OFFSET = 0;
        constexpr   int PG_IN_EM1_D_DAT_MS_1_PG_IN_EM1_D_DAT_MS_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_IN_EM1_C_DAT_EN_1
        constexpr  XDB::REG_ADDR_TYPE PG_IN_EM1_C_DAT_EN_1 = 0x68506c;
        constexpr   XDB::REG_MASK_TYPE PG_IN_EM1_C_DAT_EN_1_PG_IN_EM1_C_DAT_EN = 0x1;
        constexpr   int PG_IN_EM1_C_DAT_EN_1_PG_IN_EM1_C_DAT_EN_OFFSET = 0;
        constexpr   int PG_IN_EM1_C_DAT_EN_1_PG_IN_EM1_C_DAT_EN_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_IN_EM1_D_DAT_EN_1
        constexpr  XDB::REG_ADDR_TYPE PG_IN_EM1_D_DAT_EN_1 = 0x685070;
        constexpr   XDB::REG_MASK_TYPE PG_IN_EM1_D_DAT_EN_1_PG_IN_EM1_D_DAT_EN = 0x1;
        constexpr   int PG_IN_EM1_D_DAT_EN_1_PG_IN_EM1_D_DAT_EN_OFFSET = 0;
        constexpr   int PG_IN_EM1_D_DAT_EN_1_PG_IN_EM1_D_DAT_EN_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_IN_EM1_ECR_FLG_1
        constexpr  XDB::REG_ADDR_TYPE PG_IN_EM1_ECR_FLG_1 = 0x685074;
        constexpr   XDB::REG_MASK_TYPE PG_IN_EM1_ECR_FLG_1_PG_IN_EM1_ECR_FLG = 0x1;
        constexpr   int PG_IN_EM1_ECR_FLG_1_PG_IN_EM1_ECR_FLG_OFFSET = 0;
        constexpr   int PG_IN_EM1_ECR_FLG_1_PG_IN_EM1_ECR_FLG_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_OUT_EM1_CH_1_SF_1
        constexpr  XDB::REG_ADDR_TYPE PG_OUT_EM1_CH_1_SF_1 = 0x685078;
        constexpr   XDB::REG_MASK_TYPE PG_OUT_EM1_CH_1_SF_1_PG_OUT_EM1_CH_1_SF = 0xffffffff;
        constexpr   int PG_OUT_EM1_CH_1_SF_1_PG_OUT_EM1_CH_1_SF_OFFSET = 0;
        constexpr   int PG_OUT_EM1_CH_1_SF_1_PG_OUT_EM1_CH_1_SF_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_OUT_EM1_CH_1_SF_MS_1
        constexpr  XDB::REG_ADDR_TYPE PG_OUT_EM1_CH_1_SF_MS_1 = 0x68507c;
        constexpr   XDB::REG_MASK_TYPE PG_OUT_EM1_CH_1_SF_MS_1_PG_OUT_EM1_CH_1_SF_MS = 0xffff;
        constexpr   int PG_OUT_EM1_CH_1_SF_MS_1_PG_OUT_EM1_CH_1_SF_MS_OFFSET = 0;
        constexpr   int PG_OUT_EM1_CH_1_SF_MS_1_PG_OUT_EM1_CH_1_SF_MS_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_OUT_EM1_CH_2_SF_1
        constexpr  XDB::REG_ADDR_TYPE PG_OUT_EM1_CH_2_SF_1 = 0x685080;
        constexpr   XDB::REG_MASK_TYPE PG_OUT_EM1_CH_2_SF_1_PG_OUT_EM1_CH_2_SF = 0xffffffff;
        constexpr   int PG_OUT_EM1_CH_2_SF_1_PG_OUT_EM1_CH_2_SF_OFFSET = 0;
        constexpr   int PG_OUT_EM1_CH_2_SF_1_PG_OUT_EM1_CH_2_SF_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_OUT_EM1_CH_2_SF_MS_1
        constexpr  XDB::REG_ADDR_TYPE PG_OUT_EM1_CH_2_SF_MS_1 = 0x685084;
        constexpr   XDB::REG_MASK_TYPE PG_OUT_EM1_CH_2_SF_MS_1_PG_OUT_EM1_CH_2_SF_MS = 0xffff;
        constexpr   int PG_OUT_EM1_CH_2_SF_MS_1_PG_OUT_EM1_CH_2_SF_MS_OFFSET = 0;
        constexpr   int PG_OUT_EM1_CH_2_SF_MS_1_PG_OUT_EM1_CH_2_SF_MS_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_OUT_EM1_BDIR_C_1
        constexpr  XDB::REG_ADDR_TYPE PG_OUT_EM1_BDIR_C_1 = 0x685088;
        constexpr   XDB::REG_MASK_TYPE PG_OUT_EM1_BDIR_C_1_PG_OUT_EM1_BDIR_C = 0x1;
        constexpr   int PG_OUT_EM1_BDIR_C_1_PG_OUT_EM1_BDIR_C_OFFSET = 0;
        constexpr   int PG_OUT_EM1_BDIR_C_1_PG_OUT_EM1_BDIR_C_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_OUT_EM1_BDIR_D_1
        constexpr  XDB::REG_ADDR_TYPE PG_OUT_EM1_BDIR_D_1 = 0x68508c;
        constexpr   XDB::REG_MASK_TYPE PG_OUT_EM1_BDIR_D_1_PG_OUT_EM1_BDIR_D = 0x1;
        constexpr   int PG_OUT_EM1_BDIR_D_1_PG_OUT_EM1_BDIR_D_OFFSET = 0;
        constexpr   int PG_OUT_EM1_BDIR_D_1_PG_OUT_EM1_BDIR_D_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_DB_DRV_EM_TOP_OUT_1
        constexpr  XDB::REG_ADDR_TYPE PG_DB_DRV_EM_TOP_OUT_1 = 0x685090;
        constexpr   XDB::REG_MASK_TYPE PG_DB_DRV_EM_TOP_OUT_1_PG_DB_DRV_EM_TOP_OUT = 0x1;
        constexpr   int PG_DB_DRV_EM_TOP_OUT_1_PG_DB_DRV_EM_TOP_OUT_OFFSET = 0;
        constexpr   int PG_DB_DRV_EM_TOP_OUT_1_PG_DB_DRV_EM_TOP_OUT_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_DB_DRV_EM_TOP_IN_1
        constexpr  XDB::REG_ADDR_TYPE PG_DB_DRV_EM_TOP_IN_1 = 0x685094;
        constexpr   XDB::REG_MASK_TYPE PG_DB_DRV_EM_TOP_IN_1_PG_DB_DRV_EM_TOP_IN = 0x1;
        constexpr   int PG_DB_DRV_EM_TOP_IN_1_PG_DB_DRV_EM_TOP_IN_OFFSET = 0;
        constexpr   int PG_DB_DRV_EM_TOP_IN_1_PG_DB_DRV_EM_TOP_IN_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_DB_DRV_EM_BTM_OUT_1
        constexpr  XDB::REG_ADDR_TYPE PG_DB_DRV_EM_BTM_OUT_1 = 0x685098;
        constexpr   XDB::REG_MASK_TYPE PG_DB_DRV_EM_BTM_OUT_1_PG_DB_DRV_EM_BTM_OUT = 0x1;
        constexpr   int PG_DB_DRV_EM_BTM_OUT_1_PG_DB_DRV_EM_BTM_OUT_OFFSET = 0;
        constexpr   int PG_DB_DRV_EM_BTM_OUT_1_PG_DB_DRV_EM_BTM_OUT_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_DB_DRV_EM_BTM_IN_1
        constexpr  XDB::REG_ADDR_TYPE PG_DB_DRV_EM_BTM_IN_1 = 0x68509c;
        constexpr   XDB::REG_MASK_TYPE PG_DB_DRV_EM_BTM_IN_1_PG_DB_DRV_EM_BTM_IN = 0x1;
        constexpr   int PG_DB_DRV_EM_BTM_IN_1_PG_DB_DRV_EM_BTM_IN_OFFSET = 0;
        constexpr   int PG_DB_DRV_EM_BTM_IN_1_PG_DB_DRV_EM_BTM_IN_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_IN_DRAM_BSY_1
        constexpr  XDB::REG_ADDR_TYPE PG_IN_DRAM_BSY_1 = 0x6850a0;
        constexpr   XDB::REG_MASK_TYPE PG_IN_DRAM_BSY_1_PG_IN_DRAM_BSY = 0x1;
        constexpr   int PG_IN_DRAM_BSY_1_PG_IN_DRAM_BSY_OFFSET = 0;
        constexpr   int PG_IN_DRAM_BSY_1_PG_IN_DRAM_BSY_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_IN_ANC_BSY_1
        constexpr  XDB::REG_ADDR_TYPE PG_IN_ANC_BSY_1 = 0x6850a4;
        constexpr   XDB::REG_MASK_TYPE PG_IN_ANC_BSY_1_PG_IN_ANC_BSY = 0x1;
        constexpr   int PG_IN_ANC_BSY_1_PG_IN_ANC_BSY_OFFSET = 0;
        constexpr   int PG_IN_ANC_BSY_1_PG_IN_ANC_BSY_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_IN_ANC_FAIL_1
        constexpr  XDB::REG_ADDR_TYPE PG_IN_ANC_FAIL_1 = 0x6850a8;
        constexpr   XDB::REG_MASK_TYPE PG_IN_ANC_FAIL_1_PG_IN_ANC_FAIL = 0x1;
        constexpr   int PG_IN_ANC_FAIL_1_PG_IN_ANC_FAIL_OFFSET = 0;
        constexpr   int PG_IN_ANC_FAIL_1_PG_IN_ANC_FAIL_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_EM_PRT_PSV0_1
        constexpr  XDB::REG_ADDR_TYPE PG_EM_PRT_PSV0_1 = 0x61cc80;
        constexpr   XDB::REG_MASK_TYPE PG_EM_PRT_PSV0_1_PG_EM_PRT_PSV0 = 0xf;
        constexpr   int PG_EM_PRT_PSV0_1_PG_EM_PRT_PSV0_OFFSET = 0;
        constexpr   int PG_EM_PRT_PSV0_1_PG_EM_PRT_PSV0_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_EM_PRT_PSV1_1
        constexpr  XDB::REG_ADDR_TYPE PG_EM_PRT_PSV1_1 = 0x61cc84;
        constexpr   XDB::REG_MASK_TYPE PG_EM_PRT_PSV1_1_PG_EM_PRT_PSV1 = 0xf;
        constexpr   int PG_EM_PRT_PSV1_1_PG_EM_PRT_PSV1_OFFSET = 0;
        constexpr   int PG_EM_PRT_PSV1_1_PG_EM_PRT_PSV1_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_EM_PRT_PSV2_1
        constexpr  XDB::REG_ADDR_TYPE PG_EM_PRT_PSV2_1 = 0x61cc88;
        constexpr   XDB::REG_MASK_TYPE PG_EM_PRT_PSV2_1_PG_EM_PRT_PSV2 = 0xf;
        constexpr   int PG_EM_PRT_PSV2_1_PG_EM_PRT_PSV2_OFFSET = 0;
        constexpr   int PG_EM_PRT_PSV2_1_PG_EM_PRT_PSV2_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_EM_PRT_PSV3_1
        constexpr  XDB::REG_ADDR_TYPE PG_EM_PRT_PSV3_1 = 0x61cc8c;
        constexpr   XDB::REG_MASK_TYPE PG_EM_PRT_PSV3_1_PG_EM_PRT_PSV3 = 0xf;
        constexpr   int PG_EM_PRT_PSV3_1_PG_EM_PRT_PSV3_OFFSET = 0;
        constexpr   int PG_EM_PRT_PSV3_1_PG_EM_PRT_PSV3_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_OUT_FLG_DEL_1
        constexpr  XDB::REG_ADDR_TYPE PG_OUT_FLG_DEL_1 = 0x61cc90;
        constexpr   XDB::REG_MASK_TYPE PG_OUT_FLG_DEL_1_PG_OUT_FLG_DEL = 0xf;
        constexpr   int PG_OUT_FLG_DEL_1_PG_OUT_FLG_DEL_OFFSET = 0;
        constexpr   int PG_OUT_FLG_DEL_1_PG_OUT_FLG_DEL_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_ANC_ACML_RAM_ADDR_1
        constexpr  XDB::REG_ADDR_TYPE PG_ANC_ACML_RAM_ADDR_1 = 0x61cc94;
        constexpr   XDB::REG_MASK_TYPE PG_ANC_ACML_RAM_ADDR_1_PG_ANC_ACML_RAM_ADDR = 0x3ff;
        constexpr   int PG_ANC_ACML_RAM_ADDR_1_PG_ANC_ACML_RAM_ADDR_OFFSET = 0;
        constexpr   int PG_ANC_ACML_RAM_ADDR_1_PG_ANC_ACML_RAM_ADDR_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_ANC_ACML_OVFL_1
        constexpr  XDB::REG_ADDR_TYPE PG_ANC_ACML_OVFL_1 = 0x61cc98;
        constexpr   XDB::REG_MASK_TYPE PG_ANC_ACML_OVFL_1_PG_ANC_ACML_OVFL = 0x1;
        constexpr   int PG_ANC_ACML_OVFL_1_PG_ANC_ACML_OVFL_OFFSET = 0;
        constexpr   int PG_ANC_ACML_OVFL_1_PG_ANC_ACML_OVFL_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_SF_DEL_2_1
        constexpr  XDB::REG_ADDR_TYPE PG_SF_DEL_2_1 = 0x61cc9c;
        constexpr   XDB::REG_MASK_TYPE PG_SF_DEL_2_1_PG_SF_DEL_2 = 0x1;
        constexpr   int PG_SF_DEL_2_1_PG_SF_DEL_2_OFFSET = 0;
        constexpr   int PG_SF_DEL_2_1_PG_SF_DEL_2_RESET = 0x0;
        // Definitions for OMNIL_OMNIL::PG_SF_BACK_DEL_2_1
        constexpr  XDB::REG_ADDR_TYPE PG_SF_BACK_DEL_2_1 = 0x61cca0;
        constexpr   XDB::REG_MASK_TYPE PG_SF_BACK_DEL_2_1_PG_SF_BACK_DEL_2 = 0x1;
        constexpr   int PG_SF_BACK_DEL_2_1_PG_SF_BACK_DEL_2_OFFSET = 0;
        constexpr   int PG_SF_BACK_DEL_2_1_PG_SF_BACK_DEL_2_RESET = 0x0;
      // End Module OMNIL
      // Begin Module OMNIH
        // Definitions for OMNIH_OMNIH::TG_DBG_LO_CMPR_0
        constexpr  XDB::REG_ADDR_TYPE TG_DBG_LO_CMPR_0 = 0x31c000;
        constexpr   XDB::REG_MASK_TYPE TG_DBG_LO_CMPR_0_TG_DBG_LO_CMPR_MX = 0x7;
        constexpr   int TG_DBG_LO_CMPR_0_TG_DBG_LO_CMPR_MX_OFFSET = 0;
        constexpr   int TG_DBG_LO_CMPR_0_TG_DBG_LO_CMPR_MX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_DBG_LO_CMPR_0_TG_DBG_LO_CMPR_EN = 0x8;
        constexpr   int TG_DBG_LO_CMPR_0_TG_DBG_LO_CMPR_EN_OFFSET = 3;
        constexpr   int TG_DBG_LO_CMPR_0_TG_DBG_LO_CMPR_EN_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_DBG_HI_CMPR_0
        constexpr  XDB::REG_ADDR_TYPE TG_DBG_HI_CMPR_0 = 0x31c004;
        constexpr   XDB::REG_MASK_TYPE TG_DBG_HI_CMPR_0_TG_DBG_HI_CMPR_MX = 0x7;
        constexpr   int TG_DBG_HI_CMPR_0_TG_DBG_HI_CMPR_MX_OFFSET = 0;
        constexpr   int TG_DBG_HI_CMPR_0_TG_DBG_HI_CMPR_MX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_DBG_HI_CMPR_0_TG_DBG_HI_CMPR_EN = 0x8;
        constexpr   int TG_DBG_HI_CMPR_0_TG_DBG_HI_CMPR_EN_OFFSET = 3;
        constexpr   int TG_DBG_HI_CMPR_0_TG_DBG_HI_CMPR_EN_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_DBG_SS_DATA_MX_0
        constexpr  XDB::REG_ADDR_TYPE TG_DBG_SS_DATA_MX_0 = 0x31c018;
        constexpr   XDB::REG_MASK_TYPE TG_DBG_SS_DATA_MX_0_TG_DBG_SS_DATA_MX = 0x3ffffff;
        constexpr   int TG_DBG_SS_DATA_MX_0_TG_DBG_SS_DATA_MX_OFFSET = 0;
        constexpr   int TG_DBG_SS_DATA_MX_0_TG_DBG_SS_DATA_MX_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_DBG_SS_DATA_RDBK_0
        constexpr  XDB::REG_ADDR_TYPE TG_DBG_SS_DATA_RDBK_0 = 0x31c01c;
        constexpr   XDB::REG_MASK_TYPE TG_DBG_SS_DATA_RDBK_0_TG_DBG_SS_DATA_RDBK = 0x1fff;
        constexpr   int TG_DBG_SS_DATA_RDBK_0_TG_DBG_SS_DATA_RDBK_OFFSET = 0;
        constexpr   int TG_DBG_SS_DATA_RDBK_0_TG_DBG_SS_DATA_RDBK_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_HST_MOD_0
        constexpr  XDB::REG_ADDR_TYPE TG_HST_MOD_0 = 0x30141c;
        constexpr   XDB::REG_MASK_TYPE TG_HST_MOD_0_TG_A_HST_MOD = 0x1;
        constexpr   int TG_HST_MOD_0_TG_A_HST_MOD_OFFSET = 0;
        constexpr   int TG_HST_MOD_0_TG_A_HST_MOD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_HST_MOD_0_TG_B_HST_MOD = 0x2;
        constexpr   int TG_HST_MOD_0_TG_B_HST_MOD_OFFSET = 1;
        constexpr   int TG_HST_MOD_0_TG_B_HST_MOD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_HST_MOD_0_TG_C_HST_MOD = 0x4;
        constexpr   int TG_HST_MOD_0_TG_C_HST_MOD_OFFSET = 2;
        constexpr   int TG_HST_MOD_0_TG_C_HST_MOD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_HST_MOD_0_TG_D_HST_MOD = 0x8;
        constexpr   int TG_HST_MOD_0_TG_D_HST_MOD_OFFSET = 3;
        constexpr   int TG_HST_MOD_0_TG_D_HST_MOD_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_A_DRV_CAL_0
        constexpr  XDB::REG_ADDR_TYPE TG_A_DRV_CAL_0 = 0x300000;
        constexpr   XDB::REG_MASK_TYPE TG_A_DRV_CAL_0_TG_A_DRV_CAL = 0xff;
        constexpr   int TG_A_DRV_CAL_0_TG_A_DRV_CAL_OFFSET = 0;
        constexpr   int TG_A_DRV_CAL_0_TG_A_DRV_CAL_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_A_EXP_CAL_0
        constexpr  XDB::REG_ADDR_TYPE TG_A_EXP_CAL_0 = 0x300004;
        constexpr   XDB::REG_MASK_TYPE TG_A_EXP_CAL_0_TG_A_EXP_CAL = 0xff;
        constexpr   int TG_A_EXP_CAL_0_TG_A_EXP_CAL_OFFSET = 0;
        constexpr   int TG_A_EXP_CAL_0_TG_A_EXP_CAL_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_B_DRV_CAL_0
        constexpr  XDB::REG_ADDR_TYPE TG_B_DRV_CAL_0 = 0x300008;
        constexpr   XDB::REG_MASK_TYPE TG_B_DRV_CAL_0_TG_B_DRV_CAL = 0xff;
        constexpr   int TG_B_DRV_CAL_0_TG_B_DRV_CAL_OFFSET = 0;
        constexpr   int TG_B_DRV_CAL_0_TG_B_DRV_CAL_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_B_EXP_CAL_0
        constexpr  XDB::REG_ADDR_TYPE TG_B_EXP_CAL_0 = 0x30000c;
        constexpr   XDB::REG_MASK_TYPE TG_B_EXP_CAL_0_TG_B_EXP_CAL = 0xff;
        constexpr   int TG_B_EXP_CAL_0_TG_B_EXP_CAL_OFFSET = 0;
        constexpr   int TG_B_EXP_CAL_0_TG_B_EXP_CAL_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_C_DRV_CAL_0
        constexpr  XDB::REG_ADDR_TYPE TG_C_DRV_CAL_0 = 0x300010;
        constexpr   XDB::REG_MASK_TYPE TG_C_DRV_CAL_0_TG_C_DRV_CAL = 0xff;
        constexpr   int TG_C_DRV_CAL_0_TG_C_DRV_CAL_OFFSET = 0;
        constexpr   int TG_C_DRV_CAL_0_TG_C_DRV_CAL_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_C_EXP_CAL_0
        constexpr  XDB::REG_ADDR_TYPE TG_C_EXP_CAL_0 = 0x300014;
        constexpr   XDB::REG_MASK_TYPE TG_C_EXP_CAL_0_TG_C_EXP_CAL = 0xff;
        constexpr   int TG_C_EXP_CAL_0_TG_C_EXP_CAL_OFFSET = 0;
        constexpr   int TG_C_EXP_CAL_0_TG_C_EXP_CAL_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_D_DRV_CAL_0
        constexpr  XDB::REG_ADDR_TYPE TG_D_DRV_CAL_0 = 0x300018;
        constexpr   XDB::REG_MASK_TYPE TG_D_DRV_CAL_0_TG_D_DRV_CAL = 0xff;
        constexpr   int TG_D_DRV_CAL_0_TG_D_DRV_CAL_OFFSET = 0;
        constexpr   int TG_D_DRV_CAL_0_TG_D_DRV_CAL_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_D_EXP_CAL_0
        constexpr  XDB::REG_ADDR_TYPE TG_D_EXP_CAL_0 = 0x30001c;
        constexpr   XDB::REG_MASK_TYPE TG_D_EXP_CAL_0_TG_D_EXP_CAL = 0xff;
        constexpr   int TG_D_EXP_CAL_0_TG_D_EXP_CAL_OFFSET = 0;
        constexpr   int TG_D_EXP_CAL_0_TG_D_EXP_CAL_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_SPARE0_0
        constexpr  XDB::REG_ADDR_TYPE TG_SPARE0_0 = 0x300020;
        constexpr   XDB::REG_MASK_TYPE TG_SPARE0_0_TG_SPARE0 = 0xff;
        constexpr   int TG_SPARE0_0_TG_SPARE0_OFFSET = 0;
        constexpr   int TG_SPARE0_0_TG_SPARE0_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_SPARE1_0
        constexpr  XDB::REG_ADDR_TYPE TG_SPARE1_0 = 0x300024;
        constexpr   XDB::REG_MASK_TYPE TG_SPARE1_0_TG_SPARE1 = 0xff;
        constexpr   int TG_SPARE1_0_TG_SPARE1_OFFSET = 0;
        constexpr   int TG_SPARE1_0_TG_SPARE1_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_SPARE2_0
        constexpr  XDB::REG_ADDR_TYPE TG_SPARE2_0 = 0x300028;
        constexpr   XDB::REG_MASK_TYPE TG_SPARE2_0_TG_SPARE2 = 0xff;
        constexpr   int TG_SPARE2_0_TG_SPARE2_OFFSET = 0;
        constexpr   int TG_SPARE2_0_TG_SPARE2_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_SPARE3_0
        constexpr  XDB::REG_ADDR_TYPE TG_SPARE3_0 = 0x30002c;
        constexpr   XDB::REG_MASK_TYPE TG_SPARE3_0_TG_SPARE3 = 0xff;
        constexpr   int TG_SPARE3_0_TG_SPARE3_OFFSET = 0;
        constexpr   int TG_SPARE3_0_TG_SPARE3_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_SPARE4_0
        constexpr  XDB::REG_ADDR_TYPE TG_SPARE4_0 = 0x300030;
        constexpr   XDB::REG_MASK_TYPE TG_SPARE4_0_TG_SPARE4 = 0xff;
        constexpr   int TG_SPARE4_0_TG_SPARE4_OFFSET = 0;
        constexpr   int TG_SPARE4_0_TG_SPARE4_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_SPARE5_0
        constexpr  XDB::REG_ADDR_TYPE TG_SPARE5_0 = 0x300034;
        constexpr   XDB::REG_MASK_TYPE TG_SPARE5_0_TG_SPARE5 = 0xff;
        constexpr   int TG_SPARE5_0_TG_SPARE5_OFFSET = 0;
        constexpr   int TG_SPARE5_0_TG_SPARE5_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_SPARE6_0
        constexpr  XDB::REG_ADDR_TYPE TG_SPARE6_0 = 0x300038;
        constexpr   XDB::REG_MASK_TYPE TG_SPARE6_0_TG_SPARE6 = 0xff;
        constexpr   int TG_SPARE6_0_TG_SPARE6_OFFSET = 0;
        constexpr   int TG_SPARE6_0_TG_SPARE6_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_SPARE7_0
        constexpr  XDB::REG_ADDR_TYPE TG_SPARE7_0 = 0x30003c;
        constexpr   XDB::REG_MASK_TYPE TG_SPARE7_0_TG_SPARE7 = 0xff;
        constexpr   int TG_SPARE7_0_TG_SPARE7_OFFSET = 0;
        constexpr   int TG_SPARE7_0_TG_SPARE7_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_FMT_DRV_DD_0
        constexpr  XDB::REG_ADDR_TYPE TG_FMT_DRV_DD_0 = 0x300048;
        constexpr   XDB::REG_MASK_TYPE TG_FMT_DRV_DD_0_TG_FMT_DRV_DD = 0x1;
        constexpr   int TG_FMT_DRV_DD_0_TG_FMT_DRV_DD_OFFSET = 0;
        constexpr   int TG_FMT_DRV_DD_0_TG_FMT_DRV_DD_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_FMT_DRV_HIZ_0
        constexpr  XDB::REG_ADDR_TYPE TG_FMT_DRV_HIZ_0 = 0x30004c;
        constexpr   XDB::REG_MASK_TYPE TG_FMT_DRV_HIZ_0_TG_FMT_DRV_HIZ = 0x1;
        constexpr   int TG_FMT_DRV_HIZ_0_TG_FMT_DRV_HIZ_OFFSET = 0;
        constexpr   int TG_FMT_DRV_HIZ_0_TG_FMT_DRV_HIZ_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_FMT_DRV_MISC_0
        constexpr  XDB::REG_ADDR_TYPE TG_FMT_DRV_MISC_0 = 0x300050;
        constexpr   XDB::REG_MASK_TYPE TG_FMT_DRV_MISC_0_TG_FMT_DRV_MISC = 0x1;
        constexpr   int TG_FMT_DRV_MISC_0_TG_FMT_DRV_MISC_OFFSET = 0;
        constexpr   int TG_FMT_DRV_MISC_0_TG_FMT_DRV_MISC_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_FMT_EXP_HIZ_0
        constexpr  XDB::REG_ADDR_TYPE TG_FMT_EXP_HIZ_0 = 0x300054;
        constexpr   XDB::REG_MASK_TYPE TG_FMT_EXP_HIZ_0_TG_FMT_EXP_HIZ = 0x1;
        constexpr   int TG_FMT_EXP_HIZ_0_TG_FMT_EXP_HIZ_OFFSET = 0;
        constexpr   int TG_FMT_EXP_HIZ_0_TG_FMT_EXP_HIZ_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_FMT_EXP_WIND_0
        constexpr  XDB::REG_ADDR_TYPE TG_FMT_EXP_WIND_0 = 0x300058;
        constexpr   XDB::REG_MASK_TYPE TG_FMT_EXP_WIND_0_TG_FMT_WIND_HI_COMP = 0x3;
        constexpr   int TG_FMT_EXP_WIND_0_TG_FMT_WIND_HI_COMP_OFFSET = 0;
        constexpr   int TG_FMT_EXP_WIND_0_TG_FMT_WIND_HI_COMP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_FMT_EXP_WIND_0_TG_FMT_WIND_LO_COMP = 0xc;
        constexpr   int TG_FMT_EXP_WIND_0_TG_FMT_WIND_LO_COMP_OFFSET = 2;
        constexpr   int TG_FMT_EXP_WIND_0_TG_FMT_WIND_LO_COMP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_FMT_EXP_WIND_0_TG_FMT_WIND_OPEN = 0x10;
        constexpr   int TG_FMT_EXP_WIND_0_TG_FMT_WIND_OPEN_OFFSET = 4;
        constexpr   int TG_FMT_EXP_WIND_0_TG_FMT_WIND_OPEN_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_FMT_RST_EN_0
        constexpr  XDB::REG_ADDR_TYPE TG_FMT_RST_EN_0 = 0x30005c;
        constexpr   XDB::REG_MASK_TYPE TG_FMT_RST_EN_0_TG_FMT_RST_DD = 0x1;
        constexpr   int TG_FMT_RST_EN_0_TG_FMT_RST_DD_OFFSET = 0;
        constexpr   int TG_FMT_RST_EN_0_TG_FMT_RST_DD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_FMT_RST_EN_0_TG_FMT_RST_HIZ_DRV = 0x2;
        constexpr   int TG_FMT_RST_EN_0_TG_FMT_RST_HIZ_DRV_OFFSET = 1;
        constexpr   int TG_FMT_RST_EN_0_TG_FMT_RST_HIZ_DRV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_FMT_RST_EN_0_TG_FMT_RST_MISC = 0x4;
        constexpr   int TG_FMT_RST_EN_0_TG_FMT_RST_MISC_OFFSET = 2;
        constexpr   int TG_FMT_RST_EN_0_TG_FMT_RST_MISC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_FMT_RST_EN_0_TG_FMT_RST_HIZ_EXP = 0x8;
        constexpr   int TG_FMT_RST_EN_0_TG_FMT_RST_HIZ_EXP_OFFSET = 3;
        constexpr   int TG_FMT_RST_EN_0_TG_FMT_RST_HIZ_EXP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_FMT_RST_EN_0_TG_FMT_RST_WIND = 0x10;
        constexpr   int TG_FMT_RST_EN_0_TG_FMT_RST_WIND_OFFSET = 4;
        constexpr   int TG_FMT_RST_EN_0_TG_FMT_RST_WIND_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_FMT_HIZ_MOD_0
        constexpr  XDB::REG_ADDR_TYPE TG_FMT_HIZ_MOD_0 = 0x300060;
        constexpr   XDB::REG_MASK_TYPE TG_FMT_HIZ_MOD_0_TG_FMT_HIZ_MOD = 0x1;
        constexpr   int TG_FMT_HIZ_MOD_0_TG_FMT_HIZ_MOD_OFFSET = 0;
        constexpr   int TG_FMT_HIZ_MOD_0_TG_FMT_HIZ_MOD_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_A_FP_STB_RD_0
        constexpr  XDB::REG_ADDR_TYPE TG_A_FP_STB_RD_0 = 0x300064;
        constexpr   XDB::REG_MASK_TYPE TG_A_FP_STB_RD_0_TG_A_FP_LO_COMP_DAT = 0x1;
        constexpr   int TG_A_FP_STB_RD_0_TG_A_FP_LO_COMP_DAT_OFFSET = 0;
        constexpr   int TG_A_FP_STB_RD_0_TG_A_FP_LO_COMP_DAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_A_FP_STB_RD_0_TG_A_FP_HI_COMP_DAT = 0x2;
        constexpr   int TG_A_FP_STB_RD_0_TG_A_FP_HI_COMP_DAT_OFFSET = 1;
        constexpr   int TG_A_FP_STB_RD_0_TG_A_FP_HI_COMP_DAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_A_FP_STB_RD_0_TG_A_FP_LO_COMP_EXP = 0x4;
        constexpr   int TG_A_FP_STB_RD_0_TG_A_FP_LO_COMP_EXP_OFFSET = 2;
        constexpr   int TG_A_FP_STB_RD_0_TG_A_FP_LO_COMP_EXP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_A_FP_STB_RD_0_TG_A_FP_HI_COMP_EXP = 0x8;
        constexpr   int TG_A_FP_STB_RD_0_TG_A_FP_HI_COMP_EXP_OFFSET = 3;
        constexpr   int TG_A_FP_STB_RD_0_TG_A_FP_HI_COMP_EXP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_A_FP_STB_RD_0_TG_A_FP_LO_COMP_GLIT = 0x10;
        constexpr   int TG_A_FP_STB_RD_0_TG_A_FP_LO_COMP_GLIT_OFFSET = 4;
        constexpr   int TG_A_FP_STB_RD_0_TG_A_FP_LO_COMP_GLIT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_A_FP_STB_RD_0_TG_A_FP_HI_COMP_GLIT = 0x20;
        constexpr   int TG_A_FP_STB_RD_0_TG_A_FP_HI_COMP_GLIT_OFFSET = 5;
        constexpr   int TG_A_FP_STB_RD_0_TG_A_FP_HI_COMP_GLIT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_A_FP_STB_RD_0_TG_A_FP_IGNF = 0x40;
        constexpr   int TG_A_FP_STB_RD_0_TG_A_FP_IGNF_OFFSET = 6;
        constexpr   int TG_A_FP_STB_RD_0_TG_A_FP_IGNF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_A_FP_STB_RD_0_TG_A_FP_FRC_FAIL = 0x80;
        constexpr   int TG_A_FP_STB_RD_0_TG_A_FP_FRC_FAIL_OFFSET = 7;
        constexpr   int TG_A_FP_STB_RD_0_TG_A_FP_FRC_FAIL_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_B_FP_STB_RD_0
        constexpr  XDB::REG_ADDR_TYPE TG_B_FP_STB_RD_0 = 0x300068;
        constexpr   XDB::REG_MASK_TYPE TG_B_FP_STB_RD_0_TG_B_FP_LO_COMP_DAT = 0x1;
        constexpr   int TG_B_FP_STB_RD_0_TG_B_FP_LO_COMP_DAT_OFFSET = 0;
        constexpr   int TG_B_FP_STB_RD_0_TG_B_FP_LO_COMP_DAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_B_FP_STB_RD_0_TG_B_FP_HI_COMP_DAT = 0x2;
        constexpr   int TG_B_FP_STB_RD_0_TG_B_FP_HI_COMP_DAT_OFFSET = 1;
        constexpr   int TG_B_FP_STB_RD_0_TG_B_FP_HI_COMP_DAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_B_FP_STB_RD_0_TG_B_FP_LO_COMP_EXP = 0x4;
        constexpr   int TG_B_FP_STB_RD_0_TG_B_FP_LO_COMP_EXP_OFFSET = 2;
        constexpr   int TG_B_FP_STB_RD_0_TG_B_FP_LO_COMP_EXP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_B_FP_STB_RD_0_TG_B_FP_HI_COMP_EXP = 0x8;
        constexpr   int TG_B_FP_STB_RD_0_TG_B_FP_HI_COMP_EXP_OFFSET = 3;
        constexpr   int TG_B_FP_STB_RD_0_TG_B_FP_HI_COMP_EXP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_B_FP_STB_RD_0_TG_B_FP_LO_COMP_GLIT = 0x10;
        constexpr   int TG_B_FP_STB_RD_0_TG_B_FP_LO_COMP_GLIT_OFFSET = 4;
        constexpr   int TG_B_FP_STB_RD_0_TG_B_FP_LO_COMP_GLIT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_B_FP_STB_RD_0_TG_B_FP_HI_COMP_GLIT = 0x20;
        constexpr   int TG_B_FP_STB_RD_0_TG_B_FP_HI_COMP_GLIT_OFFSET = 5;
        constexpr   int TG_B_FP_STB_RD_0_TG_B_FP_HI_COMP_GLIT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_B_FP_STB_RD_0_TG_B_FP_IGNF = 0x40;
        constexpr   int TG_B_FP_STB_RD_0_TG_B_FP_IGNF_OFFSET = 6;
        constexpr   int TG_B_FP_STB_RD_0_TG_B_FP_IGNF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_B_FP_STB_RD_0_TG_B_FP_FRC_FAIL = 0x80;
        constexpr   int TG_B_FP_STB_RD_0_TG_B_FP_FRC_FAIL_OFFSET = 7;
        constexpr   int TG_B_FP_STB_RD_0_TG_B_FP_FRC_FAIL_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_C_FP_STB_RD_0
        constexpr  XDB::REG_ADDR_TYPE TG_C_FP_STB_RD_0 = 0x30006c;
        constexpr   XDB::REG_MASK_TYPE TG_C_FP_STB_RD_0_TG_C_FP_LO_COMP_DAT = 0x1;
        constexpr   int TG_C_FP_STB_RD_0_TG_C_FP_LO_COMP_DAT_OFFSET = 0;
        constexpr   int TG_C_FP_STB_RD_0_TG_C_FP_LO_COMP_DAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_C_FP_STB_RD_0_TG_C_FP_HI_COMP_DAT = 0x2;
        constexpr   int TG_C_FP_STB_RD_0_TG_C_FP_HI_COMP_DAT_OFFSET = 1;
        constexpr   int TG_C_FP_STB_RD_0_TG_C_FP_HI_COMP_DAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_C_FP_STB_RD_0_TG_C_FP_LO_COMP_EXP = 0x4;
        constexpr   int TG_C_FP_STB_RD_0_TG_C_FP_LO_COMP_EXP_OFFSET = 2;
        constexpr   int TG_C_FP_STB_RD_0_TG_C_FP_LO_COMP_EXP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_C_FP_STB_RD_0_TG_C_FP_HI_COMP_EXP = 0x8;
        constexpr   int TG_C_FP_STB_RD_0_TG_C_FP_HI_COMP_EXP_OFFSET = 3;
        constexpr   int TG_C_FP_STB_RD_0_TG_C_FP_HI_COMP_EXP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_C_FP_STB_RD_0_TG_C_FP_LO_COMP_GLIT = 0x10;
        constexpr   int TG_C_FP_STB_RD_0_TG_C_FP_LO_COMP_GLIT_OFFSET = 4;
        constexpr   int TG_C_FP_STB_RD_0_TG_C_FP_LO_COMP_GLIT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_C_FP_STB_RD_0_TG_C_FP_HI_COMP_GLIT = 0x20;
        constexpr   int TG_C_FP_STB_RD_0_TG_C_FP_HI_COMP_GLIT_OFFSET = 5;
        constexpr   int TG_C_FP_STB_RD_0_TG_C_FP_HI_COMP_GLIT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_C_FP_STB_RD_0_TG_C_FP_IGNF = 0x40;
        constexpr   int TG_C_FP_STB_RD_0_TG_C_FP_IGNF_OFFSET = 6;
        constexpr   int TG_C_FP_STB_RD_0_TG_C_FP_IGNF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_C_FP_STB_RD_0_TG_C_FP_FRC_FAIL = 0x80;
        constexpr   int TG_C_FP_STB_RD_0_TG_C_FP_FRC_FAIL_OFFSET = 7;
        constexpr   int TG_C_FP_STB_RD_0_TG_C_FP_FRC_FAIL_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_D_FP_STB_RD_0
        constexpr  XDB::REG_ADDR_TYPE TG_D_FP_STB_RD_0 = 0x300070;
        constexpr   XDB::REG_MASK_TYPE TG_D_FP_STB_RD_0_TG_D_FP_LO_COMP_DAT = 0x1;
        constexpr   int TG_D_FP_STB_RD_0_TG_D_FP_LO_COMP_DAT_OFFSET = 0;
        constexpr   int TG_D_FP_STB_RD_0_TG_D_FP_LO_COMP_DAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_D_FP_STB_RD_0_TG_D_FP_HI_COMP_DAT = 0x2;
        constexpr   int TG_D_FP_STB_RD_0_TG_D_FP_HI_COMP_DAT_OFFSET = 1;
        constexpr   int TG_D_FP_STB_RD_0_TG_D_FP_HI_COMP_DAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_D_FP_STB_RD_0_TG_D_FP_LO_COMP_EXP = 0x4;
        constexpr   int TG_D_FP_STB_RD_0_TG_D_FP_LO_COMP_EXP_OFFSET = 2;
        constexpr   int TG_D_FP_STB_RD_0_TG_D_FP_LO_COMP_EXP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_D_FP_STB_RD_0_TG_D_FP_HI_COMP_EXP = 0x8;
        constexpr   int TG_D_FP_STB_RD_0_TG_D_FP_HI_COMP_EXP_OFFSET = 3;
        constexpr   int TG_D_FP_STB_RD_0_TG_D_FP_HI_COMP_EXP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_D_FP_STB_RD_0_TG_D_FP_LO_COMP_GLIT = 0x10;
        constexpr   int TG_D_FP_STB_RD_0_TG_D_FP_LO_COMP_GLIT_OFFSET = 4;
        constexpr   int TG_D_FP_STB_RD_0_TG_D_FP_LO_COMP_GLIT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_D_FP_STB_RD_0_TG_D_FP_HI_COMP_GLIT = 0x20;
        constexpr   int TG_D_FP_STB_RD_0_TG_D_FP_HI_COMP_GLIT_OFFSET = 5;
        constexpr   int TG_D_FP_STB_RD_0_TG_D_FP_HI_COMP_GLIT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_D_FP_STB_RD_0_TG_D_FP_IGNF = 0x40;
        constexpr   int TG_D_FP_STB_RD_0_TG_D_FP_IGNF_OFFSET = 6;
        constexpr   int TG_D_FP_STB_RD_0_TG_D_FP_IGNF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_D_FP_STB_RD_0_TG_D_FP_FRC_FAIL = 0x80;
        constexpr   int TG_D_FP_STB_RD_0_TG_D_FP_FRC_FAIL_OFFSET = 7;
        constexpr   int TG_D_FP_STB_RD_0_TG_D_FP_FRC_FAIL_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_HST_ADD_0
        constexpr  XDB::REG_ADDR_TYPE TG_HST_ADD_0 = 0x300074;
        constexpr   XDB::REG_MASK_TYPE TG_HST_ADD_0_TG_HST_ADD = 0x3f;
        constexpr   int TG_HST_ADD_0_TG_HST_ADD_OFFSET = 0;
        constexpr   int TG_HST_ADD_0_TG_HST_ADD_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_FP_FC_A_0
        constexpr  XDB::REG_ADDR_TYPE TG_FP_FC_A_0 = 0x30007c;
        constexpr   XDB::REG_MASK_TYPE TG_FP_FC_A_0_TG_FC_A = 0xffff;
        constexpr   int TG_FP_FC_A_0_TG_FC_A_OFFSET = 0;
        constexpr   int TG_FP_FC_A_0_TG_FC_A_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_FP_FC_A_0_TG_FC_A_OVER = 0x10000;
        constexpr   int TG_FP_FC_A_0_TG_FC_A_OVER_OFFSET = 16;
        constexpr   int TG_FP_FC_A_0_TG_FC_A_OVER_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_FP_FC_B_0
        constexpr  XDB::REG_ADDR_TYPE TG_FP_FC_B_0 = 0x300080;
        constexpr   XDB::REG_MASK_TYPE TG_FP_FC_B_0_TG_FC_B = 0xffff;
        constexpr   int TG_FP_FC_B_0_TG_FC_B_OFFSET = 0;
        constexpr   int TG_FP_FC_B_0_TG_FC_B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_FP_FC_B_0_TG_FC_B_OVER = 0x10000;
        constexpr   int TG_FP_FC_B_0_TG_FC_B_OVER_OFFSET = 16;
        constexpr   int TG_FP_FC_B_0_TG_FC_B_OVER_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_FP_LF_SHFT_0
        constexpr  XDB::REG_ADDR_TYPE TG_FP_LF_SHFT_0 = 0x300098;
        constexpr   XDB::REG_MASK_TYPE TG_FP_LF_SHFT_0_TG_FP_LF_SHFT = 0xffff;
        constexpr   int TG_FP_LF_SHFT_0_TG_FP_LF_SHFT_OFFSET = 0;
        constexpr   int TG_FP_LF_SHFT_0_TG_FP_LF_SHFT_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_FP_ACCU_FAIL_0
        constexpr  XDB::REG_ADDR_TYPE TG_FP_ACCU_FAIL_0 = 0x300084;
        constexpr   XDB::REG_MASK_TYPE TG_FP_ACCU_FAIL_0_TG_FP_ACCU_FAIL = 0x1;
        constexpr   int TG_FP_ACCU_FAIL_0_TG_FP_ACCU_FAIL_OFFSET = 0;
        constexpr   int TG_FP_ACCU_FAIL_0_TG_FP_ACCU_FAIL_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_IN_MX_DAT_M_0
        constexpr  XDB::REG_ADDR_TYPE TG_IN_MX_DAT_M_0 = 0x300088;
        constexpr   XDB::REG_MASK_TYPE TG_IN_MX_DAT_M_0_TG_IN_MX_DAT_M = 0x3f;
        constexpr   int TG_IN_MX_DAT_M_0_TG_IN_MX_DAT_M_OFFSET = 0;
        constexpr   int TG_IN_MX_DAT_M_0_TG_IN_MX_DAT_M_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_IN_MX_DAT_N_0
        constexpr  XDB::REG_ADDR_TYPE TG_IN_MX_DAT_N_0 = 0x30008c;
        constexpr   XDB::REG_MASK_TYPE TG_IN_MX_DAT_N_0_TG_IN_MX_DAT_N = 0x3f;
        constexpr   int TG_IN_MX_DAT_N_0_TG_IN_MX_DAT_N_OFFSET = 0;
        constexpr   int TG_IN_MX_DAT_N_0_TG_IN_MX_DAT_N_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_IN_MX_DAT_O_0
        constexpr  XDB::REG_ADDR_TYPE TG_IN_MX_DAT_O_0 = 0x300090;
        constexpr   XDB::REG_MASK_TYPE TG_IN_MX_DAT_O_0_TG_IN_MX_DAT_O = 0x3f;
        constexpr   int TG_IN_MX_DAT_O_0_TG_IN_MX_DAT_O_OFFSET = 0;
        constexpr   int TG_IN_MX_DAT_O_0_TG_IN_MX_DAT_O_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_IN_MX_DAT_P_0
        constexpr  XDB::REG_ADDR_TYPE TG_IN_MX_DAT_P_0 = 0x300094;
        constexpr   XDB::REG_MASK_TYPE TG_IN_MX_DAT_P_0_TG_IN_MX_DAT_P = 0x3f;
        constexpr   int TG_IN_MX_DAT_P_0_TG_IN_MX_DAT_P_OFFSET = 0;
        constexpr   int TG_IN_MX_DAT_P_0_TG_IN_MX_DAT_P_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_A_DRV_VRN_CFG_0
        constexpr  XDB::REG_ADDR_TYPE TG_A_DRV_VRN_CFG_0 = 0x3000c0;
        constexpr   XDB::REG_MASK_TYPE TG_A_DRV_VRN_CFG_0_TG_A_DRV_VRN_CFG = 0x1;
        constexpr   int TG_A_DRV_VRN_CFG_0_TG_A_DRV_VRN_CFG_OFFSET = 0;
        constexpr   int TG_A_DRV_VRN_CFG_0_TG_A_DRV_VRN_CFG_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_A_EXP_VRN_CFG_0
        constexpr  XDB::REG_ADDR_TYPE TG_A_EXP_VRN_CFG_0 = 0x3000c4;
        constexpr   XDB::REG_MASK_TYPE TG_A_EXP_VRN_CFG_0_TG_A_EXP_VRN_CFG = 0x1;
        constexpr   int TG_A_EXP_VRN_CFG_0_TG_A_EXP_VRN_CFG_OFFSET = 0;
        constexpr   int TG_A_EXP_VRN_CFG_0_TG_A_EXP_VRN_CFG_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_B_DRV_VRN_CFG_0
        constexpr  XDB::REG_ADDR_TYPE TG_B_DRV_VRN_CFG_0 = 0x3000c8;
        constexpr   XDB::REG_MASK_TYPE TG_B_DRV_VRN_CFG_0_TG_B_DRV_VRN_CFG = 0x1;
        constexpr   int TG_B_DRV_VRN_CFG_0_TG_B_DRV_VRN_CFG_OFFSET = 0;
        constexpr   int TG_B_DRV_VRN_CFG_0_TG_B_DRV_VRN_CFG_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_B_EXP_VRN_CFG_0
        constexpr  XDB::REG_ADDR_TYPE TG_B_EXP_VRN_CFG_0 = 0x3000cc;
        constexpr   XDB::REG_MASK_TYPE TG_B_EXP_VRN_CFG_0_TG_B_EXP_VRN_CFG = 0x1;
        constexpr   int TG_B_EXP_VRN_CFG_0_TG_B_EXP_VRN_CFG_OFFSET = 0;
        constexpr   int TG_B_EXP_VRN_CFG_0_TG_B_EXP_VRN_CFG_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_C_DRV_VRN_CFG_0
        constexpr  XDB::REG_ADDR_TYPE TG_C_DRV_VRN_CFG_0 = 0x3000d0;
        constexpr   XDB::REG_MASK_TYPE TG_C_DRV_VRN_CFG_0_TG_C_DRV_VRN_CFG = 0x1;
        constexpr   int TG_C_DRV_VRN_CFG_0_TG_C_DRV_VRN_CFG_OFFSET = 0;
        constexpr   int TG_C_DRV_VRN_CFG_0_TG_C_DRV_VRN_CFG_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_C_EXP_VRN_CFG_0
        constexpr  XDB::REG_ADDR_TYPE TG_C_EXP_VRN_CFG_0 = 0x3000d4;
        constexpr   XDB::REG_MASK_TYPE TG_C_EXP_VRN_CFG_0_TG_C_EXP_VRN_CFG = 0x1;
        constexpr   int TG_C_EXP_VRN_CFG_0_TG_C_EXP_VRN_CFG_OFFSET = 0;
        constexpr   int TG_C_EXP_VRN_CFG_0_TG_C_EXP_VRN_CFG_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_D_DRV_VRN_CFG_0
        constexpr  XDB::REG_ADDR_TYPE TG_D_DRV_VRN_CFG_0 = 0x3000d8;
        constexpr   XDB::REG_MASK_TYPE TG_D_DRV_VRN_CFG_0_TG_D_DRV_VRN_CFG = 0x1;
        constexpr   int TG_D_DRV_VRN_CFG_0_TG_D_DRV_VRN_CFG_OFFSET = 0;
        constexpr   int TG_D_DRV_VRN_CFG_0_TG_D_DRV_VRN_CFG_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_D_EXP_VRN_CFG_0
        constexpr  XDB::REG_ADDR_TYPE TG_D_EXP_VRN_CFG_0 = 0x3000dc;
        constexpr   XDB::REG_MASK_TYPE TG_D_EXP_VRN_CFG_0_TG_D_EXP_VRN_CFG = 0x1;
        constexpr   int TG_D_EXP_VRN_CFG_0_TG_D_EXP_VRN_CFG_OFFSET = 0;
        constexpr   int TG_D_EXP_VRN_CFG_0_TG_D_EXP_VRN_CFG_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_CAL_MOD_0
        constexpr  XDB::REG_ADDR_TYPE TG_CAL_MOD_0 = 0x300100;
        constexpr   XDB::REG_MASK_TYPE TG_CAL_MOD_0_TG_EXP_4_DRV = 0xf;
        constexpr   int TG_CAL_MOD_0_TG_EXP_4_DRV_OFFSET = 0;
        constexpr   int TG_CAL_MOD_0_TG_EXP_4_DRV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_CAL_MOD_0_TG_DRV_4_EXP = 0xf0;
        constexpr   int TG_CAL_MOD_0_TG_DRV_4_EXP_OFFSET = 4;
        constexpr   int TG_CAL_MOD_0_TG_DRV_4_EXP_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_VRN_SDB_MOD_0
        constexpr  XDB::REG_ADDR_TYPE TG_VRN_SDB_MOD_0 = 0x31c020;
        constexpr   XDB::REG_MASK_TYPE TG_VRN_SDB_MOD_0_TG_VRN_SDB_MOD = 0x1;
        constexpr   int TG_VRN_SDB_MOD_0_TG_VRN_SDB_MOD_OFFSET = 0;
        constexpr   int TG_VRN_SDB_MOD_0_TG_VRN_SDB_MOD_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_SPARE8_0
        constexpr  XDB::REG_ADDR_TYPE TG_SPARE8_0 = 0x300104;
        constexpr   XDB::REG_MASK_TYPE TG_SPARE8_0_TG_SPARE8 = 0xff;
        constexpr   int TG_SPARE8_0_TG_SPARE8_OFFSET = 0;
        constexpr   int TG_SPARE8_0_TG_SPARE8_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_SPARE9_0
        constexpr  XDB::REG_ADDR_TYPE TG_SPARE9_0 = 0x300108;
        constexpr   XDB::REG_MASK_TYPE TG_SPARE9_0_TG_SPARE9 = 0xff;
        constexpr   int TG_SPARE9_0_TG_SPARE9_OFFSET = 0;
        constexpr   int TG_SPARE9_0_TG_SPARE9_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_DBG_SW_MX_0
        constexpr  XDB::REG_ADDR_TYPE TG_DBG_SW_MX_0 = 0x300118;
        constexpr   XDB::REG_MASK_TYPE TG_DBG_SW_MX_0_TG_DBG_SW_MX = 0x3;
        constexpr   int TG_DBG_SW_MX_0_TG_DBG_SW_MX_OFFSET = 0;
        constexpr   int TG_DBG_SW_MX_0_TG_DBG_SW_MX_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_IN_MX_ADD_M_0
        constexpr  XDB::REG_ADDR_TYPE TG_IN_MX_ADD_M_0 = 0x30051c;
        constexpr   XDB::REG_MASK_TYPE TG_IN_MX_ADD_M_0_TG_IN_MX_ADD_M = 0x7f;
        constexpr   int TG_IN_MX_ADD_M_0_TG_IN_MX_ADD_M_OFFSET = 0;
        constexpr   int TG_IN_MX_ADD_M_0_TG_IN_MX_ADD_M_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_IN_MX_ADD_N_0
        constexpr  XDB::REG_ADDR_TYPE TG_IN_MX_ADD_N_0 = 0x300520;
        constexpr   XDB::REG_MASK_TYPE TG_IN_MX_ADD_N_0_TG_IN_MX_ADD_N = 0x7f;
        constexpr   int TG_IN_MX_ADD_N_0_TG_IN_MX_ADD_N_OFFSET = 0;
        constexpr   int TG_IN_MX_ADD_N_0_TG_IN_MX_ADD_N_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_EDGES_DIS_0
        constexpr  XDB::REG_ADDR_TYPE TG_EDGES_DIS_0 = 0x300524;
        constexpr   XDB::REG_MASK_TYPE TG_EDGES_DIS_0_TG_EDGES_DIS = 0x1;
        constexpr   int TG_EDGES_DIS_0_TG_EDGES_DIS_OFFSET = 0;
        constexpr   int TG_EDGES_DIS_0_TG_EDGES_DIS_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_TS_RAM_A_0
        constexpr  XDB::REG_ADDR_TYPE TG_TS_RAM_A_0 = 0x30e000;
        constexpr   XDB::REG_MASK_TYPE TG_TS_RAM_A_0_TG_TS_RAM_A = 0xffffff;
        constexpr   int TG_TS_RAM_A_0_TG_TS_RAM_A_OFFSET = 0;
        constexpr   int TG_TS_RAM_A_0_TG_TS_RAM_A_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_TS_RAM_B_0
        constexpr  XDB::REG_ADDR_TYPE TG_TS_RAM_B_0 = 0x30e400;
        constexpr   XDB::REG_MASK_TYPE TG_TS_RAM_B_0_TG_TS_RAM_B = 0xffffff;
        constexpr   int TG_TS_RAM_B_0_TG_TS_RAM_B_OFFSET = 0;
        constexpr   int TG_TS_RAM_B_0_TG_TS_RAM_B_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_TS_RAM_C_0
        constexpr  XDB::REG_ADDR_TYPE TG_TS_RAM_C_0 = 0x30e800;
        constexpr   XDB::REG_MASK_TYPE TG_TS_RAM_C_0_TG_TS_RAM_C = 0xffffff;
        constexpr   int TG_TS_RAM_C_0_TG_TS_RAM_C_OFFSET = 0;
        constexpr   int TG_TS_RAM_C_0_TG_TS_RAM_C_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_TS_RAM_D_0
        constexpr  XDB::REG_ADDR_TYPE TG_TS_RAM_D_0 = 0x30ec00;
        constexpr   XDB::REG_MASK_TYPE TG_TS_RAM_D_0_TG_TS_RAM_D = 0xffffff;
        constexpr   int TG_TS_RAM_D_0_TG_TS_RAM_D_OFFSET = 0;
        constexpr   int TG_TS_RAM_D_0_TG_TS_RAM_D_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_FS_RAM_0
        constexpr  XDB::REG_ADDR_TYPE TG_FS_RAM_0 = 0x318000;
        constexpr   XDB::REG_MASK_TYPE TG_FS_RAM_0_TG_FS_MAIN_A = 0xff;
        constexpr   int TG_FS_RAM_0_TG_FS_MAIN_A_OFFSET = 0;
        constexpr   int TG_FS_RAM_0_TG_FS_MAIN_A_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_FS_RAM_0_TG_FS_MAIN_B = 0xff00;
        constexpr   int TG_FS_RAM_0_TG_FS_MAIN_B_OFFSET = 8;
        constexpr   int TG_FS_RAM_0_TG_FS_MAIN_B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_FS_RAM_0_TG_FS_MAIN_C = 0xff0000;
        constexpr   int TG_FS_RAM_0_TG_FS_MAIN_C_OFFSET = 16;
        constexpr   int TG_FS_RAM_0_TG_FS_MAIN_C_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_FS_RAM_0_TG_FS_MAIN_D = 0xff000000;
        constexpr   int TG_FS_RAM_0_TG_FS_MAIN_D_OFFSET = 24;
        constexpr   int TG_FS_RAM_0_TG_FS_MAIN_D_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_FS_RAM_A_0
        constexpr  XDB::REG_ADDR_TYPE TG_FS_RAM_A_0 = 0x30f000;
        constexpr   XDB::REG_MASK_TYPE TG_FS_RAM_A_0_TG_FMT_A = 0x3f;
        constexpr   int TG_FS_RAM_A_0_TG_FMT_A_OFFSET = 0;
        constexpr   int TG_FS_RAM_A_0_TG_FMT_A_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_FS_RAM_A_0_TG_DIS_A = 0x40;
        constexpr   int TG_FS_RAM_A_0_TG_DIS_A_OFFSET = 6;
        constexpr   int TG_FS_RAM_A_0_TG_DIS_A_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_FS_RAM_A_0_TG_STB_A = 0x80;
        constexpr   int TG_FS_RAM_A_0_TG_STB_A_OFFSET = 7;
        constexpr   int TG_FS_RAM_A_0_TG_STB_A_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_FS_RAM_B_0
        constexpr  XDB::REG_ADDR_TYPE TG_FS_RAM_B_0 = 0x30f400;
        constexpr   XDB::REG_MASK_TYPE TG_FS_RAM_B_0_TG_FMT_B = 0x3f;
        constexpr   int TG_FS_RAM_B_0_TG_FMT_B_OFFSET = 0;
        constexpr   int TG_FS_RAM_B_0_TG_FMT_B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_FS_RAM_B_0_TG_DIS_B = 0x40;
        constexpr   int TG_FS_RAM_B_0_TG_DIS_B_OFFSET = 6;
        constexpr   int TG_FS_RAM_B_0_TG_DIS_B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_FS_RAM_B_0_TG_STB_B = 0x80;
        constexpr   int TG_FS_RAM_B_0_TG_STB_B_OFFSET = 7;
        constexpr   int TG_FS_RAM_B_0_TG_STB_B_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_FS_RAM_C_0
        constexpr  XDB::REG_ADDR_TYPE TG_FS_RAM_C_0 = 0x30f800;
        constexpr   XDB::REG_MASK_TYPE TG_FS_RAM_C_0_TG_FMT_C = 0x3f;
        constexpr   int TG_FS_RAM_C_0_TG_FMT_C_OFFSET = 0;
        constexpr   int TG_FS_RAM_C_0_TG_FMT_C_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_FS_RAM_C_0_TG_DIS_C = 0x40;
        constexpr   int TG_FS_RAM_C_0_TG_DIS_C_OFFSET = 6;
        constexpr   int TG_FS_RAM_C_0_TG_DIS_C_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_FS_RAM_C_0_TG_STB_C = 0x80;
        constexpr   int TG_FS_RAM_C_0_TG_STB_C_OFFSET = 7;
        constexpr   int TG_FS_RAM_C_0_TG_STB_C_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_FS_RAM_D_0
        constexpr  XDB::REG_ADDR_TYPE TG_FS_RAM_D_0 = 0x30fc00;
        constexpr   XDB::REG_MASK_TYPE TG_FS_RAM_D_0_TG_FMT_D = 0x3f;
        constexpr   int TG_FS_RAM_D_0_TG_FMT_D_OFFSET = 0;
        constexpr   int TG_FS_RAM_D_0_TG_FMT_D_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_FS_RAM_D_0_TG_DIS_D = 0x40;
        constexpr   int TG_FS_RAM_D_0_TG_DIS_D_OFFSET = 6;
        constexpr   int TG_FS_RAM_D_0_TG_DIS_D_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_FS_RAM_D_0_TG_STB_D = 0x80;
        constexpr   int TG_FS_RAM_D_0_TG_STB_D_OFFSET = 7;
        constexpr   int TG_FS_RAM_D_0_TG_STB_D_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_SS_RAM_0
        constexpr  XDB::REG_ADDR_TYPE TG_SS_RAM_0 = 0x30d800;
        constexpr   XDB::REG_MASK_TYPE TG_SS_RAM_0_TG_SS0 = 0xf;
        constexpr   int TG_SS_RAM_0_TG_SS0_OFFSET = 0;
        constexpr   int TG_SS_RAM_0_TG_SS0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_SS_RAM_0_TG_SS1 = 0xf0;
        constexpr   int TG_SS_RAM_0_TG_SS1_OFFSET = 4;
        constexpr   int TG_SS_RAM_0_TG_SS1_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_FMT_LOG_RAM0_0
        constexpr  XDB::REG_ADDR_TYPE TG_FMT_LOG_RAM0_0 = 0x301000;
        constexpr   XDB::REG_MASK_TYPE TG_FMT_LOG_RAM0_0_TG_FMT_DRV = 0xf;
        constexpr   int TG_FMT_LOG_RAM0_0_TG_FMT_DRV_OFFSET = 0;
        constexpr   int TG_FMT_LOG_RAM0_0_TG_FMT_DRV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_FMT_LOG_RAM0_0_TG_FMT_INV_DRV = 0x10;
        constexpr   int TG_FMT_LOG_RAM0_0_TG_FMT_INV_DRV_OFFSET = 4;
        constexpr   int TG_FMT_LOG_RAM0_0_TG_FMT_INV_DRV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_FMT_LOG_RAM0_0_TG_FMT_MISC = 0x1e0;
        constexpr   int TG_FMT_LOG_RAM0_0_TG_FMT_MISC_OFFSET = 5;
        constexpr   int TG_FMT_LOG_RAM0_0_TG_FMT_MISC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_FMT_LOG_RAM0_0_TG_FMT_INV_MISC = 0x200;
        constexpr   int TG_FMT_LOG_RAM0_0_TG_FMT_INV_MISC_OFFSET = 9;
        constexpr   int TG_FMT_LOG_RAM0_0_TG_FMT_INV_MISC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_FMT_LOG_RAM0_0_TG_FMT_HIZ = 0x3c00;
        constexpr   int TG_FMT_LOG_RAM0_0_TG_FMT_HIZ_OFFSET = 10;
        constexpr   int TG_FMT_LOG_RAM0_0_TG_FMT_HIZ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_FMT_LOG_RAM0_0_TG_FMT_INV_HIZ = 0x4000;
        constexpr   int TG_FMT_LOG_RAM0_0_TG_FMT_INV_HIZ_OFFSET = 14;
        constexpr   int TG_FMT_LOG_RAM0_0_TG_FMT_INV_HIZ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_FMT_LOG_RAM0_0_TG_FMT_HI = 0x78000;
        constexpr   int TG_FMT_LOG_RAM0_0_TG_FMT_HI_OFFSET = 15;
        constexpr   int TG_FMT_LOG_RAM0_0_TG_FMT_HI_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_FMT_LOG_RAM0_0_TG_FMT_INV_HI = 0x80000;
        constexpr   int TG_FMT_LOG_RAM0_0_TG_FMT_INV_HI_OFFSET = 19;
        constexpr   int TG_FMT_LOG_RAM0_0_TG_FMT_INV_HI_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_FMT_LOG_RAM0_0_TG_FMT_LO = 0xf00000;
        constexpr   int TG_FMT_LOG_RAM0_0_TG_FMT_LO_OFFSET = 20;
        constexpr   int TG_FMT_LOG_RAM0_0_TG_FMT_LO_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_FMT_LOG_RAM1_0
        constexpr  XDB::REG_ADDR_TYPE TG_FMT_LOG_RAM1_0 = 0x301100;
        constexpr   XDB::REG_MASK_TYPE TG_FMT_LOG_RAM1_0_TG_FMT_INV_LO = 0x1;
        constexpr   int TG_FMT_LOG_RAM1_0_TG_FMT_INV_LO_OFFSET = 0;
        constexpr   int TG_FMT_LOG_RAM1_0_TG_FMT_INV_LO_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_FMT_LOG_RAM1_0_TG_FMT_OP = 0x1e;
        constexpr   int TG_FMT_LOG_RAM1_0_TG_FMT_OP_OFFSET = 1;
        constexpr   int TG_FMT_LOG_RAM1_0_TG_FMT_OP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_FMT_LOG_RAM1_0_TG_FMT_INV_OP = 0x20;
        constexpr   int TG_FMT_LOG_RAM1_0_TG_FMT_INV_OP_OFFSET = 5;
        constexpr   int TG_FMT_LOG_RAM1_0_TG_FMT_INV_OP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_FMT_LOG_RAM1_0_TG_FMT_CLO = 0x3c0;
        constexpr   int TG_FMT_LOG_RAM1_0_TG_FMT_CLO_OFFSET = 6;
        constexpr   int TG_FMT_LOG_RAM1_0_TG_FMT_CLO_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_FMT_LOG_RAM1_0_TG_FMT_INV_CLO = 0x400;
        constexpr   int TG_FMT_LOG_RAM1_0_TG_FMT_INV_CLO_OFFSET = 10;
        constexpr   int TG_FMT_LOG_RAM1_0_TG_FMT_INV_CLO_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_FMT_LOG_RAM1_0_TG_FMT_FAIL = 0x7800;
        constexpr   int TG_FMT_LOG_RAM1_0_TG_FMT_FAIL_OFFSET = 11;
        constexpr   int TG_FMT_LOG_RAM1_0_TG_FMT_FAIL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_FMT_LOG_RAM1_0_TG_FMT_INV_FAIL = 0x8000;
        constexpr   int TG_FMT_LOG_RAM1_0_TG_FMT_INV_FAIL_OFFSET = 15;
        constexpr   int TG_FMT_LOG_RAM1_0_TG_FMT_INV_FAIL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_FMT_LOG_RAM1_0_TG_FMT_IGNF = 0xf0000;
        constexpr   int TG_FMT_LOG_RAM1_0_TG_FMT_IGNF_OFFSET = 16;
        constexpr   int TG_FMT_LOG_RAM1_0_TG_FMT_IGNF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_FMT_LOG_RAM1_0_TG_FMT_INV_IGNF = 0x100000;
        constexpr   int TG_FMT_LOG_RAM1_0_TG_FMT_INV_IGNF_OFFSET = 20;
        constexpr   int TG_FMT_LOG_RAM1_0_TG_FMT_INV_IGNF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_FMT_LOG_RAM1_0_TG_FMT_CAL = 0x1e00000;
        constexpr   int TG_FMT_LOG_RAM1_0_TG_FMT_CAL_OFFSET = 21;
        constexpr   int TG_FMT_LOG_RAM1_0_TG_FMT_CAL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_FMT_LOG_RAM1_0_TG_FMT_INV_CAL = 0x2000000;
        constexpr   int TG_FMT_LOG_RAM1_0_TG_FMT_INV_CAL_OFFSET = 25;
        constexpr   int TG_FMT_LOG_RAM1_0_TG_FMT_INV_CAL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_FMT_LOG_RAM1_0_TG_FMT_FMX = 0x3c000000;
        constexpr   int TG_FMT_LOG_RAM1_0_TG_FMT_FMX_OFFSET = 26;
        constexpr   int TG_FMT_LOG_RAM1_0_TG_FMT_FMX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_FMT_LOG_RAM1_0_TG_FMT_INV_FMX = 0x40000000;
        constexpr   int TG_FMT_LOG_RAM1_0_TG_FMT_INV_FMX_OFFSET = 30;
        constexpr   int TG_FMT_LOG_RAM1_0_TG_FMT_INV_FMX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_FMT_LOG_RAM1_0_TG_FMT_DRV_EXP = 0x80000000;
        constexpr   int TG_FMT_LOG_RAM1_0_TG_FMT_DRV_EXP_OFFSET = 31;
        constexpr   int TG_FMT_LOG_RAM1_0_TG_FMT_DRV_EXP_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_CAL_RAM0_0
        constexpr  XDB::REG_ADDR_TYPE TG_CAL_RAM0_0 = 0x301800;
        constexpr   XDB::REG_MASK_TYPE TG_CAL_RAM0_0_TG_CAL_RAM0 = 0xfff;
        constexpr   int TG_CAL_RAM0_0_TG_CAL_RAM0_OFFSET = 0;
        constexpr   int TG_CAL_RAM0_0_TG_CAL_RAM0_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_CAL_RAM1_0
        constexpr  XDB::REG_ADDR_TYPE TG_CAL_RAM1_0 = 0x301a00;
        constexpr   XDB::REG_MASK_TYPE TG_CAL_RAM1_0_TG_CAL_RAM1 = 0xfff;
        constexpr   int TG_CAL_RAM1_0_TG_CAL_RAM1_OFFSET = 0;
        constexpr   int TG_CAL_RAM1_0_TG_CAL_RAM1_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_CAL_RAM2_0
        constexpr  XDB::REG_ADDR_TYPE TG_CAL_RAM2_0 = 0x301c00;
        constexpr   XDB::REG_MASK_TYPE TG_CAL_RAM2_0_TG_CAL_RAM2 = 0xfff;
        constexpr   int TG_CAL_RAM2_0_TG_CAL_RAM2_OFFSET = 0;
        constexpr   int TG_CAL_RAM2_0_TG_CAL_RAM2_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_CAL_RAM3_0
        constexpr  XDB::REG_ADDR_TYPE TG_CAL_RAM3_0 = 0x301e00;
        constexpr   XDB::REG_MASK_TYPE TG_CAL_RAM3_0_TG_CAL_RAM3 = 0xfff;
        constexpr   int TG_CAL_RAM3_0_TG_CAL_RAM3_OFFSET = 0;
        constexpr   int TG_CAL_RAM3_0_TG_CAL_RAM3_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_HST_RAM_0
        constexpr  XDB::REG_ADDR_TYPE TG_HST_RAM_0 = 0x303e00;
        constexpr   XDB::REG_MASK_TYPE TG_HST_RAM_0_TG_A_HST_HI_GLIT = 0x1;
        constexpr   int TG_HST_RAM_0_TG_A_HST_HI_GLIT_OFFSET = 0;
        constexpr   int TG_HST_RAM_0_TG_A_HST_HI_GLIT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_HST_RAM_0_TG_A_HST_LO_GLIT = 0x2;
        constexpr   int TG_HST_RAM_0_TG_A_HST_LO_GLIT_OFFSET = 1;
        constexpr   int TG_HST_RAM_0_TG_A_HST_LO_GLIT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_HST_RAM_0_TG_A_HST_HI_COMP = 0x4;
        constexpr   int TG_HST_RAM_0_TG_A_HST_HI_COMP_OFFSET = 2;
        constexpr   int TG_HST_RAM_0_TG_A_HST_HI_COMP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_HST_RAM_0_TG_A_HST_LO_COMP = 0x8;
        constexpr   int TG_HST_RAM_0_TG_A_HST_LO_COMP_OFFSET = 3;
        constexpr   int TG_HST_RAM_0_TG_A_HST_LO_COMP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_HST_RAM_0_TG_A_HST_FAIL = 0x10;
        constexpr   int TG_HST_RAM_0_TG_A_HST_FAIL_OFFSET = 4;
        constexpr   int TG_HST_RAM_0_TG_A_HST_FAIL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_HST_RAM_0_TG_A_HST_STB = 0x20;
        constexpr   int TG_HST_RAM_0_TG_A_HST_STB_OFFSET = 5;
        constexpr   int TG_HST_RAM_0_TG_A_HST_STB_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_HST_RAM_0_TG_B_HST_HI_GLIT = 0x40;
        constexpr   int TG_HST_RAM_0_TG_B_HST_HI_GLIT_OFFSET = 6;
        constexpr   int TG_HST_RAM_0_TG_B_HST_HI_GLIT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_HST_RAM_0_TG_B_HST_LO_GLIT = 0x80;
        constexpr   int TG_HST_RAM_0_TG_B_HST_LO_GLIT_OFFSET = 7;
        constexpr   int TG_HST_RAM_0_TG_B_HST_LO_GLIT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_HST_RAM_0_TG_B_HST_HI_COMP = 0x100;
        constexpr   int TG_HST_RAM_0_TG_B_HST_HI_COMP_OFFSET = 8;
        constexpr   int TG_HST_RAM_0_TG_B_HST_HI_COMP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_HST_RAM_0_TG_B_HST_LO_COMP = 0x200;
        constexpr   int TG_HST_RAM_0_TG_B_HST_LO_COMP_OFFSET = 9;
        constexpr   int TG_HST_RAM_0_TG_B_HST_LO_COMP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_HST_RAM_0_TG_B_HST_FAIL = 0x400;
        constexpr   int TG_HST_RAM_0_TG_B_HST_FAIL_OFFSET = 10;
        constexpr   int TG_HST_RAM_0_TG_B_HST_FAIL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_HST_RAM_0_TG_B_HST_STB = 0x800;
        constexpr   int TG_HST_RAM_0_TG_B_HST_STB_OFFSET = 11;
        constexpr   int TG_HST_RAM_0_TG_B_HST_STB_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_HST_RAM_0_TG_C_HST_HI_GLIT = 0x1000;
        constexpr   int TG_HST_RAM_0_TG_C_HST_HI_GLIT_OFFSET = 12;
        constexpr   int TG_HST_RAM_0_TG_C_HST_HI_GLIT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_HST_RAM_0_TG_C_HST_LO_GLIT = 0x2000;
        constexpr   int TG_HST_RAM_0_TG_C_HST_LO_GLIT_OFFSET = 13;
        constexpr   int TG_HST_RAM_0_TG_C_HST_LO_GLIT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_HST_RAM_0_TG_C_HST_HI_COMP = 0x4000;
        constexpr   int TG_HST_RAM_0_TG_C_HST_HI_COMP_OFFSET = 14;
        constexpr   int TG_HST_RAM_0_TG_C_HST_HI_COMP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_HST_RAM_0_TG_C_HST_LO_COMP = 0x8000;
        constexpr   int TG_HST_RAM_0_TG_C_HST_LO_COMP_OFFSET = 15;
        constexpr   int TG_HST_RAM_0_TG_C_HST_LO_COMP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_HST_RAM_0_TG_C_HST_FAIL = 0x10000;
        constexpr   int TG_HST_RAM_0_TG_C_HST_FAIL_OFFSET = 16;
        constexpr   int TG_HST_RAM_0_TG_C_HST_FAIL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_HST_RAM_0_TG_C_HST_STB = 0x20000;
        constexpr   int TG_HST_RAM_0_TG_C_HST_STB_OFFSET = 17;
        constexpr   int TG_HST_RAM_0_TG_C_HST_STB_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_HST_RAM_0_TG_D_HST_HI_GLIT = 0x40000;
        constexpr   int TG_HST_RAM_0_TG_D_HST_HI_GLIT_OFFSET = 18;
        constexpr   int TG_HST_RAM_0_TG_D_HST_HI_GLIT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_HST_RAM_0_TG_D_HST_LO_GLIT = 0x80000;
        constexpr   int TG_HST_RAM_0_TG_D_HST_LO_GLIT_OFFSET = 19;
        constexpr   int TG_HST_RAM_0_TG_D_HST_LO_GLIT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_HST_RAM_0_TG_D_HST_HI_COMP = 0x100000;
        constexpr   int TG_HST_RAM_0_TG_D_HST_HI_COMP_OFFSET = 20;
        constexpr   int TG_HST_RAM_0_TG_D_HST_HI_COMP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_HST_RAM_0_TG_D_HST_LO_COMP = 0x200000;
        constexpr   int TG_HST_RAM_0_TG_D_HST_LO_COMP_OFFSET = 21;
        constexpr   int TG_HST_RAM_0_TG_D_HST_LO_COMP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_HST_RAM_0_TG_D_HST_FAIL = 0x400000;
        constexpr   int TG_HST_RAM_0_TG_D_HST_FAIL_OFFSET = 22;
        constexpr   int TG_HST_RAM_0_TG_D_HST_FAIL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_HST_RAM_0_TG_D_HST_STB = 0x800000;
        constexpr   int TG_HST_RAM_0_TG_D_HST_STB_OFFSET = 23;
        constexpr   int TG_HST_RAM_0_TG_D_HST_STB_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_A_DRV_VRN_CAL_RAM_0
        constexpr  XDB::REG_ADDR_TYPE TG_A_DRV_VRN_CAL_RAM_0 = 0x304000;
        constexpr   XDB::REG_MASK_TYPE TG_A_DRV_VRN_CAL_RAM_0_TG_A_DRV_VRN_CAL_RAM = 0x3ff;
        constexpr   int TG_A_DRV_VRN_CAL_RAM_0_TG_A_DRV_VRN_CAL_RAM_OFFSET = 0;
        constexpr   int TG_A_DRV_VRN_CAL_RAM_0_TG_A_DRV_VRN_CAL_RAM_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_B_DRV_VRN_CAL_RAM_0
        constexpr  XDB::REG_ADDR_TYPE TG_B_DRV_VRN_CAL_RAM_0 = 0x304400;
        constexpr   XDB::REG_MASK_TYPE TG_B_DRV_VRN_CAL_RAM_0_TG_B_DRV_VRN_CAL_RAM = 0x3ff;
        constexpr   int TG_B_DRV_VRN_CAL_RAM_0_TG_B_DRV_VRN_CAL_RAM_OFFSET = 0;
        constexpr   int TG_B_DRV_VRN_CAL_RAM_0_TG_B_DRV_VRN_CAL_RAM_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_C_DRV_VRN_CAL_RAM_0
        constexpr  XDB::REG_ADDR_TYPE TG_C_DRV_VRN_CAL_RAM_0 = 0x304800;
        constexpr   XDB::REG_MASK_TYPE TG_C_DRV_VRN_CAL_RAM_0_TG_C_DRV_VRN_CAL_RAM = 0x3ff;
        constexpr   int TG_C_DRV_VRN_CAL_RAM_0_TG_C_DRV_VRN_CAL_RAM_OFFSET = 0;
        constexpr   int TG_C_DRV_VRN_CAL_RAM_0_TG_C_DRV_VRN_CAL_RAM_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_D_DRV_VRN_CAL_RAM_0
        constexpr  XDB::REG_ADDR_TYPE TG_D_DRV_VRN_CAL_RAM_0 = 0x304c00;
        constexpr   XDB::REG_MASK_TYPE TG_D_DRV_VRN_CAL_RAM_0_TG_D_DRV_VRN_CAL_RAM = 0x3ff;
        constexpr   int TG_D_DRV_VRN_CAL_RAM_0_TG_D_DRV_VRN_CAL_RAM_OFFSET = 0;
        constexpr   int TG_D_DRV_VRN_CAL_RAM_0_TG_D_DRV_VRN_CAL_RAM_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_A_EXP_VRN_CAL_RAM_0
        constexpr  XDB::REG_ADDR_TYPE TG_A_EXP_VRN_CAL_RAM_0 = 0x305000;
        constexpr   XDB::REG_MASK_TYPE TG_A_EXP_VRN_CAL_RAM_0_TG_A_EXP_VRN_CAL_RAM = 0x3ff;
        constexpr   int TG_A_EXP_VRN_CAL_RAM_0_TG_A_EXP_VRN_CAL_RAM_OFFSET = 0;
        constexpr   int TG_A_EXP_VRN_CAL_RAM_0_TG_A_EXP_VRN_CAL_RAM_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_B_EXP_VRN_CAL_RAM_0
        constexpr  XDB::REG_ADDR_TYPE TG_B_EXP_VRN_CAL_RAM_0 = 0x305400;
        constexpr   XDB::REG_MASK_TYPE TG_B_EXP_VRN_CAL_RAM_0_TG_B_EXP_VRN_CAL_RAM = 0x3ff;
        constexpr   int TG_B_EXP_VRN_CAL_RAM_0_TG_B_EXP_VRN_CAL_RAM_OFFSET = 0;
        constexpr   int TG_B_EXP_VRN_CAL_RAM_0_TG_B_EXP_VRN_CAL_RAM_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_C_EXP_VRN_CAL_RAM_0
        constexpr  XDB::REG_ADDR_TYPE TG_C_EXP_VRN_CAL_RAM_0 = 0x305800;
        constexpr   XDB::REG_MASK_TYPE TG_C_EXP_VRN_CAL_RAM_0_TG_C_EXP_VRN_CAL_RAM = 0x3ff;
        constexpr   int TG_C_EXP_VRN_CAL_RAM_0_TG_C_EXP_VRN_CAL_RAM_OFFSET = 0;
        constexpr   int TG_C_EXP_VRN_CAL_RAM_0_TG_C_EXP_VRN_CAL_RAM_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_D_EXP_VRN_CAL_RAM_0
        constexpr  XDB::REG_ADDR_TYPE TG_D_EXP_VRN_CAL_RAM_0 = 0x305c00;
        constexpr   XDB::REG_MASK_TYPE TG_D_EXP_VRN_CAL_RAM_0_TG_D_EXP_VRN_CAL_RAM = 0x3ff;
        constexpr   int TG_D_EXP_VRN_CAL_RAM_0_TG_D_EXP_VRN_CAL_RAM_OFFSET = 0;
        constexpr   int TG_D_EXP_VRN_CAL_RAM_0_TG_D_EXP_VRN_CAL_RAM_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_RAM_SPARE0_0
        constexpr  XDB::REG_ADDR_TYPE TG_RAM_SPARE0_0 = 0x306000;
        constexpr   XDB::REG_MASK_TYPE TG_RAM_SPARE0_0_TG_RAM_SPARE0 = 0x3ff;
        constexpr   int TG_RAM_SPARE0_0_TG_RAM_SPARE0_OFFSET = 0;
        constexpr   int TG_RAM_SPARE0_0_TG_RAM_SPARE0_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_RAM_SPARE1_0
        constexpr  XDB::REG_ADDR_TYPE TG_RAM_SPARE1_0 = 0x306400;
        constexpr   XDB::REG_MASK_TYPE TG_RAM_SPARE1_0_TG_RAM_SPARE1 = 0xff;
        constexpr   int TG_RAM_SPARE1_0_TG_RAM_SPARE1_OFFSET = 0;
        constexpr   int TG_RAM_SPARE1_0_TG_RAM_SPARE1_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_RAM_SPARE2_0
        constexpr  XDB::REG_ADDR_TYPE TG_RAM_SPARE2_0 = 0x306800;
        constexpr   XDB::REG_MASK_TYPE TG_RAM_SPARE2_0_TG_RAM_SPARE2 = 0xff;
        constexpr   int TG_RAM_SPARE2_0_TG_RAM_SPARE2_OFFSET = 0;
        constexpr   int TG_RAM_SPARE2_0_TG_RAM_SPARE2_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_RAM_SPARE3_0
        constexpr  XDB::REG_ADDR_TYPE TG_RAM_SPARE3_0 = 0x306c00;
        constexpr   XDB::REG_MASK_TYPE TG_RAM_SPARE3_0_TG_RAM_SPARE3 = 0xff;
        constexpr   int TG_RAM_SPARE3_0_TG_RAM_SPARE3_OFFSET = 0;
        constexpr   int TG_RAM_SPARE3_0_TG_RAM_SPARE3_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_RAM_SPARE4_0
        constexpr  XDB::REG_ADDR_TYPE TG_RAM_SPARE4_0 = 0x307000;
        constexpr   XDB::REG_MASK_TYPE TG_RAM_SPARE4_0_TG_RAM_SPARE4 = 0xff;
        constexpr   int TG_RAM_SPARE4_0_TG_RAM_SPARE4_OFFSET = 0;
        constexpr   int TG_RAM_SPARE4_0_TG_RAM_SPARE4_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_RAM_SPARE5_0
        constexpr  XDB::REG_ADDR_TYPE TG_RAM_SPARE5_0 = 0x307400;
        constexpr   XDB::REG_MASK_TYPE TG_RAM_SPARE5_0_TG_RAM_SPARE5 = 0xff;
        constexpr   int TG_RAM_SPARE5_0_TG_RAM_SPARE5_OFFSET = 0;
        constexpr   int TG_RAM_SPARE5_0_TG_RAM_SPARE5_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_RAM_SPARE6_0
        constexpr  XDB::REG_ADDR_TYPE TG_RAM_SPARE6_0 = 0x307800;
        constexpr   XDB::REG_MASK_TYPE TG_RAM_SPARE6_0_TG_RAM_SPARE6 = 0xff;
        constexpr   int TG_RAM_SPARE6_0_TG_RAM_SPARE6_OFFSET = 0;
        constexpr   int TG_RAM_SPARE6_0_TG_RAM_SPARE6_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_RAM_SPARE7_0
        constexpr  XDB::REG_ADDR_TYPE TG_RAM_SPARE7_0 = 0x307c00;
        constexpr   XDB::REG_MASK_TYPE TG_RAM_SPARE7_0_TG_RAM_SPARE7 = 0xff;
        constexpr   int TG_RAM_SPARE7_0_TG_RAM_SPARE7_OFFSET = 0;
        constexpr   int TG_RAM_SPARE7_0_TG_RAM_SPARE7_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_ALL_VRN_CAL_RAM_0
        constexpr  XDB::REG_ADDR_TYPE TG_ALL_VRN_CAL_RAM_0 = 0x308000;
        constexpr   XDB::REG_MASK_TYPE TG_ALL_VRN_CAL_RAM_0_TG_ALL_VRN_CAL_RAM = 0x3ff;
        constexpr   int TG_ALL_VRN_CAL_RAM_0_TG_ALL_VRN_CAL_RAM_OFFSET = 0;
        constexpr   int TG_ALL_VRN_CAL_RAM_0_TG_ALL_VRN_CAL_RAM_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_LATE_FF_RAM_0
        constexpr  XDB::REG_ADDR_TYPE TG_LATE_FF_RAM_0 = 0x314600;
        constexpr   XDB::REG_MASK_TYPE TG_LATE_FF_RAM_0_TG_LATE_FF_RAM = 0xffffff;
        constexpr   int TG_LATE_FF_RAM_0_TG_LATE_FF_RAM_OFFSET = 0;
        constexpr   int TG_LATE_FF_RAM_0_TG_LATE_FF_RAM_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_A_FF_DRV_DAT_0
        constexpr  XDB::REG_ADDR_TYPE TG_A_FF_DRV_DAT_0 = 0x310000;
        constexpr   XDB::REG_MASK_TYPE TG_A_FF_DRV_DAT_0_TG_A_FF_DRV_DAT = 0xf;
        constexpr   int TG_A_FF_DRV_DAT_0_TG_A_FF_DRV_DAT_OFFSET = 0;
        constexpr   int TG_A_FF_DRV_DAT_0_TG_A_FF_DRV_DAT_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_B_FF_DRV_DAT_0
        constexpr  XDB::REG_ADDR_TYPE TG_B_FF_DRV_DAT_0 = 0x310100;
        constexpr   XDB::REG_MASK_TYPE TG_B_FF_DRV_DAT_0_TG_B_FF_DRV_DAT = 0xf;
        constexpr   int TG_B_FF_DRV_DAT_0_TG_B_FF_DRV_DAT_OFFSET = 0;
        constexpr   int TG_B_FF_DRV_DAT_0_TG_B_FF_DRV_DAT_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_C_FF_DRV_DAT_0
        constexpr  XDB::REG_ADDR_TYPE TG_C_FF_DRV_DAT_0 = 0x310200;
        constexpr   XDB::REG_MASK_TYPE TG_C_FF_DRV_DAT_0_TG_C_FF_DRV_DAT = 0xf;
        constexpr   int TG_C_FF_DRV_DAT_0_TG_C_FF_DRV_DAT_OFFSET = 0;
        constexpr   int TG_C_FF_DRV_DAT_0_TG_C_FF_DRV_DAT_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_D_FF_DRV_DAT_0
        constexpr  XDB::REG_ADDR_TYPE TG_D_FF_DRV_DAT_0 = 0x310300;
        constexpr   XDB::REG_MASK_TYPE TG_D_FF_DRV_DAT_0_TG_D_FF_DRV_DAT = 0xf;
        constexpr   int TG_D_FF_DRV_DAT_0_TG_D_FF_DRV_DAT_OFFSET = 0;
        constexpr   int TG_D_FF_DRV_DAT_0_TG_D_FF_DRV_DAT_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_A_FF_EXP_DAT_0
        constexpr  XDB::REG_ADDR_TYPE TG_A_FF_EXP_DAT_0 = 0x310400;
        constexpr   XDB::REG_MASK_TYPE TG_A_FF_EXP_DAT_0_TG_A_FF_EXP_DAT = 0xff;
        constexpr   int TG_A_FF_EXP_DAT_0_TG_A_FF_EXP_DAT_OFFSET = 0;
        constexpr   int TG_A_FF_EXP_DAT_0_TG_A_FF_EXP_DAT_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_B_FF_EXP_DAT_0
        constexpr  XDB::REG_ADDR_TYPE TG_B_FF_EXP_DAT_0 = 0x310500;
        constexpr   XDB::REG_MASK_TYPE TG_B_FF_EXP_DAT_0_TG_B_FF_EXP_DAT = 0xff;
        constexpr   int TG_B_FF_EXP_DAT_0_TG_B_FF_EXP_DAT_OFFSET = 0;
        constexpr   int TG_B_FF_EXP_DAT_0_TG_B_FF_EXP_DAT_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_C_FF_EXP_DAT_0
        constexpr  XDB::REG_ADDR_TYPE TG_C_FF_EXP_DAT_0 = 0x310600;
        constexpr   XDB::REG_MASK_TYPE TG_C_FF_EXP_DAT_0_TG_C_FF_EXP_DAT = 0xff;
        constexpr   int TG_C_FF_EXP_DAT_0_TG_C_FF_EXP_DAT_OFFSET = 0;
        constexpr   int TG_C_FF_EXP_DAT_0_TG_C_FF_EXP_DAT_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_D_FF_EXP_DAT_0
        constexpr  XDB::REG_ADDR_TYPE TG_D_FF_EXP_DAT_0 = 0x310700;
        constexpr   XDB::REG_MASK_TYPE TG_D_FF_EXP_DAT_0_TG_D_FF_EXP_DAT = 0xff;
        constexpr   int TG_D_FF_EXP_DAT_0_TG_D_FF_EXP_DAT_OFFSET = 0;
        constexpr   int TG_D_FF_EXP_DAT_0_TG_D_FF_EXP_DAT_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_A_FF_DRV_VRN_0
        constexpr  XDB::REG_ADDR_TYPE TG_A_FF_DRV_VRN_0 = 0x314000;
        constexpr   XDB::REG_MASK_TYPE TG_A_FF_DRV_VRN_0_TG_A_FF_DRV_VRN = 0xff;
        constexpr   int TG_A_FF_DRV_VRN_0_TG_A_FF_DRV_VRN_OFFSET = 0;
        constexpr   int TG_A_FF_DRV_VRN_0_TG_A_FF_DRV_VRN_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_B_FF_DRV_VRN_0
        constexpr  XDB::REG_ADDR_TYPE TG_B_FF_DRV_VRN_0 = 0x314080;
        constexpr   XDB::REG_MASK_TYPE TG_B_FF_DRV_VRN_0_TG_B_FF_DRV_VRN = 0xff;
        constexpr   int TG_B_FF_DRV_VRN_0_TG_B_FF_DRV_VRN_OFFSET = 0;
        constexpr   int TG_B_FF_DRV_VRN_0_TG_B_FF_DRV_VRN_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_C_FF_DRV_VRN_0
        constexpr  XDB::REG_ADDR_TYPE TG_C_FF_DRV_VRN_0 = 0x314100;
        constexpr   XDB::REG_MASK_TYPE TG_C_FF_DRV_VRN_0_TG_C_FF_DRV_VRN = 0xff;
        constexpr   int TG_C_FF_DRV_VRN_0_TG_C_FF_DRV_VRN_OFFSET = 0;
        constexpr   int TG_C_FF_DRV_VRN_0_TG_C_FF_DRV_VRN_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_D_FF_DRV_VRN_0
        constexpr  XDB::REG_ADDR_TYPE TG_D_FF_DRV_VRN_0 = 0x314180;
        constexpr   XDB::REG_MASK_TYPE TG_D_FF_DRV_VRN_0_TG_D_FF_DRV_VRN = 0xff;
        constexpr   int TG_D_FF_DRV_VRN_0_TG_D_FF_DRV_VRN_OFFSET = 0;
        constexpr   int TG_D_FF_DRV_VRN_0_TG_D_FF_DRV_VRN_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_A_FF_EXP_VRN_0
        constexpr  XDB::REG_ADDR_TYPE TG_A_FF_EXP_VRN_0 = 0x314200;
        constexpr   XDB::REG_MASK_TYPE TG_A_FF_EXP_VRN_0_TG_A_FF_EXP_VRN = 0xff;
        constexpr   int TG_A_FF_EXP_VRN_0_TG_A_FF_EXP_VRN_OFFSET = 0;
        constexpr   int TG_A_FF_EXP_VRN_0_TG_A_FF_EXP_VRN_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_B_FF_EXP_VRN_0
        constexpr  XDB::REG_ADDR_TYPE TG_B_FF_EXP_VRN_0 = 0x314280;
        constexpr   XDB::REG_MASK_TYPE TG_B_FF_EXP_VRN_0_TG_B_FF_EXP_VRN = 0xff;
        constexpr   int TG_B_FF_EXP_VRN_0_TG_B_FF_EXP_VRN_OFFSET = 0;
        constexpr   int TG_B_FF_EXP_VRN_0_TG_B_FF_EXP_VRN_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_C_FF_EXP_VRN_0
        constexpr  XDB::REG_ADDR_TYPE TG_C_FF_EXP_VRN_0 = 0x314300;
        constexpr   XDB::REG_MASK_TYPE TG_C_FF_EXP_VRN_0_TG_C_FF_EXP_VRN = 0xff;
        constexpr   int TG_C_FF_EXP_VRN_0_TG_C_FF_EXP_VRN_OFFSET = 0;
        constexpr   int TG_C_FF_EXP_VRN_0_TG_C_FF_EXP_VRN_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_D_FF_EXP_VRN_0
        constexpr  XDB::REG_ADDR_TYPE TG_D_FF_EXP_VRN_0 = 0x314380;
        constexpr   XDB::REG_MASK_TYPE TG_D_FF_EXP_VRN_0_TG_D_FF_EXP_VRN = 0xff;
        constexpr   int TG_D_FF_EXP_VRN_0_TG_D_FF_EXP_VRN_OFFSET = 0;
        constexpr   int TG_D_FF_EXP_VRN_0_TG_D_FF_EXP_VRN_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_A_FF_STB_0
        constexpr  XDB::REG_ADDR_TYPE TG_A_FF_STB_0 = 0x314400;
        constexpr   XDB::REG_MASK_TYPE TG_A_FF_STB_0_TG_A_FF_STB = 0x3f;
        constexpr   int TG_A_FF_STB_0_TG_A_FF_STB_OFFSET = 0;
        constexpr   int TG_A_FF_STB_0_TG_A_FF_STB_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_B_FF_STB_0
        constexpr  XDB::REG_ADDR_TYPE TG_B_FF_STB_0 = 0x314480;
        constexpr   XDB::REG_MASK_TYPE TG_B_FF_STB_0_TG_B_FF_STB = 0x3f;
        constexpr   int TG_B_FF_STB_0_TG_B_FF_STB_OFFSET = 0;
        constexpr   int TG_B_FF_STB_0_TG_B_FF_STB_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_C_FF_STB_0
        constexpr  XDB::REG_ADDR_TYPE TG_C_FF_STB_0 = 0x314500;
        constexpr   XDB::REG_MASK_TYPE TG_C_FF_STB_0_TG_C_FF_STB = 0x3f;
        constexpr   int TG_C_FF_STB_0_TG_C_FF_STB_OFFSET = 0;
        constexpr   int TG_C_FF_STB_0_TG_C_FF_STB_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_D_FF_STB_0
        constexpr  XDB::REG_ADDR_TYPE TG_D_FF_STB_0 = 0x314580;
        constexpr   XDB::REG_MASK_TYPE TG_D_FF_STB_0_TG_D_FF_STB = 0x3f;
        constexpr   int TG_D_FF_STB_0_TG_D_FF_STB_OFFSET = 0;
        constexpr   int TG_D_FF_STB_0_TG_D_FF_STB_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_FAIL_MX_PF_0
        constexpr  XDB::REG_ADDR_TYPE TG_FAIL_MX_PF_0 = 0x3000fc;
        constexpr   XDB::REG_MASK_TYPE TG_FAIL_MX_PF_0_TG_FAIL_MX_PF = 0xf;
        constexpr   int TG_FAIL_MX_PF_0_TG_FAIL_MX_PF_OFFSET = 0;
        constexpr   int TG_FAIL_MX_PF_0_TG_FAIL_MX_PF_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_SW_CLK_SRC_0
        constexpr  XDB::REG_ADDR_TYPE TG_SW_CLK_SRC_0 = 0x30010c;
        constexpr   XDB::REG_MASK_TYPE TG_SW_CLK_SRC_0_TG_SW_CLK_SRC = 0x1;
        constexpr   int TG_SW_CLK_SRC_0_TG_SW_CLK_SRC_OFFSET = 0;
        constexpr   int TG_SW_CLK_SRC_0_TG_SW_CLK_SRC_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_CLK10_2P5_CAL_MOD_0
        constexpr  XDB::REG_ADDR_TYPE TG_CLK10_2P5_CAL_MOD_0 = 0x3000e0;
        constexpr   XDB::REG_MASK_TYPE TG_CLK10_2P5_CAL_MOD_0_TG_CLK10_2P5_CAL_MOD = 0x1;
        constexpr   int TG_CLK10_2P5_CAL_MOD_0_TG_CLK10_2P5_CAL_MOD_OFFSET = 0;
        constexpr   int TG_CLK10_2P5_CAL_MOD_0_TG_CLK10_2P5_CAL_MOD_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_FMT_FAIL_MOD_0
        constexpr  XDB::REG_ADDR_TYPE TG_FMT_FAIL_MOD_0 = 0x3000e4;
        constexpr   XDB::REG_MASK_TYPE TG_FMT_FAIL_MOD_0_TG_A_FAIL_MOD = 0x3;
        constexpr   int TG_FMT_FAIL_MOD_0_TG_A_FAIL_MOD_OFFSET = 0;
        constexpr   int TG_FMT_FAIL_MOD_0_TG_A_FAIL_MOD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_FMT_FAIL_MOD_0_TG_B_FAIL_MOD = 0xc;
        constexpr   int TG_FMT_FAIL_MOD_0_TG_B_FAIL_MOD_OFFSET = 2;
        constexpr   int TG_FMT_FAIL_MOD_0_TG_B_FAIL_MOD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_FMT_FAIL_MOD_0_TG_C_FAIL_MOD = 0x30;
        constexpr   int TG_FMT_FAIL_MOD_0_TG_C_FAIL_MOD_OFFSET = 4;
        constexpr   int TG_FMT_FAIL_MOD_0_TG_C_FAIL_MOD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_FMT_FAIL_MOD_0_TG_D_FAIL_MOD = 0xc0;
        constexpr   int TG_FMT_FAIL_MOD_0_TG_D_FAIL_MOD_OFFSET = 6;
        constexpr   int TG_FMT_FAIL_MOD_0_TG_D_FAIL_MOD_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_CLK10_2P5_CAL_VAL_0
        constexpr  XDB::REG_ADDR_TYPE TG_CLK10_2P5_CAL_VAL_0 = 0x3000f8;
        constexpr   XDB::REG_MASK_TYPE TG_CLK10_2P5_CAL_VAL_0_TG_CLK10_2P5_CAL_VAL = 0xfffff;
        constexpr   int TG_CLK10_2P5_CAL_VAL_0_TG_CLK10_2P5_CAL_VAL_OFFSET = 0;
        constexpr   int TG_CLK10_2P5_CAL_VAL_0_TG_CLK10_2P5_CAL_VAL_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_CLK10_2P5_CAL_RDBK_0
        constexpr  XDB::REG_ADDR_TYPE TG_CLK10_2P5_CAL_RDBK_0 = 0x31c010;
        constexpr   XDB::REG_MASK_TYPE TG_CLK10_2P5_CAL_RDBK_0_TG_CLK10_2P5_CAL_RDBK = 0x1;
        constexpr   int TG_CLK10_2P5_CAL_RDBK_0_TG_CLK10_2P5_CAL_RDBK_OFFSET = 0;
        constexpr   int TG_CLK10_2P5_CAL_RDBK_0_TG_CLK10_2P5_CAL_RDBK_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_CLK10_2P5_CAL_CNTR_0
        constexpr  XDB::REG_ADDR_TYPE TG_CLK10_2P5_CAL_CNTR_0 = 0x3000f4;
        constexpr   XDB::REG_MASK_TYPE TG_CLK10_2P5_CAL_CNTR_0_TG_CLK10_2P5_CAL_CNTR = 0xff;
        constexpr   int TG_CLK10_2P5_CAL_CNTR_0_TG_CLK10_2P5_CAL_CNTR_OFFSET = 0;
        constexpr   int TG_CLK10_2P5_CAL_CNTR_0_TG_CLK10_2P5_CAL_CNTR_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_EVEN_ODD_CH_MX_MOD_0
        constexpr  XDB::REG_ADDR_TYPE TG_EVEN_ODD_CH_MX_MOD_0 = 0x3000f0;
        constexpr   XDB::REG_MASK_TYPE TG_EVEN_ODD_CH_MX_MOD_0_TG_DRV_MX_IN_EN = 0x1;
        constexpr   int TG_EVEN_ODD_CH_MX_MOD_0_TG_DRV_MX_IN_EN_OFFSET = 0;
        constexpr   int TG_EVEN_ODD_CH_MX_MOD_0_TG_DRV_MX_IN_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_EVEN_ODD_CH_MX_MOD_0_TG_DRV_MX_OUT_EN = 0x2;
        constexpr   int TG_EVEN_ODD_CH_MX_MOD_0_TG_DRV_MX_OUT_EN_OFFSET = 1;
        constexpr   int TG_EVEN_ODD_CH_MX_MOD_0_TG_DRV_MX_OUT_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_EVEN_ODD_CH_MX_MOD_0_TG_EXP_MX_IN_EN = 0x4;
        constexpr   int TG_EVEN_ODD_CH_MX_MOD_0_TG_EXP_MX_IN_EN_OFFSET = 2;
        constexpr   int TG_EVEN_ODD_CH_MX_MOD_0_TG_EXP_MX_IN_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_EVEN_ODD_CH_MX_MOD_0_TG_EXP_MX_OUT_EN = 0x8;
        constexpr   int TG_EVEN_ODD_CH_MX_MOD_0_TG_EXP_MX_OUT_EN_OFFSET = 3;
        constexpr   int TG_EVEN_ODD_CH_MX_MOD_0_TG_EXP_MX_OUT_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_EVEN_ODD_CH_MX_MOD_0_TG_DRV_TO_PAD_DIS = 0x10;
        constexpr   int TG_EVEN_ODD_CH_MX_MOD_0_TG_DRV_TO_PAD_DIS_OFFSET = 4;
        constexpr   int TG_EVEN_ODD_CH_MX_MOD_0_TG_DRV_TO_PAD_DIS_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::PG_MD_DDUT_0
        constexpr  XDB::REG_ADDR_TYPE PG_MD_DDUT_0 = 0x380000;
        constexpr   XDB::REG_MASK_TYPE PG_MD_DDUT_0_PG_MD_DDUT = 0xff;
        constexpr   int PG_MD_DDUT_0_PG_MD_DDUT_OFFSET = 0;
        constexpr   int PG_MD_DDUT_0_PG_MD_DDUT_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::PG_BLK_CNTR_SEL1_0
        constexpr  XDB::REG_ADDR_TYPE PG_BLK_CNTR_SEL1_0 = 0x31c00c;
        constexpr   XDB::REG_MASK_TYPE PG_BLK_CNTR_SEL1_0_PG_BLK_CNTR_SEL1 = 0x1f;
        constexpr   int PG_BLK_CNTR_SEL1_0_PG_BLK_CNTR_SEL1_OFFSET = 0;
        constexpr   int PG_BLK_CNTR_SEL1_0_PG_BLK_CNTR_SEL1_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::PG_BLK_FAIL_CFG0_0
        constexpr  XDB::REG_ADDR_TYPE PG_BLK_FAIL_CFG0_0 = 0x31c024;
        constexpr   XDB::REG_MASK_TYPE PG_BLK_FAIL_CFG0_0_PG_BLK_FAIL_CFG0 = 0xf;
        constexpr   int PG_BLK_FAIL_CFG0_0_PG_BLK_FAIL_CFG0_OFFSET = 0;
        constexpr   int PG_BLK_FAIL_CFG0_0_PG_BLK_FAIL_CFG0_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::PG_BLK_FAIL_CFG1_0
        constexpr  XDB::REG_ADDR_TYPE PG_BLK_FAIL_CFG1_0 = 0x31c028;
        constexpr   XDB::REG_MASK_TYPE PG_BLK_FAIL_CFG1_0_PG_BLK_FAIL_CFG1 = 0xf;
        constexpr   int PG_BLK_FAIL_CFG1_0_PG_BLK_FAIL_CFG1_OFFSET = 0;
        constexpr   int PG_BLK_FAIL_CFG1_0_PG_BLK_FAIL_CFG1_RESET = 0x0;
      // End Module OMNIH
      // Begin Module OMNIH
        // Definitions for OMNIH_OMNIH::TG_DBG_LO_CMPR_1
        constexpr  XDB::REG_ADDR_TYPE TG_DBG_LO_CMPR_1 = 0x71c000;
        constexpr   XDB::REG_MASK_TYPE TG_DBG_LO_CMPR_1_TG_DBG_LO_CMPR_MX = 0x7;
        constexpr   int TG_DBG_LO_CMPR_1_TG_DBG_LO_CMPR_MX_OFFSET = 0;
        constexpr   int TG_DBG_LO_CMPR_1_TG_DBG_LO_CMPR_MX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_DBG_LO_CMPR_1_TG_DBG_LO_CMPR_EN = 0x8;
        constexpr   int TG_DBG_LO_CMPR_1_TG_DBG_LO_CMPR_EN_OFFSET = 3;
        constexpr   int TG_DBG_LO_CMPR_1_TG_DBG_LO_CMPR_EN_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_DBG_HI_CMPR_1
        constexpr  XDB::REG_ADDR_TYPE TG_DBG_HI_CMPR_1 = 0x71c004;
        constexpr   XDB::REG_MASK_TYPE TG_DBG_HI_CMPR_1_TG_DBG_HI_CMPR_MX = 0x7;
        constexpr   int TG_DBG_HI_CMPR_1_TG_DBG_HI_CMPR_MX_OFFSET = 0;
        constexpr   int TG_DBG_HI_CMPR_1_TG_DBG_HI_CMPR_MX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_DBG_HI_CMPR_1_TG_DBG_HI_CMPR_EN = 0x8;
        constexpr   int TG_DBG_HI_CMPR_1_TG_DBG_HI_CMPR_EN_OFFSET = 3;
        constexpr   int TG_DBG_HI_CMPR_1_TG_DBG_HI_CMPR_EN_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_DBG_SS_DATA_MX_1
        constexpr  XDB::REG_ADDR_TYPE TG_DBG_SS_DATA_MX_1 = 0x71c018;
        constexpr   XDB::REG_MASK_TYPE TG_DBG_SS_DATA_MX_1_TG_DBG_SS_DATA_MX = 0x3ffffff;
        constexpr   int TG_DBG_SS_DATA_MX_1_TG_DBG_SS_DATA_MX_OFFSET = 0;
        constexpr   int TG_DBG_SS_DATA_MX_1_TG_DBG_SS_DATA_MX_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_DBG_SS_DATA_RDBK_1
        constexpr  XDB::REG_ADDR_TYPE TG_DBG_SS_DATA_RDBK_1 = 0x71c01c;
        constexpr   XDB::REG_MASK_TYPE TG_DBG_SS_DATA_RDBK_1_TG_DBG_SS_DATA_RDBK = 0x1fff;
        constexpr   int TG_DBG_SS_DATA_RDBK_1_TG_DBG_SS_DATA_RDBK_OFFSET = 0;
        constexpr   int TG_DBG_SS_DATA_RDBK_1_TG_DBG_SS_DATA_RDBK_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_HST_MOD_1
        constexpr  XDB::REG_ADDR_TYPE TG_HST_MOD_1 = 0x70141c;
        constexpr   XDB::REG_MASK_TYPE TG_HST_MOD_1_TG_A_HST_MOD = 0x1;
        constexpr   int TG_HST_MOD_1_TG_A_HST_MOD_OFFSET = 0;
        constexpr   int TG_HST_MOD_1_TG_A_HST_MOD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_HST_MOD_1_TG_B_HST_MOD = 0x2;
        constexpr   int TG_HST_MOD_1_TG_B_HST_MOD_OFFSET = 1;
        constexpr   int TG_HST_MOD_1_TG_B_HST_MOD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_HST_MOD_1_TG_C_HST_MOD = 0x4;
        constexpr   int TG_HST_MOD_1_TG_C_HST_MOD_OFFSET = 2;
        constexpr   int TG_HST_MOD_1_TG_C_HST_MOD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_HST_MOD_1_TG_D_HST_MOD = 0x8;
        constexpr   int TG_HST_MOD_1_TG_D_HST_MOD_OFFSET = 3;
        constexpr   int TG_HST_MOD_1_TG_D_HST_MOD_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_A_DRV_CAL_1
        constexpr  XDB::REG_ADDR_TYPE TG_A_DRV_CAL_1 = 0x700000;
        constexpr   XDB::REG_MASK_TYPE TG_A_DRV_CAL_1_TG_A_DRV_CAL = 0xff;
        constexpr   int TG_A_DRV_CAL_1_TG_A_DRV_CAL_OFFSET = 0;
        constexpr   int TG_A_DRV_CAL_1_TG_A_DRV_CAL_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_A_EXP_CAL_1
        constexpr  XDB::REG_ADDR_TYPE TG_A_EXP_CAL_1 = 0x700004;
        constexpr   XDB::REG_MASK_TYPE TG_A_EXP_CAL_1_TG_A_EXP_CAL = 0xff;
        constexpr   int TG_A_EXP_CAL_1_TG_A_EXP_CAL_OFFSET = 0;
        constexpr   int TG_A_EXP_CAL_1_TG_A_EXP_CAL_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_B_DRV_CAL_1
        constexpr  XDB::REG_ADDR_TYPE TG_B_DRV_CAL_1 = 0x700008;
        constexpr   XDB::REG_MASK_TYPE TG_B_DRV_CAL_1_TG_B_DRV_CAL = 0xff;
        constexpr   int TG_B_DRV_CAL_1_TG_B_DRV_CAL_OFFSET = 0;
        constexpr   int TG_B_DRV_CAL_1_TG_B_DRV_CAL_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_B_EXP_CAL_1
        constexpr  XDB::REG_ADDR_TYPE TG_B_EXP_CAL_1 = 0x70000c;
        constexpr   XDB::REG_MASK_TYPE TG_B_EXP_CAL_1_TG_B_EXP_CAL = 0xff;
        constexpr   int TG_B_EXP_CAL_1_TG_B_EXP_CAL_OFFSET = 0;
        constexpr   int TG_B_EXP_CAL_1_TG_B_EXP_CAL_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_C_DRV_CAL_1
        constexpr  XDB::REG_ADDR_TYPE TG_C_DRV_CAL_1 = 0x700010;
        constexpr   XDB::REG_MASK_TYPE TG_C_DRV_CAL_1_TG_C_DRV_CAL = 0xff;
        constexpr   int TG_C_DRV_CAL_1_TG_C_DRV_CAL_OFFSET = 0;
        constexpr   int TG_C_DRV_CAL_1_TG_C_DRV_CAL_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_C_EXP_CAL_1
        constexpr  XDB::REG_ADDR_TYPE TG_C_EXP_CAL_1 = 0x700014;
        constexpr   XDB::REG_MASK_TYPE TG_C_EXP_CAL_1_TG_C_EXP_CAL = 0xff;
        constexpr   int TG_C_EXP_CAL_1_TG_C_EXP_CAL_OFFSET = 0;
        constexpr   int TG_C_EXP_CAL_1_TG_C_EXP_CAL_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_D_DRV_CAL_1
        constexpr  XDB::REG_ADDR_TYPE TG_D_DRV_CAL_1 = 0x700018;
        constexpr   XDB::REG_MASK_TYPE TG_D_DRV_CAL_1_TG_D_DRV_CAL = 0xff;
        constexpr   int TG_D_DRV_CAL_1_TG_D_DRV_CAL_OFFSET = 0;
        constexpr   int TG_D_DRV_CAL_1_TG_D_DRV_CAL_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_D_EXP_CAL_1
        constexpr  XDB::REG_ADDR_TYPE TG_D_EXP_CAL_1 = 0x70001c;
        constexpr   XDB::REG_MASK_TYPE TG_D_EXP_CAL_1_TG_D_EXP_CAL = 0xff;
        constexpr   int TG_D_EXP_CAL_1_TG_D_EXP_CAL_OFFSET = 0;
        constexpr   int TG_D_EXP_CAL_1_TG_D_EXP_CAL_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_SPARE0_1
        constexpr  XDB::REG_ADDR_TYPE TG_SPARE0_1 = 0x700020;
        constexpr   XDB::REG_MASK_TYPE TG_SPARE0_1_TG_SPARE0 = 0xff;
        constexpr   int TG_SPARE0_1_TG_SPARE0_OFFSET = 0;
        constexpr   int TG_SPARE0_1_TG_SPARE0_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_SPARE1_1
        constexpr  XDB::REG_ADDR_TYPE TG_SPARE1_1 = 0x700024;
        constexpr   XDB::REG_MASK_TYPE TG_SPARE1_1_TG_SPARE1 = 0xff;
        constexpr   int TG_SPARE1_1_TG_SPARE1_OFFSET = 0;
        constexpr   int TG_SPARE1_1_TG_SPARE1_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_SPARE2_1
        constexpr  XDB::REG_ADDR_TYPE TG_SPARE2_1 = 0x700028;
        constexpr   XDB::REG_MASK_TYPE TG_SPARE2_1_TG_SPARE2 = 0xff;
        constexpr   int TG_SPARE2_1_TG_SPARE2_OFFSET = 0;
        constexpr   int TG_SPARE2_1_TG_SPARE2_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_SPARE3_1
        constexpr  XDB::REG_ADDR_TYPE TG_SPARE3_1 = 0x70002c;
        constexpr   XDB::REG_MASK_TYPE TG_SPARE3_1_TG_SPARE3 = 0xff;
        constexpr   int TG_SPARE3_1_TG_SPARE3_OFFSET = 0;
        constexpr   int TG_SPARE3_1_TG_SPARE3_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_SPARE4_1
        constexpr  XDB::REG_ADDR_TYPE TG_SPARE4_1 = 0x700030;
        constexpr   XDB::REG_MASK_TYPE TG_SPARE4_1_TG_SPARE4 = 0xff;
        constexpr   int TG_SPARE4_1_TG_SPARE4_OFFSET = 0;
        constexpr   int TG_SPARE4_1_TG_SPARE4_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_SPARE5_1
        constexpr  XDB::REG_ADDR_TYPE TG_SPARE5_1 = 0x700034;
        constexpr   XDB::REG_MASK_TYPE TG_SPARE5_1_TG_SPARE5 = 0xff;
        constexpr   int TG_SPARE5_1_TG_SPARE5_OFFSET = 0;
        constexpr   int TG_SPARE5_1_TG_SPARE5_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_SPARE6_1
        constexpr  XDB::REG_ADDR_TYPE TG_SPARE6_1 = 0x700038;
        constexpr   XDB::REG_MASK_TYPE TG_SPARE6_1_TG_SPARE6 = 0xff;
        constexpr   int TG_SPARE6_1_TG_SPARE6_OFFSET = 0;
        constexpr   int TG_SPARE6_1_TG_SPARE6_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_SPARE7_1
        constexpr  XDB::REG_ADDR_TYPE TG_SPARE7_1 = 0x70003c;
        constexpr   XDB::REG_MASK_TYPE TG_SPARE7_1_TG_SPARE7 = 0xff;
        constexpr   int TG_SPARE7_1_TG_SPARE7_OFFSET = 0;
        constexpr   int TG_SPARE7_1_TG_SPARE7_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_FMT_DRV_DD_1
        constexpr  XDB::REG_ADDR_TYPE TG_FMT_DRV_DD_1 = 0x700048;
        constexpr   XDB::REG_MASK_TYPE TG_FMT_DRV_DD_1_TG_FMT_DRV_DD = 0x1;
        constexpr   int TG_FMT_DRV_DD_1_TG_FMT_DRV_DD_OFFSET = 0;
        constexpr   int TG_FMT_DRV_DD_1_TG_FMT_DRV_DD_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_FMT_DRV_HIZ_1
        constexpr  XDB::REG_ADDR_TYPE TG_FMT_DRV_HIZ_1 = 0x70004c;
        constexpr   XDB::REG_MASK_TYPE TG_FMT_DRV_HIZ_1_TG_FMT_DRV_HIZ = 0x1;
        constexpr   int TG_FMT_DRV_HIZ_1_TG_FMT_DRV_HIZ_OFFSET = 0;
        constexpr   int TG_FMT_DRV_HIZ_1_TG_FMT_DRV_HIZ_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_FMT_DRV_MISC_1
        constexpr  XDB::REG_ADDR_TYPE TG_FMT_DRV_MISC_1 = 0x700050;
        constexpr   XDB::REG_MASK_TYPE TG_FMT_DRV_MISC_1_TG_FMT_DRV_MISC = 0x1;
        constexpr   int TG_FMT_DRV_MISC_1_TG_FMT_DRV_MISC_OFFSET = 0;
        constexpr   int TG_FMT_DRV_MISC_1_TG_FMT_DRV_MISC_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_FMT_EXP_HIZ_1
        constexpr  XDB::REG_ADDR_TYPE TG_FMT_EXP_HIZ_1 = 0x700054;
        constexpr   XDB::REG_MASK_TYPE TG_FMT_EXP_HIZ_1_TG_FMT_EXP_HIZ = 0x1;
        constexpr   int TG_FMT_EXP_HIZ_1_TG_FMT_EXP_HIZ_OFFSET = 0;
        constexpr   int TG_FMT_EXP_HIZ_1_TG_FMT_EXP_HIZ_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_FMT_EXP_WIND_1
        constexpr  XDB::REG_ADDR_TYPE TG_FMT_EXP_WIND_1 = 0x700058;
        constexpr   XDB::REG_MASK_TYPE TG_FMT_EXP_WIND_1_TG_FMT_WIND_HI_COMP = 0x3;
        constexpr   int TG_FMT_EXP_WIND_1_TG_FMT_WIND_HI_COMP_OFFSET = 0;
        constexpr   int TG_FMT_EXP_WIND_1_TG_FMT_WIND_HI_COMP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_FMT_EXP_WIND_1_TG_FMT_WIND_LO_COMP = 0xc;
        constexpr   int TG_FMT_EXP_WIND_1_TG_FMT_WIND_LO_COMP_OFFSET = 2;
        constexpr   int TG_FMT_EXP_WIND_1_TG_FMT_WIND_LO_COMP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_FMT_EXP_WIND_1_TG_FMT_WIND_OPEN = 0x10;
        constexpr   int TG_FMT_EXP_WIND_1_TG_FMT_WIND_OPEN_OFFSET = 4;
        constexpr   int TG_FMT_EXP_WIND_1_TG_FMT_WIND_OPEN_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_FMT_RST_EN_1
        constexpr  XDB::REG_ADDR_TYPE TG_FMT_RST_EN_1 = 0x70005c;
        constexpr   XDB::REG_MASK_TYPE TG_FMT_RST_EN_1_TG_FMT_RST_DD = 0x1;
        constexpr   int TG_FMT_RST_EN_1_TG_FMT_RST_DD_OFFSET = 0;
        constexpr   int TG_FMT_RST_EN_1_TG_FMT_RST_DD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_FMT_RST_EN_1_TG_FMT_RST_HIZ_DRV = 0x2;
        constexpr   int TG_FMT_RST_EN_1_TG_FMT_RST_HIZ_DRV_OFFSET = 1;
        constexpr   int TG_FMT_RST_EN_1_TG_FMT_RST_HIZ_DRV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_FMT_RST_EN_1_TG_FMT_RST_MISC = 0x4;
        constexpr   int TG_FMT_RST_EN_1_TG_FMT_RST_MISC_OFFSET = 2;
        constexpr   int TG_FMT_RST_EN_1_TG_FMT_RST_MISC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_FMT_RST_EN_1_TG_FMT_RST_HIZ_EXP = 0x8;
        constexpr   int TG_FMT_RST_EN_1_TG_FMT_RST_HIZ_EXP_OFFSET = 3;
        constexpr   int TG_FMT_RST_EN_1_TG_FMT_RST_HIZ_EXP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_FMT_RST_EN_1_TG_FMT_RST_WIND = 0x10;
        constexpr   int TG_FMT_RST_EN_1_TG_FMT_RST_WIND_OFFSET = 4;
        constexpr   int TG_FMT_RST_EN_1_TG_FMT_RST_WIND_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_FMT_HIZ_MOD_1
        constexpr  XDB::REG_ADDR_TYPE TG_FMT_HIZ_MOD_1 = 0x700060;
        constexpr   XDB::REG_MASK_TYPE TG_FMT_HIZ_MOD_1_TG_FMT_HIZ_MOD = 0x1;
        constexpr   int TG_FMT_HIZ_MOD_1_TG_FMT_HIZ_MOD_OFFSET = 0;
        constexpr   int TG_FMT_HIZ_MOD_1_TG_FMT_HIZ_MOD_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_A_FP_STB_RD_1
        constexpr  XDB::REG_ADDR_TYPE TG_A_FP_STB_RD_1 = 0x700064;
        constexpr   XDB::REG_MASK_TYPE TG_A_FP_STB_RD_1_TG_A_FP_LO_COMP_DAT = 0x1;
        constexpr   int TG_A_FP_STB_RD_1_TG_A_FP_LO_COMP_DAT_OFFSET = 0;
        constexpr   int TG_A_FP_STB_RD_1_TG_A_FP_LO_COMP_DAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_A_FP_STB_RD_1_TG_A_FP_HI_COMP_DAT = 0x2;
        constexpr   int TG_A_FP_STB_RD_1_TG_A_FP_HI_COMP_DAT_OFFSET = 1;
        constexpr   int TG_A_FP_STB_RD_1_TG_A_FP_HI_COMP_DAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_A_FP_STB_RD_1_TG_A_FP_LO_COMP_EXP = 0x4;
        constexpr   int TG_A_FP_STB_RD_1_TG_A_FP_LO_COMP_EXP_OFFSET = 2;
        constexpr   int TG_A_FP_STB_RD_1_TG_A_FP_LO_COMP_EXP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_A_FP_STB_RD_1_TG_A_FP_HI_COMP_EXP = 0x8;
        constexpr   int TG_A_FP_STB_RD_1_TG_A_FP_HI_COMP_EXP_OFFSET = 3;
        constexpr   int TG_A_FP_STB_RD_1_TG_A_FP_HI_COMP_EXP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_A_FP_STB_RD_1_TG_A_FP_LO_COMP_GLIT = 0x10;
        constexpr   int TG_A_FP_STB_RD_1_TG_A_FP_LO_COMP_GLIT_OFFSET = 4;
        constexpr   int TG_A_FP_STB_RD_1_TG_A_FP_LO_COMP_GLIT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_A_FP_STB_RD_1_TG_A_FP_HI_COMP_GLIT = 0x20;
        constexpr   int TG_A_FP_STB_RD_1_TG_A_FP_HI_COMP_GLIT_OFFSET = 5;
        constexpr   int TG_A_FP_STB_RD_1_TG_A_FP_HI_COMP_GLIT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_A_FP_STB_RD_1_TG_A_FP_IGNF = 0x40;
        constexpr   int TG_A_FP_STB_RD_1_TG_A_FP_IGNF_OFFSET = 6;
        constexpr   int TG_A_FP_STB_RD_1_TG_A_FP_IGNF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_A_FP_STB_RD_1_TG_A_FP_FRC_FAIL = 0x80;
        constexpr   int TG_A_FP_STB_RD_1_TG_A_FP_FRC_FAIL_OFFSET = 7;
        constexpr   int TG_A_FP_STB_RD_1_TG_A_FP_FRC_FAIL_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_B_FP_STB_RD_1
        constexpr  XDB::REG_ADDR_TYPE TG_B_FP_STB_RD_1 = 0x700068;
        constexpr   XDB::REG_MASK_TYPE TG_B_FP_STB_RD_1_TG_B_FP_LO_COMP_DAT = 0x1;
        constexpr   int TG_B_FP_STB_RD_1_TG_B_FP_LO_COMP_DAT_OFFSET = 0;
        constexpr   int TG_B_FP_STB_RD_1_TG_B_FP_LO_COMP_DAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_B_FP_STB_RD_1_TG_B_FP_HI_COMP_DAT = 0x2;
        constexpr   int TG_B_FP_STB_RD_1_TG_B_FP_HI_COMP_DAT_OFFSET = 1;
        constexpr   int TG_B_FP_STB_RD_1_TG_B_FP_HI_COMP_DAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_B_FP_STB_RD_1_TG_B_FP_LO_COMP_EXP = 0x4;
        constexpr   int TG_B_FP_STB_RD_1_TG_B_FP_LO_COMP_EXP_OFFSET = 2;
        constexpr   int TG_B_FP_STB_RD_1_TG_B_FP_LO_COMP_EXP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_B_FP_STB_RD_1_TG_B_FP_HI_COMP_EXP = 0x8;
        constexpr   int TG_B_FP_STB_RD_1_TG_B_FP_HI_COMP_EXP_OFFSET = 3;
        constexpr   int TG_B_FP_STB_RD_1_TG_B_FP_HI_COMP_EXP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_B_FP_STB_RD_1_TG_B_FP_LO_COMP_GLIT = 0x10;
        constexpr   int TG_B_FP_STB_RD_1_TG_B_FP_LO_COMP_GLIT_OFFSET = 4;
        constexpr   int TG_B_FP_STB_RD_1_TG_B_FP_LO_COMP_GLIT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_B_FP_STB_RD_1_TG_B_FP_HI_COMP_GLIT = 0x20;
        constexpr   int TG_B_FP_STB_RD_1_TG_B_FP_HI_COMP_GLIT_OFFSET = 5;
        constexpr   int TG_B_FP_STB_RD_1_TG_B_FP_HI_COMP_GLIT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_B_FP_STB_RD_1_TG_B_FP_IGNF = 0x40;
        constexpr   int TG_B_FP_STB_RD_1_TG_B_FP_IGNF_OFFSET = 6;
        constexpr   int TG_B_FP_STB_RD_1_TG_B_FP_IGNF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_B_FP_STB_RD_1_TG_B_FP_FRC_FAIL = 0x80;
        constexpr   int TG_B_FP_STB_RD_1_TG_B_FP_FRC_FAIL_OFFSET = 7;
        constexpr   int TG_B_FP_STB_RD_1_TG_B_FP_FRC_FAIL_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_C_FP_STB_RD_1
        constexpr  XDB::REG_ADDR_TYPE TG_C_FP_STB_RD_1 = 0x70006c;
        constexpr   XDB::REG_MASK_TYPE TG_C_FP_STB_RD_1_TG_C_FP_LO_COMP_DAT = 0x1;
        constexpr   int TG_C_FP_STB_RD_1_TG_C_FP_LO_COMP_DAT_OFFSET = 0;
        constexpr   int TG_C_FP_STB_RD_1_TG_C_FP_LO_COMP_DAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_C_FP_STB_RD_1_TG_C_FP_HI_COMP_DAT = 0x2;
        constexpr   int TG_C_FP_STB_RD_1_TG_C_FP_HI_COMP_DAT_OFFSET = 1;
        constexpr   int TG_C_FP_STB_RD_1_TG_C_FP_HI_COMP_DAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_C_FP_STB_RD_1_TG_C_FP_LO_COMP_EXP = 0x4;
        constexpr   int TG_C_FP_STB_RD_1_TG_C_FP_LO_COMP_EXP_OFFSET = 2;
        constexpr   int TG_C_FP_STB_RD_1_TG_C_FP_LO_COMP_EXP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_C_FP_STB_RD_1_TG_C_FP_HI_COMP_EXP = 0x8;
        constexpr   int TG_C_FP_STB_RD_1_TG_C_FP_HI_COMP_EXP_OFFSET = 3;
        constexpr   int TG_C_FP_STB_RD_1_TG_C_FP_HI_COMP_EXP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_C_FP_STB_RD_1_TG_C_FP_LO_COMP_GLIT = 0x10;
        constexpr   int TG_C_FP_STB_RD_1_TG_C_FP_LO_COMP_GLIT_OFFSET = 4;
        constexpr   int TG_C_FP_STB_RD_1_TG_C_FP_LO_COMP_GLIT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_C_FP_STB_RD_1_TG_C_FP_HI_COMP_GLIT = 0x20;
        constexpr   int TG_C_FP_STB_RD_1_TG_C_FP_HI_COMP_GLIT_OFFSET = 5;
        constexpr   int TG_C_FP_STB_RD_1_TG_C_FP_HI_COMP_GLIT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_C_FP_STB_RD_1_TG_C_FP_IGNF = 0x40;
        constexpr   int TG_C_FP_STB_RD_1_TG_C_FP_IGNF_OFFSET = 6;
        constexpr   int TG_C_FP_STB_RD_1_TG_C_FP_IGNF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_C_FP_STB_RD_1_TG_C_FP_FRC_FAIL = 0x80;
        constexpr   int TG_C_FP_STB_RD_1_TG_C_FP_FRC_FAIL_OFFSET = 7;
        constexpr   int TG_C_FP_STB_RD_1_TG_C_FP_FRC_FAIL_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_D_FP_STB_RD_1
        constexpr  XDB::REG_ADDR_TYPE TG_D_FP_STB_RD_1 = 0x700070;
        constexpr   XDB::REG_MASK_TYPE TG_D_FP_STB_RD_1_TG_D_FP_LO_COMP_DAT = 0x1;
        constexpr   int TG_D_FP_STB_RD_1_TG_D_FP_LO_COMP_DAT_OFFSET = 0;
        constexpr   int TG_D_FP_STB_RD_1_TG_D_FP_LO_COMP_DAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_D_FP_STB_RD_1_TG_D_FP_HI_COMP_DAT = 0x2;
        constexpr   int TG_D_FP_STB_RD_1_TG_D_FP_HI_COMP_DAT_OFFSET = 1;
        constexpr   int TG_D_FP_STB_RD_1_TG_D_FP_HI_COMP_DAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_D_FP_STB_RD_1_TG_D_FP_LO_COMP_EXP = 0x4;
        constexpr   int TG_D_FP_STB_RD_1_TG_D_FP_LO_COMP_EXP_OFFSET = 2;
        constexpr   int TG_D_FP_STB_RD_1_TG_D_FP_LO_COMP_EXP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_D_FP_STB_RD_1_TG_D_FP_HI_COMP_EXP = 0x8;
        constexpr   int TG_D_FP_STB_RD_1_TG_D_FP_HI_COMP_EXP_OFFSET = 3;
        constexpr   int TG_D_FP_STB_RD_1_TG_D_FP_HI_COMP_EXP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_D_FP_STB_RD_1_TG_D_FP_LO_COMP_GLIT = 0x10;
        constexpr   int TG_D_FP_STB_RD_1_TG_D_FP_LO_COMP_GLIT_OFFSET = 4;
        constexpr   int TG_D_FP_STB_RD_1_TG_D_FP_LO_COMP_GLIT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_D_FP_STB_RD_1_TG_D_FP_HI_COMP_GLIT = 0x20;
        constexpr   int TG_D_FP_STB_RD_1_TG_D_FP_HI_COMP_GLIT_OFFSET = 5;
        constexpr   int TG_D_FP_STB_RD_1_TG_D_FP_HI_COMP_GLIT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_D_FP_STB_RD_1_TG_D_FP_IGNF = 0x40;
        constexpr   int TG_D_FP_STB_RD_1_TG_D_FP_IGNF_OFFSET = 6;
        constexpr   int TG_D_FP_STB_RD_1_TG_D_FP_IGNF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_D_FP_STB_RD_1_TG_D_FP_FRC_FAIL = 0x80;
        constexpr   int TG_D_FP_STB_RD_1_TG_D_FP_FRC_FAIL_OFFSET = 7;
        constexpr   int TG_D_FP_STB_RD_1_TG_D_FP_FRC_FAIL_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_HST_ADD_1
        constexpr  XDB::REG_ADDR_TYPE TG_HST_ADD_1 = 0x700074;
        constexpr   XDB::REG_MASK_TYPE TG_HST_ADD_1_TG_HST_ADD = 0x3f;
        constexpr   int TG_HST_ADD_1_TG_HST_ADD_OFFSET = 0;
        constexpr   int TG_HST_ADD_1_TG_HST_ADD_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_FP_FC_A_1
        constexpr  XDB::REG_ADDR_TYPE TG_FP_FC_A_1 = 0x70007c;
        constexpr   XDB::REG_MASK_TYPE TG_FP_FC_A_1_TG_FC_A = 0xffff;
        constexpr   int TG_FP_FC_A_1_TG_FC_A_OFFSET = 0;
        constexpr   int TG_FP_FC_A_1_TG_FC_A_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_FP_FC_A_1_TG_FC_A_OVER = 0x10000;
        constexpr   int TG_FP_FC_A_1_TG_FC_A_OVER_OFFSET = 16;
        constexpr   int TG_FP_FC_A_1_TG_FC_A_OVER_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_FP_FC_B_1
        constexpr  XDB::REG_ADDR_TYPE TG_FP_FC_B_1 = 0x700080;
        constexpr   XDB::REG_MASK_TYPE TG_FP_FC_B_1_TG_FC_B = 0xffff;
        constexpr   int TG_FP_FC_B_1_TG_FC_B_OFFSET = 0;
        constexpr   int TG_FP_FC_B_1_TG_FC_B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_FP_FC_B_1_TG_FC_B_OVER = 0x10000;
        constexpr   int TG_FP_FC_B_1_TG_FC_B_OVER_OFFSET = 16;
        constexpr   int TG_FP_FC_B_1_TG_FC_B_OVER_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_FP_LF_SHFT_1
        constexpr  XDB::REG_ADDR_TYPE TG_FP_LF_SHFT_1 = 0x700098;
        constexpr   XDB::REG_MASK_TYPE TG_FP_LF_SHFT_1_TG_FP_LF_SHFT = 0xffff;
        constexpr   int TG_FP_LF_SHFT_1_TG_FP_LF_SHFT_OFFSET = 0;
        constexpr   int TG_FP_LF_SHFT_1_TG_FP_LF_SHFT_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_FP_ACCU_FAIL_1
        constexpr  XDB::REG_ADDR_TYPE TG_FP_ACCU_FAIL_1 = 0x700084;
        constexpr   XDB::REG_MASK_TYPE TG_FP_ACCU_FAIL_1_TG_FP_ACCU_FAIL = 0x1;
        constexpr   int TG_FP_ACCU_FAIL_1_TG_FP_ACCU_FAIL_OFFSET = 0;
        constexpr   int TG_FP_ACCU_FAIL_1_TG_FP_ACCU_FAIL_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_IN_MX_DAT_M_1
        constexpr  XDB::REG_ADDR_TYPE TG_IN_MX_DAT_M_1 = 0x700088;
        constexpr   XDB::REG_MASK_TYPE TG_IN_MX_DAT_M_1_TG_IN_MX_DAT_M = 0x3f;
        constexpr   int TG_IN_MX_DAT_M_1_TG_IN_MX_DAT_M_OFFSET = 0;
        constexpr   int TG_IN_MX_DAT_M_1_TG_IN_MX_DAT_M_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_IN_MX_DAT_N_1
        constexpr  XDB::REG_ADDR_TYPE TG_IN_MX_DAT_N_1 = 0x70008c;
        constexpr   XDB::REG_MASK_TYPE TG_IN_MX_DAT_N_1_TG_IN_MX_DAT_N = 0x3f;
        constexpr   int TG_IN_MX_DAT_N_1_TG_IN_MX_DAT_N_OFFSET = 0;
        constexpr   int TG_IN_MX_DAT_N_1_TG_IN_MX_DAT_N_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_IN_MX_DAT_O_1
        constexpr  XDB::REG_ADDR_TYPE TG_IN_MX_DAT_O_1 = 0x700090;
        constexpr   XDB::REG_MASK_TYPE TG_IN_MX_DAT_O_1_TG_IN_MX_DAT_O = 0x3f;
        constexpr   int TG_IN_MX_DAT_O_1_TG_IN_MX_DAT_O_OFFSET = 0;
        constexpr   int TG_IN_MX_DAT_O_1_TG_IN_MX_DAT_O_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_IN_MX_DAT_P_1
        constexpr  XDB::REG_ADDR_TYPE TG_IN_MX_DAT_P_1 = 0x700094;
        constexpr   XDB::REG_MASK_TYPE TG_IN_MX_DAT_P_1_TG_IN_MX_DAT_P = 0x3f;
        constexpr   int TG_IN_MX_DAT_P_1_TG_IN_MX_DAT_P_OFFSET = 0;
        constexpr   int TG_IN_MX_DAT_P_1_TG_IN_MX_DAT_P_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_A_DRV_VRN_CFG_1
        constexpr  XDB::REG_ADDR_TYPE TG_A_DRV_VRN_CFG_1 = 0x7000c0;
        constexpr   XDB::REG_MASK_TYPE TG_A_DRV_VRN_CFG_1_TG_A_DRV_VRN_CFG = 0x1;
        constexpr   int TG_A_DRV_VRN_CFG_1_TG_A_DRV_VRN_CFG_OFFSET = 0;
        constexpr   int TG_A_DRV_VRN_CFG_1_TG_A_DRV_VRN_CFG_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_A_EXP_VRN_CFG_1
        constexpr  XDB::REG_ADDR_TYPE TG_A_EXP_VRN_CFG_1 = 0x7000c4;
        constexpr   XDB::REG_MASK_TYPE TG_A_EXP_VRN_CFG_1_TG_A_EXP_VRN_CFG = 0x1;
        constexpr   int TG_A_EXP_VRN_CFG_1_TG_A_EXP_VRN_CFG_OFFSET = 0;
        constexpr   int TG_A_EXP_VRN_CFG_1_TG_A_EXP_VRN_CFG_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_B_DRV_VRN_CFG_1
        constexpr  XDB::REG_ADDR_TYPE TG_B_DRV_VRN_CFG_1 = 0x7000c8;
        constexpr   XDB::REG_MASK_TYPE TG_B_DRV_VRN_CFG_1_TG_B_DRV_VRN_CFG = 0x1;
        constexpr   int TG_B_DRV_VRN_CFG_1_TG_B_DRV_VRN_CFG_OFFSET = 0;
        constexpr   int TG_B_DRV_VRN_CFG_1_TG_B_DRV_VRN_CFG_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_B_EXP_VRN_CFG_1
        constexpr  XDB::REG_ADDR_TYPE TG_B_EXP_VRN_CFG_1 = 0x7000cc;
        constexpr   XDB::REG_MASK_TYPE TG_B_EXP_VRN_CFG_1_TG_B_EXP_VRN_CFG = 0x1;
        constexpr   int TG_B_EXP_VRN_CFG_1_TG_B_EXP_VRN_CFG_OFFSET = 0;
        constexpr   int TG_B_EXP_VRN_CFG_1_TG_B_EXP_VRN_CFG_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_C_DRV_VRN_CFG_1
        constexpr  XDB::REG_ADDR_TYPE TG_C_DRV_VRN_CFG_1 = 0x7000d0;
        constexpr   XDB::REG_MASK_TYPE TG_C_DRV_VRN_CFG_1_TG_C_DRV_VRN_CFG = 0x1;
        constexpr   int TG_C_DRV_VRN_CFG_1_TG_C_DRV_VRN_CFG_OFFSET = 0;
        constexpr   int TG_C_DRV_VRN_CFG_1_TG_C_DRV_VRN_CFG_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_C_EXP_VRN_CFG_1
        constexpr  XDB::REG_ADDR_TYPE TG_C_EXP_VRN_CFG_1 = 0x7000d4;
        constexpr   XDB::REG_MASK_TYPE TG_C_EXP_VRN_CFG_1_TG_C_EXP_VRN_CFG = 0x1;
        constexpr   int TG_C_EXP_VRN_CFG_1_TG_C_EXP_VRN_CFG_OFFSET = 0;
        constexpr   int TG_C_EXP_VRN_CFG_1_TG_C_EXP_VRN_CFG_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_D_DRV_VRN_CFG_1
        constexpr  XDB::REG_ADDR_TYPE TG_D_DRV_VRN_CFG_1 = 0x7000d8;
        constexpr   XDB::REG_MASK_TYPE TG_D_DRV_VRN_CFG_1_TG_D_DRV_VRN_CFG = 0x1;
        constexpr   int TG_D_DRV_VRN_CFG_1_TG_D_DRV_VRN_CFG_OFFSET = 0;
        constexpr   int TG_D_DRV_VRN_CFG_1_TG_D_DRV_VRN_CFG_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_D_EXP_VRN_CFG_1
        constexpr  XDB::REG_ADDR_TYPE TG_D_EXP_VRN_CFG_1 = 0x7000dc;
        constexpr   XDB::REG_MASK_TYPE TG_D_EXP_VRN_CFG_1_TG_D_EXP_VRN_CFG = 0x1;
        constexpr   int TG_D_EXP_VRN_CFG_1_TG_D_EXP_VRN_CFG_OFFSET = 0;
        constexpr   int TG_D_EXP_VRN_CFG_1_TG_D_EXP_VRN_CFG_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_CAL_MOD_1
        constexpr  XDB::REG_ADDR_TYPE TG_CAL_MOD_1 = 0x700100;
        constexpr   XDB::REG_MASK_TYPE TG_CAL_MOD_1_TG_EXP_4_DRV = 0xf;
        constexpr   int TG_CAL_MOD_1_TG_EXP_4_DRV_OFFSET = 0;
        constexpr   int TG_CAL_MOD_1_TG_EXP_4_DRV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_CAL_MOD_1_TG_DRV_4_EXP = 0xf0;
        constexpr   int TG_CAL_MOD_1_TG_DRV_4_EXP_OFFSET = 4;
        constexpr   int TG_CAL_MOD_1_TG_DRV_4_EXP_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_VRN_SDB_MOD_1
        constexpr  XDB::REG_ADDR_TYPE TG_VRN_SDB_MOD_1 = 0x71c020;
        constexpr   XDB::REG_MASK_TYPE TG_VRN_SDB_MOD_1_TG_VRN_SDB_MOD = 0x1;
        constexpr   int TG_VRN_SDB_MOD_1_TG_VRN_SDB_MOD_OFFSET = 0;
        constexpr   int TG_VRN_SDB_MOD_1_TG_VRN_SDB_MOD_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_SPARE8_1
        constexpr  XDB::REG_ADDR_TYPE TG_SPARE8_1 = 0x700104;
        constexpr   XDB::REG_MASK_TYPE TG_SPARE8_1_TG_SPARE8 = 0xff;
        constexpr   int TG_SPARE8_1_TG_SPARE8_OFFSET = 0;
        constexpr   int TG_SPARE8_1_TG_SPARE8_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_SPARE9_1
        constexpr  XDB::REG_ADDR_TYPE TG_SPARE9_1 = 0x700108;
        constexpr   XDB::REG_MASK_TYPE TG_SPARE9_1_TG_SPARE9 = 0xff;
        constexpr   int TG_SPARE9_1_TG_SPARE9_OFFSET = 0;
        constexpr   int TG_SPARE9_1_TG_SPARE9_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_DBG_SW_MX_1
        constexpr  XDB::REG_ADDR_TYPE TG_DBG_SW_MX_1 = 0x700118;
        constexpr   XDB::REG_MASK_TYPE TG_DBG_SW_MX_1_TG_DBG_SW_MX = 0x3;
        constexpr   int TG_DBG_SW_MX_1_TG_DBG_SW_MX_OFFSET = 0;
        constexpr   int TG_DBG_SW_MX_1_TG_DBG_SW_MX_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_IN_MX_ADD_M_1
        constexpr  XDB::REG_ADDR_TYPE TG_IN_MX_ADD_M_1 = 0x70051c;
        constexpr   XDB::REG_MASK_TYPE TG_IN_MX_ADD_M_1_TG_IN_MX_ADD_M = 0x7f;
        constexpr   int TG_IN_MX_ADD_M_1_TG_IN_MX_ADD_M_OFFSET = 0;
        constexpr   int TG_IN_MX_ADD_M_1_TG_IN_MX_ADD_M_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_IN_MX_ADD_N_1
        constexpr  XDB::REG_ADDR_TYPE TG_IN_MX_ADD_N_1 = 0x700520;
        constexpr   XDB::REG_MASK_TYPE TG_IN_MX_ADD_N_1_TG_IN_MX_ADD_N = 0x7f;
        constexpr   int TG_IN_MX_ADD_N_1_TG_IN_MX_ADD_N_OFFSET = 0;
        constexpr   int TG_IN_MX_ADD_N_1_TG_IN_MX_ADD_N_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_EDGES_DIS_1
        constexpr  XDB::REG_ADDR_TYPE TG_EDGES_DIS_1 = 0x700524;
        constexpr   XDB::REG_MASK_TYPE TG_EDGES_DIS_1_TG_EDGES_DIS = 0x1;
        constexpr   int TG_EDGES_DIS_1_TG_EDGES_DIS_OFFSET = 0;
        constexpr   int TG_EDGES_DIS_1_TG_EDGES_DIS_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_TS_RAM_A_1
        constexpr  XDB::REG_ADDR_TYPE TG_TS_RAM_A_1 = 0x70e000;
        constexpr   XDB::REG_MASK_TYPE TG_TS_RAM_A_1_TG_TS_RAM_A = 0xffffff;
        constexpr   int TG_TS_RAM_A_1_TG_TS_RAM_A_OFFSET = 0;
        constexpr   int TG_TS_RAM_A_1_TG_TS_RAM_A_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_TS_RAM_B_1
        constexpr  XDB::REG_ADDR_TYPE TG_TS_RAM_B_1 = 0x70e400;
        constexpr   XDB::REG_MASK_TYPE TG_TS_RAM_B_1_TG_TS_RAM_B = 0xffffff;
        constexpr   int TG_TS_RAM_B_1_TG_TS_RAM_B_OFFSET = 0;
        constexpr   int TG_TS_RAM_B_1_TG_TS_RAM_B_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_TS_RAM_C_1
        constexpr  XDB::REG_ADDR_TYPE TG_TS_RAM_C_1 = 0x70e800;
        constexpr   XDB::REG_MASK_TYPE TG_TS_RAM_C_1_TG_TS_RAM_C = 0xffffff;
        constexpr   int TG_TS_RAM_C_1_TG_TS_RAM_C_OFFSET = 0;
        constexpr   int TG_TS_RAM_C_1_TG_TS_RAM_C_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_TS_RAM_D_1
        constexpr  XDB::REG_ADDR_TYPE TG_TS_RAM_D_1 = 0x70ec00;
        constexpr   XDB::REG_MASK_TYPE TG_TS_RAM_D_1_TG_TS_RAM_D = 0xffffff;
        constexpr   int TG_TS_RAM_D_1_TG_TS_RAM_D_OFFSET = 0;
        constexpr   int TG_TS_RAM_D_1_TG_TS_RAM_D_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_FS_RAM_1
        constexpr  XDB::REG_ADDR_TYPE TG_FS_RAM_1 = 0x718000;
        constexpr   XDB::REG_MASK_TYPE TG_FS_RAM_1_TG_FS_MAIN_A = 0xff;
        constexpr   int TG_FS_RAM_1_TG_FS_MAIN_A_OFFSET = 0;
        constexpr   int TG_FS_RAM_1_TG_FS_MAIN_A_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_FS_RAM_1_TG_FS_MAIN_B = 0xff00;
        constexpr   int TG_FS_RAM_1_TG_FS_MAIN_B_OFFSET = 8;
        constexpr   int TG_FS_RAM_1_TG_FS_MAIN_B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_FS_RAM_1_TG_FS_MAIN_C = 0xff0000;
        constexpr   int TG_FS_RAM_1_TG_FS_MAIN_C_OFFSET = 16;
        constexpr   int TG_FS_RAM_1_TG_FS_MAIN_C_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_FS_RAM_1_TG_FS_MAIN_D = 0xff000000;
        constexpr   int TG_FS_RAM_1_TG_FS_MAIN_D_OFFSET = 24;
        constexpr   int TG_FS_RAM_1_TG_FS_MAIN_D_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_FS_RAM_A_1
        constexpr  XDB::REG_ADDR_TYPE TG_FS_RAM_A_1 = 0x70f000;
        constexpr   XDB::REG_MASK_TYPE TG_FS_RAM_A_1_TG_FMT_A = 0x3f;
        constexpr   int TG_FS_RAM_A_1_TG_FMT_A_OFFSET = 0;
        constexpr   int TG_FS_RAM_A_1_TG_FMT_A_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_FS_RAM_A_1_TG_DIS_A = 0x40;
        constexpr   int TG_FS_RAM_A_1_TG_DIS_A_OFFSET = 6;
        constexpr   int TG_FS_RAM_A_1_TG_DIS_A_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_FS_RAM_A_1_TG_STB_A = 0x80;
        constexpr   int TG_FS_RAM_A_1_TG_STB_A_OFFSET = 7;
        constexpr   int TG_FS_RAM_A_1_TG_STB_A_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_FS_RAM_B_1
        constexpr  XDB::REG_ADDR_TYPE TG_FS_RAM_B_1 = 0x70f400;
        constexpr   XDB::REG_MASK_TYPE TG_FS_RAM_B_1_TG_FMT_B = 0x3f;
        constexpr   int TG_FS_RAM_B_1_TG_FMT_B_OFFSET = 0;
        constexpr   int TG_FS_RAM_B_1_TG_FMT_B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_FS_RAM_B_1_TG_DIS_B = 0x40;
        constexpr   int TG_FS_RAM_B_1_TG_DIS_B_OFFSET = 6;
        constexpr   int TG_FS_RAM_B_1_TG_DIS_B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_FS_RAM_B_1_TG_STB_B = 0x80;
        constexpr   int TG_FS_RAM_B_1_TG_STB_B_OFFSET = 7;
        constexpr   int TG_FS_RAM_B_1_TG_STB_B_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_FS_RAM_C_1
        constexpr  XDB::REG_ADDR_TYPE TG_FS_RAM_C_1 = 0x70f800;
        constexpr   XDB::REG_MASK_TYPE TG_FS_RAM_C_1_TG_FMT_C = 0x3f;
        constexpr   int TG_FS_RAM_C_1_TG_FMT_C_OFFSET = 0;
        constexpr   int TG_FS_RAM_C_1_TG_FMT_C_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_FS_RAM_C_1_TG_DIS_C = 0x40;
        constexpr   int TG_FS_RAM_C_1_TG_DIS_C_OFFSET = 6;
        constexpr   int TG_FS_RAM_C_1_TG_DIS_C_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_FS_RAM_C_1_TG_STB_C = 0x80;
        constexpr   int TG_FS_RAM_C_1_TG_STB_C_OFFSET = 7;
        constexpr   int TG_FS_RAM_C_1_TG_STB_C_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_FS_RAM_D_1
        constexpr  XDB::REG_ADDR_TYPE TG_FS_RAM_D_1 = 0x70fc00;
        constexpr   XDB::REG_MASK_TYPE TG_FS_RAM_D_1_TG_FMT_D = 0x3f;
        constexpr   int TG_FS_RAM_D_1_TG_FMT_D_OFFSET = 0;
        constexpr   int TG_FS_RAM_D_1_TG_FMT_D_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_FS_RAM_D_1_TG_DIS_D = 0x40;
        constexpr   int TG_FS_RAM_D_1_TG_DIS_D_OFFSET = 6;
        constexpr   int TG_FS_RAM_D_1_TG_DIS_D_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_FS_RAM_D_1_TG_STB_D = 0x80;
        constexpr   int TG_FS_RAM_D_1_TG_STB_D_OFFSET = 7;
        constexpr   int TG_FS_RAM_D_1_TG_STB_D_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_SS_RAM_1
        constexpr  XDB::REG_ADDR_TYPE TG_SS_RAM_1 = 0x70d800;
        constexpr   XDB::REG_MASK_TYPE TG_SS_RAM_1_TG_SS0 = 0xf;
        constexpr   int TG_SS_RAM_1_TG_SS0_OFFSET = 0;
        constexpr   int TG_SS_RAM_1_TG_SS0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_SS_RAM_1_TG_SS1 = 0xf0;
        constexpr   int TG_SS_RAM_1_TG_SS1_OFFSET = 4;
        constexpr   int TG_SS_RAM_1_TG_SS1_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_FMT_LOG_RAM0_1
        constexpr  XDB::REG_ADDR_TYPE TG_FMT_LOG_RAM0_1 = 0x701000;
        constexpr   XDB::REG_MASK_TYPE TG_FMT_LOG_RAM0_1_TG_FMT_DRV = 0xf;
        constexpr   int TG_FMT_LOG_RAM0_1_TG_FMT_DRV_OFFSET = 0;
        constexpr   int TG_FMT_LOG_RAM0_1_TG_FMT_DRV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_FMT_LOG_RAM0_1_TG_FMT_INV_DRV = 0x10;
        constexpr   int TG_FMT_LOG_RAM0_1_TG_FMT_INV_DRV_OFFSET = 4;
        constexpr   int TG_FMT_LOG_RAM0_1_TG_FMT_INV_DRV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_FMT_LOG_RAM0_1_TG_FMT_MISC = 0x1e0;
        constexpr   int TG_FMT_LOG_RAM0_1_TG_FMT_MISC_OFFSET = 5;
        constexpr   int TG_FMT_LOG_RAM0_1_TG_FMT_MISC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_FMT_LOG_RAM0_1_TG_FMT_INV_MISC = 0x200;
        constexpr   int TG_FMT_LOG_RAM0_1_TG_FMT_INV_MISC_OFFSET = 9;
        constexpr   int TG_FMT_LOG_RAM0_1_TG_FMT_INV_MISC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_FMT_LOG_RAM0_1_TG_FMT_HIZ = 0x3c00;
        constexpr   int TG_FMT_LOG_RAM0_1_TG_FMT_HIZ_OFFSET = 10;
        constexpr   int TG_FMT_LOG_RAM0_1_TG_FMT_HIZ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_FMT_LOG_RAM0_1_TG_FMT_INV_HIZ = 0x4000;
        constexpr   int TG_FMT_LOG_RAM0_1_TG_FMT_INV_HIZ_OFFSET = 14;
        constexpr   int TG_FMT_LOG_RAM0_1_TG_FMT_INV_HIZ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_FMT_LOG_RAM0_1_TG_FMT_HI = 0x78000;
        constexpr   int TG_FMT_LOG_RAM0_1_TG_FMT_HI_OFFSET = 15;
        constexpr   int TG_FMT_LOG_RAM0_1_TG_FMT_HI_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_FMT_LOG_RAM0_1_TG_FMT_INV_HI = 0x80000;
        constexpr   int TG_FMT_LOG_RAM0_1_TG_FMT_INV_HI_OFFSET = 19;
        constexpr   int TG_FMT_LOG_RAM0_1_TG_FMT_INV_HI_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_FMT_LOG_RAM0_1_TG_FMT_LO = 0xf00000;
        constexpr   int TG_FMT_LOG_RAM0_1_TG_FMT_LO_OFFSET = 20;
        constexpr   int TG_FMT_LOG_RAM0_1_TG_FMT_LO_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_FMT_LOG_RAM1_1
        constexpr  XDB::REG_ADDR_TYPE TG_FMT_LOG_RAM1_1 = 0x701100;
        constexpr   XDB::REG_MASK_TYPE TG_FMT_LOG_RAM1_1_TG_FMT_INV_LO = 0x1;
        constexpr   int TG_FMT_LOG_RAM1_1_TG_FMT_INV_LO_OFFSET = 0;
        constexpr   int TG_FMT_LOG_RAM1_1_TG_FMT_INV_LO_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_FMT_LOG_RAM1_1_TG_FMT_OP = 0x1e;
        constexpr   int TG_FMT_LOG_RAM1_1_TG_FMT_OP_OFFSET = 1;
        constexpr   int TG_FMT_LOG_RAM1_1_TG_FMT_OP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_FMT_LOG_RAM1_1_TG_FMT_INV_OP = 0x20;
        constexpr   int TG_FMT_LOG_RAM1_1_TG_FMT_INV_OP_OFFSET = 5;
        constexpr   int TG_FMT_LOG_RAM1_1_TG_FMT_INV_OP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_FMT_LOG_RAM1_1_TG_FMT_CLO = 0x3c0;
        constexpr   int TG_FMT_LOG_RAM1_1_TG_FMT_CLO_OFFSET = 6;
        constexpr   int TG_FMT_LOG_RAM1_1_TG_FMT_CLO_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_FMT_LOG_RAM1_1_TG_FMT_INV_CLO = 0x400;
        constexpr   int TG_FMT_LOG_RAM1_1_TG_FMT_INV_CLO_OFFSET = 10;
        constexpr   int TG_FMT_LOG_RAM1_1_TG_FMT_INV_CLO_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_FMT_LOG_RAM1_1_TG_FMT_FAIL = 0x7800;
        constexpr   int TG_FMT_LOG_RAM1_1_TG_FMT_FAIL_OFFSET = 11;
        constexpr   int TG_FMT_LOG_RAM1_1_TG_FMT_FAIL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_FMT_LOG_RAM1_1_TG_FMT_INV_FAIL = 0x8000;
        constexpr   int TG_FMT_LOG_RAM1_1_TG_FMT_INV_FAIL_OFFSET = 15;
        constexpr   int TG_FMT_LOG_RAM1_1_TG_FMT_INV_FAIL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_FMT_LOG_RAM1_1_TG_FMT_IGNF = 0xf0000;
        constexpr   int TG_FMT_LOG_RAM1_1_TG_FMT_IGNF_OFFSET = 16;
        constexpr   int TG_FMT_LOG_RAM1_1_TG_FMT_IGNF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_FMT_LOG_RAM1_1_TG_FMT_INV_IGNF = 0x100000;
        constexpr   int TG_FMT_LOG_RAM1_1_TG_FMT_INV_IGNF_OFFSET = 20;
        constexpr   int TG_FMT_LOG_RAM1_1_TG_FMT_INV_IGNF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_FMT_LOG_RAM1_1_TG_FMT_CAL = 0x1e00000;
        constexpr   int TG_FMT_LOG_RAM1_1_TG_FMT_CAL_OFFSET = 21;
        constexpr   int TG_FMT_LOG_RAM1_1_TG_FMT_CAL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_FMT_LOG_RAM1_1_TG_FMT_INV_CAL = 0x2000000;
        constexpr   int TG_FMT_LOG_RAM1_1_TG_FMT_INV_CAL_OFFSET = 25;
        constexpr   int TG_FMT_LOG_RAM1_1_TG_FMT_INV_CAL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_FMT_LOG_RAM1_1_TG_FMT_FMX = 0x3c000000;
        constexpr   int TG_FMT_LOG_RAM1_1_TG_FMT_FMX_OFFSET = 26;
        constexpr   int TG_FMT_LOG_RAM1_1_TG_FMT_FMX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_FMT_LOG_RAM1_1_TG_FMT_INV_FMX = 0x40000000;
        constexpr   int TG_FMT_LOG_RAM1_1_TG_FMT_INV_FMX_OFFSET = 30;
        constexpr   int TG_FMT_LOG_RAM1_1_TG_FMT_INV_FMX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_FMT_LOG_RAM1_1_TG_FMT_DRV_EXP = 0x80000000;
        constexpr   int TG_FMT_LOG_RAM1_1_TG_FMT_DRV_EXP_OFFSET = 31;
        constexpr   int TG_FMT_LOG_RAM1_1_TG_FMT_DRV_EXP_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_CAL_RAM0_1
        constexpr  XDB::REG_ADDR_TYPE TG_CAL_RAM0_1 = 0x701800;
        constexpr   XDB::REG_MASK_TYPE TG_CAL_RAM0_1_TG_CAL_RAM0 = 0xfff;
        constexpr   int TG_CAL_RAM0_1_TG_CAL_RAM0_OFFSET = 0;
        constexpr   int TG_CAL_RAM0_1_TG_CAL_RAM0_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_CAL_RAM1_1
        constexpr  XDB::REG_ADDR_TYPE TG_CAL_RAM1_1 = 0x701a00;
        constexpr   XDB::REG_MASK_TYPE TG_CAL_RAM1_1_TG_CAL_RAM1 = 0xfff;
        constexpr   int TG_CAL_RAM1_1_TG_CAL_RAM1_OFFSET = 0;
        constexpr   int TG_CAL_RAM1_1_TG_CAL_RAM1_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_CAL_RAM2_1
        constexpr  XDB::REG_ADDR_TYPE TG_CAL_RAM2_1 = 0x701c00;
        constexpr   XDB::REG_MASK_TYPE TG_CAL_RAM2_1_TG_CAL_RAM2 = 0xfff;
        constexpr   int TG_CAL_RAM2_1_TG_CAL_RAM2_OFFSET = 0;
        constexpr   int TG_CAL_RAM2_1_TG_CAL_RAM2_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_CAL_RAM3_1
        constexpr  XDB::REG_ADDR_TYPE TG_CAL_RAM3_1 = 0x701e00;
        constexpr   XDB::REG_MASK_TYPE TG_CAL_RAM3_1_TG_CAL_RAM3 = 0xfff;
        constexpr   int TG_CAL_RAM3_1_TG_CAL_RAM3_OFFSET = 0;
        constexpr   int TG_CAL_RAM3_1_TG_CAL_RAM3_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_HST_RAM_1
        constexpr  XDB::REG_ADDR_TYPE TG_HST_RAM_1 = 0x703e00;
        constexpr   XDB::REG_MASK_TYPE TG_HST_RAM_1_TG_A_HST_HI_GLIT = 0x1;
        constexpr   int TG_HST_RAM_1_TG_A_HST_HI_GLIT_OFFSET = 0;
        constexpr   int TG_HST_RAM_1_TG_A_HST_HI_GLIT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_HST_RAM_1_TG_A_HST_LO_GLIT = 0x2;
        constexpr   int TG_HST_RAM_1_TG_A_HST_LO_GLIT_OFFSET = 1;
        constexpr   int TG_HST_RAM_1_TG_A_HST_LO_GLIT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_HST_RAM_1_TG_A_HST_HI_COMP = 0x4;
        constexpr   int TG_HST_RAM_1_TG_A_HST_HI_COMP_OFFSET = 2;
        constexpr   int TG_HST_RAM_1_TG_A_HST_HI_COMP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_HST_RAM_1_TG_A_HST_LO_COMP = 0x8;
        constexpr   int TG_HST_RAM_1_TG_A_HST_LO_COMP_OFFSET = 3;
        constexpr   int TG_HST_RAM_1_TG_A_HST_LO_COMP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_HST_RAM_1_TG_A_HST_FAIL = 0x10;
        constexpr   int TG_HST_RAM_1_TG_A_HST_FAIL_OFFSET = 4;
        constexpr   int TG_HST_RAM_1_TG_A_HST_FAIL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_HST_RAM_1_TG_A_HST_STB = 0x20;
        constexpr   int TG_HST_RAM_1_TG_A_HST_STB_OFFSET = 5;
        constexpr   int TG_HST_RAM_1_TG_A_HST_STB_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_HST_RAM_1_TG_B_HST_HI_GLIT = 0x40;
        constexpr   int TG_HST_RAM_1_TG_B_HST_HI_GLIT_OFFSET = 6;
        constexpr   int TG_HST_RAM_1_TG_B_HST_HI_GLIT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_HST_RAM_1_TG_B_HST_LO_GLIT = 0x80;
        constexpr   int TG_HST_RAM_1_TG_B_HST_LO_GLIT_OFFSET = 7;
        constexpr   int TG_HST_RAM_1_TG_B_HST_LO_GLIT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_HST_RAM_1_TG_B_HST_HI_COMP = 0x100;
        constexpr   int TG_HST_RAM_1_TG_B_HST_HI_COMP_OFFSET = 8;
        constexpr   int TG_HST_RAM_1_TG_B_HST_HI_COMP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_HST_RAM_1_TG_B_HST_LO_COMP = 0x200;
        constexpr   int TG_HST_RAM_1_TG_B_HST_LO_COMP_OFFSET = 9;
        constexpr   int TG_HST_RAM_1_TG_B_HST_LO_COMP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_HST_RAM_1_TG_B_HST_FAIL = 0x400;
        constexpr   int TG_HST_RAM_1_TG_B_HST_FAIL_OFFSET = 10;
        constexpr   int TG_HST_RAM_1_TG_B_HST_FAIL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_HST_RAM_1_TG_B_HST_STB = 0x800;
        constexpr   int TG_HST_RAM_1_TG_B_HST_STB_OFFSET = 11;
        constexpr   int TG_HST_RAM_1_TG_B_HST_STB_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_HST_RAM_1_TG_C_HST_HI_GLIT = 0x1000;
        constexpr   int TG_HST_RAM_1_TG_C_HST_HI_GLIT_OFFSET = 12;
        constexpr   int TG_HST_RAM_1_TG_C_HST_HI_GLIT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_HST_RAM_1_TG_C_HST_LO_GLIT = 0x2000;
        constexpr   int TG_HST_RAM_1_TG_C_HST_LO_GLIT_OFFSET = 13;
        constexpr   int TG_HST_RAM_1_TG_C_HST_LO_GLIT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_HST_RAM_1_TG_C_HST_HI_COMP = 0x4000;
        constexpr   int TG_HST_RAM_1_TG_C_HST_HI_COMP_OFFSET = 14;
        constexpr   int TG_HST_RAM_1_TG_C_HST_HI_COMP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_HST_RAM_1_TG_C_HST_LO_COMP = 0x8000;
        constexpr   int TG_HST_RAM_1_TG_C_HST_LO_COMP_OFFSET = 15;
        constexpr   int TG_HST_RAM_1_TG_C_HST_LO_COMP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_HST_RAM_1_TG_C_HST_FAIL = 0x10000;
        constexpr   int TG_HST_RAM_1_TG_C_HST_FAIL_OFFSET = 16;
        constexpr   int TG_HST_RAM_1_TG_C_HST_FAIL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_HST_RAM_1_TG_C_HST_STB = 0x20000;
        constexpr   int TG_HST_RAM_1_TG_C_HST_STB_OFFSET = 17;
        constexpr   int TG_HST_RAM_1_TG_C_HST_STB_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_HST_RAM_1_TG_D_HST_HI_GLIT = 0x40000;
        constexpr   int TG_HST_RAM_1_TG_D_HST_HI_GLIT_OFFSET = 18;
        constexpr   int TG_HST_RAM_1_TG_D_HST_HI_GLIT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_HST_RAM_1_TG_D_HST_LO_GLIT = 0x80000;
        constexpr   int TG_HST_RAM_1_TG_D_HST_LO_GLIT_OFFSET = 19;
        constexpr   int TG_HST_RAM_1_TG_D_HST_LO_GLIT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_HST_RAM_1_TG_D_HST_HI_COMP = 0x100000;
        constexpr   int TG_HST_RAM_1_TG_D_HST_HI_COMP_OFFSET = 20;
        constexpr   int TG_HST_RAM_1_TG_D_HST_HI_COMP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_HST_RAM_1_TG_D_HST_LO_COMP = 0x200000;
        constexpr   int TG_HST_RAM_1_TG_D_HST_LO_COMP_OFFSET = 21;
        constexpr   int TG_HST_RAM_1_TG_D_HST_LO_COMP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_HST_RAM_1_TG_D_HST_FAIL = 0x400000;
        constexpr   int TG_HST_RAM_1_TG_D_HST_FAIL_OFFSET = 22;
        constexpr   int TG_HST_RAM_1_TG_D_HST_FAIL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_HST_RAM_1_TG_D_HST_STB = 0x800000;
        constexpr   int TG_HST_RAM_1_TG_D_HST_STB_OFFSET = 23;
        constexpr   int TG_HST_RAM_1_TG_D_HST_STB_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_A_DRV_VRN_CAL_RAM_1
        constexpr  XDB::REG_ADDR_TYPE TG_A_DRV_VRN_CAL_RAM_1 = 0x704000;
        constexpr   XDB::REG_MASK_TYPE TG_A_DRV_VRN_CAL_RAM_1_TG_A_DRV_VRN_CAL_RAM = 0x3ff;
        constexpr   int TG_A_DRV_VRN_CAL_RAM_1_TG_A_DRV_VRN_CAL_RAM_OFFSET = 0;
        constexpr   int TG_A_DRV_VRN_CAL_RAM_1_TG_A_DRV_VRN_CAL_RAM_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_B_DRV_VRN_CAL_RAM_1
        constexpr  XDB::REG_ADDR_TYPE TG_B_DRV_VRN_CAL_RAM_1 = 0x704400;
        constexpr   XDB::REG_MASK_TYPE TG_B_DRV_VRN_CAL_RAM_1_TG_B_DRV_VRN_CAL_RAM = 0x3ff;
        constexpr   int TG_B_DRV_VRN_CAL_RAM_1_TG_B_DRV_VRN_CAL_RAM_OFFSET = 0;
        constexpr   int TG_B_DRV_VRN_CAL_RAM_1_TG_B_DRV_VRN_CAL_RAM_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_C_DRV_VRN_CAL_RAM_1
        constexpr  XDB::REG_ADDR_TYPE TG_C_DRV_VRN_CAL_RAM_1 = 0x704800;
        constexpr   XDB::REG_MASK_TYPE TG_C_DRV_VRN_CAL_RAM_1_TG_C_DRV_VRN_CAL_RAM = 0x3ff;
        constexpr   int TG_C_DRV_VRN_CAL_RAM_1_TG_C_DRV_VRN_CAL_RAM_OFFSET = 0;
        constexpr   int TG_C_DRV_VRN_CAL_RAM_1_TG_C_DRV_VRN_CAL_RAM_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_D_DRV_VRN_CAL_RAM_1
        constexpr  XDB::REG_ADDR_TYPE TG_D_DRV_VRN_CAL_RAM_1 = 0x704c00;
        constexpr   XDB::REG_MASK_TYPE TG_D_DRV_VRN_CAL_RAM_1_TG_D_DRV_VRN_CAL_RAM = 0x3ff;
        constexpr   int TG_D_DRV_VRN_CAL_RAM_1_TG_D_DRV_VRN_CAL_RAM_OFFSET = 0;
        constexpr   int TG_D_DRV_VRN_CAL_RAM_1_TG_D_DRV_VRN_CAL_RAM_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_A_EXP_VRN_CAL_RAM_1
        constexpr  XDB::REG_ADDR_TYPE TG_A_EXP_VRN_CAL_RAM_1 = 0x705000;
        constexpr   XDB::REG_MASK_TYPE TG_A_EXP_VRN_CAL_RAM_1_TG_A_EXP_VRN_CAL_RAM = 0x3ff;
        constexpr   int TG_A_EXP_VRN_CAL_RAM_1_TG_A_EXP_VRN_CAL_RAM_OFFSET = 0;
        constexpr   int TG_A_EXP_VRN_CAL_RAM_1_TG_A_EXP_VRN_CAL_RAM_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_B_EXP_VRN_CAL_RAM_1
        constexpr  XDB::REG_ADDR_TYPE TG_B_EXP_VRN_CAL_RAM_1 = 0x705400;
        constexpr   XDB::REG_MASK_TYPE TG_B_EXP_VRN_CAL_RAM_1_TG_B_EXP_VRN_CAL_RAM = 0x3ff;
        constexpr   int TG_B_EXP_VRN_CAL_RAM_1_TG_B_EXP_VRN_CAL_RAM_OFFSET = 0;
        constexpr   int TG_B_EXP_VRN_CAL_RAM_1_TG_B_EXP_VRN_CAL_RAM_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_C_EXP_VRN_CAL_RAM_1
        constexpr  XDB::REG_ADDR_TYPE TG_C_EXP_VRN_CAL_RAM_1 = 0x705800;
        constexpr   XDB::REG_MASK_TYPE TG_C_EXP_VRN_CAL_RAM_1_TG_C_EXP_VRN_CAL_RAM = 0x3ff;
        constexpr   int TG_C_EXP_VRN_CAL_RAM_1_TG_C_EXP_VRN_CAL_RAM_OFFSET = 0;
        constexpr   int TG_C_EXP_VRN_CAL_RAM_1_TG_C_EXP_VRN_CAL_RAM_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_D_EXP_VRN_CAL_RAM_1
        constexpr  XDB::REG_ADDR_TYPE TG_D_EXP_VRN_CAL_RAM_1 = 0x705c00;
        constexpr   XDB::REG_MASK_TYPE TG_D_EXP_VRN_CAL_RAM_1_TG_D_EXP_VRN_CAL_RAM = 0x3ff;
        constexpr   int TG_D_EXP_VRN_CAL_RAM_1_TG_D_EXP_VRN_CAL_RAM_OFFSET = 0;
        constexpr   int TG_D_EXP_VRN_CAL_RAM_1_TG_D_EXP_VRN_CAL_RAM_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_RAM_SPARE0_1
        constexpr  XDB::REG_ADDR_TYPE TG_RAM_SPARE0_1 = 0x706000;
        constexpr   XDB::REG_MASK_TYPE TG_RAM_SPARE0_1_TG_RAM_SPARE0 = 0x3ff;
        constexpr   int TG_RAM_SPARE0_1_TG_RAM_SPARE0_OFFSET = 0;
        constexpr   int TG_RAM_SPARE0_1_TG_RAM_SPARE0_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_RAM_SPARE1_1
        constexpr  XDB::REG_ADDR_TYPE TG_RAM_SPARE1_1 = 0x706400;
        constexpr   XDB::REG_MASK_TYPE TG_RAM_SPARE1_1_TG_RAM_SPARE1 = 0xff;
        constexpr   int TG_RAM_SPARE1_1_TG_RAM_SPARE1_OFFSET = 0;
        constexpr   int TG_RAM_SPARE1_1_TG_RAM_SPARE1_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_RAM_SPARE2_1
        constexpr  XDB::REG_ADDR_TYPE TG_RAM_SPARE2_1 = 0x706800;
        constexpr   XDB::REG_MASK_TYPE TG_RAM_SPARE2_1_TG_RAM_SPARE2 = 0xff;
        constexpr   int TG_RAM_SPARE2_1_TG_RAM_SPARE2_OFFSET = 0;
        constexpr   int TG_RAM_SPARE2_1_TG_RAM_SPARE2_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_RAM_SPARE3_1
        constexpr  XDB::REG_ADDR_TYPE TG_RAM_SPARE3_1 = 0x706c00;
        constexpr   XDB::REG_MASK_TYPE TG_RAM_SPARE3_1_TG_RAM_SPARE3 = 0xff;
        constexpr   int TG_RAM_SPARE3_1_TG_RAM_SPARE3_OFFSET = 0;
        constexpr   int TG_RAM_SPARE3_1_TG_RAM_SPARE3_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_RAM_SPARE4_1
        constexpr  XDB::REG_ADDR_TYPE TG_RAM_SPARE4_1 = 0x707000;
        constexpr   XDB::REG_MASK_TYPE TG_RAM_SPARE4_1_TG_RAM_SPARE4 = 0xff;
        constexpr   int TG_RAM_SPARE4_1_TG_RAM_SPARE4_OFFSET = 0;
        constexpr   int TG_RAM_SPARE4_1_TG_RAM_SPARE4_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_RAM_SPARE5_1
        constexpr  XDB::REG_ADDR_TYPE TG_RAM_SPARE5_1 = 0x707400;
        constexpr   XDB::REG_MASK_TYPE TG_RAM_SPARE5_1_TG_RAM_SPARE5 = 0xff;
        constexpr   int TG_RAM_SPARE5_1_TG_RAM_SPARE5_OFFSET = 0;
        constexpr   int TG_RAM_SPARE5_1_TG_RAM_SPARE5_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_RAM_SPARE6_1
        constexpr  XDB::REG_ADDR_TYPE TG_RAM_SPARE6_1 = 0x707800;
        constexpr   XDB::REG_MASK_TYPE TG_RAM_SPARE6_1_TG_RAM_SPARE6 = 0xff;
        constexpr   int TG_RAM_SPARE6_1_TG_RAM_SPARE6_OFFSET = 0;
        constexpr   int TG_RAM_SPARE6_1_TG_RAM_SPARE6_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_RAM_SPARE7_1
        constexpr  XDB::REG_ADDR_TYPE TG_RAM_SPARE7_1 = 0x707c00;
        constexpr   XDB::REG_MASK_TYPE TG_RAM_SPARE7_1_TG_RAM_SPARE7 = 0xff;
        constexpr   int TG_RAM_SPARE7_1_TG_RAM_SPARE7_OFFSET = 0;
        constexpr   int TG_RAM_SPARE7_1_TG_RAM_SPARE7_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_ALL_VRN_CAL_RAM_1
        constexpr  XDB::REG_ADDR_TYPE TG_ALL_VRN_CAL_RAM_1 = 0x708000;
        constexpr   XDB::REG_MASK_TYPE TG_ALL_VRN_CAL_RAM_1_TG_ALL_VRN_CAL_RAM = 0x3ff;
        constexpr   int TG_ALL_VRN_CAL_RAM_1_TG_ALL_VRN_CAL_RAM_OFFSET = 0;
        constexpr   int TG_ALL_VRN_CAL_RAM_1_TG_ALL_VRN_CAL_RAM_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_LATE_FF_RAM_1
        constexpr  XDB::REG_ADDR_TYPE TG_LATE_FF_RAM_1 = 0x714600;
        constexpr   XDB::REG_MASK_TYPE TG_LATE_FF_RAM_1_TG_LATE_FF_RAM = 0xffffff;
        constexpr   int TG_LATE_FF_RAM_1_TG_LATE_FF_RAM_OFFSET = 0;
        constexpr   int TG_LATE_FF_RAM_1_TG_LATE_FF_RAM_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_A_FF_DRV_DAT_1
        constexpr  XDB::REG_ADDR_TYPE TG_A_FF_DRV_DAT_1 = 0x710000;
        constexpr   XDB::REG_MASK_TYPE TG_A_FF_DRV_DAT_1_TG_A_FF_DRV_DAT = 0xf;
        constexpr   int TG_A_FF_DRV_DAT_1_TG_A_FF_DRV_DAT_OFFSET = 0;
        constexpr   int TG_A_FF_DRV_DAT_1_TG_A_FF_DRV_DAT_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_B_FF_DRV_DAT_1
        constexpr  XDB::REG_ADDR_TYPE TG_B_FF_DRV_DAT_1 = 0x710100;
        constexpr   XDB::REG_MASK_TYPE TG_B_FF_DRV_DAT_1_TG_B_FF_DRV_DAT = 0xf;
        constexpr   int TG_B_FF_DRV_DAT_1_TG_B_FF_DRV_DAT_OFFSET = 0;
        constexpr   int TG_B_FF_DRV_DAT_1_TG_B_FF_DRV_DAT_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_C_FF_DRV_DAT_1
        constexpr  XDB::REG_ADDR_TYPE TG_C_FF_DRV_DAT_1 = 0x710200;
        constexpr   XDB::REG_MASK_TYPE TG_C_FF_DRV_DAT_1_TG_C_FF_DRV_DAT = 0xf;
        constexpr   int TG_C_FF_DRV_DAT_1_TG_C_FF_DRV_DAT_OFFSET = 0;
        constexpr   int TG_C_FF_DRV_DAT_1_TG_C_FF_DRV_DAT_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_D_FF_DRV_DAT_1
        constexpr  XDB::REG_ADDR_TYPE TG_D_FF_DRV_DAT_1 = 0x710300;
        constexpr   XDB::REG_MASK_TYPE TG_D_FF_DRV_DAT_1_TG_D_FF_DRV_DAT = 0xf;
        constexpr   int TG_D_FF_DRV_DAT_1_TG_D_FF_DRV_DAT_OFFSET = 0;
        constexpr   int TG_D_FF_DRV_DAT_1_TG_D_FF_DRV_DAT_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_A_FF_EXP_DAT_1
        constexpr  XDB::REG_ADDR_TYPE TG_A_FF_EXP_DAT_1 = 0x710400;
        constexpr   XDB::REG_MASK_TYPE TG_A_FF_EXP_DAT_1_TG_A_FF_EXP_DAT = 0xff;
        constexpr   int TG_A_FF_EXP_DAT_1_TG_A_FF_EXP_DAT_OFFSET = 0;
        constexpr   int TG_A_FF_EXP_DAT_1_TG_A_FF_EXP_DAT_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_B_FF_EXP_DAT_1
        constexpr  XDB::REG_ADDR_TYPE TG_B_FF_EXP_DAT_1 = 0x710500;
        constexpr   XDB::REG_MASK_TYPE TG_B_FF_EXP_DAT_1_TG_B_FF_EXP_DAT = 0xff;
        constexpr   int TG_B_FF_EXP_DAT_1_TG_B_FF_EXP_DAT_OFFSET = 0;
        constexpr   int TG_B_FF_EXP_DAT_1_TG_B_FF_EXP_DAT_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_C_FF_EXP_DAT_1
        constexpr  XDB::REG_ADDR_TYPE TG_C_FF_EXP_DAT_1 = 0x710600;
        constexpr   XDB::REG_MASK_TYPE TG_C_FF_EXP_DAT_1_TG_C_FF_EXP_DAT = 0xff;
        constexpr   int TG_C_FF_EXP_DAT_1_TG_C_FF_EXP_DAT_OFFSET = 0;
        constexpr   int TG_C_FF_EXP_DAT_1_TG_C_FF_EXP_DAT_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_D_FF_EXP_DAT_1
        constexpr  XDB::REG_ADDR_TYPE TG_D_FF_EXP_DAT_1 = 0x710700;
        constexpr   XDB::REG_MASK_TYPE TG_D_FF_EXP_DAT_1_TG_D_FF_EXP_DAT = 0xff;
        constexpr   int TG_D_FF_EXP_DAT_1_TG_D_FF_EXP_DAT_OFFSET = 0;
        constexpr   int TG_D_FF_EXP_DAT_1_TG_D_FF_EXP_DAT_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_A_FF_DRV_VRN_1
        constexpr  XDB::REG_ADDR_TYPE TG_A_FF_DRV_VRN_1 = 0x714000;
        constexpr   XDB::REG_MASK_TYPE TG_A_FF_DRV_VRN_1_TG_A_FF_DRV_VRN = 0xff;
        constexpr   int TG_A_FF_DRV_VRN_1_TG_A_FF_DRV_VRN_OFFSET = 0;
        constexpr   int TG_A_FF_DRV_VRN_1_TG_A_FF_DRV_VRN_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_B_FF_DRV_VRN_1
        constexpr  XDB::REG_ADDR_TYPE TG_B_FF_DRV_VRN_1 = 0x714080;
        constexpr   XDB::REG_MASK_TYPE TG_B_FF_DRV_VRN_1_TG_B_FF_DRV_VRN = 0xff;
        constexpr   int TG_B_FF_DRV_VRN_1_TG_B_FF_DRV_VRN_OFFSET = 0;
        constexpr   int TG_B_FF_DRV_VRN_1_TG_B_FF_DRV_VRN_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_C_FF_DRV_VRN_1
        constexpr  XDB::REG_ADDR_TYPE TG_C_FF_DRV_VRN_1 = 0x714100;
        constexpr   XDB::REG_MASK_TYPE TG_C_FF_DRV_VRN_1_TG_C_FF_DRV_VRN = 0xff;
        constexpr   int TG_C_FF_DRV_VRN_1_TG_C_FF_DRV_VRN_OFFSET = 0;
        constexpr   int TG_C_FF_DRV_VRN_1_TG_C_FF_DRV_VRN_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_D_FF_DRV_VRN_1
        constexpr  XDB::REG_ADDR_TYPE TG_D_FF_DRV_VRN_1 = 0x714180;
        constexpr   XDB::REG_MASK_TYPE TG_D_FF_DRV_VRN_1_TG_D_FF_DRV_VRN = 0xff;
        constexpr   int TG_D_FF_DRV_VRN_1_TG_D_FF_DRV_VRN_OFFSET = 0;
        constexpr   int TG_D_FF_DRV_VRN_1_TG_D_FF_DRV_VRN_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_A_FF_EXP_VRN_1
        constexpr  XDB::REG_ADDR_TYPE TG_A_FF_EXP_VRN_1 = 0x714200;
        constexpr   XDB::REG_MASK_TYPE TG_A_FF_EXP_VRN_1_TG_A_FF_EXP_VRN = 0xff;
        constexpr   int TG_A_FF_EXP_VRN_1_TG_A_FF_EXP_VRN_OFFSET = 0;
        constexpr   int TG_A_FF_EXP_VRN_1_TG_A_FF_EXP_VRN_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_B_FF_EXP_VRN_1
        constexpr  XDB::REG_ADDR_TYPE TG_B_FF_EXP_VRN_1 = 0x714280;
        constexpr   XDB::REG_MASK_TYPE TG_B_FF_EXP_VRN_1_TG_B_FF_EXP_VRN = 0xff;
        constexpr   int TG_B_FF_EXP_VRN_1_TG_B_FF_EXP_VRN_OFFSET = 0;
        constexpr   int TG_B_FF_EXP_VRN_1_TG_B_FF_EXP_VRN_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_C_FF_EXP_VRN_1
        constexpr  XDB::REG_ADDR_TYPE TG_C_FF_EXP_VRN_1 = 0x714300;
        constexpr   XDB::REG_MASK_TYPE TG_C_FF_EXP_VRN_1_TG_C_FF_EXP_VRN = 0xff;
        constexpr   int TG_C_FF_EXP_VRN_1_TG_C_FF_EXP_VRN_OFFSET = 0;
        constexpr   int TG_C_FF_EXP_VRN_1_TG_C_FF_EXP_VRN_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_D_FF_EXP_VRN_1
        constexpr  XDB::REG_ADDR_TYPE TG_D_FF_EXP_VRN_1 = 0x714380;
        constexpr   XDB::REG_MASK_TYPE TG_D_FF_EXP_VRN_1_TG_D_FF_EXP_VRN = 0xff;
        constexpr   int TG_D_FF_EXP_VRN_1_TG_D_FF_EXP_VRN_OFFSET = 0;
        constexpr   int TG_D_FF_EXP_VRN_1_TG_D_FF_EXP_VRN_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_A_FF_STB_1
        constexpr  XDB::REG_ADDR_TYPE TG_A_FF_STB_1 = 0x714400;
        constexpr   XDB::REG_MASK_TYPE TG_A_FF_STB_1_TG_A_FF_STB = 0x3f;
        constexpr   int TG_A_FF_STB_1_TG_A_FF_STB_OFFSET = 0;
        constexpr   int TG_A_FF_STB_1_TG_A_FF_STB_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_B_FF_STB_1
        constexpr  XDB::REG_ADDR_TYPE TG_B_FF_STB_1 = 0x714480;
        constexpr   XDB::REG_MASK_TYPE TG_B_FF_STB_1_TG_B_FF_STB = 0x3f;
        constexpr   int TG_B_FF_STB_1_TG_B_FF_STB_OFFSET = 0;
        constexpr   int TG_B_FF_STB_1_TG_B_FF_STB_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_C_FF_STB_1
        constexpr  XDB::REG_ADDR_TYPE TG_C_FF_STB_1 = 0x714500;
        constexpr   XDB::REG_MASK_TYPE TG_C_FF_STB_1_TG_C_FF_STB = 0x3f;
        constexpr   int TG_C_FF_STB_1_TG_C_FF_STB_OFFSET = 0;
        constexpr   int TG_C_FF_STB_1_TG_C_FF_STB_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_D_FF_STB_1
        constexpr  XDB::REG_ADDR_TYPE TG_D_FF_STB_1 = 0x714580;
        constexpr   XDB::REG_MASK_TYPE TG_D_FF_STB_1_TG_D_FF_STB = 0x3f;
        constexpr   int TG_D_FF_STB_1_TG_D_FF_STB_OFFSET = 0;
        constexpr   int TG_D_FF_STB_1_TG_D_FF_STB_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_FAIL_MX_PF_1
        constexpr  XDB::REG_ADDR_TYPE TG_FAIL_MX_PF_1 = 0x7000fc;
        constexpr   XDB::REG_MASK_TYPE TG_FAIL_MX_PF_1_TG_FAIL_MX_PF = 0xf;
        constexpr   int TG_FAIL_MX_PF_1_TG_FAIL_MX_PF_OFFSET = 0;
        constexpr   int TG_FAIL_MX_PF_1_TG_FAIL_MX_PF_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_SW_CLK_SRC_1
        constexpr  XDB::REG_ADDR_TYPE TG_SW_CLK_SRC_1 = 0x70010c;
        constexpr   XDB::REG_MASK_TYPE TG_SW_CLK_SRC_1_TG_SW_CLK_SRC = 0x1;
        constexpr   int TG_SW_CLK_SRC_1_TG_SW_CLK_SRC_OFFSET = 0;
        constexpr   int TG_SW_CLK_SRC_1_TG_SW_CLK_SRC_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_CLK10_2P5_CAL_MOD_1
        constexpr  XDB::REG_ADDR_TYPE TG_CLK10_2P5_CAL_MOD_1 = 0x7000e0;
        constexpr   XDB::REG_MASK_TYPE TG_CLK10_2P5_CAL_MOD_1_TG_CLK10_2P5_CAL_MOD = 0x1;
        constexpr   int TG_CLK10_2P5_CAL_MOD_1_TG_CLK10_2P5_CAL_MOD_OFFSET = 0;
        constexpr   int TG_CLK10_2P5_CAL_MOD_1_TG_CLK10_2P5_CAL_MOD_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_FMT_FAIL_MOD_1
        constexpr  XDB::REG_ADDR_TYPE TG_FMT_FAIL_MOD_1 = 0x7000e4;
        constexpr   XDB::REG_MASK_TYPE TG_FMT_FAIL_MOD_1_TG_A_FAIL_MOD = 0x3;
        constexpr   int TG_FMT_FAIL_MOD_1_TG_A_FAIL_MOD_OFFSET = 0;
        constexpr   int TG_FMT_FAIL_MOD_1_TG_A_FAIL_MOD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_FMT_FAIL_MOD_1_TG_B_FAIL_MOD = 0xc;
        constexpr   int TG_FMT_FAIL_MOD_1_TG_B_FAIL_MOD_OFFSET = 2;
        constexpr   int TG_FMT_FAIL_MOD_1_TG_B_FAIL_MOD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_FMT_FAIL_MOD_1_TG_C_FAIL_MOD = 0x30;
        constexpr   int TG_FMT_FAIL_MOD_1_TG_C_FAIL_MOD_OFFSET = 4;
        constexpr   int TG_FMT_FAIL_MOD_1_TG_C_FAIL_MOD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_FMT_FAIL_MOD_1_TG_D_FAIL_MOD = 0xc0;
        constexpr   int TG_FMT_FAIL_MOD_1_TG_D_FAIL_MOD_OFFSET = 6;
        constexpr   int TG_FMT_FAIL_MOD_1_TG_D_FAIL_MOD_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_CLK10_2P5_CAL_VAL_1
        constexpr  XDB::REG_ADDR_TYPE TG_CLK10_2P5_CAL_VAL_1 = 0x7000f8;
        constexpr   XDB::REG_MASK_TYPE TG_CLK10_2P5_CAL_VAL_1_TG_CLK10_2P5_CAL_VAL = 0xfffff;
        constexpr   int TG_CLK10_2P5_CAL_VAL_1_TG_CLK10_2P5_CAL_VAL_OFFSET = 0;
        constexpr   int TG_CLK10_2P5_CAL_VAL_1_TG_CLK10_2P5_CAL_VAL_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_CLK10_2P5_CAL_RDBK_1
        constexpr  XDB::REG_ADDR_TYPE TG_CLK10_2P5_CAL_RDBK_1 = 0x71c010;
        constexpr   XDB::REG_MASK_TYPE TG_CLK10_2P5_CAL_RDBK_1_TG_CLK10_2P5_CAL_RDBK = 0x1;
        constexpr   int TG_CLK10_2P5_CAL_RDBK_1_TG_CLK10_2P5_CAL_RDBK_OFFSET = 0;
        constexpr   int TG_CLK10_2P5_CAL_RDBK_1_TG_CLK10_2P5_CAL_RDBK_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_CLK10_2P5_CAL_CNTR_1
        constexpr  XDB::REG_ADDR_TYPE TG_CLK10_2P5_CAL_CNTR_1 = 0x7000f4;
        constexpr   XDB::REG_MASK_TYPE TG_CLK10_2P5_CAL_CNTR_1_TG_CLK10_2P5_CAL_CNTR = 0xff;
        constexpr   int TG_CLK10_2P5_CAL_CNTR_1_TG_CLK10_2P5_CAL_CNTR_OFFSET = 0;
        constexpr   int TG_CLK10_2P5_CAL_CNTR_1_TG_CLK10_2P5_CAL_CNTR_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::TG_EVEN_ODD_CH_MX_MOD_1
        constexpr  XDB::REG_ADDR_TYPE TG_EVEN_ODD_CH_MX_MOD_1 = 0x7000f0;
        constexpr   XDB::REG_MASK_TYPE TG_EVEN_ODD_CH_MX_MOD_1_TG_DRV_MX_IN_EN = 0x1;
        constexpr   int TG_EVEN_ODD_CH_MX_MOD_1_TG_DRV_MX_IN_EN_OFFSET = 0;
        constexpr   int TG_EVEN_ODD_CH_MX_MOD_1_TG_DRV_MX_IN_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_EVEN_ODD_CH_MX_MOD_1_TG_DRV_MX_OUT_EN = 0x2;
        constexpr   int TG_EVEN_ODD_CH_MX_MOD_1_TG_DRV_MX_OUT_EN_OFFSET = 1;
        constexpr   int TG_EVEN_ODD_CH_MX_MOD_1_TG_DRV_MX_OUT_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_EVEN_ODD_CH_MX_MOD_1_TG_EXP_MX_IN_EN = 0x4;
        constexpr   int TG_EVEN_ODD_CH_MX_MOD_1_TG_EXP_MX_IN_EN_OFFSET = 2;
        constexpr   int TG_EVEN_ODD_CH_MX_MOD_1_TG_EXP_MX_IN_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_EVEN_ODD_CH_MX_MOD_1_TG_EXP_MX_OUT_EN = 0x8;
        constexpr   int TG_EVEN_ODD_CH_MX_MOD_1_TG_EXP_MX_OUT_EN_OFFSET = 3;
        constexpr   int TG_EVEN_ODD_CH_MX_MOD_1_TG_EXP_MX_OUT_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TG_EVEN_ODD_CH_MX_MOD_1_TG_DRV_TO_PAD_DIS = 0x10;
        constexpr   int TG_EVEN_ODD_CH_MX_MOD_1_TG_DRV_TO_PAD_DIS_OFFSET = 4;
        constexpr   int TG_EVEN_ODD_CH_MX_MOD_1_TG_DRV_TO_PAD_DIS_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::PG_MD_DDUT_1
        constexpr  XDB::REG_ADDR_TYPE PG_MD_DDUT_1 = 0x780000;
        constexpr   XDB::REG_MASK_TYPE PG_MD_DDUT_1_PG_MD_DDUT = 0xff;
        constexpr   int PG_MD_DDUT_1_PG_MD_DDUT_OFFSET = 0;
        constexpr   int PG_MD_DDUT_1_PG_MD_DDUT_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::PG_BLK_CNTR_SEL1_1
        constexpr  XDB::REG_ADDR_TYPE PG_BLK_CNTR_SEL1_1 = 0x71c00c;
        constexpr   XDB::REG_MASK_TYPE PG_BLK_CNTR_SEL1_1_PG_BLK_CNTR_SEL1 = 0x1f;
        constexpr   int PG_BLK_CNTR_SEL1_1_PG_BLK_CNTR_SEL1_OFFSET = 0;
        constexpr   int PG_BLK_CNTR_SEL1_1_PG_BLK_CNTR_SEL1_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::PG_BLK_FAIL_CFG0_1
        constexpr  XDB::REG_ADDR_TYPE PG_BLK_FAIL_CFG0_1 = 0x71c024;
        constexpr   XDB::REG_MASK_TYPE PG_BLK_FAIL_CFG0_1_PG_BLK_FAIL_CFG0 = 0xf;
        constexpr   int PG_BLK_FAIL_CFG0_1_PG_BLK_FAIL_CFG0_OFFSET = 0;
        constexpr   int PG_BLK_FAIL_CFG0_1_PG_BLK_FAIL_CFG0_RESET = 0x0;
        // Definitions for OMNIH_OMNIH::PG_BLK_FAIL_CFG1_1
        constexpr  XDB::REG_ADDR_TYPE PG_BLK_FAIL_CFG1_1 = 0x71c028;
        constexpr   XDB::REG_MASK_TYPE PG_BLK_FAIL_CFG1_1_PG_BLK_FAIL_CFG1 = 0xf;
        constexpr   int PG_BLK_FAIL_CFG1_1_PG_BLK_FAIL_CFG1_OFFSET = 0;
        constexpr   int PG_BLK_FAIL_CFG1_1_PG_BLK_FAIL_CFG1_RESET = 0x0;
        // End Module OMNIH
#ifdef INSTALL_REGTABLE
        void installRegTable(XDB::RegisterTable *tbl) {
            XDB::RegisterTable &myRegs = tbl->addLevel("DPIN96_OMNI");
            // Module OMNIL_0
            myRegs.add(new XDB::RegisterInfo("OM_CH_REG_0", OM_CH_REG_0, 0, 0x1fff));
            myRegs.add(new XDB::RegisterInfo("OM_DUM_0", OM_DUM_0, 0, 0xffffffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(OM_DUM_0_OM_DUM), static_cast<unsigned int>(OM_DUM_0_OM_DUM), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("OM_INV_RD_0", OM_INV_RD_0, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("OM_PG_STOP_0", OM_PG_STOP_0, 0, 0x1),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(OM_PG_STOP_0_OM_PG_STOP), static_cast<unsigned int>(OM_PG_STOP_0_OM_PG_STOP), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("OM_PG_STRT_0", OM_PG_STRT_0, 0, 0x1),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(OM_PG_STRT_0_OM_PG_STRT), static_cast<unsigned int>(OM_PG_STRT_0_OM_PG_STRT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("OM_VP_RAM0_0", OM_VP_RAM0_0, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("OM_VP_RAM1_0", OM_VP_RAM1_0, 0, 0x3ffffff));
            myRegs.add(new XDB::RegisterInfo("PG_ANC_ACML_OVFL_0", PG_ANC_ACML_OVFL_0, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_ANC_ACML_RAM_0", PG_ANC_ACML_RAM_0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_ANC_ACML_RAM_ADDR_0", PG_ANC_ACML_RAM_ADDR_0, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("PG_ANC_BSY_BACK_DEL_0", PG_ANC_BSY_BACK_DEL_0, 0, 0x1f));
            myRegs.add(new XDB::RegisterInfo("PG_ANC_BSY_BACK_OUT_DEL_0", PG_ANC_BSY_BACK_OUT_DEL_0, 0, 0x1f));
            myRegs.add(new XDB::RegisterInfo("PG_ANC_BSY_CLCT_0", PG_ANC_BSY_CLCT_0, 0, 0x1f));
            myRegs.add(new XDB::RegisterInfo("PG_ANC_BSY_DEL_0", PG_ANC_BSY_DEL_0, 0, 0x1f));
            myRegs.add(new XDB::RegisterInfo("PG_ANC_BSY_END_0", PG_ANC_BSY_END_0, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_ANC_BSY_IN_BACK_REG_0", PG_ANC_BSY_IN_BACK_REG_0, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_ANC_BSY_IN_DEL_0", PG_ANC_BSY_IN_DEL_0, 0, 0x1f));
            myRegs.add(new XDB::RegisterInfo("PG_ANC_BSY_OUT_REG_0", PG_ANC_BSY_OUT_REG_0, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_ARM_ADD_M_CMP0_0", PG_ARM_ADD_M_CMP0_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_ARM_ADD_M_CMP1_0", PG_ARM_ADD_M_CMP1_0, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("PG_ARM_ADD_M_EN_0", PG_ARM_ADD_M_EN_0, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_ARM_ADD_N_CMP0_0", PG_ARM_ADD_N_CMP0_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_ARM_ADD_N_CMP1_0", PG_ARM_ADD_N_CMP1_0, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("PG_ARM_ADD_N_EN_0", PG_ARM_ADD_N_EN_0, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_ARM_CYC_CMP_0", PG_ARM_CYC_CMP_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_ARM_CYC_EN_0", PG_ARM_CYC_EN_0, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_ARM_DAT_M_CMP0_0", PG_ARM_DAT_M_CMP0_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_ARM_DAT_M_CMP1_0", PG_ARM_DAT_M_CMP1_0, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("PG_ARM_DAT_M_EN_0", PG_ARM_DAT_M_EN_0, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_ARM_DAT_N_CMP0_0", PG_ARM_DAT_N_CMP0_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_ARM_DAT_N_CMP1_0", PG_ARM_DAT_N_CMP1_0, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("PG_ARM_DAT_N_EN_0", PG_ARM_DAT_N_EN_0, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_ARM_LC0_CMP_0", PG_ARM_LC0_CMP_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_ARM_LC0_EN_0", PG_ARM_LC0_EN_0, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_ARM_LC1_CMP_0", PG_ARM_LC1_CMP_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_ARM_LC1_EN_0", PG_ARM_LC1_EN_0, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_ARM_LC2_CMP_0", PG_ARM_LC2_CMP_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_ARM_LC2_EN_0", PG_ARM_LC2_EN_0, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_ARM_LC3_CMP_0", PG_ARM_LC3_CMP_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_ARM_LC3_EN_0", PG_ARM_LC3_EN_0, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_ARM_LVM_ADD_CMP_0", PG_ARM_LVM_ADD_CMP_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_ARM_LVM_ADD_EN_0", PG_ARM_LVM_ADD_EN_0, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_ARM_LVM_CYC_CMP_0", PG_ARM_LVM_CYC_CMP_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_ARM_LVM_CYC_EN_0", PG_ARM_LVM_CYC_EN_0, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_ARM_MAT_CMP_0", PG_ARM_MAT_CMP_0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_ARM_MAT_EN_0", PG_ARM_MAT_EN_0, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_ARM_MOD_0", PG_ARM_MOD_0, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_ARM_REF_CMP_0", PG_ARM_REF_CMP_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_ARM_REF_EN_0", PG_ARM_REF_EN_0, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_ARM_RPT_CMP_0", PG_ARM_RPT_CMP_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_ARM_RPT_EN_0", PG_ARM_RPT_EN_0, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_ARM_STK_CMP_0", PG_ARM_STK_CMP_0, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("PG_ARM_STK_EN_0", PG_ARM_STK_EN_0, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_ARM_URAM_CMP_0", PG_ARM_URAM_CMP_0, 0, 0x7ff));
            myRegs.add(new XDB::RegisterInfo("PG_ARM_URAM_EN_0", PG_ARM_URAM_EN_0, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_BAD_BLK_RAM0_0", PG_BAD_BLK_RAM0_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_BAD_BLK_RAM1_0", PG_BAD_BLK_RAM1_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_BLK_CNTR_SEL0_0", PG_BLK_CNTR_SEL0_0, 0, 0x1f));
            myRegs.add(new XDB::RegisterInfo("PG_BLK_MD_EN_0", PG_BLK_MD_EN_0, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_BLK_PFSF_SEL_0", PG_BLK_PFSF_SEL_0, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_BRA_COND0_0", PG_BRA_COND0_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_BRA_COND1_0", PG_BRA_COND1_0, 0, 0x7));
            myRegs.add(new XDB::RegisterInfo("PG_CG_AX_0", PG_CG_AX_0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_AY_0", PG_CG_AY_0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_AZ_0", PG_CG_AZ_0, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_BX_0", PG_CG_BX_0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_BY_0", PG_CG_BY_0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_BZ_0", PG_CG_BZ_0, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_CMP_AX_0", PG_CG_CMP_AX_0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_CMP_AY_0", PG_CG_CMP_AY_0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_CMP_AZ_0", PG_CG_CMP_AZ_0, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_CMP_BX_0", PG_CG_CMP_BX_0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_CMP_BY_0", PG_CG_CMP_BY_0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_CMP_BZ_0", PG_CG_CMP_BZ_0, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_CMP_CX_0", PG_CG_CMP_CX_0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_CMP_CY_0", PG_CG_CMP_CY_0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_CMP_CZ_0", PG_CG_CMP_CZ_0, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_CMP_DX_0", PG_CG_CMP_DX_0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_CMP_DY_0", PG_CG_CMP_DY_0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_CMP_DZ_0", PG_CG_CMP_DZ_0, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_CMP_EX_0", PG_CG_CMP_EX_0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_CMP_EY_0", PG_CG_CMP_EY_0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_CMP_EZ_0", PG_CG_CMP_EZ_0, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_CMP_FX_0", PG_CG_CMP_FX_0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_CMP_FY_0", PG_CG_CMP_FY_0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_CMP_FZ_0", PG_CG_CMP_FZ_0, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_CX_0", PG_CG_CX_0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_CY_0", PG_CG_CY_0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_CZ_0", PG_CG_CZ_0, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_DX_0", PG_CG_DX_0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_DY_0", PG_CG_DY_0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_DZ_0", PG_CG_DZ_0, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_EN_AX_0", PG_CG_EN_AX_0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_EN_AY_0", PG_CG_EN_AY_0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_EN_AZ_0", PG_CG_EN_AZ_0, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_EN_BX_0", PG_CG_EN_BX_0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_EN_BY_0", PG_CG_EN_BY_0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_EN_BZ_0", PG_CG_EN_BZ_0, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_EN_CX_0", PG_CG_EN_CX_0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_EN_CY_0", PG_CG_EN_CY_0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_EN_CZ_0", PG_CG_EN_CZ_0, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_EN_DX_0", PG_CG_EN_DX_0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_EN_DY_0", PG_CG_EN_DY_0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_EN_DZ_0", PG_CG_EN_DZ_0, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_EN_EX_0", PG_CG_EN_EX_0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_EN_EY_0", PG_CG_EN_EY_0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_EN_EZ_0", PG_CG_EN_EZ_0, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_EN_FX_0", PG_CG_EN_FX_0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_EN_FY_0", PG_CG_EN_FY_0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_EN_FZ_0", PG_CG_EN_FZ_0, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_EX_0", PG_CG_EX_0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_EY_0", PG_CG_EY_0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_EZ_0", PG_CG_EZ_0, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_FX_0", PG_CG_FX_0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_FY_0", PG_CG_FY_0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_FZ_0", PG_CG_FZ_0, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_IDX_AX_0", PG_CG_IDX_AX_0, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("PG_CG_IDX_AY_0", PG_CG_IDX_AY_0, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("PG_CG_IDX_AZ_0", PG_CG_IDX_AZ_0, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("PG_CG_IDX_BX_0", PG_CG_IDX_BX_0, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("PG_CG_IDX_BY_0", PG_CG_IDX_BY_0, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("PG_CG_IDX_BZ_0", PG_CG_IDX_BZ_0, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("PG_CG_IDX_CX_0", PG_CG_IDX_CX_0, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("PG_CG_IDX_CY_0", PG_CG_IDX_CY_0, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("PG_CG_IDX_CZ_0", PG_CG_IDX_CZ_0, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("PG_CG_IDX_DX_0", PG_CG_IDX_DX_0, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("PG_CG_IDX_DY_0", PG_CG_IDX_DY_0, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("PG_CG_IDX_DZ_0", PG_CG_IDX_DZ_0, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("PG_CG_IDX_EX_0", PG_CG_IDX_EX_0, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("PG_CG_IDX_EY_0", PG_CG_IDX_EY_0, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("PG_CG_IDX_EZ_0", PG_CG_IDX_EZ_0, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("PG_CG_IDX_FX_0", PG_CG_IDX_FX_0, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("PG_CG_IDX_FY_0", PG_CG_IDX_FY_0, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("PG_CG_IDX_FZ_0", PG_CG_IDX_FZ_0, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("PG_CG_PRE_AX_0", PG_CG_PRE_AX_0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_PRE_AY_0", PG_CG_PRE_AY_0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_PRE_AZ_0", PG_CG_PRE_AZ_0, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_PRE_BX_0", PG_CG_PRE_BX_0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_PRE_BY_0", PG_CG_PRE_BY_0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_PRE_BZ_0", PG_CG_PRE_BZ_0, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_PRE_CX_0", PG_CG_PRE_CX_0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_PRE_CY_0", PG_CG_PRE_CY_0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_PRE_CZ_0", PG_CG_PRE_CZ_0, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_PRE_DX_0", PG_CG_PRE_DX_0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_PRE_DY_0", PG_CG_PRE_DY_0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_PRE_DZ_0", PG_CG_PRE_DZ_0, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_PRE_EX_0", PG_CG_PRE_EX_0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_PRE_EY_0", PG_CG_PRE_EY_0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_PRE_EZ_0", PG_CG_PRE_EZ_0, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_PRE_FX_0", PG_CG_PRE_FX_0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_PRE_FY_0", PG_CG_PRE_FY_0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_PRE_FZ_0", PG_CG_PRE_FZ_0, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("PG_CLR_FLG0_0", PG_CLR_FLG0_0, 0, 0xffffffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(PG_CLR_FLG0_0_PG_CLR_FLG0), static_cast<unsigned int>(PG_CLR_FLG0_0_PG_CLR_FLG0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("PG_CLR_FLG1_0", PG_CLR_FLG1_0, 0, 0xff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(PG_CLR_FLG1_0_PG_CLR_FLG1), static_cast<unsigned int>(PG_CLR_FLG1_0_PG_CLR_FLG1), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("PG_COM_RAM0_0", PG_COM_RAM0_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_COM_RAM1_0", PG_COM_RAM1_0, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("PG_COM_RAM_ADD_CNTR_0", PG_COM_RAM_ADD_CNTR_0, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("PG_CYC_CMP_0", PG_CYC_CMP_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_CYC_CMP_STOP_EN_0", PG_CYC_CMP_STOP_EN_0, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_CYC_CNTR_0", PG_CYC_CNTR_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_CYC_MOD_0", PG_CYC_MOD_0, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_DBG_CMP_0", PG_DBG_CMP_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_DBG_MOD_0", PG_DBG_MOD_0, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("PG_DBM_ADD_MAX_0", PG_DBM_ADD_MAX_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_DBM_ADD_MIN_0", PG_DBM_ADD_MIN_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_DBM_ADD_MX_0", PG_DBM_ADD_MX_0, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("PG_DBM_ADD_SRC_0", PG_DBM_ADD_SRC_0, 0, 0x3));
            myRegs.add(new XDB::RegisterInfo("PG_DB_DRV_EM_BTM_IN_0", PG_DB_DRV_EM_BTM_IN_0, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_DB_DRV_EM_BTM_OUT_0", PG_DB_DRV_EM_BTM_OUT_0, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_DB_DRV_EM_TOP_IN_0", PG_DB_DRV_EM_TOP_IN_0, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_DB_DRV_EM_TOP_OUT_0", PG_DB_DRV_EM_TOP_OUT_0, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_DEL_MX_0", PG_DEL_MX_0, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("PG_DG_MX_COIN_IN_X_M_0", PG_DG_MX_COIN_IN_X_M_0, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("PG_DG_MX_COIN_IN_X_N_0", PG_DG_MX_COIN_IN_X_N_0, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("PG_DG_MX_COIN_IN_Y_M_0", PG_DG_MX_COIN_IN_Y_M_0, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("PG_DG_MX_COIN_IN_Y_N_0", PG_DG_MX_COIN_IN_Y_N_0, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("PG_DG_MX_IN_J_M_0", PG_DG_MX_IN_J_M_0, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("PG_DG_MX_IN_J_N_0", PG_DG_MX_IN_J_N_0, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("PG_DG_MX_IN_K_M_0", PG_DG_MX_IN_K_M_0, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("PG_DG_MX_IN_K_N_0", PG_DG_MX_IN_K_N_0, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("PG_DG_RAM0_M_0", PG_DG_RAM0_M_0, 0, 0x3ffff));
            myRegs.add(new XDB::RegisterInfo("PG_DG_RAM0_N_0", PG_DG_RAM0_N_0, 0, 0x3ffff));
            myRegs.add(new XDB::RegisterInfo("PG_DG_RAM1_M_0", PG_DG_RAM1_M_0, 0, 0x3ffff));
            myRegs.add(new XDB::RegisterInfo("PG_DG_RAM1_N_0", PG_DG_RAM1_N_0, 0, 0x3ffff));
            myRegs.add(new XDB::RegisterInfo("PG_DG_RAM2_M_0", PG_DG_RAM2_M_0, 0, 0x3ffff));
            myRegs.add(new XDB::RegisterInfo("PG_DG_RAM2_N_0", PG_DG_RAM2_N_0, 0, 0x3ffff));
            myRegs.add(new XDB::RegisterInfo("PG_DG_RAM3_M_0", PG_DG_RAM3_M_0, 0, 0x3ffff));
            myRegs.add(new XDB::RegisterInfo("PG_DG_RAM3_N_0", PG_DG_RAM3_N_0, 0, 0x3ffff));
            myRegs.add(new XDB::RegisterInfo("PG_DG_RAM4_M_0", PG_DG_RAM4_M_0, 0, 0x3ffff));
            myRegs.add(new XDB::RegisterInfo("PG_DG_RAM4_N_0", PG_DG_RAM4_N_0, 0, 0x3ffff));
            myRegs.add(new XDB::RegisterInfo("PG_DG_RAM5_M_0", PG_DG_RAM5_M_0, 0, 0x3ffff));
            myRegs.add(new XDB::RegisterInfo("PG_DG_RAM5_N_0", PG_DG_RAM5_N_0, 0, 0x3ffff));
            myRegs.add(new XDB::RegisterInfo("PG_DG_RAM6_M_0", PG_DG_RAM6_M_0, 0, 0xf7e000));
            myRegs.add(new XDB::RegisterInfo("PG_DG_RAM6_N_0", PG_DG_RAM6_N_0, 0, 0xf7e000));
            myRegs.add(new XDB::RegisterInfo("PG_DG_RAM7_M_0", PG_DG_RAM7_M_0, 0, 0x3ffff));
            myRegs.add(new XDB::RegisterInfo("PG_DG_RAM7_N_0", PG_DG_RAM7_N_0, 0, 0x3ffff));
            myRegs.add(new XDB::RegisterInfo("PG_DG_RAM8_M_0", PG_DG_RAM8_M_0, 0, 0x3ffff));
            myRegs.add(new XDB::RegisterInfo("PG_DG_RAM8_N_0", PG_DG_RAM8_N_0, 0, 0x3ffff));
            myRegs.add(new XDB::RegisterInfo("PG_DRAM_BSY_BACK_DEL_0", PG_DRAM_BSY_BACK_DEL_0, 0, 0x1f));
            myRegs.add(new XDB::RegisterInfo("PG_DRAM_BSY_BACK_OUT_DEL_0", PG_DRAM_BSY_BACK_OUT_DEL_0, 0, 0x1f));
            myRegs.add(new XDB::RegisterInfo("PG_DRAM_BSY_CLCT_0", PG_DRAM_BSY_CLCT_0, 0, 0x1f));
            myRegs.add(new XDB::RegisterInfo("PG_DRAM_BSY_DEL_0", PG_DRAM_BSY_DEL_0, 0, 0x1f));
            myRegs.add(new XDB::RegisterInfo("PG_DRAM_BSY_END_0", PG_DRAM_BSY_END_0, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_DRAM_BSY_IN_BACK_REG_0", PG_DRAM_BSY_IN_BACK_REG_0, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_DRAM_BSY_IN_DEL_0", PG_DRAM_BSY_IN_DEL_0, 0, 0x1f));
            myRegs.add(new XDB::RegisterInfo("PG_DRAM_BSY_OUT_REG_0", PG_DRAM_BSY_OUT_REG_0, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_ECR_ADD_FF_0", PG_ECR_ADD_FF_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_ECR_ADD_MAX_0", PG_ECR_ADD_MAX_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_ECR_ADD_MIN_0", PG_ECR_ADD_MIN_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_ECR_ADD_MX_0", PG_ECR_ADD_MX_0, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("PG_ECR_ADD_SRC_0", PG_ECR_ADD_SRC_0, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_EM0_ALT_DAT_MOD_0", PG_EM0_ALT_DAT_MOD_0, 0, 0x7));
            myRegs.add(new XDB::RegisterInfo("PG_EM0_DB_FF_AM_0", PG_EM0_DB_FF_AM_0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_EM0_DB_FF_A_0", PG_EM0_DB_FF_A_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_EM0_DB_FF_BM_0", PG_EM0_DB_FF_BM_0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_EM0_DB_FF_B_0", PG_EM0_DB_FF_B_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_EM0_DB_FF_ES_0", PG_EM0_DB_FF_ES_0, 0, 0x7ffff));
            myRegs.add(new XDB::RegisterInfo("PG_EM0_MAIN_DAT_MOD_0", PG_EM0_MAIN_DAT_MOD_0, 0, 0x7));
            myRegs.add(new XDB::RegisterInfo("PG_EM1_ALT_DAT_MOD_0", PG_EM1_ALT_DAT_MOD_0, 0, 0x7));
            myRegs.add(new XDB::RegisterInfo("PG_EM1_DB_FF_CM_0", PG_EM1_DB_FF_CM_0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_EM1_DB_FF_C_0", PG_EM1_DB_FF_C_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_EM1_DB_FF_DM_0", PG_EM1_DB_FF_DM_0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_EM1_DB_FF_D_0", PG_EM1_DB_FF_D_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_EM1_DB_FF_ES_0", PG_EM1_DB_FF_ES_0, 0, 0x7ffff));
            myRegs.add(new XDB::RegisterInfo("PG_EM1_MAIN_DAT_MOD_0", PG_EM1_MAIN_DAT_MOD_0, 0, 0x7));
            myRegs.add(new XDB::RegisterInfo("PG_EM_ACT0_0", PG_EM_ACT0_0, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_EM_ACT1_0", PG_EM_ACT1_0, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_EM_ACT2_0", PG_EM_ACT2_0, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_EM_ACT3_0", PG_EM_ACT3_0, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_EM_ALT_ADD_MOD_0", PG_EM_ALT_ADD_MOD_0, 0, 0x7));
            myRegs.add(new XDB::RegisterInfo("PG_EM_FF_DAT_MX0_0", PG_EM_FF_DAT_MX0_0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_EM_FF_DAT_MX1_0", PG_EM_FF_DAT_MX1_0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_EM_FF_DAT_MX2_0", PG_EM_FF_DAT_MX2_0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_EM_FF_DAT_MX3_0", PG_EM_FF_DAT_MX3_0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_EM_FF_ES_MX0_0", PG_EM_FF_ES_MX0_0, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_EM_FF_ES_MX1_0", PG_EM_FF_ES_MX1_0, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_EM_FF_ES_MX2_0", PG_EM_FF_ES_MX2_0, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_EM_FF_ES_MX3_0", PG_EM_FF_ES_MX3_0, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_EM_MAIN_ADD_MOD_0", PG_EM_MAIN_ADD_MOD_0, 0, 0x7));
            myRegs.add(new XDB::RegisterInfo("PG_EM_PRT_PSV0_0", PG_EM_PRT_PSV0_0, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("PG_EM_PRT_PSV1_0", PG_EM_PRT_PSV1_0, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("PG_EM_PRT_PSV2_0", PG_EM_PRT_PSV2_0, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("PG_EM_PRT_PSV3_0", PG_EM_PRT_PSV3_0, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("PG_ERL_FF_LC0_0", PG_ERL_FF_LC0_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_ERL_FF_LC1_0", PG_ERL_FF_LC1_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_ERL_FF_LC2_0", PG_ERL_FF_LC2_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_ERL_FF_LC3_0", PG_ERL_FF_LC3_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_ERL_FF_LVM_ADD_0", PG_ERL_FF_LVM_ADD_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_ERL_FF_LVM_CYC_0", PG_ERL_FF_LVM_CYC_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_ERL_FF_MAT_URAM_0", PG_ERL_FF_MAT_URAM_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_ERL_FF_REF_0", PG_ERL_FF_REF_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_ERL_FF_RPT_0", PG_ERL_FF_RPT_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_FLG0_0", PG_FLG0_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_FLG1_0", PG_FLG1_0, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("PG_FLG_DEL_SEL_0", PG_FLG_DEL_SEL_0, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("PG_FLG_EN0_0", PG_FLG_EN0_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_FLG_EN1_0", PG_FLG_EN1_0, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("PG_HST_ADD_0", PG_HST_ADD_0, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("PG_HST_CYC_CNTR_0", PG_HST_CYC_CNTR_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_HST_LC0_0", PG_HST_LC0_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_HST_LC1_0", PG_HST_LC1_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_HST_LC2_0", PG_HST_LC2_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_HST_LC3_0", PG_HST_LC3_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_HST_LVM_ADD_0", PG_HST_LVM_ADD_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_HST_LVM_CYC_0", PG_HST_LVM_CYC_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_HST_MOD_SOF_0", PG_HST_MOD_SOF_0, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_HST_MOD_STV_0", PG_HST_MOD_STV_0, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_HST_OVER_0", PG_HST_OVER_0, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("PG_HST_RAM_ALL_0", PG_HST_RAM_ALL_0, 0, 0xffffffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(PG_HST_RAM_ALL_0_PG_HST_RAM_ALL), static_cast<unsigned int>(PG_HST_RAM_ALL_0_PG_HST_RAM_ALL), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("PG_HST_REF_0", PG_HST_REF_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_HST_RPT_0", PG_HST_RPT_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_HST_STOP_CNTR_0", PG_HST_STOP_CNTR_0, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("PG_IN_ANC_BSY_0", PG_IN_ANC_BSY_0, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_IN_ANC_FAIL_0", PG_IN_ANC_FAIL_0, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_IN_DRAM_BSY_0", PG_IN_DRAM_BSY_0, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_IN_EM0_A_DAT_0", PG_IN_EM0_A_DAT_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_IN_EM0_A_DAT_EN_0", PG_IN_EM0_A_DAT_EN_0, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_IN_EM0_A_DAT_MS_0", PG_IN_EM0_A_DAT_MS_0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_IN_EM0_B_DAT_0", PG_IN_EM0_B_DAT_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_IN_EM0_B_DAT_EN_0", PG_IN_EM0_B_DAT_EN_0, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_IN_EM0_B_DAT_MS_0", PG_IN_EM0_B_DAT_MS_0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_IN_EM0_ECR_FLG_0", PG_IN_EM0_ECR_FLG_0, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_IN_EM0_ES_EXT_0", PG_IN_EM0_ES_EXT_0, 0, 0x7ffff));
            myRegs.add(new XDB::RegisterInfo("PG_IN_EM1_C_DAT_0", PG_IN_EM1_C_DAT_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_IN_EM1_C_DAT_EN_0", PG_IN_EM1_C_DAT_EN_0, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_IN_EM1_C_DAT_MS_0", PG_IN_EM1_C_DAT_MS_0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_IN_EM1_D_DAT_0", PG_IN_EM1_D_DAT_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_IN_EM1_D_DAT_EN_0", PG_IN_EM1_D_DAT_EN_0, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_IN_EM1_D_DAT_MS_0", PG_IN_EM1_D_DAT_MS_0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_IN_EM1_ECR_FLG_0", PG_IN_EM1_ECR_FLG_0, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_IN_EM1_ES_EXT_0", PG_IN_EM1_ES_EXT_0, 0, 0x7ffff));
            myRegs.add(new XDB::RegisterInfo("PG_IR_MSK0_0", PG_IR_MSK0_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_IR_MSK1_0", PG_IR_MSK1_0, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("PG_IR_MSKG_0", PG_IR_MSKG_0, 0, 0x7));
            myRegs.add(new XDB::RegisterInfo("PG_IR_OUT_0", PG_IR_OUT_0, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("PG_IR_REG_0", PG_IR_REG_0, 0, 0x7));
            myRegs.add(new XDB::RegisterInfo("PG_K2_XA_0", PG_K2_XA_0, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_LC0_0", PG_LC0_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_LC1_0", PG_LC1_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_LC2_0", PG_LC2_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_LC3_0", PG_LC3_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_LT_FF_CYC_CNTR_0", PG_LT_FF_CYC_CNTR_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_LT_FF_DAT0_0", PG_LT_FF_DAT0_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_LT_FF_DAT1_0", PG_LT_FF_DAT1_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_LT_FF_DAT2_0", PG_LT_FF_DAT2_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_LT_FF_DAT3_0", PG_LT_FF_DAT3_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_LT_FF_DAT4_0", PG_LT_FF_DAT4_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_LT_FF_LC0_0", PG_LT_FF_LC0_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_LT_FF_LC1_0", PG_LT_FF_LC1_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_LT_FF_LC2_0", PG_LT_FF_LC2_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_LT_FF_LC3_0", PG_LT_FF_LC3_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_LT_FF_LVM_ADD_0", PG_LT_FF_LVM_ADD_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_LT_FF_LVM_CYC_0", PG_LT_FF_LVM_CYC_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_LT_FF_MAT_URAM_0", PG_LT_FF_MAT_URAM_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_LT_FF_REF_0", PG_LT_FF_REF_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_LT_FF_RPT_0", PG_LT_FF_RPT_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_LVM_ADD_MAX_0", PG_LVM_ADD_MAX_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_LVM_ADD_MIN_0", PG_LVM_ADD_MIN_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_MAT_FF_EARLY_0", PG_MAT_FF_EARLY_0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_MAT_FF_LATE_0", PG_MAT_FF_LATE_0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_MD_CFG0_0", PG_MD_CFG0_0, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("PG_MD_CFG1_0", PG_MD_CFG1_0, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("PG_MD_DF_INV_0", PG_MD_DF_INV_0, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("PG_MD_DUT_EN_0", PG_MD_DUT_EN_0, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("PG_MD_FDUT_0", PG_MD_FDUT_0, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("PG_MD_LD_SEL_0", PG_MD_LD_SEL_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_MD_MX_DUT0_0", PG_MD_MX_DUT0_0, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("PG_MD_MX_DUT1_0", PG_MD_MX_DUT1_0, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("PG_MD_MX_DUT2_0", PG_MD_MX_DUT2_0, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("PG_MD_MX_DUT3_0", PG_MD_MX_DUT3_0, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("PG_MD_MX_DUT4_0", PG_MD_MX_DUT4_0, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("PG_MD_MX_DUT5_0", PG_MD_MX_DUT5_0, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("PG_MD_MX_DUT6_0", PG_MD_MX_DUT6_0, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("PG_MD_MX_DUT7_0", PG_MD_MX_DUT7_0, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("PG_MD_MX_IGNF_0", PG_MD_MX_IGNF_0, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("PG_MD_MX_WE_0", PG_MD_MX_WE_0, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("PG_MD_PFSF_SEL_0", PG_MD_PFSF_SEL_0, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_MD_RST_EN_0", PG_MD_RST_EN_0, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_MD_STOP_EN_0", PG_MD_STOP_EN_0, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_OUT_EM0_ADD_0", PG_OUT_EM0_ADD_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_OUT_EM0_ADD_ALT_0", PG_OUT_EM0_ADD_ALT_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_OUT_EM0_BDIR_A_0", PG_OUT_EM0_BDIR_A_0, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_OUT_EM0_BDIR_B_0", PG_OUT_EM0_BDIR_B_0, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_OUT_EM0_CH_1_SF_0", PG_OUT_EM0_CH_1_SF_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_OUT_EM0_CH_1_SF_MS_0", PG_OUT_EM0_CH_1_SF_MS_0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_OUT_EM0_CH_2_SF_0", PG_OUT_EM0_CH_2_SF_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_OUT_EM0_CH_2_SF_MS_0", PG_OUT_EM0_CH_2_SF_MS_0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_OUT_EM1_BDIR_C_0", PG_OUT_EM1_BDIR_C_0, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_OUT_EM1_BDIR_D_0", PG_OUT_EM1_BDIR_D_0, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_OUT_EM1_CH_1_SF_0", PG_OUT_EM1_CH_1_SF_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_OUT_EM1_CH_1_SF_MS_0", PG_OUT_EM1_CH_1_SF_MS_0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_OUT_EM1_CH_2_SF_0", PG_OUT_EM1_CH_2_SF_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_OUT_EM1_CH_2_SF_MS_0", PG_OUT_EM1_CH_2_SF_MS_0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_OUT_EM_ALT_XFR2_0", PG_OUT_EM_ALT_XFR2_0, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_OUT_EM_ALT_XFR_0", PG_OUT_EM_ALT_XFR_0, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_OUT_EM_DRAM_STRT_0", PG_OUT_EM_DRAM_STRT_0, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_OUT_EM_MEM_SEL_0", PG_OUT_EM_MEM_SEL_0, 0, 0x7));
            myRegs.add(new XDB::RegisterInfo("PG_OUT_EM_XFR2_0", PG_OUT_EM_XFR2_0, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_OUT_EM_XFR_0", PG_OUT_EM_XFR_0, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_OUT_FLG_DEL_0", PG_OUT_FLG_DEL_0, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("PG_PF_END_0", PG_PF_END_0, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_PF_STRT_0", PG_PF_STRT_0, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_RAM_SUB_RTN_STCK_0", PG_RAM_SUB_RTN_STCK_0, 0, 0x7ff));
            myRegs.add(new XDB::RegisterInfo("PG_REF_ADD_0", PG_REF_ADD_0, 0, 0x7ff));
            myRegs.add(new XDB::RegisterInfo("PG_REF_HI16_0", PG_REF_HI16_0, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_REF_MOD_0", PG_REF_MOD_0, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_REF_PRE_0", PG_REF_PRE_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_RPT_0", PG_RPT_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_SCOP_MX_0", PG_SCOP_MX_0, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("PG_SCR_DB_MX_DAT_MX_0", PG_SCR_DB_MX_DAT_MX_0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_SCR_DB_MX_DAT_MY_0", PG_SCR_DB_MX_DAT_MY_0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_SCR_DB_MX_DAT_MZ_0", PG_SCR_DB_MX_DAT_MZ_0, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("PG_SCR_DB_MX_DAT_NX_0", PG_SCR_DB_MX_DAT_NX_0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_SCR_DB_MX_DAT_NY_0", PG_SCR_DB_MX_DAT_NY_0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_SCR_DB_MX_DAT_NZ_0", PG_SCR_DB_MX_DAT_NZ_0, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("PG_SCR_DB_MX_EN_M_0", PG_SCR_DB_MX_EN_M_0, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_SCR_DB_MX_EN_N_0", PG_SCR_DB_MX_EN_N_0, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_SCR_MX_MA_0", PG_SCR_MX_MA_0, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("PG_SCR_MX_MB_0", PG_SCR_MX_MB_0, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("PG_SCR_MX_MC_0", PG_SCR_MX_MC_0, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("PG_SCR_MX_NA_0", PG_SCR_MX_NA_0, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("PG_SCR_MX_NB_0", PG_SCR_MX_NB_0, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("PG_SCR_MX_NC_0", PG_SCR_MX_NC_0, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("PG_SCR_OUT_M0_0", PG_SCR_OUT_M0_0, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("PG_SCR_OUT_M1_0", PG_SCR_OUT_M1_0, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("PG_SCR_OUT_N0_0", PG_SCR_OUT_N0_0, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("PG_SCR_OUT_N1_0", PG_SCR_OUT_N1_0, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("PG_SCR_RAM_MA_0", PG_SCR_RAM_MA_0, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("PG_SCR_RAM_MB_0", PG_SCR_RAM_MB_0, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("PG_SCR_RAM_MC_0", PG_SCR_RAM_MC_0, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("PG_SCR_RAM_NA_0", PG_SCR_RAM_NA_0, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("PG_SCR_RAM_NB_0", PG_SCR_RAM_NB_0, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("PG_SCR_RAM_NC_0", PG_SCR_RAM_NC_0, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("PG_SET_FLG0_0", PG_SET_FLG0_0, 0, 0xffffffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(PG_SET_FLG0_0_PG_SET_FLG0), static_cast<unsigned int>(PG_SET_FLG0_0_PG_SET_FLG0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("PG_SET_FLG1_0", PG_SET_FLG1_0, 0, 0xff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(PG_SET_FLG1_0_PG_SET_FLG1), static_cast<unsigned int>(PG_SET_FLG1_0_PG_SET_FLG1), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("PG_SF_BACK_DEL_0", PG_SF_BACK_DEL_0, 0, 0x1f));
            myRegs.add(new XDB::RegisterInfo("PG_SF_BACK_DEL_2_0", PG_SF_BACK_DEL_2_0, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_SF_BACK_OUT_DEL_0", PG_SF_BACK_OUT_DEL_0, 0, 0x1f));
            myRegs.add(new XDB::RegisterInfo("PG_SF_CLCT_0", PG_SF_CLCT_0, 0, 0x1f));
            myRegs.add(new XDB::RegisterInfo("PG_SF_DEL_0", PG_SF_DEL_0, 0, 0x1f));
            myRegs.add(new XDB::RegisterInfo("PG_SF_DEL_2_0", PG_SF_DEL_2_0, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_SF_END_0", PG_SF_END_0, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_SF_IN_BACK_REG_0", PG_SF_IN_BACK_REG_0, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_SF_IN_DEL_0", PG_SF_IN_DEL_0, 0, 0x1f));
            myRegs.add(new XDB::RegisterInfo("PG_SF_OUT_REG_0", PG_SF_OUT_REG_0, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_SHTC_DG_FF_0", PG_SHTC_DG_FF_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_SHTC_DG_FF_MSB_0", PG_SHTC_DG_FF_MSB_0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_STAT_0", PG_STAT_0, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("PG_STOP_COND_0", PG_STOP_COND_0, 0, 0x7f));
            myRegs.add(new XDB::RegisterInfo("PG_STOP_SF_0", PG_STOP_SF_0, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_TOT_SF_SEL_0", PG_TOT_SF_SEL_0, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_TP_MIX_M_0", PG_TP_MIX_M_0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_TP_MIX_N_0", PG_TP_MIX_N_0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_TP_MX_M_0", PG_TP_MX_M_0, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("PG_TP_MX_N_0", PG_TP_MX_N_0, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("PG_TP_RAM0_M_0", PG_TP_RAM0_M_0, 0, 0x3ffff));
            myRegs.add(new XDB::RegisterInfo("PG_TP_RAM0_N_0", PG_TP_RAM0_N_0, 0, 0x3ffff));
            myRegs.add(new XDB::RegisterInfo("PG_TP_RAM1_M_0", PG_TP_RAM1_M_0, 0, 0x3ffff));
            myRegs.add(new XDB::RegisterInfo("PG_TP_RAM1_N_0", PG_TP_RAM1_N_0, 0, 0x3ffff));
            myRegs.add(new XDB::RegisterInfo("PG_TP_SW_M_0", PG_TP_SW_M_0, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_TP_SW_N_0", PG_TP_SW_N_0, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_TP_SW_O_0", PG_TP_SW_O_0, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_TP_SW_P_0", PG_TP_SW_P_0, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_TRIG_ADD_M_CMP0_0", PG_TRIG_ADD_M_CMP0_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_TRIG_ADD_M_CMP1_0", PG_TRIG_ADD_M_CMP1_0, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("PG_TRIG_ADD_M_EN_0", PG_TRIG_ADD_M_EN_0, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_TRIG_ADD_N_CMP0_0", PG_TRIG_ADD_N_CMP0_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_TRIG_ADD_N_CMP1_0", PG_TRIG_ADD_N_CMP1_0, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("PG_TRIG_ADD_N_EN_0", PG_TRIG_ADD_N_EN_0, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_TRIG_CYC_CMP_0", PG_TRIG_CYC_CMP_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_TRIG_CYC_EN_0", PG_TRIG_CYC_EN_0, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_TRIG_DAT_M_CMP0_0", PG_TRIG_DAT_M_CMP0_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_TRIG_DAT_M_CMP1_0", PG_TRIG_DAT_M_CMP1_0, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("PG_TRIG_DAT_M_EN_0", PG_TRIG_DAT_M_EN_0, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_TRIG_DAT_N_CMP0_0", PG_TRIG_DAT_N_CMP0_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_TRIG_DAT_N_CMP1_0", PG_TRIG_DAT_N_CMP1_0, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("PG_TRIG_DAT_N_EN_0", PG_TRIG_DAT_N_EN_0, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_TRIG_LC0_CMP_0", PG_TRIG_LC0_CMP_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_TRIG_LC0_EN_0", PG_TRIG_LC0_EN_0, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_TRIG_LC1_CMP_0", PG_TRIG_LC1_CMP_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_TRIG_LC1_EN_0", PG_TRIG_LC1_EN_0, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_TRIG_LC2_CMP_0", PG_TRIG_LC2_CMP_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_TRIG_LC2_EN_0", PG_TRIG_LC2_EN_0, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_TRIG_LC3_CMP_0", PG_TRIG_LC3_CMP_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_TRIG_LC3_EN_0", PG_TRIG_LC3_EN_0, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_TRIG_LVM_ADD_CMP_0", PG_TRIG_LVM_ADD_CMP_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_TRIG_LVM_ADD_EN_0", PG_TRIG_LVM_ADD_EN_0, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_TRIG_LVM_CYC_CMP_0", PG_TRIG_LVM_CYC_CMP_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_TRIG_LVM_CYC_EN_0", PG_TRIG_LVM_CYC_EN_0, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_TRIG_MAT_CMP_0", PG_TRIG_MAT_CMP_0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_TRIG_MAT_EN_0", PG_TRIG_MAT_EN_0, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_TRIG_MOD_0", PG_TRIG_MOD_0, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_TRIG_REF_CMP_0", PG_TRIG_REF_CMP_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_TRIG_REF_EN_0", PG_TRIG_REF_EN_0, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_TRIG_RPT_CMP_0", PG_TRIG_RPT_CMP_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_TRIG_RPT_EN_0", PG_TRIG_RPT_EN_0, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_TRIG_SF_EN_0", PG_TRIG_SF_EN_0, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_TRIG_STK_CMP_0", PG_TRIG_STK_CMP_0, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("PG_TRIG_STK_EN_0", PG_TRIG_STK_EN_0, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_TRIG_URAM_CMP_0", PG_TRIG_URAM_CMP_0, 0, 0x7ff));
            myRegs.add(new XDB::RegisterInfo("PG_TRIG_URAM_EN_0", PG_TRIG_URAM_EN_0, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_URAM10_0", PG_URAM10_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_URAM11_0", PG_URAM11_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_URAM12_0", PG_URAM12_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_URAM13_0", PG_URAM13_0, 0, 0xfffffe7f));
            myRegs.add(new XDB::RegisterInfo("PG_URAM1_0", PG_URAM1_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_URAM2_0", PG_URAM2_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_URAM3_0", PG_URAM3_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_URAM4_0", PG_URAM4_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_URAM5_0", PG_URAM5_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_URAM6_0", PG_URAM6_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_URAM7_0", PG_URAM7_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_URAM8_0", PG_URAM8_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_URAM9_0", PG_URAM9_0, 0, 0xc0ffffff));
            myRegs.add(new XDB::RegisterInfo("PG_URAM_ADD_0", PG_URAM_ADD_0, 0, 0x7ff));
            myRegs.add(new XDB::RegisterInfo("TG_DBG_SW_CFG_0", TG_DBG_SW_CFG_0, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("TG_DFLT_PER_VAL_0", TG_DFLT_PER_VAL_0, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("TG_FRC_DFLT_PER_0", TG_FRC_DFLT_PER_0, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("TG_OUT_MX_A_0", TG_OUT_MX_A_0, 0, 0x7));
            myRegs.add(new XDB::RegisterInfo("TG_OUT_MX_B_0", TG_OUT_MX_B_0, 0, 0x7));
            myRegs.add(new XDB::RegisterInfo("TG_OUT_MX_C_0", TG_OUT_MX_C_0, 0, 0x7));
            myRegs.add(new XDB::RegisterInfo("TG_OUT_MX_D_0", TG_OUT_MX_D_0, 0, 0x7));
            myRegs.add(new XDB::RegisterInfo("TG_PER_EXP_RAM_0", TG_PER_EXP_RAM_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("TG_PER_RAM_0", TG_PER_RAM_0, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("TG_SCF_CMP_0", TG_SCF_CMP_0, 0, 0x7fff));
            myRegs.add(new XDB::RegisterInfo("TG_STRT_PER_0", TG_STRT_PER_0, 0, 0x1),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(TG_STRT_PER_0_TG_STRT_PER), static_cast<unsigned int>(TG_STRT_PER_0_TG_STRT_PER), static_cast<const char*>(0)));
            // Module OMNIL_1
            myRegs.add(new XDB::RegisterInfo("OM_CH_REG_1", OM_CH_REG_1, 0, 0x1fff));
            myRegs.add(new XDB::RegisterInfo("OM_DUM_1", OM_DUM_1, 0, 0xffffffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(OM_DUM_1_OM_DUM), static_cast<unsigned int>(OM_DUM_1_OM_DUM), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("OM_INV_RD_1", OM_INV_RD_1, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("OM_PG_STOP_1", OM_PG_STOP_1, 0, 0x1),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(OM_PG_STOP_1_OM_PG_STOP), static_cast<unsigned int>(OM_PG_STOP_1_OM_PG_STOP), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("OM_PG_STRT_1", OM_PG_STRT_1, 0, 0x1),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(OM_PG_STRT_1_OM_PG_STRT), static_cast<unsigned int>(OM_PG_STRT_1_OM_PG_STRT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("OM_VP_RAM0_1", OM_VP_RAM0_1, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("OM_VP_RAM1_1", OM_VP_RAM1_1, 0, 0x3ffffff));
            myRegs.add(new XDB::RegisterInfo("PG_ANC_ACML_OVFL_1", PG_ANC_ACML_OVFL_1, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_ANC_ACML_RAM_1", PG_ANC_ACML_RAM_1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_ANC_ACML_RAM_ADDR_1", PG_ANC_ACML_RAM_ADDR_1, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("PG_ANC_BSY_BACK_DEL_1", PG_ANC_BSY_BACK_DEL_1, 0, 0x1f));
            myRegs.add(new XDB::RegisterInfo("PG_ANC_BSY_BACK_OUT_DEL_1", PG_ANC_BSY_BACK_OUT_DEL_1, 0, 0x1f));
            myRegs.add(new XDB::RegisterInfo("PG_ANC_BSY_CLCT_1", PG_ANC_BSY_CLCT_1, 0, 0x1f));
            myRegs.add(new XDB::RegisterInfo("PG_ANC_BSY_DEL_1", PG_ANC_BSY_DEL_1, 0, 0x1f));
            myRegs.add(new XDB::RegisterInfo("PG_ANC_BSY_END_1", PG_ANC_BSY_END_1, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_ANC_BSY_IN_BACK_REG_1", PG_ANC_BSY_IN_BACK_REG_1, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_ANC_BSY_IN_DEL_1", PG_ANC_BSY_IN_DEL_1, 0, 0x1f));
            myRegs.add(new XDB::RegisterInfo("PG_ANC_BSY_OUT_REG_1", PG_ANC_BSY_OUT_REG_1, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_ARM_ADD_M_CMP0_1", PG_ARM_ADD_M_CMP0_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_ARM_ADD_M_CMP1_1", PG_ARM_ADD_M_CMP1_1, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("PG_ARM_ADD_M_EN_1", PG_ARM_ADD_M_EN_1, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_ARM_ADD_N_CMP0_1", PG_ARM_ADD_N_CMP0_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_ARM_ADD_N_CMP1_1", PG_ARM_ADD_N_CMP1_1, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("PG_ARM_ADD_N_EN_1", PG_ARM_ADD_N_EN_1, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_ARM_CYC_CMP_1", PG_ARM_CYC_CMP_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_ARM_CYC_EN_1", PG_ARM_CYC_EN_1, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_ARM_DAT_M_CMP0_1", PG_ARM_DAT_M_CMP0_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_ARM_DAT_M_CMP1_1", PG_ARM_DAT_M_CMP1_1, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("PG_ARM_DAT_M_EN_1", PG_ARM_DAT_M_EN_1, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_ARM_DAT_N_CMP0_1", PG_ARM_DAT_N_CMP0_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_ARM_DAT_N_CMP1_1", PG_ARM_DAT_N_CMP1_1, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("PG_ARM_DAT_N_EN_1", PG_ARM_DAT_N_EN_1, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_ARM_LC0_CMP_1", PG_ARM_LC0_CMP_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_ARM_LC0_EN_1", PG_ARM_LC0_EN_1, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_ARM_LC1_CMP_1", PG_ARM_LC1_CMP_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_ARM_LC1_EN_1", PG_ARM_LC1_EN_1, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_ARM_LC2_CMP_1", PG_ARM_LC2_CMP_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_ARM_LC2_EN_1", PG_ARM_LC2_EN_1, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_ARM_LC3_CMP_1", PG_ARM_LC3_CMP_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_ARM_LC3_EN_1", PG_ARM_LC3_EN_1, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_ARM_LVM_ADD_CMP_1", PG_ARM_LVM_ADD_CMP_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_ARM_LVM_ADD_EN_1", PG_ARM_LVM_ADD_EN_1, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_ARM_LVM_CYC_CMP_1", PG_ARM_LVM_CYC_CMP_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_ARM_LVM_CYC_EN_1", PG_ARM_LVM_CYC_EN_1, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_ARM_MAT_CMP_1", PG_ARM_MAT_CMP_1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_ARM_MAT_EN_1", PG_ARM_MAT_EN_1, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_ARM_MOD_1", PG_ARM_MOD_1, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_ARM_REF_CMP_1", PG_ARM_REF_CMP_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_ARM_REF_EN_1", PG_ARM_REF_EN_1, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_ARM_RPT_CMP_1", PG_ARM_RPT_CMP_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_ARM_RPT_EN_1", PG_ARM_RPT_EN_1, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_ARM_STK_CMP_1", PG_ARM_STK_CMP_1, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("PG_ARM_STK_EN_1", PG_ARM_STK_EN_1, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_ARM_URAM_CMP_1", PG_ARM_URAM_CMP_1, 0, 0x7ff));
            myRegs.add(new XDB::RegisterInfo("PG_ARM_URAM_EN_1", PG_ARM_URAM_EN_1, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_BAD_BLK_RAM0_1", PG_BAD_BLK_RAM0_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_BAD_BLK_RAM1_1", PG_BAD_BLK_RAM1_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_BLK_CNTR_SEL0_1", PG_BLK_CNTR_SEL0_1, 0, 0x1f));
            myRegs.add(new XDB::RegisterInfo("PG_BLK_MD_EN_1", PG_BLK_MD_EN_1, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_BLK_PFSF_SEL_1", PG_BLK_PFSF_SEL_1, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_BRA_COND0_1", PG_BRA_COND0_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_BRA_COND1_1", PG_BRA_COND1_1, 0, 0x7));
            myRegs.add(new XDB::RegisterInfo("PG_CG_AX_1", PG_CG_AX_1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_AY_1", PG_CG_AY_1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_AZ_1", PG_CG_AZ_1, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_BX_1", PG_CG_BX_1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_BY_1", PG_CG_BY_1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_BZ_1", PG_CG_BZ_1, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_CMP_AX_1", PG_CG_CMP_AX_1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_CMP_AY_1", PG_CG_CMP_AY_1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_CMP_AZ_1", PG_CG_CMP_AZ_1, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_CMP_BX_1", PG_CG_CMP_BX_1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_CMP_BY_1", PG_CG_CMP_BY_1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_CMP_BZ_1", PG_CG_CMP_BZ_1, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_CMP_CX_1", PG_CG_CMP_CX_1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_CMP_CY_1", PG_CG_CMP_CY_1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_CMP_CZ_1", PG_CG_CMP_CZ_1, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_CMP_DX_1", PG_CG_CMP_DX_1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_CMP_DY_1", PG_CG_CMP_DY_1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_CMP_DZ_1", PG_CG_CMP_DZ_1, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_CMP_EX_1", PG_CG_CMP_EX_1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_CMP_EY_1", PG_CG_CMP_EY_1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_CMP_EZ_1", PG_CG_CMP_EZ_1, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_CMP_FX_1", PG_CG_CMP_FX_1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_CMP_FY_1", PG_CG_CMP_FY_1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_CMP_FZ_1", PG_CG_CMP_FZ_1, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_CX_1", PG_CG_CX_1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_CY_1", PG_CG_CY_1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_CZ_1", PG_CG_CZ_1, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_DX_1", PG_CG_DX_1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_DY_1", PG_CG_DY_1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_DZ_1", PG_CG_DZ_1, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_EN_AX_1", PG_CG_EN_AX_1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_EN_AY_1", PG_CG_EN_AY_1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_EN_AZ_1", PG_CG_EN_AZ_1, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_EN_BX_1", PG_CG_EN_BX_1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_EN_BY_1", PG_CG_EN_BY_1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_EN_BZ_1", PG_CG_EN_BZ_1, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_EN_CX_1", PG_CG_EN_CX_1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_EN_CY_1", PG_CG_EN_CY_1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_EN_CZ_1", PG_CG_EN_CZ_1, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_EN_DX_1", PG_CG_EN_DX_1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_EN_DY_1", PG_CG_EN_DY_1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_EN_DZ_1", PG_CG_EN_DZ_1, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_EN_EX_1", PG_CG_EN_EX_1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_EN_EY_1", PG_CG_EN_EY_1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_EN_EZ_1", PG_CG_EN_EZ_1, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_EN_FX_1", PG_CG_EN_FX_1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_EN_FY_1", PG_CG_EN_FY_1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_EN_FZ_1", PG_CG_EN_FZ_1, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_EX_1", PG_CG_EX_1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_EY_1", PG_CG_EY_1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_EZ_1", PG_CG_EZ_1, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_FX_1", PG_CG_FX_1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_FY_1", PG_CG_FY_1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_FZ_1", PG_CG_FZ_1, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_IDX_AX_1", PG_CG_IDX_AX_1, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("PG_CG_IDX_AY_1", PG_CG_IDX_AY_1, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("PG_CG_IDX_AZ_1", PG_CG_IDX_AZ_1, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("PG_CG_IDX_BX_1", PG_CG_IDX_BX_1, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("PG_CG_IDX_BY_1", PG_CG_IDX_BY_1, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("PG_CG_IDX_BZ_1", PG_CG_IDX_BZ_1, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("PG_CG_IDX_CX_1", PG_CG_IDX_CX_1, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("PG_CG_IDX_CY_1", PG_CG_IDX_CY_1, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("PG_CG_IDX_CZ_1", PG_CG_IDX_CZ_1, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("PG_CG_IDX_DX_1", PG_CG_IDX_DX_1, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("PG_CG_IDX_DY_1", PG_CG_IDX_DY_1, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("PG_CG_IDX_DZ_1", PG_CG_IDX_DZ_1, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("PG_CG_IDX_EX_1", PG_CG_IDX_EX_1, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("PG_CG_IDX_EY_1", PG_CG_IDX_EY_1, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("PG_CG_IDX_EZ_1", PG_CG_IDX_EZ_1, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("PG_CG_IDX_FX_1", PG_CG_IDX_FX_1, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("PG_CG_IDX_FY_1", PG_CG_IDX_FY_1, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("PG_CG_IDX_FZ_1", PG_CG_IDX_FZ_1, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("PG_CG_PRE_AX_1", PG_CG_PRE_AX_1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_PRE_AY_1", PG_CG_PRE_AY_1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_PRE_AZ_1", PG_CG_PRE_AZ_1, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_PRE_BX_1", PG_CG_PRE_BX_1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_PRE_BY_1", PG_CG_PRE_BY_1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_PRE_BZ_1", PG_CG_PRE_BZ_1, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_PRE_CX_1", PG_CG_PRE_CX_1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_PRE_CY_1", PG_CG_PRE_CY_1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_PRE_CZ_1", PG_CG_PRE_CZ_1, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_PRE_DX_1", PG_CG_PRE_DX_1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_PRE_DY_1", PG_CG_PRE_DY_1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_PRE_DZ_1", PG_CG_PRE_DZ_1, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_PRE_EX_1", PG_CG_PRE_EX_1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_PRE_EY_1", PG_CG_PRE_EY_1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_PRE_EZ_1", PG_CG_PRE_EZ_1, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_PRE_FX_1", PG_CG_PRE_FX_1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_PRE_FY_1", PG_CG_PRE_FY_1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_CG_PRE_FZ_1", PG_CG_PRE_FZ_1, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("PG_CLR_FLG0_1", PG_CLR_FLG0_1, 0, 0xffffffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(PG_CLR_FLG0_1_PG_CLR_FLG0), static_cast<unsigned int>(PG_CLR_FLG0_1_PG_CLR_FLG0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("PG_CLR_FLG1_1", PG_CLR_FLG1_1, 0, 0xff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(PG_CLR_FLG1_1_PG_CLR_FLG1), static_cast<unsigned int>(PG_CLR_FLG1_1_PG_CLR_FLG1), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("PG_COM_RAM0_1", PG_COM_RAM0_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_COM_RAM1_1", PG_COM_RAM1_1, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("PG_COM_RAM_ADD_CNTR_1", PG_COM_RAM_ADD_CNTR_1, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("PG_CYC_CMP_1", PG_CYC_CMP_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_CYC_CMP_STOP_EN_1", PG_CYC_CMP_STOP_EN_1, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_CYC_CNTR_1", PG_CYC_CNTR_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_CYC_MOD_1", PG_CYC_MOD_1, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_DBG_CMP_1", PG_DBG_CMP_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_DBG_MOD_1", PG_DBG_MOD_1, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("PG_DBM_ADD_MAX_1", PG_DBM_ADD_MAX_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_DBM_ADD_MIN_1", PG_DBM_ADD_MIN_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_DBM_ADD_MX_1", PG_DBM_ADD_MX_1, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("PG_DBM_ADD_SRC_1", PG_DBM_ADD_SRC_1, 0, 0x3));
            myRegs.add(new XDB::RegisterInfo("PG_DB_DRV_EM_BTM_IN_1", PG_DB_DRV_EM_BTM_IN_1, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_DB_DRV_EM_BTM_OUT_1", PG_DB_DRV_EM_BTM_OUT_1, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_DB_DRV_EM_TOP_IN_1", PG_DB_DRV_EM_TOP_IN_1, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_DB_DRV_EM_TOP_OUT_1", PG_DB_DRV_EM_TOP_OUT_1, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_DEL_MX_1", PG_DEL_MX_1, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("PG_DG_MX_COIN_IN_X_M_1", PG_DG_MX_COIN_IN_X_M_1, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("PG_DG_MX_COIN_IN_X_N_1", PG_DG_MX_COIN_IN_X_N_1, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("PG_DG_MX_COIN_IN_Y_M_1", PG_DG_MX_COIN_IN_Y_M_1, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("PG_DG_MX_COIN_IN_Y_N_1", PG_DG_MX_COIN_IN_Y_N_1, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("PG_DG_MX_IN_J_M_1", PG_DG_MX_IN_J_M_1, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("PG_DG_MX_IN_J_N_1", PG_DG_MX_IN_J_N_1, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("PG_DG_MX_IN_K_M_1", PG_DG_MX_IN_K_M_1, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("PG_DG_MX_IN_K_N_1", PG_DG_MX_IN_K_N_1, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("PG_DG_RAM0_M_1", PG_DG_RAM0_M_1, 0, 0x3ffff));
            myRegs.add(new XDB::RegisterInfo("PG_DG_RAM0_N_1", PG_DG_RAM0_N_1, 0, 0x3ffff));
            myRegs.add(new XDB::RegisterInfo("PG_DG_RAM1_M_1", PG_DG_RAM1_M_1, 0, 0x3ffff));
            myRegs.add(new XDB::RegisterInfo("PG_DG_RAM1_N_1", PG_DG_RAM1_N_1, 0, 0x3ffff));
            myRegs.add(new XDB::RegisterInfo("PG_DG_RAM2_M_1", PG_DG_RAM2_M_1, 0, 0x3ffff));
            myRegs.add(new XDB::RegisterInfo("PG_DG_RAM2_N_1", PG_DG_RAM2_N_1, 0, 0x3ffff));
            myRegs.add(new XDB::RegisterInfo("PG_DG_RAM3_M_1", PG_DG_RAM3_M_1, 0, 0x3ffff));
            myRegs.add(new XDB::RegisterInfo("PG_DG_RAM3_N_1", PG_DG_RAM3_N_1, 0, 0x3ffff));
            myRegs.add(new XDB::RegisterInfo("PG_DG_RAM4_M_1", PG_DG_RAM4_M_1, 0, 0x3ffff));
            myRegs.add(new XDB::RegisterInfo("PG_DG_RAM4_N_1", PG_DG_RAM4_N_1, 0, 0x3ffff));
            myRegs.add(new XDB::RegisterInfo("PG_DG_RAM5_M_1", PG_DG_RAM5_M_1, 0, 0x3ffff));
            myRegs.add(new XDB::RegisterInfo("PG_DG_RAM5_N_1", PG_DG_RAM5_N_1, 0, 0x3ffff));
            myRegs.add(new XDB::RegisterInfo("PG_DG_RAM6_M_1", PG_DG_RAM6_M_1, 0, 0xf7e000));
            myRegs.add(new XDB::RegisterInfo("PG_DG_RAM6_N_1", PG_DG_RAM6_N_1, 0, 0xf7e000));
            myRegs.add(new XDB::RegisterInfo("PG_DG_RAM7_M_1", PG_DG_RAM7_M_1, 0, 0x3ffff));
            myRegs.add(new XDB::RegisterInfo("PG_DG_RAM7_N_1", PG_DG_RAM7_N_1, 0, 0x3ffff));
            myRegs.add(new XDB::RegisterInfo("PG_DG_RAM8_M_1", PG_DG_RAM8_M_1, 0, 0x3ffff));
            myRegs.add(new XDB::RegisterInfo("PG_DG_RAM8_N_1", PG_DG_RAM8_N_1, 0, 0x3ffff));
            myRegs.add(new XDB::RegisterInfo("PG_DRAM_BSY_BACK_DEL_1", PG_DRAM_BSY_BACK_DEL_1, 0, 0x1f));
            myRegs.add(new XDB::RegisterInfo("PG_DRAM_BSY_BACK_OUT_DEL_1", PG_DRAM_BSY_BACK_OUT_DEL_1, 0, 0x1f));
            myRegs.add(new XDB::RegisterInfo("PG_DRAM_BSY_CLCT_1", PG_DRAM_BSY_CLCT_1, 0, 0x1f));
            myRegs.add(new XDB::RegisterInfo("PG_DRAM_BSY_DEL_1", PG_DRAM_BSY_DEL_1, 0, 0x1f));
            myRegs.add(new XDB::RegisterInfo("PG_DRAM_BSY_END_1", PG_DRAM_BSY_END_1, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_DRAM_BSY_IN_BACK_REG_1", PG_DRAM_BSY_IN_BACK_REG_1, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_DRAM_BSY_IN_DEL_1", PG_DRAM_BSY_IN_DEL_1, 0, 0x1f));
            myRegs.add(new XDB::RegisterInfo("PG_DRAM_BSY_OUT_REG_1", PG_DRAM_BSY_OUT_REG_1, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_ECR_ADD_FF_1", PG_ECR_ADD_FF_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_ECR_ADD_MAX_1", PG_ECR_ADD_MAX_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_ECR_ADD_MIN_1", PG_ECR_ADD_MIN_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_ECR_ADD_MX_1", PG_ECR_ADD_MX_1, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("PG_ECR_ADD_SRC_1", PG_ECR_ADD_SRC_1, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_EM0_ALT_DAT_MOD_1", PG_EM0_ALT_DAT_MOD_1, 0, 0x7));
            myRegs.add(new XDB::RegisterInfo("PG_EM0_DB_FF_AM_1", PG_EM0_DB_FF_AM_1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_EM0_DB_FF_A_1", PG_EM0_DB_FF_A_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_EM0_DB_FF_BM_1", PG_EM0_DB_FF_BM_1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_EM0_DB_FF_B_1", PG_EM0_DB_FF_B_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_EM0_DB_FF_ES_1", PG_EM0_DB_FF_ES_1, 0, 0x7ffff));
            myRegs.add(new XDB::RegisterInfo("PG_EM0_MAIN_DAT_MOD_1", PG_EM0_MAIN_DAT_MOD_1, 0, 0x7));
            myRegs.add(new XDB::RegisterInfo("PG_EM1_ALT_DAT_MOD_1", PG_EM1_ALT_DAT_MOD_1, 0, 0x7));
            myRegs.add(new XDB::RegisterInfo("PG_EM1_DB_FF_CM_1", PG_EM1_DB_FF_CM_1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_EM1_DB_FF_C_1", PG_EM1_DB_FF_C_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_EM1_DB_FF_DM_1", PG_EM1_DB_FF_DM_1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_EM1_DB_FF_D_1", PG_EM1_DB_FF_D_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_EM1_DB_FF_ES_1", PG_EM1_DB_FF_ES_1, 0, 0x7ffff));
            myRegs.add(new XDB::RegisterInfo("PG_EM1_MAIN_DAT_MOD_1", PG_EM1_MAIN_DAT_MOD_1, 0, 0x7));
            myRegs.add(new XDB::RegisterInfo("PG_EM_ACT0_1", PG_EM_ACT0_1, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_EM_ACT1_1", PG_EM_ACT1_1, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_EM_ACT2_1", PG_EM_ACT2_1, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_EM_ACT3_1", PG_EM_ACT3_1, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_EM_ALT_ADD_MOD_1", PG_EM_ALT_ADD_MOD_1, 0, 0x7));
            myRegs.add(new XDB::RegisterInfo("PG_EM_FF_DAT_MX0_1", PG_EM_FF_DAT_MX0_1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_EM_FF_DAT_MX1_1", PG_EM_FF_DAT_MX1_1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_EM_FF_DAT_MX2_1", PG_EM_FF_DAT_MX2_1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_EM_FF_DAT_MX3_1", PG_EM_FF_DAT_MX3_1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_EM_FF_ES_MX0_1", PG_EM_FF_ES_MX0_1, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_EM_FF_ES_MX1_1", PG_EM_FF_ES_MX1_1, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_EM_FF_ES_MX2_1", PG_EM_FF_ES_MX2_1, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_EM_FF_ES_MX3_1", PG_EM_FF_ES_MX3_1, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_EM_MAIN_ADD_MOD_1", PG_EM_MAIN_ADD_MOD_1, 0, 0x7));
            myRegs.add(new XDB::RegisterInfo("PG_EM_PRT_PSV0_1", PG_EM_PRT_PSV0_1, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("PG_EM_PRT_PSV1_1", PG_EM_PRT_PSV1_1, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("PG_EM_PRT_PSV2_1", PG_EM_PRT_PSV2_1, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("PG_EM_PRT_PSV3_1", PG_EM_PRT_PSV3_1, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("PG_ERL_FF_LC0_1", PG_ERL_FF_LC0_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_ERL_FF_LC1_1", PG_ERL_FF_LC1_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_ERL_FF_LC2_1", PG_ERL_FF_LC2_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_ERL_FF_LC3_1", PG_ERL_FF_LC3_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_ERL_FF_LVM_ADD_1", PG_ERL_FF_LVM_ADD_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_ERL_FF_LVM_CYC_1", PG_ERL_FF_LVM_CYC_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_ERL_FF_MAT_URAM_1", PG_ERL_FF_MAT_URAM_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_ERL_FF_REF_1", PG_ERL_FF_REF_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_ERL_FF_RPT_1", PG_ERL_FF_RPT_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_FLG0_1", PG_FLG0_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_FLG1_1", PG_FLG1_1, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("PG_FLG_DEL_SEL_1", PG_FLG_DEL_SEL_1, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("PG_FLG_EN0_1", PG_FLG_EN0_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_FLG_EN1_1", PG_FLG_EN1_1, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("PG_HST_ADD_1", PG_HST_ADD_1, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("PG_HST_CYC_CNTR_1", PG_HST_CYC_CNTR_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_HST_LC0_1", PG_HST_LC0_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_HST_LC1_1", PG_HST_LC1_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_HST_LC2_1", PG_HST_LC2_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_HST_LC3_1", PG_HST_LC3_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_HST_LVM_ADD_1", PG_HST_LVM_ADD_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_HST_LVM_CYC_1", PG_HST_LVM_CYC_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_HST_MOD_SOF_1", PG_HST_MOD_SOF_1, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_HST_MOD_STV_1", PG_HST_MOD_STV_1, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_HST_OVER_1", PG_HST_OVER_1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("PG_HST_RAM_ALL_1", PG_HST_RAM_ALL_1, 0, 0xffffffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(PG_HST_RAM_ALL_1_PG_HST_RAM_ALL), static_cast<unsigned int>(PG_HST_RAM_ALL_1_PG_HST_RAM_ALL), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("PG_HST_REF_1", PG_HST_REF_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_HST_RPT_1", PG_HST_RPT_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_HST_STOP_CNTR_1", PG_HST_STOP_CNTR_1, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("PG_IN_ANC_BSY_1", PG_IN_ANC_BSY_1, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_IN_ANC_FAIL_1", PG_IN_ANC_FAIL_1, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_IN_DRAM_BSY_1", PG_IN_DRAM_BSY_1, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_IN_EM0_A_DAT_1", PG_IN_EM0_A_DAT_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_IN_EM0_A_DAT_EN_1", PG_IN_EM0_A_DAT_EN_1, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_IN_EM0_A_DAT_MS_1", PG_IN_EM0_A_DAT_MS_1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_IN_EM0_B_DAT_1", PG_IN_EM0_B_DAT_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_IN_EM0_B_DAT_EN_1", PG_IN_EM0_B_DAT_EN_1, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_IN_EM0_B_DAT_MS_1", PG_IN_EM0_B_DAT_MS_1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_IN_EM0_ECR_FLG_1", PG_IN_EM0_ECR_FLG_1, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_IN_EM0_ES_EXT_1", PG_IN_EM0_ES_EXT_1, 0, 0x7ffff));
            myRegs.add(new XDB::RegisterInfo("PG_IN_EM1_C_DAT_1", PG_IN_EM1_C_DAT_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_IN_EM1_C_DAT_EN_1", PG_IN_EM1_C_DAT_EN_1, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_IN_EM1_C_DAT_MS_1", PG_IN_EM1_C_DAT_MS_1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_IN_EM1_D_DAT_1", PG_IN_EM1_D_DAT_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_IN_EM1_D_DAT_EN_1", PG_IN_EM1_D_DAT_EN_1, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_IN_EM1_D_DAT_MS_1", PG_IN_EM1_D_DAT_MS_1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_IN_EM1_ECR_FLG_1", PG_IN_EM1_ECR_FLG_1, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_IN_EM1_ES_EXT_1", PG_IN_EM1_ES_EXT_1, 0, 0x7ffff));
            myRegs.add(new XDB::RegisterInfo("PG_IR_MSK0_1", PG_IR_MSK0_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_IR_MSK1_1", PG_IR_MSK1_1, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("PG_IR_MSKG_1", PG_IR_MSKG_1, 0, 0x7));
            myRegs.add(new XDB::RegisterInfo("PG_IR_OUT_1", PG_IR_OUT_1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("PG_IR_REG_1", PG_IR_REG_1, 0, 0x7));
            myRegs.add(new XDB::RegisterInfo("PG_K2_XA_1", PG_K2_XA_1, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_LC0_1", PG_LC0_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_LC1_1", PG_LC1_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_LC2_1", PG_LC2_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_LC3_1", PG_LC3_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_LT_FF_CYC_CNTR_1", PG_LT_FF_CYC_CNTR_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_LT_FF_DAT0_1", PG_LT_FF_DAT0_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_LT_FF_DAT1_1", PG_LT_FF_DAT1_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_LT_FF_DAT2_1", PG_LT_FF_DAT2_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_LT_FF_DAT3_1", PG_LT_FF_DAT3_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_LT_FF_DAT4_1", PG_LT_FF_DAT4_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_LT_FF_LC0_1", PG_LT_FF_LC0_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_LT_FF_LC1_1", PG_LT_FF_LC1_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_LT_FF_LC2_1", PG_LT_FF_LC2_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_LT_FF_LC3_1", PG_LT_FF_LC3_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_LT_FF_LVM_ADD_1", PG_LT_FF_LVM_ADD_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_LT_FF_LVM_CYC_1", PG_LT_FF_LVM_CYC_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_LT_FF_MAT_URAM_1", PG_LT_FF_MAT_URAM_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_LT_FF_REF_1", PG_LT_FF_REF_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_LT_FF_RPT_1", PG_LT_FF_RPT_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_LVM_ADD_MAX_1", PG_LVM_ADD_MAX_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_LVM_ADD_MIN_1", PG_LVM_ADD_MIN_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_MAT_FF_EARLY_1", PG_MAT_FF_EARLY_1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_MAT_FF_LATE_1", PG_MAT_FF_LATE_1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_MD_CFG0_1", PG_MD_CFG0_1, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("PG_MD_CFG1_1", PG_MD_CFG1_1, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("PG_MD_DF_INV_1", PG_MD_DF_INV_1, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("PG_MD_DUT_EN_1", PG_MD_DUT_EN_1, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("PG_MD_FDUT_1", PG_MD_FDUT_1, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("PG_MD_LD_SEL_1", PG_MD_LD_SEL_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_MD_MX_DUT0_1", PG_MD_MX_DUT0_1, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("PG_MD_MX_DUT1_1", PG_MD_MX_DUT1_1, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("PG_MD_MX_DUT2_1", PG_MD_MX_DUT2_1, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("PG_MD_MX_DUT3_1", PG_MD_MX_DUT3_1, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("PG_MD_MX_DUT4_1", PG_MD_MX_DUT4_1, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("PG_MD_MX_DUT5_1", PG_MD_MX_DUT5_1, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("PG_MD_MX_DUT6_1", PG_MD_MX_DUT6_1, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("PG_MD_MX_DUT7_1", PG_MD_MX_DUT7_1, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("PG_MD_MX_IGNF_1", PG_MD_MX_IGNF_1, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("PG_MD_MX_WE_1", PG_MD_MX_WE_1, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("PG_MD_PFSF_SEL_1", PG_MD_PFSF_SEL_1, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_MD_RST_EN_1", PG_MD_RST_EN_1, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_MD_STOP_EN_1", PG_MD_STOP_EN_1, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_OUT_EM0_ADD_1", PG_OUT_EM0_ADD_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_OUT_EM0_ADD_ALT_1", PG_OUT_EM0_ADD_ALT_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_OUT_EM0_BDIR_A_1", PG_OUT_EM0_BDIR_A_1, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_OUT_EM0_BDIR_B_1", PG_OUT_EM0_BDIR_B_1, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_OUT_EM0_CH_1_SF_1", PG_OUT_EM0_CH_1_SF_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_OUT_EM0_CH_1_SF_MS_1", PG_OUT_EM0_CH_1_SF_MS_1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_OUT_EM0_CH_2_SF_1", PG_OUT_EM0_CH_2_SF_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_OUT_EM0_CH_2_SF_MS_1", PG_OUT_EM0_CH_2_SF_MS_1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_OUT_EM1_BDIR_C_1", PG_OUT_EM1_BDIR_C_1, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_OUT_EM1_BDIR_D_1", PG_OUT_EM1_BDIR_D_1, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_OUT_EM1_CH_1_SF_1", PG_OUT_EM1_CH_1_SF_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_OUT_EM1_CH_1_SF_MS_1", PG_OUT_EM1_CH_1_SF_MS_1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_OUT_EM1_CH_2_SF_1", PG_OUT_EM1_CH_2_SF_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_OUT_EM1_CH_2_SF_MS_1", PG_OUT_EM1_CH_2_SF_MS_1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_OUT_EM_ALT_XFR2_1", PG_OUT_EM_ALT_XFR2_1, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_OUT_EM_ALT_XFR_1", PG_OUT_EM_ALT_XFR_1, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_OUT_EM_DRAM_STRT_1", PG_OUT_EM_DRAM_STRT_1, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_OUT_EM_MEM_SEL_1", PG_OUT_EM_MEM_SEL_1, 0, 0x7));
            myRegs.add(new XDB::RegisterInfo("PG_OUT_EM_XFR2_1", PG_OUT_EM_XFR2_1, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_OUT_EM_XFR_1", PG_OUT_EM_XFR_1, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_OUT_FLG_DEL_1", PG_OUT_FLG_DEL_1, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("PG_PF_END_1", PG_PF_END_1, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_PF_STRT_1", PG_PF_STRT_1, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_RAM_SUB_RTN_STCK_1", PG_RAM_SUB_RTN_STCK_1, 0, 0x7ff));
            myRegs.add(new XDB::RegisterInfo("PG_REF_ADD_1", PG_REF_ADD_1, 0, 0x7ff));
            myRegs.add(new XDB::RegisterInfo("PG_REF_HI16_1", PG_REF_HI16_1, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_REF_MOD_1", PG_REF_MOD_1, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_REF_PRE_1", PG_REF_PRE_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_RPT_1", PG_RPT_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_SCOP_MX_1", PG_SCOP_MX_1, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("PG_SCR_DB_MX_DAT_MX_1", PG_SCR_DB_MX_DAT_MX_1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_SCR_DB_MX_DAT_MY_1", PG_SCR_DB_MX_DAT_MY_1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_SCR_DB_MX_DAT_MZ_1", PG_SCR_DB_MX_DAT_MZ_1, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("PG_SCR_DB_MX_DAT_NX_1", PG_SCR_DB_MX_DAT_NX_1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_SCR_DB_MX_DAT_NY_1", PG_SCR_DB_MX_DAT_NY_1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_SCR_DB_MX_DAT_NZ_1", PG_SCR_DB_MX_DAT_NZ_1, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("PG_SCR_DB_MX_EN_M_1", PG_SCR_DB_MX_EN_M_1, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_SCR_DB_MX_EN_N_1", PG_SCR_DB_MX_EN_N_1, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_SCR_MX_MA_1", PG_SCR_MX_MA_1, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("PG_SCR_MX_MB_1", PG_SCR_MX_MB_1, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("PG_SCR_MX_MC_1", PG_SCR_MX_MC_1, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("PG_SCR_MX_NA_1", PG_SCR_MX_NA_1, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("PG_SCR_MX_NB_1", PG_SCR_MX_NB_1, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("PG_SCR_MX_NC_1", PG_SCR_MX_NC_1, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("PG_SCR_OUT_M0_1", PG_SCR_OUT_M0_1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("PG_SCR_OUT_M1_1", PG_SCR_OUT_M1_1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("PG_SCR_OUT_N0_1", PG_SCR_OUT_N0_1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("PG_SCR_OUT_N1_1", PG_SCR_OUT_N1_1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("PG_SCR_RAM_MA_1", PG_SCR_RAM_MA_1, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("PG_SCR_RAM_MB_1", PG_SCR_RAM_MB_1, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("PG_SCR_RAM_MC_1", PG_SCR_RAM_MC_1, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("PG_SCR_RAM_NA_1", PG_SCR_RAM_NA_1, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("PG_SCR_RAM_NB_1", PG_SCR_RAM_NB_1, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("PG_SCR_RAM_NC_1", PG_SCR_RAM_NC_1, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("PG_SET_FLG0_1", PG_SET_FLG0_1, 0, 0xffffffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(PG_SET_FLG0_1_PG_SET_FLG0), static_cast<unsigned int>(PG_SET_FLG0_1_PG_SET_FLG0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("PG_SET_FLG1_1", PG_SET_FLG1_1, 0, 0xff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(PG_SET_FLG1_1_PG_SET_FLG1), static_cast<unsigned int>(PG_SET_FLG1_1_PG_SET_FLG1), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("PG_SF_BACK_DEL_1", PG_SF_BACK_DEL_1, 0, 0x1f));
            myRegs.add(new XDB::RegisterInfo("PG_SF_BACK_DEL_2_1", PG_SF_BACK_DEL_2_1, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_SF_BACK_OUT_DEL_1", PG_SF_BACK_OUT_DEL_1, 0, 0x1f));
            myRegs.add(new XDB::RegisterInfo("PG_SF_CLCT_1", PG_SF_CLCT_1, 0, 0x1f));
            myRegs.add(new XDB::RegisterInfo("PG_SF_DEL_1", PG_SF_DEL_1, 0, 0x1f));
            myRegs.add(new XDB::RegisterInfo("PG_SF_DEL_2_1", PG_SF_DEL_2_1, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_SF_END_1", PG_SF_END_1, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_SF_IN_BACK_REG_1", PG_SF_IN_BACK_REG_1, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_SF_IN_DEL_1", PG_SF_IN_DEL_1, 0, 0x1f));
            myRegs.add(new XDB::RegisterInfo("PG_SF_OUT_REG_1", PG_SF_OUT_REG_1, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_SHTC_DG_FF_1", PG_SHTC_DG_FF_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_SHTC_DG_FF_MSB_1", PG_SHTC_DG_FF_MSB_1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_STAT_1", PG_STAT_1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("PG_STOP_COND_1", PG_STOP_COND_1, 0, 0x7f));
            myRegs.add(new XDB::RegisterInfo("PG_STOP_SF_1", PG_STOP_SF_1, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_TOT_SF_SEL_1", PG_TOT_SF_SEL_1, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_TP_MIX_M_1", PG_TP_MIX_M_1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_TP_MIX_N_1", PG_TP_MIX_N_1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_TP_MX_M_1", PG_TP_MX_M_1, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("PG_TP_MX_N_1", PG_TP_MX_N_1, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("PG_TP_RAM0_M_1", PG_TP_RAM0_M_1, 0, 0x3ffff));
            myRegs.add(new XDB::RegisterInfo("PG_TP_RAM0_N_1", PG_TP_RAM0_N_1, 0, 0x3ffff));
            myRegs.add(new XDB::RegisterInfo("PG_TP_RAM1_M_1", PG_TP_RAM1_M_1, 0, 0x3ffff));
            myRegs.add(new XDB::RegisterInfo("PG_TP_RAM1_N_1", PG_TP_RAM1_N_1, 0, 0x3ffff));
            myRegs.add(new XDB::RegisterInfo("PG_TP_SW_M_1", PG_TP_SW_M_1, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_TP_SW_N_1", PG_TP_SW_N_1, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_TP_SW_O_1", PG_TP_SW_O_1, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_TP_SW_P_1", PG_TP_SW_P_1, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_TRIG_ADD_M_CMP0_1", PG_TRIG_ADD_M_CMP0_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_TRIG_ADD_M_CMP1_1", PG_TRIG_ADD_M_CMP1_1, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("PG_TRIG_ADD_M_EN_1", PG_TRIG_ADD_M_EN_1, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_TRIG_ADD_N_CMP0_1", PG_TRIG_ADD_N_CMP0_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_TRIG_ADD_N_CMP1_1", PG_TRIG_ADD_N_CMP1_1, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("PG_TRIG_ADD_N_EN_1", PG_TRIG_ADD_N_EN_1, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_TRIG_CYC_CMP_1", PG_TRIG_CYC_CMP_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_TRIG_CYC_EN_1", PG_TRIG_CYC_EN_1, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_TRIG_DAT_M_CMP0_1", PG_TRIG_DAT_M_CMP0_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_TRIG_DAT_M_CMP1_1", PG_TRIG_DAT_M_CMP1_1, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("PG_TRIG_DAT_M_EN_1", PG_TRIG_DAT_M_EN_1, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_TRIG_DAT_N_CMP0_1", PG_TRIG_DAT_N_CMP0_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_TRIG_DAT_N_CMP1_1", PG_TRIG_DAT_N_CMP1_1, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("PG_TRIG_DAT_N_EN_1", PG_TRIG_DAT_N_EN_1, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_TRIG_LC0_CMP_1", PG_TRIG_LC0_CMP_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_TRIG_LC0_EN_1", PG_TRIG_LC0_EN_1, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_TRIG_LC1_CMP_1", PG_TRIG_LC1_CMP_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_TRIG_LC1_EN_1", PG_TRIG_LC1_EN_1, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_TRIG_LC2_CMP_1", PG_TRIG_LC2_CMP_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_TRIG_LC2_EN_1", PG_TRIG_LC2_EN_1, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_TRIG_LC3_CMP_1", PG_TRIG_LC3_CMP_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_TRIG_LC3_EN_1", PG_TRIG_LC3_EN_1, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_TRIG_LVM_ADD_CMP_1", PG_TRIG_LVM_ADD_CMP_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_TRIG_LVM_ADD_EN_1", PG_TRIG_LVM_ADD_EN_1, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_TRIG_LVM_CYC_CMP_1", PG_TRIG_LVM_CYC_CMP_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_TRIG_LVM_CYC_EN_1", PG_TRIG_LVM_CYC_EN_1, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_TRIG_MAT_CMP_1", PG_TRIG_MAT_CMP_1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PG_TRIG_MAT_EN_1", PG_TRIG_MAT_EN_1, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_TRIG_MOD_1", PG_TRIG_MOD_1, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_TRIG_REF_CMP_1", PG_TRIG_REF_CMP_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_TRIG_REF_EN_1", PG_TRIG_REF_EN_1, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_TRIG_RPT_CMP_1", PG_TRIG_RPT_CMP_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_TRIG_RPT_EN_1", PG_TRIG_RPT_EN_1, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_TRIG_SF_EN_1", PG_TRIG_SF_EN_1, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_TRIG_STK_CMP_1", PG_TRIG_STK_CMP_1, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("PG_TRIG_STK_EN_1", PG_TRIG_STK_EN_1, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_TRIG_URAM_CMP_1", PG_TRIG_URAM_CMP_1, 0, 0x7ff));
            myRegs.add(new XDB::RegisterInfo("PG_TRIG_URAM_EN_1", PG_TRIG_URAM_EN_1, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("PG_URAM10_1", PG_URAM10_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_URAM11_1", PG_URAM11_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_URAM12_1", PG_URAM12_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_URAM13_1", PG_URAM13_1, 0, 0xfffffe7f));
            myRegs.add(new XDB::RegisterInfo("PG_URAM1_1", PG_URAM1_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_URAM2_1", PG_URAM2_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_URAM3_1", PG_URAM3_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_URAM4_1", PG_URAM4_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_URAM5_1", PG_URAM5_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_URAM6_1", PG_URAM6_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_URAM7_1", PG_URAM7_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_URAM8_1", PG_URAM8_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("PG_URAM9_1", PG_URAM9_1, 0, 0xc0ffffff));
            myRegs.add(new XDB::RegisterInfo("PG_URAM_ADD_1", PG_URAM_ADD_1, 0, 0x7ff));
            myRegs.add(new XDB::RegisterInfo("TG_DBG_SW_CFG_1", TG_DBG_SW_CFG_1, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("TG_DFLT_PER_VAL_1", TG_DFLT_PER_VAL_1, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("TG_FRC_DFLT_PER_1", TG_FRC_DFLT_PER_1, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("TG_OUT_MX_A_1", TG_OUT_MX_A_1, 0, 0x7));
            myRegs.add(new XDB::RegisterInfo("TG_OUT_MX_B_1", TG_OUT_MX_B_1, 0, 0x7));
            myRegs.add(new XDB::RegisterInfo("TG_OUT_MX_C_1", TG_OUT_MX_C_1, 0, 0x7));
            myRegs.add(new XDB::RegisterInfo("TG_OUT_MX_D_1", TG_OUT_MX_D_1, 0, 0x7));
            myRegs.add(new XDB::RegisterInfo("TG_PER_EXP_RAM_1", TG_PER_EXP_RAM_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("TG_PER_RAM_1", TG_PER_RAM_1, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("TG_SCF_CMP_1", TG_SCF_CMP_1, 0, 0x7fff));
            myRegs.add(new XDB::RegisterInfo("TG_STRT_PER_1", TG_STRT_PER_1, 0, 0x1),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(TG_STRT_PER_1_TG_STRT_PER), static_cast<unsigned int>(TG_STRT_PER_1_TG_STRT_PER), static_cast<const char*>(0)));
            // Module OMNIH_0
            myRegs.add(new XDB::RegisterInfo("PG_BLK_CNTR_SEL1_0", PG_BLK_CNTR_SEL1_0, 0, 0x1f));
            myRegs.add(new XDB::RegisterInfo("PG_BLK_FAIL_CFG0_0", PG_BLK_FAIL_CFG0_0, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("PG_BLK_FAIL_CFG1_0", PG_BLK_FAIL_CFG1_0, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("PG_MD_DDUT_0", PG_MD_DDUT_0, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("TG_ALL_VRN_CAL_RAM_0", TG_ALL_VRN_CAL_RAM_0, 0, 0x3ff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(TG_ALL_VRN_CAL_RAM_0_TG_ALL_VRN_CAL_RAM), static_cast<unsigned int>(TG_ALL_VRN_CAL_RAM_0_TG_ALL_VRN_CAL_RAM), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("TG_A_DRV_CAL_0", TG_A_DRV_CAL_0, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("TG_A_DRV_VRN_CAL_RAM_0", TG_A_DRV_VRN_CAL_RAM_0, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("TG_A_DRV_VRN_CFG_0", TG_A_DRV_VRN_CFG_0, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("TG_A_EXP_CAL_0", TG_A_EXP_CAL_0, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("TG_A_EXP_VRN_CAL_RAM_0", TG_A_EXP_VRN_CAL_RAM_0, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("TG_A_EXP_VRN_CFG_0", TG_A_EXP_VRN_CFG_0, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("TG_A_FF_DRV_DAT_0", TG_A_FF_DRV_DAT_0, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("TG_A_FF_DRV_VRN_0", TG_A_FF_DRV_VRN_0, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("TG_A_FF_EXP_DAT_0", TG_A_FF_EXP_DAT_0, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("TG_A_FF_EXP_VRN_0", TG_A_FF_EXP_VRN_0, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("TG_A_FF_STB_0", TG_A_FF_STB_0, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("TG_A_FP_STB_RD_0", TG_A_FP_STB_RD_0, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("TG_B_DRV_CAL_0", TG_B_DRV_CAL_0, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("TG_B_DRV_VRN_CAL_RAM_0", TG_B_DRV_VRN_CAL_RAM_0, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("TG_B_DRV_VRN_CFG_0", TG_B_DRV_VRN_CFG_0, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("TG_B_EXP_CAL_0", TG_B_EXP_CAL_0, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("TG_B_EXP_VRN_CAL_RAM_0", TG_B_EXP_VRN_CAL_RAM_0, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("TG_B_EXP_VRN_CFG_0", TG_B_EXP_VRN_CFG_0, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("TG_B_FF_DRV_DAT_0", TG_B_FF_DRV_DAT_0, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("TG_B_FF_DRV_VRN_0", TG_B_FF_DRV_VRN_0, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("TG_B_FF_EXP_DAT_0", TG_B_FF_EXP_DAT_0, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("TG_B_FF_EXP_VRN_0", TG_B_FF_EXP_VRN_0, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("TG_B_FF_STB_0", TG_B_FF_STB_0, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("TG_B_FP_STB_RD_0", TG_B_FP_STB_RD_0, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("TG_CAL_MOD_0", TG_CAL_MOD_0, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("TG_CAL_RAM0_0", TG_CAL_RAM0_0, 0, 0xfff));
            myRegs.add(new XDB::RegisterInfo("TG_CAL_RAM1_0", TG_CAL_RAM1_0, 0, 0xfff));
            myRegs.add(new XDB::RegisterInfo("TG_CAL_RAM2_0", TG_CAL_RAM2_0, 0, 0xfff));
            myRegs.add(new XDB::RegisterInfo("TG_CAL_RAM3_0", TG_CAL_RAM3_0, 0, 0xfff));
            myRegs.add(new XDB::RegisterInfo("TG_CLK10_2P5_CAL_CNTR_0", TG_CLK10_2P5_CAL_CNTR_0, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("TG_CLK10_2P5_CAL_MOD_0", TG_CLK10_2P5_CAL_MOD_0, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("TG_CLK10_2P5_CAL_RDBK_0", TG_CLK10_2P5_CAL_RDBK_0, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("TG_CLK10_2P5_CAL_VAL_0", TG_CLK10_2P5_CAL_VAL_0, 0, 0xfffff));
            myRegs.add(new XDB::RegisterInfo("TG_C_DRV_CAL_0", TG_C_DRV_CAL_0, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("TG_C_DRV_VRN_CAL_RAM_0", TG_C_DRV_VRN_CAL_RAM_0, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("TG_C_DRV_VRN_CFG_0", TG_C_DRV_VRN_CFG_0, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("TG_C_EXP_CAL_0", TG_C_EXP_CAL_0, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("TG_C_EXP_VRN_CAL_RAM_0", TG_C_EXP_VRN_CAL_RAM_0, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("TG_C_EXP_VRN_CFG_0", TG_C_EXP_VRN_CFG_0, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("TG_C_FF_DRV_DAT_0", TG_C_FF_DRV_DAT_0, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("TG_C_FF_DRV_VRN_0", TG_C_FF_DRV_VRN_0, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("TG_C_FF_EXP_DAT_0", TG_C_FF_EXP_DAT_0, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("TG_C_FF_EXP_VRN_0", TG_C_FF_EXP_VRN_0, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("TG_C_FF_STB_0", TG_C_FF_STB_0, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("TG_C_FP_STB_RD_0", TG_C_FP_STB_RD_0, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("TG_DBG_HI_CMPR_0", TG_DBG_HI_CMPR_0, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("TG_DBG_LO_CMPR_0", TG_DBG_LO_CMPR_0, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("TG_DBG_SS_DATA_MX_0", TG_DBG_SS_DATA_MX_0, 0, 0x3ffffff));
            myRegs.add(new XDB::RegisterInfo("TG_DBG_SS_DATA_RDBK_0", TG_DBG_SS_DATA_RDBK_0, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("TG_DBG_SW_MX_0", TG_DBG_SW_MX_0, 0, 0x3));
            myRegs.add(new XDB::RegisterInfo("TG_D_DRV_CAL_0", TG_D_DRV_CAL_0, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("TG_D_DRV_VRN_CAL_RAM_0", TG_D_DRV_VRN_CAL_RAM_0, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("TG_D_DRV_VRN_CFG_0", TG_D_DRV_VRN_CFG_0, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("TG_D_EXP_CAL_0", TG_D_EXP_CAL_0, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("TG_D_EXP_VRN_CAL_RAM_0", TG_D_EXP_VRN_CAL_RAM_0, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("TG_D_EXP_VRN_CFG_0", TG_D_EXP_VRN_CFG_0, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("TG_D_FF_DRV_DAT_0", TG_D_FF_DRV_DAT_0, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("TG_D_FF_DRV_VRN_0", TG_D_FF_DRV_VRN_0, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("TG_D_FF_EXP_DAT_0", TG_D_FF_EXP_DAT_0, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("TG_D_FF_EXP_VRN_0", TG_D_FF_EXP_VRN_0, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("TG_D_FF_STB_0", TG_D_FF_STB_0, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("TG_D_FP_STB_RD_0", TG_D_FP_STB_RD_0, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("TG_EDGES_DIS_0", TG_EDGES_DIS_0, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("TG_EVEN_ODD_CH_MX_MOD_0", TG_EVEN_ODD_CH_MX_MOD_0, 0, 0x1f));
            myRegs.add(new XDB::RegisterInfo("TG_FAIL_MX_PF_0", TG_FAIL_MX_PF_0, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("TG_FMT_DRV_DD_0", TG_FMT_DRV_DD_0, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("TG_FMT_DRV_HIZ_0", TG_FMT_DRV_HIZ_0, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("TG_FMT_DRV_MISC_0", TG_FMT_DRV_MISC_0, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("TG_FMT_EXP_HIZ_0", TG_FMT_EXP_HIZ_0, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("TG_FMT_EXP_WIND_0", TG_FMT_EXP_WIND_0, 0, 0x1f));
            myRegs.add(new XDB::RegisterInfo("TG_FMT_FAIL_MOD_0", TG_FMT_FAIL_MOD_0, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("TG_FMT_HIZ_MOD_0", TG_FMT_HIZ_MOD_0, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("TG_FMT_LOG_RAM0_0", TG_FMT_LOG_RAM0_0, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("TG_FMT_LOG_RAM1_0", TG_FMT_LOG_RAM1_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("TG_FMT_RST_EN_0", TG_FMT_RST_EN_0, 0, 0x1f));
            myRegs.add(new XDB::RegisterInfo("TG_FP_ACCU_FAIL_0", TG_FP_ACCU_FAIL_0, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("TG_FP_FC_A_0", TG_FP_FC_A_0, 0, 0x1ffff));
            myRegs.add(new XDB::RegisterInfo("TG_FP_FC_B_0", TG_FP_FC_B_0, 0, 0x1ffff));
            myRegs.add(new XDB::RegisterInfo("TG_FP_LF_SHFT_0", TG_FP_LF_SHFT_0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("TG_FS_RAM_0", TG_FS_RAM_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("TG_FS_RAM_A_0", TG_FS_RAM_A_0, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("TG_FS_RAM_B_0", TG_FS_RAM_B_0, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("TG_FS_RAM_C_0", TG_FS_RAM_C_0, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("TG_FS_RAM_D_0", TG_FS_RAM_D_0, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("TG_HST_ADD_0", TG_HST_ADD_0, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("TG_HST_MOD_0", TG_HST_MOD_0, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("TG_HST_RAM_0", TG_HST_RAM_0, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("TG_IN_MX_ADD_M_0", TG_IN_MX_ADD_M_0, 0, 0x7f));
            myRegs.add(new XDB::RegisterInfo("TG_IN_MX_ADD_N_0", TG_IN_MX_ADD_N_0, 0, 0x7f));
            myRegs.add(new XDB::RegisterInfo("TG_IN_MX_DAT_M_0", TG_IN_MX_DAT_M_0, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("TG_IN_MX_DAT_N_0", TG_IN_MX_DAT_N_0, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("TG_IN_MX_DAT_O_0", TG_IN_MX_DAT_O_0, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("TG_IN_MX_DAT_P_0", TG_IN_MX_DAT_P_0, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("TG_LATE_FF_RAM_0", TG_LATE_FF_RAM_0, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("TG_RAM_SPARE0_0", TG_RAM_SPARE0_0, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("TG_RAM_SPARE1_0", TG_RAM_SPARE1_0, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("TG_RAM_SPARE2_0", TG_RAM_SPARE2_0, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("TG_RAM_SPARE3_0", TG_RAM_SPARE3_0, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("TG_RAM_SPARE4_0", TG_RAM_SPARE4_0, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("TG_RAM_SPARE5_0", TG_RAM_SPARE5_0, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("TG_RAM_SPARE6_0", TG_RAM_SPARE6_0, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("TG_RAM_SPARE7_0", TG_RAM_SPARE7_0, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("TG_SPARE0_0", TG_SPARE0_0, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("TG_SPARE1_0", TG_SPARE1_0, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("TG_SPARE2_0", TG_SPARE2_0, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("TG_SPARE3_0", TG_SPARE3_0, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("TG_SPARE4_0", TG_SPARE4_0, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("TG_SPARE5_0", TG_SPARE5_0, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("TG_SPARE6_0", TG_SPARE6_0, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("TG_SPARE7_0", TG_SPARE7_0, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("TG_SPARE8_0", TG_SPARE8_0, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("TG_SPARE9_0", TG_SPARE9_0, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("TG_SS_RAM_0", TG_SS_RAM_0, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("TG_SW_CLK_SRC_0", TG_SW_CLK_SRC_0, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("TG_TS_RAM_A_0", TG_TS_RAM_A_0, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("TG_TS_RAM_B_0", TG_TS_RAM_B_0, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("TG_TS_RAM_C_0", TG_TS_RAM_C_0, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("TG_TS_RAM_D_0", TG_TS_RAM_D_0, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("TG_VRN_SDB_MOD_0", TG_VRN_SDB_MOD_0, 0, 0x1));
            // Module OMNIH_1
            myRegs.add(new XDB::RegisterInfo("PG_BLK_CNTR_SEL1_1", PG_BLK_CNTR_SEL1_1, 0, 0x1f));
            myRegs.add(new XDB::RegisterInfo("PG_BLK_FAIL_CFG0_1", PG_BLK_FAIL_CFG0_1, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("PG_BLK_FAIL_CFG1_1", PG_BLK_FAIL_CFG1_1, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("PG_MD_DDUT_1", PG_MD_DDUT_1, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("TG_ALL_VRN_CAL_RAM_1", TG_ALL_VRN_CAL_RAM_1, 0, 0x3ff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(TG_ALL_VRN_CAL_RAM_1_TG_ALL_VRN_CAL_RAM), static_cast<unsigned int>(TG_ALL_VRN_CAL_RAM_1_TG_ALL_VRN_CAL_RAM), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("TG_A_DRV_CAL_1", TG_A_DRV_CAL_1, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("TG_A_DRV_VRN_CAL_RAM_1", TG_A_DRV_VRN_CAL_RAM_1, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("TG_A_DRV_VRN_CFG_1", TG_A_DRV_VRN_CFG_1, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("TG_A_EXP_CAL_1", TG_A_EXP_CAL_1, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("TG_A_EXP_VRN_CAL_RAM_1", TG_A_EXP_VRN_CAL_RAM_1, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("TG_A_EXP_VRN_CFG_1", TG_A_EXP_VRN_CFG_1, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("TG_A_FF_DRV_DAT_1", TG_A_FF_DRV_DAT_1, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("TG_A_FF_DRV_VRN_1", TG_A_FF_DRV_VRN_1, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("TG_A_FF_EXP_DAT_1", TG_A_FF_EXP_DAT_1, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("TG_A_FF_EXP_VRN_1", TG_A_FF_EXP_VRN_1, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("TG_A_FF_STB_1", TG_A_FF_STB_1, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("TG_A_FP_STB_RD_1", TG_A_FP_STB_RD_1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("TG_B_DRV_CAL_1", TG_B_DRV_CAL_1, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("TG_B_DRV_VRN_CAL_RAM_1", TG_B_DRV_VRN_CAL_RAM_1, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("TG_B_DRV_VRN_CFG_1", TG_B_DRV_VRN_CFG_1, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("TG_B_EXP_CAL_1", TG_B_EXP_CAL_1, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("TG_B_EXP_VRN_CAL_RAM_1", TG_B_EXP_VRN_CAL_RAM_1, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("TG_B_EXP_VRN_CFG_1", TG_B_EXP_VRN_CFG_1, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("TG_B_FF_DRV_DAT_1", TG_B_FF_DRV_DAT_1, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("TG_B_FF_DRV_VRN_1", TG_B_FF_DRV_VRN_1, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("TG_B_FF_EXP_DAT_1", TG_B_FF_EXP_DAT_1, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("TG_B_FF_EXP_VRN_1", TG_B_FF_EXP_VRN_1, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("TG_B_FF_STB_1", TG_B_FF_STB_1, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("TG_B_FP_STB_RD_1", TG_B_FP_STB_RD_1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("TG_CAL_MOD_1", TG_CAL_MOD_1, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("TG_CAL_RAM0_1", TG_CAL_RAM0_1, 0, 0xfff));
            myRegs.add(new XDB::RegisterInfo("TG_CAL_RAM1_1", TG_CAL_RAM1_1, 0, 0xfff));
            myRegs.add(new XDB::RegisterInfo("TG_CAL_RAM2_1", TG_CAL_RAM2_1, 0, 0xfff));
            myRegs.add(new XDB::RegisterInfo("TG_CAL_RAM3_1", TG_CAL_RAM3_1, 0, 0xfff));
            myRegs.add(new XDB::RegisterInfo("TG_CLK10_2P5_CAL_CNTR_1", TG_CLK10_2P5_CAL_CNTR_1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("TG_CLK10_2P5_CAL_MOD_1", TG_CLK10_2P5_CAL_MOD_1, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("TG_CLK10_2P5_CAL_RDBK_1", TG_CLK10_2P5_CAL_RDBK_1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("TG_CLK10_2P5_CAL_VAL_1", TG_CLK10_2P5_CAL_VAL_1, 0, 0xfffff));
            myRegs.add(new XDB::RegisterInfo("TG_C_DRV_CAL_1", TG_C_DRV_CAL_1, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("TG_C_DRV_VRN_CAL_RAM_1", TG_C_DRV_VRN_CAL_RAM_1, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("TG_C_DRV_VRN_CFG_1", TG_C_DRV_VRN_CFG_1, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("TG_C_EXP_CAL_1", TG_C_EXP_CAL_1, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("TG_C_EXP_VRN_CAL_RAM_1", TG_C_EXP_VRN_CAL_RAM_1, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("TG_C_EXP_VRN_CFG_1", TG_C_EXP_VRN_CFG_1, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("TG_C_FF_DRV_DAT_1", TG_C_FF_DRV_DAT_1, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("TG_C_FF_DRV_VRN_1", TG_C_FF_DRV_VRN_1, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("TG_C_FF_EXP_DAT_1", TG_C_FF_EXP_DAT_1, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("TG_C_FF_EXP_VRN_1", TG_C_FF_EXP_VRN_1, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("TG_C_FF_STB_1", TG_C_FF_STB_1, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("TG_C_FP_STB_RD_1", TG_C_FP_STB_RD_1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("TG_DBG_HI_CMPR_1", TG_DBG_HI_CMPR_1, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("TG_DBG_LO_CMPR_1", TG_DBG_LO_CMPR_1, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("TG_DBG_SS_DATA_MX_1", TG_DBG_SS_DATA_MX_1, 0, 0x3ffffff));
            myRegs.add(new XDB::RegisterInfo("TG_DBG_SS_DATA_RDBK_1", TG_DBG_SS_DATA_RDBK_1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("TG_DBG_SW_MX_1", TG_DBG_SW_MX_1, 0, 0x3));
            myRegs.add(new XDB::RegisterInfo("TG_D_DRV_CAL_1", TG_D_DRV_CAL_1, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("TG_D_DRV_VRN_CAL_RAM_1", TG_D_DRV_VRN_CAL_RAM_1, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("TG_D_DRV_VRN_CFG_1", TG_D_DRV_VRN_CFG_1, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("TG_D_EXP_CAL_1", TG_D_EXP_CAL_1, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("TG_D_EXP_VRN_CAL_RAM_1", TG_D_EXP_VRN_CAL_RAM_1, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("TG_D_EXP_VRN_CFG_1", TG_D_EXP_VRN_CFG_1, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("TG_D_FF_DRV_DAT_1", TG_D_FF_DRV_DAT_1, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("TG_D_FF_DRV_VRN_1", TG_D_FF_DRV_VRN_1, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("TG_D_FF_EXP_DAT_1", TG_D_FF_EXP_DAT_1, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("TG_D_FF_EXP_VRN_1", TG_D_FF_EXP_VRN_1, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("TG_D_FF_STB_1", TG_D_FF_STB_1, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("TG_D_FP_STB_RD_1", TG_D_FP_STB_RD_1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("TG_EDGES_DIS_1", TG_EDGES_DIS_1, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("TG_EVEN_ODD_CH_MX_MOD_1", TG_EVEN_ODD_CH_MX_MOD_1, 0, 0x1f));
            myRegs.add(new XDB::RegisterInfo("TG_FAIL_MX_PF_1", TG_FAIL_MX_PF_1, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("TG_FMT_DRV_DD_1", TG_FMT_DRV_DD_1, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("TG_FMT_DRV_HIZ_1", TG_FMT_DRV_HIZ_1, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("TG_FMT_DRV_MISC_1", TG_FMT_DRV_MISC_1, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("TG_FMT_EXP_HIZ_1", TG_FMT_EXP_HIZ_1, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("TG_FMT_EXP_WIND_1", TG_FMT_EXP_WIND_1, 0, 0x1f));
            myRegs.add(new XDB::RegisterInfo("TG_FMT_FAIL_MOD_1", TG_FMT_FAIL_MOD_1, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("TG_FMT_HIZ_MOD_1", TG_FMT_HIZ_MOD_1, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("TG_FMT_LOG_RAM0_1", TG_FMT_LOG_RAM0_1, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("TG_FMT_LOG_RAM1_1", TG_FMT_LOG_RAM1_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("TG_FMT_RST_EN_1", TG_FMT_RST_EN_1, 0, 0x1f));
            myRegs.add(new XDB::RegisterInfo("TG_FP_ACCU_FAIL_1", TG_FP_ACCU_FAIL_1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("TG_FP_FC_A_1", TG_FP_FC_A_1, 0, 0x1ffff));
            myRegs.add(new XDB::RegisterInfo("TG_FP_FC_B_1", TG_FP_FC_B_1, 0, 0x1ffff));
            myRegs.add(new XDB::RegisterInfo("TG_FP_LF_SHFT_1", TG_FP_LF_SHFT_1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("TG_FS_RAM_1", TG_FS_RAM_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("TG_FS_RAM_A_1", TG_FS_RAM_A_1, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("TG_FS_RAM_B_1", TG_FS_RAM_B_1, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("TG_FS_RAM_C_1", TG_FS_RAM_C_1, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("TG_FS_RAM_D_1", TG_FS_RAM_D_1, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("TG_HST_ADD_1", TG_HST_ADD_1, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("TG_HST_MOD_1", TG_HST_MOD_1, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("TG_HST_RAM_1", TG_HST_RAM_1, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("TG_IN_MX_ADD_M_1", TG_IN_MX_ADD_M_1, 0, 0x7f));
            myRegs.add(new XDB::RegisterInfo("TG_IN_MX_ADD_N_1", TG_IN_MX_ADD_N_1, 0, 0x7f));
            myRegs.add(new XDB::RegisterInfo("TG_IN_MX_DAT_M_1", TG_IN_MX_DAT_M_1, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("TG_IN_MX_DAT_N_1", TG_IN_MX_DAT_N_1, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("TG_IN_MX_DAT_O_1", TG_IN_MX_DAT_O_1, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("TG_IN_MX_DAT_P_1", TG_IN_MX_DAT_P_1, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("TG_LATE_FF_RAM_1", TG_LATE_FF_RAM_1, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("TG_RAM_SPARE0_1", TG_RAM_SPARE0_1, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("TG_RAM_SPARE1_1", TG_RAM_SPARE1_1, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("TG_RAM_SPARE2_1", TG_RAM_SPARE2_1, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("TG_RAM_SPARE3_1", TG_RAM_SPARE3_1, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("TG_RAM_SPARE4_1", TG_RAM_SPARE4_1, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("TG_RAM_SPARE5_1", TG_RAM_SPARE5_1, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("TG_RAM_SPARE6_1", TG_RAM_SPARE6_1, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("TG_RAM_SPARE7_1", TG_RAM_SPARE7_1, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("TG_SPARE0_1", TG_SPARE0_1, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("TG_SPARE1_1", TG_SPARE1_1, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("TG_SPARE2_1", TG_SPARE2_1, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("TG_SPARE3_1", TG_SPARE3_1, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("TG_SPARE4_1", TG_SPARE4_1, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("TG_SPARE5_1", TG_SPARE5_1, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("TG_SPARE6_1", TG_SPARE6_1, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("TG_SPARE7_1", TG_SPARE7_1, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("TG_SPARE8_1", TG_SPARE8_1, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("TG_SPARE9_1", TG_SPARE9_1, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("TG_SS_RAM_1", TG_SS_RAM_1, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("TG_SW_CLK_SRC_1", TG_SW_CLK_SRC_1, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("TG_TS_RAM_A_1", TG_TS_RAM_A_1, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("TG_TS_RAM_B_1", TG_TS_RAM_B_1, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("TG_TS_RAM_C_1", TG_TS_RAM_C_1, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("TG_TS_RAM_D_1", TG_TS_RAM_D_1, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("TG_VRN_SDB_MOD_1", TG_VRN_SDB_MOD_1, 0, 0x1));
        }
#endif // INSTALL_REGTABLE
      } // End DPIN96_OMNI

#ifdef INSTALL_REGTABLE
      void installRegTable(XDB::RegisterTable *tbl) {

        DPIN96_BI::installRegTable(tbl);

        DPIN96_IC::installRegTable(tbl);

        DPIN96_IC_32MEG::installRegTable(tbl);

        VMC_64MEG::installRegTable(tbl);

        DPIN96_VMC::installRegTable(tbl);

        DPIN96_VMC_32MEG::installRegTable(tbl);

        DPIN96_OMNI::installRegTable(tbl);

      }
#endif // INSTALL_REGTABLE
    } // namespace DMD
  } // namespace DMD_DPIN96
} // namespace LTXC

#endif   // end of file
