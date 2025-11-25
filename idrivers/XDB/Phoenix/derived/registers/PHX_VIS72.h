#if !defined(_PHX_VIS72_H_)
#define _PHX_VIS72_H_

#include "testerbus/xdb/RegTypes.h"

namespace LTXC {
  namespace PHX_VIS72 {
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
      namespace HAWK { 
     // Begin Module DPS_FPGA_Common_Page1
        // Definitions for DPS_FPGA_Common_Page1::FPGA_BUILD_DATE
        constexpr  XDB::REG_ADDR_TYPE FPGA_BUILD_DATE = 0x104;
        constexpr   XDB::REG_MASK_TYPE FPGA_BUILD_DATE_YEAR = 0xff0000;
        constexpr   int FPGA_BUILD_DATE_YEAR_OFFSET = 16;
        constexpr   XDB::REG_MASK_TYPE FPGA_BUILD_DATE_MONTH = 0xff00;
        constexpr   int FPGA_BUILD_DATE_MONTH_OFFSET = 8;
        constexpr   XDB::REG_MASK_TYPE FPGA_BUILD_DATE_DAY = 0xff;
        constexpr   int FPGA_BUILD_DATE_DAY_OFFSET = 0;
        // Definitions for DPS_FPGA_Common_Page1::FPGA_STATUS
        constexpr  XDB::REG_ADDR_TYPE FPGA_STATUS = 0x110;
        constexpr   XDB::REG_MASK_TYPE FPGA_STATUS_PWR_OVLD_LATCHED_WE = 0x4000000;
        constexpr   int FPGA_STATUS_PWR_OVLD_LATCHED_WE_OFFSET = 26;
        constexpr   int FPGA_STATUS_PWR_OVLD_LATCHED_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FPGA_STATUS_DPS_FULL_WE = 0x100000;
        constexpr   int FPGA_STATUS_DPS_FULL_WE_OFFSET = 20;
        constexpr   int FPGA_STATUS_DPS_FULL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FPGA_STATUS_EVNT_OVLD_WE = 0x80000;
        constexpr   int FPGA_STATUS_EVNT_OVLD_WE_OFFSET = 19;
        constexpr   int FPGA_STATUS_EVNT_OVLD_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FPGA_STATUS_MULTI_MEAS_BUSY = 0x1000;
        constexpr   int FPGA_STATUS_MULTI_MEAS_BUSY_OFFSET = 12;
        constexpr   XDB::REG_MASK_TYPE FPGA_STATUS_WAVE_BUSY = 0x800;
        constexpr   int FPGA_STATUS_WAVE_BUSY_OFFSET = 11;
        constexpr   XDB::REG_MASK_TYPE FPGA_STATUS_PWR_OVLD_LATCHED = 0x400;
        constexpr   int FPGA_STATUS_PWR_OVLD_LATCHED_OFFSET = 10;
        constexpr   XDB::REG_MASK_TYPE FPGA_STATUS_DDR2_HF = 0x200;
        constexpr   int FPGA_STATUS_DDR2_HF_OFFSET = 9;
        constexpr   XDB::REG_MASK_TYPE FPGA_STATUS_DDR2_RW_ERR = 0x100;
        constexpr   int FPGA_STATUS_DDR2_RW_ERR_OFFSET = 8;
        constexpr   XDB::REG_MASK_TYPE FPGA_STATUS_PCL_ALM = 0x80;
        constexpr   int FPGA_STATUS_PCL_ALM_OFFSET = 7;
        constexpr   XDB::REG_MASK_TYPE FPGA_STATUS_DPS_ALM = 0x40;
        constexpr   int FPGA_STATUS_DPS_ALM_OFFSET = 6;
        constexpr   XDB::REG_MASK_TYPE FPGA_STATUS_PWR_OVLD = 0x20;
        constexpr   int FPGA_STATUS_PWR_OVLD_OFFSET = 5;
        constexpr   XDB::REG_MASK_TYPE FPGA_STATUS_DPS_FULL = 0x10;
        constexpr   int FPGA_STATUS_DPS_FULL_OFFSET = 4;
        constexpr   XDB::REG_MASK_TYPE FPGA_STATUS_EVNT_OVLD = 0x8;
        constexpr   int FPGA_STATUS_EVNT_OVLD_OFFSET = 3;
        constexpr   XDB::REG_MASK_TYPE FPGA_STATUS_TMU_BSY = 0x4;
        constexpr   int FPGA_STATUS_TMU_BSY_OFFSET = 2;
        constexpr   XDB::REG_MASK_TYPE FPGA_STATUS_DPS_BSY = 0x2;
        constexpr   int FPGA_STATUS_DPS_BSY_OFFSET = 1;
        constexpr   XDB::REG_MASK_TYPE FPGA_STATUS_MOD_BSY = 0x1;
        constexpr   int FPGA_STATUS_MOD_BSY_OFFSET = 0;
        // Definitions for DPS_FPGA_Common_Page1::RESET_AD5560
        constexpr  XDB::REG_ADDR_TYPE RESET_AD5560 = 0x114;
        constexpr   XDB::REG_MASK_TYPE RESET_AD5560_RESET_WE = 0x10000;
        constexpr   int RESET_AD5560_RESET_WE_OFFSET = 16;
        constexpr   int RESET_AD5560_RESET_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RESET_AD5560_RESET = 0x1;
        constexpr   int RESET_AD5560_RESET_OFFSET = 0;
        // Definitions for DPS_FPGA_Common_Page1::DPS_ALARM_1
        constexpr  XDB::REG_ADDR_TYPE DPS_ALARM_1 = 0x140;
        constexpr   XDB::REG_MASK_TYPE DPS_ALARM_1_ALM = 0xffffffff;
        constexpr   int DPS_ALARM_1_ALM_OFFSET = 0;
        // Definitions for DPS_FPGA_Common_Page1::DPS_ALARM_2
        constexpr  XDB::REG_ADDR_TYPE DPS_ALARM_2 = 0x144;
        constexpr   XDB::REG_MASK_TYPE DPS_ALARM_2_ALM = 0xff;
        constexpr   int DPS_ALARM_2_ALM_OFFSET = 0;
        // Definitions for DPS_FPGA_Common_Page1::PCL_ALARM
        constexpr  XDB::REG_ADDR_TYPE PCL_ALARM = 0x148;
        constexpr   XDB::REG_MASK_TYPE PCL_ALARM_ALM9 = 0x200;
        constexpr   int PCL_ALARM_ALM9_OFFSET = 9;
        constexpr   XDB::REG_MASK_TYPE PCL_ALARM_ALM8 = 0x100;
        constexpr   int PCL_ALARM_ALM8_OFFSET = 8;
        constexpr   XDB::REG_MASK_TYPE PCL_ALARM_ALM7 = 0x80;
        constexpr   int PCL_ALARM_ALM7_OFFSET = 7;
        constexpr   XDB::REG_MASK_TYPE PCL_ALARM_ALM6 = 0x40;
        constexpr   int PCL_ALARM_ALM6_OFFSET = 6;
        constexpr   XDB::REG_MASK_TYPE PCL_ALARM_ALM5 = 0x20;
        constexpr   int PCL_ALARM_ALM5_OFFSET = 5;
        constexpr   XDB::REG_MASK_TYPE PCL_ALARM_ALM4 = 0x10;
        constexpr   int PCL_ALARM_ALM4_OFFSET = 4;
        constexpr   XDB::REG_MASK_TYPE PCL_ALARM_ALM3 = 0x8;
        constexpr   int PCL_ALARM_ALM3_OFFSET = 3;
        constexpr   XDB::REG_MASK_TYPE PCL_ALARM_ALM2 = 0x4;
        constexpr   int PCL_ALARM_ALM2_OFFSET = 2;
        constexpr   XDB::REG_MASK_TYPE PCL_ALARM_ALM1 = 0x2;
        constexpr   int PCL_ALARM_ALM1_OFFSET = 1;
        constexpr   XDB::REG_MASK_TYPE PCL_ALARM_ALM0 = 0x1;
        constexpr   int PCL_ALARM_ALM0_OFFSET = 0;
        // Definitions for DPS_FPGA_Common_Page1::EVENT_TIMER
        constexpr  XDB::REG_ADDR_TYPE EVENT_TIMER = 0x160;
        constexpr   XDB::REG_MASK_TYPE EVENT_TIMER_VAL = 0xffffffff;
        constexpr   int EVENT_TIMER_VAL_OFFSET = 0;
        // Definitions for DPS_FPGA_Common_Page1::TEST_REG
        constexpr  XDB::REG_ADDR_TYPE TEST_REG = 0x170;
        constexpr   XDB::REG_MASK_TYPE TEST_REG_VAL = 0xffffffff;
        constexpr   int TEST_REG_VAL_OFFSET = 0;
        // Definitions for DPS_FPGA_Common_Page1::SEG_DIAG
        constexpr  XDB::REG_ADDR_TYPE SEG_DIAG = 0x174;
        constexpr   XDB::REG_MASK_TYPE SEG_DIAG_VAL = 0xffffffff;
        constexpr   int SEG_DIAG_VAL_OFFSET = 0;
        // Definitions for DPS_FPGA_Common_Page1::BUSY_FLAGS
        constexpr  XDB::REG_ADDR_TYPE BUSY_FLAGS = 0x178;
        constexpr   XDB::REG_MASK_TYPE BUSY_FLAGS_TMU_BUSY = 0x40;
        constexpr   int BUSY_FLAGS_TMU_BUSY_OFFSET = 6;
        constexpr   XDB::REG_MASK_TYPE BUSY_FLAGS_DDR2_BUSY = 0x20;
        constexpr   int BUSY_FLAGS_DDR2_BUSY_OFFSET = 5;
        constexpr   XDB::REG_MASK_TYPE BUSY_FLAGS_BLK4_BUSY = 0x10;
        constexpr   int BUSY_FLAGS_BLK4_BUSY_OFFSET = 4;
        constexpr   XDB::REG_MASK_TYPE BUSY_FLAGS_BLK3_BUSY = 0x8;
        constexpr   int BUSY_FLAGS_BLK3_BUSY_OFFSET = 3;
        constexpr   XDB::REG_MASK_TYPE BUSY_FLAGS_BLK2_BUSY = 0x4;
        constexpr   int BUSY_FLAGS_BLK2_BUSY_OFFSET = 2;
        constexpr   XDB::REG_MASK_TYPE BUSY_FLAGS_BLK1_BUSY = 0x2;
        constexpr   int BUSY_FLAGS_BLK1_BUSY_OFFSET = 1;
        constexpr   XDB::REG_MASK_TYPE BUSY_FLAGS_BLK0_BUSY = 0x1;
        constexpr   int BUSY_FLAGS_BLK0_BUSY_OFFSET = 0;
        // Definitions for DPS_FPGA_Common_Page1::DPS_ADC_CONFIG
        constexpr  XDB::REG_ADDR_TYPE DPS_ADC_CONFIG = 0x180;
        constexpr   XDB::REG_MASK_TYPE DPS_ADC_CONFIG_OS_WE = 0x70000;
        constexpr   int DPS_ADC_CONFIG_OS_WE_OFFSET = 16;
        constexpr   int DPS_ADC_CONFIG_OS_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DPS_ADC_CONFIG_OS = 0x7;
        constexpr   int DPS_ADC_CONFIG_OS_OFFSET = 0;
        // Definitions for DPS_FPGA_Common_Page1::PCL_ADC_CONFIG
        constexpr  XDB::REG_ADDR_TYPE PCL_ADC_CONFIG = 0x184;
        constexpr   XDB::REG_MASK_TYPE PCL_ADC_CONFIG_RANGE_WE = 0x80000;
        constexpr   int PCL_ADC_CONFIG_RANGE_WE_OFFSET = 19;
        constexpr   int PCL_ADC_CONFIG_RANGE_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PCL_ADC_CONFIG_OS_WE = 0x70000;
        constexpr   int PCL_ADC_CONFIG_OS_WE_OFFSET = 16;
        constexpr   int PCL_ADC_CONFIG_OS_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PCL_ADC_CONFIG_RANGE = 0x8;
        constexpr   int PCL_ADC_CONFIG_RANGE_OFFSET = 3;
        constexpr   int PCL_ADC_CONFIG_RANGE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PCL_ADC_CONFIG_OS = 0x7;
        constexpr   int PCL_ADC_CONFIG_OS_OFFSET = 0;
        constexpr   int PCL_ADC_CONFIG_OS_RESET = 0x0;
      // End Module DPS_FPGA_Common_Page1
      // Begin Module DDR2_Memory_Page2
        // Definitions for DDR2_Memory_Page2::DDR_SOURCE_POINTER
        constexpr  XDB::REG_ADDR_TYPE DDR_SOURCE_POINTER = 0x200;
        XDB__REG_STRING_TYPE  DDR_SOURCE_POINTER_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE DDR_SOURCE_POINTER_ADR = 0xffff;
        constexpr   int DDR_SOURCE_POINTER_ADR_OFFSET = 0;
        constexpr   int DDR_SOURCE_POINTER_ADR_RESET = 0x0;
        // Definitions for DDR2_Memory_Page2::DDR_STATUS
        constexpr  XDB::REG_ADDR_TYPE DDR_STATUS = 0x204;
        XDB__REG_STRING_TYPE  DDR_STATUS_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE DDR_STATUS_SRC_ERROR_WE = 0x1000000;
        constexpr   int DDR_STATUS_SRC_ERROR_WE_OFFSET = 24;
        constexpr   int DDR_STATUS_SRC_ERROR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DDR_STATUS_SRC_OVERFLOW_WE = 0x800000;
        constexpr   int DDR_STATUS_SRC_OVERFLOW_WE_OFFSET = 23;
        constexpr   int DDR_STATUS_SRC_OVERFLOW_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DDR_STATUS_CAP_WR_ERROR_WE = 0x400000;
        constexpr   int DDR_STATUS_CAP_WR_ERROR_WE_OFFSET = 22;
        constexpr   int DDR_STATUS_CAP_WR_ERROR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DDR_STATUS_CAP_WR_UNDERRUN_WE = 0x200000;
        constexpr   int DDR_STATUS_CAP_WR_UNDERRUN_WE_OFFSET = 21;
        constexpr   int DDR_STATUS_CAP_WR_UNDERRUN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DDR_STATUS_WR_ERROR_WE = 0x100000;
        constexpr   int DDR_STATUS_WR_ERROR_WE_OFFSET = 20;
        constexpr   int DDR_STATUS_WR_ERROR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DDR_STATUS_WR_UNDERRUN_WE = 0x80000;
        constexpr   int DDR_STATUS_WR_UNDERRUN_WE_OFFSET = 19;
        constexpr   int DDR_STATUS_WR_UNDERRUN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DDR_STATUS_RD_ERROR_WE = 0x40000;
        constexpr   int DDR_STATUS_RD_ERROR_WE_OFFSET = 18;
        constexpr   int DDR_STATUS_RD_ERROR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DDR_STATUS_RD_OVERFLOW_WE = 0x20000;
        constexpr   int DDR_STATUS_RD_OVERFLOW_WE_OFFSET = 17;
        constexpr   int DDR_STATUS_RD_OVERFLOW_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DDR_STATUS_SRC_ERROR = 0x100;
        constexpr   int DDR_STATUS_SRC_ERROR_OFFSET = 8;
        constexpr   int DDR_STATUS_SRC_ERROR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DDR_STATUS_SRC_OVERFLOW = 0x80;
        constexpr   int DDR_STATUS_SRC_OVERFLOW_OFFSET = 7;
        constexpr   int DDR_STATUS_SRC_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DDR_STATUS_CAP_WR_ERROR = 0x40;
        constexpr   int DDR_STATUS_CAP_WR_ERROR_OFFSET = 6;
        constexpr   int DDR_STATUS_CAP_WR_ERROR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DDR_STATUS_CAP_WR_UNDERRUN = 0x20;
        constexpr   int DDR_STATUS_CAP_WR_UNDERRUN_OFFSET = 5;
        constexpr   int DDR_STATUS_CAP_WR_UNDERRUN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DDR_STATUS_WR_ERROR = 0x10;
        constexpr   int DDR_STATUS_WR_ERROR_OFFSET = 4;
        constexpr   int DDR_STATUS_WR_ERROR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DDR_STATUS_WR_UNDERRUN = 0x8;
        constexpr   int DDR_STATUS_WR_UNDERRUN_OFFSET = 3;
        constexpr   int DDR_STATUS_WR_UNDERRUN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DDR_STATUS_RD_ERROR = 0x4;
        constexpr   int DDR_STATUS_RD_ERROR_OFFSET = 2;
        constexpr   int DDR_STATUS_RD_ERROR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DDR_STATUS_RD_OVERFLOW = 0x2;
        constexpr   int DDR_STATUS_RD_OVERFLOW_OFFSET = 1;
        constexpr   int DDR_STATUS_RD_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DDR_STATUS_BUSY = 0x1;
        constexpr   int DDR_STATUS_BUSY_OFFSET = 0;
        constexpr   int DDR_STATUS_BUSY_RESET = 0x0;
        // Definitions for DDR2_Memory_Page2::SOURCE_MEMORY_DATA
        constexpr  XDB::REG_ADDR_TYPE SOURCE_MEMORY_DATA = 0x210;
        XDB__REG_STRING_TYPE  SOURCE_MEMORY_DATA_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE SOURCE_MEMORY_DATA_VAL = 0xffffffff;
        constexpr   int SOURCE_MEMORY_DATA_VAL_OFFSET = 0;
        // Definitions for DDR2_Memory_Page2::DDR_CAPTURE_POINTER
        constexpr  XDB::REG_ADDR_TYPE DDR_CAPTURE_POINTER = 0x280;
        XDB__REG_STRING_TYPE  DDR_CAPTURE_POINTER_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE DDR_CAPTURE_POINTER_ADR = 0xffff;
        constexpr   int DDR_CAPTURE_POINTER_ADR_OFFSET = 0;
        constexpr   int DDR_CAPTURE_POINTER_ADR_RESET = 0x0;
        // Definitions for DDR2_Memory_Page2::CAPTURE_MEMORY_DATA
        constexpr  XDB::REG_ADDR_TYPE CAPTURE_MEMORY_DATA = 0x290;
        XDB__REG_STRING_TYPE  CAPTURE_MEMORY_DATA_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE CAPTURE_MEMORY_DATA_M_MODE = 0xc0000000;
        constexpr   int CAPTURE_MEMORY_DATA_M_MODE_OFFSET = 30;
        constexpr   XDB::REG_MASK_TYPE CAPTURE_MEMORY_DATA_RANGE = 0x38000000;
        constexpr   int CAPTURE_MEMORY_DATA_RANGE_OFFSET = 27;
        constexpr   XDB::REG_MASK_TYPE CAPTURE_MEMORY_DATA_ADC_OVLD = 0x4000000;
        constexpr   int CAPTURE_MEMORY_DATA_ADC_OVLD_OFFSET = 26;
        constexpr   XDB::REG_MASK_TYPE CAPTURE_MEMORY_DATA_ADC_ERROR = 0x2000000;
        constexpr   int CAPTURE_MEMORY_DATA_ADC_ERROR_OFFSET = 25;
        constexpr   XDB::REG_MASK_TYPE CAPTURE_MEMORY_DATA_PCL_ERROR = 0x1000000;
        constexpr   int CAPTURE_MEMORY_DATA_PCL_ERROR_OFFSET = 24;
        constexpr   XDB::REG_MASK_TYPE CAPTURE_MEMORY_DATA_M_VAL = 0xffffff;
        constexpr   int CAPTURE_MEMORY_DATA_M_VAL_OFFSET = 0;
      // End Module DDR2_Memory_Page2
      // Begin Module AD5560_REGS
        // Definitions for AD5560_REGS::AD5560_NOP
        constexpr  XDB::REG_ADDR_TYPE AD5560_NOP = 0x400;
        XDB__REG_STRING_TYPE  AD5560_NOP_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE AD5560_NOP_VAL = 0xffff;
        constexpr   int AD5560_NOP_VAL_OFFSET = 0;
        constexpr   int AD5560_NOP_VAL_RESET = 0x0;
        // Definitions for AD5560_REGS::AD5560_SYS_CTRL
        constexpr  XDB::REG_ADDR_TYPE AD5560_SYS_CTRL = 0x404;
        XDB__REG_STRING_TYPE  AD5560_SYS_CTRL_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE AD5560_SYS_CTRL_TMP_WE = 0xc0000000;
        constexpr   int AD5560_SYS_CTRL_TMP_WE_OFFSET = 30;
        constexpr   int AD5560_SYS_CTRL_TMP_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AD5560_SYS_CTRL_GAIN_WE = 0x30000000;
        constexpr   int AD5560_SYS_CTRL_GAIN_WE_OFFSET = 28;
        constexpr   int AD5560_SYS_CTRL_GAIN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AD5560_SYS_CTRL_FINGND_WE = 0x8000000;
        constexpr   int AD5560_SYS_CTRL_FINGND_WE_OFFSET = 27;
        constexpr   int AD5560_SYS_CTRL_FINGND_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AD5560_SYS_CTRL_CPO_WE = 0x4000000;
        constexpr   int AD5560_SYS_CTRL_CPO_WE_OFFSET = 26;
        constexpr   int AD5560_SYS_CTRL_CPO_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AD5560_SYS_CTRL_PD_WE = 0x2000000;
        constexpr   int AD5560_SYS_CTRL_PD_WE_OFFSET = 25;
        constexpr   int AD5560_SYS_CTRL_PD_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AD5560_SYS_CTRL_LOAD_WE = 0x1800000;
        constexpr   int AD5560_SYS_CTRL_LOAD_WE_OFFSET = 23;
        constexpr   int AD5560_SYS_CTRL_LOAD_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AD5560_SYS_CTRL_TMP = 0xc000;
        constexpr   int AD5560_SYS_CTRL_TMP_OFFSET = 14;
        constexpr   int AD5560_SYS_CTRL_TMP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AD5560_SYS_CTRL_GAIN = 0x3000;
        constexpr   int AD5560_SYS_CTRL_GAIN_OFFSET = 12;
        constexpr   int AD5560_SYS_CTRL_GAIN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AD5560_SYS_CTRL_FINGND = 0x800;
        constexpr   int AD5560_SYS_CTRL_FINGND_OFFSET = 11;
        constexpr   int AD5560_SYS_CTRL_FINGND_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AD5560_SYS_CTRL_CPO = 0x400;
        constexpr   int AD5560_SYS_CTRL_CPO_OFFSET = 10;
        constexpr   int AD5560_SYS_CTRL_CPO_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AD5560_SYS_CTRL_PD = 0x200;
        constexpr   int AD5560_SYS_CTRL_PD_OFFSET = 9;
        constexpr   int AD5560_SYS_CTRL_PD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AD5560_SYS_CTRL_LOAD = 0x180;
        constexpr   int AD5560_SYS_CTRL_LOAD_OFFSET = 7;
        constexpr   int AD5560_SYS_CTRL_LOAD_RESET = 0x0;
        // Definitions for AD5560_REGS::AD5560_DPS_REG1
        constexpr  XDB::REG_ADDR_TYPE AD5560_DPS_REG1 = 0x408;
        XDB__REG_STRING_TYPE  AD5560_DPS_REG1_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE AD5560_DPS_REG1_SW_INH_WE = 0x80000000;
        constexpr   int AD5560_DPS_REG1_SW_INH_WE_OFFSET = 31;
        constexpr   int AD5560_DPS_REG1_SW_INH_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AD5560_DPS_REG1_R14_WE = 0x40000000;
        constexpr   int AD5560_DPS_REG1_R14_WE_OFFSET = 30;
        constexpr   int AD5560_DPS_REG1_R14_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AD5560_DPS_REG1_I_WE = 0x38000000;
        constexpr   int AD5560_DPS_REG1_I_WE_OFFSET = 27;
        constexpr   int AD5560_DPS_REG1_I_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AD5560_DPS_REG1_CMP_WE = 0x6000000;
        constexpr   int AD5560_DPS_REG1_CMP_WE_OFFSET = 25;
        constexpr   int AD5560_DPS_REG1_CMP_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AD5560_DPS_REG1_ME_WE = 0x1e00000;
        constexpr   int AD5560_DPS_REG1_ME_WE_OFFSET = 21;
        constexpr   int AD5560_DPS_REG1_ME_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AD5560_DPS_REG1_CLEN_WE = 0x100000;
        constexpr   int AD5560_DPS_REG1_CLEN_WE_OFFSET = 20;
        constexpr   int AD5560_DPS_REG1_CLEN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AD5560_DPS_REG1_SW_INH = 0x8000;
        constexpr   int AD5560_DPS_REG1_SW_INH_OFFSET = 15;
        constexpr   int AD5560_DPS_REG1_SW_INH_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AD5560_DPS_REG1_R14 = 0x4000;
        constexpr   int AD5560_DPS_REG1_R14_OFFSET = 14;
        constexpr   int AD5560_DPS_REG1_R14_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AD5560_DPS_REG1_I = 0x3800;
        constexpr   int AD5560_DPS_REG1_I_OFFSET = 11;
        constexpr   int AD5560_DPS_REG1_I_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AD5560_DPS_REG1_CMP = 0x600;
        constexpr   int AD5560_DPS_REG1_CMP_OFFSET = 9;
        constexpr   int AD5560_DPS_REG1_CMP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AD5560_DPS_REG1_ME = 0x1e0;
        constexpr   int AD5560_DPS_REG1_ME_OFFSET = 5;
        constexpr   int AD5560_DPS_REG1_ME_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AD5560_DPS_REG1_CLEN = 0x10;
        constexpr   int AD5560_DPS_REG1_CLEN_OFFSET = 4;
        constexpr   int AD5560_DPS_REG1_CLEN_RESET = 0x0;
        // Definitions for AD5560_REGS::AD5560_DPS_REG2
        constexpr  XDB::REG_ADDR_TYPE AD5560_DPS_REG2 = 0x40c;
        XDB__REG_STRING_TYPE  AD5560_DPS_REG2_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE AD5560_DPS_REG2_SF0_WE = 0x80000000;
        constexpr   int AD5560_DPS_REG2_SF0_WE_OFFSET = 31;
        constexpr   int AD5560_DPS_REG2_SF0_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AD5560_DPS_REG2_SR_WE = 0x70000000;
        constexpr   int AD5560_DPS_REG2_SR_WE_OFFSET = 28;
        constexpr   int AD5560_DPS_REG2_SR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AD5560_DPS_REG2_GPO_WE = 0x8000000;
        constexpr   int AD5560_DPS_REG2_GPO_WE_OFFSET = 27;
        constexpr   int AD5560_DPS_REG2_GPO_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AD5560_DPS_REG2_SLAVE_WE = 0x6000000;
        constexpr   int AD5560_DPS_REG2_SLAVE_WE_OFFSET = 25;
        constexpr   int AD5560_DPS_REG2_SLAVE_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AD5560_DPS_REG2_INT10K_WE = 0x1000000;
        constexpr   int AD5560_DPS_REG2_INT10K_WE_OFFSET = 24;
        constexpr   int AD5560_DPS_REG2_INT10K_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AD5560_DPS_REG2_GUARD_WE = 0x800000;
        constexpr   int AD5560_DPS_REG2_GUARD_WE_OFFSET = 23;
        constexpr   int AD5560_DPS_REG2_GUARD_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AD5560_DPS_REG2_SF0 = 0x8000;
        constexpr   int AD5560_DPS_REG2_SF0_OFFSET = 15;
        constexpr   int AD5560_DPS_REG2_SF0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AD5560_DPS_REG2_SR = 0x7000;
        constexpr   int AD5560_DPS_REG2_SR_OFFSET = 12;
        constexpr   int AD5560_DPS_REG2_SR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AD5560_DPS_REG2_GPO = 0x800;
        constexpr   int AD5560_DPS_REG2_GPO_OFFSET = 11;
        constexpr   int AD5560_DPS_REG2_GPO_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AD5560_DPS_REG2_SLAVE = 0x600;
        constexpr   int AD5560_DPS_REG2_SLAVE_OFFSET = 9;
        constexpr   int AD5560_DPS_REG2_SLAVE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AD5560_DPS_REG2_INT10K = 0x100;
        constexpr   int AD5560_DPS_REG2_INT10K_OFFSET = 8;
        constexpr   int AD5560_DPS_REG2_INT10K_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AD5560_DPS_REG2_GUARD = 0x80;
        constexpr   int AD5560_DPS_REG2_GUARD_OFFSET = 7;
        constexpr   int AD5560_DPS_REG2_GUARD_RESET = 0x0;
        // Definitions for AD5560_REGS::AD5560_COMP_REG1
        constexpr  XDB::REG_ADDR_TYPE AD5560_COMP_REG1 = 0x410;
        XDB__REG_STRING_TYPE  AD5560_COMP_REG1_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE AD5560_COMP_REG1_CDUT_WE = 0xf0000000;
        constexpr   int AD5560_COMP_REG1_CDUT_WE_OFFSET = 28;
        constexpr   int AD5560_COMP_REG1_CDUT_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AD5560_COMP_REG1_ESR_WE = 0xf000000;
        constexpr   int AD5560_COMP_REG1_ESR_WE_OFFSET = 24;
        constexpr   int AD5560_COMP_REG1_ESR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AD5560_COMP_REG1_SAFEMODE_WE = 0x800000;
        constexpr   int AD5560_COMP_REG1_SAFEMODE_WE_OFFSET = 23;
        constexpr   int AD5560_COMP_REG1_SAFEMODE_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AD5560_COMP_REG1_CDUT = 0xf000;
        constexpr   int AD5560_COMP_REG1_CDUT_OFFSET = 12;
        constexpr   int AD5560_COMP_REG1_CDUT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AD5560_COMP_REG1_ESR = 0xf00;
        constexpr   int AD5560_COMP_REG1_ESR_OFFSET = 8;
        constexpr   int AD5560_COMP_REG1_ESR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AD5560_COMP_REG1_SAFEMODE = 0x80;
        constexpr   int AD5560_COMP_REG1_SAFEMODE_OFFSET = 7;
        constexpr   int AD5560_COMP_REG1_SAFEMODE_RESET = 0x0;
        // Definitions for AD5560_REGS::AD5560_COMP_REG2
        constexpr  XDB::REG_ADDR_TYPE AD5560_COMP_REG2 = 0x414;
        XDB__REG_STRING_TYPE  AD5560_COMP_REG2_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE AD5560_COMP_REG2_MC_WE = 0x80000000;
        constexpr   int AD5560_COMP_REG2_MC_WE_OFFSET = 31;
        constexpr   int AD5560_COMP_REG2_MC_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AD5560_COMP_REG2_RZ_WE = 0x70000000;
        constexpr   int AD5560_COMP_REG2_RZ_WE_OFFSET = 28;
        constexpr   int AD5560_COMP_REG2_RZ_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AD5560_COMP_REG2_RP_WE = 0xe000000;
        constexpr   int AD5560_COMP_REG2_RP_WE_OFFSET = 25;
        constexpr   int AD5560_COMP_REG2_RP_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AD5560_COMP_REG2_GM_WE = 0x1800000;
        constexpr   int AD5560_COMP_REG2_GM_WE_OFFSET = 23;
        constexpr   int AD5560_COMP_REG2_GM_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AD5560_COMP_REG2_CF_WE = 0x700000;
        constexpr   int AD5560_COMP_REG2_CF_WE_OFFSET = 20;
        constexpr   int AD5560_COMP_REG2_CF_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AD5560_COMP_REG2_CC3_WE = 0x80000;
        constexpr   int AD5560_COMP_REG2_CC3_WE_OFFSET = 19;
        constexpr   int AD5560_COMP_REG2_CC3_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AD5560_COMP_REG2_CC2_WE = 0x40000;
        constexpr   int AD5560_COMP_REG2_CC2_WE_OFFSET = 18;
        constexpr   int AD5560_COMP_REG2_CC2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AD5560_COMP_REG2_CC1_WE = 0x20000;
        constexpr   int AD5560_COMP_REG2_CC1_WE_OFFSET = 17;
        constexpr   int AD5560_COMP_REG2_CC1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AD5560_COMP_REG2_MC = 0x8000;
        constexpr   int AD5560_COMP_REG2_MC_OFFSET = 15;
        constexpr   int AD5560_COMP_REG2_MC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AD5560_COMP_REG2_RZ = 0x7000;
        constexpr   int AD5560_COMP_REG2_RZ_OFFSET = 12;
        constexpr   int AD5560_COMP_REG2_RZ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AD5560_COMP_REG2_RP = 0xe00;
        constexpr   int AD5560_COMP_REG2_RP_OFFSET = 9;
        constexpr   int AD5560_COMP_REG2_RP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AD5560_COMP_REG2_GM = 0x180;
        constexpr   int AD5560_COMP_REG2_GM_OFFSET = 7;
        constexpr   int AD5560_COMP_REG2_GM_RESET = 0x2;
        constexpr   XDB::REG_MASK_TYPE AD5560_COMP_REG2_CF = 0x70;
        constexpr   int AD5560_COMP_REG2_CF_OFFSET = 4;
        constexpr   int AD5560_COMP_REG2_CF_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE AD5560_COMP_REG2_CC3 = 0x8;
        constexpr   int AD5560_COMP_REG2_CC3_OFFSET = 3;
        constexpr   int AD5560_COMP_REG2_CC3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AD5560_COMP_REG2_CC2 = 0x4;
        constexpr   int AD5560_COMP_REG2_CC2_OFFSET = 2;
        constexpr   int AD5560_COMP_REG2_CC2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AD5560_COMP_REG2_CC1 = 0x2;
        constexpr   int AD5560_COMP_REG2_CC1_OFFSET = 1;
        constexpr   int AD5560_COMP_REG2_CC1_RESET = 0x0;
        // Definitions for AD5560_REGS::AD5560_DIAG_REG
        constexpr  XDB::REG_ADDR_TYPE AD5560_DIAG_REG = 0x41c;
        XDB__REG_STRING_TYPE  AD5560_DIAG_REG_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE AD5560_DIAG_REG_DIAG_WE = 0xf0000000;
        constexpr   int AD5560_DIAG_REG_DIAG_WE_OFFSET = 28;
        constexpr   int AD5560_DIAG_REG_DIAG_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AD5560_DIAG_REG_TSENSE_WE = 0xf800000;
        constexpr   int AD5560_DIAG_REG_TSENSE_WE_OFFSET = 23;
        constexpr   int AD5560_DIAG_REG_TSENSE_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AD5560_DIAG_REG_TESTFORCE_WE = 0x600000;
        constexpr   int AD5560_DIAG_REG_TESTFORCE_WE_OFFSET = 21;
        constexpr   int AD5560_DIAG_REG_TESTFORCE_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AD5560_DIAG_REG_DIAG = 0xf000;
        constexpr   int AD5560_DIAG_REG_DIAG_OFFSET = 12;
        constexpr   int AD5560_DIAG_REG_DIAG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AD5560_DIAG_REG_TSENSE = 0xf80;
        constexpr   int AD5560_DIAG_REG_TSENSE_OFFSET = 7;
        constexpr   int AD5560_DIAG_REG_TSENSE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AD5560_DIAG_REG_TESTFORCE = 0x60;
        constexpr   int AD5560_DIAG_REG_TESTFORCE_OFFSET = 5;
        constexpr   int AD5560_DIAG_REG_TESTFORCE_RESET = 0x0;
        // Definitions for AD5560_REGS::AD5560_FIN_DAC_X1
        constexpr  XDB::REG_ADDR_TYPE AD5560_FIN_DAC_X1 = 0x420;
        XDB__REG_STRING_TYPE  AD5560_FIN_DAC_X1_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE AD5560_FIN_DAC_X1_VAL = 0xffff;
        constexpr   int AD5560_FIN_DAC_X1_VAL_OFFSET = 0;
        constexpr   int AD5560_FIN_DAC_X1_VAL_RESET = 0x8000;
        // Definitions for AD5560_REGS::AD5560_FIN_DAC_M
        constexpr  XDB::REG_ADDR_TYPE AD5560_FIN_DAC_M = 0x424;
        XDB__REG_STRING_TYPE  AD5560_FIN_DAC_M_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE AD5560_FIN_DAC_M_VAL = 0xffff;
        constexpr   int AD5560_FIN_DAC_M_VAL_OFFSET = 0;
        constexpr   int AD5560_FIN_DAC_M_VAL_RESET = 0xffff;
        // Definitions for AD5560_REGS::AD5560_FIN_DAC_C
        constexpr  XDB::REG_ADDR_TYPE AD5560_FIN_DAC_C = 0x428;
        XDB__REG_STRING_TYPE  AD5560_FIN_DAC_C_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE AD5560_FIN_DAC_C_VAL = 0xffff;
        constexpr   int AD5560_FIN_DAC_C_VAL_OFFSET = 0;
        constexpr   int AD5560_FIN_DAC_C_VAL_RESET = 0x8000;
        // Definitions for AD5560_REGS::AD5560_OFFSET_DAC_X
        constexpr  XDB::REG_ADDR_TYPE AD5560_OFFSET_DAC_X = 0x42c;
        XDB__REG_STRING_TYPE  AD5560_OFFSET_DAC_X_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE AD5560_OFFSET_DAC_X_VAL = 0xffff;
        constexpr   int AD5560_OFFSET_DAC_X_VAL_OFFSET = 0;
        constexpr   int AD5560_OFFSET_DAC_X_VAL_RESET = 0x8000;
        // Definitions for AD5560_REGS::AD5560_OSD_DAC_X
        constexpr  XDB::REG_ADDR_TYPE AD5560_OSD_DAC_X = 0x430;
        XDB__REG_STRING_TYPE  AD5560_OSD_DAC_X_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE AD5560_OSD_DAC_X_VAL = 0xffff;
        constexpr   int AD5560_OSD_DAC_X_VAL_OFFSET = 0;
        constexpr   int AD5560_OSD_DAC_X_VAL_RESET = 0x1fff;
        // Definitions for AD5560_REGS::AD5560_CLL_DAC_X1
        constexpr  XDB::REG_ADDR_TYPE AD5560_CLL_DAC_X1 = 0x434;
        XDB__REG_STRING_TYPE  AD5560_CLL_DAC_X1_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE AD5560_CLL_DAC_X1_VAL = 0xffff;
        constexpr   int AD5560_CLL_DAC_X1_VAL_OFFSET = 0;
        constexpr   int AD5560_CLL_DAC_X1_VAL_RESET = 0x0;
        // Definitions for AD5560_REGS::AD5560_CLL_DAC_M
        constexpr  XDB::REG_ADDR_TYPE AD5560_CLL_DAC_M = 0x438;
        XDB__REG_STRING_TYPE  AD5560_CLL_DAC_M_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE AD5560_CLL_DAC_M_VAL = 0xffff;
        constexpr   int AD5560_CLL_DAC_M_VAL_OFFSET = 0;
        constexpr   int AD5560_CLL_DAC_M_VAL_RESET = 0xffff;
        // Definitions for AD5560_REGS::AD5560_CLL_DAC_C
        constexpr  XDB::REG_ADDR_TYPE AD5560_CLL_DAC_C = 0x43c;
        XDB__REG_STRING_TYPE  AD5560_CLL_DAC_C_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE AD5560_CLL_DAC_C_VAL = 0xffff;
        constexpr   int AD5560_CLL_DAC_C_VAL_OFFSET = 0;
        constexpr   int AD5560_CLL_DAC_C_VAL_RESET = 0x8000;
        // Definitions for AD5560_REGS::AD5560_CLH_DAC_X1
        constexpr  XDB::REG_ADDR_TYPE AD5560_CLH_DAC_X1 = 0x440;
        XDB__REG_STRING_TYPE  AD5560_CLH_DAC_X1_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE AD5560_CLH_DAC_X1_VAL = 0xffff;
        constexpr   int AD5560_CLH_DAC_X1_VAL_OFFSET = 0;
        constexpr   int AD5560_CLH_DAC_X1_VAL_RESET = 0xffff;
        // Definitions for AD5560_REGS::AD5560_CLH_DAC_M
        constexpr  XDB::REG_ADDR_TYPE AD5560_CLH_DAC_M = 0x444;
        XDB__REG_STRING_TYPE  AD5560_CLH_DAC_M_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE AD5560_CLH_DAC_M_VAL = 0xffff;
        constexpr   int AD5560_CLH_DAC_M_VAL_OFFSET = 0;
        constexpr   int AD5560_CLH_DAC_M_VAL_RESET = 0xffff;
        // Definitions for AD5560_REGS::AD5560_CLH_DAC_C
        constexpr  XDB::REG_ADDR_TYPE AD5560_CLH_DAC_C = 0x448;
        XDB__REG_STRING_TYPE  AD5560_CLH_DAC_C_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE AD5560_CLH_DAC_C_VAL = 0xffff;
        constexpr   int AD5560_CLH_DAC_C_VAL_OFFSET = 0;
        constexpr   int AD5560_CLH_DAC_C_VAL_RESET = 0x8000;
        // Definitions for AD5560_REGS::AD5560_CPL_DAC_X1_5UA
        constexpr  XDB::REG_ADDR_TYPE AD5560_CPL_DAC_X1_5UA = 0x44c;
        XDB__REG_STRING_TYPE  AD5560_CPL_DAC_X1_5UA_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE AD5560_CPL_DAC_X1_5UA_VAL = 0xffff;
        constexpr   int AD5560_CPL_DAC_X1_5UA_VAL_OFFSET = 0;
        constexpr   int AD5560_CPL_DAC_X1_5UA_VAL_RESET = 0x0;
        // Definitions for AD5560_REGS::AD5560_CPL_DAC_M_5UA
        constexpr  XDB::REG_ADDR_TYPE AD5560_CPL_DAC_M_5UA = 0x450;
        XDB__REG_STRING_TYPE  AD5560_CPL_DAC_M_5UA_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE AD5560_CPL_DAC_M_5UA_VAL = 0xffff;
        constexpr   int AD5560_CPL_DAC_M_5UA_VAL_OFFSET = 0;
        constexpr   int AD5560_CPL_DAC_M_5UA_VAL_RESET = 0xffff;
        // Definitions for AD5560_REGS::AD5560_CPL_DAC_C_5UA
        constexpr  XDB::REG_ADDR_TYPE AD5560_CPL_DAC_C_5UA = 0x454;
        XDB__REG_STRING_TYPE  AD5560_CPL_DAC_C_5UA_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE AD5560_CPL_DAC_C_5UA_VAL = 0xffff;
        constexpr   int AD5560_CPL_DAC_C_5UA_VAL_OFFSET = 0;
        constexpr   int AD5560_CPL_DAC_C_5UA_VAL_RESET = 0x8000;
        // Definitions for AD5560_REGS::AD5560_CPL_DAC_X1_25UA
        constexpr  XDB::REG_ADDR_TYPE AD5560_CPL_DAC_X1_25UA = 0x458;
        XDB__REG_STRING_TYPE  AD5560_CPL_DAC_X1_25UA_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE AD5560_CPL_DAC_X1_25UA_VAL = 0xffff;
        constexpr   int AD5560_CPL_DAC_X1_25UA_VAL_OFFSET = 0;
        constexpr   int AD5560_CPL_DAC_X1_25UA_VAL_RESET = 0x0;
        // Definitions for AD5560_REGS::AD5560_CPL_DAC_M_25UA
        constexpr  XDB::REG_ADDR_TYPE AD5560_CPL_DAC_M_25UA = 0x45c;
        XDB__REG_STRING_TYPE  AD5560_CPL_DAC_M_25UA_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE AD5560_CPL_DAC_M_25UA_VAL = 0xffff;
        constexpr   int AD5560_CPL_DAC_M_25UA_VAL_OFFSET = 0;
        constexpr   int AD5560_CPL_DAC_M_25UA_VAL_RESET = 0xffff;
        // Definitions for AD5560_REGS::AD5560_CPL_DAC_C_25UA
        constexpr  XDB::REG_ADDR_TYPE AD5560_CPL_DAC_C_25UA = 0x460;
        XDB__REG_STRING_TYPE  AD5560_CPL_DAC_C_25UA_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE AD5560_CPL_DAC_C_25UA_VAL = 0xffff;
        constexpr   int AD5560_CPL_DAC_C_25UA_VAL_OFFSET = 0;
        constexpr   int AD5560_CPL_DAC_C_25UA_VAL_RESET = 0x8000;
        // Definitions for AD5560_REGS::AD5560_CPL_DAC_X1_250UA
        constexpr  XDB::REG_ADDR_TYPE AD5560_CPL_DAC_X1_250UA = 0x464;
        XDB__REG_STRING_TYPE  AD5560_CPL_DAC_X1_250UA_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE AD5560_CPL_DAC_X1_250UA_VAL = 0xffff;
        constexpr   int AD5560_CPL_DAC_X1_250UA_VAL_OFFSET = 0;
        constexpr   int AD5560_CPL_DAC_X1_250UA_VAL_RESET = 0x0;
        // Definitions for AD5560_REGS::AD5560_CPL_DAC_M_250UA
        constexpr  XDB::REG_ADDR_TYPE AD5560_CPL_DAC_M_250UA = 0x468;
        XDB__REG_STRING_TYPE  AD5560_CPL_DAC_M_250UA_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE AD5560_CPL_DAC_M_250UA_VAL = 0xffff;
        constexpr   int AD5560_CPL_DAC_M_250UA_VAL_OFFSET = 0;
        constexpr   int AD5560_CPL_DAC_M_250UA_VAL_RESET = 0xffff;
        // Definitions for AD5560_REGS::AD5560_CPL_DAC_C_250UA
        constexpr  XDB::REG_ADDR_TYPE AD5560_CPL_DAC_C_250UA = 0x46c;
        XDB__REG_STRING_TYPE  AD5560_CPL_DAC_C_250UA_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE AD5560_CPL_DAC_C_250UA_VAL = 0xffff;
        constexpr   int AD5560_CPL_DAC_C_250UA_VAL_OFFSET = 0;
        constexpr   int AD5560_CPL_DAC_C_250UA_VAL_RESET = 0x8000;
        // Definitions for AD5560_REGS::AD5560_CPL_DAC_X1_2_5MA
        constexpr  XDB::REG_ADDR_TYPE AD5560_CPL_DAC_X1_2_5MA = 0x470;
        XDB__REG_STRING_TYPE  AD5560_CPL_DAC_X1_2_5MA_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE AD5560_CPL_DAC_X1_2_5MA_VAL = 0xffff;
        constexpr   int AD5560_CPL_DAC_X1_2_5MA_VAL_OFFSET = 0;
        constexpr   int AD5560_CPL_DAC_X1_2_5MA_VAL_RESET = 0x0;
        // Definitions for AD5560_REGS::AD5560_CPL_DAC_M_2_5MA
        constexpr  XDB::REG_ADDR_TYPE AD5560_CPL_DAC_M_2_5MA = 0x474;
        XDB__REG_STRING_TYPE  AD5560_CPL_DAC_M_2_5MA_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE AD5560_CPL_DAC_M_2_5MA_VAL = 0xffff;
        constexpr   int AD5560_CPL_DAC_M_2_5MA_VAL_OFFSET = 0;
        constexpr   int AD5560_CPL_DAC_M_2_5MA_VAL_RESET = 0xffff;
        // Definitions for AD5560_REGS::AD5560_CPL_DAC_C_2_5MA
        constexpr  XDB::REG_ADDR_TYPE AD5560_CPL_DAC_C_2_5MA = 0x478;
        XDB__REG_STRING_TYPE  AD5560_CPL_DAC_C_2_5MA_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE AD5560_CPL_DAC_C_2_5MA_VAL = 0xffff;
        constexpr   int AD5560_CPL_DAC_C_2_5MA_VAL_OFFSET = 0;
        constexpr   int AD5560_CPL_DAC_C_2_5MA_VAL_RESET = 0x8000;
        // Definitions for AD5560_REGS::AD5560_CPL_DAC_X1_25MA
        constexpr  XDB::REG_ADDR_TYPE AD5560_CPL_DAC_X1_25MA = 0x47c;
        XDB__REG_STRING_TYPE  AD5560_CPL_DAC_X1_25MA_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE AD5560_CPL_DAC_X1_25MA_VAL = 0xffff;
        constexpr   int AD5560_CPL_DAC_X1_25MA_VAL_OFFSET = 0;
        constexpr   int AD5560_CPL_DAC_X1_25MA_VAL_RESET = 0x0;
        // Definitions for AD5560_REGS::AD5560_CPL_DAC_M_25MA
        constexpr  XDB::REG_ADDR_TYPE AD5560_CPL_DAC_M_25MA = 0x480;
        XDB__REG_STRING_TYPE  AD5560_CPL_DAC_M_25MA_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE AD5560_CPL_DAC_M_25MA_VAL = 0xffff;
        constexpr   int AD5560_CPL_DAC_M_25MA_VAL_OFFSET = 0;
        constexpr   int AD5560_CPL_DAC_M_25MA_VAL_RESET = 0xffff;
        // Definitions for AD5560_REGS::AD5560_CPL_DAC_C_25MA
        constexpr  XDB::REG_ADDR_TYPE AD5560_CPL_DAC_C_25MA = 0x484;
        XDB__REG_STRING_TYPE  AD5560_CPL_DAC_C_25MA_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE AD5560_CPL_DAC_C_25MA_VAL = 0xffff;
        constexpr   int AD5560_CPL_DAC_C_25MA_VAL_OFFSET = 0;
        constexpr   int AD5560_CPL_DAC_C_25MA_VAL_RESET = 0x8000;
        // Definitions for AD5560_REGS::AD5560_CPL_DAC_X1_EXT_R2
        constexpr  XDB::REG_ADDR_TYPE AD5560_CPL_DAC_X1_EXT_R2 = 0x488;
        XDB__REG_STRING_TYPE  AD5560_CPL_DAC_X1_EXT_R2_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE AD5560_CPL_DAC_X1_EXT_R2_VAL = 0xffff;
        constexpr   int AD5560_CPL_DAC_X1_EXT_R2_VAL_OFFSET = 0;
        constexpr   int AD5560_CPL_DAC_X1_EXT_R2_VAL_RESET = 0x0;
        // Definitions for AD5560_REGS::AD5560_CPL_DAC_M_EXT_R2
        constexpr  XDB::REG_ADDR_TYPE AD5560_CPL_DAC_M_EXT_R2 = 0x48c;
        XDB__REG_STRING_TYPE  AD5560_CPL_DAC_M_EXT_R2_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE AD5560_CPL_DAC_M_EXT_R2_VAL = 0xffff;
        constexpr   int AD5560_CPL_DAC_M_EXT_R2_VAL_OFFSET = 0;
        constexpr   int AD5560_CPL_DAC_M_EXT_R2_VAL_RESET = 0xffff;
        // Definitions for AD5560_REGS::AD5560_CPL_DAC_C_EXT_R2
        constexpr  XDB::REG_ADDR_TYPE AD5560_CPL_DAC_C_EXT_R2 = 0x490;
        XDB__REG_STRING_TYPE  AD5560_CPL_DAC_C_EXT_R2_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE AD5560_CPL_DAC_C_EXT_R2_VAL = 0xffff;
        constexpr   int AD5560_CPL_DAC_C_EXT_R2_VAL_OFFSET = 0;
        constexpr   int AD5560_CPL_DAC_C_EXT_R2_VAL_RESET = 0x8000;
        // Definitions for AD5560_REGS::AD5560_CPL_DAC_X1_EXT_R1
        constexpr  XDB::REG_ADDR_TYPE AD5560_CPL_DAC_X1_EXT_R1 = 0x494;
        XDB__REG_STRING_TYPE  AD5560_CPL_DAC_X1_EXT_R1_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE AD5560_CPL_DAC_X1_EXT_R1_VAL = 0xffff;
        constexpr   int AD5560_CPL_DAC_X1_EXT_R1_VAL_OFFSET = 0;
        constexpr   int AD5560_CPL_DAC_X1_EXT_R1_VAL_RESET = 0x0;
        // Definitions for AD5560_REGS::AD5560_CPL_DAC_M_EXT_R1
        constexpr  XDB::REG_ADDR_TYPE AD5560_CPL_DAC_M_EXT_R1 = 0x498;
        XDB__REG_STRING_TYPE  AD5560_CPL_DAC_M_EXT_R1_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE AD5560_CPL_DAC_M_EXT_R1_VAL = 0xffff;
        constexpr   int AD5560_CPL_DAC_M_EXT_R1_VAL_OFFSET = 0;
        constexpr   int AD5560_CPL_DAC_M_EXT_R1_VAL_RESET = 0xffff;
        // Definitions for AD5560_REGS::AD5560_CPL_DAC_C_EXT_R1
        constexpr  XDB::REG_ADDR_TYPE AD5560_CPL_DAC_C_EXT_R1 = 0x49c;
        XDB__REG_STRING_TYPE  AD5560_CPL_DAC_C_EXT_R1_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE AD5560_CPL_DAC_C_EXT_R1_VAL = 0xffff;
        constexpr   int AD5560_CPL_DAC_C_EXT_R1_VAL_OFFSET = 0;
        constexpr   int AD5560_CPL_DAC_C_EXT_R1_VAL_RESET = 0x8000;
        // Definitions for AD5560_REGS::AD5560_CPH_DAC_X1_5UA
        constexpr  XDB::REG_ADDR_TYPE AD5560_CPH_DAC_X1_5UA = 0x4a0;
        XDB__REG_STRING_TYPE  AD5560_CPH_DAC_X1_5UA_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE AD5560_CPH_DAC_X1_5UA_VAL = 0xffff;
        constexpr   int AD5560_CPH_DAC_X1_5UA_VAL_OFFSET = 0;
        constexpr   int AD5560_CPH_DAC_X1_5UA_VAL_RESET = 0x0;
        // Definitions for AD5560_REGS::AD5560_CPH_DAC_M_5UA
        constexpr  XDB::REG_ADDR_TYPE AD5560_CPH_DAC_M_5UA = 0x4a4;
        XDB__REG_STRING_TYPE  AD5560_CPH_DAC_M_5UA_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE AD5560_CPH_DAC_M_5UA_VAL = 0xffff;
        constexpr   int AD5560_CPH_DAC_M_5UA_VAL_OFFSET = 0;
        constexpr   int AD5560_CPH_DAC_M_5UA_VAL_RESET = 0xffff;
        // Definitions for AD5560_REGS::AD5560_CPH_DAC_C_5UA
        constexpr  XDB::REG_ADDR_TYPE AD5560_CPH_DAC_C_5UA = 0x4a8;
        XDB__REG_STRING_TYPE  AD5560_CPH_DAC_C_5UA_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE AD5560_CPH_DAC_C_5UA_VAL = 0xffff;
        constexpr   int AD5560_CPH_DAC_C_5UA_VAL_OFFSET = 0;
        constexpr   int AD5560_CPH_DAC_C_5UA_VAL_RESET = 0x8000;
        // Definitions for AD5560_REGS::AD5560_CPH_DAC_X1_25UA
        constexpr  XDB::REG_ADDR_TYPE AD5560_CPH_DAC_X1_25UA = 0x4ac;
        XDB__REG_STRING_TYPE  AD5560_CPH_DAC_X1_25UA_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE AD5560_CPH_DAC_X1_25UA_VAL = 0xffff;
        constexpr   int AD5560_CPH_DAC_X1_25UA_VAL_OFFSET = 0;
        constexpr   int AD5560_CPH_DAC_X1_25UA_VAL_RESET = 0x0;
        // Definitions for AD5560_REGS::AD5560_CPH_DAC_M_25UA
        constexpr  XDB::REG_ADDR_TYPE AD5560_CPH_DAC_M_25UA = 0x4b0;
        XDB__REG_STRING_TYPE  AD5560_CPH_DAC_M_25UA_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE AD5560_CPH_DAC_M_25UA_VAL = 0xffff;
        constexpr   int AD5560_CPH_DAC_M_25UA_VAL_OFFSET = 0;
        constexpr   int AD5560_CPH_DAC_M_25UA_VAL_RESET = 0xffff;
        // Definitions for AD5560_REGS::AD5560_CPH_DAC_C_25UA
        constexpr  XDB::REG_ADDR_TYPE AD5560_CPH_DAC_C_25UA = 0x4b4;
        XDB__REG_STRING_TYPE  AD5560_CPH_DAC_C_25UA_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE AD5560_CPH_DAC_C_25UA_VAL = 0xffff;
        constexpr   int AD5560_CPH_DAC_C_25UA_VAL_OFFSET = 0;
        constexpr   int AD5560_CPH_DAC_C_25UA_VAL_RESET = 0x8000;
        // Definitions for AD5560_REGS::AD5560_CPH_DAC_X1_250UA
        constexpr  XDB::REG_ADDR_TYPE AD5560_CPH_DAC_X1_250UA = 0x4b8;
        XDB__REG_STRING_TYPE  AD5560_CPH_DAC_X1_250UA_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE AD5560_CPH_DAC_X1_250UA_VAL = 0xffff;
        constexpr   int AD5560_CPH_DAC_X1_250UA_VAL_OFFSET = 0;
        constexpr   int AD5560_CPH_DAC_X1_250UA_VAL_RESET = 0x0;
        // Definitions for AD5560_REGS::AD5560_CPH_DAC_M_250UA
        constexpr  XDB::REG_ADDR_TYPE AD5560_CPH_DAC_M_250UA = 0x4bc;
        XDB__REG_STRING_TYPE  AD5560_CPH_DAC_M_250UA_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE AD5560_CPH_DAC_M_250UA_VAL = 0xffff;
        constexpr   int AD5560_CPH_DAC_M_250UA_VAL_OFFSET = 0;
        constexpr   int AD5560_CPH_DAC_M_250UA_VAL_RESET = 0xffff;
        // Definitions for AD5560_REGS::AD5560_CPH_DAC_C_250UA
        constexpr  XDB::REG_ADDR_TYPE AD5560_CPH_DAC_C_250UA = 0x4c0;
        XDB__REG_STRING_TYPE  AD5560_CPH_DAC_C_250UA_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE AD5560_CPH_DAC_C_250UA_VAL = 0xffff;
        constexpr   int AD5560_CPH_DAC_C_250UA_VAL_OFFSET = 0;
        constexpr   int AD5560_CPH_DAC_C_250UA_VAL_RESET = 0x8000;
        // Definitions for AD5560_REGS::AD5560_CPH_DAC_X1_2_5MA
        constexpr  XDB::REG_ADDR_TYPE AD5560_CPH_DAC_X1_2_5MA = 0x4c4;
        XDB__REG_STRING_TYPE  AD5560_CPH_DAC_X1_2_5MA_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE AD5560_CPH_DAC_X1_2_5MA_VAL = 0xffff;
        constexpr   int AD5560_CPH_DAC_X1_2_5MA_VAL_OFFSET = 0;
        constexpr   int AD5560_CPH_DAC_X1_2_5MA_VAL_RESET = 0x0;
        // Definitions for AD5560_REGS::AD5560_CPH_DAC_M_2_5MA
        constexpr  XDB::REG_ADDR_TYPE AD5560_CPH_DAC_M_2_5MA = 0x4c8;
        XDB__REG_STRING_TYPE  AD5560_CPH_DAC_M_2_5MA_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE AD5560_CPH_DAC_M_2_5MA_VAL = 0xffff;
        constexpr   int AD5560_CPH_DAC_M_2_5MA_VAL_OFFSET = 0;
        constexpr   int AD5560_CPH_DAC_M_2_5MA_VAL_RESET = 0xffff;
        // Definitions for AD5560_REGS::AD5560_CPH_DAC_C_2_5MA
        constexpr  XDB::REG_ADDR_TYPE AD5560_CPH_DAC_C_2_5MA = 0x4cc;
        XDB__REG_STRING_TYPE  AD5560_CPH_DAC_C_2_5MA_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE AD5560_CPH_DAC_C_2_5MA_VAL = 0xffff;
        constexpr   int AD5560_CPH_DAC_C_2_5MA_VAL_OFFSET = 0;
        constexpr   int AD5560_CPH_DAC_C_2_5MA_VAL_RESET = 0x8000;
        // Definitions for AD5560_REGS::AD5560_CPH_DAC_X1_25MA
        constexpr  XDB::REG_ADDR_TYPE AD5560_CPH_DAC_X1_25MA = 0x4d0;
        XDB__REG_STRING_TYPE  AD5560_CPH_DAC_X1_25MA_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE AD5560_CPH_DAC_X1_25MA_VAL = 0xffff;
        constexpr   int AD5560_CPH_DAC_X1_25MA_VAL_OFFSET = 0;
        constexpr   int AD5560_CPH_DAC_X1_25MA_VAL_RESET = 0x0;
        // Definitions for AD5560_REGS::AD5560_CPH_DAC_M_25MA
        constexpr  XDB::REG_ADDR_TYPE AD5560_CPH_DAC_M_25MA = 0x4d4;
        XDB__REG_STRING_TYPE  AD5560_CPH_DAC_M_25MA_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE AD5560_CPH_DAC_M_25MA_VAL = 0xffff;
        constexpr   int AD5560_CPH_DAC_M_25MA_VAL_OFFSET = 0;
        constexpr   int AD5560_CPH_DAC_M_25MA_VAL_RESET = 0xffff;
        // Definitions for AD5560_REGS::AD5560_CPH_DAC_C_25MA
        constexpr  XDB::REG_ADDR_TYPE AD5560_CPH_DAC_C_25MA = 0x4d8;
        XDB__REG_STRING_TYPE  AD5560_CPH_DAC_C_25MA_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE AD5560_CPH_DAC_C_25MA_VAL = 0xffff;
        constexpr   int AD5560_CPH_DAC_C_25MA_VAL_OFFSET = 0;
        constexpr   int AD5560_CPH_DAC_C_25MA_VAL_RESET = 0x8000;
        // Definitions for AD5560_REGS::AD5560_CPH_DAC_X1_EXT_R2
        constexpr  XDB::REG_ADDR_TYPE AD5560_CPH_DAC_X1_EXT_R2 = 0x4dc;
        XDB__REG_STRING_TYPE  AD5560_CPH_DAC_X1_EXT_R2_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE AD5560_CPH_DAC_X1_EXT_R2_VAL = 0xffff;
        constexpr   int AD5560_CPH_DAC_X1_EXT_R2_VAL_OFFSET = 0;
        constexpr   int AD5560_CPH_DAC_X1_EXT_R2_VAL_RESET = 0x0;
        // Definitions for AD5560_REGS::AD5560_CPH_DAC_M_EXT_R2
        constexpr  XDB::REG_ADDR_TYPE AD5560_CPH_DAC_M_EXT_R2 = 0x4e0;
        XDB__REG_STRING_TYPE  AD5560_CPH_DAC_M_EXT_R2_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE AD5560_CPH_DAC_M_EXT_R2_VAL = 0xffff;
        constexpr   int AD5560_CPH_DAC_M_EXT_R2_VAL_OFFSET = 0;
        constexpr   int AD5560_CPH_DAC_M_EXT_R2_VAL_RESET = 0xffff;
        // Definitions for AD5560_REGS::AD5560_CPH_DAC_C_EXT_R2
        constexpr  XDB::REG_ADDR_TYPE AD5560_CPH_DAC_C_EXT_R2 = 0x4e4;
        XDB__REG_STRING_TYPE  AD5560_CPH_DAC_C_EXT_R2_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE AD5560_CPH_DAC_C_EXT_R2_VAL = 0xffff;
        constexpr   int AD5560_CPH_DAC_C_EXT_R2_VAL_OFFSET = 0;
        constexpr   int AD5560_CPH_DAC_C_EXT_R2_VAL_RESET = 0x8000;
        // Definitions for AD5560_REGS::AD5560_CPH_DAC_X1_EXT_R1
        constexpr  XDB::REG_ADDR_TYPE AD5560_CPH_DAC_X1_EXT_R1 = 0x4e8;
        XDB__REG_STRING_TYPE  AD5560_CPH_DAC_X1_EXT_R1_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE AD5560_CPH_DAC_X1_EXT_R1_VAL = 0xffff;
        constexpr   int AD5560_CPH_DAC_X1_EXT_R1_VAL_OFFSET = 0;
        constexpr   int AD5560_CPH_DAC_X1_EXT_R1_VAL_RESET = 0x0;
        // Definitions for AD5560_REGS::AD5560_CPH_DAC_M_EXT_R1
        constexpr  XDB::REG_ADDR_TYPE AD5560_CPH_DAC_M_EXT_R1 = 0x4ec;
        XDB__REG_STRING_TYPE  AD5560_CPH_DAC_M_EXT_R1_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE AD5560_CPH_DAC_M_EXT_R1_VAL = 0xffff;
        constexpr   int AD5560_CPH_DAC_M_EXT_R1_VAL_OFFSET = 0;
        constexpr   int AD5560_CPH_DAC_M_EXT_R1_VAL_RESET = 0xffff;
        // Definitions for AD5560_REGS::AD5560_CPH_DAC_C_EXT_R1
        constexpr  XDB::REG_ADDR_TYPE AD5560_CPH_DAC_C_EXT_R1 = 0x4f0;
        XDB__REG_STRING_TYPE  AD5560_CPH_DAC_C_EXT_R1_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE AD5560_CPH_DAC_C_EXT_R1_VAL = 0xffff;
        constexpr   int AD5560_CPH_DAC_C_EXT_R1_VAL_OFFSET = 0;
        constexpr   int AD5560_CPH_DAC_C_EXT_R1_VAL_RESET = 0x8000;
        // Definitions for AD5560_REGS::AD5560_CPL_DAC_X1
        constexpr  XDB::REG_ADDR_TYPE AD5560_CPL_DAC_X1 = 0x514;
        XDB__REG_STRING_TYPE  AD5560_CPL_DAC_X1_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE AD5560_CPL_DAC_X1_VAL = 0xffff;
        constexpr   int AD5560_CPL_DAC_X1_VAL_OFFSET = 0;
        constexpr   int AD5560_CPL_DAC_X1_VAL_RESET = 0x0;
        // Definitions for AD5560_REGS::AD5560_CPL_DAC_M
        constexpr  XDB::REG_ADDR_TYPE AD5560_CPL_DAC_M = 0x518;
        XDB__REG_STRING_TYPE  AD5560_CPL_DAC_M_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE AD5560_CPL_DAC_M_VAL = 0xffff;
        constexpr   int AD5560_CPL_DAC_M_VAL_OFFSET = 0;
        constexpr   int AD5560_CPL_DAC_M_VAL_RESET = 0xffff;
        // Definitions for AD5560_REGS::AD5560_CPL_DAC_C
        constexpr  XDB::REG_ADDR_TYPE AD5560_CPL_DAC_C = 0x51c;
        XDB__REG_STRING_TYPE  AD5560_CPL_DAC_C_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE AD5560_CPL_DAC_C_VAL = 0xffff;
        constexpr   int AD5560_CPL_DAC_C_VAL_OFFSET = 0;
        constexpr   int AD5560_CPL_DAC_C_VAL_RESET = 0x8000;
        // Definitions for AD5560_REGS::AD5560_CPH_DAC_X1
        constexpr  XDB::REG_ADDR_TYPE AD5560_CPH_DAC_X1 = 0x520;
        XDB__REG_STRING_TYPE  AD5560_CPH_DAC_X1_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE AD5560_CPH_DAC_X1_VAL = 0xffff;
        constexpr   int AD5560_CPH_DAC_X1_VAL_OFFSET = 0;
        constexpr   int AD5560_CPH_DAC_X1_VAL_RESET = 0x0;
        // Definitions for AD5560_REGS::AD5560_CPH_DAC_M
        constexpr  XDB::REG_ADDR_TYPE AD5560_CPH_DAC_M = 0x524;
        XDB__REG_STRING_TYPE  AD5560_CPH_DAC_M_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE AD5560_CPH_DAC_M_VAL = 0xffff;
        constexpr   int AD5560_CPH_DAC_M_VAL_OFFSET = 0;
        constexpr   int AD5560_CPH_DAC_M_VAL_RESET = 0xffff;
        // Definitions for AD5560_REGS::AD5560_CPH_DAC_C
        constexpr  XDB::REG_ADDR_TYPE AD5560_CPH_DAC_C = 0x528;
        XDB__REG_STRING_TYPE  AD5560_CPH_DAC_C_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE AD5560_CPH_DAC_C_VAL = 0xffff;
        constexpr   int AD5560_CPH_DAC_C_VAL_OFFSET = 0;
        constexpr   int AD5560_CPH_DAC_C_VAL_RESET = 0x8000;
        // Definitions for AD5560_REGS::AD5560_DGS_DAC
        constexpr  XDB::REG_ADDR_TYPE AD5560_DGS_DAC = 0x4f4;
        XDB__REG_STRING_TYPE  AD5560_DGS_DAC_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE AD5560_DGS_DAC_VAL = 0xffff;
        constexpr   int AD5560_DGS_DAC_VAL_OFFSET = 0;
        constexpr   int AD5560_DGS_DAC_VAL_RESET = 0x3333;
        // Definitions for AD5560_REGS::AD5560_RAMP_END_CODE
        constexpr  XDB::REG_ADDR_TYPE AD5560_RAMP_END_CODE = 0x4f8;
        XDB__REG_STRING_TYPE  AD5560_RAMP_END_CODE_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE AD5560_RAMP_END_CODE_VAL = 0xffff;
        constexpr   int AD5560_RAMP_END_CODE_VAL_OFFSET = 0;
        constexpr   int AD5560_RAMP_END_CODE_VAL_RESET = 0x0;
        // Definitions for AD5560_REGS::AD5560_RAMP_STEP_SIZE
        constexpr  XDB::REG_ADDR_TYPE AD5560_RAMP_STEP_SIZE = 0x4fc;
        XDB__REG_STRING_TYPE  AD5560_RAMP_STEP_SIZE_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE AD5560_RAMP_STEP_SIZE_VAL = 0xffff;
        constexpr   int AD5560_RAMP_STEP_SIZE_VAL_OFFSET = 0;
        constexpr   int AD5560_RAMP_STEP_SIZE_VAL_RESET = 0x1;
        // Definitions for AD5560_REGS::AD5560_RCLK_DIV
        constexpr  XDB::REG_ADDR_TYPE AD5560_RCLK_DIV = 0x500;
        XDB__REG_STRING_TYPE  AD5560_RCLK_DIV_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE AD5560_RCLK_DIV_VAL = 0xffff;
        constexpr   int AD5560_RCLK_DIV_VAL_OFFSET = 0;
        constexpr   int AD5560_RCLK_DIV_VAL_RESET = 0x1;
        // Definitions for AD5560_REGS::AD5560_ENABLE_RAMP
        constexpr  XDB::REG_ADDR_TYPE AD5560_ENABLE_RAMP = 0x504;
        XDB__REG_STRING_TYPE  AD5560_ENABLE_RAMP_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE AD5560_ENABLE_RAMP_VAL = 0xffff;
        constexpr   int AD5560_ENABLE_RAMP_VAL_OFFSET = 0;
        constexpr   int AD5560_ENABLE_RAMP_VAL_RESET = 0x0;
        // Definitions for AD5560_REGS::AD5560_INT_RAMP
        constexpr  XDB::REG_ADDR_TYPE AD5560_INT_RAMP = 0x508;
        XDB__REG_STRING_TYPE  AD5560_INT_RAMP_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE AD5560_INT_RAMP_VAL = 0xffff;
        constexpr   int AD5560_INT_RAMP_VAL_OFFSET = 0;
        constexpr   int AD5560_INT_RAMP_VAL_RESET = 0x0;
        // Definitions for AD5560_REGS::SWITCH_CONTROL
        constexpr  XDB::REG_ADDR_TYPE SWITCH_CONTROL = 0x56c;
        XDB__REG_STRING_TYPE  SWITCH_CONTROL_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE SWITCH_CONTROL_BYPASS_WE = 0x200000;
        constexpr   int SWITCH_CONTROL_BYPASS_WE_OFFSET = 21;
        constexpr   int SWITCH_CONTROL_BYPASS_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_CONTROL_CBIT_WE = 0x100000;
        constexpr   int SWITCH_CONTROL_CBIT_WE_OFFSET = 20;
        constexpr   int SWITCH_CONTROL_CBIT_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_CONTROL_CAL_MOS_WE = 0x80000;
        constexpr   int SWITCH_CONTROL_CAL_MOS_WE_OFFSET = 19;
        constexpr   int SWITCH_CONTROL_CAL_MOS_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_CONTROL_CON_PVM_WE = 0x20000;
        constexpr   int SWITCH_CONTROL_CON_PVM_WE_OFFSET = 17;
        constexpr   int SWITCH_CONTROL_CON_PVM_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_CONTROL_BYPASS = 0x20;
        constexpr   int SWITCH_CONTROL_BYPASS_OFFSET = 5;
        constexpr   int SWITCH_CONTROL_BYPASS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_CONTROL_CBIT = 0x10;
        constexpr   int SWITCH_CONTROL_CBIT_OFFSET = 4;
        constexpr   int SWITCH_CONTROL_CBIT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_CONTROL_CAL_MOS = 0x8;
        constexpr   int SWITCH_CONTROL_CAL_MOS_OFFSET = 3;
        constexpr   int SWITCH_CONTROL_CAL_MOS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_CONTROL_CON_PVM = 0x2;
        constexpr   int SWITCH_CONTROL_CON_PVM_OFFSET = 1;
        constexpr   int SWITCH_CONTROL_CON_PVM_RESET = 0x0;
        // Definitions for AD5560_REGS::READ_HW_REGISTER
        constexpr  XDB::REG_ADDR_TYPE READ_HW_REGISTER = 0x570;
        XDB__REG_STRING_TYPE  READ_HW_REGISTER_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE READ_HW_REGISTER_BLK_SHADOW_UPDATE_WE = 0x10000000;
        constexpr   int READ_HW_REGISTER_BLK_SHADOW_UPDATE_WE_OFFSET = 28;
        constexpr   int READ_HW_REGISTER_BLK_SHADOW_UPDATE_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE READ_HW_REGISTER_ADDR_WE = 0xfff0000;
        constexpr   int READ_HW_REGISTER_ADDR_WE_OFFSET = 16;
        constexpr   int READ_HW_REGISTER_ADDR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE READ_HW_REGISTER_BLK_SHADOW_UPDATE = 0x1000;
        constexpr   int READ_HW_REGISTER_BLK_SHADOW_UPDATE_OFFSET = 12;
        constexpr   int READ_HW_REGISTER_BLK_SHADOW_UPDATE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE READ_HW_REGISTER_ADDR = 0xfff;
        constexpr   int READ_HW_REGISTER_ADDR_OFFSET = 0;
        constexpr   int READ_HW_REGISTER_ADDR_RESET = 0x0;
      // End Module AD5560_REGS
      // Begin Module ALARM_REGS
        // Definitions for ALARM_REGS::AD5560_ALARM_REG
        constexpr  XDB::REG_ADDR_TYPE AD5560_ALARM_REG = 0x418;
        XDB__REG_STRING_TYPE  AD5560_ALARM_REG_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE AD5560_ALARM_REG_L_TMPALM_WE = 0x80000000;
        constexpr   int AD5560_ALARM_REG_L_TMPALM_WE_OFFSET = 31;
        constexpr   int AD5560_ALARM_REG_L_TMPALM_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AD5560_ALARM_REG_DIS_TMPALM_WE = 0x40000000;
        constexpr   int AD5560_ALARM_REG_DIS_TMPALM_WE_OFFSET = 30;
        constexpr   int AD5560_ALARM_REG_DIS_TMPALM_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AD5560_ALARM_REG_L_OSALM_WE = 0x20000000;
        constexpr   int AD5560_ALARM_REG_L_OSALM_WE_OFFSET = 29;
        constexpr   int AD5560_ALARM_REG_L_OSALM_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AD5560_ALARM_REG_DIS_OSALM_WE = 0x10000000;
        constexpr   int AD5560_ALARM_REG_DIS_OSALM_WE_OFFSET = 28;
        constexpr   int AD5560_ALARM_REG_DIS_OSALM_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AD5560_ALARM_REG_L_DUTALM_WE = 0x8000000;
        constexpr   int AD5560_ALARM_REG_L_DUTALM_WE_OFFSET = 27;
        constexpr   int AD5560_ALARM_REG_L_DUTALM_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AD5560_ALARM_REG_DIS_DUTALM_WE = 0x4000000;
        constexpr   int AD5560_ALARM_REG_DIS_DUTALM_WE_OFFSET = 26;
        constexpr   int AD5560_ALARM_REG_DIS_DUTALM_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AD5560_ALARM_REG_L_CLALM_WE = 0x2000000;
        constexpr   int AD5560_ALARM_REG_L_CLALM_WE_OFFSET = 25;
        constexpr   int AD5560_ALARM_REG_L_CLALM_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AD5560_ALARM_REG_DIS_CLALM_WE = 0x1000000;
        constexpr   int AD5560_ALARM_REG_DIS_CLALM_WE_OFFSET = 24;
        constexpr   int AD5560_ALARM_REG_DIS_CLALM_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AD5560_ALARM_REG_L_GRDALM_WE = 0x800000;
        constexpr   int AD5560_ALARM_REG_L_GRDALM_WE_OFFSET = 23;
        constexpr   int AD5560_ALARM_REG_L_GRDALM_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AD5560_ALARM_REG_DIS_GRDALM_WE = 0x400000;
        constexpr   int AD5560_ALARM_REG_DIS_GRDALM_WE_OFFSET = 22;
        constexpr   int AD5560_ALARM_REG_DIS_GRDALM_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AD5560_ALARM_REG_L_TMPALM = 0x8000;
        constexpr   int AD5560_ALARM_REG_L_TMPALM_OFFSET = 15;
        constexpr   int AD5560_ALARM_REG_L_TMPALM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AD5560_ALARM_REG_DIS_TMPALM = 0x4000;
        constexpr   int AD5560_ALARM_REG_DIS_TMPALM_OFFSET = 14;
        constexpr   int AD5560_ALARM_REG_DIS_TMPALM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AD5560_ALARM_REG_L_OSALM = 0x2000;
        constexpr   int AD5560_ALARM_REG_L_OSALM_OFFSET = 13;
        constexpr   int AD5560_ALARM_REG_L_OSALM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AD5560_ALARM_REG_DIS_OSALM = 0x1000;
        constexpr   int AD5560_ALARM_REG_DIS_OSALM_OFFSET = 12;
        constexpr   int AD5560_ALARM_REG_DIS_OSALM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AD5560_ALARM_REG_L_DUTALM = 0x800;
        constexpr   int AD5560_ALARM_REG_L_DUTALM_OFFSET = 11;
        constexpr   int AD5560_ALARM_REG_L_DUTALM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AD5560_ALARM_REG_DIS_DUTALM = 0x400;
        constexpr   int AD5560_ALARM_REG_DIS_DUTALM_OFFSET = 10;
        constexpr   int AD5560_ALARM_REG_DIS_DUTALM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AD5560_ALARM_REG_L_CLALM = 0x200;
        constexpr   int AD5560_ALARM_REG_L_CLALM_OFFSET = 9;
        constexpr   int AD5560_ALARM_REG_L_CLALM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AD5560_ALARM_REG_DIS_CLALM = 0x100;
        constexpr   int AD5560_ALARM_REG_DIS_CLALM_OFFSET = 8;
        constexpr   int AD5560_ALARM_REG_DIS_CLALM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AD5560_ALARM_REG_L_GRDALM = 0x80;
        constexpr   int AD5560_ALARM_REG_L_GRDALM_OFFSET = 7;
        constexpr   int AD5560_ALARM_REG_L_GRDALM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AD5560_ALARM_REG_DIS_GRDALM = 0x40;
        constexpr   int AD5560_ALARM_REG_DIS_GRDALM_OFFSET = 6;
        constexpr   int AD5560_ALARM_REG_DIS_GRDALM_RESET = 0x0;
        // Definitions for ALARM_REGS::AD5560_ALARM_STATUS
        constexpr  XDB::REG_ADDR_TYPE AD5560_ALARM_STATUS = 0x50c;
        XDB__REG_STRING_TYPE  AD5560_ALARM_STATUS_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE AD5560_ALARM_STATUS_LTMPALM = 0x8000;
        constexpr   int AD5560_ALARM_STATUS_LTMPALM_OFFSET = 15;
        constexpr   int AD5560_ALARM_STATUS_LTMPALM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AD5560_ALARM_STATUS_TMPALM = 0x4000;
        constexpr   int AD5560_ALARM_STATUS_TMPALM_OFFSET = 14;
        constexpr   int AD5560_ALARM_STATUS_TMPALM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AD5560_ALARM_STATUS_LOSALM = 0x2000;
        constexpr   int AD5560_ALARM_STATUS_LOSALM_OFFSET = 13;
        constexpr   int AD5560_ALARM_STATUS_LOSALM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AD5560_ALARM_STATUS_OSALM = 0x1000;
        constexpr   int AD5560_ALARM_STATUS_OSALM_OFFSET = 12;
        constexpr   int AD5560_ALARM_STATUS_OSALM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AD5560_ALARM_STATUS_LDUTALM = 0x800;
        constexpr   int AD5560_ALARM_STATUS_LDUTALM_OFFSET = 11;
        constexpr   int AD5560_ALARM_STATUS_LDUTALM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AD5560_ALARM_STATUS_DUTALM = 0x400;
        constexpr   int AD5560_ALARM_STATUS_DUTALM_OFFSET = 10;
        constexpr   int AD5560_ALARM_STATUS_DUTALM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AD5560_ALARM_STATUS_LCLALM = 0x200;
        constexpr   int AD5560_ALARM_STATUS_LCLALM_OFFSET = 9;
        constexpr   int AD5560_ALARM_STATUS_LCLALM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AD5560_ALARM_STATUS_CLALM = 0x100;
        constexpr   int AD5560_ALARM_STATUS_CLALM_OFFSET = 8;
        constexpr   int AD5560_ALARM_STATUS_CLALM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AD5560_ALARM_STATUS_LGRDALM = 0x80;
        constexpr   int AD5560_ALARM_STATUS_LGRDALM_OFFSET = 7;
        constexpr   int AD5560_ALARM_STATUS_LGRDALM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AD5560_ALARM_STATUS_GRDALM = 0x40;
        constexpr   int AD5560_ALARM_STATUS_GRDALM_OFFSET = 6;
        constexpr   int AD5560_ALARM_STATUS_GRDALM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AD5560_ALARM_STATUS_CPOL = 0x20;
        constexpr   int AD5560_ALARM_STATUS_CPOL_OFFSET = 5;
        constexpr   int AD5560_ALARM_STATUS_CPOL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AD5560_ALARM_STATUS_CPOH = 0x10;
        constexpr   int AD5560_ALARM_STATUS_CPOH_OFFSET = 4;
        constexpr   int AD5560_ALARM_STATUS_CPOH_RESET = 0x0;
        // Definitions for ALARM_REGS::AD5560_ALARM_STATUS_CLEAR
        constexpr  XDB::REG_ADDR_TYPE AD5560_ALARM_STATUS_CLEAR = 0x510;
        XDB__REG_STRING_TYPE  AD5560_ALARM_STATUS_CLEAR_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE AD5560_ALARM_STATUS_CLEAR_LTMPALM = 0x8000;
        constexpr   int AD5560_ALARM_STATUS_CLEAR_LTMPALM_OFFSET = 15;
        constexpr   int AD5560_ALARM_STATUS_CLEAR_LTMPALM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AD5560_ALARM_STATUS_CLEAR_TMPALM = 0x4000;
        constexpr   int AD5560_ALARM_STATUS_CLEAR_TMPALM_OFFSET = 14;
        constexpr   int AD5560_ALARM_STATUS_CLEAR_TMPALM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AD5560_ALARM_STATUS_CLEAR_LOSALM = 0x2000;
        constexpr   int AD5560_ALARM_STATUS_CLEAR_LOSALM_OFFSET = 13;
        constexpr   int AD5560_ALARM_STATUS_CLEAR_LOSALM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AD5560_ALARM_STATUS_CLEAR_OSALM = 0x1000;
        constexpr   int AD5560_ALARM_STATUS_CLEAR_OSALM_OFFSET = 12;
        constexpr   int AD5560_ALARM_STATUS_CLEAR_OSALM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AD5560_ALARM_STATUS_CLEAR_LDUTALM = 0x800;
        constexpr   int AD5560_ALARM_STATUS_CLEAR_LDUTALM_OFFSET = 11;
        constexpr   int AD5560_ALARM_STATUS_CLEAR_LDUTALM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AD5560_ALARM_STATUS_CLEAR_DUTALM = 0x400;
        constexpr   int AD5560_ALARM_STATUS_CLEAR_DUTALM_OFFSET = 10;
        constexpr   int AD5560_ALARM_STATUS_CLEAR_DUTALM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AD5560_ALARM_STATUS_CLEAR_LCLALM = 0x200;
        constexpr   int AD5560_ALARM_STATUS_CLEAR_LCLALM_OFFSET = 9;
        constexpr   int AD5560_ALARM_STATUS_CLEAR_LCLALM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AD5560_ALARM_STATUS_CLEAR_CLALM = 0x100;
        constexpr   int AD5560_ALARM_STATUS_CLEAR_CLALM_OFFSET = 8;
        constexpr   int AD5560_ALARM_STATUS_CLEAR_CLALM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AD5560_ALARM_STATUS_CLEAR_LGRDALM = 0x80;
        constexpr   int AD5560_ALARM_STATUS_CLEAR_LGRDALM_OFFSET = 7;
        constexpr   int AD5560_ALARM_STATUS_CLEAR_LGRDALM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AD5560_ALARM_STATUS_CLEAR_GRDALM = 0x40;
        constexpr   int AD5560_ALARM_STATUS_CLEAR_GRDALM_OFFSET = 6;
        constexpr   int AD5560_ALARM_STATUS_CLEAR_GRDALM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AD5560_ALARM_STATUS_CLEAR_CPOL = 0x20;
        constexpr   int AD5560_ALARM_STATUS_CLEAR_CPOL_OFFSET = 5;
        constexpr   int AD5560_ALARM_STATUS_CLEAR_CPOL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AD5560_ALARM_STATUS_CLEAR_CPOH = 0x10;
        constexpr   int AD5560_ALARM_STATUS_CLEAR_CPOH_OFFSET = 4;
        constexpr   int AD5560_ALARM_STATUS_CLEAR_CPOH_RESET = 0x0;
      // End Module ALARM_REGS
      // Begin Module DPS_WAVE_REGS
        // Definitions for DPS_WAVE_REGS::WAVE_CONFIG
        constexpr  XDB::REG_ADDR_TYPE WAVE_CONFIG = 0x600;
        XDB__REG_STRING_TYPE  WAVE_CONFIG_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE WAVE_CONFIG_START_WAVE_WE = 0x2000000;
        constexpr   int WAVE_CONFIG_START_WAVE_WE_OFFSET = 25;
        constexpr   int WAVE_CONFIG_START_WAVE_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE WAVE_CONFIG_PRELOAD_WE = 0x1000000;
        constexpr   int WAVE_CONFIG_PRELOAD_WE_OFFSET = 24;
        constexpr   int WAVE_CONFIG_PRELOAD_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE WAVE_CONFIG_LOOPCOUNT_WE = 0xff0000;
        constexpr   int WAVE_CONFIG_LOOPCOUNT_WE_OFFSET = 16;
        constexpr   int WAVE_CONFIG_LOOPCOUNT_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE WAVE_CONFIG_START_WAVE = 0x200;
        constexpr   int WAVE_CONFIG_START_WAVE_OFFSET = 9;
        constexpr   int WAVE_CONFIG_START_WAVE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE WAVE_CONFIG_PRELOAD = 0x100;
        constexpr   int WAVE_CONFIG_PRELOAD_OFFSET = 8;
        constexpr   int WAVE_CONFIG_PRELOAD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE WAVE_CONFIG_LOOPCOUNT = 0xff;
        constexpr   int WAVE_CONFIG_LOOPCOUNT_OFFSET = 0;
        constexpr   int WAVE_CONFIG_LOOPCOUNT_RESET = 0x0;
        // Definitions for DPS_WAVE_REGS::WAVE_BUF_POINTER
        constexpr  XDB::REG_ADDR_TYPE WAVE_BUF_POINTER = 0x604;
        XDB__REG_STRING_TYPE  WAVE_BUF_POINTER_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE WAVE_BUF_POINTER_VAL = 0xffff;
        constexpr   int WAVE_BUF_POINTER_VAL_OFFSET = 0;
        constexpr   int WAVE_BUF_POINTER_VAL_RESET = 0x0;
        // Definitions for DPS_WAVE_REGS::WAVE_BUF_START
        constexpr  XDB::REG_ADDR_TYPE WAVE_BUF_START = 0x608;
        XDB__REG_STRING_TYPE  WAVE_BUF_START_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE WAVE_BUF_START_VAL = 0xffff;
        constexpr   int WAVE_BUF_START_VAL_OFFSET = 0;
        constexpr   int WAVE_BUF_START_VAL_RESET = 0x0;
        // Definitions for DPS_WAVE_REGS::WAVE_BUF_END
        constexpr  XDB::REG_ADDR_TYPE WAVE_BUF_END = 0x60c;
        XDB__REG_STRING_TYPE  WAVE_BUF_END_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE WAVE_BUF_END_VAL = 0xffff;
        constexpr   int WAVE_BUF_END_VAL_OFFSET = 0;
        constexpr   int WAVE_BUF_END_VAL_RESET = 0x0;
        // Definitions for DPS_WAVE_REGS::FORCE_EVENTS_CONFIG
        constexpr  XDB::REG_ADDR_TYPE FORCE_EVENTS_CONFIG = 0x610;
        XDB__REG_STRING_TYPE  FORCE_EVENTS_CONFIG_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE FORCE_EVENTS_CONFIG_EVNT1_EN_WE = 0x1000000;
        constexpr   int FORCE_EVENTS_CONFIG_EVNT1_EN_WE_OFFSET = 24;
        constexpr   int FORCE_EVENTS_CONFIG_EVNT1_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FORCE_EVENTS_CONFIG_EVNT1_NO_WE = 0xe00000;
        constexpr   int FORCE_EVENTS_CONFIG_EVNT1_NO_WE_OFFSET = 21;
        constexpr   int FORCE_EVENTS_CONFIG_EVNT1_NO_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FORCE_EVENTS_CONFIG_EVNT_EN_WE = 0x100000;
        constexpr   int FORCE_EVENTS_CONFIG_EVNT_EN_WE_OFFSET = 20;
        constexpr   int FORCE_EVENTS_CONFIG_EVNT_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FORCE_EVENTS_CONFIG_EVNT_NO_WE = 0xf0000;
        constexpr   int FORCE_EVENTS_CONFIG_EVNT_NO_WE_OFFSET = 16;
        constexpr   int FORCE_EVENTS_CONFIG_EVNT_NO_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FORCE_EVENTS_CONFIG_EVNT1_EN = 0x100;
        constexpr   int FORCE_EVENTS_CONFIG_EVNT1_EN_OFFSET = 8;
        constexpr   int FORCE_EVENTS_CONFIG_EVNT1_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FORCE_EVENTS_CONFIG_EVNT1_NO = 0xe0;
        constexpr   int FORCE_EVENTS_CONFIG_EVNT1_NO_OFFSET = 5;
        constexpr   int FORCE_EVENTS_CONFIG_EVNT1_NO_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FORCE_EVENTS_CONFIG_EVNT_EN = 0x10;
        constexpr   int FORCE_EVENTS_CONFIG_EVNT_EN_OFFSET = 4;
        constexpr   int FORCE_EVENTS_CONFIG_EVNT_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FORCE_EVENTS_CONFIG_EVNT_NO = 0xf;
        constexpr   int FORCE_EVENTS_CONFIG_EVNT_NO_OFFSET = 0;
        constexpr   int FORCE_EVENTS_CONFIG_EVNT_NO_RESET = 0x0;
        // Definitions for DPS_WAVE_REGS::WAVE_STATUS
        constexpr  XDB::REG_ADDR_TYPE WAVE_STATUS = 0x618;
        XDB__REG_STRING_TYPE  WAVE_STATUS_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE WAVE_STATUS_STARTED_WAVE = 0x200;
        constexpr   int WAVE_STATUS_STARTED_WAVE_OFFSET = 9;
        constexpr   int WAVE_STATUS_STARTED_WAVE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE WAVE_STATUS_LOOPCOUNT = 0xff;
        constexpr   int WAVE_STATUS_LOOPCOUNT_OFFSET = 0;
        constexpr   int WAVE_STATUS_LOOPCOUNT_RESET = 0x0;
      // End Module DPS_WAVE_REGS
      // Begin Module GLOB_MEASURE
        // Definitions for GLOB_MEASURE::START_MEASUREMENT
        constexpr  XDB::REG_ADDR_TYPE START_MEASUREMENT = 0x620;
        XDB__REG_STRING_TYPE  START_MEASUREMENT_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE START_MEASUREMENT_GATE_EN_WE = 0x80000;
        constexpr   int START_MEASUREMENT_GATE_EN_WE_OFFSET = 19;
        constexpr   int START_MEASUREMENT_GATE_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE START_MEASUREMENT_PVM_WE = 0x40000;
        constexpr   int START_MEASUREMENT_PVM_WE_OFFSET = 18;
        constexpr   int START_MEASUREMENT_PVM_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE START_MEASUREMENT_PCL_WE = 0x20000;
        constexpr   int START_MEASUREMENT_PCL_WE_OFFSET = 17;
        constexpr   int START_MEASUREMENT_PCL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE START_MEASUREMENT_DPS_WE = 0x10000;
        constexpr   int START_MEASUREMENT_DPS_WE_OFFSET = 16;
        constexpr   int START_MEASUREMENT_DPS_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE START_MEASUREMENT_GATE_EN = 0x8;
        constexpr   int START_MEASUREMENT_GATE_EN_OFFSET = 3;
        constexpr   int START_MEASUREMENT_GATE_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE START_MEASUREMENT_PVM = 0x4;
        constexpr   int START_MEASUREMENT_PVM_OFFSET = 2;
        constexpr   int START_MEASUREMENT_PVM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE START_MEASUREMENT_PCL = 0x2;
        constexpr   int START_MEASUREMENT_PCL_OFFSET = 1;
        constexpr   int START_MEASUREMENT_PCL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE START_MEASUREMENT_DPS = 0x1;
        constexpr   int START_MEASUREMENT_DPS_OFFSET = 0;
        constexpr   int START_MEASUREMENT_DPS_RESET = 0x0;
        // Definitions for GLOB_MEASURE::GATE_EVENT_CONFIG
        constexpr  XDB::REG_ADDR_TYPE GATE_EVENT_CONFIG = 0x624;
        XDB__REG_STRING_TYPE  GATE_EVENT_CONFIG_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE GATE_EVENT_CONFIG_M_CNT_WE = 0xfff00000;
        constexpr   int GATE_EVENT_CONFIG_M_CNT_WE_OFFSET = 20;
        constexpr   int GATE_EVENT_CONFIG_M_CNT_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE GATE_EVENT_CONFIG_EVNT_EN_WE = 0x80000;
        constexpr   int GATE_EVENT_CONFIG_EVNT_EN_WE_OFFSET = 19;
        constexpr   int GATE_EVENT_CONFIG_EVNT_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE GATE_EVENT_CONFIG_EVNT_NO_WE = 0x70000;
        constexpr   int GATE_EVENT_CONFIG_EVNT_NO_WE_OFFSET = 16;
        constexpr   int GATE_EVENT_CONFIG_EVNT_NO_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE GATE_EVENT_CONFIG_M_CNT = 0xfff0;
        constexpr   int GATE_EVENT_CONFIG_M_CNT_OFFSET = 4;
        constexpr   int GATE_EVENT_CONFIG_M_CNT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE GATE_EVENT_CONFIG_EVNT_EN = 0x8;
        constexpr   int GATE_EVENT_CONFIG_EVNT_EN_OFFSET = 3;
        constexpr   int GATE_EVENT_CONFIG_EVNT_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE GATE_EVENT_CONFIG_EVNT_NO = 0x7;
        constexpr   int GATE_EVENT_CONFIG_EVNT_NO_OFFSET = 0;
        constexpr   int GATE_EVENT_CONFIG_EVNT_NO_RESET = 0x0;
        // Definitions for GLOB_MEASURE::MEASURED_VALUE
        constexpr  XDB::REG_ADDR_TYPE MEASURED_VALUE = 0x628;
        XDB__REG_STRING_TYPE  MEASURED_VALUE_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE MEASURED_VALUE_M_MODE = 0xc0000000;
        constexpr   int MEASURED_VALUE_M_MODE_OFFSET = 30;
        constexpr   XDB::REG_MASK_TYPE MEASURED_VALUE_RANGE = 0x38000000;
        constexpr   int MEASURED_VALUE_RANGE_OFFSET = 27;
        constexpr   XDB::REG_MASK_TYPE MEASURED_VALUE_ADC_OVLD = 0x4000000;
        constexpr   int MEASURED_VALUE_ADC_OVLD_OFFSET = 26;
        constexpr   XDB::REG_MASK_TYPE MEASURED_VALUE_PCL_ERROR = 0x1000000;
        constexpr   int MEASURED_VALUE_PCL_ERROR_OFFSET = 24;
        constexpr   XDB::REG_MASK_TYPE MEASURED_VALUE_M_VAL = 0xffffff;
        constexpr   int MEASURED_VALUE_M_VAL_OFFSET = 0;
        // Definitions for GLOB_MEASURE::MEAS_BUF_POINTER
        constexpr  XDB::REG_ADDR_TYPE MEAS_BUF_POINTER = 0x630;
        XDB__REG_STRING_TYPE  MEAS_BUF_POINTER_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE MEAS_BUF_POINTER_OVERFLOW = 0x10000;
        constexpr   int MEAS_BUF_POINTER_OVERFLOW_OFFSET = 16;
        constexpr   int MEAS_BUF_POINTER_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MEAS_BUF_POINTER_POINTER = 0xffff;
        constexpr   int MEAS_BUF_POINTER_POINTER_OFFSET = 0;
        constexpr   int MEAS_BUF_POINTER_POINTER_RESET = 0x0;
        // Definitions for GLOB_MEASURE::MEASURE_EVENTS_CONFIG
        constexpr  XDB::REG_ADDR_TYPE MEASURE_EVENTS_CONFIG = 0x638;
        XDB__REG_STRING_TYPE  MEASURE_EVENTS_CONFIG_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE MEASURE_EVENTS_CONFIG_PVM_ENABLE_WE = 0x40000000;
        constexpr   int MEASURE_EVENTS_CONFIG_PVM_ENABLE_WE_OFFSET = 30;
        constexpr   int MEASURE_EVENTS_CONFIG_PVM_ENABLE_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MEASURE_EVENTS_CONFIG_PVM_WE = 0x3c000000;
        constexpr   int MEASURE_EVENTS_CONFIG_PVM_WE_OFFSET = 26;
        constexpr   int MEASURE_EVENTS_CONFIG_PVM_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MEASURE_EVENTS_CONFIG_PCL_ENABLE_WE = 0x2000000;
        constexpr   int MEASURE_EVENTS_CONFIG_PCL_ENABLE_WE_OFFSET = 25;
        constexpr   int MEASURE_EVENTS_CONFIG_PCL_ENABLE_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MEASURE_EVENTS_CONFIG_PCL_WE = 0x1e00000;
        constexpr   int MEASURE_EVENTS_CONFIG_PCL_WE_OFFSET = 21;
        constexpr   int MEASURE_EVENTS_CONFIG_PCL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MEASURE_EVENTS_CONFIG_DPS_ENABLE_WE = 0x100000;
        constexpr   int MEASURE_EVENTS_CONFIG_DPS_ENABLE_WE_OFFSET = 20;
        constexpr   int MEASURE_EVENTS_CONFIG_DPS_ENABLE_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MEASURE_EVENTS_CONFIG_DPS_WE = 0xf0000;
        constexpr   int MEASURE_EVENTS_CONFIG_DPS_WE_OFFSET = 16;
        constexpr   int MEASURE_EVENTS_CONFIG_DPS_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MEASURE_EVENTS_CONFIG_PVM_ENABLE = 0x4000;
        constexpr   int MEASURE_EVENTS_CONFIG_PVM_ENABLE_OFFSET = 14;
        constexpr   int MEASURE_EVENTS_CONFIG_PVM_ENABLE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MEASURE_EVENTS_CONFIG_PVM = 0x3c00;
        constexpr   int MEASURE_EVENTS_CONFIG_PVM_OFFSET = 10;
        constexpr   int MEASURE_EVENTS_CONFIG_PVM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MEASURE_EVENTS_CONFIG_PCL_ENABLE = 0x200;
        constexpr   int MEASURE_EVENTS_CONFIG_PCL_ENABLE_OFFSET = 9;
        constexpr   int MEASURE_EVENTS_CONFIG_PCL_ENABLE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MEASURE_EVENTS_CONFIG_PCL = 0x1e0;
        constexpr   int MEASURE_EVENTS_CONFIG_PCL_OFFSET = 5;
        constexpr   int MEASURE_EVENTS_CONFIG_PCL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MEASURE_EVENTS_CONFIG_DPS_ENABLE = 0x10;
        constexpr   int MEASURE_EVENTS_CONFIG_DPS_ENABLE_OFFSET = 4;
        constexpr   int MEASURE_EVENTS_CONFIG_DPS_ENABLE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MEASURE_EVENTS_CONFIG_DPS = 0xf;
        constexpr   int MEASURE_EVENTS_CONFIG_DPS_OFFSET = 0;
        constexpr   int MEASURE_EVENTS_CONFIG_DPS_RESET = 0x0;
        // Definitions for GLOB_MEASURE::MEASURE_EVENTS_COUNT
        constexpr  XDB::REG_ADDR_TYPE MEASURE_EVENTS_COUNT = 0x63c;
        XDB__REG_STRING_TYPE  MEASURE_EVENTS_COUNT_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE MEASURE_EVENTS_COUNT_GATE_EN = 0x8000;
        constexpr   int MEASURE_EVENTS_COUNT_GATE_EN_OFFSET = 15;
        constexpr   int MEASURE_EVENTS_COUNT_GATE_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MEASURE_EVENTS_COUNT_LOOP = 0x4000;
        constexpr   int MEASURE_EVENTS_COUNT_LOOP_OFFSET = 14;
        constexpr   int MEASURE_EVENTS_COUNT_LOOP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MEASURE_EVENTS_COUNT_LOOP_CNT = 0xfff;
        constexpr   int MEASURE_EVENTS_COUNT_LOOP_CNT_OFFSET = 0;
        constexpr   int MEASURE_EVENTS_COUNT_LOOP_CNT_RESET = 0x0;
      // End Module GLOB_MEASURE
      // Begin Module DAC_PCL_VALUES
        // Definitions for DAC_PCL_VALUES::PCL_SET_CURRENT
        constexpr  XDB::REG_ADDR_TYPE PCL_SET_CURRENT = 0x640;
        XDB__REG_STRING_TYPE  PCL_SET_CURRENT_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE PCL_SET_CURRENT_VAL = 0xffff;
        constexpr   int PCL_SET_CURRENT_VAL_OFFSET = 0;
        constexpr   int PCL_SET_CURRENT_VAL_RESET = 0x0;
        // Definitions for DAC_PCL_VALUES::PCL_SET_LEVEL
        constexpr  XDB::REG_ADDR_TYPE PCL_SET_LEVEL = 0x644;
        XDB__REG_STRING_TYPE  PCL_SET_LEVEL_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE PCL_SET_LEVEL_VAL = 0xffff;
        constexpr   int PCL_SET_LEVEL_VAL_OFFSET = 0;
        constexpr   int PCL_SET_LEVEL_VAL_RESET = 0x0;
        // Definitions for DAC_PCL_VALUES::PCL_INTERNAL
        constexpr  XDB::REG_ADDR_TYPE PCL_INTERNAL = 0x64c;
        XDB__REG_STRING_TYPE  PCL_INTERNAL_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE PCL_INTERNAL_CON_PCL_WE = 0x40000;
        constexpr   int PCL_INTERNAL_CON_PCL_WE_OFFSET = 18;
        constexpr   int PCL_INTERNAL_CON_PCL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PCL_INTERNAL_CON_STAT_WE = 0x30000;
        constexpr   int PCL_INTERNAL_CON_STAT_WE_OFFSET = 16;
        constexpr   int PCL_INTERNAL_CON_STAT_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PCL_INTERNAL_CON_PCL = 0x4;
        constexpr   int PCL_INTERNAL_CON_PCL_OFFSET = 2;
        constexpr   int PCL_INTERNAL_CON_PCL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PCL_INTERNAL_CON_STAT = 0x3;
        constexpr   int PCL_INTERNAL_CON_STAT_OFFSET = 0;
        constexpr   int PCL_INTERNAL_CON_STAT_RESET = 0x0;
        // Definitions for DAC_PCL_VALUES::PCL_Q2_GAIN
        constexpr  XDB::REG_ADDR_TYPE PCL_Q2_GAIN = 0x650;
        XDB__REG_STRING_TYPE  PCL_Q2_GAIN_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE PCL_Q2_GAIN_VAL = 0xffff;
        constexpr   int PCL_Q2_GAIN_VAL_OFFSET = 0;
        constexpr   int PCL_Q2_GAIN_VAL_RESET = 0x8000;
        // Definitions for DAC_PCL_VALUES::PCL_Q2_OFFSET
        constexpr  XDB::REG_ADDR_TYPE PCL_Q2_OFFSET = 0x654;
        XDB__REG_STRING_TYPE  PCL_Q2_OFFSET_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE PCL_Q2_OFFSET_VAL = 0xffff;
        constexpr   int PCL_Q2_OFFSET_VAL_OFFSET = 0;
        constexpr   int PCL_Q2_OFFSET_VAL_RESET = 0x0;
        // Definitions for DAC_PCL_VALUES::PCL_Q4_LO_GAIN
        constexpr  XDB::REG_ADDR_TYPE PCL_Q4_LO_GAIN = 0x658;
        XDB__REG_STRING_TYPE  PCL_Q4_LO_GAIN_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE PCL_Q4_LO_GAIN_VAL = 0xffff;
        constexpr   int PCL_Q4_LO_GAIN_VAL_OFFSET = 0;
        constexpr   int PCL_Q4_LO_GAIN_VAL_RESET = 0x8000;
        // Definitions for DAC_PCL_VALUES::PCL_Q4_LO_OFFSET
        constexpr  XDB::REG_ADDR_TYPE PCL_Q4_LO_OFFSET = 0x65c;
        XDB__REG_STRING_TYPE  PCL_Q4_LO_OFFSET_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE PCL_Q4_LO_OFFSET_VAL = 0xffff;
        constexpr   int PCL_Q4_LO_OFFSET_VAL_OFFSET = 0;
        constexpr   int PCL_Q4_LO_OFFSET_VAL_RESET = 0x0;
        // Definitions for DAC_PCL_VALUES::PCL_Q4_HI_GAIN
        constexpr  XDB::REG_ADDR_TYPE PCL_Q4_HI_GAIN = 0x660;
        XDB__REG_STRING_TYPE  PCL_Q4_HI_GAIN_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE PCL_Q4_HI_GAIN_VAL = 0xffff;
        constexpr   int PCL_Q4_HI_GAIN_VAL_OFFSET = 0;
        constexpr   int PCL_Q4_HI_GAIN_VAL_RESET = 0x8000;
        // Definitions for DAC_PCL_VALUES::PCL_Q4_HI_OFFSET
        constexpr  XDB::REG_ADDR_TYPE PCL_Q4_HI_OFFSET = 0x664;
        XDB__REG_STRING_TYPE  PCL_Q4_HI_OFFSET_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE PCL_Q4_HI_OFFSET_VAL = 0xffff;
        constexpr   int PCL_Q4_HI_OFFSET_VAL_OFFSET = 0;
        constexpr   int PCL_Q4_HI_OFFSET_VAL_RESET = 0x0;
        // Definitions for DAC_PCL_VALUES::PCL_LEV_GAIN
        constexpr  XDB::REG_ADDR_TYPE PCL_LEV_GAIN = 0x668;
        XDB__REG_STRING_TYPE  PCL_LEV_GAIN_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE PCL_LEV_GAIN_VAL = 0xffff;
        constexpr   int PCL_LEV_GAIN_VAL_OFFSET = 0;
        constexpr   int PCL_LEV_GAIN_VAL_RESET = 0x8000;
        // Definitions for DAC_PCL_VALUES::PCL_LEV_OFFSET
        constexpr  XDB::REG_ADDR_TYPE PCL_LEV_OFFSET = 0x66c;
        XDB__REG_STRING_TYPE  PCL_LEV_OFFSET_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE PCL_LEV_OFFSET_VAL = 0xffff;
        constexpr   int PCL_LEV_OFFSET_VAL_OFFSET = 0;
        constexpr   int PCL_LEV_OFFSET_VAL_RESET = 0x0;
        // Definitions for DAC_PCL_VALUES::PCL_VPROT_POS_GAIN
        constexpr  XDB::REG_ADDR_TYPE PCL_VPROT_POS_GAIN = 0x670;
        XDB__REG_STRING_TYPE  PCL_VPROT_POS_GAIN_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE PCL_VPROT_POS_GAIN_VAL = 0xffff;
        constexpr   int PCL_VPROT_POS_GAIN_VAL_OFFSET = 0;
        constexpr   int PCL_VPROT_POS_GAIN_VAL_RESET = 0x8000;
        // Definitions for DAC_PCL_VALUES::PCL_VPROT_POS_OFFSET
        constexpr  XDB::REG_ADDR_TYPE PCL_VPROT_POS_OFFSET = 0x674;
        XDB__REG_STRING_TYPE  PCL_VPROT_POS_OFFSET_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE PCL_VPROT_POS_OFFSET_VAL = 0xffff;
        constexpr   int PCL_VPROT_POS_OFFSET_VAL_OFFSET = 0;
        constexpr   int PCL_VPROT_POS_OFFSET_VAL_RESET = 0x0;
      // End Module DAC_PCL_VALUES
      // Begin Module DPS_MEASURE
        // Definitions for DPS_MEASURE::DPS_MEASURE_CONFIG
        constexpr  XDB::REG_ADDR_TYPE DPS_MEASURE_CONFIG = 0x680;
        XDB__REG_STRING_TYPE  DPS_MEASURE_CONFIG_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE DPS_MEASURE_CONFIG_STORE_ALL_WE = 0x80000000;
        constexpr   int DPS_MEASURE_CONFIG_STORE_ALL_WE_OFFSET = 31;
        constexpr   int DPS_MEASURE_CONFIG_STORE_ALL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DPS_MEASURE_CONFIG_AVG_COUNT_WE = 0xf000000;
        constexpr   int DPS_MEASURE_CONFIG_AVG_COUNT_WE_OFFSET = 24;
        constexpr   int DPS_MEASURE_CONFIG_AVG_COUNT_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DPS_MEASURE_CONFIG_SAMPLE_PERIOD_WE = 0xff0000;
        constexpr   int DPS_MEASURE_CONFIG_SAMPLE_PERIOD_WE_OFFSET = 16;
        constexpr   int DPS_MEASURE_CONFIG_SAMPLE_PERIOD_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DPS_MEASURE_CONFIG_STORE_ALL = 0x8000;
        constexpr   int DPS_MEASURE_CONFIG_STORE_ALL_OFFSET = 15;
        constexpr   int DPS_MEASURE_CONFIG_STORE_ALL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DPS_MEASURE_CONFIG_AVG_COUNT = 0xf00;
        constexpr   int DPS_MEASURE_CONFIG_AVG_COUNT_OFFSET = 8;
        constexpr   int DPS_MEASURE_CONFIG_AVG_COUNT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DPS_MEASURE_CONFIG_SAMPLE_PERIOD = 0xff;
        constexpr   int DPS_MEASURE_CONFIG_SAMPLE_PERIOD_OFFSET = 0;
        constexpr   int DPS_MEASURE_CONFIG_SAMPLE_PERIOD_RESET = 0x0;
        // Definitions for DPS_MEASURE::DPS_SETTLING_DELAY
        constexpr  XDB::REG_ADDR_TYPE DPS_SETTLING_DELAY = 0x684;
        XDB__REG_STRING_TYPE  DPS_SETTLING_DELAY_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE DPS_SETTLING_DELAY_RANGE_WE = 0x1000000;
        constexpr   int DPS_SETTLING_DELAY_RANGE_WE_OFFSET = 24;
        constexpr   int DPS_SETTLING_DELAY_RANGE_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DPS_SETTLING_DELAY_DELAY_WE = 0xff0000;
        constexpr   int DPS_SETTLING_DELAY_DELAY_WE_OFFSET = 16;
        constexpr   int DPS_SETTLING_DELAY_DELAY_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DPS_SETTLING_DELAY_RANGE = 0x100;
        constexpr   int DPS_SETTLING_DELAY_RANGE_OFFSET = 8;
        constexpr   XDB::REG_MASK_TYPE DPS_SETTLING_DELAY_DELAY = 0xff;
        constexpr   int DPS_SETTLING_DELAY_DELAY_OFFSET = 0;
      // End Module DPS_MEASURE
      // Begin Module PVM_MEASURE
        // Definitions for PVM_MEASURE::PVM_MEASURE_CONFIG
        constexpr  XDB::REG_ADDR_TYPE PVM_MEASURE_CONFIG = 0x700;
        XDB__REG_STRING_TYPE  PVM_MEASURE_CONFIG_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE PVM_MEASURE_CONFIG_STORE_ALL_WE = 0x80000000;
        constexpr   int PVM_MEASURE_CONFIG_STORE_ALL_WE_OFFSET = 31;
        constexpr   int PVM_MEASURE_CONFIG_STORE_ALL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PVM_MEASURE_CONFIG_LOOPBACK_WE = 0x40000000;
        constexpr   int PVM_MEASURE_CONFIG_LOOPBACK_WE_OFFSET = 30;
        constexpr   int PVM_MEASURE_CONFIG_LOOPBACK_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PVM_MEASURE_CONFIG_NULL_WE = 0x20000000;
        constexpr   int PVM_MEASURE_CONFIG_NULL_WE_OFFSET = 29;
        constexpr   int PVM_MEASURE_CONFIG_NULL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PVM_MEASURE_CONFIG_AUTO_NULL_WE = 0x10000000;
        constexpr   int PVM_MEASURE_CONFIG_AUTO_NULL_WE_OFFSET = 28;
        constexpr   int PVM_MEASURE_CONFIG_AUTO_NULL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PVM_MEASURE_CONFIG_AVG_COUNT_WE = 0xf000000;
        constexpr   int PVM_MEASURE_CONFIG_AVG_COUNT_WE_OFFSET = 24;
        constexpr   int PVM_MEASURE_CONFIG_AVG_COUNT_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PVM_MEASURE_CONFIG_SAMPLE_PERIOD_WE = 0xff0000;
        constexpr   int PVM_MEASURE_CONFIG_SAMPLE_PERIOD_WE_OFFSET = 16;
        constexpr   int PVM_MEASURE_CONFIG_SAMPLE_PERIOD_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PVM_MEASURE_CONFIG_STORE_ALL = 0x8000;
        constexpr   int PVM_MEASURE_CONFIG_STORE_ALL_OFFSET = 15;
        constexpr   int PVM_MEASURE_CONFIG_STORE_ALL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PVM_MEASURE_CONFIG_LOOPBACK = 0x4000;
        constexpr   int PVM_MEASURE_CONFIG_LOOPBACK_OFFSET = 14;
        constexpr   int PVM_MEASURE_CONFIG_LOOPBACK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PVM_MEASURE_CONFIG_NULL = 0x2000;
        constexpr   int PVM_MEASURE_CONFIG_NULL_OFFSET = 13;
        constexpr   int PVM_MEASURE_CONFIG_NULL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PVM_MEASURE_CONFIG_AUTO_NULL = 0x1000;
        constexpr   int PVM_MEASURE_CONFIG_AUTO_NULL_OFFSET = 12;
        constexpr   int PVM_MEASURE_CONFIG_AUTO_NULL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PVM_MEASURE_CONFIG_AVG_COUNT = 0xf00;
        constexpr   int PVM_MEASURE_CONFIG_AVG_COUNT_OFFSET = 8;
        constexpr   int PVM_MEASURE_CONFIG_AVG_COUNT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PVM_MEASURE_CONFIG_SAMPLE_PERIOD = 0xff;
        constexpr   int PVM_MEASURE_CONFIG_SAMPLE_PERIOD_OFFSET = 0;
        constexpr   int PVM_MEASURE_CONFIG_SAMPLE_PERIOD_RESET = 0x0;
        // Definitions for PVM_MEASURE::PVM_SETTLING_DELAY
        constexpr  XDB::REG_ADDR_TYPE PVM_SETTLING_DELAY = 0x704;
        XDB__REG_STRING_TYPE  PVM_SETTLING_DELAY_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE PVM_SETTLING_DELAY_MANU_WE = 0x2000000;
        constexpr   int PVM_SETTLING_DELAY_MANU_WE_OFFSET = 25;
        constexpr   int PVM_SETTLING_DELAY_MANU_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PVM_SETTLING_DELAY_RANGE_WE = 0x1000000;
        constexpr   int PVM_SETTLING_DELAY_RANGE_WE_OFFSET = 24;
        constexpr   int PVM_SETTLING_DELAY_RANGE_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PVM_SETTLING_DELAY_VAL_WE = 0xff0000;
        constexpr   int PVM_SETTLING_DELAY_VAL_WE_OFFSET = 16;
        constexpr   int PVM_SETTLING_DELAY_VAL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PVM_SETTLING_DELAY_MANU = 0x200;
        constexpr   int PVM_SETTLING_DELAY_MANU_OFFSET = 9;
        constexpr   int PVM_SETTLING_DELAY_MANU_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PVM_SETTLING_DELAY_RANGE = 0x100;
        constexpr   int PVM_SETTLING_DELAY_RANGE_OFFSET = 8;
        constexpr   int PVM_SETTLING_DELAY_RANGE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PVM_SETTLING_DELAY_VAL = 0xff;
        constexpr   int PVM_SETTLING_DELAY_VAL_OFFSET = 0;
        constexpr   int PVM_SETTLING_DELAY_VAL_RESET = 0x0;
        // Definitions for PVM_MEASURE::PVM_LOOP_DATA
        constexpr  XDB::REG_ADDR_TYPE PVM_LOOP_DATA = 0x708;
        XDB__REG_STRING_TYPE  PVM_LOOP_DATA_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE PVM_LOOP_DATA_VAL = 0x1fffff;
        constexpr   int PVM_LOOP_DATA_VAL_OFFSET = 0;
      // End Module PVM_MEASURE
      // Begin Module PCL_MEASURE
        // Definitions for PCL_MEASURE::PCL_MEASURE_CONFIG
        constexpr  XDB::REG_ADDR_TYPE PCL_MEASURE_CONFIG = 0x780;
        XDB__REG_STRING_TYPE  PCL_MEASURE_CONFIG_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE PCL_MEASURE_CONFIG_STORE_ALL_WE = 0x80000000;
        constexpr   int PCL_MEASURE_CONFIG_STORE_ALL_WE_OFFSET = 31;
        constexpr   int PCL_MEASURE_CONFIG_STORE_ALL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PCL_MEASURE_CONFIG_AVG_COUNT_WE = 0xf000000;
        constexpr   int PCL_MEASURE_CONFIG_AVG_COUNT_WE_OFFSET = 24;
        constexpr   int PCL_MEASURE_CONFIG_AVG_COUNT_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PCL_MEASURE_CONFIG_SAMPLE_PERIOD_WE = 0xff0000;
        constexpr   int PCL_MEASURE_CONFIG_SAMPLE_PERIOD_WE_OFFSET = 16;
        constexpr   int PCL_MEASURE_CONFIG_SAMPLE_PERIOD_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PCL_MEASURE_CONFIG_STORE_ALL = 0x8000;
        constexpr   int PCL_MEASURE_CONFIG_STORE_ALL_OFFSET = 15;
        constexpr   int PCL_MEASURE_CONFIG_STORE_ALL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PCL_MEASURE_CONFIG_AVG_COUNT = 0xf00;
        constexpr   int PCL_MEASURE_CONFIG_AVG_COUNT_OFFSET = 8;
        constexpr   int PCL_MEASURE_CONFIG_AVG_COUNT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PCL_MEASURE_CONFIG_SAMPLE_PERIOD = 0xff;
        constexpr   int PCL_MEASURE_CONFIG_SAMPLE_PERIOD_OFFSET = 0;
        constexpr   int PCL_MEASURE_CONFIG_SAMPLE_PERIOD_RESET = 0x0;
        // Definitions for PCL_MEASURE::PCL_SETTLING_DELAY
        constexpr  XDB::REG_ADDR_TYPE PCL_SETTLING_DELAY = 0x784;
        XDB__REG_STRING_TYPE  PCL_SETTLING_DELAY_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE PCL_SETTLING_DELAY_VAL_WE = 0xff0000;
        constexpr   int PCL_SETTLING_DELAY_VAL_WE_OFFSET = 16;
        constexpr   XDB::REG_MASK_TYPE PCL_SETTLING_DELAY_VAL = 0xff;
        constexpr   int PCL_SETTLING_DELAY_VAL_OFFSET = 0;
        // Definitions for PCL_MEASURE::PCL_CONNECT
        constexpr  XDB::REG_ADDR_TYPE PCL_CONNECT = 0x788;
        XDB__REG_STRING_TYPE  PCL_CONNECT_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE PCL_CONNECT_ENABLE_WE = 0x200000;
        constexpr   int PCL_CONNECT_ENABLE_WE_OFFSET = 21;
        constexpr   int PCL_CONNECT_ENABLE_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PCL_CONNECT_CON_SNS_WE = 0x100000;
        constexpr   int PCL_CONNECT_CON_SNS_WE_OFFSET = 20;
        constexpr   int PCL_CONNECT_CON_SNS_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PCL_CONNECT_CON_FRC_WE = 0x80000;
        constexpr   int PCL_CONNECT_CON_FRC_WE_OFFSET = 19;
        constexpr   int PCL_CONNECT_CON_FRC_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PCL_CONNECT_CONNECT_WE = 0x40000;
        constexpr   int PCL_CONNECT_CONNECT_WE_OFFSET = 18;
        constexpr   int PCL_CONNECT_CONNECT_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PCL_CONNECT_PCL_MODE_WE = 0x30000;
        constexpr   int PCL_CONNECT_PCL_MODE_WE_OFFSET = 16;
        constexpr   int PCL_CONNECT_PCL_MODE_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PCL_CONNECT_PCL_SEL = 0xf00;
        constexpr   int PCL_CONNECT_PCL_SEL_OFFSET = 8;
        constexpr   int PCL_CONNECT_PCL_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PCL_CONNECT_ENABLE = 0x20;
        constexpr   int PCL_CONNECT_ENABLE_OFFSET = 5;
        constexpr   XDB::REG_MASK_TYPE PCL_CONNECT_CON_SNS = 0x10;
        constexpr   int PCL_CONNECT_CON_SNS_OFFSET = 4;
        constexpr   XDB::REG_MASK_TYPE PCL_CONNECT_CON_FRC = 0x8;
        constexpr   int PCL_CONNECT_CON_FRC_OFFSET = 3;
        constexpr   XDB::REG_MASK_TYPE PCL_CONNECT_CONNECT = 0x4;
        constexpr   int PCL_CONNECT_CONNECT_OFFSET = 2;
        constexpr   XDB::REG_MASK_TYPE PCL_CONNECT_PCL_MODE = 0x3;
        constexpr   int PCL_CONNECT_PCL_MODE_OFFSET = 0;
        // Definitions for PCL_MEASURE::PCL_STATUS
        constexpr  XDB::REG_ADDR_TYPE PCL_STATUS = 0x78c;
        XDB__REG_STRING_TYPE  PCL_STATUS_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE PCL_STATUS_TSD_HI_WE = 0x100000;
        constexpr   int PCL_STATUS_TSD_HI_WE_OFFSET = 20;
        constexpr   int PCL_STATUS_TSD_HI_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PCL_STATUS_TSD_LO_WE = 0x80000;
        constexpr   int PCL_STATUS_TSD_LO_WE_OFFSET = 19;
        constexpr   int PCL_STATUS_TSD_LO_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PCL_STATUS_PCL_OVLD_WE = 0x20000;
        constexpr   int PCL_STATUS_PCL_OVLD_WE_OFFSET = 17;
        constexpr   int PCL_STATUS_PCL_OVLD_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PCL_STATUS_ALM_WE = 0x10000;
        constexpr   int PCL_STATUS_ALM_WE_OFFSET = 16;
        constexpr   int PCL_STATUS_ALM_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PCL_STATUS_TSD_HI_LEV = 0x100;
        constexpr   int PCL_STATUS_TSD_HI_LEV_OFFSET = 8;
        constexpr   XDB::REG_MASK_TYPE PCL_STATUS_TSD_LO_LEV = 0x80;
        constexpr   int PCL_STATUS_TSD_LO_LEV_OFFSET = 7;
        constexpr   XDB::REG_MASK_TYPE PCL_STATUS_PCL_OLVD_LEV = 0x20;
        constexpr   int PCL_STATUS_PCL_OLVD_LEV_OFFSET = 5;
        constexpr   XDB::REG_MASK_TYPE PCL_STATUS_TSD_HI = 0x10;
        constexpr   int PCL_STATUS_TSD_HI_OFFSET = 4;
        constexpr   XDB::REG_MASK_TYPE PCL_STATUS_TSD_LO = 0x8;
        constexpr   int PCL_STATUS_TSD_LO_OFFSET = 3;
        constexpr   XDB::REG_MASK_TYPE PCL_STATUS_PCL_OVLD = 0x2;
        constexpr   int PCL_STATUS_PCL_OVLD_OFFSET = 1;
        constexpr   XDB::REG_MASK_TYPE PCL_STATUS_ALM = 0x1;
        constexpr   int PCL_STATUS_ALM_OFFSET = 0;
        // Definitions for PCL_MEASURE::PCL0_CONFIG
        constexpr  XDB::REG_ADDR_TYPE PCL0_CONFIG = 0x790;
        XDB__REG_STRING_TYPE  PCL0_CONFIG_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE PCL0_CONFIG_LO_CON_WE = 0x10000000;
        constexpr   int PCL0_CONFIG_LO_CON_WE_OFFSET = 28;
        constexpr   int PCL0_CONFIG_LO_CON_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PCL0_CONFIG_HI_CON_WE = 0x8000000;
        constexpr   int PCL0_CONFIG_HI_CON_WE_OFFSET = 27;
        constexpr   int PCL0_CONFIG_HI_CON_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PCL0_CONFIG_LO_EN_WE = 0x4000000;
        constexpr   int PCL0_CONFIG_LO_EN_WE_OFFSET = 26;
        constexpr   int PCL0_CONFIG_LO_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PCL0_CONFIG_HI_EN_WE = 0x2000000;
        constexpr   int PCL0_CONFIG_HI_EN_WE_OFFSET = 25;
        constexpr   int PCL0_CONFIG_HI_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PCL0_CONFIG_SEL_Q4_WE = 0x1000000;
        constexpr   int PCL0_CONFIG_SEL_Q4_WE_OFFSET = 24;
        constexpr   int PCL0_CONFIG_SEL_Q4_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PCL0_CONFIG_CON_SNS_WE = 0xf00000;
        constexpr   int PCL0_CONFIG_CON_SNS_WE_OFFSET = 20;
        constexpr   int PCL0_CONFIG_CON_SNS_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PCL0_CONFIG_CON_FRC_WE = 0xf0000;
        constexpr   int PCL0_CONFIG_CON_FRC_WE_OFFSET = 16;
        constexpr   int PCL0_CONFIG_CON_FRC_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PCL0_CONFIG_LO_CON = 0x1000;
        constexpr   int PCL0_CONFIG_LO_CON_OFFSET = 12;
        constexpr   int PCL0_CONFIG_LO_CON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PCL0_CONFIG_HI_CON = 0x800;
        constexpr   int PCL0_CONFIG_HI_CON_OFFSET = 11;
        constexpr   int PCL0_CONFIG_HI_CON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PCL0_CONFIG_LO_EN = 0x400;
        constexpr   int PCL0_CONFIG_LO_EN_OFFSET = 10;
        constexpr   int PCL0_CONFIG_LO_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PCL0_CONFIG_HI_EN = 0x200;
        constexpr   int PCL0_CONFIG_HI_EN_OFFSET = 9;
        constexpr   int PCL0_CONFIG_HI_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PCL0_CONFIG_SEL_Q4 = 0x100;
        constexpr   int PCL0_CONFIG_SEL_Q4_OFFSET = 8;
        constexpr   int PCL0_CONFIG_SEL_Q4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PCL0_CONFIG_CON_SNS = 0xf0;
        constexpr   int PCL0_CONFIG_CON_SNS_OFFSET = 4;
        constexpr   int PCL0_CONFIG_CON_SNS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PCL0_CONFIG_CON_FRC = 0xf;
        constexpr   int PCL0_CONFIG_CON_FRC_OFFSET = 0;
        constexpr   int PCL0_CONFIG_CON_FRC_RESET = 0x0;
        // Definitions for PCL_MEASURE::PCL1_CONFIG
        constexpr  XDB::REG_ADDR_TYPE PCL1_CONFIG = 0x794;
        XDB__REG_STRING_TYPE  PCL1_CONFIG_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE PCL1_CONFIG_LO_CON_WE = 0x10000000;
        constexpr   int PCL1_CONFIG_LO_CON_WE_OFFSET = 28;
        constexpr   int PCL1_CONFIG_LO_CON_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PCL1_CONFIG_HI_CON_WE = 0x8000000;
        constexpr   int PCL1_CONFIG_HI_CON_WE_OFFSET = 27;
        constexpr   int PCL1_CONFIG_HI_CON_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PCL1_CONFIG_LO_EN_WE = 0x4000000;
        constexpr   int PCL1_CONFIG_LO_EN_WE_OFFSET = 26;
        constexpr   int PCL1_CONFIG_LO_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PCL1_CONFIG_HI_EN_WE = 0x2000000;
        constexpr   int PCL1_CONFIG_HI_EN_WE_OFFSET = 25;
        constexpr   int PCL1_CONFIG_HI_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PCL1_CONFIG_SEL_Q4_WE = 0x1000000;
        constexpr   int PCL1_CONFIG_SEL_Q4_WE_OFFSET = 24;
        constexpr   int PCL1_CONFIG_SEL_Q4_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PCL1_CONFIG_CON_SNS_WE = 0xf00000;
        constexpr   int PCL1_CONFIG_CON_SNS_WE_OFFSET = 20;
        constexpr   int PCL1_CONFIG_CON_SNS_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PCL1_CONFIG_CON_FRC_WE = 0xf0000;
        constexpr   int PCL1_CONFIG_CON_FRC_WE_OFFSET = 16;
        constexpr   int PCL1_CONFIG_CON_FRC_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PCL1_CONFIG_LO_CON = 0x1000;
        constexpr   int PCL1_CONFIG_LO_CON_OFFSET = 12;
        constexpr   int PCL1_CONFIG_LO_CON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PCL1_CONFIG_HI_CON = 0x800;
        constexpr   int PCL1_CONFIG_HI_CON_OFFSET = 11;
        constexpr   int PCL1_CONFIG_HI_CON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PCL1_CONFIG_LO_EN = 0x400;
        constexpr   int PCL1_CONFIG_LO_EN_OFFSET = 10;
        constexpr   int PCL1_CONFIG_LO_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PCL1_CONFIG_HI_EN = 0x200;
        constexpr   int PCL1_CONFIG_HI_EN_OFFSET = 9;
        constexpr   int PCL1_CONFIG_HI_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PCL1_CONFIG_SEL_Q4 = 0x100;
        constexpr   int PCL1_CONFIG_SEL_Q4_OFFSET = 8;
        constexpr   int PCL1_CONFIG_SEL_Q4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PCL1_CONFIG_CON_SNS = 0xf0;
        constexpr   int PCL1_CONFIG_CON_SNS_OFFSET = 4;
        constexpr   int PCL1_CONFIG_CON_SNS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PCL1_CONFIG_CON_FRC = 0xf;
        constexpr   int PCL1_CONFIG_CON_FRC_OFFSET = 0;
        constexpr   int PCL1_CONFIG_CON_FRC_RESET = 0x0;
      // End Module PCL_MEASURE
      // Begin Module PORT_EXP_REGS
        // Definitions for PORT_EXP_REGS::PORT_EXP1
        constexpr  XDB::REG_ADDR_TYPE PORT_EXP1 = 0x7c0;
        XDB__REG_STRING_TYPE  PORT_EXP1_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE PORT_EXP1_PCL1_SEL_Q4 = 0x2000000;
        constexpr   int PORT_EXP1_PCL1_SEL_Q4_OFFSET = 25;
        constexpr   int PORT_EXP1_PCL1_SEL_Q4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PORT_EXP1_PCL1_HI_CON = 0x1000000;
        constexpr   int PORT_EXP1_PCL1_HI_CON_OFFSET = 24;
        constexpr   int PORT_EXP1_PCL1_HI_CON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PORT_EXP1_PCL1_CON_FRC_CH0 = 0x800000;
        constexpr   int PORT_EXP1_PCL1_CON_FRC_CH0_OFFSET = 23;
        constexpr   int PORT_EXP1_PCL1_CON_FRC_CH0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PORT_EXP1_PCL1_LO_CON = 0x400000;
        constexpr   int PORT_EXP1_PCL1_LO_CON_OFFSET = 22;
        constexpr   int PORT_EXP1_PCL1_LO_CON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PORT_EXP1_PCL0_HI_EN = 0x200000;
        constexpr   int PORT_EXP1_PCL0_HI_EN_OFFSET = 21;
        constexpr   int PORT_EXP1_PCL0_HI_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PORT_EXP1_PCL1_LO_EN = 0x100000;
        constexpr   int PORT_EXP1_PCL1_LO_EN_OFFSET = 20;
        constexpr   int PORT_EXP1_PCL1_LO_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PORT_EXP1_PCL0_HI_CON = 0x80000;
        constexpr   int PORT_EXP1_PCL0_HI_CON_OFFSET = 19;
        constexpr   int PORT_EXP1_PCL0_HI_CON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PORT_EXP1_PCL0_CON_FRC_CH2 = 0x40000;
        constexpr   int PORT_EXP1_PCL0_CON_FRC_CH2_OFFSET = 18;
        constexpr   int PORT_EXP1_PCL0_CON_FRC_CH2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PORT_EXP1_PCL0_CON_FRC_CH1 = 0x20000;
        constexpr   int PORT_EXP1_PCL0_CON_FRC_CH1_OFFSET = 17;
        constexpr   int PORT_EXP1_PCL0_CON_FRC_CH1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PORT_EXP1_PCL0_CON_FRC_CH3 = 0x10000;
        constexpr   int PORT_EXP1_PCL0_CON_FRC_CH3_OFFSET = 16;
        constexpr   int PORT_EXP1_PCL0_CON_FRC_CH3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PORT_EXP1_PCL1_CON_FRC_CH1 = 0x8000;
        constexpr   int PORT_EXP1_PCL1_CON_FRC_CH1_OFFSET = 15;
        constexpr   int PORT_EXP1_PCL1_CON_FRC_CH1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PORT_EXP1_PCL1_CON_FRC_CH2 = 0x4000;
        constexpr   int PORT_EXP1_PCL1_CON_FRC_CH2_OFFSET = 14;
        constexpr   int PORT_EXP1_PCL1_CON_FRC_CH2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PORT_EXP1_PCL1_CON_SNS_CH1 = 0x2000;
        constexpr   int PORT_EXP1_PCL1_CON_SNS_CH1_OFFSET = 13;
        constexpr   int PORT_EXP1_PCL1_CON_SNS_CH1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PORT_EXP1_PCL1_CON_SNS_CH0 = 0x1000;
        constexpr   int PORT_EXP1_PCL1_CON_SNS_CH0_OFFSET = 12;
        constexpr   int PORT_EXP1_PCL1_CON_SNS_CH0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PORT_EXP1_PCL1_CON_SNS_CH2 = 0x800;
        constexpr   int PORT_EXP1_PCL1_CON_SNS_CH2_OFFSET = 11;
        constexpr   int PORT_EXP1_PCL1_CON_SNS_CH2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PORT_EXP1_PCL1_CON_FRC_CH3 = 0x400;
        constexpr   int PORT_EXP1_PCL1_CON_FRC_CH3_OFFSET = 10;
        constexpr   int PORT_EXP1_PCL1_CON_FRC_CH3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PORT_EXP1_PCL1_CON_SNS_CH3 = 0x200;
        constexpr   int PORT_EXP1_PCL1_CON_SNS_CH3_OFFSET = 9;
        constexpr   int PORT_EXP1_PCL1_CON_SNS_CH3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PORT_EXP1_PCL0_SEL_Q4 = 0x100;
        constexpr   int PORT_EXP1_PCL0_SEL_Q4_OFFSET = 8;
        constexpr   int PORT_EXP1_PCL0_SEL_Q4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PORT_EXP1_PCL0_LO_EN = 0x80;
        constexpr   int PORT_EXP1_PCL0_LO_EN_OFFSET = 7;
        constexpr   int PORT_EXP1_PCL0_LO_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PORT_EXP1_PCL0_CON_SNS_CH2 = 0x40;
        constexpr   int PORT_EXP1_PCL0_CON_SNS_CH2_OFFSET = 6;
        constexpr   int PORT_EXP1_PCL0_CON_SNS_CH2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PORT_EXP1_PCL0_CON_SNS_CH3 = 0x20;
        constexpr   int PORT_EXP1_PCL0_CON_SNS_CH3_OFFSET = 5;
        constexpr   int PORT_EXP1_PCL0_CON_SNS_CH3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PORT_EXP1_PCL0_CON_SNS_CH1 = 0x10;
        constexpr   int PORT_EXP1_PCL0_CON_SNS_CH1_OFFSET = 4;
        constexpr   int PORT_EXP1_PCL0_CON_SNS_CH1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PORT_EXP1_PCL0_CON_SNS_CH0 = 0x8;
        constexpr   int PORT_EXP1_PCL0_CON_SNS_CH0_OFFSET = 3;
        constexpr   int PORT_EXP1_PCL0_CON_SNS_CH0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PORT_EXP1_PCL0_LO_CON = 0x4;
        constexpr   int PORT_EXP1_PCL0_LO_CON_OFFSET = 2;
        constexpr   int PORT_EXP1_PCL0_LO_CON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PORT_EXP1_PCL0_CON_FRC_CH0 = 0x2;
        constexpr   int PORT_EXP1_PCL0_CON_FRC_CH0_OFFSET = 1;
        constexpr   int PORT_EXP1_PCL0_CON_FRC_CH0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PORT_EXP1_PCL1_HI_EN = 0x1;
        constexpr   int PORT_EXP1_PCL1_HI_EN_OFFSET = 0;
        constexpr   int PORT_EXP1_PCL1_HI_EN_RESET = 0x0;
        // Definitions for PORT_EXP_REGS::PORT_EXP2
        constexpr  XDB::REG_ADDR_TYPE PORT_EXP2 = 0x7c8;
        XDB__REG_STRING_TYPE  PORT_EXP2_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE PORT_EXP2_CON_BP = 0xff000000;
        constexpr   int PORT_EXP2_CON_BP_OFFSET = 24;
        constexpr   int PORT_EXP2_CON_BP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PORT_EXP2_CBIT = 0xff0000;
        constexpr   int PORT_EXP2_CBIT_OFFSET = 16;
        constexpr   int PORT_EXP2_CBIT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PORT_EXP2_DPS_CON_CAL = 0xff00;
        constexpr   int PORT_EXP2_DPS_CON_CAL_OFFSET = 8;
        constexpr   int PORT_EXP2_DPS_CON_CAL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PORT_EXP2_PVM_BYPASS3 = 0x80;
        constexpr   int PORT_EXP2_PVM_BYPASS3_OFFSET = 7;
        constexpr   int PORT_EXP2_PVM_BYPASS3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PORT_EXP2_PVM_BYPASS6 = 0x40;
        constexpr   int PORT_EXP2_PVM_BYPASS6_OFFSET = 6;
        constexpr   int PORT_EXP2_PVM_BYPASS6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PORT_EXP2_PVM_BYPASS4 = 0x20;
        constexpr   int PORT_EXP2_PVM_BYPASS4_OFFSET = 5;
        constexpr   int PORT_EXP2_PVM_BYPASS4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PORT_EXP2_PVM_BYPASS7 = 0x10;
        constexpr   int PORT_EXP2_PVM_BYPASS7_OFFSET = 4;
        constexpr   int PORT_EXP2_PVM_BYPASS7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PORT_EXP2_PVM_BYPASS1 = 0x8;
        constexpr   int PORT_EXP2_PVM_BYPASS1_OFFSET = 3;
        constexpr   int PORT_EXP2_PVM_BYPASS1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PORT_EXP2_PVM_BYPASS0 = 0x4;
        constexpr   int PORT_EXP2_PVM_BYPASS0_OFFSET = 2;
        constexpr   int PORT_EXP2_PVM_BYPASS0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PORT_EXP2_PVM_BYPASS2 = 0x2;
        constexpr   int PORT_EXP2_PVM_BYPASS2_OFFSET = 1;
        constexpr   int PORT_EXP2_PVM_BYPASS2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PORT_EXP2_PVM_BYPASS5 = 0x1;
        constexpr   int PORT_EXP2_PVM_BYPASS5_OFFSET = 0;
        constexpr   int PORT_EXP2_PVM_BYPASS5_RESET = 0x0;
      // End Module PORT_EXP_REGS
      // Begin Module LBW_TMU_REGS_Page8
        // Definitions for LBW_TMU_REGS_Page8::TMU_LB_FREQ_CSR
        constexpr  XDB::REG_ADDR_TYPE TMU_LB_FREQ_CSR = 0x800;
        constexpr   XDB::REG_MASK_TYPE TMU_LB_FREQ_CSR_MB = 0xe0000000;
        constexpr   int TMU_LB_FREQ_CSR_MB_OFFSET = 29;
        constexpr   int TMU_LB_FREQ_CSR_MB_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TMU_LB_FREQ_CSR_RESOURCE_TYPE_WE = 0x18000000;
        constexpr   int TMU_LB_FREQ_CSR_RESOURCE_TYPE_WE_OFFSET = 27;
        constexpr   int TMU_LB_FREQ_CSR_RESOURCE_TYPE_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TMU_LB_FREQ_CSR_RESOURCE_NUMBER_WE = 0x7e00000;
        constexpr   int TMU_LB_FREQ_CSR_RESOURCE_NUMBER_WE_OFFSET = 21;
        constexpr   int TMU_LB_FREQ_CSR_RESOURCE_NUMBER_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TMU_LB_FREQ_CSR_EN_WE = 0x1c0000;
        constexpr   int TMU_LB_FREQ_CSR_EN_WE_OFFSET = 18;
        constexpr   int TMU_LB_FREQ_CSR_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TMU_LB_FREQ_CSR_TMU_WRITE_ERROR = 0x8000;
        constexpr   int TMU_LB_FREQ_CSR_TMU_WRITE_ERROR_OFFSET = 15;
        constexpr   int TMU_LB_FREQ_CSR_TMU_WRITE_ERROR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TMU_LB_FREQ_CSR_RESOURCE_TYPE = 0x1800;
        constexpr   int TMU_LB_FREQ_CSR_RESOURCE_TYPE_OFFSET = 11;
        constexpr   int TMU_LB_FREQ_CSR_RESOURCE_TYPE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TMU_LB_FREQ_CSR_RESOURCE_NUMBER = 0x7e0;
        constexpr   int TMU_LB_FREQ_CSR_RESOURCE_NUMBER_OFFSET = 5;
        constexpr   int TMU_LB_FREQ_CSR_RESOURCE_NUMBER_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TMU_LB_FREQ_CSR_EN = 0x1c;
        constexpr   int TMU_LB_FREQ_CSR_EN_OFFSET = 2;
        constexpr   int TMU_LB_FREQ_CSR_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TMU_LB_FREQ_CSR_ARMD = 0x2;
        constexpr   int TMU_LB_FREQ_CSR_ARMD_OFFSET = 1;
        constexpr   int TMU_LB_FREQ_CSR_ARMD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TMU_LB_FREQ_CSR_BSY = 0x1;
        constexpr   int TMU_LB_FREQ_CSR_BSY_OFFSET = 0;
        constexpr   int TMU_LB_FREQ_CSR_BSY_RESET = 0x0;
        // Definitions for LBW_TMU_REGS_Page8::TMU_LB_FREQ_GATE
        constexpr  XDB::REG_ADDR_TYPE TMU_LB_FREQ_GATE = 0x804;
        constexpr   XDB::REG_MASK_TYPE TMU_LB_FREQ_GATE_VAL = 0xffffffff;
        constexpr   int TMU_LB_FREQ_GATE_VAL_OFFSET = 0;
        constexpr   int TMU_LB_FREQ_GATE_VAL_RESET = 0x0;
        constexpr   double TMU_LB_FREQ_GATE_VAL_LSB = 20.0e-9;
        // Definitions for LBW_TMU_REGS_Page8::TMU_LB_FREQ_CTR
        constexpr  XDB::REG_ADDR_TYPE TMU_LB_FREQ_CTR = 0x808;
        XDB__REG_STRING_TYPE  TMU_LB_FREQ_CTR_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE TMU_LB_FREQ_CTR_OVF = 0x10000000;
        constexpr   int TMU_LB_FREQ_CTR_OVF_OFFSET = 28;
        constexpr   int TMU_LB_FREQ_CTR_OVF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TMU_LB_FREQ_CTR_CTR = 0xfffffff;
        constexpr   int TMU_LB_FREQ_CTR_CTR_OFFSET = 0;
        constexpr   int TMU_LB_FREQ_CTR_CTR_RESET = 0x0;
        // Definitions for LBW_TMU_REGS_Page8::TMU_LB_GATE_DLY
        constexpr  XDB::REG_ADDR_TYPE TMU_LB_GATE_DLY = 0x80c;
        XDB__REG_STRING_TYPE  TMU_LB_GATE_DLY_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE TMU_LB_GATE_DLY_EN_WE = 0x2000000;
        constexpr   int TMU_LB_GATE_DLY_EN_WE_OFFSET = 25;
        constexpr   int TMU_LB_GATE_DLY_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TMU_LB_GATE_DLY_CMP_WE = 0x1000000;
        constexpr   int TMU_LB_GATE_DLY_CMP_WE_OFFSET = 24;
        constexpr   int TMU_LB_GATE_DLY_CMP_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TMU_LB_GATE_DLY_DLY_WE = 0xff0000;
        constexpr   int TMU_LB_GATE_DLY_DLY_WE_OFFSET = 16;
        constexpr   int TMU_LB_GATE_DLY_DLY_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TMU_LB_GATE_DLY_EN = 0x200;
        constexpr   int TMU_LB_GATE_DLY_EN_OFFSET = 9;
        constexpr   int TMU_LB_GATE_DLY_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TMU_LB_GATE_DLY_CMP = 0x100;
        constexpr   int TMU_LB_GATE_DLY_CMP_OFFSET = 8;
        constexpr   int TMU_LB_GATE_DLY_CMP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TMU_LB_GATE_DLY_DLY = 0xff;
        constexpr   int TMU_LB_GATE_DLY_DLY_OFFSET = 0;
        constexpr   int TMU_LB_GATE_DLY_DLY_RESET = 0x0;
        constexpr   double TMU_LB_GATE_DLY_DLY_LSB = 5.0e-9;
        // Definitions for LBW_TMU_REGS_Page8::TSU_LB_CSR
        constexpr  XDB::REG_ADDR_TYPE TSU_LB_CSR = 0x810;
        constexpr   XDB::REG_MASK_TYPE TSU_LB_CSR_RSRC_TYPE_WE = 0x18000000;
        constexpr   int TSU_LB_CSR_RSRC_TYPE_WE_OFFSET = 27;
        constexpr   int TSU_LB_CSR_RSRC_TYPE_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TSU_LB_CSR_RSRC_NUM_WE = 0x7e00000;
        constexpr   int TSU_LB_CSR_RSRC_NUM_WE_OFFSET = 21;
        constexpr   int TSU_LB_CSR_RSRC_NUM_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TSU_LB_CSR_EN_WE = 0x1c0000;
        constexpr   int TSU_LB_CSR_EN_WE_OFFSET = 18;
        constexpr   int TSU_LB_CSR_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TSU_LB_CSR_TSU_WR_ERR = 0x8000;
        constexpr   int TSU_LB_CSR_TSU_WR_ERR_OFFSET = 15;
        constexpr   int TSU_LB_CSR_TSU_WR_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TSU_LB_CSR_RSRC_TYPE = 0x1800;
        constexpr   int TSU_LB_CSR_RSRC_TYPE_OFFSET = 11;
        constexpr   int TSU_LB_CSR_RSRC_TYPE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TSU_LB_CSR_RSRC_NUM = 0x7e0;
        constexpr   int TSU_LB_CSR_RSRC_NUM_OFFSET = 5;
        constexpr   int TSU_LB_CSR_RSRC_NUM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TSU_LB_CSR_EN = 0x1c;
        constexpr   int TSU_LB_CSR_EN_OFFSET = 2;
        constexpr   int TSU_LB_CSR_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TSU_LB_CSR_WT = 0x2;
        constexpr   int TSU_LB_CSR_WT_OFFSET = 1;
        constexpr   int TSU_LB_CSR_WT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TSU_LB_CSR_BSY = 0x1;
        constexpr   int TSU_LB_CSR_BSY_OFFSET = 0;
        constexpr   int TSU_LB_CSR_BSY_RESET = 0x0;
        // Definitions for LBW_TMU_REGS_Page8::TSU_LB_STMP
        constexpr  XDB::REG_ADDR_TYPE TSU_LB_STMP = 0x814;
        constexpr   XDB::REG_MASK_TYPE TSU_LB_STMP_DAT = 0xfffffff;
        constexpr   int TSU_LB_STMP_DAT_OFFSET = 0;
        constexpr   int TSU_LB_STMP_DAT_RESET = 0x0;
        constexpr   double TSU_LB_STMP_DAT_LSB = 20.0e-9;
        // Definitions for LBW_TMU_REGS_Page8::TSU_LB_ADDR
        constexpr  XDB::REG_ADDR_TYPE TSU_LB_ADDR = 0x818;
        XDB__REG_STRING_TYPE  TSU_LB_ADDR_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE TSU_LB_ADDR_ADR = 0x1ff;
        constexpr   int TSU_LB_ADDR_ADR_OFFSET = 0;
        // Definitions for LBW_TMU_REGS_Page8::TSU_LB_MEM
        constexpr  XDB::REG_ADDR_TYPE TSU_LB_MEM = 0x81c;
        XDB__REG_STRING_TYPE  TSU_LB_MEM_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE TSU_LB_MEM_CHR = 0x80000000;
        constexpr   int TSU_LB_MEM_CHR_OFFSET = 31;
        constexpr   XDB::REG_MASK_TYPE TSU_LB_MEM_CHF = 0x40000000;
        constexpr   int TSU_LB_MEM_CHF_OFFSET = 30;
        constexpr   XDB::REG_MASK_TYPE TSU_LB_MEM_CLF = 0x20000000;
        constexpr   int TSU_LB_MEM_CLF_OFFSET = 29;
        constexpr   XDB::REG_MASK_TYPE TSU_LB_MEM_CLR = 0x10000000;
        constexpr   int TSU_LB_MEM_CLR_OFFSET = 28;
        constexpr   XDB::REG_MASK_TYPE TSU_LB_MEM_DATA = 0xfffffff;
        constexpr   int TSU_LB_MEM_DATA_OFFSET = 0;
        // Definitions for LBW_TMU_REGS_Page8::TSU_LB_CAPT_ADDR
        constexpr  XDB::REG_ADDR_TYPE TSU_LB_CAPT_ADDR = 0x820;
        XDB__REG_STRING_TYPE  TSU_LB_CAPT_ADDR_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE TSU_LB_CAPT_ADDR_VAL = 0x1ff;
        constexpr   int TSU_LB_CAPT_ADDR_VAL_OFFSET = 0;
        constexpr   int TSU_LB_CAPT_ADDR_VAL_RESET = 0x0;
        // Definitions for LBW_TMU_REGS_Page8::TSU_LB_REQ_SMPL
        constexpr  XDB::REG_ADDR_TYPE TSU_LB_REQ_SMPL = 0x824;
        XDB__REG_STRING_TYPE  TSU_LB_REQ_SMPL_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE TSU_LB_REQ_SMPL_VAL = 0x1ff;
        constexpr   int TSU_LB_REQ_SMPL_VAL_OFFSET = 0;
        constexpr   int TSU_LB_REQ_SMPL_VAL_RESET = 0x0;
        // Definitions for LBW_TMU_REGS_Page8::TSU_LB_MODE
        constexpr  XDB::REG_ADDR_TYPE TSU_LB_MODE = 0x828;
        XDB__REG_STRING_TYPE  TSU_LB_MODE_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE TSU_LB_MODE_CHR_WE = 0x2000000;
        constexpr   int TSU_LB_MODE_CHR_WE_OFFSET = 25;
        constexpr   int TSU_LB_MODE_CHR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TSU_LB_MODE_CHF_WE = 0x1000000;
        constexpr   int TSU_LB_MODE_CHF_WE_OFFSET = 24;
        constexpr   int TSU_LB_MODE_CHF_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TSU_LB_MODE_CLF_WE = 0x800000;
        constexpr   int TSU_LB_MODE_CLF_WE_OFFSET = 23;
        constexpr   int TSU_LB_MODE_CLF_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TSU_LB_MODE_CLR_WE = 0x400000;
        constexpr   int TSU_LB_MODE_CLR_WE_OFFSET = 22;
        constexpr   int TSU_LB_MODE_CLR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TSU_LB_MODE_REC_WE = 0x1c0000;
        constexpr   int TSU_LB_MODE_REC_WE_OFFSET = 18;
        constexpr   int TSU_LB_MODE_REC_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TSU_LB_MODE_BUSY_WE = 0x20000;
        constexpr   int TSU_LB_MODE_BUSY_WE_OFFSET = 17;
        constexpr   int TSU_LB_MODE_BUSY_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TSU_LB_MODE_CPOH = 0x800;
        constexpr   int TSU_LB_MODE_CPOH_OFFSET = 11;
        constexpr   int TSU_LB_MODE_CPOH_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TSU_LB_MODE_CPOL = 0x400;
        constexpr   int TSU_LB_MODE_CPOL_OFFSET = 10;
        constexpr   int TSU_LB_MODE_CPOL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TSU_LB_MODE_CHR = 0x200;
        constexpr   int TSU_LB_MODE_CHR_OFFSET = 9;
        constexpr   int TSU_LB_MODE_CHR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TSU_LB_MODE_CHF = 0x100;
        constexpr   int TSU_LB_MODE_CHF_OFFSET = 8;
        constexpr   int TSU_LB_MODE_CHF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TSU_LB_MODE_CLF = 0x80;
        constexpr   int TSU_LB_MODE_CLF_OFFSET = 7;
        constexpr   int TSU_LB_MODE_CLF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TSU_LB_MODE_CLR = 0x40;
        constexpr   int TSU_LB_MODE_CLR_OFFSET = 6;
        constexpr   int TSU_LB_MODE_CLR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TSU_LB_MODE_REC = 0x1c;
        constexpr   int TSU_LB_MODE_REC_OFFSET = 2;
        constexpr   int TSU_LB_MODE_REC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TSU_LB_MODE_BUSY = 0x2;
        constexpr   int TSU_LB_MODE_BUSY_OFFSET = 1;
        constexpr   int TSU_LB_MODE_BUSY_RESET = 0x0;
      // End Module LBW_TMU_REGS_Page8
      // Begin Module OVERLOAD_PROT
        // Definitions for OVERLOAD_PROT::PWR_BLK0
        constexpr  XDB::REG_ADDR_TYPE PWR_BLK0 = 0x300;
        XDB__REG_STRING_TYPE  PWR_BLK0_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE PWR_BLK0_VAL = 0xffff;
        constexpr   int PWR_BLK0_VAL_OFFSET = 0;
        constexpr   int PWR_BLK0_VAL_RESET = 0x0;
        // Definitions for OVERLOAD_PROT::PWR_BLK1
        constexpr  XDB::REG_ADDR_TYPE PWR_BLK1 = 0x304;
        XDB__REG_STRING_TYPE  PWR_BLK1_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE PWR_BLK1_VAL = 0xffff;
        constexpr   int PWR_BLK1_VAL_OFFSET = 0;
        constexpr   int PWR_BLK1_VAL_RESET = 0x0;
        // Definitions for OVERLOAD_PROT::PWR_BLK2
        constexpr  XDB::REG_ADDR_TYPE PWR_BLK2 = 0x308;
        XDB__REG_STRING_TYPE  PWR_BLK2_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE PWR_BLK2_VAL = 0xffff;
        constexpr   int PWR_BLK2_VAL_OFFSET = 0;
        constexpr   int PWR_BLK2_VAL_RESET = 0x0;
        // Definitions for OVERLOAD_PROT::PWR_BLK3
        constexpr  XDB::REG_ADDR_TYPE PWR_BLK3 = 0x30c;
        XDB__REG_STRING_TYPE  PWR_BLK3_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE PWR_BLK3_VAL = 0xffff;
        constexpr   int PWR_BLK3_VAL_OFFSET = 0;
        constexpr   int PWR_BLK3_VAL_RESET = 0x0;
        // Definitions for OVERLOAD_PROT::PWR_BLK4
        constexpr  XDB::REG_ADDR_TYPE PWR_BLK4 = 0x310;
        XDB__REG_STRING_TYPE  PWR_BLK4_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE PWR_BLK4_VAL = 0xffff;
        constexpr   int PWR_BLK4_VAL_OFFSET = 0;
        constexpr   int PWR_BLK4_VAL_RESET = 0x0;
        // Definitions for OVERLOAD_PROT::PWR_CUR_FPGA
        constexpr  XDB::REG_ADDR_TYPE PWR_CUR_FPGA = 0x314;
        XDB__REG_STRING_TYPE  PWR_CUR_FPGA_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE PWR_CUR_FPGA_VAL = 0xffff;
        constexpr   int PWR_CUR_FPGA_VAL_OFFSET = 0;
        constexpr   int PWR_CUR_FPGA_VAL_RESET = 0x0;
        // Definitions for OVERLOAD_PROT::PWR_OTHER_FPGA
        constexpr  XDB::REG_ADDR_TYPE PWR_OTHER_FPGA = 0x318;
        XDB__REG_STRING_TYPE  PWR_OTHER_FPGA_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE PWR_OTHER_FPGA_VAL = 0xffff;
        constexpr   int PWR_OTHER_FPGA_VAL_OFFSET = 0;
        constexpr   int PWR_OTHER_FPGA_VAL_RESET = 0x0;
        // Definitions for OVERLOAD_PROT::TOTAL_CALCULATED_POWER
        constexpr  XDB::REG_ADDR_TYPE TOTAL_CALCULATED_POWER = 0x31c;
        XDB__REG_STRING_TYPE  TOTAL_CALCULATED_POWER_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE TOTAL_CALCULATED_POWER_VAL = 0xffff;
        constexpr   int TOTAL_CALCULATED_POWER_VAL_OFFSET = 0;
        constexpr   int TOTAL_CALCULATED_POWER_VAL_RESET = 0x0;
        // Definitions for OVERLOAD_PROT::PWR_LIMIT_CODE
        constexpr  XDB::REG_ADDR_TYPE PWR_LIMIT_CODE = 0x320;
        XDB__REG_STRING_TYPE  PWR_LIMIT_CODE_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE PWR_LIMIT_CODE_VAL = 0xffff;
        constexpr   int PWR_LIMIT_CODE_VAL_OFFSET = 0;
        // Definitions for OVERLOAD_PROT::PWR_LIMIT
        constexpr  XDB::REG_ADDR_TYPE PWR_LIMIT = 0x324;
        XDB__REG_STRING_TYPE  PWR_LIMIT_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE PWR_LIMIT_VAL = 0xffff;
        constexpr   int PWR_LIMIT_VAL_OFFSET = 0;
        constexpr   int PWR_LIMIT_VAL_RESET = 0x960;
      // End Module OVERLOAD_PROT
      // Begin Module CURRENT_CLAMPS
        // Definitions for CURRENT_CLAMPS::CLL_DAC
        constexpr  XDB::REG_ADDR_TYPE CLL_DAC = 0x560;
        XDB__REG_STRING_TYPE  CLL_DAC_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE CLL_DAC_VAL = 0xffffffff;
        constexpr   int CLL_DAC_VAL_OFFSET = 0;
        // Definitions for CURRENT_CLAMPS::CLH_DAC
        constexpr  XDB::REG_ADDR_TYPE CLH_DAC = 0x564;
        XDB__REG_STRING_TYPE  CLH_DAC_RESOURCES = "0-39";
        constexpr   XDB::REG_MASK_TYPE CLH_DAC_VAL = 0xffffffff;
        constexpr   int CLH_DAC_VAL_OFFSET = 0;
      // End Module CURRENT_CLAMPS
      // Begin Module TRIGGER_STATUS
        // Definitions for TRIGGER_STATUS::EVENTS_SKIPPED
        constexpr  XDB::REG_ADDR_TYPE EVENTS_SKIPPED = 0x540;
        constexpr   XDB::REG_MASK_TYPE EVENTS_SKIPPED_FAIL = 0xffff;
        constexpr   int EVENTS_SKIPPED_FAIL_OFFSET = 0;
        constexpr   int EVENTS_SKIPPED_FAIL_RESET = 0x0;
        // Definitions for TRIGGER_STATUS::ADC_EVENTS_SKIPPED
        constexpr  XDB::REG_ADDR_TYPE ADC_EVENTS_SKIPPED = 0x544;
        constexpr   XDB::REG_MASK_TYPE ADC_EVENTS_SKIPPED_FAIL = 0xffff;
        constexpr   int ADC_EVENTS_SKIPPED_FAIL_OFFSET = 0;
        constexpr   int ADC_EVENTS_SKIPPED_FAIL_RESET = 0x0;
        // End Module TRIGGER_STATUS
#ifdef INSTALL_REGTABLE
        void installRegTable(XDB::RegisterTable *tbl) {
            XDB::RegisterTable &myRegs = tbl->addLevel("HAWK");
            // Module DPS_FPGA_Common_Page1
            myRegs.add(new XDB::RegisterInfo("BUSY_FLAGS", BUSY_FLAGS, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DPS_ADC_CONFIG", DPS_ADC_CONFIG, 0, 0x70007),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(DPS_ADC_CONFIG_OS_WE), static_cast<unsigned int>(DPS_ADC_CONFIG_OS), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DPS_ALARM_1", DPS_ALARM_1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DPS_ALARM_2", DPS_ALARM_2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("EVENT_TIMER", EVENT_TIMER, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("FPGA_BUILD_DATE", FPGA_BUILD_DATE, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("FPGA_STATUS", FPGA_STATUS, 0, 0x4180418),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(FPGA_STATUS_PWR_OVLD_LATCHED_WE), static_cast<unsigned int>(FPGA_STATUS_PWR_OVLD_LATCHED),
                           "WE", static_cast<unsigned int>(FPGA_STATUS_DPS_FULL_WE), static_cast<unsigned int>(FPGA_STATUS_DPS_FULL),
                           "WE", static_cast<unsigned int>(FPGA_STATUS_EVNT_OVLD_WE), static_cast<unsigned int>(FPGA_STATUS_EVNT_OVLD), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("PCL_ADC_CONFIG", PCL_ADC_CONFIG, 0, 0xf000f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(PCL_ADC_CONFIG_RANGE_WE), static_cast<unsigned int>(PCL_ADC_CONFIG_RANGE),
                           "WE", static_cast<unsigned int>(PCL_ADC_CONFIG_OS_WE), static_cast<unsigned int>(PCL_ADC_CONFIG_OS), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("PCL_ALARM", PCL_ALARM, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("RESET_AD5560", RESET_AD5560, 0, 0x10001),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(RESET_AD5560_RESET_WE), static_cast<unsigned int>(RESET_AD5560_RESET),
                           "W", static_cast<unsigned int>(RESET_AD5560_RESET), static_cast<unsigned int>(RESET_AD5560_RESET), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SEG_DIAG", SEG_DIAG, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("TEST_REG", TEST_REG, 0, 0xffffffff));
            // Module DDR2_Memory_Page2
            myRegs.add(new XDB::RegisterInfo("CAPTURE_MEMORY_DATA", CAPTURE_MEMORY_DATA, "0-39", 0xffffffff),
                       new XDB::MemHydrant(65535,DDR_CAPTURE_POINTER,DDR_CAPTURE_POINTER_ADR));
            myRegs.add(new XDB::RegisterInfo("DDR_CAPTURE_POINTER", DDR_CAPTURE_POINTER, "0-39", 0xffff));
            myRegs.add(new XDB::RegisterInfo("DDR_SOURCE_POINTER", DDR_SOURCE_POINTER, "0-39", 0xffff));
            myRegs.add(new XDB::RegisterInfo("DDR_STATUS", DDR_STATUS, "0-39", 0x1fe01fe),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(DDR_STATUS_SRC_ERROR_WE), static_cast<unsigned int>(DDR_STATUS_SRC_ERROR),
                           "WE", static_cast<unsigned int>(DDR_STATUS_SRC_OVERFLOW_WE), static_cast<unsigned int>(DDR_STATUS_SRC_OVERFLOW),
                           "WE", static_cast<unsigned int>(DDR_STATUS_CAP_WR_ERROR_WE), static_cast<unsigned int>(DDR_STATUS_CAP_WR_ERROR),
                           "WE", static_cast<unsigned int>(DDR_STATUS_CAP_WR_UNDERRUN_WE), static_cast<unsigned int>(DDR_STATUS_CAP_WR_UNDERRUN),
                           "WE", static_cast<unsigned int>(DDR_STATUS_WR_ERROR_WE), static_cast<unsigned int>(DDR_STATUS_WR_ERROR),
                           "WE", static_cast<unsigned int>(DDR_STATUS_WR_UNDERRUN_WE), static_cast<unsigned int>(DDR_STATUS_WR_UNDERRUN),
                           "WE", static_cast<unsigned int>(DDR_STATUS_RD_ERROR_WE), static_cast<unsigned int>(DDR_STATUS_RD_ERROR),
                           "WE", static_cast<unsigned int>(DDR_STATUS_RD_OVERFLOW_WE), static_cast<unsigned int>(DDR_STATUS_RD_OVERFLOW),
                           "RC", static_cast<unsigned int>(DDR_STATUS_SRC_ERROR), static_cast<unsigned int>(DDR_STATUS_SRC_ERROR),
                           "RC", static_cast<unsigned int>(DDR_STATUS_SRC_OVERFLOW), static_cast<unsigned int>(DDR_STATUS_SRC_OVERFLOW),
                           "RC", static_cast<unsigned int>(DDR_STATUS_CAP_WR_ERROR), static_cast<unsigned int>(DDR_STATUS_CAP_WR_ERROR),
                           "RC", static_cast<unsigned int>(DDR_STATUS_CAP_WR_UNDERRUN), static_cast<unsigned int>(DDR_STATUS_CAP_WR_UNDERRUN),
                           "RC", static_cast<unsigned int>(DDR_STATUS_WR_ERROR), static_cast<unsigned int>(DDR_STATUS_WR_ERROR),
                           "RC", static_cast<unsigned int>(DDR_STATUS_WR_UNDERRUN), static_cast<unsigned int>(DDR_STATUS_WR_UNDERRUN),
                           "RC", static_cast<unsigned int>(DDR_STATUS_RD_ERROR), static_cast<unsigned int>(DDR_STATUS_RD_ERROR),
                           "RC", static_cast<unsigned int>(DDR_STATUS_RD_OVERFLOW), static_cast<unsigned int>(DDR_STATUS_RD_OVERFLOW), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SOURCE_MEMORY_DATA", SOURCE_MEMORY_DATA, "0-39", 0xffffffff),
                       new XDB::MemHydrant(65535,DDR_SOURCE_POINTER,DDR_SOURCE_POINTER_ADR));
            // Module AD5560_REGS
            myRegs.add(new XDB::RegisterInfo("AD5560_CLH_DAC_C", AD5560_CLH_DAC_C, "0-39", 0xffff));
            myRegs.add(new XDB::RegisterInfo("AD5560_CLH_DAC_M", AD5560_CLH_DAC_M, "0-39", 0xffff));
            myRegs.add(new XDB::RegisterInfo("AD5560_CLH_DAC_X1", AD5560_CLH_DAC_X1, "0-39", 0xffff));
            myRegs.add(new XDB::RegisterInfo("AD5560_CLL_DAC_C", AD5560_CLL_DAC_C, "0-39", 0xffff));
            myRegs.add(new XDB::RegisterInfo("AD5560_CLL_DAC_M", AD5560_CLL_DAC_M, "0-39", 0xffff));
            myRegs.add(new XDB::RegisterInfo("AD5560_CLL_DAC_X1", AD5560_CLL_DAC_X1, "0-39", 0xffff));
            myRegs.add(new XDB::RegisterInfo("AD5560_COMP_REG1", AD5560_COMP_REG1, "0-39", 0xff80ff80),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(AD5560_COMP_REG1_CDUT_WE), static_cast<unsigned int>(AD5560_COMP_REG1_CDUT),
                           "WE", static_cast<unsigned int>(AD5560_COMP_REG1_ESR_WE), static_cast<unsigned int>(AD5560_COMP_REG1_ESR),
                           "WE", static_cast<unsigned int>(AD5560_COMP_REG1_SAFEMODE_WE), static_cast<unsigned int>(AD5560_COMP_REG1_SAFEMODE), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("AD5560_COMP_REG2", AD5560_COMP_REG2, "0-39", 0xfffefffe),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(AD5560_COMP_REG2_MC_WE), static_cast<unsigned int>(AD5560_COMP_REG2_MC_WE),
                           "WE", static_cast<unsigned int>(AD5560_COMP_REG2_RZ_WE), static_cast<unsigned int>(AD5560_COMP_REG2_RZ),
                           "WE", static_cast<unsigned int>(AD5560_COMP_REG2_RP_WE), static_cast<unsigned int>(AD5560_COMP_REG2_RP),
                           "WE", static_cast<unsigned int>(AD5560_COMP_REG2_GM_WE), static_cast<unsigned int>(AD5560_COMP_REG2_GM),
                           "WE", static_cast<unsigned int>(AD5560_COMP_REG2_CF_WE), static_cast<unsigned int>(AD5560_COMP_REG2_CF),
                           "WE", static_cast<unsigned int>(AD5560_COMP_REG2_CC3_WE), static_cast<unsigned int>(AD5560_COMP_REG2_CC3),
                           "WE", static_cast<unsigned int>(AD5560_COMP_REG2_CC2_WE), static_cast<unsigned int>(AD5560_COMP_REG2_CC2),
                           "WE", static_cast<unsigned int>(AD5560_COMP_REG2_CC1_WE), static_cast<unsigned int>(AD5560_COMP_REG2_CC1), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("AD5560_CPH_DAC_C", AD5560_CPH_DAC_C, "0-39", 0xffff));
            myRegs.add(new XDB::RegisterInfo("AD5560_CPH_DAC_C_250UA", AD5560_CPH_DAC_C_250UA, "0-39", 0xffff));
            myRegs.add(new XDB::RegisterInfo("AD5560_CPH_DAC_C_25MA", AD5560_CPH_DAC_C_25MA, "0-39", 0xffff));
            myRegs.add(new XDB::RegisterInfo("AD5560_CPH_DAC_C_25UA", AD5560_CPH_DAC_C_25UA, "0-39", 0xffff));
            myRegs.add(new XDB::RegisterInfo("AD5560_CPH_DAC_C_2_5MA", AD5560_CPH_DAC_C_2_5MA, "0-39", 0xffff));
            myRegs.add(new XDB::RegisterInfo("AD5560_CPH_DAC_C_5UA", AD5560_CPH_DAC_C_5UA, "0-39", 0xffff));
            myRegs.add(new XDB::RegisterInfo("AD5560_CPH_DAC_C_EXT_R1", AD5560_CPH_DAC_C_EXT_R1, "0-39", 0xffff));
            myRegs.add(new XDB::RegisterInfo("AD5560_CPH_DAC_C_EXT_R2", AD5560_CPH_DAC_C_EXT_R2, "0-39", 0xffff));
            myRegs.add(new XDB::RegisterInfo("AD5560_CPH_DAC_M", AD5560_CPH_DAC_M, "0-39", 0xffff));
            myRegs.add(new XDB::RegisterInfo("AD5560_CPH_DAC_M_250UA", AD5560_CPH_DAC_M_250UA, "0-39", 0xffff));
            myRegs.add(new XDB::RegisterInfo("AD5560_CPH_DAC_M_25MA", AD5560_CPH_DAC_M_25MA, "0-39", 0xffff));
            myRegs.add(new XDB::RegisterInfo("AD5560_CPH_DAC_M_25UA", AD5560_CPH_DAC_M_25UA, "0-39", 0xffff));
            myRegs.add(new XDB::RegisterInfo("AD5560_CPH_DAC_M_2_5MA", AD5560_CPH_DAC_M_2_5MA, "0-39", 0xffff));
            myRegs.add(new XDB::RegisterInfo("AD5560_CPH_DAC_M_5UA", AD5560_CPH_DAC_M_5UA, "0-39", 0xffff));
            myRegs.add(new XDB::RegisterInfo("AD5560_CPH_DAC_M_EXT_R1", AD5560_CPH_DAC_M_EXT_R1, "0-39", 0xffff));
            myRegs.add(new XDB::RegisterInfo("AD5560_CPH_DAC_M_EXT_R2", AD5560_CPH_DAC_M_EXT_R2, "0-39", 0xffff));
            myRegs.add(new XDB::RegisterInfo("AD5560_CPH_DAC_X1", AD5560_CPH_DAC_X1, "0-39", 0xffff));
            myRegs.add(new XDB::RegisterInfo("AD5560_CPH_DAC_X1_250UA", AD5560_CPH_DAC_X1_250UA, "0-39", 0xffff));
            myRegs.add(new XDB::RegisterInfo("AD5560_CPH_DAC_X1_25MA", AD5560_CPH_DAC_X1_25MA, "0-39", 0xffff));
            myRegs.add(new XDB::RegisterInfo("AD5560_CPH_DAC_X1_25UA", AD5560_CPH_DAC_X1_25UA, "0-39", 0xffff));
            myRegs.add(new XDB::RegisterInfo("AD5560_CPH_DAC_X1_2_5MA", AD5560_CPH_DAC_X1_2_5MA, "0-39", 0xffff));
            myRegs.add(new XDB::RegisterInfo("AD5560_CPH_DAC_X1_5UA", AD5560_CPH_DAC_X1_5UA, "0-39", 0xffff));
            myRegs.add(new XDB::RegisterInfo("AD5560_CPH_DAC_X1_EXT_R1", AD5560_CPH_DAC_X1_EXT_R1, "0-39", 0xffff));
            myRegs.add(new XDB::RegisterInfo("AD5560_CPH_DAC_X1_EXT_R2", AD5560_CPH_DAC_X1_EXT_R2, "0-39", 0xffff));
            myRegs.add(new XDB::RegisterInfo("AD5560_CPL_DAC_C", AD5560_CPL_DAC_C, "0-39", 0xffff));
            myRegs.add(new XDB::RegisterInfo("AD5560_CPL_DAC_C_250UA", AD5560_CPL_DAC_C_250UA, "0-39", 0xffff));
            myRegs.add(new XDB::RegisterInfo("AD5560_CPL_DAC_C_25MA", AD5560_CPL_DAC_C_25MA, "0-39", 0xffff));
            myRegs.add(new XDB::RegisterInfo("AD5560_CPL_DAC_C_25UA", AD5560_CPL_DAC_C_25UA, "0-39", 0xffff));
            myRegs.add(new XDB::RegisterInfo("AD5560_CPL_DAC_C_2_5MA", AD5560_CPL_DAC_C_2_5MA, "0-39", 0xffff));
            myRegs.add(new XDB::RegisterInfo("AD5560_CPL_DAC_C_5UA", AD5560_CPL_DAC_C_5UA, "0-39", 0xffff));
            myRegs.add(new XDB::RegisterInfo("AD5560_CPL_DAC_C_EXT_R1", AD5560_CPL_DAC_C_EXT_R1, "0-39", 0xffff));
            myRegs.add(new XDB::RegisterInfo("AD5560_CPL_DAC_C_EXT_R2", AD5560_CPL_DAC_C_EXT_R2, "0-39", 0xffff));
            myRegs.add(new XDB::RegisterInfo("AD5560_CPL_DAC_M", AD5560_CPL_DAC_M, "0-39", 0xffff));
            myRegs.add(new XDB::RegisterInfo("AD5560_CPL_DAC_M_250UA", AD5560_CPL_DAC_M_250UA, "0-39", 0xffff));
            myRegs.add(new XDB::RegisterInfo("AD5560_CPL_DAC_M_25MA", AD5560_CPL_DAC_M_25MA, "0-39", 0xffff));
            myRegs.add(new XDB::RegisterInfo("AD5560_CPL_DAC_M_25UA", AD5560_CPL_DAC_M_25UA, "0-39", 0xffff));
            myRegs.add(new XDB::RegisterInfo("AD5560_CPL_DAC_M_2_5MA", AD5560_CPL_DAC_M_2_5MA, "0-39", 0xffff));
            myRegs.add(new XDB::RegisterInfo("AD5560_CPL_DAC_M_5UA", AD5560_CPL_DAC_M_5UA, "0-39", 0xffff));
            myRegs.add(new XDB::RegisterInfo("AD5560_CPL_DAC_M_EXT_R1", AD5560_CPL_DAC_M_EXT_R1, "0-39", 0xffff));
            myRegs.add(new XDB::RegisterInfo("AD5560_CPL_DAC_M_EXT_R2", AD5560_CPL_DAC_M_EXT_R2, "0-39", 0xffff));
            myRegs.add(new XDB::RegisterInfo("AD5560_CPL_DAC_X1", AD5560_CPL_DAC_X1, "0-39", 0xffff));
            myRegs.add(new XDB::RegisterInfo("AD5560_CPL_DAC_X1_250UA", AD5560_CPL_DAC_X1_250UA, "0-39", 0xffff));
            myRegs.add(new XDB::RegisterInfo("AD5560_CPL_DAC_X1_25MA", AD5560_CPL_DAC_X1_25MA, "0-39", 0xffff));
            myRegs.add(new XDB::RegisterInfo("AD5560_CPL_DAC_X1_25UA", AD5560_CPL_DAC_X1_25UA, "0-39", 0xffff));
            myRegs.add(new XDB::RegisterInfo("AD5560_CPL_DAC_X1_2_5MA", AD5560_CPL_DAC_X1_2_5MA, "0-39", 0xffff));
            myRegs.add(new XDB::RegisterInfo("AD5560_CPL_DAC_X1_5UA", AD5560_CPL_DAC_X1_5UA, "0-39", 0xffff));
            myRegs.add(new XDB::RegisterInfo("AD5560_CPL_DAC_X1_EXT_R1", AD5560_CPL_DAC_X1_EXT_R1, "0-39", 0xffff));
            myRegs.add(new XDB::RegisterInfo("AD5560_CPL_DAC_X1_EXT_R2", AD5560_CPL_DAC_X1_EXT_R2, "0-39", 0xffff));
            myRegs.add(new XDB::RegisterInfo("AD5560_DGS_DAC", AD5560_DGS_DAC, "0-39", 0xffff));
            myRegs.add(new XDB::RegisterInfo("AD5560_DIAG_REG", AD5560_DIAG_REG, "0-39", 0xffe0ffe0),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(AD5560_DIAG_REG_DIAG_WE), static_cast<unsigned int>(AD5560_DIAG_REG_DIAG),
                           "WE", static_cast<unsigned int>(AD5560_DIAG_REG_TSENSE_WE), static_cast<unsigned int>(AD5560_DIAG_REG_TSENSE),
                           "WE", static_cast<unsigned int>(AD5560_DIAG_REG_TESTFORCE_WE), static_cast<unsigned int>(AD5560_DIAG_REG_TESTFORCE), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("AD5560_DPS_REG1", AD5560_DPS_REG1, "0-39", 0xfff0fff0),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(AD5560_DPS_REG1_SW_INH_WE), static_cast<unsigned int>(AD5560_DPS_REG1_SW_INH),
                           "WE", static_cast<unsigned int>(AD5560_DPS_REG1_R14_WE), static_cast<unsigned int>(AD5560_DPS_REG1_R14),
                           "WE", static_cast<unsigned int>(AD5560_DPS_REG1_I_WE), static_cast<unsigned int>(AD5560_DPS_REG1_I),
                           "WE", static_cast<unsigned int>(AD5560_DPS_REG1_CMP_WE), static_cast<unsigned int>(AD5560_DPS_REG1_CMP),
                           "WE", static_cast<unsigned int>(AD5560_DPS_REG1_ME_WE), static_cast<unsigned int>(AD5560_DPS_REG1_ME),
                           "WE", static_cast<unsigned int>(AD5560_DPS_REG1_CLEN_WE), static_cast<unsigned int>(AD5560_DPS_REG1_CLEN), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("AD5560_DPS_REG2", AD5560_DPS_REG2, "0-39", 0xff80ff80),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(AD5560_DPS_REG2_SF0_WE), static_cast<unsigned int>(AD5560_DPS_REG2_SF0),
                           "WE", static_cast<unsigned int>(AD5560_DPS_REG2_SR_WE), static_cast<unsigned int>(AD5560_DPS_REG2_SR),
                           "WE", static_cast<unsigned int>(AD5560_DPS_REG2_GPO_WE), static_cast<unsigned int>(AD5560_DPS_REG2_GPO),
                           "WE", static_cast<unsigned int>(AD5560_DPS_REG2_SLAVE_WE), static_cast<unsigned int>(AD5560_DPS_REG2_SLAVE),
                           "WE", static_cast<unsigned int>(AD5560_DPS_REG2_INT10K_WE), static_cast<unsigned int>(AD5560_DPS_REG2_INT10K),
                           "WE", static_cast<unsigned int>(AD5560_DPS_REG2_GUARD_WE), static_cast<unsigned int>(AD5560_DPS_REG2_GUARD), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("AD5560_ENABLE_RAMP", AD5560_ENABLE_RAMP, "0-39", 0xffff));
            myRegs.add(new XDB::RegisterInfo("AD5560_FIN_DAC_C", AD5560_FIN_DAC_C, "0-39", 0xffff));
            myRegs.add(new XDB::RegisterInfo("AD5560_FIN_DAC_M", AD5560_FIN_DAC_M, "0-39", 0xffff));
            myRegs.add(new XDB::RegisterInfo("AD5560_FIN_DAC_X1", AD5560_FIN_DAC_X1, "0-39", 0xffff));
            myRegs.add(new XDB::RegisterInfo("AD5560_INT_RAMP", AD5560_INT_RAMP, "0-39", 0xffff));
            myRegs.add(new XDB::RegisterInfo("AD5560_NOP", AD5560_NOP, "0-39", 0xffff));
            myRegs.add(new XDB::RegisterInfo("AD5560_OFFSET_DAC_X", AD5560_OFFSET_DAC_X, "0-39", 0xffff));
            myRegs.add(new XDB::RegisterInfo("AD5560_OSD_DAC_X", AD5560_OSD_DAC_X, "0-39", 0xffff));
            myRegs.add(new XDB::RegisterInfo("AD5560_RAMP_END_CODE", AD5560_RAMP_END_CODE, "0-39", 0xffff));
            myRegs.add(new XDB::RegisterInfo("AD5560_RAMP_STEP_SIZE", AD5560_RAMP_STEP_SIZE, "0-39", 0xffff));
            myRegs.add(new XDB::RegisterInfo("AD5560_RCLK_DIV", AD5560_RCLK_DIV, "0-39", 0xffff));
            myRegs.add(new XDB::RegisterInfo("AD5560_SYS_CTRL", AD5560_SYS_CTRL, "0-39", 0xff80ff80),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(AD5560_SYS_CTRL_TMP_WE), static_cast<unsigned int>(AD5560_SYS_CTRL_TMP),
                           "WE", static_cast<unsigned int>(AD5560_SYS_CTRL_GAIN_WE), static_cast<unsigned int>(AD5560_SYS_CTRL_GAIN),
                           "WE", static_cast<unsigned int>(AD5560_SYS_CTRL_FINGND_WE), static_cast<unsigned int>(AD5560_SYS_CTRL_FINGND),
                           "WE", static_cast<unsigned int>(AD5560_SYS_CTRL_CPO_WE), static_cast<unsigned int>(AD5560_SYS_CTRL_CPO),
                           "WE", static_cast<unsigned int>(AD5560_SYS_CTRL_PD_WE), static_cast<unsigned int>(AD5560_SYS_CTRL_PD),
                           "WE", static_cast<unsigned int>(AD5560_SYS_CTRL_LOAD_WE), static_cast<unsigned int>(AD5560_SYS_CTRL_LOAD), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("READ_HW_REGISTER", READ_HW_REGISTER, "0-39", 0x1fff1fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(READ_HW_REGISTER_BLK_SHADOW_UPDATE_WE), static_cast<unsigned int>(READ_HW_REGISTER_BLK_SHADOW_UPDATE),
                           "WE", static_cast<unsigned int>(READ_HW_REGISTER_ADDR_WE), static_cast<unsigned int>(READ_HW_REGISTER_ADDR),
                           "W", static_cast<unsigned int>(READ_HW_REGISTER_BLK_SHADOW_UPDATE), static_cast<unsigned int>(READ_HW_REGISTER_BLK_SHADOW_UPDATE),
                           "W", static_cast<unsigned int>(READ_HW_REGISTER_ADDR), static_cast<unsigned int>(READ_HW_REGISTER_ADDR), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SWITCH_CONTROL", SWITCH_CONTROL, "0-39", 0x3a003a),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SWITCH_CONTROL_BYPASS_WE), static_cast<unsigned int>(SWITCH_CONTROL_BYPASS),
                           "WE", static_cast<unsigned int>(SWITCH_CONTROL_CBIT_WE), static_cast<unsigned int>(SWITCH_CONTROL_CBIT),
                           "WE", static_cast<unsigned int>(SWITCH_CONTROL_CAL_MOS_WE), static_cast<unsigned int>(SWITCH_CONTROL_CAL_MOS),
                           "WE", static_cast<unsigned int>(SWITCH_CONTROL_CON_PVM_WE), static_cast<unsigned int>(SWITCH_CONTROL_CON_PVM), static_cast<const char*>(0)));
            // Module ALARM_REGS
            myRegs.add(new XDB::RegisterInfo("AD5560_ALARM_REG", AD5560_ALARM_REG, "0-39", 0xffc0ffc0),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(AD5560_ALARM_REG_L_TMPALM_WE), static_cast<unsigned int>(AD5560_ALARM_REG_L_TMPALM),
                           "WE", static_cast<unsigned int>(AD5560_ALARM_REG_DIS_TMPALM_WE), static_cast<unsigned int>(AD5560_ALARM_REG_DIS_TMPALM),
                           "WE", static_cast<unsigned int>(AD5560_ALARM_REG_L_OSALM_WE), static_cast<unsigned int>(AD5560_ALARM_REG_L_OSALM),
                           "WE", static_cast<unsigned int>(AD5560_ALARM_REG_DIS_OSALM_WE), static_cast<unsigned int>(AD5560_ALARM_REG_DIS_OSALM),
                           "WE", static_cast<unsigned int>(AD5560_ALARM_REG_L_DUTALM_WE), static_cast<unsigned int>(AD5560_ALARM_REG_L_DUTALM),
                           "WE", static_cast<unsigned int>(AD5560_ALARM_REG_DIS_DUTALM_WE), static_cast<unsigned int>(AD5560_ALARM_REG_DIS_DUTALM),
                           "WE", static_cast<unsigned int>(AD5560_ALARM_REG_L_CLALM_WE), static_cast<unsigned int>(AD5560_ALARM_REG_L_CLALM),
                           "WE", static_cast<unsigned int>(AD5560_ALARM_REG_DIS_CLALM_WE), static_cast<unsigned int>(AD5560_ALARM_REG_DIS_CLALM),
                           "WE", static_cast<unsigned int>(AD5560_ALARM_REG_L_GRDALM_WE), static_cast<unsigned int>(AD5560_ALARM_REG_L_GRDALM),
                           "WE", static_cast<unsigned int>(AD5560_ALARM_REG_DIS_GRDALM_WE), static_cast<unsigned int>(AD5560_ALARM_REG_DIS_GRDALM), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("AD5560_ALARM_STATUS", AD5560_ALARM_STATUS, "0-39", 0x0));
            myRegs.add(new XDB::RegisterInfo("AD5560_ALARM_STATUS_CLEAR", AD5560_ALARM_STATUS_CLEAR, "0-39", 0x0));
            // Module DPS_WAVE_REGS
            myRegs.add(new XDB::RegisterInfo("FORCE_EVENTS_CONFIG", FORCE_EVENTS_CONFIG, "0-39", 0x1ff01ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(FORCE_EVENTS_CONFIG_EVNT1_EN_WE), static_cast<unsigned int>(FORCE_EVENTS_CONFIG_EVNT1_EN),
                           "WE", static_cast<unsigned int>(FORCE_EVENTS_CONFIG_EVNT1_NO_WE), static_cast<unsigned int>(FORCE_EVENTS_CONFIG_EVNT1_NO),
                           "WE", static_cast<unsigned int>(FORCE_EVENTS_CONFIG_EVNT_EN_WE), static_cast<unsigned int>(FORCE_EVENTS_CONFIG_EVNT_EN),
                           "WE", static_cast<unsigned int>(FORCE_EVENTS_CONFIG_EVNT_NO_WE), static_cast<unsigned int>(FORCE_EVENTS_CONFIG_EVNT_NO), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("WAVE_BUF_END", WAVE_BUF_END, "0-39", 0xffff));
            myRegs.add(new XDB::RegisterInfo("WAVE_BUF_POINTER", WAVE_BUF_POINTER, "0-39", 0x0));
            myRegs.add(new XDB::RegisterInfo("WAVE_BUF_START", WAVE_BUF_START, "0-39", 0xffff));
            myRegs.add(new XDB::RegisterInfo("WAVE_CONFIG", WAVE_CONFIG, "0-39", 0x3ff03ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(WAVE_CONFIG_START_WAVE_WE), static_cast<unsigned int>(WAVE_CONFIG_START_WAVE),
                           "WE", static_cast<unsigned int>(WAVE_CONFIG_PRELOAD_WE), static_cast<unsigned int>(WAVE_CONFIG_PRELOAD),
                           "WE", static_cast<unsigned int>(WAVE_CONFIG_LOOPCOUNT_WE), static_cast<unsigned int>(WAVE_CONFIG_LOOPCOUNT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("WAVE_STATUS", WAVE_STATUS, "0-39", 0x0));
            // Module GLOB_MEASURE
            myRegs.add(new XDB::RegisterInfo("GATE_EVENT_CONFIG", GATE_EVENT_CONFIG, "0-39", 0xffffffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(GATE_EVENT_CONFIG_M_CNT_WE), static_cast<unsigned int>(GATE_EVENT_CONFIG_M_CNT),
                           "WE", static_cast<unsigned int>(GATE_EVENT_CONFIG_EVNT_EN_WE), static_cast<unsigned int>(GATE_EVENT_CONFIG_EVNT_EN),
                           "WE", static_cast<unsigned int>(GATE_EVENT_CONFIG_EVNT_NO_WE), static_cast<unsigned int>(GATE_EVENT_CONFIG_EVNT_NO), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("MEASURED_VALUE", MEASURED_VALUE, "0-39", 0x0));
            myRegs.add(new XDB::RegisterInfo("MEASURE_EVENTS_CONFIG", MEASURE_EVENTS_CONFIG, "0-39", 0x7fff7fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(MEASURE_EVENTS_CONFIG_PVM_ENABLE_WE), static_cast<unsigned int>(MEASURE_EVENTS_CONFIG_PVM_ENABLE),
                           "WE", static_cast<unsigned int>(MEASURE_EVENTS_CONFIG_PVM_WE), static_cast<unsigned int>(MEASURE_EVENTS_CONFIG_PVM),
                           "WE", static_cast<unsigned int>(MEASURE_EVENTS_CONFIG_PCL_ENABLE_WE), static_cast<unsigned int>(MEASURE_EVENTS_CONFIG_PCL_ENABLE),
                           "WE", static_cast<unsigned int>(MEASURE_EVENTS_CONFIG_PCL_WE), static_cast<unsigned int>(MEASURE_EVENTS_CONFIG_PCL),
                           "WE", static_cast<unsigned int>(MEASURE_EVENTS_CONFIG_DPS_ENABLE_WE), static_cast<unsigned int>(MEASURE_EVENTS_CONFIG_DPS_ENABLE),
                           "WE", static_cast<unsigned int>(MEASURE_EVENTS_CONFIG_DPS_WE), static_cast<unsigned int>(MEASURE_EVENTS_CONFIG_DPS), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("MEASURE_EVENTS_COUNT", MEASURE_EVENTS_COUNT, "0-39", 0x0));
            myRegs.add(new XDB::RegisterInfo("MEAS_BUF_POINTER", MEAS_BUF_POINTER, "0-39", 0xffff));
            myRegs.add(new XDB::RegisterInfo("START_MEASUREMENT", START_MEASUREMENT, "0-39", 0xf000f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(START_MEASUREMENT_GATE_EN_WE), static_cast<unsigned int>(START_MEASUREMENT_GATE_EN),
                           "WE", static_cast<unsigned int>(START_MEASUREMENT_PVM_WE), static_cast<unsigned int>(START_MEASUREMENT_PVM),
                           "WE", static_cast<unsigned int>(START_MEASUREMENT_PCL_WE), static_cast<unsigned int>(START_MEASUREMENT_PCL),
                           "WE", static_cast<unsigned int>(START_MEASUREMENT_DPS_WE), static_cast<unsigned int>(START_MEASUREMENT_DPS),
                           "W", static_cast<unsigned int>(START_MEASUREMENT_GATE_EN), static_cast<unsigned int>(START_MEASUREMENT_GATE_EN),
                           "W", static_cast<unsigned int>(START_MEASUREMENT_PVM), static_cast<unsigned int>(START_MEASUREMENT_PVM),
                           "W", static_cast<unsigned int>(START_MEASUREMENT_PCL), static_cast<unsigned int>(START_MEASUREMENT_PCL),
                           "W", static_cast<unsigned int>(START_MEASUREMENT_DPS), static_cast<unsigned int>(START_MEASUREMENT_DPS), static_cast<const char*>(0)));
            // Module DAC_PCL_VALUES
            myRegs.add(new XDB::RegisterInfo("PCL_INTERNAL", PCL_INTERNAL, "0-39", 0x70007),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(PCL_INTERNAL_CON_PCL_WE), static_cast<unsigned int>(PCL_INTERNAL_CON_PCL),
                           "WE", static_cast<unsigned int>(PCL_INTERNAL_CON_STAT_WE), static_cast<unsigned int>(PCL_INTERNAL_CON_STAT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("PCL_LEV_GAIN", PCL_LEV_GAIN, "0-39", 0xffff));
            myRegs.add(new XDB::RegisterInfo("PCL_LEV_OFFSET", PCL_LEV_OFFSET, "0-39", 0xffff));
            myRegs.add(new XDB::RegisterInfo("PCL_Q2_GAIN", PCL_Q2_GAIN, "0-39", 0xffff));
            myRegs.add(new XDB::RegisterInfo("PCL_Q2_OFFSET", PCL_Q2_OFFSET, "0-39", 0xffff));
            myRegs.add(new XDB::RegisterInfo("PCL_Q4_HI_GAIN", PCL_Q4_HI_GAIN, "0-39", 0xffff));
            myRegs.add(new XDB::RegisterInfo("PCL_Q4_HI_OFFSET", PCL_Q4_HI_OFFSET, "0-39", 0xffff));
            myRegs.add(new XDB::RegisterInfo("PCL_Q4_LO_GAIN", PCL_Q4_LO_GAIN, "0-39", 0xffff));
            myRegs.add(new XDB::RegisterInfo("PCL_Q4_LO_OFFSET", PCL_Q4_LO_OFFSET, "0-39", 0xffff));
            myRegs.add(new XDB::RegisterInfo("PCL_SET_CURRENT", PCL_SET_CURRENT, "0-39", 0xffff));
            myRegs.add(new XDB::RegisterInfo("PCL_SET_LEVEL", PCL_SET_LEVEL, "0-39", 0xffff));
            myRegs.add(new XDB::RegisterInfo("PCL_VPROT_POS_GAIN", PCL_VPROT_POS_GAIN, "0-39", 0xffff));
            myRegs.add(new XDB::RegisterInfo("PCL_VPROT_POS_OFFSET", PCL_VPROT_POS_OFFSET, "0-39", 0xffff));
            // Module DPS_MEASURE
            myRegs.add(new XDB::RegisterInfo("DPS_MEASURE_CONFIG", DPS_MEASURE_CONFIG, "0-39", 0x8fff8fff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DPS_MEASURE_CONFIG_STORE_ALL_WE), static_cast<unsigned int>(DPS_MEASURE_CONFIG_STORE_ALL_WE),
                           "WE", static_cast<unsigned int>(DPS_MEASURE_CONFIG_AVG_COUNT_WE), static_cast<unsigned int>(DPS_MEASURE_CONFIG_AVG_COUNT),
                           "WE", static_cast<unsigned int>(DPS_MEASURE_CONFIG_SAMPLE_PERIOD_WE), static_cast<unsigned int>(DPS_MEASURE_CONFIG_SAMPLE_PERIOD), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DPS_SETTLING_DELAY", DPS_SETTLING_DELAY, "0-39", 0x1ff01ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(DPS_SETTLING_DELAY_RANGE_WE), static_cast<unsigned int>(DPS_SETTLING_DELAY_RANGE),
                           "WE", static_cast<unsigned int>(DPS_SETTLING_DELAY_DELAY_WE), static_cast<unsigned int>(DPS_SETTLING_DELAY_DELAY), static_cast<const char*>(0)));
            // Module PVM_MEASURE
            myRegs.add(new XDB::RegisterInfo("PVM_LOOP_DATA", PVM_LOOP_DATA, "0-39", 0x1fffff));
            myRegs.add(new XDB::RegisterInfo("PVM_MEASURE_CONFIG", PVM_MEASURE_CONFIG, "0-39", 0xffffffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(PVM_MEASURE_CONFIG_STORE_ALL_WE), static_cast<unsigned int>(PVM_MEASURE_CONFIG_STORE_ALL),
                           "WE", static_cast<unsigned int>(PVM_MEASURE_CONFIG_LOOPBACK_WE), static_cast<unsigned int>(PVM_MEASURE_CONFIG_LOOPBACK),
                           "WE", static_cast<unsigned int>(PVM_MEASURE_CONFIG_NULL_WE), static_cast<unsigned int>(PVM_MEASURE_CONFIG_NULL),
                           "WE", static_cast<unsigned int>(PVM_MEASURE_CONFIG_AUTO_NULL_WE), static_cast<unsigned int>(PVM_MEASURE_CONFIG_AUTO_NULL),
                           "WE", static_cast<unsigned int>(PVM_MEASURE_CONFIG_AVG_COUNT_WE), static_cast<unsigned int>(PVM_MEASURE_CONFIG_AVG_COUNT),
                           "WE", static_cast<unsigned int>(PVM_MEASURE_CONFIG_SAMPLE_PERIOD_WE), static_cast<unsigned int>(PVM_MEASURE_CONFIG_SAMPLE_PERIOD), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("PVM_SETTLING_DELAY", PVM_SETTLING_DELAY, "0-39", 0x3ff03ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(PVM_SETTLING_DELAY_MANU_WE), static_cast<unsigned int>(PVM_SETTLING_DELAY_MANU),
                           "WE", static_cast<unsigned int>(PVM_SETTLING_DELAY_RANGE_WE), static_cast<unsigned int>(PVM_SETTLING_DELAY_RANGE),
                           "WE", static_cast<unsigned int>(PVM_SETTLING_DELAY_VAL_WE), static_cast<unsigned int>(PVM_SETTLING_DELAY_VAL), static_cast<const char*>(0)));
            // Module PCL_MEASURE
            myRegs.add(new XDB::RegisterInfo("PCL0_CONFIG", PCL0_CONFIG, "0-39", 0x1fff1fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(PCL0_CONFIG_LO_CON_WE), static_cast<unsigned int>(PCL0_CONFIG_LO_CON),
                           "WE", static_cast<unsigned int>(PCL0_CONFIG_HI_CON_WE), static_cast<unsigned int>(PCL0_CONFIG_HI_CON),
                           "WE", static_cast<unsigned int>(PCL0_CONFIG_LO_EN_WE), static_cast<unsigned int>(PCL0_CONFIG_LO_EN),
                           "WE", static_cast<unsigned int>(PCL0_CONFIG_HI_EN_WE), static_cast<unsigned int>(PCL0_CONFIG_HI_EN),
                           "WE", static_cast<unsigned int>(PCL0_CONFIG_SEL_Q4_WE), static_cast<unsigned int>(PCL0_CONFIG_SEL_Q4),
                           "WE", static_cast<unsigned int>(PCL0_CONFIG_CON_SNS_WE), static_cast<unsigned int>(PCL0_CONFIG_CON_SNS),
                           "WE", static_cast<unsigned int>(PCL0_CONFIG_CON_FRC_WE), static_cast<unsigned int>(PCL0_CONFIG_CON_FRC), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("PCL1_CONFIG", PCL1_CONFIG, "0-39", 0x1fff1fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(PCL1_CONFIG_LO_CON_WE), static_cast<unsigned int>(PCL1_CONFIG_LO_CON),
                           "WE", static_cast<unsigned int>(PCL1_CONFIG_HI_CON_WE), static_cast<unsigned int>(PCL1_CONFIG_HI_CON),
                           "WE", static_cast<unsigned int>(PCL1_CONFIG_LO_EN_WE), static_cast<unsigned int>(PCL1_CONFIG_LO_EN),
                           "WE", static_cast<unsigned int>(PCL1_CONFIG_HI_EN_WE), static_cast<unsigned int>(PCL1_CONFIG_HI_EN),
                           "WE", static_cast<unsigned int>(PCL1_CONFIG_SEL_Q4_WE), static_cast<unsigned int>(PCL1_CONFIG_SEL_Q4),
                           "WE", static_cast<unsigned int>(PCL1_CONFIG_CON_SNS_WE), static_cast<unsigned int>(PCL1_CONFIG_CON_SNS),
                           "WE", static_cast<unsigned int>(PCL1_CONFIG_CON_FRC_WE), static_cast<unsigned int>(PCL1_CONFIG_CON_FRC), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("PCL_CONNECT", PCL_CONNECT, "0-39", 0x3f003f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(PCL_CONNECT_ENABLE_WE), static_cast<unsigned int>(PCL_CONNECT_ENABLE),
                           "WE", static_cast<unsigned int>(PCL_CONNECT_CON_SNS_WE), static_cast<unsigned int>(PCL_CONNECT_CON_SNS),
                           "WE", static_cast<unsigned int>(PCL_CONNECT_CON_FRC_WE), static_cast<unsigned int>(PCL_CONNECT_CON_FRC),
                           "WE", static_cast<unsigned int>(PCL_CONNECT_CONNECT_WE), static_cast<unsigned int>(PCL_CONNECT_CONNECT),
                           "WE", static_cast<unsigned int>(PCL_CONNECT_PCL_MODE_WE), static_cast<unsigned int>(PCL_CONNECT_PCL_MODE), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("PCL_MEASURE_CONFIG", PCL_MEASURE_CONFIG, "0-39", 0x8fff0fff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(PCL_MEASURE_CONFIG_STORE_ALL_WE), static_cast<unsigned int>(PCL_MEASURE_CONFIG_STORE_ALL_WE),
                           "WE", static_cast<unsigned int>(PCL_MEASURE_CONFIG_AVG_COUNT_WE), static_cast<unsigned int>(PCL_MEASURE_CONFIG_AVG_COUNT),
                           "WE", static_cast<unsigned int>(PCL_MEASURE_CONFIG_SAMPLE_PERIOD_WE), static_cast<unsigned int>(PCL_MEASURE_CONFIG_SAMPLE_PERIOD), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("PCL_SETTLING_DELAY", PCL_SETTLING_DELAY, "0-39", 0xff00ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(PCL_SETTLING_DELAY_VAL_WE), static_cast<unsigned int>(PCL_SETTLING_DELAY_VAL), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("PCL_STATUS", PCL_STATUS, "0-39", 0x1b001b),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(PCL_STATUS_TSD_HI_WE), static_cast<unsigned int>(PCL_STATUS_TSD_HI),
                           "WE", static_cast<unsigned int>(PCL_STATUS_TSD_LO_WE), static_cast<unsigned int>(PCL_STATUS_TSD_LO),
                           "WE", static_cast<unsigned int>(PCL_STATUS_PCL_OVLD_WE), static_cast<unsigned int>(PCL_STATUS_PCL_OVLD),
                           "WE", static_cast<unsigned int>(PCL_STATUS_ALM_WE), static_cast<unsigned int>(PCL_STATUS_ALM),
                           "RC", static_cast<unsigned int>(PCL_STATUS_TSD_HI), static_cast<unsigned int>(PCL_STATUS_TSD_HI),
                           "RC", static_cast<unsigned int>(PCL_STATUS_TSD_LO), static_cast<unsigned int>(PCL_STATUS_TSD_LO),
                           "RC", static_cast<unsigned int>(PCL_STATUS_PCL_OVLD), static_cast<unsigned int>(PCL_STATUS_PCL_OVLD),
                           "RC", static_cast<unsigned int>(PCL_STATUS_ALM), static_cast<unsigned int>(PCL_STATUS_ALM), static_cast<const char*>(0)));
            // Module PORT_EXP_REGS
            myRegs.add(new XDB::RegisterInfo("PORT_EXP1", PORT_EXP1, "0-39", 0x0));
            myRegs.add(new XDB::RegisterInfo("PORT_EXP2", PORT_EXP2, "0-39", 0x0));
            // Module LBW_TMU_REGS_Page8
            myRegs.add(new XDB::RegisterInfo("TMU_LB_FREQ_CSR", TMU_LB_FREQ_CSR, 0, 0xfffc1ffc),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(TMU_LB_FREQ_CSR_MB), static_cast<unsigned int>(TMU_LB_FREQ_CSR_MB),
                           "WE", static_cast<unsigned int>(TMU_LB_FREQ_CSR_RESOURCE_TYPE_WE), static_cast<unsigned int>(TMU_LB_FREQ_CSR_RESOURCE_TYPE),
                           "WE", static_cast<unsigned int>(TMU_LB_FREQ_CSR_RESOURCE_NUMBER_WE), static_cast<unsigned int>(TMU_LB_FREQ_CSR_RESOURCE_NUMBER),
                           "WE", static_cast<unsigned int>(TMU_LB_FREQ_CSR_EN_WE), static_cast<unsigned int>(TMU_LB_FREQ_CSR_EN), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("TMU_LB_FREQ_CTR", TMU_LB_FREQ_CTR, "0-39", 0x0));
            myRegs.add(new XDB::RegisterInfo("TMU_LB_FREQ_GATE", TMU_LB_FREQ_GATE, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("TMU_LB_GATE_DLY", TMU_LB_GATE_DLY, "0-39", 0x3ff03ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(TMU_LB_GATE_DLY_EN_WE), static_cast<unsigned int>(TMU_LB_GATE_DLY_EN),
                           "WE", static_cast<unsigned int>(TMU_LB_GATE_DLY_CMP_WE), static_cast<unsigned int>(TMU_LB_GATE_DLY_CMP),
                           "WE", static_cast<unsigned int>(TMU_LB_GATE_DLY_DLY_WE), static_cast<unsigned int>(TMU_LB_GATE_DLY_DLY), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("TSU_LB_ADDR", TSU_LB_ADDR, "0-39", 0x1ff));
            myRegs.add(new XDB::RegisterInfo("TSU_LB_CAPT_ADDR", TSU_LB_CAPT_ADDR, "0-39", 0x0));
            myRegs.add(new XDB::RegisterInfo("TSU_LB_CSR", TSU_LB_CSR, 0, 0x1ffc1ffc),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(TSU_LB_CSR_RSRC_TYPE_WE), static_cast<unsigned int>(TSU_LB_CSR_RSRC_TYPE),
                           "WE", static_cast<unsigned int>(TSU_LB_CSR_RSRC_NUM_WE), static_cast<unsigned int>(TSU_LB_CSR_RSRC_NUM),
                           "WE", static_cast<unsigned int>(TSU_LB_CSR_EN_WE), static_cast<unsigned int>(TSU_LB_CSR_EN), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("TSU_LB_MEM", TSU_LB_MEM, "0-39", 0xffffffff),
                       new XDB::MemHydrant(512,TSU_LB_ADDR,TSU_LB_ADDR_ADR));
            myRegs.add(new XDB::RegisterInfo("TSU_LB_MODE", TSU_LB_MODE, "0-39", 0x3de03de),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(TSU_LB_MODE_CHR_WE), static_cast<unsigned int>(TSU_LB_MODE_CHR),
                           "WE", static_cast<unsigned int>(TSU_LB_MODE_CHF_WE), static_cast<unsigned int>(TSU_LB_MODE_CHF),
                           "WE", static_cast<unsigned int>(TSU_LB_MODE_CLF_WE), static_cast<unsigned int>(TSU_LB_MODE_CLF),
                           "WE", static_cast<unsigned int>(TSU_LB_MODE_CLR_WE), static_cast<unsigned int>(TSU_LB_MODE_CLR),
                           "WE", static_cast<unsigned int>(TSU_LB_MODE_REC_WE), static_cast<unsigned int>(TSU_LB_MODE_REC),
                           "WE", static_cast<unsigned int>(TSU_LB_MODE_BUSY_WE), static_cast<unsigned int>(TSU_LB_MODE_BUSY),
                           "RC", static_cast<unsigned int>(TSU_LB_MODE_BUSY), static_cast<unsigned int>(TSU_LB_MODE_BUSY), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("TSU_LB_REQ_SMPL", TSU_LB_REQ_SMPL, "0-39", 0x1ff));
            myRegs.add(new XDB::RegisterInfo("TSU_LB_STMP", TSU_LB_STMP, 0, 0x0));
            // Module OVERLOAD_PROT
            myRegs.add(new XDB::RegisterInfo("PWR_BLK0", PWR_BLK0, "0-39", 0x0));
            myRegs.add(new XDB::RegisterInfo("PWR_BLK1", PWR_BLK1, "0-39", 0x0));
            myRegs.add(new XDB::RegisterInfo("PWR_BLK2", PWR_BLK2, "0-39", 0x0));
            myRegs.add(new XDB::RegisterInfo("PWR_BLK3", PWR_BLK3, "0-39", 0x0));
            myRegs.add(new XDB::RegisterInfo("PWR_BLK4", PWR_BLK4, "0-39", 0x0));
            myRegs.add(new XDB::RegisterInfo("PWR_CUR_FPGA", PWR_CUR_FPGA, "0-39", 0x0));
            myRegs.add(new XDB::RegisterInfo("PWR_LIMIT", PWR_LIMIT, "0-39", 0xffff));
            myRegs.add(new XDB::RegisterInfo("PWR_LIMIT_CODE", PWR_LIMIT_CODE, "0-39", 0xffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(PWR_LIMIT_CODE_VAL), static_cast<unsigned int>(PWR_LIMIT_CODE_VAL), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("PWR_OTHER_FPGA", PWR_OTHER_FPGA, "0-39", 0x0));
            myRegs.add(new XDB::RegisterInfo("TOTAL_CALCULATED_POWER", TOTAL_CALCULATED_POWER, "0-39", 0x0));
            // Module CURRENT_CLAMPS
            myRegs.add(new XDB::RegisterInfo("CLH_DAC", CLH_DAC, "0-39", 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("CLL_DAC", CLL_DAC, "0-39", 0xffffffff));
            // Module TRIGGER_STATUS
            myRegs.add(new XDB::RegisterInfo("ADC_EVENTS_SKIPPED", ADC_EVENTS_SKIPPED, 0, 0xffff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(ADC_EVENTS_SKIPPED_FAIL), static_cast<unsigned int>(ADC_EVENTS_SKIPPED_FAIL), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("EVENTS_SKIPPED", EVENTS_SKIPPED, 0, 0xffff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(EVENTS_SKIPPED_FAIL), static_cast<unsigned int>(EVENTS_SKIPPED_FAIL), static_cast<const char*>(0)));
        }
#endif // INSTALL_REGTABLE
      } // End HAWK

#ifdef INSTALL_REGTABLE
      void installRegTable(XDB::RegisterTable *tbl) {

        CPIN::installRegTable(tbl);

        HAWK::installRegTable(tbl);

      }
#endif // INSTALL_REGTABLE
    } // namespace SEG1
  } // namespace PHX_VIS72
} // namespace LTXC

#endif   // end of file
