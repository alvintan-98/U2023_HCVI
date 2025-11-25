#if !defined(_PHX_DCTM_H_)
#define _PHX_DCTM_H_

#include "testerbus/xdb/RegTypes.h"

namespace LTXC {
  namespace PHX_DCTM {
    namespace SEG0 {
      namespace CPIX { 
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
      // End Module CPI_Seg0_Event
      // Begin Module CPI_Seg0_Debug
        // Definitions for CPI_Seg0_Debug::IPP_LOG_CSR
        constexpr  XDB::REG_ADDR_TYPE IPP_LOG_CSR = 0x300;
        constexpr   XDB::REG_MASK_TYPE IPP_LOG_CSR_BAR_MSK_WE = 0x80000000;
        constexpr   int IPP_LOG_CSR_BAR_MSK_WE_OFFSET = 31;
        constexpr   int IPP_LOG_CSR_BAR_MSK_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IPP_LOG_CSR_BAR_MSK34 = 0x30000000;
        constexpr   int IPP_LOG_CSR_BAR_MSK34_OFFSET = 28;
        constexpr   int IPP_LOG_CSR_BAR_MSK34_RESET = 0x3;
        constexpr   XDB::REG_MASK_TYPE IPP_LOG_CSR_BAR_MSK = 0xe000000;
        constexpr   int IPP_LOG_CSR_BAR_MSK_OFFSET = 25;
        constexpr   int IPP_LOG_CSR_BAR_MSK_RESET = 0x7;
        constexpr   XDB::REG_MASK_TYPE IPP_LOG_CSR_BAR_CMP_WE = 0x1000000;
        constexpr   int IPP_LOG_CSR_BAR_CMP_WE_OFFSET = 24;
        constexpr   int IPP_LOG_CSR_BAR_CMP_WE_RESET = 0x0;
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
        constexpr   XDB::REG_MASK_TYPE OPA_LOG_CSR_BAR_MASK34 = 0x30000000;
        constexpr   int OPA_LOG_CSR_BAR_MASK34_OFFSET = 28;
        constexpr   int OPA_LOG_CSR_BAR_MASK34_RESET = 0x3;
        constexpr   XDB::REG_MASK_TYPE OPA_LOG_CSR_BAR_MASK = 0xe000000;
        constexpr   int OPA_LOG_CSR_BAR_MASK_OFFSET = 25;
        constexpr   int OPA_LOG_CSR_BAR_MASK_RESET = 0x7;
        constexpr   XDB::REG_MASK_TYPE OPA_LOG_CSR_BAR_CMP_WE = 0x1000000;
        constexpr   int OPA_LOG_CSR_BAR_CMP_WE_OFFSET = 24;
        constexpr   int OPA_LOG_CSR_BAR_CMP_WE_RESET = 0x0;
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
      // Begin Module CPI_Seg0_Pg4_to_Seg1_Pg0
        // Definitions for CPI_Seg0_Pg4_to_Seg1_Pg0::TAGDELAY_S1
        constexpr  XDB::REG_ADDR_TYPE TAGDELAY_S1 = 0x404;
        constexpr   XDB::REG_MASK_TYPE TAGDELAY_S1_RO_DAT = 0xffffffff;
        constexpr   int TAGDELAY_S1_RO_DAT_OFFSET = 0;
        constexpr   int TAGDELAY_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg4_to_Seg1_Pg0::SEG_STATL_S1
        constexpr  XDB::REG_ADDR_TYPE SEG_STATL_S1 = 0x408;
        constexpr   XDB::REG_MASK_TYPE SEG_STATL_S1_RO_DAT = 0xffffffff;
        constexpr   int SEG_STATL_S1_RO_DAT_OFFSET = 0;
        constexpr   int SEG_STATL_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg4_to_Seg1_Pg0::SEG_STATU_S1
        constexpr  XDB::REG_ADDR_TYPE SEG_STATU_S1 = 0x40c;
        constexpr   XDB::REG_MASK_TYPE SEG_STATU_S1_RO_DAT = 0xffffffff;
        constexpr   int SEG_STATU_S1_RO_DAT_OFFSET = 0;
        constexpr   int SEG_STATU_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg4_to_Seg1_Pg0::SBUS_CTL_S1
        constexpr  XDB::REG_ADDR_TYPE SBUS_CTL_S1 = 0x410;
        constexpr   XDB::REG_MASK_TYPE SBUS_CTL_S1_RO_DAT = 0xffffffff;
        constexpr   int SBUS_CTL_S1_RO_DAT_OFFSET = 0;
        constexpr   int SBUS_CTL_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg4_to_Seg1_Pg0::SBUS_STAT_S1
        constexpr  XDB::REG_ADDR_TYPE SBUS_STAT_S1 = 0x414;
        constexpr   XDB::REG_MASK_TYPE SBUS_STAT_S1_RO_DAT = 0xffffffff;
        constexpr   int SBUS_STAT_S1_RO_DAT_OFFSET = 0;
        constexpr   int SBUS_STAT_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg4_to_Seg1_Pg0::DMA_CSR_S1
        constexpr  XDB::REG_ADDR_TYPE DMA_CSR_S1 = 0x420;
        constexpr   XDB::REG_MASK_TYPE DMA_CSR_S1_RO_DAT = 0xffffffff;
        constexpr   int DMA_CSR_S1_RO_DAT_OFFSET = 0;
        constexpr   int DMA_CSR_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg4_to_Seg1_Pg0::DMA_CPUL_S1
        constexpr  XDB::REG_ADDR_TYPE DMA_CPUL_S1 = 0x424;
        constexpr   XDB::REG_MASK_TYPE DMA_CPUL_S1_RO_DAT = 0xffffffff;
        constexpr   int DMA_CPUL_S1_RO_DAT_OFFSET = 0;
        constexpr   int DMA_CPUL_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg4_to_Seg1_Pg0::DMA_CPUU_S1
        constexpr  XDB::REG_ADDR_TYPE DMA_CPUU_S1 = 0x428;
        constexpr   XDB::REG_MASK_TYPE DMA_CPUU_S1_RO_DAT = 0xffffffff;
        constexpr   int DMA_CPUU_S1_RO_DAT_OFFSET = 0;
        constexpr   int DMA_CPUU_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg4_to_Seg1_Pg0::DSQ_CTL_S1
        constexpr  XDB::REG_ADDR_TYPE DSQ_CTL_S1 = 0x430;
        constexpr   XDB::REG_MASK_TYPE DSQ_CTL_S1_RO_DAT = 0xffffffff;
        constexpr   int DSQ_CTL_S1_RO_DAT_OFFSET = 0;
        constexpr   int DSQ_CTL_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg4_to_Seg1_Pg0::DSQ_STAT_S1
        constexpr  XDB::REG_ADDR_TYPE DSQ_STAT_S1 = 0x434;
        constexpr   XDB::REG_MASK_TYPE DSQ_STAT_S1_RO_DAT = 0xffffffff;
        constexpr   int DSQ_STAT_S1_RO_DAT_OFFSET = 0;
        constexpr   int DSQ_STAT_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg4_to_Seg1_Pg0::DSQ_BASE_S1
        constexpr  XDB::REG_ADDR_TYPE DSQ_BASE_S1 = 0x438;
        constexpr   XDB::REG_MASK_TYPE DSQ_BASE_S1_RO_DAT = 0xffffffff;
        constexpr   int DSQ_BASE_S1_RO_DAT_OFFSET = 0;
        constexpr   int DSQ_BASE_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg4_to_Seg1_Pg0::DSQ_MCTR_S1
        constexpr  XDB::REG_ADDR_TYPE DSQ_MCTR_S1 = 0x43c;
        constexpr   XDB::REG_MASK_TYPE DSQ_MCTR_S1_RO_DAT = 0xffffffff;
        constexpr   int DSQ_MCTR_S1_RO_DAT_OFFSET = 0;
        constexpr   int DSQ_MCTR_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg4_to_Seg1_Pg0::DSQ_MFIFO_P_S1
        constexpr  XDB::REG_ADDR_TYPE DSQ_MFIFO_P_S1 = 0x444;
        constexpr   XDB::REG_MASK_TYPE DSQ_MFIFO_P_S1_RO_DAT = 0xffffffff;
        constexpr   int DSQ_MFIFO_P_S1_RO_DAT_OFFSET = 0;
        constexpr   int DSQ_MFIFO_P_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg4_to_Seg1_Pg0::DSQ_MEM_P_S1
        constexpr  XDB::REG_ADDR_TYPE DSQ_MEM_P_S1 = 0x44c;
        constexpr   XDB::REG_MASK_TYPE DSQ_MEM_P_S1_RO_DAT = 0xffffffff;
        constexpr   int DSQ_MEM_P_S1_RO_DAT_OFFSET = 0;
        constexpr   int DSQ_MEM_P_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg4_to_Seg1_Pg0::STP_CSR_S1
        constexpr  XDB::REG_ADDR_TYPE STP_CSR_S1 = 0x458;
        constexpr   XDB::REG_MASK_TYPE STP_CSR_S1_RO_DAT = 0xffffffff;
        constexpr   int STP_CSR_S1_RO_DAT_OFFSET = 0;
        constexpr   int STP_CSR_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg4_to_Seg1_Pg0::STP_INSTR_P_S1
        constexpr  XDB::REG_ADDR_TYPE STP_INSTR_P_S1 = 0x454;
        constexpr   XDB::REG_MASK_TYPE STP_INSTR_P_S1_RO_DAT = 0xffffffff;
        constexpr   int STP_INSTR_P_S1_RO_DAT_OFFSET = 0;
        constexpr   int STP_INSTR_P_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg4_to_Seg1_Pg0::JTAG_CSR_S1
        constexpr  XDB::REG_ADDR_TYPE JTAG_CSR_S1 = 0x460;
        constexpr   XDB::REG_MASK_TYPE JTAG_CSR_S1_RO_DAT = 0xffffffff;
        constexpr   int JTAG_CSR_S1_RO_DAT_OFFSET = 0;
        constexpr   int JTAG_CSR_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg4_to_Seg1_Pg0::JTAG_WR_S1
        constexpr  XDB::REG_ADDR_TYPE JTAG_WR_S1 = 0x464;
        constexpr   XDB::REG_MASK_TYPE JTAG_WR_S1_RO_DAT = 0xffffffff;
        constexpr   int JTAG_WR_S1_RO_DAT_OFFSET = 0;
        constexpr   int JTAG_WR_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg4_to_Seg1_Pg0::JTAG_RD0_S1
        constexpr  XDB::REG_ADDR_TYPE JTAG_RD0_S1 = 0x468;
        constexpr   XDB::REG_MASK_TYPE JTAG_RD0_S1_RO_DAT = 0xffffffff;
        constexpr   int JTAG_RD0_S1_RO_DAT_OFFSET = 0;
        constexpr   int JTAG_RD0_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg4_to_Seg1_Pg0::JTAG_RD1_S1
        constexpr  XDB::REG_ADDR_TYPE JTAG_RD1_S1 = 0x46c;
        constexpr   XDB::REG_MASK_TYPE JTAG_RD1_S1_RO_DAT = 0xffffffff;
        constexpr   int JTAG_RD1_S1_RO_DAT_OFFSET = 0;
        constexpr   int JTAG_RD1_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg4_to_Seg1_Pg0::EVDSQ_S1
        constexpr  XDB::REG_ADDR_TYPE EVDSQ_S1 = 0x4d0;
        constexpr   XDB::REG_MASK_TYPE EVDSQ_S1_RO_DAT = 0xffffffff;
        constexpr   int EVDSQ_S1_RO_DAT_OFFSET = 0;
        constexpr   int EVDSQ_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg4_to_Seg1_Pg0::EVMAP_S1
        constexpr  XDB::REG_ADDR_TYPE EVMAP_S1 = 0x4d4;
        constexpr   XDB::REG_MASK_TYPE EVMAP_S1_RO_DAT = 0xffffffff;
        constexpr   int EVMAP_S1_RO_DAT_OFFSET = 0;
        constexpr   int EVMAP_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg4_to_Seg1_Pg0::EVGEN_S1
        constexpr  XDB::REG_ADDR_TYPE EVGEN_S1 = 0x4d8;
        constexpr   XDB::REG_MASK_TYPE EVGEN_S1_RO_DAT = 0xffffffff;
        constexpr   int EVGEN_S1_RO_DAT_OFFSET = 0;
        constexpr   int EVGEN_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg4_to_Seg1_Pg0::I2C_CSR_S1
        constexpr  XDB::REG_ADDR_TYPE I2C_CSR_S1 = 0x470;
        constexpr   XDB::REG_MASK_TYPE I2C_CSR_S1_RO_DAT = 0xffffffff;
        constexpr   int I2C_CSR_S1_RO_DAT_OFFSET = 0;
        constexpr   int I2C_CSR_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg4_to_Seg1_Pg0::I2C_WR_S1
        constexpr  XDB::REG_ADDR_TYPE I2C_WR_S1 = 0x474;
        constexpr   XDB::REG_MASK_TYPE I2C_WR_S1_RO_DAT = 0xffffffff;
        constexpr   int I2C_WR_S1_RO_DAT_OFFSET = 0;
        constexpr   int I2C_WR_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg4_to_Seg1_Pg0::I2C_RD_S1
        constexpr  XDB::REG_ADDR_TYPE I2C_RD_S1 = 0x478;
        constexpr   XDB::REG_MASK_TYPE I2C_RD_S1_RO_DAT = 0xffffffff;
        constexpr   int I2C_RD_S1_RO_DAT_OFFSET = 0;
        constexpr   int I2C_RD_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg4_to_Seg1_Pg0::GPIO_S1
        constexpr  XDB::REG_ADDR_TYPE GPIO_S1 = 0x47c;
        constexpr   XDB::REG_MASK_TYPE GPIO_S1_RO_DAT = 0xffffffff;
        constexpr   int GPIO_S1_RO_DAT_OFFSET = 0;
        constexpr   int GPIO_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg4_to_Seg1_Pg0::SPI_CSR_S1
        constexpr  XDB::REG_ADDR_TYPE SPI_CSR_S1 = 0x480;
        constexpr   XDB::REG_MASK_TYPE SPI_CSR_S1_RO_DAT = 0xffffffff;
        constexpr   int SPI_CSR_S1_RO_DAT_OFFSET = 0;
        constexpr   int SPI_CSR_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg4_to_Seg1_Pg0::SPI_WR_S1
        constexpr  XDB::REG_ADDR_TYPE SPI_WR_S1 = 0x484;
        constexpr   XDB::REG_MASK_TYPE SPI_WR_S1_RO_DAT = 0xffffffff;
        constexpr   int SPI_WR_S1_RO_DAT_OFFSET = 0;
        constexpr   int SPI_WR_S1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg4_to_Seg1_Pg0::SPI_RD_S1
        constexpr  XDB::REG_ADDR_TYPE SPI_RD_S1 = 0x48c;
        constexpr   XDB::REG_MASK_TYPE SPI_RD_S1_RO_DAT = 0xffffffff;
        constexpr   int SPI_RD_S1_RO_DAT_OFFSET = 0;
        constexpr   int SPI_RD_S1_RO_DAT_RESET = 0x0;
      // End Module CPI_Seg0_Pg4_to_Seg1_Pg0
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
      // Begin Module CPI_Seg0_Pg8_to_Seg1_Pg1
        // Definitions for CPI_Seg0_Pg8_to_Seg1_Pg1::XCSR_S1P1
        constexpr  XDB::REG_ADDR_TYPE XCSR_S1P1 = 0x800;
        constexpr   XDB::REG_MASK_TYPE XCSR_S1P1_RO_DAT = 0xffffffff;
        constexpr   int XCSR_S1P1_RO_DAT_OFFSET = 0;
        constexpr   int XCSR_S1P1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg8_to_Seg1_Pg1::XCAL_CSR_S1P1
        constexpr  XDB::REG_ADDR_TYPE XCAL_CSR_S1P1 = 0x804;
        constexpr   XDB::REG_MASK_TYPE XCAL_CSR_S1P1_RO_DAT = 0xffffffff;
        constexpr   int XCAL_CSR_S1P1_RO_DAT_OFFSET = 0;
        constexpr   int XCAL_CSR_S1P1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg8_to_Seg1_Pg1::XCAL_TMR_S1P1
        constexpr  XDB::REG_ADDR_TYPE XCAL_TMR_S1P1 = 0x808;
        constexpr   XDB::REG_MASK_TYPE XCAL_TMR_S1P1_RO_DAT = 0xffffffff;
        constexpr   int XCAL_TMR_S1P1_RO_DAT_OFFSET = 0;
        constexpr   int XCAL_TMR_S1P1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg8_to_Seg1_Pg1::XCAL_STAT_S1P1
        constexpr  XDB::REG_ADDR_TYPE XCAL_STAT_S1P1 = 0x80c;
        constexpr   XDB::REG_MASK_TYPE XCAL_STAT_S1P1_RO_DAT = 0xffffffff;
        constexpr   int XCAL_STAT_S1P1_RO_DAT_OFFSET = 0;
        constexpr   int XCAL_STAT_S1P1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg8_to_Seg1_Pg1::XCLKDCSYNC_S1P1
        constexpr  XDB::REG_ADDR_TYPE XCLKDCSYNC_S1P1 = 0x810;
        constexpr   XDB::REG_MASK_TYPE XCLKDCSYNC_S1P1_RO_DAT = 0xffffffff;
        constexpr   int XCLKDCSYNC_S1P1_RO_DAT_OFFSET = 0;
        constexpr   int XCLKDCSYNC_S1P1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg8_to_Seg1_Pg1::XCLK2DCSYNC_S1P1
        constexpr  XDB::REG_ADDR_TYPE XCLK2DCSYNC_S1P1 = 0x814;
        constexpr   XDB::REG_MASK_TYPE XCLK2DCSYNC_S1P1_RO_DAT = 0xffffffff;
        constexpr   int XCLK2DCSYNC_S1P1_RO_DAT_OFFSET = 0;
        constexpr   int XCLK2DCSYNC_S1P1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg8_to_Seg1_Pg1::XMISC_S1P1
        constexpr  XDB::REG_ADDR_TYPE XMISC_S1P1 = 0x820;
        constexpr   XDB::REG_MASK_TYPE XMISC_S1P1_RO_DAT = 0xffffffff;
        constexpr   int XMISC_S1P1_RO_DAT_OFFSET = 0;
        constexpr   int XMISC_S1P1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg8_to_Seg1_Pg1::XSBB_S1P1
        constexpr  XDB::REG_ADDR_TYPE XSBB_S1P1 = 0x824;
        constexpr   XDB::REG_MASK_TYPE XSBB_S1P1_RO_DAT = 0xffffffff;
        constexpr   int XSBB_S1P1_RO_DAT_OFFSET = 0;
        constexpr   int XSBB_S1P1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg8_to_Seg1_Pg1::XSLOW_S1P1
        constexpr  XDB::REG_ADDR_TYPE XSLOW_S1P1 = 0x828;
        constexpr   XDB::REG_MASK_TYPE XSLOW_S1P1_RO_DAT = 0xffffffff;
        constexpr   int XSLOW_S1P1_RO_DAT_OFFSET = 0;
        constexpr   int XSLOW_S1P1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg8_to_Seg1_Pg1::XBCNT_S1P1
        constexpr  XDB::REG_ADDR_TYPE XBCNT_S1P1 = 0x82c;
        constexpr   XDB::REG_MASK_TYPE XBCNT_S1P1_RO_DAT = 0xffffffff;
        constexpr   int XBCNT_S1P1_RO_DAT_OFFSET = 0;
        constexpr   int XBCNT_S1P1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg8_to_Seg1_Pg1::XSYNCEN_S1P1
        constexpr  XDB::REG_ADDR_TYPE XSYNCEN_S1P1 = 0x830;
        constexpr   XDB::REG_MASK_TYPE XSYNCEN_S1P1_RO_DAT = 0xffffffff;
        constexpr   int XSYNCEN_S1P1_RO_DAT_OFFSET = 0;
        constexpr   int XSYNCEN_S1P1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg8_to_Seg1_Pg1::XCAGE_S1P1
        constexpr  XDB::REG_ADDR_TYPE XCAGE_S1P1 = 0x834;
        constexpr   XDB::REG_MASK_TYPE XCAGE_S1P1_RO_DAT = 0xffffffff;
        constexpr   int XCAGE_S1P1_RO_DAT_OFFSET = 0;
        constexpr   int XCAGE_S1P1_RO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg0_Pg8_to_Seg1_Pg1::FXEVDLY_S1P1
        constexpr  XDB::REG_ADDR_TYPE FXEVDLY_S1P1 = 0x840;
        constexpr   XDB::REG_MASK_TYPE FXEVDLY_S1P1_RO_DAT = 0xffffffff;
        constexpr   int FXEVDLY_S1P1_RO_DAT_OFFSET = 0;
        constexpr   int FXEVDLY_S1P1_RO_DAT_RESET = 0x0;
        // End Module CPI_Seg0_Pg8_to_Seg1_Pg1
#ifdef INSTALL_REGTABLE
        void installRegTable(XDB::RegisterTable *tbl) {
            XDB::RegisterTable &myRegs = tbl->addLevel("CPIX");
            // Module CPI_Seg0_Page01
            myRegs.add(new XDB::RegisterInfo("CALBUS", CALBUS, 0, 0xffff03ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(CALBUS_CVAL_WE), static_cast<unsigned int>(CALBUS_CVAL),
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
            myRegs.add(new XDB::RegisterInfo("FPGA_REV", FPGA_REV, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("ITR_CTL", ITR_CTL, 0, 0x1ffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(ITR_CTL_INTRPT_MSI_WE), static_cast<unsigned int>(ITR_CTL_INTRPT_MSI),
                           "WE", static_cast<unsigned int>(ITR_CTL_INTRPT_EN_WE), static_cast<unsigned int>(ITR_CTL_INTRPT_EN),
                           "WE", static_cast<unsigned int>(ITR_CTL_MIR_EN_WE), static_cast<unsigned int>(ITR_CTL_MIR_EN),
                           "WE", static_cast<unsigned int>(ITR_CTL_CLR_ERR_WE), static_cast<unsigned int>(ITR_CTL_CLR_ERR),
                           "W", static_cast<unsigned int>(ITR_CTL_CLR_ERR), static_cast<unsigned int>(ITR_CTL_CLR_ERR),
                           "WE", static_cast<unsigned int>(ITR_CTL_HOLD_OFF_WE), static_cast<unsigned int>(ITR_CTL_HOLD_OFF),
                           "WE", static_cast<unsigned int>(ITR_CTL_WD_TIMER_WE), static_cast<unsigned int>(ITR_CTL_WD_TIMER), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("MIR_CPUL", MIR_CPUL, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("MIR_CPUU", MIR_CPUU, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("SEG0_CTL", SEG0_CTL, 0, 0x7f),
                       new XDB::RWBitControl(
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
            myRegs.add(new XDB::RegisterInfo("ELOGTRG", ELOGTRG, 0, 0x7f3fff),
                       new XDB::RWBitControl(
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
            myRegs.add(new XDB::RegisterInfo("EV2DBG", EV2DBG, 0, 0xffbfffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(EV2DBG_ALGN_EN), static_cast<unsigned int>(EV2DBG_ALGN_EN),
                           "WE", static_cast<unsigned int>(EV2DBG_FRC_WE), static_cast<unsigned int>(0x3f800000),
                           "RC", static_cast<unsigned int>(EV2DBG_FAIL), static_cast<unsigned int>(EV2DBG_FAIL),
                           "RC", static_cast<unsigned int>(EV2DBG_OPC), static_cast<unsigned int>(EV2DBG_OPC),
                           "RC", static_cast<unsigned int>(EV2DBG_OPR), static_cast<unsigned int>(EV2DBG_OPR),
                           "RC", static_cast<unsigned int>(EV2DBG_EV), static_cast<unsigned int>(EV2DBG_EV), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("RTC", RTC, 0, 0x0));
            // Module CPI_Seg0_Debug
            myRegs.add(new XDB::RegisterInfo("IPP_LOG_CMP0", IPP_LOG_CMP0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IPP_LOG_CMP1", IPP_LOG_CMP1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IPP_LOG_CMP2", IPP_LOG_CMP2, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IPP_LOG_CMP3", IPP_LOG_CMP3, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IPP_LOG_CSR", IPP_LOG_CSR, 0, 0xbf7e1fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(IPP_LOG_CSR_BAR_MSK_WE), static_cast<unsigned int>(0x7e000000),
                           "WE", static_cast<unsigned int>(IPP_LOG_CSR_BAR_CMP_WE), static_cast<unsigned int>(0xfc0000),
                           "WE", static_cast<unsigned int>(IPP_LOG_CSR_SIZE_WE), static_cast<unsigned int>(0x0),
                           "WE", static_cast<unsigned int>(IPP_LOG_CSR_TRIG_WE), static_cast<unsigned int>(0xc),
                           "WE", static_cast<unsigned int>(IPP_LOG_CSR_EN_WE), static_cast<unsigned int>(IPP_LOG_CSR_EN), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IPP_LOG_FILT", IPP_LOG_FILT, 0, 0xbfff),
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
            myRegs.add(new XDB::RegisterInfo("OPA_LOG_CSR", OPA_LOG_CSR, 0, 0xbf7e1fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(OPA_LOG_CSR_BAR_MSK_WE), static_cast<unsigned int>(0x7e000000),
                           "WE", static_cast<unsigned int>(OPA_LOG_CSR_BAR_CMP_WE), static_cast<unsigned int>(0xfc0000),
                           "WE", static_cast<unsigned int>(OPA_LOG_CSR_SIZE_WE), static_cast<unsigned int>(OPA_LOG_CSR_SIZE),
                           "WE", static_cast<unsigned int>(OPA_LOG_CSR_TRIG_WE), static_cast<unsigned int>(0xc),
                           "WE", static_cast<unsigned int>(OPA_LOG_CSR_EN_WE), static_cast<unsigned int>(OPA_LOG_CSR_EN), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("OPA_LOG_FILT", OPA_LOG_FILT, 0, 0xbfff),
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
            // Module CPI_Seg0_Pg4_to_Seg1_Pg0_S1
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
            myRegs.add(new XDB::RegisterInfo("GPIO_S1", GPIO_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("I2C_CSR_S1", I2C_CSR_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("I2C_RD_S1", I2C_RD_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("I2C_WR_S1", I2C_WR_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("JTAG_CSR_S1", JTAG_CSR_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("JTAG_RD0_S1", JTAG_RD0_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("JTAG_RD1_S1", JTAG_RD1_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("JTAG_WR_S1", JTAG_WR_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SBUS_CTL_S1", SBUS_CTL_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SBUS_STAT_S1", SBUS_STAT_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SEG_STATL_S1", SEG_STATL_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SEG_STATU_S1", SEG_STATU_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SPI_CSR_S1", SPI_CSR_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SPI_RD_S1", SPI_RD_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SPI_WR_S1", SPI_WR_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("STP_CSR_S1", STP_CSR_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("STP_INSTR_P_S1", STP_INSTR_P_S1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("TAGDELAY_S1", TAGDELAY_S1, 0, 0x0));
            // Module CPI_Dbg_Segment_S1
            myRegs.add(new XDB::RegisterInfo("DBG_CMQ_P_S1", DBG_CMQ_P_S1, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("DBG_CMQ_S1", DBG_CMQ_S1, 0, 0x0),
                       new XDB::MemHydrant(1024,DBG_CMQ_P_S1,DBG_CMQ_P_S1_ADR));
            myRegs.add(new XDB::RegisterInfo("DBG_DCPL_P_S1", DBG_DCPL_P_S1, 0, 0x1fff));
            myRegs.add(new XDB::RegisterInfo("DBG_DCPL_S1", DBG_DCPL_S1, 0, 0x0),
                       new XDB::MemHydrant(2048,DBG_DCPL_P_S1,DBG_DCPL_P_S1_ADR));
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
            // Module CPI_Seg0_Pg8_to_Seg1_Pg1
            myRegs.add(new XDB::RegisterInfo("FXEVDLY_S1P1", FXEVDLY_S1P1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("XBCNT_S1P1", XBCNT_S1P1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("XCAGE_S1P1", XCAGE_S1P1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("XCAL_CSR_S1P1", XCAL_CSR_S1P1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("XCAL_STAT_S1P1", XCAL_STAT_S1P1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("XCAL_TMR_S1P1", XCAL_TMR_S1P1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("XCLK2DCSYNC_S1P1", XCLK2DCSYNC_S1P1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("XCLKDCSYNC_S1P1", XCLKDCSYNC_S1P1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("XCSR_S1P1", XCSR_S1P1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("XMISC_S1P1", XMISC_S1P1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("XSBB_S1P1", XSBB_S1P1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("XSLOW_S1P1", XSLOW_S1P1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("XSYNCEN_S1P1", XSYNCEN_S1P1, 0, 0x0));
        }
#endif // INSTALL_REGTABLE
      } // End CPIX

#ifdef INSTALL_REGTABLE
      void installRegTable(XDB::RegisterTable *tbl) {

        CPIX::installRegTable(tbl);

      }
#endif // INSTALL_REGTABLE
    } // namespace SEG0
    namespace SEG1 {
      namespace CPIX { 
     // Begin Module CPI_Seg1_Page0
        // Definitions for CPI_Seg1_Page0::SEG_DIAG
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
        // Definitions for CPI_Seg1_Page0::TAGDELAY
        constexpr  XDB::REG_ADDR_TYPE TAGDELAY = 0x4;
        constexpr   XDB::REG_MASK_TYPE TAGDELAY_TAG = 0xff000000;
        constexpr   int TAGDELAY_TAG_OFFSET = 24;
        constexpr   int TAGDELAY_TAG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TAGDELAY_DLY = 0xffffff;
        constexpr   int TAGDELAY_DLY_OFFSET = 0;
        constexpr   int TAGDELAY_DLY_RESET = 0x0;
        // Definitions for CPI_Seg1_Page0::SEG_STATL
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
        constexpr   XDB::REG_MASK_TYPE SEG_STATL_XERR = 0x80;
        constexpr   int SEG_STATL_XERR_OFFSET = 7;
        constexpr   int SEG_STATL_XERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG_STATL_XBRST_BSY = 0x40;
        constexpr   int SEG_STATL_XBRST_BSY_OFFSET = 6;
        constexpr   int SEG_STATL_XBRST_BSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG_STATL_CAL_BUSY = 0x20;
        constexpr   int SEG_STATL_CAL_BUSY_OFFSET = 5;
        constexpr   int SEG_STATL_CAL_BUSY_RESET = 0x0;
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
        // Definitions for CPI_Seg1_Page0::SEG_STATU
        constexpr  XDB::REG_ADDR_TYPE SEG_STATU = 0xc;
        constexpr   XDB::REG_MASK_TYPE SEG_STATU_TAG = 0xff000000;
        constexpr   int SEG_STATU_TAG_OFFSET = 24;
        constexpr   int SEG_STATU_TAG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEG_STATU_PBITS = 0xffffff;
        constexpr   int SEG_STATU_PBITS_OFFSET = 0;
        constexpr   int SEG_STATU_PBITS_RESET = 0x0;
        // Definitions for CPI_Seg1_Page0::SBUS_CTL
        constexpr  XDB::REG_ADDR_TYPE SBUS_CTL = 0x10;
        constexpr   XDB::REG_MASK_TYPE SBUS_CTL_RST = 0x80000000;
        constexpr   int SBUS_CTL_RST_OFFSET = 31;
        constexpr   int SBUS_CTL_RST_RESET = 0x0;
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
        // Definitions for CPI_Seg1_Page0::SBUS_STAT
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
        // Definitions for CPI_Seg1_Page0::SEG_LFSR
        constexpr  XDB::REG_ADDR_TYPE SEG_LFSR = 0x18;
        constexpr   XDB::REG_MASK_TYPE SEG_LFSR_SEED = 0xffffffff;
        constexpr   int SEG_LFSR_SEED_OFFSET = 0;
        constexpr   int SEG_LFSR_SEED_RESET = 0x0;
        // Definitions for CPI_Seg1_Page0::SEG_LFSRU
        constexpr  XDB::REG_ADDR_TYPE SEG_LFSRU = 0x1c;
        constexpr   XDB::REG_MASK_TYPE SEG_LFSRU_SEED = 0xffffffff;
        constexpr   int SEG_LFSRU_SEED_OFFSET = 0;
        constexpr   int SEG_LFSRU_SEED_RESET = 0x0;
        // Definitions for CPI_Seg1_Page0::DMA_CSR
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
        // Definitions for CPI_Seg1_Page0::DMA_CPUL
        constexpr  XDB::REG_ADDR_TYPE DMA_CPUL = 0x24;
        constexpr   XDB::REG_MASK_TYPE DMA_CPUL_ADR = 0xfffffffc;
        constexpr   int DMA_CPUL_ADR_OFFSET = 2;
        constexpr   int DMA_CPUL_ADR_RESET = 0x0;
        // Definitions for CPI_Seg1_Page0::DMA_CPUU
        constexpr  XDB::REG_ADDR_TYPE DMA_CPUU = 0x28;
        constexpr   XDB::REG_MASK_TYPE DMA_CPUU_ADR = 0xffffffff;
        constexpr   int DMA_CPUU_ADR_OFFSET = 0;
        constexpr   int DMA_CPUU_ADR_RESET = 0x0;
        // Definitions for CPI_Seg1_Page0::DSQ_CTL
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
        // Definitions for CPI_Seg1_Page0::DSQ_STAT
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
        // Definitions for CPI_Seg1_Page0::DSQ_BASE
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
        // Definitions for CPI_Seg1_Page0::DSQ_MCTR
        constexpr  XDB::REG_ADDR_TYPE DSQ_MCTR = 0x3c;
        constexpr   XDB::REG_MASK_TYPE DSQ_MCTR_CNT = 0xffffff;
        constexpr   int DSQ_MCTR_CNT_OFFSET = 0;
        constexpr   int DSQ_MCTR_CNT_RESET = 0x0;
        // Definitions for CPI_Seg1_Page0::DSQ_MFIFO
        constexpr  XDB::REG_ADDR_TYPE DSQ_MFIFO = 0x40;
        constexpr   XDB::REG_MASK_TYPE DSQ_MFIFO_DAT = 0xffffffff;
        constexpr   int DSQ_MFIFO_DAT_OFFSET = 0;
        constexpr   int DSQ_MFIFO_DAT_RESET = 0x0;
        // Definitions for CPI_Seg1_Page0::DSQ_MFIFO_P
        constexpr  XDB::REG_ADDR_TYPE DSQ_MFIFO_P = 0x44;
        constexpr   XDB::REG_MASK_TYPE DSQ_MFIFO_P_WCNT = 0x1ff0000;
        constexpr   int DSQ_MFIFO_P_WCNT_OFFSET = 16;
        constexpr   int DSQ_MFIFO_P_WCNT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_MFIFO_P_ADR = 0xff;
        constexpr   int DSQ_MFIFO_P_ADR_OFFSET = 0;
        constexpr   int DSQ_MFIFO_P_ADR_RESET = 0x0;
        // Definitions for CPI_Seg1_Page0::DSQ_MEM
        constexpr  XDB::REG_ADDR_TYPE DSQ_MEM = 0x48;
        constexpr   XDB::REG_MASK_TYPE DSQ_MEM_DAT = 0xffffffff;
        constexpr   int DSQ_MEM_DAT_OFFSET = 0;
        constexpr   int DSQ_MEM_DAT_RESET = 0x0;
        // Definitions for CPI_Seg1_Page0::DSQ_MEM_P
        constexpr  XDB::REG_ADDR_TYPE DSQ_MEM_P = 0x4c;
        constexpr   XDB::REG_MASK_TYPE DSQ_MEM_P_BNK = 0x1c00000;
        constexpr   int DSQ_MEM_P_BNK_OFFSET = 22;
        constexpr   int DSQ_MEM_P_BNK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSQ_MEM_P_ADR = 0x3fffff;
        constexpr   int DSQ_MEM_P_ADR_OFFSET = 0;
        constexpr   int DSQ_MEM_P_ADR_RESET = 0x0;
        // Definitions for CPI_Seg1_Page0::STP_CSR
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
        // Definitions for CPI_Seg1_Page0::STP_INSTR
        constexpr  XDB::REG_ADDR_TYPE STP_INSTR = 0x50;
        constexpr   XDB::REG_MASK_TYPE STP_INSTR_DAT = 0xffffffff;
        constexpr   int STP_INSTR_DAT_OFFSET = 0;
        constexpr   int STP_INSTR_DAT_RESET = 0x0;
        // Definitions for CPI_Seg1_Page0::STP_INSTR_P
        constexpr  XDB::REG_ADDR_TYPE STP_INSTR_P = 0x54;
        constexpr   XDB::REG_MASK_TYPE STP_INSTR_P_ADR = 0x1ff;
        constexpr   int STP_INSTR_P_ADR_OFFSET = 0;
        constexpr   int STP_INSTR_P_ADR_RESET = 0x0;
        // Definitions for CPI_Seg1_Page0::JTAG_CSR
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
        // Definitions for CPI_Seg1_Page0::JTAG_WR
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
        // Definitions for CPI_Seg1_Page0::JTAG_RD0
        constexpr  XDB::REG_ADDR_TYPE JTAG_RD0 = 0x68;
        constexpr   XDB::REG_MASK_TYPE JTAG_RD0_DAT = 0xffffffff;
        constexpr   int JTAG_RD0_DAT_OFFSET = 0;
        constexpr   int JTAG_RD0_DAT_RESET = 0x0;
        // Definitions for CPI_Seg1_Page0::JTAG_RD1
        constexpr  XDB::REG_ADDR_TYPE JTAG_RD1 = 0x6c;
        constexpr   XDB::REG_MASK_TYPE JTAG_RD1_DAT = 0xffffffff;
        constexpr   int JTAG_RD1_DAT_OFFSET = 0;
        constexpr   int JTAG_RD1_DAT_RESET = 0x0;
        // Definitions for CPI_Seg1_Page0::EVDSQ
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
        // Definitions for CPI_Seg1_Page0::EVMAP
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
        // Definitions for CPI_Seg1_Page0::EVGEN
        constexpr  XDB::REG_ADDR_TYPE EVGEN = 0xd8;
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
        // Definitions for CPI_Seg1_Page0::I2C_CSR
        constexpr  XDB::REG_ADDR_TYPE I2C_CSR = 0x70;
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
        // Definitions for CPI_Seg1_Page0::I2C_WR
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
        // Definitions for CPI_Seg1_Page0::I2C_RD
        constexpr  XDB::REG_ADDR_TYPE I2C_RD = 0x78;
        constexpr   XDB::REG_MASK_TYPE I2C_RD_DAT = 0xffffffff;
        constexpr   int I2C_RD_DAT_OFFSET = 0;
        constexpr   int I2C_RD_DAT_RESET = 0x0;
        // Definitions for CPI_Seg1_Page0::GPIO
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
        // Definitions for CPI_Seg1_Page0::SPI_CSR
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
        constexpr   XDB::REG_MASK_TYPE SPI_CSR_SPEED_WE = 0x4;
        constexpr   int SPI_CSR_SPEED_WE_OFFSET = 2;
        constexpr   int SPI_CSR_SPEED_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SPI_CSR_SPEED = 0x3;
        constexpr   int SPI_CSR_SPEED_OFFSET = 0;
        constexpr   int SPI_CSR_SPEED_RESET = 0x0;
        // Definitions for CPI_Seg1_Page0::SPI_WR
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
        // Definitions for CPI_Seg1_Page0::SPI_RD
        constexpr  XDB::REG_ADDR_TYPE SPI_RD = 0x8c;
        constexpr   XDB::REG_MASK_TYPE SPI_RD_DAT = 0xffffffff;
        constexpr   int SPI_RD_DAT_OFFSET = 0;
        constexpr   int SPI_RD_DAT_RESET = 0x0;
        // Definitions for CPI_Seg1_Page0::SPI_RD_DMA
        constexpr  XDB::REG_ADDR_TYPE SPI_RD_DMA = 0x88;
        constexpr   XDB::REG_MASK_TYPE SPI_RD_DMA_DAT = 0xffffffff;
        constexpr   int SPI_RD_DMA_DAT_OFFSET = 0;
      // End Module CPI_Seg1_Page0
      // Begin Module CPI_Seg1_Page1
        // Definitions for CPI_Seg1_Page1::XCSR
        constexpr  XDB::REG_ADDR_TYPE XCSR = 0x100;
        constexpr   XDB::REG_MASK_TYPE XCSR_ERR_SBB = 0x10000;
        constexpr   int XCSR_ERR_SBB_OFFSET = 16;
        constexpr   int XCSR_ERR_SBB_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XCSR_BSY_CAL = 0x40;
        constexpr   int XCSR_BSY_CAL_OFFSET = 6;
        constexpr   int XCSR_BSY_CAL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XCSR_BSY_ABUS = 0x20;
        constexpr   int XCSR_BSY_ABUS_OFFSET = 5;
        constexpr   int XCSR_BSY_ABUS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XCSR_BSY_BRST = 0x8;
        constexpr   int XCSR_BSY_BRST_OFFSET = 3;
        constexpr   int XCSR_BSY_BRST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XCSR_BSY_XBRST = 0x4;
        constexpr   int XCSR_BSY_XBRST_OFFSET = 2;
        constexpr   int XCSR_BSY_XBRST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XCSR_BSY_IDL = 0x2;
        constexpr   int XCSR_BSY_IDL_OFFSET = 1;
        constexpr   int XCSR_BSY_IDL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XCSR_BSY_CMD = 0x1;
        constexpr   int XCSR_BSY_CMD_OFFSET = 0;
        constexpr   int XCSR_BSY_CMD_RESET = 0x0;
        // Definitions for CPI_Seg1_Page1::XCAL_CSR
        constexpr  XDB::REG_ADDR_TYPE XCAL_CSR = 0x104;
        constexpr   XDB::REG_MASK_TYPE XCAL_CSR_ABUSY = 0x20000;
        constexpr   int XCAL_CSR_ABUSY_OFFSET = 17;
        constexpr   int XCAL_CSR_ABUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XCAL_CSR_ABUS_WE = 0x10000;
        constexpr   int XCAL_CSR_ABUS_WE_OFFSET = 16;
        constexpr   int XCAL_CSR_ABUS_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XCAL_CSR_ABUS = 0xf000;
        constexpr   int XCAL_CSR_ABUS_OFFSET = 12;
        constexpr   int XCAL_CSR_ABUS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XCAL_CSR_CBRST = 0x800;
        constexpr   int XCAL_CSR_CBRST_OFFSET = 11;
        constexpr   XDB::REG_MASK_TYPE XCAL_CSR_CBUSY = 0x400;
        constexpr   int XCAL_CSR_CBUSY_OFFSET = 10;
        constexpr   int XCAL_CSR_CBUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XCAL_CSR_G_WE = 0x200;
        constexpr   int XCAL_CSR_G_WE_OFFSET = 9;
        constexpr   int XCAL_CSR_G_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XCAL_CSR_G = 0x100;
        constexpr   int XCAL_CSR_G_OFFSET = 8;
        constexpr   int XCAL_CSR_G_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XCAL_CSR_LS_WE = 0x80;
        constexpr   int XCAL_CSR_LS_WE_OFFSET = 7;
        constexpr   int XCAL_CSR_LS_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XCAL_CSR_LS = 0x40;
        constexpr   int XCAL_CSR_LS_OFFSET = 6;
        constexpr   int XCAL_CSR_LS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XCAL_CSR_HS_WE = 0x20;
        constexpr   int XCAL_CSR_HS_WE_OFFSET = 5;
        constexpr   int XCAL_CSR_HS_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XCAL_CSR_HS = 0x10;
        constexpr   int XCAL_CSR_HS_OFFSET = 4;
        constexpr   int XCAL_CSR_HS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XCAL_CSR_LF_WE = 0x8;
        constexpr   int XCAL_CSR_LF_WE_OFFSET = 3;
        constexpr   int XCAL_CSR_LF_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XCAL_CSR_LF = 0x4;
        constexpr   int XCAL_CSR_LF_OFFSET = 2;
        constexpr   int XCAL_CSR_LF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XCAL_CSR_HF_WE = 0x2;
        constexpr   int XCAL_CSR_HF_WE_OFFSET = 1;
        constexpr   int XCAL_CSR_HF_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XCAL_CSR_HF = 0x1;
        constexpr   int XCAL_CSR_HF_OFFSET = 0;
        constexpr   int XCAL_CSR_HF_RESET = 0x0;
        // Definitions for CPI_Seg1_Page1::XCAL_TMR
        constexpr  XDB::REG_ADDR_TYPE XCAL_TMR = 0x108;
        constexpr   XDB::REG_MASK_TYPE XCAL_TMR_AVAL_WE = 0x80000000;
        constexpr   int XCAL_TMR_AVAL_WE_OFFSET = 31;
        constexpr   int XCAL_TMR_AVAL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XCAL_TMR_AVAL = 0x7fff0000;
        constexpr   int XCAL_TMR_AVAL_OFFSET = 16;
        constexpr   int XCAL_TMR_AVAL_RESET = 0x32;
        constexpr   XDB::REG_MASK_TYPE XCAL_TMR_CVAL_WE = 0x8000;
        constexpr   int XCAL_TMR_CVAL_WE_OFFSET = 15;
        constexpr   int XCAL_TMR_CVAL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XCAL_TMR_CVAL = 0x7fff;
        constexpr   int XCAL_TMR_CVAL_OFFSET = 0;
        constexpr   int XCAL_TMR_CVAL_RESET = 0x32;
        // Definitions for CPI_Seg1_Page1::XCAL_STAT
        constexpr  XDB::REG_ADDR_TYPE XCAL_STAT = 0x10c;
        constexpr   XDB::REG_MASK_TYPE XCAL_STAT_ATMR = 0x7fff0000;
        constexpr   int XCAL_STAT_ATMR_OFFSET = 16;
        constexpr   int XCAL_STAT_ATMR_RESET = 0x32;
        constexpr   XDB::REG_MASK_TYPE XCAL_STAT_CTMR = 0x7fff;
        constexpr   int XCAL_STAT_CTMR_OFFSET = 0;
        constexpr   int XCAL_STAT_CTMR_RESET = 0x32;
        // Definitions for CPI_Seg1_Page1::XCLKDCSYNC
        constexpr  XDB::REG_ADDR_TYPE XCLKDCSYNC = 0x110;
        constexpr   XDB::REG_MASK_TYPE XCLKDCSYNC_CNT = 0xffff;
        constexpr   int XCLKDCSYNC_CNT_OFFSET = 0;
        constexpr   int XCLKDCSYNC_CNT_RESET = 0x140;
        // Definitions for CPI_Seg1_Page1::XCLK2DCSYNC
        constexpr  XDB::REG_ADDR_TYPE XCLK2DCSYNC = 0x114;
        constexpr   XDB::REG_MASK_TYPE XCLK2DCSYNC_CNT = 0xffff;
        constexpr   int XCLK2DCSYNC_CNT_OFFSET = 0;
        constexpr   int XCLK2DCSYNC_CNT_RESET = 0x32;
        // Definitions for CPI_Seg1_Page1::XMISC
        constexpr  XDB::REG_ADDR_TYPE XMISC = 0x120;
        constexpr   XDB::REG_MASK_TYPE XMISC_CKR_SB2_50REF_WE = 0x20000000;
        constexpr   int XMISC_CKR_SB2_50REF_WE_OFFSET = 29;
        constexpr   int XMISC_CKR_SB2_50REF_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XMISC_CKR_SB2_50REF = 0x10000000;
        constexpr   int XMISC_CKR_SB2_50REF_OFFSET = 28;
        constexpr   int XMISC_CKR_SB2_50REF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XMISC_CKR_SB1_50REF_WE = 0x8000000;
        constexpr   int XMISC_CKR_SB1_50REF_WE_OFFSET = 27;
        constexpr   int XMISC_CKR_SB1_50REF_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XMISC_CKR_SB1_50REF = 0x4000000;
        constexpr   int XMISC_CKR_SB1_50REF_OFFSET = 26;
        constexpr   int XMISC_CKR_SB1_50REF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XMISC_DUT_SITE_ON = 0x2000000;
        constexpr   int XMISC_DUT_SITE_ON_OFFSET = 25;
        constexpr   int XMISC_DUT_SITE_ON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XMISC_HVAUTHZD = 0x1000000;
        constexpr   int XMISC_HVAUTHZD_OFFSET = 24;
        constexpr   int XMISC_HVAUTHZD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XMISC_PROGB_WE = 0x800000;
        constexpr   int XMISC_PROGB_WE_OFFSET = 23;
        constexpr   int XMISC_PROGB_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XMISC_PROGB = 0x400000;
        constexpr   int XMISC_PROGB_OFFSET = 22;
        constexpr   int XMISC_PROGB_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XMISC_JTAGSEL_WE = 0x200000;
        constexpr   int XMISC_JTAGSEL_WE_OFFSET = 21;
        constexpr   int XMISC_JTAGSEL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XMISC_JTAGSEL = 0x1c0000;
        constexpr   int XMISC_JTAGSEL_OFFSET = 18;
        constexpr   int XMISC_JTAGSEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XMISC_JTAGEN_WE = 0x20000;
        constexpr   int XMISC_JTAGEN_WE_OFFSET = 17;
        constexpr   int XMISC_JTAGEN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XMISC_JTAGEN = 0x10000;
        constexpr   int XMISC_JTAGEN_OFFSET = 16;
        constexpr   int XMISC_JTAGEN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XMISC_ARST_WE = 0x4000;
        constexpr   int XMISC_ARST_WE_OFFSET = 14;
        constexpr   int XMISC_ARST_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XMISC_ARST = 0x2000;
        constexpr   int XMISC_ARST_OFFSET = 13;
        constexpr   int XMISC_ARST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XMISC_RSTSBB = 0x1000;
        constexpr   int XMISC_RSTSBB_OFFSET = 12;
        constexpr   int XMISC_RSTSBB_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XMISC_STRAP_CPIXP = 0x800;
        constexpr   int XMISC_STRAP_CPIXP_OFFSET = 11;
        constexpr   XDB::REG_MASK_TYPE XMISC_STRAP_BUS = 0x400;
        constexpr   int XMISC_STRAP_BUS_OFFSET = 10;
        constexpr   XDB::REG_MASK_TYPE XMISC_STRAP_FX2 = 0x200;
        constexpr   int XMISC_STRAP_FX2_OFFSET = 9;
        constexpr   XDB::REG_MASK_TYPE XMISC_HVAUTHZD_OVR_WE = 0x80;
        constexpr   int XMISC_HVAUTHZD_OVR_WE_OFFSET = 7;
        constexpr   XDB::REG_MASK_TYPE XMISC_HVAUTHZD_OVR = 0x60;
        constexpr   int XMISC_HVAUTHZD_OVR_OFFSET = 5;
        constexpr   int XMISC_HVAUTHZD_OVR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XMISC_DUT_SITE_ON_OVR_WE = 0x10;
        constexpr   int XMISC_DUT_SITE_ON_OVR_WE_OFFSET = 4;
        constexpr   int XMISC_DUT_SITE_ON_OVR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XMISC_DUT_SITE_ON_OVR = 0xc;
        constexpr   int XMISC_DUT_SITE_ON_OVR_OFFSET = 2;
        constexpr   int XMISC_DUT_SITE_ON_OVR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XMISC_CLKON_WE = 0x2;
        constexpr   int XMISC_CLKON_WE_OFFSET = 1;
        constexpr   int XMISC_CLKON_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XMISC_CLKON = 0x1;
        constexpr   int XMISC_CLKON_OFFSET = 0;
        constexpr   int XMISC_CLKON_RESET = 0x1;
        // Definitions for CPI_Seg1_Page1::XSBB
        constexpr  XDB::REG_ADDR_TYPE XSBB = 0x124;
        constexpr   XDB::REG_MASK_TYPE XSBB_ERR_RSTA = 0x80000000;
        constexpr   int XSBB_ERR_RSTA_OFFSET = 31;
        constexpr   int XSBB_ERR_RSTA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XSBB_ERR_RSTB = 0x40000000;
        constexpr   int XSBB_ERR_RSTB_OFFSET = 30;
        constexpr   int XSBB_ERR_RSTB_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XSBB_ERR_BCNTL = 0x20000000;
        constexpr   int XSBB_ERR_BCNTL_OFFSET = 29;
        constexpr   int XSBB_ERR_BCNTL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XSBB_ERR_BCNTH = 0x10000000;
        constexpr   int XSBB_ERR_BCNTH_OFFSET = 28;
        constexpr   int XSBB_ERR_BCNTH_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XSBB_ERR_HCNTL = 0x8000000;
        constexpr   int XSBB_ERR_HCNTL_OFFSET = 27;
        constexpr   int XSBB_ERR_HCNTL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XSBB_ERR_HCNTH = 0x4000000;
        constexpr   int XSBB_ERR_HCNTH_OFFSET = 26;
        constexpr   int XSBB_ERR_HCNTH_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XSBB_ERR_TMO_WT = 0x2000000;
        constexpr   int XSBB_ERR_TMO_WT_OFFSET = 25;
        constexpr   int XSBB_ERR_TMO_WT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XSBB_ERR_TMO_RD = 0x1000000;
        constexpr   int XSBB_ERR_TMO_RD_OFFSET = 24;
        constexpr   int XSBB_ERR_TMO_RD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XSBB_ERR_TMO_R2R = 0x800000;
        constexpr   int XSBB_ERR_TMO_R2R_OFFSET = 23;
        constexpr   int XSBB_ERR_TMO_R2R_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XSBB_ERR_ITR = 0x400000;
        constexpr   int XSBB_ERR_ITR_OFFSET = 22;
        constexpr   int XSBB_ERR_ITR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XSBB_ERR_ROV = 0x200000;
        constexpr   int XSBB_ERR_ROV_OFFSET = 21;
        constexpr   int XSBB_ERR_ROV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XSBB_ERR_STALL = 0x100000;
        constexpr   int XSBB_ERR_STALL_OFFSET = 20;
        constexpr   int XSBB_ERR_STALL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XSBB_SBSM = 0x7c000;
        constexpr   int XSBB_SBSM_OFFSET = 14;
        constexpr   int XSBB_SBSM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XSBB_CMDSM = 0x3c00;
        constexpr   int XSBB_CMDSM_OFFSET = 10;
        constexpr   int XSBB_CMDSM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XSBB_BSY_SBB = 0x200;
        constexpr   int XSBB_BSY_SBB_OFFSET = 9;
        constexpr   int XSBB_BSY_SBB_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XSBB_TMO_R2R_WE = 0x100;
        constexpr   int XSBB_TMO_R2R_WE_OFFSET = 8;
        constexpr   int XSBB_TMO_R2R_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XSBB_TMO_R2R = 0xc0;
        constexpr   int XSBB_TMO_R2R_OFFSET = 6;
        constexpr   int XSBB_TMO_R2R_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XSBB_TMO_RDAT_WE = 0x20;
        constexpr   int XSBB_TMO_RDAT_WE_OFFSET = 5;
        constexpr   int XSBB_TMO_RDAT_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XSBB_TMO_RDAT = 0x18;
        constexpr   int XSBB_TMO_RDAT_OFFSET = 3;
        constexpr   int XSBB_TMO_RDAT_RESET = 0x2;
        constexpr   XDB::REG_MASK_TYPE XSBB_TMO_WAIT_WE = 0x4;
        constexpr   int XSBB_TMO_WAIT_WE_OFFSET = 2;
        constexpr   int XSBB_TMO_WAIT_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XSBB_TMO_WAIT = 0x3;
        constexpr   int XSBB_TMO_WAIT_OFFSET = 0;
        constexpr   int XSBB_TMO_WAIT_RESET = 0x1;
        // Definitions for CPI_Seg1_Page1::XSLOW
        constexpr  XDB::REG_ADDR_TYPE XSLOW = 0x128;
        constexpr   XDB::REG_MASK_TYPE XSLOW_VAL = 0xffff;
        constexpr   int XSLOW_VAL_OFFSET = 0;
        constexpr   int XSLOW_VAL_RESET = 0x0;
        // Definitions for CPI_Seg1_Page1::XBCNT
        constexpr  XDB::REG_ADDR_TYPE XBCNT = 0x12c;
        constexpr   XDB::REG_MASK_TYPE XBCNT_BURST_WE = 0x20000000;
        constexpr   int XBCNT_BURST_WE_OFFSET = 29;
        constexpr   int XBCNT_BURST_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XBCNT_BURST = 0x10000000;
        constexpr   int XBCNT_BURST_OFFSET = 28;
        constexpr   int XBCNT_BURST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XBCNT_DAT_WE = 0x1000000;
        constexpr   int XBCNT_DAT_WE_OFFSET = 24;
        constexpr   int XBCNT_DAT_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XBCNT_DAT = 0xffffff;
        constexpr   int XBCNT_DAT_OFFSET = 0;
        constexpr   int XBCNT_DAT_RESET = 0x0;
        // Definitions for CPI_Seg1_Page1::XSYNCEN
        constexpr  XDB::REG_ADDR_TYPE XSYNCEN = 0x130;
        constexpr   XDB::REG_MASK_TYPE XSYNCEN_S8_WE = 0x80000000;
        constexpr   int XSYNCEN_S8_WE_OFFSET = 31;
        constexpr   int XSYNCEN_S8_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XSYNCEN_S8 = 0x70000000;
        constexpr   int XSYNCEN_S8_OFFSET = 28;
        constexpr   int XSYNCEN_S8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XSYNCEN_S7_WE = 0x8000000;
        constexpr   int XSYNCEN_S7_WE_OFFSET = 27;
        constexpr   int XSYNCEN_S7_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XSYNCEN_S7 = 0x7000000;
        constexpr   int XSYNCEN_S7_OFFSET = 24;
        constexpr   int XSYNCEN_S7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XSYNCEN_S6_WE = 0x800000;
        constexpr   int XSYNCEN_S6_WE_OFFSET = 23;
        constexpr   int XSYNCEN_S6_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XSYNCEN_S6 = 0x700000;
        constexpr   int XSYNCEN_S6_OFFSET = 20;
        constexpr   int XSYNCEN_S6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XSYNCEN_S5_WE = 0x80000;
        constexpr   int XSYNCEN_S5_WE_OFFSET = 19;
        constexpr   int XSYNCEN_S5_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XSYNCEN_S5 = 0x70000;
        constexpr   int XSYNCEN_S5_OFFSET = 16;
        constexpr   int XSYNCEN_S5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XSYNCEN_S4_WE = 0x8000;
        constexpr   int XSYNCEN_S4_WE_OFFSET = 15;
        constexpr   int XSYNCEN_S4_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XSYNCEN_S4 = 0x7000;
        constexpr   int XSYNCEN_S4_OFFSET = 12;
        constexpr   int XSYNCEN_S4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XSYNCEN_S3_WE = 0x800;
        constexpr   int XSYNCEN_S3_WE_OFFSET = 11;
        constexpr   int XSYNCEN_S3_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XSYNCEN_S3 = 0x700;
        constexpr   int XSYNCEN_S3_OFFSET = 8;
        constexpr   int XSYNCEN_S3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XSYNCEN_S2_WE = 0x80;
        constexpr   int XSYNCEN_S2_WE_OFFSET = 7;
        constexpr   int XSYNCEN_S2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XSYNCEN_S2 = 0x70;
        constexpr   int XSYNCEN_S2_OFFSET = 4;
        constexpr   int XSYNCEN_S2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XSYNCEN_S1_WE = 0x8;
        constexpr   int XSYNCEN_S1_WE_OFFSET = 3;
        constexpr   int XSYNCEN_S1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XSYNCEN_S1 = 0x7;
        constexpr   int XSYNCEN_S1_OFFSET = 0;
        constexpr   int XSYNCEN_S1_RESET = 0x0;
        // Definitions for CPI_Seg1_Page1::XCAGE
        constexpr  XDB::REG_ADDR_TYPE XCAGE = 0x134;
        constexpr   XDB::REG_MASK_TYPE XCAGE_CAGE_WE = 0x400;
        constexpr   int XCAGE_CAGE_WE_OFFSET = 10;
        constexpr   int XCAGE_CAGE_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XCAGE_CAGE = 0x300;
        constexpr   int XCAGE_CAGE_OFFSET = 8;
        constexpr   int XCAGE_CAGE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XCAGE_SLOT_WE = 0x20;
        constexpr   int XCAGE_SLOT_WE_OFFSET = 5;
        constexpr   int XCAGE_SLOT_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE XCAGE_SLOT = 0x1f;
        constexpr   int XCAGE_SLOT_OFFSET = 0;
        constexpr   int XCAGE_SLOT_RESET = 0x2;
        // Definitions for CPI_Seg1_Page1::FXEVDLY
        constexpr  XDB::REG_ADDR_TYPE FXEVDLY = 0x140;
        constexpr   XDB::REG_MASK_TYPE FXEVDLY_PTR_WE = 0x100000;
        constexpr   int FXEVDLY_PTR_WE_OFFSET = 20;
        constexpr   XDB::REG_MASK_TYPE FXEVDLY_PTR = 0xc0000;
        constexpr   int FXEVDLY_PTR_OFFSET = 18;
        constexpr   int FXEVDLY_PTR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FXEVDLY_DLY_WE = 0x20000;
        constexpr   int FXEVDLY_DLY_WE_OFFSET = 17;
        constexpr   XDB::REG_MASK_TYPE FXEVDLY_EN = 0x10000;
        constexpr   int FXEVDLY_EN_OFFSET = 16;
        constexpr   int FXEVDLY_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FXEVDLY_OPC = 0xf000;
        constexpr   int FXEVDLY_OPC_OFFSET = 12;
        constexpr   int FXEVDLY_OPC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FXEVDLY_DLY = 0xfff;
        constexpr   int FXEVDLY_DLY_OFFSET = 0;
        constexpr   int FXEVDLY_DLY_RESET = 0x0;
        // End Module CPI_Seg1_Page1
#ifdef INSTALL_REGTABLE
        void installRegTable(XDB::RegisterTable *tbl) {
            XDB::RegisterTable &myRegs = tbl->addLevel("CPIX");
            // Module CPI_Seg1_Page0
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
            myRegs.add(new XDB::RegisterInfo("EVGEN", EVGEN, 0, 0xb1ffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(EVGEN_DONE_WE), static_cast<unsigned int>(EVGEN_DONE),
                           "WE", static_cast<unsigned int>(EVGEN_EV_WE), static_cast<unsigned int>(0xffff), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("EVMAP", EVMAP, 0, 0x1f1ff70f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(EVMAP_PTR_WE), static_cast<unsigned int>(0x18000000),
                           "WE", static_cast<unsigned int>(EVMAP_OPID_WE), static_cast<unsigned int>(0x0),
                           "WE", static_cast<unsigned int>(EVMAP_EV_WE), static_cast<unsigned int>(EVMAP_EV), static_cast<const char*>(0)));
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
            myRegs.add(new XDB::RegisterInfo("SBUS_CTL", SBUS_CTL, 0, 0x8000f4ff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(SBUS_CTL_RST), static_cast<unsigned int>(SBUS_CTL_RST),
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
            myRegs.add(new XDB::RegisterInfo("SPI_CSR", SPI_CSR, 0, 0x3cff7),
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
            // Module CPI_Seg1_Page1
            myRegs.add(new XDB::RegisterInfo("FXEVDLY", FXEVDLY, 0, 0x1fffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(FXEVDLY_PTR_WE), static_cast<unsigned int>(FXEVDLY_PTR),
                           "WE", static_cast<unsigned int>(FXEVDLY_DLY_WE), static_cast<unsigned int>(0x7fff), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("XBCNT", XBCNT, 0, 0x31ffffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(XBCNT_BURST_WE), static_cast<unsigned int>(XBCNT_BURST),
                           "WE", static_cast<unsigned int>(XBCNT_DAT_WE), static_cast<unsigned int>(XBCNT_DAT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("XCAGE", XCAGE, 0, 0x73f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(XCAGE_CAGE_WE), static_cast<unsigned int>(XCAGE_CAGE),
                           "WE", static_cast<unsigned int>(XCAGE_SLOT_WE), static_cast<unsigned int>(XCAGE_SLOT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("XCAL_CSR", XCAL_CSR, 0, 0x1f3ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(XCAL_CSR_ABUS_WE), static_cast<unsigned int>(XCAL_CSR_ABUS),
                           "WE", static_cast<unsigned int>(XCAL_CSR_G_WE), static_cast<unsigned int>(XCAL_CSR_G),
                           "WE", static_cast<unsigned int>(XCAL_CSR_LS_WE), static_cast<unsigned int>(XCAL_CSR_LS),
                           "WE", static_cast<unsigned int>(XCAL_CSR_HS_WE), static_cast<unsigned int>(XCAL_CSR_HS),
                           "WE", static_cast<unsigned int>(XCAL_CSR_LF_WE), static_cast<unsigned int>(XCAL_CSR_LF),
                           "WE", static_cast<unsigned int>(XCAL_CSR_HF_WE), static_cast<unsigned int>(XCAL_CSR_HF), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("XCAL_STAT", XCAL_STAT, 0, 0x7fff7fff));
            myRegs.add(new XDB::RegisterInfo("XCAL_TMR", XCAL_TMR, 0, 0xffffffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(XCAL_TMR_AVAL_WE), static_cast<unsigned int>(XCAL_TMR_AVAL),
                           "WE", static_cast<unsigned int>(XCAL_TMR_CVAL_WE), static_cast<unsigned int>(XCAL_TMR_CVAL), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("XCLK2DCSYNC", XCLK2DCSYNC, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("XCLKDCSYNC", XCLKDCSYNC, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("XCSR", XCSR, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("XMISC", XMISC, 0, 0x3cff70ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(XMISC_CKR_SB2_50REF_WE), static_cast<unsigned int>(XMISC_CKR_SB2_50REF),
                           "WE", static_cast<unsigned int>(XMISC_CKR_SB1_50REF_WE), static_cast<unsigned int>(XMISC_CKR_SB1_50REF),
                           "WE", static_cast<unsigned int>(XMISC_PROGB_WE), static_cast<unsigned int>(XMISC_PROGB),
                           "WE", static_cast<unsigned int>(XMISC_JTAGSEL_WE), static_cast<unsigned int>(XMISC_JTAGSEL),
                           "WE", static_cast<unsigned int>(XMISC_JTAGEN_WE), static_cast<unsigned int>(XMISC_JTAGEN),
                           "WE", static_cast<unsigned int>(XMISC_ARST_WE), static_cast<unsigned int>(XMISC_ARST),
                           "RC", static_cast<unsigned int>(XMISC_RSTSBB), static_cast<unsigned int>(XMISC_RSTSBB),
                           "WE", static_cast<unsigned int>(XMISC_HVAUTHZD_OVR_WE), static_cast<unsigned int>(XMISC_HVAUTHZD_OVR),
                           "WE", static_cast<unsigned int>(XMISC_DUT_SITE_ON_OVR_WE), static_cast<unsigned int>(XMISC_DUT_SITE_ON_OVR),
                           "WE", static_cast<unsigned int>(XMISC_CLKON_WE), static_cast<unsigned int>(XMISC_CLKON), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("XSBB", XSBB, 0, 0xfff001ff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(XSBB_ERR_RSTA), static_cast<unsigned int>(XSBB_ERR_RSTA),
                           "RC", static_cast<unsigned int>(XSBB_ERR_RSTB), static_cast<unsigned int>(XSBB_ERR_RSTB),
                           "RC", static_cast<unsigned int>(XSBB_ERR_BCNTL), static_cast<unsigned int>(XSBB_ERR_BCNTL),
                           "RC", static_cast<unsigned int>(XSBB_ERR_BCNTH), static_cast<unsigned int>(XSBB_ERR_BCNTH),
                           "RC", static_cast<unsigned int>(XSBB_ERR_HCNTL), static_cast<unsigned int>(XSBB_ERR_HCNTL),
                           "RC", static_cast<unsigned int>(XSBB_ERR_HCNTH), static_cast<unsigned int>(XSBB_ERR_HCNTH),
                           "RC", static_cast<unsigned int>(XSBB_ERR_TMO_WT), static_cast<unsigned int>(XSBB_ERR_TMO_WT),
                           "RC", static_cast<unsigned int>(XSBB_ERR_TMO_RD), static_cast<unsigned int>(XSBB_ERR_TMO_RD),
                           "RC", static_cast<unsigned int>(XSBB_ERR_TMO_R2R), static_cast<unsigned int>(XSBB_ERR_TMO_R2R),
                           "RC", static_cast<unsigned int>(XSBB_ERR_ITR), static_cast<unsigned int>(XSBB_ERR_ITR),
                           "RC", static_cast<unsigned int>(XSBB_ERR_ROV), static_cast<unsigned int>(XSBB_ERR_ROV),
                           "RC", static_cast<unsigned int>(XSBB_ERR_STALL), static_cast<unsigned int>(XSBB_ERR_STALL),
                           "WE", static_cast<unsigned int>(XSBB_TMO_R2R_WE), static_cast<unsigned int>(XSBB_TMO_R2R),
                           "WE", static_cast<unsigned int>(XSBB_TMO_RDAT_WE), static_cast<unsigned int>(XSBB_TMO_RDAT),
                           "WE", static_cast<unsigned int>(XSBB_TMO_WAIT_WE), static_cast<unsigned int>(XSBB_TMO_WAIT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("XSLOW", XSLOW, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("XSYNCEN", XSYNCEN, 0, 0xffffffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(XSYNCEN_S8_WE), static_cast<unsigned int>(XSYNCEN_S8),
                           "WE", static_cast<unsigned int>(XSYNCEN_S7_WE), static_cast<unsigned int>(XSYNCEN_S7),
                           "WE", static_cast<unsigned int>(XSYNCEN_S6_WE), static_cast<unsigned int>(XSYNCEN_S6),
                           "WE", static_cast<unsigned int>(XSYNCEN_S5_WE), static_cast<unsigned int>(XSYNCEN_S5),
                           "WE", static_cast<unsigned int>(XSYNCEN_S4_WE), static_cast<unsigned int>(XSYNCEN_S4),
                           "WE", static_cast<unsigned int>(XSYNCEN_S3_WE), static_cast<unsigned int>(XSYNCEN_S3),
                           "WE", static_cast<unsigned int>(XSYNCEN_S2_WE), static_cast<unsigned int>(XSYNCEN_S2),
                           "WE", static_cast<unsigned int>(XSYNCEN_S1_WE), static_cast<unsigned int>(XSYNCEN_S1), static_cast<const char*>(0)));
        }
#endif // INSTALL_REGTABLE
      } // End CPIX

#ifdef INSTALL_REGTABLE
      void installRegTable(XDB::RegisterTable *tbl) {

        CPIX::installRegTable(tbl);

      }
#endif // INSTALL_REGTABLE
    } // namespace SEG1
    namespace SPIBUS {
      namespace SMTX { 
     // Begin Module MTX
        // Definitions for MTX::RLY
        constexpr  XDB::REG_ADDR_TYPE RLY = 0x20;
        XDB__REG_STRING_TYPE  RLY_RESOURCES = "0-63";
        constexpr   XDB::REG_MASK_TYPE RLY_DATA_WE = 0xff00;
        constexpr   int RLY_DATA_WE_OFFSET = 8;
        constexpr   int RLY_DATA_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RLY_DATA = 0xff;
        constexpr   int RLY_DATA_OFFSET = 0;
        constexpr   int RLY_DATA_RESET = 0x0;
        // Definitions for MTX::WAIT
        constexpr  XDB::REG_ADDR_TYPE WAIT = 0x24;
        constexpr   XDB::REG_MASK_TYPE WAIT_NO_WAIT = 0x8000;
        constexpr   int WAIT_NO_WAIT_OFFSET = 15;
        constexpr   int WAIT_NO_WAIT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE WAIT_UNUSED = 0x6000;
        constexpr   int WAIT_UNUSED_OFFSET = 13;
        constexpr   int WAIT_UNUSED_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE WAIT_DLY = 0x1fff;
        constexpr   int WAIT_DLY_OFFSET = 0;
        constexpr   int WAIT_DLY_RESET = 0x0;
        // Definitions for MTX::DSEL_P
        constexpr  XDB::REG_ADDR_TYPE DSEL_P = 0x30;
        constexpr   XDB::REG_MASK_TYPE DSEL_P_ID_WE = 0x4000;
        constexpr   int DSEL_P_ID_WE_OFFSET = 14;
        constexpr   int DSEL_P_ID_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSEL_P_ID = 0x1ff;
        constexpr   int DSEL_P_ID_OFFSET = 0;
        constexpr   int DSEL_P_ID_RESET = 0x0;
        // Definitions for MTX::DSEL
        constexpr  XDB::REG_ADDR_TYPE DSEL = 0x34;
        constexpr   XDB::REG_MASK_TYPE DSEL_ON = 0x70;
        constexpr   int DSEL_ON_OFFSET = 4;
        constexpr   int DSEL_ON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSEL_UNUSED = 0x8;
        constexpr   int DSEL_UNUSED_OFFSET = 3;
        constexpr   int DSEL_UNUSED_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSEL_OFF = 0x7;
        constexpr   int DSEL_OFF_OFFSET = 0;
        constexpr   int DSEL_OFF_RESET = 0x0;
        // Definitions for MTX::DVAL_P
        constexpr  XDB::REG_ADDR_TYPE DVAL_P = 0x38;
        constexpr   XDB::REG_MASK_TYPE DVAL_P_FIFO_RESET_WE = 0x8000;
        constexpr   int DVAL_P_FIFO_RESET_WE_OFFSET = 15;
        constexpr   int DVAL_P_FIFO_RESET_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DVAL_P_FIFO_RESET = 0x4000;
        constexpr   int DVAL_P_FIFO_RESET_OFFSET = 14;
        constexpr   int DVAL_P_FIFO_RESET_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DVAL_P_PTR_WE = 0x8;
        constexpr   int DVAL_P_PTR_WE_OFFSET = 3;
        constexpr   int DVAL_P_PTR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DVAL_P_PTR = 0x7;
        constexpr   int DVAL_P_PTR_OFFSET = 0;
        constexpr   int DVAL_P_PTR_RESET = 0x0;
        // Definitions for MTX::DVAL
        constexpr  XDB::REG_ADDR_TYPE DVAL = 0x3c;
        constexpr   XDB::REG_MASK_TYPE DVAL_UNUSED = 0xe000;
        constexpr   int DVAL_UNUSED_OFFSET = 13;
        constexpr   int DVAL_UNUSED_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DVAL_DLY = 0x1fff;
        constexpr   int DVAL_DLY_OFFSET = 0;
        constexpr   int DVAL_DLY_RESET = 0x0;
      // End Module MTX
      // Begin Module SpiIP
        // Definitions for SpiIP::STATUS
        constexpr  XDB::REG_ADDR_TYPE STATUS = 0x0;
        constexpr   XDB::REG_MASK_TYPE STATUS_ERROR = 0x4000;
        constexpr   int STATUS_ERROR_OFFSET = 14;
        constexpr   int STATUS_ERROR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STATUS_BUSY = 0x2000;
        constexpr   int STATUS_BUSY_OFFSET = 13;
        constexpr   int STATUS_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STATUS_DELAY = 0x1000;
        constexpr   int STATUS_DELAY_OFFSET = 12;
        constexpr   int STATUS_DELAY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STATUS_F_ERR = 0x800;
        constexpr   int STATUS_F_ERR_OFFSET = 11;
        constexpr   int STATUS_F_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STATUS_F_OVF = 0x400;
        constexpr   int STATUS_F_OVF_OFFSET = 10;
        constexpr   int STATUS_F_OVF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STATUS_F_50 = 0x200;
        constexpr   int STATUS_F_50_OFFSET = 9;
        constexpr   int STATUS_F_50_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STATUS_F_25 = 0x100;
        constexpr   int STATUS_F_25_OFFSET = 8;
        constexpr   int STATUS_F_25_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STATUS_UNDEFINED = 0xff;
        constexpr   int STATUS_UNDEFINED_OFFSET = 0;
        constexpr   int STATUS_UNDEFINED_RESET = 0x0;
        // Definitions for SpiIP::FPGA_REV
        constexpr  XDB::REG_ADDR_TYPE FPGA_REV = 0x4;
        constexpr   XDB::REG_MASK_TYPE FPGA_REV_MAJOR = 0xf000;
        constexpr   int FPGA_REV_MAJOR_OFFSET = 12;
        constexpr   XDB::REG_MASK_TYPE FPGA_REV_MINOR = 0xf00;
        constexpr   int FPGA_REV_MINOR_OFFSET = 8;
        constexpr   XDB::REG_MASK_TYPE FPGA_REV_REV = 0xff;
        constexpr   int FPGA_REV_REV_OFFSET = 0;
        // Definitions for SpiIP::SPI_LFSR
        constexpr  XDB::REG_ADDR_TYPE SPI_LFSR = 0x8;
        constexpr   XDB::REG_MASK_TYPE SPI_LFSR_SEED = 0xffff;
        constexpr   int SPI_LFSR_SEED_OFFSET = 0;
        constexpr   int SPI_LFSR_SEED_RESET = 0x0;
        // Definitions for SpiIP::FPGA_DIAG
        constexpr  XDB::REG_ADDR_TYPE FPGA_DIAG = 0xc;
        constexpr   XDB::REG_MASK_TYPE FPGA_DIAG_B1 = 0xff00;
        constexpr   int FPGA_DIAG_B1_OFFSET = 8;
        constexpr   int FPGA_DIAG_B1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FPGA_DIAG_N1 = 0xf0;
        constexpr   int FPGA_DIAG_N1_OFFSET = 4;
        constexpr   int FPGA_DIAG_N1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FPGA_DIAG_N0 = 0xf;
        constexpr   int FPGA_DIAG_N0_OFFSET = 0;
        constexpr   int FPGA_DIAG_N0_RESET = 0x0;
        // Definitions for SpiIP::RSRC_MSK
        constexpr  XDB::REG_ADDR_TYPE RSRC_MSK = 0x10;
        constexpr   XDB::REG_MASK_TYPE RSRC_MSK_DATA = 0xffff;
        constexpr   int RSRC_MSK_DATA_OFFSET = 0;
        constexpr   int RSRC_MSK_DATA_RESET = 0x0;
        // Definitions for SpiIP::RSRC_MSK_P
        constexpr  XDB::REG_ADDR_TYPE RSRC_MSK_P = 0x14;
        constexpr   XDB::REG_MASK_TYPE RSRC_MSK_P_MAXR = 0xe000;
        constexpr   int RSRC_MSK_P_MAXR_OFFSET = 13;
        constexpr   int RSRC_MSK_P_MAXR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSRC_MSK_P_UNUSED = 0x1c00;
        constexpr   int RSRC_MSK_P_UNUSED_OFFSET = 10;
        constexpr   int RSRC_MSK_P_UNUSED_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSRC_MSK_P_SPI_LFSR_ERR = 0x200;
        constexpr   int RSRC_MSK_P_SPI_LFSR_ERR_OFFSET = 9;
        constexpr   int RSRC_MSK_P_SPI_LFSR_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSRC_MSK_P_CLR = 0x100;
        constexpr   int RSRC_MSK_P_CLR_OFFSET = 8;
        constexpr   int RSRC_MSK_P_CLR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSRC_MSK_P_ADR_WE = 0x80;
        constexpr   int RSRC_MSK_P_ADR_WE_OFFSET = 7;
        constexpr   int RSRC_MSK_P_ADR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSRC_MSK_P_ADR = 0x7f;
        constexpr   int RSRC_MSK_P_ADR_OFFSET = 0;
        constexpr   int RSRC_MSK_P_ADR_RESET = 0x0;
        // End Module SpiIP
#ifdef INSTALL_REGTABLE
        void installRegTable(XDB::RegisterTable *tbl) {
            XDB::RegisterTable &myRegs = tbl->addLevel("SMTX");
            // Module MTX
            myRegs.add(new XDB::RegisterInfo("DSEL", DSEL, 0, 0x77),
                       new XDB::MemHydrant(512,DSEL_P,DSEL_P_ID));
            myRegs.add(new XDB::RegisterInfo("DSEL_P", DSEL_P, 0, 0x41ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(DSEL_P_ID_WE), static_cast<unsigned int>(0x3fff), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DVAL", DVAL, 0, 0x0),
                       new XDB::MemHydrant(8,DVAL_P,DVAL_P_PTR));
            myRegs.add(new XDB::RegisterInfo("DVAL_P", DVAL_P, 0, 0xc007),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(DVAL_P_FIFO_RESET_WE), static_cast<unsigned int>(DVAL_P_FIFO_RESET),
                           "W", static_cast<unsigned int>(DVAL_P_FIFO_RESET), static_cast<unsigned int>(DVAL_P_FIFO_RESET), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("RLY", RLY, "0-63", 0xffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(RLY_DATA_WE), static_cast<unsigned int>(RLY_DATA), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("WAIT", WAIT, 0, 0x9fff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(WAIT_NO_WAIT), static_cast<unsigned int>(WAIT_NO_WAIT), static_cast<const char*>(0)));
            // Module SpiIP
            myRegs.add(new XDB::RegisterInfo("FPGA_DIAG", FPGA_DIAG, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("FPGA_REV", FPGA_REV, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("RSRC_MSK", RSRC_MSK, 0, 0xffff),
                       new XDB::MemHydrant(64,RSRC_MSK_P,RSRC_MSK_P_ADR));
            myRegs.add(new XDB::RegisterInfo("RSRC_MSK_P", RSRC_MSK_P, 0, 0x3ff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(RSRC_MSK_P_SPI_LFSR_ERR), static_cast<unsigned int>(RSRC_MSK_P_SPI_LFSR_ERR),
                           "W", static_cast<unsigned int>(RSRC_MSK_P_CLR), static_cast<unsigned int>(RSRC_MSK_P_CLR),
                           "WE", static_cast<unsigned int>(RSRC_MSK_P_ADR_WE), static_cast<unsigned int>(RSRC_MSK_P_ADR), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SPI_LFSR", SPI_LFSR, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("STATUS", STATUS, 0, 0xc00),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(STATUS_F_ERR), static_cast<unsigned int>(STATUS_F_ERR),
                           "RC", static_cast<unsigned int>(STATUS_F_OVF), static_cast<unsigned int>(STATUS_F_OVF), static_cast<const char*>(0)));
        }
#endif // INSTALL_REGTABLE
      } // End SMTX

#ifdef INSTALL_REGTABLE
      void installRegTable(XDB::RegisterTable *tbl) {

        SMTX::installRegTable(tbl);

      }
#endif // INSTALL_REGTABLE
    } // namespace SPIBUS
    namespace BIG {
      namespace DCTM { 
     // Begin Module CS_0
        // Definitions for CS_0_rev0::DCTM_BDID
        constexpr  XDB::REG_ADDR_TYPE DCTM_BDID = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_BDID_BOARD_MANUFACTURER = 0x4000;
        constexpr   int DCTM_BDID_BOARD_MANUFACTURER_OFFSET = 14;
        constexpr   int DCTM_BDID_BOARD_MANUFACTURER_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_BDID_BOARD_ID = 0x3fff;
        constexpr   int DCTM_BDID_BOARD_ID_OFFSET = 0;
        constexpr   int DCTM_BDID_BOARD_ID_RESET = 0x463;
        // Definitions for CS_0_rev0::DCTM_BDEEPROM
        constexpr  XDB::REG_ADDR_TYPE DCTM_BDEEPROM = 0x1;
        constexpr   XDB::REG_MASK_TYPE DCTM_BDEEPROM_FPGA_REVISION = 0xff00;
        constexpr   int DCTM_BDEEPROM_FPGA_REVISION_OFFSET = 8;
        constexpr   int DCTM_BDEEPROM_FPGA_REVISION_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_BDEEPROM_BRD_I2C_READ_DATA = 0x80;
        constexpr   int DCTM_BDEEPROM_BRD_I2C_READ_DATA_OFFSET = 7;
        constexpr   int DCTM_BDEEPROM_BRD_I2C_READ_DATA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_BDEEPROM_BRD_I2C_WRITE_ENABLE = 0x4;
        constexpr   int DCTM_BDEEPROM_BRD_I2C_WRITE_ENABLE_OFFSET = 2;
        constexpr   int DCTM_BDEEPROM_BRD_I2C_WRITE_ENABLE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_BDEEPROM_BRD_I2C_SCLK = 0x2;
        constexpr   int DCTM_BDEEPROM_BRD_I2C_SCLK_OFFSET = 1;
        constexpr   int DCTM_BDEEPROM_BRD_I2C_SCLK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_BDEEPROM_BRD_I2C_WRITE_DATA = 0x1;
        constexpr   int DCTM_BDEEPROM_BRD_I2C_WRITE_DATA_OFFSET = 0;
        constexpr   int DCTM_BDEEPROM_BRD_I2C_WRITE_DATA_RESET = 0x0;
        // Definitions for CS_0_rev0::DCTM_BD_BCNT_H
        constexpr  XDB::REG_ADDR_TYPE DCTM_BD_BCNT_H = 0x4;
        constexpr   XDB::REG_MASK_TYPE DCTM_BD_BCNT_H_CNTH = 0xffff;
        constexpr   int DCTM_BD_BCNT_H_CNTH_OFFSET = 0;
        constexpr   int DCTM_BD_BCNT_H_CNTH_RESET = 0x0;
        // Definitions for CS_0_rev0::DCTM_BD_BCNT_L
        constexpr  XDB::REG_ADDR_TYPE DCTM_BD_BCNT_L = 0x5;
        constexpr   XDB::REG_MASK_TYPE DCTM_BD_BCNT_L_CNTL = 0xffff;
        constexpr   int DCTM_BD_BCNT_L_CNTL_OFFSET = 0;
        constexpr   int DCTM_BD_BCNT_L_CNTL_RESET = 0x0;
        // Definitions for CS_0_rev0::DCTM_BRD_CSR
        constexpr  XDB::REG_ADDR_TYPE DCTM_BRD_CSR = 0x9;
        constexpr   XDB::REG_MASK_TYPE DCTM_BRD_CSR_BOARD_REV_INDICATOR = 0xc000;
        constexpr   int DCTM_BRD_CSR_BOARD_REV_INDICATOR_OFFSET = 14;
        constexpr   int DCTM_BRD_CSR_BOARD_REV_INDICATOR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_BRD_CSR_ACTM = 0x2000;
        constexpr   int DCTM_BRD_CSR_ACTM_OFFSET = 13;
        constexpr   int DCTM_BRD_CSR_ACTM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_BRD_CSR_INIT_DONE = 0x1000;
        constexpr   int DCTM_BRD_CSR_INIT_DONE_OFFSET = 12;
        constexpr   int DCTM_BRD_CSR_INIT_DONE_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE DCTM_BRD_CSR_LOCK10 = 0x200;
        constexpr   int DCTM_BRD_CSR_LOCK10_OFFSET = 9;
        constexpr   int DCTM_BRD_CSR_LOCK10_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE DCTM_BRD_CSR_LOCK33 = 0x100;
        constexpr   int DCTM_BRD_CSR_LOCK33_OFFSET = 8;
        constexpr   int DCTM_BRD_CSR_LOCK33_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE DCTM_BRD_CSR_BIT7 = 0x80;
        constexpr   int DCTM_BRD_CSR_BIT7_OFFSET = 7;
        constexpr   int DCTM_BRD_CSR_BIT7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_BRD_CSR_BIT6 = 0x40;
        constexpr   int DCTM_BRD_CSR_BIT6_OFFSET = 6;
        constexpr   int DCTM_BRD_CSR_BIT6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_BRD_CSR_BIT5 = 0x20;
        constexpr   int DCTM_BRD_CSR_BIT5_OFFSET = 5;
        constexpr   int DCTM_BRD_CSR_BIT5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_BRD_CSR_BIT4 = 0x10;
        constexpr   int DCTM_BRD_CSR_BIT4_OFFSET = 4;
        constexpr   int DCTM_BRD_CSR_BIT4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_BRD_CSR_RST_INTF = 0x2;
        constexpr   int DCTM_BRD_CSR_RST_INTF_OFFSET = 1;
        constexpr   int DCTM_BRD_CSR_RST_INTF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_BRD_CSR_RST_DC_FPGA = 0x1;
        constexpr   int DCTM_BRD_CSR_RST_DC_FPGA_OFFSET = 0;
        constexpr   int DCTM_BRD_CSR_RST_DC_FPGA_RESET = 0x0;
        // Definitions for CS_0_rev0::DCTM_SYNC_TRG_MODE
        constexpr  XDB::REG_ADDR_TYPE DCTM_SYNC_TRG_MODE = 0x10;
        constexpr   XDB::REG_MASK_TYPE DCTM_SYNC_TRG_MODE_WE14 = 0x8000;
        constexpr   int DCTM_SYNC_TRG_MODE_WE14_OFFSET = 15;
        constexpr   int DCTM_SYNC_TRG_MODE_WE14_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SYNC_TRG_MODE_BIT14 = 0x4000;
        constexpr   int DCTM_SYNC_TRG_MODE_BIT14_OFFSET = 14;
        constexpr   int DCTM_SYNC_TRG_MODE_BIT14_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SYNC_TRG_MODE_WE12 = 0x2000;
        constexpr   int DCTM_SYNC_TRG_MODE_WE12_OFFSET = 13;
        constexpr   int DCTM_SYNC_TRG_MODE_WE12_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SYNC_TRG_MODE_BIT12 = 0x1000;
        constexpr   int DCTM_SYNC_TRG_MODE_BIT12_OFFSET = 12;
        constexpr   int DCTM_SYNC_TRG_MODE_BIT12_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SYNC_TRG_MODE_WE10 = 0x800;
        constexpr   int DCTM_SYNC_TRG_MODE_WE10_OFFSET = 11;
        constexpr   int DCTM_SYNC_TRG_MODE_WE10_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SYNC_TRG_MODE_BIT10 = 0x400;
        constexpr   int DCTM_SYNC_TRG_MODE_BIT10_OFFSET = 10;
        constexpr   int DCTM_SYNC_TRG_MODE_BIT10_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SYNC_TRG_MODE_WE8 = 0x200;
        constexpr   int DCTM_SYNC_TRG_MODE_WE8_OFFSET = 9;
        constexpr   int DCTM_SYNC_TRG_MODE_WE8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SYNC_TRG_MODE_BIT8 = 0x100;
        constexpr   int DCTM_SYNC_TRG_MODE_BIT8_OFFSET = 8;
        constexpr   int DCTM_SYNC_TRG_MODE_BIT8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SYNC_TRG_MODE_WE6 = 0x80;
        constexpr   int DCTM_SYNC_TRG_MODE_WE6_OFFSET = 7;
        constexpr   int DCTM_SYNC_TRG_MODE_WE6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SYNC_TRG_MODE_BIT6 = 0x40;
        constexpr   int DCTM_SYNC_TRG_MODE_BIT6_OFFSET = 6;
        constexpr   int DCTM_SYNC_TRG_MODE_BIT6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SYNC_TRG_MODE_WE4 = 0x20;
        constexpr   int DCTM_SYNC_TRG_MODE_WE4_OFFSET = 5;
        constexpr   int DCTM_SYNC_TRG_MODE_WE4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SYNC_TRG_MODE_BIT4 = 0x10;
        constexpr   int DCTM_SYNC_TRG_MODE_BIT4_OFFSET = 4;
        constexpr   int DCTM_SYNC_TRG_MODE_BIT4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SYNC_TRG_MODE_WE2 = 0x8;
        constexpr   int DCTM_SYNC_TRG_MODE_WE2_OFFSET = 3;
        constexpr   int DCTM_SYNC_TRG_MODE_WE2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SYNC_TRG_MODE_BIT2 = 0x4;
        constexpr   int DCTM_SYNC_TRG_MODE_BIT2_OFFSET = 2;
        constexpr   int DCTM_SYNC_TRG_MODE_BIT2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SYNC_TRG_MODE_WE0 = 0x2;
        constexpr   int DCTM_SYNC_TRG_MODE_WE0_OFFSET = 1;
        constexpr   int DCTM_SYNC_TRG_MODE_WE0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SYNC_TRG_MODE_BIT0 = 0x1;
        constexpr   int DCTM_SYNC_TRG_MODE_BIT0_OFFSET = 0;
        constexpr   int DCTM_SYNC_TRG_MODE_BIT0_RESET = 0x0;
        // Definitions for CS_0_rev0::DCTM_SYNC_DRV
        constexpr  XDB::REG_ADDR_TYPE DCTM_SYNC_DRV = 0x11;
        constexpr   XDB::REG_MASK_TYPE DCTM_SYNC_DRV_WE14 = 0x8000;
        constexpr   int DCTM_SYNC_DRV_WE14_OFFSET = 15;
        constexpr   int DCTM_SYNC_DRV_WE14_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SYNC_DRV_BIT14 = 0x4000;
        constexpr   int DCTM_SYNC_DRV_BIT14_OFFSET = 14;
        constexpr   int DCTM_SYNC_DRV_BIT14_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SYNC_DRV_WE12 = 0x2000;
        constexpr   int DCTM_SYNC_DRV_WE12_OFFSET = 13;
        constexpr   int DCTM_SYNC_DRV_WE12_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SYNC_DRV_BIT12 = 0x1000;
        constexpr   int DCTM_SYNC_DRV_BIT12_OFFSET = 12;
        constexpr   int DCTM_SYNC_DRV_BIT12_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SYNC_DRV_WE10 = 0x800;
        constexpr   int DCTM_SYNC_DRV_WE10_OFFSET = 11;
        constexpr   int DCTM_SYNC_DRV_WE10_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SYNC_DRV_BIT10 = 0x400;
        constexpr   int DCTM_SYNC_DRV_BIT10_OFFSET = 10;
        constexpr   int DCTM_SYNC_DRV_BIT10_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SYNC_DRV_WE8 = 0x200;
        constexpr   int DCTM_SYNC_DRV_WE8_OFFSET = 9;
        constexpr   int DCTM_SYNC_DRV_WE8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SYNC_DRV_BIT8 = 0x100;
        constexpr   int DCTM_SYNC_DRV_BIT8_OFFSET = 8;
        constexpr   int DCTM_SYNC_DRV_BIT8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SYNC_DRV_WE6 = 0x80;
        constexpr   int DCTM_SYNC_DRV_WE6_OFFSET = 7;
        constexpr   int DCTM_SYNC_DRV_WE6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SYNC_DRV_BIT6 = 0x40;
        constexpr   int DCTM_SYNC_DRV_BIT6_OFFSET = 6;
        constexpr   int DCTM_SYNC_DRV_BIT6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SYNC_DRV_WE4 = 0x20;
        constexpr   int DCTM_SYNC_DRV_WE4_OFFSET = 5;
        constexpr   int DCTM_SYNC_DRV_WE4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SYNC_DRV_BIT4 = 0x10;
        constexpr   int DCTM_SYNC_DRV_BIT4_OFFSET = 4;
        constexpr   int DCTM_SYNC_DRV_BIT4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SYNC_DRV_WE2 = 0x8;
        constexpr   int DCTM_SYNC_DRV_WE2_OFFSET = 3;
        constexpr   int DCTM_SYNC_DRV_WE2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SYNC_DRV_BIT2 = 0x4;
        constexpr   int DCTM_SYNC_DRV_BIT2_OFFSET = 2;
        constexpr   int DCTM_SYNC_DRV_BIT2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SYNC_DRV_WE0 = 0x2;
        constexpr   int DCTM_SYNC_DRV_WE0_OFFSET = 1;
        constexpr   int DCTM_SYNC_DRV_WE0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SYNC_DRV_BIT0 = 0x1;
        constexpr   int DCTM_SYNC_DRV_BIT0_OFFSET = 0;
        constexpr   int DCTM_SYNC_DRV_BIT0_RESET = 0x0;
        // Definitions for CS_0_rev0::DCTM_SYNC_RCV
        constexpr  XDB::REG_ADDR_TYPE DCTM_SYNC_RCV = 0x12;
        constexpr   XDB::REG_MASK_TYPE DCTM_SYNC_RCV_WE14 = 0x8000;
        constexpr   int DCTM_SYNC_RCV_WE14_OFFSET = 15;
        constexpr   int DCTM_SYNC_RCV_WE14_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SYNC_RCV_BIT14 = 0x4000;
        constexpr   int DCTM_SYNC_RCV_BIT14_OFFSET = 14;
        constexpr   int DCTM_SYNC_RCV_BIT14_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SYNC_RCV_WE12 = 0x2000;
        constexpr   int DCTM_SYNC_RCV_WE12_OFFSET = 13;
        constexpr   int DCTM_SYNC_RCV_WE12_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SYNC_RCV_BIT12 = 0x1000;
        constexpr   int DCTM_SYNC_RCV_BIT12_OFFSET = 12;
        constexpr   int DCTM_SYNC_RCV_BIT12_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SYNC_RCV_WE10 = 0x800;
        constexpr   int DCTM_SYNC_RCV_WE10_OFFSET = 11;
        constexpr   int DCTM_SYNC_RCV_WE10_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SYNC_RCV_BIT10 = 0x400;
        constexpr   int DCTM_SYNC_RCV_BIT10_OFFSET = 10;
        constexpr   int DCTM_SYNC_RCV_BIT10_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SYNC_RCV_WE8 = 0x200;
        constexpr   int DCTM_SYNC_RCV_WE8_OFFSET = 9;
        constexpr   int DCTM_SYNC_RCV_WE8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SYNC_RCV_BIT8 = 0x100;
        constexpr   int DCTM_SYNC_RCV_BIT8_OFFSET = 8;
        constexpr   int DCTM_SYNC_RCV_BIT8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SYNC_RCV_WE6 = 0x80;
        constexpr   int DCTM_SYNC_RCV_WE6_OFFSET = 7;
        constexpr   int DCTM_SYNC_RCV_WE6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SYNC_RCV_BIT6 = 0x40;
        constexpr   int DCTM_SYNC_RCV_BIT6_OFFSET = 6;
        constexpr   int DCTM_SYNC_RCV_BIT6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SYNC_RCV_WE4 = 0x20;
        constexpr   int DCTM_SYNC_RCV_WE4_OFFSET = 5;
        constexpr   int DCTM_SYNC_RCV_WE4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SYNC_RCV_BIT4 = 0x10;
        constexpr   int DCTM_SYNC_RCV_BIT4_OFFSET = 4;
        constexpr   int DCTM_SYNC_RCV_BIT4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SYNC_RCV_WE2 = 0x8;
        constexpr   int DCTM_SYNC_RCV_WE2_OFFSET = 3;
        constexpr   int DCTM_SYNC_RCV_WE2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SYNC_RCV_BIT2 = 0x4;
        constexpr   int DCTM_SYNC_RCV_BIT2_OFFSET = 2;
        constexpr   int DCTM_SYNC_RCV_BIT2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SYNC_RCV_WE0 = 0x2;
        constexpr   int DCTM_SYNC_RCV_WE0_OFFSET = 1;
        constexpr   int DCTM_SYNC_RCV_WE0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SYNC_RCV_BIT0 = 0x1;
        constexpr   int DCTM_SYNC_RCV_BIT0_OFFSET = 0;
        constexpr   int DCTM_SYNC_RCV_BIT0_RESET = 0x0;
        // Definitions for CS_0_rev0::DCTM_SYNC_TEST
        constexpr  XDB::REG_ADDR_TYPE DCTM_SYNC_TEST = 0x13;
        constexpr   XDB::REG_MASK_TYPE DCTM_SYNC_TEST_TRG = 0xff00;
        constexpr   int DCTM_SYNC_TEST_TRG_OFFSET = 8;
        constexpr   int DCTM_SYNC_TEST_TRG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SYNC_TEST_CLK = 0xff;
        constexpr   int DCTM_SYNC_TEST_CLK_OFFSET = 0;
        constexpr   int DCTM_SYNC_TEST_CLK_RESET = 0x0;
        // Definitions for CS_0_rev0::DCTM_SYNC_READ
        constexpr  XDB::REG_ADDR_TYPE DCTM_SYNC_READ = 0x14;
        constexpr   XDB::REG_MASK_TYPE DCTM_SYNC_READ_RD_TRG = 0xff00;
        constexpr   int DCTM_SYNC_READ_RD_TRG_OFFSET = 8;
        constexpr   int DCTM_SYNC_READ_RD_TRG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SYNC_READ_RD_CLK = 0xff;
        constexpr   int DCTM_SYNC_READ_RD_CLK_OFFSET = 0;
        constexpr   int DCTM_SYNC_READ_RD_CLK_RESET = 0x0;
        // Definitions for CS_0_rev0::DCTM_AUDIO_SYNC_DRV
        constexpr  XDB::REG_ADDR_TYPE DCTM_AUDIO_SYNC_DRV = 0x15;
        constexpr   XDB::REG_MASK_TYPE DCTM_AUDIO_SYNC_DRV_WE1412 = 0x8000;
        constexpr   int DCTM_AUDIO_SYNC_DRV_WE1412_OFFSET = 15;
        constexpr   int DCTM_AUDIO_SYNC_DRV_WE1412_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_AUDIO_SYNC_DRV_B1412 = 0x7000;
        constexpr   int DCTM_AUDIO_SYNC_DRV_B1412_OFFSET = 12;
        constexpr   int DCTM_AUDIO_SYNC_DRV_B1412_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_AUDIO_SYNC_DRV_WE108 = 0x800;
        constexpr   int DCTM_AUDIO_SYNC_DRV_WE108_OFFSET = 11;
        constexpr   int DCTM_AUDIO_SYNC_DRV_WE108_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_AUDIO_SYNC_DRV_B108 = 0x700;
        constexpr   int DCTM_AUDIO_SYNC_DRV_B108_OFFSET = 8;
        constexpr   int DCTM_AUDIO_SYNC_DRV_B108_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_AUDIO_SYNC_DRV_WE64 = 0x80;
        constexpr   int DCTM_AUDIO_SYNC_DRV_WE64_OFFSET = 7;
        constexpr   int DCTM_AUDIO_SYNC_DRV_WE64_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_AUDIO_SYNC_DRV_B64 = 0x70;
        constexpr   int DCTM_AUDIO_SYNC_DRV_B64_OFFSET = 4;
        constexpr   int DCTM_AUDIO_SYNC_DRV_B64_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_AUDIO_SYNC_DRV_WE20 = 0x8;
        constexpr   int DCTM_AUDIO_SYNC_DRV_WE20_OFFSET = 3;
        constexpr   int DCTM_AUDIO_SYNC_DRV_WE20_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_AUDIO_SYNC_DRV_B20 = 0x7;
        constexpr   int DCTM_AUDIO_SYNC_DRV_B20_OFFSET = 0;
        constexpr   int DCTM_AUDIO_SYNC_DRV_B20_RESET = 0x0;
      // End Module CS_0
      // Begin Module CS_1
        // Definitions for CS_1_rev0::DCTM_CPU_START_ADDR_W1
        constexpr  XDB::REG_ADDR_TYPE DCTM_CPU_START_ADDR_W1 = 0x20;
        constexpr   XDB::REG_MASK_TYPE DCTM_CPU_START_ADDR_W1_MEM_STRT1 = 0xffff;
        constexpr   int DCTM_CPU_START_ADDR_W1_MEM_STRT1_OFFSET = 0;
        constexpr   int DCTM_CPU_START_ADDR_W1_MEM_STRT1_RESET = 0x0;
        // Definitions for CS_1_rev0::DCTM_CPU_START_ADDR_W0
        constexpr  XDB::REG_ADDR_TYPE DCTM_CPU_START_ADDR_W0 = 0x21;
        constexpr   XDB::REG_MASK_TYPE DCTM_CPU_START_ADDR_W0_MEM_STRT0 = 0xffff;
        constexpr   int DCTM_CPU_START_ADDR_W0_MEM_STRT0_OFFSET = 0;
        constexpr   int DCTM_CPU_START_ADDR_W0_MEM_STRT0_RESET = 0x0;
        // Definitions for CS_1_rev0::DCTM_CPU_CUR_ADDR_W1
        constexpr  XDB::REG_ADDR_TYPE DCTM_CPU_CUR_ADDR_W1 = 0x22;
        constexpr   XDB::REG_MASK_TYPE DCTM_CPU_CUR_ADDR_W1_MEM_CUR1 = 0xffff;
        constexpr   int DCTM_CPU_CUR_ADDR_W1_MEM_CUR1_OFFSET = 0;
        constexpr   int DCTM_CPU_CUR_ADDR_W1_MEM_CUR1_RESET = 0x0;
        // Definitions for CS_1_rev0::DCTM_CPU_CPU_ADDR_W0
        constexpr  XDB::REG_ADDR_TYPE DCTM_CPU_CPU_ADDR_W0 = 0x23;
        constexpr   XDB::REG_MASK_TYPE DCTM_CPU_CPU_ADDR_W0_MEM_CUR0 = 0xffff;
        constexpr   int DCTM_CPU_CPU_ADDR_W0_MEM_CUR0_OFFSET = 0;
        constexpr   int DCTM_CPU_CPU_ADDR_W0_MEM_CUR0_RESET = 0x0;
        // Definitions for CS_1_rev0::DCTM_MEM_DAT_W0
        constexpr  XDB::REG_ADDR_TYPE DCTM_MEM_DAT_W0 = 0x25;
        constexpr   XDB::REG_MASK_TYPE DCTM_MEM_DAT_W0_MEM_DATA = 0xffff;
        constexpr   int DCTM_MEM_DAT_W0_MEM_DATA_OFFSET = 0;
        constexpr   int DCTM_MEM_DAT_W0_MEM_DATA_RESET = 0x0;
        // Definitions for CS_1_rev0::DCTM_LCB_RD_CNT_W1
        constexpr  XDB::REG_ADDR_TYPE DCTM_LCB_RD_CNT_W1 = 0x26;
        constexpr   XDB::REG_MASK_TYPE DCTM_LCB_RD_CNT_W1_MEM_DADA_LCB1 = 0xffff;
        constexpr   int DCTM_LCB_RD_CNT_W1_MEM_DADA_LCB1_OFFSET = 0;
        constexpr   int DCTM_LCB_RD_CNT_W1_MEM_DADA_LCB1_RESET = 0x0;
        // Definitions for CS_1_rev0::DCTM_LCB_RD_CNT_W0
        constexpr  XDB::REG_ADDR_TYPE DCTM_LCB_RD_CNT_W0 = 0x27;
        constexpr   XDB::REG_MASK_TYPE DCTM_LCB_RD_CNT_W0_MEM_DADA_LCB0 = 0xffff;
        constexpr   int DCTM_LCB_RD_CNT_W0_MEM_DADA_LCB0_OFFSET = 0;
        constexpr   int DCTM_LCB_RD_CNT_W0_MEM_DADA_LCB0_RESET = 0x0;
        // Definitions for CS_1_rev0::DCTM_LCB_WR_CNT_W1
        constexpr  XDB::REG_ADDR_TYPE DCTM_LCB_WR_CNT_W1 = 0x28;
        constexpr   XDB::REG_MASK_TYPE DCTM_LCB_WR_CNT_W1_WR_REM1 = 0xffff;
        constexpr   int DCTM_LCB_WR_CNT_W1_WR_REM1_OFFSET = 0;
        constexpr   int DCTM_LCB_WR_CNT_W1_WR_REM1_RESET = 0x0;
        // Definitions for CS_1_rev0::DCTM_LCB_WR_CNT_W0
        constexpr  XDB::REG_ADDR_TYPE DCTM_LCB_WR_CNT_W0 = 0x29;
        constexpr   XDB::REG_MASK_TYPE DCTM_LCB_WR_CNT_W0_WR_REM0 = 0xffff;
        constexpr   int DCTM_LCB_WR_CNT_W0_WR_REM0_OFFSET = 0;
        constexpr   int DCTM_LCB_WR_CNT_W0_WR_REM0_RESET = 0x0;
        // Definitions for CS_1_rev0::DCTM_MEM_MISC
        constexpr  XDB::REG_ADDR_TYPE DCTM_MEM_MISC = 0x2a;
        constexpr   XDB::REG_MASK_TYPE DCTM_MEM_MISC_IDLE = 0xf000;
        constexpr   int DCTM_MEM_MISC_IDLE_OFFSET = 12;
        constexpr   int DCTM_MEM_MISC_IDLE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_MEM_MISC_WE4 = 0x20;
        constexpr   int DCTM_MEM_MISC_WE4_OFFSET = 5;
        constexpr   int DCTM_MEM_MISC_WE4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_MEM_MISC_LCB_MUX = 0x10;
        constexpr   int DCTM_MEM_MISC_LCB_MUX_OFFSET = 4;
        constexpr   int DCTM_MEM_MISC_LCB_MUX_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE DCTM_MEM_MISC_WR_MEM = 0x1;
        constexpr   int DCTM_MEM_MISC_WR_MEM_OFFSET = 0;
        constexpr   int DCTM_MEM_MISC_WR_MEM_RESET = 0x0;
        // Definitions for CS_1_rev0::DCTM_MEM_STATUS
        constexpr  XDB::REG_ADDR_TYPE DCTM_MEM_STATUS = 0x2b;
        constexpr   XDB::REG_MASK_TYPE DCTM_MEM_STATUS_RFIFO_OV_CPU = 0x20;
        constexpr   int DCTM_MEM_STATUS_RFIFO_OV_CPU_OFFSET = 5;
        constexpr   int DCTM_MEM_STATUS_RFIFO_OV_CPU_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_MEM_STATUS_WFIFO_OV_CPU = 0x10;
        constexpr   int DCTM_MEM_STATUS_WFIFO_OV_CPU_OFFSET = 4;
        constexpr   int DCTM_MEM_STATUS_WFIFO_OV_CPU_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_MEM_STATUS_CH4_FIFO_OV = 0x8;
        constexpr   int DCTM_MEM_STATUS_CH4_FIFO_OV_OFFSET = 3;
        constexpr   int DCTM_MEM_STATUS_CH4_FIFO_OV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_MEM_STATUS_CH3_FIFO_OV = 0x4;
        constexpr   int DCTM_MEM_STATUS_CH3_FIFO_OV_OFFSET = 2;
        constexpr   int DCTM_MEM_STATUS_CH3_FIFO_OV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_MEM_STATUS_CH2_FIFO_OV = 0x2;
        constexpr   int DCTM_MEM_STATUS_CH2_FIFO_OV_OFFSET = 1;
        constexpr   int DCTM_MEM_STATUS_CH2_FIFO_OV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_MEM_STATUS_CH1_FIFO_OV = 0x1;
        constexpr   int DCTM_MEM_STATUS_CH1_FIFO_OV_OFFSET = 0;
        constexpr   int DCTM_MEM_STATUS_CH1_FIFO_OV_RESET = 0x0;
        // Definitions for CS_1_rev0::DCTM_CHECKSUM_W1
        constexpr  XDB::REG_ADDR_TYPE DCTM_CHECKSUM_W1 = 0x2c;
        constexpr   XDB::REG_MASK_TYPE DCTM_CHECKSUM_W1_CH_SUM_DCTM_W1 = 0xffff;
        constexpr   int DCTM_CHECKSUM_W1_CH_SUM_DCTM_W1_OFFSET = 0;
        constexpr   int DCTM_CHECKSUM_W1_CH_SUM_DCTM_W1_RESET = 0x0;
        // Definitions for CS_1_rev0::DCTM_CHECKSUM_W0
        constexpr  XDB::REG_ADDR_TYPE DCTM_CHECKSUM_W0 = 0x2d;
        constexpr   XDB::REG_MASK_TYPE DCTM_CHECKSUM_W0_CH_SUM_DCTM_W0 = 0xffff;
        constexpr   int DCTM_CHECKSUM_W0_CH_SUM_DCTM_W0_OFFSET = 0;
        constexpr   int DCTM_CHECKSUM_W0_CH_SUM_DCTM_W0_RESET = 0x0;
        // Definitions for CS_1_rev0::DCTM_CH_START_ADDR_W1
        constexpr  XDB::REG_ADDR_TYPE DCTM_CH_START_ADDR_W1 = 0x30;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_START_ADDR_W1_STARTING_ADDRESS1 = 0xffff;
        constexpr   int DCTM_CH_START_ADDR_W1_STARTING_ADDRESS1_OFFSET = 0;
        constexpr   int DCTM_CH_START_ADDR_W1_STARTING_ADDRESS1_RESET = 0x0;
        // Definitions for CS_1_rev0::DCTM_CH_START_ADDR_W0
        constexpr  XDB::REG_ADDR_TYPE DCTM_CH_START_ADDR_W0 = 0x31;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_START_ADDR_W0_STARTING_ADDRESS0 = 0xffff;
        constexpr   int DCTM_CH_START_ADDR_W0_STARTING_ADDRESS0_OFFSET = 0;
        constexpr   int DCTM_CH_START_ADDR_W0_STARTING_ADDRESS0_RESET = 0x0;
        // Definitions for CS_1_rev0::DCTM_CH_CUR_ADDR_W1
        constexpr  XDB::REG_ADDR_TYPE DCTM_CH_CUR_ADDR_W1 = 0x32;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_CUR_ADDR_W1_CURRENT_ADDRESS1 = 0xffff;
        constexpr   int DCTM_CH_CUR_ADDR_W1_CURRENT_ADDRESS1_OFFSET = 0;
        constexpr   int DCTM_CH_CUR_ADDR_W1_CURRENT_ADDRESS1_RESET = 0x0;
        // Definitions for CS_1_rev0::DCTM_CH_CUR_ADDR_W0
        constexpr  XDB::REG_ADDR_TYPE DCTM_CH_CUR_ADDR_W0 = 0x33;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_CUR_ADDR_W0_CURRENT_ADDRESS0 = 0xffff;
        constexpr   int DCTM_CH_CUR_ADDR_W0_CURRENT_ADDRESS0_OFFSET = 0;
        constexpr   int DCTM_CH_CUR_ADDR_W0_CURRENT_ADDRESS0_RESET = 0x0;
        // Definitions for CS_1_rev0::DCTM_BRD_TEST
        constexpr  XDB::REG_ADDR_TYPE DCTM_BRD_TEST = 0x3f;
        constexpr   XDB::REG_MASK_TYPE DCTM_BRD_TEST_BTEST = 0xffff;
        constexpr   int DCTM_BRD_TEST_BTEST_OFFSET = 0;
        constexpr   int DCTM_BRD_TEST_BTEST_RESET = 0x0;
      // End Module CS_1
      // Begin Module CS_2
        // Definitions for CS_2_rev0::DCTM_CHAN_SEL
        constexpr  XDB::REG_ADDR_TYPE DCTM_CHAN_SEL = 0x40;
        constexpr   XDB::REG_MASK_TYPE DCTM_CHAN_SEL_WE = 0x4;
        constexpr   int DCTM_CHAN_SEL_WE_OFFSET = 2;
        constexpr   int DCTM_CHAN_SEL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CHAN_SEL_CHANNEL_INDEX = 0x3;
        constexpr   int DCTM_CHAN_SEL_CHANNEL_INDEX_OFFSET = 0;
        constexpr   int DCTM_CHAN_SEL_CHANNEL_INDEX_RESET = 0x0;
        // Definitions for CS_2_rev0::DCTM_MISC_REG
        constexpr  XDB::REG_ADDR_TYPE DCTM_MISC_REG = 0x41;
        constexpr   XDB::REG_MASK_TYPE DCTM_MISC_REG_WE_BF1 = 0x8000;
        constexpr   int DCTM_MISC_REG_WE_BF1_OFFSET = 15;
        constexpr   int DCTM_MISC_REG_WE_BF1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_MISC_REG_BUGFIX1_ENABLE = 0x4000;
        constexpr   int DCTM_MISC_REG_BUGFIX1_ENABLE_OFFSET = 14;
        constexpr   int DCTM_MISC_REG_BUGFIX1_ENABLE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_MISC_REG_WE_BF2 = 0x2000;
        constexpr   int DCTM_MISC_REG_WE_BF2_OFFSET = 13;
        constexpr   int DCTM_MISC_REG_WE_BF2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_MISC_REG_BUGFIX2_ENABLE = 0x1000;
        constexpr   int DCTM_MISC_REG_BUGFIX2_ENABLE_OFFSET = 12;
        constexpr   int DCTM_MISC_REG_BUGFIX2_ENABLE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_MISC_REG_SBL_SR = 0x800;
        constexpr   int DCTM_MISC_REG_SBL_SR_OFFSET = 11;
        constexpr   int DCTM_MISC_REG_SBL_SR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_MISC_REG_BP_SR = 0x400;
        constexpr   int DCTM_MISC_REG_BP_SR_OFFSET = 10;
        constexpr   int DCTM_MISC_REG_BP_SR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_MISC_REG_SIO_SR = 0x200;
        constexpr   int DCTM_MISC_REG_SIO_SR_OFFSET = 9;
        constexpr   int DCTM_MISC_REG_SIO_SR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_MISC_REG_BP_SM_BUSY = 0x100;
        constexpr   int DCTM_MISC_REG_BP_SM_BUSY_OFFSET = 8;
        constexpr   int DCTM_MISC_REG_BP_SM_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_MISC_REG_SIO_SELFTEST = 0x80;
        constexpr   int DCTM_MISC_REG_SIO_SELFTEST_OFFSET = 7;
        constexpr   int DCTM_MISC_REG_SIO_SELFTEST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_MISC_REG_BP_SR_SELFTEST = 0x40;
        constexpr   int DCTM_MISC_REG_BP_SR_SELFTEST_OFFSET = 6;
        constexpr   int DCTM_MISC_REG_BP_SR_SELFTEST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_MISC_REG_WE_TC = 0x20;
        constexpr   int DCTM_MISC_REG_WE_TC_OFFSET = 5;
        constexpr   int DCTM_MISC_REG_WE_TC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_MISC_REG_TC = 0x10;
        constexpr   int DCTM_MISC_REG_TC_OFFSET = 4;
        constexpr   int DCTM_MISC_REG_TC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_MISC_REG_TC_SELFTEST = 0x8;
        constexpr   int DCTM_MISC_REG_TC_SELFTEST_OFFSET = 3;
        constexpr   int DCTM_MISC_REG_TC_SELFTEST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_MISC_REG_ACTM_IO_SR = 0x4;
        constexpr   int DCTM_MISC_REG_ACTM_IO_SR_OFFSET = 2;
        constexpr   int DCTM_MISC_REG_ACTM_IO_SR_RESET = 0x0;
        // Definitions for CS_2_rev0::DCTM_THMD_TEMP
        constexpr  XDB::REG_ADDR_TYPE DCTM_THMD_TEMP = 0x42;
        constexpr   XDB::REG_MASK_TYPE DCTM_THMD_TEMP_TM_DATA = 0xfff;
        constexpr   int DCTM_THMD_TEMP_TM_DATA_OFFSET = 0;
        constexpr   int DCTM_THMD_TEMP_TM_DATA_RESET = 0x0;
        // Definitions for CS_2_rev0::DCTM_VREF_DAC_DATA
        constexpr  XDB::REG_ADDR_TYPE DCTM_VREF_DAC_DATA = 0x43;
        constexpr   XDB::REG_MASK_TYPE DCTM_VREF_DAC_DATA_DAC_DATA = 0xffff;
        constexpr   int DCTM_VREF_DAC_DATA_DAC_DATA_OFFSET = 0;
        constexpr   int DCTM_VREF_DAC_DATA_DAC_DATA_RESET = 0x0;
        // Definitions for CS_2_rev0::DCTM_THMD_FREQ_ADDR
        constexpr  XDB::REG_ADDR_TYPE DCTM_THMD_FREQ_ADDR = 0x44;
        constexpr   XDB::REG_MASK_TYPE DCTM_THMD_FREQ_ADDR_WE_PERIOD = 0x8000;
        constexpr   int DCTM_THMD_FREQ_ADDR_WE_PERIOD_OFFSET = 15;
        constexpr   int DCTM_THMD_FREQ_ADDR_WE_PERIOD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_THMD_FREQ_ADDR_PERIOD = 0x6000;
        constexpr   int DCTM_THMD_FREQ_ADDR_PERIOD_OFFSET = 13;
        constexpr   int DCTM_THMD_FREQ_ADDR_PERIOD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_THMD_FREQ_ADDR_WE = 0x1000;
        constexpr   int DCTM_THMD_FREQ_ADDR_WE_OFFSET = 12;
        constexpr   int DCTM_THMD_FREQ_ADDR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_THMD_FREQ_ADDR_DUTY = 0x800;
        constexpr   int DCTM_THMD_FREQ_ADDR_DUTY_OFFSET = 11;
        constexpr   int DCTM_THMD_FREQ_ADDR_DUTY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_THMD_FREQ_ADDR_DO = 0x7ff;
        constexpr   int DCTM_THMD_FREQ_ADDR_DO_OFFSET = 0;
        constexpr   int DCTM_THMD_FREQ_ADDR_DO_RESET = 0x0;
        // Definitions for CS_2_rev0::DCTM_TP_CNTL_REG
        constexpr  XDB::REG_ADDR_TYPE DCTM_TP_CNTL_REG = 0x45;
        constexpr   XDB::REG_MASK_TYPE DCTM_TP_CNTL_REG_C3_DLYTP = 0x8000;
        constexpr   int DCTM_TP_CNTL_REG_C3_DLYTP_OFFSET = 15;
        constexpr   int DCTM_TP_CNTL_REG_C3_DLYTP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_TP_CNTL_REG_C3_ACQTP = 0x4000;
        constexpr   int DCTM_TP_CNTL_REG_C3_ACQTP_OFFSET = 14;
        constexpr   int DCTM_TP_CNTL_REG_C3_ACQTP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_TP_CNTL_REG_WE_TP1_MUX = 0x2000;
        constexpr   int DCTM_TP_CNTL_REG_WE_TP1_MUX_OFFSET = 13;
        constexpr   int DCTM_TP_CNTL_REG_WE_TP1_MUX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_TP_CNTL_REG_TP1_MUX = 0x1f00;
        constexpr   int DCTM_TP_CNTL_REG_TP1_MUX_OFFSET = 8;
        constexpr   int DCTM_TP_CNTL_REG_TP1_MUX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_TP_CNTL_REG_WE_TP2_MUX = 0x20;
        constexpr   int DCTM_TP_CNTL_REG_WE_TP2_MUX_OFFSET = 5;
        constexpr   int DCTM_TP_CNTL_REG_WE_TP2_MUX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_TP_CNTL_REG_TP2_MUX = 0x1f;
        constexpr   int DCTM_TP_CNTL_REG_TP2_MUX_OFFSET = 0;
        constexpr   int DCTM_TP_CNTL_REG_TP2_MUX_RESET = 0x0;
        // Definitions for CS_2_rev0::DCTM_VREF2_DAC_DATA
        constexpr  XDB::REG_ADDR_TYPE DCTM_VREF2_DAC_DATA = 0x46;
        constexpr   XDB::REG_MASK_TYPE DCTM_VREF2_DAC_DATA_TM_REF_SEL = 0xff;
        constexpr   int DCTM_VREF2_DAC_DATA_TM_REF_SEL_OFFSET = 0;
        constexpr   int DCTM_VREF2_DAC_DATA_TM_REF_SEL_RESET = 0x0;
        // Definitions for CS_2_rev0::DCTM_SG_BUSY
        constexpr  XDB::REG_ADDR_TYPE DCTM_SG_BUSY = 0x48;
        constexpr   XDB::REG_MASK_TYPE DCTM_SG_BUSY_WE14 = 0x8000;
        constexpr   int DCTM_SG_BUSY_WE14_OFFSET = 15;
        constexpr   int DCTM_SG_BUSY_WE14_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SG_BUSY_BIT14 = 0x4000;
        constexpr   int DCTM_SG_BUSY_BIT14_OFFSET = 14;
        constexpr   int DCTM_SG_BUSY_BIT14_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SG_BUSY_WE10 = 0x800;
        constexpr   int DCTM_SG_BUSY_WE10_OFFSET = 11;
        constexpr   int DCTM_SG_BUSY_WE10_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SG_BUSY_BIT10 = 0x400;
        constexpr   int DCTM_SG_BUSY_BIT10_OFFSET = 10;
        constexpr   int DCTM_SG_BUSY_BIT10_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SG_BUSY_WE6 = 0x80;
        constexpr   int DCTM_SG_BUSY_WE6_OFFSET = 7;
        constexpr   int DCTM_SG_BUSY_WE6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SG_BUSY_BIT6 = 0x40;
        constexpr   int DCTM_SG_BUSY_BIT6_OFFSET = 6;
        constexpr   int DCTM_SG_BUSY_BIT6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SG_BUSY_WE2 = 0x8;
        constexpr   int DCTM_SG_BUSY_WE2_OFFSET = 3;
        constexpr   int DCTM_SG_BUSY_WE2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SG_BUSY_BIT2 = 0x4;
        constexpr   int DCTM_SG_BUSY_BIT2_OFFSET = 2;
        constexpr   int DCTM_SG_BUSY_BIT2_RESET = 0x0;
        // Definitions for CS_2_rev0::DCTM_MEAS_CSR
        constexpr  XDB::REG_ADDR_TYPE DCTM_MEAS_CSR = 0x49;
        constexpr   XDB::REG_MASK_TYPE DCTM_MEAS_CSR_B1512 = 0xf000;
        constexpr   int DCTM_MEAS_CSR_B1512_OFFSET = 12;
        constexpr   int DCTM_MEAS_CSR_B1512_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_MEAS_CSR_B118 = 0xf00;
        constexpr   int DCTM_MEAS_CSR_B118_OFFSET = 8;
        constexpr   int DCTM_MEAS_CSR_B118_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_MEAS_CSR_B74 = 0xf0;
        constexpr   int DCTM_MEAS_CSR_B74_OFFSET = 4;
        constexpr   int DCTM_MEAS_CSR_B74_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_MEAS_CSR_STAT = 0xf;
        constexpr   int DCTM_MEAS_CSR_STAT_OFFSET = 0;
        constexpr   int DCTM_MEAS_CSR_STAT_RESET = 0x0;
        // Definitions for CS_2_rev0::DCTM_THMD_ACCUM_W1
        constexpr  XDB::REG_ADDR_TYPE DCTM_THMD_ACCUM_W1 = 0x4a;
        constexpr   XDB::REG_MASK_TYPE DCTM_THMD_ACCUM_W1_WE_DIVBY = 0x8000;
        constexpr   int DCTM_THMD_ACCUM_W1_WE_DIVBY_OFFSET = 15;
        constexpr   int DCTM_THMD_ACCUM_W1_WE_DIVBY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_THMD_ACCUM_W1_DIVBY = 0x1f00;
        constexpr   int DCTM_THMD_ACCUM_W1_DIVBY_OFFSET = 8;
        constexpr   int DCTM_THMD_ACCUM_W1_DIVBY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_THMD_ACCUM_W1_WE1916 = 0x80;
        constexpr   int DCTM_THMD_ACCUM_W1_WE1916_OFFSET = 7;
        constexpr   int DCTM_THMD_ACCUM_W1_WE1916_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_THMD_ACCUM_W1_NUM_H = 0xf;
        constexpr   int DCTM_THMD_ACCUM_W1_NUM_H_OFFSET = 0;
        constexpr   int DCTM_THMD_ACCUM_W1_NUM_H_RESET = 0x0;
        // Definitions for CS_2_rev0::DCTM_THMD_ACCUM_W0
        constexpr  XDB::REG_ADDR_TYPE DCTM_THMD_ACCUM_W0 = 0x4b;
        constexpr   XDB::REG_MASK_TYPE DCTM_THMD_ACCUM_W0_NUM_L = 0xffff;
        constexpr   int DCTM_THMD_ACCUM_W0_NUM_L_OFFSET = 0;
        constexpr   int DCTM_THMD_ACCUM_W0_NUM_L_RESET = 0x0;
        // Definitions for CS_2_rev0::DCTM_THMD_SETPOINT
        constexpr  XDB::REG_ADDR_TYPE DCTM_THMD_SETPOINT = 0x4c;
        constexpr   XDB::REG_MASK_TYPE DCTM_THMD_SETPOINT_WE_HIGHGAIN = 0x8000;
        constexpr   int DCTM_THMD_SETPOINT_WE_HIGHGAIN_OFFSET = 15;
        constexpr   int DCTM_THMD_SETPOINT_WE_HIGHGAIN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_THMD_SETPOINT_HIGHGAIN1 = 0x4000;
        constexpr   int DCTM_THMD_SETPOINT_HIGHGAIN1_OFFSET = 14;
        constexpr   int DCTM_THMD_SETPOINT_HIGHGAIN1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_THMD_SETPOINT_HIGHGAIN2 = 0x2000;
        constexpr   int DCTM_THMD_SETPOINT_HIGHGAIN2_OFFSET = 13;
        constexpr   int DCTM_THMD_SETPOINT_HIGHGAIN2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_THMD_SETPOINT_WE_SETPOINT = 0x1000;
        constexpr   int DCTM_THMD_SETPOINT_WE_SETPOINT_OFFSET = 12;
        constexpr   int DCTM_THMD_SETPOINT_WE_SETPOINT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_THMD_SETPOINT_SETPOINT = 0xfff;
        constexpr   int DCTM_THMD_SETPOINT_SETPOINT_OFFSET = 0;
        constexpr   int DCTM_THMD_SETPOINT_SETPOINT_RESET = 0x0;
        // Definitions for CS_2_rev0::DCTM_THMD_CLAMP
        constexpr  XDB::REG_ADDR_TYPE DCTM_THMD_CLAMP = 0x4d;
        constexpr   XDB::REG_MASK_TYPE DCTM_THMD_CLAMP_WE_CL_DIVBY = 0x80;
        constexpr   int DCTM_THMD_CLAMP_WE_CL_DIVBY_OFFSET = 7;
        constexpr   int DCTM_THMD_CLAMP_WE_CL_DIVBY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_THMD_CLAMP_CL_DIVBY = 0x1f;
        constexpr   int DCTM_THMD_CLAMP_CL_DIVBY_OFFSET = 0;
        constexpr   int DCTM_THMD_CLAMP_CL_DIVBY_RESET = 0x0;
        // Definitions for CS_2_rev0::DCTM_THMD_BYPASS
        constexpr  XDB::REG_ADDR_TYPE DCTM_THMD_BYPASS = 0x4e;
        constexpr   XDB::REG_MASK_TYPE DCTM_THMD_BYPASS_WE12 = 0x8000;
        constexpr   int DCTM_THMD_BYPASS_WE12_OFFSET = 15;
        constexpr   int DCTM_THMD_BYPASS_WE12_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_THMD_BYPASS_B12 = 0x1000;
        constexpr   int DCTM_THMD_BYPASS_B12_OFFSET = 12;
        constexpr   int DCTM_THMD_BYPASS_B12_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_THMD_BYPASS_WE60 = 0x800;
        constexpr   int DCTM_THMD_BYPASS_WE60_OFFSET = 11;
        constexpr   int DCTM_THMD_BYPASS_WE60_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_THMD_BYPASS_BP_DELTA = 0x40;
        constexpr   int DCTM_THMD_BYPASS_BP_DELTA_OFFSET = 6;
        constexpr   int DCTM_THMD_BYPASS_BP_DELTA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_THMD_BYPASS_BP_ACC = 0x20;
        constexpr   int DCTM_THMD_BYPASS_BP_ACC_OFFSET = 5;
        constexpr   int DCTM_THMD_BYPASS_BP_ACC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_THMD_BYPASS_BP_DIV = 0x10;
        constexpr   int DCTM_THMD_BYPASS_BP_DIV_OFFSET = 4;
        constexpr   int DCTM_THMD_BYPASS_BP_DIV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_THMD_BYPASS_BP_FILT1 = 0x8;
        constexpr   int DCTM_THMD_BYPASS_BP_FILT1_OFFSET = 3;
        constexpr   int DCTM_THMD_BYPASS_BP_FILT1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_THMD_BYPASS_BP_FILT2 = 0x4;
        constexpr   int DCTM_THMD_BYPASS_BP_FILT2_OFFSET = 2;
        constexpr   int DCTM_THMD_BYPASS_BP_FILT2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_THMD_BYPASS_BP_CLAMP = 0x2;
        constexpr   int DCTM_THMD_BYPASS_BP_CLAMP_OFFSET = 1;
        constexpr   int DCTM_THMD_BYPASS_BP_CLAMP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_THMD_BYPASS_BP_SQROOT = 0x1;
        constexpr   int DCTM_THMD_BYPASS_BP_SQROOT_OFFSET = 0;
        constexpr   int DCTM_THMD_BYPASS_BP_SQROOT_RESET = 0x0;
        // Definitions for CS_2_rev0::DCTM_DC_DASP
        constexpr  XDB::REG_ADDR_TYPE DCTM_DC_DASP = 0x58;
        constexpr   XDB::REG_MASK_TYPE DCTM_DC_DASP_RD_ADSP = 0x1f00;
        constexpr   int DCTM_DC_DASP_RD_ADSP_OFFSET = 8;
        constexpr   int DCTM_DC_DASP_RD_ADSP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_DC_DASP_WR_ADSP = 0x1f;
        constexpr   int DCTM_DC_DASP_WR_ADSP_OFFSET = 0;
        constexpr   int DCTM_DC_DASP_WR_ADSP_RESET = 0x0;
        // Definitions for CS_2_rev0::DCTM_SCB_ADDR
        constexpr  XDB::REG_ADDR_TYPE DCTM_SCB_ADDR = 0x59;
        constexpr   XDB::REG_MASK_TYPE DCTM_SCB_ADDR_PREV_SCB_ADDR = 0xffff;
        constexpr   int DCTM_SCB_ADDR_PREV_SCB_ADDR_OFFSET = 0;
        constexpr   int DCTM_SCB_ADDR_PREV_SCB_ADDR_RESET = 0x0;
        // Definitions for CS_2_rev0::DCTM_TXD_COMM
        constexpr  XDB::REG_ADDR_TYPE DCTM_TXD_COMM = 0x5a;
        constexpr   XDB::REG_MASK_TYPE DCTM_TXD_COMM_CMD_AUDIO = 0xff00;
        constexpr   int DCTM_TXD_COMM_CMD_AUDIO_OFFSET = 8;
        constexpr   int DCTM_TXD_COMM_CMD_AUDIO_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_TXD_COMM_ADDR_L_AUDIO = 0xff;
        constexpr   int DCTM_TXD_COMM_ADDR_L_AUDIO_OFFSET = 0;
        constexpr   int DCTM_TXD_COMM_ADDR_L_AUDIO_RESET = 0x0;
        // Definitions for CS_2_rev0::DCTM_TXD_DATA
        constexpr  XDB::REG_ADDR_TYPE DCTM_TXD_DATA = 0x5b;
        constexpr   XDB::REG_MASK_TYPE DCTM_TXD_DATA_DATA = 0xffff;
        constexpr   int DCTM_TXD_DATA_DATA_OFFSET = 0;
        constexpr   int DCTM_TXD_DATA_DATA_RESET = 0x0;
        // Definitions for CS_2_rev0::DCTM_RXD_COMM
        constexpr  XDB::REG_ADDR_TYPE DCTM_RXD_COMM = 0x5c;
        constexpr   XDB::REG_MASK_TYPE DCTM_RXD_COMM_CMD = 0xff00;
        constexpr   int DCTM_RXD_COMM_CMD_OFFSET = 8;
        constexpr   int DCTM_RXD_COMM_CMD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_RXD_COMM_ADDR = 0xff;
        constexpr   int DCTM_RXD_COMM_ADDR_OFFSET = 0;
        constexpr   int DCTM_RXD_COMM_ADDR_RESET = 0x0;
        // Definitions for CS_2_rev0::DCTM_RXD_DATA
        constexpr  XDB::REG_ADDR_TYPE DCTM_RXD_DATA = 0x5d;
        constexpr   XDB::REG_MASK_TYPE DCTM_RXD_DATA_DATA = 0xffff;
        constexpr   int DCTM_RXD_DATA_DATA_OFFSET = 0;
        constexpr   int DCTM_RXD_DATA_DATA_RESET = 0x0;
        // Definitions for CS_2_rev0::DCTM_ANY_REG
        constexpr  XDB::REG_ADDR_TYPE DCTM_ANY_REG = 0x5e;
        constexpr   XDB::REG_MASK_TYPE DCTM_ANY_REG_DATA = 0xffff;
        constexpr   int DCTM_ANY_REG_DATA_OFFSET = 0;
        constexpr   int DCTM_ANY_REG_DATA_RESET = 0x0;
        // Definitions for CS_2_rev0::DCTM_TEST_REG
        constexpr  XDB::REG_ADDR_TYPE DCTM_TEST_REG = 0x5f;
        constexpr   XDB::REG_MASK_TYPE DCTM_TEST_REG_DATA = 0xffff;
        constexpr   int DCTM_TEST_REG_DATA_OFFSET = 0;
        constexpr   int DCTM_TEST_REG_DATA_RESET = 0x0;
      // End Module CS_2
      // Begin Module CS_3
        // Definitions for CS_3_rev0::DCTM_GLB_THMD_SR
        constexpr  XDB::REG_ADDR_TYPE DCTM_GLB_THMD_SR = 0x60;
        constexpr   XDB::REG_MASK_TYPE DCTM_GLB_THMD_SR_WE = 0x100;
        constexpr   int DCTM_GLB_THMD_SR_WE_OFFSET = 8;
        constexpr   int DCTM_GLB_THMD_SR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_GLB_THMD_SR_DATA = 0xff;
        constexpr   int DCTM_GLB_THMD_SR_DATA_OFFSET = 0;
        constexpr   int DCTM_GLB_THMD_SR_DATA_RESET = 0x0;
        // Definitions for CS_3_rev0::DCTM_GLB_THMD_SR_READ
        constexpr  XDB::REG_ADDR_TYPE DCTM_GLB_THMD_SR_READ = 0x61;
        constexpr   XDB::REG_MASK_TYPE DCTM_GLB_THMD_SR_READ_DATA = 0xff;
        constexpr   int DCTM_GLB_THMD_SR_READ_DATA_OFFSET = 0;
        constexpr   int DCTM_GLB_THMD_SR_READ_DATA_RESET = 0x0;
        // Definitions for CS_3_rev0::DCTM_SR_BKPL_CH_REG0
        constexpr  XDB::REG_ADDR_TYPE DCTM_SR_BKPL_CH_REG0 = 0x64;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_CH_REG0_WE10 = 0x800;
        constexpr   int DCTM_SR_BKPL_CH_REG0_WE10_OFFSET = 11;
        constexpr   int DCTM_SR_BKPL_CH_REG0_WE10_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_CH_REG0_BIT10 = 0x400;
        constexpr   int DCTM_SR_BKPL_CH_REG0_BIT10_OFFSET = 10;
        constexpr   int DCTM_SR_BKPL_CH_REG0_BIT10_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_CH_REG0_WE8 = 0x200;
        constexpr   int DCTM_SR_BKPL_CH_REG0_WE8_OFFSET = 9;
        constexpr   int DCTM_SR_BKPL_CH_REG0_WE8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_CH_REG0_BIT8 = 0x100;
        constexpr   int DCTM_SR_BKPL_CH_REG0_BIT8_OFFSET = 8;
        constexpr   int DCTM_SR_BKPL_CH_REG0_BIT8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_CH_REG0_WE6 = 0x80;
        constexpr   int DCTM_SR_BKPL_CH_REG0_WE6_OFFSET = 7;
        constexpr   int DCTM_SR_BKPL_CH_REG0_WE6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_CH_REG0_BIT6 = 0x40;
        constexpr   int DCTM_SR_BKPL_CH_REG0_BIT6_OFFSET = 6;
        constexpr   int DCTM_SR_BKPL_CH_REG0_BIT6_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_CH_REG0_WE4 = 0x20;
        constexpr   int DCTM_SR_BKPL_CH_REG0_WE4_OFFSET = 5;
        constexpr   int DCTM_SR_BKPL_CH_REG0_WE4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_CH_REG0_BIT4 = 0x10;
        constexpr   int DCTM_SR_BKPL_CH_REG0_BIT4_OFFSET = 4;
        constexpr   int DCTM_SR_BKPL_CH_REG0_BIT4_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_CH_REG0_WE2 = 0x8;
        constexpr   int DCTM_SR_BKPL_CH_REG0_WE2_OFFSET = 3;
        constexpr   int DCTM_SR_BKPL_CH_REG0_WE2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_CH_REG0_BIT2 = 0x4;
        constexpr   int DCTM_SR_BKPL_CH_REG0_BIT2_OFFSET = 2;
        constexpr   int DCTM_SR_BKPL_CH_REG0_BIT2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_CH_REG0_WE0 = 0x2;
        constexpr   int DCTM_SR_BKPL_CH_REG0_WE0_OFFSET = 1;
        constexpr   int DCTM_SR_BKPL_CH_REG0_WE0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_CH_REG0_BIT0 = 0x1;
        constexpr   int DCTM_SR_BKPL_CH_REG0_BIT0_OFFSET = 0;
        constexpr   int DCTM_SR_BKPL_CH_REG0_BIT0_RESET = 0x0;
        // Definitions for CS_3_rev0::DCTM_SR_BKPL_CH_REG1
        constexpr  XDB::REG_ADDR_TYPE DCTM_SR_BKPL_CH_REG1 = 0x65;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_CH_REG1_WE1413 = 0x8000;
        constexpr   int DCTM_SR_BKPL_CH_REG1_WE1413_OFFSET = 15;
        constexpr   int DCTM_SR_BKPL_CH_REG1_WE1413_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_CH_REG1_BIT14 = 0x4000;
        constexpr   int DCTM_SR_BKPL_CH_REG1_BIT14_OFFSET = 14;
        constexpr   int DCTM_SR_BKPL_CH_REG1_BIT14_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_CH_REG1_BIT13 = 0x2000;
        constexpr   int DCTM_SR_BKPL_CH_REG1_BIT13_OFFSET = 13;
        constexpr   int DCTM_SR_BKPL_CH_REG1_BIT13_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_CH_REG1_WE1110 = 0x1000;
        constexpr   int DCTM_SR_BKPL_CH_REG1_WE1110_OFFSET = 12;
        constexpr   int DCTM_SR_BKPL_CH_REG1_WE1110_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_CH_REG1_BIT11 = 0x800;
        constexpr   int DCTM_SR_BKPL_CH_REG1_BIT11_OFFSET = 11;
        constexpr   int DCTM_SR_BKPL_CH_REG1_BIT11_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_CH_REG1_BIT10 = 0x400;
        constexpr   int DCTM_SR_BKPL_CH_REG1_BIT10_OFFSET = 10;
        constexpr   int DCTM_SR_BKPL_CH_REG1_BIT10_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_CH_REG1_WE8 = 0x200;
        constexpr   int DCTM_SR_BKPL_CH_REG1_WE8_OFFSET = 9;
        constexpr   int DCTM_SR_BKPL_CH_REG1_WE8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_CH_REG1_BIT8 = 0x100;
        constexpr   int DCTM_SR_BKPL_CH_REG1_BIT8_OFFSET = 8;
        constexpr   int DCTM_SR_BKPL_CH_REG1_BIT8_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_CH_REG1_WE6 = 0x80;
        constexpr   int DCTM_SR_BKPL_CH_REG1_WE6_OFFSET = 7;
        constexpr   int DCTM_SR_BKPL_CH_REG1_WE6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_CH_REG1_BIT6 = 0x40;
        constexpr   int DCTM_SR_BKPL_CH_REG1_BIT6_OFFSET = 6;
        constexpr   int DCTM_SR_BKPL_CH_REG1_BIT6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_CH_REG1_WE4 = 0x20;
        constexpr   int DCTM_SR_BKPL_CH_REG1_WE4_OFFSET = 5;
        constexpr   int DCTM_SR_BKPL_CH_REG1_WE4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_CH_REG1_BIT4 = 0x10;
        constexpr   int DCTM_SR_BKPL_CH_REG1_BIT4_OFFSET = 4;
        constexpr   int DCTM_SR_BKPL_CH_REG1_BIT4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_CH_REG1_WE2 = 0x8;
        constexpr   int DCTM_SR_BKPL_CH_REG1_WE2_OFFSET = 3;
        constexpr   int DCTM_SR_BKPL_CH_REG1_WE2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_CH_REG1_BIT2 = 0x4;
        constexpr   int DCTM_SR_BKPL_CH_REG1_BIT2_OFFSET = 2;
        constexpr   int DCTM_SR_BKPL_CH_REG1_BIT2_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_CH_REG1_WE0 = 0x2;
        constexpr   int DCTM_SR_BKPL_CH_REG1_WE0_OFFSET = 1;
        constexpr   int DCTM_SR_BKPL_CH_REG1_WE0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_CH_REG1_BIT0 = 0x1;
        constexpr   int DCTM_SR_BKPL_CH_REG1_BIT0_OFFSET = 0;
        constexpr   int DCTM_SR_BKPL_CH_REG1_BIT0_RESET = 0x1;
        // Definitions for CS_3_rev0::DCTM_SR_BKPL_REG2
        constexpr  XDB::REG_ADDR_TYPE DCTM_SR_BKPL_REG2 = 0x66;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_REG2_WE14 = 0x8000;
        constexpr   int DCTM_SR_BKPL_REG2_WE14_OFFSET = 15;
        constexpr   int DCTM_SR_BKPL_REG2_WE14_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_REG2_BIT14 = 0x4000;
        constexpr   int DCTM_SR_BKPL_REG2_BIT14_OFFSET = 14;
        constexpr   int DCTM_SR_BKPL_REG2_BIT14_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_REG2_WE13 = 0x2000;
        constexpr   int DCTM_SR_BKPL_REG2_WE13_OFFSET = 13;
        constexpr   int DCTM_SR_BKPL_REG2_WE13_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_REG2_BIT12 = 0x1000;
        constexpr   int DCTM_SR_BKPL_REG2_BIT12_OFFSET = 12;
        constexpr   int DCTM_SR_BKPL_REG2_BIT12_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_REG2_WE10 = 0x800;
        constexpr   int DCTM_SR_BKPL_REG2_WE10_OFFSET = 11;
        constexpr   int DCTM_SR_BKPL_REG2_WE10_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_REG2_BIT10 = 0x400;
        constexpr   int DCTM_SR_BKPL_REG2_BIT10_OFFSET = 10;
        constexpr   int DCTM_SR_BKPL_REG2_BIT10_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_REG2_WE8 = 0x200;
        constexpr   int DCTM_SR_BKPL_REG2_WE8_OFFSET = 9;
        constexpr   int DCTM_SR_BKPL_REG2_WE8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_REG2_BIT8 = 0x100;
        constexpr   int DCTM_SR_BKPL_REG2_BIT8_OFFSET = 8;
        constexpr   int DCTM_SR_BKPL_REG2_BIT8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_REG2_WE6 = 0x80;
        constexpr   int DCTM_SR_BKPL_REG2_WE6_OFFSET = 7;
        constexpr   int DCTM_SR_BKPL_REG2_WE6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_REG2_BIT6 = 0x40;
        constexpr   int DCTM_SR_BKPL_REG2_BIT6_OFFSET = 6;
        constexpr   int DCTM_SR_BKPL_REG2_BIT6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_REG2_WE4 = 0x20;
        constexpr   int DCTM_SR_BKPL_REG2_WE4_OFFSET = 5;
        constexpr   int DCTM_SR_BKPL_REG2_WE4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_REG2_BIT4 = 0x10;
        constexpr   int DCTM_SR_BKPL_REG2_BIT4_OFFSET = 4;
        constexpr   int DCTM_SR_BKPL_REG2_BIT4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_REG2_WE2 = 0x8;
        constexpr   int DCTM_SR_BKPL_REG2_WE2_OFFSET = 3;
        constexpr   int DCTM_SR_BKPL_REG2_WE2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_REG2_BIT2 = 0x4;
        constexpr   int DCTM_SR_BKPL_REG2_BIT2_OFFSET = 2;
        constexpr   int DCTM_SR_BKPL_REG2_BIT2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_REG2_WE0 = 0x2;
        constexpr   int DCTM_SR_BKPL_REG2_WE0_OFFSET = 1;
        constexpr   int DCTM_SR_BKPL_REG2_WE0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_REG2_BIT0 = 0x1;
        constexpr   int DCTM_SR_BKPL_REG2_BIT0_OFFSET = 0;
        constexpr   int DCTM_SR_BKPL_REG2_BIT0_RESET = 0x0;
        // Definitions for CS_3_rev0::DCTM_SR_BKPL_REG3
        constexpr  XDB::REG_ADDR_TYPE DCTM_SR_BKPL_REG3 = 0x67;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_REG3_WE14 = 0x8000;
        constexpr   int DCTM_SR_BKPL_REG3_WE14_OFFSET = 15;
        constexpr   int DCTM_SR_BKPL_REG3_WE14_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_REG3_BIT14 = 0x4000;
        constexpr   int DCTM_SR_BKPL_REG3_BIT14_OFFSET = 14;
        constexpr   int DCTM_SR_BKPL_REG3_BIT14_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_REG3_WE12 = 0x2000;
        constexpr   int DCTM_SR_BKPL_REG3_WE12_OFFSET = 13;
        constexpr   int DCTM_SR_BKPL_REG3_WE12_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_REG3_BIT12 = 0x1000;
        constexpr   int DCTM_SR_BKPL_REG3_BIT12_OFFSET = 12;
        constexpr   int DCTM_SR_BKPL_REG3_BIT12_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_REG3_WE10 = 0x800;
        constexpr   int DCTM_SR_BKPL_REG3_WE10_OFFSET = 11;
        constexpr   int DCTM_SR_BKPL_REG3_WE10_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_REG3_BIT10 = 0x400;
        constexpr   int DCTM_SR_BKPL_REG3_BIT10_OFFSET = 10;
        constexpr   int DCTM_SR_BKPL_REG3_BIT10_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_REG3_WE8 = 0x200;
        constexpr   int DCTM_SR_BKPL_REG3_WE8_OFFSET = 9;
        constexpr   int DCTM_SR_BKPL_REG3_WE8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_REG3_BIT8 = 0x100;
        constexpr   int DCTM_SR_BKPL_REG3_BIT8_OFFSET = 8;
        constexpr   int DCTM_SR_BKPL_REG3_BIT8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_REG3_WE6 = 0x80;
        constexpr   int DCTM_SR_BKPL_REG3_WE6_OFFSET = 7;
        constexpr   int DCTM_SR_BKPL_REG3_WE6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_REG3_BIT6 = 0x40;
        constexpr   int DCTM_SR_BKPL_REG3_BIT6_OFFSET = 6;
        constexpr   int DCTM_SR_BKPL_REG3_BIT6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_REG3_WE4 = 0x20;
        constexpr   int DCTM_SR_BKPL_REG3_WE4_OFFSET = 5;
        constexpr   int DCTM_SR_BKPL_REG3_WE4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_REG3_BIT4 = 0x10;
        constexpr   int DCTM_SR_BKPL_REG3_BIT4_OFFSET = 4;
        constexpr   int DCTM_SR_BKPL_REG3_BIT4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_REG3_WE2 = 0x8;
        constexpr   int DCTM_SR_BKPL_REG3_WE2_OFFSET = 3;
        constexpr   int DCTM_SR_BKPL_REG3_WE2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_REG3_BIT2 = 0x4;
        constexpr   int DCTM_SR_BKPL_REG3_BIT2_OFFSET = 2;
        constexpr   int DCTM_SR_BKPL_REG3_BIT2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_REG3_WE0 = 0x2;
        constexpr   int DCTM_SR_BKPL_REG3_WE0_OFFSET = 1;
        constexpr   int DCTM_SR_BKPL_REG3_WE0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_REG3_BIT0 = 0x1;
        constexpr   int DCTM_SR_BKPL_REG3_BIT0_OFFSET = 0;
        constexpr   int DCTM_SR_BKPL_REG3_BIT0_RESET = 0x0;
        // Definitions for CS_3_rev0::DCTM_SR_CABL_CH_REG0
        constexpr  XDB::REG_ADDR_TYPE DCTM_SR_CABL_CH_REG0 = 0x69;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_CABL_CH_REG0_WE10 = 0x800;
        constexpr   int DCTM_SR_CABL_CH_REG0_WE10_OFFSET = 11;
        constexpr   int DCTM_SR_CABL_CH_REG0_WE10_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_CABL_CH_REG0_BIT10 = 0x400;
        constexpr   int DCTM_SR_CABL_CH_REG0_BIT10_OFFSET = 10;
        constexpr   int DCTM_SR_CABL_CH_REG0_BIT10_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_CABL_CH_REG0_WE8 = 0x200;
        constexpr   int DCTM_SR_CABL_CH_REG0_WE8_OFFSET = 9;
        constexpr   int DCTM_SR_CABL_CH_REG0_WE8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_CABL_CH_REG0_BIT8 = 0x100;
        constexpr   int DCTM_SR_CABL_CH_REG0_BIT8_OFFSET = 8;
        constexpr   int DCTM_SR_CABL_CH_REG0_BIT8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_CABL_CH_REG0_WE6 = 0x80;
        constexpr   int DCTM_SR_CABL_CH_REG0_WE6_OFFSET = 7;
        constexpr   int DCTM_SR_CABL_CH_REG0_WE6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_CABL_CH_REG0_BIT6 = 0x40;
        constexpr   int DCTM_SR_CABL_CH_REG0_BIT6_OFFSET = 6;
        constexpr   int DCTM_SR_CABL_CH_REG0_BIT6_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_CABL_CH_REG0_WE4 = 0x20;
        constexpr   int DCTM_SR_CABL_CH_REG0_WE4_OFFSET = 5;
        constexpr   int DCTM_SR_CABL_CH_REG0_WE4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_CABL_CH_REG0_BIT4 = 0x10;
        constexpr   int DCTM_SR_CABL_CH_REG0_BIT4_OFFSET = 4;
        constexpr   int DCTM_SR_CABL_CH_REG0_BIT4_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_CABL_CH_REG0_WE2 = 0x8;
        constexpr   int DCTM_SR_CABL_CH_REG0_WE2_OFFSET = 3;
        constexpr   int DCTM_SR_CABL_CH_REG0_WE2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_CABL_CH_REG0_BIT2 = 0x4;
        constexpr   int DCTM_SR_CABL_CH_REG0_BIT2_OFFSET = 2;
        constexpr   int DCTM_SR_CABL_CH_REG0_BIT2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_CABL_CH_REG0_WE0 = 0x2;
        constexpr   int DCTM_SR_CABL_CH_REG0_WE0_OFFSET = 1;
        constexpr   int DCTM_SR_CABL_CH_REG0_WE0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_CABL_CH_REG0_BIT0 = 0x1;
        constexpr   int DCTM_SR_CABL_CH_REG0_BIT0_OFFSET = 0;
        constexpr   int DCTM_SR_CABL_CH_REG0_BIT0_RESET = 0x0;
        // Definitions for CS_3_rev0::DCTM_SR_CABL_CH_REG1
        constexpr  XDB::REG_ADDR_TYPE DCTM_SR_CABL_CH_REG1 = 0x6a;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_CABL_CH_REG1_WE8 = 0x200;
        constexpr   int DCTM_SR_CABL_CH_REG1_WE8_OFFSET = 9;
        constexpr   int DCTM_SR_CABL_CH_REG1_WE8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_CABL_CH_REG1_BIT8 = 0x100;
        constexpr   int DCTM_SR_CABL_CH_REG1_BIT8_OFFSET = 8;
        constexpr   int DCTM_SR_CABL_CH_REG1_BIT8_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_CABL_CH_REG1_WE6 = 0x80;
        constexpr   int DCTM_SR_CABL_CH_REG1_WE6_OFFSET = 7;
        constexpr   int DCTM_SR_CABL_CH_REG1_WE6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_CABL_CH_REG1_BIT6 = 0x40;
        constexpr   int DCTM_SR_CABL_CH_REG1_BIT6_OFFSET = 6;
        constexpr   int DCTM_SR_CABL_CH_REG1_BIT6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_CABL_CH_REG1_WE4 = 0x20;
        constexpr   int DCTM_SR_CABL_CH_REG1_WE4_OFFSET = 5;
        constexpr   int DCTM_SR_CABL_CH_REG1_WE4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_CABL_CH_REG1_BIT4 = 0x10;
        constexpr   int DCTM_SR_CABL_CH_REG1_BIT4_OFFSET = 4;
        constexpr   int DCTM_SR_CABL_CH_REG1_BIT4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_CABL_CH_REG1_WE2 = 0x8;
        constexpr   int DCTM_SR_CABL_CH_REG1_WE2_OFFSET = 3;
        constexpr   int DCTM_SR_CABL_CH_REG1_WE2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_CABL_CH_REG1_BIT2 = 0x4;
        constexpr   int DCTM_SR_CABL_CH_REG1_BIT2_OFFSET = 2;
        constexpr   int DCTM_SR_CABL_CH_REG1_BIT2_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_CABL_CH_REG1_WE0 = 0x2;
        constexpr   int DCTM_SR_CABL_CH_REG1_WE0_OFFSET = 1;
        constexpr   int DCTM_SR_CABL_CH_REG1_WE0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_CABL_CH_REG1_BIT0 = 0x1;
        constexpr   int DCTM_SR_CABL_CH_REG1_BIT0_OFFSET = 0;
        constexpr   int DCTM_SR_CABL_CH_REG1_BIT0_RESET = 0x1;
        // Definitions for CS_3_rev0::DCTM_SR_CABL_CH_REG2
        constexpr  XDB::REG_ADDR_TYPE DCTM_SR_CABL_CH_REG2 = 0x6b;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_CABL_CH_REG2_WE14 = 0x8000;
        constexpr   int DCTM_SR_CABL_CH_REG2_WE14_OFFSET = 15;
        constexpr   int DCTM_SR_CABL_CH_REG2_WE14_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_CABL_CH_REG2_BIT14 = 0x4000;
        constexpr   int DCTM_SR_CABL_CH_REG2_BIT14_OFFSET = 14;
        constexpr   int DCTM_SR_CABL_CH_REG2_BIT14_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_CABL_CH_REG2_WE12 = 0x2000;
        constexpr   int DCTM_SR_CABL_CH_REG2_WE12_OFFSET = 13;
        constexpr   int DCTM_SR_CABL_CH_REG2_WE12_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_CABL_CH_REG2_BIT12 = 0x1000;
        constexpr   int DCTM_SR_CABL_CH_REG2_BIT12_OFFSET = 12;
        constexpr   int DCTM_SR_CABL_CH_REG2_BIT12_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_CABL_CH_REG2_WE8 = 0x200;
        constexpr   int DCTM_SR_CABL_CH_REG2_WE8_OFFSET = 9;
        constexpr   int DCTM_SR_CABL_CH_REG2_WE8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_CABL_CH_REG2_BIT8 = 0x100;
        constexpr   int DCTM_SR_CABL_CH_REG2_BIT8_OFFSET = 8;
        constexpr   int DCTM_SR_CABL_CH_REG2_BIT8_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_CABL_CH_REG2_WE6 = 0x80;
        constexpr   int DCTM_SR_CABL_CH_REG2_WE6_OFFSET = 7;
        constexpr   int DCTM_SR_CABL_CH_REG2_WE6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_CABL_CH_REG2_BIT6 = 0x40;
        constexpr   int DCTM_SR_CABL_CH_REG2_BIT6_OFFSET = 6;
        constexpr   int DCTM_SR_CABL_CH_REG2_BIT6_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_CABL_CH_REG2_WE4 = 0x20;
        constexpr   int DCTM_SR_CABL_CH_REG2_WE4_OFFSET = 5;
        constexpr   int DCTM_SR_CABL_CH_REG2_WE4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_CABL_CH_REG2_BIT4 = 0x10;
        constexpr   int DCTM_SR_CABL_CH_REG2_BIT4_OFFSET = 4;
        constexpr   int DCTM_SR_CABL_CH_REG2_BIT4_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_CABL_CH_REG2_WE2 = 0x8;
        constexpr   int DCTM_SR_CABL_CH_REG2_WE2_OFFSET = 3;
        constexpr   int DCTM_SR_CABL_CH_REG2_WE2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_CABL_CH_REG2_BIT2 = 0x4;
        constexpr   int DCTM_SR_CABL_CH_REG2_BIT2_OFFSET = 2;
        constexpr   int DCTM_SR_CABL_CH_REG2_BIT2_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_CABL_CH_REG2_WE0 = 0x2;
        constexpr   int DCTM_SR_CABL_CH_REG2_WE0_OFFSET = 1;
        constexpr   int DCTM_SR_CABL_CH_REG2_WE0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_CABL_CH_REG2_BIT0 = 0x1;
        constexpr   int DCTM_SR_CABL_CH_REG2_BIT0_OFFSET = 0;
        constexpr   int DCTM_SR_CABL_CH_REG2_BIT0_RESET = 0x1;
        // Definitions for CS_3_rev0::DCTM_SR_CABL_REG3
        constexpr  XDB::REG_ADDR_TYPE DCTM_SR_CABL_REG3 = 0x6c;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_CABL_REG3_WE8 = 0x200;
        constexpr   int DCTM_SR_CABL_REG3_WE8_OFFSET = 9;
        constexpr   int DCTM_SR_CABL_REG3_WE8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_CABL_REG3_BIT8 = 0x100;
        constexpr   int DCTM_SR_CABL_REG3_BIT8_OFFSET = 8;
        constexpr   int DCTM_SR_CABL_REG3_BIT8_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_CABL_REG3_WE6 = 0x80;
        constexpr   int DCTM_SR_CABL_REG3_WE6_OFFSET = 7;
        constexpr   int DCTM_SR_CABL_REG3_WE6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_CABL_REG3_BIT6 = 0x40;
        constexpr   int DCTM_SR_CABL_REG3_BIT6_OFFSET = 6;
        constexpr   int DCTM_SR_CABL_REG3_BIT6_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_CABL_REG3_WE4 = 0x20;
        constexpr   int DCTM_SR_CABL_REG3_WE4_OFFSET = 5;
        constexpr   int DCTM_SR_CABL_REG3_WE4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_CABL_REG3_BIT4 = 0x10;
        constexpr   int DCTM_SR_CABL_REG3_BIT4_OFFSET = 4;
        constexpr   int DCTM_SR_CABL_REG3_BIT4_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_CABL_REG3_WE2 = 0x8;
        constexpr   int DCTM_SR_CABL_REG3_WE2_OFFSET = 3;
        constexpr   int DCTM_SR_CABL_REG3_WE2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_CABL_REG3_BIT2 = 0x4;
        constexpr   int DCTM_SR_CABL_REG3_BIT2_OFFSET = 2;
        constexpr   int DCTM_SR_CABL_REG3_BIT2_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_CABL_REG3_WE0 = 0x2;
        constexpr   int DCTM_SR_CABL_REG3_WE0_OFFSET = 1;
        constexpr   int DCTM_SR_CABL_REG3_WE0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_CABL_REG3_BIT0 = 0x1;
        constexpr   int DCTM_SR_CABL_REG3_BIT0_OFFSET = 0;
        constexpr   int DCTM_SR_CABL_REG3_BIT0_RESET = 0x1;
        // Definitions for CS_3_rev0::DCTM_SR_IOCON_CH_REG0
        constexpr  XDB::REG_ADDR_TYPE DCTM_SR_IOCON_CH_REG0 = 0x6e;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_IOCON_CH_REG0_WE14 = 0x8000;
        constexpr   int DCTM_SR_IOCON_CH_REG0_WE14_OFFSET = 15;
        constexpr   int DCTM_SR_IOCON_CH_REG0_WE14_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_IOCON_CH_REG0_BIT14 = 0x4000;
        constexpr   int DCTM_SR_IOCON_CH_REG0_BIT14_OFFSET = 14;
        constexpr   int DCTM_SR_IOCON_CH_REG0_BIT14_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_IOCON_CH_REG0_WE12 = 0x2000;
        constexpr   int DCTM_SR_IOCON_CH_REG0_WE12_OFFSET = 13;
        constexpr   int DCTM_SR_IOCON_CH_REG0_WE12_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_IOCON_CH_REG0_BIT12 = 0x1000;
        constexpr   int DCTM_SR_IOCON_CH_REG0_BIT12_OFFSET = 12;
        constexpr   int DCTM_SR_IOCON_CH_REG0_BIT12_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_IOCON_CH_REG0_WE10 = 0x800;
        constexpr   int DCTM_SR_IOCON_CH_REG0_WE10_OFFSET = 11;
        constexpr   int DCTM_SR_IOCON_CH_REG0_WE10_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_IOCON_CH_REG0_BIT10 = 0x400;
        constexpr   int DCTM_SR_IOCON_CH_REG0_BIT10_OFFSET = 10;
        constexpr   int DCTM_SR_IOCON_CH_REG0_BIT10_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_IOCON_CH_REG0_WE8 = 0x200;
        constexpr   int DCTM_SR_IOCON_CH_REG0_WE8_OFFSET = 9;
        constexpr   int DCTM_SR_IOCON_CH_REG0_WE8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_IOCON_CH_REG0_BIT8 = 0x100;
        constexpr   int DCTM_SR_IOCON_CH_REG0_BIT8_OFFSET = 8;
        constexpr   int DCTM_SR_IOCON_CH_REG0_BIT8_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_IOCON_CH_REG0_WE6 = 0x80;
        constexpr   int DCTM_SR_IOCON_CH_REG0_WE6_OFFSET = 7;
        constexpr   int DCTM_SR_IOCON_CH_REG0_WE6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_IOCON_CH_REG0_BIT6 = 0x40;
        constexpr   int DCTM_SR_IOCON_CH_REG0_BIT6_OFFSET = 6;
        constexpr   int DCTM_SR_IOCON_CH_REG0_BIT6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_IOCON_CH_REG0_WE4 = 0x20;
        constexpr   int DCTM_SR_IOCON_CH_REG0_WE4_OFFSET = 5;
        constexpr   int DCTM_SR_IOCON_CH_REG0_WE4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_IOCON_CH_REG0_BIT4 = 0x10;
        constexpr   int DCTM_SR_IOCON_CH_REG0_BIT4_OFFSET = 4;
        constexpr   int DCTM_SR_IOCON_CH_REG0_BIT4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_IOCON_CH_REG0_WE2 = 0x8;
        constexpr   int DCTM_SR_IOCON_CH_REG0_WE2_OFFSET = 3;
        constexpr   int DCTM_SR_IOCON_CH_REG0_WE2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_IOCON_CH_REG0_BIT2 = 0x4;
        constexpr   int DCTM_SR_IOCON_CH_REG0_BIT2_OFFSET = 2;
        constexpr   int DCTM_SR_IOCON_CH_REG0_BIT2_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_IOCON_CH_REG0_WE0 = 0x2;
        constexpr   int DCTM_SR_IOCON_CH_REG0_WE0_OFFSET = 1;
        constexpr   int DCTM_SR_IOCON_CH_REG0_WE0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_IOCON_CH_REG0_BIT0 = 0x1;
        constexpr   int DCTM_SR_IOCON_CH_REG0_BIT0_OFFSET = 0;
        constexpr   int DCTM_SR_IOCON_CH_REG0_BIT0_RESET = 0x1;
        // Definitions for CS_3_rev0::DCTM_SR_BKPL_READ_0
        constexpr  XDB::REG_ADDR_TYPE DCTM_SR_BKPL_READ_0 = 0x70;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_READ_0_SR = 0xff00;
        constexpr   int DCTM_SR_BKPL_READ_0_SR_OFFSET = 8;
        constexpr   int DCTM_SR_BKPL_READ_0_SR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_READ_0_SR_UPD = 0xff;
        constexpr   int DCTM_SR_BKPL_READ_0_SR_UPD_OFFSET = 0;
        constexpr   int DCTM_SR_BKPL_READ_0_SR_UPD_RESET = 0x0;
        // Definitions for CS_3_rev0::DCTM_SR_BKPL_READ_1
        constexpr  XDB::REG_ADDR_TYPE DCTM_SR_BKPL_READ_1 = 0x71;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_READ_1_SR = 0xff00;
        constexpr   int DCTM_SR_BKPL_READ_1_SR_OFFSET = 8;
        constexpr   int DCTM_SR_BKPL_READ_1_SR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_READ_1_SR_UPD = 0xff;
        constexpr   int DCTM_SR_BKPL_READ_1_SR_UPD_OFFSET = 0;
        constexpr   int DCTM_SR_BKPL_READ_1_SR_UPD_RESET = 0x0;
        // Definitions for CS_3_rev0::DCTM_SR_BKPL_READ_2
        constexpr  XDB::REG_ADDR_TYPE DCTM_SR_BKPL_READ_2 = 0x72;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_READ_2_SR = 0xff00;
        constexpr   int DCTM_SR_BKPL_READ_2_SR_OFFSET = 8;
        constexpr   int DCTM_SR_BKPL_READ_2_SR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_READ_2_SR_UPD = 0xff;
        constexpr   int DCTM_SR_BKPL_READ_2_SR_UPD_OFFSET = 0;
        constexpr   int DCTM_SR_BKPL_READ_2_SR_UPD_RESET = 0x0;
        // Definitions for CS_3_rev0::DCTM_SR_BKPL_READ_3
        constexpr  XDB::REG_ADDR_TYPE DCTM_SR_BKPL_READ_3 = 0x73;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_READ_3_SR = 0xff00;
        constexpr   int DCTM_SR_BKPL_READ_3_SR_OFFSET = 8;
        constexpr   int DCTM_SR_BKPL_READ_3_SR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_READ_3_SR_UPD = 0xff;
        constexpr   int DCTM_SR_BKPL_READ_3_SR_UPD_OFFSET = 0;
        constexpr   int DCTM_SR_BKPL_READ_3_SR_UPD_RESET = 0x0;
        // Definitions for CS_3_rev0::DCTM_SR_CABL_READ_0
        constexpr  XDB::REG_ADDR_TYPE DCTM_SR_CABL_READ_0 = 0x76;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_CABL_READ_0_SR = 0xff00;
        constexpr   int DCTM_SR_CABL_READ_0_SR_OFFSET = 8;
        constexpr   int DCTM_SR_CABL_READ_0_SR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_CABL_READ_0_SR_UPD = 0xff;
        constexpr   int DCTM_SR_CABL_READ_0_SR_UPD_OFFSET = 0;
        constexpr   int DCTM_SR_CABL_READ_0_SR_UPD_RESET = 0x0;
        // Definitions for CS_3_rev0::DCTM_SR_CABL_READ_1
        constexpr  XDB::REG_ADDR_TYPE DCTM_SR_CABL_READ_1 = 0x77;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_CABL_READ_1_SR = 0xff00;
        constexpr   int DCTM_SR_CABL_READ_1_SR_OFFSET = 8;
        constexpr   int DCTM_SR_CABL_READ_1_SR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_CABL_READ_1_SR_UPD = 0xff;
        constexpr   int DCTM_SR_CABL_READ_1_SR_UPD_OFFSET = 0;
        constexpr   int DCTM_SR_CABL_READ_1_SR_UPD_RESET = 0x0;
        // Definitions for CS_3_rev0::DCTM_SR_CABL_READ_2
        constexpr  XDB::REG_ADDR_TYPE DCTM_SR_CABL_READ_2 = 0x78;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_CABL_READ_2_SR = 0xff00;
        constexpr   int DCTM_SR_CABL_READ_2_SR_OFFSET = 8;
        constexpr   int DCTM_SR_CABL_READ_2_SR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_CABL_READ_2_SR_UPD = 0xff;
        constexpr   int DCTM_SR_CABL_READ_2_SR_UPD_OFFSET = 0;
        constexpr   int DCTM_SR_CABL_READ_2_SR_UPD_RESET = 0x0;
        // Definitions for CS_3_rev0::DCTM_SR_CABL_READ_3
        constexpr  XDB::REG_ADDR_TYPE DCTM_SR_CABL_READ_3 = 0x79;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_CABL_READ_3_SR = 0xff00;
        constexpr   int DCTM_SR_CABL_READ_3_SR_OFFSET = 8;
        constexpr   int DCTM_SR_CABL_READ_3_SR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_CABL_READ_3_SR_UPD = 0xff;
        constexpr   int DCTM_SR_CABL_READ_3_SR_UPD_OFFSET = 0;
        constexpr   int DCTM_SR_CABL_READ_3_SR_UPD_RESET = 0x0;
        // Definitions for CS_3_rev0::DCTM_SR_CABL_READ_4
        constexpr  XDB::REG_ADDR_TYPE DCTM_SR_CABL_READ_4 = 0x7a;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_CABL_READ_4_SR = 0xff00;
        constexpr   int DCTM_SR_CABL_READ_4_SR_OFFSET = 8;
        constexpr   int DCTM_SR_CABL_READ_4_SR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_CABL_READ_4_SR_UPD = 0xff;
        constexpr   int DCTM_SR_CABL_READ_4_SR_UPD_OFFSET = 0;
        constexpr   int DCTM_SR_CABL_READ_4_SR_UPD_RESET = 0x0;
        // Definitions for CS_3_rev0::DCTM_SR_IOCON_READ_0
        constexpr  XDB::REG_ADDR_TYPE DCTM_SR_IOCON_READ_0 = 0x7c;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_IOCON_READ_0_SR = 0xff00;
        constexpr   int DCTM_SR_IOCON_READ_0_SR_OFFSET = 8;
        constexpr   int DCTM_SR_IOCON_READ_0_SR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_IOCON_READ_0_SR_UPD = 0xff;
        constexpr   int DCTM_SR_IOCON_READ_0_SR_UPD_OFFSET = 0;
        constexpr   int DCTM_SR_IOCON_READ_0_SR_UPD_RESET = 0x0;
        // Definitions for CS_3_rev0::DCTM_SR_IOCON_READ_1
        constexpr  XDB::REG_ADDR_TYPE DCTM_SR_IOCON_READ_1 = 0x7d;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_IOCON_READ_1_SR = 0xff00;
        constexpr   int DCTM_SR_IOCON_READ_1_SR_OFFSET = 8;
        constexpr   int DCTM_SR_IOCON_READ_1_SR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_IOCON_READ_1_SR_UPD = 0xff;
        constexpr   int DCTM_SR_IOCON_READ_1_SR_UPD_OFFSET = 0;
        constexpr   int DCTM_SR_IOCON_READ_1_SR_UPD_RESET = 0x0;
      // End Module CS_3
      // Begin Module CS_4
        // Definitions for CS_4_rev0::DCTM_CH_CSR
        constexpr  XDB::REG_ADDR_TYPE DCTM_CH_CSR = 0x80;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_CSR_SR_CH_SELF_TEST_FAIL = 0x8000;
        constexpr   int DCTM_CH_CSR_SR_CH_SELF_TEST_FAIL_OFFSET = 15;
        constexpr   int DCTM_CH_CSR_SR_CH_SELF_TEST_FAIL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_CSR_CH_SR_SM_BUSY = 0x4000;
        constexpr   int DCTM_CH_CSR_CH_SR_SM_BUSY_OFFSET = 14;
        constexpr   int DCTM_CH_CSR_CH_SR_SM_BUSY_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_CSR_HIGH_MEASURE_OVER_RANGE_FLAG = 0x2000;
        constexpr   int DCTM_CH_CSR_HIGH_MEASURE_OVER_RANGE_FLAG_OFFSET = 13;
        constexpr   int DCTM_CH_CSR_HIGH_MEASURE_OVER_RANGE_FLAG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_CSR_HIGH_MEASURE_UNDER_RANGE_FLAG = 0x1000;
        constexpr   int DCTM_CH_CSR_HIGH_MEASURE_UNDER_RANGE_FLAG_OFFSET = 12;
        constexpr   int DCTM_CH_CSR_HIGH_MEASURE_UNDER_RANGE_FLAG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_CSR_LOW_MEASURE_OVER_RANGE_FLAG = 0x800;
        constexpr   int DCTM_CH_CSR_LOW_MEASURE_OVER_RANGE_FLAG_OFFSET = 11;
        constexpr   int DCTM_CH_CSR_LOW_MEASURE_OVER_RANGE_FLAG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_CSR_LOW_MEASURE_UNDER_RANGE_FLAG = 0x400;
        constexpr   int DCTM_CH_CSR_LOW_MEASURE_UNDER_RANGE_FLAG_OFFSET = 10;
        constexpr   int DCTM_CH_CSR_LOW_MEASURE_UNDER_RANGE_FLAG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_CSR_BIT9 = 0x200;
        constexpr   int DCTM_CH_CSR_BIT9_OFFSET = 9;
        constexpr   int DCTM_CH_CSR_BIT9_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_CSR_BIT8 = 0x100;
        constexpr   int DCTM_CH_CSR_BIT8_OFFSET = 8;
        constexpr   int DCTM_CH_CSR_BIT8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_CSR_BIT7 = 0x80;
        constexpr   int DCTM_CH_CSR_BIT7_OFFSET = 7;
        constexpr   int DCTM_CH_CSR_BIT7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_CSR_MBB = 0x40;
        constexpr   int DCTM_CH_CSR_MBB_OFFSET = 6;
        constexpr   int DCTM_CH_CSR_MBB_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_CSR_WE4 = 0x20;
        constexpr   int DCTM_CH_CSR_WE4_OFFSET = 5;
        constexpr   int DCTM_CH_CSR_WE4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_CSR_BIT4 = 0x10;
        constexpr   int DCTM_CH_CSR_BIT4_OFFSET = 4;
        constexpr   int DCTM_CH_CSR_BIT4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_CSR_WE2 = 0x8;
        constexpr   int DCTM_CH_CSR_WE2_OFFSET = 3;
        constexpr   int DCTM_CH_CSR_WE2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_CSR_BIT2 = 0x4;
        constexpr   int DCTM_CH_CSR_BIT2_OFFSET = 2;
        constexpr   int DCTM_CH_CSR_BIT2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_CSR_WE0 = 0x2;
        constexpr   int DCTM_CH_CSR_WE0_OFFSET = 1;
        constexpr   int DCTM_CH_CSR_WE0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_CSR_BIT0 = 0x1;
        constexpr   int DCTM_CH_CSR_BIT0_OFFSET = 0;
        constexpr   int DCTM_CH_CSR_BIT0_RESET = 0x0;
        // Definitions for CS_4_rev0::DCTM_CH_TRK_HLD
        constexpr  XDB::REG_ADDR_TYPE DCTM_CH_TRK_HLD = 0x81;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_TRK_HLD_WE14 = 0x8000;
        constexpr   int DCTM_CH_TRK_HLD_WE14_OFFSET = 15;
        constexpr   int DCTM_CH_TRK_HLD_WE14_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_TRK_HLD_DISABLE = 0x4000;
        constexpr   int DCTM_CH_TRK_HLD_DISABLE_OFFSET = 14;
        constexpr   int DCTM_CH_TRK_HLD_DISABLE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_TRK_HLD_WE70 = 0x100;
        constexpr   int DCTM_CH_TRK_HLD_WE70_OFFSET = 8;
        constexpr   int DCTM_CH_TRK_HLD_WE70_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_TRK_HLD_TIME = 0xff;
        constexpr   int DCTM_CH_TRK_HLD_TIME_OFFSET = 0;
        constexpr   int DCTM_CH_TRK_HLD_TIME_RESET = 0x84;
        // Definitions for CS_4_rev0::DCTM_CH_SYNC_SEL
        constexpr  XDB::REG_ADDR_TYPE DCTM_CH_SYNC_SEL = 0x82;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_SYNC_SEL_WE20 = 0x8;
        constexpr   int DCTM_CH_SYNC_SEL_WE20_OFFSET = 3;
        constexpr   int DCTM_CH_SYNC_SEL_WE20_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_SYNC_SEL_SEL = 0x7;
        constexpr   int DCTM_CH_SYNC_SEL_SEL_OFFSET = 0;
        constexpr   int DCTM_CH_SYNC_SEL_SEL_RESET = 0x84;
        // Definitions for CS_4_rev0::DCTM_CH_ST_SG_FREQ_DIV_W1
        constexpr  XDB::REG_ADDR_TYPE DCTM_CH_ST_SG_FREQ_DIV_W1 = 0x88;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_ST_SG_FREQ_DIV_W1_ST = 0xffff;
        constexpr   int DCTM_CH_ST_SG_FREQ_DIV_W1_ST_OFFSET = 0;
        constexpr   int DCTM_CH_ST_SG_FREQ_DIV_W1_ST_RESET = 0x0;
        // Definitions for CS_4_rev0::DCTM_CH_ST_SG_FREQ_DIV
        constexpr  XDB::REG_ADDR_TYPE DCTM_CH_ST_SG_FREQ_DIV = 0x89;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_ST_SG_FREQ_DIV_ST = 0xffff;
        constexpr   int DCTM_CH_ST_SG_FREQ_DIV_ST_OFFSET = 0;
        constexpr   int DCTM_CH_ST_SG_FREQ_DIV_ST_RESET = 0x0;
        // Definitions for CS_4_rev0::DCTM_CH_ST_SG_STEP_NUM_W1
        constexpr  XDB::REG_ADDR_TYPE DCTM_CH_ST_SG_STEP_NUM_W1 = 0x8a;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_ST_SG_STEP_NUM_W1_ST = 0xffff;
        constexpr   int DCTM_CH_ST_SG_STEP_NUM_W1_ST_OFFSET = 0;
        constexpr   int DCTM_CH_ST_SG_STEP_NUM_W1_ST_RESET = 0x0;
        // Definitions for CS_4_rev0::DCTM_CH_ST_SG_STEP_NUM
        constexpr  XDB::REG_ADDR_TYPE DCTM_CH_ST_SG_STEP_NUM = 0x8b;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_ST_SG_STEP_NUM_ST = 0xffff;
        constexpr   int DCTM_CH_ST_SG_STEP_NUM_ST_OFFSET = 0;
        constexpr   int DCTM_CH_ST_SG_STEP_NUM_ST_RESET = 0x0;
        // Definitions for CS_4_rev0::DCTM_CH_ST_MEAS_FREQ_DIV_W1
        constexpr  XDB::REG_ADDR_TYPE DCTM_CH_ST_MEAS_FREQ_DIV_W1 = 0x8c;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_ST_MEAS_FREQ_DIV_W1_ST = 0xffff;
        constexpr   int DCTM_CH_ST_MEAS_FREQ_DIV_W1_ST_OFFSET = 0;
        constexpr   int DCTM_CH_ST_MEAS_FREQ_DIV_W1_ST_RESET = 0x0;
        // Definitions for CS_4_rev0::DCTM_CH_ST_MEAS_FREQ_DIV
        constexpr  XDB::REG_ADDR_TYPE DCTM_CH_ST_MEAS_FREQ_DIV = 0x8d;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_ST_MEAS_FREQ_DIV_ST = 0xffff;
        constexpr   int DCTM_CH_ST_MEAS_FREQ_DIV_ST_OFFSET = 0;
        constexpr   int DCTM_CH_ST_MEAS_FREQ_DIV_ST_RESET = 0x0;
        // Definitions for CS_4_rev0::DCTM_CH_ST_MEAS_STEP_NUM_W1
        constexpr  XDB::REG_ADDR_TYPE DCTM_CH_ST_MEAS_STEP_NUM_W1 = 0x8e;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_ST_MEAS_STEP_NUM_W1_ST = 0xffff;
        constexpr   int DCTM_CH_ST_MEAS_STEP_NUM_W1_ST_OFFSET = 0;
        constexpr   int DCTM_CH_ST_MEAS_STEP_NUM_W1_ST_RESET = 0x0;
        // Definitions for CS_4_rev0::DCTM_CH_ST_MEAS_STEP_NUM
        constexpr  XDB::REG_ADDR_TYPE DCTM_CH_ST_MEAS_STEP_NUM = 0x8f;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_ST_MEAS_STEP_NUM_ST = 0xffff;
        constexpr   int DCTM_CH_ST_MEAS_STEP_NUM_ST_OFFSET = 0;
        constexpr   int DCTM_CH_ST_MEAS_STEP_NUM_ST_RESET = 0x0;
      // End Module CS_4
      // Begin Module CS_5
        // Definitions for CS_5_rev0::DCTM_CH_SG_MODE
        constexpr  XDB::REG_ADDR_TYPE DCTM_CH_SG_MODE = 0xa0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_SG_MODE_WEM = 0x4000;
        constexpr   int DCTM_CH_SG_MODE_WEM_OFFSET = 14;
        constexpr   int DCTM_CH_SG_MODE_WEM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_SG_MODE_MODE = 0x3000;
        constexpr   int DCTM_CH_SG_MODE_MODE_OFFSET = 12;
        constexpr   int DCTM_CH_SG_MODE_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_SG_MODE_WET = 0x800;
        constexpr   int DCTM_CH_SG_MODE_WET_OFFSET = 11;
        constexpr   int DCTM_CH_SG_MODE_WET_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_SG_MODE_TRIGGER = 0x700;
        constexpr   int DCTM_CH_SG_MODE_TRIGGER_OFFSET = 8;
        constexpr   int DCTM_CH_SG_MODE_TRIGGER_RESET = 0x0;
        // Definitions for CS_5_rev0::DCTM_CH_SG_CF_INDEX
        constexpr  XDB::REG_ADDR_TYPE DCTM_CH_SG_CF_INDEX = 0xa1;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_SG_CF_INDEX_WEP = 0x8000;
        constexpr   int DCTM_CH_SG_CF_INDEX_WEP_OFFSET = 15;
        constexpr   int DCTM_CH_SG_CF_INDEX_WEP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_SG_CF_INDEX_PTRD = 0x4000;
        constexpr   int DCTM_CH_SG_CF_INDEX_PTRD_OFFSET = 14;
        constexpr   int DCTM_CH_SG_CF_INDEX_PTRD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_SG_CF_INDEX_PTRR = 0x3000;
        constexpr   int DCTM_CH_SG_CF_INDEX_PTRR_OFFSET = 12;
        constexpr   int DCTM_CH_SG_CF_INDEX_PTRR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_SG_CF_INDEX_WEI = 0x800;
        constexpr   int DCTM_CH_SG_CF_INDEX_WEI_OFFSET = 11;
        constexpr   int DCTM_CH_SG_CF_INDEX_WEI_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_SG_CF_INDEX_INDEX_OF_CALIBRATION_FACTORS = 0x7ff;
        constexpr   int DCTM_CH_SG_CF_INDEX_INDEX_OF_CALIBRATION_FACTORS_OFFSET = 0;
        constexpr   int DCTM_CH_SG_CF_INDEX_INDEX_OF_CALIBRATION_FACTORS_RESET = 0x0;
        // Definitions for CS_5_rev0::DCTM_CH_SG_CF_DATA_W1
        constexpr  XDB::REG_ADDR_TYPE DCTM_CH_SG_CF_DATA_W1 = 0xa2;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_SG_CF_DATA_W1_CF = 0xffff;
        constexpr   int DCTM_CH_SG_CF_DATA_W1_CF_OFFSET = 0;
        constexpr   int DCTM_CH_SG_CF_DATA_W1_CF_RESET = 0x0;
        // Definitions for CS_5_rev0::DCTM_CH_SG_CF_DATA_W0
        constexpr  XDB::REG_ADDR_TYPE DCTM_CH_SG_CF_DATA_W0 = 0xa3;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_SG_CF_DATA_W0_CF = 0xffff;
        constexpr   int DCTM_CH_SG_CF_DATA_W0_CF_OFFSET = 0;
        constexpr   int DCTM_CH_SG_CF_DATA_W0_CF_RESET = 0x0;
        // Definitions for CS_5_rev0::DCTM_CH_SG_STRT_VALUE_W1
        constexpr  XDB::REG_ADDR_TYPE DCTM_CH_SG_STRT_VALUE_W1 = 0xa4;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_SG_STRT_VALUE_W1_SV = 0xffff;
        constexpr   int DCTM_CH_SG_STRT_VALUE_W1_SV_OFFSET = 0;
        constexpr   int DCTM_CH_SG_STRT_VALUE_W1_SV_RESET = 0x0;
        // Definitions for CS_5_rev0::DCTM_CH_SG_STRT_VALUE_W0
        constexpr  XDB::REG_ADDR_TYPE DCTM_CH_SG_STRT_VALUE_W0 = 0xa5;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_SG_STRT_VALUE_W0_SV = 0xffff;
        constexpr   int DCTM_CH_SG_STRT_VALUE_W0_SV_OFFSET = 0;
        constexpr   int DCTM_CH_SG_STRT_VALUE_W0_SV_RESET = 0x0;
        // Definitions for CS_5_rev0::DCTM_CH_SG_PTS_SLOPE_W1
        constexpr  XDB::REG_ADDR_TYPE DCTM_CH_SG_PTS_SLOPE_W1 = 0xa6;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_SG_PTS_SLOPE_W1_P = 0xffff;
        constexpr   int DCTM_CH_SG_PTS_SLOPE_W1_P_OFFSET = 0;
        constexpr   int DCTM_CH_SG_PTS_SLOPE_W1_P_RESET = 0x0;
        // Definitions for CS_5_rev0::DCTM_CH_SG_PTS_SLOPE_W0
        constexpr  XDB::REG_ADDR_TYPE DCTM_CH_SG_PTS_SLOPE_W0 = 0xa7;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_SG_PTS_SLOPE_W0_P = 0xffff;
        constexpr   int DCTM_CH_SG_PTS_SLOPE_W0_P_OFFSET = 0;
        constexpr   int DCTM_CH_SG_PTS_SLOPE_W0_P_RESET = 0x0;
        // Definitions for CS_5_rev0::DCTM_CH_SG_STEP_VALUE_W2
        constexpr  XDB::REG_ADDR_TYPE DCTM_CH_SG_STEP_VALUE_W2 = 0xa8;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_SG_STEP_VALUE_W2_SV = 0xffff;
        constexpr   int DCTM_CH_SG_STEP_VALUE_W2_SV_OFFSET = 0;
        constexpr   int DCTM_CH_SG_STEP_VALUE_W2_SV_RESET = 0x0;
        // Definitions for CS_5_rev0::DCTM_CH_SG_STEP_VALUE_W1
        constexpr  XDB::REG_ADDR_TYPE DCTM_CH_SG_STEP_VALUE_W1 = 0xa9;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_SG_STEP_VALUE_W1_SV = 0xffff;
        constexpr   int DCTM_CH_SG_STEP_VALUE_W1_SV_OFFSET = 0;
        constexpr   int DCTM_CH_SG_STEP_VALUE_W1_SV_RESET = 0x0;
        // Definitions for CS_5_rev0::DCTM_CH_SG_STEP_VALUE_W0
        constexpr  XDB::REG_ADDR_TYPE DCTM_CH_SG_STEP_VALUE_W0 = 0xaa;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_SG_STEP_VALUE_W0_SV = 0xffff;
        constexpr   int DCTM_CH_SG_STEP_VALUE_W0_SV_OFFSET = 0;
        constexpr   int DCTM_CH_SG_STEP_VALUE_W0_SV_RESET = 0x0;
        // Definitions for CS_5_rev0::DCTM_CH_SG_CNTL
        constexpr  XDB::REG_ADDR_TYPE DCTM_CH_SG_CNTL = 0xab;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_SG_CNTL_WE14 = 0x8000;
        constexpr   int DCTM_CH_SG_CNTL_WE14_OFFSET = 15;
        constexpr   int DCTM_CH_SG_CNTL_WE14_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_SG_CNTL_BIT14 = 0x4000;
        constexpr   int DCTM_CH_SG_CNTL_BIT14_OFFSET = 14;
        constexpr   int DCTM_CH_SG_CNTL_BIT14_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_SG_CNTL_WE8 = 0x200;
        constexpr   int DCTM_CH_SG_CNTL_WE8_OFFSET = 9;
        constexpr   int DCTM_CH_SG_CNTL_WE8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_SG_CNTL_SIGNAL_GENERATOR_BUSY = 0x100;
        constexpr   int DCTM_CH_SG_CNTL_SIGNAL_GENERATOR_BUSY_OFFSET = 8;
        constexpr   int DCTM_CH_SG_CNTL_SIGNAL_GENERATOR_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_SG_CNTL_SIGNAL_CALIBRATION_FLAGS = 0xf0;
        constexpr   int DCTM_CH_SG_CNTL_SIGNAL_CALIBRATION_FLAGS_OFFSET = 4;
        constexpr   int DCTM_CH_SG_CNTL_SIGNAL_CALIBRATION_FLAGS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_SG_CNTL_SIGNAL_GENERATOR_ADDER_OVERFLOWED = 0x4;
        constexpr   int DCTM_CH_SG_CNTL_SIGNAL_GENERATOR_ADDER_OVERFLOWED_OFFSET = 2;
        constexpr   int DCTM_CH_SG_CNTL_SIGNAL_GENERATOR_ADDER_OVERFLOWED_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_SG_CNTL_WE0 = 0x2;
        constexpr   int DCTM_CH_SG_CNTL_WE0_OFFSET = 1;
        constexpr   int DCTM_CH_SG_CNTL_WE0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_SG_CNTL_BIT0 = 0x1;
        constexpr   int DCTM_CH_SG_CNTL_BIT0_OFFSET = 0;
        constexpr   int DCTM_CH_SG_CNTL_BIT0_RESET = 0x0;
        // Definitions for CS_5_rev0::DCTM_CH_SG_CM_DAC
        constexpr  XDB::REG_ADDR_TYPE DCTM_CH_SG_CM_DAC = 0xae;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_SG_CM_DAC_DATA = 0xffff;
        constexpr   int DCTM_CH_SG_CM_DAC_DATA_OFFSET = 0;
        constexpr   int DCTM_CH_SG_CM_DAC_DATA_RESET = 0x0;
        // Definitions for CS_5_rev0::DCTM_CH_CM_CAL_DAC
        constexpr  XDB::REG_ADDR_TYPE DCTM_CH_CM_CAL_DAC = 0xaf;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_CM_CAL_DAC_DAC7811_OPCODE = 0xf000;
        constexpr   int DCTM_CH_CM_CAL_DAC_DAC7811_OPCODE_OFFSET = 12;
        constexpr   int DCTM_CH_CM_CAL_DAC_DAC7811_OPCODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_CM_CAL_DAC_DATA = 0xfff;
        constexpr   int DCTM_CH_CM_CAL_DAC_DATA_OFFSET = 0;
        constexpr   int DCTM_CH_CM_CAL_DAC_DATA_RESET = 0x0;
        // Definitions for CS_5_rev0::DCTM_CH_TC_CORS_8831
        constexpr  XDB::REG_ADDR_TYPE DCTM_CH_TC_CORS_8831 = 0xb0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_TC_CORS_8831_DATA = 0xffff;
        constexpr   int DCTM_CH_TC_CORS_8831_DATA_OFFSET = 0;
        constexpr   int DCTM_CH_TC_CORS_8831_DATA_RESET = 0x0;
        // Definitions for CS_5_rev0::DCTM_CH_TC_FINE_8830
        constexpr  XDB::REG_ADDR_TYPE DCTM_CH_TC_FINE_8830 = 0xb1;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_TC_FINE_8830_DATA = 0xffff;
        constexpr   int DCTM_CH_TC_FINE_8830_DATA_OFFSET = 0;
        constexpr   int DCTM_CH_TC_FINE_8830_DATA_RESET = 0x0;
        // Definitions for CS_5_rev0::DCTM_CH_SS_W2
        constexpr  XDB::REG_ADDR_TYPE DCTM_CH_SS_W2 = 0xb2;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_SS_W2_SV4732 = 0xffff;
        constexpr   int DCTM_CH_SS_W2_SV4732_OFFSET = 0;
        constexpr   int DCTM_CH_SS_W2_SV4732_RESET = 0x0;
        // Definitions for CS_5_rev0::DCTM_CH_SS_W1
        constexpr  XDB::REG_ADDR_TYPE DCTM_CH_SS_W1 = 0xb3;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_SS_W1_SV3116 = 0xffff;
        constexpr   int DCTM_CH_SS_W1_SV3116_OFFSET = 0;
        constexpr   int DCTM_CH_SS_W1_SV3116_RESET = 0x0;
        // Definitions for CS_5_rev0::DCTM_CH_SS_W0
        constexpr  XDB::REG_ADDR_TYPE DCTM_CH_SS_W0 = 0xb4;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_SS_W0_SV150 = 0xffff;
        constexpr   int DCTM_CH_SS_W0_SV150_OFFSET = 0;
        constexpr   int DCTM_CH_SS_W0_SV150_RESET = 0x0;
        // Definitions for CS_5_rev0::DCTM_CH_SS_CORS_8831
        constexpr  XDB::REG_ADDR_TYPE DCTM_CH_SS_CORS_8831 = 0xb5;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_SS_CORS_8831_DATA = 0xffff;
        constexpr   int DCTM_CH_SS_CORS_8831_DATA_OFFSET = 0;
        constexpr   int DCTM_CH_SS_CORS_8831_DATA_RESET = 0x0;
        // Definitions for CS_5_rev0::DCTM_CH_SS_FINE_8830
        constexpr  XDB::REG_ADDR_TYPE DCTM_CH_SS_FINE_8830 = 0xb6;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_SS_FINE_8830_DATA = 0xffff;
        constexpr   int DCTM_CH_SS_FINE_8830_DATA_OFFSET = 0;
        constexpr   int DCTM_CH_SS_FINE_8830_DATA_RESET = 0x0;
        // Definitions for CS_5_rev0::DCTM_CH_COARSE_TRKHLD
        constexpr  XDB::REG_ADDR_TYPE DCTM_CH_COARSE_TRKHLD = 0xb7;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_COARSE_TRKHLD_WE14 = 0x8000;
        constexpr   int DCTM_CH_COARSE_TRKHLD_WE14_OFFSET = 15;
        constexpr   int DCTM_CH_COARSE_TRKHLD_WE14_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_COARSE_TRKHLD_TH = 0x4000;
        constexpr   int DCTM_CH_COARSE_TRKHLD_TH_OFFSET = 14;
        constexpr   int DCTM_CH_COARSE_TRKHLD_TH_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_COARSE_TRKHLD_WE70 = 0x100;
        constexpr   int DCTM_CH_COARSE_TRKHLD_WE70_OFFSET = 8;
        constexpr   int DCTM_CH_COARSE_TRKHLD_WE70_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_COARSE_TRKHLD_HOLD = 0xff;
        constexpr   int DCTM_CH_COARSE_TRKHLD_HOLD_OFFSET = 0;
        constexpr   int DCTM_CH_COARSE_TRKHLD_HOLD_RESET = 0x22;
      // End Module CS_5
      // Begin Module CS_6
        // Definitions for CS_6_rev0::DCTM_CH_DSRC_SR_CHAN_REG0
        constexpr  XDB::REG_ADDR_TYPE DCTM_CH_DSRC_SR_CHAN_REG0 = 0xc6;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_DSRC_SR_CHAN_REG0_WE98 = 0x400;
        constexpr   int DCTM_CH_DSRC_SR_CHAN_REG0_WE98_OFFSET = 10;
        constexpr   int DCTM_CH_DSRC_SR_CHAN_REG0_WE98_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_DSRC_SR_CHAN_REG0_BIT98 = 0x300;
        constexpr   int DCTM_CH_DSRC_SR_CHAN_REG0_BIT98_OFFSET = 8;
        constexpr   int DCTM_CH_DSRC_SR_CHAN_REG0_BIT98_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_DSRC_SR_CHAN_REG0_WE6 = 0x80;
        constexpr   int DCTM_CH_DSRC_SR_CHAN_REG0_WE6_OFFSET = 7;
        constexpr   int DCTM_CH_DSRC_SR_CHAN_REG0_WE6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_DSRC_SR_CHAN_REG0_BIT6 = 0x40;
        constexpr   int DCTM_CH_DSRC_SR_CHAN_REG0_BIT6_OFFSET = 6;
        constexpr   int DCTM_CH_DSRC_SR_CHAN_REG0_BIT6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_DSRC_SR_CHAN_REG0_WE4 = 0x20;
        constexpr   int DCTM_CH_DSRC_SR_CHAN_REG0_WE4_OFFSET = 5;
        constexpr   int DCTM_CH_DSRC_SR_CHAN_REG0_WE4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_DSRC_SR_CHAN_REG0_BIT4 = 0x10;
        constexpr   int DCTM_CH_DSRC_SR_CHAN_REG0_BIT4_OFFSET = 4;
        constexpr   int DCTM_CH_DSRC_SR_CHAN_REG0_BIT4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_DSRC_SR_CHAN_REG0_WE2 = 0x8;
        constexpr   int DCTM_CH_DSRC_SR_CHAN_REG0_WE2_OFFSET = 3;
        constexpr   int DCTM_CH_DSRC_SR_CHAN_REG0_WE2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_DSRC_SR_CHAN_REG0_BIT2 = 0x4;
        constexpr   int DCTM_CH_DSRC_SR_CHAN_REG0_BIT2_OFFSET = 2;
        constexpr   int DCTM_CH_DSRC_SR_CHAN_REG0_BIT2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_DSRC_SR_CHAN_REG0_WE0 = 0x2;
        constexpr   int DCTM_CH_DSRC_SR_CHAN_REG0_WE0_OFFSET = 1;
        constexpr   int DCTM_CH_DSRC_SR_CHAN_REG0_WE0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_DSRC_SR_CHAN_REG0_BIT0 = 0x1;
        constexpr   int DCTM_CH_DSRC_SR_CHAN_REG0_BIT0_OFFSET = 0;
        constexpr   int DCTM_CH_DSRC_SR_CHAN_REG0_BIT0_RESET = 0x0;
        // Definitions for CS_6_rev0::DCTM_CH_DSRC_SR_CHAN_REG1
        constexpr  XDB::REG_ADDR_TYPE DCTM_CH_DSRC_SR_CHAN_REG1 = 0xc7;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_DSRC_SR_CHAN_REG1_WE4 = 0x20;
        constexpr   int DCTM_CH_DSRC_SR_CHAN_REG1_WE4_OFFSET = 5;
        constexpr   int DCTM_CH_DSRC_SR_CHAN_REG1_WE4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_DSRC_SR_CHAN_REG1_BIT4 = 0x10;
        constexpr   int DCTM_CH_DSRC_SR_CHAN_REG1_BIT4_OFFSET = 4;
        constexpr   int DCTM_CH_DSRC_SR_CHAN_REG1_BIT4_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_DSRC_SR_CHAN_REG1_WE2 = 0x8;
        constexpr   int DCTM_CH_DSRC_SR_CHAN_REG1_WE2_OFFSET = 3;
        constexpr   int DCTM_CH_DSRC_SR_CHAN_REG1_WE2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_DSRC_SR_CHAN_REG1_BIT2 = 0x4;
        constexpr   int DCTM_CH_DSRC_SR_CHAN_REG1_BIT2_OFFSET = 2;
        constexpr   int DCTM_CH_DSRC_SR_CHAN_REG1_BIT2_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_DSRC_SR_CHAN_REG1_WE0 = 0x2;
        constexpr   int DCTM_CH_DSRC_SR_CHAN_REG1_WE0_OFFSET = 1;
        constexpr   int DCTM_CH_DSRC_SR_CHAN_REG1_WE0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_DSRC_SR_CHAN_REG1_BIT0 = 0x1;
        constexpr   int DCTM_CH_DSRC_SR_CHAN_REG1_BIT0_OFFSET = 0;
        constexpr   int DCTM_CH_DSRC_SR_CHAN_REG1_BIT0_RESET = 0x1;
        // Definitions for CS_6_rev0::DCTM_CH_DMTR_SR_CHAN_REG0
        constexpr  XDB::REG_ADDR_TYPE DCTM_CH_DMTR_SR_CHAN_REG0 = 0xc9;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_DMTR_SR_CHAN_REG0_WE14 = 0x8000;
        constexpr   int DCTM_CH_DMTR_SR_CHAN_REG0_WE14_OFFSET = 15;
        constexpr   int DCTM_CH_DMTR_SR_CHAN_REG0_WE14_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_DMTR_SR_CHAN_REG0_BIT14 = 0x4000;
        constexpr   int DCTM_CH_DMTR_SR_CHAN_REG0_BIT14_OFFSET = 14;
        constexpr   int DCTM_CH_DMTR_SR_CHAN_REG0_BIT14_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_DMTR_SR_CHAN_REG0_WE12 = 0x2000;
        constexpr   int DCTM_CH_DMTR_SR_CHAN_REG0_WE12_OFFSET = 13;
        constexpr   int DCTM_CH_DMTR_SR_CHAN_REG0_WE12_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_DMTR_SR_CHAN_REG0_BIT12 = 0x1000;
        constexpr   int DCTM_CH_DMTR_SR_CHAN_REG0_BIT12_OFFSET = 12;
        constexpr   int DCTM_CH_DMTR_SR_CHAN_REG0_BIT12_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_DMTR_SR_CHAN_REG0_WE10 = 0x800;
        constexpr   int DCTM_CH_DMTR_SR_CHAN_REG0_WE10_OFFSET = 11;
        constexpr   int DCTM_CH_DMTR_SR_CHAN_REG0_WE10_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_DMTR_SR_CHAN_REG0_BIT10 = 0x400;
        constexpr   int DCTM_CH_DMTR_SR_CHAN_REG0_BIT10_OFFSET = 10;
        constexpr   int DCTM_CH_DMTR_SR_CHAN_REG0_BIT10_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_DMTR_SR_CHAN_REG0_WE8 = 0x200;
        constexpr   int DCTM_CH_DMTR_SR_CHAN_REG0_WE8_OFFSET = 9;
        constexpr   int DCTM_CH_DMTR_SR_CHAN_REG0_WE8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_DMTR_SR_CHAN_REG0_C3_CHX_DMTR_S_FILT_OFF = 0x100;
        constexpr   int DCTM_CH_DMTR_SR_CHAN_REG0_C3_CHX_DMTR_S_FILT_OFF_OFFSET = 8;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_DMTR_SR_CHAN_REG0_WE54 = 0x40;
        constexpr   int DCTM_CH_DMTR_SR_CHAN_REG0_WE54_OFFSET = 6;
        constexpr   int DCTM_CH_DMTR_SR_CHAN_REG0_WE54_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_DMTR_SR_CHAN_REG0_BIT54 = 0x30;
        constexpr   int DCTM_CH_DMTR_SR_CHAN_REG0_BIT54_OFFSET = 4;
        constexpr   int DCTM_CH_DMTR_SR_CHAN_REG0_BIT54_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_DMTR_SR_CHAN_REG0_WE2 = 0x8;
        constexpr   int DCTM_CH_DMTR_SR_CHAN_REG0_WE2_OFFSET = 3;
        constexpr   int DCTM_CH_DMTR_SR_CHAN_REG0_WE2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_DMTR_SR_CHAN_REG0_C3_CHX_DMTR_S_STG1_X10 = 0x4;
        constexpr   int DCTM_CH_DMTR_SR_CHAN_REG0_C3_CHX_DMTR_S_STG1_X10_OFFSET = 2;
        constexpr   int DCTM_CH_DMTR_SR_CHAN_REG0_C3_CHX_DMTR_S_STG1_X10_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_DMTR_SR_CHAN_REG0_WE0 = 0x2;
        constexpr   int DCTM_CH_DMTR_SR_CHAN_REG0_WE0_OFFSET = 1;
        constexpr   int DCTM_CH_DMTR_SR_CHAN_REG0_WE0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_DMTR_SR_CHAN_REG0_C3_CHX_DMTR_S_11VATT = 0x1;
        constexpr   int DCTM_CH_DMTR_SR_CHAN_REG0_C3_CHX_DMTR_S_11VATT_OFFSET = 0;
        constexpr   int DCTM_CH_DMTR_SR_CHAN_REG0_C3_CHX_DMTR_S_11VATT_RESET = 0x1;
        // Definitions for CS_6_rev0::DCTM_CH_DMTR_SR_CHAN_REG1
        constexpr  XDB::REG_ADDR_TYPE DCTM_CH_DMTR_SR_CHAN_REG1 = 0xca;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_DMTR_SR_CHAN_REG1_WE14 = 0x8000;
        constexpr   int DCTM_CH_DMTR_SR_CHAN_REG1_WE14_OFFSET = 15;
        constexpr   int DCTM_CH_DMTR_SR_CHAN_REG1_WE14_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_DMTR_SR_CHAN_REG1_BIT14 = 0x4000;
        constexpr   int DCTM_CH_DMTR_SR_CHAN_REG1_BIT14_OFFSET = 14;
        constexpr   int DCTM_CH_DMTR_SR_CHAN_REG1_BIT14_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_DMTR_SR_CHAN_REG1_WE12 = 0x2000;
        constexpr   int DCTM_CH_DMTR_SR_CHAN_REG1_WE12_OFFSET = 13;
        constexpr   int DCTM_CH_DMTR_SR_CHAN_REG1_WE12_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_DMTR_SR_CHAN_REG1_BIT12 = 0x1000;
        constexpr   int DCTM_CH_DMTR_SR_CHAN_REG1_BIT12_OFFSET = 12;
        constexpr   int DCTM_CH_DMTR_SR_CHAN_REG1_BIT12_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_DMTR_SR_CHAN_REG1_WE10 = 0x800;
        constexpr   int DCTM_CH_DMTR_SR_CHAN_REG1_WE10_OFFSET = 11;
        constexpr   int DCTM_CH_DMTR_SR_CHAN_REG1_WE10_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_DMTR_SR_CHAN_REG1_BIT10 = 0x400;
        constexpr   int DCTM_CH_DMTR_SR_CHAN_REG1_BIT10_OFFSET = 10;
        constexpr   int DCTM_CH_DMTR_SR_CHAN_REG1_BIT10_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_DMTR_SR_CHAN_REG1_WE8 = 0x200;
        constexpr   int DCTM_CH_DMTR_SR_CHAN_REG1_WE8_OFFSET = 9;
        constexpr   int DCTM_CH_DMTR_SR_CHAN_REG1_WE8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_DMTR_SR_CHAN_REG1_BIT8 = 0x100;
        constexpr   int DCTM_CH_DMTR_SR_CHAN_REG1_BIT8_OFFSET = 8;
        constexpr   int DCTM_CH_DMTR_SR_CHAN_REG1_BIT8_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_DMTR_SR_CHAN_REG1_WE6 = 0x80;
        constexpr   int DCTM_CH_DMTR_SR_CHAN_REG1_WE6_OFFSET = 7;
        constexpr   int DCTM_CH_DMTR_SR_CHAN_REG1_WE6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_DMTR_SR_CHAN_REG1_BIT6 = 0x40;
        constexpr   int DCTM_CH_DMTR_SR_CHAN_REG1_BIT6_OFFSET = 6;
        constexpr   int DCTM_CH_DMTR_SR_CHAN_REG1_BIT6_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_DMTR_SR_CHAN_REG1_WE4 = 0x20;
        constexpr   int DCTM_CH_DMTR_SR_CHAN_REG1_WE4_OFFSET = 5;
        constexpr   int DCTM_CH_DMTR_SR_CHAN_REG1_WE4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_DMTR_SR_CHAN_REG1_BIT4 = 0x10;
        constexpr   int DCTM_CH_DMTR_SR_CHAN_REG1_BIT4_OFFSET = 4;
        constexpr   int DCTM_CH_DMTR_SR_CHAN_REG1_BIT4_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_DMTR_SR_CHAN_REG1_WE2 = 0x8;
        constexpr   int DCTM_CH_DMTR_SR_CHAN_REG1_WE2_OFFSET = 3;
        constexpr   int DCTM_CH_DMTR_SR_CHAN_REG1_WE2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_DMTR_SR_CHAN_REG1_BIT2 = 0x4;
        constexpr   int DCTM_CH_DMTR_SR_CHAN_REG1_BIT2_OFFSET = 2;
        constexpr   int DCTM_CH_DMTR_SR_CHAN_REG1_BIT2_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_DMTR_SR_CHAN_REG1_WE0 = 0x2;
        constexpr   int DCTM_CH_DMTR_SR_CHAN_REG1_WE0_OFFSET = 1;
        constexpr   int DCTM_CH_DMTR_SR_CHAN_REG1_WE0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_DMTR_SR_CHAN_REG1_BIT0 = 0x1;
        constexpr   int DCTM_CH_DMTR_SR_CHAN_REG1_BIT0_OFFSET = 0;
        constexpr   int DCTM_CH_DMTR_SR_CHAN_REG1_BIT0_RESET = 0x1;
        // Definitions for CS_6_rev0::DCTM_CH_SR_READ_0
        constexpr  XDB::REG_ADDR_TYPE DCTM_CH_SR_READ_0 = 0xd0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_SR_READ_0_SR = 0xff00;
        constexpr   int DCTM_CH_SR_READ_0_SR_OFFSET = 8;
        constexpr   int DCTM_CH_SR_READ_0_SR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_SR_READ_0_SR_UPD = 0xff;
        constexpr   int DCTM_CH_SR_READ_0_SR_UPD_OFFSET = 0;
        constexpr   int DCTM_CH_SR_READ_0_SR_UPD_RESET = 0x0;
        // Definitions for CS_6_rev0::DCTM_CH_SR_READ_1
        constexpr  XDB::REG_ADDR_TYPE DCTM_CH_SR_READ_1 = 0xd1;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_SR_READ_1_SR = 0xff00;
        constexpr   int DCTM_CH_SR_READ_1_SR_OFFSET = 8;
        constexpr   int DCTM_CH_SR_READ_1_SR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_SR_READ_1_SR_UPD = 0xff;
        constexpr   int DCTM_CH_SR_READ_1_SR_UPD_OFFSET = 0;
        constexpr   int DCTM_CH_SR_READ_1_SR_UPD_RESET = 0x0;
      // End Module CS_6
      // Begin Module CS_7
        // Definitions for CS_7_rev0::DCTM_CH_MEAS_TRIG
        constexpr  XDB::REG_ADDR_TYPE DCTM_CH_MEAS_TRIG = 0xe1;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_MEAS_TRIG_WE1312 = 0x4000;
        constexpr   int DCTM_CH_MEAS_TRIG_WE1312_OFFSET = 14;
        constexpr   int DCTM_CH_MEAS_TRIG_WE1312_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_MEAS_TRIG_DCMSTM = 0x3000;
        constexpr   int DCTM_CH_MEAS_TRIG_DCMSTM_OFFSET = 12;
        constexpr   int DCTM_CH_MEAS_TRIG_DCMSTM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_MEAS_TRIG_WE108 = 0x800;
        constexpr   int DCTM_CH_MEAS_TRIG_WE108_OFFSET = 11;
        constexpr   int DCTM_CH_MEAS_TRIG_WE108_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_MEAS_TRIG_SBSEL = 0x700;
        constexpr   int DCTM_CH_MEAS_TRIG_SBSEL_OFFSET = 8;
        constexpr   int DCTM_CH_MEAS_TRIG_SBSEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_MEAS_TRIG_WE6 = 0x80;
        constexpr   int DCTM_CH_MEAS_TRIG_WE6_OFFSET = 7;
        constexpr   int DCTM_CH_MEAS_TRIG_WE6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_MEAS_TRIG_ACQUIRE_MODE = 0x40;
        constexpr   int DCTM_CH_MEAS_TRIG_ACQUIRE_MODE_OFFSET = 6;
        constexpr   int DCTM_CH_MEAS_TRIG_ACQUIRE_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_MEAS_TRIG_WE0 = 0x20;
        constexpr   int DCTM_CH_MEAS_TRIG_WE0_OFFSET = 5;
        constexpr   int DCTM_CH_MEAS_TRIG_WE0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_MEAS_TRIG_TIME = 0x1f;
        constexpr   int DCTM_CH_MEAS_TRIG_TIME_OFFSET = 0;
        constexpr   int DCTM_CH_MEAS_TRIG_TIME_RESET = 0x0;
        // Definitions for CS_7_rev0::DCTM_CH_DATA_DIV
        constexpr  XDB::REG_ADDR_TYPE DCTM_CH_DATA_DIV = 0xe2;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_DATA_DIV_DATA = 0xffff;
        constexpr   int DCTM_CH_DATA_DIV_DATA_OFFSET = 0;
        constexpr   int DCTM_CH_DATA_DIV_DATA_RESET = 0x0;
        // Definitions for CS_7_rev0::DCTM_CH_CAP_DELAY_W1
        constexpr  XDB::REG_ADDR_TYPE DCTM_CH_CAP_DELAY_W1 = 0xe4;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_CAP_DELAY_W1_DELAY = 0xffff;
        constexpr   int DCTM_CH_CAP_DELAY_W1_DELAY_OFFSET = 0;
        constexpr   int DCTM_CH_CAP_DELAY_W1_DELAY_RESET = 0x0;
        // Definitions for CS_7_rev0::DCTM_CH_CAP_DELAY_W0
        constexpr  XDB::REG_ADDR_TYPE DCTM_CH_CAP_DELAY_W0 = 0xe5;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_CAP_DELAY_W0_DELAY = 0xffff;
        constexpr   int DCTM_CH_CAP_DELAY_W0_DELAY_OFFSET = 0;
        constexpr   int DCTM_CH_CAP_DELAY_W0_DELAY_RESET = 0x0;
        // Definitions for CS_7_rev0::DCTM_CH_CAP_LENGTH_W1
        constexpr  XDB::REG_ADDR_TYPE DCTM_CH_CAP_LENGTH_W1 = 0xe6;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_CAP_LENGTH_W1_CL1 = 0xffff;
        constexpr   int DCTM_CH_CAP_LENGTH_W1_CL1_OFFSET = 0;
        constexpr   int DCTM_CH_CAP_LENGTH_W1_CL1_RESET = 0x0;
        // Definitions for CS_7_rev0::DCTM_CH_CAP_LENGTH_W0
        constexpr  XDB::REG_ADDR_TYPE DCTM_CH_CAP_LENGTH_W0 = 0xe7;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_CAP_LENGTH_W0_CL0 = 0xffff;
        constexpr   int DCTM_CH_CAP_LENGTH_W0_CL0_OFFSET = 0;
        constexpr   int DCTM_CH_CAP_LENGTH_W0_CL0_RESET = 0x0;
        // Definitions for CS_7_rev0::DCTM_CH_POINT_AVG_W1
        constexpr  XDB::REG_ADDR_TYPE DCTM_CH_POINT_AVG_W1 = 0xe8;
        // Definitions for CS_7_rev0::DCTM_CH_POINT_AVG_W0
        constexpr  XDB::REG_ADDR_TYPE DCTM_CH_POINT_AVG_W0 = 0xe9;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_POINT_AVG_W0_PAVG = 0xffff;
        constexpr   int DCTM_CH_POINT_AVG_W0_PAVG_OFFSET = 0;
        constexpr   int DCTM_CH_POINT_AVG_W0_PAVG_RESET = 0x1;
        // Definitions for CS_7_rev0::DCTM_CH_CAP_COUNT_W1
        constexpr  XDB::REG_ADDR_TYPE DCTM_CH_CAP_COUNT_W1 = 0xea;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_CAP_COUNT_W1_CNT = 0xffff;
        constexpr   int DCTM_CH_CAP_COUNT_W1_CNT_OFFSET = 0;
        constexpr   int DCTM_CH_CAP_COUNT_W1_CNT_RESET = 0x0;
        // Definitions for CS_7_rev0::DCTM_CH_CAP_COUNT_W0
        constexpr  XDB::REG_ADDR_TYPE DCTM_CH_CAP_COUNT_W0 = 0xeb;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_CAP_COUNT_W0_CNT = 0xffff;
        constexpr   int DCTM_CH_CAP_COUNT_W0_CNT_OFFSET = 0;
        constexpr   int DCTM_CH_CAP_COUNT_W0_CNT_RESET = 0x0;
        // Definitions for CS_7_rev0::DCTM_CH_MEAS_DATA_HI_W1
        constexpr  XDB::REG_ADDR_TYPE DCTM_CH_MEAS_DATA_HI_W1 = 0xec;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_MEAS_DATA_HI_W1_DATA = 0xffff;
        constexpr   int DCTM_CH_MEAS_DATA_HI_W1_DATA_OFFSET = 0;
        constexpr   int DCTM_CH_MEAS_DATA_HI_W1_DATA_RESET = 0x0;
        // Definitions for CS_7_rev0::DCTM_CH_MEAS_DATA_HI_W0
        constexpr  XDB::REG_ADDR_TYPE DCTM_CH_MEAS_DATA_HI_W0 = 0xed;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_MEAS_DATA_HI_W0_DATA = 0xffff;
        constexpr   int DCTM_CH_MEAS_DATA_HI_W0_DATA_OFFSET = 0;
        constexpr   int DCTM_CH_MEAS_DATA_HI_W0_DATA_RESET = 0x0;
        // Definitions for CS_7_rev0::DCTM_CH_MEAS_DATA_LO_W1
        constexpr  XDB::REG_ADDR_TYPE DCTM_CH_MEAS_DATA_LO_W1 = 0xee;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_MEAS_DATA_LO_W1_DATA = 0xffff;
        constexpr   int DCTM_CH_MEAS_DATA_LO_W1_DATA_OFFSET = 0;
        constexpr   int DCTM_CH_MEAS_DATA_LO_W1_DATA_RESET = 0x0;
        // Definitions for CS_7_rev0::DCTM_CH_MEAS_DATA_LO_W0
        constexpr  XDB::REG_ADDR_TYPE DCTM_CH_MEAS_DATA_LO_W0 = 0xef;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_MEAS_DATA_LO_W0_DATA = 0xffff;
        constexpr   int DCTM_CH_MEAS_DATA_LO_W0_DATA_OFFSET = 0;
        constexpr   int DCTM_CH_MEAS_DATA_LO_W0_DATA_RESET = 0x0;
        // Definitions for CS_7_rev0::DCTM_CH_TEST_REG
        constexpr  XDB::REG_ADDR_TYPE DCTM_CH_TEST_REG = 0xff;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_TEST_REG_CHANNEL_TEST_REGISTER = 0xffff;
        constexpr   int DCTM_CH_TEST_REG_CHANNEL_TEST_REGISTER_OFFSET = 0;
        constexpr   int DCTM_CH_TEST_REG_CHANNEL_TEST_REGISTER_RESET = 0x0;
        // End Module CS_7
#ifdef INSTALL_REGTABLE
        void installRegTable(XDB::RegisterTable *tbl) {
            XDB::RegisterTable &myRegs = tbl->addLevel("DCTM");
            // Module CS_0
            myRegs.add(new XDB::RegisterInfo("DCTM_AUDIO_SYNC_DRV", DCTM_AUDIO_SYNC_DRV, 0, 0xffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DCTM_AUDIO_SYNC_DRV_WE1412), static_cast<unsigned int>(DCTM_AUDIO_SYNC_DRV_WE1412),
                           "W", static_cast<unsigned int>(DCTM_AUDIO_SYNC_DRV_WE108), static_cast<unsigned int>(DCTM_AUDIO_SYNC_DRV_WE108),
                           "W", static_cast<unsigned int>(DCTM_AUDIO_SYNC_DRV_WE64), static_cast<unsigned int>(DCTM_AUDIO_SYNC_DRV_WE64),
                           "W", static_cast<unsigned int>(DCTM_AUDIO_SYNC_DRV_WE20), static_cast<unsigned int>(DCTM_AUDIO_SYNC_DRV_WE20), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DCTM_BDEEPROM", DCTM_BDEEPROM, 0, 0x7));
            myRegs.add(new XDB::RegisterInfo("DCTM_BDID", DCTM_BDID, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DCTM_BD_BCNT_H", DCTM_BD_BCNT_H, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_BD_BCNT_L", DCTM_BD_BCNT_L, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_BRD_CSR", DCTM_BRD_CSR, 0, 0x50));
            myRegs.add(new XDB::RegisterInfo("DCTM_SYNC_DRV", DCTM_SYNC_DRV, 0, 0xffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DCTM_SYNC_DRV_WE14), static_cast<unsigned int>(DCTM_SYNC_DRV_WE14),
                           "W", static_cast<unsigned int>(DCTM_SYNC_DRV_WE12), static_cast<unsigned int>(DCTM_SYNC_DRV_WE12),
                           "W", static_cast<unsigned int>(DCTM_SYNC_DRV_WE10), static_cast<unsigned int>(DCTM_SYNC_DRV_WE10),
                           "W", static_cast<unsigned int>(DCTM_SYNC_DRV_WE8), static_cast<unsigned int>(DCTM_SYNC_DRV_WE8),
                           "W", static_cast<unsigned int>(DCTM_SYNC_DRV_WE6), static_cast<unsigned int>(DCTM_SYNC_DRV_WE6),
                           "W", static_cast<unsigned int>(DCTM_SYNC_DRV_WE4), static_cast<unsigned int>(DCTM_SYNC_DRV_WE4),
                           "W", static_cast<unsigned int>(DCTM_SYNC_DRV_WE2), static_cast<unsigned int>(DCTM_SYNC_DRV_WE2),
                           "W", static_cast<unsigned int>(DCTM_SYNC_DRV_WE0), static_cast<unsigned int>(DCTM_SYNC_DRV_WE0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DCTM_SYNC_RCV", DCTM_SYNC_RCV, 0, 0xffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DCTM_SYNC_RCV_WE14), static_cast<unsigned int>(DCTM_SYNC_RCV_WE14),
                           "W", static_cast<unsigned int>(DCTM_SYNC_RCV_WE12), static_cast<unsigned int>(DCTM_SYNC_RCV_WE12),
                           "W", static_cast<unsigned int>(DCTM_SYNC_RCV_WE10), static_cast<unsigned int>(DCTM_SYNC_RCV_WE10),
                           "W", static_cast<unsigned int>(DCTM_SYNC_RCV_WE8), static_cast<unsigned int>(DCTM_SYNC_RCV_WE8),
                           "W", static_cast<unsigned int>(DCTM_SYNC_RCV_WE6), static_cast<unsigned int>(DCTM_SYNC_RCV_WE6),
                           "W", static_cast<unsigned int>(DCTM_SYNC_RCV_WE4), static_cast<unsigned int>(DCTM_SYNC_RCV_WE4),
                           "W", static_cast<unsigned int>(DCTM_SYNC_RCV_WE2), static_cast<unsigned int>(DCTM_SYNC_RCV_WE2),
                           "W", static_cast<unsigned int>(DCTM_SYNC_RCV_WE0), static_cast<unsigned int>(DCTM_SYNC_RCV_WE0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DCTM_SYNC_READ", DCTM_SYNC_READ, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DCTM_SYNC_TEST", DCTM_SYNC_TEST, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_SYNC_TRG_MODE", DCTM_SYNC_TRG_MODE, 0, 0xffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DCTM_SYNC_TRG_MODE_WE14), static_cast<unsigned int>(DCTM_SYNC_TRG_MODE_WE14),
                           "W", static_cast<unsigned int>(DCTM_SYNC_TRG_MODE_WE12), static_cast<unsigned int>(DCTM_SYNC_TRG_MODE_WE12),
                           "W", static_cast<unsigned int>(DCTM_SYNC_TRG_MODE_WE10), static_cast<unsigned int>(DCTM_SYNC_TRG_MODE_WE10),
                           "W", static_cast<unsigned int>(DCTM_SYNC_TRG_MODE_WE8), static_cast<unsigned int>(DCTM_SYNC_TRG_MODE_WE8),
                           "W", static_cast<unsigned int>(DCTM_SYNC_TRG_MODE_WE6), static_cast<unsigned int>(DCTM_SYNC_TRG_MODE_WE6),
                           "W", static_cast<unsigned int>(DCTM_SYNC_TRG_MODE_WE4), static_cast<unsigned int>(DCTM_SYNC_TRG_MODE_WE4),
                           "W", static_cast<unsigned int>(DCTM_SYNC_TRG_MODE_WE2), static_cast<unsigned int>(DCTM_SYNC_TRG_MODE_WE2),
                           "W", static_cast<unsigned int>(DCTM_SYNC_TRG_MODE_WE0), static_cast<unsigned int>(DCTM_SYNC_TRG_MODE_WE0), static_cast<const char*>(0)));
            // Module CS_1
            myRegs.add(new XDB::RegisterInfo("DCTM_BRD_TEST", DCTM_BRD_TEST, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DCTM_CHECKSUM_W0", DCTM_CHECKSUM_W0, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DCTM_CHECKSUM_W1", DCTM_CHECKSUM_W1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DCTM_CH_CUR_ADDR_W0", DCTM_CH_CUR_ADDR_W0, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DCTM_CH_CUR_ADDR_W1", DCTM_CH_CUR_ADDR_W1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DCTM_CH_START_ADDR_W0", DCTM_CH_START_ADDR_W0, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DCTM_CH_START_ADDR_W1", DCTM_CH_START_ADDR_W1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DCTM_CPU_CPU_ADDR_W0", DCTM_CPU_CPU_ADDR_W0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_CPU_CUR_ADDR_W1", DCTM_CPU_CUR_ADDR_W1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_CPU_START_ADDR_W0", DCTM_CPU_START_ADDR_W0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_CPU_START_ADDR_W1", DCTM_CPU_START_ADDR_W1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_LCB_RD_CNT_W0", DCTM_LCB_RD_CNT_W0, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DCTM_LCB_RD_CNT_W1", DCTM_LCB_RD_CNT_W1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DCTM_LCB_WR_CNT_W0", DCTM_LCB_WR_CNT_W0, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DCTM_LCB_WR_CNT_W1", DCTM_LCB_WR_CNT_W1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DCTM_MEM_DAT_W0", DCTM_MEM_DAT_W0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_MEM_MISC", DCTM_MEM_MISC, 0, 0x31),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DCTM_MEM_MISC_WE4), static_cast<unsigned int>(DCTM_MEM_MISC_WE4),
                           "W", static_cast<unsigned int>(DCTM_MEM_MISC_WR_MEM), static_cast<unsigned int>(DCTM_MEM_MISC_WR_MEM), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DCTM_MEM_STATUS", DCTM_MEM_STATUS, 0, 0x0));
            // Module CS_2
            myRegs.add(new XDB::RegisterInfo("DCTM_ANY_REG", DCTM_ANY_REG, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_CHAN_SEL", DCTM_CHAN_SEL, 0, 0x7),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DCTM_CHAN_SEL_WE), static_cast<unsigned int>(DCTM_CHAN_SEL_WE), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DCTM_DC_DASP", DCTM_DC_DASP, 0, 0x1f));
            myRegs.add(new XDB::RegisterInfo("DCTM_MEAS_CSR", DCTM_MEAS_CSR, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_MISC_REG", DCTM_MISC_REG, 0, 0xf0fc),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DCTM_MISC_REG_WE_BF1), static_cast<unsigned int>(DCTM_MISC_REG_WE_BF1),
                           "W", static_cast<unsigned int>(DCTM_MISC_REG_WE_BF2), static_cast<unsigned int>(DCTM_MISC_REG_WE_BF2),
                           "W", static_cast<unsigned int>(DCTM_MISC_REG_WE_TC), static_cast<unsigned int>(DCTM_MISC_REG_WE_TC), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DCTM_RXD_COMM", DCTM_RXD_COMM, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DCTM_RXD_DATA", DCTM_RXD_DATA, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DCTM_SCB_ADDR", DCTM_SCB_ADDR, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DCTM_SG_BUSY", DCTM_SG_BUSY, 0, 0xcccc),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DCTM_SG_BUSY_WE14), static_cast<unsigned int>(DCTM_SG_BUSY_WE14),
                           "W", static_cast<unsigned int>(DCTM_SG_BUSY_WE10), static_cast<unsigned int>(DCTM_SG_BUSY_WE10),
                           "W", static_cast<unsigned int>(DCTM_SG_BUSY_WE6), static_cast<unsigned int>(DCTM_SG_BUSY_WE6),
                           "W", static_cast<unsigned int>(DCTM_SG_BUSY_WE2), static_cast<unsigned int>(DCTM_SG_BUSY_WE2), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DCTM_TEST_REG", DCTM_TEST_REG, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_THMD_ACCUM_W0", DCTM_THMD_ACCUM_W0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_THMD_ACCUM_W1", DCTM_THMD_ACCUM_W1, 0, 0x9f8f),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DCTM_THMD_ACCUM_W1_WE_DIVBY), static_cast<unsigned int>(DCTM_THMD_ACCUM_W1_WE_DIVBY),
                           "W", static_cast<unsigned int>(DCTM_THMD_ACCUM_W1_WE1916), static_cast<unsigned int>(DCTM_THMD_ACCUM_W1_WE1916), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DCTM_THMD_BYPASS", DCTM_THMD_BYPASS, 0, 0x987f),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DCTM_THMD_BYPASS_WE12), static_cast<unsigned int>(DCTM_THMD_BYPASS_WE12),
                           "W", static_cast<unsigned int>(DCTM_THMD_BYPASS_WE60), static_cast<unsigned int>(DCTM_THMD_BYPASS_WE60), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DCTM_THMD_CLAMP", DCTM_THMD_CLAMP, 0, 0x9f),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DCTM_THMD_CLAMP_WE_CL_DIVBY), static_cast<unsigned int>(DCTM_THMD_CLAMP_WE_CL_DIVBY), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DCTM_THMD_FREQ_ADDR", DCTM_THMD_FREQ_ADDR, 0, 0xffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DCTM_THMD_FREQ_ADDR_WE_PERIOD), static_cast<unsigned int>(DCTM_THMD_FREQ_ADDR_WE_PERIOD),
                           "W", static_cast<unsigned int>(DCTM_THMD_FREQ_ADDR_WE), static_cast<unsigned int>(DCTM_THMD_FREQ_ADDR_WE), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DCTM_THMD_SETPOINT", DCTM_THMD_SETPOINT, 0, 0xffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DCTM_THMD_SETPOINT_WE_HIGHGAIN), static_cast<unsigned int>(DCTM_THMD_SETPOINT_WE_HIGHGAIN),
                           "W", static_cast<unsigned int>(DCTM_THMD_SETPOINT_WE_SETPOINT), static_cast<unsigned int>(DCTM_THMD_SETPOINT_WE_SETPOINT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DCTM_THMD_TEMP", DCTM_THMD_TEMP, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DCTM_TP_CNTL_REG", DCTM_TP_CNTL_REG, 0, 0x3f3f),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DCTM_TP_CNTL_REG_WE_TP1_MUX), static_cast<unsigned int>(DCTM_TP_CNTL_REG_WE_TP1_MUX),
                           "W", static_cast<unsigned int>(DCTM_TP_CNTL_REG_WE_TP2_MUX), static_cast<unsigned int>(DCTM_TP_CNTL_REG_WE_TP2_MUX), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DCTM_TXD_COMM", DCTM_TXD_COMM, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DCTM_TXD_DATA", DCTM_TXD_DATA, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DCTM_VREF2_DAC_DATA", DCTM_VREF2_DAC_DATA, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("DCTM_VREF_DAC_DATA", DCTM_VREF_DAC_DATA, 0, 0xffff));
            // Module CS_3
            myRegs.add(new XDB::RegisterInfo("DCTM_GLB_THMD_SR", DCTM_GLB_THMD_SR, 0, 0x1ff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DCTM_GLB_THMD_SR_WE), static_cast<unsigned int>(DCTM_GLB_THMD_SR_WE), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DCTM_GLB_THMD_SR_READ", DCTM_GLB_THMD_SR_READ, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("DCTM_SR_BKPL_CH_REG0", DCTM_SR_BKPL_CH_REG0, 0, 0xfff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DCTM_SR_BKPL_CH_REG0_WE10), static_cast<unsigned int>(DCTM_SR_BKPL_CH_REG0_WE10),
                           "W", static_cast<unsigned int>(DCTM_SR_BKPL_CH_REG0_WE8), static_cast<unsigned int>(DCTM_SR_BKPL_CH_REG0_WE8),
                           "W", static_cast<unsigned int>(DCTM_SR_BKPL_CH_REG0_WE6), static_cast<unsigned int>(DCTM_SR_BKPL_CH_REG0_WE6),
                           "W", static_cast<unsigned int>(DCTM_SR_BKPL_CH_REG0_WE4), static_cast<unsigned int>(DCTM_SR_BKPL_CH_REG0_WE4),
                           "W", static_cast<unsigned int>(DCTM_SR_BKPL_CH_REG0_WE2), static_cast<unsigned int>(DCTM_SR_BKPL_CH_REG0_WE2),
                           "W", static_cast<unsigned int>(DCTM_SR_BKPL_CH_REG0_WE0), static_cast<unsigned int>(DCTM_SR_BKPL_CH_REG0_WE0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DCTM_SR_BKPL_CH_REG1", DCTM_SR_BKPL_CH_REG1, 0, 0xffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DCTM_SR_BKPL_CH_REG1_WE1413), static_cast<unsigned int>(DCTM_SR_BKPL_CH_REG1_WE1413),
                           "W", static_cast<unsigned int>(DCTM_SR_BKPL_CH_REG1_WE1110), static_cast<unsigned int>(DCTM_SR_BKPL_CH_REG1_WE1110),
                           "W", static_cast<unsigned int>(DCTM_SR_BKPL_CH_REG1_WE8), static_cast<unsigned int>(DCTM_SR_BKPL_CH_REG1_WE8),
                           "W", static_cast<unsigned int>(DCTM_SR_BKPL_CH_REG1_WE6), static_cast<unsigned int>(DCTM_SR_BKPL_CH_REG1_WE6),
                           "W", static_cast<unsigned int>(DCTM_SR_BKPL_CH_REG1_WE4), static_cast<unsigned int>(DCTM_SR_BKPL_CH_REG1_WE4),
                           "W", static_cast<unsigned int>(DCTM_SR_BKPL_CH_REG1_WE2), static_cast<unsigned int>(DCTM_SR_BKPL_CH_REG1_WE2),
                           "W", static_cast<unsigned int>(DCTM_SR_BKPL_CH_REG1_WE0), static_cast<unsigned int>(DCTM_SR_BKPL_CH_REG1_WE0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DCTM_SR_BKPL_READ_0", DCTM_SR_BKPL_READ_0, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("DCTM_SR_BKPL_READ_1", DCTM_SR_BKPL_READ_1, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("DCTM_SR_BKPL_READ_2", DCTM_SR_BKPL_READ_2, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("DCTM_SR_BKPL_READ_3", DCTM_SR_BKPL_READ_3, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("DCTM_SR_BKPL_REG2", DCTM_SR_BKPL_REG2, 0, 0xffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DCTM_SR_BKPL_REG2_WE14), static_cast<unsigned int>(DCTM_SR_BKPL_REG2_WE14),
                           "W", static_cast<unsigned int>(DCTM_SR_BKPL_REG2_WE13), static_cast<unsigned int>(DCTM_SR_BKPL_REG2_WE13),
                           "W", static_cast<unsigned int>(DCTM_SR_BKPL_REG2_WE10), static_cast<unsigned int>(DCTM_SR_BKPL_REG2_WE10),
                           "W", static_cast<unsigned int>(DCTM_SR_BKPL_REG2_WE8), static_cast<unsigned int>(DCTM_SR_BKPL_REG2_WE8),
                           "W", static_cast<unsigned int>(DCTM_SR_BKPL_REG2_WE6), static_cast<unsigned int>(DCTM_SR_BKPL_REG2_WE6),
                           "W", static_cast<unsigned int>(DCTM_SR_BKPL_REG2_WE4), static_cast<unsigned int>(DCTM_SR_BKPL_REG2_WE4),
                           "W", static_cast<unsigned int>(DCTM_SR_BKPL_REG2_WE2), static_cast<unsigned int>(DCTM_SR_BKPL_REG2_WE2),
                           "W", static_cast<unsigned int>(DCTM_SR_BKPL_REG2_WE0), static_cast<unsigned int>(DCTM_SR_BKPL_REG2_WE0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DCTM_SR_BKPL_REG3", DCTM_SR_BKPL_REG3, 0, 0xffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DCTM_SR_BKPL_REG3_WE14), static_cast<unsigned int>(DCTM_SR_BKPL_REG3_WE14),
                           "W", static_cast<unsigned int>(DCTM_SR_BKPL_REG3_WE12), static_cast<unsigned int>(DCTM_SR_BKPL_REG3_WE12),
                           "W", static_cast<unsigned int>(DCTM_SR_BKPL_REG3_WE10), static_cast<unsigned int>(DCTM_SR_BKPL_REG3_WE10),
                           "W", static_cast<unsigned int>(DCTM_SR_BKPL_REG3_WE8), static_cast<unsigned int>(DCTM_SR_BKPL_REG3_WE8),
                           "W", static_cast<unsigned int>(DCTM_SR_BKPL_REG3_WE6), static_cast<unsigned int>(DCTM_SR_BKPL_REG3_WE6),
                           "W", static_cast<unsigned int>(DCTM_SR_BKPL_REG3_WE4), static_cast<unsigned int>(DCTM_SR_BKPL_REG3_WE4),
                           "W", static_cast<unsigned int>(DCTM_SR_BKPL_REG3_WE2), static_cast<unsigned int>(DCTM_SR_BKPL_REG3_WE2),
                           "W", static_cast<unsigned int>(DCTM_SR_BKPL_REG3_WE0), static_cast<unsigned int>(DCTM_SR_BKPL_REG3_WE0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DCTM_SR_CABL_CH_REG0", DCTM_SR_CABL_CH_REG0, 0, 0xfff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DCTM_SR_CABL_CH_REG0_WE10), static_cast<unsigned int>(DCTM_SR_CABL_CH_REG0_WE10),
                           "W", static_cast<unsigned int>(DCTM_SR_CABL_CH_REG0_WE8), static_cast<unsigned int>(DCTM_SR_CABL_CH_REG0_WE8),
                           "W", static_cast<unsigned int>(DCTM_SR_CABL_CH_REG0_WE6), static_cast<unsigned int>(DCTM_SR_CABL_CH_REG0_WE6),
                           "W", static_cast<unsigned int>(DCTM_SR_CABL_CH_REG0_WE4), static_cast<unsigned int>(DCTM_SR_CABL_CH_REG0_WE4),
                           "W", static_cast<unsigned int>(DCTM_SR_CABL_CH_REG0_WE2), static_cast<unsigned int>(DCTM_SR_CABL_CH_REG0_WE2),
                           "W", static_cast<unsigned int>(DCTM_SR_CABL_CH_REG0_WE0), static_cast<unsigned int>(DCTM_SR_CABL_CH_REG0_WE0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DCTM_SR_CABL_CH_REG1", DCTM_SR_CABL_CH_REG1, 0, 0x3ff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DCTM_SR_CABL_CH_REG1_WE8), static_cast<unsigned int>(DCTM_SR_CABL_CH_REG1_WE8),
                           "W", static_cast<unsigned int>(DCTM_SR_CABL_CH_REG1_WE6), static_cast<unsigned int>(DCTM_SR_CABL_CH_REG1_WE6),
                           "W", static_cast<unsigned int>(DCTM_SR_CABL_CH_REG1_WE4), static_cast<unsigned int>(DCTM_SR_CABL_CH_REG1_WE4),
                           "W", static_cast<unsigned int>(DCTM_SR_CABL_CH_REG1_WE2), static_cast<unsigned int>(DCTM_SR_CABL_CH_REG1_WE2),
                           "W", static_cast<unsigned int>(DCTM_SR_CABL_CH_REG1_WE0), static_cast<unsigned int>(DCTM_SR_CABL_CH_REG1_WE0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DCTM_SR_CABL_CH_REG2", DCTM_SR_CABL_CH_REG2, 0, 0xf3ff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DCTM_SR_CABL_CH_REG2_WE14), static_cast<unsigned int>(DCTM_SR_CABL_CH_REG2_WE14),
                           "W", static_cast<unsigned int>(DCTM_SR_CABL_CH_REG2_WE12), static_cast<unsigned int>(DCTM_SR_CABL_CH_REG2_WE12),
                           "W", static_cast<unsigned int>(DCTM_SR_CABL_CH_REG2_WE8), static_cast<unsigned int>(DCTM_SR_CABL_CH_REG2_WE8),
                           "W", static_cast<unsigned int>(DCTM_SR_CABL_CH_REG2_WE6), static_cast<unsigned int>(DCTM_SR_CABL_CH_REG2_WE6),
                           "W", static_cast<unsigned int>(DCTM_SR_CABL_CH_REG2_WE4), static_cast<unsigned int>(DCTM_SR_CABL_CH_REG2_WE4),
                           "W", static_cast<unsigned int>(DCTM_SR_CABL_CH_REG2_WE2), static_cast<unsigned int>(DCTM_SR_CABL_CH_REG2_WE2),
                           "W", static_cast<unsigned int>(DCTM_SR_CABL_CH_REG2_WE0), static_cast<unsigned int>(DCTM_SR_CABL_CH_REG2_WE0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DCTM_SR_CABL_READ_0", DCTM_SR_CABL_READ_0, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("DCTM_SR_CABL_READ_1", DCTM_SR_CABL_READ_1, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("DCTM_SR_CABL_READ_2", DCTM_SR_CABL_READ_2, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("DCTM_SR_CABL_READ_3", DCTM_SR_CABL_READ_3, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("DCTM_SR_CABL_READ_4", DCTM_SR_CABL_READ_4, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("DCTM_SR_CABL_REG3", DCTM_SR_CABL_REG3, 0, 0x3ff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DCTM_SR_CABL_REG3_WE8), static_cast<unsigned int>(DCTM_SR_CABL_REG3_WE8),
                           "W", static_cast<unsigned int>(DCTM_SR_CABL_REG3_WE6), static_cast<unsigned int>(DCTM_SR_CABL_REG3_WE6),
                           "W", static_cast<unsigned int>(DCTM_SR_CABL_REG3_WE4), static_cast<unsigned int>(DCTM_SR_CABL_REG3_WE4),
                           "W", static_cast<unsigned int>(DCTM_SR_CABL_REG3_WE2), static_cast<unsigned int>(DCTM_SR_CABL_REG3_WE2),
                           "W", static_cast<unsigned int>(DCTM_SR_CABL_REG3_WE0), static_cast<unsigned int>(DCTM_SR_CABL_REG3_WE0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DCTM_SR_IOCON_CH_REG0", DCTM_SR_IOCON_CH_REG0, 0, 0xffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DCTM_SR_IOCON_CH_REG0_WE14), static_cast<unsigned int>(DCTM_SR_IOCON_CH_REG0_WE14),
                           "W", static_cast<unsigned int>(DCTM_SR_IOCON_CH_REG0_WE12), static_cast<unsigned int>(DCTM_SR_IOCON_CH_REG0_WE12),
                           "W", static_cast<unsigned int>(DCTM_SR_IOCON_CH_REG0_WE10), static_cast<unsigned int>(DCTM_SR_IOCON_CH_REG0_WE10),
                           "W", static_cast<unsigned int>(DCTM_SR_IOCON_CH_REG0_WE8), static_cast<unsigned int>(DCTM_SR_IOCON_CH_REG0_WE8),
                           "W", static_cast<unsigned int>(DCTM_SR_IOCON_CH_REG0_WE6), static_cast<unsigned int>(DCTM_SR_IOCON_CH_REG0_WE6),
                           "W", static_cast<unsigned int>(DCTM_SR_IOCON_CH_REG0_WE4), static_cast<unsigned int>(DCTM_SR_IOCON_CH_REG0_WE4),
                           "W", static_cast<unsigned int>(DCTM_SR_IOCON_CH_REG0_WE2), static_cast<unsigned int>(DCTM_SR_IOCON_CH_REG0_WE2),
                           "W", static_cast<unsigned int>(DCTM_SR_IOCON_CH_REG0_WE0), static_cast<unsigned int>(DCTM_SR_IOCON_CH_REG0_WE0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DCTM_SR_IOCON_READ_0", DCTM_SR_IOCON_READ_0, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("DCTM_SR_IOCON_READ_1", DCTM_SR_IOCON_READ_1, 0, 0xff));
            // Module CS_4
            myRegs.add(new XDB::RegisterInfo("DCTM_CH_CSR", DCTM_CH_CSR, 0, 0xbfbf),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DCTM_CH_CSR_WE4), static_cast<unsigned int>(DCTM_CH_CSR_WE4),
                           "W", static_cast<unsigned int>(DCTM_CH_CSR_WE2), static_cast<unsigned int>(DCTM_CH_CSR_WE2),
                           "W", static_cast<unsigned int>(DCTM_CH_CSR_WE0), static_cast<unsigned int>(DCTM_CH_CSR_WE0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DCTM_CH_ST_MEAS_FREQ_DIV", DCTM_CH_ST_MEAS_FREQ_DIV, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_CH_ST_MEAS_FREQ_DIV_W1", DCTM_CH_ST_MEAS_FREQ_DIV_W1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_CH_ST_MEAS_STEP_NUM", DCTM_CH_ST_MEAS_STEP_NUM, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_CH_ST_MEAS_STEP_NUM_W1", DCTM_CH_ST_MEAS_STEP_NUM_W1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_CH_ST_SG_FREQ_DIV", DCTM_CH_ST_SG_FREQ_DIV, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_CH_ST_SG_FREQ_DIV_W1", DCTM_CH_ST_SG_FREQ_DIV_W1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_CH_ST_SG_STEP_NUM", DCTM_CH_ST_SG_STEP_NUM, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_CH_ST_SG_STEP_NUM_W1", DCTM_CH_ST_SG_STEP_NUM_W1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_CH_SYNC_SEL", DCTM_CH_SYNC_SEL, 0, 0xf),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DCTM_CH_SYNC_SEL_WE20), static_cast<unsigned int>(DCTM_CH_SYNC_SEL_WE20), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DCTM_CH_TRK_HLD", DCTM_CH_TRK_HLD, 0, 0xc1ff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DCTM_CH_TRK_HLD_WE14), static_cast<unsigned int>(DCTM_CH_TRK_HLD_WE14),
                           "W", static_cast<unsigned int>(DCTM_CH_TRK_HLD_WE70), static_cast<unsigned int>(DCTM_CH_TRK_HLD_WE70), static_cast<const char*>(0)));
            // Module CS_5
            myRegs.add(new XDB::RegisterInfo("DCTM_CH_CM_CAL_DAC", DCTM_CH_CM_CAL_DAC, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_CH_COARSE_TRKHLD", DCTM_CH_COARSE_TRKHLD, 0, 0xc1ff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DCTM_CH_COARSE_TRKHLD_WE14), static_cast<unsigned int>(DCTM_CH_COARSE_TRKHLD_WE14),
                           "W", static_cast<unsigned int>(DCTM_CH_COARSE_TRKHLD_WE70), static_cast<unsigned int>(DCTM_CH_COARSE_TRKHLD_WE70), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DCTM_CH_SG_CF_DATA_W0", DCTM_CH_SG_CF_DATA_W0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_CH_SG_CF_DATA_W1", DCTM_CH_SG_CF_DATA_W1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_CH_SG_CF_INDEX", DCTM_CH_SG_CF_INDEX, 0, 0xffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DCTM_CH_SG_CF_INDEX_WEP), static_cast<unsigned int>(DCTM_CH_SG_CF_INDEX_WEP),
                           "W", static_cast<unsigned int>(DCTM_CH_SG_CF_INDEX_WEI), static_cast<unsigned int>(DCTM_CH_SG_CF_INDEX_WEI), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DCTM_CH_SG_CM_DAC", DCTM_CH_SG_CM_DAC, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_CH_SG_CNTL", DCTM_CH_SG_CNTL, 0, 0xc3f7),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DCTM_CH_SG_CNTL_WE14), static_cast<unsigned int>(DCTM_CH_SG_CNTL_WE14),
                           "W", static_cast<unsigned int>(DCTM_CH_SG_CNTL_WE8), static_cast<unsigned int>(DCTM_CH_SG_CNTL_WE8),
                           "W", static_cast<unsigned int>(DCTM_CH_SG_CNTL_WE0), static_cast<unsigned int>(DCTM_CH_SG_CNTL_WE0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DCTM_CH_SG_MODE", DCTM_CH_SG_MODE, 0, 0x7f00),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DCTM_CH_SG_MODE_WEM), static_cast<unsigned int>(DCTM_CH_SG_MODE_WEM),
                           "W", static_cast<unsigned int>(DCTM_CH_SG_MODE_WET), static_cast<unsigned int>(DCTM_CH_SG_MODE_WET), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DCTM_CH_SG_PTS_SLOPE_W0", DCTM_CH_SG_PTS_SLOPE_W0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_CH_SG_PTS_SLOPE_W1", DCTM_CH_SG_PTS_SLOPE_W1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_CH_SG_STEP_VALUE_W0", DCTM_CH_SG_STEP_VALUE_W0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_CH_SG_STEP_VALUE_W1", DCTM_CH_SG_STEP_VALUE_W1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_CH_SG_STEP_VALUE_W2", DCTM_CH_SG_STEP_VALUE_W2, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_CH_SG_STRT_VALUE_W0", DCTM_CH_SG_STRT_VALUE_W0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_CH_SG_STRT_VALUE_W1", DCTM_CH_SG_STRT_VALUE_W1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_CH_SS_CORS_8831", DCTM_CH_SS_CORS_8831, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DCTM_CH_SS_FINE_8830", DCTM_CH_SS_FINE_8830, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DCTM_CH_SS_W0", DCTM_CH_SS_W0, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DCTM_CH_SS_W1", DCTM_CH_SS_W1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DCTM_CH_SS_W2", DCTM_CH_SS_W2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DCTM_CH_TC_CORS_8831", DCTM_CH_TC_CORS_8831, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_CH_TC_FINE_8830", DCTM_CH_TC_FINE_8830, 0, 0xffff));
            // Module CS_6
            myRegs.add(new XDB::RegisterInfo("DCTM_CH_DMTR_SR_CHAN_REG0", DCTM_CH_DMTR_SR_CHAN_REG0, 0, 0xff7f),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DCTM_CH_DMTR_SR_CHAN_REG0_WE14), static_cast<unsigned int>(DCTM_CH_DMTR_SR_CHAN_REG0_WE14),
                           "W", static_cast<unsigned int>(DCTM_CH_DMTR_SR_CHAN_REG0_WE12), static_cast<unsigned int>(DCTM_CH_DMTR_SR_CHAN_REG0_WE12),
                           "W", static_cast<unsigned int>(DCTM_CH_DMTR_SR_CHAN_REG0_WE10), static_cast<unsigned int>(DCTM_CH_DMTR_SR_CHAN_REG0_WE10),
                           "W", static_cast<unsigned int>(DCTM_CH_DMTR_SR_CHAN_REG0_WE8), static_cast<unsigned int>(DCTM_CH_DMTR_SR_CHAN_REG0_WE8),
                           "W", static_cast<unsigned int>(DCTM_CH_DMTR_SR_CHAN_REG0_WE54), static_cast<unsigned int>(DCTM_CH_DMTR_SR_CHAN_REG0_WE54),
                           "W", static_cast<unsigned int>(DCTM_CH_DMTR_SR_CHAN_REG0_WE2), static_cast<unsigned int>(DCTM_CH_DMTR_SR_CHAN_REG0_WE2),
                           "W", static_cast<unsigned int>(DCTM_CH_DMTR_SR_CHAN_REG0_WE0), static_cast<unsigned int>(DCTM_CH_DMTR_SR_CHAN_REG0_WE0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DCTM_CH_DMTR_SR_CHAN_REG1", DCTM_CH_DMTR_SR_CHAN_REG1, 0, 0xffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DCTM_CH_DMTR_SR_CHAN_REG1_WE14), static_cast<unsigned int>(DCTM_CH_DMTR_SR_CHAN_REG1_WE14),
                           "W", static_cast<unsigned int>(DCTM_CH_DMTR_SR_CHAN_REG1_WE12), static_cast<unsigned int>(DCTM_CH_DMTR_SR_CHAN_REG1_WE12),
                           "W", static_cast<unsigned int>(DCTM_CH_DMTR_SR_CHAN_REG1_WE10), static_cast<unsigned int>(DCTM_CH_DMTR_SR_CHAN_REG1_WE10),
                           "W", static_cast<unsigned int>(DCTM_CH_DMTR_SR_CHAN_REG1_WE8), static_cast<unsigned int>(DCTM_CH_DMTR_SR_CHAN_REG1_WE8),
                           "W", static_cast<unsigned int>(DCTM_CH_DMTR_SR_CHAN_REG1_WE6), static_cast<unsigned int>(DCTM_CH_DMTR_SR_CHAN_REG1_WE6),
                           "W", static_cast<unsigned int>(DCTM_CH_DMTR_SR_CHAN_REG1_WE4), static_cast<unsigned int>(DCTM_CH_DMTR_SR_CHAN_REG1_WE4),
                           "W", static_cast<unsigned int>(DCTM_CH_DMTR_SR_CHAN_REG1_WE2), static_cast<unsigned int>(DCTM_CH_DMTR_SR_CHAN_REG1_WE2),
                           "W", static_cast<unsigned int>(DCTM_CH_DMTR_SR_CHAN_REG1_WE0), static_cast<unsigned int>(DCTM_CH_DMTR_SR_CHAN_REG1_WE0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DCTM_CH_DSRC_SR_CHAN_REG0", DCTM_CH_DSRC_SR_CHAN_REG0, 0, 0x7ff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DCTM_CH_DSRC_SR_CHAN_REG0_WE98), static_cast<unsigned int>(DCTM_CH_DSRC_SR_CHAN_REG0_WE98),
                           "W", static_cast<unsigned int>(DCTM_CH_DSRC_SR_CHAN_REG0_WE6), static_cast<unsigned int>(DCTM_CH_DSRC_SR_CHAN_REG0_WE6),
                           "W", static_cast<unsigned int>(DCTM_CH_DSRC_SR_CHAN_REG0_WE4), static_cast<unsigned int>(DCTM_CH_DSRC_SR_CHAN_REG0_WE4),
                           "W", static_cast<unsigned int>(DCTM_CH_DSRC_SR_CHAN_REG0_WE2), static_cast<unsigned int>(DCTM_CH_DSRC_SR_CHAN_REG0_WE2),
                           "W", static_cast<unsigned int>(DCTM_CH_DSRC_SR_CHAN_REG0_WE0), static_cast<unsigned int>(DCTM_CH_DSRC_SR_CHAN_REG0_WE0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DCTM_CH_DSRC_SR_CHAN_REG1", DCTM_CH_DSRC_SR_CHAN_REG1, 0, 0x3f),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DCTM_CH_DSRC_SR_CHAN_REG1_WE4), static_cast<unsigned int>(DCTM_CH_DSRC_SR_CHAN_REG1_WE4),
                           "W", static_cast<unsigned int>(DCTM_CH_DSRC_SR_CHAN_REG1_WE2), static_cast<unsigned int>(DCTM_CH_DSRC_SR_CHAN_REG1_WE2),
                           "W", static_cast<unsigned int>(DCTM_CH_DSRC_SR_CHAN_REG1_WE0), static_cast<unsigned int>(DCTM_CH_DSRC_SR_CHAN_REG1_WE0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DCTM_CH_SR_READ_0", DCTM_CH_SR_READ_0, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("DCTM_CH_SR_READ_1", DCTM_CH_SR_READ_1, 0, 0xff));
            // Module CS_7
            myRegs.add(new XDB::RegisterInfo("DCTM_CH_CAP_COUNT_W0", DCTM_CH_CAP_COUNT_W0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_CH_CAP_COUNT_W1", DCTM_CH_CAP_COUNT_W1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_CH_CAP_DELAY_W0", DCTM_CH_CAP_DELAY_W0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_CH_CAP_DELAY_W1", DCTM_CH_CAP_DELAY_W1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_CH_CAP_LENGTH_W0", DCTM_CH_CAP_LENGTH_W0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_CH_CAP_LENGTH_W1", DCTM_CH_CAP_LENGTH_W1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_CH_DATA_DIV", DCTM_CH_DATA_DIV, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_CH_MEAS_DATA_HI_W0", DCTM_CH_MEAS_DATA_HI_W0, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DCTM_CH_MEAS_DATA_HI_W1", DCTM_CH_MEAS_DATA_HI_W1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DCTM_CH_MEAS_DATA_LO_W0", DCTM_CH_MEAS_DATA_LO_W0, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DCTM_CH_MEAS_DATA_LO_W1", DCTM_CH_MEAS_DATA_LO_W1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DCTM_CH_MEAS_TRIG", DCTM_CH_MEAS_TRIG, 0, 0x7fff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DCTM_CH_MEAS_TRIG_WE1312), static_cast<unsigned int>(DCTM_CH_MEAS_TRIG_WE1312),
                           "W", static_cast<unsigned int>(DCTM_CH_MEAS_TRIG_WE108), static_cast<unsigned int>(DCTM_CH_MEAS_TRIG_WE108),
                           "W", static_cast<unsigned int>(DCTM_CH_MEAS_TRIG_WE6), static_cast<unsigned int>(DCTM_CH_MEAS_TRIG_WE6),
                           "W", static_cast<unsigned int>(DCTM_CH_MEAS_TRIG_WE0), static_cast<unsigned int>(DCTM_CH_MEAS_TRIG_WE0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DCTM_CH_POINT_AVG_W0", DCTM_CH_POINT_AVG_W0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_CH_POINT_AVG_W1", DCTM_CH_POINT_AVG_W1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DCTM_CH_TEST_REG", DCTM_CH_TEST_REG, 0, 0x0));
        }
#endif // INSTALL_REGTABLE
      } // End DCTM
      namespace AUDIO { 
     // Begin Module CS_8
        // Definitions for CS_8_rev0::DCTM_AC_BDID
        constexpr  XDB::REG_ADDR_TYPE DCTM_AC_BDID = 0x100;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_BDID_BOARD_MANUFACTURER = 0x4000;
        constexpr   int DCTM_AC_BDID_BOARD_MANUFACTURER_OFFSET = 14;
        constexpr   int DCTM_AC_BDID_BOARD_MANUFACTURER_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_BDID_BOARD_ID = 0x3fff;
        constexpr   int DCTM_AC_BDID_BOARD_ID_OFFSET = 0;
        constexpr   int DCTM_AC_BDID_BOARD_ID_RESET = 0x48e;
        // Definitions for CS_8_rev0::DCTM_AC_BDEEPROM
        constexpr  XDB::REG_ADDR_TYPE DCTM_AC_BDEEPROM = 0x101;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_BDEEPROM_FPGA_REVISION = 0xff00;
        constexpr   int DCTM_AC_BDEEPROM_FPGA_REVISION_OFFSET = 8;
        constexpr   int DCTM_AC_BDEEPROM_FPGA_REVISION_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_BDEEPROM_BRD_I2C_READ_DATA = 0x80;
        constexpr   int DCTM_AC_BDEEPROM_BRD_I2C_READ_DATA_OFFSET = 7;
        constexpr   int DCTM_AC_BDEEPROM_BRD_I2C_READ_DATA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_BDEEPROM_BRD_I2C_WRITE_ENABLE = 0x4;
        constexpr   int DCTM_AC_BDEEPROM_BRD_I2C_WRITE_ENABLE_OFFSET = 2;
        constexpr   int DCTM_AC_BDEEPROM_BRD_I2C_WRITE_ENABLE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_BDEEPROM_BRD_I2C_SCLK = 0x2;
        constexpr   int DCTM_AC_BDEEPROM_BRD_I2C_SCLK_OFFSET = 1;
        constexpr   int DCTM_AC_BDEEPROM_BRD_I2C_SCLK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_BDEEPROM_BRD_I2C_WRITE_DATA = 0x1;
        constexpr   int DCTM_AC_BDEEPROM_BRD_I2C_WRITE_DATA_OFFSET = 0;
        constexpr   int DCTM_AC_BDEEPROM_BRD_I2C_WRITE_DATA_RESET = 0x0;
        // Definitions for CS_8_rev0::DCTM_BD_BCNT_H
        constexpr  XDB::REG_ADDR_TYPE DCTM_BD_BCNT_H = 0x104;
        constexpr   XDB::REG_MASK_TYPE DCTM_BD_BCNT_H_CNTH = 0xffff;
        constexpr   int DCTM_BD_BCNT_H_CNTH_OFFSET = 0;
        constexpr   int DCTM_BD_BCNT_H_CNTH_RESET = 0x0;
        // Definitions for CS_8_rev0::DCTM_BD_BCNT_L
        constexpr  XDB::REG_ADDR_TYPE DCTM_BD_BCNT_L = 0x105;
        constexpr   XDB::REG_MASK_TYPE DCTM_BD_BCNT_L_CNTL = 0xffff;
        constexpr   int DCTM_BD_BCNT_L_CNTL_OFFSET = 0;
        constexpr   int DCTM_BD_BCNT_L_CNTL_RESET = 0x0;
        // Definitions for CS_8_rev0::DCTM_AC_BRD_CSR
        constexpr  XDB::REG_ADDR_TYPE DCTM_AC_BRD_CSR = 0x109;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_BRD_CSR_WE9 = 0x8000;
        constexpr   int DCTM_AC_BRD_CSR_WE9_OFFSET = 15;
        constexpr   int DCTM_AC_BRD_CSR_WE9_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_BRD_CSR_P9 = 0x4000;
        constexpr   int DCTM_AC_BRD_CSR_P9_OFFSET = 14;
        constexpr   int DCTM_AC_BRD_CSR_P9_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_BRD_CSR_IO = 0x1000;
        constexpr   int DCTM_AC_BRD_CSR_IO_OFFSET = 12;
        constexpr   int DCTM_AC_BRD_CSR_IO_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_BRD_CSR_P3 = 0x800;
        constexpr   int DCTM_AC_BRD_CSR_P3_OFFSET = 11;
        constexpr   int DCTM_AC_BRD_CSR_P3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_BRD_CSR_P2 = 0x400;
        constexpr   int DCTM_AC_BRD_CSR_P2_OFFSET = 10;
        constexpr   int DCTM_AC_BRD_CSR_P2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_BRD_CSR_P1 = 0x200;
        constexpr   int DCTM_AC_BRD_CSR_P1_OFFSET = 9;
        constexpr   int DCTM_AC_BRD_CSR_P1_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_BRD_CSR_P0 = 0x100;
        constexpr   int DCTM_AC_BRD_CSR_P0_OFFSET = 8;
        constexpr   int DCTM_AC_BRD_CSR_P0_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_BRD_CSR_E0 = 0x20;
        constexpr   int DCTM_AC_BRD_CSR_E0_OFFSET = 5;
        constexpr   int DCTM_AC_BRD_CSR_E0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_BRD_CSR_DP = 0x10;
        constexpr   int DCTM_AC_BRD_CSR_DP_OFFSET = 4;
        constexpr   int DCTM_AC_BRD_CSR_DP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_BRD_CSR_W0 = 0x8;
        constexpr   int DCTM_AC_BRD_CSR_W0_OFFSET = 3;
        constexpr   int DCTM_AC_BRD_CSR_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_BRD_CSR_CE = 0x4;
        constexpr   int DCTM_AC_BRD_CSR_CE_OFFSET = 2;
        constexpr   int DCTM_AC_BRD_CSR_CE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_BRD_CSR_R0 = 0x1;
        constexpr   int DCTM_AC_BRD_CSR_R0_OFFSET = 0;
        constexpr   int DCTM_AC_BRD_CSR_R0_RESET = 0x0;
      // End Module CS_8
      // Begin Module CS_9
        // Definitions for CS_9_rev0::DCTM_AC_CPU_START_ADDR_W1
        constexpr  XDB::REG_ADDR_TYPE DCTM_AC_CPU_START_ADDR_W1 = 0x120;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_CPU_START_ADDR_W1_MEM_STRT1 = 0xffff;
        constexpr   int DCTM_AC_CPU_START_ADDR_W1_MEM_STRT1_OFFSET = 0;
        constexpr   int DCTM_AC_CPU_START_ADDR_W1_MEM_STRT1_RESET = 0x0;
        // Definitions for CS_9_rev0::DCTM_AC_CPU_START_ADDR_W0
        constexpr  XDB::REG_ADDR_TYPE DCTM_AC_CPU_START_ADDR_W0 = 0x121;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_CPU_START_ADDR_W0_MEM_STRT0 = 0xffff;
        constexpr   int DCTM_AC_CPU_START_ADDR_W0_MEM_STRT0_OFFSET = 0;
        constexpr   int DCTM_AC_CPU_START_ADDR_W0_MEM_STRT0_RESET = 0x0;
        // Definitions for CS_9_rev0::DCTM_AC_CPU_CUR_ADDR_W1
        constexpr  XDB::REG_ADDR_TYPE DCTM_AC_CPU_CUR_ADDR_W1 = 0x122;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_CPU_CUR_ADDR_W1_MEM_CUR1 = 0xffff;
        constexpr   int DCTM_AC_CPU_CUR_ADDR_W1_MEM_CUR1_OFFSET = 0;
        constexpr   int DCTM_AC_CPU_CUR_ADDR_W1_MEM_CUR1_RESET = 0x0;
        // Definitions for CS_9_rev0::DCTM_AC_CPU_CUR_ADDR_W0
        constexpr  XDB::REG_ADDR_TYPE DCTM_AC_CPU_CUR_ADDR_W0 = 0x123;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_CPU_CUR_ADDR_W0_MEM_CUR0 = 0xffff;
        constexpr   int DCTM_AC_CPU_CUR_ADDR_W0_MEM_CUR0_OFFSET = 0;
        constexpr   int DCTM_AC_CPU_CUR_ADDR_W0_MEM_CUR0_RESET = 0x0;
        // Definitions for CS_9_rev0::DCTM_AC_MEM_DAT_W0
        constexpr  XDB::REG_ADDR_TYPE DCTM_AC_MEM_DAT_W0 = 0x125;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_MEM_DAT_W0_MEM_DATA = 0xffff;
        constexpr   int DCTM_AC_MEM_DAT_W0_MEM_DATA_OFFSET = 0;
        constexpr   int DCTM_AC_MEM_DAT_W0_MEM_DATA_RESET = 0x0;
        // Definitions for CS_9_rev0::DCTM_ACB_RD_CNT_W1
        constexpr  XDB::REG_ADDR_TYPE DCTM_ACB_RD_CNT_W1 = 0x126;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACB_RD_CNT_W1_MEM_DADA_LCB1 = 0xffff;
        constexpr   int DCTM_ACB_RD_CNT_W1_MEM_DADA_LCB1_OFFSET = 0;
        constexpr   int DCTM_ACB_RD_CNT_W1_MEM_DADA_LCB1_RESET = 0x0;
        // Definitions for CS_9_rev0::DCTM_ACB_RD_CNT_W0
        constexpr  XDB::REG_ADDR_TYPE DCTM_ACB_RD_CNT_W0 = 0x127;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACB_RD_CNT_W0_MEM_DADA_LCB0 = 0xffff;
        constexpr   int DCTM_ACB_RD_CNT_W0_MEM_DADA_LCB0_OFFSET = 0;
        constexpr   int DCTM_ACB_RD_CNT_W0_MEM_DADA_LCB0_RESET = 0x0;
        // Definitions for CS_9_rev0::DCTM_ACB_WR_CNT_W1
        constexpr  XDB::REG_ADDR_TYPE DCTM_ACB_WR_CNT_W1 = 0x128;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACB_WR_CNT_W1_WR_REM1 = 0xffff;
        constexpr   int DCTM_ACB_WR_CNT_W1_WR_REM1_OFFSET = 0;
        constexpr   int DCTM_ACB_WR_CNT_W1_WR_REM1_RESET = 0x0;
        // Definitions for CS_9_rev0::DCTM_ACB_WR_CNT_W0
        constexpr  XDB::REG_ADDR_TYPE DCTM_ACB_WR_CNT_W0 = 0x129;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACB_WR_CNT_W0_WR_REM0 = 0xffff;
        constexpr   int DCTM_ACB_WR_CNT_W0_WR_REM0_OFFSET = 0;
        constexpr   int DCTM_ACB_WR_CNT_W0_WR_REM0_RESET = 0x0;
        // Definitions for CS_9_rev0::DCTM_AC_MEM_MISC
        constexpr  XDB::REG_ADDR_TYPE DCTM_AC_MEM_MISC = 0x12a;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_MEM_MISC_IDLE = 0xf000;
        constexpr   int DCTM_AC_MEM_MISC_IDLE_OFFSET = 12;
        constexpr   int DCTM_AC_MEM_MISC_IDLE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_MEM_MISC_W0 = 0x20;
        constexpr   int DCTM_AC_MEM_MISC_W0_OFFSET = 5;
        constexpr   int DCTM_AC_MEM_MISC_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_MEM_MISC_LM = 0x10;
        constexpr   int DCTM_AC_MEM_MISC_LM_OFFSET = 4;
        constexpr   int DCTM_AC_MEM_MISC_LM_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_MEM_MISC_WM = 0x1;
        constexpr   int DCTM_AC_MEM_MISC_WM_OFFSET = 0;
        constexpr   int DCTM_AC_MEM_MISC_WM_RESET = 0x0;
        // Definitions for CS_9_rev0::DCTM_AC_MEM_STATUS
        constexpr  XDB::REG_ADDR_TYPE DCTM_AC_MEM_STATUS = 0x12b;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_MEM_STATUS_CH4_DDR_WRITE_PATH_BUSY = 0x8000;
        constexpr   int DCTM_AC_MEM_STATUS_CH4_DDR_WRITE_PATH_BUSY_OFFSET = 15;
        constexpr   int DCTM_AC_MEM_STATUS_CH4_DDR_WRITE_PATH_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_MEM_STATUS_CH3_DDR_WRITE_PATH_BUSY = 0x4000;
        constexpr   int DCTM_AC_MEM_STATUS_CH3_DDR_WRITE_PATH_BUSY_OFFSET = 14;
        constexpr   int DCTM_AC_MEM_STATUS_CH3_DDR_WRITE_PATH_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_MEM_STATUS_CH2_DDR_WRITE_PATH_BUSY = 0x2000;
        constexpr   int DCTM_AC_MEM_STATUS_CH2_DDR_WRITE_PATH_BUSY_OFFSET = 13;
        constexpr   int DCTM_AC_MEM_STATUS_CH2_DDR_WRITE_PATH_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_MEM_STATUS_CH1_DDR_WRITE_PATH_BUSY = 0x1000;
        constexpr   int DCTM_AC_MEM_STATUS_CH1_DDR_WRITE_PATH_BUSY_OFFSET = 12;
        constexpr   int DCTM_AC_MEM_STATUS_CH1_DDR_WRITE_PATH_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_MEM_STATUS_RFIFO_OV_CPU = 0x20;
        constexpr   int DCTM_AC_MEM_STATUS_RFIFO_OV_CPU_OFFSET = 5;
        constexpr   int DCTM_AC_MEM_STATUS_RFIFO_OV_CPU_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_MEM_STATUS_WFIFO_OV_CPU = 0x10;
        constexpr   int DCTM_AC_MEM_STATUS_WFIFO_OV_CPU_OFFSET = 4;
        constexpr   int DCTM_AC_MEM_STATUS_WFIFO_OV_CPU_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_MEM_STATUS_CH4_FIFO_OV = 0x8;
        constexpr   int DCTM_AC_MEM_STATUS_CH4_FIFO_OV_OFFSET = 3;
        constexpr   int DCTM_AC_MEM_STATUS_CH4_FIFO_OV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_MEM_STATUS_CH3_FIFO_OV = 0x4;
        constexpr   int DCTM_AC_MEM_STATUS_CH3_FIFO_OV_OFFSET = 2;
        constexpr   int DCTM_AC_MEM_STATUS_CH3_FIFO_OV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_MEM_STATUS_CH2_FIFO_OV = 0x2;
        constexpr   int DCTM_AC_MEM_STATUS_CH2_FIFO_OV_OFFSET = 1;
        constexpr   int DCTM_AC_MEM_STATUS_CH2_FIFO_OV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_MEM_STATUS_CH1_FIFO_OV = 0x1;
        constexpr   int DCTM_AC_MEM_STATUS_CH1_FIFO_OV_OFFSET = 0;
        constexpr   int DCTM_AC_MEM_STATUS_CH1_FIFO_OV_RESET = 0x0;
        // Definitions for CS_9_rev0::DCTM_AC_CHECKSUM_W1
        constexpr  XDB::REG_ADDR_TYPE DCTM_AC_CHECKSUM_W1 = 0x12c;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_CHECKSUM_W1_CH_SUM_DCTM_W1 = 0xffff;
        constexpr   int DCTM_AC_CHECKSUM_W1_CH_SUM_DCTM_W1_OFFSET = 0;
        constexpr   int DCTM_AC_CHECKSUM_W1_CH_SUM_DCTM_W1_RESET = 0x0;
        // Definitions for CS_9_rev0::DCTM_AC_CHECKSUM_W0
        constexpr  XDB::REG_ADDR_TYPE DCTM_AC_CHECKSUM_W0 = 0x12d;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_CHECKSUM_W0_CH_SUM_DCTM_W0 = 0xffff;
        constexpr   int DCTM_AC_CHECKSUM_W0_CH_SUM_DCTM_W0_OFFSET = 0;
        constexpr   int DCTM_AC_CHECKSUM_W0_CH_SUM_DCTM_W0_RESET = 0x0;
        // Definitions for CS_9_rev0::DCTM_ACH_START_ADDR_W1
        constexpr  XDB::REG_ADDR_TYPE DCTM_ACH_START_ADDR_W1 = 0x130;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_START_ADDR_W1_STARTING_ADDRESS1 = 0xffff;
        constexpr   int DCTM_ACH_START_ADDR_W1_STARTING_ADDRESS1_OFFSET = 0;
        constexpr   int DCTM_ACH_START_ADDR_W1_STARTING_ADDRESS1_RESET = 0x0;
        // Definitions for CS_9_rev0::DCTM_ACH_START_ADDR_W0
        constexpr  XDB::REG_ADDR_TYPE DCTM_ACH_START_ADDR_W0 = 0x131;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_START_ADDR_W0_STARTING_ADDRESS0 = 0xffff;
        constexpr   int DCTM_ACH_START_ADDR_W0_STARTING_ADDRESS0_OFFSET = 0;
        constexpr   int DCTM_ACH_START_ADDR_W0_STARTING_ADDRESS0_RESET = 0x0;
        // Definitions for CS_9_rev0::DCTM_ACH_CUR_ADDR_W1
        constexpr  XDB::REG_ADDR_TYPE DCTM_ACH_CUR_ADDR_W1 = 0x132;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_CUR_ADDR_W1_CURRENT_ADDRESS1 = 0xffff;
        constexpr   int DCTM_ACH_CUR_ADDR_W1_CURRENT_ADDRESS1_OFFSET = 0;
        constexpr   int DCTM_ACH_CUR_ADDR_W1_CURRENT_ADDRESS1_RESET = 0x0;
        // Definitions for CS_9_rev0::DCTM_ACH_CUR_ADDR_W0
        constexpr  XDB::REG_ADDR_TYPE DCTM_ACH_CUR_ADDR_W0 = 0x133;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_CUR_ADDR_W0_CURRENT_ADDRESS0 = 0xffff;
        constexpr   int DCTM_ACH_CUR_ADDR_W0_CURRENT_ADDRESS0_OFFSET = 0;
        constexpr   int DCTM_ACH_CUR_ADDR_W0_CURRENT_ADDRESS0_RESET = 0x0;
        // Definitions for CS_9_rev0::DCTM_AC_BRD_TEST
        constexpr  XDB::REG_ADDR_TYPE DCTM_AC_BRD_TEST = 0x13f;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_BRD_TEST_BTEST = 0xffff;
        constexpr   int DCTM_AC_BRD_TEST_BTEST_OFFSET = 0;
        constexpr   int DCTM_AC_BRD_TEST_BTEST_RESET = 0x0;
      // End Module CS_9
      // Begin Module CS_10
        // Definitions for CS_10_rev0::DCTM_AC_CHAN_SEL
        constexpr  XDB::REG_ADDR_TYPE DCTM_AC_CHAN_SEL = 0x140;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_CHAN_SEL_WE = 0x4;
        constexpr   int DCTM_AC_CHAN_SEL_WE_OFFSET = 2;
        constexpr   int DCTM_AC_CHAN_SEL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_CHAN_SEL_CHANNEL_INDEX = 0x3;
        constexpr   int DCTM_AC_CHAN_SEL_CHANNEL_INDEX_OFFSET = 0;
        constexpr   int DCTM_AC_CHAN_SEL_CHANNEL_INDEX_RESET = 0x0;
        // Definitions for CS_10_rev0::DCTM_AC_MISC_REG
        constexpr  XDB::REG_ADDR_TYPE DCTM_AC_MISC_REG = 0x141;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_MISC_REG_F1 = 0x40;
        constexpr   int DCTM_AC_MISC_REG_F1_OFFSET = 6;
        constexpr   int DCTM_AC_MISC_REG_F1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_MISC_REG_F0 = 0x8;
        constexpr   int DCTM_AC_MISC_REG_F0_OFFSET = 3;
        constexpr   int DCTM_AC_MISC_REG_F0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_MISC_REG_W0 = 0x4;
        constexpr   int DCTM_AC_MISC_REG_W0_OFFSET = 2;
        constexpr   int DCTM_AC_MISC_REG_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_MISC_REG_SEL_CH = 0x1;
        constexpr   int DCTM_AC_MISC_REG_SEL_CH_OFFSET = 0;
        constexpr   int DCTM_AC_MISC_REG_SEL_CH_RESET = 0x0;
        // Definitions for CS_10_rev0::DCTM_AC_PWR_MON_SR
        constexpr  XDB::REG_ADDR_TYPE DCTM_AC_PWR_MON_SR = 0x142;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_PWR_MON_SR_WE = 0x100;
        constexpr   int DCTM_AC_PWR_MON_SR_WE_OFFSET = 8;
        constexpr   int DCTM_AC_PWR_MON_SR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_PWR_MON_SR_PWRMON_A = 0xff;
        constexpr   int DCTM_AC_PWR_MON_SR_PWRMON_A_OFFSET = 0;
        constexpr   int DCTM_AC_PWR_MON_SR_PWRMON_A_RESET = 0x0;
        // Definitions for CS_10_rev0::DCTM_AC_PWR_MON_SR_READ
        constexpr  XDB::REG_ADDR_TYPE DCTM_AC_PWR_MON_SR_READ = 0x143;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_PWR_MON_SR_READ_DATA = 0xffff;
        constexpr   int DCTM_AC_PWR_MON_SR_READ_DATA_OFFSET = 0;
        constexpr   int DCTM_AC_PWR_MON_SR_READ_DATA_RESET = 0x0;
        // Definitions for CS_10_rev0::DCTM_AC_ABUS_SR
        constexpr  XDB::REG_ADDR_TYPE DCTM_AC_ABUS_SR = 0x144;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_ABUS_SR_WE1312 = 0x4000;
        constexpr   int DCTM_AC_ABUS_SR_WE1312_OFFSET = 14;
        constexpr   int DCTM_AC_ABUS_SR_WE1312_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_ABUS_SR_NOTCH_FILTER = 0x3000;
        constexpr   int DCTM_AC_ABUS_SR_NOTCH_FILTER_OFFSET = 12;
        constexpr   int DCTM_AC_ABUS_SR_NOTCH_FILTER_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_ABUS_SR_WE10 = 0x800;
        constexpr   int DCTM_AC_ABUS_SR_WE10_OFFSET = 11;
        constexpr   int DCTM_AC_ABUS_SR_WE10_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_ABUS_SR_ABUS3_ABUS4 = 0x400;
        constexpr   int DCTM_AC_ABUS_SR_ABUS3_ABUS4_OFFSET = 10;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_ABUS_SR_WE8 = 0x200;
        constexpr   int DCTM_AC_ABUS_SR_WE8_OFFSET = 9;
        constexpr   int DCTM_AC_ABUS_SR_WE8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_ABUS_SR_ABUS1_ABUS2 = 0x100;
        constexpr   int DCTM_AC_ABUS_SR_ABUS1_ABUS2_OFFSET = 8;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_ABUS_SR_WE6 = 0x80;
        constexpr   int DCTM_AC_ABUS_SR_WE6_OFFSET = 7;
        constexpr   int DCTM_AC_ABUS_SR_WE6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_ABUS_SR_ABUS4 = 0x40;
        constexpr   int DCTM_AC_ABUS_SR_ABUS4_OFFSET = 6;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_ABUS_SR_WE4 = 0x20;
        constexpr   int DCTM_AC_ABUS_SR_WE4_OFFSET = 5;
        constexpr   int DCTM_AC_ABUS_SR_WE4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_ABUS_SR_ABUS3 = 0x10;
        constexpr   int DCTM_AC_ABUS_SR_ABUS3_OFFSET = 4;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_ABUS_SR_WE2 = 0x8;
        constexpr   int DCTM_AC_ABUS_SR_WE2_OFFSET = 3;
        constexpr   int DCTM_AC_ABUS_SR_WE2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_ABUS_SR_ABUS2 = 0x4;
        constexpr   int DCTM_AC_ABUS_SR_ABUS2_OFFSET = 2;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_ABUS_SR_WE0 = 0x2;
        constexpr   int DCTM_AC_ABUS_SR_WE0_OFFSET = 1;
        constexpr   int DCTM_AC_ABUS_SR_WE0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_ABUS_SR_ABUS1 = 0x1;
        constexpr   int DCTM_AC_ABUS_SR_ABUS1_OFFSET = 0;
        // Definitions for CS_10_rev0::DCTM_AC_ABUS_SR_READ
        constexpr  XDB::REG_ADDR_TYPE DCTM_AC_ABUS_SR_READ = 0x145;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_ABUS_SR_READ_DATA = 0xffff;
        constexpr   int DCTM_AC_ABUS_SR_READ_DATA_OFFSET = 0;
        constexpr   int DCTM_AC_ABUS_SR_READ_DATA_RESET = 0x0;
        // Definitions for CS_10_rev0::DCTM_AC_TPSEL
        constexpr  XDB::REG_ADDR_TYPE DCTM_AC_TPSEL = 0x157;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_TPSEL_WE2 = 0x8000;
        constexpr   int DCTM_AC_TPSEL_WE2_OFFSET = 15;
        constexpr   int DCTM_AC_TPSEL_WE2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_TPSEL_AC_TP2_SEL = 0x7f00;
        constexpr   int DCTM_AC_TPSEL_AC_TP2_SEL_OFFSET = 8;
        constexpr   int DCTM_AC_TPSEL_AC_TP2_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_TPSEL_WE1 = 0x80;
        constexpr   int DCTM_AC_TPSEL_WE1_OFFSET = 7;
        constexpr   int DCTM_AC_TPSEL_WE1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_TPSEL_AC_TP1_SEL = 0x7f;
        constexpr   int DCTM_AC_TPSEL_AC_TP1_SEL_OFFSET = 0;
        constexpr   int DCTM_AC_TPSEL_AC_TP1_SEL_RESET = 0x0;
        // Definitions for CS_10_rev0::DCTM_AC_DASP
        constexpr  XDB::REG_ADDR_TYPE DCTM_AC_DASP = 0x158;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_DASP_ADSP = 0x1f00;
        constexpr   int DCTM_AC_DASP_ADSP_OFFSET = 8;
        constexpr   int DCTM_AC_DASP_ADSP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_DASP_DASP = 0x1f;
        constexpr   int DCTM_AC_DASP_DASP_OFFSET = 0;
        constexpr   int DCTM_AC_DASP_DASP_RESET = 0x0;
        // Definitions for CS_10_rev0::DCTM_AC_ANY_REG
        constexpr  XDB::REG_ADDR_TYPE DCTM_AC_ANY_REG = 0x15e;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_ANY_REG_DATA = 0xffff;
        constexpr   int DCTM_AC_ANY_REG_DATA_OFFSET = 0;
        constexpr   int DCTM_AC_ANY_REG_DATA_RESET = 0x0;
        // Definitions for CS_10_rev0::DCTM_AC_TEST_REG
        constexpr  XDB::REG_ADDR_TYPE DCTM_AC_TEST_REG = 0x15f;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_TEST_REG_DATA = 0xffff;
        constexpr   int DCTM_AC_TEST_REG_DATA_OFFSET = 0;
        constexpr   int DCTM_AC_TEST_REG_DATA_RESET = 0x0;
      // End Module CS_10
      // Begin Module CS_11
        // Definitions for CS_11_rev0::DCTM_ADIV_DDS_W3
        constexpr  XDB::REG_ADDR_TYPE DCTM_ADIV_DDS_W3 = 0x160;
        constexpr   XDB::REG_MASK_TYPE DCTM_ADIV_DDS_W3_DDS_DW6348 = 0xffff;
        constexpr   int DCTM_ADIV_DDS_W3_DDS_DW6348_OFFSET = 0;
        constexpr   int DCTM_ADIV_DDS_W3_DDS_DW6348_RESET = 0x0;
        // Definitions for CS_11_rev0::DCTM_ADIV_DDS_W2
        constexpr  XDB::REG_ADDR_TYPE DCTM_ADIV_DDS_W2 = 0x161;
        constexpr   XDB::REG_MASK_TYPE DCTM_ADIV_DDS_W2_DDS_DW4732 = 0xffff;
        constexpr   int DCTM_ADIV_DDS_W2_DDS_DW4732_OFFSET = 0;
        constexpr   int DCTM_ADIV_DDS_W2_DDS_DW4732_RESET = 0x0;
        // Definitions for CS_11_rev0::DCTM_ADIV_DDS_W1
        constexpr  XDB::REG_ADDR_TYPE DCTM_ADIV_DDS_W1 = 0x162;
        constexpr   XDB::REG_MASK_TYPE DCTM_ADIV_DDS_W1_DDS_DW3116 = 0xffff;
        constexpr   int DCTM_ADIV_DDS_W1_DDS_DW3116_OFFSET = 0;
        constexpr   int DCTM_ADIV_DDS_W1_DDS_DW3116_RESET = 0x0;
        // Definitions for CS_11_rev0::DCTM_ADIV_DDS_W0
        constexpr  XDB::REG_ADDR_TYPE DCTM_ADIV_DDS_W0 = 0x163;
        constexpr   XDB::REG_MASK_TYPE DCTM_ADIV_DDS_W0_DDS_DW150 = 0xffff;
        constexpr   int DCTM_ADIV_DDS_W0_DDS_DW150_OFFSET = 0;
        constexpr   int DCTM_ADIV_DDS_W0_DDS_DW150_RESET = 0x0;
        // Definitions for CS_11_rev0::DCTM_ADIV_DDS_INST
        constexpr  XDB::REG_ADDR_TYPE DCTM_ADIV_DDS_INST = 0x164;
        constexpr   XDB::REG_MASK_TYPE DCTM_ADIV_DDS_INST_RWN = 0x80;
        constexpr   int DCTM_ADIV_DDS_INST_RWN_OFFSET = 7;
        constexpr   int DCTM_ADIV_DDS_INST_RWN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ADIV_DDS_INST_REGADD = 0x1f;
        constexpr   int DCTM_ADIV_DDS_INST_REGADD_OFFSET = 0;
        constexpr   int DCTM_ADIV_DDS_INST_REGADD_RESET = 0x0;
        // Definitions for CS_11_rev0::DCTM_ADIV_DDS_STAT
        constexpr  XDB::REG_ADDR_TYPE DCTM_ADIV_DDS_STAT = 0x165;
        constexpr   XDB::REG_MASK_TYPE DCTM_ADIV_DDS_STAT_ST = 0x1;
        constexpr   int DCTM_ADIV_DDS_STAT_ST_OFFSET = 0;
        constexpr   int DCTM_ADIV_DDS_STAT_ST_RESET = 0x0;
        // Definitions for CS_11_rev0::DCTM_ADIV_DDS_CTRL
        constexpr  XDB::REG_ADDR_TYPE DCTM_ADIV_DDS_CTRL = 0x166;
        constexpr   XDB::REG_MASK_TYPE DCTM_ADIV_DDS_CTRL_OE = 0x8;
        constexpr   int DCTM_ADIV_DDS_CTRL_OE_OFFSET = 3;
        constexpr   int DCTM_ADIV_DDS_CTRL_OE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ADIV_DDS_CTRL_P20 = 0x7;
        constexpr   int DCTM_ADIV_DDS_CTRL_P20_OFFSET = 0;
        constexpr   int DCTM_ADIV_DDS_CTRL_P20_RESET = 0x0;
        // Definitions for CS_11_rev0::DCTM_ADIV_DDS_IORST
        constexpr  XDB::REG_ADDR_TYPE DCTM_ADIV_DDS_IORST = 0x167;
        constexpr   XDB::REG_MASK_TYPE DCTM_ADIV_DDS_IORST_RS = 0x1;
        constexpr   int DCTM_ADIV_DDS_IORST_RS_OFFSET = 0;
        constexpr   int DCTM_ADIV_DDS_IORST_RS_RESET = 0x0;
        // Definitions for CS_11_rev0::DCTM_ADIV_DDS_IOUPD
        constexpr  XDB::REG_ADDR_TYPE DCTM_ADIV_DDS_IOUPD = 0x168;
        constexpr   XDB::REG_MASK_TYPE DCTM_ADIV_DDS_IOUPD_RS = 0x1;
        constexpr   int DCTM_ADIV_DDS_IOUPD_RS_OFFSET = 0;
        constexpr   int DCTM_ADIV_DDS_IOUPD_RS_RESET = 0x0;
        // Definitions for CS_11_rev0::DCTM_ASRC_DDS_W3
        constexpr  XDB::REG_ADDR_TYPE DCTM_ASRC_DDS_W3 = 0x169;
        constexpr   XDB::REG_MASK_TYPE DCTM_ASRC_DDS_W3_DDS_DW6348 = 0xffff;
        constexpr   int DCTM_ASRC_DDS_W3_DDS_DW6348_OFFSET = 0;
        constexpr   int DCTM_ASRC_DDS_W3_DDS_DW6348_RESET = 0x0;
        // Definitions for CS_11_rev0::DCTM_ASRC_DDS_W2
        constexpr  XDB::REG_ADDR_TYPE DCTM_ASRC_DDS_W2 = 0x16a;
        constexpr   XDB::REG_MASK_TYPE DCTM_ASRC_DDS_W2_DDS_DW4732 = 0xffff;
        constexpr   int DCTM_ASRC_DDS_W2_DDS_DW4732_OFFSET = 0;
        constexpr   int DCTM_ASRC_DDS_W2_DDS_DW4732_RESET = 0x0;
        // Definitions for CS_11_rev0::DCTM_ASRC_DDS_W1
        constexpr  XDB::REG_ADDR_TYPE DCTM_ASRC_DDS_W1 = 0x16b;
        constexpr   XDB::REG_MASK_TYPE DCTM_ASRC_DDS_W1_DDS_DW3116 = 0xffff;
        constexpr   int DCTM_ASRC_DDS_W1_DDS_DW3116_OFFSET = 0;
        constexpr   int DCTM_ASRC_DDS_W1_DDS_DW3116_RESET = 0x0;
        // Definitions for CS_11_rev0::DCTM_ASRC_DDS_W0
        constexpr  XDB::REG_ADDR_TYPE DCTM_ASRC_DDS_W0 = 0x16c;
        constexpr   XDB::REG_MASK_TYPE DCTM_ASRC_DDS_W0_DDS_DW150 = 0xffff;
        constexpr   int DCTM_ASRC_DDS_W0_DDS_DW150_OFFSET = 0;
        constexpr   int DCTM_ASRC_DDS_W0_DDS_DW150_RESET = 0x0;
        // Definitions for CS_11_rev0::DCTM_ASRC_DDS_INST
        constexpr  XDB::REG_ADDR_TYPE DCTM_ASRC_DDS_INST = 0x16d;
        constexpr   XDB::REG_MASK_TYPE DCTM_ASRC_DDS_INST_RWN = 0x80;
        constexpr   int DCTM_ASRC_DDS_INST_RWN_OFFSET = 7;
        constexpr   int DCTM_ASRC_DDS_INST_RWN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ASRC_DDS_INST_REGADD = 0x1f;
        constexpr   int DCTM_ASRC_DDS_INST_REGADD_OFFSET = 0;
        constexpr   int DCTM_ASRC_DDS_INST_REGADD_RESET = 0x0;
        // Definitions for CS_11_rev0::DCTM_ASRC_DDS_STAT
        constexpr  XDB::REG_ADDR_TYPE DCTM_ASRC_DDS_STAT = 0x16e;
        constexpr   XDB::REG_MASK_TYPE DCTM_ASRC_DDS_STAT_ST = 0x1;
        constexpr   int DCTM_ASRC_DDS_STAT_ST_OFFSET = 0;
        constexpr   int DCTM_ASRC_DDS_STAT_ST_RESET = 0x0;
        // Definitions for CS_11_rev0::DCTM_ASRC_DDS_CTRL
        constexpr  XDB::REG_ADDR_TYPE DCTM_ASRC_DDS_CTRL = 0x16f;
        constexpr   XDB::REG_MASK_TYPE DCTM_ASRC_DDS_CTRL_OE = 0x8;
        constexpr   int DCTM_ASRC_DDS_CTRL_OE_OFFSET = 3;
        constexpr   int DCTM_ASRC_DDS_CTRL_OE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ASRC_DDS_CTRL_P20 = 0x7;
        constexpr   int DCTM_ASRC_DDS_CTRL_P20_OFFSET = 0;
        constexpr   int DCTM_ASRC_DDS_CTRL_P20_RESET = 0x0;
        // Definitions for CS_11_rev0::DCTM_ASRC_DDS_IORST
        constexpr  XDB::REG_ADDR_TYPE DCTM_ASRC_DDS_IORST = 0x170;
        constexpr   XDB::REG_MASK_TYPE DCTM_ASRC_DDS_IORST_RS = 0x1;
        constexpr   int DCTM_ASRC_DDS_IORST_RS_OFFSET = 0;
        constexpr   int DCTM_ASRC_DDS_IORST_RS_RESET = 0x0;
        // Definitions for CS_11_rev0::DCTM_AMTR_DDS_W3
        constexpr  XDB::REG_ADDR_TYPE DCTM_AMTR_DDS_W3 = 0x172;
        constexpr   XDB::REG_MASK_TYPE DCTM_AMTR_DDS_W3_DDS_DW6348 = 0xffff;
        constexpr   int DCTM_AMTR_DDS_W3_DDS_DW6348_OFFSET = 0;
        constexpr   int DCTM_AMTR_DDS_W3_DDS_DW6348_RESET = 0x0;
        // Definitions for CS_11_rev0::DCTM_AMTR_DDS_W2
        constexpr  XDB::REG_ADDR_TYPE DCTM_AMTR_DDS_W2 = 0x173;
        constexpr   XDB::REG_MASK_TYPE DCTM_AMTR_DDS_W2_DDS_DW4732 = 0xffff;
        constexpr   int DCTM_AMTR_DDS_W2_DDS_DW4732_OFFSET = 0;
        constexpr   int DCTM_AMTR_DDS_W2_DDS_DW4732_RESET = 0x0;
        // Definitions for CS_11_rev0::DCTM_AMTR_DDS_W1
        constexpr  XDB::REG_ADDR_TYPE DCTM_AMTR_DDS_W1 = 0x174;
        constexpr   XDB::REG_MASK_TYPE DCTM_AMTR_DDS_W1_DDS_DW3116 = 0xffff;
        constexpr   int DCTM_AMTR_DDS_W1_DDS_DW3116_OFFSET = 0;
        constexpr   int DCTM_AMTR_DDS_W1_DDS_DW3116_RESET = 0x0;
        // Definitions for CS_11_rev0::DCTM_AMTR_DDS_W0
        constexpr  XDB::REG_ADDR_TYPE DCTM_AMTR_DDS_W0 = 0x175;
        constexpr   XDB::REG_MASK_TYPE DCTM_AMTR_DDS_W0_DDS_DW150 = 0xffff;
        constexpr   int DCTM_AMTR_DDS_W0_DDS_DW150_OFFSET = 0;
        constexpr   int DCTM_AMTR_DDS_W0_DDS_DW150_RESET = 0x0;
        // Definitions for CS_11_rev0::DCTM_AMTR_DDS_INST
        constexpr  XDB::REG_ADDR_TYPE DCTM_AMTR_DDS_INST = 0x176;
        constexpr   XDB::REG_MASK_TYPE DCTM_AMTR_DDS_INST_RWN = 0x80;
        constexpr   int DCTM_AMTR_DDS_INST_RWN_OFFSET = 7;
        constexpr   int DCTM_AMTR_DDS_INST_RWN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_AMTR_DDS_INST_REGADD = 0x1f;
        constexpr   int DCTM_AMTR_DDS_INST_REGADD_OFFSET = 0;
        constexpr   int DCTM_AMTR_DDS_INST_REGADD_RESET = 0x0;
        // Definitions for CS_11_rev0::DCTM_AMTR_DDS_STAT
        constexpr  XDB::REG_ADDR_TYPE DCTM_AMTR_DDS_STAT = 0x177;
        constexpr   XDB::REG_MASK_TYPE DCTM_AMTR_DDS_STAT_ST = 0x1;
        constexpr   int DCTM_AMTR_DDS_STAT_ST_OFFSET = 0;
        constexpr   int DCTM_AMTR_DDS_STAT_ST_RESET = 0x0;
        // Definitions for CS_11_rev0::DCTM_AMTR_DDS_CTRL
        constexpr  XDB::REG_ADDR_TYPE DCTM_AMTR_DDS_CTRL = 0x178;
        constexpr   XDB::REG_MASK_TYPE DCTM_AMTR_DDS_CTRL_OE = 0x8;
        constexpr   int DCTM_AMTR_DDS_CTRL_OE_OFFSET = 3;
        constexpr   int DCTM_AMTR_DDS_CTRL_OE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_AMTR_DDS_CTRL_P20 = 0x7;
        constexpr   int DCTM_AMTR_DDS_CTRL_P20_OFFSET = 0;
        constexpr   int DCTM_AMTR_DDS_CTRL_P20_RESET = 0x0;
        // Definitions for CS_11_rev0::DCTM_AMTR_DDS_IORST
        constexpr  XDB::REG_ADDR_TYPE DCTM_AMTR_DDS_IORST = 0x179;
        constexpr   XDB::REG_MASK_TYPE DCTM_AMTR_DDS_IORST_RS = 0x1;
        constexpr   int DCTM_AMTR_DDS_IORST_RS_OFFSET = 0;
        constexpr   int DCTM_AMTR_DDS_IORST_RS_RESET = 0x0;
        // Definitions for CS_11_rev0::DCTM_AMTR_DDS_IOUPD
        constexpr  XDB::REG_ADDR_TYPE DCTM_AMTR_DDS_IOUPD = 0x17a;
        constexpr   XDB::REG_MASK_TYPE DCTM_AMTR_DDS_IOUPD_RS = 0x1;
        constexpr   int DCTM_AMTR_DDS_IOUPD_RS_OFFSET = 0;
        constexpr   int DCTM_AMTR_DDS_IOUPD_RS_RESET = 0x0;
      // End Module CS_11
      // Begin Module CS_12
        // Definitions for CS_12_rev0::DCTM_ACH_CSR
        constexpr  XDB::REG_ADDR_TYPE DCTM_ACH_CSR = 0x180;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_CSR_SR_SELF_TEST_FAIL = 0x8000;
        constexpr   int DCTM_ACH_CSR_SR_SELF_TEST_FAIL_OFFSET = 15;
        constexpr   int DCTM_ACH_CSR_SR_SELF_TEST_FAIL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_CSR_MO = 0x2000;
        constexpr   int DCTM_ACH_CSR_MO_OFFSET = 13;
        constexpr   int DCTM_ACH_CSR_MO_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_CSR_MU = 0x1000;
        constexpr   int DCTM_ACH_CSR_MU_OFFSET = 12;
        constexpr   int DCTM_ACH_CSR_MU_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_CSR_WE2 = 0x800;
        constexpr   int DCTM_ACH_CSR_WE2_OFFSET = 11;
        constexpr   int DCTM_ACH_CSR_WE2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_CSR_SF = 0x400;
        constexpr   int DCTM_ACH_CSR_SF_OFFSET = 10;
        constexpr   int DCTM_ACH_CSR_SF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_CSR_WE1 = 0x200;
        constexpr   int DCTM_ACH_CSR_WE1_OFFSET = 9;
        constexpr   int DCTM_ACH_CSR_WE1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_CSR_SO = 0x100;
        constexpr   int DCTM_ACH_CSR_SO_OFFSET = 8;
        constexpr   int DCTM_ACH_CSR_SO_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_CSR_WE = 0x80;
        constexpr   int DCTM_ACH_CSR_WE_OFFSET = 7;
        constexpr   int DCTM_ACH_CSR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_CSR_CLKSEL_ADC = 0x40;
        constexpr   int DCTM_ACH_CSR_CLKSEL_ADC_OFFSET = 6;
        constexpr   int DCTM_ACH_CSR_CLKSEL_ADC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_CSR_WE3 = 0x20;
        constexpr   int DCTM_ACH_CSR_WE3_OFFSET = 5;
        constexpr   int DCTM_ACH_CSR_WE3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_CSR_MB = 0x10;
        constexpr   int DCTM_ACH_CSR_MB_OFFSET = 4;
        constexpr   int DCTM_ACH_CSR_MB_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_CSR_LB = 0x8;
        constexpr   int DCTM_ACH_CSR_LB_OFFSET = 3;
        constexpr   int DCTM_ACH_CSR_LB_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_CSR_FH = 0x4;
        constexpr   int DCTM_ACH_CSR_FH_OFFSET = 2;
        constexpr   int DCTM_ACH_CSR_FH_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_CSR_WE0 = 0x2;
        constexpr   int DCTM_ACH_CSR_WE0_OFFSET = 1;
        constexpr   int DCTM_ACH_CSR_WE0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_CSR_RO = 0x1;
        constexpr   int DCTM_ACH_CSR_RO_OFFSET = 0;
        constexpr   int DCTM_ACH_CSR_RO_RESET = 0x0;
        // Definitions for CS_12_rev0::DCTM_ACH_INTRVL_W2
        constexpr  XDB::REG_ADDR_TYPE DCTM_ACH_INTRVL_W2 = 0x181;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_INTRVL_W2_INTPHASE = 0x3;
        constexpr   int DCTM_ACH_INTRVL_W2_INTPHASE_OFFSET = 0;
        constexpr   int DCTM_ACH_INTRVL_W2_INTPHASE_RESET = 0x0;
        // Definitions for CS_12_rev0::DCTM_ACH_INTRVL_W1
        constexpr  XDB::REG_ADDR_TYPE DCTM_ACH_INTRVL_W1 = 0x182;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_INTRVL_W1_INTERVALVALUE_H = 0xffff;
        constexpr   int DCTM_ACH_INTRVL_W1_INTERVALVALUE_H_OFFSET = 0;
        constexpr   int DCTM_ACH_INTRVL_W1_INTERVALVALUE_H_RESET = 0x0;
        // Definitions for CS_12_rev0::DCTM_ACH_INTRVL_W0
        constexpr  XDB::REG_ADDR_TYPE DCTM_ACH_INTRVL_W0 = 0x183;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_INTRVL_W0_INTERVALVALUE_L = 0xffff;
        constexpr   int DCTM_ACH_INTRVL_W0_INTERVALVALUE_L_OFFSET = 0;
        constexpr   int DCTM_ACH_INTRVL_W0_INTERVALVALUE_L_RESET = 0x0;
        // Definitions for CS_12_rev0::DCTM_ACH_DAC_CM_V
        constexpr  XDB::REG_ADDR_TYPE DCTM_ACH_DAC_CM_V = 0x18a;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_DAC_CM_V_CM_OFFSET = 0xffff;
        constexpr   int DCTM_ACH_DAC_CM_V_CM_OFFSET_OFFSET = 0;
        constexpr   int DCTM_ACH_DAC_CM_V_CM_OFFSET_RESET = 0x0;
        // Definitions for CS_12_rev0::DCTM_ACH_DAC_CM_CAL_V
        constexpr  XDB::REG_ADDR_TYPE DCTM_ACH_DAC_CM_CAL_V = 0x18b;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_DAC_CM_CAL_V_DAC_7811_OPCODE = 0xf000;
        constexpr   int DCTM_ACH_DAC_CM_CAL_V_DAC_7811_OPCODE_OFFSET = 12;
        constexpr   int DCTM_ACH_DAC_CM_CAL_V_DAC_7811_OPCODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_DAC_CM_CAL_V_DATA = 0xfff;
        constexpr   int DCTM_ACH_DAC_CM_CAL_V_DATA_OFFSET = 0;
        constexpr   int DCTM_ACH_DAC_CM_CAL_V_DATA_RESET = 0x0;
        // Definitions for CS_12_rev0::DCTM_ACH_WAVE_CNTL
        constexpr  XDB::REG_ADDR_TYPE DCTM_ACH_WAVE_CNTL = 0x18d;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_WAVE_CNTL_F4 = 0x800;
        constexpr   int DCTM_ACH_WAVE_CNTL_F4_OFFSET = 11;
        constexpr   int DCTM_ACH_WAVE_CNTL_F4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_WAVE_CNTL_F3 = 0x400;
        constexpr   int DCTM_ACH_WAVE_CNTL_F3_OFFSET = 10;
        constexpr   int DCTM_ACH_WAVE_CNTL_F3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_WAVE_CNTL_F2 = 0x200;
        constexpr   int DCTM_ACH_WAVE_CNTL_F2_OFFSET = 9;
        constexpr   int DCTM_ACH_WAVE_CNTL_F2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_WAVE_CNTL_F1 = 0x100;
        constexpr   int DCTM_ACH_WAVE_CNTL_F1_OFFSET = 8;
        constexpr   int DCTM_ACH_WAVE_CNTL_F1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_WAVE_CNTL_F0 = 0x80;
        constexpr   int DCTM_ACH_WAVE_CNTL_F0_OFFSET = 7;
        constexpr   int DCTM_ACH_WAVE_CNTL_F0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_WAVE_CNTL_W1 = 0x40;
        constexpr   int DCTM_ACH_WAVE_CNTL_W1_OFFSET = 6;
        constexpr   int DCTM_ACH_WAVE_CNTL_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_WAVE_CNTL_CG_MODE = 0x30;
        constexpr   int DCTM_ACH_WAVE_CNTL_CG_MODE_OFFSET = 4;
        constexpr   int DCTM_ACH_WAVE_CNTL_CG_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_WAVE_CNTL_W0 = 0x8;
        constexpr   int DCTM_ACH_WAVE_CNTL_W0_OFFSET = 3;
        constexpr   int DCTM_ACH_WAVE_CNTL_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_WAVE_CNTL_CG_SYNC_SEL = 0x7;
        constexpr   int DCTM_ACH_WAVE_CNTL_CG_SYNC_SEL_OFFSET = 0;
        constexpr   int DCTM_ACH_WAVE_CNTL_CG_SYNC_SEL_RESET = 0x0;
        // Definitions for CS_12_rev0::DCTM_ACH_WAVE_INTVL_W1
        constexpr  XDB::REG_ADDR_TYPE DCTM_ACH_WAVE_INTVL_W1 = 0x18e;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_WAVE_INTVL_W1_WAVE_INTVL_H = 0xffff;
        constexpr   int DCTM_ACH_WAVE_INTVL_W1_WAVE_INTVL_H_OFFSET = 0;
        constexpr   int DCTM_ACH_WAVE_INTVL_W1_WAVE_INTVL_H_RESET = 0x0;
        // Definitions for CS_12_rev0::DCTM_ACH_WAVE_INTVL_W0
        constexpr  XDB::REG_ADDR_TYPE DCTM_ACH_WAVE_INTVL_W0 = 0x18f;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_WAVE_INTVL_W0_WAVE_INTVL_L = 0xffff;
        constexpr   int DCTM_ACH_WAVE_INTVL_W0_WAVE_INTVL_L_OFFSET = 0;
        constexpr   int DCTM_ACH_WAVE_INTVL_W0_WAVE_INTVL_L_RESET = 0x0;
        // Definitions for CS_12_rev0::DCTM_ACH_WAVE_DC_W1
        constexpr  XDB::REG_ADDR_TYPE DCTM_ACH_WAVE_DC_W1 = 0x190;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_WAVE_DC_W1_WAVE_DC_W1 = 0xffff;
        constexpr   int DCTM_ACH_WAVE_DC_W1_WAVE_DC_W1_OFFSET = 0;
        constexpr   int DCTM_ACH_WAVE_DC_W1_WAVE_DC_W1_RESET = 0x0;
        // Definitions for CS_12_rev0::DCTM_ACH_WAVE_DC_W0
        constexpr  XDB::REG_ADDR_TYPE DCTM_ACH_WAVE_DC_W0 = 0x191;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_WAVE_DC_W0_WAVE_DC_W0 = 0xff80;
        constexpr   int DCTM_ACH_WAVE_DC_W0_WAVE_DC_W0_OFFSET = 7;
        constexpr   int DCTM_ACH_WAVE_DC_W0_WAVE_DC_W0_RESET = 0x0;
        // Definitions for CS_12_rev0::DCTM_ACH_WAVE_SINE_INDEX
        constexpr  XDB::REG_ADDR_TYPE DCTM_ACH_WAVE_SINE_INDEX = 0x193;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_WAVE_SINE_INDEX_WE = 0x10;
        constexpr   int DCTM_ACH_WAVE_SINE_INDEX_WE_OFFSET = 4;
        constexpr   int DCTM_ACH_WAVE_SINE_INDEX_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_WAVE_SINE_INDEX_SINE_INDEX = 0xf;
        constexpr   int DCTM_ACH_WAVE_SINE_INDEX_SINE_INDEX_OFFSET = 0;
        constexpr   int DCTM_ACH_WAVE_SINE_INDEX_SINE_INDEX_RESET = 0x0;
        // Definitions for CS_12_rev0::DCTM_ACH_WAVE_STEP_W2
        constexpr  XDB::REG_ADDR_TYPE DCTM_ACH_WAVE_STEP_W2 = 0x194;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_WAVE_STEP_W2_WAVE_STEP_W2 = 0xffff;
        constexpr   int DCTM_ACH_WAVE_STEP_W2_WAVE_STEP_W2_OFFSET = 0;
        constexpr   int DCTM_ACH_WAVE_STEP_W2_WAVE_STEP_W2_RESET = 0x0;
        // Definitions for CS_12_rev0::DCTM_ACH_WAVE_STEP_W1
        constexpr  XDB::REG_ADDR_TYPE DCTM_ACH_WAVE_STEP_W1 = 0x195;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_WAVE_STEP_W1_WAVE_STEP_W1 = 0xffff;
        constexpr   int DCTM_ACH_WAVE_STEP_W1_WAVE_STEP_W1_OFFSET = 0;
        constexpr   int DCTM_ACH_WAVE_STEP_W1_WAVE_STEP_W1_RESET = 0x0;
        // Definitions for CS_12_rev0::DCTM_ACH_WAVE_STEP_W0
        constexpr  XDB::REG_ADDR_TYPE DCTM_ACH_WAVE_STEP_W0 = 0x196;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_WAVE_STEP_W0_WAVE_STEP_W0 = 0xffff;
        constexpr   int DCTM_ACH_WAVE_STEP_W0_WAVE_STEP_W0_OFFSET = 0;
        constexpr   int DCTM_ACH_WAVE_STEP_W0_WAVE_STEP_W0_RESET = 0x0;
        // Definitions for CS_12_rev0::DCTM_ACH_WAVE_PHASE_W1
        constexpr  XDB::REG_ADDR_TYPE DCTM_ACH_WAVE_PHASE_W1 = 0x198;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_WAVE_PHASE_W1_WAVE_PHASE_W1 = 0xffff;
        constexpr   int DCTM_ACH_WAVE_PHASE_W1_WAVE_PHASE_W1_OFFSET = 0;
        constexpr   int DCTM_ACH_WAVE_PHASE_W1_WAVE_PHASE_W1_RESET = 0x0;
        // Definitions for CS_12_rev0::DCTM_ACH_WAVE_PHASE_W0
        constexpr  XDB::REG_ADDR_TYPE DCTM_ACH_WAVE_PHASE_W0 = 0x199;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_WAVE_PHASE_W0_WAVE_PHASE_W0 = 0xffff;
        constexpr   int DCTM_ACH_WAVE_PHASE_W0_WAVE_PHASE_W0_OFFSET = 0;
        constexpr   int DCTM_ACH_WAVE_PHASE_W0_WAVE_PHASE_W0_RESET = 0x0;
        // Definitions for CS_12_rev0::DCTM_ACH_WAVE_SCALE_W1
        constexpr  XDB::REG_ADDR_TYPE DCTM_ACH_WAVE_SCALE_W1 = 0x19a;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_WAVE_SCALE_W1_WAVE_SCALE_W1 = 0xffff;
        constexpr   int DCTM_ACH_WAVE_SCALE_W1_WAVE_SCALE_W1_OFFSET = 0;
        constexpr   int DCTM_ACH_WAVE_SCALE_W1_WAVE_SCALE_W1_RESET = 0x0;
        // Definitions for CS_12_rev0::DCTM_ACH_WAVE_SCALE_W0
        constexpr  XDB::REG_ADDR_TYPE DCTM_ACH_WAVE_SCALE_W0 = 0x19b;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_WAVE_SCALE_W0_WAVE_SCALE_W0 = 0xff80;
        constexpr   int DCTM_ACH_WAVE_SCALE_W0_WAVE_SCALE_W0_OFFSET = 7;
        constexpr   int DCTM_ACH_WAVE_SCALE_W0_WAVE_SCALE_W0_RESET = 0x0;
        // Definitions for CS_12_rev0::DCTM_ACH_WAVE_SRCSEL_A
        constexpr  XDB::REG_ADDR_TYPE DCTM_ACH_WAVE_SRCSEL_A = 0x19c;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_WAVE_SRCSEL_A_W7 = 0x8000;
        constexpr   int DCTM_ACH_WAVE_SRCSEL_A_W7_OFFSET = 15;
        constexpr   int DCTM_ACH_WAVE_SRCSEL_A_W7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_WAVE_SRCSEL_A_O9 = 0x4000;
        constexpr   int DCTM_ACH_WAVE_SRCSEL_A_O9_OFFSET = 14;
        constexpr   int DCTM_ACH_WAVE_SRCSEL_A_O9_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_WAVE_SRCSEL_A_W6 = 0x2000;
        constexpr   int DCTM_ACH_WAVE_SRCSEL_A_W6_OFFSET = 13;
        constexpr   int DCTM_ACH_WAVE_SRCSEL_A_W6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_WAVE_SRCSEL_A_O8 = 0x1000;
        constexpr   int DCTM_ACH_WAVE_SRCSEL_A_O8_OFFSET = 12;
        constexpr   int DCTM_ACH_WAVE_SRCSEL_A_O8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_WAVE_SRCSEL_A_O7 = 0x800;
        constexpr   int DCTM_ACH_WAVE_SRCSEL_A_O7_OFFSET = 11;
        constexpr   int DCTM_ACH_WAVE_SRCSEL_A_O7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_WAVE_SRCSEL_A_O6 = 0x400;
        constexpr   int DCTM_ACH_WAVE_SRCSEL_A_O6_OFFSET = 10;
        constexpr   int DCTM_ACH_WAVE_SRCSEL_A_O6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_WAVE_SRCSEL_A_W5 = 0x200;
        constexpr   int DCTM_ACH_WAVE_SRCSEL_A_W5_OFFSET = 9;
        constexpr   int DCTM_ACH_WAVE_SRCSEL_A_W5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_WAVE_SRCSEL_A_O5 = 0x100;
        constexpr   int DCTM_ACH_WAVE_SRCSEL_A_O5_OFFSET = 8;
        constexpr   int DCTM_ACH_WAVE_SRCSEL_A_O5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_WAVE_SRCSEL_A_W4 = 0x80;
        constexpr   int DCTM_ACH_WAVE_SRCSEL_A_W4_OFFSET = 7;
        constexpr   int DCTM_ACH_WAVE_SRCSEL_A_W4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_WAVE_SRCSEL_A_O4 = 0x40;
        constexpr   int DCTM_ACH_WAVE_SRCSEL_A_O4_OFFSET = 6;
        constexpr   int DCTM_ACH_WAVE_SRCSEL_A_O4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_WAVE_SRCSEL_A_W3 = 0x20;
        constexpr   int DCTM_ACH_WAVE_SRCSEL_A_W3_OFFSET = 5;
        constexpr   int DCTM_ACH_WAVE_SRCSEL_A_W3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_WAVE_SRCSEL_A_O3 = 0x10;
        constexpr   int DCTM_ACH_WAVE_SRCSEL_A_O3_OFFSET = 4;
        constexpr   int DCTM_ACH_WAVE_SRCSEL_A_O3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_WAVE_SRCSEL_A_W2 = 0x8;
        constexpr   int DCTM_ACH_WAVE_SRCSEL_A_W2_OFFSET = 3;
        constexpr   int DCTM_ACH_WAVE_SRCSEL_A_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_WAVE_SRCSEL_A_O2 = 0x4;
        constexpr   int DCTM_ACH_WAVE_SRCSEL_A_O2_OFFSET = 2;
        constexpr   int DCTM_ACH_WAVE_SRCSEL_A_O2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_WAVE_SRCSEL_A_W1 = 0x2;
        constexpr   int DCTM_ACH_WAVE_SRCSEL_A_W1_OFFSET = 1;
        constexpr   int DCTM_ACH_WAVE_SRCSEL_A_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_WAVE_SRCSEL_A_O1 = 0x1;
        constexpr   int DCTM_ACH_WAVE_SRCSEL_A_O1_OFFSET = 0;
        constexpr   int DCTM_ACH_WAVE_SRCSEL_A_O1_RESET = 0x0;
        // Definitions for CS_12_rev0::DCTM_ACH_WAVE_SRCSEL_B
        constexpr  XDB::REG_ADDR_TYPE DCTM_ACH_WAVE_SRCSEL_B = 0x19d;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_WAVE_SRCSEL_B_OA = 0x400;
        constexpr   int DCTM_ACH_WAVE_SRCSEL_B_OA_OFFSET = 10;
        constexpr   int DCTM_ACH_WAVE_SRCSEL_B_OA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_WAVE_SRCSEL_B_O9 = 0x200;
        constexpr   int DCTM_ACH_WAVE_SRCSEL_B_O9_OFFSET = 9;
        constexpr   int DCTM_ACH_WAVE_SRCSEL_B_O9_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_WAVE_SRCSEL_B_O8 = 0x100;
        constexpr   int DCTM_ACH_WAVE_SRCSEL_B_O8_OFFSET = 8;
        constexpr   int DCTM_ACH_WAVE_SRCSEL_B_O8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_WAVE_SRCSEL_B_O7 = 0x80;
        constexpr   int DCTM_ACH_WAVE_SRCSEL_B_O7_OFFSET = 7;
        constexpr   int DCTM_ACH_WAVE_SRCSEL_B_O7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_WAVE_SRCSEL_B_O6 = 0x40;
        constexpr   int DCTM_ACH_WAVE_SRCSEL_B_O6_OFFSET = 6;
        constexpr   int DCTM_ACH_WAVE_SRCSEL_B_O6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_WAVE_SRCSEL_B_O5 = 0x20;
        constexpr   int DCTM_ACH_WAVE_SRCSEL_B_O5_OFFSET = 5;
        constexpr   int DCTM_ACH_WAVE_SRCSEL_B_O5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_WAVE_SRCSEL_B_O4 = 0x10;
        constexpr   int DCTM_ACH_WAVE_SRCSEL_B_O4_OFFSET = 4;
        constexpr   int DCTM_ACH_WAVE_SRCSEL_B_O4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_WAVE_SRCSEL_B_O3 = 0x8;
        constexpr   int DCTM_ACH_WAVE_SRCSEL_B_O3_OFFSET = 3;
        constexpr   int DCTM_ACH_WAVE_SRCSEL_B_O3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_WAVE_SRCSEL_B_O2 = 0x4;
        constexpr   int DCTM_ACH_WAVE_SRCSEL_B_O2_OFFSET = 2;
        constexpr   int DCTM_ACH_WAVE_SRCSEL_B_O2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_WAVE_SRCSEL_B_O1 = 0x2;
        constexpr   int DCTM_ACH_WAVE_SRCSEL_B_O1_OFFSET = 1;
        constexpr   int DCTM_ACH_WAVE_SRCSEL_B_O1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_WAVE_SRCSEL_B_O0 = 0x1;
        constexpr   int DCTM_ACH_WAVE_SRCSEL_B_O0_OFFSET = 0;
        constexpr   int DCTM_ACH_WAVE_SRCSEL_B_O0_RESET = 0x0;
        // Definitions for CS_12_rev0::DCTM_IDLE_VAL_A
        constexpr  XDB::REG_ADDR_TYPE DCTM_IDLE_VAL_A = 0x19e;
        constexpr   XDB::REG_MASK_TYPE DCTM_IDLE_VAL_A_WE3 = 0x8000;
        constexpr   int DCTM_IDLE_VAL_A_WE3_OFFSET = 15;
        constexpr   int DCTM_IDLE_VAL_A_WE3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_IDLE_VAL_A_WV = 0x4000;
        constexpr   int DCTM_IDLE_VAL_A_WV_OFFSET = 14;
        constexpr   int DCTM_IDLE_VAL_A_WV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_IDLE_VAL_A_WE2 = 0x2000;
        constexpr   int DCTM_IDLE_VAL_A_WE2_OFFSET = 13;
        constexpr   int DCTM_IDLE_VAL_A_WE2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_IDLE_VAL_A_ST = 0x1000;
        constexpr   int DCTM_IDLE_VAL_A_ST_OFFSET = 12;
        constexpr   int DCTM_IDLE_VAL_A_ST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_IDLE_VAL_A_WE1 = 0x100;
        constexpr   int DCTM_IDLE_VAL_A_WE1_OFFSET = 8;
        constexpr   int DCTM_IDLE_VAL_A_WE1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_IDLE_VAL_A_IDLE_VAL = 0xff;
        constexpr   int DCTM_IDLE_VAL_A_IDLE_VAL_OFFSET = 0;
        constexpr   int DCTM_IDLE_VAL_A_IDLE_VAL_RESET = 0x0;
        // Definitions for CS_12_rev0::DCTM_IDLE_VAL_B
        constexpr  XDB::REG_ADDR_TYPE DCTM_IDLE_VAL_B = 0x19f;
        constexpr   XDB::REG_MASK_TYPE DCTM_IDLE_VAL_B_IDLE_VAL = 0xffff;
        constexpr   int DCTM_IDLE_VAL_B_IDLE_VAL_OFFSET = 0;
        constexpr   int DCTM_IDLE_VAL_B_IDLE_VAL_RESET = 0x0;
      // End Module CS_12
      // Begin Module CS_14
        // Definitions for CS_14_rev0::DCTM_ACH_SRC_SR_CHAN_REG0
        constexpr  XDB::REG_ADDR_TYPE DCTM_ACH_SRC_SR_CHAN_REG0 = 0x1c6;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_SRC_SR_CHAN_REG0_W8 = 0x8000;
        constexpr   int DCTM_ACH_SRC_SR_CHAN_REG0_W8_OFFSET = 15;
        constexpr   int DCTM_ACH_SRC_SR_CHAN_REG0_W8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_SRC_SR_CHAN_REG0_O8 = 0x4000;
        constexpr   int DCTM_ACH_SRC_SR_CHAN_REG0_O8_OFFSET = 14;
        constexpr   int DCTM_ACH_SRC_SR_CHAN_REG0_O8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_SRC_SR_CHAN_REG0_W7 = 0x2000;
        constexpr   int DCTM_ACH_SRC_SR_CHAN_REG0_W7_OFFSET = 13;
        constexpr   int DCTM_ACH_SRC_SR_CHAN_REG0_W7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_SRC_SR_CHAN_REG0_O7 = 0x1000;
        constexpr   int DCTM_ACH_SRC_SR_CHAN_REG0_O7_OFFSET = 12;
        constexpr   int DCTM_ACH_SRC_SR_CHAN_REG0_O7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_SRC_SR_CHAN_REG0_W6 = 0x800;
        constexpr   int DCTM_ACH_SRC_SR_CHAN_REG0_W6_OFFSET = 11;
        constexpr   int DCTM_ACH_SRC_SR_CHAN_REG0_W6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_SRC_SR_CHAN_REG0_O6 = 0x400;
        constexpr   int DCTM_ACH_SRC_SR_CHAN_REG0_O6_OFFSET = 10;
        constexpr   int DCTM_ACH_SRC_SR_CHAN_REG0_O6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_SRC_SR_CHAN_REG0_W5 = 0x200;
        constexpr   int DCTM_ACH_SRC_SR_CHAN_REG0_W5_OFFSET = 9;
        constexpr   int DCTM_ACH_SRC_SR_CHAN_REG0_W5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_SRC_SR_CHAN_REG0_O5 = 0x100;
        constexpr   int DCTM_ACH_SRC_SR_CHAN_REG0_O5_OFFSET = 8;
        constexpr   int DCTM_ACH_SRC_SR_CHAN_REG0_O5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_SRC_SR_CHAN_REG0_W4 = 0x80;
        constexpr   int DCTM_ACH_SRC_SR_CHAN_REG0_W4_OFFSET = 7;
        constexpr   int DCTM_ACH_SRC_SR_CHAN_REG0_W4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_SRC_SR_CHAN_REG0_O4 = 0x40;
        constexpr   int DCTM_ACH_SRC_SR_CHAN_REG0_O4_OFFSET = 6;
        constexpr   int DCTM_ACH_SRC_SR_CHAN_REG0_O4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_SRC_SR_CHAN_REG0_W3 = 0x20;
        constexpr   int DCTM_ACH_SRC_SR_CHAN_REG0_W3_OFFSET = 5;
        constexpr   int DCTM_ACH_SRC_SR_CHAN_REG0_W3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_SRC_SR_CHAN_REG0_O3 = 0x10;
        constexpr   int DCTM_ACH_SRC_SR_CHAN_REG0_O3_OFFSET = 4;
        constexpr   int DCTM_ACH_SRC_SR_CHAN_REG0_O3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_SRC_SR_CHAN_REG0_W2 = 0x8;
        constexpr   int DCTM_ACH_SRC_SR_CHAN_REG0_W2_OFFSET = 3;
        constexpr   int DCTM_ACH_SRC_SR_CHAN_REG0_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_SRC_SR_CHAN_REG0_O2 = 0x4;
        constexpr   int DCTM_ACH_SRC_SR_CHAN_REG0_O2_OFFSET = 2;
        constexpr   int DCTM_ACH_SRC_SR_CHAN_REG0_O2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_SRC_SR_CHAN_REG0_W1 = 0x2;
        constexpr   int DCTM_ACH_SRC_SR_CHAN_REG0_W1_OFFSET = 1;
        constexpr   int DCTM_ACH_SRC_SR_CHAN_REG0_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_SRC_SR_CHAN_REG0_O1 = 0x1;
        constexpr   int DCTM_ACH_SRC_SR_CHAN_REG0_O1_OFFSET = 0;
        constexpr   int DCTM_ACH_SRC_SR_CHAN_REG0_O1_RESET = 0x0;
        // Definitions for CS_14_rev0::DCTM_ACH_SRC_SR_CHAN_REG1
        constexpr  XDB::REG_ADDR_TYPE DCTM_ACH_SRC_SR_CHAN_REG1 = 0x1c7;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_SRC_SR_CHAN_REG1_W8 = 0x4000;
        constexpr   int DCTM_ACH_SRC_SR_CHAN_REG1_W8_OFFSET = 14;
        constexpr   int DCTM_ACH_SRC_SR_CHAN_REG1_W8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_SRC_SR_CHAN_REG1_GMUX_A = 0x3000;
        constexpr   int DCTM_ACH_SRC_SR_CHAN_REG1_GMUX_A_OFFSET = 12;
        constexpr   int DCTM_ACH_SRC_SR_CHAN_REG1_GMUX_A_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_SRC_SR_CHAN_REG1_W6 = 0x800;
        constexpr   int DCTM_ACH_SRC_SR_CHAN_REG1_W6_OFFSET = 11;
        constexpr   int DCTM_ACH_SRC_SR_CHAN_REG1_W6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_SRC_SR_CHAN_REG1_O6 = 0x400;
        constexpr   int DCTM_ACH_SRC_SR_CHAN_REG1_O6_OFFSET = 10;
        constexpr   int DCTM_ACH_SRC_SR_CHAN_REG1_O6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_SRC_SR_CHAN_REG1_W5 = 0x200;
        constexpr   int DCTM_ACH_SRC_SR_CHAN_REG1_W5_OFFSET = 9;
        constexpr   int DCTM_ACH_SRC_SR_CHAN_REG1_W5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_SRC_SR_CHAN_REG1_O5 = 0x100;
        constexpr   int DCTM_ACH_SRC_SR_CHAN_REG1_O5_OFFSET = 8;
        constexpr   int DCTM_ACH_SRC_SR_CHAN_REG1_O5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_SRC_SR_CHAN_REG1_W4 = 0x80;
        constexpr   int DCTM_ACH_SRC_SR_CHAN_REG1_W4_OFFSET = 7;
        constexpr   int DCTM_ACH_SRC_SR_CHAN_REG1_W4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_SRC_SR_CHAN_REG1_O4 = 0x40;
        constexpr   int DCTM_ACH_SRC_SR_CHAN_REG1_O4_OFFSET = 6;
        constexpr   int DCTM_ACH_SRC_SR_CHAN_REG1_O4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_SRC_SR_CHAN_REG1_W3 = 0x20;
        constexpr   int DCTM_ACH_SRC_SR_CHAN_REG1_W3_OFFSET = 5;
        constexpr   int DCTM_ACH_SRC_SR_CHAN_REG1_W3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_SRC_SR_CHAN_REG1_O3 = 0x10;
        constexpr   int DCTM_ACH_SRC_SR_CHAN_REG1_O3_OFFSET = 4;
        constexpr   int DCTM_ACH_SRC_SR_CHAN_REG1_O3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_SRC_SR_CHAN_REG1_W2 = 0x8;
        constexpr   int DCTM_ACH_SRC_SR_CHAN_REG1_W2_OFFSET = 3;
        constexpr   int DCTM_ACH_SRC_SR_CHAN_REG1_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_SRC_SR_CHAN_REG1_O2 = 0x4;
        constexpr   int DCTM_ACH_SRC_SR_CHAN_REG1_O2_OFFSET = 2;
        constexpr   int DCTM_ACH_SRC_SR_CHAN_REG1_O2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_SRC_SR_CHAN_REG1_W1 = 0x2;
        constexpr   int DCTM_ACH_SRC_SR_CHAN_REG1_W1_OFFSET = 1;
        constexpr   int DCTM_ACH_SRC_SR_CHAN_REG1_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_SRC_SR_CHAN_REG1_O1 = 0x1;
        constexpr   int DCTM_ACH_SRC_SR_CHAN_REG1_O1_OFFSET = 0;
        constexpr   int DCTM_ACH_SRC_SR_CHAN_REG1_O1_RESET = 0x0;
        // Definitions for CS_14_rev0::DCTM_ACH_MTR_SR_CHAN_REG0
        constexpr  XDB::REG_ADDR_TYPE DCTM_ACH_MTR_SR_CHAN_REG0 = 0x1c9;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_MTR_SR_CHAN_REG0_W8 = 0x8000;
        constexpr   int DCTM_ACH_MTR_SR_CHAN_REG0_W8_OFFSET = 15;
        constexpr   int DCTM_ACH_MTR_SR_CHAN_REG0_W8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_MTR_SR_CHAN_REG0_O8 = 0x4000;
        constexpr   int DCTM_ACH_MTR_SR_CHAN_REG0_O8_OFFSET = 14;
        constexpr   int DCTM_ACH_MTR_SR_CHAN_REG0_O8_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_MTR_SR_CHAN_REG0_W7 = 0x2000;
        constexpr   int DCTM_ACH_MTR_SR_CHAN_REG0_W7_OFFSET = 13;
        constexpr   int DCTM_ACH_MTR_SR_CHAN_REG0_W7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_MTR_SR_CHAN_REG0_O7 = 0x1000;
        constexpr   int DCTM_ACH_MTR_SR_CHAN_REG0_O7_OFFSET = 12;
        constexpr   int DCTM_ACH_MTR_SR_CHAN_REG0_O7_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_MTR_SR_CHAN_REG0_W6 = 0x800;
        constexpr   int DCTM_ACH_MTR_SR_CHAN_REG0_W6_OFFSET = 11;
        constexpr   int DCTM_ACH_MTR_SR_CHAN_REG0_W6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_MTR_SR_CHAN_REG0_O6 = 0x400;
        constexpr   int DCTM_ACH_MTR_SR_CHAN_REG0_O6_OFFSET = 10;
        constexpr   int DCTM_ACH_MTR_SR_CHAN_REG0_O6_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_MTR_SR_CHAN_REG0_W5 = 0x200;
        constexpr   int DCTM_ACH_MTR_SR_CHAN_REG0_W5_OFFSET = 9;
        constexpr   int DCTM_ACH_MTR_SR_CHAN_REG0_W5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_MTR_SR_CHAN_REG0_O5 = 0x100;
        constexpr   int DCTM_ACH_MTR_SR_CHAN_REG0_O5_OFFSET = 8;
        constexpr   int DCTM_ACH_MTR_SR_CHAN_REG0_O5_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_MTR_SR_CHAN_REG0_W4 = 0x80;
        constexpr   int DCTM_ACH_MTR_SR_CHAN_REG0_W4_OFFSET = 7;
        constexpr   int DCTM_ACH_MTR_SR_CHAN_REG0_W4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_MTR_SR_CHAN_REG0_O4 = 0x40;
        constexpr   int DCTM_ACH_MTR_SR_CHAN_REG0_O4_OFFSET = 6;
        constexpr   int DCTM_ACH_MTR_SR_CHAN_REG0_O4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_MTR_SR_CHAN_REG0_W3 = 0x20;
        constexpr   int DCTM_ACH_MTR_SR_CHAN_REG0_W3_OFFSET = 5;
        constexpr   int DCTM_ACH_MTR_SR_CHAN_REG0_W3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_MTR_SR_CHAN_REG0_O3 = 0x10;
        constexpr   int DCTM_ACH_MTR_SR_CHAN_REG0_O3_OFFSET = 4;
        constexpr   int DCTM_ACH_MTR_SR_CHAN_REG0_O3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_MTR_SR_CHAN_REG0_W2 = 0x8;
        constexpr   int DCTM_ACH_MTR_SR_CHAN_REG0_W2_OFFSET = 3;
        constexpr   int DCTM_ACH_MTR_SR_CHAN_REG0_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_MTR_SR_CHAN_REG0_O2 = 0x4;
        constexpr   int DCTM_ACH_MTR_SR_CHAN_REG0_O2_OFFSET = 2;
        constexpr   int DCTM_ACH_MTR_SR_CHAN_REG0_O2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_MTR_SR_CHAN_REG0_W1 = 0x2;
        constexpr   int DCTM_ACH_MTR_SR_CHAN_REG0_W1_OFFSET = 1;
        constexpr   int DCTM_ACH_MTR_SR_CHAN_REG0_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_MTR_SR_CHAN_REG0_O1 = 0x1;
        constexpr   int DCTM_ACH_MTR_SR_CHAN_REG0_O1_OFFSET = 0;
        constexpr   int DCTM_ACH_MTR_SR_CHAN_REG0_O1_RESET = 0x0;
        // Definitions for CS_14_rev0::DCTM_ACH_MTR_SR_CHAN_REG1
        constexpr  XDB::REG_ADDR_TYPE DCTM_ACH_MTR_SR_CHAN_REG1 = 0x1ca;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_MTR_SR_CHAN_REG1_W8 = 0x8000;
        constexpr   int DCTM_ACH_MTR_SR_CHAN_REG1_W8_OFFSET = 15;
        constexpr   int DCTM_ACH_MTR_SR_CHAN_REG1_W8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_MTR_SR_CHAN_REG1_O8 = 0x4000;
        constexpr   int DCTM_ACH_MTR_SR_CHAN_REG1_O8_OFFSET = 14;
        constexpr   int DCTM_ACH_MTR_SR_CHAN_REG1_O8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_MTR_SR_CHAN_REG1_W7 = 0x2000;
        constexpr   int DCTM_ACH_MTR_SR_CHAN_REG1_W7_OFFSET = 13;
        constexpr   int DCTM_ACH_MTR_SR_CHAN_REG1_W7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_MTR_SR_CHAN_REG1_O7 = 0x1000;
        constexpr   int DCTM_ACH_MTR_SR_CHAN_REG1_O7_OFFSET = 12;
        constexpr   int DCTM_ACH_MTR_SR_CHAN_REG1_O7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_MTR_SR_CHAN_REG1_W6 = 0x800;
        constexpr   int DCTM_ACH_MTR_SR_CHAN_REG1_W6_OFFSET = 11;
        constexpr   int DCTM_ACH_MTR_SR_CHAN_REG1_W6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_MTR_SR_CHAN_REG1_O6 = 0x400;
        constexpr   int DCTM_ACH_MTR_SR_CHAN_REG1_O6_OFFSET = 10;
        constexpr   int DCTM_ACH_MTR_SR_CHAN_REG1_O6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_MTR_SR_CHAN_REG1_W5 = 0x200;
        constexpr   int DCTM_ACH_MTR_SR_CHAN_REG1_W5_OFFSET = 9;
        constexpr   int DCTM_ACH_MTR_SR_CHAN_REG1_W5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_MTR_SR_CHAN_REG1_O5 = 0x100;
        constexpr   int DCTM_ACH_MTR_SR_CHAN_REG1_O5_OFFSET = 8;
        constexpr   int DCTM_ACH_MTR_SR_CHAN_REG1_O5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_MTR_SR_CHAN_REG1_W4 = 0x80;
        constexpr   int DCTM_ACH_MTR_SR_CHAN_REG1_W4_OFFSET = 7;
        constexpr   int DCTM_ACH_MTR_SR_CHAN_REG1_W4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_MTR_SR_CHAN_REG1_O4 = 0x40;
        constexpr   int DCTM_ACH_MTR_SR_CHAN_REG1_O4_OFFSET = 6;
        constexpr   int DCTM_ACH_MTR_SR_CHAN_REG1_O4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_MTR_SR_CHAN_REG1_W3 = 0x20;
        constexpr   int DCTM_ACH_MTR_SR_CHAN_REG1_W3_OFFSET = 5;
        constexpr   int DCTM_ACH_MTR_SR_CHAN_REG1_W3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_MTR_SR_CHAN_REG1_O3 = 0x10;
        constexpr   int DCTM_ACH_MTR_SR_CHAN_REG1_O3_OFFSET = 4;
        constexpr   int DCTM_ACH_MTR_SR_CHAN_REG1_O3_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_MTR_SR_CHAN_REG1_W2 = 0x8;
        constexpr   int DCTM_ACH_MTR_SR_CHAN_REG1_W2_OFFSET = 3;
        constexpr   int DCTM_ACH_MTR_SR_CHAN_REG1_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_MTR_SR_CHAN_REG1_O2 = 0x4;
        constexpr   int DCTM_ACH_MTR_SR_CHAN_REG1_O2_OFFSET = 2;
        constexpr   int DCTM_ACH_MTR_SR_CHAN_REG1_O2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_MTR_SR_CHAN_REG1_W1 = 0x2;
        constexpr   int DCTM_ACH_MTR_SR_CHAN_REG1_W1_OFFSET = 1;
        constexpr   int DCTM_ACH_MTR_SR_CHAN_REG1_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_MTR_SR_CHAN_REG1_O1 = 0x1;
        constexpr   int DCTM_ACH_MTR_SR_CHAN_REG1_O1_OFFSET = 0;
        constexpr   int DCTM_ACH_MTR_SR_CHAN_REG1_O1_RESET = 0x1;
        // Definitions for CS_14_rev0::DCTM_ACH_SR_READ_0
        constexpr  XDB::REG_ADDR_TYPE DCTM_ACH_SR_READ_0 = 0x1d0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_SR_READ_0_RSR13 = 0xff00;
        constexpr   int DCTM_ACH_SR_READ_0_RSR13_OFFSET = 8;
        constexpr   int DCTM_ACH_SR_READ_0_RSR13_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_SR_READ_0_RSR02 = 0xff;
        constexpr   int DCTM_ACH_SR_READ_0_RSR02_OFFSET = 0;
        constexpr   int DCTM_ACH_SR_READ_0_RSR02_RESET = 0x0;
        // Definitions for CS_14_rev0::DCTM_ACH_SR_READ_1
        constexpr  XDB::REG_ADDR_TYPE DCTM_ACH_SR_READ_1 = 0x1d1;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_SR_READ_1_RSR13 = 0xff00;
        constexpr   int DCTM_ACH_SR_READ_1_RSR13_OFFSET = 8;
        constexpr   int DCTM_ACH_SR_READ_1_RSR13_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_SR_READ_1_RSR02 = 0xff;
        constexpr   int DCTM_ACH_SR_READ_1_RSR02_OFFSET = 0;
        constexpr   int DCTM_ACH_SR_READ_1_RSR02_RESET = 0x0;
      // End Module CS_14
      // Begin Module CS_15
        // Definitions for CS_15_rev0::DCTM_ACH_MEAS_TRIG
        constexpr  XDB::REG_ADDR_TYPE DCTM_ACH_MEAS_TRIG = 0x1e1;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_MEAS_TRIG_MB = 0x8000;
        constexpr   int DCTM_ACH_MEAS_TRIG_MB_OFFSET = 15;
        constexpr   int DCTM_ACH_MEAS_TRIG_MB_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_MEAS_TRIG_W3 = 0x4000;
        constexpr   int DCTM_ACH_MEAS_TRIG_W3_OFFSET = 14;
        constexpr   int DCTM_ACH_MEAS_TRIG_W3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_MEAS_TRIG_TRG_MODE = 0x3000;
        constexpr   int DCTM_ACH_MEAS_TRIG_TRG_MODE_OFFSET = 12;
        constexpr   int DCTM_ACH_MEAS_TRIG_TRG_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_MEAS_TRIG_W2 = 0x800;
        constexpr   int DCTM_ACH_MEAS_TRIG_W2_OFFSET = 11;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_MEAS_TRIG_TRG_SYNC_SEL = 0x700;
        constexpr   int DCTM_ACH_MEAS_TRIG_TRG_SYNC_SEL_OFFSET = 8;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_MEAS_TRIG_W0 = 0x20;
        constexpr   int DCTM_ACH_MEAS_TRIG_W0_OFFSET = 5;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_MEAS_TRIG_IDLE_CNT = 0x1f;
        constexpr   int DCTM_ACH_MEAS_TRIG_IDLE_CNT_OFFSET = 0;
        // Definitions for CS_15_rev0::DCTM_ACH_CAP_DELAY_W1
        constexpr  XDB::REG_ADDR_TYPE DCTM_ACH_CAP_DELAY_W1 = 0x1e4;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_CAP_DELAY_W1_CAP_DELAY_W1 = 0xffff;
        constexpr   int DCTM_ACH_CAP_DELAY_W1_CAP_DELAY_W1_OFFSET = 0;
        constexpr   int DCTM_ACH_CAP_DELAY_W1_CAP_DELAY_W1_RESET = 0x0;
        // Definitions for CS_15_rev0::DCTM_ACH_CAP_DELAY_W0
        constexpr  XDB::REG_ADDR_TYPE DCTM_ACH_CAP_DELAY_W0 = 0x1e5;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_CAP_DELAY_W0_CAP_DELAY_W1 = 0xffff;
        constexpr   int DCTM_ACH_CAP_DELAY_W0_CAP_DELAY_W1_OFFSET = 0;
        constexpr   int DCTM_ACH_CAP_DELAY_W0_CAP_DELAY_W1_RESET = 0x0;
        // Definitions for CS_15_rev0::DCTM_ACH_CAP_LENGTH_W1
        constexpr  XDB::REG_ADDR_TYPE DCTM_ACH_CAP_LENGTH_W1 = 0x1e6;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_CAP_LENGTH_W1_CAP_LENGTH_W1 = 0xffff;
        constexpr   int DCTM_ACH_CAP_LENGTH_W1_CAP_LENGTH_W1_OFFSET = 0;
        constexpr   int DCTM_ACH_CAP_LENGTH_W1_CAP_LENGTH_W1_RESET = 0x0;
        // Definitions for CS_15_rev0::DCTM_ACH_CAP_LENGTH_W0
        constexpr  XDB::REG_ADDR_TYPE DCTM_ACH_CAP_LENGTH_W0 = 0x1e7;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_CAP_LENGTH_W0_CAP_LENGTH_W0 = 0xffff;
        constexpr   int DCTM_ACH_CAP_LENGTH_W0_CAP_LENGTH_W0_OFFSET = 0;
        constexpr   int DCTM_ACH_CAP_LENGTH_W0_CAP_LENGTH_W0_RESET = 0x0;
        // Definitions for CS_15_rev0::DCTM_ACH_UTP_LENGTH_W1
        constexpr  XDB::REG_ADDR_TYPE DCTM_ACH_UTP_LENGTH_W1 = 0x1e8;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_UTP_LENGTH_W1_UTP_LENGTH_W1 = 0xffff;
        constexpr   int DCTM_ACH_UTP_LENGTH_W1_UTP_LENGTH_W1_OFFSET = 0;
        constexpr   int DCTM_ACH_UTP_LENGTH_W1_UTP_LENGTH_W1_RESET = 0x0;
        // Definitions for CS_15_rev0::DCTM_ACH_UTP_LENGTH_W0
        constexpr  XDB::REG_ADDR_TYPE DCTM_ACH_UTP_LENGTH_W0 = 0x1e9;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_UTP_LENGTH_W0_UTP_LENGTH_W0 = 0xffff;
        constexpr   int DCTM_ACH_UTP_LENGTH_W0_UTP_LENGTH_W0_OFFSET = 0;
        constexpr   int DCTM_ACH_UTP_LENGTH_W0_UTP_LENGTH_W0_RESET = 0x0;
        // Definitions for CS_15_rev0::DCTM_ACH_UTP_AVG
        constexpr  XDB::REG_ADDR_TYPE DCTM_ACH_UTP_AVG = 0x1eb;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_UTP_AVG_UTP_AVG = 0xffff;
        constexpr   int DCTM_ACH_UTP_AVG_UTP_AVG_OFFSET = 0;
        constexpr   int DCTM_ACH_UTP_AVG_UTP_AVG_RESET = 0x0;
        // Definitions for CS_15_rev0::DCTM_ACH_CAP_COUNT_W1
        constexpr  XDB::REG_ADDR_TYPE DCTM_ACH_CAP_COUNT_W1 = 0x1ec;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_CAP_COUNT_W1_CAP_COUNT = 0xffff;
        constexpr   int DCTM_ACH_CAP_COUNT_W1_CAP_COUNT_OFFSET = 0;
        constexpr   int DCTM_ACH_CAP_COUNT_W1_CAP_COUNT_RESET = 0x0;
        // Definitions for CS_15_rev0::DCTM_ACH_CAP_COUNT_W0
        constexpr  XDB::REG_ADDR_TYPE DCTM_ACH_CAP_COUNT_W0 = 0x1ed;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_CAP_COUNT_W0_CAP_COUNT = 0xffff;
        constexpr   int DCTM_ACH_CAP_COUNT_W0_CAP_COUNT_OFFSET = 0;
        constexpr   int DCTM_ACH_CAP_COUNT_W0_CAP_COUNT_RESET = 0x0;
        // Definitions for CS_15_rev0::DCTM_ACH_MEAS_DATA_W1
        constexpr  XDB::REG_ADDR_TYPE DCTM_ACH_MEAS_DATA_W1 = 0x1ee;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_MEAS_DATA_W1_MEAS_DATA_W1 = 0xffff;
        constexpr   int DCTM_ACH_MEAS_DATA_W1_MEAS_DATA_W1_OFFSET = 0;
        constexpr   int DCTM_ACH_MEAS_DATA_W1_MEAS_DATA_W1_RESET = 0x0;
        // Definitions for CS_15_rev0::DCTM_ACH_MEAS_DATA_W0
        constexpr  XDB::REG_ADDR_TYPE DCTM_ACH_MEAS_DATA_W0 = 0x1ef;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_MEAS_DATA_W0_MEAS_DATA_W0 = 0xffff;
        constexpr   int DCTM_ACH_MEAS_DATA_W0_MEAS_DATA_W0_OFFSET = 0;
        constexpr   int DCTM_ACH_MEAS_DATA_W0_MEAS_DATA_W0_RESET = 0x0;
        // Definitions for CS_15_rev0::DCTM_ACH_TEST_REG
        constexpr  XDB::REG_ADDR_TYPE DCTM_ACH_TEST_REG = 0x1ff;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_TEST_REG_DATA = 0xffff;
        constexpr   int DCTM_ACH_TEST_REG_DATA_OFFSET = 0;
        constexpr   int DCTM_ACH_TEST_REG_DATA_RESET = 0x0;
        // End Module CS_15
#ifdef INSTALL_REGTABLE
        void installRegTable(XDB::RegisterTable *tbl) {
            XDB::RegisterTable &myRegs = tbl->addLevel("AUDIO");
            // Module CS_8
            myRegs.add(new XDB::RegisterInfo("DCTM_AC_BDEEPROM", DCTM_AC_BDEEPROM, 0, 0x7));
            myRegs.add(new XDB::RegisterInfo("DCTM_AC_BDID", DCTM_AC_BDID, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DCTM_AC_BRD_CSR", DCTM_AC_BRD_CSR, 0, 0xc01c),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DCTM_AC_BRD_CSR_WE9), static_cast<unsigned int>(DCTM_AC_BRD_CSR_WE9),
                           "W", static_cast<unsigned int>(DCTM_AC_BRD_CSR_W0), static_cast<unsigned int>(DCTM_AC_BRD_CSR_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DCTM_BD_BCNT_H", DCTM_BD_BCNT_H, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_BD_BCNT_L", DCTM_BD_BCNT_L, 0, 0xffff));
            // Module CS_9
            myRegs.add(new XDB::RegisterInfo("DCTM_ACB_RD_CNT_W0", DCTM_ACB_RD_CNT_W0, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DCTM_ACB_RD_CNT_W1", DCTM_ACB_RD_CNT_W1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DCTM_ACB_WR_CNT_W0", DCTM_ACB_WR_CNT_W0, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DCTM_ACB_WR_CNT_W1", DCTM_ACB_WR_CNT_W1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DCTM_ACH_CUR_ADDR_W0", DCTM_ACH_CUR_ADDR_W0, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DCTM_ACH_CUR_ADDR_W1", DCTM_ACH_CUR_ADDR_W1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DCTM_ACH_START_ADDR_W0", DCTM_ACH_START_ADDR_W0, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DCTM_ACH_START_ADDR_W1", DCTM_ACH_START_ADDR_W1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DCTM_AC_BRD_TEST", DCTM_AC_BRD_TEST, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DCTM_AC_CHECKSUM_W0", DCTM_AC_CHECKSUM_W0, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DCTM_AC_CHECKSUM_W1", DCTM_AC_CHECKSUM_W1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DCTM_AC_CPU_CUR_ADDR_W0", DCTM_AC_CPU_CUR_ADDR_W0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_AC_CPU_CUR_ADDR_W1", DCTM_AC_CPU_CUR_ADDR_W1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_AC_CPU_START_ADDR_W0", DCTM_AC_CPU_START_ADDR_W0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_AC_CPU_START_ADDR_W1", DCTM_AC_CPU_START_ADDR_W1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_AC_MEM_DAT_W0", DCTM_AC_MEM_DAT_W0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_AC_MEM_MISC", DCTM_AC_MEM_MISC, 0, 0x31),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DCTM_AC_MEM_MISC_W0), static_cast<unsigned int>(DCTM_AC_MEM_MISC_W0),
                           "W", static_cast<unsigned int>(DCTM_AC_MEM_MISC_WM), static_cast<unsigned int>(DCTM_AC_MEM_MISC_WM), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DCTM_AC_MEM_STATUS", DCTM_AC_MEM_STATUS, 0, 0x3f));
            // Module CS_10
            myRegs.add(new XDB::RegisterInfo("DCTM_AC_ABUS_SR", DCTM_AC_ABUS_SR, 0, 0x7aaa),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DCTM_AC_ABUS_SR_WE1312), static_cast<unsigned int>(DCTM_AC_ABUS_SR_WE1312),
                           "W", static_cast<unsigned int>(DCTM_AC_ABUS_SR_WE10), static_cast<unsigned int>(DCTM_AC_ABUS_SR_WE10),
                           "W", static_cast<unsigned int>(DCTM_AC_ABUS_SR_WE8), static_cast<unsigned int>(DCTM_AC_ABUS_SR_WE8),
                           "W", static_cast<unsigned int>(DCTM_AC_ABUS_SR_WE6), static_cast<unsigned int>(DCTM_AC_ABUS_SR_WE6),
                           "W", static_cast<unsigned int>(DCTM_AC_ABUS_SR_WE4), static_cast<unsigned int>(DCTM_AC_ABUS_SR_WE4),
                           "W", static_cast<unsigned int>(DCTM_AC_ABUS_SR_WE2), static_cast<unsigned int>(DCTM_AC_ABUS_SR_WE2),
                           "W", static_cast<unsigned int>(DCTM_AC_ABUS_SR_WE0), static_cast<unsigned int>(DCTM_AC_ABUS_SR_WE0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DCTM_AC_ABUS_SR_READ", DCTM_AC_ABUS_SR_READ, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DCTM_AC_ANY_REG", DCTM_AC_ANY_REG, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_AC_CHAN_SEL", DCTM_AC_CHAN_SEL, 0, 0x7),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DCTM_AC_CHAN_SEL_WE), static_cast<unsigned int>(DCTM_AC_CHAN_SEL_WE), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DCTM_AC_DASP", DCTM_AC_DASP, 0, 0x1f00));
            myRegs.add(new XDB::RegisterInfo("DCTM_AC_MISC_REG", DCTM_AC_MISC_REG, 0, 0x4c),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DCTM_AC_MISC_REG_W0), static_cast<unsigned int>(DCTM_AC_MISC_REG_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DCTM_AC_PWR_MON_SR", DCTM_AC_PWR_MON_SR, 0, 0x1ff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DCTM_AC_PWR_MON_SR_WE), static_cast<unsigned int>(DCTM_AC_PWR_MON_SR_WE), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DCTM_AC_PWR_MON_SR_READ", DCTM_AC_PWR_MON_SR_READ, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DCTM_AC_TEST_REG", DCTM_AC_TEST_REG, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_AC_TPSEL", DCTM_AC_TPSEL, 0, 0xffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DCTM_AC_TPSEL_WE2), static_cast<unsigned int>(DCTM_AC_TPSEL_WE2),
                           "W", static_cast<unsigned int>(DCTM_AC_TPSEL_WE1), static_cast<unsigned int>(DCTM_AC_TPSEL_WE1), static_cast<const char*>(0)));
            // Module CS_11
            myRegs.add(new XDB::RegisterInfo("DCTM_ADIV_DDS_CTRL", DCTM_ADIV_DDS_CTRL, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("DCTM_ADIV_DDS_INST", DCTM_ADIV_DDS_INST, 0, 0x9f));
            myRegs.add(new XDB::RegisterInfo("DCTM_ADIV_DDS_IORST", DCTM_ADIV_DDS_IORST, 0, 0x1),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DCTM_ADIV_DDS_IORST_RS), static_cast<unsigned int>(DCTM_ADIV_DDS_IORST_RS), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DCTM_ADIV_DDS_IOUPD", DCTM_ADIV_DDS_IOUPD, 0, 0x1),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DCTM_ADIV_DDS_IOUPD_RS), static_cast<unsigned int>(DCTM_ADIV_DDS_IOUPD_RS), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DCTM_ADIV_DDS_STAT", DCTM_ADIV_DDS_STAT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DCTM_ADIV_DDS_W0", DCTM_ADIV_DDS_W0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_ADIV_DDS_W1", DCTM_ADIV_DDS_W1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_ADIV_DDS_W2", DCTM_ADIV_DDS_W2, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_ADIV_DDS_W3", DCTM_ADIV_DDS_W3, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_AMTR_DDS_CTRL", DCTM_AMTR_DDS_CTRL, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("DCTM_AMTR_DDS_INST", DCTM_AMTR_DDS_INST, 0, 0x9f));
            myRegs.add(new XDB::RegisterInfo("DCTM_AMTR_DDS_IORST", DCTM_AMTR_DDS_IORST, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DCTM_AMTR_DDS_IOUPD", DCTM_AMTR_DDS_IOUPD, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DCTM_AMTR_DDS_STAT", DCTM_AMTR_DDS_STAT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DCTM_AMTR_DDS_W0", DCTM_AMTR_DDS_W0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_AMTR_DDS_W1", DCTM_AMTR_DDS_W1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_AMTR_DDS_W2", DCTM_AMTR_DDS_W2, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_AMTR_DDS_W3", DCTM_AMTR_DDS_W3, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_ASRC_DDS_CTRL", DCTM_ASRC_DDS_CTRL, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("DCTM_ASRC_DDS_INST", DCTM_ASRC_DDS_INST, 0, 0x9f));
            myRegs.add(new XDB::RegisterInfo("DCTM_ASRC_DDS_IORST", DCTM_ASRC_DDS_IORST, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DCTM_ASRC_DDS_STAT", DCTM_ASRC_DDS_STAT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DCTM_ASRC_DDS_W0", DCTM_ASRC_DDS_W0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_ASRC_DDS_W1", DCTM_ASRC_DDS_W1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_ASRC_DDS_W2", DCTM_ASRC_DDS_W2, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_ASRC_DDS_W3", DCTM_ASRC_DDS_W3, 0, 0xffff));
            // Module CS_12
            myRegs.add(new XDB::RegisterInfo("DCTM_ACH_CSR", DCTM_ACH_CSR, 0, 0xbbef),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DCTM_ACH_CSR_WE2), static_cast<unsigned int>(DCTM_ACH_CSR_WE2),
                           "W", static_cast<unsigned int>(DCTM_ACH_CSR_WE1), static_cast<unsigned int>(DCTM_ACH_CSR_WE1),
                           "W", static_cast<unsigned int>(DCTM_ACH_CSR_WE), static_cast<unsigned int>(DCTM_ACH_CSR_WE),
                           "W", static_cast<unsigned int>(DCTM_ACH_CSR_WE3), static_cast<unsigned int>(DCTM_ACH_CSR_WE3),
                           "W", static_cast<unsigned int>(DCTM_ACH_CSR_WE0), static_cast<unsigned int>(DCTM_ACH_CSR_WE0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DCTM_ACH_DAC_CM_CAL_V", DCTM_ACH_DAC_CM_CAL_V, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_ACH_DAC_CM_V", DCTM_ACH_DAC_CM_V, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_ACH_INTRVL_W0", DCTM_ACH_INTRVL_W0, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DCTM_ACH_INTRVL_W1", DCTM_ACH_INTRVL_W1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DCTM_ACH_INTRVL_W2", DCTM_ACH_INTRVL_W2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DCTM_ACH_WAVE_CNTL", DCTM_ACH_WAVE_CNTL, 0, 0xfb7));
            myRegs.add(new XDB::RegisterInfo("DCTM_ACH_WAVE_DC_W0", DCTM_ACH_WAVE_DC_W0, 0, 0xff80));
            myRegs.add(new XDB::RegisterInfo("DCTM_ACH_WAVE_DC_W1", DCTM_ACH_WAVE_DC_W1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_ACH_WAVE_INTVL_W0", DCTM_ACH_WAVE_INTVL_W0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_ACH_WAVE_INTVL_W1", DCTM_ACH_WAVE_INTVL_W1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_ACH_WAVE_PHASE_W0", DCTM_ACH_WAVE_PHASE_W0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_ACH_WAVE_PHASE_W1", DCTM_ACH_WAVE_PHASE_W1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_ACH_WAVE_SCALE_W0", DCTM_ACH_WAVE_SCALE_W0, 0, 0xff80));
            myRegs.add(new XDB::RegisterInfo("DCTM_ACH_WAVE_SCALE_W1", DCTM_ACH_WAVE_SCALE_W1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_ACH_WAVE_SINE_INDEX", DCTM_ACH_WAVE_SINE_INDEX, 0, 0x1f),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DCTM_ACH_WAVE_SINE_INDEX_WE), static_cast<unsigned int>(DCTM_ACH_WAVE_SINE_INDEX_WE), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DCTM_ACH_WAVE_SRCSEL_A", DCTM_ACH_WAVE_SRCSEL_A, 0, 0xffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DCTM_ACH_WAVE_SRCSEL_A_W7), static_cast<unsigned int>(DCTM_ACH_WAVE_SRCSEL_A_W7),
                           "W", static_cast<unsigned int>(DCTM_ACH_WAVE_SRCSEL_A_W6), static_cast<unsigned int>(DCTM_ACH_WAVE_SRCSEL_A_W6),
                           "W", static_cast<unsigned int>(DCTM_ACH_WAVE_SRCSEL_A_W5), static_cast<unsigned int>(DCTM_ACH_WAVE_SRCSEL_A_W5),
                           "W", static_cast<unsigned int>(DCTM_ACH_WAVE_SRCSEL_A_W4), static_cast<unsigned int>(DCTM_ACH_WAVE_SRCSEL_A_W4),
                           "W", static_cast<unsigned int>(DCTM_ACH_WAVE_SRCSEL_A_W3), static_cast<unsigned int>(DCTM_ACH_WAVE_SRCSEL_A_W3),
                           "W", static_cast<unsigned int>(DCTM_ACH_WAVE_SRCSEL_A_W2), static_cast<unsigned int>(DCTM_ACH_WAVE_SRCSEL_A_W2),
                           "W", static_cast<unsigned int>(DCTM_ACH_WAVE_SRCSEL_A_W1), static_cast<unsigned int>(DCTM_ACH_WAVE_SRCSEL_A_W1), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DCTM_ACH_WAVE_SRCSEL_B", DCTM_ACH_WAVE_SRCSEL_B, 0, 0x7ff));
            myRegs.add(new XDB::RegisterInfo("DCTM_ACH_WAVE_STEP_W0", DCTM_ACH_WAVE_STEP_W0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_ACH_WAVE_STEP_W1", DCTM_ACH_WAVE_STEP_W1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_ACH_WAVE_STEP_W2", DCTM_ACH_WAVE_STEP_W2, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_IDLE_VAL_A", DCTM_IDLE_VAL_A, 0, 0xf1ff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DCTM_IDLE_VAL_A_WE3), static_cast<unsigned int>(DCTM_IDLE_VAL_A_WE3),
                           "W", static_cast<unsigned int>(DCTM_IDLE_VAL_A_WE2), static_cast<unsigned int>(DCTM_IDLE_VAL_A_WE2),
                           "W", static_cast<unsigned int>(DCTM_IDLE_VAL_A_WE1), static_cast<unsigned int>(DCTM_IDLE_VAL_A_WE1), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DCTM_IDLE_VAL_B", DCTM_IDLE_VAL_B, 0, 0xffff));
            // Module CS_14
            myRegs.add(new XDB::RegisterInfo("DCTM_ACH_MTR_SR_CHAN_REG0", DCTM_ACH_MTR_SR_CHAN_REG0, 0, 0xffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DCTM_ACH_MTR_SR_CHAN_REG0_W8), static_cast<unsigned int>(DCTM_ACH_MTR_SR_CHAN_REG0_W8),
                           "W", static_cast<unsigned int>(DCTM_ACH_MTR_SR_CHAN_REG0_W7), static_cast<unsigned int>(DCTM_ACH_MTR_SR_CHAN_REG0_W7),
                           "W", static_cast<unsigned int>(DCTM_ACH_MTR_SR_CHAN_REG0_W6), static_cast<unsigned int>(DCTM_ACH_MTR_SR_CHAN_REG0_W6),
                           "W", static_cast<unsigned int>(DCTM_ACH_MTR_SR_CHAN_REG0_W5), static_cast<unsigned int>(DCTM_ACH_MTR_SR_CHAN_REG0_W5),
                           "W", static_cast<unsigned int>(DCTM_ACH_MTR_SR_CHAN_REG0_W4), static_cast<unsigned int>(DCTM_ACH_MTR_SR_CHAN_REG0_W4),
                           "W", static_cast<unsigned int>(DCTM_ACH_MTR_SR_CHAN_REG0_W3), static_cast<unsigned int>(DCTM_ACH_MTR_SR_CHAN_REG0_W3),
                           "W", static_cast<unsigned int>(DCTM_ACH_MTR_SR_CHAN_REG0_W2), static_cast<unsigned int>(DCTM_ACH_MTR_SR_CHAN_REG0_W2),
                           "W", static_cast<unsigned int>(DCTM_ACH_MTR_SR_CHAN_REG0_W1), static_cast<unsigned int>(DCTM_ACH_MTR_SR_CHAN_REG0_W1), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DCTM_ACH_MTR_SR_CHAN_REG1", DCTM_ACH_MTR_SR_CHAN_REG1, 0, 0xffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DCTM_ACH_MTR_SR_CHAN_REG1_W8), static_cast<unsigned int>(DCTM_ACH_MTR_SR_CHAN_REG1_W8),
                           "W", static_cast<unsigned int>(DCTM_ACH_MTR_SR_CHAN_REG1_W7), static_cast<unsigned int>(DCTM_ACH_MTR_SR_CHAN_REG1_W7),
                           "W", static_cast<unsigned int>(DCTM_ACH_MTR_SR_CHAN_REG1_W6), static_cast<unsigned int>(DCTM_ACH_MTR_SR_CHAN_REG1_W6),
                           "W", static_cast<unsigned int>(DCTM_ACH_MTR_SR_CHAN_REG1_W5), static_cast<unsigned int>(DCTM_ACH_MTR_SR_CHAN_REG1_W5),
                           "W", static_cast<unsigned int>(DCTM_ACH_MTR_SR_CHAN_REG1_W4), static_cast<unsigned int>(DCTM_ACH_MTR_SR_CHAN_REG1_W4),
                           "W", static_cast<unsigned int>(DCTM_ACH_MTR_SR_CHAN_REG1_W3), static_cast<unsigned int>(DCTM_ACH_MTR_SR_CHAN_REG1_W3),
                           "W", static_cast<unsigned int>(DCTM_ACH_MTR_SR_CHAN_REG1_W2), static_cast<unsigned int>(DCTM_ACH_MTR_SR_CHAN_REG1_W2),
                           "W", static_cast<unsigned int>(DCTM_ACH_MTR_SR_CHAN_REG1_W1), static_cast<unsigned int>(DCTM_ACH_MTR_SR_CHAN_REG1_W1), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DCTM_ACH_SRC_SR_CHAN_REG0", DCTM_ACH_SRC_SR_CHAN_REG0, 0, 0xffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DCTM_ACH_SRC_SR_CHAN_REG0_W8), static_cast<unsigned int>(DCTM_ACH_SRC_SR_CHAN_REG0_W8),
                           "W", static_cast<unsigned int>(DCTM_ACH_SRC_SR_CHAN_REG0_W7), static_cast<unsigned int>(DCTM_ACH_SRC_SR_CHAN_REG0_W7),
                           "W", static_cast<unsigned int>(DCTM_ACH_SRC_SR_CHAN_REG0_W6), static_cast<unsigned int>(DCTM_ACH_SRC_SR_CHAN_REG0_W6),
                           "W", static_cast<unsigned int>(DCTM_ACH_SRC_SR_CHAN_REG0_W5), static_cast<unsigned int>(DCTM_ACH_SRC_SR_CHAN_REG0_W5),
                           "W", static_cast<unsigned int>(DCTM_ACH_SRC_SR_CHAN_REG0_W4), static_cast<unsigned int>(DCTM_ACH_SRC_SR_CHAN_REG0_W4),
                           "W", static_cast<unsigned int>(DCTM_ACH_SRC_SR_CHAN_REG0_W3), static_cast<unsigned int>(DCTM_ACH_SRC_SR_CHAN_REG0_W3),
                           "W", static_cast<unsigned int>(DCTM_ACH_SRC_SR_CHAN_REG0_W2), static_cast<unsigned int>(DCTM_ACH_SRC_SR_CHAN_REG0_W2),
                           "W", static_cast<unsigned int>(DCTM_ACH_SRC_SR_CHAN_REG0_W1), static_cast<unsigned int>(DCTM_ACH_SRC_SR_CHAN_REG0_W1), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DCTM_ACH_SRC_SR_CHAN_REG1", DCTM_ACH_SRC_SR_CHAN_REG1, 0, 0x7fff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DCTM_ACH_SRC_SR_CHAN_REG1_W8), static_cast<unsigned int>(DCTM_ACH_SRC_SR_CHAN_REG1_W8),
                           "W", static_cast<unsigned int>(DCTM_ACH_SRC_SR_CHAN_REG1_W6), static_cast<unsigned int>(DCTM_ACH_SRC_SR_CHAN_REG1_W6),
                           "W", static_cast<unsigned int>(DCTM_ACH_SRC_SR_CHAN_REG1_W5), static_cast<unsigned int>(DCTM_ACH_SRC_SR_CHAN_REG1_W5),
                           "W", static_cast<unsigned int>(DCTM_ACH_SRC_SR_CHAN_REG1_W4), static_cast<unsigned int>(DCTM_ACH_SRC_SR_CHAN_REG1_W4),
                           "W", static_cast<unsigned int>(DCTM_ACH_SRC_SR_CHAN_REG1_W3), static_cast<unsigned int>(DCTM_ACH_SRC_SR_CHAN_REG1_W3),
                           "W", static_cast<unsigned int>(DCTM_ACH_SRC_SR_CHAN_REG1_W2), static_cast<unsigned int>(DCTM_ACH_SRC_SR_CHAN_REG1_W2),
                           "W", static_cast<unsigned int>(DCTM_ACH_SRC_SR_CHAN_REG1_W1), static_cast<unsigned int>(DCTM_ACH_SRC_SR_CHAN_REG1_W1), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DCTM_ACH_SR_READ_0", DCTM_ACH_SR_READ_0, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("DCTM_ACH_SR_READ_1", DCTM_ACH_SR_READ_1, 0, 0x0));
            // Module CS_15
            myRegs.add(new XDB::RegisterInfo("DCTM_ACH_CAP_COUNT_W0", DCTM_ACH_CAP_COUNT_W0, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DCTM_ACH_CAP_COUNT_W1", DCTM_ACH_CAP_COUNT_W1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DCTM_ACH_CAP_DELAY_W0", DCTM_ACH_CAP_DELAY_W0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_ACH_CAP_DELAY_W1", DCTM_ACH_CAP_DELAY_W1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_ACH_CAP_LENGTH_W0", DCTM_ACH_CAP_LENGTH_W0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_ACH_CAP_LENGTH_W1", DCTM_ACH_CAP_LENGTH_W1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_ACH_MEAS_DATA_W0", DCTM_ACH_MEAS_DATA_W0, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DCTM_ACH_MEAS_DATA_W1", DCTM_ACH_MEAS_DATA_W1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DCTM_ACH_MEAS_TRIG", DCTM_ACH_MEAS_TRIG, 0, 0x7f3f),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DCTM_ACH_MEAS_TRIG_W3), static_cast<unsigned int>(DCTM_ACH_MEAS_TRIG_W3),
                           "W", static_cast<unsigned int>(DCTM_ACH_MEAS_TRIG_W2), static_cast<unsigned int>(DCTM_ACH_MEAS_TRIG_W2),
                           "W", static_cast<unsigned int>(DCTM_ACH_MEAS_TRIG_W0), static_cast<unsigned int>(DCTM_ACH_MEAS_TRIG_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DCTM_ACH_TEST_REG", DCTM_ACH_TEST_REG, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_ACH_UTP_AVG", DCTM_ACH_UTP_AVG, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_ACH_UTP_LENGTH_W0", DCTM_ACH_UTP_LENGTH_W0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_ACH_UTP_LENGTH_W1", DCTM_ACH_UTP_LENGTH_W1, 0, 0xffff));
        }
#endif // INSTALL_REGTABLE
      } // End AUDIO

#ifdef INSTALL_REGTABLE
      void installRegTable(XDB::RegisterTable *tbl) {

        DCTM::installRegTable(tbl);

        AUDIO::installRegTable(tbl);

      }
#endif // INSTALL_REGTABLE
    } // namespace BIG
  } // namespace PHX_DCTM
} // namespace LTXC

#endif   // end of file
