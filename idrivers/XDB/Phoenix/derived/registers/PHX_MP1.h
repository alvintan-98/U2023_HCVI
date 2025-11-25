#if !defined(_PHX_MP1_H_)
#define _PHX_MP1_H_

#include "testerbus/xdb/RegTypes.h"

namespace LTXC {
  namespace PHX_MP1 {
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
      namespace PAT { 
     // Begin Module MPAT_SegIF_Pg10_to_CPI_SegIF_Pg0
        // Definitions for MPAT_SegIF_Pg10_to_CPI_SegIF_Pg0_rev0::MPAT_EVRGEN
        constexpr  XDB::REG_ADDR_TYPE MPAT_EVRGEN = 0x10e0;
        constexpr   XDB::REG_MASK_TYPE MPAT_EVRGEN_FLDBG = 0x1000000;
        constexpr   int MPAT_EVRGEN_FLDBG_OFFSET = 24;
        constexpr   XDB::REG_MASK_TYPE MPAT_EVRGEN_DONE_WE = 0x800000;
        constexpr   int MPAT_EVRGEN_DONE_WE_OFFSET = 23;
        constexpr   int MPAT_EVRGEN_DONE_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MPAT_EVRGEN_DONE = 0x300000;
        constexpr   int MPAT_EVRGEN_DONE_OFFSET = 20;
        constexpr   int MPAT_EVRGEN_DONE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MPAT_EVRGEN_EV_WE = 0x10000;
        constexpr   int MPAT_EVRGEN_EV_WE_OFFSET = 16;
        constexpr   int MPAT_EVRGEN_EV_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MPAT_EVRGEN_LEV = 0xff00;
        constexpr   int MPAT_EVRGEN_LEV_OFFSET = 8;
        constexpr   int MPAT_EVRGEN_LEV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MPAT_EVRGEN_EV = 0xff;
        constexpr   int MPAT_EVRGEN_EV_OFFSET = 0;
        constexpr   int MPAT_EVRGEN_EV_RESET = 0x0;
        // Definitions for MPAT_SegIF_Pg10_to_CPI_SegIF_Pg0_rev0::MPAT_EVRDBG
        constexpr  XDB::REG_ADDR_TYPE MPAT_EVRDBG = 0x10e4;
        constexpr   XDB::REG_MASK_TYPE MPAT_EVRDBG_ALGN_EN = 0x80000000;
        constexpr   int MPAT_EVRDBG_ALGN_EN_OFFSET = 31;
        constexpr   int MPAT_EVRDBG_ALGN_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MPAT_EVRDBG_FRC_WE = 0x40000000;
        constexpr   int MPAT_EVRDBG_FRC_WE_OFFSET = 30;
        constexpr   XDB::REG_MASK_TYPE MPAT_EVRDBG_FRC = 0x20000000;
        constexpr   int MPAT_EVRDBG_FRC_OFFSET = 29;
        constexpr   int MPAT_EVRDBG_FRC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MPAT_EVRDBG_XDAT = 0x1f800000;
        constexpr   int MPAT_EVRDBG_XDAT_OFFSET = 23;
        constexpr   XDB::REG_MASK_TYPE MPAT_EVRDBG_FAIL = 0x300000;
        constexpr   int MPAT_EVRDBG_FAIL_OFFSET = 20;
        constexpr   int MPAT_EVRDBG_FAIL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MPAT_EVRDBG_OPC = 0xf0000;
        constexpr   int MPAT_EVRDBG_OPC_OFFSET = 16;
        constexpr   int MPAT_EVRDBG_OPC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MPAT_EVRDBG_OPR = 0xff00;
        constexpr   int MPAT_EVRDBG_OPR_OFFSET = 8;
        constexpr   int MPAT_EVRDBG_OPR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MPAT_EVRDBG_EV = 0xff;
        constexpr   int MPAT_EVRDBG_EV_OFFSET = 0;
        constexpr   int MPAT_EVRDBG_EV_RESET = 0x0;
        // Definitions for MPAT_SegIF_Pg10_to_CPI_SegIF_Pg0_rev0::MPAT_SBUS_LFSR
        constexpr  XDB::REG_ADDR_TYPE MPAT_SBUS_LFSR = 0x10e8;
        constexpr   XDB::REG_MASK_TYPE MPAT_SBUS_LFSR_SEED = 0xffffffff;
        constexpr   int MPAT_SBUS_LFSR_SEED_OFFSET = 0;
        constexpr   int MPAT_SBUS_LFSR_SEED_RESET = 0x0;
        // Definitions for MPAT_SegIF_Pg10_to_CPI_SegIF_Pg0_rev0::MPAT_SBUS_LFSRU
        constexpr  XDB::REG_ADDR_TYPE MPAT_SBUS_LFSRU = 0x10ec;
        constexpr   XDB::REG_MASK_TYPE MPAT_SBUS_LFSRU_SEED = 0xffffffff;
        constexpr   int MPAT_SBUS_LFSRU_SEED_OFFSET = 0;
        constexpr   int MPAT_SBUS_LFSRU_SEED_RESET = 0x0;
        // Definitions for MPAT_SegIF_Pg10_to_CPI_SegIF_Pg0_rev0::MPAT_RSRC_MSK
        constexpr  XDB::REG_ADDR_TYPE MPAT_RSRC_MSK = 0x10f0;
        constexpr   XDB::REG_MASK_TYPE MPAT_RSRC_MSK_DATA = 0xffffffff;
        constexpr   int MPAT_RSRC_MSK_DATA_OFFSET = 0;
        constexpr   int MPAT_RSRC_MSK_DATA_RESET = 0x0;
        // Definitions for MPAT_SegIF_Pg10_to_CPI_SegIF_Pg0_rev0::MPAT_RSRC_MSK_P
        constexpr  XDB::REG_ADDR_TYPE MPAT_RSRC_MSK_P = 0x10f4;
        constexpr   XDB::REG_MASK_TYPE MPAT_RSRC_MSK_P_SBUS_LFSR_SPD_WE = 0x200000;
        constexpr   int MPAT_RSRC_MSK_P_SBUS_LFSR_SPD_WE_OFFSET = 21;
        constexpr   XDB::REG_MASK_TYPE MPAT_RSRC_MSK_P_SBUS_LFSR_SPD = 0x180000;
        constexpr   int MPAT_RSRC_MSK_P_SBUS_LFSR_SPD_OFFSET = 19;
        constexpr   int MPAT_RSRC_MSK_P_SBUS_LFSR_SPD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MPAT_RSRC_MSK_P_SBUS_LFSR_ERR = 0x40000;
        constexpr   int MPAT_RSRC_MSK_P_SBUS_LFSR_ERR_OFFSET = 18;
        constexpr   int MPAT_RSRC_MSK_P_SBUS_LFSR_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MPAT_RSRC_MSK_P_MAXR = 0x3ff00;
        constexpr   int MPAT_RSRC_MSK_P_MAXR_OFFSET = 8;
        constexpr   int MPAT_RSRC_MSK_P_MAXR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MPAT_RSRC_MSK_P_CLR = 0x80;
        constexpr   int MPAT_RSRC_MSK_P_CLR_OFFSET = 7;
        constexpr   int MPAT_RSRC_MSK_P_CLR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MPAT_RSRC_MSK_P_ADR_WE = 0x40;
        constexpr   int MPAT_RSRC_MSK_P_ADR_WE_OFFSET = 6;
        constexpr   int MPAT_RSRC_MSK_P_ADR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MPAT_RSRC_MSK_P_ADR = 0x3f;
        constexpr   int MPAT_RSRC_MSK_P_ADR_OFFSET = 0;
        constexpr   int MPAT_RSRC_MSK_P_ADR_RESET = 0x0;
        // Definitions for MPAT_SegIF_Pg10_to_CPI_SegIF_Pg0_rev0::MPAT_FPGA_DIAG
        constexpr  XDB::REG_ADDR_TYPE MPAT_FPGA_DIAG = 0x10f8;
        constexpr   XDB::REG_MASK_TYPE MPAT_FPGA_DIAG_B3 = 0xff000000;
        constexpr   int MPAT_FPGA_DIAG_B3_OFFSET = 24;
        constexpr   int MPAT_FPGA_DIAG_B3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MPAT_FPGA_DIAG_B2 = 0xff0000;
        constexpr   int MPAT_FPGA_DIAG_B2_OFFSET = 16;
        constexpr   int MPAT_FPGA_DIAG_B2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MPAT_FPGA_DIAG_B1 = 0xff00;
        constexpr   int MPAT_FPGA_DIAG_B1_OFFSET = 8;
        constexpr   int MPAT_FPGA_DIAG_B1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MPAT_FPGA_DIAG_N1 = 0xf0;
        constexpr   int MPAT_FPGA_DIAG_N1_OFFSET = 4;
        constexpr   int MPAT_FPGA_DIAG_N1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MPAT_FPGA_DIAG_N0 = 0xf;
        constexpr   int MPAT_FPGA_DIAG_N0_OFFSET = 0;
        constexpr   int MPAT_FPGA_DIAG_N0_RESET = 0x0;
        // Definitions for MPAT_SegIF_Pg10_to_CPI_SegIF_Pg0_rev0::MPAT_FPGA_REV
        constexpr  XDB::REG_ADDR_TYPE MPAT_FPGA_REV = 0x10fc;
        constexpr   XDB::REG_MASK_TYPE MPAT_FPGA_REV_MAJOR = 0xff0000;
        constexpr   int MPAT_FPGA_REV_MAJOR_OFFSET = 16;
        constexpr   XDB::REG_MASK_TYPE MPAT_FPGA_REV_MINOR = 0xff00;
        constexpr   int MPAT_FPGA_REV_MINOR_OFFSET = 8;
        constexpr   XDB::REG_MASK_TYPE MPAT_FPGA_REV_REV = 0xff;
        constexpr   int MPAT_FPGA_REV_REV_OFFSET = 0;
      // End Module MPAT_SegIF_Pg10_to_CPI_SegIF_Pg0
      // Begin Module MPAT_CTL_Pg11_Pg13
        // Definitions for MPAT_CTL_Pg11_Pg13_rev0::MPAT_STATUS
        constexpr  XDB::REG_ADDR_TYPE MPAT_STATUS = 0x1100;
        constexpr   XDB::REG_MASK_TYPE MPAT_STATUS_ALIGN_ERR = 0x800000;
        constexpr   int MPAT_STATUS_ALIGN_ERR_OFFSET = 23;
        constexpr   int MPAT_STATUS_ALIGN_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MPAT_STATUS_ALIGN_IDLE = 0x400000;
        constexpr   int MPAT_STATUS_ALIGN_IDLE_OFFSET = 22;
        constexpr   int MPAT_STATUS_ALIGN_IDLE_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE MPAT_STATUS_T0_BUSY = 0x200000;
        constexpr   int MPAT_STATUS_T0_BUSY_OFFSET = 21;
        constexpr   int MPAT_STATUS_T0_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MPAT_STATUS_SEQ_TO_FLG = 0x100000;
        constexpr   int MPAT_STATUS_SEQ_TO_FLG_OFFSET = 20;
        constexpr   int MPAT_STATUS_SEQ_TO_FLG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MPAT_STATUS_FAIL_CAP_DONE = 0x80000;
        constexpr   int MPAT_STATUS_FAIL_CAP_DONE_OFFSET = 19;
        constexpr   XDB::REG_MASK_TYPE MPAT_STATUS_DATA_CAP_DONE = 0x40000;
        constexpr   int MPAT_STATUS_DATA_CAP_DONE_OFFSET = 18;
        constexpr   XDB::REG_MASK_TYPE MPAT_STATUS_CFLG = 0x20000;
        constexpr   int MPAT_STATUS_CFLG_OFFSET = 17;
        constexpr   XDB::REG_MASK_TYPE MPAT_STATUS_F3 = 0x10000;
        constexpr   int MPAT_STATUS_F3_OFFSET = 16;
        constexpr   XDB::REG_MASK_TYPE MPAT_STATUS_F2 = 0x8000;
        constexpr   int MPAT_STATUS_F2_OFFSET = 15;
        constexpr   XDB::REG_MASK_TYPE MPAT_STATUS_F1 = 0x4000;
        constexpr   int MPAT_STATUS_F1_OFFSET = 14;
        constexpr   XDB::REG_MASK_TYPE MPAT_STATUS_PDONE = 0x2000;
        constexpr   int MPAT_STATUS_PDONE_OFFSET = 13;
        constexpr   XDB::REG_MASK_TYPE MPAT_STATUS_INIT_SEQ = 0x1000;
        constexpr   int MPAT_STATUS_INIT_SEQ_OFFSET = 12;
        constexpr   XDB::REG_MASK_TYPE MPAT_STATUS_KAP = 0x800;
        constexpr   int MPAT_STATUS_KAP_OFFSET = 11;
        constexpr   XDB::REG_MASK_TYPE MPAT_STATUS_BUSY = 0x400;
        constexpr   int MPAT_STATUS_BUSY_OFFSET = 10;
        constexpr   XDB::REG_MASK_TYPE MPAT_STATUS_RUN_EN = 0x200;
        constexpr   int MPAT_STATUS_RUN_EN_OFFSET = 9;
        constexpr   XDB::REG_MASK_TYPE MPAT_STATUS_FIX200_LOCK = 0x100;
        constexpr   int MPAT_STATUS_FIX200_LOCK_OFFSET = 8;
        constexpr   XDB::REG_MASK_TYPE MPAT_STATUS_VAR200_LOCK = 0x80;
        constexpr   int MPAT_STATUS_VAR200_LOCK_OFFSET = 7;
        constexpr   XDB::REG_MASK_TYPE MPAT_STATUS_DDR_DRV_INIT = 0x40;
        constexpr   int MPAT_STATUS_DDR_DRV_INIT_OFFSET = 6;
        constexpr   XDB::REG_MASK_TYPE MPAT_STATUS_PE_PHASE_LOCK = 0x20;
        constexpr   int MPAT_STATUS_PE_PHASE_LOCK_OFFSET = 5;
        constexpr   XDB::REG_MASK_TYPE MPAT_STATUS_MGTCLK_LOCK = 0x10;
        constexpr   int MPAT_STATUS_MGTCLK_LOCK_OFFSET = 4;
        constexpr   XDB::REG_MASK_TYPE MPAT_STATUS_SEQCLK_LOCK = 0x8;
        constexpr   int MPAT_STATUS_SEQCLK_LOCK_OFFSET = 3;
        constexpr   XDB::REG_MASK_TYPE MPAT_STATUS_SEGCLK_LOCK = 0x4;
        constexpr   int MPAT_STATUS_SEGCLK_LOCK_OFFSET = 2;
        constexpr   XDB::REG_MASK_TYPE MPAT_STATUS_CLK100_LOCK = 0x2;
        constexpr   int MPAT_STATUS_CLK100_LOCK_OFFSET = 1;
        constexpr   XDB::REG_MASK_TYPE MPAT_STATUS_REF50_LOCK = 0x1;
        constexpr   int MPAT_STATUS_REF50_LOCK_OFFSET = 0;
        // Definitions for MPAT_CTL_Pg11_Pg13_rev0::MPAT_CSR
        constexpr  XDB::REG_ADDR_TYPE MPAT_CSR = 0x1104;
        constexpr   XDB::REG_MASK_TYPE MPAT_CSR_MAINT_ZQS_WE = 0x10;
        constexpr   int MPAT_CSR_MAINT_ZQS_WE_OFFSET = 4;
        constexpr   XDB::REG_MASK_TYPE MPAT_CSR_MAINT_ZQS = 0x8;
        constexpr   int MPAT_CSR_MAINT_ZQS_OFFSET = 3;
        constexpr   int MPAT_CSR_MAINT_ZQS_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE MPAT_CSR_DO_ZQS = 0x4;
        constexpr   int MPAT_CSR_DO_ZQS_OFFSET = 2;
        constexpr   XDB::REG_MASK_TYPE MPAT_CSR_HS_RC_WE = 0x2;
        constexpr   int MPAT_CSR_HS_RC_WE_OFFSET = 1;
        constexpr   XDB::REG_MASK_TYPE MPAT_CSR_HS_RC = 0x1;
        constexpr   int MPAT_CSR_HS_RC_OFFSET = 0;
        constexpr   int MPAT_CSR_HS_RC_RESET = 0x0;
        // Definitions for MPAT_CTL_Pg11_Pg13_rev0::MPAT_VTP
        constexpr  XDB::REG_ADDR_TYPE MPAT_VTP = 0x11fc;
        constexpr   XDB::REG_MASK_TYPE MPAT_VTP_SEL_WE = 0x8;
        constexpr   int MPAT_VTP_SEL_WE_OFFSET = 3;
        constexpr   int MPAT_VTP_SEL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MPAT_VTP_SEL = 0x4;
        constexpr   int MPAT_VTP_SEL_OFFSET = 2;
        constexpr   int MPAT_VTP_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MPAT_VTP_SET_WE = 0x2;
        constexpr   int MPAT_VTP_SET_WE_OFFSET = 1;
        constexpr   int MPAT_VTP_SET_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MPAT_VTP_SET = 0x1;
        constexpr   int MPAT_VTP_SET_OFFSET = 0;
        constexpr   int MPAT_VTP_SET_RESET = 0x0;
        // Definitions for MPAT_CTL_Pg11_Pg13_rev0::MPAT_RST
        constexpr  XDB::REG_ADDR_TYPE MPAT_RST = 0x1200;
        constexpr   XDB::REG_MASK_TYPE MPAT_RST_PE_EN_RST = 0x40;
        constexpr   int MPAT_RST_PE_EN_RST_OFFSET = 6;
        constexpr   int MPAT_RST_PE_EN_RST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MPAT_RST_PE_DIV_RST = 0x20;
        constexpr   int MPAT_RST_PE_DIV_RST_OFFSET = 5;
        constexpr   int MPAT_RST_PE_DIV_RST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MPAT_RST_SODIMM_RST = 0x10;
        constexpr   int MPAT_RST_SODIMM_RST_OFFSET = 4;
        constexpr   int MPAT_RST_SODIMM_RST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MPAT_RST_SPB_RST = 0x8;
        constexpr   int MPAT_RST_SPB_RST_OFFSET = 3;
        constexpr   int MPAT_RST_SPB_RST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MPAT_RST_SER_RST = 0x4;
        constexpr   int MPAT_RST_SER_RST_OFFSET = 2;
        constexpr   int MPAT_RST_SER_RST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MPAT_RST_SEQ_RST = 0x2;
        constexpr   int MPAT_RST_SEQ_RST_OFFSET = 1;
        constexpr   int MPAT_RST_SEQ_RST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MPAT_RST_FPGA_RST = 0x1;
        constexpr   int MPAT_RST_FPGA_RST_OFFSET = 0;
        constexpr   int MPAT_RST_FPGA_RST_RESET = 0x0;
        // Definitions for MPAT_CTL_Pg11_Pg13_rev0::TXR_BIST_CSR
        constexpr  XDB::REG_ADDR_TYPE TXR_BIST_CSR = 0x1204;
        constexpr   XDB::REG_MASK_TYPE TXR_BIST_CSR_DAT_SEL_HI_WE = 0x80;
        constexpr   int TXR_BIST_CSR_DAT_SEL_HI_WE_OFFSET = 7;
        constexpr   int TXR_BIST_CSR_DAT_SEL_HI_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TXR_BIST_CSR_DAT_SEL_HI = 0x60;
        constexpr   int TXR_BIST_CSR_DAT_SEL_HI_OFFSET = 5;
        constexpr   int TXR_BIST_CSR_DAT_SEL_HI_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TXR_BIST_CSR_ERR = 0x10;
        constexpr   int TXR_BIST_CSR_ERR_OFFSET = 4;
        constexpr   int TXR_BIST_CSR_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TXR_BIST_CSR_DAT_SEL_WE = 0x8;
        constexpr   int TXR_BIST_CSR_DAT_SEL_WE_OFFSET = 3;
        constexpr   int TXR_BIST_CSR_DAT_SEL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TXR_BIST_CSR_DAT_SEL = 0x6;
        constexpr   int TXR_BIST_CSR_DAT_SEL_OFFSET = 1;
        constexpr   int TXR_BIST_CSR_DAT_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TXR_BIST_CSR_START = 0x1;
        constexpr   int TXR_BIST_CSR_START_OFFSET = 0;
        constexpr   int TXR_BIST_CSR_START_RESET = 0x0;
        // Definitions for MPAT_CTL_Pg11_Pg13_rev0::TXR_BIST_DPTH
        constexpr  XDB::REG_ADDR_TYPE TXR_BIST_DPTH = 0x1208;
        constexpr   XDB::REG_MASK_TYPE TXR_BIST_DPTH_DEPTH = 0x3fffffff;
        constexpr   int TXR_BIST_DPTH_DEPTH_OFFSET = 0;
        constexpr   int TXR_BIST_DPTH_DEPTH_RESET = 0x3ffffff0;
        // Definitions for MPAT_CTL_Pg11_Pg13_rev0::TXR_BIST_EADR
        constexpr  XDB::REG_ADDR_TYPE TXR_BIST_EADR = 0x120c;
        constexpr   XDB::REG_MASK_TYPE TXR_BIST_EADR_ADDR = 0x3fffffff;
        constexpr   int TXR_BIST_EADR_ADDR_OFFSET = 0;
        constexpr   int TXR_BIST_EADR_ADDR_RESET = 0x0;
        // Definitions for MPAT_CTL_Pg11_Pg13_rev0::TXR_BIST_EDAT
        constexpr  XDB::REG_ADDR_TYPE TXR_BIST_EDAT = 0x1210;
        constexpr   XDB::REG_MASK_TYPE TXR_BIST_EDAT_BITS = 0xffffffff;
        constexpr   int TXR_BIST_EDAT_BITS_OFFSET = 0;
        constexpr   int TXR_BIST_EDAT_BITS_RESET = 0x0;
        // Definitions for MPAT_CTL_Pg11_Pg13_rev0::TXR_ERR
        constexpr  XDB::REG_ADDR_TYPE TXR_ERR = 0x1214;
        constexpr   XDB::REG_MASK_TYPE TXR_ERR_PLL_LCK = 0x10;
        constexpr   int TXR_ERR_PLL_LCK_OFFSET = 4;
        constexpr   int TXR_ERR_PLL_LCK_RESET = 0x0;
        // Definitions for MPAT_CTL_Pg11_Pg13_rev0::TXR_DIR_ADR
        constexpr  XDB::REG_ADDR_TYPE TXR_DIR_ADR = 0x1218;
        constexpr   XDB::REG_MASK_TYPE TXR_DIR_ADR_ADDR = 0x3fffffff;
        constexpr   int TXR_DIR_ADR_ADDR_OFFSET = 0;
        constexpr   int TXR_DIR_ADR_ADDR_RESET = 0x0;
        // Definitions for MPAT_CTL_Pg11_Pg13_rev0::TXR_DIR_DAT
        constexpr  XDB::REG_ADDR_TYPE TXR_DIR_DAT = 0x121c;
        constexpr   XDB::REG_MASK_TYPE TXR_DIR_DAT_BITS = 0xffffffff;
        constexpr   int TXR_DIR_DAT_BITS_OFFSET = 0;
        constexpr   int TXR_DIR_DAT_BITS_RESET = 0x0;
        // Definitions for MPAT_CTL_Pg11_Pg13_rev0::SEQ_DRP_ADR
        constexpr  XDB::REG_ADDR_TYPE SEQ_DRP_ADR = 0x1220;
        constexpr   XDB::REG_MASK_TYPE SEQ_DRP_ADR_ADR = 0x7f;
        constexpr   int SEQ_DRP_ADR_ADR_OFFSET = 0;
        constexpr   int SEQ_DRP_ADR_ADR_RESET = 0x0;
        // Definitions for MPAT_CTL_Pg11_Pg13_rev0::SEQ_DRP_DAT
        constexpr  XDB::REG_ADDR_TYPE SEQ_DRP_DAT = 0x1224;
        constexpr   XDB::REG_MASK_TYPE SEQ_DRP_DAT_MSK = 0xffff0000;
        constexpr   int SEQ_DRP_DAT_MSK_OFFSET = 16;
        constexpr   int SEQ_DRP_DAT_MSK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEQ_DRP_DAT_DAT = 0xffff;
        constexpr   int SEQ_DRP_DAT_DAT_OFFSET = 0;
        constexpr   int SEQ_DRP_DAT_DAT_RESET = 0x0;
        // Definitions for MPAT_CTL_Pg11_Pg13_rev0::MPAT_XADC_MEAS_CSR
        constexpr  XDB::REG_ADDR_TYPE MPAT_XADC_MEAS_CSR = 0x1228;
        constexpr   XDB::REG_MASK_TYPE MPAT_XADC_MEAS_CSR_CHAN_OUT = 0x1f0;
        constexpr   int MPAT_XADC_MEAS_CSR_CHAN_OUT_OFFSET = 4;
        constexpr   int MPAT_XADC_MEAS_CSR_CHAN_OUT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MPAT_XADC_MEAS_CSR_BUSY = 0x8;
        constexpr   int MPAT_XADC_MEAS_CSR_BUSY_OFFSET = 3;
        constexpr   int MPAT_XADC_MEAS_CSR_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MPAT_XADC_MEAS_CSR_EOS = 0x4;
        constexpr   int MPAT_XADC_MEAS_CSR_EOS_OFFSET = 2;
        constexpr   int MPAT_XADC_MEAS_CSR_EOS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MPAT_XADC_MEAS_CSR_EOC = 0x2;
        constexpr   int MPAT_XADC_MEAS_CSR_EOC_OFFSET = 1;
        constexpr   int MPAT_XADC_MEAS_CSR_EOC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MPAT_XADC_MEAS_CSR_START = 0x1;
        constexpr   int MPAT_XADC_MEAS_CSR_START_OFFSET = 0;
        constexpr   int MPAT_XADC_MEAS_CSR_START_RESET = 0x0;
        // Definitions for MPAT_CTL_Pg11_Pg13_rev0::MPAT_XADC_DRP_ADR
        constexpr  XDB::REG_ADDR_TYPE MPAT_XADC_DRP_ADR = 0x122c;
        constexpr   XDB::REG_MASK_TYPE MPAT_XADC_DRP_ADR_ADR = 0x7f;
        constexpr   int MPAT_XADC_DRP_ADR_ADR_OFFSET = 0;
        constexpr   int MPAT_XADC_DRP_ADR_ADR_RESET = 0x0;
        // Definitions for MPAT_CTL_Pg11_Pg13_rev0::MPAT_XADC_DRP_DAT
        constexpr  XDB::REG_ADDR_TYPE MPAT_XADC_DRP_DAT = 0x1230;
        constexpr   XDB::REG_MASK_TYPE MPAT_XADC_DRP_DAT_MSK = 0xffff0000;
        constexpr   int MPAT_XADC_DRP_DAT_MSK_OFFSET = 16;
        constexpr   int MPAT_XADC_DRP_DAT_MSK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MPAT_XADC_DRP_DAT_DAT = 0xffff;
        constexpr   int MPAT_XADC_DRP_DAT_DAT_OFFSET = 0;
        constexpr   int MPAT_XADC_DRP_DAT_DAT_RESET = 0x0;
        // Definitions for MPAT_CTL_Pg11_Pg13_rev0::TGEN_MOON_REF50_CNT
        constexpr  XDB::REG_ADDR_TYPE TGEN_MOON_REF50_CNT = 0x1234;
        constexpr   XDB::REG_MASK_TYPE TGEN_MOON_REF50_CNT_MSYNC_EN_WE = 0x80000000;
        constexpr   int TGEN_MOON_REF50_CNT_MSYNC_EN_WE_OFFSET = 31;
        constexpr   int TGEN_MOON_REF50_CNT_MSYNC_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TGEN_MOON_REF50_CNT_MSYNC_EN = 0x40000000;
        constexpr   int TGEN_MOON_REF50_CNT_MSYNC_EN_OFFSET = 30;
        constexpr   int TGEN_MOON_REF50_CNT_MSYNC_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TGEN_MOON_REF50_CNT_CVAL_WE = 0x10000;
        constexpr   int TGEN_MOON_REF50_CNT_CVAL_WE_OFFSET = 16;
        constexpr   int TGEN_MOON_REF50_CNT_CVAL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TGEN_MOON_REF50_CNT_CVAL = 0xffff;
        constexpr   int TGEN_MOON_REF50_CNT_CVAL_OFFSET = 0;
        constexpr   int TGEN_MOON_REF50_CNT_CVAL_RESET = 0x0;
        // Definitions for MPAT_CTL_Pg11_Pg13_rev0::TGEN_MOON_DDS_CNT
        constexpr  XDB::REG_ADDR_TYPE TGEN_MOON_DDS_CNT = 0x1238;
        constexpr   XDB::REG_MASK_TYPE TGEN_MOON_DDS_CNT_CVAL = 0xffff;
        constexpr   int TGEN_MOON_DDS_CNT_CVAL_OFFSET = 0;
        constexpr   int TGEN_MOON_DDS_CNT_CVAL_RESET = 0x0;
        // Definitions for MPAT_CTL_Pg11_Pg13_rev0::TGEN_MOON_CAL_CNT
        constexpr  XDB::REG_ADDR_TYPE TGEN_MOON_CAL_CNT = 0x123c;
        constexpr   XDB::REG_MASK_TYPE TGEN_MOON_CAL_CNT_CVAL = 0xffff;
        constexpr   int TGEN_MOON_CAL_CNT_CVAL_OFFSET = 0;
        constexpr   int TGEN_MOON_CAL_CNT_CVAL_RESET = 0x0;
        // Definitions for MPAT_CTL_Pg11_Pg13_rev0::TGEN_MOON_FAIL_CNT
        constexpr  XDB::REG_ADDR_TYPE TGEN_MOON_FAIL_CNT = 0x1240;
        constexpr   XDB::REG_MASK_TYPE TGEN_MOON_FAIL_CNT_FAIL_CLR = 0x80000000;
        constexpr   int TGEN_MOON_FAIL_CNT_FAIL_CLR_OFFSET = 31;
        constexpr   XDB::REG_MASK_TYPE TGEN_MOON_FAIL_CNT_FAIL_CNT = 0x7ff0000;
        constexpr   int TGEN_MOON_FAIL_CNT_FAIL_CNT_OFFSET = 16;
        constexpr   XDB::REG_MASK_TYPE TGEN_MOON_FAIL_CNT_BASE_CNT = 0x7ff;
        constexpr   int TGEN_MOON_FAIL_CNT_BASE_CNT_OFFSET = 0;
        // Definitions for MPAT_CTL_Pg11_Pg13_rev0::TGEN_CTL
        constexpr  XDB::REG_ADDR_TYPE TGEN_CTL = 0x1244;
        constexpr   XDB::REG_MASK_TYPE TGEN_CTL_TREF_EDGE_WE = 0x800000;
        constexpr   int TGEN_CTL_TREF_EDGE_WE_OFFSET = 23;
        constexpr   int TGEN_CTL_TREF_EDGE_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TGEN_CTL_TREF_EDGE = 0x400000;
        constexpr   int TGEN_CTL_TREF_EDGE_OFFSET = 22;
        constexpr   int TGEN_CTL_TREF_EDGE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TGEN_CTL_TREF_SEL_WE = 0x200000;
        constexpr   int TGEN_CTL_TREF_SEL_WE_OFFSET = 21;
        constexpr   int TGEN_CTL_TREF_SEL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TGEN_CTL_TREF_SEL = 0x100000;
        constexpr   int TGEN_CTL_TREF_SEL_OFFSET = 20;
        constexpr   int TGEN_CTL_TREF_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TGEN_CTL_TREF_C100_SEL_WE = 0x80000;
        constexpr   int TGEN_CTL_TREF_C100_SEL_WE_OFFSET = 19;
        constexpr   int TGEN_CTL_TREF_C100_SEL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TGEN_CTL_TREF_C100_SEL = 0x7e000;
        constexpr   int TGEN_CTL_TREF_C100_SEL_OFFSET = 13;
        constexpr   int TGEN_CTL_TREF_C100_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TGEN_CTL_T0_SYNC_SEL_WE = 0x1000;
        constexpr   int TGEN_CTL_T0_SYNC_SEL_WE_OFFSET = 12;
        constexpr   int TGEN_CTL_T0_SYNC_SEL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TGEN_CTL_T0_SYNC_SEL = 0xfc0;
        constexpr   int TGEN_CTL_T0_SYNC_SEL_OFFSET = 6;
        constexpr   int TGEN_CTL_T0_SYNC_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TGEN_CTL_SEQ_REF_CLK_IN_MSK = 0x20;
        constexpr   int TGEN_CTL_SEQ_REF_CLK_IN_MSK_OFFSET = 5;
        constexpr   int TGEN_CTL_SEQ_REF_CLK_IN_MSK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TGEN_CTL_PH_ADJ_LOOP_ERR = 0x10;
        constexpr   int TGEN_CTL_PH_ADJ_LOOP_ERR_OFFSET = 4;
        constexpr   int TGEN_CTL_PH_ADJ_LOOP_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TGEN_CTL_MOON_CTL_MSK = 0x8;
        constexpr   int TGEN_CTL_MOON_CTL_MSK_OFFSET = 3;
        constexpr   int TGEN_CTL_MOON_CTL_MSK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TGEN_CTL_PH_ADJ_LOOP_STAT = 0x4;
        constexpr   int TGEN_CTL_PH_ADJ_LOOP_STAT_OFFSET = 2;
        constexpr   int TGEN_CTL_PH_ADJ_LOOP_STAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TGEN_CTL_PH_ADJ_LOOP_EN_WE = 0x2;
        constexpr   int TGEN_CTL_PH_ADJ_LOOP_EN_WE_OFFSET = 1;
        constexpr   int TGEN_CTL_PH_ADJ_LOOP_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TGEN_CTL_PH_ADJ_LOOP_EN = 0x1;
        constexpr   int TGEN_CTL_PH_ADJ_LOOP_EN_OFFSET = 0;
        constexpr   int TGEN_CTL_PH_ADJ_LOOP_EN_RESET = 0x0;
        // Definitions for MPAT_CTL_Pg11_Pg13_rev0::SEQ_CLK_CSR
        constexpr  XDB::REG_ADDR_TYPE SEQ_CLK_CSR = 0x1248;
        constexpr   XDB::REG_MASK_TYPE SEQ_CLK_CSR_SCLK_DET = 0x40000000;
        constexpr   int SEQ_CLK_CSR_SCLK_DET_OFFSET = 30;
        constexpr   int SEQ_CLK_CSR_SCLK_DET_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEQ_CLK_CSR_CNT_RB = 0x3fff8000;
        constexpr   int SEQ_CLK_CSR_CNT_RB_OFFSET = 15;
        constexpr   int SEQ_CLK_CSR_CNT_RB_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEQ_CLK_CSR_WINDOW_WE = 0x4000;
        constexpr   int SEQ_CLK_CSR_WINDOW_WE_OFFSET = 14;
        constexpr   int SEQ_CLK_CSR_WINDOW_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEQ_CLK_CSR_WINDOW = 0x3ffe;
        constexpr   int SEQ_CLK_CSR_WINDOW_OFFSET = 1;
        constexpr   int SEQ_CLK_CSR_WINDOW_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SEQ_CLK_CSR_CNT_EN = 0x1;
        constexpr   int SEQ_CLK_CSR_CNT_EN_OFFSET = 0;
        constexpr   int SEQ_CLK_CSR_CNT_EN_RESET = 0x0;
        // Definitions for MPAT_CTL_Pg11_Pg13_rev0::TGEN_MOON_TREF_CNT
        constexpr  XDB::REG_ADDR_TYPE TGEN_MOON_TREF_CNT = 0x124c;
        constexpr   XDB::REG_MASK_TYPE TGEN_MOON_TREF_CNT_ALT_SEL = 0x10000;
        constexpr   int TGEN_MOON_TREF_CNT_ALT_SEL_OFFSET = 16;
        constexpr   int TGEN_MOON_TREF_CNT_ALT_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TGEN_MOON_TREF_CNT_CVAL = 0xffff;
        constexpr   int TGEN_MOON_TREF_CNT_CVAL_OFFSET = 0;
        constexpr   int TGEN_MOON_TREF_CNT_CVAL_RESET = 0x0;
        // Definitions for MPAT_CTL_Pg11_Pg13_rev0::TXR_PI_FRC
        constexpr  XDB::REG_ADDR_TYPE TXR_PI_FRC = 0x1250;
        constexpr   XDB::REG_MASK_TYPE TXR_PI_FRC_FRC_WE = 0x80000000;
        constexpr   int TXR_PI_FRC_FRC_WE_OFFSET = 31;
        constexpr   int TXR_PI_FRC_FRC_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TXR_PI_FRC_FRC = 0x40000000;
        constexpr   int TXR_PI_FRC_FRC_OFFSET = 30;
        constexpr   int TXR_PI_FRC_FRC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TXR_PI_FRC_INDX_WE = 0x10000000;
        constexpr   int TXR_PI_FRC_INDX_WE_OFFSET = 28;
        constexpr   int TXR_PI_FRC_INDX_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TXR_PI_FRC_INDX = 0xf000000;
        constexpr   int TXR_PI_FRC_INDX_OFFSET = 24;
        constexpr   int TXR_PI_FRC_INDX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TXR_PI_FRC_RDAT = 0x3f000;
        constexpr   int TXR_PI_FRC_RDAT_OFFSET = 12;
        constexpr   XDB::REG_MASK_TYPE TXR_PI_FRC_WDAT_WE = 0x400;
        constexpr   int TXR_PI_FRC_WDAT_WE_OFFSET = 10;
        constexpr   int TXR_PI_FRC_WDAT_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TXR_PI_FRC_WDAT = 0x3f0;
        constexpr   int TXR_PI_FRC_WDAT_OFFSET = 4;
        constexpr   int TXR_PI_FRC_WDAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TXR_PI_FRC_WREN_WE = 0x8;
        constexpr   int TXR_PI_FRC_WREN_WE_OFFSET = 3;
        constexpr   int TXR_PI_FRC_WREN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TXR_PI_FRC_WREN = 0x4;
        constexpr   int TXR_PI_FRC_WREN_OFFSET = 2;
        constexpr   int TXR_PI_FRC_WREN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TXR_PI_FRC_RDEN_WE = 0x2;
        constexpr   int TXR_PI_FRC_RDEN_WE_OFFSET = 1;
        constexpr   int TXR_PI_FRC_RDEN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TXR_PI_FRC_RDEN = 0x1;
        constexpr   int TXR_PI_FRC_RDEN_OFFSET = 0;
        constexpr   int TXR_PI_FRC_RDEN_RESET = 0x1;
        // Definitions for MPAT_CTL_Pg11_Pg13_rev0::PE_TX_FRC
        constexpr  XDB::REG_ADDR_TYPE PE_TX_FRC = 0x1300;
        XDB__REG_STRING_TYPE  PE_TX_FRC_RESOURCES = "0-83";
        constexpr   XDB::REG_MASK_TYPE PE_TX_FRC_DAT = 0x3;
        constexpr   int PE_TX_FRC_DAT_OFFSET = 0;
        constexpr   int PE_TX_FRC_DAT_RESET = 0x0;
        // Definitions for MPAT_CTL_Pg11_Pg13_rev0::PE_TXEN_FRC
        constexpr  XDB::REG_ADDR_TYPE PE_TXEN_FRC = 0x1304;
        XDB__REG_STRING_TYPE  PE_TXEN_FRC_RESOURCES = "0,10,12,22,24,34,36,46,48,58,60,70,72,82";
        constexpr   XDB::REG_MASK_TYPE PE_TXEN_FRC_DAT = 0x3;
        constexpr   int PE_TXEN_FRC_DAT_OFFSET = 0;
        constexpr   int PE_TXEN_FRC_DAT_RESET = 0x0;
        // Definitions for MPAT_CTL_Pg11_Pg13_rev0::PE_TX_FRC_MODE
        constexpr  XDB::REG_ADDR_TYPE PE_TX_FRC_MODE = 0x1308;
        constexpr   XDB::REG_MASK_TYPE PE_TX_FRC_MODE_DISABLE = 0x2;
        constexpr   int PE_TX_FRC_MODE_DISABLE_OFFSET = 1;
        constexpr   int PE_TX_FRC_MODE_DISABLE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_TX_FRC_MODE_SEL = 0x1;
        constexpr   int PE_TX_FRC_MODE_SEL_OFFSET = 0;
        constexpr   int PE_TX_FRC_MODE_SEL_RESET = 0x0;
        // Definitions for MPAT_CTL_Pg11_Pg13_rev0::PE_RX_RB
        constexpr  XDB::REG_ADDR_TYPE PE_RX_RB = 0x130c;
        XDB__REG_STRING_TYPE  PE_RX_RB_RESOURCES = "0-8,10,12-20,22,24-32,34,36-44,46,48-56,58,60-70,72-82";
        constexpr   XDB::REG_MASK_TYPE PE_RX_RB_RX = 0xff;
        constexpr   int PE_RX_RB_RX_OFFSET = 0;
        // Definitions for MPAT_CTL_Pg11_Pg13_rev0::PE_ALIGN_CSR
        constexpr  XDB::REG_ADDR_TYPE PE_ALIGN_CSR = 0x1310;
        XDB__REG_STRING_TYPE  PE_ALIGN_CSR_RESOURCES = "0,12..83";
        constexpr   XDB::REG_MASK_TYPE PE_ALIGN_CSR_DLY_RB = 0xfff00000;
        constexpr   int PE_ALIGN_CSR_DLY_RB_OFFSET = 20;
        constexpr   XDB::REG_MASK_TYPE PE_ALIGN_CSR_ERR_BUSY = 0x80000;
        constexpr   int PE_ALIGN_CSR_ERR_BUSY_OFFSET = 19;
        constexpr   int PE_ALIGN_CSR_ERR_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_ALIGN_CSR_ERR_SETUP = 0x40000;
        constexpr   int PE_ALIGN_CSR_ERR_SETUP_OFFSET = 18;
        constexpr   int PE_ALIGN_CSR_ERR_SETUP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_ALIGN_CSR_ERR_STEP = 0x38000;
        constexpr   int PE_ALIGN_CSR_ERR_STEP_OFFSET = 15;
        constexpr   int PE_ALIGN_CSR_ERR_STEP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_ALIGN_CSR_FRC_RST = 0x4000;
        constexpr   int PE_ALIGN_CSR_FRC_RST_OFFSET = 14;
        constexpr   int PE_ALIGN_CSR_FRC_RST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_ALIGN_CSR_IDLE = 0x2000;
        constexpr   int PE_ALIGN_CSR_IDLE_OFFSET = 13;
        constexpr   int PE_ALIGN_CSR_IDLE_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE PE_ALIGN_CSR_FRC_ALIGN = 0x1000;
        constexpr   int PE_ALIGN_CSR_FRC_ALIGN_OFFSET = 12;
        constexpr   int PE_ALIGN_CSR_FRC_ALIGN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_ALIGN_CSR_FRC_SEQBSY_WE = 0x800;
        constexpr   int PE_ALIGN_CSR_FRC_SEQBSY_WE_OFFSET = 11;
        constexpr   int PE_ALIGN_CSR_FRC_SEQBSY_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_ALIGN_CSR_FRC_SEQBSY = 0x400;
        constexpr   int PE_ALIGN_CSR_FRC_SEQBSY_OFFSET = 10;
        constexpr   int PE_ALIGN_CSR_FRC_SEQBSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_ALIGN_CSR_UI_OS_WE = 0x200;
        constexpr   int PE_ALIGN_CSR_UI_OS_WE_OFFSET = 9;
        constexpr   int PE_ALIGN_CSR_UI_OS_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_ALIGN_CSR_UI_OS = 0x100;
        constexpr   int PE_ALIGN_CSR_UI_OS_OFFSET = 8;
        constexpr   int PE_ALIGN_CSR_UI_OS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_ALIGN_CSR_SLV_SEL_WE = 0x80;
        constexpr   int PE_ALIGN_CSR_SLV_SEL_WE_OFFSET = 7;
        constexpr   int PE_ALIGN_CSR_SLV_SEL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_ALIGN_CSR_SLV_SEL = 0x70;
        constexpr   int PE_ALIGN_CSR_SLV_SEL_OFFSET = 4;
        constexpr   int PE_ALIGN_CSR_SLV_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_ALIGN_CSR_CTL_WE = 0x8;
        constexpr   int PE_ALIGN_CSR_CTL_WE_OFFSET = 3;
        constexpr   int PE_ALIGN_CSR_CTL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_ALIGN_CSR_CTL = 0x4;
        constexpr   int PE_ALIGN_CSR_CTL_OFFSET = 2;
        constexpr   int PE_ALIGN_CSR_CTL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_ALIGN_CSR_EN_WE = 0x2;
        constexpr   int PE_ALIGN_CSR_EN_WE_OFFSET = 1;
        constexpr   int PE_ALIGN_CSR_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_ALIGN_CSR_EN = 0x1;
        constexpr   int PE_ALIGN_CSR_EN_OFFSET = 0;
        constexpr   int PE_ALIGN_CSR_EN_RESET = 0x0;
        // Definitions for MPAT_CTL_Pg11_Pg13_rev0::PE_ALIGN_STEPS
        constexpr  XDB::REG_ADDR_TYPE PE_ALIGN_STEPS = 0x1314;
        XDB__REG_STRING_TYPE  PE_ALIGN_STEPS_RESOURCES = "0,12..83";
        constexpr   XDB::REG_MASK_TYPE PE_ALIGN_STEPS_BIG_WE = 0x4000000;
        constexpr   int PE_ALIGN_STEPS_BIG_WE_OFFSET = 26;
        constexpr   int PE_ALIGN_STEPS_BIG_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_ALIGN_STEPS_BIG = 0x3ff8000;
        constexpr   int PE_ALIGN_STEPS_BIG_OFFSET = 15;
        constexpr   int PE_ALIGN_STEPS_BIG_RESET = 0x100;
        constexpr   XDB::REG_MASK_TYPE PE_ALIGN_STEPS_MED_WE = 0x4000;
        constexpr   int PE_ALIGN_STEPS_MED_WE_OFFSET = 14;
        constexpr   int PE_ALIGN_STEPS_MED_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_ALIGN_STEPS_MED = 0x3fc0;
        constexpr   int PE_ALIGN_STEPS_MED_OFFSET = 6;
        constexpr   int PE_ALIGN_STEPS_MED_RESET = 0x20;
        constexpr   XDB::REG_MASK_TYPE PE_ALIGN_STEPS_SM_WE = 0x20;
        constexpr   int PE_ALIGN_STEPS_SM_WE_OFFSET = 5;
        constexpr   int PE_ALIGN_STEPS_SM_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_ALIGN_STEPS_SM = 0x1f;
        constexpr   int PE_ALIGN_STEPS_SM_OFFSET = 0;
        constexpr   int PE_ALIGN_STEPS_SM_RESET = 0x4;
        // Definitions for MPAT_CTL_Pg11_Pg13_rev0::PE_ALIGN_STEP_CNTS
        constexpr  XDB::REG_ADDR_TYPE PE_ALIGN_STEP_CNTS = 0x131c;
        XDB__REG_STRING_TYPE  PE_ALIGN_STEP_CNTS_RESOURCES = "0,12..83";
        constexpr   XDB::REG_MASK_TYPE PE_ALIGN_STEP_CNTS_BIG = 0xf00;
        constexpr   int PE_ALIGN_STEP_CNTS_BIG_OFFSET = 8;
        constexpr   int PE_ALIGN_STEP_CNTS_BIG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_ALIGN_STEP_CNTS_MED = 0xf0;
        constexpr   int PE_ALIGN_STEP_CNTS_MED_OFFSET = 4;
        constexpr   int PE_ALIGN_STEP_CNTS_MED_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_ALIGN_STEP_CNTS_SM = 0xf;
        constexpr   int PE_ALIGN_STEP_CNTS_SM_OFFSET = 0;
        constexpr   int PE_ALIGN_STEP_CNTS_SM_RESET = 0x0;
        // Definitions for MPAT_CTL_Pg11_Pg13_rev0::PE_FIFO_DLY_TST
        constexpr  XDB::REG_ADDR_TYPE PE_FIFO_DLY_TST = 0x1328;
        XDB__REG_STRING_TYPE  PE_FIFO_DLY_TST_RESOURCES = "0,10,12,22,24,34,36,46,48,58,60,69,70,72,81,82";
        constexpr   XDB::REG_MASK_TYPE PE_FIFO_DLY_TST_PHASE_WE = 0x4000;
        constexpr   int PE_FIFO_DLY_TST_PHASE_WE_OFFSET = 14;
        constexpr   XDB::REG_MASK_TYPE PE_FIFO_DLY_TST_PHASE = 0x3e00;
        constexpr   int PE_FIFO_DLY_TST_PHASE_OFFSET = 9;
        constexpr   int PE_FIFO_DLY_TST_PHASE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_FIFO_DLY_TST_EDGE_F = 0x100;
        constexpr   int PE_FIFO_DLY_TST_EDGE_F_OFFSET = 8;
        constexpr   XDB::REG_MASK_TYPE PE_FIFO_DLY_TST_EDGE_R = 0x80;
        constexpr   int PE_FIFO_DLY_TST_EDGE_R_OFFSET = 7;
        constexpr   XDB::REG_MASK_TYPE PE_FIFO_DLY_TST_UI_SEL_WE = 0x40;
        constexpr   int PE_FIFO_DLY_TST_UI_SEL_WE_OFFSET = 6;
        constexpr   XDB::REG_MASK_TYPE PE_FIFO_DLY_TST_UI_SEL = 0x3c;
        constexpr   int PE_FIFO_DLY_TST_UI_SEL_OFFSET = 2;
        constexpr   int PE_FIFO_DLY_TST_UI_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_FIFO_DLY_TST_STRT_WE = 0x2;
        constexpr   int PE_FIFO_DLY_TST_STRT_WE_OFFSET = 1;
        constexpr   XDB::REG_MASK_TYPE PE_FIFO_DLY_TST_STRT = 0x1;
        constexpr   int PE_FIFO_DLY_TST_STRT_OFFSET = 0;
        constexpr   int PE_FIFO_DLY_TST_STRT_RESET = 0x0;
        // Definitions for MPAT_CTL_Pg11_Pg13_rev0::PE_TX_PHASE
        constexpr  XDB::REG_ADDR_TYPE PE_TX_PHASE = 0x132c;
        XDB__REG_STRING_TYPE  PE_TX_PHASE_RESOURCES = "0,10,12,22,24,34,36,46,48,58,60,69,70,72,81,82";
        constexpr   XDB::REG_MASK_TYPE PE_TX_PHASE_CARRY = 0x10000;
        constexpr   int PE_TX_PHASE_CARRY_OFFSET = 16;
        constexpr   XDB::REG_MASK_TYPE PE_TX_PHASE_ACT = 0x3f00;
        constexpr   int PE_TX_PHASE_ACT_OFFSET = 8;
        constexpr   int PE_TX_PHASE_ACT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_TX_PHASE_VAL = 0x3f;
        constexpr   int PE_TX_PHASE_VAL_OFFSET = 0;
        constexpr   int PE_TX_PHASE_VAL_RESET = 0x0;
        // Definitions for MPAT_CTL_Pg11_Pg13_rev0::PE_TX_BIT_SHIFT
        constexpr  XDB::REG_ADDR_TYPE PE_TX_BIT_SHIFT = 0x1330;
        XDB__REG_STRING_TYPE  PE_TX_BIT_SHIFT_RESOURCES = "0,10,12,22,24,34,36,46,48,58,60,69,70,72,81,82";
        constexpr   XDB::REG_MASK_TYPE PE_TX_BIT_SHIFT_ACT = 0x7f00;
        constexpr   int PE_TX_BIT_SHIFT_ACT_OFFSET = 8;
        constexpr   int PE_TX_BIT_SHIFT_ACT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_TX_BIT_SHIFT_VAL = 0x1f;
        constexpr   int PE_TX_BIT_SHIFT_VAL_OFFSET = 0;
        constexpr   int PE_TX_BIT_SHIFT_VAL_RESET = 0x0;
        // Definitions for MPAT_CTL_Pg11_Pg13_rev0::PE_RX_PHASE
        constexpr  XDB::REG_ADDR_TYPE PE_RX_PHASE = 0x134c;
        XDB__REG_STRING_TYPE  PE_RX_PHASE_RESOURCES = "0,10,12,22,24,34,36,46,48,58,60,68,72,80";
        constexpr   XDB::REG_MASK_TYPE PE_RX_PHASE_CARRY = 0x30000;
        constexpr   int PE_RX_PHASE_CARRY_OFFSET = 16;
        constexpr   XDB::REG_MASK_TYPE PE_RX_PHASE_ACT = 0x3f00;
        constexpr   int PE_RX_PHASE_ACT_OFFSET = 8;
        constexpr   int PE_RX_PHASE_ACT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_RX_PHASE_VAL = 0x3f;
        constexpr   int PE_RX_PHASE_VAL_OFFSET = 0;
        constexpr   int PE_RX_PHASE_VAL_RESET = 0x0;
        // Definitions for MPAT_CTL_Pg11_Pg13_rev0::PE_RX_BIT_SHIFT
        constexpr  XDB::REG_ADDR_TYPE PE_RX_BIT_SHIFT = 0x1350;
        XDB__REG_STRING_TYPE  PE_RX_BIT_SHIFT_RESOURCES = "0,10,12,22,24,34,36,46,48,58,60,68,72,80";
        constexpr   XDB::REG_MASK_TYPE PE_RX_BIT_SHIFT_ACT = 0x7f00;
        constexpr   int PE_RX_BIT_SHIFT_ACT_OFFSET = 8;
        constexpr   int PE_RX_BIT_SHIFT_ACT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_RX_BIT_SHIFT_VAL = 0x1f;
        constexpr   int PE_RX_BIT_SHIFT_VAL_OFFSET = 0;
        constexpr   int PE_RX_BIT_SHIFT_VAL_RESET = 0x0;
        // Definitions for MPAT_CTL_Pg11_Pg13_rev0::PE_RX_PHASE_SHIFT
        constexpr  XDB::REG_ADDR_TYPE PE_RX_PHASE_SHIFT = 0x1334;
        XDB__REG_STRING_TYPE  PE_RX_PHASE_SHIFT_RESOURCES = "0,10,12,22,24,34,36,46,48,58,60,68,72,80";
        constexpr   XDB::REG_MASK_TYPE PE_RX_PHASE_SHIFT_HALFUI_WE = 0x2;
        constexpr   int PE_RX_PHASE_SHIFT_HALFUI_WE_OFFSET = 1;
        constexpr   int PE_RX_PHASE_SHIFT_HALFUI_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_RX_PHASE_SHIFT_HALFUI = 0x1;
        constexpr   int PE_RX_PHASE_SHIFT_HALFUI_OFFSET = 0;
        constexpr   int PE_RX_PHASE_SHIFT_HALFUI_RESET = 0x0;
        // Definitions for MPAT_CTL_Pg11_Pg13_rev0::VAR200_CLKDIV
        constexpr  XDB::REG_ADDR_TYPE VAR200_CLKDIV = 0x1354;
        constexpr   XDB::REG_MASK_TYPE VAR200_CLKDIV_DAT = 0xfffffff0;
        constexpr   int VAR200_CLKDIV_DAT_OFFSET = 4;
        constexpr   int VAR200_CLKDIV_DAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VAR200_CLKDIV_ADR = 0xf;
        constexpr   int VAR200_CLKDIV_ADR_OFFSET = 0;
        constexpr   int VAR200_CLKDIV_ADR_RESET = 0x0;
        // Definitions for MPAT_CTL_Pg11_Pg13_rev0::FIX200_CLKDIV
        constexpr  XDB::REG_ADDR_TYPE FIX200_CLKDIV = 0x1358;
        constexpr   XDB::REG_MASK_TYPE FIX200_CLKDIV_DAT = 0xfffffff0;
        constexpr   int FIX200_CLKDIV_DAT_OFFSET = 4;
        constexpr   int FIX200_CLKDIV_DAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FIX200_CLKDIV_ADR = 0xf;
        constexpr   int FIX200_CLKDIV_ADR_OFFSET = 0;
        constexpr   int FIX200_CLKDIV_ADR_RESET = 0x0;
        // Definitions for MPAT_CTL_Pg11_Pg13_rev0::RATE_CLKDIV
        constexpr  XDB::REG_ADDR_TYPE RATE_CLKDIV = 0x135c;
        constexpr   XDB::REG_MASK_TYPE RATE_CLKDIV_DAT = 0xfffffff0;
        constexpr   int RATE_CLKDIV_DAT_OFFSET = 4;
        constexpr   int RATE_CLKDIV_DAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RATE_CLKDIV_ADR = 0xf;
        constexpr   int RATE_CLKDIV_ADR_OFFSET = 0;
        constexpr   int RATE_CLKDIV_ADR_RESET = 0x0;
        // Definitions for MPAT_CTL_Pg11_Pg13_rev0::CLKDIV_CTL
        constexpr  XDB::REG_ADDR_TYPE CLKDIV_CTL = 0x1360;
        constexpr   XDB::REG_MASK_TYPE CLKDIV_CTL_VAR200_SYNC = 0x4;
        constexpr   int CLKDIV_CTL_VAR200_SYNC_OFFSET = 2;
        constexpr   int CLKDIV_CTL_VAR200_SYNC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CLKDIV_CTL_FIX200_SYNC = 0x2;
        constexpr   int CLKDIV_CTL_FIX200_SYNC_OFFSET = 1;
        constexpr   int CLKDIV_CTL_FIX200_SYNC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CLKDIV_CTL_RATE_SYNC = 0x1;
        constexpr   int CLKDIV_CTL_RATE_SYNC_OFFSET = 0;
        constexpr   int CLKDIV_CTL_RATE_SYNC_RESET = 0x0;
        // Definitions for MPAT_CTL_Pg11_Pg13_rev0::TREF_CTL
        constexpr  XDB::REG_ADDR_TYPE TREF_CTL = 0x1364;
        constexpr   XDB::REG_MASK_TYPE TREF_CTL_XDLY_WE = 0x8;
        constexpr   int TREF_CTL_XDLY_WE_OFFSET = 3;
        constexpr   XDB::REG_MASK_TYPE TREF_CTL_XDLY = 0x4;
        constexpr   int TREF_CTL_XDLY_OFFSET = 2;
        constexpr   int TREF_CTL_XDLY_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE TREF_CTL_SEL_WE = 0x2;
        constexpr   int TREF_CTL_SEL_WE_OFFSET = 1;
        constexpr   XDB::REG_MASK_TYPE TREF_CTL_SEL = 0x1;
        constexpr   int TREF_CTL_SEL_OFFSET = 0;
        constexpr   int TREF_CTL_SEL_RESET = 0x0;
        // Definitions for MPAT_CTL_Pg11_Pg13_rev0::TREF_CLK_DLY
        constexpr  XDB::REG_ADDR_TYPE TREF_CLK_DLY = 0x1374;
        constexpr   XDB::REG_MASK_TYPE TREF_CLK_DLY_COR_VAL = 0x3ff0000;
        constexpr   int TREF_CLK_DLY_COR_VAL_OFFSET = 16;
        constexpr   int TREF_CLK_DLY_COR_VAL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TREF_CLK_DLY_VAL = 0x3ff;
        constexpr   int TREF_CLK_DLY_VAL_OFFSET = 0;
        constexpr   int TREF_CLK_DLY_VAL_RESET = 0x0;
        // Definitions for MPAT_CTL_Pg11_Pg13_rev0::TREF_DLY_GAIN
        constexpr  XDB::REG_ADDR_TYPE TREF_DLY_GAIN = 0x1380;
        constexpr   XDB::REG_MASK_TYPE TREF_DLY_GAIN_CALDAT = 0xffff;
        constexpr   int TREF_DLY_GAIN_CALDAT_OFFSET = 0;
        constexpr   int TREF_DLY_GAIN_CALDAT_RESET = 0x8000;
        XDB__REG_STRING_TYPE TREF_DLY_GAIN_CALDAT_MODE = "Straight";
        XDB__REG_STRING_TYPE TREF_DLY_GAIN_CALDAT_RANGE[] = {"GAIN_2.0", 0};
        constexpr   double TREF_DLY_GAIN_CALDAT_LSB = 30.517578125e-6;
        // Definitions for MPAT_CTL_Pg11_Pg13_rev0::TREF_DLY_OS
        constexpr  XDB::REG_ADDR_TYPE TREF_DLY_OS = 0x1384;
        constexpr   XDB::REG_MASK_TYPE TREF_DLY_OS_CALDAT = 0x3ff;
        constexpr   int TREF_DLY_OS_CALDAT_OFFSET = 0;
        constexpr   int TREF_DLY_OS_CALDAT_RESET = 0x0;
        XDB__REG_STRING_TYPE TREF_DLY_OS_CALDAT_MODE = "Straight";
        XDB__REG_STRING_TYPE TREF_DLY_OS_CALDAT_RANGE[] = {"OS_5000ps", 0};
        constexpr   double TREF_DLY_OS_CALDAT_LSB = 5e-12;
        // Definitions for MPAT_CTL_Pg11_Pg13_rev0::PE_CAL_CTL
        constexpr  XDB::REG_ADDR_TYPE PE_CAL_CTL = 0x1388;
        XDB__REG_STRING_TYPE  PE_CAL_CTL_RESOURCES = "0,10,12,22,24,34,36,46,48,58,60,69,70,72,81,82";
        constexpr   XDB::REG_MASK_TYPE PE_CAL_CTL_CH_INV_WE = 0x8000000;
        constexpr   int PE_CAL_CTL_CH_INV_WE_OFFSET = 27;
        constexpr   int PE_CAL_CTL_CH_INV_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CAL_CTL_CH_INV = 0x7ff8000;
        constexpr   int PE_CAL_CTL_CH_INV_OFFSET = 15;
        constexpr   int PE_CAL_CTL_CH_INV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CAL_CTL_CMP_SEL_WE = 0x4000;
        constexpr   int PE_CAL_CTL_CMP_SEL_WE_OFFSET = 14;
        constexpr   int PE_CAL_CTL_CMP_SEL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CAL_CTL_CMP_SEL = 0x2000;
        constexpr   int PE_CAL_CTL_CMP_SEL_OFFSET = 13;
        constexpr   int PE_CAL_CTL_CMP_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CAL_CTL_CH_EN_WE = 0x1000;
        constexpr   int PE_CAL_CTL_CH_EN_WE_OFFSET = 12;
        constexpr   int PE_CAL_CTL_CH_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CAL_CTL_CH_EN = 0xfff;
        constexpr   int PE_CAL_CTL_CH_EN_OFFSET = 0;
        constexpr   int PE_CAL_CTL_CH_EN_RESET = 0x0;
        // Definitions for MPAT_CTL_Pg11_Pg13_rev0::PE_CAL_FAIL_CNT
        constexpr  XDB::REG_ADDR_TYPE PE_CAL_FAIL_CNT = 0x138c;
        XDB__REG_STRING_TYPE  PE_CAL_FAIL_CNT_RESOURCES = "0,10,12,22,24,34,36,46,48,58,60,69,70,72,81,82";
        constexpr   XDB::REG_MASK_TYPE PE_CAL_FAIL_CNT_FAIL_CNT = 0xfffc00;
        constexpr   int PE_CAL_FAIL_CNT_FAIL_CNT_OFFSET = 10;
        constexpr   int PE_CAL_FAIL_CNT_FAIL_CNT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CAL_FAIL_CNT_BASE_CNT_WE = 0x200;
        constexpr   int PE_CAL_FAIL_CNT_BASE_CNT_WE_OFFSET = 9;
        constexpr   int PE_CAL_FAIL_CNT_BASE_CNT_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CAL_FAIL_CNT_BASE_CNT = 0xfe;
        constexpr   int PE_CAL_FAIL_CNT_BASE_CNT_OFFSET = 1;
        constexpr   int PE_CAL_FAIL_CNT_BASE_CNT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CAL_FAIL_CNT_CNT_EN = 0x1;
        constexpr   int PE_CAL_FAIL_CNT_CNT_EN_OFFSET = 0;
        constexpr   int PE_CAL_FAIL_CNT_CNT_EN_RESET = 0x0;
        // Definitions for MPAT_CTL_Pg11_Pg13_rev0::TX_LATENCY
        constexpr  XDB::REG_ADDR_TYPE TX_LATENCY = 0x1394;
        constexpr   XDB::REG_MASK_TYPE TX_LATENCY_ACT = 0x1ff0000;
        constexpr   int TX_LATENCY_ACT_OFFSET = 16;
        constexpr   int TX_LATENCY_ACT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TX_LATENCY_VAL = 0xffff;
        constexpr   int TX_LATENCY_VAL_OFFSET = 0;
        constexpr   int TX_LATENCY_VAL_RESET = 0x0;
        // Definitions for MPAT_CTL_Pg11_Pg13_rev0::RX_LATENCY
        constexpr  XDB::REG_ADDR_TYPE RX_LATENCY = 0x1344;
        constexpr   XDB::REG_MASK_TYPE RX_LATENCY_ACT = 0xff;
        constexpr   int RX_LATENCY_ACT_OFFSET = 0;
        constexpr   int RX_LATENCY_ACT_RESET = 0x1;
        // Definitions for MPAT_CTL_Pg11_Pg13_rev0::PAT_START_PM
        constexpr  XDB::REG_ADDR_TYPE PAT_START_PM = 0x1398;
        constexpr   XDB::REG_MASK_TYPE PAT_START_PM_DLY = 0xffff;
        constexpr   int PAT_START_PM_DLY_OFFSET = 0;
        constexpr   int PAT_START_PM_DLY_RESET = 0x0;
        // Definitions for MPAT_CTL_Pg11_Pg13_rev0::PAT_START_MOON_CNT
        constexpr  XDB::REG_ADDR_TYPE PAT_START_MOON_CNT = 0x139c;
        constexpr   XDB::REG_MASK_TYPE PAT_START_MOON_CNT_MSYNC_EN_WE = 0x80000000;
        constexpr   int PAT_START_MOON_CNT_MSYNC_EN_WE_OFFSET = 31;
        constexpr   int PAT_START_MOON_CNT_MSYNC_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PAT_START_MOON_CNT_MSYNC_EN = 0x40000000;
        constexpr   int PAT_START_MOON_CNT_MSYNC_EN_OFFSET = 30;
        constexpr   int PAT_START_MOON_CNT_MSYNC_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PAT_START_MOON_CNT_VAL = 0xfffff;
        constexpr   int PAT_START_MOON_CNT_VAL_OFFSET = 0;
        constexpr   int PAT_START_MOON_CNT_VAL_RESET = 0x0;
        // Definitions for MPAT_CTL_Pg11_Pg13_rev0::STARTUP_DLY
        constexpr  XDB::REG_ADDR_TYPE STARTUP_DLY = 0x13a0;
        constexpr   XDB::REG_MASK_TYPE STARTUP_DLY_VAL = 0x3ffff;
        constexpr   int STARTUP_DLY_VAL_OFFSET = 0;
        constexpr   int STARTUP_DLY_VAL_RESET = 0x0;
        // Definitions for MPAT_CTL_Pg11_Pg13_rev0::T0_OFFSET_CM
        constexpr  XDB::REG_ADDR_TYPE T0_OFFSET_CM = 0x13a4;
        constexpr   XDB::REG_MASK_TYPE T0_OFFSET_CM_VAL = 0xffff;
        constexpr   int T0_OFFSET_CM_VAL_OFFSET = 0;
        constexpr   int T0_OFFSET_CM_VAL_RESET = 0x0;
        // Definitions for MPAT_CTL_Pg11_Pg13_rev0::TX_T0_OFFSET_PE
        constexpr  XDB::REG_ADDR_TYPE TX_T0_OFFSET_PE = 0x13a8;
        XDB__REG_STRING_TYPE  TX_T0_OFFSET_PE_RESOURCES = "0,10,12,22,24,34,36,46,48,58,60,70,72,82";
        constexpr   XDB::REG_MASK_TYPE TX_T0_OFFSET_PE_VAL = 0x1fff;
        constexpr   int TX_T0_OFFSET_PE_VAL_OFFSET = 0;
        constexpr   int TX_T0_OFFSET_PE_VAL_RESET = 0x0;
        // Definitions for MPAT_CTL_Pg11_Pg13_rev0::RX_T0_OFFSET_CM
        constexpr  XDB::REG_ADDR_TYPE RX_T0_OFFSET_CM = 0x13ac;
        constexpr   XDB::REG_MASK_TYPE RX_T0_OFFSET_CM_VAL = 0xffff;
        constexpr   int RX_T0_OFFSET_CM_VAL_OFFSET = 0;
        constexpr   int RX_T0_OFFSET_CM_VAL_RESET = 0x0;
        // Definitions for MPAT_CTL_Pg11_Pg13_rev0::RX_T0_OFFSET_PE
        constexpr  XDB::REG_ADDR_TYPE RX_T0_OFFSET_PE = 0x13b0;
        XDB__REG_STRING_TYPE  RX_T0_OFFSET_PE_RESOURCES = "0,12..83";
        constexpr   XDB::REG_MASK_TYPE RX_T0_OFFSET_PE_VAL = 0x1fff;
        constexpr   int RX_T0_OFFSET_PE_VAL_OFFSET = 0;
        constexpr   int RX_T0_OFFSET_PE_VAL_RESET = 0x0;
        // Definitions for MPAT_CTL_Pg11_Pg13_rev0::TX_CLK_DLY_OS
        constexpr  XDB::REG_ADDR_TYPE TX_CLK_DLY_OS = 0x13b4;
        XDB__REG_STRING_TYPE  TX_CLK_DLY_OS_RESOURCES = "0,10,12,22,24,34,36,46,48,58,60,70,72,82";
        constexpr   XDB::REG_MASK_TYPE TX_CLK_DLY_OS_ACT = 0x3ff000;
        constexpr   int TX_CLK_DLY_OS_ACT_OFFSET = 12;
        constexpr   int TX_CLK_DLY_OS_ACT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TX_CLK_DLY_OS_VAL = 0x7ff;
        constexpr   int TX_CLK_DLY_OS_VAL_OFFSET = 0;
        constexpr   int TX_CLK_DLY_OS_VAL_RESET = 0x0;
        // Definitions for MPAT_CTL_Pg11_Pg13_rev0::RX_CLK_DLY_OS
        constexpr  XDB::REG_ADDR_TYPE RX_CLK_DLY_OS = 0x13b8;
        XDB__REG_STRING_TYPE  RX_CLK_DLY_OS_RESOURCES = "0,12..83";
        constexpr   XDB::REG_MASK_TYPE RX_CLK_DLY_OS_ACT = 0x3ff000;
        constexpr   int RX_CLK_DLY_OS_ACT_OFFSET = 12;
        constexpr   int RX_CLK_DLY_OS_ACT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RX_CLK_DLY_OS_VAL = 0x7ff;
        constexpr   int RX_CLK_DLY_OS_VAL_OFFSET = 0;
        constexpr   int RX_CLK_DLY_OS_VAL_RESET = 0x0;
        // Definitions for MPAT_CTL_Pg11_Pg13_rev0::TX_CLK_DIV_OS
        constexpr  XDB::REG_ADDR_TYPE TX_CLK_DIV_OS = 0x13bc;
        XDB__REG_STRING_TYPE  TX_CLK_DIV_OS_RESOURCES = "0,10,12,22,24,34,36,46,48,58,60,70,72,82";
        constexpr   XDB::REG_MASK_TYPE TX_CLK_DIV_OS_VAL = 0x3ff;
        constexpr   int TX_CLK_DIV_OS_VAL_OFFSET = 0;
        constexpr   int TX_CLK_DIV_OS_VAL_RESET = 0x0;
        // Definitions for MPAT_CTL_Pg11_Pg13_rev0::RX_CLK_DIV_OS
        constexpr  XDB::REG_ADDR_TYPE RX_CLK_DIV_OS = 0x13c0;
        XDB__REG_STRING_TYPE  RX_CLK_DIV_OS_RESOURCES = "0,12..83";
        constexpr   XDB::REG_MASK_TYPE RX_CLK_DIV_OS_VAL = 0x3ff;
        constexpr   int RX_CLK_DIV_OS_VAL_OFFSET = 0;
        constexpr   int RX_CLK_DIV_OS_VAL_RESET = 0x0;
        // Definitions for MPAT_CTL_Pg11_Pg13_rev0::TX_PORT2PORT_DESKEW
        constexpr  XDB::REG_ADDR_TYPE TX_PORT2PORT_DESKEW = 0x13c4;
        XDB__REG_STRING_TYPE  TX_PORT2PORT_DESKEW_RESOURCES = "0,10,12,22,24,34,36,46,48,58,60,70,72,82";
        constexpr   XDB::REG_MASK_TYPE TX_PORT2PORT_DESKEW_VAL = 0xfff;
        constexpr   int TX_PORT2PORT_DESKEW_VAL_OFFSET = 0;
        constexpr   int TX_PORT2PORT_DESKEW_VAL_RESET = 0x0;
        // Definitions for MPAT_CTL_Pg11_Pg13_rev0::RX_PORT2PORT_DESKEW
        constexpr  XDB::REG_ADDR_TYPE RX_PORT2PORT_DESKEW = 0x13c8;
        XDB__REG_STRING_TYPE  RX_PORT2PORT_DESKEW_RESOURCES = "0,12..83";
        constexpr   XDB::REG_MASK_TYPE RX_PORT2PORT_DESKEW_VAL = 0xfff;
        constexpr   int RX_PORT2PORT_DESKEW_VAL_OFFSET = 0;
        constexpr   int RX_PORT2PORT_DESKEW_VAL_RESET = 0x0;
        // Definitions for MPAT_CTL_Pg11_Pg13_rev0::TX_PE_PHASE_ADJ
        constexpr  XDB::REG_ADDR_TYPE TX_PE_PHASE_ADJ = 0x13cc;
        XDB__REG_STRING_TYPE  TX_PE_PHASE_ADJ_RESOURCES = "0,10,12,22,24,34,36,46,48,58,60,69,70,72,81,82";
        constexpr   XDB::REG_MASK_TYPE TX_PE_PHASE_ADJ_VAL = 0x1ff;
        constexpr   int TX_PE_PHASE_ADJ_VAL_OFFSET = 0;
        constexpr   int TX_PE_PHASE_ADJ_VAL_RESET = 0x100;
        // Definitions for MPAT_CTL_Pg11_Pg13_rev0::RX_PE_PHASE_ADJ
        constexpr  XDB::REG_ADDR_TYPE RX_PE_PHASE_ADJ = 0x13d0;
        XDB__REG_STRING_TYPE  RX_PE_PHASE_ADJ_RESOURCES = "0,10,12,22,24,34,36,46,48,58,60,68,72,80";
        constexpr   XDB::REG_MASK_TYPE RX_PE_PHASE_ADJ_VAL = 0x1ff;
        constexpr   int RX_PE_PHASE_ADJ_VAL_OFFSET = 0;
        constexpr   int RX_PE_PHASE_ADJ_VAL_RESET = 0x100;
        // Definitions for MPAT_CTL_Pg11_Pg13_rev0::TX_PE_CLK_DLY_ADJ
        constexpr  XDB::REG_ADDR_TYPE TX_PE_CLK_DLY_ADJ = 0x13d4;
        XDB__REG_STRING_TYPE  TX_PE_CLK_DLY_ADJ_RESOURCES = "0,10,12,22,24,34,36,46,48,58,60,70,72,82";
        constexpr   XDB::REG_MASK_TYPE TX_PE_CLK_DLY_ADJ_OVFL = 0x80000000;
        constexpr   int TX_PE_CLK_DLY_ADJ_OVFL_OFFSET = 31;
        constexpr   int TX_PE_CLK_DLY_ADJ_OVFL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TX_PE_CLK_DLY_ADJ_VAL = 0x7ff;
        constexpr   int TX_PE_CLK_DLY_ADJ_VAL_OFFSET = 0;
        constexpr   int TX_PE_CLK_DLY_ADJ_VAL_RESET = 0x400;
        // Definitions for MPAT_CTL_Pg11_Pg13_rev0::RX_PE_CLK_DLY_ADJ
        constexpr  XDB::REG_ADDR_TYPE RX_PE_CLK_DLY_ADJ = 0x13d8;
        XDB__REG_STRING_TYPE  RX_PE_CLK_DLY_ADJ_RESOURCES = "0,12..83";
        constexpr   XDB::REG_MASK_TYPE RX_PE_CLK_DLY_ADJ_OVFL = 0x80000000;
        constexpr   int RX_PE_CLK_DLY_ADJ_OVFL_OFFSET = 31;
        constexpr   int RX_PE_CLK_DLY_ADJ_OVFL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RX_PE_CLK_DLY_ADJ_VAL = 0x7ff;
        constexpr   int RX_PE_CLK_DLY_ADJ_VAL_OFFSET = 0;
        constexpr   int RX_PE_CLK_DLY_ADJ_VAL_RESET = 0x400;
        // Definitions for MPAT_CTL_Pg11_Pg13_rev0::CPLD_CTL
        constexpr  XDB::REG_ADDR_TYPE CPLD_CTL = 0x13dc;
        constexpr   XDB::REG_MASK_TYPE CPLD_CTL_DIAG_MODE_EN_WE = 0x80;
        constexpr   int CPLD_CTL_DIAG_MODE_EN_WE_OFFSET = 7;
        constexpr   int CPLD_CTL_DIAG_MODE_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD_CTL_DIAG_MODE_EN = 0x40;
        constexpr   int CPLD_CTL_DIAG_MODE_EN_OFFSET = 6;
        constexpr   int CPLD_CTL_DIAG_MODE_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD_CTL_CA_DQ_MAP_SEL_WE = 0x20;
        constexpr   int CPLD_CTL_CA_DQ_MAP_SEL_WE_OFFSET = 5;
        constexpr   int CPLD_CTL_CA_DQ_MAP_SEL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD_CTL_CA_DQ_MAP_SEL = 0x10;
        constexpr   int CPLD_CTL_CA_DQ_MAP_SEL_OFFSET = 4;
        constexpr   int CPLD_CTL_CA_DQ_MAP_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD_CTL_CA_TRAIN_EN_WE = 0x8;
        constexpr   int CPLD_CTL_CA_TRAIN_EN_WE_OFFSET = 3;
        constexpr   int CPLD_CTL_CA_TRAIN_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD_CTL_CA_TRAIN_EN = 0x4;
        constexpr   int CPLD_CTL_CA_TRAIN_EN_OFFSET = 2;
        constexpr   int CPLD_CTL_CA_TRAIN_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD_CTL_WR_LVL_EN_WE = 0x2;
        constexpr   int CPLD_CTL_WR_LVL_EN_WE_OFFSET = 1;
        constexpr   int CPLD_CTL_WR_LVL_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD_CTL_WR_LVL_EN = 0x1;
        constexpr   int CPLD_CTL_WR_LVL_EN_OFFSET = 0;
        constexpr   int CPLD_CTL_WR_LVL_EN_RESET = 0x0;
        // Definitions for MPAT_CTL_Pg11_Pg13_rev0::PAT_START_CLK_CNT
        constexpr  XDB::REG_ADDR_TYPE PAT_START_CLK_CNT = 0x13e0;
        constexpr   XDB::REG_MASK_TYPE PAT_START_CLK_CNT_VAL = 0xffff;
        constexpr   int PAT_START_CLK_CNT_VAL_OFFSET = 0;
        constexpr   int PAT_START_CLK_CNT_VAL_RESET = 0x0;
        // Definitions for MPAT_CTL_Pg11_Pg13_rev0::ST_LAT_DLY
        constexpr  XDB::REG_ADDR_TYPE ST_LAT_DLY = 0x13e4;
        constexpr   XDB::REG_MASK_TYPE ST_LAT_DLY_VAL = 0xfffff;
        constexpr   int ST_LAT_DLY_VAL_OFFSET = 0;
        constexpr   int ST_LAT_DLY_VAL_RESET = 0x0;
        // Definitions for MPAT_CTL_Pg11_Pg13_rev0::MSYNC_DLY
        constexpr  XDB::REG_ADDR_TYPE MSYNC_DLY = 0x13e8;
        constexpr   XDB::REG_MASK_TYPE MSYNC_DLY_DLY = 0xffff;
        constexpr   int MSYNC_DLY_DLY_OFFSET = 0;
        constexpr   int MSYNC_DLY_DLY_RESET = 0x0;
        // Definitions for MPAT_CTL_Pg11_Pg13_rev0::PAT_LATENCY_CNT
        constexpr  XDB::REG_ADDR_TYPE PAT_LATENCY_CNT = 0x13ec;
        constexpr   XDB::REG_MASK_TYPE PAT_LATENCY_CNT_DLY = 0xffff;
        constexpr   int PAT_LATENCY_CNT_DLY_OFFSET = 0;
        constexpr   int PAT_LATENCY_CNT_DLY_RESET = 0x0;
        // Definitions for MPAT_CTL_Pg11_Pg13_rev0::RESUME_CSR
        constexpr  XDB::REG_ADDR_TYPE RESUME_CSR = 0x13f0;
        constexpr   XDB::REG_MASK_TYPE RESUME_CSR_RESCTR_FIX = 0xf00;
        constexpr   int RESUME_CSR_RESCTR_FIX_OFFSET = 8;
        constexpr   XDB::REG_MASK_TYPE RESUME_CSR_RESCTR = 0xf0;
        constexpr   int RESUME_CSR_RESCTR_OFFSET = 4;
        constexpr   XDB::REG_MASK_TYPE RESUME_CSR_MOON_WE = 0x2;
        constexpr   int RESUME_CSR_MOON_WE_OFFSET = 1;
        constexpr   XDB::REG_MASK_TYPE RESUME_CSR_MOON = 0x1;
        constexpr   int RESUME_CSR_MOON_OFFSET = 0;
        constexpr   int RESUME_CSR_MOON_RESET = 0x0;
        // Definitions for MPAT_CTL_Pg11_Pg13_rev0::RES_LATENCY_CNT
        constexpr  XDB::REG_ADDR_TYPE RES_LATENCY_CNT = 0x13f4;
        constexpr   XDB::REG_MASK_TYPE RES_LATENCY_CNT_CYC_WE = 0x1000000;
        constexpr   int RES_LATENCY_CNT_CYC_WE_OFFSET = 24;
        constexpr   XDB::REG_MASK_TYPE RES_LATENCY_CNT_CYC = 0xff0000;
        constexpr   int RES_LATENCY_CNT_CYC_OFFSET = 16;
        constexpr   int RES_LATENCY_CNT_CYC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RES_LATENCY_CNT_DLY_WE = 0x100;
        constexpr   int RES_LATENCY_CNT_DLY_WE_OFFSET = 8;
        constexpr   XDB::REG_MASK_TYPE RES_LATENCY_CNT_DLY = 0xff;
        constexpr   int RES_LATENCY_CNT_DLY_OFFSET = 0;
        constexpr   int RES_LATENCY_CNT_DLY_RESET = 0x0;
        // Definitions for MPAT_CTL_Pg11_Pg13_rev0::RES_LATENCY_MEAS
        constexpr  XDB::REG_ADDR_TYPE RES_LATENCY_MEAS = 0x13f8;
        constexpr   XDB::REG_MASK_TYPE RES_LATENCY_MEAS_CYC = 0xff0000;
        constexpr   int RES_LATENCY_MEAS_CYC_OFFSET = 16;
        constexpr   int RES_LATENCY_MEAS_CYC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RES_LATENCY_MEAS_DLY = 0xfff;
        constexpr   int RES_LATENCY_MEAS_DLY_OFFSET = 0;
        constexpr   int RES_LATENCY_MEAS_DLY_RESET = 0x0;
        // Definitions for MPAT_CTL_Pg11_Pg13_rev0::TXR_DDR_REF
        constexpr  XDB::REG_ADDR_TYPE TXR_DDR_REF = 0x1254;
        constexpr   XDB::REG_MASK_TYPE TXR_DDR_REF_MAX_CNT_REACHED = 0x200;
        constexpr   int TXR_DDR_REF_MAX_CNT_REACHED_OFFSET = 9;
        constexpr   XDB::REG_MASK_TYPE TXR_DDR_REF_REF_MAX_CNT_WE = 0x100;
        constexpr   int TXR_DDR_REF_REF_MAX_CNT_WE_OFFSET = 8;
        constexpr   int TXR_DDR_REF_REF_MAX_CNT_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TXR_DDR_REF_REF_MAX_CNT = 0xff;
        constexpr   int TXR_DDR_REF_REF_MAX_CNT_OFFSET = 0;
        constexpr   int TXR_DDR_REF_REF_MAX_CNT_RESET = 0x4;
        // Definitions for MPAT_CTL_Pg11_Pg13_rev0::TXR_BIST_EXP
        constexpr  XDB::REG_ADDR_TYPE TXR_BIST_EXP = 0x13fc;
        constexpr   XDB::REG_MASK_TYPE TXR_BIST_EXP_VAL = 0xffffffff;
        constexpr   int TXR_BIST_EXP_VAL_OFFSET = 0;
        constexpr   int TXR_BIST_EXP_VAL_RESET = 0x0;
        // Definitions for MPAT_CTL_Pg11_Pg13_rev0::TXR_BIST_BITMASKHI
        constexpr  XDB::REG_ADDR_TYPE TXR_BIST_BITMASKHI = 0x1418;
        constexpr   XDB::REG_MASK_TYPE TXR_BIST_BITMASKHI_VAL = 0xffffffff;
        constexpr   int TXR_BIST_BITMASKHI_VAL_OFFSET = 0;
        constexpr   int TXR_BIST_BITMASKHI_VAL_RESET = 0x0;
        // Definitions for MPAT_CTL_Pg11_Pg13_rev0::TXR_BIST_BITMASKLO
        constexpr  XDB::REG_ADDR_TYPE TXR_BIST_BITMASKLO = 0x141c;
        constexpr   XDB::REG_MASK_TYPE TXR_BIST_BITMASKLO_VAL = 0xffffffff;
        constexpr   int TXR_BIST_BITMASKLO_VAL_OFFSET = 0;
        constexpr   int TXR_BIST_BITMASKLO_VAL_RESET = 0x0;
      // End Module MPAT_CTL_Pg11_Pg13
      // Begin Module XPAT_CTL_Pg1_Pg3
        // Definitions for XPAT_CTL_Pg1_Pg3_rev0::XPAT_STATUS
        constexpr  XDB::REG_ADDR_TYPE XPAT_STATUS = 0x100;
        constexpr   XDB::REG_MASK_TYPE XPAT_STATUS_PE_BERR = 0x100;
        constexpr   int XPAT_STATUS_PE_BERR_OFFSET = 8;
        constexpr   XDB::REG_MASK_TYPE XPAT_STATUS_LVL_BUSY = 0x80;
        constexpr   int XPAT_STATUS_LVL_BUSY_OFFSET = 7;
        constexpr   XDB::REG_MASK_TYPE XPAT_STATUS_DDR_ACQ_INIT = 0x40;
        constexpr   int XPAT_STATUS_DDR_ACQ_INIT_OFFSET = 6;
        constexpr   XDB::REG_MASK_TYPE XPAT_STATUS_MGTCLK_LOCK = 0x10;
        constexpr   int XPAT_STATUS_MGTCLK_LOCK_OFFSET = 4;
        constexpr   XDB::REG_MASK_TYPE XPAT_STATUS_SEGCLK_LOCK = 0x4;
        constexpr   int XPAT_STATUS_SEGCLK_LOCK_OFFSET = 2;
        constexpr   XDB::REG_MASK_TYPE XPAT_STATUS_CLK100_LOCK = 0x2;
        constexpr   int XPAT_STATUS_CLK100_LOCK_OFFSET = 1;
        constexpr   XDB::REG_MASK_TYPE XPAT_STATUS_REF50_LOCK = 0x1;
        constexpr   int XPAT_STATUS_REF50_LOCK_OFFSET = 0;
        // Definitions for XPAT_CTL_Pg1_Pg3_rev0::XPAT_RST
        constexpr  XDB::REG_ADDR_TYPE XPAT_RST = 0x120;
        constexpr   XDB::REG_MASK_TYPE XPAT_RST_SODIMM_RST = 0x10;
        constexpr   int XPAT_RST_SODIMM_RST_OFFSET = 4;
        constexpr   int XPAT_RST_SODIMM_RST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XPAT_RST_SPB_RST = 0x8;
        constexpr   int XPAT_RST_SPB_RST_OFFSET = 3;
        constexpr   int XPAT_RST_SPB_RST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XPAT_RST_SER_RST = 0x4;
        constexpr   int XPAT_RST_SER_RST_OFFSET = 2;
        constexpr   int XPAT_RST_SER_RST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XPAT_RST_DDS_RST = 0x2;
        constexpr   int XPAT_RST_DDS_RST_OFFSET = 1;
        constexpr   int XPAT_RST_DDS_RST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XPAT_RST_FPGA_RST = 0x1;
        constexpr   int XPAT_RST_FPGA_RST_OFFSET = 0;
        constexpr   int XPAT_RST_FPGA_RST_RESET = 0x0;
        // Definitions for XPAT_CTL_Pg1_Pg3_rev0::PE_REV7_SEL
        constexpr  XDB::REG_ADDR_TYPE PE_REV7_SEL = 0x1e0;
        constexpr   XDB::REG_MASK_TYPE PE_REV7_SEL_REV7_SEL = 0x1;
        constexpr   int PE_REV7_SEL_REV7_SEL_OFFSET = 0;
        constexpr   int PE_REV7_SEL_REV7_SEL_RESET = 0x0;
        // Definitions for XPAT_CTL_Pg1_Pg3_rev0::XPAT_VTP
        constexpr  XDB::REG_ADDR_TYPE XPAT_VTP = 0x1fc;
        constexpr   XDB::REG_MASK_TYPE XPAT_VTP_SEL_WE = 0x8;
        constexpr   int XPAT_VTP_SEL_WE_OFFSET = 3;
        constexpr   int XPAT_VTP_SEL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XPAT_VTP_SEL = 0x4;
        constexpr   int XPAT_VTP_SEL_OFFSET = 2;
        constexpr   int XPAT_VTP_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XPAT_VTP_SET_WE = 0x2;
        constexpr   int XPAT_VTP_SET_WE_OFFSET = 1;
        constexpr   int XPAT_VTP_SET_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XPAT_VTP_SET = 0x1;
        constexpr   int XPAT_VTP_SET_OFFSET = 0;
        constexpr   int XPAT_VTP_SET_RESET = 0x0;
        // Definitions for XPAT_CTL_Pg1_Pg3_rev0::XPAT_XADC_MEAS_CSR
        constexpr  XDB::REG_ADDR_TYPE XPAT_XADC_MEAS_CSR = 0x300;
        constexpr   XDB::REG_MASK_TYPE XPAT_XADC_MEAS_CSR_CHAN_OUT = 0x1f0;
        constexpr   int XPAT_XADC_MEAS_CSR_CHAN_OUT_OFFSET = 4;
        constexpr   int XPAT_XADC_MEAS_CSR_CHAN_OUT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XPAT_XADC_MEAS_CSR_BUSY = 0x8;
        constexpr   int XPAT_XADC_MEAS_CSR_BUSY_OFFSET = 3;
        constexpr   int XPAT_XADC_MEAS_CSR_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XPAT_XADC_MEAS_CSR_EOS = 0x4;
        constexpr   int XPAT_XADC_MEAS_CSR_EOS_OFFSET = 2;
        constexpr   int XPAT_XADC_MEAS_CSR_EOS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XPAT_XADC_MEAS_CSR_EOC = 0x2;
        constexpr   int XPAT_XADC_MEAS_CSR_EOC_OFFSET = 1;
        constexpr   int XPAT_XADC_MEAS_CSR_EOC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XPAT_XADC_MEAS_CSR_START = 0x1;
        constexpr   int XPAT_XADC_MEAS_CSR_START_OFFSET = 0;
        constexpr   int XPAT_XADC_MEAS_CSR_START_RESET = 0x0;
        // Definitions for XPAT_CTL_Pg1_Pg3_rev0::XPAT_XADC_DRP_ADR
        constexpr  XDB::REG_ADDR_TYPE XPAT_XADC_DRP_ADR = 0x304;
        constexpr   XDB::REG_MASK_TYPE XPAT_XADC_DRP_ADR_ADR = 0x7f;
        constexpr   int XPAT_XADC_DRP_ADR_ADR_OFFSET = 0;
        constexpr   int XPAT_XADC_DRP_ADR_ADR_RESET = 0x0;
        // Definitions for XPAT_CTL_Pg1_Pg3_rev0::XPAT_XADC_DRP_DAT
        constexpr  XDB::REG_ADDR_TYPE XPAT_XADC_DRP_DAT = 0x308;
        constexpr   XDB::REG_MASK_TYPE XPAT_XADC_DRP_DAT_MSK = 0xffff0000;
        constexpr   int XPAT_XADC_DRP_DAT_MSK_OFFSET = 16;
        constexpr   int XPAT_XADC_DRP_DAT_MSK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XPAT_XADC_DRP_DAT_DAT = 0xffff;
        constexpr   int XPAT_XADC_DRP_DAT_DAT_OFFSET = 0;
        constexpr   int XPAT_XADC_DRP_DAT_DAT_RESET = 0x0;
        // Definitions for XPAT_CTL_Pg1_Pg3_rev0::DDS_INST
        constexpr  XDB::REG_ADDR_TYPE DDS_INST = 0x30c;
        constexpr   XDB::REG_MASK_TYPE DDS_INST_RESERVERD = 0xffffff00;
        constexpr   int DDS_INST_RESERVERD_OFFSET = 8;
        constexpr   int DDS_INST_RESERVERD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DDS_INST_RW_CTRL = 0x80;
        constexpr   int DDS_INST_RW_CTRL_OFFSET = 7;
        constexpr   int DDS_INST_RW_CTRL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DDS_INST_INST = 0x7f;
        constexpr   int DDS_INST_INST_OFFSET = 0;
        constexpr   int DDS_INST_INST_RESET = 0x0;
        // Definitions for XPAT_CTL_Pg1_Pg3_rev0::DDS_DATA_L
        constexpr  XDB::REG_ADDR_TYPE DDS_DATA_L = 0x310;
        constexpr   XDB::REG_MASK_TYPE DDS_DATA_L_DATA_L = 0xffffffff;
        constexpr   int DDS_DATA_L_DATA_L_OFFSET = 0;
        constexpr   int DDS_DATA_L_DATA_L_RESET = 0x0;
        // Definitions for XPAT_CTL_Pg1_Pg3_rev0::DDS_DATA_U
        constexpr  XDB::REG_ADDR_TYPE DDS_DATA_U = 0x314;
        constexpr   XDB::REG_MASK_TYPE DDS_DATA_U_DATA_U = 0xffffffff;
        constexpr   int DDS_DATA_U_DATA_U_OFFSET = 0;
        constexpr   int DDS_DATA_U_DATA_U_RESET = 0x0;
      // End Module XPAT_CTL_Pg1_Pg3
      // Begin Module MPAT_VEC_LOAD_Pg14
        // Definitions for MPAT_VEC_LOAD_Pg14_rev0::VLD_STREAM
        constexpr  XDB::REG_ADDR_TYPE VLD_STREAM = 0x1400;
        constexpr   XDB::REG_MASK_TYPE VLD_STREAM_DAT = 0xffffffff;
        constexpr   int VLD_STREAM_DAT_OFFSET = 0;
        constexpr   int VLD_STREAM_DAT_RESET = 0x0;
        // Definitions for MPAT_VEC_LOAD_Pg14_rev0::VEC_ADDR
        constexpr  XDB::REG_ADDR_TYPE VEC_ADDR = 0x1404;
        constexpr   XDB::REG_MASK_TYPE VEC_ADDR_ADR = 0x1fffffff;
        constexpr   int VEC_ADDR_ADR_OFFSET = 0;
        constexpr   int VEC_ADDR_ADR_RESET = 0x0;
        // Definitions for MPAT_VEC_LOAD_Pg14_rev0::VLD_CSR
        constexpr  XDB::REG_ADDR_TYPE VLD_CSR = 0x1408;
        constexpr   XDB::REG_MASK_TYPE VLD_CSR_VLD_SM = 0xf8000000;
        constexpr   int VLD_CSR_VLD_SM_OFFSET = 27;
        constexpr   int VLD_CSR_VLD_SM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VLD_CSR_BUSY = 0x1000000;
        constexpr   int VLD_CSR_BUSY_OFFSET = 24;
        constexpr   int VLD_CSR_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VLD_CSR_END_ERR = 0x80000;
        constexpr   int VLD_CSR_END_ERR_OFFSET = 19;
        constexpr   int VLD_CSR_END_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VLD_CSR_HDR_ERR = 0x40000;
        constexpr   int VLD_CSR_HDR_ERR_OFFSET = 18;
        constexpr   int VLD_CSR_HDR_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VLD_CSR_LEN_ERR = 0x20000;
        constexpr   int VLD_CSR_LEN_ERR_OFFSET = 17;
        constexpr   int VLD_CSR_LEN_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VLD_CSR_CRC32_ERR = 0x10000;
        constexpr   int VLD_CSR_CRC32_ERR_OFFSET = 16;
        constexpr   int VLD_CSR_CRC32_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VLD_CSR_FLUSH_PIPE_WE = 0x80;
        constexpr   int VLD_CSR_FLUSH_PIPE_WE_OFFSET = 7;
        constexpr   int VLD_CSR_FLUSH_PIPE_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VLD_CSR_FLUSH_PIPE = 0x40;
        constexpr   int VLD_CSR_FLUSH_PIPE_OFFSET = 6;
        constexpr   int VLD_CSR_FLUSH_PIPE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VLD_CSR_CRC32_CHK_WE = 0x20;
        constexpr   int VLD_CSR_CRC32_CHK_WE_OFFSET = 5;
        constexpr   int VLD_CSR_CRC32_CHK_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VLD_CSR_CRC32_CHK = 0x10;
        constexpr   int VLD_CSR_CRC32_CHK_OFFSET = 4;
        constexpr   int VLD_CSR_CRC32_CHK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VLD_CSR_SCAN_CFG_BUS_RST_WE = 0x8;
        constexpr   int VLD_CSR_SCAN_CFG_BUS_RST_WE_OFFSET = 3;
        constexpr   int VLD_CSR_SCAN_CFG_BUS_RST_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VLD_CSR_SCAN_CFG_BUS_RST = 0x4;
        constexpr   int VLD_CSR_SCAN_CFG_BUS_RST_OFFSET = 2;
        constexpr   int VLD_CSR_SCAN_CFG_BUS_RST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VLD_CSR_RST_WE = 0x2;
        constexpr   int VLD_CSR_RST_WE_OFFSET = 1;
        constexpr   int VLD_CSR_RST_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VLD_CSR_RST = 0x1;
        constexpr   int VLD_CSR_RST_OFFSET = 0;
        constexpr   int VLD_CSR_RST_RESET = 0x0;
        // Definitions for MPAT_VEC_LOAD_Pg14_rev0::VLD_CNT_EXP
        constexpr  XDB::REG_ADDR_TYPE VLD_CNT_EXP = 0x140c;
        constexpr   XDB::REG_MASK_TYPE VLD_CNT_EXP_VAL = 0xfff;
        constexpr   int VLD_CNT_EXP_VAL_OFFSET = 0;
        constexpr   int VLD_CNT_EXP_VAL_RESET = 0x0;
        // Definitions for MPAT_VEC_LOAD_Pg14_rev0::VLD_CNT_ACT
        constexpr  XDB::REG_ADDR_TYPE VLD_CNT_ACT = 0x1410;
        constexpr   XDB::REG_MASK_TYPE VLD_CNT_ACT_VAL = 0xfff;
        constexpr   int VLD_CNT_ACT_VAL_OFFSET = 0;
        constexpr   int VLD_CNT_ACT_VAL_RESET = 0x0;
        // Definitions for MPAT_VEC_LOAD_Pg14_rev0::VLD_FINAL_CRC32
        constexpr  XDB::REG_ADDR_TYPE VLD_FINAL_CRC32 = 0x1414;
        constexpr   XDB::REG_MASK_TYPE VLD_FINAL_CRC32_CRC32 = 0xffffffff;
        constexpr   int VLD_FINAL_CRC32_CRC32_OFFSET = 0;
        constexpr   int VLD_FINAL_CRC32_CRC32_RESET = 0x0;
      // End Module MPAT_VEC_LOAD_Pg14
      // Begin Module MPAT_PIN_CFG_Pg15
        // Definitions for MPAT_PIN_CFG_Pg15_rev0::MPAT_SIGID
        constexpr  XDB::REG_ADDR_TYPE MPAT_SIGID = 0x1500;
        XDB__REG_STRING_TYPE  MPAT_SIGID_RESOURCES = "0-83";
        constexpr   XDB::REG_MASK_TYPE MPAT_SIGID_EN_WE = 0x4000;
        constexpr   int MPAT_SIGID_EN_WE_OFFSET = 14;
        constexpr   int MPAT_SIGID_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MPAT_SIGID_EN = 0x2000;
        constexpr   int MPAT_SIGID_EN_OFFSET = 13;
        constexpr   int MPAT_SIGID_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MPAT_SIGID_ID_WE = 0x1000;
        constexpr   int MPAT_SIGID_ID_WE_OFFSET = 12;
        constexpr   int MPAT_SIGID_ID_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MPAT_SIGID_ID = 0xfff;
        constexpr   int MPAT_SIGID_ID_OFFSET = 0;
        constexpr   int MPAT_SIGID_ID_RESET = 0x0;
        // Definitions for MPAT_PIN_CFG_Pg15_rev0::SCAN_CFG
        constexpr  XDB::REG_ADDR_TYPE SCAN_CFG = 0x1504;
        XDB__REG_STRING_TYPE  SCAN_CFG_RESOURCES = "0-83";
        constexpr   XDB::REG_MASK_TYPE SCAN_CFG_EN_WE = 0x800000;
        constexpr   int SCAN_CFG_EN_WE_OFFSET = 23;
        constexpr   int SCAN_CFG_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SCAN_CFG_EN = 0x400000;
        constexpr   int SCAN_CFG_EN_OFFSET = 22;
        constexpr   int SCAN_CFG_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SCAN_CFG_DIR_WE = 0x200000;
        constexpr   int SCAN_CFG_DIR_WE_OFFSET = 21;
        constexpr   int SCAN_CFG_DIR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SCAN_CFG_DIR = 0x100000;
        constexpr   int SCAN_CFG_DIR_OFFSET = 20;
        constexpr   int SCAN_CFG_DIR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SCAN_CFG_SCAN_BUS_WE = 0x80000;
        constexpr   int SCAN_CFG_SCAN_BUS_WE_OFFSET = 19;
        constexpr   int SCAN_CFG_SCAN_BUS_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SCAN_CFG_SCAN_BUS = 0x7e000;
        constexpr   int SCAN_CFG_SCAN_BUS_OFFSET = 13;
        constexpr   int SCAN_CFG_SCAN_BUS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SCAN_CFG_SCAN_ID_WE = 0x1000;
        constexpr   int SCAN_CFG_SCAN_ID_WE_OFFSET = 12;
        constexpr   int SCAN_CFG_SCAN_ID_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SCAN_CFG_SCAN_ID = 0xfff;
        constexpr   int SCAN_CFG_SCAN_ID_OFFSET = 0;
        constexpr   int SCAN_CFG_SCAN_ID_RESET = 0x0;
        // Definitions for MPAT_PIN_CFG_Pg15_rev0::DUT_PIN_MODE
        constexpr  XDB::REG_ADDR_TYPE DUT_PIN_MODE = 0x1508;
        XDB__REG_STRING_TYPE  DUT_PIN_MODE_RESOURCES = "0-83";
        constexpr   XDB::REG_MASK_TYPE DUT_PIN_MODE_MODE = 0x1;
        constexpr   int DUT_PIN_MODE_MODE_OFFSET = 0;
        constexpr   int DUT_PIN_MODE_MODE_RESET = 0x0;
        // Definitions for MPAT_PIN_CFG_Pg15_rev0::PIN_STATE
        constexpr  XDB::REG_ADDR_TYPE PIN_STATE = 0x150c;
        XDB__REG_STRING_TYPE  PIN_STATE_RESOURCES = "0-8,10,12-20,22,24-32,34,36-44,46,48-56,58,60-70,72-82";
        constexpr   XDB::REG_MASK_TYPE PIN_STATE_XOR_EN_WE = 0x200;
        constexpr   int PIN_STATE_XOR_EN_WE_OFFSET = 9;
        constexpr   int PIN_STATE_XOR_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PIN_STATE_XOR_EN = 0x1c0;
        constexpr   int PIN_STATE_XOR_EN_OFFSET = 6;
        constexpr   int PIN_STATE_XOR_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PIN_STATE_CMP_EN_WE = 0x20;
        constexpr   int PIN_STATE_CMP_EN_WE_OFFSET = 5;
        constexpr   int PIN_STATE_CMP_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PIN_STATE_CMP_EN = 0x10;
        constexpr   int PIN_STATE_CMP_EN_OFFSET = 4;
        constexpr   int PIN_STATE_CMP_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PIN_STATE_DRV_EN_WE = 0x8;
        constexpr   int PIN_STATE_DRV_EN_WE_OFFSET = 3;
        constexpr   int PIN_STATE_DRV_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PIN_STATE_DRV_EN = 0x4;
        constexpr   int PIN_STATE_DRV_EN_OFFSET = 2;
        constexpr   int PIN_STATE_DRV_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PIN_STATE_DRV_DAT_WE = 0x2;
        constexpr   int PIN_STATE_DRV_DAT_WE_OFFSET = 1;
        constexpr   int PIN_STATE_DRV_DAT_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PIN_STATE_DRV_DAT = 0x1;
        constexpr   int PIN_STATE_DRV_DAT_OFFSET = 0;
        constexpr   int PIN_STATE_DRV_DAT_RESET = 0x0;
        // Definitions for MPAT_PIN_CFG_Pg15_rev0::IOS_MAP_P
        constexpr  XDB::REG_ADDR_TYPE IOS_MAP_P = 0x1510;
        constexpr   XDB::REG_MASK_TYPE IOS_MAP_P_KAP_IOS_BANK_EN_WE = 0x20000;
        constexpr   int IOS_MAP_P_KAP_IOS_BANK_EN_WE_OFFSET = 17;
        constexpr   int IOS_MAP_P_KAP_IOS_BANK_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IOS_MAP_P_KAP_IOS_BANK_EN = 0x10000;
        constexpr   int IOS_MAP_P_KAP_IOS_BANK_EN_OFFSET = 16;
        constexpr   int IOS_MAP_P_KAP_IOS_BANK_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IOS_MAP_P_RDMISS = 0x8000;
        constexpr   int IOS_MAP_P_RDMISS_OFFSET = 15;
        constexpr   int IOS_MAP_P_RDMISS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IOS_MAP_P_INC_WE = 0x4000;
        constexpr   int IOS_MAP_P_INC_WE_OFFSET = 14;
        constexpr   int IOS_MAP_P_INC_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IOS_MAP_P_INC = 0x2000;
        constexpr   int IOS_MAP_P_INC_OFFSET = 13;
        constexpr   int IOS_MAP_P_INC_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE IOS_MAP_P_PTR_WE = 0x1000;
        constexpr   int IOS_MAP_P_PTR_WE_OFFSET = 12;
        constexpr   int IOS_MAP_P_PTR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IOS_MAP_P_PTR = 0x7ff;
        constexpr   int IOS_MAP_P_PTR_OFFSET = 0;
        constexpr   int IOS_MAP_P_PTR_RESET = 0x0;
        // Definitions for MPAT_PIN_CFG_Pg15_rev0::IOS_MAP_DAT0
        constexpr  XDB::REG_ADDR_TYPE IOS_MAP_DAT0 = 0x1514;
        constexpr   XDB::REG_MASK_TYPE IOS_MAP_DAT0_DATA = 0xffffffff;
        constexpr   int IOS_MAP_DAT0_DATA_OFFSET = 0;
        constexpr   int IOS_MAP_DAT0_DATA_RESET = 0x0;
      // End Module MPAT_PIN_CFG_Pg15
      // Begin Module MPAT_SEQ_CFG_Pg16
        // Definitions for MPAT_SEQ_CFG_Pg16_rev0::SEG_ORDER_PTR
        constexpr  XDB::REG_ADDR_TYPE SEG_ORDER_PTR = 0x1600;
        constexpr   XDB::REG_MASK_TYPE SEG_ORDER_PTR_ADR = 0x3fffffff;
        constexpr   int SEG_ORDER_PTR_ADR_OFFSET = 0;
        constexpr   int SEG_ORDER_PTR_ADR_RESET = 0x0;
        // Definitions for MPAT_SEQ_CFG_Pg16_rev0::SEG_ORDER_LEN
        constexpr  XDB::REG_ADDR_TYPE SEG_ORDER_LEN = 0x1604;
        constexpr   XDB::REG_MASK_TYPE SEG_ORDER_LEN_EN_WE = 0x2000;
        constexpr   int SEG_ORDER_LEN_EN_WE_OFFSET = 13;
        constexpr   XDB::REG_MASK_TYPE SEG_ORDER_LEN_EN = 0x1000;
        constexpr   int SEG_ORDER_LEN_EN_OFFSET = 12;
        constexpr   int SEG_ORDER_LEN_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG_ORDER_LEN_LGTH_WE = 0x800;
        constexpr   int SEG_ORDER_LEN_LGTH_WE_OFFSET = 11;
        constexpr   XDB::REG_MASK_TYPE SEG_ORDER_LEN_LGTH = 0x7ff;
        constexpr   int SEG_ORDER_LEN_LGTH_OFFSET = 0;
        constexpr   int SEG_ORDER_LEN_LGTH_RESET = 0x0;
        // Definitions for MPAT_SEQ_CFG_Pg16_rev0::SCAN_SEG_ORDER_PTR
        constexpr  XDB::REG_ADDR_TYPE SCAN_SEG_ORDER_PTR = 0x1608;
        constexpr   XDB::REG_MASK_TYPE SCAN_SEG_ORDER_PTR_ADR = 0x3fffffff;
        constexpr   int SCAN_SEG_ORDER_PTR_ADR_OFFSET = 0;
        constexpr   int SCAN_SEG_ORDER_PTR_ADR_RESET = 0x0;
        // Definitions for MPAT_SEQ_CFG_Pg16_rev0::SCAN_SEG_ORDER_LEN
        constexpr  XDB::REG_ADDR_TYPE SCAN_SEG_ORDER_LEN = 0x160c;
        constexpr   XDB::REG_MASK_TYPE SCAN_SEG_ORDER_LEN_NCH_WE = 0x200000;
        constexpr   int SCAN_SEG_ORDER_LEN_NCH_WE_OFFSET = 21;
        constexpr   int SCAN_SEG_ORDER_LEN_NCH_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SCAN_SEG_ORDER_LEN_NCH = 0x1fc000;
        constexpr   int SCAN_SEG_ORDER_LEN_NCH_OFFSET = 14;
        constexpr   int SCAN_SEG_ORDER_LEN_NCH_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SCAN_SEG_ORDER_LEN_EN_WE = 0x2000;
        constexpr   int SCAN_SEG_ORDER_LEN_EN_WE_OFFSET = 13;
        constexpr   int SCAN_SEG_ORDER_LEN_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SCAN_SEG_ORDER_LEN_EN = 0x1000;
        constexpr   int SCAN_SEG_ORDER_LEN_EN_OFFSET = 12;
        constexpr   int SCAN_SEG_ORDER_LEN_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SCAN_SEG_ORDER_LEN_LGTH_WE = 0x800;
        constexpr   int SCAN_SEG_ORDER_LEN_LGTH_WE_OFFSET = 11;
        constexpr   int SCAN_SEG_ORDER_LEN_LGTH_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SCAN_SEG_ORDER_LEN_LGTH = 0x7ff;
        constexpr   int SCAN_SEG_ORDER_LEN_LGTH_OFFSET = 0;
        constexpr   int SCAN_SEG_ORDER_LEN_LGTH_RESET = 0x0;
        // Definitions for MPAT_SEQ_CFG_Pg16_rev0::REPDEC_RATE
        constexpr  XDB::REG_ADDR_TYPE REPDEC_RATE = 0x1610;
        constexpr   XDB::REG_MASK_TYPE REPDEC_RATE_SEL = 0xff;
        constexpr   int REPDEC_RATE_SEL_OFFSET = 0;
        constexpr   int REPDEC_RATE_SEL_RESET = 0x1;
        // Definitions for MPAT_SEQ_CFG_Pg16_rev0::VGEN_CSR
        constexpr  XDB::REG_ADDR_TYPE VGEN_CSR = 0x1614;
        constexpr   XDB::REG_MASK_TYPE VGEN_CSR_ADR_ERR = 0x80000000;
        constexpr   int VGEN_CSR_ADR_ERR_OFFSET = 31;
        constexpr   int VGEN_CSR_ADR_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VGEN_CSR_CACHE_ERR = 0x40000000;
        constexpr   int VGEN_CSR_CACHE_ERR_OFFSET = 30;
        constexpr   int VGEN_CSR_CACHE_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VGEN_CSR_FRM_ERR = 0x20000000;
        constexpr   int VGEN_CSR_FRM_ERR_OFFSET = 29;
        constexpr   XDB::REG_MASK_TYPE VGEN_CSR_MTCH_ERR = 0x10000000;
        constexpr   int VGEN_CSR_MTCH_ERR_OFFSET = 28;
        constexpr   int VGEN_CSR_MTCH_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VGEN_CSR_AUX_MEM_LB_WE = 0x8000000;
        constexpr   int VGEN_CSR_AUX_MEM_LB_WE_OFFSET = 27;
        constexpr   int VGEN_CSR_AUX_MEM_LB_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VGEN_CSR_AUX_MEM_LB = 0x4000000;
        constexpr   int VGEN_CSR_AUX_MEM_LB_OFFSET = 26;
        constexpr   int VGEN_CSR_AUX_MEM_LB_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VGEN_CSR_AUX_MEM_LEN_WE = 0x2000000;
        constexpr   int VGEN_CSR_AUX_MEM_LEN_WE_OFFSET = 25;
        constexpr   int VGEN_CSR_AUX_MEM_LEN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VGEN_CSR_CACHE_ERR_MIR = 0x1000000;
        constexpr   int VGEN_CSR_CACHE_ERR_MIR_OFFSET = 24;
        constexpr   int VGEN_CSR_CACHE_ERR_MIR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VGEN_CSR_AUX_MEM_LEN = 0xffe000;
        constexpr   int VGEN_CSR_AUX_MEM_LEN_OFFSET = 13;
        constexpr   int VGEN_CSR_AUX_MEM_LEN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VGEN_CSR_AUX_MEM_WE = 0x1000;
        constexpr   int VGEN_CSR_AUX_MEM_WE_OFFSET = 12;
        constexpr   int VGEN_CSR_AUX_MEM_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VGEN_CSR_AUX_MEM = 0x800;
        constexpr   int VGEN_CSR_AUX_MEM_OFFSET = 11;
        constexpr   int VGEN_CSR_AUX_MEM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VGEN_CSR_CPU_START = 0x400;
        constexpr   int VGEN_CSR_CPU_START_OFFSET = 10;
        constexpr   int VGEN_CSR_CPU_START_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VGEN_CSR_CPU_HALT = 0x200;
        constexpr   int VGEN_CSR_CPU_HALT_OFFSET = 9;
        constexpr   int VGEN_CSR_CPU_HALT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VGEN_CSR_CLR_PAT = 0x100;
        constexpr   int VGEN_CSR_CLR_PAT_OFFSET = 8;
        constexpr   int VGEN_CSR_CLR_PAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VGEN_CSR_EN_KAP_WE = 0x80;
        constexpr   int VGEN_CSR_EN_KAP_WE_OFFSET = 7;
        constexpr   XDB::REG_MASK_TYPE VGEN_CSR_EN_KAP = 0x40;
        constexpr   int VGEN_CSR_EN_KAP_OFFSET = 6;
        constexpr   int VGEN_CSR_EN_KAP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VGEN_CSR_MODE_WE = 0x20;
        constexpr   int VGEN_CSR_MODE_WE_OFFSET = 5;
        constexpr   int VGEN_CSR_MODE_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VGEN_CSR_PDONE = 0x10;
        constexpr   int VGEN_CSR_PDONE_OFFSET = 4;
        constexpr   int VGEN_CSR_PDONE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VGEN_CSR_INIT_SEQ = 0x8;
        constexpr   int VGEN_CSR_INIT_SEQ_OFFSET = 3;
        constexpr   int VGEN_CSR_INIT_SEQ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VGEN_CSR_KAP = 0x4;
        constexpr   int VGEN_CSR_KAP_OFFSET = 2;
        constexpr   int VGEN_CSR_KAP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VGEN_CSR_BUSY = 0x2;
        constexpr   int VGEN_CSR_BUSY_OFFSET = 1;
        constexpr   int VGEN_CSR_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VGEN_CSR_RUN_EN = 0x1;
        constexpr   int VGEN_CSR_RUN_EN_OFFSET = 0;
        constexpr   int VGEN_CSR_RUN_EN_RESET = 0x0;
        // Definitions for MPAT_SEQ_CFG_Pg16_rev0::VGEN_CACHE_STAT
        constexpr  XDB::REG_ADDR_TYPE VGEN_CACHE_STAT = 0x1618;
        constexpr   XDB::REG_MASK_TYPE VGEN_CACHE_STAT_C15 = 0xc0000000;
        constexpr   int VGEN_CACHE_STAT_C15_OFFSET = 30;
        constexpr   int VGEN_CACHE_STAT_C15_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VGEN_CACHE_STAT_C14 = 0x30000000;
        constexpr   int VGEN_CACHE_STAT_C14_OFFSET = 28;
        constexpr   int VGEN_CACHE_STAT_C14_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VGEN_CACHE_STAT_C13 = 0xc000000;
        constexpr   int VGEN_CACHE_STAT_C13_OFFSET = 26;
        constexpr   int VGEN_CACHE_STAT_C13_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VGEN_CACHE_STAT_C12 = 0x3000000;
        constexpr   int VGEN_CACHE_STAT_C12_OFFSET = 24;
        constexpr   int VGEN_CACHE_STAT_C12_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VGEN_CACHE_STAT_C11 = 0xc00000;
        constexpr   int VGEN_CACHE_STAT_C11_OFFSET = 22;
        constexpr   int VGEN_CACHE_STAT_C11_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VGEN_CACHE_STAT_C10 = 0x300000;
        constexpr   int VGEN_CACHE_STAT_C10_OFFSET = 20;
        constexpr   int VGEN_CACHE_STAT_C10_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VGEN_CACHE_STAT_C9 = 0xc0000;
        constexpr   int VGEN_CACHE_STAT_C9_OFFSET = 18;
        constexpr   int VGEN_CACHE_STAT_C9_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VGEN_CACHE_STAT_C8 = 0x30000;
        constexpr   int VGEN_CACHE_STAT_C8_OFFSET = 16;
        constexpr   int VGEN_CACHE_STAT_C8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VGEN_CACHE_STAT_C7 = 0xc000;
        constexpr   int VGEN_CACHE_STAT_C7_OFFSET = 14;
        constexpr   int VGEN_CACHE_STAT_C7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VGEN_CACHE_STAT_C6 = 0x3000;
        constexpr   int VGEN_CACHE_STAT_C6_OFFSET = 12;
        constexpr   int VGEN_CACHE_STAT_C6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VGEN_CACHE_STAT_C5 = 0xc00;
        constexpr   int VGEN_CACHE_STAT_C5_OFFSET = 10;
        constexpr   int VGEN_CACHE_STAT_C5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VGEN_CACHE_STAT_C4 = 0x300;
        constexpr   int VGEN_CACHE_STAT_C4_OFFSET = 8;
        constexpr   int VGEN_CACHE_STAT_C4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VGEN_CACHE_STAT_C3 = 0xc0;
        constexpr   int VGEN_CACHE_STAT_C3_OFFSET = 6;
        constexpr   int VGEN_CACHE_STAT_C3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VGEN_CACHE_STAT_C2 = 0x30;
        constexpr   int VGEN_CACHE_STAT_C2_OFFSET = 4;
        constexpr   int VGEN_CACHE_STAT_C2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VGEN_CACHE_STAT_C1 = 0xc;
        constexpr   int VGEN_CACHE_STAT_C1_OFFSET = 2;
        constexpr   int VGEN_CACHE_STAT_C1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VGEN_CACHE_STAT_C0 = 0x3;
        constexpr   int VGEN_CACHE_STAT_C0_OFFSET = 0;
        constexpr   int VGEN_CACHE_STAT_C0_RESET = 0x0;
        // Definitions for MPAT_SEQ_CFG_Pg16_rev0::VGEN_CACHE_STAT_P
        constexpr  XDB::REG_ADDR_TYPE VGEN_CACHE_STAT_P = 0x161c;
        constexpr   XDB::REG_MASK_TYPE VGEN_CACHE_STAT_P_CNUM = 0x3;
        constexpr   int VGEN_CACHE_STAT_P_CNUM_OFFSET = 0;
        constexpr   int VGEN_CACHE_STAT_P_CNUM_RESET = 0x0;
        // Definitions for MPAT_SEQ_CFG_Pg16_rev0::JTC_KAP_SEG_LEN
        constexpr  XDB::REG_ADDR_TYPE JTC_KAP_SEG_LEN = 0x1620;
        constexpr   XDB::REG_MASK_TYPE JTC_KAP_SEG_LEN_VAL = 0xff;
        constexpr   int JTC_KAP_SEG_LEN_VAL_OFFSET = 0;
        constexpr   int JTC_KAP_SEG_LEN_VAL_RESET = 0x0;
        // Definitions for MPAT_SEQ_CFG_Pg16_rev0::SEQ_IPTR
        constexpr  XDB::REG_ADDR_TYPE SEQ_IPTR = 0x1624;
        constexpr   XDB::REG_MASK_TYPE SEQ_IPTR_ADR = 0xffffff80;
        constexpr   int SEQ_IPTR_ADR_OFFSET = 7;
        constexpr   int SEQ_IPTR_ADR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEQ_IPTR_OFFSET = 0x7f;
        constexpr   int SEQ_IPTR_OFFSET_OFFSET = 0;
        constexpr   int SEQ_IPTR_OFFSET_RESET = 0x0;
        // Definitions for MPAT_SEQ_CFG_Pg16_rev0::SEQ_ISEG
        constexpr  XDB::REG_ADDR_TYPE SEQ_ISEG = 0x1628;
        constexpr   XDB::REG_MASK_TYPE SEQ_ISEG_ADR = 0x3ff;
        constexpr   int SEQ_ISEG_ADR_OFFSET = 0;
        constexpr   int SEQ_ISEG_ADR_RESET = 0x0;
        // Definitions for MPAT_SEQ_CFG_Pg16_rev0::SCAN_IPTR
        constexpr  XDB::REG_ADDR_TYPE SCAN_IPTR = 0x162c;
        constexpr   XDB::REG_MASK_TYPE SCAN_IPTR_ADR = 0x7fffffff;
        constexpr   int SCAN_IPTR_ADR_OFFSET = 0;
        constexpr   int SCAN_IPTR_ADR_RESET = 0x0;
        // Definitions for MPAT_SEQ_CFG_Pg16_rev0::SCAN_ISEG
        constexpr  XDB::REG_ADDR_TYPE SCAN_ISEG = 0x1630;
        constexpr   XDB::REG_MASK_TYPE SCAN_ISEG_ADR = 0x3ff;
        constexpr   int SCAN_ISEG_ADR_OFFSET = 0;
        constexpr   int SCAN_ISEG_ADR_RESET = 0x0;
        // Definitions for MPAT_SEQ_CFG_Pg16_rev0::SEQ_GOTO_PTR
        constexpr  XDB::REG_ADDR_TYPE SEQ_GOTO_PTR = 0x1634;
        constexpr   XDB::REG_MASK_TYPE SEQ_GOTO_PTR_EN = 0x80000000;
        constexpr   int SEQ_GOTO_PTR_EN_OFFSET = 31;
        constexpr   int SEQ_GOTO_PTR_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEQ_GOTO_PTR_ADR = 0x3fffffff;
        constexpr   int SEQ_GOTO_PTR_ADR_OFFSET = 0;
        constexpr   int SEQ_GOTO_PTR_ADR_RESET = 0x0;
        // Definitions for MPAT_SEQ_CFG_Pg16_rev0::SEQ_GOTO_PTR_P
        constexpr  XDB::REG_ADDR_TYPE SEQ_GOTO_PTR_P = 0x1638;
        constexpr   XDB::REG_MASK_TYPE SEQ_GOTO_PTR_P_CNUM = 0x1f;
        constexpr   int SEQ_GOTO_PTR_P_CNUM_OFFSET = 0;
        constexpr   int SEQ_GOTO_PTR_P_CNUM_RESET = 0x0;
        // Definitions for MPAT_SEQ_CFG_Pg16_rev0::VGEN_STAT
        constexpr  XDB::REG_ADDR_TYPE VGEN_STAT = 0x163c;
        constexpr   XDB::REG_MASK_TYPE VGEN_STAT_TRUE_FAIL = 0x100000;
        constexpr   int VGEN_STAT_TRUE_FAIL_OFFSET = 20;
        constexpr   int VGEN_STAT_TRUE_FAIL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VGEN_STAT_LP2_TO = 0x80000;
        constexpr   int VGEN_STAT_LP2_TO_OFFSET = 19;
        constexpr   int VGEN_STAT_LP2_TO_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VGEN_STAT_LP1_TO = 0x40000;
        constexpr   int VGEN_STAT_LP1_TO_OFFSET = 18;
        constexpr   int VGEN_STAT_LP1_TO_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VGEN_STAT_RPT_TO = 0x20000;
        constexpr   int VGEN_STAT_RPT_TO_OFFSET = 17;
        constexpr   int VGEN_STAT_RPT_TO_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VGEN_STAT_MTCH_TO = 0x10000;
        constexpr   int VGEN_STAT_MTCH_TO_OFFSET = 16;
        constexpr   int VGEN_STAT_MTCH_TO_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VGEN_STAT_FRM = 0x200;
        constexpr   int VGEN_STAT_FRM_OFFSET = 9;
        constexpr   int VGEN_STAT_FRM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VGEN_STAT_SEQF = 0x100;
        constexpr   int VGEN_STAT_SEQF_OFFSET = 8;
        constexpr   int VGEN_STAT_SEQF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VGEN_STAT_VGEN_SEQ_FLG = 0xff;
        constexpr   int VGEN_STAT_VGEN_SEQ_FLG_OFFSET = 0;
        constexpr   int VGEN_STAT_VGEN_SEQ_FLG_RESET = 0x0;
        // Definitions for MPAT_SEQ_CFG_Pg16_rev0::SEQ_STAT_FLG
        constexpr  XDB::REG_ADDR_TYPE SEQ_STAT_FLG = 0x1640;
        constexpr   XDB::REG_MASK_TYPE SEQ_STAT_FLG_VAL = 0xff;
        constexpr   int SEQ_STAT_FLG_VAL_OFFSET = 0;
        constexpr   int SEQ_STAT_FLG_VAL_RESET = 0x0;
        // Definitions for MPAT_SEQ_CFG_Pg16_rev0::SEQ_STAT_FLG_SET
        constexpr  XDB::REG_ADDR_TYPE SEQ_STAT_FLG_SET = 0x1644;
        constexpr   XDB::REG_MASK_TYPE SEQ_STAT_FLG_SET_VAL = 0xff;
        constexpr   int SEQ_STAT_FLG_SET_VAL_OFFSET = 0;
        constexpr   int SEQ_STAT_FLG_SET_VAL_RESET = 0x0;
        // Definitions for MPAT_SEQ_CFG_Pg16_rev0::SEQ_STAT_FLG_CLR
        constexpr  XDB::REG_ADDR_TYPE SEQ_STAT_FLG_CLR = 0x1648;
        constexpr   XDB::REG_MASK_TYPE SEQ_STAT_FLG_CLR_VAL = 0xff;
        constexpr   int SEQ_STAT_FLG_CLR_VAL_OFFSET = 0;
        constexpr   int SEQ_STAT_FLG_CLR_VAL_RESET = 0x0;
        // Definitions for MPAT_SEQ_CFG_Pg16_rev0::TRIG_FLG_EN
        constexpr  XDB::REG_ADDR_TYPE TRIG_FLG_EN = 0x164c;
        constexpr   XDB::REG_MASK_TYPE TRIG_FLG_EN_VAL = 0xff;
        constexpr   int TRIG_FLG_EN_VAL_OFFSET = 0;
        constexpr   int TRIG_FLG_EN_VAL_RESET = 0x0;
        // Definitions for MPAT_SEQ_CFG_Pg16_rev0::TRIG_FLG_GEN
        constexpr  XDB::REG_ADDR_TYPE TRIG_FLG_GEN = 0x1650;
        constexpr   XDB::REG_MASK_TYPE TRIG_FLG_GEN_VAL = 0xff;
        constexpr   int TRIG_FLG_GEN_VAL_OFFSET = 0;
        constexpr   int TRIG_FLG_GEN_VAL_RESET = 0x0;
        // Definitions for MPAT_SEQ_CFG_Pg16_rev0::FCC_CSR
        constexpr  XDB::REG_ADDR_TYPE FCC_CSR = 0x1654;
        constexpr   XDB::REG_MASK_TYPE FCC_CSR_ST_HALT_FL = 0x4000;
        constexpr   int FCC_CSR_ST_HALT_FL_OFFSET = 14;
        constexpr   int FCC_CSR_ST_HALT_FL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FCC_CSR_ST_HALT = 0x1000;
        constexpr   int FCC_CSR_ST_HALT_OFFSET = 12;
        constexpr   int FCC_CSR_ST_HALT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FCC_CSR_TRIG_WE = 0x800;
        constexpr   int FCC_CSR_TRIG_WE_OFFSET = 11;
        constexpr   int FCC_CSR_TRIG_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FCC_CSR_TRIG_RSVD2 = 0x400;
        constexpr   int FCC_CSR_TRIG_RSVD2_OFFSET = 10;
        constexpr   int FCC_CSR_TRIG_RSVD2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FCC_CSR_TRIG_ON_CNT = 0x200;
        constexpr   int FCC_CSR_TRIG_ON_CNT_OFFSET = 9;
        constexpr   int FCC_CSR_TRIG_ON_CNT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FCC_CSR_TRIG_RSVD1 = 0x100;
        constexpr   int FCC_CSR_TRIG_RSVD1_OFFSET = 8;
        constexpr   int FCC_CSR_TRIG_RSVD1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FCC_CSR_IF_WE = 0x80;
        constexpr   int FCC_CSR_IF_WE_OFFSET = 7;
        constexpr   int FCC_CSR_IF_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FCC_CSR_IF_RSVD2 = 0x40;
        constexpr   int FCC_CSR_IF_RSVD2_OFFSET = 6;
        constexpr   int FCC_CSR_IF_RSVD2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FCC_CSR_IF_ON_CNT = 0x20;
        constexpr   int FCC_CSR_IF_ON_CNT_OFFSET = 5;
        constexpr   int FCC_CSR_IF_ON_CNT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FCC_CSR_IF_RSVD1 = 0x10;
        constexpr   int FCC_CSR_IF_RSVD1_OFFSET = 4;
        constexpr   int FCC_CSR_IF_RSVD1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FCC_CSR_ST_WE = 0x8;
        constexpr   int FCC_CSR_ST_WE_OFFSET = 3;
        constexpr   int FCC_CSR_ST_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FCC_CSR_ST_FL = 0x4;
        constexpr   int FCC_CSR_ST_FL_OFFSET = 2;
        constexpr   int FCC_CSR_ST_FL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FCC_CSR_ST_ON_CNT = 0x2;
        constexpr   int FCC_CSR_ST_ON_CNT_OFFSET = 1;
        constexpr   int FCC_CSR_ST_ON_CNT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FCC_CSR_ST_RSVD1 = 0x1;
        constexpr   int FCC_CSR_ST_RSVD1_OFFSET = 0;
        constexpr   int FCC_CSR_ST_RSVD1_RESET = 0x0;
        // Definitions for MPAT_SEQ_CFG_Pg16_rev0::FCC_SOC
        constexpr  XDB::REG_ADDR_TYPE FCC_SOC = 0x1658;
        constexpr   XDB::REG_MASK_TYPE FCC_SOC_CNT = 0xffffffff;
        constexpr   int FCC_SOC_CNT_OFFSET = 0;
        constexpr   int FCC_SOC_CNT_RESET = 0x0;
        // Definitions for MPAT_SEQ_CFG_Pg16_rev0::FCC_IFC
        constexpr  XDB::REG_ADDR_TYPE FCC_IFC = 0x165c;
        constexpr   XDB::REG_MASK_TYPE FCC_IFC_CNT = 0xffffffff;
        constexpr   int FCC_IFC_CNT_OFFSET = 0;
        constexpr   int FCC_IFC_CNT_RESET = 0x0;
        // Definitions for MPAT_SEQ_CFG_Pg16_rev0::FCC_TRC
        constexpr  XDB::REG_ADDR_TYPE FCC_TRC = 0x1660;
        constexpr   XDB::REG_MASK_TYPE FCC_TRC_CNT = 0xffffffff;
        constexpr   int FCC_TRC_CNT_OFFSET = 0;
        constexpr   int FCC_TRC_CNT_RESET = 0x0;
        // Definitions for MPAT_SEQ_CFG_Pg16_rev0::FCC_TSTCA
        constexpr  XDB::REG_ADDR_TYPE FCC_TSTCA = 0x1664;
        constexpr   XDB::REG_MASK_TYPE FCC_TSTCA_CNT = 0xffffffff;
        constexpr   int FCC_TSTCA_CNT_OFFSET = 0;
        constexpr   int FCC_TSTCA_CNT_RESET = 0x0;
        // Definitions for MPAT_SEQ_CFG_Pg16_rev0::FCC_TSTCB
        constexpr  XDB::REG_ADDR_TYPE FCC_TSTCB = 0x1668;
        constexpr   XDB::REG_MASK_TYPE FCC_TSTCB_CNT = 0xffffffff;
        constexpr   int FCC_TSTCB_CNT_OFFSET = 0;
        constexpr   int FCC_TSTCB_CNT_RESET = 0x0;
        // Definitions for MPAT_SEQ_CFG_Pg16_rev0::AUX_MEM_P
        constexpr  XDB::REG_ADDR_TYPE AUX_MEM_P = 0x166c;
        constexpr   XDB::REG_MASK_TYPE AUX_MEM_P_INC_WE = 0x8000;
        constexpr   int AUX_MEM_P_INC_WE_OFFSET = 15;
        constexpr   int AUX_MEM_P_INC_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AUX_MEM_P_INC = 0x4000;
        constexpr   int AUX_MEM_P_INC_OFFSET = 14;
        constexpr   int AUX_MEM_P_INC_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE AUX_MEM_P_PTR_WE = 0x2000;
        constexpr   int AUX_MEM_P_PTR_WE_OFFSET = 13;
        constexpr   int AUX_MEM_P_PTR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AUX_MEM_P_PTR = 0x1fff;
        constexpr   int AUX_MEM_P_PTR_OFFSET = 0;
        constexpr   int AUX_MEM_P_PTR_RESET = 0x0;
        // Definitions for MPAT_SEQ_CFG_Pg16_rev0::AUX_MEM_DAT0
        constexpr  XDB::REG_ADDR_TYPE AUX_MEM_DAT0 = 0x1670;
        constexpr   XDB::REG_MASK_TYPE AUX_MEM_DAT0_DATA = 0xffffffff;
        constexpr   int AUX_MEM_DAT0_DATA_OFFSET = 0;
        constexpr   int AUX_MEM_DAT0_DATA_RESET = 0x0;
        // Definitions for MPAT_SEQ_CFG_Pg16_rev0::RPTI_MEM
        constexpr  XDB::REG_ADDR_TYPE RPTI_MEM = 0x1674;
        constexpr   XDB::REG_MASK_TYPE RPTI_MEM_DAT = 0xffffffff;
        constexpr   int RPTI_MEM_DAT_OFFSET = 0;
        // Definitions for MPAT_SEQ_CFG_Pg16_rev0::RPTI_MEM_P
        constexpr  XDB::REG_ADDR_TYPE RPTI_MEM_P = 0x1678;
        constexpr   XDB::REG_MASK_TYPE RPTI_MEM_P_ADR = 0x3ff;
        constexpr   int RPTI_MEM_P_ADR_OFFSET = 0;
        constexpr   int RPTI_MEM_P_ADR_RESET = 0x0;
        // Definitions for MPAT_SEQ_CFG_Pg16_rev0::RT_DELAY
        constexpr  XDB::REG_ADDR_TYPE RT_DELAY = 0x167c;
        constexpr   XDB::REG_MASK_TYPE RT_DELAY_DEL = 0xff;
        constexpr   int RT_DELAY_DEL_OFFSET = 0;
        constexpr   int RT_DELAY_DEL_RESET = 0x1;
        // Definitions for MPAT_SEQ_CFG_Pg16_rev0::AUX_MEM_DEBUG
        constexpr  XDB::REG_ADDR_TYPE AUX_MEM_DEBUG = 0x1680;
        constexpr   XDB::REG_MASK_TYPE AUX_MEM_DEBUG_REP1 = 0x2;
        constexpr   int AUX_MEM_DEBUG_REP1_OFFSET = 1;
        constexpr   int AUX_MEM_DEBUG_REP1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AUX_MEM_DEBUG_DEC1 = 0x1;
        constexpr   int AUX_MEM_DEBUG_DEC1_OFFSET = 0;
        constexpr   int AUX_MEM_DEBUG_DEC1_RESET = 0x0;
        // Definitions for MPAT_SEQ_CFG_Pg16_rev0::VMC_DBG_IPTR_CRC
        constexpr  XDB::REG_ADDR_TYPE VMC_DBG_IPTR_CRC = 0x1684;
        constexpr   XDB::REG_MASK_TYPE VMC_DBG_IPTR_CRC_DAT = 0xffffffff;
        constexpr   int VMC_DBG_IPTR_CRC_DAT_OFFSET = 0;
        constexpr   int VMC_DBG_IPTR_CRC_DAT_RESET = 0xffffffff;
        // Definitions for MPAT_SEQ_CFG_Pg16_rev0::VMC_GSF_CSR
        constexpr  XDB::REG_ADDR_TYPE VMC_GSF_CSR = 0x168c;
        constexpr   XDB::REG_MASK_TYPE VMC_GSF_CSR_PINGED = 0x20000;
        constexpr   int VMC_GSF_CSR_PINGED_OFFSET = 17;
        constexpr   int VMC_GSF_CSR_PINGED_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VMC_GSF_CSR_PING = 0x10000;
        constexpr   int VMC_GSF_CSR_PING_OFFSET = 16;
        constexpr   int VMC_GSF_CSR_PING_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VMC_GSF_CSR_RTD = 0xfe00;
        constexpr   int VMC_GSF_CSR_RTD_OFFSET = 9;
        constexpr   int VMC_GSF_CSR_RTD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VMC_GSF_CSR_LPBK_WE = 0x100;
        constexpr   int VMC_GSF_CSR_LPBK_WE_OFFSET = 8;
        constexpr   XDB::REG_MASK_TYPE VMC_GSF_CSR_LPBK = 0x80;
        constexpr   int VMC_GSF_CSR_LPBK_OFFSET = 7;
        constexpr   int VMC_GSF_CSR_LPBK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE VMC_GSF_CSR_DLY_WE = 0x40;
        constexpr   int VMC_GSF_CSR_DLY_WE_OFFSET = 6;
        constexpr   XDB::REG_MASK_TYPE VMC_GSF_CSR_DLY = 0x3f;
        constexpr   int VMC_GSF_CSR_DLY_OFFSET = 0;
        constexpr   int VMC_GSF_CSR_DLY_RESET = 0x0;
        // Definitions for MPAT_SEQ_CFG_Pg16_rev0::VGEN_FRAME
        constexpr  XDB::REG_ADDR_TYPE VGEN_FRAME = 0x1690;
        constexpr   XDB::REG_MASK_TYPE VGEN_FRAME_LGTH = 0xffff;
        constexpr   int VGEN_FRAME_LGTH_OFFSET = 0;
        constexpr   int VGEN_FRAME_LGTH_RESET = 0x640;
        // Definitions for MPAT_SEQ_CFG_Pg16_rev0::KAP_END_CNT
        constexpr  XDB::REG_ADDR_TYPE KAP_END_CNT = 0x1694;
        constexpr   XDB::REG_MASK_TYPE KAP_END_CNT_CNT = 0xffff;
        constexpr   int KAP_END_CNT_CNT_OFFSET = 0;
        constexpr   int KAP_END_CNT_CNT_RESET = 0x0;
        // Definitions for MPAT_SEQ_CFG_Pg16_rev0::LAST_IPTR
        constexpr  XDB::REG_ADDR_TYPE LAST_IPTR = 0x1698;
        constexpr   XDB::REG_MASK_TYPE LAST_IPTR_ADR = 0x3fffffff;
        constexpr   int LAST_IPTR_ADR_OFFSET = 0;
        constexpr   int LAST_IPTR_ADR_RESET = 0x0;
        // Definitions for MPAT_SEQ_CFG_Pg16_rev0::DEBUG_OL_1
        constexpr  XDB::REG_ADDR_TYPE DEBUG_OL_1 = 0x16f0;
        constexpr   XDB::REG_MASK_TYPE DEBUG_OL_1_VAL = 0xffffffff;
        constexpr   int DEBUG_OL_1_VAL_OFFSET = 0;
        constexpr   int DEBUG_OL_1_VAL_RESET = 0x0;
        // Definitions for MPAT_SEQ_CFG_Pg16_rev0::DEBUG_OL_2
        constexpr  XDB::REG_ADDR_TYPE DEBUG_OL_2 = 0x16f4;
        constexpr   XDB::REG_MASK_TYPE DEBUG_OL_2_VAL = 0xffffffff;
        constexpr   int DEBUG_OL_2_VAL_OFFSET = 0;
        constexpr   int DEBUG_OL_2_VAL_RESET = 0x0;
        // Definitions for MPAT_SEQ_CFG_Pg16_rev0::DEBUG_OL_3
        constexpr  XDB::REG_ADDR_TYPE DEBUG_OL_3 = 0x16f8;
        constexpr   XDB::REG_MASK_TYPE DEBUG_OL_3_VAL = 0xffffffff;
        constexpr   int DEBUG_OL_3_VAL_OFFSET = 0;
        constexpr   int DEBUG_OL_3_VAL_RESET = 0x0;
        // Definitions for MPAT_SEQ_CFG_Pg16_rev0::DEBUG_OL_4
        constexpr  XDB::REG_ADDR_TYPE DEBUG_OL_4 = 0x16fc;
        constexpr   XDB::REG_MASK_TYPE DEBUG_OL_4_VAL = 0xffffffff;
        constexpr   int DEBUG_OL_4_VAL_OFFSET = 0;
        constexpr   int DEBUG_OL_4_VAL_RESET = 0x0;
      // End Module MPAT_SEQ_CFG_Pg16
      // Begin Module MPAT_CAPTURE_CFG_Pg17
        // Definitions for MPAT_CAPTURE_CFG_Pg17_rev0::CGEN_CSR
        constexpr  XDB::REG_ADDR_TYPE CGEN_CSR = 0x1700;
        constexpr   XDB::REG_MASK_TYPE CGEN_CSR_FIFO_USEDW = 0x7f000000;
        constexpr   int CGEN_CSR_FIFO_USEDW_OFFSET = 24;
        constexpr   int CGEN_CSR_FIFO_USEDW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CGEN_CSR_FIFO_EQ_CNT = 0x400000;
        constexpr   int CGEN_CSR_FIFO_EQ_CNT_OFFSET = 22;
        constexpr   int CGEN_CSR_FIFO_EQ_CNT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CGEN_CSR_FIFO_UF = 0x200000;
        constexpr   int CGEN_CSR_FIFO_UF_OFFSET = 21;
        constexpr   int CGEN_CSR_FIFO_UF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CGEN_CSR_FIFO_OF = 0x100000;
        constexpr   int CGEN_CSR_FIFO_OF_OFFSET = 20;
        constexpr   int CGEN_CSR_FIFO_OF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CGEN_CSR_SNG_STP = 0x80000;
        constexpr   int CGEN_CSR_SNG_STP_OFFSET = 19;
        constexpr   int CGEN_CSR_SNG_STP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CGEN_CSR_DBG_EN = 0x40000;
        constexpr   int CGEN_CSR_DBG_EN_OFFSET = 18;
        constexpr   int CGEN_CSR_DBG_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CGEN_CSR_DBG_MD = 0x10000;
        constexpr   int CGEN_CSR_DBG_MD_OFFSET = 16;
        constexpr   int CGEN_CSR_DBG_MD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CGEN_CSR_SOFT_RST = 0x8000;
        constexpr   int CGEN_CSR_SOFT_RST_OFFSET = 15;
        constexpr   int CGEN_CSR_SOFT_RST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CGEN_CSR_HARD_RST = 0x4000;
        constexpr   int CGEN_CSR_HARD_RST_OFFSET = 14;
        constexpr   int CGEN_CSR_HARD_RST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CGEN_CSR_TCI_MD_WE = 0x2000;
        constexpr   int CGEN_CSR_TCI_MD_WE_OFFSET = 13;
        constexpr   int CGEN_CSR_TCI_MD_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CGEN_CSR_TCI_MD = 0x1000;
        constexpr   int CGEN_CSR_TCI_MD_OFFSET = 12;
        constexpr   int CGEN_CSR_TCI_MD_RESET = 0x0;
        // Definitions for MPAT_CAPTURE_CFG_Pg17_rev0::CSC_DATA
        constexpr  XDB::REG_ADDR_TYPE CSC_DATA = 0x1704;
        constexpr   XDB::REG_MASK_TYPE CSC_DATA_VAL = 0x3fffffff;
        constexpr   int CSC_DATA_VAL_OFFSET = 0;
        constexpr   int CSC_DATA_VAL_RESET = 0x0;
        // Definitions for MPAT_CAPTURE_CFG_Pg17_rev0::CSC_FAIL
        constexpr  XDB::REG_ADDR_TYPE CSC_FAIL = 0x1708;
        constexpr   XDB::REG_MASK_TYPE CSC_FAIL_VAL = 0x3fffffff;
        constexpr   int CSC_FAIL_VAL_OFFSET = 0;
        constexpr   int CSC_FAIL_VAL_RESET = 0x0;
        // Definitions for MPAT_CAPTURE_CFG_Pg17_rev0::CGEN_CYC_CNT
        constexpr  XDB::REG_ADDR_TYPE CGEN_CYC_CNT = 0x170c;
        constexpr   XDB::REG_MASK_TYPE CGEN_CYC_CNT_VAL = 0xffffffff;
        constexpr   int CGEN_CYC_CNT_VAL_OFFSET = 0;
        constexpr   int CGEN_CYC_CNT_VAL_RESET = 0x0;
        // Definitions for MPAT_CAPTURE_CFG_Pg17_rev0::CGEN_TRIG_CNT
        constexpr  XDB::REG_ADDR_TYPE CGEN_TRIG_CNT = 0x1710;
        constexpr   XDB::REG_MASK_TYPE CGEN_TRIG_CNT_VAL = 0xffffffff;
        constexpr   int CGEN_TRIG_CNT_VAL_OFFSET = 0;
        constexpr   int CGEN_TRIG_CNT_VAL_RESET = 0x0;
        // Definitions for MPAT_CAPTURE_CFG_Pg17_rev0::CGEN_DATA_LEN
        constexpr  XDB::REG_ADDR_TYPE CGEN_DATA_LEN = 0x1714;
        constexpr   XDB::REG_MASK_TYPE CGEN_DATA_LEN_VAL = 0x1fffffff;
        constexpr   int CGEN_DATA_LEN_VAL_OFFSET = 0;
        constexpr   int CGEN_DATA_LEN_VAL_RESET = 0x1fffffff;
        // Definitions for MPAT_CAPTURE_CFG_Pg17_rev0::CGEN_FAIL_LEN
        constexpr  XDB::REG_ADDR_TYPE CGEN_FAIL_LEN = 0x1718;
        constexpr   XDB::REG_MASK_TYPE CGEN_FAIL_LEN_VAL = 0x1fffffff;
        constexpr   int CGEN_FAIL_LEN_VAL_OFFSET = 0;
        constexpr   int CGEN_FAIL_LEN_VAL_RESET = 0x1fffffff;
        // Definitions for MPAT_CAPTURE_CFG_Pg17_rev0::CGEN_INPUT_FILT_CSR
        constexpr  XDB::REG_ADDR_TYPE CGEN_INPUT_FILT_CSR = 0x171c;
        constexpr   XDB::REG_MASK_TYPE CGEN_INPUT_FILT_CSR_FC_LEN_REACH = 0x8000000;
        constexpr   int CGEN_INPUT_FILT_CSR_FC_LEN_REACH_OFFSET = 27;
        constexpr   int CGEN_INPUT_FILT_CSR_FC_LEN_REACH_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CGEN_INPUT_FILT_CSR_DC_LEN_REACH = 0x4000000;
        constexpr   int CGEN_INPUT_FILT_CSR_DC_LEN_REACH_OFFSET = 26;
        constexpr   int CGEN_INPUT_FILT_CSR_DC_LEN_REACH_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CGEN_INPUT_FILT_CSR_TRIG = 0x2000000;
        constexpr   int CGEN_INPUT_FILT_CSR_TRIG_OFFSET = 25;
        constexpr   int CGEN_INPUT_FILT_CSR_TRIG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CGEN_INPUT_FILT_CSR_ARM = 0x1000000;
        constexpr   int CGEN_INPUT_FILT_CSR_ARM_OFFSET = 24;
        constexpr   int CGEN_INPUT_FILT_CSR_ARM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CGEN_INPUT_FILT_CSR_QUAL_WE = 0x8000;
        constexpr   int CGEN_INPUT_FILT_CSR_QUAL_WE_OFFSET = 15;
        constexpr   int CGEN_INPUT_FILT_CSR_QUAL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CGEN_INPUT_FILT_CSR_FC_QUAL_MD = 0xc00;
        constexpr   int CGEN_INPUT_FILT_CSR_FC_QUAL_MD_OFFSET = 10;
        constexpr   int CGEN_INPUT_FILT_CSR_FC_QUAL_MD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CGEN_INPUT_FILT_CSR_DC_QUAL_MD = 0x300;
        constexpr   int CGEN_INPUT_FILT_CSR_DC_QUAL_MD_OFFSET = 8;
        constexpr   int CGEN_INPUT_FILT_CSR_DC_QUAL_MD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CGEN_INPUT_FILT_CSR_ARM_TRIG_WE = 0x80;
        constexpr   int CGEN_INPUT_FILT_CSR_ARM_TRIG_WE_OFFSET = 7;
        constexpr   int CGEN_INPUT_FILT_CSR_ARM_TRIG_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CGEN_INPUT_FILT_CSR_TRIG_MD = 0x70;
        constexpr   int CGEN_INPUT_FILT_CSR_TRIG_MD_OFFSET = 4;
        constexpr   int CGEN_INPUT_FILT_CSR_TRIG_MD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CGEN_INPUT_FILT_CSR_ARM_MD = 0x7;
        constexpr   int CGEN_INPUT_FILT_CSR_ARM_MD_OFFSET = 0;
        constexpr   int CGEN_INPUT_FILT_CSR_ARM_MD_RESET = 0x0;
        // Definitions for MPAT_CAPTURE_CFG_Pg17_rev0::CGEN_ARM_ADR
        constexpr  XDB::REG_ADDR_TYPE CGEN_ARM_ADR = 0x1720;
        constexpr   XDB::REG_MASK_TYPE CGEN_ARM_ADR_ADR = 0x3fffffff;
        constexpr   int CGEN_ARM_ADR_ADR_OFFSET = 0;
        constexpr   int CGEN_ARM_ADR_ADR_RESET = 0x0;
        // Definitions for MPAT_CAPTURE_CFG_Pg17_rev0::MPAT_SERDES_CSR
        constexpr  XDB::REG_ADDR_TYPE MPAT_SERDES_CSR = 0x1724;
        constexpr   XDB::REG_MASK_TYPE MPAT_SERDES_CSR_MMCM_LCK = 0x200000;
        constexpr   int MPAT_SERDES_CSR_MMCM_LCK_OFFSET = 21;
        constexpr   int MPAT_SERDES_CSR_MMCM_LCK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MPAT_SERDES_CSR_HARD_ERR = 0x100000;
        constexpr   int MPAT_SERDES_CSR_HARD_ERR_OFFSET = 20;
        constexpr   int MPAT_SERDES_CSR_HARD_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MPAT_SERDES_CSR_SOFT_ERR = 0x80000;
        constexpr   int MPAT_SERDES_CSR_SOFT_ERR_OFFSET = 19;
        constexpr   int MPAT_SERDES_CSR_SOFT_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MPAT_SERDES_CSR_CHANNEL_UP = 0x40000;
        constexpr   int MPAT_SERDES_CSR_CHANNEL_UP_OFFSET = 18;
        constexpr   int MPAT_SERDES_CSR_CHANNEL_UP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MPAT_SERDES_CSR_LANE_UP = 0x3fffc;
        constexpr   int MPAT_SERDES_CSR_LANE_UP_OFFSET = 2;
        constexpr   int MPAT_SERDES_CSR_LANE_UP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MPAT_SERDES_CSR_BIST_WE = 0x2;
        constexpr   int MPAT_SERDES_CSR_BIST_WE_OFFSET = 1;
        constexpr   int MPAT_SERDES_CSR_BIST_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MPAT_SERDES_CSR_BIST = 0x1;
        constexpr   int MPAT_SERDES_CSR_BIST_OFFSET = 0;
        constexpr   int MPAT_SERDES_CSR_BIST_RESET = 0x0;
        // Definitions for MPAT_CAPTURE_CFG_Pg17_rev0::MPAT_SERDES_DAT
        constexpr  XDB::REG_ADDR_TYPE MPAT_SERDES_DAT = 0x1728;
        constexpr   XDB::REG_MASK_TYPE MPAT_SERDES_DAT_CRCDAT = 0xffff0000;
        constexpr   int MPAT_SERDES_DAT_CRCDAT_OFFSET = 16;
        constexpr   int MPAT_SERDES_DAT_CRCDAT_RESET = 0x1234;
        constexpr   XDB::REG_MASK_TYPE MPAT_SERDES_DAT_DATCNT = 0xffff;
        constexpr   int MPAT_SERDES_DAT_DATCNT_OFFSET = 0;
        constexpr   int MPAT_SERDES_DAT_DATCNT_RESET = 0x0;
        // Definitions for MPAT_CAPTURE_CFG_Pg17_rev0::DLY_CNT_CSR
        constexpr  XDB::REG_ADDR_TYPE DLY_CNT_CSR = 0x172c;
        XDB__REG_STRING_TYPE  DLY_CNT_CSR_RESOURCES = "0-83";
        constexpr   XDB::REG_MASK_TYPE DLY_CNT_CSR_SCLK_DET = 0x80000000;
        constexpr   int DLY_CNT_CSR_SCLK_DET_OFFSET = 31;
        constexpr   int DLY_CNT_CSR_SCLK_DET_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DLY_CNT_CSR_CNT_RB = 0x1ffffe;
        constexpr   int DLY_CNT_CSR_CNT_RB_OFFSET = 1;
        constexpr   int DLY_CNT_CSR_CNT_RB_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DLY_CNT_CSR_CNT_EN = 0x1;
        constexpr   int DLY_CNT_CSR_CNT_EN_OFFSET = 0;
        constexpr   int DLY_CNT_CSR_CNT_EN_RESET = 0x0;
        // Definitions for MPAT_CAPTURE_CFG_Pg17_rev0::DLY_CNT_CTL
        constexpr  XDB::REG_ADDR_TYPE DLY_CNT_CTL = 0x1730;
        constexpr   XDB::REG_MASK_TYPE DLY_CNT_CTL_WINDOW = 0xfffff;
        constexpr   int DLY_CNT_CTL_WINDOW_OFFSET = 0;
        constexpr   int DLY_CNT_CTL_WINDOW_RESET = 0x1;
        // Definitions for MPAT_CAPTURE_CFG_Pg17_rev0::CGEN_MSK
        constexpr  XDB::REG_ADDR_TYPE CGEN_MSK = 0x1734;
        XDB__REG_STRING_TYPE  CGEN_MSK_RESOURCES = "0-83";
        constexpr   XDB::REG_MASK_TYPE CGEN_MSK_CNT = 0xf;
        constexpr   int CGEN_MSK_CNT_OFFSET = 0;
        constexpr   int CGEN_MSK_CNT_RESET = 0x8;
        // Definitions for MPAT_CAPTURE_CFG_Pg17_rev0::MPAT_SERDES_DRP
        constexpr  XDB::REG_ADDR_TYPE MPAT_SERDES_DRP = 0x1738;
        constexpr   XDB::REG_MASK_TYPE MPAT_SERDES_DRP_BSY = 0x80000000;
        constexpr   int MPAT_SERDES_DRP_BSY_OFFSET = 31;
        constexpr   int MPAT_SERDES_DRP_BSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MPAT_SERDES_DRP_WR_REQ = 0x40000000;
        constexpr   int MPAT_SERDES_DRP_WR_REQ_OFFSET = 30;
        constexpr   int MPAT_SERDES_DRP_WR_REQ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MPAT_SERDES_DRP_RD_REQ = 0x20000000;
        constexpr   int MPAT_SERDES_DRP_RD_REQ_OFFSET = 29;
        constexpr   int MPAT_SERDES_DRP_RD_REQ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MPAT_SERDES_DRP_ADR = 0x1ff00000;
        constexpr   int MPAT_SERDES_DRP_ADR_OFFSET = 20;
        constexpr   int MPAT_SERDES_DRP_ADR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MPAT_SERDES_DRP_LANE = 0xf0000;
        constexpr   int MPAT_SERDES_DRP_LANE_OFFSET = 16;
        constexpr   int MPAT_SERDES_DRP_LANE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MPAT_SERDES_DRP_DAT = 0xffff;
        constexpr   int MPAT_SERDES_DRP_DAT_OFFSET = 0;
        constexpr   int MPAT_SERDES_DRP_DAT_RESET = 0x0;
        // Definitions for MPAT_CAPTURE_CFG_Pg17_rev0::PFC_FAIL
        constexpr  XDB::REG_ADDR_TYPE PFC_FAIL = 0x173c;
        XDB__REG_STRING_TYPE  PFC_FAIL_RESOURCES = "0,32..83";
        constexpr   XDB::REG_MASK_TYPE PFC_FAIL_FAIL = 0xffffffff;
        constexpr   int PFC_FAIL_FAIL_OFFSET = 0;
        constexpr   int PFC_FAIL_FAIL_RESET = 0x0;
        // Definitions for MPAT_CAPTURE_CFG_Pg17_rev0::PFC_FAIL_CNT
        constexpr  XDB::REG_ADDR_TYPE PFC_FAIL_CNT = 0x1740;
        XDB__REG_STRING_TYPE  PFC_FAIL_CNT_RESOURCES = "0-83";
        constexpr   XDB::REG_MASK_TYPE PFC_FAIL_CNT_WRAP = 0x80000000;
        constexpr   int PFC_FAIL_CNT_WRAP_OFFSET = 31;
        constexpr   int PFC_FAIL_CNT_WRAP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PFC_FAIL_CNT_VAL = 0x7fffffff;
        constexpr   int PFC_FAIL_CNT_VAL_OFFSET = 0;
        constexpr   int PFC_FAIL_CNT_VAL_RESET = 0x0;
        // Definitions for MPAT_CAPTURE_CFG_Pg17_rev0::GFC_FAIL_CNT
        constexpr  XDB::REG_ADDR_TYPE GFC_FAIL_CNT = 0x1744;
        constexpr   XDB::REG_MASK_TYPE GFC_FAIL_CNT_WRAP = 0x80000000;
        constexpr   int GFC_FAIL_CNT_WRAP_OFFSET = 31;
        constexpr   int GFC_FAIL_CNT_WRAP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE GFC_FAIL_CNT_VAL = 0x7fffffff;
        constexpr   int GFC_FAIL_CNT_VAL_OFFSET = 0;
        constexpr   int GFC_FAIL_CNT_VAL_RESET = 0x0;
        // Definitions for MPAT_CAPTURE_CFG_Pg17_rev0::MATCH_FND_P
        constexpr  XDB::REG_ADDR_TYPE MATCH_FND_P = 0x1748;
        constexpr   XDB::REG_MASK_TYPE MATCH_FND_P_INC_WE = 0x400;
        constexpr   int MATCH_FND_P_INC_WE_OFFSET = 10;
        constexpr   int MATCH_FND_P_INC_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MATCH_FND_P_INC = 0x200;
        constexpr   int MATCH_FND_P_INC_OFFSET = 9;
        constexpr   int MATCH_FND_P_INC_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE MATCH_FND_P_ADR_WE = 0x100;
        constexpr   int MATCH_FND_P_ADR_WE_OFFSET = 8;
        constexpr   int MATCH_FND_P_ADR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MATCH_FND_P_ADR = 0x3f;
        constexpr   int MATCH_FND_P_ADR_OFFSET = 0;
        constexpr   int MATCH_FND_P_ADR_RESET = 0x0;
        // Definitions for MPAT_CAPTURE_CFG_Pg17_rev0::MATCH_FND_DAT
        constexpr  XDB::REG_ADDR_TYPE MATCH_FND_DAT = 0x174c;
        constexpr   XDB::REG_MASK_TYPE MATCH_FND_DAT_OS = 0xe;
        constexpr   int MATCH_FND_DAT_OS_OFFSET = 1;
        constexpr   XDB::REG_MASK_TYPE MATCH_FND_DAT_STAT = 0x1;
        constexpr   int MATCH_FND_DAT_STAT_OFFSET = 0;
        // Definitions for MPAT_CAPTURE_CFG_Pg17_rev0::MATCH_FND_CSR
        constexpr  XDB::REG_ADDR_TYPE MATCH_FND_CSR = 0x1750;
        constexpr   XDB::REG_MASK_TYPE MATCH_FND_CSR_CLR_MATCH_ENG = 0x8;
        constexpr   int MATCH_FND_CSR_CLR_MATCH_ENG_OFFSET = 3;
        constexpr   int MATCH_FND_CSR_CLR_MATCH_ENG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MATCH_FND_CSR_CLR_MATCH_RAM = 0x4;
        constexpr   int MATCH_FND_CSR_CLR_MATCH_RAM_OFFSET = 2;
        constexpr   int MATCH_FND_CSR_CLR_MATCH_RAM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MATCH_FND_CSR_TX_COR_BYPASS_WE = 0x2;
        constexpr   int MATCH_FND_CSR_TX_COR_BYPASS_WE_OFFSET = 1;
        constexpr   int MATCH_FND_CSR_TX_COR_BYPASS_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MATCH_FND_CSR_TX_COR_BYPASS = 0x1;
        constexpr   int MATCH_FND_CSR_TX_COR_BYPASS_OFFSET = 0;
        constexpr   int MATCH_FND_CSR_TX_COR_BYPASS_RESET = 0x0;
        // Definitions for MPAT_CAPTURE_CFG_Pg17_rev0::MPAT_SNOOP
        constexpr  XDB::REG_ADDR_TYPE MPAT_SNOOP = 0x1788;
        constexpr   XDB::REG_MASK_TYPE MPAT_SNOOP_FAIL_DAT = 0x80000000;
        constexpr   int MPAT_SNOOP_FAIL_DAT_OFFSET = 31;
        constexpr   XDB::REG_MASK_TYPE MPAT_SNOOP_FAIL_LEN = 0x40000000;
        constexpr   int MPAT_SNOOP_FAIL_LEN_OFFSET = 30;
        constexpr   XDB::REG_MASK_TYPE MPAT_SNOOP_OFFSET = 0x30000000;
        constexpr   int MPAT_SNOOP_OFFSET_OFFSET = 28;
        constexpr   XDB::REG_MASK_TYPE MPAT_SNOOP_LEARN = 0x8000000;
        constexpr   int MPAT_SNOOP_LEARN_OFFSET = 27;
        constexpr   XDB::REG_MASK_TYPE MPAT_SNOOP_DAT = 0xffffff;
        constexpr   int MPAT_SNOOP_DAT_OFFSET = 0;
      // End Module MPAT_CAPTURE_CFG_Pg17
      // Begin Module XPAT_CAPTURE_CFG_Pg7
        // Definitions for XPAT_CAPTURE_CFG_Pg7_rev0::CLC_PTR
        constexpr  XDB::REG_ADDR_TYPE CLC_PTR = 0x700;
        constexpr   XDB::REG_MASK_TYPE CLC_PTR_DATA_MD = 0x20000000;
        constexpr   int CLC_PTR_DATA_MD_OFFSET = 29;
        constexpr   int CLC_PTR_DATA_MD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CLC_PTR_ADR = 0x1fffffff;
        constexpr   int CLC_PTR_ADR_OFFSET = 0;
        constexpr   int CLC_PTR_ADR_RESET = 0x0;
        // Definitions for XPAT_CAPTURE_CFG_Pg7_rev0::CLC_CSR
        constexpr  XDB::REG_ADDR_TYPE CLC_CSR = 0x704;
        constexpr   XDB::REG_MASK_TYPE CLC_CSR_CL_OF = 0x20000000;
        constexpr   int CLC_CSR_CL_OF_OFFSET = 29;
        constexpr   int CLC_CSR_CL_OF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CLC_CSR_CLCTL_SM = 0x1f000000;
        constexpr   int CLC_CSR_CLCTL_SM_OFFSET = 24;
        constexpr   int CLC_CSR_CLCTL_SM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CLC_CSR_DIRTY = 0x300000;
        constexpr   int CLC_CSR_DIRTY_OFFSET = 20;
        constexpr   int CLC_CSR_DIRTY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CLC_CSR_VALID = 0x30000;
        constexpr   int CLC_CSR_VALID_OFFSET = 16;
        constexpr   int CLC_CSR_VALID_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CLC_CSR_CLC_RST = 0x8000;
        constexpr   int CLC_CSR_CLC_RST_OFFSET = 15;
        constexpr   int CLC_CSR_CLC_RST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CLC_CSR_FLUSH_NOW = 0x200;
        constexpr   int CLC_CSR_FLUSH_NOW_OFFSET = 9;
        constexpr   int CLC_CSR_FLUSH_NOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CLC_CSR_FETCH_NOW = 0x100;
        constexpr   int CLC_CSR_FETCH_NOW_OFFSET = 8;
        constexpr   int CLC_CSR_FETCH_NOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CLC_CSR_HS_RC_WE = 0x2;
        constexpr   int CLC_CSR_HS_RC_WE_OFFSET = 1;
        constexpr   XDB::REG_MASK_TYPE CLC_CSR_HS_RC = 0x1;
        constexpr   int CLC_CSR_HS_RC_OFFSET = 0;
        constexpr   int CLC_CSR_HS_RC_RESET = 0x0;
        // Definitions for XPAT_CAPTURE_CFG_Pg7_rev0::CLC_DAT_0
        constexpr  XDB::REG_ADDR_TYPE CLC_DAT_0 = 0x70c;
        constexpr   XDB::REG_MASK_TYPE CLC_DAT_0_DATA = 0xffffffff;
        constexpr   int CLC_DAT_0_DATA_OFFSET = 0;
        // Definitions for XPAT_CAPTURE_CFG_Pg7_rev0::CLC_DAT_1
        constexpr  XDB::REG_ADDR_TYPE CLC_DAT_1 = 0x710;
        constexpr   XDB::REG_MASK_TYPE CLC_DAT_1_DATA = 0xffffffff;
        constexpr   int CLC_DAT_1_DATA_OFFSET = 0;
        // Definitions for XPAT_CAPTURE_CFG_Pg7_rev0::CSC_DATA_PTR
        constexpr  XDB::REG_ADDR_TYPE CSC_DATA_PTR = 0x744;
        constexpr   XDB::REG_MASK_TYPE CSC_DATA_PTR_ADR = 0x1fffffff;
        constexpr   int CSC_DATA_PTR_ADR_OFFSET = 0;
        constexpr   int CSC_DATA_PTR_ADR_RESET = 0x0;
        // Definitions for XPAT_CAPTURE_CFG_Pg7_rev0::CSC_FAIL_PTR
        constexpr  XDB::REG_ADDR_TYPE CSC_FAIL_PTR = 0x714;
        constexpr   XDB::REG_MASK_TYPE CSC_FAIL_PTR_ADR = 0x1fffffff;
        constexpr   int CSC_FAIL_PTR_ADR_OFFSET = 0;
        constexpr   int CSC_FAIL_PTR_ADR_RESET = 0x0;
        // Definitions for XPAT_CAPTURE_CFG_Pg7_rev0::CSC_CSR
        constexpr  XDB::REG_ADDR_TYPE CSC_CSR = 0x718;
        constexpr   XDB::REG_MASK_TYPE CSC_CSR_BUSY = 0x80000000;
        constexpr   int CSC_CSR_BUSY_OFFSET = 31;
        constexpr   int CSC_CSR_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CSC_CSR_CSCTL_SM = 0x7c000000;
        constexpr   int CSC_CSR_CSCTL_SM_OFFSET = 26;
        constexpr   int CSC_CSR_CSCTL_SM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CSC_CSR_FAIL_CAPT_OVF = 0x2000000;
        constexpr   int CSC_CSR_FAIL_CAPT_OVF_OFFSET = 25;
        constexpr   int CSC_CSR_FAIL_CAPT_OVF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CSC_CSR_CSC_FAIL_MEM_END = 0x1000000;
        constexpr   int CSC_CSR_CSC_FAIL_MEM_END_OFFSET = 24;
        constexpr   int CSC_CSR_CSC_FAIL_MEM_END_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CSC_CSR_DATA_CAPT_OVF = 0x800000;
        constexpr   int CSC_CSR_DATA_CAPT_OVF_OFFSET = 23;
        constexpr   int CSC_CSR_DATA_CAPT_OVF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CSC_CSR_CSC_DATA_MEM_END = 0x400000;
        constexpr   int CSC_CSR_CSC_DATA_MEM_END_OFFSET = 22;
        constexpr   int CSC_CSR_CSC_DATA_MEM_END_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CSC_CSR_DIRTY = 0x300000;
        constexpr   int CSC_CSR_DIRTY_OFFSET = 20;
        constexpr   int CSC_CSR_DIRTY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CSC_CSR_VALID = 0x30000;
        constexpr   int CSC_CSR_VALID_OFFSET = 16;
        constexpr   int CSC_CSR_VALID_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CSC_CSR_CSC_RST = 0x8000;
        constexpr   int CSC_CSR_CSC_RST_OFFSET = 15;
        constexpr   int CSC_CSR_CSC_RST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CSC_CSR_FLUSH_NOW = 0x200;
        constexpr   int CSC_CSR_FLUSH_NOW_OFFSET = 9;
        constexpr   int CSC_CSR_FLUSH_NOW_RESET = 0x0;
        // Definitions for XPAT_CAPTURE_CFG_Pg7_rev0::DCM_MAP_P
        constexpr  XDB::REG_ADDR_TYPE DCM_MAP_P = 0x71c;
        constexpr   XDB::REG_MASK_TYPE DCM_MAP_P_CLR_MAP = 0x40000;
        constexpr   int DCM_MAP_P_CLR_MAP_OFFSET = 18;
        constexpr   int DCM_MAP_P_CLR_MAP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCM_MAP_P_VEC_DATA_MD_WE = 0x20000;
        constexpr   int DCM_MAP_P_VEC_DATA_MD_WE_OFFSET = 17;
        constexpr   int DCM_MAP_P_VEC_DATA_MD_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCM_MAP_P_VEC_DATA_MD = 0x10000;
        constexpr   int DCM_MAP_P_VEC_DATA_MD_OFFSET = 16;
        constexpr   int DCM_MAP_P_VEC_DATA_MD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCM_MAP_P_WORDN_WE = 0x8000;
        constexpr   int DCM_MAP_P_WORDN_WE_OFFSET = 15;
        constexpr   int DCM_MAP_P_WORDN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCM_MAP_P_WORDN = 0x7000;
        constexpr   int DCM_MAP_P_WORDN_OFFSET = 12;
        constexpr   int DCM_MAP_P_WORDN_RESET = 0x2;
        constexpr   XDB::REG_MASK_TYPE DCM_MAP_P_BITN_WE = 0x100;
        constexpr   int DCM_MAP_P_BITN_WE_OFFSET = 8;
        constexpr   int DCM_MAP_P_BITN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCM_MAP_P_BITN = 0x7f;
        constexpr   int DCM_MAP_P_BITN_OFFSET = 0;
        constexpr   int DCM_MAP_P_BITN_RESET = 0x0;
        // Definitions for XPAT_CAPTURE_CFG_Pg7_rev0::DCM_MAP
        constexpr  XDB::REG_ADDR_TYPE DCM_MAP = 0x720;
        constexpr   XDB::REG_MASK_TYPE DCM_MAP_EN = 0x100;
        constexpr   int DCM_MAP_EN_OFFSET = 8;
        constexpr   int DCM_MAP_EN_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE DCM_MAP_SEL = 0x7f;
        constexpr   int DCM_MAP_SEL_OFFSET = 0;
        constexpr   int DCM_MAP_SEL_RESET = 0x0;
        // Definitions for XPAT_CAPTURE_CFG_Pg7_rev0::CM_BIST_CSR
        constexpr  XDB::REG_ADDR_TYPE CM_BIST_CSR = 0x724;
        constexpr   XDB::REG_MASK_TYPE CM_BIST_CSR_DAT_SEL_HI_WE = 0x80;
        constexpr   int CM_BIST_CSR_DAT_SEL_HI_WE_OFFSET = 7;
        constexpr   int CM_BIST_CSR_DAT_SEL_HI_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CM_BIST_CSR_DAT_SEL_HI = 0x60;
        constexpr   int CM_BIST_CSR_DAT_SEL_HI_OFFSET = 5;
        constexpr   int CM_BIST_CSR_DAT_SEL_HI_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CM_BIST_CSR_ERR = 0x10;
        constexpr   int CM_BIST_CSR_ERR_OFFSET = 4;
        constexpr   int CM_BIST_CSR_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CM_BIST_CSR_DAT_SEL_WE = 0x8;
        constexpr   int CM_BIST_CSR_DAT_SEL_WE_OFFSET = 3;
        constexpr   int CM_BIST_CSR_DAT_SEL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CM_BIST_CSR_DAT_SEL = 0x6;
        constexpr   int CM_BIST_CSR_DAT_SEL_OFFSET = 1;
        constexpr   int CM_BIST_CSR_DAT_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CM_BIST_CSR_START = 0x1;
        constexpr   int CM_BIST_CSR_START_OFFSET = 0;
        constexpr   int CM_BIST_CSR_START_RESET = 0x0;
        // Definitions for XPAT_CAPTURE_CFG_Pg7_rev0::CM_BIST_DPTH
        constexpr  XDB::REG_ADDR_TYPE CM_BIST_DPTH = 0x728;
        constexpr   XDB::REG_MASK_TYPE CM_BIST_DPTH_DEPTH = 0x3fffffff;
        constexpr   int CM_BIST_DPTH_DEPTH_OFFSET = 0;
        constexpr   int CM_BIST_DPTH_DEPTH_RESET = 0x3ffffff0;
        // Definitions for XPAT_CAPTURE_CFG_Pg7_rev0::CM_BIST_EADR
        constexpr  XDB::REG_ADDR_TYPE CM_BIST_EADR = 0x72c;
        constexpr   XDB::REG_MASK_TYPE CM_BIST_EADR_ADDR = 0x3fffffff;
        constexpr   int CM_BIST_EADR_ADDR_OFFSET = 0;
        constexpr   int CM_BIST_EADR_ADDR_RESET = 0x0;
        // Definitions for XPAT_CAPTURE_CFG_Pg7_rev0::CM_BIST_EDAT
        constexpr  XDB::REG_ADDR_TYPE CM_BIST_EDAT = 0x730;
        constexpr   XDB::REG_MASK_TYPE CM_BIST_EDAT_BITS = 0xffffffff;
        constexpr   int CM_BIST_EDAT_BITS_OFFSET = 0;
        constexpr   int CM_BIST_EDAT_BITS_RESET = 0x0;
        // Definitions for XPAT_CAPTURE_CFG_Pg7_rev0::CM_ERR
        constexpr  XDB::REG_ADDR_TYPE CM_ERR = 0x734;
        constexpr   XDB::REG_MASK_TYPE CM_ERR_PLL_LCK = 0x10;
        constexpr   int CM_ERR_PLL_LCK_OFFSET = 4;
        constexpr   int CM_ERR_PLL_LCK_RESET = 0x0;
        // Definitions for XPAT_CAPTURE_CFG_Pg7_rev0::XPAT_SERDES_CSR
        constexpr  XDB::REG_ADDR_TYPE XPAT_SERDES_CSR = 0x738;
        constexpr   XDB::REG_MASK_TYPE XPAT_SERDES_CSR_MMCM_LCK = 0x200000;
        constexpr   int XPAT_SERDES_CSR_MMCM_LCK_OFFSET = 21;
        constexpr   int XPAT_SERDES_CSR_MMCM_LCK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XPAT_SERDES_CSR_HARD_ERR = 0x100000;
        constexpr   int XPAT_SERDES_CSR_HARD_ERR_OFFSET = 20;
        constexpr   int XPAT_SERDES_CSR_HARD_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XPAT_SERDES_CSR_SOFT_ERR = 0x80000;
        constexpr   int XPAT_SERDES_CSR_SOFT_ERR_OFFSET = 19;
        constexpr   int XPAT_SERDES_CSR_SOFT_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XPAT_SERDES_CSR_CHANNEL_UP = 0x40000;
        constexpr   int XPAT_SERDES_CSR_CHANNEL_UP_OFFSET = 18;
        constexpr   int XPAT_SERDES_CSR_CHANNEL_UP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XPAT_SERDES_CSR_LANE_UP = 0x3fffc;
        constexpr   int XPAT_SERDES_CSR_LANE_UP_OFFSET = 2;
        constexpr   int XPAT_SERDES_CSR_LANE_UP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XPAT_SERDES_CSR_BIST_WE = 0x2;
        constexpr   int XPAT_SERDES_CSR_BIST_WE_OFFSET = 1;
        constexpr   int XPAT_SERDES_CSR_BIST_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XPAT_SERDES_CSR_BIST = 0x1;
        constexpr   int XPAT_SERDES_CSR_BIST_OFFSET = 0;
        constexpr   int XPAT_SERDES_CSR_BIST_RESET = 0x0;
        // Definitions for XPAT_CAPTURE_CFG_Pg7_rev0::XPAT_SERDES_DAT
        constexpr  XDB::REG_ADDR_TYPE XPAT_SERDES_DAT = 0x73c;
        constexpr   XDB::REG_MASK_TYPE XPAT_SERDES_DAT_CRCDAT = 0xffff0000;
        constexpr   int XPAT_SERDES_DAT_CRCDAT_OFFSET = 16;
        constexpr   int XPAT_SERDES_DAT_CRCDAT_RESET = 0x1234;
        constexpr   XDB::REG_MASK_TYPE XPAT_SERDES_DAT_DATCNT = 0xffff;
        constexpr   int XPAT_SERDES_DAT_DATCNT_OFFSET = 0;
        constexpr   int XPAT_SERDES_DAT_DATCNT_RESET = 0x0;
        // Definitions for XPAT_CAPTURE_CFG_Pg7_rev0::XPAT_SERDES_DRP
        constexpr  XDB::REG_ADDR_TYPE XPAT_SERDES_DRP = 0x740;
        constexpr   XDB::REG_MASK_TYPE XPAT_SERDES_DRP_BSY = 0x80000000;
        constexpr   int XPAT_SERDES_DRP_BSY_OFFSET = 31;
        constexpr   int XPAT_SERDES_DRP_BSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XPAT_SERDES_DRP_WR_REQ = 0x40000000;
        constexpr   int XPAT_SERDES_DRP_WR_REQ_OFFSET = 30;
        constexpr   int XPAT_SERDES_DRP_WR_REQ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XPAT_SERDES_DRP_RD_REQ = 0x20000000;
        constexpr   int XPAT_SERDES_DRP_RD_REQ_OFFSET = 29;
        constexpr   int XPAT_SERDES_DRP_RD_REQ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XPAT_SERDES_DRP_ADR = 0x1ff00000;
        constexpr   int XPAT_SERDES_DRP_ADR_OFFSET = 20;
        constexpr   int XPAT_SERDES_DRP_ADR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XPAT_SERDES_DRP_LANE = 0xf0000;
        constexpr   int XPAT_SERDES_DRP_LANE_OFFSET = 16;
        constexpr   int XPAT_SERDES_DRP_LANE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XPAT_SERDES_DRP_DAT = 0xffff;
        constexpr   int XPAT_SERDES_DRP_DAT_OFFSET = 0;
        constexpr   int XPAT_SERDES_DRP_DAT_RESET = 0x0;
        // Definitions for XPAT_CAPTURE_CFG_Pg7_rev0::CM_PI_FRC
        constexpr  XDB::REG_ADDR_TYPE CM_PI_FRC = 0x748;
        constexpr   XDB::REG_MASK_TYPE CM_PI_FRC_FRC_WE = 0x80000000;
        constexpr   int CM_PI_FRC_FRC_WE_OFFSET = 31;
        constexpr   int CM_PI_FRC_FRC_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CM_PI_FRC_FRC = 0x40000000;
        constexpr   int CM_PI_FRC_FRC_OFFSET = 30;
        constexpr   int CM_PI_FRC_FRC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CM_PI_FRC_INDX_WE = 0x10000000;
        constexpr   int CM_PI_FRC_INDX_WE_OFFSET = 28;
        constexpr   int CM_PI_FRC_INDX_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CM_PI_FRC_INDX = 0xf000000;
        constexpr   int CM_PI_FRC_INDX_OFFSET = 24;
        constexpr   int CM_PI_FRC_INDX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CM_PI_FRC_RDAT = 0x3f000;
        constexpr   int CM_PI_FRC_RDAT_OFFSET = 12;
        constexpr   XDB::REG_MASK_TYPE CM_PI_FRC_WDAT_WE = 0x400;
        constexpr   int CM_PI_FRC_WDAT_WE_OFFSET = 10;
        constexpr   int CM_PI_FRC_WDAT_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CM_PI_FRC_WDAT = 0x3f0;
        constexpr   int CM_PI_FRC_WDAT_OFFSET = 4;
        constexpr   int CM_PI_FRC_WDAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CM_PI_FRC_WREN_WE = 0x8;
        constexpr   int CM_PI_FRC_WREN_WE_OFFSET = 3;
        constexpr   int CM_PI_FRC_WREN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CM_PI_FRC_WREN = 0x4;
        constexpr   int CM_PI_FRC_WREN_OFFSET = 2;
        constexpr   int CM_PI_FRC_WREN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CM_PI_FRC_RDEN_WE = 0x2;
        constexpr   int CM_PI_FRC_RDEN_WE_OFFSET = 1;
        constexpr   int CM_PI_FRC_RDEN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CM_PI_FRC_RDEN = 0x1;
        constexpr   int CM_PI_FRC_RDEN_OFFSET = 0;
        constexpr   int CM_PI_FRC_RDEN_RESET = 0x1;
        // Definitions for XPAT_CAPTURE_CFG_Pg7_rev0::CM_BIST_EXP
        constexpr  XDB::REG_ADDR_TYPE CM_BIST_EXP = 0x754;
        constexpr   XDB::REG_MASK_TYPE CM_BIST_EXP_VAL = 0xffffffff;
        constexpr   int CM_BIST_EXP_VAL_OFFSET = 0;
        constexpr   int CM_BIST_EXP_VAL_RESET = 0x0;
        // Definitions for XPAT_CAPTURE_CFG_Pg7_rev0::CM_BIST_BITMASKHI
        constexpr  XDB::REG_ADDR_TYPE CM_BIST_BITMASKHI = 0x74c;
        constexpr   XDB::REG_MASK_TYPE CM_BIST_BITMASKHI_VAL = 0xffffffff;
        constexpr   int CM_BIST_BITMASKHI_VAL_OFFSET = 0;
        constexpr   int CM_BIST_BITMASKHI_VAL_RESET = 0x0;
        // Definitions for XPAT_CAPTURE_CFG_Pg7_rev0::CM_BIST_BITMASKLO
        constexpr  XDB::REG_ADDR_TYPE CM_BIST_BITMASKLO = 0x750;
        constexpr   XDB::REG_MASK_TYPE CM_BIST_BITMASKLO_VAL = 0xffffffff;
        constexpr   int CM_BIST_BITMASKLO_VAL_OFFSET = 0;
        constexpr   int CM_BIST_BITMASKLO_VAL_RESET = 0x0;
        // Definitions for XPAT_CAPTURE_CFG_Pg7_rev0::XPAT_SNOOP_DC
        constexpr  XDB::REG_ADDR_TYPE XPAT_SNOOP_DC = 0x788;
        constexpr   XDB::REG_MASK_TYPE XPAT_SNOOP_DC_FAIL_DAT = 0x80000000;
        constexpr   int XPAT_SNOOP_DC_FAIL_DAT_OFFSET = 31;
        constexpr   XDB::REG_MASK_TYPE XPAT_SNOOP_DC_FAIL_LEN = 0x40000000;
        constexpr   int XPAT_SNOOP_DC_FAIL_LEN_OFFSET = 30;
        constexpr   XDB::REG_MASK_TYPE XPAT_SNOOP_DC_OFFSET = 0x30000000;
        constexpr   int XPAT_SNOOP_DC_OFFSET_OFFSET = 28;
        constexpr   XDB::REG_MASK_TYPE XPAT_SNOOP_DC_LEARN = 0x8000000;
        constexpr   int XPAT_SNOOP_DC_LEARN_OFFSET = 27;
        constexpr   XDB::REG_MASK_TYPE XPAT_SNOOP_DC_DAT = 0xffffff;
        constexpr   int XPAT_SNOOP_DC_DAT_OFFSET = 0;
        // Definitions for XPAT_CAPTURE_CFG_Pg7_rev0::XPAT_SNOOP_FC
        constexpr  XDB::REG_ADDR_TYPE XPAT_SNOOP_FC = 0x78c;
        constexpr   XDB::REG_MASK_TYPE XPAT_SNOOP_FC_FAIL_DAT = 0x80000000;
        constexpr   int XPAT_SNOOP_FC_FAIL_DAT_OFFSET = 31;
        constexpr   XDB::REG_MASK_TYPE XPAT_SNOOP_FC_FAIL_LEN = 0x40000000;
        constexpr   int XPAT_SNOOP_FC_FAIL_LEN_OFFSET = 30;
        constexpr   XDB::REG_MASK_TYPE XPAT_SNOOP_FC_OFFSET = 0x30000000;
        constexpr   int XPAT_SNOOP_FC_OFFSET_OFFSET = 28;
        constexpr   XDB::REG_MASK_TYPE XPAT_SNOOP_FC_LEARN = 0x8000000;
        constexpr   int XPAT_SNOOP_FC_LEARN_OFFSET = 27;
        constexpr   XDB::REG_MASK_TYPE XPAT_SNOOP_FC_DAT = 0xffffff;
        constexpr   int XPAT_SNOOP_FC_DAT_OFFSET = 0;
        // Definitions for XPAT_CAPTURE_CFG_Pg7_rev0::XPAT_SNOOP_SER
        constexpr  XDB::REG_ADDR_TYPE XPAT_SNOOP_SER = 0x790;
        constexpr   XDB::REG_MASK_TYPE XPAT_SNOOP_SER_FAIL_DAT = 0x80000000;
        constexpr   int XPAT_SNOOP_SER_FAIL_DAT_OFFSET = 31;
        constexpr   XDB::REG_MASK_TYPE XPAT_SNOOP_SER_FAIL_LEN = 0x40000000;
        constexpr   int XPAT_SNOOP_SER_FAIL_LEN_OFFSET = 30;
        constexpr   XDB::REG_MASK_TYPE XPAT_SNOOP_SER_OFFSET = 0x30000000;
        constexpr   int XPAT_SNOOP_SER_OFFSET_OFFSET = 28;
        constexpr   XDB::REG_MASK_TYPE XPAT_SNOOP_SER_LEARN = 0x8000000;
        constexpr   int XPAT_SNOOP_SER_LEARN_OFFSET = 27;
        constexpr   XDB::REG_MASK_TYPE XPAT_SNOOP_SER_DAT = 0xffffff;
        constexpr   int XPAT_SNOOP_SER_DAT_OFFSET = 0;
        // Definitions for XPAT_CAPTURE_CFG_Pg7_rev0::XPAT_SNOOP_DDRDC
        constexpr  XDB::REG_ADDR_TYPE XPAT_SNOOP_DDRDC = 0x794;
        constexpr   XDB::REG_MASK_TYPE XPAT_SNOOP_DDRDC_FAIL_DAT = 0x80000000;
        constexpr   int XPAT_SNOOP_DDRDC_FAIL_DAT_OFFSET = 31;
        constexpr   XDB::REG_MASK_TYPE XPAT_SNOOP_DDRDC_FAIL_LEN = 0x40000000;
        constexpr   int XPAT_SNOOP_DDRDC_FAIL_LEN_OFFSET = 30;
        constexpr   XDB::REG_MASK_TYPE XPAT_SNOOP_DDRDC_OFFSET = 0x30000000;
        constexpr   int XPAT_SNOOP_DDRDC_OFFSET_OFFSET = 28;
        constexpr   XDB::REG_MASK_TYPE XPAT_SNOOP_DDRDC_LEARN = 0x8000000;
        constexpr   int XPAT_SNOOP_DDRDC_LEARN_OFFSET = 27;
        constexpr   XDB::REG_MASK_TYPE XPAT_SNOOP_DDRDC_DAT = 0xffffff;
        constexpr   int XPAT_SNOOP_DDRDC_DAT_OFFSET = 0;
        // Definitions for XPAT_CAPTURE_CFG_Pg7_rev0::XPAT_SNOOP_DDRFC
        constexpr  XDB::REG_ADDR_TYPE XPAT_SNOOP_DDRFC = 0x798;
        constexpr   XDB::REG_MASK_TYPE XPAT_SNOOP_DDRFC_FAIL_DAT = 0x80000000;
        constexpr   int XPAT_SNOOP_DDRFC_FAIL_DAT_OFFSET = 31;
        constexpr   XDB::REG_MASK_TYPE XPAT_SNOOP_DDRFC_FAIL_LEN = 0x40000000;
        constexpr   int XPAT_SNOOP_DDRFC_FAIL_LEN_OFFSET = 30;
        constexpr   XDB::REG_MASK_TYPE XPAT_SNOOP_DDRFC_OFFSET = 0x30000000;
        constexpr   int XPAT_SNOOP_DDRFC_OFFSET_OFFSET = 28;
        constexpr   XDB::REG_MASK_TYPE XPAT_SNOOP_DDRFC_LEARN = 0x8000000;
        constexpr   int XPAT_SNOOP_DDRFC_LEARN_OFFSET = 27;
        constexpr   XDB::REG_MASK_TYPE XPAT_SNOOP_DDRFC_DAT = 0xffffff;
        constexpr   int XPAT_SNOOP_DDRFC_DAT_OFFSET = 0;
      // End Module XPAT_CAPTURE_CFG_Pg7
      // Begin Module XPAT_PE_CEN_Pg8
        // Definitions for XPAT_PE_CEN_Pg8_rev0::PE_CEN_CHIP_ID
        constexpr  XDB::REG_ADDR_TYPE PE_CEN_CHIP_ID = 0x800;
        XDB__REG_STRING_TYPE  PE_CEN_CHIP_ID_RESOURCES = "0,12..83";
        constexpr   XDB::REG_MASK_TYPE PE_CEN_CHIP_ID_DIE_REV = 0xff00;
        constexpr   int PE_CEN_CHIP_ID_DIE_REV_OFFSET = 8;
        constexpr   int PE_CEN_CHIP_ID_DIE_REV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CEN_CHIP_ID_CHIP_ID = 0xff;
        constexpr   int PE_CEN_CHIP_ID_CHIP_ID_OFFSET = 0;
        constexpr   int PE_CEN_CHIP_ID_CHIP_ID_RESET = 0x0;
        // Definitions for XPAT_PE_CEN_Pg8_rev0::PE_CEN_RES
        constexpr  XDB::REG_ADDR_TYPE PE_CEN_RES = 0x804;
        XDB__REG_STRING_TYPE  PE_CEN_RES_RESOURCES = "0,12..83";
        // Definitions for XPAT_PE_CEN_Pg8_rev0::PE_CEN_PWR_CTL
        constexpr  XDB::REG_ADDR_TYPE PE_CEN_PWR_CTL = 0x808;
        XDB__REG_STRING_TYPE  PE_CEN_PWR_CTL_RESOURCES = "0,12..83";
        constexpr   XDB::REG_MASK_TYPE PE_CEN_PWR_CTL_R_CK_TERM_WE = 0x10000000;
        constexpr   int PE_CEN_PWR_CTL_R_CK_TERM_WE_OFFSET = 28;
        constexpr   int PE_CEN_PWR_CTL_R_CK_TERM_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CEN_PWR_CTL_IO_ON_WE = 0x4000000;
        constexpr   int PE_CEN_PWR_CTL_IO_ON_WE_OFFSET = 26;
        constexpr   int PE_CEN_PWR_CTL_IO_ON_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CEN_PWR_CTL_ALT_T_CK_TERM_WE = 0x2000000;
        constexpr   int PE_CEN_PWR_CTL_ALT_T_CK_TERM_WE_OFFSET = 25;
        constexpr   int PE_CEN_PWR_CTL_ALT_T_CK_TERM_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CEN_PWR_CTL_CEN_BIAS_ON_WE = 0x800000;
        constexpr   int PE_CEN_PWR_CTL_CEN_BIAS_ON_WE_OFFSET = 23;
        constexpr   int PE_CEN_PWR_CTL_CEN_BIAS_ON_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CEN_PWR_CTL_PLL_T_MAX_ON_WE = 0x200000;
        constexpr   int PE_CEN_PWR_CTL_PLL_T_MAX_ON_WE_OFFSET = 21;
        constexpr   int PE_CEN_PWR_CTL_PLL_T_MAX_ON_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CEN_PWR_CTL_PLL_T_MIN_ON_WE = 0x100000;
        constexpr   int PE_CEN_PWR_CTL_PLL_T_MIN_ON_WE_OFFSET = 20;
        constexpr   int PE_CEN_PWR_CTL_PLL_T_MIN_ON_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CEN_PWR_CTL_T_CK_TERM_WE = 0x20000;
        constexpr   int PE_CEN_PWR_CTL_T_CK_TERM_WE_OFFSET = 17;
        constexpr   int PE_CEN_PWR_CTL_T_CK_TERM_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CEN_PWR_CTL_AL_PU_WE = 0x10000;
        constexpr   int PE_CEN_PWR_CTL_AL_PU_WE_OFFSET = 16;
        constexpr   int PE_CEN_PWR_CTL_AL_PU_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CEN_PWR_CTL_R_CK_TERM = 0x1000;
        constexpr   int PE_CEN_PWR_CTL_R_CK_TERM_OFFSET = 12;
        constexpr   int PE_CEN_PWR_CTL_R_CK_TERM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CEN_PWR_CTL_IO_ON = 0x400;
        constexpr   int PE_CEN_PWR_CTL_IO_ON_OFFSET = 10;
        constexpr   int PE_CEN_PWR_CTL_IO_ON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CEN_PWR_CTL_ALT_T_CK_TERM = 0x200;
        constexpr   int PE_CEN_PWR_CTL_ALT_T_CK_TERM_OFFSET = 9;
        constexpr   int PE_CEN_PWR_CTL_ALT_T_CK_TERM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CEN_PWR_CTL_CEN_BIAS_ON = 0x80;
        constexpr   int PE_CEN_PWR_CTL_CEN_BIAS_ON_OFFSET = 7;
        constexpr   int PE_CEN_PWR_CTL_CEN_BIAS_ON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CEN_PWR_CTL_PLL_T_MAX_ON = 0x20;
        constexpr   int PE_CEN_PWR_CTL_PLL_T_MAX_ON_OFFSET = 5;
        constexpr   int PE_CEN_PWR_CTL_PLL_T_MAX_ON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CEN_PWR_CTL_PLL_T_MIN_ON = 0x10;
        constexpr   int PE_CEN_PWR_CTL_PLL_T_MIN_ON_OFFSET = 4;
        constexpr   int PE_CEN_PWR_CTL_PLL_T_MIN_ON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CEN_PWR_CTL_T_CK_TERM = 0x2;
        constexpr   int PE_CEN_PWR_CTL_T_CK_TERM_OFFSET = 1;
        constexpr   int PE_CEN_PWR_CTL_T_CK_TERM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CEN_PWR_CTL_AL_PU = 0x1;
        constexpr   int PE_CEN_PWR_CTL_AL_PU_OFFSET = 0;
        constexpr   int PE_CEN_PWR_CTL_AL_PU_RESET = 0x0;
        // Definitions for XPAT_PE_CEN_Pg8_rev0::PE_CEN_MON_CTL
        constexpr  XDB::REG_ADDR_TYPE PE_CEN_MON_CTL = 0x80c;
        XDB__REG_STRING_TYPE  PE_CEN_MON_CTL_RESOURCES = "0,12..83";
        constexpr   XDB::REG_MASK_TYPE PE_CEN_MON_CTL_AUX_MON_BP_WE = 0x80000000;
        constexpr   int PE_CEN_MON_CTL_AUX_MON_BP_WE_OFFSET = 31;
        constexpr   int PE_CEN_MON_CTL_AUX_MON_BP_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CEN_MON_CTL_AUX_MON_ON_WE = 0x40000000;
        constexpr   int PE_CEN_MON_CTL_AUX_MON_ON_WE_OFFSET = 30;
        constexpr   int PE_CEN_MON_CTL_AUX_MON_ON_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CEN_MON_CTL_CON_INT_EF_EF_WE = 0x20000000;
        constexpr   int PE_CEN_MON_CTL_CON_INT_EF_EF_WE_OFFSET = 29;
        constexpr   int PE_CEN_MON_CTL_CON_INT_EF_EF_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CEN_MON_CTL_SEL_AUX_MON_WE = 0x2000000;
        constexpr   int PE_CEN_MON_CTL_SEL_AUX_MON_WE_OFFSET = 25;
        constexpr   int PE_CEN_MON_CTL_SEL_AUX_MON_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CEN_MON_CTL_AUX_MON_OE_WE = 0x1000000;
        constexpr   int PE_CEN_MON_CTL_AUX_MON_OE_WE_OFFSET = 24;
        constexpr   int PE_CEN_MON_CTL_AUX_MON_OE_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CEN_MON_CTL_MON_BP_WE = 0x800000;
        constexpr   int PE_CEN_MON_CTL_MON_BP_WE_OFFSET = 23;
        constexpr   int PE_CEN_MON_CTL_MON_BP_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CEN_MON_CTL_MON_ON_WE = 0x400000;
        constexpr   int PE_CEN_MON_CTL_MON_ON_WE_OFFSET = 22;
        constexpr   int PE_CEN_MON_CTL_MON_ON_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CEN_MON_CTL_CON_INT_ES_ES_WE = 0x200000;
        constexpr   int PE_CEN_MON_CTL_CON_INT_ES_ES_WE_OFFSET = 21;
        constexpr   int PE_CEN_MON_CTL_CON_INT_ES_ES_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CEN_MON_CTL_SEL_MON_WE = 0x20000;
        constexpr   int PE_CEN_MON_CTL_SEL_MON_WE_OFFSET = 17;
        constexpr   int PE_CEN_MON_CTL_SEL_MON_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CEN_MON_CTL_MON_OE_WE = 0x10000;
        constexpr   int PE_CEN_MON_CTL_MON_OE_WE_OFFSET = 16;
        constexpr   int PE_CEN_MON_CTL_MON_OE_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CEN_MON_CTL_AUX_MON_BP = 0x8000;
        constexpr   int PE_CEN_MON_CTL_AUX_MON_BP_OFFSET = 15;
        constexpr   int PE_CEN_MON_CTL_AUX_MON_BP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CEN_MON_CTL_AUX_MON_ON = 0x4000;
        constexpr   int PE_CEN_MON_CTL_AUX_MON_ON_OFFSET = 14;
        constexpr   int PE_CEN_MON_CTL_AUX_MON_ON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CEN_MON_CTL_CON_INT_EF_EF = 0x2000;
        constexpr   int PE_CEN_MON_CTL_CON_INT_EF_EF_OFFSET = 13;
        constexpr   int PE_CEN_MON_CTL_CON_INT_EF_EF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CEN_MON_CTL_SEL_AUX_MON = 0x1e00;
        constexpr   int PE_CEN_MON_CTL_SEL_AUX_MON_OFFSET = 9;
        constexpr   int PE_CEN_MON_CTL_SEL_AUX_MON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CEN_MON_CTL_AUX_MON_OE = 0x100;
        constexpr   int PE_CEN_MON_CTL_AUX_MON_OE_OFFSET = 8;
        constexpr   int PE_CEN_MON_CTL_AUX_MON_OE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CEN_MON_CTL_MON_BP = 0x80;
        constexpr   int PE_CEN_MON_CTL_MON_BP_OFFSET = 7;
        constexpr   int PE_CEN_MON_CTL_MON_BP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CEN_MON_CTL_MON_ON = 0x40;
        constexpr   int PE_CEN_MON_CTL_MON_ON_OFFSET = 6;
        constexpr   int PE_CEN_MON_CTL_MON_ON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CEN_MON_CTL_CON_INT_ES_ES = 0x20;
        constexpr   int PE_CEN_MON_CTL_CON_INT_ES_ES_OFFSET = 5;
        constexpr   int PE_CEN_MON_CTL_CON_INT_ES_ES_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CEN_MON_CTL_SEL_MON = 0x1e;
        constexpr   int PE_CEN_MON_CTL_SEL_MON_OFFSET = 1;
        constexpr   int PE_CEN_MON_CTL_SEL_MON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CEN_MON_CTL_MON_OE = 0x1;
        constexpr   int PE_CEN_MON_CTL_MON_OE_OFFSET = 0;
        constexpr   int PE_CEN_MON_CTL_MON_OE_RESET = 0x0;
        // Definitions for XPAT_PE_CEN_Pg8_rev0::PE_CEN_PWR_DN1
        constexpr  XDB::REG_ADDR_TYPE PE_CEN_PWR_DN1 = 0x810;
        XDB__REG_STRING_TYPE  PE_CEN_PWR_DN1_RESOURCES = "0,12..83";
        constexpr   XDB::REG_MASK_TYPE PE_CEN_PWR_DN1_UNUSED4_WE = 0x40000000;
        constexpr   int PE_CEN_PWR_DN1_UNUSED4_WE_OFFSET = 30;
        constexpr   int PE_CEN_PWR_DN1_UNUSED4_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CEN_PWR_DN1_SEL_OT_TH_WE = 0x8000000;
        constexpr   int PE_CEN_PWR_DN1_SEL_OT_TH_WE_OFFSET = 27;
        constexpr   int PE_CEN_PWR_DN1_SEL_OT_TH_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CEN_PWR_DN1_UNUSED3_WE = 0x1000000;
        constexpr   int PE_CEN_PWR_DN1_UNUSED3_WE_OFFSET = 24;
        constexpr   int PE_CEN_PWR_DN1_UNUSED3_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CEN_PWR_DN1_SP_CEN_RST_WE = 0x400000;
        constexpr   int PE_CEN_PWR_DN1_SP_CEN_RST_WE_OFFSET = 22;
        constexpr   int PE_CEN_PWR_DN1_SP_CEN_RST_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CEN_PWR_DN1_CEN_TJ_ON_WE = 0x200000;
        constexpr   int PE_CEN_PWR_DN1_CEN_TJ_ON_WE_OFFSET = 21;
        constexpr   int PE_CEN_PWR_DN1_CEN_TJ_ON_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CEN_PWR_DN1_UNUSED2_WE = 0x40000;
        constexpr   int PE_CEN_PWR_DN1_UNUSED2_WE_OFFSET = 18;
        constexpr   int PE_CEN_PWR_DN1_UNUSED2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CEN_PWR_DN1_V_REF_ON_WE = 0x20000;
        constexpr   int PE_CEN_PWR_DN1_V_REF_ON_WE_OFFSET = 17;
        constexpr   int PE_CEN_PWR_DN1_V_REF_ON_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CEN_PWR_DN1_UNUSED1_WE = 0x10000;
        constexpr   int PE_CEN_PWR_DN1_UNUSED1_WE_OFFSET = 16;
        constexpr   int PE_CEN_PWR_DN1_UNUSED1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CEN_PWR_DN1_UNUSED4 = 0xc000;
        constexpr   int PE_CEN_PWR_DN1_UNUSED4_OFFSET = 14;
        constexpr   int PE_CEN_PWR_DN1_UNUSED4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CEN_PWR_DN1_SEL_OT_TH = 0x3800;
        constexpr   int PE_CEN_PWR_DN1_SEL_OT_TH_OFFSET = 11;
        constexpr   int PE_CEN_PWR_DN1_SEL_OT_TH_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CEN_PWR_DN1_UNUSED3 = 0x300;
        constexpr   int PE_CEN_PWR_DN1_UNUSED3_OFFSET = 8;
        constexpr   int PE_CEN_PWR_DN1_UNUSED3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CEN_PWR_DN1_SP_CEN_RST = 0x40;
        constexpr   int PE_CEN_PWR_DN1_SP_CEN_RST_OFFSET = 6;
        constexpr   int PE_CEN_PWR_DN1_SP_CEN_RST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CEN_PWR_DN1_CEN_TJ_ON = 0x20;
        constexpr   int PE_CEN_PWR_DN1_CEN_TJ_ON_OFFSET = 5;
        constexpr   int PE_CEN_PWR_DN1_CEN_TJ_ON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CEN_PWR_DN1_UNUSED2 = 0xc;
        constexpr   int PE_CEN_PWR_DN1_UNUSED2_OFFSET = 2;
        constexpr   int PE_CEN_PWR_DN1_UNUSED2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CEN_PWR_DN1_V_REF_ON = 0x2;
        constexpr   int PE_CEN_PWR_DN1_V_REF_ON_OFFSET = 1;
        constexpr   int PE_CEN_PWR_DN1_V_REF_ON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CEN_PWR_DN1_UNUSED1 = 0x1;
        constexpr   int PE_CEN_PWR_DN1_UNUSED1_OFFSET = 0;
        constexpr   int PE_CEN_PWR_DN1_UNUSED1_RESET = 0x0;
        // Definitions for XPAT_PE_CEN_Pg8_rev0::PE_CEN_FN_DLY_DAC_CTL
        constexpr  XDB::REG_ADDR_TYPE PE_CEN_FN_DLY_DAC_CTL = 0x814;
        XDB__REG_STRING_TYPE  PE_CEN_FN_DLY_DAC_CTL_RESOURCES = "0,12..83";
        constexpr   XDB::REG_MASK_TYPE PE_CEN_FN_DLY_DAC_CTL_DLY_DAC_ON_WE = 0x80000000;
        constexpr   int PE_CEN_FN_DLY_DAC_CTL_DLY_DAC_ON_WE_OFFSET = 31;
        constexpr   int PE_CEN_FN_DLY_DAC_CTL_DLY_DAC_ON_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CEN_FN_DLY_DAC_CTL_SEL_T_MAX_WE = 0x8000000;
        constexpr   int PE_CEN_FN_DLY_DAC_CTL_SEL_T_MAX_WE_OFFSET = 27;
        constexpr   int PE_CEN_FN_DLY_DAC_CTL_SEL_T_MAX_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CEN_FN_DLY_DAC_CTL_T_MAX_DAC_WE = 0x400000;
        constexpr   int PE_CEN_FN_DLY_DAC_CTL_T_MAX_DAC_WE_OFFSET = 22;
        constexpr   int PE_CEN_FN_DLY_DAC_CTL_T_MAX_DAC_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CEN_FN_DLY_DAC_CTL_SEL_T_MIN_WE = 0x200000;
        constexpr   int PE_CEN_FN_DLY_DAC_CTL_SEL_T_MIN_WE_OFFSET = 21;
        constexpr   int PE_CEN_FN_DLY_DAC_CTL_SEL_T_MIN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CEN_FN_DLY_DAC_CTL_T_MIN_DAC_WE = 0x10000;
        constexpr   int PE_CEN_FN_DLY_DAC_CTL_T_MIN_DAC_WE_OFFSET = 16;
        constexpr   int PE_CEN_FN_DLY_DAC_CTL_T_MIN_DAC_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CEN_FN_DLY_DAC_CTL_DLY_DAC_ON = 0x8000;
        constexpr   int PE_CEN_FN_DLY_DAC_CTL_DLY_DAC_ON_OFFSET = 15;
        constexpr   int PE_CEN_FN_DLY_DAC_CTL_DLY_DAC_ON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CEN_FN_DLY_DAC_CTL_SEL_T_MAX = 0x800;
        constexpr   int PE_CEN_FN_DLY_DAC_CTL_SEL_T_MAX_OFFSET = 11;
        constexpr   int PE_CEN_FN_DLY_DAC_CTL_SEL_T_MAX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CEN_FN_DLY_DAC_CTL_T_MAX_DAC = 0x7c0;
        constexpr   int PE_CEN_FN_DLY_DAC_CTL_T_MAX_DAC_OFFSET = 6;
        constexpr   int PE_CEN_FN_DLY_DAC_CTL_T_MAX_DAC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CEN_FN_DLY_DAC_CTL_SEL_T_MIN = 0x20;
        constexpr   int PE_CEN_FN_DLY_DAC_CTL_SEL_T_MIN_OFFSET = 5;
        constexpr   int PE_CEN_FN_DLY_DAC_CTL_SEL_T_MIN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CEN_FN_DLY_DAC_CTL_T_MIN_DAC = 0x1f;
        constexpr   int PE_CEN_FN_DLY_DAC_CTL_T_MIN_DAC_OFFSET = 0;
        constexpr   int PE_CEN_FN_DLY_DAC_CTL_T_MIN_DAC_RESET = 0x0;
        // Definitions for XPAT_PE_CEN_Pg8_rev0::PE_CEN_BGTC_ADJ
        constexpr  XDB::REG_ADDR_TYPE PE_CEN_BGTC_ADJ = 0x824;
        XDB__REG_STRING_TYPE  PE_CEN_BGTC_ADJ_RESOURCES = "0,12..83";
        constexpr   XDB::REG_MASK_TYPE PE_CEN_BGTC_ADJ_UNUSED_WE = 0x800000;
        constexpr   int PE_CEN_BGTC_ADJ_UNUSED_WE_OFFSET = 23;
        constexpr   int PE_CEN_BGTC_ADJ_UNUSED_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CEN_BGTC_ADJ_BG_TC_ADJ_WE = 0x10000;
        constexpr   int PE_CEN_BGTC_ADJ_BG_TC_ADJ_WE_OFFSET = 16;
        constexpr   int PE_CEN_BGTC_ADJ_BG_TC_ADJ_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CEN_BGTC_ADJ_UNUSED = 0x80;
        constexpr   int PE_CEN_BGTC_ADJ_UNUSED_OFFSET = 7;
        constexpr   int PE_CEN_BGTC_ADJ_UNUSED_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CEN_BGTC_ADJ_BG_TC_ADJ = 0x7f;
        constexpr   int PE_CEN_BGTC_ADJ_BG_TC_ADJ_OFFSET = 0;
        constexpr   int PE_CEN_BGTC_ADJ_BG_TC_ADJ_RESET = 0x0;
        // Definitions for XPAT_PE_CEN_Pg8_rev0::PE_CEN_PWR_DN2
        constexpr  XDB::REG_ADDR_TYPE PE_CEN_PWR_DN2 = 0x828;
        XDB__REG_STRING_TYPE  PE_CEN_PWR_DN2_RESOURCES = "0,12..83";
        constexpr   XDB::REG_MASK_TYPE PE_CEN_PWR_DN2_ALT_T_CK_ON_WE = 0x800000;
        constexpr   int PE_CEN_PWR_DN2_ALT_T_CK_ON_WE_OFFSET = 23;
        constexpr   int PE_CEN_PWR_DN2_ALT_T_CK_ON_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CEN_PWR_DN2_UNUSED2_WE = 0x400000;
        constexpr   int PE_CEN_PWR_DN2_UNUSED2_WE_OFFSET = 22;
        constexpr   int PE_CEN_PWR_DN2_UNUSED2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CEN_PWR_DN2_ASYNC_EN_ON_WE = 0x200000;
        constexpr   int PE_CEN_PWR_DN2_ASYNC_EN_ON_WE_OFFSET = 21;
        constexpr   int PE_CEN_PWR_DN2_ASYNC_EN_ON_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CEN_PWR_DN2_UNUSED1_WE = 0x100000;
        constexpr   int PE_CEN_PWR_DN2_UNUSED1_WE_OFFSET = 20;
        constexpr   int PE_CEN_PWR_DN2_UNUSED1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CEN_PWR_DN2_SYNC_EN_ON_WE = 0x80000;
        constexpr   int PE_CEN_PWR_DN2_SYNC_EN_ON_WE_OFFSET = 19;
        constexpr   int PE_CEN_PWR_DN2_SYNC_EN_ON_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CEN_PWR_DN2_R_CK_ON_WE = 0x40000;
        constexpr   int PE_CEN_PWR_DN2_R_CK_ON_WE_OFFSET = 18;
        constexpr   int PE_CEN_PWR_DN2_R_CK_ON_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CEN_PWR_DN2_T_CK_ON_WE = 0x20000;
        constexpr   int PE_CEN_PWR_DN2_T_CK_ON_WE_OFFSET = 17;
        constexpr   int PE_CEN_PWR_DN2_T_CK_ON_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CEN_PWR_DN2_T_REF_ON_WE = 0x10000;
        constexpr   int PE_CEN_PWR_DN2_T_REF_ON_WE_OFFSET = 16;
        constexpr   int PE_CEN_PWR_DN2_T_REF_ON_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CEN_PWR_DN2_ALT_T_CK_ON = 0x80;
        constexpr   int PE_CEN_PWR_DN2_ALT_T_CK_ON_OFFSET = 7;
        constexpr   int PE_CEN_PWR_DN2_ALT_T_CK_ON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CEN_PWR_DN2_UNUSED2 = 0x40;
        constexpr   int PE_CEN_PWR_DN2_UNUSED2_OFFSET = 6;
        constexpr   int PE_CEN_PWR_DN2_UNUSED2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CEN_PWR_DN2_ASYNC_EN_ON = 0x20;
        constexpr   int PE_CEN_PWR_DN2_ASYNC_EN_ON_OFFSET = 5;
        constexpr   int PE_CEN_PWR_DN2_ASYNC_EN_ON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CEN_PWR_DN2_UNUSED1 = 0x10;
        constexpr   int PE_CEN_PWR_DN2_UNUSED1_OFFSET = 4;
        constexpr   int PE_CEN_PWR_DN2_UNUSED1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CEN_PWR_DN2_SYNC_EN_ON = 0x8;
        constexpr   int PE_CEN_PWR_DN2_SYNC_EN_ON_OFFSET = 3;
        constexpr   int PE_CEN_PWR_DN2_SYNC_EN_ON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CEN_PWR_DN2_R_CK_ON = 0x4;
        constexpr   int PE_CEN_PWR_DN2_R_CK_ON_OFFSET = 2;
        constexpr   int PE_CEN_PWR_DN2_R_CK_ON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CEN_PWR_DN2_T_CK_ON = 0x2;
        constexpr   int PE_CEN_PWR_DN2_T_CK_ON_OFFSET = 1;
        constexpr   int PE_CEN_PWR_DN2_T_CK_ON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CEN_PWR_DN2_T_REF_ON = 0x1;
        constexpr   int PE_CEN_PWR_DN2_T_REF_ON_OFFSET = 0;
        constexpr   int PE_CEN_PWR_DN2_T_REF_ON_RESET = 0x0;
        // Definitions for XPAT_PE_CEN_Pg8_rev0::PE_CEN_PLL_CTL
        constexpr  XDB::REG_ADDR_TYPE PE_CEN_PLL_CTL = 0x82c;
        XDB__REG_STRING_TYPE  PE_CEN_PLL_CTL_RESOURCES = "0,12..83";
        constexpr   XDB::REG_MASK_TYPE PE_CEN_PLL_CTL_UNUSED2_WE = 0x20000000;
        constexpr   int PE_CEN_PLL_CTL_UNUSED2_WE_OFFSET = 29;
        constexpr   int PE_CEN_PLL_CTL_UNUSED2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CEN_PLL_CTL_UNUSED1_WE = 0x10000000;
        constexpr   int PE_CEN_PLL_CTL_UNUSED1_WE_OFFSET = 28;
        constexpr   int PE_CEN_PLL_CTL_UNUSED1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CEN_PLL_CTL_UNUSED2 = 0x2000;
        constexpr   int PE_CEN_PLL_CTL_UNUSED2_OFFSET = 13;
        constexpr   int PE_CEN_PLL_CTL_UNUSED2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CEN_PLL_CTL_UNUSED1 = 0x1000;
        constexpr   int PE_CEN_PLL_CTL_UNUSED1_OFFSET = 12;
        constexpr   int PE_CEN_PLL_CTL_UNUSED1_RESET = 0x0;
        // Definitions for XPAT_PE_CEN_Pg8_rev0::PE_CEN_EXT_ALARM
        constexpr  XDB::REG_ADDR_TYPE PE_CEN_EXT_ALARM = 0x830;
        XDB__REG_STRING_TYPE  PE_CEN_EXT_ALARM_RESOURCES = "0,12..83";
        constexpr   XDB::REG_MASK_TYPE PE_CEN_EXT_ALARM_EXT_ALM = 0xfff;
        constexpr   int PE_CEN_EXT_ALARM_EXT_ALM_OFFSET = 0;
        constexpr   int PE_CEN_EXT_ALARM_EXT_ALM_RESET = 0x0;
        // Definitions for XPAT_PE_CEN_Pg8_rev0::PE_CEN_INT_ALARM
        constexpr  XDB::REG_ADDR_TYPE PE_CEN_INT_ALARM = 0x834;
        XDB__REG_STRING_TYPE  PE_CEN_INT_ALARM_RESOURCES = "0,12..83";
        constexpr   XDB::REG_MASK_TYPE PE_CEN_INT_ALARM_INT_ALM = 0xfff;
        constexpr   int PE_CEN_INT_ALARM_INT_ALM_OFFSET = 0;
        constexpr   int PE_CEN_INT_ALARM_INT_ALM_RESET = 0x0;
      // End Module XPAT_PE_CEN_Pg8
      // Begin Module XPAT_PE_CH_Pg9
        // Definitions for XPAT_PE_CH_Pg9_rev0::PE_CH_FLG_STAT
        constexpr  XDB::REG_ADDR_TYPE PE_CH_FLG_STAT = 0x900;
        XDB__REG_STRING_TYPE  PE_CH_FLG_STAT_RESOURCES = "0-83";
        constexpr   XDB::REG_MASK_TYPE PE_CH_FLG_STAT_L_OT = 0x2000;
        constexpr   int PE_CH_FLG_STAT_L_OT_OFFSET = 13;
        constexpr   int PE_CH_FLG_STAT_L_OT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_FLG_STAT_RT_OT = 0x1000;
        constexpr   int PE_CH_FLG_STAT_RT_OT_OFFSET = 12;
        constexpr   int PE_CH_FLG_STAT_RT_OT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_FLG_STAT_RAW_DIFF_C = 0x400;
        constexpr   int PE_CH_FLG_STAT_RAW_DIFF_C_OFFSET = 10;
        constexpr   int PE_CH_FLG_STAT_RAW_DIFF_C_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_FLG_STAT_RAW_CA = 0x100;
        constexpr   int PE_CH_FLG_STAT_RAW_CA_OFFSET = 8;
        constexpr   int PE_CH_FLG_STAT_RAW_CA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_FLG_STAT_L_ICL_SRC = 0x8;
        constexpr   int PE_CH_FLG_STAT_L_ICL_SRC_OFFSET = 3;
        constexpr   int PE_CH_FLG_STAT_L_ICL_SRC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_FLG_STAT_L_ICL_SK = 0x4;
        constexpr   int PE_CH_FLG_STAT_L_ICL_SK_OFFSET = 2;
        constexpr   int PE_CH_FLG_STAT_L_ICL_SK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_FLG_STAT_RT_ICL_SRC = 0x2;
        constexpr   int PE_CH_FLG_STAT_RT_ICL_SRC_OFFSET = 1;
        constexpr   int PE_CH_FLG_STAT_RT_ICL_SRC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_FLG_STAT_RT_ICL_SK = 0x1;
        constexpr   int PE_CH_FLG_STAT_RT_ICL_SK_OFFSET = 0;
        constexpr   int PE_CH_FLG_STAT_RT_ICL_SK_RESET = 0x0;
        // Definitions for XPAT_PE_CH_Pg9_rev0::PE_CH_ANALOG_CTL
        constexpr  XDB::REG_ADDR_TYPE PE_CH_ANALOG_CTL = 0x904;
        XDB__REG_STRING_TYPE  PE_CH_ANALOG_CTL_RESOURCES = "0-83";
        constexpr   XDB::REG_MASK_TYPE PE_CH_ANALOG_CTL_SEL_S_GND_WE = 0x8000000;
        constexpr   int PE_CH_ANALOG_CTL_SEL_S_GND_WE_OFFSET = 27;
        constexpr   int PE_CH_ANALOG_CTL_SEL_S_GND_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_ANALOG_CTL_SEL_F_GND_WE = 0x2000000;
        constexpr   int PE_CH_ANALOG_CTL_SEL_F_GND_WE_OFFSET = 25;
        constexpr   int PE_CH_ANALOG_CTL_SEL_F_GND_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_ANALOG_CTL_R_OUT_ADJ_WE = 0x80000;
        constexpr   int PE_CH_ANALOG_CTL_R_OUT_ADJ_WE_OFFSET = 19;
        constexpr   int PE_CH_ANALOG_CTL_R_OUT_ADJ_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_ANALOG_CTL_SEL_MI_0_4_WE = 0x10000;
        constexpr   int PE_CH_ANALOG_CTL_SEL_MI_0_4_WE_OFFSET = 16;
        constexpr   int PE_CH_ANALOG_CTL_SEL_MI_0_4_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_ANALOG_CTL_SEL_S_GND = 0x800;
        constexpr   int PE_CH_ANALOG_CTL_SEL_S_GND_OFFSET = 11;
        constexpr   int PE_CH_ANALOG_CTL_SEL_S_GND_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_ANALOG_CTL_SEL_F_GND = 0x200;
        constexpr   int PE_CH_ANALOG_CTL_SEL_F_GND_OFFSET = 9;
        constexpr   int PE_CH_ANALOG_CTL_SEL_F_GND_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_ANALOG_CTL_R_OUT_ADJ = 0xf8;
        constexpr   int PE_CH_ANALOG_CTL_R_OUT_ADJ_OFFSET = 3;
        constexpr   int PE_CH_ANALOG_CTL_R_OUT_ADJ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_ANALOG_CTL_SEL_MI_0_4 = 0x7;
        constexpr   int PE_CH_ANALOG_CTL_SEL_MI_0_4_OFFSET = 0;
        constexpr   int PE_CH_ANALOG_CTL_SEL_MI_0_4_RESET = 0x0;
        // Definitions for XPAT_PE_CH_Pg9_rev0::PE_CH_PMU_CTL
        constexpr  XDB::REG_ADDR_TYPE PE_CH_PMU_CTL = 0x908;
        XDB__REG_STRING_TYPE  PE_CH_PMU_CTL_RESOURCES = "0-83";
        constexpr   XDB::REG_MASK_TYPE PE_CH_PMU_CTL_SEL_PMU_FV_WE = 0x20000000;
        constexpr   int PE_CH_PMU_CTL_SEL_PMU_FV_WE_OFFSET = 29;
        constexpr   int PE_CH_PMU_CTL_SEL_PMU_FV_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PMU_CTL_CON_C_INT_0_WE = 0x10000000;
        constexpr   int PE_CH_PMU_CTL_CON_C_INT_0_WE_OFFSET = 28;
        constexpr   int PE_CH_PMU_CTL_CON_C_INT_0_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PMU_CTL_PMU_GM_WE = 0x4000000;
        constexpr   int PE_CH_PMU_CTL_PMU_GM_WE_OFFSET = 26;
        constexpr   int PE_CH_PMU_CTL_PMU_GM_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PMU_CTL_PMU_AV_WE = 0x1000000;
        constexpr   int PE_CH_PMU_CTL_PMU_AV_WE_OFFSET = 24;
        constexpr   int PE_CH_PMU_CTL_PMU_AV_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PMU_CTL_SEL_ICL_SINK_WE = 0x400000;
        constexpr   int PE_CH_PMU_CTL_SEL_ICL_SINK_WE_OFFSET = 22;
        constexpr   int PE_CH_PMU_CTL_SEL_ICL_SINK_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PMU_CTL_SEL_ICL_SRC_WE = 0x100000;
        constexpr   int PE_CH_PMU_CTL_SEL_ICL_SRC_WE_OFFSET = 20;
        constexpr   int PE_CH_PMU_CTL_SEL_ICL_SRC_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PMU_CTL_CON_PMU_FS_WE = 0x80000;
        constexpr   int PE_CH_PMU_CTL_CON_PMU_FS_WE_OFFSET = 19;
        constexpr   int PE_CH_PMU_CTL_CON_PMU_FS_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PMU_CTL_CON_FS_S_WE = 0x40000;
        constexpr   int PE_CH_PMU_CTL_CON_FS_S_WE_OFFSET = 18;
        constexpr   int PE_CH_PMU_CTL_CON_FS_S_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PMU_CTL_SEL_PMU_FB_WE = 0x10000;
        constexpr   int PE_CH_PMU_CTL_SEL_PMU_FB_WE_OFFSET = 16;
        constexpr   int PE_CH_PMU_CTL_SEL_PMU_FB_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PMU_CTL_SEL_PMU_FV = 0xe000;
        constexpr   int PE_CH_PMU_CTL_SEL_PMU_FV_OFFSET = 13;
        constexpr   int PE_CH_PMU_CTL_SEL_PMU_FV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PMU_CTL_CON_C_INT_0 = 0x1000;
        constexpr   int PE_CH_PMU_CTL_CON_C_INT_0_OFFSET = 12;
        constexpr   int PE_CH_PMU_CTL_CON_C_INT_0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PMU_CTL_PMU_GM = 0xc00;
        constexpr   int PE_CH_PMU_CTL_PMU_GM_OFFSET = 10;
        constexpr   int PE_CH_PMU_CTL_PMU_GM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PMU_CTL_PMU_AV = 0x300;
        constexpr   int PE_CH_PMU_CTL_PMU_AV_OFFSET = 8;
        constexpr   int PE_CH_PMU_CTL_PMU_AV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PMU_CTL_SEL_ICL_SINK = 0xc0;
        constexpr   int PE_CH_PMU_CTL_SEL_ICL_SINK_OFFSET = 6;
        constexpr   int PE_CH_PMU_CTL_SEL_ICL_SINK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PMU_CTL_SEL_ICL_SRC = 0x30;
        constexpr   int PE_CH_PMU_CTL_SEL_ICL_SRC_OFFSET = 4;
        constexpr   int PE_CH_PMU_CTL_SEL_ICL_SRC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PMU_CTL_CON_PMU_FS = 0x8;
        constexpr   int PE_CH_PMU_CTL_CON_PMU_FS_OFFSET = 3;
        constexpr   int PE_CH_PMU_CTL_CON_PMU_FS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PMU_CTL_CON_FS_S = 0x4;
        constexpr   int PE_CH_PMU_CTL_CON_FS_S_OFFSET = 2;
        constexpr   int PE_CH_PMU_CTL_CON_FS_S_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PMU_CTL_SEL_PMU_FB = 0x3;
        constexpr   int PE_CH_PMU_CTL_SEL_PMU_FB_OFFSET = 0;
        constexpr   int PE_CH_PMU_CTL_SEL_PMU_FB_RESET = 0x0;
        // Definitions for XPAT_PE_CH_Pg9_rev0::PE_CH_LVL_SEL_PMU_CTL
        constexpr  XDB::REG_ADDR_TYPE PE_CH_LVL_SEL_PMU_CTL = 0x90c;
        XDB__REG_STRING_TYPE  PE_CH_LVL_SEL_PMU_CTL_RESOURCES = "0-83";
        constexpr   XDB::REG_MASK_TYPE PE_CH_LVL_SEL_PMU_CTL_IM_WE = 0x8000000;
        constexpr   int PE_CH_LVL_SEL_PMU_CTL_IM_WE_OFFSET = 27;
        constexpr   int PE_CH_LVL_SEL_PMU_CTL_IM_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_LVL_SEL_PMU_CTL_CON_C_INT_1_WE = 0x4000000;
        constexpr   int PE_CH_LVL_SEL_PMU_CTL_CON_C_INT_1_WE_OFFSET = 26;
        constexpr   int PE_CH_LVL_SEL_PMU_CTL_CON_C_INT_1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_LVL_SEL_PMU_CTL_CON_PMU_COMP_CAP_WE = 0x2000000;
        constexpr   int PE_CH_LVL_SEL_PMU_CTL_CON_PMU_COMP_CAP_WE_OFFSET = 25;
        constexpr   int PE_CH_LVL_SEL_PMU_CTL_CON_PMU_COMP_CAP_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_LVL_SEL_PMU_CTL_SEL_MI_ICL_WE = 0x1000000;
        constexpr   int PE_CH_LVL_SEL_PMU_CTL_SEL_MI_ICL_WE_OFFSET = 24;
        constexpr   int PE_CH_LVL_SEL_PMU_CTL_SEL_MI_ICL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_LVL_SEL_PMU_CTL_I_CL_FILT_WE = 0x800000;
        constexpr   int PE_CH_LVL_SEL_PMU_CTL_I_CL_FILT_WE_OFFSET = 23;
        constexpr   int PE_CH_LVL_SEL_PMU_CTL_I_CL_FILT_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_LVL_SEL_PMU_CTL_SEL_VTT_WE = 0x100000;
        constexpr   int PE_CH_LVL_SEL_PMU_CTL_SEL_VTT_WE_OFFSET = 20;
        constexpr   int PE_CH_LVL_SEL_PMU_CTL_SEL_VTT_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_LVL_SEL_PMU_CTL_SEL_CVA_WE = 0x10000;
        constexpr   int PE_CH_LVL_SEL_PMU_CTL_SEL_CVA_WE_OFFSET = 16;
        constexpr   int PE_CH_LVL_SEL_PMU_CTL_SEL_CVA_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_LVL_SEL_PMU_CTL_IM = 0xf800;
        constexpr   int PE_CH_LVL_SEL_PMU_CTL_IM_OFFSET = 11;
        constexpr   int PE_CH_LVL_SEL_PMU_CTL_IM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_LVL_SEL_PMU_CTL_CON_C_INT_1 = 0x400;
        constexpr   int PE_CH_LVL_SEL_PMU_CTL_CON_C_INT_1_OFFSET = 10;
        constexpr   int PE_CH_LVL_SEL_PMU_CTL_CON_C_INT_1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_LVL_SEL_PMU_CTL_CON_PMU_COMP_CAP = 0x200;
        constexpr   int PE_CH_LVL_SEL_PMU_CTL_CON_PMU_COMP_CAP_OFFSET = 9;
        constexpr   int PE_CH_LVL_SEL_PMU_CTL_CON_PMU_COMP_CAP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_LVL_SEL_PMU_CTL_SEL_MI_ICL = 0x100;
        constexpr   int PE_CH_LVL_SEL_PMU_CTL_SEL_MI_ICL_OFFSET = 8;
        constexpr   int PE_CH_LVL_SEL_PMU_CTL_SEL_MI_ICL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_LVL_SEL_PMU_CTL_I_CL_FILT = 0x80;
        constexpr   int PE_CH_LVL_SEL_PMU_CTL_I_CL_FILT_OFFSET = 7;
        constexpr   int PE_CH_LVL_SEL_PMU_CTL_I_CL_FILT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_LVL_SEL_PMU_CTL_SEL_VTT = 0x30;
        constexpr   int PE_CH_LVL_SEL_PMU_CTL_SEL_VTT_OFFSET = 4;
        constexpr   int PE_CH_LVL_SEL_PMU_CTL_SEL_VTT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_LVL_SEL_PMU_CTL_SEL_CVA = 0x3;
        constexpr   int PE_CH_LVL_SEL_PMU_CTL_SEL_CVA_OFFSET = 0;
        constexpr   int PE_CH_LVL_SEL_PMU_CTL_SEL_CVA_RESET = 0x0;
        // Definitions for XPAT_PE_CH_Pg9_rev0::PE_CH_EN_PATH_CTL
        constexpr  XDB::REG_ADDR_TYPE PE_CH_EN_PATH_CTL = 0x910;
        XDB__REG_STRING_TYPE  PE_CH_EN_PATH_CTL_RESOURCES = "0-83";
        constexpr   XDB::REG_MASK_TYPE PE_CH_EN_PATH_CTL_SEL_FEA_EN_WE = 0x8000000;
        constexpr   int PE_CH_EN_PATH_CTL_SEL_FEA_EN_WE_OFFSET = 27;
        constexpr   int PE_CH_EN_PATH_CTL_SEL_FEA_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_EN_PATH_CTL_SEL_FD_EN_WE = 0x4000000;
        constexpr   int PE_CH_EN_PATH_CTL_SEL_FD_EN_WE_OFFSET = 26;
        constexpr   int PE_CH_EN_PATH_CTL_SEL_FD_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_EN_PATH_CTL_SEL_SYNC_EN_WE = 0x800000;
        constexpr   int PE_CH_EN_PATH_CTL_SEL_SYNC_EN_WE_OFFSET = 23;
        constexpr   int PE_CH_EN_PATH_CTL_SEL_SYNC_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_EN_PATH_CTL_SEL_ASYNC_EN_WE = 0x400000;
        constexpr   int PE_CH_EN_PATH_CTL_SEL_ASYNC_EN_WE_OFFSET = 22;
        constexpr   int PE_CH_EN_PATH_CTL_SEL_ASYNC_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_EN_PATH_CTL_SEL_RT_CA_WE = 0x80000;
        constexpr   int PE_CH_EN_PATH_CTL_SEL_RT_CA_WE_OFFSET = 19;
        constexpr   int PE_CH_EN_PATH_CTL_SEL_RT_CA_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_EN_PATH_CTL_SEL_PAT_EN_WE = 0x40000;
        constexpr   int PE_CH_EN_PATH_CTL_SEL_PAT_EN_WE_OFFSET = 18;
        constexpr   int PE_CH_EN_PATH_CTL_SEL_PAT_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_EN_PATH_CTL_SEL_DIAG_EN_WE = 0x20000;
        constexpr   int PE_CH_EN_PATH_CTL_SEL_DIAG_EN_WE_OFFSET = 17;
        constexpr   int PE_CH_EN_PATH_CTL_SEL_DIAG_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_EN_PATH_CTL_SP_EN_WE = 0x10000;
        constexpr   int PE_CH_EN_PATH_CTL_SP_EN_WE_OFFSET = 16;
        constexpr   int PE_CH_EN_PATH_CTL_SP_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_EN_PATH_CTL_SEL_FEA_EN = 0x800;
        constexpr   int PE_CH_EN_PATH_CTL_SEL_FEA_EN_OFFSET = 11;
        constexpr   int PE_CH_EN_PATH_CTL_SEL_FEA_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_EN_PATH_CTL_SEL_FD_EN = 0x400;
        constexpr   int PE_CH_EN_PATH_CTL_SEL_FD_EN_OFFSET = 10;
        constexpr   int PE_CH_EN_PATH_CTL_SEL_FD_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_EN_PATH_CTL_SEL_SYNC_EN = 0x80;
        constexpr   int PE_CH_EN_PATH_CTL_SEL_SYNC_EN_OFFSET = 7;
        constexpr   int PE_CH_EN_PATH_CTL_SEL_SYNC_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_EN_PATH_CTL_SEL_ASYNC_EN = 0x40;
        constexpr   int PE_CH_EN_PATH_CTL_SEL_ASYNC_EN_OFFSET = 6;
        constexpr   int PE_CH_EN_PATH_CTL_SEL_ASYNC_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_EN_PATH_CTL_SEL_RT_CA = 0x8;
        constexpr   int PE_CH_EN_PATH_CTL_SEL_RT_CA_OFFSET = 3;
        constexpr   int PE_CH_EN_PATH_CTL_SEL_RT_CA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_EN_PATH_CTL_SEL_PAT_EN = 0x4;
        constexpr   int PE_CH_EN_PATH_CTL_SEL_PAT_EN_OFFSET = 2;
        constexpr   int PE_CH_EN_PATH_CTL_SEL_PAT_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_EN_PATH_CTL_SEL_DIAG_EN = 0x2;
        constexpr   int PE_CH_EN_PATH_CTL_SEL_DIAG_EN_OFFSET = 1;
        constexpr   int PE_CH_EN_PATH_CTL_SEL_DIAG_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_EN_PATH_CTL_SP_EN = 0x1;
        constexpr   int PE_CH_EN_PATH_CTL_SP_EN_OFFSET = 0;
        constexpr   int PE_CH_EN_PATH_CTL_SP_EN_RESET = 0x0;
        // Definitions for XPAT_PE_CH_Pg9_rev0::PE_CH_DA_PATH_CTL
        constexpr  XDB::REG_ADDR_TYPE PE_CH_DA_PATH_CTL = 0x914;
        XDB__REG_STRING_TYPE  PE_CH_DA_PATH_CTL_RESOURCES = "0-83";
        constexpr   XDB::REG_MASK_TYPE PE_CH_DA_PATH_CTL_1_2_POL_WE = 0x80000000;
        constexpr   int PE_CH_DA_PATH_CTL_1_2_POL_WE_OFFSET = 31;
        constexpr   int PE_CH_DA_PATH_CTL_1_2_POL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_DA_PATH_CTL_HIZ_MD_WE = 0x40000000;
        constexpr   int PE_CH_DA_PATH_CTL_HIZ_MD_WE_OFFSET = 30;
        constexpr   int PE_CH_DA_PATH_CTL_HIZ_MD_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_DA_PATH_CTL_HOLD_DATA_WE = 0x20000000;
        constexpr   int PE_CH_DA_PATH_CTL_HOLD_DATA_WE_OFFSET = 29;
        constexpr   int PE_CH_DA_PATH_CTL_HOLD_DATA_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_DA_PATH_CTL_HOLD_EN_WE = 0x10000000;
        constexpr   int PE_CH_DA_PATH_CTL_HOLD_EN_WE_OFFSET = 28;
        constexpr   int PE_CH_DA_PATH_CTL_HOLD_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_DA_PATH_CTL_SEL_FEA_DA_WE = 0x8000000;
        constexpr   int PE_CH_DA_PATH_CTL_SEL_FEA_DA_WE_OFFSET = 27;
        constexpr   int PE_CH_DA_PATH_CTL_SEL_FEA_DA_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_DA_PATH_CTL_SEL_FD_DA_WE = 0x4000000;
        constexpr   int PE_CH_DA_PATH_CTL_SEL_FD_DA_WE_OFFSET = 26;
        constexpr   int PE_CH_DA_PATH_CTL_SEL_FD_DA_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_DA_PATH_CTL_SEL_SYNC_D_SRC_WE = 0x1000000;
        constexpr   int PE_CH_DA_PATH_CTL_SEL_SYNC_D_SRC_WE_OFFSET = 24;
        constexpr   int PE_CH_DA_PATH_CTL_SEL_SYNC_D_SRC_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_DA_PATH_CTL_SEL_PAT_FB_WE = 0x800000;
        constexpr   int PE_CH_DA_PATH_CTL_SEL_PAT_FB_WE_OFFSET = 23;
        constexpr   int PE_CH_DA_PATH_CTL_SEL_PAT_FB_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_DA_PATH_CTL_SEL_PE_BP_FB_WE = 0x400000;
        constexpr   int PE_CH_DA_PATH_CTL_SEL_PE_BP_FB_WE_OFFSET = 22;
        constexpr   int PE_CH_DA_PATH_CTL_SEL_PE_BP_FB_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_DA_PATH_CTL_SEL_ASYNC_DA_WE = 0x100000;
        constexpr   int PE_CH_DA_PATH_CTL_SEL_ASYNC_DA_WE_OFFSET = 20;
        constexpr   int PE_CH_DA_PATH_CTL_SEL_ASYNC_DA_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_DA_PATH_CTL_SEL_T_CK_WE = 0x80000;
        constexpr   int PE_CH_DA_PATH_CTL_SEL_T_CK_WE_OFFSET = 19;
        constexpr   int PE_CH_DA_PATH_CTL_SEL_T_CK_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_DA_PATH_CTL_SEL_PAT_DA_WE = 0x40000;
        constexpr   int PE_CH_DA_PATH_CTL_SEL_PAT_DA_WE_OFFSET = 18;
        constexpr   int PE_CH_DA_PATH_CTL_SEL_PAT_DA_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_DA_PATH_CTL_SEL_DIAG_D_WE = 0x20000;
        constexpr   int PE_CH_DA_PATH_CTL_SEL_DIAG_D_WE_OFFSET = 17;
        constexpr   int PE_CH_DA_PATH_CTL_SEL_DIAG_D_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_DA_PATH_CTL_SP_D_WE = 0x10000;
        constexpr   int PE_CH_DA_PATH_CTL_SP_D_WE_OFFSET = 16;
        constexpr   int PE_CH_DA_PATH_CTL_SP_D_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_DA_PATH_CTL_1_2_POL = 0x8000;
        constexpr   int PE_CH_DA_PATH_CTL_1_2_POL_OFFSET = 15;
        constexpr   int PE_CH_DA_PATH_CTL_1_2_POL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_DA_PATH_CTL_HIZ_MD = 0x4000;
        constexpr   int PE_CH_DA_PATH_CTL_HIZ_MD_OFFSET = 14;
        constexpr   int PE_CH_DA_PATH_CTL_HIZ_MD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_DA_PATH_CTL_HOLD_DATA = 0x2000;
        constexpr   int PE_CH_DA_PATH_CTL_HOLD_DATA_OFFSET = 13;
        constexpr   int PE_CH_DA_PATH_CTL_HOLD_DATA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_DA_PATH_CTL_HOLD_EN = 0x1000;
        constexpr   int PE_CH_DA_PATH_CTL_HOLD_EN_OFFSET = 12;
        constexpr   int PE_CH_DA_PATH_CTL_HOLD_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_DA_PATH_CTL_SEL_FEA_DA = 0x800;
        constexpr   int PE_CH_DA_PATH_CTL_SEL_FEA_DA_OFFSET = 11;
        constexpr   int PE_CH_DA_PATH_CTL_SEL_FEA_DA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_DA_PATH_CTL_SEL_FD_DA = 0x400;
        constexpr   int PE_CH_DA_PATH_CTL_SEL_FD_DA_OFFSET = 10;
        constexpr   int PE_CH_DA_PATH_CTL_SEL_FD_DA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_DA_PATH_CTL_SEL_SYNC_D_SRC = 0x300;
        constexpr   int PE_CH_DA_PATH_CTL_SEL_SYNC_D_SRC_OFFSET = 8;
        constexpr   int PE_CH_DA_PATH_CTL_SEL_SYNC_D_SRC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_DA_PATH_CTL_SEL_PAT_FB = 0x80;
        constexpr   int PE_CH_DA_PATH_CTL_SEL_PAT_FB_OFFSET = 7;
        constexpr   int PE_CH_DA_PATH_CTL_SEL_PAT_FB_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_DA_PATH_CTL_SEL_PE_BP_FB = 0x40;
        constexpr   int PE_CH_DA_PATH_CTL_SEL_PE_BP_FB_OFFSET = 6;
        constexpr   int PE_CH_DA_PATH_CTL_SEL_PE_BP_FB_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_DA_PATH_CTL_SEL_ASYNC_DA = 0x30;
        constexpr   int PE_CH_DA_PATH_CTL_SEL_ASYNC_DA_OFFSET = 4;
        constexpr   int PE_CH_DA_PATH_CTL_SEL_ASYNC_DA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_DA_PATH_CTL_SEL_T_CK = 0x8;
        constexpr   int PE_CH_DA_PATH_CTL_SEL_T_CK_OFFSET = 3;
        constexpr   int PE_CH_DA_PATH_CTL_SEL_T_CK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_DA_PATH_CTL_SEL_PAT_DA = 0x4;
        constexpr   int PE_CH_DA_PATH_CTL_SEL_PAT_DA_OFFSET = 2;
        constexpr   int PE_CH_DA_PATH_CTL_SEL_PAT_DA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_DA_PATH_CTL_SEL_DIAG_D = 0x2;
        constexpr   int PE_CH_DA_PATH_CTL_SEL_DIAG_D_OFFSET = 1;
        constexpr   int PE_CH_DA_PATH_CTL_SEL_DIAG_D_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_DA_PATH_CTL_SP_D = 0x1;
        constexpr   int PE_CH_DA_PATH_CTL_SP_D_OFFSET = 0;
        constexpr   int PE_CH_DA_PATH_CTL_SP_D_RESET = 0x0;
        // Definitions for XPAT_PE_CH_Pg9_rev0::PE_CH_CMP_PATH_CTL
        constexpr  XDB::REG_ADDR_TYPE PE_CH_CMP_PATH_CTL = 0x918;
        XDB__REG_STRING_TYPE  PE_CH_CMP_PATH_CTL_RESOURCES = "0-83";
        constexpr   XDB::REG_MASK_TYPE PE_CH_CMP_PATH_CTL_SEL_DIAG_CK_WE = 0x40000000;
        constexpr   int PE_CH_CMP_PATH_CTL_SEL_DIAG_CK_WE_OFFSET = 30;
        constexpr   int PE_CH_CMP_PATH_CTL_SEL_DIAG_CK_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_CMP_PATH_CTL_COMP_CK_POLARITY_WE = 0x20000000;
        constexpr   int PE_CH_CMP_PATH_CTL_COMP_CK_POLARITY_WE_OFFSET = 29;
        constexpr   int PE_CH_CMP_PATH_CTL_COMP_CK_POLARITY_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_CMP_PATH_CTL_TOGGLE_MODE_WE = 0x10000000;
        constexpr   int PE_CH_CMP_PATH_CTL_TOGGLE_MODE_WE_OFFSET = 28;
        constexpr   int PE_CH_CMP_PATH_CTL_TOGGLE_MODE_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_CMP_PATH_CTL_SEL_COMP_A_OUT_WE = 0x8000000;
        constexpr   int PE_CH_CMP_PATH_CTL_SEL_COMP_A_OUT_WE_OFFSET = 27;
        constexpr   int PE_CH_CMP_PATH_CTL_SEL_COMP_A_OUT_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_CMP_PATH_CTL_SEL_SYNCH_CA_OUT_WE = 0x4000000;
        constexpr   int PE_CH_CMP_PATH_CTL_SEL_SYNCH_CA_OUT_WE_OFFSET = 26;
        constexpr   int PE_CH_CMP_PATH_CTL_SEL_SYNCH_CA_OUT_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_CMP_PATH_CTL_SEL_ALT_CA_WE = 0x2000000;
        constexpr   int PE_CH_CMP_PATH_CTL_SEL_ALT_CA_WE_OFFSET = 25;
        constexpr   int PE_CH_CMP_PATH_CTL_SEL_ALT_CA_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_CMP_PATH_CTL_SEL_FEA_CA_WE = 0x800000;
        constexpr   int PE_CH_CMP_PATH_CTL_SEL_FEA_CA_WE_OFFSET = 23;
        constexpr   int PE_CH_CMP_PATH_CTL_SEL_FEA_CA_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_CMP_PATH_CTL_SEL_CA_DIG_DIAG_WE = 0x400000;
        constexpr   int PE_CH_CMP_PATH_CTL_SEL_CA_DIG_DIAG_WE_OFFSET = 22;
        constexpr   int PE_CH_CMP_PATH_CTL_SEL_CA_DIG_DIAG_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_CMP_PATH_CTL_SEL_CA_DIAG_WE = 0x200000;
        constexpr   int PE_CH_CMP_PATH_CTL_SEL_CA_DIAG_WE_OFFSET = 21;
        constexpr   int PE_CH_CMP_PATH_CTL_SEL_CA_DIAG_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_CMP_PATH_CTL_SEL_PE_DIAG_WE = 0x100000;
        constexpr   int PE_CH_CMP_PATH_CTL_SEL_PE_DIAG_WE_OFFSET = 20;
        constexpr   int PE_CH_CMP_PATH_CTL_SEL_PE_DIAG_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_CMP_PATH_CTL_SEL_CA_SRC_WE = 0x80000;
        constexpr   int PE_CH_CMP_PATH_CTL_SEL_CA_SRC_WE_OFFSET = 19;
        constexpr   int PE_CH_CMP_PATH_CTL_SEL_CA_SRC_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_CMP_PATH_CTL_SEL_RT_CA_SRC_WE = 0x40000;
        constexpr   int PE_CH_CMP_PATH_CTL_SEL_RT_CA_SRC_WE_OFFSET = 18;
        constexpr   int PE_CH_CMP_PATH_CTL_SEL_RT_CA_SRC_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_CMP_PATH_CTL_SEL_CA_WE = 0x20000;
        constexpr   int PE_CH_CMP_PATH_CTL_SEL_CA_WE_OFFSET = 17;
        constexpr   int PE_CH_CMP_PATH_CTL_SEL_CA_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_CMP_PATH_CTL_SP_CA_WE = 0x10000;
        constexpr   int PE_CH_CMP_PATH_CTL_SP_CA_WE_OFFSET = 16;
        constexpr   int PE_CH_CMP_PATH_CTL_SP_CA_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_CMP_PATH_CTL_SEL_DIAG_CK = 0x4000;
        constexpr   int PE_CH_CMP_PATH_CTL_SEL_DIAG_CK_OFFSET = 14;
        constexpr   int PE_CH_CMP_PATH_CTL_SEL_DIAG_CK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_CMP_PATH_CTL_COMP_CK_POLARITY = 0x2000;
        constexpr   int PE_CH_CMP_PATH_CTL_COMP_CK_POLARITY_OFFSET = 13;
        constexpr   int PE_CH_CMP_PATH_CTL_COMP_CK_POLARITY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_CMP_PATH_CTL_TOGGLE_MODE = 0x1000;
        constexpr   int PE_CH_CMP_PATH_CTL_TOGGLE_MODE_OFFSET = 12;
        constexpr   int PE_CH_CMP_PATH_CTL_TOGGLE_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_CMP_PATH_CTL_SEL_COMP_A_OUT = 0x800;
        constexpr   int PE_CH_CMP_PATH_CTL_SEL_COMP_A_OUT_OFFSET = 11;
        constexpr   int PE_CH_CMP_PATH_CTL_SEL_COMP_A_OUT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_CMP_PATH_CTL_SEL_SYNCH_CA_OUT = 0x400;
        constexpr   int PE_CH_CMP_PATH_CTL_SEL_SYNCH_CA_OUT_OFFSET = 10;
        constexpr   int PE_CH_CMP_PATH_CTL_SEL_SYNCH_CA_OUT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_CMP_PATH_CTL_SEL_ALT_CA = 0x200;
        constexpr   int PE_CH_CMP_PATH_CTL_SEL_ALT_CA_OFFSET = 9;
        constexpr   int PE_CH_CMP_PATH_CTL_SEL_ALT_CA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_CMP_PATH_CTL_SEL_FEA_CA = 0x80;
        constexpr   int PE_CH_CMP_PATH_CTL_SEL_FEA_CA_OFFSET = 7;
        constexpr   int PE_CH_CMP_PATH_CTL_SEL_FEA_CA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_CMP_PATH_CTL_SEL_CA_DIG_DIAG = 0x40;
        constexpr   int PE_CH_CMP_PATH_CTL_SEL_CA_DIG_DIAG_OFFSET = 6;
        constexpr   int PE_CH_CMP_PATH_CTL_SEL_CA_DIG_DIAG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_CMP_PATH_CTL_SEL_CA_DIAG = 0x20;
        constexpr   int PE_CH_CMP_PATH_CTL_SEL_CA_DIAG_OFFSET = 5;
        constexpr   int PE_CH_CMP_PATH_CTL_SEL_CA_DIAG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_CMP_PATH_CTL_SEL_PE_DIAG = 0x10;
        constexpr   int PE_CH_CMP_PATH_CTL_SEL_PE_DIAG_OFFSET = 4;
        constexpr   int PE_CH_CMP_PATH_CTL_SEL_PE_DIAG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_CMP_PATH_CTL_SEL_CA_SRC = 0x8;
        constexpr   int PE_CH_CMP_PATH_CTL_SEL_CA_SRC_OFFSET = 3;
        constexpr   int PE_CH_CMP_PATH_CTL_SEL_CA_SRC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_CMP_PATH_CTL_SEL_RT_CA_SRC = 0x4;
        constexpr   int PE_CH_CMP_PATH_CTL_SEL_RT_CA_SRC_OFFSET = 2;
        constexpr   int PE_CH_CMP_PATH_CTL_SEL_RT_CA_SRC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_CMP_PATH_CTL_SEL_CA = 0x2;
        constexpr   int PE_CH_CMP_PATH_CTL_SEL_CA_OFFSET = 1;
        constexpr   int PE_CH_CMP_PATH_CTL_SEL_CA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_CMP_PATH_CTL_SP_CA = 0x1;
        constexpr   int PE_CH_CMP_PATH_CTL_SP_CA_OFFSET = 0;
        constexpr   int PE_CH_CMP_PATH_CTL_SP_CA_RESET = 0x0;
        // Definitions for XPAT_PE_CH_Pg9_rev0::PE_CH_EN_DLY
        constexpr  XDB::REG_ADDR_TYPE PE_CH_EN_DLY = 0x920;
        XDB__REG_STRING_TYPE  PE_CH_EN_DLY_RESOURCES = "0-83";
        constexpr   XDB::REG_MASK_TYPE PE_CH_EN_DLY_EN_FEA_WE = 0x4000000;
        constexpr   int PE_CH_EN_DLY_EN_FEA_WE_OFFSET = 26;
        constexpr   int PE_CH_EN_DLY_EN_FEA_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_EN_DLY_EN_FD_WE = 0x10000;
        constexpr   int PE_CH_EN_DLY_EN_FD_WE_OFFSET = 16;
        constexpr   int PE_CH_EN_DLY_EN_FD_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_EN_DLY_EN_FEA = 0x7c00;
        constexpr   int PE_CH_EN_DLY_EN_FEA_OFFSET = 10;
        constexpr   int PE_CH_EN_DLY_EN_FEA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_EN_DLY_EN_FD = 0x1ff;
        constexpr   int PE_CH_EN_DLY_EN_FD_OFFSET = 0;
        constexpr   int PE_CH_EN_DLY_EN_FD_RESET = 0x0;
        // Definitions for XPAT_PE_CH_Pg9_rev0::PE_CH_DA_DLY
        constexpr  XDB::REG_ADDR_TYPE PE_CH_DA_DLY = 0x924;
        XDB__REG_STRING_TYPE  PE_CH_DA_DLY_RESOURCES = "0-83";
        constexpr   XDB::REG_MASK_TYPE PE_CH_DA_DLY_D_FEA_WE = 0x4000000;
        constexpr   int PE_CH_DA_DLY_D_FEA_WE_OFFSET = 26;
        constexpr   int PE_CH_DA_DLY_D_FEA_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_DA_DLY_D_FD_WE = 0x10000;
        constexpr   int PE_CH_DA_DLY_D_FD_WE_OFFSET = 16;
        constexpr   int PE_CH_DA_DLY_D_FD_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_DA_DLY_D_FEA = 0x7c00;
        constexpr   int PE_CH_DA_DLY_D_FEA_OFFSET = 10;
        constexpr   int PE_CH_DA_DLY_D_FEA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_DA_DLY_D_FD = 0x1ff;
        constexpr   int PE_CH_DA_DLY_D_FD_OFFSET = 0;
        constexpr   int PE_CH_DA_DLY_D_FD_RESET = 0x0;
        // Definitions for XPAT_PE_CH_Pg9_rev0::PE_CH_CMP_DLY
        constexpr  XDB::REG_ADDR_TYPE PE_CH_CMP_DLY = 0x928;
        XDB__REG_STRING_TYPE  PE_CH_CMP_DLY_RESOURCES = "0-83";
        constexpr   XDB::REG_MASK_TYPE PE_CH_CMP_DLY_CA_FEA_WE = 0x4000000;
        constexpr   int PE_CH_CMP_DLY_CA_FEA_WE_OFFSET = 26;
        constexpr   int PE_CH_CMP_DLY_CA_FEA_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_CMP_DLY_CA_FD_WE = 0x10000;
        constexpr   int PE_CH_CMP_DLY_CA_FD_WE_OFFSET = 16;
        constexpr   int PE_CH_CMP_DLY_CA_FD_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_CMP_DLY_CA_FEA = 0x7c00;
        constexpr   int PE_CH_CMP_DLY_CA_FEA_OFFSET = 10;
        constexpr   int PE_CH_CMP_DLY_CA_FEA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_CMP_DLY_CA_FD = 0x1ff;
        constexpr   int PE_CH_CMP_DLY_CA_FD_OFFSET = 0;
        constexpr   int PE_CH_CMP_DLY_CA_FD_RESET = 0x0;
        // Definitions for XPAT_PE_CH_Pg9_rev0::PE_CH_RAF_CTL
        constexpr  XDB::REG_ADDR_TYPE PE_CH_RAF_CTL = 0x930;
        XDB__REG_STRING_TYPE  PE_CH_RAF_CTL_RESOURCES = "0-83";
        constexpr   XDB::REG_MASK_TYPE PE_CH_RAF_CTL_SP_OT_WE = 0x20000000;
        constexpr   int PE_CH_RAF_CTL_SP_OT_WE_OFFSET = 29;
        constexpr   int PE_CH_RAF_CTL_SP_OT_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_RAF_CTL_SEL_OT_WE = 0x10000000;
        constexpr   int PE_CH_RAF_CTL_SEL_OT_WE_OFFSET = 28;
        constexpr   int PE_CH_RAF_CTL_SEL_OT_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_RAF_CTL_OT_EN_WE = 0x8000000;
        constexpr   int PE_CH_RAF_CTL_OT_EN_WE_OFFSET = 27;
        constexpr   int PE_CH_RAF_CTL_OT_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_RAF_CTL_SEL_ICL_WE = 0x1000000;
        constexpr   int PE_CH_RAF_CTL_SEL_ICL_WE_OFFSET = 24;
        constexpr   int PE_CH_RAF_CTL_SEL_ICL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_RAF_CTL_ICL_FLG_EN_WE = 0x800000;
        constexpr   int PE_CH_RAF_CTL_ICL_FLG_EN_WE_OFFSET = 23;
        constexpr   int PE_CH_RAF_CTL_ICL_FLG_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_RAF_CTL_EXT_ALM_EN_WE = 0x400000;
        constexpr   int PE_CH_RAF_CTL_EXT_ALM_EN_WE_OFFSET = 22;
        constexpr   int PE_CH_RAF_CTL_EXT_ALM_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_RAF_CTL_INT_ALM_EN_WE = 0x200000;
        constexpr   int PE_CH_RAF_CTL_INT_ALM_EN_WE_OFFSET = 21;
        constexpr   int PE_CH_RAF_CTL_INT_ALM_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_RAF_CTL_SP_FLG_WE = 0x100000;
        constexpr   int PE_CH_RAF_CTL_SP_FLG_WE_OFFSET = 20;
        constexpr   int PE_CH_RAF_CTL_SP_FLG_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_RAF_CTL_OT_RST_WE = 0x40000;
        constexpr   int PE_CH_RAF_CTL_OT_RST_WE_OFFSET = 18;
        constexpr   int PE_CH_RAF_CTL_OT_RST_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_RAF_CTL_ICL_RST_WE = 0x20000;
        constexpr   int PE_CH_RAF_CTL_ICL_RST_WE_OFFSET = 17;
        constexpr   int PE_CH_RAF_CTL_ICL_RST_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_RAF_CTL_SP_CH_RST_WE = 0x10000;
        constexpr   int PE_CH_RAF_CTL_SP_CH_RST_WE_OFFSET = 16;
        constexpr   int PE_CH_RAF_CTL_SP_CH_RST_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_RAF_CTL_SP_OT = 0x2000;
        constexpr   int PE_CH_RAF_CTL_SP_OT_OFFSET = 13;
        constexpr   int PE_CH_RAF_CTL_SP_OT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_RAF_CTL_SEL_OT = 0x1000;
        constexpr   int PE_CH_RAF_CTL_SEL_OT_OFFSET = 12;
        constexpr   int PE_CH_RAF_CTL_SEL_OT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_RAF_CTL_OT_EN = 0x800;
        constexpr   int PE_CH_RAF_CTL_OT_EN_OFFSET = 11;
        constexpr   int PE_CH_RAF_CTL_OT_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_RAF_CTL_SEL_ICL = 0x100;
        constexpr   int PE_CH_RAF_CTL_SEL_ICL_OFFSET = 8;
        constexpr   int PE_CH_RAF_CTL_SEL_ICL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_RAF_CTL_ICL_FLG_EN = 0x80;
        constexpr   int PE_CH_RAF_CTL_ICL_FLG_EN_OFFSET = 7;
        constexpr   int PE_CH_RAF_CTL_ICL_FLG_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_RAF_CTL_EXT_ALM_EN = 0x40;
        constexpr   int PE_CH_RAF_CTL_EXT_ALM_EN_OFFSET = 6;
        constexpr   int PE_CH_RAF_CTL_EXT_ALM_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_RAF_CTL_INT_ALM_EN = 0x20;
        constexpr   int PE_CH_RAF_CTL_INT_ALM_EN_OFFSET = 5;
        constexpr   int PE_CH_RAF_CTL_INT_ALM_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_RAF_CTL_SP_FLG = 0x10;
        constexpr   int PE_CH_RAF_CTL_SP_FLG_OFFSET = 4;
        constexpr   int PE_CH_RAF_CTL_SP_FLG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_RAF_CTL_OT_RST = 0x4;
        constexpr   int PE_CH_RAF_CTL_OT_RST_OFFSET = 2;
        constexpr   int PE_CH_RAF_CTL_OT_RST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_RAF_CTL_ICL_RST = 0x2;
        constexpr   int PE_CH_RAF_CTL_ICL_RST_OFFSET = 1;
        constexpr   int PE_CH_RAF_CTL_ICL_RST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_RAF_CTL_SP_CH_RST = 0x1;
        constexpr   int PE_CH_RAF_CTL_SP_CH_RST_OFFSET = 0;
        constexpr   int PE_CH_RAF_CTL_SP_CH_RST_RESET = 0x0;
        // Definitions for XPAT_PE_CH_Pg9_rev0::PE_CH_RNG_OSC
        constexpr  XDB::REG_ADDR_TYPE PE_CH_RNG_OSC = 0x934;
        XDB__REG_STRING_TYPE  PE_CH_RNG_OSC_RESOURCES = "0-83";
        constexpr   XDB::REG_MASK_TYPE PE_CH_RNG_OSC_RO_RST_WE = 0x80000000;
        constexpr   int PE_CH_RNG_OSC_RO_RST_WE_OFFSET = 31;
        constexpr   int PE_CH_RNG_OSC_RO_RST_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_RNG_OSC_RO_DLY_WE = 0x4000000;
        constexpr   int PE_CH_RNG_OSC_RO_DLY_WE_OFFSET = 26;
        constexpr   int PE_CH_RNG_OSC_RO_DLY_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_RNG_OSC_RO_WD_WE = 0x800000;
        constexpr   int PE_CH_RNG_OSC_RO_WD_WE_OFFSET = 23;
        constexpr   int PE_CH_RNG_OSC_RO_WD_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_RNG_OSC_RO_PL_WE = 0x40000;
        constexpr   int PE_CH_RNG_OSC_RO_PL_WE_OFFSET = 18;
        constexpr   int PE_CH_RNG_OSC_RO_PL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_RNG_OSC_RO_ST_WE = 0x20000;
        constexpr   int PE_CH_RNG_OSC_RO_ST_WE_OFFSET = 17;
        constexpr   int PE_CH_RNG_OSC_RO_ST_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_RNG_OSC_RO_EN_WE = 0x10000;
        constexpr   int PE_CH_RNG_OSC_RO_EN_WE_OFFSET = 16;
        constexpr   int PE_CH_RNG_OSC_RO_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_RNG_OSC_RO_RST = 0x8000;
        constexpr   int PE_CH_RNG_OSC_RO_RST_OFFSET = 15;
        constexpr   int PE_CH_RNG_OSC_RO_RST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_RNG_OSC_RO_DLY = 0xc00;
        constexpr   int PE_CH_RNG_OSC_RO_DLY_OFFSET = 10;
        constexpr   int PE_CH_RNG_OSC_RO_DLY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_RNG_OSC_RO_WD = 0x180;
        constexpr   int PE_CH_RNG_OSC_RO_WD_OFFSET = 7;
        constexpr   int PE_CH_RNG_OSC_RO_WD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_RNG_OSC_RO_PL = 0x4;
        constexpr   int PE_CH_RNG_OSC_RO_PL_OFFSET = 2;
        constexpr   int PE_CH_RNG_OSC_RO_PL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_RNG_OSC_RO_ST = 0x2;
        constexpr   int PE_CH_RNG_OSC_RO_ST_OFFSET = 1;
        constexpr   int PE_CH_RNG_OSC_RO_ST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_RNG_OSC_RO_EN = 0x1;
        constexpr   int PE_CH_RNG_OSC_RO_EN_OFFSET = 0;
        constexpr   int PE_CH_RNG_OSC_RO_EN_RESET = 0x0;
        // Definitions for XPAT_PE_CH_Pg9_rev0::PE_CH_F0_LVL
        constexpr  XDB::REG_ADDR_TYPE PE_CH_F0_LVL = 0x938;
        XDB__REG_STRING_TYPE  PE_CH_F0_LVL_RESOURCES = "0-83";
        constexpr   XDB::REG_MASK_TYPE PE_CH_F0_LVL_F0 = 0xffff;
        constexpr   int PE_CH_F0_LVL_F0_OFFSET = 0;
        constexpr   int PE_CH_F0_LVL_F0_RESET = 0x0;
        // Definitions for XPAT_PE_CH_Pg9_rev0::PE_CH_F1_LVL
        constexpr  XDB::REG_ADDR_TYPE PE_CH_F1_LVL = 0x93c;
        XDB__REG_STRING_TYPE  PE_CH_F1_LVL_RESOURCES = "0-83";
        constexpr   XDB::REG_MASK_TYPE PE_CH_F1_LVL_F1 = 0xffff;
        constexpr   int PE_CH_F1_LVL_F1_OFFSET = 0;
        constexpr   int PE_CH_F1_LVL_F1_RESET = 0x0;
        // Definitions for XPAT_PE_CH_Pg9_rev0::PE_CH_F2_LVL
        constexpr  XDB::REG_ADDR_TYPE PE_CH_F2_LVL = 0x940;
        XDB__REG_STRING_TYPE  PE_CH_F2_LVL_RESOURCES = "0-83";
        constexpr   XDB::REG_MASK_TYPE PE_CH_F2_LVL_F2 = 0xffff;
        constexpr   int PE_CH_F2_LVL_F2_OFFSET = 0;
        constexpr   int PE_CH_F2_LVL_F2_RESET = 0x0;
        // Definitions for XPAT_PE_CH_Pg9_rev0::PE_CH_ICLAMP_DPC_CTL
        constexpr  XDB::REG_ADDR_TYPE PE_CH_ICLAMP_DPC_CTL = 0x944;
        XDB__REG_STRING_TYPE  PE_CH_ICLAMP_DPC_CTL_RESOURCES = "0-83";
        constexpr   XDB::REG_MASK_TYPE PE_CH_ICLAMP_DPC_CTL_DPC_FL_EN_WE = 0x80000000;
        constexpr   int PE_CH_ICLAMP_DPC_CTL_DPC_FL_EN_WE_OFFSET = 31;
        constexpr   int PE_CH_ICLAMP_DPC_CTL_DPC_FL_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_ICLAMP_DPC_CTL_DPC_RS_EN_WE = 0x40000000;
        constexpr   int PE_CH_ICLAMP_DPC_CTL_DPC_RS_EN_WE_OFFSET = 30;
        constexpr   int PE_CH_ICLAMP_DPC_CTL_DPC_RS_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_ICLAMP_DPC_CTL_DPC_FL_WE = 0x10000000;
        constexpr   int PE_CH_ICLAMP_DPC_CTL_DPC_FL_WE_OFFSET = 28;
        constexpr   int PE_CH_ICLAMP_DPC_CTL_DPC_FL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_ICLAMP_DPC_CTL_DPC_RS_WE = 0x1000000;
        constexpr   int PE_CH_ICLAMP_DPC_CTL_DPC_RS_WE_OFFSET = 24;
        constexpr   int PE_CH_ICLAMP_DPC_CTL_DPC_RS_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_ICLAMP_DPC_CTL_ICLMP_WE = 0x10000;
        constexpr   int PE_CH_ICLAMP_DPC_CTL_ICLMP_WE_OFFSET = 16;
        constexpr   int PE_CH_ICLAMP_DPC_CTL_ICLMP_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_ICLAMP_DPC_CTL_DPC_FL_EN = 0x8000;
        constexpr   int PE_CH_ICLAMP_DPC_CTL_DPC_FL_EN_OFFSET = 15;
        constexpr   int PE_CH_ICLAMP_DPC_CTL_DPC_FL_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_ICLAMP_DPC_CTL_DPC_RS_EN = 0x4000;
        constexpr   int PE_CH_ICLAMP_DPC_CTL_DPC_RS_EN_OFFSET = 14;
        constexpr   int PE_CH_ICLAMP_DPC_CTL_DPC_RS_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_ICLAMP_DPC_CTL_DPC_FL = 0x3000;
        constexpr   int PE_CH_ICLAMP_DPC_CTL_DPC_FL_OFFSET = 12;
        constexpr   int PE_CH_ICLAMP_DPC_CTL_DPC_FL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_ICLAMP_DPC_CTL_DPC_RS = 0x300;
        constexpr   int PE_CH_ICLAMP_DPC_CTL_DPC_RS_OFFSET = 8;
        constexpr   int PE_CH_ICLAMP_DPC_CTL_DPC_RS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_ICLAMP_DPC_CTL_ICLMP = 0xff;
        constexpr   int PE_CH_ICLAMP_DPC_CTL_ICLMP_OFFSET = 0;
        constexpr   int PE_CH_ICLAMP_DPC_CTL_ICLMP_RESET = 0x0;
        // Definitions for XPAT_PE_CH_Pg9_rev0::PE_CH_PWR_DN1
        constexpr  XDB::REG_ADDR_TYPE PE_CH_PWR_DN1 = 0x948;
        XDB__REG_STRING_TYPE  PE_CH_PWR_DN1_RESOURCES = "0-83";
        constexpr   XDB::REG_MASK_TYPE PE_CH_PWR_DN1_TJ_ON_WE = 0x80000000;
        constexpr   int PE_CH_PWR_DN1_TJ_ON_WE_OFFSET = 31;
        constexpr   int PE_CH_PWR_DN1_TJ_ON_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PWR_DN1_MI_ILC_ON_WE = 0x40000000;
        constexpr   int PE_CH_PWR_DN1_MI_ILC_ON_WE_OFFSET = 30;
        constexpr   int PE_CH_PWR_DN1_MI_ILC_ON_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PWR_DN1_ILC_ON_WE = 0x20000000;
        constexpr   int PE_CH_PWR_DN1_ILC_ON_WE_OFFSET = 29;
        constexpr   int PE_CH_PWR_DN1_ILC_ON_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PWR_DN1_S_GND_ON_WE = 0x10000000;
        constexpr   int PE_CH_PWR_DN1_S_GND_ON_WE_OFFSET = 28;
        constexpr   int PE_CH_PWR_DN1_S_GND_ON_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PWR_DN1_F_GND_ON_WE = 0x8000000;
        constexpr   int PE_CH_PWR_DN1_F_GND_ON_WE_OFFSET = 27;
        constexpr   int PE_CH_PWR_DN1_F_GND_ON_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PWR_DN1_F2_LVL_ON_WE = 0x4000000;
        constexpr   int PE_CH_PWR_DN1_F2_LVL_ON_WE_OFFSET = 26;
        constexpr   int PE_CH_PWR_DN1_F2_LVL_ON_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PWR_DN1_CLMP_LVL_ON_WE = 0x2000000;
        constexpr   int PE_CH_PWR_DN1_CLMP_LVL_ON_WE_OFFSET = 25;
        constexpr   int PE_CH_PWR_DN1_CLMP_LVL_ON_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PWR_DN1_VTT_LVL_ON_WE = 0x1000000;
        constexpr   int PE_CH_PWR_DN1_VTT_LVL_ON_WE_OFFSET = 24;
        constexpr   int PE_CH_PWR_DN1_VTT_LVL_ON_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PWR_DN1_F1_LVL_ON_WE = 0x800000;
        constexpr   int PE_CH_PWR_DN1_F1_LVL_ON_WE_OFFSET = 23;
        constexpr   int PE_CH_PWR_DN1_F1_LVL_ON_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PWR_DN1_F0_LVL_ON_WE = 0x400000;
        constexpr   int PE_CH_PWR_DN1_F0_LVL_ON_WE_OFFSET = 22;
        constexpr   int PE_CH_PWR_DN1_F0_LVL_ON_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PWR_DN1_MI_FI_ICI_ON_WE = 0x200000;
        constexpr   int PE_CH_PWR_DN1_MI_FI_ICI_ON_WE_OFFSET = 21;
        constexpr   int PE_CH_PWR_DN1_MI_FI_ICI_ON_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PWR_DN1_ICL_ON_WE = 0x100000;
        constexpr   int PE_CH_PWR_DN1_ICL_ON_WE_OFFSET = 20;
        constexpr   int PE_CH_PWR_DN1_ICL_ON_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PWR_DN1_PMU_ON_WE = 0x80000;
        constexpr   int PE_CH_PWR_DN1_PMU_ON_WE_OFFSET = 19;
        constexpr   int PE_CH_PWR_DN1_PMU_ON_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PWR_DN1_DRV_ON_WE = 0x40000;
        constexpr   int PE_CH_PWR_DN1_DRV_ON_WE_OFFSET = 18;
        constexpr   int PE_CH_PWR_DN1_DRV_ON_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PWR_DN1_CH_BIAS_ON_WE = 0x20000;
        constexpr   int PE_CH_PWR_DN1_CH_BIAS_ON_WE_OFFSET = 17;
        constexpr   int PE_CH_PWR_DN1_CH_BIAS_ON_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PWR_DN1_DAC_CEN_ON_WE = 0x10000;
        constexpr   int PE_CH_PWR_DN1_DAC_CEN_ON_WE_OFFSET = 16;
        constexpr   int PE_CH_PWR_DN1_DAC_CEN_ON_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PWR_DN1_TJ_ON = 0x8000;
        constexpr   int PE_CH_PWR_DN1_TJ_ON_OFFSET = 15;
        constexpr   int PE_CH_PWR_DN1_TJ_ON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PWR_DN1_MI_ILC_ON = 0x4000;
        constexpr   int PE_CH_PWR_DN1_MI_ILC_ON_OFFSET = 14;
        constexpr   int PE_CH_PWR_DN1_MI_ILC_ON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PWR_DN1_ILC_ON = 0x2000;
        constexpr   int PE_CH_PWR_DN1_ILC_ON_OFFSET = 13;
        constexpr   int PE_CH_PWR_DN1_ILC_ON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PWR_DN1_S_GND_ON = 0x1000;
        constexpr   int PE_CH_PWR_DN1_S_GND_ON_OFFSET = 12;
        constexpr   int PE_CH_PWR_DN1_S_GND_ON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PWR_DN1_F_GND_ON = 0x800;
        constexpr   int PE_CH_PWR_DN1_F_GND_ON_OFFSET = 11;
        constexpr   int PE_CH_PWR_DN1_F_GND_ON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PWR_DN1_F2_LVL_ON = 0x400;
        constexpr   int PE_CH_PWR_DN1_F2_LVL_ON_OFFSET = 10;
        constexpr   int PE_CH_PWR_DN1_F2_LVL_ON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PWR_DN1_CLMP_LVL_ON = 0x200;
        constexpr   int PE_CH_PWR_DN1_CLMP_LVL_ON_OFFSET = 9;
        constexpr   int PE_CH_PWR_DN1_CLMP_LVL_ON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PWR_DN1_VTT_LVL_ON = 0x100;
        constexpr   int PE_CH_PWR_DN1_VTT_LVL_ON_OFFSET = 8;
        constexpr   int PE_CH_PWR_DN1_VTT_LVL_ON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PWR_DN1_F1_LVL_ON = 0x80;
        constexpr   int PE_CH_PWR_DN1_F1_LVL_ON_OFFSET = 7;
        constexpr   int PE_CH_PWR_DN1_F1_LVL_ON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PWR_DN1_F0_LVL_ON = 0x40;
        constexpr   int PE_CH_PWR_DN1_F0_LVL_ON_OFFSET = 6;
        constexpr   int PE_CH_PWR_DN1_F0_LVL_ON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PWR_DN1_MI_FI_ICI_ON = 0x20;
        constexpr   int PE_CH_PWR_DN1_MI_FI_ICI_ON_OFFSET = 5;
        constexpr   int PE_CH_PWR_DN1_MI_FI_ICI_ON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PWR_DN1_ICL_ON = 0x10;
        constexpr   int PE_CH_PWR_DN1_ICL_ON_OFFSET = 4;
        constexpr   int PE_CH_PWR_DN1_ICL_ON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PWR_DN1_PMU_ON = 0x8;
        constexpr   int PE_CH_PWR_DN1_PMU_ON_OFFSET = 3;
        constexpr   int PE_CH_PWR_DN1_PMU_ON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PWR_DN1_DRV_ON = 0x4;
        constexpr   int PE_CH_PWR_DN1_DRV_ON_OFFSET = 2;
        constexpr   int PE_CH_PWR_DN1_DRV_ON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PWR_DN1_CH_BIAS_ON = 0x2;
        constexpr   int PE_CH_PWR_DN1_CH_BIAS_ON_OFFSET = 1;
        constexpr   int PE_CH_PWR_DN1_CH_BIAS_ON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PWR_DN1_DAC_CEN_ON = 0x1;
        constexpr   int PE_CH_PWR_DN1_DAC_CEN_ON_OFFSET = 0;
        constexpr   int PE_CH_PWR_DN1_DAC_CEN_ON_RESET = 0x0;
        // Definitions for XPAT_PE_CH_Pg9_rev0::PE_CH_PWR_DN2
        constexpr  XDB::REG_ADDR_TYPE PE_CH_PWR_DN2 = 0x94c;
        XDB__REG_STRING_TYPE  PE_CH_PWR_DN2_RESOURCES = "0-83";
        constexpr   XDB::REG_MASK_TYPE PE_CH_PWR_DN2_FD_FEA_SG_WE = 0x40000000;
        constexpr   int PE_CH_PWR_DN2_FD_FEA_SG_WE_OFFSET = 30;
        constexpr   int PE_CH_PWR_DN2_FD_FEA_SG_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PWR_DN2_EN_FD_FEA_ON_WE = 0x20000000;
        constexpr   int PE_CH_PWR_DN2_EN_FD_FEA_ON_WE_OFFSET = 29;
        constexpr   int PE_CH_PWR_DN2_EN_FD_FEA_ON_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PWR_DN2_DA_FD_FEA_ON_WE = 0x10000000;
        constexpr   int PE_CH_PWR_DN2_DA_FD_FEA_ON_WE_OFFSET = 28;
        constexpr   int PE_CH_PWR_DN2_DA_FD_FEA_ON_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PWR_DN2_RTIO_EN_ASYNC_MD_ON_WE = 0x400000;
        constexpr   int PE_CH_PWR_DN2_RTIO_EN_ASYNC_MD_ON_WE_OFFSET = 22;
        constexpr   int PE_CH_PWR_DN2_RTIO_EN_ASYNC_MD_ON_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PWR_DN2_RTIO_EN_SYNC_MD_ON_WE = 0x200000;
        constexpr   int PE_CH_PWR_DN2_RTIO_EN_SYNC_MD_ON_WE_OFFSET = 21;
        constexpr   int PE_CH_PWR_DN2_RTIO_EN_SYNC_MD_ON_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PWR_DN2_RTIO_EN_BASE_ON_WE = 0x100000;
        constexpr   int PE_CH_PWR_DN2_RTIO_EN_BASE_ON_WE_OFFSET = 20;
        constexpr   int PE_CH_PWR_DN2_RTIO_EN_BASE_ON_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PWR_DN2_RTIO_DA_FO_MD_ON_WE = 0x80000;
        constexpr   int PE_CH_PWR_DN2_RTIO_DA_FO_MD_ON_WE_OFFSET = 19;
        constexpr   int PE_CH_PWR_DN2_RTIO_DA_FO_MD_ON_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PWR_DN2_RTIO_DA_ASYNC_MD_ON_WE = 0x40000;
        constexpr   int PE_CH_PWR_DN2_RTIO_DA_ASYNC_MD_ON_WE_OFFSET = 18;
        constexpr   int PE_CH_PWR_DN2_RTIO_DA_ASYNC_MD_ON_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PWR_DN2_RTIO_DA_SYNC_MD_ON_WE = 0x20000;
        constexpr   int PE_CH_PWR_DN2_RTIO_DA_SYNC_MD_ON_WE_OFFSET = 17;
        constexpr   int PE_CH_PWR_DN2_RTIO_DA_SYNC_MD_ON_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PWR_DN2_RTIO_DA_BASE_ON_WE = 0x10000;
        constexpr   int PE_CH_PWR_DN2_RTIO_DA_BASE_ON_WE_OFFSET = 16;
        constexpr   int PE_CH_PWR_DN2_RTIO_DA_BASE_ON_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PWR_DN2_FD_FEA_SG = 0xc000;
        constexpr   int PE_CH_PWR_DN2_FD_FEA_SG_OFFSET = 14;
        constexpr   int PE_CH_PWR_DN2_FD_FEA_SG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PWR_DN2_EN_FD_FEA_ON = 0x2000;
        constexpr   int PE_CH_PWR_DN2_EN_FD_FEA_ON_OFFSET = 13;
        constexpr   int PE_CH_PWR_DN2_EN_FD_FEA_ON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PWR_DN2_DA_FD_FEA_ON = 0x1000;
        constexpr   int PE_CH_PWR_DN2_DA_FD_FEA_ON_OFFSET = 12;
        constexpr   int PE_CH_PWR_DN2_DA_FD_FEA_ON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PWR_DN2_RTIO_EN_ASYNC_MD_ON = 0x40;
        constexpr   int PE_CH_PWR_DN2_RTIO_EN_ASYNC_MD_ON_OFFSET = 6;
        constexpr   int PE_CH_PWR_DN2_RTIO_EN_ASYNC_MD_ON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PWR_DN2_RTIO_EN_SYNC_MD_ON = 0x20;
        constexpr   int PE_CH_PWR_DN2_RTIO_EN_SYNC_MD_ON_OFFSET = 5;
        constexpr   int PE_CH_PWR_DN2_RTIO_EN_SYNC_MD_ON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PWR_DN2_RTIO_EN_BASE_ON = 0x10;
        constexpr   int PE_CH_PWR_DN2_RTIO_EN_BASE_ON_OFFSET = 4;
        constexpr   int PE_CH_PWR_DN2_RTIO_EN_BASE_ON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PWR_DN2_RTIO_DA_FO_MD_ON = 0x8;
        constexpr   int PE_CH_PWR_DN2_RTIO_DA_FO_MD_ON_OFFSET = 3;
        constexpr   int PE_CH_PWR_DN2_RTIO_DA_FO_MD_ON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PWR_DN2_RTIO_DA_ASYNC_MD_ON = 0x4;
        constexpr   int PE_CH_PWR_DN2_RTIO_DA_ASYNC_MD_ON_OFFSET = 2;
        constexpr   int PE_CH_PWR_DN2_RTIO_DA_ASYNC_MD_ON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PWR_DN2_RTIO_DA_SYNC_MD_ON = 0x2;
        constexpr   int PE_CH_PWR_DN2_RTIO_DA_SYNC_MD_ON_OFFSET = 1;
        constexpr   int PE_CH_PWR_DN2_RTIO_DA_SYNC_MD_ON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PWR_DN2_RTIO_DA_BASE_ON = 0x1;
        constexpr   int PE_CH_PWR_DN2_RTIO_DA_BASE_ON_OFFSET = 0;
        constexpr   int PE_CH_PWR_DN2_RTIO_DA_BASE_ON_RESET = 0x0;
        // Definitions for XPAT_PE_CH_Pg9_rev0::PE_CH_PWR_DN3
        constexpr  XDB::REG_ADDR_TYPE PE_CH_PWR_DN3 = 0x950;
        XDB__REG_STRING_TYPE  PE_CH_PWR_DN3_RESOURCES = "0-83";
        constexpr   XDB::REG_MASK_TYPE PE_CH_PWR_DN3_CA_FD_FEA_ON_WE = 0x10000000;
        constexpr   int PE_CH_PWR_DN3_CA_FD_FEA_ON_WE_OFFSET = 28;
        constexpr   int PE_CH_PWR_DN3_CA_FD_FEA_ON_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PWR_DN3_RTIO_COMP_PH_2_ON_WE = 0x100000;
        constexpr   int PE_CH_PWR_DN3_RTIO_COMP_PH_2_ON_WE_OFFSET = 20;
        constexpr   int PE_CH_PWR_DN3_RTIO_COMP_PH_2_ON_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PWR_DN3_RTIO_COMP_BASE_ON_WE = 0x80000;
        constexpr   int PE_CH_PWR_DN3_RTIO_COMP_BASE_ON_WE_OFFSET = 19;
        constexpr   int PE_CH_PWR_DN3_RTIO_COMP_BASE_ON_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PWR_DN3_DIFF_COMP_ON_WE = 0x40000;
        constexpr   int PE_CH_PWR_DN3_DIFF_COMP_ON_WE_OFFSET = 18;
        constexpr   int PE_CH_PWR_DN3_DIFF_COMP_ON_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PWR_DN3_COMP_A_ON_WE = 0x10000;
        constexpr   int PE_CH_PWR_DN3_COMP_A_ON_WE_OFFSET = 16;
        constexpr   int PE_CH_PWR_DN3_COMP_A_ON_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PWR_DN3_CA_FD_FEA_ON = 0x1000;
        constexpr   int PE_CH_PWR_DN3_CA_FD_FEA_ON_OFFSET = 12;
        constexpr   int PE_CH_PWR_DN3_CA_FD_FEA_ON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PWR_DN3_RTIO_COMP_PH_2_ON = 0x10;
        constexpr   int PE_CH_PWR_DN3_RTIO_COMP_PH_2_ON_OFFSET = 4;
        constexpr   int PE_CH_PWR_DN3_RTIO_COMP_PH_2_ON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PWR_DN3_RTIO_COMP_BASE_ON = 0x8;
        constexpr   int PE_CH_PWR_DN3_RTIO_COMP_BASE_ON_OFFSET = 3;
        constexpr   int PE_CH_PWR_DN3_RTIO_COMP_BASE_ON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PWR_DN3_DIFF_COMP_ON = 0x4;
        constexpr   int PE_CH_PWR_DN3_DIFF_COMP_ON_OFFSET = 2;
        constexpr   int PE_CH_PWR_DN3_DIFF_COMP_ON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_PWR_DN3_COMP_A_ON = 0x1;
        constexpr   int PE_CH_PWR_DN3_COMP_A_ON_OFFSET = 0;
        constexpr   int PE_CH_PWR_DN3_COMP_A_ON_RESET = 0x0;
        // Definitions for XPAT_PE_CH_Pg9_rev0::PE_CH_MON_CTL
        constexpr  XDB::REG_ADDR_TYPE PE_CH_MON_CTL = 0x958;
        XDB__REG_STRING_TYPE  PE_CH_MON_CTL_RESOURCES = "0-83";
        constexpr   XDB::REG_MASK_TYPE PE_CH_MON_CTL_SEL_AUX_MON_N_WE = 0x10000000;
        constexpr   int PE_CH_MON_CTL_SEL_AUX_MON_N_WE_OFFSET = 28;
        constexpr   int PE_CH_MON_CTL_SEL_AUX_MON_N_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_MON_CTL_SEL_AUX_MON_P_WE = 0x1000000;
        constexpr   int PE_CH_MON_CTL_SEL_AUX_MON_P_WE_OFFSET = 24;
        constexpr   int PE_CH_MON_CTL_SEL_AUX_MON_P_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_MON_CTL_SEL_MON_N_WE = 0x100000;
        constexpr   int PE_CH_MON_CTL_SEL_MON_N_WE_OFFSET = 20;
        constexpr   int PE_CH_MON_CTL_SEL_MON_N_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_MON_CTL_SEL_MON_P_WE = 0x10000;
        constexpr   int PE_CH_MON_CTL_SEL_MON_P_WE_OFFSET = 16;
        constexpr   int PE_CH_MON_CTL_SEL_MON_P_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_MON_CTL_SEL_AUX_MON_N = 0x7000;
        constexpr   int PE_CH_MON_CTL_SEL_AUX_MON_N_OFFSET = 12;
        constexpr   int PE_CH_MON_CTL_SEL_AUX_MON_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_MON_CTL_SEL_AUX_MON_P = 0x700;
        constexpr   int PE_CH_MON_CTL_SEL_AUX_MON_P_OFFSET = 8;
        constexpr   int PE_CH_MON_CTL_SEL_AUX_MON_P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_MON_CTL_SEL_MON_N = 0x70;
        constexpr   int PE_CH_MON_CTL_SEL_MON_N_OFFSET = 4;
        constexpr   int PE_CH_MON_CTL_SEL_MON_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_MON_CTL_SEL_MON_P = 0x7;
        constexpr   int PE_CH_MON_CTL_SEL_MON_P_OFFSET = 0;
        constexpr   int PE_CH_MON_CTL_SEL_MON_P_RESET = 0x0;
        // Definitions for XPAT_PE_CH_Pg9_rev0::PE_CH_DIAG
        constexpr  XDB::REG_ADDR_TYPE PE_CH_DIAG = 0x95c;
        XDB__REG_STRING_TYPE  PE_CH_DIAG_RESOURCES = "0-83";
        constexpr   XDB::REG_MASK_TYPE PE_CH_DIAG_CON_PMU_INT_ES_WE = 0x80000000;
        constexpr   int PE_CH_DIAG_CON_PMU_INT_ES_WE_OFFSET = 31;
        constexpr   int PE_CH_DIAG_CON_PMU_INT_ES_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_DIAG_CON_PMU_INT_EF_WE = 0x40000000;
        constexpr   int PE_CH_DIAG_CON_PMU_INT_EF_WE_OFFSET = 30;
        constexpr   int PE_CH_DIAG_CON_PMU_INT_EF_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_DIAG_I_CL_FILTER_WE = 0x20000000;
        constexpr   int PE_CH_DIAG_I_CL_FILTER_WE_OFFSET = 29;
        constexpr   int PE_CH_DIAG_I_CL_FILTER_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_DIAG_SEL_AD_WE = 0x10000;
        constexpr   int PE_CH_DIAG_SEL_AD_WE_OFFSET = 16;
        constexpr   int PE_CH_DIAG_SEL_AD_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_DIAG_CON_PMU_INT_ES = 0x8000;
        constexpr   int PE_CH_DIAG_CON_PMU_INT_ES_OFFSET = 15;
        constexpr   int PE_CH_DIAG_CON_PMU_INT_ES_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_DIAG_CON_PMU_INT_EF = 0x4000;
        constexpr   int PE_CH_DIAG_CON_PMU_INT_EF_OFFSET = 14;
        constexpr   int PE_CH_DIAG_CON_PMU_INT_EF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_DIAG_I_CL_FILTER = 0x2000;
        constexpr   int PE_CH_DIAG_I_CL_FILTER_OFFSET = 13;
        constexpr   int PE_CH_DIAG_I_CL_FILTER_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_DIAG_SEL_AD = 0x1f;
        constexpr   int PE_CH_DIAG_SEL_AD_OFFSET = 0;
        constexpr   int PE_CH_DIAG_SEL_AD_RESET = 0x0;
        // Definitions for XPAT_PE_CH_Pg9_rev0::TX_PIN2PIN_DESKEW
        constexpr  XDB::REG_ADDR_TYPE TX_PIN2PIN_DESKEW = 0x960;
        XDB__REG_STRING_TYPE  TX_PIN2PIN_DESKEW_RESOURCES = "0-83";
        constexpr   XDB::REG_MASK_TYPE TX_PIN2PIN_DESKEW_VAL = 0x1ff;
        constexpr   int TX_PIN2PIN_DESKEW_VAL_OFFSET = 0;
        constexpr   int TX_PIN2PIN_DESKEW_VAL_RESET = 0x0;
        // Definitions for XPAT_PE_CH_Pg9_rev0::LVL_SWINGXCMM
        constexpr  XDB::REG_ADDR_TYPE LVL_SWINGXCMM = 0x968;
        XDB__REG_STRING_TYPE  LVL_SWINGXCMM_RESOURCES = "0-83";
        constexpr   XDB::REG_MASK_TYPE LVL_SWINGXCMM_DPC_RS_EN = 0x20000;
        constexpr   int LVL_SWINGXCMM_DPC_RS_EN_OFFSET = 17;
        constexpr   int LVL_SWINGXCMM_DPC_RS_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LVL_SWINGXCMM_DPC_FL_EN = 0x10000;
        constexpr   int LVL_SWINGXCMM_DPC_FL_EN_OFFSET = 16;
        constexpr   int LVL_SWINGXCMM_DPC_FL_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LVL_SWINGXCMM_DPC_FL = 0xc000;
        constexpr   int LVL_SWINGXCMM_DPC_FL_OFFSET = 14;
        constexpr   int LVL_SWINGXCMM_DPC_FL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LVL_SWINGXCMM_DPC_RS = 0x3000;
        constexpr   int LVL_SWINGXCMM_DPC_RS_OFFSET = 12;
        constexpr   int LVL_SWINGXCMM_DPC_RS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LVL_SWINGXCMM_SW_FEA_PP = 0xf80;
        constexpr   int LVL_SWINGXCMM_SW_FEA_PP_OFFSET = 7;
        constexpr   int LVL_SWINGXCMM_SW_FEA_PP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LVL_SWINGXCMM_SW_FD_PP = 0x7f;
        constexpr   int LVL_SWINGXCMM_SW_FD_PP_OFFSET = 0;
        constexpr   int LVL_SWINGXCMM_SW_FD_PP_RESET = 0x0;
        // Definitions for XPAT_PE_CH_Pg9_rev0::LVL_SWINGXCMM_P
        constexpr  XDB::REG_ADDR_TYPE LVL_SWINGXCMM_P = 0x96c;
        constexpr   XDB::REG_MASK_TYPE LVL_SWINGXCMM_P_DRH_INDEX_WE = 0x800;
        constexpr   int LVL_SWINGXCMM_P_DRH_INDEX_WE_OFFSET = 11;
        constexpr   int LVL_SWINGXCMM_P_DRH_INDEX_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LVL_SWINGXCMM_P_DRH_INDEX = 0x7c0;
        constexpr   int LVL_SWINGXCMM_P_DRH_INDEX_OFFSET = 6;
        constexpr   int LVL_SWINGXCMM_P_DRH_INDEX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LVL_SWINGXCMM_P_DRL_INDEX_WE = 0x20;
        constexpr   int LVL_SWINGXCMM_P_DRL_INDEX_WE_OFFSET = 5;
        constexpr   int LVL_SWINGXCMM_P_DRL_INDEX_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LVL_SWINGXCMM_P_DRL_INDEX = 0x1f;
        constexpr   int LVL_SWINGXCMM_P_DRL_INDEX_OFFSET = 0;
        constexpr   int LVL_SWINGXCMM_P_DRL_INDEX_RESET = 0x0;
        // Definitions for XPAT_PE_CH_Pg9_rev0::PE_CH_ANALOG_CTL_REV7
        constexpr  XDB::REG_ADDR_TYPE PE_CH_ANALOG_CTL_REV7 = 0x984;
        XDB__REG_STRING_TYPE  PE_CH_ANALOG_CTL_REV7_RESOURCES = "0-83";
        constexpr   XDB::REG_MASK_TYPE PE_CH_ANALOG_CTL_REV7_IM_WE = 0x8000000;
        constexpr   int PE_CH_ANALOG_CTL_REV7_IM_WE_OFFSET = 27;
        constexpr   int PE_CH_ANALOG_CTL_REV7_IM_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_ANALOG_CTL_REV7_SEL_S_GND_WE = 0x4000000;
        constexpr   int PE_CH_ANALOG_CTL_REV7_SEL_S_GND_WE_OFFSET = 26;
        constexpr   int PE_CH_ANALOG_CTL_REV7_SEL_S_GND_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_ANALOG_CTL_REV7_SEL_F_GND_WE = 0x2000000;
        constexpr   int PE_CH_ANALOG_CTL_REV7_SEL_F_GND_WE_OFFSET = 25;
        constexpr   int PE_CH_ANALOG_CTL_REV7_SEL_F_GND_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_ANALOG_CTL_REV7_R_OUT_ADJ_WE = 0x80000;
        constexpr   int PE_CH_ANALOG_CTL_REV7_R_OUT_ADJ_WE_OFFSET = 19;
        constexpr   int PE_CH_ANALOG_CTL_REV7_R_OUT_ADJ_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_ANALOG_CTL_REV7_SEL_MI_0_4_WE = 0x10000;
        constexpr   int PE_CH_ANALOG_CTL_REV7_SEL_MI_0_4_WE_OFFSET = 16;
        constexpr   int PE_CH_ANALOG_CTL_REV7_SEL_MI_0_4_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_ANALOG_CTL_REV7_IM = 0xf800;
        constexpr   int PE_CH_ANALOG_CTL_REV7_IM_OFFSET = 11;
        constexpr   int PE_CH_ANALOG_CTL_REV7_IM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_ANALOG_CTL_REV7_SEL_S_GND = 0x400;
        constexpr   int PE_CH_ANALOG_CTL_REV7_SEL_S_GND_OFFSET = 10;
        constexpr   int PE_CH_ANALOG_CTL_REV7_SEL_S_GND_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_ANALOG_CTL_REV7_SEL_F_GND = 0x200;
        constexpr   int PE_CH_ANALOG_CTL_REV7_SEL_F_GND_OFFSET = 9;
        constexpr   int PE_CH_ANALOG_CTL_REV7_SEL_F_GND_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_ANALOG_CTL_REV7_R_OUT_ADJ = 0xf8;
        constexpr   int PE_CH_ANALOG_CTL_REV7_R_OUT_ADJ_OFFSET = 3;
        constexpr   int PE_CH_ANALOG_CTL_REV7_R_OUT_ADJ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_ANALOG_CTL_REV7_SEL_MI_0_4 = 0x7;
        constexpr   int PE_CH_ANALOG_CTL_REV7_SEL_MI_0_4_OFFSET = 0;
        constexpr   int PE_CH_ANALOG_CTL_REV7_SEL_MI_0_4_RESET = 0x0;
        // Definitions for XPAT_PE_CH_Pg9_rev0::PE_CH_LVL_SEL_PMU_CTL_REV7
        constexpr  XDB::REG_ADDR_TYPE PE_CH_LVL_SEL_PMU_CTL_REV7 = 0x98c;
        XDB__REG_STRING_TYPE  PE_CH_LVL_SEL_PMU_CTL_REV7_RESOURCES = "0-83";
        constexpr   XDB::REG_MASK_TYPE PE_CH_LVL_SEL_PMU_CTL_REV7_CON_C_INT_1_WE = 0x4000000;
        constexpr   int PE_CH_LVL_SEL_PMU_CTL_REV7_CON_C_INT_1_WE_OFFSET = 26;
        constexpr   int PE_CH_LVL_SEL_PMU_CTL_REV7_CON_C_INT_1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_LVL_SEL_PMU_CTL_REV7_CON_PMU_COMP_CAP_WE = 0x2000000;
        constexpr   int PE_CH_LVL_SEL_PMU_CTL_REV7_CON_PMU_COMP_CAP_WE_OFFSET = 25;
        constexpr   int PE_CH_LVL_SEL_PMU_CTL_REV7_CON_PMU_COMP_CAP_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_LVL_SEL_PMU_CTL_REV7_SEL_MI_ICL_WE = 0x1000000;
        constexpr   int PE_CH_LVL_SEL_PMU_CTL_REV7_SEL_MI_ICL_WE_OFFSET = 24;
        constexpr   int PE_CH_LVL_SEL_PMU_CTL_REV7_SEL_MI_ICL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_LVL_SEL_PMU_CTL_REV7_I_CL_FILT_WE = 0x800000;
        constexpr   int PE_CH_LVL_SEL_PMU_CTL_REV7_I_CL_FILT_WE_OFFSET = 23;
        constexpr   int PE_CH_LVL_SEL_PMU_CTL_REV7_I_CL_FILT_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_LVL_SEL_PMU_CTL_REV7_SEL_VTT_WE = 0x100000;
        constexpr   int PE_CH_LVL_SEL_PMU_CTL_REV7_SEL_VTT_WE_OFFSET = 20;
        constexpr   int PE_CH_LVL_SEL_PMU_CTL_REV7_SEL_VTT_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_LVL_SEL_PMU_CTL_REV7_SEL_CVA_WE = 0x10000;
        constexpr   int PE_CH_LVL_SEL_PMU_CTL_REV7_SEL_CVA_WE_OFFSET = 16;
        constexpr   int PE_CH_LVL_SEL_PMU_CTL_REV7_SEL_CVA_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_LVL_SEL_PMU_CTL_REV7_CON_C_INT_1 = 0x400;
        constexpr   int PE_CH_LVL_SEL_PMU_CTL_REV7_CON_C_INT_1_OFFSET = 10;
        constexpr   int PE_CH_LVL_SEL_PMU_CTL_REV7_CON_C_INT_1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_LVL_SEL_PMU_CTL_REV7_CON_PMU_COMP_CAP = 0x200;
        constexpr   int PE_CH_LVL_SEL_PMU_CTL_REV7_CON_PMU_COMP_CAP_OFFSET = 9;
        constexpr   int PE_CH_LVL_SEL_PMU_CTL_REV7_CON_PMU_COMP_CAP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_LVL_SEL_PMU_CTL_REV7_SEL_MI_ICL = 0x100;
        constexpr   int PE_CH_LVL_SEL_PMU_CTL_REV7_SEL_MI_ICL_OFFSET = 8;
        constexpr   int PE_CH_LVL_SEL_PMU_CTL_REV7_SEL_MI_ICL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_LVL_SEL_PMU_CTL_REV7_I_CL_FILT = 0x80;
        constexpr   int PE_CH_LVL_SEL_PMU_CTL_REV7_I_CL_FILT_OFFSET = 7;
        constexpr   int PE_CH_LVL_SEL_PMU_CTL_REV7_I_CL_FILT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_LVL_SEL_PMU_CTL_REV7_SEL_VTT = 0x30;
        constexpr   int PE_CH_LVL_SEL_PMU_CTL_REV7_SEL_VTT_OFFSET = 4;
        constexpr   int PE_CH_LVL_SEL_PMU_CTL_REV7_SEL_VTT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_CH_LVL_SEL_PMU_CTL_REV7_SEL_CVA = 0x3;
        constexpr   int PE_CH_LVL_SEL_PMU_CTL_REV7_SEL_CVA_OFFSET = 0;
        constexpr   int PE_CH_LVL_SEL_PMU_CTL_REV7_SEL_CVA_RESET = 0x0;
      // End Module XPAT_PE_CH_Pg9
      // Begin Module XPAT_ADC_PgA
        // Definitions for XPAT_ADC_PgA_rev0::PMU_ADC_CSR
        constexpr  XDB::REG_ADDR_TYPE PMU_ADC_CSR = 0xa00;
        constexpr   XDB::REG_MASK_TYPE PMU_ADC_CSR_ABORT = 0x1000;
        constexpr   int PMU_ADC_CSR_ABORT_OFFSET = 12;
        constexpr   XDB::REG_MASK_TYPE PMU_ADC_CSR_GO = 0x800;
        constexpr   int PMU_ADC_CSR_GO_OFFSET = 11;
        constexpr   XDB::REG_MASK_TYPE PMU_ADC_CSR_SMPL_WE = 0x400;
        constexpr   int PMU_ADC_CSR_SMPL_WE_OFFSET = 10;
        constexpr   XDB::REG_MASK_TYPE PMU_ADC_CSR_SMPL = 0x3ff;
        constexpr   int PMU_ADC_CSR_SMPL_OFFSET = 0;
        constexpr   int PMU_ADC_CSR_SMPL_RESET = 0x0;
        // Definitions for XPAT_ADC_PgA_rev0::PMU_ADC
        constexpr  XDB::REG_ADDR_TYPE PMU_ADC = 0xa04;
        XDB__REG_STRING_TYPE  PMU_ADC_RESOURCES = "0-83";
        constexpr   XDB::REG_MASK_TYPE PMU_ADC_TRIGGERED = 0x20000;
        constexpr   int PMU_ADC_TRIGGERED_OFFSET = 17;
        constexpr   int PMU_ADC_TRIGGERED_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PMU_ADC_ADC_READ_WE = 0x10000;
        constexpr   int PMU_ADC_ADC_READ_WE_OFFSET = 16;
        constexpr   int PMU_ADC_ADC_READ_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PMU_ADC_ADC_READ = 0xffff;
        constexpr   int PMU_ADC_ADC_READ_OFFSET = 0;
        XDB__REG_STRING_TYPE PMU_ADC_ADC_READ_MODE = "Straight";
        constexpr   double PMU_ADC_ADC_READ_VMIN = -1.5;
        XDB__REG_STRING_TYPE PMU_ADC_ADC_READ_RANGE[] = {"MV_6V", "IR0_4.9152uA", "IR1_49.152uA", "IR2_491.52uA", "IR3_4.9152mA", "IR4_49.152mA", 0};
        constexpr   double PMU_ADC_ADC_READ_LSB = 91.55413e-6;
        constexpr   double PMU_ADC_ADC_READ_LSB_arr[] = {91.55413e-6, 150e-12, 1.5e-9, 15e-9, 150e-9, 1.5e-6};
        // Definitions for XPAT_ADC_PgA_rev0::ADC_CAL
        constexpr  XDB::REG_ADDR_TYPE ADC_CAL = 0xa08;
        XDB__REG_STRING_TYPE  ADC_CAL_RESOURCES = "0-83";
        constexpr   XDB::REG_MASK_TYPE ADC_CAL_CALDAT = 0xffff;
        constexpr   int ADC_CAL_CALDAT_OFFSET = 0;
        XDB__REG_STRING_TYPE ADC_CAL_CALDAT_MODE = "2s-Comp";
        XDB__REG_STRING_TYPE ADC_CAL_CALDAT_VMIN = "-3V";
        XDB__REG_STRING_TYPE ADC_CAL_CALDAT_RANGE[] = {"MV_C0_6V", "IR0_C0_4.9152uA", "IR1_C0_49.152uA", "IR2_C0_491.52uA", "IR3_C0_4.9152mA", "IR4_C0_49.152mA", "C1_2.0", "C2_30.5166u", "C3_931.294p", 0};
        constexpr   double ADC_CAL_CALDAT_LSB = 91.55413e-6;
        constexpr   double ADC_CAL_CALDAT_LSB_arr[] = {91.55413e-6, 150e-12, 1.5e-9, 15e-9, 150e-9, 1.5e-6, 30.517578e-6, 2.3283064e-10, 3.5527136e-15};
        // Definitions for XPAT_ADC_PgA_rev0::ADC_CAL_P
        constexpr  XDB::REG_ADDR_TYPE ADC_CAL_P = 0xa0c;
        constexpr   XDB::REG_MASK_TYPE ADC_CAL_P_ADR = 0xff;
        constexpr   int ADC_CAL_P_ADR_OFFSET = 0;
        constexpr   int ADC_CAL_P_ADR_RESET = 0x0;
        // Definitions for XPAT_ADC_PgA_rev0::ADC_MEAS_P
        constexpr  XDB::REG_ADDR_TYPE ADC_MEAS_P = 0xa10;
        constexpr   XDB::REG_MASK_TYPE ADC_MEAS_P_ADR = 0x3ff;
        constexpr   int ADC_MEAS_P_ADR_OFFSET = 0;
        constexpr   int ADC_MEAS_P_ADR_RESET = 0x0;
        // Definitions for XPAT_ADC_PgA_rev0::ADC_MEAS
        constexpr  XDB::REG_ADDR_TYPE ADC_MEAS = 0xa14;
        XDB__REG_STRING_TYPE  ADC_MEAS_RESOURCES = "0,12..83";
        constexpr   XDB::REG_MASK_TYPE ADC_MEAS_DAT = 0xffff;
        constexpr   int ADC_MEAS_DAT_OFFSET = 0;
        XDB__REG_STRING_TYPE ADC_MEAS_DAT_MODE = "Straight";
        constexpr   double ADC_MEAS_DAT_VMIN = -1.5;
        XDB__REG_STRING_TYPE ADC_MEAS_DAT_RANGE[] = {"MV_6V", "MI_IR0_4.9152uA", "MI_IR1_49.152uA", "MI_IR2_491.52uA", "MI_IR3_4.9152mA", "MI_IR4_49.152mA", 0};
        constexpr   double ADC_MEAS_DAT_LSB = 91.55413e-6;
        constexpr   double ADC_MEAS_DAT_LSB_arr[] = {91.55413e-6, 150e-12, 1.5e-9, 15e-9, 150e-9, 1.5e-6};
        // Definitions for XPAT_ADC_PgA_rev0::ADC_MEAS_STIME
        constexpr  XDB::REG_ADDR_TYPE ADC_MEAS_STIME = 0xa18;
        constexpr   XDB::REG_MASK_TYPE ADC_MEAS_STIME_DLY = 0xffffff;
        constexpr   int ADC_MEAS_STIME_DLY_OFFSET = 0;
        constexpr   int ADC_MEAS_STIME_DLY_RESET = 0xdac;
        constexpr   double ADC_MEAS_STIME_DLY_LSB = 10e-9;
        // Definitions for XPAT_ADC_PgA_rev0::PMU_FV_REF
        constexpr  XDB::REG_ADDR_TYPE PMU_FV_REF = 0xa1c;
        XDB__REG_STRING_TYPE  PMU_FV_REF_RESOURCES = "0-83";
        constexpr   XDB::REG_MASK_TYPE PMU_FV_REF_VAL = 0xffff;
        constexpr   int PMU_FV_REF_VAL_OFFSET = 0;
        XDB__REG_STRING_TYPE PMU_FV_REF_VAL_MODE = "2s-Comp";
        XDB__REG_STRING_TYPE PMU_FV_REF_VAL_RANGE[] = {"FV_6V", 0};
        constexpr   double PMU_FV_REF_VAL_LSB = 183.1e-6;
        // Definitions for XPAT_ADC_PgA_rev0::PMU_FI_REF
        constexpr  XDB::REG_ADDR_TYPE PMU_FI_REF = 0xa20;
        XDB__REG_STRING_TYPE  PMU_FI_REF_RESOURCES = "0-83";
        constexpr   XDB::REG_MASK_TYPE PMU_FI_REF_VAL = 0xffff;
        constexpr   int PMU_FI_REF_VAL_OFFSET = 0;
        XDB__REG_STRING_TYPE PMU_FI_REF_VAL_MODE = "2s-Comp";
        XDB__REG_STRING_TYPE PMU_FI_REF_VAL_RANGE[] = {"IR0_4.096uA", "IR1_40.96uA", "IR2_409.6uA", "IR3_4.096mA", "IR4_40.96mA", 0};
        constexpr   double PMU_FI_REF_VAL_LSB = 0.125e-9;
        constexpr   double PMU_FI_REF_VAL_LSB_arr[] = {0.125e-9, 1.25e-9, 12.5e-9, 0.125e-6, 1.25e-6};
        // Definitions for XPAT_ADC_PgA_rev0::PMU_VC_REF
        constexpr  XDB::REG_ADDR_TYPE PMU_VC_REF = 0xa24;
        XDB__REG_STRING_TYPE  PMU_VC_REF_RESOURCES = "0-83";
        constexpr   XDB::REG_MASK_TYPE PMU_VC_REF_VAL = 0x1ff;
        constexpr   int PMU_VC_REF_VAL_OFFSET = 0;
        XDB__REG_STRING_TYPE PMU_VC_REF_VAL_MODE = "2s-Comp";
        XDB__REG_STRING_TYPE PMU_VC_REF_VAL_RANGE[] = {"VC_4V", 0};
        constexpr   double PMU_VC_REF_VAL_LSB = 15.65e-3;
        // Definitions for XPAT_ADC_PgA_rev0::PMU_IC_REF
        constexpr  XDB::REG_ADDR_TYPE PMU_IC_REF = 0xa28;
        XDB__REG_STRING_TYPE  PMU_IC_REF_RESOURCES = "0-83";
        constexpr   XDB::REG_MASK_TYPE PMU_IC_REF_VAL = 0xff;
        constexpr   int PMU_IC_REF_VAL_OFFSET = 0;
        XDB__REG_STRING_TYPE PMU_IC_REF_VAL_MODE = "Straight";
        XDB__REG_STRING_TYPE PMU_IC_REF_VAL_RANGE[] = {"IR0_4.096uA", "IR1_40.96uA", "IR2_409.6uA", "IR3_4.096mA", "IR4_40.96mA", 0};
        constexpr   double PMU_IC_REF_VAL_LSB = 16e-9;
        constexpr   double PMU_IC_REF_VAL_LSB_arr[] = {16e-9, 160e-9, 1.6e-6, 16e-6, 160e-6};
        // Definitions for XPAT_ADC_PgA_rev0::PMU_CAL
        constexpr  XDB::REG_ADDR_TYPE PMU_CAL = 0xa2c;
        XDB__REG_STRING_TYPE  PMU_CAL_RESOURCES = "0-83";
        constexpr   XDB::REG_MASK_TYPE PMU_CAL_CALDAT = 0xffff;
        constexpr   int PMU_CAL_CALDAT_OFFSET = 0;
        XDB__REG_STRING_TYPE PMU_CAL_CALDAT_MODE = "2s-Comp";
        XDB__REG_STRING_TYPE PMU_CAL_CALDAT_RANGE[] = {"FV_C0_6V", "FI_IR0_C0_4.096uA", "FI_IR1_C0_40.96uA", "FI_IR2_C0_409.6uA", "FI_IR3_C0_4.096mA", "FI_IR4_C0_40.96mA", "VC_C0_4V", "IC_IR0_C0_4.096uA", "IC_IR1_C0_40.96uA", "IC_IR2_C0_409.6uA", "IC_IR3_C0_4.096mA", "IC_IR4_C0_40.96mA", "C1_2.0", "C2_30.5166u", "C3_931.294p", 0};
        constexpr   double PMU_CAL_CALDAT_LSB = 183.1e-6;
        constexpr   double PMU_CAL_CALDAT_LSB_arr[] = {183.1e-6, 0.125e-9, 1.25e-9, 12.5e-9, 0.125e-6, 1.25e-6, 15.65e-3, 16e-9, 160e-9, 1.6e-6, 16e-6, 160e-6, 30.517578e-6, 2.3283064e-10, 3.5527136e-15};
        // Definitions for XPAT_ADC_PgA_rev0::PMU_CAL_P
        constexpr  XDB::REG_ADDR_TYPE PMU_CAL_P = 0xa30;
        constexpr   XDB::REG_MASK_TYPE PMU_CAL_P_ADR = 0xff;
        constexpr   int PMU_CAL_P_ADR_OFFSET = 0;
        constexpr   int PMU_CAL_P_ADR_RESET = 0x0;
        // Definitions for XPAT_ADC_PgA_rev0::PMU_FV_COR
        constexpr  XDB::REG_ADDR_TYPE PMU_FV_COR = 0xa34;
        XDB__REG_STRING_TYPE  PMU_FV_COR_RESOURCES = "0-83";
        constexpr   XDB::REG_MASK_TYPE PMU_FV_COR_REALIZED = 0x80000000;
        constexpr   int PMU_FV_COR_REALIZED_OFFSET = 31;
        constexpr   XDB::REG_MASK_TYPE PMU_FV_COR_VAL = 0xffff;
        constexpr   int PMU_FV_COR_VAL_OFFSET = 0;
        XDB__REG_STRING_TYPE PMU_FV_COR_VAL_MODE = "Straight";
        constexpr   double PMU_FV_COR_VAL_LSB = 150e-6;
        // Definitions for XPAT_ADC_PgA_rev0::PMU_FI_COR
        constexpr  XDB::REG_ADDR_TYPE PMU_FI_COR = 0xa38;
        XDB__REG_STRING_TYPE  PMU_FI_COR_RESOURCES = "0-83";
        constexpr   XDB::REG_MASK_TYPE PMU_FI_COR_REALIZED = 0x80000000;
        constexpr   int PMU_FI_COR_REALIZED_OFFSET = 31;
        constexpr   XDB::REG_MASK_TYPE PMU_FI_COR_VAL = 0xffff;
        constexpr   int PMU_FI_COR_VAL_OFFSET = 0;
        XDB__REG_STRING_TYPE PMU_FI_COR_VAL_MODE = "Straight";
        XDB__REG_STRING_TYPE PMU_FI_COR_VAL_RANGE[] = {"IR0_4.096uA", "IR1_40.96uA", "IR2_409.6uA", "IR3_4.096mA", "IR4_40.96mA", 0};
        constexpr   double PMU_FI_COR_VAL_LSB = 0.125e-9;
        constexpr   double PMU_FI_COR_VAL_LSB_arr[] = {0.125e-9, 1.25e-9, 12.5e-9, 0.125e-6, 1.25e-6};
        // Definitions for XPAT_ADC_PgA_rev0::PMU_VC_COR
        constexpr  XDB::REG_ADDR_TYPE PMU_VC_COR = 0xa3c;
        XDB__REG_STRING_TYPE  PMU_VC_COR_RESOURCES = "0-83";
        constexpr   XDB::REG_MASK_TYPE PMU_VC_COR_REALIZED = 0x80000000;
        constexpr   int PMU_VC_COR_REALIZED_OFFSET = 31;
        constexpr   XDB::REG_MASK_TYPE PMU_VC_COR_VAL = 0xff;
        constexpr   int PMU_VC_COR_VAL_OFFSET = 0;
        XDB__REG_STRING_TYPE PMU_VC_COR_VAL_MODE = "Straight";
        constexpr   double PMU_VC_COR_VAL_LSB = 10e-3;
        // Definitions for XPAT_ADC_PgA_rev0::PMU_IC_COR
        constexpr  XDB::REG_ADDR_TYPE PMU_IC_COR = 0xa40;
        XDB__REG_STRING_TYPE  PMU_IC_COR_RESOURCES = "0-83";
        constexpr   XDB::REG_MASK_TYPE PMU_IC_COR_REALIZED = 0x80000000;
        constexpr   int PMU_IC_COR_REALIZED_OFFSET = 31;
        constexpr   XDB::REG_MASK_TYPE PMU_IC_COR_VAL = 0xff;
        constexpr   int PMU_IC_COR_VAL_OFFSET = 0;
        XDB__REG_STRING_TYPE PMU_IC_COR_VAL_MODE = "Straight";
        XDB__REG_STRING_TYPE PMU_IC_COR_VAL_RANGE[] = {"IR0_4.096uA", "IR1_40.96uA", "IR2_409.6uA", "IR3_4.096mA", "IR4_40.96mA", 0};
        constexpr   double PMU_IC_COR_VAL_LSB = 16e-9;
        constexpr   double PMU_IC_COR_VAL_LSB_arr[] = {16e-9, 160e-9, 1.6e-6, 16e-6, 160e-6};
        // Definitions for XPAT_ADC_PgA_rev0::ADC_CAL_MODE
        constexpr  XDB::REG_ADDR_TYPE ADC_CAL_MODE = 0xa44;
        XDB__REG_STRING_TYPE  ADC_CAL_MODE_RESOURCES = "0-83";
        constexpr   XDB::REG_MASK_TYPE ADC_CAL_MODE_ADC_CAL_INH_WE = 0x8;
        constexpr   int ADC_CAL_MODE_ADC_CAL_INH_WE_OFFSET = 3;
        constexpr   int ADC_CAL_MODE_ADC_CAL_INH_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_CAL_MODE_ADC_CAL_INH = 0x4;
        constexpr   int ADC_CAL_MODE_ADC_CAL_INH_OFFSET = 2;
        constexpr   int ADC_CAL_MODE_ADC_CAL_INH_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_CAL_MODE_ADC_CAL_CM_INH_WE = 0x2;
        constexpr   int ADC_CAL_MODE_ADC_CAL_CM_INH_WE_OFFSET = 1;
        constexpr   int ADC_CAL_MODE_ADC_CAL_CM_INH_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_CAL_MODE_ADC_CAL_CM_INH = 0x1;
        constexpr   int ADC_CAL_MODE_ADC_CAL_CM_INH_OFFSET = 0;
        constexpr   int ADC_CAL_MODE_ADC_CAL_CM_INH_RESET = 0x0;
        // Definitions for XPAT_ADC_PgA_rev0::PMU_CFG
        constexpr  XDB::REG_ADDR_TYPE PMU_CFG = 0xa48;
        XDB__REG_STRING_TYPE  PMU_CFG_RESOURCES = "0-83";
        constexpr   XDB::REG_MASK_TYPE PMU_CFG_MVMI_WE = 0x8;
        constexpr   int PMU_CFG_MVMI_WE_OFFSET = 3;
        constexpr   int PMU_CFG_MVMI_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PMU_CFG_MVMI = 0x4;
        constexpr   int PMU_CFG_MVMI_OFFSET = 2;
        constexpr   int PMU_CFG_MVMI_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PMU_CFG_FVFI_WE = 0x2;
        constexpr   int PMU_CFG_FVFI_WE_OFFSET = 1;
        constexpr   int PMU_CFG_FVFI_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PMU_CFG_FVFI = 0x1;
        constexpr   int PMU_CFG_FVFI_OFFSET = 0;
        constexpr   int PMU_CFG_FVFI_RESET = 0x0;
        // Definitions for XPAT_ADC_PgA_rev0::CAL_SWITCH_CTL
        constexpr  XDB::REG_ADDR_TYPE CAL_SWITCH_CTL = 0xa4c;
        XDB__REG_STRING_TYPE  CAL_SWITCH_CTL_RESOURCES = "0,12..83";
        constexpr   XDB::REG_MASK_TYPE CAL_SWITCH_CTL_PE_VREF_DIV_2_WE = 0x800;
        constexpr   int CAL_SWITCH_CTL_PE_VREF_DIV_2_WE_OFFSET = 11;
        constexpr   int CAL_SWITCH_CTL_PE_VREF_DIV_2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_SWITCH_CTL_PE_VREF_DIV_2 = 0x400;
        constexpr   int CAL_SWITCH_CTL_PE_VREF_DIV_2_OFFSET = 10;
        constexpr   int CAL_SWITCH_CTL_PE_VREF_DIV_2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_SWITCH_CTL_PE_G4_WE = 0x200;
        constexpr   int CAL_SWITCH_CTL_PE_G4_WE_OFFSET = 9;
        constexpr   int CAL_SWITCH_CTL_PE_G4_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_SWITCH_CTL_PE_G4 = 0x100;
        constexpr   int CAL_SWITCH_CTL_PE_G4_OFFSET = 8;
        constexpr   int CAL_SWITCH_CTL_PE_G4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_SWITCH_CTL_PE_G8_WE = 0x80;
        constexpr   int CAL_SWITCH_CTL_PE_G8_WE_OFFSET = 7;
        constexpr   int CAL_SWITCH_CTL_PE_G8_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_SWITCH_CTL_PE_G8 = 0x40;
        constexpr   int CAL_SWITCH_CTL_PE_G8_OFFSET = 6;
        constexpr   int CAL_SWITCH_CTL_PE_G8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_SWITCH_CTL_CCAL_WE = 0x20;
        constexpr   int CAL_SWITCH_CTL_CCAL_WE_OFFSET = 5;
        constexpr   int CAL_SWITCH_CTL_CCAL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_SWITCH_CTL_CCAL = 0x10;
        constexpr   int CAL_SWITCH_CTL_CCAL_OFFSET = 4;
        constexpr   int CAL_SWITCH_CTL_CCAL_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE CAL_SWITCH_CTL_BD_CHF_WE = 0x8;
        constexpr   int CAL_SWITCH_CTL_BD_CHF_WE_OFFSET = 3;
        constexpr   int CAL_SWITCH_CTL_BD_CHF_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_SWITCH_CTL_BD_CHF = 0x4;
        constexpr   int CAL_SWITCH_CTL_BD_CHF_OFFSET = 2;
        constexpr   int CAL_SWITCH_CTL_BD_CHF_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE CAL_SWITCH_CTL_BD_CHS_WE = 0x2;
        constexpr   int CAL_SWITCH_CTL_BD_CHS_WE_OFFSET = 1;
        constexpr   int CAL_SWITCH_CTL_BD_CHS_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_SWITCH_CTL_BD_CHS = 0x1;
        constexpr   int CAL_SWITCH_CTL_BD_CHS_OFFSET = 0;
        constexpr   int CAL_SWITCH_CTL_BD_CHS_RESET = 0x1;
        // Definitions for XPAT_ADC_PgA_rev0::CAL_LOAD_CTL
        constexpr  XDB::REG_ADDR_TYPE CAL_LOAD_CTL = 0xa50;
        constexpr   XDB::REG_MASK_TYPE CAL_LOAD_CTL_RCAL_40MA_WE = 0x1000000;
        constexpr   int CAL_LOAD_CTL_RCAL_40MA_WE_OFFSET = 24;
        constexpr   int CAL_LOAD_CTL_RCAL_40MA_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_LOAD_CTL_RCAL_HF_40MA = 0x800000;
        constexpr   int CAL_LOAD_CTL_RCAL_HF_40MA_OFFSET = 23;
        constexpr   int CAL_LOAD_CTL_RCAL_HF_40MA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_LOAD_CTL_RCAL_HS_40MA = 0x400000;
        constexpr   int CAL_LOAD_CTL_RCAL_HS_40MA_OFFSET = 22;
        constexpr   int CAL_LOAD_CTL_RCAL_HS_40MA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_LOAD_CTL_RCAL_4MA_WE = 0x200000;
        constexpr   int CAL_LOAD_CTL_RCAL_4MA_WE_OFFSET = 21;
        constexpr   int CAL_LOAD_CTL_RCAL_4MA_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_LOAD_CTL_RCAL_HF_4MA = 0x100000;
        constexpr   int CAL_LOAD_CTL_RCAL_HF_4MA_OFFSET = 20;
        constexpr   int CAL_LOAD_CTL_RCAL_HF_4MA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_LOAD_CTL_RCAL_HS_4MA = 0x80000;
        constexpr   int CAL_LOAD_CTL_RCAL_HS_4MA_OFFSET = 19;
        constexpr   int CAL_LOAD_CTL_RCAL_HS_4MA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_LOAD_CTL_RCAL_400UA_WE = 0x40000;
        constexpr   int CAL_LOAD_CTL_RCAL_400UA_WE_OFFSET = 18;
        constexpr   int CAL_LOAD_CTL_RCAL_400UA_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_LOAD_CTL_RCAL_HF_400UA = 0x20000;
        constexpr   int CAL_LOAD_CTL_RCAL_HF_400UA_OFFSET = 17;
        constexpr   int CAL_LOAD_CTL_RCAL_HF_400UA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_LOAD_CTL_RCAL_HS_400UA = 0x10000;
        constexpr   int CAL_LOAD_CTL_RCAL_HS_400UA_OFFSET = 16;
        constexpr   int CAL_LOAD_CTL_RCAL_HS_400UA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_LOAD_CTL_RCAL_40UA_WE = 0x8000;
        constexpr   int CAL_LOAD_CTL_RCAL_40UA_WE_OFFSET = 15;
        constexpr   int CAL_LOAD_CTL_RCAL_40UA_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_LOAD_CTL_RCAL_HF_40UA = 0x4000;
        constexpr   int CAL_LOAD_CTL_RCAL_HF_40UA_OFFSET = 14;
        constexpr   int CAL_LOAD_CTL_RCAL_HF_40UA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_LOAD_CTL_RCAL_HS_40UA = 0x2000;
        constexpr   int CAL_LOAD_CTL_RCAL_HS_40UA_OFFSET = 13;
        constexpr   int CAL_LOAD_CTL_RCAL_HS_40UA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_LOAD_CTL_RCAL_4UA_WE = 0x1000;
        constexpr   int CAL_LOAD_CTL_RCAL_4UA_WE_OFFSET = 12;
        constexpr   int CAL_LOAD_CTL_RCAL_4UA_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_LOAD_CTL_RCAL_HF_4UA = 0x800;
        constexpr   int CAL_LOAD_CTL_RCAL_HF_4UA_OFFSET = 11;
        constexpr   int CAL_LOAD_CTL_RCAL_HF_4UA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_LOAD_CTL_RCAL_HS_4UA = 0x400;
        constexpr   int CAL_LOAD_CTL_RCAL_HS_4UA_OFFSET = 10;
        constexpr   int CAL_LOAD_CTL_RCAL_HS_4UA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_LOAD_CTL_RCAL_LOAD_SWF_WE = 0x200;
        constexpr   int CAL_LOAD_CTL_RCAL_LOAD_SWF_WE_OFFSET = 9;
        constexpr   int CAL_LOAD_CTL_RCAL_LOAD_SWF_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_LOAD_CTL_RCAL_LOAD_SWF = 0x100;
        constexpr   int CAL_LOAD_CTL_RCAL_LOAD_SWF_OFFSET = 8;
        constexpr   int CAL_LOAD_CTL_RCAL_LOAD_SWF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_LOAD_CTL_RCAL_LOAD_SWS_WE = 0x80;
        constexpr   int CAL_LOAD_CTL_RCAL_LOAD_SWS_WE_OFFSET = 7;
        constexpr   int CAL_LOAD_CTL_RCAL_LOAD_SWS_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_LOAD_CTL_RCAL_LOAD_SWS = 0x40;
        constexpr   int CAL_LOAD_CTL_RCAL_LOAD_SWS_OFFSET = 6;
        constexpr   int CAL_LOAD_CTL_RCAL_LOAD_SWS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_LOAD_CTL_CON_D_AN_IN_WE = 0x20;
        constexpr   int CAL_LOAD_CTL_CON_D_AN_IN_WE_OFFSET = 5;
        constexpr   int CAL_LOAD_CTL_CON_D_AN_IN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_LOAD_CTL_CON_D_AN_IN = 0x10;
        constexpr   int CAL_LOAD_CTL_CON_D_AN_IN_OFFSET = 4;
        constexpr   int CAL_LOAD_CTL_CON_D_AN_IN_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE CAL_LOAD_CTL_CON_D_CAL_WE = 0x8;
        constexpr   int CAL_LOAD_CTL_CON_D_CAL_WE_OFFSET = 3;
        constexpr   int CAL_LOAD_CTL_CON_D_CAL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_LOAD_CTL_CON_D_CAL = 0x4;
        constexpr   int CAL_LOAD_CTL_CON_D_CAL_OFFSET = 2;
        constexpr   int CAL_LOAD_CTL_CON_D_CAL_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE CAL_LOAD_CTL_CON_TCAL_LVL_WE = 0x2;
        constexpr   int CAL_LOAD_CTL_CON_TCAL_LVL_WE_OFFSET = 1;
        constexpr   int CAL_LOAD_CTL_CON_TCAL_LVL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CAL_LOAD_CTL_CON_TCAL_LVL = 0x1;
        constexpr   int CAL_LOAD_CTL_CON_TCAL_LVL_OFFSET = 0;
        constexpr   int CAL_LOAD_CTL_CON_TCAL_LVL_RESET = 0x1;
        // Definitions for XPAT_ADC_PgA_rev0::PE_FAULT
        constexpr  XDB::REG_ADDR_TYPE PE_FAULT = 0xa60;
        constexpr   XDB::REG_MASK_TYPE PE_FAULT_AL_FLAG = 0x7f;
        constexpr   int PE_FAULT_AL_FLAG_OFFSET = 0;
        constexpr   int PE_FAULT_AL_FLAG_RESET = 0x0;
        // Definitions for XPAT_ADC_PgA_rev0::CAL_FB_CTL
        constexpr  XDB::REG_ADDR_TYPE CAL_FB_CTL = 0xa54;
        constexpr   XDB::REG_MASK_TYPE CAL_FB_CTL_CON_FB3V3 = 0x1;
        constexpr   int CAL_FB_CTL_CON_FB3V3_OFFSET = 0;
        constexpr   int CAL_FB_CTL_CON_FB3V3_RESET = 0x0;
        // Definitions for XPAT_ADC_PgA_rev0::RLY_TMR
        constexpr  XDB::REG_ADDR_TYPE RLY_TMR = 0xa58;
        constexpr   XDB::REG_MASK_TYPE RLY_TMR_VAL = 0xfffff;
        constexpr   int RLY_TMR_VAL_OFFSET = 0;
        constexpr   int RLY_TMR_VAL_RESET = 0x1388;
        // Definitions for XPAT_ADC_PgA_rev0::RLY_STAT
        constexpr  XDB::REG_ADDR_TYPE RLY_STAT = 0xa5c;
        constexpr   XDB::REG_MASK_TYPE RLY_STAT_TMR_RB = 0xfffff;
        constexpr   int RLY_STAT_TMR_RB_OFFSET = 0;
        constexpr   int RLY_STAT_TMR_RB_RESET = 0x0;
        // Definitions for XPAT_ADC_PgA_rev0::LVL_STATUS
        constexpr  XDB::REG_ADDR_TYPE LVL_STATUS = 0xa64;
        XDB__REG_STRING_TYPE  LVL_STATUS_RESOURCES = "0-83";
        constexpr   XDB::REG_MASK_TYPE LVL_STATUS_PE_BERR = 0x10;
        constexpr   int LVL_STATUS_PE_BERR_OFFSET = 4;
        constexpr   int LVL_STATUS_PE_BERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LVL_STATUS_RLY_BUSY = 0x8;
        constexpr   int LVL_STATUS_RLY_BUSY_OFFSET = 3;
        constexpr   int LVL_STATUS_RLY_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LVL_STATUS_PE_BUSY = 0x4;
        constexpr   int LVL_STATUS_PE_BUSY_OFFSET = 2;
        constexpr   int LVL_STATUS_PE_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LVL_STATUS_ADC_BUSY = 0x2;
        constexpr   int LVL_STATUS_ADC_BUSY_OFFSET = 1;
        constexpr   int LVL_STATUS_ADC_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LVL_STATUS_DAC_BUSY = 0x1;
        constexpr   int LVL_STATUS_DAC_BUSY_OFFSET = 0;
        constexpr   int LVL_STATUS_DAC_BUSY_RESET = 0x0;
      // End Module XPAT_ADC_PgA
      // Begin Module XPAT_LVL_PgB
        // Definitions for XPAT_LVL_PgB_rev0::DRH_REF
        constexpr  XDB::REG_ADDR_TYPE DRH_REF = 0xb00;
        XDB__REG_STRING_TYPE  DRH_REF_RESOURCES = "0-83";
        constexpr   XDB::REG_MASK_TYPE DRH_REF_VAL = 0xffff;
        constexpr   int DRH_REF_VAL_OFFSET = 0;
        XDB__REG_STRING_TYPE DRH_REF_VAL_MODE = "2s-Comp";
        constexpr   double DRH_REF_VAL_LSB = 183.1e-6;
        // Definitions for XPAT_LVL_PgB_rev0::DRL_REF
        constexpr  XDB::REG_ADDR_TYPE DRL_REF = 0xb04;
        XDB__REG_STRING_TYPE  DRL_REF_RESOURCES = "0-83";
        constexpr   XDB::REG_MASK_TYPE DRL_REF_VAL = 0xffff;
        constexpr   int DRL_REF_VAL_OFFSET = 0;
        XDB__REG_STRING_TYPE DRL_REF_VAL_MODE = "2s-Comp";
        constexpr   double DRL_REF_VAL_LSB = 183.1e-6;
        // Definitions for XPAT_LVL_PgB_rev0::VTERM_REF
        constexpr  XDB::REG_ADDR_TYPE VTERM_REF = 0xb08;
        XDB__REG_STRING_TYPE  VTERM_REF_RESOURCES = "0-83";
        constexpr   XDB::REG_MASK_TYPE VTERM_REF_VAL = 0xffff;
        constexpr   int VTERM_REF_VAL_OFFSET = 0;
        XDB__REG_STRING_TYPE VTERM_REF_VAL_MODE = "2s-Comp";
        constexpr   double VTERM_REF_VAL_LSB = 183.1e-6;
        // Definitions for XPAT_LVL_PgB_rev0::CMP_TH_REF
        constexpr  XDB::REG_ADDR_TYPE CMP_TH_REF = 0xb0c;
        XDB__REG_STRING_TYPE  CMP_TH_REF_RESOURCES = "0-83";
        constexpr   XDB::REG_MASK_TYPE CMP_TH_REF_VAL = 0xffff;
        constexpr   int CMP_TH_REF_VAL_OFFSET = 0;
        XDB__REG_STRING_TYPE CMP_TH_REF_VAL_MODE = "2s-Comp";
        constexpr   double CMP_TH_REF_VAL_LSB = 183.1e-6;
        // Definitions for XPAT_LVL_PgB_rev0::LVL_CAL
        constexpr  XDB::REG_ADDR_TYPE LVL_CAL = 0xb10;
        XDB__REG_STRING_TYPE  LVL_CAL_RESOURCES = "0-83";
        constexpr   XDB::REG_MASK_TYPE LVL_CAL_CALDAT = 0xffff;
        constexpr   int LVL_CAL_CALDAT_OFFSET = 0;
        XDB__REG_STRING_TYPE LVL_CAL_CALDAT_MODE = "2s-Comp";
        XDB__REG_STRING_TYPE LVL_CAL_CALDAT_RANGE[] = {"C0_6V", "C1_2.0", "C2_30.5166u", "C3_931.294p", 0};
        constexpr   double LVL_CAL_CALDAT_LSB = 183.1e-6;
        constexpr   double LVL_CAL_CALDAT_LSB_arr[] = {183.1e-6, 30.517578e-6, 2.3283064e-10, 3.5527136e-15};
        // Definitions for XPAT_LVL_PgB_rev0::LVL_CAL_P
        constexpr  XDB::REG_ADDR_TYPE LVL_CAL_P = 0xb14;
        constexpr   XDB::REG_MASK_TYPE LVL_CAL_P_ADR = 0x1f;
        constexpr   int LVL_CAL_P_ADR_OFFSET = 0;
        constexpr   int LVL_CAL_P_ADR_RESET = 0x0;
        // Definitions for XPAT_LVL_PgB_rev0::DRH_COR
        constexpr  XDB::REG_ADDR_TYPE DRH_COR = 0xb18;
        XDB__REG_STRING_TYPE  DRH_COR_RESOURCES = "0-83";
        constexpr   XDB::REG_MASK_TYPE DRH_COR_REALIZED = 0x80000000;
        constexpr   int DRH_COR_REALIZED_OFFSET = 31;
        constexpr   XDB::REG_MASK_TYPE DRH_COR_VAL = 0xffff;
        constexpr   int DRH_COR_VAL_OFFSET = 0;
        XDB__REG_STRING_TYPE DRH_COR_VAL_MODE = "Straight";
        constexpr   double DRH_COR_VAL_LSB = 150e-6;
        // Definitions for XPAT_LVL_PgB_rev0::DRL_COR
        constexpr  XDB::REG_ADDR_TYPE DRL_COR = 0xb1c;
        XDB__REG_STRING_TYPE  DRL_COR_RESOURCES = "0-83";
        constexpr   XDB::REG_MASK_TYPE DRL_COR_REALIZED = 0x80000000;
        constexpr   int DRL_COR_REALIZED_OFFSET = 31;
        constexpr   XDB::REG_MASK_TYPE DRL_COR_VAL = 0xffff;
        constexpr   int DRL_COR_VAL_OFFSET = 0;
        XDB__REG_STRING_TYPE DRL_COR_VAL_MODE = "Straight";
        constexpr   double DRL_COR_VAL_LSB = 150e-6;
        // Definitions for XPAT_LVL_PgB_rev0::VTERM_COR
        constexpr  XDB::REG_ADDR_TYPE VTERM_COR = 0xb20;
        XDB__REG_STRING_TYPE  VTERM_COR_RESOURCES = "0-83";
        constexpr   XDB::REG_MASK_TYPE VTERM_COR_REALIZED = 0x80000000;
        constexpr   int VTERM_COR_REALIZED_OFFSET = 31;
        constexpr   XDB::REG_MASK_TYPE VTERM_COR_VAL = 0xffff;
        constexpr   int VTERM_COR_VAL_OFFSET = 0;
        XDB__REG_STRING_TYPE VTERM_COR_VAL_MODE = "Straight";
        constexpr   double VTERM_COR_VAL_LSB = 150e-6;
        // Definitions for XPAT_LVL_PgB_rev0::CMP_TH_COR
        constexpr  XDB::REG_ADDR_TYPE CMP_TH_COR = 0xb24;
        XDB__REG_STRING_TYPE  CMP_TH_COR_RESOURCES = "0-83";
        constexpr   XDB::REG_MASK_TYPE CMP_TH_COR_REALIZED = 0x80000000;
        constexpr   int CMP_TH_COR_REALIZED_OFFSET = 31;
        constexpr   XDB::REG_MASK_TYPE CMP_TH_COR_VAL = 0xffff;
        constexpr   int CMP_TH_COR_VAL_OFFSET = 0;
        XDB__REG_STRING_TYPE CMP_TH_COR_VAL_MODE = "Straight";
        constexpr   double CMP_TH_COR_VAL_LSB = 150e-6;
        // Definitions for XPAT_LVL_PgB_rev0::DAC_F0_OVERLAP
        constexpr  XDB::REG_ADDR_TYPE DAC_F0_OVERLAP = 0xb28;
        XDB__REG_STRING_TYPE  DAC_F0_OVERLAP_RESOURCES = "0-83";
        constexpr   XDB::REG_MASK_TYPE DAC_F0_OVERLAP_VAL = 0xff;
        constexpr   int DAC_F0_OVERLAP_VAL_OFFSET = 0;
        // Definitions for XPAT_LVL_PgB_rev0::DAC_F1_OVERLAP
        constexpr  XDB::REG_ADDR_TYPE DAC_F1_OVERLAP = 0xb2c;
        XDB__REG_STRING_TYPE  DAC_F1_OVERLAP_RESOURCES = "0-83";
        constexpr   XDB::REG_MASK_TYPE DAC_F1_OVERLAP_VAL = 0xff;
        constexpr   int DAC_F1_OVERLAP_VAL_OFFSET = 0;
        // Definitions for XPAT_LVL_PgB_rev0::DAC_F2_OVERLAP
        constexpr  XDB::REG_ADDR_TYPE DAC_F2_OVERLAP = 0xb30;
        XDB__REG_STRING_TYPE  DAC_F2_OVERLAP_RESOURCES = "0-83";
        constexpr   XDB::REG_MASK_TYPE DAC_F2_OVERLAP_VAL = 0xff;
        constexpr   int DAC_F2_OVERLAP_VAL_OFFSET = 0;
        // Definitions for XPAT_LVL_PgB_rev0::EXT_DAC_REF
        constexpr  XDB::REG_ADDR_TYPE EXT_DAC_REF = 0xb34;
        constexpr   XDB::REG_MASK_TYPE EXT_DAC_REF_VAL = 0xffff;
        constexpr   int EXT_DAC_REF_VAL_OFFSET = 0;
        constexpr   int EXT_DAC_REF_VAL_RESET = 0x0;
        XDB__REG_STRING_TYPE EXT_DAC_REF_VAL_MODE = "Straight";
        constexpr   double EXT_DAC_REF_VAL_LSB = 62.5e-6;
        // Definitions for XPAT_LVL_PgB_rev0::EXT_DAC_C0
        constexpr  XDB::REG_ADDR_TYPE EXT_DAC_C0 = 0xb38;
        constexpr   XDB::REG_MASK_TYPE EXT_DAC_C0_CALDAT = 0xffff;
        constexpr   int EXT_DAC_C0_CALDAT_OFFSET = 0;
        constexpr   int EXT_DAC_C0_CALDAT_RESET = 0x0;
        XDB__REG_STRING_TYPE EXT_DAC_C0_CALDAT_MODE = "2s-Comp";
        XDB__REG_STRING_TYPE EXT_DAC_C0_CALDAT_RANGE[] = {"C0_2.048V", 0};
        constexpr   double EXT_DAC_C0_CALDAT_LSB = 62.5e-6;
        // Definitions for XPAT_LVL_PgB_rev0::EXT_DAC_C1
        constexpr  XDB::REG_ADDR_TYPE EXT_DAC_C1 = 0xb3c;
        constexpr   XDB::REG_MASK_TYPE EXT_DAC_C1_CALDAT = 0xffff;
        constexpr   int EXT_DAC_C1_CALDAT_OFFSET = 0;
        constexpr   int EXT_DAC_C1_CALDAT_RESET = 0x8000;
        XDB__REG_STRING_TYPE EXT_DAC_C1_CALDAT_MODE = "Straight";
        XDB__REG_STRING_TYPE EXT_DAC_C1_CALDAT_RANGE[] = {"C1_2.0", 0};
        constexpr   double EXT_DAC_C1_CALDAT_LSB = 30.517578e-6;
        // Definitions for XPAT_LVL_PgB_rev0::EXT_DAC_COR
        constexpr  XDB::REG_ADDR_TYPE EXT_DAC_COR = 0xb40;
        constexpr   XDB::REG_MASK_TYPE EXT_DAC_COR_REALIZED = 0x80000000;
        constexpr   int EXT_DAC_COR_REALIZED_OFFSET = 31;
        constexpr   int EXT_DAC_COR_REALIZED_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EXT_DAC_COR_VAL = 0xffff;
        constexpr   int EXT_DAC_COR_VAL_OFFSET = 0;
        constexpr   int EXT_DAC_COR_VAL_RESET = 0x0;
        XDB__REG_STRING_TYPE EXT_DAC_COR_VAL_MODE = "Straight";
        constexpr   double EXT_DAC_COR_VAL_LSB = 62.5e-6;
        // Definitions for XPAT_LVL_PgB_rev0::PE_DRV_CTL
        constexpr  XDB::REG_ADDR_TYPE PE_DRV_CTL = 0xb58;
        XDB__REG_STRING_TYPE  PE_DRV_CTL_RESOURCES = "0-83";
        constexpr   XDB::REG_MASK_TYPE PE_DRV_CTL_DBG_MODE_WE = 0x80000000;
        constexpr   int PE_DRV_CTL_DBG_MODE_WE_OFFSET = 31;
        constexpr   int PE_DRV_CTL_DBG_MODE_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_DRV_CTL_DBG_MODE = 0x40000000;
        constexpr   int PE_DRV_CTL_DBG_MODE_OFFSET = 30;
        constexpr   int PE_DRV_CTL_DBG_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_DRV_CTL_MTR_MD_WE = 0x80;
        constexpr   int PE_DRV_CTL_MTR_MD_WE_OFFSET = 7;
        constexpr   XDB::REG_MASK_TYPE PE_DRV_CTL_MTR_MD = 0x40;
        constexpr   int PE_DRV_CTL_MTR_MD_OFFSET = 6;
        constexpr   int PE_DRV_CTL_MTR_MD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_DRV_CTL_SAFE_EN_WE = 0x20;
        constexpr   int PE_DRV_CTL_SAFE_EN_WE_OFFSET = 5;
        constexpr   int PE_DRV_CTL_SAFE_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_DRV_CTL_SAFE_EN = 0x10;
        constexpr   int PE_DRV_CTL_SAFE_EN_OFFSET = 4;
        constexpr   int PE_DRV_CTL_SAFE_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_DRV_CTL_VI_CON_WE = 0x8;
        constexpr   int PE_DRV_CTL_VI_CON_WE_OFFSET = 3;
        constexpr   int PE_DRV_CTL_VI_CON_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_DRV_CTL_VI_CON = 0x4;
        constexpr   int PE_DRV_CTL_VI_CON_OFFSET = 2;
        constexpr   int PE_DRV_CTL_VI_CON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_DRV_CTL_DIG_CON_WE = 0x2;
        constexpr   int PE_DRV_CTL_DIG_CON_WE_OFFSET = 1;
        constexpr   int PE_DRV_CTL_DIG_CON_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PE_DRV_CTL_DIG_CON = 0x1;
        constexpr   int PE_DRV_CTL_DIG_CON_OFFSET = 0;
        constexpr   int PE_DRV_CTL_DIG_CON_RESET = 0x0;
        // Definitions for XPAT_LVL_PgB_rev0::DUT_PIN_CFG
        constexpr  XDB::REG_ADDR_TYPE DUT_PIN_CFG = 0xb5c;
        XDB__REG_STRING_TYPE  DUT_PIN_CFG_RESOURCES = "0-83";
        constexpr   XDB::REG_MASK_TYPE DUT_PIN_CFG_DIR = 0x3;
        constexpr   int DUT_PIN_CFG_DIR_OFFSET = 0;
        constexpr   int DUT_PIN_CFG_DIR_RESET = 0x0;
      // End Module XPAT_LVL_PgB
      // Begin Module XPAT_DECOMP_PgC
        // Definitions for XPAT_DECOMP_PgC_rev0::DCMP_CSR
        constexpr  XDB::REG_ADDR_TYPE DCMP_CSR = 0xc00;
        constexpr   XDB::REG_MASK_TYPE DCMP_CSR_LITE_WE = 0x4000000;
        constexpr   int DCMP_CSR_LITE_WE_OFFSET = 26;
        constexpr   XDB::REG_MASK_TYPE DCMP_CSR_LITE = 0x2000000;
        constexpr   int DCMP_CSR_LITE_OFFSET = 25;
        constexpr   int DCMP_CSR_LITE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCMP_CSR_VMIF_FIFO_FULL = 0x1000000;
        constexpr   int DCMP_CSR_VMIF_FIFO_FULL_OFFSET = 24;
        constexpr   int DCMP_CSR_VMIF_FIFO_FULL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCMP_CSR_INST_ERR = 0x800000;
        constexpr   int DCMP_CSR_INST_ERR_OFFSET = 23;
        constexpr   int DCMP_CSR_INST_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCMP_CSR_FRM_ERR = 0x400000;
        constexpr   int DCMP_CSR_FRM_ERR_OFFSET = 22;
        constexpr   int DCMP_CSR_FRM_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCMP_CSR_CRC8_ERR = 0x200000;
        constexpr   int DCMP_CSR_CRC8_ERR_OFFSET = 21;
        constexpr   int DCMP_CSR_CRC8_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCMP_CSR_CRC32_ERR = 0x100000;
        constexpr   int DCMP_CSR_CRC32_ERR_OFFSET = 20;
        constexpr   int DCMP_CSR_CRC32_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCMP_CSR_VMIF_ST = 0xf0000;
        constexpr   int DCMP_CSR_VMIF_ST_OFFSET = 16;
        constexpr   int DCMP_CSR_VMIF_ST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCMP_CSR_VGEN_ST = 0xf000;
        constexpr   int DCMP_CSR_VGEN_ST_OFFSET = 12;
        constexpr   int DCMP_CSR_VGEN_ST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCMP_CSR_DCMP_ST = 0xf00;
        constexpr   int DCMP_CSR_DCMP_ST_OFFSET = 8;
        constexpr   int DCMP_CSR_DCMP_ST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCMP_CSR_BUSY = 0x80;
        constexpr   int DCMP_CSR_BUSY_OFFSET = 7;
        constexpr   int DCMP_CSR_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCMP_CSR_FLUSH_PIPE_WE = 0x20;
        constexpr   int DCMP_CSR_FLUSH_PIPE_WE_OFFSET = 5;
        constexpr   int DCMP_CSR_FLUSH_PIPE_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCMP_CSR_FLUSH_PIPE = 0x10;
        constexpr   int DCMP_CSR_FLUSH_PIPE_OFFSET = 4;
        constexpr   int DCMP_CSR_FLUSH_PIPE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCMP_CSR_RST_WE = 0x8;
        constexpr   int DCMP_CSR_RST_WE_OFFSET = 3;
        constexpr   int DCMP_CSR_RST_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCMP_CSR_RST = 0x4;
        constexpr   int DCMP_CSR_RST_OFFSET = 2;
        constexpr   int DCMP_CSR_RST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCMP_CSR_MODE_WE = 0x2;
        constexpr   int DCMP_CSR_MODE_WE_OFFSET = 1;
        constexpr   int DCMP_CSR_MODE_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCMP_CSR_MODE = 0x1;
        constexpr   int DCMP_CSR_MODE_OFFSET = 0;
        constexpr   int DCMP_CSR_MODE_RESET = 0x0;
        // Definitions for XPAT_DECOMP_PgC_rev0::DCMP_DAT
        constexpr  XDB::REG_ADDR_TYPE DCMP_DAT = 0xc04;
        constexpr   XDB::REG_MASK_TYPE DCMP_DAT_CDAT = 0xffffffff;
        constexpr   int DCMP_DAT_CDAT_OFFSET = 0;
        constexpr   int DCMP_DAT_CDAT_RESET = 0x0;
        // Definitions for XPAT_DECOMP_PgC_rev0::GWID_P
        constexpr  XDB::REG_ADDR_TYPE GWID_P = 0xc08;
        constexpr   XDB::REG_MASK_TYPE GWID_P_ID = 0x7f000;
        constexpr   int GWID_P_ID_OFFSET = 12;
        constexpr   int GWID_P_ID_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE GWID_P_PTR = 0xfff;
        constexpr   int GWID_P_PTR_OFFSET = 0;
        constexpr   int GWID_P_PTR_RESET = 0x0;
        // Definitions for XPAT_DECOMP_PgC_rev0::GWID_DAT
        constexpr  XDB::REG_ADDR_TYPE GWID_DAT = 0xc0c;
        constexpr   XDB::REG_MASK_TYPE GWID_DAT_DAT = 0xffffffff;
        constexpr   int GWID_DAT_DAT_OFFSET = 0;
        // Definitions for XPAT_DECOMP_PgC_rev0::XPAT_SIGID
        constexpr  XDB::REG_ADDR_TYPE XPAT_SIGID = 0xc10;
        XDB__REG_STRING_TYPE  XPAT_SIGID_RESOURCES = "0-83";
        constexpr   XDB::REG_MASK_TYPE XPAT_SIGID_MODE_WE = 0x10000;
        constexpr   int XPAT_SIGID_MODE_WE_OFFSET = 16;
        constexpr   int XPAT_SIGID_MODE_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XPAT_SIGID_MODE = 0x8000;
        constexpr   int XPAT_SIGID_MODE_OFFSET = 15;
        constexpr   int XPAT_SIGID_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XPAT_SIGID_EN_WE = 0x4000;
        constexpr   int XPAT_SIGID_EN_WE_OFFSET = 14;
        constexpr   int XPAT_SIGID_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XPAT_SIGID_EN = 0x2000;
        constexpr   int XPAT_SIGID_EN_OFFSET = 13;
        constexpr   int XPAT_SIGID_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XPAT_SIGID_ID_WE = 0x1000;
        constexpr   int XPAT_SIGID_ID_WE_OFFSET = 12;
        constexpr   int XPAT_SIGID_ID_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XPAT_SIGID_ID = 0xfff;
        constexpr   int XPAT_SIGID_ID_OFFSET = 0;
        constexpr   int XPAT_SIGID_ID_RESET = 0x0;
        // Definitions for XPAT_DECOMP_PgC_rev0::DCMP_DBG_PTR
        constexpr  XDB::REG_ADDR_TYPE DCMP_DBG_PTR = 0xc14;
        constexpr   XDB::REG_MASK_TYPE DCMP_DBG_PTR_RADDR_WE = 0x10000;
        constexpr   int DCMP_DBG_PTR_RADDR_WE_OFFSET = 16;
        constexpr   int DCMP_DBG_PTR_RADDR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCMP_DBG_PTR_RADDR = 0xff00;
        constexpr   int DCMP_DBG_PTR_RADDR_OFFSET = 8;
        constexpr   int DCMP_DBG_PTR_RADDR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCMP_DBG_PTR_WADDR_WE = 0x80;
        constexpr   int DCMP_DBG_PTR_WADDR_WE_OFFSET = 7;
        constexpr   int DCMP_DBG_PTR_WADDR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCMP_DBG_PTR_WADDR = 0x7f;
        constexpr   int DCMP_DBG_PTR_WADDR_OFFSET = 0;
        constexpr   int DCMP_DBG_PTR_WADDR_RESET = 0x0;
        // Definitions for XPAT_DECOMP_PgC_rev0::DCMP_DBG
        constexpr  XDB::REG_ADDR_TYPE DCMP_DBG = 0xc18;
        constexpr   XDB::REG_MASK_TYPE DCMP_DBG_DAT = 0xffffffff;
        constexpr   int DCMP_DBG_DAT_OFFSET = 0;
        constexpr   int DCMP_DBG_DAT_RESET = 0x0;
        // End Module XPAT_DECOMP_PgC
#ifdef INSTALL_REGTABLE
        void installRegTable(XDB::RegisterTable *tbl) {
            XDB::RegisterTable &myRegs = tbl->addLevel("PAT");
            // Module MPAT_SegIF_Pg10_to_CPI_SegIF_Pg0
            myRegs.add(new XDB::RegisterInfo("MPAT_EVRDBG", MPAT_EVRDBG, 0, 0xff800000),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(MPAT_EVRDBG_ALGN_EN), static_cast<unsigned int>(MPAT_EVRDBG_ALGN_EN),
                           "WE", static_cast<unsigned int>(MPAT_EVRDBG_FRC_WE), static_cast<unsigned int>(0x3f800000), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("MPAT_EVRGEN", MPAT_EVRGEN, 0, 0x1b1ffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(MPAT_EVRGEN_FLDBG), static_cast<unsigned int>(MPAT_EVRGEN_FLDBG),
                           "WE", static_cast<unsigned int>(MPAT_EVRGEN_DONE_WE), static_cast<unsigned int>(MPAT_EVRGEN_DONE),
                           "WE", static_cast<unsigned int>(MPAT_EVRGEN_EV_WE), static_cast<unsigned int>(0xffff), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("MPAT_FPGA_DIAG", MPAT_FPGA_DIAG, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("MPAT_FPGA_REV", MPAT_FPGA_REV, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("MPAT_RSRC_MSK", MPAT_RSRC_MSK, 0, 0xffffffff),
                       new XDB::MemHydrant(8,MPAT_RSRC_MSK_P,MPAT_RSRC_MSK_P_ADR));
            myRegs.add(new XDB::RegisterInfo("MPAT_RSRC_MSK_P", MPAT_RSRC_MSK_P, 0, 0x3c00ff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(MPAT_RSRC_MSK_P_SBUS_LFSR_SPD_WE), static_cast<unsigned int>(MPAT_RSRC_MSK_P_SBUS_LFSR_SPD_WE),
                           "RC", static_cast<unsigned int>(MPAT_RSRC_MSK_P_SBUS_LFSR_ERR), static_cast<unsigned int>(MPAT_RSRC_MSK_P_SBUS_LFSR_ERR),
                           "W", static_cast<unsigned int>(MPAT_RSRC_MSK_P_CLR), static_cast<unsigned int>(MPAT_RSRC_MSK_P_CLR),
                           "WE", static_cast<unsigned int>(MPAT_RSRC_MSK_P_ADR_WE), static_cast<unsigned int>(MPAT_RSRC_MSK_P_ADR), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("MPAT_SBUS_LFSR", MPAT_SBUS_LFSR, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("MPAT_SBUS_LFSRU", MPAT_SBUS_LFSRU, 0, 0xffffffff));
            // Module MPAT_CTL_Pg11_Pg13
            myRegs.add(new XDB::RegisterInfo("CLKDIV_CTL", CLKDIV_CTL, 0, 0x7),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(CLKDIV_CTL_VAR200_SYNC), static_cast<unsigned int>(CLKDIV_CTL_VAR200_SYNC),
                           "W", static_cast<unsigned int>(CLKDIV_CTL_FIX200_SYNC), static_cast<unsigned int>(CLKDIV_CTL_FIX200_SYNC),
                           "W", static_cast<unsigned int>(CLKDIV_CTL_RATE_SYNC), static_cast<unsigned int>(CLKDIV_CTL_RATE_SYNC), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("CPLD_CTL", CPLD_CTL, 0, 0xff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(CPLD_CTL_DIAG_MODE_EN_WE), static_cast<unsigned int>(0x40),
                           "WE", static_cast<unsigned int>(CPLD_CTL_CA_DQ_MAP_SEL_WE), static_cast<unsigned int>(0x10),
                           "WE", static_cast<unsigned int>(CPLD_CTL_CA_TRAIN_EN_WE), static_cast<unsigned int>(0x4),
                           "WE", static_cast<unsigned int>(CPLD_CTL_WR_LVL_EN_WE), static_cast<unsigned int>(0x1), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("FIX200_CLKDIV", FIX200_CLKDIV, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("MPAT_CSR", MPAT_CSR, 0, 0x1f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(MPAT_CSR_MAINT_ZQS_WE), static_cast<unsigned int>(MPAT_CSR_MAINT_ZQS),
                           "W", static_cast<unsigned int>(MPAT_CSR_DO_ZQS), static_cast<unsigned int>(MPAT_CSR_DO_ZQS),
                           "WE", static_cast<unsigned int>(MPAT_CSR_HS_RC_WE), static_cast<unsigned int>(MPAT_CSR_HS_RC), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("MPAT_RST", MPAT_RST, 0, 0x7f),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(MPAT_RST_PE_EN_RST), static_cast<unsigned int>(MPAT_RST_PE_EN_RST),
                           "W", static_cast<unsigned int>(MPAT_RST_PE_DIV_RST), static_cast<unsigned int>(MPAT_RST_PE_DIV_RST),
                           "W", static_cast<unsigned int>(MPAT_RST_SODIMM_RST), static_cast<unsigned int>(MPAT_RST_SODIMM_RST),
                           "W", static_cast<unsigned int>(MPAT_RST_SEQ_RST), static_cast<unsigned int>(MPAT_RST_SEQ_RST),
                           "W", static_cast<unsigned int>(MPAT_RST_FPGA_RST), static_cast<unsigned int>(MPAT_RST_FPGA_RST), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("MPAT_STATUS", MPAT_STATUS, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("MPAT_VTP", MPAT_VTP, 0, 0xf),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(MPAT_VTP_SEL_WE), static_cast<unsigned int>(MPAT_VTP_SEL),
                           "WE", static_cast<unsigned int>(MPAT_VTP_SET_WE), static_cast<unsigned int>(MPAT_VTP_SET), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("MPAT_XADC_DRP_ADR", MPAT_XADC_DRP_ADR, 0, 0x7f));
            myRegs.add(new XDB::RegisterInfo("MPAT_XADC_DRP_DAT", MPAT_XADC_DRP_DAT, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("MPAT_XADC_MEAS_CSR", MPAT_XADC_MEAS_CSR, 0, 0x1),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(MPAT_XADC_MEAS_CSR_START), static_cast<unsigned int>(MPAT_XADC_MEAS_CSR_START), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("MSYNC_DLY", MSYNC_DLY, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PAT_LATENCY_CNT", PAT_LATENCY_CNT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("PAT_START_CLK_CNT", PAT_START_CLK_CNT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("PAT_START_MOON_CNT", PAT_START_MOON_CNT, 0, 0xc0000000),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(PAT_START_MOON_CNT_MSYNC_EN_WE), static_cast<unsigned int>(PAT_START_MOON_CNT_MSYNC_EN), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("PAT_START_PM", PAT_START_PM, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PE_ALIGN_CSR", PE_ALIGN_CSR, "0,12..83", 0x5fff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(PE_ALIGN_CSR_FRC_RST), static_cast<unsigned int>(PE_ALIGN_CSR_FRC_RST),
                           "W", static_cast<unsigned int>(PE_ALIGN_CSR_FRC_ALIGN), static_cast<unsigned int>(PE_ALIGN_CSR_FRC_ALIGN),
                           "WE", static_cast<unsigned int>(PE_ALIGN_CSR_FRC_SEQBSY_WE), static_cast<unsigned int>(PE_ALIGN_CSR_FRC_SEQBSY),
                           "WE", static_cast<unsigned int>(PE_ALIGN_CSR_UI_OS_WE), static_cast<unsigned int>(PE_ALIGN_CSR_UI_OS),
                           "WE", static_cast<unsigned int>(PE_ALIGN_CSR_SLV_SEL_WE), static_cast<unsigned int>(PE_ALIGN_CSR_SLV_SEL),
                           "WE", static_cast<unsigned int>(PE_ALIGN_CSR_CTL_WE), static_cast<unsigned int>(PE_ALIGN_CSR_CTL),
                           "WE", static_cast<unsigned int>(PE_ALIGN_CSR_EN_WE), static_cast<unsigned int>(PE_ALIGN_CSR_EN), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("PE_ALIGN_STEPS", PE_ALIGN_STEPS, "0,12..83", 0x7ffffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(PE_ALIGN_STEPS_BIG_WE), static_cast<unsigned int>(PE_ALIGN_STEPS_BIG),
                           "WE", static_cast<unsigned int>(PE_ALIGN_STEPS_MED_WE), static_cast<unsigned int>(PE_ALIGN_STEPS_MED),
                           "WE", static_cast<unsigned int>(PE_ALIGN_STEPS_SM_WE), static_cast<unsigned int>(PE_ALIGN_STEPS_SM), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("PE_ALIGN_STEP_CNTS", PE_ALIGN_STEP_CNTS, "0,12..83", 0x0));
            myRegs.add(new XDB::RegisterInfo("PE_CAL_CTL", PE_CAL_CTL, "0,10,12,22,24,34,36,46,48,58,60,69,70,72,81,82", 0xfffffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(PE_CAL_CTL_CH_INV_WE), static_cast<unsigned int>(PE_CAL_CTL_CH_INV),
                           "WE", static_cast<unsigned int>(PE_CAL_CTL_CMP_SEL_WE), static_cast<unsigned int>(PE_CAL_CTL_CMP_SEL),
                           "WE", static_cast<unsigned int>(PE_CAL_CTL_CH_EN_WE), static_cast<unsigned int>(PE_CAL_CTL_CH_EN), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("PE_CAL_FAIL_CNT", PE_CAL_FAIL_CNT, "0,10,12,22,24,34,36,46,48,58,60,69,70,72,81,82", 0x2ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(PE_CAL_FAIL_CNT_BASE_CNT_WE), static_cast<unsigned int>(PE_CAL_FAIL_CNT_BASE_CNT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("PE_FIFO_DLY_TST", PE_FIFO_DLY_TST, "0,10,12,22,24,34,36,46,48,58,60,69,70,72,81,82", 0x7e7f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(PE_FIFO_DLY_TST_PHASE_WE), static_cast<unsigned int>(PE_FIFO_DLY_TST_PHASE),
                           "WE", static_cast<unsigned int>(PE_FIFO_DLY_TST_UI_SEL_WE), static_cast<unsigned int>(PE_FIFO_DLY_TST_UI_SEL),
                           "WE", static_cast<unsigned int>(PE_FIFO_DLY_TST_STRT_WE), static_cast<unsigned int>(PE_FIFO_DLY_TST_STRT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("PE_RX_BIT_SHIFT", PE_RX_BIT_SHIFT, "0,10,12,22,24,34,36,46,48,58,60,68,72,80", 0x1f));
            myRegs.add(new XDB::RegisterInfo("PE_RX_PHASE", PE_RX_PHASE, "0,10,12,22,24,34,36,46,48,58,60,68,72,80", 0x3f));
            myRegs.add(new XDB::RegisterInfo("PE_RX_PHASE_SHIFT", PE_RX_PHASE_SHIFT, "0,10,12,22,24,34,36,46,48,58,60,68,72,80", 0x3),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(PE_RX_PHASE_SHIFT_HALFUI_WE), static_cast<unsigned int>(PE_RX_PHASE_SHIFT_HALFUI), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("PE_RX_RB", PE_RX_RB, "0-8,10,12-20,22,24-32,34,36-44,46,48-56,58,60-70,72-82", 0x0));
            myRegs.add(new XDB::RegisterInfo("PE_TXEN_FRC", PE_TXEN_FRC, "0,10,12,22,24,34,36,46,48,58,60,70,72,82", 0x3));
            myRegs.add(new XDB::RegisterInfo("PE_TX_BIT_SHIFT", PE_TX_BIT_SHIFT, "0,10,12,22,24,34,36,46,48,58,60,69,70,72,81,82", 0x1f));
            myRegs.add(new XDB::RegisterInfo("PE_TX_FRC", PE_TX_FRC, "0-83", 0x3));
            myRegs.add(new XDB::RegisterInfo("PE_TX_FRC_MODE", PE_TX_FRC_MODE, 0, 0x3));
            myRegs.add(new XDB::RegisterInfo("PE_TX_PHASE", PE_TX_PHASE, "0,10,12,22,24,34,36,46,48,58,60,69,70,72,81,82", 0x3f));
            myRegs.add(new XDB::RegisterInfo("RATE_CLKDIV", RATE_CLKDIV, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("RESUME_CSR", RESUME_CSR, 0, 0xf3),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(RESUME_CSR_RESCTR), static_cast<unsigned int>(RESUME_CSR_RESCTR),
                           "WE", static_cast<unsigned int>(RESUME_CSR_MOON_WE), static_cast<unsigned int>(RESUME_CSR_MOON), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("RES_LATENCY_CNT", RES_LATENCY_CNT, 0, 0x1ff01ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(RES_LATENCY_CNT_CYC_WE), static_cast<unsigned int>(RES_LATENCY_CNT_CYC),
                           "WE", static_cast<unsigned int>(RES_LATENCY_CNT_DLY_WE), static_cast<unsigned int>(RES_LATENCY_CNT_DLY), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("RES_LATENCY_MEAS", RES_LATENCY_MEAS, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("RX_CLK_DIV_OS", RX_CLK_DIV_OS, "0,12..83", 0x3ff));
            myRegs.add(new XDB::RegisterInfo("RX_CLK_DLY_OS", RX_CLK_DLY_OS, "0,12..83", 0x7ff));
            myRegs.add(new XDB::RegisterInfo("RX_LATENCY", RX_LATENCY, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("RX_PE_CLK_DLY_ADJ", RX_PE_CLK_DLY_ADJ, "0,12..83", 0x7ff));
            myRegs.add(new XDB::RegisterInfo("RX_PE_PHASE_ADJ", RX_PE_PHASE_ADJ, "0,10,12,22,24,34,36,46,48,58,60,68,72,80", 0x1ff));
            myRegs.add(new XDB::RegisterInfo("RX_PORT2PORT_DESKEW", RX_PORT2PORT_DESKEW, "0,12..83", 0xfff));
            myRegs.add(new XDB::RegisterInfo("RX_T0_OFFSET_CM", RX_T0_OFFSET_CM, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("RX_T0_OFFSET_PE", RX_T0_OFFSET_PE, "0,12..83", 0x1fff));
            myRegs.add(new XDB::RegisterInfo("SEQ_CLK_CSR", SEQ_CLK_CSR, 0, 0x40007fff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(SEQ_CLK_CSR_SCLK_DET), static_cast<unsigned int>(SEQ_CLK_CSR_SCLK_DET),
                           "WE", static_cast<unsigned int>(SEQ_CLK_CSR_WINDOW_WE), static_cast<unsigned int>(SEQ_CLK_CSR_WINDOW),
                           "W", static_cast<unsigned int>(SEQ_CLK_CSR_CNT_EN), static_cast<unsigned int>(SEQ_CLK_CSR_CNT_EN), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SEQ_DRP_ADR", SEQ_DRP_ADR, 0, 0x7f));
            myRegs.add(new XDB::RegisterInfo("SEQ_DRP_DAT", SEQ_DRP_DAT, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("STARTUP_DLY", STARTUP_DLY, 0, 0x3ffff));
            myRegs.add(new XDB::RegisterInfo("ST_LAT_DLY", ST_LAT_DLY, 0, 0xfffff));
            myRegs.add(new XDB::RegisterInfo("T0_OFFSET_CM", T0_OFFSET_CM, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("TGEN_CTL", TGEN_CTL, 0, 0xfffff3),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(TGEN_CTL_TREF_EDGE_WE), static_cast<unsigned int>(TGEN_CTL_TREF_EDGE),
                           "WE", static_cast<unsigned int>(TGEN_CTL_TREF_SEL_WE), static_cast<unsigned int>(TGEN_CTL_TREF_SEL),
                           "WE", static_cast<unsigned int>(TGEN_CTL_TREF_C100_SEL_WE), static_cast<unsigned int>(TGEN_CTL_TREF_C100_SEL),
                           "WE", static_cast<unsigned int>(TGEN_CTL_T0_SYNC_SEL_WE), static_cast<unsigned int>(TGEN_CTL_T0_SYNC_SEL),
                           "W", static_cast<unsigned int>(TGEN_CTL_SEQ_REF_CLK_IN_MSK), static_cast<unsigned int>(TGEN_CTL_SEQ_REF_CLK_IN_MSK),
                           "RC", static_cast<unsigned int>(TGEN_CTL_PH_ADJ_LOOP_ERR), static_cast<unsigned int>(TGEN_CTL_PH_ADJ_LOOP_ERR),
                           "WE", static_cast<unsigned int>(TGEN_CTL_PH_ADJ_LOOP_EN_WE), static_cast<unsigned int>(TGEN_CTL_PH_ADJ_LOOP_EN), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("TGEN_MOON_CAL_CNT", TGEN_MOON_CAL_CNT, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("TGEN_MOON_DDS_CNT", TGEN_MOON_DDS_CNT, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("TGEN_MOON_FAIL_CNT", TGEN_MOON_FAIL_CNT, 0, 0x80000000),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(TGEN_MOON_FAIL_CNT_FAIL_CLR), static_cast<unsigned int>(TGEN_MOON_FAIL_CNT_FAIL_CLR), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("TGEN_MOON_REF50_CNT", TGEN_MOON_REF50_CNT, 0, 0xc001ffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(TGEN_MOON_REF50_CNT_MSYNC_EN_WE), static_cast<unsigned int>(TGEN_MOON_REF50_CNT_MSYNC_EN),
                           "WE", static_cast<unsigned int>(TGEN_MOON_REF50_CNT_CVAL_WE), static_cast<unsigned int>(TGEN_MOON_REF50_CNT_CVAL), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("TGEN_MOON_TREF_CNT", TGEN_MOON_TREF_CNT, 0, 0x1ffff));
            myRegs.add(new XDB::RegisterInfo("TREF_CLK_DLY", TREF_CLK_DLY, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("TREF_CTL", TREF_CTL, 0, 0xf),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(TREF_CTL_XDLY_WE), static_cast<unsigned int>(TREF_CTL_XDLY),
                           "WE", static_cast<unsigned int>(TREF_CTL_SEL_WE), static_cast<unsigned int>(TREF_CTL_SEL), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("TREF_DLY_GAIN", TREF_DLY_GAIN, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("TREF_DLY_OS", TREF_DLY_OS, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("TXR_BIST_BITMASKHI", TXR_BIST_BITMASKHI, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("TXR_BIST_BITMASKLO", TXR_BIST_BITMASKLO, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("TXR_BIST_CSR", TXR_BIST_CSR, 0, 0xef),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(TXR_BIST_CSR_DAT_SEL_HI_WE), static_cast<unsigned int>(0x60),
                           "WE", static_cast<unsigned int>(TXR_BIST_CSR_DAT_SEL_WE), static_cast<unsigned int>(0x6), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("TXR_BIST_DPTH", TXR_BIST_DPTH, 0, 0x3fffffff));
            myRegs.add(new XDB::RegisterInfo("TXR_BIST_EADR", TXR_BIST_EADR, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("TXR_BIST_EDAT", TXR_BIST_EDAT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("TXR_BIST_EXP", TXR_BIST_EXP, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("TXR_DDR_REF", TXR_DDR_REF, 0, 0x3ff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(TXR_DDR_REF_MAX_CNT_REACHED), static_cast<unsigned int>(TXR_DDR_REF_MAX_CNT_REACHED),
                           "WE", static_cast<unsigned int>(TXR_DDR_REF_REF_MAX_CNT_WE), static_cast<unsigned int>(0xff), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("TXR_DIR_ADR", TXR_DIR_ADR, 0, 0x3fffffff));
            myRegs.add(new XDB::RegisterInfo("TXR_DIR_DAT", TXR_DIR_DAT, 0, 0xffffffff),
                       new XDB::MemHydrant(16384,TXR_DIR_ADR,TXR_DIR_ADR_ADDR));
            myRegs.add(new XDB::RegisterInfo("TXR_ERR", TXR_ERR, 0, 0x10),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(TXR_ERR_PLL_LCK), static_cast<unsigned int>(TXR_ERR_PLL_LCK), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("TXR_PI_FRC", TXR_PI_FRC, 0, 0xdf0007ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(TXR_PI_FRC_FRC_WE), static_cast<unsigned int>(TXR_PI_FRC_FRC),
                           "WE", static_cast<unsigned int>(TXR_PI_FRC_INDX_WE), static_cast<unsigned int>(0xf000000),
                           "WE", static_cast<unsigned int>(TXR_PI_FRC_WDAT_WE), static_cast<unsigned int>(0x3f0),
                           "WE", static_cast<unsigned int>(TXR_PI_FRC_WREN_WE), static_cast<unsigned int>(TXR_PI_FRC_WREN),
                           "WE", static_cast<unsigned int>(TXR_PI_FRC_RDEN_WE), static_cast<unsigned int>(TXR_PI_FRC_RDEN), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("TX_CLK_DIV_OS", TX_CLK_DIV_OS, "0,10,12,22,24,34,36,46,48,58,60,70,72,82", 0x3ff));
            myRegs.add(new XDB::RegisterInfo("TX_CLK_DLY_OS", TX_CLK_DLY_OS, "0,10,12,22,24,34,36,46,48,58,60,70,72,82", 0x7ff));
            myRegs.add(new XDB::RegisterInfo("TX_LATENCY", TX_LATENCY, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("TX_PE_CLK_DLY_ADJ", TX_PE_CLK_DLY_ADJ, "0,10,12,22,24,34,36,46,48,58,60,70,72,82", 0x7ff));
            myRegs.add(new XDB::RegisterInfo("TX_PE_PHASE_ADJ", TX_PE_PHASE_ADJ, "0,10,12,22,24,34,36,46,48,58,60,69,70,72,81,82", 0x1ff));
            myRegs.add(new XDB::RegisterInfo("TX_PORT2PORT_DESKEW", TX_PORT2PORT_DESKEW, "0,10,12,22,24,34,36,46,48,58,60,70,72,82", 0xfff));
            myRegs.add(new XDB::RegisterInfo("TX_T0_OFFSET_PE", TX_T0_OFFSET_PE, "0,10,12,22,24,34,36,46,48,58,60,70,72,82", 0x1fff));
            myRegs.add(new XDB::RegisterInfo("VAR200_CLKDIV", VAR200_CLKDIV, 0, 0xffffffff));
            // Module XPAT_CTL_Pg1_Pg3
            myRegs.add(new XDB::RegisterInfo("DDS_DATA_L", DDS_DATA_L, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("DDS_DATA_U", DDS_DATA_U, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("DDS_INST", DDS_INST, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("PE_REV7_SEL", PE_REV7_SEL, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("XPAT_RST", XPAT_RST, 0, 0x1f),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(XPAT_RST_SODIMM_RST), static_cast<unsigned int>(XPAT_RST_SODIMM_RST),
                           "W", static_cast<unsigned int>(XPAT_RST_DDS_RST), static_cast<unsigned int>(XPAT_RST_DDS_RST),
                           "W", static_cast<unsigned int>(XPAT_RST_FPGA_RST), static_cast<unsigned int>(XPAT_RST_FPGA_RST), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("XPAT_STATUS", XPAT_STATUS, 0, 0x100),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(XPAT_STATUS_PE_BERR), static_cast<unsigned int>(XPAT_STATUS_PE_BERR), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("XPAT_VTP", XPAT_VTP, 0, 0xf),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(XPAT_VTP_SEL_WE), static_cast<unsigned int>(XPAT_VTP_SEL),
                           "WE", static_cast<unsigned int>(XPAT_VTP_SET_WE), static_cast<unsigned int>(XPAT_VTP_SET), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("XPAT_XADC_DRP_ADR", XPAT_XADC_DRP_ADR, 0, 0x7f));
            myRegs.add(new XDB::RegisterInfo("XPAT_XADC_DRP_DAT", XPAT_XADC_DRP_DAT, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("XPAT_XADC_MEAS_CSR", XPAT_XADC_MEAS_CSR, 0, 0x1),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(XPAT_XADC_MEAS_CSR_START), static_cast<unsigned int>(XPAT_XADC_MEAS_CSR_START), static_cast<const char*>(0)));
            // Module MPAT_VEC_LOAD_Pg14
            myRegs.add(new XDB::RegisterInfo("VEC_ADDR", VEC_ADDR, 0, 0x1fffffff));
            myRegs.add(new XDB::RegisterInfo("VLD_CNT_ACT", VLD_CNT_ACT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("VLD_CNT_EXP", VLD_CNT_EXP, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("VLD_CSR", VLD_CSR, 0, 0xff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(VLD_CSR_FLUSH_PIPE_WE), static_cast<unsigned int>(VLD_CSR_FLUSH_PIPE),
                           "W", static_cast<unsigned int>(VLD_CSR_FLUSH_PIPE), static_cast<unsigned int>(VLD_CSR_FLUSH_PIPE),
                           "WE", static_cast<unsigned int>(VLD_CSR_CRC32_CHK_WE), static_cast<unsigned int>(VLD_CSR_CRC32_CHK),
                           "WE", static_cast<unsigned int>(VLD_CSR_SCAN_CFG_BUS_RST_WE), static_cast<unsigned int>(VLD_CSR_SCAN_CFG_BUS_RST),
                           "W", static_cast<unsigned int>(VLD_CSR_SCAN_CFG_BUS_RST), static_cast<unsigned int>(VLD_CSR_SCAN_CFG_BUS_RST),
                           "WE", static_cast<unsigned int>(VLD_CSR_RST_WE), static_cast<unsigned int>(VLD_CSR_RST),
                           "W", static_cast<unsigned int>(VLD_CSR_RST), static_cast<unsigned int>(VLD_CSR_RST), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("VLD_FINAL_CRC32", VLD_FINAL_CRC32, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("VLD_STREAM", VLD_STREAM, 0, 0xffffffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(VLD_STREAM_DAT), static_cast<unsigned int>(VLD_STREAM_DAT), static_cast<const char*>(0)));
            // Module MPAT_PIN_CFG_Pg15
            myRegs.add(new XDB::RegisterInfo("DUT_PIN_MODE", DUT_PIN_MODE, "0-83", 0x1));
            myRegs.add(new XDB::RegisterInfo("IOS_MAP_DAT0", IOS_MAP_DAT0, 0, 0xffffffff),
                       new XDB::MemHydrant(1536,IOS_MAP_P,IOS_MAP_P_PTR));
            myRegs.add(new XDB::RegisterInfo("IOS_MAP_P", IOS_MAP_P, 0, 0x3f7ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(IOS_MAP_P_KAP_IOS_BANK_EN_WE), static_cast<unsigned int>(IOS_MAP_P_KAP_IOS_BANK_EN),
                           "RC", static_cast<unsigned int>(IOS_MAP_P_RDMISS), static_cast<unsigned int>(IOS_MAP_P_RDMISS),
                           "WE", static_cast<unsigned int>(IOS_MAP_P_INC_WE), static_cast<unsigned int>(0x2000),
                           "WE", static_cast<unsigned int>(IOS_MAP_P_PTR_WE), static_cast<unsigned int>(IOS_MAP_P_PTR), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("MPAT_SIGID", MPAT_SIGID, "0-83", 0x7fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(MPAT_SIGID_EN_WE), static_cast<unsigned int>(MPAT_SIGID_EN),
                           "WE", static_cast<unsigned int>(MPAT_SIGID_ID_WE), static_cast<unsigned int>(MPAT_SIGID_ID), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("PIN_STATE", PIN_STATE, "0-8,10,12-20,22,24-32,34,36-44,46,48-56,58,60-70,72-82", 0x3ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(PIN_STATE_XOR_EN_WE), static_cast<unsigned int>(0x1c0),
                           "WE", static_cast<unsigned int>(PIN_STATE_CMP_EN_WE), static_cast<unsigned int>(0x10),
                           "WE", static_cast<unsigned int>(PIN_STATE_DRV_EN_WE), static_cast<unsigned int>(0x4),
                           "WE", static_cast<unsigned int>(PIN_STATE_DRV_DAT_WE), static_cast<unsigned int>(0x1), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SCAN_CFG", SCAN_CFG, "0-83", 0xffffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SCAN_CFG_EN_WE), static_cast<unsigned int>(SCAN_CFG_EN),
                           "WE", static_cast<unsigned int>(SCAN_CFG_DIR_WE), static_cast<unsigned int>(SCAN_CFG_DIR),
                           "WE", static_cast<unsigned int>(SCAN_CFG_SCAN_BUS_WE), static_cast<unsigned int>(SCAN_CFG_SCAN_BUS),
                           "WE", static_cast<unsigned int>(SCAN_CFG_SCAN_ID_WE), static_cast<unsigned int>(SCAN_CFG_SCAN_ID), static_cast<const char*>(0)));
            // Module MPAT_SEQ_CFG_Pg16
            myRegs.add(new XDB::RegisterInfo("AUX_MEM_DAT0", AUX_MEM_DAT0, 0, 0xffffffff),
                       new XDB::MemHydrant(6144,AUX_MEM_P,AUX_MEM_P_PTR));
            myRegs.add(new XDB::RegisterInfo("AUX_MEM_DEBUG", AUX_MEM_DEBUG, 0, 0x3));
            myRegs.add(new XDB::RegisterInfo("AUX_MEM_P", AUX_MEM_P, 0, 0xffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(AUX_MEM_P_INC_WE), static_cast<unsigned int>(AUX_MEM_P_INC),
                           "WE", static_cast<unsigned int>(AUX_MEM_P_PTR_WE), static_cast<unsigned int>(AUX_MEM_P_PTR), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DEBUG_OL_1", DEBUG_OL_1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DEBUG_OL_2", DEBUG_OL_2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DEBUG_OL_3", DEBUG_OL_3, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DEBUG_OL_4", DEBUG_OL_4, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("FCC_CSR", FCC_CSR, 0, 0x5aae),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(FCC_CSR_ST_HALT_FL), static_cast<unsigned int>(FCC_CSR_ST_HALT_FL),
                           "RC", static_cast<unsigned int>(FCC_CSR_ST_HALT), static_cast<unsigned int>(FCC_CSR_ST_HALT),
                           "WE", static_cast<unsigned int>(FCC_CSR_TRIG_WE), static_cast<unsigned int>(0x0),
                           "WE", static_cast<unsigned int>(FCC_CSR_IF_WE), static_cast<unsigned int>(0x70),
                           "WE", static_cast<unsigned int>(FCC_CSR_ST_WE), static_cast<unsigned int>(0x7), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("FCC_IFC", FCC_IFC, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("FCC_SOC", FCC_SOC, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("FCC_TRC", FCC_TRC, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("FCC_TSTCA", FCC_TSTCA, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("FCC_TSTCB", FCC_TSTCB, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("JTC_KAP_SEG_LEN", JTC_KAP_SEG_LEN, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("KAP_END_CNT", KAP_END_CNT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("LAST_IPTR", LAST_IPTR, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("REPDEC_RATE", REPDEC_RATE, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("RPTI_MEM", RPTI_MEM, 0, 0xffffffff),
                       new XDB::MemHydrant(1024,RPTI_MEM_P,RPTI_MEM_P_ADR));
            myRegs.add(new XDB::RegisterInfo("RPTI_MEM_P", RPTI_MEM_P, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("RT_DELAY", RT_DELAY, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("SCAN_IPTR", SCAN_IPTR, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SCAN_ISEG", SCAN_ISEG, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SCAN_SEG_ORDER_LEN", SCAN_SEG_ORDER_LEN, 0, 0x3fffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SCAN_SEG_ORDER_LEN_NCH_WE), static_cast<unsigned int>(0x1fc000),
                           "WE", static_cast<unsigned int>(SCAN_SEG_ORDER_LEN_EN_WE), static_cast<unsigned int>(SCAN_SEG_ORDER_LEN_EN),
                           "WE", static_cast<unsigned int>(SCAN_SEG_ORDER_LEN_LGTH_WE), static_cast<unsigned int>(SCAN_SEG_ORDER_LEN_LGTH), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SCAN_SEG_ORDER_PTR", SCAN_SEG_ORDER_PTR, 0, 0x3fffffff));
            myRegs.add(new XDB::RegisterInfo("SEG_ORDER_LEN", SEG_ORDER_LEN, 0, 0x3fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SEG_ORDER_LEN_EN_WE), static_cast<unsigned int>(SEG_ORDER_LEN_EN),
                           "WE", static_cast<unsigned int>(SEG_ORDER_LEN_LGTH_WE), static_cast<unsigned int>(SEG_ORDER_LEN_LGTH), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SEG_ORDER_PTR", SEG_ORDER_PTR, 0, 0x3fffffff));
            myRegs.add(new XDB::RegisterInfo("SEQ_GOTO_PTR", SEQ_GOTO_PTR, 0, 0xbfffffff),
                       new XDB::MemHydrant(17,SEQ_GOTO_PTR_P,SEQ_GOTO_PTR_P_CNUM));
            myRegs.add(new XDB::RegisterInfo("SEQ_GOTO_PTR_P", SEQ_GOTO_PTR_P, 0, 0x1f));
            myRegs.add(new XDB::RegisterInfo("SEQ_IPTR", SEQ_IPTR, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SEQ_ISEG", SEQ_ISEG, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SEQ_STAT_FLG", SEQ_STAT_FLG, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SEQ_STAT_FLG_CLR", SEQ_STAT_FLG_CLR, 0, 0xff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(SEQ_STAT_FLG_CLR_VAL), static_cast<unsigned int>(SEQ_STAT_FLG_CLR_VAL), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SEQ_STAT_FLG_SET", SEQ_STAT_FLG_SET, 0, 0xff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(SEQ_STAT_FLG_SET_VAL), static_cast<unsigned int>(SEQ_STAT_FLG_SET_VAL), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("TRIG_FLG_EN", TRIG_FLG_EN, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("TRIG_FLG_GEN", TRIG_FLG_GEN, 0, 0xff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(TRIG_FLG_GEN_VAL), static_cast<unsigned int>(TRIG_FLG_GEN_VAL), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("VGEN_CACHE_STAT", VGEN_CACHE_STAT, 0, 0x0),
                       new XDB::MemHydrant(3,VGEN_CACHE_STAT_P,VGEN_CACHE_STAT_P_CNUM));
            myRegs.add(new XDB::RegisterInfo("VGEN_CACHE_STAT_P", VGEN_CACHE_STAT_P, 0, 0x3));
            myRegs.add(new XDB::RegisterInfo("VGEN_CSR", VGEN_CSR, 0, 0xffffffec),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(VGEN_CSR_ADR_ERR), static_cast<unsigned int>(VGEN_CSR_ADR_ERR),
                           "RC", static_cast<unsigned int>(VGEN_CSR_CACHE_ERR), static_cast<unsigned int>(VGEN_CSR_CACHE_ERR),
                           "RC", static_cast<unsigned int>(VGEN_CSR_FRM_ERR), static_cast<unsigned int>(VGEN_CSR_FRM_ERR),
                           "RC", static_cast<unsigned int>(VGEN_CSR_MTCH_ERR), static_cast<unsigned int>(VGEN_CSR_MTCH_ERR),
                           "WE", static_cast<unsigned int>(VGEN_CSR_AUX_MEM_LB_WE), static_cast<unsigned int>(VGEN_CSR_AUX_MEM_LB),
                           "WE", static_cast<unsigned int>(VGEN_CSR_AUX_MEM_LEN_WE), static_cast<unsigned int>(VGEN_CSR_AUX_MEM_LEN),
                           "RC", static_cast<unsigned int>(VGEN_CSR_CACHE_ERR_MIR), static_cast<unsigned int>(VGEN_CSR_CACHE_ERR_MIR),
                           "WE", static_cast<unsigned int>(VGEN_CSR_AUX_MEM_WE), static_cast<unsigned int>(VGEN_CSR_AUX_MEM),
                           "W", static_cast<unsigned int>(VGEN_CSR_CPU_START), static_cast<unsigned int>(VGEN_CSR_CPU_START),
                           "W", static_cast<unsigned int>(VGEN_CSR_CPU_HALT), static_cast<unsigned int>(VGEN_CSR_CPU_HALT),
                           "W", static_cast<unsigned int>(VGEN_CSR_CLR_PAT), static_cast<unsigned int>(VGEN_CSR_CLR_PAT),
                           "WE", static_cast<unsigned int>(VGEN_CSR_EN_KAP_WE), static_cast<unsigned int>(VGEN_CSR_EN_KAP),
                           "WE", static_cast<unsigned int>(VGEN_CSR_MODE_WE), static_cast<unsigned int>(0x1f),
                           "RC", static_cast<unsigned int>(VGEN_CSR_KAP), static_cast<unsigned int>(VGEN_CSR_KAP), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("VGEN_FRAME", VGEN_FRAME, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("VGEN_STAT", VGEN_STAT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("VMC_DBG_IPTR_CRC", VMC_DBG_IPTR_CRC, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("VMC_GSF_CSR", VMC_GSF_CSR, 0, 0x101ff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(VMC_GSF_CSR_PING), static_cast<unsigned int>(VMC_GSF_CSR_PING),
                           "WE", static_cast<unsigned int>(VMC_GSF_CSR_LPBK_WE), static_cast<unsigned int>(VMC_GSF_CSR_LPBK),
                           "WE", static_cast<unsigned int>(VMC_GSF_CSR_DLY_WE), static_cast<unsigned int>(VMC_GSF_CSR_DLY), static_cast<const char*>(0)));
            // Module MPAT_CAPTURE_CFG_Pg17
            myRegs.add(new XDB::RegisterInfo("CGEN_ARM_ADR", CGEN_ARM_ADR, 0, 0x3fffffff));
            myRegs.add(new XDB::RegisterInfo("CGEN_CSR", CGEN_CSR, 0, 0xdf000),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(CGEN_CSR_SNG_STP), static_cast<unsigned int>(CGEN_CSR_SNG_STP),
                           "W", static_cast<unsigned int>(CGEN_CSR_DBG_EN), static_cast<unsigned int>(CGEN_CSR_DBG_EN),
                           "W", static_cast<unsigned int>(CGEN_CSR_SOFT_RST), static_cast<unsigned int>(CGEN_CSR_SOFT_RST),
                           "W", static_cast<unsigned int>(CGEN_CSR_HARD_RST), static_cast<unsigned int>(CGEN_CSR_HARD_RST),
                           "WE", static_cast<unsigned int>(CGEN_CSR_TCI_MD_WE), static_cast<unsigned int>(0x1000), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("CGEN_CYC_CNT", CGEN_CYC_CNT, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CGEN_DATA_LEN", CGEN_DATA_LEN, 0, 0x1fffffff));
            myRegs.add(new XDB::RegisterInfo("CGEN_FAIL_LEN", CGEN_FAIL_LEN, 0, 0x1fffffff));
            myRegs.add(new XDB::RegisterInfo("CGEN_INPUT_FILT_CSR", CGEN_INPUT_FILT_CSR, 0, 0x8ff7),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(CGEN_INPUT_FILT_CSR_QUAL_WE), static_cast<unsigned int>(0x0),
                           "WE", static_cast<unsigned int>(CGEN_INPUT_FILT_CSR_ARM_TRIG_WE), static_cast<unsigned int>(0x7f), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("CGEN_MSK", CGEN_MSK, "0-83", 0xf));
            myRegs.add(new XDB::RegisterInfo("CGEN_TRIG_CNT", CGEN_TRIG_CNT, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CSC_DATA", CSC_DATA, 0, 0x3fffffff));
            myRegs.add(new XDB::RegisterInfo("CSC_FAIL", CSC_FAIL, 0, 0x3fffffff));
            myRegs.add(new XDB::RegisterInfo("DLY_CNT_CSR", DLY_CNT_CSR, "0-83", 0x80000001),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(DLY_CNT_CSR_SCLK_DET), static_cast<unsigned int>(DLY_CNT_CSR_SCLK_DET), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DLY_CNT_CTL", DLY_CNT_CTL, 0, 0xfffff));
            myRegs.add(new XDB::RegisterInfo("GFC_FAIL_CNT", GFC_FAIL_CNT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("MATCH_FND_CSR", MATCH_FND_CSR, 0, 0xf),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(MATCH_FND_CSR_CLR_MATCH_ENG), static_cast<unsigned int>(MATCH_FND_CSR_CLR_MATCH_ENG),
                           "W", static_cast<unsigned int>(MATCH_FND_CSR_CLR_MATCH_RAM), static_cast<unsigned int>(MATCH_FND_CSR_CLR_MATCH_RAM),
                           "WE", static_cast<unsigned int>(MATCH_FND_CSR_TX_COR_BYPASS_WE), static_cast<unsigned int>(MATCH_FND_CSR_TX_COR_BYPASS), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("MATCH_FND_DAT", MATCH_FND_DAT, 0, 0x0),
                       new XDB::MemHydrant(64,MATCH_FND_P,MATCH_FND_P_ADR));
            myRegs.add(new XDB::RegisterInfo("MATCH_FND_P", MATCH_FND_P, 0, 0x73f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(MATCH_FND_P_INC_WE), static_cast<unsigned int>(0x200),
                           "WE", static_cast<unsigned int>(MATCH_FND_P_ADR_WE), static_cast<unsigned int>(MATCH_FND_P_ADR), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("MPAT_SERDES_CSR", MPAT_SERDES_CSR, 0, 0x180003),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(MPAT_SERDES_CSR_HARD_ERR), static_cast<unsigned int>(MPAT_SERDES_CSR_HARD_ERR),
                           "RC", static_cast<unsigned int>(MPAT_SERDES_CSR_SOFT_ERR), static_cast<unsigned int>(MPAT_SERDES_CSR_SOFT_ERR),
                           "WE", static_cast<unsigned int>(MPAT_SERDES_CSR_BIST_WE), static_cast<unsigned int>(0x1), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("MPAT_SERDES_DAT", MPAT_SERDES_DAT, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("MPAT_SERDES_DRP", MPAT_SERDES_DRP, 0, 0x7fffffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(MPAT_SERDES_DRP_WR_REQ), static_cast<unsigned int>(MPAT_SERDES_DRP_WR_REQ),
                           "W", static_cast<unsigned int>(MPAT_SERDES_DRP_RD_REQ), static_cast<unsigned int>(MPAT_SERDES_DRP_RD_REQ), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("MPAT_SNOOP", MPAT_SNOOP, 0, 0x38ffffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(MPAT_SNOOP_LEARN), static_cast<unsigned int>(MPAT_SNOOP_LEARN), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("PFC_FAIL", PFC_FAIL, "0,32..83", 0x0));
            myRegs.add(new XDB::RegisterInfo("PFC_FAIL_CNT", PFC_FAIL_CNT, "0-83", 0x0));
            // Module XPAT_CAPTURE_CFG_Pg7
            myRegs.add(new XDB::RegisterInfo("CLC_CSR", CLC_CSR, 0, 0x8303),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(CLC_CSR_CLC_RST), static_cast<unsigned int>(CLC_CSR_CLC_RST),
                           "W", static_cast<unsigned int>(CLC_CSR_FLUSH_NOW), static_cast<unsigned int>(CLC_CSR_FLUSH_NOW),
                           "W", static_cast<unsigned int>(CLC_CSR_FETCH_NOW), static_cast<unsigned int>(CLC_CSR_FETCH_NOW),
                           "WE", static_cast<unsigned int>(CLC_CSR_HS_RC_WE), static_cast<unsigned int>(CLC_CSR_HS_RC), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("CLC_DAT_0", CLC_DAT_0, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("CLC_DAT_1", CLC_DAT_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CLC_PTR", CLC_PTR, 0, 0x3fffffff));
            myRegs.add(new XDB::RegisterInfo("CM_BIST_BITMASKHI", CM_BIST_BITMASKHI, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CM_BIST_BITMASKLO", CM_BIST_BITMASKLO, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CM_BIST_CSR", CM_BIST_CSR, 0, 0xef),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(CM_BIST_CSR_DAT_SEL_HI_WE), static_cast<unsigned int>(CM_BIST_CSR_DAT_SEL_HI),
                           "WE", static_cast<unsigned int>(CM_BIST_CSR_DAT_SEL_WE), static_cast<unsigned int>(0x6), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("CM_BIST_DPTH", CM_BIST_DPTH, 0, 0x3fffffff));
            myRegs.add(new XDB::RegisterInfo("CM_BIST_EADR", CM_BIST_EADR, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("CM_BIST_EDAT", CM_BIST_EDAT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("CM_BIST_EXP", CM_BIST_EXP, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("CM_ERR", CM_ERR, 0, 0x10),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(CM_ERR_PLL_LCK), static_cast<unsigned int>(CM_ERR_PLL_LCK), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("CM_PI_FRC", CM_PI_FRC, 0, 0xdf0007ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(CM_PI_FRC_FRC_WE), static_cast<unsigned int>(CM_PI_FRC_FRC),
                           "WE", static_cast<unsigned int>(CM_PI_FRC_INDX_WE), static_cast<unsigned int>(0xf000000),
                           "WE", static_cast<unsigned int>(CM_PI_FRC_WDAT_WE), static_cast<unsigned int>(0x3f0),
                           "WE", static_cast<unsigned int>(CM_PI_FRC_WREN_WE), static_cast<unsigned int>(CM_PI_FRC_WREN),
                           "WE", static_cast<unsigned int>(CM_PI_FRC_RDEN_WE), static_cast<unsigned int>(CM_PI_FRC_RDEN), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("CSC_CSR", CSC_CSR, 0, 0x8200),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(CSC_CSR_CSC_RST), static_cast<unsigned int>(CSC_CSR_CSC_RST),
                           "W", static_cast<unsigned int>(CSC_CSR_FLUSH_NOW), static_cast<unsigned int>(CSC_CSR_FLUSH_NOW), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("CSC_DATA_PTR", CSC_DATA_PTR, 0, 0x1fffffff));
            myRegs.add(new XDB::RegisterInfo("CSC_FAIL_PTR", CSC_FAIL_PTR, 0, 0x1fffffff));
            myRegs.add(new XDB::RegisterInfo("DCM_MAP", DCM_MAP, 0, 0x17f),
                       new XDB::MemHydrant(128,DCM_MAP_P,DCM_MAP_P_BITN));
            myRegs.add(new XDB::RegisterInfo("DCM_MAP_P", DCM_MAP_P, 0, 0x7f17f),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DCM_MAP_P_CLR_MAP), static_cast<unsigned int>(DCM_MAP_P_CLR_MAP),
                           "WE", static_cast<unsigned int>(DCM_MAP_P_VEC_DATA_MD_WE), static_cast<unsigned int>(DCM_MAP_P_VEC_DATA_MD),
                           "WE", static_cast<unsigned int>(DCM_MAP_P_WORDN_WE), static_cast<unsigned int>(DCM_MAP_P_WORDN),
                           "WE", static_cast<unsigned int>(DCM_MAP_P_BITN_WE), static_cast<unsigned int>(DCM_MAP_P_BITN), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("XPAT_SERDES_CSR", XPAT_SERDES_CSR, 0, 0x180003),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(XPAT_SERDES_CSR_HARD_ERR), static_cast<unsigned int>(XPAT_SERDES_CSR_HARD_ERR),
                           "RC", static_cast<unsigned int>(XPAT_SERDES_CSR_SOFT_ERR), static_cast<unsigned int>(XPAT_SERDES_CSR_SOFT_ERR),
                           "WE", static_cast<unsigned int>(XPAT_SERDES_CSR_BIST_WE), static_cast<unsigned int>(0x1), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("XPAT_SERDES_DAT", XPAT_SERDES_DAT, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("XPAT_SERDES_DRP", XPAT_SERDES_DRP, 0, 0x7fffffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(XPAT_SERDES_DRP_WR_REQ), static_cast<unsigned int>(XPAT_SERDES_DRP_WR_REQ),
                           "W", static_cast<unsigned int>(XPAT_SERDES_DRP_RD_REQ), static_cast<unsigned int>(XPAT_SERDES_DRP_RD_REQ), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("XPAT_SNOOP_DC", XPAT_SNOOP_DC, 0, 0x38ffffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(XPAT_SNOOP_DC_LEARN), static_cast<unsigned int>(XPAT_SNOOP_DC_LEARN), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("XPAT_SNOOP_DDRDC", XPAT_SNOOP_DDRDC, 0, 0x38ffffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(XPAT_SNOOP_DDRDC_LEARN), static_cast<unsigned int>(XPAT_SNOOP_DDRDC_LEARN), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("XPAT_SNOOP_DDRFC", XPAT_SNOOP_DDRFC, 0, 0x38ffffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(XPAT_SNOOP_DDRFC_LEARN), static_cast<unsigned int>(XPAT_SNOOP_DDRFC_LEARN), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("XPAT_SNOOP_FC", XPAT_SNOOP_FC, 0, 0x38ffffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(XPAT_SNOOP_FC_LEARN), static_cast<unsigned int>(XPAT_SNOOP_FC_LEARN), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("XPAT_SNOOP_SER", XPAT_SNOOP_SER, 0, 0x38ffffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(XPAT_SNOOP_SER_LEARN), static_cast<unsigned int>(XPAT_SNOOP_SER_LEARN), static_cast<const char*>(0)));
            // Module XPAT_PE_CEN_Pg8
            myRegs.add(new XDB::RegisterInfo("PE_CEN_BGTC_ADJ", PE_CEN_BGTC_ADJ, "0,12..83", 0x8100ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(PE_CEN_BGTC_ADJ_UNUSED_WE), static_cast<unsigned int>(PE_CEN_BGTC_ADJ_UNUSED),
                           "WE", static_cast<unsigned int>(PE_CEN_BGTC_ADJ_BG_TC_ADJ_WE), static_cast<unsigned int>(PE_CEN_BGTC_ADJ_BG_TC_ADJ), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("PE_CEN_CHIP_ID", PE_CEN_CHIP_ID, "0,12..83", 0x0));
            myRegs.add(new XDB::RegisterInfo("PE_CEN_EXT_ALARM", PE_CEN_EXT_ALARM, "0,12..83", 0x0));
            myRegs.add(new XDB::RegisterInfo("PE_CEN_FN_DLY_DAC_CTL", PE_CEN_FN_DLY_DAC_CTL, "0,12..83", 0x88618fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(PE_CEN_FN_DLY_DAC_CTL_DLY_DAC_ON_WE), static_cast<unsigned int>(PE_CEN_FN_DLY_DAC_CTL_DLY_DAC_ON),
                           "WE", static_cast<unsigned int>(PE_CEN_FN_DLY_DAC_CTL_SEL_T_MAX_WE), static_cast<unsigned int>(PE_CEN_FN_DLY_DAC_CTL_SEL_T_MAX),
                           "WE", static_cast<unsigned int>(PE_CEN_FN_DLY_DAC_CTL_T_MAX_DAC_WE), static_cast<unsigned int>(PE_CEN_FN_DLY_DAC_CTL_T_MAX_DAC),
                           "WE", static_cast<unsigned int>(PE_CEN_FN_DLY_DAC_CTL_SEL_T_MIN_WE), static_cast<unsigned int>(PE_CEN_FN_DLY_DAC_CTL_SEL_T_MIN),
                           "WE", static_cast<unsigned int>(PE_CEN_FN_DLY_DAC_CTL_T_MIN_DAC_WE), static_cast<unsigned int>(PE_CEN_FN_DLY_DAC_CTL_T_MIN_DAC), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("PE_CEN_INT_ALARM", PE_CEN_INT_ALARM, "0,12..83", 0x0));
            myRegs.add(new XDB::RegisterInfo("PE_CEN_MON_CTL", PE_CEN_MON_CTL, "0,12..83", 0xe3e3ffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(PE_CEN_MON_CTL_AUX_MON_BP_WE), static_cast<unsigned int>(PE_CEN_MON_CTL_AUX_MON_BP),
                           "WE", static_cast<unsigned int>(PE_CEN_MON_CTL_AUX_MON_ON_WE), static_cast<unsigned int>(PE_CEN_MON_CTL_AUX_MON_ON),
                           "WE", static_cast<unsigned int>(PE_CEN_MON_CTL_CON_INT_EF_EF_WE), static_cast<unsigned int>(PE_CEN_MON_CTL_CON_INT_EF_EF),
                           "WE", static_cast<unsigned int>(PE_CEN_MON_CTL_SEL_AUX_MON_WE), static_cast<unsigned int>(PE_CEN_MON_CTL_SEL_AUX_MON),
                           "WE", static_cast<unsigned int>(PE_CEN_MON_CTL_AUX_MON_OE_WE), static_cast<unsigned int>(PE_CEN_MON_CTL_AUX_MON_OE),
                           "WE", static_cast<unsigned int>(PE_CEN_MON_CTL_MON_BP_WE), static_cast<unsigned int>(PE_CEN_MON_CTL_MON_BP),
                           "WE", static_cast<unsigned int>(PE_CEN_MON_CTL_MON_ON_WE), static_cast<unsigned int>(PE_CEN_MON_CTL_MON_ON),
                           "WE", static_cast<unsigned int>(PE_CEN_MON_CTL_CON_INT_ES_ES_WE), static_cast<unsigned int>(PE_CEN_MON_CTL_CON_INT_ES_ES),
                           "WE", static_cast<unsigned int>(PE_CEN_MON_CTL_SEL_MON_WE), static_cast<unsigned int>(PE_CEN_MON_CTL_SEL_MON),
                           "WE", static_cast<unsigned int>(PE_CEN_MON_CTL_MON_OE_WE), static_cast<unsigned int>(PE_CEN_MON_CTL_MON_OE), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("PE_CEN_PLL_CTL", PE_CEN_PLL_CTL, "0,12..83", 0x30003000),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(PE_CEN_PLL_CTL_UNUSED2_WE), static_cast<unsigned int>(PE_CEN_PLL_CTL_UNUSED2),
                           "WE", static_cast<unsigned int>(PE_CEN_PLL_CTL_UNUSED1_WE), static_cast<unsigned int>(PE_CEN_PLL_CTL_UNUSED1), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("PE_CEN_PWR_CTL", PE_CEN_PWR_CTL, "0,12..83", 0x16b316b3),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(PE_CEN_PWR_CTL_R_CK_TERM_WE), static_cast<unsigned int>(PE_CEN_PWR_CTL_R_CK_TERM),
                           "WE", static_cast<unsigned int>(PE_CEN_PWR_CTL_IO_ON_WE), static_cast<unsigned int>(PE_CEN_PWR_CTL_IO_ON),
                           "WE", static_cast<unsigned int>(PE_CEN_PWR_CTL_ALT_T_CK_TERM_WE), static_cast<unsigned int>(PE_CEN_PWR_CTL_ALT_T_CK_TERM),
                           "WE", static_cast<unsigned int>(PE_CEN_PWR_CTL_CEN_BIAS_ON_WE), static_cast<unsigned int>(PE_CEN_PWR_CTL_CEN_BIAS_ON),
                           "WE", static_cast<unsigned int>(PE_CEN_PWR_CTL_PLL_T_MAX_ON_WE), static_cast<unsigned int>(PE_CEN_PWR_CTL_PLL_T_MAX_ON),
                           "WE", static_cast<unsigned int>(PE_CEN_PWR_CTL_PLL_T_MIN_ON_WE), static_cast<unsigned int>(PE_CEN_PWR_CTL_PLL_T_MIN_ON),
                           "WE", static_cast<unsigned int>(PE_CEN_PWR_CTL_T_CK_TERM_WE), static_cast<unsigned int>(PE_CEN_PWR_CTL_T_CK_TERM),
                           "WE", static_cast<unsigned int>(PE_CEN_PWR_CTL_AL_PU_WE), static_cast<unsigned int>(PE_CEN_PWR_CTL_AL_PU), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("PE_CEN_PWR_DN1", PE_CEN_PWR_DN1, "0,12..83", 0x4967fb6f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(PE_CEN_PWR_DN1_UNUSED4_WE), static_cast<unsigned int>(PE_CEN_PWR_DN1_UNUSED4),
                           "WE", static_cast<unsigned int>(PE_CEN_PWR_DN1_SEL_OT_TH_WE), static_cast<unsigned int>(PE_CEN_PWR_DN1_SEL_OT_TH),
                           "WE", static_cast<unsigned int>(PE_CEN_PWR_DN1_UNUSED3_WE), static_cast<unsigned int>(PE_CEN_PWR_DN1_UNUSED3),
                           "WE", static_cast<unsigned int>(PE_CEN_PWR_DN1_SP_CEN_RST_WE), static_cast<unsigned int>(PE_CEN_PWR_DN1_SP_CEN_RST),
                           "WE", static_cast<unsigned int>(PE_CEN_PWR_DN1_CEN_TJ_ON_WE), static_cast<unsigned int>(PE_CEN_PWR_DN1_CEN_TJ_ON),
                           "WE", static_cast<unsigned int>(PE_CEN_PWR_DN1_UNUSED2_WE), static_cast<unsigned int>(PE_CEN_PWR_DN1_UNUSED2),
                           "WE", static_cast<unsigned int>(PE_CEN_PWR_DN1_V_REF_ON_WE), static_cast<unsigned int>(PE_CEN_PWR_DN1_V_REF_ON),
                           "WE", static_cast<unsigned int>(PE_CEN_PWR_DN1_UNUSED1_WE), static_cast<unsigned int>(PE_CEN_PWR_DN1_UNUSED1),
                           "W", static_cast<unsigned int>(PE_CEN_PWR_DN1_SP_CEN_RST), static_cast<unsigned int>(PE_CEN_PWR_DN1_SP_CEN_RST), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("PE_CEN_PWR_DN2", PE_CEN_PWR_DN2, "0,12..83", 0xff00ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(PE_CEN_PWR_DN2_ALT_T_CK_ON_WE), static_cast<unsigned int>(PE_CEN_PWR_DN2_ALT_T_CK_ON),
                           "WE", static_cast<unsigned int>(PE_CEN_PWR_DN2_UNUSED2_WE), static_cast<unsigned int>(PE_CEN_PWR_DN2_UNUSED2),
                           "WE", static_cast<unsigned int>(PE_CEN_PWR_DN2_ASYNC_EN_ON_WE), static_cast<unsigned int>(PE_CEN_PWR_DN2_ASYNC_EN_ON),
                           "WE", static_cast<unsigned int>(PE_CEN_PWR_DN2_UNUSED1_WE), static_cast<unsigned int>(PE_CEN_PWR_DN2_UNUSED1),
                           "WE", static_cast<unsigned int>(PE_CEN_PWR_DN2_SYNC_EN_ON_WE), static_cast<unsigned int>(PE_CEN_PWR_DN2_SYNC_EN_ON),
                           "WE", static_cast<unsigned int>(PE_CEN_PWR_DN2_R_CK_ON_WE), static_cast<unsigned int>(PE_CEN_PWR_DN2_R_CK_ON),
                           "WE", static_cast<unsigned int>(PE_CEN_PWR_DN2_T_CK_ON_WE), static_cast<unsigned int>(PE_CEN_PWR_DN2_T_CK_ON),
                           "WE", static_cast<unsigned int>(PE_CEN_PWR_DN2_T_REF_ON_WE), static_cast<unsigned int>(PE_CEN_PWR_DN2_T_REF_ON), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("PE_CEN_RES", PE_CEN_RES, "0,12..83", 0x0));
            // Module XPAT_PE_CH_Pg9
            myRegs.add(new XDB::RegisterInfo("LVL_SWINGXCMM", LVL_SWINGXCMM, "0-83", 0x3ffff));
            myRegs.add(new XDB::RegisterInfo("LVL_SWINGXCMM_P", LVL_SWINGXCMM_P, 0, 0xfff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(LVL_SWINGXCMM_P_DRH_INDEX_WE), static_cast<unsigned int>(LVL_SWINGXCMM_P_DRH_INDEX),
                           "WE", static_cast<unsigned int>(LVL_SWINGXCMM_P_DRL_INDEX_WE), static_cast<unsigned int>(LVL_SWINGXCMM_P_DRL_INDEX), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("PE_CH_ANALOG_CTL", PE_CH_ANALOG_CTL, "0-83", 0xa090aff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(PE_CH_ANALOG_CTL_SEL_S_GND_WE), static_cast<unsigned int>(PE_CH_ANALOG_CTL_SEL_S_GND),
                           "WE", static_cast<unsigned int>(PE_CH_ANALOG_CTL_SEL_F_GND_WE), static_cast<unsigned int>(PE_CH_ANALOG_CTL_SEL_F_GND),
                           "WE", static_cast<unsigned int>(PE_CH_ANALOG_CTL_R_OUT_ADJ_WE), static_cast<unsigned int>(PE_CH_ANALOG_CTL_R_OUT_ADJ),
                           "WE", static_cast<unsigned int>(PE_CH_ANALOG_CTL_SEL_MI_0_4_WE), static_cast<unsigned int>(PE_CH_ANALOG_CTL_SEL_MI_0_4), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("PE_CH_ANALOG_CTL_REV7", PE_CH_ANALOG_CTL_REV7, "0-83", 0xe0902ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(PE_CH_ANALOG_CTL_REV7_IM_WE), static_cast<unsigned int>(PE_CH_ANALOG_CTL_REV7_IM),
                           "WE", static_cast<unsigned int>(PE_CH_ANALOG_CTL_REV7_SEL_S_GND_WE), static_cast<unsigned int>(PE_CH_ANALOG_CTL_REV7_SEL_S_GND),
                           "WE", static_cast<unsigned int>(PE_CH_ANALOG_CTL_REV7_SEL_F_GND_WE), static_cast<unsigned int>(PE_CH_ANALOG_CTL_REV7_SEL_F_GND),
                           "WE", static_cast<unsigned int>(PE_CH_ANALOG_CTL_REV7_R_OUT_ADJ_WE), static_cast<unsigned int>(PE_CH_ANALOG_CTL_REV7_R_OUT_ADJ),
                           "WE", static_cast<unsigned int>(PE_CH_ANALOG_CTL_REV7_SEL_MI_0_4_WE), static_cast<unsigned int>(PE_CH_ANALOG_CTL_REV7_SEL_MI_0_4), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("PE_CH_CMP_DLY", PE_CH_CMP_DLY, "0-83", 0x4017dff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(PE_CH_CMP_DLY_CA_FEA_WE), static_cast<unsigned int>(PE_CH_CMP_DLY_CA_FEA),
                           "WE", static_cast<unsigned int>(PE_CH_CMP_DLY_CA_FD_WE), static_cast<unsigned int>(PE_CH_CMP_DLY_CA_FD), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("PE_CH_CMP_PATH_CTL", PE_CH_CMP_PATH_CTL, "0-83", 0x7eff7eff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(PE_CH_CMP_PATH_CTL_SEL_DIAG_CK_WE), static_cast<unsigned int>(PE_CH_CMP_PATH_CTL_SEL_DIAG_CK),
                           "WE", static_cast<unsigned int>(PE_CH_CMP_PATH_CTL_COMP_CK_POLARITY_WE), static_cast<unsigned int>(PE_CH_CMP_PATH_CTL_COMP_CK_POLARITY),
                           "WE", static_cast<unsigned int>(PE_CH_CMP_PATH_CTL_TOGGLE_MODE_WE), static_cast<unsigned int>(PE_CH_CMP_PATH_CTL_TOGGLE_MODE),
                           "WE", static_cast<unsigned int>(PE_CH_CMP_PATH_CTL_SEL_COMP_A_OUT_WE), static_cast<unsigned int>(PE_CH_CMP_PATH_CTL_SEL_COMP_A_OUT),
                           "WE", static_cast<unsigned int>(PE_CH_CMP_PATH_CTL_SEL_SYNCH_CA_OUT_WE), static_cast<unsigned int>(PE_CH_CMP_PATH_CTL_SEL_SYNCH_CA_OUT),
                           "WE", static_cast<unsigned int>(PE_CH_CMP_PATH_CTL_SEL_ALT_CA_WE), static_cast<unsigned int>(PE_CH_CMP_PATH_CTL_SEL_ALT_CA),
                           "WE", static_cast<unsigned int>(PE_CH_CMP_PATH_CTL_SEL_FEA_CA_WE), static_cast<unsigned int>(PE_CH_CMP_PATH_CTL_SEL_FEA_CA),
                           "WE", static_cast<unsigned int>(PE_CH_CMP_PATH_CTL_SEL_CA_DIG_DIAG_WE), static_cast<unsigned int>(PE_CH_CMP_PATH_CTL_SEL_CA_DIG_DIAG),
                           "WE", static_cast<unsigned int>(PE_CH_CMP_PATH_CTL_SEL_CA_DIAG_WE), static_cast<unsigned int>(PE_CH_CMP_PATH_CTL_SEL_CA_DIAG),
                           "WE", static_cast<unsigned int>(PE_CH_CMP_PATH_CTL_SEL_PE_DIAG_WE), static_cast<unsigned int>(PE_CH_CMP_PATH_CTL_SEL_PE_DIAG),
                           "WE", static_cast<unsigned int>(PE_CH_CMP_PATH_CTL_SEL_CA_SRC_WE), static_cast<unsigned int>(PE_CH_CMP_PATH_CTL_SEL_CA_SRC),
                           "WE", static_cast<unsigned int>(PE_CH_CMP_PATH_CTL_SEL_RT_CA_SRC_WE), static_cast<unsigned int>(PE_CH_CMP_PATH_CTL_SEL_RT_CA_SRC),
                           "WE", static_cast<unsigned int>(PE_CH_CMP_PATH_CTL_SEL_CA_WE), static_cast<unsigned int>(PE_CH_CMP_PATH_CTL_SEL_CA),
                           "WE", static_cast<unsigned int>(PE_CH_CMP_PATH_CTL_SP_CA_WE), static_cast<unsigned int>(PE_CH_CMP_PATH_CTL_SP_CA), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("PE_CH_DA_DLY", PE_CH_DA_DLY, "0-83", 0x4017dff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(PE_CH_DA_DLY_D_FEA_WE), static_cast<unsigned int>(PE_CH_DA_DLY_D_FEA),
                           "WE", static_cast<unsigned int>(PE_CH_DA_DLY_D_FD_WE), static_cast<unsigned int>(PE_CH_DA_DLY_D_FD), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("PE_CH_DA_PATH_CTL", PE_CH_DA_PATH_CTL, "0-83", 0xfddfffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(PE_CH_DA_PATH_CTL_1_2_POL_WE), static_cast<unsigned int>(PE_CH_DA_PATH_CTL_1_2_POL),
                           "WE", static_cast<unsigned int>(PE_CH_DA_PATH_CTL_HIZ_MD_WE), static_cast<unsigned int>(PE_CH_DA_PATH_CTL_HIZ_MD),
                           "WE", static_cast<unsigned int>(PE_CH_DA_PATH_CTL_HOLD_DATA_WE), static_cast<unsigned int>(PE_CH_DA_PATH_CTL_HOLD_DATA),
                           "WE", static_cast<unsigned int>(PE_CH_DA_PATH_CTL_HOLD_EN_WE), static_cast<unsigned int>(PE_CH_DA_PATH_CTL_HOLD_EN),
                           "WE", static_cast<unsigned int>(PE_CH_DA_PATH_CTL_SEL_FEA_DA_WE), static_cast<unsigned int>(PE_CH_DA_PATH_CTL_SEL_FEA_DA),
                           "WE", static_cast<unsigned int>(PE_CH_DA_PATH_CTL_SEL_FD_DA_WE), static_cast<unsigned int>(PE_CH_DA_PATH_CTL_SEL_FD_DA),
                           "WE", static_cast<unsigned int>(PE_CH_DA_PATH_CTL_SEL_SYNC_D_SRC_WE), static_cast<unsigned int>(PE_CH_DA_PATH_CTL_SEL_SYNC_D_SRC),
                           "WE", static_cast<unsigned int>(PE_CH_DA_PATH_CTL_SEL_PAT_FB_WE), static_cast<unsigned int>(PE_CH_DA_PATH_CTL_SEL_PAT_FB),
                           "WE", static_cast<unsigned int>(PE_CH_DA_PATH_CTL_SEL_PE_BP_FB_WE), static_cast<unsigned int>(PE_CH_DA_PATH_CTL_SEL_PE_BP_FB),
                           "WE", static_cast<unsigned int>(PE_CH_DA_PATH_CTL_SEL_ASYNC_DA_WE), static_cast<unsigned int>(PE_CH_DA_PATH_CTL_SEL_ASYNC_DA),
                           "WE", static_cast<unsigned int>(PE_CH_DA_PATH_CTL_SEL_T_CK_WE), static_cast<unsigned int>(PE_CH_DA_PATH_CTL_SEL_T_CK),
                           "WE", static_cast<unsigned int>(PE_CH_DA_PATH_CTL_SEL_PAT_DA_WE), static_cast<unsigned int>(PE_CH_DA_PATH_CTL_SEL_PAT_DA),
                           "WE", static_cast<unsigned int>(PE_CH_DA_PATH_CTL_SEL_DIAG_D_WE), static_cast<unsigned int>(PE_CH_DA_PATH_CTL_SEL_DIAG_D),
                           "WE", static_cast<unsigned int>(PE_CH_DA_PATH_CTL_SP_D_WE), static_cast<unsigned int>(PE_CH_DA_PATH_CTL_SP_D), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("PE_CH_DIAG", PE_CH_DIAG, "0-83", 0xe001e01f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(PE_CH_DIAG_CON_PMU_INT_ES_WE), static_cast<unsigned int>(PE_CH_DIAG_CON_PMU_INT_ES),
                           "WE", static_cast<unsigned int>(PE_CH_DIAG_CON_PMU_INT_EF_WE), static_cast<unsigned int>(PE_CH_DIAG_CON_PMU_INT_EF),
                           "WE", static_cast<unsigned int>(PE_CH_DIAG_I_CL_FILTER_WE), static_cast<unsigned int>(PE_CH_DIAG_I_CL_FILTER),
                           "WE", static_cast<unsigned int>(PE_CH_DIAG_SEL_AD_WE), static_cast<unsigned int>(PE_CH_DIAG_SEL_AD), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("PE_CH_EN_DLY", PE_CH_EN_DLY, "0-83", 0x4017dff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(PE_CH_EN_DLY_EN_FEA_WE), static_cast<unsigned int>(PE_CH_EN_DLY_EN_FEA),
                           "WE", static_cast<unsigned int>(PE_CH_EN_DLY_EN_FD_WE), static_cast<unsigned int>(PE_CH_EN_DLY_EN_FD), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("PE_CH_EN_PATH_CTL", PE_CH_EN_PATH_CTL, "0-83", 0xccf0ccf),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(PE_CH_EN_PATH_CTL_SEL_FEA_EN_WE), static_cast<unsigned int>(PE_CH_EN_PATH_CTL_SEL_FEA_EN),
                           "WE", static_cast<unsigned int>(PE_CH_EN_PATH_CTL_SEL_FD_EN_WE), static_cast<unsigned int>(PE_CH_EN_PATH_CTL_SEL_FD_EN),
                           "WE", static_cast<unsigned int>(PE_CH_EN_PATH_CTL_SEL_SYNC_EN_WE), static_cast<unsigned int>(PE_CH_EN_PATH_CTL_SEL_SYNC_EN),
                           "WE", static_cast<unsigned int>(PE_CH_EN_PATH_CTL_SEL_ASYNC_EN_WE), static_cast<unsigned int>(PE_CH_EN_PATH_CTL_SEL_ASYNC_EN),
                           "WE", static_cast<unsigned int>(PE_CH_EN_PATH_CTL_SEL_RT_CA_WE), static_cast<unsigned int>(PE_CH_EN_PATH_CTL_SEL_RT_CA),
                           "WE", static_cast<unsigned int>(PE_CH_EN_PATH_CTL_SEL_PAT_EN_WE), static_cast<unsigned int>(PE_CH_EN_PATH_CTL_SEL_PAT_EN),
                           "WE", static_cast<unsigned int>(PE_CH_EN_PATH_CTL_SEL_DIAG_EN_WE), static_cast<unsigned int>(PE_CH_EN_PATH_CTL_SEL_DIAG_EN),
                           "WE", static_cast<unsigned int>(PE_CH_EN_PATH_CTL_SP_EN_WE), static_cast<unsigned int>(PE_CH_EN_PATH_CTL_SP_EN), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("PE_CH_F0_LVL", PE_CH_F0_LVL, "0-83", 0xffff));
            myRegs.add(new XDB::RegisterInfo("PE_CH_F1_LVL", PE_CH_F1_LVL, "0-83", 0xffff));
            myRegs.add(new XDB::RegisterInfo("PE_CH_F2_LVL", PE_CH_F2_LVL, "0-83", 0xffff));
            myRegs.add(new XDB::RegisterInfo("PE_CH_FLG_STAT", PE_CH_FLG_STAT, "0-83", 0x0));
            myRegs.add(new XDB::RegisterInfo("PE_CH_ICLAMP_DPC_CTL", PE_CH_ICLAMP_DPC_CTL, "0-83", 0xd101f3ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(PE_CH_ICLAMP_DPC_CTL_DPC_FL_EN_WE), static_cast<unsigned int>(PE_CH_ICLAMP_DPC_CTL_DPC_FL_EN),
                           "WE", static_cast<unsigned int>(PE_CH_ICLAMP_DPC_CTL_DPC_RS_EN_WE), static_cast<unsigned int>(PE_CH_ICLAMP_DPC_CTL_DPC_RS_EN),
                           "WE", static_cast<unsigned int>(PE_CH_ICLAMP_DPC_CTL_DPC_FL_WE), static_cast<unsigned int>(PE_CH_ICLAMP_DPC_CTL_DPC_FL),
                           "WE", static_cast<unsigned int>(PE_CH_ICLAMP_DPC_CTL_DPC_RS_WE), static_cast<unsigned int>(PE_CH_ICLAMP_DPC_CTL_DPC_RS),
                           "WE", static_cast<unsigned int>(PE_CH_ICLAMP_DPC_CTL_ICLMP_WE), static_cast<unsigned int>(PE_CH_ICLAMP_DPC_CTL_ICLMP), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("PE_CH_LVL_SEL_PMU_CTL", PE_CH_LVL_SEL_PMU_CTL, "0-83", 0xf91ffb3),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(PE_CH_LVL_SEL_PMU_CTL_IM_WE), static_cast<unsigned int>(PE_CH_LVL_SEL_PMU_CTL_IM),
                           "WE", static_cast<unsigned int>(PE_CH_LVL_SEL_PMU_CTL_CON_C_INT_1_WE), static_cast<unsigned int>(PE_CH_LVL_SEL_PMU_CTL_CON_C_INT_1),
                           "WE", static_cast<unsigned int>(PE_CH_LVL_SEL_PMU_CTL_CON_PMU_COMP_CAP_WE), static_cast<unsigned int>(PE_CH_LVL_SEL_PMU_CTL_CON_PMU_COMP_CAP),
                           "WE", static_cast<unsigned int>(PE_CH_LVL_SEL_PMU_CTL_SEL_MI_ICL_WE), static_cast<unsigned int>(PE_CH_LVL_SEL_PMU_CTL_SEL_MI_ICL),
                           "WE", static_cast<unsigned int>(PE_CH_LVL_SEL_PMU_CTL_I_CL_FILT_WE), static_cast<unsigned int>(PE_CH_LVL_SEL_PMU_CTL_I_CL_FILT),
                           "WE", static_cast<unsigned int>(PE_CH_LVL_SEL_PMU_CTL_SEL_VTT_WE), static_cast<unsigned int>(PE_CH_LVL_SEL_PMU_CTL_SEL_VTT),
                           "WE", static_cast<unsigned int>(PE_CH_LVL_SEL_PMU_CTL_SEL_CVA_WE), static_cast<unsigned int>(PE_CH_LVL_SEL_PMU_CTL_SEL_CVA), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("PE_CH_LVL_SEL_PMU_CTL_REV7", PE_CH_LVL_SEL_PMU_CTL_REV7, "0-83", 0x79107b3),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(PE_CH_LVL_SEL_PMU_CTL_REV7_CON_C_INT_1_WE), static_cast<unsigned int>(PE_CH_LVL_SEL_PMU_CTL_REV7_CON_C_INT_1),
                           "WE", static_cast<unsigned int>(PE_CH_LVL_SEL_PMU_CTL_REV7_CON_PMU_COMP_CAP_WE), static_cast<unsigned int>(PE_CH_LVL_SEL_PMU_CTL_REV7_CON_PMU_COMP_CAP),
                           "WE", static_cast<unsigned int>(PE_CH_LVL_SEL_PMU_CTL_REV7_SEL_MI_ICL_WE), static_cast<unsigned int>(PE_CH_LVL_SEL_PMU_CTL_REV7_SEL_MI_ICL),
                           "WE", static_cast<unsigned int>(PE_CH_LVL_SEL_PMU_CTL_REV7_I_CL_FILT_WE), static_cast<unsigned int>(PE_CH_LVL_SEL_PMU_CTL_REV7_I_CL_FILT),
                           "WE", static_cast<unsigned int>(PE_CH_LVL_SEL_PMU_CTL_REV7_SEL_VTT_WE), static_cast<unsigned int>(PE_CH_LVL_SEL_PMU_CTL_REV7_SEL_VTT),
                           "WE", static_cast<unsigned int>(PE_CH_LVL_SEL_PMU_CTL_REV7_SEL_CVA_WE), static_cast<unsigned int>(PE_CH_LVL_SEL_PMU_CTL_REV7_SEL_CVA), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("PE_CH_MON_CTL", PE_CH_MON_CTL, "0-83", 0x11117777),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(PE_CH_MON_CTL_SEL_AUX_MON_N_WE), static_cast<unsigned int>(PE_CH_MON_CTL_SEL_AUX_MON_N),
                           "WE", static_cast<unsigned int>(PE_CH_MON_CTL_SEL_AUX_MON_P_WE), static_cast<unsigned int>(PE_CH_MON_CTL_SEL_AUX_MON_P),
                           "WE", static_cast<unsigned int>(PE_CH_MON_CTL_SEL_MON_N_WE), static_cast<unsigned int>(PE_CH_MON_CTL_SEL_MON_N),
                           "WE", static_cast<unsigned int>(PE_CH_MON_CTL_SEL_MON_P_WE), static_cast<unsigned int>(PE_CH_MON_CTL_SEL_MON_P), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("PE_CH_PMU_CTL", PE_CH_PMU_CTL, "0-83", 0x355dffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(PE_CH_PMU_CTL_SEL_PMU_FV_WE), static_cast<unsigned int>(PE_CH_PMU_CTL_SEL_PMU_FV),
                           "WE", static_cast<unsigned int>(PE_CH_PMU_CTL_CON_C_INT_0_WE), static_cast<unsigned int>(PE_CH_PMU_CTL_CON_C_INT_0),
                           "WE", static_cast<unsigned int>(PE_CH_PMU_CTL_PMU_GM_WE), static_cast<unsigned int>(PE_CH_PMU_CTL_PMU_GM),
                           "WE", static_cast<unsigned int>(PE_CH_PMU_CTL_PMU_AV_WE), static_cast<unsigned int>(PE_CH_PMU_CTL_PMU_AV),
                           "WE", static_cast<unsigned int>(PE_CH_PMU_CTL_SEL_ICL_SINK_WE), static_cast<unsigned int>(PE_CH_PMU_CTL_SEL_ICL_SINK),
                           "WE", static_cast<unsigned int>(PE_CH_PMU_CTL_SEL_ICL_SRC_WE), static_cast<unsigned int>(PE_CH_PMU_CTL_SEL_ICL_SRC),
                           "WE", static_cast<unsigned int>(PE_CH_PMU_CTL_CON_PMU_FS_WE), static_cast<unsigned int>(PE_CH_PMU_CTL_CON_PMU_FS),
                           "WE", static_cast<unsigned int>(PE_CH_PMU_CTL_CON_FS_S_WE), static_cast<unsigned int>(PE_CH_PMU_CTL_CON_FS_S),
                           "WE", static_cast<unsigned int>(PE_CH_PMU_CTL_SEL_PMU_FB_WE), static_cast<unsigned int>(PE_CH_PMU_CTL_SEL_PMU_FB), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("PE_CH_PWR_DN1", PE_CH_PWR_DN1, "0-83", 0xffffffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(PE_CH_PWR_DN1_TJ_ON_WE), static_cast<unsigned int>(PE_CH_PWR_DN1_TJ_ON),
                           "WE", static_cast<unsigned int>(PE_CH_PWR_DN1_MI_ILC_ON_WE), static_cast<unsigned int>(PE_CH_PWR_DN1_MI_ILC_ON),
                           "WE", static_cast<unsigned int>(PE_CH_PWR_DN1_ILC_ON_WE), static_cast<unsigned int>(PE_CH_PWR_DN1_ILC_ON),
                           "WE", static_cast<unsigned int>(PE_CH_PWR_DN1_S_GND_ON_WE), static_cast<unsigned int>(PE_CH_PWR_DN1_S_GND_ON),
                           "WE", static_cast<unsigned int>(PE_CH_PWR_DN1_F_GND_ON_WE), static_cast<unsigned int>(PE_CH_PWR_DN1_F_GND_ON),
                           "WE", static_cast<unsigned int>(PE_CH_PWR_DN1_F2_LVL_ON_WE), static_cast<unsigned int>(PE_CH_PWR_DN1_F2_LVL_ON),
                           "WE", static_cast<unsigned int>(PE_CH_PWR_DN1_CLMP_LVL_ON_WE), static_cast<unsigned int>(PE_CH_PWR_DN1_CLMP_LVL_ON),
                           "WE", static_cast<unsigned int>(PE_CH_PWR_DN1_VTT_LVL_ON_WE), static_cast<unsigned int>(PE_CH_PWR_DN1_VTT_LVL_ON),
                           "WE", static_cast<unsigned int>(PE_CH_PWR_DN1_F1_LVL_ON_WE), static_cast<unsigned int>(PE_CH_PWR_DN1_F1_LVL_ON),
                           "WE", static_cast<unsigned int>(PE_CH_PWR_DN1_F0_LVL_ON_WE), static_cast<unsigned int>(PE_CH_PWR_DN1_F0_LVL_ON),
                           "WE", static_cast<unsigned int>(PE_CH_PWR_DN1_MI_FI_ICI_ON_WE), static_cast<unsigned int>(PE_CH_PWR_DN1_MI_FI_ICI_ON),
                           "WE", static_cast<unsigned int>(PE_CH_PWR_DN1_ICL_ON_WE), static_cast<unsigned int>(PE_CH_PWR_DN1_ICL_ON),
                           "WE", static_cast<unsigned int>(PE_CH_PWR_DN1_PMU_ON_WE), static_cast<unsigned int>(PE_CH_PWR_DN1_PMU_ON),
                           "WE", static_cast<unsigned int>(PE_CH_PWR_DN1_DRV_ON_WE), static_cast<unsigned int>(PE_CH_PWR_DN1_DRV_ON),
                           "WE", static_cast<unsigned int>(PE_CH_PWR_DN1_CH_BIAS_ON_WE), static_cast<unsigned int>(PE_CH_PWR_DN1_CH_BIAS_ON),
                           "WE", static_cast<unsigned int>(PE_CH_PWR_DN1_DAC_CEN_ON_WE), static_cast<unsigned int>(PE_CH_PWR_DN1_DAC_CEN_ON), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("PE_CH_PWR_DN2", PE_CH_PWR_DN2, "0-83", 0x707ff07f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(PE_CH_PWR_DN2_FD_FEA_SG_WE), static_cast<unsigned int>(PE_CH_PWR_DN2_FD_FEA_SG),
                           "WE", static_cast<unsigned int>(PE_CH_PWR_DN2_EN_FD_FEA_ON_WE), static_cast<unsigned int>(PE_CH_PWR_DN2_EN_FD_FEA_ON),
                           "WE", static_cast<unsigned int>(PE_CH_PWR_DN2_DA_FD_FEA_ON_WE), static_cast<unsigned int>(PE_CH_PWR_DN2_DA_FD_FEA_ON),
                           "WE", static_cast<unsigned int>(PE_CH_PWR_DN2_RTIO_EN_ASYNC_MD_ON_WE), static_cast<unsigned int>(PE_CH_PWR_DN2_RTIO_EN_ASYNC_MD_ON),
                           "WE", static_cast<unsigned int>(PE_CH_PWR_DN2_RTIO_EN_SYNC_MD_ON_WE), static_cast<unsigned int>(PE_CH_PWR_DN2_RTIO_EN_SYNC_MD_ON),
                           "WE", static_cast<unsigned int>(PE_CH_PWR_DN2_RTIO_EN_BASE_ON_WE), static_cast<unsigned int>(PE_CH_PWR_DN2_RTIO_EN_BASE_ON),
                           "WE", static_cast<unsigned int>(PE_CH_PWR_DN2_RTIO_DA_FO_MD_ON_WE), static_cast<unsigned int>(PE_CH_PWR_DN2_RTIO_DA_FO_MD_ON),
                           "WE", static_cast<unsigned int>(PE_CH_PWR_DN2_RTIO_DA_ASYNC_MD_ON_WE), static_cast<unsigned int>(PE_CH_PWR_DN2_RTIO_DA_ASYNC_MD_ON),
                           "WE", static_cast<unsigned int>(PE_CH_PWR_DN2_RTIO_DA_SYNC_MD_ON_WE), static_cast<unsigned int>(PE_CH_PWR_DN2_RTIO_DA_SYNC_MD_ON),
                           "WE", static_cast<unsigned int>(PE_CH_PWR_DN2_RTIO_DA_BASE_ON_WE), static_cast<unsigned int>(PE_CH_PWR_DN2_RTIO_DA_BASE_ON), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("PE_CH_PWR_DN3", PE_CH_PWR_DN3, "0-83", 0x101d101d),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(PE_CH_PWR_DN3_CA_FD_FEA_ON_WE), static_cast<unsigned int>(PE_CH_PWR_DN3_CA_FD_FEA_ON),
                           "WE", static_cast<unsigned int>(PE_CH_PWR_DN3_RTIO_COMP_PH_2_ON_WE), static_cast<unsigned int>(PE_CH_PWR_DN3_RTIO_COMP_PH_2_ON),
                           "WE", static_cast<unsigned int>(PE_CH_PWR_DN3_RTIO_COMP_BASE_ON_WE), static_cast<unsigned int>(PE_CH_PWR_DN3_RTIO_COMP_BASE_ON),
                           "WE", static_cast<unsigned int>(PE_CH_PWR_DN3_DIFF_COMP_ON_WE), static_cast<unsigned int>(PE_CH_PWR_DN3_DIFF_COMP_ON),
                           "WE", static_cast<unsigned int>(PE_CH_PWR_DN3_COMP_A_ON_WE), static_cast<unsigned int>(PE_CH_PWR_DN3_COMP_A_ON), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("PE_CH_RAF_CTL", PE_CH_RAF_CTL, "0-83", 0x39f739f7),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(PE_CH_RAF_CTL_SP_OT_WE), static_cast<unsigned int>(PE_CH_RAF_CTL_SP_OT),
                           "WE", static_cast<unsigned int>(PE_CH_RAF_CTL_SEL_OT_WE), static_cast<unsigned int>(PE_CH_RAF_CTL_SEL_OT),
                           "WE", static_cast<unsigned int>(PE_CH_RAF_CTL_OT_EN_WE), static_cast<unsigned int>(PE_CH_RAF_CTL_OT_EN),
                           "WE", static_cast<unsigned int>(PE_CH_RAF_CTL_SEL_ICL_WE), static_cast<unsigned int>(PE_CH_RAF_CTL_SEL_ICL),
                           "WE", static_cast<unsigned int>(PE_CH_RAF_CTL_ICL_FLG_EN_WE), static_cast<unsigned int>(PE_CH_RAF_CTL_ICL_FLG_EN),
                           "WE", static_cast<unsigned int>(PE_CH_RAF_CTL_EXT_ALM_EN_WE), static_cast<unsigned int>(PE_CH_RAF_CTL_EXT_ALM_EN),
                           "WE", static_cast<unsigned int>(PE_CH_RAF_CTL_INT_ALM_EN_WE), static_cast<unsigned int>(PE_CH_RAF_CTL_INT_ALM_EN),
                           "WE", static_cast<unsigned int>(PE_CH_RAF_CTL_SP_FLG_WE), static_cast<unsigned int>(PE_CH_RAF_CTL_SP_FLG),
                           "WE", static_cast<unsigned int>(PE_CH_RAF_CTL_OT_RST_WE), static_cast<unsigned int>(PE_CH_RAF_CTL_OT_RST),
                           "WE", static_cast<unsigned int>(PE_CH_RAF_CTL_ICL_RST_WE), static_cast<unsigned int>(PE_CH_RAF_CTL_ICL_RST),
                           "WE", static_cast<unsigned int>(PE_CH_RAF_CTL_SP_CH_RST_WE), static_cast<unsigned int>(PE_CH_RAF_CTL_SP_CH_RST),
                           "W", static_cast<unsigned int>(PE_CH_RAF_CTL_OT_RST), static_cast<unsigned int>(PE_CH_RAF_CTL_OT_RST),
                           "W", static_cast<unsigned int>(PE_CH_RAF_CTL_ICL_RST), static_cast<unsigned int>(PE_CH_RAF_CTL_ICL_RST),
                           "W", static_cast<unsigned int>(PE_CH_RAF_CTL_SP_CH_RST), static_cast<unsigned int>(PE_CH_RAF_CTL_SP_CH_RST), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("PE_CH_RNG_OSC", PE_CH_RNG_OSC, "0-83", 0x84878d87),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(PE_CH_RNG_OSC_RO_RST_WE), static_cast<unsigned int>(PE_CH_RNG_OSC_RO_RST),
                           "WE", static_cast<unsigned int>(PE_CH_RNG_OSC_RO_DLY_WE), static_cast<unsigned int>(PE_CH_RNG_OSC_RO_DLY),
                           "WE", static_cast<unsigned int>(PE_CH_RNG_OSC_RO_WD_WE), static_cast<unsigned int>(PE_CH_RNG_OSC_RO_WD),
                           "WE", static_cast<unsigned int>(PE_CH_RNG_OSC_RO_PL_WE), static_cast<unsigned int>(PE_CH_RNG_OSC_RO_PL),
                           "WE", static_cast<unsigned int>(PE_CH_RNG_OSC_RO_ST_WE), static_cast<unsigned int>(PE_CH_RNG_OSC_RO_ST),
                           "WE", static_cast<unsigned int>(PE_CH_RNG_OSC_RO_EN_WE), static_cast<unsigned int>(PE_CH_RNG_OSC_RO_EN), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("TX_PIN2PIN_DESKEW", TX_PIN2PIN_DESKEW, "0-83", 0x1ff));
            // Module XPAT_ADC_PgA
            myRegs.add(new XDB::RegisterInfo("ADC_CAL", ADC_CAL, "0-83", 0xffff),
                       new XDB::MemHydrant(29,ADC_CAL_P,ADC_CAL_P_ADR));
            myRegs.add(new XDB::RegisterInfo("ADC_CAL_MODE", ADC_CAL_MODE, "0-83", 0xf),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(ADC_CAL_MODE_ADC_CAL_INH_WE), static_cast<unsigned int>(ADC_CAL_MODE_ADC_CAL_INH),
                           "WE", static_cast<unsigned int>(ADC_CAL_MODE_ADC_CAL_CM_INH_WE), static_cast<unsigned int>(ADC_CAL_MODE_ADC_CAL_CM_INH), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("ADC_CAL_P", ADC_CAL_P, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("ADC_MEAS", ADC_MEAS, "0,12..83", 0xffff),
                       new XDB::MemHydrant(1024,ADC_MEAS_P,ADC_MEAS_P_ADR));
            myRegs.add(new XDB::RegisterInfo("ADC_MEAS_P", ADC_MEAS_P, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("ADC_MEAS_STIME", ADC_MEAS_STIME, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("CAL_FB_CTL", CAL_FB_CTL, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("CAL_LOAD_CTL", CAL_LOAD_CTL, 0, 0x1ffffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(CAL_LOAD_CTL_RCAL_40MA_WE), static_cast<unsigned int>(0xc00000),
                           "WE", static_cast<unsigned int>(CAL_LOAD_CTL_RCAL_4MA_WE), static_cast<unsigned int>(0x180000),
                           "WE", static_cast<unsigned int>(CAL_LOAD_CTL_RCAL_400UA_WE), static_cast<unsigned int>(0x30000),
                           "WE", static_cast<unsigned int>(CAL_LOAD_CTL_RCAL_40UA_WE), static_cast<unsigned int>(0x6000),
                           "WE", static_cast<unsigned int>(CAL_LOAD_CTL_RCAL_4UA_WE), static_cast<unsigned int>(0xc00),
                           "WE", static_cast<unsigned int>(CAL_LOAD_CTL_RCAL_LOAD_SWF_WE), static_cast<unsigned int>(0x100),
                           "WE", static_cast<unsigned int>(CAL_LOAD_CTL_RCAL_LOAD_SWS_WE), static_cast<unsigned int>(0x40),
                           "WE", static_cast<unsigned int>(CAL_LOAD_CTL_CON_D_AN_IN_WE), static_cast<unsigned int>(0x10),
                           "WE", static_cast<unsigned int>(CAL_LOAD_CTL_CON_D_CAL_WE), static_cast<unsigned int>(0x4),
                           "WE", static_cast<unsigned int>(CAL_LOAD_CTL_CON_TCAL_LVL_WE), static_cast<unsigned int>(0x1), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("CAL_SWITCH_CTL", CAL_SWITCH_CTL, "0,12..83", 0xfff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(CAL_SWITCH_CTL_PE_VREF_DIV_2_WE), static_cast<unsigned int>(0x400),
                           "WE", static_cast<unsigned int>(CAL_SWITCH_CTL_PE_G4_WE), static_cast<unsigned int>(0x100),
                           "WE", static_cast<unsigned int>(CAL_SWITCH_CTL_PE_G8_WE), static_cast<unsigned int>(0x40),
                           "WE", static_cast<unsigned int>(CAL_SWITCH_CTL_CCAL_WE), static_cast<unsigned int>(0x10),
                           "WE", static_cast<unsigned int>(CAL_SWITCH_CTL_BD_CHF_WE), static_cast<unsigned int>(0x4),
                           "WE", static_cast<unsigned int>(CAL_SWITCH_CTL_BD_CHS_WE), static_cast<unsigned int>(0x1), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("LVL_STATUS", LVL_STATUS, "0-83", 0x0));
            myRegs.add(new XDB::RegisterInfo("PE_FAULT", PE_FAULT, 0, 0x7f));
            myRegs.add(new XDB::RegisterInfo("PMU_ADC", PMU_ADC, "0-83", 0x3ffff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(PMU_ADC_TRIGGERED), static_cast<unsigned int>(PMU_ADC_TRIGGERED),
                           "WE", static_cast<unsigned int>(PMU_ADC_ADC_READ_WE), static_cast<unsigned int>(0xffff), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("PMU_ADC_CSR", PMU_ADC_CSR, 0, 0x1fff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(PMU_ADC_CSR_ABORT), static_cast<unsigned int>(PMU_ADC_CSR_ABORT),
                           "W", static_cast<unsigned int>(PMU_ADC_CSR_GO), static_cast<unsigned int>(PMU_ADC_CSR_GO),
                           "WE", static_cast<unsigned int>(PMU_ADC_CSR_SMPL_WE), static_cast<unsigned int>(0x3ff), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("PMU_CAL", PMU_CAL, "0-83", 0xffff),
                       new XDB::MemHydrant(48,PMU_CAL_P,PMU_CAL_P_ADR));
            myRegs.add(new XDB::RegisterInfo("PMU_CAL_P", PMU_CAL_P, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("PMU_CFG", PMU_CFG, "0-83", 0xf),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(PMU_CFG_MVMI_WE), static_cast<unsigned int>(0x4),
                           "WE", static_cast<unsigned int>(PMU_CFG_FVFI_WE), static_cast<unsigned int>(0x1), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("PMU_FI_COR", PMU_FI_COR, "0-83", 0xffff));
            myRegs.add(new XDB::RegisterInfo("PMU_FI_REF", PMU_FI_REF, "0-83", 0xffff));
            myRegs.add(new XDB::RegisterInfo("PMU_FV_COR", PMU_FV_COR, "0-83", 0xffff));
            myRegs.add(new XDB::RegisterInfo("PMU_FV_REF", PMU_FV_REF, "0-83", 0xffff));
            myRegs.add(new XDB::RegisterInfo("PMU_IC_COR", PMU_IC_COR, "0-83", 0xff));
            myRegs.add(new XDB::RegisterInfo("PMU_IC_REF", PMU_IC_REF, "0-83", 0xff));
            myRegs.add(new XDB::RegisterInfo("PMU_VC_COR", PMU_VC_COR, "0-83", 0xff));
            myRegs.add(new XDB::RegisterInfo("PMU_VC_REF", PMU_VC_REF, "0-83", 0x1ff));
            myRegs.add(new XDB::RegisterInfo("RLY_STAT", RLY_STAT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("RLY_TMR", RLY_TMR, 0, 0xfffff));
            // Module XPAT_LVL_PgB
            myRegs.add(new XDB::RegisterInfo("CMP_TH_COR", CMP_TH_COR, "0-83", 0xffff));
            myRegs.add(new XDB::RegisterInfo("CMP_TH_REF", CMP_TH_REF, "0-83", 0xffff));
            myRegs.add(new XDB::RegisterInfo("DAC_F0_OVERLAP", DAC_F0_OVERLAP, "0-83", 0xff));
            myRegs.add(new XDB::RegisterInfo("DAC_F1_OVERLAP", DAC_F1_OVERLAP, "0-83", 0xff));
            myRegs.add(new XDB::RegisterInfo("DAC_F2_OVERLAP", DAC_F2_OVERLAP, "0-83", 0xff));
            myRegs.add(new XDB::RegisterInfo("DRH_COR", DRH_COR, "0-83", 0xffff));
            myRegs.add(new XDB::RegisterInfo("DRH_REF", DRH_REF, "0-83", 0xffff));
            myRegs.add(new XDB::RegisterInfo("DRL_COR", DRL_COR, "0-83", 0xffff));
            myRegs.add(new XDB::RegisterInfo("DRL_REF", DRL_REF, "0-83", 0xffff));
            myRegs.add(new XDB::RegisterInfo("DUT_PIN_CFG", DUT_PIN_CFG, "0-83", 0x3));
            myRegs.add(new XDB::RegisterInfo("EXT_DAC_C0", EXT_DAC_C0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("EXT_DAC_C1", EXT_DAC_C1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("EXT_DAC_COR", EXT_DAC_COR, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("EXT_DAC_REF", EXT_DAC_REF, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("LVL_CAL", LVL_CAL, "0-83", 0xffff),
                       new XDB::MemHydrant(16,LVL_CAL_P,LVL_CAL_P_ADR));
            myRegs.add(new XDB::RegisterInfo("LVL_CAL_P", LVL_CAL_P, 0, 0x1f));
            myRegs.add(new XDB::RegisterInfo("PE_DRV_CTL", PE_DRV_CTL, "0-83", 0xc00000ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(PE_DRV_CTL_DBG_MODE_WE), static_cast<unsigned int>(PE_DRV_CTL_DBG_MODE),
                           "WE", static_cast<unsigned int>(PE_DRV_CTL_MTR_MD_WE), static_cast<unsigned int>(PE_DRV_CTL_MTR_MD),
                           "WE", static_cast<unsigned int>(PE_DRV_CTL_SAFE_EN_WE), static_cast<unsigned int>(PE_DRV_CTL_SAFE_EN),
                           "WE", static_cast<unsigned int>(PE_DRV_CTL_VI_CON_WE), static_cast<unsigned int>(PE_DRV_CTL_VI_CON),
                           "WE", static_cast<unsigned int>(PE_DRV_CTL_DIG_CON_WE), static_cast<unsigned int>(PE_DRV_CTL_DIG_CON), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("VTERM_COR", VTERM_COR, "0-83", 0xffff));
            myRegs.add(new XDB::RegisterInfo("VTERM_REF", VTERM_REF, "0-83", 0xffff));
            // Module XPAT_DECOMP_PgC
            myRegs.add(new XDB::RegisterInfo("DCMP_CSR", DCMP_CSR, 0, 0x600003f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(DCMP_CSR_LITE_WE), static_cast<unsigned int>(DCMP_CSR_LITE),
                           "WE", static_cast<unsigned int>(DCMP_CSR_FLUSH_PIPE_WE), static_cast<unsigned int>(DCMP_CSR_FLUSH_PIPE),
                           "W", static_cast<unsigned int>(DCMP_CSR_FLUSH_PIPE), static_cast<unsigned int>(DCMP_CSR_FLUSH_PIPE),
                           "WE", static_cast<unsigned int>(DCMP_CSR_RST_WE), static_cast<unsigned int>(DCMP_CSR_RST),
                           "W", static_cast<unsigned int>(DCMP_CSR_RST), static_cast<unsigned int>(DCMP_CSR_RST),
                           "WE", static_cast<unsigned int>(DCMP_CSR_MODE_WE), static_cast<unsigned int>(DCMP_CSR_MODE), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DCMP_DAT", DCMP_DAT, 0, 0xffffffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DCMP_DAT_CDAT), static_cast<unsigned int>(DCMP_DAT_CDAT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DCMP_DBG", DCMP_DBG, 0, 0xffffffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DCMP_DBG_DAT), static_cast<unsigned int>(DCMP_DBG_DAT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DCMP_DBG_PTR", DCMP_DBG_PTR, 0, 0x1ffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(DCMP_DBG_PTR_RADDR_WE), static_cast<unsigned int>(DCMP_DBG_PTR_RADDR),
                           "WE", static_cast<unsigned int>(DCMP_DBG_PTR_WADDR_WE), static_cast<unsigned int>(DCMP_DBG_PTR_WADDR), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("GWID_DAT", GWID_DAT, 0, 0xffffffff),
                       new XDB::MemHydrant(4096,GWID_P,GWID_P_PTR));
            myRegs.add(new XDB::RegisterInfo("GWID_P", GWID_P, 0, 0x7ffff));
            myRegs.add(new XDB::RegisterInfo("XPAT_SIGID", XPAT_SIGID, "0-83", 0x1ffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(XPAT_SIGID_MODE_WE), static_cast<unsigned int>(XPAT_SIGID_MODE),
                           "WE", static_cast<unsigned int>(XPAT_SIGID_EN_WE), static_cast<unsigned int>(XPAT_SIGID_EN),
                           "WE", static_cast<unsigned int>(XPAT_SIGID_ID_WE), static_cast<unsigned int>(XPAT_SIGID_ID), static_cast<const char*>(0)));
        }
#endif // INSTALL_REGTABLE
      } // End PAT

#ifdef INSTALL_REGTABLE
      void installRegTable(XDB::RegisterTable *tbl) {

        CPIN::installRegTable(tbl);

        PAT::installRegTable(tbl);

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
        }
#endif // INSTALL_REGTABLE
      } // End CPIN

#ifdef INSTALL_REGTABLE
      void installRegTable(XDB::RegisterTable *tbl) {

        CPIN::installRegTable(tbl);

      }
#endif // INSTALL_REGTABLE
    } // namespace SEG2
  } // namespace PHX_MP1
} // namespace LTXC

#endif   // end of file
