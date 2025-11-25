#if !defined(_PHX_HCVI_H_)
#define _PHX_HCVI_H_

#include "testerbus/xdb/RegTypes.h"

namespace LTXC {
  namespace PHX_HCVI {
    namespace SEG0 {
      namespace CPIN { 
     // Begin Module CPI_Seg0_Page01
        // Definitions for CPI_Seg0_Page01::SEG_DIAG
        constexpr  XDB::REG_ADDR_TYPE SEG_DIAG = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG_DIAG_B3 = 0xff000000;
        constexpr   int SEG_DIAG_B3_OFFSET = 24;
        constexpr   int SEG_DIAG_B3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG_DIAG_B2 = 0xff0000;
        constexpr   int SEG_DIAG_B2_OFFSET = 16;
        constexpr   int SEG_DIAG_B2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG_DIAG_B1 = 0xff00;
        constexpr   int SEG_DIAG_B1_OFFSET = 8;
        constexpr   int SEG_DIAG_B1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG_DIAG_N1 = 0xf0;
        constexpr   int SEG_DIAG_N1_OFFSET = 4;
        constexpr   int SEG_DIAG_N1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG_DIAG_N0 = 0xf;
        constexpr   int SEG_DIAG_N0_OFFSET = 0;
        constexpr   int SEG_DIAG_N0_RESET = 0x0;
        // Definitions for CPI_Seg0_Page01::TAGDELAY
        constexpr  XDB::REG_ADDR_TYPE TAGDELAY = 0x4;
        constexpr   XDB::REG_MASK_TYPE TAGDELAY_TAG = 0xff000000;
        constexpr   int TAGDELAY_TAG_OFFSET = 24;
        constexpr   int TAGDELAY_TAG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TAGDELAY_DLY = 0xffffff;
        constexpr   int TAGDELAY_DLY_OFFSET = 0;
        constexpr   int TAGDELAY_DLY_RESET = 0x0;
        // Definitions for CPI_Seg0_Page01::SEG0_STATL
        constexpr  XDB::REG_ADDR_TYPE SEG0_STATL = 0x8;
        constexpr   XDB::REG_MASK_TYPE SEG0_STATL_EVC_STAT = 0xff000000;
        constexpr   int SEG0_STATL_EVC_STAT_OFFSET = 24;
        constexpr   XDB::REG_MASK_TYPE SEG0_STATL_OPA_STAUS = 0xff0000;
        constexpr   int SEG0_STATL_OPA_STAUS_OFFSET = 16;
        constexpr   int SEG0_STATL_OPA_STAUS_RESET = 0x40;
        constexpr   XDB::REG_MASK_TYPE SEG0_STATL_IPP_STATUS = 0xff00;
        constexpr   int SEG0_STATL_IPP_STATUS_OFFSET = 8;
        constexpr   int SEG0_STATL_IPP_STATUS_RESET = 0x40;
        constexpr   XDB::REG_MASK_TYPE SEG0_STATL_WCHDOG = 0x4;
        constexpr   int SEG0_STATL_WCHDOG_OFFSET = 2;
        constexpr   int SEG0_STATL_WCHDOG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG0_STATL_TIMEOUT_STATUS = 0x2;
        constexpr   int SEG0_STATL_TIMEOUT_STATUS_OFFSET = 1;
        constexpr   int SEG0_STATL_TIMEOUT_STATUS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG0_STATL_MSI_TIMEOUT_STATUS = 0x1;
        constexpr   int SEG0_STATL_MSI_TIMEOUT_STATUS_OFFSET = 0;
        constexpr   int SEG0_STATL_MSI_TIMEOUT_STATUS_RESET = 0x0;
        // Definitions for CPI_Seg0_Page01::SEG0_STATU
        constexpr  XDB::REG_ADDR_TYPE SEG0_STATU = 0xc;
        constexpr   XDB::REG_MASK_TYPE SEG0_STATU_SEG_TAG = 0xff000000;
        constexpr   int SEG0_STATU_SEG_TAG_OFFSET = 24;
        constexpr   int SEG0_STATU_SEG_TAG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG0_STATU_SQR_STAT = 0xff;
        constexpr   int SEG0_STATU_SQR_STAT_OFFSET = 0;
        constexpr   int SEG0_STATU_SQR_STAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Page01::SEG0_CTL
        constexpr  XDB::REG_ADDR_TYPE SEG0_CTL = 0x10;
        constexpr   XDB::REG_MASK_TYPE SEG0_CTL_BP_HVAUTHZD_NC_WE = 0x2000;
        constexpr   int SEG0_CTL_BP_HVAUTHZD_NC_WE_OFFSET = 13;
        constexpr   XDB::REG_MASK_TYPE SEG0_CTL_BP_HVAUTHZD_NC = 0x1000;
        constexpr   int SEG0_CTL_BP_HVAUTHZD_NC_OFFSET = 12;
        constexpr   int SEG0_CTL_BP_HVAUTHZD_NC_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SEG0_CTL_HVAUTHZD_OVR_WE = 0x800;
        constexpr   int SEG0_CTL_HVAUTHZD_OVR_WE_OFFSET = 11;
        constexpr   XDB::REG_MASK_TYPE SEG0_CTL_HVAUTHZD_OVR = 0x600;
        constexpr   int SEG0_CTL_HVAUTHZD_OVR_OFFSET = 9;
        constexpr   int SEG0_CTL_HVAUTHZD_OVR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG0_CTL_IC_HVAUTHZD = 0x100;
        constexpr   int SEG0_CTL_IC_HVAUTHZD_OFFSET = 8;
        constexpr   XDB::REG_MASK_TYPE SEG0_CTL_BP_HVAUTHZD = 0x80;
        constexpr   int SEG0_CTL_BP_HVAUTHZD_OFFSET = 7;
        constexpr   XDB::REG_MASK_TYPE SEG0_CTL_TMO_WE = 0x40;
        constexpr   int SEG0_CTL_TMO_WE_OFFSET = 6;
        constexpr   int SEG0_CTL_TMO_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG0_CTL_TMO = 0x3f;
        constexpr   int SEG0_CTL_TMO_OFFSET = 0;
        constexpr   int SEG0_CTL_TMO_RESET = 0xa;
        // Definitions for CPI_Seg0_Page01::CKR_RST
        constexpr  XDB::REG_ADDR_TYPE CKR_RST = 0x18;
        constexpr   XDB::REG_MASK_TYPE CKR_RST_PCIE_RST = 0x8;
        constexpr   int CKR_RST_PCIE_RST_OFFSET = 3;
        constexpr   int CKR_RST_PCIE_RST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CKR_RST_SDR_RST = 0x4;
        constexpr   int CKR_RST_SDR_RST_OFFSET = 2;
        constexpr   int CKR_RST_SDR_RST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CKR_RST_LCL_RST = 0x2;
        constexpr   int CKR_RST_LCL_RST_OFFSET = 1;
        constexpr   int CKR_RST_LCL_RST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CKR_RST_GLBL_RST = 0x1;
        constexpr   int CKR_RST_GLBL_RST_OFFSET = 0;
        constexpr   int CKR_RST_GLBL_RST_RESET = 0x0;
        // Definitions for CPI_Seg0_Page01::DCSYNC_CLK
        constexpr  XDB::REG_ADDR_TYPE DCSYNC_CLK = 0x1c;
        constexpr   XDB::REG_MASK_TYPE DCSYNC_CLK_CNT = 0xffff;
        constexpr   int DCSYNC_CLK_CNT_OFFSET = 0;
        constexpr   int DCSYNC_CLK_CNT_RESET = 0x140;
        // Definitions for CPI_Seg0_Page01::CALBUS
        constexpr  XDB::REG_ADDR_TYPE CALBUS = 0x20;
        constexpr   XDB::REG_MASK_TYPE CALBUS_CVAL_WE = 0x80000000;
        constexpr   int CALBUS_CVAL_WE_OFFSET = 31;
        constexpr   int CALBUS_CVAL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CALBUS_CVAL = 0x7fff0000;
        constexpr   int CALBUS_CVAL_OFFSET = 16;
        constexpr   int CALBUS_CVAL_RESET = 0x1388;
        constexpr   XDB::REG_MASK_TYPE CALBUS_STORE_ALL = 0x1000;
        constexpr   int CALBUS_STORE_ALL_OFFSET = 12;
        constexpr   int CALBUS_STORE_ALL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CALBUS_CBRST = 0x800;
        constexpr   int CALBUS_CBRST_OFFSET = 11;
        constexpr   XDB::REG_MASK_TYPE CALBUS_CBUSY = 0x400;
        constexpr   int CALBUS_CBUSY_OFFSET = 10;
        constexpr   int CALBUS_CBUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CALBUS_G_WE = 0x200;
        constexpr   int CALBUS_G_WE_OFFSET = 9;
        constexpr   int CALBUS_G_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CALBUS_G = 0x100;
        constexpr   int CALBUS_G_OFFSET = 8;
        constexpr   int CALBUS_G_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CALBUS_LS_WE = 0x80;
        constexpr   int CALBUS_LS_WE_OFFSET = 7;
        constexpr   int CALBUS_LS_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CALBUS_LS = 0x40;
        constexpr   int CALBUS_LS_OFFSET = 6;
        constexpr   int CALBUS_LS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CALBUS_HS_WE = 0x20;
        constexpr   int CALBUS_HS_WE_OFFSET = 5;
        constexpr   int CALBUS_HS_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CALBUS_HS = 0x10;
        constexpr   int CALBUS_HS_OFFSET = 4;
        constexpr   int CALBUS_HS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CALBUS_LF_WE = 0x8;
        constexpr   int CALBUS_LF_WE_OFFSET = 3;
        constexpr   int CALBUS_LF_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CALBUS_LF = 0x4;
        constexpr   int CALBUS_LF_OFFSET = 2;
        constexpr   int CALBUS_LF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CALBUS_HF_WE = 0x2;
        constexpr   int CALBUS_HF_WE_OFFSET = 1;
        constexpr   int CALBUS_HF_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CALBUS_HF = 0x1;
        constexpr   int CALBUS_HF_OFFSET = 0;
        constexpr   int CALBUS_HF_RESET = 0x0;
        // Definitions for CPI_Seg0_Page01::DCSYNC_CLK2
        constexpr  XDB::REG_ADDR_TYPE DCSYNC_CLK2 = 0x24;
        constexpr   XDB::REG_MASK_TYPE DCSYNC_CLK2_MODE = 0x80000000;
        constexpr   int DCSYNC_CLK2_MODE_OFFSET = 31;
        constexpr   XDB::REG_MASK_TYPE DCSYNC_CLK2_SWMODE_WE = 0x40000000;
        constexpr   int DCSYNC_CLK2_SWMODE_WE_OFFSET = 30;
        constexpr   XDB::REG_MASK_TYPE DCSYNC_CLK2_SWMODE = 0x20000000;
        constexpr   int DCSYNC_CLK2_SWMODE_OFFSET = 29;
        constexpr   int DCSYNC_CLK2_SWMODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCSYNC_CLK2_SEL_WE = 0x10000000;
        constexpr   int DCSYNC_CLK2_SEL_WE_OFFSET = 28;
        constexpr   XDB::REG_MASK_TYPE DCSYNC_CLK2_SEL = 0xc000000;
        constexpr   int DCSYNC_CLK2_SEL_OFFSET = 26;
        constexpr   int DCSYNC_CLK2_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCSYNC_CLK2_EN_WE = 0x400000;
        constexpr   int DCSYNC_CLK2_EN_WE_OFFSET = 22;
        constexpr   XDB::REG_MASK_TYPE DCSYNC_CLK2_EN = 0x200000;
        constexpr   int DCSYNC_CLK2_EN_OFFSET = 21;
        constexpr   int DCSYNC_CLK2_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCSYNC_CLK2_RST = 0x100000;
        constexpr   int DCSYNC_CLK2_RST_OFFSET = 20;
        constexpr   XDB::REG_MASK_TYPE DCSYNC_CLK2_PHASE_WE = 0x80000;
        constexpr   int DCSYNC_CLK2_PHASE_WE_OFFSET = 19;
        constexpr   XDB::REG_MASK_TYPE DCSYNC_CLK2_PHASE = 0x60000;
        constexpr   int DCSYNC_CLK2_PHASE_OFFSET = 17;
        constexpr   XDB::REG_MASK_TYPE DCSYNC_CLK2_CNT_WE = 0x10000;
        constexpr   int DCSYNC_CLK2_CNT_WE_OFFSET = 16;
        constexpr   XDB::REG_MASK_TYPE DCSYNC_CLK2_CNT = 0xffff;
        constexpr   int DCSYNC_CLK2_CNT_OFFSET = 0;
        constexpr   int DCSYNC_CLK2_CNT_RESET = 0x50;
        // Definitions for CPI_Seg0_Page01::BRDCST_EN
        constexpr  XDB::REG_ADDR_TYPE BRDCST_EN = 0x28;
        constexpr   XDB::REG_MASK_TYPE BRDCST_EN_SEG_WE = 0x10;
        constexpr   int BRDCST_EN_SEG_WE_OFFSET = 4;
        constexpr   int BRDCST_EN_SEG_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BRDCST_EN_SEG = 0xf;
        constexpr   int BRDCST_EN_SEG_OFFSET = 0;
        constexpr   int BRDCST_EN_SEG_RESET = 0x0;
        // Definitions for CPI_Seg0_Page01::BRDCST_MRW
        constexpr  XDB::REG_ADDR_TYPE BRDCST_MRW = 0x2c;
        constexpr   XDB::REG_MASK_TYPE BRDCST_MRW_CNT = 0xffff;
        constexpr   int BRDCST_MRW_CNT_OFFSET = 0;
        constexpr   int BRDCST_MRW_CNT_RESET = 0x0;
        // Definitions for CPI_Seg0_Page01::BRDCST_MRR
        constexpr  XDB::REG_ADDR_TYPE BRDCST_MRR = 0x30;
        constexpr   XDB::REG_MASK_TYPE BRDCST_MRR_CNT = 0xffff;
        constexpr   int BRDCST_MRR_CNT_OFFSET = 0;
        constexpr   int BRDCST_MRR_CNT_RESET = 0x0;
        // Definitions for CPI_Seg0_Page01::BAR5_MRR
        constexpr  XDB::REG_ADDR_TYPE BAR5_MRR = 0x34;
        constexpr   XDB::REG_MASK_TYPE BAR5_MRR_DAT = 0xffffffff;
        constexpr   int BAR5_MRR_DAT_OFFSET = 0;
        constexpr   int BAR5_MRR_DAT_RESET = 0xdeadbad0;
        // Definitions for CPI_Seg0_Page01::FPGA_REV
        constexpr  XDB::REG_ADDR_TYPE FPGA_REV = 0xfc;
        constexpr   XDB::REG_MASK_TYPE FPGA_REV_MAJOR = 0xff0000;
        constexpr   int FPGA_REV_MAJOR_OFFSET = 16;
        constexpr   XDB::REG_MASK_TYPE FPGA_REV_MINOR = 0xff00;
        constexpr   int FPGA_REV_MINOR_OFFSET = 8;
        constexpr   XDB::REG_MASK_TYPE FPGA_REV_REV = 0xff;
        constexpr   int FPGA_REV_REV_OFFSET = 0;
        // Definitions for CPI_Seg0_Page01::ITR_CTL
        constexpr  XDB::REG_ADDR_TYPE ITR_CTL = 0x144;
        constexpr   XDB::REG_MASK_TYPE ITR_CTL_MSI_INC_WE = 0x20000;
        constexpr   int ITR_CTL_MSI_INC_WE_OFFSET = 17;
        constexpr   int ITR_CTL_MSI_INC_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ITR_CTL_MSI_INC = 0x10000;
        constexpr   int ITR_CTL_MSI_INC_OFFSET = 16;
        constexpr   int ITR_CTL_MSI_INC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ITR_CTL_INTRPT_MSI_WE = 0x8000;
        constexpr   int ITR_CTL_INTRPT_MSI_WE_OFFSET = 15;
        constexpr   int ITR_CTL_INTRPT_MSI_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ITR_CTL_INTRPT_MSI = 0x4000;
        constexpr   int ITR_CTL_INTRPT_MSI_OFFSET = 14;
        constexpr   int ITR_CTL_INTRPT_MSI_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ITR_CTL_INTRPT_EN_WE = 0x2000;
        constexpr   int ITR_CTL_INTRPT_EN_WE_OFFSET = 13;
        constexpr   int ITR_CTL_INTRPT_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ITR_CTL_INTRPT_EN = 0x1000;
        constexpr   int ITR_CTL_INTRPT_EN_OFFSET = 12;
        constexpr   int ITR_CTL_INTRPT_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ITR_CTL_MIR_EN_WE = 0x800;
        constexpr   int ITR_CTL_MIR_EN_WE_OFFSET = 11;
        constexpr   int ITR_CTL_MIR_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ITR_CTL_MIR_EN = 0x400;
        constexpr   int ITR_CTL_MIR_EN_OFFSET = 10;
        constexpr   int ITR_CTL_MIR_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ITR_CTL_CLR_ERR_WE = 0x200;
        constexpr   int ITR_CTL_CLR_ERR_WE_OFFSET = 9;
        constexpr   int ITR_CTL_CLR_ERR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ITR_CTL_CLR_ERR = 0x100;
        constexpr   int ITR_CTL_CLR_ERR_OFFSET = 8;
        constexpr   int ITR_CTL_CLR_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ITR_CTL_HOLD_OFF_WE = 0x80;
        constexpr   int ITR_CTL_HOLD_OFF_WE_OFFSET = 7;
        constexpr   int ITR_CTL_HOLD_OFF_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ITR_CTL_HOLD_OFF = 0x70;
        constexpr   int ITR_CTL_HOLD_OFF_OFFSET = 4;
        constexpr   int ITR_CTL_HOLD_OFF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ITR_CTL_WD_TIMER_WE = 0x8;
        constexpr   int ITR_CTL_WD_TIMER_WE_OFFSET = 3;
        constexpr   int ITR_CTL_WD_TIMER_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ITR_CTL_WD_TIMER = 0x7;
        constexpr   int ITR_CTL_WD_TIMER_OFFSET = 0;
        constexpr   int ITR_CTL_WD_TIMER_RESET = 0x0;
        // Definitions for CPI_Seg0_Page01::MIR_CPUL
        constexpr  XDB::REG_ADDR_TYPE MIR_CPUL = 0x148;
        constexpr   XDB::REG_MASK_TYPE MIR_CPUL_ADDR = 0xffffffff;
        constexpr   int MIR_CPUL_ADDR_OFFSET = 0;
        constexpr   int MIR_CPUL_ADDR_RESET = 0x0;
        // Definitions for CPI_Seg0_Page01::MIR_CPUU
        constexpr  XDB::REG_ADDR_TYPE MIR_CPUU = 0x14c;
        constexpr   XDB::REG_MASK_TYPE MIR_CPUU_ADDR = 0xffffffff;
        constexpr   int MIR_CPUU_ADDR_OFFSET = 0;
        constexpr   int MIR_CPUU_ADDR_RESET = 0x0;
      // End Module CPI_Seg0_Page01
      // Begin Module CPI_Itr_Control
        // Definitions for CPI_Itr_Control::MIR_MSKL_S0
        constexpr  XDB::REG_ADDR_TYPE MIR_MSKL_S0 = 0x100;
        constexpr   XDB::REG_MASK_TYPE MIR_MSKL_S0_DAT = 0xffffffff;
        constexpr   int MIR_MSKL_S0_DAT_OFFSET = 0;
        constexpr   int MIR_MSKL_S0_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::MIR_MSKU_S0
        constexpr  XDB::REG_ADDR_TYPE MIR_MSKU_S0 = 0x104;
        constexpr   XDB::REG_MASK_TYPE MIR_MSKU_S0_DAT = 0xffffff;
        constexpr   int MIR_MSKU_S0_DAT_OFFSET = 0;
        constexpr   int MIR_MSKU_S0_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_POLL_S0
        constexpr  XDB::REG_ADDR_TYPE ITR_POLL_S0 = 0x108;
        constexpr   XDB::REG_MASK_TYPE ITR_POLL_S0_DAT = 0xffffffff;
        constexpr   int ITR_POLL_S0_DAT_OFFSET = 0;
        constexpr   int ITR_POLL_S0_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_POLU_S0
        constexpr  XDB::REG_ADDR_TYPE ITR_POLU_S0 = 0x10c;
        constexpr   XDB::REG_MASK_TYPE ITR_POLU_S0_DAT = 0xffffff;
        constexpr   int ITR_POLU_S0_DAT_OFFSET = 0;
        constexpr   int ITR_POLU_S0_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_EDGL_S0
        constexpr  XDB::REG_ADDR_TYPE ITR_EDGL_S0 = 0x110;
        constexpr   XDB::REG_MASK_TYPE ITR_EDGL_S0_DAT = 0xffffffff;
        constexpr   int ITR_EDGL_S0_DAT_OFFSET = 0;
        constexpr   int ITR_EDGL_S0_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_EDGU_S0
        constexpr  XDB::REG_ADDR_TYPE ITR_EDGU_S0 = 0x114;
        constexpr   XDB::REG_MASK_TYPE ITR_EDGU_S0_DAT = 0xffffff;
        constexpr   int ITR_EDGU_S0_DAT_OFFSET = 0;
        constexpr   int ITR_EDGU_S0_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_ENAL_S0
        constexpr  XDB::REG_ADDR_TYPE ITR_ENAL_S0 = 0x118;
        constexpr   XDB::REG_MASK_TYPE ITR_ENAL_S0_DAT = 0xffffffff;
        constexpr   int ITR_ENAL_S0_DAT_OFFSET = 0;
        constexpr   int ITR_ENAL_S0_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_ENAU_S0
        constexpr  XDB::REG_ADDR_TYPE ITR_ENAU_S0 = 0x11c;
        constexpr   XDB::REG_MASK_TYPE ITR_ENAU_S0_DAT = 0x1ffffff;
        constexpr   int ITR_ENAU_S0_DAT_OFFSET = 0;
        constexpr   int ITR_ENAU_S0_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_MODL_S0
        constexpr  XDB::REG_ADDR_TYPE ITR_MODL_S0 = 0x120;
        constexpr   XDB::REG_MASK_TYPE ITR_MODL_S0_DAT = 0xffffffff;
        constexpr   int ITR_MODL_S0_DAT_OFFSET = 0;
        constexpr   int ITR_MODL_S0_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_MODU_S0
        constexpr  XDB::REG_ADDR_TYPE ITR_MODU_S0 = 0x124;
        constexpr   XDB::REG_MASK_TYPE ITR_MODU_S0_DAT = 0xffffff;
        constexpr   int ITR_MODU_S0_DAT_OFFSET = 0;
        constexpr   int ITR_MODU_S0_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_CAUSL_S0
        constexpr  XDB::REG_ADDR_TYPE ITR_CAUSL_S0 = 0x128;
        constexpr   XDB::REG_MASK_TYPE ITR_CAUSL_S0_DAT = 0xffffffff;
        constexpr   int ITR_CAUSL_S0_DAT_OFFSET = 0;
        constexpr   int ITR_CAUSL_S0_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_CAUSU_S0
        constexpr  XDB::REG_ADDR_TYPE ITR_CAUSU_S0 = 0x12c;
        constexpr   XDB::REG_MASK_TYPE ITR_CAUSU_S0_DAT = 0xffffff;
        constexpr   int ITR_CAUSU_S0_DAT_OFFSET = 0;
        constexpr   int ITR_CAUSU_S0_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_CFALL_S0
        constexpr  XDB::REG_ADDR_TYPE ITR_CFALL_S0 = 0x130;
        constexpr   XDB::REG_MASK_TYPE ITR_CFALL_S0_DAT = 0xffffffff;
        constexpr   int ITR_CFALL_S0_DAT_OFFSET = 0;
        constexpr   int ITR_CFALL_S0_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_CFALU_S0
        constexpr  XDB::REG_ADDR_TYPE ITR_CFALU_S0 = 0x134;
        constexpr   XDB::REG_MASK_TYPE ITR_CFALU_S0_DAT = 0xffffff;
        constexpr   int ITR_CFALU_S0_DAT_OFFSET = 0;
        constexpr   int ITR_CFALU_S0_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::MIR_ACCL_S0
        constexpr  XDB::REG_ADDR_TYPE MIR_ACCL_S0 = 0x138;
        constexpr   XDB::REG_MASK_TYPE MIR_ACCL_S0_DAT = 0xffffffff;
        constexpr   int MIR_ACCL_S0_DAT_OFFSET = 0;
        // Definitions for CPI_Itr_Control::MIR_ACCU_S0
        constexpr  XDB::REG_ADDR_TYPE MIR_ACCU_S0 = 0x13c;
        constexpr   XDB::REG_MASK_TYPE MIR_ACCU_S0_DAT = 0x1ffffff;
        constexpr   int MIR_ACCU_S0_DAT_OFFSET = 0;
        // Definitions for CPI_Itr_Control::MIR_CTR_S0
        constexpr  XDB::REG_ADDR_TYPE MIR_CTR_S0 = 0x140;
        constexpr   XDB::REG_MASK_TYPE MIR_CTR_S0_DAT = 0xffff;
        constexpr   int MIR_CTR_S0_DAT_OFFSET = 0;
        constexpr   int MIR_CTR_S0_DAT_RESET = 0x0;
      // End Module CPI_Itr_Control
      // Begin Module CPI_Seg0_Event
        // Definitions for CPI_Seg0_Event::ETX_CSR
        constexpr  XDB::REG_ADDR_TYPE ETX_CSR = 0x200;
        constexpr   XDB::REG_MASK_TYPE ETX_CSR_FDAT_WE = 0x40000000;
        constexpr   int ETX_CSR_FDAT_WE_OFFSET = 30;
        constexpr   XDB::REG_MASK_TYPE ETX_CSR_FDAT = 0x3f000000;
        constexpr   int ETX_CSR_FDAT_OFFSET = 24;
        constexpr   int ETX_CSR_FDAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ETX_CSR_FLDBG_WE = 0x100;
        constexpr   int ETX_CSR_FLDBG_WE_OFFSET = 8;
        constexpr   XDB::REG_MASK_TYPE ETX_CSR_FLDBG = 0xc0;
        constexpr   int ETX_CSR_FLDBG_OFFSET = 6;
        constexpr   XDB::REG_MASK_TYPE ETX_CSR_TXI_WE = 0x20;
        constexpr   int ETX_CSR_TXI_WE_OFFSET = 5;
        constexpr   XDB::REG_MASK_TYPE ETX_CSR_TXI = 0x10;
        constexpr   int ETX_CSR_TXI_OFFSET = 4;
        constexpr   int ETX_CSR_TXI_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ETX_CSR_PLLCK = 0x8;
        constexpr   int ETX_CSR_PLLCK_OFFSET = 3;
        constexpr   XDB::REG_MASK_TYPE ETX_CSR_SRC_WE = 0x4;
        constexpr   int ETX_CSR_SRC_WE_OFFSET = 2;
        constexpr   XDB::REG_MASK_TYPE ETX_CSR_SRC = 0x3;
        constexpr   int ETX_CSR_SRC_OFFSET = 0;
        constexpr   int ETX_CSR_SRC_RESET = 0x1;
        // Definitions for CPI_Seg0_Event::ERX_CSR
        constexpr  XDB::REG_ADDR_TYPE ERX_CSR = 0x204;
        constexpr   XDB::REG_MASK_TYPE ERX_CSR_RXD = 0xfc000000;
        constexpr   int ERX_CSR_RXD_OFFSET = 26;
        constexpr   XDB::REG_MASK_TYPE ERX_CSR_LP_WE = 0x2000000;
        constexpr   int ERX_CSR_LP_WE_OFFSET = 25;
        constexpr   XDB::REG_MASK_TYPE ERX_CSR_LP = 0x1000000;
        constexpr   int ERX_CSR_LP_OFFSET = 24;
        constexpr   int ERX_CSR_LP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ERX_CSR_RPHS_WE = 0x800000;
        constexpr   int ERX_CSR_RPHS_WE_OFFSET = 23;
        constexpr   XDB::REG_MASK_TYPE ERX_CSR_RPHS = 0x600000;
        constexpr   int ERX_CSR_RPHS_OFFSET = 21;
        constexpr   int ERX_CSR_RPHS_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE ERX_CSR_SM = 0x1f0000;
        constexpr   int ERX_CSR_SM_OFFSET = 16;
        constexpr   int ERX_CSR_SM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ERX_CSR_PLLEN_WE = 0x8000;
        constexpr   int ERX_CSR_PLLEN_WE_OFFSET = 15;
        constexpr   XDB::REG_MASK_TYPE ERX_CSR_PLLEN = 0x4000;
        constexpr   int ERX_CSR_PLLEN_OFFSET = 14;
        constexpr   int ERX_CSR_PLLEN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ERX_CSR_EN_WE = 0x2000;
        constexpr   int ERX_CSR_EN_WE_OFFSET = 13;
        constexpr   XDB::REG_MASK_TYPE ERX_CSR_EN = 0x1000;
        constexpr   int ERX_CSR_EN_OFFSET = 12;
        constexpr   int ERX_CSR_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ERX_CSR_CHKR_WE = 0x800;
        constexpr   int ERX_CSR_CHKR_WE_OFFSET = 11;
        constexpr   XDB::REG_MASK_TYPE ERX_CSR_CHKR_SOE = 0x400;
        constexpr   int ERX_CSR_CHKR_SOE_OFFSET = 10;
        constexpr   int ERX_CSR_CHKR_SOE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ERX_CSR_CHKR = 0x300;
        constexpr   int ERX_CSR_CHKR_OFFSET = 8;
        constexpr   int ERX_CSR_CHKR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ERX_CSR_CHKERR = 0x80;
        constexpr   int ERX_CSR_CHKERR_OFFSET = 7;
        constexpr   int ERX_CSR_CHKERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ERX_CSR_APEND = 0x40;
        constexpr   int ERX_CSR_APEND_OFFSET = 6;
        constexpr   int ERX_CSR_APEND_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE ERX_CSR_ABUSY = 0x20;
        constexpr   int ERX_CSR_ABUSY_OFFSET = 5;
        constexpr   int ERX_CSR_ABUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ERX_CSR_ADONE = 0x10;
        constexpr   int ERX_CSR_ADONE_OFFSET = 4;
        constexpr   int ERX_CSR_ADONE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ERX_CSR_AULCK = 0x8;
        constexpr   int ERX_CSR_AULCK_OFFSET = 3;
        constexpr   XDB::REG_MASK_TYPE ERX_CSR_ALCK = 0x4;
        constexpr   int ERX_CSR_ALCK_OFFSET = 2;
        constexpr   int ERX_CSR_ALCK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ERX_CSR_AERR = 0x2;
        constexpr   int ERX_CSR_AERR_OFFSET = 1;
        constexpr   int ERX_CSR_AERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ERX_CSR_LNKERR = 0x1;
        constexpr   int ERX_CSR_LNKERR_OFFSET = 0;
        constexpr   int ERX_CSR_LNKERR_RESET = 0x0;
        // Definitions for CPI_Seg0_Event::EMSYNC_OP
        constexpr  XDB::REG_ADDR_TYPE EMSYNC_OP = 0x208;
        constexpr   XDB::REG_MASK_TYPE EMSYNC_OP_LMSYNC = 0x10000000;
        constexpr   int EMSYNC_OP_LMSYNC_OFFSET = 28;
        constexpr   XDB::REG_MASK_TYPE EMSYNC_OP_LAST = 0xfff0000;
        constexpr   int EMSYNC_OP_LAST_OFFSET = 16;
        constexpr   XDB::REG_MASK_TYPE EMSYNC_OP_DAT_WE = 0x1000;
        constexpr   int EMSYNC_OP_DAT_WE_OFFSET = 12;
        constexpr   XDB::REG_MASK_TYPE EMSYNC_OP_DAT = 0xfff;
        constexpr   int EMSYNC_OP_DAT_OFFSET = 0;
        constexpr   int EMSYNC_OP_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Event::ERX_SOC
        constexpr  XDB::REG_ADDR_TYPE ERX_SOC = 0x20c;
        constexpr   XDB::REG_MASK_TYPE ERX_SOC_DAT = 0x3ff;
        constexpr   int ERX_SOC_DAT_OFFSET = 0;
        constexpr   int ERX_SOC_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Event::ERX_ECTR
        constexpr  XDB::REG_ADDR_TYPE ERX_ECTR = 0x210;
        constexpr   XDB::REG_MASK_TYPE ERX_ECTR_OVF = 0x400;
        constexpr   int ERX_ECTR_OVF_OFFSET = 10;
        constexpr   int ERX_ECTR_OVF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ERX_ECTR_DAT = 0x3ff;
        constexpr   int ERX_ECTR_DAT_OFFSET = 0;
        constexpr   int ERX_ECTR_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Event::ERX_EDAT
        constexpr  XDB::REG_ADDR_TYPE ERX_EDAT = 0x214;
        constexpr   XDB::REG_MASK_TYPE ERX_EDAT_EXP = 0x3ffff000;
        constexpr   int ERX_EDAT_EXP_OFFSET = 12;
        constexpr   int ERX_EDAT_EXP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ERX_EDAT_ACT = 0xff;
        constexpr   int ERX_EDAT_ACT_OFFSET = 0;
        constexpr   int ERX_EDAT_ACT_RESET = 0x0;
        // Definitions for CPI_Seg0_Event::ETST_CSR
        constexpr  XDB::REG_ADDR_TYPE ETST_CSR = 0x218;
        constexpr   XDB::REG_MASK_TYPE ETST_CSR_FRC_ERR_WE = 0x8;
        constexpr   int ETST_CSR_FRC_ERR_WE_OFFSET = 3;
        constexpr   XDB::REG_MASK_TYPE ETST_CSR_FRC_ERR = 0x4;
        constexpr   int ETST_CSR_FRC_ERR_OFFSET = 2;
        constexpr   int ETST_CSR_FRC_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ETST_CSR_START_WE = 0x2;
        constexpr   int ETST_CSR_START_WE_OFFSET = 1;
        constexpr   XDB::REG_MASK_TYPE ETST_CSR_START = 0x1;
        constexpr   int ETST_CSR_START_OFFSET = 0;
        constexpr   int ETST_CSR_START_RESET = 0x0;
        // Definitions for CPI_Seg0_Event::ETPRBS
        constexpr  XDB::REG_ADDR_TYPE ETPRBS = 0x21c;
        constexpr   XDB::REG_MASK_TYPE ETPRBS_PAT = 0x3ffff;
        constexpr   int ETPRBS_PAT_OFFSET = 0;
        constexpr   int ETPRBS_PAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Event::ETFRCERR
        constexpr  XDB::REG_ADDR_TYPE ETFRCERR = 0x220;
        constexpr   XDB::REG_MASK_TYPE ETFRCERR_DAT = 0x3ffff;
        constexpr   int ETFRCERR_DAT_OFFSET = 0;
        constexpr   int ETFRCERR_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Event::ETFRCXOR
        constexpr  XDB::REG_ADDR_TYPE ETFRCXOR = 0x224;
        constexpr   XDB::REG_MASK_TYPE ETFRCXOR_DAT = 0x3ffff;
        constexpr   int ETFRCXOR_DAT_OFFSET = 0;
        constexpr   int ETFRCXOR_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Event::ELOGTRG
        constexpr  XDB::REG_ADDR_TYPE ELOGTRG = 0x228;
        constexpr   XDB::REG_MASK_TYPE ELOGTRG_SHRD_WE = 0x2000000;
        constexpr   int ELOGTRG_SHRD_WE_OFFSET = 25;
        constexpr   XDB::REG_MASK_TYPE ELOGTRG_SHRD = 0x1000000;
        constexpr   int ELOGTRG_SHRD_OFFSET = 24;
        constexpr   int ELOGTRG_SHRD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ELOGTRG_TRG = 0x800000;
        constexpr   int ELOGTRG_TRG_OFFSET = 23;
        constexpr   XDB::REG_MASK_TYPE ELOGTRG_TRGT_WE = 0x400000;
        constexpr   int ELOGTRG_TRGT_WE_OFFSET = 22;
        constexpr   XDB::REG_MASK_TYPE ELOGTRG_TRGT_EN = 0x200000;
        constexpr   int ELOGTRG_TRGT_EN_OFFSET = 21;
        constexpr   int ELOGTRG_TRGT_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ELOGTRG_TRGR_EN = 0x100000;
        constexpr   int ELOGTRG_TRGR_EN_OFFSET = 20;
        constexpr   int ELOGTRG_TRGR_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ELOGTRG_NOP_WE = 0x80000;
        constexpr   int ELOGTRG_NOP_WE_OFFSET = 19;
        constexpr   XDB::REG_MASK_TYPE ELOGTRG_NOP = 0x40000;
        constexpr   int ELOGTRG_NOP_OFFSET = 18;
        constexpr   int ELOGTRG_NOP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ELOGTRG_CRC = 0x20000;
        constexpr   int ELOGTRG_CRC_OFFSET = 17;
        constexpr   int ELOGTRG_CRC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ELOGTRG_CP_SZ_WE = 0x10000;
        constexpr   int ELOGTRG_CP_SZ_WE_OFFSET = 16;
        constexpr   XDB::REG_MASK_TYPE ELOGTRG_CP_SZ = 0x3fe0;
        constexpr   int ELOGTRG_CP_SZ_OFFSET = 5;
        constexpr   int ELOGTRG_CP_SZ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ELOGTRG_SEL_WE = 0x10;
        constexpr   int ELOGTRG_SEL_WE_OFFSET = 4;
        constexpr   XDB::REG_MASK_TYPE ELOGTRG_GBL = 0x8;
        constexpr   int ELOGTRG_GBL_OFFSET = 3;
        constexpr   int ELOGTRG_GBL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ELOGTRG_SEL = 0x4;
        constexpr   int ELOGTRG_SEL_OFFSET = 2;
        constexpr   int ELOGTRG_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ELOGTRG_EN_WE = 0x2;
        constexpr   int ELOGTRG_EN_WE_OFFSET = 1;
        constexpr   XDB::REG_MASK_TYPE ELOGTRG_EN = 0x1;
        constexpr   int ELOGTRG_EN_OFFSET = 0;
        constexpr   int ELOGTRG_EN_RESET = 0x1;
        // Definitions for CPI_Seg0_Event::ELTRG_HO
        constexpr  XDB::REG_ADDR_TYPE ELTRG_HO = 0x230;
        constexpr   XDB::REG_MASK_TYPE ELTRG_HO_TCTR = 0xffff0000;
        constexpr   int ELTRG_HO_TCTR_OFFSET = 16;
        constexpr   int ELTRG_HO_TCTR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ELTRG_HO_TVAL = 0xffff;
        constexpr   int ELTRG_HO_TVAL_OFFSET = 0;
        constexpr   int ELTRG_HO_TVAL_RESET = 0x0;
        // Definitions for CPI_Seg0_Event::ERXLOG
        constexpr  XDB::REG_ADDR_TYPE ERXLOG = 0x238;
        constexpr   XDB::REG_MASK_TYPE ERXLOG_DAT = 0xffffffff;
        constexpr   int ERXLOG_DAT_OFFSET = 0;
        constexpr   int ERXLOG_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Event::ERXLOG_P
        constexpr  XDB::REG_ADDR_TYPE ERXLOG_P = 0x23c;
        constexpr   XDB::REG_MASK_TYPE ERXLOG_P_WADR_WE = 0x80000000;
        constexpr   int ERXLOG_P_WADR_WE_OFFSET = 31;
        constexpr   XDB::REG_MASK_TYPE ERXLOG_P_WADR = 0x1ff0000;
        constexpr   int ERXLOG_P_WADR_OFFSET = 16;
        constexpr   int ERXLOG_P_WADR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ERXLOG_P_ADR_WE = 0x8000;
        constexpr   int ERXLOG_P_ADR_WE_OFFSET = 15;
        constexpr   XDB::REG_MASK_TYPE ERXLOG_P_ADR = 0x3ff;
        constexpr   int ERXLOG_P_ADR_OFFSET = 0;
        constexpr   int ERXLOG_P_ADR_RESET = 0x0;
        // Definitions for CPI_Seg0_Event::ERXLOGFTR
        constexpr  XDB::REG_ADDR_TYPE ERXLOGFTR = 0x240;
        constexpr   XDB::REG_MASK_TYPE ERXLOGFTR_DAT = 0x1fffff;
        constexpr   int ERXLOGFTR_DAT_OFFSET = 0;
        constexpr   int ERXLOGFTR_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Event::ERXLTRG
        constexpr  XDB::REG_ADDR_TYPE ERXLTRG = 0x244;
        constexpr   XDB::REG_MASK_TYPE ERXLTRG_DAT = 0x1fffff;
        constexpr   int ERXLTRG_DAT_OFFSET = 0;
        constexpr   int ERXLTRG_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Event::ERXLTMSK
        constexpr  XDB::REG_ADDR_TYPE ERXLTMSK = 0x248;
        constexpr   XDB::REG_MASK_TYPE ERXLTMSK_DAT = 0x1fffff;
        constexpr   int ERXLTMSK_DAT_OFFSET = 0;
        constexpr   int ERXLTMSK_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Event::ETXLOG
        constexpr  XDB::REG_ADDR_TYPE ETXLOG = 0x250;
        constexpr   XDB::REG_MASK_TYPE ETXLOG_DAT = 0xffffffff;
        constexpr   int ETXLOG_DAT_OFFSET = 0;
        constexpr   int ETXLOG_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Event::ETXLOG_P
        constexpr  XDB::REG_ADDR_TYPE ETXLOG_P = 0x254;
        constexpr   XDB::REG_MASK_TYPE ETXLOG_P_WADR_WE = 0x80000000;
        constexpr   int ETXLOG_P_WADR_WE_OFFSET = 31;
        constexpr   XDB::REG_MASK_TYPE ETXLOG_P_WADR = 0x1ff0000;
        constexpr   int ETXLOG_P_WADR_OFFSET = 16;
        constexpr   int ETXLOG_P_WADR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ETXLOG_P_ADR_WE = 0x8000;
        constexpr   int ETXLOG_P_ADR_WE_OFFSET = 15;
        constexpr   XDB::REG_MASK_TYPE ETXLOG_P_ADR = 0x3ff;
        constexpr   int ETXLOG_P_ADR_OFFSET = 0;
        constexpr   int ETXLOG_P_ADR_RESET = 0x0;
        // Definitions for CPI_Seg0_Event::ETXLOGFTR
        constexpr  XDB::REG_ADDR_TYPE ETXLOGFTR = 0x258;
        constexpr   XDB::REG_MASK_TYPE ETXLOGFTR_DAT = 0xfffff;
        constexpr   int ETXLOGFTR_DAT_OFFSET = 0;
        constexpr   int ETXLOGFTR_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Event::ETXLTRG
        constexpr  XDB::REG_ADDR_TYPE ETXLTRG = 0x25c;
        constexpr   XDB::REG_MASK_TYPE ETXLTRG_DAT = 0xfffff;
        constexpr   int ETXLTRG_DAT_OFFSET = 0;
        constexpr   int ETXLTRG_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Event::ETXLTMSK
        constexpr  XDB::REG_ADDR_TYPE ETXLTMSK = 0x260;
        constexpr   XDB::REG_MASK_TYPE ETXLTMSK_DAT = 0xfffff;
        constexpr   int ETXLTMSK_DAT_OFFSET = 0;
        constexpr   int ETXLTMSK_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Event::EV1DBG
        constexpr  XDB::REG_ADDR_TYPE EV1DBG = 0x264;
        constexpr   XDB::REG_MASK_TYPE EV1DBG_ALGN_EN = 0x80000000;
        constexpr   int EV1DBG_ALGN_EN_OFFSET = 31;
        constexpr   int EV1DBG_ALGN_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EV1DBG_FRC_WE = 0x40000000;
        constexpr   int EV1DBG_FRC_WE_OFFSET = 30;
        constexpr   XDB::REG_MASK_TYPE EV1DBG_FRC = 0x20000000;
        constexpr   int EV1DBG_FRC_OFFSET = 29;
        constexpr   int EV1DBG_FRC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EV1DBG_XDAT = 0x1f800000;
        constexpr   int EV1DBG_XDAT_OFFSET = 23;
        constexpr   XDB::REG_MASK_TYPE EV1DBG_FAIL = 0x300000;
        constexpr   int EV1DBG_FAIL_OFFSET = 20;
        constexpr   XDB::REG_MASK_TYPE EV1DBG_OPC = 0xf0000;
        constexpr   int EV1DBG_OPC_OFFSET = 16;
        constexpr   XDB::REG_MASK_TYPE EV1DBG_OPR = 0xff00;
        constexpr   int EV1DBG_OPR_OFFSET = 8;
        constexpr   XDB::REG_MASK_TYPE EV1DBG_EV = 0xff;
        constexpr   int EV1DBG_EV_OFFSET = 0;
        constexpr   int EV1DBG_EV_RESET = 0x0;
        // Definitions for CPI_Seg0_Event::EV2DBG
        constexpr  XDB::REG_ADDR_TYPE EV2DBG = 0x268;
        constexpr   XDB::REG_MASK_TYPE EV2DBG_ALGN_EN = 0x80000000;
        constexpr   int EV2DBG_ALGN_EN_OFFSET = 31;
        constexpr   int EV2DBG_ALGN_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EV2DBG_FRC_WE = 0x40000000;
        constexpr   int EV2DBG_FRC_WE_OFFSET = 30;
        constexpr   XDB::REG_MASK_TYPE EV2DBG_FRC = 0x20000000;
        constexpr   int EV2DBG_FRC_OFFSET = 29;
        constexpr   int EV2DBG_FRC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EV2DBG_XDAT = 0x1f800000;
        constexpr   int EV2DBG_XDAT_OFFSET = 23;
        constexpr   XDB::REG_MASK_TYPE EV2DBG_FAIL = 0x300000;
        constexpr   int EV2DBG_FAIL_OFFSET = 20;
        constexpr   XDB::REG_MASK_TYPE EV2DBG_OPC = 0xf0000;
        constexpr   int EV2DBG_OPC_OFFSET = 16;
        constexpr   XDB::REG_MASK_TYPE EV2DBG_OPR = 0xff00;
        constexpr   int EV2DBG_OPR_OFFSET = 8;
        constexpr   XDB::REG_MASK_TYPE EV2DBG_EV = 0xff;
        constexpr   int EV2DBG_EV_OFFSET = 0;
        constexpr   int EV2DBG_EV_RESET = 0x0;
        // Definitions for CPI_Seg0_Event::RTC
        constexpr  XDB::REG_ADDR_TYPE RTC = 0x26c;
        constexpr   XDB::REG_MASK_TYPE RTC_DAT = 0xfffff;
        constexpr   int RTC_DAT_OFFSET = 0;
        // Definitions for CPI_Seg0_Event::ERTC
        constexpr  XDB::REG_ADDR_TYPE ERTC = 0x270;
        constexpr   XDB::REG_MASK_TYPE ERTC_DAT = 0x3ffffff;
        constexpr   int ERTC_DAT_OFFSET = 0;
        // Definitions for CPI_Seg0_Event::EVFRM_DBG
        constexpr  XDB::REG_ADDR_TYPE EVFRM_DBG = 0x274;
        constexpr   XDB::REG_MASK_TYPE EVFRM_DBG_ISF4 = 0xf0000000;
        constexpr   int EVFRM_DBG_ISF4_OFFSET = 28;
        constexpr   XDB::REG_MASK_TYPE EVFRM_DBG_ISF3 = 0xf000000;
        constexpr   int EVFRM_DBG_ISF3_OFFSET = 24;
        constexpr   XDB::REG_MASK_TYPE EVFRM_DBG_ISF2 = 0xf00000;
        constexpr   int EVFRM_DBG_ISF2_OFFSET = 20;
        constexpr   XDB::REG_MASK_TYPE EVFRM_DBG_ISF1 = 0xf0000;
        constexpr   int EVFRM_DBG_ISF1_OFFSET = 16;
        constexpr   XDB::REG_MASK_TYPE EVFRM_DBG_ID4 = 0xf000;
        constexpr   int EVFRM_DBG_ID4_OFFSET = 12;
        constexpr   XDB::REG_MASK_TYPE EVFRM_DBG_ID3 = 0xf00;
        constexpr   int EVFRM_DBG_ID3_OFFSET = 8;
        constexpr   XDB::REG_MASK_TYPE EVFRM_DBG_ID2 = 0xf0;
        constexpr   int EVFRM_DBG_ID2_OFFSET = 4;
        constexpr   XDB::REG_MASK_TYPE EVFRM_DBG_ID1 = 0xf;
        constexpr   int EVFRM_DBG_ID1_OFFSET = 0;
        // Definitions for CPI_Seg0_Event::EVDONE_DBG
        constexpr  XDB::REG_ADDR_TYPE EVDONE_DBG = 0x278;
        constexpr   XDB::REG_MASK_TYPE EVDONE_DBG_ISD4 = 0xf0000000;
        constexpr   int EVDONE_DBG_ISD4_OFFSET = 28;
        constexpr   XDB::REG_MASK_TYPE EVDONE_DBG_ISD3 = 0xf000000;
        constexpr   int EVDONE_DBG_ISD3_OFFSET = 24;
        constexpr   XDB::REG_MASK_TYPE EVDONE_DBG_ISD2 = 0xf00000;
        constexpr   int EVDONE_DBG_ISD2_OFFSET = 20;
        constexpr   XDB::REG_MASK_TYPE EVDONE_DBG_ISD1 = 0xf0000;
        constexpr   int EVDONE_DBG_ISD1_OFFSET = 16;
        constexpr   XDB::REG_MASK_TYPE EVDONE_DBG_ID4 = 0xf000;
        constexpr   int EVDONE_DBG_ID4_OFFSET = 12;
        constexpr   XDB::REG_MASK_TYPE EVDONE_DBG_ID3 = 0xf00;
        constexpr   int EVDONE_DBG_ID3_OFFSET = 8;
        constexpr   XDB::REG_MASK_TYPE EVDONE_DBG_ID2 = 0xf0;
        constexpr   int EVDONE_DBG_ID2_OFFSET = 4;
        constexpr   XDB::REG_MASK_TYPE EVDONE_DBG_ID1 = 0xf;
        constexpr   int EVDONE_DBG_ID1_OFFSET = 0;
        // Definitions for CPI_Seg0_Event::EV1FRMCTR
        constexpr  XDB::REG_ADDR_TYPE EV1FRMCTR = 0x27c;
        constexpr   XDB::REG_MASK_TYPE EV1FRMCTR_DAT = 0xffff;
        constexpr   int EV1FRMCTR_DAT_OFFSET = 0;
        // Definitions for CPI_Seg0_Event::EV2FRMCTR
        constexpr  XDB::REG_ADDR_TYPE EV2FRMCTR = 0x280;
        constexpr   XDB::REG_MASK_TYPE EV2FRMCTR_DAT = 0xffff;
        constexpr   int EV2FRMCTR_DAT_OFFSET = 0;
        // Definitions for CPI_Seg0_Event::EV1RATE0
        constexpr  XDB::REG_ADDR_TYPE EV1RATE0 = 0x284;
        constexpr   XDB::REG_MASK_TYPE EV1RATE0_FRC_WE = 0x80;
        constexpr   int EV1RATE0_FRC_WE_OFFSET = 7;
        constexpr   XDB::REG_MASK_TYPE EV1RATE0_FRC = 0x40;
        constexpr   int EV1RATE0_FRC_OFFSET = 6;
        constexpr   int EV1RATE0_FRC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EV1RATE0_XDAT = 0x30;
        constexpr   int EV1RATE0_XDAT_OFFSET = 4;
        constexpr   int EV1RATE0_XDAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EV1RATE0_MSYNC_WE = 0x8;
        constexpr   int EV1RATE0_MSYNC_WE_OFFSET = 3;
        constexpr   XDB::REG_MASK_TYPE EV1RATE0_MSYNC = 0x4;
        constexpr   int EV1RATE0_MSYNC_OFFSET = 2;
        constexpr   int EV1RATE0_MSYNC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EV1RATE0_EN_WE = 0x2;
        constexpr   int EV1RATE0_EN_WE_OFFSET = 1;
        constexpr   XDB::REG_MASK_TYPE EV1RATE0_EN = 0x1;
        constexpr   int EV1RATE0_EN_OFFSET = 0;
        constexpr   int EV1RATE0_EN_RESET = 0x0;
        // Definitions for CPI_Seg0_Event::EV2RATE0
        constexpr  XDB::REG_ADDR_TYPE EV2RATE0 = 0x298;
        constexpr   XDB::REG_MASK_TYPE EV2RATE0_FRC_WE = 0x80;
        constexpr   int EV2RATE0_FRC_WE_OFFSET = 7;
        constexpr   XDB::REG_MASK_TYPE EV2RATE0_FRC = 0x40;
        constexpr   int EV2RATE0_FRC_OFFSET = 6;
        constexpr   int EV2RATE0_FRC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EV2RATE0_XDAT = 0x30;
        constexpr   int EV2RATE0_XDAT_OFFSET = 4;
        constexpr   int EV2RATE0_XDAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EV2RATE0_MSYNC_WE = 0x8;
        constexpr   int EV2RATE0_MSYNC_WE_OFFSET = 3;
        constexpr   XDB::REG_MASK_TYPE EV2RATE0_MSYNC = 0x4;
        constexpr   int EV2RATE0_MSYNC_OFFSET = 2;
        constexpr   int EV2RATE0_MSYNC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EV2RATE0_EN_WE = 0x2;
        constexpr   int EV2RATE0_EN_WE_OFFSET = 1;
        constexpr   XDB::REG_MASK_TYPE EV2RATE0_EN = 0x1;
        constexpr   int EV2RATE0_EN_OFFSET = 0;
        constexpr   int EV2RATE0_EN_RESET = 0x0;
      // End Module CPI_Seg0_Event
      // Begin Module CPI_Seg0_Debug
        // Definitions for CPI_Seg0_Debug::IPP_LOG_CSR
        constexpr  XDB::REG_ADDR_TYPE IPP_LOG_CSR = 0x300;
        constexpr   XDB::REG_MASK_TYPE IPP_LOG_CSR_BAR_MSK_WE = 0x80000000;
        constexpr   int IPP_LOG_CSR_BAR_MSK_WE_OFFSET = 31;
        constexpr   int IPP_LOG_CSR_BAR_MSK_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IPP_LOG_CSR_BAR_MSK5 = 0x40000000;
        constexpr   int IPP_LOG_CSR_BAR_MSK5_OFFSET = 30;
        constexpr   int IPP_LOG_CSR_BAR_MSK5_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE IPP_LOG_CSR_BAR_MSK34 = 0x30000000;
        constexpr   int IPP_LOG_CSR_BAR_MSK34_OFFSET = 28;
        constexpr   int IPP_LOG_CSR_BAR_MSK34_RESET = 0x3;
        constexpr   XDB::REG_MASK_TYPE IPP_LOG_CSR_BAR_MSK = 0xe000000;
        constexpr   int IPP_LOG_CSR_BAR_MSK_OFFSET = 25;
        constexpr   int IPP_LOG_CSR_BAR_MSK_RESET = 0x7;
        constexpr   XDB::REG_MASK_TYPE IPP_LOG_CSR_BAR_CMP_WE = 0x1000000;
        constexpr   int IPP_LOG_CSR_BAR_CMP_WE_OFFSET = 24;
        constexpr   int IPP_LOG_CSR_BAR_CMP_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IPP_LOG_CSR_BAR_CMP5 = 0x800000;
        constexpr   int IPP_LOG_CSR_BAR_CMP5_OFFSET = 23;
        constexpr   int IPP_LOG_CSR_BAR_CMP5_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE IPP_LOG_CSR_BAR_CMP34 = 0x600000;
        constexpr   int IPP_LOG_CSR_BAR_CMP34_OFFSET = 21;
        constexpr   int IPP_LOG_CSR_BAR_CMP34_RESET = 0x3;
        constexpr   XDB::REG_MASK_TYPE IPP_LOG_CSR_BAR_CMP = 0x1c0000;
        constexpr   int IPP_LOG_CSR_BAR_CMP_OFFSET = 18;
        constexpr   int IPP_LOG_CSR_BAR_CMP_RESET = 0x7;
        constexpr   XDB::REG_MASK_TYPE IPP_LOG_CSR_SIZE_WE = 0x20000;
        constexpr   int IPP_LOG_CSR_SIZE_WE_OFFSET = 17;
        constexpr   int IPP_LOG_CSR_SIZE_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IPP_LOG_CSR_SIZE = 0x1fe0;
        constexpr   int IPP_LOG_CSR_SIZE_OFFSET = 5;
        constexpr   int IPP_LOG_CSR_SIZE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IPP_LOG_CSR_TRIG_WE = 0x10;
        constexpr   int IPP_LOG_CSR_TRIG_WE_OFFSET = 4;
        constexpr   int IPP_LOG_CSR_TRIG_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IPP_LOG_CSR_GBL = 0x8;
        constexpr   int IPP_LOG_CSR_GBL_OFFSET = 3;
        constexpr   int IPP_LOG_CSR_GBL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IPP_LOG_CSR_SEL = 0x4;
        constexpr   int IPP_LOG_CSR_SEL_OFFSET = 2;
        constexpr   int IPP_LOG_CSR_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IPP_LOG_CSR_EN_WE = 0x2;
        constexpr   int IPP_LOG_CSR_EN_WE_OFFSET = 1;
        constexpr   int IPP_LOG_CSR_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IPP_LOG_CSR_EN = 0x1;
        constexpr   int IPP_LOG_CSR_EN_OFFSET = 0;
        constexpr   int IPP_LOG_CSR_EN_RESET = 0x1;
        // Definitions for CPI_Seg0_Debug::IPP_LOG_FILT
        constexpr  XDB::REG_ADDR_TYPE IPP_LOG_FILT = 0x304;
        constexpr   XDB::REG_MASK_TYPE IPP_LOG_FILT_BAR_WE = 0x8000;
        constexpr   int IPP_LOG_FILT_BAR_WE_OFFSET = 15;
        constexpr   int IPP_LOG_FILT_BAR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IPP_LOG_FILT_BAR5 = 0x4000;
        constexpr   int IPP_LOG_FILT_BAR5_OFFSET = 14;
        constexpr   int IPP_LOG_FILT_BAR5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IPP_LOG_FILT_BAR34 = 0x3000;
        constexpr   int IPP_LOG_FILT_BAR34_OFFSET = 12;
        constexpr   int IPP_LOG_FILT_BAR34_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IPP_LOG_FILT_BAR = 0xe00;
        constexpr   int IPP_LOG_FILT_BAR_OFFSET = 9;
        constexpr   int IPP_LOG_FILT_BAR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IPP_LOG_FILT_TYPE_EN_WE = 0x100;
        constexpr   int IPP_LOG_FILT_TYPE_EN_WE_OFFSET = 8;
        constexpr   int IPP_LOG_FILT_TYPE_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IPP_LOG_FILT_CPLD_EN = 0x80;
        constexpr   int IPP_LOG_FILT_CPLD_EN_OFFSET = 7;
        constexpr   int IPP_LOG_FILT_CPLD_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IPP_LOG_FILT_CPL_EN = 0x40;
        constexpr   int IPP_LOG_FILT_CPL_EN_OFFSET = 6;
        constexpr   int IPP_LOG_FILT_CPL_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IPP_LOG_FILT_MW64_EN = 0x20;
        constexpr   int IPP_LOG_FILT_MW64_EN_OFFSET = 5;
        constexpr   int IPP_LOG_FILT_MW64_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IPP_LOG_FILT_MW32_EN = 0x10;
        constexpr   int IPP_LOG_FILT_MW32_EN_OFFSET = 4;
        constexpr   int IPP_LOG_FILT_MW32_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IPP_LOG_FILT_MR64_EN = 0x8;
        constexpr   int IPP_LOG_FILT_MR64_EN_OFFSET = 3;
        constexpr   int IPP_LOG_FILT_MR64_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IPP_LOG_FILT_MR32_EN = 0x4;
        constexpr   int IPP_LOG_FILT_MR32_EN_OFFSET = 2;
        constexpr   int IPP_LOG_FILT_MR32_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IPP_LOG_FILT_EN_WE = 0x2;
        constexpr   int IPP_LOG_FILT_EN_WE_OFFSET = 1;
        constexpr   int IPP_LOG_FILT_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IPP_LOG_FILT_EN = 0x1;
        constexpr   int IPP_LOG_FILT_EN_OFFSET = 0;
        constexpr   int IPP_LOG_FILT_EN_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::IPP_LOG_CMP0
        constexpr  XDB::REG_ADDR_TYPE IPP_LOG_CMP0 = 0x308;
        constexpr   XDB::REG_MASK_TYPE IPP_LOG_CMP0_CMP = 0xffffffff;
        constexpr   int IPP_LOG_CMP0_CMP_OFFSET = 0;
        constexpr   int IPP_LOG_CMP0_CMP_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::IPP_LOG_CMP1
        constexpr  XDB::REG_ADDR_TYPE IPP_LOG_CMP1 = 0x30c;
        constexpr   XDB::REG_MASK_TYPE IPP_LOG_CMP1_CMP = 0xffffffff;
        constexpr   int IPP_LOG_CMP1_CMP_OFFSET = 0;
        constexpr   int IPP_LOG_CMP1_CMP_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::IPP_LOG_CMP2
        constexpr  XDB::REG_ADDR_TYPE IPP_LOG_CMP2 = 0x310;
        constexpr   XDB::REG_MASK_TYPE IPP_LOG_CMP2_CMP = 0xffffffff;
        constexpr   int IPP_LOG_CMP2_CMP_OFFSET = 0;
        constexpr   int IPP_LOG_CMP2_CMP_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::IPP_LOG_CMP3
        constexpr  XDB::REG_ADDR_TYPE IPP_LOG_CMP3 = 0x314;
        constexpr   XDB::REG_MASK_TYPE IPP_LOG_CMP3_CMP = 0xffffffff;
        constexpr   int IPP_LOG_CMP3_CMP_OFFSET = 0;
        constexpr   int IPP_LOG_CMP3_CMP_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::IPP_LOG_MSK0
        constexpr  XDB::REG_ADDR_TYPE IPP_LOG_MSK0 = 0x318;
        constexpr   XDB::REG_MASK_TYPE IPP_LOG_MSK0_MSK = 0xffffffff;
        constexpr   int IPP_LOG_MSK0_MSK_OFFSET = 0;
        constexpr   int IPP_LOG_MSK0_MSK_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::IPP_LOG_MSK1
        constexpr  XDB::REG_ADDR_TYPE IPP_LOG_MSK1 = 0x31c;
        constexpr   XDB::REG_MASK_TYPE IPP_LOG_MSK1_MSK = 0xffffffff;
        constexpr   int IPP_LOG_MSK1_MSK_OFFSET = 0;
        constexpr   int IPP_LOG_MSK1_MSK_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::IPP_LOG_MSK2
        constexpr  XDB::REG_ADDR_TYPE IPP_LOG_MSK2 = 0x320;
        constexpr   XDB::REG_MASK_TYPE IPP_LOG_MSK2_MSK = 0xffffffff;
        constexpr   int IPP_LOG_MSK2_MSK_OFFSET = 0;
        constexpr   int IPP_LOG_MSK2_MSK_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::IPP_LOG_MSK3
        constexpr  XDB::REG_ADDR_TYPE IPP_LOG_MSK3 = 0x324;
        constexpr   XDB::REG_MASK_TYPE IPP_LOG_MSK3_MSK = 0xffffffff;
        constexpr   int IPP_LOG_MSK3_MSK_OFFSET = 0;
        constexpr   int IPP_LOG_MSK3_MSK_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::IPP_LOG_PTR
        constexpr  XDB::REG_ADDR_TYPE IPP_LOG_PTR = 0x328;
        constexpr   XDB::REG_MASK_TYPE IPP_LOG_PTR_WADR_WE = 0x80000000;
        constexpr   int IPP_LOG_PTR_WADR_WE_OFFSET = 31;
        constexpr   XDB::REG_MASK_TYPE IPP_LOG_PTR_WADR = 0x1ff0000;
        constexpr   int IPP_LOG_PTR_WADR_OFFSET = 16;
        constexpr   int IPP_LOG_PTR_WADR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IPP_LOG_PTR_RADR_WE = 0x8000;
        constexpr   int IPP_LOG_PTR_RADR_WE_OFFSET = 15;
        constexpr   XDB::REG_MASK_TYPE IPP_LOG_PTR_RADR = 0x7ff;
        constexpr   int IPP_LOG_PTR_RADR_OFFSET = 0;
        constexpr   int IPP_LOG_PTR_RADR_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::IPP_LOG_RDAT
        constexpr  XDB::REG_ADDR_TYPE IPP_LOG_RDAT = 0x330;
        constexpr   XDB::REG_MASK_TYPE IPP_LOG_RDAT_DATA = 0xffffffff;
        constexpr   int IPP_LOG_RDAT_DATA_OFFSET = 0;
        constexpr   int IPP_LOG_RDAT_DATA_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::IPP_PKT_ERR
        constexpr  XDB::REG_ADDR_TYPE IPP_PKT_ERR = 0x334;
        constexpr   XDB::REG_MASK_TYPE IPP_PKT_ERR_BYTE = 0x20;
        constexpr   int IPP_PKT_ERR_BYTE_OFFSET = 5;
        constexpr   int IPP_PKT_ERR_BYTE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IPP_PKT_ERR_TYPE = 0x10;
        constexpr   int IPP_PKT_ERR_TYPE_OFFSET = 4;
        constexpr   int IPP_PKT_ERR_TYPE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IPP_PKT_ERR_POIS = 0x8;
        constexpr   int IPP_PKT_ERR_POIS_OFFSET = 3;
        constexpr   int IPP_PKT_ERR_POIS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IPP_PKT_ERR_LEN = 0x4;
        constexpr   int IPP_PKT_ERR_LEN_OFFSET = 2;
        constexpr   int IPP_PKT_ERR_LEN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IPP_PKT_ERR_FRM = 0x2;
        constexpr   int IPP_PKT_ERR_FRM_OFFSET = 1;
        constexpr   int IPP_PKT_ERR_FRM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IPP_PKT_ERR_PCIE = 0x1;
        constexpr   int IPP_PKT_ERR_PCIE_OFFSET = 0;
        constexpr   int IPP_PKT_ERR_PCIE_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::OPA_LOG_CSR
        constexpr  XDB::REG_ADDR_TYPE OPA_LOG_CSR = 0x338;
        constexpr   XDB::REG_MASK_TYPE OPA_LOG_CSR_BAR_MSK_WE = 0x80000000;
        constexpr   int OPA_LOG_CSR_BAR_MSK_WE_OFFSET = 31;
        constexpr   int OPA_LOG_CSR_BAR_MSK_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE OPA_LOG_CSR_BAR_MASK5 = 0x40000000;
        constexpr   int OPA_LOG_CSR_BAR_MASK5_OFFSET = 30;
        constexpr   int OPA_LOG_CSR_BAR_MASK5_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE OPA_LOG_CSR_BAR_MASK34 = 0x30000000;
        constexpr   int OPA_LOG_CSR_BAR_MASK34_OFFSET = 28;
        constexpr   int OPA_LOG_CSR_BAR_MASK34_RESET = 0x3;
        constexpr   XDB::REG_MASK_TYPE OPA_LOG_CSR_BAR_MASK = 0xe000000;
        constexpr   int OPA_LOG_CSR_BAR_MASK_OFFSET = 25;
        constexpr   int OPA_LOG_CSR_BAR_MASK_RESET = 0x7;
        constexpr   XDB::REG_MASK_TYPE OPA_LOG_CSR_BAR_CMP_WE = 0x1000000;
        constexpr   int OPA_LOG_CSR_BAR_CMP_WE_OFFSET = 24;
        constexpr   int OPA_LOG_CSR_BAR_CMP_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE OPA_LOG_CSR_BAR_CMP5 = 0x800000;
        constexpr   int OPA_LOG_CSR_BAR_CMP5_OFFSET = 23;
        constexpr   int OPA_LOG_CSR_BAR_CMP5_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE OPA_LOG_CSR_BAR_CMP34 = 0x600000;
        constexpr   int OPA_LOG_CSR_BAR_CMP34_OFFSET = 21;
        constexpr   int OPA_LOG_CSR_BAR_CMP34_RESET = 0x3;
        constexpr   XDB::REG_MASK_TYPE OPA_LOG_CSR_BAR_CMP = 0x1c0000;
        constexpr   int OPA_LOG_CSR_BAR_CMP_OFFSET = 18;
        constexpr   int OPA_LOG_CSR_BAR_CMP_RESET = 0x7;
        constexpr   XDB::REG_MASK_TYPE OPA_LOG_CSR_SIZE_WE = 0x20000;
        constexpr   int OPA_LOG_CSR_SIZE_WE_OFFSET = 17;
        constexpr   int OPA_LOG_CSR_SIZE_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE OPA_LOG_CSR_SIZE = 0x1fe0;
        constexpr   int OPA_LOG_CSR_SIZE_OFFSET = 5;
        constexpr   int OPA_LOG_CSR_SIZE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE OPA_LOG_CSR_TRIG_WE = 0x10;
        constexpr   int OPA_LOG_CSR_TRIG_WE_OFFSET = 4;
        constexpr   int OPA_LOG_CSR_TRIG_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE OPA_LOG_CSR_GBL = 0x8;
        constexpr   int OPA_LOG_CSR_GBL_OFFSET = 3;
        constexpr   int OPA_LOG_CSR_GBL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE OPA_LOG_CSR_SEL = 0x4;
        constexpr   int OPA_LOG_CSR_SEL_OFFSET = 2;
        constexpr   int OPA_LOG_CSR_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE OPA_LOG_CSR_EN_WE = 0x2;
        constexpr   int OPA_LOG_CSR_EN_WE_OFFSET = 1;
        constexpr   int OPA_LOG_CSR_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE OPA_LOG_CSR_EN = 0x1;
        constexpr   int OPA_LOG_CSR_EN_OFFSET = 0;
        constexpr   int OPA_LOG_CSR_EN_RESET = 0x1;
        // Definitions for CPI_Seg0_Debug::OPA_LOG_FILT
        constexpr  XDB::REG_ADDR_TYPE OPA_LOG_FILT = 0x33c;
        constexpr   XDB::REG_MASK_TYPE OPA_LOG_FILT_BAR_WE = 0x8000;
        constexpr   int OPA_LOG_FILT_BAR_WE_OFFSET = 15;
        constexpr   int OPA_LOG_FILT_BAR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE OPA_LOG_FILT_BAR5 = 0x4000;
        constexpr   int OPA_LOG_FILT_BAR5_OFFSET = 14;
        constexpr   int OPA_LOG_FILT_BAR5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE OPA_LOG_FILT_BAR34 = 0x3000;
        constexpr   int OPA_LOG_FILT_BAR34_OFFSET = 12;
        constexpr   int OPA_LOG_FILT_BAR34_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE OPA_LOG_FILT_BAR = 0xe00;
        constexpr   int OPA_LOG_FILT_BAR_OFFSET = 9;
        constexpr   int OPA_LOG_FILT_BAR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE OPA_LOG_FILT_TYPE_EN_WE = 0x100;
        constexpr   int OPA_LOG_FILT_TYPE_EN_WE_OFFSET = 8;
        constexpr   int OPA_LOG_FILT_TYPE_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE OPA_LOG_FILT_CPLD_EN = 0x80;
        constexpr   int OPA_LOG_FILT_CPLD_EN_OFFSET = 7;
        constexpr   int OPA_LOG_FILT_CPLD_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE OPA_LOG_FILT_CPL_EN = 0x40;
        constexpr   int OPA_LOG_FILT_CPL_EN_OFFSET = 6;
        constexpr   int OPA_LOG_FILT_CPL_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE OPA_LOG_FILT_MW64_EN = 0x20;
        constexpr   int OPA_LOG_FILT_MW64_EN_OFFSET = 5;
        constexpr   int OPA_LOG_FILT_MW64_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE OPA_LOG_FILT_MW32_EN = 0x10;
        constexpr   int OPA_LOG_FILT_MW32_EN_OFFSET = 4;
        constexpr   int OPA_LOG_FILT_MW32_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE OPA_LOG_FILT_MR64_EN = 0x8;
        constexpr   int OPA_LOG_FILT_MR64_EN_OFFSET = 3;
        constexpr   int OPA_LOG_FILT_MR64_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE OPA_LOG_FILT_MR32_EN = 0x4;
        constexpr   int OPA_LOG_FILT_MR32_EN_OFFSET = 2;
        constexpr   int OPA_LOG_FILT_MR32_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE OPA_LOG_FILT_CAP_EN_WE = 0x2;
        constexpr   int OPA_LOG_FILT_CAP_EN_WE_OFFSET = 1;
        constexpr   int OPA_LOG_FILT_CAP_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE OPA_LOG_FILT_CAP_EN = 0x1;
        constexpr   int OPA_LOG_FILT_CAP_EN_OFFSET = 0;
        constexpr   int OPA_LOG_FILT_CAP_EN_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::OPA_LOG_CMP0
        constexpr  XDB::REG_ADDR_TYPE OPA_LOG_CMP0 = 0x340;
        constexpr   XDB::REG_MASK_TYPE OPA_LOG_CMP0_CMP = 0xffffffff;
        constexpr   int OPA_LOG_CMP0_CMP_OFFSET = 0;
        constexpr   int OPA_LOG_CMP0_CMP_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::OPA_LOG_CMP1
        constexpr  XDB::REG_ADDR_TYPE OPA_LOG_CMP1 = 0x344;
        constexpr   XDB::REG_MASK_TYPE OPA_LOG_CMP1_CMP = 0xffffffff;
        constexpr   int OPA_LOG_CMP1_CMP_OFFSET = 0;
        constexpr   int OPA_LOG_CMP1_CMP_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::OPA_LOG_CMP2
        constexpr  XDB::REG_ADDR_TYPE OPA_LOG_CMP2 = 0x348;
        constexpr   XDB::REG_MASK_TYPE OPA_LOG_CMP2_CMP = 0xffffffff;
        constexpr   int OPA_LOG_CMP2_CMP_OFFSET = 0;
        constexpr   int OPA_LOG_CMP2_CMP_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::OPA_LOG_CMP3
        constexpr  XDB::REG_ADDR_TYPE OPA_LOG_CMP3 = 0x34c;
        constexpr   XDB::REG_MASK_TYPE OPA_LOG_CMP3_CMP = 0xffffffff;
        constexpr   int OPA_LOG_CMP3_CMP_OFFSET = 0;
        constexpr   int OPA_LOG_CMP3_CMP_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::OPA_LOG_MSK0
        constexpr  XDB::REG_ADDR_TYPE OPA_LOG_MSK0 = 0x350;
        constexpr   XDB::REG_MASK_TYPE OPA_LOG_MSK0_MSK = 0xffffffff;
        constexpr   int OPA_LOG_MSK0_MSK_OFFSET = 0;
        constexpr   int OPA_LOG_MSK0_MSK_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::OPA_LOG_MSK1
        constexpr  XDB::REG_ADDR_TYPE OPA_LOG_MSK1 = 0x354;
        constexpr   XDB::REG_MASK_TYPE OPA_LOG_MSK1_MSK = 0xffffffff;
        constexpr   int OPA_LOG_MSK1_MSK_OFFSET = 0;
        constexpr   int OPA_LOG_MSK1_MSK_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::OPA_LOG_MSK2
        constexpr  XDB::REG_ADDR_TYPE OPA_LOG_MSK2 = 0x358;
        constexpr   XDB::REG_MASK_TYPE OPA_LOG_MSK2_MSK = 0xffffffff;
        constexpr   int OPA_LOG_MSK2_MSK_OFFSET = 0;
        constexpr   int OPA_LOG_MSK2_MSK_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::OPA_LOG_MSK3
        constexpr  XDB::REG_ADDR_TYPE OPA_LOG_MSK3 = 0x35c;
        constexpr   XDB::REG_MASK_TYPE OPA_LOG_MSK3_MSK = 0xffffffff;
        constexpr   int OPA_LOG_MSK3_MSK_OFFSET = 0;
        constexpr   int OPA_LOG_MSK3_MSK_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::OPA_LOG_PTR
        constexpr  XDB::REG_ADDR_TYPE OPA_LOG_PTR = 0x360;
        constexpr   XDB::REG_MASK_TYPE OPA_LOG_PTR_WADR_WE = 0x80000000;
        constexpr   int OPA_LOG_PTR_WADR_WE_OFFSET = 31;
        constexpr   XDB::REG_MASK_TYPE OPA_LOG_PTR_WADR = 0x1ff0000;
        constexpr   int OPA_LOG_PTR_WADR_OFFSET = 16;
        constexpr   int OPA_LOG_PTR_WADR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE OPA_LOG_PTR_RADR_WE = 0x8000;
        constexpr   int OPA_LOG_PTR_RADR_WE_OFFSET = 15;
        constexpr   XDB::REG_MASK_TYPE OPA_LOG_PTR_RADR = 0x7ff;
        constexpr   int OPA_LOG_PTR_RADR_OFFSET = 0;
        constexpr   int OPA_LOG_PTR_RADR_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::OPA_LOG_RDAT
        constexpr  XDB::REG_ADDR_TYPE OPA_LOG_RDAT = 0x368;
        constexpr   XDB::REG_MASK_TYPE OPA_LOG_RDAT_DATA = 0xffffffff;
        constexpr   int OPA_LOG_RDAT_DATA_OFFSET = 0;
        constexpr   int OPA_LOG_RDAT_DATA_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::OPA_PKT_ERR
        constexpr  XDB::REG_ADDR_TYPE OPA_PKT_ERR = 0x36c;
        constexpr   XDB::REG_MASK_TYPE OPA_PKT_ERR_CRDCNT = 0x3ff00;
        constexpr   int OPA_PKT_ERR_CRDCNT_OFFSET = 8;
        constexpr   int OPA_PKT_ERR_CRDCNT_RESET = 0x230;
        constexpr   XDB::REG_MASK_TYPE OPA_PKT_ERR_CRED = 0x8;
        constexpr   int OPA_PKT_ERR_CRED_OFFSET = 3;
        constexpr   int OPA_PKT_ERR_CRED_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE OPA_PKT_ERR_LEN = 0x4;
        constexpr   int OPA_PKT_ERR_LEN_OFFSET = 2;
        constexpr   int OPA_PKT_ERR_LEN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE OPA_PKT_ERR_ARB = 0x2;
        constexpr   int OPA_PKT_ERR_ARB_OFFSET = 1;
        constexpr   int OPA_PKT_ERR_ARB_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE OPA_PKT_ERR_CMD = 0x1;
        constexpr   int OPA_PKT_ERR_CMD_OFFSET = 0;
        constexpr   int OPA_PKT_ERR_CMD_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::SQR_BIST_CSR
        constexpr  XDB::REG_ADDR_TYPE SQR_BIST_CSR = 0x370;
        constexpr   XDB::REG_MASK_TYPE SQR_BIST_CSR_ERR = 0x10;
        constexpr   int SQR_BIST_CSR_ERR_OFFSET = 4;
        constexpr   int SQR_BIST_CSR_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SQR_BIST_CSR_DAT_SEL_WE = 0x8;
        constexpr   int SQR_BIST_CSR_DAT_SEL_WE_OFFSET = 3;
        constexpr   int SQR_BIST_CSR_DAT_SEL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SQR_BIST_CSR_DAT_SEL = 0x6;
        constexpr   int SQR_BIST_CSR_DAT_SEL_OFFSET = 1;
        constexpr   int SQR_BIST_CSR_DAT_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SQR_BIST_CSR_START = 0x1;
        constexpr   int SQR_BIST_CSR_START_OFFSET = 0;
        constexpr   int SQR_BIST_CSR_START_RESET = 0x1;
        // Definitions for CPI_Seg0_Debug::SQR_BIST_DPTH
        constexpr  XDB::REG_ADDR_TYPE SQR_BIST_DPTH = 0x374;
        constexpr   XDB::REG_MASK_TYPE SQR_BIST_DPTH_DEPTH = 0x3ffffff;
        constexpr   int SQR_BIST_DPTH_DEPTH_OFFSET = 0;
        constexpr   int SQR_BIST_DPTH_DEPTH_RESET = 0x3fffffc;
        // Definitions for CPI_Seg0_Debug::SQR_BIST_EADR
        constexpr  XDB::REG_ADDR_TYPE SQR_BIST_EADR = 0x378;
        constexpr   XDB::REG_MASK_TYPE SQR_BIST_EADR_ADDR = 0x3ffffff;
        constexpr   int SQR_BIST_EADR_ADDR_OFFSET = 0;
        constexpr   int SQR_BIST_EADR_ADDR_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::SQR_BIST_EDAT
        constexpr  XDB::REG_ADDR_TYPE SQR_BIST_EDAT = 0x37c;
        constexpr   XDB::REG_MASK_TYPE SQR_BIST_EDAT_BITS = 0xffffffff;
        constexpr   int SQR_BIST_EDAT_BITS_OFFSET = 0;
        constexpr   int SQR_BIST_EDAT_BITS_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::SQR_ERR
        constexpr  XDB::REG_ADDR_TYPE SQR_ERR = 0x380;
        constexpr   XDB::REG_MASK_TYPE SQR_ERR_S4_DLY = 0x800;
        constexpr   int SQR_ERR_S4_DLY_OFFSET = 11;
        constexpr   int SQR_ERR_S4_DLY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SQR_ERR_S3_DLY = 0x400;
        constexpr   int SQR_ERR_S3_DLY_OFFSET = 10;
        constexpr   int SQR_ERR_S3_DLY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SQR_ERR_S4_TIM = 0x200;
        constexpr   int SQR_ERR_S4_TIM_OFFSET = 9;
        constexpr   int SQR_ERR_S4_TIM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SQR_ERR_S3_TIM = 0x100;
        constexpr   int SQR_ERR_S3_TIM_OFFSET = 8;
        constexpr   int SQR_ERR_S3_TIM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SQR_ERR_PLL_LCK = 0x10;
        constexpr   int SQR_ERR_PLL_LCK_OFFSET = 4;
        constexpr   int SQR_ERR_PLL_LCK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SQR_ERR_S2_DLY = 0x8;
        constexpr   int SQR_ERR_S2_DLY_OFFSET = 3;
        constexpr   int SQR_ERR_S2_DLY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SQR_ERR_S1_DLY = 0x4;
        constexpr   int SQR_ERR_S1_DLY_OFFSET = 2;
        constexpr   int SQR_ERR_S1_DLY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SQR_ERR_S2_TIM = 0x2;
        constexpr   int SQR_ERR_S2_TIM_OFFSET = 1;
        constexpr   int SQR_ERR_S2_TIM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SQR_ERR_S1_TIM = 0x1;
        constexpr   int SQR_ERR_S1_TIM_OFFSET = 0;
        constexpr   int SQR_ERR_S1_TIM_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::SQR_CSR_ADR
        constexpr  XDB::REG_ADDR_TYPE SQR_CSR_ADR = 0x384;
        constexpr   XDB::REG_MASK_TYPE SQR_CSR_ADR_ADDR = 0xffff;
        constexpr   int SQR_CSR_ADR_ADDR_OFFSET = 0;
        constexpr   int SQR_CSR_ADR_ADDR_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::SQR_CSR_DAT
        constexpr  XDB::REG_ADDR_TYPE SQR_CSR_DAT = 0x388;
        constexpr   XDB::REG_MASK_TYPE SQR_CSR_DAT_BITS = 0xffffffff;
        constexpr   int SQR_CSR_DAT_BITS_OFFSET = 0;
        constexpr   int SQR_CSR_DAT_BITS_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::SQR_SG0_DPADR
        constexpr  XDB::REG_ADDR_TYPE SQR_SG0_DPADR = 0x3f0;
        constexpr   XDB::REG_MASK_TYPE SQR_SG0_DPADR_ADR = 0x1ffffff;
        constexpr   int SQR_SG0_DPADR_ADR_OFFSET = 0;
        constexpr   int SQR_SG0_DPADR_ADR_RESET = 0x0;
        // Definitions for CPI_Seg0_Debug::SQR_SG0_DPDAT
        constexpr  XDB::REG_ADDR_TYPE SQR_SG0_DPDAT = 0x3f4;
        constexpr   XDB::REG_MASK_TYPE SQR_SG0_DPDAT_DATA = 0xffffffff;
        constexpr   int SQR_SG0_DPDAT_DATA_OFFSET = 0;
        constexpr   int SQR_SG0_DPDAT_DATA_RESET = 0x1;
        // Definitions for CPI_Seg0_Debug::SEG0STATS_MAXIOCTR
        constexpr  XDB::REG_ADDR_TYPE SEG0STATS_MAXIOCTR = 0x3fc;
        constexpr   XDB::REG_MASK_TYPE SEG0STATS_MAXIOCTR_SGS_RESET = 0x80000000;
        constexpr   int SEG0STATS_MAXIOCTR_SGS_RESET_OFFSET = 31;
        constexpr   int SEG0STATS_MAXIOCTR_SGS_RESET_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG0STATS_MAXIOCTR_SGS_RDAWRDCTR = 0x3ff0000;
        constexpr   int SEG0STATS_MAXIOCTR_SGS_RDAWRDCTR_OFFSET = 16;
        constexpr   int SEG0STATS_MAXIOCTR_SGS_RDAWRDCTR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG0STATS_MAXIOCTR_SGS_INFWRDCTR = 0x7ff;
        constexpr   int SEG0STATS_MAXIOCTR_SGS_INFWRDCTR_OFFSET = 0;
        constexpr   int SEG0STATS_MAXIOCTR_SGS_INFWRDCTR_RESET = 0x0;
      // End Module CPI_Seg0_Debug
      // Begin Module CPI_Seg0_Pg48_to_SegIF_pg0
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::TAGDELAY_S1
        constexpr  XDB::REG_ADDR_TYPE TAGDELAY_S1 = 0x404;
        constexpr   XDB::REG_MASK_TYPE TAGDELAY_S1_RO_DAT = 0xffffffff;
        constexpr   int TAGDELAY_S1_RO_DAT_OFFSET = 0;
        constexpr   int TAGDELAY_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::SEG_STATL_S1
        constexpr  XDB::REG_ADDR_TYPE SEG_STATL_S1 = 0x408;
        constexpr   XDB::REG_MASK_TYPE SEG_STATL_S1_RO_DAT = 0xffffffff;
        constexpr   int SEG_STATL_S1_RO_DAT_OFFSET = 0;
        constexpr   int SEG_STATL_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::SEG_STATU_S1
        constexpr  XDB::REG_ADDR_TYPE SEG_STATU_S1 = 0x40c;
        constexpr   XDB::REG_MASK_TYPE SEG_STATU_S1_RO_DAT = 0xffffffff;
        constexpr   int SEG_STATU_S1_RO_DAT_OFFSET = 0;
        constexpr   int SEG_STATU_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::SBUS_CTL_S1
        constexpr  XDB::REG_ADDR_TYPE SBUS_CTL_S1 = 0x410;
        constexpr   XDB::REG_MASK_TYPE SBUS_CTL_S1_RO_DAT = 0xffffffff;
        constexpr   int SBUS_CTL_S1_RO_DAT_OFFSET = 0;
        constexpr   int SBUS_CTL_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::SBUS_STAT_S1
        constexpr  XDB::REG_ADDR_TYPE SBUS_STAT_S1 = 0x414;
        constexpr   XDB::REG_MASK_TYPE SBUS_STAT_S1_RO_DAT = 0xffffffff;
        constexpr   int SBUS_STAT_S1_RO_DAT_OFFSET = 0;
        constexpr   int SBUS_STAT_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::DMA_CSR_S1
        constexpr  XDB::REG_ADDR_TYPE DMA_CSR_S1 = 0x420;
        constexpr   XDB::REG_MASK_TYPE DMA_CSR_S1_RO_DAT = 0xffffffff;
        constexpr   int DMA_CSR_S1_RO_DAT_OFFSET = 0;
        constexpr   int DMA_CSR_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::DMA_CPUL_S1
        constexpr  XDB::REG_ADDR_TYPE DMA_CPUL_S1 = 0x424;
        constexpr   XDB::REG_MASK_TYPE DMA_CPUL_S1_RO_DAT = 0xffffffff;
        constexpr   int DMA_CPUL_S1_RO_DAT_OFFSET = 0;
        constexpr   int DMA_CPUL_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::DMA_CPUU_S1
        constexpr  XDB::REG_ADDR_TYPE DMA_CPUU_S1 = 0x428;
        constexpr   XDB::REG_MASK_TYPE DMA_CPUU_S1_RO_DAT = 0xffffffff;
        constexpr   int DMA_CPUU_S1_RO_DAT_OFFSET = 0;
        constexpr   int DMA_CPUU_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::DSQ_CTL_S1
        constexpr  XDB::REG_ADDR_TYPE DSQ_CTL_S1 = 0x430;
        constexpr   XDB::REG_MASK_TYPE DSQ_CTL_S1_RO_DAT = 0xffffffff;
        constexpr   int DSQ_CTL_S1_RO_DAT_OFFSET = 0;
        constexpr   int DSQ_CTL_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::DSQ_STAT_S1
        constexpr  XDB::REG_ADDR_TYPE DSQ_STAT_S1 = 0x434;
        constexpr   XDB::REG_MASK_TYPE DSQ_STAT_S1_RO_DAT = 0xffffffff;
        constexpr   int DSQ_STAT_S1_RO_DAT_OFFSET = 0;
        constexpr   int DSQ_STAT_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::DSQ_BASE_S1
        constexpr  XDB::REG_ADDR_TYPE DSQ_BASE_S1 = 0x438;
        constexpr   XDB::REG_MASK_TYPE DSQ_BASE_S1_RO_DAT = 0xffffffff;
        constexpr   int DSQ_BASE_S1_RO_DAT_OFFSET = 0;
        constexpr   int DSQ_BASE_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::DSQ_MCTR_S1
        constexpr  XDB::REG_ADDR_TYPE DSQ_MCTR_S1 = 0x43c;
        constexpr   XDB::REG_MASK_TYPE DSQ_MCTR_S1_RO_DAT = 0xffffffff;
        constexpr   int DSQ_MCTR_S1_RO_DAT_OFFSET = 0;
        constexpr   int DSQ_MCTR_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::DSQ_MFIFO_P_S1
        constexpr  XDB::REG_ADDR_TYPE DSQ_MFIFO_P_S1 = 0x444;
        constexpr   XDB::REG_MASK_TYPE DSQ_MFIFO_P_S1_RO_DAT = 0xffffffff;
        constexpr   int DSQ_MFIFO_P_S1_RO_DAT_OFFSET = 0;
        constexpr   int DSQ_MFIFO_P_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::DSQ_MEM_P_S1
        constexpr  XDB::REG_ADDR_TYPE DSQ_MEM_P_S1 = 0x44c;
        constexpr   XDB::REG_MASK_TYPE DSQ_MEM_P_S1_RO_DAT = 0xffffffff;
        constexpr   int DSQ_MEM_P_S1_RO_DAT_OFFSET = 0;
        constexpr   int DSQ_MEM_P_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::STP_CSR_S1
        constexpr  XDB::REG_ADDR_TYPE STP_CSR_S1 = 0x458;
        constexpr   XDB::REG_MASK_TYPE STP_CSR_S1_RO_DAT = 0xffffffff;
        constexpr   int STP_CSR_S1_RO_DAT_OFFSET = 0;
        constexpr   int STP_CSR_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::STP_INSTR_P_S1
        constexpr  XDB::REG_ADDR_TYPE STP_INSTR_P_S1 = 0x454;
        constexpr   XDB::REG_MASK_TYPE STP_INSTR_P_S1_RO_DAT = 0xffffffff;
        constexpr   int STP_INSTR_P_S1_RO_DAT_OFFSET = 0;
        constexpr   int STP_INSTR_P_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::JTAG_CSR_S1
        constexpr  XDB::REG_ADDR_TYPE JTAG_CSR_S1 = 0x460;
        constexpr   XDB::REG_MASK_TYPE JTAG_CSR_S1_RO_DAT = 0xffffffff;
        constexpr   int JTAG_CSR_S1_RO_DAT_OFFSET = 0;
        constexpr   int JTAG_CSR_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::JTAG_WR_S1
        constexpr  XDB::REG_ADDR_TYPE JTAG_WR_S1 = 0x464;
        constexpr   XDB::REG_MASK_TYPE JTAG_WR_S1_RO_DAT = 0xffffffff;
        constexpr   int JTAG_WR_S1_RO_DAT_OFFSET = 0;
        constexpr   int JTAG_WR_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::JTAG_RD0_S1
        constexpr  XDB::REG_ADDR_TYPE JTAG_RD0_S1 = 0x468;
        constexpr   XDB::REG_MASK_TYPE JTAG_RD0_S1_RO_DAT = 0xffffffff;
        constexpr   int JTAG_RD0_S1_RO_DAT_OFFSET = 0;
        constexpr   int JTAG_RD0_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::JTAG_RD1_S1
        constexpr  XDB::REG_ADDR_TYPE JTAG_RD1_S1 = 0x46c;
        constexpr   XDB::REG_MASK_TYPE JTAG_RD1_S1_RO_DAT = 0xffffffff;
        constexpr   int JTAG_RD1_S1_RO_DAT_OFFSET = 0;
        constexpr   int JTAG_RD1_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::EVDSQ_S1
        constexpr  XDB::REG_ADDR_TYPE EVDSQ_S1 = 0x4d0;
        constexpr   XDB::REG_MASK_TYPE EVDSQ_S1_RO_DAT = 0xffffffff;
        constexpr   int EVDSQ_S1_RO_DAT_OFFSET = 0;
        constexpr   int EVDSQ_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::EVMAP_S1
        constexpr  XDB::REG_ADDR_TYPE EVMAP_S1 = 0x4d4;
        constexpr   XDB::REG_MASK_TYPE EVMAP_S1_RO_DAT = 0xffffffff;
        constexpr   int EVMAP_S1_RO_DAT_OFFSET = 0;
        constexpr   int EVMAP_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::EVGEN_S1
        constexpr  XDB::REG_ADDR_TYPE EVGEN_S1 = 0x4d8;
        constexpr   XDB::REG_MASK_TYPE EVGEN_S1_RO_DAT = 0xffffffff;
        constexpr   int EVGEN_S1_RO_DAT_OFFSET = 0;
        constexpr   int EVGEN_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::EVTRG_DLY_S1
        constexpr  XDB::REG_ADDR_TYPE EVTRG_DLY_S1 = 0x4dc;
        constexpr   XDB::REG_MASK_TYPE EVTRG_DLY_S1_RO_DAT = 0xffffffff;
        constexpr   int EVTRG_DLY_S1_RO_DAT_OFFSET = 0;
        constexpr   int EVTRG_DLY_S1_RO_DAT_RESET = 0x0;
      // End Module CPI_Seg0_Pg48_to_SegIF_pg0
      // Begin Module CPI_Seg0_Serial
        // Definitions for CPI_Seg0_Serial::I2C_CSR_S1
        constexpr  XDB::REG_ADDR_TYPE I2C_CSR_S1 = 0x470;
        constexpr   XDB::REG_MASK_TYPE I2C_CSR_S1_RO_DAT = 0xffffffff;
        constexpr   int I2C_CSR_S1_RO_DAT_OFFSET = 0;
        constexpr   int I2C_CSR_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Serial::I2C_WR_S1
        constexpr  XDB::REG_ADDR_TYPE I2C_WR_S1 = 0x474;
        constexpr   XDB::REG_MASK_TYPE I2C_WR_S1_RO_DAT = 0xffffffff;
        constexpr   int I2C_WR_S1_RO_DAT_OFFSET = 0;
        constexpr   int I2C_WR_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Serial::I2C_RD_S1
        constexpr  XDB::REG_ADDR_TYPE I2C_RD_S1 = 0x478;
        constexpr   XDB::REG_MASK_TYPE I2C_RD_S1_RO_DAT = 0xffffffff;
        constexpr   int I2C_RD_S1_RO_DAT_OFFSET = 0;
        constexpr   int I2C_RD_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Serial::GPIO_S1
        constexpr  XDB::REG_ADDR_TYPE GPIO_S1 = 0x47c;
        constexpr   XDB::REG_MASK_TYPE GPIO_S1_RO_DAT = 0xffffffff;
        constexpr   int GPIO_S1_RO_DAT_OFFSET = 0;
        constexpr   int GPIO_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Serial::SPI_CSR_S1
        constexpr  XDB::REG_ADDR_TYPE SPI_CSR_S1 = 0x480;
        constexpr   XDB::REG_MASK_TYPE SPI_CSR_S1_RO_DAT = 0xffffffff;
        constexpr   int SPI_CSR_S1_RO_DAT_OFFSET = 0;
        constexpr   int SPI_CSR_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Serial::SPI_WR_S1
        constexpr  XDB::REG_ADDR_TYPE SPI_WR_S1 = 0x484;
        constexpr   XDB::REG_MASK_TYPE SPI_WR_S1_RO_DAT = 0xffffffff;
        constexpr   int SPI_WR_S1_RO_DAT_OFFSET = 0;
        constexpr   int SPI_WR_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Serial::SPI_RD_S1
        constexpr  XDB::REG_ADDR_TYPE SPI_RD_S1 = 0x48c;
        constexpr   XDB::REG_MASK_TYPE SPI_RD_S1_RO_DAT = 0xffffffff;
        constexpr   int SPI_RD_S1_RO_DAT_OFFSET = 0;
        constexpr   int SPI_RD_S1_RO_DAT_RESET = 0x0;
      // End Module CPI_Seg0_Serial
      // Begin Module CPI_Itr_Control
        // Definitions for CPI_Itr_Control::MIR_MSKL_S1
        constexpr  XDB::REG_ADDR_TYPE MIR_MSKL_S1 = 0x500;
        constexpr   XDB::REG_MASK_TYPE MIR_MSKL_S1_DAT = 0xffffffff;
        constexpr   int MIR_MSKL_S1_DAT_OFFSET = 0;
        constexpr   int MIR_MSKL_S1_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::MIR_MSKU_S1
        constexpr  XDB::REG_ADDR_TYPE MIR_MSKU_S1 = 0x504;
        constexpr   XDB::REG_MASK_TYPE MIR_MSKU_S1_DAT = 0xffffff;
        constexpr   int MIR_MSKU_S1_DAT_OFFSET = 0;
        constexpr   int MIR_MSKU_S1_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_POLL_S1
        constexpr  XDB::REG_ADDR_TYPE ITR_POLL_S1 = 0x508;
        constexpr   XDB::REG_MASK_TYPE ITR_POLL_S1_DAT = 0xffffffff;
        constexpr   int ITR_POLL_S1_DAT_OFFSET = 0;
        constexpr   int ITR_POLL_S1_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_POLU_S1
        constexpr  XDB::REG_ADDR_TYPE ITR_POLU_S1 = 0x50c;
        constexpr   XDB::REG_MASK_TYPE ITR_POLU_S1_DAT = 0xffffff;
        constexpr   int ITR_POLU_S1_DAT_OFFSET = 0;
        constexpr   int ITR_POLU_S1_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_EDGL_S1
        constexpr  XDB::REG_ADDR_TYPE ITR_EDGL_S1 = 0x510;
        constexpr   XDB::REG_MASK_TYPE ITR_EDGL_S1_DAT = 0xffffffff;
        constexpr   int ITR_EDGL_S1_DAT_OFFSET = 0;
        constexpr   int ITR_EDGL_S1_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_EDGU_S1
        constexpr  XDB::REG_ADDR_TYPE ITR_EDGU_S1 = 0x514;
        constexpr   XDB::REG_MASK_TYPE ITR_EDGU_S1_DAT = 0xffffff;
        constexpr   int ITR_EDGU_S1_DAT_OFFSET = 0;
        constexpr   int ITR_EDGU_S1_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_ENAL_S1
        constexpr  XDB::REG_ADDR_TYPE ITR_ENAL_S1 = 0x518;
        constexpr   XDB::REG_MASK_TYPE ITR_ENAL_S1_DAT = 0xffffffff;
        constexpr   int ITR_ENAL_S1_DAT_OFFSET = 0;
        constexpr   int ITR_ENAL_S1_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_ENAU_S1
        constexpr  XDB::REG_ADDR_TYPE ITR_ENAU_S1 = 0x51c;
        constexpr   XDB::REG_MASK_TYPE ITR_ENAU_S1_DAT = 0x1ffffff;
        constexpr   int ITR_ENAU_S1_DAT_OFFSET = 0;
        constexpr   int ITR_ENAU_S1_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_MODL_S1
        constexpr  XDB::REG_ADDR_TYPE ITR_MODL_S1 = 0x520;
        constexpr   XDB::REG_MASK_TYPE ITR_MODL_S1_DAT = 0xffffffff;
        constexpr   int ITR_MODL_S1_DAT_OFFSET = 0;
        constexpr   int ITR_MODL_S1_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_MODU_S1
        constexpr  XDB::REG_ADDR_TYPE ITR_MODU_S1 = 0x524;
        constexpr   XDB::REG_MASK_TYPE ITR_MODU_S1_DAT = 0xffffff;
        constexpr   int ITR_MODU_S1_DAT_OFFSET = 0;
        constexpr   int ITR_MODU_S1_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_CAUSL_S1
        constexpr  XDB::REG_ADDR_TYPE ITR_CAUSL_S1 = 0x528;
        constexpr   XDB::REG_MASK_TYPE ITR_CAUSL_S1_DAT = 0xffffffff;
        constexpr   int ITR_CAUSL_S1_DAT_OFFSET = 0;
        constexpr   int ITR_CAUSL_S1_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_CAUSU_S1
        constexpr  XDB::REG_ADDR_TYPE ITR_CAUSU_S1 = 0x52c;
        constexpr   XDB::REG_MASK_TYPE ITR_CAUSU_S1_DAT = 0xffffff;
        constexpr   int ITR_CAUSU_S1_DAT_OFFSET = 0;
        constexpr   int ITR_CAUSU_S1_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_CFALL_S1
        constexpr  XDB::REG_ADDR_TYPE ITR_CFALL_S1 = 0x530;
        constexpr   XDB::REG_MASK_TYPE ITR_CFALL_S1_DAT = 0xffffffff;
        constexpr   int ITR_CFALL_S1_DAT_OFFSET = 0;
        constexpr   int ITR_CFALL_S1_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_CFALU_S1
        constexpr  XDB::REG_ADDR_TYPE ITR_CFALU_S1 = 0x534;
        constexpr   XDB::REG_MASK_TYPE ITR_CFALU_S1_DAT = 0xffffff;
        constexpr   int ITR_CFALU_S1_DAT_OFFSET = 0;
        constexpr   int ITR_CFALU_S1_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::MIR_ACCL_S1
        constexpr  XDB::REG_ADDR_TYPE MIR_ACCL_S1 = 0x538;
        constexpr   XDB::REG_MASK_TYPE MIR_ACCL_S1_DAT = 0xffffffff;
        constexpr   int MIR_ACCL_S1_DAT_OFFSET = 0;
        // Definitions for CPI_Itr_Control::MIR_ACCU_S1
        constexpr  XDB::REG_ADDR_TYPE MIR_ACCU_S1 = 0x53c;
        constexpr   XDB::REG_MASK_TYPE MIR_ACCU_S1_DAT = 0x1ffffff;
        constexpr   int MIR_ACCU_S1_DAT_OFFSET = 0;
        // Definitions for CPI_Itr_Control::MIR_CTR_S1
        constexpr  XDB::REG_ADDR_TYPE MIR_CTR_S1 = 0x540;
        constexpr   XDB::REG_MASK_TYPE MIR_CTR_S1_DAT = 0xffff;
        constexpr   int MIR_CTR_S1_DAT_OFFSET = 0;
        constexpr   int MIR_CTR_S1_DAT_RESET = 0x0;
      // End Module CPI_Itr_Control
      // Begin Module CPI_Dbg_Segment
        // Definitions for CPI_Dbg_Segment::SLG_MEM_S1
        constexpr  XDB::REG_ADDR_TYPE SLG_MEM_S1 = 0x708;
        constexpr   XDB::REG_MASK_TYPE SLG_MEM_S1_DATA = 0xffffffff;
        constexpr   int SLG_MEM_S1_DATA_OFFSET = 0;
        constexpr   int SLG_MEM_S1_DATA_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::SLG_MEM_P_S1
        constexpr  XDB::REG_ADDR_TYPE SLG_MEM_P_S1 = 0x70c;
        constexpr   XDB::REG_MASK_TYPE SLG_MEM_P_S1_WADR_WE = 0x80000000;
        constexpr   int SLG_MEM_P_S1_WADR_WE_OFFSET = 31;
        constexpr   int SLG_MEM_P_S1_WADR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_MEM_P_S1_WADR = 0x1ff0000;
        constexpr   int SLG_MEM_P_S1_WADR_OFFSET = 16;
        constexpr   int SLG_MEM_P_S1_WADR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_MEM_P_S1_RADR_WE = 0x8000;
        constexpr   int SLG_MEM_P_S1_RADR_WE_OFFSET = 15;
        constexpr   int SLG_MEM_P_S1_RADR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_MEM_P_S1_RADR = 0x3ff;
        constexpr   int SLG_MEM_P_S1_RADR_OFFSET = 0;
        constexpr   int SLG_MEM_P_S1_RADR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::SLG_CSR_S1
        constexpr  XDB::REG_ADDR_TYPE SLG_CSR_S1 = 0x710;
        constexpr   XDB::REG_MASK_TYPE SLG_CSR_S1_TRG = 0x80000000;
        constexpr   int SLG_CSR_S1_TRG_OFFSET = 31;
        constexpr   int SLG_CSR_S1_TRG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_CSR_S1_TRGAD = 0x40000000;
        constexpr   int SLG_CSR_S1_TRGAD_OFFSET = 30;
        constexpr   int SLG_CSR_S1_TRGAD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_CSR_S1_TRGRD = 0x20000000;
        constexpr   int SLG_CSR_S1_TRGRD_OFFSET = 29;
        constexpr   int SLG_CSR_S1_TRGRD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_CSR_S1_TRGWR = 0x10000000;
        constexpr   int SLG_CSR_S1_TRGWR_OFFSET = 28;
        constexpr   int SLG_CSR_S1_TRGWR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_CSR_S1_TRG_EN_WE = 0x4000000;
        constexpr   int SLG_CSR_S1_TRG_EN_WE_OFFSET = 26;
        constexpr   int SLG_CSR_S1_TRG_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_CSR_S1_RDT_EN = 0x2000000;
        constexpr   int SLG_CSR_S1_RDT_EN_OFFSET = 25;
        constexpr   int SLG_CSR_S1_RDT_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_CSR_S1_WRT_EN = 0x1000000;
        constexpr   int SLG_CSR_S1_WRT_EN_OFFSET = 24;
        constexpr   int SLG_CSR_S1_WRT_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_CSR_S1_HDRFLT_WE = 0x80000;
        constexpr   int SLG_CSR_S1_HDRFLT_WE_OFFSET = 19;
        constexpr   int SLG_CSR_S1_HDRFLT_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_CSR_S1_HDRFLT = 0x40000;
        constexpr   int SLG_CSR_S1_HDRFLT_OFFSET = 18;
        constexpr   int SLG_CSR_S1_HDRFLT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_CSR_S1_CP_SZ_WE = 0x20000;
        constexpr   int SLG_CSR_S1_CP_SZ_WE_OFFSET = 17;
        constexpr   int SLG_CSR_S1_CP_SZ_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_CSR_S1_CP_SZ = 0x3fe0;
        constexpr   int SLG_CSR_S1_CP_SZ_OFFSET = 5;
        constexpr   int SLG_CSR_S1_CP_SZ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_CSR_S1_TRIG_WE = 0x10;
        constexpr   int SLG_CSR_S1_TRIG_WE_OFFSET = 4;
        constexpr   int SLG_CSR_S1_TRIG_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_CSR_S1_GBL = 0x8;
        constexpr   int SLG_CSR_S1_GBL_OFFSET = 3;
        constexpr   int SLG_CSR_S1_GBL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_CSR_S1_SEL = 0x4;
        constexpr   int SLG_CSR_S1_SEL_OFFSET = 2;
        constexpr   int SLG_CSR_S1_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_CSR_S1_EN_WE = 0x2;
        constexpr   int SLG_CSR_S1_EN_WE_OFFSET = 1;
        constexpr   int SLG_CSR_S1_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_CSR_S1_EN = 0x1;
        constexpr   int SLG_CSR_S1_EN_OFFSET = 0;
        constexpr   int SLG_CSR_S1_EN_RESET = 0x1;
        // Definitions for CPI_Dbg_Segment::SLG_HLDOFF_S1
        constexpr  XDB::REG_ADDR_TYPE SLG_HLDOFF_S1 = 0x714;
        constexpr   XDB::REG_MASK_TYPE SLG_HLDOFF_S1_TCNT = 0xffff0000;
        constexpr   int SLG_HLDOFF_S1_TCNT_OFFSET = 16;
        constexpr   int SLG_HLDOFF_S1_TCNT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_HLDOFF_S1_TVAL = 0xffff;
        constexpr   int SLG_HLDOFF_S1_TVAL_OFFSET = 0;
        constexpr   int SLG_HLDOFF_S1_TVAL_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::SLG_TADR_S1
        constexpr  XDB::REG_ADDR_TYPE SLG_TADR_S1 = 0x718;
        constexpr   XDB::REG_MASK_TYPE SLG_TADR_S1_RSRC = 0xffe000;
        constexpr   int SLG_TADR_S1_RSRC_OFFSET = 13;
        constexpr   int SLG_TADR_S1_RSRC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_TADR_S1_FUNC = 0x1fff;
        constexpr   int SLG_TADR_S1_FUNC_OFFSET = 0;
        constexpr   int SLG_TADR_S1_FUNC_RESET = 0x1;
        // Definitions for CPI_Dbg_Segment::SLG_AMSK_S1
        constexpr  XDB::REG_ADDR_TYPE SLG_AMSK_S1 = 0x71c;
        constexpr   XDB::REG_MASK_TYPE SLG_AMSK_S1_RSRC = 0xffe000;
        constexpr   int SLG_AMSK_S1_RSRC_OFFSET = 13;
        constexpr   int SLG_AMSK_S1_RSRC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_AMSK_S1_FUNC = 0x1fff;
        constexpr   int SLG_AMSK_S1_FUNC_OFFSET = 0;
        constexpr   int SLG_AMSK_S1_FUNC_RESET = 0x1;
        // Definitions for CPI_Dbg_Segment::SLG_DTRG_S1
        constexpr  XDB::REG_ADDR_TYPE SLG_DTRG_S1 = 0x720;
        constexpr   XDB::REG_MASK_TYPE SLG_DTRG_S1_DATA = 0xffffffff;
        constexpr   int SLG_DTRG_S1_DATA_OFFSET = 0;
        constexpr   int SLG_DTRG_S1_DATA_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::SLG_DMSK_S1
        constexpr  XDB::REG_ADDR_TYPE SLG_DMSK_S1 = 0x724;
        constexpr   XDB::REG_MASK_TYPE SLG_DMSK_S1_MASK = 0xffffffff;
        constexpr   int SLG_DMSK_S1_MASK_OFFSET = 0;
        constexpr   int SLG_DMSK_S1_MASK_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::SST_MAXIO_S1
        constexpr  XDB::REG_ADDR_TYPE SST_MAXIO_S1 = 0x740;
        constexpr   XDB::REG_MASK_TYPE SST_MAXIO_S1_RST = 0x80000000;
        constexpr   int SST_MAXIO_S1_RST_OFFSET = 31;
        constexpr   int SST_MAXIO_S1_RST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SST_MAXIO_S1_RDACNT = 0x3ff0000;
        constexpr   int SST_MAXIO_S1_RDACNT_OFFSET = 16;
        constexpr   int SST_MAXIO_S1_RDACNT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SST_MAXIO_S1_INFCNT = 0x7ff;
        constexpr   int SST_MAXIO_S1_INFCNT_OFFSET = 0;
        constexpr   int SST_MAXIO_S1_INFCNT_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::SST_MAXQ_S1
        constexpr  XDB::REG_ADDR_TYPE SST_MAXQ_S1 = 0x744;
        constexpr   XDB::REG_MASK_TYPE SST_MAXQ_S1_HTIM = 0x7f0000;
        constexpr   int SST_MAXQ_S1_HTIM_OFFSET = 16;
        constexpr   int SST_MAXQ_S1_HTIM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SST_MAXQ_S1_WCNT = 0x3ff;
        constexpr   int SST_MAXQ_S1_WCNT_OFFSET = 0;
        constexpr   int SST_MAXQ_S1_WCNT_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::SST_QCPU_S1
        constexpr  XDB::REG_ADDR_TYPE SST_QCPU_S1 = 0x750;
        constexpr   XDB::REG_MASK_TYPE SST_QCPU_S1_OVF = 0x100000;
        constexpr   int SST_QCPU_S1_OVF_OFFSET = 20;
        constexpr   int SST_QCPU_S1_OVF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SST_QCPU_S1_CTR = 0xfffff;
        constexpr   int SST_QCPU_S1_CTR_OFFSET = 0;
        constexpr   int SST_QCPU_S1_CTR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::SST_QDSQ_S1
        constexpr  XDB::REG_ADDR_TYPE SST_QDSQ_S1 = 0x754;
        constexpr   XDB::REG_MASK_TYPE SST_QDSQ_S1_OVF = 0x100000;
        constexpr   int SST_QDSQ_S1_OVF_OFFSET = 20;
        constexpr   int SST_QDSQ_S1_OVF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SST_QDSQ_S1_CTR = 0xfffff;
        constexpr   int SST_QDSQ_S1_CTR_OFFSET = 0;
        constexpr   int SST_QDSQ_S1_CTR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::SST_QSTP_S1
        constexpr  XDB::REG_ADDR_TYPE SST_QSTP_S1 = 0x758;
        constexpr   XDB::REG_MASK_TYPE SST_QSTP_S1_OVF = 0x100000;
        constexpr   int SST_QSTP_S1_OVF_OFFSET = 20;
        constexpr   int SST_QSTP_S1_OVF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SST_QSTP_S1_CTR = 0xfffff;
        constexpr   int SST_QSTP_S1_CTR_OFFSET = 0;
        constexpr   int SST_QSTP_S1_CTR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::SST_QDMA_S1
        constexpr  XDB::REG_ADDR_TYPE SST_QDMA_S1 = 0x75c;
        constexpr   XDB::REG_MASK_TYPE SST_QDMA_S1_OVF = 0x100000;
        constexpr   int SST_QDMA_S1_OVF_OFFSET = 20;
        constexpr   int SST_QDMA_S1_OVF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SST_QDMA_S1_CTR = 0xfffff;
        constexpr   int SST_QDMA_S1_CTR_OFFSET = 0;
        constexpr   int SST_QDMA_S1_CTR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::SST_DCPU_S1
        constexpr  XDB::REG_ADDR_TYPE SST_DCPU_S1 = 0x760;
        constexpr   XDB::REG_MASK_TYPE SST_DCPU_S1_OVF = 0x100000;
        constexpr   int SST_DCPU_S1_OVF_OFFSET = 20;
        constexpr   int SST_DCPU_S1_OVF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SST_DCPU_S1_CTR = 0xfffff;
        constexpr   int SST_DCPU_S1_CTR_OFFSET = 0;
        constexpr   int SST_DCPU_S1_CTR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::SST_DDSQ_S1
        constexpr  XDB::REG_ADDR_TYPE SST_DDSQ_S1 = 0x764;
        constexpr   XDB::REG_MASK_TYPE SST_DDSQ_S1_OVF = 0x100000;
        constexpr   int SST_DDSQ_S1_OVF_OFFSET = 20;
        constexpr   int SST_DDSQ_S1_OVF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SST_DDSQ_S1_CTR = 0xfffff;
        constexpr   int SST_DDSQ_S1_CTR_OFFSET = 0;
        constexpr   int SST_DDSQ_S1_CTR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::SST_DDMA_S1
        constexpr  XDB::REG_ADDR_TYPE SST_DDMA_S1 = 0x76c;
        constexpr   XDB::REG_MASK_TYPE SST_DDMA_S1_OVF = 0x100000;
        constexpr   int SST_DDMA_S1_OVF_OFFSET = 20;
        constexpr   int SST_DDMA_S1_OVF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SST_DDMA_S1_QCTR = 0xfffff;
        constexpr   int SST_DDMA_S1_QCTR_OFFSET = 0;
        constexpr   int SST_DDMA_S1_QCTR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_INF_S1
        constexpr  XDB::REG_ADDR_TYPE DBG_INF_S1 = 0x780;
        constexpr   XDB::REG_MASK_TYPE DBG_INF_S1_DATA = 0xffffffff;
        constexpr   int DBG_INF_S1_DATA_OFFSET = 0;
        constexpr   int DBG_INF_S1_DATA_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_INF_P_S1
        constexpr  XDB::REG_ADDR_TYPE DBG_INF_P_S1 = 0x784;
        constexpr   XDB::REG_MASK_TYPE DBG_INF_P_S1_ADR = 0x3ff;
        constexpr   int DBG_INF_P_S1_ADR_OFFSET = 0;
        constexpr   int DBG_INF_P_S1_ADR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_CMQ_S1
        constexpr  XDB::REG_ADDR_TYPE DBG_CMQ_S1 = 0x788;
        constexpr   XDB::REG_MASK_TYPE DBG_CMQ_S1_DATA = 0xffffffff;
        constexpr   int DBG_CMQ_S1_DATA_OFFSET = 0;
        constexpr   int DBG_CMQ_S1_DATA_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_CMQ_P_S1
        constexpr  XDB::REG_ADDR_TYPE DBG_CMQ_P_S1 = 0x78c;
        constexpr   XDB::REG_MASK_TYPE DBG_CMQ_P_S1_ADR = 0x3ff;
        constexpr   int DBG_CMQ_P_S1_ADR_OFFSET = 0;
        constexpr   int DBG_CMQ_P_S1_ADR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_RDA_S1
        constexpr  XDB::REG_ADDR_TYPE DBG_RDA_S1 = 0x790;
        constexpr   XDB::REG_MASK_TYPE DBG_RDA_S1_DATA = 0xffffffff;
        constexpr   int DBG_RDA_S1_DATA_OFFSET = 0;
        constexpr   int DBG_RDA_S1_DATA_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_RDA_P_S1
        constexpr  XDB::REG_ADDR_TYPE DBG_RDA_P_S1 = 0x794;
        constexpr   XDB::REG_MASK_TYPE DBG_RDA_P_S1_ADR = 0x3ff;
        constexpr   int DBG_RDA_P_S1_ADR_OFFSET = 0;
        constexpr   int DBG_RDA_P_S1_ADR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_DSQ_S1
        constexpr  XDB::REG_ADDR_TYPE DBG_DSQ_S1 = 0x7a0;
        constexpr   XDB::REG_MASK_TYPE DBG_DSQ_S1_DATA = 0xffffffff;
        constexpr   int DBG_DSQ_S1_DATA_OFFSET = 0;
        constexpr   int DBG_DSQ_S1_DATA_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_DSQ_P_S1
        constexpr  XDB::REG_ADDR_TYPE DBG_DSQ_P_S1 = 0x7a4;
        constexpr   XDB::REG_MASK_TYPE DBG_DSQ_P_S1_ADR = 0xff;
        constexpr   int DBG_DSQ_P_S1_ADR_OFFSET = 0;
        constexpr   int DBG_DSQ_P_S1_ADR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_STP_S1
        constexpr  XDB::REG_ADDR_TYPE DBG_STP_S1 = 0x798;
        constexpr   XDB::REG_MASK_TYPE DBG_STP_S1_DATA = 0xffffffff;
        constexpr   int DBG_STP_S1_DATA_OFFSET = 0;
        constexpr   int DBG_STP_S1_DATA_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_STP_P_S1
        constexpr  XDB::REG_ADDR_TYPE DBG_STP_P_S1 = 0x79c;
        constexpr   XDB::REG_MASK_TYPE DBG_STP_P_S1_ADR = 0x1ff;
        constexpr   int DBG_STP_P_S1_ADR_OFFSET = 0;
        constexpr   int DBG_STP_P_S1_ADR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_DTA_S1
        constexpr  XDB::REG_ADDR_TYPE DBG_DTA_S1 = 0x7a8;
        constexpr   XDB::REG_MASK_TYPE DBG_DTA_S1_DATA = 0xffffffff;
        constexpr   int DBG_DTA_S1_DATA_OFFSET = 0;
        constexpr   int DBG_DTA_S1_DATA_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_DTA_P_S1
        constexpr  XDB::REG_ADDR_TYPE DBG_DTA_P_S1 = 0x7ac;
        constexpr   XDB::REG_MASK_TYPE DBG_DTA_P_S1_ADR = 0x3ff;
        constexpr   int DBG_DTA_P_S1_ADR_OFFSET = 0;
        constexpr   int DBG_DTA_P_S1_ADR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_DCPL_S1
        constexpr  XDB::REG_ADDR_TYPE DBG_DCPL_S1 = 0x7b0;
        constexpr   XDB::REG_MASK_TYPE DBG_DCPL_S1_DATA = 0xffffffff;
        constexpr   int DBG_DCPL_S1_DATA_OFFSET = 0;
        constexpr   int DBG_DCPL_S1_DATA_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_DCPL_P_S1
        constexpr  XDB::REG_ADDR_TYPE DBG_DCPL_P_S1 = 0x7b4;
        constexpr   XDB::REG_MASK_TYPE DBG_DCPL_P_S1_ADR = 0x1fff;
        constexpr   int DBG_DCPL_P_S1_ADR_OFFSET = 0;
        constexpr   int DBG_DCPL_P_S1_ADR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_DMRX_S1
        constexpr  XDB::REG_ADDR_TYPE DBG_DMRX_S1 = 0x7b8;
        constexpr   XDB::REG_MASK_TYPE DBG_DMRX_S1_DATA = 0xffffffff;
        constexpr   int DBG_DMRX_S1_DATA_OFFSET = 0;
        constexpr   int DBG_DMRX_S1_DATA_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_DMRX_P_S1
        constexpr  XDB::REG_ADDR_TYPE DBG_DMRX_P_S1 = 0x7bc;
        constexpr   XDB::REG_MASK_TYPE DBG_DMRX_P_S1_ADR = 0x3ff;
        constexpr   int DBG_DMRX_P_S1_ADR_OFFSET = 0;
        constexpr   int DBG_DMRX_P_S1_ADR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_ICDC_S1
        constexpr  XDB::REG_ADDR_TYPE DBG_ICDC_S1 = 0x7c0;
        constexpr   XDB::REG_MASK_TYPE DBG_ICDC_S1_DATA = 0xffffffff;
        constexpr   int DBG_ICDC_S1_DATA_OFFSET = 0;
        constexpr   int DBG_ICDC_S1_DATA_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_ICDC_P_S1
        constexpr  XDB::REG_ADDR_TYPE DBG_ICDC_P_S1 = 0x7c4;
        constexpr   XDB::REG_MASK_TYPE DBG_ICDC_P_S1_ADR = 0x1ff;
        constexpr   int DBG_ICDC_P_S1_ADR_OFFSET = 0;
        constexpr   int DBG_ICDC_P_S1_ADR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_ISDC_S1
        constexpr  XDB::REG_ADDR_TYPE DBG_ISDC_S1 = 0x7c8;
        constexpr   XDB::REG_MASK_TYPE DBG_ISDC_S1_DATA = 0xffffffff;
        constexpr   int DBG_ISDC_S1_DATA_OFFSET = 0;
        constexpr   int DBG_ISDC_S1_DATA_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_ISDC_P_S1
        constexpr  XDB::REG_ADDR_TYPE DBG_ISDC_P_S1 = 0x7cc;
        constexpr   XDB::REG_MASK_TYPE DBG_ISDC_P_S1_ADR = 0x1ff;
        constexpr   int DBG_ISDC_P_S1_ADR_OFFSET = 0;
        constexpr   int DBG_ISDC_P_S1_ADR_RESET = 0x0;
      // End Module CPI_Dbg_Segment
      // Begin Module CPI_Seg0_Pg48_to_SegIF_pg0
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::TAGDELAY_S2
        constexpr  XDB::REG_ADDR_TYPE TAGDELAY_S2 = 0x804;
        constexpr   XDB::REG_MASK_TYPE TAGDELAY_S2_RO_DAT = 0xffffffff;
        constexpr   int TAGDELAY_S2_RO_DAT_OFFSET = 0;
        constexpr   int TAGDELAY_S2_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::SEG_STATL_S2
        constexpr  XDB::REG_ADDR_TYPE SEG_STATL_S2 = 0x808;
        constexpr   XDB::REG_MASK_TYPE SEG_STATL_S2_RO_DAT = 0xffffffff;
        constexpr   int SEG_STATL_S2_RO_DAT_OFFSET = 0;
        constexpr   int SEG_STATL_S2_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::SEG_STATU_S2
        constexpr  XDB::REG_ADDR_TYPE SEG_STATU_S2 = 0x80c;
        constexpr   XDB::REG_MASK_TYPE SEG_STATU_S2_RO_DAT = 0xffffffff;
        constexpr   int SEG_STATU_S2_RO_DAT_OFFSET = 0;
        constexpr   int SEG_STATU_S2_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::SBUS_CTL_S2
        constexpr  XDB::REG_ADDR_TYPE SBUS_CTL_S2 = 0x810;
        constexpr   XDB::REG_MASK_TYPE SBUS_CTL_S2_RO_DAT = 0xffffffff;
        constexpr   int SBUS_CTL_S2_RO_DAT_OFFSET = 0;
        constexpr   int SBUS_CTL_S2_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::SBUS_STAT_S2
        constexpr  XDB::REG_ADDR_TYPE SBUS_STAT_S2 = 0x814;
        constexpr   XDB::REG_MASK_TYPE SBUS_STAT_S2_RO_DAT = 0xffffffff;
        constexpr   int SBUS_STAT_S2_RO_DAT_OFFSET = 0;
        constexpr   int SBUS_STAT_S2_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::DMA_CSR_S2
        constexpr  XDB::REG_ADDR_TYPE DMA_CSR_S2 = 0x820;
        constexpr   XDB::REG_MASK_TYPE DMA_CSR_S2_RO_DAT = 0xffffffff;
        constexpr   int DMA_CSR_S2_RO_DAT_OFFSET = 0;
        constexpr   int DMA_CSR_S2_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::DMA_CPUL_S2
        constexpr  XDB::REG_ADDR_TYPE DMA_CPUL_S2 = 0x824;
        constexpr   XDB::REG_MASK_TYPE DMA_CPUL_S2_RO_DAT = 0xffffffff;
        constexpr   int DMA_CPUL_S2_RO_DAT_OFFSET = 0;
        constexpr   int DMA_CPUL_S2_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::DMA_CPUU_S2
        constexpr  XDB::REG_ADDR_TYPE DMA_CPUU_S2 = 0x828;
        constexpr   XDB::REG_MASK_TYPE DMA_CPUU_S2_RO_DAT = 0xffffffff;
        constexpr   int DMA_CPUU_S2_RO_DAT_OFFSET = 0;
        constexpr   int DMA_CPUU_S2_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::DSQ_CTL_S2
        constexpr  XDB::REG_ADDR_TYPE DSQ_CTL_S2 = 0x830;
        constexpr   XDB::REG_MASK_TYPE DSQ_CTL_S2_RO_DAT = 0xffffffff;
        constexpr   int DSQ_CTL_S2_RO_DAT_OFFSET = 0;
        constexpr   int DSQ_CTL_S2_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::DSQ_STAT_S2
        constexpr  XDB::REG_ADDR_TYPE DSQ_STAT_S2 = 0x834;
        constexpr   XDB::REG_MASK_TYPE DSQ_STAT_S2_RO_DAT = 0xffffffff;
        constexpr   int DSQ_STAT_S2_RO_DAT_OFFSET = 0;
        constexpr   int DSQ_STAT_S2_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::DSQ_BASE_S2
        constexpr  XDB::REG_ADDR_TYPE DSQ_BASE_S2 = 0x838;
        constexpr   XDB::REG_MASK_TYPE DSQ_BASE_S2_RO_DAT = 0xffffffff;
        constexpr   int DSQ_BASE_S2_RO_DAT_OFFSET = 0;
        constexpr   int DSQ_BASE_S2_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::DSQ_MCTR_S2
        constexpr  XDB::REG_ADDR_TYPE DSQ_MCTR_S2 = 0x83c;
        constexpr   XDB::REG_MASK_TYPE DSQ_MCTR_S2_RO_DAT = 0xffffffff;
        constexpr   int DSQ_MCTR_S2_RO_DAT_OFFSET = 0;
        constexpr   int DSQ_MCTR_S2_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::DSQ_MFIFO_P_S2
        constexpr  XDB::REG_ADDR_TYPE DSQ_MFIFO_P_S2 = 0x844;
        constexpr   XDB::REG_MASK_TYPE DSQ_MFIFO_P_S2_RO_DAT = 0xffffffff;
        constexpr   int DSQ_MFIFO_P_S2_RO_DAT_OFFSET = 0;
        constexpr   int DSQ_MFIFO_P_S2_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::DSQ_MEM_P_S2
        constexpr  XDB::REG_ADDR_TYPE DSQ_MEM_P_S2 = 0x84c;
        constexpr   XDB::REG_MASK_TYPE DSQ_MEM_P_S2_RO_DAT = 0xffffffff;
        constexpr   int DSQ_MEM_P_S2_RO_DAT_OFFSET = 0;
        constexpr   int DSQ_MEM_P_S2_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::STP_CSR_S2
        constexpr  XDB::REG_ADDR_TYPE STP_CSR_S2 = 0x858;
        constexpr   XDB::REG_MASK_TYPE STP_CSR_S2_RO_DAT = 0xffffffff;
        constexpr   int STP_CSR_S2_RO_DAT_OFFSET = 0;
        constexpr   int STP_CSR_S2_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::STP_INSTR_P_S2
        constexpr  XDB::REG_ADDR_TYPE STP_INSTR_P_S2 = 0x854;
        constexpr   XDB::REG_MASK_TYPE STP_INSTR_P_S2_RO_DAT = 0xffffffff;
        constexpr   int STP_INSTR_P_S2_RO_DAT_OFFSET = 0;
        constexpr   int STP_INSTR_P_S2_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::JTAG_CSR_S2
        constexpr  XDB::REG_ADDR_TYPE JTAG_CSR_S2 = 0x860;
        constexpr   XDB::REG_MASK_TYPE JTAG_CSR_S2_RO_DAT = 0xffffffff;
        constexpr   int JTAG_CSR_S2_RO_DAT_OFFSET = 0;
        constexpr   int JTAG_CSR_S2_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::JTAG_WR_S2
        constexpr  XDB::REG_ADDR_TYPE JTAG_WR_S2 = 0x864;
        constexpr   XDB::REG_MASK_TYPE JTAG_WR_S2_RO_DAT = 0xffffffff;
        constexpr   int JTAG_WR_S2_RO_DAT_OFFSET = 0;
        constexpr   int JTAG_WR_S2_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::JTAG_RD0_S2
        constexpr  XDB::REG_ADDR_TYPE JTAG_RD0_S2 = 0x868;
        constexpr   XDB::REG_MASK_TYPE JTAG_RD0_S2_RO_DAT = 0xffffffff;
        constexpr   int JTAG_RD0_S2_RO_DAT_OFFSET = 0;
        constexpr   int JTAG_RD0_S2_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::JTAG_RD1_S2
        constexpr  XDB::REG_ADDR_TYPE JTAG_RD1_S2 = 0x86c;
        constexpr   XDB::REG_MASK_TYPE JTAG_RD1_S2_RO_DAT = 0xffffffff;
        constexpr   int JTAG_RD1_S2_RO_DAT_OFFSET = 0;
        constexpr   int JTAG_RD1_S2_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::EVDSQ_S2
        constexpr  XDB::REG_ADDR_TYPE EVDSQ_S2 = 0x8d0;
        constexpr   XDB::REG_MASK_TYPE EVDSQ_S2_RO_DAT = 0xffffffff;
        constexpr   int EVDSQ_S2_RO_DAT_OFFSET = 0;
        constexpr   int EVDSQ_S2_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::EVMAP_S2
        constexpr  XDB::REG_ADDR_TYPE EVMAP_S2 = 0x8d4;
        constexpr   XDB::REG_MASK_TYPE EVMAP_S2_RO_DAT = 0xffffffff;
        constexpr   int EVMAP_S2_RO_DAT_OFFSET = 0;
        constexpr   int EVMAP_S2_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::EVGEN_S2
        constexpr  XDB::REG_ADDR_TYPE EVGEN_S2 = 0x8d8;
        constexpr   XDB::REG_MASK_TYPE EVGEN_S2_RO_DAT = 0xffffffff;
        constexpr   int EVGEN_S2_RO_DAT_OFFSET = 0;
        constexpr   int EVGEN_S2_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg48_to_SegIF_pg0::EVTRG_DLY_S2
        constexpr  XDB::REG_ADDR_TYPE EVTRG_DLY_S2 = 0x8dc;
        constexpr   XDB::REG_MASK_TYPE EVTRG_DLY_S2_RO_DAT = 0xffffffff;
        constexpr   int EVTRG_DLY_S2_RO_DAT_OFFSET = 0;
        constexpr   int EVTRG_DLY_S2_RO_DAT_RESET = 0x0;
      // End Module CPI_Seg0_Pg48_to_SegIF_pg0
      // Begin Module CPI_Itr_Control
        // Definitions for CPI_Itr_Control::MIR_MSKL_S2
        constexpr  XDB::REG_ADDR_TYPE MIR_MSKL_S2 = 0x900;
        constexpr   XDB::REG_MASK_TYPE MIR_MSKL_S2_DAT = 0xffffffff;
        constexpr   int MIR_MSKL_S2_DAT_OFFSET = 0;
        constexpr   int MIR_MSKL_S2_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::MIR_MSKU_S2
        constexpr  XDB::REG_ADDR_TYPE MIR_MSKU_S2 = 0x904;
        constexpr   XDB::REG_MASK_TYPE MIR_MSKU_S2_DAT = 0xffffff;
        constexpr   int MIR_MSKU_S2_DAT_OFFSET = 0;
        constexpr   int MIR_MSKU_S2_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_POLL_S2
        constexpr  XDB::REG_ADDR_TYPE ITR_POLL_S2 = 0x908;
        constexpr   XDB::REG_MASK_TYPE ITR_POLL_S2_DAT = 0xffffffff;
        constexpr   int ITR_POLL_S2_DAT_OFFSET = 0;
        constexpr   int ITR_POLL_S2_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_POLU_S2
        constexpr  XDB::REG_ADDR_TYPE ITR_POLU_S2 = 0x90c;
        constexpr   XDB::REG_MASK_TYPE ITR_POLU_S2_DAT = 0xffffff;
        constexpr   int ITR_POLU_S2_DAT_OFFSET = 0;
        constexpr   int ITR_POLU_S2_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_EDGL_S2
        constexpr  XDB::REG_ADDR_TYPE ITR_EDGL_S2 = 0x910;
        constexpr   XDB::REG_MASK_TYPE ITR_EDGL_S2_DAT = 0xffffffff;
        constexpr   int ITR_EDGL_S2_DAT_OFFSET = 0;
        constexpr   int ITR_EDGL_S2_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_EDGU_S2
        constexpr  XDB::REG_ADDR_TYPE ITR_EDGU_S2 = 0x914;
        constexpr   XDB::REG_MASK_TYPE ITR_EDGU_S2_DAT = 0xffffff;
        constexpr   int ITR_EDGU_S2_DAT_OFFSET = 0;
        constexpr   int ITR_EDGU_S2_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_ENAL_S2
        constexpr  XDB::REG_ADDR_TYPE ITR_ENAL_S2 = 0x918;
        constexpr   XDB::REG_MASK_TYPE ITR_ENAL_S2_DAT = 0xffffffff;
        constexpr   int ITR_ENAL_S2_DAT_OFFSET = 0;
        constexpr   int ITR_ENAL_S2_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_ENAU_S2
        constexpr  XDB::REG_ADDR_TYPE ITR_ENAU_S2 = 0x91c;
        constexpr   XDB::REG_MASK_TYPE ITR_ENAU_S2_DAT = 0x1ffffff;
        constexpr   int ITR_ENAU_S2_DAT_OFFSET = 0;
        constexpr   int ITR_ENAU_S2_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_MODL_S2
        constexpr  XDB::REG_ADDR_TYPE ITR_MODL_S2 = 0x920;
        constexpr   XDB::REG_MASK_TYPE ITR_MODL_S2_DAT = 0xffffffff;
        constexpr   int ITR_MODL_S2_DAT_OFFSET = 0;
        constexpr   int ITR_MODL_S2_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_MODU_S2
        constexpr  XDB::REG_ADDR_TYPE ITR_MODU_S2 = 0x924;
        constexpr   XDB::REG_MASK_TYPE ITR_MODU_S2_DAT = 0xffffff;
        constexpr   int ITR_MODU_S2_DAT_OFFSET = 0;
        constexpr   int ITR_MODU_S2_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_CAUSL_S2
        constexpr  XDB::REG_ADDR_TYPE ITR_CAUSL_S2 = 0x928;
        constexpr   XDB::REG_MASK_TYPE ITR_CAUSL_S2_DAT = 0xffffffff;
        constexpr   int ITR_CAUSL_S2_DAT_OFFSET = 0;
        constexpr   int ITR_CAUSL_S2_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_CAUSU_S2
        constexpr  XDB::REG_ADDR_TYPE ITR_CAUSU_S2 = 0x92c;
        constexpr   XDB::REG_MASK_TYPE ITR_CAUSU_S2_DAT = 0xffffff;
        constexpr   int ITR_CAUSU_S2_DAT_OFFSET = 0;
        constexpr   int ITR_CAUSU_S2_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_CFALL_S2
        constexpr  XDB::REG_ADDR_TYPE ITR_CFALL_S2 = 0x930;
        constexpr   XDB::REG_MASK_TYPE ITR_CFALL_S2_DAT = 0xffffffff;
        constexpr   int ITR_CFALL_S2_DAT_OFFSET = 0;
        constexpr   int ITR_CFALL_S2_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::ITR_CFALU_S2
        constexpr  XDB::REG_ADDR_TYPE ITR_CFALU_S2 = 0x934;
        constexpr   XDB::REG_MASK_TYPE ITR_CFALU_S2_DAT = 0xffffff;
        constexpr   int ITR_CFALU_S2_DAT_OFFSET = 0;
        constexpr   int ITR_CFALU_S2_DAT_RESET = 0x0;
        // Definitions for CPI_Itr_Control::MIR_ACCL_S2
        constexpr  XDB::REG_ADDR_TYPE MIR_ACCL_S2 = 0x938;
        constexpr   XDB::REG_MASK_TYPE MIR_ACCL_S2_DAT = 0xffffffff;
        constexpr   int MIR_ACCL_S2_DAT_OFFSET = 0;
        // Definitions for CPI_Itr_Control::MIR_ACCU_S2
        constexpr  XDB::REG_ADDR_TYPE MIR_ACCU_S2 = 0x93c;
        constexpr   XDB::REG_MASK_TYPE MIR_ACCU_S2_DAT = 0x1ffffff;
        constexpr   int MIR_ACCU_S2_DAT_OFFSET = 0;
        // Definitions for CPI_Itr_Control::MIR_CTR_S2
        constexpr  XDB::REG_ADDR_TYPE MIR_CTR_S2 = 0x940;
        constexpr   XDB::REG_MASK_TYPE MIR_CTR_S2_DAT = 0xffff;
        constexpr   int MIR_CTR_S2_DAT_OFFSET = 0;
        constexpr   int MIR_CTR_S2_DAT_RESET = 0x0;
      // End Module CPI_Itr_Control
      // Begin Module CPI_Dbg_Segment
        // Definitions for CPI_Dbg_Segment::SLG_MEM_S2
        constexpr  XDB::REG_ADDR_TYPE SLG_MEM_S2 = 0xb08;
        constexpr   XDB::REG_MASK_TYPE SLG_MEM_S2_DATA = 0xffffffff;
        constexpr   int SLG_MEM_S2_DATA_OFFSET = 0;
        constexpr   int SLG_MEM_S2_DATA_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::SLG_MEM_P_S2
        constexpr  XDB::REG_ADDR_TYPE SLG_MEM_P_S2 = 0xb0c;
        constexpr   XDB::REG_MASK_TYPE SLG_MEM_P_S2_WADR_WE = 0x80000000;
        constexpr   int SLG_MEM_P_S2_WADR_WE_OFFSET = 31;
        constexpr   int SLG_MEM_P_S2_WADR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_MEM_P_S2_WADR = 0x1ff0000;
        constexpr   int SLG_MEM_P_S2_WADR_OFFSET = 16;
        constexpr   int SLG_MEM_P_S2_WADR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_MEM_P_S2_RADR_WE = 0x8000;
        constexpr   int SLG_MEM_P_S2_RADR_WE_OFFSET = 15;
        constexpr   int SLG_MEM_P_S2_RADR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_MEM_P_S2_RADR = 0x3ff;
        constexpr   int SLG_MEM_P_S2_RADR_OFFSET = 0;
        constexpr   int SLG_MEM_P_S2_RADR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::SLG_CSR_S2
        constexpr  XDB::REG_ADDR_TYPE SLG_CSR_S2 = 0xb10;
        constexpr   XDB::REG_MASK_TYPE SLG_CSR_S2_TRG = 0x80000000;
        constexpr   int SLG_CSR_S2_TRG_OFFSET = 31;
        constexpr   int SLG_CSR_S2_TRG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_CSR_S2_TRGAD = 0x40000000;
        constexpr   int SLG_CSR_S2_TRGAD_OFFSET = 30;
        constexpr   int SLG_CSR_S2_TRGAD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_CSR_S2_TRGRD = 0x20000000;
        constexpr   int SLG_CSR_S2_TRGRD_OFFSET = 29;
        constexpr   int SLG_CSR_S2_TRGRD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_CSR_S2_TRGWR = 0x10000000;
        constexpr   int SLG_CSR_S2_TRGWR_OFFSET = 28;
        constexpr   int SLG_CSR_S2_TRGWR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_CSR_S2_TRG_EN_WE = 0x4000000;
        constexpr   int SLG_CSR_S2_TRG_EN_WE_OFFSET = 26;
        constexpr   int SLG_CSR_S2_TRG_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_CSR_S2_RDT_EN = 0x2000000;
        constexpr   int SLG_CSR_S2_RDT_EN_OFFSET = 25;
        constexpr   int SLG_CSR_S2_RDT_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_CSR_S2_WRT_EN = 0x1000000;
        constexpr   int SLG_CSR_S2_WRT_EN_OFFSET = 24;
        constexpr   int SLG_CSR_S2_WRT_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_CSR_S2_HDRFLT_WE = 0x80000;
        constexpr   int SLG_CSR_S2_HDRFLT_WE_OFFSET = 19;
        constexpr   int SLG_CSR_S2_HDRFLT_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_CSR_S2_HDRFLT = 0x40000;
        constexpr   int SLG_CSR_S2_HDRFLT_OFFSET = 18;
        constexpr   int SLG_CSR_S2_HDRFLT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_CSR_S2_CP_SZ_WE = 0x20000;
        constexpr   int SLG_CSR_S2_CP_SZ_WE_OFFSET = 17;
        constexpr   int SLG_CSR_S2_CP_SZ_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_CSR_S2_CP_SZ = 0x3fe0;
        constexpr   int SLG_CSR_S2_CP_SZ_OFFSET = 5;
        constexpr   int SLG_CSR_S2_CP_SZ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_CSR_S2_TRIG_WE = 0x10;
        constexpr   int SLG_CSR_S2_TRIG_WE_OFFSET = 4;
        constexpr   int SLG_CSR_S2_TRIG_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_CSR_S2_GBL = 0x8;
        constexpr   int SLG_CSR_S2_GBL_OFFSET = 3;
        constexpr   int SLG_CSR_S2_GBL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_CSR_S2_SEL = 0x4;
        constexpr   int SLG_CSR_S2_SEL_OFFSET = 2;
        constexpr   int SLG_CSR_S2_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_CSR_S2_EN_WE = 0x2;
        constexpr   int SLG_CSR_S2_EN_WE_OFFSET = 1;
        constexpr   int SLG_CSR_S2_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_CSR_S2_EN = 0x1;
        constexpr   int SLG_CSR_S2_EN_OFFSET = 0;
        constexpr   int SLG_CSR_S2_EN_RESET = 0x1;
        // Definitions for CPI_Dbg_Segment::SLG_HLDOFF_S2
        constexpr  XDB::REG_ADDR_TYPE SLG_HLDOFF_S2 = 0xb14;
        constexpr   XDB::REG_MASK_TYPE SLG_HLDOFF_S2_TCNT = 0xffff0000;
        constexpr   int SLG_HLDOFF_S2_TCNT_OFFSET = 16;
        constexpr   int SLG_HLDOFF_S2_TCNT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_HLDOFF_S2_TVAL = 0xffff;
        constexpr   int SLG_HLDOFF_S2_TVAL_OFFSET = 0;
        constexpr   int SLG_HLDOFF_S2_TVAL_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::SLG_TADR_S2
        constexpr  XDB::REG_ADDR_TYPE SLG_TADR_S2 = 0xb18;
        constexpr   XDB::REG_MASK_TYPE SLG_TADR_S2_RSRC = 0xffe000;
        constexpr   int SLG_TADR_S2_RSRC_OFFSET = 13;
        constexpr   int SLG_TADR_S2_RSRC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_TADR_S2_FUNC = 0x1fff;
        constexpr   int SLG_TADR_S2_FUNC_OFFSET = 0;
        constexpr   int SLG_TADR_S2_FUNC_RESET = 0x1;
        // Definitions for CPI_Dbg_Segment::SLG_AMSK_S2
        constexpr  XDB::REG_ADDR_TYPE SLG_AMSK_S2 = 0xb1c;
        constexpr   XDB::REG_MASK_TYPE SLG_AMSK_S2_RSRC = 0xffe000;
        constexpr   int SLG_AMSK_S2_RSRC_OFFSET = 13;
        constexpr   int SLG_AMSK_S2_RSRC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SLG_AMSK_S2_FUNC = 0x1fff;
        constexpr   int SLG_AMSK_S2_FUNC_OFFSET = 0;
        constexpr   int SLG_AMSK_S2_FUNC_RESET = 0x1;
        // Definitions for CPI_Dbg_Segment::SLG_DTRG_S2
        constexpr  XDB::REG_ADDR_TYPE SLG_DTRG_S2 = 0xb20;
        constexpr   XDB::REG_MASK_TYPE SLG_DTRG_S2_DATA = 0xffffffff;
        constexpr   int SLG_DTRG_S2_DATA_OFFSET = 0;
        constexpr   int SLG_DTRG_S2_DATA_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::SLG_DMSK_S2
        constexpr  XDB::REG_ADDR_TYPE SLG_DMSK_S2 = 0xb24;
        constexpr   XDB::REG_MASK_TYPE SLG_DMSK_S2_MASK = 0xffffffff;
        constexpr   int SLG_DMSK_S2_MASK_OFFSET = 0;
        constexpr   int SLG_DMSK_S2_MASK_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::SST_MAXIO_S2
        constexpr  XDB::REG_ADDR_TYPE SST_MAXIO_S2 = 0xb40;
        constexpr   XDB::REG_MASK_TYPE SST_MAXIO_S2_RST = 0x80000000;
        constexpr   int SST_MAXIO_S2_RST_OFFSET = 31;
        constexpr   int SST_MAXIO_S2_RST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SST_MAXIO_S2_RDACNT = 0x3ff0000;
        constexpr   int SST_MAXIO_S2_RDACNT_OFFSET = 16;
        constexpr   int SST_MAXIO_S2_RDACNT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SST_MAXIO_S2_INFCNT = 0x7ff;
        constexpr   int SST_MAXIO_S2_INFCNT_OFFSET = 0;
        constexpr   int SST_MAXIO_S2_INFCNT_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::SST_MAXQ_S2
        constexpr  XDB::REG_ADDR_TYPE SST_MAXQ_S2 = 0xb44;
        constexpr   XDB::REG_MASK_TYPE SST_MAXQ_S2_HTIM = 0x7f0000;
        constexpr   int SST_MAXQ_S2_HTIM_OFFSET = 16;
        constexpr   int SST_MAXQ_S2_HTIM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SST_MAXQ_S2_WCNT = 0x3ff;
        constexpr   int SST_MAXQ_S2_WCNT_OFFSET = 0;
        constexpr   int SST_MAXQ_S2_WCNT_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::SST_QCPU_S2
        constexpr  XDB::REG_ADDR_TYPE SST_QCPU_S2 = 0xb50;
        constexpr   XDB::REG_MASK_TYPE SST_QCPU_S2_OVF = 0x100000;
        constexpr   int SST_QCPU_S2_OVF_OFFSET = 20;
        constexpr   int SST_QCPU_S2_OVF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SST_QCPU_S2_CTR = 0xfffff;
        constexpr   int SST_QCPU_S2_CTR_OFFSET = 0;
        constexpr   int SST_QCPU_S2_CTR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::SST_QDSQ_S2
        constexpr  XDB::REG_ADDR_TYPE SST_QDSQ_S2 = 0xb54;
        constexpr   XDB::REG_MASK_TYPE SST_QDSQ_S2_OVF = 0x100000;
        constexpr   int SST_QDSQ_S2_OVF_OFFSET = 20;
        constexpr   int SST_QDSQ_S2_OVF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SST_QDSQ_S2_CTR = 0xfffff;
        constexpr   int SST_QDSQ_S2_CTR_OFFSET = 0;
        constexpr   int SST_QDSQ_S2_CTR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::SST_QSTP_S2
        constexpr  XDB::REG_ADDR_TYPE SST_QSTP_S2 = 0xb58;
        constexpr   XDB::REG_MASK_TYPE SST_QSTP_S2_OVF = 0x100000;
        constexpr   int SST_QSTP_S2_OVF_OFFSET = 20;
        constexpr   int SST_QSTP_S2_OVF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SST_QSTP_S2_CTR = 0xfffff;
        constexpr   int SST_QSTP_S2_CTR_OFFSET = 0;
        constexpr   int SST_QSTP_S2_CTR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::SST_QDMA_S2
        constexpr  XDB::REG_ADDR_TYPE SST_QDMA_S2 = 0xb5c;
        constexpr   XDB::REG_MASK_TYPE SST_QDMA_S2_OVF = 0x100000;
        constexpr   int SST_QDMA_S2_OVF_OFFSET = 20;
        constexpr   int SST_QDMA_S2_OVF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SST_QDMA_S2_CTR = 0xfffff;
        constexpr   int SST_QDMA_S2_CTR_OFFSET = 0;
        constexpr   int SST_QDMA_S2_CTR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::SST_DCPU_S2
        constexpr  XDB::REG_ADDR_TYPE SST_DCPU_S2 = 0xb60;
        constexpr   XDB::REG_MASK_TYPE SST_DCPU_S2_OVF = 0x100000;
        constexpr   int SST_DCPU_S2_OVF_OFFSET = 20;
        constexpr   int SST_DCPU_S2_OVF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SST_DCPU_S2_CTR = 0xfffff;
        constexpr   int SST_DCPU_S2_CTR_OFFSET = 0;
        constexpr   int SST_DCPU_S2_CTR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::SST_DDSQ_S2
        constexpr  XDB::REG_ADDR_TYPE SST_DDSQ_S2 = 0xb64;
        constexpr   XDB::REG_MASK_TYPE SST_DDSQ_S2_OVF = 0x100000;
        constexpr   int SST_DDSQ_S2_OVF_OFFSET = 20;
        constexpr   int SST_DDSQ_S2_OVF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SST_DDSQ_S2_CTR = 0xfffff;
        constexpr   int SST_DDSQ_S2_CTR_OFFSET = 0;
        constexpr   int SST_DDSQ_S2_CTR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::SST_DDMA_S2
        constexpr  XDB::REG_ADDR_TYPE SST_DDMA_S2 = 0xb6c;
        constexpr   XDB::REG_MASK_TYPE SST_DDMA_S2_OVF = 0x100000;
        constexpr   int SST_DDMA_S2_OVF_OFFSET = 20;
        constexpr   int SST_DDMA_S2_OVF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SST_DDMA_S2_QCTR = 0xfffff;
        constexpr   int SST_DDMA_S2_QCTR_OFFSET = 0;
        constexpr   int SST_DDMA_S2_QCTR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_INF_S2
        constexpr  XDB::REG_ADDR_TYPE DBG_INF_S2 = 0xb80;
        constexpr   XDB::REG_MASK_TYPE DBG_INF_S2_DATA = 0xffffffff;
        constexpr   int DBG_INF_S2_DATA_OFFSET = 0;
        constexpr   int DBG_INF_S2_DATA_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_INF_P_S2
        constexpr  XDB::REG_ADDR_TYPE DBG_INF_P_S2 = 0xb84;
        constexpr   XDB::REG_MASK_TYPE DBG_INF_P_S2_ADR = 0x3ff;
        constexpr   int DBG_INF_P_S2_ADR_OFFSET = 0;
        constexpr   int DBG_INF_P_S2_ADR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_CMQ_S2
        constexpr  XDB::REG_ADDR_TYPE DBG_CMQ_S2 = 0xb88;
        constexpr   XDB::REG_MASK_TYPE DBG_CMQ_S2_DATA = 0xffffffff;
        constexpr   int DBG_CMQ_S2_DATA_OFFSET = 0;
        constexpr   int DBG_CMQ_S2_DATA_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_CMQ_P_S2
        constexpr  XDB::REG_ADDR_TYPE DBG_CMQ_P_S2 = 0xb8c;
        constexpr   XDB::REG_MASK_TYPE DBG_CMQ_P_S2_ADR = 0x3ff;
        constexpr   int DBG_CMQ_P_S2_ADR_OFFSET = 0;
        constexpr   int DBG_CMQ_P_S2_ADR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_RDA_S2
        constexpr  XDB::REG_ADDR_TYPE DBG_RDA_S2 = 0xb90;
        constexpr   XDB::REG_MASK_TYPE DBG_RDA_S2_DATA = 0xffffffff;
        constexpr   int DBG_RDA_S2_DATA_OFFSET = 0;
        constexpr   int DBG_RDA_S2_DATA_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_RDA_P_S2
        constexpr  XDB::REG_ADDR_TYPE DBG_RDA_P_S2 = 0xb94;
        constexpr   XDB::REG_MASK_TYPE DBG_RDA_P_S2_ADR = 0x3ff;
        constexpr   int DBG_RDA_P_S2_ADR_OFFSET = 0;
        constexpr   int DBG_RDA_P_S2_ADR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_DSQ_S2
        constexpr  XDB::REG_ADDR_TYPE DBG_DSQ_S2 = 0xba0;
        constexpr   XDB::REG_MASK_TYPE DBG_DSQ_S2_DATA = 0xffffffff;
        constexpr   int DBG_DSQ_S2_DATA_OFFSET = 0;
        constexpr   int DBG_DSQ_S2_DATA_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_DSQ_P_S2
        constexpr  XDB::REG_ADDR_TYPE DBG_DSQ_P_S2 = 0xba4;
        constexpr   XDB::REG_MASK_TYPE DBG_DSQ_P_S2_ADR = 0xff;
        constexpr   int DBG_DSQ_P_S2_ADR_OFFSET = 0;
        constexpr   int DBG_DSQ_P_S2_ADR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_STP_S2
        constexpr  XDB::REG_ADDR_TYPE DBG_STP_S2 = 0xb98;
        constexpr   XDB::REG_MASK_TYPE DBG_STP_S2_DATA = 0xffffffff;
        constexpr   int DBG_STP_S2_DATA_OFFSET = 0;
        constexpr   int DBG_STP_S2_DATA_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_STP_P_S2
        constexpr  XDB::REG_ADDR_TYPE DBG_STP_P_S2 = 0xb9c;
        constexpr   XDB::REG_MASK_TYPE DBG_STP_P_S2_ADR = 0x1ff;
        constexpr   int DBG_STP_P_S2_ADR_OFFSET = 0;
        constexpr   int DBG_STP_P_S2_ADR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_DTA_S2
        constexpr  XDB::REG_ADDR_TYPE DBG_DTA_S2 = 0xba8;
        constexpr   XDB::REG_MASK_TYPE DBG_DTA_S2_DATA = 0xffffffff;
        constexpr   int DBG_DTA_S2_DATA_OFFSET = 0;
        constexpr   int DBG_DTA_S2_DATA_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_DTA_P_S2
        constexpr  XDB::REG_ADDR_TYPE DBG_DTA_P_S2 = 0xbac;
        constexpr   XDB::REG_MASK_TYPE DBG_DTA_P_S2_ADR = 0x3ff;
        constexpr   int DBG_DTA_P_S2_ADR_OFFSET = 0;
        constexpr   int DBG_DTA_P_S2_ADR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_DCPL_S2
        constexpr  XDB::REG_ADDR_TYPE DBG_DCPL_S2 = 0xbb0;
        constexpr   XDB::REG_MASK_TYPE DBG_DCPL_S2_DATA = 0xffffffff;
        constexpr   int DBG_DCPL_S2_DATA_OFFSET = 0;
        constexpr   int DBG_DCPL_S2_DATA_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_DCPL_P_S2
        constexpr  XDB::REG_ADDR_TYPE DBG_DCPL_P_S2 = 0xbb4;
        constexpr   XDB::REG_MASK_TYPE DBG_DCPL_P_S2_ADR = 0x1fff;
        constexpr   int DBG_DCPL_P_S2_ADR_OFFSET = 0;
        constexpr   int DBG_DCPL_P_S2_ADR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_DMRX_S2
        constexpr  XDB::REG_ADDR_TYPE DBG_DMRX_S2 = 0xbb8;
        constexpr   XDB::REG_MASK_TYPE DBG_DMRX_S2_DATA = 0xffffffff;
        constexpr   int DBG_DMRX_S2_DATA_OFFSET = 0;
        constexpr   int DBG_DMRX_S2_DATA_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_DMRX_P_S2
        constexpr  XDB::REG_ADDR_TYPE DBG_DMRX_P_S2 = 0xbbc;
        constexpr   XDB::REG_MASK_TYPE DBG_DMRX_P_S2_ADR = 0x3ff;
        constexpr   int DBG_DMRX_P_S2_ADR_OFFSET = 0;
        constexpr   int DBG_DMRX_P_S2_ADR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_ICDC_S2
        constexpr  XDB::REG_ADDR_TYPE DBG_ICDC_S2 = 0xbc0;
        constexpr   XDB::REG_MASK_TYPE DBG_ICDC_S2_DATA = 0xffffffff;
        constexpr   int DBG_ICDC_S2_DATA_OFFSET = 0;
        constexpr   int DBG_ICDC_S2_DATA_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_ICDC_P_S2
        constexpr  XDB::REG_ADDR_TYPE DBG_ICDC_P_S2 = 0xbc4;
        constexpr   XDB::REG_MASK_TYPE DBG_ICDC_P_S2_ADR = 0x1ff;
        constexpr   int DBG_ICDC_P_S2_ADR_OFFSET = 0;
        constexpr   int DBG_ICDC_P_S2_ADR_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_ISDC_S2
        constexpr  XDB::REG_ADDR_TYPE DBG_ISDC_S2 = 0xbc8;
        constexpr   XDB::REG_MASK_TYPE DBG_ISDC_S2_DATA = 0xffffffff;
        constexpr   int DBG_ISDC_S2_DATA_OFFSET = 0;
        constexpr   int DBG_ISDC_S2_DATA_RESET = 0x0;
        // Definitions for CPI_Dbg_Segment::DBG_ISDC_P_S2
        constexpr  XDB::REG_ADDR_TYPE DBG_ISDC_P_S2 = 0xbcc;
        constexpr   XDB::REG_MASK_TYPE DBG_ISDC_P_S2_ADR = 0x1ff;
        constexpr   int DBG_ISDC_P_S2_ADR_OFFSET = 0;
        constexpr   int DBG_ISDC_P_S2_ADR_RESET = 0x0;
        // End Module CPI_Dbg_Segment
#ifdef INSTALL_REGTABLE
        void installRegTable(XDB::RegisterTable *tbl) {
            XDB::RegisterTable &myRegs = tbl->addLevel("CPIN");
            // Module CPI_Seg0_Page01
            myRegs.add(new XDB::RegisterInfo("BAR5_MRR", BAR5_MRR, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("BRDCST_EN", BRDCST_EN, 0, 0x1f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(BRDCST_EN_SEG_WE), static_cast<unsigned int>(BRDCST_EN_SEG), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("BRDCST_MRR", BRDCST_MRR, 0, 0xffff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(BRDCST_MRR_CNT), static_cast<unsigned int>(BRDCST_MRR_CNT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("BRDCST_MRW", BRDCST_MRW, 0, 0xffff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(BRDCST_MRW_CNT), static_cast<unsigned int>(BRDCST_MRW_CNT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("CALBUS", CALBUS, 0, 0xffff13ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(CALBUS_CVAL_WE), static_cast<unsigned int>(CALBUS_CVAL),
                           "W", static_cast<unsigned int>(CALBUS_STORE_ALL), static_cast<unsigned int>(CALBUS_STORE_ALL),
                           "WE", static_cast<unsigned int>(CALBUS_G_WE), static_cast<unsigned int>(CALBUS_G),
                           "WE", static_cast<unsigned int>(CALBUS_LS_WE), static_cast<unsigned int>(CALBUS_LS),
                           "WE", static_cast<unsigned int>(CALBUS_HS_WE), static_cast<unsigned int>(CALBUS_HS),
                           "WE", static_cast<unsigned int>(CALBUS_LF_WE), static_cast<unsigned int>(CALBUS_LF),
                           "WE", static_cast<unsigned int>(CALBUS_HF_WE), static_cast<unsigned int>(CALBUS_HF), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("CKR_RST", CKR_RST, 0, 0xf),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(CKR_RST_PCIE_RST), static_cast<unsigned int>(CKR_RST_PCIE_RST),
                           "W", static_cast<unsigned int>(CKR_RST_SDR_RST), static_cast<unsigned int>(CKR_RST_SDR_RST),
                           "W", static_cast<unsigned int>(CKR_RST_LCL_RST), static_cast<unsigned int>(CKR_RST_LCL_RST),
                           "W", static_cast<unsigned int>(CKR_RST_GLBL_RST), static_cast<unsigned int>(CKR_RST_GLBL_RST), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DCSYNC_CLK", DCSYNC_CLK, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCSYNC_CLK2", DCSYNC_CLK2, 0, 0x7c7fffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(DCSYNC_CLK2_SWMODE_WE), static_cast<unsigned int>(DCSYNC_CLK2_SWMODE),
                           "WE", static_cast<unsigned int>(DCSYNC_CLK2_SEL_WE), static_cast<unsigned int>(DCSYNC_CLK2_SEL),
                           "WE", static_cast<unsigned int>(DCSYNC_CLK2_EN_WE), static_cast<unsigned int>(DCSYNC_CLK2_EN),
                           "W", static_cast<unsigned int>(DCSYNC_CLK2_RST), static_cast<unsigned int>(DCSYNC_CLK2_RST),
                           "WE", static_cast<unsigned int>(DCSYNC_CLK2_PHASE_WE), static_cast<unsigned int>(DCSYNC_CLK2_PHASE),
                           "WE", static_cast<unsigned int>(DCSYNC_CLK2_CNT_WE), static_cast<unsigned int>(DCSYNC_CLK2_CNT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("FPGA_REV", FPGA_REV, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("ITR_CTL", ITR_CTL, 0, 0x3ffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(ITR_CTL_MSI_INC_WE), static_cast<unsigned int>(ITR_CTL_MSI_INC),
                           "WE", static_cast<unsigned int>(ITR_CTL_INTRPT_MSI_WE), static_cast<unsigned int>(ITR_CTL_INTRPT_MSI),
                           "WE", static_cast<unsigned int>(ITR_CTL_INTRPT_EN_WE), static_cast<unsigned int>(ITR_CTL_INTRPT_EN),
                           "WE", static_cast<unsigned int>(ITR_CTL_MIR_EN_WE), static_cast<unsigned int>(ITR_CTL_MIR_EN),
                           "WE", static_cast<unsigned int>(ITR_CTL_CLR_ERR_WE), static_cast<unsigned int>(ITR_CTL_CLR_ERR),
                           "W", static_cast<unsigned int>(ITR_CTL_CLR_ERR), static_cast<unsigned int>(ITR_CTL_CLR_ERR),
                           "WE", static_cast<unsigned int>(ITR_CTL_HOLD_OFF_WE), static_cast<unsigned int>(ITR_CTL_HOLD_OFF),
                           "WE", static_cast<unsigned int>(ITR_CTL_WD_TIMER_WE), static_cast<unsigned int>(ITR_CTL_WD_TIMER), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("MIR_CPUL", MIR_CPUL, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("MIR_CPUU", MIR_CPUU, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("SEG0_CTL", SEG0_CTL, 0, 0x3e7f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SEG0_CTL_BP_HVAUTHZD_NC_WE), static_cast<unsigned int>(SEG0_CTL_BP_HVAUTHZD_NC),
                           "WE", static_cast<unsigned int>(SEG0_CTL_HVAUTHZD_OVR_WE), static_cast<unsigned int>(SEG0_CTL_HVAUTHZD_OVR),
                           "WE", static_cast<unsigned int>(SEG0_CTL_TMO_WE), static_cast<unsigned int>(SEG0_CTL_TMO), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SEG0_STATL", SEG0_STATL, 0, 0x3),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(SEG0_STATL_TIMEOUT_STATUS), static_cast<unsigned int>(SEG0_STATL_TIMEOUT_STATUS),
                           "RC", static_cast<unsigned int>(SEG0_STATL_MSI_TIMEOUT_STATUS), static_cast<unsigned int>(SEG0_STATL_MSI_TIMEOUT_STATUS), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SEG0_STATU", SEG0_STATU, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SEG_DIAG", SEG_DIAG, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("TAGDELAY", TAGDELAY, 0, 0xff000000));
            // Module CPI_Itr_Control_S0
            myRegs.add(new XDB::RegisterInfo("ITR_CAUSL_S0", ITR_CAUSL_S0, 0, 0xffffffff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(ITR_CAUSL_S0_DAT), static_cast<unsigned int>(ITR_CAUSL_S0_DAT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("ITR_CAUSU_S0", ITR_CAUSU_S0, 0, 0xffffff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(ITR_CAUSU_S0_DAT), static_cast<unsigned int>(ITR_CAUSU_S0_DAT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("ITR_CFALL_S0", ITR_CFALL_S0, 0, 0xffffffff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(ITR_CFALL_S0_DAT), static_cast<unsigned int>(ITR_CFALL_S0_DAT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("ITR_CFALU_S0", ITR_CFALU_S0, 0, 0xffffff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(ITR_CFALU_S0_DAT), static_cast<unsigned int>(ITR_CFALU_S0_DAT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("ITR_EDGL_S0", ITR_EDGL_S0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("ITR_EDGU_S0", ITR_EDGU_S0, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("ITR_ENAL_S0", ITR_ENAL_S0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("ITR_ENAU_S0", ITR_ENAU_S0, 0, 0x1ffffff));
            myRegs.add(new XDB::RegisterInfo("ITR_MODL_S0", ITR_MODL_S0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("ITR_MODU_S0", ITR_MODU_S0, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("ITR_POLL_S0", ITR_POLL_S0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("ITR_POLU_S0", ITR_POLU_S0, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("MIR_ACCL_S0", MIR_ACCL_S0, 0, 0xffffffff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(MIR_ACCL_S0_DAT), static_cast<unsigned int>(MIR_ACCL_S0_DAT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("MIR_ACCU_S0", MIR_ACCU_S0, 0, 0x1ffffff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(MIR_ACCU_S0_DAT), static_cast<unsigned int>(MIR_ACCU_S0_DAT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("MIR_CTR_S0", MIR_CTR_S0, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("MIR_MSKL_S0", MIR_MSKL_S0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("MIR_MSKU_S0", MIR_MSKU_S0, 0, 0xffffff));
            // Module CPI_Seg0_Event
            myRegs.add(new XDB::RegisterInfo("ELOGTRG", ELOGTRG, 0, 0x37f3fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(ELOGTRG_SHRD_WE), static_cast<unsigned int>(ELOGTRG_SHRD),
                           "WE", static_cast<unsigned int>(ELOGTRG_TRGT_WE), static_cast<unsigned int>(0x300000),
                           "WE", static_cast<unsigned int>(ELOGTRG_NOP_WE), static_cast<unsigned int>(ELOGTRG_NOP),
                           "WE", static_cast<unsigned int>(ELOGTRG_CP_SZ_WE), static_cast<unsigned int>(ELOGTRG_CP_SZ),
                           "WE", static_cast<unsigned int>(ELOGTRG_SEL_WE), static_cast<unsigned int>(0xc),
                           "WE", static_cast<unsigned int>(ELOGTRG_EN_WE), static_cast<unsigned int>(0x1), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("ELTRG_HO", ELTRG_HO, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("EMSYNC_OP", EMSYNC_OP, 0, 0x10001fff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(EMSYNC_OP_LMSYNC), static_cast<unsigned int>(EMSYNC_OP_LMSYNC),
                           "WE", static_cast<unsigned int>(EMSYNC_OP_DAT_WE), static_cast<unsigned int>(EMSYNC_OP_DAT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("ERTC", ERTC, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("ERXLOG", ERXLOG, 0, 0x0),
                       new XDB::MemHydrant(1024,ERXLOG_P,ERXLOG_P_ADR));
            myRegs.add(new XDB::RegisterInfo("ERXLOGFTR", ERXLOGFTR, 0, 0x1fffff));
            myRegs.add(new XDB::RegisterInfo("ERXLOG_P", ERXLOG_P, 0, 0x81ff83ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(ERXLOG_P_WADR_WE), static_cast<unsigned int>(ERXLOG_P_WADR),
                           "WE", static_cast<unsigned int>(ERXLOG_P_ADR_WE), static_cast<unsigned int>(ERXLOG_P_ADR), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("ERXLTMSK", ERXLTMSK, 0, 0x1fffff));
            myRegs.add(new XDB::RegisterInfo("ERXLTRG", ERXLTRG, 0, 0x1fffff));
            myRegs.add(new XDB::RegisterInfo("ERX_CSR", ERX_CSR, 0, 0x3e0ffac),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(ERX_CSR_LP_WE), static_cast<unsigned int>(ERX_CSR_LP),
                           "WE", static_cast<unsigned int>(ERX_CSR_RPHS_WE), static_cast<unsigned int>(ERX_CSR_RPHS),
                           "WE", static_cast<unsigned int>(ERX_CSR_PLLEN_WE), static_cast<unsigned int>(ERX_CSR_PLLEN),
                           "WE", static_cast<unsigned int>(ERX_CSR_EN_WE), static_cast<unsigned int>(ERX_CSR_EN),
                           "WE", static_cast<unsigned int>(ERX_CSR_CHKR_WE), static_cast<unsigned int>(0x0),
                           "RC", static_cast<unsigned int>(ERX_CSR_CHKERR), static_cast<unsigned int>(ERX_CSR_CHKERR),
                           "RC", static_cast<unsigned int>(ERX_CSR_AULCK), static_cast<unsigned int>(ERX_CSR_AULCK),
                           "RC", static_cast<unsigned int>(ERX_CSR_ALCK), static_cast<unsigned int>(ERX_CSR_ALCK), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("ERX_ECTR", ERX_ECTR, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("ERX_EDAT", ERX_EDAT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("ERX_SOC", ERX_SOC, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("ETFRCERR", ETFRCERR, 0, 0x3ffff));
            myRegs.add(new XDB::RegisterInfo("ETFRCXOR", ETFRCXOR, 0, 0x3ffff));
            myRegs.add(new XDB::RegisterInfo("ETPRBS", ETPRBS, 0, 0x3ffff));
            myRegs.add(new XDB::RegisterInfo("ETST_CSR", ETST_CSR, 0, 0xf),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(ETST_CSR_FRC_ERR_WE), static_cast<unsigned int>(ETST_CSR_FRC_ERR),
                           "WE", static_cast<unsigned int>(ETST_CSR_START_WE), static_cast<unsigned int>(ETST_CSR_START), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("ETXLOG", ETXLOG, 0, 0x0),
                       new XDB::MemHydrant(1024,ETXLOG_P,ETXLOG_P_ADR));
            myRegs.add(new XDB::RegisterInfo("ETXLOGFTR", ETXLOGFTR, 0, 0xfffff));
            myRegs.add(new XDB::RegisterInfo("ETXLOG_P", ETXLOG_P, 0, 0x81ff83ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(ETXLOG_P_WADR_WE), static_cast<unsigned int>(ETXLOG_P_WADR),
                           "WE", static_cast<unsigned int>(ETXLOG_P_ADR_WE), static_cast<unsigned int>(ETXLOG_P_ADR), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("ETXLTMSK", ETXLTMSK, 0, 0xfffff));
            myRegs.add(new XDB::RegisterInfo("ETXLTRG", ETXLTRG, 0, 0xfffff));
            myRegs.add(new XDB::RegisterInfo("ETX_CSR", ETX_CSR, 0, 0x7f0001ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(ETX_CSR_FDAT_WE), static_cast<unsigned int>(ETX_CSR_FDAT),
                           "WE", static_cast<unsigned int>(ETX_CSR_FLDBG_WE), static_cast<unsigned int>(ETX_CSR_FLDBG),
                           "WE", static_cast<unsigned int>(ETX_CSR_TXI_WE), static_cast<unsigned int>(ETX_CSR_TXI),
                           "RC", static_cast<unsigned int>(ETX_CSR_PLLCK), static_cast<unsigned int>(ETX_CSR_PLLCK),
                           "WE", static_cast<unsigned int>(ETX_CSR_SRC_WE), static_cast<unsigned int>(ETX_CSR_SRC), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("EV1DBG", EV1DBG, 0, 0xffbfffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(EV1DBG_ALGN_EN), static_cast<unsigned int>(EV1DBG_ALGN_EN),
                           "WE", static_cast<unsigned int>(EV1DBG_FRC_WE), static_cast<unsigned int>(0x3f800000),
                           "RC", static_cast<unsigned int>(EV1DBG_FAIL), static_cast<unsigned int>(EV1DBG_FAIL),
                           "RC", static_cast<unsigned int>(EV1DBG_OPC), static_cast<unsigned int>(EV1DBG_OPC),
                           "RC", static_cast<unsigned int>(EV1DBG_OPR), static_cast<unsigned int>(EV1DBG_OPR),
                           "RC", static_cast<unsigned int>(EV1DBG_EV), static_cast<unsigned int>(EV1DBG_EV), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("EV1FRMCTR", EV1FRMCTR, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("EV1RATE0", EV1RATE0, 0, 0xff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(EV1RATE0_FRC_WE), static_cast<unsigned int>(0x70),
                           "WE", static_cast<unsigned int>(EV1RATE0_MSYNC_WE), static_cast<unsigned int>(EV1RATE0_MSYNC),
                           "WE", static_cast<unsigned int>(EV1RATE0_EN_WE), static_cast<unsigned int>(EV1RATE0_EN), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("EV2DBG", EV2DBG, 0, 0xffbfffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(EV2DBG_ALGN_EN), static_cast<unsigned int>(EV2DBG_ALGN_EN),
                           "WE", static_cast<unsigned int>(EV2DBG_FRC_WE), static_cast<unsigned int>(0x3f800000),
                           "RC", static_cast<unsigned int>(EV2DBG_FAIL), static_cast<unsigned int>(EV2DBG_FAIL),
                           "RC", static_cast<unsigned int>(EV2DBG_OPC), static_cast<unsigned int>(EV2DBG_OPC),
                           "RC", static_cast<unsigned int>(EV2DBG_OPR), static_cast<unsigned int>(EV2DBG_OPR),
                           "RC", static_cast<unsigned int>(EV2DBG_EV), static_cast<unsigned int>(EV2DBG_EV), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("EV2FRMCTR", EV2FRMCTR, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("EV2RATE0", EV2RATE0, 0, 0xff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(EV2RATE0_FRC_WE), static_cast<unsigned int>(0x70),
                           "WE", static_cast<unsigned int>(EV2RATE0_MSYNC_WE), static_cast<unsigned int>(EV2RATE0_MSYNC),
                           "WE", static_cast<unsigned int>(EV2RATE0_EN_WE), static_cast<unsigned int>(EV2RATE0_EN), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("EVDONE_DBG", EVDONE_DBG, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("EVFRM_DBG", EVFRM_DBG, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("RTC", RTC, 0, 0x0));
            // Module CPI_Seg0_Debug
            myRegs.add(new XDB::RegisterInfo("IPP_LOG_CMP0", IPP_LOG_CMP0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IPP_LOG_CMP1", IPP_LOG_CMP1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IPP_LOG_CMP2", IPP_LOG_CMP2, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IPP_LOG_CMP3", IPP_LOG_CMP3, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IPP_LOG_CSR", IPP_LOG_CSR, 0, 0xfffe1fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(IPP_LOG_CSR_BAR_MSK_WE), static_cast<unsigned int>(0x7e000000),
                           "WE", static_cast<unsigned int>(IPP_LOG_CSR_BAR_CMP_WE), static_cast<unsigned int>(0xfc0000),
                           "WE", static_cast<unsigned int>(IPP_LOG_CSR_SIZE_WE), static_cast<unsigned int>(0x0),
                           "WE", static_cast<unsigned int>(IPP_LOG_CSR_TRIG_WE), static_cast<unsigned int>(0xc),
                           "WE", static_cast<unsigned int>(IPP_LOG_CSR_EN_WE), static_cast<unsigned int>(IPP_LOG_CSR_EN), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IPP_LOG_FILT", IPP_LOG_FILT, 0, 0xffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(IPP_LOG_FILT_BAR_WE), static_cast<unsigned int>(IPP_LOG_FILT_BAR),
                           "WE", static_cast<unsigned int>(IPP_LOG_FILT_TYPE_EN_WE), static_cast<unsigned int>(0xfc),
                           "WE", static_cast<unsigned int>(IPP_LOG_FILT_EN_WE), static_cast<unsigned int>(IPP_LOG_FILT_EN), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IPP_LOG_MSK0", IPP_LOG_MSK0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IPP_LOG_MSK1", IPP_LOG_MSK1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IPP_LOG_MSK2", IPP_LOG_MSK2, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IPP_LOG_MSK3", IPP_LOG_MSK3, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IPP_LOG_PTR", IPP_LOG_PTR, 0, 0x81ff87ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(IPP_LOG_PTR_WADR_WE), static_cast<unsigned int>(IPP_LOG_PTR_WADR),
                           "WE", static_cast<unsigned int>(IPP_LOG_PTR_RADR_WE), static_cast<unsigned int>(IPP_LOG_PTR_RADR), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IPP_LOG_RDAT", IPP_LOG_RDAT, 0, 0x0),
                       new XDB::MemHydrant(2048,IPP_LOG_PTR,IPP_LOG_PTR_RADR));
            myRegs.add(new XDB::RegisterInfo("IPP_PKT_ERR", IPP_PKT_ERR, 0, 0x3f),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(IPP_PKT_ERR_BYTE), static_cast<unsigned int>(IPP_PKT_ERR_BYTE),
                           "RC", static_cast<unsigned int>(IPP_PKT_ERR_TYPE), static_cast<unsigned int>(IPP_PKT_ERR_TYPE),
                           "RC", static_cast<unsigned int>(IPP_PKT_ERR_POIS), static_cast<unsigned int>(IPP_PKT_ERR_POIS),
                           "RC", static_cast<unsigned int>(IPP_PKT_ERR_LEN), static_cast<unsigned int>(IPP_PKT_ERR_LEN),
                           "RC", static_cast<unsigned int>(IPP_PKT_ERR_FRM), static_cast<unsigned int>(IPP_PKT_ERR_FRM),
                           "RC", static_cast<unsigned int>(IPP_PKT_ERR_PCIE), static_cast<unsigned int>(IPP_PKT_ERR_PCIE), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("OPA_LOG_CMP0", OPA_LOG_CMP0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("OPA_LOG_CMP1", OPA_LOG_CMP1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("OPA_LOG_CMP2", OPA_LOG_CMP2, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("OPA_LOG_CMP3", OPA_LOG_CMP3, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("OPA_LOG_CSR", OPA_LOG_CSR, 0, 0xfffe1fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(OPA_LOG_CSR_BAR_MSK_WE), static_cast<unsigned int>(0x7e000000),
                           "WE", static_cast<unsigned int>(OPA_LOG_CSR_BAR_CMP_WE), static_cast<unsigned int>(0xfc0000),
                           "WE", static_cast<unsigned int>(OPA_LOG_CSR_SIZE_WE), static_cast<unsigned int>(OPA_LOG_CSR_SIZE),
                           "WE", static_cast<unsigned int>(OPA_LOG_CSR_TRIG_WE), static_cast<unsigned int>(0xc),
                           "WE", static_cast<unsigned int>(OPA_LOG_CSR_EN_WE), static_cast<unsigned int>(OPA_LOG_CSR_EN), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("OPA_LOG_FILT", OPA_LOG_FILT, 0, 0xffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(OPA_LOG_FILT_BAR_WE), static_cast<unsigned int>(OPA_LOG_FILT_BAR),
                           "WE", static_cast<unsigned int>(OPA_LOG_FILT_TYPE_EN_WE), static_cast<unsigned int>(0xfc),
                           "WE", static_cast<unsigned int>(OPA_LOG_FILT_CAP_EN_WE), static_cast<unsigned int>(OPA_LOG_FILT_CAP_EN), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("OPA_LOG_MSK0", OPA_LOG_MSK0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("OPA_LOG_MSK1", OPA_LOG_MSK1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("OPA_LOG_MSK2", OPA_LOG_MSK2, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("OPA_LOG_MSK3", OPA_LOG_MSK3, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("OPA_LOG_PTR", OPA_LOG_PTR, 0, 0x81ff87ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(OPA_LOG_PTR_WADR_WE), static_cast<unsigned int>(OPA_LOG_PTR_WADR),
                           "WE", static_cast<unsigned int>(OPA_LOG_PTR_RADR_WE), static_cast<unsigned int>(OPA_LOG_PTR_RADR), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("OPA_LOG_RDAT", OPA_LOG_RDAT, 0, 0x0),
                       new XDB::MemHydrant(2048,OPA_LOG_PTR,OPA_LOG_PTR_RADR));
            myRegs.add(new XDB::RegisterInfo("OPA_PKT_ERR", OPA_PKT_ERR, 0, 0xf),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(OPA_PKT_ERR_CRED), static_cast<unsigned int>(OPA_PKT_ERR_CRED),
                           "RC", static_cast<unsigned int>(OPA_PKT_ERR_LEN), static_cast<unsigned int>(OPA_PKT_ERR_LEN),
                           "RC", static_cast<unsigned int>(OPA_PKT_ERR_ARB), static_cast<unsigned int>(OPA_PKT_ERR_ARB),
                           "RC", static_cast<unsigned int>(OPA_PKT_ERR_CMD), static_cast<unsigned int>(OPA_PKT_ERR_CMD), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SEG0STATS_MAXIOCTR", SEG0STATS_MAXIOCTR, 0, 0x80000000),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(SEG0STATS_MAXIOCTR_SGS_RESET), static_cast<unsigned int>(SEG0STATS_MAXIOCTR_SGS_RESET), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SQR_BIST_CSR", SQR_BIST_CSR, 0, 0xf),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SQR_BIST_CSR_DAT_SEL_WE), static_cast<unsigned int>(SQR_BIST_CSR_DAT_SEL), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SQR_BIST_DPTH", SQR_BIST_DPTH, 0, 0x3ffffff));
            myRegs.add(new XDB::RegisterInfo("SQR_BIST_EADR", SQR_BIST_EADR, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SQR_BIST_EDAT", SQR_BIST_EDAT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SQR_CSR_ADR", SQR_CSR_ADR, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("SQR_CSR_DAT", SQR_CSR_DAT, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("SQR_ERR", SQR_ERR, 0, 0xf1f),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(SQR_ERR_S4_DLY), static_cast<unsigned int>(SQR_ERR_S4_DLY),
                           "RC", static_cast<unsigned int>(SQR_ERR_S3_DLY), static_cast<unsigned int>(SQR_ERR_S3_DLY),
                           "RC", static_cast<unsigned int>(SQR_ERR_S4_TIM), static_cast<unsigned int>(SQR_ERR_S4_TIM),
                           "RC", static_cast<unsigned int>(SQR_ERR_S3_TIM), static_cast<unsigned int>(SQR_ERR_S3_TIM),
                           "RC", static_cast<unsigned int>(SQR_ERR_PLL_LCK), static_cast<unsigned int>(SQR_ERR_PLL_LCK),
                           "RC", static_cast<unsigned int>(SQR_ERR_S2_DLY), static_cast<unsigned int>(SQR_ERR_S2_DLY),
                           "RC", static_cast<unsigned int>(SQR_ERR_S1_DLY), static_cast<unsigned int>(SQR_ERR_S1_DLY),
                           "RC", static_cast<unsigned int>(SQR_ERR_S2_TIM), static_cast<unsigned int>(SQR_ERR_S2_TIM),
                           "RC", static_cast<unsigned int>(SQR_ERR_S1_TIM), static_cast<unsigned int>(SQR_ERR_S1_TIM), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SQR_SG0_DPADR", SQR_SG0_DPADR, 0, 0x1ffffff));
            myRegs.add(new XDB::RegisterInfo("SQR_SG0_DPDAT", SQR_SG0_DPDAT, 0, 0x0),
                       new XDB::MemHydrant(1024,SQR_SG0_DPADR,SQR_SG0_DPADR_ADR));
            // Module CPI_Seg0_Pg48_to_SegIF_pg0_S1
            myRegs.add(new XDB::RegisterInfo("DMA_CPUL_S1", DMA_CPUL_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DMA_CPUU_S1", DMA_CPUU_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DMA_CSR_S1", DMA_CSR_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DSQ_BASE_S1", DSQ_BASE_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DSQ_CTL_S1", DSQ_CTL_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DSQ_MCTR_S1", DSQ_MCTR_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DSQ_MEM_P_S1", DSQ_MEM_P_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DSQ_MFIFO_P_S1", DSQ_MFIFO_P_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DSQ_STAT_S1", DSQ_STAT_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("EVDSQ_S1", EVDSQ_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("EVGEN_S1", EVGEN_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("EVMAP_S1", EVMAP_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("EVTRG_DLY_S1", EVTRG_DLY_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("JTAG_CSR_S1", JTAG_CSR_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("JTAG_RD0_S1", JTAG_RD0_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("JTAG_RD1_S1", JTAG_RD1_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("JTAG_WR_S1", JTAG_WR_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SBUS_CTL_S1", SBUS_CTL_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SBUS_STAT_S1", SBUS_STAT_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SEG_STATL_S1", SEG_STATL_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SEG_STATU_S1", SEG_STATU_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("STP_CSR_S1", STP_CSR_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("STP_INSTR_P_S1", STP_INSTR_P_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("TAGDELAY_S1", TAGDELAY_S1, 0, 0x0));
            // Module CPI_Seg0_Serial_S1
            myRegs.add(new XDB::RegisterInfo("GPIO_S1", GPIO_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("I2C_CSR_S1", I2C_CSR_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("I2C_RD_S1", I2C_RD_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("I2C_WR_S1", I2C_WR_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SPI_CSR_S1", SPI_CSR_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SPI_RD_S1", SPI_RD_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SPI_WR_S1", SPI_WR_S1, 0, 0x0));
            // Module CPI_Itr_Control_S1
            myRegs.add(new XDB::RegisterInfo("ITR_CAUSL_S1", ITR_CAUSL_S1, 0, 0xffffffff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(ITR_CAUSL_S1_DAT), static_cast<unsigned int>(ITR_CAUSL_S1_DAT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("ITR_CAUSU_S1", ITR_CAUSU_S1, 0, 0xffffff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(ITR_CAUSU_S1_DAT), static_cast<unsigned int>(ITR_CAUSU_S1_DAT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("ITR_CFALL_S1", ITR_CFALL_S1, 0, 0xffffffff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(ITR_CFALL_S1_DAT), static_cast<unsigned int>(ITR_CFALL_S1_DAT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("ITR_CFALU_S1", ITR_CFALU_S1, 0, 0xffffff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(ITR_CFALU_S1_DAT), static_cast<unsigned int>(ITR_CFALU_S1_DAT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("ITR_EDGL_S1", ITR_EDGL_S1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("ITR_EDGU_S1", ITR_EDGU_S1, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("ITR_ENAL_S1", ITR_ENAL_S1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("ITR_ENAU_S1", ITR_ENAU_S1, 0, 0x1ffffff));
            myRegs.add(new XDB::RegisterInfo("ITR_MODL_S1", ITR_MODL_S1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("ITR_MODU_S1", ITR_MODU_S1, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("ITR_POLL_S1", ITR_POLL_S1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("ITR_POLU_S1", ITR_POLU_S1, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("MIR_ACCL_S1", MIR_ACCL_S1, 0, 0xffffffff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(MIR_ACCL_S1_DAT), static_cast<unsigned int>(MIR_ACCL_S1_DAT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("MIR_ACCU_S1", MIR_ACCU_S1, 0, 0x1ffffff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(MIR_ACCU_S1_DAT), static_cast<unsigned int>(MIR_ACCU_S1_DAT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("MIR_CTR_S1", MIR_CTR_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("MIR_MSKL_S1", MIR_MSKL_S1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("MIR_MSKU_S1", MIR_MSKU_S1, 0, 0xffffff));
            // Module CPI_Dbg_Segment_S1
            myRegs.add(new XDB::RegisterInfo("DBG_CMQ_P_S1", DBG_CMQ_P_S1, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("DBG_CMQ_S1", DBG_CMQ_S1, 0, 0x0),
                       new XDB::MemHydrant(1024,DBG_CMQ_P_S1,DBG_CMQ_P_S1_ADR));
            myRegs.add(new XDB::RegisterInfo("DBG_DCPL_P_S1", DBG_DCPL_P_S1, 0, 0x1fff));
            myRegs.add(new XDB::RegisterInfo("DBG_DCPL_S1", DBG_DCPL_S1, 0, 0x0),
                       new XDB::MemHydrant(8192,DBG_DCPL_P_S1,DBG_DCPL_P_S1_ADR));
            myRegs.add(new XDB::RegisterInfo("DBG_DMRX_P_S1", DBG_DMRX_P_S1, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("DBG_DMRX_S1", DBG_DMRX_S1, 0, 0x0),
                       new XDB::MemHydrant(1024,DBG_DMRX_P_S1,DBG_DMRX_P_S1_ADR));
            myRegs.add(new XDB::RegisterInfo("DBG_DSQ_P_S1", DBG_DSQ_P_S1, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("DBG_DSQ_S1", DBG_DSQ_S1, 0, 0x0),
                       new XDB::MemHydrant(256,DBG_DSQ_P_S1,DBG_DSQ_P_S1_ADR));
            myRegs.add(new XDB::RegisterInfo("DBG_DTA_P_S1", DBG_DTA_P_S1, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("DBG_DTA_S1", DBG_DTA_S1, 0, 0x0),
                       new XDB::MemHydrant(1024,DBG_DTA_P_S1,DBG_DTA_P_S1_ADR));
            myRegs.add(new XDB::RegisterInfo("DBG_ICDC_P_S1", DBG_ICDC_P_S1, 0, 0x1ff));
            myRegs.add(new XDB::RegisterInfo("DBG_ICDC_S1", DBG_ICDC_S1, 0, 0x0),
                       new XDB::MemHydrant(512,DBG_ICDC_P_S1,DBG_ICDC_P_S1_ADR));
            myRegs.add(new XDB::RegisterInfo("DBG_INF_P_S1", DBG_INF_P_S1, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("DBG_INF_S1", DBG_INF_S1, 0, 0x0),
                       new XDB::MemHydrant(1024,DBG_INF_P_S1,DBG_INF_P_S1_ADR));
            myRegs.add(new XDB::RegisterInfo("DBG_ISDC_P_S1", DBG_ISDC_P_S1, 0, 0x1ff));
            myRegs.add(new XDB::RegisterInfo("DBG_ISDC_S1", DBG_ISDC_S1, 0, 0x0),
                       new XDB::MemHydrant(512,DBG_ISDC_P_S1,DBG_ISDC_P_S1_ADR));
            myRegs.add(new XDB::RegisterInfo("DBG_RDA_P_S1", DBG_RDA_P_S1, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("DBG_RDA_S1", DBG_RDA_S1, 0, 0x0),
                       new XDB::MemHydrant(1024,DBG_RDA_P_S1,DBG_RDA_P_S1_ADR));
            myRegs.add(new XDB::RegisterInfo("DBG_STP_P_S1", DBG_STP_P_S1, 0, 0x1ff));
            myRegs.add(new XDB::RegisterInfo("DBG_STP_S1", DBG_STP_S1, 0, 0x0),
                       new XDB::MemHydrant(512,DBG_STP_P_S1,DBG_STP_P_S1_ADR));
            myRegs.add(new XDB::RegisterInfo("SLG_AMSK_S1", SLG_AMSK_S1, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("SLG_CSR_S1", SLG_CSR_S1, 0, 0x70e3fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SLG_CSR_S1_TRG_EN_WE), static_cast<unsigned int>(0x3000000),
                           "WE", static_cast<unsigned int>(SLG_CSR_S1_HDRFLT_WE), static_cast<unsigned int>(SLG_CSR_S1_HDRFLT),
                           "WE", static_cast<unsigned int>(SLG_CSR_S1_CP_SZ_WE), static_cast<unsigned int>(SLG_CSR_S1_CP_SZ),
                           "WE", static_cast<unsigned int>(SLG_CSR_S1_TRIG_WE), static_cast<unsigned int>(0xc),
                           "WE", static_cast<unsigned int>(SLG_CSR_S1_EN_WE), static_cast<unsigned int>(SLG_CSR_S1_EN), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SLG_DMSK_S1", SLG_DMSK_S1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("SLG_DTRG_S1", SLG_DTRG_S1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("SLG_HLDOFF_S1", SLG_HLDOFF_S1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("SLG_MEM_P_S1", SLG_MEM_P_S1, 0, 0x81ff83ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SLG_MEM_P_S1_WADR_WE), static_cast<unsigned int>(0x1ff0000),
                           "WE", static_cast<unsigned int>(SLG_MEM_P_S1_RADR_WE), static_cast<unsigned int>(SLG_MEM_P_S1_RADR), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SLG_MEM_S1", SLG_MEM_S1, 0, 0x0),
                       new XDB::MemHydrant(1024,SLG_MEM_P_S1,SLG_MEM_P_S1_RADR));
            myRegs.add(new XDB::RegisterInfo("SLG_TADR_S1", SLG_TADR_S1, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("SST_DCPU_S1", SST_DCPU_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SST_DDMA_S1", SST_DDMA_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SST_DDSQ_S1", SST_DDSQ_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SST_MAXIO_S1", SST_MAXIO_S1, 0, 0x80000000),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(SST_MAXIO_S1_RST), static_cast<unsigned int>(SST_MAXIO_S1_RST), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SST_MAXQ_S1", SST_MAXQ_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SST_QCPU_S1", SST_QCPU_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SST_QDMA_S1", SST_QDMA_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SST_QDSQ_S1", SST_QDSQ_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SST_QSTP_S1", SST_QSTP_S1, 0, 0x0));
            // Module CPI_Seg0_Pg48_to_SegIF_pg0_S2
            myRegs.add(new XDB::RegisterInfo("DMA_CPUL_S2", DMA_CPUL_S2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DMA_CPUU_S2", DMA_CPUU_S2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DMA_CSR_S2", DMA_CSR_S2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DSQ_BASE_S2", DSQ_BASE_S2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DSQ_CTL_S2", DSQ_CTL_S2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DSQ_MCTR_S2", DSQ_MCTR_S2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DSQ_MEM_P_S2", DSQ_MEM_P_S2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DSQ_MFIFO_P_S2", DSQ_MFIFO_P_S2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DSQ_STAT_S2", DSQ_STAT_S2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("EVDSQ_S2", EVDSQ_S2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("EVGEN_S2", EVGEN_S2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("EVMAP_S2", EVMAP_S2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("EVTRG_DLY_S2", EVTRG_DLY_S2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("JTAG_CSR_S2", JTAG_CSR_S2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("JTAG_RD0_S2", JTAG_RD0_S2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("JTAG_RD1_S2", JTAG_RD1_S2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("JTAG_WR_S2", JTAG_WR_S2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SBUS_CTL_S2", SBUS_CTL_S2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SBUS_STAT_S2", SBUS_STAT_S2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SEG_STATL_S2", SEG_STATL_S2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SEG_STATU_S2", SEG_STATU_S2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("STP_CSR_S2", STP_CSR_S2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("STP_INSTR_P_S2", STP_INSTR_P_S2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("TAGDELAY_S2", TAGDELAY_S2, 0, 0x0));
            // Module CPI_Itr_Control_S2
            myRegs.add(new XDB::RegisterInfo("ITR_CAUSL_S2", ITR_CAUSL_S2, 0, 0xffffffff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(ITR_CAUSL_S2_DAT), static_cast<unsigned int>(ITR_CAUSL_S2_DAT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("ITR_CAUSU_S2", ITR_CAUSU_S2, 0, 0xffffff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(ITR_CAUSU_S2_DAT), static_cast<unsigned int>(ITR_CAUSU_S2_DAT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("ITR_CFALL_S2", ITR_CFALL_S2, 0, 0xffffffff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(ITR_CFALL_S2_DAT), static_cast<unsigned int>(ITR_CFALL_S2_DAT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("ITR_CFALU_S2", ITR_CFALU_S2, 0, 0xffffff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(ITR_CFALU_S2_DAT), static_cast<unsigned int>(ITR_CFALU_S2_DAT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("ITR_EDGL_S2", ITR_EDGL_S2, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("ITR_EDGU_S2", ITR_EDGU_S2, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("ITR_ENAL_S2", ITR_ENAL_S2, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("ITR_ENAU_S2", ITR_ENAU_S2, 0, 0x1ffffff));
            myRegs.add(new XDB::RegisterInfo("ITR_MODL_S2", ITR_MODL_S2, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("ITR_MODU_S2", ITR_MODU_S2, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("ITR_POLL_S2", ITR_POLL_S2, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("ITR_POLU_S2", ITR_POLU_S2, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("MIR_ACCL_S2", MIR_ACCL_S2, 0, 0xffffffff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(MIR_ACCL_S2_DAT), static_cast<unsigned int>(MIR_ACCL_S2_DAT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("MIR_ACCU_S2", MIR_ACCU_S2, 0, 0x1ffffff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(MIR_ACCU_S2_DAT), static_cast<unsigned int>(MIR_ACCU_S2_DAT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("MIR_CTR_S2", MIR_CTR_S2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("MIR_MSKL_S2", MIR_MSKL_S2, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("MIR_MSKU_S2", MIR_MSKU_S2, 0, 0xffffff));
            // Module CPI_Dbg_Segment_S2
            myRegs.add(new XDB::RegisterInfo("DBG_CMQ_P_S2", DBG_CMQ_P_S2, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("DBG_CMQ_S2", DBG_CMQ_S2, 0, 0x0),
                       new XDB::MemHydrant(1024,DBG_CMQ_P_S2,DBG_CMQ_P_S2_ADR));
            myRegs.add(new XDB::RegisterInfo("DBG_DCPL_P_S2", DBG_DCPL_P_S2, 0, 0x1fff));
            myRegs.add(new XDB::RegisterInfo("DBG_DCPL_S2", DBG_DCPL_S2, 0, 0x0),
                       new XDB::MemHydrant(8192,DBG_DCPL_P_S2,DBG_DCPL_P_S2_ADR));
            myRegs.add(new XDB::RegisterInfo("DBG_DMRX_P_S2", DBG_DMRX_P_S2, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("DBG_DMRX_S2", DBG_DMRX_S2, 0, 0x0),
                       new XDB::MemHydrant(1024,DBG_DMRX_P_S2,DBG_DMRX_P_S2_ADR));
            myRegs.add(new XDB::RegisterInfo("DBG_DSQ_P_S2", DBG_DSQ_P_S2, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("DBG_DSQ_S2", DBG_DSQ_S2, 0, 0x0),
                       new XDB::MemHydrant(256,DBG_DSQ_P_S2,DBG_DSQ_P_S2_ADR));
            myRegs.add(new XDB::RegisterInfo("DBG_DTA_P_S2", DBG_DTA_P_S2, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("DBG_DTA_S2", DBG_DTA_S2, 0, 0x0),
                       new XDB::MemHydrant(1024,DBG_DTA_P_S2,DBG_DTA_P_S2_ADR));
            myRegs.add(new XDB::RegisterInfo("DBG_ICDC_P_S2", DBG_ICDC_P_S2, 0, 0x1ff));
            myRegs.add(new XDB::RegisterInfo("DBG_ICDC_S2", DBG_ICDC_S2, 0, 0x0),
                       new XDB::MemHydrant(512,DBG_ICDC_P_S2,DBG_ICDC_P_S2_ADR));
            myRegs.add(new XDB::RegisterInfo("DBG_INF_P_S2", DBG_INF_P_S2, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("DBG_INF_S2", DBG_INF_S2, 0, 0x0),
                       new XDB::MemHydrant(1024,DBG_INF_P_S2,DBG_INF_P_S2_ADR));
            myRegs.add(new XDB::RegisterInfo("DBG_ISDC_P_S2", DBG_ISDC_P_S2, 0, 0x1ff));
            myRegs.add(new XDB::RegisterInfo("DBG_ISDC_S2", DBG_ISDC_S2, 0, 0x0),
                       new XDB::MemHydrant(512,DBG_ISDC_P_S2,DBG_ISDC_P_S2_ADR));
            myRegs.add(new XDB::RegisterInfo("DBG_RDA_P_S2", DBG_RDA_P_S2, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("DBG_RDA_S2", DBG_RDA_S2, 0, 0x0),
                       new XDB::MemHydrant(1024,DBG_RDA_P_S2,DBG_RDA_P_S2_ADR));
            myRegs.add(new XDB::RegisterInfo("DBG_STP_P_S2", DBG_STP_P_S2, 0, 0x1ff));
            myRegs.add(new XDB::RegisterInfo("DBG_STP_S2", DBG_STP_S2, 0, 0x0),
                       new XDB::MemHydrant(512,DBG_STP_P_S2,DBG_STP_P_S2_ADR));
            myRegs.add(new XDB::RegisterInfo("SLG_AMSK_S2", SLG_AMSK_S2, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("SLG_CSR_S2", SLG_CSR_S2, 0, 0x70e3fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SLG_CSR_S2_TRG_EN_WE), static_cast<unsigned int>(0x3000000),
                           "WE", static_cast<unsigned int>(SLG_CSR_S2_HDRFLT_WE), static_cast<unsigned int>(SLG_CSR_S2_HDRFLT),
                           "WE", static_cast<unsigned int>(SLG_CSR_S2_CP_SZ_WE), static_cast<unsigned int>(SLG_CSR_S2_CP_SZ),
                           "WE", static_cast<unsigned int>(SLG_CSR_S2_TRIG_WE), static_cast<unsigned int>(0xc),
                           "WE", static_cast<unsigned int>(SLG_CSR_S2_EN_WE), static_cast<unsigned int>(SLG_CSR_S2_EN), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SLG_DMSK_S2", SLG_DMSK_S2, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("SLG_DTRG_S2", SLG_DTRG_S2, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("SLG_HLDOFF_S2", SLG_HLDOFF_S2, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("SLG_MEM_P_S2", SLG_MEM_P_S2, 0, 0x81ff83ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SLG_MEM_P_S2_WADR_WE), static_cast<unsigned int>(0x1ff0000),
                           "WE", static_cast<unsigned int>(SLG_MEM_P_S2_RADR_WE), static_cast<unsigned int>(SLG_MEM_P_S2_RADR), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SLG_MEM_S2", SLG_MEM_S2, 0, 0x0),
                       new XDB::MemHydrant(1024,SLG_MEM_P_S2,SLG_MEM_P_S2_RADR));
            myRegs.add(new XDB::RegisterInfo("SLG_TADR_S2", SLG_TADR_S2, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("SST_DCPU_S2", SST_DCPU_S2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SST_DDMA_S2", SST_DDMA_S2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SST_DDSQ_S2", SST_DDSQ_S2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SST_MAXIO_S2", SST_MAXIO_S2, 0, 0x80000000),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(SST_MAXIO_S2_RST), static_cast<unsigned int>(SST_MAXIO_S2_RST), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SST_MAXQ_S2", SST_MAXQ_S2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SST_QCPU_S2", SST_QCPU_S2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SST_QDMA_S2", SST_QDMA_S2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SST_QDSQ_S2", SST_QDSQ_S2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SST_QSTP_S2", SST_QSTP_S2, 0, 0x0));
        }
#endif // INSTALL_REGTABLE
      } // End CPIN

#ifdef INSTALL_REGTABLE
      void installRegTable(XDB::RegisterTable *tbl) {

        CPIN::installRegTable(tbl);

      }
#endif // INSTALL_REGTABLE
    } // namespace SEG0
    namespace SEG1 {
      namespace CPIN { 
     // Begin Module CPI_SegIF_Page0
        // Definitions for CPI_SegIF_Page0::SEG_DIAG
        constexpr  XDB::REG_ADDR_TYPE SEG_DIAG = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG_DIAG_B3 = 0xff000000;
        constexpr   int SEG_DIAG_B3_OFFSET = 24;
        constexpr   int SEG_DIAG_B3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG_DIAG_B2 = 0xff0000;
        constexpr   int SEG_DIAG_B2_OFFSET = 16;
        constexpr   int SEG_DIAG_B2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG_DIAG_B1 = 0xff00;
        constexpr   int SEG_DIAG_B1_OFFSET = 8;
        constexpr   int SEG_DIAG_B1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG_DIAG_N1 = 0xf0;
        constexpr   int SEG_DIAG_N1_OFFSET = 4;
        constexpr   int SEG_DIAG_N1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG_DIAG_N0 = 0xf;
        constexpr   int SEG_DIAG_N0_OFFSET = 0;
        constexpr   int SEG_DIAG_N0_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::TAGDELAY
        constexpr  XDB::REG_ADDR_TYPE TAGDELAY = 0x4;
        constexpr   XDB::REG_MASK_TYPE TAGDELAY_TAG = 0xff000000;
        constexpr   int TAGDELAY_TAG_OFFSET = 24;
        constexpr   int TAGDELAY_TAG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TAGDELAY_DLY = 0xffffff;
        constexpr   int TAGDELAY_DLY_OFFSET = 0;
        constexpr   int TAGDELAY_DLY_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::SEG_STATL
        constexpr  XDB::REG_ADDR_TYPE SEG_STATL = 0x8;
        constexpr   XDB::REG_MASK_TYPE SEG_STATL_PBITS = 0xffff0000;
        constexpr   int SEG_STATL_PBITS_OFFSET = 16;
        constexpr   int SEG_STATL_PBITS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG_STATL_STL_STP = 0x8000;
        constexpr   int SEG_STATL_STL_STP_OFFSET = 15;
        constexpr   int SEG_STATL_STL_STP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG_STATL_STL_DSQ = 0x4000;
        constexpr   int SEG_STATL_STL_DSQ_OFFSET = 14;
        constexpr   int SEG_STATL_STL_DSQ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG_STATL_DMA_ERR = 0x2000;
        constexpr   int SEG_STATL_DMA_ERR_OFFSET = 13;
        constexpr   int SEG_STATL_DMA_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG_STATL_DMA_BUSY = 0x1000;
        constexpr   int SEG_STATL_DMA_BUSY_OFFSET = 12;
        constexpr   int SEG_STATL_DMA_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG_STATL_STP_ERR = 0x800;
        constexpr   int SEG_STATL_STP_ERR_OFFSET = 11;
        constexpr   int SEG_STATL_STP_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG_STATL_STP_BUSY = 0x400;
        constexpr   int SEG_STATL_STP_BUSY_OFFSET = 10;
        constexpr   int SEG_STATL_STP_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG_STATL_SEG_ERR = 0x200;
        constexpr   int SEG_STATL_SEG_ERR_OFFSET = 9;
        constexpr   int SEG_STATL_SEG_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG_STATL_SGB_OFF = 0x100;
        constexpr   int SEG_STATL_SGB_OFF_OFFSET = 8;
        constexpr   int SEG_STATL_SGB_OFF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG_STATL_DSQ_ERR = 0x8;
        constexpr   int SEG_STATL_DSQ_ERR_OFFSET = 3;
        constexpr   int SEG_STATL_DSQ_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG_STATL_DSQ_BUSY = 0x4;
        constexpr   int SEG_STATL_DSQ_BUSY_OFFSET = 2;
        constexpr   int SEG_STATL_DSQ_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG_STATL_MF_DATA = 0x2;
        constexpr   int SEG_STATL_MF_DATA_OFFSET = 1;
        constexpr   int SEG_STATL_MF_DATA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG_STATL_DAC_NZ = 0x1;
        constexpr   int SEG_STATL_DAC_NZ_OFFSET = 0;
        constexpr   int SEG_STATL_DAC_NZ_RESET = 0x1;
        // Definitions for CPI_SegIF_Page0::SEG_STATU
        constexpr  XDB::REG_ADDR_TYPE SEG_STATU = 0xc;
        constexpr   XDB::REG_MASK_TYPE SEG_STATU_TAG = 0xff000000;
        constexpr   int SEG_STATU_TAG_OFFSET = 24;
        constexpr   int SEG_STATU_TAG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG_STATU_PBITS = 0xffffff;
        constexpr   int SEG_STATU_PBITS_OFFSET = 0;
        constexpr   int SEG_STATU_PBITS_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::SBUS_CTL
        constexpr  XDB::REG_ADDR_TYPE SBUS_CTL = 0x10;
        constexpr   XDB::REG_MASK_TYPE SBUS_CTL_RST = 0x80000000;
        constexpr   int SBUS_CTL_RST_OFFSET = 31;
        constexpr   int SBUS_CTL_RST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SBUS_CTL_REFRATE_WE = 0x80000;
        constexpr   int SBUS_CTL_REFRATE_WE_OFFSET = 19;
        constexpr   XDB::REG_MASK_TYPE SBUS_CTL_REFRATE = 0x70000;
        constexpr   int SBUS_CTL_REFRATE_OFFSET = 16;
        constexpr   int SBUS_CTL_REFRATE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SBUS_CTL_ST_DSQ_WE = 0x8000;
        constexpr   int SBUS_CTL_ST_DSQ_WE_OFFSET = 15;
        constexpr   int SBUS_CTL_ST_DSQ_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SBUS_CTL_ST_DSQ = 0x4000;
        constexpr   int SBUS_CTL_ST_DSQ_OFFSET = 14;
        constexpr   int SBUS_CTL_ST_DSQ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SBUS_CTL_ST_STP_WE = 0x2000;
        constexpr   int SBUS_CTL_ST_STP_WE_OFFSET = 13;
        constexpr   int SBUS_CTL_ST_STP_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SBUS_CTL_ST_STP = 0x1000;
        constexpr   int SBUS_CTL_ST_STP_OFFSET = 12;
        constexpr   int SBUS_CTL_ST_STP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SBUS_CTL_EEVL_WE = 0x400;
        constexpr   int SBUS_CTL_EEVL_WE_OFFSET = 10;
        constexpr   int SBUS_CTL_EEVL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SBUS_CTL_EEVL = 0x300;
        constexpr   int SBUS_CTL_EEVL_OFFSET = 8;
        constexpr   int SBUS_CTL_EEVL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SBUS_CTL_TMO_WE = 0x80;
        constexpr   int SBUS_CTL_TMO_WE_OFFSET = 7;
        constexpr   int SBUS_CTL_TMO_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SBUS_CTL_TMO = 0x7f;
        constexpr   int SBUS_CTL_TMO_OFFSET = 0;
        constexpr   int SBUS_CTL_TMO_RESET = 0xa;
        // Definitions for CPI_SegIF_Page0::SBUS_STAT
        constexpr  XDB::REG_ADDR_TYPE SBUS_STAT = 0x14;
        constexpr   XDB::REG_MASK_TYPE SBUS_STAT_CMQ_ST = 0xf0000;
        constexpr   int SBUS_STAT_CMQ_ST_OFFSET = 16;
        constexpr   int SBUS_STAT_CMQ_ST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SBUS_STAT_REF = 0x800;
        constexpr   int SBUS_STAT_REF_OFFSET = 11;
        constexpr   int SBUS_STAT_REF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SBUS_STAT_RATE = 0x400;
        constexpr   int SBUS_STAT_RATE_OFFSET = 10;
        constexpr   int SBUS_STAT_RATE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SBUS_STAT_RD_TO = 0x40;
        constexpr   int SBUS_STAT_RD_TO_OFFSET = 6;
        constexpr   int SBUS_STAT_RD_TO_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SBUS_STAT_SB_ERR = 0x20;
        constexpr   int SBUS_STAT_SB_ERR_OFFSET = 5;
        constexpr   int SBUS_STAT_SB_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SBUS_STAT_SB_HLD = 0x10;
        constexpr   int SBUS_STAT_SB_HLD_OFFSET = 4;
        constexpr   int SBUS_STAT_SB_HLD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SBUS_STAT_P0_TO = 0x8;
        constexpr   int SBUS_STAT_P0_TO_OFFSET = 3;
        constexpr   int SBUS_STAT_P0_TO_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SBUS_STAT_SB_TO = 0x4;
        constexpr   int SBUS_STAT_SB_TO_OFFSET = 2;
        constexpr   int SBUS_STAT_SB_TO_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SBUS_STAT_LFSR_ERR = 0x2;
        constexpr   int SBUS_STAT_LFSR_ERR_OFFSET = 1;
        constexpr   int SBUS_STAT_LFSR_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SBUS_STAT_SB_OFF = 0x1;
        constexpr   int SBUS_STAT_SB_OFF_OFFSET = 0;
        constexpr   int SBUS_STAT_SB_OFF_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::SEG_LFSR
        constexpr  XDB::REG_ADDR_TYPE SEG_LFSR = 0x18;
        constexpr   XDB::REG_MASK_TYPE SEG_LFSR_SEED = 0xffffffff;
        constexpr   int SEG_LFSR_SEED_OFFSET = 0;
        constexpr   int SEG_LFSR_SEED_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::SEG_LFSRU
        constexpr  XDB::REG_ADDR_TYPE SEG_LFSRU = 0x1c;
        constexpr   XDB::REG_MASK_TYPE SEG_LFSRU_SEED = 0xffffffff;
        constexpr   int SEG_LFSRU_SEED_OFFSET = 0;
        constexpr   int SEG_LFSRU_SEED_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::DMA_CSR
        constexpr  XDB::REG_ADDR_TYPE DMA_CSR = 0x20;
        constexpr   XDB::REG_MASK_TYPE DMA_CSR_DT_P = 0x7fc00000;
        constexpr   int DMA_CSR_DT_P_OFFSET = 22;
        constexpr   int DMA_CSR_DT_P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DMA_CSR_MRX_ERR = 0x200000;
        constexpr   int DMA_CSR_MRX_ERR_OFFSET = 21;
        constexpr   int DMA_CSR_MRX_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DMA_CSR_RDR_ERR = 0x100000;
        constexpr   int DMA_CSR_RDR_ERR_OFFSET = 20;
        constexpr   int DMA_CSR_RDR_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DMA_CSR_SPF_ERR = 0x80000;
        constexpr   int DMA_CSR_SPF_ERR_OFFSET = 19;
        constexpr   int DMA_CSR_SPF_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DMA_CSR_CPL_ERR = 0x40000;
        constexpr   int DMA_CSR_CPL_ERR_OFFSET = 18;
        constexpr   int DMA_CSR_CPL_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DMA_CSR_SEQ_ERR = 0x20000;
        constexpr   int DMA_CSR_SEQ_ERR_OFFSET = 17;
        constexpr   int DMA_CSR_SEQ_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DMA_CSR_BSY = 0x10000;
        constexpr   int DMA_CSR_BSY_OFFSET = 16;
        constexpr   int DMA_CSR_BSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DMA_CSR_EN_WE = 0x2000;
        constexpr   int DMA_CSR_EN_WE_OFFSET = 13;
        constexpr   int DMA_CSR_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DMA_CSR_EN = 0x1000;
        constexpr   int DMA_CSR_EN_OFFSET = 12;
        constexpr   int DMA_CSR_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DMA_CSR_SZ_WE = 0x200;
        constexpr   int DMA_CSR_SZ_WE_OFFSET = 9;
        constexpr   int DMA_CSR_SZ_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DMA_CSR_SZ = 0x1ff;
        constexpr   int DMA_CSR_SZ_OFFSET = 0;
        constexpr   int DMA_CSR_SZ_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::DMA_CPUL
        constexpr  XDB::REG_ADDR_TYPE DMA_CPUL = 0x24;
        constexpr   XDB::REG_MASK_TYPE DMA_CPUL_ADR = 0xfffffffc;
        constexpr   int DMA_CPUL_ADR_OFFSET = 2;
        constexpr   int DMA_CPUL_ADR_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::DMA_CPUU
        constexpr  XDB::REG_ADDR_TYPE DMA_CPUU = 0x28;
        constexpr   XDB::REG_MASK_TYPE DMA_CPUU_ADR = 0xffffffff;
        constexpr   int DMA_CPUU_ADR_OFFSET = 0;
        constexpr   int DMA_CPUU_ADR_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::DSQ_CTL
        constexpr  XDB::REG_ADDR_TYPE DSQ_CTL = 0x30;
        constexpr   XDB::REG_MASK_TYPE DSQ_CTL_FL_MF = 0x10000000;
        constexpr   int DSQ_CTL_FL_MF_OFFSET = 28;
        constexpr   int DSQ_CTL_FL_MF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_CTL_DMAEN_WE = 0x8000000;
        constexpr   int DSQ_CTL_DMAEN_WE_OFFSET = 27;
        constexpr   int DSQ_CTL_DMAEN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_CTL_DMAEN = 0x4000000;
        constexpr   int DSQ_CTL_DMAEN_OFFSET = 26;
        constexpr   int DSQ_CTL_DMAEN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_CTL_EN_WE = 0x2000000;
        constexpr   int DSQ_CTL_EN_WE_OFFSET = 25;
        constexpr   int DSQ_CTL_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_CTL_EN = 0x1000000;
        constexpr   int DSQ_CTL_EN_OFFSET = 24;
        constexpr   int DSQ_CTL_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_CTL_OFST_WE = 0x200000;
        constexpr   int DSQ_CTL_OFST_WE_OFFSET = 21;
        constexpr   int DSQ_CTL_OFST_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_CTL_OFST = 0x1fffff;
        constexpr   int DSQ_CTL_OFST_OFFSET = 0;
        constexpr   int DSQ_CTL_OFST_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::DSQ_STAT
        constexpr  XDB::REG_ADDR_TYPE DSQ_STAT = 0x34;
        constexpr   XDB::REG_MASK_TYPE DSQ_STAT_MF_UF = 0x4000000;
        constexpr   int DSQ_STAT_MF_UF_OFFSET = 26;
        constexpr   int DSQ_STAT_MF_UF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_STAT_P0RD_ER = 0x2000000;
        constexpr   int DSQ_STAT_P0RD_ER_OFFSET = 25;
        constexpr   int DSQ_STAT_P0RD_ER_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_STAT_P0WR_ER = 0x1000000;
        constexpr   int DSQ_STAT_P0WR_ER_OFFSET = 24;
        constexpr   int DSQ_STAT_P0WR_ER_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_STAT_LEF3 = 0x800000;
        constexpr   int DSQ_STAT_LEF3_OFFSET = 23;
        constexpr   int DSQ_STAT_LEF3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_STAT_LEF2 = 0x400000;
        constexpr   int DSQ_STAT_LEF2_OFFSET = 22;
        constexpr   int DSQ_STAT_LEF2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_STAT_LEF1 = 0x200000;
        constexpr   int DSQ_STAT_LEF1_OFFSET = 21;
        constexpr   int DSQ_STAT_LEF1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_STAT_LEF0 = 0x100000;
        constexpr   int DSQ_STAT_LEF0_OFFSET = 20;
        constexpr   int DSQ_STAT_LEF0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_STAT_EF3 = 0x80000;
        constexpr   int DSQ_STAT_EF3_OFFSET = 19;
        constexpr   int DSQ_STAT_EF3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_STAT_EF2 = 0x40000;
        constexpr   int DSQ_STAT_EF2_OFFSET = 18;
        constexpr   int DSQ_STAT_EF2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_STAT_EF1 = 0x20000;
        constexpr   int DSQ_STAT_EF1_OFFSET = 17;
        constexpr   int DSQ_STAT_EF1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_STAT_EF0 = 0x10000;
        constexpr   int DSQ_STAT_EF0_OFFSET = 16;
        constexpr   int DSQ_STAT_EF0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_STAT_TOST = 0xc000;
        constexpr   int DSQ_STAT_TOST_OFFSET = 14;
        constexpr   XDB::REG_MASK_TYPE DSQ_STAT_CRST = 0x3000;
        constexpr   int DSQ_STAT_CRST_OFFSET = 12;
        constexpr   int DSQ_STAT_CRST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_STAT_T2ST = 0xc00;
        constexpr   int DSQ_STAT_T2ST_OFFSET = 10;
        constexpr   int DSQ_STAT_T2ST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_STAT_T1ST = 0x300;
        constexpr   int DSQ_STAT_T1ST_OFFSET = 8;
        constexpr   int DSQ_STAT_T1ST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_STAT_HCND = 0xf0;
        constexpr   int DSQ_STAT_HCND_OFFSET = 4;
        constexpr   int DSQ_STAT_HCND_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_STAT_SQ_ERR = 0x8;
        constexpr   int DSQ_STAT_SQ_ERR_OFFSET = 3;
        constexpr   int DSQ_STAT_SQ_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_STAT_MF_OF = 0x4;
        constexpr   int DSQ_STAT_MF_OF_OFFSET = 2;
        constexpr   int DSQ_STAT_MF_OF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_STAT_MFC_OF = 0x2;
        constexpr   int DSQ_STAT_MFC_OF_OFFSET = 1;
        constexpr   int DSQ_STAT_MFC_OF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_STAT_BSY = 0x1;
        constexpr   int DSQ_STAT_BSY_OFFSET = 0;
        constexpr   int DSQ_STAT_BSY_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::DSQ_BASE
        constexpr  XDB::REG_ADDR_TYPE DSQ_BASE = 0x38;
        constexpr   XDB::REG_MASK_TYPE DSQ_BASE_BNK_WE = 0x4000000;
        constexpr   int DSQ_BASE_BNK_WE_OFFSET = 26;
        constexpr   int DSQ_BASE_BNK_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_BASE_BNK = 0x3800000;
        constexpr   int DSQ_BASE_BNK_OFFSET = 23;
        constexpr   int DSQ_BASE_BNK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_BASE_OFST_WE = 0x400000;
        constexpr   int DSQ_BASE_OFST_WE_OFFSET = 22;
        constexpr   int DSQ_BASE_OFST_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_BASE_OFST = 0x3ffffe;
        constexpr   int DSQ_BASE_OFST_OFFSET = 1;
        constexpr   int DSQ_BASE_OFST_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::DSQ_MCTR
        constexpr  XDB::REG_ADDR_TYPE DSQ_MCTR = 0x3c;
        constexpr   XDB::REG_MASK_TYPE DSQ_MCTR_CNT = 0xffffff;
        constexpr   int DSQ_MCTR_CNT_OFFSET = 0;
        constexpr   int DSQ_MCTR_CNT_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::DSQ_MFIFO
        constexpr  XDB::REG_ADDR_TYPE DSQ_MFIFO = 0x40;
        constexpr   XDB::REG_MASK_TYPE DSQ_MFIFO_DAT = 0xffffffff;
        constexpr   int DSQ_MFIFO_DAT_OFFSET = 0;
        constexpr   int DSQ_MFIFO_DAT_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::DSQ_MFIFO_P
        constexpr  XDB::REG_ADDR_TYPE DSQ_MFIFO_P = 0x44;
        constexpr   XDB::REG_MASK_TYPE DSQ_MFIFO_P_WCNT = 0x1ff0000;
        constexpr   int DSQ_MFIFO_P_WCNT_OFFSET = 16;
        constexpr   int DSQ_MFIFO_P_WCNT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_MFIFO_P_ADR = 0xff;
        constexpr   int DSQ_MFIFO_P_ADR_OFFSET = 0;
        constexpr   int DSQ_MFIFO_P_ADR_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::DSQ_MEM
        constexpr  XDB::REG_ADDR_TYPE DSQ_MEM = 0x48;
        constexpr   XDB::REG_MASK_TYPE DSQ_MEM_DAT = 0xffffffff;
        constexpr   int DSQ_MEM_DAT_OFFSET = 0;
        constexpr   int DSQ_MEM_DAT_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::DSQ_MEM_P
        constexpr  XDB::REG_ADDR_TYPE DSQ_MEM_P = 0x4c;
        constexpr   XDB::REG_MASK_TYPE DSQ_MEM_P_BNK = 0x1c00000;
        constexpr   int DSQ_MEM_P_BNK_OFFSET = 22;
        constexpr   int DSQ_MEM_P_BNK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_MEM_P_ADR = 0x3fffff;
        constexpr   int DSQ_MEM_P_ADR_OFFSET = 0;
        constexpr   int DSQ_MEM_P_ADR_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::STP_CSR
        constexpr  XDB::REG_ADDR_TYPE STP_CSR = 0x58;
        constexpr   XDB::REG_MASK_TYPE STP_CSR_CPOS = 0xff0000;
        constexpr   int STP_CSR_CPOS_OFFSET = 16;
        constexpr   int STP_CSR_CPOS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STP_CSR_BSY = 0x8000;
        constexpr   int STP_CSR_BSY_OFFSET = 15;
        constexpr   int STP_CSR_BSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STP_CSR_RD_ERR = 0x4000;
        constexpr   int STP_CSR_RD_ERR_OFFSET = 14;
        constexpr   int STP_CSR_RD_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STP_CSR_P0_ERR = 0x2000;
        constexpr   int STP_CSR_P0_ERR_OFFSET = 13;
        constexpr   int STP_CSR_P0_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STP_CSR_SQ_ERR = 0x1000;
        constexpr   int STP_CSR_SQ_ERR_OFFSET = 12;
        constexpr   int STP_CSR_SQ_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STP_CSR_EN_WE = 0x800;
        constexpr   int STP_CSR_EN_WE_OFFSET = 11;
        constexpr   int STP_CSR_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STP_CSR_EN = 0x400;
        constexpr   int STP_CSR_EN_OFFSET = 10;
        constexpr   int STP_CSR_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STP_CSR_TSZ_WE = 0x100;
        constexpr   int STP_CSR_TSZ_WE_OFFSET = 8;
        constexpr   int STP_CSR_TSZ_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STP_CSR_TSZ = 0xff;
        constexpr   int STP_CSR_TSZ_OFFSET = 0;
        constexpr   int STP_CSR_TSZ_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::STP_INSTR
        constexpr  XDB::REG_ADDR_TYPE STP_INSTR = 0x50;
        constexpr   XDB::REG_MASK_TYPE STP_INSTR_DAT = 0xffffffff;
        constexpr   int STP_INSTR_DAT_OFFSET = 0;
        constexpr   int STP_INSTR_DAT_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::STP_INSTR_P
        constexpr  XDB::REG_ADDR_TYPE STP_INSTR_P = 0x54;
        constexpr   XDB::REG_MASK_TYPE STP_INSTR_P_ADR = 0x1ff;
        constexpr   int STP_INSTR_P_ADR_OFFSET = 0;
        constexpr   int STP_INSTR_P_ADR_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::JTAG_CSR
        constexpr  XDB::REG_ADDR_TYPE JTAG_CSR = 0x60;
        constexpr   XDB::REG_MASK_TYPE JTAG_CSR_BUSY = 0x80000000;
        constexpr   int JTAG_CSR_BUSY_OFFSET = 31;
        constexpr   int JTAG_CSR_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE JTAG_CSR_SM = 0x7000000;
        constexpr   int JTAG_CSR_SM_OFFSET = 24;
        constexpr   int JTAG_CSR_SM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE JTAG_CSR_RD1_ERR = 0x40000;
        constexpr   int JTAG_CSR_RD1_ERR_OFFSET = 18;
        constexpr   int JTAG_CSR_RD1_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE JTAG_CSR_RD0_ERR = 0x20000;
        constexpr   int JTAG_CSR_RD0_ERR_OFFSET = 17;
        constexpr   int JTAG_CSR_RD0_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE JTAG_CSR_WR_ERR = 0x10000;
        constexpr   int JTAG_CSR_WR_ERR_OFFSET = 16;
        constexpr   int JTAG_CSR_WR_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE JTAG_CSR_GLBL_WE = 0x200;
        constexpr   int JTAG_CSR_GLBL_WE_OFFSET = 9;
        constexpr   int JTAG_CSR_GLBL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE JTAG_CSR_GLBL_OE1 = 0x100;
        constexpr   int JTAG_CSR_GLBL_OE1_OFFSET = 8;
        constexpr   int JTAG_CSR_GLBL_OE1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE JTAG_CSR_GLBL_OE0 = 0x80;
        constexpr   int JTAG_CSR_GLBL_OE0_OFFSET = 7;
        constexpr   int JTAG_CSR_GLBL_OE0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE JTAG_CSR_PORT_WE = 0x40;
        constexpr   int JTAG_CSR_PORT_WE_OFFSET = 6;
        constexpr   int JTAG_CSR_PORT_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE JTAG_CSR_PORT1_EN = 0x20;
        constexpr   int JTAG_CSR_PORT1_EN_OFFSET = 5;
        constexpr   int JTAG_CSR_PORT1_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE JTAG_CSR_PORT0_EN = 0x10;
        constexpr   int JTAG_CSR_PORT0_EN_OFFSET = 4;
        constexpr   int JTAG_CSR_PORT0_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE JTAG_CSR_SPEED_WE = 0x4;
        constexpr   int JTAG_CSR_SPEED_WE_OFFSET = 2;
        constexpr   int JTAG_CSR_SPEED_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE JTAG_CSR_SPEED = 0x3;
        constexpr   int JTAG_CSR_SPEED_OFFSET = 0;
        constexpr   int JTAG_CSR_SPEED_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::JTAG_WR
        constexpr  XDB::REG_ADDR_TYPE JTAG_WR = 0x64;
        constexpr   XDB::REG_MASK_TYPE JTAG_WR_SHFT_CNT = 0x70000;
        constexpr   int JTAG_WR_SHFT_CNT_OFFSET = 16;
        constexpr   int JTAG_WR_SHFT_CNT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE JTAG_WR_TMS = 0xff00;
        constexpr   int JTAG_WR_TMS_OFFSET = 8;
        constexpr   int JTAG_WR_TMS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE JTAG_WR_TDI = 0xff;
        constexpr   int JTAG_WR_TDI_OFFSET = 0;
        constexpr   int JTAG_WR_TDI_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::JTAG_RD0
        constexpr  XDB::REG_ADDR_TYPE JTAG_RD0 = 0x68;
        constexpr   XDB::REG_MASK_TYPE JTAG_RD0_DAT = 0xffffffff;
        constexpr   int JTAG_RD0_DAT_OFFSET = 0;
        constexpr   int JTAG_RD0_DAT_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::JTAG_RD1
        constexpr  XDB::REG_ADDR_TYPE JTAG_RD1 = 0x6c;
        constexpr   XDB::REG_MASK_TYPE JTAG_RD1_DAT = 0xffffffff;
        constexpr   int JTAG_RD1_DAT_OFFSET = 0;
        constexpr   int JTAG_RD1_DAT_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::EVDSQ
        constexpr  XDB::REG_ADDR_TYPE EVDSQ = 0xd0;
        constexpr   XDB::REG_MASK_TYPE EVDSQ_PTR_WE = 0x8000;
        constexpr   int EVDSQ_PTR_WE_OFFSET = 15;
        constexpr   int EVDSQ_PTR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVDSQ_PTR = 0x6000;
        constexpr   int EVDSQ_PTR_OFFSET = 13;
        constexpr   int EVDSQ_PTR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVDSQ_OPC_WE = 0x1000;
        constexpr   int EVDSQ_OPC_WE_OFFSET = 12;
        constexpr   int EVDSQ_OPC_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVDSQ_OPC = 0xf00;
        constexpr   int EVDSQ_OPC_OFFSET = 8;
        constexpr   int EVDSQ_OPC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVDSQ_EV = 0xff;
        constexpr   int EVDSQ_EV_OFFSET = 0;
        constexpr   int EVDSQ_EV_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::EVMAP
        constexpr  XDB::REG_ADDR_TYPE EVMAP = 0xd4;
        constexpr   XDB::REG_MASK_TYPE EVMAP_PTR_WE = 0x10000000;
        constexpr   int EVMAP_PTR_WE_OFFSET = 28;
        constexpr   int EVMAP_PTR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVMAP_OUT = 0x8000000;
        constexpr   int EVMAP_OUT_OFFSET = 27;
        constexpr   int EVMAP_OUT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVMAP_PTR = 0x7000000;
        constexpr   int EVMAP_PTR_OFFSET = 24;
        constexpr   int EVMAP_PTR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVMAP_OPID_WE = 0x100000;
        constexpr   int EVMAP_OPID_WE_OFFSET = 20;
        constexpr   int EVMAP_OPID_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVMAP_OPID = 0xff000;
        constexpr   int EVMAP_OPID_OFFSET = 12;
        constexpr   int EVMAP_OPID_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVMAP_SHRID = 0x700;
        constexpr   int EVMAP_SHRID_OFFSET = 8;
        constexpr   int EVMAP_SHRID_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVMAP_EV_WE = 0x8;
        constexpr   int EVMAP_EV_WE_OFFSET = 3;
        constexpr   int EVMAP_EV_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVMAP_EV = 0x7;
        constexpr   int EVMAP_EV_OFFSET = 0;
        constexpr   int EVMAP_EV_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::EVGEN
        constexpr  XDB::REG_ADDR_TYPE EVGEN = 0xd8;
        constexpr   XDB::REG_MASK_TYPE EVGEN_FRM_WE = 0x2000000;
        constexpr   int EVGEN_FRM_WE_OFFSET = 25;
        constexpr   XDB::REG_MASK_TYPE EVGEN_FRM = 0x1000000;
        constexpr   int EVGEN_FRM_OFFSET = 24;
        constexpr   int EVGEN_FRM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVGEN_DONE_WE = 0x800000;
        constexpr   int EVGEN_DONE_WE_OFFSET = 23;
        constexpr   int EVGEN_DONE_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVGEN_DONE = 0x300000;
        constexpr   int EVGEN_DONE_OFFSET = 20;
        constexpr   int EVGEN_DONE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVGEN_EV_WE = 0x10000;
        constexpr   int EVGEN_EV_WE_OFFSET = 16;
        constexpr   int EVGEN_EV_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVGEN_LEV = 0xff00;
        constexpr   int EVGEN_LEV_OFFSET = 8;
        constexpr   int EVGEN_LEV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVGEN_EV = 0xff;
        constexpr   int EVGEN_EV_OFFSET = 0;
        constexpr   int EVGEN_EV_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::EVTRG_DLY
        constexpr  XDB::REG_ADDR_TYPE EVTRG_DLY = 0xdc;
        constexpr   XDB::REG_MASK_TYPE EVTRG_DLY_ENEVA_WE = 0x80;
        constexpr   int EVTRG_DLY_ENEVA_WE_OFFSET = 7;
        constexpr   XDB::REG_MASK_TYPE EVTRG_DLY_ENEVA = 0x40;
        constexpr   int EVTRG_DLY_ENEVA_OFFSET = 6;
        constexpr   int EVTRG_DLY_ENEVA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVTRG_DLY_SCDLY_WE = 0x20;
        constexpr   int EVTRG_DLY_SCDLY_WE_OFFSET = 5;
        constexpr   XDB::REG_MASK_TYPE EVTRG_DLY_SCDLY = 0x1f;
        constexpr   int EVTRG_DLY_SCDLY_OFFSET = 0;
        constexpr   int EVTRG_DLY_SCDLY_RESET = 0x0;
      // End Module CPI_SegIF_Page0
      // Begin Module CPI_SegRemote_Page0
        // Definitions for CPI_SegRemote_Page0::EVRGEN
        constexpr  XDB::REG_ADDR_TYPE EVRGEN = 0xe0;
        constexpr   XDB::REG_MASK_TYPE EVRGEN_FLDBG = 0x1000000;
        constexpr   int EVRGEN_FLDBG_OFFSET = 24;
        constexpr   XDB::REG_MASK_TYPE EVRGEN_DONE_WE = 0x800000;
        constexpr   int EVRGEN_DONE_WE_OFFSET = 23;
        constexpr   int EVRGEN_DONE_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVRGEN_DONE = 0x300000;
        constexpr   int EVRGEN_DONE_OFFSET = 20;
        constexpr   int EVRGEN_DONE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVRGEN_EV_WE = 0x10000;
        constexpr   int EVRGEN_EV_WE_OFFSET = 16;
        constexpr   int EVRGEN_EV_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVRGEN_LEV = 0xff00;
        constexpr   int EVRGEN_LEV_OFFSET = 8;
        constexpr   int EVRGEN_LEV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVRGEN_EV = 0xff;
        constexpr   int EVRGEN_EV_OFFSET = 0;
        constexpr   int EVRGEN_EV_RESET = 0x0;
        // Definitions for CPI_SegRemote_Page0::EVRDBG
        constexpr  XDB::REG_ADDR_TYPE EVRDBG = 0xe4;
        constexpr   XDB::REG_MASK_TYPE EVRDBG_ALGN_EN = 0x80000000;
        constexpr   int EVRDBG_ALGN_EN_OFFSET = 31;
        constexpr   int EVRDBG_ALGN_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVRDBG_FRC_WE = 0x40000000;
        constexpr   int EVRDBG_FRC_WE_OFFSET = 30;
        constexpr   XDB::REG_MASK_TYPE EVRDBG_FRC = 0x20000000;
        constexpr   int EVRDBG_FRC_OFFSET = 29;
        constexpr   int EVRDBG_FRC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVRDBG_XDAT = 0x1f800000;
        constexpr   int EVRDBG_XDAT_OFFSET = 23;
        constexpr   XDB::REG_MASK_TYPE EVRDBG_FAIL = 0x300000;
        constexpr   int EVRDBG_FAIL_OFFSET = 20;
        constexpr   int EVRDBG_FAIL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVRDBG_OPC = 0xf0000;
        constexpr   int EVRDBG_OPC_OFFSET = 16;
        constexpr   int EVRDBG_OPC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVRDBG_OPR = 0xff00;
        constexpr   int EVRDBG_OPR_OFFSET = 8;
        constexpr   int EVRDBG_OPR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVRDBG_EV = 0xff;
        constexpr   int EVRDBG_EV_OFFSET = 0;
        constexpr   int EVRDBG_EV_RESET = 0x0;
        // Definitions for CPI_SegRemote_Page0::SBUS_LFSR
        constexpr  XDB::REG_ADDR_TYPE SBUS_LFSR = 0xe8;
        constexpr   XDB::REG_MASK_TYPE SBUS_LFSR_SEED = 0xffffffff;
        constexpr   int SBUS_LFSR_SEED_OFFSET = 0;
        constexpr   int SBUS_LFSR_SEED_RESET = 0x0;
        // Definitions for CPI_SegRemote_Page0::SBUS_LFSRU
        constexpr  XDB::REG_ADDR_TYPE SBUS_LFSRU = 0xec;
        constexpr   XDB::REG_MASK_TYPE SBUS_LFSRU_SEED = 0xffffffff;
        constexpr   int SBUS_LFSRU_SEED_OFFSET = 0;
        constexpr   int SBUS_LFSRU_SEED_RESET = 0x0;
        // Definitions for CPI_SegRemote_Page0::RSRC_MSK
        constexpr  XDB::REG_ADDR_TYPE RSRC_MSK = 0xf0;
        constexpr   XDB::REG_MASK_TYPE RSRC_MSK_DATA = 0xffffffff;
        constexpr   int RSRC_MSK_DATA_OFFSET = 0;
        constexpr   int RSRC_MSK_DATA_RESET = 0x0;
        // Definitions for CPI_SegRemote_Page0::RSRC_MSK_P
        constexpr  XDB::REG_ADDR_TYPE RSRC_MSK_P = 0xf4;
        constexpr   XDB::REG_MASK_TYPE RSRC_MSK_P_RM_EXT = 0x7000000;
        constexpr   int RSRC_MSK_P_RM_EXT_OFFSET = 24;
        constexpr   int RSRC_MSK_P_RM_EXT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSRC_MSK_P_RM_WR = 0x800000;
        constexpr   int RSRC_MSK_P_RM_WR_OFFSET = 23;
        constexpr   int RSRC_MSK_P_RM_WR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSRC_MSK_P_RM_RD = 0x400000;
        constexpr   int RSRC_MSK_P_RM_RD_OFFSET = 22;
        constexpr   int RSRC_MSK_P_RM_RD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSRC_MSK_P_SBUS_LFSR_SPD_WE = 0x200000;
        constexpr   int RSRC_MSK_P_SBUS_LFSR_SPD_WE_OFFSET = 21;
        constexpr   XDB::REG_MASK_TYPE RSRC_MSK_P_SBUS_LFSR_SPD = 0x180000;
        constexpr   int RSRC_MSK_P_SBUS_LFSR_SPD_OFFSET = 19;
        constexpr   int RSRC_MSK_P_SBUS_LFSR_SPD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSRC_MSK_P_SBUS_LFSR_ERR = 0x40000;
        constexpr   int RSRC_MSK_P_SBUS_LFSR_ERR_OFFSET = 18;
        constexpr   int RSRC_MSK_P_SBUS_LFSR_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSRC_MSK_P_MAXR = 0x3ff00;
        constexpr   int RSRC_MSK_P_MAXR_OFFSET = 8;
        constexpr   int RSRC_MSK_P_MAXR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSRC_MSK_P_CLR = 0x80;
        constexpr   int RSRC_MSK_P_CLR_OFFSET = 7;
        constexpr   int RSRC_MSK_P_CLR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSRC_MSK_P_ADR_WE = 0x40;
        constexpr   int RSRC_MSK_P_ADR_WE_OFFSET = 6;
        constexpr   int RSRC_MSK_P_ADR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSRC_MSK_P_ADR = 0x3f;
        constexpr   int RSRC_MSK_P_ADR_OFFSET = 0;
        constexpr   int RSRC_MSK_P_ADR_RESET = 0x0;
        // Definitions for CPI_SegRemote_Page0::FPGA_DIAG
        constexpr  XDB::REG_ADDR_TYPE FPGA_DIAG = 0xf8;
        constexpr   XDB::REG_MASK_TYPE FPGA_DIAG_B3 = 0xff000000;
        constexpr   int FPGA_DIAG_B3_OFFSET = 24;
        constexpr   int FPGA_DIAG_B3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FPGA_DIAG_B2 = 0xff0000;
        constexpr   int FPGA_DIAG_B2_OFFSET = 16;
        constexpr   int FPGA_DIAG_B2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FPGA_DIAG_B1 = 0xff00;
        constexpr   int FPGA_DIAG_B1_OFFSET = 8;
        constexpr   int FPGA_DIAG_B1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FPGA_DIAG_N1 = 0xf0;
        constexpr   int FPGA_DIAG_N1_OFFSET = 4;
        constexpr   int FPGA_DIAG_N1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FPGA_DIAG_N0 = 0xf;
        constexpr   int FPGA_DIAG_N0_OFFSET = 0;
        constexpr   int FPGA_DIAG_N0_RESET = 0x0;
        // Definitions for CPI_SegRemote_Page0::FPGA_REV
        constexpr  XDB::REG_ADDR_TYPE FPGA_REV = 0xfc;
        constexpr   XDB::REG_MASK_TYPE FPGA_REV_MAJOR = 0xff0000;
        constexpr   int FPGA_REV_MAJOR_OFFSET = 16;
        constexpr   XDB::REG_MASK_TYPE FPGA_REV_MINOR = 0xff00;
        constexpr   int FPGA_REV_MINOR_OFFSET = 8;
        constexpr   XDB::REG_MASK_TYPE FPGA_REV_REV = 0xff;
        constexpr   int FPGA_REV_REV_OFFSET = 0;
      // End Module CPI_SegRemote_Page0
      // Begin Module CPI_SegIF_Serial
        // Definitions for CPI_SegIF_Serial::I2C_CSR
        constexpr  XDB::REG_ADDR_TYPE I2C_CSR = 0x70;
        constexpr   XDB::REG_MASK_TYPE I2C_CSR_BUSY = 0x80000000;
        constexpr   int I2C_CSR_BUSY_OFFSET = 31;
        constexpr   int I2C_CSR_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE I2C_CSR_ACT_IDLE = 0x40000000;
        constexpr   int I2C_CSR_ACT_IDLE_OFFSET = 30;
        constexpr   int I2C_CSR_ACT_IDLE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE I2C_CSR_RSC_BUSY = 0x20000000;
        constexpr   int I2C_CSR_RSC_BUSY_OFFSET = 29;
        constexpr   int I2C_CSR_RSC_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE I2C_CSR_SM = 0xf000000;
        constexpr   int I2C_CSR_SM_OFFSET = 24;
        constexpr   int I2C_CSR_SM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE I2C_CSR_RD_PTR = 0xc00000;
        constexpr   int I2C_CSR_RD_PTR_OFFSET = 22;
        constexpr   int I2C_CSR_RD_PTR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE I2C_CSR_COL_ERR = 0x200000;
        constexpr   int I2C_CSR_COL_ERR_OFFSET = 21;
        constexpr   int I2C_CSR_COL_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE I2C_CSR_NAK_ERR = 0x100000;
        constexpr   int I2C_CSR_NAK_ERR_OFFSET = 20;
        constexpr   int I2C_CSR_NAK_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE I2C_CSR_NSI_ERR = 0x80000;
        constexpr   int I2C_CSR_NSI_ERR_OFFSET = 19;
        constexpr   int I2C_CSR_NSI_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE I2C_CSR_RD_ERR = 0x40000;
        constexpr   int I2C_CSR_RD_ERR_OFFSET = 18;
        constexpr   int I2C_CSR_RD_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE I2C_CSR_WR_ERR = 0x10000;
        constexpr   int I2C_CSR_WR_ERR_OFFSET = 16;
        constexpr   int I2C_CSR_WR_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE I2C_CSR_SDA_DLY_WE = 0x400;
        constexpr   int I2C_CSR_SDA_DLY_WE_OFFSET = 10;
        constexpr   int I2C_CSR_SDA_DLY_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE I2C_CSR_SDA_DLY = 0x300;
        constexpr   int I2C_CSR_SDA_DLY_OFFSET = 8;
        constexpr   int I2C_CSR_SDA_DLY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE I2C_CSR_RST = 0x80;
        constexpr   int I2C_CSR_RST_OFFSET = 7;
        constexpr   int I2C_CSR_RST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE I2C_CSR_PORT_WE = 0x40;
        constexpr   int I2C_CSR_PORT_WE_OFFSET = 6;
        constexpr   int I2C_CSR_PORT_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE I2C_CSR_PORT = 0x30;
        constexpr   int I2C_CSR_PORT_OFFSET = 4;
        constexpr   int I2C_CSR_PORT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE I2C_CSR_SPEED_WE = 0x4;
        constexpr   int I2C_CSR_SPEED_WE_OFFSET = 2;
        constexpr   int I2C_CSR_SPEED_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE I2C_CSR_SPEED = 0x3;
        constexpr   int I2C_CSR_SPEED_OFFSET = 0;
        constexpr   int I2C_CSR_SPEED_RESET = 0x0;
        // Definitions for CPI_SegIF_Serial::I2C_WR
        constexpr  XDB::REG_ADDR_TYPE I2C_WR = 0x74;
        constexpr   XDB::REG_MASK_TYPE I2C_WR_RD_RST = 0x20000000;
        constexpr   int I2C_WR_RD_RST_OFFSET = 29;
        constexpr   int I2C_WR_RD_RST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE I2C_WR_START = 0x10000000;
        constexpr   int I2C_WR_START_OFFSET = 28;
        constexpr   int I2C_WR_START_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE I2C_WR_STOP = 0x8000000;
        constexpr   int I2C_WR_STOP_OFFSET = 27;
        constexpr   int I2C_WR_STOP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE I2C_WR_MODE = 0x4000000;
        constexpr   int I2C_WR_MODE_OFFSET = 26;
        constexpr   int I2C_WR_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE I2C_WR_SHFT_CNT = 0x3000000;
        constexpr   int I2C_WR_SHFT_CNT_OFFSET = 24;
        constexpr   int I2C_WR_SHFT_CNT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE I2C_WR_BYTE2 = 0xff0000;
        constexpr   int I2C_WR_BYTE2_OFFSET = 16;
        constexpr   int I2C_WR_BYTE2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE I2C_WR_BYTE1 = 0xff00;
        constexpr   int I2C_WR_BYTE1_OFFSET = 8;
        constexpr   int I2C_WR_BYTE1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE I2C_WR_BYTE0 = 0xff;
        constexpr   int I2C_WR_BYTE0_OFFSET = 0;
        constexpr   int I2C_WR_BYTE0_RESET = 0x0;
        // Definitions for CPI_SegIF_Serial::I2C_RD
        constexpr  XDB::REG_ADDR_TYPE I2C_RD = 0x78;
        constexpr   XDB::REG_MASK_TYPE I2C_RD_DAT = 0xffffffff;
        constexpr   int I2C_RD_DAT_OFFSET = 0;
        constexpr   int I2C_RD_DAT_RESET = 0x0;
        // Definitions for CPI_SegIF_Serial::GPIO
        constexpr  XDB::REG_ADDR_TYPE GPIO = 0x7c;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO8_RDAT = 0x80000000;
        constexpr   int GPIO_GPIO8_RDAT_OFFSET = 31;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO8_WE = 0x40000000;
        constexpr   int GPIO_GPIO8_WE_OFFSET = 30;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO8_RX = 0x20000000;
        constexpr   int GPIO_GPIO8_RX_OFFSET = 29;
        constexpr   int GPIO_GPIO8_RX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO8_WDAT = 0x10000000;
        constexpr   int GPIO_GPIO8_WDAT_OFFSET = 28;
        constexpr   int GPIO_GPIO8_WDAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO7_RDAT = 0x8000000;
        constexpr   int GPIO_GPIO7_RDAT_OFFSET = 27;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO7_WE = 0x4000000;
        constexpr   int GPIO_GPIO7_WE_OFFSET = 26;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO7_RX = 0x2000000;
        constexpr   int GPIO_GPIO7_RX_OFFSET = 25;
        constexpr   int GPIO_GPIO7_RX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO7_WDAT = 0x1000000;
        constexpr   int GPIO_GPIO7_WDAT_OFFSET = 24;
        constexpr   int GPIO_GPIO7_WDAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO6_RDAT = 0x800000;
        constexpr   int GPIO_GPIO6_RDAT_OFFSET = 23;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO6_WE = 0x400000;
        constexpr   int GPIO_GPIO6_WE_OFFSET = 22;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO6_RX = 0x200000;
        constexpr   int GPIO_GPIO6_RX_OFFSET = 21;
        constexpr   int GPIO_GPIO6_RX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO6_WDAT = 0x100000;
        constexpr   int GPIO_GPIO6_WDAT_OFFSET = 20;
        constexpr   int GPIO_GPIO6_WDAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO5_RDAT = 0x80000;
        constexpr   int GPIO_GPIO5_RDAT_OFFSET = 19;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO5_WE = 0x40000;
        constexpr   int GPIO_GPIO5_WE_OFFSET = 18;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO5_RX = 0x20000;
        constexpr   int GPIO_GPIO5_RX_OFFSET = 17;
        constexpr   int GPIO_GPIO5_RX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO5_WDAT = 0x10000;
        constexpr   int GPIO_GPIO5_WDAT_OFFSET = 16;
        constexpr   int GPIO_GPIO5_WDAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO4_RDAT = 0x8000;
        constexpr   int GPIO_GPIO4_RDAT_OFFSET = 15;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO4_WE = 0x4000;
        constexpr   int GPIO_GPIO4_WE_OFFSET = 14;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO4_RX = 0x2000;
        constexpr   int GPIO_GPIO4_RX_OFFSET = 13;
        constexpr   int GPIO_GPIO4_RX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO4_WDAT = 0x1000;
        constexpr   int GPIO_GPIO4_WDAT_OFFSET = 12;
        constexpr   int GPIO_GPIO4_WDAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO3_RDAT = 0x800;
        constexpr   int GPIO_GPIO3_RDAT_OFFSET = 11;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO3_WE = 0x400;
        constexpr   int GPIO_GPIO3_WE_OFFSET = 10;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO3_RX = 0x200;
        constexpr   int GPIO_GPIO3_RX_OFFSET = 9;
        constexpr   int GPIO_GPIO3_RX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO3_WDAT = 0x100;
        constexpr   int GPIO_GPIO3_WDAT_OFFSET = 8;
        constexpr   int GPIO_GPIO3_WDAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO2_RDAT = 0x80;
        constexpr   int GPIO_GPIO2_RDAT_OFFSET = 7;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO2_WE = 0x40;
        constexpr   int GPIO_GPIO2_WE_OFFSET = 6;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO2_RX = 0x20;
        constexpr   int GPIO_GPIO2_RX_OFFSET = 5;
        constexpr   int GPIO_GPIO2_RX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO2_WDAT = 0x10;
        constexpr   int GPIO_GPIO2_WDAT_OFFSET = 4;
        constexpr   int GPIO_GPIO2_WDAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO1_RDAT = 0x8;
        constexpr   int GPIO_GPIO1_RDAT_OFFSET = 3;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO1_WE = 0x4;
        constexpr   int GPIO_GPIO1_WE_OFFSET = 2;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO1_RX = 0x2;
        constexpr   int GPIO_GPIO1_RX_OFFSET = 1;
        constexpr   int GPIO_GPIO1_RX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO1_WDAT = 0x1;
        constexpr   int GPIO_GPIO1_WDAT_OFFSET = 0;
        constexpr   int GPIO_GPIO1_WDAT_RESET = 0x0;
        // Definitions for CPI_SegIF_Serial::SPI_CSR
        constexpr  XDB::REG_ADDR_TYPE SPI_CSR = 0x80;
        constexpr   XDB::REG_MASK_TYPE SPI_CSR_BUSY = 0x80000000;
        constexpr   int SPI_CSR_BUSY_OFFSET = 31;
        constexpr   int SPI_CSR_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_CSR_SM = 0x7000000;
        constexpr   int SPI_CSR_SM_OFFSET = 24;
        constexpr   int SPI_CSR_SM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_CSR_RD_PTR = 0xc00000;
        constexpr   int SPI_CSR_RD_PTR_OFFSET = 22;
        constexpr   int SPI_CSR_RD_PTR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_CSR_RD_ERR = 0x20000;
        constexpr   int SPI_CSR_RD_ERR_OFFSET = 17;
        constexpr   int SPI_CSR_RD_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_CSR_WR_ERR = 0x10000;
        constexpr   int SPI_CSR_WR_ERR_OFFSET = 16;
        constexpr   int SPI_CSR_WR_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_CSR_SFL_WE = 0x8000;
        constexpr   int SPI_CSR_SFL_WE_OFFSET = 15;
        constexpr   int SPI_CSR_SFL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_CSR_SFL_SEL = 0x4000;
        constexpr   int SPI_CSR_SFL_SEL_OFFSET = 14;
        constexpr   int SPI_CSR_SFL_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_CSR_MODE_WE = 0x800;
        constexpr   int SPI_CSR_MODE_WE_OFFSET = 11;
        constexpr   int SPI_CSR_MODE_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_CSR_MODE = 0x600;
        constexpr   int SPI_CSR_MODE_OFFSET = 9;
        constexpr   int SPI_CSR_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_CSR_GLBL_WE = 0x100;
        constexpr   int SPI_CSR_GLBL_WE_OFFSET = 8;
        constexpr   int SPI_CSR_GLBL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_CSR_GLBL_OE = 0x80;
        constexpr   int SPI_CSR_GLBL_OE_OFFSET = 7;
        constexpr   int SPI_CSR_GLBL_OE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_CSR_PORT_WE = 0x40;
        constexpr   int SPI_CSR_PORT_WE_OFFSET = 6;
        constexpr   int SPI_CSR_PORT_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_CSR_PORT = 0x30;
        constexpr   int SPI_CSR_PORT_OFFSET = 4;
        constexpr   int SPI_CSR_PORT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_CSR_HALF_SPEED = 0x8;
        constexpr   int SPI_CSR_HALF_SPEED_OFFSET = 3;
        constexpr   int SPI_CSR_HALF_SPEED_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_CSR_SPEED_WE = 0x4;
        constexpr   int SPI_CSR_SPEED_WE_OFFSET = 2;
        constexpr   int SPI_CSR_SPEED_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_CSR_SPEED = 0x3;
        constexpr   int SPI_CSR_SPEED_OFFSET = 0;
        constexpr   int SPI_CSR_SPEED_RESET = 0x0;
        // Definitions for CPI_SegIF_Serial::SPI_WR
        constexpr  XDB::REG_ADDR_TYPE SPI_WR = 0x84;
        constexpr   XDB::REG_MASK_TYPE SPI_WR_RD_RST = 0x8000000;
        constexpr   int SPI_WR_RD_RST_OFFSET = 27;
        constexpr   int SPI_WR_RD_RST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_WR_CS = 0x4000000;
        constexpr   int SPI_WR_CS_OFFSET = 26;
        constexpr   int SPI_WR_CS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_WR_SHFT_CNT = 0x3000000;
        constexpr   int SPI_WR_SHFT_CNT_OFFSET = 24;
        constexpr   int SPI_WR_SHFT_CNT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_WR_BYTE2 = 0xff0000;
        constexpr   int SPI_WR_BYTE2_OFFSET = 16;
        constexpr   int SPI_WR_BYTE2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_WR_BYTE1 = 0xff00;
        constexpr   int SPI_WR_BYTE1_OFFSET = 8;
        constexpr   int SPI_WR_BYTE1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_WR_BYTE0 = 0xff;
        constexpr   int SPI_WR_BYTE0_OFFSET = 0;
        constexpr   int SPI_WR_BYTE0_RESET = 0x0;
        // Definitions for CPI_SegIF_Serial::SPI_RD
        constexpr  XDB::REG_ADDR_TYPE SPI_RD = 0x8c;
        constexpr   XDB::REG_MASK_TYPE SPI_RD_DAT = 0xffffffff;
        constexpr   int SPI_RD_DAT_OFFSET = 0;
        constexpr   int SPI_RD_DAT_RESET = 0x0;
        // Definitions for CPI_SegIF_Serial::SPI_RD_DMA
        constexpr  XDB::REG_ADDR_TYPE SPI_RD_DMA = 0x88;
        constexpr   XDB::REG_MASK_TYPE SPI_RD_DMA_DAT = 0xffffffff;
        constexpr   int SPI_RD_DMA_DAT_OFFSET = 0;
        // End Module CPI_SegIF_Serial
#ifdef INSTALL_REGTABLE
        void installRegTable(XDB::RegisterTable *tbl) {
            XDB::RegisterTable &myRegs = tbl->addLevel("CPIN");
            // Module CPI_SegIF_Page0
            myRegs.add(new XDB::RegisterInfo("DMA_CPUL", DMA_CPUL, 0, 0xfffffffc));
            myRegs.add(new XDB::RegisterInfo("DMA_CPUU", DMA_CPUU, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("DMA_CSR", DMA_CSR, 0, 0x3e33ff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(DMA_CSR_MRX_ERR), static_cast<unsigned int>(DMA_CSR_MRX_ERR),
                           "RC", static_cast<unsigned int>(DMA_CSR_RDR_ERR), static_cast<unsigned int>(DMA_CSR_RDR_ERR),
                           "RC", static_cast<unsigned int>(DMA_CSR_SPF_ERR), static_cast<unsigned int>(DMA_CSR_SPF_ERR),
                           "RC", static_cast<unsigned int>(DMA_CSR_CPL_ERR), static_cast<unsigned int>(DMA_CSR_CPL_ERR),
                           "RC", static_cast<unsigned int>(DMA_CSR_SEQ_ERR), static_cast<unsigned int>(DMA_CSR_SEQ_ERR),
                           "WE", static_cast<unsigned int>(DMA_CSR_EN_WE), static_cast<unsigned int>(DMA_CSR_EN),
                           "WE", static_cast<unsigned int>(DMA_CSR_SZ_WE), static_cast<unsigned int>(DMA_CSR_SZ), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DSQ_BASE", DSQ_BASE, 0, 0x7fffffe),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(DSQ_BASE_BNK_WE), static_cast<unsigned int>(DSQ_BASE_BNK),
                           "WE", static_cast<unsigned int>(DSQ_BASE_OFST_WE), static_cast<unsigned int>(DSQ_BASE_OFST), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DSQ_CTL", DSQ_CTL, 0, 0x1f3fffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DSQ_CTL_FL_MF), static_cast<unsigned int>(DSQ_CTL_FL_MF),
                           "WE", static_cast<unsigned int>(DSQ_CTL_DMAEN_WE), static_cast<unsigned int>(DSQ_CTL_DMAEN),
                           "WE", static_cast<unsigned int>(DSQ_CTL_EN_WE), static_cast<unsigned int>(DSQ_CTL_EN),
                           "WE", static_cast<unsigned int>(DSQ_CTL_OFST_WE), static_cast<unsigned int>(DSQ_CTL_OFST), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DSQ_MCTR", DSQ_MCTR, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("DSQ_MEM", DSQ_MEM, 0, 0xffffffff),
                       new XDB::MemHydrant(32768,DSQ_MEM_P,DSQ_MEM_P_ADR));
            myRegs.add(new XDB::RegisterInfo("DSQ_MEM_P", DSQ_MEM_P, 0, 0x1ffffff));
            myRegs.add(new XDB::RegisterInfo("DSQ_MFIFO", DSQ_MFIFO, 0, 0xffffffff),
                       new XDB::MemHydrant(256,DSQ_MFIFO_P,DSQ_MFIFO_P_ADR));
            myRegs.add(new XDB::RegisterInfo("DSQ_MFIFO_P", DSQ_MFIFO_P, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("DSQ_STAT", DSQ_STAT, 0, 0x7f0000e),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(DSQ_STAT_MF_UF), static_cast<unsigned int>(DSQ_STAT_MF_UF),
                           "RC", static_cast<unsigned int>(DSQ_STAT_P0RD_ER), static_cast<unsigned int>(DSQ_STAT_P0RD_ER),
                           "RC", static_cast<unsigned int>(DSQ_STAT_P0WR_ER), static_cast<unsigned int>(DSQ_STAT_P0WR_ER),
                           "RC", static_cast<unsigned int>(DSQ_STAT_LEF3), static_cast<unsigned int>(DSQ_STAT_LEF3),
                           "RC", static_cast<unsigned int>(DSQ_STAT_LEF2), static_cast<unsigned int>(DSQ_STAT_LEF2),
                           "RC", static_cast<unsigned int>(DSQ_STAT_LEF1), static_cast<unsigned int>(DSQ_STAT_LEF1),
                           "RC", static_cast<unsigned int>(DSQ_STAT_LEF0), static_cast<unsigned int>(DSQ_STAT_LEF0),
                           "RC", static_cast<unsigned int>(DSQ_STAT_SQ_ERR), static_cast<unsigned int>(DSQ_STAT_SQ_ERR),
                           "RC", static_cast<unsigned int>(DSQ_STAT_MF_OF), static_cast<unsigned int>(DSQ_STAT_MF_OF),
                           "RC", static_cast<unsigned int>(DSQ_STAT_MFC_OF), static_cast<unsigned int>(DSQ_STAT_MFC_OF), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("EVDSQ", EVDSQ, 0, 0xffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(EVDSQ_PTR_WE), static_cast<unsigned int>(EVDSQ_PTR),
                           "WE", static_cast<unsigned int>(EVDSQ_OPC_WE), static_cast<unsigned int>(0xfff), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("EVGEN", EVGEN, 0, 0x3b1ffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(EVGEN_FRM_WE), static_cast<unsigned int>(EVGEN_FRM),
                           "WE", static_cast<unsigned int>(EVGEN_DONE_WE), static_cast<unsigned int>(EVGEN_DONE),
                           "WE", static_cast<unsigned int>(EVGEN_EV_WE), static_cast<unsigned int>(0xffff), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("EVMAP", EVMAP, 0, 0x1f1ff70f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(EVMAP_PTR_WE), static_cast<unsigned int>(0x18000000),
                           "WE", static_cast<unsigned int>(EVMAP_OPID_WE), static_cast<unsigned int>(0x0),
                           "WE", static_cast<unsigned int>(EVMAP_EV_WE), static_cast<unsigned int>(EVMAP_EV), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("EVTRG_DLY", EVTRG_DLY, 0, 0xff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(EVTRG_DLY_ENEVA_WE), static_cast<unsigned int>(EVTRG_DLY_ENEVA),
                           "WE", static_cast<unsigned int>(EVTRG_DLY_SCDLY_WE), static_cast<unsigned int>(EVTRG_DLY_SCDLY), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("JTAG_CSR", JTAG_CSR, 0, 0x703f7),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(JTAG_CSR_RD1_ERR), static_cast<unsigned int>(JTAG_CSR_RD1_ERR),
                           "RC", static_cast<unsigned int>(JTAG_CSR_RD0_ERR), static_cast<unsigned int>(JTAG_CSR_RD0_ERR),
                           "RC", static_cast<unsigned int>(JTAG_CSR_WR_ERR), static_cast<unsigned int>(JTAG_CSR_WR_ERR),
                           "WE", static_cast<unsigned int>(JTAG_CSR_GLBL_WE), static_cast<unsigned int>(0x180),
                           "WE", static_cast<unsigned int>(JTAG_CSR_PORT_WE), static_cast<unsigned int>(0x30),
                           "WE", static_cast<unsigned int>(JTAG_CSR_SPEED_WE), static_cast<unsigned int>(JTAG_CSR_SPEED), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("JTAG_RD0", JTAG_RD0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("JTAG_RD1", JTAG_RD1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("JTAG_WR", JTAG_WR, 0, 0x7ffff));
            myRegs.add(new XDB::RegisterInfo("SBUS_CTL", SBUS_CTL, 0, 0x800ff4ff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(SBUS_CTL_RST), static_cast<unsigned int>(SBUS_CTL_RST),
                           "WE", static_cast<unsigned int>(SBUS_CTL_REFRATE_WE), static_cast<unsigned int>(SBUS_CTL_REFRATE),
                           "WE", static_cast<unsigned int>(SBUS_CTL_ST_DSQ_WE), static_cast<unsigned int>(SBUS_CTL_ST_DSQ),
                           "WE", static_cast<unsigned int>(SBUS_CTL_ST_STP_WE), static_cast<unsigned int>(SBUS_CTL_ST_STP),
                           "WE", static_cast<unsigned int>(SBUS_CTL_EEVL_WE), static_cast<unsigned int>(SBUS_CTL_EEVL),
                           "WE", static_cast<unsigned int>(SBUS_CTL_TMO_WE), static_cast<unsigned int>(SBUS_CTL_TMO), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SBUS_STAT", SBUS_STAT, 0, 0x4f),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(SBUS_STAT_RD_TO), static_cast<unsigned int>(SBUS_STAT_RD_TO),
                           "RC", static_cast<unsigned int>(SBUS_STAT_P0_TO), static_cast<unsigned int>(SBUS_STAT_P0_TO),
                           "RC", static_cast<unsigned int>(SBUS_STAT_SB_TO), static_cast<unsigned int>(SBUS_STAT_SB_TO),
                           "RC", static_cast<unsigned int>(SBUS_STAT_LFSR_ERR), static_cast<unsigned int>(SBUS_STAT_LFSR_ERR),
                           "RC", static_cast<unsigned int>(SBUS_STAT_SB_OFF), static_cast<unsigned int>(SBUS_STAT_SB_OFF), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SEG_DIAG", SEG_DIAG, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("SEG_LFSR", SEG_LFSR, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("SEG_LFSRU", SEG_LFSRU, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("SEG_STATL", SEG_STATL, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SEG_STATU", SEG_STATU, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("STP_CSR", STP_CSR, 0, 0x7dff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(STP_CSR_RD_ERR), static_cast<unsigned int>(STP_CSR_RD_ERR),
                           "RC", static_cast<unsigned int>(STP_CSR_P0_ERR), static_cast<unsigned int>(STP_CSR_P0_ERR),
                           "RC", static_cast<unsigned int>(STP_CSR_SQ_ERR), static_cast<unsigned int>(STP_CSR_SQ_ERR),
                           "WE", static_cast<unsigned int>(STP_CSR_EN_WE), static_cast<unsigned int>(STP_CSR_EN),
                           "WE", static_cast<unsigned int>(STP_CSR_TSZ_WE), static_cast<unsigned int>(STP_CSR_TSZ), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("STP_INSTR", STP_INSTR, 0, 0xffffffff),
                       new XDB::MemHydrant(512,STP_INSTR_P,STP_INSTR_P_ADR));
            myRegs.add(new XDB::RegisterInfo("STP_INSTR_P", STP_INSTR_P, 0, 0x1ff));
            myRegs.add(new XDB::RegisterInfo("TAGDELAY", TAGDELAY, 0, 0xffffffff));
            // Module CPI_SegRemote_Page0
            myRegs.add(new XDB::RegisterInfo("EVRDBG", EVRDBG, 0, 0xff800000),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(EVRDBG_ALGN_EN), static_cast<unsigned int>(EVRDBG_ALGN_EN),
                           "WE", static_cast<unsigned int>(EVRDBG_FRC_WE), static_cast<unsigned int>(0x3f800000), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("EVRGEN", EVRGEN, 0, 0x1b1ffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(EVRGEN_FLDBG), static_cast<unsigned int>(EVRGEN_FLDBG),
                           "WE", static_cast<unsigned int>(EVRGEN_DONE_WE), static_cast<unsigned int>(EVRGEN_DONE),
                           "WE", static_cast<unsigned int>(EVRGEN_EV_WE), static_cast<unsigned int>(0xffff), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("FPGA_DIAG", FPGA_DIAG, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("FPGA_REV", FPGA_REV, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("RSRC_MSK", RSRC_MSK, 0, 0xffffffff),
                       new XDB::MemHydrant(8,RSRC_MSK_P,RSRC_MSK_P_ADR));
            myRegs.add(new XDB::RegisterInfo("RSRC_MSK_P", RSRC_MSK_P, 0, 0x7fc00ff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(RSRC_MSK_P_RM_WR), static_cast<unsigned int>(RSRC_MSK_P_RM_WR),
                           "W", static_cast<unsigned int>(RSRC_MSK_P_RM_RD), static_cast<unsigned int>(RSRC_MSK_P_RM_RD),
                           "WE", static_cast<unsigned int>(RSRC_MSK_P_SBUS_LFSR_SPD_WE), static_cast<unsigned int>(0x180000),
                           "RC", static_cast<unsigned int>(RSRC_MSK_P_SBUS_LFSR_ERR), static_cast<unsigned int>(RSRC_MSK_P_SBUS_LFSR_ERR),
                           "W", static_cast<unsigned int>(RSRC_MSK_P_CLR), static_cast<unsigned int>(RSRC_MSK_P_CLR),
                           "WE", static_cast<unsigned int>(RSRC_MSK_P_ADR_WE), static_cast<unsigned int>(RSRC_MSK_P_ADR), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SBUS_LFSR", SBUS_LFSR, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("SBUS_LFSRU", SBUS_LFSRU, 0, 0xffffffff));
            // Module CPI_SegIF_Serial
            myRegs.add(new XDB::RegisterInfo("GPIO", GPIO, 0, 0x77777777),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(GPIO_GPIO8_WE), static_cast<unsigned int>(0x30000000),
                           "WE", static_cast<unsigned int>(GPIO_GPIO7_WE), static_cast<unsigned int>(0x3000000),
                           "WE", static_cast<unsigned int>(GPIO_GPIO6_WE), static_cast<unsigned int>(0x300000),
                           "WE", static_cast<unsigned int>(GPIO_GPIO5_WE), static_cast<unsigned int>(0x30000),
                           "WE", static_cast<unsigned int>(GPIO_GPIO4_WE), static_cast<unsigned int>(0x3000),
                           "WE", static_cast<unsigned int>(GPIO_GPIO3_WE), static_cast<unsigned int>(0x300),
                           "WE", static_cast<unsigned int>(GPIO_GPIO2_WE), static_cast<unsigned int>(0x30),
                           "WE", static_cast<unsigned int>(GPIO_GPIO1_WE), static_cast<unsigned int>(0x3), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("I2C_CSR", I2C_CSR, 0, 0x3d07f7),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(I2C_CSR_COL_ERR), static_cast<unsigned int>(I2C_CSR_COL_ERR),
                           "RC", static_cast<unsigned int>(I2C_CSR_NAK_ERR), static_cast<unsigned int>(I2C_CSR_NAK_ERR),
                           "RC", static_cast<unsigned int>(I2C_CSR_NSI_ERR), static_cast<unsigned int>(I2C_CSR_NSI_ERR),
                           "RC", static_cast<unsigned int>(I2C_CSR_RD_ERR), static_cast<unsigned int>(I2C_CSR_RD_ERR),
                           "RC", static_cast<unsigned int>(I2C_CSR_WR_ERR), static_cast<unsigned int>(I2C_CSR_WR_ERR),
                           "WE", static_cast<unsigned int>(I2C_CSR_SDA_DLY_WE), static_cast<unsigned int>(I2C_CSR_SDA_DLY),
                           "W", static_cast<unsigned int>(I2C_CSR_RST), static_cast<unsigned int>(I2C_CSR_RST),
                           "WE", static_cast<unsigned int>(I2C_CSR_PORT_WE), static_cast<unsigned int>(I2C_CSR_PORT),
                           "WE", static_cast<unsigned int>(I2C_CSR_SPEED_WE), static_cast<unsigned int>(I2C_CSR_SPEED), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("I2C_RD", I2C_RD, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("I2C_WR", I2C_WR, 0, 0x3fffffff));
            myRegs.add(new XDB::RegisterInfo("SPI_CSR", SPI_CSR, 0, 0x3cfff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(SPI_CSR_RD_ERR), static_cast<unsigned int>(SPI_CSR_RD_ERR),
                           "RC", static_cast<unsigned int>(SPI_CSR_WR_ERR), static_cast<unsigned int>(SPI_CSR_WR_ERR),
                           "WE", static_cast<unsigned int>(SPI_CSR_SFL_WE), static_cast<unsigned int>(0x4000),
                           "WE", static_cast<unsigned int>(SPI_CSR_MODE_WE), static_cast<unsigned int>(SPI_CSR_MODE),
                           "WE", static_cast<unsigned int>(SPI_CSR_GLBL_WE), static_cast<unsigned int>(0x80),
                           "WE", static_cast<unsigned int>(SPI_CSR_PORT_WE), static_cast<unsigned int>(SPI_CSR_PORT),
                           "WE", static_cast<unsigned int>(SPI_CSR_SPEED_WE), static_cast<unsigned int>(SPI_CSR_SPEED), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SPI_RD", SPI_RD, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("SPI_RD_DMA", SPI_RD_DMA, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SPI_WR", SPI_WR, 0, 0xfffffff));
        }
#endif // INSTALL_REGTABLE
      } // End CPIN
      namespace HCVI { 
     // Begin Module CPI_SegRemote_Page31
        // Definitions for CPI_SegRemote_Page31_rev0::ITRG_CSR
        constexpr  XDB::REG_ADDR_TYPE ITRG_CSR = 0x1fd8;
        constexpr   int  ITRG_CSR_RTLGEN = 0;
        constexpr   XDB::REG_MASK_TYPE ITRG_CSR_ERRB = 0x80000000;
        constexpr   int ITRG_CSR_ERRB_OFFSET = 31;
        constexpr   int ITRG_CSR_ERRB_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ITRG_CSR_ERRA = 0x40000000;
        constexpr   int ITRG_CSR_ERRA_OFFSET = 30;
        constexpr   int ITRG_CSR_ERRA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ITRG_CSR_DLYIP = 0x20000000;
        constexpr   int ITRG_CSR_DLYIP_OFFSET = 29;
        constexpr   XDB::REG_MASK_TYPE ITRG_CSR_ARMED = 0x10000000;
        constexpr   int ITRG_CSR_ARMED_OFFSET = 28;
        constexpr   XDB::REG_MASK_TYPE ITRG_CSR_BUSY = 0x8000000;
        constexpr   int ITRG_CSR_BUSY_OFFSET = 27;
        constexpr   XDB::REG_MASK_TYPE ITRG_CSR_CTR_WE = 0x4000000;
        constexpr   int ITRG_CSR_CTR_WE_OFFSET = 26;
        constexpr   XDB::REG_MASK_TYPE ITRG_CSR_CTRM = 0x2000000;
        constexpr   int ITRG_CSR_CTRM_OFFSET = 25;
        constexpr   int ITRG_CSR_CTRM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ITRG_CSR_CTR = 0x1e00000;
        constexpr   int ITRG_CSR_CTR_OFFSET = 21;
        constexpr   int ITRG_CSR_CTR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ITRG_CSR_DLY_WE = 0x100000;
        constexpr   int ITRG_CSR_DLY_WE_OFFSET = 20;
        constexpr   XDB::REG_MASK_TYPE ITRG_CSR_DLY = 0xfffff;
        constexpr   int ITRG_CSR_DLY_OFFSET = 0;
        constexpr   int ITRG_CSR_DLY_RESET = 0xa;
        // Definitions for CPI_SegRemote_Page31_rev0::ITRG_CSR_P
        constexpr  XDB::REG_ADDR_TYPE ITRG_CSR_P = 0x1fdc;
        constexpr   int  ITRG_CSR_P_RTLGEN = 0;
        constexpr   XDB::REG_MASK_TYPE ITRG_CSR_P_MAX = 0xf00;
        constexpr   int ITRG_CSR_P_MAX_OFFSET = 8;
        constexpr   XDB::REG_MASK_TYPE ITRG_CSR_P_ENEVA_WE = 0x40;
        constexpr   int ITRG_CSR_P_ENEVA_WE_OFFSET = 6;
        constexpr   XDB::REG_MASK_TYPE ITRG_CSR_P_ENEVA = 0x20;
        constexpr   int ITRG_CSR_P_ENEVA_OFFSET = 5;
        constexpr   int ITRG_CSR_P_ENEVA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ITRG_CSR_P_NUM_WE = 0x10;
        constexpr   int ITRG_CSR_P_NUM_WE_OFFSET = 4;
        constexpr   XDB::REG_MASK_TYPE ITRG_CSR_P_NUM = 0x7;
        constexpr   int ITRG_CSR_P_NUM_OFFSET = 0;
        constexpr   int ITRG_CSR_P_NUM_RESET = 0x0;
        // Definitions for CPI_SegRemote_Page31_rev0::SBSLV_REV
        constexpr  XDB::REG_ADDR_TYPE SBSLV_REV = 0x1ffc;
        constexpr   int  SBSLV_REV_RTLGEN = 0;
        constexpr   XDB::REG_MASK_TYPE SBSLV_REV_MAJOR = 0xff0000;
        constexpr   int SBSLV_REV_MAJOR_OFFSET = 16;
        constexpr   XDB::REG_MASK_TYPE SBSLV_REV_MINOR = 0xff00;
        constexpr   int SBSLV_REV_MINOR_OFFSET = 8;
        constexpr   XDB::REG_MASK_TYPE SBSLV_REV_REV = 0xff;
        constexpr   int SBSLV_REV_REV_OFFSET = 0;
      // End Module CPI_SegRemote_Page31
      // Begin Module GLOBAL
        // Definitions for GLOBAL_rev0::STATUS
        constexpr  XDB::REG_ADDR_TYPE STATUS = 0x200;
        constexpr   XDB::REG_MASK_TYPE STATUS_OVF_UNF = 0x4000;
        constexpr   int STATUS_OVF_UNF_OFFSET = 14;
        constexpr   int STATUS_OVF_UNF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STATUS_DIG_TR_ERR = 0x2000;
        constexpr   int STATUS_DIG_TR_ERR_OFFSET = 13;
        constexpr   int STATUS_DIG_TR_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STATUS_CAPTURE_BSY = 0x1800;
        constexpr   int STATUS_CAPTURE_BSY_OFFSET = 11;
        constexpr   int STATUS_CAPTURE_BSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STATUS_DDR_INIT = 0x400;
        constexpr   int STATUS_DDR_INIT_OFFSET = 10;
        constexpr   int STATUS_DDR_INIT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STATUS_BIST_ERR = 0x200;
        constexpr   int STATUS_BIST_ERR_OFFSET = 9;
        constexpr   int STATUS_BIST_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STATUS_MEAS_ERR = 0x100;
        constexpr   int STATUS_MEAS_ERR_OFFSET = 8;
        constexpr   int STATUS_MEAS_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STATUS_ADC_BUSY = 0xc0;
        constexpr   int STATUS_ADC_BUSY_OFFSET = 6;
        constexpr   int STATUS_ADC_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STATUS_AWG_TR_ERR = 0x20;
        constexpr   int STATUS_AWG_TR_ERR_OFFSET = 5;
        constexpr   int STATUS_AWG_TR_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STATUS_AWG_CTL_BUSY = 0x10;
        constexpr   int STATUS_AWG_CTL_BUSY_OFFSET = 4;
        constexpr   int STATUS_AWG_CTL_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STATUS_CH_CTL_BUSY = 0x8;
        constexpr   int STATUS_CH_CTL_BUSY_OFFSET = 3;
        constexpr   int STATUS_CH_CTL_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STATUS_RAIL_DAC_BUSY = 0x4;
        constexpr   int STATUS_RAIL_DAC_BUSY_OFFSET = 2;
        constexpr   int STATUS_RAIL_DAC_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STATUS_CHANMSTR_ERR = 0x2;
        constexpr   int STATUS_CHANMSTR_ERR_OFFSET = 1;
        constexpr   int STATUS_CHANMSTR_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STATUS_SYS_BUSY = 0x1;
        constexpr   int STATUS_SYS_BUSY_OFFSET = 0;
        constexpr   int STATUS_SYS_BUSY_RESET = 0x0;
        // Definitions for GLOBAL_rev0::BRD_CSR
        constexpr  XDB::REG_ADDR_TYPE BRD_CSR = 0x208;
        XDB__REG_STRING_TYPE  BRD_CSR_EXCLUDE = "'CH_TO'";
        constexpr   XDB::REG_MASK_TYPE BRD_CSR_IE_WE = 0x20000000;
        constexpr   int BRD_CSR_IE_WE_OFFSET = 29;
        constexpr   int BRD_CSR_IE_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BRD_CSR_IE = 0x10000000;
        constexpr   int BRD_CSR_IE_OFFSET = 28;
        constexpr   int BRD_CSR_IE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BRD_CSR_FCBUS_IF_BUSY = 0x30000;
        constexpr   int BRD_CSR_FCBUS_IF_BUSY_OFFSET = 16;
        constexpr   int BRD_CSR_FCBUS_IF_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BRD_CSR_CH_TO = 0xc00;
        constexpr   int BRD_CSR_CH_TO_OFFSET = 10;
        constexpr   int BRD_CSR_CH_TO_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BRD_CSR_LB_PRESENT_ERR = 0x200;
        constexpr   int BRD_CSR_LB_PRESENT_ERR_OFFSET = 9;
        constexpr   int BRD_CSR_LB_PRESENT_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BRD_CSR_LB_PRESENT = 0x100;
        constexpr   int BRD_CSR_LB_PRESENT_OFFSET = 8;
        constexpr   int BRD_CSR_LB_PRESENT_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE BRD_CSR_CABLE_ERR2 = 0x80;
        constexpr   int BRD_CSR_CABLE_ERR2_OFFSET = 7;
        constexpr   int BRD_CSR_CABLE_ERR2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BRD_CSR_CABLE_ERR1 = 0x40;
        constexpr   int BRD_CSR_CABLE_ERR1_OFFSET = 6;
        constexpr   int BRD_CSR_CABLE_ERR1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BRD_CSR_CABLE_CHECK2 = 0x20;
        constexpr   int BRD_CSR_CABLE_CHECK2_OFFSET = 5;
        constexpr   int BRD_CSR_CABLE_CHECK2_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE BRD_CSR_CABLE_CHECK1 = 0x10;
        constexpr   int BRD_CSR_CABLE_CHECK1_OFFSET = 4;
        constexpr   int BRD_CSR_CABLE_CHECK1_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE BRD_CSR_PS_IRQ_ERR = 0x8;
        constexpr   int BRD_CSR_PS_IRQ_ERR_OFFSET = 3;
        constexpr   int BRD_CSR_PS_IRQ_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BRD_CSR_PS_IRQ_CHECK = 0x4;
        constexpr   int BRD_CSR_PS_IRQ_CHECK_OFFSET = 2;
        constexpr   int BRD_CSR_PS_IRQ_CHECK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BRD_CSR_PER_SAMPLE_WE = 0x2;
        constexpr   int BRD_CSR_PER_SAMPLE_WE_OFFSET = 1;
        constexpr   int BRD_CSR_PER_SAMPLE_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BRD_CSR_PER_SAMPLE = 0x1;
        constexpr   int BRD_CSR_PER_SAMPLE_OFFSET = 0;
        constexpr   int BRD_CSR_PER_SAMPLE_RESET = 0x0;
        // Definitions for GLOBAL_rev0::DBG_TEST_REG
        constexpr  XDB::REG_ADDR_TYPE DBG_TEST_REG = 0x270;
        constexpr   XDB::REG_MASK_TYPE DBG_TEST_REG_STAT = 0xffff0000;
        constexpr   int DBG_TEST_REG_STAT_OFFSET = 16;
        constexpr   int DBG_TEST_REG_STAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_TEST_REG_DATA = 0xffff;
        constexpr   int DBG_TEST_REG_DATA_OFFSET = 0;
        constexpr   int DBG_TEST_REG_DATA_RESET = 0x0;
        // Definitions for GLOBAL_rev0::DBG_ANY_REG
        constexpr  XDB::REG_ADDR_TYPE DBG_ANY_REG = 0x274;
        constexpr   XDB::REG_MASK_TYPE DBG_ANY_REG_STAT = 0xffff0000;
        constexpr   int DBG_ANY_REG_STAT_OFFSET = 16;
        constexpr   int DBG_ANY_REG_STAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_ANY_REG_DATA = 0xffff;
        constexpr   int DBG_ANY_REG_DATA_OFFSET = 0;
        constexpr   int DBG_ANY_REG_DATA_RESET = 0x0;
        // Definitions for GLOBAL_rev0::DBG_INFO_CHK
        constexpr  XDB::REG_ADDR_TYPE DBG_INFO_CHK = 0x2f0;
        constexpr   XDB::REG_MASK_TYPE DBG_INFO_CHK_SRC_SEL_WE = 0x80000000;
        constexpr   int DBG_INFO_CHK_SRC_SEL_WE_OFFSET = 31;
        constexpr   int DBG_INFO_CHK_SRC_SEL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_INFO_CHK_SRC_SEL = 0x7f000000;
        constexpr   int DBG_INFO_CHK_SRC_SEL_OFFSET = 24;
        constexpr   int DBG_INFO_CHK_SRC_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_INFO_CHK_INFO = 0xffffff;
        constexpr   int DBG_INFO_CHK_INFO_OFFSET = 0;
        constexpr   int DBG_INFO_CHK_INFO_RESET = 0x0;
      // End Module GLOBAL
      // Begin Module FC
        // Definitions for FC_rev0::CH_REV
        constexpr  XDB::REG_ADDR_TYPE CH_REV = 0x300;
        XDB__REG_STRING_TYPE  CH_REV_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE CH_REV_REV = 0xffff;
        constexpr   int CH_REV_REV_OFFSET = 0;
        // Definitions for FC_rev0::CH_CSR1
        constexpr  XDB::REG_ADDR_TYPE CH_CSR1 = 0x304;
        XDB__REG_STRING_TYPE  CH_CSR1_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE CH_CSR1_SM_BUSY = 0x8000;
        constexpr   int CH_CSR1_SM_BUSY_OFFSET = 15;
        constexpr   int CH_CSR1_SM_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH_CSR1_SAMPLE_ST = 0x4000;
        constexpr   int CH_CSR1_SAMPLE_ST_OFFSET = 14;
        constexpr   int CH_CSR1_SAMPLE_ST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH_CSR1_MEAS_ERR = 0x3000;
        constexpr   int CH_CSR1_MEAS_ERR_OFFSET = 12;
        constexpr   int CH_CSR1_MEAS_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH_CSR1_CLT_WE = 0x800;
        constexpr   int CH_CSR1_CLT_WE_OFFSET = 11;
        constexpr   int CH_CSR1_CLT_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH_CSR1_CLT = 0x400;
        constexpr   int CH_CSR1_CLT_OFFSET = 10;
        constexpr   int CH_CSR1_CLT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH_CSR1_GATE_ST = 0x100;
        constexpr   int CH_CSR1_GATE_ST_OFFSET = 8;
        constexpr   int CH_CSR1_GATE_ST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH_CSR1_WDOG_SM = 0xe0;
        constexpr   int CH_CSR1_WDOG_SM_OFFSET = 5;
        constexpr   int CH_CSR1_WDOG_SM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH_CSR1_WDOG_ERR = 0x18;
        constexpr   int CH_CSR1_WDOG_ERR_OFFSET = 3;
        constexpr   int CH_CSR1_WDOG_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH_CSR1_CLAMP_ERR = 0x6;
        constexpr   int CH_CSR1_CLAMP_ERR_OFFSET = 1;
        constexpr   int CH_CSR1_CLAMP_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH_CSR1_CH_RST = 0x1;
        constexpr   int CH_CSR1_CH_RST_OFFSET = 0;
        constexpr   int CH_CSR1_CH_RST_RESET = 0x0;
        // Definitions for FC_rev0::CH_CSR2
        constexpr  XDB::REG_ADDR_TYPE CH_CSR2 = 0x308;
        XDB__REG_STRING_TYPE  CH_CSR2_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE CH_CSR2_DM_WE = 0x8000;
        constexpr   int CH_CSR2_DM_WE_OFFSET = 15;
        constexpr   int CH_CSR2_DM_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH_CSR2_DM = 0x4000;
        constexpr   int CH_CSR2_DM_OFFSET = 14;
        constexpr   int CH_CSR2_DM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH_CSR2_PULSE_MODE_WE = 0x2000;
        constexpr   int CH_CSR2_PULSE_MODE_WE_OFFSET = 13;
        constexpr   int CH_CSR2_PULSE_MODE_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH_CSR2_PULSE_MODE = 0x1000;
        constexpr   int CH_CSR2_PULSE_MODE_OFFSET = 12;
        constexpr   int CH_CSR2_PULSE_MODE_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE CH_CSR2_DRIVE_L_WE = 0x800;
        constexpr   int CH_CSR2_DRIVE_L_WE_OFFSET = 11;
        constexpr   int CH_CSR2_DRIVE_L_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH_CSR2_DRIVE_L = 0x400;
        constexpr   int CH_CSR2_DRIVE_L_OFFSET = 10;
        constexpr   int CH_CSR2_DRIVE_L_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH_CSR2_R1_WE = 0x80;
        constexpr   int CH_CSR2_R1_WE_OFFSET = 7;
        constexpr   int CH_CSR2_R1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH_CSR2_R1 = 0x40;
        constexpr   int CH_CSR2_R1_OFFSET = 6;
        constexpr   int CH_CSR2_R1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH_CSR2_LLS_WE = 0x8;
        constexpr   int CH_CSR2_LLS_WE_OFFSET = 3;
        constexpr   int CH_CSR2_LLS_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH_CSR2_LLS = 0x4;
        constexpr   int CH_CSR2_LLS_OFFSET = 2;
        constexpr   int CH_CSR2_LLS_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE CH_CSR2_HS_RLY_WE = 0x2;
        constexpr   int CH_CSR2_HS_RLY_WE_OFFSET = 1;
        constexpr   int CH_CSR2_HS_RLY_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH_CSR2_HS_RLY = 0x1;
        constexpr   int CH_CSR2_HS_RLY_OFFSET = 0;
        constexpr   int CH_CSR2_HS_RLY_RESET = 0x1;
        // Definitions for FC_rev0::CH_FMODE
        constexpr  XDB::REG_ADDR_TYPE CH_FMODE = 0x30c;
        XDB__REG_STRING_TYPE  CH_FMODE_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE CH_FMODE_LD = 0x8000;
        constexpr   int CH_FMODE_LD_OFFSET = 15;
        constexpr   int CH_FMODE_LD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH_FMODE_ST = 0x4000;
        constexpr   int CH_FMODE_ST_OFFSET = 14;
        constexpr   int CH_FMODE_ST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH_FMODE_AC_WE = 0x2000;
        constexpr   int CH_FMODE_AC_WE_OFFSET = 13;
        constexpr   int CH_FMODE_AC_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH_FMODE_AC = 0x1000;
        constexpr   int CH_FMODE_AC_OFFSET = 12;
        constexpr   int CH_FMODE_AC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH_FMODE_I_RANGE_WE = 0x800;
        constexpr   int CH_FMODE_I_RANGE_WE_OFFSET = 11;
        constexpr   int CH_FMODE_I_RANGE_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH_FMODE_I_RANGE = 0x700;
        constexpr   int CH_FMODE_I_RANGE_OFFSET = 8;
        constexpr   int CH_FMODE_I_RANGE_RESET = 0x3;
        constexpr   XDB::REG_MASK_TYPE CH_FMODE_BW_MUX_WE = 0x80;
        constexpr   int CH_FMODE_BW_MUX_WE_OFFSET = 7;
        constexpr   int CH_FMODE_BW_MUX_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH_FMODE_BW_MUX = 0x70;
        constexpr   int CH_FMODE_BW_MUX_OFFSET = 4;
        constexpr   int CH_FMODE_BW_MUX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH_FMODE_F_RANGE_WE = 0x8;
        constexpr   int CH_FMODE_F_RANGE_WE_OFFSET = 3;
        constexpr   int CH_FMODE_F_RANGE_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH_FMODE_F_RANGE = 0x7;
        constexpr   int CH_FMODE_F_RANGE_OFFSET = 0;
        constexpr   int CH_FMODE_F_RANGE_RESET = 0x1;
        // Definitions for FC_rev0::CH_FDAC
        constexpr  XDB::REG_ADDR_TYPE CH_FDAC = 0x310;
        XDB__REG_STRING_TYPE  CH_FDAC_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE CH_FDAC_F_DATA = 0xffff;
        constexpr   int CH_FDAC_F_DATA_OFFSET = 0;
        constexpr   int CH_FDAC_F_DATA_RESET = 0x0;
        // Definitions for FC_rev0::CH_FDAC_IMM
        constexpr  XDB::REG_ADDR_TYPE CH_FDAC_IMM = 0x314;
        XDB__REG_STRING_TYPE  CH_FDAC_IMM_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE CH_FDAC_IMM_F_DATA = 0xffff;
        constexpr   int CH_FDAC_IMM_F_DATA_OFFSET = 0;
        constexpr   int CH_FDAC_IMM_F_DATA_RESET = 0x0;
        // Definitions for FC_rev0::CH_GDAC
        constexpr  XDB::REG_ADDR_TYPE CH_GDAC = 0x318;
        XDB__REG_STRING_TYPE  CH_GDAC_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE CH_GDAC_G_DATA = 0xffff;
        constexpr   int CH_GDAC_G_DATA_OFFSET = 0;
        constexpr   int CH_GDAC_G_DATA_RESET = 0x0;
        // Definitions for FC_rev0::CH_CDAC
        constexpr  XDB::REG_ADDR_TYPE CH_CDAC = 0x31c;
        XDB__REG_STRING_TYPE  CH_CDAC_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE CH_CDAC_R1 = 0x8000;
        constexpr   int CH_CDAC_R1_OFFSET = 15;
        constexpr   int CH_CDAC_R1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH_CDAC_C_DATA = 0x3fff;
        constexpr   int CH_CDAC_C_DATA_OFFSET = 0;
        constexpr   int CH_CDAC_C_DATA_RESET = 0x0;
        // Definitions for FC_rev0::CH_MMODE
        constexpr  XDB::REG_ADDR_TYPE CH_MMODE = 0x320;
        XDB__REG_STRING_TYPE  CH_MMODE_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE CH_MMODE_MEAS_MODE_WE = 0x400;
        constexpr   int CH_MMODE_MEAS_MODE_WE_OFFSET = 10;
        constexpr   int CH_MMODE_MEAS_MODE_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH_MMODE_MEAS_MODE = 0x300;
        constexpr   int CH_MMODE_MEAS_MODE_OFFSET = 8;
        constexpr   int CH_MMODE_MEAS_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH_MMODE_MEAS_GAIN_WE = 0x80;
        constexpr   int CH_MMODE_MEAS_GAIN_WE_OFFSET = 7;
        constexpr   int CH_MMODE_MEAS_GAIN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH_MMODE_MEAS_GAIN = 0x70;
        constexpr   int CH_MMODE_MEAS_GAIN_OFFSET = 4;
        constexpr   int CH_MMODE_MEAS_GAIN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH_MMODE_MEAS_RAIL_WE = 0x8;
        constexpr   int CH_MMODE_MEAS_RAIL_WE_OFFSET = 3;
        constexpr   int CH_MMODE_MEAS_RAIL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH_MMODE_MEAS_RAIL = 0x4;
        constexpr   int CH_MMODE_MEAS_RAIL_OFFSET = 2;
        constexpr   int CH_MMODE_MEAS_RAIL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH_MMODE_MV_GND_WE = 0x2;
        constexpr   int CH_MMODE_MV_GND_WE_OFFSET = 1;
        constexpr   int CH_MMODE_MV_GND_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH_MMODE_MV_GND = 0x1;
        constexpr   int CH_MMODE_MV_GND_OFFSET = 0;
        constexpr   int CH_MMODE_MV_GND_RESET = 0x0;
        // Definitions for FC_rev0::CH_MSMPL
        constexpr  XDB::REG_ADDR_TYPE CH_MSMPL = 0x324;
        XDB__REG_STRING_TYPE  CH_MSMPL_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE CH_MSMPL_VAL = 0x7fff;
        constexpr   int CH_MSMPL_VAL_OFFSET = 0;
        constexpr   int CH_MSMPL_VAL_RESET = 0x0;
        // Definitions for FC_rev0::CH_MDLY
        constexpr  XDB::REG_ADDR_TYPE CH_MDLY = 0x328;
        XDB__REG_STRING_TYPE  CH_MDLY_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE CH_MDLY_INTERVAL = 0x7fff;
        constexpr   int CH_MDLY_INTERVAL_OFFSET = 0;
        constexpr   int CH_MDLY_INTERVAL_RESET = 0x0;
        // Definitions for FC_rev0::CH_MSMPL_CNT
        constexpr  XDB::REG_ADDR_TYPE CH_MSMPL_CNT = 0x32c;
        XDB__REG_STRING_TYPE  CH_MSMPL_CNT_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE CH_MSMPL_CNT_M_SAMPLE_CNT = 0x7fff;
        constexpr   int CH_MSMPL_CNT_M_SAMPLE_CNT_OFFSET = 0;
        constexpr   int CH_MSMPL_CNT_M_SAMPLE_CNT_RESET = 0x0;
        // Definitions for FC_rev0::CH_GATE_OFF
        constexpr  XDB::REG_ADDR_TYPE CH_GATE_OFF = 0x330;
        XDB__REG_STRING_TYPE  CH_GATE_OFF_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE CH_GATE_OFF_G_OFF_MODE_WE = 0x8000;
        constexpr   int CH_GATE_OFF_G_OFF_MODE_WE_OFFSET = 15;
        constexpr   int CH_GATE_OFF_G_OFF_MODE_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH_GATE_OFF_G_OFF_MODE = 0x6000;
        constexpr   int CH_GATE_OFF_G_OFF_MODE_OFFSET = 13;
        constexpr   int CH_GATE_OFF_G_OFF_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH_GATE_OFF_MEAS_TYPE_SEL_WE = 0x40;
        constexpr   int CH_GATE_OFF_MEAS_TYPE_SEL_WE_OFFSET = 6;
        constexpr   int CH_GATE_OFF_MEAS_TYPE_SEL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH_GATE_OFF_MEAS_TYPE_SEL = 0x30;
        constexpr   int CH_GATE_OFF_MEAS_TYPE_SEL_OFFSET = 4;
        constexpr   int CH_GATE_OFF_MEAS_TYPE_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH_GATE_OFF_SP_WE = 0x8;
        constexpr   int CH_GATE_OFF_SP_WE_OFFSET = 3;
        constexpr   int CH_GATE_OFF_SP_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH_GATE_OFF_SP = 0x4;
        constexpr   int CH_GATE_OFF_SP_OFFSET = 2;
        constexpr   int CH_GATE_OFF_SP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH_GATE_OFF_IS_WE = 0x2;
        constexpr   int CH_GATE_OFF_IS_WE_OFFSET = 1;
        constexpr   int CH_GATE_OFF_IS_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH_GATE_OFF_IS = 0x1;
        constexpr   int CH_GATE_OFF_IS_OFFSET = 0;
        constexpr   int CH_GATE_OFF_IS_RESET = 0x0;
        // Definitions for FC_rev0::DBG_CH_FIFO
        constexpr  XDB::REG_ADDR_TYPE DBG_CH_FIFO = 0x334;
        XDB__REG_STRING_TYPE  DBG_CH_FIFO_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE DBG_CH_FIFO_DATA = 0xffff;
        constexpr   int DBG_CH_FIFO_DATA_OFFSET = 0;
        constexpr   int DBG_CH_FIFO_DATA_RESET = 0x0;
        // Definitions for FC_rev0::CH_MONITOR
        constexpr  XDB::REG_ADDR_TYPE CH_MONITOR = 0x338;
        XDB__REG_STRING_TYPE  CH_MONITOR_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE CH_MONITOR_I_CLMP_TEST_WE = 0x400;
        constexpr   int CH_MONITOR_I_CLMP_TEST_WE_OFFSET = 10;
        constexpr   int CH_MONITOR_I_CLMP_TEST_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH_MONITOR_I_CLMP_TEST = 0x200;
        constexpr   int CH_MONITOR_I_CLMP_TEST_OFFSET = 9;
        constexpr   int CH_MONITOR_I_CLMP_TEST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH_MONITOR_I_MON = 0x1f0;
        constexpr   int CH_MONITOR_I_MON_OFFSET = 4;
        constexpr   int CH_MONITOR_I_MON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH_MONITOR_V_MON = 0xf;
        constexpr   int CH_MONITOR_V_MON_OFFSET = 0;
        constexpr   int CH_MONITOR_V_MON_RESET = 0x0;
        // Definitions for FC_rev0::CH_MISC
        constexpr  XDB::REG_ADDR_TYPE CH_MISC = 0x33c;
        XDB__REG_STRING_TYPE  CH_MISC_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE CH_MISC_DATA = 0xffff;
        constexpr   int CH_MISC_DATA_OFFSET = 0;
        constexpr   int CH_MISC_DATA_RESET = 0x0;
        // Definitions for FC_rev0::CH_TDAC_DATA
        constexpr  XDB::REG_ADDR_TYPE CH_TDAC_DATA = 0x340;
        XDB__REG_STRING_TYPE  CH_TDAC_DATA_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE CH_TDAC_DATA_TH_DATA = 0xffff;
        constexpr   int CH_TDAC_DATA_TH_DATA_OFFSET = 0;
        constexpr   int CH_TDAC_DATA_TH_DATA_RESET = 0x0;
        // Definitions for FC_rev0::CH_THR_CTRL
        constexpr  XDB::REG_ADDR_TYPE CH_THR_CTRL = 0x344;
        XDB__REG_STRING_TYPE  CH_THR_CTRL_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE CH_THR_CTRL_CLR = 0x4000;
        constexpr   int CH_THR_CTRL_CLR_OFFSET = 14;
        constexpr   int CH_THR_CTRL_CLR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH_THR_CTRL_LDAC = 0x2000;
        constexpr   int CH_THR_CTRL_LDAC_OFFSET = 13;
        constexpr   int CH_THR_CTRL_LDAC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH_THR_CTRL_DAC_REG_WE = 0x1000;
        constexpr   int CH_THR_CTRL_DAC_REG_WE_OFFSET = 12;
        constexpr   int CH_THR_CTRL_DAC_REG_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH_THR_CTRL_DAC_REG = 0xc00;
        constexpr   int CH_THR_CTRL_DAC_REG_OFFSET = 10;
        constexpr   int CH_THR_CTRL_DAC_REG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH_THR_CTRL_DAC_ADR_WE = 0x200;
        constexpr   int CH_THR_CTRL_DAC_ADR_WE_OFFSET = 9;
        constexpr   int CH_THR_CTRL_DAC_ADR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH_THR_CTRL_DAC_ADR = 0x1c0;
        constexpr   int CH_THR_CTRL_DAC_ADR_OFFSET = 6;
        constexpr   int CH_THR_CTRL_DAC_ADR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH_THR_CTRL_LTCH_H = 0x20;
        constexpr   int CH_THR_CTRL_LTCH_H_OFFSET = 5;
        constexpr   int CH_THR_CTRL_LTCH_H_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH_THR_CTRL_LTCH_L = 0x10;
        constexpr   int CH_THR_CTRL_LTCH_L_OFFSET = 4;
        constexpr   int CH_THR_CTRL_LTCH_L_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH_THR_CTRL_MUX_WE = 0x8;
        constexpr   int CH_THR_CTRL_MUX_WE_OFFSET = 3;
        constexpr   int CH_THR_CTRL_MUX_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH_THR_CTRL_MUX = 0x7;
        constexpr   int CH_THR_CTRL_MUX_OFFSET = 0;
        constexpr   int CH_THR_CTRL_MUX_RESET = 0x1;
        // Definitions for FC_rev0::DBG_CH_TEST_REG
        constexpr  XDB::REG_ADDR_TYPE DBG_CH_TEST_REG = 0x374;
        XDB__REG_STRING_TYPE  DBG_CH_TEST_REG_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE DBG_CH_TEST_REG_DATA = 0xffff;
        constexpr   int DBG_CH_TEST_REG_DATA_OFFSET = 0;
        constexpr   int DBG_CH_TEST_REG_DATA_RESET = 0x0;
        // Definitions for FC_rev0::DBG_ICL_MAX_SRC
        constexpr  XDB::REG_ADDR_TYPE DBG_ICL_MAX_SRC = 0x378;
        constexpr   XDB::REG_MASK_TYPE DBG_ICL_MAX_SRC_DATA = 0xffff;
        constexpr   int DBG_ICL_MAX_SRC_DATA_OFFSET = 0;
        constexpr   int DBG_ICL_MAX_SRC_DATA_RESET = 0x1b9f;
        XDB__REG_STRING_TYPE DBG_ICL_MAX_SRC_DATA_RANGE[] = {"C5A", 0};
        constexpr   double DBG_ICL_MAX_SRC_DATA_LSB = 402.46e-6;
        // Definitions for FC_rev0::DBG_ICL_MAX_SNK
        constexpr  XDB::REG_ADDR_TYPE DBG_ICL_MAX_SNK = 0x37c;
        constexpr   XDB::REG_MASK_TYPE DBG_ICL_MAX_SNK_DATA = 0xffff;
        constexpr   int DBG_ICL_MAX_SNK_DATA_OFFSET = 0;
        constexpr   int DBG_ICL_MAX_SNK_DATA_RESET = 0x850;
        XDB__REG_STRING_TYPE DBG_ICL_MAX_SNK_DATA_RANGE[] = {"C5A", 0};
        constexpr   double DBG_ICL_MAX_SNK_DATA_LSB = 402.46e-6;
      // End Module FC
      // Begin Module AWG
        // Definitions for AWG_rev0::AWG_CSR
        constexpr  XDB::REG_ADDR_TYPE AWG_CSR = 0x400;
        constexpr   int  AWG_CSR_RTLGEN = 0;
        XDB__REG_STRING_TYPE  AWG_CSR_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE AWG_CSR_TR_ERR = 0x60000;
        constexpr   int AWG_CSR_TR_ERR_OFFSET = 17;
        constexpr   int AWG_CSR_TR_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AWG_CSR_BUSY = 0x10000;
        constexpr   int AWG_CSR_BUSY_OFFSET = 16;
        constexpr   int AWG_CSR_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AWG_CSR_NUM_LOOPS_EN_WE = 0x8000;
        constexpr   int AWG_CSR_NUM_LOOPS_EN_WE_OFFSET = 15;
        constexpr   int AWG_CSR_NUM_LOOPS_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AWG_CSR_NUM_LOOPS_EN = 0x4000;
        constexpr   int AWG_CSR_NUM_LOOPS_EN_OFFSET = 14;
        constexpr   int AWG_CSR_NUM_LOOPS_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AWG_CSR_TR_WE = 0x2000;
        constexpr   int AWG_CSR_TR_WE_OFFSET = 13;
        constexpr   int AWG_CSR_TR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AWG_CSR_TR = 0x1c00;
        constexpr   int AWG_CSR_TR_OFFSET = 10;
        constexpr   int AWG_CSR_TR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AWG_CSR_TYPE_WE = 0x200;
        constexpr   int AWG_CSR_TYPE_WE_OFFSET = 9;
        constexpr   int AWG_CSR_TYPE_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AWG_CSR_TYPE = 0x180;
        constexpr   int AWG_CSR_TYPE_OFFSET = 7;
        constexpr   int AWG_CSR_TYPE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AWG_CSR_TR_SRC_WE = 0x40;
        constexpr   int AWG_CSR_TR_SRC_WE_OFFSET = 6;
        constexpr   int AWG_CSR_TR_SRC_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AWG_CSR_TR_SRC = 0x30;
        constexpr   int AWG_CSR_TR_SRC_OFFSET = 4;
        constexpr   int AWG_CSR_TR_SRC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AWG_CSR_ARM_WE = 0x8;
        constexpr   int AWG_CSR_ARM_WE_OFFSET = 3;
        constexpr   int AWG_CSR_ARM_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AWG_CSR_ARM = 0x4;
        constexpr   int AWG_CSR_ARM_OFFSET = 2;
        constexpr   int AWG_CSR_ARM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AWG_CSR_RUN_WE = 0x2;
        constexpr   int AWG_CSR_RUN_WE_OFFSET = 1;
        constexpr   int AWG_CSR_RUN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AWG_CSR_RUN = 0x1;
        constexpr   int AWG_CSR_RUN_OFFSET = 0;
        constexpr   int AWG_CSR_RUN_RESET = 0x0;
        // Definitions for AWG_rev0::AWG_TRG_TIMER
        constexpr  XDB::REG_ADDR_TYPE AWG_TRG_TIMER = 0x404;
        XDB__REG_STRING_TYPE  AWG_TRG_TIMER_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE AWG_TRG_TIMER_VAL_WE = 0x1000000;
        constexpr   int AWG_TRG_TIMER_VAL_WE_OFFSET = 24;
        constexpr   int AWG_TRG_TIMER_VAL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AWG_TRG_TIMER_VAL = 0xffffff;
        constexpr   int AWG_TRG_TIMER_VAL_OFFSET = 0;
        constexpr   int AWG_TRG_TIMER_VAL_RESET = 0x0;
        // Definitions for AWG_rev0::AWG_START
        constexpr  XDB::REG_ADDR_TYPE AWG_START = 0x408;
        XDB__REG_STRING_TYPE  AWG_START_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE AWG_START_VAL = 0xffff;
        constexpr   int AWG_START_VAL_OFFSET = 0;
        constexpr   int AWG_START_VAL_RESET = 0x0;
        XDB__REG_STRING_TYPE AWG_START_VAL_MODE = "2s-Comp";
        // Definitions for AWG_rev0::AWG_END
        constexpr  XDB::REG_ADDR_TYPE AWG_END = 0x40c;
        XDB__REG_STRING_TYPE  AWG_END_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE AWG_END_VAL = 0xffff;
        constexpr   int AWG_END_VAL_OFFSET = 0;
        constexpr   int AWG_END_VAL_RESET = 0x8000;
        XDB__REG_STRING_TYPE AWG_END_VAL_MODE = "2s-Comp";
        // Definitions for AWG_rev0::AWG_STEP_SZ
        constexpr  XDB::REG_ADDR_TYPE AWG_STEP_SZ = 0x410;
        XDB__REG_STRING_TYPE  AWG_STEP_SZ_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE AWG_STEP_SZ_VAL = 0xffffffff;
        constexpr   int AWG_STEP_SZ_VAL_OFFSET = 0;
        constexpr   int AWG_STEP_SZ_VAL_RESET = 0x0;
        XDB__REG_STRING_TYPE AWG_STEP_SZ_VAL_MODE = "2s-Comp";
        // Definitions for AWG_rev0::AWG_NUM_POINTS
        constexpr  XDB::REG_ADDR_TYPE AWG_NUM_POINTS = 0x414;
        XDB__REG_STRING_TYPE  AWG_NUM_POINTS_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE AWG_NUM_POINTS_POINTS_WE = 0x20000;
        constexpr   int AWG_NUM_POINTS_POINTS_WE_OFFSET = 17;
        constexpr   XDB::REG_MASK_TYPE AWG_NUM_POINTS_POINTS = 0x1ffff;
        constexpr   int AWG_NUM_POINTS_POINTS_OFFSET = 0;
        constexpr   int AWG_NUM_POINTS_POINTS_RESET = 0x0;
        // Definitions for AWG_rev0::AWG_NUM_LOOPS
        constexpr  XDB::REG_ADDR_TYPE AWG_NUM_LOOPS = 0x418;
        XDB__REG_STRING_TYPE  AWG_NUM_LOOPS_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE AWG_NUM_LOOPS_LOOPS_WE = 0x80000;
        constexpr   int AWG_NUM_LOOPS_LOOPS_WE_OFFSET = 19;
        constexpr   XDB::REG_MASK_TYPE AWG_NUM_LOOPS_LOOPS = 0x7ffff;
        constexpr   int AWG_NUM_LOOPS_LOOPS_OFFSET = 0;
        constexpr   int AWG_NUM_LOOPS_LOOPS_RESET = 0x0;
        // Definitions for AWG_rev0::AWG_RAMDAT_P
        constexpr  XDB::REG_ADDR_TYPE AWG_RAMDAT_P = 0x41c;
        constexpr   int  AWG_RAMDAT_P_RTLGEN = 0;
        XDB__REG_STRING_TYPE  AWG_RAMDAT_P_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE AWG_RAMDAT_P_ADR = 0xffff;
        constexpr   int AWG_RAMDAT_P_ADR_OFFSET = 0;
        constexpr   int AWG_RAMDAT_P_ADR_RESET = 0x0;
        // Definitions for AWG_rev0::AWG_RAMDAT
        constexpr  XDB::REG_ADDR_TYPE AWG_RAMDAT = 0x420;
        constexpr   int  AWG_RAMDAT_RTLGEN = 0;
        XDB__REG_STRING_TYPE  AWG_RAMDAT_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE AWG_RAMDAT_VAL = 0xffff;
        constexpr   int AWG_RAMDAT_VAL_OFFSET = 0;
        constexpr   int AWG_RAMDAT_VAL_RESET = 0x0;
        // Definitions for AWG_rev0::AWG_AMPL
        constexpr  XDB::REG_ADDR_TYPE AWG_AMPL = 0x424;
        XDB__REG_STRING_TYPE  AWG_AMPL_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE AWG_AMPL_VAL = 0xffff;
        constexpr   int AWG_AMPL_VAL_OFFSET = 0;
        constexpr   int AWG_AMPL_VAL_RESET = 0x0;
        // Definitions for AWG_rev0::DBG_AWG_OUTPUT
        constexpr  XDB::REG_ADDR_TYPE DBG_AWG_OUTPUT = 0x4f8;
        XDB__REG_STRING_TYPE  DBG_AWG_OUTPUT_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE DBG_AWG_OUTPUT_VAL = 0xffffffff;
        constexpr   int DBG_AWG_OUTPUT_VAL_OFFSET = 0;
        constexpr   int DBG_AWG_OUTPUT_VAL_RESET = 0x0;
        XDB__REG_STRING_TYPE DBG_AWG_OUTPUT_VAL_MODE = "2s-Comp";
        // Definitions for AWG_rev0::DBG_AWG_STATE
        constexpr  XDB::REG_ADDR_TYPE DBG_AWG_STATE = 0x4fc;
        XDB__REG_STRING_TYPE  DBG_AWG_STATE_RESOURCES = "0,2..3";
      // End Module AWG
      // Begin Module RAIL
        // Definitions for RAIL_rev0::RAIL_MISC
        constexpr  XDB::REG_ADDR_TYPE RAIL_MISC = 0x500;
        XDB__REG_STRING_TYPE  RAIL_MISC_FWRITE = "'RAIL_SW_A 30A_EN'";
        XDB__REG_STRING_TYPE  RAIL_MISC_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE RAIL_MISC_RP = 0x80000000;
        constexpr   int RAIL_MISC_RP_OFFSET = 31;
        constexpr   int RAIL_MISC_RP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RAIL_MISC_NRAIL_BAL_TOO_BIG = 0x40000000;
        constexpr   int RAIL_MISC_NRAIL_BAL_TOO_BIG_OFFSET = 30;
        constexpr   int RAIL_MISC_NRAIL_BAL_TOO_BIG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RAIL_MISC_PRAIL_BAL_TOO_BIG = 0x20000000;
        constexpr   int RAIL_MISC_PRAIL_BAL_TOO_BIG_OFFSET = 29;
        constexpr   int RAIL_MISC_PRAIL_BAL_TOO_BIG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RAIL_MISC_NRAIL_30A_TOO_BIG = 0x10000000;
        constexpr   int RAIL_MISC_NRAIL_30A_TOO_BIG_OFFSET = 28;
        constexpr   int RAIL_MISC_NRAIL_30A_TOO_BIG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RAIL_MISC_PRAIL_30A_TOO_BIG = 0x8000000;
        constexpr   int RAIL_MISC_PRAIL_30A_TOO_BIG_OFFSET = 27;
        constexpr   int RAIL_MISC_PRAIL_30A_TOO_BIG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RAIL_MISC_ID = 0x6000000;
        constexpr   int RAIL_MISC_ID_OFFSET = 25;
        constexpr   XDB::REG_MASK_TYPE RAIL_MISC_TEMP_GT_75DEG = 0x1000000;
        constexpr   int RAIL_MISC_TEMP_GT_75DEG_OFFSET = 24;
        constexpr   int RAIL_MISC_TEMP_GT_75DEG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RAIL_MISC_SW_SPI_BSY = 0x800000;
        constexpr   int RAIL_MISC_SW_SPI_BSY_OFFSET = 23;
        constexpr   int RAIL_MISC_SW_SPI_BSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RAIL_MISC_DBG_SPI_SM = 0x1e0000;
        constexpr   int RAIL_MISC_DBG_SPI_SM_OFFSET = 17;
        constexpr   int RAIL_MISC_DBG_SPI_SM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RAIL_MISC_DBG_SPI_XFR = 0x1c000;
        constexpr   int RAIL_MISC_DBG_SPI_XFR_OFFSET = 14;
        constexpr   int RAIL_MISC_DBG_SPI_XFR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RAIL_MISC_SW_SPI_STATE = 0x3000;
        constexpr   int RAIL_MISC_SW_SPI_STATE_OFFSET = 12;
        constexpr   int RAIL_MISC_SW_SPI_STATE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RAIL_MISC_WR_BSY_ERR = 0x800;
        constexpr   int RAIL_MISC_WR_BSY_ERR_OFFSET = 11;
        constexpr   int RAIL_MISC_WR_BSY_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RAIL_MISC_CTL_WE = 0x400;
        constexpr   int RAIL_MISC_CTL_WE_OFFSET = 10;
        constexpr   int RAIL_MISC_CTL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RAIL_MISC_SPD = 0x200;
        constexpr   int RAIL_MISC_SPD_OFFSET = 9;
        constexpr   int RAIL_MISC_SPD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RAIL_MISC_PWR = 0x100;
        constexpr   int RAIL_MISC_PWR_OFFSET = 8;
        constexpr   int RAIL_MISC_PWR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RAIL_MISC_VREF_WE = 0x80;
        constexpr   int RAIL_MISC_VREF_WE_OFFSET = 7;
        constexpr   int RAIL_MISC_VREF_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RAIL_MISC_VREF = 0x60;
        constexpr   int RAIL_MISC_VREF_OFFSET = 5;
        constexpr   int RAIL_MISC_VREF_RESET = 0x2;
        constexpr   XDB::REG_MASK_TYPE RAIL_MISC_30A_EN_WE = 0x10;
        constexpr   int RAIL_MISC_30A_EN_WE_OFFSET = 4;
        constexpr   int RAIL_MISC_30A_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RAIL_MISC_30A_EN = 0x8;
        constexpr   int RAIL_MISC_30A_EN_OFFSET = 3;
        constexpr   int RAIL_MISC_30A_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RAIL_MISC_RAIL_SW_A_WE = 0x4;
        constexpr   int RAIL_MISC_RAIL_SW_A_WE_OFFSET = 2;
        constexpr   int RAIL_MISC_RAIL_SW_A_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RAIL_MISC_RAIL_SW_A = 0x3;
        constexpr   int RAIL_MISC_RAIL_SW_A_OFFSET = 0;
        constexpr   int RAIL_MISC_RAIL_SW_A_RESET = 0x0;
        // Definitions for RAIL_rev0::RDAC_DATA
        constexpr  XDB::REG_ADDR_TYPE RDAC_DATA = 0x504;
        XDB__REG_STRING_TYPE  RDAC_DATA_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE RDAC_DATA_NEG_RAMP_DISABLE = 0x20000000;
        constexpr   int RDAC_DATA_NEG_RAMP_DISABLE_OFFSET = 29;
        constexpr   int RDAC_DATA_NEG_RAMP_DISABLE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RDAC_DATA_NEG_WE = 0x10000000;
        constexpr   int RDAC_DATA_NEG_WE_OFFSET = 28;
        constexpr   int RDAC_DATA_NEG_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RDAC_DATA_NEG = 0xfff0000;
        constexpr   int RDAC_DATA_NEG_OFFSET = 16;
        constexpr   int RDAC_DATA_NEG_RESET = 0xf00;
        constexpr   XDB::REG_MASK_TYPE RDAC_DATA_POS_RAMP_DISABLE = 0x2000;
        constexpr   int RDAC_DATA_POS_RAMP_DISABLE_OFFSET = 13;
        constexpr   int RDAC_DATA_POS_RAMP_DISABLE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RDAC_DATA_POS_WE = 0x1000;
        constexpr   int RDAC_DATA_POS_WE_OFFSET = 12;
        constexpr   int RDAC_DATA_POS_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RDAC_DATA_POS = 0xfff;
        constexpr   int RDAC_DATA_POS_OFFSET = 0;
        constexpr   int RDAC_DATA_POS_RESET = 0xf00;
      // End Module RAIL
      // Begin Module FCB
        // Definitions for FCB_rev0::CH_CSR
        constexpr  XDB::REG_ADDR_TYPE CH_CSR = 0x600;
        constexpr   int  CH_CSR_RTLGEN = 0;
        XDB__REG_STRING_TYPE  CH_CSR_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE CH_CSR_LOAD_DAC = 0x8;
        constexpr   int CH_CSR_LOAD_DAC_OFFSET = 3;
        constexpr   int CH_CSR_LOAD_DAC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH_CSR_FIFO_RST = 0x2;
        constexpr   int CH_CSR_FIFO_RST_OFFSET = 1;
        constexpr   int CH_CSR_FIFO_RST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH_CSR_RST = 0x1;
        constexpr   int CH_CSR_RST_OFFSET = 0;
        constexpr   int CH_CSR_RST_RESET = 0x0;
        // Definitions for FCB_rev0::GATE_ON
        constexpr  XDB::REG_ADDR_TYPE GATE_ON = 0x604;
        constexpr   int  GATE_ON_RTLGEN = 0;
        XDB__REG_STRING_TYPE  GATE_ON_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE GATE_ON_GATE_ST = 0x4;
        constexpr   int GATE_ON_GATE_ST_OFFSET = 2;
        constexpr   int GATE_ON_GATE_ST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE GATE_ON_GATE_ON_WE = 0x2;
        constexpr   int GATE_ON_GATE_ON_WE_OFFSET = 1;
        constexpr   int GATE_ON_GATE_ON_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE GATE_ON_GATE_ON = 0x1;
        constexpr   int GATE_ON_GATE_ON_OFFSET = 0;
        constexpr   int GATE_ON_GATE_ON_RESET = 0x0;
        // Definitions for FCB_rev0::MSMPL_REQ
        constexpr  XDB::REG_ADDR_TYPE MSMPL_REQ = 0x608;
        constexpr   int  MSMPL_REQ_RTLGEN = 0;
        XDB__REG_STRING_TYPE  MSMPL_REQ_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE MSMPL_REQ_CLR_MEAS_ERR = 0xc0000000;
        constexpr   int MSMPL_REQ_CLR_MEAS_ERR_OFFSET = 30;
        constexpr   int MSMPL_REQ_CLR_MEAS_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MSMPL_REQ_TRG = 0x40000;
        constexpr   int MSMPL_REQ_TRG_OFFSET = 18;
        constexpr   int MSMPL_REQ_TRG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MSMPL_REQ_ARM_WE = 0x20000;
        constexpr   int MSMPL_REQ_ARM_WE_OFFSET = 17;
        constexpr   int MSMPL_REQ_ARM_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MSMPL_REQ_ARM = 0x10000;
        constexpr   int MSMPL_REQ_ARM_OFFSET = 16;
        constexpr   int MSMPL_REQ_ARM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MSMPL_REQ_CH_SMPL_VAL = 0x7fff;
        constexpr   int MSMPL_REQ_CH_SMPL_VAL_OFFSET = 0;
        constexpr   int MSMPL_REQ_CH_SMPL_VAL_RESET = 0x0;
        // Definitions for FCB_rev0::FIFO_SMPL_CNT
        constexpr  XDB::REG_ADDR_TYPE FIFO_SMPL_CNT = 0x60c;
        XDB__REG_STRING_TYPE  FIFO_SMPL_CNT_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE FIFO_SMPL_CNT_SMPL_CNT = 0xffff0000;
        constexpr   int FIFO_SMPL_CNT_SMPL_CNT_OFFSET = 16;
        constexpr   int FIFO_SMPL_CNT_SMPL_CNT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FIFO_SMPL_CNT_FIFO_CNT = 0xffff;
        constexpr   int FIFO_SMPL_CNT_FIFO_CNT_OFFSET = 0;
        constexpr   int FIFO_SMPL_CNT_FIFO_CNT_RESET = 0x0;
        // Definitions for FCB_rev0::FIFO_RD_DATA
        constexpr  XDB::REG_ADDR_TYPE FIFO_RD_DATA = 0x610;
        constexpr   int  FIFO_RD_DATA_RTLGEN = 0;
        XDB__REG_STRING_TYPE  FIFO_RD_DATA_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE FIFO_RD_DATA_DATA = 0xffff;
        constexpr   int FIFO_RD_DATA_DATA_OFFSET = 0;
        constexpr   int FIFO_RD_DATA_DATA_RESET = 0x0;
        // Definitions for FCB_rev0::FIFO_STAT
        constexpr  XDB::REG_ADDR_TYPE FIFO_STAT = 0x614;
        constexpr   int  FIFO_STAT_RTLGEN = 0;
        XDB__REG_STRING_TYPE  FIFO_STAT_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE FIFO_STAT_FIFO_OVERFLOW = 0x8;
        constexpr   int FIFO_STAT_FIFO_OVERFLOW_OFFSET = 3;
        constexpr   int FIFO_STAT_FIFO_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FIFO_STAT_FIFO_UNDERFLOW = 0x4;
        constexpr   int FIFO_STAT_FIFO_UNDERFLOW_OFFSET = 2;
        constexpr   int FIFO_STAT_FIFO_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FIFO_STAT_FIFO_FULL = 0x2;
        constexpr   int FIFO_STAT_FIFO_FULL_OFFSET = 1;
        constexpr   int FIFO_STAT_FIFO_FULL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FIFO_STAT_FIFO_EMPTY = 0x1;
        constexpr   int FIFO_STAT_FIFO_EMPTY_OFFSET = 0;
        constexpr   int FIFO_STAT_FIFO_EMPTY_RESET = 0x1;
        // Definitions for FCB_rev0::MEAS_STAT
        constexpr  XDB::REG_ADDR_TYPE MEAS_STAT = 0x618;
        constexpr   XDB::REG_MASK_TYPE MEAS_STAT_RX_TRG_ST = 0x3;
        constexpr   int MEAS_STAT_RX_TRG_ST_OFFSET = 0;
        constexpr   int MEAS_STAT_RX_TRG_ST_RESET = 0x0;
        // Definitions for FCB_rev0::MEAS_GATE
        constexpr  XDB::REG_ADDR_TYPE MEAS_GATE = 0x61c;
        XDB__REG_STRING_TYPE  MEAS_GATE_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE MEAS_GATE_MEAS_MODE = 0xc000;
        constexpr   int MEAS_GATE_MEAS_MODE_OFFSET = 14;
        constexpr   int MEAS_GATE_MEAS_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MEAS_GATE_MEAS_SYNC_TRG_SEL_WE = 0x400;
        constexpr   int MEAS_GATE_MEAS_SYNC_TRG_SEL_WE_OFFSET = 10;
        constexpr   int MEAS_GATE_MEAS_SYNC_TRG_SEL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MEAS_GATE_MEAS_SYNC_TRG_SEL = 0x380;
        constexpr   int MEAS_GATE_MEAS_SYNC_TRG_SEL_OFFSET = 7;
        constexpr   int MEAS_GATE_MEAS_SYNC_TRG_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MEAS_GATE_GATE_ON_MODE_WE = 0x40;
        constexpr   int MEAS_GATE_GATE_ON_MODE_WE_OFFSET = 6;
        constexpr   int MEAS_GATE_GATE_ON_MODE_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MEAS_GATE_GATE_ON_MODE = 0x30;
        constexpr   int MEAS_GATE_GATE_ON_MODE_OFFSET = 4;
        constexpr   int MEAS_GATE_GATE_ON_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MEAS_GATE_SYNC_TRG_SEL_WE = 0x8;
        constexpr   int MEAS_GATE_SYNC_TRG_SEL_WE_OFFSET = 3;
        constexpr   int MEAS_GATE_SYNC_TRG_SEL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MEAS_GATE_SYNC_TRG_SEL = 0x7;
        constexpr   int MEAS_GATE_SYNC_TRG_SEL_OFFSET = 0;
        constexpr   int MEAS_GATE_SYNC_TRG_SEL_RESET = 0x0;
        // Definitions for FCB_rev0::GATE_TIME
        constexpr  XDB::REG_ADDR_TYPE GATE_TIME = 0x620;
        XDB__REG_STRING_TYPE  GATE_TIME_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE GATE_TIME_TIME_WE = 0x800000;
        constexpr   int GATE_TIME_TIME_WE_OFFSET = 23;
        constexpr   int GATE_TIME_TIME_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE GATE_TIME_TIME = 0x7fffff;
        constexpr   int GATE_TIME_TIME_OFFSET = 0;
        constexpr   int GATE_TIME_TIME_RESET = 0x0;
        // Definitions for FCB_rev0::FIFO_WR_DATA
        constexpr  XDB::REG_ADDR_TYPE FIFO_WR_DATA = 0x624;
        XDB__REG_STRING_TYPE  FIFO_WR_DATA_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE FIFO_WR_DATA_DATA = 0xffff;
        constexpr   int FIFO_WR_DATA_DATA_OFFSET = 0;
        constexpr   int FIFO_WR_DATA_DATA_RESET = 0x0;
        // Definitions for FCB_rev0::CHAN_RW_STAT
        constexpr  XDB::REG_ADDR_TYPE CHAN_RW_STAT = 0x628;
        constexpr   int  CHAN_RW_STAT_RTLGEN = 0;
        XDB__REG_STRING_TYPE  CHAN_RW_STAT_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE CHAN_RW_STAT_WRREQ_IN_MEAS = 0xff00;
        constexpr   int CHAN_RW_STAT_WRREQ_IN_MEAS_OFFSET = 8;
        constexpr   int CHAN_RW_STAT_WRREQ_IN_MEAS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CHAN_RW_STAT_RDREQ_IN_MEAS = 0xff;
        constexpr   int CHAN_RW_STAT_RDREQ_IN_MEAS_OFFSET = 0;
        constexpr   int CHAN_RW_STAT_RDREQ_IN_MEAS_RESET = 0x0;
        // Definitions for FCB_rev0::DEBUG_WR_FRAME
        constexpr  XDB::REG_ADDR_TYPE DEBUG_WR_FRAME = 0x62c;
        constexpr   int  DEBUG_WR_FRAME_RTLGEN = 0;
        XDB__REG_STRING_TYPE  DEBUG_WR_FRAME_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE DEBUG_WR_FRAME_H_DATA = 0xfff0000;
        constexpr   int DEBUG_WR_FRAME_H_DATA_OFFSET = 16;
        constexpr   int DEBUG_WR_FRAME_H_DATA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DEBUG_WR_FRAME_L_DATA = 0xffff;
        constexpr   int DEBUG_WR_FRAME_L_DATA_OFFSET = 0;
        constexpr   int DEBUG_WR_FRAME_L_DATA_RESET = 0x0;
        // Definitions for FCB_rev0::DEBUG_RD_FRAME
        constexpr  XDB::REG_ADDR_TYPE DEBUG_RD_FRAME = 0x630;
        constexpr   int  DEBUG_RD_FRAME_RTLGEN = 0;
        XDB__REG_STRING_TYPE  DEBUG_RD_FRAME_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE DEBUG_RD_FRAME_H_DATA = 0xfff0000;
        constexpr   int DEBUG_RD_FRAME_H_DATA_OFFSET = 16;
        constexpr   int DEBUG_RD_FRAME_H_DATA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DEBUG_RD_FRAME_L_DATA = 0xffff;
        constexpr   int DEBUG_RD_FRAME_L_DATA_OFFSET = 0;
        constexpr   int DEBUG_RD_FRAME_L_DATA_RESET = 0x0;
        // Definitions for FCB_rev0::MEAS_ACCU
        constexpr  XDB::REG_ADDR_TYPE MEAS_ACCU = 0x634;
        constexpr   int  MEAS_ACCU_RTLGEN = 0;
        constexpr   XDB::REG_MASK_TYPE MEAS_ACCU_MEAS_ERR = 0xe0000000;
        constexpr   int MEAS_ACCU_MEAS_ERR_OFFSET = 29;
        constexpr   int MEAS_ACCU_MEAS_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MEAS_ACCU_DAT = 0x1fffffff;
        constexpr   int MEAS_ACCU_DAT_OFFSET = 0;
        constexpr   int MEAS_ACCU_DAT_RESET = 0x0;
        // Definitions for FCB_rev0::MEAS_ACCU_P
        constexpr  XDB::REG_ADDR_TYPE MEAS_ACCU_P = 0x638;
        constexpr   int  MEAS_ACCU_P_RTLGEN = 0;
        constexpr   XDB::REG_MASK_TYPE MEAS_ACCU_P_NUM_WE = 0x8;
        constexpr   int MEAS_ACCU_P_NUM_WE_OFFSET = 3;
        constexpr   int MEAS_ACCU_P_NUM_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MEAS_ACCU_P_NUM = 0x7;
        constexpr   int MEAS_ACCU_P_NUM_OFFSET = 0;
        constexpr   int MEAS_ACCU_P_NUM_RESET = 0x0;
        // Definitions for FCB_rev0::VI_ADC_DATA
        constexpr  XDB::REG_ADDR_TYPE VI_ADC_DATA = 0x63c;
        XDB__REG_STRING_TYPE  VI_ADC_DATA_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE VI_ADC_DATA_VDATA = 0xffff0000;
        constexpr   int VI_ADC_DATA_VDATA_OFFSET = 16;
        constexpr   int VI_ADC_DATA_VDATA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VI_ADC_DATA_IDATA = 0xffff;
        constexpr   int VI_ADC_DATA_IDATA_OFFSET = 0;
        constexpr   int VI_ADC_DATA_IDATA_RESET = 0x0;
      // End Module FCB
      // Begin Module RELAY
        // Definitions for RELAY_rev0::RLY_CSR
        constexpr  XDB::REG_ADDR_TYPE RLY_CSR = 0x700;
        constexpr   XDB::REG_MASK_TYPE RLY_CSR_BUSY = 0x80000000;
        constexpr   int RLY_CSR_BUSY_OFFSET = 31;
        constexpr   int RLY_CSR_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RLY_CSR_TEST_SDO = 0x40000000;
        constexpr   int RLY_CSR_TEST_SDO_OFFSET = 30;
        constexpr   int RLY_CSR_TEST_SDO_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RLY_CSR_PDCD_L_WE = 0x8;
        constexpr   int RLY_CSR_PDCD_L_WE_OFFSET = 3;
        constexpr   int RLY_CSR_PDCD_L_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RLY_CSR_PDCD_L = 0x4;
        constexpr   int RLY_CSR_PDCD_L_OFFSET = 2;
        constexpr   int RLY_CSR_PDCD_L_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE RLY_CSR_SPLD_L_WE = 0x2;
        constexpr   int RLY_CSR_SPLD_L_WE_OFFSET = 1;
        constexpr   int RLY_CSR_SPLD_L_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RLY_CSR_SPLD_L = 0x1;
        constexpr   int RLY_CSR_SPLD_L_OFFSET = 0;
        constexpr   int RLY_CSR_SPLD_L_RESET = 0x1;
        // Definitions for RELAY_rev0::RLY
        constexpr  XDB::REG_ADDR_TYPE RLY = 0x704;
        constexpr   int  RLY_RTLGEN = 0;
        XDB__REG_STRING_TYPE  RLY_RESOURCES = "0-3";
        constexpr   XDB::REG_MASK_TYPE RLY_HHS_WE = 0x80000;
        constexpr   int RLY_HHS_WE_OFFSET = 19;
        constexpr   int RLY_HHS_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RLY_HHS = 0x40000;
        constexpr   int RLY_HHS_OFFSET = 18;
        constexpr   int RLY_HHS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RLY_LHS_WE = 0x20000;
        constexpr   int RLY_LHS_WE_OFFSET = 17;
        constexpr   int RLY_LHS_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RLY_LHS = 0x10000;
        constexpr   int RLY_LHS_OFFSET = 16;
        constexpr   int RLY_LHS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RLY_HFC_WE = 0x8000;
        constexpr   int RLY_HFC_WE_OFFSET = 15;
        constexpr   int RLY_HFC_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RLY_HFC = 0x4000;
        constexpr   int RLY_HFC_OFFSET = 14;
        constexpr   int RLY_HFC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RLY_LFC_WE = 0x2000;
        constexpr   int RLY_LFC_WE_OFFSET = 13;
        constexpr   int RLY_LFC_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RLY_LFC = 0x1000;
        constexpr   int RLY_LFC_OFFSET = 12;
        constexpr   int RLY_LFC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RLY_GC_WE = 0x800;
        constexpr   int RLY_GC_WE_OFFSET = 11;
        constexpr   int RLY_GC_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RLY_GC = 0x400;
        constexpr   int RLY_GC_OFFSET = 10;
        constexpr   int RLY_GC_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE RLY_RHS1_WE = 0x80;
        constexpr   int RLY_RHS1_WE_OFFSET = 7;
        constexpr   int RLY_RHS1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RLY_RHS1 = 0x40;
        constexpr   int RLY_RHS1_OFFSET = 6;
        constexpr   int RLY_RHS1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RLY_RLS1_WE = 0x20;
        constexpr   int RLY_RLS1_WE_OFFSET = 5;
        constexpr   int RLY_RLS1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RLY_RLS1 = 0x10;
        constexpr   int RLY_RLS1_OFFSET = 4;
        constexpr   int RLY_RLS1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RLY_FH1_WE = 0x8;
        constexpr   int RLY_FH1_WE_OFFSET = 3;
        constexpr   int RLY_FH1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RLY_FH1 = 0x4;
        constexpr   int RLY_FH1_OFFSET = 2;
        constexpr   int RLY_FH1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RLY_FL1_WE = 0x2;
        constexpr   int RLY_FL1_WE_OFFSET = 1;
        constexpr   int RLY_FL1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RLY_FL1 = 0x1;
        constexpr   int RLY_FL1_OFFSET = 0;
        constexpr   int RLY_FL1_RESET = 0x0;
        // Definitions for RELAY_rev0::RLY_I_SHARE
        constexpr  XDB::REG_ADDR_TYPE RLY_I_SHARE = 0x708;
        constexpr   XDB::REG_MASK_TYPE RLY_I_SHARE_CH1MSTR_WE = 0x20;
        constexpr   int RLY_I_SHARE_CH1MSTR_WE_OFFSET = 5;
        constexpr   int RLY_I_SHARE_CH1MSTR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RLY_I_SHARE_CH1MSTR = 0x18;
        constexpr   int RLY_I_SHARE_CH1MSTR_OFFSET = 3;
        constexpr   int RLY_I_SHARE_CH1MSTR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RLY_I_SHARE_CH2MSTR_WE = 0x4;
        constexpr   int RLY_I_SHARE_CH2MSTR_WE_OFFSET = 2;
        constexpr   int RLY_I_SHARE_CH2MSTR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RLY_I_SHARE_CH2MSTR = 0x3;
        constexpr   int RLY_I_SHARE_CH2MSTR_OFFSET = 0;
        constexpr   int RLY_I_SHARE_CH2MSTR_RESET = 0x0;
        // Definitions for RELAY_rev0::RLY_I_SHARE_ERR
        constexpr  XDB::REG_ADDR_TYPE RLY_I_SHARE_ERR = 0x70c;
        constexpr   XDB::REG_MASK_TYPE RLY_I_SHARE_ERR_CH2MSTR_ERR = 0x2;
        constexpr   int RLY_I_SHARE_ERR_CH2MSTR_ERR_OFFSET = 1;
        constexpr   int RLY_I_SHARE_ERR_CH2MSTR_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RLY_I_SHARE_ERR_CH1MSTR_ERR = 0x1;
        constexpr   int RLY_I_SHARE_ERR_CH1MSTR_ERR_OFFSET = 0;
        constexpr   int RLY_I_SHARE_ERR_CH1MSTR_ERR_RESET = 0x0;
        // Definitions for RELAY_rev0::RLY_LFC_DLY
        constexpr  XDB::REG_ADDR_TYPE RLY_LFC_DLY = 0x710;
        constexpr   XDB::REG_MASK_TYPE RLY_LFC_DLY_RLY_LFC_DLY_ST = 0xc;
        constexpr   int RLY_LFC_DLY_RLY_LFC_DLY_ST_OFFSET = 2;
        constexpr   int RLY_LFC_DLY_RLY_LFC_DLY_ST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RLY_LFC_DLY_RLY_LFC_DLY_EN = 0x3;
        constexpr   int RLY_LFC_DLY_RLY_LFC_DLY_EN_OFFSET = 0;
        constexpr   int RLY_LFC_DLY_RLY_LFC_DLY_EN_RESET = 0x0;
        // Definitions for RELAY_rev0::RLY_LFC_DELAY
        constexpr  XDB::REG_ADDR_TYPE RLY_LFC_DELAY = 0x714;
        constexpr   XDB::REG_MASK_TYPE RLY_LFC_DELAY_VAL = 0xffff;
        constexpr   int RLY_LFC_DELAY_VAL_OFFSET = 0;
        constexpr   int RLY_LFC_DELAY_VAL_RESET = 0x7a08;
        // Definitions for RELAY_rev0::DBG_IO_HSLS
        constexpr  XDB::REG_ADDR_TYPE DBG_IO_HSLS = 0x7ec;
        constexpr   int  DBG_IO_HSLS_RTLGEN = 0;
        XDB__REG_STRING_TYPE  DBG_IO_HSLS_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE DBG_IO_HSLS_LHS_CAL_WE = 0x80000000;
        constexpr   int DBG_IO_HSLS_LHS_CAL_WE_OFFSET = 31;
        constexpr   int DBG_IO_HSLS_LHS_CAL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_IO_HSLS_LHS_B_CAL = 0x40000000;
        constexpr   int DBG_IO_HSLS_LHS_B_CAL_OFFSET = 30;
        constexpr   int DBG_IO_HSLS_LHS_B_CAL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_IO_HSLS_LHS_A_CAL = 0x20000000;
        constexpr   int DBG_IO_HSLS_LHS_A_CAL_OFFSET = 29;
        constexpr   int DBG_IO_HSLS_LHS_A_CAL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_IO_HSLS_HHS_CAL_WE = 0x10000000;
        constexpr   int DBG_IO_HSLS_HHS_CAL_WE_OFFSET = 28;
        constexpr   int DBG_IO_HSLS_HHS_CAL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_IO_HSLS_HHS_B_CAL = 0x8000000;
        constexpr   int DBG_IO_HSLS_HHS_B_CAL_OFFSET = 27;
        constexpr   int DBG_IO_HSLS_HHS_B_CAL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_IO_HSLS_HHS_A_CAL = 0x4000000;
        constexpr   int DBG_IO_HSLS_HHS_A_CAL_OFFSET = 26;
        constexpr   int DBG_IO_HSLS_HHS_A_CAL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_IO_HSLS_LS_CAL_WE = 0x2000000;
        constexpr   int DBG_IO_HSLS_LS_CAL_WE_OFFSET = 25;
        constexpr   int DBG_IO_HSLS_LS_CAL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_IO_HSLS_LS_CAL = 0x1000000;
        constexpr   int DBG_IO_HSLS_LS_CAL_OFFSET = 24;
        constexpr   int DBG_IO_HSLS_LS_CAL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_IO_HSLS_HS_CAL_WE = 0x800000;
        constexpr   int DBG_IO_HSLS_HS_CAL_WE_OFFSET = 23;
        constexpr   int DBG_IO_HSLS_HS_CAL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_IO_HSLS_HS_CAL = 0x400000;
        constexpr   int DBG_IO_HSLS_HS_CAL_OFFSET = 22;
        constexpr   int DBG_IO_HSLS_HS_CAL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_IO_HSLS_GND_COMM_WE = 0x80000;
        constexpr   int DBG_IO_HSLS_GND_COMM_WE_OFFSET = 19;
        constexpr   int DBG_IO_HSLS_GND_COMM_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_IO_HSLS_GND_COMM = 0x40000;
        constexpr   int DBG_IO_HSLS_GND_COMM_OFFSET = 18;
        constexpr   int DBG_IO_HSLS_GND_COMM_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE DBG_IO_HSLS_HS_LS_WE = 0x20000;
        constexpr   int DBG_IO_HSLS_HS_LS_WE_OFFSET = 17;
        constexpr   int DBG_IO_HSLS_HS_LS_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_IO_HSLS_HS_LS = 0x10000;
        constexpr   int DBG_IO_HSLS_HS_LS_OFFSET = 16;
        constexpr   int DBG_IO_HSLS_HS_LS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_IO_HSLS_LHS_B_WE = 0x8000;
        constexpr   int DBG_IO_HSLS_LHS_B_WE_OFFSET = 15;
        constexpr   int DBG_IO_HSLS_LHS_B_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_IO_HSLS_LHS_B = 0x4000;
        constexpr   int DBG_IO_HSLS_LHS_B_OFFSET = 14;
        constexpr   int DBG_IO_HSLS_LHS_B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_IO_HSLS_LS_B_WE = 0x2000;
        constexpr   int DBG_IO_HSLS_LS_B_WE_OFFSET = 13;
        constexpr   int DBG_IO_HSLS_LS_B_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_IO_HSLS_LS_B = 0x1000;
        constexpr   int DBG_IO_HSLS_LS_B_OFFSET = 12;
        constexpr   int DBG_IO_HSLS_LS_B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_IO_HSLS_HHS_B_WE = 0x800;
        constexpr   int DBG_IO_HSLS_HHS_B_WE_OFFSET = 11;
        constexpr   int DBG_IO_HSLS_HHS_B_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_IO_HSLS_HHS_B = 0x400;
        constexpr   int DBG_IO_HSLS_HHS_B_OFFSET = 10;
        constexpr   int DBG_IO_HSLS_HHS_B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_IO_HSLS_HS_B_WE = 0x200;
        constexpr   int DBG_IO_HSLS_HS_B_WE_OFFSET = 9;
        constexpr   int DBG_IO_HSLS_HS_B_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_IO_HSLS_HS_B = 0x100;
        constexpr   int DBG_IO_HSLS_HS_B_OFFSET = 8;
        constexpr   int DBG_IO_HSLS_HS_B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_IO_HSLS_LHS_A_WE = 0x80;
        constexpr   int DBG_IO_HSLS_LHS_A_WE_OFFSET = 7;
        constexpr   int DBG_IO_HSLS_LHS_A_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_IO_HSLS_LHS_A = 0x40;
        constexpr   int DBG_IO_HSLS_LHS_A_OFFSET = 6;
        constexpr   int DBG_IO_HSLS_LHS_A_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_IO_HSLS_LS_A_WE = 0x20;
        constexpr   int DBG_IO_HSLS_LS_A_WE_OFFSET = 5;
        constexpr   int DBG_IO_HSLS_LS_A_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_IO_HSLS_LS_A = 0x10;
        constexpr   int DBG_IO_HSLS_LS_A_OFFSET = 4;
        constexpr   int DBG_IO_HSLS_LS_A_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_IO_HSLS_HHS_A_WE = 0x8;
        constexpr   int DBG_IO_HSLS_HHS_A_WE_OFFSET = 3;
        constexpr   int DBG_IO_HSLS_HHS_A_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_IO_HSLS_HHS_A = 0x4;
        constexpr   int DBG_IO_HSLS_HHS_A_OFFSET = 2;
        constexpr   int DBG_IO_HSLS_HHS_A_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_IO_HSLS_HS_A_WE = 0x2;
        constexpr   int DBG_IO_HSLS_HS_A_WE_OFFSET = 1;
        constexpr   int DBG_IO_HSLS_HS_A_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_IO_HSLS_HS_A = 0x1;
        constexpr   int DBG_IO_HSLS_HS_A_OFFSET = 0;
        constexpr   int DBG_IO_HSLS_HS_A_RESET = 0x0;
        // Definitions for RELAY_rev0::DBG_IO_HFLF
        constexpr  XDB::REG_ADDR_TYPE DBG_IO_HFLF = 0x7f0;
        constexpr   int  DBG_IO_HFLF_RTLGEN = 0;
        XDB__REG_STRING_TYPE  DBG_IO_HFLF_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE DBG_IO_HFLF_LF_CAL_WE = 0x80000000;
        constexpr   int DBG_IO_HFLF_LF_CAL_WE_OFFSET = 31;
        constexpr   int DBG_IO_HFLF_LF_CAL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_IO_HFLF_LF_CAL = 0x7e000000;
        constexpr   int DBG_IO_HFLF_LF_CAL_OFFSET = 25;
        constexpr   int DBG_IO_HFLF_LF_CAL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_IO_HFLF_HF_CAL_WE = 0x1000000;
        constexpr   int DBG_IO_HFLF_HF_CAL_WE_OFFSET = 24;
        constexpr   int DBG_IO_HFLF_HF_CAL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_IO_HFLF_HF_CAL = 0xfc0000;
        constexpr   int DBG_IO_HFLF_HF_CAL_OFFSET = 18;
        constexpr   int DBG_IO_HFLF_HF_CAL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_IO_HFLF_HFLF_B_WE = 0x20000;
        constexpr   int DBG_IO_HFLF_HFLF_B_WE_OFFSET = 17;
        constexpr   int DBG_IO_HFLF_HFLF_B_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_IO_HFLF_LF_B = 0x1e000;
        constexpr   int DBG_IO_HFLF_LF_B_OFFSET = 13;
        constexpr   int DBG_IO_HFLF_LF_B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_IO_HFLF_HF_B = 0x1e00;
        constexpr   int DBG_IO_HFLF_HF_B_OFFSET = 9;
        constexpr   int DBG_IO_HFLF_HF_B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_IO_HFLF_HFLF_A_WE = 0x100;
        constexpr   int DBG_IO_HFLF_HFLF_A_WE_OFFSET = 8;
        constexpr   int DBG_IO_HFLF_HFLF_A_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_IO_HFLF_LF_A = 0xf0;
        constexpr   int DBG_IO_HFLF_LF_A_OFFSET = 4;
        constexpr   int DBG_IO_HFLF_LF_A_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_IO_HFLF_HF_A = 0xf;
        constexpr   int DBG_IO_HFLF_HF_A_OFFSET = 0;
        constexpr   int DBG_IO_HFLF_HF_A_RESET = 0x0;
        // Definitions for RELAY_rev0::DBG_CAL_HSLS
        constexpr  XDB::REG_ADDR_TYPE DBG_CAL_HSLS = 0x7f4;
        constexpr   XDB::REG_MASK_TYPE DBG_CAL_HSLS_LS_CAL_30A_WE = 0x800000;
        constexpr   int DBG_CAL_HSLS_LS_CAL_30A_WE_OFFSET = 23;
        constexpr   int DBG_CAL_HSLS_LS_CAL_30A_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_CAL_HSLS_LS_CAL_30A = 0x400000;
        constexpr   int DBG_CAL_HSLS_LS_CAL_30A_OFFSET = 22;
        constexpr   int DBG_CAL_HSLS_LS_CAL_30A_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_CAL_HSLS_LS_CAL_5A_WE = 0x200000;
        constexpr   int DBG_CAL_HSLS_LS_CAL_5A_WE_OFFSET = 21;
        constexpr   int DBG_CAL_HSLS_LS_CAL_5A_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_CAL_HSLS_LS_CAL_5A = 0x100000;
        constexpr   int DBG_CAL_HSLS_LS_CAL_5A_OFFSET = 20;
        constexpr   int DBG_CAL_HSLS_LS_CAL_5A_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_CAL_HSLS_LS_CAL_500MA_WE = 0x80000;
        constexpr   int DBG_CAL_HSLS_LS_CAL_500MA_WE_OFFSET = 19;
        constexpr   int DBG_CAL_HSLS_LS_CAL_500MA_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_CAL_HSLS_LS_CAL_500MA = 0x40000;
        constexpr   int DBG_CAL_HSLS_LS_CAL_500MA_OFFSET = 18;
        constexpr   int DBG_CAL_HSLS_LS_CAL_500MA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_CAL_HSLS_LS_CAL_50MA_WE = 0x20000;
        constexpr   int DBG_CAL_HSLS_LS_CAL_50MA_WE_OFFSET = 17;
        constexpr   int DBG_CAL_HSLS_LS_CAL_50MA_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_CAL_HSLS_LS_CAL_50MA = 0x10000;
        constexpr   int DBG_CAL_HSLS_LS_CAL_50MA_OFFSET = 16;
        constexpr   int DBG_CAL_HSLS_LS_CAL_50MA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_CAL_HSLS_HS_CAL_30A_WE = 0x8000;
        constexpr   int DBG_CAL_HSLS_HS_CAL_30A_WE_OFFSET = 15;
        constexpr   int DBG_CAL_HSLS_HS_CAL_30A_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_CAL_HSLS_HS_CAL_30A = 0x4000;
        constexpr   int DBG_CAL_HSLS_HS_CAL_30A_OFFSET = 14;
        constexpr   int DBG_CAL_HSLS_HS_CAL_30A_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_CAL_HSLS_HS_CAL_5A_WE = 0x2000;
        constexpr   int DBG_CAL_HSLS_HS_CAL_5A_WE_OFFSET = 13;
        constexpr   int DBG_CAL_HSLS_HS_CAL_5A_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_CAL_HSLS_HS_CAL_5A = 0x1000;
        constexpr   int DBG_CAL_HSLS_HS_CAL_5A_OFFSET = 12;
        constexpr   int DBG_CAL_HSLS_HS_CAL_5A_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_CAL_HSLS_HS_CAL_500MA_WE = 0x800;
        constexpr   int DBG_CAL_HSLS_HS_CAL_500MA_WE_OFFSET = 11;
        constexpr   int DBG_CAL_HSLS_HS_CAL_500MA_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_CAL_HSLS_HS_CAL_500MA = 0x400;
        constexpr   int DBG_CAL_HSLS_HS_CAL_500MA_OFFSET = 10;
        constexpr   int DBG_CAL_HSLS_HS_CAL_500MA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_CAL_HSLS_HS_CAL_50MA_WE = 0x200;
        constexpr   int DBG_CAL_HSLS_HS_CAL_50MA_WE_OFFSET = 9;
        constexpr   int DBG_CAL_HSLS_HS_CAL_50MA_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_CAL_HSLS_HS_CAL_50MA = 0x100;
        constexpr   int DBG_CAL_HSLS_HS_CAL_50MA_OFFSET = 8;
        constexpr   int DBG_CAL_HSLS_HS_CAL_50MA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_CAL_HSLS_HS_CAL_5MA_WE = 0x80;
        constexpr   int DBG_CAL_HSLS_HS_CAL_5MA_WE_OFFSET = 7;
        constexpr   int DBG_CAL_HSLS_HS_CAL_5MA_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_CAL_HSLS_HS_CAL_5MA = 0x40;
        constexpr   int DBG_CAL_HSLS_HS_CAL_5MA_OFFSET = 6;
        constexpr   int DBG_CAL_HSLS_HS_CAL_5MA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_CAL_HSLS_HS_CAL_500UA_WE = 0x20;
        constexpr   int DBG_CAL_HSLS_HS_CAL_500UA_WE_OFFSET = 5;
        constexpr   int DBG_CAL_HSLS_HS_CAL_500UA_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_CAL_HSLS_HS_CAL_500UA = 0x10;
        constexpr   int DBG_CAL_HSLS_HS_CAL_500UA_OFFSET = 4;
        constexpr   int DBG_CAL_HSLS_HS_CAL_500UA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_CAL_HSLS_HS_CAL_50UA_WE = 0x8;
        constexpr   int DBG_CAL_HSLS_HS_CAL_50UA_WE_OFFSET = 3;
        constexpr   int DBG_CAL_HSLS_HS_CAL_50UA_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_CAL_HSLS_HS_CAL_50UA = 0x4;
        constexpr   int DBG_CAL_HSLS_HS_CAL_50UA_OFFSET = 2;
        constexpr   int DBG_CAL_HSLS_HS_CAL_50UA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_CAL_HSLS_HS_CAL_5UA_WE = 0x2;
        constexpr   int DBG_CAL_HSLS_HS_CAL_5UA_WE_OFFSET = 1;
        constexpr   int DBG_CAL_HSLS_HS_CAL_5UA_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_CAL_HSLS_HS_CAL_5UA = 0x1;
        constexpr   int DBG_CAL_HSLS_HS_CAL_5UA_OFFSET = 0;
        constexpr   int DBG_CAL_HSLS_HS_CAL_5UA_RESET = 0x0;
        // Definitions for RELAY_rev0::DBG_CAL_HFLF
        constexpr  XDB::REG_ADDR_TYPE DBG_CAL_HFLF = 0x7f8;
        constexpr   XDB::REG_MASK_TYPE DBG_CAL_HFLF_GND_CAL_WE = 0x100000;
        constexpr   int DBG_CAL_HFLF_GND_CAL_WE_OFFSET = 20;
        constexpr   int DBG_CAL_HFLF_GND_CAL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_CAL_HFLF_GND_CAL = 0x80000;
        constexpr   int DBG_CAL_HFLF_GND_CAL_OFFSET = 19;
        constexpr   int DBG_CAL_HFLF_GND_CAL_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE DBG_CAL_HFLF_HF_CAL_30A_WE = 0x40000;
        constexpr   int DBG_CAL_HFLF_HF_CAL_30A_WE_OFFSET = 18;
        constexpr   int DBG_CAL_HFLF_HF_CAL_30A_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_CAL_HFLF_HF_CAL_30A = 0x3c000;
        constexpr   int DBG_CAL_HFLF_HF_CAL_30A_OFFSET = 14;
        constexpr   int DBG_CAL_HFLF_HF_CAL_30A_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_CAL_HFLF_HF_CAL_5A_WE = 0x2000;
        constexpr   int DBG_CAL_HFLF_HF_CAL_5A_WE_OFFSET = 13;
        constexpr   int DBG_CAL_HFLF_HF_CAL_5A_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_CAL_HFLF_HF_CAL_5A = 0x1000;
        constexpr   int DBG_CAL_HFLF_HF_CAL_5A_OFFSET = 12;
        constexpr   int DBG_CAL_HFLF_HF_CAL_5A_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_CAL_HFLF_HF_CAL_500MA_WE = 0x800;
        constexpr   int DBG_CAL_HFLF_HF_CAL_500MA_WE_OFFSET = 11;
        constexpr   int DBG_CAL_HFLF_HF_CAL_500MA_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_CAL_HFLF_HF_CAL_500MA = 0x400;
        constexpr   int DBG_CAL_HFLF_HF_CAL_500MA_OFFSET = 10;
        constexpr   int DBG_CAL_HFLF_HF_CAL_500MA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_CAL_HFLF_HF_CAL_50MA_WE = 0x200;
        constexpr   int DBG_CAL_HFLF_HF_CAL_50MA_WE_OFFSET = 9;
        constexpr   int DBG_CAL_HFLF_HF_CAL_50MA_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_CAL_HFLF_HF_CAL_50MA = 0x100;
        constexpr   int DBG_CAL_HFLF_HF_CAL_50MA_OFFSET = 8;
        constexpr   int DBG_CAL_HFLF_HF_CAL_50MA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_CAL_HFLF_HF_CAL_5MA_WE = 0x80;
        constexpr   int DBG_CAL_HFLF_HF_CAL_5MA_WE_OFFSET = 7;
        constexpr   int DBG_CAL_HFLF_HF_CAL_5MA_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_CAL_HFLF_HF_CAL_5MA = 0x40;
        constexpr   int DBG_CAL_HFLF_HF_CAL_5MA_OFFSET = 6;
        constexpr   int DBG_CAL_HFLF_HF_CAL_5MA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_CAL_HFLF_HF_CAL_500UA_WE = 0x20;
        constexpr   int DBG_CAL_HFLF_HF_CAL_500UA_WE_OFFSET = 5;
        constexpr   int DBG_CAL_HFLF_HF_CAL_500UA_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_CAL_HFLF_HF_CAL_500UA = 0x10;
        constexpr   int DBG_CAL_HFLF_HF_CAL_500UA_OFFSET = 4;
        constexpr   int DBG_CAL_HFLF_HF_CAL_500UA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_CAL_HFLF_HF_CAL_50UA_WE = 0x8;
        constexpr   int DBG_CAL_HFLF_HF_CAL_50UA_WE_OFFSET = 3;
        constexpr   int DBG_CAL_HFLF_HF_CAL_50UA_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_CAL_HFLF_HF_CAL_50UA = 0x4;
        constexpr   int DBG_CAL_HFLF_HF_CAL_50UA_OFFSET = 2;
        constexpr   int DBG_CAL_HFLF_HF_CAL_50UA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_CAL_HFLF_HF_CAL_5UA_WE = 0x2;
        constexpr   int DBG_CAL_HFLF_HF_CAL_5UA_WE_OFFSET = 1;
        constexpr   int DBG_CAL_HFLF_HF_CAL_5UA_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_CAL_HFLF_HF_CAL_5UA = 0x1;
        constexpr   int DBG_CAL_HFLF_HF_CAL_5UA_OFFSET = 0;
        constexpr   int DBG_CAL_HFLF_HF_CAL_5UA_RESET = 0x0;
        // Definitions for RELAY_rev0::DBG_RLY_TEST
        constexpr  XDB::REG_ADDR_TYPE DBG_RLY_TEST = 0x7fc;
        constexpr   XDB::REG_MASK_TYPE DBG_RLY_TEST_RD_CAL_TEST_4 = 0x30000000;
        constexpr   int DBG_RLY_TEST_RD_CAL_TEST_4_OFFSET = 28;
        constexpr   int DBG_RLY_TEST_RD_CAL_TEST_4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_RLY_TEST_RD_CAL_TEST_3 = 0xc000000;
        constexpr   int DBG_RLY_TEST_RD_CAL_TEST_3_OFFSET = 26;
        constexpr   int DBG_RLY_TEST_RD_CAL_TEST_3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_RLY_TEST_RD_CAL_TEST_2 = 0x3000000;
        constexpr   int DBG_RLY_TEST_RD_CAL_TEST_2_OFFSET = 24;
        constexpr   int DBG_RLY_TEST_RD_CAL_TEST_2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_RLY_TEST_RD_CAL_TEST_1 = 0xc00000;
        constexpr   int DBG_RLY_TEST_RD_CAL_TEST_1_OFFSET = 22;
        constexpr   int DBG_RLY_TEST_RD_CAL_TEST_1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_RLY_TEST_RD_IO_TEST_11 = 0x300000;
        constexpr   int DBG_RLY_TEST_RD_IO_TEST_11_OFFSET = 20;
        constexpr   int DBG_RLY_TEST_RD_IO_TEST_11_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_RLY_TEST_RD_IO_TEST_10 = 0xc0000;
        constexpr   int DBG_RLY_TEST_RD_IO_TEST_10_OFFSET = 18;
        constexpr   int DBG_RLY_TEST_RD_IO_TEST_10_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_RLY_TEST_RD_IO_TEST_9 = 0x30000;
        constexpr   int DBG_RLY_TEST_RD_IO_TEST_9_OFFSET = 16;
        constexpr   int DBG_RLY_TEST_RD_IO_TEST_9_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_RLY_TEST_RD_IO_TEST_8 = 0xc000;
        constexpr   int DBG_RLY_TEST_RD_IO_TEST_8_OFFSET = 14;
        constexpr   int DBG_RLY_TEST_RD_IO_TEST_8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_RLY_TEST_RD_IO_TEST_7 = 0x3000;
        constexpr   int DBG_RLY_TEST_RD_IO_TEST_7_OFFSET = 12;
        constexpr   int DBG_RLY_TEST_RD_IO_TEST_7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_RLY_TEST_RD_IO_TEST_6 = 0xc00;
        constexpr   int DBG_RLY_TEST_RD_IO_TEST_6_OFFSET = 10;
        constexpr   int DBG_RLY_TEST_RD_IO_TEST_6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_RLY_TEST_RD_IO_TEST_5 = 0x300;
        constexpr   int DBG_RLY_TEST_RD_IO_TEST_5_OFFSET = 8;
        constexpr   int DBG_RLY_TEST_RD_IO_TEST_5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_RLY_TEST_RD_IO_TEST_4 = 0xc0;
        constexpr   int DBG_RLY_TEST_RD_IO_TEST_4_OFFSET = 6;
        constexpr   int DBG_RLY_TEST_RD_IO_TEST_4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_RLY_TEST_RD_IO_TEST_3 = 0x30;
        constexpr   int DBG_RLY_TEST_RD_IO_TEST_3_OFFSET = 4;
        constexpr   int DBG_RLY_TEST_RD_IO_TEST_3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_RLY_TEST_RD_IO_TEST_2 = 0xc;
        constexpr   int DBG_RLY_TEST_RD_IO_TEST_2_OFFSET = 2;
        constexpr   int DBG_RLY_TEST_RD_IO_TEST_2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_RLY_TEST_RD_IO_TEST_1 = 0x3;
        constexpr   int DBG_RLY_TEST_RD_IO_TEST_1_OFFSET = 0;
        constexpr   int DBG_RLY_TEST_RD_IO_TEST_1_RESET = 0x0;
      // End Module RELAY
      // Begin Module MEAS
        // Definitions for MEAS_rev0::DIG_CSR
        constexpr  XDB::REG_ADDR_TYPE DIG_CSR = 0x800;
        XDB__REG_STRING_TYPE  DIG_CSR_EXCLUDE = "'ARM EN'";
        XDB__REG_STRING_TYPE  DIG_CSR_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE DIG_CSR_CLR_SAMPLE_CNT = 0x80000000;
        constexpr   int DIG_CSR_CLR_SAMPLE_CNT_OFFSET = 31;
        constexpr   int DIG_CSR_CLR_SAMPLE_CNT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_CSR_CAL_BYPASS_WE = 0x40000000;
        constexpr   int DIG_CSR_CAL_BYPASS_WE_OFFSET = 30;
        constexpr   int DIG_CSR_CAL_BYPASS_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_CSR_CAL_BYPASS = 0x20000000;
        constexpr   int DIG_CSR_CAL_BYPASS_OFFSET = 29;
        constexpr   int DIG_CSR_CAL_BYPASS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_CSR_ARM_WE = 0x10000000;
        constexpr   int DIG_CSR_ARM_WE_OFFSET = 28;
        constexpr   int DIG_CSR_ARM_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_CSR_ARM = 0x8000000;
        constexpr   int DIG_CSR_ARM_OFFSET = 27;
        constexpr   int DIG_CSR_ARM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_CSR_EN_WE = 0x4000000;
        constexpr   int DIG_CSR_EN_WE_OFFSET = 26;
        constexpr   int DIG_CSR_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_CSR_EN = 0x3000000;
        constexpr   int DIG_CSR_EN_OFFSET = 24;
        constexpr   int DIG_CSR_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_CSR_TR_WE = 0x800000;
        constexpr   int DIG_CSR_TR_WE_OFFSET = 23;
        constexpr   int DIG_CSR_TR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_CSR_TRE = 0x400000;
        constexpr   int DIG_CSR_TRE_OFFSET = 22;
        constexpr   int DIG_CSR_TRE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_CSR_TR = 0x380000;
        constexpr   int DIG_CSR_TR_OFFSET = 19;
        constexpr   int DIG_CSR_TR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_CSR_COUNT_WE = 0x40000;
        constexpr   int DIG_CSR_COUNT_WE_OFFSET = 18;
        constexpr   int DIG_CSR_COUNT_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_CSR_COUNT = 0x3ffff;
        constexpr   int DIG_CSR_COUNT_OFFSET = 0;
        constexpr   int DIG_CSR_COUNT_RESET = 0x1;
        // Definitions for MEAS_rev0::DIG_START
        constexpr  XDB::REG_ADDR_TYPE DIG_START = 0x804;
        XDB__REG_STRING_TYPE  DIG_START_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE DIG_START_DLY = 0x3ffff;
        constexpr   int DIG_START_DLY_OFFSET = 0;
        constexpr   int DIG_START_DLY_RESET = 0x0;
        // Definitions for MEAS_rev0::DIG_STEP
        constexpr  XDB::REG_ADDR_TYPE DIG_STEP = 0x808;
        XDB__REG_STRING_TYPE  DIG_STEP_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE DIG_STEP_STEP_WE = 0x800000;
        constexpr   int DIG_STEP_STEP_WE_OFFSET = 23;
        constexpr   int DIG_STEP_STEP_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_STEP_STEP = 0x400000;
        constexpr   int DIG_STEP_STEP_OFFSET = 22;
        constexpr   int DIG_STEP_STEP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_STEP_DLY_WE = 0x200000;
        constexpr   int DIG_STEP_DLY_WE_OFFSET = 21;
        constexpr   int DIG_STEP_DLY_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_STEP_DLY = 0x1fffff;
        constexpr   int DIG_STEP_DLY_OFFSET = 0;
        constexpr   int DIG_STEP_DLY_RESET = 0x0;
        // Definitions for MEAS_rev0::DIG_AVG
        constexpr  XDB::REG_ADDR_TYPE DIG_AVG = 0x80c;
        XDB__REG_STRING_TYPE  DIG_AVG_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE DIG_AVG_COUNT = 0xfff;
        constexpr   int DIG_AVG_COUNT_OFFSET = 0;
        constexpr   int DIG_AVG_COUNT_RESET = 0x0;
        // Definitions for MEAS_rev0::DIG_MV_DATA
        constexpr  XDB::REG_ADDR_TYPE DIG_MV_DATA = 0x810;
        constexpr   int  DIG_MV_DATA_RTLGEN = 0;
        XDB__REG_STRING_TYPE  DIG_MV_DATA_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE DIG_MV_DATA_OVF_UNF = 0x80000000;
        constexpr   int DIG_MV_DATA_OVF_UNF_OFFSET = 31;
        constexpr   int DIG_MV_DATA_OVF_UNF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_MV_DATA_SMP_OVF_UNF = 0x40000000;
        constexpr   int DIG_MV_DATA_SMP_OVF_UNF_OFFSET = 30;
        constexpr   int DIG_MV_DATA_SMP_OVF_UNF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_MV_DATA_DATA = 0x3fffffff;
        constexpr   int DIG_MV_DATA_DATA_OFFSET = 0;
        constexpr   int DIG_MV_DATA_DATA_RESET = 0x0;
        XDB__REG_STRING_TYPE DIG_MV_DATA_DATA_MODE = "2s-Comp";
        XDB__REG_STRING_TYPE DIG_MV_DATA_DATA_RANGE[] = {"M100MV", "M1V", "M2P5V", "M5V", "M10V", "M25V", "M60V", 0};
        constexpr   double DIG_MV_DATA_DATA_LSB = 3.8147e-6;
        constexpr   double DIG_MV_DATA_DATA_LSB_arr[] = {3.8147e-6, 38.1470e-6, 96.9428e-6, 195.6255e-6, 381.4697e-6, 969.4275e-6, 2.2980e-3};
        // Definitions for MEAS_rev0::DIG_MI_DATA
        constexpr  XDB::REG_ADDR_TYPE DIG_MI_DATA = 0x814;
        constexpr   int  DIG_MI_DATA_RTLGEN = 0;
        XDB__REG_STRING_TYPE  DIG_MI_DATA_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE DIG_MI_DATA_OVF_UNF = 0x80000000;
        constexpr   int DIG_MI_DATA_OVF_UNF_OFFSET = 31;
        constexpr   int DIG_MI_DATA_OVF_UNF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_MI_DATA_SMP_OVF_UNF = 0x40000000;
        constexpr   int DIG_MI_DATA_SMP_OVF_UNF_OFFSET = 30;
        constexpr   int DIG_MI_DATA_SMP_OVF_UNF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_MI_DATA_DATA = 0x3fffffff;
        constexpr   int DIG_MI_DATA_DATA_OFFSET = 0;
        constexpr   int DIG_MI_DATA_DATA_RESET = 0x0;
        XDB__REG_STRING_TYPE DIG_MI_DATA_DATA_MODE = "2s-Comp";
        XDB__REG_STRING_TYPE DIG_MI_DATA_DATA_RANGE[] = {"M5UA", "M50UA", "M500UA", "M5MA", "M50MA", "M500MA", "M5A", "M30A", 0};
        constexpr   double DIG_MI_DATA_DATA_LSB = 188.9422e-12;
        constexpr   double DIG_MI_DATA_DATA_LSB_arr[] = {188.9422e-12, 1.8894e-9, 18.8961e-9, 189.1293e-9, 1.9083e-6, 19.0831e-6, 190.8314e-6, 1.1427e-3};
        // Definitions for MEAS_rev0::SAMPLE_CNT
        constexpr  XDB::REG_ADDR_TYPE SAMPLE_CNT = 0x818;
        constexpr   int  SAMPLE_CNT_RTLGEN = 0;
        XDB__REG_STRING_TYPE  SAMPLE_CNT_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE SAMPLE_CNT_DIG_TR_ERR = 0xc0000000;
        constexpr   int SAMPLE_CNT_DIG_TR_ERR_OFFSET = 30;
        constexpr   XDB::REG_MASK_TYPE SAMPLE_CNT_VAL = 0x7ffff;
        constexpr   int SAMPLE_CNT_VAL_OFFSET = 0;
        constexpr   int SAMPLE_CNT_VAL_RESET = 0x0;
        // Definitions for MEAS_rev0::COEFF_CAL
        constexpr  XDB::REG_ADDR_TYPE COEFF_CAL = 0x81c;
        constexpr   int  COEFF_CAL_RTLGEN = 0;
        XDB__REG_STRING_TYPE  COEFF_CAL_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE COEFF_CAL_CALDAT = 0xffff;
        constexpr   int COEFF_CAL_CALDAT_OFFSET = 0;
        XDB__REG_STRING_TYPE COEFF_CAL_CALDAT_MODE = "2s-Comp";
        XDB__REG_STRING_TYPE COEFF_CAL_CALDAT_RANGE[] = {"M100MV", "M1V", "M2P5V", "M5V", "M10V", "M25V", "M60V", "M5UA", "M50UA", "M500UA", "M5MA", "M50MA", "M500MA", "M5A", "M30A", 0};
        constexpr   double COEFF_CAL_CALDAT_LSB = 3.8147e-6;
        constexpr   double COEFF_CAL_CALDAT_LSB_arr[] = {3.8147e-6, 38.1470e-6, 96.9428e-6, 195.6255e-6, 381.4697e-6, 969.4275e-6, 2.2980e-3, 188.9422e-12, 1.8894e-9, 18.8961e-9, 189.1293e-9, 1.9083e-6, 19.0831e-6, 190.8314e-6, 1.1427e-3};
        // Definitions for MEAS_rev0::COEFF_CAL_P
        constexpr  XDB::REG_ADDR_TYPE COEFF_CAL_P = 0x820;
        XDB__REG_STRING_TYPE  COEFF_CAL_P_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE COEFF_CAL_P_PTR = 0x1ff;
        constexpr   int COEFF_CAL_P_PTR_OFFSET = 0;
        constexpr   int COEFF_CAL_P_PTR_RESET = 0x0;
        // Definitions for MEAS_rev0::DIG_ID
        constexpr  XDB::REG_ADDR_TYPE DIG_ID = 0x824;
        XDB__REG_STRING_TYPE  DIG_ID_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE DIG_ID_ID = 0xfffff;
        constexpr   int DIG_ID_ID_OFFSET = 0;
        constexpr   int DIG_ID_ID_RESET = 0x0;
        // Definitions for MEAS_rev0::TM_CMPH
        constexpr  XDB::REG_ADDR_TYPE TM_CMPH = 0x828;
        XDB__REG_STRING_TYPE  TM_CMPH_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE TM_CMPH_MVMI_WE = 0x40000;
        constexpr   int TM_CMPH_MVMI_WE_OFFSET = 18;
        constexpr   XDB::REG_MASK_TYPE TM_CMPH_MVMI = 0x20000;
        constexpr   int TM_CMPH_MVMI_OFFSET = 17;
        constexpr   int TM_CMPH_MVMI_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TM_CMPH_VAL_WE = 0x10000;
        constexpr   int TM_CMPH_VAL_WE_OFFSET = 16;
        constexpr   XDB::REG_MASK_TYPE TM_CMPH_VAL = 0xffff;
        constexpr   int TM_CMPH_VAL_OFFSET = 0;
        constexpr   int TM_CMPH_VAL_RESET = 0x0;
        XDB__REG_STRING_TYPE TM_CMPH_VAL_MODE = "2s-comp";
        // Definitions for MEAS_rev0::TM_CMPL
        constexpr  XDB::REG_ADDR_TYPE TM_CMPL = 0x82c;
        XDB__REG_STRING_TYPE  TM_CMPL_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE TM_CMPL_MVMI_WE = 0x40000;
        constexpr   int TM_CMPL_MVMI_WE_OFFSET = 18;
        constexpr   XDB::REG_MASK_TYPE TM_CMPL_MVMI = 0x20000;
        constexpr   int TM_CMPL_MVMI_OFFSET = 17;
        constexpr   int TM_CMPL_MVMI_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TM_CMPL_VAL_WE = 0x10000;
        constexpr   int TM_CMPL_VAL_WE_OFFSET = 16;
        constexpr   XDB::REG_MASK_TYPE TM_CMPL_VAL = 0xffff;
        constexpr   int TM_CMPL_VAL_OFFSET = 0;
        constexpr   int TM_CMPL_VAL_RESET = 0x0;
        XDB__REG_STRING_TYPE TM_CMPL_VAL_MODE = "2s-comp";
        // Definitions for MEAS_rev0::ACT_SETTLE
        constexpr  XDB::REG_ADDR_TYPE ACT_SETTLE = 0x830;
        XDB__REG_STRING_TYPE  ACT_SETTLE_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE ACT_SETTLE_TIMEOUT = 0x80000000;
        constexpr   int ACT_SETTLE_TIMEOUT_OFFSET = 31;
        constexpr   int ACT_SETTLE_TIMEOUT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ACT_SETTLE_VAL = 0x3fff;
        constexpr   int ACT_SETTLE_VAL_OFFSET = 0;
        constexpr   int ACT_SETTLE_VAL_RESET = 0x14;
        // Definitions for MEAS_rev0::SETTLE_CTL
        constexpr  XDB::REG_ADDR_TYPE SETTLE_CTL = 0x834;
        constexpr   int  SETTLE_CTL_RTLGEN = 0;
        XDB__REG_STRING_TYPE  SETTLE_CTL_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE SETTLE_CTL_CAPTURE_EN_WE = 0x80000000;
        constexpr   int SETTLE_CTL_CAPTURE_EN_WE_OFFSET = 31;
        constexpr   int SETTLE_CTL_CAPTURE_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SETTLE_CTL_CAPTURE_EN = 0x40000000;
        constexpr   int SETTLE_CTL_CAPTURE_EN_OFFSET = 30;
        constexpr   int SETTLE_CTL_CAPTURE_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SETTLE_CTL_RANGE_ERR = 0x2000;
        constexpr   int SETTLE_CTL_RANGE_ERR_OFFSET = 13;
        constexpr   int SETTLE_CTL_RANGE_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SETTLE_CTL_NWPS = 0x1ffe;
        constexpr   int SETTLE_CTL_NWPS_OFFSET = 1;
        constexpr   int SETTLE_CTL_NWPS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SETTLE_CTL_CAPTURE_COMPLETE = 0x1;
        constexpr   int SETTLE_CTL_CAPTURE_COMPLETE_OFFSET = 0;
        constexpr   int SETTLE_CTL_CAPTURE_COMPLETE_RESET = 0x0;
        // Definitions for MEAS_rev0::DBG_SETTLE
        constexpr  XDB::REG_ADDR_TYPE DBG_SETTLE = 0x8f0;
        XDB__REG_STRING_TYPE  DBG_SETTLE_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE DBG_SETTLE_VAL = 0xffffffff;
        constexpr   int DBG_SETTLE_VAL_OFFSET = 0;
        constexpr   int DBG_SETTLE_VAL_RESET = 0x0;
        // Definitions for MEAS_rev0::DBG_SETTLE_PREV
        constexpr  XDB::REG_ADDR_TYPE DBG_SETTLE_PREV = 0x8f4;
        XDB__REG_STRING_TYPE  DBG_SETTLE_PREV_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE DBG_SETTLE_PREV_VAL = 0xffffffff;
        constexpr   int DBG_SETTLE_PREV_VAL_OFFSET = 0;
        constexpr   int DBG_SETTLE_PREV_VAL_RESET = 0x0;
      // End Module MEAS
      // Begin Module DDR
        // Definitions for DDR_rev0::DDR_BIST_CSR
        constexpr  XDB::REG_ADDR_TYPE DDR_BIST_CSR = 0x900;
        constexpr   int  DDR_BIST_CSR_RTLGEN = 0;
        constexpr   XDB::REG_MASK_TYPE DDR_BIST_CSR_EDAT_PTR_WE = 0x200;
        constexpr   int DDR_BIST_CSR_EDAT_PTR_WE_OFFSET = 9;
        constexpr   XDB::REG_MASK_TYPE DDR_BIST_CSR_EDAT_PTR = 0x180;
        constexpr   int DDR_BIST_CSR_EDAT_PTR_OFFSET = 7;
        constexpr   int DDR_BIST_CSR_EDAT_PTR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DDR_BIST_CSR_ERR = 0x10;
        constexpr   int DDR_BIST_CSR_ERR_OFFSET = 4;
        constexpr   int DDR_BIST_CSR_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DDR_BIST_CSR_DAT_SEL_WE = 0x8;
        constexpr   int DDR_BIST_CSR_DAT_SEL_WE_OFFSET = 3;
        constexpr   int DDR_BIST_CSR_DAT_SEL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DDR_BIST_CSR_DAT_SEL = 0x6;
        constexpr   int DDR_BIST_CSR_DAT_SEL_OFFSET = 1;
        constexpr   int DDR_BIST_CSR_DAT_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DDR_BIST_CSR_START = 0x1;
        constexpr   int DDR_BIST_CSR_START_OFFSET = 0;
        constexpr   int DDR_BIST_CSR_START_RESET = 0x1;
        // Definitions for DDR_rev0::DDR_BIST_DPTH
        constexpr  XDB::REG_ADDR_TYPE DDR_BIST_DPTH = 0x904;
        constexpr   int  DDR_BIST_DPTH_RTLGEN = 0;
        constexpr   XDB::REG_MASK_TYPE DDR_BIST_DPTH_DEPTH = 0xfffffff;
        constexpr   int DDR_BIST_DPTH_DEPTH_OFFSET = 0;
        constexpr   int DDR_BIST_DPTH_DEPTH_RESET = 0x7fffff8;
        // Definitions for DDR_rev0::DDR_BIST_EADR
        constexpr  XDB::REG_ADDR_TYPE DDR_BIST_EADR = 0x908;
        constexpr   int  DDR_BIST_EADR_RTLGEN = 0;
        constexpr   XDB::REG_MASK_TYPE DDR_BIST_EADR_ADDR = 0xfffffff;
        constexpr   int DDR_BIST_EADR_ADDR_OFFSET = 0;
        constexpr   int DDR_BIST_EADR_ADDR_RESET = 0x0;
        // Definitions for DDR_rev0::DDR_BIST_EDAT
        constexpr  XDB::REG_ADDR_TYPE DDR_BIST_EDAT = 0x90c;
        constexpr   int  DDR_BIST_EDAT_RTLGEN = 0;
        constexpr   XDB::REG_MASK_TYPE DDR_BIST_EDAT_BITS = 0xffffffff;
        constexpr   int DDR_BIST_EDAT_BITS_OFFSET = 0;
        constexpr   int DDR_BIST_EDAT_BITS_RESET = 0x0;
        // Definitions for DDR_rev0::RDSIZE
        constexpr  XDB::REG_ADDR_TYPE RDSIZE = 0x910;
        constexpr   XDB::REG_MASK_TYPE RDSIZE_ENABLE_WE = 0x80000000;
        constexpr   int RDSIZE_ENABLE_WE_OFFSET = 31;
        constexpr   XDB::REG_MASK_TYPE RDSIZE_ENABLE = 0x40000000;
        constexpr   int RDSIZE_ENABLE_OFFSET = 30;
        constexpr   int RDSIZE_ENABLE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RDSIZE_VAL_WE = 0x20000000;
        constexpr   int RDSIZE_VAL_WE_OFFSET = 29;
        constexpr   XDB::REG_MASK_TYPE RDSIZE_VAL = 0x1fffffff;
        constexpr   int RDSIZE_VAL_OFFSET = 0;
        constexpr   int RDSIZE_VAL_RESET = 0x0;
        // Definitions for DDR_rev0::DDRDAT
        constexpr  XDB::REG_ADDR_TYPE DDRDAT = 0x914;
        constexpr   int  DDRDAT_RTLGEN = 0;
        constexpr   XDB::REG_MASK_TYPE DDRDAT_VAL = 0xffffffff;
        constexpr   int DDRDAT_VAL_OFFSET = 0;
        constexpr   int DDRDAT_VAL_RESET = 0x0;
        // Definitions for DDR_rev0::DDRDAT_P
        constexpr  XDB::REG_ADDR_TYPE DDRDAT_P = 0x918;
        constexpr   int  DDRDAT_P_RTLGEN = 0;
        constexpr   XDB::REG_MASK_TYPE DDRDAT_P_ADR = 0x1ffffff;
        constexpr   int DDRDAT_P_ADR_OFFSET = 0;
        constexpr   int DDRDAT_P_ADR_RESET = 0x0;
        // Definitions for DDR_rev0::DDR_CH_OFFSET
        constexpr  XDB::REG_ADDR_TYPE DDR_CH_OFFSET = 0x91c;
        constexpr   XDB::REG_MASK_TYPE DDR_CH_OFFSET_OFFSET = 0x1ffffff;
        constexpr   int DDR_CH_OFFSET_OFFSET_OFFSET = 0;
        constexpr   int DDR_CH_OFFSET_OFFSET_RESET = 0x1b8000;
        // Definitions for DDR_rev0::DDR_CH_P
        constexpr  XDB::REG_ADDR_TYPE DDR_CH_P = 0x920;
        XDB__REG_STRING_TYPE  DDR_CH_P_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE DDR_CH_P_ADR = 0x1ffffff;
        constexpr   int DDR_CH_P_ADR_OFFSET = 0;
        constexpr   int DDR_CH_P_ADR_RESET = 0x0;
      // End Module DDR
      // Begin Module XADC
        // Definitions for XADC_rev0::XADC_CSR
        constexpr  XDB::REG_ADDR_TYPE XADC_CSR = 0xb00;
        constexpr   XDB::REG_MASK_TYPE XADC_CSR_AVG_WE = 0x4;
        constexpr   int XADC_CSR_AVG_WE_OFFSET = 2;
        constexpr   int XADC_CSR_AVG_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XADC_CSR_AVG = 0x3;
        constexpr   int XADC_CSR_AVG_OFFSET = 0;
        constexpr   int XADC_CSR_AVG_RESET = 0x3;
        // Definitions for XADC_rev0::XADC_READ
        constexpr  XDB::REG_ADDR_TYPE XADC_READ = 0xb04;
        constexpr   XDB::REG_MASK_TYPE XADC_READ_VAL = 0xfff;
        constexpr   int XADC_READ_VAL_OFFSET = 0;
        constexpr   int XADC_READ_VAL_RESET = 0x0;
        XDB__REG_STRING_TYPE XADC_READ_VAL_MODE = "Straight";
        XDB__REG_STRING_TYPE XADC_READ_VAL_RANGE[] = {"VICDEGC", 0};
        constexpr   double XADC_READ_VAL_LSB = 123e-3;
        // Definitions for XADC_rev0::XADC_READ_P
        constexpr  XDB::REG_ADDR_TYPE XADC_READ_P = 0xb08;
        constexpr   XDB::REG_MASK_TYPE XADC_READ_P_PTR = 0x3f;
        constexpr   int XADC_READ_P_PTR_OFFSET = 0;
        constexpr   int XADC_READ_P_PTR_RESET = 0x0;
      // End Module XADC
      // Begin Module TEMPSENSE
        // Definitions for TEMPSENSE::TS_CSR
        constexpr  XDB::REG_ADDR_TYPE TS_CSR = 0xc00;
        constexpr   XDB::REG_MASK_TYPE TS_CSR_DUT_ALERT = 0x8;
        constexpr   int TS_CSR_DUT_ALERT_OFFSET = 3;
        constexpr   int TS_CSR_DUT_ALERT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TS_CSR_PWR_ALERT = 0x4;
        constexpr   int TS_CSR_PWR_ALERT_OFFSET = 2;
        constexpr   int TS_CSR_PWR_ALERT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TS_CSR_INLET_ALERT = 0x2;
        constexpr   int TS_CSR_INLET_ALERT_OFFSET = 1;
        constexpr   int TS_CSR_INLET_ALERT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TS_CSR_OUTLET_ALERT = 0x1;
        constexpr   int TS_CSR_OUTLET_ALERT_OFFSET = 0;
        constexpr   int TS_CSR_OUTLET_ALERT_RESET = 0x0;
        // Definitions for TEMPSENSE::I2C_CSR
        constexpr  XDB::REG_ADDR_TYPE I2C_CSR = 0xc04;
        constexpr   int  I2C_CSR_RTLGEN = 0;
        constexpr   XDB::REG_MASK_TYPE I2C_CSR_BUSY = 0x80000000;
        constexpr   int I2C_CSR_BUSY_OFFSET = 31;
        constexpr   int I2C_CSR_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE I2C_CSR_ACT_IDLE = 0x40000000;
        constexpr   int I2C_CSR_ACT_IDLE_OFFSET = 30;
        constexpr   int I2C_CSR_ACT_IDLE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE I2C_CSR_SM = 0xf000000;
        constexpr   int I2C_CSR_SM_OFFSET = 24;
        constexpr   int I2C_CSR_SM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE I2C_CSR_RD_PTR = 0xc00000;
        constexpr   int I2C_CSR_RD_PTR_OFFSET = 22;
        constexpr   int I2C_CSR_RD_PTR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE I2C_CSR_COL_ERR = 0x200000;
        constexpr   int I2C_CSR_COL_ERR_OFFSET = 21;
        constexpr   int I2C_CSR_COL_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE I2C_CSR_NAK_ERR = 0x100000;
        constexpr   int I2C_CSR_NAK_ERR_OFFSET = 20;
        constexpr   int I2C_CSR_NAK_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE I2C_CSR_NSI_ERR = 0x80000;
        constexpr   int I2C_CSR_NSI_ERR_OFFSET = 19;
        constexpr   int I2C_CSR_NSI_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE I2C_CSR_RD_ERR = 0x40000;
        constexpr   int I2C_CSR_RD_ERR_OFFSET = 18;
        constexpr   int I2C_CSR_RD_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE I2C_CSR_WR_ERR = 0x10000;
        constexpr   int I2C_CSR_WR_ERR_OFFSET = 16;
        constexpr   int I2C_CSR_WR_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE I2C_CSR_SDA_DLY_WE = 0x400;
        constexpr   int I2C_CSR_SDA_DLY_WE_OFFSET = 10;
        constexpr   int I2C_CSR_SDA_DLY_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE I2C_CSR_SDA_DLY = 0x300;
        constexpr   int I2C_CSR_SDA_DLY_OFFSET = 8;
        constexpr   int I2C_CSR_SDA_DLY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE I2C_CSR_RST = 0x80;
        constexpr   int I2C_CSR_RST_OFFSET = 7;
        constexpr   int I2C_CSR_RST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE I2C_CSR_PORT_WE = 0x40;
        constexpr   int I2C_CSR_PORT_WE_OFFSET = 6;
        constexpr   int I2C_CSR_PORT_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE I2C_CSR_PORT = 0x30;
        constexpr   int I2C_CSR_PORT_OFFSET = 4;
        constexpr   int I2C_CSR_PORT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE I2C_CSR_SPEED_WE = 0x4;
        constexpr   int I2C_CSR_SPEED_WE_OFFSET = 2;
        constexpr   int I2C_CSR_SPEED_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE I2C_CSR_SPEED = 0x3;
        constexpr   int I2C_CSR_SPEED_OFFSET = 0;
        constexpr   int I2C_CSR_SPEED_RESET = 0x0;
        // Definitions for TEMPSENSE::I2C_WR
        constexpr  XDB::REG_ADDR_TYPE I2C_WR = 0xc08;
        constexpr   int  I2C_WR_RTLGEN = 0;
        constexpr   XDB::REG_MASK_TYPE I2C_WR_RD_RST = 0x20000000;
        constexpr   int I2C_WR_RD_RST_OFFSET = 29;
        constexpr   int I2C_WR_RD_RST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE I2C_WR_START = 0x10000000;
        constexpr   int I2C_WR_START_OFFSET = 28;
        constexpr   int I2C_WR_START_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE I2C_WR_STOP = 0x8000000;
        constexpr   int I2C_WR_STOP_OFFSET = 27;
        constexpr   int I2C_WR_STOP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE I2C_WR_MODE = 0x4000000;
        constexpr   int I2C_WR_MODE_OFFSET = 26;
        constexpr   int I2C_WR_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE I2C_WR_SHFT_CNT = 0x3000000;
        constexpr   int I2C_WR_SHFT_CNT_OFFSET = 24;
        constexpr   int I2C_WR_SHFT_CNT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE I2C_WR_BYTE2 = 0xff0000;
        constexpr   int I2C_WR_BYTE2_OFFSET = 16;
        constexpr   int I2C_WR_BYTE2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE I2C_WR_BYTE1 = 0xff00;
        constexpr   int I2C_WR_BYTE1_OFFSET = 8;
        constexpr   int I2C_WR_BYTE1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE I2C_WR_BYTE0 = 0xff;
        constexpr   int I2C_WR_BYTE0_OFFSET = 0;
        constexpr   int I2C_WR_BYTE0_RESET = 0x0;
        // Definitions for TEMPSENSE::I2C_RD
        constexpr  XDB::REG_ADDR_TYPE I2C_RD = 0xc0c;
        constexpr   int  I2C_RD_RTLGEN = 0;
        constexpr   XDB::REG_MASK_TYPE I2C_RD_DAT = 0xffffffff;
        constexpr   int I2C_RD_DAT_OFFSET = 0;
        constexpr   int I2C_RD_DAT_RESET = 0x0;
      // End Module TEMPSENSE
      // Begin Module LBILA
        // Definitions for LBILA_rev0::ILA_CSR
        constexpr  XDB::REG_ADDR_TYPE ILA_CSR = 0x1f00;
        constexpr   XDB::REG_MASK_TYPE ILA_CSR_MXB = 0x1f000000;
        constexpr   int ILA_CSR_MXB_OFFSET = 24;
        constexpr   XDB::REG_MASK_TYPE ILA_CSR_MXP = 0xf00000;
        constexpr   int ILA_CSR_MXP_OFFSET = 20;
        constexpr   XDB::REG_MASK_TYPE ILA_CSR_LEN_WE = 0x20000;
        constexpr   int ILA_CSR_LEN_WE_OFFSET = 17;
        constexpr   int ILA_CSR_LEN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ILA_CSR_LEN = 0x1fff0;
        constexpr   int ILA_CSR_LEN_OFFSET = 4;
        constexpr   int ILA_CSR_LEN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ILA_CSR_DONE = 0x8;
        constexpr   int ILA_CSR_DONE_OFFSET = 3;
        constexpr   int ILA_CSR_DONE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ILA_CSR_TRGD = 0x4;
        constexpr   int ILA_CSR_TRGD_OFFSET = 2;
        constexpr   int ILA_CSR_TRGD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ILA_CSR_ARM_WE = 0x2;
        constexpr   int ILA_CSR_ARM_WE_OFFSET = 1;
        constexpr   int ILA_CSR_ARM_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ILA_CSR_ARM = 0x1;
        constexpr   int ILA_CSR_ARM_OFFSET = 0;
        constexpr   int ILA_CSR_ARM_RESET = 0x0;
        // Definitions for LBILA_rev0::ILA_DAT_P
        constexpr  XDB::REG_ADDR_TYPE ILA_DAT_P = 0x1f04;
        constexpr   XDB::REG_MASK_TYPE ILA_DAT_P_BLOCK_WE = 0x80000;
        constexpr   int ILA_DAT_P_BLOCK_WE_OFFSET = 19;
        constexpr   XDB::REG_MASK_TYPE ILA_DAT_P_BLOCK = 0x7c000;
        constexpr   int ILA_DAT_P_BLOCK_OFFSET = 14;
        constexpr   int ILA_DAT_P_BLOCK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ILA_DAT_P_PTR_WE = 0x2000;
        constexpr   int ILA_DAT_P_PTR_WE_OFFSET = 13;
        constexpr   XDB::REG_MASK_TYPE ILA_DAT_P_PTR = 0x1fff;
        constexpr   int ILA_DAT_P_PTR_OFFSET = 0;
        constexpr   int ILA_DAT_P_PTR_RESET = 0x0;
        // Definitions for LBILA_rev0::ILA_DAT
        constexpr  XDB::REG_ADDR_TYPE ILA_DAT = 0x1f08;
        constexpr   XDB::REG_MASK_TYPE ILA_DAT_DAT = 0xffffffff;
        constexpr   int ILA_DAT_DAT_OFFSET = 0;
        constexpr   int ILA_DAT_DAT_RESET = 0x0;
        // Definitions for LBILA_rev0::ILA_TRG_LOC
        constexpr  XDB::REG_ADDR_TYPE ILA_TRG_LOC = 0x1f0c;
        constexpr   XDB::REG_MASK_TYPE ILA_TRG_LOC_ADR = 0x1fff;
        constexpr   int ILA_TRG_LOC_ADR_OFFSET = 0;
        constexpr   int ILA_TRG_LOC_ADR_RESET = 0x0;
        // Definitions for LBILA_rev0::ILA_TRG_VAL
        constexpr  XDB::REG_ADDR_TYPE ILA_TRG_VAL = 0x1f10;
        constexpr   XDB::REG_MASK_TYPE ILA_TRG_VAL_DAT = 0xffffffff;
        constexpr   int ILA_TRG_VAL_DAT_OFFSET = 0;
        constexpr   int ILA_TRG_VAL_DAT_RESET = 0x0;
        // Definitions for LBILA_rev0::ILA_TRG_MSK
        constexpr  XDB::REG_ADDR_TYPE ILA_TRG_MSK = 0x1f14;
        constexpr   XDB::REG_MASK_TYPE ILA_TRG_MSK_DAT = 0xffffffff;
        constexpr   int ILA_TRG_MSK_DAT_OFFSET = 0;
        constexpr   int ILA_TRG_MSK_DAT_RESET = 0x0;
        // Definitions for LBILA_rev0::ILA_TRG_HO
        constexpr  XDB::REG_ADDR_TYPE ILA_TRG_HO = 0x1f18;
        constexpr   XDB::REG_MASK_TYPE ILA_TRG_HO_MATCHNUM = 0xffff0000;
        constexpr   int ILA_TRG_HO_MATCHNUM_OFFSET = 16;
        constexpr   int ILA_TRG_HO_MATCHNUM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ILA_TRG_HO_DAT = 0xffff;
        constexpr   int ILA_TRG_HO_DAT_OFFSET = 0;
        constexpr   int ILA_TRG_HO_DAT_RESET = 0x0;
        // End Module LBILA
#ifdef INSTALL_REGTABLE
        void installRegTable(XDB::RegisterTable *tbl) {
            XDB::RegisterTable &myRegs = tbl->addLevel("HCVI");
            // Module CPI_SegRemote_Page31
            myRegs.add(new XDB::RegisterInfo("ITRG_CSR", ITRG_CSR, 0, 0xe7ffffff),
                       new XDB::MemHydrant(8,ITRG_CSR_P,ITRG_CSR_P_NUM),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(ITRG_CSR_ERRB), static_cast<unsigned int>(ITRG_CSR_ERRB),
                           "RC", static_cast<unsigned int>(ITRG_CSR_ERRA), static_cast<unsigned int>(ITRG_CSR_ERRA),
                           "RC", static_cast<unsigned int>(ITRG_CSR_DLYIP), static_cast<unsigned int>(ITRG_CSR_DLYIP),
                           "WE", static_cast<unsigned int>(ITRG_CSR_CTR_WE), static_cast<unsigned int>(0x3e00000),
                           "WE", static_cast<unsigned int>(ITRG_CSR_DLY_WE), static_cast<unsigned int>(ITRG_CSR_DLY), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("ITRG_CSR_P", ITRG_CSR_P, 0, 0x77),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(ITRG_CSR_P_ENEVA_WE), static_cast<unsigned int>(ITRG_CSR_P_ENEVA),
                           "WE", static_cast<unsigned int>(ITRG_CSR_P_NUM_WE), static_cast<unsigned int>(ITRG_CSR_P_NUM), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SBSLV_REV", SBSLV_REV, 0, 0x0));
            // Module GLOBAL
            myRegs.add(new XDB::RegisterInfo("BRD_CSR", BRD_CSR, 0, 0x30000ecb),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(BRD_CSR_IE_WE), static_cast<unsigned int>(BRD_CSR_IE),
                           "RC", static_cast<unsigned int>(BRD_CSR_CH_TO), static_cast<unsigned int>(BRD_CSR_CH_TO),
                           "RC", static_cast<unsigned int>(BRD_CSR_LB_PRESENT_ERR), static_cast<unsigned int>(BRD_CSR_LB_PRESENT_ERR),
                           "RC", static_cast<unsigned int>(BRD_CSR_CABLE_ERR2), static_cast<unsigned int>(BRD_CSR_CABLE_ERR2),
                           "RC", static_cast<unsigned int>(BRD_CSR_CABLE_ERR1), static_cast<unsigned int>(BRD_CSR_CABLE_ERR1),
                           "RC", static_cast<unsigned int>(BRD_CSR_PS_IRQ_ERR), static_cast<unsigned int>(BRD_CSR_PS_IRQ_ERR),
                           "WE", static_cast<unsigned int>(BRD_CSR_PER_SAMPLE_WE), static_cast<unsigned int>(BRD_CSR_PER_SAMPLE), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DBG_ANY_REG", DBG_ANY_REG, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DBG_INFO_CHK", DBG_INFO_CHK, 0, 0xff000000),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(DBG_INFO_CHK_SRC_SEL_WE), static_cast<unsigned int>(DBG_INFO_CHK_SRC_SEL), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DBG_TEST_REG", DBG_TEST_REG, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("STATUS", STATUS, 0, 0x0));
            // Module FC
            myRegs.add(new XDB::RegisterInfo("CH_CDAC", CH_CDAC, "0,2..3", 0xbfff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(CH_CDAC_R1), static_cast<unsigned int>(CH_CDAC_R1), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("CH_CSR1", CH_CSR1, "0,2..3", 0x7c1f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(CH_CSR1_CLT_WE), static_cast<unsigned int>(CH_CSR1_CLT),
                           "W", static_cast<unsigned int>(CH_CSR1_CH_RST), static_cast<unsigned int>(CH_CSR1_CH_RST), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("CH_CSR2", CH_CSR2, "0,2..3", 0xfccf),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(CH_CSR2_DM_WE), static_cast<unsigned int>(CH_CSR2_DM),
                           "WE", static_cast<unsigned int>(CH_CSR2_PULSE_MODE_WE), static_cast<unsigned int>(CH_CSR2_PULSE_MODE),
                           "WE", static_cast<unsigned int>(CH_CSR2_DRIVE_L_WE), static_cast<unsigned int>(CH_CSR2_DRIVE_L),
                           "WE", static_cast<unsigned int>(CH_CSR2_R1_WE), static_cast<unsigned int>(CH_CSR2_R1),
                           "WE", static_cast<unsigned int>(CH_CSR2_LLS_WE), static_cast<unsigned int>(CH_CSR2_LLS),
                           "WE", static_cast<unsigned int>(CH_CSR2_HS_RLY_WE), static_cast<unsigned int>(CH_CSR2_HS_RLY), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("CH_FDAC", CH_FDAC, "0,2..3", 0xffff));
            myRegs.add(new XDB::RegisterInfo("CH_FDAC_IMM", CH_FDAC_IMM, "0,2..3", 0xffff));
            myRegs.add(new XDB::RegisterInfo("CH_FMODE", CH_FMODE, "0,2..3", 0xbfff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(CH_FMODE_LD), static_cast<unsigned int>(CH_FMODE_LD),
                           "WE", static_cast<unsigned int>(CH_FMODE_AC_WE), static_cast<unsigned int>(CH_FMODE_AC),
                           "WE", static_cast<unsigned int>(CH_FMODE_I_RANGE_WE), static_cast<unsigned int>(CH_FMODE_I_RANGE),
                           "WE", static_cast<unsigned int>(CH_FMODE_BW_MUX_WE), static_cast<unsigned int>(CH_FMODE_BW_MUX),
                           "WE", static_cast<unsigned int>(CH_FMODE_F_RANGE_WE), static_cast<unsigned int>(CH_FMODE_F_RANGE), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("CH_GATE_OFF", CH_GATE_OFF, "0,2..3", 0xe073),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(CH_GATE_OFF_G_OFF_MODE_WE), static_cast<unsigned int>(CH_GATE_OFF_G_OFF_MODE),
                           "WE", static_cast<unsigned int>(CH_GATE_OFF_MEAS_TYPE_SEL_WE), static_cast<unsigned int>(CH_GATE_OFF_MEAS_TYPE_SEL),
                           "WE", static_cast<unsigned int>(CH_GATE_OFF_IS_WE), static_cast<unsigned int>(CH_GATE_OFF_IS), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("CH_GDAC", CH_GDAC, "0,2..3", 0xffff));
            myRegs.add(new XDB::RegisterInfo("CH_MDLY", CH_MDLY, "0,2..3", 0x7fff));
            myRegs.add(new XDB::RegisterInfo("CH_MISC", CH_MISC, "0,2..3", 0x0));
            myRegs.add(new XDB::RegisterInfo("CH_MMODE", CH_MMODE, "0,2..3", 0x7ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(CH_MMODE_MEAS_MODE_WE), static_cast<unsigned int>(CH_MMODE_MEAS_MODE),
                           "WE", static_cast<unsigned int>(CH_MMODE_MEAS_GAIN_WE), static_cast<unsigned int>(CH_MMODE_MEAS_GAIN),
                           "WE", static_cast<unsigned int>(CH_MMODE_MEAS_RAIL_WE), static_cast<unsigned int>(CH_MMODE_MEAS_RAIL),
                           "WE", static_cast<unsigned int>(CH_MMODE_MV_GND_WE), static_cast<unsigned int>(CH_MMODE_MV_GND), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("CH_MONITOR", CH_MONITOR, "0,2..3", 0x600),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(CH_MONITOR_I_CLMP_TEST_WE), static_cast<unsigned int>(CH_MONITOR_I_CLMP_TEST),
                           "W", static_cast<unsigned int>(CH_MONITOR_I_CLMP_TEST), static_cast<unsigned int>(CH_MONITOR_I_CLMP_TEST), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("CH_MSMPL", CH_MSMPL, "0,2..3", 0x7fff));
            myRegs.add(new XDB::RegisterInfo("CH_MSMPL_CNT", CH_MSMPL_CNT, "0,2..3", 0x0));
            myRegs.add(new XDB::RegisterInfo("CH_REV", CH_REV, "0,2..3", 0x0));
            myRegs.add(new XDB::RegisterInfo("CH_TDAC_DATA", CH_TDAC_DATA, "0,2..3", 0xffff));
            myRegs.add(new XDB::RegisterInfo("CH_THR_CTRL", CH_THR_CTRL, "0,2..3", 0x7fff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(CH_THR_CTRL_CLR), static_cast<unsigned int>(CH_THR_CTRL_CLR),
                           "W", static_cast<unsigned int>(CH_THR_CTRL_LDAC), static_cast<unsigned int>(CH_THR_CTRL_LDAC),
                           "WE", static_cast<unsigned int>(CH_THR_CTRL_DAC_REG_WE), static_cast<unsigned int>(CH_THR_CTRL_DAC_REG),
                           "WE", static_cast<unsigned int>(CH_THR_CTRL_DAC_ADR_WE), static_cast<unsigned int>(CH_THR_CTRL_DAC_ADR),
                           "WE", static_cast<unsigned int>(CH_THR_CTRL_MUX_WE), static_cast<unsigned int>(CH_THR_CTRL_MUX), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DBG_CH_FIFO", DBG_CH_FIFO, "0,2..3", 0xffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DBG_CH_FIFO_DATA), static_cast<unsigned int>(DBG_CH_FIFO_DATA), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DBG_CH_TEST_REG", DBG_CH_TEST_REG, "0,2..3", 0xffff));
            myRegs.add(new XDB::RegisterInfo("DBG_ICL_MAX_SNK", DBG_ICL_MAX_SNK, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DBG_ICL_MAX_SRC", DBG_ICL_MAX_SRC, 0, 0x0));
            // Module AWG
            myRegs.add(new XDB::RegisterInfo("AWG_AMPL", AWG_AMPL, "0,2..3", 0xffff));
            myRegs.add(new XDB::RegisterInfo("AWG_CSR", AWG_CSR, "0,2..3", 0x6ffff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(AWG_CSR_TR_ERR), static_cast<unsigned int>(AWG_CSR_TR_ERR),
                           "WE", static_cast<unsigned int>(AWG_CSR_NUM_LOOPS_EN_WE), static_cast<unsigned int>(AWG_CSR_NUM_LOOPS_EN),
                           "WE", static_cast<unsigned int>(AWG_CSR_TR_WE), static_cast<unsigned int>(AWG_CSR_TR),
                           "WE", static_cast<unsigned int>(AWG_CSR_TYPE_WE), static_cast<unsigned int>(AWG_CSR_TYPE),
                           "WE", static_cast<unsigned int>(AWG_CSR_TR_SRC_WE), static_cast<unsigned int>(AWG_CSR_TR_SRC),
                           "WE", static_cast<unsigned int>(AWG_CSR_ARM_WE), static_cast<unsigned int>(AWG_CSR_ARM),
                           "WE", static_cast<unsigned int>(AWG_CSR_RUN_WE), static_cast<unsigned int>(AWG_CSR_RUN), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("AWG_END", AWG_END, "0,2..3", 0xffff));
            myRegs.add(new XDB::RegisterInfo("AWG_NUM_LOOPS", AWG_NUM_LOOPS, "0,2..3", 0xfffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(AWG_NUM_LOOPS_LOOPS_WE), static_cast<unsigned int>(AWG_NUM_LOOPS_LOOPS), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("AWG_NUM_POINTS", AWG_NUM_POINTS, "0,2..3", 0x3ffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(AWG_NUM_POINTS_POINTS_WE), static_cast<unsigned int>(AWG_NUM_POINTS_POINTS), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("AWG_RAMDAT", AWG_RAMDAT, "0,2..3", 0xffff),
                       new XDB::MemHydrant(65536,AWG_RAMDAT_P,AWG_RAMDAT_P_ADR));
            myRegs.add(new XDB::RegisterInfo("AWG_RAMDAT_P", AWG_RAMDAT_P, "0,2..3", 0xffff));
            myRegs.add(new XDB::RegisterInfo("AWG_START", AWG_START, "0,2..3", 0xffff));
            myRegs.add(new XDB::RegisterInfo("AWG_STEP_SZ", AWG_STEP_SZ, "0,2..3", 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("AWG_TRG_TIMER", AWG_TRG_TIMER, "0,2..3", 0x1ffffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(AWG_TRG_TIMER_VAL_WE), static_cast<unsigned int>(AWG_TRG_TIMER_VAL), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DBG_AWG_OUTPUT", DBG_AWG_OUTPUT, "0,2..3", 0x0));
            myRegs.add(new XDB::RegisterInfo("DBG_AWG_STATE", DBG_AWG_STATE, "0,2..3", 0x0));
            // Module RAIL
            myRegs.add(new XDB::RegisterInfo("RAIL_MISC", RAIL_MISC, "0,2..3", 0xfff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(RAIL_MISC_WR_BSY_ERR), static_cast<unsigned int>(RAIL_MISC_WR_BSY_ERR),
                           "WE", static_cast<unsigned int>(RAIL_MISC_CTL_WE), static_cast<unsigned int>(0x300),
                           "WE", static_cast<unsigned int>(RAIL_MISC_VREF_WE), static_cast<unsigned int>(RAIL_MISC_VREF),
                           "WE", static_cast<unsigned int>(RAIL_MISC_30A_EN_WE), static_cast<unsigned int>(RAIL_MISC_30A_EN),
                           "WE", static_cast<unsigned int>(RAIL_MISC_RAIL_SW_A_WE), static_cast<unsigned int>(RAIL_MISC_RAIL_SW_A), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("RDAC_DATA", RDAC_DATA, "0,2..3", 0x3fff3fff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(RDAC_DATA_NEG_RAMP_DISABLE), static_cast<unsigned int>(RDAC_DATA_NEG_RAMP_DISABLE),
                           "WE", static_cast<unsigned int>(RDAC_DATA_NEG_WE), static_cast<unsigned int>(RDAC_DATA_NEG),
                           "W", static_cast<unsigned int>(RDAC_DATA_POS_RAMP_DISABLE), static_cast<unsigned int>(RDAC_DATA_POS_RAMP_DISABLE),
                           "WE", static_cast<unsigned int>(RDAC_DATA_POS_WE), static_cast<unsigned int>(RDAC_DATA_POS), static_cast<const char*>(0)));
            // Module FCB
            myRegs.add(new XDB::RegisterInfo("CHAN_RW_STAT", CHAN_RW_STAT, "0,2..3", 0xffff));
            myRegs.add(new XDB::RegisterInfo("CH_CSR", CH_CSR, "0,2..3", 0xb),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(CH_CSR_FIFO_RST), static_cast<unsigned int>(CH_CSR_FIFO_RST),
                           "W", static_cast<unsigned int>(CH_CSR_RST), static_cast<unsigned int>(CH_CSR_RST), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DEBUG_RD_FRAME", DEBUG_RD_FRAME, "0,2..3", 0x0));
            myRegs.add(new XDB::RegisterInfo("DEBUG_WR_FRAME", DEBUG_WR_FRAME, "0,2..3", 0x0));
            myRegs.add(new XDB::RegisterInfo("FIFO_RD_DATA", FIFO_RD_DATA, "0,2..3", 0x0));
            myRegs.add(new XDB::RegisterInfo("FIFO_SMPL_CNT", FIFO_SMPL_CNT, "0,2..3", 0x0));
            myRegs.add(new XDB::RegisterInfo("FIFO_STAT", FIFO_STAT, "0,2..3", 0xc),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(FIFO_STAT_FIFO_OVERFLOW), static_cast<unsigned int>(FIFO_STAT_FIFO_OVERFLOW),
                           "RC", static_cast<unsigned int>(FIFO_STAT_FIFO_UNDERFLOW), static_cast<unsigned int>(FIFO_STAT_FIFO_UNDERFLOW), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("FIFO_WR_DATA", FIFO_WR_DATA, "0,2..3", 0x0));
            myRegs.add(new XDB::RegisterInfo("GATE_ON", GATE_ON, "0,2..3", 0x3),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(GATE_ON_GATE_ON_WE), static_cast<unsigned int>(GATE_ON_GATE_ON), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("GATE_TIME", GATE_TIME, "0,2..3", 0xffffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(GATE_TIME_TIME_WE), static_cast<unsigned int>(GATE_TIME_TIME), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("MEAS_ACCU", MEAS_ACCU, 0, 0x0),
                       new XDB::MemHydrant(8,MEAS_ACCU_P,MEAS_ACCU_P_NUM));
            myRegs.add(new XDB::RegisterInfo("MEAS_ACCU_P", MEAS_ACCU_P, 0, 0xf),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(MEAS_ACCU_P_NUM_WE), static_cast<unsigned int>(MEAS_ACCU_P_NUM), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("MEAS_GATE", MEAS_GATE, "0,2..3", 0x7ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(MEAS_GATE_MEAS_SYNC_TRG_SEL_WE), static_cast<unsigned int>(MEAS_GATE_MEAS_SYNC_TRG_SEL),
                           "WE", static_cast<unsigned int>(MEAS_GATE_GATE_ON_MODE_WE), static_cast<unsigned int>(MEAS_GATE_GATE_ON_MODE),
                           "WE", static_cast<unsigned int>(MEAS_GATE_SYNC_TRG_SEL_WE), static_cast<unsigned int>(MEAS_GATE_SYNC_TRG_SEL), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("MEAS_STAT", MEAS_STAT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("MSMPL_REQ", MSMPL_REQ, "0,2..3", 0xc0070000),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(MSMPL_REQ_CLR_MEAS_ERR), static_cast<unsigned int>(MSMPL_REQ_CLR_MEAS_ERR),
                           "W", static_cast<unsigned int>(MSMPL_REQ_TRG), static_cast<unsigned int>(MSMPL_REQ_TRG),
                           "WE", static_cast<unsigned int>(MSMPL_REQ_ARM_WE), static_cast<unsigned int>(MSMPL_REQ_ARM), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("VI_ADC_DATA", VI_ADC_DATA, "0,2..3", 0x0));
            // Module RELAY
            myRegs.add(new XDB::RegisterInfo("DBG_CAL_HFLF", DBG_CAL_HFLF, 0, 0x1fffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(DBG_CAL_HFLF_GND_CAL_WE), static_cast<unsigned int>(DBG_CAL_HFLF_GND_CAL),
                           "WE", static_cast<unsigned int>(DBG_CAL_HFLF_HF_CAL_30A_WE), static_cast<unsigned int>(DBG_CAL_HFLF_HF_CAL_30A),
                           "WE", static_cast<unsigned int>(DBG_CAL_HFLF_HF_CAL_5A_WE), static_cast<unsigned int>(DBG_CAL_HFLF_HF_CAL_5A),
                           "WE", static_cast<unsigned int>(DBG_CAL_HFLF_HF_CAL_500MA_WE), static_cast<unsigned int>(DBG_CAL_HFLF_HF_CAL_500MA),
                           "WE", static_cast<unsigned int>(DBG_CAL_HFLF_HF_CAL_50MA_WE), static_cast<unsigned int>(DBG_CAL_HFLF_HF_CAL_50MA),
                           "WE", static_cast<unsigned int>(DBG_CAL_HFLF_HF_CAL_5MA_WE), static_cast<unsigned int>(DBG_CAL_HFLF_HF_CAL_5MA),
                           "WE", static_cast<unsigned int>(DBG_CAL_HFLF_HF_CAL_500UA_WE), static_cast<unsigned int>(DBG_CAL_HFLF_HF_CAL_500UA),
                           "WE", static_cast<unsigned int>(DBG_CAL_HFLF_HF_CAL_50UA_WE), static_cast<unsigned int>(DBG_CAL_HFLF_HF_CAL_50UA),
                           "WE", static_cast<unsigned int>(DBG_CAL_HFLF_HF_CAL_5UA_WE), static_cast<unsigned int>(DBG_CAL_HFLF_HF_CAL_5UA), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DBG_CAL_HSLS", DBG_CAL_HSLS, 0, 0xffffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(DBG_CAL_HSLS_LS_CAL_30A_WE), static_cast<unsigned int>(DBG_CAL_HSLS_LS_CAL_30A),
                           "WE", static_cast<unsigned int>(DBG_CAL_HSLS_LS_CAL_5A_WE), static_cast<unsigned int>(DBG_CAL_HSLS_LS_CAL_5A),
                           "WE", static_cast<unsigned int>(DBG_CAL_HSLS_LS_CAL_500MA_WE), static_cast<unsigned int>(DBG_CAL_HSLS_LS_CAL_500MA),
                           "WE", static_cast<unsigned int>(DBG_CAL_HSLS_LS_CAL_50MA_WE), static_cast<unsigned int>(DBG_CAL_HSLS_LS_CAL_50MA),
                           "WE", static_cast<unsigned int>(DBG_CAL_HSLS_HS_CAL_30A_WE), static_cast<unsigned int>(DBG_CAL_HSLS_HS_CAL_30A),
                           "WE", static_cast<unsigned int>(DBG_CAL_HSLS_HS_CAL_5A_WE), static_cast<unsigned int>(DBG_CAL_HSLS_HS_CAL_5A),
                           "WE", static_cast<unsigned int>(DBG_CAL_HSLS_HS_CAL_500MA_WE), static_cast<unsigned int>(DBG_CAL_HSLS_HS_CAL_500MA),
                           "WE", static_cast<unsigned int>(DBG_CAL_HSLS_HS_CAL_50MA_WE), static_cast<unsigned int>(DBG_CAL_HSLS_HS_CAL_50MA),
                           "WE", static_cast<unsigned int>(DBG_CAL_HSLS_HS_CAL_5MA_WE), static_cast<unsigned int>(DBG_CAL_HSLS_HS_CAL_5MA),
                           "WE", static_cast<unsigned int>(DBG_CAL_HSLS_HS_CAL_500UA_WE), static_cast<unsigned int>(DBG_CAL_HSLS_HS_CAL_500UA),
                           "WE", static_cast<unsigned int>(DBG_CAL_HSLS_HS_CAL_50UA_WE), static_cast<unsigned int>(DBG_CAL_HSLS_HS_CAL_50UA),
                           "WE", static_cast<unsigned int>(DBG_CAL_HSLS_HS_CAL_5UA_WE), static_cast<unsigned int>(DBG_CAL_HSLS_HS_CAL_5UA), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DBG_IO_HFLF", DBG_IO_HFLF, "0,2..3", 0xffffffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(DBG_IO_HFLF_LF_CAL_WE), static_cast<unsigned int>(DBG_IO_HFLF_LF_CAL),
                           "WE", static_cast<unsigned int>(DBG_IO_HFLF_HF_CAL_WE), static_cast<unsigned int>(DBG_IO_HFLF_HF_CAL),
                           "WE", static_cast<unsigned int>(DBG_IO_HFLF_HFLF_B_WE), static_cast<unsigned int>(0x0),
                           "WE", static_cast<unsigned int>(DBG_IO_HFLF_HFLF_A_WE), static_cast<unsigned int>(0xff), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DBG_IO_HSLS", DBG_IO_HSLS, "0,2..3", 0xffcfffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(DBG_IO_HSLS_LHS_CAL_WE), static_cast<unsigned int>(0x60000000),
                           "WE", static_cast<unsigned int>(DBG_IO_HSLS_HHS_CAL_WE), static_cast<unsigned int>(0xc000000),
                           "WE", static_cast<unsigned int>(DBG_IO_HSLS_LS_CAL_WE), static_cast<unsigned int>(DBG_IO_HSLS_LS_CAL),
                           "WE", static_cast<unsigned int>(DBG_IO_HSLS_HS_CAL_WE), static_cast<unsigned int>(DBG_IO_HSLS_HS_CAL),
                           "WE", static_cast<unsigned int>(DBG_IO_HSLS_GND_COMM_WE), static_cast<unsigned int>(DBG_IO_HSLS_GND_COMM),
                           "WE", static_cast<unsigned int>(DBG_IO_HSLS_HS_LS_WE), static_cast<unsigned int>(DBG_IO_HSLS_HS_LS),
                           "WE", static_cast<unsigned int>(DBG_IO_HSLS_LHS_B_WE), static_cast<unsigned int>(DBG_IO_HSLS_LHS_B),
                           "WE", static_cast<unsigned int>(DBG_IO_HSLS_LS_B_WE), static_cast<unsigned int>(DBG_IO_HSLS_LS_B),
                           "WE", static_cast<unsigned int>(DBG_IO_HSLS_HHS_B_WE), static_cast<unsigned int>(DBG_IO_HSLS_HHS_B),
                           "WE", static_cast<unsigned int>(DBG_IO_HSLS_HS_B_WE), static_cast<unsigned int>(DBG_IO_HSLS_HS_B),
                           "WE", static_cast<unsigned int>(DBG_IO_HSLS_LHS_A_WE), static_cast<unsigned int>(DBG_IO_HSLS_LHS_A),
                           "WE", static_cast<unsigned int>(DBG_IO_HSLS_LS_A_WE), static_cast<unsigned int>(DBG_IO_HSLS_LS_A),
                           "WE", static_cast<unsigned int>(DBG_IO_HSLS_HHS_A_WE), static_cast<unsigned int>(DBG_IO_HSLS_HHS_A),
                           "WE", static_cast<unsigned int>(DBG_IO_HSLS_HS_A_WE), static_cast<unsigned int>(DBG_IO_HSLS_HS_A), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DBG_RLY_TEST", DBG_RLY_TEST, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("RLY", RLY, "0-3", 0xffcff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(RLY_HHS_WE), static_cast<unsigned int>(RLY_HHS),
                           "WE", static_cast<unsigned int>(RLY_LHS_WE), static_cast<unsigned int>(RLY_LHS),
                           "WE", static_cast<unsigned int>(RLY_HFC_WE), static_cast<unsigned int>(RLY_HFC),
                           "WE", static_cast<unsigned int>(RLY_LFC_WE), static_cast<unsigned int>(RLY_LFC),
                           "WE", static_cast<unsigned int>(RLY_GC_WE), static_cast<unsigned int>(RLY_GC),
                           "WE", static_cast<unsigned int>(RLY_RHS1_WE), static_cast<unsigned int>(RLY_RHS1),
                           "WE", static_cast<unsigned int>(RLY_RLS1_WE), static_cast<unsigned int>(RLY_RLS1),
                           "WE", static_cast<unsigned int>(RLY_FH1_WE), static_cast<unsigned int>(RLY_FH1),
                           "WE", static_cast<unsigned int>(RLY_FL1_WE), static_cast<unsigned int>(RLY_FL1), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("RLY_CSR", RLY_CSR, 0, 0x4000000f),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(RLY_CSR_TEST_SDO), static_cast<unsigned int>(RLY_CSR_TEST_SDO),
                           "WE", static_cast<unsigned int>(RLY_CSR_PDCD_L_WE), static_cast<unsigned int>(RLY_CSR_PDCD_L),
                           "WE", static_cast<unsigned int>(RLY_CSR_SPLD_L_WE), static_cast<unsigned int>(RLY_CSR_SPLD_L), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("RLY_I_SHARE", RLY_I_SHARE, 0, 0x3f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(RLY_I_SHARE_CH1MSTR_WE), static_cast<unsigned int>(RLY_I_SHARE_CH1MSTR),
                           "WE", static_cast<unsigned int>(RLY_I_SHARE_CH2MSTR_WE), static_cast<unsigned int>(RLY_I_SHARE_CH2MSTR), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("RLY_I_SHARE_ERR", RLY_I_SHARE_ERR, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("RLY_LFC_DELAY", RLY_LFC_DELAY, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("RLY_LFC_DLY", RLY_LFC_DLY, 0, 0x3),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(RLY_LFC_DLY_RLY_LFC_DLY_EN), static_cast<unsigned int>(RLY_LFC_DLY_RLY_LFC_DLY_EN), static_cast<const char*>(0)));
            // Module MEAS
            myRegs.add(new XDB::RegisterInfo("ACT_SETTLE", ACT_SETTLE, "0,2..3", 0x80000000),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(ACT_SETTLE_TIMEOUT), static_cast<unsigned int>(ACT_SETTLE_TIMEOUT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("COEFF_CAL", COEFF_CAL, "0,2..3", 0xffff),
                       new XDB::MemHydrant(512,COEFF_CAL_P,COEFF_CAL_P_PTR));
            myRegs.add(new XDB::RegisterInfo("COEFF_CAL_P", COEFF_CAL_P, "0,2..3", 0x1ff));
            myRegs.add(new XDB::RegisterInfo("DBG_SETTLE", DBG_SETTLE, "0,2..3", 0x0));
            myRegs.add(new XDB::RegisterInfo("DBG_SETTLE_PREV", DBG_SETTLE_PREV, "0,2..3", 0x0));
            myRegs.add(new XDB::RegisterInfo("DIG_AVG", DIG_AVG, "0,2..3", 0xfff));
            myRegs.add(new XDB::RegisterInfo("DIG_CSR", DIG_CSR, "0,2..3", 0xffffffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DIG_CSR_CLR_SAMPLE_CNT), static_cast<unsigned int>(DIG_CSR_CLR_SAMPLE_CNT),
                           "WE", static_cast<unsigned int>(DIG_CSR_CAL_BYPASS_WE), static_cast<unsigned int>(DIG_CSR_CAL_BYPASS),
                           "WE", static_cast<unsigned int>(DIG_CSR_ARM_WE), static_cast<unsigned int>(DIG_CSR_ARM),
                           "WE", static_cast<unsigned int>(DIG_CSR_EN_WE), static_cast<unsigned int>(DIG_CSR_EN),
                           "WE", static_cast<unsigned int>(DIG_CSR_TR_WE), static_cast<unsigned int>(0xf00000),
                           "WE", static_cast<unsigned int>(DIG_CSR_COUNT_WE), static_cast<unsigned int>(DIG_CSR_COUNT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DIG_ID", DIG_ID, "0,2..3", 0xfffff));
            myRegs.add(new XDB::RegisterInfo("DIG_MI_DATA", DIG_MI_DATA, "0,2..3", 0x80000000),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(DIG_MI_DATA_OVF_UNF), static_cast<unsigned int>(DIG_MI_DATA_OVF_UNF), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DIG_MV_DATA", DIG_MV_DATA, "0,2..3", 0x80000000),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(DIG_MV_DATA_OVF_UNF), static_cast<unsigned int>(DIG_MV_DATA_OVF_UNF), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DIG_START", DIG_START, "0,2..3", 0x3ffff));
            myRegs.add(new XDB::RegisterInfo("DIG_STEP", DIG_STEP, "0,2..3", 0xffffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(DIG_STEP_STEP_WE), static_cast<unsigned int>(DIG_STEP_STEP),
                           "WE", static_cast<unsigned int>(DIG_STEP_DLY_WE), static_cast<unsigned int>(DIG_STEP_DLY), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SAMPLE_CNT", SAMPLE_CNT, "0,2..3", 0xc0000000),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(SAMPLE_CNT_DIG_TR_ERR), static_cast<unsigned int>(SAMPLE_CNT_DIG_TR_ERR), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SETTLE_CTL", SETTLE_CTL, "0,2..3", 0xc0002001),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SETTLE_CTL_CAPTURE_EN_WE), static_cast<unsigned int>(SETTLE_CTL_CAPTURE_EN),
                           "RC", static_cast<unsigned int>(SETTLE_CTL_RANGE_ERR), static_cast<unsigned int>(SETTLE_CTL_RANGE_ERR),
                           "RC", static_cast<unsigned int>(SETTLE_CTL_CAPTURE_COMPLETE), static_cast<unsigned int>(SETTLE_CTL_CAPTURE_COMPLETE), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("TM_CMPH", TM_CMPH, "0,2..3", 0x7ffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(TM_CMPH_MVMI_WE), static_cast<unsigned int>(TM_CMPH_MVMI),
                           "WE", static_cast<unsigned int>(TM_CMPH_VAL_WE), static_cast<unsigned int>(TM_CMPH_VAL), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("TM_CMPL", TM_CMPL, "0,2..3", 0x7ffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(TM_CMPL_MVMI_WE), static_cast<unsigned int>(TM_CMPL_MVMI),
                           "WE", static_cast<unsigned int>(TM_CMPL_VAL_WE), static_cast<unsigned int>(TM_CMPL_VAL), static_cast<const char*>(0)));
            // Module DDR
            myRegs.add(new XDB::RegisterInfo("DDRDAT", DDRDAT, 0, 0xffffffff),
                       new XDB::MemHydrant(131072,DDRDAT_P,DDRDAT_P_ADR));
            myRegs.add(new XDB::RegisterInfo("DDRDAT_P", DDRDAT_P, 0, 0x1ffffff));
            myRegs.add(new XDB::RegisterInfo("DDR_BIST_CSR", DDR_BIST_CSR, 0, 0x38f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(DDR_BIST_CSR_EDAT_PTR_WE), static_cast<unsigned int>(DDR_BIST_CSR_EDAT_PTR),
                           "WE", static_cast<unsigned int>(DDR_BIST_CSR_DAT_SEL_WE), static_cast<unsigned int>(DDR_BIST_CSR_DAT_SEL), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DDR_BIST_DPTH", DDR_BIST_DPTH, 0, 0xfffffff));
            myRegs.add(new XDB::RegisterInfo("DDR_BIST_EADR", DDR_BIST_EADR, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DDR_BIST_EDAT", DDR_BIST_EDAT, 0, 0x0),
                       new XDB::MemHydrant(2,DDR_BIST_CSR,DDR_BIST_CSR_EDAT_PTR));
            myRegs.add(new XDB::RegisterInfo("DDR_CH_OFFSET", DDR_CH_OFFSET, 0, 0x1ffffff));
            myRegs.add(new XDB::RegisterInfo("DDR_CH_P", DDR_CH_P, "0,2..3", 0x0));
            myRegs.add(new XDB::RegisterInfo("RDSIZE", RDSIZE, 0, 0xffffffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(RDSIZE_ENABLE_WE), static_cast<unsigned int>(RDSIZE_ENABLE),
                           "WE", static_cast<unsigned int>(RDSIZE_VAL_WE), static_cast<unsigned int>(RDSIZE_VAL), static_cast<const char*>(0)));
            // Module XADC
            myRegs.add(new XDB::RegisterInfo("XADC_CSR", XADC_CSR, 0, 0x7),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(XADC_CSR_AVG_WE), static_cast<unsigned int>(XADC_CSR_AVG), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("XADC_READ", XADC_READ, 0, 0x0),
                       new XDB::MemHydrant(64,XADC_READ_P,XADC_READ_P_PTR));
            myRegs.add(new XDB::RegisterInfo("XADC_READ_P", XADC_READ_P, 0, 0x3f));
            // Module TEMPSENSE
            myRegs.add(new XDB::RegisterInfo("I2C_CSR", I2C_CSR, 0, 0x3d07f7),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(I2C_CSR_COL_ERR), static_cast<unsigned int>(I2C_CSR_COL_ERR),
                           "RC", static_cast<unsigned int>(I2C_CSR_NAK_ERR), static_cast<unsigned int>(I2C_CSR_NAK_ERR),
                           "RC", static_cast<unsigned int>(I2C_CSR_NSI_ERR), static_cast<unsigned int>(I2C_CSR_NSI_ERR),
                           "RC", static_cast<unsigned int>(I2C_CSR_RD_ERR), static_cast<unsigned int>(I2C_CSR_RD_ERR),
                           "RC", static_cast<unsigned int>(I2C_CSR_WR_ERR), static_cast<unsigned int>(I2C_CSR_WR_ERR),
                           "WE", static_cast<unsigned int>(I2C_CSR_SDA_DLY_WE), static_cast<unsigned int>(I2C_CSR_SDA_DLY),
                           "W", static_cast<unsigned int>(I2C_CSR_RST), static_cast<unsigned int>(I2C_CSR_RST),
                           "WE", static_cast<unsigned int>(I2C_CSR_PORT_WE), static_cast<unsigned int>(I2C_CSR_PORT),
                           "WE", static_cast<unsigned int>(I2C_CSR_SPEED_WE), static_cast<unsigned int>(I2C_CSR_SPEED), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("I2C_RD", I2C_RD, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("I2C_WR", I2C_WR, 0, 0x3fffffff));
            myRegs.add(new XDB::RegisterInfo("TS_CSR", TS_CSR, 0, 0x0));
            // Module LBILA
            myRegs.add(new XDB::RegisterInfo("ILA_CSR", ILA_CSR, 0, 0x3fff3),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(ILA_CSR_LEN_WE), static_cast<unsigned int>(ILA_CSR_LEN),
                           "WE", static_cast<unsigned int>(ILA_CSR_ARM_WE), static_cast<unsigned int>(ILA_CSR_ARM), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("ILA_DAT", ILA_DAT, 0, 0x0),
                       new XDB::MemHydrant(64,ILA_DAT_P,ILA_DAT_P_PTR));
            myRegs.add(new XDB::RegisterInfo("ILA_DAT_P", ILA_DAT_P, 0, 0xfffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(ILA_DAT_P_BLOCK_WE), static_cast<unsigned int>(ILA_DAT_P_BLOCK),
                           "WE", static_cast<unsigned int>(ILA_DAT_P_PTR_WE), static_cast<unsigned int>(ILA_DAT_P_PTR), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("ILA_TRG_HO", ILA_TRG_HO, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("ILA_TRG_LOC", ILA_TRG_LOC, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("ILA_TRG_MSK", ILA_TRG_MSK, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("ILA_TRG_VAL", ILA_TRG_VAL, 0, 0xffffffff));
        }
#endif // INSTALL_REGTABLE
      } // End HCVI
      namespace RSC { 
     // Begin Module RSC_CTRL
        // Definitions for RSC_CTRL::RSC_CSR
        constexpr  XDB::REG_ADDR_TYPE RSC_CSR = 0x1d00;
        constexpr   XDB::REG_MASK_TYPE RSC_CSR_FIFO_OVF = 0x1000000;
        constexpr   int RSC_CSR_FIFO_OVF_OFFSET = 24;
        constexpr   int RSC_CSR_FIFO_OVF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_CSR_FIFO_UNF = 0x800000;
        constexpr   int RSC_CSR_FIFO_UNF_OFFSET = 23;
        constexpr   int RSC_CSR_FIFO_UNF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_CSR_FIFO_FULL = 0x200000;
        constexpr   int RSC_CSR_FIFO_FULL_OFFSET = 21;
        constexpr   int RSC_CSR_FIFO_FULL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_CSR_FIFO_EMPTY = 0x100000;
        constexpr   int RSC_CSR_FIFO_EMPTY_OFFSET = 20;
        constexpr   int RSC_CSR_FIFO_EMPTY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_CSR_ACCU_BSY = 0x80000;
        constexpr   int RSC_CSR_ACCU_BSY_OFFSET = 19;
        constexpr   int RSC_CSR_ACCU_BSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_CSR_I2C_CTRL_BSY = 0x40000;
        constexpr   int RSC_CSR_I2C_CTRL_BSY_OFFSET = 18;
        constexpr   int RSC_CSR_I2C_CTRL_BSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_CSR_I2C_BSY = 0x20000;
        constexpr   int RSC_CSR_I2C_BSY_OFFSET = 17;
        constexpr   int RSC_CSR_I2C_BSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_CSR_RSC_BSY = 0x10000;
        constexpr   int RSC_CSR_RSC_BSY_OFFSET = 16;
        constexpr   int RSC_CSR_RSC_BSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_CSR_I2C_CTRL_RST = 0x20;
        constexpr   int RSC_CSR_I2C_CTRL_RST_OFFSET = 5;
        constexpr   int RSC_CSR_I2C_CTRL_RST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_CSR_RSC_RST = 0x10;
        constexpr   int RSC_CSR_RSC_RST_OFFSET = 4;
        constexpr   int RSC_CSR_RSC_RST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_CSR_FACTORY_MODE_WE = 0x8;
        constexpr   int RSC_CSR_FACTORY_MODE_WE_OFFSET = 3;
        constexpr   int RSC_CSR_FACTORY_MODE_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_CSR_FACTORY_MODE = 0x4;
        constexpr   int RSC_CSR_FACTORY_MODE_OFFSET = 2;
        constexpr   int RSC_CSR_FACTORY_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_CSR_STORE_ALL = 0x1;
        constexpr   int RSC_CSR_STORE_ALL_OFFSET = 0;
        constexpr   int RSC_CSR_STORE_ALL_RESET = 0x0;
        // Definitions for RSC_CTRL::RSC_CPI_FIFO
        constexpr  XDB::REG_ADDR_TYPE RSC_CPI_FIFO = 0x1d04;
        constexpr   XDB::REG_MASK_TYPE RSC_CPI_FIFO_CNT_FIFO_WR = 0xfe000000;
        constexpr   int RSC_CPI_FIFO_CNT_FIFO_WR_OFFSET = 25;
        constexpr   int RSC_CPI_FIFO_CNT_FIFO_WR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_CPI_FIFO_CNT_STORE_ALL = 0x1e00000;
        constexpr   int RSC_CPI_FIFO_CNT_STORE_ALL_OFFSET = 21;
        constexpr   XDB::REG_MASK_TYPE RSC_CPI_FIFO_DATA = 0x1fffff;
        constexpr   int RSC_CPI_FIFO_DATA_OFFSET = 0;
        constexpr   int RSC_CPI_FIFO_DATA_RESET = 0x0;
        // Definitions for RSC_CTRL::RSC_FRAMDAT_P
        constexpr  XDB::REG_ADDR_TYPE RSC_FRAMDAT_P = 0x1d08;
        constexpr   XDB::REG_MASK_TYPE RSC_FRAMDAT_P_ADR = 0xffff;
        constexpr   int RSC_FRAMDAT_P_ADR_OFFSET = 0;
        constexpr   int RSC_FRAMDAT_P_ADR_RESET = 0x0;
        // Definitions for RSC_CTRL::RSC_FRAMDAT
        constexpr  XDB::REG_ADDR_TYPE RSC_FRAMDAT = 0x1d0c;
        constexpr   XDB::REG_MASK_TYPE RSC_FRAMDAT_VAL = 0xffffffff;
        constexpr   int RSC_FRAMDAT_VAL_OFFSET = 0;
        constexpr   int RSC_FRAMDAT_VAL_RESET = 0x0;
        // Definitions for RSC_CTRL::RSC_I2C_CSR
        constexpr  XDB::REG_ADDR_TYPE RSC_I2C_CSR = 0x1d70;
        constexpr   XDB::REG_MASK_TYPE RSC_I2C_CSR_BUSY = 0x80000000;
        constexpr   int RSC_I2C_CSR_BUSY_OFFSET = 31;
        constexpr   int RSC_I2C_CSR_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_I2C_CSR_ACT_IDLE = 0x40000000;
        constexpr   int RSC_I2C_CSR_ACT_IDLE_OFFSET = 30;
        constexpr   int RSC_I2C_CSR_ACT_IDLE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_I2C_CSR_SM = 0xf000000;
        constexpr   int RSC_I2C_CSR_SM_OFFSET = 24;
        constexpr   int RSC_I2C_CSR_SM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_I2C_CSR_RD_PTR = 0xc00000;
        constexpr   int RSC_I2C_CSR_RD_PTR_OFFSET = 22;
        constexpr   int RSC_I2C_CSR_RD_PTR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_I2C_CSR_COL_ERR = 0x200000;
        constexpr   int RSC_I2C_CSR_COL_ERR_OFFSET = 21;
        constexpr   int RSC_I2C_CSR_COL_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_I2C_CSR_NAK_ERR = 0x100000;
        constexpr   int RSC_I2C_CSR_NAK_ERR_OFFSET = 20;
        constexpr   int RSC_I2C_CSR_NAK_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_I2C_CSR_NSI_ERR = 0x80000;
        constexpr   int RSC_I2C_CSR_NSI_ERR_OFFSET = 19;
        constexpr   int RSC_I2C_CSR_NSI_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_I2C_CSR_RD_ERR = 0x40000;
        constexpr   int RSC_I2C_CSR_RD_ERR_OFFSET = 18;
        constexpr   int RSC_I2C_CSR_RD_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_I2C_CSR_WR_ERR = 0x10000;
        constexpr   int RSC_I2C_CSR_WR_ERR_OFFSET = 16;
        constexpr   int RSC_I2C_CSR_WR_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_I2C_CSR_SDA_DLY_WE = 0x400;
        constexpr   int RSC_I2C_CSR_SDA_DLY_WE_OFFSET = 10;
        constexpr   int RSC_I2C_CSR_SDA_DLY_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_I2C_CSR_SDA_DLY = 0x300;
        constexpr   int RSC_I2C_CSR_SDA_DLY_OFFSET = 8;
        constexpr   int RSC_I2C_CSR_SDA_DLY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_I2C_CSR_RST = 0x80;
        constexpr   int RSC_I2C_CSR_RST_OFFSET = 7;
        constexpr   int RSC_I2C_CSR_RST_RESET = 0x0;
        // Definitions for RSC_CTRL::RSC_I2C_WR
        constexpr  XDB::REG_ADDR_TYPE RSC_I2C_WR = 0x1d74;
        constexpr   XDB::REG_MASK_TYPE RSC_I2C_WR_RD_RST = 0x20000000;
        constexpr   int RSC_I2C_WR_RD_RST_OFFSET = 29;
        constexpr   int RSC_I2C_WR_RD_RST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_I2C_WR_START = 0x10000000;
        constexpr   int RSC_I2C_WR_START_OFFSET = 28;
        constexpr   int RSC_I2C_WR_START_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_I2C_WR_STOP = 0x8000000;
        constexpr   int RSC_I2C_WR_STOP_OFFSET = 27;
        constexpr   int RSC_I2C_WR_STOP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_I2C_WR_MODE = 0x4000000;
        constexpr   int RSC_I2C_WR_MODE_OFFSET = 26;
        constexpr   int RSC_I2C_WR_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_I2C_WR_SHFT_CNT = 0x3000000;
        constexpr   int RSC_I2C_WR_SHFT_CNT_OFFSET = 24;
        constexpr   int RSC_I2C_WR_SHFT_CNT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_I2C_WR_BYTE2 = 0xff0000;
        constexpr   int RSC_I2C_WR_BYTE2_OFFSET = 16;
        constexpr   int RSC_I2C_WR_BYTE2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_I2C_WR_BYTE1 = 0xff00;
        constexpr   int RSC_I2C_WR_BYTE1_OFFSET = 8;
        constexpr   int RSC_I2C_WR_BYTE1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_I2C_WR_BYTE0 = 0xff;
        constexpr   int RSC_I2C_WR_BYTE0_OFFSET = 0;
        constexpr   int RSC_I2C_WR_BYTE0_RESET = 0x0;
        // Definitions for RSC_CTRL::RSC_I2C_RD
        constexpr  XDB::REG_ADDR_TYPE RSC_I2C_RD = 0x1d78;
        constexpr   XDB::REG_MASK_TYPE RSC_I2C_RD_DAT = 0xffffffff;
        constexpr   int RSC_I2C_RD_DAT_OFFSET = 0;
        constexpr   int RSC_I2C_RD_DAT_RESET = 0x0;
        // Definitions for RSC_CTRL::DBG_RAMDAT_P
        constexpr  XDB::REG_ADDR_TYPE DBG_RAMDAT_P = 0x1df0;
        constexpr   XDB::REG_MASK_TYPE DBG_RAMDAT_P_ADR = 0x3ff00;
        constexpr   int DBG_RAMDAT_P_ADR_OFFSET = 8;
        constexpr   XDB::REG_MASK_TYPE DBG_RAMDAT_P_DBG_EN_WE = 0x80;
        constexpr   int DBG_RAMDAT_P_DBG_EN_WE_OFFSET = 7;
        constexpr   int DBG_RAMDAT_P_DBG_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_RAMDAT_P_DBG_EN = 0x40;
        constexpr   int DBG_RAMDAT_P_DBG_EN_OFFSET = 6;
        constexpr   int DBG_RAMDAT_P_DBG_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_RAMDAT_P_INDEX = 0x3f;
        constexpr   int DBG_RAMDAT_P_INDEX_OFFSET = 0;
        constexpr   int DBG_RAMDAT_P_INDEX_RESET = 0x0;
        // Definitions for RSC_CTRL::DBG_RAMDAT
        constexpr  XDB::REG_ADDR_TYPE DBG_RAMDAT = 0x1df4;
        constexpr   XDB::REG_MASK_TYPE DBG_RAMDAT_VAL = 0xff;
        constexpr   int DBG_RAMDAT_VAL_OFFSET = 0;
        constexpr   int DBG_RAMDAT_VAL_RESET = 0x0;
        // Definitions for RSC_CTRL::STORAGE_LIMIT
        constexpr  XDB::REG_ADDR_TYPE STORAGE_LIMIT = 0x1df8;
        constexpr   XDB::REG_MASK_TYPE STORAGE_LIMIT_VAL = 0x7fffffff;
        constexpr   int STORAGE_LIMIT_VAL_OFFSET = 0;
        constexpr   int STORAGE_LIMIT_VAL_RESET = 0x2fffffff;
        // End Module RSC_CTRL
#ifdef INSTALL_REGTABLE
        void installRegTable(XDB::RegisterTable *tbl) {
            XDB::RegisterTable &myRegs = tbl->addLevel("RSC");
            // Module RSC_CTRL
            myRegs.add(new XDB::RegisterInfo("DBG_RAMDAT", DBG_RAMDAT, 0, 0xff),
                       new XDB::MemHydrant(1024,DBG_RAMDAT_P,DBG_RAMDAT_P_ADR));
            myRegs.add(new XDB::RegisterInfo("DBG_RAMDAT_P", DBG_RAMDAT_P, 0, 0x3ffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(DBG_RAMDAT_P_DBG_EN_WE), static_cast<unsigned int>(DBG_RAMDAT_P_DBG_EN), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("RSC_CPI_FIFO", RSC_CPI_FIFO, 0, 0xffffffff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(RSC_CPI_FIFO_CNT_FIFO_WR), static_cast<unsigned int>(RSC_CPI_FIFO_CNT_FIFO_WR),
                           "RC", static_cast<unsigned int>(RSC_CPI_FIFO_CNT_STORE_ALL), static_cast<unsigned int>(RSC_CPI_FIFO_CNT_STORE_ALL),
                           "W", static_cast<unsigned int>(RSC_CPI_FIFO_DATA), static_cast<unsigned int>(RSC_CPI_FIFO_DATA), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("RSC_CSR", RSC_CSR, 0, 0x180003d),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(RSC_CSR_FIFO_OVF), static_cast<unsigned int>(RSC_CSR_FIFO_OVF),
                           "RC", static_cast<unsigned int>(RSC_CSR_FIFO_UNF), static_cast<unsigned int>(RSC_CSR_FIFO_UNF),
                           "W", static_cast<unsigned int>(RSC_CSR_I2C_CTRL_RST), static_cast<unsigned int>(RSC_CSR_I2C_CTRL_RST),
                           "W", static_cast<unsigned int>(RSC_CSR_RSC_RST), static_cast<unsigned int>(RSC_CSR_RSC_RST),
                           "WE", static_cast<unsigned int>(RSC_CSR_FACTORY_MODE_WE), static_cast<unsigned int>(RSC_CSR_FACTORY_MODE),
                           "W", static_cast<unsigned int>(RSC_CSR_STORE_ALL), static_cast<unsigned int>(RSC_CSR_STORE_ALL), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("RSC_FRAMDAT", RSC_FRAMDAT, 0, 0xffffffff),
                       new XDB::MemHydrant(8192,RSC_FRAMDAT_P,RSC_FRAMDAT_P_ADR));
            myRegs.add(new XDB::RegisterInfo("RSC_FRAMDAT_P", RSC_FRAMDAT_P, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("RSC_I2C_CSR", RSC_I2C_CSR, 0, 0x3d0780),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(RSC_I2C_CSR_COL_ERR), static_cast<unsigned int>(RSC_I2C_CSR_COL_ERR),
                           "RC", static_cast<unsigned int>(RSC_I2C_CSR_NAK_ERR), static_cast<unsigned int>(RSC_I2C_CSR_NAK_ERR),
                           "RC", static_cast<unsigned int>(RSC_I2C_CSR_NSI_ERR), static_cast<unsigned int>(RSC_I2C_CSR_NSI_ERR),
                           "RC", static_cast<unsigned int>(RSC_I2C_CSR_RD_ERR), static_cast<unsigned int>(RSC_I2C_CSR_RD_ERR),
                           "RC", static_cast<unsigned int>(RSC_I2C_CSR_WR_ERR), static_cast<unsigned int>(RSC_I2C_CSR_WR_ERR),
                           "WE", static_cast<unsigned int>(RSC_I2C_CSR_SDA_DLY_WE), static_cast<unsigned int>(RSC_I2C_CSR_SDA_DLY),
                           "W", static_cast<unsigned int>(RSC_I2C_CSR_RST), static_cast<unsigned int>(RSC_I2C_CSR_RST), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("RSC_I2C_RD", RSC_I2C_RD, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("RSC_I2C_WR", RSC_I2C_WR, 0, 0x3fffffff));
            myRegs.add(new XDB::RegisterInfo("STORAGE_LIMIT", STORAGE_LIMIT, 0, 0x7fffffff));
        }
#endif // INSTALL_REGTABLE
      } // End RSC

#ifdef INSTALL_REGTABLE
      void installRegTable(XDB::RegisterTable *tbl) {

        CPIN::installRegTable(tbl);

        HCVI::installRegTable(tbl);

        RSC::installRegTable(tbl);

      }
#endif // INSTALL_REGTABLE
    } // namespace SEG1
    namespace SEG2 {
      namespace CPIN { 
     // Begin Module CPI_SegIF_Page0
        // Definitions for CPI_SegIF_Page0::SEG_DIAG
        constexpr  XDB::REG_ADDR_TYPE SEG_DIAG = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG_DIAG_B3 = 0xff000000;
        constexpr   int SEG_DIAG_B3_OFFSET = 24;
        constexpr   int SEG_DIAG_B3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG_DIAG_B2 = 0xff0000;
        constexpr   int SEG_DIAG_B2_OFFSET = 16;
        constexpr   int SEG_DIAG_B2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG_DIAG_B1 = 0xff00;
        constexpr   int SEG_DIAG_B1_OFFSET = 8;
        constexpr   int SEG_DIAG_B1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG_DIAG_N1 = 0xf0;
        constexpr   int SEG_DIAG_N1_OFFSET = 4;
        constexpr   int SEG_DIAG_N1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG_DIAG_N0 = 0xf;
        constexpr   int SEG_DIAG_N0_OFFSET = 0;
        constexpr   int SEG_DIAG_N0_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::TAGDELAY
        constexpr  XDB::REG_ADDR_TYPE TAGDELAY = 0x4;
        constexpr   XDB::REG_MASK_TYPE TAGDELAY_TAG = 0xff000000;
        constexpr   int TAGDELAY_TAG_OFFSET = 24;
        constexpr   int TAGDELAY_TAG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TAGDELAY_DLY = 0xffffff;
        constexpr   int TAGDELAY_DLY_OFFSET = 0;
        constexpr   int TAGDELAY_DLY_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::SEG_STATL
        constexpr  XDB::REG_ADDR_TYPE SEG_STATL = 0x8;
        constexpr   XDB::REG_MASK_TYPE SEG_STATL_PBITS = 0xffff0000;
        constexpr   int SEG_STATL_PBITS_OFFSET = 16;
        constexpr   int SEG_STATL_PBITS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG_STATL_STL_STP = 0x8000;
        constexpr   int SEG_STATL_STL_STP_OFFSET = 15;
        constexpr   int SEG_STATL_STL_STP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG_STATL_STL_DSQ = 0x4000;
        constexpr   int SEG_STATL_STL_DSQ_OFFSET = 14;
        constexpr   int SEG_STATL_STL_DSQ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG_STATL_DMA_ERR = 0x2000;
        constexpr   int SEG_STATL_DMA_ERR_OFFSET = 13;
        constexpr   int SEG_STATL_DMA_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG_STATL_DMA_BUSY = 0x1000;
        constexpr   int SEG_STATL_DMA_BUSY_OFFSET = 12;
        constexpr   int SEG_STATL_DMA_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG_STATL_STP_ERR = 0x800;
        constexpr   int SEG_STATL_STP_ERR_OFFSET = 11;
        constexpr   int SEG_STATL_STP_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG_STATL_STP_BUSY = 0x400;
        constexpr   int SEG_STATL_STP_BUSY_OFFSET = 10;
        constexpr   int SEG_STATL_STP_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG_STATL_SEG_ERR = 0x200;
        constexpr   int SEG_STATL_SEG_ERR_OFFSET = 9;
        constexpr   int SEG_STATL_SEG_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG_STATL_SGB_OFF = 0x100;
        constexpr   int SEG_STATL_SGB_OFF_OFFSET = 8;
        constexpr   int SEG_STATL_SGB_OFF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG_STATL_DSQ_ERR = 0x8;
        constexpr   int SEG_STATL_DSQ_ERR_OFFSET = 3;
        constexpr   int SEG_STATL_DSQ_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG_STATL_DSQ_BUSY = 0x4;
        constexpr   int SEG_STATL_DSQ_BUSY_OFFSET = 2;
        constexpr   int SEG_STATL_DSQ_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG_STATL_MF_DATA = 0x2;
        constexpr   int SEG_STATL_MF_DATA_OFFSET = 1;
        constexpr   int SEG_STATL_MF_DATA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG_STATL_DAC_NZ = 0x1;
        constexpr   int SEG_STATL_DAC_NZ_OFFSET = 0;
        constexpr   int SEG_STATL_DAC_NZ_RESET = 0x1;
        // Definitions for CPI_SegIF_Page0::SEG_STATU
        constexpr  XDB::REG_ADDR_TYPE SEG_STATU = 0xc;
        constexpr   XDB::REG_MASK_TYPE SEG_STATU_TAG = 0xff000000;
        constexpr   int SEG_STATU_TAG_OFFSET = 24;
        constexpr   int SEG_STATU_TAG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG_STATU_PBITS = 0xffffff;
        constexpr   int SEG_STATU_PBITS_OFFSET = 0;
        constexpr   int SEG_STATU_PBITS_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::SBUS_CTL
        constexpr  XDB::REG_ADDR_TYPE SBUS_CTL = 0x10;
        constexpr   XDB::REG_MASK_TYPE SBUS_CTL_RST = 0x80000000;
        constexpr   int SBUS_CTL_RST_OFFSET = 31;
        constexpr   int SBUS_CTL_RST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SBUS_CTL_REFRATE_WE = 0x80000;
        constexpr   int SBUS_CTL_REFRATE_WE_OFFSET = 19;
        constexpr   XDB::REG_MASK_TYPE SBUS_CTL_REFRATE = 0x70000;
        constexpr   int SBUS_CTL_REFRATE_OFFSET = 16;
        constexpr   int SBUS_CTL_REFRATE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SBUS_CTL_ST_DSQ_WE = 0x8000;
        constexpr   int SBUS_CTL_ST_DSQ_WE_OFFSET = 15;
        constexpr   int SBUS_CTL_ST_DSQ_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SBUS_CTL_ST_DSQ = 0x4000;
        constexpr   int SBUS_CTL_ST_DSQ_OFFSET = 14;
        constexpr   int SBUS_CTL_ST_DSQ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SBUS_CTL_ST_STP_WE = 0x2000;
        constexpr   int SBUS_CTL_ST_STP_WE_OFFSET = 13;
        constexpr   int SBUS_CTL_ST_STP_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SBUS_CTL_ST_STP = 0x1000;
        constexpr   int SBUS_CTL_ST_STP_OFFSET = 12;
        constexpr   int SBUS_CTL_ST_STP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SBUS_CTL_EEVL_WE = 0x400;
        constexpr   int SBUS_CTL_EEVL_WE_OFFSET = 10;
        constexpr   int SBUS_CTL_EEVL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SBUS_CTL_EEVL = 0x300;
        constexpr   int SBUS_CTL_EEVL_OFFSET = 8;
        constexpr   int SBUS_CTL_EEVL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SBUS_CTL_TMO_WE = 0x80;
        constexpr   int SBUS_CTL_TMO_WE_OFFSET = 7;
        constexpr   int SBUS_CTL_TMO_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SBUS_CTL_TMO = 0x7f;
        constexpr   int SBUS_CTL_TMO_OFFSET = 0;
        constexpr   int SBUS_CTL_TMO_RESET = 0xa;
        // Definitions for CPI_SegIF_Page0::SBUS_STAT
        constexpr  XDB::REG_ADDR_TYPE SBUS_STAT = 0x14;
        constexpr   XDB::REG_MASK_TYPE SBUS_STAT_CMQ_ST = 0xf0000;
        constexpr   int SBUS_STAT_CMQ_ST_OFFSET = 16;
        constexpr   int SBUS_STAT_CMQ_ST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SBUS_STAT_REF = 0x800;
        constexpr   int SBUS_STAT_REF_OFFSET = 11;
        constexpr   int SBUS_STAT_REF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SBUS_STAT_RATE = 0x400;
        constexpr   int SBUS_STAT_RATE_OFFSET = 10;
        constexpr   int SBUS_STAT_RATE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SBUS_STAT_RD_TO = 0x40;
        constexpr   int SBUS_STAT_RD_TO_OFFSET = 6;
        constexpr   int SBUS_STAT_RD_TO_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SBUS_STAT_SB_ERR = 0x20;
        constexpr   int SBUS_STAT_SB_ERR_OFFSET = 5;
        constexpr   int SBUS_STAT_SB_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SBUS_STAT_SB_HLD = 0x10;
        constexpr   int SBUS_STAT_SB_HLD_OFFSET = 4;
        constexpr   int SBUS_STAT_SB_HLD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SBUS_STAT_P0_TO = 0x8;
        constexpr   int SBUS_STAT_P0_TO_OFFSET = 3;
        constexpr   int SBUS_STAT_P0_TO_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SBUS_STAT_SB_TO = 0x4;
        constexpr   int SBUS_STAT_SB_TO_OFFSET = 2;
        constexpr   int SBUS_STAT_SB_TO_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SBUS_STAT_LFSR_ERR = 0x2;
        constexpr   int SBUS_STAT_LFSR_ERR_OFFSET = 1;
        constexpr   int SBUS_STAT_LFSR_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SBUS_STAT_SB_OFF = 0x1;
        constexpr   int SBUS_STAT_SB_OFF_OFFSET = 0;
        constexpr   int SBUS_STAT_SB_OFF_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::SEG_LFSR
        constexpr  XDB::REG_ADDR_TYPE SEG_LFSR = 0x18;
        constexpr   XDB::REG_MASK_TYPE SEG_LFSR_SEED = 0xffffffff;
        constexpr   int SEG_LFSR_SEED_OFFSET = 0;
        constexpr   int SEG_LFSR_SEED_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::SEG_LFSRU
        constexpr  XDB::REG_ADDR_TYPE SEG_LFSRU = 0x1c;
        constexpr   XDB::REG_MASK_TYPE SEG_LFSRU_SEED = 0xffffffff;
        constexpr   int SEG_LFSRU_SEED_OFFSET = 0;
        constexpr   int SEG_LFSRU_SEED_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::DMA_CSR
        constexpr  XDB::REG_ADDR_TYPE DMA_CSR = 0x20;
        constexpr   XDB::REG_MASK_TYPE DMA_CSR_DT_P = 0x7fc00000;
        constexpr   int DMA_CSR_DT_P_OFFSET = 22;
        constexpr   int DMA_CSR_DT_P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DMA_CSR_MRX_ERR = 0x200000;
        constexpr   int DMA_CSR_MRX_ERR_OFFSET = 21;
        constexpr   int DMA_CSR_MRX_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DMA_CSR_RDR_ERR = 0x100000;
        constexpr   int DMA_CSR_RDR_ERR_OFFSET = 20;
        constexpr   int DMA_CSR_RDR_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DMA_CSR_SPF_ERR = 0x80000;
        constexpr   int DMA_CSR_SPF_ERR_OFFSET = 19;
        constexpr   int DMA_CSR_SPF_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DMA_CSR_CPL_ERR = 0x40000;
        constexpr   int DMA_CSR_CPL_ERR_OFFSET = 18;
        constexpr   int DMA_CSR_CPL_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DMA_CSR_SEQ_ERR = 0x20000;
        constexpr   int DMA_CSR_SEQ_ERR_OFFSET = 17;
        constexpr   int DMA_CSR_SEQ_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DMA_CSR_BSY = 0x10000;
        constexpr   int DMA_CSR_BSY_OFFSET = 16;
        constexpr   int DMA_CSR_BSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DMA_CSR_EN_WE = 0x2000;
        constexpr   int DMA_CSR_EN_WE_OFFSET = 13;
        constexpr   int DMA_CSR_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DMA_CSR_EN = 0x1000;
        constexpr   int DMA_CSR_EN_OFFSET = 12;
        constexpr   int DMA_CSR_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DMA_CSR_SZ_WE = 0x200;
        constexpr   int DMA_CSR_SZ_WE_OFFSET = 9;
        constexpr   int DMA_CSR_SZ_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DMA_CSR_SZ = 0x1ff;
        constexpr   int DMA_CSR_SZ_OFFSET = 0;
        constexpr   int DMA_CSR_SZ_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::DMA_CPUL
        constexpr  XDB::REG_ADDR_TYPE DMA_CPUL = 0x24;
        constexpr   XDB::REG_MASK_TYPE DMA_CPUL_ADR = 0xfffffffc;
        constexpr   int DMA_CPUL_ADR_OFFSET = 2;
        constexpr   int DMA_CPUL_ADR_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::DMA_CPUU
        constexpr  XDB::REG_ADDR_TYPE DMA_CPUU = 0x28;
        constexpr   XDB::REG_MASK_TYPE DMA_CPUU_ADR = 0xffffffff;
        constexpr   int DMA_CPUU_ADR_OFFSET = 0;
        constexpr   int DMA_CPUU_ADR_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::DSQ_CTL
        constexpr  XDB::REG_ADDR_TYPE DSQ_CTL = 0x30;
        constexpr   XDB::REG_MASK_TYPE DSQ_CTL_FL_MF = 0x10000000;
        constexpr   int DSQ_CTL_FL_MF_OFFSET = 28;
        constexpr   int DSQ_CTL_FL_MF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_CTL_DMAEN_WE = 0x8000000;
        constexpr   int DSQ_CTL_DMAEN_WE_OFFSET = 27;
        constexpr   int DSQ_CTL_DMAEN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_CTL_DMAEN = 0x4000000;
        constexpr   int DSQ_CTL_DMAEN_OFFSET = 26;
        constexpr   int DSQ_CTL_DMAEN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_CTL_EN_WE = 0x2000000;
        constexpr   int DSQ_CTL_EN_WE_OFFSET = 25;
        constexpr   int DSQ_CTL_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_CTL_EN = 0x1000000;
        constexpr   int DSQ_CTL_EN_OFFSET = 24;
        constexpr   int DSQ_CTL_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_CTL_OFST_WE = 0x200000;
        constexpr   int DSQ_CTL_OFST_WE_OFFSET = 21;
        constexpr   int DSQ_CTL_OFST_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_CTL_OFST = 0x1fffff;
        constexpr   int DSQ_CTL_OFST_OFFSET = 0;
        constexpr   int DSQ_CTL_OFST_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::DSQ_STAT
        constexpr  XDB::REG_ADDR_TYPE DSQ_STAT = 0x34;
        constexpr   XDB::REG_MASK_TYPE DSQ_STAT_MF_UF = 0x4000000;
        constexpr   int DSQ_STAT_MF_UF_OFFSET = 26;
        constexpr   int DSQ_STAT_MF_UF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_STAT_P0RD_ER = 0x2000000;
        constexpr   int DSQ_STAT_P0RD_ER_OFFSET = 25;
        constexpr   int DSQ_STAT_P0RD_ER_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_STAT_P0WR_ER = 0x1000000;
        constexpr   int DSQ_STAT_P0WR_ER_OFFSET = 24;
        constexpr   int DSQ_STAT_P0WR_ER_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_STAT_LEF3 = 0x800000;
        constexpr   int DSQ_STAT_LEF3_OFFSET = 23;
        constexpr   int DSQ_STAT_LEF3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_STAT_LEF2 = 0x400000;
        constexpr   int DSQ_STAT_LEF2_OFFSET = 22;
        constexpr   int DSQ_STAT_LEF2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_STAT_LEF1 = 0x200000;
        constexpr   int DSQ_STAT_LEF1_OFFSET = 21;
        constexpr   int DSQ_STAT_LEF1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_STAT_LEF0 = 0x100000;
        constexpr   int DSQ_STAT_LEF0_OFFSET = 20;
        constexpr   int DSQ_STAT_LEF0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_STAT_EF3 = 0x80000;
        constexpr   int DSQ_STAT_EF3_OFFSET = 19;
        constexpr   int DSQ_STAT_EF3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_STAT_EF2 = 0x40000;
        constexpr   int DSQ_STAT_EF2_OFFSET = 18;
        constexpr   int DSQ_STAT_EF2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_STAT_EF1 = 0x20000;
        constexpr   int DSQ_STAT_EF1_OFFSET = 17;
        constexpr   int DSQ_STAT_EF1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_STAT_EF0 = 0x10000;
        constexpr   int DSQ_STAT_EF0_OFFSET = 16;
        constexpr   int DSQ_STAT_EF0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_STAT_TOST = 0xc000;
        constexpr   int DSQ_STAT_TOST_OFFSET = 14;
        constexpr   XDB::REG_MASK_TYPE DSQ_STAT_CRST = 0x3000;
        constexpr   int DSQ_STAT_CRST_OFFSET = 12;
        constexpr   int DSQ_STAT_CRST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_STAT_T2ST = 0xc00;
        constexpr   int DSQ_STAT_T2ST_OFFSET = 10;
        constexpr   int DSQ_STAT_T2ST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_STAT_T1ST = 0x300;
        constexpr   int DSQ_STAT_T1ST_OFFSET = 8;
        constexpr   int DSQ_STAT_T1ST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_STAT_HCND = 0xf0;
        constexpr   int DSQ_STAT_HCND_OFFSET = 4;
        constexpr   int DSQ_STAT_HCND_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_STAT_SQ_ERR = 0x8;
        constexpr   int DSQ_STAT_SQ_ERR_OFFSET = 3;
        constexpr   int DSQ_STAT_SQ_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_STAT_MF_OF = 0x4;
        constexpr   int DSQ_STAT_MF_OF_OFFSET = 2;
        constexpr   int DSQ_STAT_MF_OF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_STAT_MFC_OF = 0x2;
        constexpr   int DSQ_STAT_MFC_OF_OFFSET = 1;
        constexpr   int DSQ_STAT_MFC_OF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_STAT_BSY = 0x1;
        constexpr   int DSQ_STAT_BSY_OFFSET = 0;
        constexpr   int DSQ_STAT_BSY_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::DSQ_BASE
        constexpr  XDB::REG_ADDR_TYPE DSQ_BASE = 0x38;
        constexpr   XDB::REG_MASK_TYPE DSQ_BASE_BNK_WE = 0x4000000;
        constexpr   int DSQ_BASE_BNK_WE_OFFSET = 26;
        constexpr   int DSQ_BASE_BNK_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_BASE_BNK = 0x3800000;
        constexpr   int DSQ_BASE_BNK_OFFSET = 23;
        constexpr   int DSQ_BASE_BNK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_BASE_OFST_WE = 0x400000;
        constexpr   int DSQ_BASE_OFST_WE_OFFSET = 22;
        constexpr   int DSQ_BASE_OFST_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_BASE_OFST = 0x3ffffe;
        constexpr   int DSQ_BASE_OFST_OFFSET = 1;
        constexpr   int DSQ_BASE_OFST_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::DSQ_MCTR
        constexpr  XDB::REG_ADDR_TYPE DSQ_MCTR = 0x3c;
        constexpr   XDB::REG_MASK_TYPE DSQ_MCTR_CNT = 0xffffff;
        constexpr   int DSQ_MCTR_CNT_OFFSET = 0;
        constexpr   int DSQ_MCTR_CNT_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::DSQ_MFIFO
        constexpr  XDB::REG_ADDR_TYPE DSQ_MFIFO = 0x40;
        constexpr   XDB::REG_MASK_TYPE DSQ_MFIFO_DAT = 0xffffffff;
        constexpr   int DSQ_MFIFO_DAT_OFFSET = 0;
        constexpr   int DSQ_MFIFO_DAT_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::DSQ_MFIFO_P
        constexpr  XDB::REG_ADDR_TYPE DSQ_MFIFO_P = 0x44;
        constexpr   XDB::REG_MASK_TYPE DSQ_MFIFO_P_WCNT = 0x1ff0000;
        constexpr   int DSQ_MFIFO_P_WCNT_OFFSET = 16;
        constexpr   int DSQ_MFIFO_P_WCNT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_MFIFO_P_ADR = 0xff;
        constexpr   int DSQ_MFIFO_P_ADR_OFFSET = 0;
        constexpr   int DSQ_MFIFO_P_ADR_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::DSQ_MEM
        constexpr  XDB::REG_ADDR_TYPE DSQ_MEM = 0x48;
        constexpr   XDB::REG_MASK_TYPE DSQ_MEM_DAT = 0xffffffff;
        constexpr   int DSQ_MEM_DAT_OFFSET = 0;
        constexpr   int DSQ_MEM_DAT_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::DSQ_MEM_P
        constexpr  XDB::REG_ADDR_TYPE DSQ_MEM_P = 0x4c;
        constexpr   XDB::REG_MASK_TYPE DSQ_MEM_P_BNK = 0x1c00000;
        constexpr   int DSQ_MEM_P_BNK_OFFSET = 22;
        constexpr   int DSQ_MEM_P_BNK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_MEM_P_ADR = 0x3fffff;
        constexpr   int DSQ_MEM_P_ADR_OFFSET = 0;
        constexpr   int DSQ_MEM_P_ADR_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::STP_CSR
        constexpr  XDB::REG_ADDR_TYPE STP_CSR = 0x58;
        constexpr   XDB::REG_MASK_TYPE STP_CSR_CPOS = 0xff0000;
        constexpr   int STP_CSR_CPOS_OFFSET = 16;
        constexpr   int STP_CSR_CPOS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STP_CSR_BSY = 0x8000;
        constexpr   int STP_CSR_BSY_OFFSET = 15;
        constexpr   int STP_CSR_BSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STP_CSR_RD_ERR = 0x4000;
        constexpr   int STP_CSR_RD_ERR_OFFSET = 14;
        constexpr   int STP_CSR_RD_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STP_CSR_P0_ERR = 0x2000;
        constexpr   int STP_CSR_P0_ERR_OFFSET = 13;
        constexpr   int STP_CSR_P0_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STP_CSR_SQ_ERR = 0x1000;
        constexpr   int STP_CSR_SQ_ERR_OFFSET = 12;
        constexpr   int STP_CSR_SQ_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STP_CSR_EN_WE = 0x800;
        constexpr   int STP_CSR_EN_WE_OFFSET = 11;
        constexpr   int STP_CSR_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STP_CSR_EN = 0x400;
        constexpr   int STP_CSR_EN_OFFSET = 10;
        constexpr   int STP_CSR_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STP_CSR_TSZ_WE = 0x100;
        constexpr   int STP_CSR_TSZ_WE_OFFSET = 8;
        constexpr   int STP_CSR_TSZ_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STP_CSR_TSZ = 0xff;
        constexpr   int STP_CSR_TSZ_OFFSET = 0;
        constexpr   int STP_CSR_TSZ_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::STP_INSTR
        constexpr  XDB::REG_ADDR_TYPE STP_INSTR = 0x50;
        constexpr   XDB::REG_MASK_TYPE STP_INSTR_DAT = 0xffffffff;
        constexpr   int STP_INSTR_DAT_OFFSET = 0;
        constexpr   int STP_INSTR_DAT_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::STP_INSTR_P
        constexpr  XDB::REG_ADDR_TYPE STP_INSTR_P = 0x54;
        constexpr   XDB::REG_MASK_TYPE STP_INSTR_P_ADR = 0x1ff;
        constexpr   int STP_INSTR_P_ADR_OFFSET = 0;
        constexpr   int STP_INSTR_P_ADR_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::JTAG_CSR
        constexpr  XDB::REG_ADDR_TYPE JTAG_CSR = 0x60;
        constexpr   XDB::REG_MASK_TYPE JTAG_CSR_BUSY = 0x80000000;
        constexpr   int JTAG_CSR_BUSY_OFFSET = 31;
        constexpr   int JTAG_CSR_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE JTAG_CSR_SM = 0x7000000;
        constexpr   int JTAG_CSR_SM_OFFSET = 24;
        constexpr   int JTAG_CSR_SM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE JTAG_CSR_RD1_ERR = 0x40000;
        constexpr   int JTAG_CSR_RD1_ERR_OFFSET = 18;
        constexpr   int JTAG_CSR_RD1_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE JTAG_CSR_RD0_ERR = 0x20000;
        constexpr   int JTAG_CSR_RD0_ERR_OFFSET = 17;
        constexpr   int JTAG_CSR_RD0_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE JTAG_CSR_WR_ERR = 0x10000;
        constexpr   int JTAG_CSR_WR_ERR_OFFSET = 16;
        constexpr   int JTAG_CSR_WR_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE JTAG_CSR_GLBL_WE = 0x200;
        constexpr   int JTAG_CSR_GLBL_WE_OFFSET = 9;
        constexpr   int JTAG_CSR_GLBL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE JTAG_CSR_GLBL_OE1 = 0x100;
        constexpr   int JTAG_CSR_GLBL_OE1_OFFSET = 8;
        constexpr   int JTAG_CSR_GLBL_OE1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE JTAG_CSR_GLBL_OE0 = 0x80;
        constexpr   int JTAG_CSR_GLBL_OE0_OFFSET = 7;
        constexpr   int JTAG_CSR_GLBL_OE0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE JTAG_CSR_PORT_WE = 0x40;
        constexpr   int JTAG_CSR_PORT_WE_OFFSET = 6;
        constexpr   int JTAG_CSR_PORT_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE JTAG_CSR_PORT1_EN = 0x20;
        constexpr   int JTAG_CSR_PORT1_EN_OFFSET = 5;
        constexpr   int JTAG_CSR_PORT1_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE JTAG_CSR_PORT0_EN = 0x10;
        constexpr   int JTAG_CSR_PORT0_EN_OFFSET = 4;
        constexpr   int JTAG_CSR_PORT0_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE JTAG_CSR_SPEED_WE = 0x4;
        constexpr   int JTAG_CSR_SPEED_WE_OFFSET = 2;
        constexpr   int JTAG_CSR_SPEED_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE JTAG_CSR_SPEED = 0x3;
        constexpr   int JTAG_CSR_SPEED_OFFSET = 0;
        constexpr   int JTAG_CSR_SPEED_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::JTAG_WR
        constexpr  XDB::REG_ADDR_TYPE JTAG_WR = 0x64;
        constexpr   XDB::REG_MASK_TYPE JTAG_WR_SHFT_CNT = 0x70000;
        constexpr   int JTAG_WR_SHFT_CNT_OFFSET = 16;
        constexpr   int JTAG_WR_SHFT_CNT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE JTAG_WR_TMS = 0xff00;
        constexpr   int JTAG_WR_TMS_OFFSET = 8;
        constexpr   int JTAG_WR_TMS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE JTAG_WR_TDI = 0xff;
        constexpr   int JTAG_WR_TDI_OFFSET = 0;
        constexpr   int JTAG_WR_TDI_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::JTAG_RD0
        constexpr  XDB::REG_ADDR_TYPE JTAG_RD0 = 0x68;
        constexpr   XDB::REG_MASK_TYPE JTAG_RD0_DAT = 0xffffffff;
        constexpr   int JTAG_RD0_DAT_OFFSET = 0;
        constexpr   int JTAG_RD0_DAT_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::JTAG_RD1
        constexpr  XDB::REG_ADDR_TYPE JTAG_RD1 = 0x6c;
        constexpr   XDB::REG_MASK_TYPE JTAG_RD1_DAT = 0xffffffff;
        constexpr   int JTAG_RD1_DAT_OFFSET = 0;
        constexpr   int JTAG_RD1_DAT_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::EVDSQ
        constexpr  XDB::REG_ADDR_TYPE EVDSQ = 0xd0;
        constexpr   XDB::REG_MASK_TYPE EVDSQ_PTR_WE = 0x8000;
        constexpr   int EVDSQ_PTR_WE_OFFSET = 15;
        constexpr   int EVDSQ_PTR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVDSQ_PTR = 0x6000;
        constexpr   int EVDSQ_PTR_OFFSET = 13;
        constexpr   int EVDSQ_PTR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVDSQ_OPC_WE = 0x1000;
        constexpr   int EVDSQ_OPC_WE_OFFSET = 12;
        constexpr   int EVDSQ_OPC_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVDSQ_OPC = 0xf00;
        constexpr   int EVDSQ_OPC_OFFSET = 8;
        constexpr   int EVDSQ_OPC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVDSQ_EV = 0xff;
        constexpr   int EVDSQ_EV_OFFSET = 0;
        constexpr   int EVDSQ_EV_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::EVMAP
        constexpr  XDB::REG_ADDR_TYPE EVMAP = 0xd4;
        constexpr   XDB::REG_MASK_TYPE EVMAP_PTR_WE = 0x10000000;
        constexpr   int EVMAP_PTR_WE_OFFSET = 28;
        constexpr   int EVMAP_PTR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVMAP_OUT = 0x8000000;
        constexpr   int EVMAP_OUT_OFFSET = 27;
        constexpr   int EVMAP_OUT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVMAP_PTR = 0x7000000;
        constexpr   int EVMAP_PTR_OFFSET = 24;
        constexpr   int EVMAP_PTR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVMAP_OPID_WE = 0x100000;
        constexpr   int EVMAP_OPID_WE_OFFSET = 20;
        constexpr   int EVMAP_OPID_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVMAP_OPID = 0xff000;
        constexpr   int EVMAP_OPID_OFFSET = 12;
        constexpr   int EVMAP_OPID_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVMAP_SHRID = 0x700;
        constexpr   int EVMAP_SHRID_OFFSET = 8;
        constexpr   int EVMAP_SHRID_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVMAP_EV_WE = 0x8;
        constexpr   int EVMAP_EV_WE_OFFSET = 3;
        constexpr   int EVMAP_EV_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVMAP_EV = 0x7;
        constexpr   int EVMAP_EV_OFFSET = 0;
        constexpr   int EVMAP_EV_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::EVGEN
        constexpr  XDB::REG_ADDR_TYPE EVGEN = 0xd8;
        constexpr   XDB::REG_MASK_TYPE EVGEN_FRM_WE = 0x2000000;
        constexpr   int EVGEN_FRM_WE_OFFSET = 25;
        constexpr   XDB::REG_MASK_TYPE EVGEN_FRM = 0x1000000;
        constexpr   int EVGEN_FRM_OFFSET = 24;
        constexpr   int EVGEN_FRM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVGEN_DONE_WE = 0x800000;
        constexpr   int EVGEN_DONE_WE_OFFSET = 23;
        constexpr   int EVGEN_DONE_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVGEN_DONE = 0x300000;
        constexpr   int EVGEN_DONE_OFFSET = 20;
        constexpr   int EVGEN_DONE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVGEN_EV_WE = 0x10000;
        constexpr   int EVGEN_EV_WE_OFFSET = 16;
        constexpr   int EVGEN_EV_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVGEN_LEV = 0xff00;
        constexpr   int EVGEN_LEV_OFFSET = 8;
        constexpr   int EVGEN_LEV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVGEN_EV = 0xff;
        constexpr   int EVGEN_EV_OFFSET = 0;
        constexpr   int EVGEN_EV_RESET = 0x0;
        // Definitions for CPI_SegIF_Page0::EVTRG_DLY
        constexpr  XDB::REG_ADDR_TYPE EVTRG_DLY = 0xdc;
        constexpr   XDB::REG_MASK_TYPE EVTRG_DLY_ENEVA_WE = 0x80;
        constexpr   int EVTRG_DLY_ENEVA_WE_OFFSET = 7;
        constexpr   XDB::REG_MASK_TYPE EVTRG_DLY_ENEVA = 0x40;
        constexpr   int EVTRG_DLY_ENEVA_OFFSET = 6;
        constexpr   int EVTRG_DLY_ENEVA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVTRG_DLY_SCDLY_WE = 0x20;
        constexpr   int EVTRG_DLY_SCDLY_WE_OFFSET = 5;
        constexpr   XDB::REG_MASK_TYPE EVTRG_DLY_SCDLY = 0x1f;
        constexpr   int EVTRG_DLY_SCDLY_OFFSET = 0;
        constexpr   int EVTRG_DLY_SCDLY_RESET = 0x0;
      // End Module CPI_SegIF_Page0
      // Begin Module CPI_SegRemote_Page0
        // Definitions for CPI_SegRemote_Page0::EVRGEN
        constexpr  XDB::REG_ADDR_TYPE EVRGEN = 0xe0;
        constexpr   XDB::REG_MASK_TYPE EVRGEN_FLDBG = 0x1000000;
        constexpr   int EVRGEN_FLDBG_OFFSET = 24;
        constexpr   XDB::REG_MASK_TYPE EVRGEN_DONE_WE = 0x800000;
        constexpr   int EVRGEN_DONE_WE_OFFSET = 23;
        constexpr   int EVRGEN_DONE_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVRGEN_DONE = 0x300000;
        constexpr   int EVRGEN_DONE_OFFSET = 20;
        constexpr   int EVRGEN_DONE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVRGEN_EV_WE = 0x10000;
        constexpr   int EVRGEN_EV_WE_OFFSET = 16;
        constexpr   int EVRGEN_EV_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVRGEN_LEV = 0xff00;
        constexpr   int EVRGEN_LEV_OFFSET = 8;
        constexpr   int EVRGEN_LEV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVRGEN_EV = 0xff;
        constexpr   int EVRGEN_EV_OFFSET = 0;
        constexpr   int EVRGEN_EV_RESET = 0x0;
        // Definitions for CPI_SegRemote_Page0::EVRDBG
        constexpr  XDB::REG_ADDR_TYPE EVRDBG = 0xe4;
        constexpr   XDB::REG_MASK_TYPE EVRDBG_ALGN_EN = 0x80000000;
        constexpr   int EVRDBG_ALGN_EN_OFFSET = 31;
        constexpr   int EVRDBG_ALGN_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVRDBG_FRC_WE = 0x40000000;
        constexpr   int EVRDBG_FRC_WE_OFFSET = 30;
        constexpr   XDB::REG_MASK_TYPE EVRDBG_FRC = 0x20000000;
        constexpr   int EVRDBG_FRC_OFFSET = 29;
        constexpr   int EVRDBG_FRC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVRDBG_XDAT = 0x1f800000;
        constexpr   int EVRDBG_XDAT_OFFSET = 23;
        constexpr   XDB::REG_MASK_TYPE EVRDBG_FAIL = 0x300000;
        constexpr   int EVRDBG_FAIL_OFFSET = 20;
        constexpr   int EVRDBG_FAIL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVRDBG_OPC = 0xf0000;
        constexpr   int EVRDBG_OPC_OFFSET = 16;
        constexpr   int EVRDBG_OPC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVRDBG_OPR = 0xff00;
        constexpr   int EVRDBG_OPR_OFFSET = 8;
        constexpr   int EVRDBG_OPR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVRDBG_EV = 0xff;
        constexpr   int EVRDBG_EV_OFFSET = 0;
        constexpr   int EVRDBG_EV_RESET = 0x0;
        // Definitions for CPI_SegRemote_Page0::SBUS_LFSR
        constexpr  XDB::REG_ADDR_TYPE SBUS_LFSR = 0xe8;
        constexpr   XDB::REG_MASK_TYPE SBUS_LFSR_SEED = 0xffffffff;
        constexpr   int SBUS_LFSR_SEED_OFFSET = 0;
        constexpr   int SBUS_LFSR_SEED_RESET = 0x0;
        // Definitions for CPI_SegRemote_Page0::SBUS_LFSRU
        constexpr  XDB::REG_ADDR_TYPE SBUS_LFSRU = 0xec;
        constexpr   XDB::REG_MASK_TYPE SBUS_LFSRU_SEED = 0xffffffff;
        constexpr   int SBUS_LFSRU_SEED_OFFSET = 0;
        constexpr   int SBUS_LFSRU_SEED_RESET = 0x0;
        // Definitions for CPI_SegRemote_Page0::RSRC_MSK
        constexpr  XDB::REG_ADDR_TYPE RSRC_MSK = 0xf0;
        constexpr   XDB::REG_MASK_TYPE RSRC_MSK_DATA = 0xffffffff;
        constexpr   int RSRC_MSK_DATA_OFFSET = 0;
        constexpr   int RSRC_MSK_DATA_RESET = 0x0;
        // Definitions for CPI_SegRemote_Page0::RSRC_MSK_P
        constexpr  XDB::REG_ADDR_TYPE RSRC_MSK_P = 0xf4;
        constexpr   XDB::REG_MASK_TYPE RSRC_MSK_P_RM_EXT = 0x7000000;
        constexpr   int RSRC_MSK_P_RM_EXT_OFFSET = 24;
        constexpr   int RSRC_MSK_P_RM_EXT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSRC_MSK_P_RM_WR = 0x800000;
        constexpr   int RSRC_MSK_P_RM_WR_OFFSET = 23;
        constexpr   int RSRC_MSK_P_RM_WR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSRC_MSK_P_RM_RD = 0x400000;
        constexpr   int RSRC_MSK_P_RM_RD_OFFSET = 22;
        constexpr   int RSRC_MSK_P_RM_RD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSRC_MSK_P_SBUS_LFSR_SPD_WE = 0x200000;
        constexpr   int RSRC_MSK_P_SBUS_LFSR_SPD_WE_OFFSET = 21;
        constexpr   XDB::REG_MASK_TYPE RSRC_MSK_P_SBUS_LFSR_SPD = 0x180000;
        constexpr   int RSRC_MSK_P_SBUS_LFSR_SPD_OFFSET = 19;
        constexpr   int RSRC_MSK_P_SBUS_LFSR_SPD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSRC_MSK_P_SBUS_LFSR_ERR = 0x40000;
        constexpr   int RSRC_MSK_P_SBUS_LFSR_ERR_OFFSET = 18;
        constexpr   int RSRC_MSK_P_SBUS_LFSR_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSRC_MSK_P_MAXR = 0x3ff00;
        constexpr   int RSRC_MSK_P_MAXR_OFFSET = 8;
        constexpr   int RSRC_MSK_P_MAXR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSRC_MSK_P_CLR = 0x80;
        constexpr   int RSRC_MSK_P_CLR_OFFSET = 7;
        constexpr   int RSRC_MSK_P_CLR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSRC_MSK_P_ADR_WE = 0x40;
        constexpr   int RSRC_MSK_P_ADR_WE_OFFSET = 6;
        constexpr   int RSRC_MSK_P_ADR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSRC_MSK_P_ADR = 0x3f;
        constexpr   int RSRC_MSK_P_ADR_OFFSET = 0;
        constexpr   int RSRC_MSK_P_ADR_RESET = 0x0;
        // Definitions for CPI_SegRemote_Page0::FPGA_DIAG
        constexpr  XDB::REG_ADDR_TYPE FPGA_DIAG = 0xf8;
        constexpr   XDB::REG_MASK_TYPE FPGA_DIAG_B3 = 0xff000000;
        constexpr   int FPGA_DIAG_B3_OFFSET = 24;
        constexpr   int FPGA_DIAG_B3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FPGA_DIAG_B2 = 0xff0000;
        constexpr   int FPGA_DIAG_B2_OFFSET = 16;
        constexpr   int FPGA_DIAG_B2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FPGA_DIAG_B1 = 0xff00;
        constexpr   int FPGA_DIAG_B1_OFFSET = 8;
        constexpr   int FPGA_DIAG_B1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FPGA_DIAG_N1 = 0xf0;
        constexpr   int FPGA_DIAG_N1_OFFSET = 4;
        constexpr   int FPGA_DIAG_N1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FPGA_DIAG_N0 = 0xf;
        constexpr   int FPGA_DIAG_N0_OFFSET = 0;
        constexpr   int FPGA_DIAG_N0_RESET = 0x0;
        // Definitions for CPI_SegRemote_Page0::FPGA_REV
        constexpr  XDB::REG_ADDR_TYPE FPGA_REV = 0xfc;
        constexpr   XDB::REG_MASK_TYPE FPGA_REV_MAJOR = 0xff0000;
        constexpr   int FPGA_REV_MAJOR_OFFSET = 16;
        constexpr   XDB::REG_MASK_TYPE FPGA_REV_MINOR = 0xff00;
        constexpr   int FPGA_REV_MINOR_OFFSET = 8;
        constexpr   XDB::REG_MASK_TYPE FPGA_REV_REV = 0xff;
        constexpr   int FPGA_REV_REV_OFFSET = 0;
        // End Module CPI_SegRemote_Page0
#ifdef INSTALL_REGTABLE
        void installRegTable(XDB::RegisterTable *tbl) {
            XDB::RegisterTable &myRegs = tbl->addLevel("CPIN");
            // Module CPI_SegIF_Page0
            myRegs.add(new XDB::RegisterInfo("DMA_CPUL", DMA_CPUL, 0, 0xfffffffc));
            myRegs.add(new XDB::RegisterInfo("DMA_CPUU", DMA_CPUU, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("DMA_CSR", DMA_CSR, 0, 0x3e33ff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(DMA_CSR_MRX_ERR), static_cast<unsigned int>(DMA_CSR_MRX_ERR),
                           "RC", static_cast<unsigned int>(DMA_CSR_RDR_ERR), static_cast<unsigned int>(DMA_CSR_RDR_ERR),
                           "RC", static_cast<unsigned int>(DMA_CSR_SPF_ERR), static_cast<unsigned int>(DMA_CSR_SPF_ERR),
                           "RC", static_cast<unsigned int>(DMA_CSR_CPL_ERR), static_cast<unsigned int>(DMA_CSR_CPL_ERR),
                           "RC", static_cast<unsigned int>(DMA_CSR_SEQ_ERR), static_cast<unsigned int>(DMA_CSR_SEQ_ERR),
                           "WE", static_cast<unsigned int>(DMA_CSR_EN_WE), static_cast<unsigned int>(DMA_CSR_EN),
                           "WE", static_cast<unsigned int>(DMA_CSR_SZ_WE), static_cast<unsigned int>(DMA_CSR_SZ), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DSQ_BASE", DSQ_BASE, 0, 0x7fffffe),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(DSQ_BASE_BNK_WE), static_cast<unsigned int>(DSQ_BASE_BNK),
                           "WE", static_cast<unsigned int>(DSQ_BASE_OFST_WE), static_cast<unsigned int>(DSQ_BASE_OFST), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DSQ_CTL", DSQ_CTL, 0, 0x1f3fffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DSQ_CTL_FL_MF), static_cast<unsigned int>(DSQ_CTL_FL_MF),
                           "WE", static_cast<unsigned int>(DSQ_CTL_DMAEN_WE), static_cast<unsigned int>(DSQ_CTL_DMAEN),
                           "WE", static_cast<unsigned int>(DSQ_CTL_EN_WE), static_cast<unsigned int>(DSQ_CTL_EN),
                           "WE", static_cast<unsigned int>(DSQ_CTL_OFST_WE), static_cast<unsigned int>(DSQ_CTL_OFST), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DSQ_MCTR", DSQ_MCTR, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("DSQ_MEM", DSQ_MEM, 0, 0xffffffff),
                       new XDB::MemHydrant(32768,DSQ_MEM_P,DSQ_MEM_P_ADR));
            myRegs.add(new XDB::RegisterInfo("DSQ_MEM_P", DSQ_MEM_P, 0, 0x1ffffff));
            myRegs.add(new XDB::RegisterInfo("DSQ_MFIFO", DSQ_MFIFO, 0, 0xffffffff),
                       new XDB::MemHydrant(256,DSQ_MFIFO_P,DSQ_MFIFO_P_ADR));
            myRegs.add(new XDB::RegisterInfo("DSQ_MFIFO_P", DSQ_MFIFO_P, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("DSQ_STAT", DSQ_STAT, 0, 0x7f0000e),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(DSQ_STAT_MF_UF), static_cast<unsigned int>(DSQ_STAT_MF_UF),
                           "RC", static_cast<unsigned int>(DSQ_STAT_P0RD_ER), static_cast<unsigned int>(DSQ_STAT_P0RD_ER),
                           "RC", static_cast<unsigned int>(DSQ_STAT_P0WR_ER), static_cast<unsigned int>(DSQ_STAT_P0WR_ER),
                           "RC", static_cast<unsigned int>(DSQ_STAT_LEF3), static_cast<unsigned int>(DSQ_STAT_LEF3),
                           "RC", static_cast<unsigned int>(DSQ_STAT_LEF2), static_cast<unsigned int>(DSQ_STAT_LEF2),
                           "RC", static_cast<unsigned int>(DSQ_STAT_LEF1), static_cast<unsigned int>(DSQ_STAT_LEF1),
                           "RC", static_cast<unsigned int>(DSQ_STAT_LEF0), static_cast<unsigned int>(DSQ_STAT_LEF0),
                           "RC", static_cast<unsigned int>(DSQ_STAT_SQ_ERR), static_cast<unsigned int>(DSQ_STAT_SQ_ERR),
                           "RC", static_cast<unsigned int>(DSQ_STAT_MF_OF), static_cast<unsigned int>(DSQ_STAT_MF_OF),
                           "RC", static_cast<unsigned int>(DSQ_STAT_MFC_OF), static_cast<unsigned int>(DSQ_STAT_MFC_OF), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("EVDSQ", EVDSQ, 0, 0xffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(EVDSQ_PTR_WE), static_cast<unsigned int>(EVDSQ_PTR),
                           "WE", static_cast<unsigned int>(EVDSQ_OPC_WE), static_cast<unsigned int>(0xfff), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("EVGEN", EVGEN, 0, 0x3b1ffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(EVGEN_FRM_WE), static_cast<unsigned int>(EVGEN_FRM),
                           "WE", static_cast<unsigned int>(EVGEN_DONE_WE), static_cast<unsigned int>(EVGEN_DONE),
                           "WE", static_cast<unsigned int>(EVGEN_EV_WE), static_cast<unsigned int>(0xffff), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("EVMAP", EVMAP, 0, 0x1f1ff70f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(EVMAP_PTR_WE), static_cast<unsigned int>(0x18000000),
                           "WE", static_cast<unsigned int>(EVMAP_OPID_WE), static_cast<unsigned int>(0x0),
                           "WE", static_cast<unsigned int>(EVMAP_EV_WE), static_cast<unsigned int>(EVMAP_EV), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("EVTRG_DLY", EVTRG_DLY, 0, 0xff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(EVTRG_DLY_ENEVA_WE), static_cast<unsigned int>(EVTRG_DLY_ENEVA),
                           "WE", static_cast<unsigned int>(EVTRG_DLY_SCDLY_WE), static_cast<unsigned int>(EVTRG_DLY_SCDLY), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("JTAG_CSR", JTAG_CSR, 0, 0x703f7),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(JTAG_CSR_RD1_ERR), static_cast<unsigned int>(JTAG_CSR_RD1_ERR),
                           "RC", static_cast<unsigned int>(JTAG_CSR_RD0_ERR), static_cast<unsigned int>(JTAG_CSR_RD0_ERR),
                           "RC", static_cast<unsigned int>(JTAG_CSR_WR_ERR), static_cast<unsigned int>(JTAG_CSR_WR_ERR),
                           "WE", static_cast<unsigned int>(JTAG_CSR_GLBL_WE), static_cast<unsigned int>(0x180),
                           "WE", static_cast<unsigned int>(JTAG_CSR_PORT_WE), static_cast<unsigned int>(0x30),
                           "WE", static_cast<unsigned int>(JTAG_CSR_SPEED_WE), static_cast<unsigned int>(JTAG_CSR_SPEED), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("JTAG_RD0", JTAG_RD0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("JTAG_RD1", JTAG_RD1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("JTAG_WR", JTAG_WR, 0, 0x7ffff));
            myRegs.add(new XDB::RegisterInfo("SBUS_CTL", SBUS_CTL, 0, 0x800ff4ff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(SBUS_CTL_RST), static_cast<unsigned int>(SBUS_CTL_RST),
                           "WE", static_cast<unsigned int>(SBUS_CTL_REFRATE_WE), static_cast<unsigned int>(SBUS_CTL_REFRATE),
                           "WE", static_cast<unsigned int>(SBUS_CTL_ST_DSQ_WE), static_cast<unsigned int>(SBUS_CTL_ST_DSQ),
                           "WE", static_cast<unsigned int>(SBUS_CTL_ST_STP_WE), static_cast<unsigned int>(SBUS_CTL_ST_STP),
                           "WE", static_cast<unsigned int>(SBUS_CTL_EEVL_WE), static_cast<unsigned int>(SBUS_CTL_EEVL),
                           "WE", static_cast<unsigned int>(SBUS_CTL_TMO_WE), static_cast<unsigned int>(SBUS_CTL_TMO), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SBUS_STAT", SBUS_STAT, 0, 0x4f),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(SBUS_STAT_RD_TO), static_cast<unsigned int>(SBUS_STAT_RD_TO),
                           "RC", static_cast<unsigned int>(SBUS_STAT_P0_TO), static_cast<unsigned int>(SBUS_STAT_P0_TO),
                           "RC", static_cast<unsigned int>(SBUS_STAT_SB_TO), static_cast<unsigned int>(SBUS_STAT_SB_TO),
                           "RC", static_cast<unsigned int>(SBUS_STAT_LFSR_ERR), static_cast<unsigned int>(SBUS_STAT_LFSR_ERR),
                           "RC", static_cast<unsigned int>(SBUS_STAT_SB_OFF), static_cast<unsigned int>(SBUS_STAT_SB_OFF), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SEG_DIAG", SEG_DIAG, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("SEG_LFSR", SEG_LFSR, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("SEG_LFSRU", SEG_LFSRU, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("SEG_STATL", SEG_STATL, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SEG_STATU", SEG_STATU, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("STP_CSR", STP_CSR, 0, 0x7dff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(STP_CSR_RD_ERR), static_cast<unsigned int>(STP_CSR_RD_ERR),
                           "RC", static_cast<unsigned int>(STP_CSR_P0_ERR), static_cast<unsigned int>(STP_CSR_P0_ERR),
                           "RC", static_cast<unsigned int>(STP_CSR_SQ_ERR), static_cast<unsigned int>(STP_CSR_SQ_ERR),
                           "WE", static_cast<unsigned int>(STP_CSR_EN_WE), static_cast<unsigned int>(STP_CSR_EN),
                           "WE", static_cast<unsigned int>(STP_CSR_TSZ_WE), static_cast<unsigned int>(STP_CSR_TSZ), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("STP_INSTR", STP_INSTR, 0, 0xffffffff),
                       new XDB::MemHydrant(512,STP_INSTR_P,STP_INSTR_P_ADR));
            myRegs.add(new XDB::RegisterInfo("STP_INSTR_P", STP_INSTR_P, 0, 0x1ff));
            myRegs.add(new XDB::RegisterInfo("TAGDELAY", TAGDELAY, 0, 0xffffffff));
            // Module CPI_SegRemote_Page0
            myRegs.add(new XDB::RegisterInfo("EVRDBG", EVRDBG, 0, 0xff800000),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(EVRDBG_ALGN_EN), static_cast<unsigned int>(EVRDBG_ALGN_EN),
                           "WE", static_cast<unsigned int>(EVRDBG_FRC_WE), static_cast<unsigned int>(0x3f800000), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("EVRGEN", EVRGEN, 0, 0x1b1ffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(EVRGEN_FLDBG), static_cast<unsigned int>(EVRGEN_FLDBG),
                           "WE", static_cast<unsigned int>(EVRGEN_DONE_WE), static_cast<unsigned int>(EVRGEN_DONE),
                           "WE", static_cast<unsigned int>(EVRGEN_EV_WE), static_cast<unsigned int>(0xffff), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("FPGA_DIAG", FPGA_DIAG, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("FPGA_REV", FPGA_REV, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("RSRC_MSK", RSRC_MSK, 0, 0xffffffff),
                       new XDB::MemHydrant(8,RSRC_MSK_P,RSRC_MSK_P_ADR));
            myRegs.add(new XDB::RegisterInfo("RSRC_MSK_P", RSRC_MSK_P, 0, 0x7fc00ff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(RSRC_MSK_P_RM_WR), static_cast<unsigned int>(RSRC_MSK_P_RM_WR),
                           "W", static_cast<unsigned int>(RSRC_MSK_P_RM_RD), static_cast<unsigned int>(RSRC_MSK_P_RM_RD),
                           "WE", static_cast<unsigned int>(RSRC_MSK_P_SBUS_LFSR_SPD_WE), static_cast<unsigned int>(0x180000),
                           "RC", static_cast<unsigned int>(RSRC_MSK_P_SBUS_LFSR_ERR), static_cast<unsigned int>(RSRC_MSK_P_SBUS_LFSR_ERR),
                           "W", static_cast<unsigned int>(RSRC_MSK_P_CLR), static_cast<unsigned int>(RSRC_MSK_P_CLR),
                           "WE", static_cast<unsigned int>(RSRC_MSK_P_ADR_WE), static_cast<unsigned int>(RSRC_MSK_P_ADR), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SBUS_LFSR", SBUS_LFSR, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("SBUS_LFSRU", SBUS_LFSRU, 0, 0xffffffff));
        }
#endif // INSTALL_REGTABLE
      } // End CPIN
      namespace HCVI { 
     // Begin Module CPI_SegRemote_Page31
        // Definitions for CPI_SegRemote_Page31_rev0::ITRG_CSR
        constexpr  XDB::REG_ADDR_TYPE ITRG_CSR = 0x1fd8;
        constexpr   int  ITRG_CSR_RTLGEN = 0;
        constexpr   XDB::REG_MASK_TYPE ITRG_CSR_ERRB = 0x80000000;
        constexpr   int ITRG_CSR_ERRB_OFFSET = 31;
        constexpr   int ITRG_CSR_ERRB_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ITRG_CSR_ERRA = 0x40000000;
        constexpr   int ITRG_CSR_ERRA_OFFSET = 30;
        constexpr   int ITRG_CSR_ERRA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ITRG_CSR_DLYIP = 0x20000000;
        constexpr   int ITRG_CSR_DLYIP_OFFSET = 29;
        constexpr   XDB::REG_MASK_TYPE ITRG_CSR_ARMED = 0x10000000;
        constexpr   int ITRG_CSR_ARMED_OFFSET = 28;
        constexpr   XDB::REG_MASK_TYPE ITRG_CSR_BUSY = 0x8000000;
        constexpr   int ITRG_CSR_BUSY_OFFSET = 27;
        constexpr   XDB::REG_MASK_TYPE ITRG_CSR_CTR_WE = 0x4000000;
        constexpr   int ITRG_CSR_CTR_WE_OFFSET = 26;
        constexpr   XDB::REG_MASK_TYPE ITRG_CSR_CTRM = 0x2000000;
        constexpr   int ITRG_CSR_CTRM_OFFSET = 25;
        constexpr   int ITRG_CSR_CTRM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ITRG_CSR_CTR = 0x1e00000;
        constexpr   int ITRG_CSR_CTR_OFFSET = 21;
        constexpr   int ITRG_CSR_CTR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ITRG_CSR_DLY_WE = 0x100000;
        constexpr   int ITRG_CSR_DLY_WE_OFFSET = 20;
        constexpr   XDB::REG_MASK_TYPE ITRG_CSR_DLY = 0xfffff;
        constexpr   int ITRG_CSR_DLY_OFFSET = 0;
        constexpr   int ITRG_CSR_DLY_RESET = 0xa;
        // Definitions for CPI_SegRemote_Page31_rev0::ITRG_CSR_P
        constexpr  XDB::REG_ADDR_TYPE ITRG_CSR_P = 0x1fdc;
        constexpr   int  ITRG_CSR_P_RTLGEN = 0;
        constexpr   XDB::REG_MASK_TYPE ITRG_CSR_P_MAX = 0xf00;
        constexpr   int ITRG_CSR_P_MAX_OFFSET = 8;
        constexpr   XDB::REG_MASK_TYPE ITRG_CSR_P_ENEVA_WE = 0x40;
        constexpr   int ITRG_CSR_P_ENEVA_WE_OFFSET = 6;
        constexpr   XDB::REG_MASK_TYPE ITRG_CSR_P_ENEVA = 0x20;
        constexpr   int ITRG_CSR_P_ENEVA_OFFSET = 5;
        constexpr   int ITRG_CSR_P_ENEVA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ITRG_CSR_P_NUM_WE = 0x10;
        constexpr   int ITRG_CSR_P_NUM_WE_OFFSET = 4;
        constexpr   XDB::REG_MASK_TYPE ITRG_CSR_P_NUM = 0x7;
        constexpr   int ITRG_CSR_P_NUM_OFFSET = 0;
        constexpr   int ITRG_CSR_P_NUM_RESET = 0x0;
        // Definitions for CPI_SegRemote_Page31_rev0::SBSLV_REV
        constexpr  XDB::REG_ADDR_TYPE SBSLV_REV = 0x1ffc;
        constexpr   int  SBSLV_REV_RTLGEN = 0;
        constexpr   XDB::REG_MASK_TYPE SBSLV_REV_MAJOR = 0xff0000;
        constexpr   int SBSLV_REV_MAJOR_OFFSET = 16;
        constexpr   XDB::REG_MASK_TYPE SBSLV_REV_MINOR = 0xff00;
        constexpr   int SBSLV_REV_MINOR_OFFSET = 8;
        constexpr   XDB::REG_MASK_TYPE SBSLV_REV_REV = 0xff;
        constexpr   int SBSLV_REV_REV_OFFSET = 0;
      // End Module CPI_SegRemote_Page31
      // Begin Module GLOBAL
        // Definitions for GLOBAL_rev0::STATUS
        constexpr  XDB::REG_ADDR_TYPE STATUS = 0x200;
        constexpr   XDB::REG_MASK_TYPE STATUS_OVF_UNF = 0x4000;
        constexpr   int STATUS_OVF_UNF_OFFSET = 14;
        constexpr   int STATUS_OVF_UNF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STATUS_DIG_TR_ERR = 0x2000;
        constexpr   int STATUS_DIG_TR_ERR_OFFSET = 13;
        constexpr   int STATUS_DIG_TR_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STATUS_CAPTURE_BSY = 0x1800;
        constexpr   int STATUS_CAPTURE_BSY_OFFSET = 11;
        constexpr   int STATUS_CAPTURE_BSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STATUS_DDR_INIT = 0x400;
        constexpr   int STATUS_DDR_INIT_OFFSET = 10;
        constexpr   int STATUS_DDR_INIT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STATUS_BIST_ERR = 0x200;
        constexpr   int STATUS_BIST_ERR_OFFSET = 9;
        constexpr   int STATUS_BIST_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STATUS_MEAS_ERR = 0x100;
        constexpr   int STATUS_MEAS_ERR_OFFSET = 8;
        constexpr   int STATUS_MEAS_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STATUS_ADC_BUSY = 0xc0;
        constexpr   int STATUS_ADC_BUSY_OFFSET = 6;
        constexpr   int STATUS_ADC_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STATUS_AWG_TR_ERR = 0x20;
        constexpr   int STATUS_AWG_TR_ERR_OFFSET = 5;
        constexpr   int STATUS_AWG_TR_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STATUS_AWG_CTL_BUSY = 0x10;
        constexpr   int STATUS_AWG_CTL_BUSY_OFFSET = 4;
        constexpr   int STATUS_AWG_CTL_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STATUS_CH_CTL_BUSY = 0x8;
        constexpr   int STATUS_CH_CTL_BUSY_OFFSET = 3;
        constexpr   int STATUS_CH_CTL_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STATUS_RAIL_DAC_BUSY = 0x4;
        constexpr   int STATUS_RAIL_DAC_BUSY_OFFSET = 2;
        constexpr   int STATUS_RAIL_DAC_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STATUS_CHANMSTR_ERR = 0x2;
        constexpr   int STATUS_CHANMSTR_ERR_OFFSET = 1;
        constexpr   int STATUS_CHANMSTR_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STATUS_SYS_BUSY = 0x1;
        constexpr   int STATUS_SYS_BUSY_OFFSET = 0;
        constexpr   int STATUS_SYS_BUSY_RESET = 0x0;
        // Definitions for GLOBAL_rev0::BRD_CSR
        constexpr  XDB::REG_ADDR_TYPE BRD_CSR = 0x208;
        XDB__REG_STRING_TYPE  BRD_CSR_EXCLUDE = "'CH_TO'";
        constexpr   XDB::REG_MASK_TYPE BRD_CSR_IE_WE = 0x20000000;
        constexpr   int BRD_CSR_IE_WE_OFFSET = 29;
        constexpr   int BRD_CSR_IE_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BRD_CSR_IE = 0x10000000;
        constexpr   int BRD_CSR_IE_OFFSET = 28;
        constexpr   int BRD_CSR_IE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BRD_CSR_FCBUS_IF_BUSY = 0x30000;
        constexpr   int BRD_CSR_FCBUS_IF_BUSY_OFFSET = 16;
        constexpr   int BRD_CSR_FCBUS_IF_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BRD_CSR_CH_TO = 0xc00;
        constexpr   int BRD_CSR_CH_TO_OFFSET = 10;
        constexpr   int BRD_CSR_CH_TO_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BRD_CSR_LB_PRESENT_ERR = 0x200;
        constexpr   int BRD_CSR_LB_PRESENT_ERR_OFFSET = 9;
        constexpr   int BRD_CSR_LB_PRESENT_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BRD_CSR_LB_PRESENT = 0x100;
        constexpr   int BRD_CSR_LB_PRESENT_OFFSET = 8;
        constexpr   int BRD_CSR_LB_PRESENT_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE BRD_CSR_CABLE_ERR2 = 0x80;
        constexpr   int BRD_CSR_CABLE_ERR2_OFFSET = 7;
        constexpr   int BRD_CSR_CABLE_ERR2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BRD_CSR_CABLE_ERR1 = 0x40;
        constexpr   int BRD_CSR_CABLE_ERR1_OFFSET = 6;
        constexpr   int BRD_CSR_CABLE_ERR1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BRD_CSR_CABLE_CHECK2 = 0x20;
        constexpr   int BRD_CSR_CABLE_CHECK2_OFFSET = 5;
        constexpr   int BRD_CSR_CABLE_CHECK2_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE BRD_CSR_CABLE_CHECK1 = 0x10;
        constexpr   int BRD_CSR_CABLE_CHECK1_OFFSET = 4;
        constexpr   int BRD_CSR_CABLE_CHECK1_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE BRD_CSR_PS_IRQ_ERR = 0x8;
        constexpr   int BRD_CSR_PS_IRQ_ERR_OFFSET = 3;
        constexpr   int BRD_CSR_PS_IRQ_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BRD_CSR_PS_IRQ_CHECK = 0x4;
        constexpr   int BRD_CSR_PS_IRQ_CHECK_OFFSET = 2;
        constexpr   int BRD_CSR_PS_IRQ_CHECK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BRD_CSR_PER_SAMPLE_WE = 0x2;
        constexpr   int BRD_CSR_PER_SAMPLE_WE_OFFSET = 1;
        constexpr   int BRD_CSR_PER_SAMPLE_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BRD_CSR_PER_SAMPLE = 0x1;
        constexpr   int BRD_CSR_PER_SAMPLE_OFFSET = 0;
        constexpr   int BRD_CSR_PER_SAMPLE_RESET = 0x0;
        // Definitions for GLOBAL_rev0::DBG_TEST_REG
        constexpr  XDB::REG_ADDR_TYPE DBG_TEST_REG = 0x270;
        constexpr   XDB::REG_MASK_TYPE DBG_TEST_REG_STAT = 0xffff0000;
        constexpr   int DBG_TEST_REG_STAT_OFFSET = 16;
        constexpr   int DBG_TEST_REG_STAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_TEST_REG_DATA = 0xffff;
        constexpr   int DBG_TEST_REG_DATA_OFFSET = 0;
        constexpr   int DBG_TEST_REG_DATA_RESET = 0x0;
        // Definitions for GLOBAL_rev0::DBG_ANY_REG
        constexpr  XDB::REG_ADDR_TYPE DBG_ANY_REG = 0x274;
        constexpr   XDB::REG_MASK_TYPE DBG_ANY_REG_STAT = 0xffff0000;
        constexpr   int DBG_ANY_REG_STAT_OFFSET = 16;
        constexpr   int DBG_ANY_REG_STAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_ANY_REG_DATA = 0xffff;
        constexpr   int DBG_ANY_REG_DATA_OFFSET = 0;
        constexpr   int DBG_ANY_REG_DATA_RESET = 0x0;
        // Definitions for GLOBAL_rev0::DBG_INFO_CHK
        constexpr  XDB::REG_ADDR_TYPE DBG_INFO_CHK = 0x2f0;
        constexpr   XDB::REG_MASK_TYPE DBG_INFO_CHK_SRC_SEL_WE = 0x80000000;
        constexpr   int DBG_INFO_CHK_SRC_SEL_WE_OFFSET = 31;
        constexpr   int DBG_INFO_CHK_SRC_SEL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_INFO_CHK_SRC_SEL = 0x7f000000;
        constexpr   int DBG_INFO_CHK_SRC_SEL_OFFSET = 24;
        constexpr   int DBG_INFO_CHK_SRC_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_INFO_CHK_INFO = 0xffffff;
        constexpr   int DBG_INFO_CHK_INFO_OFFSET = 0;
        constexpr   int DBG_INFO_CHK_INFO_RESET = 0x0;
      // End Module GLOBAL
      // Begin Module FC
        // Definitions for FC_rev0::CH_REV
        constexpr  XDB::REG_ADDR_TYPE CH_REV = 0x300;
        XDB__REG_STRING_TYPE  CH_REV_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE CH_REV_REV = 0xffff;
        constexpr   int CH_REV_REV_OFFSET = 0;
        // Definitions for FC_rev0::CH_CSR1
        constexpr  XDB::REG_ADDR_TYPE CH_CSR1 = 0x304;
        XDB__REG_STRING_TYPE  CH_CSR1_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE CH_CSR1_SM_BUSY = 0x8000;
        constexpr   int CH_CSR1_SM_BUSY_OFFSET = 15;
        constexpr   int CH_CSR1_SM_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH_CSR1_SAMPLE_ST = 0x4000;
        constexpr   int CH_CSR1_SAMPLE_ST_OFFSET = 14;
        constexpr   int CH_CSR1_SAMPLE_ST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH_CSR1_MEAS_ERR = 0x3000;
        constexpr   int CH_CSR1_MEAS_ERR_OFFSET = 12;
        constexpr   int CH_CSR1_MEAS_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH_CSR1_CLT_WE = 0x800;
        constexpr   int CH_CSR1_CLT_WE_OFFSET = 11;
        constexpr   int CH_CSR1_CLT_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH_CSR1_CLT = 0x400;
        constexpr   int CH_CSR1_CLT_OFFSET = 10;
        constexpr   int CH_CSR1_CLT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH_CSR1_GATE_ST = 0x100;
        constexpr   int CH_CSR1_GATE_ST_OFFSET = 8;
        constexpr   int CH_CSR1_GATE_ST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH_CSR1_WDOG_SM = 0xe0;
        constexpr   int CH_CSR1_WDOG_SM_OFFSET = 5;
        constexpr   int CH_CSR1_WDOG_SM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH_CSR1_WDOG_ERR = 0x18;
        constexpr   int CH_CSR1_WDOG_ERR_OFFSET = 3;
        constexpr   int CH_CSR1_WDOG_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH_CSR1_CLAMP_ERR = 0x6;
        constexpr   int CH_CSR1_CLAMP_ERR_OFFSET = 1;
        constexpr   int CH_CSR1_CLAMP_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH_CSR1_CH_RST = 0x1;
        constexpr   int CH_CSR1_CH_RST_OFFSET = 0;
        constexpr   int CH_CSR1_CH_RST_RESET = 0x0;
        // Definitions for FC_rev0::CH_CSR2
        constexpr  XDB::REG_ADDR_TYPE CH_CSR2 = 0x308;
        XDB__REG_STRING_TYPE  CH_CSR2_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE CH_CSR2_DM_WE = 0x8000;
        constexpr   int CH_CSR2_DM_WE_OFFSET = 15;
        constexpr   int CH_CSR2_DM_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH_CSR2_DM = 0x4000;
        constexpr   int CH_CSR2_DM_OFFSET = 14;
        constexpr   int CH_CSR2_DM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH_CSR2_PULSE_MODE_WE = 0x2000;
        constexpr   int CH_CSR2_PULSE_MODE_WE_OFFSET = 13;
        constexpr   int CH_CSR2_PULSE_MODE_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH_CSR2_PULSE_MODE = 0x1000;
        constexpr   int CH_CSR2_PULSE_MODE_OFFSET = 12;
        constexpr   int CH_CSR2_PULSE_MODE_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE CH_CSR2_DRIVE_L_WE = 0x800;
        constexpr   int CH_CSR2_DRIVE_L_WE_OFFSET = 11;
        constexpr   int CH_CSR2_DRIVE_L_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH_CSR2_DRIVE_L = 0x400;
        constexpr   int CH_CSR2_DRIVE_L_OFFSET = 10;
        constexpr   int CH_CSR2_DRIVE_L_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH_CSR2_R1_WE = 0x80;
        constexpr   int CH_CSR2_R1_WE_OFFSET = 7;
        constexpr   int CH_CSR2_R1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH_CSR2_R1 = 0x40;
        constexpr   int CH_CSR2_R1_OFFSET = 6;
        constexpr   int CH_CSR2_R1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH_CSR2_LLS_WE = 0x8;
        constexpr   int CH_CSR2_LLS_WE_OFFSET = 3;
        constexpr   int CH_CSR2_LLS_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH_CSR2_LLS = 0x4;
        constexpr   int CH_CSR2_LLS_OFFSET = 2;
        constexpr   int CH_CSR2_LLS_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE CH_CSR2_HS_RLY_WE = 0x2;
        constexpr   int CH_CSR2_HS_RLY_WE_OFFSET = 1;
        constexpr   int CH_CSR2_HS_RLY_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH_CSR2_HS_RLY = 0x1;
        constexpr   int CH_CSR2_HS_RLY_OFFSET = 0;
        constexpr   int CH_CSR2_HS_RLY_RESET = 0x1;
        // Definitions for FC_rev0::CH_FMODE
        constexpr  XDB::REG_ADDR_TYPE CH_FMODE = 0x30c;
        XDB__REG_STRING_TYPE  CH_FMODE_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE CH_FMODE_LD = 0x8000;
        constexpr   int CH_FMODE_LD_OFFSET = 15;
        constexpr   int CH_FMODE_LD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH_FMODE_ST = 0x4000;
        constexpr   int CH_FMODE_ST_OFFSET = 14;
        constexpr   int CH_FMODE_ST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH_FMODE_AC_WE = 0x2000;
        constexpr   int CH_FMODE_AC_WE_OFFSET = 13;
        constexpr   int CH_FMODE_AC_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH_FMODE_AC = 0x1000;
        constexpr   int CH_FMODE_AC_OFFSET = 12;
        constexpr   int CH_FMODE_AC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH_FMODE_I_RANGE_WE = 0x800;
        constexpr   int CH_FMODE_I_RANGE_WE_OFFSET = 11;
        constexpr   int CH_FMODE_I_RANGE_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH_FMODE_I_RANGE = 0x700;
        constexpr   int CH_FMODE_I_RANGE_OFFSET = 8;
        constexpr   int CH_FMODE_I_RANGE_RESET = 0x3;
        constexpr   XDB::REG_MASK_TYPE CH_FMODE_BW_MUX_WE = 0x80;
        constexpr   int CH_FMODE_BW_MUX_WE_OFFSET = 7;
        constexpr   int CH_FMODE_BW_MUX_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH_FMODE_BW_MUX = 0x70;
        constexpr   int CH_FMODE_BW_MUX_OFFSET = 4;
        constexpr   int CH_FMODE_BW_MUX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH_FMODE_F_RANGE_WE = 0x8;
        constexpr   int CH_FMODE_F_RANGE_WE_OFFSET = 3;
        constexpr   int CH_FMODE_F_RANGE_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH_FMODE_F_RANGE = 0x7;
        constexpr   int CH_FMODE_F_RANGE_OFFSET = 0;
        constexpr   int CH_FMODE_F_RANGE_RESET = 0x1;
        // Definitions for FC_rev0::CH_FDAC
        constexpr  XDB::REG_ADDR_TYPE CH_FDAC = 0x310;
        XDB__REG_STRING_TYPE  CH_FDAC_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE CH_FDAC_F_DATA = 0xffff;
        constexpr   int CH_FDAC_F_DATA_OFFSET = 0;
        constexpr   int CH_FDAC_F_DATA_RESET = 0x0;
        // Definitions for FC_rev0::CH_FDAC_IMM
        constexpr  XDB::REG_ADDR_TYPE CH_FDAC_IMM = 0x314;
        XDB__REG_STRING_TYPE  CH_FDAC_IMM_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE CH_FDAC_IMM_F_DATA = 0xffff;
        constexpr   int CH_FDAC_IMM_F_DATA_OFFSET = 0;
        constexpr   int CH_FDAC_IMM_F_DATA_RESET = 0x0;
        // Definitions for FC_rev0::CH_GDAC
        constexpr  XDB::REG_ADDR_TYPE CH_GDAC = 0x318;
        XDB__REG_STRING_TYPE  CH_GDAC_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE CH_GDAC_G_DATA = 0xffff;
        constexpr   int CH_GDAC_G_DATA_OFFSET = 0;
        constexpr   int CH_GDAC_G_DATA_RESET = 0x0;
        // Definitions for FC_rev0::CH_CDAC
        constexpr  XDB::REG_ADDR_TYPE CH_CDAC = 0x31c;
        XDB__REG_STRING_TYPE  CH_CDAC_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE CH_CDAC_R1 = 0x8000;
        constexpr   int CH_CDAC_R1_OFFSET = 15;
        constexpr   int CH_CDAC_R1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH_CDAC_C_DATA = 0x3fff;
        constexpr   int CH_CDAC_C_DATA_OFFSET = 0;
        constexpr   int CH_CDAC_C_DATA_RESET = 0x0;
        // Definitions for FC_rev0::CH_MMODE
        constexpr  XDB::REG_ADDR_TYPE CH_MMODE = 0x320;
        XDB__REG_STRING_TYPE  CH_MMODE_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE CH_MMODE_MEAS_MODE_WE = 0x400;
        constexpr   int CH_MMODE_MEAS_MODE_WE_OFFSET = 10;
        constexpr   int CH_MMODE_MEAS_MODE_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH_MMODE_MEAS_MODE = 0x300;
        constexpr   int CH_MMODE_MEAS_MODE_OFFSET = 8;
        constexpr   int CH_MMODE_MEAS_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH_MMODE_MEAS_GAIN_WE = 0x80;
        constexpr   int CH_MMODE_MEAS_GAIN_WE_OFFSET = 7;
        constexpr   int CH_MMODE_MEAS_GAIN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH_MMODE_MEAS_GAIN = 0x70;
        constexpr   int CH_MMODE_MEAS_GAIN_OFFSET = 4;
        constexpr   int CH_MMODE_MEAS_GAIN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH_MMODE_MEAS_RAIL_WE = 0x8;
        constexpr   int CH_MMODE_MEAS_RAIL_WE_OFFSET = 3;
        constexpr   int CH_MMODE_MEAS_RAIL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH_MMODE_MEAS_RAIL = 0x4;
        constexpr   int CH_MMODE_MEAS_RAIL_OFFSET = 2;
        constexpr   int CH_MMODE_MEAS_RAIL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH_MMODE_MV_GND_WE = 0x2;
        constexpr   int CH_MMODE_MV_GND_WE_OFFSET = 1;
        constexpr   int CH_MMODE_MV_GND_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH_MMODE_MV_GND = 0x1;
        constexpr   int CH_MMODE_MV_GND_OFFSET = 0;
        constexpr   int CH_MMODE_MV_GND_RESET = 0x0;
        // Definitions for FC_rev0::CH_MSMPL
        constexpr  XDB::REG_ADDR_TYPE CH_MSMPL = 0x324;
        XDB__REG_STRING_TYPE  CH_MSMPL_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE CH_MSMPL_VAL = 0x7fff;
        constexpr   int CH_MSMPL_VAL_OFFSET = 0;
        constexpr   int CH_MSMPL_VAL_RESET = 0x0;
        // Definitions for FC_rev0::CH_MDLY
        constexpr  XDB::REG_ADDR_TYPE CH_MDLY = 0x328;
        XDB__REG_STRING_TYPE  CH_MDLY_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE CH_MDLY_INTERVAL = 0x7fff;
        constexpr   int CH_MDLY_INTERVAL_OFFSET = 0;
        constexpr   int CH_MDLY_INTERVAL_RESET = 0x0;
        // Definitions for FC_rev0::CH_MSMPL_CNT
        constexpr  XDB::REG_ADDR_TYPE CH_MSMPL_CNT = 0x32c;
        XDB__REG_STRING_TYPE  CH_MSMPL_CNT_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE CH_MSMPL_CNT_M_SAMPLE_CNT = 0x7fff;
        constexpr   int CH_MSMPL_CNT_M_SAMPLE_CNT_OFFSET = 0;
        constexpr   int CH_MSMPL_CNT_M_SAMPLE_CNT_RESET = 0x0;
        // Definitions for FC_rev0::CH_GATE_OFF
        constexpr  XDB::REG_ADDR_TYPE CH_GATE_OFF = 0x330;
        XDB__REG_STRING_TYPE  CH_GATE_OFF_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE CH_GATE_OFF_G_OFF_MODE_WE = 0x8000;
        constexpr   int CH_GATE_OFF_G_OFF_MODE_WE_OFFSET = 15;
        constexpr   int CH_GATE_OFF_G_OFF_MODE_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH_GATE_OFF_G_OFF_MODE = 0x6000;
        constexpr   int CH_GATE_OFF_G_OFF_MODE_OFFSET = 13;
        constexpr   int CH_GATE_OFF_G_OFF_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH_GATE_OFF_MEAS_TYPE_SEL_WE = 0x40;
        constexpr   int CH_GATE_OFF_MEAS_TYPE_SEL_WE_OFFSET = 6;
        constexpr   int CH_GATE_OFF_MEAS_TYPE_SEL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH_GATE_OFF_MEAS_TYPE_SEL = 0x30;
        constexpr   int CH_GATE_OFF_MEAS_TYPE_SEL_OFFSET = 4;
        constexpr   int CH_GATE_OFF_MEAS_TYPE_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH_GATE_OFF_SP_WE = 0x8;
        constexpr   int CH_GATE_OFF_SP_WE_OFFSET = 3;
        constexpr   int CH_GATE_OFF_SP_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH_GATE_OFF_SP = 0x4;
        constexpr   int CH_GATE_OFF_SP_OFFSET = 2;
        constexpr   int CH_GATE_OFF_SP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH_GATE_OFF_IS_WE = 0x2;
        constexpr   int CH_GATE_OFF_IS_WE_OFFSET = 1;
        constexpr   int CH_GATE_OFF_IS_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH_GATE_OFF_IS = 0x1;
        constexpr   int CH_GATE_OFF_IS_OFFSET = 0;
        constexpr   int CH_GATE_OFF_IS_RESET = 0x0;
        // Definitions for FC_rev0::DBG_CH_FIFO
        constexpr  XDB::REG_ADDR_TYPE DBG_CH_FIFO = 0x334;
        XDB__REG_STRING_TYPE  DBG_CH_FIFO_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE DBG_CH_FIFO_DATA = 0xffff;
        constexpr   int DBG_CH_FIFO_DATA_OFFSET = 0;
        constexpr   int DBG_CH_FIFO_DATA_RESET = 0x0;
        // Definitions for FC_rev0::CH_MONITOR
        constexpr  XDB::REG_ADDR_TYPE CH_MONITOR = 0x338;
        XDB__REG_STRING_TYPE  CH_MONITOR_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE CH_MONITOR_I_CLMP_TEST_WE = 0x400;
        constexpr   int CH_MONITOR_I_CLMP_TEST_WE_OFFSET = 10;
        constexpr   int CH_MONITOR_I_CLMP_TEST_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH_MONITOR_I_CLMP_TEST = 0x200;
        constexpr   int CH_MONITOR_I_CLMP_TEST_OFFSET = 9;
        constexpr   int CH_MONITOR_I_CLMP_TEST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH_MONITOR_I_MON = 0x1f0;
        constexpr   int CH_MONITOR_I_MON_OFFSET = 4;
        constexpr   int CH_MONITOR_I_MON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH_MONITOR_V_MON = 0xf;
        constexpr   int CH_MONITOR_V_MON_OFFSET = 0;
        constexpr   int CH_MONITOR_V_MON_RESET = 0x0;
        // Definitions for FC_rev0::CH_MISC
        constexpr  XDB::REG_ADDR_TYPE CH_MISC = 0x33c;
        XDB__REG_STRING_TYPE  CH_MISC_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE CH_MISC_DATA = 0xffff;
        constexpr   int CH_MISC_DATA_OFFSET = 0;
        constexpr   int CH_MISC_DATA_RESET = 0x0;
        // Definitions for FC_rev0::CH_TDAC_DATA
        constexpr  XDB::REG_ADDR_TYPE CH_TDAC_DATA = 0x340;
        XDB__REG_STRING_TYPE  CH_TDAC_DATA_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE CH_TDAC_DATA_TH_DATA = 0xffff;
        constexpr   int CH_TDAC_DATA_TH_DATA_OFFSET = 0;
        constexpr   int CH_TDAC_DATA_TH_DATA_RESET = 0x0;
        // Definitions for FC_rev0::CH_THR_CTRL
        constexpr  XDB::REG_ADDR_TYPE CH_THR_CTRL = 0x344;
        XDB__REG_STRING_TYPE  CH_THR_CTRL_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE CH_THR_CTRL_CLR = 0x4000;
        constexpr   int CH_THR_CTRL_CLR_OFFSET = 14;
        constexpr   int CH_THR_CTRL_CLR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH_THR_CTRL_LDAC = 0x2000;
        constexpr   int CH_THR_CTRL_LDAC_OFFSET = 13;
        constexpr   int CH_THR_CTRL_LDAC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH_THR_CTRL_DAC_REG_WE = 0x1000;
        constexpr   int CH_THR_CTRL_DAC_REG_WE_OFFSET = 12;
        constexpr   int CH_THR_CTRL_DAC_REG_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH_THR_CTRL_DAC_REG = 0xc00;
        constexpr   int CH_THR_CTRL_DAC_REG_OFFSET = 10;
        constexpr   int CH_THR_CTRL_DAC_REG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH_THR_CTRL_DAC_ADR_WE = 0x200;
        constexpr   int CH_THR_CTRL_DAC_ADR_WE_OFFSET = 9;
        constexpr   int CH_THR_CTRL_DAC_ADR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH_THR_CTRL_DAC_ADR = 0x1c0;
        constexpr   int CH_THR_CTRL_DAC_ADR_OFFSET = 6;
        constexpr   int CH_THR_CTRL_DAC_ADR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH_THR_CTRL_LTCH_H = 0x20;
        constexpr   int CH_THR_CTRL_LTCH_H_OFFSET = 5;
        constexpr   int CH_THR_CTRL_LTCH_H_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH_THR_CTRL_LTCH_L = 0x10;
        constexpr   int CH_THR_CTRL_LTCH_L_OFFSET = 4;
        constexpr   int CH_THR_CTRL_LTCH_L_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH_THR_CTRL_MUX_WE = 0x8;
        constexpr   int CH_THR_CTRL_MUX_WE_OFFSET = 3;
        constexpr   int CH_THR_CTRL_MUX_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH_THR_CTRL_MUX = 0x7;
        constexpr   int CH_THR_CTRL_MUX_OFFSET = 0;
        constexpr   int CH_THR_CTRL_MUX_RESET = 0x1;
        // Definitions for FC_rev0::DBG_CH_TEST_REG
        constexpr  XDB::REG_ADDR_TYPE DBG_CH_TEST_REG = 0x374;
        XDB__REG_STRING_TYPE  DBG_CH_TEST_REG_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE DBG_CH_TEST_REG_DATA = 0xffff;
        constexpr   int DBG_CH_TEST_REG_DATA_OFFSET = 0;
        constexpr   int DBG_CH_TEST_REG_DATA_RESET = 0x0;
        // Definitions for FC_rev0::DBG_ICL_MAX_SRC
        constexpr  XDB::REG_ADDR_TYPE DBG_ICL_MAX_SRC = 0x378;
        constexpr   XDB::REG_MASK_TYPE DBG_ICL_MAX_SRC_DATA = 0xffff;
        constexpr   int DBG_ICL_MAX_SRC_DATA_OFFSET = 0;
        constexpr   int DBG_ICL_MAX_SRC_DATA_RESET = 0x1b9f;
        XDB__REG_STRING_TYPE DBG_ICL_MAX_SRC_DATA_RANGE[] = {"C5A", 0};
        constexpr   double DBG_ICL_MAX_SRC_DATA_LSB = 402.46e-6;
        // Definitions for FC_rev0::DBG_ICL_MAX_SNK
        constexpr  XDB::REG_ADDR_TYPE DBG_ICL_MAX_SNK = 0x37c;
        constexpr   XDB::REG_MASK_TYPE DBG_ICL_MAX_SNK_DATA = 0xffff;
        constexpr   int DBG_ICL_MAX_SNK_DATA_OFFSET = 0;
        constexpr   int DBG_ICL_MAX_SNK_DATA_RESET = 0x850;
        XDB__REG_STRING_TYPE DBG_ICL_MAX_SNK_DATA_RANGE[] = {"C5A", 0};
        constexpr   double DBG_ICL_MAX_SNK_DATA_LSB = 402.46e-6;
      // End Module FC
      // Begin Module AWG
        // Definitions for AWG_rev0::AWG_CSR
        constexpr  XDB::REG_ADDR_TYPE AWG_CSR = 0x400;
        constexpr   int  AWG_CSR_RTLGEN = 0;
        XDB__REG_STRING_TYPE  AWG_CSR_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE AWG_CSR_TR_ERR = 0x60000;
        constexpr   int AWG_CSR_TR_ERR_OFFSET = 17;
        constexpr   int AWG_CSR_TR_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AWG_CSR_BUSY = 0x10000;
        constexpr   int AWG_CSR_BUSY_OFFSET = 16;
        constexpr   int AWG_CSR_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AWG_CSR_NUM_LOOPS_EN_WE = 0x8000;
        constexpr   int AWG_CSR_NUM_LOOPS_EN_WE_OFFSET = 15;
        constexpr   int AWG_CSR_NUM_LOOPS_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AWG_CSR_NUM_LOOPS_EN = 0x4000;
        constexpr   int AWG_CSR_NUM_LOOPS_EN_OFFSET = 14;
        constexpr   int AWG_CSR_NUM_LOOPS_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AWG_CSR_TR_WE = 0x2000;
        constexpr   int AWG_CSR_TR_WE_OFFSET = 13;
        constexpr   int AWG_CSR_TR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AWG_CSR_TR = 0x1c00;
        constexpr   int AWG_CSR_TR_OFFSET = 10;
        constexpr   int AWG_CSR_TR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AWG_CSR_TYPE_WE = 0x200;
        constexpr   int AWG_CSR_TYPE_WE_OFFSET = 9;
        constexpr   int AWG_CSR_TYPE_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AWG_CSR_TYPE = 0x180;
        constexpr   int AWG_CSR_TYPE_OFFSET = 7;
        constexpr   int AWG_CSR_TYPE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AWG_CSR_TR_SRC_WE = 0x40;
        constexpr   int AWG_CSR_TR_SRC_WE_OFFSET = 6;
        constexpr   int AWG_CSR_TR_SRC_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AWG_CSR_TR_SRC = 0x30;
        constexpr   int AWG_CSR_TR_SRC_OFFSET = 4;
        constexpr   int AWG_CSR_TR_SRC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AWG_CSR_ARM_WE = 0x8;
        constexpr   int AWG_CSR_ARM_WE_OFFSET = 3;
        constexpr   int AWG_CSR_ARM_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AWG_CSR_ARM = 0x4;
        constexpr   int AWG_CSR_ARM_OFFSET = 2;
        constexpr   int AWG_CSR_ARM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AWG_CSR_RUN_WE = 0x2;
        constexpr   int AWG_CSR_RUN_WE_OFFSET = 1;
        constexpr   int AWG_CSR_RUN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AWG_CSR_RUN = 0x1;
        constexpr   int AWG_CSR_RUN_OFFSET = 0;
        constexpr   int AWG_CSR_RUN_RESET = 0x0;
        // Definitions for AWG_rev0::AWG_TRG_TIMER
        constexpr  XDB::REG_ADDR_TYPE AWG_TRG_TIMER = 0x404;
        XDB__REG_STRING_TYPE  AWG_TRG_TIMER_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE AWG_TRG_TIMER_VAL_WE = 0x1000000;
        constexpr   int AWG_TRG_TIMER_VAL_WE_OFFSET = 24;
        constexpr   int AWG_TRG_TIMER_VAL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AWG_TRG_TIMER_VAL = 0xffffff;
        constexpr   int AWG_TRG_TIMER_VAL_OFFSET = 0;
        constexpr   int AWG_TRG_TIMER_VAL_RESET = 0x0;
        // Definitions for AWG_rev0::AWG_START
        constexpr  XDB::REG_ADDR_TYPE AWG_START = 0x408;
        XDB__REG_STRING_TYPE  AWG_START_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE AWG_START_VAL = 0xffff;
        constexpr   int AWG_START_VAL_OFFSET = 0;
        constexpr   int AWG_START_VAL_RESET = 0x0;
        XDB__REG_STRING_TYPE AWG_START_VAL_MODE = "2s-Comp";
        // Definitions for AWG_rev0::AWG_END
        constexpr  XDB::REG_ADDR_TYPE AWG_END = 0x40c;
        XDB__REG_STRING_TYPE  AWG_END_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE AWG_END_VAL = 0xffff;
        constexpr   int AWG_END_VAL_OFFSET = 0;
        constexpr   int AWG_END_VAL_RESET = 0x8000;
        XDB__REG_STRING_TYPE AWG_END_VAL_MODE = "2s-Comp";
        // Definitions for AWG_rev0::AWG_STEP_SZ
        constexpr  XDB::REG_ADDR_TYPE AWG_STEP_SZ = 0x410;
        XDB__REG_STRING_TYPE  AWG_STEP_SZ_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE AWG_STEP_SZ_VAL = 0xffffffff;
        constexpr   int AWG_STEP_SZ_VAL_OFFSET = 0;
        constexpr   int AWG_STEP_SZ_VAL_RESET = 0x0;
        XDB__REG_STRING_TYPE AWG_STEP_SZ_VAL_MODE = "2s-Comp";
        // Definitions for AWG_rev0::AWG_NUM_POINTS
        constexpr  XDB::REG_ADDR_TYPE AWG_NUM_POINTS = 0x414;
        XDB__REG_STRING_TYPE  AWG_NUM_POINTS_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE AWG_NUM_POINTS_POINTS_WE = 0x20000;
        constexpr   int AWG_NUM_POINTS_POINTS_WE_OFFSET = 17;
        constexpr   XDB::REG_MASK_TYPE AWG_NUM_POINTS_POINTS = 0x1ffff;
        constexpr   int AWG_NUM_POINTS_POINTS_OFFSET = 0;
        constexpr   int AWG_NUM_POINTS_POINTS_RESET = 0x0;
        // Definitions for AWG_rev0::AWG_NUM_LOOPS
        constexpr  XDB::REG_ADDR_TYPE AWG_NUM_LOOPS = 0x418;
        XDB__REG_STRING_TYPE  AWG_NUM_LOOPS_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE AWG_NUM_LOOPS_LOOPS_WE = 0x80000;
        constexpr   int AWG_NUM_LOOPS_LOOPS_WE_OFFSET = 19;
        constexpr   XDB::REG_MASK_TYPE AWG_NUM_LOOPS_LOOPS = 0x7ffff;
        constexpr   int AWG_NUM_LOOPS_LOOPS_OFFSET = 0;
        constexpr   int AWG_NUM_LOOPS_LOOPS_RESET = 0x0;
        // Definitions for AWG_rev0::AWG_RAMDAT_P
        constexpr  XDB::REG_ADDR_TYPE AWG_RAMDAT_P = 0x41c;
        constexpr   int  AWG_RAMDAT_P_RTLGEN = 0;
        XDB__REG_STRING_TYPE  AWG_RAMDAT_P_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE AWG_RAMDAT_P_ADR = 0xffff;
        constexpr   int AWG_RAMDAT_P_ADR_OFFSET = 0;
        constexpr   int AWG_RAMDAT_P_ADR_RESET = 0x0;
        // Definitions for AWG_rev0::AWG_RAMDAT
        constexpr  XDB::REG_ADDR_TYPE AWG_RAMDAT = 0x420;
        constexpr   int  AWG_RAMDAT_RTLGEN = 0;
        XDB__REG_STRING_TYPE  AWG_RAMDAT_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE AWG_RAMDAT_VAL = 0xffff;
        constexpr   int AWG_RAMDAT_VAL_OFFSET = 0;
        constexpr   int AWG_RAMDAT_VAL_RESET = 0x0;
        // Definitions for AWG_rev0::AWG_AMPL
        constexpr  XDB::REG_ADDR_TYPE AWG_AMPL = 0x424;
        XDB__REG_STRING_TYPE  AWG_AMPL_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE AWG_AMPL_VAL = 0xffff;
        constexpr   int AWG_AMPL_VAL_OFFSET = 0;
        constexpr   int AWG_AMPL_VAL_RESET = 0x0;
        // Definitions for AWG_rev0::DBG_AWG_OUTPUT
        constexpr  XDB::REG_ADDR_TYPE DBG_AWG_OUTPUT = 0x4f8;
        XDB__REG_STRING_TYPE  DBG_AWG_OUTPUT_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE DBG_AWG_OUTPUT_VAL = 0xffffffff;
        constexpr   int DBG_AWG_OUTPUT_VAL_OFFSET = 0;
        constexpr   int DBG_AWG_OUTPUT_VAL_RESET = 0x0;
        XDB__REG_STRING_TYPE DBG_AWG_OUTPUT_VAL_MODE = "2s-Comp";
        // Definitions for AWG_rev0::DBG_AWG_STATE
        constexpr  XDB::REG_ADDR_TYPE DBG_AWG_STATE = 0x4fc;
        XDB__REG_STRING_TYPE  DBG_AWG_STATE_RESOURCES = "0,2..3";
      // End Module AWG
      // Begin Module RAIL
        // Definitions for RAIL_rev0::RAIL_MISC
        constexpr  XDB::REG_ADDR_TYPE RAIL_MISC = 0x500;
        XDB__REG_STRING_TYPE  RAIL_MISC_FWRITE = "'RAIL_SW_A 30A_EN'";
        XDB__REG_STRING_TYPE  RAIL_MISC_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE RAIL_MISC_RP = 0x80000000;
        constexpr   int RAIL_MISC_RP_OFFSET = 31;
        constexpr   int RAIL_MISC_RP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RAIL_MISC_NRAIL_BAL_TOO_BIG = 0x40000000;
        constexpr   int RAIL_MISC_NRAIL_BAL_TOO_BIG_OFFSET = 30;
        constexpr   int RAIL_MISC_NRAIL_BAL_TOO_BIG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RAIL_MISC_PRAIL_BAL_TOO_BIG = 0x20000000;
        constexpr   int RAIL_MISC_PRAIL_BAL_TOO_BIG_OFFSET = 29;
        constexpr   int RAIL_MISC_PRAIL_BAL_TOO_BIG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RAIL_MISC_NRAIL_30A_TOO_BIG = 0x10000000;
        constexpr   int RAIL_MISC_NRAIL_30A_TOO_BIG_OFFSET = 28;
        constexpr   int RAIL_MISC_NRAIL_30A_TOO_BIG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RAIL_MISC_PRAIL_30A_TOO_BIG = 0x8000000;
        constexpr   int RAIL_MISC_PRAIL_30A_TOO_BIG_OFFSET = 27;
        constexpr   int RAIL_MISC_PRAIL_30A_TOO_BIG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RAIL_MISC_ID = 0x6000000;
        constexpr   int RAIL_MISC_ID_OFFSET = 25;
        constexpr   XDB::REG_MASK_TYPE RAIL_MISC_TEMP_GT_75DEG = 0x1000000;
        constexpr   int RAIL_MISC_TEMP_GT_75DEG_OFFSET = 24;
        constexpr   int RAIL_MISC_TEMP_GT_75DEG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RAIL_MISC_SW_SPI_BSY = 0x800000;
        constexpr   int RAIL_MISC_SW_SPI_BSY_OFFSET = 23;
        constexpr   int RAIL_MISC_SW_SPI_BSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RAIL_MISC_DBG_SPI_SM = 0x1e0000;
        constexpr   int RAIL_MISC_DBG_SPI_SM_OFFSET = 17;
        constexpr   int RAIL_MISC_DBG_SPI_SM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RAIL_MISC_DBG_SPI_XFR = 0x1c000;
        constexpr   int RAIL_MISC_DBG_SPI_XFR_OFFSET = 14;
        constexpr   int RAIL_MISC_DBG_SPI_XFR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RAIL_MISC_SW_SPI_STATE = 0x3000;
        constexpr   int RAIL_MISC_SW_SPI_STATE_OFFSET = 12;
        constexpr   int RAIL_MISC_SW_SPI_STATE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RAIL_MISC_WR_BSY_ERR = 0x800;
        constexpr   int RAIL_MISC_WR_BSY_ERR_OFFSET = 11;
        constexpr   int RAIL_MISC_WR_BSY_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RAIL_MISC_CTL_WE = 0x400;
        constexpr   int RAIL_MISC_CTL_WE_OFFSET = 10;
        constexpr   int RAIL_MISC_CTL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RAIL_MISC_SPD = 0x200;
        constexpr   int RAIL_MISC_SPD_OFFSET = 9;
        constexpr   int RAIL_MISC_SPD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RAIL_MISC_PWR = 0x100;
        constexpr   int RAIL_MISC_PWR_OFFSET = 8;
        constexpr   int RAIL_MISC_PWR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RAIL_MISC_VREF_WE = 0x80;
        constexpr   int RAIL_MISC_VREF_WE_OFFSET = 7;
        constexpr   int RAIL_MISC_VREF_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RAIL_MISC_VREF = 0x60;
        constexpr   int RAIL_MISC_VREF_OFFSET = 5;
        constexpr   int RAIL_MISC_VREF_RESET = 0x2;
        constexpr   XDB::REG_MASK_TYPE RAIL_MISC_30A_EN_WE = 0x10;
        constexpr   int RAIL_MISC_30A_EN_WE_OFFSET = 4;
        constexpr   int RAIL_MISC_30A_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RAIL_MISC_30A_EN = 0x8;
        constexpr   int RAIL_MISC_30A_EN_OFFSET = 3;
        constexpr   int RAIL_MISC_30A_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RAIL_MISC_RAIL_SW_A_WE = 0x4;
        constexpr   int RAIL_MISC_RAIL_SW_A_WE_OFFSET = 2;
        constexpr   int RAIL_MISC_RAIL_SW_A_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RAIL_MISC_RAIL_SW_A = 0x3;
        constexpr   int RAIL_MISC_RAIL_SW_A_OFFSET = 0;
        constexpr   int RAIL_MISC_RAIL_SW_A_RESET = 0x0;
        // Definitions for RAIL_rev0::RDAC_DATA
        constexpr  XDB::REG_ADDR_TYPE RDAC_DATA = 0x504;
        XDB__REG_STRING_TYPE  RDAC_DATA_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE RDAC_DATA_NEG_RAMP_DISABLE = 0x20000000;
        constexpr   int RDAC_DATA_NEG_RAMP_DISABLE_OFFSET = 29;
        constexpr   int RDAC_DATA_NEG_RAMP_DISABLE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RDAC_DATA_NEG_WE = 0x10000000;
        constexpr   int RDAC_DATA_NEG_WE_OFFSET = 28;
        constexpr   int RDAC_DATA_NEG_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RDAC_DATA_NEG = 0xfff0000;
        constexpr   int RDAC_DATA_NEG_OFFSET = 16;
        constexpr   int RDAC_DATA_NEG_RESET = 0xf00;
        constexpr   XDB::REG_MASK_TYPE RDAC_DATA_POS_RAMP_DISABLE = 0x2000;
        constexpr   int RDAC_DATA_POS_RAMP_DISABLE_OFFSET = 13;
        constexpr   int RDAC_DATA_POS_RAMP_DISABLE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RDAC_DATA_POS_WE = 0x1000;
        constexpr   int RDAC_DATA_POS_WE_OFFSET = 12;
        constexpr   int RDAC_DATA_POS_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RDAC_DATA_POS = 0xfff;
        constexpr   int RDAC_DATA_POS_OFFSET = 0;
        constexpr   int RDAC_DATA_POS_RESET = 0xf00;
      // End Module RAIL
      // Begin Module FCB
        // Definitions for FCB_rev0::CH_CSR
        constexpr  XDB::REG_ADDR_TYPE CH_CSR = 0x600;
        constexpr   int  CH_CSR_RTLGEN = 0;
        XDB__REG_STRING_TYPE  CH_CSR_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE CH_CSR_LOAD_DAC = 0x8;
        constexpr   int CH_CSR_LOAD_DAC_OFFSET = 3;
        constexpr   int CH_CSR_LOAD_DAC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH_CSR_FIFO_RST = 0x2;
        constexpr   int CH_CSR_FIFO_RST_OFFSET = 1;
        constexpr   int CH_CSR_FIFO_RST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH_CSR_RST = 0x1;
        constexpr   int CH_CSR_RST_OFFSET = 0;
        constexpr   int CH_CSR_RST_RESET = 0x0;
        // Definitions for FCB_rev0::GATE_ON
        constexpr  XDB::REG_ADDR_TYPE GATE_ON = 0x604;
        constexpr   int  GATE_ON_RTLGEN = 0;
        XDB__REG_STRING_TYPE  GATE_ON_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE GATE_ON_GATE_ST = 0x4;
        constexpr   int GATE_ON_GATE_ST_OFFSET = 2;
        constexpr   int GATE_ON_GATE_ST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE GATE_ON_GATE_ON_WE = 0x2;
        constexpr   int GATE_ON_GATE_ON_WE_OFFSET = 1;
        constexpr   int GATE_ON_GATE_ON_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE GATE_ON_GATE_ON = 0x1;
        constexpr   int GATE_ON_GATE_ON_OFFSET = 0;
        constexpr   int GATE_ON_GATE_ON_RESET = 0x0;
        // Definitions for FCB_rev0::MSMPL_REQ
        constexpr  XDB::REG_ADDR_TYPE MSMPL_REQ = 0x608;
        constexpr   int  MSMPL_REQ_RTLGEN = 0;
        XDB__REG_STRING_TYPE  MSMPL_REQ_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE MSMPL_REQ_CLR_MEAS_ERR = 0xc0000000;
        constexpr   int MSMPL_REQ_CLR_MEAS_ERR_OFFSET = 30;
        constexpr   int MSMPL_REQ_CLR_MEAS_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MSMPL_REQ_TRG = 0x40000;
        constexpr   int MSMPL_REQ_TRG_OFFSET = 18;
        constexpr   int MSMPL_REQ_TRG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MSMPL_REQ_ARM_WE = 0x20000;
        constexpr   int MSMPL_REQ_ARM_WE_OFFSET = 17;
        constexpr   int MSMPL_REQ_ARM_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MSMPL_REQ_ARM = 0x10000;
        constexpr   int MSMPL_REQ_ARM_OFFSET = 16;
        constexpr   int MSMPL_REQ_ARM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MSMPL_REQ_CH_SMPL_VAL = 0x7fff;
        constexpr   int MSMPL_REQ_CH_SMPL_VAL_OFFSET = 0;
        constexpr   int MSMPL_REQ_CH_SMPL_VAL_RESET = 0x0;
        // Definitions for FCB_rev0::FIFO_SMPL_CNT
        constexpr  XDB::REG_ADDR_TYPE FIFO_SMPL_CNT = 0x60c;
        XDB__REG_STRING_TYPE  FIFO_SMPL_CNT_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE FIFO_SMPL_CNT_SMPL_CNT = 0xffff0000;
        constexpr   int FIFO_SMPL_CNT_SMPL_CNT_OFFSET = 16;
        constexpr   int FIFO_SMPL_CNT_SMPL_CNT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FIFO_SMPL_CNT_FIFO_CNT = 0xffff;
        constexpr   int FIFO_SMPL_CNT_FIFO_CNT_OFFSET = 0;
        constexpr   int FIFO_SMPL_CNT_FIFO_CNT_RESET = 0x0;
        // Definitions for FCB_rev0::FIFO_RD_DATA
        constexpr  XDB::REG_ADDR_TYPE FIFO_RD_DATA = 0x610;
        constexpr   int  FIFO_RD_DATA_RTLGEN = 0;
        XDB__REG_STRING_TYPE  FIFO_RD_DATA_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE FIFO_RD_DATA_DATA = 0xffff;
        constexpr   int FIFO_RD_DATA_DATA_OFFSET = 0;
        constexpr   int FIFO_RD_DATA_DATA_RESET = 0x0;
        // Definitions for FCB_rev0::FIFO_STAT
        constexpr  XDB::REG_ADDR_TYPE FIFO_STAT = 0x614;
        constexpr   int  FIFO_STAT_RTLGEN = 0;
        XDB__REG_STRING_TYPE  FIFO_STAT_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE FIFO_STAT_FIFO_OVERFLOW = 0x8;
        constexpr   int FIFO_STAT_FIFO_OVERFLOW_OFFSET = 3;
        constexpr   int FIFO_STAT_FIFO_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FIFO_STAT_FIFO_UNDERFLOW = 0x4;
        constexpr   int FIFO_STAT_FIFO_UNDERFLOW_OFFSET = 2;
        constexpr   int FIFO_STAT_FIFO_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FIFO_STAT_FIFO_FULL = 0x2;
        constexpr   int FIFO_STAT_FIFO_FULL_OFFSET = 1;
        constexpr   int FIFO_STAT_FIFO_FULL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FIFO_STAT_FIFO_EMPTY = 0x1;
        constexpr   int FIFO_STAT_FIFO_EMPTY_OFFSET = 0;
        constexpr   int FIFO_STAT_FIFO_EMPTY_RESET = 0x1;
        // Definitions for FCB_rev0::MEAS_STAT
        constexpr  XDB::REG_ADDR_TYPE MEAS_STAT = 0x618;
        constexpr   XDB::REG_MASK_TYPE MEAS_STAT_RX_TRG_ST = 0x3;
        constexpr   int MEAS_STAT_RX_TRG_ST_OFFSET = 0;
        constexpr   int MEAS_STAT_RX_TRG_ST_RESET = 0x0;
        // Definitions for FCB_rev0::MEAS_GATE
        constexpr  XDB::REG_ADDR_TYPE MEAS_GATE = 0x61c;
        XDB__REG_STRING_TYPE  MEAS_GATE_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE MEAS_GATE_MEAS_MODE = 0xc000;
        constexpr   int MEAS_GATE_MEAS_MODE_OFFSET = 14;
        constexpr   int MEAS_GATE_MEAS_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MEAS_GATE_MEAS_SYNC_TRG_SEL_WE = 0x400;
        constexpr   int MEAS_GATE_MEAS_SYNC_TRG_SEL_WE_OFFSET = 10;
        constexpr   int MEAS_GATE_MEAS_SYNC_TRG_SEL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MEAS_GATE_MEAS_SYNC_TRG_SEL = 0x380;
        constexpr   int MEAS_GATE_MEAS_SYNC_TRG_SEL_OFFSET = 7;
        constexpr   int MEAS_GATE_MEAS_SYNC_TRG_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MEAS_GATE_GATE_ON_MODE_WE = 0x40;
        constexpr   int MEAS_GATE_GATE_ON_MODE_WE_OFFSET = 6;
        constexpr   int MEAS_GATE_GATE_ON_MODE_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MEAS_GATE_GATE_ON_MODE = 0x30;
        constexpr   int MEAS_GATE_GATE_ON_MODE_OFFSET = 4;
        constexpr   int MEAS_GATE_GATE_ON_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MEAS_GATE_SYNC_TRG_SEL_WE = 0x8;
        constexpr   int MEAS_GATE_SYNC_TRG_SEL_WE_OFFSET = 3;
        constexpr   int MEAS_GATE_SYNC_TRG_SEL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MEAS_GATE_SYNC_TRG_SEL = 0x7;
        constexpr   int MEAS_GATE_SYNC_TRG_SEL_OFFSET = 0;
        constexpr   int MEAS_GATE_SYNC_TRG_SEL_RESET = 0x0;
        // Definitions for FCB_rev0::GATE_TIME
        constexpr  XDB::REG_ADDR_TYPE GATE_TIME = 0x620;
        XDB__REG_STRING_TYPE  GATE_TIME_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE GATE_TIME_TIME_WE = 0x800000;
        constexpr   int GATE_TIME_TIME_WE_OFFSET = 23;
        constexpr   int GATE_TIME_TIME_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE GATE_TIME_TIME = 0x7fffff;
        constexpr   int GATE_TIME_TIME_OFFSET = 0;
        constexpr   int GATE_TIME_TIME_RESET = 0x0;
        // Definitions for FCB_rev0::FIFO_WR_DATA
        constexpr  XDB::REG_ADDR_TYPE FIFO_WR_DATA = 0x624;
        XDB__REG_STRING_TYPE  FIFO_WR_DATA_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE FIFO_WR_DATA_DATA = 0xffff;
        constexpr   int FIFO_WR_DATA_DATA_OFFSET = 0;
        constexpr   int FIFO_WR_DATA_DATA_RESET = 0x0;
        // Definitions for FCB_rev0::CHAN_RW_STAT
        constexpr  XDB::REG_ADDR_TYPE CHAN_RW_STAT = 0x628;
        constexpr   int  CHAN_RW_STAT_RTLGEN = 0;
        XDB__REG_STRING_TYPE  CHAN_RW_STAT_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE CHAN_RW_STAT_WRREQ_IN_MEAS = 0xff00;
        constexpr   int CHAN_RW_STAT_WRREQ_IN_MEAS_OFFSET = 8;
        constexpr   int CHAN_RW_STAT_WRREQ_IN_MEAS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CHAN_RW_STAT_RDREQ_IN_MEAS = 0xff;
        constexpr   int CHAN_RW_STAT_RDREQ_IN_MEAS_OFFSET = 0;
        constexpr   int CHAN_RW_STAT_RDREQ_IN_MEAS_RESET = 0x0;
        // Definitions for FCB_rev0::DEBUG_WR_FRAME
        constexpr  XDB::REG_ADDR_TYPE DEBUG_WR_FRAME = 0x62c;
        constexpr   int  DEBUG_WR_FRAME_RTLGEN = 0;
        XDB__REG_STRING_TYPE  DEBUG_WR_FRAME_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE DEBUG_WR_FRAME_H_DATA = 0xfff0000;
        constexpr   int DEBUG_WR_FRAME_H_DATA_OFFSET = 16;
        constexpr   int DEBUG_WR_FRAME_H_DATA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DEBUG_WR_FRAME_L_DATA = 0xffff;
        constexpr   int DEBUG_WR_FRAME_L_DATA_OFFSET = 0;
        constexpr   int DEBUG_WR_FRAME_L_DATA_RESET = 0x0;
        // Definitions for FCB_rev0::DEBUG_RD_FRAME
        constexpr  XDB::REG_ADDR_TYPE DEBUG_RD_FRAME = 0x630;
        constexpr   int  DEBUG_RD_FRAME_RTLGEN = 0;
        XDB__REG_STRING_TYPE  DEBUG_RD_FRAME_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE DEBUG_RD_FRAME_H_DATA = 0xfff0000;
        constexpr   int DEBUG_RD_FRAME_H_DATA_OFFSET = 16;
        constexpr   int DEBUG_RD_FRAME_H_DATA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DEBUG_RD_FRAME_L_DATA = 0xffff;
        constexpr   int DEBUG_RD_FRAME_L_DATA_OFFSET = 0;
        constexpr   int DEBUG_RD_FRAME_L_DATA_RESET = 0x0;
        // Definitions for FCB_rev0::MEAS_ACCU
        constexpr  XDB::REG_ADDR_TYPE MEAS_ACCU = 0x634;
        constexpr   int  MEAS_ACCU_RTLGEN = 0;
        constexpr   XDB::REG_MASK_TYPE MEAS_ACCU_MEAS_ERR = 0xe0000000;
        constexpr   int MEAS_ACCU_MEAS_ERR_OFFSET = 29;
        constexpr   int MEAS_ACCU_MEAS_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MEAS_ACCU_DAT = 0x1fffffff;
        constexpr   int MEAS_ACCU_DAT_OFFSET = 0;
        constexpr   int MEAS_ACCU_DAT_RESET = 0x0;
        // Definitions for FCB_rev0::MEAS_ACCU_P
        constexpr  XDB::REG_ADDR_TYPE MEAS_ACCU_P = 0x638;
        constexpr   int  MEAS_ACCU_P_RTLGEN = 0;
        constexpr   XDB::REG_MASK_TYPE MEAS_ACCU_P_NUM_WE = 0x8;
        constexpr   int MEAS_ACCU_P_NUM_WE_OFFSET = 3;
        constexpr   int MEAS_ACCU_P_NUM_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MEAS_ACCU_P_NUM = 0x7;
        constexpr   int MEAS_ACCU_P_NUM_OFFSET = 0;
        constexpr   int MEAS_ACCU_P_NUM_RESET = 0x0;
        // Definitions for FCB_rev0::VI_ADC_DATA
        constexpr  XDB::REG_ADDR_TYPE VI_ADC_DATA = 0x63c;
        XDB__REG_STRING_TYPE  VI_ADC_DATA_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE VI_ADC_DATA_VDATA = 0xffff0000;
        constexpr   int VI_ADC_DATA_VDATA_OFFSET = 16;
        constexpr   int VI_ADC_DATA_VDATA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VI_ADC_DATA_IDATA = 0xffff;
        constexpr   int VI_ADC_DATA_IDATA_OFFSET = 0;
        constexpr   int VI_ADC_DATA_IDATA_RESET = 0x0;
      // End Module FCB
      // Begin Module RELAY
        // Definitions for RELAY_rev0::RLY_CSR
        constexpr  XDB::REG_ADDR_TYPE RLY_CSR = 0x700;
        constexpr   XDB::REG_MASK_TYPE RLY_CSR_BUSY = 0x80000000;
        constexpr   int RLY_CSR_BUSY_OFFSET = 31;
        constexpr   int RLY_CSR_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RLY_CSR_TEST_SDO = 0x40000000;
        constexpr   int RLY_CSR_TEST_SDO_OFFSET = 30;
        constexpr   int RLY_CSR_TEST_SDO_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RLY_CSR_PDCD_L_WE = 0x8;
        constexpr   int RLY_CSR_PDCD_L_WE_OFFSET = 3;
        constexpr   int RLY_CSR_PDCD_L_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RLY_CSR_PDCD_L = 0x4;
        constexpr   int RLY_CSR_PDCD_L_OFFSET = 2;
        constexpr   int RLY_CSR_PDCD_L_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE RLY_CSR_SPLD_L_WE = 0x2;
        constexpr   int RLY_CSR_SPLD_L_WE_OFFSET = 1;
        constexpr   int RLY_CSR_SPLD_L_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RLY_CSR_SPLD_L = 0x1;
        constexpr   int RLY_CSR_SPLD_L_OFFSET = 0;
        constexpr   int RLY_CSR_SPLD_L_RESET = 0x1;
        // Definitions for RELAY_rev0::RLY
        constexpr  XDB::REG_ADDR_TYPE RLY = 0x704;
        constexpr   int  RLY_RTLGEN = 0;
        XDB__REG_STRING_TYPE  RLY_RESOURCES = "0-3";
        constexpr   XDB::REG_MASK_TYPE RLY_HHS_WE = 0x80000;
        constexpr   int RLY_HHS_WE_OFFSET = 19;
        constexpr   int RLY_HHS_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RLY_HHS = 0x40000;
        constexpr   int RLY_HHS_OFFSET = 18;
        constexpr   int RLY_HHS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RLY_LHS_WE = 0x20000;
        constexpr   int RLY_LHS_WE_OFFSET = 17;
        constexpr   int RLY_LHS_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RLY_LHS = 0x10000;
        constexpr   int RLY_LHS_OFFSET = 16;
        constexpr   int RLY_LHS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RLY_HFC_WE = 0x8000;
        constexpr   int RLY_HFC_WE_OFFSET = 15;
        constexpr   int RLY_HFC_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RLY_HFC = 0x4000;
        constexpr   int RLY_HFC_OFFSET = 14;
        constexpr   int RLY_HFC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RLY_LFC_WE = 0x2000;
        constexpr   int RLY_LFC_WE_OFFSET = 13;
        constexpr   int RLY_LFC_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RLY_LFC = 0x1000;
        constexpr   int RLY_LFC_OFFSET = 12;
        constexpr   int RLY_LFC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RLY_GC_WE = 0x800;
        constexpr   int RLY_GC_WE_OFFSET = 11;
        constexpr   int RLY_GC_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RLY_GC = 0x400;
        constexpr   int RLY_GC_OFFSET = 10;
        constexpr   int RLY_GC_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE RLY_RHS1_WE = 0x80;
        constexpr   int RLY_RHS1_WE_OFFSET = 7;
        constexpr   int RLY_RHS1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RLY_RHS1 = 0x40;
        constexpr   int RLY_RHS1_OFFSET = 6;
        constexpr   int RLY_RHS1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RLY_RLS1_WE = 0x20;
        constexpr   int RLY_RLS1_WE_OFFSET = 5;
        constexpr   int RLY_RLS1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RLY_RLS1 = 0x10;
        constexpr   int RLY_RLS1_OFFSET = 4;
        constexpr   int RLY_RLS1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RLY_FH1_WE = 0x8;
        constexpr   int RLY_FH1_WE_OFFSET = 3;
        constexpr   int RLY_FH1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RLY_FH1 = 0x4;
        constexpr   int RLY_FH1_OFFSET = 2;
        constexpr   int RLY_FH1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RLY_FL1_WE = 0x2;
        constexpr   int RLY_FL1_WE_OFFSET = 1;
        constexpr   int RLY_FL1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RLY_FL1 = 0x1;
        constexpr   int RLY_FL1_OFFSET = 0;
        constexpr   int RLY_FL1_RESET = 0x0;
        // Definitions for RELAY_rev0::RLY_I_SHARE
        constexpr  XDB::REG_ADDR_TYPE RLY_I_SHARE = 0x708;
        constexpr   XDB::REG_MASK_TYPE RLY_I_SHARE_CH1MSTR_WE = 0x20;
        constexpr   int RLY_I_SHARE_CH1MSTR_WE_OFFSET = 5;
        constexpr   int RLY_I_SHARE_CH1MSTR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RLY_I_SHARE_CH1MSTR = 0x18;
        constexpr   int RLY_I_SHARE_CH1MSTR_OFFSET = 3;
        constexpr   int RLY_I_SHARE_CH1MSTR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RLY_I_SHARE_CH2MSTR_WE = 0x4;
        constexpr   int RLY_I_SHARE_CH2MSTR_WE_OFFSET = 2;
        constexpr   int RLY_I_SHARE_CH2MSTR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RLY_I_SHARE_CH2MSTR = 0x3;
        constexpr   int RLY_I_SHARE_CH2MSTR_OFFSET = 0;
        constexpr   int RLY_I_SHARE_CH2MSTR_RESET = 0x0;
        // Definitions for RELAY_rev0::RLY_I_SHARE_ERR
        constexpr  XDB::REG_ADDR_TYPE RLY_I_SHARE_ERR = 0x70c;
        constexpr   XDB::REG_MASK_TYPE RLY_I_SHARE_ERR_CH2MSTR_ERR = 0x2;
        constexpr   int RLY_I_SHARE_ERR_CH2MSTR_ERR_OFFSET = 1;
        constexpr   int RLY_I_SHARE_ERR_CH2MSTR_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RLY_I_SHARE_ERR_CH1MSTR_ERR = 0x1;
        constexpr   int RLY_I_SHARE_ERR_CH1MSTR_ERR_OFFSET = 0;
        constexpr   int RLY_I_SHARE_ERR_CH1MSTR_ERR_RESET = 0x0;
        // Definitions for RELAY_rev0::RLY_LFC_DLY
        constexpr  XDB::REG_ADDR_TYPE RLY_LFC_DLY = 0x710;
        constexpr   XDB::REG_MASK_TYPE RLY_LFC_DLY_RLY_LFC_DLY_ST = 0xc;
        constexpr   int RLY_LFC_DLY_RLY_LFC_DLY_ST_OFFSET = 2;
        constexpr   int RLY_LFC_DLY_RLY_LFC_DLY_ST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RLY_LFC_DLY_RLY_LFC_DLY_EN = 0x3;
        constexpr   int RLY_LFC_DLY_RLY_LFC_DLY_EN_OFFSET = 0;
        constexpr   int RLY_LFC_DLY_RLY_LFC_DLY_EN_RESET = 0x0;
        // Definitions for RELAY_rev0::RLY_LFC_DELAY
        constexpr  XDB::REG_ADDR_TYPE RLY_LFC_DELAY = 0x714;
        constexpr   XDB::REG_MASK_TYPE RLY_LFC_DELAY_VAL = 0xffff;
        constexpr   int RLY_LFC_DELAY_VAL_OFFSET = 0;
        constexpr   int RLY_LFC_DELAY_VAL_RESET = 0x7a08;
        // Definitions for RELAY_rev0::DBG_IO_HSLS
        constexpr  XDB::REG_ADDR_TYPE DBG_IO_HSLS = 0x7ec;
        constexpr   int  DBG_IO_HSLS_RTLGEN = 0;
        XDB__REG_STRING_TYPE  DBG_IO_HSLS_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE DBG_IO_HSLS_LHS_CAL_WE = 0x80000000;
        constexpr   int DBG_IO_HSLS_LHS_CAL_WE_OFFSET = 31;
        constexpr   int DBG_IO_HSLS_LHS_CAL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_IO_HSLS_LHS_B_CAL = 0x40000000;
        constexpr   int DBG_IO_HSLS_LHS_B_CAL_OFFSET = 30;
        constexpr   int DBG_IO_HSLS_LHS_B_CAL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_IO_HSLS_LHS_A_CAL = 0x20000000;
        constexpr   int DBG_IO_HSLS_LHS_A_CAL_OFFSET = 29;
        constexpr   int DBG_IO_HSLS_LHS_A_CAL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_IO_HSLS_HHS_CAL_WE = 0x10000000;
        constexpr   int DBG_IO_HSLS_HHS_CAL_WE_OFFSET = 28;
        constexpr   int DBG_IO_HSLS_HHS_CAL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_IO_HSLS_HHS_B_CAL = 0x8000000;
        constexpr   int DBG_IO_HSLS_HHS_B_CAL_OFFSET = 27;
        constexpr   int DBG_IO_HSLS_HHS_B_CAL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_IO_HSLS_HHS_A_CAL = 0x4000000;
        constexpr   int DBG_IO_HSLS_HHS_A_CAL_OFFSET = 26;
        constexpr   int DBG_IO_HSLS_HHS_A_CAL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_IO_HSLS_LS_CAL_WE = 0x2000000;
        constexpr   int DBG_IO_HSLS_LS_CAL_WE_OFFSET = 25;
        constexpr   int DBG_IO_HSLS_LS_CAL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_IO_HSLS_LS_CAL = 0x1000000;
        constexpr   int DBG_IO_HSLS_LS_CAL_OFFSET = 24;
        constexpr   int DBG_IO_HSLS_LS_CAL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_IO_HSLS_HS_CAL_WE = 0x800000;
        constexpr   int DBG_IO_HSLS_HS_CAL_WE_OFFSET = 23;
        constexpr   int DBG_IO_HSLS_HS_CAL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_IO_HSLS_HS_CAL = 0x400000;
        constexpr   int DBG_IO_HSLS_HS_CAL_OFFSET = 22;
        constexpr   int DBG_IO_HSLS_HS_CAL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_IO_HSLS_GND_COMM_WE = 0x80000;
        constexpr   int DBG_IO_HSLS_GND_COMM_WE_OFFSET = 19;
        constexpr   int DBG_IO_HSLS_GND_COMM_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_IO_HSLS_GND_COMM = 0x40000;
        constexpr   int DBG_IO_HSLS_GND_COMM_OFFSET = 18;
        constexpr   int DBG_IO_HSLS_GND_COMM_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE DBG_IO_HSLS_HS_LS_WE = 0x20000;
        constexpr   int DBG_IO_HSLS_HS_LS_WE_OFFSET = 17;
        constexpr   int DBG_IO_HSLS_HS_LS_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_IO_HSLS_HS_LS = 0x10000;
        constexpr   int DBG_IO_HSLS_HS_LS_OFFSET = 16;
        constexpr   int DBG_IO_HSLS_HS_LS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_IO_HSLS_LHS_B_WE = 0x8000;
        constexpr   int DBG_IO_HSLS_LHS_B_WE_OFFSET = 15;
        constexpr   int DBG_IO_HSLS_LHS_B_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_IO_HSLS_LHS_B = 0x4000;
        constexpr   int DBG_IO_HSLS_LHS_B_OFFSET = 14;
        constexpr   int DBG_IO_HSLS_LHS_B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_IO_HSLS_LS_B_WE = 0x2000;
        constexpr   int DBG_IO_HSLS_LS_B_WE_OFFSET = 13;
        constexpr   int DBG_IO_HSLS_LS_B_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_IO_HSLS_LS_B = 0x1000;
        constexpr   int DBG_IO_HSLS_LS_B_OFFSET = 12;
        constexpr   int DBG_IO_HSLS_LS_B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_IO_HSLS_HHS_B_WE = 0x800;
        constexpr   int DBG_IO_HSLS_HHS_B_WE_OFFSET = 11;
        constexpr   int DBG_IO_HSLS_HHS_B_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_IO_HSLS_HHS_B = 0x400;
        constexpr   int DBG_IO_HSLS_HHS_B_OFFSET = 10;
        constexpr   int DBG_IO_HSLS_HHS_B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_IO_HSLS_HS_B_WE = 0x200;
        constexpr   int DBG_IO_HSLS_HS_B_WE_OFFSET = 9;
        constexpr   int DBG_IO_HSLS_HS_B_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_IO_HSLS_HS_B = 0x100;
        constexpr   int DBG_IO_HSLS_HS_B_OFFSET = 8;
        constexpr   int DBG_IO_HSLS_HS_B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_IO_HSLS_LHS_A_WE = 0x80;
        constexpr   int DBG_IO_HSLS_LHS_A_WE_OFFSET = 7;
        constexpr   int DBG_IO_HSLS_LHS_A_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_IO_HSLS_LHS_A = 0x40;
        constexpr   int DBG_IO_HSLS_LHS_A_OFFSET = 6;
        constexpr   int DBG_IO_HSLS_LHS_A_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_IO_HSLS_LS_A_WE = 0x20;
        constexpr   int DBG_IO_HSLS_LS_A_WE_OFFSET = 5;
        constexpr   int DBG_IO_HSLS_LS_A_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_IO_HSLS_LS_A = 0x10;
        constexpr   int DBG_IO_HSLS_LS_A_OFFSET = 4;
        constexpr   int DBG_IO_HSLS_LS_A_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_IO_HSLS_HHS_A_WE = 0x8;
        constexpr   int DBG_IO_HSLS_HHS_A_WE_OFFSET = 3;
        constexpr   int DBG_IO_HSLS_HHS_A_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_IO_HSLS_HHS_A = 0x4;
        constexpr   int DBG_IO_HSLS_HHS_A_OFFSET = 2;
        constexpr   int DBG_IO_HSLS_HHS_A_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_IO_HSLS_HS_A_WE = 0x2;
        constexpr   int DBG_IO_HSLS_HS_A_WE_OFFSET = 1;
        constexpr   int DBG_IO_HSLS_HS_A_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_IO_HSLS_HS_A = 0x1;
        constexpr   int DBG_IO_HSLS_HS_A_OFFSET = 0;
        constexpr   int DBG_IO_HSLS_HS_A_RESET = 0x0;
        // Definitions for RELAY_rev0::DBG_IO_HFLF
        constexpr  XDB::REG_ADDR_TYPE DBG_IO_HFLF = 0x7f0;
        constexpr   int  DBG_IO_HFLF_RTLGEN = 0;
        XDB__REG_STRING_TYPE  DBG_IO_HFLF_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE DBG_IO_HFLF_LF_CAL_WE = 0x80000000;
        constexpr   int DBG_IO_HFLF_LF_CAL_WE_OFFSET = 31;
        constexpr   int DBG_IO_HFLF_LF_CAL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_IO_HFLF_LF_CAL = 0x7e000000;
        constexpr   int DBG_IO_HFLF_LF_CAL_OFFSET = 25;
        constexpr   int DBG_IO_HFLF_LF_CAL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_IO_HFLF_HF_CAL_WE = 0x1000000;
        constexpr   int DBG_IO_HFLF_HF_CAL_WE_OFFSET = 24;
        constexpr   int DBG_IO_HFLF_HF_CAL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_IO_HFLF_HF_CAL = 0xfc0000;
        constexpr   int DBG_IO_HFLF_HF_CAL_OFFSET = 18;
        constexpr   int DBG_IO_HFLF_HF_CAL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_IO_HFLF_HFLF_B_WE = 0x20000;
        constexpr   int DBG_IO_HFLF_HFLF_B_WE_OFFSET = 17;
        constexpr   int DBG_IO_HFLF_HFLF_B_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_IO_HFLF_LF_B = 0x1e000;
        constexpr   int DBG_IO_HFLF_LF_B_OFFSET = 13;
        constexpr   int DBG_IO_HFLF_LF_B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_IO_HFLF_HF_B = 0x1e00;
        constexpr   int DBG_IO_HFLF_HF_B_OFFSET = 9;
        constexpr   int DBG_IO_HFLF_HF_B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_IO_HFLF_HFLF_A_WE = 0x100;
        constexpr   int DBG_IO_HFLF_HFLF_A_WE_OFFSET = 8;
        constexpr   int DBG_IO_HFLF_HFLF_A_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_IO_HFLF_LF_A = 0xf0;
        constexpr   int DBG_IO_HFLF_LF_A_OFFSET = 4;
        constexpr   int DBG_IO_HFLF_LF_A_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_IO_HFLF_HF_A = 0xf;
        constexpr   int DBG_IO_HFLF_HF_A_OFFSET = 0;
        constexpr   int DBG_IO_HFLF_HF_A_RESET = 0x0;
        // Definitions for RELAY_rev0::DBG_CAL_HSLS
        constexpr  XDB::REG_ADDR_TYPE DBG_CAL_HSLS = 0x7f4;
        constexpr   XDB::REG_MASK_TYPE DBG_CAL_HSLS_LS_CAL_30A_WE = 0x800000;
        constexpr   int DBG_CAL_HSLS_LS_CAL_30A_WE_OFFSET = 23;
        constexpr   int DBG_CAL_HSLS_LS_CAL_30A_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_CAL_HSLS_LS_CAL_30A = 0x400000;
        constexpr   int DBG_CAL_HSLS_LS_CAL_30A_OFFSET = 22;
        constexpr   int DBG_CAL_HSLS_LS_CAL_30A_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_CAL_HSLS_LS_CAL_5A_WE = 0x200000;
        constexpr   int DBG_CAL_HSLS_LS_CAL_5A_WE_OFFSET = 21;
        constexpr   int DBG_CAL_HSLS_LS_CAL_5A_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_CAL_HSLS_LS_CAL_5A = 0x100000;
        constexpr   int DBG_CAL_HSLS_LS_CAL_5A_OFFSET = 20;
        constexpr   int DBG_CAL_HSLS_LS_CAL_5A_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_CAL_HSLS_LS_CAL_500MA_WE = 0x80000;
        constexpr   int DBG_CAL_HSLS_LS_CAL_500MA_WE_OFFSET = 19;
        constexpr   int DBG_CAL_HSLS_LS_CAL_500MA_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_CAL_HSLS_LS_CAL_500MA = 0x40000;
        constexpr   int DBG_CAL_HSLS_LS_CAL_500MA_OFFSET = 18;
        constexpr   int DBG_CAL_HSLS_LS_CAL_500MA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_CAL_HSLS_LS_CAL_50MA_WE = 0x20000;
        constexpr   int DBG_CAL_HSLS_LS_CAL_50MA_WE_OFFSET = 17;
        constexpr   int DBG_CAL_HSLS_LS_CAL_50MA_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_CAL_HSLS_LS_CAL_50MA = 0x10000;
        constexpr   int DBG_CAL_HSLS_LS_CAL_50MA_OFFSET = 16;
        constexpr   int DBG_CAL_HSLS_LS_CAL_50MA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_CAL_HSLS_HS_CAL_30A_WE = 0x8000;
        constexpr   int DBG_CAL_HSLS_HS_CAL_30A_WE_OFFSET = 15;
        constexpr   int DBG_CAL_HSLS_HS_CAL_30A_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_CAL_HSLS_HS_CAL_30A = 0x4000;
        constexpr   int DBG_CAL_HSLS_HS_CAL_30A_OFFSET = 14;
        constexpr   int DBG_CAL_HSLS_HS_CAL_30A_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_CAL_HSLS_HS_CAL_5A_WE = 0x2000;
        constexpr   int DBG_CAL_HSLS_HS_CAL_5A_WE_OFFSET = 13;
        constexpr   int DBG_CAL_HSLS_HS_CAL_5A_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_CAL_HSLS_HS_CAL_5A = 0x1000;
        constexpr   int DBG_CAL_HSLS_HS_CAL_5A_OFFSET = 12;
        constexpr   int DBG_CAL_HSLS_HS_CAL_5A_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_CAL_HSLS_HS_CAL_500MA_WE = 0x800;
        constexpr   int DBG_CAL_HSLS_HS_CAL_500MA_WE_OFFSET = 11;
        constexpr   int DBG_CAL_HSLS_HS_CAL_500MA_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_CAL_HSLS_HS_CAL_500MA = 0x400;
        constexpr   int DBG_CAL_HSLS_HS_CAL_500MA_OFFSET = 10;
        constexpr   int DBG_CAL_HSLS_HS_CAL_500MA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_CAL_HSLS_HS_CAL_50MA_WE = 0x200;
        constexpr   int DBG_CAL_HSLS_HS_CAL_50MA_WE_OFFSET = 9;
        constexpr   int DBG_CAL_HSLS_HS_CAL_50MA_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_CAL_HSLS_HS_CAL_50MA = 0x100;
        constexpr   int DBG_CAL_HSLS_HS_CAL_50MA_OFFSET = 8;
        constexpr   int DBG_CAL_HSLS_HS_CAL_50MA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_CAL_HSLS_HS_CAL_5MA_WE = 0x80;
        constexpr   int DBG_CAL_HSLS_HS_CAL_5MA_WE_OFFSET = 7;
        constexpr   int DBG_CAL_HSLS_HS_CAL_5MA_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_CAL_HSLS_HS_CAL_5MA = 0x40;
        constexpr   int DBG_CAL_HSLS_HS_CAL_5MA_OFFSET = 6;
        constexpr   int DBG_CAL_HSLS_HS_CAL_5MA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_CAL_HSLS_HS_CAL_500UA_WE = 0x20;
        constexpr   int DBG_CAL_HSLS_HS_CAL_500UA_WE_OFFSET = 5;
        constexpr   int DBG_CAL_HSLS_HS_CAL_500UA_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_CAL_HSLS_HS_CAL_500UA = 0x10;
        constexpr   int DBG_CAL_HSLS_HS_CAL_500UA_OFFSET = 4;
        constexpr   int DBG_CAL_HSLS_HS_CAL_500UA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_CAL_HSLS_HS_CAL_50UA_WE = 0x8;
        constexpr   int DBG_CAL_HSLS_HS_CAL_50UA_WE_OFFSET = 3;
        constexpr   int DBG_CAL_HSLS_HS_CAL_50UA_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_CAL_HSLS_HS_CAL_50UA = 0x4;
        constexpr   int DBG_CAL_HSLS_HS_CAL_50UA_OFFSET = 2;
        constexpr   int DBG_CAL_HSLS_HS_CAL_50UA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_CAL_HSLS_HS_CAL_5UA_WE = 0x2;
        constexpr   int DBG_CAL_HSLS_HS_CAL_5UA_WE_OFFSET = 1;
        constexpr   int DBG_CAL_HSLS_HS_CAL_5UA_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_CAL_HSLS_HS_CAL_5UA = 0x1;
        constexpr   int DBG_CAL_HSLS_HS_CAL_5UA_OFFSET = 0;
        constexpr   int DBG_CAL_HSLS_HS_CAL_5UA_RESET = 0x0;
        // Definitions for RELAY_rev0::DBG_CAL_HFLF
        constexpr  XDB::REG_ADDR_TYPE DBG_CAL_HFLF = 0x7f8;
        constexpr   XDB::REG_MASK_TYPE DBG_CAL_HFLF_GND_CAL_WE = 0x100000;
        constexpr   int DBG_CAL_HFLF_GND_CAL_WE_OFFSET = 20;
        constexpr   int DBG_CAL_HFLF_GND_CAL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_CAL_HFLF_GND_CAL = 0x80000;
        constexpr   int DBG_CAL_HFLF_GND_CAL_OFFSET = 19;
        constexpr   int DBG_CAL_HFLF_GND_CAL_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE DBG_CAL_HFLF_HF_CAL_30A_WE = 0x40000;
        constexpr   int DBG_CAL_HFLF_HF_CAL_30A_WE_OFFSET = 18;
        constexpr   int DBG_CAL_HFLF_HF_CAL_30A_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_CAL_HFLF_HF_CAL_30A = 0x3c000;
        constexpr   int DBG_CAL_HFLF_HF_CAL_30A_OFFSET = 14;
        constexpr   int DBG_CAL_HFLF_HF_CAL_30A_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_CAL_HFLF_HF_CAL_5A_WE = 0x2000;
        constexpr   int DBG_CAL_HFLF_HF_CAL_5A_WE_OFFSET = 13;
        constexpr   int DBG_CAL_HFLF_HF_CAL_5A_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_CAL_HFLF_HF_CAL_5A = 0x1000;
        constexpr   int DBG_CAL_HFLF_HF_CAL_5A_OFFSET = 12;
        constexpr   int DBG_CAL_HFLF_HF_CAL_5A_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_CAL_HFLF_HF_CAL_500MA_WE = 0x800;
        constexpr   int DBG_CAL_HFLF_HF_CAL_500MA_WE_OFFSET = 11;
        constexpr   int DBG_CAL_HFLF_HF_CAL_500MA_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_CAL_HFLF_HF_CAL_500MA = 0x400;
        constexpr   int DBG_CAL_HFLF_HF_CAL_500MA_OFFSET = 10;
        constexpr   int DBG_CAL_HFLF_HF_CAL_500MA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_CAL_HFLF_HF_CAL_50MA_WE = 0x200;
        constexpr   int DBG_CAL_HFLF_HF_CAL_50MA_WE_OFFSET = 9;
        constexpr   int DBG_CAL_HFLF_HF_CAL_50MA_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_CAL_HFLF_HF_CAL_50MA = 0x100;
        constexpr   int DBG_CAL_HFLF_HF_CAL_50MA_OFFSET = 8;
        constexpr   int DBG_CAL_HFLF_HF_CAL_50MA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_CAL_HFLF_HF_CAL_5MA_WE = 0x80;
        constexpr   int DBG_CAL_HFLF_HF_CAL_5MA_WE_OFFSET = 7;
        constexpr   int DBG_CAL_HFLF_HF_CAL_5MA_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_CAL_HFLF_HF_CAL_5MA = 0x40;
        constexpr   int DBG_CAL_HFLF_HF_CAL_5MA_OFFSET = 6;
        constexpr   int DBG_CAL_HFLF_HF_CAL_5MA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_CAL_HFLF_HF_CAL_500UA_WE = 0x20;
        constexpr   int DBG_CAL_HFLF_HF_CAL_500UA_WE_OFFSET = 5;
        constexpr   int DBG_CAL_HFLF_HF_CAL_500UA_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_CAL_HFLF_HF_CAL_500UA = 0x10;
        constexpr   int DBG_CAL_HFLF_HF_CAL_500UA_OFFSET = 4;
        constexpr   int DBG_CAL_HFLF_HF_CAL_500UA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_CAL_HFLF_HF_CAL_50UA_WE = 0x8;
        constexpr   int DBG_CAL_HFLF_HF_CAL_50UA_WE_OFFSET = 3;
        constexpr   int DBG_CAL_HFLF_HF_CAL_50UA_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_CAL_HFLF_HF_CAL_50UA = 0x4;
        constexpr   int DBG_CAL_HFLF_HF_CAL_50UA_OFFSET = 2;
        constexpr   int DBG_CAL_HFLF_HF_CAL_50UA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_CAL_HFLF_HF_CAL_5UA_WE = 0x2;
        constexpr   int DBG_CAL_HFLF_HF_CAL_5UA_WE_OFFSET = 1;
        constexpr   int DBG_CAL_HFLF_HF_CAL_5UA_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_CAL_HFLF_HF_CAL_5UA = 0x1;
        constexpr   int DBG_CAL_HFLF_HF_CAL_5UA_OFFSET = 0;
        constexpr   int DBG_CAL_HFLF_HF_CAL_5UA_RESET = 0x0;
        // Definitions for RELAY_rev0::DBG_RLY_TEST
        constexpr  XDB::REG_ADDR_TYPE DBG_RLY_TEST = 0x7fc;
        constexpr   XDB::REG_MASK_TYPE DBG_RLY_TEST_RD_CAL_TEST_4 = 0x30000000;
        constexpr   int DBG_RLY_TEST_RD_CAL_TEST_4_OFFSET = 28;
        constexpr   int DBG_RLY_TEST_RD_CAL_TEST_4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_RLY_TEST_RD_CAL_TEST_3 = 0xc000000;
        constexpr   int DBG_RLY_TEST_RD_CAL_TEST_3_OFFSET = 26;
        constexpr   int DBG_RLY_TEST_RD_CAL_TEST_3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_RLY_TEST_RD_CAL_TEST_2 = 0x3000000;
        constexpr   int DBG_RLY_TEST_RD_CAL_TEST_2_OFFSET = 24;
        constexpr   int DBG_RLY_TEST_RD_CAL_TEST_2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_RLY_TEST_RD_CAL_TEST_1 = 0xc00000;
        constexpr   int DBG_RLY_TEST_RD_CAL_TEST_1_OFFSET = 22;
        constexpr   int DBG_RLY_TEST_RD_CAL_TEST_1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_RLY_TEST_RD_IO_TEST_11 = 0x300000;
        constexpr   int DBG_RLY_TEST_RD_IO_TEST_11_OFFSET = 20;
        constexpr   int DBG_RLY_TEST_RD_IO_TEST_11_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_RLY_TEST_RD_IO_TEST_10 = 0xc0000;
        constexpr   int DBG_RLY_TEST_RD_IO_TEST_10_OFFSET = 18;
        constexpr   int DBG_RLY_TEST_RD_IO_TEST_10_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_RLY_TEST_RD_IO_TEST_9 = 0x30000;
        constexpr   int DBG_RLY_TEST_RD_IO_TEST_9_OFFSET = 16;
        constexpr   int DBG_RLY_TEST_RD_IO_TEST_9_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_RLY_TEST_RD_IO_TEST_8 = 0xc000;
        constexpr   int DBG_RLY_TEST_RD_IO_TEST_8_OFFSET = 14;
        constexpr   int DBG_RLY_TEST_RD_IO_TEST_8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_RLY_TEST_RD_IO_TEST_7 = 0x3000;
        constexpr   int DBG_RLY_TEST_RD_IO_TEST_7_OFFSET = 12;
        constexpr   int DBG_RLY_TEST_RD_IO_TEST_7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_RLY_TEST_RD_IO_TEST_6 = 0xc00;
        constexpr   int DBG_RLY_TEST_RD_IO_TEST_6_OFFSET = 10;
        constexpr   int DBG_RLY_TEST_RD_IO_TEST_6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_RLY_TEST_RD_IO_TEST_5 = 0x300;
        constexpr   int DBG_RLY_TEST_RD_IO_TEST_5_OFFSET = 8;
        constexpr   int DBG_RLY_TEST_RD_IO_TEST_5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_RLY_TEST_RD_IO_TEST_4 = 0xc0;
        constexpr   int DBG_RLY_TEST_RD_IO_TEST_4_OFFSET = 6;
        constexpr   int DBG_RLY_TEST_RD_IO_TEST_4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_RLY_TEST_RD_IO_TEST_3 = 0x30;
        constexpr   int DBG_RLY_TEST_RD_IO_TEST_3_OFFSET = 4;
        constexpr   int DBG_RLY_TEST_RD_IO_TEST_3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_RLY_TEST_RD_IO_TEST_2 = 0xc;
        constexpr   int DBG_RLY_TEST_RD_IO_TEST_2_OFFSET = 2;
        constexpr   int DBG_RLY_TEST_RD_IO_TEST_2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_RLY_TEST_RD_IO_TEST_1 = 0x3;
        constexpr   int DBG_RLY_TEST_RD_IO_TEST_1_OFFSET = 0;
        constexpr   int DBG_RLY_TEST_RD_IO_TEST_1_RESET = 0x0;
      // End Module RELAY
      // Begin Module MEAS
        // Definitions for MEAS_rev0::DIG_CSR
        constexpr  XDB::REG_ADDR_TYPE DIG_CSR = 0x800;
        XDB__REG_STRING_TYPE  DIG_CSR_EXCLUDE = "'ARM EN'";
        XDB__REG_STRING_TYPE  DIG_CSR_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE DIG_CSR_CLR_SAMPLE_CNT = 0x80000000;
        constexpr   int DIG_CSR_CLR_SAMPLE_CNT_OFFSET = 31;
        constexpr   int DIG_CSR_CLR_SAMPLE_CNT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_CSR_CAL_BYPASS_WE = 0x40000000;
        constexpr   int DIG_CSR_CAL_BYPASS_WE_OFFSET = 30;
        constexpr   int DIG_CSR_CAL_BYPASS_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_CSR_CAL_BYPASS = 0x20000000;
        constexpr   int DIG_CSR_CAL_BYPASS_OFFSET = 29;
        constexpr   int DIG_CSR_CAL_BYPASS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_CSR_ARM_WE = 0x10000000;
        constexpr   int DIG_CSR_ARM_WE_OFFSET = 28;
        constexpr   int DIG_CSR_ARM_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_CSR_ARM = 0x8000000;
        constexpr   int DIG_CSR_ARM_OFFSET = 27;
        constexpr   int DIG_CSR_ARM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_CSR_EN_WE = 0x4000000;
        constexpr   int DIG_CSR_EN_WE_OFFSET = 26;
        constexpr   int DIG_CSR_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_CSR_EN = 0x3000000;
        constexpr   int DIG_CSR_EN_OFFSET = 24;
        constexpr   int DIG_CSR_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_CSR_TR_WE = 0x800000;
        constexpr   int DIG_CSR_TR_WE_OFFSET = 23;
        constexpr   int DIG_CSR_TR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_CSR_TRE = 0x400000;
        constexpr   int DIG_CSR_TRE_OFFSET = 22;
        constexpr   int DIG_CSR_TRE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_CSR_TR = 0x380000;
        constexpr   int DIG_CSR_TR_OFFSET = 19;
        constexpr   int DIG_CSR_TR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_CSR_COUNT_WE = 0x40000;
        constexpr   int DIG_CSR_COUNT_WE_OFFSET = 18;
        constexpr   int DIG_CSR_COUNT_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_CSR_COUNT = 0x3ffff;
        constexpr   int DIG_CSR_COUNT_OFFSET = 0;
        constexpr   int DIG_CSR_COUNT_RESET = 0x1;
        // Definitions for MEAS_rev0::DIG_START
        constexpr  XDB::REG_ADDR_TYPE DIG_START = 0x804;
        XDB__REG_STRING_TYPE  DIG_START_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE DIG_START_DLY = 0x3ffff;
        constexpr   int DIG_START_DLY_OFFSET = 0;
        constexpr   int DIG_START_DLY_RESET = 0x0;
        // Definitions for MEAS_rev0::DIG_STEP
        constexpr  XDB::REG_ADDR_TYPE DIG_STEP = 0x808;
        XDB__REG_STRING_TYPE  DIG_STEP_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE DIG_STEP_STEP_WE = 0x800000;
        constexpr   int DIG_STEP_STEP_WE_OFFSET = 23;
        constexpr   int DIG_STEP_STEP_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_STEP_STEP = 0x400000;
        constexpr   int DIG_STEP_STEP_OFFSET = 22;
        constexpr   int DIG_STEP_STEP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_STEP_DLY_WE = 0x200000;
        constexpr   int DIG_STEP_DLY_WE_OFFSET = 21;
        constexpr   int DIG_STEP_DLY_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_STEP_DLY = 0x1fffff;
        constexpr   int DIG_STEP_DLY_OFFSET = 0;
        constexpr   int DIG_STEP_DLY_RESET = 0x0;
        // Definitions for MEAS_rev0::DIG_AVG
        constexpr  XDB::REG_ADDR_TYPE DIG_AVG = 0x80c;
        XDB__REG_STRING_TYPE  DIG_AVG_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE DIG_AVG_COUNT = 0xfff;
        constexpr   int DIG_AVG_COUNT_OFFSET = 0;
        constexpr   int DIG_AVG_COUNT_RESET = 0x0;
        // Definitions for MEAS_rev0::DIG_MV_DATA
        constexpr  XDB::REG_ADDR_TYPE DIG_MV_DATA = 0x810;
        constexpr   int  DIG_MV_DATA_RTLGEN = 0;
        XDB__REG_STRING_TYPE  DIG_MV_DATA_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE DIG_MV_DATA_OVF_UNF = 0x80000000;
        constexpr   int DIG_MV_DATA_OVF_UNF_OFFSET = 31;
        constexpr   int DIG_MV_DATA_OVF_UNF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_MV_DATA_SMP_OVF_UNF = 0x40000000;
        constexpr   int DIG_MV_DATA_SMP_OVF_UNF_OFFSET = 30;
        constexpr   int DIG_MV_DATA_SMP_OVF_UNF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_MV_DATA_DATA = 0x3fffffff;
        constexpr   int DIG_MV_DATA_DATA_OFFSET = 0;
        constexpr   int DIG_MV_DATA_DATA_RESET = 0x0;
        XDB__REG_STRING_TYPE DIG_MV_DATA_DATA_MODE = "2s-Comp";
        XDB__REG_STRING_TYPE DIG_MV_DATA_DATA_RANGE[] = {"M100MV", "M1V", "M2P5V", "M5V", "M10V", "M25V", "M60V", 0};
        constexpr   double DIG_MV_DATA_DATA_LSB = 3.8147e-6;
        constexpr   double DIG_MV_DATA_DATA_LSB_arr[] = {3.8147e-6, 38.1470e-6, 96.9428e-6, 195.6255e-6, 381.4697e-6, 969.4275e-6, 2.2980e-3};
        // Definitions for MEAS_rev0::DIG_MI_DATA
        constexpr  XDB::REG_ADDR_TYPE DIG_MI_DATA = 0x814;
        constexpr   int  DIG_MI_DATA_RTLGEN = 0;
        XDB__REG_STRING_TYPE  DIG_MI_DATA_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE DIG_MI_DATA_OVF_UNF = 0x80000000;
        constexpr   int DIG_MI_DATA_OVF_UNF_OFFSET = 31;
        constexpr   int DIG_MI_DATA_OVF_UNF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_MI_DATA_SMP_OVF_UNF = 0x40000000;
        constexpr   int DIG_MI_DATA_SMP_OVF_UNF_OFFSET = 30;
        constexpr   int DIG_MI_DATA_SMP_OVF_UNF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIG_MI_DATA_DATA = 0x3fffffff;
        constexpr   int DIG_MI_DATA_DATA_OFFSET = 0;
        constexpr   int DIG_MI_DATA_DATA_RESET = 0x0;
        XDB__REG_STRING_TYPE DIG_MI_DATA_DATA_MODE = "2s-Comp";
        XDB__REG_STRING_TYPE DIG_MI_DATA_DATA_RANGE[] = {"M5UA", "M50UA", "M500UA", "M5MA", "M50MA", "M500MA", "M5A", "M30A", 0};
        constexpr   double DIG_MI_DATA_DATA_LSB = 188.9422e-12;
        constexpr   double DIG_MI_DATA_DATA_LSB_arr[] = {188.9422e-12, 1.8894e-9, 18.8961e-9, 189.1293e-9, 1.9083e-6, 19.0831e-6, 190.8314e-6, 1.1427e-3};
        // Definitions for MEAS_rev0::SAMPLE_CNT
        constexpr  XDB::REG_ADDR_TYPE SAMPLE_CNT = 0x818;
        constexpr   int  SAMPLE_CNT_RTLGEN = 0;
        XDB__REG_STRING_TYPE  SAMPLE_CNT_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE SAMPLE_CNT_DIG_TR_ERR = 0xc0000000;
        constexpr   int SAMPLE_CNT_DIG_TR_ERR_OFFSET = 30;
        constexpr   XDB::REG_MASK_TYPE SAMPLE_CNT_VAL = 0x7ffff;
        constexpr   int SAMPLE_CNT_VAL_OFFSET = 0;
        constexpr   int SAMPLE_CNT_VAL_RESET = 0x0;
        // Definitions for MEAS_rev0::COEFF_CAL
        constexpr  XDB::REG_ADDR_TYPE COEFF_CAL = 0x81c;
        constexpr   int  COEFF_CAL_RTLGEN = 0;
        XDB__REG_STRING_TYPE  COEFF_CAL_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE COEFF_CAL_CALDAT = 0xffff;
        constexpr   int COEFF_CAL_CALDAT_OFFSET = 0;
        XDB__REG_STRING_TYPE COEFF_CAL_CALDAT_MODE = "2s-Comp";
        XDB__REG_STRING_TYPE COEFF_CAL_CALDAT_RANGE[] = {"M100MV", "M1V", "M2P5V", "M5V", "M10V", "M25V", "M60V", "M5UA", "M50UA", "M500UA", "M5MA", "M50MA", "M500MA", "M5A", "M30A", 0};
        constexpr   double COEFF_CAL_CALDAT_LSB = 3.8147e-6;
        constexpr   double COEFF_CAL_CALDAT_LSB_arr[] = {3.8147e-6, 38.1470e-6, 96.9428e-6, 195.6255e-6, 381.4697e-6, 969.4275e-6, 2.2980e-3, 188.9422e-12, 1.8894e-9, 18.8961e-9, 189.1293e-9, 1.9083e-6, 19.0831e-6, 190.8314e-6, 1.1427e-3};
        // Definitions for MEAS_rev0::COEFF_CAL_P
        constexpr  XDB::REG_ADDR_TYPE COEFF_CAL_P = 0x820;
        XDB__REG_STRING_TYPE  COEFF_CAL_P_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE COEFF_CAL_P_PTR = 0x1ff;
        constexpr   int COEFF_CAL_P_PTR_OFFSET = 0;
        constexpr   int COEFF_CAL_P_PTR_RESET = 0x0;
        // Definitions for MEAS_rev0::DIG_ID
        constexpr  XDB::REG_ADDR_TYPE DIG_ID = 0x824;
        XDB__REG_STRING_TYPE  DIG_ID_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE DIG_ID_ID = 0xfffff;
        constexpr   int DIG_ID_ID_OFFSET = 0;
        constexpr   int DIG_ID_ID_RESET = 0x0;
        // Definitions for MEAS_rev0::TM_CMPH
        constexpr  XDB::REG_ADDR_TYPE TM_CMPH = 0x828;
        XDB__REG_STRING_TYPE  TM_CMPH_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE TM_CMPH_MVMI_WE = 0x40000;
        constexpr   int TM_CMPH_MVMI_WE_OFFSET = 18;
        constexpr   XDB::REG_MASK_TYPE TM_CMPH_MVMI = 0x20000;
        constexpr   int TM_CMPH_MVMI_OFFSET = 17;
        constexpr   int TM_CMPH_MVMI_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TM_CMPH_VAL_WE = 0x10000;
        constexpr   int TM_CMPH_VAL_WE_OFFSET = 16;
        constexpr   XDB::REG_MASK_TYPE TM_CMPH_VAL = 0xffff;
        constexpr   int TM_CMPH_VAL_OFFSET = 0;
        constexpr   int TM_CMPH_VAL_RESET = 0x0;
        XDB__REG_STRING_TYPE TM_CMPH_VAL_MODE = "2s-comp";
        // Definitions for MEAS_rev0::TM_CMPL
        constexpr  XDB::REG_ADDR_TYPE TM_CMPL = 0x82c;
        XDB__REG_STRING_TYPE  TM_CMPL_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE TM_CMPL_MVMI_WE = 0x40000;
        constexpr   int TM_CMPL_MVMI_WE_OFFSET = 18;
        constexpr   XDB::REG_MASK_TYPE TM_CMPL_MVMI = 0x20000;
        constexpr   int TM_CMPL_MVMI_OFFSET = 17;
        constexpr   int TM_CMPL_MVMI_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TM_CMPL_VAL_WE = 0x10000;
        constexpr   int TM_CMPL_VAL_WE_OFFSET = 16;
        constexpr   XDB::REG_MASK_TYPE TM_CMPL_VAL = 0xffff;
        constexpr   int TM_CMPL_VAL_OFFSET = 0;
        constexpr   int TM_CMPL_VAL_RESET = 0x0;
        XDB__REG_STRING_TYPE TM_CMPL_VAL_MODE = "2s-comp";
        // Definitions for MEAS_rev0::ACT_SETTLE
        constexpr  XDB::REG_ADDR_TYPE ACT_SETTLE = 0x830;
        XDB__REG_STRING_TYPE  ACT_SETTLE_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE ACT_SETTLE_TIMEOUT = 0x80000000;
        constexpr   int ACT_SETTLE_TIMEOUT_OFFSET = 31;
        constexpr   int ACT_SETTLE_TIMEOUT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ACT_SETTLE_VAL = 0x3fff;
        constexpr   int ACT_SETTLE_VAL_OFFSET = 0;
        constexpr   int ACT_SETTLE_VAL_RESET = 0x14;
        // Definitions for MEAS_rev0::SETTLE_CTL
        constexpr  XDB::REG_ADDR_TYPE SETTLE_CTL = 0x834;
        constexpr   int  SETTLE_CTL_RTLGEN = 0;
        XDB__REG_STRING_TYPE  SETTLE_CTL_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE SETTLE_CTL_CAPTURE_EN_WE = 0x80000000;
        constexpr   int SETTLE_CTL_CAPTURE_EN_WE_OFFSET = 31;
        constexpr   int SETTLE_CTL_CAPTURE_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SETTLE_CTL_CAPTURE_EN = 0x40000000;
        constexpr   int SETTLE_CTL_CAPTURE_EN_OFFSET = 30;
        constexpr   int SETTLE_CTL_CAPTURE_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SETTLE_CTL_RANGE_ERR = 0x2000;
        constexpr   int SETTLE_CTL_RANGE_ERR_OFFSET = 13;
        constexpr   int SETTLE_CTL_RANGE_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SETTLE_CTL_NWPS = 0x1ffe;
        constexpr   int SETTLE_CTL_NWPS_OFFSET = 1;
        constexpr   int SETTLE_CTL_NWPS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SETTLE_CTL_CAPTURE_COMPLETE = 0x1;
        constexpr   int SETTLE_CTL_CAPTURE_COMPLETE_OFFSET = 0;
        constexpr   int SETTLE_CTL_CAPTURE_COMPLETE_RESET = 0x0;
        // Definitions for MEAS_rev0::DBG_SETTLE
        constexpr  XDB::REG_ADDR_TYPE DBG_SETTLE = 0x8f0;
        XDB__REG_STRING_TYPE  DBG_SETTLE_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE DBG_SETTLE_VAL = 0xffffffff;
        constexpr   int DBG_SETTLE_VAL_OFFSET = 0;
        constexpr   int DBG_SETTLE_VAL_RESET = 0x0;
        // Definitions for MEAS_rev0::DBG_SETTLE_PREV
        constexpr  XDB::REG_ADDR_TYPE DBG_SETTLE_PREV = 0x8f4;
        XDB__REG_STRING_TYPE  DBG_SETTLE_PREV_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE DBG_SETTLE_PREV_VAL = 0xffffffff;
        constexpr   int DBG_SETTLE_PREV_VAL_OFFSET = 0;
        constexpr   int DBG_SETTLE_PREV_VAL_RESET = 0x0;
      // End Module MEAS
      // Begin Module DDR
        // Definitions for DDR_rev0::DDR_BIST_CSR
        constexpr  XDB::REG_ADDR_TYPE DDR_BIST_CSR = 0x900;
        constexpr   int  DDR_BIST_CSR_RTLGEN = 0;
        constexpr   XDB::REG_MASK_TYPE DDR_BIST_CSR_EDAT_PTR_WE = 0x200;
        constexpr   int DDR_BIST_CSR_EDAT_PTR_WE_OFFSET = 9;
        constexpr   XDB::REG_MASK_TYPE DDR_BIST_CSR_EDAT_PTR = 0x180;
        constexpr   int DDR_BIST_CSR_EDAT_PTR_OFFSET = 7;
        constexpr   int DDR_BIST_CSR_EDAT_PTR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DDR_BIST_CSR_ERR = 0x10;
        constexpr   int DDR_BIST_CSR_ERR_OFFSET = 4;
        constexpr   int DDR_BIST_CSR_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DDR_BIST_CSR_DAT_SEL_WE = 0x8;
        constexpr   int DDR_BIST_CSR_DAT_SEL_WE_OFFSET = 3;
        constexpr   int DDR_BIST_CSR_DAT_SEL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DDR_BIST_CSR_DAT_SEL = 0x6;
        constexpr   int DDR_BIST_CSR_DAT_SEL_OFFSET = 1;
        constexpr   int DDR_BIST_CSR_DAT_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DDR_BIST_CSR_START = 0x1;
        constexpr   int DDR_BIST_CSR_START_OFFSET = 0;
        constexpr   int DDR_BIST_CSR_START_RESET = 0x1;
        // Definitions for DDR_rev0::DDR_BIST_DPTH
        constexpr  XDB::REG_ADDR_TYPE DDR_BIST_DPTH = 0x904;
        constexpr   int  DDR_BIST_DPTH_RTLGEN = 0;
        constexpr   XDB::REG_MASK_TYPE DDR_BIST_DPTH_DEPTH = 0xfffffff;
        constexpr   int DDR_BIST_DPTH_DEPTH_OFFSET = 0;
        constexpr   int DDR_BIST_DPTH_DEPTH_RESET = 0x7fffff8;
        // Definitions for DDR_rev0::DDR_BIST_EADR
        constexpr  XDB::REG_ADDR_TYPE DDR_BIST_EADR = 0x908;
        constexpr   int  DDR_BIST_EADR_RTLGEN = 0;
        constexpr   XDB::REG_MASK_TYPE DDR_BIST_EADR_ADDR = 0xfffffff;
        constexpr   int DDR_BIST_EADR_ADDR_OFFSET = 0;
        constexpr   int DDR_BIST_EADR_ADDR_RESET = 0x0;
        // Definitions for DDR_rev0::DDR_BIST_EDAT
        constexpr  XDB::REG_ADDR_TYPE DDR_BIST_EDAT = 0x90c;
        constexpr   int  DDR_BIST_EDAT_RTLGEN = 0;
        constexpr   XDB::REG_MASK_TYPE DDR_BIST_EDAT_BITS = 0xffffffff;
        constexpr   int DDR_BIST_EDAT_BITS_OFFSET = 0;
        constexpr   int DDR_BIST_EDAT_BITS_RESET = 0x0;
        // Definitions for DDR_rev0::RDSIZE
        constexpr  XDB::REG_ADDR_TYPE RDSIZE = 0x910;
        constexpr   XDB::REG_MASK_TYPE RDSIZE_ENABLE_WE = 0x80000000;
        constexpr   int RDSIZE_ENABLE_WE_OFFSET = 31;
        constexpr   XDB::REG_MASK_TYPE RDSIZE_ENABLE = 0x40000000;
        constexpr   int RDSIZE_ENABLE_OFFSET = 30;
        constexpr   int RDSIZE_ENABLE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RDSIZE_VAL_WE = 0x20000000;
        constexpr   int RDSIZE_VAL_WE_OFFSET = 29;
        constexpr   XDB::REG_MASK_TYPE RDSIZE_VAL = 0x1fffffff;
        constexpr   int RDSIZE_VAL_OFFSET = 0;
        constexpr   int RDSIZE_VAL_RESET = 0x0;
        // Definitions for DDR_rev0::DDRDAT
        constexpr  XDB::REG_ADDR_TYPE DDRDAT = 0x914;
        constexpr   int  DDRDAT_RTLGEN = 0;
        constexpr   XDB::REG_MASK_TYPE DDRDAT_VAL = 0xffffffff;
        constexpr   int DDRDAT_VAL_OFFSET = 0;
        constexpr   int DDRDAT_VAL_RESET = 0x0;
        // Definitions for DDR_rev0::DDRDAT_P
        constexpr  XDB::REG_ADDR_TYPE DDRDAT_P = 0x918;
        constexpr   int  DDRDAT_P_RTLGEN = 0;
        constexpr   XDB::REG_MASK_TYPE DDRDAT_P_ADR = 0x1ffffff;
        constexpr   int DDRDAT_P_ADR_OFFSET = 0;
        constexpr   int DDRDAT_P_ADR_RESET = 0x0;
        // Definitions for DDR_rev0::DDR_CH_OFFSET
        constexpr  XDB::REG_ADDR_TYPE DDR_CH_OFFSET = 0x91c;
        constexpr   XDB::REG_MASK_TYPE DDR_CH_OFFSET_OFFSET = 0x1ffffff;
        constexpr   int DDR_CH_OFFSET_OFFSET_OFFSET = 0;
        constexpr   int DDR_CH_OFFSET_OFFSET_RESET = 0x1b8000;
        // Definitions for DDR_rev0::DDR_CH_P
        constexpr  XDB::REG_ADDR_TYPE DDR_CH_P = 0x920;
        XDB__REG_STRING_TYPE  DDR_CH_P_RESOURCES = "0,2..3";
        constexpr   XDB::REG_MASK_TYPE DDR_CH_P_ADR = 0x1ffffff;
        constexpr   int DDR_CH_P_ADR_OFFSET = 0;
        constexpr   int DDR_CH_P_ADR_RESET = 0x0;
      // End Module DDR
      // Begin Module XADC
        // Definitions for XADC_rev0::XADC_CSR
        constexpr  XDB::REG_ADDR_TYPE XADC_CSR = 0xb00;
        constexpr   XDB::REG_MASK_TYPE XADC_CSR_AVG_WE = 0x4;
        constexpr   int XADC_CSR_AVG_WE_OFFSET = 2;
        constexpr   int XADC_CSR_AVG_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XADC_CSR_AVG = 0x3;
        constexpr   int XADC_CSR_AVG_OFFSET = 0;
        constexpr   int XADC_CSR_AVG_RESET = 0x3;
        // Definitions for XADC_rev0::XADC_READ
        constexpr  XDB::REG_ADDR_TYPE XADC_READ = 0xb04;
        constexpr   XDB::REG_MASK_TYPE XADC_READ_VAL = 0xfff;
        constexpr   int XADC_READ_VAL_OFFSET = 0;
        constexpr   int XADC_READ_VAL_RESET = 0x0;
        XDB__REG_STRING_TYPE XADC_READ_VAL_MODE = "Straight";
        XDB__REG_STRING_TYPE XADC_READ_VAL_RANGE[] = {"VICDEGC", 0};
        constexpr   double XADC_READ_VAL_LSB = 123e-3;
        // Definitions for XADC_rev0::XADC_READ_P
        constexpr  XDB::REG_ADDR_TYPE XADC_READ_P = 0xb08;
        constexpr   XDB::REG_MASK_TYPE XADC_READ_P_PTR = 0x3f;
        constexpr   int XADC_READ_P_PTR_OFFSET = 0;
        constexpr   int XADC_READ_P_PTR_RESET = 0x0;
      // End Module XADC
      // Begin Module LBILA
        // Definitions for LBILA_rev0::ILA_CSR
        constexpr  XDB::REG_ADDR_TYPE ILA_CSR = 0x1f00;
        constexpr   XDB::REG_MASK_TYPE ILA_CSR_MXB = 0x1f000000;
        constexpr   int ILA_CSR_MXB_OFFSET = 24;
        constexpr   XDB::REG_MASK_TYPE ILA_CSR_MXP = 0xf00000;
        constexpr   int ILA_CSR_MXP_OFFSET = 20;
        constexpr   XDB::REG_MASK_TYPE ILA_CSR_LEN_WE = 0x20000;
        constexpr   int ILA_CSR_LEN_WE_OFFSET = 17;
        constexpr   int ILA_CSR_LEN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ILA_CSR_LEN = 0x1fff0;
        constexpr   int ILA_CSR_LEN_OFFSET = 4;
        constexpr   int ILA_CSR_LEN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ILA_CSR_DONE = 0x8;
        constexpr   int ILA_CSR_DONE_OFFSET = 3;
        constexpr   int ILA_CSR_DONE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ILA_CSR_TRGD = 0x4;
        constexpr   int ILA_CSR_TRGD_OFFSET = 2;
        constexpr   int ILA_CSR_TRGD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ILA_CSR_ARM_WE = 0x2;
        constexpr   int ILA_CSR_ARM_WE_OFFSET = 1;
        constexpr   int ILA_CSR_ARM_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ILA_CSR_ARM = 0x1;
        constexpr   int ILA_CSR_ARM_OFFSET = 0;
        constexpr   int ILA_CSR_ARM_RESET = 0x0;
        // Definitions for LBILA_rev0::ILA_DAT_P
        constexpr  XDB::REG_ADDR_TYPE ILA_DAT_P = 0x1f04;
        constexpr   XDB::REG_MASK_TYPE ILA_DAT_P_BLOCK_WE = 0x80000;
        constexpr   int ILA_DAT_P_BLOCK_WE_OFFSET = 19;
        constexpr   XDB::REG_MASK_TYPE ILA_DAT_P_BLOCK = 0x7c000;
        constexpr   int ILA_DAT_P_BLOCK_OFFSET = 14;
        constexpr   int ILA_DAT_P_BLOCK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ILA_DAT_P_PTR_WE = 0x2000;
        constexpr   int ILA_DAT_P_PTR_WE_OFFSET = 13;
        constexpr   XDB::REG_MASK_TYPE ILA_DAT_P_PTR = 0x1fff;
        constexpr   int ILA_DAT_P_PTR_OFFSET = 0;
        constexpr   int ILA_DAT_P_PTR_RESET = 0x0;
        // Definitions for LBILA_rev0::ILA_DAT
        constexpr  XDB::REG_ADDR_TYPE ILA_DAT = 0x1f08;
        constexpr   XDB::REG_MASK_TYPE ILA_DAT_DAT = 0xffffffff;
        constexpr   int ILA_DAT_DAT_OFFSET = 0;
        constexpr   int ILA_DAT_DAT_RESET = 0x0;
        // Definitions for LBILA_rev0::ILA_TRG_LOC
        constexpr  XDB::REG_ADDR_TYPE ILA_TRG_LOC = 0x1f0c;
        constexpr   XDB::REG_MASK_TYPE ILA_TRG_LOC_ADR = 0x1fff;
        constexpr   int ILA_TRG_LOC_ADR_OFFSET = 0;
        constexpr   int ILA_TRG_LOC_ADR_RESET = 0x0;
        // Definitions for LBILA_rev0::ILA_TRG_VAL
        constexpr  XDB::REG_ADDR_TYPE ILA_TRG_VAL = 0x1f10;
        constexpr   XDB::REG_MASK_TYPE ILA_TRG_VAL_DAT = 0xffffffff;
        constexpr   int ILA_TRG_VAL_DAT_OFFSET = 0;
        constexpr   int ILA_TRG_VAL_DAT_RESET = 0x0;
        // Definitions for LBILA_rev0::ILA_TRG_MSK
        constexpr  XDB::REG_ADDR_TYPE ILA_TRG_MSK = 0x1f14;
        constexpr   XDB::REG_MASK_TYPE ILA_TRG_MSK_DAT = 0xffffffff;
        constexpr   int ILA_TRG_MSK_DAT_OFFSET = 0;
        constexpr   int ILA_TRG_MSK_DAT_RESET = 0x0;
        // Definitions for LBILA_rev0::ILA_TRG_HO
        constexpr  XDB::REG_ADDR_TYPE ILA_TRG_HO = 0x1f18;
        constexpr   XDB::REG_MASK_TYPE ILA_TRG_HO_MATCHNUM = 0xffff0000;
        constexpr   int ILA_TRG_HO_MATCHNUM_OFFSET = 16;
        constexpr   int ILA_TRG_HO_MATCHNUM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ILA_TRG_HO_DAT = 0xffff;
        constexpr   int ILA_TRG_HO_DAT_OFFSET = 0;
        constexpr   int ILA_TRG_HO_DAT_RESET = 0x0;
        // End Module LBILA
#ifdef INSTALL_REGTABLE
        void installRegTable(XDB::RegisterTable *tbl) {
            XDB::RegisterTable &myRegs = tbl->addLevel("HCVI");
            // Module CPI_SegRemote_Page31
            myRegs.add(new XDB::RegisterInfo("ITRG_CSR", ITRG_CSR, 0, 0xe7ffffff),
                       new XDB::MemHydrant(8,ITRG_CSR_P,ITRG_CSR_P_NUM),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(ITRG_CSR_ERRB), static_cast<unsigned int>(ITRG_CSR_ERRB),
                           "RC", static_cast<unsigned int>(ITRG_CSR_ERRA), static_cast<unsigned int>(ITRG_CSR_ERRA),
                           "RC", static_cast<unsigned int>(ITRG_CSR_DLYIP), static_cast<unsigned int>(ITRG_CSR_DLYIP),
                           "WE", static_cast<unsigned int>(ITRG_CSR_CTR_WE), static_cast<unsigned int>(0x3e00000),
                           "WE", static_cast<unsigned int>(ITRG_CSR_DLY_WE), static_cast<unsigned int>(ITRG_CSR_DLY), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("ITRG_CSR_P", ITRG_CSR_P, 0, 0x77),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(ITRG_CSR_P_ENEVA_WE), static_cast<unsigned int>(ITRG_CSR_P_ENEVA),
                           "WE", static_cast<unsigned int>(ITRG_CSR_P_NUM_WE), static_cast<unsigned int>(ITRG_CSR_P_NUM), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SBSLV_REV", SBSLV_REV, 0, 0x0));
            // Module GLOBAL
            myRegs.add(new XDB::RegisterInfo("BRD_CSR", BRD_CSR, 0, 0x30000ecb),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(BRD_CSR_IE_WE), static_cast<unsigned int>(BRD_CSR_IE),
                           "RC", static_cast<unsigned int>(BRD_CSR_CH_TO), static_cast<unsigned int>(BRD_CSR_CH_TO),
                           "RC", static_cast<unsigned int>(BRD_CSR_LB_PRESENT_ERR), static_cast<unsigned int>(BRD_CSR_LB_PRESENT_ERR),
                           "RC", static_cast<unsigned int>(BRD_CSR_CABLE_ERR2), static_cast<unsigned int>(BRD_CSR_CABLE_ERR2),
                           "RC", static_cast<unsigned int>(BRD_CSR_CABLE_ERR1), static_cast<unsigned int>(BRD_CSR_CABLE_ERR1),
                           "RC", static_cast<unsigned int>(BRD_CSR_PS_IRQ_ERR), static_cast<unsigned int>(BRD_CSR_PS_IRQ_ERR),
                           "WE", static_cast<unsigned int>(BRD_CSR_PER_SAMPLE_WE), static_cast<unsigned int>(BRD_CSR_PER_SAMPLE), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DBG_ANY_REG", DBG_ANY_REG, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DBG_INFO_CHK", DBG_INFO_CHK, 0, 0xff000000),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(DBG_INFO_CHK_SRC_SEL_WE), static_cast<unsigned int>(DBG_INFO_CHK_SRC_SEL), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DBG_TEST_REG", DBG_TEST_REG, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("STATUS", STATUS, 0, 0x0));
            // Module FC
            myRegs.add(new XDB::RegisterInfo("CH_CDAC", CH_CDAC, "0,2..3", 0xbfff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(CH_CDAC_R1), static_cast<unsigned int>(CH_CDAC_R1), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("CH_CSR1", CH_CSR1, "0,2..3", 0x7c1f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(CH_CSR1_CLT_WE), static_cast<unsigned int>(CH_CSR1_CLT),
                           "W", static_cast<unsigned int>(CH_CSR1_CH_RST), static_cast<unsigned int>(CH_CSR1_CH_RST), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("CH_CSR2", CH_CSR2, "0,2..3", 0xfccf),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(CH_CSR2_DM_WE), static_cast<unsigned int>(CH_CSR2_DM),
                           "WE", static_cast<unsigned int>(CH_CSR2_PULSE_MODE_WE), static_cast<unsigned int>(CH_CSR2_PULSE_MODE),
                           "WE", static_cast<unsigned int>(CH_CSR2_DRIVE_L_WE), static_cast<unsigned int>(CH_CSR2_DRIVE_L),
                           "WE", static_cast<unsigned int>(CH_CSR2_R1_WE), static_cast<unsigned int>(CH_CSR2_R1),
                           "WE", static_cast<unsigned int>(CH_CSR2_LLS_WE), static_cast<unsigned int>(CH_CSR2_LLS),
                           "WE", static_cast<unsigned int>(CH_CSR2_HS_RLY_WE), static_cast<unsigned int>(CH_CSR2_HS_RLY), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("CH_FDAC", CH_FDAC, "0,2..3", 0xffff));
            myRegs.add(new XDB::RegisterInfo("CH_FDAC_IMM", CH_FDAC_IMM, "0,2..3", 0xffff));
            myRegs.add(new XDB::RegisterInfo("CH_FMODE", CH_FMODE, "0,2..3", 0xbfff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(CH_FMODE_LD), static_cast<unsigned int>(CH_FMODE_LD),
                           "WE", static_cast<unsigned int>(CH_FMODE_AC_WE), static_cast<unsigned int>(CH_FMODE_AC),
                           "WE", static_cast<unsigned int>(CH_FMODE_I_RANGE_WE), static_cast<unsigned int>(CH_FMODE_I_RANGE),
                           "WE", static_cast<unsigned int>(CH_FMODE_BW_MUX_WE), static_cast<unsigned int>(CH_FMODE_BW_MUX),
                           "WE", static_cast<unsigned int>(CH_FMODE_F_RANGE_WE), static_cast<unsigned int>(CH_FMODE_F_RANGE), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("CH_GATE_OFF", CH_GATE_OFF, "0,2..3", 0xe073),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(CH_GATE_OFF_G_OFF_MODE_WE), static_cast<unsigned int>(CH_GATE_OFF_G_OFF_MODE),
                           "WE", static_cast<unsigned int>(CH_GATE_OFF_MEAS_TYPE_SEL_WE), static_cast<unsigned int>(CH_GATE_OFF_MEAS_TYPE_SEL),
                           "WE", static_cast<unsigned int>(CH_GATE_OFF_IS_WE), static_cast<unsigned int>(CH_GATE_OFF_IS), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("CH_GDAC", CH_GDAC, "0,2..3", 0xffff));
            myRegs.add(new XDB::RegisterInfo("CH_MDLY", CH_MDLY, "0,2..3", 0x7fff));
            myRegs.add(new XDB::RegisterInfo("CH_MISC", CH_MISC, "0,2..3", 0x0));
            myRegs.add(new XDB::RegisterInfo("CH_MMODE", CH_MMODE, "0,2..3", 0x7ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(CH_MMODE_MEAS_MODE_WE), static_cast<unsigned int>(CH_MMODE_MEAS_MODE),
                           "WE", static_cast<unsigned int>(CH_MMODE_MEAS_GAIN_WE), static_cast<unsigned int>(CH_MMODE_MEAS_GAIN),
                           "WE", static_cast<unsigned int>(CH_MMODE_MEAS_RAIL_WE), static_cast<unsigned int>(CH_MMODE_MEAS_RAIL),
                           "WE", static_cast<unsigned int>(CH_MMODE_MV_GND_WE), static_cast<unsigned int>(CH_MMODE_MV_GND), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("CH_MONITOR", CH_MONITOR, "0,2..3", 0x600),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(CH_MONITOR_I_CLMP_TEST_WE), static_cast<unsigned int>(CH_MONITOR_I_CLMP_TEST),
                           "W", static_cast<unsigned int>(CH_MONITOR_I_CLMP_TEST), static_cast<unsigned int>(CH_MONITOR_I_CLMP_TEST), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("CH_MSMPL", CH_MSMPL, "0,2..3", 0x7fff));
            myRegs.add(new XDB::RegisterInfo("CH_MSMPL_CNT", CH_MSMPL_CNT, "0,2..3", 0x0));
            myRegs.add(new XDB::RegisterInfo("CH_REV", CH_REV, "0,2..3", 0x0));
            myRegs.add(new XDB::RegisterInfo("CH_TDAC_DATA", CH_TDAC_DATA, "0,2..3", 0xffff));
            myRegs.add(new XDB::RegisterInfo("CH_THR_CTRL", CH_THR_CTRL, "0,2..3", 0x7fff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(CH_THR_CTRL_CLR), static_cast<unsigned int>(CH_THR_CTRL_CLR),
                           "W", static_cast<unsigned int>(CH_THR_CTRL_LDAC), static_cast<unsigned int>(CH_THR_CTRL_LDAC),
                           "WE", static_cast<unsigned int>(CH_THR_CTRL_DAC_REG_WE), static_cast<unsigned int>(CH_THR_CTRL_DAC_REG),
                           "WE", static_cast<unsigned int>(CH_THR_CTRL_DAC_ADR_WE), static_cast<unsigned int>(CH_THR_CTRL_DAC_ADR),
                           "WE", static_cast<unsigned int>(CH_THR_CTRL_MUX_WE), static_cast<unsigned int>(CH_THR_CTRL_MUX), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DBG_CH_FIFO", DBG_CH_FIFO, "0,2..3", 0xffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DBG_CH_FIFO_DATA), static_cast<unsigned int>(DBG_CH_FIFO_DATA), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DBG_CH_TEST_REG", DBG_CH_TEST_REG, "0,2..3", 0xffff));
            myRegs.add(new XDB::RegisterInfo("DBG_ICL_MAX_SNK", DBG_ICL_MAX_SNK, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DBG_ICL_MAX_SRC", DBG_ICL_MAX_SRC, 0, 0x0));
            // Module AWG
            myRegs.add(new XDB::RegisterInfo("AWG_AMPL", AWG_AMPL, "0,2..3", 0xffff));
            myRegs.add(new XDB::RegisterInfo("AWG_CSR", AWG_CSR, "0,2..3", 0x6ffff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(AWG_CSR_TR_ERR), static_cast<unsigned int>(AWG_CSR_TR_ERR),
                           "WE", static_cast<unsigned int>(AWG_CSR_NUM_LOOPS_EN_WE), static_cast<unsigned int>(AWG_CSR_NUM_LOOPS_EN),
                           "WE", static_cast<unsigned int>(AWG_CSR_TR_WE), static_cast<unsigned int>(AWG_CSR_TR),
                           "WE", static_cast<unsigned int>(AWG_CSR_TYPE_WE), static_cast<unsigned int>(AWG_CSR_TYPE),
                           "WE", static_cast<unsigned int>(AWG_CSR_TR_SRC_WE), static_cast<unsigned int>(AWG_CSR_TR_SRC),
                           "WE", static_cast<unsigned int>(AWG_CSR_ARM_WE), static_cast<unsigned int>(AWG_CSR_ARM),
                           "WE", static_cast<unsigned int>(AWG_CSR_RUN_WE), static_cast<unsigned int>(AWG_CSR_RUN), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("AWG_END", AWG_END, "0,2..3", 0xffff));
            myRegs.add(new XDB::RegisterInfo("AWG_NUM_LOOPS", AWG_NUM_LOOPS, "0,2..3", 0xfffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(AWG_NUM_LOOPS_LOOPS_WE), static_cast<unsigned int>(AWG_NUM_LOOPS_LOOPS), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("AWG_NUM_POINTS", AWG_NUM_POINTS, "0,2..3", 0x3ffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(AWG_NUM_POINTS_POINTS_WE), static_cast<unsigned int>(AWG_NUM_POINTS_POINTS), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("AWG_RAMDAT", AWG_RAMDAT, "0,2..3", 0xffff),
                       new XDB::MemHydrant(65536,AWG_RAMDAT_P,AWG_RAMDAT_P_ADR));
            myRegs.add(new XDB::RegisterInfo("AWG_RAMDAT_P", AWG_RAMDAT_P, "0,2..3", 0xffff));
            myRegs.add(new XDB::RegisterInfo("AWG_START", AWG_START, "0,2..3", 0xffff));
            myRegs.add(new XDB::RegisterInfo("AWG_STEP_SZ", AWG_STEP_SZ, "0,2..3", 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("AWG_TRG_TIMER", AWG_TRG_TIMER, "0,2..3", 0x1ffffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(AWG_TRG_TIMER_VAL_WE), static_cast<unsigned int>(AWG_TRG_TIMER_VAL), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DBG_AWG_OUTPUT", DBG_AWG_OUTPUT, "0,2..3", 0x0));
            myRegs.add(new XDB::RegisterInfo("DBG_AWG_STATE", DBG_AWG_STATE, "0,2..3", 0x0));
            // Module RAIL
            myRegs.add(new XDB::RegisterInfo("RAIL_MISC", RAIL_MISC, "0,2..3", 0xfff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(RAIL_MISC_WR_BSY_ERR), static_cast<unsigned int>(RAIL_MISC_WR_BSY_ERR),
                           "WE", static_cast<unsigned int>(RAIL_MISC_CTL_WE), static_cast<unsigned int>(0x300),
                           "WE", static_cast<unsigned int>(RAIL_MISC_VREF_WE), static_cast<unsigned int>(RAIL_MISC_VREF),
                           "WE", static_cast<unsigned int>(RAIL_MISC_30A_EN_WE), static_cast<unsigned int>(RAIL_MISC_30A_EN),
                           "WE", static_cast<unsigned int>(RAIL_MISC_RAIL_SW_A_WE), static_cast<unsigned int>(RAIL_MISC_RAIL_SW_A), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("RDAC_DATA", RDAC_DATA, "0,2..3", 0x3fff3fff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(RDAC_DATA_NEG_RAMP_DISABLE), static_cast<unsigned int>(RDAC_DATA_NEG_RAMP_DISABLE),
                           "WE", static_cast<unsigned int>(RDAC_DATA_NEG_WE), static_cast<unsigned int>(RDAC_DATA_NEG),
                           "W", static_cast<unsigned int>(RDAC_DATA_POS_RAMP_DISABLE), static_cast<unsigned int>(RDAC_DATA_POS_RAMP_DISABLE),
                           "WE", static_cast<unsigned int>(RDAC_DATA_POS_WE), static_cast<unsigned int>(RDAC_DATA_POS), static_cast<const char*>(0)));
            // Module FCB
            myRegs.add(new XDB::RegisterInfo("CHAN_RW_STAT", CHAN_RW_STAT, "0,2..3", 0xffff));
            myRegs.add(new XDB::RegisterInfo("CH_CSR", CH_CSR, "0,2..3", 0xb),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(CH_CSR_FIFO_RST), static_cast<unsigned int>(CH_CSR_FIFO_RST),
                           "W", static_cast<unsigned int>(CH_CSR_RST), static_cast<unsigned int>(CH_CSR_RST), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DEBUG_RD_FRAME", DEBUG_RD_FRAME, "0,2..3", 0x0));
            myRegs.add(new XDB::RegisterInfo("DEBUG_WR_FRAME", DEBUG_WR_FRAME, "0,2..3", 0x0));
            myRegs.add(new XDB::RegisterInfo("FIFO_RD_DATA", FIFO_RD_DATA, "0,2..3", 0x0));
            myRegs.add(new XDB::RegisterInfo("FIFO_SMPL_CNT", FIFO_SMPL_CNT, "0,2..3", 0x0));
            myRegs.add(new XDB::RegisterInfo("FIFO_STAT", FIFO_STAT, "0,2..3", 0xc),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(FIFO_STAT_FIFO_OVERFLOW), static_cast<unsigned int>(FIFO_STAT_FIFO_OVERFLOW),
                           "RC", static_cast<unsigned int>(FIFO_STAT_FIFO_UNDERFLOW), static_cast<unsigned int>(FIFO_STAT_FIFO_UNDERFLOW), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("FIFO_WR_DATA", FIFO_WR_DATA, "0,2..3", 0x0));
            myRegs.add(new XDB::RegisterInfo("GATE_ON", GATE_ON, "0,2..3", 0x3),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(GATE_ON_GATE_ON_WE), static_cast<unsigned int>(GATE_ON_GATE_ON), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("GATE_TIME", GATE_TIME, "0,2..3", 0xffffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(GATE_TIME_TIME_WE), static_cast<unsigned int>(GATE_TIME_TIME), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("MEAS_ACCU", MEAS_ACCU, 0, 0x0),
                       new XDB::MemHydrant(8,MEAS_ACCU_P,MEAS_ACCU_P_NUM));
            myRegs.add(new XDB::RegisterInfo("MEAS_ACCU_P", MEAS_ACCU_P, 0, 0xf),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(MEAS_ACCU_P_NUM_WE), static_cast<unsigned int>(MEAS_ACCU_P_NUM), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("MEAS_GATE", MEAS_GATE, "0,2..3", 0x7ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(MEAS_GATE_MEAS_SYNC_TRG_SEL_WE), static_cast<unsigned int>(MEAS_GATE_MEAS_SYNC_TRG_SEL),
                           "WE", static_cast<unsigned int>(MEAS_GATE_GATE_ON_MODE_WE), static_cast<unsigned int>(MEAS_GATE_GATE_ON_MODE),
                           "WE", static_cast<unsigned int>(MEAS_GATE_SYNC_TRG_SEL_WE), static_cast<unsigned int>(MEAS_GATE_SYNC_TRG_SEL), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("MEAS_STAT", MEAS_STAT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("MSMPL_REQ", MSMPL_REQ, "0,2..3", 0xc0070000),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(MSMPL_REQ_CLR_MEAS_ERR), static_cast<unsigned int>(MSMPL_REQ_CLR_MEAS_ERR),
                           "W", static_cast<unsigned int>(MSMPL_REQ_TRG), static_cast<unsigned int>(MSMPL_REQ_TRG),
                           "WE", static_cast<unsigned int>(MSMPL_REQ_ARM_WE), static_cast<unsigned int>(MSMPL_REQ_ARM), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("VI_ADC_DATA", VI_ADC_DATA, "0,2..3", 0x0));
            // Module RELAY
            myRegs.add(new XDB::RegisterInfo("DBG_CAL_HFLF", DBG_CAL_HFLF, 0, 0x1fffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(DBG_CAL_HFLF_GND_CAL_WE), static_cast<unsigned int>(DBG_CAL_HFLF_GND_CAL),
                           "WE", static_cast<unsigned int>(DBG_CAL_HFLF_HF_CAL_30A_WE), static_cast<unsigned int>(DBG_CAL_HFLF_HF_CAL_30A),
                           "WE", static_cast<unsigned int>(DBG_CAL_HFLF_HF_CAL_5A_WE), static_cast<unsigned int>(DBG_CAL_HFLF_HF_CAL_5A),
                           "WE", static_cast<unsigned int>(DBG_CAL_HFLF_HF_CAL_500MA_WE), static_cast<unsigned int>(DBG_CAL_HFLF_HF_CAL_500MA),
                           "WE", static_cast<unsigned int>(DBG_CAL_HFLF_HF_CAL_50MA_WE), static_cast<unsigned int>(DBG_CAL_HFLF_HF_CAL_50MA),
                           "WE", static_cast<unsigned int>(DBG_CAL_HFLF_HF_CAL_5MA_WE), static_cast<unsigned int>(DBG_CAL_HFLF_HF_CAL_5MA),
                           "WE", static_cast<unsigned int>(DBG_CAL_HFLF_HF_CAL_500UA_WE), static_cast<unsigned int>(DBG_CAL_HFLF_HF_CAL_500UA),
                           "WE", static_cast<unsigned int>(DBG_CAL_HFLF_HF_CAL_50UA_WE), static_cast<unsigned int>(DBG_CAL_HFLF_HF_CAL_50UA),
                           "WE", static_cast<unsigned int>(DBG_CAL_HFLF_HF_CAL_5UA_WE), static_cast<unsigned int>(DBG_CAL_HFLF_HF_CAL_5UA), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DBG_CAL_HSLS", DBG_CAL_HSLS, 0, 0xffffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(DBG_CAL_HSLS_LS_CAL_30A_WE), static_cast<unsigned int>(DBG_CAL_HSLS_LS_CAL_30A),
                           "WE", static_cast<unsigned int>(DBG_CAL_HSLS_LS_CAL_5A_WE), static_cast<unsigned int>(DBG_CAL_HSLS_LS_CAL_5A),
                           "WE", static_cast<unsigned int>(DBG_CAL_HSLS_LS_CAL_500MA_WE), static_cast<unsigned int>(DBG_CAL_HSLS_LS_CAL_500MA),
                           "WE", static_cast<unsigned int>(DBG_CAL_HSLS_LS_CAL_50MA_WE), static_cast<unsigned int>(DBG_CAL_HSLS_LS_CAL_50MA),
                           "WE", static_cast<unsigned int>(DBG_CAL_HSLS_HS_CAL_30A_WE), static_cast<unsigned int>(DBG_CAL_HSLS_HS_CAL_30A),
                           "WE", static_cast<unsigned int>(DBG_CAL_HSLS_HS_CAL_5A_WE), static_cast<unsigned int>(DBG_CAL_HSLS_HS_CAL_5A),
                           "WE", static_cast<unsigned int>(DBG_CAL_HSLS_HS_CAL_500MA_WE), static_cast<unsigned int>(DBG_CAL_HSLS_HS_CAL_500MA),
                           "WE", static_cast<unsigned int>(DBG_CAL_HSLS_HS_CAL_50MA_WE), static_cast<unsigned int>(DBG_CAL_HSLS_HS_CAL_50MA),
                           "WE", static_cast<unsigned int>(DBG_CAL_HSLS_HS_CAL_5MA_WE), static_cast<unsigned int>(DBG_CAL_HSLS_HS_CAL_5MA),
                           "WE", static_cast<unsigned int>(DBG_CAL_HSLS_HS_CAL_500UA_WE), static_cast<unsigned int>(DBG_CAL_HSLS_HS_CAL_500UA),
                           "WE", static_cast<unsigned int>(DBG_CAL_HSLS_HS_CAL_50UA_WE), static_cast<unsigned int>(DBG_CAL_HSLS_HS_CAL_50UA),
                           "WE", static_cast<unsigned int>(DBG_CAL_HSLS_HS_CAL_5UA_WE), static_cast<unsigned int>(DBG_CAL_HSLS_HS_CAL_5UA), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DBG_IO_HFLF", DBG_IO_HFLF, "0,2..3", 0xffffffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(DBG_IO_HFLF_LF_CAL_WE), static_cast<unsigned int>(DBG_IO_HFLF_LF_CAL),
                           "WE", static_cast<unsigned int>(DBG_IO_HFLF_HF_CAL_WE), static_cast<unsigned int>(DBG_IO_HFLF_HF_CAL),
                           "WE", static_cast<unsigned int>(DBG_IO_HFLF_HFLF_B_WE), static_cast<unsigned int>(0x0),
                           "WE", static_cast<unsigned int>(DBG_IO_HFLF_HFLF_A_WE), static_cast<unsigned int>(0xff), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DBG_IO_HSLS", DBG_IO_HSLS, "0,2..3", 0xffcfffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(DBG_IO_HSLS_LHS_CAL_WE), static_cast<unsigned int>(0x60000000),
                           "WE", static_cast<unsigned int>(DBG_IO_HSLS_HHS_CAL_WE), static_cast<unsigned int>(0xc000000),
                           "WE", static_cast<unsigned int>(DBG_IO_HSLS_LS_CAL_WE), static_cast<unsigned int>(DBG_IO_HSLS_LS_CAL),
                           "WE", static_cast<unsigned int>(DBG_IO_HSLS_HS_CAL_WE), static_cast<unsigned int>(DBG_IO_HSLS_HS_CAL),
                           "WE", static_cast<unsigned int>(DBG_IO_HSLS_GND_COMM_WE), static_cast<unsigned int>(DBG_IO_HSLS_GND_COMM),
                           "WE", static_cast<unsigned int>(DBG_IO_HSLS_HS_LS_WE), static_cast<unsigned int>(DBG_IO_HSLS_HS_LS),
                           "WE", static_cast<unsigned int>(DBG_IO_HSLS_LHS_B_WE), static_cast<unsigned int>(DBG_IO_HSLS_LHS_B),
                           "WE", static_cast<unsigned int>(DBG_IO_HSLS_LS_B_WE), static_cast<unsigned int>(DBG_IO_HSLS_LS_B),
                           "WE", static_cast<unsigned int>(DBG_IO_HSLS_HHS_B_WE), static_cast<unsigned int>(DBG_IO_HSLS_HHS_B),
                           "WE", static_cast<unsigned int>(DBG_IO_HSLS_HS_B_WE), static_cast<unsigned int>(DBG_IO_HSLS_HS_B),
                           "WE", static_cast<unsigned int>(DBG_IO_HSLS_LHS_A_WE), static_cast<unsigned int>(DBG_IO_HSLS_LHS_A),
                           "WE", static_cast<unsigned int>(DBG_IO_HSLS_LS_A_WE), static_cast<unsigned int>(DBG_IO_HSLS_LS_A),
                           "WE", static_cast<unsigned int>(DBG_IO_HSLS_HHS_A_WE), static_cast<unsigned int>(DBG_IO_HSLS_HHS_A),
                           "WE", static_cast<unsigned int>(DBG_IO_HSLS_HS_A_WE), static_cast<unsigned int>(DBG_IO_HSLS_HS_A), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DBG_RLY_TEST", DBG_RLY_TEST, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("RLY", RLY, "0-3", 0xffcff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(RLY_HHS_WE), static_cast<unsigned int>(RLY_HHS),
                           "WE", static_cast<unsigned int>(RLY_LHS_WE), static_cast<unsigned int>(RLY_LHS),
                           "WE", static_cast<unsigned int>(RLY_HFC_WE), static_cast<unsigned int>(RLY_HFC),
                           "WE", static_cast<unsigned int>(RLY_LFC_WE), static_cast<unsigned int>(RLY_LFC),
                           "WE", static_cast<unsigned int>(RLY_GC_WE), static_cast<unsigned int>(RLY_GC),
                           "WE", static_cast<unsigned int>(RLY_RHS1_WE), static_cast<unsigned int>(RLY_RHS1),
                           "WE", static_cast<unsigned int>(RLY_RLS1_WE), static_cast<unsigned int>(RLY_RLS1),
                           "WE", static_cast<unsigned int>(RLY_FH1_WE), static_cast<unsigned int>(RLY_FH1),
                           "WE", static_cast<unsigned int>(RLY_FL1_WE), static_cast<unsigned int>(RLY_FL1), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("RLY_CSR", RLY_CSR, 0, 0x4000000f),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(RLY_CSR_TEST_SDO), static_cast<unsigned int>(RLY_CSR_TEST_SDO),
                           "WE", static_cast<unsigned int>(RLY_CSR_PDCD_L_WE), static_cast<unsigned int>(RLY_CSR_PDCD_L),
                           "WE", static_cast<unsigned int>(RLY_CSR_SPLD_L_WE), static_cast<unsigned int>(RLY_CSR_SPLD_L), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("RLY_I_SHARE", RLY_I_SHARE, 0, 0x3f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(RLY_I_SHARE_CH1MSTR_WE), static_cast<unsigned int>(RLY_I_SHARE_CH1MSTR),
                           "WE", static_cast<unsigned int>(RLY_I_SHARE_CH2MSTR_WE), static_cast<unsigned int>(RLY_I_SHARE_CH2MSTR), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("RLY_I_SHARE_ERR", RLY_I_SHARE_ERR, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("RLY_LFC_DELAY", RLY_LFC_DELAY, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("RLY_LFC_DLY", RLY_LFC_DLY, 0, 0x3),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(RLY_LFC_DLY_RLY_LFC_DLY_EN), static_cast<unsigned int>(RLY_LFC_DLY_RLY_LFC_DLY_EN), static_cast<const char*>(0)));
            // Module MEAS
            myRegs.add(new XDB::RegisterInfo("ACT_SETTLE", ACT_SETTLE, "0,2..3", 0x80000000),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(ACT_SETTLE_TIMEOUT), static_cast<unsigned int>(ACT_SETTLE_TIMEOUT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("COEFF_CAL", COEFF_CAL, "0,2..3", 0xffff),
                       new XDB::MemHydrant(512,COEFF_CAL_P,COEFF_CAL_P_PTR));
            myRegs.add(new XDB::RegisterInfo("COEFF_CAL_P", COEFF_CAL_P, "0,2..3", 0x1ff));
            myRegs.add(new XDB::RegisterInfo("DBG_SETTLE", DBG_SETTLE, "0,2..3", 0x0));
            myRegs.add(new XDB::RegisterInfo("DBG_SETTLE_PREV", DBG_SETTLE_PREV, "0,2..3", 0x0));
            myRegs.add(new XDB::RegisterInfo("DIG_AVG", DIG_AVG, "0,2..3", 0xfff));
            myRegs.add(new XDB::RegisterInfo("DIG_CSR", DIG_CSR, "0,2..3", 0xffffffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DIG_CSR_CLR_SAMPLE_CNT), static_cast<unsigned int>(DIG_CSR_CLR_SAMPLE_CNT),
                           "WE", static_cast<unsigned int>(DIG_CSR_CAL_BYPASS_WE), static_cast<unsigned int>(DIG_CSR_CAL_BYPASS),
                           "WE", static_cast<unsigned int>(DIG_CSR_ARM_WE), static_cast<unsigned int>(DIG_CSR_ARM),
                           "WE", static_cast<unsigned int>(DIG_CSR_EN_WE), static_cast<unsigned int>(DIG_CSR_EN),
                           "WE", static_cast<unsigned int>(DIG_CSR_TR_WE), static_cast<unsigned int>(0xf00000),
                           "WE", static_cast<unsigned int>(DIG_CSR_COUNT_WE), static_cast<unsigned int>(DIG_CSR_COUNT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DIG_ID", DIG_ID, "0,2..3", 0xfffff));
            myRegs.add(new XDB::RegisterInfo("DIG_MI_DATA", DIG_MI_DATA, "0,2..3", 0x80000000),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(DIG_MI_DATA_OVF_UNF), static_cast<unsigned int>(DIG_MI_DATA_OVF_UNF), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DIG_MV_DATA", DIG_MV_DATA, "0,2..3", 0x80000000),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(DIG_MV_DATA_OVF_UNF), static_cast<unsigned int>(DIG_MV_DATA_OVF_UNF), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DIG_START", DIG_START, "0,2..3", 0x3ffff));
            myRegs.add(new XDB::RegisterInfo("DIG_STEP", DIG_STEP, "0,2..3", 0xffffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(DIG_STEP_STEP_WE), static_cast<unsigned int>(DIG_STEP_STEP),
                           "WE", static_cast<unsigned int>(DIG_STEP_DLY_WE), static_cast<unsigned int>(DIG_STEP_DLY), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SAMPLE_CNT", SAMPLE_CNT, "0,2..3", 0xc0000000),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(SAMPLE_CNT_DIG_TR_ERR), static_cast<unsigned int>(SAMPLE_CNT_DIG_TR_ERR), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SETTLE_CTL", SETTLE_CTL, "0,2..3", 0xc0002001),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SETTLE_CTL_CAPTURE_EN_WE), static_cast<unsigned int>(SETTLE_CTL_CAPTURE_EN),
                           "RC", static_cast<unsigned int>(SETTLE_CTL_RANGE_ERR), static_cast<unsigned int>(SETTLE_CTL_RANGE_ERR),
                           "RC", static_cast<unsigned int>(SETTLE_CTL_CAPTURE_COMPLETE), static_cast<unsigned int>(SETTLE_CTL_CAPTURE_COMPLETE), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("TM_CMPH", TM_CMPH, "0,2..3", 0x7ffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(TM_CMPH_MVMI_WE), static_cast<unsigned int>(TM_CMPH_MVMI),
                           "WE", static_cast<unsigned int>(TM_CMPH_VAL_WE), static_cast<unsigned int>(TM_CMPH_VAL), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("TM_CMPL", TM_CMPL, "0,2..3", 0x7ffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(TM_CMPL_MVMI_WE), static_cast<unsigned int>(TM_CMPL_MVMI),
                           "WE", static_cast<unsigned int>(TM_CMPL_VAL_WE), static_cast<unsigned int>(TM_CMPL_VAL), static_cast<const char*>(0)));
            // Module DDR
            myRegs.add(new XDB::RegisterInfo("DDRDAT", DDRDAT, 0, 0xffffffff),
                       new XDB::MemHydrant(131072,DDRDAT_P,DDRDAT_P_ADR));
            myRegs.add(new XDB::RegisterInfo("DDRDAT_P", DDRDAT_P, 0, 0x1ffffff));
            myRegs.add(new XDB::RegisterInfo("DDR_BIST_CSR", DDR_BIST_CSR, 0, 0x38f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(DDR_BIST_CSR_EDAT_PTR_WE), static_cast<unsigned int>(DDR_BIST_CSR_EDAT_PTR),
                           "WE", static_cast<unsigned int>(DDR_BIST_CSR_DAT_SEL_WE), static_cast<unsigned int>(DDR_BIST_CSR_DAT_SEL), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DDR_BIST_DPTH", DDR_BIST_DPTH, 0, 0xfffffff));
            myRegs.add(new XDB::RegisterInfo("DDR_BIST_EADR", DDR_BIST_EADR, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DDR_BIST_EDAT", DDR_BIST_EDAT, 0, 0x0),
                       new XDB::MemHydrant(2,DDR_BIST_CSR,DDR_BIST_CSR_EDAT_PTR));
            myRegs.add(new XDB::RegisterInfo("DDR_CH_OFFSET", DDR_CH_OFFSET, 0, 0x1ffffff));
            myRegs.add(new XDB::RegisterInfo("DDR_CH_P", DDR_CH_P, "0,2..3", 0x0));
            myRegs.add(new XDB::RegisterInfo("RDSIZE", RDSIZE, 0, 0xffffffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(RDSIZE_ENABLE_WE), static_cast<unsigned int>(RDSIZE_ENABLE),
                           "WE", static_cast<unsigned int>(RDSIZE_VAL_WE), static_cast<unsigned int>(RDSIZE_VAL), static_cast<const char*>(0)));
            // Module XADC
            myRegs.add(new XDB::RegisterInfo("XADC_CSR", XADC_CSR, 0, 0x7),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(XADC_CSR_AVG_WE), static_cast<unsigned int>(XADC_CSR_AVG), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("XADC_READ", XADC_READ, 0, 0x0),
                       new XDB::MemHydrant(64,XADC_READ_P,XADC_READ_P_PTR));
            myRegs.add(new XDB::RegisterInfo("XADC_READ_P", XADC_READ_P, 0, 0x3f));
            // Module LBILA
            myRegs.add(new XDB::RegisterInfo("ILA_CSR", ILA_CSR, 0, 0x3fff3),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(ILA_CSR_LEN_WE), static_cast<unsigned int>(ILA_CSR_LEN),
                           "WE", static_cast<unsigned int>(ILA_CSR_ARM_WE), static_cast<unsigned int>(ILA_CSR_ARM), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("ILA_DAT", ILA_DAT, 0, 0x0),
                       new XDB::MemHydrant(64,ILA_DAT_P,ILA_DAT_P_PTR));
            myRegs.add(new XDB::RegisterInfo("ILA_DAT_P", ILA_DAT_P, 0, 0xfffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(ILA_DAT_P_BLOCK_WE), static_cast<unsigned int>(ILA_DAT_P_BLOCK),
                           "WE", static_cast<unsigned int>(ILA_DAT_P_PTR_WE), static_cast<unsigned int>(ILA_DAT_P_PTR), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("ILA_TRG_HO", ILA_TRG_HO, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("ILA_TRG_LOC", ILA_TRG_LOC, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("ILA_TRG_MSK", ILA_TRG_MSK, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("ILA_TRG_VAL", ILA_TRG_VAL, 0, 0xffffffff));
        }
#endif // INSTALL_REGTABLE
      } // End HCVI
      namespace RSC { 
     // Begin Module RSC_CTRL
        // Definitions for RSC_CTRL::RSC_CSR
        constexpr  XDB::REG_ADDR_TYPE RSC_CSR = 0x1d00;
        constexpr   XDB::REG_MASK_TYPE RSC_CSR_FIFO_OVF = 0x1000000;
        constexpr   int RSC_CSR_FIFO_OVF_OFFSET = 24;
        constexpr   int RSC_CSR_FIFO_OVF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_CSR_FIFO_UNF = 0x800000;
        constexpr   int RSC_CSR_FIFO_UNF_OFFSET = 23;
        constexpr   int RSC_CSR_FIFO_UNF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_CSR_FIFO_FULL = 0x200000;
        constexpr   int RSC_CSR_FIFO_FULL_OFFSET = 21;
        constexpr   int RSC_CSR_FIFO_FULL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_CSR_FIFO_EMPTY = 0x100000;
        constexpr   int RSC_CSR_FIFO_EMPTY_OFFSET = 20;
        constexpr   int RSC_CSR_FIFO_EMPTY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_CSR_ACCU_BSY = 0x80000;
        constexpr   int RSC_CSR_ACCU_BSY_OFFSET = 19;
        constexpr   int RSC_CSR_ACCU_BSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_CSR_I2C_CTRL_BSY = 0x40000;
        constexpr   int RSC_CSR_I2C_CTRL_BSY_OFFSET = 18;
        constexpr   int RSC_CSR_I2C_CTRL_BSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_CSR_I2C_BSY = 0x20000;
        constexpr   int RSC_CSR_I2C_BSY_OFFSET = 17;
        constexpr   int RSC_CSR_I2C_BSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_CSR_RSC_BSY = 0x10000;
        constexpr   int RSC_CSR_RSC_BSY_OFFSET = 16;
        constexpr   int RSC_CSR_RSC_BSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_CSR_I2C_CTRL_RST = 0x20;
        constexpr   int RSC_CSR_I2C_CTRL_RST_OFFSET = 5;
        constexpr   int RSC_CSR_I2C_CTRL_RST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_CSR_RSC_RST = 0x10;
        constexpr   int RSC_CSR_RSC_RST_OFFSET = 4;
        constexpr   int RSC_CSR_RSC_RST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_CSR_FACTORY_MODE_WE = 0x8;
        constexpr   int RSC_CSR_FACTORY_MODE_WE_OFFSET = 3;
        constexpr   int RSC_CSR_FACTORY_MODE_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_CSR_FACTORY_MODE = 0x4;
        constexpr   int RSC_CSR_FACTORY_MODE_OFFSET = 2;
        constexpr   int RSC_CSR_FACTORY_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_CSR_STORE_ALL = 0x1;
        constexpr   int RSC_CSR_STORE_ALL_OFFSET = 0;
        constexpr   int RSC_CSR_STORE_ALL_RESET = 0x0;
        // Definitions for RSC_CTRL::RSC_CPI_FIFO
        constexpr  XDB::REG_ADDR_TYPE RSC_CPI_FIFO = 0x1d04;
        constexpr   XDB::REG_MASK_TYPE RSC_CPI_FIFO_CNT_FIFO_WR = 0xfe000000;
        constexpr   int RSC_CPI_FIFO_CNT_FIFO_WR_OFFSET = 25;
        constexpr   int RSC_CPI_FIFO_CNT_FIFO_WR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_CPI_FIFO_CNT_STORE_ALL = 0x1e00000;
        constexpr   int RSC_CPI_FIFO_CNT_STORE_ALL_OFFSET = 21;
        constexpr   XDB::REG_MASK_TYPE RSC_CPI_FIFO_DATA = 0x1fffff;
        constexpr   int RSC_CPI_FIFO_DATA_OFFSET = 0;
        constexpr   int RSC_CPI_FIFO_DATA_RESET = 0x0;
        // Definitions for RSC_CTRL::RSC_FRAMDAT_P
        constexpr  XDB::REG_ADDR_TYPE RSC_FRAMDAT_P = 0x1d08;
        constexpr   XDB::REG_MASK_TYPE RSC_FRAMDAT_P_ADR = 0xffff;
        constexpr   int RSC_FRAMDAT_P_ADR_OFFSET = 0;
        constexpr   int RSC_FRAMDAT_P_ADR_RESET = 0x0;
        // Definitions for RSC_CTRL::RSC_FRAMDAT
        constexpr  XDB::REG_ADDR_TYPE RSC_FRAMDAT = 0x1d0c;
        constexpr   XDB::REG_MASK_TYPE RSC_FRAMDAT_VAL = 0xffffffff;
        constexpr   int RSC_FRAMDAT_VAL_OFFSET = 0;
        constexpr   int RSC_FRAMDAT_VAL_RESET = 0x0;
        // Definitions for RSC_CTRL::RSC_I2C_CSR
        constexpr  XDB::REG_ADDR_TYPE RSC_I2C_CSR = 0x1d70;
        constexpr   XDB::REG_MASK_TYPE RSC_I2C_CSR_BUSY = 0x80000000;
        constexpr   int RSC_I2C_CSR_BUSY_OFFSET = 31;
        constexpr   int RSC_I2C_CSR_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_I2C_CSR_ACT_IDLE = 0x40000000;
        constexpr   int RSC_I2C_CSR_ACT_IDLE_OFFSET = 30;
        constexpr   int RSC_I2C_CSR_ACT_IDLE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_I2C_CSR_SM = 0xf000000;
        constexpr   int RSC_I2C_CSR_SM_OFFSET = 24;
        constexpr   int RSC_I2C_CSR_SM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_I2C_CSR_RD_PTR = 0xc00000;
        constexpr   int RSC_I2C_CSR_RD_PTR_OFFSET = 22;
        constexpr   int RSC_I2C_CSR_RD_PTR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_I2C_CSR_COL_ERR = 0x200000;
        constexpr   int RSC_I2C_CSR_COL_ERR_OFFSET = 21;
        constexpr   int RSC_I2C_CSR_COL_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_I2C_CSR_NAK_ERR = 0x100000;
        constexpr   int RSC_I2C_CSR_NAK_ERR_OFFSET = 20;
        constexpr   int RSC_I2C_CSR_NAK_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_I2C_CSR_NSI_ERR = 0x80000;
        constexpr   int RSC_I2C_CSR_NSI_ERR_OFFSET = 19;
        constexpr   int RSC_I2C_CSR_NSI_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_I2C_CSR_RD_ERR = 0x40000;
        constexpr   int RSC_I2C_CSR_RD_ERR_OFFSET = 18;
        constexpr   int RSC_I2C_CSR_RD_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_I2C_CSR_WR_ERR = 0x10000;
        constexpr   int RSC_I2C_CSR_WR_ERR_OFFSET = 16;
        constexpr   int RSC_I2C_CSR_WR_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_I2C_CSR_SDA_DLY_WE = 0x400;
        constexpr   int RSC_I2C_CSR_SDA_DLY_WE_OFFSET = 10;
        constexpr   int RSC_I2C_CSR_SDA_DLY_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_I2C_CSR_SDA_DLY = 0x300;
        constexpr   int RSC_I2C_CSR_SDA_DLY_OFFSET = 8;
        constexpr   int RSC_I2C_CSR_SDA_DLY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_I2C_CSR_RST = 0x80;
        constexpr   int RSC_I2C_CSR_RST_OFFSET = 7;
        constexpr   int RSC_I2C_CSR_RST_RESET = 0x0;
        // Definitions for RSC_CTRL::RSC_I2C_WR
        constexpr  XDB::REG_ADDR_TYPE RSC_I2C_WR = 0x1d74;
        constexpr   XDB::REG_MASK_TYPE RSC_I2C_WR_RD_RST = 0x20000000;
        constexpr   int RSC_I2C_WR_RD_RST_OFFSET = 29;
        constexpr   int RSC_I2C_WR_RD_RST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_I2C_WR_START = 0x10000000;
        constexpr   int RSC_I2C_WR_START_OFFSET = 28;
        constexpr   int RSC_I2C_WR_START_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_I2C_WR_STOP = 0x8000000;
        constexpr   int RSC_I2C_WR_STOP_OFFSET = 27;
        constexpr   int RSC_I2C_WR_STOP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_I2C_WR_MODE = 0x4000000;
        constexpr   int RSC_I2C_WR_MODE_OFFSET = 26;
        constexpr   int RSC_I2C_WR_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_I2C_WR_SHFT_CNT = 0x3000000;
        constexpr   int RSC_I2C_WR_SHFT_CNT_OFFSET = 24;
        constexpr   int RSC_I2C_WR_SHFT_CNT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_I2C_WR_BYTE2 = 0xff0000;
        constexpr   int RSC_I2C_WR_BYTE2_OFFSET = 16;
        constexpr   int RSC_I2C_WR_BYTE2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_I2C_WR_BYTE1 = 0xff00;
        constexpr   int RSC_I2C_WR_BYTE1_OFFSET = 8;
        constexpr   int RSC_I2C_WR_BYTE1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSC_I2C_WR_BYTE0 = 0xff;
        constexpr   int RSC_I2C_WR_BYTE0_OFFSET = 0;
        constexpr   int RSC_I2C_WR_BYTE0_RESET = 0x0;
        // Definitions for RSC_CTRL::RSC_I2C_RD
        constexpr  XDB::REG_ADDR_TYPE RSC_I2C_RD = 0x1d78;
        constexpr   XDB::REG_MASK_TYPE RSC_I2C_RD_DAT = 0xffffffff;
        constexpr   int RSC_I2C_RD_DAT_OFFSET = 0;
        constexpr   int RSC_I2C_RD_DAT_RESET = 0x0;
        // Definitions for RSC_CTRL::DBG_RAMDAT_P
        constexpr  XDB::REG_ADDR_TYPE DBG_RAMDAT_P = 0x1df0;
        constexpr   XDB::REG_MASK_TYPE DBG_RAMDAT_P_ADR = 0x3ff00;
        constexpr   int DBG_RAMDAT_P_ADR_OFFSET = 8;
        constexpr   XDB::REG_MASK_TYPE DBG_RAMDAT_P_DBG_EN_WE = 0x80;
        constexpr   int DBG_RAMDAT_P_DBG_EN_WE_OFFSET = 7;
        constexpr   int DBG_RAMDAT_P_DBG_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_RAMDAT_P_DBG_EN = 0x40;
        constexpr   int DBG_RAMDAT_P_DBG_EN_OFFSET = 6;
        constexpr   int DBG_RAMDAT_P_DBG_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DBG_RAMDAT_P_INDEX = 0x3f;
        constexpr   int DBG_RAMDAT_P_INDEX_OFFSET = 0;
        constexpr   int DBG_RAMDAT_P_INDEX_RESET = 0x0;
        // Definitions for RSC_CTRL::DBG_RAMDAT
        constexpr  XDB::REG_ADDR_TYPE DBG_RAMDAT = 0x1df4;
        constexpr   XDB::REG_MASK_TYPE DBG_RAMDAT_VAL = 0xff;
        constexpr   int DBG_RAMDAT_VAL_OFFSET = 0;
        constexpr   int DBG_RAMDAT_VAL_RESET = 0x0;
        // Definitions for RSC_CTRL::STORAGE_LIMIT
        constexpr  XDB::REG_ADDR_TYPE STORAGE_LIMIT = 0x1df8;
        constexpr   XDB::REG_MASK_TYPE STORAGE_LIMIT_VAL = 0x7fffffff;
        constexpr   int STORAGE_LIMIT_VAL_OFFSET = 0;
        constexpr   int STORAGE_LIMIT_VAL_RESET = 0x2fffffff;
        // End Module RSC_CTRL
#ifdef INSTALL_REGTABLE
        void installRegTable(XDB::RegisterTable *tbl) {
            XDB::RegisterTable &myRegs = tbl->addLevel("RSC");
            // Module RSC_CTRL
            myRegs.add(new XDB::RegisterInfo("DBG_RAMDAT", DBG_RAMDAT, 0, 0xff),
                       new XDB::MemHydrant(1024,DBG_RAMDAT_P,DBG_RAMDAT_P_ADR));
            myRegs.add(new XDB::RegisterInfo("DBG_RAMDAT_P", DBG_RAMDAT_P, 0, 0x3ffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(DBG_RAMDAT_P_DBG_EN_WE), static_cast<unsigned int>(DBG_RAMDAT_P_DBG_EN), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("RSC_CPI_FIFO", RSC_CPI_FIFO, 0, 0xffffffff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(RSC_CPI_FIFO_CNT_FIFO_WR), static_cast<unsigned int>(RSC_CPI_FIFO_CNT_FIFO_WR),
                           "RC", static_cast<unsigned int>(RSC_CPI_FIFO_CNT_STORE_ALL), static_cast<unsigned int>(RSC_CPI_FIFO_CNT_STORE_ALL),
                           "W", static_cast<unsigned int>(RSC_CPI_FIFO_DATA), static_cast<unsigned int>(RSC_CPI_FIFO_DATA), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("RSC_CSR", RSC_CSR, 0, 0x180003d),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(RSC_CSR_FIFO_OVF), static_cast<unsigned int>(RSC_CSR_FIFO_OVF),
                           "RC", static_cast<unsigned int>(RSC_CSR_FIFO_UNF), static_cast<unsigned int>(RSC_CSR_FIFO_UNF),
                           "W", static_cast<unsigned int>(RSC_CSR_I2C_CTRL_RST), static_cast<unsigned int>(RSC_CSR_I2C_CTRL_RST),
                           "W", static_cast<unsigned int>(RSC_CSR_RSC_RST), static_cast<unsigned int>(RSC_CSR_RSC_RST),
                           "WE", static_cast<unsigned int>(RSC_CSR_FACTORY_MODE_WE), static_cast<unsigned int>(RSC_CSR_FACTORY_MODE),
                           "W", static_cast<unsigned int>(RSC_CSR_STORE_ALL), static_cast<unsigned int>(RSC_CSR_STORE_ALL), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("RSC_FRAMDAT", RSC_FRAMDAT, 0, 0xffffffff),
                       new XDB::MemHydrant(8192,RSC_FRAMDAT_P,RSC_FRAMDAT_P_ADR));
            myRegs.add(new XDB::RegisterInfo("RSC_FRAMDAT_P", RSC_FRAMDAT_P, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("RSC_I2C_CSR", RSC_I2C_CSR, 0, 0x3d0780),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(RSC_I2C_CSR_COL_ERR), static_cast<unsigned int>(RSC_I2C_CSR_COL_ERR),
                           "RC", static_cast<unsigned int>(RSC_I2C_CSR_NAK_ERR), static_cast<unsigned int>(RSC_I2C_CSR_NAK_ERR),
                           "RC", static_cast<unsigned int>(RSC_I2C_CSR_NSI_ERR), static_cast<unsigned int>(RSC_I2C_CSR_NSI_ERR),
                           "RC", static_cast<unsigned int>(RSC_I2C_CSR_RD_ERR), static_cast<unsigned int>(RSC_I2C_CSR_RD_ERR),
                           "RC", static_cast<unsigned int>(RSC_I2C_CSR_WR_ERR), static_cast<unsigned int>(RSC_I2C_CSR_WR_ERR),
                           "WE", static_cast<unsigned int>(RSC_I2C_CSR_SDA_DLY_WE), static_cast<unsigned int>(RSC_I2C_CSR_SDA_DLY),
                           "W", static_cast<unsigned int>(RSC_I2C_CSR_RST), static_cast<unsigned int>(RSC_I2C_CSR_RST), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("RSC_I2C_RD", RSC_I2C_RD, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("RSC_I2C_WR", RSC_I2C_WR, 0, 0x3fffffff));
            myRegs.add(new XDB::RegisterInfo("STORAGE_LIMIT", STORAGE_LIMIT, 0, 0x7fffffff));
        }
#endif // INSTALL_REGTABLE
      } // End RSC

#ifdef INSTALL_REGTABLE
      void installRegTable(XDB::RegisterTable *tbl) {

        CPIN::installRegTable(tbl);

        HCVI::installRegTable(tbl);

        RSC::installRegTable(tbl);

      }
#endif // INSTALL_REGTABLE
    } // namespace SEG2
  } // namespace PHX_HCVI
} // namespace LTXC

#endif   // end of file
